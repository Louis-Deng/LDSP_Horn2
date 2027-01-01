#pragma once

#include "SlideDelay.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numbers>
#include <random>
#include <vector>

// Cylindrical sections from hw6q1.m and hw6q2.m (Louis Deng, after
// Gary P. Scavone). Drive is inlet volume flow, output is pressure / Zc1.
class Bore
{
public:
    struct Segment { double length, radius; }; // metres, inlet to outlet

    struct Vent { double position, radius, chimney, opening; }; // m, open area fraction
    struct Mount
    {
        double reflection = 1.0;
        bool stopped = false;
        double rest {}, sounding {}, loopEnd {}, extra {};
        bool acoustic {}, embouchure {};
        int slide = -1; // first of two moving legs, separated by the bow
        int valveBody {}, valveMask {}; // cached valved brass only
        int flickVent = -1;
        unsigned registerMask {}; // moving key network, bits identify nonlinear octave/register vents
        double aperture {}; // effective transverse inlet length in metres
        bool movingKeys() const noexcept { return registerMask || aperture > 0; }
        double microphoneGain = 1;
        std::array<Vent, 32> vents {};
        int ventCount {};
    };

    static std::vector<Segment> makeSegments (int count, int seed = 0)
    {
        std::vector<Segment> result;
        generate (result, count, seed);
        return result;
    }

    // Preallocate at the largest requested count on the preparation thread.
    // Subsequent changes at the same rate up to that count reuse all storage.
    void prepareRandom (double sampleRate, int count, int seed = 0)
    {
        generate (generated, count, seed);
        prepare (sampleRate, generated);
    }

    // MATLAB regression fixture with individually rounded cylinder delays.
    void prepare (double sampleRate)
    {
        mount = {};
        prepareGeometry (sampleRate, { { 0.020, 0.015 }, { 0.070, 0.010 }, { 0.090, 0.008 } }, true);
    }

    void prepare (double sampleRate, const std::vector<Segment>& geometry, double lossDb = 0)
    {
        prepare (sampleRate, geometry, lossDb, {});
    }

    void prepare (double sampleRate, const std::vector<Segment>& geometry, double lossDb, Mount mounting)
    {
        mount = mounting;
        prepareGeometry (sampleRate, geometry, false, lossDb);
    }

private:
    Mount mount;
    bool failed = false;
    std::vector<Segment> generated;

    static void generate (std::vector<Segment>& result, int count, int seed)
    {
        count = std::max (3, count);
        result.resize (static_cast<std::size_t> (count));
        std::mt19937 rng (0x484F524Eu ^ (static_cast<std::uint32_t> (count) * 0x9e3779b9u)
                                      ^ static_cast<std::uint32_t> (seed));
        // Scale raw outputs explicitly for identical UI and DSP across platforms.
        const auto unit = [&rng] { return static_cast<double> (rng()) / std::mt19937::max(); };
        constexpr double total = 0.180, minimum = 0.008, maximum = 0.015;
        const double mean = total / count;
        double start = 0, radius = minimum + (maximum - minimum) * unit();
        for (int i = 0; i < count; ++i)
        {
            // Jitter each internal boundary by up to 15% of the mean spacing.
            const double end = i + 1 == count ? total : mean * (i + 1 + 0.30 * (unit() - 0.5));
            if (i > 0)
            {
                radius += 0.002 * (unit() - 0.5);
                if (radius < minimum) radius = 2 * minimum - radius;
                if (radius > maximum) radius = 2 * maximum - radius;
            }
            result[static_cast<std::size_t> (i)] = { end - start, radius };
            start = end;
        }
    }

