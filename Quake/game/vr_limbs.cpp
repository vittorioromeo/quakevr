// vr_limbs.cpp -- the game code of QuakeC's vr_limbs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/player.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_limbs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_stumppulse.h"
#include "vr_gibblast.h"
#include "../vr/tunables/vr_tunables_gore.hpp"
#include "../vr/tunables/vr_tunables_misc_l.hpp"
#include "../vr/vr_box3d.hpp"
#include "../vr/vr_gore.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Limb_Bit = 3401;
constexpr int VR_Limb_IsZombie = 3402;
constexpr int VR_Limb_Allowed = 3403;
constexpr int VR_Limb_WearAllowed = 3404;
constexpr int VR_Limb_At = 3405;
constexpr int VR_Limb_Arm = 3406;
constexpr int VR_Limb_Throw = 3407;
constexpr int VR_Limb_SetMass = 3408;
constexpr int VR_Limb_EndFountainThink = 3409;
constexpr int VR_Limb_EndFountain = 3410;
constexpr int VR_Limb_MakeRoom = 3411;
constexpr int VR_Limb_Stump = 3412;
constexpr int VR_Limb_PopEffects = 3413;
constexpr int VR_Limb_Cut = 3414;
constexpr int VR_Limb_Killed = 3415;
constexpr int VR_Limb_Blow = 3416;
constexpr int VR_Limb_CorpseBlow = 3417;
constexpr int VR_Limb_PieceAt = 3418;
constexpr int VR_Limb_WearPiece = 3419;
constexpr int VR_Limb_WearPellet = 3420;
constexpr int VR_Limb_WearHow = 3421;
constexpr int VR_Limb_WearInto = 3422;
constexpr int VR_Limb_CorpseWear = 3423;
constexpr int VR_Limb_Saw = 3424;
constexpr int VR_Limb_RagdollPiece = 3425;
constexpr int VR_Limb_RagdollHit = 3426;
constexpr int VR_Limb_Thrown = 3427;
constexpr int VR_Limb_Pellet = 3428;
constexpr int VR_Limb_BlastArm = 3429;
constexpr int VR_Limb_BoltArm = 3430;
constexpr int VR_Limb_ThrownArm = 3431;
constexpr int VR_Limb_QuadArm = 3432;
constexpr int VR_Limb_TopJoints = 3433;
constexpr int VR_Limb_BlastPops = 3434;
constexpr int VR_Limb_BlastKilled = 3435;
constexpr int VR_Limb_GibAll = 3436;
constexpr int VR_Limb_GibsWanted = 3437;
constexpr int VR_Decap_Blow = 3438;
constexpr int VR_Decap_CorpseBlow = 3439;
constexpr int VR_Decap_Saw = 3440;
constexpr int VR_Dismember_Thrown = 3441;
constexpr int VR_Decap_Pellet = 3442;
constexpr int VR_Decap_BlastArm = 3443;
constexpr int VR_Decap_BoltArm = 3444;
constexpr int VR_Decap_ProjArm = 3445;
constexpr int VR_Dismember_ThrownArm = 3446;
constexpr int VR_Decap_QuadArm = 3447;
constexpr int SUB_Remove = 881;
constexpr int VR_Decap_FountainThink = 3371;
constexpr int VR_Decap_ZombieDie = 3376;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_bolt_at_a_limb {57865}; // "a bolt at a limb"
constexpr game::StrImm a_laser_bolt {57727}; // "a laser bolt"
constexpr game::StrImm a_projectile {57869}; // "a projectile"
constexpr game::StrImm a_slash_at_a_corpse_s {57856}; // "a slash at a corpse's limb"
constexpr game::StrImm at_a_limb {57871}; // " at a limb"
constexpr game::StrImm corpse_limb_s_blast_1f_of {57861}; // "corpse limb: %s blast %.1f of %.1f worn into its pieces\n"
constexpr game::StrImm corpse_limb_s_joint_g_held {57860}; // "corpse limb: %s joint %g held on by its armour\n"
constexpr game::StrImm corpse_limb_s_joint_g_s {57859}; // "corpse limb: %s joint %g %s damage %.1f / %.1f\n"
constexpr game::StrImm corpse_limb_s_s_torso_hit {57862}; // "corpse limb: %s %s torso hit, whole-body damage\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm limbs_blast_at_0f_units_from {57868}; // "limbs: blast at %.0f units from %s's limb %g: chance %.2f..."
constexpr game::StrImm limbs_no_s_at_limb_g {57854}; // "limbs: no: %s at limb %g of %s\n"
constexpr game::StrImm limbs_no_s_at_s_at {57870}; // "limbs: no: %s at %s at %v, its limb %g\n"
constexpr game::StrImm limbs_no_s_s_limb_g {57850}; // "limbs: no: %s's limb %g can't be cut (Ragdolls off? cut a..."
constexpr game::StrImm limbs_s_s_limb_g_cut {57852}; // "limbs: %s's limb %g cut off by %s (%s at %.1f m/s): %s at..."
constexpr game::StrImm limbs_s_s_limb_g_popped {57851}; // "limbs: %s's limb %g popped by %s (%s)\n"
constexpr game::StrImm limbs_the_oldest_limb_removed_the {57849}; // "limbs: the oldest limb removed (the most is %g)\n"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n0f_of_the_blast_at_limb {57864}; // "%.0f%% of the blast at limb %g"
constexpr game::StrImm n1f_kg_at_limb_g {57866}; // "%.1f kg at limb %g"
constexpr game::StrImm s_1f_m_s_0f_damage {57853}; // "%s %.1f m/s %.0f damage at limb %g"
constexpr game::StrImm s_at_a_corpse_s_limb {57855}; // "%s at a corpse's limb %.1f m/s %.0f damage"
constexpr game::StrImm s_at_limb_g {57867}; // "%s at limb %g"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_decap_fountain {51828}; // "vr_decap_fountain"
constexpr game::StrImm vr_limb {57281}; // "vr_limb"
constexpr game::StrImm vr_limb_fountain {57848}; // "vr_limb_fountain"
constexpr game::StrImm vr_limb_gone {57283}; // "vr_limb_gone"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_limbs.qc:43
float VR_Limb_Bit (float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Bit);
	return qbi::floor (bi::pow (2.0f, xBone));
}

// vr_limbs.qc:49
float VR_Limb_IsZombie (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_IsZombie);
	// (AD support)
	return QCPP_SEQ (E (e)->classname, qstr::monster_zombie) || QCPP_SEQ (E (e)->classname, qstr::monster_mummy) ||
	       (float)((int)E (e)->vr_ad_mon & (int)qk::VR_ADM_ZOMBIE);
}

// vr_limbs.qc:55
float VR_Limb_Allowed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Allowed);
	if (!qbi::cvar_hget (G->cvarh_vr_limbs) || E (e)->vr_gib || !(float)((int)E (e)->flags & (int)qk::FL_MONSTER))
	{
		return 0.0f;
	}
	if ((QCPP_SEQ (E (e)->classname, qstr::monster_knight) || QCPP_SEQ (E (e)->classname, qstr::monster_hell_knight)) &&
	    (float)((int)E (e)->spawnflags & (int)2.0f))
	{
		// (a statue: stone)
		return 0.0f;
	}
	if (qc::VR_Limb_IsZombie (e) && !qbi::cvar_hget (G->cvarh_vr_limbs_zombies))
	{
		return 0.0f;
	}
	return float (bi::ragdolllimbs (e, 0.0f) != 0.0f);
}

// vr_limbs.qc:75
float VR_Limb_WearAllowed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearAllowed);
	if (qc::VR_Limb_Allowed (e) != 0.0f)
	{
		return 1.0f;
	}
	float t0 = qbi::cvar_hget (G->cvarh_vr_limbs) && !E (e)->vr_gib && (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
	if (QI (t0))
	{
		bi::isragdoll (e);
	}
	return t0 && F (OFS_RETURN) && !E (e)->vr_headless && (bi::ragdolllimbs (e, 2.0f) != 0.0f) &&
	       (bi::ragdolllimbs (e, 3.0f) >= 0.0f);
}

// vr_limbs.qc:86
float VR_Limb_At (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_At);
	float b = bi::ragdolllimb (e, xAt);
	if (b < 0.0f || b == bi::ragdolllimbs (e, 3.0f))
	{
		return -1.0f;
	}
	return b;
}

// vr_limbs.qc:97
float VR_Limb_Arm (Ent targ, Ent attacker, glm::vec3 xAt, glm::vec3 xVel, float xHow, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Arm);
	if ((xBone < 0.0f) || !qc::VR_Limb_Allowed (targ) || !qc::VR_Decap_HowOn (xHow) ||
	    (E (targ)->health <= 0.0f && (!qc::VR_Decap_IsPop (xHow) || !qbi::cvar_hget (G->cvarh_vr_limbs_corpses))))
	{
		return 0.0f;
	}
	G->vr_decap_ent = targ;
	G->vr_decap_by = attacker;
	G->vr_decap_time = G->time;
	G->vr_decap_vel = xVel;
	G->vr_decap_at = xAt;
	G->vr_decap_how = xHow;
	G->vr_decap_chance = 1.0f;
	G->vr_decap_limb = xBone;
	G->vr_decap_why = qstr::empty;
	return 1.0f;
}

