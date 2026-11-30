// ad_func.cpp -- the game code of QuakeC's ad/ad_func.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int ad_waitmin2 = 3087;
constexpr int ad_waitmin3 = 3088;
constexpr int alpha = 662;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int wait = 511;
constexpr int ltime = 7;
constexpr int waitmin = 537;
constexpr int lip = 528;
constexpr int delay = 512;
constexpr int ad_alphastart = 3552;
constexpr int ad_alphadiff = 3553;
constexpr int frame = 30;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int ad_classtype = 3226;
constexpr int ad_bsporigin = 3191;
constexpr int angles = 19;
constexpr int mdl = 496;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_aframe = 3345;
constexpr int ad_attack_finished = 3034;
constexpr int model = 29;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int cnt = 519;
constexpr int color = 2744;
constexpr int count = 527;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int dmg = 518;
constexpr int height = 536;
constexpr int touch = 42;
constexpr int vr_monster_avoid = 715;
constexpr int ad_customkey = 3190;
constexpr int message = 99;
constexpr int ad_message2 = 3217;
constexpr int ad_sound_emitter = 3262;
constexpr int origin = 10;
constexpr int ad_part_active = 3711;
constexpr int ad_part_vol = 3765;
constexpr int ad_part_vel = 3758;
constexpr int ad_part_emitter = 3704;
constexpr int targetname = 91;
constexpr int enemy = 75;
constexpr int ad_randomized = 3690;
constexpr int lefty = 471;
constexpr int ad_pausetime = 3063;
constexpr int health = 48;
constexpr int noise3 = 104;
constexpr int speed = 470;
constexpr int ad_touch2 = 3225;
constexpr int ad_th_wakeup = 3389;
constexpr int style = 461;
constexpr int ad_estate_disable = 3341;
constexpr int max_health = 79;
constexpr int ad_th_die = 3029;
constexpr int takedamage = 59;
constexpr int ad_attack_timer = 3424;
constexpr int distance = 539;
constexpr int t_length = 500;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int modelindex = 0;
constexpr int movedir = 96;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int makestatic = 47;
constexpr int find = 17;
constexpr int particle = 42;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int cvar_set = 49;
constexpr int cvar = 38;
constexpr int setsize = 5;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func.qc:43
void ad_func_bmodelfade_think ()
{
	QCPP_ENTERF(10975, 14);
	float t0;
	// self.ad_waitmin2 = time - self.ltime;
	QSETF(G->self, fld::ad_waitmin2, 518239, G->time - E(G->self)->ltime);
	// self.ad_waitmin3 = (self.waitmin - self.ad_waitmin2)/self.waitmin;
	t0 = E(G->self)->waitmin - E(G->self)->ad_waitmin2;
	t0 = t0 / E(G->self)->waitmin;
	QSETF(G->self, fld::ad_waitmin3, 518246, t0);
	// if (self.lip == ad_FUNC_FADEUP) self.ad_waitmin3 = (1 - self.ad_waitmin3) + 0.01;
	if (E(G->self)->lip == G->TRUE_)
	{
		QSETF(G->self, fld::ad_waitmin3, 518254, (1.0f - E(G->self)->ad_waitmin3) + 0.00999999978f);
	}
	// if (self.ad_alphadiff < 1) {
	if (E(G->self)->ad_alphadiff < 1.0f)
	{
		// if (self.lip == ad_FUNC_FADEDN) self.alpha = self.ad_waitmin3 * self.ad_alphadiff;
		if (E(G->self)->lip == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			t0 = E(G->self)->ad_waitmin3 * E(G->self)->ad_alphadiff;
			QSETF(G->self, fld::alpha, 518265, t0);
			// else self.alpha = self.ad_alphastart + (self.ad_waitmin3 * self.ad_alphadiff);
		}
		else
		{
			t0 = E(G->self)->ad_alphastart + (E(G->self)->ad_waitmin3 * E(G->self)->ad_alphadiff);
			QSETF(G->self, fld::alpha, 518273, t0);
			// else self.alpha = self.ad_waitmin3;
		}
	}
	else
	{
		QSETF(G->self, fld::alpha, 518277, E(G->self)->ad_waitmin3);
		// if (self.alpha > ad_FUNC_FADEFULL) {
	}
	if (E(G->self)->alpha > G->TRUE_)
	{
		// self.alpha = ad_FUNC_FADEFULL;
		QSETF(G->self, fld::alpha, 518282, G->TRUE_);
		// if (self.ad_classtype == ad_CT_FUNCWALL) {
		if (!(E(G->self)->ad_classtype == G->ad_CT_FUNCWALL)) goto s518306;
		// self.movetype = ad_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 518287, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		QSETF(G->self, fld::solid, 518289, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.alpha < ad_FUNC_FADEZERO) ad_entity_hide(self);
	if (E(G->self)->alpha < G->ad_FADEMODEL_TIME)
	{
		qc::ad_entity_hide(G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_func_bmodelfade_think;
	QSETI(G->self, fld::think, 518301, G->ad_func_bmodelfade_think);
	// self.nextthink = time + ad_FADEMODEL_TIME;
	QSETF(G->self, fld::nextthink, 518304, G->time + G->ad_FADEMODEL_TIME);
	// };
s518306:
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:81
void ad_func_bmodelfade_use ()
{
	QCPP_ENTERF(10976, 4);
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
	// if (self.wait < 0) return;
	if (E(G->self)->wait < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.wait = -1;
	QSETF(G->self, fld::wait, 518323, -1.0f);
	// if (self.ad_classtype == ad_CT_FUNCWALL) {
	if (E(G->self)->ad_classtype == G->ad_CT_FUNCWALL)
	{
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 518328, 0.0f);
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 518330, 0.0f);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	}
	// self.alpha = self.ad_alphastart;
	QSETF(G->self, fld::alpha, 518336, E(G->self)->ad_alphastart);
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.think = ad_func_bmodelfade_think;
		QSETI(G->self, fld::think, 518341, G->ad_func_bmodelfade_think);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 518345, G->time + E(G->self)->delay);
		// self.ltime = self.nextthink;
		QSETF(G->self, fld::ltime, 518348, E(G->self)->nextthink);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 518351, G->time);
	// ad_func_bmodelfade_think();
	qc::ad_func_bmodelfade_think();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:116
float ad_func_bmodelfade_setup ()
{
	QCPP_ENTERF(10977, 3);
	// if (self.ad_alphastart > 0) {
	if (E(G->self)->ad_alphastart > 0.0f)
	{
		// if (self.waitmin <= 0) self.waitmin = 1;
		if (E(G->self)->waitmin <= 0.0f)
		{
			QSETF(G->self, fld::waitmin, 518361, 1.0f);
		}
		// if (self.lip >= 0) self.lip = ad_FUNC_FADEUP;
		if (E(G->self)->lip >= 0.0f)
		{
			QSETF(G->self, fld::lip, 518366, G->TRUE_);
			// else self.lip = ad_FUNC_FADEDN;
		}
		else
		{
			QSETF(G->self, fld::lip, 518369, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// if (self.delay <= 0) self.delay = 0;
		}
		if (E(G->self)->delay <= 0.0f)
		{
			QSETF(G->self, fld::delay, 518374, 0.0f);
		}
		// self.wait = 0;
		QSETF(G->self, fld::wait, 518376, 0.0f);
		// if (self.ad_alphastart < ad_FUNC_FADEZERO) self.ad_alphastart = ad_FUNC_FADEZERO;
		if (E(G->self)->ad_alphastart < G->ad_FADEMODEL_TIME)
		{
			QSETF(G->self, fld::ad_alphastart, 518381, G->ad_FADEMODEL_TIME);
		}
		// if (self.ad_alphastart > ad_FUNC_FADEFULL) self.ad_alphastart = ad_FUNC_FADEFULL;
		if (E(G->self)->ad_alphastart > G->TRUE_)
		{
			QSETF(G->self, fld::ad_alphastart, 518386, G->TRUE_);
		}
		// self.alpha = self.ad_alphastart;
		QSETF(G->self, fld::alpha, 518389, E(G->self)->ad_alphastart);
		// if (self.lip == ad_FUNC_FADEUP) self.ad_alphadiff = 1 - self.ad_alphastart;
		if (E(G->self)->lip == G->TRUE_)
		{
			QSETF(G->self, fld::ad_alphadiff, 518396, 1.0f - E(G->self)->ad_alphastart);
			// else self.ad_alphadiff = self.ad_alphastart;
		}
		else
		{
			QSETF(G->self, fld::ad_alphadiff, 518400, E(G->self)->ad_alphastart);
			// if (self.ad_alphadiff < 0.1) {
		}
		if (E(G->self)->ad_alphadiff < 0.100000001f)
		{
			// dprint("\b[BMODEL_FADE]\b Fade diff (<0.1) too small!\n");
			QBUILTIN(qb::dprint, QSTR(68374, "............. Fade diff (<0.1) too small!\n"));
			// self.ad_alphastart = 0;
			QSETF(G->self, fld::ad_alphastart, 518407, 0.0f);
			// return ad_FALSE;
			return QRET(0.0f);
		}
		// else return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_func.qc:177
void ad_func_wall_use ()
{
	QCPP_ENTERF(10978, 4);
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
	// self.frame = 1 - self.frame;
	QSETF(G->self, fld::frame, 518426, 1.0f - E(G->self)->frame);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:190
void ad_func_wall_on ()
{
	QCPP_ENTERF(10979, 7);
	float t0, t1;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 518433));
	QCPP_STOREP(QI(t1), QI(t0));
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
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 518443, G->TRUE_);
	// if (self.ad_alphastart > 0 && self.ad_alphastart < 1) {
	if (E(G->self)->ad_alphastart > 0.0f && E(G->self)->ad_alphastart < 1.0f)
	{
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 518452, 0.0f);
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 518454, 0.0f);
		// else {
		// self.movetype = ad_MOVETYPE_PUSH;
	}
	else
	{
		QSETF(G->self, fld::movetype, 518457, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		QSETF(G->self, fld::solid, 518459, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// ad_switch_shadow_on();
	qc::ad_switch_shadow_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:219
void ad_func_wall_off ()
{
	QCPP_ENTERF(10980, 9);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 518466, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 518468, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 518470, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// ad_switch_shadow_off();
	qc::ad_switch_shadow_off();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:229
void ad_func_wall_aframe ()
{
	QCPP_ENTERF(10981, 1);
	// void() ad_func_wall_aframe = { };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:233
void ad_func_wall ()
{
	QCPP_ENTERF(10982, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_FUNCWALL;
	QSETF(G->self, fld::ad_classtype, 518482, G->ad_CT_FUNCWALL);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 518484, G->TRUE_);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 518486, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 518489, E(G->self)->model);
	// if (self.spawnflags & ad_FUNC_AFRAME) self.frame = 1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::frame, 518495, 1.0f);
	}
	// if (self.spawnflags & ad_FUNC_MODCHECK) { remove(self); return; }
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_SPNSTATIC) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 518508, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		QSETF(G->self, fld::solid, 518510, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 518521, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_wall_on;
	QSETI(G->self, fld::ad_estate_on, 518523, G->ad_func_wall_on);
	// self.ad_estate_off = ad_func_wall_off;
	QSETI(G->self, fld::ad_estate_off, 518525, G->ad_func_wall_off);
	// if (ad_func_bmodelfade_setup()) self.ad_estate_use = ad_func_bmodelfade_use;
	t0 = qc::ad_func_bmodelfade_setup() != 0.0f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_estate_use, 518530, G->ad_func_bmodelfade_use);
		// else self.ad_estate_use = ad_func_wall_use;
	}
	else
	{
		QSETI(G->self, fld::ad_estate_use, 518533, G->ad_func_wall_use);
		// self.ad_estate_aframe = ad_func_wall_aframe;
	}
	QSETI(G->self, fld::ad_estate_aframe, 518535, G->ad_func_wall_aframe);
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
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:287
void ad_func_illusionary_on ()
{
	QCPP_ENTERF(10983, 7);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 518551, t0);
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
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 518561, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 518563, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 518565, 0.0f);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// ad_switch_shadow_on();
	qc::ad_switch_shadow_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:305
void ad_func_illusionary_aframe ()
{
	QCPP_ENTERF(10984, 1);
	// void() ad_func_illusionary_aframe = { };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:309
void ad_func_illusionary ()
{
	QCPP_ENTERF(10985, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_FUNCILLUSIONARY;
	QSETF(G->self, fld::ad_classtype, 518577, G->ad_CT_FUNCILLUSIONARY);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 518579, G->TRUE_);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 518581, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 518584, E(G->self)->model);
	// if (self.spawnflags & ad_FUNC_AFRAME) self.frame = 1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::frame, 518590, 1.0f);
	}
	// if (self.spawnflags & ad_ENT_SPNSTATIC) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 518596, 0.0f);
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 518598, 0.0f);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 518609, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_illusionary_on;
	QSETI(G->self, fld::ad_estate_on, 518611, G->ad_func_illusionary_on);
	// self.ad_estate_off = ad_func_wall_off;
	QSETI(G->self, fld::ad_estate_off, 518613, G->ad_func_wall_off);
	// self.ad_estate_aframe = ad_func_illusionary_aframe;
	QSETI(G->self, fld::ad_estate_aframe, 518615, G->ad_func_illusionary_aframe);
	// if (ad_func_bmodelfade_setup()) self.ad_estate_use = ad_func_bmodelfade_use;
	t0 = qc::ad_func_bmodelfade_setup() != 0.0f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_estate_use, 518620, G->ad_func_bmodelfade_use);
		// else self.ad_estate_use = ad_func_wall_use;
	}
	else
	{
		QSETI(G->self, fld::ad_estate_use, 518623, G->ad_func_wall_use);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	}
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

