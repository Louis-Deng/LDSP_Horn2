# Phase 5 · Franck tenor and Fiebig alto

## Plan before reconstruction

Use the 1.0.4 Debug VST3 as baseline. Record each instrument separately at 48 kHz, velocity 102, CC11 48, 80 and 104, 640 ms gate and 160 ms release, fixed microphones and dry Waveguide. Retain all 31 keys per instrument. Expect more distinct lip attacks and clearer register changes with two sliding legs and the correct inlet and bell loads.

1. **Franck tenor, 1744, MIDI 40–70.** Use [Carter, 4896, pp. 96–97](https://www.historicbrass.org/images/hbj/hbj-1998/HBSJ_1998_JL01_005_Carter.pdf#page=6). Reconstruct the associated replacement mouthpiece with 22.8 mm rim ID, 26.5 bowl depth, 5.2 throat, 8.4 exit and 82 overall length. Subtract insertion once. The slide is 1659.5 mm including its return, with 10.2 mm mouthpipe, 9.4 slide ID and 10.4 receiver. The 1046.5 mm bell section overlaps 28.5. Preserve 2677.5 mm before the mouthpiece, 12.3 receiver, 653 flaring length, 34.5 ID at 140 before the 120 outlet. Compare closed B flat and slide extension with the reported +30 cents and +10 at approximately 44 mm.
2. **Fiebig alto, 1771, MIDI 45–75.** Use [Carter, 5946, pp. 98–99](https://www.historicbrass.org/images/hbj/hbj-1998/HBSJ_1998_JL01_005_Carter.pdf#page=8). Estimate a smaller period-style cup separately. Preserve the 11.3 mouthpipe, 9.6 slide ID, 10.4 receiver, 1229 slide and 11.9 bell receiver. Compare the printed 2001.5 mm with 1960 mm after subtracting the listed 41.5 overlap from slide plus 772.5 bell. Use 587 flaring length and 20.5 at 140 before the 102 outlet. Compare E flat +30 and −20 at approximately 33 mm. The reported possible leak has no measured dimensions. Leave it out initially.

For both, establish fixed geometry first. Probe impedance peaks at seven slide positions and three rates, compare an independent transfer calculation and refine the flare. Treat the slide as two equal increments in series. Test [pressure-driven lip and flow interaction](https://www.sciencedirect.com/science/article/pii/S0892199724000274) with register-wide parameters and no note targets. Check static starts and sustained modes before moving the slide. Verify slurs, release, edits, state recall and label independence, then repeat the plugin captures. Keep discrepancy and tuning observations offline.

## Assembled air columns

All dimensions below are millimetres. Start at the lip plane and follow the centreline to the bell. The [section table](../docs/physmod-imp/bores.csv) lists representative IDs, including the downstream diameters of expanding sections. The waveguide subdivides those sections. Air at approximately 25 °C uses 347.23 m/s and 1.1769 kg/m³. The cup entrance impedances are 1.001 and 1.301 MPa·s/m³ respectively.

| Section | Franck | Fiebig |
|---|---:|---:|
| Cup depth × rim ID | 26.5 × 22.8 | 23 × 20 |
| Throat length × ID | 9.5 × 5.2 | 9 × 5 |
| Backbore length × exit ID | 46 × 8.4 | 42 × 8 |
| Mouthpipe after insertion | 20 × 10.2 | 20 × 11.3 |
| Each of two resting legs | 741 × 9.4 | 525.5 × 9.6 |
| Return bow | 105 × 10.4 | 94 × 10.4 |
| Receiver | 28.5 × 10.4 | 41.5 × 10.4 |
| Neck | 365 × 12.3 | 144 × 11.9 |
| Early flare to last 140 | 513 to 34.5 | 447 to 20.5 |
| Bell end | 140 to 120 | 140 to 102 |
| Total at first position | 2735.5 | 2011.5 |

The Franck mouthpiece is a replacement. Its throat length and 24 insertion are estimates. The entire Fiebig mouthpiece and 22.5 insertion are estimates. Cup thirds use 1, 0.78 and 0.48 times rim ID, followed by a cylindrical throat and four backbore steps. Bow size, straight section boundaries and the two flare curves (powers 1.5 and 2.5 over 24 and 11 cells) are reductions. No extra mouthpiece offset is applied. The Fiebig assembly uses 1229 + 772.5 − 41.5 = 1960 before the mouthpiece. Using the printed 2001.5 instead lowered the third and fourth passive peaks to 218.1 and 308.0 Hz. The overlap interpretation follows the assembly and puts the fourth closer to Carter's reported high tuning. The original geometry remains uncertain.

## Passive checks

Drive the inlet with an impulse and convert the reflection spectrum R to normalized impedance (1 + R)/(1 − R). First-position maxima at 48 kHz, in Hz, appear below. The independent transfer calculation used 80 + 36 flare cells, thermoviscous losses and a 0.61-radius end correction.

| Instrument | Waveguide peaks 1–8 | Transfer calculation 1–4 |
|---|---|---|
| Franck | 38.8, 110.6, 167.7, 236.9, 287.3, 339.8, 414.9, 468.9 | 38.6, 110.3, 167.5, 236.5 |
| Fiebig | 51.8, 145.8, 222.1, 313.7, 393.1, 469.1, 566.3, 639.0 | 51.6, 145.7, 221.8, 313.1 |

The waveguide has less damping. Second-peak heights were 59.0 versus 41.5 for Franck and 47.4 versus 35.7 for Fiebig. Half-power widths were 4.4 versus 6.1 Hz and 5.3 versus 7.0 Hz. Across seven positions, mapped peaks shifted at most 5.3 and 3.4 cents between 44.1 and 96 kHz. Doubling flare resolution at 96 kHz moved them by at most 3.4 cents and zero detectable bins respectively. Both solvers share the bore assumptions. Neither provides measured impedance for these specimens.

## Player and movement

The [concert-key chart](../docs/physmod-imp/fingerings.csv) selects position and lip register. Seven conventional positions use hand travel L × (2^((position − 1)/12) − 1)/2 for resting path L. Each leg adds that distance. Both directions carry wave history through independent interpolated delays, with estimated hand speed limited to 4 m/s. The 1D model omits curvature effects and interpolating the delay introduces some high-frequency loss.

The pressure-driven lip valve uses damped motion, contact and nonlinear flow. Estimated response centres for registers 2–8 are 81, 139, 205, 268, 325, 395, 462 Hz for tenor and 108, 184, 270, 361, 444, 539, 630 Hz for alto. They stay fixed across positions. Damping parameters are 0.50, 0.38, 0.24 and 0.16 from the fifth register up. The lowest band adds a leaky velocity estimate. The normalized resting gap is 0.018, capped at 0.24 during motion. The two microphones sample the same bore. Neither selects a harmonic.

Initially a sustained second-to-third slur could stay on the lower mode. Changing register now relaxes the lip seal for 45 ms, increasing inlet admittance by up to 0.65 and reducing drive by up to 90%. Slide travel alone preserves coupling. A 48 kHz first-position test stepped from register 2 through 8 and back at 600 ms per step. All 72 transitions across both instruments and three pressures ended within 10 Hz of their isolated attacks. A separate full slide excursion and return gave 108.7 → 80.9 → 108.7 Hz and 143.8 → 107.5 → 143.8 Hz.

## Debug VST3 comparison with 1.0.4

Both instruments use concert MIDI numbers. The dry stereo Waveguide runs followed the baseline settings above with blocks up to 256 samples, default microphone positions and zero user offset. Editor video at 25 fps covers CC11 80. Additional audio covers 48 and 104. For each key, measure the stronger channel at 440–600 ms. Onset is the first 10 ms frame above 10% of sustain power. The [per-key measurements](../docs/physmod-imp/trombones.csv) include passive modes and played frequencies. Cents against A440 equal temperament are offline diagnostics only.

| CC11 80, baseline → rebuilt | Franck | Fiebig |
|---|---:|---:|
| Nonascending steps | 7 → 0 | 8 → 0 |
| Median absolute deviation, cents | 286.4 → 39.3 | 353.2 → 39.5 |
| Median level, dBFS | −32.0 → −35.7 | −32.1 → −34.8 |
| Median spectral centroid, Hz | 543 → 289 | 693 → 312 |
| Longest onset, ms | 40 → 170 | 40 → 160 |

All 186 rebuilt attacks were classified and every sweep rose in order. Baseline Franck key 50 at CC11 104 was unclassified. The rebuilt softest attacks took up to 190 ms. In the comparison, listen for the slower starts, darker sustained sound and lower output level, especially where the previous model jumped to another mode. The shift in centroid partly reflects those register changes. The videos preserve output levels. A separate 558-attack check at 44.1, 48 and 96 kHz found no reversals. Fifteen standalone tests covered geometry, state and playback, including previous families. The hosted checks also restored old preset state and a custom 9 mm input offset.

### Remaining uncertainties

At medium pressure, median absolute offsets from the assigned passive modes were 27.7 and 25.1 cents. The closed second modes sound around 108.7 and 143.8 Hz, roughly 120 and 136 cents flat against B♭2 and E♭3. Carter reports slightly sharp tuning overall. Extending the tenor by 44 mm lowers the second and fourth registers by 48 and 49 cents, more than the reported 20-cent change. The alto at 33 mm drops 47 and 50 cents, close to the reported 50-cent change. The absolute low-register discrepancy remains unexplained. Measure input impedance, cup volumes, bell contours and slide leakage before attributing that discrepancy to historical intonation or changing the model.
