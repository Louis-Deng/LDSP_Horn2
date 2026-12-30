# Arabesque chamber test

Render the opening of Claude Debussy’s *Première Arabesque* twice in C. This arrangement draws on bars 1–12 and 17–18 of [Mutopia’s public-domain score](https://www.mutopiaproject.org/cgibin/piece-info.cgi?id=1777) and adds a short cadence. Each pass begins with two voices. The third joins for the answer. The second pass starts at 36.56 seconds and ends with the piccolo above the clarinet and bassoon.

The test uses all 15 instruments in 12 chapters. The lead has 170 notes, the inner voice 212 and the bass 62. The 444 gates end by 73.50 seconds. Allow the room to decay through 75.00 seconds. The separate [factory sweep](../todo/plan.md#hosted-capture) exercises every playable key.

## Listening guide

| Start (s) | Section | Lead | Inner | Bass |
|---:|---|---|---|---|
| 0.00 | Opening | Clarinet | — | Bassoon |
| 4.80 | Answer | Haka flute | Fiebig alto | Horn in F |
| 12.40 | Triplets | Lissieu flute | English horn | Franck tenor |
| 17.12 | Echo | Assisi flute | Clarinet | BB♭ tuba |
| 21.76 | Ascent | Oboe | Fiebig alto | Bassoon |
| 28.76 | Cadence | Concert flute | Clarinet | Horn in F |
| 36.56 | Opening | English horn | — | Bassoon |
| 41.36 | Answer | B♭ trumpet | Fiebig alto | Franck tenor |
| 48.96 | Triplets | Concert flute | Clarinet | Horn in F |
| 53.68 | Echo | Soprano sax | English horn | BB♭ tuba |
| 58.32 | Ascent | Haka flute | Fiebig alto | BB♭ tuba |
| 65.32 | Cadence | Piccolo | Clarinet | Bassoon |

## Rebuild the reference inputs

From the project root, run the [score generator](../scripts/arabesque.py) with Python 3. It uses only the standard library and the [factory chart](physmod-imp/fingerings.csv).

```sh
python3 scripts/arabesque.py "Output/Testing Output/EnsembleInputs"
```

Each phrase shares a tempo curve. Seed 1777 fixes small differences in note starts, releases and velocity between players. Longer notes have delayed vibrato. The expression taper, vibrato and pitch wheel curves repeat between builds. Keep the generator and checksums together when revising the score.

- Each row in `players.txt` gives factory ID, mouthpiece offset in cents and one-way damping in dB. Offsets follow the player across repeated phrases.
- Each row in `sections.txt` contains the first sample and the three preset IDs. Zero means that voice rests.
- Each row in `lane0.txt`, `lane1.txt` or `lane2.txt` gives onset, exclusive end, concert MIDI key, velocity, preset ID and instrument type. Times are integer samples at 48 kHz.
- The corresponding `cc0.txt`, `cc1.txt` and `cc2.txt` have one row every 480 samples. Send CC11 pressure, CC1 depth, CC14 rate and the 14-bit pitch wheel before simultaneous notes. Preserve note offsets.
- `Arabesque-15-Instruments-CC14.mid` is a format 1 MIDI file with a conductor and one named track per instrument. At 120 BPM and 24,000 ticks per quarter, each tick is one sample. Assign each track to its named preset on its own MIDI channel. Set the mouthpiece offset and damping from `players.txt` in each plugin. Microphones, reverb, tuning and mix settings are separate from the MIDI automation.

## Capture and verify

Load the actual Debug VST3 in three monophonic instances. Each plays a separate voice on its own local channel 1. At each chapter boundary apply the new presets and verify key mapping and instrument type. Use Waveguide. After loading each named preset, set **Specific damping** to 0.30 dB and apply the instrument’s offset from −0.9 to +1.1 cents. Leave Master at 0 dB and Mute off. Reselect **Chamber** microphone placement (36% and 64%) after each preset change. Use **Lecture** in Spatializer at 17% wet. Confirm that the displayed preset and key mapping still match the part after setting microphones, tuning and damping.

Process stereo blocks up to 256 samples, splitting at each 10 ms controller tick. Keep reverb tails running through rests. Measure both channels of each isolated voice before summing. Balance each microphone independently per section using RMS targets of 0.078, 0.036 and 0.046 for lead, inner and bass. Limit gains to 0.2–20 and interpolate for 40 ms at section changes. Mix 78% of each microphone with 22% of its partner to center the image. Give the inner and bass opposite 8% stereo offsets. Apply one overall trim of min(1.6, 0.82 / peak).

Show the live 720 × 850 lead editor above a 176-pixel strip with the three instruments and current keys, chapter, elapsed time, lead controls, pressure trace and stereo mix meters. Inspect the six woodwind contacts, teal acoustic vents, amber outlet, held keys and brass tubing. Capture every 1,920 samples for 1,875 frames at 25 fps. Encode H.264 yuv420p at CRF 16 with stereo AAC at 256 kb/s, the 12 chapters in `chapters.txt` and fast start.

Decode the MP4 and check timestamps, chapter names, 3,600,000 stereo samples, finite output below full scale and sustained energy in both channels at each gate. Check all MIDI notes and automation against the input data. Return `Debussy-Arabesque.mp4` and its matching MIDI. Keep only the latest verified take under `Output/Testing Output`. The capture host and machine-specific setup stay outside Git.

Run `python3 tests/test_arabesque.py` to check the generated files and section assignments without rendering video.

## SHA-256 reference

```text
3532673cbc033c391d26437b885d5cec9ee8babf5fc6a5ae91d0050b534289e2  Arabesque-15-Instruments-CC14.mid
2b77e8bac3525cf1477d122cf324cfb301b10b940036223fc61b4429e03997bb  cc0.txt
54b8985e4ba423bdf9b1ccf2a21357a09edcbd406cb4dbc74dbc0b29ced65fe4  cc1.txt
2f54fe4ea0d0acb75fdebc53fcfd3ba9461eea6c5f1acdeff35cd99a43803c34  cc2.txt
f4e1ff34da091e82186c4fdb15d1825616a7e508b33a9febde6475455f8bfe2c  chapters.txt
a901f8888f2abc4655a9738a92c561c8d0a1fe1df2bc69a88841e13fbe14aede  lane0.txt
bc6c775f46eec734bc885ce4e80d51d65af57d68b1c3b44cf25557a616804f48  lane1.txt
23dda49326e152d3439d091049e681452b1b52e32a8f143fa289ea6d30b635f3  lane2.txt
610c244b6df96ec8e3ec5cc932b4ee6dadcf92ada9f3bc94f0309e6ca7e92874  players.txt
bac427c84f6a4ea6e7a1b706521214a714e66df150a33360cc2a1d83e3a00341  sections.txt
```
