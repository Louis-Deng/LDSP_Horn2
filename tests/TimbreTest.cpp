#include "../Source/Audio/Voice/HornVoice.h"
#include "../Source/Audio/Bore/Profile.h"
#include "../Source/Audio/Bore/PlayingBore.h"
#include <cassert>
#include <complex>

// Compare partial amplitudes at the pickup after nonlinear loading.
// These checks guard against losing the instrument voicings or masking
// concert pitch. They cannot determine perceptual realism.
static auto spectrum (int id, int key, int rate, int expression)
{
    const auto& preset = Instruments::bank[id];
    Profile profile;
    profile.instrument = id;
    profile.setOffsets (preset.inputMm, preset.outputMm);
    auto sections = profile.activeGeometry();
    const auto mount = PlayingBore::configure (sections, id, key, preset.source);
    Bore bore;
    bore.prepare (rate, sections, 0, mount);
    HornVoice voice;
    voice.prepare (rate);
    const bool installed = voice.install (bore);
    assert (installed);
    voice.setPickups (false, Instruments::pickupFraction (preset.source, 0), 1);
    voice.noteOn (key, 0.8f, id, Technique::lookup (id, key));
    voice.setSustainControls (expression, 0, 64, 8192);

    const double tau = 2 * std::numbers::pi;
    const double hz = 440 * std::exp2 ((key - 69) / 12.0);
    const int size = rate / 5;
    std::array<std::complex<double>, 5> bins {};
    for (int i = -size; i < size; ++i)
    {
        const auto sample = voice.process (preset.source == Instruments::Source::reed,
                                           true, preset.source == Instruments::Source::jet);
        if (i < 0) continue;
        const auto phase = std::polar (1.0, tau * hz * i / rate);
        auto weighted = sample * (1 - std::cos (tau * i / size));
        std::complex<double> term = weighted;
        for (auto& bin : bins)
        {
            term *= phase;
            bin += term;
        }
    }
    std::array<double, 5> ratios {};
    for (std::size_t i = 0; i < bins.size(); ++i)
        ratios[i] = std::abs (bins[i]) / std::abs (bins[0]);
    return ratios;
}

int main()
{
    for (int rate : { 44100, 48000, 96000 })
    {
        const auto sax = spectrum (5, 65, rate, 80);
        const auto soft = spectrum (5, 65, rate, 35);
        const auto clarinet = spectrum (4, 65, rate, 80);
        const auto flute = spectrum (10, 65, rate, 80);
        const auto trumpet = spectrum (14, 65, rate, 80);
        assert (sax[1] > 0.20 && sax[2] > 0.12 && sax[1] > soft[1]);
        assert (clarinet[2] > 2 * clarinet[1] && clarinet[2] > 0.15);
        assert (flute[3] < 0.06 && trumpet[3] > 0.07);
        for (auto ratios : { sax, soft, clarinet, flute, trumpet })
            for (std::size_t i = 1; i < ratios.size(); ++i)
                assert (ratios[i] < 1);
    }
}
