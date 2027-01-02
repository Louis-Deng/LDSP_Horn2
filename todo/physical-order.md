# Physical validation follow-up

## Plan before DSP changes

Keep the expansion tuning sweep as the baseline. Follow the instrument and clarinet workflows and the physical-order skill. Compare matched passive responses at 44.1, 48 and 96 kHz before selecting an adjustment.

- Piccolo trumpet (32). Verify the 698 mm B-flat route, A extension and valve masks. Trace the provisional 11 mm cup, 5 mm throat, backbore and rim through the sample grid. Compare open, second-valve and extended paths against an independent transfer calculation. Test preserving the short restriction without lengthening the instrument. Check mode order, attack, upper response and lower register stability before adopting a change.
- Sopranino sax (56). Check the 535 mm reed-tip path, equivalent inlet and estimated cone, two speakers, paired stack and palm openings. Compare unvented, all closed and open cases across rates. Check pitch at zero and concert settings. Preserve axial drillings unless independent evidence isolates an error. Treat the previous bore and chart as hypotheses, with no specimen-matched palm impedance.

## What worked in Groups A and B

The strongest evidence comes from comparing the passive resonance, the played period and the documented reference separately. These are selected CC11 80 observations in Hz. Each rebuild changed several factors, so the differences describe the combined result.

| Log and configuration | Passive feature | Earlier played | Rebuilt played |
| --- | ---: | ---: | ---: |
| [A · B-flat trumpet](../docs/physmod-imp/valved-brass.csv), 52, valves 123 | 160.95 peak | 225.28 | 162.68 (1.0.6) |
| [B · Franck](../docs/physmod-imp/trombones.csv), 40, seventh position | 75.99 peak | 124.34 | 80.92 |
| [B · Lissieu](../docs/physmod-imp/historical-flutes.csv), 62 | 304.75 minimum | 334.30 | 312.38 |

The [historical flute](early-flutes.md) reference here is 308.35 Hz. Preserve it and allow for player loading. The [trombones](trombones.md) rose in order across 558 attacks at three rates even though peak heights and widths still differed between the two calculations. The [soprano](concert-tuning.md) offers a more isolated test. Changing shared octave damping from 0.9 to 1.1 with fixed vents eliminated large deviations in the 216-case check. Extra global loss destabilized low double reeds. A change that works on one family needs independent checks on others.

## Required order for future corrections

1. Identify the specimen, temperature, pitch standard, transposition and measurement planes. Label estimates. Reconcile exterior, developed and internal lengths, subtracting overlaps and counting both slide legs.
2. Account for the inlet, substitutions and insertion once. Verify volume, cross sections, impedance, local constrictions, taper, rim and end load. Reconcile uncertain straight lengths before variable branches. The [clarinet](clarinet.md) replaced 89 mm with 77 mm, shifting the coordinate origin by 12 mm once for the whole layout.
3. Disconnect the player. Check the bare column, then closed cavities, then open controls. Compare an independent cascade and the actual [solver](../docs/physmod-imp/theory.md) across rates. Inspect lost segments, shared junctions, peak order, heights and widths. Match the load and loss assumptions before assigning a discrepancy to one cause.
4. Verify loops, valve masks, pad linkages, speakers, forks, area, chimney, opening, leakage and downstream loading at fixed stations. Change one factor at a time. A relocation needs a corrected survey or a repeatable local passive discrepancy bounded by the uncertainty of an estimated drilling after the preceding checks. Record old and proposed coordinates and retest every affected fingering.
5. Check the played modes against the passive features. Stabilize the shared register response, then test one physical tuning setting across the range. Check order, weak attacks and sustained notes at both settings and all dynamics. Keep note targets out of excitation and harmonic selection out of pickups.

## Expansion findings

[Passive results](../docs/physmod-imp/physical-order.csv) use zero offset, a matched impulse, 250 ms of return and a zero-padded 0.5 Hz grid. The table lists up to eight local maxima of normalized impedance above 1.01 below 2.5 kHz. A missing or broad peak can change the indexing. The independent cylinder cascade uses the loss and radiation approximations from ConcertValvesPassive.cpp. These are numerical comparisons with different termination and loss models. They cannot establish specimen impedance or isolate discretization alone.

