#include "game/track_pictures.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <optional>
#include <utility>

#include "abi/guest.hpp"
#include "app/wrapper.hpp"

namespace nfs::game {

namespace {

constexpr std::size_t FILE_HEADER_SIZE = 16;
constexpr std::size_t SHAPE_HEADER_SIZE = 16;
constexpr std::uint8_t SHAPE_16_BIT = 0x78;
constexpr std::uint8_t SHAPE_8_BIT = 0x7B;
constexpr std::uint8_t SHAPE_PALETTE_24_BIT = 0x24;
constexpr std::uint16_t TRANSPARENT_KEY = 0x07C0;
constexpr std::uint8_t TRANSPARENT_INDEX = 0xFF;
/* The first pictures are the horizon (setHorizonPictures). Most of them were drawn anew for the 3dfx version, and
 * sharpening only some would show seams. */
constexpr std::size_t HORIZON_PICTURES = 8;
constexpr int MIN_SIZE = 4;
constexpr int MAX_SIZE = 256;

using Bytes = std::span<const std::uint8_t>;

std::uint32_t read(Bytes data, std::size_t offset, std::size_t size)
{
    std::uint32_t value = 0;
    for (std::size_t index = 0; index < size; ++index)
    {
        value |= static_cast<std::uint32_t>(data[offset + index]) << (8 * index);
    }
    return value;
}

void write(std::vector<std::uint8_t>& data, std::size_t offset, std::size_t size, std::size_t value)
{
    for (std::size_t index = 0; index < size; ++index)
    {
        data[offset + index] = static_cast<std::uint8_t>(value >> (8 * index));
    }
}

/* One channel, values 0 to 255, or 0 and 1 for an outline. */
struct Plane
{
    Plane(int planeWidth, int planeHeight)
        : width(planeWidth)
        , height(planeHeight)
        , values(static_cast<std::size_t>(planeWidth) * static_cast<std::size_t>(planeHeight))
    {
    }

    float& at(int x, int y) { return values[static_cast<std::size_t>(y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)]; }
    float at(int x, int y) const { return values[static_cast<std::size_t>(y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)]; }

    int width;
    int height;
    std::vector<float> values;
};

struct Picture
{
    Picture(int width, int height)
        : red(width, height)
        , green(width, height)
        , blue(width, height)
        , opaque(width, height)
    {
    }

