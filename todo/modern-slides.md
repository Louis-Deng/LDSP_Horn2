# Modern slide brass · Phase 1 studies

## Plans before reconstruction

Follow [instrument workflow](instruments.md), [clarinet comparison](clarinet.md) and [historical slide study](trombones.md). Use the [source register](concert-sources.md#phase-1) for specimen, chart and recording links. These are engineering reductions. No specimen-matched longitudinal scans are available here. Use 1.2.0 Franck and Fiebig as regression controls, Iowa tenor and bass recordings as external timbre leads, and Braden et al. Fig. 4 B/C for comparison with other large-bore instruments. The VSL contrabass and modern alto demo are listening references to obtain. No transposition of incoming concert MIDI. A440 is only an offline comparison. Air at 25 °C, speed 347.23 m/s.

1.03 **Tenor, B♭/F, MIDI 36–70.** Anchor Yamaha YSL-882 at 13.89 mm parallel slide and 220 mm bell. Expect a broader bell response than Franck and longer response on the low F wrap. Check the single trigger versus open slide.

1.04 **Bass, B♭/F/G♭/D, MIDI 35–70.** Anchor Yamaha YBL-835 at 14.3 mm slide and 241 mm bell. Trace two independent loops, including their combined route. Compare low B and C starts and all four stationary routes before testing rotor crossings. Expect softer resistance at the larger inlet.

1.15 **Alto, E♭, MIDI 45–75.** Choose Yamaha YSL-871 with 11.95/12.45 mm dual bore and 181.8 mm bell. Test the two moving legs on either side of the bore change against Fiebig. Expect faster upper attacks.

1.16 **Contrabass, F/B♭/D, MIDI 29–65.** Anchor Thein BvD at 14.9 mm slide and 270 mm bell. Test low response with both independent valves. The combined A♭ route and rotor order follow the Ole Miss chart as working assumptions. Verify available slide reach and measure long attacks separately.

Trace the cup to the bell in mm, including the post-insertion leadpipe once. Use stationary impedance and multi-rate checks before pressure-driven lip tests. Keep positions independent of playing analysis. Check slurs and repeated attacks, dry 48 kHz Debug VST3, blocks ≤256, velocity 102, CC11 48/80/104, 640 ms gate and 160 ms release. Use fixed microphones and zero tuning. Report unstable modes and uncertainties.

## Construction and uncertainty

[ModernSlides.h](../Source/Audio/Instruments/ModernSlides.h) contains the full ordered editor reductions. The measured anchors are the published slide and bell diameters above. Other dimensions below and in the source are estimates, including all axial lengths, bowls, ports, stocking clearances and branch diameters. The YSL-871 manufacturer's metric pair is used directly. Each fixed path includes a post-insertion leadpipe, two slide legs, return bow, receiver with ports, neck and expanding bell. The historical slide solver subdivides the mouthpiece and flares at the same resolution as Franck. There is no additional insertion, target-frequency drive, or pickup tuning. Nominal air impedance at the cup is ρc divided by the area of the rim opening, with ρ = 1.1769 kg/m³.

| Instrument | Cup depth × ID | Leg length per side | First-position total | First / second loop | Combined length before slide travel |
|---|---:|---:|---:|---:|---:|
| Tenor | 24 × 25.5 | 710 | 2780 | 930 / — | 3710 |
| Bass | 27 × 28 | 710 | 2790 | 930 / 725 | 4445 |
| Alto | 21 × 23.5 | 511 | 2060 | — | 2060 |
| Contrabass | 30 × 29.5 | 895 | 3720 | 1880 / 710 | 6310 |

Rotor masks 0, 1, 2, 3 select open, first, second or both branches. Branches extend the fixed receiver; each leg gains half the remaining travel. The hand displacement at position p is half the active fixed length times (2^((p−1)/12)−1). Reach limits for tenor and bass are estimated at 630 mm, alto 445 and contrabass 665. The playing chart uses ordinary positions in preference to triggers, with the bass F route for low C♯ and D. Treat these as provisional transcriptions and check against a player. Fixed branch sums preserve combination error. The contrabass can exceed 6000 mm during playing. Its editable resting geometry is only 3720 mm. Route changes use the voice crossfade; slide-only changes retain both traveling directions.

## Passive and transition tests

Run `c++ -std=c++20 -O3 tests/ModernSlidesTest.cpp -o /tmp/ModernSlidesTest && /tmp/ModernSlidesTest`. At 48 kHz the first-position normalized input impedance peaks from matched-source impulse reflectance were:

| Instrument | Waveguide Hz | Independent transfer Hz | Second peak magnitude / width (Hz), waveguide vs transfer |
|---|---|---|---|
| Tenor | 38, 111, 177, 241 | 38, 112, 179, 242 | 51.8 / 4 vs 70.3 / 3 |
| Bass | 38, 111, 176, 238 | 38, 112, 177, 240 | 60.2 / 4 vs 81.0 / 3 |
| Alto | 52, 149, 237, 318 | 53, 150, 239, 320 | 59.4 / 5 vs 88.3 / 4 |
| Contrabass | 29, 82, 130, 182 | 29, 83, 131, 183 | 54.9 / 4 vs 65.2 / 3 |

Both calculations share the estimated geometry. The transfer calculation uses an approximate frequency-dependent wall loss and an unflanged outlet with 0.61-radius correction. Widths are first half-power crossings on a coarse 1 Hz grid. Second peak heights disagree substantially, so the wall and outlet models still need experimental comparison. The first four waveguide frequencies varied by at most one grid bin across 44.1, 48 and 96 kHz. All 139 mapped paths passed the three-rate impulse energy and geometry checks. At 48 kHz the test checks live output, finite sample steps and release across a sequence with 500 ms and 50 ms note durations. This does not establish mode continuity by listening.

See the [hosted comparison and individual key measurements](phase1-results.md) for all three expression levels and remaining uncertainties.
