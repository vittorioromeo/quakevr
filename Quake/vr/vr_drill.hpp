// vr_drill.hpp -- the drill's bit in the world (drillgun, docs/vr-port/ROUND28.md "drill"). The drill is the chainsaw's
// weapon id with QVR_WPNFLAG_USE_SECONDARY_AMMO (its model progs/v_drill.mdl, Misc/quakevr/models_src/drill): the game
// runs its cord, fuel, engine, sounds and its grind of what it meets as the chainsaw's (Quake/game/vr_chainsaw.cpp);
// the client its cord and spin frames (vr_chainsaw.cpp). Here: its bit against the map's walls.
//
// The server, each frame, for every player's drill whose trigger runs its bit (QVR_WPNFLAG_SAW_CHAIN): a line along
// the bit (from its widest step's back to vr_drill_reach past the tip) that meets the world or a
// carved piece of it grinds it: QVR_WPNFLAG_DRILL_BORE (16384) on the weapon's flags (and _METAL, 32768, on a metal
// wall: blastkinds' material of its texture), which the game reads for its loop and buzz and the client for its shake
// and debris. With the destructible world on (vr_geomod) it bores: vr_drill_bore_rate units a second, a carve each
// vr_drill_bore_step deeper, each of the bit's steps in the hole cutting its own ring as its front edge goes deeper
// (deform::carveWorld cylinders, the steps' radii and lengths the model's: bitSteps, in world units by the drawn
// drill's scale, times vr_drill_bore_scale): the hole is the bit's stepped shape, the pilot's at the bottom, the
// widest step's at the mouth. Bedrock and the reinforced core are left whole (the carve's own rule), a door or another
// brush model only ground. Multiplayer: the carve goes to the remote clients as every carve does (vr_geomod_net); the
// flags with the weapon's (the avatars' guns' looks: the others' debris and sparks drawn here too).

#pragma once

namespace qvr::drill
{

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

// The client: the local `hand`'s drill boring (its flags' bore bit, or a moment after it last was): its bit's length
// (world units; `handToTip` the hand to its muzzle), else 0. The walls' hold then lets its bit into its hole
// (vr_handpose.cpp makeShape: the bit's points dropped, the housing behind it still held out of the wall).
[[nodiscard]] float bitInHole(int hand, float handToTip);

// The bores' and grinds' counts since the map started (vr_drill_test).
struct Stats
{
    int    carves{0};  // the holes' carves made
    int    refused{0}; // ... refused (bedrock, the core, too many pieces)
    int    merged{0};  // the brushes fewer by merging the cuts' slivers back
    float  deepest{0.f};
    float  widest{0.f}; // the widest ring carved (its radius, units)
    double worstMs{0.0};
    int    grinds{0}; // the game's cuts of a thing by a drill (Quake/game/vr_chainsaw.cpp)
    float  damage{0.f};
    int    bled{0};         // ... that bled (fleshy)
    int    binds{0};        // ... that bound the bit in a tough foe
    int    remoteBoring{0}; // client frames another player's drill was seen boring (multiplayer: his avatar's flags)
    int    remoteDebris{0}; // ... its debris thrown here (his copy drawn)
};
[[nodiscard]] Stats& stats();
// The game's: a drill's bit cut a thing (`hurt` its damage; it bled; it bound the bit).
void noteGrind(float hurt, bool bled, bool bound);

// vr_drill_test (vr_drill_test.cpp): the drill's self-test's command.
void initTest();

// Once a server frame (VR_ServerFrameEnd), `ran`: the world ran (paused: nothing bores, the flags cleared).
void serverFrame(bool ran);

// Once a client frame, after the weapons are placed (vr_view.cpp): the debris out of the holes the hands' drills
// grind (vr_drill_debris a second: chips of the wall's texture and dust, rubble.hpp; sparks off metal).
void viewFrame();

} // namespace qvr::drill
