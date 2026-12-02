// vr_closeup_diag.cpp -- the up-close GPU scene's tools (questspikes4; vr_closeup.hpp).
//
// vr_debug_closeup <dist> <side> [<dist> <side> ...]: the live monsters nearest you (as many as pairs given), in the
// order they were made, put <dist> units along the view's level forward and <side> units to its right (each keeps its
// height: on the floor it stood on), turned to face you. With vr_debug_head_pose 1 the view is the posed head's, so the
// scene is the same whatever way the unworn headset lies.
//
// vr_debug_coverage: the next frame, how much of each eye the monsters' drawn triangles cover (every entity of the
// level drawn with an alias model, but your own), printed. Their triangles as drawn (vr_modelcollide.cpp's
// drawnTriangles: the rig's bones, the lerp) rasterised on the CPU on a 160 x 160 grid over the eye's projection: the
// same count on the PC and on the Quest, whatever the GL (GLES has no sample-counting query).

#include "vr_closeup.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_hands.hpp"
#include "vr_modelcollide.hpp"
#include "vr_progs.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"


namespace qvr::closeup
{
namespace
{

constexpr int grid = 160; // cells across each eye's projection (NDC), each way

struct Coverage
{
    bool                  asked{false};          // vr_debug_coverage: measure the next eyes
    bool                  done[2]{false, false}; // each eye measured
    float                 share[2]{0.f, 0.f};    // of the eye's cells covered
    int                   models[2]{0, 0};
    int                   tris[2]{0, 0};
    unsigned char         cells[grid * grid]{};
    za::Vector<glm::vec3> drawn; // one model's triangles (three corners each)
};
Coverage coverage; // seat-shared: a debug measure of the eyes drawn (one headset's), printed once

float edge(const glm::vec2& a, const glm::vec2& b, const glm::vec2& p)
{
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

// One triangle (grid coordinates) into the cells; either winding.
void fill(const glm::vec2& a, const glm::vec2& b, const glm::vec2& c)
{
    const float area = edge(a, b, c);
    if (area == 0.f)
    {
        return;
    }
    const int   x0   = za::clamp(static_cast<int>(za::min(a.x, za::min(b.x, c.x))), 0, grid - 1);
    const int   x1   = za::clamp(static_cast<int>(za::max(a.x, za::max(b.x, c.x))), 0, grid - 1);
    const int   y0   = za::clamp(static_cast<int>(za::min(a.y, za::min(b.y, c.y))), 0, grid - 1);
    const int   y1   = za::clamp(static_cast<int>(za::max(a.y, za::max(b.y, c.y))), 0, grid - 1);
    const float sign = area > 0.f ? 1.f : -1.f;
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            const glm::vec2 p{static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f};
            if (sign * edge(a, b, p) >= 0.f && sign * edge(b, c, p) >= 0.f && sign * edge(c, a, p) >= 0.f)
            {
                coverage.cells[y * grid + x] = 1;
            }
        }
    }
}

void closeupDiagMeasure(int eye)
{
    float proj[16], view[16], vp[16];
    R_StereoViewMatrices(proj, view, vp);
    const glm::mat4 viewProj = glm::make_mat4(vp);
    for (unsigned char& c : coverage.cells)
    {
        c = 0;
    }
    int models = 0, tris = 0;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e   = cl_visedicts[i];
        const int       num = static_cast<int>(e - cl_entities);
        if (num <= 0 || num >= cl.num_entities || num == cl.viewentity || !e->model || e->model->type != mod_alias)
        {
            continue; // (the world, your own, the view's models, the temporary entities)
        }
        if (!modelcollide::drawnTriangles(*e, num, coverage.drawn))
        {
            continue;
        }
        ++models;
        const za::SizeT n = coverage.drawn.size() / 3;
        for (za::SizeT t = 0; t < n; t++)
        {
            glm::vec2 g[3];
            bool      front = true;
            for (int k = 0; k < 3; k++)
            {
                const glm::vec4 clip = viewProj * glm::vec4{coverage.drawn[t * 3 + k], 1.f};
                if (clip.w < 1.f)
                {
                    front = false; // (behind the near plane: not clipped, left out)
                    break;
                }
                g[k] = (glm::vec2{clip.x, clip.y} / clip.w * 0.5f + 0.5f) * static_cast<float>(grid);
            }
            if (front)
            {
                fill(g[0], g[1], g[2]);
                ++tris;
            }
        }
    }
    int covered = 0;
    for (const unsigned char c : coverage.cells)
    {
        covered += c;
    }
    coverage.share[eye]  = static_cast<float>(covered) / static_cast<float>(grid * grid);
    coverage.models[eye] = models;
    coverage.tris[eye]   = tris;
    coverage.done[eye]   = true;
}

