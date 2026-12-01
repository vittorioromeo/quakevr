// ad_func_plats.cpp -- the game code of QuakeC's ad/ad_func_plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_func_plats.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int mdl = 496;
constexpr int oldorigin = 13;
constexpr int origin_z = 12;
constexpr int mins_z = 35;
constexpr int maxs_z = 38;
constexpr int pos2_z = 535;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_plat_hit_bottom = 11092;
constexpr int ad_func_plat_go_down = 11093;
constexpr int ad_func_plat_hit_top = 11094;
constexpr int ad_func_plat_go_up = 11095;
constexpr int ad_func_plat_trigger_touch = 11096;
constexpr int ad_func_plat_trigger_spawn = 11097;
constexpr int ad_func_plat_use = 11098;
constexpr int ad_func_plat_on = 11099;
constexpr int ad_func_plat_off = 11100;
constexpr int ad_func_plat_disable = 11101;
constexpr int ad_func_plat_blocked = 11102;
constexpr int ad_func_plat = 11103;
constexpr int ad_plat_hit_bottom = 11104;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm plats_medplat1_wav {56763}; // "plats/medplat1.wav"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm plats_plat1_wav {56761}; // "plats/plat1.wav"
constexpr game::StrImm plats_plat2_wav {56762}; // "plats/plat2.wav"
constexpr game::StrImm starting_disabled_with_no_targetname_nl {68422}; // "...... Starting DISABLED with no targetname!\n"
constexpr game::StrImm starting_off_with_no_targetname_nl {68423}; // "...... Starting OFF with no targetname!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_plats.qc:45
void ad_func_plat_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_hit_bottom);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, self->volume, G->TRUE_);
	// };
}

// ad/ad_func_plats.qc:53
void ad_func_plat_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_go_down);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.state = ad_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_plat_hit_bottom);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, G->ad_func_plat_hit_bottom);
	// };
}

// ad/ad_func_plats.qc:62
void ad_func_plat_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_hit_top);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.state = ad_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, self->volume, G->TRUE_);
	// self.think = ad_func_plat_go_down;
	self.set (&qfields::think, G->ad_func_plat_go_down);
	// self.nextthink = self.ltime + 3;
	self.set (&qfields::nextthink, self->ltime + 3.0f);
	// };
}

// ad/ad_func_plats.qc:72
void ad_func_plat_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_go_up);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.state = ad_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos1, self.speed, ad_func_plat_hit_top);
	qc::ad_SUB_CalcMove (self, self->pos1, self->speed, G->ad_func_plat_hit_top);
	// };
}

// ad/ad_func_plats.qc:81
void ad_func_plat_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_trigger_touch);
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (E (G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.owner.state == ad_STATE_DISABLED) return;
	if (E (E (G->self)->owner)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (other.health <= 0) return;
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	// self = self.owner;
	G->self = E (G->self)->owner;
	// if (self.state == ad_STATE_BOTTOM) ad_func_plat_go_up ();
	if (E (G->self)->state == G->TRUE_)
	{
		qc::ad_func_plat_go_up (game::self ());
		// };
		return;
	}
	// else if (self.state == ad_STATE_TOP)
	if (E (G->self)->state == G->cVR_OffHand)
	{
		// self.nextthink = self.ltime + 1; // delay going down
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 1.0f);
	}
	// };
}

