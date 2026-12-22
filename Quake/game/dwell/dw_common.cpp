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
#include "vr_to.h"
#include "../vr_radiuslist.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dw_missile {76144}; // "dw_missile"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_e2_h_brute_mdl {76148}; // "progs/e2/h_brute.mdl"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// dwell/dw_common.qc:26
float DW_Data ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Data);
	float t0;
	// return cvar_hget(cvarh_vr_dwell_status) == 1;
	t0 = qbi::cvar_hget (G->cvarh_vr_dwell_status) == 1.0f;
	return t0;
}

// dwell/dw_common.qc:32
float DW_SpawnOk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_SpawnOk);
	// if(!DW_Data() || VR_SF_SpawnInhibited())
	if (!qc::DW_Data () || qc::VR_SF_SpawnInhibited (self))
	{
		// remove(self);
		bi::remove (self);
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
	const FnFrame frame (fnum::DW_Tick);
	float f, id;
	// float f = self.frame + 1;
	f = E (G->self)->frame + 1.0f;
	// if(f > self.dw_f1)
	if (f > E (G->self)->dw_f1)
	{
		// if(self.dw_after)
		if (E (G->self)->dw_after)
		{
			// self.dw_after();
			QCALLD (E (G->self)->dw_after);
			// return;
			return;
		}
		// f = self.dw_f0;
		f = E (G->self)->dw_f0;
	}
	// if(f < self.dw_f0) { f = self.dw_f0; }
	if (f < E (G->self)->dw_f0)
	{
		f = E (G->self)->dw_f0;
	}
	// self.frame = f;
	game::self ().set (&qfields::frame, f);
	// self.think = DW_Tick;
	game::self ().set (&qfields::think, G->DW_Tick);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// float id = self.dw_seqid;
	id = E (G->self)->dw_seqid;
	// if(self.dw_ai == DW_AI_STAND)       { ai_stand(); }
	if (E (G->self)->dw_ai == G->TRUE_)
	{
		qc::ai_stand ();
		// else if(self.dw_ai == DW_AI_WALK)   { ai_walk(self.dw_dist); }
	}
	else if (E (G->self)->dw_ai == G->VR_ATT_DAGGER_)
	{
		qc::ai_walk (E (G->self)->dw_dist);
		// else if(self.dw_ai == DW_AI_RUN)    { ai_run(self.dw_dist); }
	}
	else if (E (G->self)->dw_ai == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ai_run (E (G->self)->dw_dist);
		// else if(self.dw_ai == DW_AI_CHARGE) { ai_charge(self.dw_dist); }
	}
	else if (E (G->self)->dw_ai == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ai_charge (game::self (), E (G->self)->dw_dist);
		// else if(self.dw_ai == DW_AI_FACE)   { ai_face(); }
	}
	else if (E (G->self)->dw_ai == G->AID_LAVA_NAILS_)
	{
		qc::ai_face (game::self ());
	}
	// if(self.dw_seqid == id && self.dw_ev) // (not when its AI started another sequence: an attack, a pain)
	if ((E (G->self)->dw_seqid == id) && E (G->self)->dw_ev.bits ())
	{
		// self.dw_ev();
		QCALLD (E (G->self)->dw_ev);
	}
	// };
}

// dwell/dw_common.qc:73
void DW_Seq (float f0, float f1, float kind, float dist, game::Fn ev, game::Fn after)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Seq);
	// self.dw_seqid = self.dw_seqid + 1;
	game::self ().set (&qfields::dw_seqid, E (G->self)->dw_seqid + 1.0f);
	// self.dw_f0 = f0;
	game::self ().set (&qfields::dw_f0, f0);
	// self.dw_f1 = f1;
	game::self ().set (&qfields::dw_f1, f1);
	// self.dw_ai = kind;
	game::self ().set (&qfields::dw_ai, kind);
	// self.dw_dist = dist;
	game::self ().set (&qfields::dw_dist, dist);
	// self.dw_ev = ev;
	game::self ().set (&qfields::dw_ev, ev);
	// self.dw_after = after;
	game::self ().set (&qfields::dw_after, after);
	// self.frame = f0 - 1;
	game::self ().set (&qfields::frame, f0 - 1.0f);
	// DW_Tick();
	qc::DW_Tick ();
	// };
}

