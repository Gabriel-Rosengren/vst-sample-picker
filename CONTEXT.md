# Context

A glossary of the domain terms used in this project. Design decisions are in [docs/design.md](docs/design.md).

- **Channel**: one row of the step grid. It holds:
  - one category,
  - one chosen sample,
  - a pattern,
  - a lock flag, and
  - mix settings (volume, pan, mute, solo).

  There are at most 16 channels.
- **Category**: a named sample class (kick, snare, closed hat, …) defined by `include` and `exclude` keyword lists in the global categories config.
- **Candidate**: a WAV file under the library root that matches a category: an include keyword appears in its filename or a parent folder name, and no exclude keyword does.
- **Library root**: the folder a plugin instance scans for samples. It is chosen by the user and saved in each instance's state.
- **Sample reference**: how a chosen sample is stored, as a path relative to the library root plus the bare filename (the filename is used for the missing-file search).
- **Step**: one 1/16-note cell of a channel's pattern. It is stored as a struct so it can gain more fields later.
- **Pattern**: the 16 steps of a channel.
- **Step grid**: all channels' patterns together. It is locked to the host's song position.
- **Reroll**: pick a new random candidate for a channel. It never repeats the current sample when there are at least two candidates.
- **Reroll all**: reroll every channel that is not locked.
- **Lock**: a channel flag that makes "reroll all" skip that channel.
- **Audition / preview**: play a channel's sample once, outside the grid. This happens automatically after a reroll while the transport is stopped, and when the user clicks a channel's name.
- **Missing sample**: a sample reference that no longer resolves, even after searching the library root for the same filename. The channel is silent and flagged.
- **Core**: the pure C++ library with no SDK dependency, which holds all the testable logic.
- **Plugin layer**: the thin VST3 processor and controller that wrap the core.
