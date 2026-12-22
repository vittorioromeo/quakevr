// cu_misc.cpp -- the game code of QuakeC's copper/cu_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_misc.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int targetname = 91;
constexpr int cu_strength = 4341;
constexpr int cu_cnt = 4334;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_info_null = 22606;
constexpr int cu_info_notnull = 22607;
constexpr int cu_misc_model_animate = 22608;
constexpr int cu_misc_model_use = 22609;
constexpr int cu_misc_model = 22610;
constexpr int cu_target_heal_setmax = 22611;
constexpr int cu_target_heal_do = 22612;
constexpr int cu_target_heal_use = 22613;
constexpr int cu_target_heal = 22614;
constexpr int cu_target_kill_remove = 22615;
constexpr int cu_target_kill_rando = 22616;
constexpr int cu_target_kill_go = 22617;
constexpr int cu_target_kill_use = 22618;
constexpr int cu_target_kill = 22619;
constexpr int cu_toggle_autosave = 22620;
constexpr int cu_target_autosave_use = 22621;
constexpr int cu_target_autosave = 22622;
constexpr int cu_lavaball_touch = 22623;
constexpr int cu_lavaball_fly = 22624;
constexpr int cu_lavaball_toggle = 22625;
constexpr int cu_lavaball_use = 22626;
constexpr int cu_lavaball_idle = 22627;
constexpr int cu_misc_fireball = 22628;
constexpr int cu_target_multiprint_use = 22629;
constexpr int cu_target_multiprint = 22630;
constexpr int cu_viewthing = 22631;
constexpr int cu_noclass = 22632;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm auto_ {57321}; // "auto"
constexpr game::StrImm autosaves_disabled_nl {76005}; // "Autosaves disabled\n"
constexpr game::StrImm autosaves_reenabled_nl {76006}; // "Autosaves reenabled\n"
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm misc_sav_wav {76008}; // "misc/sav.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm noclass_spawned_at {53878}; // "noclass spawned at"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm respawning_flag_set_skipping_autosave_nl {76007}; // "RESPAWNING flag set, skipping autosave\n"
constexpr game::StrImm target_autosave {76004}; // "target_autosave"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

/*cu:QUAKED info_null (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for spotlights, etc. Not present in game.
*/
// copper/cu_misc.qc:14
void cu_info_null (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_null);
	// remove(self);
	bi::remove (self);
	// }
}

/*cu:QUAKED info_notnull (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for lighting. Present in game.
*/
// copper/cu_misc.qc:32
void cu_info_notnull (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_notnull);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// }
}

// copper/cu_misc.qc:55
void cu_misc_model_animate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_model_animate);
	float t2;
	int t3;
	glm::vec3 cu_anim;
	// if (self.state) cu_anim = self.pos2;
	if (self->state != 0.0f)
	{
		cu_anim = self->pos2;
		// else cu_anim = self.pos1;
	}
	else
	{
		cu_anim = self->pos1;
		// self.frame += 1;
	}
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame > cu_anim_z)
	if (self->frame > cu_anim.z)
	{
		// self.frame = cu_anim_x;
		self.set (&qfields::frame, cu_anim.x);
		// if (self.spawnflags & cu_SPAWN_MODEL_ANIMONCE && !self.state)
		t2 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t3 = QI (t2 != 0.0f);
		if (t3)
		{
			t3 = QI (!self->state);
		}
		if (t2 && QF (t3))
		{
			// self.state = !self.state;
			self.set (&qfields::state, !self->state);
			// self.frame = self.pos1_y;
			self.set (&qfields::frame, self->pos1.y);
			// self.nextthink = time + self.speed;
			self.set (&qfields::nextthink, G->time + self->speed);
			// return;
			return;
		}
		// self.nextthink = time + self.speed;
	}
	self.set (&qfields::nextthink, G->time + self->speed);
	// }
}

// copper/cu_misc.qc:76
void cu_misc_model_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_model_use);
	// self.state = !self.state;
	self.set (&qfields::state, !self->state);
	// if (self.spawnflags & cu_SPAWN_MODEL_TOGGLEVIS)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state)
		if (self->state != 0.0f)
		{
			// self.modelindex = self.cu_oldstyle;
			self.set (&qfields::modelindex, self->cu_oldstyle);
			// setmodel (self, self.model);
			bi::setmodel (self, self->model);
			// setsize(self, '-16 -16 -16', '16 16 16');
			bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
			// if (self.pos1)
			if (qvnot (self->pos1))
			{
				return;
			}
			// self.nextthink = time + self.speed;
			self.set (&qfields::nextthink, G->time + self->speed);
			// self.think = cu_misc_model_animate;
			self.set (&qfields::think, G->cu_misc_model_animate);
			// else
			return;
		}
		// self.cu_oldstyle = self.modelindex;
		self.set (&qfields::cu_oldstyle, self->modelindex);
		// self.modelindex = 0;
		self.set (&qfields::modelindex, 0.0f);
		// self.nextthink = 0;
		self.set (&qfields::nextthink, 0.0f);
		// }
		return;
	}
	// if (self.state)
	if (self->state != 0.0f)
	{
		// self.frame = self.pos2_y;
		self.set (&qfields::frame, self->pos2.y);
		// else
		// self.frame = self.pos1_y;
	}
	else
	{
		self.set (&qfields::frame, self->pos1.y);
		// self.nextthink = time + self.speed;
	}
	self.set (&qfields::nextthink, G->time + self->speed);
	// self.think = cu_misc_model_animate;
	self.set (&qfields::think, G->cu_misc_model_animate);
	// }
}

