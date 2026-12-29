// vr_shock.cpp -- see vr_shock.hpp.
//
// Every arc is a jagged line (a few segments, each end but the last pushed off the straight line at
// random), drawn as a wide faint glow under a thin bright core, as Quad Damage's always were. They
// are reshaped every frame from the frame's number (the same in both eyes), and some flicker out.
// The effects are few at once (the surfaces: one a place, however many bolts go in there; kept a
// moment past the last).

#include "q_types.h"
#include "client_seat.h"
#include "vr_framestep.hpp"
#include "vr_hand.hpp"
#include "vr_random.hpp"
#include "vr_geom_closest.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_shock.hpp"
#include "vr_particle_events.hpp"
#include "vr_smoulder.hpp"
#include "vr_modelcollide.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_hands.hpp"
#include "vr_avatar.hpp"
#include "vr_flatplay.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_adgun.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_water.hpp"
#include "tunables/vr_tunables_misc_l.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_lines.hpp"
#include "vr_backend.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_hand.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_proto.h"
#include "vr_api_core.h"


namespace qvr::shock
{
namespace
{

// A lasting shock's arc walking over the body (KindBodyDeath): from a point of its surface (a triangle and where on it,
// so that it follows the body as it moves) to another near it, then on from there.
struct Crawler
{
    int    tri{-1}; // -1: not placed yet
    float  u{0.f}, v{0.f};
    int    next{-1}; // -1: not chosen yet
    float  nu{0.f}, nv{0.f};
    double hop{0.0}; // when it steps there (cl.time)
};
constexpr int maxCrawlers = 16;

struct Effect
{
    int       kind{KindSurface};
    int       seat{-1}; // a gun in a hand's (gunKey): the seat whose hand; -1: every seat's
    glm::vec3 org{0.f};
    float     radius{0.f};
    double    start{0.0};
    double    fresh{0.0};           // a lasting shock's last bolt (KindBodyDeath): it wears off from then
    double    until{0.0};           // 0: none
    const qmodel_t* model{nullptr}; // a body's (KindBody, KindBodyDeath): its model as first drawn (another: it is gone)
    int     arcs{0};                // a body's: the arcs drawn last frame (vr_shock_info)
    Crawler crawlers[maxCrawlers];  // a lasting shock's walking arcs
};

// The bodies' buffers (the client's frame: the main thread).
struct ShockScratch
{
    za::Vector<glm::vec3> tris;   // a body's triangles as drawn (frame, info_f)
    za::Vector<glm::vec3> arcPts; // the points of a body's arcs drawn this frame (vr_shock_info's measure)
    auto                  members()
    {
        return mem::list(tris, arcPts);
    }
};
mem::Scratch<ShockScratch> shockScratch{"shock"};

constexpr int maxEffects = 32; // (lasting shocks on a room's monsters, each hit's, the water's)
Effect        effects[maxEffects];

// The player struck by lightning (KindSelfHit; vr_shock_self_*): the first bolt of this shock and the last (cl.time),
// until when it crackles, how hard (by the damage: 0.5..1.5, the arcs' number), and last frame's arcs by part
// (vr_shock_self_info).
struct Struck
{
    double    start{0.0};
    double    last{0.0};
    double    until{0.0};
    float     power{0.f};
    float     damage{0.f}; // the last bolt's
    int       bolts{0};    // bolts in this shock
    int       hands{0}, forearms{0}, upperArms{0}, torso{0}, legs{0};
    int       kept{0};     // arcs not drawn: in front of the eyes (ViewKeep)
    bool      body{false}; // on the drawn body's joints (else round the hands and where the chest would be)
    glm::vec3 seen[2]{glm::vec3{0.f},
                      glm::vec3{0.f}}; // each hand's wrist: forward, right, up of the drawn view (vr_shock_self_info)
    glm::vec3 seenHand[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // and the hand, the same way
};

bool arcOverScene = false; // while drawing the arcs on your own hands and arms in flatscreen play (arc, ownArmArcs)
const glm::vec3* arcEye      = nullptr; // while drawing electrified water: arcs near this eye are thinned (arc)
constexpr float  arcEyeClear = 96.f;    // units from the eye inside which they thin out
int surfaceDraws = 0; // electrified water's effects drawn so far, a frame each (QC watershockdrawn: vr_waterzap_test)

// vr_shock_info: the next frame measures where the bodies' arcs lie against their surfaces (measureArcs); meanwhile
// arc() keeps its points in arcRecord.
bool                   measureNext = false;
za::Vector<glm::vec3>* arcRecord   = nullptr;

// The lightning's beams as CL_UpdateTEnts drew them (VR_BeamDrawn), by beam slot: Quad's arcs along them (vr_beam_arcs).
struct BeamSeen
{
    glm::vec3 a{0.f}, b{0.f};
    int       frame{-10}; // host_framecount it was drawn in
    int       hand{-1};   // local flatscreen lightning only
    entity_t* segments{}; // this seat's temp entities, valid only in that frame
    int       count{};
};

// What is a player's own: one of splitscreen's players struck, not all of them.
struct OwnShock
{
    // His own shock (KindSelf): from when, until when (cl.time).
    double          start{0.0};
    double          until{0.0};
    Struck          struck;
    PerHand<double> buzzAt;           // a crackling gun's hand: when its next buzz is due (frame: gunShake)
    PerHand<int>    buzzes;           // and the buzzes sent so far (vr_shock_info)
    BeamSeen        beams[MAX_BEAMS]; // as his client drew them
};
seat::PerSeat<OwnShock, seat::Lifetime::Client, seat::Replication::Local> ownShocks{"own shock"};

constexpr float beamArcSpacing = 24.f; // units of beam an arc at vr_beam_arcs 1
constexpr float beamArcClear   = 12.f; // units from the beam's start without arcs (the gun's muzzle)
constexpr int   maxBeamArcs    = 96;   // a beam's at most

// A frame's random numbers: 0..1, the same sequence for the same seed.
struct Random
{
    unsigned seed;

    float operator()()
    {
        return vrand::lcg01(seed);
    }

    glm::vec3 dir()
    {
        const float x = (*this)() - 0.5f, y = (*this)() - 0.5f, z = (*this)() - 0.5f;
        return glm::normalize(glm::vec3{x, y, z} + 1e-3f);
    }

