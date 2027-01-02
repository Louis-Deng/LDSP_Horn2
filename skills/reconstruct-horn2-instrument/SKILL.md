---
name: reconstruct-horn2-instrument
description: Add or physically rebuild a Horn2 wind instrument from an approved study, including bore geometry, controls, player, factory integration and measurements. Use for implementation rather than pitch-only audits.
---

# Reconstruct a Horn2 instrument

Use AGENTS.md, todo/instruments.md and todo/clarinet.md in the project root. Read the family study and write a specimen-specific plan before editing DSP. For a phase, keep ownership of shared bank, chart and menu files explicit. Preserve prior IDs and measurement baselines.

1. Document reference planes and provenance. Reconcile the developed path, inlet volume, overlaps, diameters, impedance, taper, flare and termination. Account for every equivalent substitution once. Check the editor reduction against the refined solver geometry.
2. Measure the unloaded column before adding controls. Compare an independent cylinder cascade and matched-source response across rates. Check peak order, widths, loss and boundary rounding. See todo/physical-order.md.
3. Implement actual openings, speakers, forks, slide legs or valve ports and compensation. Retain the downstream tube. Verify closed cavities, linked pads, register pairs and all routes. Keep station coordinates fixed unless a survey or a bounded physical diagnosis justifies revision.
4. Use a pressure-driven player shared across broad registers. MIDI selects physical controls and register. Keep pitch labels out of excitation and harmonic selection out of pickups. Compare starts, slurs, repeated strikes and release. Apply the pitch workflow before selecting a factory offset.
5. Integrate the persistent preset, matching Technique map, geometry, cached bores, menu section and editor state. Regenerate the bore and fingering tables. Check the nearest family, original instruments and label independence with the relevant tests in tests/.
6. Follow the hosted protocol in todo/instruments.md. Publish the plan, measured results, assumptions, unresolved cases and links in the roadmap. Distinguish dry renders, hosted audio and physical specimen measurements.
