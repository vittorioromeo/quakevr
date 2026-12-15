#include "vr_seat_observations.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_agarmor_plate.hpp"
// vr_agarmor.cpp -- armour for the armed humanoids, P0: shells made from the monster's own mesh, drawn on its authored
// rig (vr_agarmor.hpp has the method; archive/ROUND22.md, "Armour for armed humanoids, P0").
//
// The self-check (vr_agarmor_check) is vr_agarmor_check.cpp; what the two share is vr_agarmor_internal.hpp.

#include "q_types.h"
#include "client_seat.h"
#include "vr_testkit.hpp"
#include "vr_agarmor.hpp"
#include "vr_agarmor_internal.hpp"

#include "cvar.h"
#include "vr_avatar.hpp"
#include "vr_view.hpp"
#include "vr_backend.hpp"
#include "vr_beastarmour.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_worn.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "vr_drawnpose.hpp"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "protocol.h"
#include "cmd.h"
#include "pr_comp.h"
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
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_alloccount.h"
#include "vr_held.hpp"
#include "vr_humlook.hpp"
#include "vr_protocol.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include "vr_seat.hpp"
#include "vr_rigpose.hpp"
#include "vr_geom_closest.hpp"
#include "tunables/vr_tunables_elite.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_h.hpp"

#include "vr_lines.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_render.h"

#include <glm/common.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>

#include <stdlib.h>

