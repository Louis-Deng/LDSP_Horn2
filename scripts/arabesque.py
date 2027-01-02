"""Build the local Horn2 ensemble score, automation, chapters and matching MIDI.

    python3 scripts/arabesque.py Builds/tests/EnsembleInputs

Debussy, Première Arabesque, Durand et Fils (1904), public domain.
https://www.mutopiaproject.org/cgibin/piece-info.cgi?id=1777
The two passes use bars 1–12 and 17–18 in D major with a short closing cadence.
The source motifs use C major before transposition. Each bar has 24 units (six per quarter).
"""
import csv
import math
import random
import struct
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

RATE = 48_000
TOTAL = 75 * RATE
RELEASE = TOTAL - 72_000
FRAME = RATE // 25
STEP = RATE // 100

# Each section lists lead, inner part and bass. Each line is a sequence of
# (MIDI key, duration) pairs. Zero indicates a rest. Ties span the bar line.
OPENING = (
    [(k, 2) for k in (57, 60, 65, 69, 72, 74, 76, 71, 67, 64, 59, 55,
                       53, 57, 62, 65, 69, 71, 72, 67, 64, 60, 55, 52)],
    [],
    [(41, 12), (40, 12), (38, 12), (36, 12)],
)
ANSWER = (
    [(0, 6), (69, 6), (74, 6), (69, 12), (69, 6), (74, 6),
     (77, 12), (77, 14), (76, 2), (74, 2)],
    [(k, 2) for k in (50, 53, 57, 62, 65, 62, 52, 53, 57, 62, 65, 62,
                       50, 53, 57, 62, 65, 62, 52, 57, 60, 65, 60, 57,
                       50, 53, 57, 59, 62, 65, 69, 71, 69, 67, 65, 62)],
    [(50, 12), (48, 12), (47, 12), (45, 12), (43, 24)],
)
# A two-against-three figure. The first B is held over two beats.
FLOW = (
    [(0, 6)] + [(k, 2) for k in (84, 86, 81, 84, 79, 81, 76, 79, 74, 76, 72, 76)]
    + [(71, 12), (69, 6)],
    [(k, 3) for k in (55, 60, 64, 67, 64, 60, 55, 52, 57, 60, 64, 69, 64, 60, 55, 52)],
    [(48, 12), (43, 12), (48, 12), (45, 6), (43, 6)],
)
ECHO = (
    [(67, 3), (0, 3)] + FLOW[0][1:],
    [(k, 3) for k in (52, 55, 60, 64, 67, 64, 60, 55, 52, 57, 60, 64, 69, 64, 60, 55)],
    [(36, 18), (43, 6), (36, 12), (45, 6), (48, 6)],
)
RISE = (
    [(67, 2), (65, 2), (67, 2), (69, 9), (72, 3), (71, 3), (72, 3),
     (69, 6), (76, 12), (72, 6), (71, 2), (69, 2), (71, 2), (72, 9),
     (76, 3), (74, 3), (76, 3)],
    [(57, 6), (60, 6), (65, 6), (60, 6), (59, 6), (64, 6), (60, 6),
     (55, 6), (57, 6), (62, 6), (65, 6), (60, 6)],
    [(38, 12), (45, 12), (40, 12), (43, 12), (41, 12), (45, 12)],
)
CLOSE = (
    [(77, 12), (76, 12), (74, 12), (72, 12), (74, 6), (72, 18)],
    [(k, 2) for k in (57, 60, 65, 69, 72, 74, 72, 71, 67, 64, 59, 55,
                       53, 57, 62, 65, 69, 71, 67, 64, 60, 55, 52, 55)]
    + [(59, 6), (64, 18)],
    [(41, 12), (40, 12), (38, 12), (36, 12), (43, 6), (36, 18)],
)

# Written minus sounding semitones. Orchestral bass clef for the BB-flat tuba.
PLAYERS = {
    10: ("Piccolo", -12), 9: ("Concert flute", 0), 6: ("Oboe", 0),
    11: ("English horn in F", 7), 4: ("Clarinet in B♭", 2), 5: ("Soprano saxophone in B♭", 2),
    12: ("Bassoon", 0), 14: ("Horn in F", 7), 13: ("Trumpet in B♭", 2), 15: ("BB♭ tuba", 0),
}
WRITTEN_SHIFT = {i: shift for i, (_, shift) in PLAYERS.items()}
TUNING = {4: -16, 5: 19, 6: -8, 9: -10, 10: -36.5, 11: -8, 12: -29, 13: 25, 14: -37, 15: 18}
CONCERT_SHIFT = 2
DAMPING_DB = 0.30
CONTROLS = (80, 0, 64, 8192)

