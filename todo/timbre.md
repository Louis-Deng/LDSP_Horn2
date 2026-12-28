# Timbre research and implementation plan

Register-only preview against 0.7.5 (e4e60ad). Further timbre work awaits listening feedback. The audit below describes the baseline.

- [x] Removed the MIDI-frequency oscillator and pickup partial generator from the voice. A damped bandpass favors a fixed instrument/register range in the returning wave. Its centers and saturating gains are provisional synthesis choices. Pressure and focus are shared within a register.
- [x] [RegisterTest](../tests/RegisterTest.cpp) checks label invariance across 15 presets and a clarinet vent change on both solvers. PressureDrive, Technique, Voice, Sustain, Factory and Instrument passed. Pitch, Piccolo and Timbre failed their previous targets. Register selection and intonation remain unresolved.
- [x] Dry 48 kHz stereo previews under Output/RegisterPreview. Each six-second pair plays baseline then candidate, four isolated notes starting at offsets 0, 2, 4 and 12 from the lowest mapped key. Velocity 0.8, CC11 80, waveguide, phrase RMS matched, 10 ms end fades. Order follows preset IDs 9, 4, 5, 6, 13, 1, 2, 3, 7, 8, 10, 11, 12, 14, 15.

**Design requirement** — MIDI selects fingering or tubing and a register. Excitation may favor a register but must never receive the exact target note frequency. Let the coupled source and bore select the sounding pitch. Exclude target-tuned pickup synthesis from this path. With the same geometry, register, controls and noise seed, changing only the MIDI pitch label must leave the audio unchanged. With excitation held fixed, changing a vent or tube length must move the sounding pitch with the resonance.

**First experiment** — Compare the dry bore, mapped player and pickup harmonics separately. A mapped note can have the right pitch even when the passive bore resonance is wrong. Start with clarinet, soprano sax, oboe, concert flute and B♭ trumpet to cover five distinct exciters. Extend each accepted change to its family and verify all 15 factory presets.

## Inlet audit

Calculated from [preset cylinders](../Source/Audio/Instruments/InstrumentPresets.h) after [port trims](../Source/Audio/Bore/Profile.h), before vents, tubing changes, tuning and sample rounding. L and D are first active cylinder length and inside diameter in mm. Zc is characteristic impedance in MPa·s/m³, using 4ρc/(πD²) with D in mm, ρ = 1.1769 kg/m³ and c = 347.23 m/s. The [solver](../Source/Audio/Bore/Bore.h) correctly uses the squared inverse diameter ratio for cylindrical steps. Its first relative impedance is always one. These numbers describe the modeled body. The load seen by a player requires the complex input impedance P(f)/U(f) at the actual drive plane.

| Preset | L | D | Zc | What the inlet represents |
|---|---:|---:|---:|---|
| Lissieu | 502.4 | 16 | 2.03 | Straight sounding bore |
| Assisi | 290 | 19.2 | 1.41 | First half of stepped taper |
| Haka | 322.5 | 18.5 | 1.52 | First half of stepped taper |
| Clarinet body | 28.5 | 14.7 | 2.41 | Body starting 89 mm from reed tip |
| Soprano sax F4 | 99 | 12.21 | 3.49 | First cone midpoint |
| Oboe cone | 115.5 | 5.5 | 17.20 | First cone midpoint after socket |
| Franck tenor | 1659.5 | 9.4 | 5.89 | Slide |
| Fiebig alto | 1229 | 9.6 | 5.65 | Slide |
| Concert flute | 150 | 18 | 1.61 | Nominal headjoint |
| Piccolo | 140 | 11 | 4.30 | Nominal headjoint |
| English horn | 190 | 6 | 14.45 | Nominal body inlet |
| Bassoon | 440 | 5 | 20.81 | Nominal body inlet |
| B♭ trumpet | 86 | 9 | 6.42 | Reduced entry tube |
| Horn in F | 300 | 9 | 6.42 | Nominal entry tube |
| BB♭ tuba | 500 | 14 | 2.65 | Nominal entry tube |

