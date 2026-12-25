// vr_gripscan: the things of the grip scan (Misc/quakevr/carry/grip_scan_test.py; ROUND29 "gripmodel"): anything a hand
// can hold, made and put at a hand at random, the way a hand reaches for it: a random point of its drawn surface at the
// closing fingers, turned any way with that point's side to the palm. The test then closes the hand and reads what is
// drawn (vr_grip_contacts).

#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "vr_api_progs.h"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_limbmodel.hpp"
#include "vr_progs.hpp"
#include "vr_shared_world.hpp"
#include "vr_units.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcpy.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"

using namespace qvr;

namespace
{

struct GripScan
{
    za::String            spec; // the thing asked for
    int                   num{0};
    double                made{0.0};
    za::U32               seed{1};
    za::Vector<glm::vec3> tris;
};
seat::SharedWorld<GripScan, seat::Replication::Authoritative> gripScan{"grip scan"};

float unit()
{
    za::U32& seed = gripScan.get().seed;
    seed          = seed * 1664525u + 1013904223u;
    return static_cast<float>(seed >> 8) / 16777216.f;
}

glm::vec3 direction()
{
    for (;;)
    {
        const glm::vec3 v{unit() * 2.f - 1.f, unit() * 2.f - 1.f, unit() * 2.f - 1.f};
        const float     l = glm::dot(v, v);
        if (l > 1e-4f && l <= 1.f)
        {
            return v / za::sqrt(l);
        }
    }
}

// The newest entity with `model` (the game's throw functions don't say what they made).
edict_t* newest(const char* model)
{
    for (int i = qcvm->num_edicts - 1; i > 0; i--)
    {
        edict_t* e = EDICT_NUM(i);
        if (!e->free && e->v.model && !ZA_STRCMP(PR_GetString(e->v.model), model))
        {
            return e;
        }
    }
    return nullptr;
}

// "gib:<model>" (a gib or a head, any alias model: the game's ThrowGib), "limb:<monster's model>[#bone]" (one of its
// limbs, by the seed, or that one: VR_Limb_Throw), "smallgib:meat|brain|tooth" (as a hit tears one out, that small:
// VR_SmallGib_SpawnAs), "debris:<model>" (a rock, a brick, dynamite), else a classname (its spawn function).
edict_t* make(edict_t* player, const char* spec, const glm::vec3& at, double now)
{
    const char* const colon = ZA_STRCHR(spec, ':');
    if (!colon)
    {
        return box3d::spawnClass(spec, at, glm::vec3{0.f});
    }
    const char* what = colon + 1;
    if (!ZA_STRNCMP(spec, "debris:", 7))
    {
        return box3d::spawnClass("vr_debris_piece", at, glm::vec3{0.f}, what);
    }
    if (!ZA_STRNCMP(spec, "smallgib:", 9))
    {
        const func_t small = progs::findFunction("VR_SmallGib_SpawnAs");
        if (!small)
        {
            return nullptr;
        }
        pr_global_struct->time = static_cast<float>(now);
        pr_global_struct->self = EDICT_TO_PROG(player);
        geom::store(at, G_VECTOR(OFS_PARM0));
        geom::store(glm::vec3{0.f}, G_VECTOR(OFS_PARM1));
        G_INT(OFS_PARM2)   = EDICT_TO_PROG(player);
        G_FLOAT(OFS_PARM3) = !ZA_STRCMP(what, "brain") ? 1.f : !ZA_STRCMP(what, "tooth") ? 2.f : 0.f;
        PR_ExecuteProgram(small);
        const int made = G_INT(OFS_RETURN);
        return made ? PROG_TO_EDICT(made) : nullptr;
    }
    const bool   limb = !ZA_STRNCMP(spec, "limb:", 5);
    const func_t fn   = progs::findFunction(limb ? "VR_Limb_Throw" : "ThrowGib");
    const char*  name = what;
    int          bone = 0;
    za::String   monster;
    if (limb)
    {
        const char* const number = ZA_STRCHR(what, '#');
        const int         asked  = number ? Q_atoi(number + 1) : -1;
        monster.assign(what, number ? static_cast<za::SizeT>(number - what) : ZA_STRLEN(what));
        what = monster.cStr();
        int bones[32], n = 0;
        for (int b = 0; b < 32; b++)
        {
            if ((asked < 0 || b == asked) && limbmodel::available(what, b))
            {
                bones[n++] = b;
            }
        }
        if (n == 0)
        {
            Con_Printf("gripscan: %s has no limbs\n", what);
            return nullptr;
        }
        bone = bones[static_cast<int>(unit() * static_cast<float>(n)) % n];
        name = limbmodel::keptName(what, bone, 0);
    }
    if (!fn || !name)
    {
        return nullptr;
    }
    pr_global_struct->time = static_cast<float>(now);
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(player);
    if (limb)
    {
        G_INT(OFS_PARM1)   = PR_SetEngineString(name);
        G_FLOAT(OFS_PARM2) = static_cast<float>(bone);
        geom::store(at, G_VECTOR(OFS_PARM3));
        for (const int parm : {OFS_PARM4, OFS_PARM5, OFS_PARM6})
        {
            geom::store(glm::vec3{0.f}, G_VECTOR(parm));
        }
    }
    else
    {
        // (as the game's own code calls it: self, then its parameters)
        char*     copy = nullptr;
        const int str  = PR_AllocString(static_cast<int>(ZA_STRLEN(name)) + 1, &copy);
        ZA_STRCPY(copy, name);      // NOLINT(clang-analyzer-security.insecureAPI.strcpy): allocated strlen + 1
        VR_LatePrecacheModel(copy); // (kept: the precache's name)
        G_INT(OFS_PARM0)   = str;
        G_FLOAT(OFS_PARM1) = -10.f;
    }
    PR_ExecuteProgram(fn);
    return newest(name);
}

[[nodiscard]] const qmodel_t* modelOf(const edict_t* e)
{
    const int index = static_cast<int>(e->v.modelindex);
    return index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
}

// How far the thing's drawn surface goes from its origin, each way, as it is turned.
void drawnBounds(const edict_t* e, const za::Vector<glm::vec3>& tris, glm::vec3& least, glm::vec3& most)
{
    const qmodel_t* model = modelOf(e);
    const glm::mat3 axes  = held::axesFromAngles(e->v.angles, model && model->type == mod_brush);
    least                 = glm::vec3{1e9f};
    most                  = glm::vec3{-1e9f};
    for (const glm::vec3& v : tris)
    {
        least = glm::min(least, axes * v);
        most  = glm::max(most, axes * v);
    }
}

// The thing laid on the floor `ahead` units in front of the player, turned by the seed, to come to rest there by itself.
void toFloor(const edict_t* player, edict_t* e, const za::Vector<glm::vec3>& tris, float ahead)
{
    geom::store(glm::vec3{unit() * 60.f - 30.f, unit() * 360.f, unit() * 60.f - 30.f}, e->v.angles);
    glm::vec3 least, most;
    drawnBounds(e, tris, least, most);
    const float yaw = glm::radians(player->v.v_angle[1]);
    glm::vec3   at  = geom::vec(player->v.origin) + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * ahead;
    at.z += player->v.mins[2] + 1.f;
    geom::store(at - glm::vec3{(least.x + most.x) * 0.5f, (least.y + most.y) * 0.5f, least.z}, e->v.origin);
    VectorCopy(vec3_origin, e->v.velocity);
    VectorCopy(vec3_origin, e->v.avelocity);
    progs::setFieldVec(e, progs::fields().vr_spin, glm::vec3{0.f});
    SV_LinkEdict(e, false);
}

// The player's view turned to the middle of the thing's drawn surface. The thing itself first put at the nearest whole
// unit and 15 degrees of where it came to rest: two games' things then lie the same, not nearly so.
void lookAt(edict_t* player, edict_t* e)
{
    for (int i = 0; i < 3; i++)
    {
        e->v.angles[i] = za::round(e->v.angles[i] / 15.f) * 15.f;
        e->v.origin[i] = za::round(e->v.origin[i]);
    }
    VectorCopy(vec3_origin, e->v.velocity);
    SV_LinkEdict(e, false);
    Con_Printf("gripscan: %s lies at %.1f %.1f %.1f turned %.1f %.1f %.1f\n",
               PR_GetString(e->v.model),
               e->v.origin[0] - player->v.origin[0],
               e->v.origin[1] - player->v.origin[1],
               e->v.origin[2] - player->v.origin[2],
               e->v.angles[0],
               e->v.angles[1],
               e->v.angles[2]);
    za::Vector<glm::vec3> tris;
    if (!held::drawnVertices(e, tris) || tris.empty())
    {
        return;
    }
    glm::vec3 least, most;
    drawnBounds(e, tris, least, most);
    const glm::vec3 d = geom::vec(e->v.origin) + (least + most) * 0.5f - progs::fieldVec(player, progs::fields().headpos);
    geom::store(glm::vec3{-glm::degrees(za::atan2(d.z, glm::length(glm::vec2{d.x, d.y}))),
                          glm::degrees(za::atan2(d.y, d.x)),
                          0.f},
                player->v.angles);
    player->v.fixangle = 1;
}

// How much of a 16:9 screen the thing covers, seen from the player's eye along his view at the `fov` set (fov_adapt's
// widening), and of the screen's middle third both ways, in percent: its drawn triangles on a grid (the hand not counted).
void viewShare(edict_t* player, edict_t* e, float fov)
{
    constexpr int         wide = 192, high = 108;
    constexpr float       nearest = 1.f; // units before the eye
    za::Vector<glm::vec3> tris;
    if (!held::drawnVertices(e, tris))
    {
        return;
    }
    const float               tanX = za::tan(glm::radians(fov) * 0.5f) * (16.f / 9.f) * 0.75f, tanY = tanX * 9.f / 16.f;
    const glm::mat3           view = glm::transpose(held::axesFromAngles(player->v.v_angle, true));
    const glm::mat3           axes = view * held::axesFromAngles(e->v.angles, false);
    const glm::vec3           at   = view * (geom::vec(e->v.origin) - progs::fieldVec(player, progs::fields().headpos));
    za::Vector<unsigned char> grid(wide * high, 0);
    const auto                fill = [&](const glm::vec2& a, const glm::vec2& b, const glm::vec2& c)
    {
        const auto side = [](const glm::vec2& p, const glm::vec2& q, const glm::vec2& r)
        { return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x); };
        const int x0 = static_cast<int>(za::clamp(glm::min(a.x, glm::min(b.x, c.x)), 0.f, static_cast<float>(wide)));
        const int x1 = static_cast<int>(za::clamp(glm::max(a.x, glm::max(b.x, c.x)), -1.f, wide - 1.f));
        const int y0 = static_cast<int>(za::clamp(glm::min(a.y, glm::min(b.y, c.y)), 0.f, static_cast<float>(high)));
        const int y1 = static_cast<int>(za::clamp(glm::max(a.y, glm::max(b.y, c.y)), -1.f, high - 1.f));
        for (int y = y0; y <= y1; y++)
        {
            for (int x = x0; x <= x1; x++)
            {
                const glm::vec2 p{static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f};
                const float     u = side(a, b, p), v = side(b, c, p), w = side(c, a, p);
                if ((u >= 0.f && v >= 0.f && w >= 0.f) || (u <= 0.f && v <= 0.f && w <= 0.f))
                {
                    grid[static_cast<za::SizeT>(y * wide + x)] = 1;
                }
            }
        }
    };
    for (za::SizeT i = 0; i + 2 < tris.size(); i += 3)
    {
        // (cut at the nearest plane: up to four corners)
        glm::vec2 corner[4];
        int       n = 0;
        for (za::SizeT j = 0; j < 3; j++)
        {
            const glm::vec3 a = at + axes * tris[i + j], b = at + axes * tris[i + (j + 1) % 3];
            const auto      put = [&](const glm::vec3& p)
            { corner[n++] = {(0.5f - p.y / (p.x * tanX) * 0.5f) * wide, (0.5f - p.z / (p.x * tanY) * 0.5f) * high}; };
            if (a.x >= nearest)
            {
                put(a);
            }
            if ((a.x >= nearest) != (b.x >= nearest))
            {
                put(a + (b - a) * ((nearest - a.x) / (b.x - a.x)));
            }
        }
        for (int k = 2; k < n; k++)
        {
            fill(corner[0], corner[k - 1], corner[k]);
        }
    }
    int all = 0, middle = 0;
    for (int y = 0; y < high; y++)
    {
        for (int x = 0; x < wide; x++)
        {
            const int on = grid[static_cast<za::SizeT>(y * wide + x)];
            all += on;
            middle += x >= wide / 3 && x < wide * 2 / 3 && y >= high / 3 && y < high * 2 / 3 ? on : 0;
        }
    }
    Con_Printf("gripscan view: %s fov %.0f covers %.1f of the screen, %.1f of its middle\n",
               PR_GetString(e->v.model),
               fov,
               100.f * static_cast<float>(all) / (wide * high),
               900.f * static_cast<float>(middle) / (wide * high));
}

} // namespace