    glm::vec3 flatDir()
    {
        const float a = (*this)() * 6.2831853f;
        return {za::cos(a), za::sin(a), 0.f};
    }
};

// A jagged arc from `a` to `target`: `segments`, each end but the last pushed off by up to `jitter` units (`flat`: only
// sideways and up, over a surface). `fade` dims it.
// `width` scales the lines (1: Quad's, on the arms); `lit`: a bright halo added onto the scene round it too (the world's
// arcs, seen from further); `scene`: hidden behind what is in front of it (lines::sceneLine; else drawn over all).
void arc(Random&          rnd,
         glm::vec3        a,
         const glm::vec3& target,
         int              segments,
         float            jitter,
         float            fade,
         bool             flat  = false,
         float            width = 1.f,
         bool             lit   = false,
         bool             scene = false)
{
    const auto      line     = arcOverScene ? lines::sceneOverLine : scene ? lines::sceneLine : lines::line;
    const auto      glowLine = scene ? lines::sceneGlow : lines::glow;
    const float     bright   = (0.6f + 0.4f * rnd()) * fade;
    const glm::vec4 core{0.75f, 0.85f, 1.f, 0.95f * bright};
    const glm::vec4 glow{0.3f, 0.45f, 1.f, 0.35f * bright};
    if (arcRecord)
    {
        arcRecord->pushBack(a);
    }
    for (int seg = 1; seg <= segments; seg++)
    {
        glm::vec3 b = glm::mix(a, target, static_cast<float>(seg) / static_cast<float>(segments));
        if (seg < segments)
        {
            if (flat)
            {
                b += rnd.flatDir() * (jitter * rnd());
                b.z += jitter * 0.15f * rnd();
            }
            else
            {
                b += rnd.dir() * jitter;
            }
        }
        const float w = arcEye ? width * za::clamp(glm::distance((a + b) * 0.5f, *arcEye) / arcEyeClear, 0.08f, 1.f) : width;
        if (lit)
        {
            const glm::vec4 halo{0.25f * bright, 0.4f * bright, 0.9f * bright, 1.f};
            glowLine(a, b, 1.2f * w, halo, halo);
        }
        line(a, b, 0.6f * w, glow, glow);
        line(a, b, 0.15f * w, core, core);
        if (arcRecord)
        {
            arcRecord->pushBack(b);
        }
        a = b;
    }
}

// The arcs on your own hands and forearms are drawn over all: the arms and the weapon held don't hide them. A headset does that
// in its UI pass (lines::line, stereo::drawUi); flatscreen play has no such pass, they would be queued and never drawn, so there
// they go over the scene instead (lines::sceneOverLine; archive/ROUND24.md, "The arcs on your arms on a flat screen").
void ownArmArcs(bool on)
{
    arcOverScene = on && flatplay::active();
}

// Where the arcs on a hand reach to: `past` beyond the tracked hand. Flatscreen play draws a hand away from s.pos (the stance's
// free hand, on the gun: vr_flatplay.cpp), so there, on from the wrist the body draws (or from s.pos, with no body).
[[nodiscard]] glm::vec3 ownFingers(const hands::State& s, int hand, const glm::vec3& wrist, const glm::vec3& dir, float past, float m2w)
{
    return flatplay::active() ? wrist + dir * (vr_shock_self_flat_hand.value * m2w)
                              : s.pos[hand] + hands::forward(s.rot[hand]) * past;
}

[[nodiscard]] float effectFade(double start, double until)
{
    const double now = cl.time;
    const float  in  = static_cast<float>(za::clamp((now - start) / 0.04, 0.0, 1.0));
    const float  out = static_cast<float>(za::clamp((until - now) / 0.12, 0.0, 1.0));
    return za::min(in, out);
}

// A flickering blue light over the effect.
void light(int index, const glm::vec3& at, float radius, float fade, Random& rnd)
{
    dlight_t* dl  = CL_AllocDlight(-(4200 + index));
    dl->origin[0] = at.x;
    dl->origin[1] = at.y;
    dl->origin[2] = at.z + 8.f;
    dl->radius    = radius * fade * (0.7f + 0.3f * rnd());
    dl->die       = static_cast<float>(cl.time + 0.05);
    dl->decay     = 0.f;
    dl->minlight  = 0.f;
    dl->color[0]  = 0.55f;
    dl->color[1]  = 0.7f;
    dl->color[2]  = 1.f;
}

constexpr float surfaceWideFrom = 200.f; // units off from the eye where electrified water's arcs start to widen

// Arcs over a liquid's surface: out from the point the beam goes in, branching, and a few crawling further out. In the
// scene's translucent pass (lines::sceneLine), as a beam's arcs: the view's other lines are the headset's UI pass only, so
// a flat screen never drew them (archive/ROUND24.md, "Lightning on water"). Above the waves (vr_water_waves), or they cut them.
void drawSurface(int index, const Effect& e, Random& rnd)
{
    const float fade = effectFade(e.start, e.until);
    if (fade <= 0.f)
    {
        return;
    }
    surfaceDraws++;
    const float reach = za::clamp(e.radius * 0.45f, 24.f, 160.f);
    if (vr_lg_water_arcs.value <= 0.f)
    {
        light(index, e.org, za::clamp(e.radius, 100.f, 300.f), fade, rnd);
        return;
    }
    const glm::vec3 o = e.org + glm::vec3{0.f, 0.f, 0.75f + za::max(0.f, vr_water_waves.value)};
    // Wider further off, to stay noticeable (a line's width is in world units).
    const glm::vec3 eye     = geom::vec(r_refdef.vieworg);
    const float     farther = za::clamp(glm::distance(e.org, eye) / surfaceWideFrom, 1.f, 3.f) * vr_lg_water_arcs.value;
    arcEye                  = &eye;
    for (int bolt = 0; bolt < 9; bolt++)
    {
        if (rnd() < 0.25f)
        {
            continue; // flicker
        }
        const glm::vec3 dir      = rnd.flatDir();
        const float     len      = reach * (0.3f + 0.7f * rnd());
        const glm::vec3 end      = o + dir * len;
        const int       segments = za::clamp(static_cast<int>(len / 10.f), 4, 14);
        arc(rnd, o, end, segments, za::max(3.f, len * 0.12f), fade, true, 2.5f * farther, true, true);
        if (rnd() < 0.6f)
        {
            const glm::vec3 from   = glm::mix(o, end, 0.3f + 0.5f * rnd());
            const glm::vec3 branch = glm::normalize(dir + rnd.flatDir() * 0.9f);
            arc(rnd, from, from + branch * (len * (0.2f + 0.3f * rnd())), 4, len * 0.08f, fade * 0.8f, true, 2.f * farther, true, true);
        }
    }
    for (int spark = 0; spark < 6; spark++) // loose sparks crawling over the water further out
    {
        if (rnd() < 0.4f)
        {
            continue;
        }
        const glm::vec3 at = o + rnd.flatDir() * (reach * (0.5f + 0.7f * rnd()));
        arc(rnd, at, at + rnd.flatDir() * (6.f + 10.f * rnd()), 3, 3.f, fade * 0.7f, true, 1.6f * farther, true, true);
    }
    // Arches leaping off the water: flat arcs close to a line seen at a glancing angle, these stand up from it.
    for (int leap = 0; leap < 7; leap++)
    {
        if (rnd() < 0.2f)
        {
            continue;
        }
        const glm::vec3 from = o + rnd.flatDir() * (reach * 0.8f * rnd());
        const glm::vec3 to   = from + rnd.flatDir() * (reach * (0.15f + 0.3f * rnd()));
        const glm::vec3 apex = glm::mix(from, to, 0.5f) + glm::vec3{0.f, 0.f, reach * (0.12f + 0.25f * rnd())};
        arc(rnd, from, apex, 4, 3.f, fade, false, 2.f * farther, true, true);
        arc(rnd, apex, to, 4, 3.f, fade, false, 2.f * farther, true, true);
    }
    arcEye = nullptr;
    light(index, e.org, za::clamp(e.radius, 100.f, 300.f), fade, rnd);
}

// Quad Damage's arcs along a lightning beam from `a` to `b`, round Quake's bolt models: short crackles hugging it here
// and there (as Quad's on the forearms, bigger), some longer ones running along it, a few out of where it strikes.
// Reshaped every frame; some flicker out.
void drawBeamArcs(int index, const glm::vec3& a, const glm::vec3& b)
{
    const float len    = glm::distance(a, b);
    const float amount = za::max(0.f, vr_beam_arcs.value);
    if (len < 1.f || amount <= 0.f)
    {
        return;
    }
    const glm::vec3 along  = (b - a) / len;
    const float     spread = za::clamp(vr_beam_arcs_spread.value, 0.5f, 128.f);
    const float     width  = za::clamp(vr_beam_arcs_width.value, 0.1f, 8.f);
    Random rnd{static_cast<unsigned>(host_framecount) * 2246822519u + static_cast<unsigned>(index) * 374761393u + 11u};
    const int   count = za::clamp(static_cast<int>(len / beamArcSpacing * amount + 0.5f), 1, maxBeamArcs);
    const float from0 = za::min(beamArcClear / len, 0.5f); // (not on the gun the beam comes out of)
    for (int bolt = 0; bolt < count; bolt++)
    {
        if (rnd() < 0.3f)
        {
            continue; // flicker
        }
        const glm::vec3 from  = glm::mix(a, b, from0 + (1.f - from0) * rnd()) + rnd.dir() * (spread * 0.3f * rnd());
        const float     reach = spread * (0.8f + 1.6f * rnd());
        const glm::vec3 dir   = glm::normalize(along * ((rnd() - 0.5f) * 1.6f) + rnd.dir());
        arc(rnd, from, from + dir * reach, 5, reach * 0.18f, 1.f, false, width, true, true);
    }
    // Longer ones along the beam, weaving round it.
    const int runs = za::clamp(static_cast<int>(len / (beamArcSpacing * 4.f) * amount + 0.5f), 0, maxBeamArcs / 4);
    for (int run = 0; run < runs; run++)
    {
        if (rnd() < 0.4f)
        {
            continue;
        }
        const float     t0 = from0 + (1.f - from0) * rnd();
        const float     t1 = za::min(1.f, t0 + (spread * (3.f + 5.f * rnd())) / len);
        const glm::vec3 p0 = glm::mix(a, b, t0) + rnd.dir() * (spread * 0.4f);
        const glm::vec3 p1 = glm::mix(a, b, t1) + rnd.dir() * (spread * 0.4f);
        arc(rnd, p0, p1, 8, spread * 0.5f, 0.9f, false, width, true, true);
    }
    // Out of where it strikes.
    for (int k = 0; k < 3; k++)
    {
        if (rnd() < 0.35f * amount)
        {
            const float reach = spread * (1.f + 1.5f * rnd());
            arc(rnd, b, b + glm::normalize(rnd.dir() - along * 0.5f) * reach, 5, reach * 0.2f, 1.f, false, width, true, true);
        }
    }
}

} // namespace

bool sameBody(const qmodel_t* a, const qmodel_t* b)
{
    const char*     ha = ZA_STRCHR(a->name, '#');
    const char*     hb = ZA_STRCHR(b->name, '#');
    const za::SizeT la = ha ? static_cast<za::SizeT>(ha - a->name) : ZA_STRLEN(a->name);
    const za::SizeT lb = hb ? static_cast<za::SizeT>(hb - b->name) : ZA_STRLEN(b->name);
    return la == lb && !ZA_STRNCMP(a->name, b->name, la);
}

namespace
{

// A gun in this client's hand crackling (KindGunShock): its effect's "entity" is gunKey - the hand, its arcs smaller.
constexpr int     gunKey     = -1000;
constexpr float   gunArcSize = 0.35f; // (a gun is a few hands long: a body's arcs would dwarf it)
[[nodiscard]] int gunHandOf(int num)
{
    return num <= gunKey && num >= gunKey - 1 ? gunKey - num : -1;
}

// A body's surface as drawn now (KindBody, KindBodyDeath): its triangles into `tris`; false if it is not there to draw
// on (gone, out of the last update; another model in its slot now: the effect ends). A gun in a hand (gunKey): the
// gun as drawn there (none drawn: nothing this frame; another gun: the effect ends). `runs`: a body's effect may end
// (the frame's first seat to draw it; for the others it is not drawn).
[[nodiscard]] bool bodyTriangles(Effect& e, za::Vector<glm::vec3>& tris, bool runs)
{
    const int num = static_cast<int>(e.radius);
    if (const int hand = gunHandOf(num); hand >= 0)
    {
        const view::ViewEntity* ve = view::heldWeapon(hand);
        if (!ve)
        {
            return false;
        }
        if (!e.model)
        {
            e.model = ve->ent.model;
        }
        else if (e.model != ve->ent.model && !view::sameGun(e.model, ve->ent.model))
        {
            e.until = 0.0; // (another gun in that hand now)
            return false;
        }
        return modelcollide::drawnTriangles(ve->ent, num, tris) && tris.size() >= 3;
    }
    if (num <= 0 || num >= cl.num_entities)
    {
        return false;
    }
    const entity_t& ent = cl_entities[num];
    if (!ent.model || ent.msgtime < cl.mtime[0] - 0.001)
    {
        return false;
    }
    if (!e.model)
    {
        e.model = ent.model;
    }
    else if (e.model != ent.model && !sameBody(e.model, ent.model))
    {
        e.until = runs ? 0.0 : e.until; // (gibbed, or removed and its slot taken: not this body any more)
        return false;
    }
    return modelcollide::drawnTriangles(ent, num, tris) && tris.size() >= 3;
}

// Which way a body's triangles face: +1 if their winding's normals point out of it, -1 if in (Quake's models wind
// them clockwise as seen from outside: in), from where they face against its middle.
[[nodiscard]] float outwardSign(const za::Vector<glm::vec3>& tris)
{
    glm::vec3 mid{0.f};
    for (const glm::vec3& p : tris)
    {
        mid += p;
    }
    mid /= static_cast<float>(za::max<za::SizeT>(tris.size(), 1));
    float facing = 0.f;
    for (za::SizeT i = 0; i + 2 < tris.size(); i += 3)
    {
        const glm::vec3 centre = (tris[i] + tris[i + 1] + tris[i + 2]) / 3.f;
        facing += glm::dot(glm::cross(tris[i + 1] - tris[i], tris[i + 2] - tris[i]), centre - mid);
    }
    return facing < 0.f ? -1.f : 1.f;
}

// The point at `u` `v` on triangle `tri` of `tris` and the way out of the body there (`outward`: outwardSign); false on
// a degenerate one.
[[nodiscard]] bool surfaceAt(const za::Vector<glm::vec3>& tris,
                             za::SizeT                    tri,
                             float                        u,
                             float                        v,
                             float                        outward,
                             glm::vec3&                   at,
                             glm::vec3&                   out)
{
    const glm::vec3 a = tris[tri * 3], b = tris[tri * 3 + 1], c = tris[tri * 3 + 2];
    const glm::vec3 cross = glm::cross(b - a, c - a);
    const float     area  = glm::length(cross);
    if (area < 1e-5f)
    {
        return false;
    }
    at  = a + (b - a) * u + (c - a) * v;
    out = cross * (outward / area);
    return true;
}

// A random place on a random triangle of `tris` (`count` of them): its triangle and where on it.
void randomPlace(Random& rnd, za::SizeT count, int& tri, float& u, float& v)
{
    tri = static_cast<int>(za::min(static_cast<za::SizeT>(rnd() * static_cast<float>(count)), count - 1));
    u   = rnd();
    v   = rnd();
    if (u + v > 1.f)
    {
        u = 1.f - u;
        v = 1.f - v;
    }
}

// A point on a random triangle of `tris` and the way out of the body there; false on a degenerate one.
[[nodiscard]] bool surfacePoint(Random& rnd, const za::Vector<glm::vec3>& tris, float outward, glm::vec3& at, glm::vec3& out)
{
    int   tri;
    float u, v;
    randomPlace(rnd, tris.size() / 3, tri, u, v);
    return surfaceAt(tris, static_cast<za::SizeT>(tri), u, v, outward, at, out);
}

// The lasting shock's arcs off the body's surface (units).
constexpr float bodyArcLift  = 1.5f; // their feet off the skin (a crackle's: up to as much again)
constexpr float bodyArcBow   = 0.2f; // a long arc's middle out off the body, x its length
constexpr float crawlStep    = 11.f; // a walking arc's step over the body (crawlStepMin..crawlStepMax)
constexpr float crawlStepMin = 5.f, crawlStepMax = 20.f;

// An arc from `a` (out of the body along `na`) to `b` (along `nb`) bowing out between them by `bow` units: it stays
// off the body where the straight line would cut through it (an arm to the chest, round a shoulder).
void bodyArc(Random&          rnd,
             const glm::vec3& a,
             const glm::vec3& na,
             const glm::vec3& b,
             const glm::vec3& nb,
             float            bow,
             float            fade,
             float            width)
{
    const float len     = glm::distance(a, b);
    glm::vec3   outMid  = na + nb;
    const float m       = glm::length(outMid);
    outMid              = m > 1e-3f ? outMid / m : na;
    const glm::vec3 mid = (a + b) * 0.5f + outMid * bow;
    arc(rnd, a, mid, 3, len * 0.1f, fade, false, width, true, true);
    arc(rnd, mid, b, 3, len * 0.1f, fade, false, width, true, true);
}

// Lightning's lasting shock on a body it struck (KindBodyDeath; alive or dead, carried over its death): Quad Damage's
// arcs crawling over it as over the arms, lifted off the skin to be seen: arcs walking over it from point to point
// (crawlers), short crackles springing off it, now and then a longer one across it, limb to limb; fewer and fainter
// as the shock wears off, with a flickering blue light. Returns the arcs drawn.
// `size`: its arcs' lengths, steps and lift (a gun's smaller: gunArcSize).
int drawBodyDeath(int index, Effect& e, const za::Vector<glm::vec3>& tris, Random& rnd, float size)
{
    const float lift      = bodyArcLift * size;
    const float lineWidth = 0.3f + 0.7f * size;
    const float amount    = za::max(0.f, vr_shock_arcs.value);
    if (amount <= 0.f)
    {
        return 0;
    }
    const double    now     = cl.time;
    const za::SizeT count   = tris.size() / 3;
    const float     outward = outwardSign(tris);
    const float     k     = static_cast<float>(za::clamp((e.until - now) / za::max(0.1, e.until - e.fresh), 0.0, 1.0));
    const float     fade  = effectFade(e.start, e.until) * (0.45f + 0.55f * k);
    const bool      surge = rnd() < 0.15f + 0.25f * k; // a jolt: more of them, brighter
    int             drawn = 0;
    glm::vec3       centre{0.f};
    int             around = 0;

    // Walking arcs: each from where it stands to a point near it, moving on every few hundredths of a second.
    const int walkers = za::min(maxCrawlers, static_cast<int>((5.f + 4.f * k) * amount + 0.5f));
    for (int c = 0; c < walkers; c++)
    {
        Crawler& w = e.crawlers[c];
        if (w.tri < 0 || w.tri >= static_cast<int>(count) || w.next >= static_cast<int>(count))
        {
            randomPlace(rnd, count, w.tri, w.u, w.v);
            w.next = -1;
        }
        if (w.next >= 0 && now >= w.hop)
        {
            w.tri  = w.next;
            w.u    = w.nu;
            w.v    = w.nv;
            w.next = -1;
        }
        glm::vec3 a, na;
        if (!surfaceAt(tris, static_cast<za::SizeT>(w.tri), w.u, w.v, outward, a, na))
        {
            w.tri = -1;
            continue;
        }
        if (w.next < 0)
        {
            // The next step: of a few places tried, the one nearest a step away.
            float best = 1e30f;
            for (int tries = 0; tries < 8; tries++)
            {
                int   tri;
                float u, v;
                randomPlace(rnd, count, tri, u, v);
                glm::vec3 b, nb;
                if (!surfaceAt(tris, static_cast<za::SizeT>(tri), u, v, outward, b, nb))
                {
                    continue;
                }
                const float d    = glm::distance(a, b);
                const float miss = (d < crawlStepMin * size || d > crawlStepMax * size ? 100.f : 0.f) +
                                   za::abs(d - crawlStep * size);
                if (miss < best)
                {
                    best   = miss;
                    w.next = tri;
                    w.nu   = u;
                    w.nv   = v;
                }
            }
            w.hop = now + 0.04 + 0.08 * rnd();
            if (w.next < 0)
            {
                continue;
            }
        }
        glm::vec3 b, nb;
        if (!surfaceAt(tris, static_cast<za::SizeT>(w.next), w.nu, w.nv, outward, b, nb))
        {
            w.next = -1;
            continue;
        }
        centre += a;
        around++;
        if (rnd() < 0.12f)
        {
            continue; // flicker
        }
        const float len = glm::distance(a, b);
        bodyArc(rnd, a + na * lift, na, b + nb * lift, nb, lift + len * bodyArcBow, fade * (surge ? 1.f : 0.9f), lineWidth);
        drawn++;
    }

    // Crackles springing off the skin, as Quad's over the forearms, out from it at a slant (5..12 units long).
    const int crawl = static_cast<int>((8.f + 14.f * k) * amount * (surge ? 1.5f : 1.f) + 0.5f);
    for (int bolt = 0; bolt < crawl; bolt++)
    {
        glm::vec3 at, out;
        if (!surfacePoint(rnd, tris, outward, at, out))
        {
            continue;
        }
        centre += at;
        around++;
        if (rnd() < 0.25f)
        {
            continue; // flicker
        }
        glm::vec3 along = rnd.dir();
        along -= out * glm::dot(along, out);
        const float     len  = (5.f + 7.f * rnd()) * size;
        const glm::vec3 from = at + out * (lift * (1.f + rnd()));
        const glm::vec3 to   = from + glm::normalize(along + out * (0.6f + 0.6f * rnd()) + 1e-3f) * len;
        arc(rnd, from, to, 5, len * 0.15f, fade * (surge ? 1.f : 0.85f), false, 0.9f * lineWidth, true, true);
        drawn++;
    }
    // Longer ones across the body, from one part to another not far off, bowing out over it.
    const int across = static_cast<int>((1.f + 3.f * k) * amount * (surge ? 2.f : 1.f) + 0.5f);
    for (int bolt = 0; bolt < across; bolt++)
    {
        glm::vec3 a, na, b, nb;
        if (!surfacePoint(rnd, tris, outward, a, na) || !surfacePoint(rnd, tris, outward, b, nb) || rnd() < 0.35f)
        {
            continue;
        }
        const float len = glm::distance(a, b);
        if (len < 6.f * size || len > 40.f * size)
        {
            continue;
        }
        bodyArc(rnd, a + na * lift, na, b + nb * lift, nb, lift + len * bodyArcBow, fade, lineWidth);
        drawn++;
    }
    if (around > 0)
    {
        light(index,
              centre / static_cast<float>(around),
              (60.f + 90.f * k) * (surge ? 1.3f : 1.f) * (0.5f + 0.5f * size),
              fade,
              rnd);
    }
    return drawn;
}

// Arcs out from a point in the liquid, every way (the shock's source).
void drawBurst(int index, const Effect& e, Random& rnd)
{
    const float fade = effectFade(e.start, e.until);
    if (fade <= 0.f)
    {
        return;
    }
    const float reach = za::clamp(e.radius * 0.3f, 16.f, 110.f);
    for (int bolt = 0; bolt < 10; bolt++)
    {
        if (rnd() < 0.3f)
        {
            continue;
        }
        const float len = reach * (0.3f + 0.7f * rnd());
        arc(rnd,
            e.org,
            e.org + rnd.dir() * len,
            za::clamp(static_cast<int>(len / 10.f), 4, 10),
            len * 0.1f,
            fade,
            false,
            2.5f,
            true,
            true);
    }
    light(index, e.org, za::clamp(e.radius, 120.f, 320.f), fade, rnd);
}

// The player shocked: a flickering blue flash over the view (Quake's colour shift, as the pickup flash), a few arcs in
// front of the eyes, arcs over the hands and forearms (thicker than Quad's) and round the body.
void drawSelf(const OwnShock& own, const hands::State& s, Random& rnd)
{
    const double now = cl.time;
    if (now >= own.until)
    {
        return;
    }
    const float k = static_cast<float>(za::clamp((own.until - now) / za::max(0.05, own.until - own.start), 0.0, 1.0));
    const float flash = za::clamp(vr_lg_water_flash.value, 0.f, 1.f);

    if (flash > 0.f)
    {
        cshift_t& shift     = cl.cshifts[CSHIFT_BONUS];
        shift.destcolor[0]  = 150;
        shift.destcolor[1]  = 185;
        shift.destcolor[2]  = 255;
        const float percent = flash * (0.35f + 0.65f * k) * (rnd() < 0.25f ? 8.f : 25.f + 35.f * rnd());
        shift.percent       = za::max(shift.percent, percent);
    }

    if (!s.valid)
    {
        return;
    }
    armArcs(s, rnd.seed ^ 0x5bd1e995u, 5 + static_cast<int>(7.f * k), 0.2f + 0.5f * k);
    const float m2w = units::metresToUnits() * units::bodyScale();

    // Round the body: the chest down to the hips, under the head.
    const glm::vec3 up{0.f, 0.f, 1.f};
    for (int bolt = 0; bolt < 6; bolt++)
    {
        if (rnd() < 0.35f + 0.4f * (1.f - k))
        {
            continue;
        }
        const glm::vec3 around = rnd.flatDir();
        const glm::vec3 a      = s.head - up * ((0.3f + 0.45f * rnd()) * m2w) + around * (0.16f * m2w);
        arc(rnd, a, a + rnd.dir() * ((0.06f + 0.1f * rnd()) * m2w), 5, 0.015f * m2w, k);
    }

    // In front of the eyes: across the view, near (a third of a metre).
    if (flash > 0.f)
    {
        glm::vec3 fwd, right, vup;
        hands::angleVectors(s.headAngles, fwd, right, vup);
        const glm::vec3 centre = s.head + fwd * (0.35f * m2w);
        const int       bolts  = static_cast<int>(3.f * flash * k + 0.5f);
        for (int bolt = 0; bolt < bolts; bolt++)
        {
            if (rnd() < 0.4f)
            {
                continue;
            }
            const glm::vec3 a = centre + right * ((rnd() - 0.5f) * 0.5f * m2w) + vup * ((rnd() - 0.5f) * 0.4f * m2w);
            const glm::vec3 b = a + (right * (rnd() - 0.5f) + vup * (rnd() - 0.5f)) * (0.25f * m2w);
            arc(rnd, a, b, 6, 0.02f * m2w, k * flash, false, 0.5f);
        }
    }
}

// ---- Lightning on you (KindSelfHit): the player struck by a bolt ----

// How much of an arc from `a` to `b` is shown, for comfort: none right in front of the eyes, dimmer near the middle of
// the view (the hands looked at stay lit), all elsewhere.
struct ViewKeep
{
    glm::vec3 eye{0.f};
    glm::vec3 fwd{1.f, 0.f, 0.f};
    float     m2w{1.f};

