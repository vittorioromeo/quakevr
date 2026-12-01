// ad_func_buttons.cpp -- the game code of QuakeC's ad/ad_func_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_func_buttons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int angles_y = 20;
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_button_angletarget = 11063;
constexpr int ad_func_button_final_setup = 11064;
constexpr int ad_func_button_done = 11065;
constexpr int ad_func_button_return = 11066;
constexpr int ad_func_button_wait = 11067;
constexpr int ad_func_button_fire = 11068;
constexpr int ad_func_button_use = 11069;
constexpr int ad_func_button_touch = 11070;
constexpr int ad_func_button_killed = 11071;
constexpr int ad_func_button_blocked = 11072;
constexpr int ad_func_button_on = 11073;
constexpr int ad_func_button_off = 11074;
constexpr int ad_func_button_disable = 11075;
constexpr int ad_func_button = 11076;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm buttons_airbut1_wav {56434}; // "buttons/airbut1.wav"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm buttons_switch04_wav {56437}; // "buttons/switch04.wav"
constexpr game::StrImm buttons_switch21_wav {56435}; // "buttons/switch21.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm starting_disabled_with_no_targetname_nl {68417}; // "........ Starting DISABLED with no targetname!\n"
constexpr game::StrImm starting_off_with_no_targetname_nl {68418}; // "........ Starting OFF with no targetname!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_buttons.qc:47
void ad_func_button_angletarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_angletarget);
	glm::vec3 v0;
	// ad_TargetMovedir(self, ad_TRUE);
	qc::ad_TargetMovedir (self, self, G->TRUE_);
	// self.dest2 = self.oldorigin;
	self.set (&qfields::dest2, self->oldorigin);
	// if (self.height) {
	if (self->height != 0.0f)
	{
		// self.dest2 = self.dest2 - (self.size*0.5);
		self.set (&qfields::dest2, self->dest2 - (self->size * 0.5f));
		// self.movedir = normalize(self.dest1 - self.dest2);
		self.set (&qfields::movedir, qbi::normalize (self->dest1 - self->dest2));
		// self.pos2 = self.pos1 + (self.movedir * self.height);
		v0 = self->pos1 + (self->movedir * self->height);
		self.set (&qfields::pos2, v0);
		// };
		return;
	}
	// self.pos2 = self.pos1 + (self.dest1 - self.dest2) + (self.size*0.5);
	v0 = self->pos1 + (self->dest1 - self->dest2);
	self.set (&qfields::pos2, v0 + (self->size * 0.5f));
	// };
}

// ad/ad_func_buttons.qc:74
void ad_func_button_final_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_final_setup);
	// if (self.ad_angletarget != "") {
	if (QI (QCPP_SNE (E (G->self)->ad_angletarget, qstr::empty)))
	{
		// ad_func_door_angletarget();
		qc::ad_func_door_angletarget (game::self ());
	}
	// if (self.spawnflags & ad_BUTTON_STARTDIS) self.ad_estate_disable();
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_disable);
		// };
		return;
	}
	// else if (self.ad_estate & ad_ESTATE_LOWER) {
	if ((float)((int)E (G->self)->ad_estate & (int)G->AID_PLASMA_) != 0.0f)
	{
		// if (self.ad_estate == 1) self.ad_estate_on();
		if (E (G->self)->ad_estate == 1.0f)
		{
			QCALLD (E (G->self)->ad_estate_on);
			// else if (self.ad_estate == 2) {
			return;
		}
		if (E (G->self)->ad_estate == 2.0f)
		{
			// self.ad_estate = ad_ESTATE_ON;
			game::self ().set (&qfields::ad_estate, G->TRUE_);
			// self.ad_estate_off();
			QCALLD (E (G->self)->ad_estate_off);
			// else if (self.ad_estate == 4) self.ad_estate_disable();
			return;
		}
		if (!(E (G->self)->ad_estate == 4.0f))
		{
			return;
		}
		QCALLD (E (G->self)->ad_estate_disable);
		// };
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}

// ad/ad_func_buttons.qc:105
void ad_func_button_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_done);
	// self.frame = 0;     // use normal textures
	self.set (&qfields::frame, 0.0f);
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// if (self.health) self.takedamage = ad_DAMAGE_YES;
	if (self->health != 0.0f)
	{
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// };
}

// ad/ad_func_buttons.qc:115
void ad_func_button_return (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_return);
	// self.state = ad_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.noise1) sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	if (self->noise1.id ())
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, self->volume, G->TRUE_);
	}
	// ad_SUB_CalcMove (self.pos1, self.yaw_speed, ad_func_button_done);
	qc::ad_SUB_CalcMove (self, self->pos1, self->yaw_speed, G->ad_func_button_done);
	// };
}

