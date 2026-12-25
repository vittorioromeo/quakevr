// vr_gripfit.cpp -- the grip fit: the prop moved out of the drawn hand once per grab (vr_gripfit.hpp).

#include "vr_grip_measure.hpp"
#include "vr_gripfit.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "host.h"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_grasp.hpp"
#include "vr_handfit.hpp"
#include "vr_handrig.hpp"
#include "vr_held.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::gripfit
{

namespace
{

constexpr int   fingers             = handrig::FingerCount;
constexpr int   samples             = 3; // each finger's curls: open, half, the tightest fist
constexpr float sampleCurl[samples] = {0.f, 2.f, 4.f};
constexpr int   bodyMost            = 40; // the palm, the back of the hand, the wrist
constexpr int   fingerMost          = 4;  // a finger's (the thumb's with its ball)
constexpr int   maxPoints           = bodyMost + fingers * samples * fingerMost;
constexpr int   maxPlanes           = 256;
constexpr int   maxHulls            = 16;
constexpr int   maxDirections       = 5;
constexpr int   mostMeasured        = 2;   // the ways out measured where they lead
constexpr int   drawnMost           = 128; // the drawn vertices the faces are pushed out to, at most
constexpr float drawnReachCm        = 6.f; // a drawn vertex further out of a hull is another part's
constexpr int   palmSkinMost        = 24;  // seat's points: the palm's side
constexpr int   padMost             = 8;   // a finger's
constexpr int   seatCells           = 56;  // seat's height field: cells a side
constexpr float fingerIn  = 0.6f;  // cm an open finger may be in the thing laid on the palm (it lies back a little)
constexpr float turnCost  = 0.02f; // against each degree it is turned
constexpr float fingerOn  = 0.8f;  // for each finger that can close on it (3 for the whole palm on it)
constexpr float goodSeat  = 6.f;   // of the 7 there is at most: not turned to look for better
constexpr float thumbIn   = 2.5f;  // the thumb (it lies back beside the palm: vr_grasp.cpp laidTurns)
constexpr float backCost  = 1.5f;  // seat's: against each cm the thing is off the palm for a finger
constexpr float otherCost = 1.f;   // seat's: against each cm another part of a limb is in the hand
constexpr float backMost  = 1.25f; // cm it is off the palm for a finger at most (deeper in it, the finger stays in it)
constexpr float none      = handfit::none;

// The rig's points (its vertices' indices), chosen once per rig: the palm joint's, and each finger's.
struct RigPoints
{
    bool            made{false};
    unsigned        generation{0};
    za::Vector<int> body;
    za::Vector<int> finger[fingers];
    za::Vector<int> palmSkin;      // seat's: the palm's side, short of the wrist
    za::Vector<int> pads[fingers]; // and each finger's
    float           length{0.f};   // the hand's length (rig units, along +x)
};

// seat-shared: chosen once per rig model (a cache)
RigPoints rigPoints;

// The hand's rig frame, kept every frame (setHandRig).
struct HandRig
{
    glm::mat4     rigToHand{1.f};
    handrig::Pose pose;
};

// What a fit works on (filled at each grab; kept for vr_grip_fit_last's bench): the hand's points in the prop's frame,
// w how deep each may press in (handfit's probes: group 0 the palm's, group 1 + f finger f's at each curl, from
// groups[1 + f].first + s * groups[1 + f].count) and the shape's faces.
struct Inputs
{
    za::Array<glm::vec4, maxPoints>        points{};
    int                                    count{0};
    za::Array<handfit::Group, 1 + fingers> groups{};
    za::Array<glm::vec4, maxPlanes>        planes{};
    za::Array<int, maxHulls>               hullEnds{};
    int                                    hulls{0};
    float                                  cap{0.f};

    [[nodiscard]] handfit::Shape shape() const
    {
        return handfit::Shape::ofHulls(planes.data(), hullEnds.data(), hulls);
    }
    [[nodiscard]] const handfit::Group& body() const
    {
        return groups[0];
    }
};

// seat-shared: the last fit run, by any player (vr_grip_fit_last's bench)
Inputs inputs;
// seat-shared: the last fit run, by any player (vr_grip_fit_last's bench)
Result lastResult;

// vr_grip_fit_drawn's: the drawn hand's points and parts, the prop's drawn vertices, its shape (no allocation after the
// first); and the fit's drawn vertices when it reads them itself.
struct Scratch
{
    za::Vector<glm::vec3> prop;
    za::Vector<glm::vec3> fitProp;
    Inputs                shape;
    float                 others[seatCells][seatCells];  // the same of a limb's other parts
    float                 heights[seatCells][seatCells]; // seat's: how far off the palm's plane the surface is
    float                 ends[seatCells][seatCells];    // and where what of it is behind the hand ends
};
// seat-shared: scratch, used within one call
Scratch gripfitScratch;

// The `most` of `from` (vertex indices) spread over them: each the furthest from those chosen before, from the one
// furthest from their middle (once per rig).
void farthest(const za::Vector<int>& from, int most, za::Vector<int>& out)
{
    out.clear();
    const za::Vector<handrig::Vertex>& vs = handrig::rig().vertices;
    if (from.empty())
    {
        return;
    }
    glm::vec3 mid{0.f};
    for (const int i : from)
    {
        mid += vs[static_cast<za::SizeT>(i)].pos;
    }
    mid /= static_cast<float>(from.size());
    za::Vector<float> dist; // (squared: from the middle, then from the nearest chosen)
    for (const int i : from)
    {
        const glm::vec3 d = vs[static_cast<za::SizeT>(i)].pos - mid;
        dist.pushBack(glm::dot(d, d));
    }
    for (int n = 0; n < most && n < static_cast<int>(from.size()); n++)
    {
        za::SizeT pick = 0;
        for (za::SizeT k = 1; k < dist.size(); k++)
        {
            pick = dist[k] > dist[pick] ? k : pick;
        }
        if (n > 0 && dist[pick] <= 0.f)
        {
            break; // (every vertex already chosen)
        }
        const glm::vec3 c = vs[static_cast<za::SizeT>(from[pick])].pos;
        out.pushBack(from[pick]);
        for (za::SizeT k = 0; k < dist.size(); k++)
        {
            const glm::vec3 d = vs[static_cast<za::SizeT>(from[k])].pos - c;
            dist[k]           = n == 0 ? glm::dot(d, d) : za::fmin(dist[k], glm::dot(d, d));
        }
    }
}

const RigPoints& rigPointsNow()
{
    RigPoints& r = rigPoints;
    if (r.made && r.generation == handrig::generation())
    {
        return r;
    }
    r.made                  = true;
    r.generation            = handrig::generation();
    const handrig::Rig& rig = handrig::rig();
    za::Vector<int>     groups[1 + fingers];
    float               lo = none, hi = -none;
    for (za::SizeT i = 0; i < rig.vertices.size(); i++)
    {
        const handrig::Vertex& v    = rig.vertices[i];
        int                    best = 0;
        for (int k = 1; k < v.count && k < 4; k++)
        {
            best = v.weight[k] > v.weight[best] ? k : best;
        }
        const int  joint = v.joint[best];
        const bool palm  = joint < 0 || joint >= handrig::data::numJoints ||
                           handrig::data::joints[joint].kind == handrig::data::PalmJoint;
        const int finger = palm ? -1 : za::clamp(static_cast<int>(handrig::data::joints[joint].finger), 0, fingers - 1);
        groups[palm ? 0 : 1 + finger].pushBack(static_cast<int>(i));
        lo = za::fmin(lo, v.pos.x);
        hi = za::fmax(hi, v.pos.x);
    }
    r.length = hi > lo ? hi - lo : 0.f;
    farthest(groups[0], bodyMost, r.body);
    for (int f = 0; f < fingers; f++)
    {
        farthest(groups[1 + f], fingerMost, r.finger[f]);
    }
    // seat's: the vertices on the palm's side (+y) of each part's middle; of the palm's, the wrist's third left out.
    for (int g = 0; g <= fingers; g++)
    {
        float x0 = none, x1 = -none, mid = 0.f;
        for (const int i : groups[g])
        {
            const glm::vec3& p = rig.vertices[static_cast<za::SizeT>(i)].pos;
            x0                 = za::fmin(x0, p.x);
            x1                 = za::fmax(x1, p.x);
            mid += p.y / static_cast<float>(groups[g].size());
        }
        const float     from = g == 0 ? x0 + (x1 - x0) * 0.33f : x0;
        za::Vector<int> side;
        for (const int i : groups[g])
        {
            const glm::vec3& p = rig.vertices[static_cast<za::SizeT>(i)].pos;
            if (p.y > mid && p.x >= from)
            {
                side.pushBack(i);
            }
        }
        farthest(side, g == 0 ? palmSkinMost : padMost, g == 0 ? r.palmSkin : r.pads[g - 1]);
    }
    return r;
}

[[nodiscard]] glm::vec3 blend(const handrig::Posed& posed, const handrig::Vertex& v)
{
    glm::vec3 out{0.f};
    for (int i = 0; i < v.count && i < 4; i++)
    {
        out += v.weight[i] * posed.joint[v.joint[i]](v.pos);
    }
    return v.count == 1 ? posed.joint[v.joint[0]](v.pos) : out;
}

struct Overlap
{
    float body{0.f}, fingers{0.f}, deepest{0.f}; // units

    [[nodiscard]] float total() const
    {
        return body + fingers;
    }
};

// A point of the hand moved by `d`: how far it is in the shape past its allowance (handfit::sunk).
[[nodiscard]] float sunk(const handfit::Shape& shape, const glm::vec4& p, const glm::vec3& d, int* face = nullptr)
{
    return handfit::sunk(shape, glm::vec3{p} + d, p.w, face);
}

// The hand moved by `d`: the overlap (each finger at its least sunk curl). `weights`, if given: each face's share of
// the way out (the sunk points' nearest faces, by how deep).
Overlap overlap(const Inputs& in, const glm::vec3& d, float* weights)
{
    const handfit::Shape shape = in.shape();
    Overlap              o;
    for (int i = 0; i < in.body().count; i++)
    {
        int         face = -1;
        const float x    = sunk(shape, in.points[in.body().first + i], d, weights ? &face : nullptr);
        o.body += x;
        o.deepest = za::fmax(o.deepest, x);
        if (weights && face >= 0 && x > 0.f)
        {
            weights[face] += x;
        }
    }
    for (int f = 0; f < fingers; f++)
    {
        const handfit::Group& g    = in.groups[1 + f];
        float                 best = none, bestDeepest = 0.f;
        int                   bestSample = 0;
        for (int s = 0; s < samples && best > 0.f; s++)
        {
            const int first = g.first + s * g.count;
            float     sum = 0.f, deepest = 0.f;
            for (int k = 0; k < g.count && sum < best; k++)
            {
                const float x = sunk(shape, in.points[first + k], d);
                sum += x;
                deepest = za::fmax(deepest, x);
            }
            if (sum < best)
            {
                best        = sum;
                bestDeepest = deepest;
                bestSample  = s;
            }
        }
        if (best >= none || g.count == 0)
        {
            continue;
        }
        o.fingers += best;
        o.deepest = za::fmax(o.deepest, bestDeepest);
        if (weights && best > 0.f)
        {
            const int first = g.first + bestSample * g.count;
            for (int k = 0; k < g.count; k++)
            {
                int         face = -1;
                const float x    = sunk(shape, in.points[first + k], d, &face);
                if (face >= 0 && x > 0.f)
                {
                    weights[face] += x;
                }
            }
        }
    }
    return o;
}

// The fit itself on `in`: the hand's move (the prop's frame), the overlap before and after, the ways tried and measured.
glm::vec3 run(const Inputs& in, Overlap& before, Overlap& after, int& directions, int& measured)
{
    za::Array<float, maxPlanes> weights{};
    const int                   planes = in.hulls > 0 ? in.hullEnds[in.hulls - 1] : 0;
    before                             = overlap(in, glm::vec3{0.f}, weights.data());
    after                              = before;
    directions = measured = 0;
    if (before.total() <= 0.f || in.cap <= 0.f)
    {
        return glm::vec3{0.f};
    }

    // The ways out: the depth-weighted sum of the sunk points' nearest faces, the most weighted of them, their first
    // two's middle.
    za::Array<glm::vec3, maxDirections> dirs{};
    int                                 n   = 0;
    const auto                          add = [&](const glm::vec3& v)
    {
        const float l = glm::length(v);
        if (l < 1e-4f || n >= maxDirections)
        {
            return;
        }
        const glm::vec3 e = v / l;
        for (int i = 0; i < n; i++)
        {
            if (glm::dot(dirs[i], e) > 0.995f)
            {
                return;
            }
        }
        dirs[n++] = e;
    };
    glm::vec3 sum{0.f};
    for (int j = 0; j < planes; j++)
    {
        sum += glm::vec3{in.planes[j]} * weights[j];
    }
    add(sum);
    int top[maxDirections - 2]{};
    int tops = 0;
    for (; tops < maxDirections - 2; tops++)
    {
        int best = -1;
        for (int j = 0; j < planes; j++)
        {
            bool taken = false;
            for (int i = 0; i < tops; i++)
            {
                taken = taken || top[i] == j;
            }
            best = !taken && weights[j] > 0.f && (best < 0 || weights[j] > weights[best]) ? j : best;
        }
        if (best < 0)
        {
            break;
        }
        top[tops] = best;
        add(glm::vec3{in.planes[best]});
    }
    if (tops >= 2)
    {
        add(glm::vec3{in.planes[top[0]]} + glm::vec3{in.planes[top[1]]});
    }
    directions = n;

    // How far each must go; measured in that order (the least move first), at most vr_grip_fit_reach: the first that
    // clears is kept, else the one in least.
    za::Array<float, maxDirections> t{};
    za::Array<int, maxDirections>   order{};
    for (int i = 0; i < n; i++)
    {
        t[i] = handfit::slide(in.shape(), handfit::Probes{in.points.data(), in.groups.data(), 1 + fingers}, dirs[i], 0.f)
                   .t;
        int k = i;
        for (; k > 0 && t[order[k - 1]] > t[i]; k--)
        {
            order[k] = order[k - 1];
        }
        order[k] = i;
    }
    glm::vec3 move{0.f};
    for (int m = 0; m < n && m < mostMeasured; m++)
    {
        const int       i = order[m];
        const glm::vec3 d = dirs[i] * za::fmin(t[i] + 0.01f, in.cap);
        const Overlap   o = overlap(in, d, nullptr);
        measured++;
        if (o.total() < after.total() - 1e-4f)
        {
            after = o;
            move  = d;
        }
        if (o.total() <= 0.f)
        {
            break;
        }
    }
    return move;
}

// The prop's shape into `in`: its hulls' faces (or its drawn box), each pushed out to the drawn vertices `drawn` (its
// frame) where they stand out of it (a vertex within drawnReachCm of the hull); the most a face moved (units). False: none.
bool makeShape(int num, const glm::vec3& lo, const glm::vec3& hi, const za::Vector<glm::vec3>* drawn, Inputs& in, bool& hull, float& grown)
{
    grown      = 0.f;
    int planes = box3d::hullPlanes(num, in.planes.data(), maxPlanes, in.hullEnds.data(), maxHulls, in.hulls);
    hull       = planes > 0;
    if (!hull)
    {
        if (glm::any(glm::greaterThanEqual(lo, hi)))
        {
            return false;
        }
        for (int a = 0; a < 3; a++)
        {
            glm::vec3 nrm{0.f};
            nrm[a]               = 1.f;
            in.planes[2 * a]     = glm::vec4{nrm, hi[a]};
            in.planes[2 * a + 1] = glm::vec4{-nrm, -lo[a]};
        }
        planes         = 6;
        in.hulls       = 1;
        in.hullEnds[0] = 6;
    }
    if (!drawn || drawn->empty())
    {
        return true;
    }
    const float     margin = drawnReachCm * 0.01f * units::metresToUnits();
    const za::SizeT count  = drawn->size();
    const za::SizeT stride = za::max(static_cast<za::SizeT>(1), (count + drawnMost - 1) / drawnMost);
    if (in.hulls == 1)
    {
        // One hull (most props): each face out to the drawn model's furthest point along it (no further than the margin).
        for (int j = 0; j < planes; j++)
        {
            glm::vec4& pl   = in.planes[j];
            float      most = pl.w;
            for (za::SizeT i = 0; i < count; i += stride)
            {
                const glm::vec3& v = (*drawn)[i];
                most               = za::fmax(most, pl.x * v.x + pl.y * v.y + pl.z * v.z);
            }
            most  = za::fmin(most, pl.w + margin);
            grown = za::fmax(grown, most - pl.w);
            pl.w  = most;
        }
        return true;
    }
    for (za::SizeT i = 0; i < count; i += stride)
    {
        const glm::vec3& v     = (*drawn)[i];
        int              begin = 0;
        for (int k = 0; k < in.hulls; k++)
        {
            const int end = in.hullEnds[k];
            float     out = -none;
            for (int j = begin; j < end; j++)
            {
                const glm::vec4& pl = in.planes[j];
                out                 = za::fmax(out, pl.x * v.x + pl.y * v.y + pl.z * v.z - pl.w);
            }
            if (out > 0.f && out <= margin)
            {
                for (int j = begin; j < end; j++)
                {
                    glm::vec4&  pl = in.planes[j];
                    const float s  = pl.x * v.x + pl.y * v.y + pl.z * v.z;
                    if (s > pl.w)
                    {
                        grown = za::fmax(grown, s - pl.w);
                        pl.w  = s;
                    }
                }
            }
            begin = end;
        }
    }
    return true;
}

} // namespace

int rigPointCount()
{
    return static_cast<int>(rigPointsNow().body.size());
}

namespace
{

// The open hand's skin as seat takes it, in the palm's frame (y the way it faces, x along the hand): the palm's side,
// the fingers' pads; the box round it.
struct OpenSkin
{
    za::Array<glm::vec3, palmSkinMost>      palm{};
    za::Array<glm::vec3, fingers * padMost> pad{};
    int                                     padEnd[fingers]{};
    int                                     palms{0}, pads{0};
    float                                   front{0.f}; // the palm's skin furthest out
    glm::vec3                               lo{none}, hi{-none};

    void grow(const glm::vec3& q)
    {
        lo = glm::min(lo, q);
        hi = glm::max(hi, q);
    }
};

// The best place found for a thing turned one way: what to move it by (the palm's frame), and how good that is.
struct Laid
{
    float     value{-none};
    glm::vec3 move{0.f};
    int       places{0};
    glm::vec2 flat{0.f}; // the turn (degrees, about x and z) that would lay its side over the hand flat on it
};

// seat's, for the thing's triangles turned by `turn` and moved by `at` into the palm's frame; `outward`: 1 if they wind
// outwards, else -1; `across`: how far across the palm it may go (units).
Laid layOn(const OpenSkin&              skin,
           const za::Vector<glm::vec3>& drawn,
           int                          own,
           const glm::mat3&             turn,
           const glm::vec3&             at,
           float                        outward,
           float                        across,
           float                        cm)
{
    // The thing's surface facing the palm, as heights over cells of the palm's plane: the nearest to the hand, but what
    // ends behind the hand's back (its far side is there: another part of it, past the hand). First where that is, then
    // the surface. (Which side of a triangle is out: `outward`.)
    const float reach  = vr_grip_seat_reach.value * cm;
    const float behind = skin.front - 1.5f * cm;
    glm::vec3   lo = skin.lo, hi = skin.hi;
    lo -= glm::vec3{across};
    hi += glm::vec3{across};
    const float cell    = za::fmax(hi.x - lo.x, hi.z - lo.z) / static_cast<float>(seatCells);
    auto&       heights = gripfitScratch.heights;
    auto&       others  = gripfitScratch.others;
    auto&       ends    = gripfitScratch.ends;
    for (int cx = 0; cx < seatCells; cx++)
    {
        for (int cz = 0; cz < seatCells; cz++)
        {
            heights[cx][cz] = none;
            others[cx][cz]  = none;
            ends[cx][cz]    = -none;
        }
    }
    const auto cellOf = [&](float v, float from) { return static_cast<int>(za::floor((v - from) / cell)); };
    for (const bool far : {true, false})
    {
        const auto put = [&](int cx, int cz, float h, bool held)
        {
            if (cx < 0 || cz < 0 || cx >= seatCells || cz >= seatCells)
            {
                return;
            }
            if (far)
            {
                ends[cx][cz] = h < behind ? za::fmax(ends[cx][cz], h) : ends[cx][cz];
            }
            else if (auto& heights = held ? gripfitScratch.heights : gripfitScratch.others;
                     h > ends[cx][cz] && h < heights[cx][cz])
            {
                heights[cx][cz] = h;
            }
        };
        for (za::SizeT i = 0; i + 2 < drawn.size(); i += 3)
        {
            const bool      held = own <= 0 || i < static_cast<za::SizeT>(own);
            const glm::vec3 a = turn * drawn[i] + at, b = turn * drawn[i + 1] + at, c = turn * drawn[i + 2] + at;
            const glm::vec3 tlo = glm::min(a, glm::min(b, c)), thi = glm::max(a, glm::max(b, c));
            if (thi.x < lo.x || tlo.x > hi.x || thi.z < lo.z || tlo.z > hi.z)
            {
                continue;
            }
            const float area = (b.z - a.z) * (c.x - a.x) - (b.x - a.x) * (c.z - a.z); // (the normal's y)
            if (za::fabs(area) < 1e-6f || (area * outward > 0.f) != far)
            {
                continue; // edge on, or the other pass's
            }
            for (const glm::vec3& v : {a, b, c}) // (a triangle smaller than a cell)
            {
                put(cellOf(v.x, lo.x), cellOf(v.z, lo.z), v.y, held);
            }
            const int x0 = za::max(cellOf(tlo.x, lo.x), 0), x1 = za::min(cellOf(thi.x, lo.x), seatCells - 1);
            const int z0 = za::max(cellOf(tlo.z, lo.z), 0), z1 = za::min(cellOf(thi.z, lo.z), seatCells - 1);
            for (int cx = x0; cx <= x1; cx++)
            {
                const float px = lo.x + (static_cast<float>(cx) + 0.5f) * cell;
                for (int cz = z0; cz <= z1; cz++)
                {
                    const float pz = lo.z + (static_cast<float>(cz) + 0.5f) * cell;
                    const float u  = ((b.z - pz) * (c.x - px) - (b.x - px) * (c.z - pz)) / area;
                    const float v  = ((c.z - pz) * (a.x - px) - (c.x - px) * (a.z - pz)) / area;
                    if (u >= 0.f && v >= 0.f && u + v <= 1.f)
                    {
                        put(cx, cz, a.y * u + b.y * v + c.y * (1.f - u - v), held);
                    }
                }
            }
        }
    }

    // The hand tried across it every 1.5 cm: laid on the palm there, but no deeper in a finger than that can open away
    // from; how much of the palm it is under, which fingers can close on it; against how far it goes and what is left
    // between it and the palm.
    const auto heightAt = [&](const auto& of, const glm::vec3& q, float dx, float dz)
    {
        const int   cx = cellOf(q.x + dx, lo.x), cz = cellOf(q.z + dz, lo.z);
        const float h = cx >= 0 && cz >= 0 && cx < seatCells && cz < seatCells ? of[cx][cz] : none;
        return h < none ? h - q.y : none;
    };
    const auto  over       = [&](const glm::vec3& q, float dx, float dz) { return heightAt(heights, q, dx, dz); };
    const auto  overOthers = [&](const glm::vec3& q, float dx, float dz) { return heightAt(others, q, dx, dz); };
    const float allowed    = za::fmax(vr_grip_fit_palm_depth.value, 0.f) * cm;
    const float step       = 1.5f * cm;
    const int   steps      = static_cast<int>(across / step);
    Laid        out;
    for (int ix = -steps; ix <= steps; ix++)
    {
        for (int iz = -steps; iz <= steps; iz++)
        {
            const float dx = static_cast<float>(ix) * step, dz = static_cast<float>(iz) * step;
            const float aside = za::sqrt(dx * dx + dz * dz);
            if (aside > across + 1e-3f)
            {
                continue;
            }
            float                          near = none;
            za::Array<float, palmSkinMost> gap{};
            for (int i = 0; i < skin.palms; i++)
            {
                gap[i] = over(skin.palm[i], dx, dz);
                near   = za::fmin(near, gap[i]);
            }
            if (near >= none || za::fabs(near) > reach)
            {
                continue;
            }
            out.places++;
            int under = 0;
            for (int i = 0; i < skin.palms; i++)
            {
                under += gap[i] < near + cm ? 1 : 0;
            }
            if (under == 0)
            {
                continue; // on another part of a limb
            }
            float value = 3.f * za::fmin(1.f, static_cast<float>(under) / (0.4f * static_cast<float>(skin.palms))) -
                          0.35f * aside / cm - 0.15f * za::fabs(near) / cm;
            float back  = 0.f;
            for (int f = 0, i = 0; f < fingers; f++)
            {
                float least = none;
                bool  on    = false;
                for (; i < skin.padEnd[f]; i++)
                {
                    const float g = over(skin.pad[i], dx, dz) - near;
                    on            = on || (g > -0.5f * cm && g < 4.f * cm);
                    least         = za::fmin(least, g);
                }
                value += on ? fingerOn : 0.f;
                back = za::fmax(back, -least - (f == handrig::Thumb ? thumbIn : fingerIn) * cm);
            }
            value -= backCost * back / cm;
            if (own > 0)
            {
                // (what of its other parts is in the hand there: they give way, but not where they are joined)
                float in = 0.f;
                for (int i = 0; i < skin.palms + skin.pads; i++)
                {
                    in = za::fmax(in,
                                  near - back -
                                      overOthers(i < skin.palms ? skin.palm[i] : skin.pad[i - skin.palms], dx, dz));
                }
                value -= otherCost * za::fmax(in / cm - fingerIn, 0.f);
            }
            if (value > out.value)
            {
                out.value = value;
                out.move  = glm::vec3{-dx, -(near + allowed - za::fmin(back, backMost * cm)), -dz};
            }
        }
    }
    if (out.places == 0)
    {
        return out;
    }

    // The plane nearest its heights over the hand there (those within 4 cm of the nearest), by least squares.
    glm::vec2  mean{0.f}, xh{0.f};
    float      h = 0.f, xx = 0.f, xz = 0.f, zz = 0.f, count = 0.f, nearest = none;
    const auto each = [&](const auto& f)
    {
        for (int i = 0; i < skin.palms + skin.pads; i++)
        {
            const glm::vec3& q = i < skin.palms ? skin.palm[i] : skin.pad[i - skin.palms];
            const float      g = over(q, -out.move.x, -out.move.z);
            if (g < none)
            {
                f(glm::vec2{q.x, q.z}, g + q.y);
            }
        }
    };
    each([&](const glm::vec2&, float y) { nearest = za::fmin(nearest, y); });
    const float most = nearest + 4.f * cm;
    each([&](const glm::vec2& p, float y)
    {
        if (y < most)
        {
            mean += p;
            h += y;
            count += 1.f;
        }
    });
    if (count < 3.f)
    {
        return out;
    }
    mean /= count;
    h /= count;
    each([&](const glm::vec2& p, float y)
    {
        if (y < most)
        {
            const glm::vec2 d = p - mean;
            xx += d.x * d.x;
            xz += d.x * d.y;
            zz += d.y * d.y;
            xh += d * (y - h);
        }
    });
    const float det = xx * zz - xz * xz;
    if (det > 1e-3f * xx * zz)
    {
        const glm::vec2 slope{(xh.x * zz - xh.y * xz) / det, (xh.y * xx - xh.x * xz) / det};
        const float     steep = glm::length(slope);
        if (steep > 1e-4f)
        {
            out.flat = glm::vec2{slope.y, -slope.x} * (glm::degrees(za::atan2(steep, 1.f)) / steep);
        }
    }
    return out;
}

} // namespace

bool handPoints(int player, int hand, float curl, za::Vector<glm::vec3> (&out)[1 + rigFingers])
{
    const PlayerRig  p = player >= 1 && player <= svs.maxclients ? playerRig(player - 1, hand) : PlayerRig{};
    const RigPoints& r = rigPointsNow();
    if (!p.valid || r.body.empty())
    {
        return false;
    }
    handrig::Pose pose;
    for (int f = 0; f < rigFingers; f++)
    {
        pose.shift[f] = p.shift[f];
        for (float& c : pose.curl[f])
        {
            c = curl;
        }
    }
    pose.metacarpal = glm::quat{1.f, 0.f, 0.f, 0.f};
    handrig::Posed posed;
    handrig::pose(pose, posed);
    for (int g = 0; g <= rigFingers; g++)
    {
        out[g].clear();
        for (const int i : g == 0 ? r.body : r.finger[g - 1])
        {
            const glm::vec3 at = blend(posed, handrig::rig().vertices[static_cast<za::SizeT>(i)]);
            out[g].pushBack(glm::vec3{p.rigToHand * glm::vec4{at, 1.f}});
        }
    }
    return true;
}

bool palmLaid(const grasp::Shape& shape, const glm::mat4& inRig, float cm)
{
    if (!vr_grip_fit.value || vr_grip_seat_reach.value <= 0.f)
    {
        return false;
    }
    constexpr float            in = 0.6f, off = backMost + 0.35f; // cm (its points are sparse)
    const RigPoints&           r = rigPointsNow();
    const grasp::DistanceQuery query{shape, inRig};
    float                      least = none;
    int                        on = 0, deep = 0;
    for (const int i : r.palmSkin)
    {
        float     d;
        glm::vec3 at, n;
        if (query.sample(handrig::rig().vertices[static_cast<za::SizeT>(i)].pos, (off + 0.1f) * cm, d, at, n))
        {
            least = za::fmin(least, d / cm);
            on += d > -in * cm && d < off * cm ? 1 : 0;
            deep += d <= -in * cm ? 1 : 0;
        }
    }
    // (a few points deep in it are its hollow or open side's, where inside and outside are told apart wrongly: an armour
    // plate, a limb's torn end. A thing not laid on the palm has most of the palm in it, or none of the palm near)
    const bool laid = on > 0 && deep <= on;
    if (vr_debug_carry.value)
    {
        Con_Printf("gripseat: client: %s, %d of the palm's points on it, %d deep, the nearest %.2f cm\n",
                   laid ? "laid" : "not laid",
                   on,
                   deep,
                   least);
    }
    return laid;
}

bool seat(int                          hand,
          int                          player,
          const glm::vec3&             palmNormal,
          const za::Vector<glm::vec3>& drawn,
          int                          own,
          float                        acrossMost,
          float                        turnMost,
          glm::mat3&                   rot,
          glm::vec3&                   pos,
          float*                       how)
{
    if (!vr_grip_fit.value || vr_grip_seat_reach.value <= 0.f || (hand != 0 && hand != 1) || player < 1 ||
        player > svs.maxclients || drawn.size() < 3)
    {
        return false;
    }
    const PlayerRig  p = playerRig(player - 1, hand);
    const RigPoints& r = rigPointsNow();
    if (!p.valid || r.palmSkin.empty())
    {
        return false;
    }
    const za::I64 t0 = za::Clock::nowNanoseconds();
    const float   cm = 0.01f * units::metresToUnits();

    // The palm's frame: y the way it faces, x along the hand.
    const glm::vec3 y      = glm::normalize(palmNormal);
    const glm::vec3 x      = glm::normalize(glm::vec3{1.f, 0.f, 0.f} - y * y.x);
    const glm::mat3 toPalm = glm::transpose(glm::mat3{x, y, glm::cross(x, y)});

    // The open hand's skin there: the palm's side, the fingers' pads.
    handrig::Pose open;
    for (int f = 0; f < rigFingers; f++)
    {
        open.shift[f] = p.shift[f];
        for (float& c : open.curl[f])
        {
            c = 0.f;
        }
    }
    open.metacarpal = glm::quat{1.f, 0.f, 0.f, 0.f};
    handrig::Posed posed;
    handrig::pose(open, posed);
    const za::Vector<handrig::Vertex>& vs   = handrig::rig().vertices;
    const auto                         skin = [&](int i)
    { return toPalm * glm::vec3{p.rigToHand * glm::vec4{blend(posed, vs[static_cast<za::SizeT>(i)]), 1.f}}; };
    OpenSkin laySkin;
    for (const int i : r.palmSkin)
    {
        laySkin.grow(laySkin.palm[laySkin.palms++] = skin(i));
    }
    laySkin.front = laySkin.hi.y;
    for (int f = 0; f < fingers; f++)
    {
        for (const int i : r.pads[f])
        {
            laySkin.grow(laySkin.pad[laySkin.pads++] = skin(i));
        }
        laySkin.padEnd[f] = laySkin.pads;
    }

    // As it is, then turned about the palm's middle to lay its side there flat on the hand, then a little one way and
    // the other round the better.
    constexpr float outward = -1.f; // (every model's triangles turn so, seen from outside; a part's open mesh too)
    const glm::mat3 turn    = toPalm * rot;
    const glm::vec3 at      = toPalm * pos;
    glm::vec3       middle{0.f};
    for (int i = 0; i < laySkin.palms; i++)
    {
        middle += laySkin.palm[i] / static_cast<float>(laySkin.palms);
    }
    const float across = za::fmin(vr_grip_seat_reach.value, acrossMost) * cm;
    const auto  tilted = [](const glm::vec2& tilt)
    {
        const float angle = glm::length(tilt);
        return angle > 0.f ? glm::mat3_cast(glm::angleAxis(glm::radians(angle), glm::vec3{tilt.x, 0.f, tilt.y} / angle))
                           : glm::mat3{1.f};
    };
    Laid       best;
    glm::vec2  tilt{0.f};
    const auto consider = [&](const glm::vec2& t)
    {
        const glm::mat3 by = tilted(t);
        Laid            l  = layOn(laySkin, drawn, own, by * turn, middle + by * (at - middle), outward, across, cm);
        l.places += best.places;
        l.value -= turnCost * glm::length(t);
        if (l.value > best.value)
        {
            best = l;
            tilt = t;
        }
        best.places = l.places;
    };
    consider(tilt);
    if (own > 0 && best.value <= -none)
    {
        own = 0; // (its held part is under another there: laid on that one)
        consider(tilt);
    }
    for (int i = 0; i < 2 && turnMost > 0.f && best.places > 0 && best.value < goodSeat; i++)
    {
        const glm::vec2 t      = tilt + best.flat;
        const float     degree = glm::length(t);
        if (glm::length(best.flat) < 3.f)
        {
            break;
        }
        consider(degree > turnMost ? t * (turnMost / degree) : t);
    }
    if (turnMost > 0.f && best.value < goodSeat)
    {
        const glm::vec2 from = tilt;
        const float     step = turnMost * 0.4f;
        for (const glm::vec2 way : {glm::vec2{1.f, 0.f}, glm::vec2{-1.f, 0.f}, glm::vec2{0.f, 1.f}, glm::vec2{0.f, -1.f}})
        {
            const glm::vec2 t = from + way * step;
            if (glm::length(t) <= turnMost * 1.01f)
            {
                consider(t);
            }
        }
    }
    const bool found = best.value > -none;
    if (how)
    {
        *how = best.value;
    }
    if (found)
    {
        const glm::mat3 by   = tilted(tilt);
        const glm::mat3 back = glm::transpose(toPalm);
        rot                  = back * by * turn;
        pos                  = back * (middle + by * (at - middle) + best.move);
    }
    if (developer.value || vr_debug_carry.value)
    {
        Con_Printf(
            "gripseat: %s hand: %d places, value %.2f, moved %.2f cm (towards the palm %.2f), turned %.0f degrees, "
            "%d triangles, %.1f us\n",
            hand ? "main" : "off",
            best.places,
            found ? best.value : 0.f,
            glm::length(best.move) / cm,
            -best.move.y / cm,
            glm::length(tilt),
            static_cast<int>(drawn.size() / 3),
            static_cast<double>(za::Clock::nowNanoseconds() - t0) / 1000.0);
    }
    return found;
}

bool fit(int                          num,
         int                          hand,
         int                          player,
         bool                         twoHand,
         const glm::mat3&             handToProp,
         const glm::vec3&             handInProp,
         const glm::vec3&             lo,
         const glm::vec3&             hi,
         const za::Vector<glm::vec3>* drawn,
         glm::vec3&                   move)
{
    move = glm::vec3{0.f};
    if (!vr_grip_fit.value || (hand != 0 && hand != 1))
    {
        return false;
    }
    // The player's rig as his client measured it, from his slot: a remote player's sent (B3f), this game's own put
    // there directly (setHandRig, B9). (Only the fingers' shifts of its pose matter here: the curls are the fit's.)
    if (player < 1 || player > svs.maxclients)
        return false;
    const PlayerRig p = playerRig(player - 1, hand);
    if (!p.valid)
        return false;
    HandRig other;
    other.rigToHand = p.rigToHand;
    for (int f = 0; f < rigFingers; ++f)
        other.pose.shift[f] = p.shift[f];
    const za::I64    t0 = za::Clock::nowNanoseconds();
    const RigPoints& r  = rigPointsNow();
    const HandRig&   h  = other;
    if (r.body.empty() || r.length <= 0.f)
    {
        return false;
    }
    Inputs& in = inputs;
    if (!drawn && num > 0 && sv.active && num < sv.qcvm.num_edicts)
    {
        edict_t* const e = reinterpret_cast<edict_t*>(reinterpret_cast<byte*>(sv.qcvm.edicts) + num * sv.qcvm.edict_size);
        drawn = held::drawnVertices(e, gripfitScratch.fitProp) ? &gripfitScratch.fitProp : nullptr;
    }
    bool          hull   = false;
    float         grown  = 0.f;
    const bool    shaped = makeShape(num, lo, hi, drawn, in, hull, grown);
    const za::I64 tShape = za::Clock::nowNanoseconds();
    if (!shaped)
    {
        return false;
    }

    // The drawn hand's points, posed: the palm's (rigid with it) and each finger's at each curl.
    const za::Vector<handrig::Vertex>& vs     = handrig::rig().vertices;
    const glm::mat4&                   toHand = h.rigToHand;
    const auto                         place  = [&](const glm::vec3& p)
    { return handToProp * glm::vec3{toHand * glm::vec4{p, 1.f}} + handInProp; };
    const float cm            = 0.01f * units::metresToUnits();
    const float bodyAllowed   = za::fmax(vr_grip_fit_palm_depth.value, 0.f) * cm;
    const float fingerAllowed = za::fmax(vr_grip_fit_finger_depth.value, 0.f) * cm;
    in.groups[0]              = handfit::Group{0, static_cast<int>(r.body.size()), 1};
    int next                  = in.groups[0].count;
    for (int f = 0; f < fingers; f++)
    {
        in.groups[1 + f] = handfit::Group{next, static_cast<int>(r.finger[f].size()), samples};
        next += samples * in.groups[1 + f].count;
    }
    in.count = next;
    for (int s = 0; s < samples; s++)
    {
        handrig::Pose p = h.pose;
        for (int f = 0; f < fingers; f++)
        {
            for (float& c : p.curl[f])
            {
                c = sampleCurl[s];
            }
        }
        p.metacarpal = glm::quat{1.f, 0.f, 0.f, 0.f};
        handrig::Posed posed;
        handrig::pose(p, posed);
        if (s == 0)
        {
            for (int i = 0; i < in.groups[0].count; i++)
            {
                in.points[i] = glm::vec4{place(blend(posed, vs[static_cast<za::SizeT>(r.body[static_cast<za::SizeT>(i)])])),
                                         bodyAllowed};
            }
        }
        for (int f = 0; f < fingers; f++)
        {
            const handfit::Group& g = in.groups[1 + f];
            for (int k = 0; k < g.count; k++)
            {
                in.points[g.first + s * g.count +
                          k] = glm::vec4{place(blend(posed,
                                                     vs[static_cast<za::SizeT>(r.finger[f][static_cast<za::SizeT>(k)])])),
                                         fingerAllowed};
            }
        }
    }
    const za::I64 tPose = za::Clock::nowNanoseconds();
    in.cap              = za::fmax(vr_grip_fit_reach.value, 0.f) * r.length * glm::length(glm::vec3{toHand[0]});

    Result& res = lastResult;
    res         = Result{};
    Overlap before, after;
    move              = run(in, before, after, res.directions, res.measured);
    res.ran           = true;
    res.num           = num;
    res.hand          = hand;
    res.twoHand       = twoHand;
    res.hull          = hull;
    res.move          = move;
    res.before        = before.total() / cm;
    res.beforeFingers = before.fingers / cm;
    res.deepestBefore = before.deepest / cm;
    res.after         = after.total() / cm;
    res.afterFingers  = after.fingers / cm;
    res.deepestAfter  = after.deepest / cm;
    res.cap           = in.cap;
    res.points        = next;
    res.planes        = in.hulls > 0 ? in.hullEnds[in.hulls - 1] : 0;
    res.grown         = grown / cm;
    res.micros        = static_cast<double>(za::Clock::nowNanoseconds() - t0) / 1000.0;
    res.shapeMicros   = static_cast<double>(tShape - t0) / 1000.0;
    res.poseMicros    = static_cast<double>(tPose - tShape) / 1000.0;
    if (developer.value || vr_debug_carry.value)
    {
        Con_Printf(
            "gripfit: %d %s hand%s: overlap %.1f cm (fingers %.1f), deepest %.2f -> %.1f (%.1f), %.2f cm; moved %.2f cm "
            "(most %.1f), %d ways, %d measured\n",
            num,
            hand ? "main" : "off",
            twoHand ? " (second of two)" : "",
            res.before,
            res.beforeFingers,
            res.deepestBefore,
            res.after,
            res.afterFingers,
            res.deepestAfter,
            glm::length(move) / cm,
            in.cap / cm,
            res.directions,
            res.measured);
        Con_Printf("gripfit: %d points, %d %s faces (pushed out to the model up to %.1f cm), %.1f us (shape %.1f, pose %.1f)\n",
                   res.points,
                   res.planes,
                   hull ? "hull" : "box",
                   res.grown,
                   res.micros,
                   res.shapeMicros,
                   res.poseMicros);
    }
    return glm::length(move) > 0.f;
}

void last_f()
{
    const Result& r = lastResult;
    if (!r.ran)
    {
        Con_Printf("vr_grip_fit_last: no grip fitted yet (vr_grip_fit %s)\n", vr_grip_fit.string);
        return;
    }
    const float cm = 0.01f * units::metresToUnits();
    Con_Printf("vr_grip_fit_last: entity %d, %s hand%s: overlap %.1f cm (fingers %.1f) -> %.1f (%.1f), deepest %.2f -> %.2f cm\n",
               r.num,
               r.hand ? "main" : "off",
               r.twoHand ? " (second of two)" : "",
               r.before,
               r.beforeFingers,
               r.after,
               r.afterFingers,
               r.deepestBefore,
               r.deepestAfter);
    Con_Printf(
        "vr_grip_fit_last: moved %.2f %.2f %.2f cm (prop frame; most %.1f), %d ways, %d measured, %d points, %d %s faces, "
        "%.1f us\n",
        r.move.x / cm,
        r.move.y / cm,
        r.move.z / cm,
        r.cap / cm,
        r.directions,
        r.measured,
        r.points,
        r.planes,
        r.hull ? "hull" : "box",
        r.micros);

    // The worst case: the same inputs with every point sunk in every hull (nothing ever clears), 1000 times.
    Inputs& worst = gripfitScratch.shape;
    worst         = inputs;
    for (int i = 0; i < worst.count; i++)
    {
        worst.points[i].w = -none * 1e-10f;
    }
    constexpr int runs = 1000;
    Overlap       before, after;
    int           directions = 0, measured = 0;
    za::I64       most = 0, least = 0, total = 0;
    int           slow = 0; // (over 100 us: the thread put off by the system, most likely)
    for (int i = 0; i < runs; i++)
    {
        const za::I64 t0 = za::Clock::nowNanoseconds();
        (void)run(worst, before, after, directions, measured);
        const za::I64 t = za::Clock::nowNanoseconds() - t0;
        total += t;
        most  = za::max(most, t);
        least = i == 0 ? t : za::min(least, t);
        slow += t > 100000 ? 1 : 0;
    }
    Con_Printf("vr_grip_fit_last: worst case (%d ways, %d measured) %.2f us mean, %.2f least, %.2f most, %d of %d over 100 us\n",
               directions,
               measured,
               static_cast<double>(total) / runs / 1000.0,
               static_cast<double>(least) / 1000.0,
               static_cast<double>(most) / 1000.0,
               slow,
               runs);
}

bool measureOverlap(int num, const za::Vector<glm::vec4>& points, const za::Vector<view::HandPart>& parts, DrawnOverlap& out)
{
    out = DrawnOverlap{};
    if (!sv.active || num <= 0 || num >= sv.qcvm.num_edicts)
    {
        return false;
    }
    Scratch&        d = gripfitScratch;
    edict_t* const  e = reinterpret_cast<edict_t*>(reinterpret_cast<byte*>(sv.qcvm.edicts) + num * sv.qcvm.edict_size);
    const glm::vec3 lo{e->v.mins[0], e->v.mins[1], e->v.mins[2]}, hi{e->v.maxs[0], e->v.maxs[1], e->v.maxs[2]};
    bool            hull  = false;
    float           grown = 0.f;
    const bool      drawn = held::drawnVertices(e, d.prop);
    if (!makeShape(num, lo, hi, drawn ? &d.prop : nullptr, d.shape, hull, grown) || !hull)
    {
        return false;
    }
    const int             index  = static_cast<int>(e->v.modelindex);
    const qmodel_t* const model  = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const glm::mat3       toProp = glm::transpose(held::axesFromAngles(e->v.angles, model && model->type == mod_brush));
    const glm::vec3       origin{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
    const float           cm = 0.01f * units::metresToUnits();
    out.num                  = num;
    for (za::SizeT i = 0; i < points.size(); i++)
    {
        const float          depth = handfit::sunk(d.shape.shape(), toProp * (glm::vec3{points[i]} - origin), 0.f) / cm;
        const view::HandPart part  = i < parts.size() ? parts[i] : view::HandPart::Hand;
        const bool           finger = part == view::HandPart::Fingers || part == view::HandPart::Fingertips ||
                                      part == view::HandPart::Thumb;
        DrawnOverlap::Part&  p      = finger ? out.fingers : out.body;
        p.points++;
        if (depth > 0.f)
        {
            p.inside++;
            p.sum += depth;
            p.deepest = za::fmax(p.deepest, depth);
        }
    }
    if (developer.value >= 2.f && lastResult.ran &&
        lastResult.num == num) // (a frame check: the drawn hand's middle against the fit's)
    {
        glm::vec3 drawnMid{0.f}, fitMid{0.f};
        for (const glm::vec4& w : points)
        {
            drawnMid += toProp * (glm::vec3{w} - origin);
        }
        drawnMid /= static_cast<float>(za::max(static_cast<int>(points.size()), 1));
        for (int i = 0; i < inputs.body().count; i++)
        {
            fitMid += glm::vec3{inputs.points[i]} + lastResult.move;
        }
        fitMid /= static_cast<float>(za::max(inputs.body().count, 1));
        Con_Printf("  middles (prop frame): drawn %.1f %.1f %.1f, the fit's palm %.1f %.1f %.1f\n",
                   drawnMid.x,
                   drawnMid.y,
                   drawnMid.z,
                   fitMid.x,
                   fitMid.y,
                   fitMid.z);
    }
    return true;
}

} // namespace qvr::gripfit
