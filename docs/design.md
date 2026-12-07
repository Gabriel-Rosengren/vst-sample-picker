# Design

Decisions agreed for the MVP. Terms are defined in [CONTEXT.md](../CONTEXT.md).

## Product

### Sequencer
- The plugin runs its own **step grid**. It does not take MIDI input in the MVP, but the design keeps MIDI input easy to add later.
- There is one **pattern** of 16 steps at 1/16 notes. Each step is on or off.
- Steps are stored as structs, not bools, so velocity, accent or probability can be added later without breaking saved state.
- There is no swing in the MVP.
- The grid is locked to the host's song position: the current step comes from `ProcessContext::projectTimeMusic` (ppq). Host loops and jumps move the grid with them.
- The grid is silent while the host transport is stopped.
- Step boundaries are computed inside each process block, so triggers land at the exact sample offset, not at the start of a block.

### Channels
- There are at most 16 **channels**. They are allocated at load time because VST3 parameters are fixed when the plugin loads.
- **Add** shows the next hidden channel. It gets the next unused built-in **category** in this order: kick → snare → clap → closed hat → open hat → perc → …. It is rolled straight away.
- **Remove** works on any channel. It clears that channel's state and collapses the list.
- Each channel has volume, pan, mute and solo.
- Each channel has one voice. A retrigger cuts the previous hit with a short fade to avoid clicks.
- Output is a single stereo mix.

### Reroll
- A **reroll** never picks the channel's current sample again, as long as the category has at least two candidates.
- **Reroll all** skips **locked** channels.
- Different channels may pick the same file. There is no dedup across channels.
- If a category matches no files, the channel is left empty and flagged in the UI.
- **Audition:**
  - While the transport is stopped, a rerolled sample plays once automatically.
  - Clicking a channel's name always previews its sample.

## Library and state

### Library root
- Each plugin instance has its own **library root**, which the user chooses. It is saved in the plugin state.
- The library is scanned recursively in a background thread.

### Matching
- Categories are defined in a global, user-editable INI-style config file:
  - Windows: `%APPDATA%\VSTSamplePicker\`
  - Linux: `~/.config/vst-sample-picker/`
- Default categories are written to the file on first run.
- Each category has an `include` keyword list and an `exclude` keyword list.
- A file is a **candidate** for a category when:
  - an include keyword appears in its filename or in a parent folder name (case-insensitive substring match), and
  - no exclude keyword does.

  Example: `[closed_hat]` / `include = hat, hh` / `exclude = open`

### Saved state
- The state stores, for each channel:
  - its category,
  - its lock flag,
  - its pattern,
  - its mix parameters, and
  - its chosen sample, as a path relative to the library root plus the bare filename.
- Reopening a project plays the same samples. It never rerolls silently.
- **Missing sample:** the plugin looks for the same filename elsewhere under the library root. If that fails, the channel is silent and flagged as missing until the user rerolls it.

### Audio files
- Only WAV is supported, with a hand-written RIFF parser. Supported encodings: 16, 24 and 32-bit integer PCM, and 32-bit float.
- Samples are loaded fully into RAM.
- All file I/O and decoding happen away from the audio thread.
- When a file's sample rate differs from the host's, it is resampled with linear interpolation. Better resampling can come later.

## Engineering

### Stack
- C++, built directly on the raw Steinberg VST3 SDK, with CMake using the SDK's CMake helpers.
- There is no GUI at first; the host's generic editor shows the parameters. VSTGUI comes later. No JUCE, iPlug2 or similar.
- Third-party code: only the VST3 SDK and Catch2. Everything else is written by hand, including the WAV parser and the INI parser.

### Structure
- **core**: a pure C++ library with no SDK dependency. It holds:
  - the WAV parser,
  - keyword matching,
  - the library index,
  - step scheduling,
  - state serialization, and
  - voices and mixing.

  It is unit-tested with Catch2.
- **plugin**: a thin VST3 layer (processor and controller) that wraps the core.

### Build and test loop
- **Local:** Linux builds, the unit tests, the SDK `validator`, and `editorhost` for quick checks.
- **CI:** GitHub Actions builds Windows and Linux on every push, runs the tests and `validator`, and publishes the Windows build as an artifact.
- **Manual testing:** FL Studio on a Windows machine, using the CI artifact. Ableton Live comes later.

## Milestones

Each milestone ends with something that runs in FL Studio on Windows.

1. **Skeleton:** CMake and the SDK, CI on Windows and Linux, `validator` passing, a plugin that outputs silence.
2. **Timing:** the WAV parser, with one hard-coded sample triggered on every beat and sample-accurate scheduling.
3. **Grid:** a 16×16 pattern stored in parameters and state, and edited through the generic UI.
4. **Library:** folder scan, the categories config, random pick, reroll (triggered by parameters), locks and missing-file handling.
5. **Editor:** a VSTGUI editor with the grid, add/remove channels, reroll buttons, locks and preview.
6. **Polish:** better resampling and click-free voice cuts, then multi-out and choke groups.

## Deferred

- MIDI input triggering channels.
- Velocity, accent and probability per step; swing; multiple patterns.
- Multi-out, choke groups.
- AIFF and other formats.
- An in-plugin category editor; free-text keyword channels.
- macOS builds.
