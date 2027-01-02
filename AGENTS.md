# Instrument development

For every new instrument or physical reconstruction, follow [the instrument workflow](todo/instruments.md) and use the [clarinet study](todo/clarinet.md) as the worked example. Add an instrument-specific plan before editing DSP. Keep the roadmap and measurements current.

Let standing waves determine pitch. MIDI may select physical configuration and broad register. Keep excitation free of target frequencies and pickups free of harmonic selection. Treat equal-tempered deviation as an offline observation. Preserve documented natural intonation.

## Versioning

For major releases, increment the second digit and reset the third to zero. For minor releases, increment the third digit.

## Arabesque tests

Assign one instrument to each active voice for the entire phrase. Change instruments only at phrase boundaries. Use an appropriate sounding register for each instrument and check every note against its factory fingering map. See [the Arabesque test](docs/Arabesque.md).
