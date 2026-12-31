// vr_bloodstream.cpp -- see vr_bloodstream.hpp.

#include "vr_svstatus.hpp"
#include "vr_gravity.hpp"
#include "q_types.h"
#include <stdlib.h>
#include "vr_ambient.hpp"
#include "vr_random.hpp"
#include "vr_bloodstream.hpp"
#include "vr_testkit.hpp"
#include "vr_bloodflow.hpp"
#include "vr_drawnpose.hpp"
#include "vr_anchor.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_gore.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "vr_decals.hpp"
#include "vr_framestep.hpp"
#include "vr_dents.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "sys.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_geom_closest.hpp"
#include "vr_gore.hpp"
#include "vr_goresound.hpp"
#include "vr_lines.hpp"
#include "vr_particles.hpp"
#include "vr_playergore.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_render.hpp"
#include "vr_trace_client.hpp"
#include "vr_water.hpp"
#include "vr_wounds.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"


namespace qvr::bloodstream
{
namespace
{

constexpr int    hardMaxStreams = 64;    // vr_gore_streams_max's ceiling (the storage)
constexpr int    maxPoints      = 56;    // a stream's chain (45 a second, living as long as they fall: under a second)
constexpr float  emitRate       = 45.f;  // points a second
constexpr float  arcStep        = 0.1f;  // seconds between the landing's arc samples,
constexpr int    arcSteps       = 12;    // so many (1.2 s of fall at most)
constexpr double arcInterval    = 0.08;  // seconds between a stream's landing traces
constexpr double paintInterval  = 0.15;  // seconds between a stream's marks where it lands
constexpr float  heartRate      = 1.35f; // beats a second
constexpr float  surfaceInset   = 0.15f; // units its start sits under the (dented) surface: no gap at the hole
constexpr int    maxDropsAFrame = 12;    // spurts, and splashes, a stream throws in one frame at most
constexpr float  splashRate     = 45.f;  // splash drops a second at vr_gore_streams_splash 1, at its strongest

za::FastNonCryptoRng rng{vrand::runSeed()};

struct Point
{
    glm::vec3 pos{0.f}, vel{0.f};
    float     age = 0.f, life = 0.f;
    float     width    = 0.f;   // as it left the wound
    float     speed0   = 1.f;   // its speed then (the taper: thinner as it speeds up)
    float     birthSep = 0.f;   // how far from the point before it, as it left (the stretch: vr_gore_streams_break)
    bool      cut      = false; // not joined to the point before it (the wound jumped)
};

enum class Pose : za::U8
{
    None,
    Animated, // the entity's model as drawn (anchor::posedVertex)
    Ragdoll   // a ragdoll's body (ragdoll::drawnPart)
};

struct Stream
{
    bool            used     = false;
    bool            emitting = false;
    int             ent      = 0;
    const qmodel_t* model    = nullptr;
    // Where on the model: the struck triangle's corners (.mdl vertices) and the point's barycentrics on it (the dents'
    // own placing: wounds::strikeTriangles); or one vertex (all three the same) where no triangle was found.
    int       corner[3] = {0, 0, 0};
    glm::vec3 bary{1.f, 0.f, 0.f};
    bool      onTriangle = false;
    glm::vec3 restC[3]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}; // its corners in the rest pose (the dents')
    glm::vec3 restN{0.f, 0.f, 1.f};
    glm::vec3 surfN{0.f, 0.f, 1.f}; // the surface's outward normal there, as drawn
    float     push      = 0.f;      // how far the dents push it in there now (vr_gore_streams_info)
    int       oldVertex = -1;       // the vertex nearest the hit (the binding before: vr_gore_streams_info)
    Pose      pose      = Pose::None;
    glm::vec3 outLocal{1.f, 0.f, 0.f}; // the way it pours, in the pose's frame (yaw-only, or the ragdoll body's)
    glm::vec3 outWorld{1.f, 0.f, 0.f};
    glm::vec3 wound{0.f}, lastWound{0.f};
    bool      hasLast = false;
    // The body's motion there and the way out, smoothed (vr_gore_streams_smooth): the animation's frame-to-frame jumps
    // don't fling it.
    glm::vec3        smoothVel{0.f};
    glm::vec3        smoothOut{0.f}; // (zero: not yet)
    double           start    = 0.0;
    float            duration = 6.f;
    bool             own = false; // one of yours (vr_player_gore_streams: startOwn): bound to `spot` on your drawn body
    playergore::Spot spot;
    int    blade = -1; // the blade in the wound it runs from, while it does: no duration, no weakening (onBladeWound)
    double bladeUntil = 0.0; // as far as its last word goes
    float  power      = 1.f; // how hard it pours (the hit's damage)
    float  phase      = 0.f; // its heartbeat's
    float  speedMul   = 1.f; // its own force (vr_gore_streams_speed_var)
    // Its way out's wander (vr_gore_streams_wobble): two sines a side, each at its own rate (times the wobble rate) and
    // phase.
    float wobFreq[4]  = {1.f, 1.f, 1.f, 1.f};
    float wobPhase[4] = {0.f, 0.f, 0.f, 0.f};
    // Its thickness's swell (vr_gore_streams_thickness_var): three sines, each its own rate and phase.
    float     thkFreq[3]  = {1.f, 1.f, 1.f};
    float     thkPhase[3] = {0.f, 0.f, 0.f};
    float     emitAcc     = 0.f;
    float     spurtAcc = 0.f, splashAcc = 0.f; // the drops owed (vr_gore_streams_spurt_rate, _splash)
    float     lastStrength = 0.f;
    glm::vec3 lastV0{0.f}; // its way out and speed as last emitted
    // The landing, traced every arcInterval.
    double    nextArc      = 0.0;
    bool      lands        = false;
    bool      landsOnThing = false; // on a monster, a prop, a door (no pools painted there)
    float     landTime     = 1.2f;
    glm::vec3 land{0.f}, landN{0.f, 0.f, 1.f};
    glm::vec3 color{0.4f, 0.02f, 0.015f};
    // In a liquid (vr_water_blood; tested with the landing's arc): the wound under it (`wet`: no stream, clouds of
    // blood drifting off it), or the stream pouring into one (`into`: its points gone at the surface, at `surfaceZ`,
    // clouds blooming there); a cloud on the surface once a second (water::addBlood).
    bool   wet       = false;
    bool   into      = false;
    float  surfaceZ  = 0.f;
    double nextCloud = 0.0;
    float  puffAcc   = 0.f;
    // The marks where it lands.
    double    nextPaint = 0.0;
    glm::vec3 poolAt{0.f};
    float     poolSize = 0.f;
    int       pools    = 0;
    int       runs     = 0;
    glm::vec3 runAt{0.f};
    // The chain: pts[(head - k) mod maxPoints] the k-th newest.
    Point pts[maxPoints];
    int   head = -1, count = 0;
};

Stream       streams[hardMaxStreams];
lightcache_t light{};                          // lightColor's lookup
int          spurtsMade = 0, splashesMade = 0; // drops thrown since the map began (vr_decal_count)
double busySeconds = 0.0; // the streams' own time (moving, tracing, drawing, throwing drops) since the last count,
int    busyFrames  = 0;   // over these frames with any (vr_decal_count)
// The worst stretch drawn since the last vr_gore_streams_info: a piece's length over its length as poured (and as
// gravity spreads it), and in units; the pieces broken or faded for it, and the wound's jumps that cut it.
struct StretchStats
{
    float maxRatio = 0.f, maxLength = 0.f;
    int   segments = 0, faded = 0, broken = 0, cuts = 0;
};
StretchStats    stretch;
constexpr float jumpDist     = 6.f;   // units the wound moves in a frame at least, and
constexpr float jumpSpeed    = 400.f; // as fast as this at least: a jump (a new frame, a turn), not its motion
constexpr float maxBodySpeed = 400.f; // the body's motion it takes at most (units/s)

// Wounds received this frame, started in frame() (the entities posed then).
struct Pending
{
    int       ent{};
    glm::vec3 at{}, dir{};
    int       amount{};
    int       blade = -1;
};
constexpr int    maxPending     = 32;
constexpr double bladeWordLasts = 1.0; // s a blade's word holds its stream (QC sends one every 0.25 s)
Pending          pending[maxPending];
int              pendingCount = 0;

// Your melee wounds seen and the streams they opened (blade, blunt, thrown blade: onWound), since the map began; shown
// by vr_gore_streams_info (the rates' tests).
struct MeleeTally
{
    int seen[3];
    int opened[3];
};
MeleeTally meleeTally{};

// The posed vertices (binding a new stream to its nearest): kept, grown once.
za::Vector<glm::vec3> scratchRest, scratchNow, scratchTris;

[[nodiscard]] int maxStreams()
{
    return za::clamp(static_cast<int>(vr_gore_streams_max.value), 0, hardMaxStreams);
}

[[nodiscard]] bool enabled()
{
    return vr_gore_streams.value != 0.f && gore::level() > 0 && cl.worldmodel && maxStreams() > 0;
}

[[nodiscard]] glm::vec3 lightColor(const glm::vec3& p)
{
    const float l = cl.worldmodel ? static_cast<float>(ambient::lightPoint(p, light)) : 110.f;
    const float k = za::clamp(za::max(l, 40.f) / 100.f, 0.4f, 1.35f);
    return glm::min(glm::vec3{0.28f, 0.012f, 0.009f} * k, glm::vec3{1.f});
}

[[nodiscard]] bool inLiquid(const glm::vec3& p)
{
    return worldtrace::isLiquid(worldtrace::clientContents(p)); // (water, slime, lava, currents: not the sky)
}

[[nodiscard]] glm::vec3 bytePoint(const float m[16], const glm::vec3& v)
{
    return {m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
            m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
            m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]};
}

[[nodiscard]] glm::vec3 yawTurn(const glm::vec3& v, float yawDegrees)
{
    const float a = yawDegrees * 0.0174532925f;
    const float c = za::cos(a), s = za::sin(a);
    return {v.x * c - v.y * s, v.x * s + v.y * c, v.z};
}

