/**
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <functional>
#include <initializer_list>
#include <type_traits>
#include <utility>

#include <cstddef>

// Type-safe bit-flag set for scoped enums.
//
// The enum keeps representing a single value; bit_flags<E> represents a
// combination of them. No operators are overloaded on the enum itself.
//
// enum class Enum { A = 1 << 0, B = 1 << 1, C = 1 << 2 };
//
// bit_flags<Enum> f{Enum::A, Enum::B};
// f |= Enum::C;
// f.unset(Enum::B);
// if (f.has_all(Enum::A | Enum::C)) { ... }
// if (f.is_set(Enum::A)) { ... }
//
// https://voithos.io/articles/type-safe-enum-class-bit-flags/

template<typename T>
    requires std::is_scoped_enum_v<T>
class bit_flags
{
  public:
    using enum_type = T;
    using underlying_type = std::underlying_type_t<enum_type>;

    constexpr bit_flags() noexcept = default;

    constexpr bit_flags(enum_type v) noexcept : flags_{std::to_underlying(v)} {}
    constexpr bit_flags(underlying_type v) noexcept : flags_{v} {}

    constexpr bit_flags(std::initializer_list<enum_type> vs) noexcept
    {
        for (enum_type v : vs)
        {
            flags_ = static_cast<underlying_type>(flags_ | std::to_underlying(v));
        }
    }

    [[nodiscard]] constexpr bool
    is_set(enum_type v) const noexcept
    {
        return has_all(v);
    }

    [[nodiscard]] constexpr bool
    has_all(bit_flags mask) const noexcept
    {
        return (flags_ & mask.flags_) == mask.flags_;
    }

    [[nodiscard]] constexpr bool
    has_any(bit_flags mask) const noexcept
    {
        return (flags_ & mask.flags_) != 0;
    }

    [[nodiscard]] constexpr bool
    any() const noexcept
    {
        return flags_ != 0;
    }

    [[nodiscard]] constexpr bool
    none() const noexcept
    {
        return flags_ == 0;
    }

    constexpr bit_flags&
    set(bit_flags mask) noexcept
    {
        flags_ = static_cast<underlying_type>(flags_ | mask.flags_);
        return *this;
    }

    constexpr bit_flags&
    set(bit_flags mask, bool on) noexcept
    {
        return on ? set(mask) : unset(mask);
    }

    constexpr bit_flags&
    unset(bit_flags mask) noexcept
    {
        flags_ = static_cast<underlying_type>(flags_ & ~mask.flags_);
        return *this;
    }

    constexpr bit_flags&
    toggle(bit_flags mask) noexcept
    {
        flags_ = static_cast<underlying_type>(flags_ ^ mask.flags_);
        return *this;
    }

    constexpr void
    clear() noexcept
    {
        flags_ = 0;
    }

    [[nodiscard]] constexpr enum_type
    unwrap() const noexcept
    {
        return static_cast<enum_type>(flags_);
    }

    [[nodiscard]] constexpr underlying_type
    data() const noexcept
    {
        return flags_;
    }

    [[nodiscard]] constexpr explicit
    operator bool() const noexcept
    {
        return any();
    }

    constexpr bit_flags&
    operator|=(bit_flags rhs) noexcept
    {
        return set(rhs);
    }

    constexpr bit_flags&
    operator&=(bit_flags rhs) noexcept
    {
        flags_ = static_cast<underlying_type>(flags_ & rhs.flags_);
        return *this;
    }

    constexpr bit_flags&
    operator^=(bit_flags rhs) noexcept
    {
        return toggle(rhs);
    }

    friend constexpr bit_flags
    operator|(bit_flags lhs, bit_flags rhs) noexcept
    {
        return lhs |= rhs;
    }

    friend constexpr bit_flags
    operator&(bit_flags lhs, bit_flags rhs) noexcept
    {
        return lhs &= rhs;
    }

    friend constexpr bit_flags
    operator^(bit_flags lhs, bit_flags rhs) noexcept
    {
        return lhs ^= rhs;
    }

    friend constexpr bit_flags
    operator~(bit_flags bf) noexcept = delete ("help: use unset() or toggle()");

    friend constexpr bool operator==(const bit_flags&, const bit_flags&) = default;

  private:
    underlying_type flags_{0};
};

template<typename T> struct std::hash<bit_flags<T>>
{
    [[nodiscard]] constexpr std::size_t
    operator()(bit_flags<T> f) const noexcept
    {
        return std::hash<typename bit_flags<T>::underlying_type>{}(f.data());
    }
};
