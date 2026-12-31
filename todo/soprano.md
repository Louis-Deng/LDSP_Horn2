# Phase 1 · B♭ soprano saxophone

## Plan

Capture the 1.0.0 F4 reduction first. Reconstruct the complete quiet tube, then test the passive vent network before changing the player. Compare paired fingerings, especially concert F♯5 to G5 at the octave handover. Check static single-reed response, slurs, three pressure levels, edited bodies, and a dry Debug VST3 sweep of all 32 notes (concert 56–87).

Use [Szwarcberg et al., Table 1 and Fig. 2](https://arxiv.org/pdf/2506.16220#page=7) for the 667 mm low B♭ cone reference, 1.74° half angle, 4.6 mm seat radius and two octave vents. Use [Chen et al.](https://www.animations2.physics.unsw.edu.au/jw/reprints/ChenetalAA.pdf) for the mouthpiece, reed compliance and a low resonance comparison. Treat these as separate instruments. Estimate the remaining drillings, key linkages and bell contour explicitly. Expect a fuller low register and octave changes on the same main fingering. Preserve natural deviations from equal temperament.

## Construction

The former 396 mm section was an F4 example. The revised model uses a 667 mm seat-to-bell path plus 44 mm of mouthpiece. Chen reports about 710 mm overall. The equivalent chamber (20 mm × 12.8 mm ID) and throat (24 mm × 7.2 mm ID) total 3.55 cm³, representing a 2.25 cm³ chamber and about 1.30 cm³ of compliant volume. This partition is an estimate. At 1.1769 kg/m³ and 347.23 m/s the first section has a characteristic impedance of 3.18 MPa s/m³. The next 590 mm expands from 9.2 to about 45 mm. An estimated two-stage flare ends at 90 mm ID. The bore editor shows average taper diameters. The solver subdivides the tapers.

[The drilling table](../Source/Audio/Instruments/Soprano.h) uses the tip as its origin. The measured neck and body octave vents lie 40 and 130 mm from the cone seat, hence 84 and 174 mm from the tip. Radii are 0.85 and 1.4 mm respectively, each with 4 mm chimney length. The other 19 openings are a reduced, estimated layout informed by cone length and passive resonances. Pad lift, bell profile and the simplified main-key linkage still need measurements from one specimen. The [chart](../docs/physmod-imp/fingerings.csv) runs from mouthpiece to bell and skips octave vents when reporting the main outlet.

The body vent opens for concert 72–78 and the neck vent for 79–87. Keys 72–83 repeat the main fingering one octave down. The palm keys use additional openings in the second register. The common single-reed network preserves traveling waves through 6 ms changes of open area. Edited bores keep their own dimensions and use the fallback transition.

The pressure-driven reed uses estimated loaded resonance 3 kHz, Q 0.6, width coefficient 0.25 and closing pressure 4.75 kPa at normal dynamics. The player has four shared embouchure responses (low, middle, octave and palm). The bands act on returning pressure. Without bore feedback they decay. No note frequency or selected pickup partial enters the player.

## Verification

The independent ideal-cone check gives about 212 Hz from the 667 mm path and 151 mm virtual apex extension. Chen reports 207 Hz on their soprano. Small-signal waveguide results with all pads closed were 211.1, 210.8 and 210.5 Hz at 44.1, 48 and 96 kHz respectively.

Holding the main keys fixed gave the following passive impedance peaks at 48 kHz. The body vent suppresses the first peak less effectively around written G♯5, consistent with Chen's observations. The switch to the neck vent preserves a stronger second peak on written A5.

| Concert key | Octave vent | First peak Hz | Second peak Hz | Peak magnitudes relative to inlet impedance |
|---|---|---:|---:|---|
| F♯5 | Closed | 373.3 | 745.7 | 34.2 / 47.6 |
| F♯5 | Body | 423.9 | 762.8 | 14.1 / 29.5 |
| F♯5 | Neck | 422.3 | 753.7 | 9.2 / 46.3 |
| G5 | Closed | 391.2 | 779.3 | 33.0 / 41.5 |
| G5 | Body | 438.0 | 802.4 | 16.3 / 24.7 |
| G5 | Neck | 442.8 | 784.3 | 10.1 / 42.8 |

The dry Debug VST3 capture used the [standard settings](instruments.md#procedure-for-each-instrument) on both builds with nominal tuning. Offline autocorrelation covered 440–600 ms per note. At CC11 80 the median absolute distance from equal temperament went from 462.7 to 22.7 cents. All 32 sustained periods rose in sequence. The largest revised offset was about +73 cents on C6. No assumption is made that all remaining deviations are natural. The original-level comparison is in local output `Output/Sax/Sax-AB.mp4`. The single-sweep timeline is in `Pitch.csv`.

Median sustained spectral centroid fell from 1340 to 824 Hz with median level near −32 dBFS in both runs. The longest time to reach 10% of sustained power increased from 30 to 110 ms in 10 ms windows. Listen particularly for darker tone and slower attacks. These measurements cannot establish a perceptual match to a recorded instrument.

Independent full-length voice renders at CC11 48, 80 and 104 had median offsets of 29.2, 22.7 and 20.7 cents in absolute value. No sustained octave slips appeared in these sweeps. [SopranoTest](../tests/SopranoTest.cpp) covers both solvers, three rates, octave linkages, edited input geometry, pressure continuity and ascending and descending slurs. Slur checks establish finite output and continuity, not a listening verdict. The register regression checks display-label independence. The Arabesque score regenerates with the updated preset name.

See the [factory audit](concert-tuning.md) for the octave damping revision and three-rate register checks.
