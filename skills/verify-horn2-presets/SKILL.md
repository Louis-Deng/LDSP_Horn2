---
name: verify-horn2-presets
description: Implement or verify the Horn2 JUCE preset menu, automatic fingering selection, customization, tuning controls and host state recall. Use for preset behavior and regression testing.
---

# Verify factory preset behavior

Read todo/ui.md, README.md and tests/SpatializerTest.cpp. Trace the editor, processor, parameters and prepared bore lookup together. Use stable factory IDs for persistence and mapping.

- Build one flat JUCE menu with section headings Concert Woodwind, Concert Brass and Historical Instruments, in that order. Keep development codes in documentation, tests and video annotations. Keep the independent mapping selector and unrestricted status hidden.
- Selecting a factory preset loads its matching chart, geometry, excitation, factory tuning and applicable microphone settings. Never restore a separately chosen mapping. Preserve the existing ID ordering and flag host automation consequences of changing choice counts.
- Exercise original, concert and manual tuning. Check both prepared bores, map retention, session recall and reselect. Historical values stay at their documented reference.
- Test manual sound edits, automation, segment edits, Reset and successful randomization. Preserve the source name with “(customized)” and release the automatic map. Lock-only edits keep the preset. Reselect the same preset to restore it. Check room, master and controller assignments.
- Build the VST3 and SpatializerTest using SETUP.md. Run CTest and the standalone factory and technique tests. Exercise the actual editor and host state round trip when available. Record which paths were tested and any host-specific limitations.
