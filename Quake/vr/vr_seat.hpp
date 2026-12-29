// vr_seat.hpp -- splitscreen seats (docs/vr-port/SPLITSCREEN.md, "Design"): one Seat per local player, up to four,
// owning that player's client state, one struct per subsystem. What a player has his own of moves out of file scope
// into his seat, a subsystem group a phase; what all players share (models, textures, sound buffers, the server)
// follows the checked storage rules in SPLITSCREEN.md section 5.
//
// New client entrypoints pass const SeatCtx& (vr_seat_ctx.hpp). PerSeat<T> requires a context and an explicit lifetime.
// The legacy access rule: code reaches a seat's state through the seat it runs for. Where the call depth is shallow the
// seat is passed down (`Seat&`); where it is not (console commands from binds, the engine's C frame, deep VR code) the
// seat loop makes the seat current (seat::Scope) and the code reads seat::current(). SPLITSCREEN.md's per-subsystem
// table says which and why. Until the seat loop (phase 6) there is one seat in play: seat 0, always current.
//
// Phase 1: the command buttons and the impulse (seatinput_t, client.h: cl_input.c's in_forward... globals).
// Phase 2: the keys held, the bindings, the alt modifier and gyro buttons, the mouse's motion (seatkeys_t, keys.h);
// the devices: the keyboard and mouse are seat 0's, game controllers join as seats 1-3 (in_sdl.c's pads); the
// commands a seat's binds queue run as that seat (cmd.c's seat markers); `seat <n> <command>` runs one as seat n.
// Phase 3: the view (seatview_t, client.h: view.c's punch, kick, blend, smoothing; the window area the seat is drawn
// in, the whole window until the layouts) and the HUD (seathud_t: the centre print, the scores shown); the VR files'
// view and HUD state (the visor, the flat crosshair, hit marks, speed FOV, the melee HUD, the death view, the lean and
// the slide's view, the net HUD) as the seat's parts (below).
// Phase 4a: flat play's state (the hands' pose and melee, the keys, crouch and prone, holsters, the ironsight, third
// person, reload, carry, grenade, swap) as the seat's parts; the tests' and tools' own marked shared.
// Phase 4b: the hands. Phase 5: cl, cls and the entity tables (clientseat_t, cl_seat), the VR client's net state.
// Phase 6: the seats in play (a bit each; seats 1-3 joined by a pad), each with its own loopback connection and server
// slot; the host frame runs each playing seat's client frame with it current (host.c). Seats 1-3 run headless until
// phase 7 (CL_SeatHeadless: no view, no sound, none of the shared effects).
// Phase 7: in flatscreen play each seat drawn in its tile; its own body, climbing pins and plates
// its own; the shared effects fed once per event by the drawn seats (CL_SeatEffectFirst).
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Local seat storage is client-only"
#endif
#pragma once
#include <glm/vec3.hpp>
#include "vr_replication.hpp"

// includes-5: only the seat's own types (the structs Seat embeds), not client.h / keys.h / render.h and their headers.
#include "vr_mem_reset.hpp"
#include "client_seat.h"
#include "keys_seat.h"
#include "refdef.h"

#include "Zancle/Base/Assert.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

typedef struct cvar_s       cvar_t;       // cvar.h
typedef struct entity_s     entity_t;     // render.h
typedef struct clientseat_s clientseat_t; // client.h

namespace qvr
{
class SeatCtx;
}

namespace qvr::seat
{

inline constexpr int maxSeats = 4;
static_assert(maxSeats == MAX_SPLITSEATS, "client.h's MAX_SPLITSEATS");

// Plain storage with no dynamic lookup, registration or ambient-seat fallback.
// Prefer part<T> for large state that must be created lazily and destroyed with its seat.
[[noreturn]] void invalidSeatIndex(int index);

// Client state resets on disconnect/map changes. Managed state belongs to
// an enclosing cache or resource owner which handles teardown explicitly.
enum class Lifetime
{
    Client,
    Managed
};

template <class T, Lifetime lifetime, Replication policy>
class PerSeat;

template <class T, Replication policy>
class PerSeat<T, Lifetime::Managed, policy>
{
    static constexpr auto inlineLimit = []
    {
        if constexpr (requires { T::seatInlineBytes; })
            return T::seatInlineBytes;
        else
            return 4096;
    }();
    static_assert(sizeof(T) <= inlineLimit, "Use lazy storage for large seat data");
    static_assert(policy == Replication::Local || policy == Replication::Predicted || policy == Replication::Replicated,
                  "authoritative state belongs to the server");
    friend class PerSeat<T, Lifetime::Client, policy>;
    struct Entry
    {
        T value{};
    };
    Entry      entries_[maxSeats]{};
    static int checked(int i)
    {
        if (static_cast<unsigned>(i) >= maxSeats)
            invalidSeatIndex(i);
        return i;
    }

public:
    [[nodiscard]] T&       get(const SeatCtx&);
    [[nodiscard]] const T& get(const SeatCtx&) const;

