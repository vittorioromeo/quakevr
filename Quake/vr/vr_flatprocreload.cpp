// vr_flatprocreload.cpp -- see vr_flatprocreload.hpp. Flatscreen play's procedural reload as drawn (flatprocreload; his
// words 2026-11-28: "When pressing the reload button, the off-hand will go back and forth from the pouch to the
// shotgun's shell entry at the bottom, until the shotgun is full or the player cancels the reloading by firing or
// performing a quick melee. The hand holding the shotgun should slightly tilt it ... We should be able to rely on the
// same code paths as VR"; docs/vr-port/FLATPLAY.md, "Reloading"). Since reloadsys (2026-11-28): played from the gun's
// keyframes (vr_reloadsys.hpp, quakevr/data/reloads.txt, the Reload Studio), the shotgun's and the super shotgun's.
//
// The game decides (QC vr_flatreload.qc, "The procedural reload"): R or the empty clip on a gun with a reload here,
// held in one hand, the other empty, with vr_flat_proc_reload on, raises the gun hand's bit in STAT_QVR_FLATRELOAD (16
// the off hand's gun, 32 the main's) instead of the timed trip to the hip, and drops it when the gun is full, the
// reserve out, or the reload is cancelled (a shot, a quick melee, the weapon changed, its own failsafe). This file
// plays the gun's keys while it is up: each key moves the free hand (to its pose, the ammo pouch, the item at its
// destination's mouth or in it, or held) and the gun hand's pose (the tilt that presents the destination) from where
// each was drawn last, over its times and ease; its action at its start (Take: impulse 99 once the hand is at the
// pouch's hotspot, the key waiting for the item in the hand; Insert: the key waiting at its end for the item to go in,
// VR's own port test on the server; Open / Close: impulses 107 / 108, the super shotgun broken open / snapped shut by
// the server); keys whose condition fails (the gun closed, loaded) skipped. The loop's keys repeat while the server's
// reload runs; when it is over (or cancelled) the `finish` keys play. The item going in (gone from the hand, the clip
// up) goes on after the insert's key at once.
//
// The free hand's place at the destination is solved backwards each frame (spotsOf): the item's pose there (the port
// measured on the gun's game pose; the item's turn the reload's, on the gun's) -> the item's place in the hand
// (held::placeInHand, the server's own) -> the hand; the key's offset and turn on top in the gun's frame.
//
// Cancels: a shot of the gun's hand (the server cancels it too: its fire button), a punch or shove (impulse 106; the
// shove's and bash's impulses cancel it on the server), the failsafe: an item at its destination not seated within
// vr_flat_prl_failsafe seconds (a wall, the hand blocked), or nothing taken at the pouch within it (impulse 106, the
// reason printed and kept for the report). The server puts a round still in the hand back in the reserve.
//
// On the move (prlmove): the hand aims the round at the port in the game's frame (the port measured in the game's gun
// hand, the round's place in the hand the server's), the move sends that very port (portNow), and the server's carry
// keeps the round in the hand through the body and the gun (QC VR_Carry_Follow). The drawn free hand rides the drawn
// gun while it takes the item to its destination (attachDrawn), and its fingers take a headset's grip on the item
// (gripShare).
//
// The key-pose lock (vr_flat_prl_lock N: the gun's key N's end pose; -1: vr_flat_prl_scrub's share of one pass through
// its keys, the loop's once): the poses made each frame from the data, so an edit (the studio's) shows at once; the
// server is told nothing. vr_flat_proc_reload_debug 1 prints each step, 2 the gun as drawn each frame (fprl_trace:), 3
// the gaps on the way to the port (fprl_gap:); vr_flatprocreload_report the state and counts; vr_flat_prl_test_miss N
// stops the item N units short of its destination (the tests' blocked port).

#include "vr_game_values.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_hand.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"

#include "vr_api_host.h"
#include "vr_body.hpp"
#include "vr_client.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_revolver.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_hands.hpp"
#include "vr_mem.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatreload.hpp"
#include "vr_flatsight.hpp"
#include "vr_geom.hpp"
#include "vr_held.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_protocol.hpp"
#include "vr_reloadsys.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"

#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::flatprocreload
{

namespace
{

using reloadsys::Action;
using reloadsys::Cond;
using reloadsys::Key;
using reloadsys::Reload;
using reloadsys::Target;

// A pose of the hands off their own: the free hand off its pose (the body's frame: forward, right, up) and its turn
// (its yaw off the body's); the gun hand's turn and move off its own (as applied: mirrored already).
struct Offsets
{
    glm::vec3 handOfs{0.f};
    glm::vec3 handRot{0.f};
    bool      hand{false}; // handOfs / handRot hold a pose (else: the hand at its own)
    glm::vec3 gunRot{0.f};
    glm::vec3 gunOfs{0.f};
};

// The trip (no function-local statics: a named file-scope struct, CODE_STYLE.md).
struct Trip
{
    bool on{false};
    int  weapon{0}; // the gun's reload ID (reloadIdOf: its weapon ID or a variant's; its reload: reloadsys::forWeapon)
    int  key{-1};   // the key playing
    int  gun{HAND_MAIN}; // the gun's hand
    int  free{HAND_OFF}; // the hand that reloads it
    double keyAt{-1e9};  // the key's start (vr_gametime)
    float  t{0.f};       // the free hand's share of the key, before its ease
    float  gt{0.f};      // the gun's
    bool   snap{true};   // take the key's start from the hands as applied last (apply)
    bool fromAsLock{false}; // reloadstudio4: the key's start is the lock's (the keys before it played to their ends, in order)
    int   prevKey{-1}; // reloadstudio4: the key before (-1: none, or never applied) and the shares it got to
    float prevT{0.f}, prevGt{0.f};
    float startOpen{0.f};  // reloadstudio5: the gun's open pose share (before its ease) taken over at the trip's start
    bool  firstKey{false}; // reloadstudio5: the key playing is the trip's first (the grip's let-go goes with it)
    float lookFrom{0.f};   // reloadstudio6: the stance's look on the free hand as the trip started (lookLeave)
    float stanceFrom{0.f}; // reloadstudio6: the stance's share as the key started (stanceLeave)
    int carryFrom{-1}; // reloadfix7: the grip's pin had the free hand as the trip started (1; 0 the stance's look: carryHeld)
    float pinFrom{0.f};    // reloadstudio6: the grip's pin on the free hand as the trip started (PoseSample::fromPin)
    float attachFrom{0.f}; // reloadstudio5: the drawn free hand's share on the drawn gun at the key's start (attachAt)
    Offsets   from;        // the key's start
    Offsets   last;        // the hands as applied last
    bool      takeSent{false}; // impulse 99 went for this key
    double    takeAt{-1e9};
    bool      actionSent{false}; // the key's open / close impulse went
    bool      hadItem{false};    // an item was in the hand since the take
    bool      fireUp{false};     // testdebt3: the gun's trigger let go since the trip began (a press then cancels it)
    bool      measured{false};   // and its place in the hand measured (measureRound)
    bool      atPort{false};     // the insert's push done: waiting for the item to go in
    double    atPortAt{-1e9};
    int       clipAtCarry{0};   // the gun's clip as the item was taken (a round seated: it rose)
    bool      ending{false};    // playing the finish keys
    bool      gunHome{false};   // reloadcancel: a held shot waited its longest: the gun drawn in its own pose (apply)
    bool      holdKnown{false}; // flatfix4: a return the look carries holds the hand on the gun hand (target, Rest) ...
    glm::vec3 holdIn{0.f};      // ... here off the gun hand, in the body's frame (forward, right, up)
    glm::vec3 holdTurn{0.f};    // ... turned so (its yaw off the body's)
    struct Placed               // the hands as the keys placed them last (apply; world)
    {
        glm::vec3 freePos{0.f}, freeRot{0.f}, gunPos{0.f}, gunRot{0.f};
        bool      valid{false};
    } placed;
};

// reloadcancel: a hand's shot held back while a trip's keys turn its gun (sendFire).
struct HeldShot
{
    bool   on{false};      // a press held back
    double at{0.0};        // its press (vr_gametime)
    bool   passing{false}; // it went with the button still down: the button passes as it is until let go
    float  pressDeg{-1.f}; // the shot off the crosshair as it was pressed (degrees; -1 not measured: the report)
    int    weapon{0};      // the gun it was pressed with
};
struct ShotReport // (vr_flatprocreload_report; the tests)
{
    int   held{0};        // shots held back
    int   forced{0};      // of which waited their longest (the gun put back at once)
    float delay{-1.f};    // the last one's wait (s)
    float gunDeg{-1.f};   // the keys' turn of the gun off its own pose as it went (degrees)
    float gunUnits{-1.f}; // and its move (units)
    float shotDeg{-1.f};  // the shot off the crosshair as it went (degrees; -1 not measured)
    float pressDeg{-1.f}; // and as it was pressed
};

struct ProcState
{
    Trip       trip;
    HeldShot   shot[HAND_COUNT];
    ShotReport shots;
    bool       bitUp[2]{false, false}; // the server's procedural bit for each hand's gun, last frame
    int        gunHand{HAND_MAIN};     // the hand whose gun is posed (the trip's, the lock's)
    Offsets    gunNow;                 // the gun as posed this frame (apply; the report)
    glm::vec3 gunShift{0.f}; // reloadfix7: the gun hand's move since the key started, this frame (holdPlace in the lock)
    glm::vec3 tracePouch{
        0.f}; // reloadstudio5: the pouch off the player as a Pouch key last targeted it (body frame; posetrace)
    double lastTime{-1e9};
    // The port as last measured (the gun hand's frame: forward, left, up), and its opening's way.
    glm::vec3 portIn{0.f};
    glm::vec3 faceIn{0.f, 0.f, -1.f};
    bool      portKnown{false};
    // The item's destination as last measured in the same frame (reloadmuzzle): the port, or the revolver's empty chamber's
    // mouth (a taped pair: between two empty chambers', `acrossIn` from the first to the second; else none) and its number.
    glm::vec3 destIn{0.f};
    glm::vec3 acrossIn{0.f};
    int       chamber{-1};
    int       aimed{-1}; // (the chamber the item in the hand was aimed at last: the debug print as it goes in)
    // The magazine seated (a receiver's destination, reloadmags): its middle and its model's axes in the gun hand's frame.
    glm::vec3   seatIn{0.f};
    glm::mat3   seatAxesIn{1.f};
    bool        seatKnown{false};
    float       portGap{-1.f};   // the carried item's distance from its destination as placed (the report; -1 none)
    float       insertGap{-1.f}; // and as the last insert's key reached its end (the studio's success readout)
    float       faceToFree{0.f}; // how much the port's opening faces the free hand (cosine; the report)
    int         trips{0};        // procedural reloads started (the bit seen coming up)
    int         takes{0};        // impulse 99 sent
    int         seated{0};       // items seen going in (gone from the hand, the clip up)
    int         dropped{0};      // carried items gone without the clip rising
    int         cancels{0};
    int         failsafes{0};
    const char* lastCancel{"-"};
    bool        adsWas{false}; // flatfix: the ironsight asked for last frame (its press cancels a trip)
    float       grip{0.f};     // the free hand's fingers on the item (gripShare), before its ease
    glm::vec3   appliedPos{0.f},
        appliedRot{0.f};   // reloadstudio4: the free hand as the keys placed it last (the lock's or the trip's; world)
    glm::vec3 ownPos{0.f}; // reloadstudio6: the free hand's own pose as the keys found it last (world; the posetrace's)
};

// split21: the trip, the item's memories, the drawn gun and the lock are each seat's (seat::Part::FlatProcReload,
// seatState below): each seat's free hand reloads its own gun
[[nodiscard]] ProcState& ps();

// The item as it sits in the free hand (forward, left, up in the hand's frame; its model's axes in the hand's): measured at
// each real take (measureRound, held::placeInHand: the server's own place for it); before one, as measured on the shotgun
// (prlfix, 2026-11-28). The trip's backwards solve and the lock's drawn pair use it.
// reloadmuzzle: `axis` the way it goes in (a launcher's round's nose, a slug's front: +x; the multi-grenade's +z), `across` a
// taped pair's line from one shell to the other (its model's frame); `ref` is a launcher's round's butt too (QC
// VR_Reload_RoundRef).
struct ItemInHand
{
    glm::vec3 at{-0.30f, -0.18f, -1.86f};
    glm::vec3 ref{
        0.f}; // its reference point (a magazine's feed end, the server's well test: view::heldRoundRef) in its model's frame
    glm::mat3 axes{1.f}; // (measured 1, 0, -0.03 / 0, 1, 0 / 0.03, 0, 1: as the hand)
    float     scale{1.f};
    glm::vec3 axis{1.f, 0.f, 0.f};
    glm::vec3 across{0.f}; // (none: a single round)
};
[[nodiscard]] ItemInHand& item();
// Each gun's item as last measured (reloadmags: a magazine sits in the hand unlike a pair), by its reload's weapon;
// `item` is the gun's in hand (useItemOf).
struct ItemMemory
{
    int        weapon[16]{};
    ItemInHand items[16];
    int        count{0};
    int        current{0}; // (the weapon `item` is for)
};
[[nodiscard]] ItemMemory& itemMem();

const char* lockItemModelFor(int weapon);

// reloadstudio2: each gun's item as a real take puts it in the free hand (the server's place for it, measured
// 2026-11-28 with the shipped props: vr_flat_proc_reload_debug's fprl_item_at / _axes lines; the same at every take):
// before a gun's first real take the studio's lock used the shotgun's pair's place for any gun's item, so the hand it
// solved for a magazine sat 1-2 units off the one a real reload solves (his note item 11). A take still measures it
// afresh (a props edit). `at`, `ref`: units; `fwd`, `left`: the item's model axes in the hand's frame.
struct ItemDefault
{
    int       weapon;
    glm::vec3 at, ref, fwd, left;
};
constexpr float   rh = 0.70711f;
const ItemDefault itemDefaults[]{
    {WID_SHOTGUN, {-0.25f, -0.1875f, -1.875f}, {0.f, 0.f, 0.f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}},
    {WID_SUPER_SHOTGUN, {-0.25f, -0.1875f, -1.875f}, {0.f, 0.f, 0.f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}},
    {WID_REVOLVER, {-0.25f, -0.1875f, -1.875f}, {0.f, 0.f, 0.f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}},
    {WID_NAILGUN, {-1.155f, -0.0275f, -1.8425f}, {0.f, 0.f, 1.815f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}},
    {WID_SUPER_NAILGUN, {-1.17f, -0.0315f, -1.6785f}, {0.f, 0.f, 2.115f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}},
    {WID_LIGHTNING, {-1.17f, -0.0315f, -1.6785f}, {0.f, 0.f, 1.62f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}},
    {WID_NAILPISTOL, {-1.87f, 0.275f, -1.815f}, {0.f, 0.f, 1.518f}, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}},
    {WID_GRENADE_LAUNCHER, {-1.7435f, -0.0314f, -2.6227f}, {-2.7207f, 0.f, 0.f}, {rh, 0.f, rh}, {0.f, 1.f, 0.f}},
    {WID_PROXIMITY_GUN, {-1.3938f, 0.0126f, -2.3661f}, {0.f, 0.f, 0.f}, {rh, 0.f, -rh}, {0.f, 1.f, 0.f}},
    {WID_ROCKET_LAUNCHER, {-1.3473f, -0.0384f, -2.315f}, {-3.937f, 0.f, 0.f}, {rh, 0.f, rh}, {0.f, 1.f, 0.f}},
};

// The item before a gun's first real take: its measured default (a taped pair's line from its model, as measureRound finds it).
[[nodiscard]] ItemInHand defaultItemOf(int rid)
{
    const int  weapon = reloadsys::baseWeaponOf(rid); // (reloadnew: a variant's item is its base gun's kind)
    ItemInHand it;
    for (const ItemDefault& d : itemDefaults)
    {
        if (d.weapon != weapon)
        {
            continue;
        }
        it.at   = d.at;
        it.ref  = d.ref;
        it.axes = glm::mat3{d.fwd, d.left, glm::cross(d.fwd, d.left)};
    }
    if (const qmodel_t* m = view::viewModel(lockItemModelFor(weapon)); m && ZA_STRSTR(m->name, "pair"))
    {
        it.across = (m->maxs[1] - m->mins[1]) >= (m->maxs[2] - m->mins[2])
                        ? glm::vec3{0.f, 1.f, 0.f}
                        : glm::vec3{0.f, 0.f, 1.f};
    }
    return it;
}

// `item` made the one measured for `weapon` (its first take not yet seen: its default, defaultItemOf).
void useItemOf(int weapon)
{
    if (itemMem().current == weapon)
    {
        return;
    }
    itemMem().current = weapon;
    item()            = defaultItemOf(weapon);
    for (int i = 0; i < itemMem().count; i++)
    {
        if (itemMem().weapon[i] == weapon)
        {
            item() = itemMem().items[i];
        }
    }
}

// The item just measured kept for `weapon`.
void keepItemOf(int weapon)
{
    itemMem().current = weapon;
    for (int i = 0; i < itemMem().count; i++)
    {
        if (itemMem().weapon[i] == weapon)
        {
            itemMem().items[i] = item();
            return;
        }
    }
    if (itemMem().count < 16)
    {
        itemMem().weapon[itemMem().count]  = weapon;
        itemMem().items[itemMem().count++] = item();
    }
}

// The drawn free hand carried on the drawn gun (attachDrawn): the gun hand's game pose and its drawn pose as last noted
// (noteDrawn), and how much the free hand goes with it (0 at the pouch, 1 bringing the item to its destination and in).
struct DrawnGun
{
    glm::vec3 gamePos{0.f};
    glm::vec3 gameRot{0.f};
    glm::vec3 drawnPos{0.f};
    glm::vec3 drawnRot{0.f};
    int       hand{-1};
    int       frame{-1000};
    float     share{0.f};
};

[[nodiscard]] DrawnGun& dg();

// The key-pose lock (vr_flat_prl_lock; his words 2026-11-28: "please add a way to lock the animation for debug purposes
// in those keyframes so that I can tweak the poses precisely"), generalised to any key of the gun's reload (reloadsys).
struct Lock
{
    bool  on{false};
    int   key{0};      // the key held (from 0), its end pose; or the key the scrub is in
    float t{1.f};      // the scrub's share of that key (1: its end)
    int   shown{-100}; // the lock value last announced
    float lookFrom{0.f}; // reloadstudio6: the stance's look the free hand would have, settled, as the lock came on (lookLeave)
    float   stanceFrom{0.f}; // reloadstudio6: and the stance's own share (stanceLeave)
    int     carryFrom{-1};   // reloadfix7: and whether the grip's pin would have it (carryHeld)
    int     gun{HAND_MAIN};
    int     free{HAND_OFF};
    int     weapon{0};
    bool    pair{false}; // the item drawn in the free hand (vr_view.cpp prlPair)
    Offsets last;        // the hands as the lock placed them last
};

struct SeatState
{
    ProcState  ps;
    ItemInHand item;
    ItemMemory itemMem;
    DrawnGun   dg;
    Lock       lk;
};

[[nodiscard]] SeatState& seatState(seat::Seat& s)
{
    return seat::part<SeatState>(s, seat::Part::FlatProcReload);
}
[[nodiscard]] SeatState& seatState()
{
    return seatState(seat::current());
}

ProcState& ps()
{
    return seatState().ps;
}

ItemInHand& item()
{
    return seatState().item;
}

ItemMemory& itemMem()
{
    return seatState().itemMem;
}

DrawnGun& dg()
{
    return seatState().dg;
}

Lock& lk()
{
    return seatState().lk;
}

// A seat's reload put off: no trip, no lock, the drawn gun's ease gone (the mode off, or the map gone). The items'
// measurements stay (each gun's prop, not the world's).
void putOff(SeatState& s)
{
    s.ps       = ProcState{};
    s.lk.on    = false;
    s.lk.shown = -100;
    s.dg.share = 0.f;
}

// reloadcrash (2026-12-05, his words: "Got this crash when I was leaving the tutorial via the final portal, I was
// reloading as well"): a map change (a changelevel, a portal's map, a loaded game, a disconnect) ends the seat's reload
// at once (each seat's in its own clear; a player joining ends no one else's), as the server ends its own with the
// level (VR_Reload_LevelEnd: a round in the hand back to the reserve, the rounds already in stay): no trip, no ending
// keys played, carried into the next map (whose server reload bits start at 0).
void clearSeat(const SeatCtx& ctx)
{
    putOff(seatState(ctx.mutableSeat()));
}

// Forgotten when the client's state is cleared (vr_mem.hpp's resets: VR_OnClearMemory, CL_ParseServerInfo).
mem::Reset flatprocreloadClientStateReset{"flatprocreload", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clearSeat}; // seat-shared: a registration

constexpr int procBitBase = 16; // STAT_QVR_FLATRELOAD: 16 the off hand's gun, 32 the main's (QC VR_FlatReload_ProcBit)
constexpr int procOnBit   = 64; // the procedural reload on: the pouch shown (QC VR_FLATRL_PROC_ON)
constexpr int noMagFlag   = 16; // and QVR_WPNFLAG_NOMAG (a magazine gun with none in)
constexpr int rvOpenBit   = 4096; // STAT_QVR_REVOLVER(2): its cylinder swung out (QC VR_Revolver_HandFrame's hud)
constexpr int rvChambers  = 6;
constexpr float flatprocreloadPi = 3.14159265f;
constexpr float attachTime       = 0.12f; // (s: the drawn free hand onto the drawn gun and off it, attachDrawn)
constexpr float gripTime         = 0.08f; // (s: the free hand's fingers onto the item and off it, gripShare)

[[nodiscard]] float timeOf(const Tunable& c, float least)
{
    return za::max(least, c.value);
}

[[nodiscard]] const char* handName(int h)
{
    return h == HAND_MAIN ? "main" : "off";
}

[[nodiscard]] bool debugOn()
{
    return vr_flat_proc_reload_debug.value != 0.f;
}

[[nodiscard]] int carriedEnt(int h)
{
    return cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
}

[[nodiscard]] int clipOf(int h)
{
    return cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONCLIP : protocol::STAT_QVR_WEAPONCLIP2];
}

