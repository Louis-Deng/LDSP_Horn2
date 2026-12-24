# Horn2 physical modeling plan

[0.4.2 selective randomization](randomize.md).

Horn2 is a monophonic MIDI instrument. It starts with Lip, Waveguide and 64 seeded segments. Both bore methods share geometry, air properties and radiation. Switch methods on a held note to compare them with the same excitation. The [theory](../docs/physmod-imp/theory.md) separates the three-cylinder MATLAB fixture from the playable geometry.

## Hosted capture

Record one continuous 17.1-second stereo video. Start with the four Custom configurations at 64 segments, 180 mm total length, zero seeds and 0.00 dB added attenuation. Keep the editor and meters visible. Verify the selected parameters, silent lead-in and finite, audible output on both channels for each configuration.

| Seconds | Excitation | Bore | MIDI note on / off in seconds |
| --- | --- | --- | --- |
| 0.0–0.1 | Silence | — | None |
| 0.1–2.1 | Lip | Matrix | 0.10 / 2.05 |
| 2.1–4.1 | Reed | Matrix | 2.10 / 4.05 |
| 4.1–6.1 | Lip | Waveguide | 4.10 / 6.05 |
| 6.1–8.1 | Reed | Waveguide | 6.10 / 8.05 |

Select each pair before triggering a fresh MIDI note 60 at velocity 0.8. Hold for 1.95 seconds and allow 50 ms release in every slot.

From 8.1 to 17.1 seconds, play each [instrument](#instrument-bore-research-log) in ID order, 1 through 9. Use Lip and Waveguide with zero added loss throughout this sweep. Each one-second slot starts with a fresh MIDI note 60 at velocity 0.8 and ends with 50 ms of release. Check finite output throughout, audible stereo after the initial 150 ms of each slot, and matching preset names and diagrams.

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

Working branch `research/bore-presets`, based on 0.4.2. The three literature searches below cover nine individual instruments or published models. Two are trombones and three are historical flutes. Use these to compare bore geometry under the same drive. A flute normally needs a jet, and the plugin only offers Lip and Reed. Fingerings, side branches, bends, reed mechanics and measured radiation loads are outside this bank.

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

The [bank](../source/audio-components/InstrumentPresets.h) stores mm pairs and converts to metres and radii for both solvers. Presets bypass the 30–540 mm custom length range. The diagram shows requested geometry, with decimals rounded for display. Cumulative delay rounding can collapse short sections. In particular the 3 mm trumpet cup receives a minimum one-sample inlet delay at 44.1 kHz.

The host parameter `instrument` uses 0 for Custom and the IDs above. Old sessions default to Custom. Selecting a bore leaves excitation, solver, attenuation and the stored custom controls intact. Return to Custom to resume editing. Reset creates a seed-zero custom bore with the selected count. A successful roll also switches to Custom. Clear length, total length and diameter locks before rolling a preset because seeds cannot preserve those measurements. Count alone can stay locked.

### 4. Verification

- The Instrument, Bore, Profile and Voice tests passed with g++ in C++20 mode at -O2. [InstrumentTest](../tests/InstrumentTest.cpp) checks all nine length sums, lock behavior, finite nonzero returns and healthy impulse responses. Matrix and Waveguide agreed within 0.0001 over 12,000 samples per geometry at 44.1, 48 and 96 kHz. This tests the implementations against each other. Acoustic validation against measured spectra remains open.
- Linux x86-64 Debug VST3 passed the five-second JUCE capture. The ignored cloud build helper needed an update for the current portable CMake file. Xvfb needed local socket access outside the sandbox. The first interactive capture showed the diagram one selection behind. The editor now defers the refresh until raw parameter values update. On repeat, the menu showed all nine entries, Soprano sax F4 drew four 99 mm sections at 396 mm total and disabled count editing, and Reset drew four custom sections totaling 180 mm. Reviewed the default capture against the SVG. Release builds and DAW session round trips remain unverified.
- 0.4.3 passed the extended [hosted capture](#hosted-capture). Both streams lasted 17.100 s, with 342 video frames at 20 fps. Reviewed the four Custom configurations and all nine preset diagrams in order. The host confirmed a silent lead, finite samples and audible output on both channels in each slot. The cloud host and recording stay outside Git in `/workspace/horn2-environment/ui-test`.
