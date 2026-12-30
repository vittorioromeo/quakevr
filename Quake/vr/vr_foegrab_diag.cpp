// vr_foegrab_diag.cpp -- grip status and neck snap measurements,
// panels and drawings, the test commands (and their registration).
// Split from vr_foegrab.cpp (a pure move); what they share is in vr_foegrab_internal.hpp.

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_box3d.hpp"
#include "vr_foegrab.hpp"
#include "vr_lines.hpp"
#include "vr_mgroups.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_text3d.hpp"
#include "vr_foegrab_internal.hpp"
#include "vr_progs.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_foegrab.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace foegrab::detail
{
namespace
{
[[nodiscard]] bool neckDiagOn()
{
    return vr_foegrab_necksnap_debug.value != 0.f;
}
} // namespace

// Both hands of the first player at `m`'s head this frame, measured (`t`): the diagnostic's (with it on, or the log's).
void neckDiagMeasured(int c, edict_t* m, bool ragdoll, const HeadZone& z, const glm::vec3* point, const Zone* where, const NeckTwist& t)
{
    if (c != 0)
    {
        return;
    }
    NeckDiag&    d    = neckDiag;
    const double time = qcvm->time;
    const int    num  = NUM_FOR_EDICT(m);
    if (d.ent != num || d.since < 0.0 || time - d.measuredAt > 0.1)
    {
        d.since = time;
        d.best  = 0.f;
    }
    d.ent        = num;
    d.ragdoll    = ragdoll;
    d.measured   = true;
    d.measuredAt = time;
    d.zone       = z;
    for (int h = 0; h < 2; h++)
    {
        d.point[h] = point[h];
        d.where[h] = where[h];
        d.holds[h] = true;
    }
    d.twist = t;
    d.best  = za::max(d.best, t.turned);
}

// The first player's hands left `m`'s head (or snapped it): its largest turn printed (the diagnostic on, or
// vr_foegrab_debug), kept for the panel.
void neckDiagEnd(bool snapped)
{
    NeckDiag& d = neckDiag;
    if (d.since < 0.0)
    {
        return;
    }
    if (neckDiagOn() || debug())
    {
        edict_t* m = EDICT_NUM(d.ent);
        Con_Printf(
            "necksnap diag: %s (%d) %s, Hand Line: both hands at its head %.2f s, its largest turn %.0f deg within "
            "%.2f s (snaps at %.0f): %s\n",
            m->free ? "?" : PR_GetString(m->v.classname),
            d.ent,
            d.ragdoll ? "a ragdoll" : "standing",
            qcvm->time - d.since,
            d.best,
            neckWindow(),
            za::max(vr_foegrab_necksnap_angle.value, 1.f),
            snapped ? "snapped" : "no snap");
    }
    d.outcomeAt     = qcvm->time;
    d.snapped       = snapped;
    d.outcomeTurned = d.best;
    d.since         = -1.0;
}

namespace
{
// The live monster nearest the caller (null: none).
[[nodiscard]] edict_t* nearestMonster()
{
    edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
        return nullptr;
    return progs::nearestBy(svs.maxclients + 1,
                            1e30f,
                            [&](const edict_t* m)
    {
        const bool live = (static_cast<int>(m->v.flags) & FL_MONSTER) && m->v.health > 0.f;
        return live ? glm::distance(vec(m->v.origin), vec(player->v.origin)) : 1e30f;
    });
}

// vr_foegrab_necksnap_test: the live monster nearest the caller has its neck snapped as both his hands would
// (neckSnap: a humanoid's; standing, knocked down first; its ragdoll's neck loose, vr_foegrab_necksnap_loose), with no
// hands holding it. vr_foegrab_neck_angle <edict>: its ragdoll's head against its chest now (NECKANGLE: swing and twist,
// degrees; no edict: the last one vr_foegrab_necksnap_test snapped). For tests (Debug > Tests > Holding Enemies).
int  neckTestNum = 0; // the edict vr_foegrab_necksnap_test snapped last
void neckSnapTest_f()
{
    if (!sv.active || svs.maxclients < 1)
    {
        Con_Printf("vr_foegrab_necksnap_test: in a game\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              m = nearestMonster();
    if (!m || m->v.health <= 0.f)
    {
        Con_Printf("vr_foegrab_necksnap_test: no live monster\n");
        return;
    }
    NeckTwist t;
    t.turned           = za::max(vr_foegrab_necksnap_angle.value, 1.f);
    t.line             = t.turned;
    const int  num     = NUM_FOR_EDICT(m);
    const bool ragdoll = box3d::isRagdoll(num);
    neckTestNum        = num;
    neckSnap(0, m, t, ragdoll);
    Con_Printf("vr_foegrab_necksnap_test: %s (%d) %s, health %.0f, ragdoll %d\n",
               PR_GetString(m->v.classname),
               num,
               ragdoll ? "a ragdoll" : "standing",
               m->v.health,
               box3d::isRagdoll(num) ? 1 : 0);
}

void neckAngle_f()
{
    float     swing = 0.f, twist = 0.f;
    const int num = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : neckTestNum;
    if (!sv.active || !box3d::ragdollNeckAngle(num, swing, twist))
    {
        Con_Printf("NECKANGLE %d none\n", num);
        return;
    }
    Con_Printf("NECKANGLE %d swing %.1f twist %.1f\n", num, swing, twist);
}

// vr_foegrab_hurt <share>: the enemy the first player's hands hold (else the live monster nearest him) is left with
// that share of its full health (its .max_health): for testing how injuries affect resistance.
// The training dummy's health is vr_dummy_health's. For tests (Debug > Tests > Holding Enemies).
void hurt_f()
{
    if (!sv.active || svs.maxclients < 1 || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_foegrab_hurt <share of its full health, 0.01..1>\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              m = nullptr;
    for (int h = 0; h < 2 && !m; h++)
    {

        const int num = qvr::foegrab::heldBy(progs::placementPlayer(Cmd_LocalSeat()), h);
        if (num)
            m = EDICT_NUM(num);
    }
    m = m ? m : nearestMonster();
    if (!m || isTrainingDummy(m))
    {
        Con_Printf("vr_foegrab_hurt: %s\n", m ? "the training dummy's health is vr_dummy_health's" : "no live monster");
        return;
    }
    const float share = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(1))), 0.01f, 1.f);
    const float full  = m->v.max_health > 0.f ? m->v.max_health : m->v.health;
    m->v.health       = za::max(1.f, za::round(full * share));
    Con_Printf("vr_foegrab_hurt: %s (%d) at %.0f of %.0f health\n",
               PR_GetString(m->v.classname),
               NUM_FOR_EDICT(m),
               m->v.health,
               full);
}

// vr_foegrab_berserk [<seconds>]: the caller's player has Dwell's Berserk for so long (30), with no item and no
// Dwell data: what the hands may tear with it (vr_foegrab_rip, Debug > Tests > Holding Enemies).
void berserk_f()
{
    const progs::ServerVm vm;
    edict_t*              p = progs::placementPlayer(Cmd_LocalSeat());
    eval_t*               f = p ? GetEdictFieldValueByName(p, "dw_berserk_finished") : nullptr;
    if (!f)
    {
        Con_Printf("usage: vr_foegrab_berserk [<seconds>] (in a game)\n");
        return;
    }
    const float seconds = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 30.f;
    f->_float           = pr_global_struct->time + seconds;
    Con_Printf("vr_foegrab_berserk: Berserk for %.0f s\n", seconds);
}

void foegrabDiagStatus_f()
{
    if (!sv.active)
        return;
    const progs::ServerVm vm;
    bool                  any = false;
    for (int c = 1; c <= svs.maxclients; c++)
        for (int h = 0; h < 2; h++)
        {
            box3d::RagdollHold grip;
            if (box3d::ragdollHold(c, h, grip) && !grip.tug)
            {
                Con_Printf("foegrab: player %d %s hand holds %d part %d\n", c, handName(h), grip.num, grip.part);
                any = true;
            }
        }
    if (!any)
        Con_Printf("foegrab: no enemy held\n");
}

// Each server frame, after the checks: a measured hold's end (neckDiagEnd); with the diagnostic on and no hands
// measuring, its enemy (a hand's hold, the foegrab's or a ragdoll's; else the humanoid nearest the palms within
// neckDiagReach) and where each palm would hold it.
constexpr float neckDiagReach = 64.f; // units
} // namespace

void neckDiagFrame()
{
    NeckDiag&    d    = neckDiag;
    const double time = qcvm->time;
    d.measured        = d.measuredAt == time;
    if (d.since >= 0.0 && !d.measured)
    {
        neckDiagEnd(false);
    }
    if (!neckDiagOn() || svs.maxclients < 1)
    {
        return;
    }
    edict_t* player = progs::loopbackPlayer(0);
    if (!player)
        return;
    const VrMove* move = server::clientMove(player);
    if (!move)
    {
        d.ent = 0;
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        d.palm[h] = trackedPalmOf(player, *move, h);
    }
    if (d.measured)
    {
        return;
    }
    d.ent   = 0;
    int ent = 0;
    for (int h = 0; h < 2; h++)
    {
        d.holds[h] = false;
    }
    const int ofs[2]{fields().offhand_held, fields().mainhand_held};
    for (int h = 0; h < 2 && ent == 0; h++)
    {
        const int held = ofs[h] >= 0 ? fieldInt(player, ofs[h]) : 0;
        edict_t*  e    = held != 0 ? PROG_TO_EDICT(held) : nullptr;
        ent = e && !e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f ? NUM_FOR_EDICT(e) : 0;
    }
    const glm::vec3 middle  = 0.5f * (d.palm[0] + d.palm[1]);
    float           nearest = neckDiagReach;
    for (int num = 1; num < qcvm->num_edicts && ent == 0; num++)
    {
        edict_t* e = EDICT_NUM(num);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f)
        {
            continue;
        }
        if (!groupTakes(e, mgroups::Param::NeckSnap))
        {
            continue;
        }
        const glm::vec3 box = glm::clamp(middle, vec(e->v.absmin), vec(e->v.absmax));
        if (glm::distance(box, middle) < nearest)
        {
            nearest = glm::distance(box, middle);
            d.ent   = num;
        }
    }
    ent = ent != 0 ? ent : d.ent;
    if (ent == 0)
    {
        return;
    }
    edict_t*  m = EDICT_NUM(ent);
    glm::vec3 joint{0.f};
    d.ent     = ent;
    d.ragdoll = box3d::isRagdoll(ent);
    d.zone    = d.ragdoll ? ragdollZoneOf(m, joint) : headZoneOf(m);
    d.twist   = NeckTwist{};
    for (int h = 0; h < 2; h++)
    {
        d.holds[h] = ofs[h] >= 0 && fieldInt(player, ofs[h]) == EDICT_TO_PROG(m);
        box3d::RagdollHold rh;
        const bool         ragHeld = d.ragdoll && box3d::ragdollHold(1, h, rh) && rh.num == ent;
        d.point[h]                 = d.palm[h];
        if (ragHeld)
        {
            (void)box3d::ragdollHoldPoint(1, h, d.point[h]);
        }
        else if (!d.ragdoll)
        {
            d.point[h] = restOf(m, d.palm[h]);
        }
        d.where[h] = d.zone.where(d.point[h], d.ragdoll && !ragHeld ? palmSlack : 0.f);
    }
}
namespace
{
// A circle round `axis` (unit) at `centre`.
void diagCircle(const glm::vec3& centre, const glm::vec3& axis, float radius, const glm::vec4& colour, float width)
{
    const glm::vec3 u = glm::normalize(
        glm::abs(axis.z) < 0.9f ? glm::cross(axis, glm::vec3{0.f, 0.f, 1.f}) : glm::cross(axis, glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 v     = glm::cross(axis, u);
    constexpr int   sides = 24;
    for (int i = 0; i < sides; i++)
    {
        const float a0 = glm::two_pi<float>() * static_cast<float>(i) / sides;
        const float a1 = glm::two_pi<float>() * static_cast<float>(i + 1) / sides;
        lines::line(centre + radius * (u * za::cos(a0) + v * za::sin(a0)),
                    centre + radius * (u * za::cos(a1) + v * za::sin(a1)),
                    width,
                    colour,
                    colour);
    }
}

// An arc round `axis` from `from` (unit, across the axis), `degrees` long.
void diagArc(const glm::vec3& centre,
             const glm::vec3& axis,
             const glm::vec3& from,
             float            radius,
             float            degrees,
             const glm::vec4& colour,
             float            width)
{
    const glm::vec3 v     = glm::cross(axis, from);
    const int       steps = za::max(1, static_cast<int>(za::abs(degrees) / 10.f) + 1);
    for (int i = 0; i < steps; i++)
    {
        const float a0 = glm::radians(degrees) * static_cast<float>(i) / static_cast<float>(steps);
        const float a1 = glm::radians(degrees) * static_cast<float>(i + 1) / static_cast<float>(steps);
        lines::line(centre + radius * (from * za::cos(a0) + v * za::sin(a0)),
                    centre + radius * (from * za::cos(a1) + v * za::sin(a1)),
                    width,
                    colour,
                    colour);
    }
}

[[nodiscard]] glm::vec4 whereColour(Zone z)
{
    return atHead(z)             ? glm::vec4{0.2f, 1.f, 0.3f, 1.f}
           : z == Zone::Shoulder ? glm::vec4{1.f, 0.6f, 0.1f, 1.f}
                                 : glm::vec4{1.f, 0.15f, 0.15f, 1.f};
}
[[nodiscard]] glm::vec4 diagColour(bool met)
{
    return met ? glm::vec4{0.2f, 1.f, 0.3f, 0.9f} : glm::vec4{1.f, 0.55f, 0.1f, 0.9f};
}
const glm::vec4 diagTick{1.f, 1.f, 1.f, 1.f};

void diagPanel(const char*                        text,
               const glm::vec3&                   centre,
               float                              side,
               float                              up,
               const glm::vec3&                   eye,
               za::Span<const text3d::OverlayBar> bars)
{
    const glm::vec3 look    = centre - eye;
    const glm::vec3 right   = glm::length(glm::vec2{look}) > 0.1f ? glm::normalize(glm::vec3{look.y, -look.x, 0.f})
                                                                  : glm::vec3{0.f, -1.f, 0.f};
    const glm::vec3 at      = centre + right * side + glm::vec3{0.f, 0.f, up};
    const glm::vec3 toPanel = at - eye;
    const float     yaw     = glm::degrees(za::atan2(toPanel.y, toPanel.x));
    text3d::queueOverlay(text, at, glm::vec3{0.f, yaw, 0.f}, 0.06f, bars);
}
} // namespace

} // namespace foegrab::detail

za::String qvr::foegrab::noteHand(const edict_t* player, int hand)
{
    const int slot = progs::clientSlot(player);
    if (slot < 0 || hand < 0 || hand > 1)
    {
        return {};
    }

    const int num = heldBy(player, hand);
    if (!num)
        return {};
    return za::String{va("%s #%d, health %.0f", PR_GetString(EDICT_NUM(num)->v.classname), num, EDICT_NUM(num)->v.health)};
}

void qvr::foegrab::init()
{
    Cmd_AddCommand("vr_foegrab_status", foegrabDiagStatus_f);
    Cmd_AddCommand("vr_foegrab_hurt", hurt_f);
    Cmd_AddCommand("vr_foegrab_berserk", berserk_f);
    Cmd_AddCommand("vr_foegrab_necksnap_test", neckSnapTest_f);
    Cmd_AddCommand("vr_foegrab_neck_angle", neckAngle_f);
}

void qvr::foegrab::neckDebugDraw(const glm::vec3& eye)
{
    const NeckDiag& d = neckDiag;
    if (!sv.active || !neckDiagOn() || d.ent <= 0 || d.ent >= sv.qcvm.num_edicts || !d.zone.valid)
    {
        return;
    }
    const HeadZone& z     = d.zone;
    const bool      both  = atHead(d.where[0]) && atHead(d.where[1]);
    constexpr float width = 0.15f;
    const glm::vec4 zoneColour{both ? glm::vec4{0.2f, 1.f, 0.3f, 0.8f} : glm::vec4{0.3f, 0.8f, 1.f, 0.7f}};
    // The zone: the head (circles where it is cut: the jaw, its middle, its widest across), the neck's column under it.
    const glm::vec3 n  = z.axis;
    const float headAt = za::min(za::sqrt(za::max(z.sphere() * z.sphere() - z.jaw() * z.jaw(), 0.f)), z.headAcross());
    diagCircle(z.centre + n * z.jaw(), n, headAt, zoneColour, width);
    diagCircle(z.centre, n, za::min(z.sphere(), z.headAcross()), zoneColour, width);
    const float topAlong = za::sqrt(za::max(z.sphere() * z.sphere() - z.headAcross() * z.headAcross(), 0.f));
    diagCircle(z.centre + n * topAlong, n, z.headAcross(), zoneColour, width);
    diagCircle(z.centre + n * z.jaw(), n, z.neckAcross(), zoneColour, width);
    diagCircle(z.centre + n * z.bottom(), n, z.neckAcross(), zoneColour, width);
    const glm::vec3 u = glm::normalize(
        glm::abs(n.z) < 0.9f ? glm::cross(n, glm::vec3{0.f, 0.f, 1.f}) : glm::cross(n, glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 v = glm::cross(n, u);
    for (const glm::vec3& side : {u, v, -u, -v})
    {
        lines::line(z.centre + n * z.bottom() + side * z.neckAcross(),
                    z.centre + n * z.jaw() + side * z.neckAcross(),
                    width,
                    zoneColour,
                    zoneColour);
        lines::line(z.centre + n * z.jaw() + side * headAt,
                    z.centre + n * topAlong + side * z.headAcross(),
                    width,
                    zoneColour,
                    zoneColour);
    }
    // Its neck's axis (magenta), through the top.
    const glm::vec4 axisColour{1.f, 0.3f, 1.f, 0.9f};
    lines::line(z.centre + n * z.bottom(), z.centre + n * (z.sphere() + 4.f), width, axisColour, axisColour);
    // The hands: where each holds (or would), from its palm.
    for (int h = 0; h < 2; h++)
    {
        const glm::vec4 c = whereColour(d.where[h]);
        lines::point(d.point[h], d.holds[h] ? 1.6f : 1.f, c);
        lines::line(d.palm[h], d.point[h], 0.08f, glm::vec4{1.f, 1.f, 1.f, 0.5f}, c);
    }
    // The line between the palms (yellow), and the twist's arc round the neck: Twist Angle (grey), the turn now
    // (orange, green once it is enough), from the line's way across the neck.
    const glm::vec4 lineColour{1.f, 0.95f, 0.2f, 0.9f};
    lines::line(d.palm[0], d.palm[1], width, lineColour, lineColour);
    const float need = za::max(vr_foegrab_necksnap_angle.value, 1.f);
    glm::vec3   from = d.palm[1] - d.palm[0];
    from -= n * glm::dot(from, n);
    from             = glm::length(from) > 0.01f ? glm::normalize(from) : u;
    const float arcR = z.sphere() + 3.f;
    diagArc(z.centre, n, from, arcR, za::min(need, 360.f), glm::vec4{0.7f, 0.7f, 0.7f, 0.6f}, width);
    if (d.measured && d.twist.turned > 0.f)
    {
        diagArc(z.centre,
                n,
                from,
                arcR + 0.6f,
                -za::min(d.twist.turned, 360.f),
                d.twist.turned >= need ? glm::vec4{0.2f, 1.f, 0.3f, 1.f} : glm::vec4{1.f, 0.55f, 0.1f, 1.f},
                0.3f);
    }

    // The panel: the hand line's numbers against Twist Angle.
    const NeckTwist& t    = d.twist;
    const double     time = sv.qcvm.time;
    char             text[512];
    char             last[40] = "";
    if (d.outcomeAt >= 0.0 && time - d.outcomeAt < 4.0)
    {
        q_snprintf(last, sizeof(last), d.snapped ? "last: SNAPPED %.0f deg" : "last: no snap, %.0f of %.0f", d.outcomeTurned, need);
    }
    char title[40], turn[40], parts[40], hands[40], best[40];
    q_snprintf(title, sizeof(title), "NECK SNAP: Hand Line %.2f s", neckWindow());
    q_snprintf(turn, sizeof(turn), "turn %4.0f / %.0f deg", t.turned, need);
    q_snprintf(parts, sizeof(parts), "line %4.0f wrists %4.0f", t.line, t.wrist);
    q_snprintf(hands, sizeof(hands), "off %-8s main %-8s", zoneName(d.where[0]), zoneName(d.where[1]));
    q_snprintf(best, sizeof(best), "best %3.0f deg", d.best);
    q_snprintf(text, sizeof(text), "%-30s\n%-30s\n%-30s\n%-30s\n%-30s\n%-30s\n%-30s", title, turn, "", parts, hands, best, last);
    constexpr float          track = 24.f;
    const text3d::OverlayBar bars[2]{
        {2, 3.f, track * za::min(t.turned / (2.f * need), 1.f), track, diagColour(t.turned >= need)},
        {2, 3.f + track * 0.5f, 0.15f, 0.15f, diagTick},
    };
    diagPanel(text, z.centre, z.sphere() + 9.f, 6.f, eye, za::Span<const text3d::OverlayBar>{bars, 2});
}
