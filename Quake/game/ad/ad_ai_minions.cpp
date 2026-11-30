// ad_ai_minions.cpp -- the game code of QuakeC's ad/ad_ai_minions.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_mon_scorpion.h"
#include "decls/ad_mon_spider.h"
#include "decls/ad_mon_voreling.h"
#include "gview/ad/ad_ai_minions.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_setup_minionsupport = 10206;
constexpr int ad_update_minioncount = 10207;
constexpr int ad_query_minionactive = 10208;
constexpr int ad_delete_minionspace = 10209;
constexpr int ad_touch_minionspace = 10210;
constexpr int ad_setup_minionspace = 10211;
constexpr int ad_test_minionspace = 10212;
constexpr int ad_find_minionspace = 10213;
constexpr int ad_Explode_Egg = 10214;
constexpr int ad_Hatch_Egg = 10215;
constexpr int ad_Create_Egg = 10216;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_ai_minions.qc:35
void ad_setup_minionsupport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_minionsupport, 8);
	const Ent self = game::self ();
	// self.ad_minion_active = ad_TRUE;
	self.set (&qfields::ad_minion_active, G->TRUE_);
	// self.ad_minion_count = 0;
	self.set (&qfields::ad_minion_count, 0.0f);
	// self.ad_minion_trigger = 0;
	self.set (&qfields::ad_minion_trigger, 0.0f);
	// if (!self.ad_minion_maxcount) self.ad_minion_maxcount = ad_MIN_MAXACTIVE;
	if (!QI(self->ad_minion_maxcount))
	{
		self.set (&qfields::ad_minion_maxcount, G->AID_LAVA_NAILS_);
	}
	// if (!self.ad_minion_maxtrigger) self.ad_minion_maxtrigger = ad_MIN_MAXTRIGGER;
	if (!QI(self->ad_minion_maxtrigger))
	{
		self.set (&qfields::ad_minion_maxtrigger, G->AID_LAVA_NAILS_);
	}
	// if (!self.ad_minion_baseattack) self.ad_minion_baseattack = ad_TRUE;
	if (!QI(self->ad_minion_baseattack))
	{
		self.set (&qfields::ad_minion_baseattack, G->TRUE_);
	}
	// if (!self.ad_minion_throwspeed) self.ad_minion_throwspeed = ad_MIN_THROWSPD;
	if (!QI(self->ad_minion_throwspeed))
	{
		self.set (&qfields::ad_minion_throwspeed, G->MAX_CHARMER_DISTANCE_);
	}
	// if (!self.ad_minion_throwextra) self.ad_minion_throwextra = ad_MIN_THROWRND;
	if (!QI(self->ad_minion_throwextra))
	{
		self.set (&qfields::ad_minion_throwextra, G->MG3_BASE_HEALTH_);
	}
	// if (!self.ad_minion_throwside) self.ad_minion_throwside = ad_MIN_THROWSIDE;
	if (!QI(self->ad_minion_throwside))
	{
		self.set (&qfields::ad_minion_throwside, G->MG3_BASE_HEALTH_);
	}
	// };
}

// ad/ad_ai_minions.qc:56
void ad_update_minioncount (int ad_msource, float ad_countupd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_minioncount, 2);
	// if (!ad_msource.ad_minion_active) return;
	if (!QI(E(ad_msource)->ad_minion_active))
	{
		return;
	}
	// ad_msource.ad_minion_count = ad_msource.ad_minion_count + ad_countupd;
	Ent (ad_msource).set (&qfields::ad_minion_count, E(ad_msource)->ad_minion_count + ad_countupd);
	// if (ad_msource.ad_minion_count < 0) ad_msource.ad_minion_count = 0;
	if (E(ad_msource)->ad_minion_count < 0.0f)
	{
		Ent (ad_msource).set (&qfields::ad_minion_count, 0.0f);
	}
	// if (ad_msource.ad_minion_count > ad_msource.ad_minion_maxcount)
	if (E(ad_msource)->ad_minion_count > E(ad_msource)->ad_minion_maxcount)
	{
		// ad_msource.ad_minion_count = ad_msource.ad_minion_maxcount;
		Ent (ad_msource).set (&qfields::ad_minion_count, E(ad_msource)->ad_minion_maxcount);
	}
	// if (ad_countupd > 0) {
	if (ad_countupd > 0.0f)
	{
		// ad_msource.ad_minion_trigger = ad_msource.ad_minion_trigger + ad_countupd;
		Ent (ad_msource).set (&qfields::ad_minion_trigger, E(ad_msource)->ad_minion_trigger + ad_countupd);
		// if (ad_msource.ad_minion_trigger >= ad_msource.ad_minion_maxtrigger) {
		if (E(ad_msource)->ad_minion_trigger >= E(ad_msource)->ad_minion_maxtrigger)
		{
			// ad_msource.ad_minion_trigger = 0;
			Ent (ad_msource).set (&qfields::ad_minion_trigger, 0.0f);
			// if (ad_msource.ad_miniontarget != "") {
			if (QI(QCPP_SNE(E(ad_msource)->ad_miniontarget, QSTR(53425, ""))))
			{
				// ad_trigger_strs(ad_msource.ad_miniontarget, ad_msource);
				qc::ad_trigger_strs(QI(E(ad_msource)->ad_miniontarget.bits ()), ad_msource);
			}
			// };
		}
	}
}

