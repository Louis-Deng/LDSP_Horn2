#include "../Source/audio-components/HornVoice.h"
#include <cassert>

int main()
{
    for (bool waveguide : { false, true })
    {
        // One uniform, lossless cylinder with exactly 48 samples of travel.
        Bore tube;
        tube.prepare (48000, { { 0.34723, 0.008 } });
        for (int i = 0; i <= 48; ++i)
        {
            const float pressure = tube.process (i == 0 ? 1.f : 0.f, waveguide);
            assert (std::abs (tube.pressureAt (0) - pressure) < 1e-6);
            assert (tube.pressureAt (0.25) == (i == 12 ? 1.0 : 0.0));
            assert (tube.pressureAt (0.34375) == (i == 16 || i == 17 ? 0.5 : 0.0));
            if (i < 48) assert (tube.pressureAt (1) == 0);
            else assert (std::abs (tube.pressureAt (1)) > 1e-6);
        }
        tube.reset();
        assert (tube.pressureAt (1) == 0);

        HornVoice stereo, reverse, mono;
        for (auto* v : { &stereo, &reverse, &mono })
            v->prepare (48000);
        stereo.setPickups (false, 0.36, 1);
        reverse.setPickups (false, 1, 0.36);
        mono.setPickups (true, 0.25, 0.75);
        for (auto* v : { &stereo, &reverse, &mono })
            v->noteOn (62, 0.8f);
        double difference = 0;
        for (int i = 0; i < 9600; ++i)
        {
            if (i == 4800) stereo.setPickups (true, 0.36, 1);
            auto a = stereo.processStereo (false, waveguide, true);
            auto b = reverse.processStereo (false, waveguide, true);
            auto m = mono.processStereo (false, waveguide, true);
            assert (m[0] == m[1] && m[0] == b[0]);
            if (i < 4800)
            {
                assert (a[0] == b[1] && a[1] == b[0]);
                difference += std::abs (a[0] - a[1]);
            }
            if (i > 5040) assert (a == m);
        }
        assert (difference > 0.01);
    }
}
