// vr_drill.hpp -- the drill's bit in the world (drillgun, docs/vr-port/archive/ROUND28.md "drill"). The drill is the chainsaw's
// weapon id with QVR_WPNFLAG_USE_SECONDARY_AMMO (its model progs/v_drill.mdl, Misc/quakevr/models_src/drill): the game
// runs its cord, fuel, engine, sounds and its grind of what it meets as the chainsaw's (Quake/game/vr_chainsaw.cpp);
// the client its cord and spin frames (vr_chainsaw.cpp). Here: its bit against the map's walls.
//
// The chainsaw shares the drill's reach, wood hold time and bore radius. Only contact with wood sets its
// bore flag, letting the chain enter the boards. Each affected brush is checked again during the cut.
//
// The server, each frame, for every player's drill whose trigger runs its bit (QVR_WPNFLAG_SAW_CHAIN): a line along
// the bit (from its widest step's back to vr_drill_reach past the tip) that meets the world or a
// carved piece of it grinds it: QVR_WPNFLAG_DRILL_BORE (16384) on the weapon's flags (and _METAL, 32768, on a metal
// wall: blastkinds' material of its texture), which the game reads for its loop and buzz and the client for its shake
// and debris. With the destructible world on (vr_geomod) it bores (drill6): a sphere of vr_drill_bore_radius round
// the bit's tip (where the tip is in the wall; else the face it is pressed on), at most one each
// vr_drill_bore_interval seconds and only once the tip moved vr_drill_bore_move from the last one's centre (held
// still: none); carved as a blast's crater over frames (blastcarve::bore). Bedrock and the reinforced core are left
// whole (the carve's own rule), a door or another brush model only ground. While the bit spins it goes into walls
// (vr_drill_penetrate: bitFree, the walls' hold lets it in; the housing and the hand are still held out; flat play
// lets more of it in, vr_drill_flat_penetrate, and aims its bit at what the crosshair is on: vr_flatsight.cpp
// drillHold). Multiplayer:
// the carve goes to the remote clients as every carve does (vr_geomod_net); the flags with the weapon's (the avatars'
// guns' looks: the others' debris and sparks drawn here too).

#pragma once

