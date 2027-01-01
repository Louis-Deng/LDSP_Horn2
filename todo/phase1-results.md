# Phase 1 measurements · 1.3.0

All 23 additions are in the [factory bank](../Source/Audio/Instruments/InstrumentPresets.h). Each preset loads its own map. See the [roadmap and study links](instruments.md#phase-1), [bore dimensions](../docs/physmod-imp/bores.csv), [configuration chart](../docs/physmod-imp/fingerings.csv) and [per-take results](../docs/physmod-imp/phase1-sweep.csv). Dimensions and player parameters include estimates. The hosted runs establish coverage and expose response problems. Specimen matching and listening comparisons remain open.

## Hosted sweep

The Debug VST3 host selected each preset, saved its state, switched away and restored it before playing every mapped key in ascending order. The 48 kHz stereo runs used blocks of at most 256 frames, velocity 102, CC11 80, 48 and 104, dry factory pickups, zero tuning and a 640 ms gate followed by 160 ms of release. All 2,295 takes had finite samples. The largest absolute sample was 0.146342. The weakest sustain measured −83.3 dBFS, so some notes may be difficult to hear.

Local review files in `Output/Phase1` use the ID below as the filename. Each WAV contains the original-level CC11 80 sweep in 16-bit stereo. Each MP4 pairs the same sweep with two editor snapshots per note, held for the gate and release respectively. Decoded video duration, frame count and left-channel audio correlation were checked for all 23 files. These are automated checks. No subjective listening assessment has been made.

The CSV records the first crossing of 0.001 in either channel, sustain level and periodicity over 440–600 ms, absolute peak and residual stereo RMS over the final 20 ms. [The offline detector](../scripts/timbre_review.py) uses normalized autocorrelation of the stronger channel. Blank periods mean no reliable estimate. For each configuration a 250 ms impulse with matched inlet and no player supplied the nearest local impedance maximum from 10–4,500 Hz on a 1 Hz grid. Proximity alone cannot identify a mode.

The last column lists 42 keys for listening and passive-mode checks. Their detected periods at CC11 80 differ from the nominal label by more than three semitones. This screen can flag subharmonics and period estimation errors as well as register jumps. Equal temperament is only a reporting reference.

| ID | Preset | Concert MIDI | Unclassified at 48 / 80 / 104 | Check at 80 |
| ---: | --- | --- | --- | --- |
| 16 | Eb alto sax | 49–80 | 0 / 0 / 0 | — |
| 17 | Bb tenor sax | 44–75 | 0 / 0 / 0 | — |
| 18 | Bb/F tenor trombone | 36–70 | 0 / 0 / 0 | 47 |
| 19 | Bass trombone | 35–70 | 0 / 0 / 0 | — |
| 20 | F/Bb double horn | 35–70 | 0 / 0 / 0 | 42, 43, 44, 51, 52, 53 |
| 21 | C trumpet | 54–84 | 0 / 0 / 0 | 67 |
| 22 | Bb euphonium | 35–70 | 0 / 0 / 0 | 46, 53, 54 |
| 23 | Bb cornet | 52–82 | 0 / 0 / 0 | — |
| 24 | Bb flugelhorn | 52–82 | 0 / 0 / 0 | 74 |
| 25 | Bb baritone horn | 40–70 | 0 / 0 / 0 | 54 |
| 26 | CC contrabass tuba | 25–60 | 3 / 3 / 3 | 43 |
| 27 | F bass tuba | 30–65 | 0 / 0 / 1 | 30, 41, 48 |
| 28 | Eb bass tuba | 28–63 | 0 / 0 / 0 | 38, 39, 46 |
| 29 | Oboe d'amore in A | 56–87 | 3 / 0 / 0 | 73 |
| 30 | Eb alto trombone | 45–75 | 0 / 0 / 0 | 58 |
| 31 | F contrabass trombone | 29–65 | 0 / 0 / 0 | — |
| 32 | Bb/A piccolo trumpet | 60–94 | 4 / 3 / 3 | 60, 61, 77, 82, 86, 89, 92 |
| 33 | D trumpet | 56–86 | 0 / 0 / 0 | 63 |
| 34 | Eb trumpet | 57–87 | 0 / 0 / 0 | 70, 75, 79, 82, 85 |
| 35 | Bb bass trumpet | 40–70 | 0 / 0 / 0 | — |
| 36 | Eb soprano cornet | 57–87 | 0 / 0 / 0 | 75, 79, 82, 85 |
| 37 | Eb tenor horn | 45–75 | 0 / 0 / 0 | 58, 67 |
| 38 | Compensating BBb tuba | 23–58 | 7 / 7 / 4 | 35 |

## Longer starts and open issues

A direct voice comparison repeated 64 configurations at each expression level, including all 41 unclassified takes, with a fresh voice reset, 1,440 ms gate and 160 ms release. The last two CSV columns use 1,240–1,400 ms. Of the original 41, 27 yielded a period in the longer comparison. Fourteen remained unresolved.

- Oboe d’amore keys 63, 70 and 73 at CC11 48 need a reed threshold and vent check.
- Piccolo trumpet keys 91, 93 and 94 at all levels and 92 at CC11 48 need an upper-mode and lip response check.
- Compensating BB♭ tuba key 23 at CC11 80 needs a longer low-frequency analysis window and comparison against measured combined branches.

For the double horn, compare the two groups of three flagged keys with adjacent rotor states on each side. For the piccolo trumpet, isolate each leadpipe and fourth valve before changing the upper register settings. Keep these comparisons offline and retain the measured natural deviations.

## Regression checks

The editor and state tests, family tests, passive geometry checks and repeated-strike label invariance test passed. The latter compares identical controls with different displayed MIDI labels at one example key per addition. Two standalone tests failed.

- `PitchTest` requires a target energy fraction above 0.25 and less than 25 cents of deviation. Both original and new presets produced failures. No pitch correction was added.
- `TimbreTest` stopped at the soprano sax harmonic ratio assertion on line 61. The unchanged 1.2.0 checkout reproduced that failure. Later assertions in that test remain unchecked.
