"""Compare dry stereo float32 captures from tests/TimbreRender.cpp.

Requires NumPy. Run with the input directory containing old.raw, new.raw,
old-all.raw and new-all.raw plus their matching CSV indexes, then output dir.
The expected key is used only to score the independent periodicity estimate.
"""

from pathlib import Path
import sys
import wave

import numpy as np


RATE = 48000
ORDER = (9, 4, 6, 7, 12, 5, 13, 10, 11, 14, 15, 1, 2, 3, 8)


def read(folder, name, length, channels=2):
    audio = np.fromfile(folder / (name + ".raw"), np.float32).reshape(-1, length, channels)
    index = np.loadtxt(folder / (name + ".csv"), delimiter=",", skiprows=1, dtype=int)
    if len(index) != len(audio) or not np.isfinite(audio).all():
        raise ValueError(name)
    return audio, index


def metrics(stereo):
    x = stereo[:, np.argmax(np.mean(stereo**2, axis=0))].astype(float)
    x -= x.mean()
    f = np.fft.rfftfreq(32768, 1 / RATE)
    power = abs(np.fft.rfft(x * np.hanning(len(x)), 32768))**2
    power[f < 25] = 0
    total = power.sum() + 1e-24
    # Normalized autocorrelation. Prefer the shortest strong periodicity.
    corr = np.fft.irfft(abs(np.fft.rfft(x, 32768))**2)
    energy = np.r_[0, np.cumsum(x*x)]
    lag = np.arange(1, 1921)
    score = 2 * corr[lag] / (energy[-1] - energy[lag] + energy[-1-lag] + 1e-24)
    peaks = 1 + np.flatnonzero((score[1:-1] > score[:-2]) & (score[1:-1] >= score[2:]))
    peaks = peaks[lag[peaks] >= 11]
    hz = 0
    if len(peaks):
        strong = peaks[score[peaks] >= max(0.7, 0.92 * score[peaks].max())]
        if len(strong):
            i = strong[0]
            a, b, c = score[i-1:i+2]
            hz = RATE / (lag[i] + 0.5 * (a-c) / (a-2*b+c))
    return (10 * np.log10(np.mean(x*x) + 1e-20), hz, f[power.argmax()],
            (f * power).sum() / total, 100 * power[f > 2000].sum() / total)


def save(path, audio):
    if not np.isfinite(audio).all() or abs(audio).max() > 1:
        raise ValueError(path)
    with wave.open(str(path), "wb") as stream:
        stream.setparams((2, 2, RATE, 0, "NONE", ""))
        stream.writeframes(np.rint(audio * 32767).astype("<i2").tobytes())


def compare(folder, out):
    out.mkdir(parents=True, exist_ok=True)
    for suffix, frames in (("-all", 14400), ("", 38400)):
        old, index = read(folder, "old" + suffix, frames)
        new, other = read(folder, "new" + suffix, frames)
        if not np.array_equal(index, other):
            raise ValueError("Mismatched performance")
        segment = slice(4800, 14400) if suffix else slice(9600, 24000)
        for name, audio in (("Before", old), ("After", new)):
            rows = np.array([metrics(a[segment]) for a in audio])
            target = 440 * np.exp2((index[:, 1] - 69) / 12)
            found = rows[:, 1] > 0
            close = abs(1200*np.log2(rows[found, 1]/target[found])) < 50
            print(name, len(rows), "periodic", found.sum(), "within 50 cents", close.sum())
            np.savetxt(out / (name + suffix + ".csv"), np.column_stack((index, rows)),
                       fmt="%d,%d,%d,%.2f,%.2f,%.2f,%.2f,%.3f", comments="",
                       header="preset,key,cc,rms_dBFS,period_Hz,peak_Hz,centroid_Hz,pct_above_2k")
    # Only fade the last 10 ms of release. Match each instrument's complete
    # four-note phrase, keeping the original dynamics between notes.
    pairs = []
    for audio in (old, new):
        audio[:, -480:] *= np.linspace(1, 0, 480)[:, None]
        phrases = np.stack([audio[index[:, 0] == i].reshape(-1, 2) for i in ORDER])
        pairs.append(phrases)
    pair = np.stack(pairs, axis=1)
    save(out / "Original-levels.wav", pair.reshape(-1, 2))
    rms = np.maximum(np.sqrt(np.mean(pair**2, axis=(2, 3), keepdims=True)), 1e-12)
    pair /= rms
    pair *= np.minimum(0.07, 0.88 / np.maximum(abs(pair).max(axis=(1, 2, 3), keepdims=True), 1))
    save(out / "Five-families.wav", pair[:5].reshape(-1, 2))
    save(out / "All-15.wav", pair.reshape(-1, 2))


if __name__ == "__main__":
    compare(Path(sys.argv[1]), Path(sys.argv[2]))
