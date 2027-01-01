# Extended clarinets · C2

## Plans before DSP

Follow the [clarinet protocol](clarinet.md). Capture the existing B♭ in the 1.3.0 host for comparison. The [source register](concert-sources.md#phase-2) supplies catalogue pages, playing references and demos. No complete specimen drilling survey or matched impedance curves were located. Treat these as testable reconstructions. Keep A440 comparisons offline.

- **2.08 F basset horn**. [Selmer](https://www.selmer.fr/en-int/products/cor-de-basset) specifies 15.8 mm, two necks and written low C. Choose the B♭ mouthpiece with the corresponding neck. Model the four successive closures below E. Check written C3–C6 (concert 41–77), especially the lowest third and the paired twelfths.
- **2.09 E♭ alto clarinet**. [Selmer specifications](https://www.selmer.fr/cdn/shop/files/SELMER_TF_CLAR_Alto.pdf?v=13156561042122393337) give 17 mm, A442, adjustable neck and low E♭. Estimate the bent neck as a developed tube at neutral pull. Compare single extension and throat response against basset horn. Written E♭3–C6 gives concert 42–75.
- **2.10 B♭ contrabass clarinet**. [Selmer](https://www.selmer.fr/en/products/contrabass-clarinet) confirms low C. Use the 33.90 mm catalogue bore. Unfold the neck, upright body, return and bell at their centre lines. Compare two speaker locations and four extension keys. Expect slower starts at written C3–C6 (concert 22–58). Extend the dry run on low notes.

Use the B♭ equivalent inlet as the coordinate origin. Estimate main-hole positions from the reference body scale and diameters from bore ratios. Include the additional low-E vent station before the extension and leave the downstream bore connected. Estimate the end load using a flared bell. Compare passive peaks against an independent lossless transfer calculation and the playing response at three expression levels. Check both solvers and repeat transitions. Recover actual neck volumes, chimney centres, pad lifts and register linkages before claiming a specimen match.

## Assembled paths and estimates

[ExtendedClarinets.h](../Source/Audio/Instruments/ExtendedClarinets.h) gives the physical reductions. Dimensions below are mm. The reference B♭ stations already have the 12 mm substitution removed before scaling. Scale their radii and heights by the main bore divided by 14.5. Estimate the extension stations separately. Model the last two sections as linear transitions with four and eight slices respectively.

| Preset | Length | Effective inlet | Main station scale | Extra stations | Bell outlet |
| --- | ---: | --- | ---: | --- | ---: |
| F basset horn | 1045 | 77 × 14.8 | 1.335 | 758, 803, 852, 905 | 64 |
| E♭ alto | 1015 | 86 × 16.5 | 1.50 | 850 | 78 |
| B♭ contrabass | 3110 | 162 × 32.1 | 4.00 | 2260, 2395, 2538, 2690 | 164 |

The [bore table](../docs/physmod-imp/bores.csv) uses ρ = 1.1769 kg/m³ and c = 347.23 m/s. The [chart](../docs/physmod-imp/fingerings.csv) lists the speaker first, then the 23 Boehm openings, then the extension. On contrabass the final column of the mask represents the upstream neck vent at 395 mm. The automatic switch at written F♯5 is an estimate. Bends contribute developed length only. The independent calculation uses the [same method as the other clarinets](clarinet-family.md#comparison-with-a-second-calculation).

| Lowest fingering | First three transfer peaks, Hz | 48 kHz waveguide, Hz |
| --- | --- | --- |
| F basset horn | 91.5, 272.5, 451 | 87, 261.5, 431.5 |
| E♭ alto | 94, 281, 465 | 90.5, 270, 447.5 |
| B♭ contrabass | 30.5, 91.5, 151 | 29.5, 88.5, 146.5 |

The unloaded model again sits above the waveguide. Check the bell curves, register mechanism and cavity volumes before attributing this difference to a particular part. The blade estimates are 2,700, 1,900 and 860 Hz with Q 0.65. Broad response centres for the low, throat, lower clarion and upper clarion ranges are 154/210/455/530, 175/175/475/510 and 55/65/154/178 Hz. Change bands at written F4, B4 and E5. A single low setting initially overblew the lowest basset horn keys. Separating low and throat support reduced the time to cross 0.001 at MIDI 59 and velocity 16 from 535 to 136 ms at 48 kHz. No playing frequency is prescribed.

See the [hosted sweep and remaining uncertainties](phase2-results.md) for per-key results at all three expression levels.
