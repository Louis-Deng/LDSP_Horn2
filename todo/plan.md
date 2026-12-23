# Horn2 physical modeling plan

**Status** — Version 0.4.0 on `physmod-imp` implements a monophonic prototype with a bore diagram and a shared, randomized profile of 3 to 128 segments. See the [theory and MATLAB references](../docs/physmod-imp/theory.md).

Build two playable bore methods and two independent excitation models. A player should be able to hold a note, change the bore calculation while keeping the same excitation, then compare Lip and Reed on the same bore.

| Excitation × bore | Matrix (Q1) | Waveguide (Q2) |
| --- | --- | --- |
| Lip | Lip coupled to a matrix-derived response | Lip coupled to traveling waves |
| Reed | Reed coupled to a matrix-derived response | Reed coupled to traveling waves |

The MATLAB files cover the passive bore. Developing the two nonlinear exciters and deriving radiated sound are separate tasks. Keep the same geometry, air properties and playing controls across all four combinations.

## Work sequence

1. **Check the bore models.** Verify the single cylinder against the first regression test below. Compare the [Q1 matrix](../matlab/hw6q1.m) and [Q2 waveguide](../matlab/hw6q2.m) implementations with [compareBores.m](../matlab/compareBores.m) using matched geometry, delays, drive and termination.
2. **Build both playable engines.** Follow the [DSP plan](dsp.md) for the matrix response, waveguide sections, junctions, fractional delays, propagation losses, radiation and coupling to the two exciters.
3. **Design the editor in parallel.** Follow the [UI plan](ui.md) for two independent selectors. Place Matrix on the left and Waveguide on the right for the bore, and Lip on the left and Reed on the right for excitation.
4. **Verify the combined instrument.** Exercise all four combinations while playing, switching, automating and recalling presets. Confirm the audible model agrees with the selected controls.

## First regression test

Use the 350 mm cylinder with an 8 mm radius at 44.1 kHz. Start with empty buffers and zero filter state. Apply one unit of volume velocity at sample 0, followed by zeros. Compare inlet pressure divided by the inlet characteristic impedance.

| Zero-based sample | Expected normalized pressure | What it checks |
| --- | ---: | --- |
| 0 | 1 | Inlet scaling |
| 1 through 87 | 0 | No premature return |
| 88 | −0.43316 | Two 44-sample delays, reflection polarity and the sum of both inlet waves |

For the last row, the first reflection coefficient is 0.98 × (−0.221). With zero drive at sample 88, both inlet waves equal that reflection. MATLAB stores this sample at index 89.
