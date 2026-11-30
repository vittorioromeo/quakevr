// dw_common.cpp -- the game code of QuakeC's dwell/dw_common.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/dwell/dw_common.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int angles = 19;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int DW_Data = 24489;
constexpr int DW_SpawnOk = 24490;
constexpr int DW_Tick = 24491;
constexpr int DW_Seq = 24492;
constexpr int DW_Lie = 24493;
constexpr int DW_Run = 24494;
constexpr int DW_UseNamed = 24495;
constexpr int DW_Boom = 24496;
constexpr int DW_MissileTouch = 24497;
constexpr int DW_MissileBurst = 24498;
constexpr int DW_Missile = 24499;
constexpr int DW_MissileHome = 24500;
constexpr int DW_Blast = 24501;
constexpr int DW_BruteCheckAttack = 24502;
constexpr int DW_ConstructCheckAttack = 24503;
constexpr int DW_DamageScale = 24504;
constexpr int DW_MonsterRow = 24505;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// dwell/dw_common.qc:26
float DW_Data ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Data, 2);
	float t0;
	// return cvar_hget(cvarh_vr_dwell_status) == 1;
	t0 = qbi::cvar_hget(G->cvarh_vr_dwell_status) == 1.0f;
	return t0;
}

// dwell/dw_common.qc:32
float DW_SpawnOk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_SpawnOk, 1);
	// if(!DW_Data() || VR_SF_SpawnInhibited())
	if (!qc::DW_Data() || qc::VR_SF_SpawnInhibited())
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_common.qc:43
void DW_Tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Tick, 5);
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
			return;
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
	game::self ().set (&qfields::frame, f);
	// self.think = DW_Tick;
	game::self ().set (&qfields::think, G->DW_Tick);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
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
	if ((E(G->self)->dw_seqid == id) && E(G->self)->dw_ev.bits ())
	{
		// self.dw_ev();
		QCALLD(E(G->self)->dw_ev);
	}
	// };
}

// dwell/dw_common.qc:73
void DW_Seq (float f0, float f1, float kind, float dist, int ev, int after)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Seq, 20);
	// self.dw_seqid = self.dw_seqid + 1;
	game::self ().set (&qfields::dw_seqid, E(G->self)->dw_seqid + 1.0f);
	// self.dw_f0 = f0;
	game::self ().set (&qfields::dw_f0, f0);
	// self.dw_f1 = f1;
	game::self ().set (&qfields::dw_f1, f1);
	// self.dw_ai = kind;
	game::self ().set (&qfields::dw_ai, kind);
	// self.dw_dist = dist;
	game::self ().set (&qfields::dw_dist, dist);
	// self.dw_ev = ev;
	game::self ().set (&qfields::dw_ev, game::Fn (ev));
	// self.dw_after = after;
	game::self ().set (&qfields::dw_after, game::Fn (after));
	// self.frame = f0 - 1;
	game::self ().set (&qfields::frame, f0 - 1.0f);
	// DW_Tick();
	qc::DW_Tick();
	// };
}

// dwell/dw_common.qc:87
void DW_Lie ()
{
	const FnFrame frame (fnum::DW_Lie, 3);
	const Ent self = game::self ();
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// };
}

// dwell/dw_common.qc:93
void DW_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Run, 2);
	// self.th_run();
	QCALLD(E(G->self)->th_run);
	// };
}

// dwell/dw_common.qc:99
void DW_UseNamed (int t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_UseNamed, 2);
	const Ent self = game::self ();
	float keepDelay;
	int keep, kill, ternary;
	// if(t == "") { return; }
	if (QCPP_SEQ(t, QSTR(53425, "")))
	{
		return;
	}
	// string keep = self.target;
	keep = self->target.id ();
	// string kill = self.killtarget;
	kill = self->killtarget.id ();
	// float keepDelay = self.delay;
	keepDelay = self->delay;
	// self.target = t;
	self.set (&qfields::target, game::Str (t));
	// self.killtarget = string_null;
	self.set (&qfields::killtarget, G->string_null);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// activator = self.enemy.classname == "player" ? self.enemy : activator;
	if (QCPP_SEQ(E(self->enemy)->classname, QSTR(53483, "player")))
	{
		ternary = self->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.target = keep;
	self.set (&qfields::target, game::Str (keep));
	// self.killtarget = kill;
	self.set (&qfields::killtarget, game::Str (kill));
	// self.delay = keepDelay;
	self.set (&qfields::delay, keepDelay);
	// };
}

