#pragma once
#include "../Instruments/Technique.h"

#include "../Instruments/Flute.h"
#include "../Instruments/Brass.h"
#include "PlayerMode.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <numbers>

// One player's pressure history is shared by both bores during a profile fade.
// Fluctuations are aperiodic. Neither the noise nor the envelope uses MIDI pitch.
class MouthPressure
{
public:
    struct Sample { double pressure, turbulence; };

    void prepare (double rate) noexcept
    {
        const auto pole = [rate] (double hz) { return -std::expm1 (-2 * std::numbers::pi * hz / rate); };
        slow = pole (9);
        fast = pole (4500);
        reset();
    }

    void reset() noexcept
    {
        seed = 0x31fbd8e7u;
        drift = hiss = 0;
    }

    Sample next (double envelope) noexcept
    {
        drift += slow * (noise() - drift);
        hiss += fast * (noise() - hiss);
        return { envelope * (1.0 + 0.20 * drift + 0.035 * hiss), hiss };
    }

private:
    double noise() noexcept
    {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return double (seed) / 2147483648.0 - 1.0;
    }
    std::uint32_t seed {};
    double slow {}, fast {}, drift {}, hiss {};
};

// Reduced one-degree-of-freedom valve and convected air-jet models.
// Pressure is normalized to 5 kPa on the valve branch. See todo/dsp.md
// for the reference player data and the separate synthesis assumptions.
class PressureDrive
{
    struct Valve
    {
        double v {}, x {};

        // Trapezoidal integration of x'' + w/Q x' + w^2 x = w^2 force.
        // The damped mechanical pole cannot sustain sound without energy.
        double step (double force, double g, double inverseQ) noexcept
        {
            const double accel = (force - x - (inverseQ + g) * v) / (1 + g * (inverseQ + g));
            const double velocity = v + g * accel;
            const double displacement = x + g * velocity;
            v += 2 * g * accel;
            x += 2 * g * velocity;
            return displacement;
        }
    };

    // Effective loaded values. Width is the dimensionless Bernoulli
    // coefficient. Pressure for one full travel is in units of 5 kPa.
    struct Reed
    {
        double hz = 2700, q = 0.65, width = 0.35, closing = 1.0;
        double constriction = 0;
    };

public:
    void setRegister (double centre, double rate, int instrument = 0,
                      double reedDamping = 0.9, double reedGain = 1.85, double span = 0,
                      int lipRegister = 0) noexcept
    {
        brass = Technique::slideMap (instrument) || Technique::valveMap (instrument);
        transverse = Flute::uses (instrument) && span > 0;
        reedResponse = Saxophones::uses (instrument) || DoubleReed::uses (instrument);
        reedMotion = reedGain;
        mappedReed = Technique::clarinet (instrument) || reedResponse;
        if (brass)
        {
            lipBand = std::size_t (std::clamp (lipRegister, 2, 8) - 2);
            slew = -std::expm1 (-1 / (.005 * rate));
            setLipSettings (Brass::defaults (instrument), true);
        }
        lowLip = brass && lipRegister == 2;
        const double lipDamping = lowLip ? (Technique::valveMap (instrument) ? .375 : .50)
                                : lipRegister == 3 ? (instrument == 15 || (instrument >= 26 && instrument <= 28) || instrument == 38 ? .21 : .38)
                                : lipRegister == 4 ? .24 : .16;
        const double damping = brass ? lipDamping : Flute::historical (instrument) ? .72
                             : transverse ? (span <= 2.1 ? 0.32 : 0.43)
                             : reedResponse ? reedDamping : mappedReed ? 1.3 : 0.8;
        player.setRegister (centre, rate, damping);
        if (!player.enabled()) relaxed = 0;
        relaxation = -std::expm1 (-2 * std::numbers::pi * centre / rate);
        // Provisional family parameters, shared across all fingerings.
        // Double blades have an additional flow-dependent pressure drop
        // in the narrow channel between the blades.
        switch (instrument)
        {
            case 49: blade = { 1880, .70, .29, 1.09, 3.6 }; break;
            case 50: blade = { 1580, .66, .31, 1.02, 3.2 }; break;
            case 51: blade = { 2850, .65, .25, 1, 0 }; break;
            case 52: blade = { 3110, .65, .245, 1, 0 }; break;
            case 53: blade = { 2700, .65, .25, 1, 0 }; break;
            case 54: blade = { 1220, .65, .275, 1, 0 }; break;
            case 55: blade = { 1500, .65, .29, .98, 0 }; break;
            case 56: blade = { 3750, .65, .24, 1.13, 0 }; break;
            case 43: blade = { 1000, 0.65, 0.30, 0.96, 3 }; break; // contrabassoon
            case 41: blade = { 3300, .65, .24, 1, 0 }; break;
            case 42: blade = { 1450, .65, .27, 1, 0 }; break;
            case 47: blade = { 1900, .65, .26, 1, 0 }; break;
            case 48: blade = { 860, .65, .28, 1, 0 }; break;
            case 40: case 46:
            case 4:  blade = { 2700, 0.65, 0.25, 1, 0 }; break; // clarinet
            case 29: blade = { 2780, .90, .25, 1.18, 4.5 }; break;
            case 39: blade = { 1800, .65, .28, .98, 0 }; break; // baritone sax
            case 16: case 17:
            case 5:  blade = { 3000, 0.6, 0.25, 0.95, 0 }; break; // soprano sax
            case 6:  blade = { 3150, 0.90, 0.23, 1.20, 5 }; break; // oboe
            case 11: blade = { 2450, 0.90, 0.27, 1.15, 4 }; break; // English horn
            case 12: blade = { 1450, 0.65, 0.30, 0.96, 3 }; break; // bassoon
            default: blade = {};
        }
        jetLength = transverse ? span * .001 : instrument == 10 ? 0.0028 : 0.004;
    }