    void prepareGeometry (double sampleRate, const std::vector<Segment>& geometry, bool fixture, double lossDb = 0)
    {
        history.clear();
        sections.clear();
        if (mount.acoustic && (!std::isfinite (mount.rest) || mount.rest < 0)) return;
        if (geometry.empty() || !(sampleRate > 0) || !std::isfinite (sampleRate)
            || lossDb < 0 || !std::isfinite (lossDb)) return;

        const double samplesPerMetre = sampleRate / 347.23;
        double total = 0;
        for (const auto& segment : geometry)
        {
            if (!(segment.length > 0 && segment.radius > 0)
                || !std::isfinite (segment.length) || !std::isfinite (segment.radius)) return;
            total += segment.length;
        }
        if (mount.acoustic && mount.rest > total + 1e-6) return;
        // Allow space for the round-trip polynomial, its two filter states
        // and the independent rounding of three legacy fixture cylinders.
        // The input geometry describes the extended path. Keep only
        // its fixed part here. SlideDelay supplies the remaining travel.
        if (mount.slide >= 0)
        {
            if (!mount.acoustic || std::size_t (mount.slide) + 2 >= geometry.size()
                || !std::isfinite (mount.extra) || mount.extra < 0 || mount.extra >= total)
                return;
            total -= mount.extra;
            // Preserve the two leg indices even when a cup segment is
            // shorter than a sample. Fractional spans are assigned below.
            if (total * samplesPerMetre < double (geometry.size())) return;
        }
        const double samples = std::round (total * samplesPerMetre);
        if (!std::isfinite (samples) || samples >= static_cast<double> (history.max_size() / 4)) return;
        const auto end = std::max<std::size_t> (geometry.size() > 1 ? 2 : 1,
                                               static_cast<std::size_t> (samples));
        sections.reserve (geometry.size());
        std::size_t used = 0;
        const double gain = std::pow (10.0, -lossDb / (20.0 * double (geometry.size())));
        double pending = 1.0;
        double position = 0;
        for (std::size_t i = 0; i < geometry.size(); ++i)
        {
            position += geometry[i].length;
            if (isLeg (i)) position -= mount.extra * .5;
            // Round cumulative boundaries so tiny segments collapse, rather
            // than extending the bore. Leave a sample for each endpoint.
            const auto boundary = i + 1 == geometry.size() ? end
                : std::clamp (static_cast<std::size_t> (std::round (position * samplesPerMetre)),
                              mount.slide >= 0 ? used + 1 : std::size_t { 1 },
                              mount.slide >= 0 ? end - (geometry.size() - i - 1) : end - 1);
            const auto delay = fixture
                ? std::max<std::size_t> (1, static_cast<std::size_t> (std::round (geometry[i].length * samplesPerMetre)))
                : boundary - used;
            pending *= gain;
            if (delay == 0) continue;
            const double ratio = geometry.front().radius / geometry[i].radius;
            const double impedance = ratio * ratio;
            if (!(impedance > 0) || !std::isfinite (impedance)) return;
            if (mount.slide < 0 && !mount.ventCount && !sections.empty() && std::abs (sections.back().impedance - impedance) <=
                                      std::numeric_limits<double>::epsilon() * impedance)
                sections.back().delay += delay;
            else
                sections.push_back ({ used, delay, impedance });
            sections.back().endSamples = position * samplesPerMetre;
            sections.back().gain *= pending;
            pending = 1.0;
            used += delay;
        }
        if (mount.acoustic && (mount.ventCount || mount.slide >= 0) && total * samplesPerMetre >= double (sections.size()))
        {
            // Use the existing vent splits, giving vent locations priority
            // over coincident taper steps. Each delay needs a causal sample.
            for (int i = 0; i < std::min (mount.ventCount, int (mount.vents.size())); ++i)
            {
                const double x = mount.vents[std::size_t (i)].position * samplesPerMetre;
                for (auto& s : sections)
                    if (&s != &sections.back() && std::abs (double (s.start + s.delay) - std::round (x)) < 0.5)
                        s.endSamples = x;
            }
            double limit = total * samplesPerMetre;
            for (auto it = sections.rbegin(); it != sections.rend(); ++it)
            {
                it->endSamples = std::min (it->endSamples, limit);
                limit = it->endSamples - 1;
            }
            used = 0;
            double previous = 0;
            for (auto& s : sections)
            {
                s.endSamples = std::max (previous + 1, s.endSamples);
                s.span = std::max (1.0, s.endSamples - previous);
                s.start = used;
                s.delay = static_cast<std::size_t> (s.span);
                used += s.delay;
                previous = s.endSamples;
            }
        }
        else
            for (auto& s : sections)
            {
                s.endSamples = double (s.start + s.delay);
                s.span = double (s.delay);
            }
        line.resize (used);

        // Scavone's 8 mm fit at 44.1 kHz. Substitute (q+w)/(1+w*q)
        // for each q = z^-1 to preserve low-frequency delay at other rates.
        constexpr double fitRate = 44100.0;
        // Radiation depends on ka, so also scale delay by the outlet radius.
        const double effectiveRate = sampleRate * (geometry.back().radius / 0.008);
        const double w = (fitRate - effectiveRate) / (fitRate + effectiveRate);
        const auto warp = [w] (double c0, double c1, double c2)
        {
            return std::array { c0 + w*c1 + w*w*c2,
                                2*w*(c0+c2) + (1+w*w)*c1,
                                w*w*c0 + w*c1 + c2 };
        };
        a = warp (1.0, -0.3801, 0.0119);
        b = warp (-0.98 * 0.221, -0.98 * 0.4108, 0.0);
        const double scale = 1.0 / a[0];
        for (auto& c : a) c *= scale;
        for (auto& c : b) c *= scale;
        if (mount.stopped)
        {
            a = { 1, 0, 0 };
            b = { 0.98, 0, 0 };
        }
        if (mount.acoustic)
        {
            // A product of all the side branch and wall denominators gives
            // an ill-conditioned high-order direct form. Factor Q1 locally.
            history.resize (1);
            prepareAcoustics (sampleRate, geometry.front().radius);
        }
        else prepareMatrix();
        reset();
    }

public:
    void reset() noexcept
    {
        failed = false;
        std::fill (line.begin(), line.end(), Waves {});
        for (auto& section : sections) { section.cursor = 0; section.endPressure = 0; }
        if (mount.acoustic)
        {
            for (auto& wall : walls) wall.reset();
            if (mount.slide >= 0) slide.reset (mount.extra * .5 * samplesPerM);
            startKeys();
            for (auto& shunt : shunts)
            {
                shunt.memory = shunt.lastFlow = shunt.closedMemory = 0;
                shunt.lift = shunt.target;
            }
            for (auto& port : ports) port.reset();
            sampleIndex = 0;
        }
        inletPressure = 0;
        filter1 = filter2 = 0.0;
        std::fill (history.begin(), history.end(), 0.0);
        head = 0;
        matrixReturn = stateReturn = 0.0;
    }

