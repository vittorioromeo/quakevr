// vr_blastcarve.cpp -- the carved world's explosions; see vr_blastcarve.hpp and docs/vr-port/DEFORMATION.md ("Path 3
// stage C").

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "world.h"
#include "sys.h"
#include "strl_fn.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_brushes.hpp"
#include "vr_carveperf.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_random.hpp"
#include "vr_rubble.hpp"
#include "vr_trace.hpp"
#include "vr_blastcarve.hpp"

namespace qvr::blastcarve
{
namespace
{

constexpr int    maxQueued  = 8;         // craters waiting (more in a frame: the latest dropped)
constexpr double squash     = 0.8;       // the crater's depth along the surface's normal, of its radius
constexpr double standOff   = 0.2;       // its centre this share of the radius out of the surface (a bowl, not a ball)
constexpr double damageToR  = 1.0 / 3.0; // a rocket's 120 damage: a 40-unit crater
constexpr double reachShare = 0.8;       // a surface this share of the radius away is near enough to crater

struct Pending
{
    Plan p;
    int  step{0};             // next: 0 promote, 1 merge, 2 cut, 4 the rubble (then 3), 3 merge the cut
    char rubbleTexture[16]{}; // (the cut's: the rubble's look)
};

struct State
{
    za::Vector<Pending> queue;
    Stats               stats;
    Plan                last;
    bool                hasLast{false};
};
State state; // seat-shared: the listen server's craters (one server, no seat's)

void reset()
{
    state.queue.clear();
    state.hasLast = false;
}
mem::Reset serverWorldReset{"blastcarve", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset}; // seat-shared: a registration

// FNV-1a over a few numbers: the crater's seed.
[[nodiscard]] za::U32 hashInts(const int* v, int n)
{
    za::U32 h = 2166136261u;
    for (int i = 0; i < n; ++i)
    {
        za::U32 x = static_cast<za::U32>(v[i]);
        for (int b = 0; b < 4; ++b)
        {
            h ^= (x >> (b * 8)) & 0xffu;
            h *= 16777619u;
        }
    }
    return h ? h : 1u;
}

[[nodiscard]] double draw(za::U32& s, double lo, double hi)
{
    return static_cast<double>(vrand::xorshiftRange(s, static_cast<float>(lo), static_cast<float>(hi)));
}

// A turn from three seeded angles (Euler, any: it only scatters the facets' directions).
[[nodiscard]] glm::dmat3 randomTurn(za::U32& s)
{
    const double     a = draw(s, 0.0, 6.2831853), b = draw(s, 0.0, 6.2831853), c = draw(s, 0.0, 6.2831853);
    const double     ca = glm::cos(a), sa = glm::sin(a), cb = glm::cos(b), sb = glm::sin(b), cc = glm::cos(c),
                     sc = glm::sin(c);
    const glm::dmat3 rz{ca, sa, 0.0, -sa, ca, 0.0, 0.0, 0.0, 1.0};
    const glm::dmat3 ry{cb, 0.0, -sb, 0.0, 1.0, 0.0, sb, 0.0, cb};
    const glm::dmat3 rx{1.0, 0.0, 0.0, 0.0, cc, sc, 0.0, -sc, cc};
    return rz * ry * rx;
}

// The texture of the face the crater opens: of the brushes it reaches, the face nearest its centre that faces it.
void pickTexture(const Plan& p, char (&out)[16])
{
    out[0]      = '\0';
    double best = 1e30;
    brushes::forEach([&](const brushes::Brush& b)
    {
        glm::dvec3 lo{}, hi{};
        if (!brushes::bounds(b, lo, hi))
        {
            return;
        }
        const glm::dvec3 q = glm::clamp(p.centre, lo, hi);
        if (glm::length(q - p.centre) > p.shape.radius)
        {
            return;
        }
        for (const brushes::Face& f : b.faces)
        {
            const double s = glm::dot(f.normal, p.centre) - f.dist;  // >= 0: the face looks at the centre
            const double w = s - glm::dot(f.normal, p.normal) * 4.0; // (facing the way the surface does: preferred)
            if (s >= -1.0 && w < best && f.texture[0] && f.texture[0] != '*' && q_strncasecmp(f.texture, "sky", 3))
            {
                best = w;
                q_strlcpy(out, f.texture, sizeof(out));
            }
        }
    });
}

// The surface a blast at `origin` craters: the nearest of a line along its flight and the six axes, within `reach`.
// False: none; `brushModel`: the nearest is a door's, lift's or other brush model's (not the world, not a runtime brush).
[[nodiscard]] bool findSurface(
    const glm::vec3& origin,
    const glm::vec3& velocity,
    float            reach,
    edict_t*         pass,
    glm::vec3&       hit,
    glm::vec3&       normal,
    bool&            brushModel)
{
    brushModel = false;
    glm::vec3 dirs[7];
    int       n = 0;
    if (glm::length(velocity) > 1.f)
    {
        dirs[n++] = glm::normalize(velocity);
    }
    const glm::vec3 axes[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    for (const glm::vec3& a : axes)
    {
        dirs[n++] = a;
    }
    float best = 1e30f;
    for (int i = 0; i < n; ++i)
    {
        // A missile's touch leaves it on the surface: its own line starts a little back.
        const glm::vec3 start = origin - dirs[i] * (i == 0 && n == 7 ? 4.f : 0.f);
        const trace_t   tr    = worldtrace::serverLine(start, start + dirs[i] * reach, pass);
        if (tr.fraction >= 1.f || tr.startsolid || tr.allsolid || !tr.ent)
        {
            continue;
        }
        const glm::vec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const float     d = glm::length(at - origin);
        if (d >= best)
        {
            continue;
        }
        best          = d;
        hit           = at;
        normal        = glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        const int num = NUM_FOR_EDICT(tr.ent);
        brushModel    = num != 0 && brushes::ofEntity(num) == 0;
    }
    return best < 1e29f;
}

// ---------------------------------------------------------------------------------------------------------------------
// Merging the promoted pieces before the cut (the brush budget). The world's walls are hull 0's solid leaves -- a wall
// round a crater is often 4-8 of them -- and each piece the crater cuts makes 4-10 pieces: merged first where their
// union is convex and looks the same (each plane they share with one look), a crater cuts 2-3 brushes, not 6.

[[nodiscard]] bool sameLook(const brushes::Face& a, const brushes::Face& b)
{
    return !q_strcasecmp(a.texture, b.texture) && glm::length(a.uAxis - b.uAxis) < 1e-4 &&
           glm::length(a.vAxis - b.vAxis) < 1e-4 && glm::abs(a.uOffset - b.uOffset) < 1e-3 &&
           glm::abs(a.vOffset - b.vOffset) < 1e-3 && glm::abs(a.scaleU - b.scaleU) < 1e-4 &&
           glm::abs(a.scaleV - b.scaleV) < 1e-4;
}

// A brush's corners, and its volume (each face's area times its distance, over three).
[[nodiscard]] double shapeOf(const brushes::Brush& b, za::Vector<glm::dvec3>* corners)
{
    double vol = 0.0;
    brushes::forEachPolygon(b,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        glm::dvec3 area{0.0};
        for (int k = 2; k < cnt; ++k)
        {
            area += glm::cross(pts[k - 1] - pts[0], pts[k] - pts[0]);
        }
        vol += glm::length(area) * 0.5 * b.faces[static_cast<za::SizeT>(face)].dist / 3.0; // (closed: any origin)
        if (corners)
        {
            for (int k = 0; k < cnt; ++k)
            {
                corners->pushBack(pts[k]);
            }
        }
    });
    return vol;
}

// A and B as one convex brush (C), or false: their union is not convex, or a plane they share has two looks, or it
// would pass the brush's planes.
[[nodiscard]] bool merged(const brushes::Brush& a, const brushes::Brush& b, brushes::Brush& c)
{
    za::Vector<glm::dvec3> ca, cb;
    const double           va = shapeOf(a, &ca), vb = shapeOf(b, &cb);
    const auto             holds = [](const brushes::Face& f, const za::Vector<glm::dvec3>& pts)
    {
        for (const glm::dvec3& p : pts)
        {
            if (glm::dot(f.normal, p) > f.dist + 0.01)
            {
                return false;
            }
        }
        return true;
    };
    c       = brushes::Brush{};
    c.group = a.group;
    for (const brushes::Face& f : a.faces)
    {
        if (holds(f, cb))
        {
            c.faces.pushBack(f);
        }
    }
    for (const brushes::Face& f : b.faces)
    {
        if (!holds(f, ca))
        {
            continue;
        }
        bool dup = false;
        for (const brushes::Face& g : c.faces)
        {
            if (glm::dot(g.normal, f.normal) > 1.0 - 1e-9 && glm::abs(g.dist - f.dist) < 0.01)
            {
                if (!sameLook(g, f))
                {
                    return false; // (one plane, two looks: merged, one would change)
                }
                dup = true;
            }
        }
        if (!dup)
        {
            c.faces.pushBack(f);
        }
    }
    // Only the planes with area (a plane touching the union at an edge goes).
    brushes::Brush kept;
    kept.group = c.group;
    brushes::forEachPolygon(c, [&](int face, const glm::dvec3*, int) {
        kept.faces.pushBack(c.faces[static_cast<za::SizeT>(face)]);
    });
    c = kept;
    if (c.faces.size() < 4 || c.faces.size() > brushes::maxFaces || brushes::invalid(c))
    {
        return false;
    }
    const double vc = shapeOf(c, nullptr);
    return glm::abs(vc - (va + vb)) <= 1e-3 * (va + vb) + 0.5;
}

} // namespace

int mergeIn(const glm::dvec3& lo, const glm::dvec3& hi)
{
    geomodnet::Recorder rec; // (the remote clients merge them again: vr_geomod_net.cpp)
    struct Item
    {
        brushes::Brush b;
        glm::dvec3     lo{0.0}, hi{0.0};
        bool           alive{true}, changed{false};
    };
    za::Vector<Item> near;
    brushes::forEach([&](const brushes::Brush& b)
    {
        Item it;
        if (geomod::isWorldPiece(b.group) && brushes::bounds(b, it.lo, it.hi) && it.lo.x <= hi.x && it.hi.x >= lo.x &&
            it.lo.y <= hi.y && it.hi.y >= lo.y && it.lo.z <= hi.z && it.hi.z >= lo.z)
        {
            it.b = b;
            near.pushBack(it);
        }
    });
    const auto touch = [](const Item& a, const Item& b)
    {
        constexpr double e = 0.05;
        return a.lo.x <= b.hi.x + e && b.lo.x <= a.hi.x + e && a.lo.y <= b.hi.y + e && b.lo.y <= a.hi.y + e &&
               a.lo.z <= b.hi.z + e && b.lo.z <= a.hi.z + e;
    };
    za::Vector<int> gone;
    int             fewer = 0;
    for (za::SizeT i = 0; i < near.size(); ++i)
    {
        for (za::SizeT j = i + 1; j < near.size() && near[i].alive; ++j)
        {
            brushes::Brush c;
            if (!near[j].alive || near[i].b.group != near[j].b.group || !touch(near[i], near[j]) ||
                !merged(near[i].b, near[j].b, c))
            {
                continue;
            }
            for (Item* it : {&near[i], &near[j]})
            {
                if (it->b.id)
                {
                    gone.pushBack(it->b.id);
                    it->b.id = 0;
                }
            }
            near[j].alive   = false;
            near[i].b.faces = c.faces;
            near[i].changed = true;
            (void)brushes::bounds(near[i].b, near[i].lo, near[i].hi);
            ++fewer;
            j = i; // (the grown one tried against the others again)
        }
    }
    for (const int id : gone)
    {
        (void)brushes::remove(id);
    }
    for (Item& it : near)
    {
        if (it.alive && it.changed)
        {
            it.b.id = 0;
            (void)brushes::create(it.b);
        }
    }
    rec.merge(lo, hi);
    return fewer;
}

namespace
{

// The world pieces within the crater's reach merged where they can be (mergeIn: in memory, then made, so the map never
// holds more); how many brushes fewer.
int mergeAround(const Plan& p)
{
    glm::dvec3 lo{}, hi{};
    deform::shapeBounds(p.shape, lo, hi);
    return mergeIn(lo - 16.0, hi + 16.0);
}

// One step of the queue's first crater; true when it is done (carved, or refused).
bool step(Pending& job)
{
    deform::WorldCarveStats st;
    const double            t0 = Sys_DoubleTime();
    if (job.step == 0)
    {
        QVR_CARVE_PERF(Promote);
        if (!deform::carveWorld(job.p.shape, 1, st, true, false))
        {
            ++state.stats.refused; // (said on the console)
            return true;
        }
        state.stats.promoteMs = (Sys_DoubleTime() - t0) * 1000.0;
        state.stats.worstMs   = za::max(state.stats.worstMs, state.stats.promoteMs);
        state.stats.pieces    = st.pieces;
        state.stats.promoted += st.pieces;
        job.step = 1;
        return false;
    }
    if (job.step == 1)
    {
        QVR_CARVE_PERF(Merge);
        state.stats.merged += mergeAround(job.p);
        state.stats.mergeMs = (Sys_DoubleTime() - t0) * 1000.0;
        state.stats.worstMs = za::max(state.stats.worstMs, state.stats.mergeMs);
        job.step            = 2;
        return false;
    }
    if (job.step == 4)
    {
        job.step = 3;
        if (vr_geomod_rubble.value != 0.f && job.rubbleTexture[0] && cls.state == ca_connected && !cls.demoplayback)
        {
            const int count = static_cast<int>(
                za::clamp(job.p.radius / 3.3 * static_cast<double>(vr_geomod_rubble_amount.value), 0.0, 32.0) + 0.5);
            const glm::dvec3 open = job.p.centre - job.p.normal * (job.p.radius * standOff);
            QVR_CARVE_PERF(Rubble);
            rubble::spawn(job.rubbleTexture,
                          glm::vec3{open},
                          glm::vec3{job.p.normal},
                          static_cast<float>(job.p.radius),
                          count,
                          job.p.seed);
            return false; // (the merge the next frame)
        }
    }
    if (job.step == 3)
    {
        // The cut's pieces merged where they make one (slivers of two leaves on one facet), a frame after the cut.
        QVR_CARVE_PERF(Merge);
        state.stats.merged += mergeAround(job.p);
        state.stats.mergeMs = za::max(state.stats.mergeMs, (Sys_DoubleTime() - t0) * 1000.0);
        state.stats.worstMs = za::max(state.stats.worstMs, (Sys_DoubleTime() - t0) * 1000.0);
        return true;
    }
    char tex[16];
    {
        QVR_CARVE_PERF(Cut);
        pickTexture(job.p, tex);
        (void)deform::carveWorld(job.p.shape, 1, st, false, true, &job.p.facets);
    }
    state.stats.cutMs   = (Sys_DoubleTime() - t0) * 1000.0;
    state.stats.worstMs = za::max(state.stats.worstMs, state.stats.cutMs);
    if (st.made < 0)
    {
        ++state.stats.refused; // the pieces did not fit (said on the console): nothing cut
        return true;
    }
    if (st.cut == 0)
    {
        return true; // nothing breakable reached (bedrock only)
    }
    ++state.stats.carved;
    state.stats.pieces += st.made - st.cut;
    state.stats.cut += st.cut;
    state.stats.made += st.made;
    state.last    = job.p;
    state.hasLast = true;
    if (tex[0])
    {
        // (each remote client throws its own: the cut's record carries it, vr_geomod_net.cpp)
        const glm::dvec3 open = job.p.centre - job.p.normal * (job.p.radius * standOff);
        geomodnet::noteRubble(tex, glm::vec3{open}, glm::vec3{job.p.normal}, static_cast<float>(job.p.radius), job.p.seed);
    }
    // The rubble thrown the next frame (geomodperf2: its model of a texture made the first time, a frame of its own).
    q_strlcpy(job.rubbleTexture, tex, sizeof(job.rubbleTexture));
    job.step = 4;
    return false;
}

} // namespace

Plan plan(const glm::dvec3& hit, const glm::dvec3& normal, double radius, double roughness)
{
    Plan p;
    p.normal = glm::length(normal) > 1e-6 ? glm::normalize(normal) : glm::dvec3{0.0, 0.0, 1.0};
    p.radius = radius;
    p.centre = hit + p.normal * (radius * standOff);
    // The seed: the place (quarter units), the surface's way, the size -- nothing else, so the same blast is the
    // same crater.
    const int key[7] = {static_cast<int>(glm::floor(hit.x * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(hit.y * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(hit.z * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.x * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.y * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.z * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(radius * 4.0 + 0.5))};
    p.seed           = hashInts(key, 7);
    za::U32 s        = p.seed;
    roughness        = za::clamp(roughness, 0.0, 1.0);
    // Facets: a Fibonacci sphere's directions (any count, evenly spread), fewer for small blasts, turned at random.
    const int        n    = za::clamp(static_cast<int>(6.0 + radius * 0.25 + 0.5), 12, 24);
    const glm::dmat3 turn = randomTurn(s);
    const double     gold = 2.39996322972865332; // the golden angle
    for (int i = 0; i < n; ++i)
    {
        const double     z = 1.0 - 2.0 * (i + 0.5) / n;
        const double     r = glm::sqrt(za::max(0.0, 1.0 - z * z));
        const glm::dvec3 d = turn * glm::dvec3{r * glm::cos(gold * i), r * glm::sin(gold * i), z};
        // The plane tangent to the ellipsoid (the sphere squashed along the normal): its support along d.
        const double k  = glm::dot(d, p.normal);
        const double sp = glm::sqrt(za::max(1e-9, 1.0 + (squash * squash - 1.0) * k * k));
        // Pushed in and out: rock broken off, a few facets cut deeper (a chunk gone).
        double jitter = draw(s, -0.22, 0.12);
        if (draw(s, 0.0, 1.0) < 0.2)
        {
            jitter -= 0.2;
        }
        deform::FacetPlane f;
        f.n = d;
        f.d = glm::dot(d, p.centre) + radius * sp * (1.0 + roughness * jitter);
        p.facets.pushBack(f);
    }
    // The sphere that holds it (what the carve reaches, the promoted box): its corners' farthest.
    brushes::Brush poly;
    for (const deform::FacetPlane& f : p.facets)
    {
        brushes::Face face;
        face.normal = f.n;
        face.dist   = f.d;
        poly.faces.pushBack(face);
    }
    double far = radius;
    brushes::forEachPolygon(poly,
                            [&](int, const glm::dvec3* pts, int cnt)
    {
        for (int i = 0; i < cnt; ++i)
        {
            far = za::max(far, glm::length(pts[i] - p.centre));
        }
    });
    p.shape.kind   = deform::ShapeKind::Sphere;
    p.shape.a      = p.centre;
    p.shape.b      = p.centre;
    p.shape.radius = far + 0.5;
    return p;
}

double radiusFor(float damage)
{
    const double r = static_cast<double>(damage) * damageToR * static_cast<double>(vr_geomod_explosion_scale.value);
    if (r < static_cast<double>(vr_geomod_blast_radius_min.value) || r <= 0.0)
    {
        return 0.0;
    }
    return za::min(r, static_cast<double>(vr_geomod_blast_radius_max.value));
}

const char* outcomeName(Outcome o)
{
    switch (o)
    {
        case Outcome::Queued:
            return "queued";
        case Outcome::Off:
            return "off";
        case Outcome::Small:
            return "small";
        case Outcome::NoSurface:
            return "no surface";
        case Outcome::BrushModel:
            return "brush model";
        case Outcome::Sky:
            return "sky";
        case Outcome::Full:
            return "full";
        case Outcome::Count:
            break;
    }
    return "?";
}

Outcome blast(edict_t* inflictor, float damage, const edict_t* ignore)
{
    if (!inflictor)
    {
        return Outcome::Off;
    }
    QVR_CARVE_PERF(Blast);
    const glm::vec3 origin{inflictor->v.origin[0], inflictor->v.origin[1], inflictor->v.origin[2]};
    const glm::vec3 velocity{inflictor->v.velocity[0], inflictor->v.velocity[1], inflictor->v.velocity[2]};
    const bool      on = vr_geomod_explosions.value != 0.f;
    deform::carveSphereAt(origin, false); // (the world-holes record only: on, the crater cuts the chunks too)
    const auto done = [](Outcome o)
    {
        ++state.stats.outcomes[static_cast<int>(o)];
        return o;
    };
    if (!on || !sv.active || !sv.worldmodel)
    {
        return done(Outcome::Off);
    }
    const double radius = radiusFor(damage);
    if (radius <= 0.0)
    {
        return done(Outcome::Small);
    }
    const progs::ServerVm vm;
    // A rocket that hit a door, a lift, a button: it is theirs (brush models are never carved).
    if (ignore && ignore != qcvm->edicts && static_cast<int>(ignore->v.solid) == SOLID_BSP &&
        brushes::ofEntity(NUM_FOR_EDICT(const_cast<edict_t*>(ignore))) == 0)
    {
        return done(Outcome::BrushModel);
    }
    glm::vec3 hit{}, normal{};
    bool      brushModel = false;
    if (!findSurface(origin, velocity, static_cast<float>(radius * reachShare), inflictor, hit, normal, brushModel))
    {
        return done(Outcome::NoSurface);
    }
    if (brushModel)
    {
        return done(Outcome::BrushModel);
    }
    Plan       p = plan(glm::dvec3{hit}, glm::dvec3{normal}, radius, static_cast<double>(vr_geomod_roughness.value));
    glm::dvec3 lo{}, hi{};
    deform::shapeBounds(p.shape, lo, hi);
    if (geomod::skyIn(lo - 8.0, hi + 8.0))
    {
        return done(Outcome::Sky);
    }
    const int reserve = za::max(0, static_cast<int>(vr_geomod_blast_reserve.value));
    if (brushes::capacity() - brushes::count() < reserve || geomod::boxCount() >= geomod::maxBoxes ||
        static_cast<int>(state.queue.size()) >= maxQueued)
    {
        return done(Outcome::Full);
    }
    Pending job;
    job.p = static_cast<Plan&&>(p);
    state.queue.pushBack(job);
    return done(Outcome::Queued);
}

void serverFrame()
{
    if (vr_geomod_explosions.value != 0.f && sv.active && sv.worldmodel)
    {
        geomod::prepare(); // (the map's classification on the pool, before its first blast needs it)
    }
    if (state.queue.empty())
    {
        return;
    }
    if (!sv.active || !sv.worldmodel)
    {
        state.queue.clear();
        return;
    }
    if (step(state.queue[0]))
    {
        state.queue.erase(state.queue.begin());
    }
}

void flush()
{
    while (!state.queue.empty() && sv.active)
    {
        serverFrame();
    }
}

int pending()
{
    return static_cast<int>(state.queue.size());
}

const Stats& stats()
{
    return state.stats;
}

void resetStats()
{
    state.stats = Stats{};
}

bool lastPlan(Plan& out)
{
    if (state.hasLast)
    {
        out = state.last;
    }
    return state.hasLast;
}

} // namespace qvr::blastcarve