// ad/ad_func.qc:365
void ad_func_togglewall_touch ()
{
	QCPP_ENTERF(10986, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if ((other.flags & ad_FL_MONSTER) && self.dmg > 0)
	t0 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->dmg > 0.0f;
	}
	if (t0 && t1)
	{
		// vr_twall_monhits = vr_twall_monhits + 1;
		G->vr_twall_monhits = G->vr_twall_monhits + 1.0f;
	}
	// self.ad_attack_finished = (time + self.wait);
	QSETF(G->self, fld::ad_attack_finished, 518659, G->time + E(G->self)->wait);
	// sound(other, ad_CHAN_ITEM, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// if (self.dmg > 0) ad_T_Damage(other, self, self, self.dmg, ad_DAMARMOR);
	if (E(G->self)->dmg > 0.0f)
	{
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:380
void ad_func_togglewall_use ()
{
	QCPP_ENTERF(10987, 4);
	// if (self.ad_estate & ad_ESTATE_DISABLE) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate == ad_ESTATE_ON) self.ad_estate_off();
	if (E(G->self)->ad_estate == G->TRUE_)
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

// ad/ad_func.qc:390
void ad_func_togglewall_on ()
{
	QCPP_ENTERF(10988, 15);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 518695, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 518697, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 518699, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 518701, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.model = ad_string_null;
	QSETI(G->self, fld::model, 518706, G->ad_string_null);
	// sound(self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:405
void ad_func_togglewall_off ()
{
	QCPP_ENTERF(10989, 9);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 518715, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 518717, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 518719, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// sound(self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:423
void vr_twall_fx_think ()
{
	QCPP_ENTERF(10990, 3);
	float n, axis, ternary, ternary_77513, ternary_77514;
	int w, e;
	glm::vec3 lo, hi, pos;
	// w = self.owner;
	w = E(G->self)->owner;
	// if (!w || w.ad_classtype != ad_CT_FUNCTOGWALL) { remove(self); return; }
	if (QCPP_ENOT(w) || E(w)->ad_classtype != G->ad_CT_FUNCTOGWALL)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 518742, G->time + 0.100000001f);
	// if (w.ad_estate != ad_ESTATE_ON) return;
	if (E(w)->ad_estate != G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// n = 0;
	n = 0.0f;
	// for (e = find(world, classname, "player"); e && !n; e = find(e, classname, "player"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(QF(e) && (!n))) break;
		// n = vlen(e.origin - self.origin) < 1500;
		n = qbi::vlen(E(e)->origin - E(G->self)->origin) < 1500.0f;
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53483, "player"));
	}
	// if (!n) return; // (no player near: no sparks sent)
	if (!QI(n))
	{
		QCPP_LEAVE(); return;
	}
	// pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// lo = self.pos1;
	lo = E(G->self)->pos1;
	// hi = self.pos2;
	hi = E(G->self)->pos2;
	// axis = self.cnt;
	axis = E(G->self)->cnt;
	// for (n = 0; n < self.count; n = n + 1)
	n = 0.0f;
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(n < E(G->self)->count)) break;
		// pos_x = axis == 0 ? (lo_x + hi_x) * 0.5 : lo_x + random() * (hi_x - lo_x);
		if (axis == 0.0f)
		{
			ternary = (lo.x + hi.x) * 0.5f;
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			ternary = lo.x + (F(OFS_RETURN) * (hi.x - lo.x));
		}
		pos.x = ternary;
		// pos_y = axis == 1 ? (lo_y + hi_y) * 0.5 : lo_y + random() * (hi_y - lo_y);
		if (axis == 1.0f)
		{
			ternary_77513 = (lo.y + hi.y) * 0.5f;
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			ternary_77513 = lo.y + (F(OFS_RETURN) * (hi.y - lo.y));
		}
		pos.y = ternary_77513;
		// pos_z = axis == 2 ? (lo_z + hi_z) * 0.5 : lo_z + random() * (hi_z - lo_z);
		if (axis == 2.0f)
		{
			ternary_77514 = (lo.z + hi.z) * 0.5f;
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			ternary_77514 = lo.z + (F(OFS_RETURN) * (hi.z - lo.z));
		}
		pos.z = ternary_77514;
		// particle(pos, '0 0 0', self.color, 1);
		QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->color, 1.0f);
		// }
		n = n + 1.0f;
	}
	// vr_twall_sparks = vr_twall_sparks + self.count;
	G->vr_twall_sparks = G->vr_twall_sparks + E(G->self)->count;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:450
