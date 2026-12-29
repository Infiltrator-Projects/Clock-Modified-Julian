# Provider architecture

A compatible application discovers `modified-julian` through the existing Common v1 interface. It supplies the instant, display settings and context on each call. Missing providers are unavailable. The application must load the requested ID and honour failures.

| File | Responsibility |
| --- | --- |
| [provider.cpp](../src/provider.cpp) | C linkage, immutable metadata, callback table and argument checks |
| [clock.hpp](../src/clock.hpp) | Exact signed decimal scales and delay to the next boundary |
| [format.hpp](../src/format.hpp) | Bounded formatting in both layouts |
| [exports.map](../exports.map) | Two public functions under `CLOCK_RESOURCE_1` |

The module exposes `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_clock_provider_v1`. It stores no mutable state. Rendering and scheduling use the same [model](MODEL.md) and perform no heap allocation. Recalculate after a change to precision or the system clock.

The formatter verifies capacity including the terminating zero before writing. The optional length counts bytes preceding that zero. Invalid pointers required by the interface, non-finite coordinates and short buffers fail without changing caller output. Neither coordinate is required by the model. Finite placeholders are accepted.

The static Common archive is built from the pinned submodule. Only the provider's two C functions are visible outside the module. The native test executable uses the public loader and also checks the callback table directly. Its reference calculation lives entirely under `tests/`.