    Plane red;
    Plane green;
    Plane blue;
    Plane opaque;
};

struct Shape
{
    std::size_t offset = 0;
    std::size_t end = 0; /* Start of the next shape in the file */
    std::uint8_t type = 0;
    int width = 0;
    int height = 0;
};

/* Empty when the file is damaged. */
std::vector<Shape> readShapes(Bytes file)
{
    if (file.size() < FILE_HEADER_SIZE)
    {
        return {};
    }
    const std::size_t count = read(file, 8, 4);
    if (count > (file.size() - FILE_HEADER_SIZE) / 8)
    {
        return {};
    }
    std::vector<Shape> shapes(count);
    std::vector<std::size_t> starts;
    for (std::size_t index = 0; index < count; ++index)
    {
        Shape& shape = shapes[index];
        shape.offset = read(file, FILE_HEADER_SIZE + 8 * index + 4, 4);
        if (shape.offset > file.size() - SHAPE_HEADER_SIZE)
        {
            return {};
        }
        shape.type = file[shape.offset];
        shape.width = static_cast<int>(read(file, shape.offset + 4, 2));
        shape.height = static_cast<int>(read(file, shape.offset + 6, 2));
        starts.push_back(shape.offset);
    }
    starts.push_back(file.size());
    std::sort(starts.begin(), starts.end());
    for (Shape& shape : shapes)
    {
        shape.end = *std::upper_bound(starts.begin(), starts.end() - 1, shape.offset);
    }
    return shapes;
}

/* The pixels of a shape, or nothing when its size is unusual or the file ends before it. */
Bytes shapePixels(Bytes file, const Shape& shape, std::size_t bytesPerPixel)
{
    if (shape.width < MIN_SIZE || shape.height < MIN_SIZE || shape.width > MAX_SIZE || shape.height > MAX_SIZE)
    {
        return {};
    }
    const std::size_t size = static_cast<std::size_t>(shape.width) * static_cast<std::size_t>(shape.height) * bytesPerPixel;
    const std::size_t start = shape.offset + SHAPE_HEADER_SIZE;
    return size <= file.size() - start ? file.subspan(start, size) : Bytes{};
}

/* Same channels as convert16Bit() in texture.cpp: 5 bits each, the lowest bit of green unused. */
Picture decode16Bit(Bytes pixels, const Shape& shape)
{
    Picture picture(shape.width, shape.height);
    for (std::size_t index = 0; index < pixels.size() / 2; ++index)
    {
        const std::uint32_t value = read(pixels, index * 2, 2);
        picture.red.values[index] = static_cast<float>(value >> 11) * 255.0F / 31.0F;
        picture.green.values[index] = static_cast<float>((value >> 6) & 31U) * 255.0F / 31.0F;
        picture.blue.values[index] = static_cast<float>(value & 31U) * 255.0F / 31.0F;
        picture.opaque.values[index] = value == TRANSPARENT_KEY ? 0.0F : 1.0F;
    }
    return picture;
}

Picture decode8Bit(Bytes pixels, const Shape& shape, Bytes palette)
{
    Picture picture(shape.width, shape.height);
    for (std::size_t index = 0; index < pixels.size(); ++index)
    {
        const std::size_t color = static_cast<std::size_t>(pixels[index]) * 3;
        if (color + 3 <= palette.size())
        {
            picture.red.values[index] = palette[color];
            picture.green.values[index] = palette[color + 1];
            picture.blue.values[index] = palette[color + 2];
        }
        picture.opaque.values[index] = pixels[index] == TRANSPARENT_INDEX ? 0.0F : 1.0F;
    }
    return picture;
}

/* Gives transparent pixels the average colour of their opaque neighbours, ring by ring, so that the key colour does
 * not run into the edges when the picture is resized. */
void fillTransparent(Picture& picture)
{
    const int width = picture.opaque.width;
    const int height = picture.opaque.height;
    Plane known = picture.opaque;
    for (bool changed = true; changed;)
    {
        changed = false;
        const Plane before = known;
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                if (before.at(x, y) > 0.0F)
                {
                    continue;
                }
                float count = 0.0F;
                float sums[3] = {};
                for (int nearY = std::max(y - 1, 0); nearY <= std::min(y + 1, height - 1); ++nearY)
                {
                    for (int nearX = std::max(x - 1, 0); nearX <= std::min(x + 1, width - 1); ++nearX)
                    {
                        if (before.at(nearX, nearY) > 0.0F)
                        {
                            count += 1.0F;
                            sums[0] += picture.red.at(nearX, nearY);
                            sums[1] += picture.green.at(nearX, nearY);
                            sums[2] += picture.blue.at(nearX, nearY);
                        }
                    }
                }
                if (count > 0.0F)
                {
                    picture.red.at(x, y) = sums[0] / count;
                    picture.green.at(x, y) = sums[1] / count;
                    picture.blue.at(x, y) = sums[2] / count;
                    known.at(x, y) = 1.0F;
                    changed = true;
                }
            }
        }
    }
}

/* Which old pixels make up each new one along one axis: their average when shrinking, a cubic curve when enlarging. */
std::vector<std::vector<std::pair<int, float>>> resizeWeights(int from, int to)
{
    const float scale = static_cast<float>(from) / static_cast<float>(to);
    std::vector<std::vector<std::pair<int, float>>> weights(static_cast<std::size_t>(to));
    for (int index = 0; index < to; ++index)
    {
        auto& entry = weights[static_cast<std::size_t>(index)];
        if (to < from)
        {
            const float start = static_cast<float>(index) * scale;
            const float end = start + scale;
            for (int source = static_cast<int>(start); source < from && static_cast<float>(source) < end; ++source)
            {
                const float overlap = std::min(end, static_cast<float>(source + 1)) - std::max(start, static_cast<float>(source));
                entry.emplace_back(source, overlap / scale);
            }
            continue;
        }
        const float center = (static_cast<float>(index) + 0.5F) * scale - 0.5F;
        const int first = static_cast<int>(std::floor(center));
        const float t = center - static_cast<float>(first);
        const float curve[4] = {
            ((-0.5F * t + 1.0F) * t - 0.5F) * t,
            (1.5F * t - 2.5F) * t * t + 1.0F,
            ((-1.5F * t + 2.0F) * t + 0.5F) * t,
            (0.5F * t - 0.5F) * t * t,
        };
        for (int step = 0; step < 4; ++step)
        {
            entry.emplace_back(std::clamp(first - 1 + step, 0, from - 1), curve[step]);
        }
    }
    return weights;
}

Plane resize(const Plane& plane, int width, int height)
{
    Plane wide(width, plane.height);
    const auto columns = resizeWeights(plane.width, width);
    for (int y = 0; y < plane.height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            for (const auto& [source, weight] : columns[static_cast<std::size_t>(x)])
            {
                wide.at(x, y) += plane.at(source, y) * weight;
            }
        }
    }
    Plane result(width, height);
    const auto rows = resizeWeights(plane.height, height);
    for (int y = 0; y < height; ++y)
    {
        for (const auto& [source, weight] : rows[static_cast<std::size_t>(y)])
        {
            for (int x = 0; x < width; ++x)
            {
                result.at(x, y) += wide.at(x, source) * weight;
            }
        }
    }
    return result;
}

