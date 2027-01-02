# Concert tuning for the expansion bank

## Plan before changing the player

Follow the [Group A tuning audit](concert-tuning.md) and [clarinet protocol](clarinet.md). Keep the published [instrument studies](instruments.md), resting geometry, fingering chart and natural intonation. Compare the existing hosted [C1](../docs/physmod-imp/phase1-sweep.csv), [C2](../docs/physmod-imp/phase2-sweep.csv) and [C3](../docs/physmod-imp/phase3-sweep.csv) periods to the passive modes. The table lists keys to investigate when any of the three dynamics gives no period or a deviation over 300 cents. This screen alone cannot identify a wrong mode. Recheck slow low attacks and ambiguous periods separately.

Test broad lip or reed settings across all fingerings in each affected register before settling the tuning. In particular, check the double horn’s F and B-flat paths independently and the piccolo’s two pipes. Keep all configuration changes independent of the key label. Check that the off and concert positions remain playable and that the preset recalls the factory map. Do not change the five historical tunings or the ten modern reference presets.

Use one fixed mouthpiece or slide setting per preset within ±50 cents. Screen the knob at CC11 80 with 36/64 pickups. Compare 48, 80 and 104 dry at 48 kHz, velocity 102, 640 ms on and 160 ms off. Estimate pitch from the louder channel at 440–600 ms using normalized autocorrelation. A4 = 440 Hz is an offline reference only. Favor reliable starts and mode stability before reducing systematic bias. Keep unresolved cases visible.

| ID | Instrument | Concert MIDI | Physical check | Screened keys |
|---:|---|---|---|---|
| 16 | Eb alto sax | 49–80 | body and neck octave vents | none |
| 17 | Bb tenor sax | 44–75 | body and neck octave vents | 71 |
| 18 | Bb/F tenor trombone | 36–70 | slide and partial | 47 |
| 19 | Bass trombone | 35–70 | slide and partial | 47 |
| 20 | F/Bb double horn | 35–70 | valve loops and lip bands | 42, 43, 44, 51, 52, 53 |
| 21 | C trumpet | 54–84 | valve loops and lip bands | 67 |
| 22 | Bb euphonium | 35–70 | valve loops and lip bands | 35, 46, 53, 54 |
| 23 | Bb cornet | 52–82 | valve loops and lip bands | none |
| 24 | Bb flugelhorn | 52–82 | valve loops and lip bands | 74 |
| 25 | Bb baritone horn | 40–70 | valve loops and lip bands | 54 |
| 26 | CC contrabass tuba | 25–60 | valve loops and lip bands | 25, 26, 27, 36, 43 |
| 27 | F bass tuba | 30–65 | valve loops and lip bands | 30, 41, 48 |
| 28 | Eb bass tuba | 28–63 | valve loops and lip bands | 28, 38, 39, 46 |
| 29 | Oboe d'amore in A | 56–87 | half hole and octave vents | 63, 70, 73 |
| 30 | Eb alto trombone | 45–75 | slide and partial | 52, 58 |
| 31 | F contrabass trombone | 29–65 | slide and partial | 48 |
| 32 | Bb/A piccolo trumpet | 60–94 | valve loops and lip bands | 60, 61, 77, 82, 86, 89, 91, 92, 93, 94 |
| 33 | D trumpet | 56–86 | valve loops and lip bands | 63 |
| 34 | Eb trumpet | 57–87 | valve loops and lip bands | 70, 75, 79, 82, 85 |
| 35 | Bb bass trumpet | 40–70 | valve loops and lip bands | none |
| 36 | Eb soprano cornet | 57–87 | valve loops and lip bands | 75, 79, 82, 85 |
| 37 | Eb tenor horn | 45–75 | valve loops and lip bands | 58, 67 |
| 38 | Compensating BBb tuba | 23–58 | valve loops and lip bands | 23, 24, 25, 26, 27, 28, 29, 35 |
| 39 | Eb baritone sax | 36–68 | body and neck octave vents | 40, 44, 59, 64 |
| 40 | A clarinet | 49–81 | speaker and twelfths | none |
| 41 | Eb clarinet | 55–87 | speaker and twelfths | none |
| 42 | Bb bass clarinet | 34–70 | speaker and twelfths | none |
| 43 | Contrabassoon | 22–53 | whisper and flick vents | 22, 23, 32, 45, 46, 47 |
| 44 | G alto flute | 55–91 | riser and overblows | none |
| 45 | C bass flute | 48–84 | riser and overblows | none |
| 46 | F basset horn | 41–77 | speaker and twelfths | none |
| 47 | Eb alto clarinet | 42–75 | speaker and twelfths | none |
| 48 | Bb contrabass clarinet | 22–58 | speaker and twelfths | none |
| 49 | Bass oboe | 45–77 | half hole and octave vents | none |
| 50 | Heckelphone | 45–77 | half hole and octave vents | none |
| 51 | C clarinet | 52–84 | speaker and twelfths | none |
| 52 | D clarinet | 54–86 | speaker and twelfths | none |
| 53 | A basset clarinet | 45–81 | speaker and twelfths | none |
| 54 | Eb contra-alto clarinet | 30–63 | speaker and twelfths | none |
| 55 | Bb bass sax | 32–64 | body and neck octave vents | 35, 36, 40, 56, 57 |
| 56 | Eb sopranino sax | 61–93 | body and neck octave vents | none |
| 57 | Bb tenor Wagner tuba | 35–70 | valve loops and lip bands | 47 |
| 58 | F bass Wagner tuba | 30–65 | valve loops and lip bands | none |

