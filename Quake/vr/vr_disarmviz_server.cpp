// vr_disarmviz_server.cpp -- Debug > Show Disarm Volumes (vr_debug_disarm): see vr_disarmviz.hpp.

#include "vr_disarmviz.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_connection.hpp"
#include "vr_shared_world.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_disarmviz_internal.hpp"
#include "host.h"

#include "vr_box3d.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "vr_disarmhull.hpp"
#include "vr_geom.hpp"
#include "vr_held.hpp"
#include "vr_lines.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"


namespace qvr::disarmviz
{

namespace
{
seat::SharedWorld<za::UniquePtr<Viz>, seat::Replication::Authoritative> frames{"disarm shapes"};
seat::PerConnection<Fists, seat::Replication::Authoritative>            poses{"disarm hover"};
void                                                                    beginFrame(Viz& viz)
{
    const double now = sv.qcvm.time;
    if (viz.time != now)
    {
        viz.time       = now;
        viz.shapeCount = 0;
        viz.labelCount = 0;
    }
}

[[nodiscard]] bool fresh(double t)
{
    const double now = sv.qcvm.time;
    return t >= 0.0 && now >= t && now - t <= shownFresh;
}

void measure(edict_t* player, Fists& pose, const Viz& viz)
{
    const progs::FieldOffsets& fo = progs::fields();
    if (player->free || fo.handpos < 0 || fo.offhandpos < 0)
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        Hover& hv = pose.hover[h];
        hv        = Hover{};
        pose.fist[h].clear();
        if (held::fistOf(player, h).empty())
        {
            continue;
        }
        held::fistInWorld(player,
                          h,
                          progs::fieldVec(player, h == 0 ? fo.offhandpos : fo.handpos),
                          progs::fieldVec(player, h == 0 ? fo.offhandrot : fo.handrot),
                          pose.fist[h]);
        // Each weapon the QC drew this frame, measured as the grab measures it: the nearest kept.
        float best = ZA_FLOAT_MAX;
        for (int i = 0; i < viz.shapeCount; i++)
        {
            const Shape& s = viz.shapes[static_cast<za::SizeT>(i)];
            if (s.kind != WeaponHit || s.num <= 0 || s.num >= qcvm->num_edicts)
            {
                continue;
            }
            float       allowed = 0.f;
            bool        swept   = false;
            const float gap     = physics::armedGrabGap(EDICT_NUM(s.num), player, h, allowed, swept);
            if (gap < best)
            {
                best       = gap;
                hv.weapon  = s.num;
                hv.gap     = gap;
                hv.allowed = allowed;
                hv.takes   = gap <= allowed;
                hv.swept   = swept;
            }
        }
        if (hv.weapon > 0)
        {
            // (Where, for the line: its sphere nearest the surface, and that surface's point.)
            edict_t* w     = EDICT_NUM(hv.weapon);
            float    least = ZA_FLOAT_MAX;
            for (const glm::vec4& s : pose.fist[h])
            {
                glm::vec3   near{0.f};
                const float d = held::surfaceDistance(w, glm::vec3{s}, &near);
                if (d >= 0.f && d - s.w < least)
                {
                    least   = d - s.w;
                    hv.from = glm::vec3{s};
                    hv.to   = near;
                }
            }
        }
        const int now = hv.takes ? hv.weapon : -hv.weapon;
        if (vr_debug_disarm.value >= 2.f && now != pose.printed[h])
        {
            const float cm = 100.f / units::metresToUnits();
            Con_Printf("disarmviz: %s hand %s %d (gap %.2f cm, allowed %.2f cm%s)\n",
                       h == 0 ? "off" : "main",
                       hv.weapon == 0 ? "near no weapon"
                       : hv.takes     ? "takes weapon"
                                      : "near weapon",
                       hv.weapon,
                       static_cast<double>(hv.weapon ? hv.gap * cm : 0.f),
                       static_cast<double>(hv.allowed * cm),
                       hv.swept ? ", by its sweep" : "");
        }
        pose.printed[h] = now;
    }
    pose.fistTime = sv.qcvm.time;
}

} // namespace
Viz& ensureViz()
{
    auto& data = frames.get();
    if (!data)
        data = za::makeUnique<Viz>();
    return *data;
}
const Viz& world()
{
    return ensureViz();
}
const Fists  empty{};
const Fists& fistsFor(int seatIndex)
{
    const int slot = seat::serverSlot(seatIndex);
    return slot >= 0 && slot < svs.maxclients && svs.clients && svs.clients[slot].active ? poses.get(slot) : empty;
}
void serverFrame()
{
    if (!on() || qcvm != &sv.qcvm || !frames.get() || !fresh(frames.get()->time))
        return;
    const auto& viz = *frames.get();
    for (int slot = 0; slot < svs.maxclients; ++slot)
    {
        const auto& client = svs.clients[slot];
        if (client.active && client.edict && progs::loopbackSeat(client.edict) >= 0)
            measure(client.edict, poses.get(slot), viz);
    }
}
void limb(const Shape& s, const glm::vec4& colour, float width)
{
    const progs::ServerVm vm;
    (void)box3d::ragdollPartDraw(s.num, static_cast<int>(s.radius), colour, width);
}
// Weapon `num`'s volume (its drawn model's hull where it is drawn now) grown by `grow`.
void weaponHull(int num, float grow, const glm::vec4& colour, float width)
{
    const progs::ServerVm vm;
    disarmhull::Placed    p;
    if (num > 0 && num < sv.qcvm.num_edicts && disarmhull::weapon(EDICT_NUM(num), p))
    {
        disarmhull::draw(p, grow, colour, width);
    }
}

