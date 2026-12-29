# Modified Julian Date Clock

This InfiltratorOS clock counts days and decimal fractions of a day since midnight on 17 November 1858. It uses the supplied Unix microsecond timestamp. Location, civil time zone and daylight saving have no effect.

| UTC on 1 January 1970 | Seconds off | Seconds on |
| --- | --- | --- |
| Midnight | `MJD 40587.000` | `MJD 40587.00000` |
| Noon | `MJD 40587.500` | `MJD 40587.50000` |
| Last microsecond | `MJD 40587.999` | `MJD 40587.99999` |

The last digit advances every 86.4 seconds or 0.864 seconds respectively. Vertical layout puts `MJD` above the value.

[Illustrated guide](docs/GUIDE.pdf) · [Model and limits](docs/MODEL.md) · [Comparison with 1.0.12](docs/COMPARISON.md) · [Releases](https://github.com/Infiltrator-Projects/Clock-Modified-Julian/releases)

## Integration

| Property | Value |
| --- | --- |
| Stable ID | `modified-julian` |
| Interface | Common clock provider v1, two C entry points |
| Installed module | `/System/Resources/Clocks/Modified Julian Date Clock.so` |
| Installed manual | `/System/Resources/Documentation/Clock-Modified-Julian.pdf` |

The C++20 provider controls the notation and schedules the next visible change. It has no imported symbols, shared library dependencies or runtime package requirements. It uses no network connection or locale files. A compatible application loads the module.

## Build and test

Use Linux, a matching GCC and G++ toolchain with C++20 and LTO, GNU Make, Bash, Git, binutils and Debian build tools. The unchanged Common 1.19.98 submodule supplies the ABI, static archive and shared build tools. Initialise it manually or allow `make` to fetch it.

```sh
git submodule update --init --depth 1 -- common
make -j4
make -j4 audit-authorities
make -j4 sanitise
```

The default target builds `build/Modified Julian Date Clock.so`. Both `make check` and `make verify` exercise the 165 original fixtures and the independent daily comparisons. The audit adds every five-decimal boundary over two days spanning MJD zero. See [validation](docs/VALIDATION.md) and [results](VALIDATION-RESULTS.json).

## Release and installation

In a clean committed checkout, `make release` needs an empty `dist/` directory. It creates two release assets, a portable amd64 Debian package and a text-only network installer. GitHub supplies the tag source archive separately. The release workflow builds, installs and removes the packages in an isolated root before publication.

To build and install for the current CPU, run the downloaded installer as an ordinary user.

```sh
bash clock-modified-julian-1.0.13-native-installer.run --profile aggressive
```

The installer can provision missing build tools. It verifies both pinned source revisions, builds with `-O3`, LTO and two-pass profile feedback, checks the package and installs it with sudo. Add `--build-only --output DIRECTORY` to keep a checked package without installing it. The InfiltratorOS installation worker uses `--profile aggressive --system-package-mode`.

The package takes over its own module from `infiltrator-calendar-resources` using `Replaces`. The native version has the `+native1` suffix. Only the two files above are installed. The illustrated manual uses [GUIDE.json](docs/GUIDE.json) and the pinned Common renderer, with the diagram added after rendering. See [packaging](docs/PACKAGING.md).

## Engineering records

[Documentation](docs/README.md) · [Source history](SOURCE.md) · [Manifest](SOURCE-MANIFEST.json) · [Forensic review](docs/FORENSIC-AUDIT.md) · [GPL-3.0-or-later](LICENSE)
