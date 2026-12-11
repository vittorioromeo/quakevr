// vr_meleeaudit.cpp -- the melee audit's logger (vr_meleeaudit.hpp): reads the armed humanoids' acts and drawn
// weapons, writes "MA|" lines; changes nothing in the game.

#include "vr_meleeaudit.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "quakedef.h"
#include "vr_held.hpp"
#include "vr_hitreact.hpp"
#include "vr_progs.hpp"
#include "vr_meleetell.hpp"
#include "vr_text3d.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "vr_geom.hpp"

namespace qvr::meleeaudit
{
namespace
{
struct State
{
    int       logMode = 0;     // vr_meleeaudit_log's: 0 off, 1 the armed humanoids' lines
    bool      trail   = false; // vr_meleeaudit_trail's: each armed humanoid's blade tip leaves a trail
    glm::vec3 tipWas[256]{};   // ... each one's tip the frame before (by edict number)
    int       tipFrame[256]{}; // ... and that frame (host_framecount)
    double    shotEvery = 0.0; // vr_meleeaudit_shots's period (game seconds; 0 none)
    double    shotNext  = 0.0;
    int       shotCount = 0;
};
State st; // seat-shared: a debug log of the server's armed humanoids (one game, one log), not a seat's view

void log_f()
{
    if (Cmd_Argc() >= 2)
    {
        st.logMode = Q_atoi(Cmd_Argv(1));
    }
    Con_Printf("vr_meleeaudit_log %d\n", st.logMode);
}

// vr_meleeaudit_shots <seconds>: a screenshot (jpg) every that many game seconds while logging, each named in a
// "MASHOT|<time>|<n>" line, saved as screenshots/meleeaudit_<n>.jpg (n from 0); 0 stops (and puts the default
// cl_screenshotname back).
void shots_f()
{
    if (Cmd_Argc() >= 2)
    {
        st.shotEvery = Q_atof(Cmd_Argv(1));
        st.shotNext  = 0.0;
        if (st.shotEvery <= 0.0)
        {
            Cbuf_InsertText("cl_screenshotname screenshots/%map%_%date%_%time%\n");
        }
    }
    Con_Printf("vr_meleeaudit_shots %g\n", st.shotEvery);
}

// Point `p`'s distance from segment a..b.
[[nodiscard]] float pointSegment(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab  = b - a;
    const float     len = glm::dot(ab, ab);
    const float     t   = len > 0.f ? za::clamp(glm::dot(p - a, ab) / len, 0.f, 1.f) : 0.f;
    return glm::distance(p, a + ab * t);
}

// The gap (units) between the blade a..b and the player's box taken as an upright capsule (radius 16, its height).
[[nodiscard]] float gapToPlayer(const glm::vec3& a, const glm::vec3& b, const edict_t* player)
{
    const glm::vec3 o    = geom::vec(player->v.origin);
    const glm::vec3 low  = o + glm::vec3{0.f, 0.f, player->v.mins[2] + 16.f};
    const glm::vec3 high = o + glm::vec3{0.f, 0.f, player->v.maxs[2] - 16.f};
    float           best = 1e9f;
    for (int i = 0; i <= 16; i++)
    {
        const glm::vec3 p = a + (b - a) * (static_cast<float>(i) / 16.f);
        best              = za::min(best, pointSegment(p, low, high));
    }
    return best - 16.f;
}
} // namespace

// vr_meleeaudit_trail 0|1: each armed humanoid's blade tip leaves a short trail (the meleetell A/B scenes: the arc's
// shape and speed: dots spaced by its speed).
void trail_f()
{
    if (Cmd_Argc() > 1)
    {
        st.trail = Q_atoi(Cmd_Argv(1)) != 0;
    }
    Con_Printf("vr_meleeaudit_trail %d\n", st.trail ? 1 : 0);
}

void init()
{
    Cmd_AddCommand("vr_meleeaudit_trail", trail_f);
    Cmd_AddCommand("vr_meleeaudit_log", log_f);
    Cmd_AddCommand("vr_meleeaudit_shots", shots_f);
}

bool blade(int edictNum, glm::vec3& hilt, glm::vec3& tip, glm::vec3* hand)
{
    const progs::ServerVm      vm; // (the Rig Studio asks from its frames too)
    const progs::FieldOffsets& f = progs::fields();
    if (!sv.active || f.vr_ag_prop < 0 || edictNum < 1 || edictNum >= sv.qcvm.num_edicts)
    {
        return false;
    }
    edict_t* e = EDICT_NUM(edictNum);
    if (e->free || progs::fieldInt(e, f.vr_ag_prop) == 0)
    {
        return false;
    }
    edict_t*  w = PROG_TO_EDICT(progs::fieldInt(e, f.vr_ag_prop));
    glm::vec3 at{0.f}, fw{0.f}, up{0.f}, back{0.f}, front{0.f};
    float     radius = 0.f;
    if (!hitreact::drawnWeapon(NUM_FOR_EDICT(w), at, fw, up) || !held::drawnExtent(w, back, front, radius))
    {
        return false;
    }
    const glm::vec3 left = glm::cross(up, fw);
    hilt                 = at + fw * back.x + left * back.y + up * back.z;
    tip                  = at + fw * front.x + left * front.y + up * front.z;
    if (hand)
    {
        *hand = at;
    }
    return true;
}

void frame()
{
    const bool ab = vr_agrunt_meleetell_ab.value > 0.f;
    if ((st.logMode == 0 && !st.trail && !ab) || !sv.active || cls.state != ca_connected || sv.qcvm.num_edicts < 2)
    {
        return;
    }
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f = progs::fields();
    if (f.vr_ag_prop < 0 || f.vr_ag_act < 0)
    {
        return;
    }
    if (st.shotEvery > 0.0 && qcvm->time >= st.shotNext)
    {
        st.shotNext = qcvm->time + st.shotEvery;
        Cbuf_InsertText(va("cl_screenshotname screenshots/meleeaudit_%04d\nscreenshot jpg 85\n", st.shotCount));
        Con_Printf("MASHOT|%.4f|%d\n", qcvm->time, st.shotCount++);
    }
    const edict_t* player = progs::localPlayer();
    if (!player)
    {
        return;
    }
    for (int i = 2; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e->v.health <= 0.f || progs::fieldInt(e, f.vr_ag_prop) == 0)
        {
            continue;
        }
        glm::vec3 at{0.f}, a{0.f}, b{0.f};
        if (!blade(i, a, b, &at))
        {
            continue;
        }
        if (ab)
        {
            const int s = meleetell::abState(i);
            if (s >= 0)
            {
                // (at its feet, toward the player: never over the swing nor under a hint line)
                const glm::vec3 toPl = glm::normalize(
                    glm::vec3{player->v.origin[0] - e->v.origin[0], player->v.origin[1] - e->v.origin[1], 0.001f});
                const glm::vec3 over = glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2] + e->v.mins[2] + 4.f} +
                                       toPl * 24.f;
                const glm::vec3 tint = s == 1 ? glm::vec3{0.4f, 1.f, 0.4f} : glm::vec3{1.f, 0.6f, 0.3f};
                // (facing the player's view, flat and VR: about 12 units tall)
                text3d::queue(s == 1 ? "NEW" : "OLD",
                              over,
                              glm::vec3{0.f, player->v.v_angle[1], 0.f},
                              text3d::Align::Centre,
                              1.5f,
                              false,
                              &tint);
            }
        }
        if (st.trail && i < 256)
        {
            if (st.tipFrame[i] == host_framecount - 1)
            {
                vec3_t s0{st.tipWas[i].x, st.tipWas[i].y, st.tipWas[i].z}, s1{b.x, b.y, b.z};
                R_RocketTrail(s0, s1, 3);
            }
            st.tipWas[i]   = b;
            st.tipFrame[i] = host_framecount;
        }
        if (st.logMode == 0)
        {
            continue;
        }
        Con_Printf("MA|%.4f|%d|%s|%g|%.4f|%g|%g|%g|%.2f %.2f %.2f %.1f|%.2f %.2f %.2f|%.2f %.2f %.2f|%.2f|%.2f %.2f %.2f\n",
                   qcvm->time,
                   i,
                   PR_GetString(e->v.classname),
                   static_cast<double>(progs::fieldFloat(e, f.vr_ag_act)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_at, 0.f)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_kind, 0.f)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_hit, 0.f)),
                   static_cast<double>(progs::fieldFloatOr(e, f.vr_ag_act_speed, 0.f)),
                   static_cast<double>(e->v.origin[0]),
                   static_cast<double>(e->v.origin[1]),
                   static_cast<double>(e->v.origin[2]),
                   static_cast<double>(e->v.angles[1]),
                   static_cast<double>(at.x),
                   static_cast<double>(at.y),
                   static_cast<double>(at.z),
                   static_cast<double>(b.x),
                   static_cast<double>(b.y),
                   static_cast<double>(b.z),
                   static_cast<double>(gapToPlayer(a, b, player)),
                   static_cast<double>(player->v.origin[0] + player->v.view_ofs[0]),
                   static_cast<double>(player->v.origin[1] + player->v.view_ofs[1]),
                   static_cast<double>(player->v.origin[2] + player->v.view_ofs[2]));
    }
}
} // namespace qvr::meleeaudit
