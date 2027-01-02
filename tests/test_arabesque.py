"""Fast score regression without a plugin host or media encoder."""
import csv
import hashlib
import re
import subprocess
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


class ArabesqueTest(unittest.TestCase):
    def test_expansion(self):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            subprocess.run([sys.executable, ROOT / "scripts/arabesque_expansion.py", out], check=True)
            with (out / "Phrases.csv").open() as f:
                rows = list(csv.DictReader(f))
            self.assertEqual(len(rows), 51)
            self.assertEqual({int(r["ID"]) for r in rows}, set(range(16, 59)))
            chart = {}
            with (ROOT / "docs/physmod-imp/fingerings.csv").open() as f:
                for r in csv.DictReader(f):
                    chart.setdefault(r["Preset"], set()).add(int(r["Concert MIDI"]))
            names = list(chart)
            lead = []
            for i, voice in enumerate(("Lead", "Inner", "Bass")):
                phrases = {round(float(r["Start"]) * 48000): r for r in rows if r["Voice"] == voice}
                self.assertEqual(len(phrases), (18, 15, 18)[i])
                lines = (out / f"lane{i}.txt").read_text().splitlines()
                self.assertEqual(len(lines), (255, 318, 93)[i])
                seen = set()
                last = 0
                for line in lines:
                    start, on, off, key, velocity, preset = map(int, line.split())
                    r = phrases[start]
                    seen.add(start)
                    self.assertEqual(preset, int(r["ID"]))
                    self.assertEqual(r["Group"], "C1" if preset <= 38 else "C2" if preset <= 48 else "C3")
                    self.assertEqual(names[preset-1], r["Preset"])
                    self.assertIn(key, chart[r["Preset"]])
                    self.assertTrue(max(last, start) <= on < off <= round(float(r["End"]) * 48000))
                    self.assertTrue(0 < velocity < 128)
                    last = off
                    if i == 0:
                        lead.append((on, off, key))
                    else:
                        self.assertTrue(all(k > key for a, b, k in lead if a < off and on < b))
                self.assertEqual(seen, phrases.keys())

    def test_reference_performance(self):
        guide = (ROOT / "docs/Arabesque.md").read_text(encoding="utf-8")
        expected = re.findall(r"^([0-9a-f]{64})  (\S+)$", guide, re.MULTILINE)
        self.assertEqual(len(expected), 11)
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            subprocess.run([sys.executable, ROOT / "scripts/arabesque.py", out], check=True)
            self.assertEqual({p.name for p in out.iterdir()}, {name for _, name in expected})
            for digest, name in expected:
                with self.subTest(file=name):
                    self.assertEqual(hashlib.sha256((out / name).read_bytes()).hexdigest(), digest)

            players = [line.split() for line in (out / "players.txt").read_text().splitlines()]
            self.assertEqual([int(row[0]) for row in players], list(range(1, 16)))
            tuning = {int(i): float(c) for i, c, _ in players}
            shifts = {4: -2, 5: -2, 6: 0, 9: 0, 10: 12, 11: -7, 12: 0, 13: -2, 14: -7, 15: 0}
            self.assertEqual({i for i, c in tuning.items() if c}, set(shifts))
            for _, cents, loss in players:
                self.assertTrue(abs(float(cents)) <= 50)
                self.assertAlmostEqual(float(loss), 0.30)

            sections = [list(map(int, line.split())) for line in (out / "sections.txt").read_text().splitlines()]
            self.assertEqual(len(sections), 12)
            self.assertEqual([i for i, row in enumerate(sections) if not row[2]], [0, 6])
            for start, lead, inner, bass in sections:
                self.assertEqual(start % 1920, 0)
                self.assertEqual(len({lead, inner, bass}), 3)

            # Compare the transposing score against the actual host schedule.
            gates = {i: [] for i in shifts}
            lanes = [[], [], []]
            for lane in range(3):
                for row in (out / f"lane{lane}.txt").read_text().splitlines():
                    start, end, key, _, preset, _ = map(int, row.split())
                    gates[preset].append((start, key))
                    lanes[lane].append((start, end, key))
                for j, section in enumerate(sections):
                    stop = sections[j+1][0] if j+1 < len(sections) else 3600000
                    first = next((int(r.split()[4]) for r in (out / f"lane{lane}.txt").read_text().splitlines()
                                  if section[0] <= int(r.split()[0]) < stop), 0)
                    self.assertEqual(first, section[lane + 1])
            self.assertTrue(all(gates.values()))
            for start, end, lead in lanes[0]:
                for a, b, backing in lanes[1] + lanes[2]:
                    if min(b, end) > max(a, start):
                        self.assertGreater(lead, backing)
            self.assertEqual(sum(map(len, gates.values())), 444)
            parts = ET.parse(out / "Arabesque-Written.musicxml").findall("part")
            self.assertCountEqual([p.get("id") for p in parts], [f"P{i}" for i in shifts])
            for part in parts:
                preset = int(part.get("id")[1:])
                offset = int(part.findtext(".//chromatic", "0"))
                offset += 12 * int(part.findtext(".//octave-change", "0"))
                self.assertEqual(offset, shifts[preset])
                self.assertEqual(int(part.findtext(".//fifths")), {-7: 3, -2: 4}.get(offset, 2))
                self.assertEqual(len(part.findall("measure")), 30)
                sounding = []
                for bar in part.findall("measure"):
                    self.assertEqual(sum(int(d.text) for d in bar.findall("note/duration")), 24)
                    for note in bar.findall("note"):
                        pitch = note.find("pitch")
                        if pitch is None or note.find("tie[@type='stop']") is not None:
                            continue
                        octave = int(pitch.findtext("octave")) + 1
                        step = "C D EF G A B".index(pitch.findtext("step"))
                        sounding.append(12 * octave + step + int(pitch.findtext("alter", "0")) + offset)
                self.assertEqual(sounding, [k for _, k in sorted(gates[preset])])


if __name__ == "__main__":
    unittest.main()