namespace qvr::agarmor
{

using namespace detail;

namespace
{

using geom::pi;
constexpr int         maxWorn       = 128; // armour entities a frame (up to three a body: P2's wear)
constexpr int         maxNamed      = 256; // vr_agarmor_set's entities
constexpr const char* armorSuffix   = "#armor";
constexpr const char* rigSuffix     = "#rig2";
constexpr const char* skinModelName = "progs/vragarmor.mdl";

// ---- Who wears what ----
struct Named
{
    int num{0}, type{0}, pieces{0};
};
za::Vector<Named> named; // vr_agarmor_set


// The Armour Studio's subject (studioView): its entity, its body's alpha, the pieces outlined (a mask) and whether their sleeves.
StudioView studio;

// The joints' leather drawn this frame: an entity per armoured body (relink), its bones made when first asked (bonePoses).
constexpr int         maxBridges   = 64;
constexpr const char* bridgeSuffix = "#bridge";

// armfloat2: each seat's (seat::Part::GruntArmour): the plate and joints' leather entities its relink added to its
// client's visible entities, drawn in its pass. Every seat reads the server and relinks before any seat is drawn: one
// set for all made seat 1's pass draw seat 2's entities (and, past seat 2's count, plates with no bones: the suit
// standing in its rest pose where the body's entity is, the body lying dismembered; his splitscreen round's item 1).
struct AgArmourSeat
{
    za::Vector<za::U64> served;
    int                 numServed{};
    entity_t            worn[maxWorn];
    int                 wornSource[maxWorn]{}, wornPieces[maxWorn]{}, wornSlots[maxWorn]{};
    int                 wornShell[maxWorn]{}; // (shells' index: a shell made meanwhile moves them)
    int                 numWorn = 0;
    float               wornBones[maxWorn][maxSlots * 12]{};
    entity_t            bridgeEnts[maxBridges];
    int                 bridgeSource[maxBridges]{}, bridgeShell[maxBridges]{}, bridgePieces[maxBridges]{};
    bool                bridgeMade[maxBridges]{};
    int                 numBridges = 0;
    float               bridgeBonesOf[maxBridges][bridgeMostVerts * 12]{};
    // questopt5-10: each entity's pose serial (bonePoses) and what it was given for: its matrices are made from these
    struct PoseKey
    {
        za::U32 source{0}; // the source's pose serial (0: none, no serial)
        int     pieces{0}, shell{-1}, slots{0};
        za::U32 shells{0}; // shellRevision() then
        za::U32 serial{0};
        za::U32 made{0}; // the serial the slot's matrices (wornBones, bridgeBonesOf) were last made for (0: none)
    };
    PoseKey wornKey[maxWorn]{}, bridgeKey[maxBridges]{};
};
// The serial of matrices made from a source of serial `source` by shell `shell` (`slots` of it) for `pieces`: the one
// given before while those hold, else a new one (VR_NewPoseSerial). 0: the source has none.
[[nodiscard]] za::U32 keyedPoseSerial(AgArmourSeat::PoseKey& key, za::U32 source, int pieces, int shell, int slots)
{
    if (!source)
    {
        return 0;
    }
    const auto revision = shellRevision();
    if (key.source != source || key.pieces != pieces || key.shell != shell || key.slots != slots ||
        key.shells != revision || !key.serial)
    {
        key = {source, pieces, shell, slots, revision, VR_NewPoseSerial(), key.made};
    }
    return key.serial;
}
// The serial of armour entity k's matrices (its source's, entity `num`): keyedPoseSerial's
[[nodiscard]] za::U32 armourPoseSerial(AgArmourSeat::PoseKey& key, int num, int pieces, int shell, int slots)
{
    za::U32 source = 0;
    (void)VR_AliasBonePosesSerial(&cl_entities[num], nullptr, &source);
    return keyedPoseSerial(key, source, pieces, shell, slots);
}
[[nodiscard]] AgArmourSeat& armourSeat()
{
    return seat::part<AgArmourSeat>(seat::current(), seat::Part::GruntArmour);
}
// Seat `i`'s, if its relink ever ran (none made for a seat that never played).
[[nodiscard]] AgArmourSeat* armourSeatIfMade(int i)
{
    const za::UniquePtr<seat::PartBase>& slot = seat::at(i).parts[static_cast<int>(seat::Part::GruntArmour)];
    return slot ? &static_cast<seat::PartOf<AgArmourSeat>&>(*slot).value : nullptr;
}
// The seat whose relink made plate entity `e` (its set in `out`, its slot in `k`), else -1; `bridge` the joints' leather.
[[nodiscard]] int ownerOf(const entity_t* e, bool bridge, AgArmourSeat*& out, int& k)
{
    for (int i = 0; e && i < seat::maxSeats; i++)
    {
        AgArmourSeat*   as    = armourSeatIfMade(i);
        const entity_t* first = as ? (bridge ? &as->bridgeEnts[0] : &as->worn[0]) : nullptr;
        if (as && e >= first && e < first + (bridge ? maxBridges : maxWorn))
        {
            out = as;
            k   = static_cast<int>(e - first);
            return i;
        }
    }
    return -1;
}
int strays[MAX_SPLITSEATS]{}; // seat-shared: a test's tally (strayDraws), one a seat

// splitsync: what each seat's last relink drew (its wearers and their pieces, all wear levels together; the
// splitscreen test's report: vr_seat_sync_test, drawnPieces).
struct SeatDrawn
{
    int  frame = -1;
    int  count = 0;
    int  num[maxWorn]{};
    int  pieces[maxWorn]{};
    char model[maxWorn][MAX_QPATH]{}; // (the wearer's model as drawn: a dead body's its ragdoll's)
    bool ragdoll[maxWorn]{};          // (armfloat: the wearer has a ragdoll published, drawn with it)
    bool ragPosed[maxWorn]{};         // (... and the plates' bones are its ragdoll's: ragdoll::bonePoses)
};
SeatDrawn seatDrawn[MAX_SPLITSEATS]; // seat-shared: a test report, one a seat (each seat's relink writes its own)

struct Kind
{
    const qmodel_t* skinned{nullptr};
    char            name[MAX_QPATH]{};
    qmodel_t*       armor{nullptr};
    char armorName[MAX_QPATH]{}; // (what `armor` was loaded as: its slot may be emptied and given to another model since)
    qmodel_t* bridge{nullptr}; // its joints' leather ("<model>#bridge", asked for when first drawn; vr_agarmor_bridge.cpp)
    char bridgeName[MAX_QPATH]{};
    bool bridgeAsked{false};
};
za::Vector<Kind> kinds;

// (the player's body's: vr_view_body.cpp's entity, made once a frame)
float playerBridgeBones[bridgeMostVerts * 12]{};
int   playerBridgeFrame = -1, playerBridgePieces = -1;
float bridgeKey[6]{}; // (vr_agarmor_folds, _fold_depth, _details, _emblem, _hero, _clean as the shells were made with)
bool  bridgeKeyed = false; // (bridgeKey set: the first shells made)

// Whether a kind's armour is still the model it found: a campaign switch (Mod_ResetAll) empties the slots of the models
// it does not keep, the "#armor" ones among them, and gives them to the next models loaded (a body it keeps finds its
// kind again: the plates drawn as a gib, a fish, a door).
[[nodiscard]] bool armorLive(const Kind& k)
{
    return k.armor && !k.armor->needload && k.armor->type == mod_alias && !ZA_STRCMP(k.armor->name, k.armorName);
}
[[nodiscard]] bool bridgeLive(const Kind& k)
{
    return k.bridge && !k.bridge->needload && k.bridge->type == mod_alias && !ZA_STRCMP(k.bridge->name, k.bridgeName);
}

} // namespace

namespace detail
{

int wornCount()
{
    return armourSeat().numWorn;
}

const Shell* wornAt(int k, int& entnum)
{
    const AgArmourSeat& as = armourSeat();
    entnum                 = as.wornSource[k];
    return shellAt(as.wornShell[k]);
}

} // namespace detail

namespace
{

// The armour model drawn over a body drawn as `skinned` ("<model>#rig2" of a wearer), else nullptr.
[[nodiscard]] qmodel_t* armorFor(const qmodel_t* skinned)
{
    for (const Kind& k : kinds)
    {
        if (k.skinned == skinned && !ZA_STRCMP(k.name, skinned->name) && (!k.armor || armorLive(k)))
        {
            return k.armor;
        }
    }
    Kind k;
    k.skinned = skinned;
    q_strlcpy(k.name, skinned->name, sizeof(k.name));
    const za::SizeT len = ZA_STRLEN(skinned->name), suffix = ZA_STRLEN(rigSuffix);
    const bool      rigged = len > suffix && !ZA_STRCMP(skinned->name + len - suffix, rigSuffix);
    if (rigged || isPlayerBody(skinned->name)) // (the player's body is drawn under its own name)
    {
        char base[MAX_QPATH];
        q_strlcpy(base, skinned->name, za::min(sizeof(base), (rigged ? len - suffix : len) + 1));
        if (knownWearer(base))
        {
            char name[MAX_QPATH];
            q_snprintf(name, sizeof(name), "%s%s", base, armorSuffix);
            k.armor = Mod_ForName(name, false);
            k.armor = k.armor && k.armor->type == mod_alias ? k.armor : nullptr;
            q_strlcpy(k.armorName, name, sizeof(k.armorName));
        }
    }
    for (Kind& old : kinds)
    {
        if (old.skinned == skinned)
        {
            old = k;
            return k.armor;
        }
    }
    kinds.pushBack(k);
    return k.armor;
}

// The joints' leather's model over a body drawn as `skinned` (its armour's kind found first: armorFor), else nullptr.
[[nodiscard]] qmodel_t* bridgeFor(const qmodel_t* skinned)
{
    for (Kind& k : kinds)
    {
        if (k.skinned != skinned || ZA_STRCMP(k.name, skinned->name) != 0 || !armorLive(k))
        {
            continue;
        }
        if (!k.bridgeAsked)
        {
            k.bridgeAsked       = true;
            const za::SizeT len = ZA_STRLEN(k.armorName), suffix = ZA_STRLEN(armorSuffix);
            char            name[MAX_QPATH];
            q_strlcpy(name, k.armorName, za::min(sizeof(name), len - suffix + 1));
            q_strlcat(name, bridgeSuffix, sizeof(name));
            k.bridge = Mod_ForName(name, false);
            k.bridge = k.bridge && k.bridge->type == mod_alias ? k.bridge : nullptr;
            q_strlcpy(k.bridgeName, name, sizeof(k.bridgeName));
        }
        return bridgeLive(k) ? k.bridge : nullptr;
    }
    return nullptr;
}


// Who wears what: vr_agarmor_set's entities, else vr_agarmor (debug: everyone, forced), else the server's word; `wear`
// its pieces' wear (packState's bits 12-35, shifted down: the server's word only, or vr_agarmor_wear's debug look).
void wornBy(int num, int& type, int& pieces, int& wear)
{
    auto& served     = armourSeat().served;
    type             = za::clamp(static_cast<int>(vr_agarmor.value), 0, 4);
    type             = type == 4 ? 1 + num % 3 : type;
    pieces           = static_cast<int>(vr_agarmor_pieces.value) & allPieces;
    const int forced = za::clamp(static_cast<int>(vr_agarmor_wear.value), 0, 2);
    wear             = forced == 0 ? 0 : forced == 1 ? allPieces : allPieces << NumMaskBits | allPieces;
    if (type == 0 && num >= 0 && num < count(served))
    {
        type   = stateType(at(served, num));
        pieces = statePieces(at(served, num));
        wear   = forced ? wear : stateWear(at(served, num));
    }
    for (const Named& n : named)
    {
        if (n.num == num)
        {
            type   = n.type;
            pieces = n.pieces;
        }
    }
}

void forgetModels()
{
    // (the models made from the shells are made again when next drawn)
    for (Kind& k : kinds)
    {
        if (armorLive(k) && Cache_Check(&k.armor->cache)) // (a slot given to another model since: not its cache)
        {
            Cache_Free(&k.armor->cache, false);
        }
        if (bridgeLive(k) && Cache_Check(&k.bridge->cache))
        {
            Cache_Free(&k.bridge->cache, false);
        }
    }
    kinds.clear();
}

// ---- Commands ----
void info_f()
{
    describeShells();
    Con_Printf("agarmor: %d drawn last frame\n", armourSeat().numWorn);
}

// vr_agarmor_headcam [view] [distance] [set] [drop] [elbow]: (elbow 1 / 2: on its left / right elbow, not its head)
// (the mock headset; the helmet's eyeshots; drop: units lower, the
// joints' leather's) the eyes on two heads: the left on
// the nearest grunt's, the right on the nearest enforcer's (vrgrunt / vrenforcer, armoured or not; set 1: the nearest
// death knight's, the screenshot's eye, and knight's: vr_agarmor_test 8), `distance` units off
// (default 22) at the helmet's middle (its rest pose where the body stands): view 1 front, 2 side (its right), 3
// three-quarter (front right), 4 behind, 5 side (its left); 0 (or none) the eyes from the head again.
void headcam_f()
{
    const int   view = Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 0;
    const float dist = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 22.f;
    if (view <= 0 || view > 5)
    {
        setMockEyeCameras(false);
        Con_Printf("agarmor headcam: off\n");
        return;
    }
    const bool      knights   = Cmd_Argc() > 3 && atoi(Cmd_Argv(3)) == 1;
    const int       elbow     = Cmd_Argc() > 5 ? atoi(Cmd_Argv(5)) : 0;
    const float     drop      = Cmd_Argc() > 4 && elbow == 0 ? static_cast<float>(atof(Cmd_Argv(4))) : 0.f;
    const char*     wanted[2] = {knights ? "progs/vrhknight.mdl" : "progs/vrgrunt.mdl",
                                 knights ? "progs/vrknight.mdl" : "progs/vrenforcer.mdl"};
    const glm::vec3 me        = cl.viewentity > 0 && cl.viewentity < cl.num_entities
                                    ? glm::vec3{cl_entities[cl.viewentity].origin[0],
                                                cl_entities[cl.viewentity].origin[1],
                                                cl_entities[cl.viewentity].origin[2]}
                                    : glm::vec3{0.f};
    glm::vec3       camAt[2]{};
    float           pitch[2] = {0.f, 0.f}, yaw[2] = {0.f, 0.f};
    for (int k = 0; k < 2; k++)
    {
        int   found = -1;
        float best  = 1e30f;
        for (int i = 1; i < cl.num_entities; i++)
        {
            const entity_t& e = cl_entities[i];
            const float     d = glm::distance(geom::vec(e.origin), me);
            found             = e.model && !ZA_STRCMP(e.model->name, wanted[k]) && d < best ? i : found;
            best              = e.model && !ZA_STRCMP(e.model->name, wanted[k]) && d < best ? d : best;
        }
        const Shell* s = found > 0 ? shellFor(cl_entities[found].model) : nullptr;
        glm::vec3    mid{0.f};
        int          n = 0;
        for (int v = 0; s && v < count(s->verts); v++)
        {
            mid += at(s->verts, v).piece == Helmet ? at(s->verts, v).p : glm::vec3{0.f};
            n += at(s->verts, v).piece == Helmet ? 1 : 0;
        }
        // (`elbow` 1 or 2: the eyes on that body's left or right elbow instead, its joint's rest place, `drop` ignored:
        // vr_pp_test 17's elbows, the head's cameras sat too high and far for them; archive/ROUND24.md, "Elbow leather at rest")
        const int joint = elbow == 1 ? ElbowL : elbow == 2 ? ElbowR : -1;
        mid             = s && joint >= 0 && s->bridges[joint].ok ? s->bridges[joint].pivot : mid;
        // (the pivot is one point: it was divided by the helmet's vertex count below, the camera put near the feet)
        n = s && joint >= 0 ? (s->bridges[joint].ok ? 1 : 0) : n;
        if (n == 0)
        {
            Con_Printf("agarmor headcam: no %s with a helmet in view\n", wanted[k]);
            continue;
        }
        const entity_t& e = cl_entities[found];
        mid /= static_cast<float>(n);
        const float     y = e.angles[1] * (pi / 180.f);
        const glm::vec3 fw{za::cos(y), za::sin(y), 0.f}, left{-za::sin(y), za::cos(y), 0.f};
        // (`drop`: the eyes this many units lower, on the same level line: the elbows' and the knees' leather)
        const glm::vec3 head    = geom::vec(e.origin) + fw * mid.x + left * mid.y + glm::vec3{0.f, 0.f, mid.z - drop};
        const glm::vec3 dirs[5] = {fw, -left, glm::normalize(fw - left), -fw, left};
        const float     yaws[5] = {180.f, 90.f, 135.f, 0.f, -90.f};
        camAt[k]                = head + dirs[view - 1] * dist;
        yaw[k]                  = e.angles[1] + yaws[view - 1];
        Con_Printf("agarmor headcam: %s (entity %d) head at %.1f %.1f %.1f, view %d\n",
                   wanted[k],
                   found,
                   static_cast<double>(head.x),
                   static_cast<double>(head.y),
                   static_cast<double>(head.z),
                   view);
    }
    setMockEyeCameras(true, camAt, pitch, yaw);
}

void rebuild_f()
{
    clearShells();
    forgetModels();
    Con_Printf("agarmor: shells made again when next drawn\n");
}

void set_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf(
            "vr_agarmor_set <entity> <type 0 none, 1 green, 2 yellow, 3 red | -1 vr_agarmor's> [pieces: 1 cuirass, 2 helmet, 4/8 "
            "pauldrons, 16/32 bracers, 64/128 thighs, 256/512 shins; 1023 all]\n");
        return;
    }
    const int num = Q_atoi(Cmd_Argv(1)), type = Q_atoi(Cmd_Argv(2));
    const int pieces = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : allPieces;
    if (!give(num, type, pieces))
    {
        setWorn(num, type, pieces);
    }
}