// dwell/dw_common.qc:117
void DW_Boom (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Boom, 3);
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
}

// dwell/dw_common.qc:128
void DW_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileTouch, 3);
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int t0, t2;
	// if(other == self.owner || (other.owner == self.owner && other.classname == self.classname)) { return; }
	t0 = QI(G->other == E(G->self)->owner);
	if (!t0)
	{
		t2 = E(G->self)->owner.ofs ();
		t1 = QI(E(G->other)->owner.ofs () == t2);
		if (t1)
		{
			t2 = QI(QCPP_SEQ(E(G->other)->classname, E(G->self)->classname));
		}
		t1 = QI(QF(t1) && QF(t2));
	}
	if (QF(t0) || QF(t1))
	{
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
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
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), E(G->self)->dmg);
	}
	// if(self.cnt > 0) { T_RadiusDamage(self, self.owner, self.cnt, other); }
	if (E(G->self)->cnt > 0.0f)
	{
		qc::T_RadiusDamage(G->self.ofs (), QI(E(G->self)->owner.bits ()), E(G->self)->cnt, G->other.ofs ());
	}
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// DW_Boom(self.origin);
	qc::DW_Boom(E(G->self)->origin);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// dwell/dw_common.qc:144
void DW_MissileBurst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileBurst, 2);
	// other = world;
	G->other = G->world;
	// DW_MissileTouch();
	QCPP_CALL(827473, 0, qct::DW_MissileTouch);
	// };
}

// dwell/dw_common.qc:151
int DW_Missile (glm::vec3 org, glm::vec3 vel, int mdl, float direct, float splash, float life)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Missile, 1);
	const Ent self = game::self ();
	int m;
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.owner = self;
	Ent (m).set (&qfields::owner, G->self);
	// m.enemy = self.enemy;
	Ent (m).set (&qfields::enemy, self->enemy);
	// m.classname = "dw_missile";
	Ent (m).set (&qfields::classname, game::Str (QSTR(76144, "dw_missile")));
	// m.movetype = MOVETYPE_FLYMISSILE;
	Ent (m).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// m.solid = SOLID_BBOX;
	Ent (m).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setmodel(m, mdl);
	QBUILTIN(qb::setmodel, m, mdl);
	// setsize(m, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(m, org);
	QBUILTIN(qb::setorigin, m, org);
	// m.velocity = vel;
	Ent (m).set (&qfields::velocity, vel);
	// m.angles = vectoangles(vel);
	QBUILTIN(qb::vectoangles, vel);
	Ent (m).set (&qfields::angles, QV(OFS_RETURN));
	// m.dmg = direct;
	Ent (m).set (&qfields::dmg, direct);
	// m.cnt = splash;
	Ent (m).set (&qfields::cnt, splash);
	// m.touch = DW_MissileTouch;
	Ent (m).set (&qfields::touch, G->DW_MissileTouch);
	// m.think = DW_MissileBurst;
	Ent (m).set (&qfields::think, G->DW_MissileBurst);
	// m.nextthink = time + life;
	Ent (m).set (&qfields::nextthink, G->time + life);
	// m.attack_finished = time + life;
	Ent (m).set (&qfields::attack_finished, G->time + life);
	// VR_AI_Tag(m);
	qc::VR_AI_Tag(m);
	// return m;
	return m;
}

// dwell/dw_common.qc:176
void DW_MissileHome ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileHome, 3);
	float turn, t0;
	int t1;
	glm::vec3 want, have, v0;
	// if(time >= self.attack_finished)
	if (G->time >= E(G->self)->attack_finished)
	{
		// DW_MissileBurst();
		qc::DW_MissileBurst();
		// return;
		return;
	}
	// self.think = DW_MissileHome;
	game::self ().set (&qfields::think, G->DW_MissileHome);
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
		return;
	}
	// vector want = normalize(VR_AI_Origin(self.enemy) + '0 0 10' - self.origin);
	v0 = qc::VR_AI_Origin(QI(E(G->self)->enemy.bits ())) + glm::vec3(0.0f, 0.0f, 10.0f);
	want = qbi::normalize(v0 - E(G->self)->origin);
	// vector have = normalize(self.velocity);
	have = qbi::normalize(E(G->self)->velocity);
	// float turn = 0.25 + 0.35 * (1 - have * want);
	turn = 0.25f + (0.349999994f * (1.0f - qdot(have, want)));
	// self.velocity = normalize(have + want * turn) * self.lip;
	QSETV(OFS_RETURN, qbi::normalize(have + (want * turn)));
	v0 = QV(OFS_RETURN) * E(G->self)->lip;
	game::self ().set (&qfields::velocity, v0);
	// self.angles = vectoangles(self.velocity);
	QBUILTIN(qb::vectoangles, E(G->self)->velocity);
	QSETV3(G->self, fld::angles, 827567, QV(OFS_RETURN));
	// };
}

