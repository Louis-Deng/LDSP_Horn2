# Phase 1 concert valves

## Plan before DSP

Follow the [instrument workflow](instruments.md) and [clarinet comparison](clarinet.md). Each numbered entry below uses the corresponding maker dimensions, playing charts and recording references in the [source register](concert-sources.md#phase-1). The published [trumpet, horn and tuba study](valved-brass.md) supplies the family baseline, including lip response, bore impulse peaks and the limits of cross-model comparisons. Use dry, unmapped-change-free 48 kHz comparison renders with CC11 48/80/104, velocity 102, blocks ≤256, gate/release 640/160 ms. Check low attacks with longer gates. Reference A440 is for offline reporting.

| Study | Specimen and expected change | Static comparison and unresolved measurement |
| --- | --- | --- |
| 1.05 | Yamaha YHR-567, 12 mm, shorter upper-side response | Compare B♭ and F paths with separate rotor banks, measure thumb return and relaxed hand. |
| 1.06 | Yamaha YTR-9445CHS, 11.73/123 mm, shorter than B♭ | Check open and 13 with fixed slide, recover pipe taper. |
| 1.07 | Besson BE967, 14.98/304 mm, rounded attack | Check fourth alone and combined, measure rear compensation loops. |
| 1.08 | Yamaha YCR-8335II, 11.9/125.5 mm, broader cup | Compare open trumpet and cornet, measure shank exit. |
| 1.09 | Yamaha YFH-631G, 11/151.8 mm, earlier flare | Compare with cornet at fixed pressure, measure tapered valve returns. |
| 1.10 | SML BA16, 12 mm, narrower than euphonium | Compare three-valve 13 with compensating fourth and measure branch diameters. |
| 1.11 | Hirsbrunner HBS 510, graduated valve bore, slow low attacks | Check fifth-rotor alternatives and verify fifth tuning. |
| 1.12 | Melton 2250, 19 mm main bore, brighter upper attacks | Compare low routes with fourth and fifth, measure bow flare. |
| 1.13 | Besson BE983, 17.30 mm front-action valves | Verify compensated fourth routes and bell expansion. |
| 1.17 | Yamaha YTR-6810S, 10.5/94 mm, compact high response | Compare alternative B♭/A pipe insertions and fourth loop. |
| 1.18 | Yamaha YTR-9636 D, 11.65/123 mm | Check longer main, first and third slides against E♭. |
| 1.19 | Yamaha YTR-9636 E♭, same bell and leadpipe | Compare open and 13 with D, verify shorter slides. |
| 1.20 | Melton 129, 14/210 mm, low cylindrical voice | Compare with BA16 and verify rotary port alignment. |
| 1.21 | Yamaha YCR-8620S, 11.3/120 mm | Compare against E♭ trumpet and measure compact receiver. |
| 1.22 | Yamaha YAH-203, 11.73 mm | Compare open and 123, recover flare stations. |
| 1.23 | Besson BE994, 18.54/483 mm, extended low register | Check BE994 open impedance and verify longest compensation return. |

Map written C as concert B♭3 for B♭ cornet and flugelhorn, C4 for C trumpet, D4 and E♭4 for high trumpets, E♭4 for soprano cornet, F3 for double horn, E♭3 for tenor horn, B♭4 or A4 for piccolo, B♭2 for bass trumpet and treble B♭ baritone/euphonium. Tuba maps use concert bass clef. Identify open fundamental and range in the physical table and map each chromatic step with fixed controls. Test 44.1/48/96 kHz passive responses before evaluating lips, then compare held notes, slurs, controller changes and release. Check unavailable or unstable starts explicitly.

The diameter pairs above are valve bore and bell diameter. No complete surveyed axial profile or port chart was available for any of these bodies. Model a lip-to-rim path in mm, including mouthpiece once and excluding insertion overlap. Estimate the cup, throat, backbore, leadpipe, tuning bend, ports, return, bell taper and loop insertions individually. Use the same 25 °C air conditions, broadband radiation and passive diagnostic conventions as the earlier brass study. Keep pressure and mechanical response common across every fingering in a register. Do not use played pitch as feedback.

## Physical reduction and controls

[ConcertValves.h](../Source/Audio/Instruments/ConcertValves.h) records the lip-plane dimensions and individual routes. The tabulated tuning leg is independent of three equivalent editor port sections. Split their total axial length into the actual number of control stations before extending each path. In compensating bodies the extra returns from the fourth-valve circuit are lumped at the corresponding first, second and third ports. On the double horn they represent the difference between F and B♭ valve banks. For piccolo the extra leadpipe length is represented at an equal-bore port in the reduced model. Return dimensions and loop lengths are estimates. No automatic slide movement corrects combinations. Main and first/third slide lengths differ on D and E♭, with common bell and leadpipe.

The [playing chart](../docs/physmod-imp/fingerings.csv) descends chromatically from open registers 2–8. Three-valve combinations are open, 2, 1, 12, 23, 13, 123. On four-valve instruments substitute 4, 24, 14, 124, 234, 134, 1234 for descents of five through eleven semitones. CC and F tubas assume flat whole-step fifths, using 45, 245, 145, 1245, 2345 for seven through eleven. Check these provisional alternatives against the actual player's slide choices. Double horn uses F through concert MIDI 48 then B♭. Piccolo uses A through 69 then B♭. The latter represents swapping pipes between passages. A live swap within a phrase is not mechanically realistic.

Transfer the rounded lip cup, throat, funnel and hand-load reductions from the [three-valve study](valved-brass.md). The horn uses a 0.80 effective diameter at the rim. Lip settings are fixed across each register including different valve routes and pipe selections. The initial horn trial selected higher modes on its low side. A lower shared mechanical band for the first two registers and an earlier side change improved the bottom seven attacks. The transition through the third register still needs work.

## Open input impedance

[ConcertValvesPassive.cpp](../tests/ConcertValvesPassive.cpp) probes the open short route with a matched source, FFT of reflection and normalized impedance (1+R)/(1−R). The independent frequency-domain cylinder recursion uses the same assembled dimensions, estimated attenuation proportional to √f/r and 0.61 radius end correction. These are numerical predictions, not measurements of hardware. Heights, widths, valve-down spectra and independent laboratory comparisons remain open.

| Short open body | Modes 1–4 at 44.1 kHz, Hz | 48 kHz | 96 kHz | Transfer estimate |
| --- | --- | --- | --- | --- |
| F/Bb double horn | 54.8 115.7 181.0 230.8 | 54.9 115.7 181.3 231.4 | 54.9 115.7 181.3 231.4 | 56.5 117.8 184.2 234.8 |
| C trumpet | 96.2 265.8 391.6 495.9 | 96.3 266.2 393.3 498.4 | 96.3 266.2 392.6 497.7 | 98.8 270.5 398.0 504.2 |
| Bb euphonium | 60.9 116.4 175.0 232.2 | 60.8 116.1 174.7 231.1 | 60.8 116.1 174.7 231.4 | 62.0 117.8 176.2 233.5 |
| Bb cornet | 90.5 236.9 351.6 449.8 | 90.1 235.1 347.9 444.6 | 90.5 235.8 349.4 447.1 | 92.8 239.8 354.0 452.8 |
| Bb flugelhorn | 111.0 227.4 349.9 443.4 | 111.3 227.8 350.8 446.0 | 111.3 227.8 350.8 445.7 | 113.8 230.5 353.8 449.8 |
| Bb baritone horn | 52.2 110.4 175.3 227.8 | 52.4 110.6 175.8 228.5 | 52.4 110.6 175.4 228.1 | 53.5 112.2 177.5 230.2 |
| CC contrabass tuba | 38.7 68.0 98.6 131.2 | 38.5 67.7 98.5 130.7 | 38.5 68.1 98.5 131.1 | 39.0 68.8 99.2 131.8 |
| F bass tuba | 47.8 88.2 130.2 174.6 | 47.6 87.9 130.0 173.6 | 47.6 88.3 130.4 174.3 | 48.5 89.2 131.0 175.5 |
| Eb bass tuba | 45.1 76.7 117.8 157.1 | 45.0 76.5 117.6 156.4 | 45.0 76.9 117.6 156.7 | 45.8 77.8 118.5 158.0 |
| Bb/A piccolo trumpet | 175.6 464.0 657.1 838.4 | 174.7 461.4 657.0 844.5 | 176.5 469.8 671.3 855.5 | 180.5 475.2 676.8 861.2 |
| D trumpet | 107.7 296.8 433.7 550.1 | 107.7 297.7 436.2 553.3 | 108.0 299.6 440.2 560.3 | 110.8 303.0 443.5 562.2 |
| Eb trumpet | 116.8 315.3 452.9 577.0 | 116.8 316.4 456.3 580.8 | 117.6 318.2 460.7 588.1 | 120.0 322.0 463.5 589.8 |
| Bb bass trumpet | 42.1 115.7 182.0 231.1 | 42.1 116.1 182.4 232.2 | 42.1 115.7 182.4 231.4 | 43.5 118.0 184.5 234.0 |
| Eb soprano cornet | 125.8 310.9 452.5 581.4 | 126.3 311.6 454.1 584.1 | 126.0 312.0 454.1 582.6 | 128.8 314.8 456.2 586.0 |
| Eb tenor horn | 73.0 153.4 236.9 301.8 | 73.2 153.8 237.3 302.9 | 73.2 153.8 237.3 302.9 | 75.0 155.8 239.2 305.2 |
| Compensating BBb tuba | 35.3 59.6 86.8 116.4 | 35.5 59.7 87.2 116.5 | 35.5 59.7 86.8 116.5 | 36.0 60.2 87.5 117.5 |

Compact piccolo shows the largest visible discretization shift. Compare its third mode at 48 and 96 kHz before refining the few-sample throat and short flare. Long low-brass paths exceed 6000 mm only after routing and are prepared dynamically. The fixed editor limit still applies to the resting bodies.

## Offline voice checks

A separate 48 kHz dry HornVoice run isolated all 530 mapped keys, velocity 102, CC11 80, 640 ms gate. Normalized autocorrelation in the last 150 ms used integer lags 9–2399 and the first local maximum above 0.93. Treat lower confidence as unresolved. Below, large pitch separations are listed for investigating possible mode changes, using three semitones as a search radius only. No equal-temperament threshold defines success. Distinguish breath noise, period ambiguity and actual register jumps by listening and comparing passive resonances. These preliminary results do not substitute for the hosted sweep.

| Body | Mapped keys | Unclassified MIDI | Inspect for mode changes |
| --- | ---: | --- | --- |
| F/Bb double horn | 36 | — | 42, 43, 44, 51, 52, 53 |
| C trumpet | 31 | — | 67 |
| Bb euphonium | 36 | 35 | 46, 53, 54 |
| Bb cornet | 31 | — | — |
| Bb flugelhorn | 31 | — | 74 |
| Bb baritone horn | 31 | — | 54 |
| CC contrabass tuba | 36 | 25, 26 | 43 |
| F bass tuba | 36 | — | 30, 41, 48 |
| Eb bass tuba | 36 | — | 38, 39, 46 |
| Bb/A piccolo trumpet | 35 | 90, 91, 92, 93, 94 | 60, 61, 77, 82, 86, 89 |
| D trumpet | 31 | — | 63 |
| Eb trumpet | 31 | — | 70, 75, 79, 82, 85, 87 |
| Bb bass trumpet | 31 | — | — |
| Eb soprano cornet | 31 | — | 75, 79, 85 |
| Eb tenor horn | 31 | — | 58, 67 |
| Compensating BBb tuba | 36 | 23, 24, 25, 26, 27 | 28, 29, 41 |

See the [hosted comparison and individual key measurements](phase1-results.md) for all three expression levels and remaining uncertainties.
