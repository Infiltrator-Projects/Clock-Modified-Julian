// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstdint>

namespace mjd {
inline constexpr std::int64_t epoch = 40'587;
inline constexpr std::int64_t day_us = 86'400'000'000;

// Both decimal grids have an integral number of microseconds per step.
// Divide before shifting epochs. Adding 40,587 days to the raw instant
// would overflow near INT64_MAX.
template<unsigned Scale>
struct Grid {
    static_assert(Scale == 1000 || Scale == 100000);
    static constexpr auto step = day_us / Scale;
    static_assert(day_us % Scale == 0 && step % 1000 == 0);

    [[nodiscard]] static constexpr std::int64_t reading(std::int64_t us) noexcept
    {
        const auto ticks = us / step - (us % step < 0);
        return ticks + epoch * Scale;
    }

    // At an exact boundary the entire next interval is still ahead.
    // The timer returns a duration, even at the last representable instant.
    [[nodiscard]] static constexpr std::uint32_t delay(std::int64_t us) noexcept
    {
        const auto remainder = us % step;
        const auto elapsed = remainder < 0 ? remainder + step : remainder;
        return static_cast<std::uint32_t>(step / 1000 - elapsed / 1000);
    }
};

[[nodiscard]] constexpr std::uint32_t next_tick(std::int64_t us, bool fine) noexcept
{
    return fine ? Grid<100000>::delay(us) : Grid<1000>::delay(us);
}

static_assert(Grid<1000>::reading(-epoch * day_us) == 0);
static_assert(Grid<100000>::reading(-epoch * day_us - 1) == -1);
static_assert(Grid<100000>::reading(-1) == 4058699999LL);
static_assert(Grid<1000>::reading(0) == 40587000);
static_assert(next_tick(-1, false) == 1 && next_tick(0, false) == 86400);
static_assert(next_tick(863000, true) == 1 && next_tick(864000, true) == 864);
} // namespace mjd
