// Drawing an authored skeleton as a skinned model. The file registry lives in vr_rig2_files.cpp.

#include "Zancle/Base/Strchr.hpp"
#include "q_types.h"
#include "client_seat.h"
#include "vr_random.hpp"
#include "vr_client.hpp"
#include "vr_rig2.hpp"
#include "vr_seat.hpp"
#include "vr_api_render.h"
#include "q_defs.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "vr_rigpose.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_geom_closest.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>

#include <stdio.h>
#include <stdlib.h>

namespace qvr::rig2
{

namespace
{

constexpr const char* skinnedSuffix = "#rig2";

// A drawn subject (drawPosed), swapped while a frame draws (swapModels / restoreModels).
struct Drawn
{
    int             num{-1}; // its entity (-1: a fresh slot, nobody's yet)
    const qmodel_t* model{nullptr};
    int             frame{-1}; // host_framecount it was published at
    int             bones{0};
    float           skin[maxBones * 12]{};
    qmodel_t*       skinned{nullptr}; // its model on the authored rig (swapModels)
    // swapped, each seat's (split12: its client world's entity at num, swapped and put back in that seat's frame; one
    // record had seat 2's swap keep seat 1's lerp, its walk drawn from the other seat's)
    struct Swap
    {
        qmodel_t* original{nullptr};
        short     previousPose{0}, currentPose{0};
        float     lerpStart{0.f}, lerpTime{0.f};
        byte      lerpFlags{0};
        bool      swapped{false};
    };
    Swap                sw[MAX_SPLITSEATS];
    [[nodiscard]] Swap& here()
    {
        return sw[CL_SeatIndex()];
    }
    [[nodiscard]] const Swap& here() const
    {
        return sw[CL_SeatIndex()];
    }
    [[nodiscard]] bool anySwapped() const
    {
        return sw[0].swapped || sw[1].swapped || sw[2].swapped || sw[3].swapped;
    }
    int     drawsFrame{-1}, draws{0}, lastDraws{0}; // its bone matrices handed to the renderer (vr_rig2_draw_info)
    int     studioFrame{-1};    // the Rig Studio's pose published at (drawPosed: the game's drawLive yields to it)
    za::U32 serial{0};          // its publish (drawnSerial's at it): liveKey, what liveVertices makes of it the same
    rigpose::Rigid F[maxBones]; // the bones as published (drawnBone: a ragdoll made of it starts there)
    PosedLegs      legs;        // ... its legs before its feet were planted (keepLegs),
    za::U32        legsOf{0};   // the publish they belong to
    int            legsFrom{0}, legsTo{0}; // ... the frames they are between
    float          legsBlend{0.f};
    za::U32        poseSerial{0}; // questopt5-10: its skin's pose serial (VR_NewPoseSerial), a new one when it changed
};
// questopt5-10: a publish's skin before it (publishDrawn: compared with the new one)
struct PoseScratch
{
    float skin[maxBones * 12]{};
};
PoseScratch poseScratch; // seat-shared: within one publish
struct DrawnList
{
    za::Vector<Drawn> slots;
    za::Vector<int>   at; // entity number -> its slot (whose num is another's: the slot given on)
};
DrawnList drawn;
za::U32   drawnSerial = 0; // publishDrawn's count (the main thread): each publish its own Drawn::serial

// Entity `num`'s slot (one at most: publishDrawn), else nullptr. By index: the renderer asks for every alias entity's
// bones several times a view, and a slot is 2.5 KB.
[[nodiscard]] Drawn* drawnOf(int num)
{
    const int at = num >= 0 && num < static_cast<int>(drawn.at.size()) ? drawn.at[static_cast<za::SizeT>(num)] : -1;
    return at >= 0 && drawn.slots[static_cast<za::SizeT>(at)].num == num ? &drawn.slots[static_cast<za::SizeT>(at)] : nullptr;
}

// Client entity `e`'s slot while it is swapped for its skinned model (swapModels), else nullptr.
[[nodiscard]] Drawn* swappedOf(const entity_t* e)
{
    Drawn* d = drawn.slots.empty() ? nullptr : drawnOf(client::entityNumber(e, cl_max_edicts));
    return d && d->here().swapped && e->model == d->skinned ? d : nullptr;
}

// The generation each skinned model was made from (rebuilt when the rig's weights change: a reload)
struct Made
{
    qmodel_t*       mod{nullptr};
    const qmodel_t* src{nullptr}; // the .mdl it was made of (skinnedOf)
    int             generation{-1};
    double          aoLookedAt{-1.0}; // its occlusion looked for (made before it was baked: once a second until it is)
};
za::Vector<Made> made;

// The skinned model's vertices shaded as the game draws its .mdl's rest pose (pose 0) through the alias renderer
// (gl_mesh.c, PV_QUAKE1): its dequantised place (vr_mdldequant.cpp's offset from the stored bytes), its smoothed normal
// (vr_mdldequant.cpp's, else the table's), its own baked occlusion (vr_ao.cpp; negated in the normal's 4th byte, the
// shaders' PoseAO; 0: none yet). The bones' blend moves the places and turns the normals (the alias shader).
// Returns whether its occlusion was there to fill.
bool shadeLikeMdl(qmodel_t* src, const aliashdr_t* sh, iqmvert_t* verts, int numVerts)
{
    const auto*          desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(sh) + sh->meshdesc);
    const unsigned char* ao   = VR_AliasVertexAO(src, sh); // [pose * numverts + vertex], 255 open
    mdldequant::prepare(src);                              // (its offsets now if not uploaded yet)
    for (int v = 0; v < numVerts; v++)
    {
        const int   mv = desc[v].vertindex;
        iqmvert_t&  o  = verts[v];
        signed char n[3];
        mdldequant::restVertex(sh, v, o.xyz, n);
        for (int i = 0; i < 3; i++)
        {
            o.norm[i] = static_cast<za::I8>(n[i]);
        }
        o.norm[3] = ao ? static_cast<za::I8>(
                             -za::clamp(static_cast<int>(static_cast<float>(ao[mv]) * (127.f / 255.f) + 0.5f), 1, 127))
                       : 0;
    }
    return ao != nullptr;
}

// A skinned model made before its .mdl's occlusion was baked (queued then): filled once it is, looked for once a second.
void catchUpAO(qmodel_t* sk, qmodel_t* src)
{
    auto*       hdr   = static_cast<aliashdr_t*>(Mod_Extradata(sk));
    auto*       verts = hdr ? reinterpret_cast<iqmvert_t*>(reinterpret_cast<byte*>(hdr) + hdr->vertexes) : nullptr;
    const auto* sh    = src ? static_cast<const aliashdr_t*>(Mod_Extradata(src)) : nullptr;
    if (!verts || !sh || hdr->numverts_vbo <= 0 || verts[0].norm[3] < 0)
    {
        return;
    }
    for (Made& m : made)
    {
        if (m.mod != sk || (realtime - m.aoLookedAt < 1.0 && realtime >= m.aoLookedAt))
        {
            continue;
        }
        m.aoLookedAt = realtime;
        if (VR_AliasVertexAO(src, sh) && shadeLikeMdl(src, sh, verts, hdr->numverts_vbo))
        {
            GLMesh_DeleteVertexBuffer(sk);
            GLMesh_LoadVertexBuffer(sk, hdr);
        }
    }
}

// `model`'s skinned model: the one made of it while it still is (loaded, its data cached, its name, asked for in this
// map as `model` was: Mod_EmptyOldSlots), else Mod_ForName's (which loads it again). As the ragdolls' (vr_ragdoll.cpp).
[[nodiscard]] qmodel_t* skinnedOf(const qmodel_t* model)
{
    for (const Made& m : made)
    {
        const za::SizeT len = m.src == model ? ZA_STRLEN(model->name) : 0;
        if (len > 0 && !m.mod->needload && m.mod->type == mod_alias && m.mod->lastmap == model->lastmap &&
            !ZA_STRNCMP(m.mod->name, model->name, len) && !ZA_STRCMP(m.mod->name + len, skinnedSuffix) &&
            Cache_Check(&m.mod->cache))
        {
            return m.mod;
        }
    }
    char name[MAX_QPATH];
    q_snprintf(name, sizeof(name), "%s%s", model->name, skinnedSuffix);
    return Mod_ForName(name, false);
}

} // namespace