void vr_twall_fx (int w)
{
	QCPP_ENTERF(10991, 1);
	float ternary, ternary_77505, t4;
	int e, t3;
	glm::vec3 sz;
	// e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = "vr_twall_fx";
	QSETI(e, fld::classname, 518820, QSTR(68375, "vr_twall_fx"));
	// e.owner = w;
	QSETI(e, fld::owner, 518822, w);
	// e.pos1 = w.absmin + '1 1 1'; // (its brush: absmin and absmax are a unit out)
	QSETV3(e, fld::pos1, 518826, E(w)->absmin + glm::vec3(1.0f, 1.0f, 1.0f));
	// e.pos2 = w.absmax - '1 1 1';
	QSETV3(e, fld::pos2, 518830, E(w)->absmax - glm::vec3(1.0f, 1.0f, 1.0f));
	// sz = e.pos2 - e.pos1;
	sz = E(e)->pos2 - E(e)->pos1;
	// e.cnt = 2; // (its thin axis)
	QSETF(e, fld::cnt, 518835, 2.0f);
	// if (sz_x <= sz_y && sz_x <= sz_z) e.cnt = 0;
	if ((sz.x <= sz.y) && (sz.x <= sz.z))
	{
		QSETF(e, fld::cnt, 518841, 0.0f);
		// else if (sz_y <= sz_z) e.cnt = 1;
	}
	else if (sz.y <= sz.z)
	{
		QSETF(e, fld::cnt, 518846, 1.0f);
	}
	// e.color = w.color > 0 ? w.color : 47;
	if (E(w)->color > 0.0f)
	{
		ternary = E(w)->color;
	}
	else
	{
		ternary = 47.0f;
	}
	QSETF(e, fld::color, 518854, ternary);
	// e.count = w.style > 0 ? min(w.style, 64) : 24;
	if (E(w)->style > 0.0f)
	{
		t3 = QI(qbi::min_(E(w)->style, 64.0f));
		ternary_77505 = QF(t3);
	}
	else
	{
		ternary_77505 = 24.0f;
	}
	QSETF(e, fld::count, 518866, ternary_77505);
	// setorigin(e, (e.pos1 + e.pos2) * 0.5); // (checkclient's eye)
	QBUILTIN(qb::setorigin, e, (E(e)->pos1 + E(e)->pos2) * 0.5f);
	// e.think = vr_twall_fx_think;
	QSETI(e, fld::think, 518875, G->vr_twall_fx_think);
	// e.nextthink = time + 0.1 + random() * 0.1;
	t3 = QI(G->time + 0.100000001f);
	t4 = qbi::random() * 0.100000001f;
	t3 = QI(QF(t3) + t4);
	QSETF(e, fld::nextthink, 518881, QF(t3));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:471
void ad_func_togglewall ()
{
	QCPP_ENTERF(10992, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise == "") self.noise = "misc/laseroff.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 518891, QSTR(68376, "misc/laseroff.wav"));
	}
	// if (self.noise1 == "") self.noise1 = "misc/laseron.wav";
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise1, 518896, QSTR(68377, "misc/laseron.wav"));
	}
	// if (self.noise2 == "") self.noise2 = "weapons/laser_hit.wav";
	if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise2, 518901, QSTR(66914, "weapons/laser_hit.wav"));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound(self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCTOGWALL;
	QSETF(G->self, fld::ad_classtype, 518911, G->ad_CT_FUNCTOGWALL);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 518913, G->TRUE_);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 518915, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 518918, E(G->self)->model);
	// if (self.wait <= 0) self.wait = 0.5;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 518923, 0.5f);
	}
	// if (self.dmg <= 0) self.dmg = 0;
	if (E(G->self)->dmg <= 0.0f)
	{
		QSETF(G->self, fld::dmg, 518928, 0.0f);
	}
	// if (!self.alpha) self.alpha = 0.5; // Wall always transparent
	if (!QI(E(G->self)->alpha))
	{
		QSETF(G->self, fld::alpha, 518932, 0.5f);
	}
	// self.height = self.alpha;   // Used for think function
	QSETF(G->self, fld::height, 518935, E(G->self)->alpha);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 518937, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 518939, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// if (self.spawnflags & ad_FUNC_TWALLOFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 518950, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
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
	// self.touch = ad_func_togglewall_touch;
	QSETI(G->self, fld::touch, 518960, G->ad_func_togglewall_touch);
	// self.vr_monster_avoid = self.dmg > 0; // QVR: monsters keep off a hurting one (the engine's SV_movestep; defs.qc)
	QSETF(G->self, fld::vr_monster_avoid, 518964, E(G->self)->dmg > 0.0f);
	// if (self.spawnflags & ad_FUNC_TWALLFX) vr_twall_fx(self); // QVR: Quoth's visible field (above)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::vr_twall_fx(G->self);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 518975, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_togglewall_on;
	QSETI(G->self, fld::ad_estate_on, 518977, G->ad_func_togglewall_on);
	// self.ad_estate_off = ad_func_togglewall_off;
	QSETI(G->self, fld::ad_estate_off, 518979, G->ad_func_togglewall_off);
	// self.ad_estate_use = ad_func_togglewall_use;
	QSETI(G->self, fld::ad_estate_use, 518981, G->ad_func_togglewall_use);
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
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:541
void ad_func_episodegate_touch ()
{
	QCPP_ENTERF(10993, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.message != "") {
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		// ad_centerprint(other, self.message);
		qc::ad_centerprint(G->other, QI(QF(E(G->self)->message)));
		// sound (other, ad_CHAN_AUTO, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other, G->cVR_OffHand, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// self.ad_attack_finished = time + 2;
		QSETF(G->self, fld::ad_attack_finished, 519019, G->time + 2.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:559
void ad_func_episodegate_use ()
{
	QCPP_ENTERF(10994, 2);
	// if (ad_query_configflag(self.ad_customkey) == self.ad_customkey) {
	F(OFS_RETURN) = qc::ad_query_configflag(E(G->self)->ad_customkey);
	if (F(OFS_RETURN) == E(G->self)->ad_customkey)
	{
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// self.touch = ad_func_episodegate_touch;
		QSETI(G->self, fld::touch, 519029, G->ad_func_episodegate_touch);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:571
void ad_func_episodegate_aframe ()
{
	QCPP_ENTERF(10995, 1);
	// void() ad_func_episodegate_aframe = { };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:575
void ad_func_episodegate ()
{
	QCPP_ENTERF(10996, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_FUNCEPISODEGATE;
	QSETF(G->self, fld::ad_classtype, 519040, G->ad_CT_FUNCEPISODEGATE);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 519042, G->TRUE_);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 519044, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 519047, E(G->self)->model);
	// if (self.noise == "") self.noise = ad_SOUND_TALK;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 519052, G->ad_SOUND_TALK);
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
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
	// self.ad_customkey = self.spawnflags & ad_SVR_RUNE_ALL;
	QSETF(G->self, fld::ad_customkey, 519066, (float)((int)E(G->self)->spawnflags & (int)G->VR_GRAB_AMMO_POUCH_));
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 519071, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_wall_on;
	QSETI(G->self, fld::ad_estate_on, 519073, G->ad_func_wall_on);
	// self.ad_estate_off = ad_func_wall_off;
	QSETI(G->self, fld::ad_estate_off, 519075, G->ad_func_wall_off);
	// self.ad_estate_use = ad_func_episodegate_use;
	QSETI(G->self, fld::ad_estate_use, 519077, G->ad_func_episodegate_use);
	// self.ad_estate_aframe = ad_func_episodegate_aframe;
	QSETI(G->self, fld::ad_estate_aframe, 519079, G->ad_func_episodegate_aframe);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_func_episodegate_use;
	QSETI(G->self, fld::think, 519088, G->ad_func_episodegate_use);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 519091, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:625
void ad_func_bossgate_use ()
{
	QCPP_ENTERF(10997, 2);
	// if (ad_query_configflag(ad_SVR_RUNE_ALL) == ad_SVR_RUNE_ALL) self.ad_estate_off();
	F(OFS_RETURN) = qc::ad_query_configflag(G->VR_GRAB_AMMO_POUCH_);
	if (F(OFS_RETURN) == G->VR_GRAB_AMMO_POUCH_)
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

// ad/ad_func.qc:632
void ad_func_bossgate_aframe ()
{
	QCPP_ENTERF(10998, 1);
	// void() ad_func_bossgate_aframe = { };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:636
void ad_func_bossgate ()
{
	QCPP_ENTERF(10999, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_FUNCBOSSGATE;
	QSETF(G->self, fld::ad_classtype, 519109, G->ad_CT_FUNCBOSSGATE);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 519111, G->TRUE_);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 519113, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 519116, E(G->self)->model);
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
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 519129, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_wall_on;
	QSETI(G->self, fld::ad_estate_on, 519131, G->ad_func_wall_on);
	// self.ad_estate_off = ad_func_wall_off;
	QSETI(G->self, fld::ad_estate_off, 519133, G->ad_func_wall_off);
	// self.ad_estate_use = ad_func_bossgate_use;
	QSETI(G->self, fld::ad_estate_use, 519135, G->ad_func_bossgate_use);
	// self.ad_estate_aframe = ad_func_bossgate_aframe;
	QSETI(G->self, fld::ad_estate_aframe, 519137, G->ad_func_bossgate_aframe);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_func_bossgate_use;
	QSETI(G->self, fld::think, 519146, G->ad_func_bossgate_use);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 519149, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:707
void ad_func_laser_touch ()
{
	QCPP_ENTERF(11000, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_FUNC_LASERNODMG) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished < time) {
	if (E(G->self)->ad_attack_finished < G->time)
	{
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
		// self.ad_attack_finished = time + 0.1;
		QSETF(G->self, fld::ad_attack_finished, 519176, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:719
void ad_func_laser_think ()
{
	QCPP_ENTERF(11001, 3);
	float t0, t1, t2;
	// if (self.ad_estate == ad_ESTATE_BLOCK) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.alpha = self.height*0.8 + (self.alpha * (random()*0.4));
	t0 = E(G->self)->height * 0.800000012f;
	t1 = E(G->self)->alpha;
	t2 = qbi::random() * 0.400000006f;
	t0 = t0 + (t1 * t2);
	QSETF(G->self, fld::alpha, 519190, t0);
	// if (self.spawnflags & ad_FUNC_LASERSOLID) self.nextthink = self.ltime + 0.05;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::nextthink, 519198, E(G->self)->ltime + 0.0500000007f);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 519202, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:730
void ad_func_laser_on ()
{
	QCPP_ENTERF(11002, 11);
	float t0, t1;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 519209));
	QCPP_STOREP(QI(t1), QI(t0));
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 519211, G->TRUE_);
	// if (self.waitmin == ad_TRUE) {
	if (E(G->self)->waitmin == G->TRUE_)
	{
		// if (self.ad_sound_emitter && self.noise1 != "")
		t0 = QF(E(G->self)->ad_sound_emitter);
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			// sound (self.ad_sound_emitter, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound(QI(QF(E(G->self)->ad_sound_emitter)), G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
		}
		// if (ad_activator.flags & ad_FL_CLIENT && self.message != "")
		t0 = (float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = QCPP_SNE(E(G->self)->message, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			// ad_centerprint(ad_activator,self.message);
			qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->message)));
		}
		// if (self.wait == ad_TRUE) self.message = "";
		if (E(G->self)->wait == G->TRUE_)
		{
			QSETI(G->self, fld::message, 519242, QSTR(53425, ""));
		}
		// else self.waitmin = ad_TRUE;
	}
	else
	{
		QSETF(G->self, fld::waitmin, 519245, G->TRUE_);
		// if (self.spawnflags & ad_FUNC_LASERSOLID) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.solid = ad_SOLID_BSP;
		QSETF(G->self, fld::solid, 519251, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 519253, G->AID_PLASMA_);
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 519255, G->time);
		// else {
		// self.solid = ad_SOLID_TRIGGER;
	}
	else
	{
		QSETF(G->self, fld::solid, 519258, G->TRUE_);
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 519260, 0.0f);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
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
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// self.touch = ad_func_laser_touch;
	QSETI(G->self, fld::touch, 519277, G->ad_func_laser_touch);
	// self.think = ad_func_laser_think;
	QSETI(G->self, fld::think, 519279, G->ad_func_laser_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 519282, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:779
void ad_func_laser_off ()
{
	QCPP_ENTERF(11003, 5);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 519285, G->VR_ATT_DAGGER_);
	// if (self.waitmin == ad_TRUE) {
	if (E(G->self)->waitmin == G->TRUE_)
	{
		// if (self.ad_sound_emitter && self.noise2 != "")
		t0 = E(G->self)->ad_sound_emitter;
		if (t0)
		{
			t1 = QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, "")));
		}
		if (QF(t0) && QF(t1))
		{
			// sound (self.ad_sound_emitter, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
			qc::sound(QI(QF(E(G->self)->ad_sound_emitter)), G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
		}
		// if (ad_activator.flags & ad_FL_CLIENT && self.ad_message2 != "")
		t0 = QI((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_));
		t1 = QI(QF(t0) != 0.0f);
		if (t1)
		{
			t1 = QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, "")));
		}
		if (QF(t0) && QF(t1))
		{
			// ad_centerprint(ad_activator,self.ad_message2);
			qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->ad_message2)));
		}
		// if (self.wait == ad_TRUE) self.ad_message2 = "";
		if (E(G->self)->wait == G->TRUE_)
		{
			QSETI(G->self, fld::ad_message2, 519316, QSTR(53425, ""));
		}
		// else self.waitmin = ad_TRUE;
	}
	else
	{
		QSETF(G->self, fld::waitmin, 519319, G->TRUE_);
		// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	}
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_off(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 519325, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 519327, 0.0f);
	// setmodel(self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:804
void ad_func_laser ()
{
	QCPP_ENTERF(11004, 1);
	float t0;
	int t1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_FUNCLASER;  // Classtype
	QSETF(G->self, fld::ad_classtype, 519337, G->ad_CT_FUNCLASER);
	// self.mdl = self.model;    // Save for later (on function)
	QSETI(G->self, fld::mdl, 519340, E(G->self)->model);
	// if (self.ad_spr_frame > 0 && ad_CheckZeroVector(self.angles))
	if (E(G->self)->ad_spr_frame > 0.0f && qc::ad_CheckZeroVector(E(G->self)->angles))
	{
		// self.angles = '0 -2 0';
		QSETV3(G->self, fld::angles, 519349, glm::vec3(0.0f, -2.0f, 0.0f));
	}
	// ad_InitTrigger();      // Add to work and initialize
	qc::ad_InitTrigger();
	// if (!self.alpha) self.alpha = 0.5; // Lasers always transparent
	if (!QI(E(G->self)->alpha))
	{
		QSETF(G->self, fld::alpha, 519354, 0.5f);
	}
	// self.height = self.alpha;   // Used for think function
	t1 = QCPP_ADDRESS(G->self, fld::height, 519357);
	QCPP_STOREP(t1, QI(E(G->self)->alpha));
	// if (!self.dmg) self.dmg = 1;  // Default tickle
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 519361, 1.0f);
	}
	// if (self.wait < 0) self.wait = ad_TRUE;// Display message once?
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::wait, 519366, G->TRUE_);
		// else self.wait = ad_FALSE;
	}
	else
	{
		QSETF(G->self, fld::wait, 519369, 0.0f);
		// self.waitmin = ad_FALSE;    // Spawning no message check
	}
	QSETF(G->self, fld::waitmin, 519371, 0.0f);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// if (self.sounds > 0 && self.sounds < 3) {
	t0 = E(G->self)->sounds > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->sounds < 3.0f);
	}
	if (t0 && QF(t1))
	{
		// if (self.sounds == 1) {
		if (E(G->self)->sounds == 1.0f)
		{
			// self.noise1 = "misc/laseron.wav";
			QSETI(G->self, fld::noise1, 519385, QSTR(68377, "misc/laseron.wav"));
			// self.noise2 = "misc/laseroff.wav";
			QSETI(G->self, fld::noise2, 519387, QSTR(68376, "misc/laseroff.wav"));
			// else if (self.sounds == 2) {
		}
		else if (E(G->self)->sounds == 2.0f)
		{
			// self.noise1 = "ambience/power_on.wav";
			QSETI(G->self, fld::noise1, 519393, QSTR(68378, "ambience/power_on.wav"));
			// self.noise2 = "ambience/power_off.wav";
			QSETI(G->self, fld::noise2, 519395, QSTR(68379, "ambience/power_off.wav"));
		}
		// precache_sound(self.noise1);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
		// precache_sound(self.noise2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
		// self.ad_sound_emitter = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_sound_emitter, 519402, I(OFS_RETURN));
		// self.ad_sound_emitter.origin = ad_bmodel_origin(self);
		t0 = QF(E(G->self)->ad_sound_emitter);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(QI(t0), fld::origin, 519407, QV(OFS_RETURN));
		// setorigin(self.ad_sound_emitter, self.ad_sound_emitter.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_sound_emitter), E(E(G->self)->ad_sound_emitter)->origin);
		// self.ad_sound_emitter.ad_classtype = ad_CT_SOUNDEMITTER;
		QSETF(E(G->self)->ad_sound_emitter, fld::ad_classtype, 519414, G->VR_THROW_MISSILE_SPEED_);
	}
	// if (self.ad_spr_frame > 0) {
	if (E(G->self)->ad_spr_frame > 0.0f)
	{
		// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
		QSETF(G->self, fld::ad_part_active, 519419, G->IID_ROCKETS_);
		// self.ad_part_vol = self.size * 0.5;
		QSETV3(G->self, fld::ad_part_vol, 519423, E(G->self)->size * 0.5f);
		// self.ad_part_vel = self.movedir * 4;
		QSETV3(G->self, fld::ad_part_vel, 519427, E(G->self)->movedir * 4.0f);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.lip = ad_PARTICLE_START_OFF;
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			QSETF(G->self, fld::lip, 519433, G->TRUE_);
			// else self.lip = ad_PARTICLE_START_ON;
		}
		else
		{
			QSETF(G->self, fld::lip, 519436, G->VR_ATT_DAGGER_);
			// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, self.lip);
		}
		I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, E(G->self)->lip);
		QSETI(G->self, fld::ad_part_emitter, 519443, I(OFS_RETURN));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 519448, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_laser_on;
	QSETI(G->self, fld::ad_estate_on, 519450, G->ad_func_laser_on);
	// self.ad_estate_off = ad_func_laser_off;
	QSETI(G->self, fld::ad_estate_off, 519452, G->ad_func_laser_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:897
void ad_func_pillar_particles ()
{
	QCPP_ENTERF(11005, 3);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.enemy = find(world,targetname,self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 519469, I(OFS_RETURN));
		// while (self.enemy) {
		for (;;)
		{
			QCPP_LOOP(2);
			if (!E(G->self)->enemy) break;
			// if (self.enemy.ad_classtype == ad_CT_PARTICLEEMIT) {
			if (E(E(G->self)->enemy)->ad_classtype == G->ad_CT_PARTICLEEMIT)
			{
				// if (self.frame == 0) ad_misc_particle_on(self.enemy);
				if (E(G->self)->frame == 0.0f)
				{
					qc::ad_misc_particle_on(QI(QF(E(G->self)->enemy)));
					// else ad_misc_particle_off(self.enemy);
				}
				else
				{
					qc::ad_misc_particle_off(QI(QF(E(G->self)->enemy)));
					// self.enemy = find(self.enemy,targetname,self.target);
				}
			}
			QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::targetname, QF(E(G->self)->target));
			QSETI(G->self, fld::enemy, 519489, I(OFS_RETURN));
		}
		// }
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:917
void ad_func_chaos_check ()
{
	QCPP_ENTERF(11006, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.spawnflags & ad_FUNC_SKILLCHAOSMODE)) return;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_randomized = ad_read_randflags();
	F(OFS_RETURN) = qc::ad_read_randflags();
	QSETF(G->self, fld::ad_randomized, 519503, F(OFS_RETURN));
	// if (self.lefty != self.ad_randomized) {
	if (E(G->self)->lefty != E(G->self)->ad_randomized)
	{
		// self.lefty = self.ad_randomized;
		QSETF(G->self, fld::lefty, 519510, E(G->self)->ad_randomized);
		// if (self.style == self.ad_randomized) self.frame = 0; // +0 frame (on)
		if (E(G->self)->style == E(G->self)->ad_randomized)
		{
			QSETF(G->self, fld::frame, 519516, 0.0f);
			// else self.frame = 1;     // A frame (off)
		}
		else
		{
			QSETF(G->self, fld::frame, 519519, 1.0f);
			// ad_func_pillar_particles();
		}
		qc::ad_func_pillar_particles();
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 519523, G->time + 0.100000001f);
	// self.think = ad_func_chaos_check;
	QSETI(G->self, fld::think, 519525, G->ad_func_chaos_check);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:942
void ad_func_chaos_touch ()
{
	QCPP_ENTERF(11007, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.spawnflags & ad_FUNC_SKILLCHAOSMODE)) return;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_pausetime > time) return;
	if (E(G->self)->ad_pausetime > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_pausetime = time + self.waitmin;
	QSETF(G->self, fld::ad_pausetime, 519556, G->time + E(G->self)->waitmin);
	// self.ad_randomized = ad_read_randflags();
	F(OFS_RETURN) = qc::ad_read_randflags();
	QSETF(G->self, fld::ad_randomized, 519559, F(OFS_RETURN));
	// if (self.ad_randomized == self.style) {
	if (E(G->self)->ad_randomized == E(G->self)->style)
	{
		// ad_disable_randflags();
		qc::ad_disable_randflags();
		// else {
		// ad_set_randflags(self.style);
	}
	else
	{
		qc::ad_set_randflags(E(G->self)->style);
		// if (self.ad_message2 != "") ad_centerprint(other, self.ad_message2);
		if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
		{
			qc::ad_centerprint(G->other, QI(QF(E(G->self)->ad_message2)));
			// else ad_centerprint(other,"Chaos mode has been enabled!\n");
		}
		else
		{
			qc::ad_centerprint(G->other, QSTR(68380, "Chaos mode has been enabled!\n"));
			// stuffcmd (other, "bf\n");
		}
		qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
		// ad_func_chaos_check();
	}
	qc::ad_func_chaos_check();
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->other);
	}
	// sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:980