namespace qvr::drill
{

// The server and effects use elapsed time even if a hidden bit skipped several frames.
[[nodiscard]] constexpr bool keepsContact(double gap)
{
    return gap >= 0.0 && gap <= 0.25;
}
static_assert(keepsContact(0.125) && keepsContact(0.25));
static_assert(!keepsContact(0.251) && !keepsContact(-0.001));

// One step of the bit, back from the pilot's tip along its axis (the model's units): from `from` to `to`, `radius`.
struct BitStep
{
    float from;
    float to;
    float radius;
};
// The bit's steps (the pilot first, the widest last), measured from progs/v_drill.mdl (drill_measure.py --check).
[[nodiscard]] const BitStep* bitSteps(int& count);
// World units a unit of the drill's model is drawn (its Scale times the guns' scale; the server's and the client's
// alike); with no slot for it, `handToTip` (the hand to the bit's tip, units) over the model's.
[[nodiscard]] float unitsPerModelUnit(float handToTip);
// The bit's widest step's radius as drawn (world units): what its grind of a foe's body sweeps (Quake/game/vr_chainsaw.cpp).
[[nodiscard]] float bitRadius(float handToTip);

// The client: the local `hand`'s drill's bit let into walls (vr_drill_penetrate on) -- its bit spinning or boring
// (its flags' chain or bore bit), or a moment after: its bit's length (world units; `handToTip` the hand to its
// muzzle), else 0. The walls' hold then lets the bit in (vr_handpose.cpp makeShape: the bit's points and the muzzle
// dropped, the housing behind it and the hand still held out of the wall; flat: vr_flatsight.cpp, no margin).
// vr_drill_penetrate 0: 0 (held out of the walls as any weapon). Flat play (drillflat): vr_drill_flat_penetrate of
// the hand to the tip instead when that is more (the housing goes into the hole with the bit; the hand stays out).
[[nodiscard]] float bitFree(int hand, float handToTip);
// The local `hand` holds the drill (its model in the hand).
[[nodiscard]] bool held(int hand);
[[nodiscard]] bool running(int hand);
// Both powered tools use the crosshair pose. Only the drill has spinning bit effects.
[[nodiscard]] bool toolHeld(int hand);
[[nodiscard]] bool toolRunning(int hand);

// The bores' and grinds' counts since the map started (vr_drill_test).
struct Stats
{
    int   carves{0};    // the spheres queued (blastcarve::bore; the carve's own stats: blastcarve::stats)
    int   refused{0};   // ... not queued (no room: Full; sky)
    float deepest{0.f}; // the deepest a sphere reached past where the bit met the wall, along the bit
    float widest{0.f};  // the largest sphere carved (its radius, units)
    int   grinds{0};    // the game's cuts of a thing by a drill (Quake/game/vr_chainsaw.cpp)
    float damage{0.f};
    int   bled{0};        // ... that bled (fleshy)
    int   binds{0};       // ... that bound the bit in a tough foe
    float carveHeld{0.f}; // drillburn: seconds the bit was held on its spot when its last carve was made
    int   holdLost{0};    // ... times a spot's progress was lost (the bit moved off it)
    // drilldecal s0 (vr_drill_test through): the spheres' centres since the counts were last cleared (the first ones),
    // and the test's line: the local player's main bit taken as lying on it from `lineFrom` along `lineDir`, its tip
    // pressed `linePush` units into what the line meets, while that is nearer than `lineMost`; past it: `lineDone`.
    static constexpr int maxCentres = 12;
    int                  centreCount{0};
    float                centres[maxCentres][3]{};
    bool                 lineOn{false}, lineDone{false};
    float                lineFrom[3]{}, lineDir[3]{};
    float                linePush{0.f}, lineMost{0.f};
    int                  lineSeat{-1};
};
struct ViewStats
{
    int remoteBoring{0}; // client frames another player's drill was seen boring (multiplayer: his avatar's flags)
    int remoteDebris{0}; // ... its debris thrown here (his copy drawn)
    // drillflat (vr_drill_test flataim): flat play's client frames with your drill held and
    // the crosshair's point where it was for half a second (the aim eases onto a new one), how far that point stood
    // off the drawn bit's line in them (units: their mean, the running drill shakes about its pose; flatOff the
    // mean's length); the frames its other hand was off its bar after it first held it.
    // The spheres bored with that point at rest; the last one's centre off the crosshair's ray, and along it, then.
    int   raySpheres{0};
    float rayOff{0.f}, rayAlong{0.f};
    float flatPoint[3]{0.f, 0.f, 0.f};
    int   flatSteady{0};
    int   flatFrames{0};
    float flatOffSum[3]{0.f, 0.f, 0.f};
    float flatOff{0.f};
    int   flatGripLost{0};
    bool  flatGripSeen{false};
    bool  measureFlatAim{false}; // vr_drill_test flataim reset, until the map changes
    // drillfeel (vr_drill_test arms; any weapon, flat play): the arms as drawn since `arms reset`, the main hand's and
    // the other's: their most stretch (1: the bones' own length) and the view's pitch there, the widest gap between a
    // drawn hand's wrist and its arm's end (units), the frames one stood open; the frames the other hand was off the
    // grip after it took it; the crosshair's point at most this far off the drawn drill's bit's line.
    bool  measureFlatArms{false};
    int   armFrames{0};
    int   armSkip{0}; // frames still left out (a view snapped round: its eases)
    float armStretch[2]{0.f, 0.f};
    float armPitch[2]{0.f, 0.f};
    float armSum[2]{0.f, 0.f};
    float armGap[2]{0.f, 0.f};
    int   armOpen[2]{0, 0};
    int   armLost{0};
    bool  armOn{false};
    float armAimOff{0.f};
    float armAimSum{0.f};
    float armTip{0.f}; // ... and how far from the eye the bit's tip stood at most, and that point at the last frame
    float armPoint{0.f};
    // `arms sweep <from> <to> <frames>`: the view pitched so far each frame.
    float sweepFrom{0.f}, sweepTo{0.f};
    int   sweepFrames{0}, sweepAt{0};
};
ViewStats&           viewStats();
[[nodiscard]] Stats& stats();
// vr_drill_test through: what the bit on the test's line did, a line each change (what it rests on, the contact,
// the hold, the carve under way), said now (`say`) and forgotten. (vr_debug_chainsaw 2 says any drill's as it
// happens.)
void whyDump(bool say);
// The game's: a drill's bit cut a thing (`hurt` its damage; it bled; it bound the bit).
void noteGrind(float hurt, bool bled, bool bound);

// vr_drill_test (vr_drill_test.cpp): the drill's self-test's command.
void initTest();

// Once a server frame (VR_ServerFrameEnd), `ran`: the world ran (paused: nothing bores, the flags cleared).
void serverFrame(bool ran);

// Once a client frame, after the weapons are placed (vr_view.cpp): the drills seen (your hands', the other players'
// copies') grinding or not, their effects (vr_drillfx.hpp: sparks, dust, chips, chunks, smoke, the glow; the bit's heat).
void viewFrame();

} // namespace qvr::drill
