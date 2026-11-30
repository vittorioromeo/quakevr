// ai.cpp -- the game code of QuakeC's ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/vr_stealth.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int solid = 9;
constexpr int touch = 42;
constexpr int targetname = 91;
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int ideal_yaw = 85;
constexpr int pausetime = 515;
constexpr int oldenemy = 469;
constexpr int enemy = 75;
constexpr int think = 44;
constexpr int wetsuit_time = 2740;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int vr_ai_target = 730;
constexpr int vr_ai_gate = 731;
constexpr int trigger_field = 513;
constexpr int huntingcharmer = 2765;
constexpr int nextthink = 46;
constexpr int show_hostile = 490;
constexpr int effects = 32;
constexpr int vr_shaft_walked = 821;
constexpr int vr_melee_begun = 682;
constexpr int attack_state = 473;
constexpr int lefty = 471;
constexpr int ltime = 7;
constexpr int search_time = 472;
constexpr int endtime = 2779;
} // namespace fld
namespace qb
{
constexpr int objerror = 10;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int vectoyaw = 12;
constexpr int traceline = 15;
constexpr int checkclient = 16;
constexpr int setmodel = 4;
constexpr int pointcontents = 36;
constexpr int portal_ai_sight = 322;
constexpr int portal_ai_gateinfo = 325;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int remove = 14;
constexpr int findradius = 20;
constexpr int portal_ai_client = 324;
constexpr int walkmove = 29;
constexpr int movetogoal = 45;
constexpr int ChangeYaw = 43;
constexpr int anglemod = 283;
} // namespace qb
} // namespace

namespace qc
{

// ai.qc:57
void movetarget_f ()
{
	QCPP_ENTERF(612, 3);
	// if(!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// objerror ("monster_movetarget: no targetname");
		QBUILTIN(qb::objerror, QSTR(53617, "monster_movetarget: no targetname"));
	}
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 87059, G->TRUE_);
	// self.touch = t_movetarget;
	QSETI(G->self, fld::touch, 87061, G->t_movetarget);
	// setsize(self, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED path_corner (0.5 0.3 0) (-8 -8 -8) (8 8 8)
Monsters will continue walking towards the next target corner.
"delay" delay to wait before proceeding to next segment;
*/
// ai.qc:72
void path_corner ()
{
	QCPP_ENTERF(613, 1);
	// movetarget_f();
	QCPP_CALL(87068, 0, qct::movetarget_f);
	// }
	QCPP_LEAVE(); return;
}

