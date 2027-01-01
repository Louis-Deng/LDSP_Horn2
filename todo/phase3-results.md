# Phase 3 measurements · 1.5.0

The ten [C3 studies](instruments.md#phase-3) add 341 configurations. They bring the bank to 58 instruments with 1,914 mapped keys. The [source register](concert-source-archive.md) identifies the initial gaps. These are provisional physical reconstructions with inferred internal geometry, controls and player parameters. None has a complete specimen-matched impedance survey. Listening comparisons with the reference performances remain open.

## Passive comparison

The [three-rate sweep](../docs/physmod-imp/phase3-passive.csv) records all 341 configurations at 44.1, 48 and 96 kHz. With the player disconnected, inject a unit impulse into a matched inlet. From 250 ms of reflected pressure, calculate the magnitude of normalized impedance (1+R)/(1−R). The CSV gives the first three local maxima above 10 Hz and widths between the first bins below −3 dB on either side. The 0.5 Hz grid interpolates finite records and cannot resolve every narrow peak.

The table compares the lowest woodwind fingering and the open brass path with a separate transfer matrix calculation using the same estimated profiles. Subdivide tapers into slices up to 1 mm, propagate plane waves with lossless walls at 347.23 m/s and terminate with radiation resistance and a 0.61-radius reactive load. Omit closed pad volumes in this calculation. The waveguide includes the pad network and losses. The systematic difference calls for measured terminal loads and cavity volumes. Agreement alone cannot validate a specimen.

| ID | Concert MIDI | Path mm | Waveguide at 48 kHz, Hz | Transfer matrix, Hz |
| ---: | ---: | ---: | --- | --- |
| 49 | 45 | 1282 | 123.5, 241, 361 | 128, 247.5, 370.5 |
| 50 | 45 | 1342.5 | 119, 231.5, 340.5 | 123, 237, 348.5 |
| 51 | 52 | 582 | 162, 483.5, 796 | 168.5, 505.5, 833 |
| 52 | 54 | 516 | 185, 548, 895.5 | 193.5, 576, 939 |
| 53 | 45 | 850 | 108.5, 325.5, 538 | 114, 341, 565 |
| 54 | 30 | 2020 | 47, 140, 231 | 48.5, 144.5, 238 |
| 55 | 32 | 2921 | 57, 111, 159 | 58, 112, 160.5 |
| 56 | 61 | 535 | 288, 536, 791 | 296.5, 540, 801.5 |
| 57 | 46 | 2900 | 57, 108.5, 173 | 59, 110.5, 176 |
| 58 | 41 | 3800 | 45, 82, 132.5 | 46, 83.5, 134 |

## Hosted sweep

The Debug VST3 host selected each preset, saved state, changed preset, restored state and played each mapped key in ascending order. Use 48 kHz stereo, 256-frame blocks, velocity 102, CC11 80, 48 and 104, fixed factory pickups, dry waveguide, zero tuning and a 640 ms gate followed by 160 ms of release.

[Per-take measurements](../docs/physmod-imp/phase3-sweep.csv) list the first 0.001 crossing during the gate, sustain and normalized autocorrelation period over 440–600 ms on the stronger channel, offline deviation from A440 equal temperament, absolute peak and final 20 ms RMS. The nearest local passive peak is a comparison point only. Columns for longer trials apply to isolated direct voice starts with the same controls and a 1,440 ms gate, measured from 1,240–1,400 ms.

The last column lists key/CC11 pairs with estimates more than three semitones from nominal. This screen identifies potential period errors, transients and mode changes. It has no role in synthesis. Onset is the latest detected crossing and excludes blank cells.

| ID | Preset | MIDI | Unclassified at 48 / 80 / 104 | Onset ms | Review key/CC11 |
| ---: | --- | --- | --- | ---: | --- |
| 49 | Bass oboe | 45–77 | 0 / 0 / 0 | 47.8 | — |
| 50 | Heckelphone | 45–77 | 0 / 0 / 0 | 26.1 | — |
| 51 | C clarinet | 52–84 | 0 / 0 / 0 | 111.9 | — |
| 52 | D clarinet | 54–86 | 0 / 0 / 0 | 85.1 | — |
| 53 | A basset clarinet | 45–81 | 0 / 0 / 0 | 89.3 | — |
| 54 | Eb contra-alto clarinet | 30–63 | 0 / 0 / 0 | 14.8 | — |
| 55 | Bb bass sax | 32–64 | 0 / 0 / 0 | 16.4 | 35/48, 36/48, 40/48, 56/48, 57/48, 56/80, 57/80, 56/104, 57/104 |
| 56 | Eb sopranino sax | 61–93 | 0 / 0 / 0 | 229.3 | — |
| 57 | Bb tenor Wagner tuba | 35–70 | 0 / 0 / 0 | 331.4 | 47/104 |
| 58 | F bass Wagner tuba | 30–65 | 0 / 0 / 0 | 620.4 | — |

All 1,023 standard takes were finite and returned a period estimate. The largest absolute sample was 0.142671 and the quietest sustain was −68.90 dBFS. Of the 183 extended takes, only bass sax 40 at soft expression had no reliable estimate. A reported period can reflect an overtone or a subharmonic.

### Follow-up measurements

- Bass sax 56 and 57 show a strong third harmonic on the right pickup. At CC11 80 the right-channel peaks were 602 and 633 Hz while the left showed 201 and 211 Hz as the strongest components. The autocorrelation routine selected the higher peaks. A trial of alternative neck bands did not justify changing the player. The raw estimates remain in the CSV. At soft expression bass sax 35 and 36 showed dominant spectral peaks near 66 and 69 Hz despite implausibly high period estimates. Key 40 had competing components and remained unclassified in the longer soft take.
- Tenor Wagner tuba 47 at CC11 104 changed from a 40.9 Hz estimate to 122.2 Hz in the extended check. Compare the attack with the neighboring open tube before changing register support.
- At CC11 48, bass Wagner tuba 36 and 37 did not reach 0.001 before release. Their sustain levels rose from approximately −68 and −69 dBFS to −48 and −51 dBFS in the longer comparison. Both produced identifiable low modes. Check the physical response of extended rotor combinations against slow player attacks.

### Review files and regression checks

Local review files in `Output/Phase3` use each preset ID as the filename. The WAVs preserve original levels at 16-bit stereo. The MP4s pair the same CC11 80 sweep with actual held and released editor frames for each key. Decoded duration, frame count and audio correlation were checked. The editor now counts each additional valve circuit once when drawing the final port. The 7,118 mm extended F bass path fits between the inlet and bell markers.

The original 48 presets reproduced 1.4.0 byte for byte in 144 isolated trials across the lowest, example and highest keys at velocity 0.8, CC11 80, 36/64% relative pickups and zero tuning. The [earlier pitch and timbre test limitations](phase1-results.md#regression-checks) remain outside this verification.
