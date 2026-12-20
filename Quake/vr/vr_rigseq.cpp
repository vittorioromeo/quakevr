// vr_rigseq.cpp -- the Rig Studio's animations in the game: see vr_rigseq.hpp.

#include "vr_studio_world.hpp"
#include "vr_rigseq_internal.hpp"
#include "vr_rigseq.hpp"
#include "vr_client.hpp"
#include "vr_agarms.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "Zancle/Base/PtrDiffT.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigdata.hpp"
#include "vr_rigpose.hpp"
#include "vr_geom.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>


using namespace qvr;

namespace
{

using qvr::rigseq::findSeq;

// A sequence drawn on a client entity (QVR_SVC_RIGSEQ; the client's thread).
struct ClientPlay
{
    int        ent{0};
    za::String name;
    double     start{0.0};
    double     stopAt{-1.0}; // its blend out began (the server stopped it); -1 playing
};

// The studio's subject this frame (vr_rigstudio.cpp: set each frame it is open).
struct StudioPose
{
    int            ent{0};
    int            numBones{0};
    bool           arms{false};
    rigpose::Rigid F[ragdoll::maxBones];
};

struct Playback
{
    za::Vector<ClientPlay> client;
    StudioPose             studio;
    auto                   members()
    {
        return mem::list(client, studio);
    }
};
// Shared by views of this map. The client-world reset clears the live
// sequences, and changing maps also releases their backing allocation.
mem::Cache<Playback> rs{"rig sequences", mem::MapChange};
using geom::smooth01;

[[nodiscard]] ClientPlay* clientPlay(int ent)
{
    for (ClientPlay& p : rs.client)
    {
        if (p.ent == ent)
        {
            return &p;
        }
    }
    return nullptr;
}

// A play's weight now (its blends) and its frame; false: over (blended out).
bool playNow(const ClientPlay& p, const rigdata::Sequence& s, float& frame, float& w)
{
    const double now = cl.time;
    const float  t   = static_cast<float>(now - p.start);
    const float  len = rigdata::seconds(s);
    float        ft  = t;
    if (s.loop)
    {
        ft = t - za::floor(t / len) * len;
    }
    else
    {
        ft = za::clamp(t, 0.f, len);
    }
    frame = ft * s.fps;
    if (!s.loop)
    {
        frame = za::min(frame, static_cast<float>(za::max(s.length - 1, 0)));
    }
    w = s.blendIn > 0.f ? smooth01(t / s.blendIn) : 1.f;
    if (p.stopAt >= 0.0)
    {
        const float out = static_cast<float>(now - p.stopAt);
        if (out >= s.blendOut)
        {
            return false;
        }
        w *= s.blendOut > 0.f ? 1.f - smooth01(out / s.blendOut) : 0.f;
    }
    return true;
}

// The frame (in its group, from 0) the poses drawn are at, and the group's name.
bool groupTime(const aliashdr_t* hdr, int pose1, int pose2, float blend, char* group, int size, float& t)
{
    const int          f1 = rigdata::frameOfPose(hdr, pose1), f2 = rigdata::frameOfPose(hdr, pose2);
    rigdata::AnimGroup g1, g2;
    int                i1 = 0, i2 = 0;
    const bool         h1 = f1 >= 0 && rigdata::groupOfFrame(hdr, f1, g1, i1);
    const bool         h2 = f2 >= 0 && rigdata::groupOfFrame(hdr, f2, g2, i2);
    if (!h1 && !h2)
    {
        return false;
    }
    if (h1 && h2 && !ZA_STRCMP(g1.name, g2.name) && i2 == i1 + 1)
    {
        q_strlcpy(group, g1.name, static_cast<za::SizeT>(size));
        t = static_cast<float>(i1) + blend;
        return true;
    }
    const bool second = !h1 || (h2 && blend >= 0.5f);
    q_strlcpy(group, second ? g2.name : g1.name, static_cast<za::SizeT>(size));
    t = static_cast<float>(second ? i2 : i1);
    return true;
}

void rigseqStatus_f()
{
    if (const auto* local = qvr::studio::local())
        local->reportSequences(static_cast<int>(rs.client.size()), rs.studio.ent);
    else
        Con_Printf("rigseq: no local server, %d drawn\n", static_cast<int>(rs.client.size()));
    for (const ClientPlay& p : rs.client)
    {
        Con_Printf("rigseq:   client: entity %d %s from %.2f%s\n",
                   p.ent,
                   p.name.cStr(),
                   p.start,
                   p.stopAt >= 0.0 ? " (blending out)" : "");
    }
}

} // namespace

