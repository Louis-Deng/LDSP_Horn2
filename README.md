# LDSP_Horn2

Portable CMake/JUCE project for the `TootYourOwnHorn` audio plugin. Current version **1.1.0**.

See the [instrument workflow and roadmap](todo/instruments.md) for all future additions and the [clarinet study](todo/clarinet.md) for the first complete example. The [soprano saxophone study](todo/soprano.md) documents Phase 1. The [double-reed study](todo/double-reeds.md) covers the oboe, English horn and bassoon in Phase 2. The [modern flute study](todo/flutes.md) covers Phase 3. The [historical flute study](todo/early-flutes.md) covers Phase 4 and the [trombone study](todo/trombones.md) covers Phase 5. The [valved brass study](todo/valved-brass.md) covers Phase 6.

See [SETUP.md](SETUP.md) for the [repository layout](SETUP.md#repository-layout), installation, platform builds and editor configuration.

## Impedance-based physical modeling

Play a MIDI note and select **Lip**, **Reed** or **Air Jet**. Waveguide is the default. Open **Advanced** to compare it with Matrix.

Use **Master** to adjust the stereo output after reverb from −60 to +6 dB. Double-click for 0 dB. **Mute** silences both channels and preserves the level. Both controls support automation and session recall.

Use the **Mouthpiece** knob at the top to tune from −50 to +50 cents in 0.1-cent steps. Pulling out (negative) lengthens the inlet and lowers the pitch. Pushing in (positive) shortens it and raises the pitch. Double-click to return to 0. The setting follows you across instruments and saves with the plugin state. The live total reflects tuning while **Segment details** keeps the resting dimensions.

Choose **Preset** to load one of [15 instrument models](todo/plan.md#15-orchestral-models-and-key-mapping). **Instrument type** selects the inlet and outlet conditions independently of excitation. Use **Key mapping** to pair the current bore with any map, or select **Unrestricted** to play MIDI 0–127 without automatic fingering. Changing microphone placement, pickup, damping, tuning, room or master output keeps the factory name. Changing the geometry, key mapping, instrument type, excitation, method or ports selects **Custom**. Changing segment count generates a new bore.

Above the bore, drag **Pressure in** from the left. For brass or Unrestricted, drag **Pressure out** from the right. With a tone-hole map, the outlet slider disappears. The label names the first open hole or the end of the column, and an amber dot aligns with the first open hole or the unvented outlet. Arrow keys move 1 mm, Shift+arrow moves 0.01 mm and double-click resets that distance. Both solvers keep the downstream column beyond the first open hole. The marker indicates the fingering. The solver includes separate open and closed vent loads. **Segment details** opens the full bore table. Type a length or diameter in millimetres or adjust either slider. The total must stay between 1 and 6000 mm.

See the [playing chart](docs/physmod-imp/fingerings.csv) and [technique notes](todo/plan.md#7-segment-editing-and-playable-notes). Play concert MIDI pitches. The active key appears in orange with its note name and MIDI number, for example C4 (60). On the bore, teal disks, rings and bars show open, closed and partially open vents. Unsupported notes leave a held playable note sounding. Preset edits retain the instrument map. Reset returns to unrestricted Custom playback.

Set **Segments** from 1 to 512. Click the die to roll a new sound and a different key mapping. Open the checklist beside it to keep checked settings fixed. Locking lengths also preserves count and total length. Locking diameters preserves count. **Reset** keeps the count, excitation, solver and locks while restoring the seed-zero profile, 180 mm, ports at both ends and 0 dB added loss.

In **Physics**, **Specific damping** controls the total one-way loss from 0 to 48 dB. The default and minimum are 0 dB, which preserves the existing outlet reflection. Double-click to restore 0 dB. Each section receives the same share. The diagram shows the requested geometry, which can have more sections than the delay line resolves. See [selective randomization](todo/randomize.md).

In **Microphones**, choose Stereo mic or Mono mic under **Pickup method**. The diagram marks the flute cork or the reed or lip valve in amber. Stereo starts at the flute embouchure, reed tone-hole region or brass flare and ends at the resting outlet. In stereo, **Mic placement** offers Instrument default, Chamber, Concert and Soloist. Moving a marker to an unmatched position selects Custom. For custom placement, drag L and R below the bore within the [available pickup region](todo/plan.md#13-closed-ends-and-pickup-regions) or double-click either percentage to type a position. Mono stays at the resting outlet. Fingerings move the effective vent (amber dot) independently of the mics. The slide or valve tubing changes the live total length. An orange outline identifies the movable section while playing, and orange shading shows when it is extended. Segment details edits the resting geometry. See [placement references and limitations](todo/plan.md#12-microphones-and-recording-references).

Open **Spatializer** in **Microphones** to place the instrument in Office, Lecture or Aula Carolina. **Dry/wet** runs from 0% (direct sound) to 50% (equal dry and room gains). Start with Office at 15% for a short room or Aula Carolina for a long tail. The [LDSP HybridReverb2](https://github.com/Louis-Deng/HybridReverb2) room response feeds a late reverb after the mic pickups. The room stays selected when you change instruments. Older sessions open dry.

On mapped instruments the stereo signal combines 95% external radiation with 5% local pressure. Mono uses the exterior field at the outlet. The model sums delayed contributions from the bell, open vents and flute embouchure. The editor displays the original cylinder reductions. Matching factory bodies use additional inlet and taper detail internally. Edited bodies use their supplied dimensions. See the [measurements and limitations](todo/timbre.md#verification-results). An aperiodic breath envelope drives a pressure-responsive valve or air jet coupled to the bore. Note velocity controls how quickly pressure builds and the tongue opens. Soft strikes ease in and hard strikes admit air immediately. Overlapping notes of different pitches on a mapped instrument share one continuous breath. Expression controls sustained pressure on mapped instruments. In Unrestricted mode velocity also sets the pressure target. Key mapping supplies the playing technique, including tension, register, vent openings and variable tubing. The player favors a broad register. Bore feedback determines the sounding pitch, which can differ from the displayed note. In Unrestricted mode the keys gate the same instrument without imposing equal-tempered pitch. The bore and microphone positions still affect tone and level. Some outlet notes can be quiet.

See the [acoustic theory](docs/physmod-imp/theory.md), [MATLAB comparison](matlab/README.md) and [implementation plan](todo/plan.md). See the [task index](todo/README.md) for separate DSP and UI work.

The [Arabesque test](docs/Arabesque.md) plays the opening twice in 75 seconds with two or three voices drawn from all 15 instruments. The [factory sweep](todo/plan.md#hosted-capture) checks every playable key separately.

## MIDI sustain

All 15 factory key maps respond to MIDI 1.0 controls on the playing channel. Hold a note in the selected map’s range, raise CC1 to 64, then sweep CC14 and CC11 independently.

| Message | Default | Effect |
| --- | --- | --- |
| CC11 Expression | 80 | Sets blowing pressure. Zero fades to silence. Values above 110 shorten effective jet travel on flutes. The resulting register depends on the bore. |
| CC1 Modulation | 0 | Adds a breath pulse and vibrato up to about ±15 cents on flutes, ±12 on reeds and ±10 on brass. |
| CC14 Vibrato Rate | 64 | Sets speed from 3 to 8 Hz. The default is about 5.5 Hz. |
| Pitch wheel | 8192 | Bends through partial venting on woodwinds and lip adjustment on brass. |

The **MIDI range** keyboard shows A0 through C8. Its heading gives the active map’s concert note names and MIDI limits. Teal and blue keys are playable. Gray keys are unavailable. Held playable keys turn orange. The bore shows the most recently pressed playable note. Unrestricted accepts MIDI 0–127, including notes beyond the 88 keys shown.

Use **MIDI CC assignments** above the keyboard. Scroll over a number or click the up/down arrows to step through CC0–119. Double-click the number to type digits. Return commits the change and Escape cancels it. Assigning the same number to multiple controls links them. For older CC76 automation, set Vibrato rate to 76. Pitch bend stays on the dedicated wheel message.

Assignments are saved with the plugin state and apply to all playing channels. The instrument remains monophonic. Controller values persist independently on all 16 channels across mapped preset changes. CC121 restores the channel defaults. Switching to Unrestricted clears and bypasses these controls.

### Piccolo sustain

Choose Piccolo and hold A5 (MIDI 81). Sweep CC11 from 80 to 110, then 111 and back. The [pressure curve](todo/dsp.md#piccolo-mouth-pressure) changes jet speed and the balance of the resonant modes. The other four flutes use the same pressure control. An octave transition is possible and varies with fingering.

## Features and major updates

Each entry describes the changes in that version. The guide above describes current behavior.

### 1.1.0

Note velocity controls breath attack in all 15 instruments and Unrestricted mode. Hard strikes open the tongue immediately. Mapped slurs keep a continuous breath. The editor explains velocity below the keyboard and uses thin tracks with square markers.

Open **Physics → Advanced** with either trombone, B♭ trumpet, horn in F or BB♭ tuba selected. The first seven sliders set lip coupling for registers 2–8. The playing register is highlighted. Every valve combination or slide position in a register shares the same slider. Higher coupling can add buzz and speed up the attack. Extreme settings can cause a jump to another resonance.

| Lip valve slider | What it changes |
|---|---|
| Rest gap | Opening before pressure or bore feedback moves the lips |
| Lip travel | Contribution of pressure-driven displacement to the opening |
| Opening limit | Maximum opening before the valve saturates |
| Inlet load | Amount of returning pressure dissipated at the inlet |

Values use the model's normalized units. Click or drag anywhere along a bar, or type the value at its right. Double-click a bar to restore one slider or use **Reset lips** for all eleven. Presets and brass key mappings load their own defaults. Edits retain the preset name, support host automation and are saved with the session. Earlier sessions load the [1.0.6 settings](todo/brass-flutter.md#106-settings-and-validation). The bore method selector remains available for every instrument.

### 1.0.6

The B♭ trumpet, horn in F and BB♭ tuba use separate mouthpieces, fixed valve loops and expanding bells. Stronger [lip response](todo/brass-flutter.md) restores some attack buzz while retaining the measured register ordering. The editor highlights the active ports. Combined valves retain their physical tuning offsets. See the [valved brass comparison](todo/valved-brass.md) for the remaining low-register discrepancies.

### 1.0.5

Franck tenor and Fiebig alto now have separate mouthpieces, two moving slide legs and subdivided bell flares. Overlap notes within one register to move the slide under sustained breath. Changing register briefly relaxes the lip seal. See the [comparison and remaining low-register discrepancy](todo/trombones.md).

### 1.0.4

- Rebuilt the Lissieu, Assisi and Haka flutes with individual bores, apertures, fixed drillings and cross-fingerings. MIDI 62–86 keeps the original keyboard layout. The instruments retain different tuning standards. See the [Phase 4 study](todo/early-flutes.md) for measured results and estimated dimensions.

### 1.0.3

- Rebuilt the concert flute and piccolo with separate headjoints, fixed pad layouts, cross-fingerings and a convected jet. See the [Phase 3 measurements and listening guide](todo/flutes.md). Older factory piccolo sessions using the previous 9 mm default load with an 8 mm cork offset.

### 1.0.2

- Rebuilt the oboe, English horn and bassoon with individual bore profiles, register vents and pressure-driven double reeds. See the [Phase 2 study](todo/double-reeds.md) for estimates and listening tests.
- Restore the assembled oboe inlet when loading older factory sessions.

### 1.0.1

- Rebuilt the soprano saxophone with a full bore, two measured octave vents and estimated main keywork. See the [Phase 1 comparison](todo/soprano.md).
- Removed the L/R finger diagram. Acoustic vents and stereo microphone controls remain visible.

### 1.0.0

- **Only the clarinet received the measured reconstruction.** It uses a 652 mm equivalent bore, 24 measured drillings including the register vent, reconstructed key linkages and pressure-driven reed feedback. The [Debug VST3 study](todo/clarinet.md) covers all 33 concert notes.
- The other 14 reconstructions are [planned](todo/instruments.md). Earlier shared waveguide, radiation and player changes and preliminary flute and piccolo adjustments are included in this release and can affect existing sessions.
- Standing waves determine pitch. Equal-tempered deviations are reported for reference. The model preserves natural intonation without pitch assist or harmonic selection.

### 0.8.0

- Returned to playing without pitch assist. MIDI selects the fingering or tubing and the register. The exciter no longer receives the target note frequency.
- Removed target-tuned pickup harmonics. Existing sessions may sound different, play out of tune or jump registers. See the [timbre review](todo/timbre.md) for test results and remaining work.

### 0.7.5

- Added Master and Mute. Mixing, damping and tuning retain the selected preset. The chamber recording uses 0.30 dB of damping and a small individual tuning offset for each instrument.
- The bank now contains 15 instruments and 458 playable fingerings. Older sessions that selected the retired fixed-tube preset or its key map now use B♭ trumpet. Other stored selections retain their instruments. Check existing DAW automation of **Preset** and **Key mapping** because the choice lists have changed.
- Separated the six main finger contacts from the acoustic vent diagram for woodwinds.
- The [Arabesque test](docs/Arabesque.md) now uses a humanized chamber arrangement, three monophonic instances, 12 chapters and one MIDI track per instrument.

### 0.7.4

- Added mouthpiece tuning over ±50 cents, with an adjustable inlet length and a matching change to the modeled player’s pitch.
- Added an 88-key MIDI range display with live held notes and per-key playability.
- Highlight open tone holes in orange and use an orange bar for half-open holes.
- Show the active key in orange and highlight the variable bore section on slide and valve instruments.

### 0.7.3

- Prepared all 465 factory fingerings before playback so key changes can switch bore paths immediately.
- Restored the previous held note when a higher-priority key is released. Out-of-range keys no longer silence a playable note.
- Added breath-sensitive harmonics for each mapped instrument, improved low-register attacks and raised quiet factory notes.

### 0.7.2

- Extended sustain controls to all 16 factory key maps. Expression, vibrato depth and vibrato rate default to CC11, CC1 and CC14. Edit assignments in the number boxes below Microphones.
- Highlighted closed tone holes in orange and aligned the outlet marker with the first open hole.

### 0.7.1

- Mapped piccolo expression to interpolated blowing pressure. Velocity shapes the attack, CC11 defaults to 80, and values above 110 overblow to the octave.

### 0.7.0

- Added MIDI 1.0 [piccolo sustain](#piccolo-sustain) with expression, independent vibrato depth and speed, and [fingering-dependent bends](todo/dsp.md#piccolo-sustain).

### 0.6.2

- Consolidated plugin, audio and design files under `Source/`, grouped build trees by preset under `Builds/`, and added automated checks for case conflicts.

### 0.6.1

- Stabilized Air Jet register changes and improved concert pitch tracking across all 16 mapped instruments. Unrestricted mode keeps its original response.

### 0.6.0

- Added a Spatializer window with three rooms, late reverb and an automatable 0–50% dry/wet mix.

### 0.5.0

- Expanded the bank to 16 instruments with 465 playable fingerings, automatic tone-hole outlets and variable slide and valve lengths.
- Replaced periodic excitation with a breath-pressure model for lips, reeds and air jets.
- Added microphone placement presets, independent key mapping and instrument type controls, and a Physics panel with Specific damping.
- [Incremental builds](SETUP.md#incremental-builds) now reuse JUCE framework objects across version changes and support optional `ccache`.

**Fixes and compatibility**

- Microphones stay in place as fingerings change. Switching to mono and back preserves custom stereo positions.
- On all ten tone-hole maps, both solvers now ignore the hidden **Pressure out** setting. Switching back to brass or Unrestricted restores the saved distance.
- Existing attenuation automation still controls **Specific damping** over the same 0–48 dB range.
- When loading older sessions without an instrument type, Horn2 derives it from the original bore preset.

### 0.4.4

- Added the independent Fingering menu, preset-specific playing techniques, editable segment dimensions, port controls and Air Jet excitation.

### 0.4.3

- Added nine instrument bore presets with a shared editor and host selector. See the [research log](todo/plan.md#instrument-bore-research-log) for dimensions and calculated impedances.

### 0.4.2

- Added a seven-option randomization checklist, independent length and diameter seeds, 30–540 mm total lengths and a live attenuation dial. Presets retain locks and geometry.
- Consolidated DSP headers under `Source/Audio/`. A worker now prepares replacement profiles off the audio thread.
- Fixed preset recall so older presets without randomization overrides no longer inherit settings from the previous roll.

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