// vr_gripscan <thing> main|off <seed>: the thing (make's; the one made before while it lasts) at that hand. With nine
// numbers after it, not at random: its origin, its x and its z axis in the hand's frame (forward, left, up); that hand,
// its grip pressed before, takes it at once.
// vr_gripscan <thing> floor <seed> [units ahead]: laid on the floor in front of you instead (flatsamehold_test.py).
// vr_gripscan look: the flat view turned to it. vr_gripscan view <fov>: how much of the screen it covers (flatholdview_test.py).
void qvr::grip::scanPlace_f()
{
    const bool look = Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "look");
    const bool view = Cmd_Argc() == 3 && !ZA_STRCMP(Cmd_Argv(1), "view");
    if (!sv.active || (Cmd_Argc() < 4 && !look && !view))
    {
        Con_Printf(
            "usage: vr_gripscan <classname | gib:model | debris:model | limb:monster model> main|off <seed> [its place, x axis, z axis in the hand]\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t* const        player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        return;
    }
    GripScan& s = gripScan.get();
    edict_t*  e = s.num > 0 && s.num < qcvm->num_edicts ? EDICT_NUM(s.num) : nullptr;
    if (look || view)
    {
        if (e && !e->free)
        {
            look ? lookAt(player, e) : viewShare(player, e, Q_atof(Cmd_Argv(2)));
        }
        return;
    }
    const int  hand = !ZA_STRCMP(Cmd_Argv(2), "main") ? 1 : 0;
    const bool limb = !ZA_STRNCMP(Cmd_Argv(1), "limb:", 5);
    s.seed          = static_cast<za::U32>(Q_atoi(Cmd_Argv(3))) * 2654435761u + 7u;
    for (int i = 0; i < 4; i++)
    {
        (void)unit();
    }
    const double now = qcvm->time;
    // (made again for each limb, before a gib fades, and once a weapon or armour is taken for good)
    if (!e || e->free || limb || !*PR_GetString(e->v.model) || s.spec != Cmd_Argv(1) || now > s.made + 6.0)
    {
        if (e && !e->free && s.num > svs.maxclients)
        {
            ED_Free(e);
        }
        s.num                 = 0;
        s.spec                = Cmd_Argv(1);
        s.made                = now;
        const glm::vec3 ahead = geom::vec(player->v.origin) + glm::vec3{0.f, 0.f, 60.f};
        e                     = make(player, Cmd_Argv(1), ahead, now);
        if (!e || e->free)
        {
            Con_Printf("gripscan: can't make %s: FAIL\n", Cmd_Argv(1));
            return;
        }
        s.num = NUM_FOR_EDICT(e);
    }
    if (!held::drawnVertices(e, s.tris) || s.tris.size() < 3)
    {
        Con_Printf("gripscan: %s has no drawn triangles: FAIL\n", Cmd_Argv(1));
        return;
    }
    if (!ZA_STRCMP(Cmd_Argv(2), "floor"))
    {
        toFloor(player, e, s.tris, Cmd_Argc() >= 5 ? Q_atof(Cmd_Argv(4)) : 20.f);
        Con_Printf("gripscan: %d %s on the floor\n", s.num, PR_GetString(e->v.model));
        return;
    }

    // A point of its surface, each part of it as likely as it is large, and the way out of the thing there.
    glm::vec3  mid{0.f};
    float      area   = 0.f;
    const auto areaOf = [&](za::SizeT i)
    { return glm::length(glm::cross(s.tris[i + 1] - s.tris[i], s.tris[i + 2] - s.tris[i])); };
    for (za::SizeT i = 0; i + 2 < s.tris.size(); i += 3)
    {
        const float a = areaOf(i);
        area += a;
        mid += (s.tris[i] + s.tris[i + 1] + s.tris[i + 2]) * (a / 3.f);
    }
    mid /= area;
    float     left = unit() * area;
    za::SizeT t    = 0;
    for (; t + 5 < s.tris.size() && left > areaOf(t); t += 3)
    {
        left -= areaOf(t);
    }
    float u = unit(), v = unit();
    if (u + v > 1.f)
    {
        u = 1.f - u;
        v = 1.f - v;
    }
    const glm::vec3 a = s.tris[t], b = s.tris[t + 1], c = s.tris[t + 2];
    const glm::vec3 p = a + (b - a) * u + (c - a) * v;
    glm::vec3       n = glm::cross(b - a, c - a);
    n                 = glm::length(n) > 1e-6f ? glm::normalize(n) : direction();
    n                 = glm::dot(n, p - mid) < 0.f ? -n : n;

    // Turned so that the point's side is to the palm, up to 45 degrees or so off it, and any way round; the point where
    // the fingers close, up to 1.5 cm off.
    const glm::vec3 handAngles = progs::fieldVec(player, progs::handFields(hand).rot);
    const glm::mat3 axes       = held::axesFromAngles(&handAngles[0], true);
    const auto      frame      = handFrameOf(player, hand, hand == 0);
    const glm::vec3 to         = axes * glm::normalize(-glm::normalize(frame.palmNormal) + direction() * 0.7f);
    const glm::vec3 side       = glm::normalize(glm::cross(to, direction()));
    const glm::vec3 nSide      = glm::normalize(glm::cross(n, direction()));
    const glm::mat3 from{n, nSide, glm::cross(n, nSide)};
    const glm::mat3 onto{to, side, glm::cross(to, side)};
    const glm::mat3 rot    = onto * glm::transpose(from);
    const float     cm     = 0.01f * units::metresToUnits();
    const glm::vec3 at     = progs::fieldVec(player, progs::handFields(hand).pos) + axes * frame.channelPoint +
                             direction() * (unit() * 1.5f * cm);
    const qmodel_t* model  = modelOf(e);
    glm::mat3       turned = rot;
    glm::vec3       origin = at - rot * p;
    if (Cmd_Argc() >= 13)
    {
        glm::vec3 given[3];
        for (int i = 0; i < 9; i++)
        {
            given[i / 3][i % 3] = Q_atof(Cmd_Argv(4 + i));
        }
        const glm::vec3 x = glm::normalize(given[1]);
        const glm::vec3 y = glm::normalize(glm::cross(given[2], x));
        turned            = axes * glm::mat3{x, y, glm::cross(x, y)};
        origin            = progs::fieldVec(player, progs::handFields(hand).pos) + axes * given[0];
    }
    held::anglesFromAxes(turned, e->v.angles, model && model->type == mod_brush);
    geom::store(origin, e->v.origin);
    VectorCopy(vec3_origin, e->v.velocity);
    VectorCopy(vec3_origin, e->v.avelocity);
    progs::setFieldVec(e, progs::fields().vr_spin, glm::vec3{0.f});
    SV_LinkEdict(e, false);
    const func_t take = Cmd_Argc() >= 13 ? progs::findFunction("VR_Carry_Start") : 0;
    if (take)
    {
        // (into the closed hand at once: loose for a frame it falls, and the hand pushes it)
        pr_global_struct->time = static_cast<float>(now);
        pr_global_struct->self = EDICT_TO_PROG(player);
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(player);
        G_FLOAT(OFS_PARM1)     = static_cast<float>(hand);
        G_INT(OFS_PARM2)       = EDICT_TO_PROG(e);
        PR_ExecuteProgram(take);
    }
    held::traceEntity(s.num);
    Con_Printf("gripscan: %d %s at the %s hand\n", s.num, PR_GetString(e->v.model), hand ? "main" : "off");
}
