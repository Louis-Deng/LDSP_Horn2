# Bass oboe and heckelphone · C3

## Plans before DSP

Use the [clarinet protocol](clarinet.md) with the 1.4.0 English horn and bassoon as regression controls. Both targets are in C sounding one octave below written A3–F6, concert MIDI 45–77. Compare low A against the first open pad, half-hole D5 and both octave zones. Use the [recording leads](concert-source-archive.md) for later listening. Neither instrument has a complete measured impedance trace or drilling chart in the source set. Treat every dimension except the specified anchors as an estimate.

### 3.01 Bass oboe

The [Mönnig 190 LF](https://www.moennig-adler.de/en/instruments/oboe/bassoboes/detail/model-190-lf) has low A, semi-automatic octave mechanism with third octave key, an open bell and two bocals. Choose straight construction and one neutral bocal. Use the [Chiarugi staple](https://www.oboe-shop.de/en/bass-oboe-staple-chiarugi-brass.html) opening axes 3.4 × 2.6 mm (equivalent diameter 2.97 mm), outlet 5 mm. Trace the effective reed, staple, bocal, expanding joints and flare from the reed tip. Expect a narrower, higher impedance inlet than the heckelphone. Check the high vent and the added low key independently.

### 3.02 Heckelphone

Reconstruct a low-A model with the early reed format from [The Heckelphone at 100, pp. 131–132](https://amis.mircat.org/jamis/2004_098.pdf#page=34). Use the 58.5 mm assembly and 24.5 mm old-style staple, 3.05 × 4.12 mm at entry, 6.1 mm outlet. The 34 mm equivalent chamber includes the compliance estimate. The [VSL description](https://www.vsl.co.at/products/studio/heckelphone) motivates a wider bore. Use a bulb and contracted outlet. Compare the fundamental and next passive modes against the straight bass oboe and inspect double-reed starts under identical pressure. The inferred pad layout does not establish historical key linkage.

## Built paths and response

The straight bass oboe runs 1,282 mm from equivalent inlet to rim. Use 32 mm of chamber, 28 mm of staple, 146 mm of bocal, 428 and 439 mm joints, then 135 and 74 mm of bell. The final diameter reaches 56 mm. The heckelphone runs 1,342.5 mm with a 58.5 mm reed assembly, 179 mm crook, 433 and 450 mm joints, 110 mm expanding section and a 61 + 51 mm bulb expanding to 78 and contracting to 36 mm. The [section table](../docs/physmod-imp/bores.csv) records mean diameters. [AcousticGeometry.h](../Source/Audio/Bore/AcousticGeometry.h) resolves the endpoint tapers. The cork overlap is excluded from the developed lengths.

[DoubleReed.h](../Source/Audio/Instruments/DoubleReed.h) assigns 20 main holes to each body with an additional half-hole at 364 or 381 mm. Low A closes the column. The first key opens at 1,154 or 1,207 mm. The upper range repeats the underlying main pads with a half-hole at concert 61–63, then the first and second octave vents. The straight instrument adds the third vent at 75. Drillings, mechanical linkages and the octave thresholds are estimates. The 1,880 and 1,580 Hz blade resonances use Q 0.70 and 0.66 respectively. A shared 650 Hz upper response centre on the bass oboe stabilized the isolated soft top notes after the initial 610 Hz trial dropped to a lower mode.

[Tests](../tests/DoubleReedTest.cpp) exercise tube continuity through the half-hole transition, paired fingerings and pad geometry at three rates. The closed-column first peaks at 48 kHz were 123.5 and 119 Hz. Compare the higher modes and onset data in the [phase report](phase3-results.md). A matched impedance trace with measured bocal and closed pad volumes is the next check for the systematic offset from the unloaded model.
