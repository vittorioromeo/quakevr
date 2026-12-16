// vr_coil.cpp -- see vr_coil.hpp.

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "render.h"
#include "client.h"
#include "glquake.h"
#include "vr_engine_render.hpp"
#include "vr_gfx.hpp"
#include "vr_ambient.hpp"
#include "vr_coil.hpp"

#include "vr_mem.hpp"
#include "vr_units.hpp"
#include "vr_geom.hpp"
#include "vr_hash.hpp"

#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_host.h"
#include "vr_api_render.h"


namespace qvr::coil
{
namespace
{

constexpr int   segments = 12;     // the line's springs, the two stubs included (nodes 0 .. segments)
constexpr float stub     = 0.012f; // metres the cord leaves each end straight along its direction
constexpr float mass     = 0.03f;  // kilograms, the whole cord (a coiled telephone cord's: the chain swings as it did)
constexpr float compression   = 3.f;   // times stiffer squeezed below its relaxed length
constexpr float springDamping = 20.f;  // per second, along each spring (the wobble along it dies quickly)
constexpr float gravity       = 9.81f; // metres per second squared
constexpr float substep       = 1.f / 300.f;
constexpr float taper         = 0.015f; // metres over which a coil narrows to the wire's lead into each end
constexpr int   perSegment    = 6;      // Catmull-Rom samples per cord segment in Cord::build
using geom::pi;

// The springs between the stubs: that many, each relaxed at the cord's relaxed length over them.
constexpr int springs = segments - 2;

float relaxedLength(const Style& style)
{
    if (style.length > 0.f)
    {
        return style.length;
    }
    // Turns touching: the wire's thickness a turn; a plain cable as long as a coiled one of 64 turns relaxed.
    return static_cast<float>(za::max(style.turns, 64)) * 2.f * style.wireRadius;
}

glm::vec3 catmullRom(const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& p3, float t)
{
    const float t2 = t * t, t3 = t2 * t;
    return 0.5f * ((2.f * p1) + (-p0 + p2) * t + (2.f * p0 - 5.f * p1 + 4.f * p2 - p3) * t2 +
                   (-p0 + 3.f * p1 - 3.f * p2 + p3) * t3);
}

glm::vec3 anyPerpendicular(const glm::vec3& t)
{
    const glm::vec3 ref = za::fabs(t.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    return glm::normalize(glm::cross(ref, t));
}

// (ropetex) A unit vector across `t` that turns with it smoothly: the world's x across it (its y, only near x), not
// anyPerpendicular's, which flips a quarter round as `t` passes 26 degrees from upright.
glm::vec3 steadyPerpendicular(const glm::vec3& t)
{
    const glm::vec3 ref = za::fabs(t.x) < 0.95f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f};
    return glm::normalize(ref - t * glm::dot(ref, t));
}

// The light at a point as the alias models get it (R_SetupAliasLighting with the lightmap's contrast and the view
// models' least light; 1 is Quake's full light).
glm::vec3 worldLight(const glm::vec3& p)
{
    if (!cl.worldmodel)
    {
        return glm::vec3{0.5f};
    }
    lightcache_t cache{};
    ambient::lightPoint(p, cache);
    float c[3] = {lightcolor[0], lightcolor[1], lightcolor[2]};
    VR_AliasLightCurve(c);
    const float add = 3.f * VR_ViewModelMinLight() - (c[0] + c[1] + c[2]);
    glm::vec3   out{c[0], c[1], c[2]};
    if (add > 0.f)
    {
        out += glm::vec3{add / 3.f};
    }
    return out / 128.f;
}

struct NearLight
{
    const gpulight_t* l;
    glm::vec3         pos;
    glm::vec3         color;
    float             radius;
};

// Cord::build's buffers (drawn on the main thread; every cord in turn).
struct CoilScratch
{
    za::Vector<glm::vec3> line;    // the spline through the nodes, sampled finely
    za::Vector<float>     along;   // its length at each sample
    za::Vector<glm::vec3> tangent; // its frames
    za::Vector<glm::vec3> normal;
    za::Vector<NearLight> lights; // the dynamic lights reaching it
    za::Vector<glm::vec3> mid;    // the rings' middles
    za::Vector<glm::vec3> radial; // and axes
    auto                  members()
    {
        return qvr::mem::list(line, along, tangent, normal, lights, mid, radial);
    }
};
mem::Scratch<CoilScratch> coilScratch{"coil"};

// The line (scratch.line, .along, .tangent, .normal) at arc length `s`: its point, direction and normal (before its
// start and past its end: along its end's straight line).
void lineAt(float s, glm::vec3& p, glm::vec3& t, glm::vec3& n)
{
    const za::Vector<glm::vec3>& line  = coilScratch.line;
    const za::Vector<float>&     along = coilScratch.along;
    const za::SizeT              last  = line.size() - 1;
    if (s <= 0.f || s >= along[last])
    {
        const za::SizeT i = s <= 0.f ? 0 : last;
        t                 = coilScratch.tangent[i];
        n                 = coilScratch.normal[i];
        p                 = line[i] + t * (s - along[i]);
        return;
    }
    za::SizeT lo = 0, hi = last; // the sample before s, and one at or after it
    while (hi - lo > 1)
    {
        const za::SizeT m = (lo + hi) / 2;
        if (along[m] <= s)
        {
            lo = m;
        }
        else
        {
            hi = m;
        }
    }
    const float f = (s - along[lo]) / za::max(along[hi] - along[lo], 1e-6f);
    p             = glm::mix(line[lo], line[hi], f);
    t             = glm::normalize(glm::mix(coilScratch.tangent[lo], coilScratch.tangent[hi], f));
    n             = glm::mix(coilScratch.normal[lo], coilScratch.normal[hi], f);
    n             = glm::normalize(n - t * glm::dot(n, t));
}

// The dynamic lights' light at `p` (the first `count` of scratch.lights), and the direction it comes from (by strength).
glm::vec3 lampAt(const glm::vec3& p, int count, glm::vec3& from)
{
    glm::vec3 lamp{0.f};
    from = glm::vec3{0.f};
    for (int k = 0; k < count; k++)
    {
        const NearLight& l    = coilScratch.lights[k];
        const glm::vec3  d    = l.pos - p;
        const float      dist = glm::length(d);
        if (dist >= l.radius || dist < 1e-4f)
        {
            continue;
        }
        const float     q[3] = {p.x, p.y, p.z};
        const glm::vec3 add  = l.color * ((l.radius - dist) * VR_SpotCone(l.l, q));
        lamp += add;
        from += d * ((add.x + add.y + add.z) / dist);
    }
    from = glm::length(from) > 1e-6f ? glm::normalize(from) : glm::vec3{0.f, 0.f, 1.f};
    return lamp;
}

// 0 .. 1 from an integer (a link's own look).
float hash01(unsigned x)
{
    return static_cast<float>(hashU32(x) & 0xffffffu) / static_cast<float>(0xffffff);
}

constexpr int maxLinks = 640; // (the magnetic holsters' tether: 10 m of 1.6 cm links; the flashlight's under 2 m)
constexpr int bend     = 2;   // segments a link's half circle (a hexagon)

// Maps a rest-coordinate `r` along `nodeAlong` (one per node, `segs + 1` entries) to curve arc-length in
// `coilScratch.along` (sampled `perSegment` times per segment). Extrapolates linearly past either end.
float arcOfRest(float r, const za::Vector<float>& nodeAlong, float length)
{
    const za::SizeT lastNode = nodeAlong.size() - 1;
    if (r <= 0.f)
    {
        return r;
    }
    if (r >= nodeAlong[lastNode])
    {
        return length + (r - nodeAlong[lastNode]);
    }
    za::SizeT lo = 0, hi = lastNode;
    while (hi - lo > 1)
    {
        const za::SizeT m = (lo + hi) / 2;
        if (nodeAlong[m] <= r)
        {
            lo = m;
        }
        else
        {
            hi = m;
        }
    }
    const float f  = za::clamp((r - nodeAlong[lo]) / za::max(nodeAlong[hi] - nodeAlong[lo], 1e-6f), 0.f, 1.f);
    const float a0 = coilScratch.along[lo * static_cast<za::SizeT>(perSegment)];
    const float a1 = coilScratch.along[hi * static_cast<za::SizeT>(perSegment)];
    return glm::mix(a0, a1, f);
}

// A chain's rings along the line (scratch's, `length` units long): each link a loop of rings round its wire's middle
// (a hexagon: two half circles of two segments joined by straights), the links joined by rings of no radius (nothing
// drawn between them: a ring of none in the loop's first ring's place closes each end of it inside the wire). Link k
// (counted from the second end by default: the torch/gun, paid out of the first end as the line stretches; or from the
// first end when `style.anchorFirst`, optionally mapped via `nodeAlong` rest coordinates so local bending/compression
// never slides links or flips their parity/rust) lies in the plane of the line's normal (even) or binormal (odd) there,
// bent with the line; its light is taken at its middle; its rust and grime (TubeRing ambient.w, lamp.w: gfx::drawTube)
// its own. With `upTo` (units from the first end, at least 0): only the links whose middle is that far at most;
// `lineFrom` the middle of the drawn link nearest the second end (a plain line goes on from there: Cord::build's tail),
// the line's length when every link is drawn, 0 when none.
void buildChain(const Style&             style,
                float                    length,
                float                    upTo,
                const za::Vector<float>* nodeAlong,
                const glm::vec3 (&light)[3],
                int                        numLights,
                za::Vector<gfx::TubeRing>& out,
                int&                       sides,
                int&                       links,
                float&                     lineFrom)
{
    const float m2u      = units::metresToUnits();
    const float wire     = style.wireRadius * m2u;
    const float pitch    = style.linkLength * m2u;
    const float halfLen  = 0.5f * style.linkLength * m2u + wire; // the wire's middle: the link's middle to its end
    const float halfWid  = 0.5f * style.linkWidth * m2u + wire;  // and to its side
    const float straight = za::max(halfLen - halfWid, 0.f);
    // Square bar, at every distance; its square's faces along and across the link's plane: gfx::drawTube's `flat` turns
    // the square half a side, its corners at wireRadius x sqrt 2.
    sides                 = 4;
    const float wireDrawn = wire * 1.41421356f;
    const int   loop      = 2 * (bend + 1); // the loop's rings (its first again closes it)
    const bool  fromFirst = style.anchorFirst;
    const bool  useRest   = fromFirst && nodeAlong != nullptr;
    int         skip      = 0;
    if (fromFirst)
    {
        const float span  = useRest ? nodeAlong->back() : length;
        const int   total = za::max(1, static_cast<int>(za::ceil(span / pitch)));
        if (upTo < 0.f || upTo >= length)
        {
            links    = za::min(total, maxLinks);
            lineFrom = length;
        }
        else if (upTo <= 0.f)
        {
            links    = 0;
            lineFrom = 0.f;
        }
        else
        {
            int       count   = 0;
            float     lastArc = 0.f;
            const int cap     = za::min(total, maxLinks);
            for (int k = 0; k < cap; k++)
            {
                const float d   = (static_cast<float>(k) + 0.5f) * pitch;
                const float arc = useRest ? arcOfRest(d, *nodeAlong, length) : d;
                if (arc > upTo)
                {
                    break;
                }
                count++;
                lastArc = arc;
            }
            links    = count;
            lineFrom = count > 0 ? lastArc : 0.f;
        }
    }
    else
    {
        const int total = za::max(1, static_cast<int>(za::ceil((length + halfLen) / pitch)));
        skip     = upTo < 0.f || upTo >= length ? 0
                   : upTo <= 0.f ? total
                                 : za::clamp(static_cast<int>(za::ceil((length - upTo) / pitch - 0.5f)), 0, total);
        links    = za::min(total - skip, maxLinks);
        lineFrom = skip == 0   ? length
                   : links > 0 ? za::max(0.f, length - (static_cast<float>(skip) + 0.5f) * pitch)
                               : 0.f;
    }
    out.resize(static_cast<za::SizeT>(links) * static_cast<za::SizeT>(loop + 3));
    glm::vec3 mid[2 * (bend + 1)];
    za::SizeT at = 0;
    for (int q = 0; q < links; q++)
    {
        const int   k = skip + q;
        const float d = (static_cast<float>(k) + 0.5f) * pitch;
        const float c = fromFirst ? (useRest ? arcOfRest(d, *nodeAlong, length) : d) : (length - d);
        glm::vec3   cp, ct, cn;
        lineAt(c, cp, ct, cn);
        const bool      turned = (k & 1) != 0;
        const glm::vec3 side   = turned ? glm::cross(ct, cn) : cn;
        const glm::vec3 plane  = glm::cross(ct, side); // the normal to the link's plane
        for (int j = 0; j < loop; j++)
        {
            const int   end = j <= bend ? 0 : 1;
            const float phi = pi * (static_cast<float>(j - end * (bend + 1)) / static_cast<float>(bend) - 0.5f +
                                    static_cast<float>(end));
            const float u   = (end ? -straight : straight) + halfWid * za::cos(phi);
            glm::vec3   p, t, n;
            lineAt(c + u, p, t, n);
            mid[j] = p + (turned ? glm::cross(t, n) : n) * (halfWid * za::sin(phi));
        }
        float linkArc[2 * (bend + 1) + 1];
        linkArc[0] = 0.f;
        for (int j = 0; j < loop; j++)
        {
            linkArc[j + 1] = linkArc[j] + glm::distance(mid[j], mid[(j + 1) % loop]);
        }
        const float     linkSeed = static_cast<float>(k % 97) * 19.37f * wireDrawn;
        const float     w        = za::clamp(c / za::max(length, 1e-3f), 0.f, 1.f) * 2.f;
        const glm::vec3 ambient  = w < 1.f ? glm::mix(light[0], light[1], w) : glm::mix(light[1], light[2], w - 1.f);
        glm::vec3       from;
        const glm::vec3 lamp  = lampAt(cp, numLights, from);
        const unsigned  id    = static_cast<unsigned>(k);
        const float     rust  = 0.2f + 0.65f * hash01(id * 2u + 1u);
        const float     grime = 0.35f * hash01(id * 2u + 7919u);
        const auto      ring  = [&](int j, float radius, float arc)
        {
            const int       a = (j + loop - 1) % loop, b = (j + 1) % loop;
            const glm::vec3 along = glm::normalize(mid[b] - mid[a]);
            glm::vec3       e     = glm::cross(along, plane);
            e                     = glm::length(e) > 1e-6f ? glm::normalize(e) : anyPerpendicular(along);
            gfx::TubeRing& g      = out[at++];
            g.mid                 = glm::vec4{mid[j], radius};
            g.across              = glm::vec4{e, 0.f};
            g.along               = glm::vec4{along, linkSeed + arc};
            const float patch = za::clamp(rust + 0.3f * za::sin(static_cast<float>(j) * 1.9f + static_cast<float>(k) * 2.3f),
                                          0.f,
                                          1.f);
            g.ambient = glm::vec4{ambient, patch};
            g.lamp    = glm::vec4{lamp, grime};
            g.lampDir = glm::vec4{from, 0.f};
        };
        ring(0, 0.f, 0.f);
        for (int j = 0; j < loop; j++)
        {
            ring(j, wireDrawn, linkArc[j]);
        }
        ring(0, wireDrawn, linkArc[loop]);
        ring(0, 0.f, linkArc[loop]);
    }
}

} // namespace

void Cord::reset(const glm::vec3& a, const glm::vec3& b)
{
    pos_.clear();
    pos_.resize(segments + 1, a);
    vel_.clear();
    vel_.resize(segments + 1, glm::vec3{0.f});
    for (int i = 0; i <= segments; i++)
    {
        pos_[i] = glm::mix(a, b, static_cast<float>(i) / segments);
    }
    lastA_    = a;
    lastB_    = b;
    time_     = vr_gametime;
    valid_    = true;
    lastRest_ = 0.f;
}

void Cord::stepRigid(float h, float rest, const glm::vec3& gravityUnits, const glm::vec3& vb, bool aLoose)
{
    // A substep of a chain that keeps its length (Style::rigid): the free nodes moved on by their velocity, gravity and
    // the air, then each pair of neighbours put back their relaxed spacing apart (the pinned ends and stubs not moved),
    // sweeping both ways a few times; their velocities what that left of the move.
    const int first = aLoose ? 1 : 2, last = segments - 2;
    glm::vec3 before[segments + 1];
    for (int i = first; i <= last; i++)
    {
        const float t = static_cast<float>(i) / segments;
        vel_[i] += (gravityUnits - style_.airDamping * (vel_[i] - vb * t)) * h;
        before[i] = pos_[i];
        pos_[i] += vel_[i] * h;
    }
    constexpr int sweeps = 7; // (odd: the last from the second end, a hanging chain held exactly its length from its top)
    for (int sweep = 0; sweep < sweeps; sweep++)
    {
        for (int n = 1; n < segments - 1; n++)
        {
            const int   i  = (sweep & 1) ? n : segments - 1 - n; // (from the second end first: a hanging chain's top)
            const float wi = i >= first && i <= last ? 1.f : 0.f;
            const float wj = i + 1 >= first && i + 1 <= last ? 1.f : 0.f;
            if (wi + wj <= 0.f)
            {
                continue;
            }
            const glm::vec3 d   = pos_[i + 1] - pos_[i];
            const float     len = glm::length(d);
            if (len < 1e-6f)
            {
                continue;
            }
            const glm::vec3 fix = d * ((len - rest) / (len * (wi + wj)));
            pos_[i] += fix * wi;
            pos_[i + 1] -= fix * wj;
        }
    }
    for (int i = first; i <= last; i++)
    {
        vel_[i] = (pos_[i] - before[i]) / h;
    }
    if (aLoose)
    {
        const glm::vec3 d   = pos_[1] - pos_[2];
        const float     len = glm::length(d);
        pos_[0] = pos_[1] + (len > 1e-5f ? d / len : glm::vec3{0.f, 0.f, -1.f}) * (stub * units::metresToUnits());
        vel_[0] = vel_[1];
    }
}

void Cord::update(const glm::vec3& a, const glm::vec3& aDir, const glm::vec3& b, const glm::vec3& bDir, const Style& style)
{
    update(a, aDir, b, bDir, style, a, false);
}

void Cord::update(const glm::vec3& a,
                  const glm::vec3& aDir,
                  const glm::vec3& b,
                  const glm::vec3& bDir,
                  const Style&     style,
                  const glm::vec3& body,
                  bool             aLoose)
{
    style_          = style;
    const float m2u = units::metresToUnits();
    const float dt  = static_cast<float>(vr_gametime - time_);
    // Afresh: first drawn, a long pause, or an end jumping away from the other (a teleport of one, a respawn).
    if (!valid_ || pos_.size() != static_cast<za::SizeT>(segments + 1) || dt > 0.25f ||
        glm::distance(b - lastB_, body - lastA_) > 1.f * m2u || !ZA_ISFINITE(pos_[segments / 2].x))
    {
        reset(a, b);
        lastA_ = body;
        return;
    }
    if (dt <= 0.f)
    {
        return;
    }

    // The body's movement (walking, turning, riding a lift) carries the cord along: only the free end's own
    // movement relative to it swings it.
    const glm::vec3 carry = body - lastA_;
    for (glm::vec3& p : pos_)
    {
        p += carry;
    }
    const glm::vec3 fromB = lastB_ + carry;
    const glm::vec3 vb    = (b - fromB) / za::max(dt, 1e-4f); // the free end's velocity relative to the body
    lastA_                = body;
    lastB_                = b;
    time_                 = vr_gametime;

    const float rest     = relaxedLength(style) * m2u / springs;
    const float nodeMass = mass / (segments - 3);                                // the free nodes 2 .. segments - 2
    const float k = za::clamp(style.stiffness, 0.1f, 25.f) * springs / nodeMass; // (stable at the substep up to ~30)
    const glm::vec3 down{0.f, 0.f, -gravity * m2u};
    const float     rigidSubstep = substep * 0.5f; // (a chain whipped by a fast hand: its few links followed closely)
    const int       steps        = za::clamp(static_cast<int>(za::ceil(dt / (style.rigid ? rigidSubstep : substep))),
                                             1,
                                             style.rigid ? 150 : 60);
    const float     h            = dt / steps;
    for (int step = 1; step <= steps; step++)
    {
        // The pinned ends (the free one moved on in a straight line through the frame) and their stubs.
        const glm::vec3 endB = glm::mix(fromB, b, static_cast<float>(step) / steps);
        if (aLoose)
        {
            // Hanging: its first stub a free mass (the springs' first), the end itself straight on past it.
            const glm::vec3 d   = pos_[1] - pos_[2];
            const float     len = glm::length(d);
            pos_[0]             = pos_[1] + (len > 1e-5f ? d / len : glm::vec3{0.f, 0.f, -1.f}) * (stub * m2u);
            vel_[0]             = vel_[1];
        }
        else
        {
            pos_[0] = a;
            pos_[1] = a + aDir * (stub * m2u);
            vel_[0] = vel_[1] = glm::vec3{0.f};
        }
        pos_[segments]     = endB;
        pos_[segments - 1] = endB + bDir * (stub * m2u);
        vel_[segments] = vel_[segments - 1] = vb;

        if (style.rigid)
        {
            // (Its length eased from the last frame's over the substeps: a tether paid out or reeled in with its end.)
            const float r = lastRest_ > 0.f ? glm::mix(lastRest_, rest, static_cast<float>(step) / steps) : rest;
            stepRigid(h, r, down, vb, aLoose);
            continue;
        }

        glm::vec3 force[segments + 1];
        for (int i = 0; i <= segments; i++)
        {
            force[i] = down;
        }
        for (int i = 1; i < segments - 1; i++)
        {
            const glm::vec3 d   = pos_[i + 1] - pos_[i];
            const float     len = glm::length(d);
            if (len < 1e-5f)
            {
                continue;
            }
            const glm::vec3 dir = d / len;
            const float     ext = len - rest;
            const float f = (ext > 0.f ? k : k * compression) * ext + springDamping * glm::dot(vel_[i + 1] - vel_[i], dir);
            force[i] += f * dir;
            force[i + 1] -= f * dir;
        }
        for (int i = aLoose ? 1 : 2; i <= segments - 2; i++)
        {
            // Air against its swing, relative to the ends (at the carry's frame, the free end's share along it).
            const float t = static_cast<float>(i) / segments;
            force[i] -= style.airDamping * (vel_[i] - vb * t);
            vel_[i] += force[i] * h;
            pos_[i] += vel_[i] * h;
        }
    }
    lastRest_ = rest;
}

void Cord::shape(const glm::vec3* p, za::SizeT n, const Style& style)
{
    style_ = style;
    if (n < 2)
    {
        valid_ = false;
        return;
    }
    pos_.assignRange(p, p + n);
    vel_.clear();
    nodeAlong_.clear();
    valid_    = true;
    time_     = vr_gametime;
    lastA_    = p[0];
    lastB_    = p[n - 1];
    lastRest_ = 0.f;
}

float Cord::springError() const
{
    if (!valid_ || pos_.size() < 2)
    {
        return 0.f;
    }
    if (pos_.size() != static_cast<za::SizeT>(segments + 1))
    {
        // (Shaped: its pieces each the relaxed length's share.)
        const float even  = relaxedLength(style_) * units::metresToUnits() / static_cast<float>(pos_.size() - 1);
        float       worst = 0.f;
        for (za::SizeT i = 0; i + 1 < pos_.size(); i++)
        {
            worst = za::max(worst, za::fabs(glm::distance(pos_[i], pos_[i + 1]) - even) / even);
        }
        return worst;
    }
    const float rest  = relaxedLength(style_) * units::metresToUnits() / springs;
    float       worst = 0.f;
    for (int i = 1; i < segments - 1; i++)
    {
        worst = za::max(worst, za::fabs(glm::distance(pos_[i], pos_[i + 1]) - rest) / rest);
    }
    return worst;
}

bool Cord::build(const glm::vec3&           eye,
                 za::Vector<gfx::TubeRing>& out,
                 int&                       sides,
                 float                      linksUpTo,
                 za::Vector<gfx::TubeRing>* tail) const
{
    rings_      = 0;
    tailLength_ = 0.f;
    if (tail)
    {
        tail->clear();
    }
    if (!valid_ || pos_.size() < 2)
    {
        return false;
    }
    const float m2u  = units::metresToUnits();
    const int   segs = static_cast<int>(pos_.size()) - 1; // (update's: segments; shape's: any)

    // The line: a Catmull-Rom spline through the nodes, sampled finely, with its length along it.
    za::Vector<glm::vec3>& line  = coilScratch.line;
    za::Vector<float>&     along = coilScratch.along;
    line.clear();
    along.clear();
    for (int i = 0; i < segs; i++)
    {
        const glm::vec3& p1 = pos_[i];
        const glm::vec3& p2 = pos_[i + 1];
        const glm::vec3  p0 = i > 0 ? pos_[i - 1] : 2.f * p1 - p2;
        const glm::vec3  p3 = i + 2 <= segs ? pos_[i + 2] : 2.f * p2 - p1;
        for (int j = 0; j < perSegment; j++)
        {
            line.pushBack(catmullRom(p0, p1, p2, p3, static_cast<float>(j) / perSegment));
        }
    }
    line.pushBack(pos_[segs]);
    along.resize(line.size());
    along[0] = 0.f;
    for (za::SizeT i = 1; i < line.size(); i++)
    {
        along[i] = along[i - 1] + glm::distance(line[i - 1], line[i]);
    }
    const float length = along.back();
    length_            = length / m2u;
    links_             = 0;
    if (length < 0.5f)
    {
        return false;
    }

    // Frames carried along the line without twisting (parallel transport).
    za::Vector<glm::vec3>& tangent = coilScratch.tangent;
    za::Vector<glm::vec3>& normal  = coilScratch.normal;
    tangent.resize(line.size());
    normal.resize(line.size());
    for (za::SizeT i = 0; i < line.size(); i++)
    {
        const glm::vec3 d = line[za::min(i + 1, line.size() - 1)] - line[i > 0 ? i - 1 : 0];
        tangent[i] = glm::length(d) > 1e-6f ? glm::normalize(d) : (i > 0 ? tangent[i - 1] : glm::vec3{0.f, 0.f, -1.f});
    }
    const bool steadyFrame = style_.braid || (style_.chain && style_.anchorFirst);
    normal[0]              = steadyFrame ? steadyPerpendicular(tangent[0]) : anyPerpendicular(tangent[0]);
    for (za::SizeT i = 1; i < line.size(); i++)
    {
        const glm::vec3 n = normal[i - 1] - tangent[i] * glm::dot(normal[i - 1], tangent[i]);
        normal[i]         = glm::length(n) > 1e-6f
                                ? glm::normalize(n)
                                : (steadyFrame ? steadyPerpendicular(tangent[i]) : anyPerpendicular(tangent[i]));
    }

    // The detail by how far it is: segments a turn and sides round the wire.
    float nearest2 = 1e18f;
    for (const glm::vec3& p : pos_)
    {
        nearest2 = za::min(nearest2, glm::dot(p - eye, p - eye));
    }
    const float metres  = za::sqrt(nearest2) / m2u;
    const int   perTurn = metres < 0.6f ? 8 : metres < 1.2f ? 6 : 4;
    const int   sidesAt = style_.braid    ? (metres < 0.6f   ? 10
                                             : metres < 1.5f ? 8
                                                             : 6)
                          : metres < 0.6f ? 6
                          : metres < 1.2f ? 5
                                          : 4;
    const bool  coiled  = style_.turns > 0 && !style_.chain;
    const int   turns   = za::max(style_.turns, 1);
    const int   rings   = coiled ? turns * perTurn : za::max(static_cast<int>(line.size()) - 1, 1);
    rings_              = rings + 1;

    // A coil keeps its wire's length a turn: stretched, it opens out and narrows.
    const float pitch    = length / static_cast<float>(turns);
    const float wireTurn = 2.f * pi * style_.coilRadius * m2u;
    const float coilRadius = coiled ? za::sqrt(za::max(wireTurn * wireTurn - pitch * pitch, 0.04f * wireTurn * wireTurn)) /
                                          (2.f * pi)
                                    : 0.f;
    const float wire = style_.wireRadius * m2u;

    // The light: the world's at three points along it, and the dynamic lights that reach it.
    const glm::vec3        lightAt[3] = {worldLight(line[line.size() / 6]),
                                         worldLight(line[line.size() / 2]),
                                         worldLight(line[line.size() * 5 / 6])};
    za::Vector<NearLight>& lights     = coilScratch.lights;
    lights.clear();
    glm::vec3 centre{0.f};
    for (const glm::vec3& p : pos_)
    {
        centre += p;
    }
    centre /= static_cast<float>(pos_.size());
    const float reach = length * 0.5f + wire * 4.f;
    for (int i = 0; i < r_framedata.numlights; i++)
    {
        const gpulight_t& l = r_lightbuffer.lights[i];
        if (l.shadow[3] != 0.f) // a map light's shadow entry, not a light
        {
            continue;
        }
        const glm::vec3 lp{l.pos[0], l.pos[1], l.pos[2]};
        if (glm::distance(lp, centre) < l.radius + reach)
        {
            lights.pushBack({&l, lp, geom::vec(l.color) / 128.f, l.radius});
            if (lights.size() == 4)
                break; // lampAt consumes only the first four
        }
    }

    const int numLights = static_cast<int>(lights.size());
    if (style_.chain)
    {
        const bool useRest = style_.anchorFirst && nodeAlong_.size() == pos_.size() && segs > 0 && nodeAlong_.back() > 1e-3f;
        float lineFrom = length;
        buildChain(style_,
                   length,
                   tail ? za::max(0.f, linksUpTo) : -1.f,
                   useRest ? &nodeAlong_ : nullptr,
                   lightAt,
                   numLights,
                   out,
                   sides,
                   links_,
                   lineFrom);
        rings_ = static_cast<int>(out.size());
        if (tail && lineFrom < length - 0.05f)
        {
            // The plain line on from inside the last link drawn: rings at every other sample of the curve past it, as
            // thick as a link is wide inside (the links' look from afar: a little rust, no sheen of its own).
            const float radius = 0.5f * style_.linkWidth * m2u;
            const auto  ring   = [&](const glm::vec3& p, const glm::vec3& t, const glm::vec3& n, float s)
            {
                const float     w       = za::clamp(s / length, 0.f, 1.f) * 2.f;
                const glm::vec3 ambient = w < 1.f ? glm::mix(lightAt[0], lightAt[1], w)
                                                  : glm::mix(lightAt[1], lightAt[2], w - 1.f);
                gfx::TubeRing   g{};
                g.mid     = glm::vec4{p, radius};
                g.across  = glm::vec4{n, 0.f};
                g.along   = glm::vec4{t, 0.f};
                g.ambient = glm::vec4{ambient, 0.4f};
                g.lamp    = glm::vec4{0.f};
                g.lampDir = glm::vec4{0.f, 0.f, 1.f, 0.f};
                tail->pushBack(g);
            };
            glm::vec3 p, t, n;
            lineAt(lineFrom, p, t, n);
            ring(p, t, n, lineFrom);
            for (za::SizeT i = 2; i + 1 < line.size(); i += 2)
            {
                if (along[i] > lineFrom + 0.25f)
                {
                    ring(line[i], tangent[i], normal[i], along[i]);
                }
            }
            ring(line.back(), tangent.back(), normal.back(), length);
            tailLength_ = (length - lineFrom) / m2u;
        }
        return true;
    }

    // The rings: their middles on the line (a coil's on the helix round it), the wire's direction and an axis across
    // it, and the light reaching them (the dynamic lights' summed, from their mean direction by strength). The GPU
    // makes the wire round them and shades it (gfx::drawTube).
    za::Vector<glm::vec3>& mid    = coilScratch.mid;
    za::Vector<glm::vec3>& radial = coilScratch.radial;
    mid.resize(rings + 1);
    radial.resize(rings + 1);
    out.resize(rings + 1);
    za::SizeT seg = 0;
    for (int r = 0; r <= rings; r++)
    {
        const float u = static_cast<float>(r) / rings;
        const float s = u * length;
        while (seg + 2 < along.size() && along[seg + 1] < s)
        {
            seg++;
        }
        const float     span = za::max(along[seg + 1] - along[seg], 1e-6f);
        const float     f    = za::clamp((s - along[seg]) / span, 0.f, 1.f);
        const glm::vec3 c    = glm::mix(line[seg], line[seg + 1], f);
        const glm::vec3 t    = glm::normalize(glm::mix(tangent[seg], tangent[seg + 1], f));
        glm::vec3       n    = glm::mix(normal[seg], normal[seg + 1], f);
        n                    = glm::normalize(n - t * glm::dot(n, t));
        const glm::vec3 b    = glm::cross(t, n);
        const float     phi  = 2.f * pi * static_cast<float>(turns) * u;
        radial[r]            = coiled ? za::cos(phi) * n + za::sin(phi) * b : n;
        const float edge     = za::min(s, length - s) / (taper * m2u);
        const float narrow   = coiled ? za::clamp(edge, 0.f, 1.f) : 0.f;
        mid[r]               = c + radial[r] * (coilRadius * narrow * narrow * (3.f - 2.f * narrow));

        gfx::TubeRing& ring = out[r];
        // (ropephys) The braid's place along it: the nodes' own (alongNodes), between them by the curve's share.
        float braidAt = s;
        if (nodeAlong_.size() == pos_.size() && segs > 0)
        {
            const za::SizeT per = static_cast<za::SizeT>(perSegment);
            const za::SizeT k   = za::min(seg / per, static_cast<za::SizeT>(segs - 1));
            const float     a0 = along[k * per], a1 = along[(k + 1) * per];
            const float     g = za::clamp((s - a0) / za::max(a1 - a0, 1e-6f), 0.f, 1.f);
            braidAt           = nodeAlong_[k] + (nodeAlong_[k + 1] - nodeAlong_[k]) * g;
        }
        ring.along    = glm::vec4{0.f, 0.f, 0.f, braidAt};
        const float w = u * 2.f;
        const glm::vec3 ambient = w < 1.f ? glm::mix(lightAt[0], lightAt[1], w) : glm::mix(lightAt[1], lightAt[2], w - 1.f);
        ring.ambient = glm::vec4{ambient, 0.f};
        glm::vec3       from;
        const glm::vec3 lamp = lampAt(mid[r], numLights, from);
        ring.lamp            = glm::vec4{lamp, 0.f};
        ring.lampDir         = glm::vec4{from, 0.f};
    }
    for (int r = 0; r <= rings; r++)
    {
        // The wire's own direction (a coil's along the helix), and an axis across it (a coil's from the line out to
        // the wire).
        const glm::vec3 t = glm::normalize(mid[za::min(r + 1, rings)] - mid[za::max(r - 1, 0)]);
        glm::vec3       e = radial[r] - t * glm::dot(radial[r], t);
        e                 = glm::length(e) > 1e-6f ? glm::normalize(e) : anyPerpendicular(t);
        out[r].mid        = glm::vec4{mid[r], wire};
        out[r].across     = glm::vec4{e, 0.f};
        out[r].along      = glm::vec4{t, out[r].along.w}; // (w: the braid's place along it, set above)
    }
    sides = sidesAt;
    return true;
}

glm::vec3 lightAt(const glm::vec3& p)
{
    return worldLight(p);
}

} // namespace qvr::coil
