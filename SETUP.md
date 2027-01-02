# LDSP_Horn2 setup

## Repository layout

Never give sibling files or directories names that differ only in capitalization. Use the exact spelling below in includes, scripts and documentation.

| Path | Purpose |
| --- | --- |
| `Source/Plugin/` | JUCE processor and editor |
| `Source/Design/` | Editable editor layout |
| `Source/Audio/Bore/` | Bore solvers, geometry, vents and variable tubing |
| `Source/Audio/Instruments/` | Presets and fingering maps |
| `Source/Audio/Excitation/` | Breath, valves, air jet and player resonance |
| `Source/Audio/Voice/` | Voice rendering, pickups and transitions |
| `Source/Audio/Reverb/` | Spatializer and room data integration |
| `Builds/<format>-<configuration>/` | CMake work trees such as `Builds/vst3-debug/` and `Builds/vst3-release/`, including per-preset JUCE build files |
| `Builds/tests/` | Locally compiled DSP tests and reference data |
| `Output/<configuration>/<format>/` | Finished plugin bundles and applications |

After updating an older checkout, configure the preset again. CMake caches contain absolute paths. Run `python3 scripts/check_paths.py` to check for case conflicts before committing.

## Prerequisites

Use Git, CMake 3.22 or later, and a C++20 toolchain. Run the commands from the repository root. The project version comes from `ProjectVersion.cmake`.

## Default development build

With Ninja and the platform dependencies installed, configure and build the Debug VST3.

```sh
cmake --preset vst3-debug
cmake --build --preset vst3-debug
```

A fresh configure without a preset also selects VST3. For single-config generators, CMake defaults to Debug when `CMAKE_BUILD_TYPE` is omitted. With a multi-config generator such as Visual Studio, select Debug using `cmake --build <build-directory> --config Debug`.

Use `standalone-debug` to run the standalone app and `au-debug` to build the Audio Unit on macOS. Each has a matching Release preset. To build multiple formats together, pass a semicolon-separated list such as `'-DLDSP_HORN2_FORMATS=VST3;Standalone'`.

## Incremental builds

Reuse the same build directory and configuration after editing `ProjectVersion.cmake`. The first build compiles the framework into the `Horn2Juce` static library. Version-only edits rebuild the plugin code and format wrappers and refresh the bundle metadata. Changes to JUCE, the compiler, selected formats or shared compile settings can still rebuild the library.

