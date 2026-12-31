"""Write the zero and concert sweep comparison to stdout. Requires NumPy."""

import csv
from pathlib import Path
import sys

import numpy as np

from timbre_review import metrics, read


def estimate(stereo, key):
    level, hz, *_ = metrics(stereo[21120:28800])
    cents = round(1200 * np.log2(hz / 440) - 100 * (key - 69), 1) if hz else ""
    return round(hz, 2) or "", cents, round(level, 1)


def compare(folder):
    chart = Path(__file__).resolve().parents[1] / "docs/physmod-imp/fingerings.csv"
    with chart.open() as stream:
        rows = list(csv.reader(stream))[1:]
    names = list(dict.fromkeys(row[0] for row in rows))
    writer = csv.writer(sys.stdout, lineterminator="\n")
    writer.writerow(["Preset", "Concert MIDI", "CC11", "Zero Hz", "Preset Hz",
                     "Zero cents", "Preset cents", "Preset dBFS"])
    for cc in (48, 80, 104):
        original, index = read(folder, f"original{cc}", 38400)
        concert, other = read(folder, f"concert{cc}", 38400)
        if not np.array_equal(index, other) or len(index) != len(rows):
            raise ValueError(f"Unpaired sweep at CC11 {cc}")
        for (instrument, key, expression), a, b, row in zip(index, original, concert, rows):
            name = names[instrument - 1]
            if [name, str(key)] != row[:2] or expression != cc:
                raise ValueError(f"Unexpected run order at {name} {key}")
            if instrument in (1, 2, 3, 7, 8) and not np.array_equal(a, b):
                raise ValueError(f"Historical tuning changed for {name} {key}")
            zero, before, _ = estimate(a, key)
            preset, after, level = estimate(b, key)
            writer.writerow([name, key, cc, zero, preset, before, after, level])


if __name__ == "__main__":
    compare(Path(sys.argv[1]))
