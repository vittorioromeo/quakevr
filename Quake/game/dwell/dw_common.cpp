// dw_common.cpp -- the game code of QuakeC's dwell/dw_common.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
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
constexpr int frame = 30;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int dw_seqid = 844;
constexpr int dw_f0 = 840;
constexpr int dw_f1 = 841;
constexpr int dw_ai = 842;
constexpr int dw_dist = 843;
constexpr int dw_ev = 845;
constexpr int dw_after = 846;
constexpr int target = 90;
constexpr int killtarget = 459;
constexpr int delay = 512;
constexpr int owner = 95;
constexpr int enemy = 75;
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int dmg = 518;
constexpr int cnt = 519;
constexpr int touch = 42;
constexpr int attack_finished = 475;
constexpr int attack_state = 473;
constexpr int ad_headmdl = 3242;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int pointcontents = 36;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int findradius = 20;
} // namespace qb
} // namespace

namespace qc
{

// dwell/dw_common.qc:26
float DW_Data ()
{
	QCPP_ENTERF(24489, 2);
	float t0;
	// return cvar_hget(cvarh_vr_dwell_status) == 1;
	t0 = qbi::cvar_hget(G->cvarh_vr_dwell_status) == 1.0f;
	return QRET(t0);
}

// dwell/dw_common.qc:32
float DW_SpawnOk ()
{
	QCPP_ENTERF(24490, 1);
	// if(!DW_Data() || VR_SF_SpawnInhibited())
	if (!qc::DW_Data() || qc::VR_SF_SpawnInhibited())
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return FALSE;
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// dwell/dw_common.qc:43
void DW_Tick ()
{
	QCPP_ENTERF(24491, 5);
	float f, id;
	// float f = self.frame + 1;
	f = E(G->self)->frame + 1.0f;
	// if(f > self.dw_f1)
	if (f > E(G->self)->dw_f1)
	{
		// if(self.dw_after)
		if (E(G->self)->dw_after)
		{
			// self.dw_after();
			QCALLD(E(G->self)->dw_after);
			// return;
			QCPP_LEAVE(); return;
		}
		// f = self.dw_f0;
		f = E(G->self)->dw_f0;
	}
	// if(f < self.dw_f0) { f = self.dw_f0; }
	if (f < E(G->self)->dw_f0)
	{
		f = E(G->self)->dw_f0;
	}
	// self.frame = f;
	QSETF(G->self, fld::frame, 827305, f);
	// self.think = DW_Tick;
	QSETI(G->self, fld::think, 827307, G->DW_Tick);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 827310, G->time + 0.100000001f);
	// float id = self.dw_seqid;
	id = E(G->self)->dw_seqid;
	// if(self.dw_ai == DW_AI_STAND)       { ai_stand(); }
	if (E(G->self)->dw_ai == G->TRUE_)
	{
		qc::ai_stand();
		// else if(self.dw_ai == DW_AI_WALK)   { ai_walk(self.dw_dist); }
	}
	else if (E(G->self)->dw_ai == G->VR_ATT_DAGGER_)
	{
		qc::ai_walk(E(G->self)->dw_dist);
		// else if(self.dw_ai == DW_AI_RUN)    { ai_run(self.dw_dist); }
	}
	else if (E(G->self)->dw_ai == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ai_run(E(G->self)->dw_dist);
		// else if(self.dw_ai == DW_AI_CHARGE) { ai_charge(self.dw_dist); }
	}
	else if (E(G->self)->dw_ai == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ai_charge(E(G->self)->dw_dist);
		// else if(self.dw_ai == DW_AI_FACE)   { ai_face(); }
	}
	else if (E(G->self)->dw_ai == G->AID_LAVA_NAILS_)
	{
		qc::ai_face();
	}
	// if(self.dw_seqid == id && self.dw_ev) // (not when its AI started another sequence: an attack, a pain)
	if ((E(G->self)->dw_seqid == id) && QF(E(G->self)->dw_ev))
	{
		// self.dw_ev();
		QCALLD(E(G->self)->dw_ev);
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:73
void DW_Seq (float f0, float f1, float kind, float dist, int ev, int after)
{
	QCPP_ENTERF(24492, 20);
	// self.dw_seqid = self.dw_seqid + 1;
	QSETF(G->self, fld::dw_seqid, 827350, E(G->self)->dw_seqid + 1.0f);
	// self.dw_f0 = f0;
	QSETF(G->self, fld::dw_f0, 827352, f0);
	// self.dw_f1 = f1;
	QSETF(G->self, fld::dw_f1, 827354, f1);
	// self.dw_ai = kind;
	QSETF(G->self, fld::dw_ai, 827356, kind);
	// self.dw_dist = dist;
	QSETF(G->self, fld::dw_dist, 827358, dist);
	// self.dw_ev = ev;
	QSETI(G->self, fld::dw_ev, 827360, ev);
	// self.dw_after = after;
	QSETI(G->self, fld::dw_after, 827362, after);
	// self.frame = f0 - 1;
	QSETF(G->self, fld::frame, 827365, f0 - 1.0f);
	// DW_Tick();
	qc::DW_Tick();
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:87
void DW_Lie ()
{
	QCPP_ENTERF(24493, 3);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 827369, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:93
void DW_Run ()
{
	QCPP_ENTERF(24494, 2);
	// self.th_run();
	QCALLD(E(G->self)->th_run);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:99
void DW_UseNamed (int t)
{
	QCPP_ENTERF(24495, 2);
	float keepDelay;
	int keep, kill, ternary;
	// if(t == "") { return; }
	if (QCPP_SEQ(t, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// string keep = self.target;
	keep = E(G->self)->target;
	// string kill = self.killtarget;
	kill = E(G->self)->killtarget;
	// float keepDelay = self.delay;
	keepDelay = E(G->self)->delay;
	// self.target = t;
	QSETI(G->self, fld::target, 827381, t);
	// self.killtarget = string_null;
	QSETI(G->self, fld::killtarget, 827383, G->string_null);
	// self.delay = 0;
	QSETF(G->self, fld::delay, 827385, 0.0f);
	// activator = self.enemy.classname == "player" ? self.enemy : activator;
	if (QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player")))
	{
		ternary = E(G->self)->enemy;
	}
	else
	{
		ternary = G->activator;
	}
	G->activator = ternary;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.target = keep;
	QSETI(G->self, fld::target, 827396, keep);
	// self.killtarget = kill;
	QSETI(G->self, fld::killtarget, 827398, kill);
	// self.delay = keepDelay;
	QSETF(G->self, fld::delay, 827400, keepDelay);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:117
void DW_Boom (glm::vec3 org)
{
	QCPP_ENTERF(24496, 3);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// dw_boom_count = dw_boom_count + 1;
	G->dw_boom_count = G->dw_boom_count + 1.0f;
	// WriteCoord(MSG_BROADCAST, org_x);
	qc::WriteCoord(G->cVR_OffHand, org.x);
	// WriteCoord(MSG_BROADCAST, org_y);
	qc::WriteCoord(G->cVR_OffHand, org.y);
	// WriteCoord(MSG_BROADCAST, org_z);
	qc::WriteCoord(G->cVR_OffHand, org.z);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:128
void DW_MissileTouch ()
{
	QCPP_ENTERF(24497, 3);
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int t0, t2;
	// if(other == self.owner || (other.owner == self.owner && other.classname == self.classname)) { return; }
	t0 = QI(G->other == E(G->self)->owner);
	if (!t0)
	{
		t2 = E(G->self)->owner;
		t1 = QI(E(G->other)->owner == t2);
		if (t1)
		{
			t2 = QI(QCPP_SEQ(E(G->other)->classname, E(G->self)->classname));
		}
		t1 = QI(QF(t1) && QF(t2));
	}
	if (QF(t0) || QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.takedamage && self.dmg > 0) { T_Damage(other, self, self.owner, self.dmg); }
	t0 = QI(E(G->other)->takedamage);
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI(E(G->self)->dmg > 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg);
	}
	// if(self.cnt > 0) { T_RadiusDamage(self, self.owner, self.cnt, other); }
	if (E(G->self)->cnt > 0.0f)
	{
		qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), E(G->self)->cnt, G->other);
	}
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// DW_Boom(self.origin);
	qc::DW_Boom(E(G->self)->origin);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:144
void DW_MissileBurst ()
{
	QCPP_ENTERF(24498, 2);
	// other = world;
	G->other = G->world;
	// DW_MissileTouch();
	QCPP_CALL(827473, 0, qct::DW_MissileTouch);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:151
int DW_Missile (glm::vec3 org, glm::vec3 vel, int mdl, float direct, float splash, float life)
{
	QCPP_ENTERF(24499, 1);
	int m;
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.owner = self;
	QSETI(m, fld::owner, 827477, G->self);
	// m.enemy = self.enemy;
	QSETI(m, fld::enemy, 827480, E(G->self)->enemy);
	// m.classname = "dw_missile";
	QSETI(m, fld::classname, 827482, QSTR(76144, "dw_missile"));
	// m.movetype = MOVETYPE_FLYMISSILE;
	QSETF(m, fld::movetype, 827484, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// m.solid = SOLID_BBOX;
	QSETF(m, fld::solid, 827486, G->VR_ATT_DAGGER_);
	// setmodel(m, mdl);
	QBUILTIN(qb::setmodel, m, mdl);
	// setsize(m, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(m, org);
	QBUILTIN(qb::setorigin, m, org);
	// m.velocity = vel;
	QSETV3(m, fld::velocity, 827498, vel);
	// m.angles = vectoangles(vel);
	QBUILTIN(qb::vectoangles, vel);
	QSETV3(m, fld::angles, 827502, QV(OFS_RETURN));
	// m.dmg = direct;
	QSETF(m, fld::dmg, 827504, direct);
	// m.cnt = splash;
	QSETF(m, fld::cnt, 827506, splash);
	// m.touch = DW_MissileTouch;
	QSETI(m, fld::touch, 827508, G->DW_MissileTouch);
	// m.think = DW_MissileBurst;
	QSETI(m, fld::think, 827510, G->DW_MissileBurst);
	// m.nextthink = time + life;
	QSETF(m, fld::nextthink, 827513, G->time + life);
	// m.attack_finished = time + life;
	QSETF(m, fld::attack_finished, 827516, G->time + life);
	// VR_AI_Tag(m);
	qc::VR_AI_Tag(m);
	// return m;
	return QRET(m);
}

// dwell/dw_common.qc:176
void DW_MissileHome ()
{
	QCPP_ENTERF(24500, 3);
	float turn, t0;
	int t1;
	glm::vec3 want, have, v0;
	// if(time >= self.attack_finished)
	if (G->time >= E(G->self)->attack_finished)
	{
		// DW_MissileBurst();
		qc::DW_MissileBurst();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = DW_MissileHome;
	QSETI(G->self, fld::think, 827526, G->DW_MissileHome);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 827529);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if(time > self.pain_finished || !self.enemy || self.enemy.health <= 0) { return; }
	t0 = G->time > E(G->self)->pain_finished;
	if (!QI(t0))
	{
		t1 = QI(QCPP_ENOT(E(G->self)->enemy));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(E(G->self)->enemy)->health <= 0.0f);
	}
	if (t0 || QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// vector want = normalize(VR_AI_Origin(self.enemy) + '0 0 10' - self.origin);
	v0 = qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))) + glm::vec3(0.0f, 0.0f, 10.0f);
	want = qbi::normalize(v0 - E(G->self)->origin);
	// vector have = normalize(self.velocity);
	have = qbi::normalize(E(G->self)->velocity);
	// float turn = 0.25 + 0.35 * (1 - have * want);
	turn = 0.25f + (0.349999994f * (1.0f - qdot(have, want)));
	// self.velocity = normalize(have + want * turn) * self.lip;
	QSETV(OFS_RETURN, qbi::normalize(have + (want * turn)));
	v0 = QV(OFS_RETURN) * E(G->self)->lip;
	QSETV3(G->self, fld::velocity, 827563, v0);
	// self.angles = vectoangles(self.velocity);
	QBUILTIN(qb::vectoangles, E(G->self)->velocity);
	QSETV3(G->self, fld::angles, 827567, QV(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:194
void DW_Blast (int inflictor, int attacker, float dmg, float radius)
{
	QCPP_ENTERF(24501, 3);
	float d, f, take, t0;
	int e;
	// entity e = findradius(inflictor.origin, radius);
	e = QBUILTINI(qb::findradius, E(inflictor)->origin, radius);
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.takedamage && e != inflictor && CanDamage(e, inflictor))
		t0 = E(e)->takedamage;
		t0 = t0 && (e != inflictor);
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::CanDamage(e, inflictor);
		}
		if (t0 && F(OFS_RETURN))
		{
			// float d = vlen(inflictor.origin - (e.origin + (e.mins + e.maxs) * 0.5));
			d = qbi::vlen(E(inflictor)->origin - (E(e)->origin + ((E(e)->mins + E(e)->maxs) * 0.5f)));
			// float f = 1;
			f = 1.0f;
			// if(d > 32) { f = (sin(0.02 * d + 0.93) * 50 + 50) / 100; } // (radians: 1 at 32 units, 0 at 190)
			if (d > 32.0f)
			{
				t0 = qbi::sin((0.0199999996f * d) + 0.930000007f) * 50.0f;
				f = (t0 + 50.0f) / 100.0f;
			}
			// float take = rint(f * dmg);
			take = qbi::rint(f * dmg);
			// if(take > 0) { T_Damage(e, inflictor, attacker, take); }
			if (take > 0.0f)
			{
				qc::T_Damage(e, inflictor, attacker, take);
			}
			// e = e.chain;
		}
		e = E(e)->chain;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_common.qc:213
float DW_BruteCheckAttack ()
{
	QCPP_ENTERF(24502, 2);
	float t0;
	// if(enemy_range == RANGE_MELEE && CanDamage(self.enemy, self))
	if (G->enemy_range == G->cVR_OffHand && qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self))
	{
		// self.attack_state = AS_MELEE;
		QSETF(G->self, fld::attack_state, 827624, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(time < self.attack_finished || !enemy_vis) { return FALSE; }
	if ((G->time < E(G->self)->attack_finished) || (!G->enemy_vis))
	{
		return QRET(0.0f);
	}
	// if(enemy_range == RANGE_FAR) { return FALSE; }
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(0.0f);
	}
	// if(!VR_AI_ShotReady(self.origin + '0 0 40')) { return FALSE; }
	t0 = qc::VR_AI_ShotReady(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 40.0f));
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// self.attack_state = AS_MISSILE;
	QSETF(G->self, fld::attack_state, 827642, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return QRET(G->TRUE_);
}

// dwell/dw_common.qc:228
float DW_ConstructCheckAttack ()
{
	QCPP_ENTERF(24503, 5);
	float t0;
	// if(time < self.attack_finished || !enemy_vis) { return FALSE; }
	if ((G->time < E(G->self)->attack_finished) || (!G->enemy_vis))
	{
		return QRET(0.0f);
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.attack_state = AS_STRAIGHT;
		QSETF(G->self, fld::attack_state, 827653, G->TRUE_);
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!VR_AI_ShotReady(self.origin + '0 0 35')) { return FALSE; }
	t0 = qc::VR_AI_ShotReady(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 35.0f));
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// self.attack_state = AS_MISSILE;
	QSETF(G->self, fld::attack_state, 827662, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return QRET(G->TRUE_);
}

// dwell/dw_common.qc:243
float DW_DamageScale (int targ, int attacker, float damage, float isVRMelee)
{
	QCPP_ENTERF(24504, 2);
	float t0;
	// if(isVRMelee && attacker.dw_berserk_finished > time) { damage = damage * 11; }
	t0 = isVRMelee != 0.0f;
	if (QI(t0))
	{
		t0 = E(attacker)->dw_berserk_finished > G->time;
	}
	if (isVRMelee && t0)
	{
		damage = damage * 11.0f;
	}
	// if(targ.dw_berserk_finished > time) { damage = ceil(damage * 0.5); }
	if (E(targ)->dw_berserk_finished > G->time)
	{
		damage = qbi::ceil(damage * 0.5f);
	}
	// return damage;
	return QRET(damage);
}

// dwell/dw_common.qc:254
void DW_MonsterRow ()
{
	QCPP_ENTERF(24505, 3);
	float m;
	// float m = self.dw_mon;
	m = E(G->self)->dw_mon;
	// if(m == DW_MON_KAMIKAZE)
	if (m == G->TRUE_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 19, 6, 0);
		qc::VR_AD_Mon(48.0f, 0.0f, 19.0f, 6.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(m == DW_MON_BRUTE)
	if (m == G->VR_ATT_DAGGER_)
	{
		// cvarh_vr_knockdown_chance_shambler, 211, 199, 233, 221);
		F(54559) = 233.0f;
		F(54562) = 221.0f;
		QCALL(qc::VR_AD_MonKd, 34.0f, 5.0f, 61.0f, 10.0f, G->cvarh_vr_corpse_health_shambler, G->cvarh_vr_knockdown_chance_shambler, 211.0f, 199.0f);
		// self.ad_headmdl = "progs/e2/h_brute.mdl";
		QSETI(G->self, fld::ad_headmdl, 827702, QSTR(76148, "progs/e2/h_brute.mdl"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(m == DW_MON_CONSTRUCT)
	if (m == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_ARMOUR, 0, 0, 0, 0);
		qc::VR_AD_Mon(36.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(m == DW_MON_D1BOSS)
	if (m == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 125, 16, 0);
		qc::VR_AD_Mon(48.0f, 0.0f, 125.0f, 16.0f, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void DW_Data ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DW_Data ();
}
void DW_SpawnOk ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DW_SpawnOk ();
}
void DW_Tick ()
{
	float *const qg = qcvm->globals;
	qc::DW_Tick ();
	QCPP_DONEG();
}
void DW_Seq ()
{
	float *const qg = qcvm->globals;
	qc::DW_Seq (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void DW_Lie ()
{
	float *const qg = qcvm->globals;
	qc::DW_Lie ();
	QCPP_DONEG();
}
void DW_Run ()
{
	float *const qg = qcvm->globals;
	qc::DW_Run ();
	QCPP_DONEG();
}
void DW_UseNamed ()
{
	float *const qg = qcvm->globals;
	qc::DW_UseNamed (I(OFS_PARM0));
	QCPP_DONEG();
}
void DW_Boom ()
{
	float *const qg = qcvm->globals;
	qc::DW_Boom (QV(OFS_PARM0));
	QCPP_DONEG();
}
void DW_MissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::DW_MissileTouch ();
	QCPP_DONEG();
}
void DW_MissileBurst ()
{
	float *const qg = qcvm->globals;
	qc::DW_MissileBurst ();
	QCPP_DONEG();
}
void DW_Missile ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::DW_Missile (QV(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void DW_MissileHome ()
{
	float *const qg = qcvm->globals;
	qc::DW_MissileHome ();
	QCPP_DONEG();
}
void DW_Blast ()
{
	float *const qg = qcvm->globals;
	qc::DW_Blast (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void DW_BruteCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DW_BruteCheckAttack ();
}
void DW_ConstructCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DW_ConstructCheckAttack ();
}
void DW_DamageScale ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DW_DamageScale (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void DW_MonsterRow ()
{
	float *const qg = qcvm->globals;
	qc::DW_MonsterRow ();
	QCPP_DONEG();
}
} // namespace qct
