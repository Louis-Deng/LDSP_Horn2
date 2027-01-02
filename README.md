# LDSP_Horn2

Portable CMake/JUCE project for the `TootYourOwnHorn` audio plugin. Current version **1.6.0**.

Original Horn2 code is available under the [MIT License](LICENSE). Dependencies retain their own licenses, including [JUCE](https://github.com/juce-framework/JUCE/blob/8.0.13/LICENSE.md) and [HybridReverb2](docs/LICENSE-HybridReverb2).

See the [instrument workflow and roadmap](todo/instruments.md) for all future additions and the [clarinet study](todo/clarinet.md) for the first complete example. The other studies cover [soprano saxophone](todo/soprano.md), [double reeds](todo/double-reeds.md), [modern flutes](todo/flutes.md), [historical flutes](todo/early-flutes.md), [trombones](todo/trombones.md) and [valved brass](todo/valved-brass.md).

See [SETUP.md](SETUP.md) for the [repository layout](SETUP.md#repository-layout), installation, platform builds and editor configuration.

## Impedance-based physical modeling

Play a MIDI note and select **Lip**, **Reed** or **Air Jet**. Waveguide is the default. Open **Advanced** to compare it with Matrix.

Use **Master** to adjust the stereo output after reverb from −60 to +6 dB. Double-click for 0 dB. **Mute** silences both channels and preserves the level. Both controls support automation and session recall.

Use the **Mouthpiece** knob at the top to tune from −50 to +50 cents in 0.1-cent steps. Pulling out (negative) lengthens the inlet and lowers the pitch. Pushing in (positive) shortens it and raises the pitch. Double-click to return to 0. Sessions save this setting. The original ten concert presets load their [Arabesque offsets](todo/concert-tuning.md). The 43 additional concert instruments load [individual concert offsets](todo/expansion-tuning.md) and the same 36/64 microphone placement. Click **Concert tuning** to switch to **Original tuning** at zero. Click again after switching or adjusting the knob to restore the preset offset. Historical instruments retain their original pitch. The live total reflects tuning while **Segment details** keeps the resting dimensions.

Choose **Preset** to load one of [58 instrument models](todo/instruments.md#concert-library-expansion) and its matching fingering, slide or valve map. The menu groups instruments under **Concert Woodwind**, **Concert Brass** and **Historical Instruments**. **Instrument type** controls the inlet and outlet conditions independently of excitation.

Tuning keeps automatic mapping active. Changing another sound parameter, including room or master volume, adds **(customized)** to the source name and turns off automatic mapping. This also applies to automation, segment edits, Reset and successful rolls of the die. Changing randomization locks alone leaves the preset intact. Reselect the same instrument to restore its factory bore, playing settings and map. Room, master output and MIDI controller assignments carry over. **Custom** identifies a sound without a named source.

Above the bore, drag **Pressure in** from the left. For brass or unmapped sounds, drag **Pressure out** from the right. With a tone-hole map, the outlet slider disappears. The label names the first open hole or the end of the column, and an amber dot aligns with the first open hole or the unvented outlet. Arrow keys move 1 mm, Shift+arrow moves 0.01 mm and double-click resets that distance. Both solvers keep the downstream column beyond the first open hole. The marker indicates the fingering. The solver includes separate open and closed vent loads. **Segment details** opens the full bore table. Type a length or diameter in millimetres or adjust either slider. The total must stay between 1 and 6000 mm.

See the [playing chart](docs/physmod-imp/fingerings.csv) and [technique notes](todo/plan.md#7-segment-editing-and-playable-notes). Play concert MIDI pitches. The active key appears in orange with its note name and MIDI number, for example C4 (60). On the bore, teal disks, rings and bars show open, closed and partially open vents. Unsupported notes leave a held playable note sounding.

Set **Segments** from 1 to 512. Click the die to roll a new sound while keeping the source name. Open the checklist beside it to keep checked settings fixed. Locking lengths also preserves count and total length. Locking diameters preserves count. **Reset** keeps the count, excitation, solver and locks while restoring the seed-zero profile, 180 mm, ports at both ends and 0 dB added loss.

In **Physics**, **Specific damping** controls the total one-way loss from 0 to 48 dB. The default and minimum are 0 dB, which preserves the existing outlet reflection. Double-click to restore 0 dB. Each section receives the same share. The diagram shows the requested geometry, which can have more sections than the delay line resolves. See [selective randomization](todo/randomize.md).

In **Microphones**, choose Stereo mic or Mono mic under **Pickup method**. The diagram marks the flute cork or the reed or lip valve in amber. Stereo starts at the flute embouchure, reed tone-hole region or brass flare and ends at the resting outlet. In stereo, **Mic placement** offers Instrument default, Chamber, Concert and Soloist. Moving a marker to an unmatched position selects Custom. For custom placement, drag L and R below the bore within the [available pickup region](todo/plan.md#13-closed-ends-and-pickup-regions) or double-click either percentage to type a position. Mono stays at the resting outlet. Fingerings move the effective vent (amber dot) independently of the mics. The slide or valve tubing changes the live total length. An orange outline identifies the movable section while playing, and orange shading shows when it is extended. Segment details edits the resting geometry. See [placement references and limitations](todo/plan.md#12-microphones-and-recording-references).

Open **Spatializer** in **Microphones** to place the instrument in Office, Lecture or Aula Carolina. **Dry/wet** runs from 0% (direct sound) to 50% (equal dry and room gains). Start with Office at 15% for a short room or Aula Carolina for a long tail. The [LDSP HybridReverb2](https://github.com/Louis-Deng/HybridReverb2) room response feeds a late reverb after the mic pickups. The room stays selected when you change instruments. Older sessions open dry.

On mapped instruments the stereo signal combines 95% external radiation with 5% local pressure. Mono uses the exterior field at the outlet. The model sums delayed contributions from the bell, open vents and flute embouchure. The editor displays the original cylinder reductions. Matching factory bodies use additional inlet and taper detail internally. Edited bodies use their supplied dimensions. See the [measurements and limitations](todo/timbre.md#verification-results). An aperiodic breath envelope drives a pressure-responsive valve or air jet coupled to the bore. Note velocity controls how quickly pressure builds and the tongue opens. Soft strikes ease in and hard strikes admit air immediately. Overlapping notes of different pitches on a mapped instrument share one continuous breath. Expression controls sustained pressure on mapped instruments. In Unrestricted mode velocity also sets the pressure target. Key mapping supplies the playing technique, including tension, register, vent openings and variable tubing. The player favors a broad register. Bore feedback determines the sounding pitch, which can differ from the displayed note. In Unrestricted mode the keys gate the same instrument without imposing equal-tempered pitch. The bore and microphone positions still affect tone and level. Some outlet notes can be quiet.

See the [acoustic theory](docs/physmod-imp/theory.md), [MATLAB comparison](matlab/README.md) and [implementation plan](todo/plan.md). See the [task index](todo/README.md) for separate DSP and UI work.

The [Arabesque test](docs/Arabesque.md) plays the opening twice in 75 seconds with ten modern wind instruments sharing three voices. The [factory sweep](todo/plan.md#hosted-capture) checks every playable key separately.

## MIDI sustain

All 58 factory key maps respond to MIDI 1.0 controls on the playing channel. Hold a note in the selected map’s range, raise CC1 to 64, then sweep CC14 and CC11 independently.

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

### 1.6.0

All 43 expansion presets now load individual concert tuning and the 36/64 stereo microphone placement. Original tuning restores zero offset. The 58 preset IDs, playing charts and historical reference pitches stay unchanged.

Revised brass and reed responses improve register stability. The F basset horn and B♭ contrabass clarinet now ascend through the soft register break at both tuning settings. The piccolo trumpet still has upper-register reversals and the sopranino sax runs sharp on palm notes.

See the [development milestones and complete changes since 1.5.0](docs/Milestones.md), [paired pitch study](todo/expansion-tuning.md) and [Arabesque test](docs/Arabesque.md).

### 1.5.0

Phase 3 adds bass oboe, heckelphone, C and D clarinets, A basset clarinet, E♭ contra-alto clarinet, B♭ bass sax, E♭ sopranino sax and both B♭ tenor and F bass Wagner tubas. The 341 additional keys bring the bank to 58 instruments and 1,914 mapped configurations. See the [recordings, measurements and reconstruction limits](todo/phase3-results.md).

The existing 48 IDs stay in place. Check host automation of Preset because normalized choice positions change with the larger list. The bore display now counts fourth and fifth valve loops only once.

### 1.4.0

Phase 2 adds low-A E♭ baritone sax, contrabassoon, G alto flute, C bass flute, A and E♭ clarinets, B♭ bass clarinet to low C, F basset horn, E♭ alto clarinet and B♭ contrabass clarinet. These ten presets add 350 mapped keys, bringing the bank to 48 instruments and 1,573 configurations. See the [measurements and known response issues](todo/phase2-results.md).

The existing 38 preset IDs stay in place. Check host automation of Preset because the larger choice list changes normalized step positions.

### 1.3.0

Phase 1 adds alto and tenor saxophones, oboe d’amore, four modern trombones and 16 valved brass instruments. The 23 new presets start at zero mouthpiece offset and add 765 playable configurations for a total of 1,223. See the [recording results and known register issues](todo/phase1-results.md).

The first 15 preset IDs stay in place. Check existing host automation of Preset because the expanded choice list changes normalized step positions.

### 1.2.0

One grouped Preset menu replaces the two selectors. The plugin derives the playing map from the factory preset and ignores independent mappings from older projects. Sessions retain the source instrument and its customized state. The separate Fingering automation parameter has been removed.

The ten concert presets load their Arabesque tuning offsets and pickup positions. Switching to original tuning or adjusting the mouthpiece preserves the playing map. The editor identifies flute register venting. Updated soprano sax reed damping improves octave stability. See the [intonation audit](todo/concert-tuning.md) for remaining pitch deviations.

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

## References

The [instrument studies](todo/instruments.md#factory-instruments) identify the measurements, tables and figures used for each reconstruction. The [acoustic theory](docs/physmod-imp/theory.md), [player parameters](todo/dsp.md), [listening tests](todo/timbre.md) and [Arabesque arrangement](docs/Arabesque.md) explain how the project uses the sources below.

### Acoustics and physical modeling

Almeida, A., Vergez, C., & Caussé, R. (2007). Quasi-static non-linear characteristics of double-reed instruments. *The Journal of the Acoustical Society of America, 121*(1), 536–546. https://doi.org/10.1121/1.2390668

Boutin, H., Smith, J., & Wolfe, J. (2019). The acoustics of the trombone: How do players lip up and down? In *Proceedings of the 26th International Congress on Sound and Vibration*. https://phys.unsw.edu.au/jw/reprints/ICSV-Boutin-final.pdf

Bromage, S., Campbell, M., & Gilbert, J. (2010). Open areas of vibrating lips in trombone playing. *Acta Acustica United With Acustica, 96*(4), 603–613. https://www.research.ed.ac.uk/en/publications/open-areas-of-vibrating-lips-in-trombone-playing/

Carter, S. (1998). Early trombones in America’s Shrine to Music Museum. *Historic Brass Society Journal, 10*, 92–115. https://www.historicbrass.org/images/hbj/hbj-1998/HBSJ_1998_JL01_005_Carter.pdf

Chabassier, J., & Auvray, R. (2022). Control parameters for reed wind instruments or organ pipes with reed induced flow. In *Proceedings of the 25th International Conference on Digital Audio Effects*. https://www.dafx.de/paper-archive/2022/papers/DAFx20in22_paper_42.pdf

Chen, J.-M., Smith, J., & Wolfe, J. (2009). Saxophone acoustics: Introducing a compendium of impedance and sound spectra. *Acoustics Australia, 37*(1), 18–23. https://phys.unsw.edu.au/jw/reprints/ChenetalAA.pdf

Debut, V., Kergomard, J., & Laloë, F. (2003). *Analysis and optimisation of the tuning of the twelfths for a clarinet resonator* [Preprint]. arXiv. https://arxiv.org/abs/physics/0309051

Fletcher, N. H. (1975). Acoustical correlates of flute performance technique. *The Journal of the Acoustical Society of America, 57*(1), 233–237. https://phys.unsw.edu.au/music/people/publications/Fletcher1975.pdf

Fletcher, N. H. (2000). The physiological demands of wind instrument performance. *Acoustics Australia, 28*(2), 53–56. https://phys.unsw.edu.au/music/people/publications/Fletcher2000a.pdf

Fréour, V., Guillot, L., Masuda, H., Usa, S., Tominaga, E., Tohgi, Y., Vergez, C., & Cochelin, B. (2020). Numerical continuation of a physical model of brass instruments: Application to trumpet comparisons. *The Journal of the Acoustical Society of America, 148*(2), 748–758. https://doi.org/10.1121/10.0001603

Kelly, J. L., Jr., & Lochbaum, C. C. (1962). Speech synthesis. In *Proceedings of the Fourth International Congress on Acoustics* (Paper G42).

Lefebvre, A., Scavone, G. P., & Kergomard, J. (2012). *External tonehole interactions in woodwind instruments* [Preprint]. arXiv. https://arxiv.org/abs/1207.5490

Levine, H., & Schwinger, J. (1948). On the radiation of sound from an unflanged circular pipe. *Physical Review, 73*(4), 383–406. https://doi.org/10.1103/PhysRev.73.383

Li, W., Almeida, A., Smith, J., & Wolfe, J. (2016). How clarinettists articulate: The effect of blowing pressure and tonguing on initial and final transients. *The Journal of the Acoustical Society of America, 139*(2), 825–838. https://doi.org/10.1121/1.4941660

Moore, T. R. (2016). The acoustics of brass musical instruments. *Acoustics Today, 12*(4), 30–37. https://acousticstoday.org/wp-content/uploads/2018/08/The-Acoustics-of-Brass-Musical-Instruments-Thomas-R.-Moore.pdf

Myers, H. W., Berney, B., & Brown, A. (n.d.). *An important case study: The Augsburg Futteral*. https://www.adrianbrown.org/Articles/Brown_case_study.pdf

Rindel, J. H. (2021). Acoustical aspects of the transverse flute from 1700 to present. In *Proceedings of the Baltic-Nordic Acoustics Meeting*. https://vmcollectables.com/wp-content/uploads/2022/10/Acoustical-aspects-of-the-transverse-flute-from-1700-to-present.pdf

Roudabush, K. (2017). *The flute in transition: A comparison of extant flutes from circa 1650 to 1715* [Doctoral dissertation, Indiana University]. IU ScholarWorks. https://scholarworks.iu.edu/dspace/items/79f47902-1bd1-460e-8cf1-3cb369033d22

Scavone, G. P., & Smith, J. O., III. (1997). Digital waveguide modeling of woodwind toneholes. In *Proceedings of the International Computer Music Conference*. International Computer Music Association. https://www.music.mcgill.ca/caml/lib/exe/fetch.php?media=publications%3Aicmc97_scavone.pdf

Smith, J. O., III. (2010). Delay line interpolation. In *Physical audio signal processing*. W3K Publishing. https://www.dsprelated.com/freebooks/pasp/Delay_Line_Interpolation.html

Szwarcberg, N., Colinot, T., Vergez, C., & Jousserand, M. (2025). *Geometric sensitivity of modal parameters in wind instrument models: A case study on saxophone intonation* [Preprint]. arXiv. https://arxiv.org/abs/2506.16220

Szwarcberg, N., Colinot, T., Vergez, C., & Jousserand, M. (2026). *How localized nonlinear losses condition the acoustical design of a self-sustained oscillator: The clarinet and its register hole* [Preprint]. arXiv. https://arxiv.org/abs/2601.01981

Wang, S., Maestre, E., & Scavone, G. (2021). Acoustical modeling of the saxophone mouthpiece as a transfer matrix. *The Journal of the Acoustical Society of America, 149*(3), 1901–1912. https://doi.org/10.1121/10.0003814

Wolfe, J., Boutin, H., Hanna, N., & Smith, J. (2026). What might the trombone teach us about the singing voice?—A tutorial review. *Journal of Voice, 40*(4), 999–1013. https://doi.org/10.1016/j.jvoice.2024.02.006

Wolfe, J., Fletcher, N. H., & Smith, J. (2015). The interactions between wind instruments and their players. *Acta Acustica United With Acustica, 101*(2), 211–223. https://doi.org/10.3813/AAA.918820

Wolfe, J., Smith, J., & Green, M. (2003). The effects of placement of the head joint stopper on the impedance spectra of transverse flutes. In C. Don (Ed.), *Proceedings of the Eighth Western Pacific Acoustics Conference*. Australian Acoustical Society. https://phys.unsw.edu.au/jw/reprints/stoppers.pdf

### Instrument measurements, patents and playing guides

Breithaupt, L. (2014, October). Back to the Baroque, a look at traverso flute. *Flute Talk*. https://theinstrumentalist.com/october-2014-flute-talk/back-to-the-baroque-a-look-at-traverso-flute/

Burns, M. (n.d.). *Bassoon fingering issues*. https://michaelburnsbassoon.com/wp-content/uploads/2022/10/Bassoon-Fingering-Issues-by-Michael-Burns.pdf

Davidson, F. (n.d.). [Piccolo setup and stopper spacing]. https://www.fergusdavidson.com/welcome

De Lancie, J., & Moennig, W. H. (1964). *Wind instruments* (U.S. Patent No. 3,161,102). U.S. Patent and Trademark Office. https://patents.google.com/patent/US3161102A/en

Museum Vleeshuis. (n.d.-a). *De Prins oboe in C* (AV.2011.022.001) [Instrument measurements]. https://museumvleeshuis.be/sites/vleeshuis/files/De%20Prins%20oboe%20AV.2011.022.001_0.pdf

Museum Vleeshuis. (n.d.-b). *Triebert English horn in F* (AV.2000.001.072) [Instrument measurements]. https://museumvleeshuis.be/sites/vleeshuis/files/Triebert%20English%20horn%20AV.2000.001.072_0.pdf

Nagahara, K. (2001). *Piccolo* (U.S. Patent No. 6,259,010). U.S. Patent and Trademark Office. https://patents.google.com/patent/US6259010B1/en

Rachor, D. (n.d.). [Comparative bassoon measurements, Heckel1-Murry data set]. https://davidrachor.com/wp-content/uploads/2025/03/HeckelJA-Comparison-Bassoon-Data-Spreadsheets-v2.pdf

Ted Brown Music. (n.d.). *Yamaha standard French horn mouthpiece 32C4*. https://tedbrownmusic.com/yamaha-standard-french-horn-mouthpiece-32c4

University of New South Wales, Music Acoustics. (n.d.-a). *Baroque flute* [Fingering diagrams and impedance spectra]. [D4](https://phys.unsw.edu.au/music/flute/baroque/D4.baroque.html), [A5](https://phys.unsw.edu.au/music/flute/baroque/A5.baroque.html), [A♯5](https://phys.unsw.edu.au/music/flute/baroque/Asharp5.baroque.html), [C6](https://phys.unsw.edu.au/music/flute/baroque/C6.baroque.html), [D6](https://phys.unsw.edu.au/music/flute/baroque/D6.baroque.html), [G♯5](https://phys.unsw.edu.au/music/flute/baroque/Gsharp5.baroque.html)

University of New South Wales, Music Acoustics. (n.d.-b). *Brass instrument acoustics*. https://phys.unsw.edu.au/jw/brassacoustics.html

University of New South Wales, Music Acoustics. (n.d.-c). *Clarinet acoustics*. https://phys.unsw.edu.au/jw/clarinetacoustics.html

University of New South Wales, Music Acoustics. (n.d.-d). *Cutoff frequencies and cross fingering*. https://phys.unsw.edu.au/jw/cutoff.html

University of New South Wales, Music Acoustics. (n.d.-e). *Flute acoustics: Measurement methods*. https://phys.unsw.edu.au/music/flute/methods.html

University of New South Wales, Music Acoustics. (n.d.-f). *Modern flute with B foot* [Fingering diagrams and impedance spectra]. [D6](https://phys.unsw.edu.au/music/flute/modernB/D6.html), [C7](https://phys.unsw.edu.au/music/flute/modernB/C7.html)

University of New South Wales, Music Acoustics. (n.d.-g). *Saxophone acoustics*. https://phys.unsw.edu.au/jw/saxacoustics.html

Wolfe, J. (n.d.). [Air speed in wind instruments]. University of New South Wales. https://phys.unsw.edu.au/jw/air-speed.html

Woodwind Fingering Guide. (n.d.-a). *Clarinet fingering chart*. https://www.wfg.woodwind.org/clarinet/cl_fing.html

Woodwind Fingering Guide. (n.d.-b). *Clarinet fingering guide*. https://www.wfg.woodwind.org/clarinet/

Woodwind Fingering Guide. (n.d.-c). *Oboe fingering chart*. https://www.wfg.woodwind.org/oboe/ob_fing.html

Woodwind Fingering Guide. (n.d.-d). *Oboe fingering guide*. https://www.wfg.woodwind.org/oboe/

Woodwind Fingering Guide. (n.d.-e). *Saxophone fingering guide*. https://www.wfg.woodwind.org/sax/

Woodhouse, J. (n.d.). Brass instruments. In *Euphonics* (Section 11.5). https://euphonics.org/11-5-brass-instruments/

Yamaha Corporation. (n.d.-a). *Brass mouthpieces* [Catalog, pp. 42–43]. https://data.yamaha.com/en/download/files/2928433/

Yamaha Corporation. (n.d.-b). *How to play the horn*. Musical Instrument Guide. https://www.yamaha.com/en/musical_instrument_guide/horn/play/

Yamaha Corporation. (n.d.-c). [Oboe mechanism and fingering]. Musical Instrument Guide. https://www.yamaha.com/en/musical_instrument_guide/oboe/mechanism/mechanism002.html

Yamaha Corporation. (n.d.-d). [Trombone slide positions]. Musical Instrument Guide. https://www.yamaha.com/en/musical_instrument_guide/trombone/mechanism/mechanism004.html

Yamaha Corporation. (n.d.-e). *YBB-201* [Tuba specifications]. https://usa.yamaha.com/musical-instruments/brass-woodwinds/products/tubas/ybb-201/specs.html

Yamaha Corporation. (n.d.-f). *YHR-314II* [Horn specifications]. https://usa.yamaha.com/musical-instruments/brass-woodwinds/products/frenchhorns/yhr-314ii/specs.html

Yamaha Corporation. (n.d.-g). *YTR-2330* [Trumpet specifications]. https://usa.yamaha.com/musical-instruments/brass-woodwinds/products/trumpets/bb-trumpets/ytr-2330/specs.html

### Scores, recordings and microphone techniques

Debussy, C. (2011). *Première arabesque* [Piano score]. Mutopia Project. https://www.mutopiaproject.org/cgibin/piece-info.cgi?id=1777

DPA Microphones. (n.d.-a). *Classical orchestra, AB stereo*. https://www.dpamicrophones.com/mic-university/how-to-mic/how-to-ab-stereo-mic-an-orchestra/

DPA Microphones. (n.d.-b). *Mary Mazurek* [Engineer profile]. https://www.dpamicrophones.com/masters-club/members/mary-mazurek/

Georg Neumann GmbH. (n.d.-a). *Recording brass*. https://www.neumann.com/en-gb/knowledge-base/neumann-im-homestudio/homestudio-academy/recording-brass

Georg Neumann GmbH. (n.d.-b). *Recording woodwinds*. https://www.neumann.com/en-us/knowledge-base/neumann-im-homestudio/homestudio-academy/recording-woodwinds

Philharmonia Orchestra. (n.d.). *Sound samples* [Audio recordings]. https://philharmonia.co.uk/resources/sound-samples/

Schoeps. (n.d.). *MSTC 74* [Stereo microphone specifications]. https://schoeps.de/en/products/stereo/stereo-microphones/mstc-74.html

Shure. (n.d.). *Microphone techniques for recording*. https://www.shure.com/damfiles/default/global/documents/publications/en/performance-production/microphone_techniques_for_recording_english.pdf-bb0469316afdb6118691d2f3f5e3ff01.pdf

skratchdot. (n.d.). *Philharmonia samples* (Revision 717b7de) [Audio archive]. GitHub. https://github.com/skratchdot/philharmonia-samples/tree/717b7de2bcae05e44aa8a3dde143c8d093b8f6c8/audio

### Software and reference implementations

ccache contributors. (n.d.). *ccache* [Computer software]. https://ccache.dev/

Cuthbert, M. S., & music21 contributors. (n.d.). *music21* (Version 10.5.3) [Computer software]. PyPI. https://pypi.org/project/music21/10.5.3/

Deng, L. (n.d.-a). *[hw6q1.m](matlab/hw6q1.m) and [hw6q2.m](matlab/hw6q2.m)* [MATLAB adaptations of G. P. Scavone’s ZinMatrix.m and ZinWaveguide.m].

Deng, L. (n.d.-b). *LDSP HybridReverb2* [Source code]. GitHub. https://github.com/Louis-Deng/HybridReverb2

GNU Project. (n.d.). *GNU Octave* [Computer software]. https://octave.org/

Homebrew contributors. (n.d.). *Homebrew* [Computer software]. https://brew.sh/

JUCE Team. (n.d.). *JUCE* (Version 8.0.13) [Computer software]. GitHub. https://github.com/juce-framework/JUCE/tree/8.0.13

Kitware. (n.d.). *CMake* [Computer software]. https://cmake.org/

MathWorks. (n.d.). *MATLAB* [Computer software]. https://www.mathworks.com/products/matlab.html

Ninja contributors. (n.d.). *Ninja* [Computer software]. https://ninja-build.org/

NumPy developers. (n.d.). *NumPy* [Computer software]. https://numpy.org/

OpenWind developers. (n.d.). *OpenWind* (Version 0.12.4) [Computer software]. PyPI. https://pypi.org/project/openwind/0.12.4/

Python Software Foundation. (n.d.). *Python* [Computer software]. https://www.python.org/

Scavone, G. P. (1999, February). *[reflpoly.m](matlab/reflpoly.m)* [MATLAB function]. Center for Computer Research in Music and Acoustics, Stanford University.
