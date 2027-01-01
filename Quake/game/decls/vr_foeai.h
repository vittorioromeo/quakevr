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
bool VR_FA_Level (game::Ent g, glm::vec3 to, float step); // the floor goes on from it to `to`, nothing between

// Each tactic's own: a step of its run (true: made), its manoeuvre's server frame.
bool VR_FA_EvadeStep (game::Ent self, float d);
void VR_FA_EvadeFrame (game::Ent g);
bool VR_FA_CoverStep (game::Ent self, float d);
void VR_FA_CoverFrame (game::Ent g);
bool VR_FA_CoverReload (game::Ent self);
float VR_FA_CoverAttack (game::Ent self, float d);
bool VR_FA_MeleeStep (game::Ent self, float d);
void VR_FA_MeleeFrame (game::Ent g);
float VR_FA_MeleeAttack (game::Ent self, float d);
bool VR_FA_ChargeStep (game::Ent self, float d);
void VR_FA_ChargeFrame (game::Ent g);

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