// questopt5-11: vr_agarmor_bridge_bench [n]: each joints' leather drawn now made n times each way (r_perf_off 524288 off:
// the skin samples found once a joint; on: in each pass, as before): the time a body each way, and how many bodies' two
// sets of matrices differ in any byte (should be 0).
// (armed by the command, run on the leathers made in the next drawn frame: a source's bones are there only while drawn)
struct BridgeBench
{
    int    n{0};      // runs each way (0: not armed)
    int    frame{-1}; // the frame benched (-1: none yet)
    int    bodies{0}, differ{0};
    double took[2]{};
};
BridgeBench bridgeBench; // seat-shared: a debug bench of the leathers drawn in one frame (any seat's)

// One body's leather benched as bonePoses makes it; the report on the first one made after that frame.
void bridgeBenchBody(const Shell& s, int pieces, const float* src, int have)
{
    BridgeBench& b = bridgeBench;
    if (b.frame >= 0 && b.frame != host_framecount)
    {
        const double per = 1e6 / static_cast<double>(za::max(b.bodies, 1) * b.n);
        Con_Printf("agarmor bridge bench: %d bodies x %d: %.2f us a body (samples found once), %.2f us (each pass); %d differ\n",
                   b.bodies,
                   b.n,
                   b.took[0] * per,
                   b.took[1] * per,
                   b.differ);
        b = BridgeBench{};
        return;
    }
    b.frame         = host_framecount;
    const float was = r_perf_off.value;
    float       made[2][bridgeMostVerts * 12]{};
    for (int way = 0; way < 2; way++)
    {
        Cvar_SetValueQuick(&r_perf_off, static_cast<float>((static_cast<int>(was) & ~524288) | (way ? 524288 : 0)));
        const double t0 = Sys_DoubleTime();
        for (int i = 0; i < b.n; i++)
        {
            (void)bridgeBones(s, pieces, src, have, made[way]);
        }
        b.took[way] += Sys_DoubleTime() - t0;
    }
    Cvar_SetValueQuick(&r_perf_off, was);
    b.bodies++;
    b.differ += ZA_MEMCMP(made[0], made[1], sizeof(float) * 12u * static_cast<za::SizeT>(s.bridgeVerts)) != 0 ? 1 : 0;
}

void bridgeBench_f()
{
    bridgeBench   = BridgeBench{};
    bridgeBench.n = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 200, 1, 100000);
}

} // namespace

void invalidateModels()
{
    forgetModels();
}

void studioView(int ent, float bodyAlpha, int pieces, bool sleeve)
{
    studio.ent    = ent;
    studio.alpha  = bodyAlpha;
    studio.pieces = pieces & allPieces;
    studio.sleeve = sleeve;
    beastarmour::studioView(ent, bodyAlpha); // (a beast subject's body ghost: vr_beastarmour.cpp)
}

bool give(int num, int type, int pieces)
{

    const bool done = giveHosted(CL_SeatIndex(), num, type, pieces);
    if (done)
    {
        setWorn(num, -1, 0); // (the server's word, not a drawn-only override)
    }
    return done;
}

void setWorn(int num, int type, int pieces)
{
    for (za::SizeT i = 0; i < named.size(); i++)
    {
        if (named[i].num == num)
        {
            named.erase(&named[i]);
            break;
        }
    }
    if (type >= 0 && named.size() < static_cast<za::SizeT>(maxNamed))
    {
        named.pushBack(Named{num, za::clamp(type, 0, 3), pieces & allPieces});
    }
}

bool makeModel(qmodel_t* mod)
{
    if (beastarmour::makeModel(mod))
    {
        return true; // a beast's piece shaped by armour.txt, its leather junctions (vr_beastarmour.cpp)
    }
    // "<model>#bridge": the joints' leather (vr_agarmor_bridge.cpp)
    if (const za::SizeT len = ZA_STRLEN(mod->name), suffix = ZA_STRLEN(bridgeSuffix);
        len > suffix && !ZA_STRCMP(mod->name + len - suffix, bridgeSuffix))
    {
        char base[MAX_QPATH];
        q_strlcpy(base, mod->name, za::min(sizeof(base), len - suffix + 1));
        qmodel_t* src   = knownWearer(base) ? Mod_ForName(base, false) : nullptr;
        qmodel_t* skins = src ? Mod_ForName(skinModelName, false) : nullptr;
        const auto* kh = skins && skins->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(skins)) : nullptr;
        const Shell* s = kh ? shellFor(src) : nullptr;
        return s && s->bridgeVerts > 0 && makeBridgeModel(mod, *s, kh);
    }
    const za::SizeT len = ZA_STRLEN(mod->name), suffix = ZA_STRLEN(armorSuffix);
    if (len <= suffix || ZA_STRCMP(mod->name + len - suffix, armorSuffix) != 0)
    {
        return false;
    }
    char base[MAX_QPATH];
    q_strlcpy(base, mod->name, za::min(sizeof(base), len - suffix + 1));
    qmodel_t*   src   = knownWearer(base) ? Mod_ForName(base, false) : nullptr;
    qmodel_t*   skins = src ? Mod_ForName(skinModelName, false) : nullptr;
    const auto* kh = skins && skins->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(skins)) : nullptr;
    const Shell* s = kh ? shellFor(src) : nullptr;
    if (!s || s->numSlots <= 0)
    {
        Con_DPrintf("agarmor: %s not made (%s)\n", mod->name, !kh ? "no vragarmor.mdl" : "no shell");
        return false;
    }
    // questspikes5 (his "looking at an enemy up close does not tank the framerate"): the faces hardly seen while worn
    // left out (vr_agarmor_worn_faces: 1 the plates' undersides, 0 their seams too; Vert::hidden), the vertices only
    // they use with them: the suit's vertices were most of its cost up close on the Quest (ROUND26 "questspikes5").
    const int  wornFaces = static_cast<int>(vr_agarmor_worn_faces.value);
    const auto dropped   = [&](int v)
    {
        const int h = at(s->verts, v).hidden;
        return (h == 1 && wornFaces < 2) || (h == 2 && wornFaces < 1);
    };
    za::Vector<int> remap;
    remap.resize(static_cast<za::SizeT>(count(s->verts)), -1);
    int numVerts = 0, numIndexes = 0;
    for (int i = 0; i + 2 < count(s->tris); i += 3)
    {
        const int a = at(s->tris, i), b = at(s->tris, i + 1), c = at(s->tris, i + 2);
        if (dropped(a) || dropped(b) || dropped(c))
        {
            continue;
        }
        for (const int v : {a, b, c})
        {
            numVerts += at(remap, v) < 0 ? 1 : 0;
            at(remap, v) = at(remap, v) < 0 ? numVerts - 1 : at(remap, v);
        }
        numIndexes += 3;
    }
    const int numBones = s->numSlots;

    // (the skins' model as it is now: the hunk growing below may evict it from the cache and clear its memory, as a big
    // model's did: no skins, its plates not drawn)
    aliashdr_t skinHdr;
    ZA_MEMCPY(&skinHdr, kh, sizeof(aliashdr_t));
    kh = &skinHdr;

    const int start   = Hunk_LowMark();
    auto*     hdr     = static_cast<aliashdr_t*>(Hunk_Alloc(static_cast<int>(sizeof(aliashdr_t))));
    auto*     bones   = static_cast<boneinfo_t*>(Hunk_Alloc(static_cast<int>(sizeof(boneinfo_t)) * numBones));
    auto*     bind    = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*     poses   = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*     verts   = static_cast<iqmvert_t*>(Hunk_Alloc(static_cast<int>(sizeof(iqmvert_t)) * numVerts));
    auto*     indexes = static_cast<unsigned short*>(Hunk_Alloc(static_cast<int>(sizeof(unsigned short)) * numIndexes));

    hdr->ident    = kh->ident;
    hdr->version  = kh->version;
    hdr->scale[0] = hdr->scale[1] = hdr->scale[2] = 1.f;
    hdr->boundingradius                           = 64.f;
    hdr->numskins                                 = kh->numskins;
    hdr->skinwidth                                = kh->skinwidth;
    hdr->skinheight                               = kh->skinheight;
    hdr->numverts                                 = numVerts;
    hdr->numverts_vbo                             = numVerts;
    hdr->numtris                                  = numIndexes / 3;
    hdr->numframes                                = 1;
    hdr->synctype                                 = ST_SYNC;
    hdr->numindexes                               = numIndexes;
    hdr->numposes                                 = 1;
    hdr->numbones                                 = numBones;
    hdr->poseverttype                             = aliashdr_t::PV_IQM;
    hdr->nextsurface                              = 0;
    hdr->frames[0].firstpose                      = 0;
    hdr->frames[0].numposes                       = 1;
    hdr->frames[0].interval                       = 0.1f;
    q_strlcpy(hdr->frames[0].name, "armor", sizeof(hdr->frames[0].name));
    ZA_MEMCPY(hdr->gltextures, kh->gltextures, sizeof(hdr->gltextures));
    ZA_MEMCPY(hdr->fbtextures, kh->fbtextures, sizeof(hdr->fbtextures));
    for (int i = 0; i < MAX_SKINS; i++) // the source's texels, as offsets from this header (they are other blocks)
        hdr->texels[i] = kh->texels[i]
                             ? reinterpret_cast<const byte*>(kh) + kh->texels[i] - reinterpret_cast<const byte*>(hdr)
                             : 0;
    const rig2::Rig* rig = rigOfShell(src);
    for (int b = 0; b < numBones; b++)
    {
        q_snprintf(bones[b].name,
                   sizeof(bones[b].name),
                   "%s:%s",
                   pieceNames[s->slotPiece[b]],
                   rig && s->slotBone[b] < rig->numBones ? rig->bones[s->slotBone[b]].name : "?");
        bones[b].parent = -1;
        for (int i = 0; i < 12; i++)
        {
            const float id          = i % 5 == 0 ? 1.f : 0.f;
            bones[b].inverse.mat[i] = id;
            bind[b].mat[i]          = id;
            poses[b].mat[i]         = id;
        }
    }
    const float padW = static_cast<float>(TexMgr_PadConditional(kh->skinwidth)),
                padH = static_cast<float>(TexMgr_PadConditional(kh->skinheight));
    for (int sourceVertex = 0; sourceVertex < count(s->verts); sourceVertex++)
    {
        if (at(remap, sourceVertex) < 0)
        {
            continue;
        }
        const Vert& x = at(s->verts, sourceVertex);
        iqmvert_t&  o = verts[at(remap, sourceVertex)];
        for (int i = 0; i < 3; i++)
        {
            o.xyz[i]  = x.p[i];
            o.norm[i] = static_cast<za::I8>(
                za::clamp(static_cast<int>(x.n[i] * 127.f + (x.n[i] < 0.f ? -0.5f : 0.5f)), -127, 127));
        }
        o.norm[3] = 0;
        o.st[0]   = x.st.x / padW;
        o.st[1]   = x.st.y / padH;
        int left = 255, k = 0;
        int order[4] = {-1, -1, -1, -1};
        for (int b = 0; b < rig2::maxBones && k < 4; b++)
        {
            order[k] = x.w.w[b] > 0.f ? b : -1;
            k += x.w.w[b] > 0.f ? 1 : 0;
        }
        for (int i = 0; i < 4; i++)
        {
            o.weight[i] = 0;
            o.idx[i]    = 0;
        }
        for (int i = 0; i < k; i++)
        {
            const int bone = order[i];
            int       slot = 0;
            for (int q = 0; q < s->numSlots; q++)
            {
                slot = s->slotPiece[q] == x.piece && s->slotBone[q] == bone ? q : slot;
            }
            const int wb = i + 1 < k ? static_cast<int>(x.w.w[bone] * 255.f + 0.5f) : left;
            o.weight[i]  = static_cast<za::U8>(za::clamp(za::min(wb, left), 0, 255));
            o.idx[i]     = static_cast<za::U8>(slot);
            left -= o.weight[i];
        }
    }
    for (int i = 0, k = 0; i + 2 < count(s->tris); i += 3)
    {
        const int a = at(s->tris, i), b = at(s->tris, s->body.nativeFlip ? i + 2 : i + 1),
                  c = at(s->tris, s->body.nativeFlip ? i + 1 : i + 2);
        if (at(remap, a) < 0 || at(remap, b) < 0 || at(remap, c) < 0 || dropped(a) || dropped(b) || dropped(c))
        {
            continue;
        }
        indexes[k++] = static_cast<unsigned short>(at(remap, a));
        indexes[k++] = static_cast<unsigned short>(at(remap, b));
        indexes[k++] = static_cast<unsigned short>(at(remap, c));
    }
    hdr->boneinfo     = reinterpret_cast<byte*>(bones) - reinterpret_cast<byte*>(hdr);
    hdr->bindpose     = reinterpret_cast<byte*>(bind) - reinterpret_cast<byte*>(hdr);
    hdr->boneposedata = reinterpret_cast<byte*>(poses) - reinterpret_cast<byte*>(hdr);
    hdr->vertexes     = reinterpret_cast<byte*>(verts) - reinterpret_cast<byte*>(hdr);
    hdr->indexes      = reinterpret_cast<byte*>(indexes) - reinterpret_cast<byte*>(hdr);

    if (mod->meshvbo)
    {
        GLMesh_DeleteVertexBuffer(mod);
    }
    GLMesh_LoadVertexBuffer(mod, hdr);
    mod->type      = mod_alias;
    mod->needload  = false;
    mod->numframes = 1;
    mod->synctype  = ST_SYNC;
    mod->flags     = 0;
    mod->path_id   = src->path_id;
    for (int i = 0; i < 3; i++)
    {
        const float box = isPlayerBody(src->name) ? 128.f : 64.f; // (the player's: reaching out from where it stands)
        mod->mins[i] = mod->ymins[i] = mod->rmins[i] = -box;
        mod->maxs[i] = mod->ymaxs[i] = mod->rmaxs[i] = box;
    }
    Hunk_MoveToCache(start, &mod->cache, hdr, mod->name); // its hunk blocks, without a copy (archive/ROUND25.md, "nohunk")
    Con_DPrintf("agarmor: %s made (%d vertices, %d triangles, %d bones)\n", mod->name, numVerts, numIndexes / 3, numBones);
    return true;
}

