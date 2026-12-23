#include "../Source/audio-components/Profile.h"
#include "../Source/audio-components/HornVoice.h"
#include <cassert>
#include <iostream>

int main()
{
    const Profile initial;
    auto baseline = Bore::makeSegments (64);
    auto current = initial.geometry();
    for (size_t i = 0; i < baseline.size(); ++i)
    {
        assert (baseline[i].length == current[i].length);
        assert (baseline[i].radius == current[i].radius);
    }

    const Profile old { 43, 2345, 321, 543, 230, 9 };
    const auto before = old.geometry();
    for (int mask = 0; mask < 128; ++mask)
    {
        const auto next = old.roll (mask, 8123);
        const int locks = Profile::effective (mask);
        if (locks & Profile::number) assert (old.count == next.count);
        if (locks & Profile::total) assert (old.mm == next.mm);
        if (locks & Profile::damping) assert (old.loss == next.loss);
        if (mask == 127) assert (old == next);
        const auto after = next.geometry();
        for (size_t i = 0; i < after.size(); ++i)
        {
            if (locks & Profile::sizes) assert (before[i].length == after[i].length);
            if (locks & Profile::widths) assert (before[i].radius == after[i].radius);
        }
    }

    int nearUnity = 0;
    for (unsigned seed = 0; seed < 4096; ++seed)
    {
        const auto p = initial.roll (0, seed);
        assert (p.count >= 1 && p.count <= 512 && p.mm >= 30 && p.mm <= 540);
        assert (p.loss >= 0 && p.loss <= 48);
        nearUnity += std::pow (10.0, -p.loss / 20) >= 0.9;
        double sum = 0;
        for (const auto& s : p.geometry())
        {
            const auto fraction = s.length * p.count * 1000 / p.mm;
            assert (fraction >= 0.049999 && fraction <= 8.000001);
            assert (s.radius >= 0.001 && s.radius <= 0.060);
            sum += s.length;
        }
        assert (std::abs (sum * 1000 - p.mm) < 1e-8);
    }
    assert (nearUnity > 1900 && nearUnity < 2300);

    for (int n : { 1, 2, 64, 512 })
    {
        // A uniform cylinder has one reflection. Loss applies twice, even
        // when multiple physical sections occupy a single delay sample.
        std::vector<Bore::Segment> tube (n, { 0.350 / n, 0.008 });
        Bore b;
        b.prepare (44100, tube, 6);
        b.process (1, false);
        for (int i = 1; i < 88; ++i) b.process (0, false);
        const double expected = -0.43316 * std::pow (10.0, -12.0/20);
        assert (std::abs (b.feedback (true) - expected) < 1e-6);
        assert (std::abs (b.feedback (false) - expected) < 1e-6);
    }
    // Host reset during a profile crossfade must preserve the new geometry.
    HornVoice interrupted, fresh;
    interrupted.prepare (48000);
    fresh.prepare (48000);
    interrupted.noteOn (60, 0.8f);
    for (int i = 0; i < 500; ++i) interrupted.process (false, true);
    Bore candidate;
    candidate.prepare (48000, baseline, -1.0);
    assert (!candidate.healthy() && !interrupted.install (candidate));
    candidate.prepare (48000, before, old.loss);
    assert (interrupted.install (candidate));
    interrupted.process (false, true);
    interrupted.reset();
    candidate.prepare (48000, before, old.loss);
    assert (fresh.install (candidate));
    interrupted.noteOn (60, 0.8f);
    fresh.noteOn (60, 0.8f);
    for (int i = 0; i < 2048; ++i)
        assert (interrupted.process (false, true) == fresh.process (false, true));

    for (int rate : { 32000, 44100, 48000, 96000, 192000 })
    {
        HornVoice voice;
        voice.prepare (rate);
        voice.noteOn (60, 0.8f);
        for (int n : { 1, 2, 3, 128, 512 })
            for (int mm : { 30, 540 })
                for (float loss : { 0.f, 48.f })
                {
                    Profile profile { n, 0, 712, 533, mm, loss };
                    Bore b;
                    b.prepare (rate, profile.geometry(), loss);
                    for (int i = 0; i < 4096; ++i)
                    {
                        const auto x = b.process (i == 0 ? 1.f : 0.f, false);
                        assert (b.healthy() && std::isfinite (x));
                        assert (std::abs (b.feedback (true) - b.feedback (false)) < 1e-5);
                    }
                    b.reset();
                    assert (voice.install (b));
                    for (int i = 0; i < 2048; ++i)
                        assert (std::isfinite (voice.process (i & 128, i & 256)));
                }
    }
    std::cout << nearUnity << "/4096 rolls retained at least 90% amplitude\n";
}