// dwell/dw_common.qc:87
void DW_Lie (Ent self)
{
	const FnFrame frame (fnum::DW_Lie);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// };
}

// dwell/dw_common.qc:93
void DW_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Run);
	// self.th_run();
	QCALLD (E (G->self)->th_run);
	// };
}

// dwell/dw_common.qc:99
void DW_UseNamed (Str t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_UseNamed);
	const Ent self = game::self ();
	float keepDelay;
	int keep, kill, ternary;
	// if(t == "") { return; }
	if (QCPP_SEQ (t, qstr::empty))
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
	self.set (&qfields::target, t);
	// self.killtarget = string_null;
	self.set (&qfields::killtarget, G->string_null);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// activator = self.enemy.classname == "player" ? self.enemy : activator;
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		ternary = self->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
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
	const FnFrame frame (fnum::DW_Boom);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// dw_boom_count = dw_boom_count + 1;
	G->dw_boom_count = G->dw_boom_count + 1.0f;
	// WriteCoord(MSG_BROADCAST, org_x);
	qc::WriteCoord (to::everyoneLossy (), org.x);
	// WriteCoord(MSG_BROADCAST, org_y);
	qc::WriteCoord (to::everyoneLossy (), org.y);
	// WriteCoord(MSG_BROADCAST, org_z);
	qc::WriteCoord (to::everyoneLossy (), org.z);
	// };
}

// dwell/dw_common.qc:128
void DW_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileTouch);
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int t0, t2;
	// if(other == self.owner || (other.owner == self.owner && other.classname == self.classname)) { return; }
	t0 = QI (G->other == E (G->self)->owner);
	if (!t0)
	{
		t2 = E (G->self)->owner.ofs ();
		t1 = QI (E (G->other)->owner.ofs () == t2);
		if (t1)
		{
			t2 = QI (QCPP_SEQ (E (G->other)->classname, E (G->self)->classname));
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	if (QF (t0) || QF (t1))
	{
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(other.takedamage && self.dmg > 0) { T_Damage(other, self, self.owner, self.dmg); }
	t0 = QI (E (G->other)->takedamage);
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI (E (G->self)->dmg > 0.0f);
	}
	if (QF (t0) && QF (t1))
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
	}
	// if(self.cnt > 0) { T_RadiusDamage(self, self.owner, self.cnt, other); }
	if (E (G->self)->cnt > 0.0f)
	{
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->cnt, G->other);
	}
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_r_exp3_wav, 1.0f, G->TRUE_);
	// DW_Boom(self.origin);
	qc::DW_Boom (E (G->self)->origin);
	// remove(self);
	bi::remove (G->self);
	// };
}

// dwell/dw_common.qc:144
void DW_MissileBurst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileBurst);
	// other = world;
	G->other = G->world;
	// DW_MissileTouch();
	qc::DW_MissileTouch ();
	// };
}

// dwell/dw_common.qc:151
Ent DW_Missile (Ent self, glm::vec3 org, glm::vec3 vel, Str mdl, float direct, float splash, float life)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Missile);
	int m;
	// entity m = spawn();
	m = bi::spawn ().ofs ();
	// m.owner = self;
	Ent (m).set (&qfields::owner, self);
	// m.enemy = self.enemy;
	Ent (m).set (&qfields::enemy, self->enemy);
	// m.classname = "dw_missile";
	Ent (m).set (&qfields::classname, qstr::dw_missile);
	// m.movetype = MOVETYPE_FLYMISSILE;
	Ent (m).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// m.solid = SOLID_BBOX;
	Ent (m).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setmodel(m, mdl);
	bi::setmodel (Ent (m), mdl);
	// setsize(m, '0 0 0', '0 0 0');
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(m, org);
	bi::setorigin (Ent (m), org);
	// m.velocity = vel;
	Ent (m).set (&qfields::velocity, vel);
	// m.angles = vectoangles(vel);
	Ent (m).set (&qfields::angles, bi::vectoangles (vel));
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
	qc::VR_AI_Tag (self, Ent (m));
	// return m;
	return Ent (m);
}

