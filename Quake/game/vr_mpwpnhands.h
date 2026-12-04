// vr_mpwpnhands.h -- another player's hands on the gun in yours (mpwpnhands, docs/vr-port/WEAPON_STATE.md "Other players'
// hands"): the in-hand code run for an acting player's hand with the gun another player holds put on his other hand for
// the call (its weapon, flags, record and frame, the holder's hand's place, motion, magazine box and well, as his client
// sent them), written back to the holder after. One record, one path (wpnany's FreeGunOnHand for a gun lying about).
// Defined in vr_reload.cpp; the hooks: vr_reload.cpp (magazine pulled, knocked out, seated; rounds and shells in),
// vr_attach.cpp (a bayonet or dagger put on, taken off), vr_wpnholster.cpp (a gun taken from another player's holster).
#pragma once

#include "game_types.h"

namespace qc
{

// vr_mp_weapon_hands (a host's rule, on by default): another player's hands may work the gun in yours.
bool mpwpnHandsOn ();
// vr_mp_holster_steal (a host's rule, multiplayer only, on by default): another player may take a gun out of your holster.
bool mpwpnHolsterStealOn ();
// The bracket active now (the actor, his hand the holder's gun is on): none outside a call.
bool mpwpnActive ();

// The gun another player than `p` holds whose point (`what`: 0 its magazine's box (its middle), 1 its well or load port,
// 2 its muzzle) lies nearest `at`, within `reach` units; `q` world if none. Only guns whose holder's client sent that point.
struct PlayerGun
{
	game::Ent q {};
	float hand = 0.0f;
	float dist = 0.0f;
};
PlayerGun mpwpnNearest (game::Ent p, const glm::vec3& at, float reach, int what);

// Player `q`'s gun in hand `qHand` put on player `p`'s hand `pHand` for the scope's calls, written back to `q` after (its
// flags, record, frame; his ammo counters); `p`'s own hand put back. A haptic for `p`'s hand meanwhile goes to `q`'s.
class PlayerGunOnHand
{
public:
	PlayerGunOnHand (game::Ent p, float pHand, game::Ent q, float qHand);
	~PlayerGunOnHand ();
	PlayerGunOnHand (const PlayerGunOnHand&) = delete;
	PlayerGunOnHand& operator= (const PlayerGunOnHand&) = delete;

private:
	struct HandState
	{
		float weapon = 0.0f, flags = 0.0f, frame = 0.0f;
		int inst = 0, model = 0;
		glm::vec3 pos {}, rot {}, vel {}, avel {}, muzzle {}, shotrot {}, box0 {}, boxx {}, boxy {}, boxz {}, port {},
		    portAxis {}, portFace {};
	};
	static HandState read (game::Ent e, float hand);
	static void write (game::Ent e, float hand, const HandState& s, bool gunOnly);
	game::Ent p_ {}, q_ {};
	float pHand_ = 0.0f, qHand_ = 0.0f;
	HandState own_ {};
};

// The haptic redirect (VR_Reload_Haptic): `p`'s hand `hand` under a bracket -> the holder's.
void mpwpnHapticTarget (game::Ent& p, float& hand);

// The hooks (vr_reload.cpp): `self`'s hand `xHand` working another player's gun. Seat: -1 none near (else what
// VR_Reload_HeldFrame returned). Pull: true if it ran (the hand's pull frame is that gun's this frame).
float mpwpnSeat (float xHand, game::Ent r);
void mpwpnHitFrame (float xHand);
void mpwpnSsgFrame (float xHand); // (a super shotgun's barrels hit open or shut)
bool mpwpnPullFrame (float xHand);
// vr_attach.cpp: VR_Attach_Frame for `p` with another player's gun on the hand opposite the one at it; true if it ran.
bool mpwpnAttachFrame (game::Ent p);
// sysweap2 (one loader for guns nobody holds, vr_reload.cpp FreeGunOnHand): a gun lying about worked by `self`'s hand
// through the in-hand code. Load: a magazine or round in hand `xHand` at its well or port (-1 none near). Ssg: its
// barrels hit open or shut. Pull: its magazine gripped and pulled (true if it ran). Attach (client.cpp, after
// VR_Attach_Frame): a bayonet or dagger in `p`'s hand put on at its muzzle (true if it ran).
float reloadFreeLoad (float xHand, game::Ent r);
void reloadFreeSsgFrame (float xHand);
// propguns: the swung-out cylinder of a heavy revolver not in his hands (lying, carried as a prop by his other hand)
// pushed home, spun or its ejector rod pressed by `self`'s hand `xHand` (VR_Revolver_OtherHand), and (once a server
// frame) the spins of such revolvers run down (VR_Revolver_SpinStep).
void reloadFreeRevolverFrame (float xHand);
// The gun of the bracket on now (a thrown_weapon's entity number; 0 none): the in-hand code working a gun not in a hand.
int reloadFreeGunOnNow ();
bool reloadFreePullFrame (float xHand);
bool reloadFreeAttachFrame (game::Ent p);
// vr_wpnholster.cpp: `p`'s empty hand closing at another player's holster takes the gun in it.
void mpwpnHolsterFrame (game::Ent p, float xHand);

} // namespace qc
