// vr_mg3_orb.cpp -- the game code of QuakeC's vr_mg3_orb.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_orb.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Orb_Available = 8678;
constexpr int MG3_PainLightning = 8679;
constexpr int OrbCheckAttack = 8680;
constexpr int OrbAttackFinished = 8681;
constexpr int Orb_idlesound = 8682;
constexpr int orb_stand1 = 8683;
constexpr int orb_walk1 = 8684;
constexpr int orb_side1 = 8685;
constexpr int orb_run1 = 8686;
constexpr int orb_fast1 = 8687;
constexpr int orb_fast2 = 8688;
constexpr int orb_fast3 = 8689;
constexpr int orb_fast4 = 8690;
constexpr int orb_fast5 = 8691;
constexpr int orb_pain1 = 8692;
constexpr int orb_pain2 = 8693;
constexpr int orb_pain3 = 8694;
constexpr int orb_pain4 = 8695;
constexpr int orb_death1 = 8696;
constexpr int orb_death2 = 8697;
constexpr int orb_death3 = 8698;
constexpr int orb_death4 = 8699;
constexpr int orb_death_touch = 8700;
constexpr int orb_die = 8701;
constexpr int Orb_Pain = 8702;
constexpr int Orb_Missile = 8703;
constexpr int orb_blast = 8704;
constexpr int T_OrbTouch = 8705;
constexpr int monster_orb_precache = 8706;
constexpr int monster_orb = 8707;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_orb {53627}; // "monster_orb"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm orb_sphere {63072}; // "orb_sphere"
constexpr game::StrImm owned_mg3_orb_orb_death_wav {63067}; // "owned/mg3/orb/orb_death.wav"
constexpr game::StrImm owned_mg3_orb_orb_pain_wav {63068}; // "owned/mg3/orb/orb_pain.wav"
constexpr game::StrImm owned_mg3_progs_rogue_sphere_mdl {63066}; // "owned/mg3/progs/rogue/sphere.mdl"
constexpr game::StrImm owned_mg3_progs_teleporter_eye_blink {56461}; // "owned/mg3/progs/teleporter_eye_blink.mdl"
constexpr game::StrImm wizard_hit_wav {55610}; // "wizard/hit.wav"
constexpr game::StrImm wizard_wattack_wav {53532}; // "wizard/wattack.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_orb.qc:39
float MG3_Orb_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Orb_Available);
	float t0 = bi::fileexists (qstr::owned_mg3_progs_teleporter_eye_blink);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_sphere_mdl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_orb.qc:52
void MG3_PainLightning (Ent self, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_PainLightning);
	glm::vec3 tang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// (a positive pitch: above the horizon)
	tang.x = (qbi::random () * 180.0f) + 180.0f;
	tang.y = qbi::random () * 360.0f;
	bi::makevectors (tang);
	glm::vec3 org = self->origin + p;
	bi::traceline (org, org + (G->v_forward * 1000.0f), 1.0f, self);
	qc::sound (self, qk::CHAN_BODY, qstr::misc_power_wav, 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING3);
	qc::WriteEntity (to::everyoneLossy (), self);
	// (Quake VR's beam id: VR_ParseBeamEntity)
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteVec3 (to::everyoneLossy (), org);
	qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
}

// vr_mg3_orb.qc:72
float OrbCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OrbCheckAttack);
	float ternary, chance;
	if (G->time < E (G->self)->attack_finished)
	{
		return 0.0f;
	}
	if (!QI (G->enemy_vis))
	{
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_FAR)
	{
		if (E (G->self)->attack_state != qk::AS_STRAIGHT)
		{
			game::self ().set (&qfields::attack_state, qk::AS_STRAIGHT);
			// (upstream: wiz_run1)
			game::playFrame (game::Fn (fnum::orb_run1));
		}
		return 0.0f;
	}
	int targ = E (G->self)->enemy.ofs ();
	glm::vec3 spot1 = E (G->self)->origin + E (G->self)->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
	glm::vec3 spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = MOVE_PORTALS;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::traceline (spot1, spot2, ternary, G->self);
	// (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (game::self (), Ent (targ)))
	{
		if (E (G->self)->attack_state != qk::AS_STRAIGHT)
		{
			game::self ().set (&qfields::attack_state, qk::AS_STRAIGHT);
			game::playFrame (game::Fn (fnum::orb_run1));
		}
		return 0.0f;
	}
	if (G->enemy_range == qk::RANGE_MELEE)
	{
		chance = 0.899999976f;
	}
	else if (G->enemy_range == qk::RANGE_NEAR)
	{
		chance = 0.600000024f;
	}
	else if (G->enemy_range == qk::RANGE_MID)
	{
		chance = 0.200000003f;
	}
	else
	{
		chance = 0.0f;
	}
	if (qbi::random () < chance)
	{
		game::self ().set (&qfields::attack_state, qk::AS_MISSILE);
		return 1.0f;
	}
	if (G->enemy_range == qk::RANGE_MID)
	{
		if (!(E (G->self)->attack_state != qk::AS_STRAIGHT))
		{
			return 0.0f;
		}
		game::self ().set (&qfields::attack_state, qk::AS_STRAIGHT);
		game::playFrame (game::Fn (fnum::orb_run1));
		return 0.0f;
	}
	if (E (G->self)->attack_state != qk::AS_SLIDING)
	{
		game::self ().set (&qfields::attack_state, qk::AS_SLIDING);
		game::playFrame (game::Fn (fnum::orb_side1));
	}
	return 0.0f;
}

