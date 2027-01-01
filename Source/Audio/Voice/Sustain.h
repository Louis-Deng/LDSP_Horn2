#pragma once

#include "../Bore/ToneHoles.h"
#include "../Instruments/InstrumentPresets.h"
#include <numbers>

class Sustain
{
public:
    static constexpr int defaultExpression = 80;

    // Shared musical dynamics relative to the pressure of a normal note.
    // The breakpoints are synthesis choices, not measured CC positions.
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

    // Embouchure follows the smoothed expression command independently of
    // the tongue envelope and vibrato. Full soft response at CC11 = 48.
    double softSupport() const noexcept
    {
        return std::clamp ((1 - current.expression) / 0.22, 0.0, 1.0);
    }

    bool flute() const noexcept { return family == Instruments::Source::jet; }

    void start (const Technique::Note& note, double sampleRate, int map) noexcept
    {
        phaseScale = 2 * std::numbers::pi / sampleRate;
        family = Instruments::bank[map].source;
        // Gauge pressure in kPa for jets, units of 5 kPa for valves.
        nominal = Flute::uses (map) ? Flute::jet (map, note.jetGroup).pressure
                          : flute() ? std::min (1.5, 0.32 * note.harmonic)
                          : 0.8 * note.air;
        if (family == Instruments::Source::lip)
        {
            // Slide motion changes effective length. On fixed tubing
            // use a smaller embouchure bend with less travel high up.
            const double cents = Technique::slideMap (map) ? 55 : 40 - 2 * (note.harmonic - 2);
            lift = std::exp2 (-cents / 1200) - 1;
            cover = std::exp2 (cents / 1200) - 1;
            loading = 0;
            vibrato = 0.0058;
            return;
        }

        vibrato = flute() ? 0.0087 : 0.007;
        const int vent = ToneHoles::firstOpen (map, note.openMask);
        const double length = ToneHoles::soundingFraction (map, note.openMask, note.halfMask);
        // Use adjacent vent spacing, continuing the chromatic spacing at
        // register boundaries where the equivalent hole map wraps around.
        const auto spacing = [=] (int hole)
        {
            if (hole < 0 || hole > Technique::holeCount (map))
                return std::exp2 ((hole - vent) / 12.0) - 1;
            // A second speaker can follow the last main pad in the mask.
            // Skip it from either direction when bending between the bell
            // and the last extension pad on a dual-vent clarinet.
            if (hole == Technique::holeCount (map) - 1
                && (ToneHoles::registerMask (map) & (1u << hole)))
                hole += hole < vent ? -1 : 1;
            const double adjacent = hole == Technique::holeCount (map) ? 1
                : ToneHoles::fraction (map, hole) + ToneHoles::ventCorrection;
            // Half holes and forked fingerings can coincide with the
            // adjacent pitch. Keep both directions playable in that case.
            const double delta = adjacent / length - 1;
            return hole < vent ? std::min (delta, -0.056) : std::max (delta, 0.059);
        };
        // Partial travel only. Higher register fingerings have less latitude.
        const double travel = 0.32 / (1 + 0.2 * (note.harmonic - 1));
        lift = travel * spacing (vent - 1);
        cover = travel * spacing (vent + 1);
        loading = ToneHoles::ventCorrection / length;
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
        const bool lip = family == Instruments::Source::lip;
        const double opening = lip ? std::abs (current.bend) : current.bend * current.bend;
        const double length = 1 + opening * (current.bend > 0 ? lift : cover);
        const double pitch = (1 + vibrato * pulse) / length;
        if (!flute())
        {
            // Reed closure compresses the upper end of the pressure range.
            // Model the narrower range by reducing slope above mezzo forte.
            const double pressure = !lip && current.expression > 1
                ? 1 + 0.65 * (current.expression - 1) : current.expression;
            return { nominal * pressure * (1 + (lip ? 0.06 : 0.08) * pulse),
                     pitch, loading * opening, 0 };
        }
        const double colour = 0.105 * std::clamp ((current.expression - 1) / 0.30, 0.0, 1.0);
        return { nominal * current.expression * (1 + 0.10 * pulse),
                 pitch, loading * opening, std::lerp (colour, 0.96, current.overblow) };
    }

private:
    struct Controls { double expression = 1, depth = 0, rate = 3 + 320.0 / 127, bend = 0, overblow = 0; };
    Controls current, target;
    Instruments::Source family = Instruments::Source::manual;
    double nominal {}, vibrato {}, phase {}, phaseScale {}, lift {}, cover {}, loading {};
};