[[nodiscard]] int weaponOf(int h)
{
    return cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2];
}

// The reload ID of the gun in hand `h` (reloadnew: the Widowmaker, the Rotary Shotgun, the Plasma Gun told by their
// models: reloadsys::reloadIdFor), its weapon ID for every other gun.
[[nodiscard]] int reloadIdOf(int h)
{
    const qmodel_t* m = weapons::heldModel(h);
    return reloadsys::reloadIdFor(weaponOf(h), m ? m->name : nullptr);
}

[[nodiscard]] int flagsOf(int h)
{
    return cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
}

[[nodiscard]] float sideOf(int h)
{
    return h == HAND_MAIN ? 1.f : -1.f; // (mirrored for the left hand)
}

[[nodiscard]] int revolverBits(int h)
{
    return cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_REVOLVER : protocol::STAT_QVR_REVOLVER2];
}

// Whether the gun in hand `g` is open: the super shotgun broken open, the revolver's cylinder swung out.
[[nodiscard]] bool gunOpen(int g)
{
    // (A magazine gun with no magazine in, too: reloadmags.)
    return weaponOf(g) == WID_REVOLVER ? (revolverBits(g) & rvOpenBit) != 0
                                       : (flagsOf(g) & (qvr::weaponflags::ssgOpen | noMagFlag)) != 0;
}

// A key's condition on the gun in hand `g` now.
[[nodiscard]] bool condMet(Cond c, int g)
{
    // (Open: the super shotgun broken open, a magazine gun with no magazine in: reloadmags; the revolver swung out.)
    const bool open = gunOpen(g);
    switch (c)
    {
        case Cond::Closed:
            return !open;
        case Cond::Opened:
            return open;
        case Cond::Loaded:
            return clipOf(g) > 0;
        default:
            return true;
    }
}

// The body's frame at yaw `bodyYaw` (forward, right; up is +z).
void bodyAxes(float bodyYaw, glm::vec3& fwd, glm::vec3& right)
{
    const float yaw = glm::radians(bodyYaw);
    fwd             = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
    right           = glm::vec3{za::sin(yaw), -za::cos(yaw), 0.f};
}

[[nodiscard]] glm::vec3 toBody(const glm::vec3& v, float bodyYaw)
{
    glm::vec3 fwd, right;
    bodyAxes(bodyYaw, fwd, right);
    return {glm::dot(v, fwd), glm::dot(v, right), v.z};
}

[[nodiscard]] glm::vec3 fromBody(const glm::vec3& v, float bodyYaw)
{
    glm::vec3 fwd, right;
    bodyAxes(bodyYaw, fwd, right);
    return fwd * v.x + right * v.y + glm::vec3{0.f, 0.f, v.z};
}

// flatfix4: a real trip's return key the stance's look carries for the free hand `f` (returnShare, flatsight::lookTakes): it
// holds the hand where the last key left it (target, Rest; playKey) while the look draws it onto the gun's hotspot.
[[nodiscard]] bool lookHolds(int f)
{
    return returnShare(f) >= 0.f && flatsight::lookTakes(f);
}

// And one the grip's pin takes (flatsight::pinTakes): straight to the grip's point.
[[nodiscard]] bool pinHolds(int f)
{
    return returnShare(f) >= 0.f && flatsight::pinTakes(f);
}

// Such a return's start: where the last frame left the free hand off the gun hand, in the body's frame (taken on its
// first frame; `startPos` / `startRot`, the key's start, before any): carried with the gun hand, not on the gun's turn,
// which the key eases back (10 units out at the well it swung the hand down 7 units). May alias.
void holdPlace(const hands::State& s, int g, const glm::vec3& startPos, const glm::vec3& startRot, glm::vec3& pos, glm::vec3& rot)
{
    Trip& t = ps().trip;
    if (lk().on)
    {
        // (reloadfix7: the lock's return too, made each frame from the key's start: off the gun hand where it was then.)
        pos = startPos + ps().gunShift;
        rot = startRot;
        return;
    }
    if (!t.holdKnown)
    {
        t.holdKnown           = true;
        const Trip::Placed& p = t.placed;
        t.holdIn              = toBody(p.valid ? p.freePos - p.gunPos : startPos - s.pos[g], s.bodyYaw);
        t.holdTurn            = (p.valid ? p.freeRot : startRot) - glm::vec3{0.f, s.bodyYaw, 0.f};
    }
    pos = s.pos[g] + fromBody(t.holdIn, s.bodyYaw);
    rot = t.holdTurn + glm::vec3{0.f, s.bodyYaw, 0.f};
}

// A turn's (pitch, yaw, roll) mirrored by `side` (yaw and roll).
[[nodiscard]] glm::vec3 mirrorRot(const glm::vec3& r, float side)
{
    return {r.x, side * r.y, side * r.z};
}

// A key's gun pose as applied for the gun in hand `g`: its turn mirrored, its move in the body's frame (forward, right,
// up: "in" towards the body's middle).
void keyGun(const Key& k, int g, glm::vec3& rot, glm::vec3& ofs)
{
    const float side = sideOf(g);
    rot              = mirrorRot(k.gunRot, side);
    ofs              = glm::vec3{k.gunOfs.x, -side * k.gunOfs.y, k.gunOfs.z};
}

[[nodiscard]] const Reload* reloadOf(int weapon)
{
    return reloadsys::forWeapon(weapon);
}

[[nodiscard]] const char* keyName(const Reload* r, int key)
{
    return r && key >= 0 && key < r->keyCount ? r->keys[key].name : "none";
}

[[nodiscard]] float attachAt(const Reload& r, int k, float t, float from, bool pair); // (below)
[[nodiscard]] bool  itemKey(const Reload& r, int k);

void startKey(int key, const char* why)
{
    Trip&         t = ps().trip;
    const Reload* r = reloadOf(t.weapon);
    if (debugOn() && key != t.key)
    {
        Con_Printf("flatprocreload: %s -> %s (%s; the %s hand, the gun in the %s)\n",
                   keyName(r, t.key),
                   keyName(r, key),
                   why,
                   handName(t.free),
                   handName(t.gun));
    }
    // (reloadstudio4: the next key starts from the key before at the share it got to -- its end, done -- not from where
    // it was drawn last, a frame short of it: apply.)
    t.prevKey  = t.on && !t.snap ? t.key : -1;
    t.prevT    = t.t;
    t.prevGt   = t.gt;
    t.firstKey = false;
    // (reloadstudio5: the attach's share where the key before got to, by its own clock; none: as drawn now.)
    t.attachFrom = r && t.prevKey >= 0 && t.prevKey < r->keyCount
                       ? attachAt(*r, t.prevKey, t.prevT, t.attachFrom, itemKey(*r, t.prevKey))
                       : dg().share;
    t.key        = key;
    t.keyAt      = vr_gametime;
    t.t          = 0.f;
    t.gt         = 0.f;
    t.snap       = true;
    t.takeSent   = false;
    t.actionSent = false;
    t.atPort     = false;
    t.holdKnown  = false;
    t.stanceFrom = flatsight::stanceRaw();
}