/*cu:QUAKED misc_model (0.6 0.7 0.8) (-8 -8 -8) (8 8 8) TOGGLE_VIS START_INVIS ANIM_ONCE
Display a model. Will not be solid! Use clip to block players/monsters, or a func_wall made of skip to block weapons.

"model" filename of model to stand in for this entity. can be a bsp or an mdl. 
"mangle" exact orientation of the model, values are 'pitch yaw roll', positive pitch is down
"frame" frame of model (0-ordinal)
"skin" skin index on model (0-ordinal)
"pos1" override frame with an animation (firstframe startframe lastframe)
"pos2" if triggerable, second animation to toggle to (firstframe startframe lastframe)
"ideal_yaw" randomly select yaw angle (for quickly scattering props)

TOGGLE_VIS show/hide when triggered
START_INVIS start hidden
ANIM_ONCE if second triggered animation, will play once when triggered (instead of switching loops)

dead player.mdl frame reference because we both know that's what you want:
axdeth: 49 (on back (with axe (duh)))
deatha: 60 (on face)
deathb: 69 (sat)
deathc: 84 (also on face)
deathd: 93 (also on face but arms under forehead as if sad)
deathe: 102 (on side)
*/
// copper/cu_misc.qc:162
void cu_misc_model (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_model);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe (self, self->model);
	// if (self.mangle != '0 0 0')
	if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.angles = self.mangle;
		self.set (&qfields::angles, self->mangle);
		// else if (self.angles != '0 0 0')
	}
	else if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// if (self.angles == '0 -1 0')
		if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
		{
			// self.angles = '-90 0 0';
			self.set (&qfields::angles, glm::vec3 (-90.0f, 0.0f, 0.0f));
			// else if (self.angles == '0 -2 0')
		}
		else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
		{
			// self.angles = '90 0 0';
			self.set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f));
		}
		// if (self.ideal_yaw)
	}
	if (self->ideal_yaw != 0.0f)
	{
		// self.angles_y = random()*360;
		t0 = qbi::random () * 360.0f;
		t1 = QCPP_ADDRESS (self, fld::angles_y, 808996);
		QCPP_STOREP (t1, QI (t0));
	}
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, '-16 -16 -16', '16 16 16');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if (self.avelocity != cu_VEC_ORIGIN)
	if (qvne (self->avelocity, G->VEC_ORIGIN_))
	{
		// self.movetype = cu_MOVETYPE_FLY;
		self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	}
	// if (self.targetname == cu_string_null && !self.impulse && !self.pos1 && self.avelocity == cu_VEC_ORIGIN)
	t0 = QCPP_SEQ (self->targetname, G->cu_string_null);
	if (QI (t0))
	{
		t1 = QI (!self->impulse);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (qvnot (self->pos1));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (qveq (self->avelocity, G->VEC_ORIGIN_));
	}
	if (t0 && QF (t1))
	{
		// makestatic(self);
		bi::makestatic (self);
		// return;
		return;
	}
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 0.1;
		self.set (&qfields::speed, 0.100000001f);
	}
	// if (self.targetname != cu_string_null)
	if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
	{
		// self.use = cu_misc_model_use;
		self.set (&qfields::use, G->cu_misc_model_use);
		// if (self.spawnflags & cu_SPAWN_MODEL_STARTINVIS)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.cu_oldstyle = self.modelindex;
			self.set (&qfields::cu_oldstyle, self->modelindex);
			// self.modelindex = 0;
			self.set (&qfields::modelindex, 0.0f);
			// self.state = 0;
			self.set (&qfields::state, 0.0f);
			// else
			// self.state = 1;
		}
		else
		{
			self.set (&qfields::state, 1.0f);
			// if (self.pos1)
		}
	}
	if (!qvnot (self->pos1))
	{
		// self.frame = self.pos1_y;
		self.set (&qfields::frame, self->pos1.y);
		// self.think = cu_misc_model_animate;
		self.set (&qfields::think, G->cu_misc_model_animate);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// copper/cu_misc.qc:222
void cu_target_heal_setmax (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal_setmax);
	float t0;
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.count = self.max_health - cu_activator.health;
		t0 = self->max_health - E (G->cu_activator)->health;
		self.set (&qfields::count, t0);
		// else
		// self.count = cu_activator.max_health - cu_activator.health;
	}
	else
	{
		t0 = E (G->cu_activator)->max_health - E (G->cu_activator)->health;
		self.set (&qfields::count, t0);
		// if (self.cu_strength > 0)
	}
	if (self->cu_strength > 0.0f)
	{
		// self.count = ceil(self.count * self.cu_strength);
		self.set (&qfields::count, qbi::ceil (self->count * self->cu_strength));
	}
	// self.count = cu_max(self.lip, self.count);
	self.set (&qfields::count, qc::cu_max (self->lip, self->count));
	// }
}

