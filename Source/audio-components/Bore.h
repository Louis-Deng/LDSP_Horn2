#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

// Cylindrical sections from hw6q1.m and hw6q2.m (Louis Deng, after
// Gary P. Scavone). Drive is inlet volume flow, output is pressure / Zc1.
class Bore
{
public:
    struct Segment { double length, radius; }; // metres, inlet to outlet

    struct Mount
    {
        double reflection = 1.0;
        bool stopped = false;
        double rest {}, sounding {}, loopEnd {}, extra {};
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
        // Allow space for the round-trip polynomial, its two filter states
        // and the independent rounding of three legacy fixture cylinders.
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
            // Round cumulative boundaries so tiny segments collapse, rather
            // than extending the bore. Leave a sample for each endpoint.
            const auto boundary = i + 1 == geometry.size() ? end
                : std::clamp (static_cast<std::size_t> (std::round (position * samplesPerMetre)),
                              std::size_t { 1 }, end - 1);
            const auto delay = fixture
                ? std::max<std::size_t> (1, static_cast<std::size_t> (std::round (geometry[i].length * samplesPerMetre)))
                : boundary - used;
            pending *= gain;
            if (delay == 0) continue;
            const double ratio = geometry.front().radius / geometry[i].radius;
            const double impedance = ratio * ratio;
            if (!(impedance > 0) || !std::isfinite (impedance)) return;
            if (!sections.empty() && std::abs (sections.back().impedance - impedance) <=
                                      std::numeric_limits<double>::epsilon() * impedance)
                sections.back().delay += delay;
            else
                sections.push_back ({ used, delay, impedance });
            sections.back().gain *= pending;
            pending = 1.0;
            used += delay;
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
        prepareMatrix();
        reset();
    }

public:
    void reset() noexcept
    {
        failed = false;
        std::fill (line.begin(), line.end(), Waves {});
        for (auto& section : sections) { section.cursor = 0; section.endPressure = 0; }
        inletPressure = 0;
        filter1 = filter2 = 0.0;
        std::fill (history.begin(), history.end(), 0.0);
        head = 0;
        matrixReturn = stateReturn = 0.0;
    }

    // Inlet pressure / Zc1 = current drive + feedback from prior samples.
    float feedback (bool waveguide) const noexcept
    {
        if (history.empty()) return 0.0f;
        return static_cast<float> (waveguide ? (1.0 + mount.reflection) * line[sections.front().cursor].backward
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
        const double distance = fraction * double (line.size());
        const auto i = static_cast<std::size_t> (distance);
        return std::lerp (pressureAtSample (i), pressureAtSample (i + 1), distance - double (i));
    }

    // Positions refer to the resting body. Folded slide and valve loops add
    // path before downstream taps. Beyond a vent, monitor its radiation
    // with distance rolloff instead of moving the microphone to that hole.
    double pickupAt (double fraction) const noexcept
    {
        if (mount.rest <= 0) return pressureAt (fraction);
        const double x = fraction * mount.rest;
        if (x > mount.sounding)
            return pressureAt (1) / (1 + (x - mount.sounding) / 0.25);
        const double path = x + (x >= mount.loopEnd ? mount.extra : 0);
        return pressureAt (path / (mount.sounding + mount.extra));
    }

    float process (float drive, bool waveguide) noexcept
    {
        if (!healthy()) return 0.0f;
        // Both models follow the same drive even when the selector changes.
        const auto q1 = matrixSample (drive);
        const auto q2 = waveguideSample (drive);
        if (!std::isfinite (matrixReturn) || !std::isfinite (stateReturn)
            || !std::isfinite (feedback (true)) || std::abs (matrixReturn) > 100
            || std::abs (feedback (true)) > 100 || std::abs (q1 - q2) > 0.001)
        {
            reset();
            failed = true;
            return 0;
        }
        inletPressure = waveguide ? q2 : q1;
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

    double waveguideSample (double drive) noexcept
    {
        // Cache the two arriving waves before overwriting each ring slot.
        const double returning = line[sections.front().cursor].backward;
        double forward = drive + mount.reflection * returning;
        for (std::size_t i = 0; i < sections.size(); ++i)
        {
            auto& section = sections[i];
            auto& slot = line[section.start + section.cursor];
            const double x = slot.forward;
            slot.forward = section.gain * forward;
            if (i + 1 < sections.size())
            {
                const auto& right = sections[i+1];
                const double r = (right.impedance - section.impedance) / (right.impedance + section.impedance);
                const double y = line[right.start + right.cursor].backward;
                const double reflection = r * (x - y);
                slot.backward = y + reflection;
                forward = x + reflection;
            }
            else
            {
                const double y = b[0]*x + filter1;
                filter1 = b[1]*x - a[1]*y + filter2;
                filter2 = b[2]*x - a[2]*y;
                slot.backward = y;
            }
            section.endPressure = x + slot.backward;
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
