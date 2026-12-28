# Horn2 editor

The [instrument selector and hosted checks](plan.md#instrument-bore-research-log) cover preset selection, diagram refresh and Reset.


[0.4.2 selective randomization](randomize.md).

The header’s Mouthpiece dial covers −50 to +50 cents. Check double-click reset, session recall and changes in the live bore total during sustained notes.

The 720 × 822 editor keeps Lip, Reed and Air Jet visible together. Physics groups Specific damping and Advanced. Advanced selects Waveguide (default) or Matrix. The row above the 88-key range display has [MIDI CC assignments](../README.md#midi-sustain) for expression, vibrato depth and vibrato rate. Check that the A0–C8 keyboard shows the active map, including unavailable keys beyond each range. Held playable keys stay orange across overlaps until released on every channel. Each box supports scrolling, stacked step buttons and double-click numeric entry. Segment details opens a live table of full cylinders. The [Microphones panel](plan.md#16-microphones-and-breath-pressure) groups Pickup method and Mic placement. In mono the placement readout identifies the fixed pickup. See the [port controls](../README.md#impedance-based-physical-modeling) for mouse and keyboard gestures.

The Master dial controls post-reverb output. Check the default 0 dB, double-click reset, toggle Mute, host automation and recall. Chamber placement, pickup, damping, tuning and master changes preserve the named bore. Run `Builds/vst3-debug/SpatializerTest --editor` on a desktop to exercise the attachments.

## Progress

- [x] Draft the [editable layout](../Source/Design/EditorLayout.svg) with teal excitation and blue bore controls.
- [x] Implement the [three-way selector](../Source/Plugin/PluginEditor.cpp). Tab moves between groups and Left or Right chooses a source. Each segment has a descriptive accessible title and radio-button state.
- [x] Append Air Jet after Lip and Reed. Saved parameter indices 0 and 1 retain their meanings. Normalized automation at 1.0 now selects Air Jet.
- [x] Compare the Linux Debug VST3 recording with the SVG. Before 0.4.2 the JUCE host passed 16 checks comparing visible selections and parameter values during mouse clicks, Tab and arrow navigation, host changes across all four combinations, state restoration and editor reopening.
- [ ] Check accessible announcements and focus in target DAWs. Verify that the selected models agree with the audible output during sustained switching.
- [ ] When adding model-specific controls, keep common controls in place and retain inactive model settings across switches. Update the SVG alongside the editor.

Use the [legato capture](plan.md#hosted-capture). Verify that Preset, Key mapping and Instrument type agree across all 15 presets and that the hole or slide display follows each note. Check the requested partial in the host against the playing chart. Manually changing Key mapping should preserve bore geometry and select Custom.

## Bore profile

The [finger display](../Source/Plugin/FingeringDisplay.h) shows the index, middle and ring fingers of each hand. Orange disks mean pressed, bars mean partial contact and hollow gray rings mean lifted. The six main contacts are a schematic. A keyed instrument may operate many pads at once. Thumb, little finger and side keys and alternate fingerings are omitted. The transitional flutes use their first six openings. Other winds use common written-pitch patterns adapted from [The Woodwind Fingering Guide](https://www.wfg.woodwind.org/). Run [FingeringDisplayTest](../tests/FingeringDisplayTest.cpp) for all 303 woodwind notes, including register changes and transposing instruments.

- [x] Show Pressure in above the tube and microphones below. Keep total length centered. Brass and Unrestricted offer Pressure out from the right. For tone-hole maps, replace the outlet slider with a read-only fingering label and an amber marker at the first open hole or unvented outlet. Use teal disks, rings and bars for open, closed and partially open vents. See [automatic outlets](plan.md#17-physics-and-automatic-outlets).
- [x] Share one count across Matrix and Waveguide using the [legacy parameter and extended override](randomize.md#presets-and-automation). The slider and editable number span 1 to 512, with 64 selected initially.
- [x] Use `Profile::geometry` to draw the same section lengths and radii as the DSP. Mark internal boundaries even where adjacent radii match. Use the separate Segment details window for dimensions. The solver uses only the interval between markers.
- [x] Before 0.4.2, verified 3 and 128 sections via slider clicks, 16 and 128 via host automation, and two successive randomizations. Reset restored the original three-section drawing pixel for pixel. The 16-section drawing also matched after preset recall and editor recreation.
- [x] Implement the [die, lock checklist, Specific damping readout and Reset](randomize.md). Lock dependencies preserve physical dimensions. The three-section layout is an example.

### Editable dimensions and fingering

Use the length and diameter sliders or their text boxes in Segment details. Values use millimetres with three decimal places. Loaded presets retain their instrument technique after dimensional edits. The orange key readout follows the active note (C4 = MIDI 60). Check orange outlines on the first section for slides and the second for valves, with shading when extended. Fixed tubing stays blue. The diagram shows equivalent acoustic vents from left to right and reports the current MIDI note, harmonic or slide position. See the [chart](../docs/physmod-imp/fingerings.csv).

The [boundary symbols and pickup markers](plan.md#13-closed-ends-and-pickup-regions) follow the independently selected Instrument type. Check that the cork stays at the left wall when moving a flute input, and that all pickup markers stay fixed as different vents open.
