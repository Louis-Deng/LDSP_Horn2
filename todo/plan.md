# Horn2 physical modeling plan

[0.4.2 selective randomization](randomize.md).

Horn2 is a monophonic MIDI instrument. It starts with Lip, Waveguide and 64 seeded segments. Both bore methods share geometry, air properties and radiation. Switch methods on a held note to compare them with the same excitation. The [theory](../docs/physmod-imp/theory.md) separates the three-cylinder MATLAB fixture from the playable geometry.

## Hosted capture

The Linux Debug VST3 host plays every supported MIDI key in ascending order for each of the 16 factory instruments, skipping gaps in the lab trumpet map. It sends 465 notes at velocity 0.8. Each note lasts 200 ms and attacks are 180 ms apart, including preset transitions. At 48 kHz this gives 9,600 samples per gate and 960 samples of overlap. The final note ends at 83.72 s, followed by 40 ms of release. The host checks automatic key mapping and instrument type selection, finite stereo samples and sustained output on both channels for every note. Earlier captures below are historical records.

## Development priorities

- Follow the [DSP plan](dsp.md) for mechanical self-oscillation, fractional delays, thermoviscous losses, radiation fitting and radiated output. The current voice uses periodic valve motion with nonlinear feedback and monitors inlet pressure.
- Follow the [UI plan](ui.md) for controls and accessibility. Test sustained switching, automation and preset recall separately from the fresh-note capture.
- Validate 64-bit Release builds on Linux and Windows (VST3) and macOS (VST3 and AU).

## First regression test

Use the 350 mm cylinder with an 8 mm radius at 44.1 kHz. Start with empty buffers and zero filter state. Apply one unit of volume velocity at sample 0, followed by zeros. Compare inlet pressure divided by the inlet characteristic impedance.

| Zero-based sample | Expected normalized pressure | What it checks |
| --- | ---: | --- |
| 0 | 1 | Inlet scaling |
| 1 through 87 | 0 | No premature return |
| 88 | −0.43316 | Two 44-sample delays, reflection polarity and the sum of both inlet waves |

For the last row, the first reflection coefficient is 0.98 × (−0.221). With zero drive at sample 88, both inlet waves equal that reflection. MATLAB stores this sample at index 89.

## Instrument bore research log

