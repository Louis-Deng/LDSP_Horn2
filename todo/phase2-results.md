# Phase 2 measurements · 1.4.0

All ten [Group C2 studies](instruments.md#phase-2) are playable. The bank now contains 48 instruments and 1,573 mapped keys. The 350 new configurations include one additional low-A saxophone key, two flute ranges, six clarinet bodies and the contrabassoon. The [source register](concert-sources.md#phase-2) flags gaps in the specimen evidence. Treat these as provisional physical reconstructions. The calculated responses below cannot establish a match to a specific instrument.

## Hosted results

The Debug VST3 loaded each preset, saved state, changed preset and restored state before playing every concert key in ascending order. The dry waveguide sweep used 48 kHz stereo, 256-frame blocks, fixed factory pickups, zero tuning, velocity 102 and CC11 80, 48 and 104. Each note had a 640 ms gate and 160 ms release. All 1,050 takes were finite and crossed 0.001 in at least one channel. Maximum absolute amplitude was 0.141172 and the quietest sustain was −69.76 dBFS.

[Per-take results](../docs/physmod-imp/phase2-sweep.csv) include the first crossing in ms, sustain and normalized autocorrelation period on the stronger channel at 440–600 ms, offline cents relative to A440, peak amplitude and final 20 ms RMS. Blank periods indicate unreliable estimates. The nearest passive mode is a local impedance peak for reeds or admittance peak for flutes between 10 and 4,500 Hz. It can coincide with a higher mode.

The last column gives concert key and CC11 pairs whose estimated periods were more than three semitones from their labels. This flags possible register changes, slow attacks and detector errors for investigation. No tuning correction was applied.

| ID | Instrument | Concert MIDI | Unclassified at 48 / 80 / 104 | Latest onset (ms) | Review key/CC11 |
| ---: | --- | --- | --- | ---: | --- |
| 39 | Eb baritone sax | 36–68 | 1 / 0 / 0 | 25.1 | 40/48, 59/104, 64/104 |
| 40 | A clarinet | 49–81 | 0 / 0 / 0 | 109.8 | — |
| 41 | Eb clarinet | 55–87 | 0 / 0 / 0 | 78.1 | — |
| 42 | Bb bass clarinet | 34–70 | 0 / 0 / 0 | 38.4 | — |
| 43 | Contrabassoon | 22–53 | 1 / 0 / 0 | 33.9 | 22/48, 23/48, 45/48, 46/48, 47/48, 23/80 |
| 44 | G alto flute | 55–91 | 0 / 0 / 0 | 54.8 | — |
| 45 | C bass flute | 48–84 | 0 / 0 / 0 | 43.2 | — |
| 46 | F basset horn | 41–77 | 0 / 0 / 0 | 67.9 | — |
| 47 | Eb alto clarinet | 42–75 | 0 / 0 / 0 | 80.7 | — |
| 48 | Bb contrabass clarinet | 22–58 | 0 / 0 / 0 | 15.8 | — |

### Longer holds

Direct voice tests reset the player before each note and held for 1,440 ms followed by a 160 ms release. The final two CSV columns give sustain level and period over 1,240–1,400 ms. Trials covered each preset’s five lowest notes plus seven flagged keys at all three expression levels, totaling 171 takes.

- Contrabassoon 22 and 23 at soft expression settled near 29.4 and 32.5 Hz. At normal expression 23 settled near 32.5 Hz. Very high short-window estimates on these attacks warrant checking the waveform and transient spectrum. Keys 45–47 remained near 219–230 Hz at soft expression. Compare the flick key and effective shank opening under low pressure.
- Baritone sax 40 at soft expression settled near 82.2 Hz. At high expression 64 changed from 184.4 to 330.4 Hz while 59 stayed near 727 Hz. Check neck vent loading at the handover.
- Two soft notes remained unclassified in both windows, baritone sax 44 and contrabassoon 32. Baritone 44 at normal expression was also unclassified in the longer isolated take.

### Review material

The local folder `Output/Phase2` contains one WAV and one MP4 per ID at CC11 80. Each movie displays the actual held and released editor snapshots for each key with synchronized audio. Frame count, duration and decoded left-channel audio correlation were checked. WAVs preserve the output level at 16-bit resolution. No subjective listening comparison with reference performances has been completed.

## Acoustic and regression checks

- [Passive results](../docs/physmod-imp/phase2-passive.csv) cover 350 fingerings at 44.1, 48 and 96 kHz. Each probe used a 250 ms matched-source unit impulse, player disconnected. Transform the return R to normalized impedance (1+R)/(1−R), or its reciprocal for flutes. The table gives the first three local maxima above 10 Hz on a 0.5 Hz grid and their widths to the first bins below −3 dB. Narrow peaks are limited by the observation time. The [clarinet studies](clarinet-family.md#comparison-with-a-second-calculation) include independent unloaded calculations.
- The [physical chart](../docs/physmod-imp/fingerings.csv) and [section table](../docs/physmod-imp/bores.csv) cover all presets. The two dual-speaker clarinets reserve the last bit for the neck speaker. Pitch bend skips this bit when calculating travel at the bell. Repeating all 222 bass and contrabass clarinet takes in fresh host instances after this correction reproduced the neutral-wheel recordings byte for byte. After a full-expression bend, the contrabass clarinet retained 0.246% of the preceding energy at 500–750 ms and about 0.000013% at 750–1,000 ms. The sustain test checks both windows.
- The original 38 presets reproduced 1.3.0 byte for byte at their lowest, example and highest keys in isolated 48 kHz stereo runs at CC11 80, velocity 0.8, zero tuning and 36/64% relative pickups. A separate full SATB sweep under these conditions rose across all 129 saxophone notes. Median sustain was −32.5, −32.3, −32.1 and −31.7 dBFS from soprano to baritone.
- Editor selection, automatic mapping, state recall, passive geometry, repeated strikes and label independence are covered by the editor, factory and family tests. The earlier [pitch and timbre test limitations](phase1-results.md#regression-checks) remain outside this verification.