Plane brightness(const Picture& picture)
{
    Plane result(picture.red.width, picture.red.height);
    for (std::size_t index = 0; index < result.values.size(); ++index)
    {
        result.values[index] = 0.299F * picture.red.values[index] + 0.587F * picture.green.values[index] + 0.114F * picture.blue.values[index];
    }
    return result;
}

struct Comparison
{
    float likeness = 0.0F; /* Correlation: 1 for the same picture, 0 for unrelated ones */
    float contrastA = 0.0F; /* Standard deviations */
    float contrastB = 0.0F;
};

Comparison compare(const Plane& a, const Plane& b)
{
    const float count = static_cast<float>(a.values.size());
    float meanA = 0.0F;
    float meanB = 0.0F;
    for (std::size_t index = 0; index < a.values.size(); ++index)
    {
        meanA += a.values[index] / count;
        meanB += b.values[index] / count;
    }
    float product = 0.0F;
    float squareA = 0.0F;
    float squareB = 0.0F;
    for (std::size_t index = 0; index < a.values.size(); ++index)
    {
        const float differenceA = a.values[index] - meanA;
        const float differenceB = b.values[index] - meanB;
        product += differenceA * differenceB;
        squareA += differenceA * differenceA;
        squareB += differenceB * differenceB;
    }
    return {product / std::sqrt(squareA * squareB + 1e-6F), std::sqrt(squareA / count), std::sqrt(squareB / count)};
}

bool hasTransparency(const Picture& picture)
{
    return std::find(picture.opaque.values.begin(), picture.opaque.values.end(), 0.0F) != picture.opaque.values.end();
}

/* The limits were set by looking at the pairs of all tracks. */
bool showSameThing(const Comparison& content, bool glideTransparent, bool softwareTransparent, float outlineLikeness)
{
    if (glideTransparent != softwareTransparent || (glideTransparent && outlineLikeness < 0.6F))
    {
        return false;
    }
    /* Nearly uniform pictures differ mostly by noise, and a matching outline is evidence of its own. */
    const bool lenient = content.contrastA < 4.0F || (glideTransparent && outlineLikeness > 0.85F);
    return content.likeness >= (lenient ? 0.5F : 0.7F);
}

/* The 3dfx picture enlarged, plus what the software picture has beyond the resolution of the 3dfx one. */
std::optional<Picture> combine(Picture glide, Picture software)
{
    const int glideWidth = glide.red.width;
    const int glideHeight = glide.red.height;
    const int width = std::max(glideWidth, software.red.width);
    const int height = std::max(glideHeight, software.red.height);
    if (width == glideWidth && height == glideHeight)
    {
        return std::nullopt;
    }

    const bool glideTransparent = hasTransparency(glide);
    const bool softwareTransparent = hasTransparency(software);
    fillTransparent(glide);
    fillTransparent(software);

    const Plane fine = brightness(software);
    const Plane coarse = resize(fine, glideWidth, glideHeight);
    const Comparison content = compare(brightness(glide), coarse);
    const float outline = compare(glide.opaque, resize(software.opaque, glideWidth, glideHeight)).likeness;
    if (!showSameThing(content, glideTransparent, softwareTransparent, outline))
    {
        return std::nullopt;
    }

    const float gain = std::clamp(content.contrastA / (content.contrastB + 1e-3F), 0.6F, 1.4F);
    const Plane enlarged = resize(fine, width, height);
    const Plane blurred = resize(coarse, width, height);

    Picture result(width, height);
    result.red = resize(glide.red, width, height);
    result.green = resize(glide.green, width, height);
    result.blue = resize(glide.blue, width, height);
    result.opaque = resize(software.opaque, width, height);
    for (std::size_t index = 0; index < enlarged.values.size(); ++index)
    {
        const float detail = gain * (enlarged.values[index] - blurred.values[index]);
        result.red.values[index] += detail;
        result.green.values[index] += detail;
        result.blue.values[index] += detail;
    }
    return result;
}

/* Rounds to 5 bits, up or down by a fixed 4x4 pattern, so that a smooth slope does not become steps. */
std::uint16_t toFiveBits(float value, float threshold)
{
    return static_cast<std::uint16_t>(std::clamp(static_cast<int>(std::floor(value * 31.0F / 255.0F + threshold)), 0, 31));
}