    [[nodiscard]] float operator()(const glm::vec3& a, const glm::vec3& b) const
    {
        float           keep      = 1.f;
        const glm::vec3 points[3] = {a, b, (a + b) * 0.5f};
        for (const glm::vec3& p : points)
        {
            const glm::vec3 d    = p - eye;
            const float     dist = glm::length(d);
            if (dist < 0.12f * m2w)
            {
                return 0.f;
            }
            const float c      = glm::dot(d / dist, fwd);
            const float middle = glm::smoothstep(0.906f, 0.978f, c);                   // 25..12 degrees off the middle
            const float face   = 1.f - glm::smoothstep(0.25f * m2w, 0.4f * m2w, dist); // the face's
            keep               = za::min(keep, 1.f - middle * (face + (1.f - face) * 0.4f));
        }
        return keep;
    }
};

// Arcs springing off a limb's skin: the limb from `a` to `b` (its axis), `radius` round it (the torso: `side` its left
// to right, `depth` front to back; else round), `bolts` of them at random along it, 4..10 cm long, over and along it.
// `scene`: hidden behind what is in front of it. How many were drawn; `kept` counts those kept off the view.
int limbArcs(Random&          rnd,
             const ViewKeep&  keep,
             const glm::vec3& a,
             const glm::vec3& b,
             float            radius,
             int              bolts,
             float            fade,
             bool             scene,
             int&             kept,
             const glm::vec3* side  = nullptr,
             float            depth = 0.f)
{
    const float     m2w   = keep.m2w;
    const glm::vec3 axis  = b - a;
    const float     len   = glm::length(axis);
    const glm::vec3 along = len > 1e-4f ? axis / len : glm::vec3{0.f, 0.f, 1.f};
    int             drawn = 0;
    for (int bolt = 0; bolt < bolts; bolt++)
    {
        if (rnd() < 0.3f)
        {
            continue; // flicker
        }
        const glm::vec3 p = glm::mix(a, b, rnd());
        glm::vec3       out;
        float           reach = radius;
        if (side)
        {
            const float     t     = rnd() * 6.2831853f;
            const glm::vec3 front = glm::normalize(glm::cross(along, *side));
            out                   = *side * za::cos(t) + front * za::sin(t);
            reach                 = glm::length(glm::vec2{radius * za::cos(t), depth * za::sin(t)});
        }
        else
        {
            out = rnd.dir();
            out -= along * glm::dot(out, along);
            if (glm::length(out) < 1e-3f)
            {
                continue;
            }
            out = glm::normalize(out);
        }
        const glm::vec3 from  = p + out * (reach * (1.05f + 0.2f * rnd()));
        const glm::vec3 dir   = glm::normalize(rnd.dir() + out * 0.6f + along * ((rnd() - 0.5f) * 1.5f));
        const glm::vec3 to    = from + dir * ((0.04f + 0.06f * rnd()) * m2w);
        const float     shown = arcOverScene ? 1.f : keep(from, to); // (a flat screen has no eyes to keep them off)
        if (shown <= 0.f)
        {
            kept++;
            continue;
        }
        arc(rnd, from, to, 5, 0.012f * m2w, fade * shown, false, 1.f, false, scene);
        drawn++;
    }
    return drawn;
}

// The player struck by lightning: Quad Damage's arcs over the hands and forearms (drawn over all, as Quad's), the upper
// arms, the torso and the legs of the drawn body (hidden behind what is in front of them), fewer as it wears off; a
// soft flickering blue light round the body. No flash over the view, and none right in front of the eyes (ViewKeep).
void drawStruck(Struck& own, const hands::State& s, unsigned seed)
{
    own.hands = own.forearms = own.upperArms = own.torso = own.legs = own.kept = 0;
    const double now                                                           = cl.time;
    if (now >= own.until || vr_shock_self_time.value <= 0.f || !s.valid)
    {
        return;
    }
    Random      rnd{seed};
    const float in   = static_cast<float>(za::clamp((now - own.start) / 0.04, 0.0, 1.0));
    const float k    = static_cast<float>(za::clamp((own.until - now) / za::max(0.05, own.until - own.last), 0.0, 1.0));
    const float fade = in * za::min(1.f, k * 4.f); // (out over its last quarter)
    const float many = za::max(0.f, vr_shock_self_arcs.value) * own.power * (0.35f + 0.65f * k);
    const auto  count = [&](float n) { return static_cast<int>(n * many + rnd()); };

    avatar::Skeleton sk;
    own.body = avatar::skeleton(sk);
    ViewKeep keep;
    keep.eye = s.head;
    keep.m2w = own.body ? sk.m2w : units::metresToUnits() * units::bodyScale();
    {
        glm::vec3 right, up;
        hands::angleVectors(s.headAngles, keep.fwd, right, up);
    }
    const float m2w = keep.m2w;

    // The hands and forearms (drawn over all, as Quad's: the arms, the weapon held don't hide them).
    for (int hand = 0; hand < 2; hand++)
    {
        glm::vec3 wrist = s.pos[hand];
        glm::vec3 dir   = hands::forward(s.rot[hand]);
        if (glm::vec3 w, d; avatar::forearm(hand, w, d))
        {
            wrist = w;
            dir   = glm::normalize(d);
        }
        const glm::vec3 elbow   = own.body ? sk.elbow[hand] : wrist - dir * (0.26f * m2w);
        const glm::vec3 fingers = ownFingers(s, hand, wrist, dir, 0.09f * m2w, m2w);
        ownArmArcs(true);
        {
            glm::vec3 viewFwd, viewRight, viewUp;
            hands::angleVectors(geom::vec(r_refdef.viewangles), viewFwd, viewRight, viewUp);
            const glm::vec3 d  = wrist - geom::vec(r_refdef.vieworg);
            own.seen[hand]     = {glm::dot(d, viewFwd), glm::dot(d, viewRight), glm::dot(d, viewUp)};
            const glm::vec3 dh = s.pos[hand] - geom::vec(r_refdef.vieworg);
            own.seenHand[hand] = {glm::dot(dh, viewFwd), glm::dot(dh, viewRight), glm::dot(dh, viewUp)};
        }
        // (A flat screen shows one hand and little arm, at most: more on them. A headset's number as it was.)
        const float armMore = flatplay::active() ? za::max(0.f, vr_shock_self_flat_arcs.value) : 1.f;
        own.hands += limbArcs(rnd, keep, wrist, fingers, 0.03f * m2w, count(3.f * armMore), fade, false, own.kept);
        own.forearms += limbArcs(rnd, keep, elbow, wrist, 0.04f * m2w, count(4.f * armMore), fade, false, own.kept);
        if (rnd() < 0.35f * own.power * k)
        {
            // A longer one jumping between the fingers and the elbow (as Quad's).
            const glm::vec3 a = fingers + rnd.dir() * (0.02f * m2w);
            const glm::vec3 b = glm::mix(wrist, elbow, 0.5f + 0.5f * rnd()) + rnd.dir() * (0.04f * m2w);
            if (const float shown = arcOverScene ? 1.f : keep(a, b); shown > 0.f)
            {
                arc(rnd, a, b, 8, 0.02f * m2w, fade * shown);
                own.forearms++;
            }
            else
            {
                own.kept++;
            }
        }
        ownArmArcs(false);
        if (own.body)
        {
            own.upperArms += limbArcs(rnd, keep, sk.shoulder[hand], sk.elbow[hand], 0.05f * m2w, count(2.f), fade, true, own.kept);
        }
    }

    // The torso (the drawn body's, shoulders to hips; else where the chest would be, under the head) and the legs.
    glm::vec3 top, bottom, side;
    if (own.body)
    {
        top    = (sk.shoulder[0] + sk.shoulder[1]) * 0.5f;
        bottom = (sk.hip[0] + sk.hip[1]) * 0.5f;
        side   = sk.shoulder[1] - sk.shoulder[0]; // (left to right: HAND_OFF, HAND_MAIN)
    }
    else
    {
        const glm::vec3 up{0.f, 0.f, 1.f};
        top    = s.head - up * (0.25f * m2w);
        bottom = s.head - up * (0.75f * m2w);
        glm::vec3 fwd, vup;
        hands::angleVectors({0.f, s.headAngles.y, 0.f}, fwd, side, vup);
    }
    const glm::vec3 spine = glm::normalize(bottom - top + glm::vec3{0.f, 0.f, -1e-4f});
    side -= spine * glm::dot(side, spine);
    if (glm::length(side) > 1e-3f)
    {
        side = glm::normalize(side);
        own.torso += limbArcs(rnd, keep, top, bottom, 0.16f * m2w, count(own.body ? 8.f : 4.f), fade, true, own.kept, &side, 0.1f * m2w);
    }
    if (own.body && sk.legs)
    {
        for (int leg = 0; leg < 2; leg++)
        {
            own.legs += limbArcs(rnd, keep, sk.hip[leg], sk.knee[leg], 0.07f * m2w, count(3.f), fade, true, own.kept);
            own.legs += limbArcs(rnd, keep, sk.knee[leg], sk.ankle[leg], 0.05f * m2w, count(2.f), fade, true, own.kept);
        }
    }

    // A soft flickering blue light round the body (no flash over the view).
    if (const float light = za::clamp(vr_shock_self_light.value, 0.f, 1.f); light > 0.f)
    {
        dlight_t*       dl = CL_AllocDlight(-4190);
        const glm::vec3 at = glm::mix(top, bottom, 0.3f);
        dl->origin[0]      = at.x;
        dl->origin[1]      = at.y;
        dl->origin[2]      = at.z;
        dl->radius         = (60.f + 90.f * own.power) * light * fade * (0.75f + 0.25f * rnd());
        dl->die            = static_cast<float>(cl.time + 0.05);
        dl->decay          = 0.f;
        dl->minlight       = 0.f;
        dl->color[0]       = 0.55f;
        dl->color[1]       = 0.7f;
        dl->color[2]       = 1.f;
    }
}

// Struck by a bolt of `damage`: the arcs on you go on (or start), for longer the harder it was.
void struckBy(const SeatCtx& ctx, float damage)
{
    const float base = vr_shock_self_time.value;
    if (base <= 0.f || damage <= 0.f)
    {
        return;
    }
    Struck&      own      = ownShocks.get(ctx).struck;
    const double now      = cl.time;
    const float  duration = base * za::clamp(za::sqrt(damage / 10.f), 0.5f, 3.f);
    const float  power    = za::clamp(0.5f + damage / 40.f, 0.5f, 1.5f);
    if (now >= own.until)
    {
        own       = Struck{};
        own.start = now;
    }
    own.last   = now;
    own.until  = za::max(own.until, now + duration);
    own.power  = za::max(own.power, power);
    own.damage = damage;
    own.bolts++;
}

// vr_shock_self_test [damage]: struck by a bolt of that much (10: a shambler's), as the QC would send it.
void selfTest(const SeatCtx& ctx)
{
    const float damage = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 10.f;
    struckBy(ctx, damage);
    const Struck& own = ownShocks.get(ctx).struck;
    Con_Printf("vr_shock_self_test: %.0f damage, %.2f s\n", damage, own.until > cl.time ? own.until - cl.time : 0.0);
}

// vr_shock_self_info: the arcs on you last frame, by part, and what is left.
void selfInfo(const SeatCtx& ctx)
{
    const Struck& own   = ownShocks.get(ctx).struck;
    const int     total = own.hands + own.forearms + own.upperArms + own.torso + own.legs;
    Con_Printf(
        "selfshock: arcs=%d hands=%d forearms=%d upperarms=%d torso=%d legs=%d kept=%d body=%d bolts=%d "
        "damage=%.0f power=%.2f remaining=%.2f\n",
        total,
        own.hands,
        own.forearms,
        own.upperArms,
        own.torso,
        own.legs,
        own.kept,
        own.body ? 1 : 0,
        own.bolts,
        own.damage,
        own.power,
        za::max(0.0, own.until - cl.time));
    // (Forward, right and up of the drawn view: where the arcs are anchored.)
    Con_Printf("selfshock: wrist off %.1f %.1f %.1f main %.1f %.1f %.1f\n",
               own.seen[HAND_OFF].x,
               own.seen[HAND_OFF].y,
               own.seen[HAND_OFF].z,
               own.seen[HAND_MAIN].x,
               own.seen[HAND_MAIN].y,
               own.seen[HAND_MAIN].z);
    Con_Printf("selfshock: hand off %.1f %.1f %.1f main %.1f %.1f %.1f\n",
               own.seenHand[HAND_OFF].x,
               own.seenHand[HAND_OFF].y,
               own.seenHand[HAND_OFF].z,
               own.seenHand[HAND_MAIN].x,
               own.seenHand[HAND_MAIN].y,
               own.seenHand[HAND_MAIN].z);
}

void add(const SeatCtx& ctx, int kind, const glm::vec3& org, float radius, float duration)
{
    const double now = cl.time;
    if (kind == KindSelf)
    {
        OwnShock& own = ownShocks.get(ctx);
        if (now >= own.until)
        {
            own.start = now;
        }
        own.until = za::max(own.until, now + duration);
        return;
    }

    // One a place: the next bolt going in there keeps it going.
    const bool body  = kind == KindBody || kind == KindBodyDeath;
    const int  owner = body && gunHandOf(static_cast<int>(radius)) >= 0 ? ctx.index() : -1;
    int        slot  = -1;
    for (int i = 0; i < maxEffects; i++)
    {
        const Effect& e = effects[i];
        if (e.until > now && e.kind == kind && e.seat == owner &&
            (body ? e.radius == radius : glm::distance(e.org, org) < 24.f))
        {
            slot = i;
            break;
        }
    }
    if (slot < 0)
    {
        double oldest = 1e30;
        for (int i = 0; i < maxEffects; i++)
        {
            if (effects[i].until <= now)
            {
                slot = i;
                break;
            }
            if (effects[i].until < oldest)
            {
                oldest = effects[i].until;
                slot   = i;
            }
        }
        effects[slot]       = Effect{};
        effects[slot].start = now;
        effects[slot].seat  = owner;
    }
    Effect& e = effects[slot];
    e.fresh   = now; // (a lasting shock struck again: wearing off from now)
    e.kind    = kind;
    e.org     = org;
    e.radius  = radius;
    e.until   = za::max(e.until > now ? e.until : 0.0, now + duration);
}

// vr_shock_test <kind> [radius] [duration]
void shockTest(const SeatCtx& ctx)
{
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        return;
    }
    const int   kind     = Cmd_Argc() > 1 ? CLAMP(0, Q_atoi(Cmd_Argv(1)), 2) : KindSelf;
    const float radius   = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : vr_lg_water_radius.value;
    const float duration = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : (kind == KindSurface ? 3.f : 1.f);

