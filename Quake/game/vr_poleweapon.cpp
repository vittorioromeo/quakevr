// vr_poleweapon.cpp -- the game code of QuakeC's vr_poleweapon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_poleweapon.h"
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
constexpr int VR_SpearHeld = 24506;
constexpr int VR_PoleWeapon = 24507;
constexpr int VR_PoleHeld = 24508;
constexpr int VR_PoleHeadFrom = 24509;
constexpr int VR_PoleMelee = 24510;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm anygrip_mode {76149}; // "anygrip_mode"
constexpr game::StrImm bl_from {76150}; // "bl_from"
constexpr game::StrImm dwlance {76152}; // "dwlance"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm s_a_thrust_s_2f_of {76153}; // "%s: a thrust, %s (%.2f of the line, %.1f m/s): %.0f damage\n"
constexpr game::StrImm s_s_a_blunt_blow_2f {76151}; // "%s: %s, a blunt blow (%.2f of the line, %.1f m/s): %.0f d..."
constexpr game::StrImm spear {59881}; // "spear"
constexpr game::StrImm the_head {54383}; // "the head"
constexpr game::StrImm the_shaft_a_poke {76154}; // "the shaft, a poke"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_poleweapon.qc:12
float VR_SpearHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SpearHeld);
	float t9 = F (87880); // (read before written on a path: the VM's slot)
	float t4;
	// return VRGetEntWeapon(self, xHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(self, xHand)) == VR_SWORDKIND_SPEAR;
	t4 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 13.0f;
	if (QI (t4))
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (
		    (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		t9 = F (OFS_RETURN) == G->IID_HORN_OF_CONJURING_;
	}
	return t4 && t9;
}

// vr_poleweapon.qc:19
float VR_PoleWeapon (float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PoleWeapon);
	float t0;
	// return weaponvalue(WeaponIdToModel(xWid, xFlags), "anygrip_mode") == 3;
	t0 = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (xWid, xFlags).bits ())), qstr::anygrip_mode) == 3.0f;
	return t0;
}

// vr_poleweapon.qc:25
float VR_PoleHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PoleHeld);
	float t0;
	// return VR_SpearHeld(xHand) || DW_LanceHeld(xHand);
	t0 = qc::VR_SpearHeld (self, xHand);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::DW_LanceHeld (self, xHand);
	}
	return t0 || F (OFS_RETURN);
}

// vr_poleweapon.qc:32
float VR_PoleHeadFrom (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PoleHeadFrom);
	float from, t0;
	// if(VR_SpearHeld(xHand))
	t0 = qc::VR_SpearHeld (self, xHand) != 0.0f;
	if (QI (t0))
	{
		// float from = weaponvalue(WeaponIdToModel(WID_SWORD, VRGetEntWeaponFlags(self, xHand)), "bl_from");
		from = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (13.0f,
		                                                      (self->weaponflags * (xHand != G->cVR_OffHand)) +
		                                                          (self->weaponflags2 * (xHand == G->cVR_OffHand)))
		                                     .bits ())),
		                        qstr::bl_from);
		// if(from > 0) { return from; }
		if (from > 0.0f)
		{
			return from;
		}
		// return cvar_hget(cvarh_vr_dw_lance_head);
	}
	return qbi::cvar_hget (G->cvarh_vr_dw_lance_head);
}