FRAMES = (120, 190, 118, 116, 175, 195, 120, 190, 118, 116, 175, 205)
PARTS = [OPENING, ANSWER, FLOW, ECHO, RISE, CLOSE]
TITLES = ["Opening", "Answer", "Triplets", "Echo", "Ascent", "Cadence"]


def bank():
    chart = Path(__file__).resolve().parents[1] / "docs/physmod-imp/fingerings.csv"
    keys = {}
    with chart.open(encoding="utf-8", newline="") as f:
        for row in csv.DictReader(f):
            keys.setdefault(row["Preset"], set()).add(int(row["Concert MIDI"]))
    # This arrangement uses the original MIDI channel order, including rests.
    names = list(keys)[:15]
    assert len(names) == 15
    return names, [keys[name] for name in names]


def body(preset):
    if preset in (1, 2, 3, 9, 10):
        return 1
    return 2 if preset in (4, 5, 6, 11, 12) else 3


# Preset IDs in note order for melody, inner voice and bass. Rests take no seat.
SEATING = (
    (
        (5, 6, 6, 5, 10, 9, 6, 11, 5, 5, 5, 4, 4, 5, 13, 6, 5, 11, 10, 5, 5, 6, 4, 4),
        (),
        (14, 14, 15, 12),
    ),
    (
        (9, 9, 9, 9, 9, 10, 10, 6, 9),
        (4, 4, 5, 5, 4, 5, 4, 4, 5, 5, 4, 5, 4, 4, 5, 5, 4, 5, 4, 5, 11, 4, 11, 5, 4, 4, 5, 5, 5, 4, 5, 11, 5, 5, 4, 5),
        (13, 14, 15, 12, 15),
    ),
    (
        (10, 10, 9, 10, 9, 9, 13, 9, 9, 13, 10, 13, 11, 9),
        (4, 6, 5, 5, 5, 6, 4, 4, 5, 6, 5, 5, 5, 6, 4, 4),
        (14, 15, 14, 12, 15),
    ),
    (
        (9, 10, 10, 9, 10, 9, 9, 13, 9, 9, 13, 10, 13, 11, 9),
        (4, 4, 6, 5, 5, 5, 6, 4, 4, 5, 6, 5, 5, 5, 6, 4),
        (12, 15, 12, 12, 14),
    ),
    (
        (9, 9, 9, 9, 10, 11, 10, 9, 13, 10, 11, 9, 11, 10, 13, 9, 13),
        (5, 6, 4, 6, 5, 5, 6, 4, 5, 5, 4, 6),
        (15, 12, 14, 15, 14, 12),
    ),
    (
        (10, 13, 9, 10, 9, 10),
        (5, 11, 6, 5, 11, 4, 11, 11, 5, 5, 5, 4, 4, 5, 5, 6, 5, 11, 5, 5, 11, 4, 4, 4, 5, 5),
        (14, 14, 15, 12, 15, 12),
    ),
) * 2


def written_part(section, lane):
    part = PARTS[section % 6][lane]
    seats = SEATING[section][lane]
    assert len(seats) == sum(bool(k) for k, _ in part)
    players = iter(seats)
    notes = []
    for key, duration in part:
        preset = next(players) if key else 0
        written = key + CONCERT_SHIFT + WRITTEN_SHIFT[preset] if key else 0
        notes.append((written, duration, preset))
    return notes