bool unswapped(int num, entity_t& out)
{
    if (num <= 0 || num >= cl_max_edicts || !cl_entities)
    {
        return false;
    }
    out = cl_entities[num];
    if (const Drawn* d = drawnOf(num); d && d->here().swapped && out.model == d->skinned)
    {
        out.model        = d->here().original;
        out.previouspose = d->here().previousPose;
        out.currentpose  = d->here().currentPose;
        out.lerpstart    = d->here().lerpStart;
        out.lerptime     = d->here().lerpTime;
        out.lerpflags    = d->here().lerpFlags;
    }
    return true;
}

bool drawnNow(int num)
{
    const Drawn* d = drawnOf(num);
    return d && d->frame == host_framecount;
}

// ---- Drawing ----

namespace
{
void publishDrawn(int                   entnum,
                  const qmodel_t*       model,
                  const rigpose::Rigid* F,
                  int                   numBones,
                  bool                  studio,
                  za::U32               hidden = 0,
                  const Stretches*      st     = nullptr)
{
    if (entnum < 0)
    {
        return; // (no entity: no slot of its own to find again)
    }
    Drawn* d = drawnOf(entnum);
    if (d && !studio && d->studioFrame >= host_framecount - 1)
    {
        return; // (the Rig Studio's pose of its subject this frame or the last: its own)
    }
    if (!d)
    {
        // (a slot drawn by nobody lately reused: the drawn entities' list stays as long as the most drawn at once)
        for (Drawn& x : drawn.slots)
        {
            d = !d && x.frame < host_framecount - 2 && !x.anySwapped() ? &x : d;
        }
    }
    if (!d)
    {
        drawn.slots.pushBack(Drawn{});
        d = &drawn.slots.back();
    }
    if (d->num != entnum)
    {
        *d = Drawn{};
        if (entnum >= static_cast<int>(drawn.at.size()))
        {
            drawn.at.resize(static_cast<za::SizeT>(entnum) + 1u, -1);
        }
        drawn.at[static_cast<za::SizeT>(entnum)] = static_cast<int>(d - drawn.slots.data());
    }
    const int oldBones = d->bones;
    ZA_MEMCPY(poseScratch.skin, d->skin, sizeof(d->skin));
    d->num         = entnum;
    d->model       = model;
    d->frame       = host_framecount;
    d->serial      = ++drawnSerial;
    d->studioFrame = studio ? host_framecount : d->studioFrame;
    d->bones       = za::min(numBones, maxBones);
    const Rig* rig = hidden ? rigFor(model) : nullptr;
    for (int b = 0; b < d->bones; b++)
    {
        d->F[b]         = F[b];
        const bool gone = (hidden >> b) & 1u; // (a hidden bone: its vertices at its pivot, its triangles gone)
        glm::mat3  r    = gone ? glm::mat3{0.f} : glm::mat3_cast(F[b].rot);
        glm::vec3  t    = gone ? rigpose::apply(F[b], rig && b < rig->numBones ? rig->bones[b].pivot : glm::vec3{0.f})
                               : F[b].pos;
        for (int i = 0; st && !gone && i < st->n; i++)
        {
            // (the IK stretch: the bone's rest places scaled along its axis about its joint, then turned and moved)
            const BoneStretch& s = st->b[i];
            if (s.bone == b && s.by != 1.f)
            {
                const float k = s.by - 1.f;
                t += r * (-k * glm::dot(s.axis, s.pivot) * s.axis);
                r = r * (glm::mat3{1.f} + k * glm::outerProduct(s.axis, s.axis));
            }
        }
        float* o = d->skin + b * 12;
        for (int row = 0; row < 3; row++)
        {
            o[row * 4 + 0] = r[0][row];
            o[row * 4 + 1] = r[1][row];
            o[row * 4 + 2] = r[2][row];
            o[row * 4 + 3] = t[row];
        }
    }
    if (!d->poseSerial || oldBones != d->bones ||
        ZA_MEMCMP(poseScratch.skin, d->skin, sizeof(float) * 12u * static_cast<za::SizeT>(d->bones)) != 0)
    {
        d->poseSerial = VR_NewPoseSerial();
    }
}
} // namespace