// The trip over: the hands at their own (the gun's tail eased out by the last key).
void endTrip()
{
    Trip& t = ps().trip;
    if (debugOn())
    {
        Con_Printf("flatprocreload: the %s hand back in its pose\n", handName(t.free));
    }
    t.on   = false;
    t.key  = -1;
    t.last = Offsets{};
}

// The reload's end: its finish keys from where the hands are (none: the trip over at once).
void toEnding(const char* why)
{
    Trip&         t = ps().trip;
    const Reload* r = reloadOf(t.weapon);
    t.ending        = true;
    const int k     = r ? reloadsys::firstKey(*r, true, [&](Cond c) { return condMet(c, t.gun); }) : -1;
    if (k < 0)
    {
        endTrip();
        return;
    }
    startKey(k, why);
}

void cancel(const char* why, bool tellServer)
{
    Trip& t = ps().trip;
    ps().cancels++;
    ps().lastCancel = why;
    if (tellServer)
    {
        Cbuf_InsertText("impulse 106\n");
    }
    if (debugOn())
    {
        Con_Printf("flatprocreload: cancelled (%s)%s\n", why, tellServer ? ": impulse 106" : "");
    }
    if (t.on && !t.ending)
    {
        toEnding(why);
    }
}

// reloadcancel: a shot cancels the trip. The game is told at once (impulse 110: its own "fired" cancel; the fire button
// itself is held back till the gun is back in its pose: sendFire).
void cancelByShot()
{
    Cbuf_InsertText("impulse 110\n");
    cancel("fired", false);
}

// How far turn `a` is from turn `b` (Quake angles; degrees).
[[nodiscard]] float turnGapDeg(const glm::vec3& a, const glm::vec3& b)
{
    const glm::mat3 m = glm::transpose(held::axesFromAngles(&a[0], true)) * held::axesFromAngles(&b[0], true);
    return glm::degrees(za::acos(za::clamp((m[0][0] + m[1][1] + m[2][2] - 1.f) * 0.5f, -1.f, 1.f)));
}

// reloadcancel: how far a trip's keys have the gun in hand `h` off its own pose, as applied last (degrees, units).
// False: no trip on that hand's gun (nothing off).
[[nodiscard]] bool gunOff(int h, float& degrees, float& units)
{
    const Trip& t = ps().trip;
    degrees = units = 0.f;
    if (!t.on || t.gun != h || ps().gunHand != h)
    {
        return false;
    }
    degrees = turnGapDeg(ps().gunNow.gunRot, glm::vec3{0.f});
    units   = glm::length(ps().gunNow.gunOfs);
    return true;
}

// The shot of hand `h` off the crosshair on the pose the move sends (degrees; -1: not a gun that aims at its point).
[[nodiscard]] float shotOffNow(int h)
{
    float degrees = 0.f, apart = 0.f;
    return flatsight::shotOff(hands::current(), h, degrees, apart) ? degrees : -1.f;
}

// flatfix (his words 2026-12-01 item 19: "review all other edge cases regarding actions that can interrupt reloads and ensure
// everything works intuitively"): the keys of the hands' own actions, which a trip's free hand can't do with a round in it.
struct HandsKey
{
    const cvar_t* key;
    const char*   why; // the cancel's reason (the report)
};
const HandsKey handsKeys[] =
    {{&vr_flat_key_swap, "the swap key"},
     {&vr_flat_key_throw, "the throw / drop key"},
     // clang-format off
    {&vr_flat_key_grenade, "the quick grenade key"}, {&vr_flat_key_holster_left, "the left holster key"},
    {&vr_flat_key_holster_right, "the right holster key"}, {&vr_flat_key_drop_left, "the left drop key"},
    {&vr_flat_key_drop_right, "the right drop key"}, {&vr_flat_key_grab, "the force grab key"},
    {&vr_flat_key_pull,"the nearby grab key"}, {&vr_flat_key_context, "the contextual grab key"}, {&vr_flat_key_attach, "the attach key"}};
// clang-format on

// The port of the gun in `g` measured in its hand's frame (hands::State::loadPort, placed by the view with the muzzle),
// and its opening's way; kept from the last good frame. In the game's hand (State::placedFrom, its turn), not the drawn
// one: the server tests the round against the port in the game's frame (prlmove, 2026-11-28).
void measurePort(int g)
{
    const hands::State& cur = hands::current();
    if (cur.magSeatValid[g])
    {
        // (The seated magazine's place, placed with the port: hands::State::magSeat; in the same game hand's frame.)
        const glm::mat3 toGun = glm::transpose(held::axesFromAngles(&cur.rot[g][0], true));
        ps().seatIn           = toGun * (cur.magSeat[g][0] - cur.placedFrom[g]);
        ps().seatAxesIn       = toGun * glm::mat3{cur.magSeat[g][1], cur.magSeat[g][2], cur.magSeat[g][3]};
        ps().seatKnown        = glm::length(ps().seatIn) < 48.f;
    }
    if (!cur.loadPortValid[g])
    {
        return;
    }
    const glm::vec3 pos = cur.placedFrom[g];
    const glm::vec3 rot = cur.rot[g];
    const Trip&     t   = ps().trip;
    glm::vec3       dp, dr, fp, fr;
    if (vr_flat_proc_reload_debug.value >= 3.f && t.on && t.hadItem && view::drawnHandPose(g, dp, dr) &&
        view::drawnHandPose(1 - g, fp, fr))
    {
        const glm::vec3 round = fp + held::axesFromAngles(&fr[0], true) * item().at;
        Con_Printf("fprl_gap: %d %.2f gun drawn off the game's %.2f; round from the port drawn %.2f, game %.2f\n",
                   t.key,
                   t.t,
                   glm::distance(dp, pos),
                   glm::distance(round, cur.loadPort[g]),
                   ps().portGap);
    }
    const glm::mat3 toHand = glm::transpose(held::axesFromAngles(&rot[0], true));
    ps().portIn            = toHand * (cur.loadPort[g] - pos);
    if (glm::length(cur.loadPortFace[g]) > 1e-3f)
    {
        ps().faceIn = glm::normalize(toHand * cur.loadPortFace[g]);
    }
    ps().portKnown = glm::length(ps().portIn) < 48.f;
}

// The revolver's chamber `i`'s mouth on its swung-out cylinder's back face, as drawn, off its load point (the face's
// middle), in the world. False: no revolver drawn in `g`.
[[nodiscard]] bool chamberOff(int g, int i, glm::vec3& off)
{
    glm::vec3 c, deep, end, m, mw, cw;
    if (!view::loadPath(g, c, deep, end) || !view::revolverChamberPath(g, i, m, deep, end) ||
        !view::gunToWorld(g, c, cw) || !view::gunToWorld(g, m, mw))
    {
        return false;
    }
    off = mw - cw;
    return true;
}

// The item's destination for reload `r` of the gun in `g` (after measurePort; the same frame): the port; the revolver's
// (Dest::CylinderSlot) the first empty chamber's mouth, a taped pair's middle between the first two empty side by side
// (vr_revolver_shell_pairs: the server puts its two slugs into the empty chambers nearest it, QC VR_Revolver_ChamberFor), its
// line from one to the other. Remade every frame; the chamber changes only as one is filled.
void measureDest(int g, const Reload& r)
{
    ps().destIn   = ps().portIn;
    ps().acrossIn = glm::vec3{0.f};
    ps().chamber  = -1;
    if (r.dest != reloadsys::Dest::CylinderSlot || weaponOf(g) != WID_REVOLVER)
    {
        return;
    }
    const int  bits  = lockRevolverBits(g, revolverBits(g)); // (the lock's swung out as a real reload's: reloadstudio3)
    const auto empty = [&](int i) { return ((bits >> (2 * (i % rvChambers))) & 3) == 0; };
    const int  ent   = ps().trip.on ? carriedEnt(ps().trip.free) : 0;
    const qmodel_t* inHand = ent > 0 && ent < cl.num_entities ? cl_entities[ent].model : nullptr;
    const bool pair = inHand ? ZA_STRSTR(inHand->name, "pair") != nullptr : vr_revolver_shell_pairs.ofThisSeat() != 0.f;
    int        first = -1, second = -1;
    for (int i = 0; i < rvChambers && second < 0; i++)
    {
        if (empty(i) && pair && empty(i + 1))
        {
            first  = i;
            second = (i + 1) % rvChambers;
        }
        else if (empty(i) && first < 0)
        {
            first = i;
        }
    }
    if (!pair)
    {
        second = -1;
    }
    const hands::State& cur    = hands::current();
    const glm::mat3     toHand = glm::transpose(held::axesFromAngles(&cur.rot[g][0], true));
    glm::vec3           a, b;
    if (first < 0 || !chamberOff(g, first, a))
    {
        return; // (none empty: the face's middle)
    }
    ps().chamber = first;
    if (second >= 0 && chamberOff(g, second, b))
    {
        ps().destIn   = ps().portIn + toHand * ((a + b) * 0.5f);
        ps().acrossIn = toHand * (b - a);
        return;
    }
    ps().destIn = ps().portIn + toHand * a;
}

// The carried item's place in the free hand's frame: where it sits in the hand (vr_held.cpp placeInHand: the server's own
// place for it in the hand, its .carry_offset), not where the entity is drawn (interpolated, a frame's walk behind on the
// move; prlmove).
// False: not known yet (the item's entity not in the hand as drawn yet, as on the move: tried again the next frame).
bool measureRound(int free)
{
    const int ent = carriedEnt(free);
    glm::vec3 in, other, ref;
    glm::mat3 axes;
    bool      both = false;
    if (ent <= 0 || ent >= cl.num_entities || held::placeInHand(free, in, axes, both, other) != ent ||
        glm::length(in) >= 16.f || !view::heldRoundRef(free, ref))
    {
        return false;
    }
    item().at    = in;
    item().axes  = axes;
    item().scale = ENTSCALE_DECODE(cl_entities[ent].scale);
    // (Its reference point off its origin, in its model's frame as drawn: a shell's its middle, 0; a launcher's round's butt.)
    const entity_t& e = cl_entities[ent];
    item().ref        = glm::transpose(held::axesFromAngles(&e.angles[0], false)) * (ref - geom::vec(e.origin));
    if (glm::length(item().ref) > 16.f)
    {
        item().ref = glm::vec3{0.f};
    }
    // reloadmuzzle: the way it goes in (a launcher's round's nose: +x, the multi-grenade's +z) and a taped pair's
    // shells side by side along its model's wider side.
    item().axis   = glm::vec3{1.f, 0.f, 0.f};
    item().across = glm::vec3{0.f};
    if (const qmodel_t* m = e.model)
    {
        if (modelmeta::is(m, modelmeta::Id::Mervup))
        {
            item().axis = glm::vec3{0.f, 0.f, 1.f};
        }
        else if (ZA_STRSTR(m->name, "pair"))
        {
            item().across = (m->maxs[1] - m->mins[1]) >= (m->maxs[2] - m->mins[2])
                                ? glm::vec3{0.f, 1.f, 0.f}
                                : glm::vec3{0.f, 0.f, 1.f};
        }
    }
    // reloadfix8: kept for the Reload Studio's lock only if it is the item the lock draws (lockItemModelFor): a tube's last
    // round taken alone (the Rotary Shotgun's single shell, 0.65 units off a taped pair's place in the hand) is this trip's
    // but not the lock's, which drew its pair where the single sat. Not kept, the next useItemOf takes the kept one again.
    if (!e.model || q_strcasecmp(e.model->name, lockItemModelFor(ps().trip.weapon)) == 0)
    {
        keepItemOf(ps().trip.weapon);
    }
    else
    {
        itemMem().current = -1;
    }
    if (debugOn())
    {
        const glm::mat3& a = item().axes;
        Con_Printf(
            "flatprocreload: the item in the hand at %.2f %.2f %.2f, axes %.2f %.2f %.2f / %.2f %.2f %.2f / %.2f %.2f %.2f, "
            "size %.2f, its reference %.2f %.2f %.2f\n",
            in.x,
            in.y,
            in.z,
            a[0].x,
            a[0].y,
            a[0].z,
            a[1].x,
            a[1].y,
            a[1].z,
            a[2].x,
            a[2].y,
            a[2].z,
            item().scale,
            item().ref.x,
            item().ref.y,
            item().ref.z);
        // (Short lines in full, the built-in table's values: itemDefaults.)
        Con_Printf("fprl_item_at: %d %.4f %.4f %.4f size %.4f ref %.4f %.4f %.4f\n",
                   ps().trip.weapon,
                   in.x,
                   in.y,
                   in.z,
                   item().scale,
                   item().ref.x,
                   item().ref.y,
                   item().ref.z);
        Con_Printf("fprl_item_axes: %d %.5f %.5f %.5f %.5f %.5f %.5f\n",
                   ps().trip.weapon,
                   a[0].x,
                   a[0].y,
                   a[0].z,
                   a[1].x,
                   a[1].y,
                   a[1].z);
    }
    return true;
}

// vr_flat_proc_reload_debug 2: the gun as drawn last frame, each frame of the reload (its hand and its model's origin
// from the camera, in the camera's frame; its hand's turn): read by flatprocreload_check.py's continuity check. Fields:
// time, the key (its number from 1, or lock), the free hand's share, the gun's share (1: settled at the key's pose).
void traceGun()
{
    const int g = ps().gunHand;
    glm::vec3 hp, hr, wo;
    if (!view::drawnHandPose(g, hp, hr) || !view::drawnWeaponOrigin(g, wo))
    {
        return;
    }
    const hands::State& cur = hands::current();
    glm::vec3           f, r, u;
    hands::angleVectors(cur.headAngles, f, r, u);
    const glm::vec3 a = hp - cur.head;
    const glm::vec3 b = wo - cur.head;
    char            what[16];
    q_snprintf(what, sizeof(what), lk().on ? "lock" : "k%d", ps().trip.key + 1);
    Con_Printf("fprl_trace: %.4f %s %.3f %.3f h %.2f %.2f %.2f r %.1f %.1f %.1f g %.2f %.2f %.2f\n",
               vr_gametime,
               what,
               lk().on ? lk().t : ps().trip.t,
               lk().on ? 1.f : ps().trip.gt,
               glm::dot(a, f),
               glm::dot(a, r),
               glm::dot(a, u),
               hr.x,
               hr.y - cur.headAngles.y,
               hr.z,
               glm::dot(b, f),
               glm::dot(b, r),
               glm::dot(b, u));
}

