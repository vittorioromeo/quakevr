// ad_ai_enemytarget.cpp -- the game code of QuakeC's ad/ad_ai_enemytarget.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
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
constexpr int enemy = 75;
constexpr int ad_enemytargetlock = 3377;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int waitmin = 537;
constexpr int ad_enemydist = 3518;
constexpr int view_ofs_z = 64;
constexpr int lip = 528;
constexpr int ad_enemytarget = 3376;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int mdl = 496;
constexpr int skin = 31;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int wait = 511;
constexpr int height = 536;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_enemytarget.qc:24
float ad_SUB_takedEnemyTarget ()
{
	QCPP_ENTERF(10091, 2);
	// if (!self.enemy) return -1;
	if (!E(G->self)->enemy)
	{
		return QRET(-1.0f);
	}
	// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (self.enemy.state == ad_STATE_ON) return (self.enemy.enemy.takedamage);
		if (E(E(G->self)->enemy)->state == G->TRUE_)
		{
			return QRET(E(E(E(G->self)->enemy)->enemy)->takedamage);
		}
		// else return (self.enemy.takedamage);
		return QRET(E(E(G->self)->enemy)->takedamage);
	}
	// else return (self.enemy.takedamage);
	return QRET(E(E(G->self)->enemy)->takedamage);
}

// ad/ad_ai_enemytarget.qc:37
float ad_SUB_flagsEnemyTarget (float ad_bitflag)
{
	QCPP_ENTERF(10092, 2);
	// if (!self.enemy) return -1;
	if (!E(G->self)->enemy)
	{
		return QRET(-1.0f);
	}
	// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (self.enemy.state == ad_STATE_ON) return (self.enemy.enemy.flags & ad_bitflag);
		if (E(E(G->self)->enemy)->state == G->TRUE_)
		{
			return QRET((float)((int)E(E(E(G->self)->enemy)->enemy)->flags & (int)ad_bitflag));
		}
		// else return (self.enemy.flags & ad_bitflag);
		return QRET((float)((int)E(E(G->self)->enemy)->flags & (int)ad_bitflag));
	}
	// else return (self.enemy.flags & ad_bitflag);
	return QRET((float)((int)E(E(G->self)->enemy)->flags & (int)ad_bitflag));
}

// ad/ad_ai_enemytarget.qc:50
glm::vec3 ad_SUB_angEnemyTarget ()
{
	QCPP_ENTERF(10093, 2);
	// if (!self.enemy) return ad_VEC_ORIGIN;
	if (!E(G->self)->enemy)
	{
		return QRET(G->VEC_ORIGIN_);
	}
	// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (self.enemy.state == ad_STATE_ON) return self.enemy.enemy.angles;
		if (E(E(G->self)->enemy)->state == G->TRUE_)
		{
			return QRET(E(E(E(G->self)->enemy)->enemy)->angles);
		}
		// else return self.enemy.angles;
		return QRET(E(E(G->self)->enemy)->angles);
	}
	// else return self.enemy.angles;
	return QRET(E(E(G->self)->enemy)->angles);
}

// ad/ad_ai_enemytarget.qc:63
float ad_SUB_healthEnemyTarget ()
{
	QCPP_ENTERF(10094, 2);
	// if (!self.enemy) return -1;
	if (!E(G->self)->enemy)
	{
		return QRET(-1.0f);
	}
	// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (self.enemy.state == ad_STATE_ON) return self.enemy.enemy.health;
		if (E(E(G->self)->enemy)->state == G->TRUE_)
		{
			return QRET(E(E(E(G->self)->enemy)->enemy)->health);
		}
		// else return self.enemy.health;
		return QRET(E(E(G->self)->enemy)->health);
	}
	// else return self.enemy.health;
	return QRET(E(E(G->self)->enemy)->health);
}

// ad/ad_ai_enemytarget.qc:76
glm::vec3 ad_SUB_orgEnemyTarget ()
{
	QCPP_ENTERF(10095, 2);
	// if (!self.enemy) return ad_VEC_ORIGIN;
	if (!E(G->self)->enemy)
	{
		return QRET(G->VEC_ORIGIN_);
	}
	// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (self.enemy.state == ad_STATE_ON) return self.enemy.enemy.origin;
		if (E(E(G->self)->enemy)->state == G->TRUE_)
		{
			return QRET(E(E(E(G->self)->enemy)->enemy)->origin);
		}
		// else return self.enemy.origin;
		return QRET(E(E(G->self)->enemy)->origin);
	}
	// else return self.enemy.origin;
	return QRET(E(E(G->self)->enemy)->origin);
}

