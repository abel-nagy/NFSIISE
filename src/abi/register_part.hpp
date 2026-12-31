#pragma once

#include <cstdint>
#include <cstring>
#include <type_traits>

namespace nfs::abi {

/* An 8 or 16 bit part (al, ah, ax...) of a 32-bit guest register, for a union
 * with that register. Writes store the whole register: the CPU cannot forward
 * a narrow store to the wider load of the full register that usually follows
 * (mov bl, [x] / mov ecx, [ebx*4]) and would stall there. */
template<typename T, unsigned SHIFT>
struct RegisterPart
{
    std::uint32_t whole;

    RegisterPart(const RegisterPart&) = default;

    [[gnu::always_inline]] operator T() const
    {
        std::uint32_t value;
        std::memcpy(&value, &whole, sizeof(value));
        return static_cast<T>(value >> SHIFT);
    }

    [[gnu::always_inline]] RegisterPart& operator=(const T part)
    {
        constexpr std::uint32_t MASK = static_cast<std::uint32_t>(static_cast<std::make_unsigned_t<T>>(-1)) << SHIFT;
        std::uint32_t value;
        std::memcpy(&value, &whole, sizeof(value));
        value = (value & ~MASK) | (static_cast<std::uint32_t>(static_cast<std::make_unsigned_t<T>>(part)) << SHIFT);
        std::memcpy(&whole, &value, sizeof(value));
        return *this;
    }

    [[gnu::always_inline]] RegisterPart& operator=(const RegisterPart& other)
    {
        return *this = static_cast<T>(other);
    }
};

}
