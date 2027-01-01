#include "game/terrain.hpp"

#include "abi/guest.hpp"
#include "app/wrapper.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <type_traits>
#include <utility>

namespace nfs::game {

namespace {

/* This track is a film set in a black void, so there is no terrain to continue. */
constexpr std::int32_t MONOLITHIC_STUDIOS = 8;

constexpr std::int32_t SPLIT_SCREEN = 1;
constexpr float FOG_THINNING = 0.35F;

/* The open heights of the snowy track with the temples, up to the tunnel. The original has fog of
 * its own on the other mountain, from track point 1206 on. */
constexpr std::int32_t SNOWY_TRACK = 7;
constexpr std::int32_t EXTRA_FOG_FIRST = 768;
constexpr std::int32_t EXTRA_FOG_LAST = 1104;
constexpr std::int32_t EXTRA_FOG_STEP = 16; /* Track points from one density to the next */
constexpr std::int32_t EXTRA_FOG_DENSEST = 8;

constexpr float FIXED_ONE = 65536.0F;
constexpr float RELATIVE_ONE = 256.0F; /* Vertices are relative to a position, in 1/256 units. */
constexpr std::int32_t MARGIN = 12; /* Empty cells around the track */
constexpr std::int32_t REACH = 8; /* Fill gaps up to twice this many cells wide. */
constexpr std::size_t MAX_HOLE = 1000; /* Fill areas enclosed by the road up to this many cells. */
constexpr std::size_t MIN_GAP = 24; /* Smaller gaps would only make the outer edge jagged. */
constexpr std::int32_t MODEL_CELLS = 15; /* 16 * 16 vertices fit into 8-bit indices. */
constexpr std::size_t MAX_MODELS = 120; /* The game has room for 122 model pointers. */
constexpr float SINK = 0.5F; /* Keeps the overlapping edge of added ground below the original. */
constexpr std::uint16_t MODELS_BLOCK = 8;
constexpr std::uint16_t INSTANCES_BLOCK = 7;
constexpr std::size_t BLOCK_HEADER = 8;

template <typename T>
std::optional<T> read(std::span<const std::uint8_t> data, std::size_t offset)
{
    static_assert(std::is_trivially_copyable_v<T>);
    if (offset > data.size() || data.size() - offset < sizeof(T))
    {
        return std::nullopt;
    }
    T value{};
    std::memcpy(&value, data.data() + offset, sizeof(T));
    return value;
}

template <typename T>
void append(std::vector<std::uint8_t>& data, T value)
{
    const std::size_t offset = data.size();
    data.resize(offset + sizeof(T));
    std::memcpy(data.data() + offset, &value, sizeof(T));
}

template <typename T>
void write(std::vector<std::uint8_t>& data, std::size_t offset, T value)
{
    std::memcpy(data.data() + offset, &value, sizeof(T));
}

bool parseChunk(std::span<const std::uint8_t> file, std::size_t offset, Track& track)
{
    const auto serial = read<std::uint32_t>(file, offset + 12);
    const auto vertexCounts = read<std::array<std::uint16_t, 4>>(file, offset + 68);
    /* Opaque and transparent polygon counts for each of the three resolutions. */
    const auto polygonCounts = read<std::array<std::uint16_t, 6>>(file, offset + 76);
    if (!serial || *serial >= track.chunks.size() || !vertexCounts || !polygonCounts)
    {
        return false;
    }

    const std::size_t nextVertices = (*vertexCounts)[0];
    std::vector<Point> vertices(nextVertices + (*vertexCounts)[3]);
    for (std::size_t i = 0; i < vertices.size(); ++i)
    {
        const auto relative = read<std::array<std::int16_t, 3>>(file, offset + 88 + i * 6);
        if (!relative)
        {
            return false;
        }
        const Point& origin = track.chunks[i < nextVertices ? (*serial + 1) % track.chunks.size() : *serial];
        vertices[i] = {
            origin.x + static_cast<float>((*relative)[0]) / RELATIVE_ONE,
            origin.z + static_cast<float>((*relative)[1]) / RELATIVE_ONE,
            origin.y + static_cast<float>((*relative)[2]) / RELATIVE_ONE,
        };
    }

    const std::size_t skipped = std::size_t{(*polygonCounts)[0]} + (*polygonCounts)[1] + (*polygonCounts)[2] + (*polygonCounts)[3];
    const std::size_t polygons = offset + 88 + vertices.size() * 6 + skipped * 8;
    const std::size_t count = std::size_t{(*polygonCounts)[4]} + (*polygonCounts)[5];
    for (std::size_t i = 0; i < count; ++i)
    {
        const auto texture = read<std::int16_t>(file, polygons + i * 8);
        const auto corners = read<std::array<std::uint8_t, 4>>(file, polygons + i * 8 + 4);
        if (!texture || !corners)
        {
            return false;
        }
        GroundPolygon polygon;
        polygon.texture = *texture;
        polygon.opaque = i < (*polygonCounts)[4];
        for (std::size_t corner = 0; corner < 4; ++corner)
        {
            if ((*corners)[corner] >= vertices.size())
            {
                return false;
            }
            polygon.points[corner] = vertices[(*corners)[corner]];
        }
        track.ground.push_back(polygon);
    }
    return true;
}

/* Upward component of the polygon's normal. */
float slope(const GroundPolygon& polygon)
{
    const auto& p = polygon.points;
    const Point a{p[2].x - p[0].x, p[2].z - p[0].z, p[2].y - p[0].y};
    const Point b{p[3].x - p[1].x, p[3].z - p[1].z, p[3].y - p[1].y};
    const float up = a.x * b.y - a.y * b.x;
    const float length = std::hypot(up, a.z * b.y - a.y * b.z, a.x * b.z - a.z * b.x);
    return length > 0.0F ? std::abs(up) / length : 0.0F;
}

/* Extends the marked cells by the given distance. */
std::vector<bool> grow(const std::vector<bool>& marked, std::int32_t columns, std::int32_t rows, std::int32_t distance)
{
    std::vector<bool> result(marked.size());
    for (std::int32_t row = 0; row < rows; ++row)
    {
        for (std::int32_t column = 0; column < columns; ++column)
        {
            if (!marked[static_cast<std::size_t>(row) * static_cast<std::size_t>(columns) + static_cast<std::size_t>(column)])
            {
                continue;
            }
            for (std::int32_t dy = -distance; dy <= distance; ++dy)
            {
                for (std::int32_t dx = -distance; dx <= distance; ++dx)
                {
                    const std::int32_t x = column + dx;
                    const std::int32_t y = row + dy;
                    if (dx * dx + dy * dy <= distance * distance && x >= 0 && x < columns && y >= 0 && y < rows)
                    {
                        result[static_cast<std::size_t>(y) * static_cast<std::size_t>(columns) + static_cast<std::size_t>(x)] = true;
                    }
                }
            }
        }
    }
    return result;
}

}

Track parseTrack(std::span<const std::uint8_t> file)
{
    const auto magic = read<std::array<char, 4>>(file, 0);
    const auto groupCount = read<std::uint32_t>(file, 24);
    const auto chunkCount = read<std::uint32_t>(file, 28);
    if (!magic || *magic != std::array{'T', 'R', 'A', 'C'} || !groupCount || !chunkCount ||
        *groupCount > file.size() / 4 || *chunkCount > file.size() / 12)
    {
        return {};
    }

    Track track;
    for (std::size_t i = 0; i < *chunkCount; ++i)
    {
        const auto position = read<std::array<std::int32_t, 3>>(file, 32 + std::size_t{*groupCount} * 4 + i * 12);
        if (!position)
        {
            return {};
        }
        track.chunks.push_back({
            static_cast<float>((*position)[0]) / FIXED_ONE,
            static_cast<float>((*position)[1]) / FIXED_ONE,
            static_cast<float>((*position)[2]) / FIXED_ONE,
        });
    }
    for (std::size_t group = 0; group < *groupCount; ++group)
    {
        const auto groupOffset = read<std::uint32_t>(file, 32 + group * 4);
        const auto count = groupOffset ? read<std::uint32_t>(file, std::size_t{*groupOffset} + 4) : std::nullopt;
        if (!count || *count > 8)
        {
            return {};
        }
        for (std::size_t i = 0; i < *count; ++i)
        {
            const auto chunkOffset = read<std::uint32_t>(file, std::size_t{*groupOffset} + 12 + i * 4);
            if (!chunkOffset || !parseChunk(file, std::size_t{*groupOffset} + *chunkOffset, track))
            {
                return {};
            }
        }
    }
    return track;
}

Terrain::Terrain(const Track& track)
    : m_chunks(track.chunks)
{
    if (track.ground.empty())
    {
        return;
    }
    float right = std::numeric_limits<float>::lowest();
    float top = right;
    m_left = std::numeric_limits<float>::max();
    m_bottom = m_left;
    for (const GroundPolygon& polygon : track.ground)
    {
        for (const Point& point : polygon.points)
        {
            m_left = std::min(m_left, point.x);
            m_bottom = std::min(m_bottom, point.y);
            right = std::max(right, point.x);
            top = std::max(top, point.y);
        }
    }
    m_left -= static_cast<float>(MARGIN) * CELL;
    m_bottom -= static_cast<float>(MARGIN) * CELL;
    const float columns = (right - m_left) / CELL;
    const float rows = (top - m_bottom) / CELL;
    if (columns * rows > 1000000.0F) /* Real tracks need less than a tenth of this. */
    {
        return;
    }
    m_columns = static_cast<std::int32_t>(columns) + MARGIN + 1;
    m_rows = static_cast<std::int32_t>(rows) + MARGIN + 1;
    const std::size_t size = static_cast<std::size_t>(m_columns) * static_cast<std::size_t>(m_rows);
    m_cover.assign(size, Cover::None);
    m_heights.assign(size, std::numeric_limits<float>::max());
    m_textures.assign(size, -1);

    rasterize(track.ground);
    selectGaps();
    lowerEdges();
    solveHeights();
    pushBelowGround(track.ground);
    spreadTextures();
}

void Terrain::rasterize(const std::vector<GroundPolygon>& ground)
{
    /* Edges used only once are on the side of the ground strip. Polygons there
     * have a partly transparent ridge texture, so take the ground texture from
     * the polygons next to them. */
    using Corner = std::pair<std::int32_t, std::int32_t>;
    const auto corner = [](const Point& point) {
        return Corner{std::lround(point.x * 16.0F), std::lround(point.y * 16.0F)};
    };
    std::map<std::pair<Corner, Corner>, std::int32_t> edges;
    const auto edge = [&](const GroundPolygon& polygon, std::size_t index) {
        const Corner a = corner(polygon.points[index]);
        const Corner b = corner(polygon.points[(index + 1) % 4]);
        return a < b ? std::pair{a, b} : std::pair{b, a};
    };
    for (const GroundPolygon& polygon : ground)
    {
        for (std::size_t i = 0; i < 4; ++i)
        {
            ++edges[edge(polygon, i)];
        }
    }

    const auto touches = [&](const GroundPolygon& polygon, const auto& condition) {
        for (std::size_t i = 0; i < 4; ++i)
        {
            const auto key = edge(polygon, i);
            if (key.first != key.second && condition(key))
            {
                return true;
            }
        }
        return false;
    };
    const auto isSide = [&](const GroundPolygon& polygon) {
        return touches(polygon, [&](const auto& key) { return edges[key] == 1; });
    };
    std::set<std::pair<Corner, Corner>> sideEdges;
    for (const GroundPolygon& polygon : ground)
    {
        for (std::size_t i = 0; i < 4 && isSide(polygon); ++i)
        {
            sideEdges.insert(edge(polygon, i));
        }
    }

    for (const GroundPolygon& polygon : ground)
    {
        const bool scenery = polygon.opaque && slope(polygon) > 0.3F && !isSide(polygon) &&
            touches(polygon, [&](const auto& key) { return sideEdges.contains(key); });

        for (const auto& triangle : {std::array{0, 1, 2}, std::array{0, 2, 3}})
        {
            const Point& a = polygon.points[static_cast<std::size_t>(triangle[0])];
            const Point& b = polygon.points[static_cast<std::size_t>(triangle[1])];
            const Point& c = polygon.points[static_cast<std::size_t>(triangle[2])];
            const float area = (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
            if (std::abs(area) < 0.001F)
            {
                continue;
            }
            const auto cell = [](float value, float origin) {
                return static_cast<std::int32_t>(std::floor((value - origin) / CELL));
            };
            for (std::int32_t row = cell(std::min({a.y, b.y, c.y}), m_bottom); row <= cell(std::max({a.y, b.y, c.y}), m_bottom); ++row)
            {
                for (std::int32_t column = cell(std::min({a.x, b.x, c.x}), m_left); column <= cell(std::max({a.x, b.x, c.x}), m_left); ++column)
                {
                    const float x = m_left + static_cast<float>(column) * CELL;
                    const float y = m_bottom + static_cast<float>(row) * CELL;
                    const float v = ((x - a.x) * (c.y - a.y) - (c.x - a.x) * (y - a.y)) / area;
                    const float w = ((b.x - a.x) * (y - a.y) - (x - a.x) * (b.y - a.y)) / area;
                    if (v < 0.0F || w < 0.0F || v + w > 1.0F)
                    {
                        continue;
                    }
                    const std::size_t index = at(column, row);
                    m_cover[index] = Cover::Ground;
                    m_heights[index] = std::min(m_heights[index], a.z + v * (b.z - a.z) + w * (c.z - a.z) - SINK);
                    if (scenery)
                    {
                        m_textures[index] = polygon.texture;
                    }
                }
            }
        }
    }
}

void Terrain::selectGaps()
{
    std::vector<bool> ground(m_cover.size());
    std::transform(m_cover.begin(), m_cover.end(), ground.begin(), [](Cover cover) { return cover == Cover::Ground; });

    /* Growing and then shrinking the ground closes narrow gaps only. */
    std::vector<bool> outside = grow(ground, m_columns, m_rows, REACH);
    outside.flip();
    outside = grow(outside, m_columns, m_rows, REACH);
    for (std::size_t i = 0; i < m_cover.size(); ++i)
    {
        if (!ground[i] && !outside[i])
        {
            m_cover[i] = Cover::Added;
        }
    }

    std::vector<bool> visited(m_cover.size());
    for (std::size_t start = 0; start < m_cover.size(); ++start)
    {
        const Cover cover = m_cover[start];
        if (visited[start] || cover == Cover::Ground)
        {
            continue;
        }
        std::vector<std::size_t> area{start};
        visited[start] = true;
        bool enclosed = true;
        for (std::size_t next = 0; next < area.size(); ++next)
        {
            const auto column = static_cast<std::int32_t>(area[next] % static_cast<std::size_t>(m_columns));
            const auto row = static_cast<std::int32_t>(area[next] / static_cast<std::size_t>(m_columns));
            for (const auto& [dx, dy] : {std::pair{1, 0}, std::pair{-1, 0}, std::pair{0, 1}, std::pair{0, -1}})
            {
                if (column + dx < 0 || column + dx >= m_columns || row + dy < 0 || row + dy >= m_rows)
                {
                    enclosed = false;
                    continue;
                }
                const std::size_t neighbor = at(column + dx, row + dy);
                if (!visited[neighbor] && m_cover[neighbor] == cover)
                {
                    visited[neighbor] = true;
                    area.push_back(neighbor);
                }
            }
        }
        const bool fill = cover == Cover::Added ? area.size() >= MIN_GAP : enclosed && area.size() <= MAX_HOLE;
        for (const std::size_t index : area)
        {
            m_cover[index] = fill ? Cover::Added : Cover::None;
        }
    }
}

void Terrain::lowerEdges()
{
    /* Cells on the edge of a gap overlap the original ground. Keep them below
     * its lowest nearby point, and smooth, because steep ground makes the
     * heights along the edge jump from cell to cell. */
    const auto neighborhood = [this](const std::vector<float>& heights, auto combine) {
        std::vector<float> result = heights;
        for (std::int32_t row = 1; row + 1 < m_rows; ++row)
        {
            for (std::int32_t column = 1; column + 1 < m_columns; ++column)
            {
                const std::size_t index = at(column, row);
                if (m_cover[index] != Cover::Ground)
                {
                    continue;
                }
                std::array<float, 9> values{};
                std::size_t count = 0;
                for (std::int32_t dy = -1; dy <= 1; ++dy)
                {
                    for (std::int32_t dx = -1; dx <= 1; ++dx)
                    {
                        const std::size_t neighbor = at(column + dx, row + dy);
                        if (m_cover[neighbor] == Cover::Ground)
                        {
                            values[count++] = heights[neighbor];
                        }
                    }
                }
                result[index] = combine(std::span(values.data(), count));
            }
        }
        return result;
    };
    const auto lowest = [](std::span<const float> values) { return *std::min_element(values.begin(), values.end()); };
    const auto average = [](std::span<const float> values) {
        return std::accumulate(values.begin(), values.end(), 0.0F) / static_cast<float>(values.size());
    };
    const std::vector<float> limit = neighborhood(m_heights, lowest);
    m_heights = neighborhood(neighborhood(limit, average), average);
    std::transform(m_heights.begin(), m_heights.end(), limit.begin(), m_heights.begin(), [](float smooth, float low) { return std::min(smooth, low); });
}

void Terrain::solveHeights()
{
    /* Relax towards the average of the neighbors, like a stretched sheet. */
    std::vector<std::size_t> added;
    float total = 0.0F;
    std::size_t count = 0;
    for (std::size_t i = 0; i < m_cover.size(); ++i)
    {
        if (m_cover[i] == Cover::Added)
        {
            added.push_back(i);
        }
        else if (m_cover[i] == Cover::Ground)
        {
            total += m_heights[i];
            ++count;
        }
    }
    for (const std::size_t index : added)
    {
        m_heights[index] = total / static_cast<float>(std::max<std::size_t>(count, 1));
    }
    const auto columns = static_cast<std::size_t>(m_columns);
    for (std::int32_t pass = 0; pass < 1000; ++pass)
    {
        for (const std::size_t index : added) /* The margin keeps neighbors inside the grid. */
        {
            float sum = 0.0F;
            float weight = 0.0F;
            for (const std::size_t neighbor : {index - 1, index + 1, index - columns, index + columns})
            {
                if (m_cover[neighbor] != Cover::None)
                {
                    sum += m_heights[neighbor];
                    weight += 1.0F;
                }
            }
            if (weight > 0.0F)
            {
                m_heights[index] = sum / weight;
            }
        }
    }
}

void Terrain::pushBelowGround(const std::vector<GroundPolygon>& ground)
{
    for (const GroundPolygon& polygon : ground)
    {
        const auto& p = polygon.points;
        for (const float u : {0.0F, 0.25F, 0.5F, 0.75F, 1.0F})
        {
            for (const float v : {0.0F, 0.25F, 0.5F, 0.75F, 1.0F})
            {
                const auto mix = [&](float Point::*axis) {
                    return (1.0F - u) * (1.0F - v) * p[0].*axis + u * (1.0F - v) * p[1].*axis + u * v * p[2].*axis + (1.0F - u) * v * p[3].*axis;
                };
                const float x = (mix(&Point::x) - m_left) / CELL;
                const float y = (mix(&Point::y) - m_bottom) / CELL;
                const auto column = static_cast<std::int32_t>(x); /* The margin keeps the ground inside the grid. */
                const auto row = static_cast<std::int32_t>(y);
                const std::array corners = {at(column, row), at(column + 1, row), at(column + 1, row + 1), at(column, row + 1)};
                if (!isAdded(corners))
                {
                    continue;
                }
                const float s = x - static_cast<float>(column);
                const float t = y - static_cast<float>(row);
                const float height = (1.0F - s) * (1.0F - t) * m_heights[corners[0]] + s * (1.0F - t) * m_heights[corners[1]] +
                    s * t * m_heights[corners[2]] + (1.0F - s) * t * m_heights[corners[3]];
                const float excess = height - (mix(&Point::z) - SINK);
                if (excess > 0.0F)
                {
                    for (const std::size_t index : corners)
                    {
                        m_heights[index] -= excess;
                    }
                }
            }
        }
    }
}

bool Terrain::isAdded(const std::array<std::size_t, 4>& corners) const
{
    const auto is = [this](Cover cover) {
        return [this, cover](std::size_t index) { return m_cover[index] == cover; };
    };
    return std::any_of(corners.begin(), corners.end(), is(Cover::Added)) && std::none_of(corners.begin(), corners.end(), is(Cover::None));
}

void Terrain::spreadTextures()
{
    std::vector<std::size_t> queue;
    for (std::size_t i = 0; i < m_textures.size(); ++i)
    {
        if (m_textures[i] >= 0)
        {
            queue.push_back(i);
        }
    }
    for (std::size_t next = 0; next < queue.size(); ++next)
    {
        const std::size_t index = queue[next];
        const auto column = static_cast<std::int32_t>(index % static_cast<std::size_t>(m_columns));
        const auto row = static_cast<std::int32_t>(index / static_cast<std::size_t>(m_columns));
        for (const auto& [dx, dy] : {std::pair{1, 0}, std::pair{-1, 0}, std::pair{0, 1}, std::pair{0, -1}})
        {
            if (column + dx < 0 || column + dx >= m_columns || row + dy < 0 || row + dy >= m_rows)
            {
                continue;
            }
            const std::size_t neighbor = at(column + dx, row + dy);
            if (m_textures[neighbor] < 0)
            {
                m_textures[neighbor] = m_textures[index];
                queue.push_back(neighbor);
            }
        }
    }
}

bool Terrain::covered(float x, float y) const
{
    const float column = std::round((x - m_left) / CELL);
    const float row = std::round((y - m_bottom) / CELL);
    return column >= 0.0F && row >= 0.0F && column < static_cast<float>(m_columns) && row < static_cast<float>(m_rows) &&
        m_cover[at(static_cast<std::int32_t>(column), static_cast<std::int32_t>(row))] != Cover::None;
}

std::vector<TerrainModel> Terrain::models() const
{
    std::vector<TerrainModel> result;
    for (std::int32_t firstRow = 0; firstRow + 1 < m_rows; firstRow += MODEL_CELLS)
    {
        for (std::int32_t firstColumn = 0; firstColumn + 1 < m_columns; firstColumn += MODEL_CELLS)
        {
            std::vector<std::array<std::size_t, 4>> cells;
            float low = std::numeric_limits<float>::max();
            float high = std::numeric_limits<float>::lowest();
            for (std::int32_t row = firstRow; row < std::min(firstRow + MODEL_CELLS, m_rows - 1); ++row)
            {
                for (std::int32_t column = firstColumn; column < std::min(firstColumn + MODEL_CELLS, m_columns - 1); ++column)
                {
                    const std::array corners = {at(column, row), at(column + 1, row), at(column + 1, row + 1), at(column, row + 1)};
                    if (!isAdded(corners) || m_textures[corners[0]] < 0)
                    {
                        continue;
                    }
                    cells.push_back(corners);
                    for (const std::size_t index : corners)
                    {
                        low = std::min(low, m_heights[index]);
                        high = std::max(high, m_heights[index]);
                    }
                }
            }
            if (cells.empty())
            {
                continue;
            }

            TerrainModel model;
            model.origin = {
                m_left + (static_cast<float>(firstColumn) + 0.5F * static_cast<float>(MODEL_CELLS)) * CELL,
                0.5F * (low + high),
                m_bottom + (static_cast<float>(firstRow) + 0.5F * static_cast<float>(MODEL_CELLS)) * CELL,
            };
            std::map<std::size_t, std::uint8_t> used;
            for (const auto& corners : cells)
            {
                GroundPolygon polygon;
                polygon.texture = m_textures[corners[0]];
                std::array<std::uint8_t, 4> indices{};
                for (std::size_t i = 0; i < 4; ++i)
                {
                    const auto [entry, inserted] = used.try_emplace(corners[i], static_cast<std::uint8_t>(model.vertices.size()));
                    if (inserted)
                    {
                        const std::size_t columns = static_cast<std::size_t>(m_columns);
                        model.vertices.push_back({
                            m_left + static_cast<float>(corners[i] % columns) * CELL - model.origin.x,
                            m_heights[corners[i]] - model.origin.z,
                            m_bottom + static_cast<float>(corners[i] / columns) * CELL - model.origin.y,
                        });
                    }
                    indices[i] = entry->second;
                    polygon.points[i] = model.vertices[entry->second];
                }
                model.polygons.push_back(polygon);
                model.indices.push_back(indices);
            }
            result.push_back(std::move(model));
        }
    }
    return result;
}

void listAllChunks(std::span<std::int16_t> list, std::span<const std::int16_t> visible, std::int32_t chunk, std::span<const Point> chunks)
{
    visible = visible.first(std::min(visible.size(), list.size()));
    auto end = std::copy_if(visible.begin(), visible.end(), list.begin(), [](std::int16_t value) { return value >= 0; });
    if (chunk >= 0 && static_cast<std::size_t>(chunk) < chunks.size())
    {
        const auto first = end;
        for (std::size_t i = 0; i < chunks.size() && end != list.end(); ++i)
        {
            if (std::find(list.begin(), first, static_cast<std::int16_t>(i)) == first)
            {
                *end++ = static_cast<std::int16_t>(i);
            }
        }
        const Point& from = chunks[static_cast<std::size_t>(chunk)];
        const auto distance = [&](std::int16_t index) {
            const Point& to = chunks[static_cast<std::size_t>(index)];
            return std::hypot(to.x - from.x, to.y - from.y);
        };
        std::stable_sort(first, end, [&](std::int16_t a, std::int16_t b) { return distance(a) < distance(b); });
    }
    std::fill(end, list.end(), std::int16_t{-1});
}

TrackObjects appendTerrain(std::span<const std::uint8_t> models, std::span<const std::uint8_t> instances, std::span<const TerrainModel> terrain)
{
    TrackObjects result{{models.begin(), models.end()}, {instances.begin(), instances.end()}};
    const auto prepare = [](std::vector<std::uint8_t>& block, std::uint16_t type) {
        if (block.size() < BLOCK_HEADER)
        {
            block.assign(BLOCK_HEADER, 0);
            write(block, 4, type);
        }
        return *read<std::uint16_t>(block, 6);
    };
    std::size_t modelCount = prepare(result.models, MODELS_BLOCK);
    std::size_t instanceCount = prepare(result.instances, INSTANCES_BLOCK);

    /* The game follows record sizes, so drop padding after the last record. */
    const auto trim = [](std::vector<std::uint8_t>& block, std::size_t count, auto sizeType) {
        std::size_t end = BLOCK_HEADER;
        for (std::size_t i = 0; i < count; ++i)
        {
            const auto size = read<decltype(sizeType)>(block, end);
            if (!size || *size == 0 || *size > block.size() - end)
            {
                return false;
            }
            end += *size;
        }
        block.resize(end);
        return true;
    };
    if (!trim(result.models, modelCount, std::uint32_t{}) || !trim(result.instances, instanceCount, std::uint16_t{}))
    {
        return {{models.begin(), models.end()}, {instances.begin(), instances.end()}};
    }

    for (const TerrainModel& model : terrain)
    {
        if (modelCount >= MAX_MODELS)
        {
            break;
        }
        append(result.instances, std::uint16_t{16});
        append(result.instances, std::uint8_t{1});
        append(result.instances, static_cast<std::uint8_t>(modelCount));
        for (const float value : {model.origin.x, model.origin.z, model.origin.y})
        {
            append(result.instances, static_cast<std::int32_t>(value * FIXED_ONE));
        }

        append(result.models, static_cast<std::uint32_t>(BLOCK_HEADER + model.vertices.size() * 6 + model.polygons.size() * 8));
        append(result.models, static_cast<std::uint16_t>(model.vertices.size()));
        append(result.models, static_cast<std::uint16_t>(model.polygons.size()));
        for (const Point& vertex : model.vertices)
        {
            for (const float value : {vertex.x, vertex.z, vertex.y})
            {
                append(result.models, static_cast<std::int16_t>(std::clamp(std::round(value * RELATIVE_ONE), -32768.0F, 32767.0F)));
            }
        }
        for (std::size_t i = 0; i < model.polygons.size(); ++i)
        {
            append(result.models, model.polygons[i].texture);
            append(result.models, std::int16_t{-1});
            append(result.models, model.indices[i]);
        }
        ++modelCount;
        ++instanceCount;
    }
    write(result.models, 0, static_cast<std::uint32_t>(result.models.size()));
    write(result.models, 6, static_cast<std::uint16_t>(modelCount));
    write(result.instances, 0, static_cast<std::uint32_t>(result.instances.size()));
    write(result.instances, 6, static_cast<std::uint16_t>(instanceCount));
    return result;
}

float thinnestFogDensity(float original, std::int32_t track, std::int32_t playMode)
{
    return track == MONOLITHIC_STUDIOS || playMode == SPLIT_SCREEN ? original : original * FOG_THINNING;
}

std::int32_t extraFogDensity(std::int32_t track, std::int32_t trackPoint, std::int32_t playMode)
{
    if (track != SNOWY_TRACK || playMode == SPLIT_SCREEN)
    {
        return 0;
    }
    const std::int32_t inside = std::min(trackPoint - EXTRA_FOG_FIRST, EXTRA_FOG_LAST - trackPoint);
    return std::clamp(inside / EXTRA_FOG_STEP, 0, EXTRA_FOG_DENSEST);
}

namespace {

Terrain g_terrain;

std::span<const std::uint8_t> guestBlock(std::uint32_t address)
{
    if (address == 0)
    {
        return {};
    }
    const auto* data = static_cast<const std::uint8_t*>(nfsGuestPtr(address));
    std::uint32_t size = 0;
    std::memcpy(&size, data, sizeof(size));
    return {data, size};
}

}

}

extern "C" std::int32_t terrain_load_wrap(std::int32_t track, void* file, std::int32_t size, void* modelsAddress, void* instancesAddress)
{
    using namespace nfs::game;

    static void* memory = nullptr;
    nfs::abi::guestFree(std::exchange(memory, nullptr));
    g_terrain = {};
    if (file == nullptr || size <= 0 || track == MONOLITHIC_STUDIOS)
    {
        return 0;
    }
    g_terrain = Terrain(parseTrack({static_cast<const std::uint8_t*>(file), static_cast<std::size_t>(size)}));

    std::uint32_t models = 0;
    std::uint32_t instances = 0;
    std::memcpy(&models, modelsAddress, sizeof(models));
    std::memcpy(&instances, instancesAddress, sizeof(instances));
    const TrackObjects objects = appendTerrain(guestBlock(models), guestBlock(instances), g_terrain.models());

    memory = nfs::abi::guestAlloc(objects.models.size() + objects.instances.size() + 4);
    if (memory == nullptr)
    {
        return 1;
    }
    auto* data = static_cast<std::uint8_t*>(memory);
    std::copy(objects.models.begin(), objects.models.end(), data);
    std::copy(objects.instances.begin(), objects.instances.end(), data + objects.models.size());
    models = nfsGuestAddr(data);
    instances = nfsGuestAddr(data + objects.models.size());
    std::memcpy(modelsAddress, &models, sizeof(models));
    std::memcpy(instancesAddress, &instances, sizeof(instances));
    return 1;
}

extern "C" void fog_density_wrap(float* thinnest, std::int32_t track, std::int32_t playMode)
{
    *thinnest = nfs::game::thinnestFogDensity(*thinnest, track, playMode);
}

extern "C" std::int32_t extra_fog_wrap(std::int32_t track, std::int32_t trackPoint, std::int32_t playMode)
{
    return nfs::app::g_extraFog ? nfs::game::extraFogDensity(track, trackPoint, playMode) : 0;
}

extern "C" std::int32_t view_chunk_list_wrap(void* list, void* visible, std::int32_t chunk, std::int32_t limit)
{
    using namespace nfs::game;

    /* Split screen and the mirror draw fewer chunks, and so does a track without terrain. */
    const bool all = limit >= 0 && static_cast<std::size_t>(limit) >= MAX_CHUNKS;
    listAllChunks(std::span(static_cast<std::int16_t*>(list), MAX_CHUNKS), std::span(static_cast<const std::int16_t*>(visible), 100), chunk,
        all ? g_terrain.chunks() : std::span<const Point>{});
    return 0;
}
