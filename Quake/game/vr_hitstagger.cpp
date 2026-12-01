// vr_hitstagger.cpp -- the game code of QuakeC's vr_hitstagger.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_hitstagger.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HitStagger_Head = 9367;
constexpr int VR_HitStagger_Chance = 9368;
constexpr int VR_HitStagger_Can = 9369;
constexpr int VR_HitStagger_Try = 9370;
constexpr int VR_HitStagger_Melee = 9371;
constexpr int VR_HitStagger_Throw = 9372;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow {54339}; // "a blow"
constexpr game::StrImm a_blow_to_the_head {63799}; // "a blow to the head"
constexpr game::StrImm a_throw_1f_kg_0f_kg {63800}; // "a throw (%.1f kg, %.0f kg m/s)"
constexpr game::StrImm hit_stagger_s_by_s_impact {63795}; // "hit stagger: %s by %s (impact %.2f, %.1f damage): chance ..."
constexpr game::StrImm hit_stagger_s_by_s_impact_2 {63796}; // "hit stagger: %s by %s (impact %.2f, %.1f damage): chance ..."
constexpr game::StrImm hit_stagger_s_by_s_impact_3 {63798}; // "hit stagger: %s by %s (impact %.2f, %.1f damage): chance ..."
constexpr game::StrImm staggers_push_2f_balance_2f_nl {63797}; // ": staggers, push %.2f, balance %.2f\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_hitstagger.qc:27
float VR_HitStagger_Head (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitStagger_Head);
	float t0;
	// if(VR_Hit_On(e))
	t0 = qc::VR_Hit_On (e) != 0.0f;
	if (QI (t0))
	{
		// return hit_zone == VR_REGION_HEAD;
		return G->hit_zone == 1.0f;
	}
	// if(xAt == '0 0 0' || e.size_z <= 0)
	if (qveq (xAt, glm::vec3 (0.0f, 0.0f, 0.0f)) || E (e)->size.z <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// return xAt_z >= e.absmax_z - e.size_z * 0.2;
	return xAt.z >= (E (e)->absmax.z - (E (e)->size.z * 0.200000003f));
}

// vr_hitstagger.qc:41
float VR_HitStagger_Chance (Ent e, float xImpact, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitStagger_Chance);
	float full, ternary, share, ternary_77505, score, lo, p, resist, t0;
	// float full = e.max_health > 0 ? e.max_health : e.health;
	if (E (e)->max_health > 0.0f)
	{
		ternary = E (e)->max_health;
	}
	else
	{
		ternary = E (e)->health;
	}
	full = ternary;
	// float share = full > 0 ? min(1, max(0, xDamage) / full) : 0;
	if (full > 0.0f)
	{
		t0 = qbi::max_ (0.0f, xDamage) / full;
		t0 = qbi::min_ (1.0f, t0);
		ternary_77505 = t0;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	share = ternary_77505;
	// float score = xImpact + max(0, cvar_hget(cvarh_vr_hit_stagger_damage)) * share;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_damage)) * share;
	score = xImpact + t0;
	// float lo = min(0.99, max(0, cvar_hget(cvarh_vr_hit_stagger_min)));
	lo = qbi::min_ (0.99000001f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_min)));
	// float p = min(1, max(0, (score - lo) / (1 - lo)));
	p = qbi::min_ (1.0f, qbi::max_ (0.0f, (score - lo) / (1.0f - lo)));
	// float resist = max(0, cvar_hget(cvarh_vr_hit_stagger_resist));
	resist = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_resist));
	// if(full > VR_HST_HEALTH_REF && resist > 0)
	if ((full > G->IID_LAVA_NAILGUN_) && (resist > 0.0f))
	{
		// p = p * pow(VR_HST_HEALTH_REF / full, resist);
		p = p * bi::pow (G->IID_LAVA_NAILGUN_ / full, resist);
	}
	// return p * max(0, cvar_hget(cvarh_vr_hit_stagger_chance)) * max(0, monstergroupget(e, MGP_STAGGER)) * VR_Poise_Factor(e);
	t0 = p * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_chance));
	t0 = t0 * qbi::max_ (0.0f, bi::monstergroupget (e, G->IID_HORN_OF_CONJURING_));
	t0 = t0 * qc::VR_Poise_Factor (e);
	return t0;
}