// vr_flat_prl_path (flatfix4, his words 2026-11-28 item 8): the free hand's path, every frame from the trip's start
// until it holds the gun's 2H grip again (a second after the trip at most: a gun with none). As placed last frame (the
// game's hand, hands::current) and as drawn, off the eyes in the body's facing (forward, right, up); its distance to
// the gun's grip; held: vr_twohand holds it. Misc/quakevr/flatreloadpath_test.sh reads it.
struct PathTrace
{
    bool   on{false};
    int    free{HAND_OFF};
    int    gun{HAND_MAIN};
    double until{-1.0}; // after the trip: the last frame traced (vr_gametime)
    int    frames{0};   // frames traced from the reload's end on (2: the strip's shots)
    int    shots{0};
};
PathTrace pathTrace; // seat-shared: a debug trace (vr_flat_prl_path; one test at a time)
// The studio's match test's samples, the last tripSampleKeep of them (reloadstudio4).
constexpr int tripSampleKeep = 16;
struct TripSamples
{
    TripSample at[tripSampleKeep];
    int        count{0};
};
TripSamples tripSamples; // seat-shared: a test aid (one test at a time)

void tracePath()
{
    PathTrace&  pt = pathTrace;
    const Trip& t  = ps().trip;
    if (!vr_flat_prl_path.value)
    {
        pt.on = false;
        return;
    }
    if (t.on)
    {
        if (!pt.on)
        {
            pt.frames = pt.shots = 0;
        }
        pt.on    = true;
        pt.free  = t.free;
        pt.gun   = t.gun;
        pt.until = -1.0;
    }
    else if (pt.on && pt.until < 0.0)
    {
        pt.until = vr_gametime + 1.0;
    }
    if (!pt.on)
    {
        return;
    }
    const hands::State& s    = hands::current();
    const bool          held = twohand::helping(pt.free);
    glm::vec3           f, r, u;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, f, r, u);
    const auto inBody = [&](const glm::vec3& p)
    { return glm::vec3{glm::dot(p - s.head, f), glm::dot(p - s.head, r), glm::dot(p - s.head, u)}; };
    const glm::vec3 a = inBody(s.pos[pt.free]);
    glm::vec3       dp{0.f}, dr{0.f};
    const glm::vec3 d      = view::drawnHandPose(pt.free, dp, dr) ? inBody(dp) : glm::vec3{0.f};
    const float     toGrip = s.grip2HValid[pt.gun] ? glm::distance(s.pos[pt.free], s.grip2H[pt.gun]) : -1.f;
    const Reload*   rl     = reloadOf(t.weapon);
    Con_Printf("fprl_path: %.4f %s %s %.3f at %.2f %.2f %.2f drawn %.2f %.2f %.2f grip %.2f held %d seated %d look %d %.2f\n",
               vr_gametime,
               t.on ? (t.ending ? "end" : "trip") : "after",
               t.on ? keyName(rl, t.key) : "-",
               t.t,
               a.x,
               a.y,
               a.z,
               d.x,
               d.y,
               d.z,
               toGrip,
               held ? 1 : 0,
               ps().seated,
               flatsight::lookTakes(pt.free)  ? 1
               : flatsight::pinTakes(pt.free) ? 2
                                              : 0,
               flatsight::lookShare(pt.free));
    if (t.on)
    {
        const glm::vec3 k  = inBody(t.placed.freePos);
        const glm::vec3 gk = inBody(t.placed.gunPos);
        Con_Printf("fprl_path: key %.2f %.2f %.2f gun %.2f %.2f %.2f\n", k.x, k.y, k.z, gk.x, gk.y, gk.z);
    }
    // (2: a screenshot every 4th frame from the reload's end on, for a frame strip: flatreloadpath_test.sh strip.)
    if (vr_flat_prl_path.value >= 2.f && (!t.on || t.ending) && pt.shots < 16 && pt.frames++ % 4 == 0)
    {
        Con_Printf("fprl_path: shot %d %s %.2f\n", pt.shots, t.on ? keyName(rl, t.key) : "after", t.on ? t.t : 1.f);
        Cbuf_InsertText("screenshot\n"); // (ahead of a test script's waits, as the trip's impulses)
        pt.shots++;
    }
    if (!t.on && (held || vr_gametime >= pt.until) && (vr_flat_prl_path.value < 2.f || pt.shots >= 16))
    {
        Con_Printf("fprl_path: done (%s)\n", held ? "the grip held" : "no grip within a second");
        pt.on = false;
    }
}

void flatprocreloadReport_f()
{
    const Trip&   t    = ps().trip;
    const Reload* r    = reloadOf(t.on ? t.weapon : lk().weapon);
    const int     bits = cl.stats[protocol::STAT_QVR_FLATRELOAD];
    Con_Printf(
        "flatprocreload: key %d %s gun %s free %s share %.2f gun %.2f; server bits %d (on %d, off gun %d, main gun %d); carried %d; "
        "port %s %.1f %.1f %.1f, round %.2f from it, its opening to the free hand %.2f; hotspot %d\n",
        t.key + 1,
        keyName(r, t.key),
        handName(t.gun),
        handName(t.free),
        t.t,
        t.gt,
        bits,
        (bits & procOnBit) ? 1 : 0,
        (bits & procBitBase) ? 1 : 0,
        (bits & (procBitBase * 2)) ? 1 : 0,
        carriedEnt(t.free),
        ps().portKnown ? "known" : "unknown",
        ps().portIn.x,
        ps().portIn.y,
        ps().portIn.z,
        ps().portGap,
        ps().faceToFree,
        hands::current().hotspot[t.free]);
    Con_Printf("flatprocreload: trips %d takes %d seated %d dropped %d cancels %d failsafes %d last cancel %s; insert gap %.2f\n",
               ps().trips,
               ps().takes,
               ps().seated,
               ps().dropped,
               ps().cancels,
               ps().failsafes,
               ps().lastCancel,
               ps().insertGap);
    // reloadcancel: the shots held back till the gun was back in its pose (sendFire), and the last one as it went; the
    // main hand's clip now (the tests: the held shot fired).
    const ShotReport& sr = ps().shots;
    Con_Printf(
        "flatprocreload: held shots %d forced %d; last waited %.3f s, the gun %.1f deg %.2f units off its pose, "
        "the shot %.1f deg off the crosshair (%.1f as pressed); main clip %d\n",
        sr.held,
        sr.forced,
        sr.delay,
        sr.gunDeg,
        sr.gunUnits,
        sr.shotDeg,
        sr.pressDeg,
        clipOf(HAND_MAIN));
    // The lock: its key, and the free hand as drawn last from the gun's hand (in the gun hand's frame) and its turn.
    glm::vec3        fp{0.f}, fr{0.f}, gp{0.f}, gr{0.f};
    const bool       drawn = lk().on && view::drawnHandPose(lk().free, fp, fr) && view::drawnHandPose(lk().gun, gp, gr);
    const glm::vec3  rel   = drawn ? glm::transpose(held::axesFromAngles(&gr[0], true)) * (fp - gp) : glm::vec3{0.f};
    const glm::vec3& gun   = ps().gunNow.gunRot;
    Con_Printf(
        "flatprocreload: lock %s key %d (%s) %.2f; free hand %s from the gun hand %.2f %.2f %.2f turned %.1f %.1f %.1f; "
        "gun %.1f %.1f %.1f pair %d busy %d round gap %.2f grip %.2f fingers %.2f\n",
        lk().on ? "on" : "off",
        lk().on ? lk().key + 1 : 0,
        lk().on ? keyName(r, lk().key) : "-",
        lk().t,
        handName(lk().free),
        rel.x,
        rel.y,
        rel.z,
        fr.x,
        fr.y - gr.y,
        fr.z,
        gun.x,
        gun.y,
        gun.z,
        lk().pair ? 1 : 0,
        busy(lk().free) ? 1 : 0,
        ps().portGap,
        gripShare(lk().free),
        view::drawnGripCurl(lk().free));
}

// vr_flatprocreload_pose (reloadstudio2: the lock against a real reload, his note 2026-11-28 item 11): the pose sample
// (poseSample) printed: "fprl_pose: ..." and three lines more (short: the console wraps long ones).
void pose_f()
{
    PoseSample p;
    if (!poseSample(p))
    {
        Con_Printf("fprl_pose: none\n");
        return;
    }
    Con_Printf("fprl_pose: %s key %d t %.2f hand %.2f %.2f %.2f turn %.1f %.1f %.1f\n",
               p.lock ? "lock" : "trip",
               p.key + 1,
               p.t,
               p.handPos.x,
               p.handPos.y,
               p.handPos.z,
               p.handRot.x,
               p.handRot.y,
               p.handRot.z);
    Con_Printf("fprl_pose_drawn: %.2f %.2f %.2f turn %.1f %.1f %.1f palm %.2f %.1f wraps %d\n",
               p.drawnPos.x,
               p.drawnPos.y,
               p.drawnPos.z,
               p.drawnRot.x,
               p.drawnRot.y,
               p.drawnRot.z,
               p.palmMove,
               p.palmTurn,
               p.wraps);
    Con_Printf("fprl_pose_item: %d %.2f %.2f %.2f turn %.1f %.1f %.1f in hand %.2f %.2f %.2f turn %.1f %.1f %.1f\n",
               p.item ? 1 : 0,
               p.itemPos.x,
               p.itemPos.y,
               p.itemPos.z,
               p.itemRot.x,
               p.itemRot.y,
               p.itemRot.z,
               p.inHandPos.x,
               p.inHandPos.y,
               p.inHandPos.z,
               p.inHandRot.x,
               p.inHandRot.y,
               p.inHandRot.z);
    Con_Printf("fprl_pose_curl: %.2f %.2f %.2f %.2f %.2f\n", p.curl[0], p.curl[1], p.curl[2], p.curl[3], p.curl[4]);
    Con_Printf("fprl_pose_body: free %.2f %.2f %.2f turn %.1f %.1f %.1f gun %.2f %.2f %.2f turn %.1f %.1f %.1f view pitch %.1f body off view %.1f\n",
               p.freeBodyPos.x,
               p.freeBodyPos.y,
               p.freeBodyPos.z,
               p.freeBodyRot.x,
               p.freeBodyRot.y,
               p.freeBodyRot.z,
               p.gunBodyPos.x,
               p.gunBodyPos.y,
               p.gunBodyPos.z,
               p.gunBodyRot.x,
               p.gunBodyRot.y,
               p.gunBodyRot.z,
               p.viewPitch,
               p.bodyOffView);
}

[[nodiscard]] int lockValue()
{
    return static_cast<int>(vr_flat_prl_lock.value + (vr_flat_prl_lock.value >= 0.f ? 0.5f : -0.5f));
}

[[nodiscard]] bool gunIn(int h)
{
    return weapons::heldModel(h) != nullptr && weapons::heldSlot(h) != weapons::fistSlot();
}

// The hand of the gun the lock holds: a gun with a reload in one hand, the other empty (the main hand's first); -1 none.
[[nodiscard]] int lockGun()
{
    for (int g : {HAND_MAIN, HAND_OFF})
    {
        if (gunIn(g) && !gunIn(1 - g) && !flatplay::holdsThing(1 - g) && reloadOf(reloadIdOf(g)))
        {
            return g;
        }
    }
    return -1;
}

// vr_flat_prl_lock_next / _prev: the next or the previous key (from off or the scrub, the first or the last).
void lockStep(int by)
{
    const int     g = lockGun();
    const Reload* r = g >= 0 ? reloadOf(reloadIdOf(g)) : nullptr;
    const int     n = r ? r->keyCount : 1;
    int           k = lockValue();
    if (k <= 0)
    {
        k = by > 0 ? 0 : n + 1;
    }
    k += by;
    k = k > n ? 1 : (k < 1 ? n : k);
    Cvar_SetValueQuick(&vr_flat_prl_lock, static_cast<float>(k));
}

// The skew matrix of `v` (k * x = v cross x).
[[nodiscard]] glm::mat3 skew(const glm::vec3& v)
{
    return glm::mat3{glm::vec3{0.f, v.z, -v.y}, glm::vec3{-v.z, 0.f, v.x}, glm::vec3{v.y, -v.x, 0.f}};
}

// The turn of `angle` radians about the unit `axis`.
[[nodiscard]] glm::mat3 turnAbout(const glm::vec3& axis, float angle)
{
    const glm::mat3 k = skew(axis);
    return glm::mat3{1.f} + k * za::sin(angle) + k * k * (1.f - za::cos(angle));
}

// The shortest turn taking the unit `from` onto the unit `to`.
[[nodiscard]] glm::mat3 turnOnto(const glm::vec3& from, const glm::vec3& to)
{
    const float c = glm::dot(from, to);
    if (c < -0.9999f)
    {
        const glm::vec3 p = glm::normalize(
            glm::cross(from, za::abs(from.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f}));
        return turnAbout(p, flatprocreloadPi);
    }
    const glm::mat3 k = skew(glm::cross(from, to));
    return glm::mat3{1.f} + k + k * k * (1.f / (1.f + c));
}

// reloadmuzzle: the item put on its way in, in the gun hand's frame (the destination's measures, measurePort /
// measureDest): at the muzzle its axis out of the opening (a round lies nose out, butt first in), into a revolver's
// chamber along the bore (a slug front first), a taped pair then turned about that way to lie along its two chambers
// (the nearer way round). The port and the super shotgun's chambers: none (their item turn is his, baked whole).
[[nodiscard]] glm::mat3 alignOf(const Reload& r)
{
    if ((r.dest != reloadsys::Dest::Muzzle && r.dest != reloadsys::Dest::CylinderSlot) || glm::length(ps().faceIn) < 1e-3f)
    {
        return glm::mat3{1.f};
    }
    const glm::vec3 way    = glm::normalize(r.dest == reloadsys::Dest::Muzzle ? ps().faceIn : -ps().faceIn);
    glm::mat3       a      = turnOnto(glm::normalize(item().axis), way);
    const glm::vec3 across = a * item().across;
    const glm::vec3 have   = across - way * glm::dot(across, way);
    const glm::vec3 want   = ps().acrossIn - way * glm::dot(ps().acrossIn, way);
    if (glm::length(have) > 1e-3f && glm::length(want) > 1e-3f)
    {
        const glm::vec3 h = glm::normalize(have), w = glm::normalize(want);
        float           angle = za::atan2(glm::dot(glm::cross(h, w), way), glm::dot(h, w));
        angle = angle > 0.5f * flatprocreloadPi ? angle - flatprocreloadPi
                                                : (angle < -0.5f * flatprocreloadPi ? angle + flatprocreloadPi : angle);
        a     = turnAbout(way, angle) * a;
    }
    return a;
}

