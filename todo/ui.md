# Horn2 editor

The initial editor uses a compact 720 × 474 layout with a title and version above two selector panels and a bore profile. Each selector panel contains a two-position toggle. Both choices remain visible and each toggle has exactly one selected side.

| Control | Parameter | Left (0) | Right (1) | Default |
| --- | --- | --- | --- | --- |
| Excitation | `excitation` | Lip | Reed | Lip |
| Bore method | `boreMethod` | Matrix ([Q1](../matlab/hw6q1.m)) | Waveguide ([Q2](../matlab/hw6q2.m)) | Waveguide |

## Progress

- [x] Draft the [editable layout](../Source/Design/EditorLayout.svg) with teal excitation and blue bore controls.
- [x] Implement [two independent selectors](../Source/PluginEditor.cpp). Clicking either side selects it directly. Tab moves between groups and Left or Right chooses a side. Each segment has a descriptive accessible title and radio-button state.
- [x] Bind each selector to its own JUCE choice parameter. Preserve the order above for automation and preset compatibility.
- [x] Compare the Linux Debug VST3 recording with the SVG. The JUCE host also passed 16 checks comparing visible selections and parameter values during mouse clicks, Tab and arrow navigation, host changes across all four combinations, state restoration and editor reopening.
- [ ] Check accessible announcements and focus in target DAWs. Verify that the selected models agree with the audible output once both bore methods and both exciters are playable.
- [ ] When adding model-specific controls, keep common controls in place and retain inactive model settings across switches. Update the SVG alongside the editor.

The Linux hosted Debug VST3 recording matched the editable layout. Both stereo meters responded to the test note.

## Bore profile

- [x] Show the active Lip or Reed at the inlet. Repaint the schematic when the host or player changes excitation.
- [x] Share the integer `segmentCount` parameter across Matrix and Waveguide. The slider and editable number span 3 to 128, with 64 selected initially.
- [x] Use `Bore::makeSegments` to draw the same section lengths and radii as the DSP. Mark internal boundaries even where adjacent radii match. At higher counts, hide crowded dimensions. The schematic shows physical geometry and the selected exciter, without estimating acoustic pressure or motion.
- [x] Verified 3 and 128 sections via slider clicks, 16 and 128 via host automation, and two successive randomizations. Reset restored the original three-section drawing pixel for pixel. The 16-section drawing also matched after preset recall and editor recreation.
- [x] Use **Randomize** to choose a new geometry seed at the current count. **Reset** restores seed 0 without changing the count, excitation or bore method. Presets store both the count and the seed.