// dwell/dw_common.qc:194
void DW_Blast (int inflictor, int attacker, float dmg, float radius)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Blast, 3);
	float d, f, take, t0;
	int e;
	// entity e = findradius(inflictor.origin, radius);
	e = QBUILTINI(qb::findradius, E(inflictor)->origin, radius);
	// while(e)
	for (;;)
	{
		frame.loop (1);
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
		e = E(e)->chain.ofs ();
	}
	// }
	// };
}

// dwell/dw_common.qc:213
float DW_BruteCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BruteCheckAttack, 2);
	const Ent self = game::self ();
	float t0;
	// if(enemy_range == RANGE_MELEE && CanDamage(self.enemy, self))
	if (G->enemy_range == G->cVR_OffHand && qc::CanDamage(QI(self->enemy.bits ()), G->self.ofs ()))
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// if(time < self.attack_finished || !enemy_vis) { return FALSE; }
	if ((G->time < self->attack_finished) || (!G->enemy_vis))
	{
		return 0.0f;
	}
	// if(enemy_range == RANGE_FAR) { return FALSE; }
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return 0.0f;
	}
	// if(!VR_AI_ShotReady(self.origin + '0 0 40')) { return FALSE; }
	t0 = qc::VR_AI_ShotReady(self->origin + glm::vec3(0.0f, 0.0f, 40.0f));
	if (!QI(t0))
	{
		return 0.0f;
	}
	// self.attack_state = AS_MISSILE;
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_common.qc:228
float DW_ConstructCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ConstructCheckAttack, 5);
	const Ent self = game::self ();
	float t0;
	// if(time < self.attack_finished || !enemy_vis) { return FALSE; }
	if ((G->time < self->attack_finished) || (!G->enemy_vis))
	{
		return 0.0f;
	}
	// if(enemy_range == RANGE_FAR)
	if (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.attack_state = AS_STRAIGHT;
		self.set (&qfields::attack_state, G->TRUE_);
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_AI_ShotReady(self.origin + '0 0 35')) { return FALSE; }
	t0 = qc::VR_AI_ShotReady(self->origin + glm::vec3(0.0f, 0.0f, 35.0f));
	if (!QI(t0))
	{
		return 0.0f;
	}
	// self.attack_state = AS_MISSILE;
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_common.qc:243
float DW_DamageScale (int targ, int attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_DamageScale, 2);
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
	return damage;
}

// dwell/dw_common.qc:254
void DW_MonsterRow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MonsterRow, 3);
	const Ent self = game::self ();
	float m;
	// float m = self.dw_mon;
	m = self->dw_mon;
	// if(m == DW_MON_KAMIKAZE)
	if (m == G->TRUE_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 19, 6, 0);
		qc::VR_AD_Mon(48.0f, 0.0f, 19.0f, 6.0f, 0.0f);
		// };
		return;
	}
	// else if(m == DW_MON_BRUTE)
	if (m == G->VR_ATT_DAGGER_)
	{
		// cvarh_vr_knockdown_chance_shambler, 211, 199, 233, 221);
		F(54559) = 233.0f;
		F(54562) = 221.0f;
		QCALL(qc::VR_AD_MonKd, 34.0f, 5.0f, 61.0f, 10.0f, G->cvarh_vr_corpse_health_shambler, G->cvarh_vr_knockdown_chance_shambler, 211.0f, 199.0f);
		// self.ad_headmdl = "progs/e2/h_brute.mdl";
		self.set (&qfields::ad_headmdl, game::Str (QSTR(76148, "progs/e2/h_brute.mdl")));
		// };
		return;
	}
	// else if(m == DW_MON_CONSTRUCT)
	if (m == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_ARMOUR, 0, 0, 0, 0);
		qc::VR_AD_Mon(36.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// };
		return;
	}
	// else if(m == DW_MON_D1BOSS)
	if (m == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 125, 16, 0);
		qc::VR_AD_Mon(48.0f, 0.0f, 125.0f, 16.0f, 0.0f);
	}
	// };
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
