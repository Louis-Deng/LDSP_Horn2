# Phase 6 · three-valve brass

## Plans before reconstruction

Use the 1.0.5 Debug VST3 as the dry baseline. Keep concert MIDI and the existing three-valve ranges. Capture 31 notes per instrument at 48 kHz stereo, blocks up to 256, velocity 102, CC11 48/80/104, 640 ms held plus 160 ms release. Record the editor at 80. Expect clearer register separation and audible differences between single and combined valve paths.

1. **B♭ trumpet, 52–82.** Start with the [YTR-2330](https://usa.yamaha.com/musical-instruments/brass-woodwinds/products/trumpets/bb-trumpets/ytr-2330/specs.html), 11.65 mm bore and 123 mm bell. Model the [11B4](https://data.yamaha.com/en/download/files/2928433/#page=42) 16.46 mm rim ID and 3.65 throat, shallow bowl, backbore, leadpipe, tuning bend, three piston ports and mostly cylindrical return before the flare. Compare all combinations including 1+3 and 1+2+3 with no automatic slide correction.
2. **Horn in F, 35–65.** Follow the [YHR-314II](https://usa.yamaha.com/musical-instruments/brass-woodwinds/products/frenchhorns/yhr-314ii/specs.html) single F, 12 mm bore, three rotors, [32C4](https://tedbrownmusic.com/yamaha-standard-french-horn-mouthpiece-32c4) 17.48/3.98 mm funnel. Use [Yamaha's F path and loop lengths](https://www.yamaha.com/en/musical_instrument_guide/horn/play/) of 3700 and 450/220/740 mm. Compare open and partially obstructed bell loads and adjacent open registers.
3. **BB♭ tuba, 28–58.** Model the [YBB-201](https://usa.yamaha.com/musical-instruments/brass-woodwinds/products/tubas/ybb-201/specs.html), 18.5 mm bore, three pistons, 443 mm bell and [67C4](https://data.yamaha.com/en/download/files/2928433/#page=43) 32.06/8.10 mm mouthpiece. Include expanding bows, compare long low starts with normal gates, check the first passive mode and the longest combined path. Pedals lie outside the chart.

These are reconstructions. Estimate missing tapers, ports, insertions and tubing from the published anchors and nominal lengths. Verify stationary impedance against an independent transfer calculation, then test fixed loops at three rates. Couple pressure-driven lips with broad register settings only after those checks. Test held breath, slurs, edits, recall and label independence. Repeat the plugin sweeps and archive per-key results, onset and limitations. Equal temperament is an offline reference.

## Construction and measured anchors

The [bore table](../docs/physmod-imp/bores.csv) runs from lip plane to bell, using inside diameters in mm. Taper rows give endpoint diameters. Their tabulated impedances refer to those planes. The mouthpiece is already included in the assembled path. Leadpipe lengths start at the shank exit so there is no additional subtraction for insertion. The solver uses 347.23 m/s and 1.1769 kg/m³, approximately 25 °C. Nominal rim impedances from ρc/area are 1.920, 1.703 and 0.506 MPa·s/m³. The funnel uses cell-centre samples, so its first simulated cell is smaller than the nominal rim.

| Assembled path, mm | Trumpet | Horn | Tuba |
|---|---:|---:|---:|
| Rest length | 1400 | 3700 | 5500 |
| Cup depth + throat + backbore | 14 + 6 + 66 | 27 + 6 + 35 | 35 + 12 + 53 |
| Backbore exit ID | 8.7 | 7.3 | 13 |
| Leadpipe + tuning section | 230 + 250 | 620 + 430 | 570 + 250 |
| Each open port | 32 | 44 | 60 |
| Added loops 1 / 2 / 3 | 175 / 85 / 280 | 450 / 220 / 740 | 673 / 327 / 1065 |
| Total with 123 | 1940 | 5110 | 7565 |
| Return length → ID | 300 → 12.3 | 1120 → 21 | 2380 → 52 |
| Early flare → ID | 318 → 31 | 1070 → 45 | 1580 → 165 |
| Final flare → rim ID | 120 → 123 | 260 → 305 | 440 → 443 |

[Moore, p. 2](https://acousticstoday.org/wp-content/uploads/2018/08/The-Acoustics-of-Brass-Musical-Instruments-Thomas-R.-Moore.pdf#page=2) gives approximately 1.4 m for a modern trumpet. The prior 1480 mm model put its open second peak at 219.7 Hz with the revised flare. Shortening the estimated cylindrical return moved that peak to 234.6 Hz. The tuba retains its nominal 5.5 m. The trumpet and tuba loops approximate conventional single-valve extensions with some allowance on valve 3. Only the horn loop lengths come from a published playing guide. The guide describes the F side of a horn and does not establish the dimensions of this particular specimen. All internal breakpoints, cup depths, local tapers, port lengths and the 305 mm horn bell are estimates.

The bowls use equal thirds at 1, 0.82 and 0.54 times rim diameter. The horn uses four funnel cells instead. Backbore, leadpipe and expanding return have 5, 12 and 20 linear cells. The two flare stages use 28 and 14 cells with powers 1.65 and 2.7. The final radius sets the radiation load. A relaxed hand reduces the horn's effective outlet diameter to 244 mm. The transfer calculation put peaks 2–4 at 82.7, 133.0 and 174.8 Hz without the hand and 82.5, 132.5 and 174.2 Hz with it. A real hand produces a more complex impedance. The earlier trial with a 72 mm throat at the last 260 mm made the second peak unusually high and the third register unstable. The current 45 mm estimate needs physical verification.

## Passive response

Inject an impulse with a matched inlet, convert reflection R into normalized impedance (1 + R)/(1 − R), then locate maxima. A short window split some narrow tuba peaks at 96 kHz. The final runs use two seconds at each sample rate. For comparison, cascade frequency-domain cylinders with thermoviscous losses, finer taper sampling and a 0.61-radius radiation correction. Both methods share the same estimated geometry.

| Open valves | Guide peaks 1–8 at 48 kHz, Hz | Transfer peaks 1–4, Hz | Peak 2 heights, guide / transfer | Half-power widths, Hz |
|---|---|---|---|---|
| Trumpet | 83.2, 234.6, 355.3, 453.6, 562.6, 678.1, 787.6, 902.6 | 83.2, 234.4, 355.1, 453.4 | 52.0 / 42.7 | 6.8 / 8.3 |
| Horn | 40.4, 82.6, 132.5, 174.0, 217.3, 266.5, 312.1, 359.0 | 40.3, 82.5, 132.5, 174.2 | 35.3 / 28.7 | 2.5 / 3.7 |
| Tuba | 33.9, 60.5, 87.4, 115.5, 148.4, 176.9, 204.6, 236.1 | 33.9, 60.5, 87.4, 115.5 | 115.2 / 72.5 | 1.1 / 1.8 |

Across the seven mapped valve configurations, modes 2–8 moved by at most 8.8, 2.6 and 7.2 cents respectively when comparing 44.1 or 96 kHz to 48 kHz. Doubling both flare cell counts at 96 kHz shifted peaks by at most 1.3, 1.3 and 4.4 cents. The guide is less damped, especially on tuba. Its first peak falls from 33.9 to 20.7 Hz with all valves engaged. A playable pedal remains unverified.

## Fixed routes and lips

The [chart](../docs/physmod-imp/fingerings.csv) uses open, 2, 1, 12, 23, 13 and 123. Each depressed valve extends its own port. This preserves combination shortfalls and retains the natural seventh. All three ports have the nominal bore ID. This 1D reduction omits port misalignment, dead cavities and individual bend losses. Custom cylinders retain a lumped extension scaled to the edited path. The editor shows the three factory ports and allows diameters up to 500 mm for the large bells.

CC11 scales pressure. At the nominal setting the pressure multiplier rises from 0.88 to 1.15 across registers, with a 4 kPa base. The damped lip response uses the trombone valve's normalized 0.018 resting opening, contact at zero, maximum 0.24 and a velocity contribution in the low band. Damping is 0.375 in register 2, 0.38 in register 3 (0.21 for tuba), 0.24 in register 4 and 0.16 above. Estimated mechanical response centres in Hz for registers 2–8 are shared by every valve combination.

| Trumpet | Horn | Tuba |
|---|---|---|
| 145, 274, 390, 511, 655, 779, 918 | 54, 102, 147, 200, 249, 291, 342 | 37, 75, 100, 133, 165, 195, 238 |

A lip slur with the same valve configuration carries the travelling wave. A route change crossfades prepared paths for 5 ms. This approximates the mechanism during port travel. The lip seal relaxes for 45 ms on trumpet, 80 ms on horn lip changes, 90 ms on horn valve changes and 145 ms on tuba. Effective pressure at the valve dips by up to 60% on tuba and horn valve changes and briefly reaches zero on horn lip changes. This is an estimated articulation model. Very rapid changes can interrupt the previous transition.

## Debug VST3 results

The [per-key measurements](../docs/physmod-imp/valved-brass.csv) use the settings above, Waveguide, default stereo microphones, zero user detune and room wet at zero. Analyze the louder channel over 440–600 ms. Attack is the first 10 ms frame above 10% of sustain power. The table gives CC11 80 results from 1.0.5 → Phase 6. Medians exclude unclassified notes.

| Observation | Trumpet | Horn | Tuba |
|---|---:|---:|---:|
| Median absolute cents from A440 equal temperament | 321.0 → 46.6 | 815.3 → 32.1 | 397.9 → 39.0 |
| Median dBFS | −32.6 → −31.9 | −31.5 → −37.0 | −31.4 → −31.1 |
| Median spectral centroid, Hz | 875 → 494 | 484 → 190 | 260 → 123 |
| Longest onset, ms | 40 → 100 | 70 → 350 | 30 → 320 |
| Rebuilt median absolute cents from assigned passive peak | 22.4 | 18.2 | 19.7 |

All 279 rebuilt attacks were classified. Each of nine sweeps rose in order. Seven baseline tuba attacks were unclassified, keys 30 and 31 at CC48, 28 and 31 at CC80 and 28, 30 and 31 at CC104. Listen for fewer register jumps, the quieter horn and longer low brass starts. Centroid includes changes in sounding register. It cannot establish timbral realism by itself.

The largest unresolved discrepancy is tuba MIDI 35. With all three loops, its third passive peak is 68.6 Hz and it sounds near 70.4 Hz at medium pressure, 227 cents sharp. It sits close to the following note. The horn's open second register is roughly 130 cents flat. These errors exceed what can confidently be called natural intonation. Measure bow profiles, valve lengths, cup volume and termination impedance before revising the model. No note frequency or measured deviation feeds back into the source or pickup.

### Additional checks

- Isolated notes at 44.1, 48 and 96 kHz gave 837 classified attacks in ascending order. A separate 48 kHz run held each note for 1.5 s. All 279 late estimates stayed within 5% of the earlier window.
- At sustained breath, step through the seven open registers and back, then progressively add tubing and return to open. All 171 transitions at 700 ms per step finished within 5% of the isolated frequencies. Faster 50 ms steps were checked for finite output, continuity and release only. The recorded examples use CC80 and a short fade at the end.
- The editor recordings cover all 93 keys at 25 fps. The comparison alternates the original and rebuilt plugin at original levels. Restoring a 1.0.5 preset and recalling an edited 9 mm inlet offset passed for each instrument.
- 26 of 28 C++ tests passed, including the [valve geometry and slur regression](../tests/ValvedBrassTest.cpp), display-label independence, the previous families, the JUCE spatializer and the reference impulse at three rates using a Python translation of the MATLAB fixture. Two older failures also reproduced on 1.0.5. PitchTest requires a 25-cent window and a minimum fundamental energy fraction. TimbreTest stops at its saxophone harmonic-ratio assertion. These checks remain unchanged.
