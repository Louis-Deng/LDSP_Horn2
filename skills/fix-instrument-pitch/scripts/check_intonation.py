"""Summarize the paired Horn2 dry sweep and flag cases for physical review."""
import argparse
import csv
from collections import defaultdict
from math import isfinite
from statistics import median


def inspect(path, first, last):
    with open(path, newline="", encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    ids = {name: i for i, name in enumerate(dict.fromkeys(r["Preset"] for r in rows), 1)}
    if not 1 <= first <= last <= len(ids):
        raise ValueError("Preset IDs must be in the sweep's factory order")
    charts = defaultdict(dict)
    for r in rows:
        i = ids[r["Preset"]]
        if first <= i <= last:
            key = int(r["Concert MIDI"])
            chart = charts[i, int(r["CC11"])]
            if key in chart:
                raise ValueError(f"Duplicate gate for {r['Preset']} at {key}")
            chart[key] = r
    for i in range(first, last + 1):
        if not charts[i, 80] or any(charts[i, c].keys() != charts[i, 80].keys() for c in (48, 104)):
            raise ValueError(f"Missing or mismatched dynamic sweep for preset {i}")
    for setting in ("Zero", "Preset"):
        for cc in (48, 80, 104):
            errors = []
            flags = []
            for i in range(first, last + 1):
                previous = None
                for key, row in sorted(charts[i, cc].items()):
                    label = f"{row['Preset']} MIDI {key}"
                    hz = float(row[setting + " Hz"] or 0)
                    cents = float(row[setting + " cents"] or "nan")
                    if not isfinite(hz) or hz <= 0 or not isfinite(cents):
                        flags.append(f"{label} unclassified")
                        previous = None
                        continue
                    errors.append(abs(cents))
                    if abs(cents) > 300:
                        flags.append(f"{label} {cents:+.1f} cents")
                    if previous and previous[0] + 1 == key and previous[1] >= hz:
                        flags.append(f"{label} nonascending from {previous[1]} to {hz} Hz")
                    previous = key, hz
            value = f"{median(errors):.2f}" if errors else "unclassified"
            print(f"{setting} CC11 {cc} | {len(errors)} periods | median absolute cents {value}")
            for flag in flags:
                print("  " + flag)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv")
    parser.add_argument("first_id", type=int)
    parser.add_argument("last_id", type=int)
    args = parser.parse_args()
    inspect(args.csv, args.first_id, args.last_id)
