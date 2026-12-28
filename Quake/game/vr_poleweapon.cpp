// vr_poleweapon.cpp -- the game code of QuakeC's vr_poleweapon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

namespace
{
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
	float t4 = ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == WID_SWORD;
	if (QI (t4))
	{
		float t90 = qc::VR_ADMelee_Kind (
		    (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand)));
		t9 = t90 == qk::VR_SWORDKIND_SPEAR;
	}
	return t4 && t9;
}

// vr_poleweapon.qc:19
float VR_PoleWeapon (float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PoleWeapon);
	return float (bi::weaponvalue (Str (QI (qc::WeaponIdToModel (xWid, xFlags).bits ())), qstr::anygrip_mode) == 3.0f);
}

// vr_poleweapon.qc:25
float VR_PoleHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PoleHeld);
	float t0 = qc::VR_SpearHeld (self, xHand);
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
	if (qc::VR_SpearHeld (self, xHand) != 0.0f)
	{
		// float from = weaponvalue(WeaponIdToModel(WID_SWORD, VRGetEntWeaponFlags(self, xHand)), "bl_from");
		float from = bi::weaponvalue (Str (QI (qc::WeaponIdToModel (13.0f,
		                                                            (self->weaponflags * (xHand != qk::cVR_OffHand)) +
		                                                                (self->weaponflags2 * (xHand == qk::cVR_OffHand)))
		                                           .bits ())),
		                              qstr::bl_from);
		if (from > 0.0f)
		{
			return from;
		}
	}
	return qbi::cvar_hget (G->cvarh_vr_dw_lance_head);
}

// vr_poleweapon.qc:55
void VR_PoleMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PoleMelee);
	int b = qc::VR_Blow (game::self (), xHand).ofs ();
	float shaft = E (b)->mh_kind == qk::VR_MKIND_POMMEL;
	float xdmg = qc::VRMeleeDmg (game::self (),
	                             xHand,
	                             qbi::cvar_hget (shaft != 0.0f ? G->cvarh_vr_dmg_gun_bash : G->cvarh_vr_dmg_axe));
	if (shaft != 0.0f)
	{
		int ternary_77504 = qc::VR_SpearHeld (game::self (), xHand) != 0.0f ? qstr::spear.id () : qstr::dwlance.id ();
		bi::dprint (
		    bi::sprintf (qstr::s_s_a_blunt_blow_2f, ternary_77504, E (b)->mh_part.bits (), E (b)->mh_c_f, E (b)->mh_speed, xdmg));
	}
	if (E (b)->mh_kind == qk::VR_MKIND_STAB)
	{
		float t0 = E (b)->mh_c_f;
		float head = t0 >= qc::VR_PoleHeadFrom (game::self (), xHand);
		xdmg = xdmg *
		       (head != 0.0f ? qbi::cvar_hget (G->cvarh_vr_dw_lance_thrust) : qbi::cvar_hget (G->cvarh_vr_dw_lance_poke));
		int ternary_77507 = qc::VR_SpearHeld (game::self (), xHand) != 0.0f ? qstr::spear.id () : qstr::dwlance.id ();
		bi::dprint (bi::sprintf (qstr::s_a_thrust_s_2f_of,
		                         ternary_77507,
		                         head != 0.0f ? qstr::the_head.id () : qstr::the_shaft_a_poke.id (),
		                         E (b)->mh_c_f,
		                         E (b)->mh_speed,
		                         xdmg));
	}
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 13.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		if (qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRMeleeHapticByHand (game::self (), xHand);
			float t8 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
			int t90 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, float (!shaft)).id ();
			qc::VR_SoundVaried (G->self, t8, Str (t90), 1.0f, qk::ATTN_NORM);
			if (shaft != 0.0f)
			{
				// (a gun's butt's, a club's: of what it struck)
				qc::VR_Blunt_HitLayer (G->self,
				                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) +
				                           (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
				                       Ent (victim));
			}
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		return;
	}
	// its head's chop, its shaft's round dent (vr_decal_melee)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, shaft);
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		qc::VR_SoundVaried (G->self,
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    qstr::player_axhit2_wav,
		                    1.0f,
		                    qk::ATTN_NORM);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
	qc::BroadcastGunshotEffect (org);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