### Piccolo trumpet

The [chart](../docs/physmod-imp/fingerings.csv) gives 698 mm open B-flat, 740 mm on either B-flat valve 2 or open A and 1152 mm on A 234. All route totals passed at zero and +50. At 48 kHz one sample spans 7.23 mm. The 11 mm and 16 mm boundaries both round to sample 2, losing the 3.55 mm diameter restriction. At 44.1 and 96 kHz it occupies one sample. For open B-flat the seventh peak was 1563.5, 1576 and 1571 Hz respectively in ascending rate order. The cascade gave 1576 Hz, but had no qualifying peak near the waveguide’s 1842.5 Hz at 48 kHz. Matching the seventh peak alone is inconclusive.

The trials held total length and the far end of the first backbore cell fixed. Trial 1 reserved one throat sample. Trial 2 also matched cup volume and throat length divided by area, changing the equivalent inlet impedance. Neither preserves all properties of the original sections.

| 48 kHz model | Open seventh peak Hz | Concert median absolute cents at CC80 | Concert descending pairs at CC48 / 80 / 104 |
| --- | ---: | ---: | --- |
| Factory | 1576 | 47.0 | 2 / 1 / 1 |
| Trial 1 | 1565 | 51.6 | 2 / 2 / 2 |
| Trial 2 | 1569.5 | 48.8 | 2 / 2 / 2 |

Reject both reductions. The high-register reversal remains. Resolve the mouthpiece at finer internal time steps and compare peak widths and losses against a matched load before revisiting lip coupling.

### Sopranino

The [estimated profile](specialist-saxes.md) includes the 22 mm equivalent inlet in the 535 mm tip-to-rim path. The 36 mm seat steps from 8.8 to 7.6 mm. Both tuning settings passed checks on the 25 requested vent positions, radii, chimneys, openings and paired main stacks. This verifies the inputs to the solver. It does not verify the realized junctions or the inferred chart against a specimen.

At 48 kHz the bare first two peaks were 293 and 537 Hz against 297 and 541.5 in the cascade. Closed pads gave 288 and 536 Hz. Removing the vent network also changes delay processing. The difference includes both effects. The second peaks for pairs 65/77 and 72/84 moved from 655 to 662.5 Hz and 1031.5 to 1035.5 Hz. On 93 the second peak was 2011.5, 2064 and 2018 Hz across the three rates. The [played period](../docs/physmod-imp/intonation.csv) at CC80 gave 1999.5 Hz at zero and 2074.03 Hz at +17. The upper discrepancy is present in the passive response, but these data cannot locate it at a specific drilling. Keep the holes fixed. Check junction convergence and measure the chamber and palm impedances before altering the layout.

## Reproduction

Run from the repository root with NumPy and assertions enabled. The script writes passive peaks to stdout. Each stderr row gives ID, trial (0 for factory), cents setting, CC11, median and maximum absolute cents and the upper keys of non-ascending pairs. The dry screen uses fresh starts at 48 kHz, velocity 102, 36/64 pickups and the 440–600 ms window. It stops at 600 ms and does not test release, slurs or hosted playback. Trial models exist only in the offline probe.

```sh
c++ -std=c++20 -O3 -I. tests/PhysicalOrder.cpp -o /tmp/horn-physical-order
python3 scripts/physical_order.py /tmp/horn-physical-order > /tmp/horn-physical-order.csv
```

## Group C follow-up plan before player changes

Audit the full 43-preset chart against the paired sweep. For the C2 F basset horn and B-flat contrabass clarinet, check the [assembled lengths, speaker and pad layout](extended-clarinets.md) and compare throat and low clarion periods with the passive peaks. Sweep the shared throat response at fixed geometry to check weak starts at the register break. Repeat both tunings, all dynamics and adjacent registers before retention. For C1 piccolo trumpet compare high-band lip response with the existing passive results, including sustained starts. Retain the C3 sopranino geometry pending junction and physical evidence. Preserve Group A and B as controls.

