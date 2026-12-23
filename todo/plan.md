# Horn2 physical modeling plan

[0.4.2 selective randomization](randomize.md).

Horn2 is a monophonic MIDI instrument. It starts with Lip, Waveguide and 64 seeded segments. Both bore methods share geometry, air properties and radiation. Switch methods on a held note to compare them with the same excitation. The [theory](../docs/physmod-imp/theory.md) separates the three-cylinder MATLAB fixture from the playable geometry.

## Hosted capture

Record one continuous 8.1-second stereo video covering all four configurations at 64 segments, 180 mm total length, zero seeds and 0.00 dB added attenuation. Keep the editor and meters visible. Verify the selected parameters, silent lead-in and finite, audible output on both channels for each configuration.

| Seconds | Excitation | Bore | MIDI note on / off in seconds |
| --- | --- | --- | --- |
| 0.0–0.1 | Silence | — | None |
| 0.1–2.1 | Lip | Matrix | 0.10 / 2.05 |
| 2.1–4.1 | Reed | Matrix | 2.10 / 4.05 |
| 4.1–6.1 | Lip | Waveguide | 4.10 / 6.05 |
| 6.1–8.1 | Reed | Waveguide | 6.10 / 8.05 |

Select each pair before triggering a fresh MIDI note 60 at velocity 0.8. Hold for 1.95 seconds and allow 50 ms release in every slot.

## Development priorities

- Follow the [DSP plan](dsp.md) for mechanical self-oscillation, fractional delays, thermoviscous losses, radiation fitting and radiated output. The current voice uses periodic valve motion with nonlinear feedback and monitors inlet pressure.
- Follow the [UI plan](ui.md) for controls and accessibility. Test sustained switching, automation and preset recall separately from the fresh-note capture.
- Validate 64-bit Release builds on Linux and Windows (VST3) and macOS (VST3 and AU).

## First regression test

Use the 350 mm cylinder with an 8 mm radius at 44.1 kHz. Start with empty buffers and zero filter state. Apply one unit of volume velocity at sample 0, followed by zeros. Compare inlet pressure divided by the inlet characteristic impedance.

| Zero-based sample | Expected normalized pressure | What it checks |
| --- | ---: | --- |
| 0 | 1 | Inlet scaling |
| 1 through 87 | 0 | No premature return |
| 88 | −0.43316 | Two 44-sample delays, reflection polarity and the sum of both inlet waves |

For the last row, the first reflection coefficient is 0.98 × (−0.221). With zero drive at sample 88, both inlet waves equal that reflection. MATLAB stores this sample at index 89.