// vr_limbs.qc:118
Ent VR_Limb_Throw (Ent c, Str m, float xBone, glm::vec3 xAt, glm::vec3 xAng, glm::vec3 xVel, glm::vec3 xSpin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Throw);
	qc::VR_Limb_MakeRoom ();
	// (made as it loads: the engine's vr_limbmodel.cpp; precached late, as the dummy's enemies)
	bi::precache_model (m);
	int h = bi::spawn ().ofs ();
	Ent (h).set (&qfields::classname, qstr::vr_limb);
	bi::setmodel (Ent (h), m);
	Ent (h).set (&qfields::frame, 0.0f);
	Ent (h).set (&qfields::skin, E (c)->skin);
	Ent (h).set (&qfields::model_scale, E (c)->model_scale);
	bi::setorigin (Ent (h), xAt);
	Ent (h).set (&qfields::angles, xAng);
	Ent (h).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (h).set (&qfields::takedamage, qk::DAMAGE_NO);
	Ent (h).set (&qfields::solid, qk::SOLID_NOT);
	Ent (h).set (&qfields::velocity, xVel);
	Ent (h).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (h).set (&qfields::flags, 0.0f);
	Ent (h).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (h).set (&qfields::nextthink, G->time + 10.0f);
	Ent (h).set (&qfields::vr_limb_bone, xBone);
	qc::VR_MakeGibGrabbable (Ent (h));
	qc::VR_Gib_MakeDestroyable (Ent (h), 1.20000005f);
	// (vr_smallgibs.qc) it carries its enemy's gib counts: bursting it later
	qc::VR_SmallGib_CarryMults (c, Ent (h));
	// (it may stick to a ceiling or a wall)
	qc::VR_Gore_WatchFling (Ent (h));
	Ent (h).set (&qfields::vr_rigid, 1.0f);
	Ent (h).set (&qfields::vr_spin, xSpin);
	qc::VR_Limb_SetMass (Ent (h), c, xBone);
	// (its cut end, model space: the tests' look at its cap)
	qvr::box3d::limbMade (PROG_TO_EDICT (h), PROG_TO_EDICT (c.ofs ()), (int)xBone); // (limbsys: bent as it was on the body)
	Ent (h).set (&qfields::vr_limb_end, bi::limbpiece (c, xBone, 1.0f));
	qc::VR_Limb_EndFountain (Ent (h), c, xBone, 0.0f);
	bi::particle2 (xAt, xVel * 0.300000012f, qk::QVR_PARTICLE_PRESET_BLOOD, 20.0f);
	G->vr_limb_last = Ent (h);
	return Ent (h);
}

// vr_limbs.qc:158
void VR_Limb_SetMass (Ent h, Ent c, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_SetMass);
	float scale = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_limbs_mass_scale));
	glm::vec3 piece = bi::limbpiece (c, xBone, 0.0f);
	if (piece.x > 0.0f)
	{
		h.set (&qfields::vr_prop_mass, qbi::max_ (0.0500000007f, piece.x * scale));
	}
}

// vr_limbs.qc:170
void VR_Limb_EndFountainThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_EndFountainThink);
	glm::vec3 jitter;
	int h = self->owner.ofs ();
	float age = G->time - self->ltime;
	if ((age > qbi::max_ (self->wait, self->delay)) || QCPP_SEQ (E (h)->model, qstr::empty) ||
	    QCPP_SNE (E (h)->model, self->netname) || (E (h)->vr_gib_made != self->vr_limb_born))
	{
		bi::remove (self);
		return;
	}
	// self.nextthink = time + VR_DECAP_SPURT_TICK;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// Its stream (vr_stumpjet.cpp), for .delay s: how strong now; where the cut end is and points is the client's own, as the
	// limb is drawn. The spray round it, .wait s.
	if (age < self->delay)
	{
		bi::particle2 (self->vr_limb_end,
		               glm::vec3 (stumppulse::limbEnd (age, self->delay, self->cnt != 0.0f) * 7.0f, 0.0f, 0.0f),
		               (float)qvr::gore::EventLimbEnd,
		               (float)NUM_FOR_EDICT (Ent (h).ed ()));
	}
	if (age > self->wait)
	{
		return;
	}
	glm::vec3 off = bi::modelpoint (Ent (h), E (h)->angles, qvr::box3d::limbEnd (PROG_TO_EDICT (h), self->vr_limb_end));
	glm::vec3 out = qbi::normalize (off);
	// (stumppulse: as the stump it came off beats: vr_stumppulse.h)
	float s = stumppulse::at (age, self->wait, 2.20000005f).strength;
	jitter.x = qc::crandom () * 10.0f;
	jitter.y = qc::crandom () * 10.0f;
	jitter.z = qc::crandom () * 6.0f;
	// float n = 1 + ceil(4 * s);
	float n = 1.0f + qbi::ceil (4.0f * s);
	glm::vec3 v0 = (E (h)->origin + off) + (out * 0.5f);
	glm::vec3 v1 = (out * (3.0f + (5.0f * s))) + (jitter * 0.0299999993f);
	bi::particle2 (v0, v1 + (E (h)->velocity * 0.055555556f), qk::QVR_PARTICLE_PRESET_BLOODTRAIL, n);
	G->vr_limb_endspurts = G->vr_limb_endspurts + n;
}

// The most cut-off limbs that bleed at once: one more, and the oldest stops.
constexpr int VR_LIMB_ENDS_MOST = 8;
static void limbEndsMakeRoom ()
{
	QCPP_VM ();
	int n = 0;
	int oldest = G->world.ofs ();
	for (int e = bi::find (G->world, fld::classname, qstr::vr_limb_fountain).ofs (); e;
	     e = bi::find (Ent (e), fld::classname, qstr::vr_limb_fountain).ofs ())
	{
		n++;
		if (oldest == G->world.ofs () || E (e)->ltime < E (oldest)->ltime)
		{
			oldest = e;
		}
	}
	if (n >= VR_LIMB_ENDS_MOST)
	{
		bi::remove (Ent (oldest));
	}
}

// Limb or head `h`, just made, was torn off by a player's hands: its cut end bursts harder.
void VR_Limb_EndTorn (Ent h)
{
	QCPP_VM ();
	for (int e = bi::find (G->world, fld::classname, qstr::vr_limb_fountain).ofs (); e;
	     e = bi::find (Ent (e), fld::classname, qstr::vr_limb_fountain).ofs ())
	{
		if (E (e)->owner == h)
		{
			Ent (e).set (&qfields::cnt, 1.0f);
		}
	}
}

// vr_limbs.qc:201
void VR_Limb_EndFountain (Ent h, Ent c, float xBone, float xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_EndFountain);
	float len = qbi::cvar_hget (G->cvarh_vr_limbs_end_fountain);
	glm::vec3 end = bi::limbpiece (c, xBone, 1.0f);
	if (((len <= 0.0f) || qveq (end, glm::vec3 (0.0f, 0.0f, 0.0f))) || QCPP_SEQ (E (h)->model, qstr::empty))
	{
		return;
	}
	bi::ragdollcut (c, 4.0f, xBone);
	glm::vec3 neck = QV (OFS_RETURN) - E (h)->origin;
	if (xHead && (qbi::vlen (neck) < 32.0f))
	{
		glm::vec3 ax = bi::modelpoint (h, E (h)->angles, glm::vec3 (1.0f, 0.0f, 0.0f));
		glm::vec3 ay = bi::modelpoint (h, E (h)->angles, glm::vec3 (0.0f, 1.0f, 0.0f));
		glm::vec3 az = bi::modelpoint (h, E (h)->angles, glm::vec3 (0.0f, 0.0f, 1.0f));
		float k2 = qbi::max_ (9.99999975e-05f, qdot (ax, ax));
		end.x = qdot (neck, ax) / k2;
		end.y = qdot (neck, ay) / k2;
		end.z = qdot (neck, az) / k2;
	}
	else if (xHead != 0.0f)
	{
		glm::vec3 lo = bi::modelbounds (h, 0.0f);
		glm::vec3 hi = bi::modelbounds (h, 1.0f);
		glm::vec3 half = (hi - lo) * 0.5f;
		glm::vec3 d = qbi::normalize (end);
		float t = 1000.0f;
		if (qbi::fabs (d.x) > 0.00100000005f)
		{
			t = qbi::min_ (t, half.x / qbi::fabs (d.x));
		}
		if (qbi::fabs (d.y) > 0.00100000005f)
		{
			t = qbi::min_ (t, half.y / qbi::fabs (d.y));
		}
		if (qbi::fabs (d.z) > 0.00100000005f)
		{
			t = qbi::min_ (t, half.z / qbi::fabs (d.z));
		}
		end = ((lo + hi) * 0.5f) + (d * t);
	}
	limbEndsMakeRoom ();
	int f = bi::spawn ().ofs ();
	Ent (f).set (&qfields::classname, qstr::vr_limb_fountain);
	Ent (f).set (&qfields::owner, h);
	Ent (f).set (&qfields::enemy, c);
	Ent (f).set (&qfields::vr_limb_bone, xBone);
	Ent (f).set (&qfields::netname, E (h)->model);
	Ent (f).set (&qfields::vr_limb_born, E (h)->vr_gib_made);
	Ent (f).set (&qfields::vr_limb_end, end);
	Ent (f).set (&qfields::ltime, G->time);
	Ent (f).set (&qfields::wait, len);
	// (nothing pours out of a clean training dummy's or a statue's)
	Ent (f).set (&qfields::delay,
	             qc::VR_Dummy_Clean (c) != 0.0f || qc::VR_Hit_Statue (c) != 0.0f ? 0.0f : qvr::vr_limbs_end_stream_time.value);
	Ent (f).set (&qfields::think, game::Fn (fnum::VR_Limb_EndFountainThink));
	Ent (f).set (&qfields::nextthink, G->time);
	glm::vec3 v0 = E (h)->origin;
	Ent (f).set (&qfields::dest, v0 + bi::modelpoint (h, E (h)->angles, end));
	v0 = E (f)->dest;
	Ent (f).set (&qfields::dmg, qbi::vlen (v0 - bi::ragdollcut (c, 4.0f, xBone)));
}

