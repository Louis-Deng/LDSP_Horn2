# Specialist saxophones · Group C3

## Plans before DSP

### 3.07 · B♭ bass

Target [SELMER Super Action 80 Series II bass](https://www.selmer.fr/en-int/products/saxophone-basse-super-action-80-serie-ii), written B♭3–F♯6 sounding down 26 semitones, concert MIDI 32–64. The indexed [National Music Museum description](https://emuseum.nmmusd.org/objects/4719/bass-saxophone-bflat-low-pitch) of Buescher True Tone 130, serial 110366, gives an approximate sounding length of 2,921 mm and a 254 mm bell. The original page required JavaScript. The older instrument ended at written E♭6. Use its dimensions as a size prior only. Take 2,921 mm as a working unfolded tip-to-rim estimate, then calculate the effective length independently from the first passive peak. Do not add mouthpiece length to that estimate. The [JE mouthpiece options](https://www.je-refacing.de/bass-en) include 18–20 mm receiver bores. Use 19 mm, with a separately estimated crook entry. Expect slower starts than on the low-A baritone. Check the bell keys, crook inertia and octave handover.

### 3.08 · E♭ sopranino

Target [SELMER Super Action 80 Series II sopranino](https://www.selmer.fr/en/products/saxophone-sopranino-super-action-80-serie-ii), written B♭3–F♯6 sounding up three semitones, concert MIDI 61–93. The [2022 mouthpiece catalogue, p. 56](https://www.musikk-miljo.no/images/uploaded/produktkataloger/Henri%20SELMER%20Paris%202022.pdf#page=56) lists a 1.10 mm C* tip. This gap does not determine chamber volume. Estimate an equivalent short inlet, straight cone and modest terminal flare. Check short-junction merging, vent leakage and response in the high palm register against the [soprano D5 impedance example](https://www.phys.unsw.edu.au/music/saxophone/soprano/D5.html). Expect earlier attacks and higher resonances than on the soprano.

### Shared protocol

Use the [instrument workflow](instruments.md) and [clarinet procedure](clarinet.md) with 1.4.0 soprano and baritone as family controls. The [archive](concert-source-archive.md) supplies demonstrations. No matched passive curve, full drilling survey or calibrated recording was found. Both profiles are estimates. Preserve the physical radiation load. Compare the passive response with a separately discretized transfer calculation, then probe adjacent keys and paired registers at 44.1, 48 and 96 kHz. Use [the key scheme](https://www.wfg.woodwind.org/sax/sax_fing.html) to distinguish finger keys from inferred pad openings. Check the extra side F♯ with the palm keys. Audit three expression levels, register changes, releases and natural deviations against A440 offline.

## Physical reductions

The [station tables](../Source/Audio/Instruments/Saxophones.h) measure axial positions from the effective reed tip in mm. The inlet already incorporates the chamber and shank substitution. At ρ = 1.1769 kg/m³ and c = 347.23 m/s the [editor section table](../docs/physmod-imp/bores.csv) gives characteristic impedance for every reduction. In the solver each linear taper is subdivided at intervals below 30 mm before tone-hole insertion. The terminal aperture radiates at the rim.

| Parameter | Bass | Sopranino |
| --- | ---: | ---: |
| Equivalent inlet length × diameter, mm | 70 × 24 | 22 × 11.1 |
| First cylinder volume, cm³ | 31.67 | 2.13 |
| Inlet impedance, MPa·s/m³ | 0.903 | 4.223 |
| Transition position and entry diameter, mm | 106 and 15.5 | 36 and 7.6 |
| Neck and body octave positions, mm | 342 and 623 | 60 and 108 |
| Last opening position, mm | 2578 | 455 |
| Length and bell diameter, mm | 2921 and 254 | 535 and 62 |
| Estimated blade resonance, Hz | 1500 | 3750 |
| Broad response centres from low to palm, Hz | 54, 102, 155, 226, 325 | 305, 490, 820, 1290, 1820 |

Both blades use Q 0.65. The oblique bass neck and bow are unfolded without additional bend losses. Both models have 25 acoustic openings. The two speakers precede a high F♯ vent. Written D5 opens the body speaker with the same main stack as D4. A5 switches to the neck. The high F♯ side key vents the palm F configuration. The [chart](../docs/physmod-imp/fingerings.csv) describes inferred acoustic openings, with full and closed shunts as approximations to the unknown pad lifts and closed volumes.

## Passive comparison

[SpecialistSaxTest.cpp](../tests/SpecialistSaxTest.cpp) probes a matched inlet with the reed disconnected, using a 1/3-second impulse response and 1 Hz bins. Compare with independent transfer matrices calculated from the same unfolded taper endpoints at 1 mm midpoints. That calculation uses lossless sections, radiation resistance and a 0.61-radius end load, omitting closed cavities. The difference includes the effects of end-load choice, cavity loading, losses and discretization.

| Lowest fingering | Transfer peaks, Hz | 44.1 kHz | 48 kHz | 96 kHz |
| --- | --- | --- | --- | --- |
| B♭ bass | 58, 112, 160.5 | 57, 111, 159 | 57, 111, 159 | 57, 111, 159 |
| E♭ sopranino | 296.5, 540, 801.5 | 290, 531, 793 | 288, 536, 791 | 289, 533, 791 |

At 48 kHz, opening the bell key raised the first peak from 57 to 60 Hz and reduced its normalized height from 20.21 to 10.88 on bass. The corresponding sopranino transition was 288 to 304 Hz and 26.41 to 22.38. The ideal complete-cone length inferred from the bass first peak, c/(2f), is 3,046 mm. The difference of about 125 mm from the trial axial length includes the virtual apex and bell and inlet effects. It cannot establish the actual crook insertion or the museum's measurement plane. The sopranino body speaker and F♯ station are only 8 mm apart. Their small rate-dependent shifts warrant higher-resolution testing.

## Player and transition tests

The initial bass body-octave band allowed an overblown D5 and the highest palm key sometimes failed to settle. A lower body-octave response and stronger palm coupling produced consistent starts. The initial narrow sopranino crook and small upper vents left weak second peaks on the palm stack. A wider crook, revised vent geometry and stronger common palm response allowed upper-mode starts. The broad bands use no note-frequency input.

Before the final pressure adjustment, dry isolated [TimbreRender](../tests/TimbreRender.cpp) trials at 48 kHz used zero offset, velocity 0.8, relative 36/64% pickups, 640/160 ms gate/release and CC11 48, 80 and 104. Autocorrelation over 440–600 ms gave ascending periods expressed as frequencies for all 33 keys at each dynamic on both instruments. At CC11 80 bass ran from 56.8 to 334.8 Hz. Sopranino ran from 285.2 to 2009.6 Hz. Written C♯5 to D5 on sopranino produced a wide step from 560.9 to 666.7 Hz. The high F♯ landed near the second passive peak at 2064 Hz but well above the nominal label. Before drawing conclusions about the instrument, measure actual chamber volume, palm and side-key vents and the neck/body octave linkage. Both solvers produced finite, nonzero ascending and descending slurs at all three sample rates with 50 and 250 ms steps. Reference performances have not been auditioned.

See the [hosted and passive comparison](phase3-results.md) for the integrated bank.

## Final pressure adjustment

The initial sopranino closing-pressure parameter of 0.95 caused a small loss of output energy as CC11 rose from 80 to 105 on the example fingering. Increasing it to 1.15 restored the pressure response but weakened the soft attack at MIDI 68. At 1.13 across the instrument, the hosted sustain at MIDI 68 and CC11 48 measured −41.95 dBFS with a period estimate of 391.9 Hz. The sustain test checks both solvers. The bass sax retains its prior mechanical bands after a separate stereo spectral check identified third-harmonic dominance at one microphone.
