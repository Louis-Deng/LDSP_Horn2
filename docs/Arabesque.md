# Arabesque chamber test

For all new tests, keep **one instrument per phrase per voice**. Choose an idiomatic register for each player, verify every sounding note against the factory chart, and keep the melody above the accompaniment. Make any octave changes at phrase boundaries.

## Expansion ensemble for 1.5.0

Run `python3 scripts/arabesque_expansion.py "Builds/Arabesque Expansion"` and `python3 tests/test_arabesque.py`. Three passes through the six phrases provide 51 active assignments for 43 presets. Each opening uses two players. The inner voice joins at the answer. The second opening gives the contrabassoon the bass line one octave lower. The performance lasts 111.58 seconds including the final decay.

- `Phrases.csv` identifies the player, development group, concert MIDI range and time in seconds per assignment. Group labels belong in the video overlay only.
- `Arabesque.mid` has three concert-pitch voice tracks with markers for instrument changes. Markers are informational. Use the lane files to drive preset recalls.
- Each row of `lane0.txt`, `lane1.txt` and `lane2.txt` gives phrase start, attack, exclusive release (all in samples at 48 kHz), concert MIDI key, velocity and factory preset ID for lead, inner and bass respectively.

Use three instances of the 1.5.0 VST3 at factory settings. Recall each preset at phrase start, leave its automatic mapping intact and play with CC11 at 80. Show the full lead editor and only the keyboard areas of the other editors. Label each active voice with its preset and group. Check the isolated gates, encoded audio, timing and video against the assignment sheet.

### Matched concert tuning take

The [expansion tuning study](../todo/expansion-tuning.md) uses the same 666 attacks, releases, velocities, preset assignments and MIDI file. Each voice loads the revised player, one concert offset per preset and the Group A microphone placement. Use the same gain balancing and interval estimator for both recordings. These results include the effect of the changed microphones and player response.

| Factory take | Overlapping pairs | Median absolute error | Pairs above 40 cents |
|---|---:|---:|---:|
| Initial expansion | 990 | 46 cents | 553 |
| Revised concert defaults | 990 | 39 cents | 476 |

The revised take still exceeds the 40-cent criterion on 476 pairs. It is a diagnostic recording. The local files in `Output/Arabesque Concert Expansion` include the video, WAV, MIDI, phrase chart, note estimates and intervals. Each note had an active keyboard indication at its midpoint. The two-second holds in the tuning study test a different aspect of performance from these short phrases.

### Initial expansion take measurements

The factory render contains 666 notes. The captured keyboard for each note showed an active key at the midpoint. Both microphone channels carried signal in every gate. For playback, balance the isolated voices using sustained stereo RMS targets of 0.075, 0.026 and 0.023 respectively, with gain capped at 22× and the final mix peak at 0.8. The 25 fps video holds the latest editor capture between changes. Keep the capture host and audio/video files local.

The interval check below found a median absolute deviation of 46 cents across 990 overlapping pairs. **553 pairs exceeded 40 cents.** This take fails the earlier interval criterion. Keep that recording as the baseline. Short gates and register changes can affect the harmonic estimate, which searches within 300 cents of the written pitch per note.

The local `Output/Arabesque Expansion` folder includes `Notes.csv` (sample offsets, zero-based voice, preset, concert MIDI key, estimated cents and pre-mix level) and `Intervals.csv` (the two start samples, presets, keys and first minus second pitch offset). These are observations from one performance.

## Archived ten-player reference

The following instructions describe the original 1.1.0 recording, including its within-phrase changes and independent map controls. They apply only to reproducing that take.

