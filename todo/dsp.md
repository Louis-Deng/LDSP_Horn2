# DSP plan

- [ ] [Timbre research and implementation plan](timbre.md) covers all 15 factory preset inlets, excitation timing, resonance and listening tests. See the [proposed order](timbre.md#recommended-order) for improvements without pitch assistance or harmonic selection. The first implementation is in place. See [measurements and outstanding faults](timbre.md#verification-results).

The [preset bank and verification results](plan.md#instrument-bore-research-log) cover both engines and the lock rules for measured geometry.


[0.4.2 selective randomization](randomize.md).

See the [shared plan](plan.md) and [acoustic theory](../docs/physmod-imp/theory.md). Both methods use the same custom or preset bore in the plugin. The regression tests retain the stepped pipe from Louis Deng’s hw6q1.m and hw6q2.m, based on Gary P. Scavone’s examples.

## Status

- [x] [Bore.h](../Source/Audio/Bore/Bore.h) implements the Q1 and Q2 inlet responses with the same integer delays and radiation filter. Both run continuously on one drive. Changing the bore selector switches between mathematically equivalent outputs, so expect little or no audible difference with this fixture.
- [x] Q1 multiplies the transmission matrices as delay polynomials and realizes their pressure/flow ratio as a sparse IIR. This avoids IFFT truncation and block latency for each prepared geometry. Q2 uses circular buffers and scattering. Both adapt the 8 mm reflection filter by frequency warping, an approximation pending validation against reflpoly.m.
- [x] [BoreTest.cpp](../tests/BoreTest.cpp) passed at 32, 44.1, 48, 88.2, 96 and 192 kHz. The test checks inlet scaling, first junction return, decay, feedback, reset and parity during sustained switching. Run from the repository root with `mkdir -p Builds/tests && c++ -std=c++20 -O2 tests/BoreTest.cpp -o Builds/tests/BoreTest && Builds/tests/BoreTest`.
- [x] [HornVoice.h](../Source/Audio/Voice/HornVoice.h) drives a monophonic bore from [aperiodic pressure](../Source/Audio/Excitation/PressureDrive.h). See [player parameters](#player-parameters) below.
- [x] [VoiceTest](../tests/VoiceTest.cpp) covers both solvers and all three sources at 44.1, 48, 88.2 and 96 kHz. It checks reinitialization, stale note-offs, bounded output, release and identical Unrestricted output for keys 45 and 93 under identical pressure and geometry.
- [ ] Compare onset, register selection and pitch stability with recorded players across a wider range of blowing pressures.
- [x] Compared the three-section impulse against the [updated MATLAB functions](../matlab/README.md) in GNU Octave 9.4. [ReferenceTest.cpp](../tests/ReferenceTest.cpp) passed at 32, 44.1, 48, 88.2, 96 and 192 kHz. The largest normalized C++ error was under 2.73 × 10⁻⁸. With the same IIR termination, the Q1 and Q2 complex spectra differed by less than 2.15 × 10⁻¹⁰ after normalization.
- [x] Verified the 350 mm single-cylinder fixture at 44.1 kHz. [BoreTest.cpp](../tests/BoreTest.cpp) also exercises generated profiles at 3, 4, 128 and 257 sections. The last case checks the shared generator beyond the legacy 128-section limit.
- [x] Added approximate thermoviscous losses and external radiation for mapped instruments. See [mapped instrument path](../docs/physmod-imp/theory.md#mapped-instrument-path).
- [x] The 0.4.1 development build of the hosted Debug VST3 passed the MIDI audio smoke test and UI automation and preset checks. The host reported finite stereo output.
- [ ] Compare rendered audio for all four combinations in a DAW and test switching under sustained notes.

## Segment count and acoustic resolution

The editor and solvers use [Profile](../Source/Audio/Bore/Profile.h) to generate the same 1–512 cylinders, default 64. The [randomization specification](randomize.md) covers the extended range and locks. Without seed overrides, 3–128 sections retain the legacy boundary jitter and radius walk. The fixed MATLAB fixture remains separate.

A worker builds replacement profiles. The audio thread swaps prepared buffers and crossfades for 5 ms. Both engines apply one-way gain per physical section, including when numerical delay intervals collapse.

The segment count describes the requested geometry. The effective number of propagation delays depends on the host rate. At 44.1 kHz, sound travels about 7.87 mm per sample, so the default pipe spans about 23 one-way samples. Assigning even one sample to every segment at a setting of 128 would make the pipe sound much longer. Both engines round cumulative boundary positions and collapse slices that occupy no samples, retaining the inlet and outlet radii. This preserves the total travel time to integer-sample precision. The display can therefore show finer detail than the acoustic simulation resolves.

## Host sample rate

On every `prepareToPlay`, pass the current host rate to `HornVoice::prepare`. Recompute the 5 ms control smoothing, 20 Hz DC blocker, integer section delays and radiation biquad. Rebuild the Q1 transfer polynomials from those delays and coefficients. Prepare the breath filters and recompute jet travel in samples at the current rate. Preparation clears active notes, filter states and delay histories. A held note needs a new note-on after a host rate change.

The 44.1 kHz constant is the calibration rate of Scavone’s 8 mm filter. For an outlet radius $a$ in metres, the frequency substitution uses the effective rate $f_s a / 0.008$ to approximate the low-frequency delay. It does not refit the radiation response at high frequencies. The original three-cylinder fixture rounds each one-way delay to the nearest sample, so resonances can shift with rate.

The bore and voice tests reuse an instance across rate increases and decreases. The bore test checks the first odd-sample echo against the warped radiation filter's second impulse sample, which isolates the outlet from even-length junction reflections. [PressureDriveTest](../tests/PressureDriveTest.cpp) checks repeatable noise after reset, fluctuations without 50 ms repetition, settling under constant drive and response to returning pressure at five rates from 32 to 192 kHz.

## Shared acoustic interface

Use `Bore::prepare(sampleRate)` for the original three-cylinder regression fixture and `reset()` to clear all acoustic state. Before calling `process(U, waveguide)`, read `feedback(waveguide)` for the returning contribution to normalized pressure. The result of processing is $p_{in}/Z_{c,1}=U+\text{feedback}$.

For variable geometry, configure each bore from the same inlet-to-outlet list of lengths and radii, air properties, sample rate, losses and termination. Keep geometry in metres, pressure in Pa and volume flow in m³/s. Prepare storage before playback. Put new audio headers in the corresponding category under `Source/Audio/`.

For the planned mechanical excitation and radiated output, use the following per-sample sequence regardless of host block size.

1. Read the pressure wave returning to the inlet, $p^-$, from past bore state.
2. Solve the selected exciter’s pressure–flow relation together with $p_{in}=2p^-+Z_{c,1}U$. Use a bounded solver and a finite fallback on nonconvergence. Advance mechanical state once per accepted sample.
3. Launch $p^+=p^-+Z_{c,1}U$, advance the bore and obtain the outlet signal. Keep inlet pressure available for impedance tests.
4. Apply the same radiation-to-listener model and output gain to both methods. Preserve any physical propagation delay inside the model.

## Remaining DSP work

1. **Reference checks.** Preserve the [single-cylinder regression](plan.md#first-regression-test). Verify that equal radii produce no scattering and a lossless junction conserves acoustic power.
2. **Matrix analysis.** Build an offline `ImpedanceAnalyzer` from `ZinMatrix.m` and `reflpoly.m`. Compute complex input impedance by transforming the outlet load back to the inlet. Also derive outlet volume flow per incident inlet wave from the full two-port matrix. Keep the current polynomial method for integer delays. If a later frequency-dependent model needs convolution, prepare causal kernels off the audio thread, check for wraparound and ensure the feedback path adds no block delay. Compare reconstructed impedance with the original complex spectrum.
3. **Fractional delays.** Retain integer mode for regression tests. Add stable fractional delays to Q2 and use the same physical lengths for Q1. Check tuning and phase at multiple sample rates, including short sections where a naive delay would round to zero.
4. **Propagation losses.** Add matched thermoviscous attenuation and dispersion to both engines, with a bypass for the MATLAB baseline. Check resonance widths and passive decay.
5. **Radiation.** Fit the outlet reflection for each supported radius and sample rate against the Levine–Schwinger approximation. Reserve the supplied IIR coefficients for the 8 mm, 44.1 kHz fixture. Derive outlet flow in Q2 from incident and reflected pressure waves and compare it with Q1 before applying the shared listener model.
6. **Excitation and integration.** Validate the implemented one-degree-of-freedom lip and reed valves against recorded transient and steady-state behaviour. Compare the reduced jet model against a measured jet response.

## Verification and switching

- Use the [matched comparison procedure](../docs/physmod-imp/theory.md#comparing-the-results) and check complex spectra, first arrivals and resonance peaks.
- For future methods with distinct responses, prepare a replacement engine off the audio thread when geometry or method changes. Keep the current model active until its replacement is ready. Crossfade the outputs of independent closed loops for either selector change, coalesce rapid requests and retire old state off the audio thread. Never mix feedback histories between models.
- Test Matrix × Lip, Matrix × Reed, Waveguide × Lip and Waveguide × Reed. Exercise sustained notes, release, rapid switching, preset recall, different host block sizes and sample rates. Check for finite output, stable passive decay, clicks, unexpected timing shifts, callback allocations, locks and CPU overruns during transitions.

### Playing techniques

The [register maps](../Source/Audio/Instruments/Technique.h) control fingering, slide length, air and tension. The [vent model](../Source/Audio/Bore/ToneHoles.h) prepares each bore away from the audio callback. See the [playing research](plan.md#7-segment-editing-and-playable-notes) for assumptions. Run TechniqueTest, PlayingBoreTest and HoleTest with C++20 and assertions enabled to check fixed microphone positions, boundaries, mappings and all 930 playable pitch/solver combinations. See the [orchestral model notes](plan.md#15-orchestral-models-and-key-mapping).

### Player parameters

The parameter references come from [OpenWind 0.12.4](https://pypi.org/project/openwind/0.12.4/), file `openwind/technical/default_excitator_parameters.py`. These examples supply starting points for the three source families. They do not measure each preset instrument.

| Source | Reference values | Horn2 choices |
| --- | --- | --- |
| Air jet | FLUTE gives 25 m/s, 4 mm to the edge and convection at half jet speed | Interpolate delay at 0.008 m divided by speed. Focus scales speed and the 400 and 900 Hz filter corners. The −25 feedback gain accounts for the model’s −0.96 inlet reflection and jet direction. |
| Reed | WOODWIND_REED_SCALED cites Chabassier and Auvray, DAFx20in22, table 1. It uses 2700 Hz, Q 6, 5 kPa closure, γ 0.45 and ζ 0.35 | Keep the frequency, closure scale and ζ. Use a pressure coefficient of 0.55 before velocity and air scaling. Effective Q 0.65 damps excessive high modes in this reduced model. |
| Lip | LIPS and LIPS_SCALED cite Fréour et al., JASA 2020. Rest frequency 382 Hz, Q about 3.33, pressure scale 1152 Pa and mouth pressure 5500 Pa | Brass maps set rest frequency from concert pitch, including slide and valve changes. Focus adjusts stiffness. Other mappings use 382 Hz as the starting value. |

Velocity and mapped air drive a 5 ms envelope with synthesized drift and turbulence filtered at 9 Hz and 4.5 kHz. These modulation levels and filters are design choices. The valves respond to pressure difference with opposite opening directions. The jet responds to a delayed perturbation. No MIDI-frequency pulse generator remains. The current algorithm estimates mechanical force using the previous flow and then solves a simplified Bernoulli relation.

In the original 0.5.0 comparison, for each of 465 isolated notes at 48 kHz and velocity 0.8, subtract the mean over 250–500 ms, apply a Hann window and measure the strongest bin as a share of power from 40 Hz up at 4 Hz resolution. Median shares were 0.344% for mouth pressure, 50.97% for left output and 40.12% for right output. The first four clarinet left peaks were 188, 196, 208 and 220 Hz. Six of 30 piccolo notes had no left bin above 10%. Some bassoon notes favor higher modes. Spectral concentration shows that the coupled model generates tones from aperiodic pressure. It does not establish intonation or realism.

### Mapped pitch

Historical behavior before 0.8.0. The current voice has no target-frequency oscillator or selected-partial pickup.

The Mouthpiece setting defaults to 0 cents. For a requested shift of c cents, the first active cylinder changes by L × (2^(-c/1200) − 1), where L includes the current vent correction and any valve or slide extension. This approximates a tuning adjustment for each fingering. A physical instrument with a fixed pull can shift different notes by different amounts. Very short inlet sections retain at least 5% of their length and pass any remaining shortening to the next cylinder. Both solvers use the adjusted path. The mapped player follows the reciprocal pitch ratio with 5 ms smoothing, independently of bend and vibrato. Unrestricted mode only changes the bore. The zero setting uses the existing factory cache. Nonzero settings use the background geometry builder.


A mapped fingering sets a concert-pitch reference for a [Stuart–Landau oscillator](../Source/Audio/Excitation/PlayerMode.h). The oscillator represents a mode of the player. Breath supplies energy, cubic damping limits amplitude, and turbulence and returning pressure perturb the motion. Its phase advances at the target frequency before the perturbation. Changing pitch preserves the state. When a new bore arrives, the next driver takes a copy of this state and starts a separate feedback history. Unrestricted bypasses the oscillator.

The jet uses the motion inside its nonlinear split function alongside the delayed perturbation. For reeds and lips, the mode contributes flow alongside the Bernoulli valve and a resistive inlet load. The mix, coupling and growth coefficients are synthesis choices. This explicit pitch reference changes timbre and makes mapped pitch less sensitive to bore edits. It does not establish that these bores naturally resonate at concert pitch.

Run `c++ -std=c++20 -O3 tests/PitchTest.cpp -o /tmp/pitch && /tmp/pitch` to check both default microphones. The test compares two adjacent 100 ms windows beginning 200 ms after note-on. Each must carry over 25% of its energy at the target and the phase drift must imply less than 25 cents of detuning. It covers all 458 mapped notes at 48 kHz and velocity 0.8 with Waveguide, all 458 factory notes at 44.1 kHz and velocity 0.05 with Matrix through the prepared bank, and a legato piccolo register change followed by release.

In a separate 48 kHz Waveguide sweep at velocity 0.8, the strongest left-channel peak was within 50 cents for 29 of 142 Air Jet notes in 0.5.0 and all 142 with the player mode. Across all 465 notes the count rose from 39 to 465. The measurement used a Hann window over 250–500 ms and parabolic interpolation of log power around the strongest bin at or above 20 Hz. Outlet levels still vary considerably with fingering.

## Piccolo sustain

[Sustain](../Source/Audio/Voice/Sustain.h) follows the [mapped MIDI controls](../README.md#midi-sustain). It smooths live changes with the voice's 5 ms time constant. A shared oscillator modulates breath and player frequency across both sides of a profile fade.

The bend is a reduced model. Squared wheel displacement moves the effective outlet toward the adjacent vent by up to 32% of the spacing, with less travel in higher registers. At the map edges the model extrapolates one chromatic interval. The player follows the inverse length ratio. To represent partial vent losses, a resistive shunt at the inlet scales with wheel travel squared and the ratio of chimney correction to sounding length. Both solvers use the same loaded flow. The nominal bore geometry stays fixed. These are synthesis estimates, without measured piccolo impedance or player calibration.

[PiccoloTest](../tests/PiccoloTest.cpp) measures rendered pitch, modulation and level at 44.1 and 48 kHz on both solvers and checks isolation from the C flute.

### Piccolo mouth pressure

CC11 controls gauge pressure just upstream of the lips. [Fletcher (1975), Eq. 1 and sections I and IV](https://www.phys.unsw.edu.au/music/people/publications/Fletcher1975.pdf) reports a median flute pressure of about 0.008 mbar per Hz and roughly twofold variation between soft and loud playing for two players. Near octave overblow, the upper partials can grow while the fundamental weakens. [Wolfe et al.](https://dael.euracoustics.org/bin/EAA/aaua_dl?document_id=52020) give about 0.2–2 kPa for flute playing. These are flute references. The piccolo adaptation, upper limit, controller positions and modal weights are synthesis choices.

Use a median of 0.8 Pa per Hz, capped at 1500 Pa to limit extrapolation. Linearly interpolate between these knots, then smooth pressure changes over 5 ms. At A5 (880 Hz), the median is 704 Pa.

| CC11 | 0 | 24 | 48 | 80 | 96 | 110 | 127 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Fraction of median | 0 | 0.65 | 0.78 | 1 | 1.14 | 1.30 | 1.65 |
| A5 pressure (Pa, rounded) | 0 | 458 | 549 | 704 | 803 | 915 | 1162 |

Note velocity shapes the attack. Jet speed follows sqrt(2P/ρ) with P in Pa and ρ = 1.2 kg/m³. Speed changes travel time and injected flow. The fundamental and octave modes share bore feedback and the same fingering. The octave contribution grows above median pressure. CC111–127 selects the upper mode with an approximately 20 ms transition during sustain. Using the CC target for the register decision prevents vibrato from toggling it. This is a controlled register transition, not a measured instability threshold. The pressure curve drives the jet directly. Quiet factory notes also receive the linked microphone gain described below.


### Other mapped instruments

All five flute maps share the pressure and overblow model above. Woodwind bends use the local vent spacing, with a minimum spacing for coincident forked fingerings. The editor marks the first open hole at its physical position. The bore calculation keeps its acoustic chimney and fork corrections.

Reed and brass pressure uses the existing valve normalization of 5 kPa. The nominal input is 0.8 times the note’s air multiplier, preserving the previous reference velocity of 0.8. Above CC80 the reed curve uses 65% of the additional pressure to approximate closure. The slide maps bend up to 55 cents, and lip bends range from 40 to 28 cents as harmonic number increases. These are synthesis choices without measured calibration for each instrument. CC11 does not trigger a register change on reeds or brass.

[SustainTest](../tests/SustainTest.cpp) checks pressure monotonicity and bend direction for every supported fingering. It renders each map’s example note with both solvers, including silence, pressure changes, full modulation and release.
### Factory fingering changes and tone

[FactoryBores](../Source/Audio/Bore/FactoryBores.h) prepares the charted playing paths at the host sample rate before playback. A MIDI event selects the matching delay lines. A 5 ms crossfade handles changes during a sustained breath. During a fade only the most recent request waits. Edited segments, nonstandard ports, damping, body types and mismatched fingering maps use the background builder. The audio thread checks the complete profile before accepting a result. The segment lengths remain subject to the integer delay resolution described above.

[HeldKeys](../Source/Audio/Voice/HeldKeys.h) selects the most recent playable key under the current map. Releasing it restores the previous playable key, velocity and MIDI channel controls. Notes outside the chart cannot interrupt a supported note. The B-flat trumpet uses a chromatic valve map.

The mapped player grows at 450 per second at full pressure. The low-register inlet load approaches 0.5 below 90 Hz to reduce ringing during short attacks and returns to 0.2 at 145 Hz. [PickupTimbre](../Source/Audio/Voice/PickupTimbre.h) tracks local pressure and phase with a state-variable filter at each pickup. It adds breath-dependent partials 2 through 8 outside the feedback loop and rolls them off near Nyquist. The coefficients are synthesis estimates. They emphasize odd partials for clarinet and a mixture of even and odd partials for soprano sax. The factory path also applies up to fivefold gain to quiet notes, using the same gain for both channels. Unrestricted mode bypasses the mapped player and harmonic shaping.

[FactoryTest](../tests/FactoryTest.cpp) exercises note priority, rapid transitions and cache eligibility. [PlayingBoreTest](../tests/PlayingBoreTest.cpp) compares the effective path and partial against each interval before and after changing the first segment. [TimbreTest](../tests/TimbreTest.cpp) checks relative harmonic levels at F4 across three host rates. These tests do not establish a perceptual match to recordings.