    // Resource teardown/flush includes slots with no active client. Never in a ClientState reset (one player's).
    template <class Fn>
    void forEachStored(Fn&& fn)
    {
#ifndef QVR_NO_TESTS
        if (mem::inSeatReset())
            mem::everySeatInSeatReset();
#endif
        for (int i = 0; i < maxSeats; ++i)
            fn(i, entries_[i].value);
    }
};

// A subsystem's per-seat state whose type only its own file knows (its struct stays private there): the seat owns it,
// made value-initialised on first use, destroyed with the seat. The file reaches it through part<T>(seat, Part::X),
// for the current seat through its own one-line accessor (e.g. vr_visor.cpp's `state()`). One enumerator a subsystem.
enum class Part
{
    Visor,     // vr_visor.cpp: the flat visor HUD's sway, effects, centre-print popup, panels
    FlatXhair, // vr_flatxhair.cpp: the shot line and aim marks drawn
    FlatHit,   // vr_flathit.cpp: the marks of where hits came from
    SpeedFov,  // vr_flatspeedfov.cpp: the speed FOV's widening
    MeleeHud,  // vr_meleehud.cpp: the parry window's glow and embers
    DeathView, // vr_deathview.cpp: the view in the ragdoll's head
    FlatView,  // vr_flatmove.cpp: the flat camera's lean, the slide's view, the view last seen
    NetHud,    // vr_nethud.cpp: the connection's numbers shown
    // Phase 4a: flat play's own.
    FlatPlay, // vr_flatplay.cpp: the hands' pose, punches, shove, guard, two-handed stance, the drawn hands' feel, the
              // mode's keys and the crouch and prone eases, the slide's turn, the toolgun's keys
    FlatHolster, // vr_flatholster.cpp: the holster menu
    AdTank,      // vr_adtank.cpp: the local fuel tank, pickup, hoses and pilot flames
    FlatSight,   // vr_flatsight.cpp: the ironsight, the grips, the weapon at walls; the crosshair's memo
    FlatTp,      // vr_flattp.cpp: the third-person camera
    FlatReload,  // vr_flatreload.cpp: the reload's trips
    FlatGrab,    // vr_flatfgrab.cpp: what the hands carry (E's grab)
    FlatGrenade, // vr_flatgrenade.cpp: the grenade's throw
    FlatSwap,    // vr_flatswap.cpp: the hands' swap
    SlimeLegs,   // local headset leg tracker receiver
    FlatKick,    // vr_flatkick.cpp: the front kick
    // Phase 4b: the hands (flat play's and the headset's).
    Hands,      // vr_hands.cpp: the rig (hands::current()'s state), the play space's turn, the body's walk and lean
    Held,       // vr_held.cpp: what each hand holds, the eases, the hold in both hands, the meets, the skewered gibs
    TwoHand,    // vr_twohand.cpp: the two-handed holds, grips, help and carry records, free grips
    ViewHands,  // vr_view_hands.cpp: the drawn hands on an embedded blade, a skewered gib, a long gun's hotspot
    ViewWeapon, // vr_view_weapon.cpp: the drawn weapons' reverse grips
    Throw,      // vr_throw.cpp: the hands' motion histories, the physgun's point, the grips' clicks
    Grip,       // vr_grip_client.cpp: the hands' frames and rigs as the client measured them
    HandSource, // vr_handsource.cpp: each hand's source this frame (tracked, flat, ...)