void drawPosed(int entnum, const qmodel_t* model, const rigpose::Rigid* F, int numBones)
{
    publishDrawn(entnum, model, F, numBones, true);
}

void drawLive(int entnum, const qmodel_t* model, const rigpose::Rigid* F, int numBones, za::U32 hidden, const Stretches* st)
{
    publishDrawn(entnum, model, F, numBones, false, hidden, st);
}

void keepLegs(int num, const PosedLegs& legs, int from, int to, float blend)
{
    if (Drawn* d = drawnOf(num))
    {
        d->legs      = legs;
        d->legsOf    = d->serial;
        d->legsFrom  = from;
        d->legsTo    = to;
        d->legsBlend = blend;
    }
}

bool legsOff(int num, LegsOff& out)
{
    const Drawn* d = drawnOf(num);
    if (!d || d->frame < host_framecount - 2 || d->legsOf != d->serial)
    {
        return false;
    }
    out = {0.f, d->legsBlend, d->legsFrom, d->legsTo};
    for (int i = 0; i < 6; i++)
    {
        const int b = d->legs.bone[i];
        if (b < 0 || b >= d->bones)
        {
            return false;
        }
        const rigpose::Rigid &is = d->F[b], &was = d->legs.F[i];
        for (int k = 0; k < 4; k++)
        {
            out.most = za::max(out.most, za::fabs(is.rot[k] - was.rot[k]));
        }
        for (int k = 0; k < 3; k++)
        {
            out.most = za::max(out.most, za::fabs(is.pos[k] - was.pos[k]));
        }
    }
    return true;
}

bool drawnBoneImpl(int num, int b, glm::quat& rot, glm::vec3& pos, bool posedLegs)
{
    const Drawn* d = drawnOf(num);
    if (!d || d->frame < host_framecount - 2 || b < 0 || b >= d->bones)
    {
        return false;
    }
    const rigpose::Rigid* from = &d->F[b];
    for (int i = 0; posedLegs && d->legsOf == d->serial && i < 6; i++)
    {
        from = d->legs.bone[i] == b ? &d->legs.F[i] : from;
    }
    rot = from->rot;
    pos = from->pos;
    return true;
}

