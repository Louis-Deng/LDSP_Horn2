# Phase 2 · Double reeds

## Instrument plans

- **Oboe in C, concert MIDI 58–89.** Use the [De Prins museum survey](https://museumvleeshuis.be/sites/vleeshuis/files/De%20Prins%20oboe%20AV.2011.022.001_0.pdf) for joint diameters and body lengths. Reconcile the reed seat before adding an estimated staple and bell flare. Check half-hole C♯5–E♭5, the two octave vents and forked F against the [oboe mechanism](https://www.wfg.woodwind.org/oboe/ob_fing.html). Expect a fuller low range and distinct register changes.
- **English horn in F, concert MIDI 52–83.** Use the [Triebert survey](https://museumvleeshuis.be/sites/vleeshuis/files/Triebert%20English%20horn%20AV.2000.001.072_0.pdf) for a separate profile. Trace the reed, bocal and bulb bell. Compare its passive response with the bulb removed, then check the same written register changes transposed down a fifth. Listen for weaker high-frequency radiation.
- **Bassoon in C, concert MIDI 34–65.** Use [Rachor’s Heckel1-Murry data](https://davidrachor.com/wp-content/uploads/2025/03/HeckelJA-Comparison-Bassoon-Data-Spreadsheets-v2.pdf) to unfold the wing, two boot bores, return, long joint and bell. Preserve long oblique chimneys. Test whisper, half-hole and [flick-key behavior](https://michaelburnsbassoon.com/wp-content/uploads/2022/10/Bassoon-Fingering-Issues-by-Michael-Burns.pdf). Check slow starts and stability on both sides of the tenor break.

Use the 1.0.1 dry Debug VST3 as the baseline. Compare stationary passive peaks before adapting a shared two-blade flow law informed by [Almeida et al.](https://arxiv.org/abs/physics/0607011). Check the full range and three breath levels before moving keys. Apply the [instrument workflow](instruments.md) to all three. All layouts are composite estimates, with A440 used for offline reporting only.

## Implemented geometry and controls

The [bore table](../docs/physmod-imp/bores.csv) gives the editor sections, in mm. [AcousticGeometry.h](../Source/Audio/Bore/AcousticGeometry.h) subdivides the tapers for the solver. The model uses 347.23 m/s and 1.1769 kg/m³ throughout. Each equivalent reed chamber represents a compliant inlet. Its diameter, the effective register openings, the bell contours and key linkages are estimates. Axial coordinates in [DoubleReed.h](../Source/Audio/Instruments/DoubleReed.h) start at the reed tip. The [chart](../docs/physmod-imp/fingerings.csv) lists attack states for 19 main openings and three register openings per instrument. The first open main hole determines the outlet marker. All branches remain connected.

| Instrument | Path | Equivalent inlet length × ID | Inlet impedance, MPa s/m³ |
| --- | ---: | ---: | ---: |
| Oboe | 612 mm | 24 × 4.1 mm | 30.95 |
| English horn | 898 mm | 28 × 4.4 mm | 26.88 |
| Bassoon | 2440 mm | 28 × 7.45 mm | 9.37 |

- **Oboe.** The survey gives a 559.1 mm body, 16.4 mm reed well, 4.5 mm minimum bore and 10.3/10.5 and 17.8/18 mm joint interfaces. Round the exposed joints to 212 and 235 mm. Add a 95 mm flare and 70 mm reed assembly, including the 46 mm staple. The instrument's historical tuning is unknown. Loading a saved factory preset clears the former 19 mm inlet trim. Edited cylinders retain their saved geometry.
- **English horn.** The survey gives a 791 mm body with a 24.1 mm well, 5.5 mm minimum bore, 12/12.1 and 18/18.1 mm interfaces and a 56 mm test reed. It reports approximately A435 with that setup. The model adds an estimated 75 mm bocal. The last 68 mm expands to 47 mm and contracts to a 23 mm exit. Both oboe-family models use a half-hole at written C♯5–E♭5, then the first octave vent through G♯5 and the second from A5. Higher fingerings are reduced approximations.
- **Bassoon.** The 55 mm reed and 295 mm bocal are estimates. Subtract the receiver and tenon overlaps, round the exposed lengths, then traverse 482 mm of wing, 328 mm down the boot, 45 mm around the bend, 325 mm back up, 612 mm of long joint and 298 mm of bell. The joint ends and selected chimney depths follow Heckel1-Murry. The folded path is unfolded for propagation and microphone distances. A single equivalent flick opening serves A3–D4. It starts open and closes after 50 ms with 6 ms of travel. The whisper vent is closed for low notes and the half-hole group F♯3–G♯3. This simplifies the real thumb-key mechanism.

The two-blade approximation retains a nonlinear pressure drop in the reed passage. The loaded aperture responds directly to the returning pressure with soft lip support. Four shared embouchure settings per instrument span the two bore registers. They are empirical and operate without a key frequency, detected pitch or selected microphone partial.

## Passive checks

At the lowest fingering the first peak varied by at most 0.2 Hz across 44.1, 48 and 96 kHz. The 48 kHz matched-source probes below use a small impulse. The peak magnitudes are normalized by inlet impedance. The register comparison holds the main fingering fixed.

| Instrument | Lowest peak | First peak magnitude, vent closed → open | Second peak Hz, vent closed → open |
| --- | ---: | ---: | ---: |
| Oboe | 248.5 Hz | 8.4 → 2.5 | 659.6 → 681.4 |
| English horn | 168.9 Hz | 6.9 → 1.7 | 443.7 → 481.6 |
| Bassoon | 58.7 Hz | 10.6 → 2.6 | 233.0 → 240.2 |

Closing the next downstream pad in the oboe F fingering reduced the first peak from 351.6 to 346.9 Hz. The fork was a diagnostic variation. Replacing the English horn bulb with a straight exit of 24 mm ID reduced the lowest peak from 168.9 to 165.0 Hz. Halving the bassoon chimney depths raised the first peak on concert G♯2 from 104.1 to 106.2 Hz. These perturbations check the model's behavior. Independent measurements of full impedance spectra are still needed.

## Debug VST3 comparison

The baseline is 1.0.1 at `b875063`. The revised build keeps the same version number for this local test. Both used Waveguide, 48 kHz stereo, blocks up to 256, velocity 102, zero detune, no reverb and the default stereo microphones. Each note plays for 640 ms followed by 160 ms of release. The videos alternate the same concert key before and after at CC11 80. The other audio sweeps use 48 and 104. The period estimate uses 440–600 ms of the louder channel. Onset is the first 10 ms window reaching 10% of sustained power.

| Instrument | Median absolute cents at 80, before → after | After at 48 / 104 | Median centroid Hz at 80, before → after | Largest offset at 80 |
| --- | ---: | ---: | ---: | --- |
| Oboe | 122.0 → 35.8 | 34.3 / 36.6 | 1844 → 1286 | B♭3 +120.5 cents |
| English horn | 131.1 → 31.0 | 30.2 / 31.9 | 1210 → 891 | F♯5 +135.2 cents |
| Bassoon | 655.0 → 48.6 | 46.4 / 50.1 | 803 → 440 | F♯3 +155.0 cents |

All nine revised sweeps rose in sequence, with 288 classified sustained periods. The lower spectral centroids suggest darker tone. Median levels at CC11 80 also rose about 2–4 dB, which can influence preference. Listen to the low oboe, the English horn high-register change and the bassoon half-hole break. The remaining large deviations need physical cross-checks against the corresponding instruments. The soft oboe F4 attack fell from 420 to 110 ms after a shared middle-register adjustment. Soft bassoon B1 still takes about 260 ms.

The local `Output/DoubleReeds.html` embeds all three comparisons. Select a concert note to audition a pair. Each instrument's output directory also contains videos, stereo WAVs, a pitch table and all expression measurements. The video shows the actual plugin view with an offline measurement strip. The listening page was checked in WebKit. Perceptual realism still needs listening review.

[DoubleReedTest](../tests/DoubleReedTest.cpp) checks dimensions, vent states, wave continuity, edited bores and both solvers at 44.1/48/96 kHz. Slurs test continuity and finite output. Register tests check label independence. Restoring 1.0.1 factory sessions and saving again preserved the three maps and corrected the old oboe trim. The unrelated custom flute impulse-centroid assertion in PlayingBoreTest still fails and remains unchanged.
