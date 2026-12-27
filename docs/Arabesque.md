# The Arabesque test

When the user asks to **render the Arabesque test**, make a chaptered screen recording of the current Horn2 Debug VST3 performing Claude Debussy’s *Arabesque No. 1* in the 16-instrument arrangement below. Return the MP4 and the matching multitrack MIDI. Use one monophonic plugin instance and change the factory preset at each phrase. Keep the same performance between revisions so the user can compare sound and fingering.

The reference is **83.68 seconds, 132 notes, 16 phrases, 6 overblown notes**. It uses the final 0.7.2 defaults and editor. Earlier runs include a 30-second piccolo excerpt and an ensemble video with CC76 and a shorter editor. The [465-note factory sweep](../todo/plan.md#hosted-capture) is a separate regression.

## Render in Horn2 Cloud

1. Use the current checkout. Record the commit and version. The 0.7.2 baseline is `17aa5a7`. A render alone needs no version change.
2. Run `bash /workspace/horn2-environment/arabesque/run.sh`. This builds the Linux Debug plugin and JUCE host, verifies the performance files, runs under Xvfb and encodes with FFmpeg. Allow access to local display sockets if the sandbox blocks Xvfb. A first JUCE build can take several minutes.
3. Use the new `take-*` directory printed by the runner. Check the validation report and inspect frames during normal fingering, overblow, brass and a phrase change. Return `Debussy-Arabesque.mp4` and `Arabesque-16-Instruments-CC14.mid`. Report any missed notes, incorrect presets or differences from the reference.

The capture kit lives outside Git. If missing, extract the companion Arabesque kit into the directory above on a configured Horn2 Cloud computer. The recovery recipe below also reconstructs the exact performance from the project’s fingering chart. Keep the factory sweep available independently.

For a fresh Horn2 Cloud workspace, the kit ZIP contains an `arabesque/` directory. Extract it under `/workspace/horn2-environment/` and use the command above. The build needs Horn2’s prepared Linux sysroot and pinned JUCE sources, CMake, Ninja, Python 3, Xvfb, FFmpeg with libx264 and ffprobe. The runner builds its own host in `arabesque/build/` and streams frames through a named pipe. It does not need previous takes or binaries from this conversation.

If the user asks only for the MIDI, supply the matching CC14 file or regenerate it with the recovery recipe. If the user specifies a shorter excerpt, one instrument or a different mapping, describe that variation in the result and keep the reference inputs intact.

## Listening and chapter guide

The melody follows the upper voice of measures 6–37 of [Mutopia’s public-domain edition](https://www.mutopiaproject.org/cgibin/piece-info.cgi?id=1777), transposed into C with octave placement for each playable range. Each chapter begins at the first attack. The last phrase includes the release tail through 83.68 s.

| Phrase | Start (s) | Factory ID | Instrument | Notes |
|---:|---:|---:|---|---:|
| 1 | 0.00 | 1 | Lissieu flute | 15 |
| 2 | 5.20 | 2 | Assisi flute | 14 |
| 3 | 9.68 | 4 | Clarinet body | 10 |
| 4 | 14.76 | 6 | Oboe cone | 12 |
| 5 | 19.92 | 11 | Piccolo | 9 |
| 6 | 25.32 | 10 | Concert flute | 9 |
| 7 | 33.56 | 5 | Soprano sax F4 | 8 |
| 8 | 38.84 | 12 | English horn | 10 |
| 9 | 43.92 | 13 | Bassoon | 11 |
| 10 | 48.92 | 16 | BBb tuba | 3 |
| 11 | 51.56 | 7 | Lab trumpet | 4 |
| 12 | 56.96 | 8 | Franck tenor | 4 |
| 13 | 62.44 | 9 | Fiebig alto | 5 |
| 14 | 68.80 | 15 | Horn in F | 4 |
| 15 | 73.56 | 14 | Bb trumpet | 11 |
| 16 | 77.96 | 3 | Haka flute | 3 |

Listen for the triplet handoff from Lissieu to Assisi, the shift into the high flute register, the change from bassoon and tuba to the natural trumpet, and the Haka ending. For the six overblows, send the lower fingering and let pressure produce the upper octave. The attack times in seconds and fingered MIDI keys are:

- Piccolo — 20.580 (84), 22.558 (88), 23.878 (88)
- Concert flute — 27.982 (77)
- Haka flute — 77.960 (74), 79.202 (72)

## Performance contract

Use one continuous schedule across all instruments, expressed in **48,000 Hz integer sample positions**. All note and control events use MIDI channel 1. Set the plugin’s three CC numbers to **11 / 1 / 14**. Use factory excitation, fingering and instrument type. Start from a fresh plugin with default microphones, Waveguide and dry output. Do not add accompaniment, gain normalization or external effects.

| Input | Exact use |
|---|---|
| `schedule.txt` | 132 rows of start sample, exclusive end sample, key, attack CC11, factory ID and body type (1 jet, 2 reed, 3 lip). |
| `controls.txt` | 8,368 rows of key, CC11 pressure, CC1 depth, CC14 rate and 14-bit pitch wheel. Row zero starts at sample zero. Send one row every 480 samples. The key is for the display. |
| `chapters.txt` | FFmetadata chapter boundaries in 1/48000 s units. The last chapter includes the release tail. |
| Multitrack MIDI | One conductor track with 16 markers plus 16 named tracks. Use one matching preset per track in a DAW. Track names alone do not switch Horn2 presets. |

In the host, load the built VST3 and create its actual editor. Process stereo blocks up to 256 samples. Split at video frames, controller updates and preset changes. At a change, set the **Bore preset** parameter before the attack, service JUCE messages, and verify **Fingering** and **Instrument type**. Send automation first, then any note-offs, then the attack CC11 immediately before note-on at velocity 0.8 (102/127). Preserve sample offsets. A full pass ends at sample 4,016,640.

- CC11 follows an arch over the phrase and smaller swells on notes. It spans 14–126 in this take. Flutes normally stay at or below 108. Six selected notes use 112–126 to cross the CC110 break.
- CC1 modulates vibrato depth and CC14 varies rate in the 3–8 Hz range. Pitch bend uses the native wheel centered at 8192. Use the frozen trajectories, including their returns to center.
- Keep the editor visible with the amber outlet aligned to the first open vent when one is active. From 0.7.4, orange disks mark open holes and hollow rings mark closed holes. The 0.7.2 and 0.7.3 recordings use the reverse convention. An orange bar marks a half-open hole in both versions. Brass shows the relevant partial, slide or valve information.
- Below the editor, the **host** adds 176 pixels containing the title, phrase counter, current MIDI key, overblow state, elapsed time, stereo meters, controller readouts and scrolling CC11 trace. The 0.7.2 editor is 720 × 732, giving **720 × 908** total. The 0.7.4 editor includes an 88-key MIDI range display below the CC controls and measures 720 × 822, giving **720 × 998** total. Check that the playable range follows the preset and held notes light orange. Measure the live bounds on later builds. The old 720 × 816 recording size would cut off the new display.
- Capture one RGB frame per 1,920 audio samples. Encode **2,092 frames at 25 fps** to H.264/yuv420p (CRF 16, veryfast), mux the directly rendered 48 kHz stereo audio as AAC at 256 kb/s, add all 16 chapters and enable fast start. Use a fresh output directory.

## Acceptance checks

Require 16 correct preset transitions, all 132 gates completed, finite samples throughout and nonzero sustained output in both channels from 60 ms after each attack to release. Decode the MP4 and verify the duration of both streams, frame count and chapter titles/times. In each channel of each note, check RMS above 0.000001 from sample 4,000 after attack to 500 before release, with global peak below full scale. Review the screen for clipping, missing digits and mismatched fingerings. A transient frame can lag a fingering change. Compare during sustain.

In the output directory, rerun `python3 ../verify.py` to check the MP4. The fixed input data defines reproducibility. Worker timing, UI paints, the plugin revision and encoder can change individual output samples or video bytes.

## Recovery without the saved inputs

The following Python 3 recipe rebuilds the score, automation, MIDI and chapter data. Save it as `score.py` in an empty directory outside the checkout, then run `python3 score.py /path/to/LDSP_Horn2`. It requires only the standard library and the [factory fingering chart](physmod-imp/fingerings.csv). Use the 0.7.2 chart if a later revision reorders the bank. The reference hashes below detect any performance drift.

If the external host is missing too, adapt a **copy** of the Linux JUCE factory capture host, following the performance contract above. Replace the uniform sweep schedule with these rows and remove the factory note-count assertion in the copy. Preserve the original sweep and run the musical test separately.

<details>
<summary>Exact input generator and checksums</summary>

```python
import csv, math, random, struct, sys
from pathlib import Path

chart = Path(sys.argv[1]) / "docs/physmod-imp/fingerings.csv"
bank = {}
with chart.open(encoding="utf-8", newline="") as f:
    for row in csv.DictReader(f):
        bank.setdefault(row["Preset"], set()).add(int(row["Concert MIDI"]))

# Factory ID and ordered key:duration pairs. Six units per quarter, 0 is a rest.
# Keys are already transposed and include lower fingerings for octave overblow.
phrases = [
    (1, "84:2 86:2 81:2 84:2 79:2 81:2 76:2 79:2 74:2 76:2 72:2 76:2 71:12 69:6 67:3 0:3"),
    (2, "84:2 86:2 81:2 84:2 79:2 81:2 76:2 79:2 74:2 76:2 72:2 76:2 71:12 69:6"),
    (4, "67:2 65:2 67:2 69:9 72:3 71:3 72:3 69:6 76:12 72:6"),
    (6, "71:2 69:2 71:2 72:9 76:3 74:3 76:3 72:6 81:12 78:2 81:2 78:2"),
    (11, "88:6 84:12 93:2 96:2 93:2 88:9 98:3 88:9 98:3"),
    (10, "88:9 86:3 88:3 86:6 88:3 77:12 88:12 86:12 84:12"),
    (5, "71:12 72:6 76:3 79:3 71:15 69:3 72:3 76:3"),
    (12, "67:15 65:3 69:3 72:3 64:12 0:2 65:2 69:2 72:2 76:2 74:2"),
    (13, "59:6 52:6 0:3 62:3 65:3 57:3 60:12 0:2 62:2 65:2 57:2 60:2 58:2"),
    (16, "40:6 50:12 46:6"),
    (7, "93:30 93:6 96:6 93:6"),
    (8, "50:30 50:6 53:6 50:6"),
    (9, "67:6 64:6 67:6 64:6 69:30"),
    (15, "53:6 55:6 57:6 57:24"),
    (14, "53:6 55:6 57:6 59:3 60:3 62:3 64:3 65:3 67:3 69:3 71:3"),
    (3, "74:12 72:12 72:24"),
]
rng = random.Random(710)
overblows = {987818, 1082793, 1146109, 1343128, 3742080, 3801707}
notes, starts = [], []
pos = 0
for index, (preset, melody) in enumerate(phrases):
    name = list(bank)[preset - 1]
    kind = 1 if preset in (1, 2, 3, 10, 11) else 2 if preset in (4, 5, 6, 12, 13) else 3
    left = pos
    starts.append((left, name))
    group = []
    pairs = melody.split()
    for j, pair in enumerate(pairs):
        key, d = map(int, pair.split(":"))
        last = j == len(pairs) - 1
        length = round(d * 480000 / (94 + 4 * math.sin(index)) * (1.12 if last else 1))
        if key:
            assert key in bank[name]
            end = pos + length - (3600 if last else 320)
            group.append((pos, end, key, preset, kind, rng.uniform(0, 6)))
        pos += length
    pos = round((pos + 3600) / 1920) * 1920
    notes.extend(row + (left, pos) for row in group)

total = 4016640
assert len(notes) == 132 and notes[-1][1] + 24000 <= total

def controls(note, time):
    start, end, key, _, kind, seed, left, right = note
    x = max(0, min(1, (time - start) / (end - start)))
    u = max(0, min(1, (time - left) / (right - left)))
    pi, sin = math.pi, math.sin
    arc, swell = sin(pi * u), sin(pi * x)
    cc = round(24 + 52*arc + 21*swell + 10*sin(4*pi*u + seed) + 7*sin(8*pi*u))
    cc = max(12, min(108 if kind == 1 else 126, cc))
    if start in overblows:
        cc = round(112 + 14*swell)
    depth = round(6 + swell*(24 + 36*arc + 14*sin(seed)))
    rate = round(55 + 23*sin(6*u + seed) + 13*swell)
    wheel = 8192 + round(2400*sin(2*pi*x + seed)*swell)
    return key, cc, depth, rate, wheel

def write(name, rows):
    Path(name).write_bytes(("\n".join(rows) + "\n").encode())

schedule = []
for note in notes:
    start, end, key, preset, kind = note[:5]
    schedule.append(f"{start} {end} {key} {controls(note, start)[1]} {preset} {kind}")
write("schedule.txt", schedule)
automation = []
for time in range(0, total, 480):
    current = next(n for n in reversed(notes) if n[0] <= time)
    automation.append(controls(current, time))
write("controls.txt", [" ".join(map(str, row)) for row in automation])

def varlen(value):
    result = [value & 127]
    while value > 127:
        value >>= 7
        result.insert(0, (value & 127) | 128)
    return bytes(result)

def track(events):
    data = bytearray()
    previous = 0
    for time, msg in sorted(events, key=lambda event: event[0]):
        data.extend(varlen(time - previous) + msg)
        previous = time
    data.extend(varlen(total - previous) + bytes.fromhex("ff2f00"))
    return b"MTrk" + struct.pack(">I", len(data)) + data

def label(kind, text):
    data = text.encode()
    return bytes([255, kind]) + varlen(len(data)) + data

chapters = [";FFMETADATA1", "title=Debussy - Arabesque No. 1 | 16 wind instruments"]
conductor = [(0, bytes.fromhex("ff510307a120"))]
tracks = []
for index, (left, name) in enumerate(starts):
    right = starts[index+1][0] if index+1 < len(starts) else total
    chapters.extend(["[CHAPTER]", "TIMEBASE=1/48000", f"START={left}", f"END={right}", f"title={name}"])
    conductor.append((left, label(6, name)))
    events, last = [(0, label(3, name))], {}
    for time in range(left, right, 480):
        _, cc, depth, rate, wheel = automation[time // 480]
        for msg in [(176,11,cc), (176,1,depth), (176,14,rate), (224,wheel%128,wheel//128)]:
            tag = msg[1] if msg[0] == 176 else 128
            if tag == 11 or last.get(tag) != msg:
                events.append((time, bytes(msg)))
            last[tag] = msg
    for note in notes:
        start, end, key = note[:3]
        if left <= start < right:
            events.append((start, bytes([176, 11, controls(note, start)[1]])))
            events.append((start, bytes([144, key, 102])))
            events.append((end, bytes([128, key, 0])))
    tracks.append(track(events))
write("chapters.txt", chapters)
header = b"MThd" + struct.pack(">IHHH", 6, 1, 17, 24000)
Path("Arabesque-16-Instruments-CC14.mid").write_bytes(header + track(conductor) + b"".join(tracks))

```

SHA-256 for the frozen files

```text
1e37c9eef007f80734d87671700b2dc5a17d94da7c3e3ac3cc2892d3db86abbf  schedule.txt
0b9e3774942610b7326ad5c2d600339824c596b50a7aaa14491dd35eb0a84fbe  controls.txt
fd03b2fc56dae4461bee2d4d3e29f357bd23f13bd0dd9264a90c7fa52e55a601  chapters.txt
6a9ff0fbe404f3b15c456ee46030477f4466e1c2765907f4967089f433b5f52b  Arabesque-16-Instruments-CC14.mid
```

</details>
