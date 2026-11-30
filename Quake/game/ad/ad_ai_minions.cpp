// ad_ai_minions.cpp -- the game code of QuakeC's ad/ad_ai_minions.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_mon_scorpion.h"
#include "decls/ad_mon_spider.h"
#include "decls/ad_mon_voreling.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_minion_active = 3581;
constexpr int ad_minion_count = 3855;
constexpr int ad_minion_trigger = 3857;
constexpr int ad_minion_maxcount = 3856;
constexpr int ad_minion_maxtrigger = 3858;
constexpr int ad_minion_baseattack = 3854;
constexpr int ad_minion_throwspeed = 3860;
constexpr int ad_minion_throwextra = 3861;
constexpr int ad_minion_throwside = 3862;
constexpr int aflag = 517;
constexpr int ad_minion_test = 3863;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int flags = 76;
constexpr int touch = 42;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1frame = 3791;
constexpr int max_health = 79;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_gibbed = 3232;
constexpr int ad_attack_finished = 3034;
constexpr int state = 529;
constexpr int takedamage = 59;
constexpr int velocity = 16;
constexpr int oldorigin = 13;
constexpr int origin_z = 12;
constexpr int origin = 10;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int pointcontents = 36;
constexpr int findradius = 20;
constexpr int droptofloor = 30;
constexpr int traceline = 15;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_minions.qc:35
void ad_setup_minionsupport ()
{
	QCPP_ENTERF(10206, 8);
	// self.ad_minion_active = ad_TRUE;
	QSETF(G->self, fld::ad_minion_active, 473053, G->TRUE_);
	// self.ad_minion_count = 0;
	QSETF(G->self, fld::ad_minion_count, 473055, 0.0f);
	// self.ad_minion_trigger = 0;
	QSETF(G->self, fld::ad_minion_trigger, 473057, 0.0f);
	// if (!self.ad_minion_maxcount) self.ad_minion_maxcount = ad_MIN_MAXACTIVE;
	if (!QI(E(G->self)->ad_minion_maxcount))
	{
		QSETF(G->self, fld::ad_minion_maxcount, 473061, G->AID_LAVA_NAILS_);
	}
	// if (!self.ad_minion_maxtrigger) self.ad_minion_maxtrigger = ad_MIN_MAXTRIGGER;
	if (!QI(E(G->self)->ad_minion_maxtrigger))
	{
		QSETF(G->self, fld::ad_minion_maxtrigger, 473065, G->AID_LAVA_NAILS_);
	}
	// if (!self.ad_minion_baseattack) self.ad_minion_baseattack = ad_TRUE;
	if (!QI(E(G->self)->ad_minion_baseattack))
	{
		QSETF(G->self, fld::ad_minion_baseattack, 473069, G->TRUE_);
	}
	// if (!self.ad_minion_throwspeed) self.ad_minion_throwspeed = ad_MIN_THROWSPD;
	if (!QI(E(G->self)->ad_minion_throwspeed))
	{
		QSETF(G->self, fld::ad_minion_throwspeed, 473073, G->MAX_CHARMER_DISTANCE_);
	}
	// if (!self.ad_minion_throwextra) self.ad_minion_throwextra = ad_MIN_THROWRND;
	if (!QI(E(G->self)->ad_minion_throwextra))
	{
		QSETF(G->self, fld::ad_minion_throwextra, 473077, G->MG3_BASE_HEALTH_);
	}
	// if (!self.ad_minion_throwside) self.ad_minion_throwside = ad_MIN_THROWSIDE;
	if (!QI(E(G->self)->ad_minion_throwside))
	{
		QSETF(G->self, fld::ad_minion_throwside, 473081, G->MG3_BASE_HEALTH_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_minions.qc:56
void ad_update_minioncount (int ad_msource, float ad_countupd)
{
	QCPP_ENTERF(10207, 2);
	// if (!ad_msource.ad_minion_active) return;
	if (!QI(E(ad_msource)->ad_minion_active))
	{
		QCPP_LEAVE(); return;
	}
	// ad_msource.ad_minion_count = ad_msource.ad_minion_count + ad_countupd;
	QSETF(ad_msource, fld::ad_minion_count, 473089, E(ad_msource)->ad_minion_count + ad_countupd);
	// if (ad_msource.ad_minion_count < 0) ad_msource.ad_minion_count = 0;
	if (E(ad_msource)->ad_minion_count < 0.0f)
	{
		QSETF(ad_msource, fld::ad_minion_count, 473094, 0.0f);
	}
	// if (ad_msource.ad_minion_count > ad_msource.ad_minion_maxcount)
	if (E(ad_msource)->ad_minion_count > E(ad_msource)->ad_minion_maxcount)
	{
		// ad_msource.ad_minion_count = ad_msource.ad_minion_maxcount;
		QSETF(ad_msource, fld::ad_minion_count, 473101, E(ad_msource)->ad_minion_maxcount);
	}
	// if (ad_countupd > 0) {
	if (ad_countupd > 0.0f)
	{
		// ad_msource.ad_minion_trigger = ad_msource.ad_minion_trigger + ad_countupd;
		QSETF(ad_msource, fld::ad_minion_trigger, 473107, E(ad_msource)->ad_minion_trigger + ad_countupd);
		// if (ad_msource.ad_minion_trigger >= ad_msource.ad_minion_maxtrigger) {
		if (E(ad_msource)->ad_minion_trigger >= E(ad_msource)->ad_minion_maxtrigger)
		{
			// ad_msource.ad_minion_trigger = 0;
			QSETF(ad_msource, fld::ad_minion_trigger, 473113, 0.0f);
			// if (ad_msource.ad_miniontarget != "") {
			if (QI(QCPP_SNE(E(ad_msource)->ad_miniontarget, QSTR(53425, ""))))
			{
				// ad_trigger_strs(ad_msource.ad_miniontarget, ad_msource);
				qc::ad_trigger_strs(QI(QF(E(ad_msource)->ad_miniontarget)), ad_msource);
			}
			// };
		}
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_minions.qc:81
float ad_query_minionactive (int ad_msource)
{
	QCPP_ENTERF(10208, 2);
	// if (!ad_msource.ad_minion_active) return ad_NEGATIVE;
	if (!QI(E(ad_msource)->ad_minion_active))
	{
		return QRET(G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (ad_msource.ad_minion_count < ad_msource.ad_minion_maxcount) return ad_TRUE;
	if (E(ad_msource)->ad_minion_count < E(ad_msource)->ad_minion_maxcount)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_minions.qc:93
void ad_delete_minionspace ()
{
	QCPP_ENTERF(10209, 2);
	// void() ad_delete_minionspace = { if (self.ad_minion_test) ad_entity_remove(self.ad_minion_test,0.1); }
	if (E(G->self)->ad_minion_test)
	{
		qc::ad_entity_remove(QI(QF(E(G->self)->ad_minion_test)), 0.100000001f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_minions.qc:94
void ad_touch_minionspace ()
{
	QCPP_ENTERF(10210, 4);
	// void() ad_touch_minionspace = { if (other.flags & ad_FL_CLIENT) self.aflag = ad_TRUE; };
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETF(G->self, fld::aflag, 473141, G->TRUE_);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_minions.qc:100
void ad_setup_minionspace (glm::vec3 ad_org, glm::vec3 ad_minspace, glm::vec3 ad_maxspace)
{
	QCPP_ENTERF(10211, 2);
	int t0;
	// if (!self.ad_minion_test) self.ad_minion_test = spawn();
	if (!E(G->self)->ad_minion_test)
	{
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_minion_test, 473147, I(OFS_RETURN));
	}
	// self.ad_minion_test.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_minion_test, fld::movetype, 473150, 0.0f);
	// self.ad_minion_test.solid = ad_SOLID_TRIGGER;
	QSETF(E(G->self)->ad_minion_test, fld::solid, 473153, G->TRUE_);
	// setmodel(self.ad_minion_test, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_minion_test), G->ad_MODEL_EMPTY);
	// self.ad_minion_test.skin = self.ad_minion_test.frame = 0;
	t0 = E(G->self)->ad_minion_test;
	QSETF(E(G->self)->ad_minion_test, fld::frame, 473160, 0.0f);
	QSETF(t0, fld::skin, 473162, 0.0f);
	// self.ad_minion_test.flags = 0;
	QSETF(E(G->self)->ad_minion_test, fld::flags, 473165, 0.0f);
	// setorigin(self.ad_minion_test, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_minion_test), ad_org);
	// setsize (self.ad_minion_test, ad_minspace, ad_maxspace);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_minion_test), ad_minspace, ad_maxspace);
	// self.ad_minion_test.touch = ad_touch_minionspace;
	QSETI(E(G->self)->ad_minion_test, fld::touch, 473175, G->ad_touch_minionspace);
	// self.ad_minion_test.aflag = ad_FALSE;
	QSETF(E(G->self)->ad_minion_test, fld::aflag, 473178, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_minions.qc:119
float ad_test_minionspace ()
{
	QCPP_ENTERF(10212, 2);
	// if (!self.ad_minion_test) return ad_FALSE;
	if (!E(G->self)->ad_minion_test)
	{
		return QRET(0.0f);
	}
	// if (pointcontents(self.ad_minion_test.origin) != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, E(E(G->self)->ad_minion_test)->origin);
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return QRET(0.0f);
	}
	// if (pointcontents(self.ad_minion_test.origin+'-16 -16 -24') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, E(E(G->self)->ad_minion_test)->origin + glm::vec3(-16.0f, -16.0f, -24.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return QRET(0.0f);
	}
	// if (pointcontents(self.ad_minion_test.origin+'16 16 40') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, E(E(G->self)->ad_minion_test)->origin + glm::vec3(16.0f, 16.0f, 40.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return QRET(0.0f);
	}
	// self.ad_minion_test.touch = ad_SUB_Null;
	QSETI(E(G->self)->ad_minion_test, fld::touch, 473205, G->ad_SUB_Null);
	// if (self.ad_minion_test.aflag == ad_TRUE) return ad_FALSE;
	if (E(E(G->self)->ad_minion_test)->aflag == G->TRUE_)
	{
		return QRET(0.0f);
	}
	// else return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_ai_minions.qc:138
float ad_find_minionspace (glm::vec3 ad_org)
{
	QCPP_ENTERF(10213, 2);
	float ad_foundclient;
	int ad_minstuff;
	// if (pointcontents(ad_org) != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, ad_org);
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return QRET(0.0f);
	}
	// if (pointcontents(ad_org+'-16 -16 -24') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, ad_org + glm::vec3(-16.0f, -16.0f, -24.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return QRET(0.0f);
	}
	// if (pointcontents(ad_org+'16 16 40') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, ad_org + glm::vec3(16.0f, 16.0f, 40.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return QRET(0.0f);
	}
	// ad_foundclient = ad_TRUE;
	ad_foundclient = G->TRUE_;
	// ad_minstuff = findradius(ad_org, ad_MONAI_RANGESUMMON);
	ad_minstuff = QBUILTINI(qb::findradius, ad_org, G->VR_HANDGUARD_MAIN_);
	// while (ad_minstuff) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_minstuff) break;
		// if (ad_minstuff.flags & ad_FL_CLIENT) {
		if ((float)((int)E(ad_minstuff)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_foundclient = ad_FALSE;
			ad_foundclient = G->cVR_OffHand;
			// ad_minstuff = world;
			ad_minstuff = G->world;
		}
		// ad_minstuff = ad_minstuff.chain;
		ad_minstuff = E(ad_minstuff)->chain;
	}
	// }
	// return ad_foundclient;
	return QRET(ad_foundclient);
}

// ad/ad_ai_minions.qc:173
void ad_Explode_Egg ()
{
	QCPP_ENTERF(10214, 3);
	float t0;
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// if (self.ad_classgroup == ad_CT_MONWRAITH) self.ad_gib1mdl = ad_MODEL_PROJ_WSHELL;
	if (E(G->self)->ad_classgroup == G->ad_CT_MONWRAITH)
	{
		QSETI(G->self, fld::ad_gib1mdl, 473249, G->ad_MODEL_PROJ_WSHELL);
		// else if (self.ad_classgroup == ad_CT_MONSHAL) self.ad_gib1mdl = ad_MODEL_PROJ_SSHELL;
	}
	else if (E(G->self)->ad_classgroup == G->ad_CT_MONSHAL)
	{
		QSETI(G->self, fld::ad_gib1mdl, 473255, G->ad_MODEL_PROJ_SSHELL);
	}
	// self.ad_gib1frame = 9;
	QSETF(G->self, fld::ad_gib1frame, 473257, 9.0f);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 473259, G->CONTENT_WATER_);
	// ad_ThrowGib(11,rint(2+random()*4));
	t0 = qbi::random() * 4.0f;
	F(OFS_RETURN) = qbi::rint(2.0f + t0);
	qc::ad_ThrowGib(11.0f, F(OFS_RETURN));
	// self.think = ad_SUB_Remove;
	QSETI(G->self, fld::think, 473268, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 473271, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_minions.qc:192
void ad_Hatch_Egg ()
{
	QCPP_ENTERF(10215, 3);
	float t0;
	int t1;
	// if (self.state == ad_STATE_DISABLED) return;
	if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_touchedvoid) return;
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// self.ad_gibbed = ad_TRUE;
		QSETF(G->self, fld::ad_gibbed, 473284, G->TRUE_);
		// self.ad_attack_finished = time + 6;
		QSETF(G->self, fld::ad_attack_finished, 473287, G->time + 6.0f);
	}
	// if (self.ad_attack_finished < time) {
	if (E(G->self)->ad_attack_finished < G->time)
	{
		// self.state = ad_STATE_DISABLED;
		QSETF(G->self, fld::state, 473292, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.think = ad_Explode_Egg;
		QSETI(G->self, fld::think, 473294, G->ad_Explode_Egg);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 473297, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 473300, G->ad_SUB_Null);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 473302, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 473304, 0.0f);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 473306, glm::vec3(0.0f, 0.0f, 0.0f));
	// setsize (self, ad_VEC_HULLT_MIN, ad_VEC_HULLT_MAX);
	QBUILTIN(qb::setsize, G->self, G->ad_VEC_HULLT_MIN, G->ad_VEC_HULLT_MAX);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 473312, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 473314, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 473317, E(G->self)->origin);
	// self.origin_z = self.origin_z + 8;
	t1 = QCPP_ADDRESS(G->self, fld::origin_z, 473321);
	QCPP_STOREP(t1, QI(E(G->self)->origin.z + 8.0f));
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if (!ad_walkmove(0,0) || pointcontents(self.origin) == ad_CONTENT_SOLID) {
	t0 = !qc::ad_walkmove(0.0f, 0.0f);
	if (!QI(t0))
	{
		QBUILTIN(qb::pointcontents, E(G->self)->origin);
		t1 = QI(F(OFS_RETURN) == G->CONTENT_SOLID_);
	}
	if (t0 || QF(t1))
	{
		// self.origin = self.oldorigin;
		QSETV3(G->self, fld::origin, 473335, E(G->self)->oldorigin);
		// self.think = ad_Hatch_Egg;
		QSETI(G->self, fld::think, 473337, G->ad_Hatch_Egg);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 473342, t0);
		// self.solid = ad_SOLID_NOT;  // turn off again
		QSETF(G->self, fld::solid, 473344, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_DISABLED;
	QSETF(G->self, fld::state, 473347, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// traceline (self.origin+'0 0 128', self.origin-'0 0 256', ad_TRUE, world);
	QBUILTIN(qb::traceline, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 128.0f), E(G->self)->origin - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, G->world);
	// self.oldorigin = trace_endpos + '0 0 32';
	QSETV3(G->self, fld::oldorigin, 473359, G->trace_endpos + glm::vec3(0.0f, 0.0f, 32.0f));
	// if (self.owner.ad_classtype == ad_CT_MONWRAITH) {
	if (E(E(G->self)->owner)->ad_classtype == G->ad_CT_MONWRAITH)
	{
		// if (self.owner.spawnflags & ad_MON_WRAITH_SCORPIONS) ad_minion_scorpion(self.oldorigin, self.enemy);
		if ((float)((int)E(E(G->self)->owner)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::ad_minion_scorpion(E(G->self)->oldorigin, QI(QF(E(G->self)->enemy)));
			// else ad_minion_spider(self.oldorigin, self.enemy);
		}
		else
		{
			qc::ad_minion_spider(E(G->self)->oldorigin, QI(QF(E(G->self)->enemy)));
			// else if (self.owner.ad_classtype == ad_CT_MONSHAL) ad_minion_voreling(self.oldorigin, self.enemy);
		}
	}
	else if (E(E(G->self)->owner)->ad_classtype == G->ad_CT_MONSHAL)
	{
		qc::ad_minion_voreling(E(G->self)->oldorigin, QI(QF(E(G->self)->enemy)));
	}
	// self.think = ad_Explode_Egg;
	QSETI(G->self, fld::think, 473385, G->ad_Explode_Egg);
	// self.nextthink = time + 0.4;
	QSETF(G->self, fld::nextthink, 473388, G->time + 0.400000006f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_minions.qc:259
void ad_Create_Egg (glm::vec3 ad_eggofs)
{
	QCPP_ENTERF(10216, 3);
	float ad_egg_speed, t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_eggofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_eggofs);
	// ad_egg_speed = self.ad_minion_throwspeed + (random() * self.ad_minion_throwextra);
	t0 = E(G->self)->ad_minion_throwspeed;
	F(OFS_RETURN) = qbi::random();
	ad_egg_speed = t0 + (F(OFS_RETURN) * E(G->self)->ad_minion_throwextra);
	// ad_dir = (v_forward * ad_egg_speed) + (v_right * (ad_crandom()*self.ad_minion_throwside));
	v0 = G->v_forward * ad_egg_speed;
	F(OFS_RETURN) = qc::ad_crandom();
	ad_dir = v0 + (G->v_right * (F(OFS_RETURN) * E(G->self)->ad_minion_throwside));
	// ad_Launch_Grenade(ad_org,ad_dir,'0 0 0',ad_CT_PROJ_MEGG);
	qc::ad_Launch_Grenade(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_MEGG);
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_setup_minionsupport ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_minionsupport ();
	QCPP_DONEG();
}
void ad_update_minioncount ()
{
	float *const qg = qcvm->globals;
	qc::ad_update_minioncount (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_query_minionactive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_query_minionactive (I(OFS_PARM0));
}
void ad_delete_minionspace ()
{
	float *const qg = qcvm->globals;
	qc::ad_delete_minionspace ();
	QCPP_DONEG();
}
void ad_touch_minionspace ()
{
	float *const qg = qcvm->globals;
	qc::ad_touch_minionspace ();
	QCPP_DONEG();
}
void ad_setup_minionspace ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_minionspace (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void ad_test_minionspace ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_test_minionspace ();
}
void ad_find_minionspace ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_find_minionspace (QV(OFS_PARM0));
}
void ad_Explode_Egg ()
{
	float *const qg = qcvm->globals;
	qc::ad_Explode_Egg ();
	QCPP_DONEG();
}
void ad_Hatch_Egg ()
{
	float *const qg = qcvm->globals;
	qc::ad_Hatch_Egg ();
	QCPP_DONEG();
}
void ad_Create_Egg ()
{
	float *const qg = qcvm->globals;
	qc::ad_Create_Egg (QV(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