// copper/cu_misc.qc:233
void cu_target_heal_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal_do);
	float cu_h, t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_tgt;
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// cu_h = cu_min(self.healamount, self.count); // only heal for what's left if we're almost dry
		cu_h = qc::cu_min (self->healamount, self->count);
		// else
		// cu_h = self.healamount;
	}
	else
	{
		cu_h = self->healamount;
		// if (self.target == cu_string_null &&
	}
	t0 = QCPP_SEQ (self->target, G->cu_string_null);
	if (QI (t0))
	{
		// self.cu_target2 == cu_string_null &&
		t1 = QI (QCPP_SEQ (self->cu_target2, G->cu_string_null));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// self.cu_target3 == cu_string_null &&
		t1 = QI (QCPP_SEQ (self->cu_target3, G->cu_string_null));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// self.cu_target4 == cu_string_null)
		t1 = QI (QCPP_SEQ (self->cu_target4, G->cu_string_null));
	}
	if (t0 && QF (t1))
	{
		// cu_tgt = cu_activator;
		cu_tgt = G->cu_activator.ofs ();
		// if ((self.spawnflags & 2) && cu_tgt.classname != "player")
		t0 = (float)((int)self->spawnflags & (int)2.0f);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (QCPP_SNE (E (cu_tgt)->classname, qstr::player));
		}
		if (t0 && QF (t1))
		{
			// return; // player only
			return;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (self->count > 0.0f);
		}
		if (t0 && QF (t1))
		{
			// self.count -= cu_h;
			self.set (&qfields::count, self->count - cu_h);
		}
		// return;
		return;
	}
	// if (self.target == cu_string_null) return;
	if (QCPP_SEQ (self->target, G->cu_string_null))
	{
		return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world.ofs ();
	// cu_tgt = find(cu_tgt,targetname,self.target); if (!cu_tgt) break;
	for (;;)
	{
		frame.loop ();
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->target).ofs ();
		if (!cu_tgt)
		{
			break;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (self->count > 0.0f);
		}
		if (!(t0 && QF (t1)))
			continue;
		// self.count -= cu_h;
		self.set (&qfields::count, self->count - cu_h);
	}
	// }
	// if (self.cu_target2 == cu_string_null) return;
	if (QCPP_SEQ (self->cu_target2, G->cu_string_null))
	{
		return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world.ofs ();
	// cu_tgt = find(cu_tgt,targetname,self.cu_target2); if (!cu_tgt) break;
	for (;;)
	{
		frame.loop ();
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->cu_target2).ofs ();
		if (!cu_tgt)
		{
			break;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (self->count > 0.0f);
		}
		if (!(t0 && QF (t1)))
			continue;
		// self.count -= cu_h;
		self.set (&qfields::count, self->count - cu_h);
	}
	// }
	// if (self.cu_target3 == cu_string_null) return;
	if (QCPP_SEQ (self->cu_target3, G->cu_string_null))
	{
		return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world.ofs ();
	// cu_tgt = find(cu_tgt,targetname,self.cu_target3); if (!cu_tgt) break;
	for (;;)
	{
		frame.loop ();
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->cu_target3).ofs ();
		if (!cu_tgt)
		{
			break;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (self->count > 0.0f);
		}
		if (!(t0 && QF (t1)))
			continue;
		// self.count -= cu_h;
		self.set (&qfields::count, self->count - cu_h);
	}
	// }
	// if (self.cu_target4 == cu_string_null) return;
	if (QCPP_SEQ (self->cu_target4, G->cu_string_null))
	{
		return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world.ofs ();
	// cu_tgt = find(cu_tgt,targetname,self.cu_target4); if (!cu_tgt) break;
	for (;;)
	{
		frame.loop ();
		cu_tgt = bi::find (Ent (cu_tgt), fld::targetname, self->cu_target4).ofs ();
		if (!cu_tgt)
		{
			// }
			return;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal (Ent (cu_tgt), cu_h, (float)((int)self->spawnflags & (int)1.0f));
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (self->count > 0.0f);
		}
		if (!(t0 && QF (t1)))
			continue;
		// self.count -= cu_h;
		self.set (&qfields::count, self->count - cu_h);
	}
	// }
}

// copper/cu_misc.qc:285
void cu_target_heal_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal_use);
	float t0, t1;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		return;
	}
	// if (self.count == 0)
	if (self->count == 0.0f)
	{
		// return; // we're dry
		return;
	}
	// cu_playercount_convert(cu_strength);
	qc::cu_playercount_convert (self, fld::cu_strength);
	// if (!self.state)
	if (!QI (self->state))
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
		// if ((self.spawnflags & 8) && cu_activator.health >= 0 && cu_activator.max_health)
		t0 = (float)((int)self->spawnflags & (int)8.0f);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->cu_activator)->health >= 0.0f;
		}
		t0 = t0 && t1;
		if (t0 && E (G->cu_activator)->max_health)
		{
			// cu_target_heal_setmax();
			qc::cu_target_heal_setmax (self);
		}
		// return;
		return;
	}
	// cu_target_heal_do();
	qc::cu_target_heal_do (self);
	// }
}