    // Only called for two cached, unedited fingerings. Move
    // the complete wave state without allocating or duplicating the column.
    bool continueFingering (Bore& old) noexcept
    {
        const bool sliding = mount.slide >= 0 && mount.slide == old.mount.slide
                          && std::abs (mount.rest - old.mount.rest) < 1e-8;
        // A lip slur on unchanged tubing keeps the full travelling wave.
        // Distinct valve routes use the voice's short path crossfade.
        const bool sameValves = mount.valveBody && mount.valveBody == old.mount.valveBody
                             && mount.valveMask == old.mount.valveMask;
        if ((!sliding && !sameValves && !mount.movingKeys()) || std::abs (mount.aperture - old.mount.aperture) > 1e-12
            || mount.registerMask != old.mount.registerMask || !old.healthy() || !healthy()
            || samplesPerM != old.samplesPerM || shunts.size() != old.shunts.size()
            || shunts.size() != std::size_t (mount.ventCount) || line.size() != old.line.size()) return false;
        // Keep the destination wall-loss coefficients for the new
        // path while the active waves and filter memories travel together.
        if (sliding)
            for (int offset : { 0, 2 })
            {
                const auto i = std::size_t (mount.slide + offset);
                std::swap (walls[i].shelves, old.walls[i].shelves);
            }
        std::swap (mount, old.mount);
        std::swap (*this, old);
        startKeys();
        old.startKeys();
        return true;
    }

