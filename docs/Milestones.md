# Horn2 development milestones

The concert expansion brought the bank from 15 to 58 instruments. Version 1.6.0 keeps the same 1,914 mapped configurations and applies the original concert tuning protocol to the 43 additions. See the [roadmap and group definitions](../todo/instruments.md) for membership. Group codes belong in development records and test video annotations.

## How the bank evolved

| Release | Development milestone | Evidence |
| --- | --- | --- |
| 1.0.0–1.0.6 | Established the reconstruction workflow across clarinet, soprano sax, double reeds, modern and historical flutes, trombones and valved brass. Standing waves determine pitch. | [Clarinet example](../todo/clarinet.md), [solver study](physmod-imp/theory.md), [historical flute log](physmod-imp/historical-flutes.csv), [slide log](physmod-imp/trombones.csv), [valve log](physmod-imp/valved-brass.csv) |
| 1.1.0 · 3e00e09 | Added velocity-shaped breath attacks and exposed brass player controls. | [Release history](../README.md#110) |
| 1.2.0 · 900a36e | Unified the flat preset menu under Concert Woodwind, Concert Brass and Historical Instruments. Factory selection binds the chart. Sound edits and randomization retain the source name with “(customized)”. Tuning keeps the map attached. | [Editor behavior](../todo/ui.md), [original concert audit](../todo/concert-tuning.md) |
| 1.3.0 · a4cfaba | Added 23 C1 instruments with the strongest starting evidence and 765 mapped keys. | [Source register](../todo/concert-sources.md), [C1 measurements](../todo/phase1-results.md) |
| 1.4.0 · 70d98c8 | Added 10 C2 woodwinds and 350 keys with documented estimates where surveys were incomplete. | [C2 measurements](../todo/phase2-results.md) |
| 1.5.0 · ca7a7d8 | Revisited 10 archived C3 instruments, adding 341 keys. The specialist models retain explicit measurement limits. | [Archive](../todo/concert-source-archive.md), [C3 measurements](../todo/phase3-results.md) |
| 1.6.0 | Extended concert defaults, corrected register response, expanded ensemble testing and packaged the development workflows. | [Tuning study](../todo/expansion-tuning.md), [physical diagnosis](../todo/physical-order.md), [Arabesque](Arabesque.md) |

## Changes since 1.5.0

The comparison starts at [ca7a7d8](https://github.com/Louis-Deng/LDSP_Horn2/commit/ca7a7d84ffbd947e09e5ae8cc93b0eedac72c1fc). The 1.6.0 changes preserve preset IDs, chart assignments, tone-hole positions and historical tunings.

### Factory sound and playing controls

- [Concert defaults](../Source/Audio/Instruments/InstrumentPresets.h) supply one measured offset per expansion preset and the 36/64 stereo pickup placement. Original tuning selects zero. The [editor regression](../tests/SpatializerTest.cpp) checks the original bank, microphone placement, manual tuning, recall and reselect.
- [Valved brass](../Source/Audio/Instruments/ConcertValves.h) and [modern slides](../Source/Audio/Instruments/ModernSlides.h) use revised shared lip settings for extended low registers, attachment routes, the double horn’s two sides and upper brass response.
- [Saxophones](../Source/Audio/Instruments/Saxophones.h) and [technique selection](../Source/Audio/Instruments/Technique.h) refine octave and palm response and low baritone support. [Double reeds](../Source/Audio/Instruments/DoubleReed.h) revise contrabassoon and oboe d’amore response.
- [HornVoice](../Source/Audio/Voice/HornVoice.h) and [PressureDrive](../Source/Audio/Excitation/PressureDrive.h) pass the shared throat response to the F basset horn and B-flat contrabass clarinet. Both now ascend across their soft register breaks. The [label independence test](../tests/ConcertBankTest.cpp) covers both tuning positions, repeated attacks and releases.

### Measurements and remaining issues

The [paired sweep](physmod-imp/intonation.csv) covers all 1,456 expansion keys at three dynamics and two tuning positions. All returned periods. At CC11 80 the median absolute deviation was 40.65 cents at zero and 31.2 cents at concert tuning. Group A measured 32.9 cents at concert tuning. See the [earlier baseline](physmod-imp/expansion-baseline.csv) for the separate comparison against the previous player.

The final clarinet pass rerendered both affected ranges and reused unchanged dry captures. The [hosted check](physmod-imp/extended-clarinet-hosted.csv) found no reversals across 222 attacks. The [sustain study](physmod-imp/expansion-sustain.csv) and [physical comparison](physmod-imp/physical-order.csv) document remaining weak and unstable modes. The piccolo trumpet still has high-register reversals. The sopranino sax palm notes remain sharp. Two trial throat reductions increased reversals and were excluded.

Run [the chart regression](../tests/test_group_c_pitch.py) on the published or newly rendered sweep. The [physical probe](../tests/PhysicalOrder.cpp) and [analysis script](../scripts/physical_order.py) reproduce the passive comparison and trial screen using the [study commands](../todo/physical-order.md#reproduction).

### Arabesque

The [score generator](../scripts/arabesque.py), [expansion arrangement](../scripts/arabesque_expansion.py) and [tests](../tests/test_arabesque.py) implement one player per active voice for an entire phrase, in a playable sounding register. The [capture protocol](Arabesque.md) shows the lead editor and supporting keyboards with group annotations.

The recorded matched takes used 666 attacks and 990 overlapping pairs. Median absolute interval error fell from 46 to 39 cents. **476 pairs still exceeded 40 cents**, so the revised take failed the ensemble criterion. These are earlier matched recordings. The final clarinet checks used separate sustained notes and hosted sweeps.

## Reusable workflows

The repository keeps versioned skill sources under `skills/`. Install the individual directories in the Codex skills folder to use them in another checkout.

| Skill | Use |
| --- | --- |
| [Research instruments](../skills/research-horn2-instruments/SKILL.md) | Evaluate sources, separate measurements from estimates and prioritize the roadmap. |
| [Reconstruct an instrument](../skills/reconstruct-horn2-instrument/SKILL.md) | Implement the physical model, chart and factory integration from a written study. |
| [Verify presets](../skills/verify-horn2-presets/SKILL.md) | Check menu behavior, map binding, customization and host state. |
| [Fix instrument pitch](../skills/fix-instrument-pitch/SKILL.md) | Check the physical path, passive modes and player before tuning. Includes the Group A/B precedents and sweep checker. |
| [Run Arabesque](../skills/run-horn2-arabesque/SKILL.md) | Prepare the arrangement, capture the plugin and evaluate intervals. |
| [Release Horn2](../skills/release-horn2/SKILL.md) | Reconcile a release against Git history, verify version and tests, and publish when authorized. |