// The free hand's target this frame for key `k` (its pose as `s` has it now, before the trip moves it; the gun in `g`
// posed already): place and turn. Hold: `held` (where it was). The port and its opening's way into `port`, `face`.
void target(const hands::State& s,
            int                 f,
            int                 g,
            const Reload&       r,
            const Key&          k,
            const glm::vec3&    heldPos,
            const glm::vec3&    heldRot,
            glm::vec3&          pos,
            glm::vec3&          rot,
            glm::vec3*          portOut = nullptr)
{
    const float     side    = sideOf(f);
    const glm::mat3 gunAxes = held::axesFromAngles(&s.rot[g][0], true);
    // A magazine to its receiver (reloadmags): turned as it sits seated (measured on the gun's models: hands::State::magSeat;
    // the item's and the key's turns on the seated magazine's own axes), its feed end (the server's test point, its
    // reference: item().ref) on the well's load point, coming in along the magazine's line (its opening's way out of the
    // well). The destination: where its middle goes then (seated: the seat's middle, give or take the port's own place).
    const bool      seat     = r.dest == reloadsys::Dest::Receiver && ps().seatKnown;
    const glm::mat3 seatAxes = gunAxes * ps().seatAxesIn;
    const bool      toItem   = k.target == Target::Mouth || k.target == Target::Dest;
    const glm::mat3 turns    = held::axesFromAngles(&mirrorRot(toItem ? k.handRot : glm::vec3{0.f}, side)[0], true) *
                               held::axesFromAngles(&mirrorRot(r.itemRot, side)[0], true);
    // reloadmuzzle: at the muzzle and the revolver's chambers the item's axis is first put on the way in (a round nose
    // out along the barrel, butt first; a slug front first along the bore; a taped pair turned about it to lie along
    // its two chambers: alignOf), the reload's and the key's turns tweaks on top. Its reference (a round's butt) goes
    // to the destination (the port; the revolver's empty chambers' mouths: ps().destIn).
    const glm::mat3 itemDest = seat ? seatAxes * turns : gunAxes * turns * alignOf(r);
    const glm::vec3 loadPt   = s.pos[g] + gunAxes * ps().destIn;
    const glm::vec3 face     = seat ? -seatAxes[2] : glm::normalize(gunAxes * ps().faceIn);
    if (portOut)
    {
        *portOut = seat ? loadPt - itemDest * item().ref
                        : loadPt; // (the item's destination: its middle seated, the port, a chamber)
    }
    switch (k.target)
    {
        case Target::Rest:
            // (flatfix4: a return the stance's look carries onto the gun's hotspot holds the hand where it set off: the look
            // goes on in step, so it is drawn straight from there onto the gun, never by the body's side, its own pose, first.
            // A grip the pin takes: straight to the grip's point, the pin coming on in step. Both from the held start: playKey.)
            if (lookHolds(f))
            {
                holdPlace(s, g, heldPos, heldRot, pos, rot);
                return;
            }
            if (glm::vec3 grip; pinHolds(f) && flatsight::pinPoint(f, grip))
            {
                pos = grip;
                rot = s.rot[f];
                return;
            }
            pos = s.pos[f] + fromBody({k.handOfs.x, side * k.handOfs.y, k.handOfs.z}, s.bodyYaw);
            rot = s.rot[f] + mirrorRot(k.handRot, side);
            return;
        case Target::Pouch:
        {
            const glm::vec3 pouch = body::ammoPouchPosition(s);
            pos                   = pouch + fromBody({k.handOfs.x, side * k.handOfs.y, k.handOfs.z}, s.bodyYaw);
            ps().tracePouch       = toBody(pouch - s.playerOrigin, s.bodyYaw); // (the posetrace's)
            rot                   = glm::vec3{0.f, s.bodyYaw, 0.f} + mirrorRot(k.handRot, side);
            return;
        }
        case Target::Mouth:
        case Target::Dest:
        {
            // Backwards: the item's turn at its destination (the reload's, the key's on top, in the gun's frame), its
            // place (the port, out of its opening by the approach; the key's offset in the gun's frame: forward, left,
            // up, the right mirrored), then the hand that holds it there as it sits in the hand.
            const float     out    = za::max(k.target == Target::Mouth ? k.approach : 0.f, vr_flat_prl_test_miss.value);
            const glm::vec3 itemAt = loadPt + face * out +
                                     gunAxes * glm::vec3{k.handOfs.x, side * k.handOfs.y, k.handOfs.z};
            const glm::mat3 hand   = itemDest * glm::transpose(item().axes);
            pos                    = itemAt - itemDest * item().ref - hand * item().at;
            held::anglesFromAxes(hand, &rot[0], true);
            return;
        }
        default:
            pos = heldPos;
            rot = heldRot;
            return;
    }
}

// The hands' place for `o` (offsets from their own poses in `s`).
void placeOf(const hands::State& s, int f, const Offsets& o, glm::vec3& pos, glm::vec3& rot)
{
    pos = o.hand ? s.pos[f] + fromBody(o.handOfs, s.bodyYaw) : s.pos[f];
    rot = o.hand ? o.handRot + glm::vec3{0.f, s.bodyYaw, 0.f} : s.rot[f];
}

void offsetsOf(const hands::State& s, int f, const glm::vec3& pos, const glm::vec3& rot, Offsets& o)
{
    o.handOfs = toBody(pos - s.pos[f], s.bodyYaw);
    o.handRot = rot - glm::vec3{0.f, s.bodyYaw, 0.f};
    o.hand    = true;
}

// Key `k` played from `from` at shares `t` (the hand) and `gt` (the gun), before their ease: the gun posed in `s`
// (first: the destination moves with it), then the free hand. Its result in `out` (the next key's start).
void playKey(hands::State& s, int f, int g, const Reload& r, int k, const Offsets& from, float t, float gt, Offsets& out)
{
    const Key& key = r.keys[k];
    glm::vec3  gunRot, gunOfs;
    keyGun(key, g, gunRot, gunOfs);
    const float ge = reloadsys::ease(key.ease, gt);
    out.gunRot     = from.gunRot + (gunRot - from.gunRot) * ge;
    out.gunOfs     = from.gunOfs + (gunOfs - from.gunOfs) * ge;
    glm::vec3 fwd, right;
    bodyAxes(s.bodyYaw, fwd, right);
    s.rot[g] += out.gunRot;
    s.pos[g] += fromBody(out.gunOfs, s.bodyYaw);
    ps().gunHand  = g;
    ps().gunNow   = out;
    ps().gunShift = fromBody(out.gunOfs - from.gunOfs, s.bodyYaw);
    glm::vec3 fromPos, fromRot, toPos, toRot, port;
    placeOf(s, f, from, fromPos, fromRot);
    target(s, f, g, r, key, fromPos, fromRot, toPos, toRot, &port);
    if (key.target == Target::Rest && (lookHolds(f) || pinHolds(f)))
    {
        // (flatfix4: from the held start: the key's start is off the hand's own pose, which eases on its own from where
        // the hand was towards the body's side: measured, held off it, the hand still went down 20 units.)
        holdPlace(s, g, fromPos, fromRot, fromPos, fromRot);
    }
    const float e   = reloadsys::ease(key.ease, t);
    glm::vec3   pos = fromPos + (toPos - fromPos) * e;
    if (key.arc > 0.f)
    {
        // Bowed up and out (away from the body's middle) on the way, most at its middle.
        pos += (glm::vec3{0.f, 0.f, 1.f} + right * (sideOf(f) * 0.5f)) *
               (key.arc * za::sin(flatprocreloadPi * za::clamp(t, 0.f, 1.f)));
    }
    const glm::vec3 rot = flatplay::blendHandAngles(fromRot, toRot, e);
    offsetsOf(s, f, pos, rot, out);
    s.pos[f]                 = pos;
    s.rot[f]                 = rot;
    const glm::vec3 toFree   = pos - port;
    const glm::vec3 face     = glm::normalize(held::axesFromAngles(&s.rot[g][0], true) * ps().faceIn);
    ps().faceToFree          = glm::length(toFree) > 1e-3f ? glm::dot(face, glm::normalize(toFree)) : 0.f;
    const glm::mat3 handAxes = held::axesFromAngles(&rot[0], true);
    // (Its test point against the destination: a seated magazine's middle, else its reference: a launcher's round's butt.)
    const bool middle = r.dest == reloadsys::Dest::Receiver && ps().seatKnown;
    ps().portGap = glm::distance(pos + handAxes * item().at + (middle ? glm::vec3{0.f} : handAxes * item().axes * item().ref),
                                 port);
}

// The end pose of key `k` (its targets reached), from the end of the keys before it (the lock: each key's pose made from
// the data each frame). The hands of `s` are left as they were.
// reloadstudio5: the keys' start (the hands at their own before the first key) for the gun in `g` of weapon `weapon`, `open`
// (the super shotgun broken open, the revolver swung out): its open pose all on, which the first key eases out
// (flatreload::openPoseOf; a real trip takes it over as drawn: frame).
[[nodiscard]] Offsets startOf(int g, int weapon, bool open)
{
    Offsets   o;
    const int kind = !open ? 0 : weapon == WID_SUPER_SHOTGUN ? 1 : weapon == WID_REVOLVER ? 2 : 0;
    flatreload::openPoseOf(g, kind, 1.f, o.gunRot, o.gunOfs);
    return o;
}

[[nodiscard]] bool lockStartOpen(int g); // (below)

// reloadstudio5: the drawn free hand's share on the drawn gun (attachDrawn) on key `k` of `r` at share `t` (before its ease),
// `from` at the key's start: eased in over attachTime by a key that takes the item to its destination (a Mouth or Dest key;
// `pair`: the item in the hand), out by any other, on the key's own clock. A real trip and the lock alike: before, a trip's
// eased on the clock from the key's start while the lock's had long settled (5 units off midway through the carry).
[[nodiscard]] float attachAt(const Reload& r, int k, float t, float from, bool pair)
{
    const Key&  key    = r.keys[k];
    const bool  toPort = pair && (key.target == Target::Mouth || key.target == Target::Dest);
    const float d      = za::clamp(t, 0.f, 1.f) * reloadsys::handTime(key) / reloadsys::playSpeed(r) / attachTime;
    return za::clamp(from + (toPort ? d : -d), 0.f, 1.f);
}

// Whether key `k` of `r` has the item in the hand: from the take key to the insert key (the lock's pair, lockFrame).
[[nodiscard]] bool itemKey(const Reload& r, int k)
{
    const int take = reloadsys::takeKey(r), insert = reloadsys::insertKey(r);
    return take >= 0 && insert >= take && k >= take && k <= insert;
}

// The lock's on key `k` at share `t`: the keys before it played from none, each to its end.
[[nodiscard]] float lockAttachAt(const Reload& r, int k, float t)
{
    float from = 0.f;
    for (int i = 0; i < k && i < r.keyCount; i++)
    {
        from = attachAt(r, i, 1.f, from, itemKey(r, i));
    }
    return attachAt(r, k, t, from, itemKey(r, k));
}

void keyEnd(const hands::State& s, int f, int g, const Reload& r, int k, const Offsets& start, Offsets& out)
{
    Offsets o = start;
    for (int i = 0; i <= k && i < r.keyCount; i++)
    {
        hands::State tmp = s;
        Offsets      next;
        playKey(tmp, f, g, r, i, o, 1.f, 1.f, next);
        o = next;
    }
    out = o;
}

// This frame's lock (`value`: a key from 1, or -1 the scrub): the gun and the place. False: no gun with a reload held
// one-handed to lock.
bool lockFrame(int value)
{
    const int g = lockGun();
    if (g < 0)
    {
        if (lk().on || lk().shown != -100)
        {
            Con_Printf("flatprocreload: the lock needs a gun with a procedural reload in one hand and the other empty\n");
        }
        lk().on    = false;
        lk().shown = -100;
        return false;
    }
    if (ps().trip.on)
    {
        ps().trip = Trip{}; // (a trip under way dropped: the server's give-up ends its side, the round refunded)
    }
    const Reload& r = *reloadOf(reloadIdOf(g));
    if (!lk().on || lk().gun != g || lk().weapon != r.weapon)
    {
        // reloadstudio6: taken from the gun at rest (last frame's stance, before the lock's poses): a key's tilt can
        // put a launcher's grip out of the pin's way (flatsight carryToGrip) and the look would seem to take the hand.
        lk().lookFrom   = flatsight::lookWould(1 - g);
        lk().stanceFrom = flatsight::stanceRaw();
        lk().carryFrom  = flatsight::pinTakes(1 - g) ? 1 : 0;
    }
    lk().on     = true;
    lk().gun    = g;
    lk().free   = 1 - g;
    lk().weapon = r.weapon;
    useItemOf(r.weapon);
    if (value > 0)
    {
        lk().key = za::min(value, r.keyCount) - 1;
        lk().t   = za::clamp(vr_flat_prl_lock_t.value, 0.f, 1.f); // (reloadstudio4: 1 but in the match test)
    }
    else
    {
        // The scrub: its share of one pass through the keys (each its hand's time).
        float total = 0.f;
        for (int i = 0; i < r.keyCount; i++)
        {
            total += reloadsys::handTime(r.keys[i]);
        }
        float at = za::clamp(vr_flat_prl_scrub.value, 0.f, 1.f) * total;
        lk().key = r.keyCount - 1;
        lk().t   = 1.f;
        for (int i = 0; i < r.keyCount; i++)
        {
            const float d = reloadsys::handTime(r.keys[i]);
            if (at <= d || i == r.keyCount - 1)
            {
                lk().key = i;
                lk().t   = za::clamp(at / d, 0.f, 1.f);
                break;
            }
            at -= d;
        }
    }
    const int take = reloadsys::takeKey(r), insert = reloadsys::insertKey(r);
    lk().pair = take >= 0 && insert >= take && lk().key >= take && lk().key <= insert;
    if (lk().shown != value)
    {
        Con_Printf("flatprocreload: locked at %s %d (%s; the %s hand, the gun in the %s)\n",
                   value > 0 ? "key" : "the scrub in key",
                   lk().key + 1,
                   r.keys[lk().key].name,
                   handName(lk().free),
                   handName(g));
        lk().shown = value;
    }
    measurePort(g);
    measureDest(g, r);
    return true;
}

