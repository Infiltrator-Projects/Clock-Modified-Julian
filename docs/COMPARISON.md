> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Modified Julian Date Clock from C to C++20

Both versions passed the independent display and timing comparisons. The principal gains are in formatting and removal of the libc import. The native timer measurements overlap. See the [forensic review](FORENSIC-AUDIT.md).

## Time per call

Median nanoseconds through the same Common public loader. The ratio is the old median divided by the new median.

| Profile | Operation | 1.0.12 C | 1.0.13 C++20 | Ratio |
| --- | --- | ---: | ---: | ---: |
| Portable | Format · three places | 217.36 | 70.49 | 3.08× |
| Portable | Format · five places | 196.42 | 56.56 | 3.47× |
| Portable | Next tick · three places | 7.10 | 5.22 | 1.36× |
| Portable | Next tick · five places | 7.02 | 5.95 | 1.18× |
| Aggressive | Format · three places | 205.37 | 84.35 | 2.43× |
| Aggressive | Format · five places | 195.95 | 49.98 | 3.92× |
| Aggressive | Next tick · three places | 6.46 | 6.00 | 1.08× |
| Aggressive | Next tick · five places | 6.74 | 6.37 | 1.06× |

## Installed size

The figures count the regular files in each local Debian package in bytes, excluding dpkg metadata and filesystem allocation.

| Profile | Files | 1.0.12 C | 1.0.13 C++20 | Change |
| --- | --- | ---: | ---: | ---: |
| Portable | Module | 14,304 | 13,504 | 5.6% smaller |
| Portable | Module + PDF | 19,126 | 18,903 | 1.2% smaller |
| Aggressive | Module | 14,304 | 13,504 | 5.6% smaller |
| Aggressive | Module + PDF | 19,126 | 18,903 | 1.2% smaller |

## Reproduce

Build [1.0.12](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/tree/c33a22f588e220beb3272388bce2afe777aad309) and this release on the same host. Use `make deb` for portable packages or `make native-deb` for aggressive CPU-specific packages. Extract both packages with `dpkg-deb -x` to separate directories. In the new checkout run the following, adjusting the paths and CPU to suit the host.

```sh
make build/benchmark
taskset -c 2 build/benchmark \
  "old/System/Resources/Clocks/Modified Julian Date Clock.so" \
  "new/System/Resources/Clocks/Modified Julian Date Clock.so"
```

Both modules were rebuilt from their respective source trees using the same compiler on Debian 13 x86-64, GCC 14.2, virtualised Xeon Platinum 8573C. The installed files were extracted after stripping. For each operation the [harness](../tests/benchmark.cpp) warms up with 10,000 calls and alternates the running order over nine pairs of 200,000 calls. It checks batch totals, uses the same timestamps, longitude 145.4° east and locale `en_AU`, and alternates horizontal and vertical layout. Separate [correctness tests](VALIDATION.md) compare individual readings and delays.

Timing varies with CPU and system load. This measures callback execution only. The [results file](../VALIDATION-RESULTS.json) retains the minima, maxima and module hashes.
