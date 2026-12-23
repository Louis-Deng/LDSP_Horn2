# DSP plan

See the [shared plan](plan.md) and [acoustic theory](../docs/physmod-imp/theory.md). Both methods use a shared randomized bore in the plugin. The regression tests retain the stepped pipe from Louis Deng’s hw6q1.m and hw6q2.m, based on Gary P. Scavone’s examples.

## Status

- [x] [Bore.h](../source/audio-components/Bore.h) implements the Q1 and Q2 inlet responses with the same integer delays and radiation filter. Both run continuously on one drive. Changing the bore selector switches between mathematically equivalent outputs, so expect little or no audible difference with this fixture.
- [x] Q1 multiplies the transmission matrices as delay polynomials and realizes their pressure/flow ratio as a sparse IIR. This avoids IFFT truncation and block latency for each prepared geometry. Q2 uses circular buffers and scattering. Both adapt the 8 mm reflection filter by frequency warping, an approximation pending validation against reflpoly.m.
- [x] [BoreTest.cpp](../tests/BoreTest.cpp) passed at 32, 44.1, 48, 88.2, 96 and 192 kHz. The test checks inlet scaling, first junction return, decay, feedback, reset and parity during sustained switching. Run from the repository root with `c++ -std=c++20 -O2 tests/BoreTest.cpp -o Builds/test-bore && Builds/test-bore`.
- [x] [HornVoice.h](../source/audio-components/HornVoice.h) is a monophonic prototype. MIDI pitch periodically modulates the valve opening. Inlet feedback and breath pressure act on lip and reed openings in opposite directions. A closed-form Bernoulli flow solution includes instantaneous bore impedance. The listener hears DC-filtered, limited inlet pressure.
- [x] [VoiceTest.cpp](../tests/VoiceTest.cpp) passed for Matrix and Waveguide with both Lip and Reed at 44.1, 48, 88.2 and 96 kHz. The test checks reset silence, bounded finite output, MIDI notes 57/69/81 at 220/440/880 Hz, stale note-offs and decay after release. Run `c++ -std=c++20 -O2 tests/VoiceTest.cpp -o Builds/test-voice && Builds/test-voice`.
- [ ] Replace periodic opening modulation with self-oscillating mechanical lip and reed dynamics. Verify onset and stability across playing pressures.
- [x] Compared the three-section impulse against the [updated MATLAB functions](../matlab/README.md) in GNU Octave 9.4. [ReferenceTest.cpp](../tests/ReferenceTest.cpp) passed at 32, 44.1, 48, 88.2, 96 and 192 kHz. The largest normalized C++ error was under 2.73 × 10⁻⁸. With the same IIR termination, the Q1 and Q2 complex spectra differed by less than 2.15 × 10⁻¹⁰ after normalization.
- [x] Verified the 350 mm single-cylinder fixture at 44.1 kHz. [BoreTest.cpp](../tests/BoreTest.cpp) also exercises generated profiles at 3, 4, 128 and 257 sections. The last case checks the shared generator beyond the editor range.
- [ ] Add losses and compute radiated sound. The current bore output is normalized inlet pressure only.
- [x] Hosted Debug VST3 passed the MIDI audio smoke test and UI automation and preset checks. The host reported finite stereo output.
- [ ] Compare rendered audio for all four combinations in a DAW and test switching under sustained notes.

## Segment count and acoustic resolution

The editor and both solvers generate the same ordered list of cylinders from the segment count and random seed. The segment slider covers 3 through 128 cylinders. The integer `geometrySeed` ranges from 0 through 65535 and defaults to 0. Recalling the same count and seed recreates the profile. The three-cylinder MATLAB example remains a separate regression fixture, even when the editor count is three.

For a count $N$, start with a mean length of $180/N$ mm. Move each internal boundary by at most 15% of the mean and keep the endpoints fixed. Individual lengths range from 70% to 130% of the mean and sum to 180 mm. Generate radii with a random walk reflected at 8 and 15 mm, limiting the change between neighbours to 1 mm.

Reserve scratch space during preparation. Use `prepareRandom(rate, count, seed)` on the idle one of two bore instances when the profile changes. During sustained notes, crossfade between the old and new profiles over 5 ms. Each profile computes its own pressure feedback.

The segment count describes the requested geometry. The effective number of propagation delays depends on the host rate. At 44.1 kHz, sound travels about 7.87 mm per sample, so the entire pipe spans about 23 one-way samples. Assigning even one sample to every segment at a setting of 128 would make the pipe sound much longer. Both engines round cumulative boundary positions and collapse slices that occupy no samples, retaining the inlet and outlet radii. This preserves the total travel time to integer-sample precision. The display can therefore show finer detail than the acoustic simulation resolves.

## Host sample rate

On every `prepareToPlay`, pass the current host rate to `HornVoice::prepare`. Recompute the 5 ms control smoothing, 20 Hz DC blocker, integer section delays and radiation biquad. Rebuild the Q1 transfer polynomials from those delays and coefficients. A new note sets phase increment in radians per sample using the current rate. Preparation clears active notes, filter states and delay histories. A held note needs a new note-on after a host rate change.

