# Comparing the stepped pipe models

Run these commands from this directory in MATLAB or GNU Octave.

```matlab
compareBores;                    % headless regression at 44.1 kHz
hw6q1                            % matrix with polynomial radiation
hw6q1('iir', 48000)              % matrix with matched digital termination
hw6q2(48000)                     % waveguide at the same rate
[Z, h, f] = hw6q2(96000);        % return data without plotting
soundsc(h, 96000)                % optional playback
```

Both functions return complex inlet impedance, pressure from a unit inlet flow impulse, and frequencies in Hz. The polynomial option preserves the analytic reference from the original Q1. Use `'iir'` to compare the two algorithms with the same termination. Both models now round the one-way propagation time of each section before computing the round trip. The frequencies include Nyquist and correspond to the actual FFT bins. Q2 scales the impulse by the inlet impedance and snapshots the incoming waves before scattering.

The reference rate is 44.1 kHz. The matched filter uses a first-order allpass substitution at other rates to preserve the low-frequency delay. This approximation does not guarantee identical high-frequency radiation. The test duration allows the impulse response to decay before the FFT. The original 20,000 samples left a measurable tail.

See the [model equations and credits](../docs/physmod-imp/theory.md).

## Compare against C++

From the repository root, export the normalized impulse in Octave and pass it to the C++ test. Use the same rate for both commands. No JUCE installation is required.

```sh
mkdir -p Builds/tests
octave-cli --eval "addpath('matlab'); x=compareBores(48000); save('-ascii','-double','Builds/tests/response.txt','x')"
c++ -std=c++20 -O2 tests/ReferenceTest.cpp -o Builds/tests/ReferenceTest
Builds/tests/ReferenceTest 48000 < Builds/tests/response.txt
```
