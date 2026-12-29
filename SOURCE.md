# Source history

The Modified Julian Date Clock originally came from [Common 1.19.78](https://github.com/Infiltrator-Projects/Libraries/tree/8d60662114e3052380f6f88ad3cacd9732ae7131) at `resources/temporal/src/clocks/julian-clock.c`. Its earlier [source record](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/blob/c33a22f588e220beb3272388bce2afe777aad309/SOURCE.md), [extraction manifest](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/blob/c33a22f588e220beb3272388bce2afe777aad309/SOURCE-MANIFEST.json) and [validation record](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/blob/c33a22f588e220beb3272388bce2afe777aad309/VALIDATION-RESULTS.json) describe the historical extraction.

Version 1.0.13 replaces the [1.0.12 C implementation](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/blob/c33a22f588e220beb3272388bce2afe777aad309/src/provider.c) with [the C++20 provider](src/provider.cpp). The [four regression files](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/tree/c33a22f588e220beb3272388bce2afe777aad309/tests) retain their original contents. The public entry points, stable ID, resource name, installed locations and licence are preserved.

The [manifest](SOURCE-MANIFEST.json) records the source and package identities. The build uses the [Common 1.19.98 revision](https://github.com/Infiltrator-Projects/Libraries/tree/d86d4861c71677421f9e2ce2eb9899d02f3164ed) already pinned by the previous release. No Common source or submodule revision changed. The installed module has no dynamic imports.

## Reproduction

Follow the [build steps](README.md#build-and-test) from a Git checkout. Compare the [provider checksums](docs/PROVIDER.sha256) and [release inputs](docs/RELEASE.sha256) with `sha256sum --check`. Every Debian control record includes the source revision, Common revision, profile, optimisation flags and module digest. Follow the [comparison procedure](docs/COMPARISON.md) for a paired test on the same host.
