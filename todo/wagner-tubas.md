# Wagner tubas · Group C3

## Plans before DSP

Use the [instrument workflow](instruments.md), [clarinet example](clarinet.md) and [four-valve brass method](concert-valves.md). Compare with the existing double horn on open tubing and a descending chromatic run at fixed player pressure. Expect a broader response than the hand-loaded horn and a slower bell flare. Use 25 °C, ρ = 1.1769 kg/m³ and c = 347.23 m/s. MIDI is sounding pitch. A440 is an offline reference only.

### 3.09 · B♭ tenor

Use [Alexander 108](https://gebr-alexander.de/en/products/b-wagnertube-modell-108), 12.5 mm valve bore, 230 mm bell and four left-hand rotors. Adopt the family length of 2,900 mm and a perfect-fourth fourth rotor from the [Vienna Symphonic Library guide](https://www.vsl.co.at/academy/brass/wagner-tuba). Probe the fourth rotor versus 13 and compare low combinations with the horn. Limit the model to registers 2–8, concert MIDI 35–70. In modern B♭ notation a written C4 sounds B♭3. The older major-ninth convention would sound B♭2.

### 3.10 · F bass

Use [Alexander 111](https://gebr-alexander.de/en/products/f-wagnertube-modell-111), 13.5 mm valve bore, 250 mm bell and four left-hand rotors. Use the [family description](https://www.vsl.co.at/academy/brass/wagner-tuba) for the 3,800 mm length and perfect-fifth fourth rotor. Probe 123 versus 4 and 1234 to check the change of valve system. Expect slower low attacks and closer mode spacing. Model registers 2–8, concert MIDI 30–65. Written C4 normally sounds F3 or F2 under the older twelfth convention.

### Reference and uncertainty

[Edinburgh demonstrations 2515 and 2855](https://www.euchmi.ed.ac.uk/ujia.html) document Christopher Larkin playing two early-1930s Alexander instruments with a Halstead-Chidell horn mouthpiece. These archival RealVideo links identify the reference takes. The audio has not been auditioned. No complete specimen profile, modern matched impedance trace or measured rotary routing was located. Use the maker's diameters in preference to the guide's generic bore. Treat overall length as the developed lip-to-rim path including the mouthpiece once. Infer branch lengths from nominal valve intervals and leave the shortfall of combinations intact. Test the open tube at 44.1, 48 and 96 kHz against an independent transfer calculation before evaluating the lips. Check 100 and 640 ms slurs, repeated strikes and the standard three-level hosted sweep.

## Fixed routes and excitation

The [chart](../docs/physmod-imp/fingerings.csv) uses concert MIDI and numbers rotors 1–4. Both instruments use a 27 mm funnel from 17.48 to 3.98 mm, 6 mm throat and 35 mm backbore opening to 7.3 mm. The [section table](../docs/physmod-imp/bores.csv) retains the editor's three port sections. The solver divides their total span equally across four rotors. The first two loops lower the second register by a nominal whole step and semitone. The third supplies a minor third.

| Body | Ports mm each | Added lengths 1 / 2 / 3 / 4 in mm | Longest active mm |
| --- | ---: | --- | ---: |
| B♭ | 42 | 355 / 172 / 563 / 971 | 4961 |
| F | 48 | 465 / 226 / 737 / 1890 | 7118 |

The 6,000 mm editor limit applies to the resting tube. Factory playback adds loops to the assembled geometry without clipping. In the second register the relaxed band begins five semitones below open on tenor and four on bass. All such low combinations share the same mechanical setting per instrument. The [Wagner tests](../tests/WagnerTest.cpp) check loop sums, passivity, slurs and release. The F bass took 304 ms to cross 0.001 at velocity 16 on concert 47. The factory attack test allows 500 ms for that preset and still checks the order of all three velocities. See the [hosted and passive comparison](phase3-results.md) for measured response.
