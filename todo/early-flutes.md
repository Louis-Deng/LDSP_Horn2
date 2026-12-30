# Phase 4 · historical transverse flutes

## Plan and evidence

The baseline is the released 1.0.3 Debug VST3. Capture all 25 mapped keys per instrument, MIDI 62–86, 48 kHz dry stereo Waveguide, velocity 102, CC11 48/80/104, 640 ms on and 160 ms off. Preserve the existing D scale keyboard layout and show the measured output separately. Expect fewer register failures, different response on forked notes and clear differences in native pitch.

Use [Roudabush, Table 2.4 and chapters 2 and 6](https://scholarworks.iu.edu/iuswrrest/api/core/bitstreams/475287df-9e59-4518-80c8-740d41b210f6/content#page=30). Treat the reported sounding length as aperture centre to foot and the major and minor axes as an equal-area ellipse. The 17 mm cork setback remains an estimate. No complete original drilling charts or exact head profiles were located.

1. **Lissieu, Vienna.** Use a 502.4 mm cylinder, ID 16, aperture 8 × 7.8 and A462 reference. Model six holes without keys. Test the half-hole E flat and forked F against fully open neighbours, including the octave. [Myers, Berney and Brown](https://www.adrianbrown.org/Articles/Brown_case_study.pdf#page=6) distinguish total length from the sounding tube. Exclude unused wood beyond the cork.
2. **Anonymous, Assisi.** Use 580 mm sounding length, ID 19.2 narrowing to 15.7, aperture 9.1 × 8.2 and A390. Model a cylindrical head and reverse taper, six finger holes plus a normally closed foot key. Test the E flat key alone and compare E and forked F.
3. **Haka, Amsterdam.** Use 645 mm, ID 18.5 to 16.7, aperture 9.04 × 8.53 and reported A408. Keep a separate shallow taper, key and span. The dissertation discusses uncertain instrument classification on p. 14. Check whether its lowest resonance supports the D label at this reference. Keep the observed scale and explain discrepancies.

Estimate missing positions from [Rindel, Table 1, Hotteterre](https://vmcollectables.com/wp-content/uploads/2022/10/Acoustical-aspects-of-the-transverse-flute-from-1700-to-present.pdf), respecting small historical drillings. Check [the forked F](https://theinstrumentalist.com/october-2014-flute-talk/back-to-the-baroque-a-look-at-traverso-flute/) with the fifth hole open and the sixth closed. Use one fixed layout per instrument. Check impedance minima without jet feedback against an independent calculation and at 44.1/48/96 kHz. Evaluate register-wide blowing settings only after static geometry and pads. Then verify moving holes, slurs, attacks, releases, edited geometry, recall and the full plugin comparison. No pitch correction.

## Construction

[Flute.h](../Source/Audio/Instruments/Flute.h) contains the complete estimated drilling layouts in mm. [Editor geometry](../docs/physmod-imp/bores.csv) includes the 17 mm cork allowance. The [playing chart](../docs/physmod-imp/fingerings.csv) starts at the outer inlet plane. Subtract the effective riser length to get a drilling station from the aperture centre. The chart records the first open hole even when it functions as a register vent. The downstream bore stays connected.

| Model | Head, taper, foot in mm | Effective riser mm | Area mm² | Inlet impedance MPa·s/m³ | Cork cavity cm³ |
| --- | --- | ---: | ---: | ---: | ---: |
| Lissieu | Straight 502.4 | 13 | 49.01 | 8.34 | 3.42 |
| Assisi | 195, 300, 85 | 14 | 58.61 | 6.97 | 4.92 |
| Haka | 215, 335, 95 | 15 | 60.56 | 6.75 | 4.57 |

At about 25 °C, use ρ = 1.1769 kg/m³ and c = 347.23 m/s. Each junction uses ρc/S. The solver removes the cork allowance from the forward path and attaches its volume once as a sealed side branch. Effective riser depths include radiation. Preserve the aperture under tuning changes. The foot uses the open-end radiation filter. Holes use a chimney plus 1.4 radii for open loading and a closed cavity under the finger. The estimated wall depth is 4 mm on Lissieu and 4.5 mm on the others. Real undercut, leakage, pad clearance and variation in finger coverage remain unknown.

The six reference stations at 247, 287, 326, 390, 430 and 468 mm and the key at 525 mm on Rindel's 591 mm Hotteterre provide approximate proportions. The resulting diameters are estimates shared across both octaves. The [G sharp](https://www.phys.unsw.edu.au/music/flute/baroque/Gsharp5.baroque.html), [B flat](https://www.phys.unsw.edu.au/music/flute/baroque/Asharp5.baroque.html), [C](https://www.phys.unsw.edu.au/music/flute/baroque/C6.baroque.html) and [D](https://www.phys.unsw.edu.au/music/flute/baroque/D6.baroque.html) comparisons use UNSW's baroque fingerings. Applying these to the keyless Lissieu is a provisional interpretation of its upper forks. Its E flat exposes half the last hole. The other two flutes use the separate foot key. The highest D opens the first hole over the G fingering. It can select the third G resonance even though the chart indicates the fourth partial of the full tube.

## Passive checks

Probe the inlet with a matched-source impulse. Compare normalized admittance |(1−R)/(1+R)| to an independent frequency-domain transfer calculation using a 101-step taper, distributed closed stub, approximate thermoviscous loss and a 0.61-radius foot correction. Both calculations share the source dimensions. The comparison checks numerical behavior without establishing fidelity to the originals.

| Unperforated tube with cork | Waveguide first three minima Hz | Independent minima Hz | First admittance height, guide / independent | Half-power width Hz |
| --- | --- | --- | --- | --- |
| Lissieu | 306.2, 614.7, 924.3 | 305.8, 614.1, 923.2 | 92.8 / 101.3 | 8.5 / 7.8 |
| Assisi | 254.6, 530.7, 800.3 | 254.4, 530.4, 799.4 | 126.5 / 134.5 | 7.0 / 6.6 |
| Haka | 235.8, 482.3, 726.7 | 235.6, 482.0, 726.0 | 106.9 / 113.2 | 6.6 / 6.1 |

With the network installed, Lissieu's first minimum moves from 305 through 332 to 346 Hz as the sixth hole opens halfway and fully. Opening only the foot key moves Assisi from 254 to 268 Hz and Haka from 235 to 248 Hz. Forked F gives 370, 308 and 287 Hz respectively. Opening the sixth hole as well gives 379, 316 and 294 Hz. The compressed F–F sharp spacing is present before the player is coupled.

The largest shifts in the minima nearest the played notes between 44.1 and 96 kHz were 0.6, 4.2 and 6.4 cents. Increasing the two taper subdivisions from eight to sixteen at 96 kHz changed those minima by less than half a cent. Median absolute differences between the CC80 active tones and the nearest 48 kHz passive minima were 16, 19 and 17 cents.

## Player and listening results

Five shared jet settings span the two octaves. The motion filter has damping 0.72 and only responds to incoming waves. Lissieu uses 0.34–0.93 kPa, Assisi 0.32–0.85 and Haka 0.30–0.83 at CC80. Convection at half the Bernoulli speed takes about 0.13–0.42 ms across these settings. Edge flow drives the bore. A 6 ms movement connects fixed hole states during slurs. Microphones retain broadband radiation. Keyboard labels and reference pitches do not enter the feedback or pickup.

[Play the local comparison](../Output/HistoricalFlutes.html) or open [Lissieu](../Output/Lissieu/Lissieu-AB.mp4), [Assisi](../Output/Assisi/Assisi-AB.mp4) and [Haka](../Output/Haka/Haka-AB.mp4). The local videos alternate 1.0.3 and the rebuild at CC80. The 720 × 822 editor was captured at 25 fps with 48 kHz stereo audio in blocks up to 256 samples. Both microphones, dry mix and zero mouthpiece offset were fixed. The [per-key measurements](../docs/physmod-imp/historical-flutes.csv) preserve all three breath levels, with blanks for unclassified baseline notes. Pitch estimates use 440–600 ms. Attack is the first 10 ms frame at one tenth of sustained power.

| CC80 | First key Hz before → after | Median level dBFS before → after | Median spectral centroid Hz before → after | Narrowest step, MIDI keys |
| --- | --- | --- | --- | --- |
| Lissieu | 334.3 → 312.4 | −33.8 → −35.0 | 988 → 719 | 81–82, 34 cents |
| Assisi | 290.9 → 261.7 | −33.1 → −36.2 | 765 → 668 | 84–85, 29 cents |
| Haka | 262.1 → 242.3 | −33.0 → −36.4 | 758 → 682 | 65–66, 33 cents |

The Haka first tone of 242.25 Hz and seventh semitone at 366.73 Hz fit a C-based scale at A408 more closely than D at A408. The offline chart therefore uses C as its starting reference while MIDI 62 still selects all holes closed. This interpretation does not establish the original transposition. The other two charts start at D using their respective historical references. Cents are descriptive.

The baseline had seven unclassified soft notes and two medium Lissieu notes. All 225 rebuilt plugin sustains were classified and increased in order. The longest onset was 110 ms. A further 675 isolated note tests at 44.1, 48 and 96 kHz also rose in order across all three pressures. Older factory sessions restored the 17 mm offset on all three presets. A saved 9 mm custom offset survived a preset change and recall. [Regression coverage](../tests/HistoricalFluteTest.cpp) includes labels, fast and slow key movement, repeated notes, register changes, edited geometry and release.

Listen for the quieter, darker sound and the uneven steps at the forked notes. These differences may reflect estimated drillings or player response. A measured tone-hole chart and impedance trace would help distinguish them from historical intonation.