// Humanoid s.num's hand on side s.a.x and its forearm as drawn now, their two hulls grown by s.radius.
void handHull(const Shape& s, const glm::vec4& colour, float width)
{
    const progs::ServerVm  vm;
    disarmhull::HandPlaced p;
    if (s.num > 0 && s.num < sv.qcvm.num_edicts && disarmhull::handShown(EDICT_NUM(s.num), s.a.x > 0.5f ? 1 : 0, p))
    {
        disarmhull::draw(p, s.radius, colour, width);
    }
}

void PF_debugdisarm()
{
    if (!on())
        return;
    auto& viz = ensureViz();
    beginFrame(viz);
    if (viz.shapeCount >= maxShapes)
    {
        return;
    }
    Shape& s = viz.shapes[static_cast<za::SizeT>(viz.shapeCount++)];
    s.num    = NUM_FOR_EDICT(G_EDICT(OFS_PARM0));
    s.kind   = static_cast<int>(G_FLOAT(OFS_PARM1));
    s.a      = geom::vec(G_VECTOR(OFS_PARM2));
    s.b      = geom::vec(G_VECTOR(OFS_PARM3));
    s.radius = G_FLOAT(OFS_PARM4);
}

void PF_debugdisarmnote()
{
    if (!on())
        return;
    auto&           viz  = ensureViz();
    const int       num  = NUM_FOR_EDICT(G_EDICT(OFS_PARM0));
    const int       what = static_cast<int>(G_FLOAT(OFS_PARM1));
    const glm::vec3 at   = geom::vec(G_VECTOR(OFS_PARM2));
    const char*     text = G_STRING(OFS_PARM3);
    if (what == 0)
    {
        beginFrame(viz);
        if (viz.labelCount < maxLabels)
        {
            Label& l = viz.labels[static_cast<za::SizeT>(viz.labelCount++)];
            l.num    = num;
            l.at     = at;
            q_strlcpy(l.text, text, sizeof(l.text));
        }
        return;
    }
    if (what == tugNote)
    {
        Verdict& v      = viz.verdicts[static_cast<za::SizeT>(viz.nextVerdict)];
        viz.nextVerdict = (viz.nextVerdict + 1) % maxVerdicts;
        v.at            = at;
        v.time          = sv.qcvm.time;
        q_strlcpy(v.text, text, sizeof(v.text));
        Con_Printf("disarmviz: tug on %d: %s\n", num, text);
        return;
    }
    viz.hitNum  = num;
    viz.hitWhat = what;
    viz.hitAt   = at;
    viz.hitTime = sv.qcvm.time;
    q_snprintf(viz.hitText,
               sizeof(viz.hitText),
               "%s\n%s",
               what > 0 && what < static_cast<int>(noteNames.size()) ? noteNames[static_cast<za::SizeT>(what)] : "hit",
               text);
    if (vr_debug_disarm.value >= 2.f)
    {
        Con_Printf("disarmviz: %s on %d at %.1f %.1f %.1f: %s\n",
                   what > 0 && what < static_cast<int>(noteNames.size()) ? noteNames[static_cast<za::SizeT>(what)] : "hit",
                   num,
                   static_cast<double>(at.x),
                   static_cast<double>(at.y),
                   static_cast<double>(at.z),
                   text);
    }
}

} // namespace qvr::disarmviz