void relink()
{
    // (this seat's own: its pass draws them, after every seat's relink: armourSeat)
    AgArmourSeat& as           = armourSeat();
    auto&         worn         = as.worn;
    auto&         wornSource   = as.wornSource;
    auto&         wornPieces   = as.wornPieces;
    auto&         wornSlots    = as.wornSlots;
    auto&         wornShell    = as.wornShell;
    int&          numWorn      = as.numWorn;
    auto&         bridgeEnts   = as.bridgeEnts;
    auto&         bridgeSource = as.bridgeSource;
    auto&         bridgeShell  = as.bridgeShell;
    auto&         bridgePieces = as.bridgePieces;
    auto&         bridgeMade   = as.bridgeMade;
    int&          numBridges   = as.numBridges;
    numWorn                    = 0;
    numBridges                 = 0;
    {
        SeatDrawn& sd = seatDrawn[za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1)];
        sd.frame      = host_framecount;
        sd.count      = 0;
    }
    // (the joints' leather's settings changed: every shell made again, as vr_agarmor_rebuild)
    const float key[6] = {vr_agarmor_folds.value,
                          vr_agarmor_fold_depth.value,
                          vr_agarmor_details.value,
                          vr_agarmor_emblem.value,
                          vr_agarmor_hero.value,
                          vr_agarmor_clean.value};
    if (!bridgeKeyed || ZA_MEMCMP(key, bridgeKey, sizeof(key)) != 0)
    {
        const bool first = !bridgeKeyed;
        bridgeKeyed      = true;
        ZA_MEMCPY(bridgeKey, key, sizeof(key));
        if (!first)
        {
            clearShells();
            forgetModels();
        }
    }
    beastarmour::beginRelink();
    if (cls.state != ca_connected || !cl_entities ||
        (vr_agarmor.value == 0.f && named.empty() && armourSeat().numServed == 0))
    {
        return;
    }
    const int visible = cl_numvisedicts;
    for (int i = 0; i < visible && numWorn < maxWorn && cl_numvisedicts < MAX_VISEDICTS; i++)
    {
        entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e < cl_entities || e >= cl_entities + cl_max_edicts)
        {
            continue;
        }
        const int num  = static_cast<int>(e - cl_entities);
        int       type = 0, pieces = 0, wear = 0;
        if (beastarmour::kindNamed(e->model->name))
        {
            // (a beast's armour: rigid pieces on its derived rig's bones, vr_beastarmour.cpp)
            wornBy(num, type, pieces, wear);
            beastarmour::relinkEntity(e, num, type, pieces, wear);
            continue;
        }
        if (!ZA_STRCHR(e->model->name, '#'))
        {
            continue;
        }
        wornBy(num, type, pieces, wear);
        qmodel_t* armor = type > 0 && pieces ? armorFor(e->model) : nullptr;
        if (!armor)
        {
            continue;
        }
        char            base[MAX_QPATH];
        const za::SizeT len = ZA_STRLEN(e->model->name), suffix = ZA_STRLEN(rigSuffix);
        q_strlcpy(base, e->model->name, za::min(sizeof(base), len - suffix + 1));
        const int shell = shellNamed(base);
        const Shell* modelShell = shellAt(shell);
        if (!modelShell)
        {
            continue;
        }
        // P2's damage marks: the pieces at each wear (whole, two thirds, a third) drawn with that wear's skin (type - 1
        // + 3 x wear: make_agarmor.py's nine), an entity each (the pieces of the others collapsed). An old
        // vragarmor.mdl of three skins: all whole.
        const int numSkins = armor->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(armor))->numskins : 0;
        const int w66 = wear & allPieces, w33 = (wear >> NumMaskBits) & allPieces;
        const int byWear[3] = {numSkins >= 9 ? pieces & ~w66 & ~w33 : pieces,
                               numSkins >= 9 ? pieces & w66 & ~w33 : 0,
                               numSkins >= 9 ? pieces & w33 : 0};
        for (int level = 0; level < 3 && numWorn < maxWorn && cl_numvisedicts < MAX_VISEDICTS; level++)
        {
            if (!byWear[level])
            {
                continue;
            }
            const int k = numWorn++;
            entity_t& a = worn[k];
            a           = *e;
            a.model     = armor;
            // (the Armour Studio's subject: its body a ghost, its plates whole)
            a.alpha = studio.ent > 0 && num == studio.ent ? static_cast<byte>(ENTALPHA_DEFAULT) : a.alpha;
            // (an elite's: the same skin with the trim gold, make_agarmor.py's 9 more: elite2, vr_elite_trim)
            a.skinnum      = type - 1 + 3 * level +
                             (numSkins >= 18 && vr_elite_trim.value != 0.f && humlook::isElite(num) ? 9 : 0);
            a.frame        = 0;
            a.previouspose = a.currentpose = 0;
            a.lerpflags &= static_cast<byte>(~(LERP_RESETANIM | LERP_RESETANIM2));
            wornSource[k]                   = num;
            wornPieces[k]                   = byWear[level];
            wornShell[k]                    = shell;
            wornSlots[k]                    = modelShell->numSlots;
            cl_visedicts[cl_numvisedicts++] = &a;
            SeatDrawn& sd                   = seatDrawn[za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1)];
            if (sd.count < maxWorn)
            {
                sd.num[sd.count] = num;
                q_strlcpy(sd.model[sd.count], e->model->name, sizeof(sd.model[sd.count]));
                sd.ragdoll[sd.count]  = ragdoll::published(num);
                sd.ragPosed[sd.count] = ragdoll::bonePoses(e, nullptr) > 0;
                sd.pieces[sd.count++] = byWear[level];
            }
        }
        // The joints' leather: an entity of its own over every piece worn (its bones made when first drawn: bonePoses).
        const Shell& sh    = *modelShell;
        int          limbs = 0;
        for (const Bridge& br : sh.bridges)
        {
            limbs |= br.ok ? (pieces & ((1 << br.upper) | (1 << br.lower))) : 0;
        }
        qmodel_t* bridge = limbs && sh.bridgeVerts > 0 && numBridges < maxBridges && cl_numvisedicts < MAX_VISEDICTS
                               ? bridgeFor(e->model)
                               : nullptr;
        if (bridge)
        {
            const int k    = numBridges++;
            entity_t& b    = bridgeEnts[k];
            b              = *e;
            b.model        = bridge;
            b.alpha        = studio.ent > 0 && num == studio.ent ? static_cast<byte>(ENTALPHA_DEFAULT) : b.alpha;
            b.skinnum      = type - 1; // (the leather is the same under every wear's paint)
            b.frame        = 0;
            b.previouspose = b.currentpose = 0;
            b.lerpflags &= static_cast<byte>(~(LERP_RESETANIM | LERP_RESETANIM2));
            bridgeSource[k]                 = num;
            bridgeShell[k]                  = shell;
            bridgePieces[k]                 = pieces;
            bridgeMade[k]                   = false;
            cl_visedicts[cl_numvisedicts++] = &b;
        }
        if (studio.ent > 0 && num == studio.ent && studio.alpha < 0.999f)
        {
            e->alpha = ENTALPHA_ENCODE(za::clamp(studio.alpha, 0.05f, 1.f));
        }
    }
}

