// vr_drill.hpp -- the drill's bit in the world (drillgun, docs/vr-port/ROUND28.md "drill"). The drill is the chainsaw's
// weapon id with QVR_WPNFLAG_USE_SECONDARY_AMMO (its model progs/v_drill.mdl, Misc/quakevr/models_src/drill): the game
// runs its cord, fuel, engine, sounds and its grind of what it meets as the chainsaw's (Quake/game/vr_chainsaw.cpp);
// the client its cord and spin frames (vr_chainsaw.cpp). Here: its bit against the map's walls.
//
// The server, each frame, for every player's drill whose trigger runs its bit (QVR_WPNFLAG_SAW_CHAIN): a line along
// the bit (from vr_drill_bit_from of the hand-to-tip line to vr_drill_reach past the tip) that meets the world or a
// carved piece of it grinds it: QVR_WPNFLAG_DRILL_BORE (16384) on the weapon's flags (and _METAL, 32768, on a metal
// wall: blastkinds' material of its texture), which the game reads for its loop and buzz and the client for its shake
// and debris. With the destructible world on (vr_geomod) it bores: vr_drill_bore_rate units a second, a carve each
// vr_drill_bore_step (deform::carveWorld, a cylinder along the bit from where it first met the wall to past where it
// is now), its radius the bit's step at the hole's mouth (vr_drill_bore_tip .. vr_drill_bore_max over
// vr_drill_bore_tiers steps, times vr_drill_bore_scale): the hole widens a step at a time as the bit goes in. Bedrock
// and the reinforced core are left whole (the carve's own rule), a door or another brush model only ground.
// Multiplayer: the carve goes to the remote clients as every carve does (vr_geomod_net); the flags with the weapon's.

#pragma once

namespace qvr::drill
{

// Once a server frame (VR_ServerFrameEnd), `ran`: the world ran (paused: nothing bores, the flags cleared).
void serverFrame(bool ran);

// Once a client frame, after the weapons are placed (vr_view.cpp): the debris out of the holes the hands' drills
// grind (vr_drill_debris a second: chips of the wall's texture and dust, rubble.hpp; sparks off metal).
void viewFrame();

} // namespace qvr::drill