// vr_hitstagger.qc:61
float VR_HitStagger_Can (Ent e, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitStagger_Can);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float full, ternary, t0;
	// if(!cvar_hget(cvarh_vr_hit_stagger) || (!(xBy.flags & FL_CLIENT) && !vr_hst_impact) || !(e.flags & FL_MONSTER) || e.health <= 0 ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	if (!QI (t0))
	{
		t1 = (!(float)((int)E (xBy)->flags & (int)G->FL_CLIENT_)) && (!G->vr_hst_impact);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = (t0 || t1) || E (e)->health <= 0.0f;
	// e.vr_knockdown || e.vr_corpse || e.vr_corpse_dying || time < e.vr_hst_next || e.solid == SOLID_BSP ||
	t0 = t0 || E (e)->vr_knockdown;
	t0 = t0 || E (e)->vr_corpse;
	t1 = E (e)->vr_corpse_dying;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = G->time < E (e)->vr_hst_next;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.vr_parry_stagger_until > time || (VR_IsDummy(e) && cvar_hget(cvarh_vr_dummy_anchored)))
		t1 = E (e)->vr_parry_stagger_until > G->time;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qc::VR_IsDummy (e);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float full = e.max_health > 0 ? e.max_health : e.health;
	if (E (e)->max_health > 0.0f)
	{
		ternary = E (e)->max_health;
	}
	else
	{
		ternary = E (e)->health;
	}
	full = ternary;
	// return full < VR_HST_BOSS;
	return full < G->VR_DUMMY_HEALTH_;
}