## Register break results

The [extended clarinet](extended-clarinets.md) test verified the assembled 1045 and 3110 mm paths, drilled positions, apertures, chimneys and speaker pairings. The [passive log](../docs/physmod-imp/phase2-passive.csv) shows a change of regime. F basset horn 63 has a 354 Hz peak, followed by a strong 334 Hz peak on 64 with the speaker and main stack changed. Contrabass 44 and 45 give 122 and 113.5 Hz. These overlapping modes make the throat response important. The last soft throat notes were weak and settled above the next clarion note at zero tuning.

Keep the documented player centres and damping. Increase the dimensionless reed aperture motion coefficient from 2 to 3 across written F4 through B-flat4 on both low-C bodies. The same returning wave now moves the aperture farther. The estimate is shared by all six throat fingerings, at every dynamic and tuning. The reed resonance, closing pressure, speaker, bore, pickups and tuning defaults are unchanged. Trials at 2.5 and 2.75 also restored order at 48 kHz. The 3.0 trial gave more separation across the soft break.

| Zero offset at CC11 48 | Earlier Hz | Revised Hz | Revised two-second spacing |
| --- | --- | --- | --- |
| F basset horn 63–64 | 335.50 → 334.42 | 329.63 → 334.42 | +24.9 cents |
| B-flat contrabass clarinet 44–45 | 120.46 → 113.00 | 111.47 → 113.00 | +23.8 cents |

Two-second holds on the last two throat notes and first clarion note gave ascending periods in all 12 combinations of instrument, expression and tuning. These intervals remain narrow. Whole-instrument signed medians at CC80 were +1.8 and +1.2 cents at −21 and −31 respectively. Moving each knob three cents either way increased absolute bias. The −28 contrabass trial reduced median absolute error to 17.2 cents but raised signed bias to +6.5 and the worst deviation to 61.7 cents. Keep −31.

The previous paired sweep and Debug VST3 were saved before this pass on the working tree based on ca7a7d8. Rerendered both 37-key ranges at 48 kHz, velocity 102, CC11 48/80/104, 640 ms on, 160 ms off, 36/64 pickups, centered bend and no vibrato. Reused the unchanged dry captures for other presets. Compared low, example and high notes for all 58 presets in both positions at CC80 against the assembled sweep. All 348 stereo clips matched sample for sample. The [paired table](../docs/physmod-imp/intonation.csv) changed only at the 12 throat keys. Run `python3 tests/test_group_c_pitch.py` to check chart coverage, classified periods and new reversals. Set `HORN_INTONATION_CSV` to check a separate sweep.

The higher-rate screen used fresh voices, the same settings and a 440–600 ms window, averaging adjacent 96 kHz samples for the 48 kHz period estimator. On piccolo trumpet at concert CC80, 92–93 still descended from 1643.5 to 1567.7 Hz at 96 kHz. Sopranino 93 remained +244.1 cents at 96 kHz against +284.2 at 48 kHz. Increasing the entire simulation rate also changes the player and loss filters. This test does not isolate the throat or a palm hole.

The [hosted check](../docs/physmod-imp/extended-clarinet-hosted.csv) used the signed Debug VST3 in JUCE 8.0.13, 48 kHz stereo, blocks up to 256 samples, factory concert tuning, preset recall and unchanged factory output level. All 222 attacks yielded periods, with no reversals. Hosted and dry estimates differed by at most 0.21 Hz. Attack is the first 10 ms frame reaching a tenth of steady power. The slowest took 230 ms. Final 10 ms release levels were at or below −109.7 dBFS. The [local concert sweep video](../Output/Group%20C%20register%20check.mp4) pairs CC80 audio with editor snapshots for each gate and release. Zero tuning was checked in the dry renderer. The editor suite passed, as did PressureDrive, Voice, Technique, ClarinetFamily, ConcertValves, Factory and ConcertBank.
