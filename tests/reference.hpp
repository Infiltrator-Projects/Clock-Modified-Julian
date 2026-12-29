// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstdint>
#include <cstdio>
#include <string>

namespace reference {
inline constexpr char id[] = "modified-julian";
inline constexpr char title[] = "Modified Julian Date Clock";
inline constexpr bool needs_longitude = false;
inline constexpr std::int64_t origin = -3506716800000000LL;

// The test host can afford a wide integer. Move the epoch before any
// division, multiply by the decimal scale, then floor the entire ratio.
struct Reading { std::int64_t scaled; unsigned delay; };
inline Reading observe(std::int64_t us, bool fine, double)
{
    constexpr auto day = INT64_C(86400000000);
    const auto units = fine ? 100000 : 1000;
    const __int128_t value = (static_cast<__int128_t>(us) - origin) * units;
    auto q = value / day;
    if (value % day < 0) --q;
    const auto left = (q+1)*day - value;
    const auto ms = (left + units*1000 - 1)/(units*1000);
    return {static_cast<std::int64_t>(q),static_cast<unsigned>(ms)};
}

inline std::string display(Reading value, bool fine, bool vertical)
{
    const auto v = value.scaled;
    const auto mag = static_cast<unsigned long long>(v < 0 ? -v : v);
    const auto units = fine ? 100000U : 1000U;
    char text[48];
    std::snprintf(text,sizeof text,"MJD%c%s%llu.%0*llu",vertical?'\n':' ',
        v < 0 ? "-" : "",mag/units,fine?5:3,mag%units);
    return text;
}
} // namespace reference