// ad/ad_func_plats.qc:96
void ad_func_plat_trigger_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_trigger_spawn);
	int ad_trigger;
	glm::vec3 ad_tmin, ad_tmax;
	// ad_trigger = spawn();
	ad_trigger = bi::spawn ().ofs ();
	// ad_trigger.owner = self;
	Ent (ad_trigger).set (&qfields::owner, self);
	// ad_trigger.touch = ad_func_plat_trigger_touch;
	Ent (ad_trigger).set (&qfields::touch, G->ad_func_plat_trigger_touch);
	// ad_trigger.movetype = ad_MOVETYPE_NONE;
	Ent (ad_trigger).set (&qfields::movetype, 0.0f);
	// ad_trigger.solid = ad_SOLID_TRIGGER;
	Ent (ad_trigger).set (&qfields::solid, G->TRUE_);
	// ad_tmin = self.mins + '25 25 0';
	ad_tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	// ad_tmax = self.maxs - '25 25 -8';
	ad_tmax = self->maxs - glm::vec3 (25.0f, 25.0f, -8.0f);
	// if (self.spawnflags & ad_PLAT_MIN_TRIGGER) ad_tmin_z = ad_tmin_z - (self.height + 8);
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		ad_tmin.z = ad_tmin.z - (self->height + 8.0f);
		// else ad_tmin_z = ad_tmax_z - (self.pos1_z - self.pos2_z + 8);
	}
	else
	{
		ad_tmin.z = ad_tmax.z - ((self->pos1.z - self->pos2.z) + 8.0f);
		// if (self.spawnflags & ad_PLAT_LOW_TRIGGER) ad_tmax_z = ad_tmin_z + 8;
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		ad_tmax.z = ad_tmin.z + 8.0f;
	}
	// if (self.size_x <= 50) {
	if (self->size.x <= 50.0f)
	{
		// ad_tmin_x = (self.mins_x + self.maxs_x) / 2;
		ad_tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		// ad_tmax_x = ad_tmin_x + 1;
		ad_tmax.x = ad_tmin.x + 1.0f;
	}
	// if (self.size_y <= 50) {
	if (self->size.y <= 50.0f)
	{
		// ad_tmin_y = (self.mins_y + self.maxs_y) / 2;
		ad_tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		// ad_tmax_y = ad_tmin_y + 1;
		ad_tmax.y = ad_tmin.y + 1.0f;
	}
	// setsize (ad_trigger, ad_tmin, ad_tmax);
	bi::setsize (Ent (ad_trigger), ad_tmin, ad_tmax);
	// };
}

// ad/ad_func_plats.qc:133
void ad_func_plat_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_use);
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
	// if (self.state == ad_STATE_DISABLED) ad_func_plat_go_down();
	if (E (G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_func_plat_go_down (game::self ());
	}
	// };
}

// ad/ad_func_plats.qc:145
void ad_func_plat_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_on);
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
	// if (self.state != ad_STATE_DISABLED) {
	if (self->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// setorigin(self, self.pos2);
		bi::setorigin (self, self->pos2);
		// self.state = ad_STATE_BOTTOM;
		self.set (&qfields::state, G->TRUE_);
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
	}
	// if (self.spawnflags & ad_PLAT_STARTDIS) {
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_PLAT_STARTDIS);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->FL_MONSTER_);
		self.set (&qfields::spawnflags, t0);
		// if (self.state == ad_STATE_DISABLED) ad_func_plat_go_down();
		if (self->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			qc::ad_func_plat_go_down (self);
		}
		// };
	}
}

// ad/ad_func_plats.qc:174
void ad_func_plat_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_off);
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
	// if (self.state != ad_STATE_DISABLED) {
	if (self->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// setorigin(self, self.pos2);
		bi::setorigin (self, self->pos2);
		// self.state = ad_STATE_BOTTOM;
		self.set (&qfields::state, G->TRUE_);
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
	}
	// };
}

// ad/ad_func_plats.qc:196
void ad_func_plat_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_disable);
	// self.ad_estate = ad_ESTATE_DISABLE;
	self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_func_plats.qc:203
void ad_func_plat_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat_blocked);
	// VR_AD_ShaftBlocked(other);
	qc::VR_AD_ShaftBlocked (G->other);
	// ad_T_Damage (other, self, self, 1, ad_DAMARMOR);
	qc::ad_T_Damage (G->other, G->self, G->self, 1.0f, G->TRUE_);
	// if (self.state == ad_STATE_UP) ad_func_plat_go_down ();
	if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		qc::ad_func_plat_go_down (game::self ());
		// };
		return;
	}
	// else if (self.state == ad_STATE_DOWN) ad_func_plat_go_up ();
	if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_func_plat_go_up (game::self ());
	}
	// };
}

