# Phase 3 · transverse jets

Baseline 1.0.2, dry Debug VST3, 48 kHz, velocity 102, expression 48/80/104, 640 ms held and 160 ms gap. Compare every concert MIDI note, A440 reference only. Expect clearer attacks and register separation when cross fingerings and the head cavity replace nominal semitone vents.

## Concert flute plan

Use the B-foot Jupiter SFL-711 RB in [Rindel, Table 1](https://vmcollectables.com/wp-content/uploads/2022/10/Acoustical-aspects-of-the-transverse-flute-from-1700-to-present.pdf). Retain the existing C4–C7 range. Set zero at the aperture centre, cork at −17 mm, head ID 16.65 expanding to 18.85 by 202, open end 638. Model the 11.6 × 10.3 ellipse by equal area, estimate riser and radiation from [UNSW measurement conditions](https://phys.unsw.edu.au/music/flute/methods.html). Probe the open tube, then install all 16 measured holes. Compare open-end minima and cross fingerings with the [UNSW B-foot series](https://www.phys.unsw.edu.au/music/flute/modernB/D6.html), a different specimen.

## Piccolo plan

Use a cylindrical piccolo sounding D5–G7, written D4–G6. Model the 11.5 mm body, tapered head and larger relative holes described in [US6259010B1](https://patents.google.com/patent/US6259010B1/en). Estimate head ID 10, aperture 7.6 × 6.5 and end at 262 mm, with [8 mm stopper spacing](https://www.fergusdavidson.com/welcome). Estimate 13 positions from the flute scale without the low foot extension. Check the closed-pad D and upper vent effectiveness separately. This is a composite, with no complete measured piccolo chart.

For each, check independent open-tube estimates and waveguide minima at 44.1/48/96 kHz before coupling a convected jet. Use shared register controls. Check sustained modes, expression, starts and releases before moving pads, slurs, edited bodies and recall. Repeat baseline recordings and publish comparisons. Keep deviations visible.

## Construction and controls

See [the drillings and pad patterns](../Source/Audio/Instruments/Flute.h), [editor cylinders](../docs/physmod-imp/bores.csv) and [sounding chart](../docs/physmod-imp/fingerings.csv). Editor lengths include the cork. The solver removes that upstream length and attaches its volume as a sealed side branch at the bottom of the inlet. The chart's active distance includes the equivalent inlet, so subtract 15 mm or 7.8 mm to recover the station from the aperture centre. The first open pad can be a register vent. It does not terminate the column. The chart's partial column denotes the broad register setting, not the measured mode number.

| Parameter | Concert flute | Piccolo |
| --- | ---: | ---: |
| Editor length including cork, mm | 655 | 270 |
| Taper endpoint from aperture, mm | 202 | 90 |
| Effective inlet length including radiation, mm | 15 | 7.8 |
| Inlet area, mm² | 93.84 | 38.80 |
| Inlet ρc/S, MPa s/m³ | 4.35 | 10.53 |
| Sealed cavity, cm³ | 3.70 | 0.63 |
| Pad heights used for chimney and closed cavity, mm | 3–3.5 | 2 |
| Nominal jet pressure, kPa | 0.32–1.25 | 0.62–1.50 |
| Lip-to-edge path, mm | 1.55–4.5 | 1.6–3 |
| Nominal transit at half jet speed, ms | 0.068–0.390 | 0.064–0.187 |

Use 347.23 m/s and 1.1769 kg/m³ (about 25 °C). Six taper intervals join the end diameters. Each junction uses the actual area ratio and the shunt network uses the inlet impedance reference. The mouthpiece control moves the body after the riser. The sealed stub is a lumped compliance. Chimneys use the existing opening inertance and a 1.4-radius correction. Pad motion takes 6 ms. Exact head contour, pad clearance, lip coverage, edge geometry and chimney heights remain estimates. There is no separate pad leakage model.

The [UNSW B-foot diagrams](https://www.phys.unsw.edu.au/music/flute/modernB/C7.html) inform the pad states, including the C7 gizmo. The mapping reduces linked pads to the available stations. The piccolo inherits written cross-fingerings with the three missing low foot holes removed. D and E flat in the second register vent through C sharp. E4 and E5 reuse the same pads. Upper cross-fingerings can support more than one strong mode.

The passive player responds to incoming waves. Six shared playing groups set lip span, pressure and motion response. The jet convects that displacement, splits at the edge and drives a smoothed flow difference. The pressure controller can shorten the path, with no forced octave switch. Neither excitation nor microphone reads the sounding frequency. The same two dry microphones collect broadband radiation for every key. No individual note level trim was applied.

## Passive verification

A matched-source impulse at the inlet gives reflection R. Locate maxima of |(1−R)/(1+R)|. With the cork attached and no tone-hole branches, compare the waveguide at 48 kHz to a separate frequency-domain calculation using a 101-step taper, viscothermal loss, a distributed closed stub and a 0.61-radius outlet correction. Both use the estimated geometry, so agreement checks the solver and cannot validate a specimen.

| Tube | Waveguide first three minima, Hz | Independent, Hz | First normalized admittance peak and −3 dB width, waveguide / independent |
| --- | --- | --- | --- |
| Concert | 245.0, 504.7, 762.1 | 244.8, 504.4, 761.6 | 63.4 at 6.4 Hz / 70.3 at 5.7 Hz |
| Piccolo | 588.3, 1218.6, 1834.8 | 587.8, 1217.6, 1833.6 | 50.0 at 16.8 Hz / 57.2 at 14.6 Hz |

The modeled first peaks are broader. Adding the keywork gives 285 and 590 Hz for the first two D4 minima. Opening the C sharp vent moves them to 428 and 596 Hz and weakens the lower response. Unchanged E pads give 322 and 664 Hz in either register. G4's 388, 792 and 1182 Hz become 520, 857 and 1193 Hz with D6 cross-fingering. Across the played modes the largest shifts from 44.1 to 96 kHz were 2.1 cents for flute and 4.9 for piccolo. Doubling taper resolution at 96 kHz changed them by less than 0.5 cent. Median absolute separation between the medium active tone and its nearest passive minimum was 14 and 15 cents respectively. None of these measurements feed the player.

## Final Debug VST3 comparison

Open the local [listening page](../Output/Flutes.html) or play [concert flute](../Output/Flute/Flute-AB.mp4) and [piccolo](../Output/Piccolo/Piccolo-AB.mp4). Generated media and measurement CSVs live in ignored Output folders. The editor captures are 720 × 822 at 25 fps with original-level stereo audio. The page alternates baseline then rebuild for each key at CC11 80. The other two breath levels are audio sweeps. Blocks were at most 256 samples. Measurements use 440–600 ms, with autocorrelation extended above 3 kHz for G7.

| Instrument and CC11 | Median absolute cents before → after | Largest absolute cents after | Median dBFS before → after | Longest rebuilt onset |
| --- | ---: | ---: | ---: | ---: |
| Flute 48 | 34.6 → 24.4 | 69.8 | −32.1 → −36.2 | 270 ms |
| Flute 80 | 23.7 → 24.0 | 68.7 | −29.4 → −33.8 | 190 ms |
| Flute 104 | 17.9 → 28.6 | 72.0 | −27.2 → −32.0 | 150 ms |
| Piccolo 48 | 117.1 → 26.9 | 58.9 | −28.6 → −33.3 | 90 ms |
| Piccolo 80 | 73.0 → 22.2 | 54.6 | −25.9 → −31.1 | 50 ms |
| Piccolo 104 | 40.0 → 20.8 | 55.1 | −24.4 → −29.4 | 50 ms |

One baseline flute B4 at CC11 48 was unclassified. All 201 rebuilt sustains were classified and rose in order within each sweep. At medium pressure, seven baseline flute and six baseline piccolo estimates were over 600 cents away. None remained that far away. The flute's median deviation increased at loud pressure. No correction was applied. The estimates alone cannot identify natural specimen intonation.

Listen particularly to the softer C4 onset and the upper-register crossings. Both instruments lost level. The medium flute median spectral centroid fell from 1123 to 926 Hz, while piccolo changed from 1699 to 1681 Hz. Onset is the first 10 ms frame reaching one tenth of steady power. Even the slowest soft C4 settled before the analysis window. Next compare the aperture losses and attack with measured playing data before deciding on any gain change.

Separate offline sweeps covered 67 keys × three pressures × three rates. [FluteTest](../tests/FluteTest.cpp) covers the inlet, all pad stations, repeated keys, fast and slow slurs, register crossings, release and identical samples under relabelling. [PiccoloTest](../tests/PiccoloTest.cpp) checks the actual pressure response, bend and vibrato on both solvers. A5 bends and vibrato are smaller than in the old target-driven test. Factory recall from 1.0.2 restored 17 and 8 mm respectively. New sessions retained an edited 9 mm offset. An older manually chosen 9 mm offset on otherwise factory piccolo geometry is indistinguishable from its old default and will migrate too.

See the [factory audit](concert-tuning.md) for mounted vent checks and the concert flute and piccolo preset measurements.