// vr_limbs.qc:250
void VR_Limb_MakeRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_MakeRoom);
	int t1 = I (82770); // (read before written on a path: the VM's slot)
	int t0;
	float most = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_limbs_max));
	float n = 0.0f;
	int oldest = G->world.ofs ();
	int e = bi::find (G->world, fld::classname, qstr::vr_limb).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		t0 = QI (E (e)->carry_player == G->world);
		if (t0)
		{
			t1 = QI (E (e)->vr_skewer_p == G->world);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI ((oldest == G->world.ofs ()) || (E (e)->vr_gib_made < E (oldest)->vr_gib_made));
		}
		if (QF (t0) && QF (t1))
		{
			oldest = e;
		}
		e = bi::find (Ent (e), fld::classname, qstr::vr_limb).ofs ();
	}
	float first = 1.0f;
	while (frame.turn () && (n >= most))
	{
		if (!QI (first))
		{
			oldest = G->world.ofs ();
			e = bi::find (G->world, fld::classname, qstr::vr_limb).ofs ();
			while (frame.turn () && e)
			{
				t0 = QI (E (e)->carry_player == G->world);
				if (t0)
				{
					t1 = QI (E (e)->vr_skewer_p == G->world);
				}
				t0 = QI (QF (t0) && QF (t1));
				if (t0)
				{
					t1 = QI ((oldest == G->world.ofs ()) || (E (e)->vr_gib_made < E (oldest)->vr_gib_made));
				}
				if (QF (t0) && QF (t1))
				{
					oldest = e;
				}
				e = bi::find (Ent (e), fld::classname, qstr::vr_limb).ofs ();
			}
		}
		first = 0.0f;
		if (oldest == G->world.ofs ())
		{
			return;
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::limbs_the_oldest_limb_removed_the, most));
		}
		Ent (oldest).set (&qfields::classname, qstr::vr_limb_gone);
		Ent (oldest).set (&qfields::nextthink2, 0.0f);
		bi::remove (Ent (oldest));
		n = n + -1.0f;
	}
}

// vr_limbs.qc:295
void VR_Limb_Stump (Ent e, float xBone, glm::vec3 xVel, float xPop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Stump);
	glm::vec3 side, side2;
	glm::vec3 at = bi::ragdollcut (e, 4.0f, xBone);
	glm::vec3 out = bi::ragdollcut (e, 5.0f, xBone);
	side.x = out.y;
	side.y = 0.0f - out.x;
	side.z = 0.0f;
	side = qbi::vlen (side) > 0.100000001f ? qbi::normalize (side) : glm::vec3 (1.0f, 0.0f, 0.0f);
	side2.x = (out.y * side.z) - (out.z * side.y);
	side2.y = (out.z * side.x) - (out.x * side.z);
	side2.z = (out.x * side.y) - (out.y * side.x);
	bi::woundevent (e, at + (out * 3.0f), out * -1.0f, qk::QVR_WOUND_MELEE, 50.0f, 0.0f);
	bi::woundevent (e, at + (side * 3.0f), side * -1.0f, qk::QVR_WOUND_MELEE, 40.0f, 0.0f);
	bi::woundevent (e, at - (side * 3.0f), side, qk::QVR_WOUND_MELEE, 40.0f, 0.0f);
	bi::woundevent (e, at + (side2 * 3.0f), side2 * -1.0f, qk::QVR_WOUND_MELEE, 40.0f, 0.0f);
	bi::woundevent (e, at - (side2 * 3.0f), side2, qk::QVR_WOUND_MELEE, 40.0f, 0.0f);
	if (!QI (xPop))
	{
		qc::VR_SoundVaried (e, 0.0f, qc::VR_Gib_SquishSound (qk::CHAN_AUTO), 1.0f, qk::ATTN_NORM);
		qc::VR_BloodMist (at, xVel, 0.5f);
		qc::VR_Gore_Burst (at, out, 0.400000006f);
		if (qbi::cvar_hget (G->cvarh_vr_smallgibs) != 0.0f)
		{
			float i = 0.0f;
			while (frame.turn () && (i < 2.0f))
			{
				glm::vec3 v0 = out * (50.0f + (qbi::random () * 50.0f));
				glm::vec3 v = ((v0 + (qbi::normalize (xVel) * 40.0f)) + (side * (qc::crandom () * 40.0f))) +
				              glm::vec3 (0.0f, 0.0f, 40.0f);
				F (OFS_PARM0) = qc::VR_SmallGib_Spawn (at + (out * 2.0f), v, e).bits ();
				F (OFS_PARM1) = qk::QVR_SGIB_SIT_MELEE;
				QCPP_CALL (233130, 2, game::entry<qc::VR_SmallGib_Tag>);
				i = i + 1.0f;
			}
		}
	}
	float len = qbi::cvar_hget (G->cvarh_vr_decap_fountain);
	if (len > 0.0f)
	{
		int f = bi::spawn ().ofs ();
		Ent (f).set (&qfields::classname, qstr::vr_decap_fountain);
		Ent (f).set (&qfields::owner, e);
		Ent (f).set (&qfields::ltime, G->time);
		Ent (f).set (&qfields::wait, len * 0.800000012f);
		Ent (f).set (&qfields::cnt, E (e)->modelindex);
		Ent (f).set (&qfields::vr_limb_bone, xBone);
		Ent (f).set (&qfields::think, game::Fn (fnum::VR_Decap_FountainThink));
		Ent (f).set (&qfields::nextthink, G->time);
	}
}

// vr_limbs.qc:344
void VR_Limb_PopEffects (Ent e, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_PopEffects);
	qc::VR_BloodMist (xAt, xVel, qk::VR_LIMB_POP_SIZE);
	qc::VR_Gore_Burst (xAt, xVel, qk::VR_LIMB_POP_SIZE);
	qc::VR_SmallGib_Burst (xAt, xVel, qk::VR_LIMB_POP_SIZE, e);
	qc::VR_SoundVaried (e, 0.0f, qc::VR_Gib_SquishSound (qk::CHAN_AUTO), 1.0f, qk::ATTN_NORM);
	G->vr_limb_pops = G->vr_limb_pops + 1.0f;
}

