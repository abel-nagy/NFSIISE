#pragma once

#include <array>
#include <cstdint>
#include <optional>

namespace nfs::glide {

/* Assigns the textures of one triangle batch to a few texture units. The game
 * changes the texture for almost every polygon; with one texture per batch
 * each polygon would need its own draw call. */
class BatchTextures
{
public:
    static constexpr std::uint32_t MAX_SLOTS = 16;

    BatchTextures()
    {
        m_addresses.fill(EMPTY);
    }

    struct Selection
    {
        std::uint32_t slot;
        bool bind; //The texture must be bound to the slot first
    };

    void reset(std::uint32_t slotCount)
    {
        m_addresses.fill(EMPTY);
        m_slotCount = slotCount;
        m_current = 0;
        m_next = 0;
        m_used = 0;
    }

    /* Makes a texture current. Returns nothing when triangles that are not
     * drawn yet may use every slot: draw them, call release() and retry. */
    std::optional<Selection> select(std::uint32_t address)
    {
        for (std::uint32_t slot = 0; slot < m_slotCount; ++slot)
        {
            if (m_addresses[slot] == address)
            {
                return use(slot, false);
            }
        }
        for (std::uint32_t tries = 0; tries < m_slotCount; ++tries)
        {
            const std::uint32_t slot = m_next;
            m_next = (m_next + 1) % m_slotCount;
            if ((m_used & (1U << slot)) == 0)
            {
                m_addresses[slot] = address;
                return use(slot, true);
            }
        }
        return std::nullopt;
    }

    /* All triangles so far are drawn; following ones still use the current texture. */
    void batchDrawn()
    {
        m_used = 1U << m_current;
    }

    /* All triangles so far are drawn and another texture will be selected. */
    void release()
    {
        m_used = 0;
    }

    /* The texture object of this address changed. */
    void forget(std::uint32_t address)
    {
        for (std::uint32_t& bound : m_addresses)
        {
            if (bound == address)
            {
                bound = EMPTY;
            }
        }
    }

private:
    static constexpr std::uint32_t EMPTY = 0xFFFFFFFF; //Texture memory is much smaller

    Selection use(std::uint32_t slot, bool bind)
    {
        m_current = slot;
        m_used |= 1U << slot;
        return Selection{slot, bind};
    }

    std::array<std::uint32_t, MAX_SLOTS> m_addresses;
    std::uint32_t m_slotCount = 1;
    std::uint32_t m_current = 0;
    std::uint32_t m_next = 0;
    std::uint32_t m_used = 0;
};

}