// ad/ad_ai_enemytarget.qc:89
int ad_SUB_entEnemyTarget ()
{
	QCPP_ENTERF(10096, 2);
	// if (!self.enemy) return world;
	if (!E(G->self)->enemy)
	{
		return QRET(G->world);
	}
	// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (self.enemy.state == ad_STATE_ON) return self.enemy.enemy;
		if (E(E(G->self)->enemy)->state == G->TRUE_)
		{
			return QRET(E(E(G->self)->enemy)->enemy);
		}
		// else return self.enemy;
		return QRET(E(G->self)->enemy);
	}
	// else return self.enemy;
	return QRET(E(G->self)->enemy);
}

// ad/ad_ai_enemytarget.qc:102
float ad_SUB_EnemyTarget ()
{
	QCPP_ENTERF(10097, 2);
	// if (!self.enemy) return -1;
	if (!E(G->self)->enemy)
	{
		return QRET(-1.0f);
	}
	// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) {
	if (E(E(G->self)->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (self.enemy.state == ad_STATE_ON) return ad_TRUE;
		if (E(E(G->self)->enemy)->state == G->TRUE_)
		{
			return QRET(G->TRUE_);
		}
		// else return ad_FALSE;
		return QRET(0.0f);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_enemytarget.qc:116
void ad_SUB_switchEnemyTarget ()
{
	QCPP_ENTERF(10098, 4);
	// if (self.ad_enemytarget.ad_classtype != ad_CT_ENEMYTARGET) return;
	if (E(E(G->self)->ad_enemytarget)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_enemytarget.state = ad_STATE_OFF;
	QSETF(E(G->self)->ad_enemytarget, fld::state, 467196, G->VR_ATT_DAGGER_);
	// self.enemy = self.ad_enemytarget.enemy;
	QSETI(G->self, fld::enemy, 467200, E(E(G->self)->ad_enemytarget)->enemy);
	// self.ad_enemytargetlock = time + 2;
	QSETF(G->self, fld::ad_enemytargetlock, 467203, G->time + 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_enemytarget.qc:130
void ad_SUB_removeEnemyTarget (int ad_targ)
{
	QCPP_ENTERF(10099, 4);
	// if (ad_targ.ad_enemytarget.ad_classtype != ad_CT_ENEMYTARGET) return;
	if (E(E(ad_targ)->ad_enemytarget)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.ad_enemytarget.state = ad_STATE_OFF;
	QSETF(E(ad_targ)->ad_enemytarget, fld::state, 467212, G->VR_ATT_DAGGER_);
	// ad_targ.ad_enemytarget.think = ad_SUB_Remove;
	QSETI(E(ad_targ)->ad_enemytarget, fld::think, 467215, G->ad_SUB_Remove);
	// ad_targ.ad_enemytarget.nextthink = time + 0.1;
	QSETF(E(ad_targ)->ad_enemytarget, fld::nextthink, 467219, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_enemytarget.qc:140
void ad_SUB_updateEnemyTarget ()
{
	QCPP_ENTERF(10100, 4);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.owner.health < 1) {
	if (E(E(G->self)->owner)->health < 1.0f)
	{
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 467226, G->VR_ATT_DAGGER_);
		// self.think = ad_SUB_Remove;
		QSETI(G->self, fld::think, 467228, G->ad_SUB_Remove);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 467231, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.enemy.health < 1) {
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 467238, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_STATE_ON) {
	if (E(G->self)->state == G->TRUE_)
	{
		// if (self.waitmin < time && self.wait > 0) {
		t0 = QI(E(G->self)->waitmin < G->time);
		if (t0)
		{
			t1 = QI(E(G->self)->wait > 0.0f);
		}
		if (QF(t0) && QF(t1))
		{
			// self.waitmin = time + self.wait + random()*self.wait;
			t0 = QI(G->time + E(G->self)->wait);
			F(OFS_RETURN) = qbi::random();
			t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->wait));
			QSETF(G->self, fld::waitmin, 467257, QF(t0));
			// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_FALSE);
			F(OFS_PARM0) = QF(qc::ad_SUB_entEnemyTarget());
			F(OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL(467262, 2, qct::ad_range_distance);
			QSETF(G->self, fld::ad_enemydist, 467263, F(OFS_RETURN));
			// if (self.ad_enemydist < ad_MONAI_ABOVEMELEE) self.view_ofs_z = self.height;
			if (E(G->self)->ad_enemydist < G->TOOCLOSE_CHARMER_DISTANCE_)
			{
				t1 = QCPP_ADDRESS(G->self, fld::view_ofs_z, 467269);
				QCPP_STOREP(t1, QI(E(G->self)->height));
				// else self.view_ofs_z = (self.height*0.25) + ((self.height*0.75) * random());
			}
			else
			{
				t0 = QI(E(G->self)->height * 0.25f);
				t1 = QI(E(G->self)->height * 0.75f);
				t1 = QI(QF(t1) * qbi::random());
				t0 = QI(QF(t0) + QF(t1));
				t1 = QCPP_ADDRESS(G->self, fld::view_ofs_z, 467279);
				QCPP_STOREP(t1, t0);
				// self.lip = pointcontents(self.enemy.origin + self.view_ofs);
			}
		}
		QBUILTIN(qb::pointcontents, E(E(G->self)->enemy)->origin + E(G->self)->view_ofs);
		QSETF(G->self, fld::lip, 467286, F(OFS_RETURN));
		// if (self.lip == ad_CONTENT_SOLID || self.lip == ad_CONTENT_SKY) {
		t0 = QI(E(G->self)->lip == G->CONTENT_SOLID_);
		if (!t0)
		{
			t1 = QI(E(G->self)->lip == G->CONTENT_SKY_);
		}
		if (QF(t0) || QF(t1))
		{
			// traceline(self.enemy.origin, self.enemy.origin + self.view_ofs, ad_TRUE, self);
			QBUILTIN(qb::traceline, E(E(G->self)->enemy)->origin, E(E(G->self)->enemy)->origin + E(G->self)->view_ofs, G->TRUE_, G->self);
			// setorigin(self,trace_endpos);
			QBUILTIN(qb::setorigin, G->self, G->trace_endpos);
			// else setorigin(self, self.enemy.origin + self.view_ofs);
		}
		else
		{
			QBUILTIN(qb::setorigin, G->self, E(E(G->self)->enemy)->origin + E(G->self)->view_ofs);
			// self.think = ad_SUB_updateEnemyTarget;
		}
		QSETI(G->self, fld::think, 467316, G->ad_SUB_updateEnemyTarget);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 467319, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_enemytarget.qc:179
float ad_SUB_setupEnemyTarget (int ad_targ, float ad_zoffset, float ad_rndtimer)
{
	QCPP_ENTERF(10101, 3);
	float t0;
	int t1;
	// if (ad_targ.movetype == ad_MOVETYPE_FLY) return ad_FALSE;
	if (E(ad_targ)->movetype == G->AID_LAVA_NAILS_)
	{
		return QRET(0.0f);
	}
	// if (self.ad_enemytargetlock > time) {
	if (E(G->self)->ad_enemytargetlock > G->time)
	{
		// if (!self.ad_enemytarget) return ad_FALSE;
		if (!E(G->self)->ad_enemytarget)
		{
			return QRET(0.0f);
		}
		// self.ad_enemytarget.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_enemytarget, fld::state, 467333, G->VR_ATT_DAGGER_);
		// self.enemy = self.ad_enemytarget.enemy;
		QSETI(G->self, fld::enemy, 467337, E(E(G->self)->ad_enemytarget)->enemy);
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// if (!self.ad_enemytarget) {
	if (!E(G->self)->ad_enemytarget)
	{
		// self.ad_enemytarget = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_enemytarget, 467343, I(OFS_RETURN));
		// self.ad_enemytarget.owner = self;
		QSETI(E(G->self)->ad_enemytarget, fld::owner, 467346, G->self);
		// self.ad_enemytarget.ad_classtype = ad_CT_ENEMYTARGET;
		t1 = QCPP_ADDRESS(E(G->self)->ad_enemytarget, fld::ad_classtype, 467349);
		QCPP_STOREP(t1, QI(G->VR_GRENSHOT_KNOCK_MIN_));
		// if (ad_developer > 0 && !ad_query_configflag(ad_SVR_DEVHELPER)) {
		t0 = G->ad_developer > 0.0f;
		if (QI(t0))
		{
			t1 = QI(!qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
		}
		if (t0 && QF(t1))
		{
			// self.ad_enemytarget.mdl = ad_MODEL_BROKEN;
			QSETI(E(G->self)->ad_enemytarget, fld::mdl, 467359, G->ad_MODEL_BROKEN);
			// self.ad_enemytarget.skin = ad_SPNMARK_PURPLE;
			QSETF(E(G->self)->ad_enemytarget, fld::skin, 467362, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// setmodel(self.ad_enemytarget, self.ad_enemytarget.mdl);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_enemytarget), QF(E(E(G->self)->ad_enemytarget)->mdl));
		}
		// setsize (self.ad_enemytarget, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_enemytarget), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_enemytarget.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_enemytarget, fld::movetype, 467373, 0.0f);
		// self.ad_enemytarget.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_enemytarget, fld::solid, 467376, 0.0f);
		// self.ad_enemytarget.health = ad_LARGE_TIMER;
		QSETF(E(G->self)->ad_enemytarget, fld::health, 467379, G->ad_LARGE_TIMER);
		// self.ad_enemytarget.takedamage = ad_DAMAGE_YES;
		QSETF(E(G->self)->ad_enemytarget, fld::takedamage, 467382, G->TRUE_);
	}
	// if (ad_targ.flags & ad_FL_MONSTER) self.ad_enemytarget.wait = 0;
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(E(G->self)->ad_enemytarget, fld::wait, 467389, 0.0f);
		// else if (self.ad_bossflag) self.ad_enemytarget.wait = 0;
	}
	else if (E(G->self)->ad_bossflag != 0.0f)
	{
		QSETF(E(G->self)->ad_enemytarget, fld::wait, 467396, 0.0f);
		// else self.ad_enemytarget.wait = ad_rndtimer;
	}
	else
	{
		QSETF(E(G->self)->ad_enemytarget, fld::wait, 467400, ad_rndtimer);
		// self.ad_enemytarget.state = ad_STATE_ON;
	}
	QSETF(E(G->self)->ad_enemytarget, fld::state, 467403, G->TRUE_);
	// self.ad_enemytarget.height = self.ad_enemytarget.view_ofs_z = ad_zoffset;
	t0 = QF(E(G->self)->ad_enemytarget);
	QSETF(E(G->self)->ad_enemytarget, fld::view_ofs_z, 467407, ad_zoffset);
	QSETF(QI(t0), fld::height, 467409, ad_zoffset);
	// self.ad_enemytarget.enemy = ad_targ;
	QSETI(E(G->self)->ad_enemytarget, fld::enemy, 467412, ad_targ);
	// self.ad_enemytarget.think = ad_SUB_updateEnemyTarget;
	QSETI(E(G->self)->ad_enemytarget, fld::think, 467415, G->ad_SUB_updateEnemyTarget);
	// self.ad_enemytarget.nextthink = time + 0.1;
	QSETF(E(G->self)->ad_enemytarget, fld::nextthink, 467419, G->time + 0.100000001f);
	// return ad_TRUE;
	return QRET(G->TRUE_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SUB_takedEnemyTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_takedEnemyTarget ();
}
void ad_SUB_flagsEnemyTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_flagsEnemyTarget (F(OFS_PARM0));
}
void ad_SUB_angEnemyTarget ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_SUB_angEnemyTarget ();
	QSETV(OFS_RETURN, r);
}
void ad_SUB_healthEnemyTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_healthEnemyTarget ();
}
void ad_SUB_orgEnemyTarget ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_SUB_orgEnemyTarget ();
	QSETV(OFS_RETURN, r);
}
void ad_SUB_entEnemyTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget ();
}
void ad_SUB_EnemyTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_EnemyTarget ();
}
void ad_SUB_switchEnemyTarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_switchEnemyTarget ();
	QCPP_DONEG();
}
void ad_SUB_removeEnemyTarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_removeEnemyTarget (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_SUB_updateEnemyTarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_SUB_updateEnemyTarget ();
	QCPP_DONEG();
}
void ad_SUB_setupEnemyTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_setupEnemyTarget (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
} // namespace qct