// Two unit vectors square to the unit `a` and to each other.
void across(const glm::vec3& a, glm::vec3& u, glm::vec3& w)
{
    u = glm::normalize(glm::cross(a, za::fabs(a.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    w = glm::cross(a, u);
}

// The unit `a` turned a random way up to `degrees` from itself (evenly over the cone's cap).
[[nodiscard]] glm::vec3 inCone(const glm::vec3& a, float degrees)
{
    if (degrees <= 0.f)
    {
        return a;
    }
    glm::vec3 u, w;
    across(a, u, w);
    const float c   = 1.f - vrand::range(rng, 0.f, 1.f) * (1.f - za::cos(degrees * 0.0174532925f));
    const float s   = za::sqrt(za::max(0.f, 1.f - c * c));
    const float phi = vrand::range(rng, 0.f, 6.2831853f);
    return glm::normalize(a * c + (u * za::cos(phi) + w * za::sin(phi)) * s);
}

// The model an entity is of: a body drawn with its skinned model (a ragdoll's "#rag", an armed one's "#rig2") counts as
// its .mdl.
[[nodiscard]] const qmodel_t* ownModel(const entity_t& e)
{
    const qmodel_t* source = render::sourceModel(&e);
    return source ? source : e.model;
}

[[nodiscard]] const entity_t* entityOf(int ent, const qmodel_t* model)
{
    if (ent <= 0 || ent >= cl.num_entities || ent == cl.viewentity)
    {
        return nullptr;
    }
    const entity_t& e = cl_entities[ent];
    if (!e.model || e.model->type != mod_alias || (model && ownModel(e) != model))
    {
        return nullptr;
    }
    return &e;
}

// A ragdoll body's vertex `v` in the world, and the body's turn; false if `ent` is not a ragdoll now.
[[nodiscard]] bool ragdollVertex(int ent, int v, glm::vec3& at, glm::quat& rot)
{
    glm::vec3           pos;
    float               scale;
    const ragdoll::Rig* rig = nullptr;
    if (!ragdoll::drawnPart(ent, 0, rot, pos, scale, &rig) || !rig || !rig->model || v < 0 || v >= rig->numVerts ||
        static_cast<za::SizeT>(v) >= rig->vertBone.size())
    {
        return false;
    }
    const int bone = rig->vertBone[static_cast<za::SizeT>(v)];
    if (!ragdoll::partShown(ent, bone) || (bone != 0 && !ragdoll::drawnPart(ent, bone, rot, pos, scale)))
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig->model)));
    if (!hdr || v >= hdr->numverts)
    {
        return false;
    }
    const auto*       tv = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const trivertx_t& t  = tv[v]; // the rest pose (0)
    const glm::vec3   r{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                        t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                        t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
    at = rot * (r * scale) + pos;
    return true;
}

// A triangle's outward normal (the dents' and the wounds' winding).
[[nodiscard]] glm::vec3 outward(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    const glm::vec3 n = glm::cross(b - a, c - a);
    const float     l = glm::length(n);
    return l > 1e-8f ? -n / l : glm::vec3{0.f, 0.f, 1.f};
}

// A Quake .mdl's header, if its triangles and pose 0 can be read (the dents' rest pose); null otherwise.
[[nodiscard]] const aliashdr_t* bloodstreamQuakeHeader(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
        hdr->numframes <= 0 || hdr->numverts <= 0 || hdr->numbones)
    {
        return nullptr;
    }
    return hdr;
}

// The stream bound to the triangle of .mdl vertices `c` (header `hdr`) at barycentrics `bary`: its corners' rest places
// (the dents').
void bindCorners(Stream& s, const aliashdr_t& hdr, const int c[3], const glm::vec3& bary)
{
    const auto* rest = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(&hdr) + hdr.vertexes); // pose 0
    for (int k = 0; k < 3; k++)
    {
        s.corner[k]         = c[k];
        const trivertx_t& t = rest[c[k]];
        s.restC[k]          = glm::vec3{t.v[0] * hdr.scale[0] + hdr.scale_origin[0],
                                        t.v[1] * hdr.scale[1] + hdr.scale_origin[1],
                                        t.v[2] * hdr.scale[2] + hdr.scale_origin[2]};
    }
    s.bary       = bary;
    s.restN      = outward(s.restC[0], s.restC[1], s.restC[2]);
    s.onTriangle = true;
}

// Whether the stream's corners are all on parts its ragdoll (`rig`) draws.
[[nodiscard]] bool cornersShown(const Stream& s, const ragdoll::Rig& rig)
{
    for (int k = 0; k < (s.onTriangle ? 3 : 1); k++)
    {
        const za::SizeT v = static_cast<za::SizeT>(s.corner[k]);
        if (s.corner[k] < 0 || v >= rig.vertBone.size() || !ragdoll::partShown(s.ent, rig.vertBone[v]))
        {
            return false;
        }
    }
    return true;
}

// Its body a ragdoll (`rig`) that doesn't draw the part its wound was on: bound afresh to the nearest of the ragdoll's
// drawn surface (a triangle on parts shown) to where it pours from, within rebindReach; false if none is (it stops:
// what is falling lands). Counted in vr_gore_streams_info.
constexpr float    rebindReach = 32.f;
int                rebinds = 0, unbound = 0; // since the map began
[[nodiscard]] bool rebind(Stream& s, const ragdoll::Rig& rig)
{
    const aliashdr_t* hdr = bloodstreamQuakeHeader(rig.model);
    if (!hdr || !ragdoll::skinnedVertices(s.ent, scratchNow, nullptr, true))
    {
        unbound++;
        return false;
    }
    bool shown[ragdoll::maxBones];
    for (int b = 0; b < ragdoll::maxBones; b++)
    {
        shown[b] = b < rig.numBones && ragdoll::partShown(s.ent, b);
    }
    const auto*     base    = reinterpret_cast<const byte*>(hdr);
    const auto*     mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto*     indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    const glm::vec3 from    = s.wound;
    float           bestD   = rebindReach;
    int             best[3] = {-1, -1, -1};
    glm::vec3       bestBary{1.f, 0.f, 0.f};
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        int  c[3];
        bool on = true;
        for (int k = 0; k < 3 && on; k++)
        {
            c[k]              = mesh[indexes[i + k]].vertindex;
            const za::SizeT v = static_cast<za::SizeT>(c[k]);
            on = v < scratchNow.size() && v < rig.vertBone.size() && rig.vertBone[v] < ragdoll::maxBones &&
                 shown[rig.vertBone[v]];
        }
        if (!on || c[0] == c[1] || c[1] == c[2] || c[0] == c[2])
        {
            continue;
        }
        glm::vec3       bary;
        const glm::vec3 q = geom::closestOnTriangle(from,
                                                    scratchNow[static_cast<za::SizeT>(c[0])],
                                                    scratchNow[static_cast<za::SizeT>(c[1])],
                                                    scratchNow[static_cast<za::SizeT>(c[2])],
                                                    &bary);
        const float     d = glm::distance(q, from);
        if (d < bestD)
        {
            bestD    = d;
            bestBary = bary;
            for (int k = 0; k < 3; k++)
            {
                best[k] = c[k];
            }
        }
    }
    if (best[0] < 0)
    {
        unbound++;
        return false;
    }
    bindCorners(s, *hdr, best, bestBary);
    s.pose = Pose::None; // (its way out taken afresh in the new part's frame: locate)
    rebinds++;
    if (developer.value)
    {
        Con_Printf("bloodstream %d: entity %d's wound bound afresh to its ragdoll, %.1f units off\n",
                   static_cast<int>(&s - streams),
                   s.ent,
                   bestD);
    }
    return true;
}

// Whether an armed humanoid may be drawn alive on the authored rig (the local server's: drawnpose::armedMesh).
[[nodiscard]] bool armedNow()
{
    return svstatus::local().active && cls.state == ca_connected;
}

// `ent`, an armed humanoid drawn alive on the authored rig ("#rig2": no .mdl pose to read), its vertices as drawn (the
// world) into `out`, in the .mdl's order; false if it isn't (the local server's: drawnpose::armedMesh).
[[nodiscard]] bool armedAsDrawn(int ent, za::Vector<glm::vec3>& out)
{
    return armedNow() && drawnpose::armedMesh(ent, out, nullptr) && !out.empty();
}

// Vertex `v` of the stream's body as drawn now (a ragdoll's, else the animated model's through matrix `m`); for a
// ragdoll its bone's turn too.
[[nodiscard]] bool vertexNow(const Stream& s, const entity_t& e, bool rag, const float m[16], int v, glm::vec3& at, glm::quat& rot)
{
    if (rag)
    {
        return ragdollVertex(s.ent, v, at, rot);
    }
    at = bytePoint(m, anchor::posedVertex(e, v, 0.f));
    return true;
}

