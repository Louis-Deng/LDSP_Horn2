# Timbre research and implementation plan

Use the [instrument workflow and roadmap](instruments.md) for every new instrument or rebuild. The [clarinet study](clarinet.md) supersedes earlier clarinet geometry and tuning targets.

See the [standing-wave audit and prioritized overhauls](acoustics.md) for the subsequent fractional-delay experiment and updated pitch results.
See [verification results](#verification-results) for the earlier timbre build, dry comparisons and known limitations. The detailed research checklist below retains the pre-change observations.

## Physical modeling constraints

- MIDI selects physical openings, slide or valve paths and a register. Within that register, share the player parameters across fingerings at equal controls. Allow pressure, embouchure, lip tension and jet speed to influence which resonance speaks. Never derive excitation frequency from the key, an estimated fundamental, a selected impedance peak or a per-note correction table.
- Keep the full pressure or radiated field. No picking, adding, suppressing or tracking individual partials, no pitch-synchronous filters and no automated microphone placement to favor a harmonic. Use fixed physical microphone coordinates for comparisons. Harmonic measurements belong in offline analysis only.
- Preserve natural changes in harmonic balance from valve closure, jet interaction, bore shape, losses and radiation. Document each proposed parameter with units, a measurement or stated assumption, and an audible prediction.

## Recommended order

1. [x] Capture the unassisted baseline and compare dry outputs and internal signal levels.
2. [x] Rebuild the clarinet inlet and compare trimmed, bare, assembled and vented resonance.
3. [x] Add tapered sections, frequency-dependent losses and connected vent loads.
4. [x] Couple family-specific reeds, lips and jets to the returning bore wave.
5. [x] Separate tongue opening, pressure buildup, slur and release.
6. [x] Sum external radiation with propagation delays and aperture directivity.
7. [ ] Review the first calibration and listening set. Repeat with held-out recordings and address unresolved register choices before accepting the sound.

## Verification results

The unassisted baseline is 0.8.0 at 9336c62. The first six steps have an implementation. Step 7 has objective checks and a listening set. Blind listening, broader measured geometry and held-out player comparisons remain open.

### What changed

- [InletTest](../tests/InletTest.cpp) holds the drive and wall model constant. At 48 kHz the first passive clarinet pressure peak moved from 187 Hz with the earlier trim to 173 Hz with the full body, 148 Hz with the 89 mm inlet and sealed vents, then 154 Hz with the distal vent open. Across 44.1, 48 and 96 kHz the peaks varied by at most 1 Hz. These are simulated peaks.
- [Factory geometry](../Source/Audio/Bore/AcousticGeometry.h) now adds inlet chambers, staple or bocal approximations, brass cups and taper subdivisions. The clarinet body retains its full 509 mm and the last vent sits 543.7 mm from the reed tip. Many other vent positions are still derived from intervals. Editing the body bypasses factory refinement. The editor shows the reduced cylinders.
- [PressureDrive](../Source/Audio/Excitation/PressureDrive.h) uses separate blade parameters and constriction for double reeds. The returning wave moves the valve aperture or enters the delayed jet. Stronger paired-blade compliance and relaxation addressed the very weak first oboe and English horn renders. Velocity changes tongue release and pressure buildup independently. Slurs preserve player state. Bore changes still crossfade into a new air column.
- [RadiationTest](../tests/RadiationTest.cpp) checks frequency-dependent loss, propagation time, closed and open vent behavior, and local pressure-flow versus scattering agreement. Both calculations use the same delay lines for mapped instruments. See the [acoustic equations](../docs/physmod-imp/theory.md#mapped-instrument-path).
- Tested 50%, 80%, 95% and 100% exterior signal. Chose 95% for stereo to retain some local pressure while making the externally radiated overtones more audible. Mono is external only. Fixed preamp factors are 0.4 for jets and 5 for double reeds on matching factory bodies. They apply to the whole waveform. On the 60 dry examples the adaptive trim reached 4.95× on 16 notes, down from 33. Median left-channel RMS reduction by the final saturator was 0.01 dB.
- Tested two and three inlet radii of headjoint shortening on the two nominal orchestral flutes. The prior effective lengths already allowed for end effects. Three radii gave lower median period error for both, so use 633 mm and 278.5 mm active lengths. This is an empirical shared geometry adjustment. It leaves the three historical instruments unchanged.

### Objective checks and limits

All 458 fingerings produced finite nonzero stereo energy at CC11 48, 80 and 104 in the isolated 48 kHz sweep. [RegisterTest](../tests/RegisterTest.cpp) checks label invariance for every register on both solvers, plus a clarinet vent change. The reference impulse comparison passed at six sample rates from 32 to 192 kHz. The maximum normalized error was below 2.73 × 10⁻⁸.

Across 458 notes at CC11 80, a normalized autocorrelation estimate found 451 periodic outputs versus 456 before. 98 were within 50 cents of the requested key versus 77 before. Median absolute error among estimates fell from 2.98 to 2.67 semitones. The estimator can misidentify a strong overtone. Never feed its estimates into synthesis. PitchTest still fails its concert-pitch requirements. PiccoloTest expects the former key-specific pressure and TimbreTest measures the old target-frequency partial ratios. Those tests remain unchanged. Wrong registers and uneven response are audible risks. For clarinet, 15 of 33 estimates landed within 50 cents, up from zero. Bassoon median error worsened from 3.19 to 6.94 semitones. Horn in F and tuba had no estimates within 50 cents. Prioritize register selection and check those results against manual fundamental identification before changing the mechanics again.

An optimized standalone voice rendered a one-second note for each preset in 37–122 ms per preset on this machine. This excludes JUCE hosting and room processing. It is an average workload check and gives no real-time deadline guarantee.

The table gives power-weighted spectral centroids in Hz for requested C4 over 200–500 ms. Use the louder channel of each dry render. The comparison uses [Philharmonia recordings](https://philharmonia.co.uk/resources/sound-samples/) from the [sample mirror](https://github.com/skratchdot/philharmonia-samples/tree/717b7de2bcae05e44aa8a3dde143c8d093b8f6c8/audio), one-second normal mezzo-forte notes except forte clarinet. The trombone recording is a modern proxy for the historical tenor. Differences in fundamental, dynamics, microphone, room and encoding confound this measurement. A closer centroid alone cannot establish realism.

| Instrument | Baseline | Candidate | Recording |
|---|---:|---:|---:|
| Concert flute | 285 | 329 | 651 |
| Clarinet | 367 | 461 | 587 |
| Oboe | 325 | 1094 | 1008 |
| Franck tenor | 269 | 533 | 1038 |
| Bassoon | 213 | 797 | 688 |

The final Debug VST3 played the [Arabesque arrangement](../docs/Arabesque.md) through three hosted instances with chamber microphones and room processing. All 444 gates had finite, nonzero energy on both channels of their isolated voices. The 75 s stereo mix peaked at 0.82 after overall gain adjustment. This check measures signal continuity only.

### Reproduce the comparison

Run from the root with C++20, Python 3 and NumPy. Keep the same renderer for both header trees.

```sh
mkdir -p Builds/review/base
git archive 9336c62 Source/Audio | tar -x -C Builds/review/base
for version in old new; do
    tree=.
    if [ "$version" = old ]; then tree=Builds/review/base; fi
    file=Builds/review/$version
    c++ -std=c++20 -O3 -I"$tree" tests/TimbreRender.cpp -o "$file-render"
    "$file-render" > "$file.raw" 2> "$file.csv"
    "$file-render" 80 > "$file-all.raw" 2> "$file-all.csv"
done
python3 scripts/timbre_review.py Builds/review Output/TimbreReview
```

Each A/B pair contains four 0.8 s notes per version. The phrase uses the lowest key, four semitones above, C4 clamped to the playable range, and an octave above the lowest key. CC11 values are 48, 80, 80 and 104. Both versions use velocity 0.8 and identical dry microphone positions. Only the last 10 ms of release fades. Compare Original-levels.wav with the gain-matched All-15.wav. Order follows IDs 9, 4, 6, 7, 12, 5, 13, 10, 11, 14, 15, 1, 2, 3, 8. Five-families.wav contains the first five comparisons. A zero period estimate in the CSV means no sufficiently strong periodicity.

## Completed in 0.8.0

- [x] Removed the MIDI-frequency oscillator and pickup partial generator from the voice. A damped bandpass favors a fixed instrument/register range in the returning wave. Its centers and saturating gains are provisional synthesis choices. Pressure and focus are shared within a register.
- [x] [RegisterTest](../tests/RegisterTest.cpp) checks label invariance across 15 presets and a clarinet vent change on both solvers. PressureDrive, Technique, Voice, Sustain, Factory and Instrument passed. Pitch, Piccolo and Timbre failed their previous targets. Register selection and intonation remain unresolved.
- [x] Dry 48 kHz stereo previews under Output/RegisterPreview. Each six-second pair plays baseline then candidate, four isolated notes starting at offsets 0, 2, 4 and 12 from the lowest mapped key. Velocity 0.8, CC11 80, waveguide, phrase RMS matched, 10 ms end fades. Order follows preset IDs 9, 4, 5, 6, 13, 1, 2, 3, 7, 8, 10, 11, 12, 14, 15.

## Inlet audit of the 0.8.0 baseline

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

## 1. Remaining source validation

- [ ] Record source flow, returning pressure, raw pickup pressures and output before and after adaptive gain, saturation and spatialization. Fix noise seed, controls and microphone positions. Check whether up to 5× gain near pressure nodes exaggerates noise or attacks.
- [ ] Extend [RegisterTest](../tests/RegisterTest.cpp) across registers, dynamics and both solvers. With geometry, controls, register and seed fixed, changing only the MIDI label must leave source flow and output sample-identical. With the label fixed, sweep tube length and vent area. Compare sounding frequency with independently measured resonance movement and flag mode jumps.
- [ ] Audit the provisional [register filter](../Source/Audio/Excitation/PlayerMode.h) and [feedback gain](../Source/Audio/Excitation/PressureDrive.h). Compare normal and bypassed filter paths. Cut the return wave and check that the filter decays. Sweep its center at fixed geometry to detect artificial locking. If it dictates pitch, replace its role with physical player mechanics. Do not retune it per note.
- [ ] Feed identical broadband pressure histories into the pickup path with fixed geometry, gain and microphone positions. Changing key or register metadata must leave the pickup transfer unchanged. Inspect the signal path for partial selection even if the metadata test passes.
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
- [ ] **Five flutes** — Separate cork branch, side-hole chimney, lip coverage and jet travel. The 17 mm trims and 9 mm piccolo trim remove upstream geometry. [UNSW’s 17.5 mm cork setting](https://www.phys.unsw.edu.au/music/flute/methods.html) is one measurement setup. Measure lip-to-edge distance independently. Current 4 mm travel at half a 25 m/s jet takes 0.32 ms. Sweep distance, speed, offset and turbulence against measured onset and register breaks, including whether the current pressure-driven filter shift forces an octave jump.
- [ ] **Five brass** — Fit [cup, throat and backbore](https://euphonics.org/11-5-brass-instruments/) plus receiver and leadpipe ahead of the slide or valve block. Start with cup compliance and throat inertance, then compare a distributed model. Fit lip rest frequency, aperture, damping and closure against pressure sweeps and partial transitions. Hold lip settings fixed within a register while changing tubing and verify that the sounding mode follows the bore.

## 4. Determine excitation duration

- [ ] Keep breath energy available throughout a sustained note. Separate tongue release, pressure rise, oscillation buildup, steady drive and passive ring-down. Use a short impulse only to measure the passive system. Jet transit time and mouthpiece propagation time are separate from attack duration.
- [ ] [HornVoice](../Source/Audio/Voice/HornVoice.h) uses a 5 ms smoothing time constant scaled by velocity on attack. From rest the mapped breath gate takes about 11–31 ms to rise from 10% to 90%. Release takes about 11 ms for 90% to 10%. These are control times. Measure audible onset delay, fundamental growth in dB/s, time to stable pitch and spectral settling independently. [Clarinet articulation measurements](https://newt.phys.unsw.edu.au/jw/reprints/LiArticulationEcology.pdf) motivate varying tongue release relative to pressure buildup.
- [ ] Trial 5, 10, 20, 40 and 80 ms pressure rises with early, coincident and late tongue release. These are experimental settings. Fit ranges from dry recordings by instrument, register, articulation and dynamic. Include soft starts, accents, repeated short notes, slurs with uninterrupted breath and release tails. Track CC11, velocity, vibrato and pitch bend separately.

## 5. Acceptance and rollout

- [ ] Archive 0.7.5 and candidate renders with reference provenance. Compare low, middle, high and register breaks at quiet, medium and loud dynamics. Reserve unseen notes for validation. Report pitch error, partials relative to fundamental, spectral envelope, noise-to-tone ratio, transient timing and decay against repeated recordings. Set tolerances from reference variability before choosing a winner.
- [ ] Require blind, level-matched preference for naturalness and recognizable family on isolated notes and phrases. Recheck the [Arabesque arrangement](../docs/Arabesque.md) in context. Verify the dry model carries the timbre without harmonic selection or synthesis.
- [ ] Run existing bore, reference, pressure, sustain, pickup, timbre, pitch and voice regressions. Sweep all playable keys enumerated from Technique::maps isolated and legato, verify finite output, no stuck notes, stable tuning, switching, cache versus rebuilt geometry, Unrestricted behavior and real-time CPU. Record remaining failures per preset before rollout.