void appendShape(std::vector<std::uint8_t>& file, Bytes header, const Picture& picture)
{
    constexpr float PATTERN[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};

    const std::size_t start = file.size();
    file.insert(file.end(), header.begin(), header.end());
    /* The distance to an attached shape, which is not copied. */
    write(file, start + 1, 3, 0);
    write(file, start + 4, 2, static_cast<std::size_t>(picture.red.width));
    write(file, start + 6, 2, static_cast<std::size_t>(picture.red.height));
    for (int y = 0; y < picture.red.height; ++y)
    {
        for (int x = 0; x < picture.red.width; ++x)
        {
            std::uint16_t value = TRANSPARENT_KEY;
            if (picture.opaque.at(x, y) > 0.5F)
            {
                const float threshold = (PATTERN[y % 4][x % 4] + 0.5F) / 16.0F;
                value = static_cast<std::uint16_t>(
                    (toFiveBits(picture.red.at(x, y), threshold) << 11) |
                    (toFiveBits(picture.green.at(x, y), threshold) << 6) |
                    toFiveBits(picture.blue.at(x, y), threshold));
                if (value == TRANSPARENT_KEY)
                {
                    ++value;
                }
            }
            file.push_back(static_cast<std::uint8_t>(value));
            file.push_back(static_cast<std::uint8_t>(value >> 8));
        }
    }
}

Bytes findPalette(Bytes file, const std::vector<Shape>& shapes)
{
    for (std::size_t index = 0; index < shapes.size(); ++index)
    {
        const Shape& shape = shapes[index];
        const std::size_t start = shape.offset + SHAPE_HEADER_SIZE;
        if (shape.type == SHAPE_PALETTE_24_BIT && std::memcmp(file.data() + FILE_HEADER_SIZE + 8 * index, "!pal", 4) == 0)
        {
            return file.subspan(start, std::min(static_cast<std::size_t>(shape.width) * 3, file.size() - start));
        }
    }
    return {};
}

}

std::vector<std::uint8_t> sharpenTrackPictures(Bytes glideFile, Bytes softwareFile)
{
    const std::vector<Shape> glideShapes = readShapes(glideFile);
    const std::vector<Shape> softwareShapes = readShapes(softwareFile);
    const Bytes palette = findPalette(softwareFile, softwareShapes);
    if (glideShapes.empty() || palette.empty())
    {
        return {};
    }

    std::vector<std::uint8_t> result(glideFile.begin(), glideFile.begin() + static_cast<std::ptrdiff_t>(FILE_HEADER_SIZE + 8 * glideShapes.size()));
    bool improved = false;
    for (std::size_t index = 0; index < glideShapes.size(); ++index)
    {
        /* Both files list the pictures in the same order; the names differ on some tracks. */
        const Shape& glide = glideShapes[index];
        std::optional<Picture> picture;
        if (index >= HORIZON_PICTURES && index < softwareShapes.size() && glide.type == SHAPE_16_BIT && softwareShapes[index].type == SHAPE_8_BIT)
        {
            const Shape& software = softwareShapes[index];
            const Bytes glidePixels = shapePixels(glideFile, glide, 2);
            const Bytes softwarePixels = shapePixels(softwareFile, software, 1);
            if (!glidePixels.empty() && !softwarePixels.empty())
            {
                picture = combine(decode16Bit(glidePixels, glide), decode8Bit(softwarePixels, software, palette));
            }
        }

        result.resize((result.size() + 15) & ~std::size_t{15});
        write(result, FILE_HEADER_SIZE + 8 * index + 4, 4, result.size());
        if (picture)
        {
            appendShape(result, glideFile.subspan(glide.offset, SHAPE_HEADER_SIZE), *picture);
            improved = true;
        }
        else
        {
            const Bytes shape = glideFile.subspan(glide.offset, glide.end - glide.offset);
            result.insert(result.end(), shape.begin(), shape.end());
        }
    }
    if (!improved)
    {
        return {};
    }
    write(result, 4, 4, result.size());
    return result;
}

}

extern "C" std::int32_t sharper_textures_wrap()
{
    return nfs::app::g_sharperTextures ? 1 : 0;
}

extern "C" void* sharpen_track_pictures_wrap(void* glideFile, void* softwareFile)
{
    static void* memory = nullptr;
    nfs::abi::guestFree(std::exchange(memory, nullptr));

    const auto file = [](const void* address) {
        const nfs::game::Bytes header(static_cast<const std::uint8_t*>(address), nfs::game::FILE_HEADER_SIZE);
        return nfs::game::Bytes(header.data(), nfs::game::read(header, 4, 4));
    };
    const std::vector<std::uint8_t> sharper = nfs::game::sharpenTrackPictures(file(glideFile), file(softwareFile));
    if (sharper.empty())
    {
        return glideFile;
    }
    memory = nfs::abi::guestAlloc(sharper.size());
    if (memory == nullptr)
    {
        return glideFile;
    }
    std::copy(sharper.begin(), sharper.end(), static_cast<std::uint8_t*>(memory));
    return memory;
}
