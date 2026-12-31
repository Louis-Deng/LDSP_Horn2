# Horn2 0.4.2 selective randomization

The [1.2.0 preset menu](ui.md#instrument-preset-menu) keeps the die and checklist. A roll marks the source instrument customized and switches to unrestricted mapping internally. Changing locks alone leaves the preset intact.

Click the die to roll every unlocked setting. Click the checklist beside it to change locks without rolling. **Checked means locked.** Locks affect the die only. Manual edits, automation, Reset and preset recall remain available.

A new instance starts with Lip, Waveguide, 64 sections, a 180 mm bore, seed zero, 0.00 dB added attenuation and all locks clear. **Reset** restores the seed-zero profile at the current count, 180 mm and 0.00 dB. It keeps both selectors and the checklist.

## Seven locks and operating ranges

| Checklist item | What a roll can change |
| --- | --- |
| Segment count | 1–512 sections. Sampling on a logarithmic scale gives small counts a chance to occur often. A single section is a cylinder. |
| Segment lengths | Each section receives 5–800% of the mean length. The generator distributes the available length across weighted sections and redistributes any excess above the cap. A single section takes the full length. |
| Bore diameters | A logarithmically sampled base diameter and smooth sinusoidal contour produce diameters from 2 to 120 mm. The contour keeps the largest diameter within 1.5 times the smallest, even after delay collapse. |
| Attenuation | 0–48 dB of added one-way loss, biased toward low loss. |
| Total length | 30–540 mm, sampled on a logarithmic scale and rounded to whole millimetres. |
| Bore method | Matrix or Waveguide with equal probability. |
| Excitation | Lip or Reed with equal probability. |

A roll can repeat a value. For example, lock **Bore diameters** and **Total length** to redistribute the sections along a fixed length without changing their diameters. Lock the selectors and attenuation too if you want to hear only the effect of the new lengths.

- Locking **Segment lengths** also fixes count and total length. Locking **Bore diameters** fixes count. Dependent rows appear checked and disabled. Removing the dependency restores the previous explicit check.
- Locking only **Total length** still allows redistribution and count changes. Locking **Attenuation** keeps the displayed dB value constant across count changes.
- When all settings are locked, the die is disabled. Presets store the explicit locks. The editor recalculates the dependent locks on recall.

## Attenuation knob and listener

The amber knob shows positive one-way loss. Turning clockwise increases loss. The default and minimum are **0.00 dB**. Double-click to restore that value. The outlet reflection keeps its existing calibration. Each physical section receives the same share of the loss, as described in the [attenuation equations](../docs/physmod-imp/theory.md#added-attenuation).

The knob uses $L = 48 x^2$ dB for normalized position $x$, so 25% travel gives 3 dB. Following [HybridReverb2](https://github.com/Louis-Deng/HybridReverb2/blob/f98e6a1dd24e5de67ae16693fcc620a48eb8dcb9/Source/PluginEditor.cpp), a JUCE slider attachment binds the knob to `attenuationDb`. The [editor](../Source/Plugin/PluginEditor.cpp) initializes the two-decimal readout after attachment and refreshes it on value changes.

The die draws a uniform $u$ from 0 to 1 and sets $L = 48u^6$ directly in dB. Before rounding and safety checks, the median roll is 0.75 dB, or about 0.917 one-way amplitude. About 52% of rolls retain at least 90% amplitude and about 11% exceed 24 dB loss. The sixth power creates the bias toward unity.

## Presets and automation

- The original `segmentCount` parameter retains its 3–128 mapping. A nonzero `extendedCount` overrides it. Moving the editor slider back into 3–128 clears that override. In a host, set `extendedCount` to zero to return control to `segmentCount`.
- The [profile generator](../Source/Audio/Bore/Profile.h) uses `lengthSeed` and `diameterSeed` independently. A zero override uses the corresponding part of the original `geometrySeed` profile. This preserves 0.4.1 preset geometry at its original 180 mm length.
- The [processor](../Source/Plugin/PluginProcessor.cpp) stores total length in millimetres and total added loss in dB. The `locks` parameter is a bit mask with bits 0–6 in the table order.

## Rendering and limits

Before publishing a roll, the die probes a normalized impulse for approximately two round trips plus 64 samples. If eight attempts fail, the editor reports the rejection and keeps the previous settings. During playback, the bore checks for nonfinite state, excessive feedback and disagreement between the two solvers. A failed bore is silenced.

A worker prepares replacement profiles. At a block boundary the audio thread takes a ready profile and crossfades the old and new responses over 5 ms during playback. Rapid requests can skip intermediate profiles. Selector automation and asynchronously prepared geometry can take effect in different blocks.

The 540 mm cap limits delay storage and matrix tap count. A 0.4.1 stress test at 192 kHz with 512 equal sections over 3000 mm, alternating 8 and 12 mm diameters, exceeded 0.001 absolute normalized error at sample 56. This combination lies outside the operating range.

## Verification

From the repository root, run `c++ -std=c++20 -O2 tests/ProfileTest.cpp -o Builds/tests/ProfileTest && Builds/tests/ProfileTest` after creating `Builds/tests/`. [ProfileTest.cpp](../tests/ProfileTest.cpp) exercises geometry under all 128 masks, seed compatibility, attenuation distribution, section bounds, gain through collapsed delays, parity and sustained notes at rate and count extremes.

Run the [standard four-configuration capture](plan.md#hosted-capture) with fresh defaults. Separately exercise the die, checklist, knob, host automation, Reset, preset recall and editor reopening. Long-duration stability and real-time CPU headroom at small host block sizes remain release checks.
