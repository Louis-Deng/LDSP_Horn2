# Contrabassoon · study 2.05

## Plan before DSP

Model a conventional low-B♭ contrabassoon with C bell. [Vienna Symphonic Library](https://preview.vsl.co.at/academy/woodwinds/contrabassoon) describes about 5500 mm including an approximately 900 mm shank with three speaker holes. The [Dangas 5930 mm](https://www.philipp-dangas.de/english/contrabassoon-construction.php) figure includes the A bell. Do not import that extra branch. Use [contrabassoon chart](https://tjbassoon.com/wp-content/uploads/2013/12/contrabassoon-chart.pdf), [vent discussion](https://www.norapost.com/pub_recent/Time%20to%20Rethink%20the%20Contrabassoon.pdf#page=9) and [orchestral excerpts](https://www.youtube.com/watch?v=N0CY1gdeuTA) for comparison. Full Heckel dimensions, exact tuning, impedance and matched recording are still missing.

Use sounding MIDI 22–53, written an octave up. Compare first two passive modes when opening the first low bell keys, then vent-assisted upper attacks. Expect slower settling and lower first modes than the bassoon. Use the [workflow](instruments.md) with 44.1/48/96 kHz passive checks, CC11 48/80/104 dry attacks and long gates. Log deviations against A440 offline. Do not retune individual notes.

## Reconstruction and verification

[DoubleReed.h](../Source/Audio/Instruments/DoubleReed.h) represents 48 mm of effective reed cavity, 390 mm crook, 900 mm shank, four long limbs separated by three return bends and a 184 mm bell, totaling 5500 mm. The 10 mm equivalent chamber steps down to a 4.5 mm crook entrance, widening to 70.5 mm at the outlet. These are estimated internal diameters. Bend lengths are counted once. Bore stations and 22 chimney centers are measured along this unfolded model from the reed tip. Three effective shank vents at 581, 878 and 1202 mm model upper-register changes. Main holes use an inferred progressive linkage, with half vent and flick transition inherited from the bassoon approximation. Individual pad lifts and oblique drillings need a physical survey.

[LowReedsTest](../tests/LowReedsTest.cpp) returned passive peaks near 29, 58 and 86 Hz with the bore closed at 44.1, 48 and 96 kHz. Opening the last key raised these to 32, 65 and 96 Hz. Closed-bore normalized first peak height was 5.81 at 48 kHz. The independent lossless transfer calculation described in the [baritone study](baritone-sax.md) gave 29, 59 and 87 Hz. Both share geometry. Bidirectional slurs remained finite and nonzero in both solvers at all three rates.

The first low-band settings overblew the lowest three keys. Reducing the low-register response center and narrowing its bandwidth produced ascending frequencies over 32 isolated dry voice attacks at each CC11 48/80/104. Tests used 48 kHz, velocity 0.8, 640 ms on and 160 ms off. Integer-lag autocorrelation over 440–600 ms gave 27.9–164.9 Hz at CC80. The softest low B♭ is weak and slow. At CC48 its peak stereo sum grew from 0.00274 to 0.00527 with a 1440 ms gate measured at 1240–1400 ms. Investigate the low inlet loading, bell closure and spacing near the register break using an actual specimen.

See the [hosted sweep and remaining uncertainties](phase2-results.md) for per-key results at all three expression levels.