    void setLipSettings (const Brass::Settings& settings, bool immediate = false) noexcept
    {
        if (!brass) return;
        targetLip = { settings.response[lipBand], settings.gap, settings.travel, settings.limit, settings.load };
        if (immediate) lip = targetLip;
    }

    double flow (MouthPressure::Sample air, double returning, double rate, double focus,
                 double reedMix, double jetMix, double lipRestHz, double pitchRatio = 1,
                 bool flute = false, double octaveMix = 0, double opening = 1, double softSupport = 0) noexcept
    {
        const double p = air.pressure;
        // Restore incident wave scaling from the mount reflection.
        const double wave = returning * std::lerp (0.5, -25.0, jetMix);
        const bool mapped = player.enabled();
        const double motion = mapped ? player.step (wave, pitchRatio) : 0;
        // Effective compliance of a paired blade in a narrow staple.
        relaxed += relaxation * (motion - relaxed);
        // The loaded reed needs no second relaxation pole.
        const double apertureMotion = reedResponse ? reedMotion * motion : mappedReed ? 2 * motion
                                    : 6 * relaxed;
        const double delta = p * std::lerp (1.1, 0.55, reedMix) - returning;
        const double force = std::clamp (delta - previousFlow, -2.0, 2.0);
        const double k = std::numbers::pi / rate;
        const double lipHz = lipRestHz * (0.85 + 0.35 * focus);
        const double lipTravel = lips.step (force * (5000.0 / 1152.0), k * lipHz, 0.30);
        // Estimated reed lip support lowers the reed closing pressure
        // and input loading at soft dynamics. Shared by all fingerings.
        const double support = mappedReed ? softSupport : 0;
        const double closing = blade.closing * (1 - 0.15 * support);
        const double reedTravel = reed.step (force / closing, k * blade.hz, 1.0 / blade.q);
        // The returning disturbance changes the aperture. Flow still
        // requires pressure across the valve, and stops at contact.
        // The lip opening responds to mechanical displacement and
        // returning-wave motion. In the low register the dynamic part
        // leads the pressure through a leaky velocity estimate.
        const double lipMotion = lowLip ? 2.4 * (motion - relaxed) : motion;
        if (brass)
        {
            const auto approach = [this] (double& value, double target) { value += slew * (target - value); };
            approach (lip.response, targetLip.response);
            approach (lip.gap, targetLip.gap);
            approach (lip.travel, targetLip.travel);
            approach (lip.limit, targetLip.limit);
            approach (lip.load, targetLip.load);
        }
        const double lipGap = brass
            ? std::clamp (lip.gap + lip.travel * lipTravel + (lip.response + .04 * softSupport) * lipMotion, 0., lip.limit)
            : 0.077 * std::clamp (1.0 + lipTravel + 22 * motion, 0.0, 7.0);
        const double reedGap = blade.width * std::clamp (1.0 - 0.12 * focus - reedTravel
                                                      + apertureMotion, 0.0, 2.0);
        const double area = opening * std::lerp (lipGap, reedGap, reedMix);
        // Series quadratic losses add in inverse squared conductance.
        const double gap = area / std::sqrt (1 + reedMix * blade.constriction * area * area);
        // Solve the Bernoulli flow with instantaneous normalized inlet load.
        const double mag = std::abs (delta);
        const double flow = gap > 0 ? 2 * gap * mag / (std::sqrt (gap * gap + 4 * mag) + gap) : 0;
        previousFlow = std::copysign (flow, delta);

        // Bernoulli jet speed at nominal 25 m/s. A perturbation crosses
        // the lip-to-edge distance at half the jet speed.
        const double band = 1.0 + 2.8 * focus * focus;
        // Flute p is mouth gauge pressure in kPa. Bernoulli jet speed
        // uses air density 1.2 kg/m^3 before the pressure reaches the edge.
        const double speed = flute ? std::sqrt (2000 * std::max (0.0, p) / 1.2)
                                     : 25 * std::sqrt (std::max (0.0, p)) * (1.0 + 2.2 * focus);
        // Raising pressure and narrowing the jet shorten transit time
        // continuously, without imposing an octave on the feedback.
        const double travel = jetLength * (1 - 0.18 * octaveMix);
        const double delay = std::clamp (2 * travel * rate / std::max (speed, 8.0), 1.0, double (history.size() - 2));
        const auto lag = static_cast<std::size_t> (delay);
        auto at = [&] (std::size_t n) { return history[(cursor + history.size() - n) % history.size()]; };
        const double convected = std::lerp (at (lag), at (lag + 1), delay - double (lag));
        double jet;
        if (transverse)
        {
            history[cursor] = motion;
            // Wider lip openings at longer spans divert more volume
            // and require more displacement to saturate the split.
            const double width = std::max (1.0, jetLength / .0025);
            const double diverted = std::tanh (0.15 + 0.025 * air.turbulence + 8 * convected / width);
            // Edge dipole from the change in diverted flow, with a
            // single relaxation pole limiting high-frequency gain.
            edge += relaxation * (diverted - edge);
            jet = opening * 0.096 * width * std::sqrt (std::max (0.0, p)) * (diverted - edge);
        }
        else
        {
            smooth += 1.0 / (1.0 + rate / (2 * std::numbers::pi * 900.0 * band)) * (returning - smooth);
            dc += 1.0 / (1.0 + rate / (2 * std::numbers::pi * 400.0 * band)) * (smooth - dc);
            history[cursor] = std::clamp (smooth - dc - (6.0 / 25.0) * motion, -0.1, 0.1);
            const double offset = 0.10 + 0.12 * air.turbulence;
            const double split = std::tanh (offset - 25.0 * convected);
            jet = opening * 0.3 * p * (split - std::tanh (0.1));
        }
        cursor = (cursor + 1) % history.size();
        // Relaxed embouchure dissipates residual bore energy at rest.
        const double load = (brass ? lip.load : (mappedReed ? 0.07 - 0.02 * support : 0.08)) + 0.16 * std::clamp (1 - 10 * p, 0.0, 1.0);
        const double valve = mapped ? previousFlow - load * returning : previousFlow;
        return std::lerp (valve, jet, jetMix);
    }

private:
    struct Lip { double response, gap, travel, limit, load; };
    Lip lip {}, targetLip {};
    std::size_t lipBand {};
    double slew {};
    bool lowLip {}, brass {};
    bool transverse {};
    double edge {};
    double reedMotion {};
    bool reedResponse {}, mappedReed {};
    Reed blade;
    double jetLength = 0.004, relaxation {}, relaxed {};
    PlayerMode player;
    Valve lips, reed;
    double previousFlow {}, smooth {}, dc {};
    std::array<double, 256> history {};
    std::size_t cursor {};
};
