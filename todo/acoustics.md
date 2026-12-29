# Standing waves, tone holes and pitch reliability

[Clarinet construction and Debug VST3 results](clarinet.md) covers the new 24-hole model and the 33-note comparison.

Working tree after the timbre review, before any register-vent overhaul. **Fix the register mechanism and the physical instrument maps separately.** A bore with no nearby resonance and a player that misses an available resonance require different experiments. No runtime pitch target, harmonic filter, per-key compensation or pitch detector is proposed.

## What an opening actually changes

A tone hole connects the bore to a side branch. For small signals the branch flow is approximately local pressure divided by the branch impedance. Low impedance allows flow to escape, changes the reflection and tends to put a pressure minimum near that opening. The standing wave extends beyond a finite chimney. Closing a downstream hole can therefore shift the pitch of a forked fingering. At higher frequencies chimney inertance makes the holes less effective as pressure releases. Above the lattice cutoff more wave energy can travel through the array. The cutoff depends on the holes and their spacing. See [UNSW on cross-fingering and cutoff](https://www.phys.unsw.edu.au/jw/cutoff.html) and [measured baroque flute fingerings](https://phys.unsw.edu.au/music/flute/baroque/A5.baroque.html).

**There is no universal set of eliminated harmonics.** For a mode with a pressure node at the vent, very little flow enters the branch. Near an antinode the same vent can strongly shift or damp the mode. The reactive load shifts resonance frequencies. Radiation and dissipative losses remove energy. For a weak branch the local loss scales with pressure magnitude squared times the real part of branch admittance. A large opening can reshape the entire mode. A missing partial at one microphone can also be local cancellation. Resonances of the passive tube and Fourier harmonics of the played sound are different measurements.

| Idealized geometry | Pressure pattern from the inlet | Consequence |
|---|---|---|
| Cylindrical stopped–open pipe | cos(nπx/2L), n = 1, 3, 5… | At x = L/3 modes 3, 9, 15… have nodes. Modes 1, 5, 7… are exposed. A small vent there favors the third over the first, allowing a twelfth. The boundary conditions already favor odd modes. |
| Open–open cylinder | sin(nπx/L), n = 1, 2, 3… | A midpoint vent leaves even modes near nodes and perturbs odd modes. Real flute octave changes also require jet phase and speed. |
| Truncated cone and reed cavity | Node positions depend on taper, missing apex and cavity | Compute the actual pressure field. Different upper-register fingerings may need different physical octave vents. |
| Brass | The cup, leadpipe, flare, valve loops or slide and lip dynamics interact | No woodwind vent can fix the brass errors. Test impedance peaks, their widths and lip locking on each tubing path. |

The formulas use effective length and ideal terminations. They do not locate a moving register hole in the plugin. A real fixed vent is a compromise across fingerings. See [UNSW clarinet](https://phys.unsw.edu.au/jw/clarinetacoustics.html), [saxophone](https://www.phys.unsw.edu.au/jw/saxacoustics.html), [brass](https://phys.unsw.edu.au/jw/brassacoustics.html) and [Debut, Kergomard and Laloë on tuning twelfths](https://arxiv.org/abs/physics/0309051).

## Bench experiment

[VentResolutionTest](../tests/VentResolutionTest.cpp) uses a rigid volume-flow drive, an open 600 mm cylinder of 7.5 mm radius and a 3 mm chimney. A half-second impulse response removes excitation and pickup choices. At 48 kHz the unvented third-mode peak was about 427 Hz. A 1.5 mm radius vent at 200 mm left it near 427 Hz. Moving the same vent to 300 mm moved the corresponding peak to about 463 Hz and lowered its peak magnitude about 15 dB. This is a model experiment, not a measurement of a clarinet.

### What subdivision fixed

[ToneHoles](../Source/Audio/Bore/ToneHoles.h) already divides each cylinder at the chimney. No two ordinary factory holes rounded to the same station at 32, 44.1, 48 or 96 kHz at default tuning. A 48 kHz sample spans 7.23 mm. Individual openings moved up to 3.57 mm from their specified positions. Nine soprano sax intervals between vents and taper steps were shorter than one sample. More uniform cylinders would leave the same integer grid.

[Bore](../Source/Audio/Bore/Bore.h) now keeps the causal intervals and splits each vented interval into whole samples and a bidirectional first-order allpass residual. At DC the residual delay d uses coefficient (1−d)/(1+d). Wall losses, branch assignment and internal tap mapping use the resulting physical spans. The algorithm reserves at least one sample per retained section. Very close steps can still merge or move, and allpass phase becomes less accurate at high frequencies. [Smith on delay-line interpolation](https://www.dsprelated.com/freebooks/pasp/Delay_Line_Interpolation.html).

With a 4 mm radius side hole, moving its center from 199 through 200 to 201 mm previously gave the same 348.5 Hz peak three times at 48 kHz. The revised calculation gives 350.375, 349.875 and 349.375 Hz on both solvers at 44.1, 48 and 96 kHz, at 0.125 Hz search spacing. This establishes spatial sensitivity. It does not validate the absolute resonance against a real pipe.

## Factory findings

The immediate baseline is the uncommitted timbre build, not the older 0.8.0 commit. At CC11 80 and 48 kHz the 303 woodwind notes improved from 84 to 88 within 50 cents. Their median absolute error among periodic estimates went from 1.74 to 1.61 semitones. All 155 brass renders were byte-identical. Overall 98 became 102 of 458, with 451 periodic estimates. Seven woodwind period estimates changed by over six semitones, indicating mode sensitivity or detector ambiguity. Piccolo median error worsened from 0.62 to 0.73 semitones.

For each fingering, [PassiveResponse](../tests/PassiveResponse.cpp) sends a unit outgoing pulse at a matched inlet and records the return. The [offline review](../scripts/resonance_review.py) computes normalized input impedance (1+R)/(1−R), locates minima for jets and maxima for valves, and compares them to independently estimated played periods. No peak strength threshold is imposed. A nearby weak extremum may not sustain a note. The analysis cannot establish causation by proximity alone.

| Factory group | Keys | Passive extremum within 50 cents | Played within 50 cents |
|---|---:|---:|---:|
| Three historical flutes | 75 | 22 | 15 |
| Concert flute and piccolo | 67 | 65 | 37 |
| Clarinet | 33 | 30 | 16 |
| Soprano sax | 32 | 0 | 1 |
| Oboe and English horn | 64 | 8 | 14 |
| Bassoon | 32 | 16 | 5 |
| Brass | 155 | 74 | 14 |
| Total | 458 | 215 | 102 |

- **Geometry and map mismatch.** 161 targets have no detected extremum within 100 cents. Lissieu key 62 requests 293.7 Hz, has a minimum at 334.8 Hz and sounds at 334.3 Hz. Preserve the historical dimensions and label its native tuning. The F4 sax reduction is currently used across 32 keys. Verify the actual extent of the source instrument before fitting full-range fingerings.
- **Register selection.** 50 targets have an extremum within 50 cents but the detected period misses by over 600 cents. Clarinet keys 50 and 69 have the same closed network with peaks near 148, 449 and 744 Hz. Key 69 requests 440 Hz. Both channels give a period near 738 Hz. [Technique](../Source/Audio/Instruments/Technique.h) changes harmonic and player settings but supplies no dedicated speaker vent. The first clarinet register band is centered at 300 Hz and the next at 900 Hz. Test how strongly this steers the wrong mode. Horn in F has 16 nearby passive peaks and no played successes. Test the valve separately.
- **Measurement limits.** The 200 ms active window can confuse subharmonics, attacks, or long bass periods. Confirm anomalies against inlet flow, both pressure channels, spectrograms and longer settled windows. The error labels are for analysis only.

## Prioritized overhauls

1. [ ] **Build a measured clarinet first.** Replace the 18 nominal stations with physical holes and key linkages from [Debut et al., Table 3](https://arxiv.org/pdf/physics/0309051#page=22), including their register hole 24. Reconcile the mouthpiece reference planes, bell and closed pad volumes. Use a fixed speaker vent with actual radius, chimney and key lift. Compare keys 50/69 and all paired twelfths with the same lower fingering. Measure first-to-second impedance peak ratio, upper peak shift and attack success. Never slide a vent to match a requested pitch.
2. [ ] **Separate bore selection from player stability.** Sweep pressure up and down, initial turbulence, attack rate, slurs and embouchure at fixed physical settings per register. Compare passive return, valve motion and sounding mode with the provisional register band bypassed or broadened. Check pressure-flow energy and the previous-sample valve force approximation. Test a passive velocity-dependent pressure drop across the register hole. A [recent clarinet study](https://arxiv.org/abs/2601.01981) found localized nonlinear loss important for transitions in its model.
3. [ ] **Replace generic openings.** The current linear shunt uses shared resistance, radius ratios, a simple end correction and half area for partially open holes. Add series junction corrections, pad-gap impedance, undercutting and chimney propagation where needed. Compare isolated holes, pairs, forks, closed pads and open arrays with an independent transfer-matrix calculation. [Waveguide tonehole lattice study](https://www.music.mcgill.ca/caml/lib/exe/fetch.php?media=publications%3Aicmc97_scavone.pdf). Both current solvers share delays and wall filters, so agreement cannot detect shared errors.
4. [ ] **Rebuild the conical reeds and brass from complete profiles.** Test true conical sections against the stepped reductions. Measure missing-cone volume, neck, bocal, register vents, bell cutoff and valve-loop positions. For brass fit a pressure-driven lip opening with physical mass, damping and rest gap, then test onset and mode jumps on unchanged tubing. For flute replace the proxy cork compliance with the embouchure junction and upstream stub, and test jet transit time and edge feedback.
5. [ ] **Bound waveguide approximations.** Compare 48 kHz with 2× and 4× internal rates at identical physical dimensions. Check short junctions, filter phase, nonlinear aliasing, passivity and peak bandwidth. Measure the open-hole cutoff, especially for cross fingerings. External radiation is currently summed only at the microphones. [Lefebvre et al.](https://arxiv.org/abs/1207.5490) show that mutual radiation can also change the bore load. Compare an offline coupled reference before adding real-time cost. Use measured or multidimensional reference loads where the plane-wave assumption fails.
6. [ ] **Verify transitions.** Current note changes crossfade between prepared columns. Compare with continuously varying hole admittance and preserved traveling waves. Check energy transients, repeated attacks and legato. Report failed starts, wrong registers, unclassified periods, and cents by instrument and dynamic. Require unchanged label-invariance tests before accepting any calibration.

## Reproduce

Use Python with NumPy and run from the project root. The CSV contains the first six extrema for inspection. The nearest-mode search considers all extrema from 20 to 8000 Hz. The 250 ms passive response is zero-padded for interpolation, which does not add measurement resolution.

```sh
mkdir -p Builds/vents Output
c++ -std=c++20 -O3 -I. tests/PassiveResponse.cpp -o Builds/vents/probe
c++ -std=c++20 -O3 -I. tests/TimbreRender.cpp -o Builds/vents/render
Builds/vents/probe > Builds/vents/passive.raw 2> Builds/vents/passive.csv
Builds/vents/render 80 > Builds/vents/final.raw 2> Builds/vents/final.csv
python3 scripts/resonance_review.py Builds/vents Output/Resonance.csv
c++ -std=c++20 -O3 tests/VentResolutionTest.cpp -o Builds/vents/check
Builds/vents/check
```