void coverage_f()
{
    coverage.asked   = true;
    coverage.done[0] = coverage.done[1] = false;
}

struct Near
{
    int   num;
    float dist;
};

void closeup_f()
{
    const int pairs = (Cmd_Argc() - 1) / 2;
    if (pairs < 1)
    {
        Con_Printf(
            "vr_debug_closeup <dist> <side> [<dist> <side> ...]: the nearest live monsters put along the view's forward\n");
        return;
    }
    if (!sv.active || !sv_player)
    {
        Con_Printf("vr_debug_closeup: no game running\n");
        return;
    }
    const progs::ServerVm vm;
    // The nearest live monsters, as many as pairs given
    const glm::vec3  you{sv_player->v.origin[0], sv_player->v.origin[1], sv_player->v.origin[2]};
    za::Vector<Near> nearest;
    for (int i = 1; i < sv.qcvm.num_edicts; i++)
    {
        edict_t* ent = EDICT_NUM(i);
        if (ent->free || ent == sv_player || !(static_cast<int>(ent->v.flags) & FL_MONSTER) || ent->v.health <= 0.f)
        {
            continue;
        }
        const float d = glm::length(glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]} - you);
        nearest.pushBack({i, d});
    }
    // (a few: a selection by repeated minimum)
    za::Vector<int> chosen;
    for (int p = 0; p < pairs && !nearest.empty(); p++)
    {
        za::SizeT best = 0;
        for (za::SizeT k = 1; k < nearest.size(); k++)
        {
            if (nearest[k].dist < nearest[best].dist)
            {
                best = k;
            }
        }
        chosen.pushBack(nearest[best].num);
        nearest[best] = nearest.back();
        nearest.popBack();
    }
    // In the order they were made (the first spawned the first pair)
    for (za::SizeT a = 0; a < chosen.size(); a++)
    {
        for (za::SizeT b = a + 1; b < chosen.size(); b++)
        {
            if (chosen[b] < chosen[a])
            {
                const int t = chosen[a];
                chosen[a]   = chosen[b];
                chosen[b]   = t;
            }
        }
    }
    // The head as the eyes are drawn from (with vr_debug_head_pose, the posed head): its yaw's level forward
    const hands::State& s   = hands::current();
    const float         yaw = glm::radians(s.headAngles.y);
    const glm::vec2     fwd{za::cos(yaw), za::sin(yaw)};
    const glm::vec2     side{fwd.y, -fwd.x}; // (right of the level forward)
    const glm::vec2     head{s.head.x, s.head.y};
    Con_Printf("vr_debug_closeup: the head at %.0f %.0f %.0f, yaw %.0f, pitch %.0f (the view's %.0f %.0f %.0f, yaw %.0f)\n",
               s.head.x,
               s.head.y,
               s.head.z,
               s.headAngles.y,
               s.headAngles.x,
               r_refdef.vieworg[0],
               r_refdef.vieworg[1],
               r_refdef.vieworg[2],
               r_refdef.viewangles[1]);
    for (za::SizeT k = 0; k < chosen.size(); k++)
    {
        edict_t*        ent  = EDICT_NUM(chosen[k]);
        const float     dist = Q_atof(Cmd_Argv(1 + static_cast<int>(k) * 2));
        const float     offs = Q_atof(Cmd_Argv(2 + static_cast<int>(k) * 2));
        const glm::vec2 at   = head + fwd * dist + side * offs;
        ent->v.origin[0]     = at.x;
        ent->v.origin[1]     = at.y;
        ent->v.angles[1]     = glm::degrees(za::atan2(-fwd.y, -fwd.x)); // facing you
        ent->v.velocity[0] = ent->v.velocity[1] = 0.f;
        SV_LinkEdict(ent, false);
        Con_Printf("vr_debug_closeup: %s (%d) at %.0f along, %.0f right: %.0f %.0f %.0f\n",
                   PR_GetString(ent->v.classname),
                   chosen[k],
                   dist,
                   offs,
                   ent->v.origin[0],
                   ent->v.origin[1],
                   ent->v.origin[2]);
    }
}

} // namespace

void afterEye(int eye)
{
    if (!coverage.asked || eye < 0 || eye > 1)
    {
        return;
    }
    closeupDiagMeasure(eye);
    if (!coverage.done[0] || !coverage.done[1])
    {
        return;
    }
    coverage.asked = false;
    Con_Printf("vr_debug_coverage: eye L %.1f%% R %.1f%% (%d models, %d triangles)\n",
               coverage.share[0] * 100.f,
               coverage.share[1] * 100.f,
               coverage.models[0],
               coverage.tris[0]);
}

void registerDiagCommands()
{
    Cmd_AddCommand("vr_debug_closeup", closeup_f);
    Cmd_AddCommand("vr_debug_coverage", coverage_f);
}

} // namespace qvr::closeup
