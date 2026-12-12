// vr_seatsync.cpp -- splitsync (docs/vr-port/SPLITSCREEN.md section 39): vr_seat_sync_test, the other players' state as
// every seat sees it (Misc/quakevr/seat_sync_test.sh). Flatscreen, a local game with seat 2 joined by a mock pad:
//   wounds  (his items 9, 10) seat 1 and seat 2 hurt each other (a player's blow, PvP) and a grunt between them is hurt:
//           every seat draws every player's wounds (its own body's, its copies of the others') and the grunt's
//   armour  (his item 1) armoured grunts in front of both seats: one gibbed alive, one killed and its corpse gibbed, one
//           killed and its head popped: no seat draws any of their plates after (none frozen where it died)
//   rope    (his item 3) seat 1 climbs a rope (vrropes) while seat 2 watches: seat 2's copy of him rises as his own
//           body does, frame by frame (his pelvis sways with his hands: the copy is held to that, not the server's line)
//   armfloat, armblast, armseat, armdebris (his item 1: the suit standing where an armoured grunt died; armseat the
//           cause: each seat's pass drew the last seat's relinked plates), seatfire (each seat's +attack fires)
//   flatlegs  (flatanimsync) seat 2 kicks, stomps and sweeps facing seat 1: seat 1's copy of him moves the leg as his own
// Verdict "seat_sync_test: N passed, M failed".

#include "q_types.h"
#include "vr_seat.hpp"

#include "vr_agarmor.hpp"
#include "vr_avatar.hpp"
#include "vr_bodyaction.hpp"
#include "vr_box3d.hpp"
#include "common.h"
#include "net.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_hitmodel.hpp"
#include "vr_mpavatar.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_testkit.hpp"
#include "vr_view.hpp"
#include "vr_wounds.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

extern "C" void IN_MockPad(int k, qboolean on);


namespace qvr::seat
{
namespace
{
enum class Mode
{
    Wounds,
    Armour,
    Rope,
    ArmFloat,
    ArmBlast,
    ArmDebris,
    ArmSeat,
    SeatFire,
    Zones,
    WoundMatch,
    FlatLegs
};

constexpr int syncPad      = 0;    // the mock pad that joins seat 2
constexpr int giveUpFrames = 1440; // a stage's give-up (20 s of game time): a FAIL "timed out"
constexpr int ropeSamples  = 160;  // frames of the climb sampled (over two seconds)
// units: a frame's rise of seat 2's copy of the climber and of the climber's own body are at most this far apart
// (measured 0.18: the copy's eased move onto the server's holds and its coordinates' sixteenths; the copy stepping up
// the rope, splitsync's fault, was over 1)
constexpr float ropeStepApart = 0.3f;

struct SyncTest
{
    testkit::Tally tally;
    bool           on        = false;
    Mode           mode      = Mode::Wounds;
    int            stage     = 0;
    int            frames    = 0;
    int            grunt[4]  = {0, 0, 0, 0}; // the grunts spawned (entity numbers)
    int            pieces[4] = {0, 0, 0, 0};
    // the rope: the samples of the climb (seat 2's copy of seat 1's body, the server's seat 1, seat 1's own body)
    int   samples = 0;
    float copyZ[ropeSamples]{};
    float serverZ[ropeSamples]{};
    float ownZ[ropeSamples]{};
    float startZ       = 0.f;
    float health       = 0.f;          // seat 2's player's before seat 1's shot
    float shells       = 0.f;          // seat 1's player's before it
    int   lastFlags[4] = {0, 0, 0, 0}; // armfloat: what each seat drew on each grunt (agarmor::drawnFlags) last frame
} syncTest;                            // seat-shared: a test's own state

bool check(const bool ok, const char* what)
{
    if (syncTest.tally.check(ok, "seat_sync_test", what))
    {
        Con_Printf("seat_sync_test: PASS %s\n", what);
    }
    return ok;
}

void next()
{
    syncTest.stage++;
    syncTest.frames = 0;
}

void finish()
{
    Cbuf_AddText("seat 1 -forward; seat 1 -lookup\n");
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(syncPad, false);
    syncTest.on = false;
    syncTest.tally.verdict("seat_sync_test");
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] int seatsyncSlotOf(const int s)
{
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if (svs.clients[i].active && svs.clients[i].netconnection && NET_QSocketLocalSeat(svs.clients[i].netconnection) == s)
        {
            return i;
        }
    }
    return -1;
}

[[nodiscard]] edict_t* playerOf(const int s)
{
    const int slot = seatsyncSlotOf(s);
    return slot >= 0 ? svs.clients[slot].edict : nullptr;
}

[[nodiscard]] int entOf(const int s)
{
    const edict_t*        e = playerOf(s);
    const progs::ServerVm vm;
    return e ? NUM_FOR_EDICT(const_cast<edict_t*>(e)) : 0;
}

// Seat `s`'s drawn copy of player `ent` (its body, hands), or its own body and hands when `ent` is its own player.
bool targetsIn(const int s, const int ent, entity_t* out[3])
{
    const Scope in(at(s));
    if (ent == cl.viewentity)
    {
        view::woundTargets(out);
        return out[0] != nullptr;
    }
    bool doll = false;
    return mpavatar::woundTargets(ent, out, doll) && out[0];
}

// Whether seat `s` draws player `ent`'s body (its own, or its copy of him) with a wound mask.
[[nodiscard]] bool woundedIn(const int s, const int ent)
{
    entity_t* t[3]{};
    if (!targetsIn(s, ent, t))
    {
        return false;
    }
    const Scope in(at(s));
    return wounds::shownMask(t[0]) >= 0;
}

// Whether seat `s` draws entity `num` (a monster) with a wound mask.
[[nodiscard]] bool entityWoundedIn(const int s, const int num)
{
    const Scope in(at(s));
    return num > 0 && num < cl.num_entities && wounds::shownMask(&cl_entities[num]) >= 0;
}

// QC's T_Damage of `target` by `attacker` (vr_hurt's way: its wound and gore broadcast).
void damage(edict_t* target, edict_t* attacker, const float amount)
{
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("T_Damage");
    if (!fn || !target || !attacker)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(target);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(target);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(attacker);
    G_INT(OFS_PARM2)       = EDICT_TO_PROG(attacker);
    G_FLOAT(OFS_PARM3)     = amount;
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}

// QC's VR_Decap_Arm on `num`: this frame's blow at its head beheads it (a sword's swing).
void armDecap(const int num)
{
    const progs::ServerVm vm;
    edict_t*              e  = num > 0 && sv.active && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    const func_t          fn = progs::findFunction("VR_Decap_Arm");
    edict_t*              by = playerOf(0);
    if (!fn || !e || !by)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(by);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(by);
    for (int k = 0; k < 3; k++)
    {
        G_VECTOR(OFS_PARM2)[k] = e->v.origin[k] + (k == 2 ? e->v.maxs[2] - 4.f : 0.f);
        G_VECTOR(OFS_PARM3)[k] = k == 0 ? 300.f : 0.f;
    }
    G_FLOAT(OFS_PARM4) = 1.f; // (QVR_DECAP_SWING)
    PR_ExecuteProgram(fn);
}

// A grunt spawned `ahead` units in front of seat 1's player, `side` units to his right, facing him.
int spawnGrunt(const float ahead, const float side)
{
    const edict_t* p = playerOf(0);
    if (!p)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const float           yaw = glm::radians(p->v.angles[1]);
    const glm::vec3       fwd{za::cos(yaw), za::sin(yaw), 0.f}, right{za::sin(yaw), -za::cos(yaw), 0.f};
    const glm::vec3       at = glm::vec3{p->v.origin[0], p->v.origin[1], p->v.origin[2]} + fwd * ahead + right * side;
    edict_t*              e  = box3d::spawnClass("monster_army", at, glm::vec3{0.f, p->v.angles[1] + 180.f, 0.f});
    return e ? NUM_FOR_EDICT(const_cast<edict_t*>(e)) : 0;
}

[[nodiscard]] edict_t* serverEnt(const int num)
{
    const progs::ServerVm vm;
    return sv.active && num > 0 && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
}

// A grunt gibbed (its edict freed, or its model no longer the grunt's: its head) or still alive.
[[nodiscard]] bool gibbed(const int num)
{
    const edict_t*        e = serverEnt(num);
    const progs::ServerVm vm;
    return !e || e->free || !ZA_STRSTR(PR_GetString(e->v.model), "grunt");
}

[[nodiscard]] bool alive(const int num)
{
    const edict_t* e = serverEnt(num);
    return e && !e->free && e->v.health > 0.f;
}

// The places: seat 2 put `ahead` units in front of seat 1, facing him (wounds, armour: both see the grunts and each other).
void faceEachOther(const float ahead)
{
    const edict_t* p = playerOf(0);
    if (!p)
    {
        return;
    }
    const float yaw = glm::radians(p->v.angles[1]);
    Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f 0 %.1f 0; seat 2 noclip\n",
                    p->v.origin[0] + za::cos(yaw) * ahead,
                    p->v.origin[1] + za::sin(yaw) * ahead,
                    p->v.origin[2],
                    p->v.angles[1] + 180.f));
}