void ad_func_skill_check ()
{
	QCPP_ENTERF(11008, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_FUNC_SKILLCHAOSMODE) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.lefty != ad_skill) {
	if (E(G->self)->lefty != G->ad_skill)
	{
		// self.lefty = ad_skill;
		QSETF(G->self, fld::lefty, 519609, G->ad_skill);
		// if (self.style == ad_skill) self.frame = 0; // +0 frame (on)
		if (E(G->self)->style == G->ad_skill)
		{
			QSETF(G->self, fld::frame, 519614, 0.0f);
			// else self.frame = 1;      // A frame (off)         // Blank texture (off)
		}
		else
		{
			QSETF(G->self, fld::frame, 519617, 1.0f);
			// ad_func_pillar_particles();
		}
		qc::ad_func_pillar_particles();
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 519621, G->time + 0.100000001f);
	// self.think = ad_func_skill_check;
	QSETI(G->self, fld::think, 519623, G->ad_func_skill_check);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1002
void ad_func_skill_touch ()
{
	QCPP_ENTERF(11009, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_FUNC_SKILLCHAOSMODE) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_skill != self.style) {
	if (G->ad_skill != E(G->self)->style)
	{
		// if (self.ad_message2 != "") sprint(other, self.ad_message2);
		if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
		{
			qc::sprint(G->other, QI(QF(E(G->self)->ad_message2)));
			// else {
			// sprint(other,"Skill level ");
		}
		else
		{
			qc::sprint(G->other, QSTR(68381, "Skill level "));
			// if (self.style == ad_SKILL_EASY) sprint(other,"EASY");
			if (E(G->self)->style == G->cVR_OffHand)
			{
				qc::sprint(G->other, QSTR(68382, "EASY"));
				// else if (self.style == ad_SKILL_NORMAL) sprint(other,"NORMAL");
			}
			else if (E(G->self)->style == G->TRUE_)
			{
				qc::sprint(G->other, QSTR(68383, "NORMAL"));
				// else if (self.style == ad_SKILL_HARD) sprint(other,"HARD");
			}
			else if (E(G->self)->style == G->VR_ATT_DAGGER_)
			{
				qc::sprint(G->other, QSTR(68384, "HARD"));
				// else if (self.style == ad_SKILL_NIGHTMARE) sprint(other,"NIGHTMARE");
			}
			else if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				qc::sprint(G->other, QSTR(68385, "NIGHTMARE"));
				// else sprint(other,"EVIL");
			}
			else
			{
				qc::sprint(G->other, QSTR(68386, "EVIL"));
				// sprint(other," has been selected!");
			}
			qc::sprint(G->other, QSTR(68387, " has been selected!"));
			// sprint(other,"\n");
		}
		qc::sprint(G->other, QSTR(53510, "\n"));
		// stuffcmd (other, "bf\n");
		qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
		// VR_AD_SetSkill(self.style);
		qc::VR_AD_SetSkill(E(G->self)->style);
		// ad_skill = self.style;
		G->ad_skill = E(G->self)->style;
		// if (ad_skill == ad_SKILL_EVIL) cvar_set("scratch4", "1");
		if (G->ad_skill == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), QSTR(54853, "1"));
			// else cvar_set("scratch4", "0");
		}
		else
		{
			QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), QSTR(53525, "0"));
			// ad_func_skill_check();
		}
		qc::ad_func_skill_check();
		// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
		if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->other);
		}
		// if (self.ad_pausetime < time) {
	}
	if (E(G->self)->ad_pausetime < G->time)
	{
		// sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
		// self.ad_pausetime = time + 1; // No constant sound
		QSETF(G->self, fld::ad_pausetime, 519731, G->time + 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1048
void ad_func_skill_killed ()
{
	QCPP_ENTERF(11010, 6);
	// other = ad_damage_attacker;  // The attacker
	G->other = G->ad_damage_attacker;
	// self.health = self.max_health; // Reset health to original value
	QSETF(G->self, fld::health, 519736, E(G->self)->max_health);
	// self.ad_touch2();
	QCALLD(E(G->self)->ad_touch2);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1057
void ad_func_skill_on ()
{
	QCPP_ENTERF(11011, 21);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 519745, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_FUNC_SKILLSTARTDIS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 519751, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 519753, G->TRUE_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 519755, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 519757, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.ad_th_wakeup();
	QCALLD(E(G->self)->ad_th_wakeup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1072
void ad_func_skill_finishmove ()
{
	QCPP_ENTERF(11012, 6);
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 519771, G->time);
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1083
void ad_func_skill_startmove ()
{
	QCPP_ENTERF(11013, 20);
	int t0;
	// self.ad_estate_use = ad_SUB_Null;
	QSETI(G->self, fld::ad_estate_use, 519776, G->ad_SUB_Null);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	QSETF(G->self, fld::spawnflags, 519782, QF(t0));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_FUNC_SKILLSTARTDIS);
	t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
	QSETF(G->self, fld::spawnflags, 519788, QF(t0));
	// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_skill_finishmove);
	qc::ad_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->ad_func_skill_finishmove);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1096
void ad_func_skill_disable ()
{
	QCPP_ENTERF(11014, 9);
	// self.ad_estate = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate, 519801, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 519803, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 519805, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.frame = 1;
	QSETF(G->self, fld::frame, 519810, 1.0f);
	// ad_func_pillar_particles();
	qc::ad_func_pillar_particles();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1109
void ad_func_skill_off ()
{
	QCPP_ENTERF(11015, 9);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 519814, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 519816, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 519818, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.frame = 1;
	QSETF(G->self, fld::frame, 519823, 1.0f);
	// ad_func_pillar_particles();
	qc::ad_func_pillar_particles();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1122
void ad_func_skill ()
{
	QCPP_ENTERF(11016, 1);
	float t0;
	int t1;
	glm::vec3 v0, v1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise1 == "") self.noise1 = "doors/drclos4.wav";
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise1, 519834, QSTR(55537, "doors/drclos4.wav"));
	}
	// if (self.noise2 == "") self.noise2 = "doors/stndr1.wav";
	if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise2, 519839, QSTR(56704, "doors/stndr1.wav"));
	}
	// if (self.noise3 == "") self.noise3 = "plats/medplat2.wav";
	if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise3, 519844, QSTR(56764, "plats/medplat2.wav"));
	}
	// precache_sound(self.noise1); // stop sound (big clunk sound)
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound(self.noise2); // moving sound (door moving)
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound(self.noise3); // Touch sound
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_bsporigin = ad_TRUE;   // Bmodel (0,0,0 origin)
	QSETF(G->self, fld::ad_bsporigin, 519854, G->TRUE_);
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 519857, E(G->self)->model);
	// ad_SetMovedir ();
	qc::ad_SetMovedir();
	// if (self.speed <= 0) self.speed = 100; // Default movement speed
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 519863, 100.0f);
	}
	// if (self.lip <= 0) self.lip = 8;  // End movement distance
	if (E(G->self)->lip <= 0.0f)
	{
		QSETF(G->self, fld::lip, 519868, 8.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 1;// Touch timeout for chaos
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 519873, 1.0f);
	}
	// if (self.spawnflags & ad_FUNC_SKILLCHAOSMODE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classtype = ad_CT_FUNCCHAOS;
		QSETF(G->self, fld::ad_classtype, 519879, G->ad_CT_FUNCCHAOS);
		// self.ad_touch2 = ad_func_chaos_touch;
		QSETI(G->self, fld::ad_touch2, 519881, G->ad_func_chaos_touch);
		// self.ad_th_wakeup = ad_func_chaos_check;
		QSETI(G->self, fld::ad_th_wakeup, 519883, G->ad_func_chaos_check);
		// if (self.style <= 0) self.style = 0;
		if (E(G->self)->style <= 0.0f)
		{
			QSETF(G->self, fld::style, 519888, 0.0f);
		}
		// self.lefty = ad_check_randflags();
		F(OFS_RETURN) = qc::ad_check_randflags();
		QSETF(G->self, fld::lefty, 519891, F(OFS_RETURN));
		// if (self.lefty == ad_FALSE) self.frame = 1; // +A (off)
		if (E(G->self)->lefty == G->cVR_OffHand)
		{
			QSETF(G->self, fld::frame, 519896, 1.0f);
			// else self.frame = 0;      // +0 (on)
		}
		else
		{
			QSETF(G->self, fld::frame, 519899, 0.0f);
			// else {
			// self.ad_classtype = ad_CT_FUNCSKILL; // Type
		}
	}
	else
	{
		QSETF(G->self, fld::ad_classtype, 519902, G->ad_CT_FUNCSKILL);
		// self.ad_touch2 = ad_func_skill_touch;
		QSETI(G->self, fld::ad_touch2, 519904, G->ad_func_skill_touch);
		// self.ad_th_wakeup = ad_func_skill_check;
		QSETI(G->self, fld::ad_th_wakeup, 519906, G->ad_func_skill_check);
		// if (self.style < ad_SKILL_EASY) self.style = ad_SKILL_EASY;
		if (E(G->self)->style < G->cVR_OffHand)
		{
			QSETF(G->self, fld::style, 519911, 0.0f);
		}
		// self.lefty = cvar("skill");   // Read current setting
		QBUILTIN(qb::cvar, QSTR(51107, "skill"));
		QSETF(G->self, fld::lefty, 519915, F(OFS_RETURN));
		// if (self.style != self.lefty) self.frame = 1; // +A (off)
		if (E(G->self)->style != E(G->self)->lefty)
		{
			QSETF(G->self, fld::frame, 519921, 1.0f);
			// else self.frame = 0;       // +0 (on)
		}
		else
		{
			QSETF(G->self, fld::frame, 519924, 0.0f);
			// self.lefty = -1;
		}
	}
	QSETF(G->self, fld::lefty, 519926, -1.0f);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 519928, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 519930, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 519943, E(G->self)->origin);
	// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	v0 = E(G->self)->pos1;
	v1 = E(G->self)->movedir;
	v0 = v0 + (v1 * (qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size)) - E(G->self)->lip));
	QSETV3(G->self, fld::pos2, 519955, v0);
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_FUNC_SKILLSTARTOPEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin (self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// self.pos2 = self.pos1;
		QSETV3(G->self, fld::pos2, 519969, E(G->self)->pos1);
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 519972, E(G->self)->origin);
		// self.spawnflags = self.spawnflags | ad_FUNC_SKILLSTARTDIS;
		QSETF(G->self, fld::spawnflags, 519976, (float)((int)E(G->self)->spawnflags | (int)G->FL_MONSTER_));
		// self.use = ad_func_skill_startmove;
		QSETI(G->self, fld::use, 519978, G->ad_func_skill_startmove);
		// else self.use = ad_func_skill_on;
	}
	else
	{
		QSETI(G->self, fld::use, 519981, G->ad_func_skill_on);
		// self.ad_estate_on = ad_func_skill_on;
	}
	QSETI(G->self, fld::ad_estate_on, 519983, G->ad_func_skill_on);
	// self.ad_estate_off = ad_func_skill_off;
	QSETI(G->self, fld::ad_estate_off, 519985, G->ad_func_skill_off);
	// self.ad_estate_disable = ad_func_skill_disable;
	QSETI(G->self, fld::ad_estate_disable, 519987, G->ad_func_skill_disable);
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.health = self.max_health = 0;
		QSETF(G->self, fld::max_health, 519992, 0.0f);
		QSETF(G->self, fld::health, 519994, 0.0f);
		// self.ad_th_die = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_die, 519996, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 519998, 0.0f);
		// self.touch = ad_SUB_Null;
		QSETI(G->self, fld::touch, 520000, G->ad_SUB_Null);
		// else if (self.health != 0) {
	}
	else if (E(G->self)->health != 0.0f)
	{
		// self.health = self.max_health = 1;
		QSETF(G->self, fld::max_health, 520006, 1.0f);
		QSETF(G->self, fld::health, 520008, 1.0f);
		// self.ad_th_die = ad_func_skill_killed;
		QSETI(G->self, fld::ad_th_die, 520010, G->ad_func_skill_killed);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 520012, G->TRUE_);
		// self.touch = ad_SUB_Null;
		QSETI(G->self, fld::touch, 520014, G->ad_SUB_Null);
		// else {
		// self.health = self.max_health = 0;
	}
	else
	{
		QSETF(G->self, fld::max_health, 520017, 0.0f);
		QSETF(G->self, fld::health, 520019, 0.0f);
		// self.ad_th_die = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_die, 520021, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 520023, 0.0f);
		// self.touch = self.ad_touch2;
		QSETI(G->self, fld::touch, 520026, E(G->self)->ad_touch2);
		// self.nextthink = time + 0.1 + random()*0.2;
	}
	t0 = G->time + 0.100000001f;
	t1 = QI(qbi::random() * 0.200000003f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::nextthink, 520032, t0);
	// if (self.spawnflags & ad_FUNC_SKILLSTARTDIS) self.think = self.ad_estate_disable;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETI(G->self, fld::think, 520039, E(G->self)->ad_estate_disable);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & ad_ENT_STARTOFF) self.think = self.ad_estate_off;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETI(G->self, fld::think, 520047, E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = self.ad_estate_on;
	QSETI(G->self, fld::think, 520051, E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1255
void ad_func_bob_use ()
{
	QCPP_ENTERF(11017, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.ad_estate = ad_ESTATE_ON;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 520065, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate, 520068, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1267
void ad_func_bob_timer ()
{
	QCPP_ENTERF(11018, 5);
	int t0;
	glm::vec3 v0;
	// self.think = ad_func_bob_timer;
	QSETI(G->self, fld::think, 520071, G->ad_func_bob_timer);
	// if (self.ad_bsporigin) self.nextthink = self.ltime + 0.1;
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		QSETF(G->self, fld::nextthink, 520078, E(G->self)->ltime + 0.100000001f);
		// else self.nextthink = time + 0.1;
	}
	else
	{
		QSETF(G->self, fld::nextthink, 520082, G->time + 0.100000001f);
		// if (self.ad_estate & ad_ESTATE_OFF) return;
	}
	if ((float)((int)E(G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_timer < time) {
	if (E(G->self)->ad_attack_timer < G->time)
	{
		// if (self.ad_estate & ad_ESTATE_DISABLE) {
		if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.ad_attack_timer = ad_LARGE_TIMER;
			QSETF(G->self, fld::ad_attack_timer, 520096, G->ad_LARGE_TIMER);
			// self.lefty = -1;
			QSETF(G->self, fld::lefty, 520098, -1.0f);
			// else {
			// self.ad_attack_timer = time + self.count;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_timer, 520103, G->time + E(G->self)->count);
			// self.distance = time + (self.count * 0.5);
			QSETF(G->self, fld::distance, 520108, G->time + (E(G->self)->count * 0.5f));
			// self.lefty = 1 - self.lefty;
			QSETF(G->self, fld::lefty, 520112, 1.0f - E(G->self)->lefty);
			// if (self.lefty < 1) self.t_length = self.height;
			if (E(G->self)->lefty < 1.0f)
			{
				QSETF(G->self, fld::t_length, 520118, E(G->self)->height);
				// else self.t_length = -self.height;
			}
			else
			{
				QSETF(G->self, fld::t_length, 520123, 0.0f - E(G->self)->height);
				// self.velocity = '0 0 0';
			}
		}
		QSETV3(G->self, fld::velocity, 520125, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = 0;
		QSETF(G->self, fld::flags, 520127, 0.0f);
	}
	// if (self.lefty != -1) {
	if (E(G->self)->lefty != -1.0f)
	{
		// if (self.distance < time)
		if (E(G->self)->distance < G->time)
		{
			// self.velocity = self.velocity * self.ad_waitmin2;
			v0 = E(G->self)->velocity * E(G->self)->ad_waitmin2;
			QSETV3(G->self, fld::velocity, 520138, v0);
			// };
			QCPP_LEAVE(); return;
		}
		// self.t_length = self.t_length * self.waitmin;
		t0 = QI(E(G->self)->t_length * E(G->self)->waitmin);
		QSETF(G->self, fld::t_length, 520144, QF(t0));
		// self.velocity = self.velocity + (self.movedir * self.t_length);
		v0 = E(G->self)->velocity + (E(G->self)->movedir * E(G->self)->t_length);
		QSETV3(G->self, fld::velocity, 520151, v0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1313
void ad_func_bob_on ()
{
	QCPP_ENTERF(11019, 11);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 520158, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 520160, G->TRUE_);
	// if (self.ad_bsporigin) {
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		// if (self.spawnflags & ad_BOB_NONSOLID) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.movetype = ad_MOVETYPE_PUSH;
			QSETF(G->self, fld::movetype, 520169, G->AID_PLASMA_);
			// self.solid = ad_SOLID_NOT;
			QSETF(G->self, fld::solid, 520171, 0.0f);
			// else {
			// self.movetype = ad_MOVETYPE_PUSH;
		}
		else
		{
			QSETF(G->self, fld::movetype, 520174, G->AID_PLASMA_);
			// self.solid = ad_SOLID_BSP;
			QSETF(G->self, fld::solid, 520176, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else {
			// self.movetype = ad_MOVETYPE_FLY;
		}
	}
	else
	{
		QSETF(G->self, fld::movetype, 520179, G->AID_LAVA_NAILS_);
		// if (self.spawnflags & ad_BOB_COLLISION) self.solid = ad_SOLID_BBOX;
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(G->self, fld::solid, 520185, G->VR_ATT_DAGGER_);
			// else self.solid = ad_SOLID_NOT;
		}
		else
		{
			QSETF(G->self, fld::solid, 520188, 0.0f);
			// self.flags = 0; // Reset any onground flags
		}
		QSETF(G->self, fld::flags, 520190, 0.0f);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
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
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1347
void ad_func_bob_off ()
{
	QCPP_ENTERF(11020, 9);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 520208, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 520210, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 520212, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 520217, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1357
void ad_func_bob ()
{
	QCPP_ENTERF(11021, 5);
	int t0;
	// self.ad_classtype = ad_CT_FUNCBOB;
	QSETF(G->self, fld::ad_classtype, 520220, G->ad_CT_FUNCBOB);
	// if (self.mdl == "") {
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		// self.ad_bsporigin = ad_TRUE;
		QSETF(G->self, fld::ad_bsporigin, 520225, G->TRUE_);
		// self.mdl = self.model;
		QSETI(G->self, fld::mdl, 520228, E(G->self)->model);
		// else {
		// self.ad_bsporigin = ad_FALSE;
	}
	else
	{
		QSETF(G->self, fld::ad_bsporigin, 520231, 0.0f);
		// self.modelindex = 0;
		QSETF(G->self, fld::modelindex, 520233, 0.0f);
		// self.model = "";
		QSETI(G->self, fld::model, 520235, QSTR(53425, ""));
		// ad_SetMovedir ();
	}
	qc::ad_SetMovedir();
	// self.movedir = normalize(self.movedir);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->movedir));
	QSETV3(G->self, fld::movedir, 520240, QV(OFS_RETURN));
	// if (self.height <=0) self.height = 8; // Direction intensity
	if (E(G->self)->height <= 0.0f)
	{
		QSETF(G->self, fld::height, 520245, 8.0f);
	}
	// if (self.count <1) self.count = 2;  // Direction switch timer
	if (E(G->self)->count < 1.0f)
	{
		QSETF(G->self, fld::count, 520250, 2.0f);
	}
	// if (self.waitmin <=0) self.waitmin = 1;   // Speed up
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 520255, 1.0f);
	}
	// if (self.ad_waitmin2 <=0) self.ad_waitmin2 = 0.75; // Slow down
	if (E(G->self)->ad_waitmin2 <= 0.0f)
	{
		QSETF(G->self, fld::ad_waitmin2, 520260, 0.75f);
	}
	// if (self.delay < 0) self.delay = random() + random() + random();
	if (E(G->self)->delay < 0.0f)
	{
		t0 = QI(qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		QSETF(G->self, fld::delay, 520271, QF(t0));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 520276, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_bob_on;
	QSETI(G->self, fld::ad_estate_on, 520278, G->ad_func_bob_on);
	// self.ad_estate_off = ad_func_bob_off;
	QSETI(G->self, fld::ad_estate_off, 520280, G->ad_func_bob_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// else self.ad_estate_on();
	}
	else
	{
		QCALLD(E(G->self)->ad_estate_on);
		// self.think = ad_func_bob_timer;
	}
	QSETI(G->self, fld::think, 520291, G->ad_func_bob_timer);
	// self.nextthink = time + 0.1 + self.delay;
	t0 = QI((G->time + 0.100000001f) + E(G->self)->delay);
	QSETF(G->self, fld::nextthink, 520296, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func.qc:1392
void ad_misc_bob ()
{
	QCPP_ENTERF(11022, 3);
	// if (self.mdl == "") self.mdl = ad_MODEL_BROKEN;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 520302, G->ad_MODEL_BROKEN);
	}
	// precache_model(self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// ad_func_bob();
	qc::ad_func_bob();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_bmodelfade_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bmodelfade_think ();
	QCPP_DONEG();
}
void ad_func_bmodelfade_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bmodelfade_use ();
	QCPP_DONEG();
}
void ad_func_bmodelfade_setup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_func_bmodelfade_setup ();
}
void ad_func_wall_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_use ();
	QCPP_DONEG();
}
void ad_func_wall_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_on ();
	QCPP_DONEG();
}
void ad_func_wall_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_off ();
	QCPP_DONEG();
}
void ad_func_wall_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_aframe ();
	QCPP_DONEG();
}
void ad_func_wall ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall ();
	QCPP_DONEG();
}
void ad_func_illusionary_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_illusionary_on ();
	QCPP_DONEG();
}
void ad_func_illusionary_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_illusionary_aframe ();
	QCPP_DONEG();
}
void ad_func_illusionary ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_illusionary ();
	QCPP_DONEG();
}
void ad_func_togglewall_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_touch ();
	QCPP_DONEG();
}
void ad_func_togglewall_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_use ();
	QCPP_DONEG();
}
void ad_func_togglewall_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_on ();
	QCPP_DONEG();
}
void ad_func_togglewall_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_off ();
	QCPP_DONEG();
}
void vr_twall_fx_think ()
{
	float *const qg = qcvm->globals;
	qc::vr_twall_fx_think ();
	QCPP_DONEG();
}
void vr_twall_fx ()
{
	float *const qg = qcvm->globals;
	qc::vr_twall_fx (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_func_togglewall ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall ();
	QCPP_DONEG();
}
void ad_func_episodegate_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate_touch ();
	QCPP_DONEG();
}
void ad_func_episodegate_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate_use ();
	QCPP_DONEG();
}
void ad_func_episodegate_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate_aframe ();
	QCPP_DONEG();
}
void ad_func_episodegate ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate ();
	QCPP_DONEG();
}
void ad_func_bossgate_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bossgate_use ();
	QCPP_DONEG();
}
void ad_func_bossgate_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bossgate_aframe ();
	QCPP_DONEG();
}
void ad_func_bossgate ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bossgate ();
	QCPP_DONEG();
}
void ad_func_laser_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_touch ();
	QCPP_DONEG();
}
void ad_func_laser_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_think ();
	QCPP_DONEG();
}
void ad_func_laser_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_on ();
	QCPP_DONEG();
}
void ad_func_laser_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_off ();
	QCPP_DONEG();
}
void ad_func_laser ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser ();
	QCPP_DONEG();
}
void ad_func_pillar_particles ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pillar_particles ();
	QCPP_DONEG();
}
void ad_func_chaos_check ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_chaos_check ();
	QCPP_DONEG();
}
void ad_func_chaos_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_chaos_touch ();
	QCPP_DONEG();
}
void ad_func_skill_check ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_check ();
	QCPP_DONEG();
}
void ad_func_skill_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_touch ();
	QCPP_DONEG();
}
void ad_func_skill_killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_killed ();
	QCPP_DONEG();
}
void ad_func_skill_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_on ();
	QCPP_DONEG();
}
void ad_func_skill_finishmove ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_finishmove ();
	QCPP_DONEG();
}
void ad_func_skill_startmove ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_startmove ();
	QCPP_DONEG();
}
void ad_func_skill_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_disable ();
	QCPP_DONEG();
}
void ad_func_skill_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_off ();
	QCPP_DONEG();
}
void ad_func_skill ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill ();
	QCPP_DONEG();
}
void ad_func_bob_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_use ();
	QCPP_DONEG();
}
void ad_func_bob_timer ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_timer ();
	QCPP_DONEG();
}
void ad_func_bob_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_on ();
	QCPP_DONEG();
}
void ad_func_bob_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_off ();
	QCPP_DONEG();
}
void ad_func_bob ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob ();
	QCPP_DONEG();
}
void ad_misc_bob ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_bob ();
	QCPP_DONEG();
}
} // namespace qct