// Where the wound is now, and the way it pours; false if its body is gone. The point on its triangle as drawn, pushed
// in as its dents push the corners (the vertex shader's push: dents::pushAt), a little under it.
[[nodiscard]] bool locate(Stream& s)
{
    if (s.own)
    {
        // Yours (or another player's on his copy: mpopen): its spot on the capsule as drawn (vr_playergore.cpp); its
        // way out turns with your view (his copy's body).
        glm::vec3 n;
        if (s.ent != playergore::entOf(s.spot) || !playergore::where(s.spot, s.wound, n))
        {
            return false;
        }
        s.surfN    = n;
        s.push     = 0.f;
        s.outWorld = yawTurn(s.outLocal, playergore::bodyYaw(s.spot));
        return true;
    }
    const entity_t* e = entityOf(s.ent, s.model);
    if (!e)
    {
        return false;
    }
    glm::quat rot;
    glm::vec3 p[3];
    float     m[16]{};
    // A ragdoll now (its pelvis drawn): a wound on a part it doesn't draw (the gun he dropped, its head cut off) bound
    // afresh to its body, or stopped. (It was posed as the animated corpse, left where he died: archive/ROUND22.md,
    // "Blood streams follow the ragdoll".)
    const ragdoll::Rig* rig = nullptr;
    glm::vec3           pos0;
    float               scale0;
    const bool          ragNow = ragdoll::drawnPart(s.ent, 0, rot, pos0, scale0, &rig) && rig;
    if (ragNow && !cornersShown(s, *rig) && !rebind(s, *rig))
    {
        return false;
    }
    const bool rag = ragdollVertex(s.ent, s.corner[0], p[0], rot);
    if (ragNow && !rag)
    {
        return false;
    }
    bool live = false;
    if (rag)
    {
        if (s.pose != Pose::Ragdoll)
        {
            s.outLocal = glm::inverse(rot) * s.outWorld; // (it fell: the way it poured, now the body's)
            s.pose     = Pose::Ragdoll;
        }
        s.outWorld = rot * s.outLocal;
    }
    else
    {
        if (s.pose == Pose::Ragdoll)
        {
            return false; // (a ragdoll no more: removed, gibbed)
        }
        // (As drawn: a running monster's place and turn along its step, not the last message's, 10-15 units ahead.)
        glm::vec3 drawnAt, drawnTurn;
        render::drawnPlace(*e, drawnAt, drawnTurn);
        if (s.pose != Pose::Animated)
        {
            s.outLocal = yawTurn(s.outWorld, -drawnTurn.y);
            s.pose     = Pose::Animated;
        }
        s.outWorld = yawTurn(s.outLocal, drawnTurn.y);
        live       = armedNow() && drawnpose::armedPoints(s.ent, s.corner, 3, p); // (its corners alone, not its body)
        if (!live)
        {
            render::drawnEntityMatrix(*e, e->scale ? e->scale : ENTSCALE_DEFAULT, m);
            p[0] = bytePoint(m, anchor::posedVertex(*e, s.corner[0], 0.f));
        }
    }
    if (!s.onTriangle)
    {
        s.surfN = s.outWorld;
        s.push  = 0.f;
        s.wound = p[0];
        return true;
    }
    glm::quat r2;
    for (int k = 1; k < 3; k++)
    {
        if (!live && !vertexNow(s, *e, rag, m, s.corner[k], p[k], r2))
        {
            p[k] = p[0];
        }
    }
    const glm::vec3 n = outward(p[0], p[1], p[2]);
    glm::vec3       at{0.f};
    float           push = 0.f;
    for (int k = 0; k < 3; k++)
    {
        const float d = dents::pushAt(e, s.restC[k], s.restN);
        at += s.bary[k] * (p[k] - n * d);
        push += s.bary[k] * d;
    }
    s.surfN = n;
    s.push  = push;
    s.wound = at - n * surfaceInset;
    return true;
}

// `ent`'s model's vertices as drawn now (the world) into scratchNow; -1 if none, else how it is drawn: 0 animated, 1 an
// armed humanoid's mesh, 2 a ragdoll (each numbers its vertices its own way).
[[nodiscard]] int posedKindNow(int ent)
{
    za::Vector<glm::vec3>& now  = scratchNow;
    int                    kind = 2;
    if (!ragdoll::skinnedVertices(ent, now, nullptr, true))
    {
        kind = 1;
        if (!armedAsDrawn(ent, now))
        {
            kind              = 0;
            const entity_t* e = entityOf(ent, nullptr);
            if (!e || !anchor::posedVertices(*e, 0.f, scratchRest, now))
            {
                return -1;
            }
            float m[16];
            render::drawnEntityMatrix(*e, e->scale ? e->scale : ENTSCALE_DEFAULT, m);
            for (glm::vec3& p : now)
            {
                p = bytePoint(m, p);
            }
        }
    }
    return now.empty() ? -1 : kind;
}

[[nodiscard]] bool posedNow(int ent)
{
    return posedKindNow(ent) >= 0;
}

// The vertex of scratchNow (posedNow) nearest `at`; -1 if none within `reach`.
[[nodiscard]] int nearestVertex(const glm::vec3& at, float reach)
{
    const za::Vector<glm::vec3>& now   = scratchNow;
    int                          best  = -1;
    float                        bestD = 1e30f;
    for (za::SizeT i = 0; i < now.size(); i++)
    {
        const glm::vec3 d  = now[i] - at;
        const float     d2 = glm::dot(d, d);
        if (d2 < bestD)
        {
            bestD = d2;
            best  = static_cast<int>(i);
        }
    }
    return bestD < reach * reach ? best : -1;
}

// A free slot for a stream on `ent`: past its cap or the cap in all, the weakest's. Never one with a blade in its
// wound, and those don't count for the body's cap (`forBlade`: one takes a place beside them).
[[nodiscard]] Stream* slotFor(int ent, bool forBlade)
{
    const int perBody = za::max(1, static_cast<int>(vr_gore_streams_per_body.value));
    const int most    = maxStreams();
    int       onBody = 0, live = 0;
    Stream*   weakestOnBody = nullptr;
    Stream*   weakest       = nullptr;
    Stream*   free          = nullptr;
    auto      left          = [](const Stream& s) { return s.emitting ? s.start + s.duration - cl.time : -1.0; };
    for (int i = 0; i < hardMaxStreams; i++)
    {
        Stream& s = streams[i];
        if (!s.used)
        {
            free = free ? free : (i < most ? &s : nullptr);
            continue;
        }
        live++;
        if (s.blade >= 0)
        {
            continue;
        }
        if (!weakest || left(s) < left(*weakest))
        {
            weakest = &s;
        }
        if (s.ent == ent && s.emitting)
        {
            onBody++;
            if (!weakestOnBody || left(s) < left(*weakestOnBody))
            {
                weakestOnBody = &s;
            }
        }
    }
    if (onBody >= perBody && !forBlade)
    {
        return weakestOnBody;
    }
    if (live < most && free)
    {
        return free;
    }
    return weakest;
}

void start(int ent, const glm::vec3& at, const glm::vec3& dir, int amount, int blade = -1, float reach = 24.f)
{
    const entity_t* e = entityOf(ent, nullptr);
    if (!e || !posedNow(ent))
    {
        if (vr_wounds_debug.value >= 2)
        {
            Con_Printf("bloodstream: no start on %d: %s (%s)\n",
                       ent,
                       e ? "not posed" : "no entity",
                       e && e->model ? e->model->name : "no model");
        }
        return;
    }
    const int v = nearestVertex(at, reach);
    // Where the hit's line meets the model as drawn: its triangle (the wound's and the dent's own point).
    const glm::vec3   way = glm::length(dir) > 0.01f ? glm::normalize(dir) : glm::vec3{0.f, 0.f, -1.f};
    const aliashdr_t* hdr = bloodstreamQuakeHeader(ownModel(*e));
    int               tri = -1;
    glm::vec3         hit{0.f}, hitN{0.f};
    if (hdr)
    {
        const auto* base    = reinterpret_cast<const byte*>(hdr);
        const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
        const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
        scratchTris.clear();
        bool fits = true;
        for (int i = 0; i + 2 < hdr->numindexes && fits; i += 3)
        {
            for (int k = 0; k < 3; k++)
            {
                const za::SizeT vi = mesh[indexes[i + k]].vertindex;
                fits               = fits && vi < scratchNow.size();
                scratchTris.pushBack(fits ? scratchNow[vi] : glm::vec3{0.f});
            }
        }
        tri = fits ? wounds::strikeTriangles(scratchTris, at, way, hit, hitN) : -1;
        if (tri >= 0 && glm::distance(hit, at) > reach)
        {
            tri = -1;
        }
    }
    if (tri < 0 && v < 0)
    {
        return;
    }
    Stream* slot = slotFor(ent, blade >= 0);
    if (!slot)
    {
        return;
    }
    Stream& s   = *slot;
    s           = Stream{};
    s.used      = true;
    s.emitting  = true;
    s.ent       = ent;
    s.model     = ownModel(*e);
    s.oldVertex = v;
    if (tri >= 0)
    {
        const auto* base    = reinterpret_cast<const byte*>(hdr);
        const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
        const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
        int         c[3];
        for (int k = 0; k < 3; k++)
        {
            c[k] = mesh[indexes[tri + k]].vertindex;
        }
        const za::SizeT t0 = static_cast<za::SizeT>(tri);
        glm::vec3       bary;
        (void)geom::closestOnTriangle(hit, scratchTris[t0], scratchTris[t0 + 1], scratchTris[t0 + 2], &bary);
        bindCorners(s, *hdr, c, bary);
    }
    else
    {
        s.corner[0] = s.corner[1] = s.corner[2] = v;
    }
    for (int i = 0; i < 3; i++)
    {
        s.thkFreq[i]  = i == 0   ? vrand::range(rng, 0.55f, 0.9f)
                        : i == 1 ? vrand::range(rng, 1.3f, 2.1f)
                                 : vrand::range(rng, 2.9f, 4.4f);
        s.thkPhase[i] = vrand::range(rng, 0.f, 1.f);
    }
    // It pours back toward the shot (the hole faces it) and out from the body's middle, a little up.
    glm::vec3 drawnAt, drawnTurn;
    render::drawnPlace(*e, drawnAt, drawnTurn);
    glm::vec3 radial     = at - glm::vec3{drawnAt.x, drawnAt.y, at.z};
    radial               = glm::length(radial) > 0.1f ? glm::normalize(radial) : glm::vec3{0.f};
    const glm::vec3 back = glm::length(dir) > 0.01f ? -glm::normalize(dir) : radial;
    glm::vec3 out = back * 0.6f + radial * 0.6f +
                    glm::vec3{vrand::range(rng, -0.2f, 0.2f), vrand::range(rng, -0.2f, 0.2f), vrand::range(rng, 0.05f, 0.3f)};
    s.outWorld = glm::length(out) > 0.01f ? glm::normalize(out) : glm::vec3{0.f, 0.f, 1.f};
    // Each its own way (one blast's pellets all share the hit's direction), force and wander.
    s.outWorld           = inCone(s.outWorld, za::clamp(vr_gore_streams_spread.value, 0.f, 90.f));
    const float speedVar = za::clamp(vr_gore_streams_speed_var.value, 0.f, 0.9f);
    s.speedMul           = vrand::range(rng, 1.f - speedVar, 1.f + speedVar);
    for (int i = 0; i < 4; i++)
    {
        s.wobFreq[i]  = (i % 2 == 0) ? vrand::range(rng, 0.7f, 1.3f) : vrand::range(rng, 1.7f, 2.6f);
        s.wobPhase[i] = vrand::range(rng, 0.f, 1.f);
    }
    s.start      = cl.time;
    s.duration   = za::clamp(vr_gore_streams_time.value, 1.f, 30.f) * vrand::range(rng, 0.75f, 1.25f);
    s.power      = blade >= 0 ? amount / 100.f : za::clamp(0.7f + amount / 40.f, 0.7f, 1.4f);
    s.blade      = blade;
    s.bladeUntil = cl.time + bladeWordLasts;
    s.phase      = vrand::range(rng, 0.f, 1.f);
    s.nextArc    = 0.0;
    s.nextPaint  = cl.time + 0.2;
    if (!locate(s))
    {
        s.used = false;
    }
}

