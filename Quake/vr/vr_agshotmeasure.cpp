// vr_agshotmeasure.cpp -- the armed humanoids' shots against their guns' drawn lines (vr_agshotmeasure.hpp): a
// measurement only (agshotmeasure, archive/ROUND26.md). Each shot as fired and as the other vr_agrunt_shot_drawn would fire it,
// from the same moment: the drawn turn (raw, past the 30-degree cap too), the muzzle's shift, both lines' miss of the
// target, whether each would reach it (its box, the world between), and each line's angle off the gun as drawn.

#include "vr_agshotmeasure.hpp"

#include "q_defs.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "world.h"
#include "cmd.h"
#include "console.h"
#include "vr_files.hpp"
#include "vr_geom.hpp"
#include "vr_hitreact.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>

using namespace qvr;

namespace
{

constexpr float degPerRad = 57.2957795f;

enum Stance : int
{
    Standing = 0,
    Moving,
    Fallen,
    Ragdoll,
};
constexpr const char* stanceNames[] = {"standing", "moving", "fallen", "ragdoll"};

// A shot: line 0 the AI's (vr_agrunt_shot_drawn 0), line 1 the drawn one's (1).
struct Rec
{
    char  rig[32]{};
    char  weapon[32]{};
    int   wid{0};
    int   stance{Standing};
    float range{0.f};         // the muzzle to the target's middle (units)
    bool  drawn{false};       // the gun drawn lately (weapondrawnpose 21 has data)
    float turn{-1.f};         // its turn off the server's (degrees, raw; -1 not drawn)
    bool  applies{false};     // ... within (0.01, 30): line 1 turned
    float shift{0.f};         // line 1's muzzle less line 0's (units)
    float miss[2]{};          // each line's nearest to the target's middle (units)
    bool  hit[2]{};           // ... reaching its box, nothing of the world before it
    float gap{0.f};           // the two lines apart at the target's range (units)
    float vis[2]{-1.f, -1.f}; // each line off the gun as drawn (degrees; -1 not drawn)
    float predErr{0.f};       // the fired line off the one predicted for the setting in force (degrees: a check)
    bool  converged{false};
    bool  turnedActual{false};
    float slip{-1.f};    // the fired line off the one VR_AG_SetHand's QC meant (degrees; -1 not converged)
    float visFix{-1.f};  // ... that one off the gun as drawn (degrees)
    float missFix{0.f};  // ... its miss of the target's middle (units)
    bool  hitFix{false}; // ... reaching it
};

bool                recording = false; // seat-shared: a measurement of the server's shots
za::Vector<Rec>     recs;              // seat-shared: ... its rows
constexpr za::SizeT maxRecs = 200000;

[[nodiscard]] glm::vec2 yawPitch(const glm::vec3& d)
{
    return {za::atan2(d.y, d.x) * degPerRad, za::atan2(d.z, glm::length(glm::vec2{d.x, d.y})) * degPerRad};
}

[[nodiscard]] glm::vec3 fromYawPitch(const glm::vec2& a)
{
    const float y = a.x / degPerRad, p = a.y / degPerRad;
    return {za::cos(y) * za::cos(p), za::sin(y) * za::cos(p), za::sin(p)};
}

[[nodiscard]] float degreesApart(const glm::vec3& a, const glm::vec3& b)
{
    const float la = glm::length(a), lb = glm::length(b);
    if (la < 1e-6f || lb < 1e-6f)
    {
        return 0.f;
    }
    return za::atan2(glm::length(glm::cross(a, b)), glm::dot(a, b)) * degPerRad;
}

[[nodiscard]] glm::vec3 rotate(const glm::vec3& v, const glm::vec3& turn)
{
    const float deg = glm::length(turn);
    if (deg < 1e-5f)
    {
        return v;
    }
    return glm::angleAxis(deg / degPerRad, turn / deg) * v;
}

// The ray (o, d) into the box: its distance along d, or -1.
[[nodiscard]] float rayBox(const glm::vec3& o, const glm::vec3& d, const glm::vec3& lo, const glm::vec3& hi)
{
    float t0 = 0.f, t1 = 1e9f;
    for (int i = 0; i < 3; i++)
    {
        if (d[i] > -1e-6f && d[i] < 1e-6f)
        {
            if (o[i] < lo[i] || o[i] > hi[i])
            {
                return -1.f;
            }
            continue;
        }
        float a = (lo[i] - o[i]) / d[i], b = (hi[i] - o[i]) / d[i];
        if (a > b)
        {
            const float t = a;
            a             = b;
            b             = t;
        }
        t0 = za::max(t0, a);
        t1 = za::min(t1, b);
        if (t0 > t1)
        {
            return -1.f;
        }
    }
    return t0;
}

[[nodiscard]] bool reaches(edict_t* shooter, const glm::vec3& o, const glm::vec3& d, const glm::vec3& lo, const glm::vec3& hi)
{
    const float t = rayBox(o, d, lo, hi);
    if (t < 0.f)
    {
        return false;
    }
    vec3_t          a{o.x, o.y, o.z}, zero{0.f, 0.f, 0.f};
    const glm::vec3 e = o + d * t;
    vec3_t          b{e.x, e.y, e.z};
    const trace_t   tr = SV_Move(a, zero, zero, b, MOVE_NOMONSTERS, shooter);
    return tr.fraction >= 0.999f && !tr.startsolid;
}

void copyName(char (&out)[32], const char* s)
{
    q_strlcpy(out, s ? s : "?", sizeof(out));
}

void start_f()
{
    recs.clear();
    recording = true;
    Con_Printf("agshot: recording\n");
}

void stop_f()
{
    recording = false;
    Con_Printf("agshot: stopped, %d shots\n", static_cast<int>(recs.size()));
}

void dump_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_agshot_dump <file.csv>\n");
        return;
    }
    za::String csv =
        "rig,weapon,wid,stance,range,drawn,turn,applies,shift,miss0,miss1,hit0,hit1,gap,vis0,vis1,"
        "pred_err,converged,turned,slip,visfix,missfix,hitfix\n";
    for (const Rec& r : recs)
    {
        csv += va("%s,%s,%d,%s,%.1f,%d,%.3f,%d,%.2f,%.2f,%.2f,%d,%d,%.2f,%.3f,%.3f,%.3f,%d,%d,%.3f,%.3f,%.2f,%d\n",
                  r.rig,
                  r.weapon,
                  r.wid,
                  stanceNames[r.stance],
                  r.range,
                  r.drawn ? 1 : 0,
                  r.turn,
                  r.applies ? 1 : 0,
                  r.shift,
                  r.miss[0],
                  r.miss[1],
                  r.hit[0] ? 1 : 0,
                  r.hit[1] ? 1 : 0,
                  r.gap,
                  r.vis[0],
                  r.vis[1],
                  r.predErr,
                  r.converged ? 1 : 0,
                  r.turnedActual ? 1 : 0,
                  r.slip,
                  r.visFix,
                  r.missFix,
                  r.hitFix ? 1 : 0);
    }
    const bool ok = files::writeText(Cmd_Argv(1), csv.toStringView());
    Con_Printf("agshot: %d shots written to %s%s\n", static_cast<int>(recs.size()), Cmd_Argv(1), ok ? "" : " (FAILED)");
}