// Seat `s` looks at player `target`'s chest (three quarters up his box) from his own eyes. (seatsync: on e1m1 seat 2
// stands 4 units lower than seat 1, 112 units off: seat 1's level look went 0.09 units over the top of his box, so the
// crosshair was on the wall behind him and the shotgun's pellets, sent at what the crosshair is on, passed his ear.)
void lookAtChest(const int s, const edict_t* target)
{
    const edict_t* p = playerOf(s);
    if (!p || !target)
    {
        return;
    }
    const glm::vec3 eye{p->v.origin[0], p->v.origin[1], p->v.origin[2] + p->v.view_ofs[2]};
    const glm::vec3 chest{target->v.origin[0],
                          target->v.origin[1],
                          target->v.origin[2] + glm::mix(target->v.mins[2], target->v.maxs[2], 0.75f)};
    const glm::vec3 d = chest - eye;
    const Scope     in(at(s));
    cl.viewangles[PITCH] = -glm::degrees(za::atan2(d.z, glm::length(glm::vec2{d.x, d.y}))); // (Quake's: down is positive)
    cl.viewangles[YAW] = glm::degrees(za::atan2(d.y, d.x));
}

// ---- woundmatch (splitfix3, his item 1) ------------------------------------------------------------------------------
constexpr int   matchGrid    = 64;   // the masks compared on a grid this fine over the skin (their own sizes differ)
constexpr int   matchTexel   = 24;   // a texel this red or charred (of 255) is wounded
constexpr float matchOverlap = 0.9f; // the share of the wounded cells both seats have, of those either has

// `e`'s drawn mask (wounds::shownBlood) as cells of a matchGrid square over its skin: wounded or not. False: no mask.
[[nodiscard]] bool woundCells(const entity_t* e, za::Vector<unsigned char>& cells, int& layer)
{
    za::Vector<unsigned char> texels;
    int                       w = 0, h = 0;
    cells.clear();
    cells.resize(static_cast<za::SizeT>(matchGrid * matchGrid), 0);
    if (!e || !wounds::shownBlood(e, texels, w, h, layer) || w <= 0 || h <= 0)
    {
        return false;
    }
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            if (texels[static_cast<za::SizeT>(y * w + x)] >= matchTexel)
            {
                cells[static_cast<za::SizeT>((y * matchGrid / h) * matchGrid + x * matchGrid / w)] = 1;
            }
        }
    }
    return true;
}

// Seat 1's and seat 2's drawings of the same thing compared: the same wounded cells (the same wounds in the same places).
void matchOne(const entity_t* a, const entity_t* b, const char* what)
{
    za::Vector<unsigned char> ca, cb;
    int                       la = -1, lb = -1;
    const bool                ha = woundCells(a, ca, la), hb = woundCells(b, cb, lb);
    int                       both = 0, either = 0;
    for (za::SizeT i = 0; i < ca.size(); i++)
    {
        both += ca[i] && cb[i] ? 1 : 0;
        either += ca[i] || cb[i] ? 1 : 0;
    }
    const float overlap = either > 0 ? static_cast<float>(both) / static_cast<float>(either) : 0.f;
    check(ha && hb && either > 0 && overlap >= matchOverlap,
          va("%s: the same wounds in both seats (cells %d of %d shared, %.2f; masks %d %d)",
             what,
             both,
             either,
             static_cast<double>(overlap),
             la,
             lb));
}

void matchWounds(const int ea, const int eb, const int grunt)
{
    entity_t* a[3]{};
    entity_t* b[3]{};
    if (targetsIn(1, eb, a) && targetsIn(0, eb, b))
    {
        matchOne(a[0], b[0], "seat 2's player (his own body; seat 1's copy of him)");
    }
    if (targetsIn(0, ea, a) && targetsIn(1, ea, b))
    {
        matchOne(a[0], b[0], "seat 1's player (his own body; seat 2's copy of him)");
    }
    const entity_t* g1 = nullptr;
    const entity_t* g2 = nullptr;
    {
        const Scope in(at(0));
        g1 = grunt > 0 && grunt < cl.num_entities ? &cl_entities[grunt] : nullptr;
    }
    {
        const Scope in(at(1));
        g2 = grunt > 0 && grunt < cl.num_entities ? &cl_entities[grunt] : nullptr;
    }
    matchOne(g1, g2, "the grunt");
}

// ---- wounds ----------------------------------------------------------------------------------------------------------
void woundsStage()
{
    SyncTest& t  = syncTest;
    const int ea = entOf(0), eb = entOf(1);
    switch (t.stage)
    {
        case 2:
            faceEachOther(112.f);
            next();
            return;
        case 3:
        {
            // (both seats draw each other's copy: the copies' wounds are painted on them as drawn)
            entity_t* x[3]{};
            if (t.frames < 36 || !targetsIn(0, eb, x) || !targetsIn(1, ea, x))
            {
                return;
            }
            Cbuf_AddText("vr_flat_holsters 0; seat 1 impulse 154\n"); // (the shotguns into the hands: split21_test's way)
            lookAtChest(0, playerOf(1)); // (seat 2 has stood on his floor since stage 2: aimed at, not looked level at)
            next();
            return;
        }
        case 4:
            if (t.frames < 36)
            {
                return;
            }
            // PvP (his item 10): seat 1 shoots seat 2 (a real shot at his chest: the pellets' wounds) ...
            t.health = playerOf(1) ? playerOf(1)->v.health : 0.f;
            t.shells = playerOf(0) ? playerOf(0)->v.ammo_shells : 0.f;
            if (const edict_t* a = playerOf(0); a && playerOf(1))
            {
                Con_Printf("seat_sync_test: seat 1 at %.0f %.0f %.0f looking %.0f %.0f, weapon %.0f; seat 2 at %.0f %.0f %.0f\n",
                           a->v.origin[0],
                           a->v.origin[1],
                           a->v.origin[2],
                           a->v.v_angle[0],
                           a->v.v_angle[1],
                           a->v.weapon,
                           playerOf(1)->v.origin[0],
                           playerOf(1)->v.origin[1],
                           playerOf(1)->v.origin[2]);
            }
            Cbuf_AddText("seat 1 +attack\n");
            next();
            return;
        case 5:
            if (t.frames < 6)
            {
                return;
            }
            Cbuf_AddText("seat 1 -attack\n");
            // ... seat 2 strikes seat 1 (a player's blow), and a grunt is struck
            damage(playerOf(0), playerOf(1), 8.f);
            t.grunt[0] = spawnGrunt(56.f, 40.f);
            check(t.grunt[0] > 0, "a grunt spawned beside them");
            next();
            return;
        case 6:
            if (t.frames < 12)
            {
                return;
            }
            damage(serverEnt(t.grunt[0]), playerOf(0), 6.f);
            next();
            return;
        case 7:
            if (t.frames < 72) // (vr_wounds_budget_wait's spread over the frames, half a second: one second's wait)
            {
                return;
            }
            check(playerOf(1) && playerOf(1)->v.health < t.health,
                  va("seat 1's shot hit seat 2 (health %.0f -> %.0f; seat 1's shells %.0f -> %.0f)",
                     static_cast<double>(t.health),
                     static_cast<double>(playerOf(1) ? playerOf(1)->v.health : 0.f),
                     static_cast<double>(t.shells),
                     static_cast<double>(playerOf(0) ? playerOf(0)->v.ammo_shells : 0.f)));
            check(woundedIn(0, ea), "seat 1 draws its own body wounded");
            check(woundedIn(0, eb), "seat 1 draws seat 2's player wounded (its copy of him)");
            check(woundedIn(1, eb), "seat 2 draws its own body wounded");
            check(woundedIn(1, ea), "seat 2 draws seat 1's player wounded (its copy of him)");
            check(entityWoundedIn(0, t.grunt[0]), "seat 1 draws the grunt wounded");
            check(entityWoundedIn(1, t.grunt[0]), "seat 2 draws the grunt wounded");
            if (t.mode == Mode::WoundMatch)
            {
                matchWounds(ea, eb, t.grunt[0]);
            }
            finish();
            return;
        default:
            finish();
            return;
    }
}

