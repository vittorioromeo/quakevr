// decls/vr_foeai.h -- foe tactics (vr_foeai*.cpp; docs/vr-port/FOE_TACTICS.md): what the armed humanoids' code asks of
// them, and what the tactics' files share.
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace foeai
{
// The manoeuvre an armed humanoid is in (.vr_fa_act): one at a time, each in its own file, which ends it.
enum Act : int
{
	none = 0,
	roll = 1, // off a blast to come (vr_foeai_evade.cpp)
	sidestep = 2, // ... a quick lunge aside
	toCover = 3, // on its way behind something (vr_foeai_cover.cpp)
	inCover = 4, // ... down behind it, or out of it for its shots
	lunge = 5, // at you, its blow in it (vr_foeai_melee.cpp)
	runBy = 6, // past you, its blow as it goes by
	leap = 7, // a jump slash
	charge = 8, // an ogre's (vr_foeai_charge.cpp)
};

// How a glide's frame went.
enum class Glide : unsigned char
{
	off, // none under way
	going,
	blocked, // it got no further this frame: a wall, a ledge, somebody
	done, // its time over
};

// A blow on the move (VR_FA_BlowOnTheMove).
enum class Blow : unsigned char
{
	drawing, // its arms on their way back
	held, // drawn back, and waiting
	striking, // let go, not there yet
	landed, // past the moment it lands or misses, its arms on their way out of it
	over, // its arms free again
	lost, // parried, hurt, knocked down: stop there
};
} // namespace foeai