// vr_hitstagger.qc:76
float VR_HitStagger_Try (Ent e, Ent xBy, glm::vec3 xDir, float xImpact, float xDamage, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitStagger_Try);
	float chance, roll, loud, push, bashPush, kd, kdRoll, balance, t0;
	int oldSelf, t1;
	// if(!VR_HitStagger_Can(e, xBy))
	t0 = qc::VR_HitStagger_Can (e, xBy);
	if (!QI (t0))
	{
		// return 0;
		return 0.0f;
	}
	// float chance = VR_HitStagger_Chance(e, xImpact, xDamage);
	chance = qc::VR_HitStagger_Chance (e, xImpact, xDamage);
	// e.vr_hst_last_chance = chance; // (the tests compare them: vr_systems_test 16)
	e.set (&qfields::vr_hst_last_chance, chance);
	// float roll = random();
	roll = qbi::random ();
	// float loud = vr_hst_test || cvar_hget(cvarh_vr_knockdown_debug);
	if (!(G->vr_hst_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	loud = G->vr_hst_test || F (OFS_RETURN);
	// if(roll >= chance)
	if (roll >= chance)
	{
		// if(loud && chance > 0)
		if (loud && (chance > 0.0f))
		{
			// e.classname, xWhat, xImpact, xDamage, chance, roll));
			bi::dprint (
			    bi::sprintf (qstr::hit_stagger_s_by_s_impact, E (e)->classname.bits (), xWhat, xImpact, xDamage, chance, roll));
		}
		// return 0;
		return 0.0f;
	}
	// xDir_z = 0;
	xDir.z = 0.0f;
	// xDir = normalize(xDir);
	xDir = qbi::normalize (xDir);
	// if(xDir == '0 0 0')
	if (qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// xDir = normalize(e.origin - xBy.origin);
		xDir = qbi::normalize (E (e)->origin - E (xBy)->origin);
		// xDir_z = 0;
		xDir.z = 0.0f;
		// xDir = normalize(xDir);
		xDir = qbi::normalize (xDir);
	}
	// e.vr_hst_next = time + max(0, cvar_hget(cvarh_vr_hit_stagger_cooldown));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_hit_stagger_cooldown);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	e.set (&qfields::vr_hst_next, G->time + F (OFS_RETURN));
	// VR_Manhandle_Shaken(e); // (a hand's hold may knock it down a moment: vr_foegrab_manhandle_stagger)
	qc::VR_Manhandle_Shaken (e);
	// float push = min(1.25, max(0.5, xImpact)) * max(0, cvar_hget(cvarh_vr_hit_stagger_push));
	t0 = qbi::min_ (1.25f, qbi::max_ (0.5f, xImpact));
	push = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_push));
	// float bashPush = cvar_hget(cvarh_vr_bash_push) * push * max(0, monstergroupget(e, MGP_PUSH)); // (its group's push)
	t0 = qbi::cvar_hget (G->cvarh_vr_bash_push) * push;
	bashPush = t0 * qbi::max_ (0.0f, bi::monstergroupget (e, G->IID_EMPATHY_SHIELDS_));
	// VR_Push(e, xDir, 520 * bashPush, 140 * bashPush);
	qc::VR_Push (e, xDir, 520.0f * bashPush, 140.0f * bashPush);
	// if(cvar_hget(cvarh_vr_knockdown) && e.vr_kd_chance_h && !(e.flags & (FL_FLY | FL_SWIM)) && canragdoll(e) &&
	t0 = qbi::cvar_hget (G->cvarh_vr_knockdown);
	t1 = QI (E (e)->vr_kd_chance_h);
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!(float)((int)E (e)->flags & (int)3.0f));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		bi::canragdoll (e);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// ragdollcanstagger(e))
		bi::ragdollcanstagger (e);
	}
	if (t0 && F (OFS_RETURN))
	{
		// float kd = monstergroupget(e, MGP_SHOVE) * VR_Poise_Factor(e) * max(0, cvar_hget(cvarh_vr_knockdown_chance)) *
		t0 = bi::monstergroupget (e, G->IID_WETSUIT_);
		t0 = t0 * qc::VR_Poise_Factor (e);
		t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_knockdown_chance));
		// min(1.5, xImpact) * VR_KD_Scale(e);
		t0 = t0 * qbi::min_ (1.5f, xImpact);
		kd = t0 * qc::VR_KD_Scale (e);
		// float kdRoll = random();
		kdRoll = qbi::random ();
		// float balance = min(1, max(0, 0.5 + (kdRoll - kd) * VR_KD_STAGGER_SLOPE));
		balance = qbi::min_ (1.0f, qbi::max_ (0.0f, 0.5f + ((kdRoll - kd) * G->VR_MELEE_WRIST_POMMEL_)));
		// if(VR_Knockdown_Stagger(e, xDir, bashPush, balance))
		t0 = qc::VR_Knockdown_Stagger (e, xDir, bashPush, balance) != 0.0f;
		if (QI (t0))
		{
			// if(loud)
			if (loud != 0.0f)
			{
				// xWhat, xImpact, xDamage, chance, roll));
				bi::dprint (
				    bi::sprintf (qstr::hit_stagger_s_by_s_impact_2, E (e)->classname.bits (), xWhat, xImpact, xDamage, chance, roll));
				// dprint(sprintf(": staggers, push %.2f, balance %.2f\n", bashPush, balance));
				bi::dprint (bi::sprintf (qstr::staggers_push_2f_balance_2f_nl, bashPush, balance));
			}
			// return 1;
			return 1.0f;
		}
		// entity oldSelf = self;
	}
	oldSelf = G->self.ofs ();
	// if(e.th_pain && !e.vr_knockdown)
	t0 = E (e)->th_pain.bits ();
	if (QI (t0))
	{
		t1 = QI (!E (e)->vr_knockdown);
	}
	if (t0 && QF (t1))
	{
		// self = e;
		G->self = e;
		// e.pain_finished = 0;
		e.set (&qfields::pain_finished, 0.0f);
		// e.th_pain(xBy, xDamage);
		QCALLD (E (e)->th_pain, xBy, xDamage);
		// e.attack_finished = max(e.attack_finished, time + VR_HST_PAIN_TIME * push / VR_Attr_Mult(e, VR_ATTR_ST_RECOVER)); // (an elite sooner: vr_elite_recover)
		t0 = G->VR_BLADE_FROM_AXE_ * push;
		t0 = t0 / qc::VR_Attr_Mult (e, G->MOVETYPE_BOUNCE_);
		e.set (&qfields::attack_finished, qbi::max_ (E (e)->attack_finished, G->time + t0));
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// else if(VR_AD_Code(e) && !e.vr_knockdown)
	}
	else
	{
		t0 = qc::VR_AD_Code (e);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (!E (e)->vr_knockdown);
		}
		if (t0 && QF (t1))
		{
			// VR_AD_Pain(e, xBy, xDamage, VR_HST_PAIN_TIME * push / VR_Attr_Mult(e, VR_ATTR_ST_RECOVER)); // AD support: AD's pain function (vr_ad_monsters.qc)
			t0 = G->VR_BLADE_FROM_AXE_ * push;
			t0 = t0 / qc::VR_Attr_Mult (e, G->MOVETYPE_BOUNCE_);
			qc::VR_AD_Pain (e, xBy, xDamage, t0);
		}
		// if(loud)
	}
	if (loud != 0.0f)
	{
		// e.classname, xWhat, xImpact, xDamage, chance, roll, bashPush));
		bi::dprint (
		    bi::sprintf (qstr::hit_stagger_s_by_s_impact_3, E (e)->classname.bits (), xWhat, xImpact, xDamage, chance, roll, bashPush));
	}
	// return 2;
	return 2.0f;
}

