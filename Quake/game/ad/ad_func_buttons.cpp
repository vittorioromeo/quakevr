// ad_func_buttons.cpp -- the game code of QuakeC's ad/ad_func_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int dest2 = 508;
constexpr int movedir = 96;
constexpr int pos2 = 533;
constexpr int ad_estate = 3338;
constexpr int frame = 30;
constexpr int state = 529;
constexpr int takedamage = 59;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int targetname = 91;
constexpr int ad_movetarget = 3064;
constexpr int dest1 = 505;
constexpr int enemy = 75;
constexpr int health = 48;
constexpr int spawnflags = 89;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int ad_th_die = 3029;
constexpr int noise = 101;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_bsporigin = 3191;
constexpr int mdl = 496;
constexpr int angles_y = 20;
constexpr int speed = 470;
constexpr int yaw_speed = 86;
constexpr int wait = 511;
constexpr int lip = 528;
constexpr int pos1 = 530;
constexpr int oldorigin = 13;
constexpr int max_health = 79;
constexpr int touch = 42;
constexpr int blocked = 45;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_disable = 3341;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int setsize = 5;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func_buttons.qc:47
void ad_func_button_angletarget ()
{
	QCPP_ENTERF(11063, 3);
	glm::vec3 v0;
	// ad_TargetMovedir(self, ad_TRUE);
	qc::ad_TargetMovedir(G->self, G->TRUE_);
	// self.dest2 = self.oldorigin;
	QSETV3(G->self, fld::dest2, 522506, E(G->self)->oldorigin);
	// if (self.height) {
	if (E(G->self)->height != 0.0f)
	{
		// self.dest2 = self.dest2 - (self.size*0.5);
		QSETV3(G->self, fld::dest2, 522515, E(G->self)->dest2 - (E(G->self)->size * 0.5f));
		// self.movedir = normalize(self.dest1 - self.dest2);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->dest1 - E(G->self)->dest2));
		QSETV3(G->self, fld::movedir, 522521, QV(OFS_RETURN));
		// self.pos2 = self.pos1 + (self.movedir * self.height);
		v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(G->self)->height);
		QSETV3(G->self, fld::pos2, 522528, v0);
		// };
		QCPP_LEAVE(); return;
	}
	// self.pos2 = self.pos1 + (self.dest1 - self.dest2) + (self.size*0.5);
	v0 = E(G->self)->pos1 + (E(G->self)->dest1 - E(G->self)->dest2);
	QSETV3(G->self, fld::pos2, 522539, v0 + (E(G->self)->size * 0.5f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:74
void ad_func_button_final_setup ()
{
	QCPP_ENTERF(11064, 3);
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
	{
		// ad_func_door_angletarget();
		qc::ad_func_door_angletarget();
	}
	// if (self.spawnflags & ad_BUTTON_STARTDIS) self.ad_estate_disable();
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_disable);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_estate & ad_ESTATE_LOWER) {
	if ((float)((int)E(G->self)->ad_estate & (int)G->AID_PLASMA_) != 0.0f)
	{
		// if (self.ad_estate == 1) self.ad_estate_on();
		if (E(G->self)->ad_estate == 1.0f)
		{
			QCALLD(E(G->self)->ad_estate_on);
			// else if (self.ad_estate == 2) {
			goto s522586;
		}
		if (E(G->self)->ad_estate == 2.0f)
		{
			// self.ad_estate = ad_ESTATE_ON;
			QSETF(G->self, fld::ad_estate, 522566, G->TRUE_);
			// self.ad_estate_off();
			QCALLD(E(G->self)->ad_estate_off);
			// else if (self.ad_estate == 4) self.ad_estate_disable();
			goto s522586;
		}
		if (!(E(G->self)->ad_estate == 4.0f)) goto s522586;
		QCALLD(E(G->self)->ad_estate_disable);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
s522586:
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:105
void ad_func_button_done ()
{
	QCPP_ENTERF(11065, 7);
	// self.frame = 0;     // use normal textures
	QSETF(G->self, fld::frame, 522587, 0.0f);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 522589, G->TRUE_);
	// if (self.health) self.takedamage = ad_DAMAGE_YES;
	if (E(G->self)->health != 0.0f)
	{
		QSETF(G->self, fld::takedamage, 522594, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:115
void ad_func_button_return ()
{
	QCPP_ENTERF(11066, 6);
	// self.state = ad_STATE_DOWN;
	QSETF(G->self, fld::state, 522597, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise1) sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	if (E(G->self)->noise1)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	}
	// ad_SUB_CalcMove (self.pos1, self.yaw_speed, ad_func_button_done);
	qc::ad_SUB_CalcMove(E(G->self)->pos1, E(G->self)->yaw_speed, G->ad_func_button_done);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:129
void ad_func_button_wait ()
{
	QCPP_ENTERF(11067, 6);
	int t0;
	// self.state = ad_STATE_TOP;
	QSETF(G->self, fld::state, 522617, 0.0f);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 522627, QF(t0));
	// self.think = ad_func_button_return;
	QSETI(G->self, fld::think, 522629, G->ad_func_button_return);
	// ad_activator = self.enemy;
	G->ad_activator = E(G->self)->enemy;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// self.frame = 1;   // use alternate textures
	QSETF(G->self, fld::frame, 522633, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:144
void ad_func_button_fire ()
{
	QCPP_ENTERF(11068, 4);
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_UP || self.state == ad_STATE_TOP) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_ || E(G->self)->state == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
	{
		// self.ad_movetarget = find(world, targetname, self.ad_angletarget);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_angletarget));
		QSETI(G->self, fld::ad_movetarget, 522656, I(OFS_RETURN));
		// self.dest1 = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::dest1, 522660, QV(OFS_RETURN));
		// if (self.ad_movetarget.ad_bsporigin) self.dest2 = ad_bmodel_origin(self.ad_movetarget);
		if (E(E(G->self)->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_movetarget))));
			QSETV3(G->self, fld::dest2, 522668, QV(OFS_RETURN));
			// else self.dest2 = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E(E(G->self)->ad_movetarget)->origin;
			QSETV3(G->self, fld::dest2, 522673, v0);
			// self.pos2 = self.pos1 + (self.dest2 - self.dest1) + (self.size*0.5);
		}
		v0 = E(G->self)->pos1 + (E(G->self)->dest2 - E(G->self)->dest1);
		QSETV3(G->self, fld::pos2, 522683, v0 + (E(G->self)->size * 0.5f));
	}
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 522685, G->VR_ATT_DAGGER_);
	// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_button_wait);
	qc::ad_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->ad_func_button_wait);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:168
void ad_func_button_use ()
{
	QCPP_ENTERF(11069, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 522710, G->other);
	// ad_func_button_fire();
	qc::ad_func_button_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:184
void ad_func_button_touch ()
{
	QCPP_ENTERF(11070, 3);
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 522718, G->other);
	// ad_func_button_fire();
	qc::ad_func_button_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:194
void ad_func_button_killed ()
{
	QCPP_ENTERF(11071, 8);
	// self.enemy = ad_damage_attacker;
	QSETI(G->self, fld::enemy, 522722, G->ad_damage_attacker);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 522725, E(G->self)->max_health);
	// self.takedamage = ad_DAMAGE_NO; // wil be reset upon return
	QSETF(G->self, fld::takedamage, 522727, 0.0f);
	// ad_func_button_fire();
	qc::ad_func_button_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:204
void ad_func_button_blocked ()
{
	QCPP_ENTERF(11072, 1);
	// void() ad_func_button_blocked = { };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:208
void ad_func_button_on ()
{
	QCPP_ENTERF(11073, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 522740, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 522742, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 522744, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 522746, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setorigin(self, self.pos1);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 522754, G->TRUE_);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 522756, G->ad_SUB_Null);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 522758, 0.0f);
	// if (self.max_health) {
	if (E(G->self)->max_health != 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 522764, E(G->self)->max_health);
		// self.ad_th_die = ad_func_button_killed;
		QSETI(G->self, fld::ad_th_die, 522766, G->ad_func_button_killed);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 522768, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:236
void ad_func_button_off ()
{
	QCPP_ENTERF(11074, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 522775, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 522777, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 522779, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, E(G->self)->volume, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 522790, 0.0f);
	// setorigin(self, self.pos1);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 522795, G->TRUE_);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 522797, G->ad_SUB_Null);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 522799, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:256
void ad_func_button_disable ()
{
	QCPP_ENTERF(11075, 10);
	// self.ad_estate = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate, 522802, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 522804, 0.0f);
	// self.frame = 1;
	QSETF(G->self, fld::frame, 522806, 1.0f);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_button_wait);
	qc::ad_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->ad_func_button_wait);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_buttons.qc:267
void ad_func_button ()
{
	QCPP_ENTERF(11076, 1);
	float t0;
	int t1;
	glm::vec3 v0, v1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 522820, G->ad_SOUND_EMPTY);
	}
	// if (self.sounds == 0) self.noise = "buttons/airbut1.wav";
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 0:
		QSETI(G->self, fld::noise, 522825, QSTR(56434, "buttons/airbut1.wav"));
		// else if (self.sounds == 1) self.noise = "buttons/switch21.wav";
		break;
	case 1:
		QSETI(G->self, fld::noise, 522831, QSTR(56435, "buttons/switch21.wav"));
		// else if (self.sounds == 2) self.noise = "buttons/switch02.wav";
		break;
	case 2:
		QSETI(G->self, fld::noise, 522837, QSTR(56436, "buttons/switch02.wav"));
		// else if (self.sounds == 3) self.noise = "buttons/switch04.wav";
		break;
	case 3:
		QSETI(G->self, fld::noise, 522843, QSTR(56437, "buttons/switch04.wav"));
		// else if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
		break;
	case 4:
		QSETI(G->self, fld::noise, 522849, G->ad_SOUND_EMPTY);
		break;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (self.noise1 != "") precache_sound (self.noise1);
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCBUTTON;
	QSETF(G->self, fld::ad_classtype, 522860, G->ad_CT_FUNCBUTTON);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	QSETF(G->self, fld::ad_classgroup, 522862, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 522864, G->TRUE_);
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 522867, E(G->self)->model);
	// if (self.angles_y == 0) self.angles_y = 360;
	if (E(G->self)->angles.y == 0.0f)
	{
		QSETF(G->self, fld::angles_y, 522872, 360.0f);
	}
	// ad_SetMovedir (); // Setup move direction base on angles
	qc::ad_SetMovedir();
	// if (!self.speed) self.speed = 40;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 522877, 40.0f);
	}
	// if (!self.yaw_speed) self.yaw_speed = self.speed;
	if (!QI(E(G->self)->yaw_speed))
	{
		QSETF(G->self, fld::yaw_speed, 522882, E(G->self)->speed);
	}
	// if (!self.wait) self.wait = 1;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 522886, 1.0f);
	}
	// if (!self.lip) self.lip = 4;
	if (!QI(E(G->self)->lip))
	{
		QSETF(G->self, fld::lip, 522890, 4.0f);
	}
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 522892, G->TRUE_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 522894, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 522896, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 522909, E(G->self)->origin);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 522913, QV(OFS_RETURN));
	// if (ad_check_nightmare() == ad_TRUE) { ad_entity_hide(self); return; }
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) { ad_entity_hide(self); return; }
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.height > 0) self.pos2 = self.pos1 + (self.movedir*self.height);
	if (E(G->self)->height > 0.0f)
	{
		v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(G->self)->height);
		QSETV3(G->self, fld::pos2, 522935, v0);
		// else {
		// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	}
	else
	{
		v0 = E(G->self)->pos1;
		v1 = E(G->self)->movedir;
		v0 = v0 + (v1 * (qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size)) - E(G->self)->lip));
		QSETV3(G->self, fld::pos2, 522948, v0);
		// if (self.spawnflags & ad_BUTTON_STARTDIS && self.targetname == "") {
	}
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// dprint("\b[BUTTON]\b Starting DISABLED with no targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68417, "........ Starting DISABLED with no targetname!\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF && self.targetname == "") {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// dprint("\b[BUTTON]\b Starting OFF with no targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68418, "........ Starting OFF with no targetname!\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.health) {
	if (E(G->self)->health != 0.0f)
	{
		// self.max_health = self.health;
		QSETF(G->self, fld::max_health, 522986, E(G->self)->health);
		// self.ad_th_die = ad_func_button_killed;
		QSETI(G->self, fld::ad_th_die, 522988, G->ad_func_button_killed);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 522990, G->TRUE_);
		// else { self.touch = ad_func_button_touch; VR_AD_ButtonSpawned(); }
	}
	else
	{
		QSETI(G->self, fld::touch, 522993, G->ad_func_button_touch);
		qc::VR_AD_ButtonSpawned();
		// self.blocked = ad_func_button_blocked;
	}
	QSETI(G->self, fld::blocked, 522996, G->ad_func_button_blocked);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 523001, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_button_on;
	QSETI(G->self, fld::ad_estate_on, 523003, G->ad_func_button_on);
	// self.ad_estate_off = ad_func_button_off;
	QSETI(G->self, fld::ad_estate_off, 523005, G->ad_func_button_off);
	// self.ad_estate_use = ad_func_button_use;
	QSETI(G->self, fld::ad_estate_use, 523007, G->ad_func_button_use);
	// self.ad_estate_disable = ad_func_button_disable;
	QSETI(G->self, fld::ad_estate_disable, 523009, G->ad_func_button_disable);
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
	{
		// self.think = ad_func_button_final_setup;
		QSETI(G->self, fld::think, 523014, G->ad_func_button_final_setup);
		// self.nextthink = self.ltime + 0.1;
		QSETF(G->self, fld::nextthink, 523018, E(G->self)->ltime + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_func_button_final_setup();
	qc::ad_func_button_final_setup();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_button_angletarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_angletarget ();
	QCPP_DONEG();
}
void ad_func_button_final_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_final_setup ();
	QCPP_DONEG();
}
void ad_func_button_done ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_done ();
	QCPP_DONEG();
}
void ad_func_button_return ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_return ();
	QCPP_DONEG();
}
void ad_func_button_wait ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_wait ();
	QCPP_DONEG();
}
void ad_func_button_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_fire ();
	QCPP_DONEG();
}
void ad_func_button_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_use ();
	QCPP_DONEG();
}
void ad_func_button_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_touch ();
	QCPP_DONEG();
}
void ad_func_button_killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_killed ();
	QCPP_DONEG();
}
void ad_func_button_blocked ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_blocked ();
	QCPP_DONEG();
}
void ad_func_button_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_on ();
	QCPP_DONEG();
}
void ad_func_button_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_off ();
	QCPP_DONEG();
}
void ad_func_button_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button_disable ();
	QCPP_DONEG();
}
void ad_func_button ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_button ();
	QCPP_DONEG();
}
} // namespace qct