// vr_limbs.qc:356
float VR_Limb_Cut (Ent e, Ent by, glm::vec3 xVel, float xHow, float xBone, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Cut);
	float oldSolid = E (e)->solid;
	if ((E (e)->solid != qk::SOLID_NOT) && (E (e)->solid != qk::SOLID_NOT_BUT_TOUCHABLE))
	{
		// (a dead monster to the engine: its ragdoll)
		e.set (&qfields::solid, qk::SOLID_NOT);
	}
	float pop = qc::VR_Decap_IsPop (xHow);
	// (its bones cut off so far: what this cut takes, VR_ADGun_LimbCut)
	float cutBefore = bi::ragdolllimbs (e, 2.0f);
	float settle = xLive != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_limbs_body_speed)) : 1.0f;
	if (pop && (!xLive))
	{
		settle = (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_body_speed)) * 0.5f) + 0.5f;
	}
	// (the plates it carries: vr_agarmor.qc)
	qc::VR_AgArmor_CutPrepare (e, bi::ragdolllimbs (e, 4.0f, xBone));
	// (the blades stuck in it fall: vr_axestick.qc)
	qc::VR_AxeStick_CutPrepare (e, bi::ragdolllimbs (e, 4.0f, xBone));
	if (!QI (bi::ragdollcutlimb (e, xBone, xVel, settle, by)))
	{
		qc::VR_AgArmor_CutDone (e, 0.0f, xVel);
		e.set (&qfields::solid, oldSolid);
		bi::dprint (bi::sprintf (qstr::limbs_no_s_s_limb_g, E (e)->classname.bits (), xBone));
		return 0.0f;
	}
	glm::vec3 mid = bi::ragdollcut (e, 0.0f);
	// (dislodged, flying off with the limb's way)
	qc::VR_AgArmor_CutDone (e, 1.0f, pop != 0.0f ? xVel * 0.5f : bi::ragdollcut (e, 2.0f));
	qc::VR_AxeStick_CutDone (e);
	if (pop != 0.0f)
	{
		qc::VR_Limb_PopEffects (e, mid, xVel);
		int t90 = qc::VR_Decap_HowName (xHow).id ();
		bi::dprint (
		    bi::sprintf (qstr::limbs_s_s_limb_g_popped, E (e)->classname.bits (), xBone, E (by)->classname.bits (), QF (t90)));
	}
	else
	{
		int m = bi::limbmodel (e, xBone).id ();
		if (QI (QCPP_SNE (m, qstr::empty)))
		{
			glm::vec3 v0 = bi::ragdollcut (e, 1.0f);
			glm::vec3 v1 = bi::ragdollcut (e, 2.0f);
			int piece = qc::VR_Limb_Throw (e, Str (m), xBone, mid, v0, v1, bi::ragdollcut (e, 3.0f)).ofs ();
			// (on the blade that cut it: vr_skewer.qc)
			qc::VR_Skewer_CutOn (Ent (piece), e, by, xHow, bi::ragdollcut (e, 4.0f, xBone));
		}
		G->vr_limb_cuts = G->vr_limb_cuts + 1.0f;
		// (the rip and the bone's crack: vr_decap.qc)
		qc::VR_GoreSnd_Tear (e, bi::ragdollcut (e, 4.0f, xBone));
		float t0 = qc::VR_Decap_HowName (xHow).bits ();
		float t1 = qbi::vlen (xVel);
		t1 = t1 / qc::VRMetersToUnits ();
		float t91 = qbi::vlen (bi::ragdollcut (e, 2.0f));
		bi::dprint (
		    bi::sprintf (qstr::limbs_s_s_limb_g_cut, E (e)->classname.bits (), xBone, E (by)->classname.bits (), t0, t1, m, t91));
	}
	qc::VR_Limb_Stump (e, xBone, xVel, pop);
	float cutNow = bi::ragdolllimbs (e, 2.0f);
	// (AD support: Freddie's gun arm drops its super nailgun)
	qc::VR_ADGun_LimbCut (e, cutNow - (float)((int)cutNow & (int)cutBefore));
	return 1.0f;
}

// vr_limbs.qc:408
void VR_Limb_Killed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Killed);
	if (!qc::VR_Decap_Roll (e) ||
	    !qc::VR_Limb_Cut (e, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, 1.0f))
	{
		return;
	}
	if (E (e)->health < -1.0f)
	{
		e.set (&qfields::health, -1.0f);
	}
	if (qc::VR_Limb_IsZombie (e) != 0.0f)
	{
		e.set (&qfields::th_die, game::Fn (fnum::VR_Decap_ZombieDie));
	}
}

// vr_limbs.qc:429
float VR_Limb_Blow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Blow);
	// if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || attacker != self || !(self.flags & FL_CLIENT) ||
	float t0 = (G->hit_kind != qk::QVR_HITKIND_MELEE) ||
	           (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the foot too)
	float t1 = attacker != self;
	if ((t0 || t1 || !(float)((int)self->flags & (int)qk::FL_CLIENT) || (E (targ)->health <= 0.0f)) ||
	    !qc::VR_Limb_Allowed (targ))
	{
		return 0.0f;
	}
	int b = qc::VR_Blow (self, G->hit_hand).ofs ();
	if (E (b)->mh_kind == qk::VR_MKIND_SLAP)
	{
		// a slap never takes a limb off (vr_melee_slap)
		return 0.0f;
	}
	float bone = qc::VR_Limb_At (targ, E (b)->mh_c_pos);
	if (bone < 0.0f)
	{
		return 0.0f;
	}
	t0 = qc::VR_Limb_IsZombie (targ);
	t1 = xDamage < qk::VR_DECAP_ZOMBIE_DOWN;
	float zombieLight = t0 && t1;
	// if(b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR || b.mh_thing == VR_MTHING_FIST || b.mh_thing == VR_MTHING_GUN ||
	t0 = E (b)->mh_kind == qk::VR_MKIND_POMMEL;
	if (!QI (t0))
	{
		t1 = E (b)->mh_wid == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == qk::VR_MTHING_FIST;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == qk::VR_MTHING_CROWBAR;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == qk::VR_MTHING_CLUB;
	}
	if (t0 || t1)
	{
		if (!(zombieLight != 0.0f))
		{
			glm::vec3 v4 = qc::VR_BlowHandVel (self, G->hit_hand);
			glm::vec3 v3 = v4 * qc::VRMetersToUnits ();
			t1 = !qc::VR_Limb_Arm (targ, attacker, E (b)->mh_c_pos, v3, qk::QVR_DECAP_BLUNT, bone);
		}
		if (zombieLight || t1)
		{
			return 0.0f;
		}
		float bc = qc::VR_Decap_BluntClass (Ent (b), E (b)->mh_thing);
		G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, E (b)->mh_speed, xDamage);
		int t90 = qc::VR_Decap_BluntName (bc).id ();
		G->vr_decap_why = game::Str (bi::sprintf (qstr::s_1f_m_s_0f_damage, QF (t90), E (b)->mh_speed, xDamage, bone).id ());
		return 1.0f;
	}
	if (((E (b)->mh_thing != qk::VR_MTHING_SWORD) && (E (b)->mh_thing != qk::VR_MTHING_AXE)) &&
	    E (b)->mh_thing != qk::VR_MTHING_SAW)
	{
		return 0.0f;
	}
	G->vr_decap_quiet = 1.0f;
	float how = qc::VR_Decap_Slash (self, G->hit_hand, E (b)->mh_c_pos, 1.0f);
	G->vr_decap_quiet = 0.0f;
	if (how != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Limb_Arm (targ, attacker, E (b)->mh_c_pos, G->vr_decap_slashvel, how, bone);
	}
	if (how && F (OFS_RETURN))
	{
		return 1.0f;
	}
	if (!QI (how))
	{
		bi::dprint (bi::sprintf (qstr::limbs_no_s_at_limb_g, G->vr_decap_no, bone, E (targ)->classname.bits ()));
	}
	if (qc::VR_Decap_QuadPops (attacker) && (!zombieLight))
	{
		glm::vec3 v6 = qc::VR_BlowHandVel (self, G->hit_hand);
		glm::vec3 v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Limb_Arm (targ, attacker, E (b)->mh_c_pos, v7, qk::QVR_DECAP_QUAD, bone);
	}
	return 0.0f;
}

// vr_limbs.qc:483
float VR_Limb_CorpseBlow (Ent c, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_CorpseBlow);
	if (!qbi::cvar_hget (G->cvarh_vr_limbs_corpses) || !qc::VR_Limb_Allowed (c))
	{
		return 0.0f;
	}
	float bone = qc::VR_Limb_At (c, xAt);
	if (bone < 0.0f)
	{
		return 0.0f;
	}
	int b = qc::VR_Blow (game::self (), xHand).ofs ();
	float thing = qc::VR_Melee_Thing (G->self, xHand);
	G->vr_decap_limb = bone;
	// if((b.mh_thing == thing && (b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR)) || thing == VR_MTHING_FIST || thing == VR_MTHING_GUN ||
	if (((E (b)->mh_thing == thing) && (E (b)->mh_kind == qk::VR_MKIND_POMMEL || E (b)->mh_wid == 3.0f)) ||
	    (thing == qk::VR_MTHING_FIST) || (thing == 3.0f) || (thing == qk::VR_MTHING_CROWBAR) ||
	    (thing == qk::VR_MTHING_CLUB))
	{
		float speed = qbi::vlen ((E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
		                         (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand)));
		float t1 = qc::VR_Gib_StrikeDamage (speed);
		float dmg = t1 * ((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
		                    (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f) != 0.0f
		                      ? 1.0f
		                      : 1.5f);
		float bc = qc::VR_Decap_BluntClass (Ent (b), thing);
		G->vr_decap_by = G->self;
		G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, speed, dmg);
		G->vr_decap_how = qk::QVR_DECAP_BLUNT;
		int t90 = qc::VR_Decap_BluntName (bc).id ();
		G->vr_decap_why = game::Str (bi::sprintf (qstr::s_at_a_corpse_s_limb, QF (t90), speed, dmg).id ());
		if (!QI (qc::VR_Decap_Roll (c)))
		{
			return 0.0f;
		}
		glm::vec3 v6 = (E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
		               (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand));
		glm::vec3 v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Limb_Cut (c, G->self, v7, qk::QVR_DECAP_BLUNT, bone, 0.0f);
	}
	if (((E (b)->mh_thing != qk::VR_MTHING_SWORD) && (E (b)->mh_thing != qk::VR_MTHING_AXE)) &&
	    E (b)->mh_thing != qk::VR_MTHING_SAW)
	{
		return 0.0f;
	}
	G->vr_decap_quiet = 1.0f;
	float how = qc::VR_Decap_Slash (game::self (), xHand, xAt, 0.0f);
	G->vr_decap_quiet = 0.0f;
	if (!how || !qc::VR_Decap_HowOn (how))
	{
		return 0.0f;
	}
	G->vr_decap_by = G->self;
	G->vr_decap_chance = 1.0f;
	G->vr_decap_how = how;
	G->vr_decap_why = qstr::a_slash_at_a_corpse_s;
	float t6 = qc::VR_Decap_Roll (c);
	if (t6 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Limb_Cut (c, G->self, G->vr_decap_slashvel, how, bone, 0.0f);
	}
	return t6 && F (OFS_RETURN);
}

