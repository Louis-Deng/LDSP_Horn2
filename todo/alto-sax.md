# E♭ alto sax · study 1.01

## Plan before DSP

Use Schenkelaars alto, [Nederveen appendix D, p.106](https://repository.tudelft.nl/file/File_93634b71-ef90-4077-bbcb-57bf56007471?preview=1#page=114). Compare [Lefebvre et al.](https://caml.music.mcgill.ca/lib/exe/fetch.php?media=publications%3Alefebvre_tmmi_2014.pdf#page=8) and [Iowa alto notes](https://theremin.music.uiowa.edu/mis.html) as other specimens. No recording of the survey specimen identified. Written B♭3–F6 maps down nine semitones to concert MIDI 49–80. Use [basic sax chart](https://www.wfg.woodwind.org/sax/index.html). Measure the new profile first without player, then compare dry attacks, low stacks, palm response and the octave vent handoff against the soprano regression using the [workflow](instruments.md). Expect a longer response and darker low stack. Compare A440 only offline. No measured tuning standard established.

## Geometry and control reduction

[Saxophones.h](../Source/Audio/Instruments/Saxophones.h) uses mm from the mouthpiece tip along the air path. Use the Schenkelaars alto 11.8 mm neck entrance at 70 and the straight stack through 29 at 364 and 31 at 399. Estimate the inlet as two sections approximating the survey's 14.9 cm³ chamber, interpolate uncertain scan columns, then continue the expanding body and estimated flare to 122 at 1075. The menu stores ten average cylinders. The stationary solver expands to piecewise linear diameter with midpoint cells at most 30 mm and the final rim radius fixed. No additional length correction is built into the trace.

The two sax studies use all 24 surveyed hole stations ordered by distance. Convert diameters to radii once. Chimneys use reported lengths, with pad lift and closed-pad compliance simplified. The first two stations are neck and body vents. Written D5–G♯5 opens the body vent, A5–F6 the neck. Main stack states progress from the bell upward, with the C♯, D♯ and G♯ pads returning closed above those notes. The three alternate side holes stay sealed. Those linkage assumptions need physical verification. Low, middle, octave and palm bands share settings across fingerings in each band.

## Checks

[SaxophonesTest.cpp](../tests/SaxophonesTest.cpp) probes matched-source impulse reflectance at 44.1/48/96 kHz and checks ascending and descending short slurs in both solvers. At 48 kHz the all-closed peaks are 143, 279 and 410 Hz. An independent lossless cylinder transfer calculation with ≤1 mm steps, sealed chimney shunts, 347.23 m/s and 0.61 rim-radius end correction gives 144, 281 and 411 Hz. Both share geometry. At concert MIDI 53 → 65 the first normalized peak drops from 22.45 to 4.92 while the second stays near 340 Hz. At the vent change the second peak is 471 → 495 Hz.

Direct voice check at 48 kHz, velocity 0.8, CC11 48/80/104, 640 ms gate and 160 ms release, no tuning offset. Integer-lag autocorrelation over 440–600 ms returned rising frequencies at all three dynamics, 32 notes each. CC80 ranged from 142 to 828 Hz. MIDI 64 is unusually close to 63. Check upper-stack linkage and pad load before attributing this to specimen intonation. These are calculated and rendered results, not measurements of the historical instrument.

See the [hosted comparison and individual key measurements](phase1-results.md) for all three expression levels and remaining uncertainties.