// How strongly it pours at age `t`: a gush, weakening, beating.
[[nodiscard]] float flow(const Stream& s, float t)
{
    const float u        = s.blade >= 0 ? 0.f : za::clamp(t / s.duration, 0.f, 1.f);
    const float envelope = za::pow(1.f - u, 1.4f) * (t < 0.4f ? 1.35f - 0.35f * t / 0.4f : 1.f);
    const float beat     = za::sin((t * heartRate + s.phase) * 6.2831853f);
    const float pulse    = 0.55f + 0.45f * za::max(0.f, beat) * za::max(0.f, beat);
    return envelope * pulse;
}

[[nodiscard]] float gravity()
{
    return za::max(100.f, sv_gravity.value);
}

// The arc from the wound at `v0`: where it lands, when.
void traceArc(Stream& s, const glm::vec3& v0)
{
    const float g    = gravity();
    glm::vec3   prev = s.wound;
    s.lands          = false;
    s.landsOnThing   = false;
    s.landTime       = arcStep * arcSteps;
    // (The things in its way through the local server: monsters, props, doors; never its own body nor a player: each
    // seat's is someone's "you", deskseattools.)
    const bool hosting = svstatus::local().active;
    for (int i = 1; i <= arcSteps; i++)
    {
        const float     t = arcStep * static_cast<float>(i);
        const glm::vec3 p = s.wound + v0 * t + glm::vec3{0.f, 0.f, -0.5f * g * t * t};
        glm::vec3       where, n;
        float           f     = 1.f;
        const bool      world = decals::trace(prev, p, where, n, f);
        const glm::vec3 to    = world ? where : p;
        if (hosting)
        {
            const za::Optional<trace_t> tr = worldtrace::move(prev, glm::vec3{0.f}, glm::vec3{0.f}, to, MOVE_NORMAL, s.ent);
            if (tr && tr->fraction < 1.f && !tr->startsolid && tr->ent && worldtrace::host().hitNonPlayer(*tr))
            {
                s.lands        = true;
                s.landsOnThing = true;
                s.landTime     = t - arcStep * (1.f - tr->fraction * f);
                s.land         = worldtrace::endPos(*tr);
                s.landN        = worldtrace::normal(*tr);
                return;
            }
        }
        if (world)
        {
            s.lands    = true;
            s.landTime = t - arcStep * (1.f - f);
            s.land     = where;
            s.landN    = n;
            return;
        }
        prev = p;
    }
}

// Its thickness now (times its width) at age `t`: a swell and a thinning, unevenly (vr_gore_streams_thickness_var,
// _rate); `n` the swell's -1..1.
[[nodiscard]] float thickness(const Stream& s, float t, float& n)
{
    n                  = 0.f;
    const float amount = za::clamp(vr_gore_streams_thickness_var.value, 0.f, 1.f);
    if (amount <= 0.f)
    {
        return 1.f;
    }
    const float rate = za::clamp(vr_gore_streams_thickness_rate.value, 0.f, 10.f);
    auto        wave = [&](int i) { return za::sin((t * rate * s.thkFreq[i] + s.thkPhase[i]) * 6.2831853f); };
    n                = 0.5f * wave(0) + 0.3f * wave(1) + 0.2f * wave(2);
    return za::max(0.08f, 1.f + amount * n);
}

// The base drop size (vr_gore_streams_spurt_size).
[[nodiscard]] float dropSize()
{
    return za::clamp(vr_gore_streams_spurt_size.value, 0.02f, 3.f);
}

// Small drops spurting from the wound in a cone round its way out (vr_gore_streams_spurt*): `axis` and `speed` the
// stream's as it leaves, `bodyVel` the body's motion they take (smoothed, vr_gore_streams_inherit of it).
void spurt(Stream& s, float dt, float strength, const glm::vec3& axis, float speed, const glm::vec3& bodyVel)
{
    if (!vr_gore_streams_spurts.value)
    {
        s.spurtAcc = 0.f;
        return;
    }
    s.spurtAcc += dt * za::clamp(vr_gore_streams_spurt_rate.value, 0.f, 1000.f) * za::min(strength, 1.3f);
    const int n             = za::min(maxDropsAFrame, static_cast<int>(s.spurtAcc));
    s.spurtAcc              = za::min(s.spurtAcc - static_cast<float>(n), 1.f);
    const float cone        = za::clamp(vr_gore_streams_spurt_cone.value, 0.f, 90.f);
    const float k           = za::clamp(vr_gore_streams_spurt_speed.value, 0.f, 4.f);
    const float life        = za::clamp(vr_gore_streams_spurt_life.value, 0.02f, 5.f);
    const float outliers    = za::clamp(vr_gore_streams_spurt_outliers.value, 0.f, 1.f);
    const float outlierLife = za::clamp(vr_gore_streams_spurt_outlier_life.value, 0.02f, 10.f);
    const float floorZ      = s.lands && s.landN.z > 0.6f && !s.landsOnThing ? s.land.z + 0.2f : s.wound.z - 512.f;
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 d    = inCone(axis, cone);
        float           sp   = speed * k * vrand::range(rng, 0.45f, 1.3f);
        float           l    = life * vrand::range(rng, 0.5f, 1.5f);
        float           size = dropSize() * vrand::range(rng, 0.6f, 1.4f);
        if (vrand::range(rng, 0.f, 1.f) < outliers) // (a few fly further and last)
        {
            l = outlierLife * vrand::range(rng, 0.7f, 1.3f);
            sp *= vrand::range(rng, 1.f, 1.4f);
            size *= 1.25f;
        }
        particles::bloodDroplet(s.wound + d * 0.3f, d * sp + bodyVel, size, l, s.color, floorZ, s.wet);
        spurtsMade++;
    }
}

// Drops splashing away where it lands (vr_gore_streams_splash): `vin` the stream's velocity as it gets there.
void splash(Stream& s, float dt, float strength, const glm::vec3& vin, float width)
{
    const float amount = za::clamp(vr_gore_streams_splash.value, 0.f, 10.f);
    if (amount <= 0.f || !s.lands || inLiquid(s.land + s.landN * 2.f))
    {
        s.splashAcc = 0.f;
        return;
    }
    s.splashAcc += dt * splashRate * amount * za::min(strength, 1.3f);
    const int n = za::min(maxDropsAFrame, static_cast<int>(s.splashAcc));
    s.splashAcc = za::min(s.splashAcc - static_cast<float>(n), 1.f);
    if (n <= 0)
    {
        return;
    }
    const glm::vec3 nrm = s.landN;
    glm::vec3       u, w;
    across(nrm, u, w);
    const float     into     = za::fabs(glm::dot(vin, nrm));
    const glm::vec3 along    = vin - nrm * glm::dot(vin, nrm);
    const float     speed    = za::min(glm::length(vin), 300.f);
    const float     size     = dropSize() * za::clamp(vr_gore_streams_splash_size.value, 0.f, 4.f);
    const float     floorZ   = nrm.z > 0.6f ? s.land.z - 0.3f : s.land.z - 512.f;
    const float     outliers = za::clamp(vr_gore_streams_spurt_outliers.value, 0.f, 1.f);
    for (int i = 0; i < n && size > 0.f; i++)
    {
        const float     a    = vrand::range(rng, 0.f, 6.2831853f);
        const glm::vec3 side = u * za::cos(a) + w * za::sin(a);
        const glm::vec3 vel = nrm * (vrand::range(rng, 0.12f, 0.4f) * za::min(into, 300.f) + vrand::range(rng, 8.f, 20.f)) +
                              along * vrand::range(rng, 0.1f, 0.35f) + side * speed * vrand::range(rng, 0.08f, 0.35f);
        const float l = vrand::range(rng, 0.12f, 0.32f) * (vrand::range(rng, 0.f, 1.f) < outliers ? 2.f : 1.f);
        particles::bloodDroplet(s.land + nrm * 0.35f + side * vrand::range(rng, 0.f, width),
                                vel,
                                size * vrand::range(rng, 0.5f, 1.2f),
                                l,
                                s.color,
                                floorZ);
        splashesMade++;
    }
}