// ad/ad_func_plats.qc:213
void ad_func_plat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_plat);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.sounds == 0) self.sounds = 2;
	if (E (G->self)->sounds == 0.0f)
	{
		game::self ().set (&qfields::sounds, 2.0f);
	}
	// if (self.sounds == 1) {
	if (E (G->self)->sounds == 1.0f)
	{
		// self.noise = "plats/plat1.wav";
		game::self ().set (&qfields::noise, qstr::plats_plat1_wav);
		// self.noise1 = "plats/plat2.wav";
		game::self ().set (&qfields::noise1, qstr::plats_plat2_wav);
		// else if (self.sounds == 2) {
	}
	else if (E (G->self)->sounds == 2.0f)
	{
		// self.noise = "plats/medplat1.wav";
		game::self ().set (&qfields::noise, qstr::plats_medplat1_wav);
		// self.noise1 = "plats/medplat2.wav";
		game::self ().set (&qfields::noise1, qstr::plats_medplat2_wav);
		// else {
		// if (self.noise == "" || self.sounds == 4) self.noise = ad_SOUND_EMPTY;
	}
	else
	{
		if (QCPP_SEQ (E (G->self)->noise, qstr::empty) || E (G->self)->sounds == 4.0f)
		{
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.noise1 == "" || self.sounds == 4) self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ (E (G->self)->noise1, qstr::empty) || E (G->self)->sounds == 4.0f)
		{
			game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		// precache_sound (self.noise);
	}
	bi::precache_sound (E (G->self)->noise);
	// precache_sound (self.noise1);
	bi::precache_sound (E (G->self)->noise1);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	// self.ad_classtype = ad_CT_FUNCPLAT;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCPLAT);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	game::self ().set (&qfields::ad_classgroup, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	t1 = QF (QCPP_ADDRESS (G->self, fld::mdl, 524261));
	QCPP_STOREP (QI (t1), E (G->self)->model);
	// self.mangle = self.angles;
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (!self.t_length) self.t_length = 80;
	if (!QI (E (G->self)->t_length))
	{
		game::self ().set (&qfields::t_length, 80.0f);
	}
	// if (!self.t_width) self.t_width = 10;
	if (!QI (E (G->self)->t_width))
	{
		game::self ().set (&qfields::t_width, 10.0f);
	}
	// if (!self.speed) self.speed = 150;
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 150.0f);
	}
	// self.state = ad_STATE_BOTTOM; // Default state (lower)
	game::self ().set (&qfields::state, G->TRUE_);
	// self.solid = ad_SOLID_BSP;
	game::self ().set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	game::self ().set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin (self, self.origin);
	bi::setorigin (G->self, E (G->self)->origin);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
	// if (self.targetname != "" && self.ad_estate > 0) {
	t0 = QCPP_SNE (E (G->self)->targetname, qstr::empty);
	if (QI (t0))
	{
		t1 = E (G->self)->ad_estate > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.ad_estate == ad_ESTATE_OFF)
		if (E (G->self)->ad_estate == G->VR_ATT_DAGGER_)
		{
			// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
			game::self ().set (&qfields::spawnflags,
			                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		}
		// if (self.ad_estate == ad_ESTATE_DISABLE)
		if (E (G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.spawnflags = self.spawnflags | ad_PLAT_STARTDIS;
			game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)G->FL_MONSTER_));
		}
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		game::self ().set (&qfields::ad_estate, G->TRUE_);
		// if (self.spawnflags & ad_PLAT_STARTDIS && self.targetname == "") {
	}
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (G->self)->targetname, qstr::empty);
	}
	if (t0 && t1)
	{
		// dprint("\b[PLAT]\b Starting DISABLED with no targetname!\n");
		bi::dprint (qstr::starting_disabled_with_no_targetname_nl);
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 524332, QV (OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF && self.targetname == "") {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (G->self)->targetname, qstr::empty);
	}
	if (t0 && t1)
	{
		// dprint("\b[PLAT]\b Starting OFF with no targetname!\n");
		bi::dprint (qstr::starting_off_with_no_targetname_nl);
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 524352, QV (OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_nightmare (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_coop (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_PLAT_START_OPEN) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.origin_z = self.origin_z + self.height;
		t0 = E (G->self)->origin.z + E (G->self)->height;
		QSETF (G->self, fld::origin_z, 524375, t0);
		// self.mins_z = self.mins_z + self.height;
		t0 = E (G->self)->mins.z + E (G->self)->height;
		QSETF (G->self, fld::mins_z, 524380, t0);
		// self.maxs_z = self.maxs_z + self.height;
		t0 = E (G->self)->maxs.z + E (G->self)->height;
		QSETF (G->self, fld::maxs_z, 524385, t0);
	}
	// self.pos1 = self.pos2 = self.origin;
	v0 = E (G->self)->origin;
	game::self ().set (&qfields::pos2, v0);
	game::self ().set (&qfields::pos1, v0);
	// if (self.height) self.pos2_z = self.origin_z - fabs(self.height);
	if (E (G->self)->height != 0.0f)
	{
		t0 = E (G->self)->origin.z;
		t0 = t0 - qbi::fabs (E (G->self)->height);
		t1 = QF (QCPP_ADDRESS (G->self, fld::pos2_z, 524399));
		QCPP_STOREP (QI (t1), QI (t0));
		// else self.pos2_z = self.origin_z - self.size_z + 8;
	}
	else
	{
		t0 = (E (G->self)->origin.z - E (G->self)->size.z) + 8.0f;
		t1 = QF (QCPP_ADDRESS (G->self, fld::pos2_z, 524406));
		QCPP_STOREP (QI (t1), QI (t0));
		// ad_func_plat_trigger_spawn ();
	}
	qc::ad_func_plat_trigger_spawn (game::self ());
	// self.blocked = ad_func_plat_blocked;
	game::self ().set (&qfields::blocked, G->ad_func_plat_blocked);
	// if (self.targetname != "" && !(self.spawnflags & ad_PLAT_START_LOWER) )
	t0 = QCPP_SNE (E (G->self)->targetname, qstr::empty);
	if (QI (t0))
	{
		t1 = !(float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// self.state = ad_STATE_DISABLED;
		game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else setorigin (self, self.pos2); // Start in lower position
	}
	else
	{
		bi::setorigin (G->self, E (G->self)->pos2);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_plat_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_plat_on);
	// self.ad_estate_off = ad_func_plat_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_plat_off);
	// self.ad_estate_use = ad_func_plat_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_func_plat_use);
	// self.ad_estate_disable = ad_func_plat_disable;
	game::self ().set (&qfields::ad_estate_disable, G->ad_func_plat_disable);
	// if (self.spawnflags & ad_PLAT_STARTDIS) self.ad_estate_disable();
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_disable);
		// };
		return;
	}
	// else if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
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

// ad/ad_func_plats.qc:335
void ad_plat_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_plat_hit_bottom);
	// void() ad_plat_hit_bottom = { ad_func_plat_hit_bottom(); };
	qc::ad_func_plat_hit_bottom (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_plat_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_hit_bottom (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_go_down ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_go_down (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_hit_top (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_go_up ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_go_up (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_trigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_trigger_touch ();
	QCPP_DONEG ();
}
void ad_func_plat_trigger_spawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_trigger_spawn (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_use ();
	QCPP_DONEG ();
}
void ad_func_plat_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_disable (game::self ());
	QCPP_DONEG ();
}
void ad_func_plat_blocked ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat_blocked ();
	QCPP_DONEG ();
}
void ad_func_plat ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_plat ();
	QCPP_DONEG ();
}
void ad_plat_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::ad_plat_hit_bottom (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