    vec3_t fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up); // the view's (the head's)
    glm::vec3 at{r_refdef.vieworg[0] + fwd[0] * 128.f, r_refdef.vieworg[1] + fwd[1] * 128.f, r_refdef.vieworg[2]};
    if (kind == KindSurface)
    {
        // Down to the liquid below the point ahead: its surface (to a unit).
        bool found = false;
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
        for (float down = 0.f; down < 1024.f; down += 4.f)
        {
            vec3_t    p{at.x, at.y, at.z - down};
            const int c = Mod_PointInLeaf(p, cl.worldmodel)->contents;
            if (c == CONTENTS_SOLID)
            {
                break;
            }
            if (worldtrace::isLiquid(c))
            {
                // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
                for (float fine = 0.f; fine < 4.f; fine += 1.f)
                {
                    vec3_t    q{at.x, at.y, at.z - down + 4.f - fine};
                    const int cq = Mod_PointInLeaf(q, cl.worldmodel)->contents;
                    if (worldtrace::isLiquid(cq))
                    {
                        at.z = q[2];
                        break;
                    }
                }
                found = true;
                break;
            }
        }
        if (!found)
        {
            Con_Printf("vr_shock_test: no liquid below the point ahead\n");
            return;
        }
    }
    Con_Printf("vr_shock_test: kind %d at %.0f %.0f %.0f, radius %.0f, %.1f s\n", kind, at.x, at.y, at.z, radius, duration);
    add(ctx, kind, at, radius, duration);
}

} // namespace

