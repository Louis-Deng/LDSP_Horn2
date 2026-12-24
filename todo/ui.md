# Horn2 editor

The [instrument selector and hosted checks](plan.md#instrument-bore-research-log) cover preset selection, diagram refresh and Reset.


[0.4.2 selective randomization](randomize.md).

The 720 × 474 editor keeps Lip, Reed and Air Jet visible together. Advanced selects Waveguide (default) or Matrix. Segment details opens a live table of full cylinders. See the [port controls](../README.md#impedance-based-physical-modeling) for mouse and keyboard gestures.

## Progress

- [x] Draft the [editable layout](../Source/Design/EditorLayout.svg) with teal excitation and blue bore controls.
- [x] Implement the [three-way selector](../Source/PluginEditor.cpp). Tab moves between groups and Left or Right chooses a source. Each segment has a descriptive accessible title and radio-button state.
- [x] Append Air Jet after Lip and Reed. Saved parameter indices 0 and 1 retain their meanings. Normalized automation at 1.0 now selects Air Jet.
- [x] Compare the Linux Debug VST3 recording with the SVG. Before 0.4.2 the JUCE host passed 16 checks comparing visible selections and parameter values during mouse clicks, Tab and arrow navigation, host changes across all four combinations, state restoration and editor reopening.
- [ ] Check accessible announcements and focus in target DAWs. Verify that the selected models agree with the audible output during sustained switching.
- [ ] When adding model-specific controls, keep common controls in place and retain inactive model settings across switches. Update the SVG alongside the editor.

Use the [legato capture](plan.md#hosted-capture). Verify both Instrument and Fingering show Clarinet body and the hole display follows each note. Manually changing Fingering should preserve bore geometry and select Custom.

## Bore profile

- [x] Show the input marker above and output marker below the tube. Display the total length and both offsets.
- [x] Share one count across Matrix and Waveguide using the [legacy parameter and extended override](randomize.md#presets-and-automation). The slider and editable number span 1 to 512, with 64 selected initially.
- [x] Use `Profile::geometry` to draw the same section lengths and radii as the DSP. Mark internal boundaries even where adjacent radii match. Use the separate Segment details window for dimensions. The solver uses only the interval between markers.
- [x] Before 0.4.2, verified 3 and 128 sections via slider clicks, 16 and 128 via host automation, and two successive randomizations. Reset restored the original three-section drawing pixel for pixel. The 16-section drawing also matched after preset recall and editor recreation.
- [x] Implement the [die, lock checklist, attenuation readout and Reset](randomize.md). Lock dependencies preserve physical dimensions. The three-section layout is an example.

### Editable dimensions and fingering

Use the length and diameter sliders or their text boxes in Segment details. Values use millimetres with three decimal places. Loaded presets retain their instrument technique after dimensional edits. The diagram shows equivalent acoustic vents from left to right and reports the current MIDI note, harmonic or slide position. See the [chart](../docs/physmod-imp/fingerings.csv).
