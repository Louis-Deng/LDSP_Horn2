# Horn2 editor

The [instrument selector and hosted checks](plan.md#instrument-bore-research-log) cover preset selection, diagram refresh and Reset.


[0.4.2 selective randomization](randomize.md).

The editor uses a compact 720 × 474 layout with a title and version above two selector panels and a bore profile. Each selector panel contains a two-position toggle. Both choices remain visible and each toggle has exactly one selected side.

| Control | Parameter | Left (0) | Right (1) | Default |
| --- | --- | --- | --- | --- |
| Excitation | `excitation` | Lip | Reed | Lip |
| Bore method | `boreMethod` | Matrix ([Q1](../matlab/hw6q1.m)) | Waveguide ([Q2](../matlab/hw6q2.m)) | Waveguide |

## Progress

- [x] Draft the [editable layout](../Source/Design/EditorLayout.svg) with teal excitation and blue bore controls.
- [x] Implement [two independent selectors](../Source/PluginEditor.cpp). Clicking either side selects it directly. Tab moves between groups and Left or Right chooses a side. Each segment has a descriptive accessible title and radio-button state.
- [x] Bind each selector to its own JUCE choice parameter. Preserve the order above for automation and preset compatibility.
- [x] Compare the Linux Debug VST3 recording with the SVG. Before 0.4.2 the JUCE host passed 16 checks comparing visible selections and parameter values during mouse clicks, Tab and arrow navigation, host changes across all four combinations, state restoration and editor reopening.
- [ ] Check accessible announcements and focus in target DAWs. Verify that the selected models agree with the audible output during sustained switching.
- [ ] When adding model-specific controls, keep common controls in place and retain inactive model settings across switches. Update the SVG alongside the editor.

Use the [four-configuration capture](plan.md#hosted-capture). Compare selector states and the inlet illustration in every slot. The SVG illustrates three segments for clarity. The default recording shows 64.

## Bore profile

- [x] Show the active Lip or Reed at the inlet. Repaint the schematic when the host or player changes excitation.
- [x] Share one count across Matrix and Waveguide using the [legacy parameter and extended override](randomize.md#presets-and-automation). The slider and editable number span 1 to 512, with 64 selected initially.
- [x] Use `Profile::geometry` to draw the same section lengths and radii as the DSP. Mark internal boundaries even where adjacent radii match. At higher counts, hide crowded dimensions. The schematic shows physical geometry and the selected exciter, without estimating acoustic pressure or motion.
- [x] Before 0.4.2, verified 3 and 128 sections via slider clicks, 16 and 128 via host automation, and two successive randomizations. Reset restored the original three-section drawing pixel for pixel. The 16-section drawing also matched after preset recall and editor recreation.
- [x] Implement the [die, lock checklist, attenuation readout and Reset](randomize.md). Lock dependencies preserve physical dimensions. The three-section layout is an example.