// ad/ad_func_buttons.qc:129
void ad_func_button_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_wait);
	const Ent self = game::self ();
	int t0;
	// self.state = ad_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.nextthink = self.ltime + self.wait;
	t0 = QI (self->ltime + self->wait);
	self.set (&qfields::nextthink, QF (t0));
	// self.think = ad_func_button_return;
	self.set (&qfields::think, G->ad_func_button_return);
	// ad_activator = self.enemy;
	G->ad_activator = self->enemy;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets ();
	// self.frame = 1;   // use alternate textures
	self.set (&qfields::frame, 1.0f);
	// };
}

// ad/ad_func_buttons.qc:144
void ad_func_button_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_fire);
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_UP || self.state == ad_STATE_TOP) return;
	if (self->state == G->VR_ATT_DAGGER_ || self->state == G->cVR_OffHand)
	{
		return;
	}
	// if (self.ad_angletarget != "") {
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		// self.ad_movetarget = find(world, targetname, self.ad_angletarget);
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->ad_angletarget));
		// self.dest1 = ad_bmodel_origin(self);
		self.set (&qfields::dest1, qc::ad_bmodel_origin (self));
		// if (self.ad_movetarget.ad_bsporigin) self.dest2 = ad_bmodel_origin(self.ad_movetarget);
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::dest2, qc::ad_bmodel_origin (self->ad_movetarget));
			// else self.dest2 = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E (self->ad_movetarget)->origin;
			self.set (&qfields::dest2, v0);
			// self.pos2 = self.pos1 + (self.dest2 - self.dest1) + (self.size*0.5);
		}
		v0 = self->pos1 + (self->dest2 - self->dest1);
		self.set (&qfields::pos2, v0 + (self->size * 0.5f));
	}
	// self.state = ad_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_button_wait);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, G->ad_func_button_wait);
	// };
}

// ad/ad_func_buttons.qc:168
void ad_func_button_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.enemy = other;
	game::self ().set (&qfields::enemy, G->other);
	// ad_func_button_fire();
	qc::ad_func_button_fire (game::self ());
	// };
}

// ad/ad_func_buttons.qc:184
void ad_func_button_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_touch);
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// ad_func_button_fire();
	qc::ad_func_button_fire (self);
	// };
}

// ad/ad_func_buttons.qc:194
void ad_func_button_killed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_killed);
	// self.enemy = ad_damage_attacker;
	self.set (&qfields::enemy, G->ad_damage_attacker);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = ad_DAMAGE_NO; // wil be reset upon return
	self.set (&qfields::takedamage, 0.0f);
	// ad_func_button_fire();
	qc::ad_func_button_fire (self);
	// };
}

// ad/ad_func_buttons.qc:204
void ad_func_button_blocked ()
{
	const FnFrame frame (fnum::ad_func_button_blocked);
	// void() ad_func_button_blocked = { };
}

// ad/ad_func_buttons.qc:208
void ad_func_button_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_on);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	bi::setmodel (self, self->mdl);
	// setorigin(self, self.pos1);
	bi::setorigin (self, self->pos1);
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// if (self.max_health) {
	if (self->max_health != 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.ad_th_die = ad_func_button_killed;
		self.set (&qfields::ad_th_die, G->ad_func_button_killed);
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// };
}

// ad/ad_func_buttons.qc:236
void ad_func_button_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_off);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (self, qstr::empty);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_EMPTY), self->volume, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// setorigin(self, self.pos1);
	bi::setorigin (self, self->pos1);
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// };
}

// ad/ad_func_buttons.qc:256
void ad_func_button_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button_disable);
	// self.ad_estate = ad_ESTATE_DISABLE;
	self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_button_wait);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, G->ad_func_button_wait);
	// };
}

