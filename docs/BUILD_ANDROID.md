# Building PARAZIT-Mod for Android

The [multi-platform workflow](https://github.com/gavrila/PARAZIT-Mod/actions/workflows/build-multiplatform.yml)
builds the game, cgame, and UI modules for all four Android ABIs. These modules
are intended for a compatible Enemy Territory Android engine.

## Build locally

Install Git, GNU Make, Python 3, a host C/C++ toolchain, and GNU m4. Install
Android NDK r26c through the Android SDK tools and set `ANDROID_NDK_HOME` to the
NDK directory. Its LLVM toolchain should be under `toolchains/llvm/prebuilt`.

| Android ABI | Make platform |
| --- | --- |
| `arm64-v8a` | `android-arm64` |
| `armeabi-v7a` | `android-armv7a` |
| `x86` | `android-x86` |
| `x86_64` | `android-x86_64` |

For example:

```sh
export ANDROID_NDK_HOME=/opt/android/ndk/26.2.11394342
PLATFORM=android-arm64 make release
```

The modules are written to the `game/`, `cgame/`, and `ui/` subdirectories of
`build.android-arm64-release/`. Use the same platform value for a clean rebuild
after changing NDK versions.

## Install and troubleshoot

Select the ABI used by the engine package. Keep module filenames and the
directory layout expected by the engine. Copy the corresponding PK3 and
configure `fs_game parazit`. An ABI mismatch will prevent the module from
loading. If the compiler cannot be located, verify the host-specific NDK
toolchain path and confirm that the selected ABI appears in the table above.

See the [main build guide](BUILD.md) and [server setup guide](SERVER_SETUP.md).