Working branch `research/bore-presets`, based on 0.4.2. The three literature searches below cover nine individual instruments or published models. Two are trombones and three are historical flutes. The preset supplies the initial excitation family. The original dimensions below precede the [port extensions](#input-and-output-reference-planes). Fingerings, side branches, bends, reed mechanics and measured radiation loads are outside this bank.

### 1. Normalize the measurements

Read each row from inlet to outlet. Axial stations become lengths by subtraction. Sounding length is the cited air path, which may exclude fittings. ID means inside diameter. A radius becomes twice its value, and a cross-sectional area S becomes D = 2√(S/π). A taper or bell is represented by steps. Section boundaries and diameters are estimates unless explicitly reported in the source notes. A change in diameter at one station introduces a junction with no added length.

Each entry below is **length (mm) × inside diameter (mm) → characteristic impedance (MPa·s/m³)**. All impedances are calculated using [Horn2 air properties](../docs/physmod-imp/theory.md), with pressure divided by volume flow. For D in mm, Zc in these units is 4 × 1.1769 × 347.23 / (π D²). Length sets delay independently. The solver uses Zc/Zc,inlet = (D_inlet/D)². Specific impedance (pressure/particle velocity) must be divided by area to use this convention. An instrument's measured input impedance spectrum includes reflections and termination effects and cannot be assigned directly to individual cylinders.

| ID and editor label | Total mm | Sections in order |
|---|---:|---|
| 1 Lissieu flute | 502.4 | 502.4 × 16 → 2.0325 |
| 2 Assisi flute | 580 | 290 × 19.2 → 1.4114 · 290 × 15.7 → 2.1109 |
| 3 Haka flute | 645 | 322.5 × 18.5 → 1.5203 · 322.5 × 16.7 → 1.8657 |
| 4 Clarinet body | 509 | 28.5 × 14.7 → 2.4079 · 35 × 15.05 → 2.2972 · 340 × 14.5 → 2.4747 · 33.5 × 14.8 → 2.3754 · 39 × 16 → 2.0325 · 13.2 × 17.65 → 1.6702 · 19.8 × 20.3 → 1.2626 |
| 5 Soprano sax F4 | 396 | 99 × 12.21 → 3.4901 · 99 × 18.22 → 1.5674 · 99 × 24.24 → 0.8855 · 99 × 30.25 → 0.5686 |
| 6 Oboe cone | 487 | 115.5 × 5.5 → 17.2005 · 115.5 × 8.5 → 7.2016 · 128 × 11.66 → 3.8271 · 128 × 14.99 → 2.3156 |
| 7 Lab trumpet | 600 | 3 × 15.64 → 2.1271 · 17.7 × 9.645 → 5.5932 · 65.3 × 6.075 → 14.0985 · 241 × 11.64 → 3.8403 · 147 × 19.75 → 1.3339 · 126 × 48.25 → 0.2235 |
| 8 Franck tenor | 2677.5 | 1659.5 × 9.4 → 5.8886 · 365 × 12.3 → 3.4392 · 513 × 23.4 → 0.9502 · 140 × 77.25 → 0.0872 |
| 9 Fiebig alto | 2001.5 | 1229 × 9.6 → 5.6458 · 185.5 × 11.9 → 3.6743 · 447 × 16.2 → 1.9826 · 140 × 61.25 → 0.1387 |

### 2. Source checks and reductions

#### Transitional flutes

Kelly Nivison Roudabush, [*The Flute in Transition*](https://scholarworks.iu.edu/iuswrrest/api/core/bitstreams/475287df-9e59-4518-80c8-740d41b210f6/content), Indiana University, 2017, Table 2.4. The table gives sounding length and internal bore extrema in mm. Embouchure measurements describe the side opening and are excluded. For tapered bores, the midpoint step is a modeling choice. The table does not locate the extrema along the axis.

| Specimen | Sounding length | Bore max → min | Proposed cylinders L × D, inlet first |
|---|---:|---:|---|
| Lissieu, Vienna | 502.4 | 16 → 16 | 502.4 × 16 |
| Anonymous, Assisi | 580 | 19.2 → 15.7 | 290 × 19.2, 290 × 15.7 |
| Haka, Amsterdam | 645 | 18.5 → 16.7 | 322.5 × 18.5, 322.5 × 16.7 |

#### Reed bores

For the table above, air follows Horn2 (1.1769 kg/m³, 347.23 m/s). Side holes, reed cavities and radiation corrections are excluded.

- **Buffet Crampon clarinet body, 509 mm.** Debut, Kergomard & Laloë, [Table 3](https://arxiv.org/pdf/physics/0309051#page=22), give axial position and diameter in mm. Use 89/14.8, 117.5/14.6 then 117.5/15.6, 152.5/14.5, 492.5/14.5, 526/15.1, 565/16.9, 578.2/18.4, 598/22.2. Difference positions and average adjacent diameters, preserving the joint step. Omit the mouthpiece region and final flare to 664/60.
- **Soprano saxophone F4 cone, 396 mm.** Szwarcberg et al., [§3, Table 1 and Fig. 2](https://arxiv.org/pdf/2506.16220#page=7), model a truncated cone with inlet radius 4.6 mm and half-angle 1.74°. Use D(x) = 9.2 + 2x tan(1.74°) at four equally spaced section midpoints.
- **Oboe main cone, 487 mm.** De Lancie & Moennig, [US3161102A, Fig. 1 description](https://patents.google.com/patent/US3161102A/en), describe a conventional oboe as baseline for their invention. From reed seat c to joint e the diameter rises from about 4 to 10 mm over 213 + 18 mm. Continue that uniform slope another 256 mm to h, omitting the 91 mm bell flare. Divide each joint span in half.

#### Lip-driven profiles

The pairs below are length × representative diameter in mm, ordered inlet to outlet. Diameters use the arithmetic mean of each section's endpoints, including a straight-line simplification of the spline.

- **Short laboratory trumpet** — [Morrison & Worland, JASA 151 (2022), Table I and Fig. 3](https://par.nsf.gov/servlets/purl/10391391#page=3). This 600 mm illustrative model deliberately shortens the experimental hose. Convert OpenWind station differences from metres to mm and double radii. The cup, curved cup, backbore, tube and two funnel sections have endpoint diameters 15.64→15.64, 15.64→3.65, 3.65→8.5, 11.64→11.64, 9.5→30 and 30→66.5. Use 3×15.64, 17.7×9.645, 65.3×6.075, 241×11.64, 147×19.75, 126×48.25.
- **Franck tenor trombone (1744)** — [Carter, Historic Brass Society Journal (1998), #4896, pp. 96–97](https://www.historicbrass.org/images/hbj/hbj-1998/HBSJ_1998_JL01_005_Carter.pdf#page=6). Sounding length 2677.5, slide bore 9.4, bell receiver ID 12.3, conical portion 653, throat 34.5 at 140 from the 120 bell. Use 1659.5×9.4, 365×12.3, 513×23.4, 140×77.25.
- **Fiebig alto trombone (1771)** — [Carter, #5946, pp. 98–99](https://www.historicbrass.org/images/hbj/hbj-1998/HBSJ_1998_JL01_005_Carter.pdf#page=8). Sounding length 2001.5, slide bore 9.6, bell receiver ID 11.9, conical portion 587, throat 20.5 at 140 from the 102 bell. Use 1229×9.6, 185.5×11.9, 447×16.2, 140×61.25. The printed total equals the slide plus bell length despite a listed 41.5 overlap. This model retains the printed total.

For both trombones the first length is the slide air column without mouthpiece. The second fills the remaining distance before the cone at assumed constant receiver ID. The last two approximate the flare on either side of the throat. The full bell profile and receiver transitions are unresolved.

### 3. Preset and editor integration

The [bank](../Source/Audio/Instruments/InstrumentPresets.h) stores mm pairs and converts to metres and radii for both solvers. Presets bypass the 30–540 mm custom length range. The diagram shows requested geometry, with decimals rounded for display. Cumulative delay rounding can collapse short sections. In particular the 3 mm trumpet cup receives a minimum one-sample inlet delay at 44.1 kHz.

The host parameter `instrument` uses 0 for Custom and the IDs above. Old sessions default to Custom. Selecting a bore overrides the manual excitation while preserving the stored Custom settings, solver and attenuation. Return to Custom to resume editing. Reset creates a seed-zero custom bore with the selected count. A successful roll also switches to Custom. Clear length, total length and diameter locks before rolling a preset because seeds cannot preserve those measurements. Count alone can stay locked.

### 4. Verification

- The Instrument, Bore, Profile and Voice tests passed with g++ in C++20 mode at -O2. [InstrumentTest](../tests/InstrumentTest.cpp) checks all nine length sums, lock behavior, finite nonzero returns and healthy impulse responses. Matrix and Waveguide agreed within 0.0001 over 12,000 samples per geometry at 44.1, 48 and 96 kHz. This tests the implementations against each other. Acoustic validation against measured spectra remains open.
- Linux x86-64 Debug VST3 passed the five-second JUCE capture. The ignored cloud build helper needed an update for the current portable CMake file. Xvfb needed local socket access outside the sandbox. The first interactive capture showed the diagram one selection behind. The editor now defers the refresh until raw parameter values update. On repeat, the menu showed all nine entries, Soprano sax F4 drew four 99 mm sections at 396 mm total and disabled count editing, and Reset drew four custom sections totaling 180 mm. Reviewed the default capture against the SVG. Release builds and DAW session round trips remain unverified.
- 0.4.3 passed the extended [hosted capture](#hosted-capture). Both streams lasted 17.100 s, with 342 video frames at 20 fps. Reviewed the four Custom configurations and all nine preset diagrams in order. The host confirmed a silent lead, finite samples and audible output on both channels in each slot. The cloud host and recording stay outside Git in `/workspace/horn2-environment/ui-test`.

### 5. Match excitation to instrument

On `feature/preset-excitation`, each named bore carries its source. Flutes use Air Jet, the three reed instruments use Reed and the three brass instruments use Lip. This applies during automation and session recall, including existing 0.4.3 presets. The host Excitation parameter remains the manual Custom setting. Returning to Custom restores its current value. The solver is independent.

The flute prototype drives a saturating, signed jet split with MIDI phase, breath and returning pressure. Source changes use the voice smoothing time. The model omits jet travel time, turbulence and a separate embouchure radiation load. Oboe uses the existing shared reed model. Single and double reed mechanics are unresolved.

Instrument, Voice, Profile and Bore tests passed. The instrument test checks assignment and finite sustained output for all nine profiles with both methods at 44.1, 48 and 96 kHz.

The 17.1-second Linux Debug host capture passed. The host selected each preset without touching manual excitation. Reviewed all nine source labels and diagrams and confirmed audible stereo in each slot.


### 6. Editable presets and ports

This revision supersedes the fixed source selector in section 5. Named presets load the three-way source, zero added loss, Waveguide and both distances. Editing a parameter selects Custom. A saved geometryBase retains the original cylinders for edits to the ports, source, loss, locks or method. Changing generator parameters replaces the measured bore. Loading an older state fills missing distances from the named preset or zero for Custom.

The full diagram and segment window include the physical extensions below. The DSP trims partial cylinders at the two markers and skips cylinders outside the interval, with at least 1 mm between ports. This treats the outlet as a new open termination and retains the inlet pressure monitor. It omits side branches, reflections beyond either marker and independent microphone pickup. Both distances are host parameters in mm.

#### Input and output reference planes

Offsets in mm are measured inward from the left and right ends of the **modeled bore**. The sources describe physical openings or model boundaries. Selecting one opening for a drive or output is a modeling decision. The measurements do not specify microphone placement or acoustic end corrections.

| Preset | In / out (mm) | Evidence and limits |
|---|---:|---|
| Lissieu, Assisi, Haka flutes | 17 / 0 | [Roudabush, Table 2.4](https://scholarworks.iu.edu/iuswrrest/api/core/bitstreams/475287df-9e59-4518-80c8-740d41b210f6/content#page=30) reports sounding lengths, without individual cork offsets. [Wolfe, Smith & Green, 2003, Fig. 1](https://phys.unsw.edu.au/jw/reprints/stoppers.pdf) give a typical 17 mm stopper-to-embouchure separation for a transverse flute. This is a modern proxy. Extend the first cylinder by 17 mm to represent the space behind the embouchure, yielding cork-to-foot totals 519.4, 597 and 662 mm. Take the outlet at the foot for closed holes. |
| Clarinet body | 0 / 54.3 | [Debut et al., Table 3](https://arxiv.org/pdf/physics/0309051#page=22) locate tone hole 1 at 543.7 mm from the reed tip. The modeled body runs from 89 to 598 mm, giving a first-open-hole approximation 598 − 543.7 = 54.3 mm from the right, assuming holes 2–24 closed. This is one fingering, not a fixed clarinet outlet. The actual reed lies upstream of the model. |
| Soprano sax F4 | 0 / 0 | [Szwarcberg et al., Fig. 2](https://arxiv.org/pdf/2506.16220#page=7) already choose a 396 mm cone for F4. Use its two ends directly. |
| Oboe cone | 19 / 0 | [De Lancie & Moennig, Fig. 1](https://patents.google.com/patent/US3161102A/en) locate the reed seat c 19 mm inside the body and flare start h 91 mm before the bell end. Extend the first cylinder by 19 mm to span b–h (506 mm total). The added section approximates the socket. The 487 mm active span ends at h before the omitted bell. |
| Laboratory trumpet | 0 / 0 | [Morrison & Worland, Table I and Fig. 3](https://par.nsf.gov/servlets/purl/10391391#page=5) model the shortened trumpet from cup to funnel rim. Use both end planes. |
| Franck tenor and Fiebig alto | 0 / 0 | [Carter, pp. 97 and 99](https://www.historicbrass.org/images/hbj/hbj-1998/HBSJ_1998_JL01_005_Carter.pdf#page=6) excludes the mouthpieces from sounding lengths. Use receiver and bell opening. The station 140 mm from the bell describes throat diameter, not the outlet. |

#### Verification on Linux Debug VST3

The four standalone tests passed. Both methods reproduced the expected active lengths at 44.1, 48 and 96 kHz. The 17.1-second capture passed the stereo checks. In a separate interaction recording, changing the source, either marker or Advanced → Matrix selected Custom. The separate segment table opened with four 99 mm saxophone sections and refreshed on subsequent changes. A host state round trip restored the seven-cylinder 509 mm clarinet as Custom with Reed, 12 mm input and 38 mm output after loading the alto trombone. Existing automation lanes using normalized excitation values may require remapping because the third choice changes the scale.

### 7. Segment editing and playable notes

Each row in **Segment details** accepts direct millimetre entry and slider changes. The processor stores the complete edited cylinder list in host state. The existing builder thread prepares its audio representation. Editing retains the source instrument's fingering map when the label changes to Custom. Loading a preset again restores its dimensions. Changing the generator or using Reset discards the manual list. A generated Custom bore plays MIDI 0–127.

The [playing chart](../docs/physmod-imp/fingerings.csv) enumerates all 241 supported instrument and pitch pairs from [Technique.h](../Source/Audio/Instruments/Technique.h). Read holes from the inlet to the outlet. X means closed, O open and H half open. The diagram shows filled, hollow and barred circles respectively. The playing chart represents effective vents. It does not prescribe the exact finger or key on a particular historical instrument.

| Instrument | Sounding MIDI | Model |
|---|---|---|
| Lissieu | 62–86 | Six holes, half-hole D♯, forked accidentals |
| Assisi and Haka | 62–86 | Six holes plus D♯ key |
| Clarinet | 50–82 | 18 equivalent vents, third partial from 69 |
| Soprano saxophone | 56–87 | 15 equivalent vents, octave break at 72 |
| Oboe | 58–89 | 15 equivalent vents, octave break at 74 |
| Lab trumpet | 74, 81, 86, 90, 93, 96, 98 | Partials 2–8 on a fixed tube |
| Tenor and alto trombones | 40–70 and 45–75 | Seven slide positions, partials 2–6 and 8 |

[ToneHoles.h](../Source/Audio/Bore/ToneHoles.h) places effective vents by the equal-tempered length ratio for each interval. It subtracts a two-percent chimney correction from the station, assuming a half-diameter opening and effective chimney depth of 0.5% of the active span. The first open hole ends the resonator with this correction restored. Half holes and forks lower the result by one semitone where mapped. This approximation excludes downstream reflections, full tone-hole scattering and individual register vent acoustics. Slide positions scale all cylinder lengths together. Positions are relative to the current port span, including the previous clarinet outlet approximation.

Mapped MIDI keys select fingering, slide position and register. Only the partial changes the excitation frequency within a map. Airflow and tension shape the drive. The background bore rebuild can lag a fast note change. An unsupported note resets the monophonic voice at the MIDI event and silences the previous note.

### Playing techniques and evidence for register maps

MIDI notes are sounding pitches with C4 = 60 and A4 = 440 Hz. Written fingering charts require transposition. For a B♭ soprano saxophone or B♭ clarinet, subtract two semitones from the written pitch. The examples below explain register choices. The implemented map defines the playable subset. Silence outside that map means unsupported in this model. Actual players can extend ranges with alternate fingerings, lip bends or special techniques.

- **Lissieu, Assisi and Haka flutes.** [Roudabush, Table 2.4 and chapter 6](https://scholarworks.iu.edu/iuswrrest/api/core/bitstreams/475287df-9e59-4518-80c8-740d41b210f6/content#page=28) gives historical reference pitches A = 462, 390 and 408 Hz respectively. Lissieu uses Renaissance fingerings. Assisi and Haka have a D♯ key. [UNSW's baroque D4 measurement](https://www.phys.unsw.edu.au/music/flute/baroque/D4.baroque.html) shows the all-closed lowest note on its reference flute. [Six-hole fingering and cross-fingering](https://phys.unsw.edu.au/jw/cutoff.html) explain opening successively from the foot and closing downstream holes to lower intermediate pitches. For a nominal D4 instrument, D4 and D5 (62 and 74) illustrate the octave relationship. [Wolfe on air speed](https://phys.unsw.edu.au/jw/air-speed.html) relates higher registers to a shorter jet travel time, achievable with a faster jet or reduced lip-to-edge distance. Transferring these patterns to the three museum geometries is an approximation.
- **Buffet clarinet.** [Boehm fingering charts](https://www.wfg.woodwind.org/clarinet/) separate chalumeau, clarion and altissimo. Written E3 to B4 gives sounding D3 to A4 (50 to 69). Venting near the mouthpiece weakens the first resonance, favoring the third. The normal register break spans a twelfth (19 semitones for a related fingering).
- **Soprano saxophone.** [Saxophone charts](https://www.wfg.woodwind.org/sax/) start the second octave at written D5. Written D4 and D5 sound C4 and C5 (60 and 72). [Chen et al., p. 5](https://phys.unsw.edu.au/jw/reprints/ChenetalAA.pdf#page=5) contrast the saxophone's octave venting with the clarinet's twelfth. For both single reeds, the player can change reed loading and tongue height to favor higher resonances. See [Fletcher on lip tension and pressure](https://www.phys.unsw.edu.au/music/people/publications/Fletcher2000a.pdf).
- **Oboe.** [Conservatory oboe charts](https://www.wfg.woodwind.org/oboe/) group the fingering by acoustic octave, starting with B♭3 (58). D4 and D5 (62 and 74) illustrate octave venting with modified fingering. The [double reed](https://www.yamaha.com/en/musical_instrument_guide/oboe/mechanism/mechanism002.html) restricts airflow. A player controls opening and lip support under pressure. Horn2's shared reed remains an approximation.
- **Laboratory trumpet.** [Morrison and Worland, Table I and Figs. 3–6](https://par.nsf.gov/servlets/purl/10391391#page=3) distinguish the 600 mm illustration from the played hose. The short fixed tube has no modeled valve paths. Its nominal harmonic spacing estimate c/(2L) ≈ 289 Hz is near D4. Selecting higher partials by increasing lip resonance and breath support gives a sparse map. The cited experiment's 271 Hz example belongs to a different length. [UNSW brass acoustics](https://phys.unsw.edu.au/jw/brassacoustics.html) explains why the first resonance can deviate strongly from that series.
- **Franck tenor and Fiebig alto trombones.** [Carter, instrument entries 4896 and 5946](https://www.historicbrass.org/images/hbj/hbj-1998/HBSJ_1998_JL01_005_Carter.pdf#page=6) reports closed-slide B♭ and E♭, both about 30 cents sharp at A = 440. Rounded fundamental references are MIDI 34 and 39. Second partials are B♭2 and E♭3 (46 and 51). [Yamaha's slide guide](https://www.yamaha.com/en/musical_instrument_guide/trombone/mechanism/mechanism004.html) describes seven positions. Each successive position lowers a given partial by roughly one semitone. Lip tension and air pressure select the partial. Exact adjustments vary by harmonic and instrument.

Any normalized airflow, lip or register coefficients are synthesis choices. The references support playing mechanisms and nominal pitch relationships, without calibrating those coefficients for the nine specimens.

#### Playing and editing verification

The six standalone tests passed. HoleTest rendered every mapped note with both solvers at 48 kHz, checking finite samples and sustained output across 482 cases. The 17.1-second Linux Debug host capture passed, including silence checks on MIDI 10 for all instruments except the trumpet, which tested the internal gap at 75. The interactive run entered 13.500 mm in the first length field and set the diameter slider to 37.875 mm. Both values survived a host state save, switch to Haka and restoration. These tests verify playback and recall, without validating simulated acoustic spectra against recorded instruments.

### 8. Independent fingering selector, 0.4.4

The main Fingering menu selects Unrestricted or any of the nine instrument maps. It controls the note range, register, air and tension, open vents and slide positions. Choosing a different map keeps the physical bore, marker offsets, excitation and solver intact and changes the Instrument label to Custom. Loading a named instrument applies its matching map. Reset clears the map. Host state saves the independent choice in `fingering`. Older sessions infer the initial map from the saved geometry base or instrument ID.

All six standalone tests and the Linux Debug VST3 capture passed. The host verified that the clarinet preset loaded its map. The recording showed the change to partial 3 at MIDI 69. A separate dropdown check selected Oboe cone while preserving the clarinet bore and switching Instrument to Custom. Reloading Clarinet body restored both labels. The host harness and recording remain outside the checkout.

### 9. Incremental JUCE builds

The [build configuration](../SETUP.md#incremental-builds) separates framework objects from version-dependent plugin code. A Linux Debug test using a temporary 0.4.5 version with ccache disabled changed the VST3 manifest while preserving all 23 framework compile commands, object timestamps and the static archive. Restoring 0.4.4 preserved the archive again. Touching PluginEditor.cpp scheduled only that source for compilation. Version changes still update the plugin sources, format wrappers and manifest helper. These checks cover the Linux Ninja build only.

### 10. Excitation by partial and full legato sweep

Each fingering map supplies a fixed fundamental. The three flutes and the lab trumpet use MIDI 62, clarinet 50, soprano sax 56, oboe 58, tenor 34 and alto 39. These are model assumptions based on the lowest mapped woodwind note, nominal trumpet fundamental or closed slide position. Multiply its A440 frequency by the selected partial. For example, the clarinet stays at 146.83 Hz from keys 50 through 68 and steps to 440.50 Hz at key 69. The incoming key still owns note-off and selects the bore configuration. Unrestricted follows MIDI directly.

All six standalone tests passed, including both solvers on 241 mapped keys and an isolated 48 kHz legato comparison with identical geometry and pressure. The [hosted capture](#hosted-capture) passed. Both streams lasted 43.44 seconds with 1,086 video frames. Reviewed all nine preset displays and checked decoded stereo signal in every note window. Drive Hz shows the expected input frequency. These checks do not establish concert tuning of the simulated output. The host, recording and timing CSV remain outside Git.

### 11. Pulse excitation

Historical experiment, superseded by [breath pressure](#16-microphones-and-breath-pressure). The PulseComb prototype replaced the sinusoidal modulation at the valve or jet. A finite approximation to a Dirac comb provides regularly spaced pressure-driving pulses. The drive still has pitch because it repeats. Fingering and slide changes alter the responding tube. Register changes alter the pulse rate without restarting phase. Breath pressure, bore feedback and the lip, reed or jet flow laws still determine the injected flow.

The pulse shape uses a Fejér kernel with DC removed and a normalized peak of one. Smoothed focus blends a broad six-harmonic pulse toward a narrower twelve-harmonic pulse. Both truncate at 40% of the sample rate before the nonlinear inlet. These are synthesis choices. Real instruments can lock to the bore through self-oscillation, which the fixed pulse clock cannot reproduce. Drive Hz in the recording denotes the repetition rate.

The former PulseCombTest checked DC removal, harmonic weights, high-frequency truncation, peak amplitude and phase continuity on a register change.

All seven standalone tests and the Linux Debug VST3 capture passed with pulse excitation. Reviewed all nine instrument displays and verified finite stereo audio with sustained signal for all 241 keys in the 43.44 s capture. The separate 12 s comparison plays the previous drive then the pulse train for Lissieu flute, clarinet and Franck tenor, with gain adjusted per excerpt.

### 12. Microphones and recording references

The Pickup panel defaults to Stereo mic when a factory instrument loads. Each mic reads local pressure at a percentage of the active column, after port offsets, vent shortening and slide extension. The left pickup starts at the neck or flute mouthpiece. The right starts at the effective outlet. Mono mic uses only that outlet on both channels. With a flute, this follows the first open vent including the existing acoustic correction, or the foot when all holes are closed. A mono host bus also uses the outlet.

The following presets translate recording practice into positions on a single instrument. These percentages are design choices. The chamber and concert widths are rounded from nominal spacings on a 600 mm column, and scale as fingering changes. They do not simulate a hall, directionality, polar patterns or free-field propagation.

| Placement | L / R | Recording basis |
| --- | --- | --- |
| Instrument | 0 / 100% | Requested neck or embouchure and outlet pair. |
| Chamber | 36 / 64% | [Mary Mazurek](https://www.dpamicrophones.com/masters-club/members/mary-mazurek/) describes paired microphones for chamber recording. The [SCHOEPS MSTC 74](https://schoeps.de/en/products/stereo/stereo-microphones/mstc-74.html) uses 170 mm spacing and a 110° ORTF angle. Only spacing guides this narrower pair. |
| Concert | 8 / 92% | [DPA orchestral A/B guidance](https://www.dpamicrophones.com/mic-university/how-to-mic/how-to-ab-stereo-mic-an-orchestra/) suggests a main pair spaced 400–600 mm above or behind the conductor. The model takes 500 mm as a reference. |
| Soloist | Air Jet 0 / 50%, Reed 50 / 100%, Lip 85 / 100% | [Shure, Microphone Techniques for Recording, pp. 13–14](https://www.shure.com/damfiles/default/global/documents/publications/en/performance-production/microphone_techniques_for_recording_english.pdf-bb0469316afdb6118691d2f3f5e3ff01.pdf#page=13) describes flute embouchure and open holes, reed holes and bell, and brass bell radiation. [Neumann woodwinds](https://www.neumann.com/en-us/knowledge-base/neumann-im-homestudio/homestudio-academy/recording-woodwinds) and [brass](https://www.neumann.com/en-gb/knowledge-base/neumann-im-homestudio/homestudio-academy/recording-brass) describe external distances and angles. We use source regions only. |

The host saves pickup mode and both positions. The menu identifies matching pairs and shows Custom for other positions. Switching to mono preserves both sliders. Older sessions default to the endpoint pair. The waveguide runs alongside both solver selections. Interior pickups sum counterpropagating waves with spatial interpolation. The outlet sums incident and reflected waves at the termination. Differences in pressure can produce unequal levels, especially near a pressure node at the open end. Mic moves slew across the column in up to 5 ms. Mono changes crossfade over 5 ms.

All eight standalone tests passed. [PickupTest](../tests/PickupTest.cpp) verifies travel time, fractional interpolation, channel reversal, mono equality and transitions for both solver choices. The Linux Debug VST3 sweep passed with 241 distinct left/right note windows in the decoded 43.44 s recording. Reviewed all nine instruments against the editor design. Separate hosted interactions exercised Chamber, Concert, Soloist, both sliders, mono and return to stereo with 31.9% and 71.0% retained.

### 13. Closed ends and pickup regions

The [port evidence](#instrument-bore-research-log) identifies a cork behind the embouchure on the three transverse flutes. The reed and lip instruments have a high-impedance upstream valve during playing. None of the nine geometries has a permanently stopped downstream end. The amber cork bar indicates a physical cap and the paired strokes indicate a valve. For partial geometries the valve symbol represents the source boundary, even when a mouthpiece was omitted from the measurements. A closed finger hole remains a filled circle.

The stereo sliders now span a body-specific region. The table supersedes the full-column placement values above. Percentages in the table refer to the trimmed, sounding column.

| Retained body | Slider 0% | Slider 100% and mono |
| --- | --- | --- |
| Lissieu, Assisi, Haka | Embouchure, downstream of the cork | First effective open vent or foot |
| Clarinet, soprano sax, oboe | 33%, toward the tone holes | First effective open vent or outlet |
| Lab trumpet, Franck tenor, Fiebig alto | 85%, toward the flare | Bell |
| Generated tube | Inlet | Outlet |

The starting points for reeds and brass are design approximations based on the recording guidance in section 12. They are not measured radiation boundaries. Chamber and Concert retain their relative widths within each region. Soloist uses the first half for flutes and the last half otherwise. Stored slider percentages are preserved, so older reed and brass sessions sound different. Changing excitation or fingering alone leaves the body type intact. Mono still uses a single outlet tap.

L/R or M marks the pressure sampling positions. The diagram and DSP use the same open-vent length correction. Slide extension scales the column uniformly, so the diagram uses fractional positions on the reference tube. The flute cork stub is excluded from playback as before. The graphic does not add a separate resonator behind the embouchure.

All eight standalone tests passed, including stereo checks for 241 fingerings on both solvers. The 43.44 s Debug VST3 capture passed with distinct left and right channels for every note. Reviewed all nine diagrams and checked mono and custom stereo indicators separately. During rapid transitions the editor timer can show the previous key briefly after the host meter advances.

### 14. Inline bore controls

The 720 × 516 editor puts Pickup and the stereo placement menu to the right of Bore profile. The teal input and blue output share the top track. The lower track spans the allowed pickup region and follows the sounding length. Drag L and R to position the stereo mics. Arrow keys change the selected mic by one percentage point, or 0.1 with Shift. Double-click a percentage to type it. Mono shows a fixed M at the active outlet. Both tracks stagger close handles vertically so users can still move them independently. MIDI and fingering details sit below the lower track. The audio parameters and saved positions are unchanged.

The Linux Debug VST3 host passed all 241 notes. Reviewed all nine layouts in the 43.44 s capture against the SVG. Separate hosted checks moved both ports, changed placement, switched between stereo and mono, entered 0% for the right pickup and separated coincident mic markers and closely spaced ports.

### 15. Orchestral models and key mapping

Preset loads the dimensions, excitation, offsets, playing scheme, type and pickup defaults. Key mapping uses concert MIDI to select pressure multiplier, tension, partial, effective vent and variable tubing. Instrument type controls the boundary conditions and pickup region. These menus can be changed independently. Either change selects Custom while preserving the current geometry. The die picks a different named mapping on a successful roll. Host state retains the original fingering ID and saves the type separately. When restoring older states, infer type from the geometry base. The first nine bank IDs still refer to the original profiles. A longer 6 m editing range accommodates the new low brass.

#### Sources and scope

The first nine profiles use the publications cited in sections 1–7. The [bore data](../docs/physmod-imp/bores.csv) includes all 58 section lengths, representative diameters, calculated characteristic impedances and offsets. The [playing chart](../docs/physmod-imp/fingerings.csv) includes all 465 combinations, valve numbers, calculated path length, slide travel and corrected vent positions.

I checked the published [music21 10.5.3 distribution](https://pypi.org/project/music21/10.5.3/) in music21/instrument.py for the lowest notes and transpositions. Flute C4, piccolo written D4 up an octave, English horn written B3 down a fifth, bassoon B♭1 and B♭ trumpet written F♯3 down a tone give the lower bounds below. The horn and tuba use the three-valve subset obtainable from nominal F1 and B♭0 fundamentals on partials 2–8, omitting the low seventh harmonic. The tuba subset starts above music21's D1 lower bound. The [OpenWind 0.12.4 distribution](https://pypi.org/project/openwind/0.12.4/) distinguishes reed mouth pressure and flute jet controls in technical/default_excitator_parameters.py. The displayed air factors are relative drive controls, not physical pressure measurements.

| Added preset | Concert MIDI | Resting path mm | Playing model |
| --- | --- | ---: | --- |
| Concert flute | 60–96 | 660 | 17 mm cork offset, octave registers |
| Piccolo | 74–103 | 295 | 9 mm cork offset, octave registers |
| English horn | 52–83 | 790 | Conical double reed |
| Bassoon | 34–65 | 2540 | Unfolded conical double reed |
| B♭ trumpet | 52–82 | 1480 | Three valves, B♭2 fundamental |
| Horn in F | 35–65 | 3700 | F side only, three valves |
| BB♭ tuba | 28–58 | 5500 | Three valves, B♭0 fundamental |

These seven are nominal models. Lengths approximate the half-wave scale at the reference fundamental, rounded for representative construction and end effects. Diameters and segment breaks are engineering estimates guided by the prior flute, oboe, trumpet and trombone reductions. The trumpet retains the laboratory model's straight tube diameter and two flare sections. The piccolo offset scales the existing 17 mm proxy. The woodwind maps use equivalent vents and octave overblowing, not mechanical finger charts. No new measured bore datasets were available. The upper limits describe the implemented registers. They do not establish concert intonation.

#### Length, boundaries and microphone position

For Carter's tenor and alto profiles the first section alone gains L × (2^(n/12) − 1), where L is the resting air path and n is position minus one. Two parallel legs make hand travel half the added length. Position seven gives 3786.56 mm with 554.53 mm travel for the tenor and 2830.55 mm with 414.52 mm travel for the alto. These are equal-temperament estimates from the cited closed lengths. The receiver and flare stay unchanged. For valved brass, add the compensated length to the second section. The sequence for lowering by 0–6 semitones is open, 2, 1, 12, 23, 13, 123. Real valve combinations require tuning corrections. Segment details preserves the resting dimensions while the diagram shows the live total.

Both solvers use the selected pressure reflection coefficient at the drive plane. Open and corked transverse instruments use −0.96 at the active opening, reed valves +0.98 and lip valves +1. The custom Open / stopped option reflects +0.98 at the far end unless an earlier vent opens. These are simplified lossy boundaries. The physical cork behind the embouchure is outside the active column.

The fixed mic rule supersedes the earlier note-relative placement. Both stereo mounts and the mono mount use the resting column. Opening a vent changes the pressure path only. Beyond that vent the pickup uses outlet pressure with a distance factor 1/(1 + d/0.25 m), a heuristic without propagation delay. Folded extra tubing adds acoustic path before downstream pickups. The bell mount remains on the bell. Motion of the external instrument and room acoustics are outside this model.

#### Verification

Nine standalone tests passed. PlayingBoreTest covers boundary returns, the two Carter slide lengths and fixed impulse arrival time across four fingerings. HoleTest checks both stereo taps with both solvers for all 465 notes. The hosted Linux Debug VST3 test passed all 16 map and type checks. Audio and video lasted 83.76 seconds with 2,094 frames. Sampling one frame per note gave exactly one pair of horizontal mic-marker coordinates per preset across the entire sweep. Decoded audio had finite nonzero signal in each channel of every note window. Levels vary considerably. These tests do not validate tuning or loudness against acoustic recordings. A separate hosted interaction changed Lissieu to the Assisi map, retained the Custom bore when changing type, then rolled an English horn map.


### 16. Microphones and breath pressure

The 720 × 640 editor gives Pickup method and Mic placement their own Microphones panel. The stereo menu identifies Instrument default, Chamber, Concert, Soloist and unmatched Custom positions. A hosted check selected Chamber, edited the left position to 25%, observed Custom and switched to mono and back. The 25% and 64% positions survived the switch. Mono displays its fixed destination.

The [player model and spectral checks](dsp.md#player-parameters) supersede section 11. The host shows the requested partial. Aperiodic pressure feeds a lip valve, reed or delayed air jet. Fingering, tubing, overblowing and feedback determine which resonance sounds. The controlled comparison uses the first ten playable keys each of Concert flute, Clarinet body and Franck tenor. Listen to the comb first, then the pressure model for each instrument. The listening excerpts use individual gain adjustment. The full recording preserves plugin levels.

### 17. Physics and automatic outlets

Physics places Specific damping next to Advanced. The existing automation ID `attenuationDb`, 0–48 dB of total one-way loss and 0 dB double-click reset remain unchanged. This display rename introduces no length normalization. Segment details now sits beside the segment count.

Pressure in measures from the left. Key mapping controls outlet behaviour independently of edited geometry and boundary type. All ten hole maps replace the blue Pressure out slider with an amber readout. Hole numbers count from the inlet. The amber dot sits directly above the first open tone hole. The chimney and fingering corrections in [ToneHoles](../Source/Audio/Bore/ToneHoles.h) affect the acoustic length while the displayed opening stays fixed. Orange disks identify fully open holes, hollow teal rings identify closed holes and an orange bar identifies a partially open hole. With all holes closed the span ends at the reference termination. The model approximates the vent network with one effective outlet. It does not compute radiation from every open hole.

Both solvers ignore manual `outputMm` for those ten maps and keep the loaded bore’s reference trim, including the clarinet’s 54.3 mm. The stored parameter remains available to legacy sessions and returns to use with Unrestricted or any of the six brass maps. Microphone mounts stay at their resting positions when the fingering changes.

In the hosted Lissieu check, dragging the hidden outlet had no effect. Pressure in moved from 17 to 58.87 mm. Specific damping moved from 0 to 3.05 dB and double-click restored 0. Switching to Unrestricted brought the right handle back and dragging it set 121.19 mm. The final check ran without JUCE assertions. Nine standalone C++20 tests passed, including the first-open-hole rule and reference offsets in HoleTest.

The final Linux Debug VST3 recording passed at 48 kHz stereo and 25 fps, 2,094 frames over 83.76 s. The host played all 465 mapped keys on 16 instruments, 200 ms each with 20 ms overlap. Sampling the readout once per note confirmed amber automatic outlets for all 303 woodwind notes and blue manual outlets for all 162 brass notes. Each preset retained one pair of microphone coordinates. Both channels had finite, nonzero RMS during 60–180 ms of every note. This legato check includes any residual energy from the preceding note. The separate isolated-note test above assesses tonal concentration.