void applyLock(hands::State& s)
{
    const Reload* r = reloadOf(lk().weapon);
    if (!r)
    {
        return;
    }
    Offsets from = startOf(lk().gun, r->weapon, lockStartOpen(lk().gun));
    if (lk().key > 0)
    {
        keyEnd(s, lk().free, lk().gun, *r, lk().key - 1, from, from);
    }
    const float gt = za::clamp(lk().t * reloadsys::handTime(r->keys[lk().key]) / reloadsys::gunTime(r->keys[lk().key]),
                               0.f,
                               1.f);
    ps().ownPos    = s.pos[lk().free];
    playKey(s, lk().free, lk().gun, *r, lk().key, from, lk().t, gt, lk().last);
    dg().share      = lockAttachAt(*r, lk().key, lk().t);
    ps().appliedPos = s.pos[lk().free];
    ps().appliedRot = s.rot[lk().free];
    if (!lk().pair)
    {
        ps().portGap = -1.f;
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_flatprocreload_report", flatprocreloadReport_f);
    Cmd_AddCommand("vr_flatprocreload_pose", pose_f);
    Cmd_AddCommand("vr_flat_prl_lock_next", [] { lockStep(1); });
    Cmd_AddCommand("vr_flat_prl_lock_prev", [] { lockStep(-1); });
    reloadsys::init();
    (void)reloadsys::load();
}

bool pouchShown()
{
    return flatplay::active() && (cl.stats[protocol::STAT_QVR_FLATRELOAD] & procOnBit) != 0;
}

glm::vec3 pouchOffset(float bodyYaw)
{
    if (!pouchShown())
    {
        return glm::vec3{0.f};
    }
    return fromBody({vr_flat_ammo_pouch_x.value, vr_flat_ammo_pouch_y.value, vr_flat_ammo_pouch_z.value}, bodyYaw);
}

glm::vec3 pouchTurn()
{
    return pouchShown()
               ? glm::vec3{vr_flat_ammo_pouch_pitch.value, vr_flat_ammo_pouch_yaw.value, vr_flat_ammo_pouch_roll.value}
               : glm::vec3{0.f};
}

float pouchScale(float headsetScale)
{
    return pouchShown() ? vr_flat_ammo_pouch_scale.value : headsetScale;
}

void frame(bool on)
{
    if (!on)
    {
        // (reloadcrash: before anything samples the trip: a trip still on from the frame before would read the drawn
        // hands and the player, which may be gone)
        putOff(seatState());
        return;
    }
    double dt     = ps().lastTime > -1e8 ? vr_gametime - ps().lastTime : 0.0;
    ps().lastTime = vr_gametime;
    dt            = za::clamp(dt, 0.0, 0.1);
    Trip& t       = ps().trip;
    // flatfix (his words 2026-12-01 item 19: the right mouse button mid-reload "causes both the hand to punch and enter
    // ADS at the same time. The punch should not happen, we should just enter ADS and interrupt the reload"): the
    // ironsight asked for (its press, held or toggled on, or vr_flat_aim) cancels the trip; the free hand goes back to
    // the gun's grip for it. The round it carried is no prop to strike with (flatplay routeButtons): the button aims.
    const bool adsNow   = flatsight::adsWanted();
    const bool adsAsked = adsNow && !ps().adsWas;
    ps().adsWas         = adsNow;
    if (dt > 0.0)
    {
        tracePath(); // (vr_flat_prl_path: as placed last frame)
        if (TripSample ts; t.on && !lk().on && poseSample(ts.pose))
        {
            ts.frame                                             = host_framecount;
            ts.key                                               = t.key;
            ts.t                                                 = t.t;
            ts.fromAsLock                                        = t.fromAsLock;
            ts.ending                                            = t.ending;
            ts.prevT                                             = t.prevKey >= 0 ? t.prevT : 0.f;
            tripSamples.at[tripSamples.count++ % tripSampleKeep] = ts;
        }
        if (PoseSample p; vr_flat_prl_posetrace.value && poseSample(p))
        {
            // (reloadstudio4: as drawn last frame, with last frame's key and share)
            // (Two short lines: the console wraps long ones.)
            Con_Printf("fprl_trace: %s %d %.3f hand %.2f %.2f %.2f turn %.1f %.1f %.1f\n",
                       p.lock ? "lock" : "trip",
                       p.key + 1,
                       p.t,
                       p.handPos.x,
                       p.handPos.y,
                       p.handPos.z,
                       p.handRot.x,
                       p.handRot.y,
                       p.handRot.z);
            // (q: the drawn free hand off the hand the keys placed: units, degrees)
            glm::vec3 fp{0.f}, fr{0.f};
            float     qPos = -1.f, qTurn = -1.f;
            if (view::drawnHandPose(p.lock ? lk().free : ps().trip.free, fp, fr))
            {
                const glm::mat3 a = held::axesFromAngles(&fr[0], true), b = held::axesFromAngles(&ps().appliedRot[0], true);
                const glm::mat3 rel = glm::transpose(a) * b;
                qPos                = glm::distance(fp, ps().appliedPos);
                qTurn = glm::degrees(za::acos(za::clamp((rel[0][0] + rel[1][1] + rel[2][2] - 1.f) * 0.5f, -1.f, 1.f)));
                // (c: hands::current's free hand off the placed one, the view's input)
                const int       ff   = p.lock ? lk().free : ps().trip.free;
                const glm::mat3 c    = held::axesFromAngles(&hands::current().rot[ff][0], true);
                const glm::mat3 relc = glm::transpose(c) * b;
                Con_Printf("fprl_trace3: c %.2f %.1f\n",
                           glm::distance(hands::current().pos[ff], ps().appliedPos),
                           glm::degrees(za::acos(za::clamp((relc[0][0] + relc[1][1] + relc[2][2] - 1.f) * 0.5f, -1.f, 1.f))));
            }
            Con_Printf("fprl_trace2: d %.1f %.1f %.1f p %.1f b %.1f %.1f %.1f g %.1f %.1f %.1f q %.2f %.1f\n",
                       p.drawnRot.x,
                       p.drawnRot.y,
                       p.drawnRot.z,
                       p.palmTurn,
                       p.freeBodyRot.x,
                       p.freeBodyRot.y,
                       p.freeBodyRot.z,
                       p.gunBodyRot.x,
                       p.gunBodyRot.y,
                       p.gunBodyRot.z,
                       qPos,
                       qTurn);
            // (reloadstudio5: the eases on top of the keys: the free hand on the drawn gun, the stance's look, the
            // grip's pin, the two-handed aim, the gun's open pose)
            const int tf = p.lock ? lk().free : ps().trip.free;
            Con_Printf("fprl_trace4: attach %.2f look %.2f pin %.2f two %.2f open %.2f stance %.2f %.2f %.2f\n",
                       dg().share,
                       flatsight::lookShare(tf),
                       flatsight::pinShare(tf),
                       twohand::transition(1 - tf),
                       flatreload::openShare(1 - tf),
                       flatsight::stanceRaw(),
                       flatsight::stanceShare(1 - tf),
                       stanceLeave());
            Con_Printf("fprl_trace5: free %.2f %.2f %.2f gun %.2f %.2f %.2f pouch %.2f %.2f %.2f\n",
                       p.freeBodyPos.x,
                       p.freeBodyPos.y,
                       p.freeBodyPos.z,
                       p.gunBodyPos.x,
                       p.gunBodyPos.y,
                       p.gunBodyPos.z,
                       ps().tracePouch.x,
                       ps().tracePouch.y,
                       ps().tracePouch.z);
            // (reloadstudio6: the free hand as the keys placed it last, the same frame: body frame off the player)
            const glm::vec3 me         = geom::vec(cl_entities[cl.viewentity].origin);
            const glm::vec3 placedBody = toBody(ps().appliedPos - me, hands::current().bodyYaw);
            const glm::vec3 ownBody    = toBody(ps().ownPos - me, hands::current().bodyYaw);
            Con_Printf("fprl_trace6: placed %.2f %.2f %.2f own %.2f %.2f %.2f carried %d grip %.2f\n",
                       placedBody.x,
                       placedBody.y,
                       placedBody.z,
                       ownBody.x,
                       ownBody.y,
                       ownBody.z,
                       carriedEnt(tf),
                       ps().grip);
        }
    }
    const float   step = static_cast<float>(dt);
    const Reload* r    = t.on ? reloadOf(t.weapon) : nullptr;
    const Key*    key  = r && t.key >= 0 ? &r->keys[t.key] : nullptr;
    // The drawn free hand on the drawn gun: eased in as the item sets off for its destination, out as the hand leaves it.
    {
        // (reloadstudio5: by the keys' own time under a trip or the lock, in step with them: apply, attachAt. Here only
        // with neither: eased off.)
        const float rate = step / attachTime;
        dg().share       = lk().on || (t.on && key) ? dg().share : za::max(0.f, dg().share - rate);
        // The free hand's fingers: a headset's grip on the item while it holds one (gripShare), eased in and out.
        const bool  holds = lk().on ? lk().pair : (t.on && carriedEnt(t.free) > 0);
        const float grip  = step / gripTime;
        ps().grip         = holds ? za::min(1.f, ps().grip + grip) : za::max(0.f, ps().grip - grip);
    }
    const int bits   = cl.stats[protocol::STAT_QVR_FLATRELOAD];
    int       upHand = -1;
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        const bool up = (bits & (procBitBase << h)) != 0;
        if (up && !ps().bitUp[h])
        {
            ps().trips++;
            upHand = h;
        }
        ps().bitUp[h] = up;
    }
    // The key-pose lock: held there, the trip's steps not run (a reload started under it isn't driven).
    if (const int value = lockValue(); value != 0)
    {
        if (vr_flat_proc_reload_debug.value >= 2.f && lk().on && dt > 0.0)
        {
            traceGun();
        }
        if (lockFrame(value))
        {
            return;
        }
    }
    else if (lk().on)
    {
        // Let go: the reload's end played from where the lock drew the hands (as a cancel's).
        lk().on    = false;
        lk().shown = -100;
        t          = Trip{};
        t.on       = true;
        t.weapon   = lk().weapon;
        t.gun      = lk().gun;
        t.free     = lk().free;
        t.last     = lk().last;
        if (debugOn())
        {
            Con_Printf("flatprocreload: the lock let go\n");
        }
        toEnding("the lock let go");
        upHand = -1;
        r      = reloadOf(t.weapon);
    }
    if (upHand >= 0 && (!t.on || t.ending))
    {
        const Reload* nr = reloadOf(reloadIdOf(upHand));
        if (nr)
        {
            t.startOpen = 0.f;
            if (!t.on)
            {
                // reloadstudio5: a gun drawn open (the super shotgun broken open after its shots, the revolver swung
                // out): its open pose becomes the first key's start, eased out by that key, as the Reload Studio's lock
                // plays it (before, it eased out on its own clock on top of the keys: 25 degrees off the studio's
                // midway through the present key).
                t.last       = Offsets{};
                float amount = 0.f;
                if (const int kind = flatreload::openPoseNow(upHand, amount); kind != 0)
                {
                    flatreload::openPoseOf(upHand, kind, amount, t.last.gunRot, t.last.gunOfs);
                    t.startOpen = amount;
                }
            }
            t.fireUp  = t.on ? t.fireUp : !client::attacking(upHand);
            t.on      = true;
            t.ending  = false;
            t.gunHome = false;
            t.weapon  = nr->weapon;
            useItemOf(t.weapon);
            t.gun     = upHand;
            t.free    = 1 - upHand;
            t.hadItem = false;
            t.key     = -1;
            // reloadstudio6: the look on the free hand now (a long gun's stance: the hand on its hotspot), taken off in
            // step with the first key (lookLeave), as the studio's lock shows it.
            t.lookFrom      = flatsight::lookRaw(t.free);
            t.pinFrom       = flatsight::pinShare(t.free);
            t.carryFrom     = flatsight::pinTakes(t.free) ? 1 : 0;
            const int first = reloadsys::firstKey(*nr, false, [&](Cond c) { return condMet(c, t.gun); });
            if (first >= 0)
            {
                startKey(first, "the server's reload starts");
                t.firstKey = true;
            }
            else
            {
                endTrip();
            }
            r = nr;
        }
    }
    if (vr_flat_proc_reload_debug.value >= 2.f && t.on && dt > 0.0)
    {
        traceGun(); // (as drawn last frame: before this frame's step)
    }
    if (!t.on || !r || t.key < 0)
    {
        t.on = t.on && r && t.key >= 0;
        return;
    }
    const bool up     = ps().bitUp[t.gun];
    const bool firing = client::attacking(t.gun);
    t.fireUp          = t.fireUp || !firing;
    if (!t.ending)
    {
        if (!up)
        {
            toEnding("the server's reload is over");
        }
        else if (firing && (clipOf(t.gun) > 0 || t.fireUp))
        {
            // (with a round in to fire or pressed afresh (a dry click): an empty clip's trigger held on from before only
            // clicks, as the server's VR_FlatReload_ProcFrame. reloadcancel: the button itself held back, sendFire.)
            cancelByShot();
        }
        else if (flatplay::punching(t.free) || flatplay::punching(t.gun) || flatplay::shoving(t.free) ||
                 flatplay::shoving(t.gun))
        {
            cancel("a quick melee", true);
        }
        else if (adsAsked)
        {
            cancel("the ironsight", true);
        }
        if (!t.on)
        {
            return;
        }
    }
    if (const HeldShot& q = ps().shot[t.gun];
        q.on && vr_gametime - q.at >= static_cast<double>(za::max(0.f, vr_flat_prl_shot_wait.value)))
    {
        t.gunHome = true; // (reloadcancel: before this frame's pose, so the move sends the gun back: sendFire)
    }
    measurePort(t.gun);
    measureDest(t.gun, *r);
    key = &r->keys[t.key];
    // (reloadstudio2: the gun's speed and vr_reload_speed scale every key's times: `since` below in the keys' own seconds.)
    const float speed = reloadsys::playSpeed(*r);
    // (reloadcancel: a shot waiting for the gun: the end played vr_flat_prl_shot_rush times faster.)
    const float rush      = t.ending && ps().shot[t.gun].on ? za::max(1.f, vr_flat_prl_shot_rush.value) : 1.f;
    t.t                   = za::min(1.f, t.t + step * speed * rush / reloadsys::handTime(*key));
    t.gt                  = za::min(1.f, t.gt + step * speed * rush / reloadsys::gunTime(*key));
    const double since    = (vr_gametime - t.keyAt) * static_cast<double>(speed);
    const int    carried  = carriedEnt(t.free);
    const float  failsafe = timeOf(vr_flat_prl_failsafe, 0.05f);
    const auto   cond     = [&](Cond c) { return condMet(c, t.gun); };
    // The key's open / close / eject at its start (eject, reloadmags: the magazine let out).
    if (!t.actionSent && (key->action == Action::Open || key->action == Action::Close || key->action == Action::Eject))
    {
        t.actionSent  = true;
        const int imp = key->action == Action::Open ? 107 : key->action == Action::Close ? 108 : 109;
        Cbuf_InsertText(imp == 107 ? "impulse 107\n" : imp == 108 ? "impulse 108\n" : "impulse 109\n");
        if (debugOn())
        {
            Con_Printf("flatprocreload: impulse %d: the gun %s\n",
                       imp,
                       imp == 107   ? "opened"
                       : imp == 108 ? "closed"
                                    : "lets its magazine out");
        }
    }
    // The item gone from the hand (seated, or lost) on its way: on after the insert's key at once.
    const int insert = reloadsys::insertKey(*r);
    if (carried > 0 && !t.hadItem && !t.ending)
    {
        t.hadItem     = true;
        t.measured    = false;
        t.clipAtCarry = clipOf(t.gun);
    }
    if (t.hadItem && !t.measured && carried > 0)
    {
        t.measured = measureRound(t.free); // (until its entity is in the hand as drawn)
    }
    if (carried > 0)
    {
        ps().aimed = ps().chamber;
    }
    if (t.hadItem && carried == 0 && !t.ending)
    {
        t.hadItem     = false;
        const bool in = clipOf(t.gun) > t.clipAtCarry;
        (in ? ps().seated : ps().dropped)++;
        if (debugOn())
        {
            Con_Printf("flatprocreload: the round %s (key %d %s %.2f s in; clip %d; fingers %.2f, grip %.2f; aimed at chamber %d)\n",
                       in ? "went in" : "left the hand",
                       t.key + 1,
                       key->name,
                       since,
                       clipOf(t.gun),
                       view::drawnGripCurl(t.free),
                       gripShare(t.free),
                       ps().aimed);
        }
        const int n = insert >= 0 ? reloadsys::nextKey(*r, insert, up, cond) : -1;
        if (!up)
        {
            toEnding(in ? "seated: the gun is full" : "lost on the way: the reload is over");
        }
        else if (n >= 0)
        {
            startKey(n, in ? "seated: the next round" : "lost on the way: another");
        }
        else
        {
            toEnding(in ? "seated: the last key" : "lost on the way");
        }
        return;
    }
    bool done = t.t >= 1.f;
    // (vr_flat_prl_hold N, a test aid: held at key N's end, no failsafe, until it is set back; an ending's key too:
    // reloadstudio3's frame strip shows the return to the grip.)
    const bool holdHere = static_cast<int>(vr_flat_prl_hold.value) == t.key + 1;
    switch (key->action)
    {
        case Action::Take:
            // (Sent again every 0.1 s while nothing comes: the server may see the hand at another hotspot for a frame,
            // its place sent with the move; seen once sliding at 60 fps, reloadsys's matrix.)
            if (t.takeSent && carried == 0 && vr_gametime - t.takeAt >= 0.1)
            {
                t.takeSent = false;
            }
            if (!t.takeSent && hands::current().hotspot[t.free] == body::HS_AMMO_POUCH && carried == 0)
            {
                Cbuf_InsertText("impulse 99\n");
                t.takeSent = true;
                t.takeAt   = vr_gametime;
                ps().takes++;
                if (debugOn())
                {
                    Con_Printf("flatprocreload: impulse 99: the %s hand takes from the pouch (%.2f s in)\n",
                               handName(t.free),
                               since);
                }
            }
            done = carried > 0 && since >= static_cast<double>(reloadsys::handTime(*key)) - 1e-4;
            if (carried == 0 && since >= static_cast<double>(reloadsys::handTime(*key) + failsafe * speed))
            {
                ps().failsafes++;
                cancel(t.takeSent ? "failsafe: the pouch gave nothing" : "failsafe: the hand never reached the pouch's hotspot",
                       true);
                return;
            }
            break;
        case Action::Insert:
            done = false;
            if (t.t >= 1.f)
            {
                if (!t.atPort)
                {
                    t.atPort       = true;
                    t.atPortAt     = vr_gametime;
                    ps().insertGap = ps().portGap;
                }
                else if (vr_gametime - t.atPortAt >= static_cast<double>(failsafe) && !holdHere)
                {
                    ps().failsafes++;
                    cancel("failsafe: the round wasn't seated at the port", true);
                    return;
                }
            }
            break;
        default:
            break;
    }
    if (!done || holdHere)
    {
        return;
    }
    // A key between the take and the insert waits for nothing more; the last key also for the gun's pose.
    const int n = reloadsys::nextKey(*r, t.key, up && !t.ending, cond);
    if (n < 0)
    {
        if (t.gt >= 1.f)
        {
            endTrip();
        }
        return;
    }
    if (!t.ending && !up && !r->keys[n].finish)
    {
        toEnding("the server's reload is over");
        return;
    }
    startKey(n, "the key's end");
}

