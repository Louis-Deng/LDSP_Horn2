#pragma once

#include "../Bore/ToneHoles.h"
#include <numbers>

class PiccoloSustain
{
public:
    static constexpr int defaultExpression = 80;

    // Fletcher (1975), Eq. 1, adapted from flute to piccolo. The CC
    // breakpoints are playing choices, not measured controller positions.
    static double pressureRatio (int cc) noexcept
    {
        struct Point { int cc; double ratio; };
        constexpr Point curve[] { {0, 0}, {24, 0.65}, {48, 0.78}, {defaultExpression, 1},
                                  {96, 1.14}, {110, 1.30}, {127, 1.65} };
        Point previous = curve[0];
        for (const auto point : curve)
        {
            if (point.cc > previous.cc && cc <= point.cc)
                return std::lerp (previous.ratio, point.ratio,
                                  double (cc - previous.cc) / (point.cc - previous.cc));
            previous = point;
        }
        return previous.ratio;
    }

    struct Modulation
    {
        double pressure = 1, pitch = 1, admittance = 0, octave = 0;
    };

    void start (const Technique::Note& note, double sampleRate) noexcept
    {
        // Median upstream gauge pressure in kPa. Limit extrapolation
        // above the measured range of concert flute playing.
        medianKPa = std::min (1.5, 0.0008 * 440 * std::exp2 ((note.concertMidi - 69) / 12.0));
        constexpr int map = 11;
        const int vent = ToneHoles::firstOpen (map, note.openMask);
        const double length = ToneHoles::soundingFraction (map, note.openMask, note.halfMask);
        // Use adjacent vent spacing, continuing the chromatic spacing at
        // register boundaries where the equivalent hole map wraps around.
        const auto spacing = [=] (int hole)
        {
            if (hole < 0 || hole > Technique::holeCount (map))
                return std::exp2 ((hole - vent) / 12.0) - 1;
            const double adjacent = hole == Technique::holeCount (map) ? 1
                : ToneHoles::fraction (map, hole) + ToneHoles::ventCorrection;
            return adjacent / length - 1;
        };
        // Partial travel only. Higher register fingerings have less latitude.
        const double travel = 0.32 / (1 + 0.2 * (note.harmonic - 1));
        lift = travel * spacing (vent - 1);
        cover = travel * spacing (vent + 1);
        loading = ToneHoles::ventCorrection / length;
        phaseScale = 2 * std::numbers::pi / sampleRate;
    }

    void set (int expression, int depth, int rate, int wheel, bool atRest) noexcept
    {
        target = { pressureRatio (expression), depth / 127.0, 3 + 5 * rate / 127.0,
                   (wheel - 8192) / (wheel < 8192 ? 8192.0 : 8191.0), expression > 110 ? 1.0 : 0.0 };
        if (atRest) current = target;
    }

    Modulation next (double smoothing) noexcept
    {
        current.expression += smoothing * (target.expression - current.expression);
        current.depth += smoothing * (target.depth - current.depth);
        current.rate += smoothing * (target.rate - current.rate);
        current.bend += smoothing * (target.bend - current.bend);
        // Select register from steady pressure, independent of vibrato.
        current.overblow += 0.25 * smoothing * (target.overblow - current.overblow);
        phase += phaseScale * current.rate;
        if (phase >= 2 * std::numbers::pi) phase -= 2 * std::numbers::pi;
        const double pulse = current.depth * std::sin (phase);
        const double opening = current.bend * current.bend;
        const double length = 1 + opening * (current.bend > 0 ? lift : cover);
        // Approximately 15 cents at maximum depth, coupled to breath.
        const double colour = 0.105 * std::clamp ((current.expression - 1) / 0.30, 0.0, 1.0);
        return { medianKPa * current.expression * (1 + 0.10 * pulse),
                 (1 + 0.0087 * pulse) / length, loading * opening,
                 std::lerp (colour, 0.96, current.overblow) };
    }

private:
    struct Controls { double expression = 1, depth = 0, rate = 3 + 320.0 / 127, bend = 0, overblow = 0; };
    Controls current, target;
    double medianKPa {}, phase {}, phaseScale {}, lift {}, cover {}, loading {};
};
