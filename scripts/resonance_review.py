"""Offline diagnostic only. Compare matched inlet extrema and played periods.

Run with the directory containing passive.raw/.csv and final.raw/.csv, then
the desired output CSV. See todo/acoustics.md for capture instructions.
"""

from pathlib import Path
import csv
import sys

import numpy as np

from timbre_review import RATE, metrics, read


def extrema(response, jet):
    # The matched source gives R = p-/p+. Z/Zc = (1+R)/(1-R).
    # Flute resonances are impedance minima. Work with log admittance there.
    reflection = np.fft.rfft(response, 131072)
    z = np.abs((1 + reflection) / (1 - reflection))
    curve = (-1 if jet else 1) * np.log(np.maximum(z, 1e-15))
    i = np.flatnonzero((curve[1:-1] > curve[:-2]) & (curve[1:-1] >= curve[2:])) + 1
    a, b, c = curve[i - 1], curve[i], curve[i + 1]
    hz = (i + 0.5 * (a - c) / (a - 2*b + c)) * RATE / 131072
    return hz[(hz > 20) & (hz < 8000)]


def nearest(hz, modes):
    if not hz or not len(modes):
        return np.nan, np.nan
    errors = 1200 * np.log2(modes / hz)
    i = np.argmin(abs(errors))
    return modes[i], errors[i]


def review(folder, output):
    passive, index = read(folder, "passive", 12000, channels=1)
    active, notes = read(folder, "final", 14400)
    if not np.array_equal(index[:, :2], notes[:, :2]):
        raise ValueError("Mismatched fingerings")
    with output.open("w", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["preset", "key", "target_Hz", "nearest_mode_Hz", "mode_minus_target_cents",
                         "period_Hz", "period_minus_target_cents", "nearest_to_period_Hz",
                         "mode_minus_period_cents", "first_six_extrema_Hz"])
        for impulse, audio, (preset, key, jet) in zip(passive, active, index):
            target = 440 * 2**((key - 69) / 12)
            modes = extrema(impulse.ravel(), jet)
            played = metrics(audio[4800:])[1]
            error = 1200 * np.log2(played / target) if played else np.nan
            values = (target, *nearest(target, modes), played, error, *nearest(played, modes))
            writer.writerow([preset, key, *(round(x, 3) for x in values),
                             " ".join(f"{x:.2f}" for x in modes[:6])])


if __name__ == "__main__":
    review(Path(sys.argv[1]), Path(sys.argv[2]))
