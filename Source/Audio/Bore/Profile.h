#pragma once
#include "Bore.h"
#include "../Instruments/Technique.h"
#include "../Instruments/InstrumentPresets.h"

struct Profile
{
    int count = 64, seed = 0, lengths = 0, diameters = 0, mm = 180;
    float loss = 0;
    int instrument = 0;
    double inputMm = 0, outputMm = 0;

    unsigned revision = 0;
    double editedMm = 0;
    int midi = -1, fingering = 0;
    Instruments::Source type = Instruments::Source::manual;

    float mouthpieceCents = 0;

    double totalMm() const
    {
        return revision ? editedMm : (instrument ? Instruments::totalMm (instrument) : mm);
    }

    void setPlayingOffsets (double input, double manualOutput)
    {
        // Vent positions reference the original all-closed span of this bore.
        setOffsets (input, Technique::holeCount (fingering) ? Instruments::bank[instrument].outputMm : manualOutput);
    }

    void setOffsets (double input, double output)
    {
        const double limit = std::max (0.0, totalMm() - 1.0);
        inputMm = std::clamp (input, 0.0, limit);
        outputMm = std::clamp (output, 0.0, limit - inputMm);
    }

    // Approximate the two ports as the boundaries of the resonating air column.
    std::vector<Bore::Segment> activeGeometry() const
    {
        return trim (geometry());
    }

    std::vector<Bore::Segment> trim (std::vector<Bore::Segment> sections) const
    {
        if (inputMm <= 0 && outputMm <= 0) return sections;
        double skip = inputMm * 0.001;
        for (auto& section : sections)
        {
            const double removed = std::min (skip, section.length);
            section.length -= removed;
            skip -= removed;
        }
        skip = outputMm * 0.001;
        for (auto it = sections.rbegin(); it != sections.rend(); ++it)
        {
            const double removed = std::min (skip, it->length);
            it->length -= removed;
            skip -= removed;
        }
        std::erase_if (sections, [] (auto segment) { return segment.length < 1e-12; });
        return sections;
    }

    bool operator== (const Profile&) const = default;

    // A zero override reproduces the corresponding 0.4.1 seed stream.
    std::vector<Bore::Segment> geometry() const
    {
        // Keep the original lengths, even when outside the custom control range.
        if (instrument != 0) return Instruments::geometry (instrument);

        auto v = Bore::makeSegments (count, seed);
        v.resize (static_cast<size_t> (count));
        if (count < 3)
            for (auto& s : v) s.length = 0.180 / count;
        if (lengths)
        {
            std::mt19937 rng (static_cast<unsigned> (lengths));
            // Start at the floor, then distribute the remaining length in
            // proportion to random weights. Saturated sections leave the pool.
            double remaining = 0.95 * count;
            for (auto& s : v)
                s.length = 0.001 + std::pow (double (rng()) / rng.max(), 4);
            for (;;)
            {
                double sum = 0;
                for (auto& s : v) if (s.length > 0) sum += s.length;
                const double scale = remaining / sum;
                bool capped = false;
                for (auto& s : v)
                    if (s.length * scale > 7.95)
                    {
                        s.length = -1;
                        remaining -= 7.95;
                        capped = true;
                    }
                if (capped) continue;
                for (auto& s : v)
                    s.length = (s.length < 0 ? 8.0 : 0.05 + s.length * scale) * 0.180 / count;
                break;
            }
        }
        if (mm != 180)
            for (auto& s : v) s.length *= mm / 180.0;
        if (diameters)
        {
            std::mt19937 rng (static_cast<unsigned> (diameters));
            const auto unit = [&] { return double (rng()) / rng.max(); };
            // Smooth contours bound total scattering even after delay collapse.
            const double base = 0.001 * std::pow (60.0, unit());
            const double phase = 6.283185307 * unit();
            const double cycles = 0.25 + 2.75 * unit();
            for (int i = 0; i < count; ++i)
            {
                const double angle = phase + 6.283185307 * cycles * i / count;
                v[static_cast<size_t> (i)].radius = std::clamp (base * std::exp (0.20 * std::sin (angle)), 0.001, 0.060);
            }
        }
        return v;
    }

    enum Lock { number = 1, sizes = 2, widths = 4, damping = 8, total = 16, method = 32, exciter = 64 };
    static int effective (int locks)
    {
        if (locks & sizes) locks |= number | total;
        if (locks & widths) locks |= number;
        return locks;
    }

    bool canRoll (int locks) const
    {
        // Custom seeds cannot reproduce arbitrary measured dimensions.
        return effective (locks) != 127 && ((instrument == 0 && !revision) || !(locks & (sizes | widths | total)));
    }

    Profile roll (int locks, unsigned random) const
    {
        if (!canRoll (locks)) return *this;
        auto result = *this;
        result.instrument = 0;
        result.revision = 0;
        result.editedMm = 0;
        locks = effective (locks);
        std::mt19937 rng (random);
        const auto unit = [&] { return double (rng()) / rng.max(); };
        const int n = std::min (512, int (std::pow (513.0, unit())));
        const int l = 1 + int (rng() % 65535);
        const int d = 1 + int (rng() % 65535);
        const float db = float (48 * std::pow (unit(), 6));
        const int length = int (std::round (30 * std::pow (18.0, unit())));
        if (!(locks & number)) result.count = n;
        if (!(locks & sizes)) result.lengths = l;
        if (!(locks & widths)) result.diameters = d;
        if (!(locks & damping)) result.loss = db;
        if (!(locks & total)) result.mm = length;
        result.setOffsets (inputMm, outputMm);
        return result;
    }
};