int bonePoses(const entity_t* e, const float** matrices, za::U32* serial)
{
    if (serial)
    {
        *serial = 0;
    }
    if (const int beast = beastarmour::bonePoses(e, matrices))
    {
        return beast; // a beast's leather junctions (vr_beastarmour.cpp)
    }
    // (the seat whose relink made it: the pass drawing it should be that seat's, else a stray, counted for the tests)
    const int drawing = za::clamp(CL_SeatIndex(), 0, MAX_SPLITSEATS - 1);
    // questopt5-10: an armour entity's matrices kept in its slot while its pose serial holds (made from the same source
    // pose, pieces and shell: the same), not made again; r_perf_off 262144: made each time, as before
    const bool    keep       = !(static_cast<int>(r_perf_off.value) & 262144);
    AgArmourSeat* as         = nullptr;
    int           k          = 0;
    const int     bridgeSeat = ownerOf(e, true, as, k);
    if (bridgeSeat >= 0)
    {
        if (matrices && (bridgeSeat != drawing || k >= as->numBridges))
        {
            strays[drawing]++;
        }
        if (k >= as->numBridges)
        {
            return 0;
        }
        // The joints' leather: made from its body's bones as drawn, once a frame (a vertex a bone: vr_agarmor_bridge.cpp)
        const Shell* s = shellAt(as->bridgeShell[k]);
        const int    n = s ? s->bridgeVerts : 0;
        if (n <= 0)
        {
            return n;
        }
        AgArmourSeat::PoseKey& key = as->bridgeKey[k];
        const za::U32 pose = serial || (matrices && !as->bridgeMade[k])
                                 ? armourPoseSerial(key, as->bridgeSource[k], as->bridgePieces[k], as->bridgeShell[k], n)
                                 : 0;
        if (serial)
        {
            *serial = pose;
        }
        if (!matrices)
        {
            return n;
        }
        if (!as->bridgeMade[k])
        {
            as->bridgeMade[k] = true;
            if (!keep || !pose || pose != key.made)
            {
                const float* src  = nullptr;
                const int    have = VR_AliasBonePoses(&cl_entities[as->bridgeSource[k]], &src);
                (void)bridgeBones(*s, as->bridgePieces[k], src, src ? have : 0, as->bridgeBonesOf[k]);
                if (bridgeBench.n > 0 && src)
                {
                    bridgeBenchBody(*s, as->bridgePieces[k], src, have);
                }
                key.made = pose;
                if (vr_agarmor_bridge_trace.value > 0.f && src)
                {
                    bridgeTrace(*s, as->bridgeSource[k], s->model.cStr(), as->bridgePieces[k], src, have);
                }
            }
        }
        *matrices = as->bridgeBonesOf[k];
        return n;
    }
    const int wornSeat = ownerOf(e, false, as, k);
    if (wornSeat < 0)
    {
        return 0;
    }
    if (matrices && (wornSeat != drawing || k >= as->numWorn))
    {
        strays[drawing]++;
    }
    if (k >= as->numWorn)
    {
        return 0;
    }
    const auto&            wornSource = as->wornSource;
    const auto&            wornPieces = as->wornPieces;
    const auto&            wornShell  = as->wornShell;
    const int              n          = as->wornSlots[k];
    AgArmourSeat::PoseKey& key        = as->wornKey[k];
    const za::U32 pose = serial || matrices ? armourPoseSerial(key, wornSource[k], wornPieces[k], wornShell[k], n) : 0;
    if (serial)
    {
        *serial = pose;
    }
    if (!matrices)
    {
        return n;
    }
    float* out = as->wornBones[k];
    *matrices  = out;
    if (keep && pose && pose == key.made)
    {
        return n;
    }
    const float* src  = nullptr;
    const int    have = VR_AliasBonePoses(&cl_entities[wornSource[k]], &src);
    // (the shells made again since: collapsed, drawn from the next frame)
    const Shell* s = shellAt(wornShell[k]);
    if (s && s->numSlots != n)
        s = nullptr;
    for (int slot = 0; slot < n; slot++)
    {
        const int  b     = s ? s->slotBone[slot] : 0;
        const bool shown = s && src && b < have && ((wornPieces[k] >> s->slotPiece[slot]) & 1);
        for (int i = 0; i < 12; i++)
        {
            out[slot * 12 + i] = shown ? src[b * 12 + i] : 0.f; // (a hidden piece collapsed: its triangles gone)
        }
    }
    key.made = pose;
    return n;
}

const entity_t* sourceOf(const entity_t* e)
{
    AgArmourSeat* as = nullptr;
    int           k  = 0;
    if (ownerOf(e, true, as, k) >= 0)
    {
        return k < as->numBridges ? &cl_entities[as->bridgeSource[k]] : nullptr;
    }
    if (ownerOf(e, false, as, k) >= 0)
    {
        return k < as->numWorn ? &cl_entities[as->wornSource[k]] : nullptr;
    }
    return nullptr;
}

int drawnPieces(int seat, int num, const char** model)
{
    const SeatDrawn& sd = seatDrawn[za::clamp(seat, 0, MAX_SPLITSEATS - 1)];
    if (model)
    {
        *model = "";
    }
    if (sd.frame < host_framecount - 2)
    {
        return -1;
    }
    int pieces = 0;
    for (int i = 0; i < sd.count; i++)
    {
        pieces |= sd.num[i] == num ? sd.pieces[i] : 0;
        if (model && sd.num[i] == num)
        {
            *model = sd.model[i];
        }
    }
    return pieces;
}

int drawnFlags(int seat, int num)
{
    const SeatDrawn& sd    = seatDrawn[za::clamp(seat, 0, MAX_SPLITSEATS - 1)];
    int              flags = 0;
    for (int i = 0; i < sd.count && sd.frame >= host_framecount - 2; i++)
    {
        flags |= sd.num[i] == num ? (sd.ragdoll[i] ? 1 : 0) | (sd.ragPosed[i] ? 2 : 0) | 4 : 0;
    }
    return flags;
}

int strayDraws(int seat)
{
    return strays[za::clamp(seat, 0, MAX_SPLITSEATS - 1)];
}

int drawnOffRagdoll(int seat, int num)
{
    const SeatDrawn& sd     = seatDrawn[za::clamp(seat, 0, MAX_SPLITSEATS - 1)];
    int              pieces = 0;
    for (int i = 0; i < sd.count && sd.frame >= host_framecount - 2; i++)
    {
        pieces |= sd.num[i] == num && sd.ragdoll[i] && !sd.ragPosed[i] ? sd.pieces[i] : 0;
    }
    return pieces;
}

// ---- P1: the server's armour (QC's .vr_ar_type, .vr_ar_mask) sent to the clients ----
namespace
{
void putWord(za::Vector<byte>& f, int v)
{
    for (int i = 0; i < 4; i++)
    {
        f.pushBack(static_cast<byte>((static_cast<unsigned>(v) >> (8u * static_cast<unsigned>(i))) & 0xffu));
    }
}
void putFloat(za::Vector<byte>& f, float v)
{
    int i = 0;
    ZA_MEMCPY(&i, &v, 4);
    putWord(f, i);
}
} // namespace

