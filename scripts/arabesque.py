"""Build the local Horn2 trio score, automation, chapters and matching MIDI.

    python3 scripts/arabesque.py Builds/tests/EnsembleInputs

Debussy, Première Arabesque, Durand et Fils (1904), public domain.
https://www.mutopiaproject.org/cgibin/piece-info.cgi?id=1777
The two passes use bars 1–12 and 17–18 in C with a short closing cadence.
Pitch numbers are concert MIDI. Each bar has 24 units (six per quarter).
"""
import csv
import math
import random
import struct
import sys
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

# Keep each player at one tiny offset across voices and repeated phrases.
# Values in tenths of a cent, keyed by the factory chart name.
TUNING = {
    "Lissieu flute": 7, "Assisi flute": -9, "Haka flute": 4,
    "Clarinet body": -6, "Soprano sax F4": 11, "Oboe cone": -4,
    "Franck tenor": -8, "Fiebig alto": 6, "Concert flute": -5,
    "Piccolo": 8, "English horn": 3, "Bassoon": -7,
    "Bb trumpet": -3, "Horn in F": 5, "BBb tuba": -2,
}
DAMPING_DB = 0.30

# Frames, lead, inner, bass. Repeat the opening with different colours.
SECTIONS = [
    (120, 4, 0, 12), (190, 3, 8, 14), (118, 1, 11, 7),
    (116, 2, 4, 15), (175, 6, 8, 12), (195, 9, 4, 14),
    (120, 11, 0, 12), (190, 13, 8, 7), (118, 9, 4, 14),
    (116, 5, 11, 15), (175, 3, 8, 15), (205, 10, 4, 12),
]
PARTS = [OPENING, ANSWER, FLOW, ECHO, RISE, CLOSE]
TITLES = ["Opening", "Answer", "Triplets", "Echo", "Ascent", "Cadence"]


def bank():
    chart = Path(__file__).resolve().parents[1] / "docs/physmod-imp/fingerings.csv"
    keys = {}
    with chart.open(encoding="utf-8", newline="") as f:
        for row in csv.DictReader(f):
            keys.setdefault(row["Preset"], set()).add(int(row["Concert MIDI"]))
    assert len(keys) == 15
    return list(keys), list(keys.values())


def body(preset):
    if preset in (1, 2, 3, 9, 10):
        return 1
    return 2 if preset in (4, 5, 6, 11, 12) else 3


def play(part, lane, preset, start, stop, rng):
    # Shared rubato, independent attacks. Leave a larger breath at phrase ends.
    units = sum(d for _, d in part)
    times = []
    pos = 0
    for _, duration in part:
        x = pos / units
        x -= 0.013 * math.sin(math.pi * x) + 0.004 * math.sin(4 * math.pi * x)
        offset = rng.randint(-410, 410) if pos else rng.randint(0, 320)
        times.append(start + round((stop - start) * x) + offset)
        pos += duration
    times.append(stop)
    notes = []
    for j, (key, duration) in enumerate(part):
        if not key:
            continue
        if lane == 0 and preset == 10:
            key += 12
        t, limit = times[j:j+2]
        arc = math.sin(math.pi * (t - start) / (stop - start))
        gap = rng.randint(220, 640) if duration <= 3 else rng.randint(500, 1250)
        if j == len(part) - 1:
            gap = 0 if stop == RELEASE else rng.randint(1700, 3100)
        velocity = round((88, 57, 65)[lane] + 12 * arc + rng.uniform(-5, 5))
        notes.append((t, limit - gap, key, velocity, preset, body(preset)))
    return notes


def automate(notes, start, stop, lane, index):
    # Fingered notes stay in their written register. Slow notes get a delayed
    # vibrato and a small pitch scoop which resolves before the release.
    cursor = 0
    for t in range(start, stop, STEP):
        if not notes or t >= RELEASE:
            yield (25, 0, 65, 8192)
            continue
        while cursor + 1 < len(notes) and t >= notes[cursor+1][0]:
            cursor += 1
        a, b = notes[cursor][:2]
        u = (t - start) / (stop - start)
        x = min(1, max(0, (t - a) / (b - a)))
        swell = math.sin(math.pi * x)
        phase = index * 1.1 + lane * 0.83
        wave = math.sin(phase + 13 * u)
        pressure = (64, 43, 49)[lane] + 22 * math.sin(math.pi * u) + 10 * swell + 5 * wave
        if b == RELEASE:
            pressure -= 30 * x ** 2
        depth = (30, 14, 10)[lane] * min(1, (b - a) / 27000) * swell * x * 1.8
        rate = 64 + 14 * math.sin(phase + 5 * u) + 6 * x
        bend = 8192 + (600, 350, 240)[lane] * (0.4 * wave - math.cos(math.pi * x)) * swell
        yield tuple(round(v) for v in (pressure, depth, rate, bend))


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


