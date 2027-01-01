#pragma once
#include <numbers>
#include "../Instruments/InstrumentPresets.h"

// Private solver geometry. Keep the published reductions in the editor
// and never silently smooth or replace an edited/custom set of cylinders.
namespace AcousticGeometry
{
using Tube = std::vector<Bore::Segment>;

inline bool matchesBody (const Tube& body, int id)
{
    const auto& preset = Instruments::bank[id];
    if (body.size() != preset.sections.size()) return false;
    std::size_t i = 0;
    for (const auto& cylinder : preset.sections)
    {
        const auto length = cylinder.lengthMm - (i == 0 ? preset.inputMm : 0);
        if (std::abs (body[i].length * 1000 - length) > 1e-5 ||
            std::abs (body[i].radius * 2000 - cylinder.diameterMm) > 1e-5) return false;
        ++i;
    }
    return true;
}

// Endpoint quadrature samples the actual inlet and outlet diameters.
// Length, start and end inside diameter in mm.
inline void cone (Tube& tube, double length, double start, double end, int intervals)
{
    const auto dx = length * 0.001 / intervals;
    for (int i = 0; i <= intervals; ++i)
        tube.push_back ({ (i == 0 || i == intervals) ? 0.5 * dx : dx,
                          std::lerp (start, end, double (i) / intervals) * 0.0005 });
}

// Sample a curved radius profile at cell centres. Keep the rim
// radius exact for the radiation filter at the pressure-release end.
inline void flare (Tube& tube, double length, double from, double to, int count, double power)
{
    for (int i = 0; i < count; ++i)
    {
        const double u = (i + .5) / count;
        tube.push_back ({ length / count, std::lerp (from, to, std::pow (u, power)) });
    }
}

inline std::size_t trombone (Tube& body)
{
    Tube result;
    // Rounded bowl, short throat and expanding backbore. Body lengths
    // already exclude the shank insertion from the mouthpipe.
    const auto cup = body[0], throat = body[1], back = body[2];
    result.push_back ({ cup.length / 3, cup.radius });
    result.push_back ({ cup.length / 3, cup.radius * .78 });
    result.push_back ({ cup.length / 3, cup.radius * .48 });
    result.push_back (throat);
    flare (result, back.length, throat.radius, back.radius, 4, 1.);
    result.push_back (body[3]);
    const auto leg = result.size();
    result.insert (result.end(), body.begin() + 4, body.begin() + 9);
    flare (result, body[9].length, body[8].radius, body[9].radius, 24, 1.5);
    flare (result, body[10].length, body[9].radius, body[10].radius, 11, 2.5);
    result.back().radius = body[10].radius;
    body.swap (result);
    return leg;
}

// Returns the index of the movable tube (slide or valve block).
inline std::size_t refine (Tube& body, int id)
{
    Tube result;
    if (ModernSlides::uses (id)) return trombone (body);
    if (ConcertValves::uses (id)) return ConcertValves::refine (body, id);
    switch (id)
    {
        case 2: case 3:
        {
            // Estimated parallel head and foot around the reverse taper.
            const double head = id == 2 ? .195 : .215;
            const double foot = id == 2 ? .085 : .095;
            result.push_back ({ head, body.front().radius });
            cone (result, (body.front().length + body.back().length - head - foot) * 1000,
                  body.front().radius * 2000, body.back().radius * 2000, 8);
            result.push_back ({ foot, body.back().radius });
            break;
        }
        case 40: case 41: case 42:
            ClarinetFamily::refine (result, id);
            break;
        case 46: case 47: case 48:
            ExtendedClarinets::refine (result, id, Instruments::bank[id].sections);
            break;
        case 43:
            DoubleReed::refineContra (result);
            break;
        case 4:
            // Table 3 endpoints, including the abrupt joint at 117.5 mm.
            result.push_back (body.front());
            cone (result, 28.5, 14.8, 14.6, 2);
            cone (result, 35, 15.6, 14.5, 2);
            result.push_back ({.340, .00725});
            cone (result, 33.5, 14.5, 15.1, 2);
            cone (result, 39, 15.1, 16.9, 3);
            cone (result, 13.2, 16.9, 18.4, 1);
            cone (result, 19.8, 18.4, 22.2, 2);
            cone (result, 66, 22.2, 60, 6);
            break;
        case 49: // Straight bass oboe
            result.push_back (body.front());
            cone (result, 28, 2.97, 5, 3);
            cone (result, 146, 5, 7.4, 7);
            cone (result, 428, 7.4, 16.6, 20);
            cone (result, 439, 16.8, 27, 21);
            cone (result, 135, 27, 34, 7);
            cone (result, 74, 34, 56, 5);
            break;
        case 50: // Heckelphone with contracting bulb
            result.push_back (body.front());
            cone (result, 24.5, 3.54, 6.1, 3);
            cone (result, 179, 6.1, 10.4, 9);
            cone (result, 433, 10.4, 23, 21);
            cone (result, 450, 23.2, 37, 22);
            cone (result, 110, 37, 45, 5);
            cone (result, 61, 45, 78, 4);
            cone (result, 51, 78, 36, 4);
            break;
        case 51: case 52: case 53: case 54:
            SpecialistClarinets::refine (result, id);
            break;
        case 16: case 17: case 39: case 55: case 56:
            Saxophones::refine (result, id);
            break;
        case 29:
            result.push_back (body.front());
            cone (result, 27, 2.4, 4.2, 2);
            cone (result, 247.4, 4.2, 10.5, 13);
            cone (result, 283.1, 11.3, 17.1, 15);
            cone (result, 59, 17.7, 38, 4);
            cone (result, 36.1, 38, 18, 3);
            break;
        case 5:
            // Equivalent chamber includes reed compliance. Expand the
            // measured cone into an estimated two-stage bell flare.
            result.push_back (body[0]);
            result.push_back (body[1]);
            cone (result, 590, 9.2, 9.2 + 1180 * std::tan (1.74 * std::numbers::pi / 180), 32);
            cone (result, 50, 45.05, 54, 4);
            cone (result, 27, 54, 90, 3);
            break;
        case 6: // Oboe cone
            result.push_back (body.front());
            cone (result, 46, 2.25, 4.5, 2);
            cone (result, 212, 4.5, 10.3, 11);
            cone (result, 235, 10.5, 17.8, 12);
            cone (result, 63, 18, 22, 3);
            cone (result, 32, 22, 30, 2);
            break;
        case 11: // English horn
            result.push_back (body.front());
            cone (result, 28, 2.5, 3.7, 2);
            cone (result, 75, 3.7, 5.5, 4);
            cone (result, 299, 5.5, 12, 16);
            cone (result, 305, 12.1, 18, 16);
            cone (result, 95, 18.1, 24, 5);
            cone (result, 36, 24, 47, 2);
            cone (result, 32, 47, 23, 2);
            break;
        case 12: // Bassoon
            result.push_back (body.front());
            cone (result, 27, 3.2, 4, 2);
            cone (result, 295, 4, 9.8, 9);
            cone (result, 482, 9.8, 17.5, 15);
            cone (result, 328, 17.1, 19.7, 10);
            cone (result, 45, 19.7, 20, 2);
            cone (result, 325, 20, 24.5, 10);
            cone (result, 612, 24.5, 34.7, 19);
            cone (result, 298, 34, 36.8, 9);
            break;
        case 9: case 10: case 44: case 45:
            cone (result, body.front().length * 1000, body.front().radius * 2000,
                  body.back().radius * 2000, 6);
            result.push_back (body.back());
            break;
        case 7: case 8: return trombone (body);
        case 13: case 14: case 15:
        {
            const auto cup = body[0], throat = body[1];
            // Funnel on the F horn, rounded bowls on trumpet and tuba.
            if (id == 14)
                flare (result, cup.length, cup.radius, throat.radius, 4, 1.);
            else
                for (double scale : { 1., .82, .54 })
                    result.push_back ({ cup.length / 3, cup.radius * scale });
            result.push_back (throat);
            flare (result, body[2].length, throat.radius, body[2].radius, 5, 1.);
            flare (result, body[3].length, body[2].radius, body[3].radius, 12, 1.);
            const auto variable = result.size();
            result.insert (result.end(), body.begin() + 4, body.begin() + 8);
            flare (result, body[8].length, body[7].radius, body[8].radius, 20, 1.);
            flare (result, body[9].length, body[8].radius, body[9].radius, 28, 1.65);
            // Effective open area with a relaxed hand in the horn bell.
            const auto outlet = body[10].radius * (id == 14 ? .80 : 1.);
            flare (result, body[10].length, body[9].radius, outlet, 14, 2.7);
            result.back().radius = outlet;
            body.swap (result);
            return variable;
        }
        default: return 0;
    }
    body.swap (result);
    return 0;
}
}