// Where it lands: a pool spreading (a new one when the stream has moved off it), drops round it, specks; on a wall a
// run down it.
void paint(Stream& s, float strength)
{
    if (!s.lands || inLiquid(s.land + s.landN * 2.f))
    {
        return;
    }
    const float size = za::clamp(vr_gore_size.value, 0.25f, 4.f) * za::clamp(vr_gore_streams_pool.value, 0.f, 4.f);
    particles::bloodSpecks(s.land, s.landN, 1, s.color);
    if (size <= 0.f || s.landsOnThing) // (no pools on a monster or a prop: its splash only)
    {
        return;
    }
    // Integrated with dynamic blood propagation (vr_gore_flow): streams feed organic pools & branching wall rivulets,
    // plus scatter fine splash droplets around the landing zone.
    if (bloodflow::enabled())
    {
        bloodflow::feedStream(s.land, s.landN, strength * size, s.lastV0);
        if (s.landN.z > 0.6f && vrand::range(rng, 0.f, 1.f) < 0.45f)
        {
            const float     a  = vrand::range(rng, 0.f, 6.2831853f);
            const float     r  = vrand::range(rng, 5.f, 16.f) * za::sqrt(za::max(0.3f, strength));
            const glm::vec3 sp = s.land + glm::vec3{za::cos(a) * r, za::sin(a) * r, 4.f};
            glm::vec3       dw, dn;
            float           df;
            if (decals::trace(sp, sp - glm::vec3{0.f, 0.f, 12.f}, dw, dn, df) && dn.z > 0.6f)
            {
                decals::place(decals::Mark::Drop, dw, dn, vrand::range(rng, 1.8f, 3.6f) * size);
            }
        }
        return;
    }
    if (s.landN.z > 0.6f)
    {
        const bool moved = s.pools == 0 || glm::distance(s.land, s.poolAt) > s.poolSize * 0.35f;
        const int  most  = za::max(1, static_cast<int>(vr_gore_streams_pools.value));
        if (moved && s.pools < most)
        {
            decals::MarkOptions o;
            o.grow           = za::max(1.5f, static_cast<float>(s.start + s.duration - cl.time)) + 3.f;
            o.growFrom       = 0.12f;
            o.darken         = 0.35f;
            const float pool = vrand::range(rng, 16.f, 24.f) * size * za::sqrt(za::max(0.3f, strength));
            if (decals::place(decals::Mark::Pool, s.land, s.landN, pool, o))
            {
                s.poolAt   = s.land;
                s.poolSize = pool;
                s.pools++;
            }
        }
        else if (moved && vrand::range(rng, 0.f, 1.f) < 0.5f)
        {
            decals::place(decals::Mark::Drop, s.land, s.landN, vrand::range(rng, 2.5f, 4.f) * size);
        }
    }
    else if (za::fabs(s.landN.z) < 0.35f && s.runs < 3 && (s.runs == 0 || glm::distance(s.land, s.runAt) > 6.f))
    {
        gore::wallRun(s.land, s.landN, vrand::range(rng, 3.f, 5.f) * size);
        s.runAt = s.land;
        s.runs++;
    }
}

// Its way out at age `t`, wandering (vr_gore_streams_wobble): slow smooth noise, two sines a side.
[[nodiscard]] glm::vec3 wobbled(const Stream& s, float t)
{
    const float amount = za::clamp(vr_gore_streams_wobble.value, 0.f, 45.f) * 0.0174532925f;
    if (amount <= 0.f)
    {
        return s.outWorld;
    }
    const float rate = za::clamp(vr_gore_streams_wobble_rate.value, 0.f, 10.f);
    auto        wave = [&](int i) { return za::sin((t * rate * s.wobFreq[i] + s.wobPhase[i]) * 6.2831853f); };
    const float a    = amount * (0.65f * wave(0) + 0.35f * wave(1));
    const float b    = amount * (0.65f * wave(2) + 0.35f * wave(3));
    glm::vec3   u, w;
    across(s.outWorld, u, w);
    return glm::normalize(s.outWorld + u * a + w * b);
}

void update(Stream& s, float dt)
{
    const bool posed = s.emitting && locate(s);
    if (!posed)
    {
        s.emitting = false;
    }
    const float age      = static_cast<float>(cl.time - s.start);
    float       strength = 0.f;
    if (s.emitting)
    {
        strength = flow(s, age);
        if (s.blade >= 0 ? cl.time > s.bladeUntil : (age >= s.duration || strength < 0.02f))
        {
            s.emitting = false;
        }
    }
    if (!s.emitting)
    {
        s.blade = -1; // (its next word, if the blade is still in, starts it afresh)
    }
    // (Yours raised close to the eyes or over them: it doesn't pour there, what fell falls on; vr_player_gore_eye_clear.)
    if (s.emitting && !(s.own && s.spot.ent == 0 && playergore::nearEyes(s.wound)))
    {
        // The body's motion at the wound: clamped, low-passed over vr_gore_streams_smooth (the animation moves it in
        // jumps, a new velocity each frame of it), and only vr_gore_streams_inherit of it taken.
        const float smooth  = za::clamp(vr_gore_streams_smooth.value, 0.f, 2.f);
        const float follow  = smooth > 0.f && dt > 0.f ? 1.f - za::exp(-dt / smooth) : 1.f;
        const float breakAt = za::clamp(vr_gore_streams_break.value, 0.f, 100.f);
        bool        jumped  = false;
        if (s.hasLast && dt > 0.f)
        {
            const glm::vec3 moved = s.wound - s.lastWound;
            const float     d     = glm::length(moved);
            jumped                = breakAt > 0.f && d > za::max(jumpDist, jumpSpeed * dt);
            glm::vec3   raw       = jumped ? s.smoothVel : moved / dt; // (a jump is not a motion: kept as it was)
            const float l         = glm::length(raw);
            raw *= l > maxBodySpeed ? maxBodySpeed / l : 1.f;
            s.smoothVel += (raw - s.smoothVel) * follow;
        }
        const glm::vec3 bodyVel = s.smoothVel * za::clamp(vr_gore_streams_inherit.value, 0.f, 1.5f);
        // Its thickness swells and thins as it pours (and so along it as it falls): a gush comes out a little faster.
        float       swell       = 0.f;
        const float thick       = thickness(s, age, swell);
        const float thickAmount = za::clamp(vr_gore_streams_thickness_var.value, 0.f, 1.f);
        const float speed       = za::clamp(vr_gore_streams_speed.value, 0.f, 400.f) * s.power * s.speedMul *
                                  (0.35f + 0.9f * strength) * (1.f + 0.2f * thickAmount * swell);
        // Its way out, turned with the body (and wandering), smoothed as the motion is: a turn or a new frame of the
        // animation swings it, not snaps it.
        const glm::vec3 aim = wobbled(s, age);
        if (glm::dot(s.smoothOut, s.smoothOut) < 0.25f || follow >= 1.f)
        {
            s.smoothOut = aim;
        }
        else
        {
            const glm::vec3 m = s.smoothOut + (aim - s.smoothOut) * follow;
            s.smoothOut       = glm::length(m) > 0.01f ? glm::normalize(m) : aim;
        }
        const glm::vec3 out = s.smoothOut;
        const glm::vec3 v0  = out * speed + bodyVel;
        s.lastV0            = v0;
        s.lastStrength      = strength;
        if (cl.time >= s.nextArc || cl.time < s.nextArc - 1.0)
        {
            s.nextArc = cl.time + arcInterval;
            traceArc(s, v0);
            s.color = lightColor(s.wound);
            s.wet   = water::bloodInLiquid(s.wound);
            s.into  = s.into && !s.wet && s.lands &&
                      inLiquid(s.land + s.landN * 2.f); // (its surface: from the clouds below)
        }
        // A cloud on the liquid's surface it bleeds into, once a second (vr_water_blood): over the wound under it, or
        // where the stream goes in (found from the landing under it: its surface's height for the points too).
        if (cl.time >= s.nextCloud || cl.time < s.nextCloud - 2.0)
        {
            s.nextCloud        = cl.time + 1.0;
            const float amount = 0.3f * za::min(strength, 1.3f) * s.power;
            if (s.wet)
            {
                (void)water::addBlood(s.wound, amount, 0.f);
            }
            else if (s.lands && inLiquid(s.land + s.landN * 2.f))
            {
                float z    = s.land.z;
                s.into     = water::addBlood(s.land + s.landN * 2.f, amount, 0.f, &z) && z > s.land.z && z < s.wound.z;
                s.surfaceZ = z;
            }
        }
        // New points: from where the wound was over the frame (an even chain however fast the frames).
        s.emitAcc += dt * emitRate;
        const float width = za::clamp(vr_gore_streams_width.value, 0.05f, 4.f) * s.power *
                            (0.45f + 0.55f * za::min(1.f, strength)) * thick;
        if (jumped && s.count > 0)
        {
            s.emitAcc = za::max(s.emitAcc, 1.f); // (a point at once where the wound is now, the stream cut there)
            stretch.cuts++;
        }
        // How long a point falls before it goes into the liquid under it (s.into): to the surface's height on its arc.
        float intoTime = s.landTime;
        if (s.into && s.wound.z > s.surfaceZ)
        {
            const float g = gravity();
            intoTime      = za::min(intoTime, (v0.z + za::sqrt(v0.z * v0.z + 2.f * g * (s.wound.z - s.surfaceZ))) / g);
        }
        int n     = za::min(8, static_cast<int>(s.emitAcc));
        s.emitAcc = za::min(s.emitAcc - static_cast<float>(n), 1.f);
        if (s.wet || s.into)
        {
            // Under water: clouds drifting off the wound instead (soaked droplets, vr_particles.cpp); poured into it:
            // clouds blooming where it goes in.
            s.puffAcc += dt * 14.f * za::min(strength, 1.3f);
            const int puffs = za::min(4, static_cast<int>(s.puffAcc));
            s.puffAcc -= static_cast<float>(puffs);
            for (int k = 0; k < puffs; k++)
            {
                const glm::vec3 at  = s.wet ? s.wound + out * 0.5f
                                            : s.wound + v0 * intoTime +
                                                  glm::vec3{0.f, 0.f, -0.5f * gravity() * intoTime * intoTime};
                const glm::vec3 vel = s.wet ? v0 * 0.6f : (v0 + glm::vec3{0.f, 0.f, -gravity() * intoTime}) * 0.25f;
                particles::bloodDroplet(at, vel, dropSize() * vrand::range(rng, 3.f, 6.f) * s.power, 1.f, s.color, -1e9f, true);
            }
            if (s.wet)
            {
                n = 0; // (no stream)
            }
        }
        for (int k = 0; k < n; k++)
        {
            // (Not along the jump: the wound was never in between.)
            const float  back  = n > 1 && !jumped ? static_cast<float>(n - 1 - k) / static_cast<float>(n) : 0.f;
            const Point* older = s.count > 0 ? &s.pts[s.head] : nullptr;
            s.head             = (s.head + 1) % maxPoints;
            s.count            = za::min(s.count + 1, maxPoints);
            Point& p           = s.pts[s.head];
            p.pos              = s.hasLast ? glm::mix(s.wound, s.lastWound, back) : s.wound;
            p.vel              = v0;
            p.age              = back * dt;
            p.life             = intoTime;
            p.width            = width * (1.f + thickAmount * vrand::range(rng, -0.12f, 0.12f)); // (an uneven edge)
            p.speed0           = za::max(10.f, glm::length(v0));
            p.pos += p.vel * p.age;
            p.cut      = jumped && k == 0;
            p.birthSep = older && older != &p ? glm::distance(p.pos, older->pos) : 0.f;
        }
        spurt(s, dt, strength, out, speed, bodyVel);
        if (cl.time >= s.nextPaint)
        {
            s.nextPaint = cl.time + paintInterval;
            if (age > s.landTime) // (the first of it has got there)
            {
                paint(s, strength);
            }
        }
        s.lastWound = s.wound;
        s.hasLast   = true;
    }
    // Where it lands, while it gets there (the last of it too, after it stopped pouring).
    if (s.lands && s.count > 0 && (!s.emitting || age > s.landTime))
    {
        const glm::vec3 vin = s.lastV0 + glm::vec3{0.f, 0.f, -gravity() * s.landTime};
        const float     w   = za::clamp(vr_gore_streams_width.value, 0.05f, 4.f) * s.power;
        splash(s, dt, s.emitting ? s.lastStrength : s.lastStrength * 0.5f, vin, w);
    }

    // The chain falls.
    const float g = gravity();
    for (int k = 0; k < s.count; k++)
    {
        Point& p = s.pts[(s.head - k + maxPoints) % maxPoints];
        p.age += dt;
        p.pos += p.vel * dt;
        p.vel.z -= g * dt;
    }
    while (s.count > 0 && s.pts[(s.head - s.count + 1 + maxPoints) % maxPoints].age >=
                              s.pts[(s.head - s.count + 1 + maxPoints) % maxPoints].life)
    {
        s.count--; // the oldest landed
    }
    if (!s.emitting && s.count == 0)
    {
        s.used = false;
    }
}