qmodel_t* skinnedFor(const qmodel_t* model)
{
    Rig* rig = model ? rigFor(model) : nullptr;
    if (!rig)
    {
        return nullptr;
    }
    qmodel_t* sk = skinnedOf(model);
    if (!sk || sk->type != mod_alias)
    {
        return nullptr;
    }
    // (made again when the rig was read again)
    bool fresh = false;
    for (Made& m : made)
    {
        if (m.mod == sk)
        {
            fresh = true;
            m.src = model;
            if (m.generation != rig->generation)
            {
                Cache_Free(&sk->cache, false);
                m.generation = rig->generation;
                sk           = skinnedOf(model);
            }
        }
    }
    if (!fresh)
    {
        made.pushBack(Made{sk, model, rig->generation});
    }
    if (!sk || sk->type != mod_alias)
    {
        return nullptr;
    }
    catchUpAO(sk, const_cast<qmodel_t*>(model));
    return sk;
}

void prepare()
{
    const clientseat_t* net = seat::netIfMade(CL_SeatIndex());
    if (!net || !net->cstate.worldmodel)
    {
        return;
    }
    const client_state_t& c = net->cstate;
    for (int i = 1; i < MAX_MODELS && c.model_precache[i]; i++)
    {
        qmodel_t* m = c.model_precache[i];
        if (m->type != mod_alias || ZA_STRCHR(m->name, '#'))
        {
            continue;
        }
        (void)skinnedFor(m);
    }
}

void swapModels()
{
    if (cls.state != ca_connected || !cl_entities)
    {
        return;
    }
    restoreModels(); // split18: last frame's swaps put back, never dropped (see ragdoll::swapModels)
    for (Drawn& d : drawn.slots)
    {
        d.here().swapped = false;
        if (d.frame < host_framecount - 2 || d.num <= 0 || d.num >= cl_max_edicts)
        {
            continue;
        }
        entity_t* e = &cl_entities[d.num];
        if (e->model != d.model)
        {
            continue;
        }
        qmodel_t* sk = skinnedFor(d.model);
        if (!sk)
        {
            continue;
        }
        d.here().original     = e->model;
        d.skinned             = sk;
        d.here().previousPose = e->previouspose;
        d.here().currentPose  = e->currentpose;
        d.here().lerpStart    = e->lerpstart;
        d.here().lerpTime     = e->lerptime;
        d.here().lerpFlags    = e->lerpflags;
        e->model              = sk;
        e->previouspose = e->currentpose = 0;
        e->lerpflags &= static_cast<byte>(~(LERP_RESETANIM | LERP_RESETANIM2));
        d.here().swapped = true;
    }
}

void restoreModels()
{
    for (Drawn& d : drawn.slots)
    {
        if (!d.here().swapped || d.num <= 0 || d.num >= cl_max_edicts)
        {
            continue;
        }
        entity_t* e = &cl_entities[d.num];
        if (e->model == d.skinned)
        {
            e->model        = d.here().original;
            e->previouspose = d.here().previousPose;
            e->currentpose  = d.here().currentPose;
            e->lerpstart    = d.here().lerpStart;
            e->lerptime     = d.here().lerpTime;
            // Its frame lerp's flags back, not its move lerp's: drawing it (R_SetupEntityTransform) spent a
            // LERP_RESETMOVE (a new entity's, a teleport's), and putting that back reset its move lerp every frame
            // after: a walking grunt drawn at each step's end, jumping up to 15 units ten times a second (ROUND23,
            // "Armed grunts choppy").
            e->lerpflags = static_cast<byte>((d.here().lerpFlags & ~LERP_RESETMOVE) | (e->lerpflags & LERP_RESETMOVE));
        }
        d.here().swapped = false;
    }
}

int bonePoses(const entity_t* e, const float** matrices, za::U32* serial)
{
    Drawn* d = swappedOf(e);
    if (!d)
    {
        return 0;
    }
    if (serial)
    {
        *serial = d->poseSerial;
    }
    if (!matrices)
    {
        return d->bones;
    }
    *matrices = d->skin;
    if (d->drawsFrame != host_framecount)
    {
        d->lastDraws  = d->drawsFrame == host_framecount - 1 ? d->draws : 0;
        d->drawsFrame = host_framecount;
        d->draws      = 0;
    }
    d->draws++;
    return d->bones;
}

bool liveKey(int num, za::U32& serial, int& generation)
{
    const Drawn* found = drawnOf(num);
    if (!found || found->frame < host_framecount - 2 || !found->model || found->model->type != mod_alias ||
        found->bones <= 0)
    {
        return false;
    }
    const Drawn& d   = *found;
    const Rig*   rig = rigFor(d.model);
    serial           = d.serial;
    generation       = rig ? rig->generation : -1;
    return true;
}

namespace
{
// Entity num's .mdl rest vertices skinned one by one with the bones it is drawn with (liveVertices, livePoints).
struct LiveSkin
{
    const Drawn*      d{nullptr};
    const Rig*        rig{nullptr};
    const aliashdr_t* sh{nullptr};
    const trivertx_t* rest{nullptr}; // pose 0