/*cu:QUAKED target_heal (0.75 0.25 0) (-8 -8 -8) (8 8 8) OVERHEAL PLAYER_ONLY TRIGGER_FIRST AUTO_AMT
Heals activator for 'healamount' when triggered. Use for healing pools, first aid dispensers, etc.
If it has any targets, it heals them instead, even doors and buttons. This will not reset 'dead' doors or buttons with a wait of -1.

Spawnflags:
OVERHEAL	will ignore target's max_health when healing
PLAYER_ONLY	will ignore any targets or activators which aren't clients
TRIGGER_FIRST	will treat its first trigger as an activation, then work normally after
AUTO_AMT	if trigger_first, will choose 'count' based on how much health the activator needs when first triggered, for dirty lazy automatic game balance

Keyvalues:
"healamount" amount to heal per use, default 5
"count" expire after healing this much in total, default -1 (never)
"strength" count will be multiplied by this much, default 1. -4 for the number of players.
  "lip" if auto, never set count less than this much, defaults to healamount
  "max_health" if auto, never set count to heal *target* above this much
*/
// copper/cu_misc.qc:349
void cu_target_heal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_heal);
	// if (self.healamount <= 0)
	if (self->healamount <= 0.0f)
	{
		// self.healamount = 5;
		self.set (&qfields::healamount, 5.0f);
	}
	// if (!self.count)
	if (!QI (self->count))
	{
		// self.count = -1;
		self.set (&qfields::count, -1.0f);
	}
	// if (!(self.spawnflags & 4))
	if (!QI ((float)((int)self->spawnflags & (int)4.0f)))
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
	}
	// if (!self.cu_strength)
	if (!QI (self->cu_strength))
	{
		// self.cu_strength = 1;
		self.set (&qfields::cu_strength, 1.0f);
	}
	// if (self.spawnflags & 8)
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		// if (!self.lip) self.lip = self.healamount;
		if (!QI (self->lip))
		{
			self.set (&qfields::lip, self->healamount);
		}
		// self.use = cu_target_heal_use;
	}
	self.set (&qfields::use, G->cu_target_heal_use);
	// }
}

// copper/cu_misc.qc:371
void cu_target_kill_remove (Ent cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_remove);
	float t0, t1;
	// if ((self.spawnflags & 1) == 0)
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) == 0.0f)
	{
		// cu_RemoveTarget(cu_t);
		qc::cu_RemoveTarget (game::self (), cu_t);
		// return;
		return;
	}
	// if ((cu_t.flags & cu_FL_MONSTER) && (cu_t.deadflag == cu_DEAD_NO))
	t0 = (float)((int)E (cu_t)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (cu_t)->deadflag == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// cu_T_Damage(cu_t, cu_activator, self, cu_t.health + 20, cu_DMGTYPE_SCRIPT);
		qc::cu_T_Damage (cu_t, G->cu_activator, G->self, E (cu_t)->health + 20.0f, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
		// }
		return;
	}
	// else if (cu_t.cu_customflags & cu_CFL_SPAWNER)
	if ((float)((int)E (cu_t)->cu_customflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// while (cu_t.count > 0)
		for (;;)
		{
			frame.loop ();
			if (!(E (cu_t)->count > 0.0f))
				break;
			// killed_monsters = killed_monsters + 1;
			G->killed_monsters = G->killed_monsters + 1.0f;
			// WriteByte (cu_MSG_ALL, cu_SVC_KILLEDMONSTER);
			qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
			// cu_t.count -= 1;
			cu_t.set (&qfields::count, E (cu_t)->count - 1.0f);
		}
		// }
		// remove(cu_t);
		bi::remove (cu_t);
		// }
		return;
	}
	// cu_RemoveTarget(cu_t);
	qc::cu_RemoveTarget (game::self (), cu_t);
	// }
}

// copper/cu_misc.qc:398
void cu_target_kill_rando ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_rando);
	float cu_randy, t0, t1;
	int cu_t;
	// cu_SUB_CountTargets();
	qc::cu_SUB_CountTargets (game::self ());
	// self.cu_cnt += self.frags;
	t0 = E (G->self)->cu_cnt + E (G->self)->frags;
	t1 = QF (QCPP_ADDRESS (G->self, fld::cu_cnt, 809376));
	QCPP_STOREP (QI (t1), QI (t0));
	// if (!self.cu_cnt) return;
	if (!QI (E (G->self)->cu_cnt))
	{
		return;
	}
	// cu_randy = ceil( random() * self.cu_cnt );
	F (OFS_RETURN) = qbi::random ();
	cu_randy = qbi::ceil (F (OFS_RETURN) * E (G->self)->cu_cnt);
	// cu_t = world;
	cu_t = G->world.ofs ();
	// if (self.target != cu_string_null) while ( cu_randy > 0 )
	if (QI (QCPP_SNE (E (G->self)->target, G->cu_string_null)))
	{
		for (;;)
		{
			frame.loop ();
			if (!(cu_randy > 0.0f))
				break;
			// cu_t = find (cu_t, targetname, self.target);
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->target).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.cu_target2 != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT (cu_t);
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (G->self)->cu_target2, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			frame.loop ();
			if (!(cu_randy > 0.0f))
				break;
			// cu_t = find (cu_t, targetname, self.cu_target2);
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target2).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.cu_target3 != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT (cu_t);
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (G->self)->cu_target3, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			frame.loop ();
			if (!(cu_randy > 0.0f))
				break;
			// cu_t = find (cu_t, targetname, self.cu_target3);
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target3).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.cu_target4 != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT (cu_t);
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (G->self)->cu_target4, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			frame.loop ();
			if (!(cu_randy > 0.0f))
				break;
			// cu_t = find (cu_t, targetname, self.cu_target4);
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target4).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.killtarget != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT (cu_t);
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (G->self)->killtarget, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			frame.loop ();
			if (!(cu_randy > 0.0f))
				break;
			// cu_t = find (cu_t, targetname, self.killtarget);
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->killtarget).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// cu_target_kill_remove(cu_t);
	qc::cu_target_kill_remove (Ent (cu_t));
	// }
}