def play(part, lane, start, stop, rng, release=RELEASE, *, concert=False):
    # Shared rubato, independent attacks. Leave a larger breath at phrase ends.
    units = sum(d for _, d, _ in part)
    times = []
    pos = 0
    for _, duration, _ in part:
        x = pos / units
        x -= 0.013 * math.sin(math.pi * x) + 0.004 * math.sin(4 * math.pi * x)
        offset = rng.randint(-410, 410) if pos else rng.randint(0, 320)
        times.append(start + round((stop - start) * x) + offset)
        pos += duration
    times.append(stop)
    notes = []
    for j, (key, duration, preset) in enumerate(part):
        if not key:
            continue
        if not concert:
            key -= WRITTEN_SHIFT[preset]
        t, limit = times[j:j+2]
        arc = math.sin(math.pi * (t - start) / (stop - start))
        gap = rng.randint(220, 640) if duration <= 3 else rng.randint(500, 1250)
        if j == len(part) - 1:
            gap = 0 if stop == release else rng.randint(1700, 3100)
        velocity = round((88, 57, 65)[lane] + 12 * arc + rng.uniform(-5, 5))
        notes.append((t, limit - gap, key, velocity, preset, body(preset)))
    return notes


def vlq(n):
    assert n >= 0
    data = [n & 127]
    while n > 127:
        n >>= 7
        data.append((n & 127) | 128)
    return bytes(reversed(data))


def meta(kind, text):
    payload = text.encode()
    return bytes([255, kind]) + vlq(len(payload)) + payload


def track(events, total=TOTAL):
    data = bytearray()
    previous = 0
    for t, msg in sorted(events, key=lambda item: item[0]):
        data.extend(vlq(t - previous) + msg)
        previous = t
    data.extend(vlq(total - previous) + bytes.fromhex("ff2f00"))
    return b"MTrk" + struct.pack(">I", len(data)) + data


