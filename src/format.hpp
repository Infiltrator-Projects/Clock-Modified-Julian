// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "clock.hpp"
#include <cstddef>
#include <span>

namespace mjd {
[[nodiscard]] constexpr unsigned digits(std::uint32_t value) noexcept
{
    unsigned count = 1;
    while (value >= 10) { ++count; value /= 10; }
    return count;
}

// The maximum magnitude of the scaled reading is below 1.1e13.
// Split its absolute value once so that -0.500 keeps its minus sign.
template<unsigned Scale>
[[nodiscard]] constexpr bool write(std::int64_t us, bool vertical,
                                   std::span<char> out, std::size_t *length) noexcept
{
    constexpr unsigned places = Scale == 1000 ? 3 : 5;
    const auto value = Grid<Scale>::reading(us);
    const bool negative = value < 0;
    const auto magnitude = static_cast<std::uint64_t>(negative ? -value : value);
    auto day = static_cast<std::uint32_t>(magnitude / Scale);
    auto sub = static_cast<std::uint32_t>(magnitude % Scale);
    const auto point = 4 + static_cast<unsigned>(negative) + digits(day);
    const auto n = point + 1 + places;
    if (out.size() <= n) return false;
    out[0] = 'M'; out[1] = 'J'; out[2] = 'D'; out[3] = vertical ? '\n' : ' ';
    if (negative) out[4] = '-';
    auto p = point;
    do { out[--p] = static_cast<char>('0' + day % 10); day /= 10; } while (day);
    out[point] = '.';
    for (p = n; p > point+1; sub /= 10)
        out[--p] = static_cast<char>('0' + sub % 10);
    out[n] = '\0';
    if (length) *length = n;
    return true;
}

[[nodiscard]] constexpr bool format(std::int64_t us, bool fine, bool vertical,
                                    std::span<char> out, std::size_t *length) noexcept
{
    return fine ? write<100000>(us, vertical, out, length)
                : write<1000>(us, vertical, out, length);
}
} // namespace mjd
