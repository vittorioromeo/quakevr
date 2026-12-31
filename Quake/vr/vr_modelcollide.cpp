#include "vr_cache_hash.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_hand_observations.hpp"
#include "vr_mem.hpp"
#include "vr_netragdoll.hpp"
// vr_modelcollide.cpp -- see vr_modelcollide.hpp.

#include "vr_hand_seat_test.hpp"
#include "vr_modelcollide_hosted.hpp"
#include "vr_svstatus.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_modelcollide.hpp"
#include "vr_climb.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include "vr_axestick.hpp"
#include "vr_mem.hpp"
#include "vr_geom.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_hands.hpp"
#include "vr_api_render.h"
#include "vr_body.hpp"
#include "vr_box3d.hpp"
#include "vr_chainsaw.hpp"
#include "vr_client.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_melee.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_flatplay.hpp"
#include "vr_grasp.hpp"
#include "vr_held.hpp"
#include "vr_lines.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_zancle.hpp"
#include "vr_entlists.hpp"
#include "vr_api_host.h"


namespace qvr::modelcollide
{
namespace
{

constexpr int   sampleCount   = 24;     // the weapon's vertices the rays go to
constexpr float handRayLength = 16.f;   // units behind the hand (towards the chest) the hand's own ray starts
constexpr float margin        = 0.3f;   // units the weapon is held off the surface (about a centimetre)
constexpr int   rounds        = 3;      // tests: the first, and again from the push (a curved surface)
constexpr float easeIn        = 0.012f; // seconds (time constants): pushed out at once, nearly
constexpr float easeOut       = 0.06f;  // and let back in more slowly (no snapping when the contact ends)
constexpr float restGrace = 0.25f; // seconds a thing that lay on the hand still doesn't push it (a bounce on the palm)

// ----------------------------------------------------------------------------
// The models' triangles: an alias model's as indices into a pose's vertices (the renderer's order: the same for every
// pose), a brush model's as its faces fanned out, in its own coordinates. Made once per model.

struct ModelTris
{
    za::String                        name; // a slot reused by another model after a game change is made again
    bool                              valid{false};
    bool                              alias{false};
    za::Vector<za::Array<za::U16, 3>> tris;
    za::Vector<glm::vec3>             brushVerts;
};
ankerl::unordered_dense::map<const qmodel_t*, za::UniquePtr<ModelTris>> modelTris; // (pointers into it are kept)

[[nodiscard]] const aliashdr_t* quakeAlias(const qmodel_t* model)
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

const ModelTris* trianglesOf(const qmodel_t* model)
{
    ModelTris& m = qza::stableAt<ModelTris>(modelTris, model);
    if (m.name == model->name)
    {
        return m.valid ? &m : nullptr;
    }
    m      = ModelTris{};
    m.name = model->name;
    if (const aliashdr_t* hdr = quakeAlias(model))
    {
        m.alias             = true;
        const auto* base    = reinterpret_cast<const byte*>(hdr);
        const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
        const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
        for (int i = 0; i + 2 < hdr->numindexes; i += 3)
        {
            m.tris.pushBack({mesh[indexes[i]].vertindex, mesh[indexes[i + 1]].vertindex, mesh[indexes[i + 2]].vertindex});
        }
    }
    else if (model->type == mod_brush)
    {
        for (int i = 0; i < model->nummodelsurfaces; i++)
        {
            const msurface_t& surf   = model->surfaces[model->firstmodelsurface + i];
            const auto        vertex = [&](int k)
            {
                const int        ed = model->surfedges[surf.firstedge + k];
                const mvertex_t& v  = model->vertexes[ed >= 0 ? model->edges[ed].v[0] : model->edges[-ed].v[1]];
                return geom::vec(v.position);
            };
            const auto first = static_cast<za::U16>(m.brushVerts.size());
            for (int k = 0; k < surf.numedges && m.brushVerts.size() < 65535; k++)
            {
                m.brushVerts.pushBack(vertex(k));
            }
            for (int k = 2; k < surf.numedges && first + k < 65535; k++)
            {
                m.tris.pushBack({first, static_cast<za::U16>(first + k - 1), static_cast<za::U16>(first + k)});
            }
        }
    }
    m.valid = !m.tris.empty();
    return m.valid ? &m : nullptr;
}

// ----------------------------------------------------------------------------
// The things in the way, posed as the renderer draws them this frame (r_alias.c's R_SetupAliasFrame and
// R_SetupEntityTransform, read only: they run when the entity is drawn, after the view is set up, and a pose or place
// that changed since starts a lerp there from the old one: drawn at the old one this frame).

struct Posed
{
    int              frame{-1}; // host_framecount it was placed for
    bool             valid{false};
    const ModelTris* model{nullptr};
    // What it was placed from: placed again when any differs, even within a frame (the melee strike pass,
    // strikeTarget, places monsters as the hands move, before the frame's server update, which may give that slot
    // another model, e.g. a dying monster's ragdoll "progs/soldier.mdl#rag" with no Quake alias header, or move it on;
    // the view's test and the gore after it want it as drawn).
    const entity_t*   ent{nullptr};
    const qmodel_t*   entModel{nullptr};
    double            msgtime{0.0}, clTime{0.0};
    const aliashdr_t* hdr{nullptr};       // the alias model's header it was posed from (its vertices: vertsOf)
    glm::mat4         m{1.f};             // its model's coordinates to the world, as drawn
    int               pose1{0}, pose2{0}; // an alias model's poses and the blend between them
    float             blend{0.f};
    glm::vec3         lo{0.f}, hi{0.f}; // its box as drawn (its frames' bounds, or a brush model's, placed)
    int               vertsFrame{-1};   // host_framecount its vertices were posed for (only when something comes near)
    za::Vector<glm::vec3> verts;        // world
};
ankerl::unordered_dense::map<int, za::UniquePtr<Posed>> posedCache; // by entity number (pointers into it are kept)

struct Lerped
{
    int       pose1{0}, pose2{0};
    float     blend{0.f};
    glm::vec3 origin{0.f}, angles{0.f};
};

[[nodiscard]] Lerped lerpOf(const entity_t& e, const aliashdr_t* hdr)
{
    Lerped l;
    int    frame = e.frame;
    if (frame < 0 || frame >= hdr->numframes)
    {
        frame = 0;
    }
    int       pose     = hdr->frames[frame].firstpose;
    const int numposes = hdr->frames[frame].numposes;
    float     lerptime = 0.1f;
    if (numposes > 1)
    {
        lerptime = hdr->frames[frame].interval;
        pose += static_cast<int>(cl.time / lerptime) % numposes;
    }
    const bool lerpModels = r_lerpmodels.value && !(e.model->flags & MOD_NOLERP && r_lerpmodels.value != 2);
    if (!lerpModels || (e.lerpflags & LERP_RESETANIM))
    {
        l.pose1 = l.pose2 = pose;
    }
    else if (e.currentpose != pose)
    {
        l.pose1 = l.pose2 = (e.lerpflags & LERP_RESETANIM2) ? pose : e.currentpose; // a lerp starting: at its start
    }
    else
    {
        if (e.lerpflags & LERP_FINISH && numposes == 1)
        {
            l.blend = CLAMP(0.f,
                            static_cast<float>(cl.time - e.lerpstart) / za::fmax(R_FrameLerpFinish(&e) - e.lerpstart, 1e-4f),
                            1.f);
        }
        else
        {
            l.blend = CLAMP(0.f, static_cast<float>(cl.time - e.lerpstart) / lerptime, 1.f);
        }
        l.pose1 = l.blend >= 1.f ? e.currentpose : e.previouspose;
        l.pose2 = e.currentpose;
    }
    l.pose1 = CLAMP(0, l.pose1, hdr->numposes - 1);
    l.pose2 = CLAMP(0, l.pose2, hdr->numposes - 1);

    l.origin = geom::vec(e.origin);
    l.angles = geom::vec(e.angles);
    if (r_lerpmove.value && (e.lerpflags & LERP_MOVESTEP) && !(e.lerpflags & LERP_RESETMOVE))
    {
        const glm::vec3 current{e.currentorigin[0], e.currentorigin[1], e.currentorigin[2]};
        const glm::vec3 currentAngles{e.currentangles[0], e.currentangles[1], e.currentangles[2]};
        if (current != l.origin || currentAngles != l.angles)
        {
            vec3_t startOrigin, startAngles;
            R_MoveLerpStart(&e, startOrigin, startAngles); // a move starting: at its start (where the last is drawn)
            l.origin = geom::vec(startOrigin);
            l.angles = geom::vec(startAngles);
        }
        else
        {
            const float     blend = R_MoveLerpBlend(&e);
            const glm::vec3 previous{e.previousorigin[0], e.previousorigin[1], e.previousorigin[2]};
            const glm::vec3 previousAngles{e.previousangles[0], e.previousangles[1], e.previousangles[2]};
            l.origin    = previous + (current - previous) * blend;
            glm::vec3 d = currentAngles - previousAngles;
            for (int i = 0; i < 3; i++)
            {
                d[i] = d[i] > 180.f ? d[i] - 360.f : d[i] < -180.f ? d[i] + 360.f : d[i];
            }
            l.angles = previousAngles + d * blend;
        }
    }
    return l;
}

// The pose of an alias model's frame that `pose` is in (its bounds), or -1.
[[nodiscard]] int frameOfPose(const aliashdr_t* hdr, int pose)
{
    for (int f = 0; f < hdr->numframes; f++)
    {
        if (pose >= hdr->frames[f].firstpose && pose < hdr->frames[f].firstpose + hdr->frames[f].numposes)
        {
            return f;
        }
    }
    return -1;
}

// Where `e` is drawn this frame and its box (cheap: no vertices yet).
const Posed* posed(int num, const entity_t& e)
{
    Posed& p = qza::stableAt<Posed>(posedCache, num);
    if (p.frame == host_framecount && p.ent == &e && p.entModel == e.model && p.msgtime == e.msgtime && p.clTime == cl.time)
    {
        return p.valid ? &p : nullptr;
    }
    p.frame      = host_framecount;
    p.vertsFrame = -1;
    p.valid      = false;
    p.ent        = &e;
    p.entModel   = e.model;
    p.msgtime    = e.msgtime;
    p.clTime     = cl.time;
    p.hdr        = nullptr;
    // A ragdoll drawn with its skinned model (vr_ragdoll.cpp): its own .mdl's triangles, its vertices as the parts
    // carry them (in the world).
    const qmodel_t* rag = ragdoll::sourceModel(&e);
    // A live one drawn on the authored rig (the grunt, the enforcer: vr_rig2_game.cpp, swapped to its skinned copy while
    // drawn): its .mdl's triangles, its rest vertices skinned with the bones it is drawn with, placed as the copy is.
    const qmodel_t* live = rag ? nullptr : rig2::sourceModel(&e);
    p.model              = trianglesOf(rag ? rag : live ? live : e.model);
    if (!p.model)
    {
        return nullptr;
    }
    if (live)
    {
        const aliashdr_t* hdr = quakeAlias(live);
        if (!hdr || !rig2::liveVertices(num, p.verts) || p.verts.size() != static_cast<za::SizeT>(hdr->numverts))
        {
            return nullptr;
        }
        const Lerped l = lerpOf(e, hdr); // (its place and turn only: the pose is the bones')
        float        m16[16];
        vec3_t       origin{l.origin.x, l.origin.y, l.origin.z}, angles{l.angles.x, l.angles.y, l.angles.z};
        R_EntityMatrix(m16, origin, angles, e.scale);
        VR_AliasPreTransform(&e, m16);
        VR_AliasPostTransform(&e, m16); // (the copy's scale 1, its origin 0: makeSkinnedModel)
        p.m          = glm::make_mat4(m16);
        p.vertsFrame = host_framecount;
        p.lo         = glm::vec3{1e30f};
        p.hi         = glm::vec3{-1e30f};
        for (glm::vec3& v : p.verts)
        {
            v    = glm::vec3{p.m * glm::vec4{v, 1.f}};
            p.lo = glm::min(p.lo, v);
            p.hi = glm::max(p.hi, v);
        }
        p.m = glm::mat4{1.f}; // (its vertices are in the world now, as a ragdoll's)
        p.lo -= glm::vec3{0.5f};
        p.hi += glm::vec3{0.5f};
        p.valid = true;
        return &p;
    }
    if (rag)
    {
        if (!ragdoll::skinnedVertices(num, p.verts, nullptr, true) || p.verts.empty())
        {
            return nullptr;
        }
        p.vertsFrame = host_framecount;
        p.m          = glm::mat4{1.f};
        p.lo         = glm::vec3{1e30f};
        p.hi         = glm::vec3{-1e30f};
        for (const glm::vec3& v : p.verts)
        {
            p.lo = glm::min(p.lo, v);
            p.hi = glm::max(p.hi, v);
        }
        p.lo -= glm::vec3{0.5f};
        p.hi += glm::vec3{0.5f};
        p.valid = true;
        return &p;
    }
    float     m16[16];
    glm::vec3 blo, bhi; // bounds in the model's coordinates
    if (p.model->alias)
    {
        const aliashdr_t* hdr = quakeAlias(e.model);
        if (!hdr || VR_AliasBonePoses(&e, nullptr))
        {
            return nullptr;
        }
        p.hdr          = hdr;
        const Lerped l = lerpOf(e, hdr);
        p.pose1        = l.pose1;
        p.pose2        = l.pose2;
        p.blend        = l.blend;
        vec3_t origin{l.origin.x, l.origin.y, l.origin.z}, angles{l.angles.x, l.angles.y, l.angles.z};
        R_EntityMatrix(m16, origin, angles, e.scale);
        VR_AliasPreTransform(&e, m16);
        ApplyTranslation(m16, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
        ApplyScale(m16, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
        VR_AliasPostTransform(&e, m16);
        blo = glm::vec3{1e30f};
        bhi = glm::vec3{-1e30f};
        for (const int pose : {l.pose1, l.pose2})
        {
            const int                f  = frameOfPose(hdr, pose);
            const maliasframedesc_t& fd = hdr->frames[f >= 0 ? f : 0];
            blo                         = glm::min(blo, glm::vec3{fd.bboxmin.v[0], fd.bboxmin.v[1], fd.bboxmin.v[2]});
            bhi                         = glm::max(bhi, glm::vec3{fd.bboxmax.v[0], fd.bboxmax.v[1], fd.bboxmax.v[2]});
        }
    }
    else
    {
        vec3_t origin, angles{-e.angles[0], e.angles[1], e.angles[2]};
        VectorCopy(e.origin, origin);
        R_EntityMatrix(m16, origin, angles, e.scale);
        VR_BrushTransform(&e, m16);
        blo = geom::vec(e.model->mins);
        bhi = geom::vec(e.model->maxs);
    }
    p.m  = glm::make_mat4(m16);
    p.lo = glm::vec3{1e30f};
    p.hi = glm::vec3{-1e30f};
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 corner{c & 1 ? bhi.x : blo.x, c & 2 ? bhi.y : blo.y, c & 4 ? bhi.z : blo.z};
        const glm::vec3 w{p.m * glm::vec4{corner, 1.f}};
        p.lo = glm::min(p.lo, w);
        p.hi = glm::max(p.hi, w);
    }
    p.lo -= glm::vec3{0.5f}; // a trivertx is rounded
    p.hi += glm::vec3{0.5f};
    p.valid = true;
    return &p;
}

// Its vertices as drawn this frame (the lerp between its two poses), in the world: once a frame, when something is near.
const za::Vector<glm::vec3>& vertsOf(Posed& p)
{
    if (p.vertsFrame == host_framecount)
    {
        return p.verts;
    }
    p.vertsFrame = host_framecount;
    if (p.model->alias)
    {
        const aliashdr_t* hdr = p.hdr;
        if (!hdr) // (a ragdoll's: posed already)
        {
            p.verts.clear();
            return p.verts;
        }
        const auto* base     = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
        const trivertx_t* v1 = base + static_cast<za::SizeT>(p.pose1) * static_cast<za::SizeT>(hdr->numverts);
        const trivertx_t* v2 = base + static_cast<za::SizeT>(p.pose2) * static_cast<za::SizeT>(hdr->numverts);
        p.verts.resize(static_cast<za::SizeT>(hdr->numverts));
        const float b = p.blend;
        for (int i = 0; i < hdr->numverts; i++)
        {
            const glm::vec3 raw{v1[i].v[0] + (v2[i].v[0] - v1[i].v[0]) * b,
                                v1[i].v[1] + (v2[i].v[1] - v1[i].v[1]) * b,
                                v1[i].v[2] + (v2[i].v[2] - v1[i].v[2]) * b};
            p.verts[static_cast<za::SizeT>(i)] = glm::vec3{p.m * glm::vec4{raw, 1.f}};
        }
    }
    else
    {
        p.verts.resize(p.model->brushVerts.size());
        for (za::SizeT i = 0; i < p.verts.size(); i++)
        {
            p.verts[i] = glm::vec3{p.m * glm::vec4{p.model->brushVerts[i], 1.f}};
        }
    }
    return p.verts;
}

// ----------------------------------------------------------------------------
// What is in the way: monsters (alive or dead: corpses; the training dummy) and other players; with objects, the rest
// that is drawn with a model and lies still (items and their boxes, gibs, heads, backpacks, weapons lying round), not
// what flies (missiles, thrown things) nor the level's own brush entities (doors, lifts: the walls' collision).


[[nodiscard]] bool smallBrush(const qmodel_t* m)
{
    for (int i = 0; i < 3; i++)
    {
        if (m->maxs[i] - m->mins[i] > 72.f)
        {
            return false;
        }
    }
    return true;
}

struct Recorded
{
    bool            valid{false};
    const qmodel_t* model{nullptr};
    int             frame{0};
    glm::mat4       toHand{1.f}; // the model's raw coordinates to the hand's frame
    glm::mat4 shapeToHand{1.f}; // ... as last recorded with no wall turning the drawn gun (weaponShape: the pose's gun)
    const qmodel_t*       shapeModel{nullptr};
    int                   shapeFrame{0};
    glm::vec3             handPos{0.f}, handRot{0.f}; // that frame: the hand as drawn (drawnWeaponPoints)
    za::Vector<glm::vec3> prop; // the prop held in the hand alone: its points (propSamples) in the hand's frame
};
struct Through
{
    int       num{0};  // the monster (0: none)
    glm::vec3 at{0.f}; // the face it went in by: a point on it and its outward normal, in the monster's frame (yaw)
    glm::vec3 n{0.f};
};
struct Motion
{
    za::Vector<double> restSeen; // by entity: vr_gametime it last lay on a hand
    Recorded           recorded[2];
    Through            through[2];
    glm::vec3          lastGrip[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's tracked grip as last tested
    bool               lastGripValid[2]{false, false};
    float     phaseLeft[2]{0.f, 0.f};   // s it still passes through (vr_melee_phase_time, from when it last went fast)
    float     releaseLeft[2]{0.f, 0.f}; // s it is still eased out slowly
    bool      phasing[2]{false, false};
    glm::vec3 drawn[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 pressed[2]{glm::vec3{0.f},
                         glm::vec3{0.f}}; // a weapon pressed against the prop in the other hand (held::drawnPush)
    int       appliedFrame = -1;
    double    lastTime     = -1.0;
};
seat::PerSeat<Motion, seat::Lifetime::Managed, seat::Replication::Local> motions{};
Motion&                                                                  motion()
{
    return motions.get(seat::currentCtx({}));
}
// A loose prop lying on `hand` (held up by the hand's body in the physics: box3d::restsOnHand), or a moment ago: it
// doesn't push the hand from under it (the palm stays under what it holds up; the physics keeps them apart).
[[nodiscard]] bool restsOn(Motion& history, int num, int hand)
{
    const auto index = static_cast<za::SizeT>(num);
    if (localpose::host().models.restsOnHand(CL_SeatIndex(), num, hand))
    {
        if (history.restSeen.size() <= index)
            history.restSeen.resize(index + 1, -1.0);
        history.restSeen[index] = vr_gametime;
        return true;
    }
    const double seen = index < history.restSeen.size() ? history.restSeen[index] : -1.0;
    return seen >= 0.0 && vr_gametime - seen < restGrace;
}

// While hosting (the server's entities: its flags say what a thing is); else by the model.
[[nodiscard]] ModelcollideKind kindOf(int num, const entity_t& e, bool hosting, bool* alive = nullptr)
{
    ModelcollideKind kind;
    const bool       brush = e.model->type == mod_brush;
    if (hosting && localpose::host().models.kind(num, brush, brush && smallBrush(e.model), kind, alive))
        return kind;
    if (e.model->type == mod_brush)
    {
        return smallBrush(e.model) ? ModelcollideKind::Object : ModelcollideKind::None;
    }
    const int f = e.model->flags;
    if (f & (EF_ROCKET | EF_GRENADE | EF_TRACER | EF_TRACER2 | EF_TRACER3 | EF_ZOMGIB))
    {
        return ModelcollideKind::None;
    }
    // A physical weapon and non-rotating pickups have no monster flag on the
    // wire. Their replicated weapon/loot metadata distinguishes them from enemies.
    if (const auto* vr = client::entityVr(num); vr && (vr->weaponUid > 0 || vr->loot >= 0))
        return ModelcollideKind::Object;
    return (f & (EF_GIB | EF_ROTATE)) ? ModelcollideKind::Object : ModelcollideKind::Monster;
}

// ----------------------------------------------------------------------------
// The weapons: each hand's as it was drawn last frame (its model's pose, where it is in the hand), and the vertices its
// rays go to (per model and pose: farthest-point samples, the model's raw coordinates).


struct SampleKey
{
    const qmodel_t* model;
    int             pose;
    bool            operator==(const SampleKey&) const = default;
};
struct Samples
{
    za::String            name;
    za::Vector<glm::vec3> raw;
};
ankerl::unordered_dense::map<SampleKey, za::UniquePtr<Samples>, cachekey::ModelIndexHash> samplesCache; // (pointers into it are kept)

const za::Vector<glm::vec3>* samplesOf(const qmodel_t* model, int frame)
{
    const aliashdr_t* hdr = quakeAlias(model);
    if (!hdr)
    {
        return nullptr;
    }
    const int pose = hdr->frames[frame >= 0 && frame < hdr->numframes ? frame : 0].firstpose;
    Samples&  s    = qza::stableAt<Samples>(samplesCache, SampleKey{model, pose});
    if (s.name == model->name)
    {
        return s.raw.empty() ? nullptr : &s.raw;
    }
    s.name = model->name;
    s.raw.clear();
    const auto* verts = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes) +
                        static_cast<za::SizeT>(pose) * static_cast<za::SizeT>(hdr->numverts);
    // Farthest-point sampling, in the model's own units (its raw vertices scaled by its header): from the vertex
    // farthest from their middle, each next the one farthest from those taken.
    const glm::vec3       scale{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
    za::Vector<glm::vec3> real(static_cast<za::SizeT>(hdr->numverts));
    glm::vec3             middle{0.f};
    for (int i = 0; i < hdr->numverts; i++)
    {
        real[static_cast<za::SizeT>(i)] = glm::vec3{verts[i].v[0], verts[i].v[1], verts[i].v[2]} * scale;
        middle += real[static_cast<za::SizeT>(i)];
    }
    middle /= static_cast<float>(hdr->numverts);
    za::Vector<float> nearest(real.size(), 1e30f);
    za::SizeT         next     = 0;
    float             farthest = -1.f;
    for (za::SizeT i = 0; i < real.size(); i++)
    {
        if (const float d = glm::distance(real[i], middle); d > farthest)
        {
            farthest = d;
            next     = i;
        }
    }
    const int count = za::min(sampleCount, hdr->numverts);
    s.raw.reserve(static_cast<za::SizeT>(count));
    for (int k = 0; k < count; k++)
    {
        s.raw.pushBack(glm::vec3{verts[next].v[0], verts[next].v[1], verts[next].v[2]});
        const glm::vec3 taken = real[next];
        float           best  = -1.f;
        for (za::SizeT i = 0; i < real.size(); i++)
        {
            nearest[i] = za::fmin(nearest[i], glm::distance(real[i], taken));
            if (nearest[i] > best)
            {
                best = nearest[i];
                next = i;
            }
        }
        if (best <= 0.f)
        {
            break;
        }
    }
    return s.raw.empty() ? nullptr : &s.raw;
}

// The hand's frame (its forward, right and up at `pos`).
[[nodiscard]] glm::mat4 handFrame(const glm::vec3& pos, const glm::vec3& rot)
{
    glm::vec3 f, r, u;
    hands::angleVectors(rot, f, r, u);
    glm::mat4 m{1.f};
    m[0] = glm::vec4{f, 0.f};
    m[1] = glm::vec4{r, 0.f};
    m[2] = glm::vec4{u, 0.f};
    m[3] = glm::vec4{pos, 1.f};
    return m;
}

// ----------------------------------------------------------------------------
// The test.

struct Tri
{
    glm::vec3 a, e1, e2;
    glm::vec3 lo, hi;
    int       owner;
};

// Runs of a model's triangles in its own order (neighbours, mostly: a limb's), under one box: a ray skips a run at once.
constexpr za::U32 chunkSize = 8;
struct Chunk
{
    glm::vec3 lo, hi;
    za::U32   first, count;
};

struct Plane
{
    glm::vec3 n;
    float     c; // the push p must have dot(p, n) >= c
};

struct Stats
{
    int models{0};    // near the weapon (their boxes)
    int triangles{0}; // theirs near it (summed over the rounds)
    int rays{0};
    int rounds{0};
    int planes{0};
    int entity{0}; // the last one that stopped it
};

struct Result
{
    glm::vec3 push{0.f};  // the least move out
    glm::vec3 given{0.f}; // as much of it as is given (vr_model_collide_max)
    bool      blocked{false};
    Stats     stats;
};

struct Ray
{
    glm::vec3 a, b;
    bool      hand;         // the hand's own: counts only if it ends inside
    bool      blade{false}; // to a point of a running chainsaw's bar: may sink into a monster (vr_chainsaw.cpp)
};

za::Vector<Tri>   tris;   // the triangles near the rays
za::Vector<Chunk> chunks; // and their runs
za::Vector<Ray>   rays;
za::Vector<Plane> planes;
struct Candidates
{
    za::Vector<int> nearby;   // all obstacles
    za::Vector<int> monsters; // a chainsaw's bar sinks into these
    za::Vector<int> live;     // a hand's way into a living body
};
mem::Scratch<Candidates> candidates{"model contacts"};

// The first place `ray` goes into a triangle's front (`s` along it, 0..1), and after it the first place it comes out
// of the same model (1: it doesn't before its end).
struct Crossing
{
    bool      in{false};
    float     sIn{2.f}, sOut{1.f};
    glm::vec3 n{0.f};   // outward, unit
    int       owner{0}; // the entity
};

[[nodiscard]] Crossing cross(const Ray& ray)
{
    Crossing        c;
    const glm::vec3 d   = ray.b - ray.a;
    const glm::vec3 rlo = glm::min(ray.a, ray.b), rhi = glm::max(ray.a, ray.b);
    int             inTri   = -1;
    constexpr int   maxOuts = 32;
    float           outS[maxOuts];
    int             outOwner[maxOuts];
    int             outs = 0;
    for (const Chunk& k : chunks)
    {
        if (k.hi.x < rlo.x || k.hi.y < rlo.y || k.hi.z < rlo.z || k.lo.x > rhi.x || k.lo.y > rhi.y || k.lo.z > rhi.z)
        {
            continue;
        }
        for (za::SizeT i = k.first; i < k.first + k.count; i++)
        {
            const Tri& t = tris[i];
            if (t.hi.x < rlo.x || t.hi.y < rlo.y || t.hi.z < rlo.z || t.lo.x > rhi.x || t.lo.y > rhi.y || t.lo.z > rhi.z)
            {
                continue;
            }
            const glm::vec3 pv  = glm::cross(d, t.e2);
            const float     det = glm::dot(t.e1, pv);
            if (za::fabs(det) < 1e-9f)
            {
                continue;
            }
            const float     inv = 1.f / det;
            const glm::vec3 tv  = ray.a - t.a;
            const float     u   = glm::dot(tv, pv) * inv;
            if (u < 0.f || u > 1.f)
            {
                continue;
            }
            const glm::vec3 qv = glm::cross(tv, t.e1);
            const float     v  = glm::dot(d, qv) * inv;
            if (v < 0.f || u + v > 1.f)
            {
                continue;
            }
            const float s = glm::dot(t.e2, qv) * inv;
            if (s < 0.f || s > 1.f)
            {
                continue;
            }
            // Quake's models are wound clockwise seen from outside (both kinds: glquake culled GL_FRONT): cross(e1, e2)
            // points in, and det = -dot(d, cross(e1, e2)) is negative going into the model through its front.
            if (det < 0.f)
            {
                if (s < c.sIn)
                {
                    c.sIn = s;
                    inTri = static_cast<int>(i);
                }
            }
            else if (outs < maxOuts)
            {
                outS[outs]       = s;
                outOwner[outs++] = t.owner;
            }
        }
    }
    if (inTri < 0)
    {
        return c;
    }
    c.in         = true;
    const Tri& t = tris[static_cast<za::SizeT>(inTri)];
    for (int i = 0; i < outs; i++)
    {
        if (outOwner[i] == t.owner && outS[i] > c.sIn && outS[i] < c.sOut)
        {
            c.sOut = outS[i];
        }
    }
    c.n     = -glm::normalize(glm::cross(t.e1, t.e2)); // out
    c.owner = t.owner;
    return c;
}

// The triangles of the entities near the weapon that are within `lo`..`hi`.
void gather(const glm::vec3& lo, const glm::vec3& hi, Stats& stats)
{
    tris.clear();
    chunks.clear();
    for (const int num : candidates.nearby)
    {
        Posed& p = qza::stableAt<Posed>(posedCache, num);
        if (p.hi.x < lo.x || p.hi.y < lo.y || p.hi.z < lo.z || p.lo.x > hi.x || p.lo.y > hi.y || p.lo.z > hi.z)
        {
            continue;
        }
        const za::Vector<glm::vec3>& verts = vertsOf(p);
        for (const auto& tri : p.model->tris)
        {
            if (tri[0] >= verts.size() || tri[1] >= verts.size() || tri[2] >= verts.size())
            {
                continue;
            }
            const glm::vec3& a   = verts[tri[0]];
            const glm::vec3& b   = verts[tri[1]];
            const glm::vec3& c   = verts[tri[2]];
            const glm::vec3  tlo = glm::min(a, glm::min(b, c)), thi = glm::max(a, glm::max(b, c));
            if (thi.x < lo.x || thi.y < lo.y || thi.z < lo.z || tlo.x > hi.x || tlo.y > hi.y || tlo.z > hi.z)
            {
                continue;
            }
            if (chunks.empty() || chunks.back().count == chunkSize || tris.back().owner != num)
            {
                chunks.pushBack(Chunk{tlo, thi, static_cast<za::U32>(tris.size()), 0});
            }
            Chunk& k = chunks.back();
            k.lo     = glm::min(k.lo, tlo);
            k.hi     = glm::max(k.hi, thi);
            k.count++;
            tris.pushBack(Tri{a, b - a, c - a, tlo, thi, num});
        }
    }
    stats.triangles += static_cast<int>(tris.size());
}

// Why `hand` is not tested this frame (nullptr: it is), against what vr_model_collide says (1 monsters, 2 objects too).
[[nodiscard]] const char* notTested(const hands::State& s, int hand)
{
    auto&           history = motion();
    const Recorded& r       = history.recorded[hand];
    if (!vr_model_collide.value)
    {
        return "vr_model_collide 0";
    }
    // (Its place only says how the blade slides: Quake/game/vr_embedhold.cpp. Stopped at the body, it would never go deeper.)
    if (axestick::handOnBlade(hand))
    {
        return "holding a blade in a body";
    }
    // A prop held in one hand (a club): its drawn model, against the monsters (archive/ROUND21.md, "Held props against
    // weapons, monsters and walls").
    if (s.valid && held::heldAlone(hand))
    {
        return vr_held_collide_monsters.value ? nullptr : "holding a thing (vr_held_collide_monsters 0)";
    }
    if (!s.valid || !r.valid)
    {
        return "no weapon drawn";
    }
    if (r.model != weapons::heldModel(hand))
    {
        return "the weapon changed";
    }
    const int slot = weapons::heldSlot(hand);
    if (slot < 0)
    {
        return "not a weapon";
    }
    if (slot == weapons::fistSlot() && !vr_model_collide_hands.value)
    {
        return "an empty hand (vr_model_collide_hands 0)";
    }
    // Not the helping hand of a two-handed grip (drawn on the weapon it helps hold), not a gun carried by its foregrip,
    // not at a holster or another hotspot, not holding a thing or the flashlight.
    if (twohand::helping(hand) || twohand::carrying(hand))
    {
        return "two-handed: the helping hand, or a carried gun";
    }
    // (HS_*_2H_GRAB only says the hands are 5..25 units apart: helping() is the grip.)
    const int hs = s.hotspot[hand];
    if (hs != body::HS_NONE && hs != body::HS_OFFHAND_2H_GRAB && hs != body::HS_MAINHAND_2H_GRAB)
    {
        return "at a holster, or passing the weapon to the other hand";
    }
    if (held::heldEntity(hand) || lighter::held(hand) || flashlight::holds(hand))
    {
        return "holding a thing or the flashlight";
    }
    const bool         hosting = svstatus::local().active;
    box3d::RagdollHold limb;
    if (hosting ? localpose::host().hands.body(CL_SeatIndex(), hand, limb) : netrag::heldBody(CL_SeatIndex(), hand) != 0)
        return "holding a ragdoll's limb";
    if (box3d::PropDragHold drag; hosting && localpose::host().hands.drag(CL_SeatIndex(), hand, drag))
        return "dragging a big prop by its surface (drawn on it: vr_view_hands.cpp limbHold)";
    return nullptr;
}

[[nodiscard]] bool tested(const hands::State& s, int hand)
{
    return !notTested(s, hand);
}

// The samples of the prop `num` held in a hand, in the world as drawn this frame: an alias model's vertices (as a
// weapon's), a brush model's box (its corners and its faces' middles).
za::Vector<glm::vec3>        propPoints;
const za::Vector<glm::vec3>* propSamples(int num)
{
    const entity_t& e = cl_entities[num];
    propPoints.clear();
    if (e.model->type == mod_alias)
    {
        const za::Vector<glm::vec3>* raw = samplesOf(ragdoll::ownModel(e), e.frame);
        if (!raw)
        {
            return nullptr;
        }
        const glm::mat4 toWorld = grasp::shapeToWorld(e, false);
        for (const glm::vec3& v : *raw)
        {
            propPoints.pushBack(glm::vec3{toWorld * glm::vec4{v, 1.f}});
        }
        return &propPoints;
    }
    glm::vec3 lo, hi;
    if (!held::drawnBox(num, lo, hi))
    {
        return nullptr;
    }
    const glm::mat3 axes = held::axesFromAngles(e.angles, e.model->type == mod_brush);
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    const glm::vec3 mid = (lo + hi) * 0.5f, half = (hi - lo) * 0.5f;
    for (int i = 0; i < 8; i++)
    {
        const glm::vec3 c{(i & 1) ? 1.f : -1.f, (i & 2) ? 1.f : -1.f, (i & 4) ? 1.f : -1.f};
        propPoints.pushBack(origin + axes * (mid + c * half));
    }
    for (int i = 0; i < 3; i++)
    {
        glm::vec3 d{0.f};
        d[i] = half[i];
        propPoints.pushBack(origin + axes * (mid + d));
        propPoints.pushBack(origin + axes * (mid - d));
    }
    return &propPoints;
}

// A hand gone into a live monster's body (his note 2026-11-01 18:55: "If I push my hand hard enough into an enemy grunt,
// it can actually get through the grunt and then I'm able to grab the backpack while the grunt is facing me"): the push
// lets go at twice vr_model_collide_max, and the hand's own ray (handRayLength behind it) starts inside a body deeper
// than that, so a hand pushed on went through. Now its grip's way from one frame to the next is followed: crossing a
// living monster's surface inwards (not swinging through it: updatePhase) it is drawn held out by the face it went in
// by (kept in the monster's frame: turning and walking with it) however deep, until it comes back out in front of that
// face, moves throughReach clear of the body's drawn box, goes throughMost in (a monster walking into you: let go, as
// before), or the monster dies. Its grabs take hold where it is drawn (vr_foegrab.cpp: not the backpack behind it).
constexpr float throughReach = 16.f; // units off the body's drawn box a hand gone into it must get to be free of it
constexpr float throughMost  = 40.f; // units: the most such a hand is drawn held out by


[[nodiscard]] glm::mat3 yawTurn(const entity_t& e)
{
    const float y = glm::radians(e.angles[1]);
    return glm::mat3{glm::vec3{za::cos(y), za::sin(y), 0.f},
                     glm::vec3{-za::sin(y), za::cos(y), 0.f},
                     glm::vec3{0.f, 0.f, 1.f}};
}

// The push of `hand` out of the models near it, from its tracked pose.
// `phase`: the hand swings (updatePhase): the monsters (and corpses, other players) don't stop it; the things lying
// about still do.
Result test(const hands::State& s, int hand, bool phase)
{
    auto&                        history = motion();
    Result                       result;
    const Recorded&              r = history.recorded[hand];
    glm::vec3                    propOffset{0.f};
    const int                    prop    = held::heldAlone(hand, &propOffset);
    const za::Vector<glm::vec3>* samples = prop ? propSamples(prop) : samplesOf(r.model, r.frame);
    if (!samples)
    {
        return result;
    }
    const float most = za::fmax(vr_model_collide_max.value, 0.f) * 0.01f * units::metresToUnits();
    if (most <= 0.f)
    {
        return result;
    }

    // The rays: from the hand to the weapon's samples, and to the hand from behind it (towards the chest). A held
    // prop's samples are in the world already (drawn in the hand this frame, the hand with it: propOffset).
    const glm::vec3 grip    = s.pos[hand] + propOffset;
    const glm::mat4 toWorld = prop ? glm::mat4{1.f} : handFrame(grip, s.visualRot[hand]) * r.toHand;
    glm::vec3       torso   = s.playerOrigin;
    torso.z += vr_floor_offset.value + vr_gun_z_offset.value + 40.f;
    const float toTorso = glm::distance(torso, grip);
    rays.clear();
    if (toTorso > 1.f)
    {
        rays.pushBack(Ray{grip + (torso - grip) * (za::fmin(handRayLength, toTorso) / toTorso), grip, true});
    }
    // The ogres' chainsaw with its chain running: its bar cuts into monsters, this deep (vr_chainsaw_overlap).
    const float sink    = prop ? 0.f : chainsaw::sinkDepth(hand, r.model);
    const float barFrom = sink > 0.f ? chainsaw::barStart(r.model) : 0.f;
    for (const glm::vec3& v : *samples)
    {
        rays.pushBack(Ray{grip, glm::vec3{toWorld * glm::vec4{v, 1.f}}, false, sink > 0.f && v.x >= barFrom});
    }
    glm::vec3 lo = grip, hi = grip;
    for (const Ray& ray : rays)
    {
        lo = glm::min(lo, glm::min(ray.a, ray.b));
        hi = glm::max(hi, glm::max(ray.a, ray.b));
    }
    // (The grip's way since the last test: into a live monster's body? Not a jump: a teleport, a hand taken back.)
    const bool path = history.lastGripValid[hand] && glm::distance(history.lastGrip[hand], grip) < throughMost && !phase;
    const glm::vec3 from        = history.lastGrip[hand];
    history.lastGrip[hand]      = grip;
    history.lastGripValid[hand] = true;
    if (path)
    {
        lo = glm::min(lo, from);
        hi = glm::max(hi, from);
    }

    // The entities whose boxes (all their frames', turned) are near the weapon's, pushed as far as it may be.
    const bool hosting = svstatus::local().active;
    const int  mode    = static_cast<int>(vr_model_collide.value);
    const int  heldA = held::heldEntity(0), heldB = held::heldEntity(1);
    // (A ragdoll a hand holds by a limb, or a big prop it drags by its surface: the hands and the weapons pass into it,
    // as into a carried thing.)
    const auto grasped = [hosting](int hand)
    {
        if (!hosting)
            return netrag::heldBody(CL_SeatIndex(), hand);
        const auto&        contacts = localpose::host().hands;
        box3d::RagdollHold limb;
        if (contacts.body(CL_SeatIndex(), hand, limb))
            return limb.num;
        box3d::PropDragHold drag;
        return contacts.drag(CL_SeatIndex(), hand, drag) ? drag.num : 0;
    };
    const int ragA = grasped(0), ragB = grasped(1);
    auto&     live = candidates.live;
    live.clear();
    const glm::vec3 reachLo = lo - glm::vec3{2.f * most + 1.f}, reachHi = hi + glm::vec3{2.f * most + 1.f};
    candidates.nearby.clear();
    candidates.monsters.clear();
    for (const int num : entlists::here(ENTLIST_MODEL))
    {
        const entity_t& e = cl_entities[num];
        if (!e.model || e.msgtime != cl.mtime[0] || num == cl.viewentity || num == heldA || num == heldB || num == ragA ||
            num == ragB || e.alpha == ENTALPHA_ZERO || (e.model->type != mod_alias && e.model->type != mod_brush))
        {
            continue;
        }
        // Its model's bounds (all its frames, turned any way), scaled as it is drawn (its scale, the networked one),
        // and moved by the networked offset.
        float grow = VR_EntityScale(&e); // (and a prop's Size)
        float pad  = 0.f;
        if (const client::EntityVr* net = client::entityVr(num))
        {
            grow *= 1.f + za::fmax(0.f, za::fmax(net->scale.x, za::fmax(net->scale.y, net->scale.z)));
            pad = glm::length(net->offset) * grow + glm::length(net->scaleOrigin) * glm::length(net->scale);
        }
        glm::vec3 elo, ehi;
        for (int i = 0; i < 3; i++)
        {
            elo[i] = e.origin[i] + e.model->rmins[i] * grow - pad;
            ehi[i] = e.origin[i] + e.model->rmaxs[i] * grow + pad;
        }
        if (ehi.x < reachLo.x || ehi.y < reachLo.y || ehi.z < reachLo.z || elo.x > reachHi.x || elo.y > reachHi.y ||
            elo.z > reachHi.z)
        {
            continue;
        }
        bool                   alive = false;
        const ModelcollideKind kind  = kindOf(num, e, hosting, &alive);
        if (kind == ModelcollideKind::None || (kind == ModelcollideKind::Object && (mode < 2 || prop)) ||
            (kind == ModelcollideKind::Monster && phase)) // (a held prop pushes things lying there)
        {
            continue;
        }
        if (kind == ModelcollideKind::Object && hosting && vr_model_collide_rest.value && restsOn(history, num, hand))
        {
            continue;
        }
        // Its box as drawn this frame (its frames' bounds, placed as it is drawn).
        const Posed* p = posed(num, e);
        if (p && !(p->hi.x < reachLo.x || p->hi.y < reachLo.y || p->hi.z < reachLo.z || p->lo.x > reachHi.x ||
                   p->lo.y > reachHi.y || p->lo.z > reachHi.z))
        {
            candidates.nearby.pushBack(num);
            if (kind == ModelcollideKind::Monster)
            {
                candidates.monsters.pushBack(num);
                if (alive)
                    live.pushBack(num);
            }
        }
    }
    // A hand gone into a live body (Through): still in it? (Out in front of the face it went in by, clear of the body's
    // drawn box, or the body no more: free of it.)
    Through& th = history.through[hand];
    if (th.num >= cl.num_entities)
        th = {};
    if (th.num > 0)
    {
        const entity_t& e = cl_entities[th.num];
        const Posed* tp = hosting && localpose::host().models.liveMonster(th.num) && e.model ? posed(th.num, e) : nullptr;
        const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
        const glm::mat3 turn    = yawTurn(e);
        const bool      inFront = glm::dot(grip - (origin + turn * th.at), turn * th.n) > 0.f;
        const bool      clear   = !tp || grip.x < tp->lo.x - throughReach || grip.y < tp->lo.y - throughReach ||
                                  grip.z < tp->lo.z - throughReach || grip.x > tp->hi.x + throughReach ||
                                  grip.y > tp->hi.y + throughReach || grip.z > tp->hi.z + throughReach;
        if (inFront || clear)
        {
            th = Through{};
        }
    }
    result.stats.models = static_cast<int>(candidates.nearby.size());
    if (candidates.nearby.empty())
    {
        return result;
    }

    // Rounds: the rays (moved by the push so far) against the triangles near them; each ray that goes into a model's
    // front, a plane its part inside must leave; the push, the least move out of every plane found (Gauss-Seidel).
    planes.clear();
    glm::vec3 p{0.f};
    int       sunk      = 0; // vr_debug_chainsaw 2: the bar's rays let into a monster, and how deep the deepest went in
    float     sunkDepth = 0.f;
    for (int round = 0; round < rounds; round++)
    {
        // The triangles near the rays as the push so far moves them (each ray then skips the runs away from it).
        result.stats.rounds++;
        gather(lo + p - glm::vec3{margin}, hi + p + glm::vec3{margin}, result.stats);
        if (round == 0)
        {
            // Its grip's way into a live monster's front (Through), and the face it went in by held: the first plane.
            if (path && th.num == 0 && !live.empty() && !tris.empty())
            {
                const Crossing c = cross(Ray{from, grip, false});
                if (c.in && za::find(live.begin(), live.end(), c.owner) != live.end())
                {
                    const entity_t& e    = cl_entities[c.owner];
                    const glm::mat3 back = glm::transpose(yawTurn(e));
                    th.num               = c.owner;
                    th.at = back * (from + (grip - from) * c.sIn - glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
                    th.n  = back * c.n;
                }
            }
            if (th.num > 0)
            {
                const entity_t& e    = cl_entities[th.num];
                const glm::mat3 turn = yawTurn(e);
                const glm::vec3 n    = turn * th.n;
                const glm::vec3 at   = glm::vec3{e.origin[0], e.origin[1], e.origin[2]} + turn * th.at;
                planes.pushBack(Plane{n, margin - glm::dot(grip - at, n)});
                result.stats.entity = th.num;
            }
        }
        if (tris.empty() && planes.empty())
        {
            break;
        }
        bool found = round == 0 && !planes.empty();
        for (const Ray& ray : rays)
        {
            const Ray moved{ray.a + p, ray.b + p, ray.hand, ray.blade};
            result.stats.rays++;
            const Crossing c = cross(moved);
            if (!c.in || (ray.hand && c.sOut < 1.f))
            {
                continue; // clear (the hand's ray: the hand is out, past what it crosses)
            }
            const glm::vec3 d       = moved.b - moved.a;
            const glm::vec3 entry   = moved.a + d * c.sIn;
            const glm::vec3 deepest = moved.a + d * c.sOut;
            float depth = glm::dot(entry - deepest, c.n); // of the part inside, below the surface it went in by
            if (ray.blade &&
                za::find(candidates.monsters.begin(), candidates.monsters.end(), c.owner) != candidates.monsters.end())
            {
                sunk++;
                sunkDepth = za::fmax(sunkDepth, depth);
                depth -= sink + margin; // a running chainsaw's bar: in this far (and no margin)
            }
            if (depth + margin <= 0.f)
            {
                continue;
            }
            planes.pushBack(Plane{c.n, depth + margin + glm::dot(p, c.n)});
            result.stats.entity = c.owner;
            found               = true;
        }
        if (!found)
        {
            break;
        }
        for (int sweep = 0; sweep < 16; sweep++)
        {
            float worst = 0.f;
            for (const Plane& plane : planes)
            {
                const float short_ = plane.c - glm::dot(p, plane.n);
                if (short_ > 0.f)
                {
                    p += plane.n * short_;
                    worst = za::fmax(worst, short_);
                }
            }
            if (worst < 0.01f)
            {
                break;
            }
        }
        if (glm::length(p) >= 2.f * most && th.num == 0)
        {
            break; // it lets go anyway (not a hand gone into a live body: held out of it, up to throughMost)
        }
    }
    result.stats.planes = static_cast<int>(planes.size());
    if (sunk && vr_debug_chainsaw.value >= 2.f)
    {
        Con_Printf("chainsaw bar in a monster: %d rays, the deepest %.2f units in, %.2f let in; push %.2f\n",
                   sunk,
                   sunkDepth,
                   sink,
                   glm::length(p));
    }
    result.push      = p;
    result.blocked   = glm::length(p) > 0.f;
    const float len  = glm::length(p);
    float       give = len <= most ? 1.f : za::fmax(0.f, 2.f - len / most); // past it: less, then none
    if (th.num > 0)
    {
        if (len > throughMost)
        {
            th = Through{}; // (a monster walking into you: let go, as before)
        }
        else
        {
            give = 1.f; // (gone into a live body: held out of it however deep)
        }
    }
    result.given = p * give;
    return result;
}

// ----------------------------------------------------------------------------
// The pushes, drawn.

// Melee phasing (archive/ROUND21.md, "Melee phasing"): a hand swinging at least vr_melee_phase_speed, and for
// vr_melee_phase_time after it slowed, passes through the monsters (test's `phase`), its push let go at once (easeIn);
// when it ends in one, it is eased back out (releaseEase), not snapped out (easeIn) in a frame: until the push is
// reached (or releaseTime, at most).
constexpr float releaseEase = 0.06f; // s (time constant): pushed back out of a monster after a swing went into it,
constexpr float releaseTime = 0.5f;  // at most this long after the phasing ended

// The melee weapons' models (QC WeaponIdToModel: the axe, Mjolnir and MG3's Super Axe, the knights' swords, the
// chainsaw, the crowbar, the dagger, the spear): they always phase; a gun or a held prop also needs vr_melee_phase_hold.
constexpr const char* meleeModels[]{"progs/v_axe.mdl",
                                    "progs/v_hammer.mdl",
                                    "progs/v_ksword.mdl",
                                    "progs/v_hksword.mdl",
                                    "progs/v_chainsaw.mdl",
                                    "progs/v_crowbar.mdl",
                                    "progs/v_shadaxe3.mdl#vr" /* AD support: the Shadow Axe */,
                                    "progs/v_dagger.mdl",
                                    "progs/v_spear.mdl"};

[[nodiscard]] bool meleeModel(const qmodel_t* model)
{
    if (!model)
    {
        return false;
    }
    const za::SizeT len = ZA_STRLEN(model->name);
    for (const char* m : meleeModels)
    {
        const za::SizeT n = ZA_STRLEN(m);
        if (len >= n && !q_strcasecmp(model->name + (len - n), m))
        {
            return true;
        }
    }
    return false;
}

// Whether what `hand` holds may phase: a fist or a melee weapon; a gun or a prop held alone with vr_melee_phase_hold.
[[nodiscard]] bool phaseable(int hand)
{
    const bool hold = vr_melee_phase_hold.value != 0.f;
    if (held::heldAlone(hand))
    {
        return hold;
    }
    if (weapons::heldSlot(hand) == weapons::fistSlot() || meleeModel(weapons::heldModel(hand)))
    {
        return true;
    }
    return hold;
}

// Once a frame (beginView), before the test: whether `hand` passes through the monsters this frame.
void updatePhase(const hands::State& s, int hand, float dt)
{
    auto&       history = motion();
    const bool  was     = history.phasing[hand];
    const bool  on      = s.valid && phaseable(hand);
    const float speed   = s.valid ? glm::length(s.vel[hand]) : 0.f;
    const bool  fast    = on && speed >= za::fmax(vr_melee_phase_speed.value, 0.1f);
    if (!on)
    {
        history.phaseLeft[hand] = 0.f;
    }
    else if (fast)
    {
        history.phaseLeft[hand] = za::fmax(vr_melee_phase_time.value, 0.f);
    }
    else
    {
        history.phaseLeft[hand] = za::fmax(history.phaseLeft[hand] - dt, 0.f);
    }
    history.phasing[hand] = on && (fast || history.phaseLeft[hand] > 0.f);
    if (history.phasing[hand])
    {
        history.releaseLeft[hand] = 0.f;
    }
    else if (was)
    {
        history.releaseLeft[hand] = releaseTime;
    }
    else
    {
        history.releaseLeft[hand] = za::fmax(history.releaseLeft[hand] - dt, 0.f);
    }
    if (vr_debug_model_collide.value >= 1.f && was != history.phasing[hand])
    {
        Con_Printf("melee phase %s: %s at t %.3f, %.2f m/s\n",
                   hand == HAND_MAIN ? "main" : "off",
                   history.phasing[hand] ? "on" : "off",
                   cl.time,
                   speed);
    }
}


void drawDebug(const hands::State& s, int hand, const Result& res)
{
    auto&                        history = motion();
    const Recorded&              r       = history.recorded[hand];
    const za::Vector<glm::vec3>* samples = samplesOf(r.model, r.frame);
    if (!samples)
    {
        return;
    }
    // The weapon's rays where it is tracked (grey) and drawn (green; red while pushed), and the push.
    const glm::vec3 grip    = s.pos[hand];
    const glm::mat4 toWorld = handFrame(grip, s.visualRot[hand]) * r.toHand;
    const glm::vec4 tracked{0.6f, 0.6f, 0.6f, 0.5f};
    const glm::vec4 shown = res.blocked ? glm::vec4{1.f, 0.2f, 0.1f, 0.9f} : glm::vec4{0.2f, 1.f, 0.3f, 0.9f};
    for (const glm::vec3& v : *samples)
    {
        const glm::vec3 w{toWorld * glm::vec4{v, 1.f}};
        lines::line(grip, w, 0.08f, tracked, tracked);
        lines::line(grip + history.drawn[hand], w + history.drawn[hand], 0.12f, shown, shown);
    }
    lines::line(grip, grip + history.drawn[hand], 0.2f, glm::vec4{1.f, 1.f, 0.f, 1.f}, glm::vec4{1.f, 1.f, 0.f, 1.f});
}

} // namespace

int strikeTarget(int hand, const glm::vec3& lo, const glm::vec3& hi)
{
    if (hand < 0 || hand > 1 || !phaseable(hand))
    {
        return 0;
    }
    const bool hosting = svstatus::local().active;
    const int  heldA = held::heldEntity(0), heldB = held::heldEntity(1);
    const auto apart = [&](const glm::vec3& a, const glm::vec3& b)
    { return b.x < lo.x || b.y < lo.y || b.z < lo.z || a.x > hi.x || a.y > hi.y || a.z > hi.z; };
    for (const int num : entlists::here(ENTLIST_MODEL))
    {
        const entity_t& e = cl_entities[num];
        if (!e.model || e.msgtime != cl.mtime[0] || num == cl.viewentity || num == heldA || num == heldB ||
            e.alpha == ENTALPHA_ZERO || e.model->type != mod_alias)
        {
            continue;
        }
        const float grow = VR_EntityScale(&e);
        glm::vec3   elo, ehi;
        for (int i = 0; i < 3; i++)
        {
            elo[i] = e.origin[i] + e.model->rmins[i] * grow;
            ehi[i] = e.origin[i] + e.model->rmaxs[i] * grow;
        }
        if (apart(elo, ehi) || kindOf(num, e, hosting) != ModelcollideKind::Monster)
        {
            continue;
        }
        const Posed* p = posed(num, e);
        if (p && !apart(p->lo, p->hi))
        {
            return num;
        }
    }
    return 0;
}

void beginView(hands::State& s)
{
    auto&      history = motion();
    const bool again   = history.appliedFrame == host_framecount;
    if (!again)
    {
        history.appliedFrame = host_framecount;
        const float dt = history.lastTime >= 0.0 ? static_cast<float>(za::clamp(vr_gametime - history.lastTime, 0.0, 0.1))
                                                 : 0.f;
        history.lastTime = vr_gametime;
        for (int hand = 0; hand < 2; hand++)
        {
            Result res;
            updatePhase(s, hand, dt);
            if (tested(s, hand))
            {
                QVR_PROFILE("model collide");
                res = test(s, hand, history.phasing[hand]);
            }
            else
            {
                history.through[hand]       = Through{};
                history.lastGripValid[hand] = false;
            }
            const glm::vec3 target = res.given;
            // Out at once (nearly), back in more slowly; a swing that passed into a monster, out of it smoothly.
            // Phasing: the push let go at once.
            const bool  deeper = glm::dot(target - history.drawn[hand], target) > 0.f;
            const float tau    = history.phasing[hand] ? easeIn
                                 : deeper              ? (history.releaseLeft[hand] > 0.f ? releaseEase : easeIn)
                                                       : easeOut;
            if (!deeper && glm::length(target) > 0.f)
            {
                history.releaseLeft[hand] = 0.f; // out where it is pushed to: as any contact from here
            }
            history.drawn[hand] += (target - history.drawn[hand]) * (dt > 0.f ? 1.f - za::exp(-dt / tau) : 1.f);
            if (glm::length(history.drawn[hand]) < 1e-3f && glm::length(target) == 0.f)
            {
                history.drawn[hand] = glm::vec3{0.f};
            }
            if (vr_debug_model_collide.value >= 1.f && (res.blocked || glm::length(history.drawn[hand]) > 0.f))
            {
                const Stats& st = res.stats;
                Con_Printf(
                    "model collide %s: t %.3f push %.2f (%.2f %.2f %.2f) given %.2f drawn %.2f (%.2f %.2f %.2f); ent %d, "
                    "%d models, %d tris, %d rays, %d rounds, %d planes%s\n",
                    hand == HAND_MAIN ? "main" : "off",
                    cl.time,
                    glm::length(res.push),
                    res.push.x,
                    res.push.y,
                    res.push.z,
                    glm::length(res.given),
                    glm::length(history.drawn[hand]),
                    history.drawn[hand].x,
                    history.drawn[hand].y,
                    history.drawn[hand].z,
                    st.entity,
                    st.models,
                    st.triangles,
                    st.rays,
                    st.rounds,
                    st.planes,
                    history.phasing[hand] ? "; phasing" : (history.releaseLeft[hand] > 0.f ? "; released" : ""));
            }
            if (vr_debug_model_collide.value >= 2.f && tested(s, hand) && !held::heldAlone(hand))
            {
                drawDebug(s, hand, res);
            }
            history.pressed[hand] = held::drawnPush(hand) + view::handPress(hand);
            if (vr_debug_model_collide.value >= 1.f && glm::length(history.pressed[hand]) > 0.f)
            {
                Con_Printf("model collide %s: pressed by the prop in the other hand %.2f (%.2f %.2f %.2f)\n",
                           hand == HAND_MAIN ? "main" : "off",
                           glm::length(history.pressed[hand]),
                           history.pressed[hand].x,
                           history.pressed[hand].y,
                           history.pressed[hand].z);
            }
        }
    }
    for (int hand = 0; hand < 2; hand++)
    {
        s.pos[hand] += history.drawn[hand] + history.pressed[hand];
        // (A prop held in it, moved with it: out of the models, and pressed back by the other, empty hand,
        // view::handPress; drawnPush is a weapon hand's only.)
        held::viewPush(hand, history.drawn[hand] + history.pressed[hand]);
    }
}

void endView(hands::State& s, const entity_s* const weapon[2], const bool mirrored[2])
{
    auto& history = motion();
    for (int hand = 0; hand < 2; hand++)
    {
        // The weapon as drawn, in the frame of the hand as drawn (a gun carried off its handle too: in the frame of the
        // hand carrying it, as it is carried; the walls hold it out, vr_handpose.cpp, though the models don't: notTested).
        Recorded&       r = history.recorded[hand];
        const entity_t* e = weapon[hand];
        r.valid           = e && e->model && quakeAlias(e->model);
        if (r.valid)
        {
            r.model = e->model;
            r.frame = e->frame;
            // (vrfeel2: the hand as drawn resting on a ledge's top, its weapon with it: climb::restShift)
            r.handPos = s.pos[hand] + climb::restShift(hand);
            r.handRot = s.visualRot[hand];
            r.toHand  = glm::inverse(handFrame(r.handPos, s.visualRot[hand])) * grasp::shapeToWorld(*e, mirrored[hand]);
            // The pose's gun (weaponShape) is the gun as no wall turns it: drawn tilted up or slid at a wall
            // (flatscreen play, flatsight's vr_flat_wall_tilt / _slide), the model stood up to 0.3 units elsewhere in
            // the hand's frame (18 degrees), the level gun's depth in the wall moved with the tilt's ease, and the tilt
            // went on and off every three frames (flatsweep's long gun standing at the wall looking 25 down: 0.95 units
            // a frame for good). Kept while turned, for the same model and frame.
            glm::vec3       wallShift{0.f};
            const glm::mat3 wallTurn   = flatplay::drawnWallTurn(hand, wallShift);
            const bool      wallTurned = wallTurn[0][0] + wallTurn[1][1] + wallTurn[2][2] < 3.f - 1e-6f ||
                                         glm::length(wallShift) > 1e-4f;
            if (!wallTurned || r.model != r.shapeModel || r.frame != r.shapeFrame)
            {
                r.shapeToHand = r.toHand;
                r.shapeModel  = r.model;
                r.shapeFrame  = r.frame;
            }
        }
        // And the prop it holds alone, from the hand as drawn with it (moved by meeting the other's, a wall or the body: a
        // crate on the floor the body held off its place in the hand pushed the hand up for good, 10 units in a second).
        r.prop.clear();
        glm::vec3 propOffset{0.f};
        if (const int prop = s.valid ? held::heldAlone(hand, &propOffset) : 0)
        {
            if (const za::Vector<glm::vec3>* pts = propSamples(prop))
            {
                const glm::mat4 fromWorld = glm::inverse(handFrame(s.pos[hand] + propOffset, s.visualRot[hand]));
                for (const glm::vec3& w : *pts)
                {
                    r.prop.pushBack(glm::vec3{fromWorld * glm::vec4{w, 1.f}});
                }
            }
        }

        // What the game reads: as tracked.
        const glm::vec3 moved = history.drawn[hand] + history.pressed[hand];
        s.pos[hand] -= moved;
        if (s.muzzleValid[hand])
        {
            s.muzzle[hand] -= moved;
        }
        if (s.grip2HValid[hand])
        {
            s.grip2H[hand] -= moved;
        }
        if (s.magBoxValid[hand] && !s.magBoxEmbedded[hand]) // (not a stuck gun's: holdpoint)
        {
            s.magBox[hand][0] -= moved; // (its attached magazine: grips and hits on it are the tracked hands')
        }
    }
}

bool weaponShape(int hand, const glm::vec3& rot, za::Vector<glm::vec3>& out)
{
    auto& history = motion();
    out.clear();
    const Recorded& r    = history.recorded[hand];
    const glm::mat4 turn = handFrame(glm::vec3{0.f}, rot);
    if (r.valid && r.model == weapons::heldModel(hand))
    {
        if (const za::Vector<glm::vec3>* samples = samplesOf(r.model, r.frame))
        {
            const glm::mat4 toWorld = turn * r.shapeToHand;
            for (const glm::vec3& v : *samples)
            {
                out.pushBack(glm::vec3{toWorld * glm::vec4{v, 1.f}});
            }
        }
    }
    if (held::heldAlone(hand))
    {
        for (const glm::vec3& v : r.prop)
        {
            out.pushBack(glm::vec3{turn * glm::vec4{v, 1.f}});
        }
    }
    return !out.empty();
}

bool drawnWeaponPoints(int hand, za::Vector<glm::vec3>& out, glm::vec3& from)
{
    auto& history = motion();
    out.clear();
    const Recorded&              r       = history.recorded[hand];
    const za::Vector<glm::vec3>* samples = r.valid ? samplesOf(r.model, r.frame) : nullptr;
    if (!samples)
    {
        return false;
    }
    const glm::mat4 toWorld = handFrame(r.handPos, r.handRot) * r.toHand;
    for (const glm::vec3& v : *samples)
    {
        out.pushBack(glm::vec3{toWorld * glm::vec4{v, 1.f}});
    }
    from = r.handPos;
    return !out.empty();
}

bool drawnTriangles(const entity_t& e, int num, za::Vector<glm::vec3>& out)
{
    out.clear();
    Posed* p = const_cast<Posed*>(posed(num, e));
    if (!p || !p->model->alias)
    {
        return false;
    }
    const za::Vector<glm::vec3>& v = vertsOf(*p);
    out.reserve(p->model->tris.size() * 3);
    for (const auto& t : p->model->tris)
    {
        if (t[0] >= v.size() || t[1] >= v.size() || t[2] >= v.size())
        {
            continue; // (as gather)
        }
        out.pushBack(v[t[0]]);
        out.pushBack(v[t[1]]);
        out.pushBack(v[t[2]]);
    }
    return true;
}

glm::vec3 drawnOffset(int hand)
{
    auto& history = motion();
    return hand == 0 || hand == 1 ? history.drawn[hand] + history.pressed[hand] : glm::vec3{0.f};
}

Contact localContactImpl(int seat, int hand)
{
    Contact result;
    if (seat >= 0 && hand >= 0 && hand <= 1)
        seat::withLocalSeat(seat,
                            [&](const SeatCtx& ctx)
        {
            const auto& m = motions.get(ctx);
            result        = {m.through[hand].num, m.drawn[hand] + m.pressed[hand]};
        });
    return result;
}
#ifndef QVR_NO_TESTS
bool checkSeatMotion(const SeatCtx& first, const SeatCtx& second)
{
    auto&      a    = motions.get(first);
    auto&      b    = motions.get(second);
    const auto oldA = a.drawn[1], oldB = b.drawn[1];
    a.drawn[1]    = {1.f, 2.f, 3.f};
    b.drawn[1]    = {4.f, 5.f, 6.f};
    const bool ok = &a != &b && drawnOffset(1) == b.drawn[1] + b.pressed[1] && a.drawn[1].x == 1.f;
    a.drawn[1]    = oldA;
    b.drawn[1]    = oldB;
    return ok;
}
#endif

void forget(const qmodel_s* model)
{
    const auto it = modelTris.find(model);
    if (it != modelTris.end() && it->second)
    {
        it->second->name.clear(); // (made again at the next look: trianglesOf compares the name)
    }
}

namespace
{
void forget(Motion& history)
{
    for (int hand = 0; hand < 2; hand++)
    {
        history.drawn[hand] = history.pressed[hand] = glm::vec3{0.f};
        history.phaseLeft[hand] = history.releaseLeft[hand] = 0.f;
        history.phasing[hand]                               = false;
        history.recorded[hand]                              = Recorded{};
        history.through[hand]                               = Through{};
        history.lastGripValid[hand]                         = false;
    }
    posedCache.clear();
    // The models' triangles and samples too, made again as needed: a brush submodel's slot and name (*N) are the next
    // map's, and a slot reused by another game's model of the same name may have other vertices (the old triangles'
    // indices past the new ones' end).
    modelTris.clear();
    samplesCache.clear();
    history.restSeen.clear();
    history.appliedFrame = -1;
    history.lastTime     = -1.0;
}
} // namespace

void reset()
{
    forget(motion());
}


namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the hands against models, and the models'
// triangles (a slot may be another model's).
mem::Reset modelcollideClientStateReset{"modelcollide",
                                        mem::ResetEvent::ClientState,
                                        mem::ResetPhase::State,
                                        [](const SeatCtx& ctx) { forget(motions.get(ctx)); }};
} // namespace

// vr_model_collide_bench reach <entity>: at each corner of ragdoll `num` as drawn, whether a fist there finds it
// (strikeTarget, as near as a strike looks): how many don't, how far the body lies from its pelvis.
static void reachCheck(int num)
{
    za::Vector<glm::vec3> body;
    glm::quat             turn;
    glm::vec3             pelvis;
    float                 scale = 1.f;
    if (!ragdoll::drawnPart(num, 0, turn, pelvis, scale) || !ragdoll::skinnedVertices(num, body, nullptr, true))
    {
        Con_Printf("reach: entity %d is no ragdoll\n", num);
        return;
    }
    const glm::vec3 grow{za::fmax(vr_melee_world_pass_reach.value, 0.f)};
    float           far    = 0.f;
    int             missed = 0;
    for (const glm::vec3& v : body)
    {
        far = za::fmax(far, glm::distance(v, pelvis));
        missed += strikeTarget(0, v - grow, v + grow) != num;
    }
    Con_Printf("reach: entity %d: %d of %d corners missed, the farthest %.0f units out\n",
               num,
               missed,
               static_cast<int>(body.size()),
               far);
}

void bench_f()
{
    auto&               history = motion();
    const hands::State& s       = hands::current();
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(1), "reach"))
    {
        reachCheck(Q_atoi(Cmd_Argv(2)));
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "probe"))
    {
        // vr_model_collide_bench probe: a ray from the head along the view (200 units) against every model near it:
        // each triangle it crosses, going in (its front) or out.
        glm::vec3 f, r, u;
        hands::angleVectors(s.headAngles, f, r, u);
        const Ray ray{s.head, s.head + f * 200.f, false};
        candidates.nearby.clear();
        tris.clear();
        for (int num = 1; num < cl.num_entities; num++)
        {
            const entity_t& e = cl_entities[num];
            if (!e.model || e.msgtime != cl.mtime[0] || num == cl.viewentity ||
                (e.model->type != mod_alias && e.model->type != mod_brush))
            {
                continue;
            }
            if (posed(num, e))
            {
                candidates.nearby.pushBack(num);
            }
        }
        Stats st;
        gather(glm::min(ray.a, ray.b), glm::max(ray.a, ray.b), st);
        const za::Vector<Tri> all = tris;
        for (za::SizeT i = 0; i < all.size(); i++)
        {
            tris.clear();
            tris.resize(1, all[i]);
            chunks.clear();
            chunks.resize(1, Chunk{all[i].lo, all[i].hi, 0, 1});
            const Crossing c = cross(ray);
            // One triangle: an entry is a front; else test it reversed for a back.
            if (c.in)
            {
                Con_Printf("probe: in  at %.1f units, entity %d (%s)\n",
                           c.sIn * 200.f,
                           all[i].owner,
                           cl_entities[all[i].owner].model->name);
                continue;
            }
            Tri back = all[i];
            za::genericSwap(back.e1, back.e2);
            tris.clear();
            tris.resize(1, back);
            if (const Crossing b = cross(ray); b.in)
            {
                Con_Printf("probe: out at %.1f units, entity %d (%s)\n",
                           b.sIn * 200.f,
                           all[i].owner,
                           cl_entities[all[i].owner].model->name);
            }
        }
        return;
    }
    const int n = Cmd_Argc() > 1 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 1000;
    for (int hand = 1; hand >= 0; hand--)
    {
        const char* name = hand == HAND_MAIN ? "main" : "off";
        if (const char* why = notTested(s, hand))
        {
            Con_Printf("vr_model_collide_bench: %s hand: not tested (%s)\n", name, why);
            continue;
        }
        za::Vector<double> us;
        us.reserve(static_cast<za::SizeT>(n));
        Result res;
        for (int i = 0; i < n; i++)
        {
            for (auto& entry : posedCache)
            {
                entry.second->frame = -1; // posed afresh each time, as each frame
            }
            const auto t0 = za::Clock::nowNanoseconds();
            res           = test(s, hand, false);
            us.pushBack(za::nanosecondsToMicroseconds(za::Clock::nowNanoseconds() - t0));
        }
        za::quickSort(us.begin(), us.end());
        const Stats& st = res.stats;
        if (Cmd_Argc() > 2)
        {
            for (const int num : candidates.nearby)
            {
                const Posed& p = qza::stableAt<Posed>(posedCache, num);
                Con_Printf("  near: %d %s, drawn (%.0f %.0f %.0f)..(%.0f %.0f %.0f)\n",
                           num,
                           cl_entities[num].model->name,
                           p.lo.x,
                           p.lo.y,
                           p.lo.z,
                           p.hi.x,
                           p.hi.y,
                           p.hi.z);
            }
        }
        if (const za::Vector<glm::vec3>* samples = samplesOf(history.recorded[hand].model, history.recorded[hand].frame))
        {
            // The weapon's reach: its farthest sample from the hand, and the muzzle.
            const glm::mat4 toWorld = handFrame(s.pos[hand], s.visualRot[hand]) * history.recorded[hand].toHand;
            float           reach   = 0.f;
            glm::vec3       tip{0.f};
            for (const glm::vec3& v : *samples)
            {
                const glm::vec3 w{toWorld * glm::vec4{v, 1.f}};
                if (glm::distance(w, s.pos[hand]) > reach)
                {
                    reach = glm::distance(w, s.pos[hand]);
                    tip   = w;
                }
            }
            Con_Printf("  hand (%.1f %.1f %.1f), farthest sample (%.1f %.1f %.1f) %.1f units away, muzzle %.1f units away\n",
                       s.pos[hand].x,
                       s.pos[hand].y,
                       s.pos[hand].z,
                       tip.x,
                       tip.y,
                       tip.z,
                       reach,
                       s.muzzleValid[hand] ? glm::distance(s.muzzle[hand], s.pos[hand]) : -1.f);
        }
        Con_Printf(
            "vr_model_collide_bench: %s hand, %s, %d times: min %.1f us, median %.1f, 99%% %.1f, max %.1f; %d models "
            "near, %d triangles, %d rays, %d rounds, %d planes; push %.2f units\n",
            name,
            history.recorded[hand].model ? history.recorded[hand].model->name : "?",
            n,
            us.front(),
            us[us.size() / 2],
            us[za::min(us.size() - 1, us.size() * 99 / 100)],
            us.back(),
            st.models,
            st.triangles,
            st.rays,
            st.rounds,
            st.planes,
            glm::length(res.push));
    }
}

} // namespace qvr::modelcollide
