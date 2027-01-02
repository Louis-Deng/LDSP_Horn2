# Instrument construction and verification

Use this process for every new instrument and every rebuild. The [clarinet](clarinet.md) is the only measured reconstruction completed in 1.0.0. Its dimensions, reed and register vent belong to that specimen. Reuse the investigation and verification method across families.

## Development groups

Use these names in development chat, documentation and code comments only. Keep them out of the plugin UI. Group membership stays fixed when an instrument ships. For example, soprano sax belongs to Group A and alto and tenor sax belong to Group C1.

| Group | Instruments | Count |
| --- | --- | ---: |
| A | Original modern instruments from 1.2.0 — concert flute, piccolo, B♭ clarinet, soprano sax, oboe, English horn, bassoon, B♭ trumpet, horn in F and BB♭ tuba | 10 |
| B | Historical instruments — Lissieu, Assisi and Haka flutes, Franck tenor trombone and Fiebig alto trombone | 5 |
| C1 | [Phase 1](#phase-1) expansion, entries 1.01–1.23 | 23 |
| C2 | [Phase 2](#phase-2) expansion, entries 2.01–2.10 | 10 |
| C3 | [Phase 3](#phase-3) expansion, entries 3.01–3.10 | 10 |

The 43-instrument progress count covers Groups C1, C2 and C3 only.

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

## Factory instruments

See the [factory tuning and vent audit](concert-tuning.md) for the concert defaults and dry measurements across the original 15 instruments. The [expansion tuning study](expansion-tuning.md) applies the same protocol to C1, C2 and C3 and records the remaining deviations.

Follow the [physical validation order](physical-order.md) before changing dimensions or moving tone holes. The study compares Group A and B logs and checks the piccolo trumpet and sopranino.

The soprano saxophone, three double reeds, all five flutes, both trombones and all three valved brass presets are implemented. For future additions, follow the same workflow. Start with the closest player mechanism. Establish a reference in each family before working on its variants. Use the [research log](plan.md#instrument-bore-research-log) to locate existing references and explicitly replace missing dimensions with sourced measurements where possible.

| Order | Preset | Construction to establish first | Decisive comparison |
| --- | --- | --- | --- |
| 1 | [Soprano sax](soprano.md) | Obtain a full soprano profile beyond the F4 reduction. Include mouthpiece volume, neck, cone, bell, keywork and both octave vents. | Hold the main fingering fixed and compare the two vents around their handover. |
| 2 | [Oboe cone](double-reeds.md) | Measure reed cavity, staple, narrow upper bore, bell, half-hole and octave keys. Couple a double reed. | Compare half-hole and octave-key response, soft starts and forked F. |
| 3 | [English horn](double-reeds.md) | Source its own reed, bocal, bore, bulb bell and vent chart. | Isolate bocal and bell effects on low response before testing octave crossings. |
| 4 | [Bassoon](double-reeds.md) | Trace bocal, wing, boot return, long joint, bell and oblique chimneys along the air path. Map whisper and flick keys. | Compare low starts and vented attacks through the tenor break. |
| 5 | [Concert flute](flutes.md) | Measure cork position, upstream cavity, embouchure chimney, edge, headjoint taper, key cups and footjoint. | Compare passive headjoint response and jet-driven octaves at unchanged fingering. |
| 6 | [Piccolo](flutes.md) | Source its own headjoint, bore profile, embouchure and short vent spacings. | Check high-register stability against increased internal rate and finer junction spacing. |
| 7 | [Lissieu flute](early-flutes.md) | Recover the six drillings, cork and embouchure from the historical specimen. Establish its tuning reference. | Record half-hole and forked notes against historical fingerings. |
| 8 | [Assisi flute](early-flutes.md) | Recover the taper, joint steps, six holes and D♯ key geometry. | Compare D♯ key open and closed and check cross-fingerings against the specimen. |
| 9 | [Haka flute](early-flutes.md) | Trace its individual taper, head, foot, holes and keyed vent. | Check octave spacing and forked notes under a common jet setting. |
| 10 | [Franck tenor](trombones.md) | Reconstruct mouthpiece, receiver, both slide legs, crook and bell from the historical dimensions. | Compare impedance at fixed slide positions, then lip-driven slurs at one position. |
| 11 | [Fiebig alto](trombones.md) | Establish the alto mouthpiece, slide travel, bore and flare independently. | Verify position-dependent path length and natural partial spacing before glissandi. |
| 12 | [Bb trumpet](valved-brass.md) | Measure cup, throat, backbore, leadpipe, valve ports, individual loops and bell. | Compare open, single and combined valve paths, preserving natural combination offsets. |
| 13 | [Horn in F](valved-brass.md) | Trace the F side, mouthpiece, crooks, rotary paths and bell termination. Document hand position. | Check neighboring resonances on one valve state and compare bell loads. |
| 14 | [BBb tuba](valved-brass.md) | Trace the large expanding branches, bows, three valve circuits and bell. | Use longer gates to check low onset, pedal response and combined valve states. |

For future proposals, append a row before implementation. Name the specimen, first missing measurements and a comparison capable of exposing an incorrect model.

## Concert library expansion

Use the [single three-section Preset menu](ui.md#instrument-preset-menu). Load each instrument’s matching map automatically and hide mapping selection.

The expansion adds 43 instruments to the 15 in the 1.2.0 bank. Each checkbox represents one new instrument. The convertible B♭/A piccolo trumpet counts once. D and E♭ trumpets count separately.

| Priority | Source register | Implemented |
| --- | --- | ---: |
| [Group C1 · Phase 1](#phase-1) | [Enough evidence to start reconstruction](concert-sources.md#phase-1) | 23/23 |
| [Group C2 · Phase 2](#phase-2) | [Partial data requiring further research](concert-sources.md#phase-2) | 10/10 |
| [Group C3 · Phase 3](#phase-3) | [Previously archived specialist instruments](concert-source-archive.md) | 10/10 |
| **Total** | **All additions** | **43/43** |

### Implementation requests

- **Continue implementation** means complete one instrument, starting with the first unfinished entry in the earliest incomplete phase. Resume any work in progress first. Stop after that instrument.
- **Do Phase N** means work through that phase using sub-agents on several instruments at a time. Assign one instrument per agent in each batch. Keep the batch within the requested phase. Coordinate shared bank IDs, editor, charts and regression tests centrally. Integrate and verify each instrument separately before marking it complete.
- Follow the [workflow](#procedure-for-each-instrument) for every instrument. Link its study before editing DSP. Record missing evidence and blockers beside the entry. Check it off only after implementation and verification, then update the phase and overall counts. Research alone earns no implementation credit.

### Starting inventory

The [factory bank](../Source/Audio/Instruments/InstrumentPresets.h) had 15 instruments excluding Custom in 1.2.0.

| Family | Already available | Coverage decision |
| --- | --- | --- |
| Flutes | Concert flute, piccolo, Lissieu, Assisi, Haka | Keep the three historical flutes separate from modern low flutes. |
| Single reeds | Clarinet body (B♭ role), soprano sax | Retain soprano for SATB. Tenor in the 1.2.0 menu refers to a trombone. |
| Double reeds | Oboe cone, English horn, bassoon | Extend the low end first. |
| Slides | Franck tenor, Fiebig alto | Retain both historical models alongside modern orchestral instruments. |
| Valved brass | B♭ trumpet, horn in F, BB♭ tuba | Keep these voices. Add distinct tubing and valve systems where required. |

### Phase 1

Version 1.3.0 includes all 23 presets. See [hosted results and unresolved register checks](phase1-results.md). A check marks an implemented and exercised preset. Specimen matching remains provisional where measurements are missing.

- [x] 1.01 [**E♭ alto sax**](alto-sax.md) — Mouthpiece chamber, neck taper, both octave vents and main stack. Switch vents at the handover and compare second-register starts.
- [x] 1.02 [**B♭ tenor sax**](tenor-sax.md) — Crooked neck, octave pips, bow and bell keys. Compare octave pairs across the neck vent change and low B–B♭ closure.
- [x] 1.03 [**B♭/F tenor trombone**](modern-slides.md) — Both slide legs, stockings, F wrap, rotor and flare. Compare extended B♭-side and short F-side paths for the same part, then glide.
- [x] 1.04 [**B♭/F/G♭ bass trombone**](modern-slides.md) — Independent rotors, both loops, tuning slides and bell. Probe all four routes at fixed slide positions before low slurs.
- [x] 1.05 [**F/B♭ double horn**](concert-valves.md) — Change rotor, both valve banks, common bell and hand load. Compare both sides in their overlap and slur across the thumb change.
- [x] 1.06 [**C trumpet**](concert-valves.md) — Leadpipe, valve loops, third slide and bell. Compare open and combined paths with the existing B♭ trumpet at matched dynamics.
- [x] 1.07 [**B♭ compensating euphonium**](concert-valves.md) — Conical branches, fourth loop and return ports. Compare fourth alone and combined low notes with compensation traced explicitly.
- [x] 1.08 [**B♭ cornet**](concert-valves.md) — Cup, receiver, expanding leadpipe and valve block. Compare attacks and radiated spectra with B♭ trumpet on open tubing.
- [x] 1.09 [**B♭ flugelhorn**](concert-valves.md) — Deep cup, taper through valves and bell. Compare low and middle slurs with cornet at matched pressure.
- [x] 1.10 [**B♭ baritone horn**](concert-valves.md) — Bore expansion, valve loops and bell. Compare open resonances and attacks with euphonium.
- [x] 1.11 [**CC contrabass tuba**](concert-valves.md) — Bows, leadpipe and fifth-valve routing. Compare alternate low paths and long starts against BB♭ baseline.
- [x] 1.12 [**F bass tuba**](concert-valves.md) — Branch profile, low-register loops and bell. Compare low C alternatives and adjacent open modes.
- [x] 1.13 [**E♭ bass tuba**](concert-valves.md) — Fourth valve, compensation returns and branch taper. Compare combined low paths with fourth valve engaged.
- [x] 1.14 [**A oboe d’amore**](oboe-amore.md) — Reed, staple, upper bore and bulb bell. Compare low venting and octave transitions with oboe.
- [x] 1.15 [**Modern E♭ alto trombone**](modern-slides.md) — Slide travel, receiver and bell. Compare position spacing and radiation with Fiebig.
- [x] 1.16 [**F contrabass trombone**](modern-slides.md) — Slide layout and attachment circuits. Check maximum travel and combined low routes.
- [x] 1.17 [**B♭/A piccolo trumpet**](concert-valves.md) — Interchangeable pipes, fourth valve and compact ports. Check both pipe configurations and fourth-valve low extension.
- [x] 1.18 [**D trumpet**](concert-valves.md) — Main, first and third slides on the shared bell design. Compare open ladders and combined paths in each setup.
- [x] 1.19 [**E♭ trumpet**](concert-valves.md) — Main, first and third slides on the shared bell design. Compare open ladders and combined paths in each setup.
- [x] 1.20 [**B♭ bass trumpet**](concert-valves.md) — Mouthpiece, valve block and bell taper. Compare open modes and attacks with tenor trombone.
- [x] 1.21 [**E♭ soprano cornet**](concert-valves.md) — Cup, leadpipe, taper and loops. Compare each with its nearest cornet or baritone relative.
- [x] 1.22 [**E♭ tenor horn**](concert-valves.md) — Cup, leadpipe, taper and loops. Compare each with its nearest cornet or baritone relative.
- [x] 1.23 [**Compensating BB♭ tuba**](concert-valves.md) — Fourth branch and compensating circuits. Compare low combinations with the existing three-valve model.

### Phase 2

Version 1.4.0 includes all ten presets. The [hosted results and SATB comparison](phase2-results.md) document the remaining mode and attack issues. The linked studies identify estimated geometry and control data.

- [x] 2.01 [**Low-A E♭ baritone sax**](baritone-sax.md) — Upper loop, vent locations, bow and low-A extension. Compare low B♭ and A load and attack with the extension key moving.
- [x] 2.02 [**A clarinet**](clarinet-family.md) — Barrel, bore steps, speaker and hole lattice. Compare throat notes and paired twelfths with the B♭ body.
- [x] 2.03 [**E♭ soprano clarinet**](clarinet-family.md) — Mouthpiece volume, short chimneys and vent. Check close hole resolution and upper-register attacks across sample rates.
- [x] 2.04 [**B♭ bass clarinet to low C**](clarinet-family.md) — Neck, dual vents, lower joint, extension and bell. Compare vent handover and successive extension closures down to C.
- [x] 2.05 [**Contrabassoon**](contrabassoon.md) — Bocal, folded bore, bends, vents and low keys. Compare lowest resonances and long-gate starts with adjacent fingerings.
- [x] 2.06 [**G alto flute**](low-flutes.md) — Headjoint cavity, embouchure, taper and foot. Compare first two modes and jet-driven octave changes.
- [x] 2.07 [**C bass flute**](low-flutes.md) — Curved head, cork, jet distance and foot. Compare low starts and overblowing on unchanged keywork.
- [x] 2.08 [**F basset horn**](extended-clarinets.md) — Neck, bore, extension and vent chart. Check each break and lowest keyed notes.
- [x] 2.09 [**E♭ alto clarinet**](extended-clarinets.md) — Neck, bore, extension and vent chart. Check each break and lowest keyed notes.
- [x] 2.10 [**B♭ contrabass clarinet**](extended-clarinets.md) — Upright return path, register vents and bell bend. Check low attacks and speaker transitions.

### Phase 3

Version 1.5.0 includes all ten specialist instruments. See the [hosted verification, passive comparisons and open acoustic issues](phase3-results.md). The notes below identify where further specimen measurements would improve the models.

- [x] 3.01 [**Bass oboe**](bass-oboes.md) — Staple alone cannot define the crook, bore, bell or hole lattice.
- [x] 3.02 [**Heckelphone**](bass-oboes.md) — Establish vintage and obtain modern drillings and matched reed seat.
- [x] 3.03 [**C clarinet**](specialist-clarinets.md) — Separate historical joint lengths and gaps from modern mechanism.
- [x] 3.04 [**D clarinet**](specialist-clarinets.md) — Confirm actual instrument pitch and obtain a modern keyed profile. The C demo explicitly excludes D.
- [x] 3.05 [**A basset clarinet**](specialist-clarinets.md) — Choose thumb versus little-finger layout. Measure extended joint, bell and all four low holes.
- [x] 3.06 [**E♭ contra-alto clarinet**](specialist-clarinets.md) — Verify measurement plane, folds and extension for that model.
- [x] 3.07 [**B♭ bass sax**](specialist-saxes.md) — Reconcile sounding and axial lengths. Trace neck and vent handover.
- [x] 3.08 [**E♭ sopranino sax**](specialist-saxes.md) — Need chamber, actual cone, short vents and keyed dimensions.
- [x] 3.09 [**B♭ tenor Wagner tuba**](wagner-tubas.md) — Need full fourth-valve chart and measured rotary routing.
- [x] 3.10 [**F bass Wagner tuba**](wagner-tubas.md) — Check score transposition, valve combinations and F branch lengths.

### Before implementation

1. Open a linked study for the selected row before DSP edits. Record specimen identity, source pages, written and concert ranges, transposition, tuning conditions, control chart, expected audible change and baseline evidence. Mark estimates and gaps. Never derive a variant solely by transposing or scaling another preset.
2. Check long paths against the current 6000 mm editor limit, including extended slides and active valve combinations. Check compact vents for shared junctions. Keep preset IDs stable and derive the map only from the selected factory instrument.
3. Follow all seven workflow steps above. MIDI selects physical states and broad register only. Keep excitation independent of target frequency and pickups broadband. Preserve natural intonation and report cents offline. Compare passive responses, dry sweeps and transitions before accepting each row.
4. Link results here and update the geometry and fingering tables, editor coverage and recall tests with each future implementation. Recheck existing relatives after shared changes.