Render the opening of Claude Debussy’s *Première Arabesque* twice in D major. This wind ensemble arrangement draws on bars 1–12 and 17–18 of [Mutopia’s public-domain score](https://www.mutopiaproject.org/cgibin/piece-info.cgi?id=1777) and adds a short cadence. Use all ten modern presets. Leave the Lissieu, Assisi and Haka flutes and the Franck and Fiebig trombones for the [factory sweep](../todo/plan.md#hosted-capture).

## Score and instruments

| Instruments | Written key | Playback from written pitch |
|---|---|---|
| Concert flute, oboe, bassoon and BB♭ tuba | D major | Concert pitch, with orchestral bass clef for bassoon and tuba |
| Piccolo | D major | Up one octave |
| B♭ clarinet, B♭ soprano saxophone and B♭ trumpet | E major | Down a whole step |
| English horn and horn in F | A major | Down a perfect fifth |

The 30 bars are in 4/4. The opening starts at 0.00 and 36.56 seconds. Each pass begins with two lines. The inner part enters for the answer. The 444 notes end at 73.50 seconds, followed by 1.50 seconds of room decay. The highest sounding line carries the melody. Instruments trade notes within each phrase. The score generator lists the player for every note of each line in `SEATING`.

Use the same mouthpiece setting for each player throughout. Read the offsets in cents from `players.txt`. They apply to the v1.1.0 Debug VST3 with independent fingering selection. The [concert presets](../todo/concert-tuning.md) now load these offsets directly. Tuning preserves the map. The presets retain zero additional damping because the recording’s 0.30 dB setting caused low register jumps in dry tests. Editing damping still switches to unrestricted fingering.

## Rebuild the reference inputs

From the project root, run the [score generator](../scripts/arabesque.py) with Python 3. It uses only the standard library and the [factory chart](physmod-imp/fingerings.csv).

```sh
python3 scripts/arabesque.py "Output/Arabesque Ensemble/EnsembleInputs"
```

Seed 1777 fixes small differences in note starts, releases and velocities. The written score precedes the rubato and articulation in the performance MIDI.

- `Arabesque-Written.musicxml` contains ten parts with key signatures and transposition metadata.
- `Arabesque-Concert.mid` already contains the sounding notes. Use each track’s preset and MIDI channel without further transposition. The format 1 file has one conductor track and ten instrument tracks. At 120 BPM and 24,000 ticks per quarter, each tick is one sample.
- `players.txt` contains the preset ID, tuning in cents and specific damping in dB. The host reads all 15 rows. Only IDs 4–6 and 9–15 play.
- `sections.txt` gives each chapter’s start sample and the first player in each voice. Zero means a rest. Use the lane files for subsequent handoffs.
- `lane0.txt`, `lane1.txt` and `lane2.txt` give the start, exclusive end, concert MIDI note, velocity, preset and body type for the melody, inner part and bass. Times are samples at 48 kHz.
- The three controller files hold expression at 80, vibrato depth at 0, rate at 64 and pitch wheel at center. Initialize each MIDI channel once. The host repeats these settings every 480 samples.

## Capture and verify

Load the actual Debug VST3 in three monophonic instances. Each plays a separate voice on its own local channel 1. At each handoff apply the new preset and verify key mapping and instrument type. Use Waveguide. After loading each named preset, set **Specific damping** to 0.30 dB and apply the instrument’s offset from `players.txt`. Leave Master at 0 dB and Mute off. Reselect **Chamber** microphone placement (36% and 64%) after each preset change. Use **Lecture** in Spatializer at 17% wet. Confirm that the displayed preset and key mapping still match the part after setting microphones, tuning and damping.

Process stereo blocks up to 256 samples, splitting at each 10 ms controller tick. Keep reverb tails running through rests. Measure both channels of each isolated voice before summing. Mix 78% of each microphone with 22% of its partner. Give the inner part and bass opposite 6% stereo offsets. Match sustained stereo RMS for each note to 0.078 for the melody, 0.024 for the inner voice and 0.020 for bass. Smooth gain changes over 30 ms and taper releases over 75 ms. When the outgoing gain exceeds 1.8 times the incoming gain, ease it down to that ratio in the last 10 ms of the gap to protect the next attack. Apply one overall trim of min(1.6, 0.82 / peak).

Show the live 720 × 850 lead editor above a 176-pixel strip with the three instruments and current keys, chapter, elapsed time, lead controls, pressure trace and stereo mix meters. Inspect the six woodwind contacts, teal acoustic vents, amber outlet and held keys. Capture every 1,920 samples for 1,875 frames at 25 fps. Encode H.264 yuv420p at CRF 16 with stereo AAC at 256 kb/s, the 12 chapters in `chapters.txt` and fast start.

Decode the MP4 and check timestamps, chapter names, 3,600,000 stereo samples, finite output below full scale and sustained energy in both channels at each gate. Check all MIDI notes and automation against the input data. Return `Debussy-Arabesque.mp4` and its matching MIDI. Keep only the latest verified take under `Output/Arabesque Ensemble`. The capture host and machine-specific setup stay outside Git.

Run `python3 tests/test_arabesque.py` to check the generated files and section assignments without rendering video.

## Interval check

Measure each note from the isolated stereo voice, using the last three quarters of the gate up to 16,000 samples and excluding the final 100 samples. Estimate its pitch offline from harmonic energy. For each pair of overlapping gates compare the difference between their offsets from the written interval. Report every pair in `intervals.csv`. The 40-cent limit applies to the arrangement. This check estimates one sustained pitch per note and does not measure instantaneous pitch during attacks.

## Ten-player reference take

The v1.1.0 Debug VST3 performed 444 notes in 75 seconds. The lead was always above the accompaniment by at least two semitones. Sustained stereo RMS on the inner voice and bass measured 10.24 and 11.82 dB below the lead respectively. The clarinet G4 at 48.535 seconds was replaced from a second render of the same passage with unchanged controls, velocity and timing. The video meters were refreshed after mixing.

The median absolute interval error was 12.1 cents and the largest was 38.4 cents. All 658 overlapping pairs were within 40 cents. These results apply to the recorded take. Recheck the stems when rendering again because preset changes can settle differently.

## SHA-256 reference

```text
3c2e55faa1a2e1d531569cb87aaf4373bc9044a5baa6737d4dff56dc623d4a68  Arabesque-Concert.mid
e5cc28b3227afc284c22e06b467a50f9301052a841431c28ec3c357f6786ef32  Arabesque-Written.musicxml
e16fd761616003e5c2d512fdfce4ab3e85dd614f4d36792b6030aea5a3cf72b5  cc0.txt
e16fd761616003e5c2d512fdfce4ab3e85dd614f4d36792b6030aea5a3cf72b5  cc1.txt
e16fd761616003e5c2d512fdfce4ab3e85dd614f4d36792b6030aea5a3cf72b5  cc2.txt
a6605c3e30d85a96aa535795d4175017a9f89d16684bdb6d41ef00c6108f3608  chapters.txt
525940e1ac759b6a9a930d91d45aa74eff6d4e0204d18ff44091e439d5a08713  lane0.txt
c7b694f19c2111d092c55ed25b79f690acebb7c00ad7ef0bd610e1c13990fceb  lane1.txt
b3bd9b76c8d4f5e82cb7d905b3ce079f8e4eebc37216bc19929901e5e34c0d9e  lane2.txt
d0e02f465bfa4967879e6f73765ea878b2ea2ad91bb3fa2ee825fdf5b5dbaa16  players.txt
b588e7325424efa4803b1473e54c5e84e816c563c85d5ee578fecf11f7f25d7a  sections.txt
```