void apply(hands::State& s)
{
    if (lk().on)
    {
        applyLock(s);
        return;
    }
    Trip&         t = ps().trip;
    const Reload* r = t.on ? reloadOf(t.weapon) : nullptr;
    if (!r || t.key < 0 || t.key >= r->keyCount)
    {
        ps().gunNow = Offsets{};
        return;
    }
    if (t.snap)
    {
        t.snap = false;
        if (t.prevKey >= 0 && t.prevKey < r->keyCount)
        {
            // (The key before at the shares it got to: done, its end. Its start, t.from, still the key before's.)
            hands::State tmp = s;
            Offsets      prevEnd;
            playKey(tmp, t.free, t.gun, *r, t.prevKey, t.from, t.prevT, t.prevGt, prevEnd);
            t.last = prevEnd;
        }
        t.from = t.last;
        // reloadstudio4 (the match test): whether the key starts where the lock starts it (the keys before it at their ends).
        Offsets lockFrom = startOf(t.gun, r->weapon, t.startOpen > 0.f);
        if (t.key > 0)
        {
            keyEnd(s, t.free, t.gun, *r, t.key - 1, lockFrom, lockFrom);
        }
        const auto turnGap   = turnGapDeg;
        const bool handAlike = t.from.hand == lockFrom.hand &&
                               (!t.from.hand || (glm::distance(t.from.handOfs, lockFrom.handOfs) < 0.3f &&
                                                 turnGap(t.from.handRot, lockFrom.handRot) < 1.f));
        t.fromAsLock         = handAlike && glm::distance(t.from.gunOfs, lockFrom.gunOfs) < 0.3f &&
                               turnGap(t.from.gunRot, lockFrom.gunRot) < 1.f;
    }
    ps().ownPos = s.pos[t.free];
    playKey(s, t.free, t.gun, *r, t.key, t.from, t.t, t.gt, t.last);
    if (t.gunHome)
    {
        // (reloadcancel: a held shot waited its longest: the gun in its own pose at once, the shot along its own aim.
        // The keys play on from where they were: the free hand's way back, the end's close.)
        s.rot[t.gun] -= t.last.gunRot;
        s.pos[t.gun] -= fromBody(t.last.gunOfs, s.bodyYaw);
        ps().gunNow.gunRot = ps().gunNow.gunOfs = glm::vec3{0.f};
    }
    dg().share      = attachAt(*r, t.key, t.t, t.attachFrom, itemKey(*r, t.key));
    t.placed        = {s.pos[t.free], s.rot[t.free], s.pos[t.gun], s.rot[t.gun], true};
    ps().appliedPos = s.pos[t.free];
    ps().appliedRot = s.rot[t.free];
    if (carriedEnt(t.free) <= 0)
    {
        ps().portGap = -1.f;
    }
}

float gripShare(int h)
{
    const int f = lk().on ? lk().free : ps().trip.free;
    return busy(h) && h == f ? geom::smooth01(ps().grip) : 0.f;
}

void noteDrawn(const hands::State& s, int hand, const glm::vec3& pos, const glm::vec3& rot)
{
    const int g = lk().on ? lk().gun : ps().trip.gun;
    if (hand != g || (!lk().on && !ps().trip.on))
    {
        return;
    }
    dg() = DrawnGun{s.pos[hand], s.rot[hand], pos, rot, hand, host_framecount, dg().share};
}

void attachDrawn(const hands::State& s, int hand, glm::vec3& pos, glm::vec3& rot)
{
    const int f = lk().on ? lk().free : ps().trip.free;
    if (!busy(hand) || hand != f || dg().share <= 0.f || dg().hand != 1 - hand || host_framecount - dg().frame > 1)
    {
        return;
    }
    // The game's free hand from the game's gun hand, put on the gun hand as drawn (its sway, its own drawn turn).
    const int       g     = 1 - hand;
    const glm::mat3 turn  = held::axesFromAngles(&dg().drawnRot[0], true) *
                            glm::transpose(held::axesFromAngles(&dg().gameRot[0], true));
    const glm::vec3 onGun = s.pos[g] + (dg().drawnPos - dg().gamePos) + turn * (s.pos[hand] - s.pos[g]);
    glm::vec3       onRot;
    held::anglesFromAxes(turn * held::axesFromAngles(&s.rot[hand][0], true), &onRot[0], true);
    const float k = geom::smooth01(dg().share);
    pos += (onGun - pos) * k;
    rot = flatplay::blendHandAngles(rot, onRot, k);
}

bool portNow(const hands::State& s, int g, glm::vec3& port)
{
    const bool trip = ps().trip.on && !ps().trip.ending && g == ps().trip.gun;
    if (!trip || !ps().portKnown || !s.loadPortValid[g])
    {
        return false;
    }
    port = s.pos[g] + held::axesFromAngles(&s.rot[g][0], true) * ps().portIn;
    return true;
}

bool posesGun(int h)
{
    return (ps().trip.on && h == ps().trip.gun) || (lk().on && h == lk().gun);
}

namespace
{
bool lockStartOpen(int g)
{
    // (vr_flat_prl_lock_open: the studio's preview of either start; the match test's, as the real reload started.)
    const int want = static_cast<int>(vr_flat_prl_lock_open.value);
    if (want >= 0)
    {
        return want > 0;
    }
    return weaponOf(g) == WID_REVOLVER ? (revolverBits(g) & rvOpenBit) != 0 : (flagsOf(g) & qvr::weaponflags::ssgOpen) != 0;
}

// The lock's gun in hand `h` as a real reload has it on the locked key: from the gun as the server has it, the keys
// played to it (a key played once at its end: the lock's own key at its end, the scrub's before it): open from an Open
// key to a Close key (the super shotgun broken open, the revolver swung out), its magazine out from an Eject key to an
// Insert key. False: not the lock's gun.
[[nodiscard]] bool lockGunState(int h, bool& open, bool& magOut)
{
    const Reload* r = lk().on && h == lk().gun ? reloadOf(lk().weapon) : nullptr;
    if (!r)
    {
        return false;
    }
    open             = lockStartOpen(h);
    magOut           = (flagsOf(h) & noMagFlag) != 0;
    const int played = lk().t >= 1.f ? lk().key : lk().key - 1;
    for (int i = 0; i <= played && i < r->keyCount; i++)
    {
        const Action a = r->keys[i].action;
        open           = a == Action::Open ? true : a == Action::Close ? false : open;
        magOut         = a == Action::Eject ? true : a == Action::Insert ? false : magOut;
    }
    // reloadstudio6: an Eject key lets the magazine out at its start (a real reload's impulse 109 goes then), so the
    // lock has it out all through the key, as the game does a few frames in (the super nailgun's stance let go with its
    // magazine's grip: stanceLeave).
    magOut = magOut || (lk().key >= 0 && lk().key < r->keyCount && r->keys[lk().key].action == Action::Eject);
    return true;
}
} // namespace

bool lockOpens(int h)
{
    bool open = false, magOut = false;
    return lockGunState(h, open, magOut) && open && (weaponOf(h) == WID_SUPER_SHOTGUN || weaponOf(h) == WID_REVOLVER);
}

int lockWeaponFlags(int h, int flags)
{
    bool open = false, magOut = false;
    if (!lockGunState(h, open, magOut))
    {
        return flags;
    }
    flags = open && weaponOf(h) == WID_SUPER_SHOTGUN ? flags | qvr::weaponflags::ssgOpen : flags & ~qvr::weaponflags::ssgOpen;
    return magOut ? flags | noMagFlag : flags & ~noMagFlag;
}

int lockRevolverBits(int h, int bits)
{
    if (!lockOpens(h) || weaponOf(h) != WID_REVOLVER)
    {
        return bits;
    }
    // Swung out, its spent shells out as flat play's swing-out throws them (QC VR_FlatReload_RvEjectFrame), the live kept.
    for (int i = 0; i < rvChambers; i++)
    {
        bits = ((bits >> (2 * i)) & 3) == 2 ? bits & ~(3 << (2 * i)) : bits;
    }
    // reloadstudio5: a full cylinder (as after a reload) shown emptied, every shell spent and out: the keys' item goes into
    // the chambers a real reload fills first (measureDest), not the face's middle, turned another way (55 degrees off).
    bool anyEmpty = false;
    for (int i = 0; i < rvChambers; i++)
    {
        anyEmpty = anyEmpty || ((bits >> (2 * i)) & 3) == 0;
    }
    bits = anyEmpty ? bits : bits & ~((1 << (2 * rvChambers)) - 1);
    return bits | rvOpenBit;
}

bool freesForGrip(int h)
{
    const bool lock = lk().on && h == lk().free;
    if (!lock && !(ps().trip.on && ps().trip.ending && h == ps().trip.free))
    {
        return false;
    }
    const Reload* r = reloadOf(lock ? lk().weapon : ps().trip.weapon);
    const int     k = lock ? lk().key : ps().trip.key;
    return r && k >= 0 && k < r->keyCount && r->keys[k].finish && r->keys[k].target == Target::Rest;
}

float returnShare(int h)
{
    const bool lock = lk().on;
    if (lock ? h != lk().free : !(ps().trip.on && ps().trip.ending && h == ps().trip.free))
    {
        return -1.f;
    }
    if (!freesForGrip(h))
    {
        return -1.f;
    }
    // (reloadfix7: the lock's return as a trip's. A finish key to Rest after another, the super shotgun's close after
    // its return, the revolver's return after its close: the hand on the grip already, all of it.)
    const Reload* r = reloadOf(lock ? lk().weapon : ps().trip.weapon);
    const int     k = lock ? lk().key : ps().trip.key;
    if (r && k > 0 && r->keys[k - 1].finish && r->keys[k - 1].target == Target::Rest)
    {
        return 1.f;
    }
    return za::clamp(lock ? lk().t : ps().trip.t, 0.f, 1.f);
}

float lookLeave(int h)
{
    if (lk().on)
    {
        // (The lock's gun is held one-handed: the look the stance would have on the hand, settled, as the trip's start has it.)
        const float from = h == lk().free && lk().key == 0 ? lk().lookFrom : 0.f;
        return from > 0.f ? from * (1.f - za::clamp(lk().t, 0.f, 1.f)) : -1.f;
    }
    const Trip& t = ps().trip;
    return t.on && !t.ending && t.firstKey && h == t.free && t.lookFrom > 0.f
               ? t.lookFrom * (1.f - za::clamp(t.t, 0.f, 1.f))
               : -1.f;
}