// ---- armour ----------------------------------------------------------------------------------------------------------
void armourStage()
{
    SyncTest& t = syncTest;
    switch (t.stage)
    {
        case 2:
            next();
            return;
        case 3:
        {
            if (t.frames < 2)
            {
                return;
            }
            const edict_t* p = playerOf(0);
            if (!p)
            {
                return;
            }
            const float yaw = glm::radians(p->v.angles[1]); // (seat 2 behind seat 1, looking the same way: both see them)
            Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f 0 %.1f 0; seat 2 noclip\n",
                            p->v.origin[0] - za::cos(yaw) * 48.f,
                            p->v.origin[1] - za::sin(yaw) * 48.f,
                            p->v.origin[2],
                            p->v.angles[1]));
            for (int i = 0; i < 4; i++)
            {
                t.grunt[i] = spawnGrunt(i < 3 ? 160.f : 220.f, i < 3 ? -64.f + 64.f * static_cast<float>(i) : 32.f);
                // (the beheaded one with no helmet: a helmet stops the head's cut, vr_agarmor_helmet_head)
                Cbuf_AddText(va("vr_agarmor_set %d 3 %d\n", t.grunt[i], i == 3 ? 1021 : 1023));
            }
            next();
            return;
        }
        case 4:
        {
            // every grunt's plates drawn by both seats
            bool all = true;
            for (int i = 0; i < 4; i++)
            {
                for (int s = 0; s < 2; s++)
                {
                    t.pieces[i] = agarmor::drawnPieces(s, t.grunt[i]);
                    all         = all && t.pieces[i] > 0;
                }
            }
            if (!all)
            {
                return;
            }
            check(true, "both seats draw the four armoured grunts' plates");
            next();
            return;
        }
        case 5:
        {
            // (blows a frame until done: the plates stop or soften each, vr_agarmor_rule) the first gibbed alive, the
            // next two killed (corpses), the last killed by a beheading blow (his item 1: popped, dismembered)
            const bool done0 = gibbed(t.grunt[0]), dead1 = !alive(t.grunt[1]), dead2 = !alive(t.grunt[2]),
                       dead3 = !alive(t.grunt[3]);
            if (done0 && dead1 && dead2 && dead3)
            {
                next();
                return;
            }
            damage(done0 ? nullptr : serverEnt(t.grunt[0]), playerOf(0), 300.f);
            damage(dead1 ? nullptr : serverEnt(t.grunt[1]), playerOf(0), 30.f);
            damage(dead2 ? nullptr : serverEnt(t.grunt[2]), playerOf(0), 30.f);
            if (!dead3)
            {
                armDecap(t.grunt[3]);
                damage(serverEnt(t.grunt[3]), playerOf(0), 30.f);
            }
            return;
        }
        case 6:
            if (t.frames < 72)
            {
                return;
            }
            if (!gibbed(t.grunt[1]))
            {
                damage(serverEnt(t.grunt[1]), playerOf(0), 300.f); // the corpse gibbed
                return;
            }
            next();
            return;
        case 7:
            if (t.frames < 72)
            {
                return;
            }
            for (int i = 0; i < 2; i++)
            {
                for (int s = 0; s < 2; s++)
                {
                    const int left = agarmor::drawnPieces(s, t.grunt[i]);
                    if (!check(left == 0,
                               va("seat %d draws none of grunt %d's plates once it is gibbed (%s; drawn %d)",
                                  s + 1,
                                  i + 1,
                                  i == 0 ? "alive" : "its corpse",
                                  left)))
                    {
                        edict_t*                   e = serverEnt(t.grunt[i]);
                        const progs::ServerVm      vm;
                        const progs::FieldOffsets& f = progs::fields();
                        const Scope                in(at(s));
                        const entity_t&            ce = cl_entities[t.grunt[i]];
                        Con_Printf("seat_sync_test: grunt %d (entity %d): server %s model %s type %.0f mask %.0f; seat %d draws %s\n",
                                   i + 1,
                                   t.grunt[i],
                                   e && !e->free ? PR_GetString(e->v.classname) : "(free)",
                                   e && !e->free ? PR_GetString(e->v.model) : "-",
                                   e && f.vr_ar_type >= 0 ? progs::fieldFloat(e, f.vr_ar_type) : -1.f,
                                   e && f.vr_ar_mask >= 0 ? progs::fieldFloat(e, f.vr_ar_mask) : -1.f,
                                   s + 1,
                                   ce.model ? ce.model->name : "-");
                    }
                }
            }
            for (int i = 2; i < 4; i++)
            {
                for (int s = 0; s < 2; s++)
                {
                    // (a dead body keeps the plates it had; drawn on its body as the body is: the authored rig's model)
                    const char* model = "";
                    const int   left  = agarmor::drawnPieces(s, t.grunt[i], &model);
                    check(left > 0 && ZA_STRSTR(model, "#rig2"),
                          va("seat %d draws grunt %d's plates left on its dead body (%s): pieces %d on its body's model (%d chars)",
                             s + 1,
                             i + 1,
                             i == 2 ? "killed" : "beheaded",
                             left,
                             static_cast<int>(ZA_STRLEN(model))));
                }
            }
            {
                const char* model = "";
                check(agarmor::drawnPieces(0, t.grunt[2], &model) > 0, "the killed grunt's corpse keeps its plates");
            }
            Cbuf_AddText("screenshot\n"); // (both tiles, the dead bodies' plates: scratch/splitsync_armour.png)
            next();
            return;
        case 8:
            if (t.frames < 6)
            {
                return;
            }
            finish();
            return;
        default:
            finish();
            return;
    }
}