// vr_mg3_orb.qc:141
void OrbAttackFinished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::OrbAttackFinished);
	if ((G->enemy_range >= qk::RANGE_MID) || (!G->enemy_vis))
	{
		self.set (&qfields::attack_state, qk::AS_STRAIGHT);
		self.set (&qfields::think, game::Fn (fnum::orb_run1));
		return;
	}
	self.set (&qfields::attack_state, qk::AS_SLIDING);
	self.set (&qfields::think, game::Fn (fnum::orb_side1));
}

// vr_mg3_orb.qc:155
void Orb_idlesound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Orb_idlesound);
	if (self->waitmin < G->time)
	{
		self.set (&qfields::waitmin, (G->time + 15.0f) + (qbi::random () * 10.0f));
		qc::sound (self, qk::CHAN_VOICE, qstr::boss2_sight_wav, 1.0f, qk::ATTN_IDLE);
	}
}

// vr_mg3_orb.qc:169
static void orb_fast1_act (Ent self)
{
	// void() orb_fast1 = [$hover1, orb_fast2] {self.ammo_nails = 1 + floor(random() * 3 + 0.5); ai_face();};
	self.set (&qfields::ammo_nails, 1.0f + qbi::floor ((qbi::random () * 3.0f) + 0.5f));
	qc::ai_face (self);
}

// vr_mg3_orb.qc:172
static void orb_fast4_act (Ent self)
{
	QCPP_VM ();
	// void() orb_fast4 = [$hover1, orb_fast5]
	// QVR: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::orb_fast4), qk::VR_AIM_NARROW) != 0.0f)
	{
		return;
	}
	qc::ai_face (self);
	qc::orb_blast ();
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	self.set (&qfields::ammo_nails, self->ammo_nails - 1.0f);
	if (self->ammo_nails > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::orb_fast2));
	}
}

// vr_mg3_orb.qc:187
static void orb_pain2_act (Ent self)
{
	QCPP_VM ();
	// void() orb_pain2 = [$blink2, orb_pain3]
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::nextthink, G->time + 0.300000012f);
	self.set (&qfields::ammo_shells, self->ammo_shells - 1.0f);
	if (self->ammo_shells > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::orb_pain2));
	}
}

// vr_mg3_orb.qc:200
static void orb_death1_act (Ent self)
{
	QCPP_VM ();
	// void() orb_death1 = [$blink1, orb_death2]
	QSETF (self, fld::velocity_x, 404287, -200.0f + (400.0f * qbi::random ()));
	QSETF (self, fld::velocity_y, 404292, -200.0f + (400.0f * qbi::random ()));
	QSETF (self, fld::velocity_z, 404297, 150.0f + (150.0f * qbi::random ()));
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::solid, qk::SOLID_BBOX);
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_orb_orb_death_wav, 1.0f, qk::ATTN_NORM);
}

// vr_mg3_orb.qc:214
static void orb_death4_act (Ent)
{
	QCPP_VM ();
	// void() orb_death4 = [$blink2, orb_death4]
	bi::traceline (E (G->self)->origin, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 2.0f), 1.0f, G->self);
	if ((((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)) || (G->trace_fraction < 1.0f)) ||
	    qbi::vlen (E (G->self)->velocity) < 1.0f)
	{
		G->other = G->world;
		qc::orb_death_touch ();
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg3_orb.qc:227
void orb_death_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_death_touch);
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	if (E (G->other)->solid == qk::SOLID_BBOX && !E (G->other)->health)
	{
		// don't explode on projectiles
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	qc::WriteByte (to::everyoneLossy (), 244.0f);
	qc::WriteByte (to::everyoneLossy (), 3.0f);
	// (the tests' count)
	G->mg3_orb_blowups = G->mg3_orb_blowups + 1.0f;
	qc::T_RadiusDamage (G->self, G->self, 100.0f, G->world);
	bi::remove (G->self);
}