    // False: not drawn on the authored rig lately, or no .mdl vertices to read.
    [[nodiscard]] bool find(int num)
    {
        d = drawnOf(num);
        if (!d || d->frame < host_framecount - 2 || !d->model || d->model->type != mod_alias || d->bones <= 0)
        {
            return false;
        }
        rig = rigFor(d->model);
        sh  = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(d->model)));
        if (!rig || !sh || sh->poseverttype != aliashdr_t::PV_QUAKE1 || !sh->vertexes || sh->numverts <= 0)
        {
            return false;
        }
        rest = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(sh) + sh->vertexes);
        return true;
    }

    [[nodiscard]] const float* skinOf(int bone) const // (3x4 rows, as the renderer's)
    {
        return d->skin + za::clamp(bone, 0, d->bones - 1) * 12;
    }
    [[nodiscard]] glm::vec3 place(int bone, const glm::vec3& r) const
    {
        const float* o = skinOf(bone);
        return glm::vec3{o[0] * r.x + o[1] * r.y + o[2] * r.z + o[3],
                         o[4] * r.x + o[5] * r.y + o[6] * r.z + o[7],
                         o[8] * r.x + o[9] * r.y + o[10] * r.z + o[11]};
    }
    // (a normal: the bone's linear part on the rest normal, blended as the place is; its length left to the caller)
    [[nodiscard]] glm::vec3 turn(int bone, const glm::vec3& n) const
    {
        const float* o = skinOf(bone);
        return glm::vec3{o[0] * n.x + o[1] * n.y + o[2] * n.z,
                         o[4] * n.x + o[5] * n.y + o[6] * n.z,
                         o[8] * n.x + o[9] * n.y + o[10] * n.z};
    }

    [[nodiscard]] glm::vec3 restOf(int v) const
    {
        const trivertx_t& t = rest[v];
        return {t.v[0] * sh->scale[0] + sh->scale_origin[0],
                t.v[1] * sh->scale[1] + sh->scale_origin[1],
                t.v[2] * sh->scale[2] + sh->scale_origin[2]};
    }

    // Vertex `v`; its normal too where asked for.
    [[nodiscard]] glm::vec3 vertex(int v, glm::vec3* normal) const
    {
        const trivertx_t& t = rest[v];
        const glm::vec3   r = restOf(v);
        const Weights* w = v < static_cast<int>(rig->weights.size()) ? &rig->weights[static_cast<za::SizeT>(v)] : nullptr;
        glm::vec3 at{0.f};
        float     sum = 0.f;
        for (int i = 0; w && i < w->n; i++)
        {
            at += w->w[i] * place(w->bone[i], r);
            sum += w->w[i];
        }
        if (normal)
        {
            const glm::vec3 rn{r_avertexnormals[t.lightnormalindex][0],
                               r_avertexnormals[t.lightnormalindex][1],
                               r_avertexnormals[t.lightnormalindex][2]};
            glm::vec3       n{0.f};
            for (int i = 0; w && i < w->n; i++)
            {
                n += w->w[i] * turn(w->bone[i], rn);
            }
            *normal = sum > 0.f ? n / sum : turn(0, rn);
        }
        return sum > 0.f ? at / sum : place(0, r); // (unweighted: bone 0, as its copy draws it)
    }
};
} // namespace

bool liveVertices(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals)
{
    LiveSkin skin;
    if (!skin.find(num))
    {
        return false;
    }
    const auto count = static_cast<za::SizeT>(skin.sh->numverts);
    out.resize(count);
    if (normals)
    {
        normals->resize(count);
    }
    for (za::SizeT v = 0; v < count; v++)
    {
        out[v] = skin.vertex(static_cast<int>(v), normals ? &(*normals)[v] : nullptr);
    }
    return true;
}

bool livePoints(int num, const int* vertices, int count, glm::vec3* out)
{
    LiveSkin skin;
    if (!skin.find(num))
    {
        return false;
    }
    for (int i = 0; i < count; i++)
    {
        if (vertices[i] < 0 || vertices[i] >= skin.sh->numverts)
        {
            return false;
        }
        out[i] = skin.vertex(vertices[i], nullptr);
    }
    return true;
}

