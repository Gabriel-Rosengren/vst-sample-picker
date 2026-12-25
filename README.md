# VST Sample Picker

A C++ VST3 drum plugin with an FL Studio style step grid: add or remove channels, and each channel gets a random sample from your library chosen by filename keyword category (a "kick" channel picks a kick, a "snare" channel picks a snare, and so on), with buttons to reroll one sample or all of them at once. It targets Ableton Live and FL Studio, is built directly on the raw Steinberg VST3 SDK with no framework, and is a learning project for low-level C++ and audio development.

**Status:** early. The plug-in builds on Linux and Windows and loads, but only outputs silence so far. The steps ahead are in the [milestones](docs/design.md#milestones).

## Building

Requirements: CMake 3.25+, Ninja (or Visual Studio on Windows), a C++20 compiler.

```sh
git submodule update --init --recursive   # fetches the VST3 SDK into external/vst3sdk
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build                       # also runs the SDK validator on the plug-in
ctest --test-dir build                    # core unit tests
```

The plug-in bundle lands in `build/VST3/<config>/VSTSamplePicker.vst3`.

## Layout

- `src/core/`: pure C++ logic with no SDK dependency, unit-tested with Catch2 (`tests/`).
- `src/plugin/`: the thin VST3 processor, controller and factory entry.
- `external/vst3sdk/`: the Steinberg VST3 SDK, pinned as a git submodule (v3.8.0).
