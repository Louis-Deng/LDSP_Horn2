# B♭ tenor sax · study 1.02

## Plan before DSP

Use Schenkelaars tenor, [Nederveen appendix D, p.106](https://repository.tudelft.nl/file/File_93634b71-ef90-4077-bbcb-57bf56007471?preview=1#page=114), independently of the Racso measurements. Compare [UNSW D4 impedance, diagram and sound clip](https://www.phys.unsw.edu.au/music/saxophone/tenor/D4.html) as another specimen. Written B♭3–F6 maps down fourteen semitones to concert MIDI 44–75. Use [basic sax chart](https://www.wfg.woodwind.org/sax/index.html). Probe the passive profile first, especially the narrow crook and bell keys. Expect slower low starts and a distinct transition from body to neck vent. Use the [workflow](instruments.md) for dry hosted comparisons, with soprano regression and A440 offline only. No measured tuning standard established.

## Geometry and control reduction

[Saxophones.h](../Source/Audio/Instruments/Saxophones.h) uses stations along the path from the mouthpiece tip. The inlet approximates the 20.4 cm³ chamber. A sudden transition at 72 mm leads to the 12 mm crook entry and the crook widens through 19.4 at 197 to 26 at 325. Retain the upper tube stations through 40.4 at 586. Subsequent diameters, bow and flare to 150 at 1441 are estimates where the survey scan is unclear. The ten editor cylinders approximate this profile. The narrow gap between body vent and upper palm hole may share a waveguide junction at audio rates.

Use the [shared pad rules](alto-sax.md#geometry-and-control-reduction) with tenor-specific ordering of holes 13 and 14. Separate neck and body vents at 177 and 353 mm. There is no note-specific adjustment. Initial loud low notes favored the next resonance, written D5 sometimes jumped to the third and some soft palm notes fell to the first. A lower broad low and octave preference and firmer palm coupling improved the sweep.

## Checks

The three-rate [sax test](../tests/SaxophonesTest.cpp) checks 24 holes and both solver paths through ascending and descending slurs. At 48 kHz matched-source passive peaks for the closed tube were 110, 211 and 307 Hz. The independent lossless calculation described in the [alto checks](alto-sax.md#checks) gave 111, 213 and 308 Hz. At concert MIDI 48 → 60 the first normalized peak falls from 22.48 to 5.02 while the second stays near 254 Hz. Across the octave vent handover, MIDI 66 → 67, the second peak changes from 345 to 360 Hz.

The direct voice sweep used 48 kHz, velocity 0.8, CC11 48/80/104, 640 ms gate, 160 ms release and zero tuning offset. Integer-lag autocorrelation over 440–600 ms showed rising frequencies for all 32 notes at each dynamic after the shared register changes. CC80 ranged from 109 to 593 Hz. Several upper-stack notes remain flat against A440. Compare chamber loading, key linkages, large open pad heights and the assumed bell before attributing the offset to the specimen. Measurements from a matching specimen remain unavailable.

See the [hosted comparison and individual key measurements](phase1-results.md) for all three expression levels and remaining uncertainties.