// ---- armfloat (his item 1: the whole suit standing where it died, the body lying) ------------------------------------
// QC function `name`(e, by, at, vel, f4, f5) with `self` seat 1's player: its float result (0 none).
float callQc(const char* name, const int num, const glm::vec3& at, const glm::vec3& vel, const float f4, const float f5)
{
    const progs::ServerVm vm;
    edict_t*              e  = num > 0 && sv.active && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    edict_t*              by = playerOf(0);
    const func_t          fn = progs::findFunction(name);
    if (!fn || !e || e->free || !by)
    {
        return 0.f;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(by);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(by);
    for (int k = 0; k < 3; k++)
    {
        G_VECTOR(OFS_PARM2)[k] = at[k];
        G_VECTOR(OFS_PARM3)[k] = vel[k];
    }
    G_FLOAT(OFS_PARM4) = f4;
    G_FLOAT(OFS_PARM5) = f5;
    PR_ExecuteProgram(fn);
    return G_FLOAT(OFS_RETURN);
}

// VR_Limb_Arm on a leg of grunt `num` (a point at its thigh, by VR_Limb_At), a revolver slug's pop: this frame's lethal
// hit pops it off. False: no limb there.
bool armLimb(const int num)
{
    edict_t*              e = serverEnt(num);
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("VR_Limb_At");
    if (!e || e->free || !fn)
    {
        return false;
    }
    for (const float side : {6.f, -6.f, 0.f})
    {
        const glm::vec3 p{e->v.origin[0], e->v.origin[1] + side, e->v.origin[2] - 10.f};
        pr_global_struct->time = qcvm->time;
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        for (int k = 0; k < 3; k++)
        {
            G_VECTOR(OFS_PARM1)[k] = p[k];
        }
        PR_ExecuteProgram(fn);
        const float joint = G_FLOAT(OFS_RETURN);
        if (joint >= 0.f)
        {
            return callQc("VR_Limb_Arm", num, p, glm::vec3{300.f, 0.f, 0.f}, 12.f /* QVR_DECAP_REVOLVER */, joint) != 0.f;
        }
    }
    return false;
}

// The grunts: 0 a leg popped by its killing shot (alive), 1 knocked down (an active ragdoll) then killed, 2 knocked
// down then gibbed, 3 beheaded alive. After: no seat draws plates on a body that is a ragdoll with other bones than its
// ragdoll's (drawnOffRagdoll: the suit standing where it died).
void armFloatStage()
{
    SyncTest& t = syncTest;
    switch (t.stage)
    {
        case 2:
        {
            if (t.frames < 36)
            {
                return;
            }
            const edict_t* p = playerOf(0);
            if (!p)
            {
                return;
            }
            const float yaw = glm::radians(p->v.angles[1]); // (seat 2 behind seat 1, looking the same way)
            Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f 0 %.1f 0; seat 2 noclip\n",
                            p->v.origin[0] - za::cos(yaw) * 48.f,
                            p->v.origin[1] - za::sin(yaw) * 48.f,
                            p->v.origin[2],
                            p->v.angles[1]));
            for (int i = 0; i < 4; i++)
            {
                t.grunt[i] = spawnGrunt(i < 3 ? 160.f : 220.f, i < 3 ? -64.f + 64.f * static_cast<float>(i) : 32.f);
                // (the popped and beheaded ones: the cuirass alone, no plate on the limb nor a helmet to stop the cut)
                Cbuf_AddText(va("vr_agarmor_set %d 3 %d\n", t.grunt[i], i == 0 || i == 3 ? 1 : 1023));
            }
            next();
            return;
        }
        case 3:
        {
            bool all = true;
            for (int i = 0; i < 4; i++)
            {
                all = all && agarmor::drawnPieces(0, t.grunt[i]) > 0 && agarmor::drawnPieces(1, t.grunt[i]) > 0;
            }
            if (!all)
            {
                return;
            }
            callQc("VR_Knockdown_Start", t.grunt[1], glm::vec3{0.f}, glm::vec3{0.f}, 0.f, 0.f);
            callQc("VR_Knockdown_Start", t.grunt[2], glm::vec3{0.f}, glm::vec3{0.f}, 0.f, 0.f);
            next();
            return;
        }
        case 4:
        {
            if (t.frames < 36) // (the knocked down ones fall)
            {
                return;
            }
            const bool d0 = !alive(t.grunt[0]), d1 = !alive(t.grunt[1]), d2 = gibbed(t.grunt[2]), d3 = !alive(t.grunt[3]);
            if (d0 && d1 && d2 && d3)
            {
                next();
                return;
            }
            if (!d0)
            {
                (void)armLimb(t.grunt[0]);
                damage(serverEnt(t.grunt[0]), playerOf(0), 30.f);
            }
            damage(d1 ? nullptr : serverEnt(t.grunt[1]), playerOf(0), 30.f);
            damage(d2 ? nullptr : serverEnt(t.grunt[2]), playerOf(0), 300.f);
            if (!d3)
            {
                armDecap(t.grunt[3]);
                damage(serverEnt(t.grunt[3]), playerOf(0), 30.f);
            }
            return;
        }
        case 5:
        {
            // (each frame for 18 s, past the ragdolls' settling: one frame drawn off its ragdoll is one too many)
            for (int i = 0; i < 4; i++)
            {
                const int flags = agarmor::drawnFlags(0, t.grunt[i]) | agarmor::drawnFlags(1, t.grunt[i]) << 4;
                if (t.frames > 1 && flags == t.lastFlags[i])
                {
                    continue;
                }
                t.lastFlags[i]          = flags;
                const edict_t*        e = serverEnt(t.grunt[i]);
                const progs::ServerVm vm;
                Con_Printf(
                    "seat_sync_test: frame %d grunt %d: server health %.0f model %s; seat 1 flags %d pieces %d, seat 2 flags %d "
                    "pieces %d\n",
                    t.frames,
                    i + 1,
                    e && !e->free ? e->v.health : 0.f,
                    e && !e->free ? PR_GetString(e->v.model) : "(free)",
                    agarmor::drawnFlags(0, t.grunt[i]),
                    agarmor::drawnPieces(0, t.grunt[i]),
                    agarmor::drawnFlags(1, t.grunt[i]),
                    agarmor::drawnPieces(1, t.grunt[i]));
            }
            for (int i = 0; i < 4; i++)
            {
                for (int s = 0; s < 2; s++)
                {
                    const int off = agarmor::drawnOffRagdoll(s, t.grunt[i]);
                    if (off && !t.pieces[i])
                    {
                        Con_Printf("seat_sync_test: seat %d draws grunt %d's plates %d off its ragdoll (frame %d)\n",
                                   s + 1,
                                   i + 1,
                                   off,
                                   t.frames);
                    }
                    t.pieces[i] |= off;
                }
            }
            if (t.frames < 1300)
            {
                return;
            }
            const char* how[4] = {"a leg popped by its killing shot",
                                  "knocked down, then killed",
                                  "knocked down, then gibbed",
                                  "beheaded"};
            for (int i = 0; i < 4; i++)
            {
                check(t.pieces[i] == 0,
                      va("grunt %d (%s): no seat draws its plates off its ragdoll (%d)", i + 1, how[i], t.pieces[i]));
            }
            Cbuf_AddText("screenshot\n");
            next();
            return;
        }
        case 6:
            if (t.frames < 6)
            {
                return;
            }
            finish();
            return;
        default:
            finish();
            return;
    }
}

// ---- rope ------------------------------------------------------------------------------------------------------------
void ropeStage()
{
    SyncTest& t  = syncTest;
    const int ea = entOf(0);
    switch (t.stage)
    {
        case 2:
            // (mp_test.py ropeclimb's places on vrropes: the climber facing north, the watcher behind him)
            Cbuf_AddText(
                "vr_climb_stamina 0; seat 1 setpos 200 -300 24 0 90 0; seat 1 noclip; "
                "seat 2 setpos 200 -520 24 0 90 0; seat 2 noclip\n");
            next();
            return;
        case 3:
            if (t.frames < 36)
            {
                return;
            }
            Cbuf_AddText("vr_rope_spawn 0 480\n");
            next();
            return;
        case 4:
            if (t.frames < 36)
            {
                return;
            }
            t.startZ = playerOf(0) ? playerOf(0)->v.origin[2] : 0.f;
            Cbuf_AddText("seat 1 +forward; seat 1 +lookup\n");
            next();
            return;
        case 5:
        {
            // (on the rope and climbing: the server has him 24 units up; then the samples)
            const edict_t* p = playerOf(0);
            if (!p || p->v.origin[2] - t.startZ < 24.f)
            {
                return;
            }
            entity_t* copy[3]{};
            entity_t* own[3]{};
            if (!targetsIn(1, ea, copy) || !targetsIn(0, ea, own))
            {
                return;
            }
            t.copyZ[t.samples]   = copy[0]->origin[2];
            t.ownZ[t.samples]    = own[0]->origin[2];
            t.serverZ[t.samples] = p->v.origin[2];
            if (++t.samples < ropeSamples)
            {
                return;
            }
            Cbuf_AddText("seat 1 -forward; seat 1 -lookup\n");
            // Each one's steps a frame: their mean, and how far the most uneven one is from it.
            const auto steps = [](const float* z, float& mean, float& worst)
            {
                mean  = (z[ropeSamples - 1] - z[0]) / static_cast<float>(ropeSamples - 1);
                worst = 0.f;
                for (int i = 1; i < ropeSamples; i++)
                {
                    worst = za::max(worst, za::abs((z[i] - z[i - 1]) - mean));
                }
            };
            float cm = 0.f, cw = 0.f, sm = 0.f, sw = 0.f, om = 0.f, ow = 0.f;
            steps(t.copyZ, cm, cw);
            steps(t.serverZ, sm, sw);
            steps(t.ownZ, om, ow);
            Con_Printf(
                "seat_sync_test: climb steps a frame: server mean %.3f worst off %.3f; seat 1's own body mean %.3f worst off %.3f; "
                "seat 2's copy mean %.3f worst off %.3f\n",
                static_cast<double>(sm),
                static_cast<double>(sw),
                static_cast<double>(om),
                static_cast<double>(ow),
                static_cast<double>(cm),
                static_cast<double>(cw));
            // (seatsync) What is sampled is each body's pelvis, and a climber's own pelvis sways with his hands: the lower
            // hand stretches to 14 units under his eyes and takes the trunk a unit down and back with it, then lets go and
            // the trunk is back in two frames (every 16 frames here; 0.85 a frame over his mean, in his own body as he draws
            // it). That is his pose, not the copy's lag: the copy is held to his own body's step, frame by frame.
            float apart = 0.f;
            for (int i = 1; i < ropeSamples; i++)
            {
                apart = za::max(apart, za::abs((t.copyZ[i] - t.copyZ[i - 1]) - (t.ownZ[i] - t.ownZ[i - 1])));
            }
            if (apart > ropeStepApart)
            {
                Con_Printf("seat_sync_test: the steps (his own body's, the copy's):");
                for (int i = 1; i < ropeSamples; i++)
                {
                    Con_Printf(" %.1f %.1f,",
                               static_cast<double>(t.ownZ[i] - t.ownZ[i - 1]),
                               static_cast<double>(t.copyZ[i] - t.copyZ[i - 1]));
                }
                Con_Printf("\n");
            }
            check(cm > 0.3f, va("seat 2's copy of seat 1 rises with him (%.2f a frame)", static_cast<double>(cm)));
            check(apart <= ropeStepApart,
                  va("seat 2's copy of seat 1 climbs as smoothly as his own body: a frame's step at most %.2f off his own's (its "
                     "most uneven step %.2f off its mean, his own body's %.2f, the server's %.2f)",
                     static_cast<double>(apart),
                     static_cast<double>(cw),
                     static_cast<double>(ow),
                     static_cast<double>(sw)));
            finish();
            return;
        }
        default:
            finish();
            return;
    }
}

