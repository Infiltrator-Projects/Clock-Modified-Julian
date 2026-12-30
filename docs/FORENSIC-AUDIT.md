> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Review of Modified Julian Date Clock 1.0.12

The [original README](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/blob/c33a22f588e220beb3272388bce2afe777aad309/README.md), [C source](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/blob/c33a22f588e220beb3272388bce2afe777aad309/src/provider.c), [prior audit](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/blob/c33a22f588e220beb3272388bce2afe777aad309/FORENSIC-AUDIT.json) and published portable package establish the baseline. The release keeps the interface, the installed file names and the original regression data.

## Behaviour

There was no disagreement between 1.0.12 and the independent day-number calculation in these samples. The C provider already handled negative fractional values, including the minus sign on a value between −1 and 0. That earlier correction is retained.

The previous formatter split the day, scaled the phase, called `snprintf` into a temporary buffer and copied it to the caller. The new width check precedes a direct write. Both the formatter and the timer derive their answers from the same exact integer step. No conversion to floating point or decimal rounding is needed. The module no longer imports libc. The timer improvement is small compared with the formatting improvement.

## Verification gap

Running `make audit-authorities` on 1.0.12 reported **0 native fixture checks passed** and exited successfully. Its ordinary `make check` ran 165 fixtures. The new audit runs those fixtures, the contract checks and an independent non-empty model sweep. No live external ephemeris or service is involved.

The reference uses signed 128-bit arithmetic. It moves the origin to MJD zero before multiplication and floors the complete rational expression. It computes the next boundary from that expression and formats the result with the host library. The model sweep checks each of the 200,000 five-decimal steps from MJD −1 inclusive to +1 exclusive, one microsecond before, exactly at and one microsecond after each boundary. Both display precisions and both layouts are tested.

## Delivery

The old source record described an earlier copy of Common. Current provenance is recorded in [SOURCE.md](../SOURCE.md). The package contains only the clock and the illustrated guide. Both build profiles have zero external ELF imports and no declared runtime package requirements. The previous Common pin remains intact.

[Measurements](COMPARISON.md) · [Recorded checks](../FORENSIC-AUDIT.json) · [Reproduction](VALIDATION.md)