    // Inlet pressure / Zc1 = current drive + feedback from prior samples.
    float feedback (bool waveguide) const noexcept
    {
        if (history.empty()) return 0.0f;
        return static_cast<float> ((waveguide || mount.acoustic) ? (1.0 + mount.reflection) * line[sections.front().cursor].backward
                                             : matrixReturn);
    }

    bool healthy() const noexcept { return !failed && !history.empty(); }

    // Both solvers advance the waveguide. Read the most recent sample at
    // a fraction of the active (trimmed and fingered) acoustic length.
    double pressureAt (double fraction) const noexcept
    {
        if (!healthy()) return 0;
        if (fraction <= 0) return inletPressure;
        if (fraction >= 1) return sections.back().endPressure;
        double distance = fraction * double (line.size());
        if (mount.acoustic && (mount.ventCount || mount.slide >= 0))
        {
            const double x = fraction * sections.back().endSamples;
            const auto& s = *std::lower_bound (sections.begin(), sections.end(), x,
                [] (const Section& part, double at) { return part.endSamples < at; });
            distance = double (s.start) + double (s.delay) * std::clamp (1 - (s.endSamples - x) / s.span, 0., 1.);
        }
        const auto i = static_cast<std::size_t> (distance);
        return std::lerp (pressureAtSample (i), pressureAtSample (i + 1), distance - double (i));
    }

    // Positions refer to the resting body. Folded slide and valve loops add
    // path before downstream taps. Beyond a vent, monitor its radiation
    // with distance rolloff instead of moving the microphone to that hole.
    double pickupAt (double fraction) const noexcept
    {
        if (mount.rest <= 0 || mount.slide >= 0) return pressureAt (fraction);
        const double x = fraction * mount.rest;
        if (x > mount.sounding)
            return pressureAt (1) / (1 + (x - mount.sounding) / 0.25);
        const double path = x + (x >= mount.loopEnd ? mount.extra : 0);
        return pressureAt (path / (mount.sounding + mount.extra));
    }

    // Microphone on a line 25 cm from the bore axis. Use retarded time
    // for each opening and a finite aperture bandwidth at the source.
    double radiatedAt (double fraction) const noexcept
    {
        if (!mount.acoustic) return pickupAt (fraction);
        if (!healthy() || !std::isfinite (fraction)) return 0;
        const double mic = std::clamp (fraction, 0.0, 1.0) * mount.rest;
        double result = 0;
        for (const auto& port : ports)
        {
            if (port.signal.empty()) continue;
            const double dx = mic - port.position;
            const double distance = std::sqrt (dx * dx + 0.25 * 0.25);
            const double lag = distance * samplesPerM;
            // Two-point quadrature for the projected disk. Mean-square
            // lateral offset a^2 / 4 gives the circular piston small-ka
            // directivity 1 - (ka sin(theta))^2 / 8. Bell faces axially,
            // side chimneys and embouchure face toward the mic line.
            const double lateral = port.axial ? 0.25 : std::abs (dx);
            const double spread = port.halfRadiusSamples * lateral / distance;
            const auto sample = [&] (std::size_t back)
            {
                const auto size = port.signal.size();
                return port.signal[sampleIndex >= back ? sampleIndex - back : sampleIndex + size - back];
            };
            const auto read = [&] (double time)
            {
                const auto n = static_cast<std::size_t> (time);
                return std::lerp (sample (n), sample (n + 1), time - double (n));
            };
            result += 0.5 * (read (lag - spread) + read (lag + spread)) / distance;
        }
        return result;
    }

    float process (float drive, bool waveguide) noexcept
    {
        if (!healthy()) return 0.0f;
        // Both models follow the same drive even when the selector changes.
        const auto q1 = mount.acoustic ? 0.0 : matrixSample (drive);
        const auto q2 = waveguideSample (drive, mount.acoustic && !waveguide);
        if (!std::isfinite (matrixReturn) || !std::isfinite (stateReturn)
            || !std::isfinite (feedback (true)) || std::abs (matrixReturn) > 100
            || std::abs (feedback (true)) > 100 || (!mount.acoustic && std::abs (q1 - q2) > 0.001))
        {
            reset();
            failed = true;
            return 0;
        }
        inletPressure = waveguide || mount.acoustic ? q2 : q1;
        return static_cast<float> (inletPressure);
    }

private:
    struct Waves { double forward {}, backward {}; };
    struct Section
    {
        std::size_t start, delay;
        double impedance; // relative to the first section
        std::size_t cursor {};
        double gain = 1.0;
        double endPressure {};
        int firstVent = -1;
        double endSamples {}, span {};
    };
    std::vector<Section> sections;
    std::vector<Waves> line;
    std::array<double, 3> a {}, b {};
    double filter1 {}, filter2 {};

