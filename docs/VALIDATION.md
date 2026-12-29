# Verification procedure

From a checkout with the pinned submodule, run these commands.

```sh
sha256sum -c docs/PROVIDER.sha256
sha256sum -c docs/RELEASE.sha256
make -j4 audit-authorities
make -j4 sanitise
```

The audit includes `make check`. To inspect the original, build the harness here, extract the old package and call `build/clock-contract "/absolute/path/to/Modified Julian Date Clock.so" --baseline --model`. Expect zero differences. Baseline mode permits the old behaviour for direct null provider and non-finite arguments in the basic suite.

| Checks per module | Count |
| --- | ---: |
| Original reference and accuracy fixtures | 84 + 81 |
| Daily and signed-limit displays | 346,392 |
| Daily and signed-limit timers | 173,196 |
| Additional model displays | 2,400,000 |
| Additional model timers | 1,200,000 |
| Short-buffer rejections with all output preserved | 528 |
| Calls across eight concurrent threads | 160,000 |

The daily suite covers every second of a UTC day with varying microseconds and a further 22 timestamp cases under nine offsets. Both display modes and both layouts are covered. The direct provider and the Common public loader are tested. The reference comparison uses no implementation headers.

The reference uses signed 128-bit arithmetic. It moves the origin to MJD zero before multiplication and floors the complete rational expression. It computes the next boundary from that expression and formats the result with the host library. The model sweep checks each of the 200,000 five-decimal steps from MJD −1 inclusive to +1 exclusive, one microsecond before, exactly at and one microsecond after each boundary. Both display precisions and both layouts are tested.

## Packaging and limits

The workflow runs `make release`, builds the aggressive package through the generated installer and checks the stripped binaries inside both Debian archives. In a temporary dpkg root it checks transfer from the legacy package, upgrade, removal in both orders and purge. It verifies the PDF against the reviewed copy. The separate sanitizer module exercises the daily suite and never ships.

See the [machine-readable record](../VALIDATION-RESULTS.json) and [workflow](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/actions/workflows/release.yml). The local measurements cover Linux x86-64. They do not cover a live InfiltratorOS desktop, other processors or physical clock accuracy.