// vr_mg3_orb.qc:248
void orb_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_die);
	game::playFrame (game::Fn (fnum::orb_death1), self);
}

// vr_mg3_orb.qc:254
void Orb_Pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Orb_Pain);
	if (self->pain_finished > G->time)
	{
		return;
	}
	if ((qbi::random () * 200.0f) > damage)
	{
		// didn't flinch
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_orb_orb_pain_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::pain_finished, G->time + 8.0f);
	game::playFrame (game::Fn (fnum::orb_pain1), self);
}

// vr_mg3_orb.qc:266
void Orb_Missile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Orb_Missile);
	game::playFrame (game::Fn (fnum::orb_fast1), self);
}

// vr_mg3_orb.qc:273
void orb_blast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::orb_blast);
	const Ent self = game::self ();
	if (!QI (qc::VR_AI_ShotReady (self, self->origin)))
	{
		return;
	}
	float baseSpeed = 400.0f;
	if (G->skill > 2.0f)
	{
		baseSpeed = 500.0f;
	}
	else if (G->skill > 0.0f)
	{
		baseSpeed = 450.0f;
	}
	glm::vec3 spreadVec = glm::vec3 (0.100000001f, 0.100000001f, 0.00999999978f);
	float orbs = 4.0f + qbi::floor ((qbi::random () * 2.0f) + 0.5f);
	glm::vec3 target = qc::VR_AI_Origin (self, self->enemy);
	bi::makevectors (bi::vectoangles (target - self->origin));
	glm::vec3 org = self->origin + (15.0f * G->v_forward);
	float t = qbi::vlen (target - org) / baseSpeed;
	glm::vec3 vel = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
	vel.z = 0.0f;
	glm::vec3 vec = qbi::normalize ((target + ((t / 4.0f) * vel)) - org);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteCoord (to::everyoneLossy (), org.x);
	qc::WriteCoord (to::everyoneLossy (), org.y);
	qc::WriteCoord (to::everyoneLossy (), org.z);
	while (frame.turn () && (orbs > 0.0f))
	{
		glm::vec3 v0 = vec + ((qc::crandom () * spreadVec.x) * G->v_right);
		glm::vec3 newVec = qbi::normalize (v0 + ((qc::crandom () * spreadVec.y) * G->v_up));
		int mis = qc::launch_spike (org + (newVec * 8.0f), newVec).ofs ();
		Ent (mis).set (&qfields::classname, qstr::orb_sphere);
		Ent (mis).set (&qfields::owner, G->self);
		bi::setmodel (Ent (mis), qstr::owned_mg3_progs_rogue_sphere_mdl);
		bi::setsize (Ent (mis), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETV3 (mis, fld::velocity_x, 404507, newVec * (baseSpeed + (qc::crandom () * 100.0f)));
		// QVR: bent to its facing's aim cone (vr_aimcone.qc)
		QSETV (OFS_RETURN, qc::VR_AimCone_Bend (self, E (mis)->velocity, qk::VR_AIM_NARROW));
		QSETV3 (mis, fld::velocity_x, 404512, QV (OFS_RETURN));
		Ent (mis).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
		QSETF (mis, fld::avelocity, 404519, E (mis)->avelocity.x * qc::crandom ());
		QSETF (mis, fld::avelocity_y, 404524, E (mis)->avelocity.y * qc::crandom ());
		QSETF (mis, fld::avelocity_z, 404529, E (mis)->avelocity.z * qc::crandom ());
		if (qc::mod (orbs, 2.0f) == 0.0f)
		{
			// (every other one sparks on a wall)
			Ent (mis).set (&qfields::frags, 1.0f);
		}
		Ent (mis).set (&qfields::touch, game::Fn (fnum::T_OrbTouch));
		G->mg3_orb_spheres = G->mg3_orb_spheres + 1.0f;
		orbs = orbs - 1.0f;
	}
}

// vr_mg3_orb.qc:323
void T_OrbTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_OrbTouch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::monster_orb) ||
	    QCPP_SEQ (E (G->other)->classname, qstr::monster_lava_man) ||
	    QCPP_SEQ (E (G->other)->classname, qstr::monster_super_shambler))
	{
		bi::remove (G->self);
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, E (G->self)->classname))
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::spawn_touchblood (game::self (), 18.0f);
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 18.0f);
	}
	else if (E (G->self)->frags != 0.0f)
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	}
	bi::remove (G->self);
}