void draw(const Stream& s)
{
    const glm::vec4 c{s.color, 0.95f};
    const float     breakAt = za::clamp(vr_gore_streams_break.value, 0.f, 100.f);
    const float     g       = gravity();
    const Point*    newer   = nullptr;
    for (int k = 0; k < s.count; k++)
    {
        const Point& p = s.pts[(s.head - k + maxPoints) % maxPoints];
        if (p.age >= p.life)
        {
            newer = nullptr; // (landed: a gap)
            continue;
        }
        const float taper = za::clamp(za::sqrt(p.speed0 / za::max(1.f, glm::length(p.vel))), 0.35f, 1.f);
        const float w     = p.width * taper;
        if (newer && newer->cut)
        {
            // (The wound jumped there: not joined.)
        }
        else if (newer)
        {
            // Its stretch: the piece's length over its length as poured, as gravity spreads it (the older point
            // falling faster all along); pieces of it poured at a different motion of the body fly apart, a ribbon.
            const float len    = glm::distance(newer->pos, p.pos);
            const float spread = g * za::max(0.f, p.age - newer->age) * newer->age;
            const float ratio  = len / (newer->birthSep + spread + 1.f);
            stretch.segments++;
            stretch.maxRatio  = za::max(stretch.maxRatio, ratio);
            stretch.maxLength = za::max(stretch.maxLength, len);
            float fade        = 1.f;
            if (breakAt > 0.f && ratio > 0.5f * breakAt)
            {
                fade = za::clamp((breakAt - ratio) / (0.5f * breakAt), 0.f, 1.f);
                stretch.faded += fade > 0.f;
                stretch.broken += fade <= 0.f;
            }
            if (fade > 0.f)
            {
                const float     segW = w * (0.5f + 0.5f * fade);
                const glm::vec4 cf{s.color * 0.86f, 0.96f * fade};
                lines::sceneLine(newer->pos, p.pos, segW, cf, cf);
                // Wet specular-like core highlight along the stream ribbon so waterfalls read as glossy liquid.
                if (vr_gore_sheen.value > 0.f && segW > 0.35f)
                {
                    const glm::vec3 hi = glm::min(s.color * 1.28f + glm::vec3{0.03f, 0.008f, 0.006f}, glm::vec3{0.9f});
                    const glm::vec4 ch{hi, 0.28f * fade * za::clamp(vr_gore_sheen.value, 0.f, 1.f)};
                    lines::sceneLine(newer->pos, p.pos, segW * 0.34f, ch, ch);
                }
            }
        }
        else if (k == 0 && s.emitting)
        {
            lines::sceneLine(s.wound, p.pos, w, c, c); // (joined to the wound)
        }
        newer = &p;
    }
}

// Flying gib blood-waterfall ribbons (gibTrailRibbon): continuous gravity-arcing blood streams trailing fast-moving
// gibs and staining world geometry along their flight path.
constexpr int maxGibRibbons = 24;
constexpr int maxGibPts     = 28;
struct GibPt
{
    glm::vec3 pos{0.f}, vel{0.f};
    float     age   = 0.f;
    float     life  = 0.45f;
    float     width = 1.f;
};
struct GibRibbon
{
    bool      used      = false;
    int       ent       = 0;
    double    lastFeed  = 0.0;
    double    nextStain = 0.0;
    glm::vec3 lastPos{0.f};
    glm::vec3 color{0.44f, 0.02f, 0.015f};
    GibPt     pts[maxGibPts];
    int       head  = -1;
    int       count = 0;
};
GibRibbon gibRibbons[maxGibRibbons];

void drawGibRibbon(const GibRibbon& r)
{
    const GibPt* newer = nullptr;
    for (int k = 0; k < r.count; k++)
    {
        const GibPt& p = r.pts[(r.head - k + maxGibPts) % maxGibPts];
        if (p.age >= p.life)
        {
            newer = nullptr;
            continue;
        }
        if (newer)
        {
            const float len = glm::distance(newer->pos, p.pos);
            if (len > 0.1f && len < 64.f)
            {
                const float     t    = za::clamp(1.f - p.age / za::max(p.life, 0.05f), 0.f, 1.f);
                const float     segW = p.width * (0.25f + 0.75f * t);
                const glm::vec4 c{r.color * 0.86f, 0.92f * t};
                lines::sceneLine(newer->pos, p.pos, segW, c, c);
                if (vr_gore_sheen.value > 0.f && segW > 0.3f)
                {
                    const glm::vec3 hi = glm::min(r.color * 1.28f + glm::vec3{0.03f, 0.008f, 0.006f}, glm::vec3{0.9f});
                    const glm::vec4 ch{hi, 0.28f * t * za::clamp(vr_gore_sheen.value, 0.f, 1.f)};
                    lines::sceneLine(newer->pos, p.pos, segW * 0.34f, ch, ch);
                }
            }
        }
        newer = &p;
    }
}

void updateGibRibbons(float dt)
{
    const float g = gravity();
    for (GibRibbon& r : gibRibbons)
    {
        if (!r.used)
        {
            continue;
        }
        for (int k = 0; k < r.count; k++)
        {
            GibPt& p = r.pts[(r.head - k + maxGibPts) % maxGibPts];
            p.age += dt;
            p.vel.z -= g * 0.72f * dt;
            p.pos += p.vel * dt;
        }
        while (r.count > 0 && r.pts[(r.head - r.count + 1 + maxGibPts) % maxGibPts].age >=
                                  r.pts[(r.head - r.count + 1 + maxGibPts) % maxGibPts].life)
        {
            r.count--;
        }
        if (r.count == 0 && cl.time - r.lastFeed > 0.25)
        {
            r.used = false;
        }
    }
}

} // namespace

void onWound(int ent, const glm::vec3& at, const glm::vec3& dir, int kind, int amount, int melee)
{
    // Bullet holes: a shot or a pellet (1), a nail or a small missile (2); and your melee (3: a blade's or a blunt blow
    // in your hand, a blade you threw), each kind at its own chance.
    // (Another player drawn as his copy: his streams are his gore's, playergore::onWound, not his hidden entity's.)
    if ((kind != 1 && kind != 2 && !(kind == 3 && melee != MeleeNone)) || !enabled() || ent == cl.viewentity ||
        playergore::copyDrawn(ent))
    {
        return;
    }
    const float chance = kind != 3             ? vr_gore_streams_chance.value
                         : melee == MeleeBlade ? vr_gore_streams_melee_blade.value
                         : melee == MeleeBlunt ? vr_gore_streams_melee_blunt.value
                                               : vr_gore_streams_thrown_blade.value;
    const int   tally  = kind == 3 ? melee - 1 : -1;
    if (tally >= 0)
    {
        meleeTally.seen[tally]++;
    }
    if (vrand::range(rng, 0.f, 1.f) >= za::clamp(chance, 0.f, 1.f))
    {
        return;
    }
    if (tally >= 0)
    {
        meleeTally.opened[tally]++;
    }
    if (pendingCount < maxPending)
    {
        pending[pendingCount++] = {ent, at, dir, amount};
    }
}

bool anchorPoint(int ent, const glm::vec3& at, float reach, int& vertex, int& kind)
{
    kind   = entityOf(ent, nullptr) ? posedKindNow(ent) : -1;
    vertex = kind >= 0 ? nearestVertex(at, reach) : -1;
    return vertex >= 0;
}

bool anchorNow(int ent, int vertex, int kind, glm::vec3& at)
{
    if (vertex < 0 || !entityOf(ent, nullptr) || posedKindNow(ent) != kind ||
        static_cast<za::SizeT>(vertex) >= scratchNow.size())
    {
        return false;
    }
    at = scratchNow[static_cast<za::SizeT>(vertex)];
    return true;
}

