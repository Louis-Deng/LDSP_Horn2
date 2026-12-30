# Instrument construction and verification

Use this process for every new instrument and every rebuild. The [clarinet](clarinet.md) is the only measured reconstruction completed in 1.0.0. Its dimensions, reed and register vent belong to that specimen. Reuse the investigation and verification method across families.

## What counts as realistic

The standing waves and the player's interaction with them determine the sounding pitch. MIDI selects a physical fingering, valve configuration or slide position and a broad playing register. At the same controls, keep the player settings shared within a register. Keep the full radiated signal. No key-derived frequency, feedback pitch lock, per-note correction, selected harmonic pickup or pitch-dependent microphone placement.

Report cents relative to equal temperament offline for orientation. There is no cents pass threshold. Preserve repeatable natural deviations consistent with the specimen, its tuning standard and the playing conditions. Investigate silence, wrong registers, unstable attacks, unexplained discontinuities and differences from measured resonances. If measurements are missing, record uncertainty. A stable offset alone cannot establish its cause.

## Procedure for each instrument

1. **Plan and capture the baseline.** Identify the specimen, concert range, transposition, reference tuning, physical controls and primary measurement sources. State the expected audible changes. Save an unassisted dry sweep and settings before edits. For a new instrument use reference recordings or impedance data and identify any gaps.
2. **Build the complete stationary shape.** Trace the acoustic path in mm from a declared origin through the inlet, transitions, branches and bell. Record inside diameters, lengths, temperature, reference planes, cavity volumes and end loads. Distinguish measurements, reductions and estimates. Check units, summed length, area and characteristic impedance at the first section and every junction. Count each mouthpiece substitution and end correction once.
3. **Check the passive waveguide first.** Probe the assembled tube without the player. Compare peak frequencies, relative heights and widths with measured impedance or an independent calculation. Subdivide steep tapers and test close junctions at 44.1, 48 and 96 kHz. Check delay rounding, phase, losses, passivity and radiation before adjusting the player. Agreement between solvers that share geometry is insufficient on its own.
4. **Add physical controls in fixed states.** Map the actual holes, chimneys, pad lifts, closed volumes, register vents, slides or valve branches. Keep the downstream tube connected. Verify the pad or tubing chart separately from the player's finger diagram. Compare passive responses for adjacent notes, alternate fingerings and paired registers on unchanged tubing. Identify which modes weaken or shift.
5. **Couple the player and listen.** Match the reed, jet or lip mechanism to its inlet. Document pressure, opening, compliance, damping and relevant transit times. Test repeated starts, sustained tone and release at soft, medium and loud settings. Compare the active mode with the passive response. Fix construction errors upstream. Keep any diagnostic spectrum or pitch detector offline.
6. **Add transitions after static notes work.** Preserve traveling waves as controls move. Test slow and fast slurs, register crossings, repeated notes and releases for clicks, unexpected energy and lost modes. Check edited geometry and session recall separately.
7. **Verify the plugin and publish evidence.** Run a normal Debug VST3 through every mapped concert key with editor video and synchronized audio. Match the clarinet comparison at 48 kHz stereo, blocks up to 256 samples, velocity 102, CC11 80, 640 ms gate and 160 ms release, dry, zero tuning offset and fixed microphones. Extend timing for slow attacks and document both runs. Repeat at CC11 48 and 104. Compare original-level audio, onset, sustain, radiation, register stability and natural intonation. Report failures and unclassified notes explicitly. Check that changing only the displayed pitch label cannot change audio. Recheck earlier instruments after shared DSP changes.

For each addition, create a linked study like [clarinet.md](clarinet.md). Include source pages, assumptions, coordinate conversions, chart, passive and played results, listening notes, test settings, limitations and next experiments. Update [bores.csv](../docs/physmod-imp/bores.csv), [fingerings.csv](../docs/physmod-imp/fingerings.csv), the editor and regression coverage together.

## Six-phase progress

**6/6 phases complete.** The clarinet is the reference model outside these six phases.

