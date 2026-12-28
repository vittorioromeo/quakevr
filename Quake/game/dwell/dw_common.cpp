// dw_common.cpp -- the game code of QuakeC's dwell/dw_common.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int nextthink = 46;
constexpr int angles = 19;
} // namespace fld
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
	return float (qbi::cvar_hget (G->cvarh_vr_dwell_status) == 1.0f);
}

// dwell/dw_common.qc:32
float DW_SpawnOk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_SpawnOk);
	if (!qc::DW_Data () || qc::VR_SF_SpawnInhibited (self))
	{
		bi::remove (self);
		return 0.0f;
	}
	return 1.0f;
}

// dwell/dw_common.qc:43
void DW_Tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Tick);
	float f = E (G->self)->frame + 1.0f;
	if (f > E (G->self)->dw_f1)
	{
		if (E (G->self)->dw_after)
		{
			QCALLD (E (G->self)->dw_after);
			return;
		}
		f = E (G->self)->dw_f0;
	}
	if (f < E (G->self)->dw_f0)
	{
		f = E (G->self)->dw_f0;
	}
	game::self ().set (&qfields::frame, f);
	game::self ().set (&qfields::think, game::Fn (fnum::DW_Tick));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	float id = E (G->self)->dw_seqid;
	if (E (G->self)->dw_ai == qk::DW_AI_STAND)
	{
		qc::ai_stand ();
	}
	else if (E (G->self)->dw_ai == qk::DW_AI_WALK)
	{
		qc::ai_walk (E (G->self)->dw_dist);
	}
	else if (E (G->self)->dw_ai == qk::DW_AI_RUN)
	{
		qc::ai_run (E (G->self)->dw_dist);
	}
	else if (E (G->self)->dw_ai == qk::DW_AI_CHARGE)
	{
		qc::ai_charge (game::self (), E (G->self)->dw_dist);
	}
	else if (E (G->self)->dw_ai == qk::DW_AI_FACE)
	{
		qc::ai_face (game::self ());
	}
	// (not when its AI started another sequence: an attack, a pain)
	if ((E (G->self)->dw_seqid == id) && E (G->self)->dw_ev.bits ())
	{
		QCALLD (E (G->self)->dw_ev);
	}
}

// dwell/dw_common.qc:73
void DW_Seq (float f0, float f1, float kind, float dist, game::Fn ev, game::Fn after)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Seq);
	game::self ().set (&qfields::dw_seqid, E (G->self)->dw_seqid + 1.0f);
	game::self ().set (&qfields::dw_f0, f0);
	game::self ().set (&qfields::dw_f1, f1);
	game::self ().set (&qfields::dw_ai, kind);
	game::self ().set (&qfields::dw_dist, dist);
	game::self ().set (&qfields::dw_ev, ev);
	game::self ().set (&qfields::dw_after, after);
	game::self ().set (&qfields::frame, f0 - 1.0f);
	qc::DW_Tick ();
}

// dwell/dw_common.qc:87
void DW_Lie (Ent self)
{
	const FnFrame frame (fnum::DW_Lie);
	self.set (&qfields::nextthink, -1.0f);
}

// dwell/dw_common.qc:93
void DW_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Run);
	QCALLD (E (G->self)->th_run);
}

// dwell/dw_common.qc:99
void DW_UseNamed (Str t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_UseNamed);
	const Ent self = game::self ();
	int ternary;
	if (QCPP_SEQ (t, qstr::empty))
	{
		return;
	}
	int keep = self->target.id ();
	int kill = self->killtarget.id ();
	float keepDelay = self->delay;
	self.set (&qfields::target, t);
	self.set (&qfields::killtarget, G->string_null);
	self.set (&qfields::delay, 0.0f);
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		ternary = self->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	qc::SUB_UseTargets ();
	self.set (&qfields::target, game::Str (keep));
	self.set (&qfields::killtarget, game::Str (kill));
	self.set (&qfields::delay, keepDelay);
}

// dwell/dw_common.qc:117
void DW_Boom (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Boom);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	G->dw_boom_count = G->dw_boom_count + 1.0f;
	qc::WriteCoord (to::everyoneLossy (), org.x);
	qc::WriteCoord (to::everyoneLossy (), org.y);
	qc::WriteCoord (to::everyoneLossy (), org.z);
}

// dwell/dw_common.qc:128
void DW_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileTouch);
	if ((G->other == E (G->self)->owner) || ((E (G->other)->owner.ofs () == E (G->self)->owner.ofs ()) &&
	                                         QCPP_SEQ (E (G->other)->classname, E (G->self)->classname)))
	{
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	if (E (G->other)->takedamage && (E (G->self)->dmg > 0.0f))
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
	}
	if (E (G->self)->cnt > 0.0f)
	{
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->cnt, G->other);
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_r_exp3_wav, 1.0f, qk::ATTN_NORM);
	qc::DW_Boom (E (G->self)->origin);
	bi::remove (G->self);
}

// dwell/dw_common.qc:144
void DW_MissileBurst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileBurst);
	G->other = G->world;
	qc::DW_MissileTouch ();
}

