# Modified Julian Date

Modified Julian Date is Julian Date minus 2,400,000.5. The day begins at midnight. The origin is 17 November 1858 at 00:00. See the [US Naval Observatory glossary](https://aa.usno.navy.mil/faq/asa_glossary). This provider uses a POSIX time scale, with 86,400 seconds per day. It models neither leap seconds nor differences between UTC, UT1 and terrestrial time.

## Exact decimal steps

The Unix epoch is MJD 40,587. Let `u` be any signed 64-bit Unix microsecond timestamp and `S` the number of display steps per day. The signed number of completed steps is

```text
step = 86,400,000,000 / S
reading = 40,587 × S + floor(u / step)
```

| Seconds enabled | S | Step in microseconds | Delay in milliseconds |
| --- | ---: | ---: | ---: |
| No | 1,000 | 86,400,000 | 1 to 86,400 |
| Yes | 100,000 | 864,000 | 1 to 864 |

The two divisions for the step sizes are exact. Taking the floor first keeps the epoch shift small enough for both signed limits. C++ division truncates towards zero, so a negative remainder requires one further decrement. For example, one microsecond before MJD zero the five-place reading is `MJD -0.00001`. Half a day earlier than the origin reads `MJD -0.500` with seconds hidden. The sign belongs to the entire scaled value.

For a non-negative remainder `r = u mod step`, the delay is `ceil((step − r) / 1,000)` milliseconds. At a boundary the full next step remains. This delay is a duration and can be returned even at the final representable timestamp. A caller that adds it to a timestamp must check the result for overflow.

Local offsets, languages and coordinates have no bearing on a day number. The provider uses a decimal point and fixed fractional width in both layouts. Vertical mode replaces only the space following `MJD` with a line break.