// copper/cu_misc.qc:445
void cu_target_kill_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_go);
	int cu_t;
	// if (self.spawnflags & 2)
	if ((float)((int)E (G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_target_kill_rando();
		qc::cu_target_kill_rando ();
		// return;
		return;
	}
	// if (self.target != cu_string_null) {
	if (QI (QCPP_SNE (E (G->self)->target, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world.ofs ();
		// cu_t = find(cu_t, targetname, self.target);
		for (;;)
		{
			frame.loop ();
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->target).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove (Ent (cu_t));
		}
		// } while ( 1 );
	}
	// if (self.cu_target2 != cu_string_null) {
	if (QI (QCPP_SNE (E (G->self)->cu_target2, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world.ofs ();
		// cu_t = find(cu_t, targetname, self.cu_target2);
		for (;;)
		{
			frame.loop ();
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target2).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove (Ent (cu_t));
		}
		// } while ( 1 );
	}
	// if (self.cu_target3 != cu_string_null) {
	if (QI (QCPP_SNE (E (G->self)->cu_target3, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world.ofs ();
		// cu_t = find(cu_t, targetname, self.cu_target3);
		for (;;)
		{
			frame.loop ();
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target3).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove (Ent (cu_t));
		}
		// } while ( 1 );
	}
	// if (self.cu_target4 != cu_string_null) {
	if (QI (QCPP_SNE (E (G->self)->cu_target4, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world.ofs ();
		// cu_t = find(cu_t, targetname, self.cu_target4);
		for (;;)
		{
			frame.loop ();
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target4).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove (Ent (cu_t));
		}
		// } while ( 1 );
	}
	// if (self.killtarget != cu_string_null) {
	if (QI (QCPP_SNE (E (G->self)->killtarget, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world.ofs ();
		// cu_t = find(cu_t, targetname, self.killtarget);
		for (;;)
		{
			frame.loop ();
			cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->killtarget).ofs ();
			// if (!cu_t) break;
			if (!cu_t)
			{
				// }
				return;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove (Ent (cu_t));
		}
		// } while ( 1 );
	}
	// }
}

// copper/cu_misc.qc:498
void cu_target_kill_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill_use);
	int cu_killer;
	// if (!self.delay)
	if (!QI (E (G->self)->delay))
	{
		// cu_target_kill_go();
		qc::cu_target_kill_go ();
		// return;
		return;
	}
	// entity cu_killer = spawn();
	cu_killer = bi::spawn ().ofs ();
	// cu_SUB_CopyTargets(cu_killer);
	qc::cu_SUB_CopyTargets (game::self (), Ent (cu_killer));
	// cu_killer.think = cu_target_kill_go;
	Ent (cu_killer).set (&qfields::think, G->cu_target_kill_go);
	// cu_killer.nextthink = time + self.delay;
	Ent (cu_killer).set (&qfields::nextthink, G->time + E (G->self)->delay);
	// }
}

/*cu:QUAKED target_kill (0.75 0.5 0) (-8 -8 -8) (8 8 8) MURDER RANDOM
Kills ALL of its targets (1-4) as well as killtargets when triggered. for targets you really don't like.

"delay" wait before killing

MURDER	monsters are damaged to death, and spawners will credit unspawned kills
RANDOM	randomly kill only one target out of all of them
*/
// copper/cu_misc.qc:534
void cu_target_kill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_kill);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.use = cu_target_kill_use;
	self.set (&qfields::use, G->cu_target_kill_use);
	// }
}

// copper/cu_misc.qc:542
void cu_toggle_autosave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_toggle_autosave);
	float cu_printed;
	int cu_e;
	// entity cu_e = world;
	cu_e = G->world.ofs ();
	// float cu_printed = cu_FALSE;
	cu_printed = 0.0f;
	// cu_e = find(cu_e, classname, "target_autosave");
	do
	{
		frame.loop ();
		cu_e = bi::find (Ent (cu_e), fld::classname, qstr::target_autosave).ofs ();
		// if (!cu_e) break;
		if (!cu_e)
		{
			// }
			return;
		}
		// if (cu_e.use == cu_target_autosave_use)
		if (E (cu_e)->use == G->cu_target_autosave_use)
		{
			// cu_e.use = cu_SUB_Null;
			Ent (cu_e).set (&qfields::use, G->cu_SUB_Null);
			// if (!cu_printed)
			if (!QI (cu_printed))
			{
				// bprint("Autosaves disabled\n");
				bi::bprint (qstr::autosaves_disabled_nl);
				// cu_printed = cu_TRUE;
				cu_printed = G->TRUE_;
			}
			// } else {
			// cu_e.use = cu_target_autosave_use;
		}
		else
		{
			Ent (cu_e).set (&qfields::use, G->cu_target_autosave_use);
			// if (!cu_printed)
			if (!QI (cu_printed))
			{
				// bprint("Autosaves reenabled\n");
				bi::bprint (qstr::autosaves_reenabled_nl);
				// cu_printed = cu_TRUE;
				cu_printed = G->TRUE_;
			}
			// } while (cu_e != world);
		}
	} while (cu_e != G->world.ofs ());
	// }
}

// copper/cu_misc.qc:570
void cu_target_autosave_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_autosave_use);
	// if (time < self.cu_pain_finished)
	if (G->time < self->cu_pain_finished)
	{
		// return;
		return;
	}
	// self.cu_pain_finished = time + 0.5; // fix for juzley double autosaving, the numpty
	self.set (&qfields::cu_pain_finished, G->time + 0.5f);
	// if (self.enemy)
	if (self->enemy)
	{
		// cu_activator = self.enemy;
		G->cu_activator = self->enemy;
		// self.enemy = world;
		self.set (&qfields::enemy, G->world);
	}
	// if (cu_activator.classname != "player") return;
	if (QI (QCPP_SNE (E (G->cu_activator)->classname, qstr::player)))
	{
		return;
	}
	// if (time < 2) // make sure an autosave fired from a player start doesn't happen too early
	if (G->time < 2.0f)
	{
		// if (serverflags & cu_SVFL_RESPAWNING)
		if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// dprint("RESPAWNING flag set, skipping autosave\n");
			bi::dprint (qstr::respawning_flag_set_skipping_autosave_nl);
			// return;
			return;
		}
		// self.enemy = cu_activator;
		self.set (&qfields::enemy, G->cu_activator);
		// self.think = cu_target_autosave_use;
		self.set (&qfields::think, G->cu_target_autosave_use);
		// self.nextthink = 2;
		self.set (&qfields::nextthink, 2.0f);
		// return;
		return;
	}
	// sound(cu_activator, cu_CHAN_VOICE, "misc/sav.wav", 1.0, cu_ATTN_NORM);
	qc::sound (G->cu_activator, G->VR_ATT_DAGGER_, qstr::misc_sav_wav, 1.0f, G->TRUE_);
	// cu_autosave(cu_activator, self.message);
	qc::cu_autosave (G->cu_activator, self->message);
	// }
}