// vr_limbs.qc:544
float VR_Limb_PieceAt (Ent targ, glm::vec3 xAt, float xHead, float xLimbs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_PieceAt);
	float ternary;
	if (xHead && (bi::ragdollhead (targ, xAt, 0.0f) > 0.0f))
	{
		return 0.0f;
	}
	if (!QI (xLimbs))
	{
		return -1.0f;
	}
	float bone = qc::VR_Limb_At (targ, xAt);
	// return (bone > 0 && bone < VR_LIMB_JOINTS) ? bone : -1;
	if ((bone > 0.0f) && (bone < 24.0f))
	{
		ternary = bone;
		return ternary;
	}
	ternary = -1.0f;
	return ternary;
}

// vr_limbs.qc:559
float VR_Limb_WearPiece (Ent targ, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearPiece);
	float t90;
	float t0 = !E (targ)->vr_headless && qbi::cvar_hget (G->cvarh_vr_decap);
	if (QI (t0))
	{
		t90 = qbi::cvar_hget (G->cvarh_vr_decap_corpses);
	}
	return qc::VR_Limb_PieceAt (targ, xAt, float (t0 && t90), 1.0f);
}

// vr_limbs.qc:566
void VR_Limb_WearPellet (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearPellet);
	if (!G->vr_sgib_blast || (E (e)->health > 0.0f) || !bi::isragdoll (e) || !qc::VR_Limb_WearAllowed (e))
	{
		return;
	}
	if (E (e)->vr_limb_wserial != G->vr_sgib_blastserial)
	{
		e.set (&qfields::vr_limb_wserial, G->vr_sgib_blastserial);
		// for(float i = 0; i < VR_LIMB_JOINTS; i++)
		float i = 0.0f;
		while (frame.turn () && (i < 24.0f))
		{
			int t90 = game::at (G->vr_limb_wn, i);
			QSETF (e, t90, 233793, 0.0f);
			i = i + 1.0f;
		}
		e.set (&qfields::vr_limb_wtotal, 0.0f);
	}
	e.set (&qfields::vr_limb_wtotal, E (e)->vr_limb_wtotal + 1.0f);
	float piece = qc::VR_Limb_WearPiece (e, xAt);
	if (piece >= 0.0f)
	{
		int t91 = game::at (G->vr_limb_wn, piece);
		float t0 = QF (t91);
		float t1 = QCPP_LOADF (e, game::at (G->vr_limb_wn, piece));
		QSETF (e, QI (t0), 233816, t1 + 1.0f);
	}
}

// vr_limbs.qc:590
float VR_Limb_WearHow (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearHow);
	float ternary;
	if (xKind == qk::QVR_CDMG_BLADES)
	{
		return qk::QVR_DECAP_SWING;
	}
	if (xKind == qk::QVR_CDMG_CHAINSAW)
	{
		return qk::QVR_DECAP_SAW;
	}
	if (xKind == qk::QVR_CDMG_SHOTS)
	{
		if ((G->vr_decap_weapon == qk::QVR_DECAP_SSG) || (G->vr_decap_weapon == qk::QVR_DECAP_REVOLVER))
		{
			ternary = G->vr_decap_weapon;
			return ternary;
		}
		ternary = qk::QVR_DECAP_SHOTGUN;
		return ternary;
	}
	if (xKind == qk::QVR_CDMG_LIGHTNING)
	{
		return qk::QVR_DECAP_LIGHTNING;
	}
	// (nails, lasers, AD's pellets: a shot's pop)
	if (xKind == qk::QVR_CDMG_NAILS)
	{
		return qk::QVR_DECAP_LASER;
	}
	return qk::QVR_DECAP_BLUNT;
}

// vr_limbs.qc:605
float VR_Limb_WearInto (Ent targ, Ent attacker, float xPiece, float xDamage, glm::vec3 xVel, float xHow, float xHp, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearInto);
	int t90 = game::at (G->vr_limb_corpse_dmg, xPiece);
	float t0 = QF (t90);
	float t1 = QCPP_LOADF (targ, game::at (G->vr_limb_corpse_dmg, xPiece));
	QSETF (targ, QI (t0), 233849, t1 + xDamage);
	int t91 = game::at (G->vr_limb_corpse_dmg, xPiece);
	bi::dprint (
	    bi::sprintf (qstr::corpse_limb_s_joint_g_s, E (targ)->classname.bits (), xPiece, xWhat, QCPP_LOADF (targ, t91), xHp));
	t0 = QCPP_LOADF (targ, game::at (G->vr_limb_corpse_dmg, xPiece));
	if (t0 < xHp)
	{
		return 0.0f;
	}
	if (qc::VR_AgArmor_Holds (targ, xPiece) != 0.0f)
	{
		int t92 = game::at (G->vr_limb_corpse_dmg, xPiece);
		QSETF (targ, t92, 233876, xHp - 0.00999999978f);
		bi::dprint (bi::sprintf (qstr::corpse_limb_s_joint_g_held, E (targ)->classname.bits (), xPiece));
		return 0.0f;
	}
	if (xPiece == 0.0f)
	{
		return qc::VR_Decap_Cut (targ, attacker, xVel, xHow);
	}
	return qc::VR_Limb_Cut (targ, attacker, xVel, xHow, xPiece, 0.0f);
}

// vr_limbs.qc:630
float VR_Limb_CorpseWear (Ent targ, Ent inflictor, Ent attacker, float damage, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_CorpseWear);
	glm::vec3 at, vel;
	float t0 = (!qc::VR_Limb_WearAllowed (targ) || !qbi::cvar_hget (G->cvarh_vr_limbs_corpses)) ||
	           !bi::isragdoll (targ) || (damage <= 0.0f) || (kind == qk::QVR_CDMG_EXPLOSIONS) ||
	           (kind == qk::QVR_CDMG_FIRE) || (G->hit_kind == qk::QVR_HITKIND_SPLASH);
	float t1 = G->hit_kind == qk::QVR_HITKIND_BLEED;
	if (t0 || t1)
	{
		return damage;
	}
	int kindName = qc::VR_Corpse_DamageKindName (kind).id ();
	float how = qc::VR_Limb_WearHow (kind);
	qc::VR_Corpse_Parts (targ);
	float hp = qbi::max_ (1.0f, qc::VR_Corpse_Health ());
	t0 = qc::VR_Hit_Pellets () > 0.0f;
	if (QI (t0))
	{
		t1 = E (targ)->vr_limb_wserial == G->vr_sgib_blastserial;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (targ)->vr_limb_wtotal > 0.0f;
	}
	if (t0 && t1)
	{
		float total = E (targ)->vr_limb_wtotal;
		glm::vec3 dir = qbi::normalize (qvne (G->hit_dir, glm::vec3 (0.0f, 0.0f, 0.0f))
		                                    ? G->hit_dir
		                                    : ((E (targ)->absmin + E (targ)->absmax) * 0.5f) - G->vr_decap_src);
		float left = damage;
		// for(i = 0; i < VR_LIMB_JOINTS; i++)
		float i = 0.0f;
		while (frame.turn () && (i < 24.0f))
		{
			float n = QCPP_LOADF (targ, game::at (G->vr_limb_wn, i));
			// (worn in: a later hit of the same blast counts its own pellets)
			int t91 = game::at (G->vr_limb_wn, i);
			QSETF (targ, t91, 233972, 0.0f);
			t0 = n <= 0.0f;
			if (!QI (t0))
			{
				t1 = (i == 0.0f) && E (targ)->vr_headless;
			}
			if (t0 || t1)
			{
			}
			else
			{
				float share = (damage * n) / total;
				left = left - share;
				qc::VR_Limb_WearInto (targ, attacker, i, share, dir * qk::VR_DECAP_SHOT_SPEED, how, hp, Str (kindName));
			}
			i = i + 1.0f;
		}
		targ.set (&qfields::vr_limb_wtotal, 0.0f);
		if (left < damage)
		{
			bi::dprint (bi::sprintf (qstr::corpse_limb_s_blast_1f_of, E (targ)->classname.bits (), damage - left, damage));
		}
		return qbi::max_ (0.0f, left);
	}
	if ((G->vr_limb_wear_ent == targ) && (G->vr_limb_wear_time == G->time))
	{
		at = G->vr_limb_wear_at;
	}
	else if ((G->hit_kind != qk::QVR_HITKIND_NONE) && qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		at = G->hit_pos;
	}
	else
	{
		if (qc::VR_Hit_On (targ) && qvne (G->hit_at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			at = G->hit_at;
		}
		else
		{
			if ((inflictor != attacker) && (inflictor != G->world) && (inflictor != targ))
			{
				at = E (inflictor)->origin;
				// (nowhere known: the whole body's)
			}
			else
			{
				return damage;
			}
		}
	}
	float piece = qc::VR_Limb_WearPiece (targ, at);
	if (piece < 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::corpse_limb_s_s_torso_hit, E (targ)->classname.bits (), kindName));
		return damage;
	}
	if ((G->hit_kind == qk::QVR_HITKIND_NONE) && (inflictor != attacker) && (inflictor != G->world))
	{
		vel = E (inflictor)->velocity;
	}
	else
	{
		glm::vec3 d = G->hit_dir;
		if (qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			d = (inflictor != attacker) && (inflictor != G->world)
			        ? E (inflictor)->velocity
			        : at - (E (attacker)->origin + E (attacker)->view_ofs);
		}
		QSETV (OFS_RETURN, qbi::normalize (d));
		vel = QV (OFS_RETURN) * qk::VR_DECAP_SHOT_SPEED;
	}
	qc::VR_Limb_WearInto (targ, attacker, piece, damage, vel, how, hp, Str (kindName));
	return 0.0f;
}

