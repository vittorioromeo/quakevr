#include "vr_foegrab.hpp"
#include "gl_model.h"
#include "vr_motion_capture.hpp"
#include "vr_motion.hpp"
#include "vr_progs.hpp"
#include "vr_geom.hpp"
#include "common.h"
#include "host.h"
#include "console.h"
#include "strl_fn.h"
#include <glm/geometric.hpp>
namespace qvr::motion
{
// A prop (not a weapon) carried in the hand (the player's mainhand_held / offhand_held): "model (classname)", else "".
[[nodiscard]] za::String heldProp(int seat, int hand)
{
    // (No server, or one loading a map (sv.active false over SV_SpawnServer), or its player not in yet: nothing.)
    if (!sv.active || !sv.qcvm.progs || !sv.qcvm.edicts || sv.qcvm.edict_size <= 0 || sv.qcvm.num_edicts < 2)
    {
        return {};
    }
    // A take also ends from a console command (vr_motion_stop) or the host frame's end, where no VM (or the
    // client's) is current: read the server's.
    const progs::ServerVm vm;
    za::String            out;
    const int             ofs    = progs::handFields(hand == HAND_MAIN).held;
    edict_t* const        player = progs::loopbackPlayer(seat);
    const int             num    = ofs >= 0 && player && !player->free ? progs::fieldInt(player, ofs) : 0;
    // (An edict reference in range and on an edict's start; one freed since is skipped below.)
    if (num > 0 && num % qcvm->edict_size == 0 && num / qcvm->edict_size < qcvm->num_edicts)
    {
        edict_t*  ent   = PROG_TO_EDICT(num);
        const int index = static_cast<int>(ent->v.modelindex);
        if (!ent->free && index > 0 && index < MAX_MODELS && sv.models[index])
        {
            out = va("%s (%s)", sv.models[index]->name, PR_GetString(ent->v.classname));
        }
    }
    return out;
}

namespace
{
// seat-shared: the motion recorder's, a tool of the headset (one headset, one recording at a time)
ServerSample* sampling = nullptr; // the sample VR_Motion_Sample is filling
// The nearest live monster to `from` (FL_MONSTER, the training dummy too), or null.
[[nodiscard]] edict_t* nearestMonster(const glm::vec3& from)
{
    return progs::nearestBy(1,
                            4096.f,
                            [&](const edict_t* e)
    {
        if (!(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f || static_cast<int>(e->v.solid) == SOLID_NOT)
        {
            return 4096.f;
        }
        const glm::vec3 mid{e->v.origin[0] + (e->v.mins[0] + e->v.maxs[0]) * 0.5f,
                            e->v.origin[1] + (e->v.mins[1] + e->v.maxs[1]) * 0.5f,
                            e->v.origin[2] + (e->v.mins[2] + e->v.maxs[2]) * 0.5f};
        return glm::distance(mid, from);
    });
}
constexpr float entityRadius = 1024.f; // within this many units of the player (about 31 m at vr_world_scale 1.25)
constexpr int   entityMost   = 32;     // at most so many a snapshot (the nearest)
void            copyName(char* out, za::SizeT size, const char* s)
{
    q_strlcpy(out, s ? s : "", size);
}

// The server's entities near the player, every entityStep (the server frame's end; its VM current).
void sampleEntities(edict_t* player, SnapshotSink emit)
{
    const glm::vec3 from{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const auto&     f        = progs::fields();
    const int       heldMain = f.mainhand_held >= 0 ? progs::fieldInt(player, f.mainhand_held) : 0;
    const int       heldOff  = f.offhand_held >= 0 ? progs::fieldInt(player, f.offhand_held) : 0;

    // The nearest monsters (alive or not), the held things, and the player.
    za::InPlaceVector<za::Pair<float, int>, entityMost> closeBy;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free)
        {
            continue;
        }
        const int  prog    = EDICT_TO_PROG(e);
        const bool monster = (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        const bool held    = prog == heldMain || prog == heldOff;
        if (!monster && !held && e != player)
        {
            continue;
        }
        const float d = e == player || held ? 0.f : glm::distance(from, geom::vec(e->v.origin));
        if (d > entityRadius)
        {
            continue;
        }
        if (closeBy.size() == entityMost)
        {
            za::SizeT worst = 0;
            for (za::SizeT k = 1; k < closeBy.size(); k++)
            {
                worst = closeBy[k].first > closeBy[worst].first ? k : worst;
            }
            if (closeBy[worst].first <= d)
            {
                continue;
            }
            closeBy[worst] = {d, i};
            continue;
        }
        closeBy.pushBack({d, i});
    }
    for (const auto& [d, i] : closeBy)
    {
        edict_t*   e = EDICT_NUM(i);
        EntitySnap s;
        s.realtime = realtime;
        s.svTime   = qcvm->time;
        s.ent      = i;
        copyName(s.classname, sizeof(s.classname), PR_GetString(e->v.classname));
        const int think = static_cast<int>(e->v.think);
        copyName(s.think,
                 sizeof(s.think),
                 think > 0 && think < qcvm->progs->numfunctions ? PR_GetString(qcvm->functions[think].s_name) : "");
        const int model = static_cast<int>(e->v.modelindex);
        copyName(s.model, sizeof(s.model), model > 0 && model < MAX_MODELS && sv.models[model] ? sv.models[model]->name : "");
        s.origin    = {e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        s.angles    = {e->v.angles[0], e->v.angles[1], e->v.angles[2]};
        s.velocity  = {e->v.velocity[0], e->v.velocity[1], e->v.velocity[2]};
        s.health    = e->v.health;
        s.frame     = static_cast<int>(e->v.frame);
        s.flags     = static_cast<int>(e->v.flags);
        s.enemy     = e->v.enemy ? NUM_FOR_EDICT(PROG_TO_EDICT(e->v.enemy)) : 0;
        s.knockdown = progs::fieldFloatOr(e, f.vr_knockdown, 0.f);
        s.corpse    = progs::fieldFloatOr(e, f.vr_corpse, 0.f);
        s.held      = foegrab::holds(player, e) ? 1.f : 0.f;
        s.armour    = e == player ? e->v.armorvalue : 0.f;
        s.extra     = e == player ? e->v.currentammo : progs::fieldFloatOr(e, f.vr_ag_wid, 0.f);
        emit(s);
    }
}

} // namespace
bool capture(int seat, bool qcWanted, bool entities, ServerSample& s, SnapshotSink emit)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!player || !progs::bindings().isVrProgs)
        return false;
    s.time     = qcvm->time;
    s.player   = true;
    s.origin   = {player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    s.velocity = {player->v.velocity[0], player->v.velocity[1], player->v.velocity[2]};
    s.onGround = (static_cast<int>(player->v.flags) & FL_ONGROUND) != 0;

    edict_t* target = nearestMonster(s.origin);
    if (const int ent = playbackTarget(); ent > 0 && ent < qcvm->num_edicts && !EDICT_NUM(ent)->free)
        target = EDICT_NUM(ent);
    if (target)
    {
        s.monster       = true;
        s.monEnt        = NUM_FOR_EDICT(target);
        s.monClass      = progs::targetClass(target); // ("vr_dummy": the training dummy, whatever its enemy)
        s.monOrigin     = {target->v.origin[0], target->v.origin[1], target->v.origin[2]};
        s.monMins       = {target->v.mins[0], target->v.mins[1], target->v.mins[2]};
        s.monMaxs       = {target->v.maxs[0], target->v.maxs[1], target->v.maxs[2]};
        s.monAngles     = {target->v.angles[0], target->v.angles[1], target->v.angles[2]};
        s.monTargetname = PR_GetString(target->v.targetname);
        s.monHealth     = target->v.health;
    }

    // (The instant replay alone: no QC sample, the striking points and parry state only the evaluation reads.)
    if (const func_t fn = progs::bindings().Motion_Sample; fn && qcWanted)
    {
        sampling                = &s;
        s.qc                    = true;
        pr_global_struct->time  = qcvm->time;
        pr_global_struct->self  = EDICT_TO_PROG(player);
        pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
        G_INT(OFS_PARM0)        = target ? EDICT_TO_PROG(target) : 0; // (world)
        PR_ExecuteProgram(fn);
        sampling = nullptr;
    }

    if (entities)
        sampleEntities(player, emit);
    return true;
}
void qcEvent(const char* kind, const char* sub, int hand, float value, const float* at, edict_t* targ, const char* detail)
{
    if (!wantsEvents())
    {
        return;
    }
    Event e;
    e.kind  = kind ? kind : "";
    e.sub   = sub ? sub : "";
    e.hand  = hand;
    e.value = value;
    e.hasAt = at && (at[0] != 0.f || at[1] != 0.f || at[2] != 0.f);
    if (e.hasAt)
    {
        e.at = {at[0], at[1], at[2]};
    }
    e.target = targ && NUM_FOR_EDICT(targ) != 0 ? PR_GetString(targ->v.classname) : "";
    e.detail = detail ? detail : "";
    recordEvent(ZA_MOVE(e));
}

void qcPoint(int hand, const float* at, const char* name)
{
    if (sampling && (hand == HAND_OFF || hand == HAND_MAIN))
    {
        if (sampling->points[hand].size() == ServerSample::maxPoints)
        {
            Con_Warning("VR_Motion_Sample: more than %d points for hand %d (ServerSample::maxPoints): \"%s\" left out\n",
                        static_cast<int>(ServerSample::maxPoints),
                        hand,
                        name ? name : "");
            return;
        }
        sampling->points[hand].pushBack({{at[0], at[1], at[2]}, name ? name : ""});
    }
}

void qcValue(const char* key, const float* value)
{
    if (sampling && key)
    {
        if (sampling->values.size() == ServerSample::maxValues)
        {
            Con_Warning("VR_Motion_Sample: more than %d values (ServerSample::maxValues): \"%s\" left out\n",
                        static_cast<int>(ServerSample::maxValues),
                        key);
            return;
        }
        sampling->values.emplaceBack(key, geom::vec(value));
    }
}
extern const Recorder serverRecorder{heldProp, capture};
} // namespace qvr::motion