// dwell/dw_common.qc:176
void DW_MissileHome ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileHome);
	float turn, t0;
	int t1;
	glm::vec3 want, have, v0;
	// if(time >= self.attack_finished)
	if (G->time >= E (G->self)->attack_finished)
	{
		// DW_MissileBurst();
		qc::DW_MissileBurst ();
		// return;
		return;
	}
	// self.think = DW_MissileHome;
	game::self ().set (&qfields::think, G->DW_MissileHome);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 827529);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// if(time > self.pain_finished || !self.enemy || self.enemy.health <= 0) { return; }
	t0 = G->time > E (G->self)->pain_finished;
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (G->self)->enemy));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (E (G->self)->enemy)->health <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		return;
	}
	// vector want = normalize(VR_AI_Origin(self.enemy) + '0 0 10' - self.origin);
	v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) + glm::vec3 (0.0f, 0.0f, 10.0f);
	want = qbi::normalize (v0 - E (G->self)->origin);
	// vector have = normalize(self.velocity);
	have = qbi::normalize (E (G->self)->velocity);
	// float turn = 0.25 + 0.35 * (1 - have * want);
	turn = 0.25f + (0.349999994f * (1.0f - qdot (have, want)));
	// self.velocity = normalize(have + want * turn) * self.lip;
	v0 = qbi::normalize (have + (want * turn)) * E (G->self)->lip;
	game::self ().set (&qfields::velocity, v0);
	// self.angles = vectoangles(self.velocity);
	bi::vectoangles (E (G->self)->velocity);
	QSETV3 (G->self, fld::angles, 827567, QV (OFS_RETURN));
	// };
}

// dwell/dw_common.qc:194
void DW_Blast (Ent inflictor, Ent attacker, float dmg, float radius)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Blast);
	float d, f, take, t0;
	int e;
	// entity e = findradius(inflictor.origin, radius);
	RadiusList victims (E (inflictor)->origin, radius); // (listed first: a victim's own blast links .chain anew)
	e = victims.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.takedamage && e != inflictor && CanDamage(e, inflictor))
		t0 = E (e)->takedamage;
		t0 = t0 && (e != inflictor.ofs ());
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::CanDamage (game::self (), Ent (e), inflictor);
		}
		if (t0 && F (OFS_RETURN))
		{
			// float d = vlen(inflictor.origin - (e.origin + (e.mins + e.maxs) * 0.5));
			d = qbi::vlen (E (inflictor)->origin - (E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f)));
			// float f = 1;
			f = 1.0f;
			// if(d > 32) { f = (sin(0.02 * d + 0.93) * 50 + 50) / 100; } // (radians: 1 at 32 units, 0 at 190)
			if (d > 32.0f)
			{
				t0 = qbi::sin ((0.0199999996f * d) + 0.930000007f) * 50.0f;
				f = (t0 + 50.0f) / 100.0f;
			}
			// float take = rint(f * dmg);
			take = qbi::rint (f * dmg);
			// if(take > 0) { T_Damage(e, inflictor, attacker, take); }
			if (take > 0.0f)
			{
				qc::T_Damage (Ent (e), inflictor, attacker, take);
			}
			// e = e.chain;
		}
		e = victims.next ();
	}
	// }
	// };
}

// dwell/dw_common.qc:213
float DW_BruteCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BruteCheckAttack);
	float t0;
	// if(enemy_range == RANGE_MELEE && CanDamage(self.enemy, self))
	if (G->enemy_range == G->cVR_OffHand && qc::CanDamage (self, self->enemy, self))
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
	t0 = qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 40.0f));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// self.attack_state = AS_MISSILE;
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_common.qc:228
float DW_ConstructCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ConstructCheckAttack);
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
	t0 = qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 35.0f));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// self.attack_state = AS_MISSILE;
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_common.qc:243
float DW_DamageScale (Ent targ, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_DamageScale);
	float t0;
	// if(isVRMelee && attacker.dw_berserk_finished > time) { damage = damage * 11; }
	t0 = isVRMelee != 0.0f;
	if (QI (t0))
	{
		t0 = E (attacker)->dw_berserk_finished > G->time;
	}
	if (isVRMelee && t0)
	{
		damage = damage * 11.0f;
	}
	// if(targ.dw_berserk_finished > time) { damage = ceil(damage * 0.5); }
	if (E (targ)->dw_berserk_finished > G->time)
	{
		damage = qbi::ceil (damage * 0.5f);
	}
	// return damage;
	return damage;
}