void report_f()
{
    int    n = 0, drawn = 0, applies = 0, capped = 0, hit0 = 0, hit1 = 0;
    double turnSum = 0.0, shiftSum = 0.0, predMax = 0.0;
    for (const Rec& r : recs)
    {
        if (r.stance == Ragdoll)
        {
            continue;
        }
        n++;
        drawn += r.drawn ? 1 : 0;
        applies += r.applies ? 1 : 0;
        capped += r.drawn && r.turn >= 30.f ? 1 : 0;
        hit0 += r.hit[0] ? 1 : 0;
        hit1 += r.hit[1] ? 1 : 0;
        turnSum += r.applies ? r.turn : 0.f;
        shiftSum += r.applies ? r.shift : 0.f;
        predMax = za::max(predMax, static_cast<double>(r.predErr));
    }
    Con_Printf(
        "agshot report: shots %d drawn %d applies %d capped %d turn %.2f shift %.2f hit0 %d hit1 %d pred %.3f "
        "ragdoll %d\n",
        n,
        drawn,
        applies,
        capped,
        applies ? turnSum / applies : 0.0,
        applies ? shiftSum / applies : 0.0,
        hit0,
        hit1,
        predMax,
        static_cast<int>(recs.size()) - n);
}

} // namespace

namespace qvr::agshotmeasure
{

bool on()
{
    return recording;
}

void note(const Shot& s)
{
    if (!recording || !s.shooter || !s.prop || recs.size() >= maxRecs)
    {
        return;
    }
    Rec            r;
    edict_t* const shooter = s.shooter;
    edict_t* const enemy   = shooter->v.enemy ? PROG_TO_EDICT(shooter->v.enemy) : nullptr;
    const int      mi      = static_cast<int>(shooter->v.modelindex);
    copyName(r.rig, mi > 0 && mi < MAX_MODELS ? sv.model_precache[mi] : nullptr);
    copyName(r.weapon, PR_GetString(s.prop->v.netname));
    r.wid           = static_cast<int>(s.prop->v.weapon);
    r.converged     = s.converged;
    r.turnedActual  = s.turned;
    const int num   = NUM_FOR_EDICT(shooter);
    bool      moved = false;
    if (num > 0 && num < cl.num_entities)
    {
        const entity_t& ce = cl_entities[num];
        // (stepped in the last 0.25 s: a monster's steps come a think apart, 0.1 s; the client's move lerp keeps the last)
        moved = glm::length(geom::vec(ce.msg_origins[0]) - geom::vec(ce.msg_origins[1])) > 0.5f ||
                (glm::length(geom::vec(ce.currentorigin) - geom::vec(ce.previousorigin)) > 1.f &&
                 cl.time - ce.movelerpstart < 0.25);
    }
    r.stance = s.ragdoll ? Ragdoll : s.fallen ? Fallen : moved ? Moving : Standing;

    // the drawn turn as VR_AG_DrawnMuzzle reads it (weapondrawnpose 21 / 22), uncapped
    glm::vec3  turn{0.f}, off{0.f};
    const bool local   = sv.active && cls.state == ca_connected;
    r.drawn            = local && hitreact::drawnWeaponTurn(NUM_FOR_EDICT(s.prop), turn, off) &&
                         (glm::length(turn) > 0.f || glm::length(off) > 0.f);
    const float ang    = glm::length(turn);
    r.turn             = r.drawn ? ang : -1.f;
    r.applies          = r.drawn && !s.ragdoll && ang > 0.01f && ang < 30.f;
    const glm::vec3 po = geom::vec(s.prop->v.origin);
    const glm::vec3 m1 = r.applies ? po + off + rotate(s.m0 - po, turn) : s.m0;
    r.shift            = glm::length(m1 - s.m0);

    // both lines from the same moment: converged on the aim point from each muzzle by the fired line's own offset
    glm::vec3 o[2] = {s.m0, m1};
    glm::vec3 d[2] = {s.dirAI, r.applies ? glm::normalize(rotate(s.dirAI, turn)) : s.dirAI};
    if (s.converged)
    {
        const glm::vec2 fired = yawPitch(s.dir), toAt = yawPitch(s.at - s.m);
        const glm::vec2 err{geom::wrap180(fired.x - toAt.x), fired.y - toAt.y};
        for (int k = 0; k < 2; k++)
        {
            if (glm::length(s.at - o[k]) > 8.f)
            {
                d[k] = fromYawPitch(yawPitch(s.at - o[k]) + err);
            }
        }
    }
    const int active = s.turned ? 1 : 0;
    r.predErr        = za::max(degreesApart(d[active], s.dir), glm::length(o[active] - s.m) > 0.5f ? 99.f : 0.f);

    glm::vec3  fw{0.f}, dat{0.f}, dup{0.f};
    const bool hasFw = local && hitreact::drawnWeapon(NUM_FOR_EDICT(s.prop), dat, fw, dup);
    if (enemy)
    {
        const glm::vec3 lo = geom::vec(enemy->v.absmin), hi = geom::vec(enemy->v.absmax), c = (lo + hi) * 0.5f;
        r.range = glm::length(c - s.m0);
        glm::vec3 p[2];
        for (int k = 0; k < 2; k++)
        {
            const float t = za::max(0.f, glm::dot(c - o[k], d[k]));
            p[k]          = o[k] + d[k] * t;
            r.miss[k]     = glm::length(c - p[k]);
            r.hit[k]      = reaches(shooter, o[k], d[k], lo, hi);
        }
        r.gap = glm::length(p[0] - p[1]);
    }
    for (int k = 0; k < 2; k++)
    {
        r.vis[k] = hasFw ? degreesApart(d[k], fw) : -1.f;
    }
    // the fired line as VR_AG_SetHand's QC meant it: its yaw error its own (the C++ takes the pitch error's for it,
    // VR_Wrap180(e_y) became e.x at the source switch): the same muzzle, the aim error as aimed (dirAI less straight)
    if (s.converged && glm::length(s.straight) > 0.f)
    {
        const glm::vec2 e0 = yawPitch(s.dirAI), e1 = yawPitch(s.straight);
        const glm::vec2 err{geom::wrap180(e0.x - e1.x), e0.y - e1.y};
        const glm::vec3 fix = fromYawPitch(yawPitch(s.at - s.m) + err);
        r.slip              = degreesApart(fix, s.dir);
        r.visFix            = hasFw ? degreesApart(fix, fw) : -1.f;
        if (enemy)
        {
            const glm::vec3 lo = geom::vec(enemy->v.absmin), hi = geom::vec(enemy->v.absmax), c = (lo + hi) * 0.5f;
            r.missFix = glm::length(c - (s.m + fix * za::max(0.f, glm::dot(c - s.m, fix))));
            r.hitFix  = reaches(shooter, s.m, fix, lo, hi);
        }
    }
    recs.pushBack(r);
}

void registerCommands()
{
    Cmd_AddCommand("vr_agshot_start", start_f);
    Cmd_AddCommand("vr_agshot_stop", stop_f);
    Cmd_AddCommand("vr_agshot_dump", dump_f);
    Cmd_AddCommand("vr_agshot_report", report_f);
}

} // namespace qvr::agshotmeasure
