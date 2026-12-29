# Horn2 acoustic theory

**Q1 and Q2 describe the same stepped pipe using two different methods.** Q1 computes a frequency response by cascading transmission matrices. Q2 propagates pressure waves through delay lines one sample at a time. Either bore can couple to a lip or reed model. The supplied scripts excite the bore with an impulse and do not model either vibrating source.

See the [implementation plan](../../todo/plan.md) for the playable modes and independent excitation controls.

![Signal flow for one cylinder, junction scattering and the frequency-domain check](cylindrical-pipe.svg)

## 1. MATLAB references

| Source | Role |
| --- | --- |
| `ZinMatrix.m` | Gary P. Scavone’s single-cylinder transmission matrix and inverse FFT |
| [`hw6q1.m`](../../matlab/hw6q1.m) | Louis Deng’s three-section adaptation of the matrix model (Q1) |
| `ZinWaveguide.m` | Gary P. Scavone’s single-cylinder digital waveguide and FFT |
| [`hw6q2.m`](../../matlab/hw6q2.m) | Louis Deng’s three-section adaptation with Kelly–Lochbaum scattering (Q2) |
| [`reflpoly.m`](../../matlab/reflpoly.m) | Gary P. Scavone, CCRMA, February 1999. Polynomial approximation to unflanged pipe reflection magnitude and end correction used in the matrix scripts |

The scripts use a plane-wave model with rigid walls, omit thermoviscous wall losses, and allow energy to leave through the open end.

## 2. Fundamental building blocks

### A. Pipe geometry

For a cylinder of length $L$ and internal radius $a$ in metres, the area $S$, characteristic impedance $Z_c$ and one-way delay $D$ in samples are

$$
S = \pi a^2, \qquad Z_c = \frac{\rho c}{S}, \qquad D = \frac{L f_s}{c}.
$$

The scripts use air density $\rho = 1.1769$ kg/m³, speed of sound $c = 347.23$ m/s and sample rate $f_s = 44{,}100$ Hz. Doubling the radius divides the impedance by four. Doubling the length doubles the propagation time. The waveguide rounds each one-way delay to an integer.

### B. Bidirectional wave propagation

Take positive volume flow toward the outlet. At a given cross-section, $p^+$ travels toward the outlet and $p^-$ toward the inlet. Pressure $p$ in Pa and volume velocity $U$ in m³/s satisfy

$$
p = p^+ + p^-, \qquad U = \frac{p^+ - p^-}{Z_c}.
$$

At the inlet this gives $p^+ = Z_c U + p^-$ and $p_{\mathrm{in}} = Z_c U + 2p^-$. The returning wave provides feedback to the lip or reed. Both exciters must account for the current flow’s immediate pressure contribution.

Input impedance is the frequency-domain ratio

$$
Z_{\mathrm{in}}(\omega) = \frac{P_{\mathrm{in}}(\omega)}{U(\omega)}.
$$

With a unit discrete flow impulse, the FFT of the inlet pressure estimates this impedance. A separate outlet transfer is needed to predict radiated sound.

### C. Open-end radiation

An unflanged open end reflects low-frequency pressure with reversed polarity. The reflection magnitude and phase vary with frequency. Following Levine and Schwinger [1], `reflpoly.m` takes $ka$, where $k = \omega/c$, and returns magnitude $r$ and normalized end correction $\ell$. The matrix scripts use

$$
R_{\mathrm{end}} = -0.98\,r\,e^{-2jka\ell}, \qquad
Z_L = Z_c\frac{1 + R_{\mathrm{end}}}{1 - R_{\mathrm{end}}}.
$$

Here $Z_c$ belongs to the outlet section. The factor 0.98 adds loss. Above $ka = 3.8317$, the script extends the end correction with a fitted tail.

The waveguide scripts approximate this boundary with a second-order IIR filter applied to the outgoing wave at the outlet.

$$
R_{\mathrm{end}}(z) =
0.98\frac{-0.221 - 0.4108z^{-1}}{1 - 0.3801z^{-1} + 0.0119z^{-2}}.
$$

These coefficients correspond to the example with an 8 mm outlet radius at 44.1 kHz. Preserve the two filter states across samples and recheck the fit when the radius or sample rate changes. Scavone’s comments credit the filter design to his `openpipe` routine, which is separate from the five supplied files.

### D. Junction scattering

At an abrupt area change, pressure and volume flow are continuous. For left and right sections 1 and 2, Kelly–Lochbaum scattering [2] gives

$$
R = \frac{Z_{c,2} - Z_{c,1}}{Z_{c,2} + Z_{c,1}}
  = \frac{S_1 - S_2}{S_1 + S_2}.
$$

The incident waves are $p_1^+$ and $p_2^-$. Compute both outgoing waves from the same pair of incident samples.

$$
p_1^- = R p_1^+ + (1-R)p_2^-, \qquad
p_2^+ = (1+R)p_1^+ - R p_2^-.
$$

Equal radii give zero reflection. For the three radii 15, 10 and 8 mm in the homework scripts, the reflection coefficients from the left are approximately 0.3846 and 0.2195.

## 3. Two ways to compute the bore response

### Q1 · Transmission matrix

