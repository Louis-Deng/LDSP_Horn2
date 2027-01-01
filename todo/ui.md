# Horn2 editor

The [instrument selector and hosted checks](plan.md#instrument-bore-research-log) cover preset selection, diagram refresh and Reset.


[0.4.2 selective randomization](randomize.md).

The header’s Mouthpiece dial covers −50 to +50 cents. Check double-click reset, session recall and changes in the live bore total during sustained notes.

The 720 × 822 editor keeps Lip, Reed and Air Jet visible together. Physics groups Specific damping and Advanced. Advanced selects Waveguide (default) or Matrix. The row above the 88-key range display has [MIDI CC assignments](../README.md#midi-sustain) for expression, vibrato depth and vibrato rate. Check that the A0–C8 keyboard shows the active map, including unavailable keys beyond each range. Held playable keys stay orange across overlaps until released on every channel. Each box supports scrolling, stacked step buttons and double-click numeric entry. Segment details opens a live table of full cylinders. The [Microphones panel](plan.md#16-microphones-and-breath-pressure) groups Pickup method and Mic placement. In mono the placement readout identifies the fixed pickup. See the [port controls](../README.md#impedance-based-physical-modeling) for mouse and keyboard gestures.

The Master dial controls post-reverb output. Check the default 0 dB, double-click reset, toggle Mute, host automation and recall. For planned edit behavior see [Selection and edits](#selection-and-edits). Run `Builds/vst3-debug/SpatializerTest --editor` on a desktop to exercise the attachments.

## Instrument preset menu

Introduced in 1.2.0 and checked with all 48 presets in 1.4.0. The table includes the [planned expansion](instruments.md#concert-library-expansion). This supersedes earlier editor behavior for mapping and customization. Remove the Key mapping dropdown, label and mapping status text entirely. Never display Unrestricted. Keep Randomize and its locks.

Use one flat Preset menu. Reserve Custom for sounds with no known source instrument. Use three non-selectable JUCE `PopupMenu::addSectionHeader` items in the root menu, in this exact order. Add each available instrument directly with `addItem`. Keep families together without family labels, separators or submenus.

| Section heading | Individual items in display order after expansion |
| --- | --- |
| Concert Woodwind | Piccolo, Concert flute, G alto flute, C bass flute, Oboe cone, Oboe d’amore in A, English horn, Bass oboe, Heckelphone, E♭ clarinet, D clarinet, C clarinet, Clarinet body, A clarinet, A basset clarinet, F basset horn, E♭ alto clarinet, B♭ bass clarinet, E♭ contra-alto clarinet, B♭ contrabass clarinet, Bassoon, Contrabassoon, E♭ sopranino sax, Soprano sax, E♭ alto sax, B♭ tenor sax, E♭ baritone sax, B♭ bass sax |
| Concert Brass | B♭/A piccolo trumpet, E♭ trumpet, D trumpet, C trumpet, Bb trumpet, B♭ bass trumpet, E♭ soprano cornet, B♭ cornet, B♭ flugelhorn, Horn in F, F/B♭ double French horn, E♭ alto trombone, B♭/F tenor trombone, B♭/F/G♭ bass trombone, F contrabass trombone, E♭ tenor horn, B♭ baritone horn, B♭ euphonium, B♭ tenor Wagner tuba, F bass Wagner tuba, F bass tuba, E♭ bass tuba, CC contrabass tuba, BBb tuba, Four-valve compensating BB♭ tuba |
| Historical Instruments | Lissieu flute, Assisi flute, Haka flute, Franck tenor, Fiebig alto |

Omit planned instruments until available. Keep display order independent of stored parameter indices. Map selections in both directions by stable instrument ID. Headings consume no parameter choices.

### Selection and edits

| Action | Preset display | Internal mapping |
| --- | --- | --- |
| Select a factory instrument | Its factory name | Load its matching map with the preset in one operation. |
| Switch tuning or adjust the mouthpiece manually or through automation | Unchanged | Keep the current map and save the offset. |
| Change any other parameter manually or through automation, including effects or master gain | Source name followed by ` (customized)` | Switch to unrestricted and retain the edited values. |
| Click Randomize | Apply the same customization rule as a manual edit. | Switch to unrestricted and respect the existing locks. |
| Edit again | Keep the original name and a single suffix. | Stay unrestricted. |
| Reselect the source or choose another instrument | Show the selected factory name without the suffix. | Restore the instrument defaults and matching map. Keep global room, master and CC assignments. |

Show the suffix in the closed selector and on the selected menu row, never as a second entry. For example, show **Bb trumpet (customized)**. Derive the map from the source ID and customization flag. Ignore independent maps in old sessions. Save and restore the source, edited values and customization state together. Preset loading and session recall must not trigger the edit rule. Playing notes, opening the menu and configuring locks are not parameter edits.

- [x] Verify the three section titles, bank order, customized label, same-row reload, all 48 preset maps, roll behavior and mismatched legacy mapping rejection with SpatializerTest and its --editor mode.
- [ ] Check keyboard navigation skips all three headings and every instrument appears once at the root level, reachable even on small displays.
- [ ] Test selection, first edit, repeated edits, Randomize, same-preset reselection, automation, editor reopening and session recall. Verify mapping through playback and internal state without exposing a mapping control or status label.

## Progress

- [x] Draft the [editable layout](../Source/Design/EditorLayout.svg) with teal excitation and blue bore controls.
- [x] Implement the [three-way selector](../Source/Plugin/PluginEditor.cpp). Tab moves between groups and Left or Right chooses a source. Each segment has a descriptive accessible title and radio-button state.
- [x] Append Air Jet after Lip and Reed. Saved parameter indices 0 and 1 retain their meanings. Normalized automation at 1.0 now selects Air Jet.
- [x] Compare the Linux Debug VST3 recording with the SVG. Before 0.4.2 the JUCE host passed 16 checks comparing visible selections and parameter values during mouse clicks, Tab and arrow navigation, host changes across all four combinations, state restoration and editor reopening.
- [ ] Check accessible announcements and focus in target DAWs. Verify that the selected models agree with the audible output during sustained switching.
- [ ] When adding model-specific controls, keep common controls in place and retain inactive model settings across switches. Update the SVG alongside the editor.

Use the [legato capture](plan.md#hosted-capture). Verify that each factory selection loads its matching map and instrument type and that the hole or slide display follows each note. Check the requested partial in the host against the playing chart. After an edit, check that automatic fingering stops and the source name remains visible.

## Bore profile

Woodwind notes show the acoustic vents, partial and concert note. The L and R markers identify the stereo microphones.

- [x] Show Pressure in above the tube and microphones below. Keep total length centered. Brass and Unrestricted offer Pressure out from the right. For tone-hole maps, replace the outlet slider with a read-only fingering label and an amber marker at the first open hole or unvented outlet. Use teal disks, rings and bars for open, closed and partially open vents. See [automatic outlets](plan.md#17-physics-and-automatic-outlets).
- [x] Share one count across Matrix and Waveguide using the [legacy parameter and extended override](randomize.md#presets-and-automation). The slider and editable number span 1 to 512, with 64 selected initially.
- [x] Use `Profile::geometry` to draw the same section lengths and radii as the DSP. Mark internal boundaries even where adjacent radii match. Use the separate Segment details window for dimensions. The solver uses only the interval between markers.
- [x] Before 0.4.2, verified 3 and 128 sections via slider clicks, 16 and 128 via host automation, and two successive randomizations. Reset restored the original three-section drawing pixel for pixel. The 16-section drawing also matched after preset recall and editor recreation.
- [x] Implement the [die, lock checklist, Specific damping readout and Reset](randomize.md). Lock dependencies preserve physical dimensions. The three-section layout is an example.

### Editable dimensions and fingering

Use the length and diameter sliders or their text boxes in Segment details. Values use millimetres with three decimal places. Dimensional edits follow the customization rule above. The orange key readout follows the active note (C4 = MIDI 60). Check orange outlines on the first section for slides and the second for valves, with shading when extended. Fixed tubing stays blue. The diagram shows equivalent acoustic vents from left to right and reports the current MIDI note, harmonic or slide position. See the [chart](../docs/physmod-imp/fingerings.csv).

The [boundary symbols and pickup markers](plan.md#13-closed-ends-and-pickup-regions) follow the independently selected Instrument type. Check that the cork stays at the left wall when moving a flute input, and that all pickup markers stay fixed as different vents open.