## Player changes and concert defaults

The earlier sweeps showed adjacent resonances winning on the same register, especially across the horn side change. For example, the double horn's F side at MIDI 42 settled near 127 Hz and the B-flat side at 53 near 116 Hz. Recheck at the original 0-cent position before interpreting knob changes. The [medium-expression comparison](../docs/physmod-imp/expansion-baseline.csv) separates the prior engine, revised player at zero and revised player at concert tuning. Both zero runs use 36/64 microphones. The prior engine was captured before changing the DSP, with an isolated prepared bore for every key. It uses the same sustained analysis window as the paired sweep.

- [Valved brass](../Source/Audio/Instruments/ConcertValves.h) uses common mechanical settings per partial with a relaxed low extension, a lower third-partial band and a fourth-partial split for euphonium, baritone horn and tenor Wagner tuba. Separate the double horn's F and B-flat third registers. Increase high-register lip coupling on piccolo, D and E-flat trumpets and soprano cornet for sustained response. [Modern slides](../Source/Audio/Instruments/ModernSlides.h) use a relaxed third register across long positions and attachment routes.
- [Saxophones](../Source/Audio/Instruments/Saxophones.h) use separate tenor response for body and neck octave vents, a revised palm response for tenor and sopranino, and more low-register reed motion on baritone. [Double reeds](../Source/Audio/Instruments/DoubleReed.h) use more low contrabassoon and middle oboe d’amore reed motion. The oboe d’amore also has a softer octave setting with greater motion. The [extended clarinet check](physical-order.md#register-break-results) covers the shared throat response for F basset horn and B-flat contrabass clarinet.
- [Factory offsets](../Source/Audio/Instruments/InstrumentPresets.h) use the existing Group A switch, 36/64 mic placement and precomputed bore pair. The trials covered −50 to +50 cents in ten-cent steps at medium expression before refinement and checks at three dynamics. A single setting can improve the overall center while moving individual notes farther from equal temperament. These are empirical player settings. No physical specimen, tube section, valve loop, vent position, pad combination or pickup algorithm changed.

## Dry sweep results

Use the [factory audit commands](concert-tuning.md#reproduction) for the [full paired table](../docs/physmod-imp/intonation.csv). The original 15 instruments reproduced all 1,374 previously published rows. The new bank has 1,456 keys. Each concert and zero setting returned a period at every tested key and expression. The earlier zero run at medium expression had 10 unclassified periods and 45 deviations larger than 300 cents. Neither revised setting had a screening flag. A stable pitch close to an adjacent partial can still escape this screen.

| CC11 | Revised zero median absolute cents | Concert median absolute cents | Worst absolute concert cents | Concert over 40 cents |
|---:|---:|---:|---:|---:|
| 48 | 40.7 | 31.55 | 288.2 | 586 |
| 80 | 40.65 | 31.2 | 284.2 | 582 |
| 104 | 39.9 | 29.9 | 287.7 | 560 |

At CC11 80 the prior expansion median was 44.0 cents over classified periods. The Group A concert median is 32.9 cents, with 125 of 321 notes over 40 cents. The revised medians for C1, C2 and C3 are 38.4, 21.3 and 32.5 cents. The instrument table uses absolute cents, excludes unclassified periods from medians and counts them among the screening flags.

| Preset | Knob (¢) | Prior median | Revised zero median | Concert median | Worst concert | Prior flags | Concert flags |
|---|---:|---:|---:|---:|---:|---:|---:|
| Eb alto sax | +22 | 54.7 | 54.7 | 25.0 | 90.9 | 0 | 0 |
| Bb tenor sax | +35 | 90.5 | 88.4 | 36.1 | 103.8 | 0 | 0 |
| Bb/F tenor trombone | +9 | 39.2 | 34.9 | 39.6 | 165.3 | 1 | 0 |
| Bass trombone | +15 | 38.5 | 38.5 | 36.5 | 175.3 | 0 | 0 |
| F/Bb double horn | -20 | 46.1 | 38.0 | 23.9 | 88.1 | 6 | 0 |
| C trumpet | +46 | 53.5 | 48.9 | 28.3 | 131.9 | 1 | 0 |
| Bb euphonium | -5 | 56.8 | 38.8 | 37.0 | 103.1 | 4 | 0 |
| Bb cornet | +35 | 42.6 | 40.8 | 31.9 | 139.0 | 0 | 0 |
| Bb flugelhorn | +30 | 45.4 | 39.0 | 38.4 | 149.6 | 1 | 0 |
| Bb baritone horn | +15 | 45.7 | 39.8 | 34.2 | 138.5 | 1 | 0 |
| CC contrabass tuba | -25 | 51.8 | 46.1 | 49.7 | 252.3 | 4 | 0 |
| F bass tuba | -10 | 58.3 | 48.4 | 42.0 | 239.4 | 3 | 0 |
| Eb bass tuba | -20 | 68.0 | 55.5 | 49.2 | 197.1 | 3 | 0 |
| Oboe d'amore in A | +5 | 63.4 | 64.8 | 61.4 | 149.8 | 1 | 0 |
| Eb alto trombone | -10 | 35.6 | 28.4 | 28.0 | 114.2 | 1 | 0 |
| F contrabass trombone | +20 | 53.7 | 48.0 | 58.6 | 218.6 | 0 | 0 |
| Bb/A piccolo trumpet | +50 | 101.0 | 68.4 | 47.0 | 246.0 | 10 | 0 |
| D trumpet | +42 | 50.5 | 48.0 | 30.3 | 139.5 | 1 | 0 |
| Eb trumpet | +50 | 84.6 | 52.3 | 42.0 | 147.4 | 5 | 0 |
| Bb bass trumpet | +8 | 44.4 | 44.4 | 43.2 | 129.1 | 0 | 0 |
| Eb soprano cornet | +50 | 74.8 | 47.5 | 40.1 | 125.8 | 4 | 0 |
| Eb tenor horn | -15 | 46.3 | 34.8 | 25.9 | 118.1 | 2 | 0 |
| Compensating BBb tuba | -15 | 40.4 | 47.0 | 53.0 | 233.3 | 7 | 0 |
| Eb baritone sax | +1 | 31.2 | 30.8 | 28.0 | 193.5 | 0 | 0 |
| A clarinet | +2 | 15.2 | 15.2 | 12.6 | 53.3 | 0 | 0 |
| Eb clarinet | +7 | 17.6 | 17.6 | 16.3 | 54.3 | 0 | 0 |
| Bb bass clarinet | -12 | 18.7 | 18.7 | 16.3 | 73.6 | 0 | 0 |
| Contrabassoon | -10 | 59.5 | 58.3 | 50.8 | 198.8 | 0 | 0 |
| G alto flute | -13 | 23.0 | 23.0 | 27.3 | 79.6 | 0 | 0 |
| C bass flute | -16 | 27.1 | 27.1 | 25.8 | 90.2 | 0 | 0 |
| F basset horn | -21 | 39.8 | 39.8 | 13.9 | 54.8 | 0 | 0 |
| Eb alto clarinet | -20 | 40.7 | 40.7 | 16.1 | 63.9 | 0 | 0 |
| Bb contrabass clarinet | -31 | 65.9 | 65.9 | 21.2 | 58.7 | 0 | 0 |
| Bass oboe | -40 | 82.0 | 82.0 | 57.2 | 171.1 | 0 | 0 |
| Heckelphone | +2 | 38.5 | 38.5 | 38.9 | 134.2 | 0 | 0 |
| C clarinet | +10 | 22.5 | 22.5 | 15.5 | 48.5 | 0 | 0 |
| D clarinet | +13 | 32.3 | 32.3 | 16.7 | 81.0 | 0 | 0 |
| A basset clarinet | +8 | 18.7 | 18.7 | 16.8 | 70.9 | 0 | 0 |
| Eb contra-alto clarinet | +7 | 23.8 | 23.8 | 22.5 | 94.7 | 0 | 0 |
| Bb bass sax | -1 | 59.6 | 59.6 | 64.5 | 156.4 | 0 | 0 |
| Eb sopranino sax | +17 | 96.8 | 96.8 | 67.7 | 284.2 | 0 | 0 |
| Bb tenor Wagner tuba | +20 | 66.8 | 66.8 | 52.3 | 212.1 | 0 | 0 |
| F bass Wagner tuba | +26 | 52.0 | 52.0 | 50.2 | 129.8 | 0 | 0 |

## Remaining acoustic questions

The [two-second holds](../docs/physmod-imp/expansion-sustain.csv) repeat 27 selected configurations at CC11 48, 80 and 104 with a continuous gate. The last 160 ms returned a period in every case. The baritone sax on MIDI 44 had lost its period at soft and medium expression in the first extended trial. Its low-band motion change restored the sustained signal at −34.8 and −32.6 dBFS respectively. Piccolo trumpet MIDI 94 remains weak at CC11 48 (−69.8 dBFS and −268 cents). Check the upper lip coupling and high-frequency impedance before extending the range. Sopranino sax palm notes 89–93 run 254–284 cents sharp at medium expression. Check the estimated palm vents and neck against measured impedance. These need mode identification against measured references. The fixed tuning control cannot resolve them independently.

Keep original tuning available. Natural intonation and provisional geometry make a per-note equal-tempered pass criterion inappropriate. The short-note ensemble comparison in [Arabesque](../docs/Arabesque.md) is a separate test.

## Adjacent-key checks

Compare the independently measured periods in ascending chart order. The first pass caught descending pairs within the 300-cent screen on the CC and compensating tubas, flugelhorn, D trumpet and piccolo trumpet. Changing the response across the affected partial on each of the first four instruments restored ascending order at all three dynamics in both positions. The flugelhorn and D trumpet changes affect registers above their Arabesque lines.

In concert tuning, the remaining reversals are on piccolo trumpet, from 90 to 91 and 92 to 93 at soft expression, 92 to 93 at medium and 91 to 92 at loud. The medium transition falls from 1612.55 to 1544.84 Hz. Trials varying shared high-register lip resonance, coupling and damping did not produce a reliable eighth partial. Verify upper impedance and losses against the actual instrument before changing the estimated bore. Original tuning has piccolo trumpet reversals into keys 84, 91 and 93 at soft, 93 at medium and 91 and 93 at loud expression. The two soft reed transitions now rise at both settings. The full paired table retains these observations.

The [physical follow-up](physical-order.md) checks the piccolo trumpet throat and sopranino vent network across sample rates. Both trial throat reductions increased concert reversals and were rejected.
