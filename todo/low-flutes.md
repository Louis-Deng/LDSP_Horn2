# Group C2 low flutes

## 2.06 · G alto flute plan before DSP

Follow the [instrument workflow](instruments.md) and [clarinet comparison](clarinet.md). Use the Group A concert flute as a regression control. Use [Iowa alto notes](https://theremin.music.uiowa.edu/mis.html) for a separate listening reference. No matched impedance trace, bore survey or recording of the proposed specimen is available. Model a straight-head C-foot alto with a nominal 26 mm bore. [Redcay p. 71](https://digital.library.unt.edu/ark%3A/67531/metadc935677/m2/1/high_res_d/1002743190-Redcay.pdf#page=71) gives Boehm's 26 mm bore, 19.3 mm holes and approximately 6 mm key lift. Treat these as historical anchors. [Thalheimer](https://www.moeck.com/fileadmin/Assets/Tibia/2018-4.pdf#page=40) also reports 26 mm as common. The approximate 34 inch overall length from [Louke](https://www.phyllislouke.com/resources/articles/getting-started-playing-alto-bass-and-contrabass-flutes/) is 863.6 mm. Subtract an estimated 62 mm from the crown to aperture centre and round to 802 mm of playing path. Set cork position to minus 23 mm with the [headjoint bore rule](https://orchestralwinds.com/headjoint-cork-position/). Compare low notes, octave changes under unchanged pads, and high forked states. Expect more volume flow and slower attack than the C flute. Written C4–C7 sounds G3–G6, concert MIDI 55–91.

## 2.07 · C bass flute plan before DSP

Model a curved-head C-foot instrument using the [Kotato & Fukushima Type II](https://www.kotatoandfukushima.com/bass-flute) 32 mm bore. Louke reports approximately 52 inches for a generic bass flute, 1320.8 mm. Use this as a centreline reference, not a length across the curve. Subtract an estimated 95 mm cap and crown allowance to the centre of the aperture, giving 1226 mm. Unfold the U-bend along its axis. The upstream sealed cavity is 29 mm long. Use [Iowa bass notes](https://theremin.music.uiowa.edu/mis.html) as a listening lead. No measured impedance, exact bend or pad layout has been found for the Type II. Compare low starts and jet-driven octaves at unchanged fingerings, allowing additional time for the longer bore. Expect longer pressure build-up and reduced upper radiation. Written C4–C7 sounds C3–C6, concert MIDI 48–84.

## Common procedure

Use [Yamaha finger diagrams](https://www.yamaha.com/en/musical_instrument_guide/feature/fingering/) and the [concert flute study](flutes.md) for the Boehm pad linkage. Remove the B foot extension. Estimate hole stations, pad cavities and inlet dimensions separately. Probe passive minima at 44.1, 48 and 96 kHz and compare independent open-pipe estimates. Use air at 25 °C, 347.23 m/s, 1.1769 kg/m³. Keep A440 comparison offline. Couple the transverse jet with constant controls per broad register. Check repeated starts, slurs, label independence and release. Capture the Debug VST3 dry at 48 kHz stereo, velocity 102, CC11 48/80/104, blocks up to 256, 640 ms gate, 160 ms release, zero tuning and fixed pickups.

## Implemented geometry and playing states

The [fixed stations and jet settings](../Source/Audio/Instruments/Flute.h) are estimates. The [editor cylinders](../docs/physmod-imp/bores.csv) include the cork, which the solver removes from the main path and restores as a sealed side cavity. Opening depths include effective radiation once. Aperture areas are equal-area reductions of ellipses. Hole locations are inferred from the distribution of the existing Boehm keywork with separate offsets for the head, stack and foot. Neither instrument claims a specimen-matched drilling survey. Key lift is reduced to a fully open or closed branch. The curved bass head omits additional bend losses.

| Quantity | G alto | C bass |
|---|---:|---:|
| Sealed stub length × ID (mm) | 23 × 23 | 29 × 29 |
| Stub volume (cm³) | 9.56 | 19.16 |
| Aperture axes and effective length (mm) | 14.6 × 12.2, 18.2 | 16 × 13, 21 |
| Aperture area (mm²) | 139.90 | 163.36 |
| Aperture characteristic impedance (MPa s/m³) | 2.92 | 2.50 |
| Taper length and end ID (mm) | 262 to 26 | 377 to 32 |
| Cylinder to open foot (mm) | 540 | 849 |
| Lip-to-edge span, low to high (mm) | 5.8 to 2.0 | 8.1 to 2.8 |
| Nominal pressure, low to high (kPa) | 0.29 to 1.08 | 0.27 to 0.96 |

Fifteen vent masks retain the downstream foot. Written C4 closes all holes, C♯4 opens the last, D5 adds a vent relative to D4 and E4/E5 use the same pad state. Six broad embouchures vary transit and jet response, without a MIDI-frequency input. At nominal pressure the estimated low-register jet takes 0.53 ms on alto and 0.76 ms on bass to reach the edge, assuming convection at half Bernoulli velocity.

## Independent checks

Build and run [LowFluteTest.cpp](../tests/LowFluteTest.cpp) with C++20 and optimization. All 74 fingerings passed geometry and impulse energy checks at 44.1, 48 and 96 kHz. The first two impedance minima at written C4 were invariant across rates on the 1 Hz grid. At 48 kHz:

| Body | First two minima (Hz) | Normalized magnitudes | Admittance half-power widths (Hz) | C♯4 minima (Hz) | E4 and E5 minima (Hz) |
|---|---|---|---|---|---|
| Alto | 189, 392 | .0112, .0175 | 5, 7 | 202, 418 | 242, 499 |
| Bass | 125, 258 | .0079, .0130 | 4, 5 | 134, 276 | 161, 331 |

An open cylinder with the inlet inertance expressed as equivalent body length and 0.61-radius foot correction gives first estimates of 197.5 and 129.6 Hz. This simple check excludes head taper, upstream and pad cavities and acoustic losses. It cannot validate the constructed impedances. A 48 kHz slow/fast sequence at 500/50 ms per event passed finite-output, sample-step and release checks. Relabeling the same physical fingering from MIDI 52 to 76 gave identical sample vectors for both models.

## Standalone dry baseline

A filtered [TimbreRender](../tests/TimbreRender.cpp) recorded 37 Group A concert flute notes before the low flute edits. They reproduced byte-for-byte in the integrated test at CC11 80. Staged low flute sweeps at CC11 48, 80 and 104 each rose across all 37 keys, using 48 kHz stereo, pickups at 36/64%, zero tuning, velocity 0.8 and 640/160 ms gates and gaps. In the integrated CC11 80 check, stereo median sustain levels were −35.5 and −35.6 dBFS. Median onsets were 40 and 50 ms and longest onsets were 110 and 100 ms. Onset uses the first 10 ms frame above 10% of mean power at 440–600 ms. Integer-lag normalized autocorrelation on the right channel gave approximate E4/E5 pairs of 242/500 Hz and 162/331 Hz, consistent with the same-bore octave transition. The lowest active modes were about 198 and 133 Hz, above the passive minima. The transition between the two lower jet settings produces a wider step than adjacent notes and needs comparison with a player. These figures describe offline renders only. The Iowa recordings have not been auditioned and the uncertainty in aperture dimensions and jet delay remains material.

See the [hosted sweep and remaining uncertainties](phase2-results.md) for per-key results at all three expression levels.