// ad/ad_ai_minions.qc:81
float ad_query_minionactive (int ad_msource)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_minionactive, 2);
	// if (!ad_msource.ad_minion_active) return ad_NEGATIVE;
	if (!QI(E(ad_msource)->ad_minion_active))
	{
		return G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	// if (ad_msource.ad_minion_count < ad_msource.ad_minion_maxcount) return ad_TRUE;
	if (E(ad_msource)->ad_minion_count < E(ad_msource)->ad_minion_maxcount)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_minions.qc:93
void ad_delete_minionspace ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_delete_minionspace, 2);
	const Ent self = game::self ();
	// void() ad_delete_minionspace = { if (self.ad_minion_test) ad_entity_remove(self.ad_minion_test,0.1); }
	if (self->ad_minion_test)
	{
		qc::ad_entity_remove(QI(self->ad_minion_test.bits ()), 0.100000001f);
	}
}

// ad/ad_ai_minions.qc:94
void ad_touch_minionspace ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_touch_minionspace, 4);
	const Ent self = game::self ();
	// void() ad_touch_minionspace = { if (other.flags & ad_FL_CLIENT) self.aflag = ad_TRUE; };
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::aflag, G->TRUE_);
	}
}

// ad/ad_ai_minions.qc:100
void ad_setup_minionspace (glm::vec3 ad_org, glm::vec3 ad_minspace, glm::vec3 ad_maxspace)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_minionspace, 2);
	const Ent self = game::self ();
	int t0;
	// if (!self.ad_minion_test) self.ad_minion_test = spawn();
	if (!self->ad_minion_test)
	{
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_minion_test, Ent (I(OFS_RETURN)));
	}
	// self.ad_minion_test.movetype = ad_MOVETYPE_NONE;
	Ent (self->ad_minion_test).set (&qfields::movetype, 0.0f);
	// self.ad_minion_test.solid = ad_SOLID_TRIGGER;
	Ent (self->ad_minion_test).set (&qfields::solid, G->TRUE_);
	// setmodel(self.ad_minion_test, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, self->ad_minion_test.bits (), G->ad_MODEL_EMPTY);
	// self.ad_minion_test.skin = self.ad_minion_test.frame = 0;
	t0 = self->ad_minion_test.ofs ();
	Ent (self->ad_minion_test).set (&qfields::frame, 0.0f);
	Ent (t0).set (&qfields::skin, 0.0f);
	// self.ad_minion_test.flags = 0;
	Ent (self->ad_minion_test).set (&qfields::flags, 0.0f);
	// setorigin(self.ad_minion_test, ad_org);
	QBUILTIN(qb::setorigin, self->ad_minion_test.bits (), ad_org);
	// setsize (self.ad_minion_test, ad_minspace, ad_maxspace);
	QBUILTIN(qb::setsize, self->ad_minion_test.bits (), ad_minspace, ad_maxspace);
	// self.ad_minion_test.touch = ad_touch_minionspace;
	Ent (self->ad_minion_test).set (&qfields::touch, G->ad_touch_minionspace);
	// self.ad_minion_test.aflag = ad_FALSE;
	Ent (self->ad_minion_test).set (&qfields::aflag, 0.0f);
	// };
}