void projectileArcs(int ent, const glm::vec3& at, const glm::vec3& along)
{
    const float amount = za::clamp(vr_adgun_plasma_fx.value, 0.f, 3.f);
    if (amount <= 0.f)
    {
        return;
    }
    Random    rnd{static_cast<unsigned>(host_framecount) * 2654435761u + static_cast<unsigned>(ent) * 40503u + 7u};
    const int count = za::clamp(static_cast<int>(3.f * amount + 0.5f), 1, 9);
    for (int k = 0; k < count; k++)
    {
        if (rnd() < 0.3f)
        {
            continue; // flicker
        }
        const glm::vec3 from  = at + rnd.dir() * (1.5f + 2.f * rnd());
        const float     reach = 5.f + 7.f * rnd();
        const glm::vec3 dir   = glm::normalize(rnd.dir() - along * 0.7f + glm::vec3{1e-3f}); // (trailing back)
        arc(rnd, from, from + dir * reach, 4, reach * 0.25f, 1.f, false, 0.8f, true, true);
    }
}

namespace
{
constexpr float forearmLength = 0.26f; // metres

// The arcs on one hand and forearm: from the fingers along the wrist to the elbow (armArcs, otherArmArcs; bareHandArcs:
// to the palm).
void handArcs(Random& rnd, const glm::vec3& wrist, const glm::vec3& elbow, const glm::vec3& fingers, float m2w, int bolts, float longChance)
{
    for (int bolt = 0; bolt < bolts; bolt++)
    {
        if (rnd() < 0.3f)
        {
            continue; // flicker
        }
        const float along = rnd();
        glm::vec3   a     = along < 0.25f ? fingers : glm::mix(wrist, elbow, (along - 0.25f) / 0.75f);
        a += rnd.dir() * (0.03f * m2w);
        arc(rnd, a, a + rnd.dir() * ((0.04f + 0.06f * rnd()) * m2w), 5, 0.012f * m2w, 1.f);
    }
    if (rnd() < longChance)
    {
        arc(rnd,
            fingers + rnd.dir() * (0.02f * m2w),
            glm::mix(wrist, elbow, 0.5f + 0.5f * rnd()) + rnd.dir() * (0.03f * m2w),
            8,
            0.02f * m2w,
            1.f);
    }
}
} // namespace