// vr_hitstagger.qc:151
float VR_HitStagger_Melee (Ent e, Ent xBy, glm::vec3 xDir, float xDamage, float xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitStagger_Melee);
	float impact;
	int ternary;
	// float impact = xDamage / max(1, cvar_hget(cvarh_vr_hit_stagger_melee_ref));
	impact = xDamage / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_melee_ref));
	// if(xHead)
	if (xHead != 0.0f)
	{
		// impact = impact * max(0, cvar_hget(cvarh_vr_hit_stagger_head));
		impact = impact * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_head));
	}
	// return VR_HitStagger_Try(e, xBy, xDir, impact, xDamage, xHead ? "a blow to the head" : "a blow");
	if (xHead != 0.0f)
	{
		ternary = qstr::a_blow_to_the_head.id ();
	}
	else
	{
		ternary = qstr::a_blow.id ();
	}
	return qc::VR_HitStagger_Try (e, xBy, xDir, impact, xDamage, game::Str (ternary));
}

// vr_hitstagger.qc:163
float VR_HitStagger_Throw (Ent e, Ent xBy, glm::vec3 xDir, float xMass, float xSpeed, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitStagger_Throw);
	float momentum, impact, r, t0;
	// float momentum = max(0, xMass) * max(0, xSpeed) / max(1, VRMetersToUnits());
	t0 = qbi::max_ (0.0f, xMass);
	t0 = t0 * qbi::max_ (0.0f, xSpeed);
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	momentum = t0 / qbi::max_ (1.0f, F (OFS_RETURN));
	// float impact = momentum / max(1, cvar_hget(cvarh_vr_hit_stagger_throw_ref));
	impact = momentum / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_throw_ref));
	// vr_hst_impact = TRUE; // (its momentum, whoever moved it: a hand's throw, a drop, a blast; DYNAMIC_SPAWNS.md)
	G->vr_hst_impact = G->TRUE_;
	// float r = VR_HitStagger_Try(e, xBy, xDir, impact, xDamage, sprintf("a throw (%.1f kg, %.0f kg m/s)", xMass, momentum));
	bi::sprintf (qstr::a_throw_1f_kg_0f_kg, xMass, momentum);
	r = qc::VR_HitStagger_Try (e, xBy, xDir, impact, xDamage, game::Str (QI (F (OFS_RETURN))));
	// vr_hst_impact = FALSE;
	G->vr_hst_impact = G->cVR_OffHand;
	// return r;
	return r;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HitStagger_Head ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitStagger_Head (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_HitStagger_Chance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitStagger_Chance (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_HitStagger_Can ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitStagger_Can (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_HitStagger_Try ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitStagger_Try (Ent (I (OFS_PARM0)),
	                                        Ent (I (OFS_PARM1)),
	                                        QV (OFS_PARM2),
	                                        F (OFS_PARM3),
	                                        F (OFS_PARM4),
	                                        game::Str (I (OFS_PARM5)));
}
void VR_HitStagger_Melee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitStagger_Melee (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_HitStagger_Throw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitStagger_Throw (Ent (I (OFS_PARM0)),
	                                          Ent (I (OFS_PARM1)),
	                                          QV (OFS_PARM2),
	                                          F (OFS_PARM3),
	                                          F (OFS_PARM4),
	                                          F (OFS_PARM5));
}
} // namespace qct