namespace
{
// Each bone's box of the rest vertices it holds (LiveSkin::vertex's), a rig's and its model's (liveBox).
struct BoneBoxes
{
    const Rig*            rig{nullptr};
    const aliashdr_t*     sh{nullptr};
    int                   generation{-1};
    bool                  ok{false};
    za::Vector<glm::vec3> box; // lo, hi by turns; lo.x above hi.x: it holds none
};
[[nodiscard]] za::SizeT heldBytes(const BoneBoxes& x) // (vr_mem.hpp)
{
    return mem::heldBytes(x.box);
}
struct BoneBoxList
{
    za::Vector<BoneBoxes> models;
    auto                  members()
    {
        return mem::list(models);
    }
};
// seat-shared: made from the shared models
mem::Cache<BoneBoxList> boneBoxes{"authored rig bone boxes", mem::MapChange | mem::ModelReload | mem::GameDirChange};

[[nodiscard]] const BoneBoxes& boneBoxesOf(const LiveSkin& skin)
{
    BoneBoxes* found = nullptr;
    for (BoneBoxes& x : boneBoxes.models)
    {
        if (x.rig == skin.rig && x.sh == skin.sh)
        {
            found = &x;
            break;
        }
    }
    if (found && found->generation == skin.rig->generation)
    {
        return *found;
    }
    if (!found)
    {
        boneBoxes.models.pushBack(BoneBoxes{});
        found = &boneBoxes.models.back();
    }
    BoneBoxes& x = *found;
    x.rig        = skin.rig;
    x.sh         = skin.sh;
    x.generation = skin.rig->generation;
    x.ok         = true;
    x.box.assign(2u * static_cast<za::SizeT>(maxBones), glm::vec3{0.f});
    for (int b = 0; b < maxBones; b++)
    {
        x.box[2u * static_cast<za::SizeT>(b)]      = glm::vec3{1e30f};
        x.box[2u * static_cast<za::SizeT>(b) + 1u] = glm::vec3{-1e30f};
    }
    for (int v = 0; v < skin.sh->numverts; v++)
    {
        const glm::vec3 r    = skin.restOf(v);
        const auto      hold = [&](int bone)
        {
            const za::SizeT at = 2u * static_cast<za::SizeT>(za::clamp(bone, 0, maxBones - 1));
            x.box[at]          = glm::min(x.box[at], r);
            x.box[at + 1u]     = glm::max(x.box[at + 1u], r);
        };
        const Weights* w   = v < static_cast<int>(skin.rig->weights.size())
                                 ? &skin.rig->weights[static_cast<za::SizeT>(v)]
                                 : nullptr;
        float          sum = 0.f;
        for (int i = 0; w && i < w->n; i++)
        {
            x.ok = x.ok && w->w[i] >= 0.f && w->bone[i] < maxBones;
            sum += w->w[i];
            hold(w->bone[i]);
        }
        if (!(sum > 0.f))
        {
            hold(0); // (unweighted: bone 0)
        }
    }
    return x;
}
} // namespace

bool liveBox(int num, glm::vec3& lo, glm::vec3& hi, za::SizeT& count)
{
    LiveSkin skin;
    if (!skin.find(num))
    {
        return false;
    }
    const BoneBoxes& x = boneBoxesOf(skin);
    if (!x.ok)
    {
        return false;
    }
    lo = glm::vec3{1e30f};
    hi = glm::vec3{-1e30f};
    for (int b = 0; b < maxBones; b++)
    {
        const glm::vec3 &a = x.box[2u * static_cast<za::SizeT>(b)], &z = x.box[2u * static_cast<za::SizeT>(b) + 1u];
        if (a.x > z.x)
        {
            continue;
        }
        const float*    o = skin.skinOf(b);
        const glm::vec3 c = (a + z) * 0.5f, e = (z - a) * 0.5f;
        for (int j = 0; j < 3; j++)
        {
            const float* row = o + 4 * j;
            const float  mid = row[0] * c.x + row[1] * c.y + row[2] * c.z + row[3];
            const float  ext = za::abs(row[0]) * e.x + za::abs(row[1]) * e.y + za::abs(row[2]) * e.z;
            lo[j]            = za::min(lo[j], mid - ext);
            hi[j]            = za::max(hi[j], mid + ext);
        }
    }
    float most = 0.f;
    for (int j = 0; j < 3; j++)
    {
        if (!(za::abs(lo[j]) < 1e20f && za::abs(hi[j]) < 1e20f)) // (a NaN or a runaway: no box)
        {
            return false;
        }
        most = za::max(most, za::abs(lo[j]), za::abs(hi[j]));
    }
    const glm::vec3 pad{0.01f + most * 1e-4f}; // (the sums' rounding)
    lo -= pad;
    hi += pad;
    count = static_cast<za::SizeT>(skin.sh->numverts);
    return true;
}

const qmodel_t* sourceModel(const entity_t* e)
{
    const Drawn* d = swappedOf(e);
    return d ? d->here().original : nullptr;
}

const qmodel_t* studioPosedModel(const entity_t* e)
{
    if (!e || drawn.slots.empty() || !cl_entities)
    {
        return nullptr;
    }
    const Drawn* d = drawnOf(client::entityNumber(e, cl_max_edicts));
    return d && d->studioFrame >= host_framecount - 1 && d->model &&
                   (e->model == d->model || (d->here().swapped && e->model == d->skinned))
               ? d->model
               : nullptr;
}