See [geometry sources and omissions](plan.md#instrument-bore-research-log). No preset has an independent acoustic mouthpiece network. [Mouthpiece tuning](../Source/Audio/Bore/PlayingBore.h) changes length from the inlet, potentially across several sections. It cannot identify cavity volume, throat area or reed compliance.

## 1. Establish what produces the current sound

- [ ] Capture identical dry notes at source flow, returning pressure, each raw pickup, after [PickupTimbre](../Source/Audio/Voice/PickupTimbre.h), after adaptive gain and tanh, and after spatialization. Fix noise seed, controls and mic positions. Compare both original levels and loudness-matched excerpts. Check whether up to 5× gain near pressure nodes exaggerates noise or attacks.
- [ ] For the same fingering and pressure, cross mapped player on/off with added partials 2–8 on/off. Keep geometry fixed. [PlayerMode](../Source/Audio/Excitation/PlayerMode.h) has independent growth saturated at pressure 0.005. [PressureDrive](../Source/Audio/Excitation/PressureDrive.h) weights valve motion by 0.24p and nonlinear flow by 0.12, with additional return loading. Test whether pitch follows small bore changes and whether different bodies sound alike under the same player. Log failed starts as well as spectra. Keep pitch assistance only in the archived baseline for comparison.
- [ ] Audit units across the loop. Trace Pa, m³/s, normalized pressure, 5 kPa valve scaling and flute kPa through the first area and back. Double all diameters at fixed length under a controlled termination. Verify absolute Zc falls fourfold while junction ratios stay fixed. Check inlet reflection (+1 lip, +0.98 reed, −0.96 jet), player loading and Sustain admittance together for duplicated damping.

## 2. Measure the passive resonance before fitting the player

- [ ] Disable active feedback and inject a calibrated small volume-flow impulse at the drive plane. Recover pressure and total flow from both traveling waves, accounting for the source reflection. Compare complex input impedance against an independent frequency-domain model and matched measured fingerings. Record the first six usable resonance frequencies, heights/depths, bandwidths, phase and decay. Use [minima for flute measurements](https://www.phys.unsw.edu.au/music/flute/methods.html) and impedance maxima for reed and brass loads. Separate bare body and assembled instrument measurements.
- [ ] Compare Q1 and Q2 with the existing MATLAB fixture, then with representative fingered bores. Agreement tests numerical consistency. Validate acoustic accuracy independently. At 48 kHz one delay sample spans 7.23 mm. Check boundary rounding and collapsed short sections at 44.1, 48 and 96 kHz. Compare fractional delays or lumped short cavities against a fine reference before adding tiny cylinders.
- [ ] Evaluate tapered sections, frequency-dependent viscothermal losses and a radius/flare-dependent radiation load separately. Factory added loss is zero. The optional flat loss is divided by section count. Check that splitting an unchanged tube preserves decay. Compare the warped 8 mm outlet filter with reference loads from piccolo through tuba.
- [ ] Replace first-open truncation experimentally with vent shunts, chimney inertance, closed-hole cavities and downstream bore. Compare forked, half-open, register and fully closed fingerings. For brass, check slide and valve-loop placement and bell flare. Measure external sound from vents, bell and flute embouchure separately from internal microphone pressure.

## 3. Match the source and its physical length to each family

Fit passive geometry first, then active parameters. Record the reference planes, insertion depth, measured dimensions and uncertainty for each candidate. Preserve the original reductions. Subtract overlaps before joining sections and keep tuning adjustments separate from fixed cavity geometry.

- [ ] **Clarinet** — Reconstruct the missing reed-tip-to-body region from [Debut et al., Table 3](https://arxiv.org/pdf/physics/0309051#page=22). Treat 89 mm as an axial span, not a uniform pipe. Check chamber volume, barrel and reed displacement. The fixed 54.3 mm outlet trim represents one open hole and leaves 454.7 mm before further vent shortening. Compare against the full downstream body with that hole modeled once. Check low-register odd/even balance and the twelfth.
- [ ] **Soprano sax** — The [F4 cone](https://arxiv.org/pdf/2506.16220#page=7) starts at D = 9.2 mm (Zc ≈ 6.15), versus 12.21 mm (3.49) at the first midpoint. Restore the taper in a comparison model. Fit neck and chamber using [mouthpiece transfer matrices](https://caml.music.mcgill.ca/lib/exe/fetch.php?media=publications%3Awang_tmmouthpiece_jasa_2021.pdf). Check missing-cone volume and octave alignment. Verify what the F4 reduction already includes before extending it across keys.
- [ ] **Oboe, English horn, bassoon** — The [oboe seat](https://patents.google.com/patent/US3161102A/en) is about 4 mm (Zc ≈ 32.52) versus 5.5 mm (17.20) averaged. The 19 mm socket is trimmed away. Measure staple or bocal length and taper separately for each instrument. Fit paired-blade opening, closure pressure and flow resistance. All five reeds currently share a 2700 Hz, Q 0.65 valve. Compare single and double reed pressure-flow curves before choosing replacement values.
- [ ] **Five flutes** — Separate cork branch, side-hole chimney, lip coverage and jet travel. The 17 mm trims and 9 mm piccolo trim remove upstream geometry. [UNSW’s 17.5 mm cork setting](https://www.phys.unsw.edu.au/music/flute/methods.html) is one measurement setup. Measure lip-to-edge distance independently. Current 4 mm travel at half a 25 m/s jet takes 0.32 ms. Sweep distance, speed, offset and turbulence against measured onset and register breaks, including the assisted octave crossover.
- [ ] **Five brass** — Fit [cup, throat and backbore](https://euphonics.org/11-5-brass-instruments/) plus receiver and leadpipe ahead of the slide or valve block. Start with cup compliance and throat inertance, then compare a distributed model. Fit lip rest frequency, aperture, damping and closure against pressure sweeps and partial transitions. Check whether tying lip rest to the mapped pitch conceals poor resonance alignment.

## 4. Determine excitation duration

- [ ] Keep breath energy available throughout a sustained note. Separate tongue release, pressure rise, oscillation buildup, steady drive and passive ring-down. Use a short impulse only to measure the passive system. Jet transit time and mouthpiece propagation time are separate from attack duration.
- [ ] [HornVoice](../Source/Audio/Voice/HornVoice.h) uses a 5 ms smoothing time constant scaled by velocity on attack. From rest the mapped breath gate takes about 11–31 ms to rise from 10% to 90%. Release takes about 11 ms for 90% to 10%. These are control times. Measure audible onset delay, fundamental growth in dB/s, time to stable pitch and spectral settling independently. [Clarinet articulation measurements](https://newt.phys.unsw.edu.au/jw/reprints/LiArticulationEcology.pdf) motivate varying tongue release relative to pressure buildup.
- [ ] Trial 5, 10, 20, 40 and 80 ms pressure rises with early, coincident and late tongue release. These are experimental settings. Fit ranges from dry recordings by instrument, register, articulation and dynamic. Include soft starts, accents, repeated short notes, slurs with uninterrupted breath and release tails. Track CC11, velocity, vibrato and pitch bend separately.

## 5. Acceptance and rollout

- [ ] Archive 0.7.5 and candidate renders with reference provenance. Compare low, middle, high and register breaks at quiet, medium and loud dynamics. Reserve unseen notes for validation. Report pitch error, partials relative to fundamental, spectral envelope, noise-to-tone ratio, transient timing and decay against repeated recordings. Set tolerances from reference variability before choosing a winner.
- [ ] Require blind, level-matched preference for naturalness and recognizable family on isolated notes and phrases. Recheck the [Arabesque arrangement](../docs/Arabesque.md) in context. Verify the dry model carries the timbre without target-tuned pickup harmonics.
- [ ] Run existing bore, reference, pressure, sustain, pickup, timbre, pitch and voice regressions. Sweep all playable keys enumerated from Technique::maps isolated and legato, verify finite output, no stuck notes, stable tuning, switching, cache versus rebuilt geometry, Unrestricted behavior and real-time CPU. Record remaining failures per preset before rollout.