void parseEvent()
{
    auto&     served = armourSeat().served;
    const int num    = MSG_ReadShort();
    const int type   = MSG_ReadByte();
    const int pieces = MSG_ReadShort() & allMaskBits;
    const int w66    = MSG_ReadShort() & allMaskBits;
    const int w33    = MSG_ReadShort() & allMaskBits;
    if (num < 0)
    {
        served.clear();
        armourSeat().numServed = 0;
        view::platesResync(); // (a new level or a load: the player's plates as they come, no morph)
        return;
    }
    if (num >= count(served))
    {
        served.resize(static_cast<za::SizeT>(num + 1), 0u);
    }
    const za::U64 now = packState(za::clamp(type, 0, 3), pieces, w66 | w33 << NumMaskBits);
    armourSeat().numServed += (now != 0u ? 1 : 0) - (at(served, num) != 0u ? 1 : 0);
    at(served, num) = now;
}

int clientState(int num, int what)
{
    auto& served = armourSeat().served;
    if (what >= 10)
    {
        return view::platesState(what); // the player's plates as drawn (the tests)
    }
    if (num < 0 || num >= count(served) || at(served, num) == 0u)
    {
        return -1;
    }
    const za::U64 s = at(served, num);
    return what == 0   ? stateType(s)
           : what == 1 ? statePieces(s)
           : what == 2 ? stateWear(s) & allMaskBits
                       : stateWear(s) >> NumMaskBits;
}


detail::StudioView detail::studioSelection()
{
    return studio;
}
void detail::playerPlate(int seatIndex, int piece, int what, float* out)
{
    if (seatIndex < 0)
        return;
    seat::withLocalSeat(seatIndex,
                        [&](const SeatCtx& ctx)
    {
        seat::Scope      scope{ctx.mutableSeat()};
        const auto*      body = avatar::posedEntity();
        const float*     skin = body ? avatar::skinWithHead() : nullptr;
        const Shell*     mine = skin && piece >= 0 && piece < NumPieces ? shellFor(body->model) : nullptr;
        const PlateFrame pf   = mine ? plateFrameOf(*mine, piece) : PlateFrame{};
        if (!pf.ok || pf.bone < 0)
        {
            return;
        }
        const float* m = skin + pf.bone * 12;
        if (what == 0 || what == 6 || what == 7)
        {
            // (6, 7: a split half's middle, halfModel's)
            glm::vec3       p = pf.mid;
            za::Vector<int> tris;
            if (what != 0 && !splitHalf(*mine, piece, splitAxisOf(piece), what - 6, tris, p))
            {
                return;
            }
            const float k = avatar::modelScale(body); // (the skinning matrices stop short of the body's scale)
            for (int i = 0; i < 3; i++)
            {
                out[i] = body->origin[i] + k * (m[i * 4] * p.x + m[i * 4 + 1] * p.y + m[i * 4 + 2] * p.z + m[i * 4 + 3]);
            }
        }
        else if (what == 1)
        {
            const glm::mat3 rot{geom::safeNormalize(glm::vec3{m[0], m[4], m[8]}, glm::vec3{1.f, 0.f, 0.f}, 1e-6f),
                                geom::safeNormalize(glm::vec3{m[1], m[5], m[9]}, glm::vec3{0.f, 1.f, 0.f}, 1e-6f),
                                geom::safeNormalize(glm::vec3{m[2], m[6], m[10]}, glm::vec3{0.f, 0.f, 1.f}, 1e-6f)};
            held::anglesFromAxes(rot * pf.rest, out, false);
        }
    });
}
qmodel_t* playerArmorModel(qmodel_t* body)
{
    return body && isPlayerBody(body->name) ? armorFor(body) : nullptr;
}

qmodel_t* playerBridgeModel(qmodel_t* body)
{
    if (!body || !isPlayerBody(body->name) || !armorFor(body))
    {
        return nullptr;
    }
    const int i = shellNamed(body->name);
    const Shell* s = shellAt(i);
    return s && s->bridgeVerts > 0 ? bridgeFor(body) : nullptr;
}

int playerBridgePoses(const qmodel_t* body, int pieces, const float* bones, int have, const float** out)
{
    const int    i = body ? shellNamed(body->name) : -1;
    const Shell* s = shellAt(i);
    const int    n = s ? s->bridgeVerts : 0;
    if (n <= 0 || !out)
    {
        return n;
    }
    // (once a frame: the views' passes differ in the head alone)
    if (playerBridgeFrame != host_framecount || playerBridgePieces != pieces)
    {
        playerBridgeFrame  = host_framecount;
        playerBridgePieces = pieces;
        (void)bridgeBones(*s, pieces, bones, bones ? have : 0, playerBridgeBones);
    }
    *out = playerBridgeBones;
    return n;
}

int playerBridgePosesInto(const qmodel_t* body, int pieces, const float* bones, int have, float* out)
{
    static_assert(playerPlatesMostBones == maxSlots && playerBridgeMostBones == bridgeMostVerts);
    const int    i = body ? shellNamed(body->name) : -1;
    const Shell* s = shellAt(i);
    const int    n = s ? s->bridgeVerts : 0;
    if (n > 0 && out)
    {
        (void)bridgeBones(*s, pieces, bones, bones ? have : 0, out);
    }
    return n;
}

void benchPose()
{
    const float bend = vr_agarmor_bend.value, frameAt = vr_agarmor_pose_frame.value;
    if ((bend == 0.f && frameAt < 0.f) || cls.state != ca_connected || !cl_entities)
    {
        return;
    }
    // (every armoured body drawn on the authored rig: its rest pose, its elbows and knees bent `bend` degrees within their range)
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e < cl_entities || e >= cl_entities + cl_max_edicts || ZA_STRCHR(e->model->name, '#'))
        {
            continue;
        }
        const int num  = static_cast<int>(e - cl_entities);
        int       type = 0, pieces = 0, wear = 0;
        wornBy(num, type, pieces, wear);
        const rig2::Rig* rig = type > 0 && pieces ? rig2::rigFor(e->model) : nullptr;
        if (!rig)
        {
            continue;
        }
        rigpose::Rigid      F[rig2::maxBones];
        const ragdoll::Rig* rr = frameAt >= 0.f ? ragdoll::rigFor(e->model) : nullptr;
        if (rr && rr->authored && rr->numBones == rig->numBones && rr->numPoses > 1)
        {
            // (vr_agarmor_pose_frame: its animation's frames as the game lerps them, held at one place: the leather's
            // steps, vr_agarmor_bridge_check's worst, seen)
            const int p = za::min(static_cast<int>(frameAt), rr->numPoses - 2);
            rig2::posedBetween(*rr, p, p + 1, za::min(frameAt - static_cast<float>(p), 1.f), F);
            rig2::drawPosed(num, e->model, F, rig->numBones);
            continue;
        }
        rig2::Pose pose = rig2::restPose(*rig);
        for (const char* name : {"forearm_l", "forearm_r", "shin_l", "shin_r"})
        {
            const int b = rig2::boneByName(*rig, name);
            if (b < 0 || rig->bones[b].joint != rig2::Joint::Hinge)
            {
                continue;
            }
            const glm::vec2 r = rig->bones[b].range;
            pose.a[b].x       = r.y >= -r.x ? za::min(za::abs(bend), r.y) : za::max(-za::abs(bend), r.x);
        }
        rig2::forward(*rig, pose, F);
        rig2::drawPosed(num, e->model, F, rig->numBones);
    }
}

bool playerSlots(const qmodel_t* body, int& numSlots, const int*& slotBone, const int*& slotPiece)
{
    const int i = body ? shellNamed(body->name) : -1;
    const Shell* s = shellAt(i);
    if (!s)
        return false;
    numSlots = s->numSlots;
    slotBone = s->slotBone;
    slotPiece = s->slotPiece;
    return numSlots > 0;
}

// startupfast2: the 140 plates the hub precaches each uploaded vragarmor.mdl's skins and made their normal maps again
// (7 ms a plate, about 1 s of vrstart's worldspawn); they now share vragarmor.mdl's (the worn suit's: makeModel).
qmodel_t* skinSource(const char* name)
{
    const char* hash = ZA_STRSTR(name, "#plate");
    if (!hash)
    {
        return nullptr;
    }
    char base[MAX_QPATH];
    q_strlcpy(base, name, za::min(sizeof(base), static_cast<za::SizeT>(hash - name) + 1));
    return knownWearer(base) ? Mod_ForName(skinModelName, false) : nullptr;
}