// ---- armblast (armfloat, the coordinator's lead 1): seat 1's real rockets at armoured grunts
// --------------------------- Seat 1's main hand fires `fnName` (W_FireRocket, W_FireGrenade: the weapon's own missile,
// its touch and blast), as its trigger would.
void fireFrom(const char* fnName)
{
    edict_t*              p = playerOf(0);
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction(fnName);
    if (!fn || !p)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(p);
    G_FLOAT(OFS_PARM0)     = 1.f; // (HAND_MAIN)
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}

// The server's armour mask on `num` (0 none, or freed).
[[nodiscard]] int serverMask(const int num)
{
    edict_t*                   e = serverEnt(num);
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f = progs::fields();
    return e && !e->free && f.vr_ar_mask >= 0 ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_mask)) : 0;
}

// Each frame: pieces a seat draws that the server no longer has on it (stale), or on a ragdolled body with other bones.
void watchPlates(const int count)
{
    SyncTest& t = syncTest;
    for (int i = 0; i < count; i++)
    {
        const int mask = serverMask(t.grunt[i]);
        for (int s = 0; s < 2; s++)
        {
            const int drawn = agarmor::drawnPieces(s, t.grunt[i]);
            const int bad   = (drawn > 0 ? drawn & ~mask : 0) | agarmor::drawnOffRagdoll(s, t.grunt[i]);
            const int flags = agarmor::drawnFlags(s, t.grunt[i]);
            if (bad && !t.pieces[i])
            {
                const edict_t*        e = serverEnt(t.grunt[i]);
                const progs::ServerVm vm;
                Con_Printf("seat_sync_test: seat %d draws grunt %d's plates %d wrongly (server mask %d, flags %d, health %.0f, model %s; frame %d)\n",
                           s + 1,
                           i + 1,
                           bad,
                           mask,
                           flags,
                           e && !e->free ? e->v.health : 0.f,
                           e && !e->free ? PR_GetString(e->v.model) : "(free)",
                           t.frames);
            }
            t.pieces[i] |= bad;
        }
    }
}

void armBlastStage()
{
    SyncTest&     t = syncTest;
    constexpr int n = 4;
    switch (t.stage)
    {
        case 2:
        {
            if (t.frames < 36)
            {
                return;
            }
            const edict_t* p = playerOf(0);
            if (!p)
            {
                return;
            }
            const float yaw = glm::radians(p->v.angles[1]); // (seat 2 behind seat 1, looking the same way)
            Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f 0 %.1f 0; seat 2 noclip\n",
                            p->v.origin[0] - za::cos(yaw) * 48.f,
                            p->v.origin[1] - za::sin(yaw) * 48.f,
                            p->v.origin[2],
                            p->v.angles[1]));
            // (one in the rocket's way, two beside it in its splash, one further off beside the way)
            const float ahead[n] = {170.f, 150.f, 150.f, 260.f}, side[n] = {0.f, 44.f, -44.f, 60.f};
            for (int i = 0; i < n; i++)
            {
                t.grunt[i] = spawnGrunt(ahead[i], side[i]);
                Cbuf_AddText(va("vr_agarmor_set %d 3 1023\n", t.grunt[i]));
            }
            Cbuf_AddText("vr_flat_holsters 0; seat 1 give 7; seat 1 give r 50; seat 1 impulse 7\n");
            next();
            return;
        }
        case 3:
        {
            bool all = true;
            for (int i = 0; i < n; i++)
            {
                all = all && agarmor::drawnPieces(0, t.grunt[i]) > 0 && agarmor::drawnPieces(1, t.grunt[i]) > 0;
            }
            if (!all || t.frames < 72)
            {
                return;
            }
            const edict_t* p = playerOf(0);
            Con_Printf("seat_sync_test: seat 1's weapon %.0f, rockets %.0f\n",
                       p ? p->v.weapon : -1.f,
                       p ? p->v.ammo_rockets : -1.f);
            next();
            return;
        }
        case 4:
        {
            // a rocket every 1.5 s while any is alive (at most 6 s), then 18 s watched
            watchPlates(n);
            bool any = false;
            for (int i = 0; i < n; i++)
            {
                any = any || alive(t.grunt[i]);
            }
            if (any && t.frames < 900 && t.frames % 24 == 1)
            {
                // (the launcher's own missile from seat 1's hand: its flight, touch, blast and gibbing the game's; the
                // flat trigger's reload and draw left out)
                fireFrom(t.frames % 48 == 1 ? "W_FireRocket" : "W_FireGrenade");
            }
            if (t.frames == 900)
            {
                for (int i = 0; i < n; i++)
                {
                    const edict_t*        e = serverEnt(t.grunt[i]);
                    const progs::ServerVm vm;
                    Con_Printf(
                        "seat_sync_test: grunt %d after the rockets (left %.0f): health %.0f model %s mask %d; seat 1 flags %d pieces %d, "
                        "seat 2 flags %d pieces %d\n",
                        i + 1,
                        playerOf(0) ? playerOf(0)->v.ammo_rockets : -1.f,
                        e && !e->free ? e->v.health : 0.f,
                        e && !e->free ? PR_GetString(e->v.model) : "(free)",
                        serverMask(t.grunt[i]),
                        agarmor::drawnFlags(0, t.grunt[i]),
                        agarmor::drawnPieces(0, t.grunt[i]),
                        agarmor::drawnFlags(1, t.grunt[i]),
                        agarmor::drawnPieces(1, t.grunt[i]));
                }
            }
            if (t.frames < 1300)
            {
                return;
            }
            for (int i = 0; i < n; i++)
            {
                check(t.pieces[i] == 0,
                      va("grunt %d (rockets): no seat draws plates it lost or off its ragdoll (%d)", i + 1, t.pieces[i]));
            }
            Cbuf_AddText("screenshot\n");
            next();
            return;
        }
        case 5:
            if (t.frames < 6)
            {
                return;
            }
            finish();
            return;
        default:
            finish();
            return;
    }
}

// ---- armdebris (armfloat2): the plates a kill sheds as debris (vr_ar_debris props), as the server and every seat have
// them Green suits (his screenshot's), shed by: gibbed alive, killed then the corpse gibbed, a leg popped, beheaded.
// Each debris prop must fall from where it was worn (not hang there: the suit standing where it died) and each seat
// must draw it where the server has it.
struct DebrisSeen
{
    int       num  = 0;
    int       born = 0;      // the watch's frame it was first seen
    glm::vec3 from{0.f};     // where it was made
    float     moved   = 0.f; // its furthest from there so far
    float     seatOff = 0.f; // the furthest a seat drew it from the server's place (after its first 0.2 s)
    bool      gone    = false;
};
constexpr int maxDebrisSeen = 96;
struct DebrisWatch
{
    DebrisSeen seen[maxDebrisSeen];
    int        count = 0;
    int        frame = 0;
} debrisWatch; // seat-shared: the test's own state

[[nodiscard]] bool isDebris(edict_t* e)
{
    const progs::ServerVm vm;
    return e && !e->free && !ZA_STRCMP(PR_GetString(e->v.classname), "vr_ar_debris");
}