// dwell/dw_common.qc:151
Ent DW_Missile (Ent self, glm::vec3 org, glm::vec3 vel, Str mdl, float direct, float splash, float life)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Missile);
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::owner, self);
	Ent (m).set (&qfields::enemy, self->enemy);
	Ent (m).set (&qfields::classname, qstr::dw_missile);
	Ent (m).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (m).set (&qfields::solid, qk::SOLID_BBOX);
	bi::setmodel (Ent (m), mdl);
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (m), org);
	Ent (m).set (&qfields::velocity, vel);
	Ent (m).set (&qfields::angles, bi::vectoangles (vel));
	Ent (m).set (&qfields::dmg, direct);
	Ent (m).set (&qfields::cnt, splash);
	Ent (m).set (&qfields::touch, game::Fn (fnum::DW_MissileTouch));
	Ent (m).set (&qfields::think, game::Fn (fnum::DW_MissileBurst));
	Ent (m).set (&qfields::nextthink, G->time + life);
	Ent (m).set (&qfields::attack_finished, G->time + life);
	qc::VR_AI_Tag (self, Ent (m));
	return Ent (m);
}

// dwell/dw_common.qc:176
void DW_MissileHome ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MissileHome);
	if (G->time >= E (G->self)->attack_finished)
	{
		qc::DW_MissileBurst ();
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::DW_MissileHome));
	QSETF (G->self, fld::nextthink, 827529, G->time + 0.100000001f);
	if ((G->time > E (G->self)->pain_finished) || QCPP_ENOT (E (G->self)->enemy) || (E (E (G->self)->enemy)->health <= 0.0f))
	{
		return;
	}
	glm::vec3 v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) + glm::vec3 (0.0f, 0.0f, 10.0f);
	glm::vec3 want = qbi::normalize (v0 - E (G->self)->origin);
	glm::vec3 have = qbi::normalize (E (G->self)->velocity);
	float turn = 0.25f + (0.349999994f * (1.0f - qdot (have, want)));
	game::self ().set (&qfields::velocity, qbi::normalize (have + (want * turn)) * E (G->self)->lip);
	bi::vectoangles (E (G->self)->velocity);
	QSETV3 (G->self, fld::angles, 827567, QV (OFS_RETURN));
}

// dwell/dw_common.qc:194
void DW_Blast (Ent inflictor, Ent attacker, float dmg, float radius)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Blast);
	float t90;
	RadiusList victims (E (inflictor)->origin, radius); // (listed first: a victim's own blast links .chain anew)
	int e = victims.next ();
	while (frame.turn () && e)
	{
		float t0 = E (e)->takedamage && (e != inflictor.ofs ());
		if (QI (t0))
		{
			t90 = qc::CanDamage (game::self (), Ent (e), inflictor);
		}
		if (t0 && t90)
		{
			float d = qbi::vlen (E (inflictor)->origin - (E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f)));
			float f = 1.0f;
			// (radians: 1 at 32 units, 0 at 190)
			if (d > 32.0f)
			{
				f = ((qbi::sin ((0.0199999996f * d) + 0.930000007f) * 50.0f) + 50.0f) / 100.0f;
			}
			float take = qbi::rint (f * dmg);
			if (take > 0.0f)
			{
				qc::T_Damage (Ent (e), inflictor, attacker, take);
			}
		}
		e = victims.next ();
	}
}

// dwell/dw_common.qc:213
float DW_BruteCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BruteCheckAttack);
	if (G->enemy_range == qk::RANGE_MELEE && qc::CanDamage (self, self->enemy, self))
	{
		self.set (&qfields::attack_state, qk::AS_MELEE);
		return 1.0f;
	}
	if ((G->time < self->attack_finished) || (!G->enemy_vis))
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_FAR)
	{
		return 0.0f;
	}
	if (!QI (qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 40.0f))))
	{
		return 0.0f;
	}
	self.set (&qfields::attack_state, qk::AS_MISSILE);
	return 1.0f;
}

// dwell/dw_common.qc:228
float DW_ConstructCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ConstructCheckAttack);
	if ((G->time < self->attack_finished) || (!G->enemy_vis))
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_FAR)
	{
		self.set (&qfields::attack_state, qk::AS_STRAIGHT);
		return 0.0f;
	}
	if (!QI (qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 35.0f))))
	{
		return 0.0f;
	}
	self.set (&qfields::attack_state, qk::AS_MISSILE);
	return 1.0f;
}

// dwell/dw_common.qc:243
float DW_DamageScale (Ent targ, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_DamageScale);
	if (isVRMelee && (E (attacker)->dw_berserk_finished > G->time))
	{
		damage = damage * 11.0f;
	}
	if (E (targ)->dw_berserk_finished > G->time)
	{
		damage = qbi::ceil (damage * 0.5f);
	}
	return damage;
}

// dwell/dw_common.qc:254
void DW_MonsterRow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_MonsterRow);
	const Ent self = game::self ();
	float m = self->dw_mon;
	if (m == qk::DW_MON_KAMIKAZE)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 19, 6, 0);
		qc::VR_AD_Mon (self, 48.0f, 0.0f, 19.0f, 6.0f, 0.0f);
		return;
	}
	if (m == qk::DW_MON_BRUTE)
	{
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
		self.set (&qfields::ad_headmdl, qstr::progs_e2_h_brute_mdl);
		return;
	}
	if (m == qk::DW_MON_CONSTRUCT)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_ARMOUR, 0, 0, 0, 0);
		qc::VR_AD_Mon (self, 36.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		return;
	}
	if (m == qk::DW_MON_D1BOSS)
	{
		// VR_AD_Mon(VR_ADM_OURS | VR_ADM_NOHEAD, 0, 125, 16, 0);
		qc::VR_AD_Mon (self, 48.0f, 0.0f, 125.0f, 16.0f, 0.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