unsigned char* derivedFile(const char* name, unsigned int* path_id)
{
    const char* hash = ZA_STRSTR(name, "#plate");
    if (!hash)
    {
        return nullptr;
    }
    char base[MAX_QPATH];
    q_strlcpy(base, name, za::min(sizeof(base), static_cast<za::SizeT>(hash - name) + 1));
    const int piece = Q_atoi(hash + 6);
    // ("<model>#plate<piece>h<half>s<axis>": a split half, halfModel's)
    const char*  halfAt = ZA_STRCHR(hash + 6, 'h');
    const int    half   = halfAt ? Q_atoi(halfAt + 1) : -1;
    const char*  axisAt = halfAt ? ZA_STRCHR(halfAt, 's') : nullptr;
    const int    axis   = axisAt ? Q_atoi(axisAt + 1) : 0;
    const Shell* s      = knownWearer(base) ? serverShell(base) : nullptr;
    if (!s || piece < 0 || piece >= NumPieces)
    {
        return nullptr;
    }
    const PlateFrame pf       = plateFrameOf(*s, piece);
    unsigned int     skinPath = 0;
    byte*            skin     = pf.ok ? COM_LoadMallocFile(skinModelName, &skinPath) : nullptr;
    if (!skin)
    {
        return nullptr;
    }
    const za::SizeT skinSize = static_cast<za::SizeT>(com_filesize);
    int             hdr[3]   = {0, 0, 0}; // numskins, width, height
    ZA_MEMCPY(hdr, skin + 48, sizeof(hdr));
    const za::SizeT skinBytes = static_cast<za::SizeT>(hdr[0]) *
                                (4u + static_cast<za::SizeT>(hdr[1]) * static_cast<za::SizeT>(hdr[2]));
    if (skinSize < 84u + skinBytes || hdr[0] <= 0)
    {
        VR_HeapFree(skin);
        return nullptr;
    }
    // A half: its triangles and their vertices alone, round its own middle (plateWhere 6 / 7 puts it there).
    za::Vector<int> halfTris;
    glm::vec3       mid = pf.mid;
    glm::vec3       cutNormal{0.f};
    const bool      split = half >= 0 && splitHalf(*s, piece, axis, half, halfTris, mid, &cutNormal);
    if (half >= 0)
    {
        // (developer 1: each half's line, its normal in the body's rest space: the cuirass down the middle +-y)
        Con_DPrintf("agarmor: %s: %s, %d triangles, its line's normal %.2f %.2f %.2f\n",
                    name,
                    split ? "a half" : "no split (whole)",
                    count(halfTris),
                    cutNormal.x,
                    cutNormal.y,
                    cutNormal.z);
    }
    za::Vector<char> used(s->verts.size(), split ? 0 : 1);
    za::Vector<char> triUsed(s->tris.size() / 3u, split ? 0 : 1);
    for (const int i : halfTris)
    {
        at(triUsed, i / 3) = 1;
        for (int k = 0; k < 3; k++)
        {
            at(used, at(s->tris, i + k)) = 1;
        }
    }
    // Its vertices in its own frame (rest -> the frame's axes, round its middle).
    za::Vector<int>       map(s->verts.size(), -1);
    za::Vector<glm::vec3> local;
    za::Vector<glm::vec2> st;
    glm::vec3             lo{1e9f}, hi{-1e9f};
    for (int v = 0; v < count(s->verts); v++)
    {
        if (at(s->verts, v).piece == piece && at(used, v))
        {
            at(map, v)        = count(local);
            const glm::vec3 q = glm::transpose(pf.rest) * (at(s->verts, v).p - mid);
            local.pushBack(q);
            st.pushBack(at(s->verts, v).st);
            lo = glm::min(lo, q);
            hi = glm::max(hi, q);
        }
    }
    za::Vector<int> tris;
    for (int i = 0; i + 2 < count(s->tris); i += 3)
    {
        if (at(map, at(s->tris, i)) >= 0 && at(triUsed, i / 3))
        {
            tris.pushBack(at(map, at(s->tris, i)));
            tris.pushBack(at(map, at(s->tris, s->body.nativeFlip ? i + 2 : i + 1)));
            tris.pushBack(at(map, at(s->tris, s->body.nativeFlip ? i + 1 : i + 2)));
        }
    }
    const glm::vec3  scale = glm::max((hi - lo) / 255.f, glm::vec3{1e-4f});
    za::Vector<byte> f;
    putWord(f, IDPOLYHEADER);
    putWord(f, ALIAS_VERSION);
    for (int i = 0; i < 3; i++)
    {
        putFloat(f, scale[i]);
    }
    for (int i = 0; i < 3; i++)
    {
        putFloat(f, lo[i]);
    }
    putFloat(f, glm::length(glm::max(glm::abs(lo), glm::abs(hi))));
    for (int i = 0; i < 3; i++)
    {
        putFloat(f, 0.f);
    }
    putWord(f, hdr[0]);
    putWord(f, hdr[1]);
    putWord(f, hdr[2]);
    putWord(f, count(local));
    putWord(f, count(tris) / 3);
    putWord(f, 1);
    putWord(f, 0); // synctype
    putWord(f, 0); // flags
    putFloat(f, 8.f);
    for (za::SizeT i = 0; i < skinBytes; i++)
    {
        f.pushBack(skin[84 + i]);
    }
    VR_HeapFree(skin);
    for (const glm::vec2& t : st)
    {
        putWord(f, 0);
        putWord(f, za::clamp(static_cast<int>(t.x), 0, hdr[1] - 1));
        putWord(f, za::clamp(static_cast<int>(t.y), 0, hdr[2] - 1));
    }
    for (int i = 0; i + 2 < count(tris); i += 3)
    {
        putWord(f, 1);
        putWord(f, at(tris, i));
        putWord(f, at(tris, i + 1));
        putWord(f, at(tris, i + 2));
    }
    putWord(f, 0); // a single frame
    const byte box[8] = {0, 0, 0, 0, 255, 255, 255, 0};
    for (byte b : box)
    {
        f.pushBack(b);
    }
    for (int i = 0; i < 16; i++)
    {
        f.pushBack(static_cast<byte>(i < 5 ? "plate"[i] : 0));
    }
    for (const glm::vec3& q : local)
    {
        for (int i = 0; i < 3; i++)
        {
            f.pushBack(static_cast<byte>(za::clamp(static_cast<int>((q[i] - lo[i]) / scale[i] + 0.5f), 0, 255)));
        }
        f.pushBack(0);
    }
    byte* out = static_cast<byte*>(VR_HeapMalloc(f.size()));
    ZA_MEMCPY(out, f.data(), f.size());
    com_filesize = static_cast<int>(f.size());
    if (path_id)
    {
        *path_id = skinPath;
    }
    return out;
}