// ai.qc:86
void t_movetarget ()
{
	QCPP_ENTERF(614, 3);
	int t0;
	// if(other.movetarget != self)
	if (E(G->other)->movetarget != G->self)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.enemy)
	if (E(G->other)->enemy)
	{
		// return;        // fighting, not following a path
		QCPP_LEAVE(); return;
	}
	// temp = self;
	t0 = G->self;
	// self = other;
	G->self = G->other;
	// other = temp;
	G->other = t0;
	// if(self.classname == "monster_ogre")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53624, "monster_ogre")))
	{
		// sound(self, CHAN_VOICE, "ogre/ogdrag.wav", 1, ATTN_IDLE);// play chainsaw drag sound
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53625, "ogre/ogdrag.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// if(other.target != NULLSTR)
	if (QI(QCPP_SNE(E(G->other)->target, I(616))))
	{
		// self.goalentity = self.movetarget = find(world, targetname, other.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->other)->target));
		QSETI(G->self, fld::movetarget, 87096, I(OFS_RETURN));
		QSETI(G->self, fld::goalentity, 87098, I(OFS_RETURN));
		// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
		QBUILTIN(qb::vectoyaw, E(E(G->self)->goalentity)->origin - E(G->self)->origin);
		QSETF(G->self, fld::ideal_yaw, 87105, F(OFS_RETURN));
		// if(!self.movetarget)
		if (!E(G->self)->movetarget)
		{
			// self.pausetime = time + 999999;
			QSETF(G->self, fld::pausetime, 87110, G->time + 999999.0f);
			// self.th_stand();
			QCALLD(E(G->self)->th_stand);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(other.delay)
		if (!(E(G->other)->delay != 0.0f)) goto s87131;
		// self.pausetime = time + other.delay;
		QSETF(G->self, fld::pausetime, 87120, G->time + E(G->other)->delay);
		// self.th_stand();
		QCALLD(E(G->self)->th_stand);
		// }
		QCPP_LEAVE(); return;
	}
	// self.pausetime = time + 999999;
	QSETF(G->self, fld::pausetime, 87126, G->time + 999999.0f);
	// self.th_stand();
	QCALLD(E(G->self)->th_stand);
	// return;
	QCPP_LEAVE(); return;
	// }
s87131:
	QCPP_LEAVE(); return;
}

// ai.qc:141
void t_followtarget ()
{
	QCPP_ENTERF(615, 3);
	int t0, targ, client;
	glm::vec3 spot1, spot2;
	// if(!(other.flags & FL_MONSTER))
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname == "monster_decoy")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53626, "monster_decoy")))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.wetsuit_time > time)
	if (E(G->other)->wetsuit_time > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// targ = other.enemy;
	targ = E(G->other)->enemy;
	// spot1 = other.origin + other.view_ofs;
	spot1 = E(G->other)->origin + E(G->other)->view_ofs;
	// spot2 = targ.origin + targ.view_ofs;
	spot2 = E(targ)->origin + E(targ)->view_ofs;
	// traceline(spot1, spot2, FALSE, other);
	QBUILTIN(qb::traceline, spot1, spot2, G->cVR_OffHand, G->other);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.enemy)
	if (E(G->other)->enemy)
	{
		// other.oldenemy = other.enemy;
		QSETI(G->other, fld::oldenemy, 87162, E(G->other)->enemy);
		// other.enemy = world;
		QSETI(G->other, fld::enemy, 87164, G->world);
		// other.think = other.th_walk;
		QSETI(G->other, fld::think, 87167, E(G->other)->th_walk);
	}
	// temp = self;
	t0 = G->self;
	// self = other;
	G->self = G->other;
	// other = temp;
	G->other = t0;
	// self.goalentity = self.movetarget = find(world, targetname, other.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->other)->target));
	QSETI(G->self, fld::movetarget, 87176, I(OFS_RETURN));
	QSETI(G->self, fld::goalentity, 87178, I(OFS_RETURN));
	// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->goalentity)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 87185, F(OFS_RETURN));
	// self.wetsuit_time = time + 2;
	QSETF(G->self, fld::wetsuit_time, 87188, G->time + 2.0f);
	// if(!self.movetarget)
	if (!E(G->self)->movetarget)
	{
		// if(self.oldenemy != world)
		if (E(G->self)->oldenemy != G->world)
		{
			// self.enemy = self.oldenemy;
			QSETI(G->self, fld::enemy, 87196, E(G->self)->oldenemy);
			// FoundTarget();
			qc::FoundTarget();
			// return;
			QCPP_LEAVE(); return;
		}
		// client = checkclient();
		client = QBUILTINI(qb::checkclient);
		// if(!client)
		if (!client)
		{
			// self.enemy = client;
			QSETI(G->self, fld::enemy, 87203, client);
			// FoundTarget();
			qc::FoundTarget();
			// return;
			QCPP_LEAVE(); return;
		}
		// self.pausetime = time + 999999;
		QSETF(G->self, fld::pausetime, 87208, G->time + 999999.0f);
		// self.th_stand();
		QCALLD(E(G->self)->th_stand);
	}
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:214
void followtarget_f ()
{
	QCPP_ENTERF(616, 7);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 87213, G->TRUE_);
	// self.touch = t_followtarget;
	QSETI(G->self, fld::touch, 87215, G->t_followtarget);
	// setmodel(self, self.model);  // set size and link into world
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 87220, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 87222, 0.0f);
	// self.model = "";
	QSETI(G->self, fld::model, 87224, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED path_follow (0.5 0.3 0) ?
Monsters will stop what they are doing and follow to the path
*/
// ai.qc:233
void path_follow ()
{
	QCPP_ENTERF(617, 1);
	// followtarget_f();
	QCPP_CALL(87227, 0, qct::followtarget_f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED path_follow2 (0.5 0.3 0) (-8 -8 -8) (8 8 8)
Monsters will stop what they are doing and follow to the path
*/
// ai.qc:242
void path_follow2 ()
{
	QCPP_ENTERF(618, 8);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 87229, G->TRUE_);
	// self.touch = t_followtarget;
	QSETI(G->self, fld::touch, 87231, G->t_followtarget);
	// setsize(self, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:263
float range (int targ)
{
	QCPP_ENTERF(619, 5);
	float t2 = F(77999); // (read before written on a path: the VM's slot)
	float r, scale, t0;
	int t1 = I(77998); // (read before written on a path: the VM's slot)
	glm::vec3 spot1, spot2;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	spot2 = QV(OFS_RETURN) + E(targ)->view_ofs;
	// r = vlen(spot1 - spot2);
	r = qbi::vlen(spot1 - spot2);
	// if(self.rangescale) { scale = self.rangescale; }
	if (E(G->self)->rangescale != 0.0f)
	{
		scale = E(G->self)->rangescale;
		// else                { scale = 1; }
	}
	else
	{
		scale = 1.0f;
		// if(r < 120 && !(self.vr_ai_target == targ && self.vr_ai_gate > 0))
	}
	t0 = r < 120.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->vr_ai_target == targ);
		if (t1)
		{
			t2 = E(G->self)->vr_ai_gate > 0.0f;
		}
		t1 = QI(!(QF(t1) && t2));
	}
	if (t0 && QF(t1))
	{
		// return RANGE_MELEE;
		return QRET(0.0f);
	}
	// if(r < 500)
	if (r < 500.0f)
	{
		// return RANGE_NEAR;
		return QRET(G->TRUE_);
	}
	// if(r < 1000 * scale)
	if (r < (1000.0f * scale))
	{
		// return RANGE_MID;
		return QRET(G->VR_ATT_DAGGER_);
	}
	// return RANGE_FAR;
	return QRET(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// ai.qc:301
glm::vec3 VR_SightOfs (int e)
{
	QCPP_ENTERF(620, 3);
	float t4 = F(77998); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 o;
	// if(e.headpos == '0 0 0' || !VRHasBit(e.vrbits0, QVR_VRBITS0_CROUCHED) || e.classname != "player" ||
	t0 = qveq(E(e)->headpos, glm::vec3(0.0f, 0.0f, 0.0f));
	if (!QI(t0))
	{
		t4 = !(!(!(float)((int)E(e)->vrbits0 & (int)8388608.0f)));
	}
	t0 = t0 || t4;
	if (!QI(t0))
	{
		t4 = QCPP_SNE(E(e)->classname, QSTR(53483, "player"));
	}
	t0 = t0 || t4;
	if (!QI(t0))
	{
		// !cvar_hget(cvarh_vr_crouch_sight))
		t4 = !qbi::cvar_hget(G->cvarh_vr_crouch_sight);
	}
	if (t0 || t4)
	{
		// return e.view_ofs;
		return QRET(E(e)->view_ofs);
	}
	// vector o = e.view_ofs;
	o = E(e)->view_ofs;
	// o_z = min(o_z, e.headpos_z - e.origin_z);
	o.z = qbi::min_(o.z, E(e)->headpos.z - E(e)->origin.z);
	// return o;
	return QRET(o);
}

// ai.qc:313
float visible (int client)
{
	QCPP_ENTERF(621, 6);
	float res, track, ranged, t0, t1;
	int t2 = I(78001); // (read before written on a path: the VM's slot)
	glm::vec3 spot1, spot2, v0;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = client.origin + VR_SightOfs(client); // QVR: a crouched player's real eyes (vr_crouch_sight)
	v0 = E(client)->origin;
	spot2 = v0 + qc::VR_SightOfs(client);
	// float track = (self.flags & FL_MONSTER) && (client == self.enemy || self.enemy == world);
	t0 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = client == E(G->self)->enemy;
		if (!QI(t1))
		{
			t2 = QI(E(G->self)->enemy == G->world);
		}
		t1 = t1 || QF(t2);
	}
	track = t0 && t1;
	// if(track)
	if (track != 0.0f)
	{
		// self.vr_ai_target = client;
		QSETI(G->self, fld::vr_ai_target, 87324, client);
		// self.vr_ai_gate = 0;
		QSETF(G->self, fld::vr_ai_gate, 87326, 0.0f);
	}
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SF_AI_BBOX_CHECK))) { res = bbox_visible(self, spot2); }
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	if (t0 && t1)
	{
		res = qc::bbox_visible(G->self, spot2);
		// else                                   { res = point_visible(spot1, spot2); }
	}
	else
	{
		res = qc::point_visible(spot1, spot2);
		// if(res && VR_Crate_HidesFrom(self, client, spot1)) { res = FALSE; }
	}
	if (res != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Crate_HidesFrom(G->self, client, spot1);
	}
	if (res && F(OFS_RETURN))
	{
		res = G->cVR_OffHand;
		// else if(!res && track && VR_Lean_Sight(client, spot1)) { res = TRUE; } // QVR: his body's points (leaning: vr_leanaim.qc)
	}
	else
	{
		if (((!res) && track) && qc::VR_Lean_Sight(client, spot1))
		{
			res = G->TRUE_;
		}
		// float ranged = !res && track && VR_AI_PortalEligible();
	}
	ranged = ((!res) && track) && qc::VR_AI_PortalEligible();
	// if(!res && track && (ranged || VR_Stealth_GateSight()) && client.classname == "player" &&
	t0 = (!res) && track;
	if (QI(t0))
	{
		if (!(ranged != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_Stealth_GateSight();
		}
		t1 = ranged || F(OFS_RETURN);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(E(client)->classname, QSTR(53483, "player"));
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (pointcontents(spot1) <= CONTENT_WATER) == (pointcontents(spot2) <= CONTENT_WATER))
		QBUILTIN(qb::pointcontents, spot1);
		t1 = F(OFS_RETURN) <= G->CONTENT_WATER_;
		QBUILTIN(qb::pointcontents, spot2);
		t1 = t1 == (F(OFS_RETURN) <= G->CONTENT_WATER_);
	}
	if (t0 && t1)
	{
		// self.vr_ai_gate = portal_ai_sight(self, client, spot1, spot2, 0);
		QBUILTIN(qb::portal_ai_sight, G->self, client, spot1, spot2, 0.0f);
		QSETF(G->self, fld::vr_ai_gate, 87396, F(OFS_RETURN));
		// if(!ranged && !(portal_ai_gateinfo(self.vr_ai_gate, 1) & 2)) { self.vr_ai_gate = 0; }
		t0 = !ranged;
		if (QI(t0))
		{
			t1 = (float)((int)QBUILTINF(qb::portal_ai_gateinfo, E(G->self)->vr_ai_gate, 1.0f) & (int)2.0f);
			t1 = !t1;
		}
		if (t0 && t1)
		{
			QSETF(G->self, fld::vr_ai_gate, 87407, 0.0f);
		}
		// res = self.vr_ai_gate > 0;
		res = E(G->self)->vr_ai_gate > 0.0f;
	}
	// return res;
	return QRET(res);
}

