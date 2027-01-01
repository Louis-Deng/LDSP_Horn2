# A oboe d’amore · Phase 1.14

## Plan before DSP

Reconstruct Marigaux 596 in A, Conservatoire system, concert MIDI 56–87 (written B3–F♯6, down a minor third). Reference [Antwerp AV.2000.001.065, pp. 1–2](https://museumvleeshuis.be/sites/vleeshuis/files/Marigaux%20oboe%20d%27amore%20AV.2000.001.065_0.pdf), nominal A≈440. Compare with the 1.2.0 oboe, expecting lower resonances and a narrower radiating bulb outlet. No specimen impedance trace is available. Use a passive calculation and the [Phase 2 double reed method](double-reeds.md).

Reed tip origin, mm. The 51.7 assembly includes the 27 staple. Assume it occupies the full 19.6 well. The 267 top joint thus contributes 247.4 after the staple. Follow with 283.1 middle and 95.1 bell, excluding both overlapping tenons. Total 677.3, within 0.1 of the rounded body sum plus exposed reed. Retain ID steps 4.2–10.5, 11.3–17.1 and 17.7 at bell entry. Estimate chamber, staple taper, bulb expansion and contraction, drilling positions, chimney sizes and paired vent switching from the adjacent oboe family. Check half-hole, two octave keys and the lowest vent. Do not add a third octave key. Apply the shared three-rate passive and dry hosted sweep protocol. Report modes and onset issues separately from offline cent deviations.

## Response

A 250 ms unit impulse at a matched inlet with the player removed gives these first four impedance peaks (Hz, 0.5 Hz grid) at concert 56.

| Sample rate | Peaks |
| --- | --- |
| 44.1 kHz | 221, 455, 659, 842 |
| 48 kHz | 221, 456, 661.5, 848 |
| 96 kHz | 221.5, 456, 664.5, 848.5 |

An independent lossless transfer matrix with slices up to 1 mm, a 0.61-radius outlet extension and no closed cavities gave 231.5, 471, 688 and 877 Hz. The systematic gap calls for checking the staple volume and terminal load against a measured trace. At 48 kHz, changing from 58 to 70 weakened the first peak from 4.7 to 1.1 times inlet impedance and moved the second from 475 to 486 Hz. The blade resonance estimate is 2,780 Hz with Q 0.90. At CC11 80, key 73 oscillated near 801 Hz, close to the 818 Hz peak above the 562.5 Hz mode. Check half-hole area and register vent leakage before revising the shared reed.

See the [hosted comparison and individual key measurements](phase1-results.md) for all three expression levels and remaining uncertainties.
