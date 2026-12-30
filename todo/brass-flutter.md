# Where the brass lip buzz went

Investigation of the [Phase 6 models](valved-brass.md) against 1.0.5 (a73b9a4). No production DSP edits. “Flutter” here means the perceived pulsing buzz at the attack and through the sustained note. The recordings do not establish which particular cue the listener heard.

## What changed in the recordings

For each instrument, use all 31 notes from the dry Debug VST3 comparison at CC11 80, 48 kHz and velocity 102. Onset is the first 10 ms frame above one tenth of sustained mean square. Early level compares the first 80 ms with 440–600 ms, both channels. Values are medians.

| Instrument | Onset, 1.0.5 → Phase 6 | Early level relative to sustain | Spectral centroid in sustain |
|---|---:|---:|---:|
| Trumpet | 20 → 50 ms | +0.2 → −7.7 dB | 875 → 495 Hz |
| Horn | 40 → 200 ms | −0.3 → −34.4 dB | 484 → 190 Hz |
| Tuba | 30 → 140 ms | +0.3 → −23.0 dB | 261 → 124 Hz |

The first breath used to produce a strong pulse almost immediately. It now takes longer for the column to build up. Some of the centroid change comes from the older model jumping into higher resonances. A sustained cycle-repeat check, subtracting a copy delayed by one estimated period, showed no consistent loss of irregularity across all three instruments. The evidence for a weaker attack and less overtone energy is stronger than the evidence for missing random jitter.

## Source and bore separated

The [pressure drive](../Source/Audio/Excitation/PressureDrive.h) combines a pressure-driven mechanical displacement with a [band-limited response](../Source/Audio/Excitation/PlayerMode.h) to the returning pressure wave. Phase 6 reused the trombone opening law for these three instruments. At nominal breath, before contact and clipping, the old opening was 0.077 + 0.077 × displacement + 1.694 × filtered return. The revised opening is 0.018 + 0.0004 × displacement + 0.34 × lip motion. The low register also uses a velocity estimate. The upper limit fell from 0.539 to 0.24. The normalized inlet load fell from 0.08 to 0.018 and the register response became narrower. The pressure noise generator and microphone mix stayed the same. The slur pressure reduction is inactive on isolated attacks.

I rendered the same 93 isolated keys from temporary header copies at CC11 80 with the same pressure seed. I logged flow, opening, the two opening contributions, pressure, returning wave and stereo output. The comparisons below keep the Phase 6 tube and valve chart fixed. Counts are adjacent steps that failed to rise in the three 31-key sweeps.

| Player on Phase 6 tubing | Median onset ms, trumpet / horn / tuba | Nonascending steps out of 90 |
|---|---|---:|
| Phase 6 | 60 / 200 / 140 | 0 |
| 1.0.5 player, including old register response | 10 / 20 / 20 | 26 |
| Only old opening law and limits | 20 / 50 / 20 | 19 |
| Only old returning-wave coefficient, retaining new low-band motion | 20 / 40 / 30 | 8 |
| Only old resting gap | 70 / 240 / 30 | 5 |
| Only old register centres | 50 / 150 / 120 | 16 |

The strongest isolated lever was the returning-wave coefficient. With that change alone, 82 of 93 notes stayed within 3% of their Phase 6 measured frequency. In that subset, median early level rose 9.2, 30.2 and 21.7 dB respectively. The fraction of sustained left-channel power above 1.5 times the detected fundamental rose by 3.9, 6.3 and 4.7 dB. These comparisons use a windowed spectrum over 320–600 ms. They include noise as well as upper partials. Pitch estimation is offline throughout.

The direct displacement coefficient fell by a factor of 192.5. Its actual oscillating contribution relative to the filtered return fell from roughly 64–77% to 3–4% in the two complete models. This matters for how pressure shapes the pulse. Its coefficient alone does not explain the loss. Reducing only that term in the old model retained the fast attacks. Restoring only that term in the new model left most notes without a stable detected period. The new valve still closes, spending about 43–44% of sustain at zero opening compared with 34–38% before. The standard deviation of sustained normalized flow fell from about 0.11–0.12 to 0.024–0.025. Smaller pulses and slower growth explain why that closure is less audible.