// ai.qc:355
float infront (int targ)
{
	QCPP_ENTERF(622, 2);
	float dot;
	glm::vec3 vec;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// vec = normalize(VR_AI_Origin(targ) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	vec = qbi::normalize(QV(OFS_RETURN) - E(G->self)->origin);
	// dot = vec * v_forward;
	dot = qdot(vec, G->v_forward);
	// if(dot > 0.3)
	if (dot > 0.300000012f)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(self.classname == "monster_orb" && -dot > 0.3)
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53627, "monster_orb")) && (0.0f - dot) > 0.300000012f)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// ai.qc:383
void UpdateCharmerGoal ()
{
	QCPP_ENTERF(623, 5);
	int targ;
	glm::vec3 d;
	// d = normalize(self.origin-self.charmer.origin);
	d = qbi::normalize(E(G->self)->origin - E(E(G->self)->charmer)->origin);
	// if(self.huntingcharmer == 1)
	if (E(G->self)->huntingcharmer == 1.0f)
	{
		// targ = spawn();
		targ = QBUILTINI(qb::spawn);
		// self.trigger_field = targ;
		QSETI(G->self, fld::trigger_field, 87444, targ);
		// setorigin(targ,self.charmer.origin);
		QBUILTIN(qb::setorigin, targ, E(E(G->self)->charmer)->origin);
		// self.huntingcharmer = 2;
		QSETF(G->self, fld::huntingcharmer, 87450, 2.0f);
		// self.goalentity = targ;
		QSETI(G->self, fld::goalentity, 87452, targ);
	}
	// if(self.huntingcharmer == 2)
	if (E(G->self)->huntingcharmer == 2.0f)
	{
		// targ = self.trigger_field;
		targ = E(G->self)->trigger_field;
		// traceline(self.origin,self.charmer.origin,TRUE,self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->charmer)->origin, G->TRUE_, G->self);
		// if(trace_fraction == 1.0)
		if (!(G->trace_fraction == 1.0f)) goto s87479;
		// setorigin(targ,self.charmer.origin);
		QBUILTIN(qb::setorigin, targ, E(E(G->self)->charmer)->origin);
		// };
		QCPP_LEAVE(); return;
	}
	// targ = self.trigger_field;
	targ = E(G->self)->trigger_field;
	// setorigin(targ,self.charmer.origin + (d*300));
	QBUILTIN(qb::setorigin, targ, E(E(G->self)->charmer)->origin + (d * 300.0f));
	// };
s87479:
	QCPP_LEAVE(); return;
}