    double inletPressure {};
    double pressureAtSample (std::size_t index) const noexcept
    {
        if (index == 0) return inletPressure;
        const auto& s = *std::lower_bound (sections.begin(), sections.end(), index,
            [] (const Section& section, std::size_t n) { return section.start + section.delay < n; });
        const auto d = index - s.start;
        if (d == s.delay) return s.endPressure;
        // cursor points to the oldest slot after processing. The two waves
        // at the pickup left opposite ends d and delay-d samples ago.
        auto wave = [&] (std::size_t age) -> const Waves&
        {
            return line[s.start + (s.cursor + s.delay - 1 - age) % s.delay];
        };
        return wave (d).forward + wave (s.delay - d).backward;
    }

    // Approximate Kirchhoff's narrow-boundary-layer loss proportional
    // to sqrt(s) using positive relaxation weights, integrated in log pole
    // frequency. Each stage is a passive shelving lowpass. Each direction
    // has independent state and the same radius and path length.
    struct Wall
    {
        struct Shelf { double pole, mix; };
        std::array<Shelf, 5> shelves {};
        std::array<std::array<double, 5>, 2> memory {};
        double coefficient = 1;
        std::array<double, 2> residual {};
        void reset() noexcept { memory = {}; residual = {}; }

        void prepare (double rate, double length, double radius)
        {
            constexpr double pi = std::numbers::pi;
            const double loss = 1.475 * std::sqrt (1.52e-5) * length / (347.23 * radius);
            double frequency = 30;
            for (auto& shelf : shelves)
            {
                const double omega = 2 * pi * frequency;
                const double weight = loss * std::sqrt (omega) * std::log (6.0) / pi;
                // Bilinear lowpass. The stored state is the integrator memory.
                shelf = { omega / (2 * rate + omega), -std::expm1 (-weight) };
                frequency *= 6;
            }
        }

        double travel (double x, unsigned direction) noexcept
        {
            for (std::size_t i = 0; i < shelves.size(); ++i)
            {
                auto& m = memory[direction][i];
                const auto [pole, mix] = shelves[i];
                const double delta = x - m;
                m += 2 * pole * delta;
                x -= mix * (1 - pole) * delta;
            }
            // First-order allpass gives the remaining delay at DC without
            // adding frequency-dependent attenuation to the feedback loop.
            if (coefficient < 1)
            {
                const double y = coefficient * x + residual[direction];
                residual[direction] = x - coefficient * y;
                return y;
            }
            return x;
        }
    };

    // Normalized flow U = Y * pressure + memory. Apply the bilinear
    // transform to a series inertance for an open chimney, or a sealed
    // volume compliance for a closed pad. Series resistance damps both.
    struct Shunt
    {
        double admittance, pole, previous, memory {};
        int next;
        // Pressure loss at the small speaker key, linearized about the
        // previous flow. Positive resistance dissipates acoustic energy.
        double scale {}, base {}, reactance {}, lastFlow {};
        // Parallel area approximation during key travel. The two passive
        // loads keep independent memories. Only the open area radiates.
        double closedY {}, closedPole {}, closedMemory {}, lift = 1, target = 1;
        void updateResistance() noexcept
        {
            if (scale <= 0) return;
            const double resistance = 0.015 + scale * std::abs (lastFlow);
            admittance = previous = base / (resistance + reactance);
            pole = (reactance - resistance) / (reactance + resistance);
        }
    };