// vr_limbs.qc:719
float VR_Limb_Saw (Ent e, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Saw);
	if (!qbi::cvar_hget (G->cvarh_vr_decap_chainsaw) || !qc::VR_Limb_Allowed (e))
	{
		return 0.0f;
	}
	float bone = qc::VR_Limb_At (e, xAt);
	if (bone < 0.0f)
	{
		return 0.0f;
	}
	int b = qc::VR_Blow (game::self (), xHand).ofs ();
	glm::vec3 v0 = qc::VR_Blow_ToWorld (game::self (), qc::VR_Melee_PointVel (Ent (b), 1.0f));
	glm::vec3 vel = v0 * qc::VRMetersToUnits ();
	if (E (e)->health <= 0.0f || E (e)->vr_corpse == 2.0f || E (e)->vr_corpse_dying)
	{
		if (!QI (qbi::cvar_hget (G->cvarh_vr_limbs_corpses)))
		{
			return 0.0f;
		}
		G->vr_decap_limb = bone;
		G->vr_decap_by = G->self;
		G->vr_decap_chance = 1.0f;
		G->vr_decap_how = qk::QVR_DECAP_SAW;
		float t0 = qc::VR_Decap_Roll (e);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Limb_Cut (e, G->self, vel, qk::QVR_DECAP_SAW, bone, 0.0f);
		}
		if (t0 && F (OFS_RETURN))
		{
			return 2.0f;
		}
		return 0.0f;
	}
	if (qc::VR_Limb_Arm (e, G->self, xAt, vel, qk::QVR_DECAP_SAW, bone) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_limbs.qc:749
float VR_Limb_RagdollPiece (Ent targ, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_RagdollPiece);
	float t90;
	if (E (targ)->health <= 0.0f)
	{
		return qc::VR_Limb_WearPiece (targ, xAt);
	}
	float t0 = !E (targ)->vr_headless;
	if (QI (t0))
	{
		t90 = qc::VR_Decap_Allowed (targ);
	}
	return qc::VR_Limb_PieceAt (targ, xAt, float (t0 && t90), 1.0f);
}

// vr_limbs.qc:763
float VR_Limb_RagdollHit (Ent targ, Ent by, glm::vec3 xAt, glm::vec3 xVel, float xDamage, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_RagdollHit);
	float piece = qc::VR_Limb_RagdollPiece (targ, xAt);
	if (E (targ)->health > 0.0f)
	{
		if (piece == 0.0f)
		{
			qc::VR_Decap_Arm (targ, by, xAt, xVel, xHow);
		}
		else if (piece > 0.0f)
		{
			qc::VR_Limb_Arm (targ, by, xAt, xVel, xHow, piece);
		}
		// (the piece it wears: VR_Limb_CorpseWear)
	}
	else
	{
		G->vr_limb_wear_at = xAt;
		G->vr_limb_wear_ent = targ;
		G->vr_limb_wear_time = G->time;
	}
	qc::T_Damage (targ, by, by, xDamage);
	G->vr_limb_wear_ent = G->world;
	return piece;
}

// vr_limbs.qc:790
float VR_Limb_Thrown (Ent m, Ent xAxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Thrown);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float t0 = !qbi::cvar_hget (G->cvarh_vr_decap_thrown);
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (m);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	glm::vec3 vel = E (xAxe)->velocity;
	glm::vec3 at = E (xAxe)->vr_stick_at;
	float bone = qc::VR_Limb_At (m, at);
	t0 = bone < 0.0f;
	if (!QI (t0))
	{
		t1 = qbi::vlen (vel);
		t1 = t1 / qc::VRMetersToUnits ();
		t1 = t1 < qbi::cvar_hget (G->cvarh_vr_decap_speed);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	int by = qc::VR_Throw_Thrower (xAxe).ofs ();
	if (E (m)->health > 0.0f)
	{
		return qc::VR_Limb_Arm (m, Ent (by), at, vel, qk::QVR_DECAP_THROWN, bone);
	}
	if ((G->time - E (m)->vr_decap_died) < qk::VR_DECAP_DIED_LATE)
	{
		qc::VR_Limb_Cut (m, Ent (by), vel, qk::QVR_DECAP_THROWN, bone, 1.0f);
	}
	return 0.0f;
}

// vr_limbs.qc:816
void VR_Limb_Pellet (Ent e, float xDamage, glm::vec3 xAt, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Pellet);
	float t1 = !G->vr_sgib_blast;
	if ((!G->vr_decap_weapon) || t1 || !qc::VR_Limb_Allowed (e))
	{
		return;
	}
	if (E (e)->vr_limb_bserial != G->vr_sgib_blastserial)
	{
		e.set (&qfields::vr_limb_bserial, G->vr_sgib_blastserial);
		// for(float i = 0; i < VR_LIMB_JOINTS; i++)
		float i = 0.0f;
		while (frame.turn () && (i < 24.0f))
		{
			int t90 = game::at (G->vr_limb_bdmg, i);
			QSETF (e, t90, 234298, 0.0f);
			i = i + 1.0f;
		}
		e.set (&qfields::vr_limb_btotal, 0.0f);
		e.set (&qfields::vr_limb_bat, glm::vec3 (0.0f, 0.0f, 0.0f));
		e.set (&qfields::vr_limb_bn, 0.0f);
	}
	e.set (&qfields::vr_limb_btotal, E (e)->vr_limb_btotal + xDamage);
	float bone = qc::VR_Limb_At (e, xAt);
	// if(bone >= 0 && bone < VR_LIMB_JOINTS)
	if ((bone >= 0.0f) && (bone < 24.0f))
	{
		int t91 = game::at (G->vr_limb_bdmg, bone);
		float t0 = QF (t91);
		t1 = QCPP_LOADF (e, game::at (G->vr_limb_bdmg, bone));
		QSETF (e, QI (t0), 234327, t1 + xDamage);
		e.set (&qfields::vr_limb_bat, E (e)->vr_limb_bat + xAt);
		e.set (&qfields::vr_limb_bn, E (e)->vr_limb_bn + 1.0f);
	}
}

// vr_limbs.qc:845
float VR_Limb_BlastArm (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BlastArm);
	if ((!G->vr_decap_weapon) || !G->vr_sgib_blast || !(float)((int)self->flags & (int)qk::FL_CLIENT) ||
	    (E (targ)->vr_limb_bserial != G->vr_sgib_blastserial) || (E (targ)->vr_limb_bn <= 0.0f))
	{
		return 0.0f;
	}
	float best = -1.0f;
	float bestDmg = 0.0f;
	// for(float i = 0; i < VR_LIMB_JOINTS; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 24.0f))
	{
		float t0 = QCPP_LOADF (targ, game::at (G->vr_limb_bdmg, i));
		if (t0 > bestDmg)
		{
			bestDmg = QCPP_LOADF (targ, game::at (G->vr_limb_bdmg, i));
			best = i;
		}
		i = i + 1.0f;
	}
	float share = bestDmg / qbi::max_ (0.00100000005f, E (targ)->vr_limb_btotal);
	float least = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_head_share)));
	if (best < 0.0f || (share < least && !qc::VR_Decap_QuadPops (self)))
	{
		return 0.0f;
	}
	if (qc::VR_Limb_IsZombie (targ) && (E (targ)->vr_limb_btotal < qk::VR_DECAP_ZOMBIE_DOWN))
	{
		return 0.0f;
	}
	glm::vec3 at = E (targ)->vr_limb_bat * (1.0f / E (targ)->vr_limb_bn);
	glm::vec3 dir = qbi::normalize (at - G->vr_decap_src);
	if (!QI (qc::VR_Limb_Arm (targ, self, at, dir * qk::VR_DECAP_SHOT_SPEED, G->vr_decap_weapon, best)))
	{
		return 0.0f;
	}
	G->vr_decap_chance = qc::VR_Decap_PopChance (G->vr_decap_weapon, qbi::vlen (at - G->vr_decap_src), share);
	G->vr_decap_why = game::Str (bi::sprintf (qstr::n0f_of_the_blast_at_limb, share * 100.0f, best).id ());
	return 1.0f;
}

