#include "vr_rigstudio_scene.hpp"
#include "vr_limits.hpp"
#include "vr_rigstudio.hpp"
#include "vr_progs.hpp"
#include "vr_rigstudio_hosted.hpp"
#include "vr_attach.hpp"
#include "vr_box3d.hpp"
#include "vr_api_progs.h"
#include "vr_worldtext.hpp"
#include "vr_geom.hpp"
#include "vr_weapons.hpp"
#include "console.h"
#include "world.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"


#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>


using namespace qvr;
// The subject's bayonet (Subject > Bayonet, the Dazzle Studio's tick moved here; dazzlerig): on its one gun when asked
// and one fits it (weapons.txt att1_ok, as QC VR_AGR_MaybeBayonet's), taken off when asked off (a spawn's chance
// bayonet too), else as it spawned. Kept each frame after the weapon is made.

void qvr::rigstudio::keepBayonet(edict_t* subject, int mode)
{
    const progs::FieldOffsets& f = progs::fields();
    if (mode == 0 || f.vr_ag_prop < 0 || f.weaponinst < 0 || f.wi_attach < 0)
    {
        return;
    }
    edict_t*   p   = PROG_TO_EDICT(progs::fieldInt(subject, f.vr_ag_prop));
    const bool two = f.vr_ag_prop2 >= 0 && progs::fieldInt(subject, f.vr_ag_prop2) != 0;
    if (!progs::fieldInt(subject, f.vr_ag_prop) || p == sv.qcvm.edicts || two || !progs::fieldInt(p, f.weaponinst))
    {
        return;
    }
    edict_t*   rec  = PROG_TO_EDICT(progs::fieldInt(p, f.weaponinst));
    const bool fits = attach::mount(weapons::slotForName(PR_GetString(p->v.model)), attach::Bayonet).fits;
    float&     on   = progs::fieldFloat(rec, f.wi_attach);
    if (mode == 1 && fits)
    {
        on = static_cast<float>(attach::Bayonet);
    }
    else if (mode == 2 && on == static_cast<float>(attach::Bayonet))
    {
        on = 0.f;
    }
}