// ad/ad_ai_minions.qc:119
float ad_test_minionspace ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_minionspace, 2);
	const Ent self = game::self ();
	// if (!self.ad_minion_test) return ad_FALSE;
	if (!self->ad_minion_test)
	{
		return 0.0f;
	}
	// if (pointcontents(self.ad_minion_test.origin) != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, E(self->ad_minion_test)->origin);
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return 0.0f;
	}
	// if (pointcontents(self.ad_minion_test.origin+'-16 -16 -24') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, E(self->ad_minion_test)->origin + glm::vec3(-16.0f, -16.0f, -24.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return 0.0f;
	}
	// if (pointcontents(self.ad_minion_test.origin+'16 16 40') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, E(self->ad_minion_test)->origin + glm::vec3(16.0f, 16.0f, 40.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return 0.0f;
	}
	// self.ad_minion_test.touch = ad_SUB_Null;
	Ent (self->ad_minion_test).set (&qfields::touch, G->ad_SUB_Null);
	// if (self.ad_minion_test.aflag == ad_TRUE) return ad_FALSE;
	if (E(self->ad_minion_test)->aflag == G->TRUE_)
	{
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_ai_minions.qc:138
float ad_find_minionspace (glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_find_minionspace, 2);
	float ad_foundclient;
	int ad_minstuff;
	// if (pointcontents(ad_org) != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, ad_org);
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return 0.0f;
	}
	// if (pointcontents(ad_org+'-16 -16 -24') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, ad_org + glm::vec3(-16.0f, -16.0f, -24.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return 0.0f;
	}
	// if (pointcontents(ad_org+'16 16 40') != ad_CONTENT_EMPTY) return ad_FALSE;
	QBUILTIN(qb::pointcontents, ad_org + glm::vec3(16.0f, 16.0f, 40.0f));
	if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return 0.0f;
	}
	// ad_foundclient = ad_TRUE;
	ad_foundclient = G->TRUE_;
	// ad_minstuff = findradius(ad_org, ad_MONAI_RANGESUMMON);
	ad_minstuff = QBUILTINI(qb::findradius, ad_org, G->VR_HANDGUARD_MAIN_);
	// while (ad_minstuff) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_minstuff) break;
		// if (ad_minstuff.flags & ad_FL_CLIENT) {
		if ((float)((int)E(ad_minstuff)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_foundclient = ad_FALSE;
			ad_foundclient = G->cVR_OffHand;
			// ad_minstuff = world;
			ad_minstuff = G->world.ofs ();
		}
		// ad_minstuff = ad_minstuff.chain;
		ad_minstuff = E(ad_minstuff)->chain.ofs ();
	}
	// }
	// return ad_foundclient;
	return ad_foundclient;
}