// vr_limbs.qc:885
float VR_Limb_BoltArm (Ent self, Ent targ, glm::vec3 xAt, glm::vec3 xDir, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BoltArm);
	if ((G->vr_decap_weapon != qk::QVR_DECAP_LIGHTNING) || !(float)((int)self->flags & (int)qk::FL_CLIENT) ||
	    !E (targ)->takedamage || !qc::VR_Limb_Allowed (targ))
	{
		return 0.0f;
	}
	float bone = qc::VR_Limb_At (targ, xAt);
	if ((bone < 0.0f) || (qc::VR_Limb_IsZombie (targ) && (xDamage < qk::VR_DECAP_ZOMBIE_DOWN)))
	{
		return 0.0f;
	}
	if (!QI (qc::VR_Limb_Arm (targ, self, xAt, qbi::normalize (xDir) * qk::VR_DECAP_SHOT_SPEED, qk::QVR_DECAP_LIGHTNING, bone)))
	{
		return 0.0f;
	}
	G->vr_decap_chance = qc::VR_Decap_PopChance (qk::QVR_DECAP_LIGHTNING,
	                                             qbi::vlen (xAt - (self->origin + self->view_ofs)),
	                                             1.0f);
	G->vr_decap_why = qstr::a_bolt_at_a_limb;
	return 1.0f;
}

// vr_limbs.qc:907
float VR_Limb_ThrownArm (Ent targ, Ent xThing, Ent by, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_ThrownArm);
	if (!(float)((int)E (by)->flags & (int)qk::FL_CLIENT) || (E (targ)->health <= 0.0f) ||
	    !qc::VR_Limb_Allowed (targ) || ((G->vr_decap_ent == targ) && (G->vr_decap_time == G->time)))
	{
		return 0.0f;
	}
	float quad = qc::VR_Decap_QuadPops (by);
	// (xThing.weapon == WID_SWORD || xThing.weapon == WID_AXE || xThing.weapon == WID_CHAINSAW || xThing.weapon == WID_SUPERAXE))
	if (QCPP_SEQ (E (xThing)->classname, qstr::thrown_weapon) && !quad &&
	    (((E (xThing)->weapon == WID_SWORD) || (E (xThing)->weapon == WID_AXE) || (E (xThing)->weapon == WID_CHAINSAW)) ||
	     E (xThing)->weapon == 18.0f))
	{
		return 0.0f;
	}
	float bone = qc::VR_Limb_At (targ, E (xThing)->origin);
	if ((bone < 0.0f) || (qc::VR_Limb_IsZombie (targ) && (xDamage < qk::VR_DECAP_ZOMBIE_DOWN)))
	{
		return 0.0f;
	}
	float mass = qc::VR_Thrown_Mass (xThing);
	float chance = (mass >= qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_mass)) || quad
	                   ? 1.0f
	                   : qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_light_chance)));
	if (chance <= 0.0f ||
	    !qc::VR_Limb_Arm (targ, by, E (xThing)->origin, E (xThing)->velocity, qk::QVR_DECAP_THROWN_BLUNT, bone))
	{
		return 0.0f;
	}
	G->vr_decap_chance = chance;
	G->vr_decap_why = game::Str (bi::sprintf (qstr::n1f_kg_at_limb_g, mass, bone).id ());
	return 1.0f;
}

// vr_limbs.qc:937
float VR_Limb_QuadArm (Ent targ, Ent inflictor, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_QuadArm);
	glm::vec3 at;
	if (!qc::VR_Decap_QuadPops (attacker) || G->vr_decap_weapon || (E (targ)->health <= 0.0f) || !E (targ)->takedamage ||
	    !qc::VR_Limb_Allowed (targ) || ((G->vr_decap_ent == targ) && (G->vr_decap_time == G->time)))
	{
		return 0.0f;
	}
	glm::vec3 dir = E (inflictor)->velocity;
	if (qc::VR_Hit_On (targ) != 0.0f)
	{
		at = G->hit_at;
		if ((inflictor == attacker) || (qbi::vlen (dir) < 1.0f))
		{
			dir = at - (E (attacker)->origin + E (attacker)->view_ofs);
		}
	}
	else
	{
		if ((inflictor != attacker) && (inflictor != G->world))
		{
			at = E (inflictor)->origin;
		}
		else
		{
			return 0.0f;
		}
	}
	float bone = qc::VR_Limb_At (targ, at);
	if ((bone < 0.0f) || (qc::VR_Limb_IsZombie (targ) && ((xDamage * 4.0f) < qk::VR_DECAP_ZOMBIE_DOWN)))
	{
		return 0.0f;
	}
	if (!QI (qc::VR_Limb_Arm (targ, attacker, at, qbi::normalize (dir) * qk::VR_DECAP_SHOT_SPEED, qk::QVR_DECAP_QUAD, bone)))
	{
		return 0.0f;
	}
	G->vr_decap_why = game::Str (bi::sprintf (qstr::s_at_limb_g, E (inflictor)->classname.bits (), bone).id ());
	return 1.0f;
}

// vr_limbs.qc:979
float VR_Limb_TopJoints (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TopJoints);
	float all = bi::ragdolllimbs (e, 0.0f);
	float top = 0.0f;
	// for(float b = 1; b < VR_LIMB_JOINTS; b++)
	float b = 1.0f;
	while (frame.turn () && (b < 24.0f))
	{
		float bit = qc::VR_Limb_Bit (b);
		if ((float)((int)all & (int)bit) && !((float)((int)all & (int)qc::VR_Limb_Bit (bi::ragdolllimbs (e, 5.0f, b)))))
		{
			top = (float)((int)top | (int)bit);
		}
		b = b + 1.0f;
	}
	return top;
}

// vr_limbs.qc:997
float VR_Limb_BlastPops (Ent e, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BlastPops);
	float ternary;
	if ((G->vr_limb_blast_time != G->time) || !qc::VR_Limb_Allowed (e) ||
	    (!xLive && !qbi::cvar_hget (G->cvarh_vr_limbs_corpses)))
	{
		return 0.0f;
	}
	float radius = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_limbs_blast_radius));
	float scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_limbs_chance_scale));
	float quad = qc::VR_Decap_QuadPops (G->vr_limb_blast_by);
	float top = qc::VR_Limb_TopJoints (e);
	// A direct hit's kill: one roll (vr_gore_direct_limbs) whether it takes limbs off, the nearest it surely and the others
	// by their own chance, or none: the body gibbed whole, as hard a hit gibs it.
	float nearestLimb = 0.0f;
	if (xLive != 0.0f && quad == 0.0f && gibblast::direct (e))
	{
		if (qbi::random () >= qvr::vr_gore_direct_limbs.value * scale)
		{
			return 0.0f;
		}
		float nearest = 1e9f;
		for (int limb = 1; limb < 24; limb++)
		{
			if (((int)top & (int)qc::VR_Limb_Bit ((float)limb)) != 0)
			{
				const float away = qbi::vlen (bi::limbplace (e, (float)limb, 0.0f) - G->vr_limb_blast_at);
				if (away < nearest)
				{
					nearest = away;
					nearestLimb = (float)limb;
				}
			}
		}
	}
	float n = 0.0f;
	// for(float b = 1; b < VR_LIMB_JOINTS; b++)
	float b = 1.0f;
	while (frame.turn () && (b < 24.0f))
	{
		if (!((float)((int)top & (int)qc::VR_Limb_Bit (b))))
		{
		}
		else
		{
			glm::vec3 at = bi::limbplace (e, b, 0.0f);
			float d = qbi::vlen (at - G->vr_limb_blast_at);
			if (quad != 0.0f || b == nearestLimb)
			{
				ternary = 1.0f;
			}
			else
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_limbs_blast_chance);
				F (OFS_PARM0) = 0.0f;
				F (OFS_PARM1) = 1.0f - (d / radius);
				float t0 = F (OFS_RETURN);
				QCPP_BUILTIN (234769, 2, 58); // max
				ternary = qbi::min_ (1.0f, (t0 * F (OFS_RETURN)) * scale);
			}
			float c = ternary;
			if (c <= 0.0f)
			{
			}
			else
			{
				float r = qbi::cvar_hget (G->cvarh_vr_decap_pop_roll);
				if (r < 0.0f)
				{
					r = qbi::random ();
				}
				bi::dprint (bi::sprintf (qstr::limbs_blast_at_0f_units_from, d, E (e)->classname.bits (), b, c, r));
				if (r >= c)
				{
				}
				else
				{
					glm::vec3 vel = qbi::normalize (at - G->vr_limb_blast_at) * 300.0f;
					if (qc::VR_Limb_Cut (e, G->vr_limb_blast_by, vel, qk::QVR_DECAP_BLAST, b, xLive) != 0.0f)
					{
						n = n + 1.0f;
					}
				}
			}
		}
		b = b + 1.0f;
	}
	return n;
}