void drawInfo()
{
    const auto model = [](const char* what, const qmodel_t* m)
    {
        const auto* h = m && m->type == mod_alias
                            ? static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(m)))
                            : nullptr;
        if (!h)
        {
            Con_Printf("  %s: none\n", what);
            return;
        }
        int surfaces = 0;
        for (const aliashdr_t* s = h; s; s = Mod_NextSurface(const_cast<aliashdr_t*>(s)))
        {
            surfaces++;
        }
        const gltexture_t* t = h->gltextures[0][0];
        const gltexture_t* n = t ? TexMgr_NormalMap(const_cast<gltexture_t*>(t)) : nullptr;
        Con_Printf("  %s: %s pv %d surfaces %d verts %d tris %d poses %d bones %d dequant %d flags %d\n",
                   what,
                   m->name,
                   static_cast<int>(h->poseverttype),
                   surfaces,
                   h->numverts_vbo,
                   h->numtris,
                   h->numposes,
                   h->numbones,
                   h->dequant ? 1 : 0,
                   m->flags);
        Con_Printf("  %s skin: %s %dx%d (source %ux%u) flags 0x%x; fullbright %s; normal map %s %dx%d\n",
                   what,
                   t ? t->name : "-",
                   t ? t->width : 0,
                   t ? t->height : 0,
                   t ? t->source_width : 0u,
                   t ? t->source_height : 0u,
                   t ? static_cast<unsigned>(t->flags) : 0u,
                   h->fbtextures[0][0] ? h->fbtextures[0][0]->name : "-",
                   n ? n->name : "-",
                   n ? n->width : 0,
                   n ? n->height : 0);
    };
    if (drawn.slots.empty())
    {
        Con_Printf("rig2 draw: nothing drawn on the authored rig\n");
    }
    for (const Drawn& d : drawn.slots)
    {
        Con_Printf("rig2 draw: entity %d, published frame %d (now %d), swapped %d, drawn %d times last frame\n",
                   d.num,
                   d.frame,
                   host_framecount,
                   d.skinned ? 1 : 0,
                   d.drawsFrame >= host_framecount - 1 ? (d.drawsFrame == host_framecount ? d.draws : d.lastDraws) : 0);
        model("mdl", d.model);
        model("authored", d.skinned);
        if (d.num > 0 && d.num < cl_max_edicts && cl_entities)
        {
            // the per-model shading the renderer looks up (retro textures and lighting: by the model, its name and skin)
            entity_t e = cl_entities[d.num];
            for (int k = 0; k < 2; k++)
            {
                qmodel_t*   m = const_cast<qmodel_t*>(k == 0 ? d.model : d.skinned);
                const auto* h = m && m->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(m)) : nullptr;
                if (!h)
                {
                    continue;
                }
                e.model = m;
                float retro[4], part[4];
                VR_RetroAlias(&e, h, 1, retro, part);
                Con_Printf("  %s retro: set %g, Quake skin %gx%g, light texel share %g\n",
                           k == 0 ? "mdl" : "authored",
                           retro[0],
                           retro[1],
                           retro[2],
                           VR_RetroLightSkinScale(m, h, e.skinnum));
            }
        }
    }
}