// ai.qc:418
void HuntCharmer ()
{
	QCPP_ENTERF(624, 3);
	// self.huntingcharmer = 1;
	QSETF(G->self, fld::huntingcharmer, 87480, 1.0f);
	// UpdateCharmerGoal();
	qc::UpdateCharmerGoal();
	// self.think = self.th_walk;
	QSETI(G->self, fld::think, 87484, E(G->self)->th_walk);
	// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->goalentity)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 87491, F(OFS_RETURN));
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 87494, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:429
void FleeCharmer ()
{
	QCPP_ENTERF(625, 3);
	// self.huntingcharmer = 1;
	QSETF(G->self, fld::huntingcharmer, 87497, 1.0f);
	// UpdateCharmerGoal();
	qc::UpdateCharmerGoal();
	// self.huntingcharmer = 3;
	QSETF(G->self, fld::huntingcharmer, 87500, 3.0f);
	// self.think = self.th_walk;
	QSETI(G->self, fld::think, 87503, E(G->self)->th_walk);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 87506, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:441
void StopHuntingCharmer ()
{
	QCPP_ENTERF(626, 5);
	// self.goalentity = world;
	QSETI(G->self, fld::goalentity, 87509, G->world);
	// if(self.huntingcharmer>1)
	if (E(G->self)->huntingcharmer > 1.0f)
	{
		// remove(self.trigger_field);
		QBUILTIN(qb::remove, QF(E(G->self)->trigger_field));
	}
	// self.huntingcharmer = 0;
	QSETF(G->self, fld::huntingcharmer, 87516, 0.0f);
	// self.think = self.th_stand;
	QSETI(G->self, fld::think, 87519, E(G->self)->th_stand);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 87522, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:453
void HuntTarget ()
{
	QCPP_ENTERF(627, 6);
	float t2 = F(78001); // (read before written on a path: the VM's slot)
	int t0, t1;
	// self.goalentity = self.enemy;
	t1 = QCPP_ADDRESS(G->self, fld::goalentity, 87526);
	QCPP_STOREP(t1, E(G->self)->enemy);
	// if(self.classname == "monster_tarbaby" && (!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_LIVID)))
	t0 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53521, "monster_tarbaby")));
	if (t0)
	{
		t1 = QI(!qc::VR_OtherFlags());
		if (t1)
		{
			t2 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		}
		t1 = QI(QF(t1) && t2);
	}
	if (QF(t0) && QF(t1))
	{
		// self.think = self.th_missile;
		QSETI(G->self, fld::think, 87540, E(G->self)->th_missile);
		// else
		// self.think = self.th_run;
	}
	else
	{
		QSETI(G->self, fld::think, 87544, E(G->self)->th_run);
		// self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	}
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	QBUILTIN(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 87551, F(OFS_RETURN));
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 87554, G->time + 0.100000001f);
	// SUB_AttackFinished (1);    // wait a while before first attack
	qc::SUB_AttackFinished(1.0f);
	// if(self.vr_ag)
	if (E(G->self)->vr_ag != 0.0f)
	{
		// VR_AGAI_React(); // VR: an armed humanoid's reaction time (vr_agrunt_ai_reaction: 1 s at Normal, as above)
		qc::VR_AGAI_React();
	}
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:478
void SightSound ()
{
	QCPP_ENTERF(628, 1);
	float rsnd;
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SF_SILENT_WAKEUP)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.classname == "monster_ogre")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53624, "monster_ogre")))
	{
		// sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_SIGHT, "ogre/ogwake.wav"), 1, ATTN_NORM); // (QVR: MG3's rocket ogre's)
		I(OFS_RETURN) = qc::MG3_RocketOgre_Sound(G->QVR_HS_RIGHT_HIP_HOLSTER_, QSTR(53628, "ogre/ogwake.wav"));
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_knight")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53524, "monster_knight")))
	{
		// if(self.skin == 0)
		if (!(E(G->self)->skin == 0.0f)) goto s87818;
		// sound(self, CHAN_VOICE, "knight/ksight.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53629, "knight/ksight.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_shambler")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53630, "monster_shambler")))
	{
		// sound(self, CHAN_VOICE, "shambler/ssight.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53631, "shambler/ssight.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_demon1")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53520, "monster_demon1")))
	{
		// sound(self, CHAN_VOICE, "demon/sight2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53632, "demon/sight2.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_wizard")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53633, "monster_wizard")))
	{
		// sound(self, CHAN_VOICE, "wizard/wsight.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53634, "wizard/wsight.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_zombie")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53635, "monster_zombie")))
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_dog")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53519, "monster_dog")))
	{
		// sound(self, CHAN_VOICE, "dog/dsight.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53637, "dog/dsight.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_hell_knight")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53638, "monster_hell_knight")))
	{
		// if(self.skin == 0)
		if (!(E(G->self)->skin == 0.0f)) goto s87818;
		// sound(self, CHAN_VOICE, "hknight/sight1.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53639, "hknight/sight1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_ranged_knight") // QVR: Dawn of the Machine's (vr_mg3_rknight.qc)
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53640, "monster_ranged_knight")))
	{
		// sound(self, CHAN_VOICE, MG3_RKnight_SightSound(), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::MG3_RKnight_SightSound();
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_tarbaby")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53521, "monster_tarbaby")))
	{
		// sound(self, CHAN_VOICE, "blob/sight1.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53641, "blob/sight1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_vomit")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53642, "monster_vomit")))
	{
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_eel")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53522, "monster_eel")))
	{
		// sound(self, CHAN_VOICE, "eel/eelc5.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53643, "eel/eelc5.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_wrath")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53644, "monster_wrath")))
	{
		// sound(self, CHAN_VOICE, "wrath/wsee.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53645, "wrath/wsee.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_enforcer")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53646, "monster_enforcer")))
	{
		// rsnd = rint(random() * 3);
		rsnd = qbi::rint(qbi::random() * 3.0f);
		// if(rsnd == 1)
		if (rsnd == 1.0f)
		{
			// sound(self, CHAN_VOICE, "enforcer/sight1.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53647, "enforcer/sight1.wav"), 1.0f, G->TRUE_);
			// else if(rsnd == 2)
			goto s87818;
		}
		if (rsnd == 2.0f)
		{
			// sound(self, CHAN_VOICE, "enforcer/sight2.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53648, "enforcer/sight2.wav"), 1.0f, G->TRUE_);
			// else if(rsnd == 0)
			goto s87818;
		}
		if (rsnd == 0.0f)
		{
			// sound(self, CHAN_VOICE, "enforcer/sight3.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53649, "enforcer/sight3.wav"), 1.0f, G->TRUE_);
			// else
			goto s87818;
		}
		// sound(self, CHAN_VOICE, "enforcer/sight4.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53650, "enforcer/sight4.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_army")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53651, "monster_army")))
	{
		// sound(self, CHAN_VOICE, "soldier/sight1.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53652, "soldier/sight1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_shalrath")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53653, "monster_shalrath")))
	{
		// sound(self, CHAN_VOICE, "shalrath/sight.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53654, "shalrath/sight.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_gremlin")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53518, "monster_gremlin")))
	{
		// if(self.stoleweapon == 0)
		if (!(E(G->self)->stoleweapon == 0.0f)) goto s87818;
		// sound(self, CHAN_VOICE, "grem/sight1.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53655, "grem/sight1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_scourge")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53656, "monster_scourge")))
	{
		// sound(self, CHAN_VOICE, "scourge/sight.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53657, "scourge/sight.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_armagon")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53658, "monster_armagon")))
	{
		// sound(self, CHAN_VOICE, "armagon/sight.wav", 1, 0.1);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53659, "armagon/sight.wav"), 1.0f, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_dragon")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53660, "monster_dragon")))
	{
		// sound(self, CHAN_VOICE, "dragon/see.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53661, "dragon/see.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "monster_orb") // QVR: Dawn of the Machine's (vr_mg3_orb.qc)
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53627, "monster_orb")))
	{
		// sound(self, CHAN_VOICE, "boss2/sight.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53662, "boss2/sight.wav"), 1.0f, G->TRUE_);
	}
	// };
s87818:
	QCPP_LEAVE(); return;
}

// ai.qc:565
void FoundTarget ()
{
	QCPP_ENTERF(629, 4);
	int t0, t1;
	// if(self.enemy.classname == "player")
	if (QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player")))
	{
		// if(self.charmed)
		if (E(G->self)->charmed != 0.0f)
		{
			// if((self.charmer == self.enemy) || (self.charmer == self.enemy.charmer))
			t1 = E(G->self)->enemy;
			t0 = QI(E(G->self)->charmer == t1);
			if (!t0)
			{
				t1 = QI(E(G->self)->charmer == E(E(G->self)->enemy)->charmer);
			}
			if (QF(t0) || QF(t1))
			{
				// self.enemy = world;
				QSETI(G->self, fld::enemy, 87836, G->world);
				// return;
				QCPP_LEAVE(); return;
			}
			// sight_entity = self;
		}
		G->sight_entity = G->self;
		// sight_entity_time = time;
		G->sight_entity_time = G->time;
		// else if(self.charmed)
	}
	else if (E(G->self)->charmed != 0.0f)
	{
		// if((self.charmer == self.enemy.charmer))
		if (E(G->self)->charmer == E(E(G->self)->enemy)->charmer)
		{
			// self.enemy = world;
			QSETI(G->self, fld::enemy, 87850, G->world);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.aggro_target != string_null)
	}
	if (QI(QCPP_SNE(E(G->self)->aggro_target, G->string_null)))
	{
		// MG3_AggroWake(); // QVR: Dawn of the Machine's aggro groups (vr_mg3_triggers.qc)
		qc::MG3_AggroWake();
	}
	// VR_Stealth_Hostile(); // QVR: Alert no more; the monsters near it told (vr_stealth.qc)
	qc::VR_Stealth_Hostile();
	// self.show_hostile = time + 1;        // wake up other monsters
	QSETF(G->self, fld::show_hostile, 87859, G->time + 1.0f);
	// SightSound();
	qc::SightSound();
	// HuntTarget();
	qc::HuntTarget();
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:619
float FindTarget ()
{
	QCPP_ENTERF(630, 3);
	float r, dist, t0;
	int t1 = I(77505); // (read before written on a path: the VM's slot)
	int client, head, selected;
	// if(self.vr_oblivious)
	if (E(G->self)->vr_oblivious != 0.0f)
	{
		// return FALSE; // QVR: oblivious until hurt (vr_oblivious: vrtrailer's grunt): it notices no one
		return QRET(0.0f);
	}
	// VR_Stealth_Tick(); // QVR: the stealth AI's meter drains, beams, torches and bodies seen (vr_stealth.qc)
	qc::VR_Stealth_Tick();
	// if(self.charmed)
	if (E(G->self)->charmed != 0.0f)
	{
		// self.effects = self.effects | EF_DIMLIGHT;
		t1 = QCPP_ADDRESS(G->self, fld::effects, 87874);
		QCPP_STOREP(t1, QI((float)((int)E(G->self)->effects | (int)G->FL_CLIENT_)));
		// if(self.huntingcharmer > 0)
		if (E(G->self)->huntingcharmer > 0.0f)
		{
			// UpdateCharmerGoal();
			qc::UpdateCharmerGoal();
			// r = vlen(self.origin - self.goalentity.origin);
			r = qbi::vlen(E(G->self)->origin - E(E(G->self)->goalentity)->origin);
			// if(r < MIN_CHARMER_DISTANCE)
			if (!(r < G->MIN_CHARMER_DISTANCE_)) goto s87915;
			// if((self.huntingcharmer == 3) && (r > TOOCLOSE_CHARMER_DISTANCE))
			if ((E(G->self)->huntingcharmer == 3.0f) && (r > G->TOOCLOSE_CHARMER_DISTANCE_))
			{
				// return FALSE;
				return QRET(0.0f);
			}
			// StopHuntingCharmer();
			qc::StopHuntingCharmer();
			// return TRUE;
			return QRET(G->TRUE_);
		}
		// else if(vlen(self.origin - self.charmer.origin) > MAX_CHARMER_DISTANCE)
		if (qbi::vlen(E(G->self)->origin - E(E(G->self)->charmer)->origin) > G->MAX_CHARMER_DISTANCE_)
		{
			// HuntCharmer();
			qc::HuntCharmer();
			// return FALSE;
			return QRET(0.0f);
		}
		// else if(vlen(self.origin - self.charmer.origin) < TOOCLOSE_CHARMER_DISTANCE)
		if (qbi::vlen(E(G->self)->origin - E(E(G->self)->charmer)->origin) < G->TOOCLOSE_CHARMER_DISTANCE_)
		{
			// FleeCharmer();
			qc::FleeCharmer();
			// return FALSE;
			return QRET(0.0f);
		}
		// if(sight_entity_time >= time - 0.1 && !(self.spawnflags & 3) && !(self.charmed))
	}
s87915:
	t0 = G->sight_entity_time >= (G->time - 0.100000001f);
	if (QI(t0))
	{
		t1 = QI(!(float)((int)E(G->self)->spawnflags & (int)3.0f));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!E(G->self)->charmed);
	}
	if (t0 && QF(t1))
	{
		// client = sight_entity;
		client = G->sight_entity;
		// if(client.enemy == self.enemy)
		t1 = E(G->self)->enemy;
		if (!(E(client)->enemy == t1)) goto s88000;
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(self.charmed)
	if (E(G->self)->charmed != 0.0f)
	{
		// selected = world;
		selected = G->world;
		// dist = CHARMED_RADIUS;
		dist = G->CHARMED_RADIUS_;
		// head = findradius(self.origin, CHARMED_RADIUS);
		head = QBUILTINI(qb::findradius, E(G->self)->origin, G->CHARMED_RADIUS_);
		// while(head)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!head) break;
			// if(!(head.flags & FL_NOTARGET) && (head.flags & FL_MONSTER))
			t0 = !(float)((int)E(head)->flags & (int)G->VR_HANDGUARD_MAIN_);
			if (QI(t0))
			{
				t1 = QI((float)((int)E(head)->flags & (int)G->FL_MONSTER_));
			}
			if (t0 && QF(t1))
			{
				// if(visible(head) && (visible_distance < dist) && (head.health>0))
				t0 = qc::visible(head);
				t1 = QI(G->visible_distance < dist);
				t0 = t0 && QF(t1);
				if (QI(t0))
				{
					t1 = QI(E(head)->health > 0.0f);
				}
				if (t0 && QF(t1))
				{
					// if((head !=self) && (head != self.charmer) && (head.charmer != self.charmer))
					t0 = head != G->self;
					if (QI(t0))
					{
						t1 = QI(head != E(G->self)->charmer);
					}
					t0 = t0 && QF(t1);
					if (QI(t0))
					{
						t1 = QI(E(head)->charmer != E(G->self)->charmer);
					}
					if (t0 && QF(t1))
					{
						// selected = head;
						selected = head;
						// dist = visible_distance;
						dist = G->visible_distance;
					}
					// head = head.chain;
				}
			}
			head = E(head)->chain;
		}
		// }
		// if(selected == world)
		if (selected == G->world)
		{
			// return FALSE;
			return QRET(0.0f);
		}
		// client = selected;
		client = selected;
		// else
		// client = checkclient();
	}
	else
	{
		client = QBUILTINI(qb::checkclient);
		// if(!client && (VR_AI_PortalEligible() || VR_Stealth_GateSight())) { client = portal_ai_client(self); }
		t0 = QCPP_ENOT(client);
		if (QI(t0))
		{
			t1 = QI(qc::VR_AI_PortalEligible());
			if (!(QF(t1) != 0.0f))
			{
				F(OFS_RETURN) = qc::VR_Stealth_GateSight();
			}
			t1 = QI(QF(t1) || F(OFS_RETURN));
		}
		if (t0 && QF(t1))
		{
			client = QBUILTINI(qb::portal_ai_client, G->self);
		}
		// if(!client)
		if (!client)
		{
			// return FALSE;    // current check entity isn't in PVS
			return QRET(0.0f);
		}
		// if(client == self.enemy)
	}
s88000:
	if (client == E(G->self)->enemy)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!self.charmed)
	if (!QI(E(G->self)->charmed))
	{
		// if(client.flags & FL_NOTARGET)
		if ((float)((int)E(client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// return FALSE;
			return QRET(0.0f);
		}
		// if(client.items & IT_INVISIBILITY) // (VR_ItemUtil_EntHasItem, directly: every sight check)
	}
	if ((float)((int)E(client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(client.classname == "player" && !self.charmed && VR_Stealth_MeterOn())
	t0 = QCPP_SEQ(E(client)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = QI(!E(G->self)->charmed);
	}
	if ((t0 && QF(t1)) && qc::VR_Stealth_MeterOn())
	{
		// return VR_Stealth_See(client);
		return QRET(qc::VR_Stealth_See(client));
	}
	// if(!visible(client)) { return FALSE; }
	t0 = qc::visible(client);
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// r = range (client);
	r = qc::range(client);
	// if(r == RANGE_FAR && /* HONEY ./ !VR_IsHoneyMarksman(self)) // can see really far
	t0 = r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = QI(!qc::VR_IsHoneyMarksman(G->self));
	}
	if (t0 && QF(t1))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!self.charmed)
	if (!QI(E(G->self)->charmed))
	{
		// if(r == RANGE_NEAR)
		if (r == G->TRUE_)
		{
			// if(client.show_hostile < time && !infront (client))
			t0 = E(client)->show_hostile < G->time;
			if (QI(t0))
			{
				t1 = QI(!qc::infront(client));
			}
			if (!(t0 && QF(t1))) goto s88066;
			// return FALSE;
			return QRET(0.0f);
		}
		// else if(r == RANGE_MID)
		if (r == G->VR_ATT_DAGGER_)
		{
			// if(/* client.show_hostile < time || ./ !infront (client))
			t0 = qc::infront(client);
			if (!QI(t0))
			{
				// return FALSE;
				return QRET(0.0f);
			}
			// self.enemy = client;
		}
	}
s88066:
	QSETI(G->self, fld::enemy, 88066, client);
	// if((!self.charmed) && (!self.enemy.charmed))
	t0 = !E(G->self)->charmed;
	if (QI(t0))
	{
		t1 = QI(!E(E(G->self)->enemy)->charmed);
	}
	if (t0 && QF(t1))
	{
		// if(self.enemy.classname != "player")
		if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
		{
			// self.enemy = self.enemy.enemy;
			QSETI(G->self, fld::enemy, 88082, E(E(G->self)->enemy)->enemy);
			// if(self.enemy.classname != "player")
			if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
			{
				// self.enemy = world;
				QSETI(G->self, fld::enemy, 88088, G->world);
				// return FALSE;
				return QRET(0.0f);
			}
			// if(self.classname != "dragon")
		}
	}
	if (QI(QCPP_SNE(E(G->self)->classname, QSTR(53663, "dragon"))))
	{
		// FoundTarget();
		qc::FoundTarget();
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// ai.qc:788
void ai_forward (float dist)
{
	QCPP_ENTERF(631, 3);
	// walkmove(self.angles_y, dist);
	QBUILTIN(qb::walkmove, E(G->self)->angles.y, dist);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:793
void ai_back (float dist)
{
	QCPP_ENTERF(632, 4);
	// walkmove((self.angles_y+180), dist);
	QBUILTIN(qb::walkmove, E(G->self)->angles.y + 180.0f, dist);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:806
void ai_pain (float dist)
{
	QCPP_ENTERF(633, 2);
	// ai_back (dist);
	qc::ai_back(dist);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:826
void ai_painforward (float dist)
{
	QCPP_ENTERF(634, 3);
	// walkmove(self.ideal_yaw, dist);
	QBUILTIN(qb::walkmove, E(G->self)->ideal_yaw, dist);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:847
void ai_walk (float dist)
{
	QCPP_ENTERF(635, 2);
	float t0;
	// dist = VR_HitReact_Dist(dist);
	dist = qc::VR_HitReact_Dist(dist);
	// movedist = dist;
	G->movedist = dist;
	// if(VR_EnemyShove_Check())
	t0 = qc::VR_EnemyShove_Check() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(FindTarget ())
	t0 = qc::FindTarget() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_ag && VR_AG_Idle()) // QVR: an unarmed armed grunt off to a weapon lying near, first (vr_armedgrunt.qc)
	t0 = E(G->self)->vr_ag;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_AG_Idle();
	}
	if (t0 && F(OFS_RETURN))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_Shaft_Leave(dist)) // QVR: out of a raised lift's shaft it has no reason to be in (vr_ai_props.qc)
	t0 = qc::VR_Shaft_Leave(dist) != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_shaft_walked) // QVR: put to its walk to leave a shaft from its stand: out, back to its stand
	if (E(G->self)->vr_shaft_walked != 0.0f)
	{
		// self.vr_shaft_walked = 0;
		QSETF(G->self, fld::vr_shaft_walked, 88139, 0.0f);
		// if(self.stl_state != STL_ALERT)
		if (E(G->self)->stl_state != G->TRUE_)
		{
			// self.th_stand();
			QCALLD(E(G->self)->th_stand);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(VR_Stealth_Walk(dist)) // QVR: Alert: walking to what it noticed, or back to its post (vr_stealth.qc)
	}
	t0 = qc::VR_Stealth_Walk(dist) != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.huntingcharmer)
	if (E(G->self)->huntingcharmer != 0.0f)
	{
		// movetogoal (dist);
		QBUILTIN(qb::movetogoal, dist);
		// self.nextthink = time + ((self.nextthink - time)/2);
		QSETF(G->self, fld::nextthink, 88161, G->time + ((E(G->self)->nextthink - G->time) / 2.0f));
		// };
		QCPP_LEAVE(); return;
	}
	// VR_AI_MoveToGoal (dist); // QVR: round the props in its way (vr_ai_props.qc)
	qc::VR_AI_MoveToGoal(dist);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:897
void ai_stand ()
{
	QCPP_ENTERF(636, 1);
	float t0;
	// if(VR_EnemyShove_Check())
	t0 = qc::VR_EnemyShove_Check() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(FindTarget ())
	t0 = qc::FindTarget() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_Shaft_Stand()) // QVR: standing in a raised lift's shaft for no reason: to its walk, out (vr_ai_props.qc)
	t0 = qc::VR_Shaft_Stand() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_ag && VR_AG_Idle()) // QVR: an unarmed armed grunt off to a weapon lying near, first (vr_armedgrunt.qc)
	t0 = E(G->self)->vr_ag;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_AG_Idle();
	}
	if (t0 && F(OFS_RETURN))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_Stealth_Stand()) // QVR: Alert: turning to look, searching (vr_stealth.qc)
	t0 = qc::VR_Stealth_Stand() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time > self.pausetime)
	if (G->time > E(G->self)->pausetime)
	{
		// self.th_walk();
		QCALLD(E(G->self)->th_walk);
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:931
void ai_turn ()
{
	QCPP_ENTERF(637, 1);
	bool t0;
	// if(FindTarget ())
	t0 = qc::FindTarget() != 0.0f;
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:947
void ai_turn_in_place ()
{
	QCPP_ENTERF(638, 5);
	float delta;
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 88204, G->time + 0.100000001f);
	// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	// delta = fabs(self.angles_y - enemy_yaw);
	delta = qbi::fabs(E(G->self)->angles.y - G->enemy_yaw);
	// if(delta > MIN_ANGLE_DELTA)
	if (delta > G->MOVETYPE_BOUNCE_)
	{
		// self.ideal_yaw = enemy_yaw;
		QSETF(G->self, fld::ideal_yaw, 88218, G->enemy_yaw);
		// ChangeYaw();
		QBUILTIN(qb::ChangeYaw);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = self.th_run;
	QSETI(G->self, fld::think, 88223, E(G->self)->th_run);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:972
void ChooseTurn (glm::vec3 dest3)
{
	QCPP_ENTERF(639, 8);
	glm::vec3 dir, newdir;
	// dir = self.origin - dest3;
	dir = E(G->self)->origin - dest3;
	// newdir_x = trace_plane_normal_y;
	newdir.x = G->trace_plane_normal.y;
	// newdir_y = 0 - trace_plane_normal_x;
	newdir.y = 0.0f - G->trace_plane_normal.x;
	// newdir_z = 0;
	newdir.z = 0.0f;
	// if(dir * newdir > 0)
	if (qdot(dir, newdir) > 0.0f)
	{
		// dir_x = 0 - trace_plane_normal_y;
		dir.x = 0.0f - G->trace_plane_normal.y;
		// dir_y = trace_plane_normal_x;
		dir.y = G->trace_plane_normal.x;
		// else
		// dir_x = trace_plane_normal_y;
	}
	else
	{
		dir.x = G->trace_plane_normal.y;
		// dir_y = 0 - trace_plane_normal_x;
		dir.y = 0.0f - G->trace_plane_normal.x;
		// dir_z = 0;
	}
	dir.z = 0.0f;
	// self.ideal_yaw = vectoyaw(dir);
	QBUILTIN(qb::vectoyaw, dir);
	QSETF(G->self, fld::ideal_yaw, 88242, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:1003
float FacingIdeal ()
{
	QCPP_ENTERF(640, 4);
	float delta;
	// delta = anglemod(self.angles_y - self.ideal_yaw);
	delta = QBUILTINF(qb::anglemod, E(G->self)->angles.y - E(G->self)->ideal_yaw);
	// if(delta > 45 && delta < 315)
	if ((delta > 45.0f) && (delta < 315.0f))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// ai.qc:1024
float CheckAnyAttack ()
{
	QCPP_ENTERF(641, 1);
	int t0;
	// if(!enemy_vis)
	if (!QI(G->enemy_vis))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.vr_th_checkattack)
	if (E(G->self)->vr_th_checkattack)
	{
		// return self.vr_th_checkattack(); // its own (Dwell's monsters: dw_common.qc)
		return QRET(QCALLDF(E(G->self)->vr_th_checkattack));
	}
	// if(self.vr_ag)
	if (E(G->self)->vr_ag != 0.0f)
	{
		// return VR_AG_CheckAttack(); // VR: an armed monster (vr_armedgrunt.qc, vr_armedmon.qc): by its weapon
		return QRET(qc::VR_AG_CheckAttack());
	}
	// if(self.classname == "monster_army")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53651, "monster_army")))
	{
		// return SoldierCheckAttack();
		return QRET(qc::SoldierCheckAttack());
	}
	// if(self.classname == "monster_ogre")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53624, "monster_ogre")))
	{
		// return OgreCheckAttack();
		return QRET(qc::OgreCheckAttack());
	}
	// if(self.classname == "monster_ogre_marksman") {
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53665, "monster_ogre_marksman")))
	{
		// if(!VR_IsHoneyMarksman(self)) return OgreCheckAttack(); // (Dimension of the Machine's and id's)
		t0 = QI(qc::VR_IsHoneyMarksman(G->self));
		if (!t0)
		{
			return QRET(qc::OgreCheckAttack());
		}
		// return OgreMarksmanCheckAttack();
		return QRET(qc::OgreMarksmanCheckAttack());
	}
	// if(self.classname == "monster_shambler")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53630, "monster_shambler")))
	{
		// return ShamCheckAttack();
		return QRET(qc::ShamCheckAttack());
	}
	// if(self.classname == "monster_demon1")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53520, "monster_demon1")))
	{
		// return DemonCheckAttack();
		return QRET(qc::DemonCheckAttack());
	}
	// if(self.classname == "monster_dog")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53519, "monster_dog")))
	{
		// return DogCheckAttack();
		return QRET(qc::DogCheckAttack());
	}
	// if(self.classname == "monster_wizard")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53633, "monster_wizard")))
	{
		// return WizardCheckAttack();
		return QRET(qc::WizardCheckAttack());
	}
	// if(self.classname == "monster_gremlin")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53518, "monster_gremlin")))
	{
		// return GremlinCheckAttack();
		return QRET(qc::GremlinCheckAttack());
	}
	// if(self.classname == "monster_scourge")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53656, "monster_scourge")))
	{
		// return ScourgeCheckAttack();
		return QRET(qc::ScourgeCheckAttack());
	}
	// if(self.classname == "monster_armagon")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53658, "monster_armagon")))
	{
		// return ArmagonCheckAttack();
		return QRET(qc::ArmagonCheckAttack());
	}
	// if(self.classname == "monster_orb") // QVR: Dawn of the Machine's (vr_mg3_orb.qc)
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53627, "monster_orb")))
	{
		// return OrbCheckAttack();
		return QRET(qc::OrbCheckAttack());
	}
	// return CheckAttack();
	return QRET(qc::CheckAttack());
}

// ai.qc:1081
void ai_run_melee ()
{
	QCPP_ENTERF(642, 3);
	float t1 = F(77998); // (read before written on a path: the VM's slot)
	int t0;
	// self.ideal_yaw = enemy_yaw;
	QSETF(G->self, fld::ideal_yaw, 88331, G->enemy_yaw);
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// if(FacingIdeal())
	t0 = QI(qc::FacingIdeal() != 0.0f);
	if (t0)
	{
		// self.vr_melee_begun = time; // VR: one attack's blows, one parry (combat.qc VR_Parry)
		QSETF(G->self, fld::vr_melee_begun, 88337, G->time);
		// vr_melee_begun_last = time;
		G->vr_melee_begun_last = G->time;
		// if(self.classname == "monster_knight" && !self.vr_ag) // (an armed one: its layer's melee, vr_agknight)
		t0 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53524, "monster_knight")));
		if (t0)
		{
			t1 = !E(G->self)->vr_ag;
		}
		if (QF(t0) && t1)
		{
			// knight_attack(); // QVR: as CheckAttack's (it turned first here: melee arc)
			qc::knight_attack();
			// else
			// self.th_melee();
		}
		else
		{
			QCALLD(E(G->self)->th_melee);
			// self.attack_state = AS_STRAIGHT;
		}
		QSETF(G->self, fld::attack_state, 88351, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:1106
void ai_run_missile ()
{
	QCPP_ENTERF(643, 3);
	int t0;
	// self.ideal_yaw = enemy_yaw;
	QSETF(G->self, fld::ideal_yaw, 88354, G->enemy_yaw);
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// if(FacingIdeal())
	t0 = QI(qc::FacingIdeal() != 0.0f);
	if (t0)
	{
		// self.th_missile();
		QCALLD(E(G->self)->th_missile);
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 88362, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:1125
void ai_run_slide ()
{
	QCPP_ENTERF(644, 3);
	float ofs, sideStep, ternary;
	int t0;
	// self.ideal_yaw = enemy_yaw;
	QSETF(G->self, fld::ideal_yaw, 88365, G->enemy_yaw);
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// if(self.lefty)
	if (E(G->self)->lefty != 0.0f)
	{
		// ofs = 90;
		ofs = 90.0f;
		// else
		// ofs = -90;
	}
	else
	{
		ofs = -90.0f;
		// float sideStep = self.vr_ag ? movedist * VR_AG_StepDir(self.ideal_yaw + ofs) : movedist;
	}
	if (E(G->self)->vr_ag != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_AG_StepDir(E(G->self)->ideal_yaw + ofs);
		ternary = G->movedist * F(OFS_RETURN);
	}
	else
	{
		ternary = G->movedist;
	}
	sideStep = ternary;
	// if(walkmove(self.ideal_yaw + ofs, sideStep))
	t0 = QI(QBUILTINF(qb::walkmove, E(G->self)->ideal_yaw + ofs, sideStep) != 0.0f);
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.classname == "monster_orb")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53627, "monster_orb")))
	{
		// self.lefty = 1 - self.lefty;
		QSETF(G->self, fld::lefty, 88396, 1.0f - E(G->self)->lefty);
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 88398, G->TRUE_);
		// self.think = self.th_run;
		QSETI(G->self, fld::think, 88401, E(G->self)->th_run);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.lefty = 1 - self.lefty;
	QSETF(G->self, fld::lefty, 88406, 1.0f - E(G->self)->lefty);
	// walkmove(self.ideal_yaw - ofs, sideStep);
	QBUILTIN(qb::walkmove, E(G->self)->ideal_yaw - ofs, sideStep);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:1164
void ai_run_dodge ()
{
	QCPP_ENTERF(645, 6);
	float ofs, newyaw, t0;
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 88414, G->time + 0.100000001f);
	// if(self.lefty)
	if (E(G->self)->lefty != 0.0f)
	{
		// ofs = 40;
		ofs = 40.0f;
		// else
		// ofs = -40;
	}
	else
	{
		ofs = -40.0f;
		// if(time > self.ltime)
	}
	if (G->time > E(G->self)->ltime)
	{
		// self.lefty = 1 - self.lefty;
		QSETF(G->self, fld::lefty, 88427, 1.0f - E(G->self)->lefty);
		// self.ltime = time + 0.8;
		QSETF(G->self, fld::ltime, 88430, G->time + 0.800000012f);
	}
	// newyaw = enemy_yaw + ofs;
	newyaw = G->enemy_yaw + ofs;
	// self.ideal_yaw = enemy_yaw;
	QSETF(G->self, fld::ideal_yaw, 88433, G->enemy_yaw);
	// if(walkmove(newyaw, movedist))
	t0 = QBUILTINF(qb::walkmove, newyaw, G->movedist) != 0.0f;
	if (QI(t0))
	{
		// ChangeYaw();
		QBUILTIN(qb::ChangeYaw);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.lefty = 1 - self.lefty;
	QSETF(G->self, fld::lefty, 88444, 1.0f - E(G->self)->lefty);
	// self.ltime = time + 0.8;
	QSETF(G->self, fld::ltime, 88447, G->time + 0.800000012f);
	// newyaw = enemy_yaw - ofs;
	newyaw = G->enemy_yaw - ofs;
	// self.ideal_yaw = enemy_yaw;
	QSETF(G->self, fld::ideal_yaw, 88450, G->enemy_yaw);
	// walkmove(newyaw, movedist);
	QBUILTIN(qb::walkmove, newyaw, G->movedist);
	// ChangeYaw();
	QBUILTIN(qb::ChangeYaw);
	// };
	QCPP_LEAVE(); return;
}

// ai.qc:1208
void ai_run (float dist)
{
	QCPP_ENTERF(646, 3);
	float t1 = F(77998); // (read before written on a path: the VM's slot)
	float axis, selectedGate, angledelta, t0, t2;
	// if(self.vr_parry_stagger_until > time)
	if (E(G->self)->vr_parry_stagger_until > G->time)
	{
		// VR_Parry_Hold(self);
		qc::VR_Parry_Hold(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Parry_Unsway(self); // (its stagger cut short: a knockdown, a grab)
	qc::VR_Parry_Unsway(G->self);
	// dist = VR_HitReact_Dist(dist); // VR: struck a moment ago: shorter steps (vr_hitreact.qc)
	dist = qc::VR_HitReact_Dist(dist);
	// movedist = dist;
	G->movedist = dist;
	// self.vr_melee_begun = 0; // VR: running again, its melee attack (if any) is over (combat.qc VR_Parry)
	QSETF(G->self, fld::vr_melee_begun, 88469, 0.0f);
	// if(self.enemy.health <= 0 || VR_AG_Freed(self.enemy) || (self.charmed && (self.charmer == self.enemy)))
	t0 = E(E(G->self)->enemy)->health <= 0.0f || qc::VR_AG_Freed(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		t1 = E(G->self)->charmed;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->self)->charmer == E(G->self)->enemy;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 88488, G->world);
		// if(self.charmed)
		if (E(G->self)->charmed != 0.0f)
		{
			// HuntCharmer();
			qc::HuntCharmer();
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.oldenemy.health > 0 && !VR_AG_Freed(self.oldenemy))
		if (E(E(G->self)->oldenemy)->health > 0.0f && !qc::VR_AG_Freed(QI(QF(E(G->self)->oldenemy))))
		{
			// self.enemy = self.oldenemy;
			QSETI(G->self, fld::enemy, 88505, E(G->self)->oldenemy);
			// HuntTarget();
			qc::HuntTarget();
			// else
			// if(self.movetarget)
		}
		else
		{
			if (E(G->self)->movetarget)
			{
				// self.th_walk();
				QCALLD(E(G->self)->th_walk);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.th_stand();
			QCALLD(E(G->self)->th_stand);
			// return;
			QCPP_LEAVE(); return;
			// self.show_hostile = time + 1;        // wake up other monsters
		}
	}
	QSETF(G->self, fld::show_hostile, 88518, G->time + 1.0f);
	// if(VR_EnemyShove_Check())
	t0 = qc::VR_EnemyShove_Check() != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_eshove_holdfire)
	if (G->vr_eshove_holdfire != 0.0f)
	{
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
		QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
		QSETF(G->self, fld::ideal_yaw, 88531, F(OFS_RETURN));
		// ChangeYaw();
		QBUILTIN(qb::ChangeYaw);
		// return;
		QCPP_LEAVE(); return;
	}
	// float selectedGate = self.vr_ai_gate;
	selectedGate = E(G->self)->vr_ai_gate;
	// enemy_vis = visible(self.enemy);
	G->enemy_vis = qc::visible(QI(QF(E(G->self)->enemy)));
	// if(selectedGate > 0 && !enemy_vis && self.attack_state == AS_MISSILE)
	t1 = !G->enemy_vis;
	t0 = (selectedGate > 0.0f) && t1;
	if (QI(t0))
	{
		t1 = E(G->self)->attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// self.attack_state = AS_STRAIGHT; // A pending remote attack lost its route before the animation began.
		QSETF(G->self, fld::attack_state, 88547, G->TRUE_);
	}
	// if(enemy_vis)
	if (G->enemy_vis != 0.0f)
	{
		// self.search_time = time + 5;
		t1 = QF(QCPP_ADDRESS(G->self, fld::search_time, 88552));
		QCPP_STOREP(QI(t1), QI(G->time + 5.0f));
	}
	// if(VR_Stealth_Lose(enemy_vis)) // QVR: lost him a while: Alert, to where it saw him last (vr_stealth.qc)
	t0 = qc::VR_Stealth_Lose(G->enemy_vis) != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(coop && self.search_time < time && !self.charmed)
	t0 = G->coop != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->search_time < G->time;
	}
	t0 = G->coop && t0;
	if (QI(t0))
	{
		t1 = !E(G->self)->charmed;
	}
	if (t0 && t1)
	{
		// if(FindTarget ())
		t0 = qc::FindTarget() != 0.0f;
		if (QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// enemy_infront = infront(self.enemy);
	}
	G->enemy_infront = qc::infront(QI(QF(E(G->self)->enemy)));
	// enemy_range = range(self.enemy);
	G->enemy_range = qc::range(QI(QF(E(G->self)->enemy)));
	// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	G->enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	// if(self.vr_ai_gate > 0 && enemy_vis && !VR_AI_PortalEligible())
	t0 = (E(G->self)->vr_ai_gate > 0.0f) && G->enemy_vis;
	if (QI(t0))
	{
		t1 = !qc::VR_AI_PortalEligible();
	}
	if (t0 && t1)
	{
		// VR_Stealth_ChaseGate(dist);
		qc::VR_Stealth_ChaseGate(dist);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.th_turn)
	if (E(G->self)->th_turn)
	{
		// angledelta = fabs(self.angles_y - enemy_yaw);
		angledelta = qbi::fabs(E(G->self)->angles.y - G->enemy_yaw);
		// if(angledelta > MIN_ANGLE_DELTA)
		if (angledelta > G->MOVETYPE_BOUNCE_)
		{
			// self.th_turn();
			QCALLD(E(G->self)->th_turn);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.attack_state == AS_MISSILE)
	}
	if (E(G->self)->attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ai_run_missile();
		qc::ai_run_missile();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.attack_state == AS_MELEE)
	if (E(G->self)->attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// ai_run_melee();
		qc::ai_run_melee();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(CheckAnyAttack ())
	t0 = qc::CheckAnyAttack() != 0.0f;
	if (QI(t0))
	{
		// return;              // beginning an attack
		QCPP_LEAVE(); return;
	}
	// if(self.vr_ai_gate > 0 && enemy_vis)
	if ((E(G->self)->vr_ai_gate > 0.0f) && G->enemy_vis)
	{
		// if(VR_NAV_Step(dist))
		t0 = qc::VR_NAV_Step(dist) != 0.0f;
		if (QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ideal_yaw = enemy_yaw;
		QSETF(G->self, fld::ideal_yaw, 88630, G->enemy_yaw);
		// ChangeYaw();
		QBUILTIN(qb::ChangeYaw);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_ag && VR_AG_RangeMove(dist))
	t0 = E(G->self)->vr_ag;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_AG_RangeMove(dist);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_ag)
	if (E(G->self)->vr_ag != 0.0f)
	{
		// dist = dist * VR_AG_Speed();
		dist = dist * qc::VR_AG_Speed();
		// movedist = dist;
		G->movedist = dist;
	}
	// VR_Ogre_FriendStepOver(); // QVR: an ogre's sidestep for a clear shot over (vr_ogre_friends.qc)
	qc::VR_Ogre_FriendStepOver();
	// if(self.attack_state == AS_SLIDING)
	if (E(G->self)->attack_state == G->VR_ATT_DAGGER_)
	{
		// ai_run_slide();
		qc::ai_run_slide();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.attack_state == AS_DODGING)
	if (E(G->self)->attack_state == G->AID_LAVA_NAILS_)
	{
		// ai_run_dodge();
		qc::ai_run_dodge();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(RUN_STRAIGHT && time > self.endtime)
	t0 = G->RUN_STRAIGHT_ != 0.0f;
	if (QI(t0))
	{
		t0 = G->time > E(G->self)->endtime;
	}
	if (G->RUN_STRAIGHT_ && t0)
	{
		// RUN_STRAIGHT = 0;
		G->RUN_STRAIGHT_ = 0.0f;
		// axis = walkmove(self.angles_y, movedist);
		axis = QBUILTINF(qb::walkmove, E(G->self)->angles.y, G->movedist);
		// if(!axis)
		if (QI(axis)) goto s88679;
		// self.endtime = time + 3;
		QSETF(G->self, fld::endtime, 88672, G->time + 3.0f);
		// VR_AI_MoveToGoal (dist); // QVR: movetogoal, round the props in its way (vr_ai_props.qc)
		qc::VR_AI_MoveToGoal(dist);
		// };
		QCPP_LEAVE(); return;
	}
	// VR_AI_MoveToGoal (dist); // QVR: movetogoal, round the props in its way (vr_ai_props.qc)
	qc::VR_AI_MoveToGoal(dist);
	// };
s88679:
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void movetarget_f ()
{
	float *const qg = qcvm->globals;
	qc::movetarget_f ();
	QCPP_DONEG();
}
void path_corner ()
{
	float *const qg = qcvm->globals;
	qc::path_corner ();
	QCPP_DONEG();
}
void t_movetarget ()
{
	float *const qg = qcvm->globals;
	qc::t_movetarget ();
	QCPP_DONEG();
}
void t_followtarget ()
{
	float *const qg = qcvm->globals;
	qc::t_followtarget ();
	QCPP_DONEG();
}
void followtarget_f ()
{
	float *const qg = qcvm->globals;
	qc::followtarget_f ();
	QCPP_DONEG();
}
void path_follow ()
{
	float *const qg = qcvm->globals;
	qc::path_follow ();
	QCPP_DONEG();
}
void path_follow2 ()
{
	float *const qg = qcvm->globals;
	qc::path_follow2 ();
	QCPP_DONEG();
}
void range ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::range (I(OFS_PARM0));
}
void VR_SightOfs ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_SightOfs (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void visible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::visible (I(OFS_PARM0));
}
void infront ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::infront (I(OFS_PARM0));
}
void UpdateCharmerGoal ()
{
	float *const qg = qcvm->globals;
	qc::UpdateCharmerGoal ();
	QCPP_DONEG();
}
void HuntCharmer ()
{
	float *const qg = qcvm->globals;
	qc::HuntCharmer ();
	QCPP_DONEG();
}
void FleeCharmer ()
{
	float *const qg = qcvm->globals;
	qc::FleeCharmer ();
	QCPP_DONEG();
}
void StopHuntingCharmer ()
{
	float *const qg = qcvm->globals;
	qc::StopHuntingCharmer ();
	QCPP_DONEG();
}
void HuntTarget ()
{
	float *const qg = qcvm->globals;
	qc::HuntTarget ();
	QCPP_DONEG();
}
void SightSound ()
{
	float *const qg = qcvm->globals;
	qc::SightSound ();
	QCPP_DONEG();
}
void FoundTarget ()
{
	float *const qg = qcvm->globals;
	qc::FoundTarget ();
	QCPP_DONEG();
}
void FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::FindTarget ();
}
void ai_forward ()
{
	float *const qg = qcvm->globals;
	qc::ai_forward (F(OFS_PARM0));
	QCPP_DONEG();
}
void ai_back ()
{
	float *const qg = qcvm->globals;
	qc::ai_back (F(OFS_PARM0));
	QCPP_DONEG();
}
void ai_pain ()
{
	float *const qg = qcvm->globals;
	qc::ai_pain (F(OFS_PARM0));
	QCPP_DONEG();
}
void ai_painforward ()
{
	float *const qg = qcvm->globals;
	qc::ai_painforward (F(OFS_PARM0));
	QCPP_DONEG();
}
void ai_walk ()
{
	float *const qg = qcvm->globals;
	qc::ai_walk (F(OFS_PARM0));
	QCPP_DONEG();
}
void ai_stand ()
{
	float *const qg = qcvm->globals;
	qc::ai_stand ();
	QCPP_DONEG();
}
void ai_turn ()
{
	float *const qg = qcvm->globals;
	qc::ai_turn ();
	QCPP_DONEG();
}
void ai_turn_in_place ()
{
	float *const qg = qcvm->globals;
	qc::ai_turn_in_place ();
	QCPP_DONEG();
}
void ChooseTurn ()
{
	float *const qg = qcvm->globals;
	qc::ChooseTurn (QV(OFS_PARM0));
	QCPP_DONEG();
}
void FacingIdeal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::FacingIdeal ();
}
void CheckAnyAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CheckAnyAttack ();
}
void ai_run_melee ()
{
	float *const qg = qcvm->globals;
	qc::ai_run_melee ();
	QCPP_DONEG();
}
void ai_run_missile ()
{
	float *const qg = qcvm->globals;
	qc::ai_run_missile ();
	QCPP_DONEG();
}
void ai_run_slide ()
{
	float *const qg = qcvm->globals;
	qc::ai_run_slide ();
	QCPP_DONEG();
}
void ai_run_dodge ()
{
	float *const qg = qcvm->globals;
	qc::ai_run_dodge ();
	QCPP_DONEG();
}
void ai_run ()
{
	float *const qg = qcvm->globals;
	qc::ai_run (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