| Phase | Instruments | Status |
| --- | --- | --- |
| 1 | Soprano saxophone | Complete · [study](soprano.md) |
| 2 | Oboe, English horn, bassoon | Complete · [study](double-reeds.md) |
| 3 | Concert flute, piccolo | Complete · [study](flutes.md) |
| 4 | Lissieu, Assisi, Haka flutes | Complete · [study](early-flutes.md) |
| 5 | Franck tenor and Fiebig alto trombones | Complete · [study](trombones.md) |
| 6 | B♭ trumpet, horn in F, BB♭ tuba | Complete · [study](valved-brass.md) |

Work on one phase at a time. Complete the seven steps above for every instrument in that phase, including the recorded Debug VST3 comparison and documented results, before starting the next phase. Update the status and count together. Show **x/6 phases complete** in every update and final response, counting only finished phases.

## Factory instruments in phase order

The soprano saxophone, three double reeds, all five flutes, both trombones and all three valved brass presets are implemented. For future additions, follow the same workflow. Start with the closest player mechanism. Establish a reference in each family before working on its variants. Use the [research log](plan.md#instrument-bore-research-log) to locate existing references and explicitly replace missing dimensions with sourced measurements where possible.

| Order | Preset | Construction to establish first | Decisive comparison |
| --- | --- | --- | --- |
| 1 | [Soprano sax](soprano.md) | Obtain a full soprano profile beyond the F4 reduction. Include mouthpiece volume, neck, cone, bell, keywork and both octave vents. | Hold the main fingering fixed and compare the two vents around their handover. |
| 2 | Oboe cone | Measure reed cavity, staple, narrow upper bore, bell, half-hole and octave keys. Couple a double reed. | Compare half-hole and octave-key response, soft starts and forked F. |
| 3 | English horn | Source its own reed, bocal, bore, bulb bell and vent chart. | Isolate bocal and bell effects on low response before testing octave crossings. |
| 4 | Bassoon | Trace bocal, wing, boot return, long joint, bell and oblique chimneys along the air path. Map whisper and flick keys. | Compare low starts and vented attacks through the tenor break. |
| 5 | Concert flute | Measure cork position, upstream cavity, embouchure chimney, edge, headjoint taper, key cups and footjoint. | Compare passive headjoint response and jet-driven octaves at unchanged fingering. |
| 6 | Piccolo | Source its own headjoint, bore profile, embouchure and short vent spacings. | Check high-register stability against increased internal rate and finer junction spacing. |
| 7 | [Lissieu flute](early-flutes.md) | Recover the six drillings, cork and embouchure from the historical specimen. Establish its tuning reference. | Record half-hole and forked notes against historical fingerings. |
| 8 | [Assisi flute](early-flutes.md) | Recover the taper, joint steps, six holes and D♯ key geometry. | Compare D♯ key open and closed and check cross-fingerings against the specimen. |
| 9 | [Haka flute](early-flutes.md) | Trace its individual taper, head, foot, holes and keyed vent. | Check octave spacing and forked notes under a common jet setting. |
| 10 | [Franck tenor](trombones.md) | Reconstruct mouthpiece, receiver, both slide legs, crook and bell from the historical dimensions. | Compare impedance at fixed slide positions, then lip-driven slurs at one position. |
| 11 | [Fiebig alto](trombones.md) | Establish the alto mouthpiece, slide travel, bore and flare independently. | Verify position-dependent path length and natural partial spacing before glissandi. |
| 12 | [Bb trumpet](valved-brass.md) | Measure cup, throat, backbore, leadpipe, valve ports, individual loops and bell. | Compare open, single and combined valve paths, preserving natural combination offsets. |
| 13 | [Horn in F](valved-brass.md) | Trace the F side, mouthpiece, crooks, rotary paths and bell termination. Document hand position. | Check neighboring resonances on one valve state and compare bell loads. |
| 14 | [BBb tuba](valved-brass.md) | Trace the large expanding branches, bows, three valve circuits and bell. | Use longer gates to check low onset, pedal response and combined valve states. |

For future proposals, append a row before implementation. Name the specimen, first missing measurements and a comparison capable of exposing an incorrect model.
