# LDSP_Horn2

Portable CMake/JUCE project for the `TootYourOwnHorn` audio plugin.

See [SETUP.md](SETUP.md) for installation, platform builds, and editor configuration.

## Impedance-based physical modeling

Play a MIDI note and choose **Lip** or **Reed**. Switch between **Matrix** and **Waveguide** to compare two calculations of the same pipe. With the same geometry they should sound nearly identical.

Set **Segments** from 3 to 128 to generate a 180 mm bore. **Randomize** changes the section lengths and radii. **Reset** restores the default shape for the current count. Presets remember the count and the random seed. The diagram shows the selected exciter at the left inlet and the requested section dimensions. At high counts several sections can share one delay sample. See [segment count and acoustic resolution](todo/dsp.md#segment-count-and-acoustic-resolution).

The monophonic prototype monitors inlet pressure. MIDI drives periodic valve motion with pressure feedback. Mechanical excitation models and radiated output are in development.

See the [acoustic theory](docs/physmod-imp/theory.md), [MATLAB comparison](matlab/README.md) and [implementation plan](todo/plan.md). See the [task index](todo/README.md) for separate DSP and UI work.

## Features and major updates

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