Ninja and Makefile builds automatically use [ccache](https://ccache.dev/) when it is on PATH at configure time. Install it with `sudo apt install ccache` on Debian or `brew install ccache` on macOS. Run `ccache -s` to inspect cache hits. Configure with `-DLDSP_HORN2_USE_CCACHE=OFF` to disable automatic selection. Explicit CMake compiler launchers take precedence. The library also works without ccache.

## JUCE dependency

CMake checks these sources in order.

1. The JUCE source checkout or installed JUCE CMake package explicitly selected with `-DJUCE_DIR=/absolute/path`.
2. A JUCE source checkout at `external/JUCE` or a sibling checkout at `../JUCE`.
3. An installed JUCE CMake package discovered by CMake.
4. JUCE 8.0.13 downloaded via `FetchContent` on the first configure.

For offline builds, obtain the pinned source while online using `git clone --depth 1 --branch 8.0.13 https://github.com/juce-framework/JUCE.git ../JUCE`. In the Horn2 cloud environment, you can pass `-DJUCE_DIR=/workspace/library-files/JUCE` to use the shared copy.

## Linux (Debian or Ubuntu, x86-64)

```sh
sudo apt update
sudo apt install -y build-essential git cmake ninja-build pkg-config file \
  libasound2-dev libfreetype-dev libfontconfig1-dev libgl-dev \
  libx11-dev libxext-dev libxrandr-dev libxinerama-dev libxcursor-dev libxrender-dev
```

```sh
cmake --preset vst3-release
cmake --build --preset vst3-release --parallel 3
file Output/Release/VST3/LDSP_Horn2.vst3/Contents/x86_64-linux/LDSP_Horn2.so
```

The `file` output should report an ELF 64-bit x86-64 shared object. With a desktop display, build using the `standalone-debug` preset and launch `./Output/Debug/Standalone/LDSP_Horn2`.

## macOS (Apple silicon and Intel)

Install the Xcode Command Line Tools if `xcode-select -p` reports that they are missing. Install CMake and Ninja with [Homebrew](https://brew.sh/).

```sh
xcode-select --install
brew install cmake ninja
```

Use `arm64;x86_64` for a universal build or select one of those architectures for a native build.

```sh
cmake --preset au-release '-DLDSP_HORN2_FORMATS=AU;VST3' \
  '-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64'
cmake --build --preset au-release --parallel 3
lipo -archs Output/Release/VST3/LDSP_Horn2.vst3/Contents/MacOS/LDSP_Horn2
lipo -archs Output/Release/AU/LDSP_Horn2.component/Contents/MacOS/LDSP_Horn2
```

Both `lipo` commands should list `arm64` and `x86_64` for the universal build. To validate the Audio Unit, install it for your user and run `auval`.

```sh
cmake --install Builds/au-release --component AudioUnit \
  --prefix "$HOME/Library/Audio/Plug-Ins/Components"
auval -v augn Hrn2 LDSP
```

## Windows (Visual Studio 2022, x64)

Run the following in PowerShell. If Visual Studio 2022 is already installed, use Visual Studio Installer to add **Desktop development with C++** and a Windows SDK.

```powershell
winget install --exact --id Git.Git
winget install --exact --id Kitware.CMake
winget install --exact --id Microsoft.VisualStudio.2022.BuildTools --override '--wait --passive --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended'
```

Open a fresh **Developer PowerShell for VS 2022**, return to the repository root, and build.

```powershell
cmake -S . -B Builds/windows-x64-multi-config -G 'Visual Studio 17 2022' -A x64
cmake --build Builds/windows-x64-multi-config --config Release --parallel 3
dumpbin /headers Output/Release/VST3/LDSP_Horn2.vst3/Contents/x86_64-win/LDSP_Horn2.vst3 | Select-String '8664 machine'
```

The `dumpbin` check should print the x64 machine entry. To use the Ninja presets on Windows, install Ninja and run them from Developer PowerShell so Ninja can find MSVC.

## Validation and editor setup

If `pluginval` is on your path at configure time, run `ctest --preset vst3-debug` after building. You can also set `PLUGINVAL_EXECUTABLE` to its full path.

The Ninja presets generate a compile database. Point clangd at `Builds/vst3-debug/compile_commands.json` and restart the language server if it still reports JUCE header errors. To debug the standalone, point your local launch configuration at the executable or app bundle under `Output/Debug/Standalone/`.

Build trees live under `Builds/` when using the presets. JUCE puts products under `Output/<configuration>/<format>/`. Products for the same configuration and format share an output directory, so save a copy before building the same format for a different architecture in the same checkout. To reset a preset build, remove its build tree and corresponding product directory, then configure again.

## GitHub Actions Release builds

Each push to `main` starts the [Release build workflow](.github/workflows/release-builds.yml). It builds x86-64 VST3 bundles on Linux and Windows and universal arm64/x86_64 VST3 and AU bundles on macOS. Each successful job uploads a verified archive with the Horn2 and HybridReverb2 licenses to Actions. After the matrix finishes, the workflow publishes available archives to the GitHub Release for the version in `ProjectVersion.cmake`. A failed platform remains visible in Actions and does not block the others. Existing filenames are preserved. A follow-up that changes only release scripts or the release workflow can fill gaps in its parent’s release. Bump the version for changes to plugin sources.

On a Mac with an authenticated GitHub CLI, run `bash scripts/push-release.sh` from a clean main branch to push and immediately build both universal plugins locally. The script waits for the matching workflow before filling in a missing macOS archive. Both local and hosted builds use ad hoc signatures without notarization. Linux and Windows require their own runners. To retry a local build and upload after a push, rerun the same command.

## HybridReverb2 dependency

CMake fetches [HybridReverb2](https://github.com/Louis-Deng/HybridReverb2) at the revision in [cmake/HybridReverb2.cmake](cmake/HybridReverb2.cmake). Only its DSP headers and room data are used. For offline builds, add `-DHYBRID_REVERB2_SOURCE_DIR=/absolute/path/to/HybridReverb2` at configure time with a checkout at that revision. The built plugin needs no external IR files or reverb installation.

Build the `SpatializerTest` target and run `ctest --preset vst3-debug -R SpatializerTest` to check room responses and state recall. See [automated updates](docs/reverb-updates.md) for the dependency workflow. Include the [HybridReverb2 notice](docs/LICENSE-HybridReverb2) with distributions.