def write_score(path):
    """Export written parts in 4/4 before applying performance timing."""
    score = ET.Element("score-partwise", version="4.0")
    ET.SubElement(score, "movement-title").text = "Première Arabesque — Concert winds"
    listing = ET.SubElement(score, "part-list")
    for preset, (name, shift) in PLAYERS.items():
        part_id = f"P{preset}"
        player = ET.SubElement(listing, "score-part", id=part_id)
        ET.SubElement(player, "part-name").text = name
        part = ET.SubElement(score, "part", id=part_id)
        bar = 0
        for section in range(len(FRAMES)):
            parts = [written_part(section, lane) for lane in range(3)]
            active = [p for p in parts if any(i == preset for _, _, i in p)]
            assert len(active) <= 1, (section, preset)
            if active:
                phrase = [(key if player == preset else 0, d) for key, d, player in active[0]]
            else:
                phrase = [(0, 24)] * (sum(d for _, d, _ in parts[0]) // 24)
            position = 0
            for key, duration in phrase:
                remaining = duration
                while remaining:
                    if position == 0:
                        bar += 1
                        measure = ET.SubElement(part, "measure", number=str(bar))
                        if bar == 1:
                            attributes = ET.SubElement(measure, "attributes")
                            ET.SubElement(attributes, "divisions").text = "6"
                            signature = ET.SubElement(attributes, "key")
                            ET.SubElement(signature, "fifths").text = {2: "4", 7: "3"}.get(shift, "2")
                            time = ET.SubElement(attributes, "time")
                            ET.SubElement(time, "beats").text = "4"
                            ET.SubElement(time, "beat-type").text = "4"
                            clef = ET.SubElement(attributes, "clef")
                            ET.SubElement(clef, "sign").text = "F" if preset in (12, 15) else "G"
                            ET.SubElement(clef, "line").text = "4" if preset in (12, 15) else "2"
                            if shift:
                                trans = ET.SubElement(attributes, "transpose")
                                ET.SubElement(trans, "diatonic").text = {2: "-1", 7: "-4", -12: "0"}[shift]
                                ET.SubElement(trans, "chromatic").text = str(-shift) if shift > 0 else "0"
                                if shift == -12:
                                    ET.SubElement(trans, "octave-change").text = "1"
                    length = min(remaining, 24 - position)
                    if length == 14:
                        length = 12
                    note = ET.SubElement(measure, "note")
                    if key:
                        pitch = ET.SubElement(note, "pitch")
                        spelling = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")[key % 12]
                        ET.SubElement(pitch, "step").text = spelling[0]
                        if len(spelling) == 2:
                            ET.SubElement(pitch, "alter").text = "1"
                        ET.SubElement(pitch, "octave").text = str(key // 12 - 1)
                    else:
                        ET.SubElement(note, "rest")
                    ET.SubElement(note, "duration").text = str(length)
                    ties = []
                    if key and remaining < duration:
                        ties.append("stop")
                    if key and remaining > length:
                        ties.append("start")
                    for tie in ties:
                        ET.SubElement(note, "tie", type=tie)
                    types = {2: "eighth", 3: "eighth", 6: "quarter", 9: "quarter",
                             12: "half", 18: "half", 24: "whole"}
                    ET.SubElement(note, "type").text = types[length]
                    if length in (9, 18):
                        ET.SubElement(note, "dot")
                    if length == 2:
                        ratio = ET.SubElement(note, "time-modification")
                        ET.SubElement(ratio, "actual-notes").text = "3"
                        ET.SubElement(ratio, "normal-notes").text = "2"
                    if ties or (length == 2 and position % 6 != 2):
                        notation = ET.SubElement(note, "notations")
                        for tie in ties:
                            ET.SubElement(notation, "tied", type=tie)
                        if length == 2 and position % 6 != 2:
                            ET.SubElement(notation, "tuplet", type="start" if position % 6 == 0 else "stop")
                    position = (position + length) % 24
                    remaining -= length
            assert position == 0
    ET.ElementTree(score).write(path, encoding="utf-8", xml_declaration=True)


def generate(out):
    out.mkdir(parents=True, exist_ok=True)
    write_score(out / "Arabesque-Written.musicxml")
    names, keys = bank()
    rng = random.Random(1777)
    lanes = [[], [], []]
    sections = []
    chapters = [";FFMETADATA1", "title=Debussy - Arabesque No. 1 | Concert winds"]
    tracks = [[(0, bytes.fromhex("ff510307a120"))]] + [[(0, meta(3, name))] for name in names]
    left = 0
    for preset in PLAYERS:
        channel = preset - 1
        for number, value in zip((11, 1, 14), CONTROLS):
            tracks[preset].append((0, bytes([176 + channel, number, value])))
        tracks[preset].append((0, bytes([224 + channel, CONTROLS[3] % 128, CONTROLS[3] // 128])))
    for i, frames in enumerate(FRAMES):
        right = left + frames * FRAME
        stop = min(RELEASE, right)
        if i == len(FRAMES) - 1:
            right = TOTAL
        sections.append((left, *(ids[0] if ids else 0 for ids in SEATING[i])))
        title = f"{i+1:02d} {TITLES[i % 6]}"
        chapters.extend(["[CHAPTER]", "TIMEBASE=1/48000", f"START={left}", f"END={right}", f"title={title}"])
        tracks[0].append((left, meta(6, title)))
        for lane in range(3):
            notes = play(written_part(i, lane), lane, left, stop, rng)
            for a, b, key, velocity, preset, _ in notes:
                channel = preset - 1
                events = tracks[preset]
                assert key in keys[channel], (i, names[channel], key)
                assert left <= a < b <= right and (not lanes[lane] or lanes[lane][-1][1] <= a)
                lanes[lane].append((a, b, key, velocity, preset, body(preset)))
                events.extend([(a, bytes([144 + channel, key, velocity])), (b, bytes([128 + channel, key, 0]))])
        left = right

    def write(file, rows):
        (out / file).write_bytes("".join(" ".join(map(str, r)) + "\n" for r in rows).encode())

    assert {n[4] for lane in lanes for n in lane} == set(WRITTEN_SHIFT)
    for i, notes in enumerate(lanes):
        assert notes[-1][1] == RELEASE
        write(f"lane{i}.txt", notes)
        write(f"cc{i}.txt", [CONTROLS] * (TOTAL // STEP))
    write("sections.txt", sections)
    write("players.txt", [(i, TUNING.get(i, 0), DAMPING_DB)
                          for i in range(1, len(names) + 1)])
    (out / "chapters.txt").write_bytes(("\n".join(chapters) + "\n").encode())
    # One tick per sample at 120 bpm.
    tracks = [tracks[0], *(tracks[i] for i in sorted(WRITTEN_SHIFT))]
    header = b"MThd" + struct.pack(">IHHH", 6, 1, len(tracks), 24000)
    (out / "Arabesque-Concert.mid").write_bytes(header + b"".join(map(track, tracks)))
    print(f"{len(sections)} sections, {[len(l) for l in lanes]} notes, {TOTAL} samples")


if __name__ == "__main__":
    generate(Path(sys.argv[1]))