void armArcs(const hands::State& s, unsigned seed, int bolts, float longChance)
{
    Random      rnd{seed};
    const float m2w = units::metresToUnits() * units::bodyScale();
    ownArmArcs(true);
    for (int hand = 0; hand < 2; hand++)
    {
        glm::vec3 wrist = s.pos[hand];
        glm::vec3 dir   = hands::forward(s.rot[hand]);
        if (glm::vec3 w, d; avatar::forearm(hand, w, d))
        {
            wrist = w;
            dir   = glm::normalize(d);
        }
        const glm::vec3 fingers = ownFingers(s, hand, wrist, dir, 0.05f * m2w, m2w);
        handArcs(rnd, wrist, wrist - dir * (forearmLength * m2w), fingers, m2w, bolts, longChance);
    }
    ownArmArcs(false);
}

void bareHandArcs(const glm::vec3& wrist, const glm::vec3& along, unsigned seed, int bolts, float longChance)
{
    Random      rnd{seed};
    const float m2w = units::metresToUnits() * units::bodyScale();
    ownArmArcs(true);
    handArcs(rnd, wrist, wrist + along * (0.1f * m2w), wrist + along * (0.15f * m2w), m2w, bolts, longChance);
    ownArmArcs(false);
}

void otherArmArcs(const glm::vec3 wrist[2], const glm::vec3 along[2], unsigned seed, int bolts, float longChance)
{
    Random      rnd{seed};
    const float m2w = units::metresToUnits();
    for (int hand = 0; hand < 2; hand++)
    {
        const float     n     = glm::length(along[hand]);
        const glm::vec3 dir   = n > 1e-4f ? along[hand] / n : glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 elbow = wrist[hand] - dir * (forearmLength * m2w);
        handArcs(rnd, wrist[hand], elbow, wrist[hand] + dir * (0.15f * m2w), m2w, bolts, longChance);
    }
}

