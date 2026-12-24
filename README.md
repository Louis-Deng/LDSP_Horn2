# LDSP_Horn2

Portable CMake/JUCE project for the `TootYourOwnHorn` audio plugin.

See [SETUP.md](SETUP.md) for installation, platform builds, and editor configuration.

## Impedance-based physical modeling

Play a MIDI note and select **Lip**, **Reed** or **Air Jet**. Waveguide is the default. Open **Advanced** to compare it with Matrix.

Choose **Instrument** to load a [published bore approximation](todo/plan.md#instrument-bore-research-log) with its excitation, port positions and fingering map. Use **Fingering** to pair the current bore with any map, or select **Unrestricted** to play MIDI 0–127 without automatic fingering. Any edit switches the selector to **Custom**. Source, loss, method and port changes keep the loaded cylinders. Changing segment count generates a new bore.

Drag the top marker to set the input from the left and the bottom marker to set the output from the right. Arrow keys move 1 mm, Shift+arrow moves 0.01 mm and double-click resets that distance. Both solvers use the span between markers. **Segment details** opens the full bore table. Type a length or diameter in millimetres or adjust either slider. The total must stay between 1 and 3000 mm.

See the [playing chart](docs/physmod-imp/fingerings.csv) and [technique notes](todo/plan.md#7-segment-editing-and-playable-notes). Play concert MIDI pitches. Filled holes are closed, hollow holes open and barred holes half open. Unsupported notes mute the voice. Preset edits retain the instrument map. Reset returns to unrestricted Custom playback.

Set **Segments** from 1 to 512. Click the die to roll a new sound. Open the checklist beside it to keep checked settings fixed. Locking lengths also preserves count and total length. Locking diameters preserves count. **Reset** keeps the count, selectors and locks while restoring the seed-zero profile, 180 mm, ports at both ends and 0 dB added loss.

**Attenuation** controls the total one-way loss from 0 to 48 dB. The default and minimum are 0 dB, which preserves the existing outlet reflection. Double-click to restore 0 dB. Each section receives the same share. The diagram shows the requested geometry, which can have more sections than the delay line resolves. See [selective randomization](todo/randomize.md).

The monophonic prototype monitors inlet pressure. MIDI drives periodic jet deflection or valve motion with pressure feedback. Mechanical excitation models and radiated output are in development.

See the [acoustic theory](docs/physmod-imp/theory.md), [MATLAB comparison](matlab/README.md) and [implementation plan](todo/plan.md). See the [task index](todo/README.md) for separate DSP and UI work.

Hosted tests use the [12-note legato clarinet sequence](todo/plan.md#hosted-capture).

## Features and major updates

### 0.4.4

- Added the independent Fingering menu, preset-specific playing techniques, editable segment dimensions, port controls and Air Jet excitation.

### 0.4.3

- Added nine instrument bore presets with a shared editor and host selector. See the [research log](todo/plan.md#instrument-bore-research-log) for dimensions and calculated impedances.

### 0.4.2

- Added a seven-option randomization checklist, independent length and diameter seeds, 30–540 mm total lengths and a live attenuation dial. Presets retain locks and geometry.
- Consolidated DSP headers under `Source/audio-components/`. A worker now prepares replacement profiles off the audio thread.

### 0.4.1

- New instances start with 64 bore segments. Saved presets retain their segment count.

### 0.4.0

- Added a monophonic MIDI instrument with independent Lip/Reed and Matrix/Waveguide switches. Both switches support host automation and preset recall.
- Added a bore diagram that draws the current segment list and shows the selected lip or reed at the inlet. A repeatable random seed determines every cylinder’s length and radius. The pipe stays 180 mm long from 3 through 128 cylinders.
- Implemented the matrix and waveguide methods with matched propagation delays and open-end reflection. Both use the same segment profile at the host sample rate. A 5 ms crossfade smooths profile changes. The solver groups segments shorter than a sample of travel to preserve the overall propagation time.
- Added MATLAB and Octave comparisons, C++ tests for the bore and voice, and [acoustic theory with references](docs/physmod-imp/theory.md).

### 0.3.0

- Added platform-aware CMake presets for VST3, standalone, and macOS Audio Unit builds.
- Moved platform build and editor setup instructions to `SETUP.md` and removed the legacy Projucer and editor configuration files.

### 0.2

- Established the CMake/JUCE project with standalone, VST3, and macOS Audio Unit targets.