namespace
{
// ---- vr_agarmor_split_check: every split half's geometry as its model has it (archive/ROUND24.md, "Armour halves'
// geometry") ---- Each half model derivedFile makes, read back: its edges (by place, as quantised) each used twice and
// wound against each other (closed, no face turned in), one island (its plates no further apart than splitCheckNear),
// no triangle (but those no higher than its step, drawn as lines) thinner than splitCheckLeast (4 sqrt3 area over the
// squared edges summed: 1 equilateral) unless the whole plate has one as thin (a hero plate's long lip: within
// splitCheckSlack of the whole's thinnest, as its own quantising moves it), none of its islands a thin strip (its
// second spread at least splitCheckStrip of its first), and no plate torn along its triangles.
constexpr float splitCheckNear  = 0.6f;
constexpr float splitCheckLeast = 0.05f;
constexpr float splitCheckSlack = 0.5f;
constexpr float splitCheckStrip = 0.2f;

struct SplitStats
{
    int   tris{0}, islands{0}, open{0}, flipped{0}, slivers{0}, flat{0};
    float worstQ{1.f}, thinnest{1.f};
    float worstLong{0.f}, worstArea{0.f}; // (the thinnest triangle's longest edge and its area)
};

[[nodiscard]] int readInt(const unsigned char* f, za::SizeT at)
{
    int v = 0;
    ZA_MEMCPY(&v, f + at, sizeof(v));
    return v;
}

[[nodiscard]] bool measureModel(const unsigned char* f, za::SizeT size, SplitStats& st)
{
    st = SplitStats{};
    if (size < 84u)
    {
        return false;
    }
    glm::vec3 scale, lo;
    ZA_MEMCPY(&scale, f + 8, sizeof(scale));
    ZA_MEMCPY(&lo, f + 20, sizeof(lo));
    const int       numSkins = readInt(f, 48), w = readInt(f, 52), h = readInt(f, 56), numVerts = readInt(f, 60),
                    numTris = readInt(f, 64);
    const za::SizeT trisAt  = 84u +
                              static_cast<za::SizeT>(numSkins) *
                                  (4u + static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h)) +
                              static_cast<za::SizeT>(numVerts) * 12u;
    const za::SizeT vertsAt = trisAt + static_cast<za::SizeT>(numTris) * 16u + 28u;
    if (numVerts <= 0 || numTris <= 0 || vertsAt + static_cast<za::SizeT>(numVerts) * 4u > size)
    {
        return false;
    }
    // (welded by place: the quantised bytes)
    za::Vector<int>       weld(static_cast<za::SizeT>(numVerts), 0);
    za::Vector<glm::vec3> p(static_cast<za::SizeT>(numVerts), glm::vec3{0.f});
    for (int v = 0; v < numVerts; v++)
    {
        const unsigned char* b = f + vertsAt + static_cast<za::SizeT>(v) * 4u;
        at(p, v) = lo + scale * glm::vec3{static_cast<float>(b[0]), static_cast<float>(b[1]), static_cast<float>(b[2])};
        at(weld, v) = v;
        for (int u = 0; u < v; u++)
        {
            const unsigned char* c = f + vertsAt + static_cast<za::SizeT>(u) * 4u;
            if (at(weld, u) == u && c[0] == b[0] && c[1] == b[1] && c[2] == b[2])
            {
                at(weld, v) = u;
                break;
            }
        }
    }
    EdgeMap uses, turn;
    uses.init(numTris * 3);
    turn.init(numTris * 3);
    za::Vector<int> parent(static_cast<za::SizeT>(numVerts), 0);
    for (int v = 0; v < numVerts; v++)
    {
        at(parent, v) = at(weld, v);
    }
    st.tris = numTris;
    for (int t = 0; t < numTris; t++)
    {
        int idx[3];
        for (int k = 0; k < 3; k++)
        {
            idx[k] = za::clamp(readInt(f, trisAt + static_cast<za::SizeT>(t) * 16u + 4u + static_cast<za::SizeT>(k) * 4u),
                               0,
                               numVerts - 1);
        }
        const glm::vec3 a = at(p, idx[0]), b = at(p, idx[1]), c = at(p, idx[2]);
        const float     area    = 0.5f * glm::length(glm::cross(b - a, c - a));
        const float     sq      = glm::dot(b - a, b - a) + glm::dot(c - b, c - b) + glm::dot(a - c, a - c);
        const float     q       = sq > 1e-12f ? 6.92820323f * area / sq : 0.f;
        const float     longest = ZA_MATH_SQRTF(
            za::max(glm::dot(b - a, b - a), za::max(glm::dot(c - b, c - b), glm::dot(a - c, a - c))));
        // (flat: no higher than the model's step across its longest edge, drawn as a line: a bevel's lip the bytes flattened)
        const bool flat = 2.f * area < longest * za::max(scale.x, za::max(scale.y, scale.z));
        st.flat += flat ? 1 : 0;
        st.slivers += !flat && q < splitCheckLeast ? 1 : 0;
        if (!flat && q < st.worstQ)
        {
            st.worstQ    = q;
            st.worstArea = area;
            st.worstLong = longest;
        }
        for (int k = 0; k < 3; k++)
        {
            const int e0 = at(weld, idx[k]), e1 = at(weld, idx[(k + 1) % 3]);
            if (e0 == e1)
            {
                continue;
            }
            bool fresh   = false;
            int& n       = uses.get(e0, e1, fresh);
            n            = fresh ? 1 : n + 1;
            int& d       = turn.get(e0, e1, fresh);
            d            = (fresh ? 0 : d) + (e0 < e1 ? 1 : -1);
            const int r0 = splitRoot(parent, e0), r1 = splitRoot(parent, e1);
            at(parent, r1) = r0;
        }
    }
    for (za::SizeT i = 0; i < uses.keys.size(); i++)
    {
        if (uses.keys[i] == ~0ull)
        {
            continue;
        }
        st.open += (uses.vals[i] & 1) != 0 ? 1 : 0;
        bool      fresh = false;
        const int e0 = static_cast<int>(uses.keys[i] & 0xffffffffull), e1 = static_cast<int>(uses.keys[i] >> 32u);
        st.flipped += uses.vals[i] == 2 && turn.get(e0, e1, fresh) != 0 ? 1 : 0;
    }
    // Its islands: the runs its triangles join, joined again where they come within splitCheckNear.
    for (int v = 0; v < numVerts; v++)
    {
        for (int u = 0; u < v; u++)
        {
            if (at(weld, u) == u && at(weld, v) == v && splitRoot(parent, u) != splitRoot(parent, v) &&
                glm::length(at(p, u) - at(p, v)) < splitCheckNear)
            {
                at(parent, splitRoot(parent, v)) = splitRoot(parent, u);
            }
        }
    }
    for (int v = 0; v < numVerts; v++)
    {
        if (at(weld, v) != v || splitRoot(parent, v) != v)
        {
            continue;
        }
        st.islands++;
        // (its spread: its vertices' covariance's two strongest ways)
        glm::vec3 c{0.f};
        int       n = 0;
        for (int u = 0; u < numVerts; u++)
        {
            const bool on = at(weld, u) == u && splitRoot(parent, u) == v;
            c += on ? at(p, u) : glm::vec3{0.f};
            n += on ? 1 : 0;
        }
        c /= static_cast<float>(za::max(n, 1));
        glm::mat3 cov{0.f};
        for (int u = 0; u < numVerts; u++)
        {
            const glm::vec3 d = at(weld, u) == u && splitRoot(parent, u) == v ? at(p, u) - c : glm::vec3{0.f};
            cov += glm::outerProduct(d, d);
        }
        const glm::vec3 e1    = splitPrincipal(cov, glm::normalize(glm::vec3{0.3f, 0.5f, 1.f}));
        const float     l1    = glm::dot(e1, cov * e1);
        const glm::mat3 rest2 = cov - l1 * glm::outerProduct(e1, e1);
        const glm::vec3 e2    = splitPrincipal(rest2,
                                               geom::safeNormalize(glm::cross(e1, glm::vec3{0.3f, 1.f, 0.2f}),
                                                                   glm::vec3{0.f, 1.f, 0.f}));
        const float     l2    = glm::dot(e2, rest2 * e2);
        st.thinnest           = za::min(st.thinnest, l1 > 1e-8f ? ZA_MATH_SQRTF(za::max(l2, 0.f) / l1) : 0.f);
    }
    return true;
}

[[nodiscard]] bool measureNamed(const char* name, SplitStats& st)
{
    unsigned char* f = derivedFile(name, nullptr);
    if (!f)
    {
        return false;
    }
    const bool ok = measureModel(f, static_cast<za::SizeT>(com_filesize), st);
    VR_HeapFree(f);
    return ok;
}

constexpr const char* splitCheckModels[] =
    {"progs/vrgrunt.mdl", "progs/vrenforcer.mdl", "progs/vrknight.mdl", "progs/vrhknight.mdl", "progs/vrbody.mdl"};

// vr_agarmor_split_check [model | all] [verbose]: each piece's two halves, split either way (vr_agarmor_split_<kind>'s
// 0 and 1), as their models have them; ends on "agarmor split check: N passed, M failed".
void splitCheck_f()
{
    const bool all     = Cmd_Argc() < 2 || !q_strcasecmp(Cmd_Argv(1), "all");
    const bool verbose = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) != 0;
    int        passed = 0, failed = 0;
    for (const char* m : splitCheckModels)
    {
        if (!all && q_strcasecmp(m, Cmd_Argv(1)))
        {
            continue;
        }
        const Shell* s = serverShell(m);
        if (!s)
        {
            Con_Printf("agarmor split check: FAIL %s: no shell\n", m);
            failed++;
            continue;
        }
        for (int piece = 0; piece < NumPieces; piece++)
        {
            char name[MAX_QPATH];
            q_snprintf(name, sizeof(name), "%s#plate%d", m, piece);
            SplitStats whole;
            if (piece == Helmet || !plateFrameOf(*s, piece).ok || !measureNamed(name, whole))
            {
                continue;
            }
            for (int axis = 0; axis < 2; axis++)
            {
                SplitStats h[2];
                bool       made = true;
                for (int half = 0; half < 2; half++)
                {
                    q_snprintf(name, sizeof(name), "%s#plate%dh%ds%d", m, piece, half, axis);
                    made = measureNamed(name, h[half]) && made;
                }
                SplitInfo       info;
                za::Vector<int> tris;
                glm::vec3       mid;
                (void)splitHalf(*s, piece, axis, 0, tris, mid, nullptr, &info);
                bool ok = made && h[0].tris + h[1].tris == whole.tris && info.big == 0;
                for (const SplitStats& x : h)
                {
                    ok = ok && x.open == 0 && x.flipped == 0 && x.islands == 1 && x.thinnest >= splitCheckStrip &&
                         (x.worstQ >= splitCheckLeast || x.worstQ >= splitCheckSlack * whole.worstQ);
                }
                (ok ? passed : failed)++;
                if (!ok || verbose)
                {
                    Con_Printf(
                        "agarmor split check: %s %s piece %d axis %d: whole %d tris (open %d, slivers %d, flat %d, islands %d, "
                        "worst %.3f); plates %d, torn %d, most vertices %d\n",
                        ok ? "PASS" : "FAIL",
                        m,
                        piece,
                        axis,
                        whole.tris,
                        whole.open,
                        whole.slivers,
                        whole.flat,
                        whole.islands,
                        whole.worstQ,
                        info.runs,
                        info.big,
                        info.biggest);
                    for (int half = 0; half < 2; half++)
                    {
                        Con_Printf(
                            "agarmor split check:   half %d: %d tris, open %d, flipped %d, islands %d, slivers %d, flat %d, worst %.3f, "
                            "(%.2f long, area %.4f), thinnest %.2f\n",
                            half,
                            h[half].tris,
                            h[half].open,
                            h[half].flipped,
                            h[half].islands,
                            h[half].slivers,
                            h[half].flat,
                            h[half].worstQ,
                            h[half].worstLong,
                            h[half].worstArea,
                            h[half].thinnest);
                    }
                }
            }
        }
    }
    qvr::testkit::verdict("agarmor split check", passed, failed);
}
} // namespace

void init()
{
    beastarmour::init(); // (the beasts' armour: vr_beastarmour_info)
    Cmd_AddCommand("vr_agarmor_split_check", splitCheck_f);
    Cmd_AddCommand("vr_agarmor_info", info_f);
    Cmd_AddCommand("vr_agarmor_dump", dumpShells);
    Cmd_AddCommand("vr_player_plates_info", view::platesInfo_f);
    Cmd_AddCommand("vr_player_plates_model_check", view::platesModelCheck_f);
    Cmd_AddCommand("vr_body_light_check", view::bodyLightCheck_f);
    Cmd_AddCommand("vr_agarmor_rebuild", rebuild_f);
    Cmd_AddCommand("vr_agarmor_set", set_f);
    registerChecks();
    Cmd_AddCommand("vr_agarmor_bridge_check", bridgeCheck_f);
    Cmd_AddCommand("vr_agarmor_bridge_stats", bridgeStats_f);
    Cmd_AddCommand("vr_agarmor_bridge_bench", bridgeBench_f);
    Cmd_AddCommand("vr_agarmor_headcam", headcam_f);
}

} // namespace qvr::agarmor
