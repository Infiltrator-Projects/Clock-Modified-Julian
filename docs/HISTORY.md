# Modified Julian Date Clock — history and practice

[Reference manual](GUIDE.pdf) · [Calculation model](MODEL.md) · [Validation](VALIDATION.md)

- [Modified Julian Date](#article-40)
- [A continuous day count](#article-42)
- [Unix time](#article-32)
- [A clock for the stars](#article-33)
- [Annotated sources](#annotated-sources)

<a id="article-40"></a>

## Modified Julian Date

> The two parts of the subtraction do different jobs. Removing 2,400,000 shortens a number routinely written in observation logs. Removing another half-day moves the date boundary from noon to midnight. Forgetting the second part creates a twelve-hour error. [(1)](https://www.iau.org/static/publications/IB81.pdf#page=23) [(2)](https://www.nist.gov/pml/time-and-frequency-division/timekeeping-and-clocks-faqs)

| Date or term | Context |
|---|---|
| 17 November 1858 | At midnight on this Gregorian date MJD is zero. The date follows from a convenient subtraction. It is not the date on which a standards committee or satellite programme began using the notation. [(3)](https://www.itu.int/dms_pubrec/itu-r/rec/tf/R-REC-TF.457-2-199710-I%21%21PDF-E.pdf#page=1) |
| Satellite tracking | Smithsonian Astrophysical Observatory reports used the abbreviated day coordinate for epochs of orbital elements. Their description explicitly specifies the subtraction and the meaning of the elements. [(4)](https://ntrs.nasa.gov/api/citations/19660026794/downloads/19660026794.pdf#page=5) |
| 1970–1997 | Successive versions of the international radio recommendation TF.457 established a common reference for time signals and standard-frequency services. [(3)](https://www.itu.int/dms_pubrec/itu-r/rec/tf/R-REC-TF.457-2-199710-I%21%21PDF-E.pdf#page=1) |
| 1997 | The IAU recommended MJD where a midnight boundary was convenient and advised writers to specify the definition when ambiguity was possible. [(1)](https://www.iau.org/static/publications/IB81.pdf#page=23) |
| Present data products | Earth-orientation work combines a day coordinate with measured or predicted quantities such as the difference between UT1 and UTC. The column headings, units and forecast status are part of the data. [(5)](https://datacenter.iers.org/productMetadata.php?id=6) |

### Why ground stations needed an epoch

A list of orbital elements describes a moving object at a specified time. The Smithsonian material describes reducing Baker–Nunn camera observations to mean elements. Knowing when those elements apply matters as much as the number of decimal places. A mean orbit and an instantaneous osculating orbit are different descriptions even if they bear the same epoch. [(4)](https://ntrs.nasa.gov/api/citations/19660026794/downloads/19660026794.pdf#page=5)

### Three reference points

| Date or term | Context |
|---|---|
| MJD 0 | JD 2400000.5. The beginning of 17 November 1858 at the reference meridian on the stated scale. [(3)](https://www.itu.int/dms_pubrec/itu-r/rec/tf/R-REC-TF.457-2-199710-I%21%21PDF-E.pdf#page=1) |
| MJD 40587 | JD 2440587.5. This connects the day count with the Unix epoch and gives a simple test for unit errors. [(6)](https://aa.usno.navy.mil/faq/JD_formula.html) [(7)](https://man7.org/linux/man-pages/man2/time.2.html) |
| MJD 51544.5 | JD 2451545.0. The half-day belongs to noon on 1 January 2000 here. Naming a physical astronomical epoch additionally requires a scale. [(8)](https://www.astronomy.ohio-state.edu/pogge.1/Ast350/timesys.html) |

### Two sites and one entry

An observatory in Victoria may date a local notebook on the morning following a colleague’s evening entry in Europe. If their timestamps refer to one instant on a common scale, the MJD values agree. Adding eleven hours for daylight saving before forming MJD would silently turn a local representation into a different physical time. Retain the local date for the notebook and the common coordinate for the comparison.

### Reading an abbreviated column

Suppose a column records 60000.75 with a definition of JD minus 2400000.5. Recover JD 2460001.25. The fraction in MJD places the reading eighteen nominal hours after midnight. If the exporter instead subtracted only 2400000, the same printed digits describe an instant half a day earlier. Read the definition before accepting the column name. [(1)](https://www.iau.org/static/publications/IB81.pdf#page=23)

The coarse display spans 86.4 seconds per step, the fine display 0.864. For negative dates use the preceding boundary. An instant slightly before MJD zero falls in a negative interval even if truncation towards zero would display zero. The resource assumes nominal 86,400-second days. For an Earth-rotation series retain its own time-scale and uncertainty information. [(5)](https://datacenter.iers.org/productMetadata.php?id=6)

<a id="article-42"></a>

## A continuous day count

Related system · [Clock-Julian](https://github.com/Infiltrator-Projects/Clock-Julian/blob/main/docs/GUIDE.pdf)

> On a civil calendar the day after a reform may carry a number eleven higher than the day before. To compare two eclipse reports one wants the actual interval. A continuous count makes that interval visible even when the observers dated their work in different calendars. [(9)](https://eclipse.gsfc.nasa.gov/SEhelp/calendars.html) [(1)](https://www.iau.org/static/publications/IB81.pdf#page=23)

| Date or term | Context |
|---|---|
| 1583 | Joseph Justus Scaliger set several historical chronologies on a common framework of years called the Julian Period. The construction predated the modern convention of numbering individual days. [(9)](https://eclipse.gsfc.nasa.gov/SEhelp/calendars.html) |
| 1849 | John Herschel described a continuous reckoning in days for astronomy. The reference meridian in his account differs from the subsequent Greenwich convention. [(10)](https://spsweb.fltops.jpl.nasa.gov/portaldataops/mpg/MPG_Docs/MPG%20Book/Release/Chapter2-TimeScales.pdf#page=4) |
| Late nineteenth century | Astronomers increasingly adopted Julian Dates. Greenwich became the international meridian of reference, and the noon origin survived the spread of midnight civil reckoning. [(10)](https://spsweb.fltops.jpl.nasa.gov/portaldataops/mpg/MPG_Docs/MPG%20Book/Release/Chapter2-TimeScales.pdf#page=4) [(11)](https://www.rmg.co.uk/royal-observatory/attractions/airy-transit-circle-telescope) |
| Space age | Satellite tracking and other operations also used a shorter count turning at midnight. Retaining the name of the coordinate became essential to interpreting the number. [(4)](https://ntrs.nasa.gov/api/citations/19660026794/downloads/19660026794.pdf#page=5) |
| 1997 | The International Astronomical Union’s 23rd General Assembly recommended explicit conventions for recording JD and MJD, with a warning to define the latter in doubtful cases. [(1)](https://www.iau.org/static/publications/IB81.pdf#page=23) |

### Why start in 4713 BCE?

In Julian arithmetic the weekdays and leap positions recur over 28 years. A lunar table had a 19-year cycle and an indiction a 15-year one. These pairwise coprime lengths give 7,980 distinct combinations before the pattern repeats. Scaliger chose a starting year in which the indices came together at one. The epoch was constructed for chronology. It records no supposed observation in prehistory. [(9)](https://eclipse.gsfc.nasa.gov/SEhelp/calendars.html)

### Reading a night’s observations

| Date or term | Context |
|---|---|
| Greenwich noon | The JD integer changes. Day zero begins at noon on 1 January 4713 BCE on the proleptic Julian calendar, astronomical year −4712. The number itself is independent of any later national reform. [(1)](https://www.iau.org/static/publications/IB81.pdf#page=23) |
| Greenwich midnight | The fraction is one half. At the beginning of 1 January 1970 the value on the clock’s scale is 2440587.5. [(6)](https://aa.usno.navy.mil/faq/JD_formula.html) |
| An overseas site | An observer’s night can straddle Greenwich noon. The noon origin often keeps one European observing night under the same integer, but that convenience depends on longitude. [(10)](https://spsweb.fltops.jpl.nasa.gov/portaldataops/mpg/MPG_Docs/MPG%20Book/Release/Chapter2-TimeScales.pdf#page=4) |

### A Julian date is not a Julian calendar label

The Gregorian date 1 January 2000 at noon corresponds here to JD 2451545.0. The same instant may also be described with a Julian civil date. An archive that calls the ordinal day of a year a “Julian day” introduces another usage. A three-digit position that resets each January lacks the continuous epoch. Keep the original column definition with any import. [(1)](https://www.iau.org/static/publications/IB81.pdf#page=23) [(6)](https://aa.usno.navy.mil/faq/JD_formula.html)

### What fraction did the observer mean?

A separation of 0.125 day gives three nominal hours. At the fine resolution of this resource, 0.00001 day spans 0.864 seconds. The displayed value marks the lower edge of an interval. Extra digits in an exported file cannot recover the original instant.

For precise work, name the time argument. Earth rotation time, terrestrial time and barycentric dynamical time answer different physical questions. A JD without a time scale can be ambiguous even if its arithmetic is exact. The clock divides a uniform Unix-like coordinate into days. It supplies no ephemeris or Earth-orientation correction. [(8)](https://www.astronomy.ohio-state.edu/pogge.1/Ast350/timesys.html) [(5)](https://datacenter.iers.org/productMetadata.php?id=6)

<a id="article-32"></a>

## Unix time

Related system · [Clock-Unix](https://github.com/Infiltrator-Projects/Clock-Unix/blob/main/docs/GUIDE.pdf)

> Zero on a Unix clock is a design choice. Early Unix did not even use the combination of origin and units now familiar from a file timestamp. The history of this number explains both why it travelled so well and where it stops describing physical elapsed time. [(12)](https://www.tuhs.org/Archive/Distributions/Research/Dennis_v1/1stEdman.html) [(7)](https://man7.org/linux/man-pages/man2/time.2.html)

| Date or term | Context |
|---|---|
| 1971 | The first UNIX Programmer’s Manual described time in sixtieths of a second from the beginning of 1971. Its authors noticed that a 32-bit counter would last only about two and a half years at that rate. [(13)](https://www.tuhs.org/Archive/Distributions/Research/Dennis_v2/v2man.pdf#page=170) [(12)](https://www.tuhs.org/Archive/Distributions/Research/Dennis_v1/1stEdman.html) |
| Early revisions | The origin was moved more than once. The historical note accompanying the first manual dates the change to full seconds measured from New Year 1970 to 1973. [(12)](https://www.tuhs.org/Archive/Distributions/Research/Dennis_v1/1stEdman.html) |
| 1972 | The modern UTC adjustment system came into use. The Unix origin thus predates the present way of keeping UTC close to Earth rotation with leap seconds. [(14)](https://www.nist.gov/pml/time-and-frequency-division/popular-links/walk-through-time/walk-through-time-world-time-scales) [(15)](https://www.nist.gov/pml/time-and-frequency-division/time-realization/leap-seconds) |
| Standardisation | The POSIX convention maps civil days to 86,400 nominal seconds. Implementations can differ in how they handle the instant of an adjustment. [(7)](https://man7.org/linux/man-pages/man2/time.2.html) [(16)](https://datatracker.ietf.org/doc/rfc7164/) |
| 2038 boundary | A signed 32-bit seconds field reaches 2,147,483,647 at 03:14:07 UTC on 19 January 2038. One second later the value requires a wider signed representation. [(7)](https://man7.org/linux/man-pages/man2/time.2.html) |

### Why a counter became a civil convention

A number fits a file attribute, crosses a network and sorts without translating month names. A human reader still needs its unit, origin and zone rules. As machines in different countries began exchanging records, the distinction between the stored number and the locally displayed wall time became visible in log files and archives. [(7)](https://man7.org/linux/man-pages/man2/time.2.html)

### One second, several labels

| Date or term | Context |
|---|---|
| Greenwich | At the epoch a UTC clock reads 00:00 on 1 January 1970. |
| UTC−05:00 | The same instant reads 19:00 on 31 December 1969. A previous local year does not make the timestamp negative. |
| UTC+10:00 | At this fixed offset the reading is 10:00 on 1 January. These examples use supplied offsets, without asserting a city’s historical rule. |

### Interpreting the extra second

On a positive leap-second day a UTC clock can label a second 23:59:60. A uniform Unix mapping lacks a distinct position for all 86,401 labelled seconds. Systems may repeat a value, step a clock or distribute the adjustment over a longer interval. Comparing records from different systems near such a boundary requires their time policies. A sequence number or a separate monotonic measurement may establish an order lost by the wall clock. [(15)](https://www.nist.gov/pml/time-and-frequency-division/time-realization/leap-seconds) [(16)](https://datatracker.ietf.org/doc/rfc7164/)

### Three tests for an archive

First, check the unit. The number 1,000 denotes 16 minutes 40 seconds after the origin in seconds but only one second in milliseconds. Second, test a negative fraction. One microsecond before the origin belongs to second −1. Truncation towards zero mislabels it as 0. Third, pass a value just beyond the signed 32-bit limit through every storage and display layer. A wide clock can feed a narrower interchange field. [(7)](https://man7.org/linux/man-pages/man2/time.2.html)

The provider accepts a microsecond coordinate and prints its containing whole second. Its output is unaffected by local offset, language and the seconds switch. Converting back yields an interval of a million possible input microseconds. The counter preserves order between different seconds without promising an order within one.

<a id="article-33"></a>

## A clock for the stars

Related system · [Clock-Sidereal](https://github.com/Infiltrator-Projects/Clock-Sidereal/blob/main/docs/GUIDE.pdf)

> A meridian telescope waits for the sky to come to it. When a star crosses the local meridian at upper transit, its right ascension and the corresponding local sidereal time coincide. An observing list in right ascension can therefore serve as a timetable. [(17)](https://aa.usno.navy.mil/faq/GAST) [(18)](https://aa.usno.navy.mil/data/siderealtime)

| Date or term | Context |
|---|---|
| Meridian astronomy | Observers timed successive transits to relate a clock to the rotation of the Earth. A stable clock could carry the result from one observation to the next. [(11)](https://www.rmg.co.uk/royal-observatory/attractions/airy-transit-circle-telescope) [(19)](https://www.rmg.co.uk/collections/objects/rmgc-object-79668) |
| 1851 | The Airy Transit Circle began observations at Greenwich. Its line of sight linked a physical instrument, an observing programme and a reference for longitude. [(11)](https://www.rmg.co.uk/royal-observatory/attractions/airy-transit-circle-telescope) |
| 1884 | The international meridian conference selected the Greenwich meridian through the instrument. Sidereal time at another site still required its own longitude. [(11)](https://www.rmg.co.uk/royal-observatory/attractions/airy-transit-circle-telescope) |
| Modern astronomy | Mean and apparent sidereal coordinates distinguish the choice of equinox. Modern reference systems can also describe Earth rotation through an angle measured from a celestial intermediate origin. [(17)](https://aa.usno.navy.mil/faq/GAST) [(20)](https://iers-conventions.obspm.fr/archive/2003/tn32.pdf#page=51) |

### A clock that displays degrees

A sidereal angle clock preserved by Royal Museums Greenwich shows the Earth’s rotation in angular units. That saves a conversion for an observer reducing results in degrees. The division into twenty-four hours and the division into 360 degrees describe one turn. One hour corresponds to fifteen degrees and one second of time to fifteen arcseconds of angle. [(19)](https://www.rmg.co.uk/collections/objects/rmgc-object-79668)

### Why the stars gain time

Earth moves along its orbit while it rotates. Returning a distant direction to the meridian takes about 23 hours 56 minutes of ordinary mean solar time. Reaching the Sun again takes additional rotation. The daily gain accumulates through the seasons, changing which constellations can be observed at a familiar evening hour. [(17)](https://aa.usno.navy.mil/faq/GAST)

### From Greenwich to an observing site

| Date or term | Context |
|---|---|
| Greenwich | At the model’s reference noon on 1 January 2000 the sidereal reading is about 18:41:50. Greenwich is a specific longitude, not a default for missing data. |
| 15° east | The local meridian is one sidereal hour ahead. The same instant reads about 19:41:50. |
| 30° west | Subtract two hours to obtain about 16:41:50. A negative result near zero wraps into the previous part of the dial. [(18)](https://aa.usno.navy.mil/data/siderealtime) |

### Using the result at a telescope

At local sidereal time 10 hours a star of right ascension 9 hours has an hour angle of one hour west of the meridian. A star of right ascension 11 hours is still to the east. Expressed in degrees the first displacement is 15°. Whether the target is above the horizon also depends on declination and the observer’s latitude. The same clock reading at two latitudes describes different visible skies. [(17)](https://aa.usno.navy.mil/faq/GAST) [(18)](https://aa.usno.navy.mil/data/siderealtime)

### Why precision work needs another step

The mean equinox omits the short-period nutation terms that enter apparent sidereal time. Their difference is the equation of the equinoxes. Earth rotation itself is measured through UT1. A calculation using a UTC-like count in place of UT1 also misses the changing difference distributed in Earth-orientation bulletins. [(17)](https://aa.usno.navy.mil/faq/GAST) [(5)](https://datacenter.iers.org/productMetadata.php?id=6)

This resource uses a compact linear approximation. Its longitude correction is explicit and its reference value is a numerical anchor. It has no independent precession, nutation or Earth-orientation service. When comparing with an observatory publication, match the kind of sidereal time, reference frame, date and sign of longitude before judging a discrepancy. [(20)](https://iers-conventions.obspm.fr/archive/2003/tn32.pdf#page=51) [(17)](https://aa.usno.navy.mil/faq/GAST)

## Annotated sources

1. [International Astronomical Union · Resolution B1 of the 23rd General Assembly](https://www.iau.org/static/publications/IB81.pdf#page=23) — Definitions and recommended notation for JD and MJD.
2. [NIST · Timekeeping and clocks FAQs](https://www.nist.gov/pml/time-and-frequency-division/timekeeping-and-clocks-faqs) — Epochs, fractions of days and elapsed intervals.
3. [ITU-R TF.457-2 · Use of the modified Julian date](https://www.itu.int/dms_pubrec/itu-r/rec/tf/R-REC-TF.457-2-199710-I%21%21PDF-E.pdf#page=1) — Time signals, reference frequencies and the midnight origin.
4. [Smithsonian Astrophysical Observatory · Orbital information, NASA archive](https://ntrs.nasa.gov/api/citations/19660026794/downloads/19660026794.pdf#page=5) — An operational example from satellite tracking and orbit reduction.
5. [International Earth Rotation and Reference Systems Service · Bulletin A](https://datacenter.iers.org/productMetadata.php?id=6) — Earth orientation observations, forecasts and product metadata.
6. [US Naval Observatory · Converting between Julian dates and Gregorian calendar dates](https://aa.usno.navy.mil/faq/JD_formula.html) — Conversion algorithms and worked examples.
7. [Linux man-pages · time(2)](https://man7.org/linux/man-pages/man2/time.2.html) — Definition of the epoch, overflow and time_t.
8. [Ohio State University, Richard Pogge · A brief note on time systems](https://www.astronomy.ohio-state.edu/pogge.1/Ast350/timesys.html) — Choosing and declaring the underlying time scale.
9. [L. E. Doggett · Calendars and Their History, NASA Eclipse Web Site](https://eclipse.gsfc.nasa.gov/SEhelp/calendars.html) — The Islamic lunar year alongside other civil and religious calendars.
10. [NASA Jet Propulsion Laboratory · Time scales, chapter 2](https://spsweb.fltops.jpl.nasa.gov/portaldataops/mpg/MPG_Docs/MPG%20Book/Release/Chapter2-TimeScales.pdf#page=4) — The Herschel convention, Greenwich datum and astronomical coordinates.
11. [Royal Museums Greenwich · Airy Transit Circle](https://www.rmg.co.uk/royal-observatory/attractions/airy-transit-circle-telescope) — Meridian observation, instrument history and the 1884 reference.
12. [The Unix Heritage Society · First edition UNIX manual, 1971](https://www.tuhs.org/Archive/Distributions/Research/Dennis_v1/1stEdman.html) — Original system manual and retrospective account of epoch changes.
13. [UNIX Programmer’s Manual · First edition facsimile](https://www.tuhs.org/Archive/Distributions/Research/Dennis_v2/v2man.pdf#page=170) — The original time system call in sixtieths of a second.
14. [NIST · A Walk Through Time, world time scales](https://www.nist.gov/pml/time-and-frequency-division/popular-links/walk-through-time/walk-through-time-world-time-scales) — The atomic second and international timekeeping.
15. [NIST · Leap second and UT1–UTC information](https://www.nist.gov/pml/time-and-frequency-division/time-realization/leap-seconds) — Historical adjustments and the difference between rotation and atomic time.
16. [IETF RFC 7164 · RTP and leap seconds](https://datatracker.ietf.org/doc/rfc7164/) — What happens when different clocks represent a leap second.
17. [US Naval Observatory · Computing approximate sidereal time](https://aa.usno.navy.mil/faq/GAST) — Mean and apparent sidereal time and the equation of the equinoxes.
18. [US Naval Observatory · Sidereal time service](https://aa.usno.navy.mil/data/siderealtime) — Coordinate conventions and example locations.
19. [Royal Museums Greenwich · Sidereal angle clock](https://www.rmg.co.uk/collections/objects/rmgc-object-79668) — A surviving instrument that presents rotation as an angle.
20. [IERS Conventions · International Earth Rotation and Reference Systems Service](https://iers-conventions.obspm.fr/archive/2003/tn32.pdf#page=51) — Celestial and terrestrial reference systems and the Earth rotation angle.