// ad/ad_ai_minions.qc:173
void ad_Explode_Egg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Explode_Egg, 3);
	const Ent self = game::self ();
	float t0;
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// if (self.ad_classgroup == ad_CT_MONWRAITH) self.ad_gib1mdl = ad_MODEL_PROJ_WSHELL;
	if (self->ad_classgroup == G->ad_CT_MONWRAITH)
	{
		self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_WSHELL));
		// else if (self.ad_classgroup == ad_CT_MONSHAL) self.ad_gib1mdl = ad_MODEL_PROJ_SSHELL;
	}
	else if (self->ad_classgroup == G->ad_CT_MONSHAL)
	{
		self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_SSHELL));
	}
	// self.ad_gib1frame = 9;
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	self.set (&qfields::max_health, G->CONTENT_WATER_);
	// ad_ThrowGib(11,rint(2+random()*4));
	t0 = qbi::random() * 4.0f;
	F(OFS_RETURN) = qbi::rint(2.0f + t0);
	qc::ad_ThrowGib(11.0f, F(OFS_RETURN));
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_ai_minions.qc:192
void ad_Hatch_Egg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Hatch_Egg, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.state == ad_STATE_DISABLED) return;
	if (self->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (self.ad_touchedvoid) return;
	if (self->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (!self.ad_gibbed) {
	if (!QI(self->ad_gibbed))
	{
		// self.ad_gibbed = ad_TRUE;
		self.set (&qfields::ad_gibbed, G->TRUE_);
		// self.ad_attack_finished = time + 6;
		self.set (&qfields::ad_attack_finished, G->time + 6.0f);
	}
	// if (self.ad_attack_finished < time) {
	if (self->ad_attack_finished < G->time)
	{
		// self.state = ad_STATE_DISABLED;
		self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.think = ad_Explode_Egg;
		self.set (&qfields::think, G->ad_Explode_Egg);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// self.touch = ad_SUB_Null;
	self.set (&qfields::touch, G->ad_SUB_Null);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// setsize (self, ad_VEC_HULLT_MIN, ad_VEC_HULLT_MAX);
	QBUILTIN(qb::setsize, G->self, G->ad_VEC_HULLT_MIN, G->ad_VEC_HULLT_MAX);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.origin_z = self.origin_z + 8;
	t1 = QCPP_ADDRESS(G->self, fld::origin_z, 473321);
	QCPP_STOREP(t1, QI(self->origin.z + 8.0f));
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if (!ad_walkmove(0,0) || pointcontents(self.origin) == ad_CONTENT_SOLID) {
	t0 = !qc::ad_walkmove(0.0f, 0.0f);
	if (!QI(t0))
	{
		QBUILTIN(qb::pointcontents, self->origin);
		t1 = QI(F(OFS_RETURN) == G->CONTENT_SOLID_);
	}
	if (t0 || QF(t1))
	{
		// self.origin = self.oldorigin;
		self.set (&qfields::origin, self->oldorigin);
		// self.think = ad_Hatch_Egg;
		self.set (&qfields::think, G->ad_Hatch_Egg);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		self.set (&qfields::nextthink, t0);
		// self.solid = ad_SOLID_NOT;  // turn off again
		self.set (&qfields::solid, 0.0f);
		// return;
		return;
	}
	// self.state = ad_STATE_DISABLED;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// traceline (self.origin+'0 0 128', self.origin-'0 0 256', ad_TRUE, world);
	QBUILTIN(qb::traceline, self->origin + glm::vec3(0.0f, 0.0f, 128.0f), self->origin - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, G->world);
	// self.oldorigin = trace_endpos + '0 0 32';
	self.set (&qfields::oldorigin, G->trace_endpos + glm::vec3(0.0f, 0.0f, 32.0f));
	// if (self.owner.ad_classtype == ad_CT_MONWRAITH) {
	if (E(self->owner)->ad_classtype == G->ad_CT_MONWRAITH)
	{
		// if (self.owner.spawnflags & ad_MON_WRAITH_SCORPIONS) ad_minion_scorpion(self.oldorigin, self.enemy);
		if ((float)((int)E(self->owner)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::ad_minion_scorpion(self->oldorigin, QI(self->enemy.bits ()));
			// else ad_minion_spider(self.oldorigin, self.enemy);
		}
		else
		{
			qc::ad_minion_spider(self->oldorigin, QI(self->enemy.bits ()));
			// else if (self.owner.ad_classtype == ad_CT_MONSHAL) ad_minion_voreling(self.oldorigin, self.enemy);
		}
	}
	else if (E(self->owner)->ad_classtype == G->ad_CT_MONSHAL)
	{
		qc::ad_minion_voreling(self->oldorigin, QI(self->enemy.bits ()));
	}
	// self.think = ad_Explode_Egg;
	self.set (&qfields::think, G->ad_Explode_Egg);
	// self.nextthink = time + 0.4;
	self.set (&qfields::nextthink, G->time + 0.400000006f);
	// };
}

// ad/ad_ai_minions.qc:259
void ad_Create_Egg (glm::vec3 ad_eggofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Create_Egg, 3);
	const Ent self = game::self ();
	float ad_egg_speed, t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_eggofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_eggofs);
	// ad_egg_speed = self.ad_minion_throwspeed + (random() * self.ad_minion_throwextra);
	t0 = self->ad_minion_throwspeed;
	F(OFS_RETURN) = qbi::random();
	ad_egg_speed = t0 + (F(OFS_RETURN) * self->ad_minion_throwextra);
	// ad_dir = (v_forward * ad_egg_speed) + (v_right * (ad_crandom()*self.ad_minion_throwside));
	v0 = G->v_forward * ad_egg_speed;
	F(OFS_RETURN) = qc::ad_crandom();
	ad_dir = v0 + (G->v_right * (F(OFS_RETURN) * self->ad_minion_throwside));
	// ad_Launch_Grenade(ad_org,ad_dir,'0 0 0',ad_CT_PROJ_MEGG);
	qc::ad_Launch_Grenade(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_MEGG);
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// };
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