bool startOwn(const playergore::Spot& spot, const glm::vec3& normal, const glm::vec3& way, int amount)
{
    if (!enabled() || cl.viewentity <= 0)
    {
        return false;
    }
    // A slot: free (within the cap in all), else past vr_player_gore_stream_max the body's weakest, else the weakest of
    // all. (Another player's on his copy, mpopen: his own cap, the same.)
    const int body        = playergore::entOf(spot);
    const int most        = za::max(1, static_cast<int>(vr_player_gore_stream_max.value));
    int       mine        = 0;
    Stream*   weakestMine = nullptr;
    auto      left        = [](const Stream& s) { return s.emitting ? s.start + s.duration - cl.time : -1.0; };
    for (Stream& s : streams)
    {
        if (s.used && s.own && s.spot.ent == spot.ent)
        {
            mine++;
            weakestMine = !weakestMine || left(s) < left(*weakestMine) ? &s : weakestMine;
        }
    }
    Stream* slot = mine >= most ? weakestMine : slotFor(body, false);
    if (!slot)
    {
        return false;
    }
    Stream& s  = *slot;
    s          = Stream{};
    s.used     = true;
    s.emitting = true;
    s.ent      = body;
    s.own      = true;
    s.spot     = spot;
    for (int i = 0; i < 3; i++)
    {
        s.thkFreq[i]  = i == 0   ? vrand::range(rng, 0.55f, 0.9f)
                        : i == 1 ? vrand::range(rng, 1.3f, 2.1f)
                                 : vrand::range(rng, 2.9f, 4.4f);
        s.thkPhase[i] = vrand::range(rng, 0.f, 1.f);
    }
    // Out of the wound's face, back toward the blow, a little up (as an enemy's), turning with your view after.
    const glm::vec3 back = glm::length(way) > 0.01f ? -glm::normalize(way) : normal;
    const glm::vec3 out  = normal * 0.7f + back * 0.4f +
                           glm::vec3{vrand::range(rng, -0.2f, 0.2f),
                                     vrand::range(rng, -0.2f, 0.2f),
                                     vrand::range(rng, 0.05f, 0.3f)};
    s.outWorld           = inCone(glm::length(out) > 0.01f ? glm::normalize(out) : glm::vec3{0.f, 0.f, 1.f},
                                  za::clamp(vr_gore_streams_spread.value, 0.f, 90.f));
    s.outLocal           = yawTurn(s.outWorld, -playergore::bodyYaw(spot));
    s.pose               = Pose::None;
    const float speedVar = za::clamp(vr_gore_streams_speed_var.value, 0.f, 0.9f);
    s.speedMul           = vrand::range(rng, 1.f - speedVar, 1.f + speedVar);
    for (int i = 0; i < 4; i++)
    {
        s.wobFreq[i]  = (i % 2 == 0) ? vrand::range(rng, 0.7f, 1.3f) : vrand::range(rng, 1.7f, 2.6f);
        s.wobPhase[i] = vrand::range(rng, 0.f, 1.f);
    }
    s.start = cl.time;
    s.duration = za::clamp(vr_gore_streams_time.value * za::clamp(vr_player_gore_stream_time.value, 0.05f, 5.f), 0.5f, 30.f) *
                 vrand::range(rng, 0.75f, 1.25f);
    s.power     = za::clamp(0.7f + amount / 40.f, 0.7f, 1.4f);
    s.phase     = vrand::range(rng, 0.f, 1.f);
    s.nextArc   = 0.0;
    s.nextPaint = cl.time + 0.2;
    if (!locate(s))
    {
        s.used = false;
        return false;
    }
    return true;
}

int ownStreams()
{
    int n = 0;
    for (const Stream& s : streams)
    {
        n += s.used && s.own && s.spot.ent == 0 && s.emitting ? 1 : 0;
    }
    return n;
}

int otherStreams()
{
    int n = 0;
    for (const Stream& s : streams)
    {
        n += s.used && s.own && s.spot.ent != 0 && s.emitting ? 1 : 0;
    }
    return n;
}

// One blade can pour from only one wound. A new target can arrive before
// the previous stop, or several updates can arrive before the first draw.
static void updateBlade(auto& active, Pending (&queued)[maxPending], int& count, Pending next, double until)
{
    bool startNew = next.amount > 0;
    for (Stream& s : active)
    {
        if (!s.used || s.blade != next.blade)
            continue;
        if (startNew && s.emitting && s.ent == next.ent)
        {
            s.bladeUntil = until;
            s.power      = next.amount / 100.f;
            startNew     = false;
        }
        else
        {
            s.emitting = false; // what is already falling still lands
            s.blade    = -1;
        }
    }
    int kept = 0;
    for (int i = 0; i < count; ++i)
        if (queued[i].blade != next.blade)
        {
            if (i != kept)
                queued[kept] = queued[i];
            ++kept;
        }
    if (startNew && kept < maxPending)
        queued[kept++] = next;
    count = kept;
}

void onBladeWound(int blade, int ent, const glm::vec3& at, const glm::vec3& dir, int strength)
{
    const int power = enabled() && ent != cl.viewentity ? strength : 0;
    updateBlade(streams, pending, pendingCount, {ent, at, dir, power, blade}, cl.time + bladeWordLasts);
}

void stopBladeWound(int blade)
{
    updateBlade(streams, pending, pendingCount, {0, {}, {}, 0, blade}, 0.);
}

QVR_DEBUG_CMD void testBladeTransitions(testkit::Tally& tally)
{
    const auto check = tally.named("vr_effect_order_test");
    Stream     active[2]{};
    Pending    queued[maxPending]{};
    int        count = 0;
    const auto word  = [&](int blade, int ent, int power)
    { updateBlade(active, queued, count, {ent, {}, {}, power, blade}, 3. + bladeWordLasts); };
    word(5, 23, 55);
    word(5, 23, 80);
    check(count == 1 && queued[0].amount == 80, "same-frame blade refresh starts only once");
    word(6, 23, 40);
    word(5, 24, 70);
    check(count == 2 && queued[0].blade == 6 && queued[1].ent == 24, "retarget before posing keeps the other blade");
    word(5, 0, 0);
    check(count == 1 && queued[0].blade == 6, "stop before first draw");
    active[0].used = active[0].emitting = true;
    active[0].ent                       = 23;
    active[0].blade                     = 5;
    active[0].count                     = 4;
    word(5, 23, 50);
    check(count == 1 && active[0].power == 0.5f && active[0].bladeUntil == 3. + bladeWordLasts,
          "live refresh extends the existing stream");
    word(5, 24, 90);
    check(!active[0].emitting && active[0].count == 4 && count == 2 && queued[1].ent == 24,
          "new target retires the old emitter while drops finish falling");
    count = maxPending;
    word(5, 25, 30);
    check(count == maxPending && queued[count - 1].ent == 25 && queued[0].blade == 6,
          "full queue reuses the blade's own place without dropping another wound");
    word(7, 26, 40);
    check(count == maxPending && queued[count - 1].ent == 25, "a full queue cannot evict an unrelated blade");
}

float bladeWoundAgeImpl(int blade)
{
    for (const Stream& s : streams)
    {
        if (s.used && s.emitting && s.blade == blade)
        {
            return za::max(0.001f, static_cast<float>(cl.time - s.start));
        }
    }
    return 0.f;
}

void gibTrailRibbon(int ent, const glm::vec3& pos, const glm::vec3& vel)
{
    if (!enabled() || vr_gore_gib_ribbon.value == 0.f || !cl.worldmodel || inLiquid(pos))
    {
        return;
    }
    const float speed = glm::length(vel);
    if (speed < 65.f)
    {
        return;
    }
    GibRibbon* slot   = nullptr;
    GibRibbon* oldest = &gibRibbons[0];
    for (GibRibbon& r : gibRibbons)
    {
        if (r.used && r.ent == ent && cl.time - r.lastFeed < 0.35)
        {
            slot = &r;
            break;
        }
        if (!r.used && !slot)
        {
            slot = &r;
        }
        if (r.lastFeed < oldest->lastFeed)
        {
            oldest = &r;
        }
    }
    if (!slot)
    {
        slot = oldest;
    }
    if (!slot->used || slot->ent != ent || cl.time - slot->lastFeed >= 0.35 || glm::distance(slot->lastPos, pos) > 96.f)
    {
        *slot          = GibRibbon{};
        slot->used     = true;
        slot->ent      = ent;
        slot->color    = lightColor(pos);
        slot->lastPos  = pos;
        slot->lastFeed = cl.time;
    }
    if (glm::distance(slot->lastPos, pos) < 2.2f && slot->count > 0)
    {
        return;
    }
    slot->lastPos  = pos;
    slot->lastFeed = cl.time;
    slot->color    = lightColor(pos);
    slot->head     = (slot->head + 1) % maxGibPts;
    slot->count    = za::min(slot->count + 1, maxGibPts);
    GibPt& pt      = slot->pts[slot->head];
    pt.pos         = pos;
    pt.vel = vel * 0.28f +
             glm::vec3{vrand::range(rng, -14.f, 14.f), vrand::range(rng, -14.f, 14.f), vrand::range(rng, -8.f, 12.f)};
    const float lifeBase = za::clamp(vr_gore_gib_ribbon_life.value, 0.05f, 2.5f);
    pt.age               = 0.f;
    pt.life              = lifeBase * vrand::range(rng, 0.72f, 1.25f);
    pt.width = za::clamp(vr_gore_streams_width.value, 0.25f, 3.f) * za::clamp(vr_gore_gib_ribbon_width.value, 0.2f, 4.f) *
               za::clamp(speed / 240.f, 0.55f, 1.45f) * vrand::range(rng, 0.8f, 1.25f);

    // Stain world geometry along the flying gib's trajectory (downward arc onto floors or nearby walls).
    const float stainGap = za::clamp(vr_gore_gib_ribbon_stain_gap.value, 0.f, 1.f);
    if (stainGap > 0.f && cl.time >= slot->nextStain)
    {
        slot->nextStain = cl.time + stainGap;
        glm::vec3       where, normal;
        float           frac;
        const glm::vec3 dropDir = glm::normalize(glm::vec3{vel.x * 0.35f, vel.y * 0.35f, -220.f});
        if (decals::trace(pos, pos + dropDir * 140.f, where, normal, frac) && !inLiquid(where + normal * 2.f))
        {
            decals::MarkOptions o;
            o.along        = glm::vec3{vel.x, vel.y, 0.f};
            o.aspect       = normal.z > 0.6f ? vrand::range(rng, 1.8f, 3.5f) : 1.5f;
            o.delay        = frac * 0.25f;
            o.grow         = 0.15f;
            o.growFrom     = 0.10f;
            o.darken       = 0.22f;
            const float sz = za::clamp(4.5f + speed * 0.015f, 4.5f, 12.f) * za::clamp(vr_gore_size.value, 0.25f, 4.f);
            decals::place(normal.z > 0.6f ? decals::Mark::Splatter : decals::Mark::Splat, where, normal, sz, o);
            if (za::fabs(normal.z) < 0.4f && bloodflow::enabled())
            {
                bloodflow::spawnWallRun(where, normal, sz * 0.45f, 0.7f);
            }
        }
    }
}