void parse(const SeatCtx& ctx)
{
    const int kind = MSG_ReadByte();
    vec3_t    org;
    for (int i = 0; i < 3; i++)
    {
        org[i] = MSG_ReadCoord(cl.protocolflags);
    }
    const float radius   = static_cast<float>(MSG_ReadShort());
    const float duration = static_cast<float>(MSG_ReadByte()) / (quarterSeconds(kind) ? 4.f : 50.f);
    if (kind == KindSelfHit)
    {
        struckBy(ctx, radius); // (the damage)
        return;
    }
    if (CL_SeatFxRepeat() != 0 && kind != KindGunShock)
    {
        return; // (splitscreen: another drawn seat's client fed this arc or burn this frame: the arcs are shared)
    }
    if (kind == KindBurst && !msg_badread && (ctx.client().protocolflags & PRFL_QUAKEVR_CLIENT_FX))
    {
        particles::boltBurst({org[0], org[1], org[2]}, particles::Bolt::Discharge, particles::eventStamp(ctx));
    }
    if (kind == KindSmoulder || kind == KindDoused)
    {
        smoulder::burning(static_cast<int>(radius), duration, kind == KindDoused);
        return;
    }
    if (kind == KindGunShock)
    {
        // (A lasting shock over the gun in that hand: as a body's, keyed by the hand.)
        add(ctx,
            KindBodyDeath,
            {org[0], org[1], org[2]},
            static_cast<float>(gunKey - za::clamp(static_cast<int>(radius), 0, 1)),
            duration);
        return;
    }
    if (kind == KindBody || kind == KindBodyDeath)
    {
        smoulder::struck(static_cast<int>(radius)); // (the burns it leaves smoke a while: vr_smoulder.cpp)
    }
    add(ctx, kind, {org[0], org[1], org[2]}, radius, duration);
}

// Whether `p` is inside the closed surface `tris`: the most of three rays out of it cross it an odd number of times.
[[nodiscard]] bool insideSurface(const glm::vec3& p, const za::Vector<glm::vec3>& tris)
{
    constexpr glm::vec3 rays[3] = {{0.123f, 0.271f, 0.954f}, {0.913f, -0.311f, 0.264f}, {-0.402f, 0.817f, -0.413f}};
    int                 odd     = 0;
    for (const glm::vec3& d : rays)
    {
        int crossings = 0;
        for (za::SizeT i = 0; i + 2 < tris.size(); i += 3)
        {
            const glm::vec3 e1 = tris[i + 1] - tris[i], e2 = tris[i + 2] - tris[i];
            const glm::vec3 h   = glm::cross(d, e2);
            const float     det = glm::dot(e1, h);
            if (za::abs(det) < 1e-8f)
            {
                continue;
            }
            const glm::vec3 s = p - tris[i];
            const float     u = glm::dot(s, h) / det;
            if (u < 0.f || u > 1.f)
            {
                continue;
            }
            const glm::vec3 q = glm::cross(s, e1);
            const float     v = glm::dot(d, q) / det;
            if (v < 0.f || u + v > 1.f)
            {
                continue;
            }
            crossings += glm::dot(e2, q) / det > 0.f ? 1 : 0;
        }
        odd += crossings & 1;
    }
    return odd >= 2;
}

// vr_shock_info's measure: where entity `num`'s arcs drawn this frame (`count` points from `first` of arcPts) lie
// against its surface `tris`: how many inside it, their mean distance off it (outside +, inside -), the share at least
// 1 unit out.
void measureArcs(int num, const za::Vector<glm::vec3>& tris, za::SizeT first, za::SizeT count)
{
    const za::Vector<glm::vec3>& pts    = shockScratch.arcPts;
    int                          inside = 0, clear = 0;
    double                       sum = 0.0;
    for (za::SizeT i = first; i < first + count && i < pts.size(); i++)
    {
        const glm::vec3& p    = pts[i];
        float            best = 1e30f;
        for (za::SizeT t = 0; t + 2 < tris.size(); t += 3)
        {
            best = za::min(best, glm::distance(p, geom::closestOnTriangle(p, tris[t], tris[t + 1], tris[t + 2])));
        }
        const bool in = insideSurface(p, tris);
        inside += in ? 1 : 0;
        clear += !in && best >= 1.f ? 1 : 0;
        sum += in ? -best : best;
    }
    const float n = static_cast<float>(za::max<za::SizeT>(count, 1));
    Con_Printf("bodyshock-arcs: entity=%d points=%d inside=%.2f mean_out=%.2f clear1=%.2f\n",
               num,
               static_cast<int>(count),
               static_cast<float>(inside) / n,
               static_cast<float>(sum) / n,
               static_cast<float>(clear) / n);
}

// The steady gun aims the bolt in CL_UpdateTEnts. Only now is its model posed. Carry the near
// end with the actual muzzle, keeping the aim point, each segment's random roll and the server's trace.
void followMuzzle(int index, BeamSeen& beam)
{
    glm::vec3 handle, muzzle;
    if (view::heldWeaponLine(beam.hand, handle, muzzle))
    {
        const glm::vec3 line = beam.b - muzzle;
        vec3_t          angles, dir;
        geom::store(line, dir);
        VectorAngles(dir, angles);
        const float spacing = VR_BeamScale(beam.segments->model) * 30.f;
        const float step    = spacing / za::max(0.001f, glm::distance(beam.b, beam.a));
        for (int j = 0; j < beam.count; ++j)
        {
            entity_t& segment = beam.segments[j];
            geom::store(muzzle + line * (step * static_cast<float>(j)), segment.origin);
            segment.angles[PITCH] = -angles[PITCH]; // alias models pitch up
            segment.angles[YAW]   = angles[YAW];
        }
#ifndef QVR_NO_TESTS
        if (vr_flatplay_debug.value >= 2.f)
        {
            const glm::vec3 origin = geom::vec(beam.segments->origin);
            const glm::vec3 direction = hands::forward({-beam.segments->angles[PITCH], beam.segments->angles[YAW], 0.f});
            const glm::vec3 hit = origin + direction * glm::distance(origin, beam.b);
            Con_Printf("flatbolt: hand %d count %d offset %.4f gap %.4f aim %.4f\n",
                       beam.hand,
                       beam.count,
                       glm::distance(beam.a, muzzle),
                       glm::distance(origin, muzzle),
                       glm::distance(hit, beam.b));
        }
#endif
        beam.a = muzzle;
    }
    VR_BeamLights(index, beam.segments->model, &beam.a.x, &beam.b.x);
}