// ad/ad_func_buttons.qc:267
void ad_func_button ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_button);
	float t0;
	int t1;
	glm::vec3 v0, v1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.sounds == 0) self.noise = "buttons/airbut1.wav";
	switch (qcpp_case (E (G->self)->sounds))
	{
		case 0:
			game::self ().set (&qfields::noise, qstr::buttons_airbut1_wav);
			// else if (self.sounds == 1) self.noise = "buttons/switch21.wav";
			break;
		case 1:
			game::self ().set (&qfields::noise, qstr::buttons_switch21_wav);
			// else if (self.sounds == 2) self.noise = "buttons/switch02.wav";
			break;
		case 2:
			game::self ().set (&qfields::noise, qstr::buttons_switch02_wav);
			// else if (self.sounds == 3) self.noise = "buttons/switch04.wav";
			break;
		case 3:
			game::self ().set (&qfields::noise, qstr::buttons_switch04_wav);
			// else if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
			break;
		case 4:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			break;
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// if (self.noise1 != "") precache_sound (self.noise1);
	if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	// self.ad_classtype = ad_CT_FUNCBUTTON;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCBUTTON);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	game::self ().set (&qfields::ad_classgroup, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E (G->self)->model);
	// if (self.angles_y == 0) self.angles_y = 360;
	if (E (G->self)->angles.y == 0.0f)
	{
		QSETF (G->self, fld::angles_y, 522872, 360.0f);
	}
	// ad_SetMovedir (); // Setup move direction base on angles
	qc::ad_SetMovedir (game::self ());
	// if (!self.speed) self.speed = 40;
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 40.0f);
	}
	// if (!self.yaw_speed) self.yaw_speed = self.speed;
	if (!QI (E (G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, E (G->self)->speed);
	}
	// if (!self.wait) self.wait = 1;
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	// if (!self.lip) self.lip = 4;
	if (!QI (E (G->self)->lip))
	{
		game::self ().set (&qfields::lip, 4.0f);
	}
	// self.state = ad_STATE_BOTTOM;
	game::self ().set (&qfields::state, G->TRUE_);
	// self.solid = ad_SOLID_BSP;
	game::self ().set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	game::self ().set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// setorigin (self, self.origin);
	bi::setorigin (G->self, E (G->self)->origin);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
	// self.pos1 = self.origin;
	game::self ().set (&qfields::pos1, E (G->self)->origin);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 522913, QV (OFS_RETURN));
	// if (ad_check_nightmare() == ad_TRUE) { ad_entity_hide(self); return; }
	F (OFS_RETURN) = qc::ad_check_nightmare (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	// if (ad_check_coop() == ad_TRUE) { ad_entity_hide(self); return; }
	F (OFS_RETURN) = qc::ad_check_coop (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	// if (self.height > 0) self.pos2 = self.pos1 + (self.movedir*self.height);
	if (E (G->self)->height > 0.0f)
	{
		v0 = E (G->self)->pos1 + (E (G->self)->movedir * E (G->self)->height);
		game::self ().set (&qfields::pos2, v0);
		// else {
		// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	}
	else
	{
		v0 = E (G->self)->pos1;
		v1 = E (G->self)->movedir;
		v0 = v0 + (v1 * (qbi::fabs (qdot (E (G->self)->movedir, E (G->self)->size)) - E (G->self)->lip));
		game::self ().set (&qfields::pos2, v0);
		// if (self.spawnflags & ad_BUTTON_STARTDIS && self.targetname == "") {
	}
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SEQ (E (G->self)->targetname, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// dprint("\b[BUTTON]\b Starting DISABLED with no targetname!\n");
		bi::dprint (qstr::starting_disabled_with_no_targetname_nl);
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF && self.targetname == "") {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (QCPP_SEQ (E (G->self)->targetname, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// dprint("\b[BUTTON]\b Starting OFF with no targetname!\n");
		bi::dprint (qstr::starting_off_with_no_targetname_nl);
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (self.health) {
	if (E (G->self)->health != 0.0f)
	{
		// self.max_health = self.health;
		game::self ().set (&qfields::max_health, E (G->self)->health);
		// self.ad_th_die = ad_func_button_killed;
		game::self ().set (&qfields::ad_th_die, G->ad_func_button_killed);
		// self.takedamage = ad_DAMAGE_YES;
		game::self ().set (&qfields::takedamage, G->TRUE_);
		// else { self.touch = ad_func_button_touch; VR_AD_ButtonSpawned(); }
	}
	else
	{
		game::self ().set (&qfields::touch, G->ad_func_button_touch);
		qc::VR_AD_ButtonSpawned (game::self ());
		// self.blocked = ad_func_button_blocked;
	}
	game::self ().set (&qfields::blocked, G->ad_func_button_blocked);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_button_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_button_on);
	// self.ad_estate_off = ad_func_button_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_button_off);
	// self.ad_estate_use = ad_func_button_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_func_button_use);
	// self.ad_estate_disable = ad_func_button_disable;
	game::self ().set (&qfields::ad_estate_disable, G->ad_func_button_disable);
	// if (self.ad_angletarget != "") {
	if (QI (QCPP_SNE (E (G->self)->ad_angletarget, qstr::empty)))
	{
		// self.think = ad_func_button_final_setup;
		game::self ().set (&qfields::think, G->ad_func_button_final_setup);
		// self.nextthink = self.ltime + 0.1;
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
		// };
		return;
	}
	// else ad_func_button_final_setup();
	qc::ad_func_button_final_setup ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_button_angletarget ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_angletarget (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_final_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_final_setup ();
	QCPP_DONEG ();
}
void ad_func_button_done ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_done (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_return ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_return (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_wait ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_wait ();
	QCPP_DONEG ();
}
void ad_func_button_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_fire (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_use ();
	QCPP_DONEG ();
}
void ad_func_button_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_touch (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_killed ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_killed (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_blocked ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_blocked ();
	QCPP_DONEG ();
}
void ad_func_button_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_button_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button_disable (game::self ());
	QCPP_DONEG ();
}
void ad_func_button ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_button ();
	QCPP_DONEG ();
}
} // namespace qct
