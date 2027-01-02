"""Run tests/PhysicalOrder.cpp. See todo/physical-order.md. Requires NumPy."""
import csv
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import numpy as np

from timbre_review import metrics


def render(rows):
    data = "".join(" ".join(map(str, row)) + "\n" for row in rows)
    return subprocess.check_output([sys.argv[1]], input=data.encode())


def peaks(z):
    j = 1 + np.flatnonzero((z[1:-1] > z[:-2]) & (z[1:-1] > z[2:]) & (z[1:-1] > 1.01))
    return [round(i / 2, 1) for i in j[:8]]


def cascade(tube):
    # Same load and loss approximation as tests/ConcertValvesPassive.cpp.
    f = np.arange(1, 5000) / 2
    k = 2 * np.pi * f / 347.23
    r = tube[-1, 1]
    z = (.25 * k**2 * r**2 + .61j * k * r) / r**2
    for length, r in tube[::-1]:
        q = 1 / r**2
        h = np.tanh((.00003 * np.sqrt(f) / r + 1j * k) * length)
        z = q * (z + q * h) / (q + z * h)
    return peaks(np.r_[0, abs(z) * tube[0, 1]**2])


def passive(out):
    for instrument, keys in [(32, [94, 93, 69, 60]), (56, [61, 65, 77, 72, 84, *range(88, 94)])]:
        for key in keys:
            tube = np.loadtxt(render([(instrument, key, 48000, 0, -2, 0)]).splitlines())
            if instrument == 32 or key == 61:
                out.writerow([instrument, key, 'cascade (bare)', '', '', *cascade(tube)])
            for rate in (44100, 48000, 96000):
                cases = [(0, 0)]
                if instrument == 32:
                    cases += [(1, 0), (2, 0)]
                elif key == 61:
                    cases.insert(0, (0, -1))
                for model, cc in cases:
                    raw = render([(instrument, key, rate, model, cc, 0)])
                    x = np.frombuffer(raw, 'f')
                    reflection = np.fft.rfft(x, rate * 2)[:5000]
                    modes = peaks(abs((1 + reflection) / (1 - reflection)))
                    label = 'bare' if cc == -1 else 'factory' if not model else f'trial {model}'
                    delay = ''
                    if instrument == 32:
                        edge = np.rint(tube[:4, 0].cumsum() * rate / 347.23)
                        delay = max(int(bool(model)), int(edge[3] - edge[2]))
                    out.writerow([instrument, key, label, rate, delay, *modes, *([''] * (8 - len(modes)))])


def screen(case):
    instrument, model, cents, cc = case
    keys = range(60, 95) if instrument == 32 else range(61, 94)
    raw = render([(instrument, key, 48000, model, cc, cents) for key in keys])
    clips = np.frombuffer(raw, 'f').reshape(len(keys), 7680, 2)
    hz = np.array([metrics(x)[1] for x in clips])
    if not np.all(np.isfinite(hz) & (hz > 0)):
        raise ValueError(f"Unclassified period in {case}")
    errors = 1200 * np.log2(hz / 440) - 100 * (np.array(keys) - 69)
    reversals = np.array(keys)[1:][np.diff(hz) <= 0]
    return (*case, round(np.median(abs(errors)), 1), round(max(abs(errors)), 1), reversals.tolist())


if __name__ == '__main__':
    writer = csv.writer(sys.stdout, lineterminator='\n')
    writer.writerow(['ID', 'Concert MIDI', 'Model', 'Rate Hz', 'Throat samples',
                     *(f'Peak {j} Hz' for j in range(1, 9))])
    passive(writer)
    cases = [(i, m, t, cc) for i, tuning in [(32, 50), (56, 17)]
             for m in range(3 if i == 32 else 1) for t in (0, tuning) for cc in (48, 80, 104)]
    with ThreadPoolExecutor(4) as pool:
        for result in pool.map(screen, cases):
            print(*result, file=sys.stderr)