// Each frame: every vr_ar_debris prop: where it was made, how far it went, and how far each seat draws it from there.
void watchDebris()
{
    DebrisWatch& w = debrisWatch;
    w.frame++;
    for (DebrisSeen& d : w.seen)
    {
        d.gone = d.num > 0 && !isDebris(serverEnt(d.num));
    }
    for (int num = 1; sv.active && num < sv.qcvm.num_edicts; num++)
    {
        edict_t* e = serverEnt(num);
        if (!isDebris(e))
        {
            continue;
        }
        const glm::vec3 pos{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        DebrisSeen*     d = nullptr;
        for (int i = 0; i < w.count; i++)
        {
            d = w.seen[i].num == num && !w.seen[i].gone ? &w.seen[i] : d;
        }
        if (!d)
        {
            if (w.count >= maxDebrisSeen)
            {
                continue;
            }
            d       = &w.seen[w.count++];
            *d      = DebrisSeen{};
            d->num  = num;
            d->born = w.frame;
            d->from = pos;
        }
        d->moved = za::max(d->moved, glm::distance(pos, d->from));
        for (int s = 0; s < 2 && w.frame - d->born > 14; s++)
        {
            const Scope     in(at(s));
            const entity_t* c = num < cl.num_entities ? &cl_entities[num] : nullptr;
            const float off = c && c->model ? glm::distance(glm::vec3{c->origin[0], c->origin[1], c->origin[2]}, pos) : 1e9f;
            d->seatOff = za::max(d->seatOff, off);
        }
    }
}

void armDebrisStage()
{
    SyncTest&     t = syncTest;
    constexpr int n = 4;
    switch (t.stage)
    {
        case 2:
        {
            if (t.frames < 36)
            {
                return;
            }
            const edict_t* p = playerOf(0);
            if (!p)
            {
                return;
            }
            const float yaw = glm::radians(p->v.angles[1]); // (seat 2 behind seat 1, looking the same way)
            Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f 0 %.1f 0; seat 2 noclip\n",
                            p->v.origin[0] - za::cos(yaw) * 48.f,
                            p->v.origin[1] - za::sin(yaw) * 48.f,
                            p->v.origin[2],
                            p->v.angles[1]));
            for (int i = 0; i < n; i++)
            {
                t.grunt[i] = spawnGrunt(i < 3 ? 160.f : 220.f,
                                        i < 3 ? -64.f + 64.f * static_cast<float>(i) : 32.f); // (armfloat's places)
                // (green, the whole suit: his screenshot's; the popped and beheaded ones the cuirass alone, nothing to
                // stop the cut)
                Cbuf_AddText(va("vr_agarmor_set %d 1 %d\n", t.grunt[i], i >= 2 ? 1 : 1023));
            }
            debrisWatch = DebrisWatch{};
            next();
            return;
        }
        case 3:
        {
            bool all = true;
            for (int i = 0; i < n; i++)
            {
                all = all && agarmor::drawnPieces(0, t.grunt[i]) > 0 && agarmor::drawnPieces(1, t.grunt[i]) > 0;
            }
            if (!all)
            {
                return;
            }
            next();
            return;
        }
        case 4:
        {
            // 0 gibbed alive; 1 killed, then its corpse gibbed; 2 a leg popped by its killing shot; 3 beheaded
            watchDebris();
            const bool d0 = gibbed(t.grunt[0]), d1 = gibbed(t.grunt[1]), d2 = !alive(t.grunt[2]), d3 = !alive(t.grunt[3]);
            if (d0 && d1 && d2 && d3)
            {
                next();
                return;
            }
            damage(d0 ? nullptr : serverEnt(t.grunt[0]), playerOf(0), 300.f);
            damage(d1 ? nullptr : serverEnt(t.grunt[1]),
                   playerOf(0),
                   alive(t.grunt[1]) ? 30.f : (t.frames > 36 ? 300.f : 0.f));
            if (!d2)
            {
                (void)armLimb(t.grunt[2]);
                damage(serverEnt(t.grunt[2]), playerOf(0), 30.f);
            }
            if (!d3)
            {
                armDecap(t.grunt[3]);
                damage(serverEnt(t.grunt[3]), playerOf(0), 30.f);
            }
            return;
        }
        case 5:
        {
            watchDebris();
            if (t.frames < 288) // (4 s: every piece fallen and settled)
            {
                return;
            }
            const DebrisWatch& w     = debrisWatch;
            int                still = 0, offSeat = 0;
            for (int i = 0; i < w.count; i++)
            {
                const DebrisSeen& d = w.seen[i];
                const edict_t*    e = d.gone ? nullptr : serverEnt(d.num);
                Con_Printf(
                    "seat_sync_test: debris %d (entity %d, seen from frame %d): made at %.0f %.0f %.0f, moved %.1f at most, "
                    "seats off it by %.1f at most%s\n",
                    i,
                    d.num,
                    d.born,
                    d.from.x,
                    d.from.y,
                    d.from.z,
                    d.moved,
                    d.seatOff,
                    e ? va("; now %.0f %.0f %.0f", e->v.origin[0], e->v.origin[1], e->v.origin[2]) : " (gone)");
                still += d.moved < 4.f ? 1 : 0;
                offSeat += d.seatOff > 8.f ? 1 : 0;
            }
            check(w.count >= 6, va("the kills shed plates as debris (%d)", w.count));
            check(still == 0, va("every shed plate falls from where it was worn (%d of %d stayed)", still, w.count));
            check(offSeat == 0,
                  va("every seat draws every shed plate where the server has it (%d of %d off)", offSeat, w.count));
            Cbuf_AddText("screenshot\n");
            next();
            return;
        }
        case 6:
            if (t.frames < 6)
            {
                return;
            }
            finish();
            return;
        default:
            finish();
            return;
    }
}

// ---- armseat (armfloat2: the cause) ----------------------------------------------------------------------------------
// Seat 1 faces two green-suited grunts, seat 2 looks the other way (sees none). Every seat reads the server and relinks
// before any seat is drawn: a relink's plate entities that the next seat's relink rebuilt were drawn in seat 1's pass
// as seat 2's (none: past the count, unposed, the suit standing in its rest pose where the body's entity is). One is
// killed by a leg popped, one gibbed. Seat 1's and seat 2's passes must draw only plates their own relink made.
void armSeatStage()
{
    SyncTest&     t = syncTest;
    constexpr int n = 2;
    switch (t.stage)
    {
        case 2:
        {
            if (t.frames < 36)
            {
                return;
            }
            const edict_t* p = playerOf(0);
            if (!p)
            {
                return;
            }
            const float yaw = glm::radians(p->v.angles[1]); // (seat 2 behind seat 1, looking back)
            Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f 0 %.1f 0; seat 2 noclip\n",
                            p->v.origin[0] - za::cos(yaw) * 48.f,
                            p->v.origin[1] - za::sin(yaw) * 48.f,
                            p->v.origin[2],
                            p->v.angles[1] + 180.f));
            for (int i = 0; i < n; i++)
            {
                t.grunt[i] = spawnGrunt(160.f, -32.f + 64.f * static_cast<float>(i));
                Cbuf_AddText(va("vr_agarmor_set %d 1 %d\n", t.grunt[i], i == 0 ? 1 : 1023));
            }
            next();
            return;
        }
        case 3:
        {
            bool all = true;
            for (int i = 0; i < n; i++)
            {
                all = all && agarmor::drawnPieces(0, t.grunt[i]) > 0;
            }
            if (!all || t.frames < 36)
            {
                return;
            }
            Con_Printf("seat_sync_test: seat 2 draws plates on the grunts: %d %d (it looks away)\n",
                       agarmor::drawnPieces(1, t.grunt[0]),
                       agarmor::drawnPieces(1, t.grunt[1]));
            t.health = static_cast<float>(agarmor::strayDraws(0));
            t.shells = static_cast<float>(agarmor::strayDraws(1));
            next();
            return;
        }
        case 4:
        {
            // 0 a leg popped by its killing shot; 1 gibbed alive
            const bool d0 = !alive(t.grunt[0]), d1 = gibbed(t.grunt[1]);
            if (d0 && d1)
            {
                next();
                return;
            }
            if (!d0)
            {
                (void)armLimb(t.grunt[0]);
                damage(serverEnt(t.grunt[0]), playerOf(0), 30.f);
            }
            damage(d1 ? nullptr : serverEnt(t.grunt[1]), playerOf(0), 300.f);
            return;
        }
        case 5:
        {
            if (t.frames < 216) // (3 s: the body down, its ragdoll settled)
            {
                return;
            }
            const int s1 = agarmor::strayDraws(0) - static_cast<int>(t.health),
                      s2 = agarmor::strayDraws(1) - static_cast<int>(t.shells);
            Con_Printf(
                "seat_sync_test: stray plate draws since the grunts were seen: seat 1 %d, seat 2 %d; seat 1 draws pieces %d on the "
                "popped one\n",
                s1,
                s2,
                agarmor::drawnPieces(0, t.grunt[0]));
            check(s1 == 0 && s2 == 0,
                  va("each seat's pass draws only the plates its own relink made (strays: seat 1 %d, seat 2 %d)", s1, s2));
            Cbuf_AddText("screenshot\n");
            next();
            return;
        }
        case 6:
            if (t.frames < 6)
            {
                return;
            }
            finish();
            return;
        default:
            finish();
            return;
    }
}

