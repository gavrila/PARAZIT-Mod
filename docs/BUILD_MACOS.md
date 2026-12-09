# Building PARAZIT-Mod for macOS

Use the [multi-platform workflow](https://github.com/gavrila/PARAZIT-Mod/actions/workflows/build-multiplatform.yml)
for universal release packages. It builds on Intel and Apple Silicon runners,
combines the matching modules, and verifies both architectures with `lipo`.

## Build on macOS

Install Xcode Command Line Tools, GNU Make, Python 3, and GNU m4. Run the
following from the repository root on the architecture you want to build:

```sh
xcode-select --install
make release
```

The build produces game, cgame, and UI modules. Use the same architecture as
your dedicated or client engine. For a universal package, combine the two
architectures' corresponding module executables inside the module bundles.
Use `lipo -verify_arch x86_64 arm64 MODULE` to check the resulting executable.

## Build from another operating system

Run the GitHub Actions workflow and download its macOS universal artifact. For
custom SDK or cross-compilation setups, use the toolchain files in
`make/platform/` and an SDK you are authorized to use. Check the deployment
target against the engine and host version.

## Troubleshooting

If a module fails to load, verify its architecture with `file` and `lipo -info`.
Keep the bundle directory and its executable together. Check the engine log
for the exact path it tried to load and install the PK3 and modules from the
same release. See the [main build guide](BUILD.md) and [server setup guide](SERVER_SETUP.md).