Start with the radiation load and work from the outlet back to the inlet. Each section transforms the load at its far end into the impedance at its near end.

$$
Z_{\mathrm{near}} =
\frac{Z_L \cos(kL) + j Z_c \sin(kL)}
     {\cos(kL) + j (Z_L/Z_c)\sin(kL)}.
$$

Use this result as the next section’s load. The last result is the input impedance. The MATLAB script constructs a conjugate-symmetric spectrum and takes an inverse FFT for the time response. A playable Q1 engine needs a causal, stable realization of this response. For a common wave interface, the inlet reflectance is $(Z_{\mathrm{in}}-Z_{c,1})/(Z_{\mathrm{in}}+Z_{c,1})$. It maps outgoing inlet pressure to returning inlet pressure.

### Q2 · Digital waveguide

Use two circular buffers per section. Read all delayed waves, evaluate the inlet, junctions and outlet, then write all new waves and advance each section’s index. For the 350 mm cylinder in `ZinWaveguide.m`, each delay is 44 samples. An impulse at sample zero produces its first return at sample 88, approximately 2.00 ms later.

### Comparing the results

The table describes the original submissions. The [updated functions](../../matlab/README.md) use shared geometry, one-way rounding, inlet scaling and a common FFT grid. Run [compareBores.m](../../matlab/compareBores.m) to compare Q1 and Q2 with the same IIR termination.

| Difference in the supplied examples | How to compare like with like |
| --- | --- |
| `ZinMatrix.m` uses length 20 mm and radius 15 mm. `ZinWaveguide.m` uses 350 mm and 8 mm. | Use the same dimensions in both solvers. |
| For lengths 20, 70 and 90 mm, Q1 rounds round trips to 5, 18 and 23 samples. Q2 doubles rounded one-way delays to 6, 18 and 22. | Match each section’s effective length. Equal total delay alone leaves different internal reflection times. |
| Q2 injects `Zc(3)` at the inlet. | For unit inlet flow, inject `Zc(1)`. The original gain is higher by $(15/8)^2 = 3.515625$. |
| Q1 uses the polynomial radiation model and Q2 uses an IIR fit. | First evaluate the same IIR response in both methods to isolate propagation errors. Then measure the radiation fit separately. |
| The scripts use different FFT lengths and frequency grids. | Compare complex impedance at the same frequencies using $f_m = m f_s/N$ for an $N$-point FFT. |

## 4. From the reference pipe to the instrument

The MATLAB comparison uses the fixed three cylinders of the homework problem. The plugin uses a seeded profile with 64 segments by default. Selecting three segments still generates a profile from the seed. Both sources of geometry use the same pressure and scattering equations. The [DSP plan](../../todo/dsp.md#segment-count-and-acoustic-resolution) documents the generator and its bounds.

Each generated length contributes to a cumulative boundary position $x_i$. The nominal delay to boundary $i$ is $n_i = \mathrm{round}(x_i f_s/c)$ samples. Adjacent boundaries that land on the same sample contribute no propagation interval between them. The solver retains at least one sample at each end of a multi-section bore. A single cylinder uses at least one sample in total. This keeps the total one-way delay close to $L f_s/c$ for total length $L$ in metres even if the number of drawn sections exceeds the number of delay samples.

### Added attenuation

For total one-way loss $A$ in dB and $N$ physical sections, each section transmits pressure with gain $g=10^{-A/(20N)}$ in each direction. For an effective interval that groups $m$ physical sections, Q2 applies $g^m$ in each direction and Q1 multiplies the round-trip delay term by $g^{2m}$. At zero added loss the outlet filter retains its calibrated gain. This scalar control is independent of the wall model below.

### Mapped instrument path

For a mapped bore, [Bore.h](../../Source/Audio/Bore/Bore.h) propagates two traveling waves through each delay and applies five passive relaxation filters per direction. The weights approximate the square-root frequency dependence of boundary-layer loss and scale with length divided by radius. Open chimneys contribute series resistance and inertance. Closed pad cavities contribute compliance with series resistance. Vents that round to the same sample share a junction.

Q1 solves the pressure and flow equations locally to avoid a high-order polynomial with all wall and vent poles. For incident pressures $x,y$, adjacent admittances $Y_L,Y_R$, and total side flow $Y_v p+m$, conservation gives $p=(2Y_L x+2Y_R y-m)/(Y_L+Y_R+Y_v)$. Q2 uses the equivalent reflection coefficient and parallel impedance. Both use the same delay and filter states. The unmounted reference retains its global Q1 polynomial.

The exterior microphone sums delayed, differentiated port flow with spherical spreading. The two-point aperture approximation models the leading angular dependence of a circular piston. The microphone line is 0.25 m off axis. The folded brass path and mutual radiation between vents remain simplified. Fixed broadband trims compensate for normalized pressure scales. The model does not predict calibrated sound pressure level.

## Literature

1. Harold Levine and Julian Schwinger (1948). [On the Radiation of Sound from an Unflanged Circular Pipe](https://doi.org/10.1103/PhysRev.73.383). *Physical Review* 73, 383–406.
2. J. L. Kelly Jr. and C. C. Lochbaum (1962). *Speech Synthesis*. Proceedings of the Fourth International Congress on Acoustics, Copenhagen, paper G42.
