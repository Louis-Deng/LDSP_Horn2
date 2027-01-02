# Factory tuning and vent audit

The original bank results below are preserved. See the [expansion audit](expansion-tuning.md) for subsequent presets and the full paired sweep.

## Plan

Use the [clarinet study](clarinet.md) dry protocol at 48 kHz, 640 ms held and 160 ms off, velocity 102, expression 48, 80 and 104. Record the zero-offset bank before changing preset selection. Compare every playable note against the [physical chart](../docs/physmod-imp/fingerings.csv) and inspect the mounted openings separately. Estimate pitch only on the captured output. Preserve tube geometry, jet, reeds, lips and radiation.

| Presets | Inspection |
|---|---|
| Lissieu, Assisi, Haka | Check six main holes, half-hole and the two keyed feet. Retain historical references. |
| B♭ clarinet | Compare paired registers and the speaker. |
| B♭ soprano sax | Verify neck and body vents separately. |
| Oboe, English horn, bassoon | Check half holes, octave vents and bassoon whisper and flick openings. |
| Concert flute and piccolo | Check D and E♭ venting, unvented overblows and upper cross fingerings against the [flute study](flutes.md). |
| Franck tenor, Fiebig alto | Check slide and partial assignments. Retain historical tuning. |
| B♭ trumpet, F horn, BB♭ tuba | Check valves, extension loops and partials. |

For the ten players in the [Arabesque take](../docs/Arabesque.md), load one fixed offset per instrument. Check mapped MIDI while switching tuning, manually adjusting the knob, recalling a session and reselecting the preset. Expect an overall shift, with natural note-to-note intonation intact. Check for silent gates and unusually large deviations. No new instrument or bore reconstruction is planned.

## Soprano register follow-up

With the recorded +19-cent setting, the first body-vent note jumped from the second to the third mode at medium expression. The [soprano study](soprano.md) describes the measured body and neck vents and the passive impedance of paired fingerings. Keep those stations and the bore intact. Compare small changes to the shared octave-band reed damping across both vents, including at zero offset. Check for stable second-mode response across all three breath levels before accepting any change. Do not select a note-specific reed setting.

## Results

All 458 mapped configurations matched the chart for concert key, open and half-open pads, partial, slide position and valves. The mounted holes were ordered, inside the bore, with positive radii and chimney lengths. This checks implementation against the project chart. Estimated physical dimensions remain estimates. The five brass models have no woodwind tone holes.

The concert flute has no dedicated octave key. Its C♯ pad doubles as a register vent on D5 and E♭5. Compare [UNSW D5](https://www.phys.unsw.edu.au/music/flute/modernB/D5.html) and [D6](https://www.phys.unsw.edu.au/music/flute/modernB/D6.html). Other notes such as E5 overblow the lower fingering. Upper cross-fingerings use combinations of open holes. The reed register mask alone cannot identify flute vents. The editor now labels the C♯ vent. No new holes were added.

The ten modern defaults use the recorded mouthpiece offsets and 36/64 pickup positions. Original tuning sets the offset to zero, keeping the same pickups. Both positions are prepared before playback. The knob allows intermediate settings without losing the chart. Saved sessions retain their knob values. Historical presets keep zero offset. The recording's additional 0.30 dB damping made low English horn and bassoon notes jump an octave, so factory damping remains at zero. On soprano sax the shared octave reed damping changed from 0.9 to 1.1. No large register errors remained in 216 dry checks of MIDI 72–83 at 44.1, 48 and 96 kHz, three expression levels and both tuning positions (300-cent screening threshold).

## Reproduction

From the project root, with NumPy available, run the following in a shell. Both captures use the same current model. The zero column isolates the knob setting.

```sh
mkdir -p Builds/tuning
c++ -O3 -std=c++20 -I. tests/TimbreRender.cpp -o Builds/tuning/review
for cc in 48 80 104; do
    Builds/tuning/review "$cc" concert >"Builds/tuning/concert$cc.raw" 2>"Builds/tuning/concert$cc.csv"
    Builds/tuning/review "$cc" zero >"Builds/tuning/original$cc.raw" 2>"Builds/tuning/original$cc.csv"
done
python3 scripts/intonation_review.py Builds/tuning >docs/physmod-imp/intonation.csv
```

The [paired measurements](../docs/physmod-imp/intonation.csv) use normalized autocorrelation on the louder channel from 440 to 600 ms. Blank frequency means the estimator could not establish a strong period. Deviations use A4 = 440 Hz as an offline reference, including on historical instruments. The knob moves the inlet by a fixed amount for each resting configuration. The measured shift varies by fingering.

## Medium expression (CC11 80)

Absolute errors in cents compare the two tuning positions against equal temperament. Historical models retain their own references.

| Instrument | Knob (¢) | Keys | Median absolute zero | Median absolute preset | Worst preset | Over 40¢ |
|---|---:|---:|---:|---:|---:|---:|
| Lissieu flute | 0 | 25 | 77.2 | 77.2 | 148.6 | 21 |
| Assisi flute | 0 | 25 | 213.7 | 213.7 | 282.1 | 25 |
| Haka flute | 0 | 25 | 346.1 | 346.1 | 407.5 | 25 |
| Clarinet body | -16 | 33 | 18.6 | 32.6 | 78.4 | 11 |
| Soprano sax | 19 | 32 | 22.9 | 22.6 | 129.8 | 12 |
| Oboe cone | -8 | 32 | 35.8 | 37.8 | 113.6 | 14 |
| Franck tenor | 0 | 31 | 39.3 | 39.3 | 130.0 | 15 |
| Fiebig alto | 0 | 31 | 39.5 | 39.5 | 136.1 | 15 |
| Concert flute | -10 | 37 | 24.0 | 24.0 | 76.6 | 5 |
| Piccolo | -36.5 | 30 | 22.2 | 35.4 | 94.5 | 13 |
| English horn | -8 | 32 | 31.1 | 34.6 | 119.1 | 13 |
| Bassoon | -29 | 32 | 47.0 | 68.7 | 193.8 | 19 |
| Bb trumpet | 25 | 31 | 57.6 | 36.2 | 128.1 | 11 |
| Horn in F | -37 | 31 | 30.5 | 35.0 | 169.5 | 14 |
| BBb tuba | 18 | 31 | 42.5 | 37.5 | 249.2 | 13 |

At CC11 80, 125 of 321 modern notes exceed 40 cents from equal temperament. This is an individual reference comparison. Pairwise ensemble spread depends on the notes played together. The Arabesque offsets improve some ranges and worsen others, especially bassoon. At CC11 104 the two largest default errors were clarinet MIDI 82 (348.17 Hz, also unstable at zero) and bassoon MIDI 45 (187.48 Hz, compared with 111.90 Hz at zero). Spectral peaks confirmed both periods. Investigate those register transitions before claiming full-range tuning. No per-note corrections were applied.