def track(events):
    data = bytearray()
    previous = 0
    for t, msg in sorted(events, key=lambda item: item[0]):
        data.extend(vlq(t - previous) + msg)
        previous = t
    data.extend(vlq(TOTAL - previous) + bytes.fromhex("ff2f00"))
    return b"MTrk" + struct.pack(">I", len(data)) + data


def generate(out):
    out.mkdir(parents=True, exist_ok=True)
    names, keys = bank()
    rng = random.Random(1777)
    lanes = [[], [], []]
    curves = [[], [], []]
    sections = []
    chapters = [";FFMETADATA1", "title=Debussy - Arabesque No. 1 | 15 wind instruments"]
    tracks = [[(0, bytes.fromhex("ff510307a120"))]] + [[(0, meta(3, name))] for name in names]
    left = 0
    for i, (frames, *presets) in enumerate(SECTIONS):
        right = left + frames * FRAME
        stop = min(RELEASE, right)
        if i == len(SECTIONS) - 1:
            right = TOTAL
        sections.append((left, *presets))
        title = f"{i+1:02d} {TITLES[i % 6]} - {names[presets[0]-1]}"
        chapters.extend(["[CHAPTER]", "TIMEBASE=1/48000", f"START={left}", f"END={right}", f"title={title}"])
        tracks[0].append((left, meta(6, title)))
        for lane, preset in enumerate(presets):
            part = PARTS[i % 6][lane]
            notes = play(part, lane, preset, left, stop, rng)
            controls = list(automate(notes, left, right, lane, i))
            curves[lane].extend(controls)
            if not preset:
                assert not notes
                continue
            channel = preset - 1
            events = tracks[preset]
            previous = {}
            for t, (pressure, depth, rate, wheel) in zip(range(left, right, STEP), controls):
                for cc, value in [(11, pressure), (1, depth), (14, rate), (128, wheel)]:
                    if previous.get(cc) == value:
                        continue
                    previous[cc] = value
                    msg = (224 + channel, wheel % 128, wheel // 128) if cc == 128 else (176 + channel, cc, value)
                    events.append((t, bytes(msg)))
            for a, b, key, velocity, _, _ in notes:
                assert key in keys[channel], (i, names[channel], key)
                assert left <= a < b <= right and (not lanes[lane] or lanes[lane][-1][1] <= a)
                lanes[lane].append((a, b, key, velocity, preset, body(preset)))
                events.extend([(a, bytes([144 + channel, key, velocity])), (b, bytes([128 + channel, key, 0]))])
        left = right

    def write(file, rows):
        (out / file).write_bytes("".join(" ".join(map(str, r)) + "\n" for r in rows).encode())

    assert {n[4] for lane in lanes for n in lane} == set(range(1, 16))
    for i, notes in enumerate(lanes):
        assert notes[-1][1] == RELEASE and len(curves[i]) == TOTAL // STEP
        write(f"lane{i}.txt", notes)
        write(f"cc{i}.txt", curves[i])
    write("sections.txt", sections)
    write("players.txt", [(i, TUNING[name] / 10, DAMPING_DB)
                          for i, name in enumerate(names, 1)])
    (out / "chapters.txt").write_bytes(("\n".join(chapters) + "\n").encode())
    # One tick per sample at 120 bpm.
    header = b"MThd" + struct.pack(">IHHH", 6, 1, len(tracks), 24000)
    (out / "Arabesque-15-Instruments-CC14.mid").write_bytes(header + b"".join(map(track, tracks)))
    print(f"{len(sections)} sections, {[len(l) for l in lanes]} notes, {TOTAL} samples")


if __name__ == "__main__":
    generate(Path(sys.argv[1]))
