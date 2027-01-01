# Phase 2 clarinet reconstructions

## Plans before DSP

Use the [B♭ clarinet study](clarinet.md) as baseline and [source register](concert-sources.md#phase-2) for instrument-specific measurements, playing charts, and listening references. Reference pitch is A440 for offline comparisons only. Acoustic origin is an equivalent-volume cylinder inlet. Its length already includes the shank substitution. No further 12 mm subtraction is due. Dimensions are mm, hole sizes are radii and everything except identified anchors is an estimate. Do not infer a physical drilling solely from fingering appearance.

### 2.02 · A clarinet

Use the Selmer Recital 14.35 bore and a separate barrel, joint discontinuity and narrow bell transition. The [Recital catalog, p. 36](https://www.musikk-miljo.no/images/uploaded/produktkataloger/Henri%20SELMER%20Paris%202022.pdf#page=36) lists a shared B♭/A bore. Keep the historical Giboreau's joint lengths separate. Model a modern closed-hole Boehm equivalent, estimating discrete stations and chimneys from the B♭ pattern. Written E3–C6 sounds C♯3–A5, MIDI 49–81. Compare speaker opening at unchanged pads and inspect the throat transition. Expect lower response at comparable pressure.

### 2.03 · E♭ soprano clarinet

Use the [Selmer 13.5 bore, p. 32](https://www.musikk-miljo.no/images/uploaded/produktkataloger/Henri%20SELMER%20Paris%202022.pdf#page=32) with a shorter inlet and compressed mechanism. Written E3–C6 sounds G3–E♭6, MIDI 55–87. Check high-mode stability at increased rate. The [Vienna geometry investigation, pp. 55 and 77](https://datasets.mdw.ac.at/media/content_files/a22c8fad-6e0f-4335-a1e2-3d02b9482b93.pdf#page=77) reports substantial variation in lower-joint holes even within one system. Only indexed excerpts accessible. Do not insert a German drilling table into a French mechanism. Expect brighter response and faster attacks. Compare recorded Iowa E♭ notes where available.

### 2.04 · B♭ bass clarinet to written C

Use [Privilège 23.5 upper and 23.4 lower, p. 41](https://www.musikk-miljo.no/images/uploaded/produktkataloger/Henri%20SELMER%20Paris%202022.pdf#page=41) with separate neck, extended lower branch and upturned bell. Start with the [low C player layouts](https://backunmusical.com/blogs/articles/backun-bass-clarinet-fingerings). Verify which mechanical variants share the same acoustic closures. Map written C3–C6 to B♭1–B♭4, MIDI 34–70. Four extra drillings allow low C through E♭. Use the [documented automatic register handover, pp. 25–26](https://digital.library.unt.edu/ark%3A/67531/metadc804824/m2/1/high_res_d/dissertation.pdf#page=26). The body vent opens from written B4 through E♭5 and the neck vent opens at E5. Test slower starts and both sides of concert MIDI 61–62. The historic A bass impedance study cannot establish this instrument's vent locations.

For all three derive upper notes from unchanged lower pad states plus the speaker. Preserve sounding deviations. Probe transfers at 44.1/48/96 kHz with and without vent then test broad mechanical bands, CC11 48/80/104, repeated starts, held-breath slurs and release. Compare 48 kHz dry, fixed pickup, zero detune, velocity 102, 640 ms on, 160 ms off. Keep the full bell and all downstream shunts active.

## Built paths

[ClarinetFamily.h](../Source/Audio/Instruments/ClarinetFamily.h) stores each joint and drilling independently. Mean diameters in the editor correspond to linear endpoint tapers in the solver. At 25 °C, ρ = 1.1769 kg/m³ and c = 347.23 m/s, the nominal inlet impedance is ρc divided by inlet area. End radiation is applied at the last radius. There is no additional end correction in the body length.

| Preset | Assembled length | Inlet equivalent length × ID | Inlet MPa·s/m³ | Bell ID | Speaker stations | Broad reed centres, Hz |
| --- | ---: | ---: | ---: | ---: | --- | --- |
| A | 691 | 79 × 14.7 | 2.41 | 59.45 | 149 | 246 / 670 |
| E♭ | 487 | 58 × 13.6 | 2.81 | 50.5 | 104 | 348 / 950 |
| Bass | 1627 | 103 × 22.6 | 1.02 | 119.4 | 315 body, 219 neck | 105, 135 / 365 |

Reuse the measured B♭ instrument's inferred pad connectivity for 23 main holes. Bit zero drives the body speaker. On bass the four new vent stations at 1153, 1228, 1305 and 1392 are bits 24–27. Rising from low C opens the downstream vent first, then the next vent upstream until all four are open at written E. Bit 28 selects the neck speaker. The paired twelfth uses identical main pad states. Curved paths are unfolded along the centreline. Bend losses, exact pad cavities and automatic linkage delays remain unresolved.

## Passive checks

[ClarinetFamilyTest.cpp](../tests/ClarinetFamilyTest.cpp) verifies vent dimensions, extension closure order, paired twelfths and dry slurs. Inject a 0.001 matched-source impulse and transform 250 ms of return to normalized impedance (1+R)/(1−R), sampled in 1 Hz bins. Each cell below lists the first three numerical peaks in Hz with normalized heights in parentheses at 48 kHz. The small pulse reduces contamination from the nonlinear speaker. These are predictions, not measured impedance from the physical specimens.

| Body | MIDI | 44.1 kHz | 48 kHz | 96 kHz |
| --- | ---: | --- | --- | --- |
| A | 49 | 135, 405, 670 | 135 (45.9), 405 (22.9), 670 (15.2) | 135, 404, 669 |
| A | 68 | 189, 411, 671 | 189 (6.0), 411 (22.6), 671 (13.9) | 188, 410, 670 |
| E♭ | 55 | 194, 574, 940 | 193 (46.2), 573 (24.4), 939 (14.9) | 193, 573, 939 |
| E♭ | 74 | 254, 581, 940 | 254 (7.6), 580 (24.3), 940 (14.1) | 254, 580, 940 |
| Bass | 34 | 58, 173, 283 | 58 (53.3), 173 (25.7), 283 (19.1) | 58, 173, 283 |
| Bass | 38 | 72, 215, 356 | 72 (32.4), 215 (21.7), 356 (17.8) | 72, 215, 356 |
| Bass | 57 | 99, 217, 357 | 99 (4.3), 217 (21.6), 357 (14.7) | 99, 217, 357 |
| Bass | 61 | 122, 281, 473 | 122 (7.0), 281 (23.5), 473 (14.2) | 122, 281, 473 |
| Bass | 62 | 131, 301, 496 | 131 (5.8), 302 (21.4), 496 (14.4) | 131, 301, 496 |

## Comparison with a second calculation

A separate transfer matrix with straight cylindrical sections and ≤1 mm taper slices gave the following lowest-fingering peaks in Hz. The wall model is lossless, the output includes resistance and a 0.61-radius reactive end load, and closed side cavities are omitted. See the [full three-rate probe](../docs/physmod-imp/phase2-passive.csv).

| Preset | Independent model | 48 kHz waveguide |
| --- | --- | --- |
| A | 141, 423.5, 700.5 | 135, 404.5, 669.5 |
| E♭ | 201.5, 601.5, 984.5 | 193, 573, 939 |
| B♭ bass | 60.5, 180, 294.5 | 58, 173, 283 |

The higher peaks of the unloaded calculation suggest checking the closed pad volumes and radiation models against a real body. The bass player uses a relaxed 105 Hz response below written F4 to avoid overblowing the extension and a firmer 135 Hz throat band to support soft attacks. At written E5 the register mechanism changes from body to neck speaker. Blade estimates for A, E♭ and B♭ bass are 2,700, 3,300 and 1,450 Hz, all at Q 0.65.

See the [hosted sweep and remaining uncertainties](phase2-results.md) for per-key results at all three expression levels.
