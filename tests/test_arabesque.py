"""Fast score regression without a plugin host or media encoder."""
import hashlib
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


class ArabesqueTest(unittest.TestCase):
    def test_reference_performance(self):
        guide = (ROOT / "docs/Arabesque.md").read_text(encoding="utf-8")
        expected = dict(re.findall(r"^([0-9a-f]{64})  (\S+)$", guide, re.MULTILINE))
        self.assertEqual(len(expected), 10)
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            subprocess.run([sys.executable, ROOT / "scripts/arabesque.py", out], check=True)
            self.assertEqual({p.name for p in out.iterdir()}, set(expected.values()))
            for digest, name in expected.items():
                with self.subTest(file=name):
                    self.assertEqual(hashlib.sha256((out / name).read_bytes()).hexdigest(), digest)

            players = [line.split() for line in (out / "players.txt").read_text().splitlines()]
            self.assertEqual([int(row[0]) for row in players], list(range(1, 16)))
            self.assertEqual(len({row[1] for row in players}), 15)
            for _, cents, loss in players:
                self.assertTrue(0 < abs(float(cents)) <= 1.1)
                self.assertAlmostEqual(float(loss), 0.30)

            sections = [list(map(int, line.split())) for line in (out / "sections.txt").read_text().splitlines()]
            self.assertEqual(len(sections), 12)
            self.assertEqual([i for i, row in enumerate(sections) if not row[2]], [0, 6])
            self.assertEqual({p for _, *ids in sections for p in ids if p}, set(range(1, 16)))
            for start, lead, inner, bass in sections:
                self.assertEqual(start % 1920, 0)
                self.assertEqual(len({lead, inner, bass}), 3)


if __name__ == "__main__":
    unittest.main()
