# Clarinet construction and Debug VST3 results

Worked example for the [instrument workflow](instruments.md). The 50-cent count below describes this recording only. Natural intonation is preserved.

First implementation pass from the [six acoustic priorities](acoustics.md#prioritized-overhauls). The baseline was the local waveguide with fractional delays immediately before the clarinet changes. It already had pitch assistance disabled. The comparison includes the player and bore changes together.

## Geometry and fingering

1. Use the Buffet Crampon dimensions in [Debut, Kergomard and Laloë, Table 3](https://arxiv.org/pdf/physics/0309051#page=22). The impedance measurement replaces the first 89 mm with a 77 mm cylinder of diameter 14.8 mm. Subtract 12 mm once from all reed-tip coordinates. This puts the bell at 652 mm and the register vent at 140.7 mm. The inlet represents equivalent volume. It does not resolve the mouthpiece chamber.
2. The [editor sections](../docs/physmod-imp/bores.csv) use average diameters. [AcousticGeometry.h](../Source/Audio/Bore/AcousticGeometry.h) subdivides the tapers and expands to a 60 mm bell outlet. Closely spaced holes can still share a waveguide junction at audio rate.
3. [Clarinet.h](../Source/Audio/Instruments/Clarinet.h) stores axial position, radius and chimney height in mm for all 24 drillings. The first column of each [fingering](../docs/physmod-imp/fingerings.csv) is hole 24, the speaker, at 152.7 mm from the tip with a 1.4 mm radius and 13 mm chimney. The effective vent column skips the speaker and reports the first open main hole. The entire tube remains active.
4. The Boehm pad combinations are inferred from [fingering references](https://www.wfg.woodwind.org/clarinet/cl_fing.html) and passive resonance checks. The dimensions alone do not specify mechanical linkages. Concert MIDI 69–82 repeat 50–63 with the speaker open. The speaker also opens for written throat B♭.
5. The speaker includes a local flow-dependent loss motivated by [work on clarinet register transitions](https://arxiv.org/abs/2601.01981). The discharge coefficient of 0.7 is an estimate. Reed loading varies with breath and the player uses broad register settings. No note frequency drives the excitation or selects a pickup harmonic. Factory slurs retain traveling waves while the open area changes over 6 ms. Edited profiles retain the crossfade.

## Dry comparison

Load each Debug VST3 in the same JUCE test host. Use the factory clarinet in Waveguide mode at 48 kHz stereo, blocks up to 256 frames, velocity 102, CC11 at 80, zero detune and no reverb. Play concert D3 through B♭5 chromatically, 640 ms on and 160 ms off. Capture the plugin window and stereo output together. Estimate the period offline from 440–600 ms of each note with the autocorrelation metric in [timbre_review.py](../scripts/timbre_review.py). Compare with equal temperament at A4 = 440 Hz.

| Measure | Earlier build | Revised clarinet |
|---|---:|---:|
| Notes within 50 cents | 16/33 | 33/33 |
| Median absolute error | 51.0 cents | 18.5 cents |
| A4 | 737.74 Hz | 436.05 Hz |

The weakest revised note was C♯4 at −46.3 cents. Separate isolated renders at CC11 values 48, 80 and 104 gave median absolute errors of 18.3, 18.5 and 15.2 cents respectively, with all notes within 50 cents in each run. These tests measure sustained pitch. They leave onset reliability, timbre and legato quality to further review.

Local outputs under `Output/Clarinet/` include `Clarinet-AB.mp4` alternating old then new at original levels, `before.mp4`, `after.mp4`, WAV audio and `Pitch.csv`. CSV times refer to the single sweeps. Double the time for the start of each pair in the comparison.

## Next checks in priority order

1. Verify pad linkages and lifts against the measured instrument. Start with C♯4 and its neighbors. Compare passive peak heights and frequencies for each twelfth.
2. Sweep breath in both directions and repeat attacks at fixed fingerings to separate register selection from player stability.
3. Validate closed pad volumes, pad gaps and chimney corrections against independent impedance calculations.
4. Keep further instrument reconstructions separate until the clarinet criteria are repeatable.
5. Compare higher internal sample rates and independent junctions for nearby holes before attributing tuning errors to the player.
6. Test repeated slurs across the break and listen for transient artifacts before extending continuous transitions to custom geometry.