    struct Port
    {
        double position {}, scale {}, pole {}, last {}, filtered {};
        bool axial {};
        double halfRadiusSamples {};
        std::vector<double> signal;
        void reset() noexcept
        {
            last = filtered = 0;
            std::fill (signal.begin(), signal.end(), 0.0);
        }
        void push (double flow, std::size_t index) noexcept
        {
            if (signal.empty()) return;
            filtered += pole * ((flow - last) - filtered);
            last = flow;
            signal[index] = scale * filtered;
        }
    };

    std::vector<Wall> walls;
    std::vector<Shunt> shunts;
    std::vector<Port> ports;
    std::size_t sampleIndex {}, propagationSize {};
    SlideDelay slide;
    bool isLeg (std::size_t index) const noexcept
    {
        return mount.slide >= 0 && (int (index) == mount.slide || int (index) == mount.slide + 2);
    }

    double samplesPerM {}, keyStep {};
    int flickRemaining {};

    void startKeys() noexcept
    {
        if (!mount.movingKeys()) return;
        for (std::size_t i = 0; i < shunts.size(); ++i)
            shunts[i].target = mount.vents[i].opening;
        // Brief left-thumb vent on bassoon attacks. The pad closes at
        // the same finite speed as the other keys after the initial puff.
        flickRemaining = mount.flickVent >= 0 && std::size_t (mount.flickVent) < shunts.size()
                       ? int (0.05 * samplesPerM * 347.23) : 0;
    }

    void prepareAcoustics (double rate, double inletRadius)
    {
        samplesPerM = rate / 347.23;
        keyStep = 1 / (0.006 * rate);
        if (mount.slide >= 0) slide.prepare (mount.rest, samplesPerM);
        walls.resize (sections.size());
        for (std::size_t i = 0; i < sections.size(); ++i)
        {
            const auto& s = sections[i];
            const double fraction = s.span - double (s.delay);
            walls[i].coefficient = fraction < 1e-9 ? 1 : (1 - fraction) / (1 + fraction);
            const double length = s.span / samplesPerM + (isLeg (i) ? mount.extra * .5 : 0);
            walls[i].prepare (rate, length, inletRadius / std::sqrt (s.impedance));
        }
        // Far-field monopole pressure rho * dU/dt / (4 pi r), normalized
        // to the inlet wave impedance. Fixed 40 dB microphone preamp.
        ports.clear();
        propagationSize = std::size_t ((mount.rest + 0.50) * samplesPerM) + 3;
        auto port = [&] (double position, double radius)
        {
            auto& out = ports.emplace_back();
            out.axial = ports.size() == 1;
            out.halfRadiusSamples = std::min (radius * 0.5, 0.25) * samplesPerM;
            out.position = std::clamp (position, 0.0, mount.rest);
            out.scale = mount.microphoneGain * 25 * inletRadius * inletRadius * samplesPerM;
            out.pole = -std::expm1 (-1 / (samplesPerM * radius));
            out.signal.resize (propagationSize);
        };
        const double bellRadius = inletRadius / std::sqrt (sections.back().impedance);
        if (!mount.stopped) port (mount.rest, bellRadius);
        else ports.emplace_back();
        if (mount.embouchure) port (0, inletRadius);
        else ports.emplace_back();
        shunts.clear();
        if (sections.size() < 2) return;
        for (int i = 0; i < mount.ventCount && i < int (mount.vents.size()); ++i)
        {
            const auto& v = mount.vents[std::size_t (i)];
            if (!(v.radius > 0 && v.chimney > 0) || !std::isfinite (v.position)) continue;
            auto* closest = &sections.front();
            const double x = v.position * samplesPerM;
            for (auto& s : sections)
            {
                if (&s == &sections.back()) break;
                if (std::abs (s.endSamples - x)
                    < std::abs (closest->endSamples - x)) closest = &s;
            }
            const bool open = mount.movingKeys() || v.opening > 0;
            const double ratio = inletRadius / v.radius;
            const double z = ratio * ratio / (open && !mount.movingKeys() ? v.opening : 1);
            const double reactance = open ? 2 * samplesPerM * (v.chimney + 1.4 * v.radius)
                                          : 1 / (2 * samplesPerM * v.chimney);
            constexpr double resistance = 0.015;
            const double sign = open ? 1 : -1;
            const double y = 1 / (z * (resistance + reactance));
            shunts.push_back ({ y, sign * (reactance - resistance) / (reactance + resistance),
                                sign * y, 0, closest->firstVent });
            if (mount.movingKeys())
            {
                auto& key = shunts.back();
                const double compliance = 1 / (2 * samplesPerM * v.chimney);
                key.closedY = 1 / (z * (resistance + compliance));
                key.closedPole = (resistance - compliance) / (resistance + compliance);
                key.lift = key.target = v.opening;
            }
            if (mount.registerMask & (1u << i))
            {
                auto& speaker = shunts.back();
                speaker.base = 1 / z;
                speaker.reactance = reactance;
                // 5 kPa reference pressure, estimated discharge coefficient 0.7.
                speaker.scale = 5000 * z / (2 * 1.1769 * 347.23 * 347.23 * 0.7 * 0.7);
            }
            closest->firstVent = int (shunts.size()) - 1;
            if (open) port (v.position, v.radius);
            else ports.emplace_back();
        }
    }