The 44.1 kHz constant is the calibration rate of Scavone’s 8 mm filter. For an outlet radius $a$ in metres, the frequency substitution uses the effective rate $f_s a / 0.008$ to approximate the low-frequency delay. It does not refit the radiation response at high frequencies. The original three-cylinder fixture rounds each one-way delay to the nearest sample, so resonances can shift with rate. MIDI valve frequency remains independent of those shifts.

Both tests reuse an instance across rate increases and decreases. The bore test checks the first odd-sample echo against the warped radiation filter's second impulse sample, which isolates the outlet from even-length junction reflections. The voice test checks silence after reconfiguration, the first sample against the expected smoothing, DC and pitch coefficients, and the sustained MIDI frequencies.

## Shared acoustic interface

Use `Bore::prepare(sampleRate)` for the original three-cylinder regression fixture and `reset()` to clear all acoustic state. Before calling `process(U, waveguide)`, read `feedback(waveguide)` for the returning contribution to normalized pressure. The result of processing is $p_{in}/Z_{c,1}=U+\text{feedback}$.

For variable geometry, configure each bore from the same inlet-to-outlet list of lengths and radii, air properties, sample rate, losses and termination. Keep geometry in metres, pressure in Pa and volume flow in m³/s. Prepare storage before playback. Put new audio headers in `source/audio-components/`.

For every sample, regardless of host block size, run the following steps.

1. Read the pressure wave returning to the inlet, $p^-$, from past bore state.
2. Solve the selected exciter’s pressure–flow relation together with $p_{in}=2p^-+Z_{c,1}U$. Use a bounded solver and a finite fallback on nonconvergence. Advance mechanical state once per accepted sample.
3. Launch $p^+=p^-+Z_{c,1}U$, advance the bore and obtain the outlet signal. Keep inlet pressure available for impedance tests.
4. Apply the same radiation-to-listener model and output gain to both methods. Preserve any physical propagation delay inside the model.

## Development sequence

1. **Single cylinder.** Implement Q2 (`ZinWaveguide.m`) with a `CylinderSection` containing two circular delays and a stateful `RadiationTermination`. For the supplied 350 mm cylinder at 44.1 kHz, require 44 samples each way. A unit flow impulse gives $p_{in}[0]=Z_c$, then silence through sample 87 and $p_{in}[88]/Z_c=2(0.98)(-0.221)$.
2. **Matrix reference and playable Q1.** Build an offline `ImpedanceAnalyzer` from `ZinMatrix.m` and `reflpoly.m`. Compute complex input impedance by transforming the outlet load back to the inlet. Also derive outlet volume flow per incident inlet wave from the full two-port matrix. Keep the current polynomial method for integer delays. If a later frequency-dependent model needs convolution, prepare causal kernels off the audio thread, check for wraparound and ensure the feedback path adds no block delay. Compare reconstructed impedance with the original complex spectrum.
3. **Multiple cylinders.** Cascade Q1 matrices (`hw6q1.m`) and connect Q2 sections with Kelly–Lochbaum `ScatteringJunction` objects (`hw6q2.m`). Snapshot all delay outputs before computing junctions and the final reflection, then write every new wave and advance pointers. Verify that equal radii produce no scattering and that a lossless junction conserves acoustic power.
4. **Fractional delays.** Retain integer mode for regression tests. Add stable fractional delays to Q2 and use the same physical lengths for Q1. Check tuning and phase at multiple sample rates, including short sections where a naive delay would round to zero.
5. **Propagation losses.** Add matched thermoviscous attenuation and dispersion to both engines, with a bypass for the MATLAB baseline. Check resonance widths and passive decay.
6. **Radiation.** Fit the outlet reflection for each supported radius and sample rate against the Levine–Schwinger approximation. Reserve the supplied IIR coefficients for the 8 mm, 44.1 kHz fixture. Derive outlet flow in Q2 from incident and reflected pressure waves and compare it with Q1 before applying the shared listener model.
7. **Excitation and integration.** Implement independent lip and reed models with distinct opening dynamics, pressure-dependent flow and closure. First exercise both with a prescribed returning wave, then close the loop with each bore. Prepare resources in `prepareToPlay`, render in `processBlock` and restore both selections from plugin state.

## Verification and switching

- Compare like-for-like geometry, delay and termination first. The two single-cylinder scripts use different dimensions. In the original stepped pipe scripts, Q1 rounds round trips to [5, 18, 23] samples and Q2 yields [6, 18, 22]. The updated scripts now share one-way rounding and use identical effective lengths for parity tests. Drive the inlet with $Z_{c,1}$ times a unit flow impulse. The original Q2 uses $Z_{c,3}$, giving 3.515625 times the expected pressure. Compare complex spectra on FFT bins $f_k=k f_s/N$, first arrivals and resonance peaks before evaluating each method's own radiation approximation.
- For future methods with distinct responses, prepare a replacement engine off the audio thread when geometry or method changes. Keep the current model active until its replacement is ready. Crossfade the outputs of independent closed loops for either selector change, coalesce rapid requests and retire old state off the audio thread. Never mix feedback histories between models.
- Test Matrix × Lip, Matrix × Reed, Waveguide × Lip and Waveguide × Reed. Exercise sustained notes, release, rapid switching, preset recall, different host block sizes and sample rates. Check for finite output, stable passive decay, clicks, unexpected timing shifts, callback allocations, locks and CPU overruns during transitions.
