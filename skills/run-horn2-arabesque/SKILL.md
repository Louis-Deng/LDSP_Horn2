---
name: run-horn2-arabesque
description: Prepare, render and evaluate the Horn2 Arabesque ensemble test, including register-safe phrase assignments, synchronized plugin video and interval measurements.
---

# Run the Arabesque ensemble test

Read docs/Arabesque.md and AGENTS.md from the Horn2 root. Use the current phrase rules even when consulting the archived arrangement.

1. Assign one instrument per active voice for each entire phrase. Change players and octave placement only at phrase boundaries. Choose idiomatic sounding registers, keep the melody above accompaniment and verify every key against docs/physmod-imp/fingerings.csv. Preserve rests and document any changes.
2. For the expansion score run `python3 scripts/arabesque_expansion.py Builds/ArabesqueTrial` in a fresh output directory and `python3 tests/test_arabesque.py`. Inspect Phrases.csv, MIDI and lane files. The MIDI markers alone do not recall presets.
3. Use a separate VST3 instance per voice. Schedule factory recalls and note gates from the sample positions in the lanes. Follow the documented rate, controllers and mix. Record version, offsets and pickup settings. Keep isolated stems and editor captures. Score generation alone yields no hosted recording.
4. Show the full lead editor and supporting keyboards. Annotate each voice with its instrument and development group in the video. Verify active keys, empty rests, transitions, alignment, final decay, stereo signal and encoded duration.
5. Compare matched takes with the same assignments, velocities, timing, balance and estimator. Report note coverage, missing estimates, overlap count, median absolute interval deviation and count over 40 cents. Apply the criterion to all overlapping pairs. Keep short-note observations separate from sustained pitch sweeps.
6. Update docs/Arabesque.md with measured results and limitations. Keep local media under Output and avoid committing generated recordings.