// ---- seatfire (armfloat2, lead 5: armfloat's `seat 1 +attack` with the rocket launcher fired nothing)
// ---------------- Each seat in turn holds the rocket launcher (vr_flat_holsters 0, impulse 7) and holds `+attack` for
// a second: a rocket leaves (its rockets go down). Seat 1 (the keyboard's), then seat 2 (the pad's).
void seatFireStage()
{
    SyncTest& t = syncTest;
    const int s = t.stage < 6 ? 0 : 1; // (stages 2-5 seat 1, 6-9 seat 2)
    edict_t*  p = playerOf(s);
    switch (t.stage)
    {
        case 2:
        case 6:
            // (immersive reloading: a launcher given is empty, and flat play's R alone loads it (vr_flat_autoreload 0,
            // his default): +attack clicks empty ("empty click: hand 1, weapon 10"). The armfloat harness's gap: here
            // the empty gun loads itself on the click.)
            Cbuf_AddText(
                va("vr_flat_holsters 0; vr_flat_autoreload 1; seat %d vr_flat_autoreload 1; seat %d give 7; seat %d give r 50; "
                   "seat %d impulse 7\n",
                   s + 1,
                   s + 1,
                   s + 1,
                   s + 1));
            t.samples = 0;
            next();
            return;
        case 3:
        case 7:
            if (t.frames < 72) // (the launcher drawn)
            {
                return;
            }
            t.shells = p ? p->v.ammo_rockets : 0.f;
            Con_Printf("seat_sync_test: seat %d's weapon %.0f, rockets %.0f before +attack\n",
                       s + 1,
                       p ? p->v.weapon : -1.f,
                       t.shells);
            Cbuf_AddText(va("seat %d +attack\n", s + 1));
            next();
            return;
        case 4:
        case 8:
        {
            // (a rocket of his in flight: the launcher fired; at most 5 s, the reload's trip first)
            for (int num = 1; p && sv.active && num < sv.qcvm.num_edicts && t.samples == 0; num++)
            {
                edict_t*              m = serverEnt(num);
                const progs::ServerVm vm;
                t.samples = m && !m->free && m->v.owner == EDICT_TO_PROG(p) &&
                                    !ZA_STRCMP(PR_GetString(m->v.classname), "missile")
                                ? num
                                : 0;
            }
            if (t.frames < 360 && t.samples == 0)
            {
                return;
            }
            Cbuf_AddText(va("seat %d -attack\n", s + 1));
            Con_Printf("seat_sync_test: seat %d's rockets %.0f after %d frames of +attack (rocket entity %d)\n",
                       s + 1,
                       p ? p->v.ammo_rockets : -1.f,
                       t.frames,
                       t.samples);
            check(t.samples > 0,
                  va("seat %d's +attack fires the rocket launcher (a rocket after %d frames)", s + 1, t.frames));
            t.samples = 0;
            next();
            return;
        }
        case 5:
            if (t.frames < 36)
            {
                return;
            }
            next();
            return;
        case 9:
            finish();
            return;
        default:
            finish();
            return;
    }
}

// ---- zones (splitfix3, his item 6) ------------------------------------------------------------------------------------
// The bot's player slot entity (impulse 100's: a player edict no client has), 0 none.
[[nodiscard]] int botEnt()
{
    const progs::ServerVm vm; // (isBot reads the server's edicts)
    for (int slot = 0; sv.active && slot < svs.maxclients; slot++)
    {
        if (server::isBot(slot))
        {
            return slot + 1;
        }
    }
    return 0;
}

// The zones seat `s`'s pass drew on player `ent` last frame (hitmodel::playerZonesDrawn, each seat's), 0 none.
[[nodiscard]] int zonesIn(const int s, const int ent)
{
    const Scope in(at(s));
    int         count = 0;
    glm::vec3   head{0.f};
    return ent > 0 && hitmodel::playerZonesDrawn(ent, count, head) ? count : 0;
}

void zonesStage()
{
    SyncTest& t  = syncTest;
    const int ea = entOf(0), eb = entOf(1);
    switch (t.stage)
    {
        case 2:
            faceEachOther(112.f);
            next();
            return;
        case 3:
        {
            entity_t* x[3]{};
            if (t.frames < 36 || !targetsIn(0, eb, x) || !targetsIn(1, ea, x))
            {
                return;
            }
            Cbuf_AddText("seat 1 impulse 100; vr_debug_hitzones 1\n"); // (a bot beside them; Debug > Show Hit Zones)
            next();
            return;
        }
        case 4:
            if (t.frames < 72)
            {
                return;
            }
            Cbuf_AddText("screenshot\n"); // (both tiles with the zones on: for his review)
            next();
            return;
        case 5:
        {
            if (t.frames < 3)
            {
                return;
            }
            const int bot = botEnt();
            check(bot > 0, va("a bot joined (entity %d)", bot));
            const int za = zonesIn(0, eb), zb = zonesIn(1, ea), ba = zonesIn(0, bot), bb = zonesIn(1, bot);
            check(za > 0, va("seat 1 draws seat 2's player's hit zones (%d)", za));
            check(zb > 0, va("seat 2 draws seat 1's player's hit zones (%d)", zb));
            check(ba > 0, va("seat 1 draws the bot's hit zones (%d)", ba));
            check(bb > 0, va("seat 2 draws the bot's hit zones (%d)", bb));
            check(zonesIn(0, ea) == 0 && zonesIn(1, eb) == 0, "no seat draws its own player's zones (its own view)");
            Cbuf_AddText("vr_debug_hitzones 0\n");
            finish();
            return;
        }
        default:
            finish();
            return;
    }
}

// ---- flatlegs (flatanimsync, his words 2026-12-01: "Kick, leg sweep, and stomp do not seem to be synchronized in
// splitscreen, they are not seen from the other player") -------------------------------------------------------------
// Seat 2 faces seat 1, 64 units ahead, and kicks, stomps (looking down) and sweeps (crouched), each from rest. Every
// frame of each: seat 2's own body's ankles off its pelvis and seat 1's copy of seat 2's; each leg's farthest from
// where it started, and every frame's place. Checks per action: seat 2's own body moves a leg (the action ran: its body
// action's kind), and seat 1's copy moves it the same way: as far, and frame by frame where seat 2's own is, within
// legsTolerance units (the copy trails the actor by a server message: the best of legsMaxLag frames' lags). Before
// flatanimsync the copy stood still: no other player saw a kick.
constexpr float legsTolerance = 6.f;  // units between the copy's ankle and the actor's own, frame by frame
constexpr int   legsFrames    = 240;  // frames of each action recorded (its press to legsAfter past its end)
constexpr int   legsMaxLag    = 12;   // the copy's lag behind the actor tried (frames)
constexpr float legsMoved     = 10.f; // the actor's own ankle moves at least this (the action ran)
constexpr int   legsAfter     = 36;   // frames watched after seat 2's action ends (the copy's message trails it)

struct LegsAction
{
    const char* name;
    const char* setup; // seat 2's, from rest facing seat 1 (pitch: setpos's)
    float       pitch;
    za::U8      kind;
    za::U8      flag; // a flag its body action carries (0: none)
};
constexpr LegsAction legsActions[] = {
    {"kick", "seat 2 -flatcrouch\n", 0.f, bodyaction::Kick, 0},
    {"stomp", "seat 2 -flatcrouch\n", 80.f, bodyaction::Kick, bodyaction::flagStomp},
    {"sweep", "seat 2 +flatcrouch\n", 0.f, bodyaction::Sweep, 0},
};
constexpr int legsActionCount = static_cast<int>(sizeof(legsActions) / sizeof(legsActions[0]));

struct LegsWatch
{
    int       action  = 0;
    bool      started = false, ended = false, kindSeen = false;
    int       after      = 0;
    bool      restSet[2] = {false, false}; // [0] own, [1] the copy
    glm::vec3 rest[2][2]{};                // [own/copy][leg]: the ankle off the pelvis at the press
    float     most[2][2]{};                // ... its farthest from rest
    glm::vec3 at[2][2]{};                  // ... where it was then (off the pelvis)
    int       n[2] = {0, 0};               // frames recorded
    glm::vec3 path[2][2][legsFrames]{};    // [own/copy][leg][frame]: the ankle off the pelvis
} legs;                                    // seat-shared: a test's own state

// Seat 2's own body (`own`) or seat 1's copy of it: its ankles off its pelvis now. False: not posed.
[[nodiscard]] bool legsNow(const bool own, const int eb, glm::vec3 out[2])
{
    avatar::Skeleton k;
    if (own)
    {
        const Scope in(at(1));
        if (!avatar::skeleton(k))
        {
            return false;
        }
    }
    else if (!avatar::seatOtherSkeleton(0, eb, k))
    {
        return false;
    }
    out[0] = k.ankle[0] - k.pelvis;
    out[1] = k.ankle[1] - k.pelvis;
    return true;
}

void legsSample(const int eb)
{
    for (int w = 0; w < 2; w++)
    {
        glm::vec3 a[2];
        if (!legsNow(w == 0, eb, a))
        {
            continue;
        }
        if (legs.n[w] < legsFrames)
        {
            legs.path[w][0][legs.n[w]] = a[0];
            legs.path[w][1][legs.n[w]] = a[1];
            legs.n[w]++;
        }
        for (int side = 0; side < 2; side++)
        {
            if (!legs.restSet[w])
            {
                legs.rest[w][side] = a[side];
                continue;
            }
            const float d = glm::distance(a[side], legs.rest[w][side]);
            if (d > legs.most[w][side])
            {
                legs.most[w][side] = d;
                legs.at[w][side]   = a[side];
            }
        }
        legs.restSet[w] = true;
    }
}