void frame(const SeatStep& own, const WorldStep* world, const hands::State& s)
{
    const int  seat = own.ctx().index();
    OwnShock&  mine = ownShocks.get(own.ctx());
    const bool runs = world != nullptr; // (the counts, a body's end: once a frame)
    QVR_PROFILE("shock arcs");

    // A crackling gun buzzes in its hand, a short pulse every 60 ms, fading with its arcs.
    for (const Hand hand : bothHands)
    {
        const float k = gunShake(hand);
        if (k <= 0.f || vr_enemygun_spent_haptics.value <= 0.f || vr_disablehaptics.value)
        {
            mine.buzzAt[hand] = 0.0;
            continue;
        }
        if (realtime < mine.buzzAt[hand])
        {
            continue;
        }
        mine.buzzAt[hand] = realtime + 0.06;
        if (Backend* be = seat::currentIsDesk() ? nullptr : backend()) // (the headset's hands are seat 0's)
        {
            be->haptic(hand, 0.04f, 120.f, za::clamp(k * vr_enemygun_spent_haptics.value, 0.f, 1.f));
            mine.buzzes[hand]++;
        }
    }

    Random rnd{static_cast<unsigned>(host_framecount) * 2246822519u + 7u};
    drawSelf(mine, s, rnd);
    drawStruck(mine.struck, s, rnd.seed ^ 0x2c1b3c6du); // (its own numbers: the others' as they were)
    const int viewFrame = qvr::seat::lastStepFrame(seat);
    for (int i = 0; i < MAX_BEAMS; i++)
    {
        BeamSeen& b = mine.beams[i];
        if (b.frame == viewFrame && b.hand >= 0 && b.count > 0)
        {
            followMuzzle(i, b);
        }
        if (viewFrame - b.frame <= 1) // (drawn this frame, or the last if the view comes first)
        {
            drawBeamArcs(i, b.a, b.b);
        }
    }
    const double now     = cl.time;
    const bool   measure = measureNext;
    const int    counted = surfaceDraws;
    measureNext          = false;
    for (int i = 0; i < maxEffects; i++)
    {
        Effect& e = effects[i];
        if (e.until <= now || (e.seat >= 0 && e.seat != seat))
        {
            continue;
        }
        if (e.kind == KindBody || e.kind == KindBodyDeath)
        {
            za::Vector<glm::vec3>& tris = shockScratch.tris;
            e.arcs                      = 0;
            if ((e.kind == KindBodyDeath && vr_shock_arcs.value <= 0.f) || !bodyTriangles(e, tris, runs))
            {
                continue;
            }
            shockScratch.arcPts.clear();
            arcRecord = measure ? &shockScratch.arcPts : nullptr;
            if (e.kind == KindBodyDeath)
            {
                e.arcs = drawBodyDeath(i, e, tris, rnd, gunHandOf(static_cast<int>(e.radius)) >= 0 ? gunArcSize : 1.f);
                arcRecord = nullptr;
                if (measure)
                {
                    measureArcs(static_cast<int>(e.radius), tris, 0, shockScratch.arcPts.size());
                }
                continue;
            }
            const float fade    = za::clamp(static_cast<float>((e.until - now) / 0.25), 0.f, 1.f);
            const float outward = outwardSign(tris);
            for (int bolt = 0; bolt < 12; bolt++)
            {
                const za::SizeT index = static_cast<za::SizeT>(rnd() * (tris.size() / 3)) * 3;
                const glm::vec3 a = tris[index], b = tris[index + 1], c = tris[index + 2];
                const glm::vec3 cross = glm::cross(b - a, c - a);
                if (glm::length(cross) < 1e-5f)
                {
                    continue;
                }
                const glm::vec3 n    = glm::normalize(cross) * outward; // (off the skin: 1 unit)
                const glm::vec3 from = glm::mix(a, b, rnd()) + n;
                const glm::vec3 to   = glm::mix(a, c, rnd()) + n;
                arc(rnd, from, to, 4, 0.4f, fade, false, 0.45f, true, true);
                e.arcs++;
            }
            arcRecord = nullptr;
            if (measure)
            {
                measureArcs(static_cast<int>(e.radius), tris, 0, shockScratch.arcPts.size());
            }
        }
        else if (e.kind == KindBurst)
        {
            drawBurst(i, e, rnd);
        }
        else
        {
            drawSurface(i, e, rnd);
        }
    }
    surfaceDraws = runs ? surfaceDraws : counted; // (a frame each, not a seat's view)
}

void clear()
{
    for (Effect& e : effects)
    {
        e = Effect{};
    }
}

void clearOwn(const SeatCtx& ctx)
{
    ownShocks.get(ctx) = OwnShock{};
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the shocks.
mem::Reset shockClientStateReset{"shock", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clear};
} // namespace

float gunShake(int hand)
{
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    const view::ViewEntity* ve = view::heldWeapon(hand);
    if (!ve)
    {
        return 0.f;
    }
    const double now = cl.time;
    for (const Effect& e : effects)
    {
        if (e.kind != KindBodyDeath || e.until <= now || e.seat != CL_SeatIndex() ||
            gunHandOf(static_cast<int>(e.radius)) != hand)
        {
            continue;
        }
        if (e.model && e.model != ve->ent.model && !view::sameGun(e.model, ve->ent.model))
        {
            return 0.f; // (another gun in that hand now)
        }
        const double span = za::max(0.1, e.until - e.start);
        return za::clamp(static_cast<float>((e.until - now) / span), 0.f, 1.f);
    }
    return 0.f;
}

// vr_shock_info: the bodies with arcs on them now: entity, kind (3 a hit's, 4 lasting), triangles, arcs drawn last
// frame, seconds left.
void info(const SeatCtx& ctx)
{
    int active = 0;
    for (const auto& effect : effects)
    {
        if ((effect.kind != KindBody && effect.kind != KindBodyDeath) || effect.until <= cl.time)
        {
            continue;
        }
        const int num = static_cast<int>(effect.radius);
        if (const int hand = gunHandOf(num); hand >= 0)
        {
            active++;
            Con_Printf("bodyshock: gun in hand %d arcs=%d remaining=%.2f shake=%.2f buzzes=%d\n",
                       hand,
                       effect.arcs,
                       effect.until - cl.time,
                       gunShake(hand),
                       ownShocks.get(ctx).buzzes[toHand(hand)]);
            continue;
        }
        if (num <= 0 || num >= cl.num_entities)
        {
            continue;
        }
        za::Vector<glm::vec3>& triangles = shockScratch.tris;
        modelcollide::drawnTriangles(cl_entities[num], num, triangles);
        active++;
        Con_Printf("bodyshock: entity=%d kind=%d triangles=%d arcs=%d remaining=%.2f\n",
                   num,
                   effect.kind,
                   static_cast<int>(triangles.size() / 3),
                   effect.arcs,
                   effect.until - cl.time);
    }
    Con_Printf("bodyshock: active=%d\n", active);
    measureNext = true; // (the next frame's arcs: bodyshock-arcs)
}

int surfaceDrawCountImpl()
{
    return surfaceDraws;
}

void registerCommands()
{
    Cmd_AddCommand("vr_shock_test", [] { seat::withLocalSeat(CL_SeatIndex(), shockTest); });
    Cmd_AddCommand("vr_shock_info", [] { seat::withLocalSeat(CL_SeatIndex(), info); });
    Cmd_AddCommand("vr_shock_self_test", [] { seat::withLocalSeat(CL_SeatIndex(), selfTest); });
    Cmd_AddCommand("vr_shock_self_info", [] { seat::withLocalSeat(CL_SeatIndex(), selfInfo); });
}

} // namespace qvr::shock

// A lightning beam (Quake's bolt models: the lightning gun's, a shambler's, Chthon's) drawn this frame between these
// ends: Quad Damage's arcs along it in the next view (vr_beam_arcs).
extern "C" void VR_BeamDrawn(int index, qmodel_t* model, const float* start, const float* end, int hand, entity_t* segments, int count)
{
    if (index < 0 || index >= MAX_BEAMS || !model || !qvr::modelmeta::has(model, qvr::modelmeta::Trait::Bolt))
    {
        return;
    }
    if (hand < 0 || count == 0)
    {
        VR_BeamLights(index, model, start, end);
    }
    qvr::seat::withLocalSeat(CL_SeatIndex(),
                             [&](const qvr::SeatCtx& ctx)
    {
        qvr::shock::ownShocks.get(ctx)
            .beams[index] = {qvr::geom::vec(start), qvr::geom::vec(end), host_framecount, hand, segments, count};
    });
}