bool makeSkinnedModel(qmodel_t* mod)
{
    const za::SizeT len = ZA_STRLEN(mod->name), suffix = ZA_STRLEN(skinnedSuffix);
    if (len <= suffix || ZA_STRCMP(mod->name + len - suffix, skinnedSuffix) != 0)
    {
        return false;
    }
    char base[MAX_QPATH];
    q_strlcpy(base, mod->name, za::min(sizeof(base), len - suffix + 1));
    qmodel_t*  src = Mod_ForName(base, false);
    const Rig* rig = src ? rigFor(src) : nullptr;
    if (!rig || src->type != mod_alias)
    {
        return false;
    }
    const auto* sh = static_cast<const aliashdr_t*>(Mod_Extradata(src));
    if (!sh || sh->poseverttype != aliashdr_t::PV_QUAKE1)
    {
        return false;
    }
    const int numVerts = sh->numverts_vbo, numIndexes = sh->numindexes, numBones = rig->numBones,
              numFrames = za::max(sh->numframes, 1);

    const int       start   = Hunk_LowMark();
    const za::SizeT hdrSize = sizeof(aliashdr_t) + sizeof(maliasframedesc_t) * static_cast<za::SizeT>(numFrames - 1);
    auto*           hdr     = static_cast<aliashdr_t*>(Hunk_Alloc(static_cast<int>(hdrSize)));
    auto*           bones   = static_cast<boneinfo_t*>(Hunk_Alloc(static_cast<int>(sizeof(boneinfo_t)) * numBones));
    auto*           bind    = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*           poses   = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*           verts   = static_cast<iqmvert_t*>(Hunk_Alloc(static_cast<int>(sizeof(iqmvert_t)) * numVerts));
    auto* indexes = static_cast<unsigned short*>(Hunk_Alloc(static_cast<int>(sizeof(unsigned short)) * numIndexes));

    hdr->ident    = sh->ident;
    hdr->version  = sh->version;
    hdr->scale[0] = hdr->scale[1] = hdr->scale[2] = 1.f;
    hdr->boundingradius                           = sh->boundingradius;
    hdr->numskins                                 = sh->numskins;
    hdr->skinwidth                                = sh->skinwidth;
    hdr->skinheight                               = sh->skinheight;
    hdr->numverts                                 = numVerts;
    hdr->numverts_vbo                             = numVerts;
    hdr->numtris                                  = sh->numtris;
    hdr->numframes                                = numFrames;
    hdr->synctype                                 = sh->synctype;
    hdr->flags                                    = sh->flags;
    hdr->size                                     = sh->size;
    hdr->numindexes                               = numIndexes;
    hdr->numposes                                 = 1;
    hdr->numbones                                 = numBones;
    hdr->poseverttype                             = aliashdr_t::PV_IQM;
    hdr->nextsurface                              = 0;
    for (int f = 0; f < numFrames; f++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): numframes >= 1 (Mod_LoadAliasModel's)
        hdr->frames[f]           = sh->frames[za::min(f, sh->numframes - 1)];
        hdr->frames[f].firstpose = 0;
        hdr->frames[f].numposes  = 1;
    }
    ZA_MEMCPY(hdr->gltextures, sh->gltextures, sizeof(hdr->gltextures));
    ZA_MEMCPY(hdr->fbtextures, sh->fbtextures, sizeof(hdr->fbtextures));
    for (int i = 0; i < MAX_SKINS; i++) // the source's texels, as offsets from this header (they are other blocks)
        hdr->texels[i] = sh->texels[i]
                             ? reinterpret_cast<const byte*>(sh) + sh->texels[i] - reinterpret_cast<const byte*>(hdr)
                             : 0;
    for (int b = 0; b < numBones; b++)
    {
        q_strlcpy(bones[b].name, rig->bones[b].name, sizeof(bones[b].name));
        bones[b].parent = -1;
        for (int i = 0; i < 12; i++)
        {
            const float id          = i % 5 == 0 ? 1.f : 0.f;
            bones[b].inverse.mat[i] = id;
            bind[b].mat[i]          = id;
            poses[b].mat[i]         = id;
        }
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(sh) + sh->meshdesc);
    (void)shadeLikeMdl(src, sh, verts, numVerts); // (its occlusion later if not baked yet: swapModels)
    for (int v = 0; v < numVerts; v++)
    {
        const int  mv = desc[v].vertindex;
        iqmvert_t& o  = verts[v];
        o.st[0] = (static_cast<float>(desc[v].st[0]) + 0.5f) / static_cast<float>(TexMgr_PadConditional(sh->skinwidth));
        o.st[1] = (static_cast<float>(desc[v].st[1]) + 0.5f) / static_cast<float>(TexMgr_PadConditional(sh->skinheight));
        for (int i = 0; i < 4; i++)
        {
            o.weight[i] = 0;
            o.idx[i]    = 0;
        }
        const Weights* w = mv < static_cast<int>(rig->weights.size()) ? &rig->weights[static_cast<za::SizeT>(mv)] : nullptr;
        if (!w || w->n == 0)
        {
            o.weight[0] = 255;
            continue;
        }
        // (bytes summing to 255, the heaviest first)
        int order[maxWeights] = {0, 1, 2, 3};
        for (int i = 0; i < w->n; i++)
        {
            for (int j = i + 1; j < w->n; j++)
            {
                if (w->w[order[j]] > w->w[order[i]])
                {
                    const int x = order[i];
                    order[i]    = order[j];
                    order[j]    = x;
                }
            }
        }
        int left = 255;
        for (int i = 0; i < w->n; i++)
        {
            const int k = order[i];
            const int b = i + 1 < w->n ? static_cast<int>(w->w[k] * 255.f + 0.5f) : left;
            o.weight[i] = static_cast<za::U8>(za::clamp(za::min(b, left), 0, 255));
            o.idx[i]    = static_cast<za::U8>(za::clamp(w->bone[k], 0, numBones - 1));
            left -= o.weight[i];
        }
    }
    ZA_MEMCPY(indexes,
              reinterpret_cast<const byte*>(sh) + sh->indexes,
              sizeof(unsigned short) * static_cast<za::SizeT>(numIndexes));
    hdr->boneinfo     = reinterpret_cast<byte*>(bones) - reinterpret_cast<byte*>(hdr);
    hdr->bindpose     = reinterpret_cast<byte*>(bind) - reinterpret_cast<byte*>(hdr);
    hdr->boneposedata = reinterpret_cast<byte*>(poses) - reinterpret_cast<byte*>(hdr);
    hdr->vertexes     = reinterpret_cast<byte*>(verts) - reinterpret_cast<byte*>(hdr);
    hdr->indexes      = reinterpret_cast<byte*>(indexes) - reinterpret_cast<byte*>(hdr);

    if (mod->meshvbo.id)
    {
        GLMesh_DeleteVertexBuffer(mod);
    }
    GLMesh_LoadVertexBuffer(mod, hdr);
    mod->type      = mod_alias;
    mod->needload  = false;
    mod->numframes = numFrames;
    mod->synctype  = src->synctype;
    mod->flags     = src->flags;
    mod->path_id   = src->path_id;
    for (int i = 0; i < 3; i++)
    {
        mod->mins[i] = mod->ymins[i] = mod->rmins[i] = -64.f;
        mod->maxs[i] = mod->ymaxs[i] = mod->rmaxs[i] = 64.f;
    }
    Hunk_MoveToCache(start, &mod->cache, hdr, mod->name); // its hunk blocks, without a copy (archive/ROUND25.md, "nohunk")
    Con_DPrintf("rig2: %s made (%d vertices, %d bones)\n", mod->name, numVerts, numBones);
    return true;
}

} // namespace qvr::rig2