void legsStage()
{
    SyncTest&  t      = syncTest;
    const int  eb     = entOf(1);
    const int  i      = legs.action;
    const auto action = []
    {
        const Scope in(at(1));
        return bodyaction::local();
    };
    if (t.stage >= 2 && i >= legsActionCount)
    {
        finish();
        return;
    }
    const LegsAction& la = legsActions[za::min(i, legsActionCount - 1)];
    switch (t.stage)
    {
        case 2:
        {
            // From rest: seat 2 64 units ahead of seat 1, facing him, looking `pitch` down (noclip off: on his feet).
            const edict_t* p = playerOf(0);
            if (!p)
            {
                return;
            }
            const float yaw = glm::radians(p->v.angles[1]);
            Cbuf_AddText(la.setup);
            Cbuf_AddText(va("seat 2 setpos %.1f %.1f %.1f %.1f %.1f 0; seat 2 noclip\n",
                            p->v.origin[0] + za::cos(yaw) * 64.f,
                            p->v.origin[1] + za::sin(yaw) * 64.f,
                            p->v.origin[2],
                            la.pitch,
                            p->v.angles[1] + 180.f));
            next();
            return;
        }
        case 3:
            // (settled on his feet, crouched for the sweep, the copy in sight: 1 s of game time)
            if (t.frames < 72 || action().kind != bodyaction::None)
            {
                return;
            }
            legs        = LegsWatch{};
            legs.action = i;
            legsSample(eb); // (the rest: where each ankle is before the press)
            Cbuf_AddText("seat 2 vr_flat_kick_now\n");
            next();
            return;
        case 4:
        {
            const bodyaction::State s = action();
            legs.started              = legs.started || s.kind != bodyaction::None;
            legs.kindSeen = legs.kindSeen || (s.kind == la.kind && (la.flag == 0 || (s.flags & la.flag) != 0));
            legs.ended    = legs.ended || (legs.started && s.kind == bodyaction::None);
            legsSample(eb);
            if (!legs.started && t.frames > 72)
            {
                check(false, va("%s: seat 2's %s never started (vr_flat_kick_now)", la.name, la.name));
                legs.action = i + 1;
                t.stage     = 2;
                t.frames    = 0;
                return;
            }
            if (!legs.ended || ++legs.after < legsAfter)
            {
                return;
            }
            const int   leg = legs.most[0][1] >= legs.most[0][0] ? 1 : 0;
            const float own = legs.most[0][leg], copy = legs.most[1][leg];
            // (the copy's path against the actor's, the copy `lag` frames behind: the worst frame's gap, the best lag's)
            float off = 1e9f;
            int   lag = 0;
            for (int l = 0; l <= legsMaxLag; l++)
            {
                float worst = 0.f;
                for (int f = 0; f + l < za::min(legs.n[0], legs.n[1]); f++)
                {
                    worst = za::max(worst, glm::distance(legs.path[0][leg][f], legs.path[1][leg][f + l]));
                }
                if (worst < off)
                {
                    off = worst;
                    lag = l;
                }
            }
            Con_Printf(
                "seat_sync_test: %s %s leg: own %.1f at %.1f %.1f %.1f\nseat_sync_test: copy %.1f at %.1f %.1f %.1f, %.1f "
                "apart at worst (%d frames late)\n",
                la.name,
                leg ? "right" : "left",
                static_cast<double>(own),
                static_cast<double>(legs.at[0][leg].x),
                static_cast<double>(legs.at[0][leg].y),
                static_cast<double>(legs.at[0][leg].z),
                static_cast<double>(copy),
                static_cast<double>(legs.at[1][leg].x),
                static_cast<double>(legs.at[1][leg].y),
                static_cast<double>(legs.at[1][leg].z),
                static_cast<double>(off),
                lag);
            check(legs.kindSeen,
                  va("%s: seat 2's body action is a %s (bodyaction %s)", la.name, la.name, bodyaction::kindName(la.kind)));
            check(own >= legsMoved,
                  va("%s: seat 2's own body moves its leg (%.1f units, at least %.0f)",
                     la.name,
                     static_cast<double>(own),
                     static_cast<double>(legsMoved)));
            check(legs.restSet[1] && za::abs(copy - own) <= legsTolerance && off <= legsTolerance,
                  va("%s: seat 1 sees seat 2's leg move as seat 2 does (%.1f vs %.1f units; frame by frame %.1f apart at worst, at most %.0f)",
                     la.name,
                     static_cast<double>(copy),
                     static_cast<double>(own),
                     static_cast<double>(off),
                     static_cast<double>(legsTolerance)));
            legs.action = i + 1;
            t.stage     = 2;
            t.frames    = 0;
            if (legs.action >= legsActionCount)
            {
                Cbuf_AddText("seat 2 -flatcrouch\n");
                finish();
            }
            return;
        }
        default:
            finish();
            return;
    }
}

void syncStage()
{
    SyncTest& t = syncTest;
    switch (t.stage)
    {
        case 0:
            if (!sv.active || !signedOn(0) || t.frames < 36)
            {
                return;
            }
            Cbuf_AddText("seat 1 god; seat 1 notarget\n");
            IN_MockPad(syncPad, true);
            Cbuf_AddText(va("seat_join %d\n", syncPad));
            next();
            return;
        case 1:
            if (!signedOn(1) || t.frames < 36)
            {
                return;
            }
            Cbuf_AddText(t.mode == Mode::Wounds || t.mode == Mode::WoundMatch ? "seat 2 notarget\n"
                                                                              : "seat 2 god; seat 2 notarget\n");
            if (t.mode == Mode::Wounds || t.mode == Mode::WoundMatch)
            {
                Cbuf_AddText("seat 1 god 0\n"); // (each takes the other's blow: god mode takes none)
            }
            next();
            return;
        default:
            break;
    }
    switch (t.mode)
    {
        case Mode::Wounds:
            woundsStage();
            return;
        case Mode::Armour:
            armourStage();
            return;
        case Mode::Rope:
            ropeStage();
            return;
        case Mode::ArmFloat:
            armFloatStage();
            return;
        case Mode::ArmBlast:
            armBlastStage();
            return;
        case Mode::ArmDebris:
            armDebrisStage();
            return;
        case Mode::ArmSeat:
            armSeatStage();
            return;
        case Mode::SeatFire:
            seatFireStage();
            return;
        case Mode::Zones:
            zonesStage();
            return;
        case Mode::WoundMatch:
            woundsStage();
            return; // (the same hits, their masks compared)
        case Mode::FlatLegs:
            legsStage();
            return;
    }
}

void syncTest_f()
{
    syncTest         = SyncTest{};
    const char* what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "wounds";
    syncTest.mode    = !ZA_STRCMP(what, "armour")       ? Mode::Armour
                       : !ZA_STRCMP(what, "rope")       ? Mode::Rope
                       : !ZA_STRCMP(what, "armfloat")   ? Mode::ArmFloat
                       : !ZA_STRCMP(what, "armblast")   ? Mode::ArmBlast
                       : !ZA_STRCMP(what, "armdebris")  ? Mode::ArmDebris
                       : !ZA_STRCMP(what, "armseat")    ? Mode::ArmSeat
                       : !ZA_STRCMP(what, "seatfire")   ? Mode::SeatFire
                       : !ZA_STRCMP(what, "zones")      ? Mode::Zones
                       : !ZA_STRCMP(what, "woundmatch") ? Mode::WoundMatch
                       : !ZA_STRCMP(what, "flatlegs")   ? Mode::FlatLegs
                                                        : Mode::Wounds;
    syncTest.on      = true;
    legs             = LegsWatch{};
    Con_Printf("seat_sync_test: %s started (it runs once the map is up)\n", what);
}
} // namespace

void syncTestFrame()
{
    SyncTest& t = syncTest;
    if (!t.on)
    {
        return;
    }
    if (++t.frames > giveUpFrames)
    {
        check(false,
              va("timed out (stage %d; the grunts %d %d %d %d, seat 1 draws pieces %d %d %d %d, seat 2 %d %d %d %d)",
                 t.stage,
                 t.grunt[0],
                 t.grunt[1],
                 t.grunt[2],
                 t.grunt[3],
                 agarmor::drawnPieces(0, t.grunt[0]),
                 agarmor::drawnPieces(0, t.grunt[1]),
                 agarmor::drawnPieces(0, t.grunt[2]),
                 agarmor::drawnPieces(0, t.grunt[3]),
                 agarmor::drawnPieces(1, t.grunt[0]),
                 agarmor::drawnPieces(1, t.grunt[1]),
                 agarmor::drawnPieces(1, t.grunt[2]),
                 agarmor::drawnPieces(1, t.grunt[3])));
        finish();
        return;
    }
    syncStage();
}

void registerSyncCommands()
{
    Cmd_AddCommand("vr_seat_sync_test", syncTest_f);
}

} // namespace qvr::seat