// dwell/dw_common.qc:254
void DW_MonsterRow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MonsterRow);
	const Ent self = game::self ();
	float m;
	// float m = self.dw_mon;
	m = self->dw_mon;
	// if(m == DW_MON_KAMIKAZE)
	if (m == G->TRUE_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 19, 6, 0);
		qc::VR_AD_Mon (self, 48.0f, 0.0f, 19.0f, 6.0f, 0.0f);
		// };
		return;
	}
	// else if(m == DW_MON_BRUTE)
	if (m == G->VR_ATT_DAGGER_)
	{
		// cvarh_vr_knockdown_chance_shambler, 211, 199, 233, 221);
		F (54559) = 233.0f;
		F (54562) = 221.0f;
		QCALL (qc::VR_AD_MonKd,
		       34.0f,
		       5.0f,
		       61.0f,
		       10.0f,
		       G->cvarh_vr_corpse_health_shambler,
		       G->cvarh_vr_knockdown_chance_shambler,
		       211.0f,
		       199.0f);
		// self.ad_headmdl = "progs/e2/h_brute.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_e2_h_brute_mdl);
		// };
		return;
	}
	// else if(m == DW_MON_CONSTRUCT)
	if (m == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_ARMOUR, 0, 0, 0, 0);
		qc::VR_AD_Mon (self, 36.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// };
		return;
	}
	// else if(m == DW_MON_D1BOSS)
	if (m == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 125, 16, 0);
		qc::VR_AD_Mon (self, 48.0f, 0.0f, 125.0f, 16.0f, 0.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void DW_Data ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_Data ();
}
void DW_SpawnOk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_SpawnOk (game::self ());
}
void DW_Tick ()
{
	float* const qg = qcvm->globals;
	qc::DW_Tick ();
	QCPP_DONEG ();
}
void DW_Seq ()
{
	float* const qg = qcvm->globals;
	qc::DW_Seq (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), game::Fn (I (OFS_PARM4)), game::Fn (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void DW_Lie ()
{
	float* const qg = qcvm->globals;
	qc::DW_Lie (game::self ());
	QCPP_DONEG ();
}
void DW_Run ()
{
	float* const qg = qcvm->globals;
	qc::DW_Run ();
	QCPP_DONEG ();
}
void DW_UseNamed ()
{
	float* const qg = qcvm->globals;
	qc::DW_UseNamed (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_Boom ()
{
	float* const qg = qcvm->globals;
	qc::DW_Boom (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void DW_MissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::DW_MissileTouch ();
	QCPP_DONEG ();
}
void DW_MissileBurst ()
{
	float* const qg = qcvm->globals;
	qc::DW_MissileBurst ();
	QCPP_DONEG ();
}
void DW_Missile ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_Missile (game::self (),
	                                 QV (OFS_PARM0),
	                                 QV (OFS_PARM1),
	                                 Str (I (OFS_PARM2)),
	                                 F (OFS_PARM3),
	                                 F (OFS_PARM4),
	                                 F (OFS_PARM5))
	                     .ofs ();
}
void DW_MissileHome ()
{
	float* const qg = qcvm->globals;
	qc::DW_MissileHome ();
	QCPP_DONEG ();
}
void DW_Blast ()
{
	float* const qg = qcvm->globals;
	qc::DW_Blast (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void DW_BruteCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_BruteCheckAttack (game::self ());
}
void DW_ConstructCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_ConstructCheckAttack (game::self ());
}
void DW_DamageScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_DamageScale (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void DW_MonsterRow ()
{
	float* const qg = qcvm->globals;
	qc::DW_MonsterRow ();
	QCPP_DONEG ();
}
} // namespace qct