void step(const WorldStep& now)
{
    QVR_PROFILE("bloodstreams");
    if (!enabled())
    {
        pendingCount = 0;
        for (Stream& s : streams)
        {
            s.emitting = false; // (those pouring stop; what is falling lands)
        }
        if (!cl.worldmodel)
        {
            clear();
            return;
        }
    }
    for (int i = 0; i < pendingCount; i++)
    {
        start(pending[i].ent, pending[i].at, pending[i].dir, pending[i].amount, pending[i].blade);
    }
    pendingCount     = 0;
    const float  dt  = now.seconds(0.1);
    const double t0  = Sys_DoubleTime();
    bool         any = false;
    for (Stream& s : streams)
    {
        if (s.used)
        {
            any = true;
            update(s, dt);
            // Pouring onto the floor (not a thing, not a liquid): its splatter, as loud as it flows
            // (vr_goresound.cpp: the nearest few).
            if (s.used && s.emitting && s.lands && !s.landsOnThing && s.landN.z > 0.6f && !inLiquid(s.land + s.landN * 2.f))
            {
                goresound::pour(static_cast<int>(&s - streams), s.land, za::clamp(s.lastStrength * s.power, 0.f, 1.f));
            }
        }
    }
    updateGibRibbons(dt);
    if (any)
    {
        busySeconds += Sys_DoubleTime() - t0;
        busyFrames++;
    }
}

void draw()
{
    QVR_PROFILE("bloodstreams drawn");
    const double t0 = Sys_DoubleTime();
    for (const Stream& s : streams)
    {
        if (s.used)
        {
            draw(s);
        }
    }
    for (const GibRibbon& r : gibRibbons)
    {
        if (r.used)
        {
            drawGibRibbon(r);
        }
    }
    busySeconds += Sys_DoubleTime() - t0; // (counted over the frames with any)
}

void clear()
{
    for (Stream& s : streams)
    {
        s.used     = false;
        s.emitting = false;
        s.count    = 0;
    }
    for (GibRibbon& r : gibRibbons)
    {
        r = GibRibbon{};
    }
    pendingCount = 0;
    spurtsMade = splashesMade = 0;
    meleeTally                = {};
    rebinds = unbound = 0;
}

void count()
{
    int   live = 0, pouring = 0, points = 0;
    float thin = 1e30f, thick = 0.f;
    for (const Stream& s : streams)
    {
        live += s.used ? 1 : 0;
        pouring += s.used && s.emitting ? 1 : 0;
        points += s.used ? s.count : 0;
        for (int k = 0; s.used && k < s.count; k++)
        {
            const float w = s.pts[(s.head - k + maxPoints) % maxPoints].width;
            thin          = za::min(thin, w);
            thick         = za::max(thick, w);
        }
    }
    Con_Printf("bloodstreams: %d (%d pouring), %d points (%.2f-%.2f wide as they left), %d spurt and %d splash drops so far\n",
               live,
               pouring,
               points,
               points ? thin : 0.f,
               thick,
               spurtsMade,
               splashesMade);
    Con_Printf("bloodstreams: %.1f us a frame (over the %d frames with any since the last count)\n",
               busyFrames ? busySeconds * 1e6 / busyFrames : 0.0,
               busyFrames);
    busySeconds = 0.0;
    busyFrames  = 0;
}

void forget(int ent, bool drop)
{
    stopBladeWound(ent); // (`ent` a blade removed: the wound it was in stops running)
    for (Stream& s : streams)
    {
        if (s.used && s.ent == ent)
        {
            s.emitting = false; // (what is falling lands)
            if (drop)
            {
                s.used  = false;
                s.count = 0;
            }
        }
    }
    int kept = 0;
    for (int i = 0; i < pendingCount; i++)
    {
        if (pending[i].ent != ent)
        {
            pending[kept++] = pending[i];
        }
    }
    pendingCount = kept;
}

void info_f()
{
    Con_Printf("bloodstreams: melee since the map began: blade %d of %d, blunt %d of %d, thrown blade %d of %d wounds opened one\n",
               meleeTally.opened[0],
               meleeTally.seen[0],
               meleeTally.opened[1],
               meleeTally.seen[1],
               meleeTally.opened[2],
               meleeTally.seen[2]);
    int shown = 0;
    for (const Stream& s : streams)
    {
        if (!s.used || !s.emitting)
        {
            continue;
        }
        const entity_t* e = entityOf(s.ent, s.model);
        if (!e)
        {
            continue;
        }
        // The dented surface at the wound (its start without the inset), and where the vertex nearest the hit is drawn
        // (the binding before: its rest place, no dent).
        const glm::vec3 surf = s.wound + s.surfN * surfaceInset;
        glm::vec3       old  = surf;
        if (s.oldVertex >= 0)
        {
            glm::quat  rot;
            float      m[16]{};
            const bool rag = s.pose == Pose::Ragdoll;
            if (!rag)
            {
                render::drawnEntityMatrix(*e, e->scale ? e->scale : ENTSCALE_DEFAULT, m);
            }
            if (!vertexNow(s, *e, rag, m, s.oldVertex, old, rot))
            {
                old = surf;
            }
        }
        // How far its start is from the body as drawn now (its nearest vertex: a stream left behind is far).
        const int   nv  = posedNow(s.ent) ? nearestVertex(s.wound, 1e6f) : -1;
        const float off = nv >= 0 ? glm::distance(scratchNow[static_cast<za::SizeT>(nv)], s.wound) : -1.f;
        Con_Printf(
            "stream %d: entity %d %s, %s, on %s; dent %.2f deep there; start %.2f out of it (%.2f from it); "
            "the nearest vertex's %.2f out (%.2f from it); the body drawn %.1f from its start; lands %s\n",
            static_cast<int>(&s - streams),
            s.ent,
            s.model ? s.model->name : "?",
            s.pose == Pose::Ragdoll ? "ragdoll" : "animated",
            s.onTriangle ? "its struck triangle" : "a vertex",
            s.push,
            glm::dot(s.wound - surf, s.surfN),
            glm::distance(s.wound, surf),
            glm::dot(old - surf, s.surfN),
            glm::distance(old, surf),
            off,
            !s.lands         ? "nowhere"
            : s.landsOnThing ? "on a thing"
                             : "on the world");
        shown++;
    }
    Con_Printf(
        "vr_gore_streams_info: %d pouring; since the map began %d bound afresh to a ragdoll, %d stopped (no body "
        "near)\n",
        shown,
        rebinds,
        unbound);
    // Since the last: the worst stretch drawn (archive/ROUND22.md, "Blood streams: smoothed"), then counted afresh.
    Con_Printf(
        "vr_gore_streams_info: stretch max %.2f (%.1f units at most) over %d pieces drawn; %d faded, %d broken, "
        "%d cuts at the wound's jumps\n",
        stretch.maxRatio,
        stretch.maxLength,
        stretch.segments,
        stretch.faded,
        stretch.broken,
        stretch.cuts);
    stretch = StretchStats{};
}

void test_f()
{
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    vec3_t fwd, right, up;
    AngleVectors(cl.viewangles, fwd, right, up);
    const glm::vec3 f  = glm::length(glm::vec3{fwd[0], fwd[1], 0.f}) > 0.01f
                             ? glm::normalize(glm::vec3{fwd[0], fwd[1], 0.f})
                             : glm::vec3{1.f, 0.f, 0.f};
    const entity_t& pl = cl_entities[cl.viewentity];
    const glm::vec3 eye{pl.origin[0], pl.origin[1], pl.origin[2] + 22.f};
    // The monster or corpse nearest the middle of the view (an alias model with a body: not a gib, not a weapon).
    int   best      = -1;
    float bestScore = -1.f;
    for (int i = 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (i == cl.viewentity || !e.model || e.model->type != mod_alias || (e.model->flags & (EF_GIB | EF_ROCKET)))
        {
            continue;
        }
        const glm::vec3 o{e.origin[0], e.origin[1], e.origin[2]};
        const glm::vec3 to{o.x - eye.x, o.y - eye.y, 0.f}; // (across: the view's yaw)
        const float     d = glm::length(to);
        if (d < 16.f || d > 768.f || e.model->maxs[2] - e.model->mins[2] < 24.f)
        {
            continue;
        }
        const float score = glm::dot(to / d, f);
        if (developer.value)
        {
            Con_Printf("vr_gore_stream_test: entity %d %s %.0f units, %.2f\n", i, e.model->name, d, score);
        }
        if (score > 0.7f && score > bestScore)
        {
            bestScore = score;
            best      = i;
        }
    }
    if (best < 0)
    {
        Con_Printf("vr_gore_stream_test: no monster ahead\n");
        return;
    }
    const entity_t& e = cl_entities[best];
    const int       n = Cmd_Argc() > 1 ? za::clamp(atoi(Cmd_Argv(1)), 1, 16) : 1;
    const glm::vec3 o{e.origin[0], e.origin[1], e.origin[2]};
    glm::vec3       toEye = eye - o;
    toEye.z               = 0.f;
    toEye                 = glm::length(toEye) > 0.1f ? glm::normalize(toEye) : glm::vec3{1.f, 0.f, 0.f};
    // A point on its front: half way between its feet and its top, in the middle (as drawn: a corpse lies low).
    const float mid = (e.model->mins[2] + e.model->maxs[2]) * 0.5f;
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 side = glm::vec3{-toEye.y, toEye.x, 0.f} * vrand::range(rng, -6.f, 6.f);
        const glm::vec3 at   = o + toEye * 12.f + side + glm::vec3{0.f, 0.f, mid + 4.f + vrand::range(rng, -6.f, 6.f)};
        start(best, at, -toEye, 20, -1, 64.f);
    }
    Con_Printf("vr_gore_stream_test: %d on entity %d (%s)\n", n, best, e.model->name);
}

} // namespace qvr::bloodstream