    Toolgun,        // vr_toolgun.cpp: the toolgun's state
    ToolgunGhosts,  // vr_toolgun.cpp: the toolgun's ghosts (held, looked at)
    ToolgunBrush,   // vr_toolgun_brush.cpp: the Brush tool's state
    ToolgunPanel,   // vr_toolgun_panel.cpp: the toolgun's panel
    ClientButtons,  // vr_client.cpp: the hands' buttons as the move reads them
    ClientThrown,   // vr_client.cpp: the grabs and the throws' estimates the move sends
    ClientEntities, // vr_client.cpp: the client world's VR data by entity, the late brush models
    ClientUnposed,  // vr_client.cpp: the weapon posing mode's held move
    NetMove,        // vr_netmove_client.cpp: the client's moves sent and acknowledged
    NetRagdoll,     // vr_netragdoll.cpp: the client's ragdolls from the server
    NetSnapPoses,   // vr_netsnap_client.cpp: the client's tallies of the entries read (vr_net_bytes)
    NetSnap,        // vr_netsnap_client.cpp: the client's snapshots read (the base, the acks)
    NetSnapBytes,   // vr_netsnap_client.cpp: the client's bytes read by command
    NetSnapInterp,  // vr_netsnap_client.cpp: the client's interpolation between snapshots
    Predict,        // vr_predict_client.cpp: the client's prediction (its moves replayed, the error's decay)
    PredictTotals,  // vr_predict_client.cpp: the prediction's correction totals
    VoiceListen,    // vr_voicechat.cpp: what the client told the server it hears
    // Phase 7: what each seat draws of its own.
    AvatarSelf,   // vr_avatar.cpp: this view's own body and temporary pose selection
    AvatarOthers, // vr_avatar.cpp: the other players' and dolls' bodies as this seat's client poses them
    ViewPlates,   // vr_view_body.cpp: your armour plates' morphs
    ClimbPins,    // vr_climb.cpp: each hand's drawn place eased onto its hold
    MpAvatars, // vr_mpavatar.cpp: the other players' avatars as this seat's client read them, and what it drew of them
    // Phase 9: menus per seat.
    // split13: the first-person view's drawn state.
    View, // vr_view_internal.hpp SeatView: the view entities, the rigged hands, the eases, the ammo screens' guards
    // split15: next's new per-player state (2026-11-24 merge).
    FlatSwim,    // vr_flatswim.cpp: flat play's swimming strokes, their sounds and bubbles
    LanceCharge, // vr_lancecharge.cpp: the Lance's charges as this seat's client read them, their sparks and hums
    WeaponWheel, // vr_weaponwheel.cpp: the weapon wheel (open, its hand, cursor, choices, fade)
    ClimbRope,   // vr_climbrope.cpp: the client's rope hold's let-go pass
    // split17: next's new per-player state (2026-11-27 merge).
    AttachKnown, // vr_attach.cpp: which weapon has which attachment, as this seat's client was told
    AttachDrawn, // vr_view.cpp: the hands' attachments as this seat drew them last (view::drawnAttachment)
    // split18: fixes from his splitscreen test.
    LighterPose, // vr_lighter_pose.cpp: this seat's chain and its draw batch
    Flashlight,  // vr_flashlight.cpp: the seat's torch (state, visible beam, cord), switched by its own key
    NailSlide,   // vr_nailslide.cpp: the slides of the nail pistols in the seat's own hands
    Flick,       // vr_flick.cpp: the seat's hands' wrist flicks, spins and pries
    RevSpin,     // vr_revspin.cpp: the revolver's (and pistols') spin on each of the seat's hands
    DrawBlend,   // vr_drawblend.cpp: the seat's hands' and holsters' draws eased, the guns its hands caught
    // split19: the rest of the hands' and their weapons' drawn state.
    Lighter,     // pocket lighter controls and lid animation
    HandPose,    // vr_handpose.cpp: the hands' memories, walls and strikes, the frames' clock
    GunFx,       // vr_gunfx.cpp: the hands' shots due and barrels' heat, the guns let go still smoking
    WeaponFx,    // vr_weaponfx.cpp: the hands' kicks, streams and flashes
    Weight,      // vr_weight.cpp: the hands' weights' springs, wrenches and held masses
    WeightEase,  // vr_weight.cpp: the weights' eased share
    AutoPump,    // vr_autopump.cpp: the auto pump's strokes of the seat's shotguns
    AdCrossbow,  // vr_adcrossbow.cpp: the crossbows' strings and bolts in the seat's hands
    AdSpins,     // vr_adweapons.cpp: the Widowmaker's barrels' spins in the seat's hands, as drawn
    AdMotor,     // vr_adweapons.cpp: the Widowmaker's motor sound
    GunSfx,      // vr_gunsfx.cpp: the seat's guns' haptics and sounds
    BeastArmour, // vr_beastarmour.cpp: the armour pieces (and the junctions' leather) the seat's relink added
    // split20 (next merged with its bindings screens):
    HeldCommands,   // vr_client.cpp: the seat's reliable commands held while its cls.message was full
    FlatAttach,     // vr_flatattach.cpp: the flat Attach key's trip
    HolsterBody,    // vr_flatholster.cpp: the holster menu's picture of the seat's body
    BindPanel,      // vr_bindpanel.cpp: the bindings reminder's rows and image (the seat's own binds)
    BindSetup,      // vr_bindsetup.cpp: the Controller Bindings screen (the seat's own pad's binds)
    FlatProcReload, // vr_flatprocreload.cpp: the flat procedural reload's trip, the gun's tilt, the items' memories,
                    // the drawn gun and the key-pose lock (split21: all of it)
    // split21 (next merged with the features of 11-27/28):
    AttachSeen, // vr_view.cpp: the attachments the seat drew last frame (vr_attach_report: "yours" are its own hands')
    // armfloat2:
    GruntArmour, // vr_agarmor.cpp: the plates (and joints' leather) the seat's relink added
    // seatlocal: what the server sent the seat's own player (SPLITSCREEN.md section 40).
    HandImpact, // vr_view.cpp: the knocks on the seat's own hands (a parried blow, QVR_SVC_HANDIMPACT)
    Haptics,    // vr_input.cpp: the buzzes due on the seat's own controllers (QVR_SVC_HAPTIC, the hands' touches)
    // splitfix3:
    SelfCollide, // vr_selfcollide.cpp: the hands' collision with the seat's own body (contacts, eased pushes), parked
    // sweepkick:
    FlatLegSweep, // vr_flatlegsweep.cpp: the crouched leg sweep (the kick key, crouched)
    // flatanimsync:
    WallKick, // vr_walljump.cpp: the seat's own drawn foot's kick off a wall (QVR_SVC_WALLKICK)
    // aoseat:
    AoOccluders, // vr_ao.cpp: the occluders chosen round the seat's own view, their groups and the shaders' block
    // hitflinch:
    PainKnock, // vr_painknock.cpp: the knocks of the hits on the seat's own player (his hands' flinch)
    // bloodseat:
    Blood, // vr_blood.cpp: the screen's blood: the hits on the seat's own player, his low-health beat
    // sysaudit2:
    HolsterZones, // vr_holsterzones.cpp: the zones as the seat drew them, its hands' picks (hysteresis), drags
    GearTethers,  // the two retractable belt items
    MagHolster,   // vr_magholster.cpp: the seat's bind button presses and the return command, not yet polled
    // sysseat:
    PouchWobble, // vr_pouchitems.cpp: the rounds' wobble springs in the seat's own ammo pouch
    PlayerGore,  // vr_playergore.cpp: the seat's own player's wounds' spots and drips, his capsules this frame
    WoundsSeat,  // vr_wounds.cpp: the blood thrown onto the seat's own player this frame, the gibs flying round him
    Drill,       // vr_drill.cpp: the hands' bore latches and the view effects clock
    DrillFx,     // vr_drillfx.cpp: the hands' grinding, shake and buzz
    // revseat:
    TeleportBoth, // primary headset mock stick test
    TeleportSnap, // lazily allocated by vr_teleport_snap_test
    Teleport,     // vr_teleport.cpp: the aim held, where it lands
    // gunfxseat:
    MuzzleWisps, // vr_muzzlewisps.cpp: the smoke off the seat's own guns' barrels, in its hands and let go still smoking
    Count
};

struct PartBase
{
    virtual ~PartBase()              = default;
    virtual const void* type() const = 0;
};

template <typename T>
struct PartOf final : PartBase
{
    inline static constexpr char tag{};
    const void*                  type() const override
    {
        return &tag;
    }
    T value{};
};

[[nodiscard]] inline seatview_t freshView()
{
    seatview_t v{};
    v.contents = {{130, 80, 50}, 0}; // view.c's cshift_empty
    return v;
}

// Binding files may be read before the corresponding network client exists.
struct PadBindings
{
    static constexpr int capacity = 64;
    bool                 has{false};
    int                  pad[capacity]{};
};
struct Seat
{
    const int   index = 0;
    PadBindings flatBindings{};
    seatinput_t input{};            // the +command buttons and the impulse (cl_input.c; C: CL_SeatInput)
    seatkeys_t  keys{};             // the keys held, the bindings, the mouse's motion (keys.c, in_sdl.c; C: Key_Seat)
    seatview_t  view = freshView(); // the view's state and window area (view.c, gl_screen.c; C: V_SeatView)
    seathud_t   hud{};              // the centre print, the scores shown (gl_screen.c, sbar.c; C: SCR_SeatHud)
    // split12: r_refdef as this seat left it (its view's pass): makeCurrent swaps it in, so r_refdef is the current seat's
    // (a seat's input read the last drawn seat's: seat 1's sighted mouse turned at seat 2's unsighted fov, twice as fast)
    refdef_t refdef{};
    bool     refdefSet = false;
    // mixedseats phase 3: key_dest as this seat left it while a desk seat is set (makeCurrent swaps it in: the desk
    // player's menu or console is his alone, the headset player's game goes on under it, and the reverse)
    keydest_t keyDest = key_game;
    clientseat_t* net = nullptr; // cls, cl, the entity tables (client.h; C: cl_seat, the current seat's): netOf() makes it
    za::UniquePtr<PartBase> parts[static_cast<int>(Part::Count)]; // the VR files' own (part<T>)
};

// Reset and inspection paths must not allocate a part for an unused seat.
template <typename T>
[[nodiscard]] T* partIfMade(Seat& s, const Part p)
{
    auto& slot = s.parts[static_cast<int>(p)];
    ZA_ASSERT(!slot || slot->type() == &PartOf<T>::tag);
    return slot ? &static_cast<PartOf<T>&>(*slot).value : nullptr;
}

// A seat's part as fresh, for the resets that go over every seat: a seat whose code never ran gets none made.
template <typename T>
void resetPart(Seat& s, const Part p)
{
    if (T* const made = partIfMade<T>(s, p))
    {
        *made = T{};
    }
}

template <typename T>
[[nodiscard]] T& part(Seat& s, const Part p)
{
    za::UniquePtr<PartBase>& slot = s.parts[static_cast<int>(p)];
    if (!slot)
    {
        slot = za::makeUnique<PartOf<T>>();
    }
    ZA_ASSERT(slot->type() == &PartOf<T>::tag);
    return static_cast<PartOf<T>&>(*slot).value;
}

[[nodiscard]] const refdef_t& projection();
Seat&                         current(); // the seat the running code is for (seat 0 outside a seat loop)
// ClientState is one seat's (the reset is handed it). Other seats may
// still be playing. Composition also handles arrays of small values.
template <class T, Replication policy>
class PerSeat<T, Lifetime::Client, policy> final
{
    PerSeat<T, Lifetime::Managed, policy> storage_;
    mem::Reset                            reset_;
    void                                  clear(const SeatCtx&);

public:
    explicit PerSeat(const char* name) :
        reset_(name, mem::ResetEvent::ClientState, mem::ResetPhase::State, this, [](void* storage, const SeatCtx& ctx) {
            static_cast<PerSeat*>(storage)->clear(ctx);
        })
    {
    }
    [[nodiscard]] T& get(const SeatCtx& ctx)
    {
        return storage_.get(ctx);
    }
    [[nodiscard]] const T& get(const SeatCtx& ctx) const
    {
        return storage_.get(ctx);
    }
};

Seat&         at(int i);      // seat i, 0..maxSeats-1 (clamped)
clientseat_t& netOf(Seat& s); // the seat's client (cls, cl, the entity tables): seat 0's the game's, the others made
                              // ready on first use (client.h; phase 5)
int  inPlay();                // seats in play (seat 0 always; the others join and leave: vr_seatplay.cpp)
void setInPlay(int n); // the first n seats in play, seat i driven by pad i-1 (vr_seat_test's, which sets it back)
[[nodiscard]] bool nearView(const glm::vec3& point, float range);
[[nodiscard]] bool plays(int i); // seat i in play
[[nodiscard]] int  padOf(int i); // the pad that joined seat i (1-3; -1: none). Seat 0: the keyboard and mouse, and the
                                 // first pad no seat has (in_sdl.c's IN_PadSeat)
void setPlays(int i, bool on, int pad); // seat i (1-3) in or out of play, joined by that pad (vr_seatplay.cpp)

// mixedseats (SPLITSCREEN.md, "Mixed VR + flat seats"): with a headset up, one seat 1-3 can join as the desk seat: the
// desktop window's flat-screen player, driven by the keyboard, the mouse and the pads no other seat has, playing as
// flatscreen play does (vrActive() is false and flatplay::active() true while it is current), while seat 0 plays in the
// headset with the VR controllers alone. vr_coop_flatseat joins and leaves it (vr_seatplay.cpp).
void              setDesk(int i);   // seat i (in play) is the desk seat (setPlays taking it out ends that)
[[nodiscard]] int deskJoined();     // the desk seat (-1: none), the headset up or not
[[nodiscard]] int deskSeat();       // the seat the desktop's devices drive: the desk seat with a headset up, else 0 (C:
                                    // CL_SeatDesk; in_sdl.c's keyboard, mouse and spare pads)
[[nodiscard]] bool currentIsDesk(); // the current seat is the desk seat (vrActive: it plays flat)
// deskseattools: the dev tools that act for the primary seat (the studios) are seat 1's. Run for another
// seat (its menu, its binds, `seat <n>`) they print why and stay shut: true (no cross-seat effect).
[[nodiscard]] bool devToolRefused(const char* tool);
// (phase 3) while a desk seat is set, key_dest is each seat's own (Seat::keyDest, swapped by makeCurrent; C:
// VR_SeatOwnKeyDest); keyDestOf: seat i's (the live key_dest for the current seat's)
[[nodiscard]] bool      ownKeyDest();
[[nodiscard]] keydest_t keyDestOf(int i);
void endOwnKeyDest();         // (setPlays, setDesk) the desk seat out: key_dest seat 0's again, the desk's menu shut
void deskFrame();             // (vr_seatplay.cpp) once a host frame: the desk seat joins or leaves by vr_coop_flatseat
void registerMixedCommands(); // (vr_seatmixed_test.cpp) vr_seat_mixed_test
void mixedTestFrame();        // its per-frame step (CL_SeatFrame's)
void registerGestureCommands(); // (vr_seatgesture_test.cpp) vr_seat_gesture_test (revseat)
void gestureTestFrame();        // its per-frame step (the seats' test frame, vr_seatplay.cpp)
void registerBloodTest();       // (vr_seatblood_test.cpp) vr_seat_blood_test (sysseat)
void bloodTestFrame();          // its per-frame step (the seats' test frame, vr_seatplay.cpp)
void registerSplitShadowTest(); // (vr_splitshadow_test.cpp) vr_split_shadow_test (splitshadow)
void splitShadowTestFrame();    // its per-frame step (the seats' test frame, vr_seatplay.cpp)
void registerSplitBoughTest();  // (vr_splitbough_test.cpp) vr_split_bough_test (splitbough)
void splitBoughTestFrame();     // its per-frame step (the seats' test frame, vr_seatplay.cpp)

// split11: a controller seat's binds for flat play on the buttons no flat key has (the triggers, A): each button's
// command, given where seat 1's copied bindings leave the button unbound or as default.cfg has it (`stock`); the
// Controller Bindings screen names the commands by their labels.
struct PadAction
{
    int         key;
    const char* command;
    const char* stock; // default.cfg's binding it replaces (null: only an unbound button)
    const char* label;
};
[[nodiscard]] const PadAction* padLayout(int& count);
// split21 labels: the controller layout the join screen and the seat menu's Controls page show: each of a pad's buttons
// (the triggers, the face buttons, the shoulders, the d-pad, the sticks, Back) with what it really does for the current
// seat (bindsetup::padButtonAction: its flat key, the seat's own buttons included, else its bind's action; Back's
// +altmodifier "Alt layer"); `fresh`: for a seat joining now (seat 1's flat keys and binds, padDefaults applied:
// the join screen's); `alt`: the alt layer's (Back held) buttons that do something instead. Rows written (<= max).
struct PadRow
{
    int         key;      // the button (alt: its alt key)
    const char* action;   // "-": nothing (valid until the binds change)
    char        name[16]; // the button's name ("X", "Up" for the d-pad's; alt: the button held with Back)
};
int                         padRows(PadRow* out, int max, bool fresh, bool alt);
[[nodiscard]] clientseat_t* netIfMade(int i); // seat i's client if it was ever made (nullptr: never used)
// A shared effect's emitter run once a frame (phase 7 part 3; CL_SeatEffectFirst's SEATFX_VR): the first drawn seat to
// run it this frame does, the others skip it (key: the emitter's, e.g. an entity's number). One seat: always.
enum class SharedFx
{
    TorchSparks,
    HotBlades,    // a glowing blade lying about or flying: its embers and trail (key: the entity)
    DebrisTrails, // an explosion's chunks' fire trails (key: the entity)
    LanceCharge,  // a Lance charging that is no local player's: its sparks and hum (key: the entity * 2 + the hand)
};
// Phase 8: the seat whose player is entity `ent` while seats are drawn in tiles (-1: none, or one seat).
[[nodiscard]] int seatOfPlayer(int ent);
// sysseat: the local seat whose player is server entity `ent` (seatOfPlayer, else seat 0 for the host's own player
// with one seat), -1 for a remote client's or a bot's (the server's code then goes by what it knows).
[[nodiscard]] int         localSeatOf(int ent);
[[nodiscard]] inline bool sharedFxFirst(const SharedFx fx, const int key = 0)
{
    return CL_SeatEffectFirst(SEATFX_VR, -(static_cast<int>(fx) + 1) * 65536 - key, nullptr) != 0;
}

// Makes a seat current for its lifetime, the previous one again after it (the seat loop, the tests).
class Scope
{
public:
    explicit Scope(Seat& s);
    explicit Scope(int index);
    ~Scope();
    Scope(const Scope&)            = delete;
    Scope& operator=(const Scope&) = delete;

private:
    Seat* prev_;
};

void registerCommands(); // vr_seat_test

// Phase 6 (vr_seatplay.cpp): the seats joining and leaving the local game (seat_join, seat_leave), the seat loop's
// per-frame step (CL_SeatFrame), vr_seat_play_test.
void registerPlayCommands();
void playTestPrint(const char* text); // split12: vr_seat_play_test's console tap (vr_testbatch.cpp VR_TestConsolePrint)
// Phase 10's join screen: pad k's player into the next free seat (2-4), the local game running or not (a seat in play
// joins the next local game by itself): the seat, or -1 (printed: none free, the pad plays already). A seat leaving.
int               joinPad(int pad);
void              leaveSeat(int s);
[[nodiscard]] int seatOfPad(int pad); // the seat 1-3 pad k joined (-1: none)

// Phase 10 (vr_splitjoin.cpp): the join screen's commands (menu_splitscreen, vr_split_join_test), its test's step.
void registerJoinCommands();
void joinTestFrame();
// splitfix (vr_splithotplug_test.cpp): vr_split_hotplug_test (controllers plugged in mid-game), its per-frame step.
void registerHotplugCommands();
void hotplugTestFrame();

// Phase 7 (vr_seatrender.cpp): vr_seat_render_test (each seat drawn in its tile), its per-frame step (CL_SeatFrame's).
void registerRenderCommands();
void registerViewCommands(); // splitview: vr_seat_view_test (vr_seatview.cpp)
void viewTestFrame();
void renderTestFrame();
void printSceneDigest(const SeatCtx& ctx); // vr_debug_scene_digest: a seat's view as set up, counted and hashed (a line)
// split13: vr_seat_render_test's probe of one entity's pose as each seat's pass draws it (R_DrawAliasModel's standard
// draws, through VR_DebugAliasPose): its two poses, the blend, its matrix and its bones (a ragdoll's, a rig's).
void poseProbe(const entity_t* e, int pose1, int pose2, float blend, const float matrix[16]);

// Phase 9 (vr_seatmenu.cpp): seats 2-4's own menus, the menus' pause, vr_seat_menu_test, its per-frame step.
void registerMenuCommands();
void menuTestFrame();
void closeMenu(int i); // seat i's menu shut (a seat joining or leaving)

// split20 (vr_seat.cpp): each seat's own controller bindings, saved per seat (seat_bind, seat_unbindall in the config,
// written by Key_WriteBindings through Key_SeatWriteBindings). bindsEdited: the current seat's player changed its
// bindings (its Controller Bindings screen): a seat 2-4's are then saved and laid over its next join's copy.
void               registerBindCommands();
void               bindsEdited();
[[nodiscard]] bool bindsSaved(int s);
// split20 (vr_seatmenu.cpp): vr_seat_bind_test, its per-frame step (menuTestFrame's).
void bindTestFrame();
void split21TestFrame();   // split21 (vr_seatmenu.cpp): vr_seat_split21_test's per-frame step
void padLabelsTestFrame(); // split21 labels (vr_seatmenu.cpp): vr_seat_padlabels_test's per-frame step
void lookTestFrame();      // splitmenu (vr_seatmenu.cpp): vr_seat_look_test's per-frame step

// splitmenu (vr_seatlook.cpp; SPLITSCREEN.md section 38): each seat's own look -- its name, colours and every Player
// Appearance setting -- kept per seat 2-4 and in the cvars while that seat is current (seat 1's are the cvars, as ever:
// his config unchanged). A seat follows seat 1's value of a setting until its player changes it (then its own, saved as
// `seat_look <2-4> <cvar> <value>` lines after the seat's bindings). Its client sends them as any player's (name and
// colour at sign-on and by the commands; the avatar calibration; the preferences), read in its scope.
void                      lookSwitched(int to); // makeCurrent: seat `to`'s own values in the cvars
void                      lookOwn(cvar_t* var); // the current seat 2-4 takes `var` as its own (before a change)
[[nodiscard]] bool        lookOwns(int s, const cvar_t* var);   // seat s (1-3) has its own value of `var`
[[nodiscard]] const char* lookString(int s, const cvar_t* var); // seat s's value of `var` (seat 0's where it has none)
void                      lookReset(int s);                     // seat s follows seat 1's look again (seat_look_reset)
[[nodiscard]] bool        lookVar(const cvar_t* var); // `var` is one of the look's (name, colours, Player Appearance)
void                      registerLookCommands();
// splitopts (vr_seatmenu.cpp, vr_seatopts_test.cpp): the menu's draws in a seat 2-4's tile; vr_seat_opts_test
[[nodiscard]] int menuTileDraws();
void              registerOptsCommands();
void              optsTestFrame();
// splitmenu2 (vr_seatmenu.cpp): a spot of a seat 2-4's menu (menu x, y) in the window's pixels (top down) as its tile
// last drew it (false: not drawn yet); vr_seat_menupad_test (vr_seatmenupad_test.cpp); each seat's default hue
[[nodiscard]] bool menuToWindow(float cx, float cy, float& wx, float& wy);
void               registerMenuPadCommands();
void               menuPadTestFrame();
void lookDefaultHue(int s); // (vr_seatlook.cpp) a seat joining with no hue of its own: seat 1's, s quarters round
// splitsync (vr_seatsync.cpp): vr_seat_sync_test (the other players' wounds, armour and rope climb in every seat)
void registerSyncCommands();
void syncTestFrame();
void registerLocalCommands(); // seatlocal: vr_seat_local_test (vr_seatlocal.cpp)
void localTestFrame();
void registerMapsCommands(); // splitcrash: vr_seat_maps_test (vr_seatmaps_test.cpp)
void mapsTestFrame();
void registerToolsyncCommands(); // toolsync2: vr_toolsync_split_test (vr_toolsync_test.cpp)
void toolsyncTestFrame();

} // namespace qvr::seat
