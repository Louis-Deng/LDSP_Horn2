// c++ -std=c++20 -O3 tests/PitchTest.cpp -o /tmp/pitch && /tmp/pitch
#include "../Source/Audio/Voice/HornVoice.h"
#include "../Source/Audio/Bore/Profile.h"
#include "../Source/Audio/Bore/FactoryBores.h"
#include <complex>
#include <iostream>

using Phasor = std::complex<double>;

// Project adjacent windows onto a concert-pitch reference. Phase drift
// measures detuning. The energy check rejects octave errors and noise
// that can also give a small wrapped phase difference.
struct Window
{
    Phasor projection {};
    double energy {}, weight {};

    void add (double sample, Phasor reference, double w)
    {
        projection += w * sample * reference;
        energy += w * sample * sample;
        weight += w;
    }

    double fraction() const { return 2 * std::norm (projection) / (weight * energy); }
};

static bool check (HornVoice& voice, int id, int key, int rate, float velocity,
                   bool waveguide, bool legato = false, FactoryBores* factory = nullptr, double tuning = 0)
{
    using Instruments::Source;
    const auto& preset = Instruments::bank[id];
    Profile profile;
    profile.instrument = profile.fingering = id;
    profile.midi = key;
    profile.type = preset.source;
    profile.setOffsets (preset.inputMm, preset.outputMm);
    Bore bore;
    if (!legato) voice.prepare (rate);
    voice.setMouthpieceCents (tuning);
    if (factory)
    {
        auto* cached = factory->find (profile);
        if (!cached) return false;
        voice.selectFactory (*cached);
    }
    else
    {
        auto sections = profile.activeGeometry();
        const auto mount = PlayingBore::configure (sections, id, key, preset.source, tuning);
        bore.prepare (rate, sections, 0, mount);
        if (!legato && !voice.install (bore)) return false;
    }
    voice.setPickups (false, Instruments::pickupFraction (preset.source, 0), 1);
    voice.noteOn (key, velocity, id, Technique::lookup (id, key));

    const double hz = 440 * std::exp2 ((key - 69) / 12.0 + tuning / 1200.0);
    const double tau = 2 * std::numbers::pi;
    const int size = rate / 10;
    Window channels[2][2];
    for (int i = -2 * size; i < 2 * size; ++i)
    {
        // Simulate a worker delivering the next fingering after note-on.
        if (legato && i == -2 * size + rate / 100 && !voice.install (bore)) return false;
        const auto sample = voice.processStereo (preset.source == Source::reed, waveguide,
                                                 preset.source == Source::jet);
        if (i < 0) continue;
        const auto reference = std::polar (1.0, -tau * hz * i / rate);
        const double w = 0.5 - 0.5 * std::cos (tau * i / size);
        for (std::size_t ch = 0; ch < 2; ++ch)
            channels[ch][i / size].add (sample[ch], reference, w);
    }

    for (const auto& pair : channels)
    {
        const double drift = std::arg (pair[1].projection * std::conj (pair[0].projection));
        const double cents = 1200 * std::log2 (1 + drift * rate / (tau * size * hz));
        const double fraction = std::min (pair[0].fraction(), pair[1].fraction());
        if (!(fraction > 0.25 && std::abs (cents) < 25))
        {
            std::cerr << "Map " << id << " key " << key << " at " << rate << " Hz, "
                      << cents << " cents, target energy fraction " << fraction << '\n';
            return false;
        }
    }
    return true;
}

int main()
{
    bool passed = true;
    FactoryBores factory;
    factory.prepare (44100);
    HornVoice voice;
    for (int id = 1; id <= Instruments::count; ++id)
        for (int key = 0; key <= 127; ++key)
        {
            if (!Technique::lookup (id, key).playable) continue;
            passed &= check (voice, id, key, 48000, 0.8f, true);
            passed &= check (voice, id, key, 44100, 0.05f, false, false, &factory);
        }

    for (int id = 1; id <= Instruments::count; ++id)
        for (double cents : { -50.0, 50.0 })
            for (bool waveguide : { false, true })
                passed &= check (voice, id, Technique::example (id), 48000, 0.8f,
                                 waveguide, false, nullptr, cents);

    // Cross the piccolo register break, then return to the same key.
    passed &= check (voice, 11, 85, 48000, 0.8f, true);
    passed &= check (voice, 11, 86, 48000, 0.8f, true, true);
    passed &= check (voice, 11, 85, 48000, 0.8f, true, true);
    voice.noteOff (85);
    for (int i = 0; i < 48000; ++i)
    {
        const auto output = voice.processStereo (false, true, true);
        if (i > 43200)
            for (float x : output) passed &= std::abs (x) < 1e-5f;
    }
    return passed ? 0 : 1;
}