namespace qvr::rigseq
{

bool wants(const entity_t* e)
{
    if (rs.studio.ent == 0 && rs.client.empty() && !rigdata::anyAnimation())
    {
        return false;
    }
    if (vr_rigseq.value == 0.f && rs.studio.ent == 0)
    {
        return false;
    }
    const int n = client::entityNumber(e, cl_max_edicts);
    if (n <= 0)
    {
        return false;
    }
    if (n == rs.studio.ent || clientPlay(n))
    {
        return true;
    }
    if (!rigdata::anyAnimation() || vr_rigseq.value == 0.f)
    {
        return false;
    }
    const rigdata::ModelData* m = rigdata::of(e->model);
    return m && !m->overrides.empty();
}

bool bones(const entity_t*       e,
           const ragdoll::Rig&   rig,
           const aliashdr_t*     hdr,
           int                   pose1,
           int                   pose2,
           float                 blend,
           const rigpose::Rigid* posed,
           rigpose::Rigid*       F,
           bool*                 arms)
{
    if (arms)
    {
        *arms = false;
    }
    const int n = client::entityNumber(e, cl_max_edicts);
    if (n <= 0)
    {
        return false;
    }
    if (n == rs.studio.ent && rs.studio.numBones == rig.numBones)
    {
        for (int b = 0; b < rig.numBones; b++)
        {
            F[b] = rs.studio.F[b];
        }
        if (arms)
        {
            *arms = rs.studio.arms;
        }
        return true;
    }
    if (vr_rigseq.value == 0.f)
    {
        return false;
    }
    ClientPlay* play = clientPlay(n);
    if (!play && !rigdata::anyAnimation())
    {
        return false;
    }
    const rigdata::ModelData* m = rigdata::of(e->model);
    if (!m)
    {
        return false;
    }
    glm::vec3 pivots[ragdoll::maxBones];
    rigdata::restOf(rig, nullptr, pivots, nullptr);
    // The frame's locals.
    rigpose::Rigid L[ragdoll::maxBones];
    for (int b = 0; b < rig.numBones; b++)
    {
        const int p = rig.bones[b].parent;
        L[b]        = (p >= 0 && p < b) ? rigdata::compose(rigdata::inverse(posed[p]), posed[b]) : posed[b];
    }
    bool any = false;
    // Its own animation's override tracks.
    if (!m->overrides.empty())
    {
        char  group[16];
        float t = 0.f;
        if (groupTime(hdr, pose1, pose2, blend, group, sizeof(group), t))
        {
            for (const rigdata::AnimOverride& o : m->overrides)
            {
                if (q_strcasecmp(o.anim.cStr(), group))
                {
                    continue;
                }
                for (const rigdata::Track& tr : o.tracks)
                {
                    rigdata::Local d;
                    if (tr.bone >= 0 && tr.bone < rig.numBones && rigdata::sample(tr, t, 0.f, d))
                    {
                        L[tr.bone] = rigdata::compose(L[tr.bone], rigdata::toRigid(d, pivots[tr.bone]));
                        (void)rigdata::holdLocal(rig, tr.bone, L[tr.bone], pivots[tr.bone]); // (the authored rig's limits)
                        any = true;
                        // (an arm's track: an armed humanoid's arms follow the animation's arms with it, their hands
                        // where its forearms are, not on the weapons' grips as the game poses them)
                        if (arms && armBone(rig, tr.bone))
                        {
                            *arms = true;
                        }
                    }
                }
            }
        }
    }
    // A sequence played on it.
    if (play)
    {
        const rigdata::Sequence* s     = findSeq(m, play->name.cStr());
        float                    frame = 0.f, w = 0.f;
        if (!s || !playNow(*play, *s, frame, w))
        {
            const za::SizeT i = static_cast<za::SizeT>(play - rs.client.data());
            rs.client.erase(rs.client.begin() + static_cast<za::PtrDiffT>(i)); // (over, or not known here)
        }
        else
        {
            for (const rigdata::Track& tr : s->tracks)
            {
                rigdata::Local l;
                if (tr.bone >= 0 && tr.bone < rig.numBones &&
                    rigdata::sample(tr, frame, s->loop ? static_cast<float>(s->length) : 0.f, l))
                {
                    L[tr.bone] = rigdata::lerp(L[tr.bone], rigdata::toRigid(l, pivots[tr.bone]), w);
                    (void)rigdata::holdLocal(rig, tr.bone, L[tr.bone], pivots[tr.bone]); // (the authored rig's limits)
                }
            }
            if (arms)
            {
                *arms = *arms || (s->arms && w > 0.f);
            }
            any = true;
        }
    }
    if (!any)
    {
        return false;
    }
    for (int b = 0; b < rig.numBones; b++)
    {
        const int p = rig.bones[b].parent;
        F[b]        = (p >= 0 && p < b) ? rigdata::compose(F[p], L[b]) : L[b];
    }
    return true;
}

bool layer(const entity_t*       e,
           const ragdoll::Rig&   rig,
           const aliashdr_t*     hdr,
           int                   pose1,
           int                   pose2,
           float                 blend,
           const rigpose::Rigid* posed,
           rigpose::Rigid*       kick)
{
    rigpose::Rigid F[ragdoll::maxBones];
    if (!bones(e, rig, hdr, pose1, pose2, blend, posed, F, nullptr))
    {
        return false;
    }
    for (int b = 0; b < rig.numBones; b++)
    {
        kick[b] = rigdata::compose(kick[b], rigdata::compose(F[b], rigdata::inverse(posed[b])));
    }
    return true;
}

void adjustTargets(const ragdoll::Rig&   rig,
                   const agarms::Spec&   spec,
                   const rigpose::Rigid* posed,
                   const rigpose::Rigid* kick,
                   agarms::Targets&      t)
{
    for (int s = 0; s < 2; s++)
    {
        const int fore = spec.fore[s], upper = spec.upper[s];
        if (fore < 0 || upper < 0 || fore >= rig.numBones || upper >= rig.numBones)
        {
            continue;
        }
        // (the authored rig: the hand its own bone, on the forearm's end; the old rig's forearm carries the hand)
        int hand = fore;
        for (int b = 0; rig.authored && b < rig.numBones; b++)
        {
            hand = rig.bones[b].parent == fore && !ZA_STRNCMP(rig.bones[b].name, "hand", 4) ? b : hand;
        }
        const rigpose::Rigid H   = kick ? rigdata::compose(kick[hand], posed[hand]) : posed[hand];
        const rigpose::Rigid U   = kick ? rigdata::compose(kick[upper], posed[upper]) : posed[upper];
        t.fk[s]                  = true;
        t.fkHand[s]              = H;
        const glm::vec3 elbow    = rigpose::apply(H, rig.bones[fore].pivot);
        const glm::vec3 shoulder = rigpose::apply(U, rig.bones[upper].pivot);
        const glm::vec3 d        = elbow - shoulder;
        t.pole[s]                = glm::length(d) > 1e-3f ? glm::normalize(d) : glm::vec3{0.f};
    }
    t.second   = false;
    t.cup      = false;
    t.reaching = false;
}

bool armBone(const ragdoll::Rig& rig, int b)
{
    if (b < 0 || b >= rig.numBones)
    {
        return false;
    }
    const char* n = rig.bones[b].name;
    return !ZA_STRNCMP(n, "upperarm", 8) || !ZA_STRNCMP(n, "forearm", 7) ||
           (rig.authored && (!ZA_STRNCMP(n, "clavicle", 8) || !ZA_STRNCMP(n, "hand", 4)));
}

void setStudio(int ent, const rigpose::Rigid* F, int numBones, bool arms)
{
    rs.studio.ent      = ent;
    rs.studio.numBones = za::clamp(numBones, 0, ragdoll::maxBones);
    rs.studio.arms     = arms;
    for (int b = 0; F && b < rs.studio.numBones; b++)
    {
        rs.studio.F[b] = F[b];
    }
}

void parseMessage()
{
    const int ent  = MSG_ReadShort();
    const int kind = MSG_ReadByte();
    if (kind == 1)
    {
        const char* name  = MSG_ReadString();
        const float start = MSG_ReadFloat();
        ClientPlay* p     = clientPlay(ent);
        if (!p)
        {
            rs.client.pushBack(ClientPlay{});
            p = &rs.client.back();
        }
        p->ent    = ent;
        p->name   = name;
        p->start  = start;
        p->stopAt = -1.0;
        return;
    }
    const float at = MSG_ReadFloat();
    if (ClientPlay* p = clientPlay(ent); p && p->stopAt < 0.0)
    {
        p->stopAt = at;
    }
}

void clientClear()
{
    rs.client.clear();
    rs.studio.ent = 0;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the sequences drawn (the server tells the new
// map's).
mem::Reset rigseqClientStateReset{"rigseq", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientClear};
} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_rigseq_status", rigseqStatus_f);
}
} // namespace qvr::rigseq