namespace qc
{
// The armed humanoids' hooks (vr_armedgrunt.cpp).
void VR_FA_Frame (game::Ent g); // every server frame, before its weapon is placed
bool VR_FA_Busy (game::Ent g); // in a stance or a manoeuvre: no frame of its skipped
bool VR_FA_Step (game::Ent self, float d); // a step of its run: true, it has made it
float VR_FA_CheckAttack (game::Ent self, float d); // 0 no attack now, 1 one begun, -1 its own rules decide
bool VR_FA_Reload (game::Ent self); // about to reload: true, it does something else first
bool VR_FA_Planted (game::Ent g); // it takes no step of its own as it fires or reloads
bool VR_FA_GiveBack (game::Ent self); // ai_run, not out of its own run (after a pain): true, its own run has made this step
float VR_FA_WalkFire (game::Ent self, float dt); // a frame of its shot, on its way to its cover: it goes on
bool VR_FA_BreachHears (game::Ent g, game::Ent foe, float range); // a shot of this reach, a wall between and no way: true, it is after him now
bool VR_FA_Hold (game::Ent self); // ai_run, no attack begun: true, it stays where it is, turning with you
float VR_FA_Accuracy (game::Ent g); // its accuracy's multiplier
bool VR_FA_Strikes (game::Ent g); // its manoeuvre carries its blow: no step in of the blow's own

// What the tactics share.
bool VR_FA_On (float setting); // a tactic's setting, and the tactics as a whole
bool VR_FA_Chance (float share); // once: by how often (vr_foeai) and the skill
void VR_FA_Begin (game::Ent g, foeai::Act act, float seconds);
void VR_FA_Stand (game::Ent g); // no stance asked for
void VR_FA_End (game::Ent g); // ... and its manoeuvre over
void VR_FA_Glide (game::Ent g, glm::vec3 way, float speed, float seconds); // over the floor, every server frame
foeai::Glide VR_FA_GlideFrame (game::Ent g);
bool VR_FA_Shoots (game::Ent g); // a gun of shells, nails or cells in its hands, not an ogre's (the crouch, the cover)
// The floor goes on from it to `to`, nothing between (`walls`: nothing but monsters and props).
bool VR_FA_Level (game::Ent g, glm::vec3 to, float step, bool walls = false);
// The floor goes on from it for `far` units along `way`: level or a gentle slope, no stair, no edge, nobody and nothing in
// its way; and `at` units on (-1: never mind) it is the floor you stand on. `charge`: monsters and props in its way are
// nothing to it, nor is a hole blown in the floor, or a step down and one up again, if it ends no higher than it began.
bool VR_FA_Goes (game::Ent g, glm::vec3 way, float far, float at, bool charge = false);
// On one knee at `at`, facing `yaw`: both its feet, and the knee, find the floor.
bool VR_FA_KneelsAt (game::Ent g, const glm::vec3& at, float yaw);
float VR_FA_RunFrame (game::Ent g, float units); // its run's frame after so many units gone; backwards: below 0

// A blow on the move (vr_foeai_melee.cpp): its weapon drawn back and held there as long as it takes while its body goes
// where its manoeuvre takes it, let go so that blade and body arrive together. For a manoeuvre VR_FA_Strikes knows:
// VR_FA_Begin first, then VR_FA_BlowBegin, then VR_FA_BlowOnTheMove every server frame till it is over or lost. The blow
// takes no step and turns to nobody by itself: the manoeuvre does both (VR_FA_Glide, VR_FA_TurnTo).
void VR_FA_BlowBegin (game::Ent g, int stroke, bool runs); // stroke: a swing's 0 to 3 (overhead, diagonal, flat, rising), -1 any
foeai::Blow VR_FA_BlowOnTheMove (game::Ent g, float arrives); // `arrives`: seconds till it is where the blow is to land
float VR_FA_BlowTakes (game::Ent g); // seconds from letting it go to its landing
void VR_FA_BlowStays (game::Ent g); // this frame, its arms stay where the strike ended
float VR_FA_BlowLegs (game::Ent g); // its legs' frame under the blow: its run's, as far as it has run, or its stand's
float VR_FA_BlowArc (game::Ent g); // the blow's arc, times this
void VR_FA_TurnTo (game::Ent g, float yaw, float speed); // this frame's share of a turn, `speed` degrees a second
int VR_AGP_TellClass (game::Ent g); // its held melee weapon's class (meleetell::classSword ..: vr_armedgrunt_pose.cpp)
void VR_AGP_Whoosh (game::Ent g); // its swing's sound (there too)
// Where the middle of its chest, its gun held against it, is in a stance: ahead of its origin, to its left, up.
// A live grenade within `reach` of `at`, nobody holding it; world: none.
game::Ent VR_FA_GrenadeNear (const glm::vec3& at, float reach);
// A step at a run off what is at `from`; what it stands against in the way: along it.
void VR_FA_WalkOff (game::Ent g, const glm::vec3& from, float step);
glm::vec3 VR_FA_Held (game::Ent g, float crouch, float lean);
void VR_AGFoeCover_Frame (); // (test 321)

// Each tactic's own: a step of its run (true: made), its manoeuvre's server frame.
bool VR_FA_EvadeStep (game::Ent self, float d);
void VR_FA_EvadeFrame (game::Ent g);
void VR_FA_EvadeWatch (game::Ent g); // it has noticed a grenade or a rocket (.vr_fa_ev_at)
void VR_FA_GrenadeLive (game::Ent t); // a grenade's tick, nobody holding it: it tells those it is near
void VR_FA_RocketFlies (game::Ent t); // ... a rocket, as it is fired
bool VR_FA_CoverStep (game::Ent self, float d);
void VR_FA_CoverFrame (game::Ent g);
bool VR_FA_CoverReload (game::Ent self);
float VR_FA_CoverAttack (game::Ent self, float d);
void VR_FA_CoverLook (game::Ent self); // a frame of its shot, in the open: a stage or two of its search for cover
float VR_FA_Shown (game::Ent, const glm::vec3& eye); // the share of its body that eye sees in its stance (16 traces: tests, debug)
bool VR_FA_MeleeStep (game::Ent self, float d);
void VR_FA_MeleeFrame (game::Ent g);
bool VR_FA_MeleeWeave (game::Ent self); // ai_run, no attack begun: true, it has come at you from the side
void VR_AGFoeMelee_Frame (); // (test 322: vr_foeai_melee_test.cpp)
float VR_FA_MeleeAttack (game::Ent self, float d);
bool VR_FA_ChargeStep (game::Ent self, float d);
void VR_FA_ChargeFrame (game::Ent g);
void VR_FA_ChargeShot (game::Ent g, float wid); // it has fired a shot: so many, and it means to charge
bool VR_FA_Steadfast (game::Ent g); // winding up for its charge, or in it: no shot stops it
bool VR_FA_Elite (game::Ent g);

// A shambler breaking a wall to get to you (vr_foeai_breach.cpp): true, it has done what the caller would have.
bool VR_FA_BreachStep (game::Ent self, float d); // a step of its run
bool VR_FA_BreachFace (game::Ent self); // a frame of its smash: turned to the wall, not to you
bool VR_FA_BreachBlow (game::Ent self); // its smash lands

// vr_foeai_hunt, a server frame: every live monster with nobody to chase is after you (vr_foeai_breach.cpp).
void VR_FA_HuntFrame ();

// The tests (vr_agrunt_test).
void VR_FAT_Frame (); // 319, the crouch (vr_foeai_test.cpp)
void VR_FABT_Frame (); // 324, the walls a shambler breaks (vr_foeai_breach_test.cpp)
} // namespace qc