/*cu:QUAKED target_autosave (1 .0 .5) (-8 -8 -8) (8 8 8)
Saves the game when triggered by a player. Never appears in multiplayer. 
the bprint tends to stomp any other prints on screen in most quake clients, so use a delayed trigger_relay if you fire this from an important pickup/trigger_counter/something else that puts text on screen more important than the autosave blurb.

Keys:
"message" change save file name, defaults to 'auto'
*/
// copper/cu_misc.qc:613
void cu_target_autosave (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_autosave);
	float t0;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWN_COOPONLY) | cu_SPAWN_NOTCOOP;
	F (OFS_RETURN) = qc::cu_not (self->spawnflags, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	self.set (&qfields::spawnflags, (float)((int)F (OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.message == cu_string_null)
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		// self.message = "auto";
		self.set (&qfields::message, qstr::auto_);
	}
	// precache_sound2("misc/sav.wav");
	bi::precache_sound2 (qstr::misc_sav_wav);
	// self.use = cu_target_autosave_use;
	self.set (&qfields::use, G->cu_target_autosave_use);
	// }
}

// copper/cu_misc.qc:637
void cu_lavaball_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_touch);
	float t0;
	// if (cu_CheckProjectilePassthru()) return cu_FALSE;
	t0 = qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f;
	if (QI (t0))
	{
		I (OFS_RETURN) = I (616);
		return;
	}
	// if (other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// sound (self, cu_CHAN_WEAPON, "zombie/z_hit.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->TRUE_, qstr::zombie_z_hit_wav, 1.0f, G->VR_ATT_DAGGER_);
		// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_LAVA);
		qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	// remove(self);
	bi::remove (G->self);
	// }
	QCPP_DONE ();
	return;
}

// copper/cu_misc.qc:648
void cu_lavaball_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_fly);
	int cu_fireball;
	glm::vec3 cu_vel;
	// cu_vel = self.movedir * self.speed;
	cu_vel = self->movedir * self->speed;
	// cu_vel_x += cu_crandom() * self.mangle_x;
	F (OFS_RETURN) = qc::cu_crandom ();
	cu_vel.x = cu_vel.x + (F (OFS_RETURN) * self->mangle.x);
	// cu_vel_y += cu_crandom() * self.mangle_y;
	F (OFS_RETURN) = qc::cu_crandom ();
	cu_vel.y = cu_vel.y + (F (OFS_RETURN) * self->mangle.y);
	// cu_vel_z += cu_crandom() * self.mangle_z;
	F (OFS_RETURN) = qc::cu_crandom ();
	cu_vel.z = cu_vel.z + (F (OFS_RETURN) * self->mangle.z);
	// cu_fireball = cu_launch_lavamissile(self.origin, cu_vel);
	cu_fireball = qc::cu_launch_lavamissile (self->origin, cu_vel).ofs ();
	// cu_fireball.movetype = cu_MOVETYPE_TOSS;
	Ent (cu_fireball).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// cu_fireball.classname = "fireball";
	Ent (cu_fireball).set (&qfields::classname, qstr::fireball);
	// if (!(self.spawnflags & 4))
	if (!QI ((float)((int)self->spawnflags & (int)4.0f)))
	{
		// cu_fireball.touch = cu_lavaball_touch;
		Ent (cu_fireball).set (&qfields::touch, G->cu_lavaball_touch);
	}
	// cu_fireball.dmg = self.dmg;
	Ent (cu_fireball).set (&qfields::dmg, self->dmg);
	// }
}