## Listening checks

Both local files play trumpet, horn and tuba in that order. They use a single constant gain per note to match sustain RMS, with a short fade at the very end. No resampling, pitch correction, EQ or spectral selection.

- `Output/Flutter/Recorded.wav` pairs the original VST3 and Phase 6 at nearly identical measured frequencies. MIDI pairs are 60/68, 53/60 and 36/45. The different keys reduce the register-jump confound but also change the tubing.
- `Output/Flutter/Coupling.wav` pairs Phase 6 and the single-coefficient experiment at the same keys, 60, 50 and 36. Frequencies were 272.3/271.2, 147.8/148.0 and 73.0/73.1 Hz. These are isolated engine renders. The second sound is diagnostic and has no release envelope beyond the end fade.

## Next experiment

[High-speed measurements of vibrating lips](https://www.research.ed.ac.uk/en/publications/open-areas-of-vibrating-lips-in-trombone-playing/) relate the opening area to lip movement. [Boutin and colleagues](https://phys.unsw.edu.au/jw/reprints/ICSV-Boutin-final.pdf) also examine volume flow from the lips sweeping air and its phase relative to mouthpiece pressure. These trombone studies motivate a mechanism to test across brass. They do not validate the old model's exact buzz.

Keep the new bores and fixed valve paths. Check aperture area and volume-flow scaling against each inlet, then test a pressure-driven opening with compliant contact and a separate swept-volume term. Compare pressure, opening and flow phase during startup and sustain. Test each change alone across the original three pressures, sample rates, long notes and held-breath transitions. Reject any change that trades the buzz for register jumps. Keep the excitation free of target frequencies and both microphones broadband.

## Parameter study plan

For trumpet, horn and tuba, retain Phase 6 geometry, valve routing and register bands. Compare a stronger return coupling, opening, displacement and inlet loading at constant pressure. Screen all 93 keys against the measured Phase 6 modes. Reject register jumps and reversals, then repeat at three pressures and three sample rates and verify connected transitions. Keep the approved release checkpoint separate from exposing the parameters in the editor.

## 1.0.6 settings and validation

The isolated parameter sweep favoured a stronger response to the filtered pressure wave. The resting opening stays at 0.018, pressure displacement coefficient at 0.0004, opening limit at 0.24 and normalized inlet load at 0.018. Increasing displacement or reducing the gap globally led to missed modes. The following coupling coefficients replace the uniform 0.34 on the three valved presets. They are dimensionless. Each row uses the same value on every valve path in a register.

| Preset | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---:|---:|---:|---:|---:|---:|---:|
| B♭ trumpet | 0.880 | 0.385 | 0.385 | 0.940 | 0.940 | 0.455 | 0.455 |
| Horn in F | 0.420 | 0.380 | 0.340 | 0.650 | 0.990 | 0.990 | 0.990 |
| BB♭ tuba | 0.425 | 0.340 | 0.950 | 0.950 | 0.950 | 0.950 | 0.950 |

The first candidate used 0.99 for the horn's fifth band. Its soft attack at the longest mapped extension switched mode at 96 kHz. Reducing that entire band to 0.65 restored the ordering. All 837 isolated starts across 44.1, 48 and 96 kHz and CC11 48, 80 and 104 then rose in order. The 171 sustained transitions at 48 kHz finished within 5% of the original Phase 6 isolated frequencies.

In the medium-pressure Debug VST3, median onset changed from 50 to 40 ms for trumpet, 200 to 160 ms for horn and 140 to 50 ms for tuba. The horn's extra attack energy is concentrated in bands 5–8. Band 4 on horn and band 3 on tuba retain their earlier response for stability. This is a partial recovery of the attack texture. The physical pitch discrepancies in the original reconstruction remain. See the [new measurement columns](../docs/physmod-imp/valved-brass.csv) for each key. Local listening files in Output/Flutter alternate the first Phase 6 take with 1.0.6 at original levels.
