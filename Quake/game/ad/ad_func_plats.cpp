// ad_func_plats.cpp -- the game code of QuakeC's ad/ad_func_plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int owner = 95;
constexpr int touch = 42;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int sounds = 100;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_bsporigin = 3191;
constexpr int mdl = 496;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int speed = 470;
constexpr int oldorigin = 13;
constexpr int origin_z = 12;
constexpr int mins_z = 35;
constexpr int maxs_z = 38;
constexpr int pos2 = 533;
constexpr int pos1 = 530;
constexpr int pos2_z = 535;
constexpr int blocked = 45;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_disable = 3341;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func_plats.qc:45
void ad_func_plat_hit_bottom ()
{
	QCPP_ENTERF(11092, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 523945, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:53
void ad_func_plat_go_down ()
{
	QCPP_ENTERF(11093, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_DOWN;
	QSETF(G->self, fld::state, 523958, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_plat_hit_bottom);
	qc::ad_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->ad_func_plat_hit_bottom);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:62
void ad_func_plat_hit_top ()
{
	QCPP_ENTERF(11094, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_TOP;
	QSETF(G->self, fld::state, 523975, 0.0f);
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	// self.think = ad_func_plat_go_down;
	QSETI(G->self, fld::think, 523983, G->ad_func_plat_go_down);
	// self.nextthink = self.ltime + 3;
	QSETF(G->self, fld::nextthink, 523987, E(G->self)->ltime + 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:72
void ad_func_plat_go_up ()
{
	QCPP_ENTERF(11095, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 523994, G->VR_ATT_DAGGER_);
	// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos1, self.speed, ad_func_plat_hit_top);
	qc::ad_SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->ad_func_plat_hit_top);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:81
void ad_func_plat_trigger_touch ()
{
	QCPP_ENTERF(11096, 5);
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(E(G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.state == ad_STATE_DISABLED) return;
	if (E(E(G->self)->owner)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health <= 0) return;
	if (E(G->other)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self = self.owner;
	G->self = E(G->self)->owner;
	// if (self.state == ad_STATE_BOTTOM) ad_func_plat_go_up ();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_func_plat_go_up();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// self.nextthink = self.ltime + 1; // delay going down
		QSETF(G->self, fld::nextthink, 524037, E(G->self)->ltime + 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:96
void ad_func_plat_trigger_spawn ()
{
	QCPP_ENTERF(11097, 1);
	int ad_trigger;
	glm::vec3 ad_tmin, ad_tmax;
	// ad_trigger = spawn();
	ad_trigger = QBUILTINI(qb::spawn);
	// ad_trigger.owner = self;
	QSETI(ad_trigger, fld::owner, 524042, G->self);
	// ad_trigger.touch = ad_func_plat_trigger_touch;
	QSETI(ad_trigger, fld::touch, 524044, G->ad_func_plat_trigger_touch);
	// ad_trigger.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_trigger, fld::movetype, 524046, 0.0f);
	// ad_trigger.solid = ad_SOLID_TRIGGER;
	QSETF(ad_trigger, fld::solid, 524048, G->TRUE_);
	// ad_tmin = self.mins + '25 25 0';
	ad_tmin = E(G->self)->mins + glm::vec3(25.0f, 25.0f, 0.0f);
	// ad_tmax = self.maxs - '25 25 -8';
	ad_tmax = E(G->self)->maxs - glm::vec3(25.0f, 25.0f, -8.0f);
	// if (self.spawnflags & ad_PLAT_MIN_TRIGGER) ad_tmin_z = ad_tmin_z - (self.height + 8);
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		ad_tmin.z = ad_tmin.z - (E(G->self)->height + 8.0f);
		// else ad_tmin_z = ad_tmax_z - (self.pos1_z - self.pos2_z + 8);
	}
	else
	{
		ad_tmin.z = ad_tmax.z - ((E(G->self)->pos1.z - E(G->self)->pos2.z) + 8.0f);
		// if (self.spawnflags & ad_PLAT_LOW_TRIGGER) ad_tmax_z = ad_tmin_z + 8;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		ad_tmax.z = ad_tmin.z + 8.0f;
	}
	// if (self.size_x <= 50) {
	if (E(G->self)->size.x <= 50.0f)
	{
		// ad_tmin_x = (self.mins_x + self.maxs_x) / 2;
		ad_tmin.x = (E(G->self)->mins.x + E(G->self)->maxs.x) / 2.0f;
		// ad_tmax_x = ad_tmin_x + 1;
		ad_tmax.x = ad_tmin.x + 1.0f;
	}
	// if (self.size_y <= 50) {
	if (E(G->self)->size.y <= 50.0f)
	{
		// ad_tmin_y = (self.mins_y + self.maxs_y) / 2;
		ad_tmin.y = (E(G->self)->mins.y + E(G->self)->maxs.y) / 2.0f;
		// ad_tmax_y = ad_tmin_y + 1;
		ad_tmax.y = ad_tmin.y + 1.0f;
	}
	// setsize (ad_trigger, ad_tmin, ad_tmax);
	QBUILTIN(qb::setsize, ad_trigger, ad_tmin, ad_tmax);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:133
void ad_func_plat_use ()
{
	QCPP_ENTERF(11098, 4);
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
	// if (self.state == ad_STATE_DISABLED) ad_func_plat_go_down();
	if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_func_plat_go_down();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:145
void ad_func_plat_on ()
{
	QCPP_ENTERF(11099, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 524118, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 524120, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 524122, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 524124, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// if (self.state != ad_STATE_DISABLED) {
	if (E(G->self)->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// setorigin(self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// self.state = ad_STATE_BOTTOM;
		QSETF(G->self, fld::state, 524135, G->TRUE_);
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 524137, G->ad_SUB_Null);
	}
	// if (self.spawnflags & ad_PLAT_STARTDIS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_PLAT_STARTDIS);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
		QSETF(G->self, fld::spawnflags, 524147, t0);
		// if (self.state == ad_STATE_DISABLED) ad_func_plat_go_down();
		if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			qc::ad_func_plat_go_down();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:174
void ad_func_plat_off ()
{
	QCPP_ENTERF(11100, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 524158, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 524160, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 524162, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, E(G->self)->volume, G->TRUE_);
	// if (self.state != ad_STATE_DISABLED) {
	if (E(G->self)->state != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// setorigin(self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// self.state = ad_STATE_BOTTOM;
		QSETF(G->self, fld::state, 524179, G->TRUE_);
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 524181, G->ad_SUB_Null);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:196
void ad_func_plat_disable ()
{
	QCPP_ENTERF(11101, 3);
	// self.ad_estate = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate, 524184, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:203
void ad_func_plat_blocked ()
{
	QCPP_ENTERF(11102, 2);
	// VR_AD_ShaftBlocked(other);
	qc::VR_AD_ShaftBlocked(G->other);
	// ad_T_Damage (other, self, self, 1, ad_DAMARMOR);
	qc::ad_T_Damage(G->other, G->self, G->self, 1.0f, G->TRUE_);
	// if (self.state == ad_STATE_UP) ad_func_plat_go_down ();
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		qc::ad_func_plat_go_down();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_STATE_DOWN) ad_func_plat_go_up ();
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_func_plat_go_up();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:213
void ad_func_plat ()
{
	QCPP_ENTERF(11103, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.sounds == 0) self.sounds = 2;
	if (E(G->self)->sounds == 0.0f)
	{
		QSETF(G->self, fld::sounds, 524212, 2.0f);
	}
	// if (self.sounds == 1) {
	if (E(G->self)->sounds == 1.0f)
	{
		// self.noise = "plats/plat1.wav";
		QSETI(G->self, fld::noise, 524217, QSTR(56761, "plats/plat1.wav"));
		// self.noise1 = "plats/plat2.wav";
		QSETI(G->self, fld::noise1, 524219, QSTR(56762, "plats/plat2.wav"));
		// else if (self.sounds == 2) {
	}
	else if (E(G->self)->sounds == 2.0f)
	{
		// self.noise = "plats/medplat1.wav";
		QSETI(G->self, fld::noise, 524225, QSTR(56763, "plats/medplat1.wav"));
		// self.noise1 = "plats/medplat2.wav";
		QSETI(G->self, fld::noise1, 524227, QSTR(56764, "plats/medplat2.wav"));
		// else {
		// if (self.noise == "" || self.sounds == 4) self.noise = ad_SOUND_EMPTY;
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")) || E(G->self)->sounds == 4.0f)
		{
			QSETI(G->self, fld::noise, 524237, G->ad_SOUND_EMPTY);
		}
		// if (self.noise1 == "" || self.sounds == 4) self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")) || E(G->self)->sounds == 4.0f)
		{
			QSETI(G->self, fld::noise1, 524246, G->ad_SOUND_EMPTY);
		}
		// precache_sound (self.noise);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCPLAT;
	QSETF(G->self, fld::ad_classtype, 524254, G->ad_CT_FUNCPLAT);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	QSETF(G->self, fld::ad_classgroup, 524256, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 524258, G->TRUE_);
	// self.mdl = self.model;
	t1 = QF(QCPP_ADDRESS(G->self, fld::mdl, 524261));
	QCPP_STOREP(QI(t1), E(G->self)->model);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 524264, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 524266, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (!self.t_length) self.t_length = 80;
	if (!QI(E(G->self)->t_length))
	{
		QSETF(G->self, fld::t_length, 524270, 80.0f);
	}
	// if (!self.t_width) self.t_width = 10;
	if (!QI(E(G->self)->t_width))
	{
		QSETF(G->self, fld::t_width, 524274, 10.0f);
	}
	// if (!self.speed) self.speed = 150;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 524278, 150.0f);
	}
	// self.state = ad_STATE_BOTTOM; // Default state (lower)
	QSETF(G->self, fld::state, 524280, G->TRUE_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 524282, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 524284, G->AID_PLASMA_);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// if (self.targetname != "" && self.ad_estate > 0) {
	t0 = QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = E(G->self)->ad_estate > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.ad_estate == ad_ESTATE_OFF)
		if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
		{
			// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
			QSETF(G->self, fld::spawnflags, 524308, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		}
		// if (self.ad_estate == ad_ESTATE_DISABLE)
		if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.spawnflags = self.spawnflags | ad_PLAT_STARTDIS;
			QSETF(G->self, fld::spawnflags, 524315, (float)((int)E(G->self)->spawnflags | (int)G->FL_MONSTER_));
		}
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		QSETF(G->self, fld::ad_estate, 524318, G->TRUE_);
		// if (self.spawnflags & ad_PLAT_STARTDIS && self.targetname == "") {
	}
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->targetname, QSTR(53425, ""));
	}
	if (t0 && t1)
	{
		// dprint("\b[PLAT]\b Starting DISABLED with no targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68422, "...... Starting DISABLED with no targetname!\n"));
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 524332, QV(OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF && self.targetname == "") {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->targetname, QSTR(53425, ""));
	}
	if (t0 && t1)
	{
		// dprint("\b[PLAT]\b Starting OFF with no targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68423, "...... Starting OFF with no targetname!\n"));
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 524352, QV(OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_PLAT_START_OPEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.origin_z = self.origin_z + self.height;
		t0 = E(G->self)->origin.z + E(G->self)->height;
		QSETF(G->self, fld::origin_z, 524375, t0);
		// self.mins_z = self.mins_z + self.height;
		t0 = E(G->self)->mins.z + E(G->self)->height;
		QSETF(G->self, fld::mins_z, 524380, t0);
		// self.maxs_z = self.maxs_z + self.height;
		t0 = E(G->self)->maxs.z + E(G->self)->height;
		QSETF(G->self, fld::maxs_z, 524385, t0);
	}
	// self.pos1 = self.pos2 = self.origin;
	v0 = E(G->self)->origin;
	QSETV3(G->self, fld::pos2, 524388, v0);
	QSETV3(G->self, fld::pos1, 524390, v0);
	// if (self.height) self.pos2_z = self.origin_z - fabs(self.height);
	if (E(G->self)->height != 0.0f)
	{
		t0 = E(G->self)->origin.z;
		t0 = t0 - qbi::fabs(E(G->self)->height);
		t1 = QF(QCPP_ADDRESS(G->self, fld::pos2_z, 524399));
		QCPP_STOREP(QI(t1), QI(t0));
		// else self.pos2_z = self.origin_z - self.size_z + 8;
	}
	else
	{
		t0 = (E(G->self)->origin.z - E(G->self)->size.z) + 8.0f;
		t1 = QF(QCPP_ADDRESS(G->self, fld::pos2_z, 524406));
		QCPP_STOREP(QI(t1), QI(t0));
		// ad_func_plat_trigger_spawn ();
	}
	qc::ad_func_plat_trigger_spawn();
	// self.blocked = ad_func_plat_blocked;
	QSETI(G->self, fld::blocked, 524409, G->ad_func_plat_blocked);
	// if (self.targetname != "" && !(self.spawnflags & ad_PLAT_START_LOWER) )
	t0 = QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// self.state = ad_STATE_DISABLED;
		QSETF(G->self, fld::state, 524419, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else setorigin (self, self.pos2); // Start in lower position
	}
	else
	{
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 524428, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_plat_on;
	QSETI(G->self, fld::ad_estate_on, 524430, G->ad_func_plat_on);
	// self.ad_estate_off = ad_func_plat_off;
	QSETI(G->self, fld::ad_estate_off, 524432, G->ad_func_plat_off);
	// self.ad_estate_use = ad_func_plat_use;
	QSETI(G->self, fld::ad_estate_use, 524434, G->ad_func_plat_use);
	// self.ad_estate_disable = ad_func_plat_disable;
	QSETI(G->self, fld::ad_estate_disable, 524436, G->ad_func_plat_disable);
	// if (self.spawnflags & ad_PLAT_STARTDIS) self.ad_estate_disable();
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_disable);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_plats.qc:335
void ad_plat_hit_bottom ()
{
	QCPP_ENTERF(11104, 1);
	// void() ad_plat_hit_bottom = { ad_func_plat_hit_bottom(); };
	QCPP_CALL(524455, 0, qct::ad_func_plat_hit_bottom);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_plat_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_hit_bottom ();
	QCPP_DONEG();
}
void ad_func_plat_go_down ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_go_down ();
	QCPP_DONEG();
}
void ad_func_plat_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_hit_top ();
	QCPP_DONEG();
}
void ad_func_plat_go_up ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_go_up ();
	QCPP_DONEG();
}
void ad_func_plat_trigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_trigger_touch ();
	QCPP_DONEG();
}
void ad_func_plat_trigger_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_trigger_spawn ();
	QCPP_DONEG();
}
void ad_func_plat_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_use ();
	QCPP_DONEG();
}
void ad_func_plat_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_on ();
	QCPP_DONEG();
}
void ad_func_plat_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_off ();
	QCPP_DONEG();
}
void ad_func_plat_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_disable ();
	QCPP_DONEG();
}
void ad_func_plat_blocked ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat_blocked ();
	QCPP_DONEG();
}
void ad_func_plat ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_plat ();
	QCPP_DONEG();
}
void ad_plat_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::ad_plat_hit_bottom ();
	QCPP_DONEG();
}
} // namespace qct