// copper/cu_misc.qc:667
void cu_lavaball_toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_toggle);
	float t0;
	// self.state = !self.state;
	self.set (&qfields::state, !self->state);
	// if (!self.state)
	if (!QI (self->state))
	{
		// self.nextthink = 0;
		self.set (&qfields::nextthink, 0.0f);
		// return;
		return;
	}
	// self.think = cu_lavaball_idle;
	self.set (&qfields::think, G->cu_lavaball_idle);
	// self.nextthink = time + self.delay + random() * self.cu_rand;
	t0 = G->time + self->delay;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->healamount);
	self.set (&qfields::nextthink, t0);
	// }
}

// copper/cu_misc.qc:679
void cu_lavaball_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_use);
	float t0;
	// self.nextthink = time + self.delay + random() * self.cu_rand;
	t0 = G->time + self->delay;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->healamount);
	self.set (&qfields::nextthink, t0);
	// self.think = cu_lavaball_fly;
	self.set (&qfields::think, G->cu_lavaball_fly);
	// }
}

// copper/cu_misc.qc:685
void cu_lavaball_idle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lavaball_idle);
	float t0;
	// cu_lavaball_fly();
	qc::cu_lavaball_fly (self);
	// self.nextthink = time + self.wait + random() * self.cu_rand;
	t0 = G->time + self->wait;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->healamount);
	self.set (&qfields::nextthink, t0);
	// }
}

/*cu:QUAKED misc_fireball (0 .5 .8) (-8 -8 -8) (8 8 8) START_OFF BURST EXPLODE
Lavaball Launcher.
Fires randomly. Trigger to turn on/off. 

"wait" min pause between balls
"rand" max extra pause between balls (total pause is 'wait' + 'rand' * random())
"speed" launch velocity, defaults to 1000
"movedir" launch direction, defaults to straight up (0 0 1)
"mangle" amount of randomness to apply to velocity (x, y, z)
"dmg" damage on contact, default 20

Spawnflags
START_OFF start off
BURST fires "delay" seconds after being triggered
EXPLODE blow up on contact, does 'dmg' damage (default 20)
*/
// copper/cu_misc.qc:725
void cu_misc_fireball (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_fireball);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// precache_model ("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// self.classname = "fireball";
	self.set (&qfields::classname, qstr::fireball);
	// self.wait = cu_zeroconvertdefault(self.wait, 3);
	self.set (&qfields::wait, qc::cu_zeroconvertdefault (self->wait, 3.0f));
	// self.cu_rand = cu_zeroconvertdefault(self.cu_rand, 5);
	self.set (&qfields::healamount, qc::cu_zeroconvertdefault (self->healamount, 5.0f));
	// self.dmg = cu_zeroconvertdefault(self.dmg, 20);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 20.0f));
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		// self.think = cu_lavaball_idle;
		self.set (&qfields::think, G->cu_lavaball_idle);
		// self.nextthink = time + self.delay + (random() * self.cu_rand);
		t0 = G->time + self->delay;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + (F (OFS_RETURN) * self->healamount);
		self.set (&qfields::nextthink, t0);
		// else // targeted
		// if (self.spawnflags & 2) // fire on trigger
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.use = cu_lavaball_use;
		self.set (&qfields::use, G->cu_lavaball_use);
		// else      // toggle on trigger
		// self.state = (self.spawnflags & 1);
	}
	else
	{
		self.set (&qfields::state, (float)((int)self->spawnflags & (int)1.0f));
		// self.use = cu_lavaball_toggle;
		self.set (&qfields::use, G->cu_lavaball_toggle);
		// cu_lavaball_toggle();
		qc::cu_lavaball_toggle (self);
		// if (self.mangle == cu_VEC_ORIGIN)
	}
	if (qveq (self->mangle, G->VEC_ORIGIN_))
	{
		// self.mangle = '50 50 100';
		self.set (&qfields::mangle, glm::vec3 (50.0f, 50.0f, 100.0f));
	}
	// if (self.movedir == cu_VEC_ORIGIN)
	if (qveq (self->movedir, G->VEC_ORIGIN_))
	{
		// self.movedir = '0 0 1';
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
		// else
		// self.movedir = normalize(self.movedir);
	}
	else
	{
		self.set (&qfields::movedir, qbi::normalize (self->movedir));
		// self.speed = cu_zeroconvertdefault(self.speed, 1000);
	}
	self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 1000.0f));
	// }
}

// copper/cu_misc.qc:768
void cu_target_multiprint_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_multiprint_use);
	const Ent self = game::self ();
	// if ( self.message != cu_string_null )
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		// cu_SUB_PrintMessage();
		qc::cu_SUB_PrintMessage (self);
		// if (!(self.spawnflags & 1))
		if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
		{
			// sound (cu_activator, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
			qc::sound (G->cu_activator, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->TRUE_);
		}
		// self.message = self.noise;
		self.set (&qfields::message, self->noise);
		// self.noise = self.noise1;
		self.set (&qfields::noise, self->noise1);
		// self.noise1 = self.noise2;
		self.set (&qfields::noise1, self->noise2);
		// self.noise2 = self.noise3;
		self.set (&qfields::noise2, self->noise3);
		// self.noise3 = self.noise4;
		self.set (&qfields::noise3, self->noise4);
		// self.noise4 = cu_string_null;
		self.set (&qfields::noise4, G->cu_string_null);
		// }
		return;
	}
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets ();
	// }
}