    double waveguideSample (double drive, bool pressureMatrix) noexcept
    {
        // Cache the two arriving waves before overwriting each ring slot.
        const double returning = line[sections.front().cursor].backward;
        double forward = drive + mount.reflection * returning;
        if (mount.acoustic)
        {
            if (mount.slide >= 0) slide.advance (mount.extra * .5 * samplesPerM);
            if (flickRemaining > 0 && --flickRemaining == 0)
                shunts[std::size_t (mount.flickVent)].target = 0;
            if (++sampleIndex == propagationSize) sampleIndex = 0;
            if (mount.embouchure) ports[1].push (returning - forward, sampleIndex);
        }
        for (std::size_t i = 0; i < sections.size(); ++i)
        {
            auto& section = sections[i];
            auto& slot = line[section.start + section.cursor];
            const double x = slot.forward;
            slot.forward = section.gain * (mount.acoustic ? walls[i].travel (forward, 0) : forward);
            if (i + 1 < sections.size())
            {
                const auto& right = sections[i+1];
                const double r = (right.impedance - section.impedance) / (right.impedance + section.impedance);
                const double y = line[right.start + right.cursor].backward;
                const int first = section.firstVent;
                double load = 0, memory = 0;
                for (int j = first; j >= 0;)
                {
                    auto& vent = shunts[std::size_t (j)];
                    vent.updateResistance();
                    if (mount.movingKeys())
                    {
                        vent.lift += std::clamp (vent.target - vent.lift, -keyStep, keyStep);
                        load += std::lerp (vent.closedY, vent.admittance, vent.lift);
                        memory += std::lerp (vent.closedMemory, vent.memory, vent.lift);
                    }
                    else
                    {
                        load += vent.admittance;
                        memory += vent.memory;
                    }
                    j = vent.next;
                }
                double pressure;
                if (pressureMatrix)
                {
                    // Local Q1 pressure-flow matrix. The shunt adds
                    // Uleft - Uright = load * P + memory at equal P.
                    const double leftY = 1 / section.impedance, rightY = 1 / right.impedance;
                    pressure = (2 * (leftY * x + rightY * y) - memory) / (leftY + rightY + load);
                }
                else
                {
                    pressure = x + y + r * (x - y);
                    if (first >= 0)
                    {
                        const double parallel = section.impedance * right.impedance /
                                                (section.impedance + right.impedance);
                        pressure = (pressure - parallel * memory) / (1 + parallel * load);
                    }
                }
                slot.backward = pressure - x;
                forward = pressure - y;
                for (int j = first; j >= 0;)
                {
                    auto& vent = shunts[std::size_t (j)];
                    const double flow = vent.admittance * pressure + vent.memory;
                    vent.lastFlow = flow;
                    vent.memory = vent.pole * flow + vent.previous * pressure;
                    if (mount.movingKeys())
                    {
                        const double closed = vent.closedY * pressure + vent.closedMemory;
                        vent.closedMemory = vent.closedPole * closed - vent.closedY * pressure;
                    }
                    ports[2 + std::size_t (j)].push (flow * vent.lift, sampleIndex);
                    j = vent.next;
                }
            }
            else
            {
                const double y = b[0]*x + filter1;
                filter1 = b[1]*x - a[1]*y + filter2;
                filter2 = b[2]*x - a[2]*y;
                slot.backward = y;
                if (mount.acoustic && !mount.stopped)
                    ports[0].push ((x - y) / section.impedance, sampleIndex);
            }
            section.endPressure = x + slot.backward;
            if (mount.acoustic) slot.backward = walls[i].travel (slot.backward, 1);
            if (isLeg (i))
            {
                const auto channel = unsigned (int (i) - mount.slide);
                slot.forward = slide.pass (slot.forward, channel);
                slot.backward = slide.pass (slot.backward, channel + 1);
            }
            slot.backward *= section.gain;
            if (++section.cursor == section.delay) section.cursor = 0;
        }
        return drive + (1.0 + mount.reflection) * returning;
    }