namespace qvr::rigstudio::scene
{
namespace
{
using geom::deg;
constexpr float dazzleLivePeriod = 3.f;   // s: the Dazzle Shield's Live rise and fall (the Dazzle Studio's)
constexpr float stageAhead       = 160.f; // units: the subject this far ahead of the start

[[nodiscard]] edict_t* subjectEdict(int subject)
{
    if (subject <= 0 || subject >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(subject);
    return e->free ? nullptr : e;
}

[[nodiscard]] glm::vec3 stageEye(const glm::vec3& stage, float yaw)
{
    const float     y = (yaw + stageCamYaw) * deg, p = stageCamPitch * deg;
    const glm::vec3 fwd{za::cos(p) * za::cos(y), za::cos(p) * za::sin(y), -za::sin(p)};
    return stage + glm::vec3{0.f, 0.f, stageCamUp} - fwd * stageCamDist;
}

[[nodiscard]] trace_t traceLine(const glm::vec3& a, const glm::vec3& b, edict_t* pass)
{
    vec3_t from{a.x, a.y, a.z}, to{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(from, zero, zero, to, MOVE_NOMONSTERS, pass);
}

// Whether a world text (a map's banner: vrtesthall's welcome boards stand between the start and the old stage) shows
// over the subject from the default camera: a text within textNear of the subject, any of it (1.5 times its half
// diagonal round its anchor: centred across, its first line's middle the anchor) within subjectConeDeg of the camera's
// line to the subject (all of a subject from the grunt to the death knight, its weapons, the Pickup's pelvis, at the
// camera's 90 units), not behind the camera nor behind a wall. (Farther boards are the room's back, small and behind.)
constexpr float    subjectConeDeg = 32.f, textNear = 320.f;
[[nodiscard]] bool textOverStage(const glm::vec3& eye, const glm::vec3& focus, edict_t* pass, glm::vec3* over = nullptr)
{
    const glm::vec3 line = glm::normalize(focus - eye);
    for (const worldtext::WorldText& t : worldtext::serverTextList())
    {
        if (t.text.empty() || glm::length(t.pos - focus) > textNear)
        {
            continue;
        }
        const glm::vec2 half = worldtext::halfSize(t);
        const float     r    = glm::length(half) * 1.5f;
        const glm::vec3 v    = t.pos - eye;
        const float     d    = glm::length(v);
        if (over)
        {
            *over = t.pos; // (the last one looked at: the one over it when true)
        }
        // (all of it behind the camera: its nearest corner's depth along the line, its board across (its yaw's right)
        // and down, each half 1.5 times over, as r)
        const float yaw   = t.angles[1] * deg;
        const float reach = 1.5f * (half.x * za::abs(za::sin(yaw) * line.x - za::cos(yaw) * line.y) +
                                    2.f * half.y * za::abs(line.z));
        if (glm::dot(v, line) + reach < 0.f)
        {
            continue;
        }
        const float off  = za::acos(za::clamp(glm::dot(v / d, line), -1.f, 1.f)) / deg;
        const float size = d <= r ? 90.f : za::asin(r / d) / deg; // (the camera in it: any way)
        if (off - size >= subjectConeDeg)
        {
            continue;
        }
        const trace_t tr = traceLine(eye, t.pos, pass);
        if (tr.fraction * d < d - 16.f)
        {
            continue; // (a wall between: not seen)
        }
        return true;
    }
    return false;
}

// Whether a box of the large hull's size (64 x 64 x 88: 32 units round) at `at` (its origin 24 over its feet) is free.
[[nodiscard]] bool roomAt(const glm::vec3& at, edict_t* p)
{
    vec3_t o{at.x, at.y, at.z}, mins{-32.f, -32.f, -24.f}, maxs{32.f, 32.f, 64.f};
    return SV_PointContents(o) == CONTENTS_EMPTY && !SV_Move(o, mins, maxs, o, MOVE_NOMONSTERS, p).startsolid;
}

// Stage `cand` (the height of `base`, the first stage's point before its floor), its floor found: 0 when it fits
// (reached from `base` without a wall, its floor within 24 units of `floorZ` and dry, room round the subject and round
// the default camera's eye (32 units: no wall filling the view), the eye seeing it, and no world text over it), else
// why not (1 a wall on the way, 2 its floor, 3 no room for the subject, 4 none for the camera, 5 a world text).
[[nodiscard]] int stageFits(const glm::vec3& base, const glm::vec3& cand, float floorZ, float yaw, edict_t* p, glm::vec3& out)
{
    if (traceLine(base, cand, p).fraction < 1.f)
    {
        return 1;
    }
    const trace_t down = traceLine(cand, cand - glm::vec3{0.f, 0.f, 256.f}, p);
    if (down.fraction >= 1.f || za::abs(down.endpos[2] - floorZ) > 24.f)
    {
        return 2;
    }
    const glm::vec3 stage{cand.x, cand.y, down.endpos[2]};
    if (!roomAt(stage + glm::vec3{0.f, 0.f, 25.f}, p))
    {
        return 3;
    }
    const glm::vec3 focus = stage + glm::vec3{0.f, 0.f, stageCamUp}, eye = stageEye(stage, yaw);
    if (!roomAt(eye, p) || traceLine(focus, eye, p).fraction < 1.f)
    {
        return 4;
    }
    if (textOverStage(eye, focus, p))
    {
        return 5;
    }
    out = stage;
    return 0;
}


} // namespace
// Exercise large subject IDs without handing the editor a VM or an edict.
void crowdForTest(int upTo)
{
    const auto usage = limits::serverUsage();
    if (!usage.active || upTo <= 0 || upTo >= usage.maxEdicts - 64)
        return;
    const progs::ServerVm vm;
    while (NUM_FOR_EDICT(ED_Alloc()) < upTo)
    {
    }
}

bool valid(int subject)
{
    if (!sv.active)
        return false;
    const progs::ServerVm vm;
    return subjectEdict(subject) != nullptr;
}
bool protect(int seat, bool enable)
{
    const progs::ServerVm vm;
    auto*                 p = progs::loopbackPlayer(seat);
    if (!p)
        return false;
    const int flags = static_cast<int>(p->v.flags);
    const int bits  = FL_GODMODE | FL_NOTARGET;
    p->v.flags      = static_cast<float>(enable ? flags | bits : flags & ~bits);
    return true;
}
bool previewPoint(int seat, glm::vec3& at, float& facing)
{
    const progs::ServerVm vm;
    auto*                 p = progs::loopbackPlayer(seat);
    if (!p)
        return false;
    const float yaw = p->v.angles[1];
    at              = geom::vec(p->v.origin) + glm::vec3{za::cos(yaw * deg) * 70.f, za::sin(yaw * deg) * 70.f, 24.f};
    facing          = yaw + 180.f;
    return true;
}

bool findStage(int seat, Stage& st)
{
    const progs::ServerVm vm;
    auto*                 p = progs::loopbackPlayer(seat);
    if (!p)
        return false;
    st.home             = geom::vec(p->v.origin);
    const float     yaw = p->v.angles[1];
    const glm::vec3 fwd{za::cos(yaw * deg), za::sin(yaw * deg), 0.f};
    vec3_t          start{st.home.x, st.home.y, st.home.z}, zero{0.f, 0.f, 0.f};
    const glm::vec3 ahead = st.home + fwd * stageAhead;
    vec3_t          end{ahead.x, ahead.y, ahead.z};
    trace_t         tr = SV_Move(start, zero, zero, end, MOVE_NOMONSTERS, p);
    const glm::vec3 at = tr.fraction < 1.f ? st.home + fwd * za::max(stageAhead * tr.fraction - 40.f, 48.f) : ahead;
    vec3_t          from{at.x, at.y, at.z}, down{at.x, at.y, at.z - 256.f};
    tr                   = SV_Move(from, zero, zero, down, MOVE_NOMONSTERS, p);
    st.stage             = glm::vec3{at.x, at.y, tr.fraction < 1.f ? tr.endpos[2] : at.z + p->v.mins[2]};
    const glm::vec3 eye0 = stageEye(st.stage, yaw);
    glm::vec3       over{0.f};
    if (textOverStage(eye0, st.stage + glm::vec3{0.f, 0.f, stageCamUp}, p, &over))
    {
        Con_Printf("rigstudio: the world text at %.0f %.0f %.0f shows over the stage at %.0f %.0f %.0f\n",
                   over.x,
                   over.y,
                   over.z,
                   st.stage.x,
                   st.stage.y,
                   st.stage.z);
        const glm::vec3 left{-fwd.y, fwd.x, 0.f};
        float           best  = 1e30f;
        glm::vec3       found = st.stage;
        int             bestF = 0, bestS = 0;
        for (int f = -2; f <= 6; f++)
        {
            for (int s = -6; s <= 6; s++)
            {
                // (forward, past what stands before it, before back towards the start, before the sides)
                const float cost = static_cast<float>((f < 0 ? 4 : 1) * f * f + s * s);
                glm::vec3   stage;
                if (!(f || s) || cost >= best)
                {
                    continue;
                }
                const int why = stageFits(at,
                                          at + (fwd * static_cast<float>(f) + left * static_cast<float>(s)) * 48.f,
                                          st.stage.z,
                                          yaw,
                                          p,
                                          stage);
                Con_DPrintf("rigstudio: stage %d forward %d left: %s\n",
                            f * 48,
                            s * 48,
                            why == 0   ? "fits"
                            : why == 1 ? "a wall on the way"
                            : why == 2 ? "its floor"
                            : why == 3 ? "no room"
                            : why == 4 ? "no room for the camera"
                                       : "a world text");
                if (why == 0)
                {
                    best  = cost;
                    found = stage;
                    bestF = f * 48;
                    bestS = s * 48;
                }
            }
        }
        Con_Printf("rigstudio: %s\n",
                   best < 1e30f ? va("the stage moved %d forward, %d left, clear of the world texts: %.0f %.0f %.0f",
                                     bestF,
                                     bestS,
                                     found.x,
                                     found.y,
                                     found.z)
                                : "no place near clear of the world texts: the stage kept");
        st.stage = found;
    }
    st.stageYaw = yaw + 180.f;


    return true;
}
int spawn(int seat, const char* name, bool armed, int weapon, int weapon2, const glm::vec3& at, const glm::vec3& angles)
{
    if (!progs::loopbackPlayer(seat))
        return 0;
    const progs::ServerVm  vm;
    const progs::ToolSpawn plain; // (monster_army the plain rigged grunt: the armed ones are monster_vr_*)
    edict_t*               e = armed ? box3d::spawnClass(name,
                                                         at,
                                                         angles,
                                                         nullptr,
                                                         "weapon",
                                                         static_cast<float>(weapon),
                                                         false,
                                                         0.f,
                                                         "weapon2",
                                                         static_cast<float>(weapon2))
                                     : box3d::spawnClass(name, at, angles);


    if (!e)
        return 0;
    e->v.takedamage = 0.f;
    return NUM_FOR_EDICT(e);
}
void hold(int subject, float yaw, bool armed, const glm::vec3& aim, bool on, bool dazzle, bool live, int bayonet)
{
    const progs::ServerVm vm;
    auto*                 e = subjectEdict(subject);
    if (!e)
        return;
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    e->v.angles[1]                                         = yaw;
    if (!armed)
    {
        e->v.nextthink = static_cast<float>(sv.qcvm.time) + 1.f; // (its own think never comes)
        e->v.movetype  = MOVETYPE_NONE;
        VR_EdictIndex_Thinks(e); // (SV_Physics's awake edicts)
    }
    e->v.takedamage = 0.f;
    progs::setFieldVec(e, progs::fields().vr_rs_aim, aim);
    progs::setFieldFloat(e, progs::fields().vr_rs_aimon, on ? 1.f : 0.f);
    // The Dazzle Shield picked (the Pose Studio Data window or the Pose Keys tool): the subject held shielding its eyes
    // (QC's .vr_ag_dazzle_hold: at full, or Live: rising and falling, over and over); else not
    float hold = 0.f;
    if (dazzle)
    {
        hold = 1.f;
        if (live)
        {
            const double t  = sv.qcvm.time / static_cast<double>(dazzleLivePeriod);
            const float  ph = static_cast<float>(t - static_cast<double>(static_cast<long long>(t)));
            hold            = za::max(0.001f, 1.f - za::abs(2.f * ph - 1.f));
        }
    }
    if (progs::fields().vr_ag_dazzle_hold >= 0)
    {
        progs::setFieldFloat(e, progs::fields().vr_ag_dazzle_hold, hold);
    }
    rigstudio::keepBayonet(e, bayonet);
}


bool angle(int prop, const glm::vec3& at, float& error)
{
    if (sv.active && prop > 0 && prop < sv.qcvm.num_edicts)
    {
        const progs::ServerVm vm;
        const edict_t*        p = EDICT_NUM(prop);
        if (!p->free)
        {
            const float     pp = p->v.angles[0] * deg, py = p->v.angles[1] * deg; // (a model's pitch: up)
            const glm::vec3 fwd{za::cos(pp) * za::cos(py), za::cos(pp) * za::sin(py), za::sin(pp)};
            const glm::vec3 want = glm::normalize(at - geom::vec(p->v.origin));
            error                = za::acos(za::clamp(glm::dot(fwd, want), -1.f, 1.f)) / deg;
            return true;
        }
    }


    return false;
}
[[nodiscard]] Census census(int subject)
{
    Census                c;
    const progs::ServerVm vm;
    const int             instOfs   = progs::fields().weaponinst;
    const int             wearerOfs = progs::fields().vr_wp_wearer;
    const edict_t*        subj      = subjectEdict(subject);
    const int             sp        = subj ? EDICT_TO_PROG(subj) : -1;
    for (int i = 1; i < sv.qcvm.num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free)
        {
            continue;
        }
        c.used++;
        const char* cn     = PR_GetString(e->v.classname);
        const bool  weapon = !ZA_STRCMP(cn, "vr_ag_weapon"), tank = !ZA_STRCMP(cn, "vr_fueltank_worn");
        c.monsters += (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        c.weapons += weapon;
        c.records += !ZA_STRCMP(cn, "weapon_inst");
        c.tanks += tank;
        if (sp < 0 || e == subj)
        {
            continue;
        }
        const edict_t* o    = PROG_TO_EDICT(e->v.owner);
        const bool     mine = e->v.owner == sp || (e->v.owner != 0 && o->v.owner == sp && o != subj) ||
                              progs::fieldInt(e, wearerOfs) == sp; // (a worn pack or lift zone: tied by .vr_wp_wearer)
        c.owned += mine;
        c.mineW += mine && weapon;
        c.mineT += mine && tank;
        c.mineR += mine && weapon && instOfs >= 0 && progs::fieldInt(e, instOfs) != 0;
    }
    return c;
}

} // namespace qvr::rigstudio::scene

namespace qvr::rigstudio
{
bool readStrikeTiming(int subject, float (&times)[4])
{
    auto* e = progs::edictAt(subject);
    if (!e)
        return false;
    const auto  tm  = progs::fieldVec(e, progs::fields().vr_rs_times);
    const float rec = progs::fieldFloatOr(e, progs::fields().vr_rs_trec, 0.f);
    if (tm.x + tm.y + tm.z + rec <= 0.f)
        return false;
    times[0] = tm.x;
    times[1] = tm.y;
    times[2] = tm.z;
    times[3] = rec;
    return true;
}
void readSubjectPlacement(int subject, glm::vec3& origin, float& yaw)
{
    if (const auto* e = progs::edictAt(subject))
    {
        origin = geom::vec(e->v.origin);
        yaw    = e->v.angles[1] * 3.14159265f / 180.f;
    }
}
} // namespace qvr::rigstudio