/*cu:QUAKED target_multiprint (.5 .5 .5) (-8 -8 -8) (8 8 8) SILENT
This entity will print a different string every time it's triggered.  Prints "message", 
"noise", "noise1", "noise2", "noise3", then "noise4."  Once all strings are used up, it will 
fire its targets instead (so several of these can be chained if you really need that 
many prints in a row).

SILENT: Don't play the beep wav when triggered.
*/
// copper/cu_misc.qc:823
void cu_target_multiprint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_multiprint);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.use = cu_target_multiprint_use;
	self.set (&qfields::use, G->cu_target_multiprint_use);
	// }
}

// copper/cu_misc.qc:840
void cu_viewthing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_viewthing);
	// self.movetype = cu_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// precache_model ("progs/player.mdl");
	bi::precache_model (qstr::progs_player_mdl);
	// setmodel (self, "progs/player.mdl");
	bi::setmodel (self, qstr::progs_player_mdl);
	// }
}

// copper/cu_misc.qc:853
void cu_noclass (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_noclass);
	// cu_dprint3("noclass spawned at",vtos(self.origin),"\n");
	qc::cu_dprint3 (qstr::noclass_spawned_at, game::Str (QI (bi::vtos (self->origin).bits ())), qstr::nl);
	// remove (self);
	bi::remove (self);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_info_null ()
{
	float* const qg = qcvm->globals;
	qc::cu_info_null (game::self ());
	QCPP_DONEG ();
}
void cu_info_notnull ()
{
	float* const qg = qcvm->globals;
	qc::cu_info_notnull (game::self ());
	QCPP_DONEG ();
}
void cu_misc_model_animate ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_model_animate (game::self ());
	QCPP_DONEG ();
}
void cu_misc_model_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_model_use (game::self ());
	QCPP_DONEG ();
}
void cu_misc_model ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_model (game::self ());
	QCPP_DONEG ();
}
void cu_target_heal_setmax ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_heal_setmax (game::self ());
	QCPP_DONEG ();
}
void cu_target_heal_do ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_heal_do (game::self ());
	QCPP_DONEG ();
}
void cu_target_heal_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_heal_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_heal ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_heal (game::self ());
	QCPP_DONEG ();
}
void cu_target_kill_remove ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_kill_remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_target_kill_rando ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_kill_rando ();
	QCPP_DONEG ();
}
void cu_target_kill_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_kill_go ();
	QCPP_DONEG ();
}
void cu_target_kill_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_kill_use ();
	QCPP_DONEG ();
}
void cu_target_kill ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_kill (game::self ());
	QCPP_DONEG ();
}
void cu_toggle_autosave ()
{
	float* const qg = qcvm->globals;
	qc::cu_toggle_autosave ();
	QCPP_DONEG ();
}
void cu_target_autosave_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_autosave_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_autosave ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_autosave (game::self ());
	QCPP_DONEG ();
}
void cu_lavaball_touch ()
{
	qc::cu_lavaball_touch ();
}
void cu_lavaball_fly ()
{
	float* const qg = qcvm->globals;
	qc::cu_lavaball_fly (game::self ());
	QCPP_DONEG ();
}
void cu_lavaball_toggle ()
{
	float* const qg = qcvm->globals;
	qc::cu_lavaball_toggle (game::self ());
	QCPP_DONEG ();
}
void cu_lavaball_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_lavaball_use (game::self ());
	QCPP_DONEG ();
}
void cu_lavaball_idle ()
{
	float* const qg = qcvm->globals;
	qc::cu_lavaball_idle (game::self ());
	QCPP_DONEG ();
}
void cu_misc_fireball ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_fireball (game::self ());
	QCPP_DONEG ();
}
void cu_target_multiprint_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_multiprint_use ();
	QCPP_DONEG ();
}
void cu_target_multiprint ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_multiprint (game::self ());
	QCPP_DONEG ();
}
void cu_viewthing ()
{
	float* const qg = qcvm->globals;
	qc::cu_viewthing (game::self ());
	QCPP_DONEG ();
}
void cu_noclass ()
{
	float* const qg = qcvm->globals;
	qc::cu_noclass (game::self ());
	QCPP_DONEG ();
}
} // namespace qct

// The entities documented here whose spawn functions are elsewhere (TrenchBroom: fgdgen.py).
/*cu:QUAKED misc_external_map (0.6 0.7 0.8) (-4 -4 -4) (4 4 4)

"_external_map"				Specifies the filename of the .map to import.
"_external_map_classname"	What entity you want the external map to turn in to. You can use internal qbsp entity types such as "func_detail", or a regular bmodel classname like "func_wall" or "func_door".
"_external_map_angles"		Rotation for the prefab, "pitch yaw roll" format. Negative pitch is UP.
"_external_map_angle"		Short version of "_external_map_angles" for when you want to specify just a yaw rotation.
"_external_map_scale"		Scale factor for the prefab, defaults to 1. Either specify a single value or three scales, "x y z".
*/