// vr_limbs.qc:1043
void VR_Limb_BlastKilled (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BlastKilled);
	// (a rocket's own damage is no splash: a direct hit's too)
	const bool blast = G->hit_kind == qk::QVR_HITKIND_SPLASH || gibblast::direct (e);
	if (!blast || qc::VR_Limb_BlastPops (e, 1.0f) <= 0.0f)
	{
		return;
	}
	if (E (e)->health < -1.0f)
	{
		e.set (&qfields::health, -1.0f);
	}
	if (qc::VR_Limb_IsZombie (e) != 0.0f)
	{
		e.set (&qfields::th_die, game::Fn (fnum::VR_Decap_ZombieDie));
	}
}

// vr_limbs.qc:1061
void VR_Limb_GibAll (Ent self, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_GibAll);
	glm::vec3 spin;
	if (!qbi::cvar_hget (G->cvarh_vr_gib_limbs) || !qbi::cvar_hget (G->cvarh_vr_limbs) ||
	    !(float)((int)self->flags & (int)qk::FL_MONSTER) || self->vr_gib)
	{
		return;
	}
	float top = qc::VR_Limb_TopJoints (self);
	if (!QI (top))
	{
		return;
	}
	self.set (&qfields::vr_limb_gibbed, G->time);
	// for(float b = 1; b < VR_LIMB_JOINTS; b++)
	float b = 1.0f;
	while (frame.turn () && (b < 24.0f))
	{
		if (!((float)((int)top & (int)qc::VR_Limb_Bit (b))))
		{
		}
		else
		{
			int m = bi::limbmodel (self, b).id ();
			if (QCPP_SEQ (m, qstr::empty))
			{
			}
			else
			{
				glm::vec3 v0 = qc::VR_Gore_Fling (qc::VelocityForDamage (self, dm));
				glm::vec3 vel = v0 + bi::limbplace (self, b, 2.0f);
				spin.x = qc::crandom () * 8.0f;
				spin.y = qc::crandom () * 8.0f;
				spin.z = qc::crandom () * 8.0f;
				v0 = bi::limbplace (self, b, 0.0f);
				bi::limbplace (self, b, 1.0f);
				qc::VR_Limb_Throw (self, Str (m), b, v0, QV (OFS_RETURN), vel, spin);
				G->vr_limb_cuts = G->vr_limb_cuts + 1.0f;
			}
		}
		b = b + 1.0f;
	}
}

// vr_limbs.qc:1095
float VR_Limb_GibsWanted (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_GibsWanted);
	if (qbi::cvar_hget (G->cvarh_vr_gib_limbs) != 2.0f || !qbi::cvar_hget (G->cvarh_vr_limbs))
	{
		return 1.0f;
	}
	if (self->vr_limb_gibbed == G->time)
	{
		return 0.0f;
	}
	return !((float)((int)self->flags & (int)qk::FL_MONSTER) && !self->vr_gib && qc::VR_Limb_TopJoints (self));
}

// vr_limbs.qc:1111
float VR_Decap_Blow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Blow);
	if (qc::VR_Decap_HeadBlow (self, targ, attacker, xDamage) != 0.0f)
	{
		return 1.0f;
	}
	return qc::VR_Limb_Blow (self, targ, attacker, xDamage);
}

// vr_limbs.qc:1120
float VR_Decap_CorpseBlow (Ent c, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_CorpseBlow);
	if (qc::VR_Decap_HeadCorpseBlow (c, xHand, xAt) != 0.0f)
	{
		return 1.0f;
	}
	return qc::VR_Limb_CorpseBlow (c, xHand, xAt);
}

// vr_limbs.qc:1129
float VR_Decap_Saw (Ent e, float xHand, glm::vec3 xAt)
{
	const FnFrame frame (fnum::VR_Decap_Saw);
	float r = qc::VR_Decap_HeadSaw (e, xHand, xAt);
	if (r != 0.0f)
	{
		return r;
	}
	return qc::VR_Limb_Saw (e, xHand, xAt);
}

// vr_limbs.qc:1139
float VR_Dismember_Thrown (Ent m, Ent xAxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dismember_Thrown);
	if (qc::VR_Decap_HeadThrown (m, xAxe) != 0.0f)
	{
		return 1.0f;
	}
	return qc::VR_Limb_Thrown (m, xAxe);
}

// vr_limbs.qc:1148
void VR_Decap_Pellet (Ent e, float xDamage, glm::vec3 xAt, glm::vec3 xDir)
{
	const FnFrame frame (fnum::VR_Decap_Pellet);
	qc::VR_Decap_HeadPellet (e, xDamage, xAt, xDir);
	qc::VR_Limb_Pellet (e, xDamage, xAt, xDir);
	// (a corpse's pieces' own health: VR_Limb_CorpseWear)
	qc::VR_Limb_WearPellet (e, xAt);
}

// vr_limbs.qc:1155
float VR_Decap_BlastArm (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BlastArm);
	if (qc::VR_Decap_HeadBlastArm (self, targ) != 0.0f)
	{
		return 1.0f;
	}
	return qc::VR_Limb_BlastArm (self, targ);
}

// vr_limbs.qc:1164
float VR_Decap_BoltArm (Ent self, Ent targ, glm::vec3 xAt, glm::vec3 xDir, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BoltArm);
	if (qc::VR_Decap_HeadBoltArm (self, targ, xAt, xDir, xDamage) != 0.0f)
	{
		return 1.0f;
	}
	return qc::VR_Limb_BoltArm (self, targ, xAt, xDir, xDamage);
}

// vr_limbs.qc:1179
float VR_Decap_ProjArm (Ent targ, Ent attacker, glm::vec3 xAt, glm::vec3 xDir, float xDamage, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ProjArm);
	if ((xKind != qk::QVR_PROJ_LASER) && (xKind != qk::QVR_PROJ_BOLT))
	{
		return 0.0f;
	}
	F (OFS_RETURN) = qbi::cvar_hget (
	    xKind == qk::QVR_PROJ_LASER ? G->cvarh_vr_decap_pop_laser : G->cvarh_vr_decap_pop_projectile);
	float chance = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	int what = xKind == qk::QVR_PROJ_LASER ? qstr::a_laser_bolt.id () : qstr::a_projectile.id ();
	if (((chance <= 0.0f) || !E (targ)->takedamage) || !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER) ||
	    (targ == attacker))
	{
		return 0.0f;
	}
	xDir = qbi::normalize (xDir);
	float t0 = qc::VR_Decap_Allowed (targ);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_OnHead (targ, xAt, xDir);
	}
	if (t0 && F (OFS_RETURN))
	{
		t0 = qc::VR_Decap_IsZombie (targ);
		float t1 = xDamage < qk::VR_DECAP_ZOMBIE_DOWN;
		if ((t0 && t1) || !qc::VR_Decap_Arm (targ, attacker, xAt, xDir * qk::VR_DECAP_SHOT_SPEED, qk::QVR_DECAP_LASER))
		{
			return 0.0f;
		}
		G->vr_decap_chance = chance;
		G->vr_decap_why = game::Str (what);
		return 1.0f;
	}
	if (!QI (qc::VR_Limb_Allowed (targ)))
	{
		return 0.0f;
	}
	float bone = qc::VR_Limb_At (targ, xAt);
	if ((bone < 0.0f) || (qc::VR_Limb_IsZombie (targ) && (xDamage < qk::VR_DECAP_ZOMBIE_DOWN)) ||
	    !qc::VR_Limb_Arm (targ, attacker, xAt, xDir * qk::VR_DECAP_SHOT_SPEED, qk::QVR_DECAP_LASER, bone))
	{
		bi::dprint (bi::sprintf (qstr::limbs_no_s_at_s_at, what, E (targ)->classname.bits (), xAt, bone));
		return 0.0f;
	}
	G->vr_decap_chance = chance;
	G->vr_decap_why = game::Str (bi::strcat (Str (what), qstr::at_a_limb).id ());
	return 1.0f;
}

// vr_limbs.qc:1219
float VR_Dismember_ThrownArm (Ent targ, Ent xThing, Ent by, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dismember_ThrownArm);
	if (qc::VR_Decap_HeadThrownArm (targ, xThing, by, xDamage) != 0.0f)
	{
		return 1.0f;
	}
	return qc::VR_Limb_ThrownArm (targ, xThing, by, xDamage);
}

// vr_limbs.qc:1228
float VR_Decap_QuadArm (Ent targ, Ent inflictor, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_QuadArm);
	if (qc::VR_Decap_HeadQuadArm (targ, inflictor, attacker, xDamage) != 0.0f)
	{
		return 1.0f;
	}
	return qc::VR_Limb_QuadArm (targ, inflictor, attacker, xDamage);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