bool takesAtPouch(int h)
{
    const Trip&   t = ps().trip;
    const Reload* r = !lk().on && t.on && !t.ending && h == t.free ? reloadOf(t.weapon) : nullptr;
    if (!r || t.key < 0 || t.key >= r->keyCount || t.t < 1.f || carriedEnt(h) > 0)
    {
        return false;
    }
    const Key& k = r->keys[t.key];
    return k.action == Action::Take && k.target == Target::Pouch;
}

float stanceLeave()
{
    const bool    lock = lk().on;
    const Reload* r    = reloadOf(lock ? lk().weapon : ps().trip.weapon);
    const int     k    = lock ? lk().key : ps().trip.key;
    if (!r || k < 0 || k >= r->keyCount || r->keys[k].action != Action::Eject ||
        (!lock && (!ps().trip.on || ps().trip.ending)))
    {
        return -1.f;
    }
    return (lock ? lk().stanceFrom : ps().trip.stanceFrom) * (1.f - za::clamp(lock ? lk().t : ps().trip.t, 0.f, 1.f));
}

int carryHeld(int h)
{
    if (lk().on)
    {
        return h == lk().free ? lk().carryFrom : -1;
    }
    return ps().trip.on && h == ps().trip.free ? ps().trip.carryFrom : -1;
}

bool busy(int h)
{
    return (ps().trip.on && h == ps().trip.free) || (lk().on && h == lk().free);
}

bool holdsBack(const cvar_s& key)
{
    const Trip& t = ps().trip;
    if (!t.on)
    {
        return false;
    }
    for (const HandsKey& k : handsKeys)
    {
        if (k.key != &key)
        {
            continue;
        }
        if (!t.ending)
        {
            cancel(k.why, true);
            return true;
        }
        return ps().bitUp[t.gun]; // (cancelled: the press waits for the server's reload to stop, its round back in the pouch)
    }
    return false;
}

bool sendFire(int h, bool fire)
{
    if (h < 0 || h >= HAND_COUNT)
    {
        return fire;
    }
    HeldShot& q = ps().shot[h];
    q.passing   = q.passing && fire;
    if (q.passing)
    {
        return true; // (the held shot went with the button still down: an automatic gun fires on)
    }
    if (q.on && weaponOf(h) != q.weapon)
    {
        // (revseat: its gun gone from the hand, switched or dropped, before it went: never the next gun's shot. The
        // button still down fires that one, as holding fire over a switch always does.)
        if (debugOn())
        {
            Con_Printf("flatprocreload: the %s hand's held shot dropped: its gun left the hand\n", handName(h));
        }
        q = HeldShot{};
    }
    Trip&      t   = ps().trip;
    float      deg = 0.f, units = 0.f;
    const bool onGun = gunOff(h, deg, units) && !lk().on;
    const bool off   = onGun && (deg > za::max(0.f, vr_flat_prl_shot_deg.value) ||
                                 units > za::max(0.f, vr_flat_prl_shot_units.value));
    if (fire && !q.on && onGun)
    {
        // A shot that cancels the trip (with a round in to fire, or pressed afresh: frame's own test, whichever asks
        // first), or one while the end's keys play: held while the gun is off its pose. A trigger held on from before
        // on an empty clip neither cancels nor fires (the game's own test): passed as ever.
        const bool cancels = !t.ending && (clipOf(h) > 0 || t.fireUp);
        if (!cancels && (!t.ending || !off))
        {
            return fire;
        }
        if (cancels)
        {
            cancelByShot();
        }
        q = HeldShot{true, vr_gametime, false, shotOffNow(h), weaponOf(h)};
        ps().shots.held++;
        if (debugOn())
        {
            Con_Printf(
                "flatprocreload: the %s hand's shot held: the gun %.1f deg %.2f units off its pose, the shot %.1f deg "
                "off the crosshair\n",
                handName(h),
                deg,
                units,
                q.pressDeg);
        }
    }
    if (!q.on)
    {
        return fire; // (a press on the gun of a trip is held above: only a let-go button or another hand's here)
    }
    const double waited = vr_gametime - q.at;
    if (off)
    {
        if (waited >= static_cast<double>(za::max(0.f, vr_flat_prl_shot_wait.value)))
        {
            t.gunHome = true; // (waited its longest: the gun back at once, the shot with the next frame's pose)
        }
        return false;
    }
    // The gun is back (or the trip is over): the shot goes now, once even if the button was let go meanwhile.
    ShotReport& r = ps().shots;
    r.forced += onGun && t.gunHome ? 1 : 0;
    r.delay    = static_cast<float>(waited);
    r.gunDeg   = deg;
    r.gunUnits = units;
    r.shotDeg  = shotOffNow(h);
    r.pressDeg = q.pressDeg;
    if (debugOn())
    {
        Con_Printf(
            "flatprocreload: the %s hand's held shot goes %.3f s after its press%s: the gun %.1f deg %.2f units off "
            "its pose, the shot %.1f deg off the crosshair (%.1f as pressed)\n",
            handName(h),
            waited,
            onGun && t.gunHome ? " (waited its longest: the gun put back)" : "",
            deg,
            units,
            r.shotDeg,
            r.pressDeg);
    }
    q = HeldShot{false, 0.0, fire, -1.f, 0};
    return true;
}

bool lockPair(int& hand, float& scale)
{
    hand  = lk().free;
    scale = item().scale;
    return lk().on && lk().pair;
}

int lockItemSkin()
{
    return lk().weapon == WID_REVOLVER ? 1 : 0; // (reloadmuzzle: the revolver's blue slugs)
}

glm::vec3 lockPairPlace(const glm::vec3& handPos, const glm::vec3& handRot, glm::mat3& axes)
{
    const glm::mat3 hand = held::axesFromAngles(&handRot[0], true);
    axes                 = hand * item().axes;
    return handPos + hand * item().at;
}

const char* lockItemModel()
{
    return lockItemModelFor(lk().weapon);
}

namespace
{
const char* lockItemModelFor(int rid)
{
    switch (reloadsys::baseWeaponOf(rid)) // (reloadnew: a variant's item is its base gun's: a handful drawn as a pair, a cell)
    {
        case WID_NAILGUN:
            return "progs/vr_mag_nail.mdl";
        case WID_SUPER_NAILGUN:
            return "progs/vr_mag_snail.mdl";
        case WID_LIGHTNING:
            return "progs/vr_mag_light.mdl";
        case WID_NAILPISTOL:
            return "progs/vr_mag_npistol.mdl";
        // (reloadmuzzle: the launchers' rounds, the revolver's slugs.)
        case WID_ROCKET_LAUNCHER:
            return "progs/vr_round_rocket.mdl";
        case WID_GRENADE_LAUNCHER:
            return "progs/grenade.mdl";
        case WID_PROXIMITY_GUN:
            return "progs/proxbomb.mdl";
        case WID_REVOLVER:
            return vr_revolver_shell_pairs.ofThisSeat() != 0.f ? "progs/vr_shell_pair.mdl" : "progs/vr_shell_live.mdl";
        default:
            return "progs/vr_shell_pair.mdl";
    }
}
} // namespace

Status status()
{
    Status st;
    st.locked          = lk().on;
    st.lockKey         = lk().on ? lk().key : -1;
    st.lockShare       = lk().t;
    st.lockGun         = lk().on ? lk().gun : lockGun();
    st.lockWeapon      = st.lockGun >= 0 ? reloadIdOf(st.lockGun) : 0;
    st.tripOn          = ps().trip.on;
    st.tripWeapon      = ps().trip.weapon;
    st.tripKey         = ps().trip.key;
    st.tripShare       = ps().trip.t;
    st.tripFromAsLock  = ps().trip.fromAsLock;
    st.tripStartedOpen = ps().trip.startOpen > 0.f;
    st.tripEnding      = ps().trip.ending;
    st.portGap         = ps().portGap;
    st.insertGap       = ps().insertGap;
    st.trips           = ps().trips;
    st.seated          = ps().seated;
    st.dropped         = ps().dropped;
    st.cancels         = ps().cancels;
    st.failsafes       = ps().failsafes;
    st.lastCancel      = ps().lastCancel;
    return st;
}

bool poseSample(PoseSample& out)
{
    const bool          lock = lk().on;
    const int           f    = lock ? lk().free : ps().trip.free;
    const int           g    = 1 - f;
    glm::vec3           gp, gr, fp, fr;
    view::DrawnHandDiag d;
    // (reloadcrash: the player's entity read below, gone between a map's end and the next one's signon)
    if (cls.signon != SIGNONS || cl_entities == nullptr || cl.viewentity <= 0 || cl.viewentity >= cl_max_edicts ||
        (!lock && !ps().trip.on) || !view::drawnHandPose(g, gp, gr) || !view::drawnHandPose(f, fp, fr) ||
        !view::drawnHandDiag(f, d))
    {
        return false;
    }
    const glm::mat3 toGun     = glm::transpose(held::axesFromAngles(&gr[0], true));
    const auto      relAngles = [&](const glm::mat3& axes)
    {
        glm::vec3 a;
        held::anglesFromAxes(toGun * axes, &a[0], true);
        return a;
    };
    PoseSample p;
    p.lock     = lock;
    p.key      = lock ? lk().key : ps().trip.key;
    p.t        = lock ? lk().t : ps().trip.t;
    p.handPos  = toGun * (fp - gp);
    p.handRot  = relAngles(held::axesFromAngles(&fr[0], true));
    p.drawnPos = toGun * (d.origin - gp);
    p.drawnRot = relAngles(held::axesFromAngles(&d.angles[0], false));
    glm::vec3 itemAt{0.f};
    glm::mat3 itemAxes{1.f};
    if (lock && lk().pair)
    {
        itemAt      = lockPairPlace(fp, fr, itemAxes);
        p.item      = true;
        p.itemModel = lockItemModel();
    }
    else if (const int ent = carriedEnt(f); !lock && ent > 0 && ent < cl.num_entities)
    {
        const entity_t& e = cl_entities[ent];
        itemAt            = geom::vec(e.origin);
        itemAxes          = held::axesFromAngles(&e.angles[0], false);
        p.item            = true;
        p.itemModel       = e.model ? e.model->name : "";
        p.itemFrame       = e.frame;
    }
    if (p.item)
    {
        p.itemPos              = toGun * (itemAt - gp);
        p.itemRot              = relAngles(itemAxes);
        const glm::mat3 toHand = glm::transpose(held::axesFromAngles(&fr[0], true));
        p.inHandPos            = toHand * (itemAt - fp);
        held::anglesFromAxes(toHand * itemAxes, &p.inHandRot[0], true);
    }
    const glm::vec3 me = geom::vec(cl_entities[cl.viewentity].origin);
    p.gunAt            = gp - me;
    p.gunRot           = gr;
    p.freeAt           = fp - me;
    {
        const hands::State& hs = hands::current();
        const glm::vec3     bodyAngles{0.f, hs.bodyYaw, 0.f};
        const glm::mat3     toBodyAxes = glm::transpose(held::axesFromAngles(&bodyAngles[0], true));
        p.freeBodyPos                  = toBodyAxes * (fp - me);
        p.gunBodyPos                   = toBodyAxes * (gp - me);
        held::anglesFromAxes(toBodyAxes * held::axesFromAngles(&fr[0], true), &p.freeBodyRot[0], true);
        held::anglesFromAxes(toBodyAxes * held::axesFromAngles(&gr[0], true), &p.gunBodyRot[0], true);
        p.viewPitch   = cl.viewangles[PITCH];
        p.bodyOffView = geom::wrap180(hs.bodyYaw - cl.viewangles[YAW]);
    }
    // (reloadstudio6: the first key's let-go of the look is the keys', lookLeave: compared, the lock shows it too.)
    p.onGrip   = (flatsight::lookShare(f) > 0.001f && lookLeave(f) < 0.f) || flatsight::pinShare(f) > 0.001f ||
                 twohand::transition(g) > 0.001f;
    p.fromPin  = !lock && ps().trip.firstKey && ps().trip.pinFrom > 0.f;
    p.palmMove = d.palmMove;
    p.palmTurn = d.palmTurn;
    p.wraps    = d.wrapsWeapon ? 2 : d.wraps ? 1 : 0;
    for (int i = 0; i < 5; i++)
    {
        p.curl[i] = d.curl[i];
    }
    p.portIn  = ps().destIn;
    p.faceIn  = ps().faceIn;
    p.itemAt  = item().at;
    p.itemRef = item().ref;
    p.gunOff  = toGun * (gp - hands::current().pos[g]);
    out       = p;
    return true;
}

int tripSampleCount()
{
    return tripSamples.count;
}

bool tripSampleAt(int i, TripSample& out)
{
    if (i < 0 || i >= tripSamples.count || i < tripSamples.count - tripSampleKeep)
    {
        return false;
    }
    out = tripSamples.at[i % tripSampleKeep];
    return true;
}

bool lockGunFrame(glm::vec3& handPos, glm::vec3& handRot, glm::vec3& bodyFwd, glm::vec3& bodyRight, float& side)
{
    if (!lk().on || !reloadOf(lk().weapon) || !view::drawnHandPose(lk().gun, handPos, handRot))
    {
        return false;
    }
    bodyAxes(hands::current().bodyYaw, bodyFwd, bodyRight);
    side = sideOf(lk().gun);
    return true;
}

bool lockFrames(glm::vec3& framePos, glm::mat3& frameAxes, glm::vec3& handPos, glm::vec3& handRot, int& kind)
{
    const Reload* r = lk().on ? reloadOf(lk().weapon) : nullptr;
    if (!r || !view::drawnHandPose(lk().free, handPos, handRot))
    {
        return false;
    }
    const hands::State& cur = hands::current();
    const Key&          k   = r->keys[lk().key];
    kind                    = static_cast<int>(k.target);
    glm::vec3 fwd, right;
    bodyAxes(cur.bodyYaw, fwd, right);
    framePos = handPos;
    if (k.target == Target::Mouth || k.target == Target::Dest)
    {
        glm::vec3 gp, gr;
        if (!view::drawnHandPose(lk().gun, gp, gr))
        {
            return false;
        }
        frameAxes = held::axesFromAngles(&gr[0], true); // (forward, left, up)
    }
    else
    {
        frameAxes = glm::mat3{fwd, -right, glm::vec3{0.f, 0.f, 1.f}};
    }
    return true;
}

} // namespace qvr::flatprocreload
