"""Three passes of the Arabesque for the v1.5 expansion presets."""
import csv
import random
import struct
import sys
from pathlib import Path

import arabesque as score

# Lead, inner, bass. Zero indicates a full phrase rest.
SEATS = (
    (51, 0, 54), (33, 47, 17), (44, 21, 55), (56, 45, 48), (41, 20, 35), (29, 51, 22),
    (52, 0, 43), (16, 50, 28), (44, 49, 26), (56, 23, 27), (53, 18, 25), (29, 40, 39),
    (52, 0, 57), (24, 46, 19), (44, 30, 31), (32, 37, 58), (34, 36, 38), (41, 40, 42),
)
FRAMES = score.FRAMES[:6] + score.FRAMES
END = sum(FRAMES) * score.FRAME
TOTAL = END + 72000
VOICES = ('Lead', 'Inner', 'Bass')


def generate(out):
    out.mkdir(parents=True, exist_ok=True)
    keys = {}
    with (Path(__file__).resolve().parents[1] / 'docs/physmod-imp/fingerings.csv').open() as f:
        for row in csv.DictReader(f):
            keys.setdefault(row['Preset'], set()).add(int(row['Concert MIDI']))
    names = ['Rest', *keys]
    rng = random.Random(1777)
    lanes = [[], [], []]
    tracks = [[(0, score.meta(3, name)), (0, bytes([176+i, 11, 80]))]
              for i, name in enumerate(VOICES)]
    assert set(sum(SEATS, ())) == {0, *range(16, 59)}
    start = 0
    with (out / 'Phrases.csv').open('w', newline='') as f:
        chart = csv.writer(f)
        chart.writerow(('Start', 'End', 'Pass', 'Phrase', 'Voice', 'Group', 'ID', 'Preset', 'Low MIDI', 'High MIDI'))
        for i, seats in enumerate(SEATS):
            stop = start + FRAMES[i] * score.FRAME
            assert len(set(seats)) == 3
            for lane, preset in enumerate(seats):
                part = score.PARTS[i % 6][lane]
                assert bool(part) == bool(preset)
                if not preset:
                    continue
                name = names[preset]
                group = 'C1' if preset <= 38 else 'C2' if preset <= 48 else 'C3'
                shift = score.CONCERT_SHIFT - (12 if preset == 43 else 0)
                line = [(k + shift if k else 0, d, preset) for k, d in part]
                notes = score.play(line, lane, start, stop, rng, END, concert=True)
                pitches = {n[2] for n in notes}
                assert pitches <= keys[name], (name, pitches - keys[name])
                chart.writerow((start / score.RATE, stop / score.RATE, i//6 + 1, score.TITLES[i % 6],
                                VOICES[lane], group, preset, name, min(pitches), max(pitches)))
                tracks[lane].append((start, score.meta(6, group + ' ' + name)))
                for on, off, key, vel, *_ in notes:
                    lanes[lane].append((start, on, off, key, vel, preset))
                    tracks[lane].extend([(on, bytes([144+lane, key, vel])), (off, bytes([128+lane, key, 0]))])
            start = stop
    for i, notes in enumerate(lanes):
        (out / f'lane{i}.txt').write_text(''.join(' '.join(map(str, n)) + '\n' for n in notes))
    tracks.insert(0, [(0, bytes.fromhex('ff510307a120'))])
    header = b'MThd' + struct.pack('>IHHH', 6, 1, len(tracks), 24000)
    (out / 'Arabesque.mid').write_bytes(header + b''.join(score.track(t, TOTAL) for t in tracks))
    print(TOTAL)


if __name__ == '__main__':
    generate(Path(sys.argv[1]))
