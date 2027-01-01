# Specialist clarinets · C3

## Plans before DSP

Use the [B♭ study](clarinet.md) for reference planes and the [earlier French-system reconstructions](clarinet-family.md) as regression controls. The [archive](concert-source-archive.md) identifies the available recordings and historical leads. No matched instrument impedance trace or complete modern drilling survey was located for these four bodies. Compare each passive profile against an independent transfer calculation, then test standing-wave selection and repeated attacks. Keep the full radiating bore at every fingering. Use A440 only for offline labels.

### 3.03 · C clarinet

Select a [Schwenk & Seggelke French instrument](https://seggelke-klarinetten.de/en/instruments/schwenk-seggelke/french-clarinets/) with the [14 mm barrel](https://seggelke-klarinetten.de/en/instruments/accessories/barrels/) and [C 96.5 bell](https://seggelke-klarinetten.de/en/instruments/accessories/bells/). Assume a 52 mm barrel and full 17.2 mm mouthpiece tenon insertion, leaving 34.8 mm straight. The museum composite is a different, narrower instrument. Expect higher throat response than the B♭ body. Check paired twelfths, particularly the speaker's effect on low E and clarion B. Written E3–C6 sounds MIDI 52–84.

### 3.04 · D clarinet

Use the same maker's modern French D with a 13.2 mm M barrel and D 88.5 bell. The 41 mm barrel leaves 26 mm after a 15 mm mouthpiece tenon. Retain the historical 500 mm joint survey as context only. The modern maker lists separate D and E♭ options. A recording of a D part may use a different instrument. Written E3–C6 sounds F♯3–D6 (54–86). Expect closer chimney spacing than on the C. Probe the high clarion with increased junction resolution.

### 3.05 · A basset clarinet

Use the [Seggelke French extension](https://seggelke-klarinetten.de/en/schwenk-seggelke/basset-clarinets/) with doubled little-finger controls for E♭ and D and thumb controls for C♯ and C. Choose the normal A bell and a cylindrical 14.7 mm barrel reduction of 65 − 17.2 = 47.8 mm. Compare successive closures and extra downstream load against the short A. Written C3–C6 sounds A2–A5 (45–81). [Buffet's low C instrument](https://www.buffetcrampon.com/en-eu/products/basset-clarinet-17-6-bc1223-2-0) corroborates the range.

### 3.06 · E♭ contra-alto clarinet

Use [Selmer Paris model 26, catalogue p. 43](https://www.musikk-miljo.no/images/uploaded/produktkataloger/Henri%20SELMER%20Paris%202022.pdf#page=43) with 24.30 mm bore and low E♭. [Howarth](https://www.howarthlondon.com/product/contra-alto-clarinet-eb-to-low-eb/) describes an automatic register mechanism. Keep the owner-measured Buffet 23.6 mm survey separate. Develop the adjustable neck and bell return along their centre lines, estimate dual speaker locations and check which low modes weaken as the speaker switches. Expect slower energy growth than on bass. Written E♭3–C6 sounds G♭1–E♭4 (30–63).

## Scope and measurement protocol

All lengths are mm from the equivalent mouthpiece inlet. The first section substitutes the chamber and shank once. The outlet load supplies radiation. Bell model numbers identify the chosen profiles, while internal flare lengths are estimates. Reconstruct the joint and tone-hole lattices from the relative pattern of [Debut, Kergomard and Laloë, Table 3](https://arxiv.org/pdf/physics/0309051#page=22), assigning separate station, radius and chimney estimates to each body. Use the [Boehm chart](https://www.wfg.woodwind.org/clarinet/cl_fing.html) and inferred linkage already in the bank. Test all strokes at 44.1, 48 and 96 kHz with both solvers. For dry recordings use velocity 102, CC11 48/80/104, fixed pickups, zero tuning, 640 ms gate and 160 ms release. Review slow starts separately.


## Built paths and checks

| Body | Developed mm | Blade resonance Hz | Low and throat response Hz | Lower and upper clarion response Hz |
| --- | ---: | ---: | --- | --- |
| C | 582 | 2850 | 288 | 805 / 903 |
| D | 516 | 3110 | 323 | 882 / 1000 |
| A basset | 850 | 2700 | 181 / 246 | 568 / 746 |
| E♭ contra-alto | 2020 | 1220 | 78 / 100 | 218 / 238 |

Blade Q is 0.65. Use shared settings for written ranges below F4, F4–B♭4, B4–E♭5 and E5 upward. Upper notes repeat the main pads a twelfth below with a speaker. [SpecialistClarinets.h](../Source/Audio/Instruments/SpecialistClarinets.h) gives the tapered profiles and drilling estimates. The A extension opens its four downstream holes in sequence. For the contra-alto, the integrated 298 mm neck reduction is 60 mm longer than the first trial. This corrected a reversal at the break. The mask's last bit is the upstream speaker, following the extra low E♭ key. The speaker changes at concert 55.

[The family test](../tests/SpecialistClarinetsTest.cpp) compares paired twelfths and runs bidirectional slurs under both solvers. The [three-rate measurements](../docs/physmod-imp/phase3-passive.csv) and [hosted results](phase3-results.md) include every key. The unloaded calculation gives higher first modes on all four bodies. Check closed cavity volumes and the assumed bell flare against a specimen before assigning a cause.