// vr_poleweapon.qc:55
void VR_PoleMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PoleMelee);
	float shaft, xdmg, ternary, head, ternary_77506, t0, t8;
	int b, ternary_77504, ternary_77507, ternary_77508, victim;
	glm::vec3 org;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (game::self (), xHand).ofs ();
	// float shaft = b.mh_kind == VR_MKIND_POMMEL;
	shaft = E (b)->mh_kind == G->VR_ATT_DAGGER_;
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(shaft ? cvarh_vr_dmg_gun_bash : cvarh_vr_dmg_axe));
	if (shaft != 0.0f)
	{
		ternary = G->cvarh_vr_dmg_gun_bash;
	}
	else
	{
		ternary = G->cvarh_vr_dmg_axe;
	}
	xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (ternary));
	// if(shaft)
	if (shaft != 0.0f)
	{
		// dprint(sprintf("%s: %s, a blunt blow (%.2f of the line, %.1f m/s): %.0f damage\n", VR_SpearHeld(xHand) ? "spear" : "dwlance",
		t0 = qc::VR_SpearHeld (game::self (), xHand) != 0.0f;
		if (QI (t0))
		{
			ternary_77504 = qstr::spear.id ();
		}
		else
		{
			ternary_77504 = qstr::dwlance.id ();
			// b.mh_part, b.mh_c_f, b.mh_speed, xdmg));
		}
		bi::dprint (
		    bi::sprintf (qstr::s_s_a_blunt_blow_2f, ternary_77504, E (b)->mh_part.bits (), E (b)->mh_c_f, E (b)->mh_speed, xdmg));
	}
	// if(b.mh_kind == VR_MKIND_STAB)
	if (E (b)->mh_kind == G->TRUE_)
	{
		// float head = (b.mh_c_f >= VR_PoleHeadFrom(xHand));
		t0 = E (b)->mh_c_f;
		head = t0 >= qc::VR_PoleHeadFrom (game::self (), xHand);
		// xdmg = xdmg * (head ? cvar_hget(cvarh_vr_dw_lance_thrust) : cvar_hget(cvarh_vr_dw_lance_poke));
		if (head != 0.0f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_dw_lance_thrust);
			ternary_77506 = t0;
		}
		else
		{
			ternary_77506 = qbi::cvar_hget (G->cvarh_vr_dw_lance_poke);
		}
		xdmg = xdmg * ternary_77506;
		// dprint(sprintf("%s: a thrust, %s (%.2f of the line, %.1f m/s): %.0f damage\n", VR_SpearHeld(xHand) ? "spear" : "dwlance",
		t0 = qc::VR_SpearHeld (game::self (), xHand) != 0.0f;
		if (QI (t0))
		{
			ternary_77507 = qstr::spear.id ();
		}
		else
		{
			ternary_77507 = qstr::dwlance.id ();
			// head ? "the head" : "the shaft, a poke", b.mh_c_f, b.mh_speed, xdmg));
		}
		if (head != 0.0f)
		{
			ternary_77508 = qstr::the_head.id ();
		}
		else
		{
			ternary_77508 = qstr::the_shaft_a_poke.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::s_a_thrust_s_2f_of, ternary_77507, ternary_77508, E (b)->mh_c_f, E (b)->mh_speed, xdmg));
	}
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 13)) { return; }
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 13.0f);
	if (!QI (t0))
	{
		return;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// if(T_Damage_VRMelee(trace_ent, self, self, xdmg)) { VR_HitBloodSplash(victim, org, xdmg); }
		t0 = qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f;
		if (QI (t0))
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Melee_HitSoundOn(victim, "fisthit.wav", !shaft), 1.0, ATTN_NORM);
			t8 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, float (!shaft)).id ();
			qc::VR_SoundVaried (G->self, t8, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
			// if(shaft)
			if (shaft != 0.0f)
			{
				// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), victim); // (a gun's butt's, a club's: of what it struck)
				qc::VR_Blunt_HitLayer (G->self,
				                       (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
				                           (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
				                       Ent (victim));
			}
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		}
		// return;
		return;
	}
	// VR_Melee_WallMark(xHand, xdmg, shaft); // its head's chop, its shaft's round dent (vr_decal_melee)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, shaft);
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// VR_SoundVaried(self, VRGetHandChannel(xHand), "player/axhit2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (G->self,
		                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		                    qstr::player_axhit2_wav,
		                    1.0f,
		                    G->TRUE_);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
	}
	// BroadcastGunshotEffect(org);
	qc::BroadcastGunshotEffect (org);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SpearHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SpearHeld (game::self (), F (OFS_PARM0));
}
void VR_PoleWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PoleWeapon (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_PoleHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PoleHeld (game::self (), F (OFS_PARM0));
}
void VR_PoleHeadFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PoleHeadFrom (game::self (), F (OFS_PARM0));
}
void VR_PoleMelee ()
{
	float* const qg = qcvm->globals;
	qc::VR_PoleMelee (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
