#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

namespace nfs::glide {

/* The textures of one paletted picture, one per palette it is drawn with. The
 * game draws the same picture with several palettes in every frame; with one
 * texture each change of the palette would need a new upload. */
class PaletteImages
{
public:
    static constexpr std::uint32_t MAX_IMAGES = 8;

    struct Choice
    {
        std::uint32_t texture; //0: the caller has to create one
        bool ready; //The texture already has the picture in this palette
    };

    /* Makes a palette (not 0) current. texture: the texture used until now, or 0. */
    Choice select(std::uint32_t texture, std::uint64_t palette)
    {
        if (m_palette == palette && texture != 0)
        {
            return Choice{texture, true};
        }
        if (m_palette != NO_PALETTE && texture != 0)
        {
            m_others.push_back(Image{texture, m_palette});
            texture = 0;
        }
        m_palette = palette;

        auto found = std::find_if(m_others.begin(), m_others.end(), [palette](const Image& image) { return image.palette == palette; });
        const bool ready = found != m_others.end();
        if (!ready && m_others.size() >= MAX_IMAGES)
        {
            found = m_others.begin();
        }
        if (found != m_others.end())
        {
            texture = found->texture;
            m_others.erase(found);
        }
        return Choice{texture, ready};
    }

    /* The picture changed: no texture is ready any more. Returns the ones that
     * are not current, to delete them. */
    std::vector<std::uint32_t> release()
    {
        std::vector<std::uint32_t> textures;
        for (const Image& image : m_others)
        {
            textures.push_back(image.texture);
        }
        m_others.clear();
        m_palette = NO_PALETTE;
        return textures;
    }

private:
    static constexpr std::uint64_t NO_PALETTE = 0;

    struct Image
    {
        std::uint32_t texture;
        std::uint64_t palette;
    };

    std::vector<Image> m_others; //Not current, the longest unused one first
    std::uint64_t m_palette = NO_PALETTE; //Of the current texture
};

}
