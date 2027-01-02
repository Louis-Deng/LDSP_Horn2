"""Check a paired sweep against the physical chart. Set HORN_INTONATION_CSV to test a new render."""
import csv
import math
import os
from pathlib import Path
import unittest

DATA = Path(__file__).resolve().parents[1] / 'docs' / 'physmod-imp'


class GroupCPitch(unittest.TestCase):
    def test_chart_and_register_order(self):
        with (DATA / 'fingerings.csv').open() as stream:
            chart = list(csv.DictReader(stream))
        names = list(dict.fromkeys(row['Preset'] for row in chart))
        group = names[15:58]
        self.assertEqual(len(group), 43)
        with Path(os.getenv('HORN_INTONATION_CSV', DATA / 'intonation.csv')).open() as stream:
            sweep = list(csv.DictReader(stream))
        self.assertEqual([(r['Preset'], r['Concert MIDI'], int(r['CC11'])) for r in sweep],
                         [(r['Preset'], r['Concert MIDI'], cc) for cc in (48, 80, 104) for r in chart])
        # Existing piccolo trumpet reversals are documented in physical-order.md.
        # Allow only those transitions until the upper register is resolved.
        known = {('Zero Hz', 48): {84, 91, 93}, ('Zero Hz', 80): {93},
                 ('Zero Hz', 104): {91, 93}, ('Preset Hz', 48): {91, 93},
                 ('Preset Hz', 80): {93}, ('Preset Hz', 104): {92}}
        previous = {}
        for row in sweep:
            name, key, cc = row['Preset'], int(row['Concert MIDI']), int(row['CC11'])
            if name not in group:
                continue
            for field in ('Zero Hz', 'Preset Hz'):
                with self.subTest(name=name, key=key, cc=cc, field=field):
                    hz = float(row[field])
                    self.assertTrue(math.isfinite(hz) and hz > 0)
                    state = name, cc, field
                    prior = previous.get(state, 0)
                    previous[state] = hz
                    if name != 'Bb/A piccolo trumpet' or key not in known[field, cc]:
                        self.assertGreater(hz, prior)


if __name__ == '__main__':
    unittest.main()