    struct Tap { std::size_t lag; double numerator, denominator; };
    std::vector<Tap> taps;
    std::vector<double> history, pressureScratch, flowScratch;
    std::size_t head {};
    double matrixReturn {}, stateReturn {};

    void prepareMatrix()
    {
        // Outlet load P/U = Z3 (1+R)/(1-R), with R = b/a.
        auto& p = pressureScratch;
        auto& u = flowScratch;
        p.assign (2 * line.size() + 3, 0.0);
        u.assign (p.size(), 0.0);
        for (std::size_t i = 0; i < 3; ++i)
        {
            p[i] = sections.back().impedance * (a[i] + b[i]);
            u[i] = a[i] - b[i];
        }

        // Multiply [P,U] by each cylinder matrix from outlet to inlet.
        // Dropping a common phase and scale gives diagonal 1+q and
        // off-diagonals Z(1-q), (1-q)/Z, where q is a round-trip delay.
        std::size_t terms = 3;
        for (auto it = sections.rbegin(); it != sections.rend(); ++it)
        {
            const auto lag = 2 * it->delay;
            const double z = it->impedance;
            // Remove the common gain at every stage instead of accumulating
            // a factor near 2^N. Descending order keeps the inputs intact.
            const double scale = 1.0 / (u[0] + p[0]/z);
            for (std::size_t k = terms; k-- > 0;)
            {
                const double pressure = p[k], flow = u[k];
                p[k] = scale * (pressure + z*flow);
                u[k] = scale * (flow + pressure/z);
                p[k+lag] += it->gain * it->gain * scale * (pressure - z*flow);
                u[k+lag] += it->gain * it->gain * scale * (flow - pressure/z);
            }
            terms += lag;
        }

        // At the input, outgoing = drive + R * incoming.
        // Thus drive = ((1-R)P + (1+R)U)/2 in normalized units.
        for (std::size_t k = 0; k < terms; ++k)
            u[k] = std::lerp (p[k], u[k], (1.0 + mount.reflection) * 0.5);

        // Realize P/U directly as a sparse IIR. P[0]/U[0] = Zc1/Zc1 = 1.
        taps.clear();
        taps.reserve (p.size());
        for (std::size_t k = 1; k < p.size(); ++k)
            if (std::abs (p[k]) > 0.0 || std::abs (u[k]) > 0.0)
                taps.push_back ({ k, p[k]/u[0], u[k]/u[0] });
        history.resize (p.size());
    }

    double matrixSample (double drive) noexcept
    {
        const double result = drive + matrixReturn;
        history[head] = drive + stateReturn;
        if (++head == history.size()) head = 0;

        // Cache the strictly causal part for the next exciter solve.
        stateReturn = matrixReturn = 0.0;
        for (const auto& tap : taps)
        {
            const auto index = head >= tap.lag ? head - tap.lag : head + history.size() - tap.lag;
            stateReturn -= tap.denominator * history[index];
            matrixReturn += tap.numerator * history[index];
        }
        matrixReturn += stateReturn;
        return result;
    }
};