// vr_mg3_orb.qc:361
void monster_orb_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_orb_precache);
	bi::precache_model (qstr::owned_mg3_progs_teleporter_eye_blink);
	bi::precache_model (qstr::owned_mg3_progs_rogue_sphere_mdl);
	// (the engine's)
	bi::precache_sound (qstr::wizard_hit_wav);
	bi::precache_sound (qstr::wizard_wattack_wav);
	bi::precache_sound (qstr::owned_mg3_orb_orb_death_wav);
	bi::precache_sound (qstr::owned_mg3_orb_orb_pain_wav);
	bi::precache_sound (qstr::boss2_sight_wav);
	bi::precache_sound (qstr::misc_power_wav);
}

/*QUAKED monster_orb (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine's orb (needs the owned Dawn of the Machine data, else nothing spawns): a flying eye of 300 health that sees behind it too, bursts spheres at you (18 each) and throws lightning when hurt; killed, it is flung and blows up (100) where it lands.
*/
// vr_mg3_orb.qc:376
void monster_orb (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_orb);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_Orb_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	qc::monster_orb_precache ();
	self.set (&qfields::health, 300.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::orb_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::orb_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::orb_run1));
	self.set (&qfields::th_missile, game::Fn (fnum::Orb_Missile));
	self.set (&qfields::th_pain, game::Fn (fnum::Orb_Pain));
	self.set (&qfields::th_die, game::Fn (fnum::orb_die));
	qc::monster_add_to_counter (self);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, qstr::owned_mg3_progs_teleporter_eye_blink);
	// (upstream: MONSTER_SIZE_LARGE)
	bi::setsize (self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	qc::flymonster_start (self);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_mg3_orb[] = {
	// vr_mg3_orb.qc:163
	{fnum::orb_stand1, 0, fnum::orb_stand1, [] (Ent) { qc::ai_stand (); }}, // $hover1

	// vr_mg3_orb.qc:164
	{fnum::orb_walk1, 0, fnum::orb_walk1, [] (Ent) { qc::ai_walk (8.0f); qc::Orb_idlesound (game::self ()); }}, // $hover1

	// vr_mg3_orb.qc:165
	{fnum::orb_side1, 0, fnum::orb_side1, [] (Ent self) { qc::ai_face (self); qc::ai_run (16.0f); qc::Orb_idlesound (game::self ()); }}, // $hover1

	// vr_mg3_orb.qc:166
	{fnum::orb_run1, 0, fnum::orb_run1, [] (Ent) { qc::ai_run (16.0f); qc::Orb_idlesound (game::self ()); }}, // $hover1

	// vr_mg3_orb.qc:169
	{fnum::orb_fast1, 0, fnum::orb_fast2, orb_fast1_act}, // $hover1
	{fnum::orb_fast2, 1, fnum::orb_fast3}, // $blink1
	{fnum::orb_fast3, 2, fnum::orb_fast4, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.300000012f); qc::ai_face (self); }}, // $blink2
	{fnum::orb_fast4, 0, fnum::orb_fast5, orb_fast4_act}, // $hover1
	{fnum::orb_fast5, 2, fnum::orb_run1, [] (Ent self) { qc::ai_face (self); qc::SUB_AttackFinished (self, 2.0f); qc::OrbAttackFinished (self); }}, // $blink2

	// vr_mg3_orb.qc:186
	{fnum::orb_pain1, 2, fnum::orb_pain2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ammo_shells, 3.0f); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $blink2
	{fnum::orb_pain2, 2, fnum::orb_pain3, orb_pain2_act}, // $blink2
	{fnum::orb_pain3, 2, fnum::orb_pain4}, // $blink2
	{fnum::orb_pain4, 0, fnum::orb_run1}, // $hover1

	// vr_mg3_orb.qc:200
	{fnum::orb_death1, 1, fnum::orb_death2, orb_death1_act}, // $blink1
	{fnum::orb_death2, 2, fnum::orb_death3}, // $blink2
	{fnum::orb_death3, 2, fnum::orb_death4, [] (Ent self) { QCPP_VM (); self.set (&qfields::touch, game::Fn (fnum::orb_death_touch)); }}, // $blink2
	{fnum::orb_death4, 2, fnum::orb_death4, orb_death4_act}, // $blink2
};
// clang-format on
extern const game::FrameTable vr_mg3_orb_frames {frames_vr_mg3_orb, (int)Q_COUNTOF (frames_vr_mg3_orb)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
