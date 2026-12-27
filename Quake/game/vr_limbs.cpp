// vr_limbs.cpp -- the game code of QuakeC's vr_limbs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
constexpr int vr_limb_wn = 14914;
constexpr int vr_limb_corpse_dmg = 14884;
constexpr int vr_limb_bdmg = 14860;
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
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
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_bolt_at_a_limb {57865}; // "a bolt at a limb"
constexpr game::StrImm a_laser_bolt {57727}; // "a laser bolt"
constexpr game::StrImm a_projectile {57869}; // "a projectile"
constexpr game::StrImm a_slash_at_a_corpse_s {57856}; // "a slash at a corpse's limb"
constexpr game::StrImm at_a_limb {57871}; // " at a limb"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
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

// vr_limbs.qc:37
void ArrayGet_vr_limb_wn (float __indexg)
{
	QCPP_ENTERF (24876);
	// .float vr_limb_wn[VR_LIMB_JOINTS];   // its pellets on each piece not yet worn in (0 the head, else the joint; VR_Limb_CorpseWear)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_limb_wn);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_limb_wn + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_limb_wn + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::vr_limb_wn + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_limb_wn + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::vr_limb_wn + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::vr_limb_wn + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::vr_limb_wn + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::vr_limb_wn + 23);
	return;
}

// vr_limbs.qc:32
void ArrayGet_vr_limb_corpse_dmg (float __indexg)
{
	QCPP_ENTERF (24877);
	// .float vr_limb_corpse_dmg[VR_LIMB_JOINTS]; // a corpse's damage worn into each piece, any weapon's (VR_Limb_CorpseWear: 0 the head, else the joint)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_limb_corpse_dmg);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_limb_corpse_dmg + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_limb_corpse_dmg + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::vr_limb_corpse_dmg + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_limb_corpse_dmg + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::vr_limb_corpse_dmg + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::vr_limb_corpse_dmg + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::vr_limb_corpse_dmg + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::vr_limb_corpse_dmg + 23);
	return;
}

// vr_limbs.qc:31
void ArrayGet_vr_limb_bdmg (float __indexg)
{
	QCPP_ENTERF (24878);
	// .float vr_limb_bdmg[VR_LIMB_JOINTS]; // the blast's damage at each limb (by its joint)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_limb_bdmg);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_limb_bdmg + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_limb_bdmg + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::vr_limb_bdmg + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_limb_bdmg + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::vr_limb_bdmg + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::vr_limb_bdmg + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::vr_limb_bdmg + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::vr_limb_bdmg + 23);
	return;
}


// vr_limbs.qc:43
float VR_Limb_Bit (float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Bit);
	// return 1 << xBone;
	return qbi::floor (bi::pow (2.0f, xBone));
}

// vr_limbs.qc:49
float VR_Limb_IsZombie (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_IsZombie);
	int t1 = I (82770); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "monster_zombie" || e.classname == "monster_mummy" || (e.vr_ad_mon & VR_ADM_ZOMBIE); // (AD support)
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_zombie));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_mummy));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI ((float)((int)E (e)->vr_ad_mon & (int)G->FL_CLIENT_));
	}
	return QF (t0) || QF (t1);
}

// vr_limbs.qc:55
float VR_Limb_Allowed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Allowed);
	float t0, t1;
	// if(!cvar_hget(cvarh_vr_limbs) || e.vr_gib || !(e.flags & FL_MONSTER))
	t0 = !qbi::cvar_hget (G->cvarh_vr_limbs);
	t1 = E (e)->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if((e.classname == "monster_knight" || e.classname == "monster_hell_knight") && (e.spawnflags & 2))
	t0 = QCPP_SEQ (E (e)->classname, qstr::monster_knight);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::monster_hell_knight);
	}
	if ((t0 || t1) && (float)((int)E (e)->spawnflags & (int)2.0f))
	{
		// return FALSE; // (a statue: stone)
		return 0.0f;
	}
	// if(VR_Limb_IsZombie(e) && !cvar_hget(cvarh_vr_limbs_zombies))
	t0 = qc::VR_Limb_IsZombie (e);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_limbs_zombies);
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return ragdolllimbs(e, 0) != 0;
	t0 = bi::ragdolllimbs (e, 0.0f) != 0.0f;
	return t0;
}

// vr_limbs.qc:75
float VR_Limb_WearAllowed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearAllowed);
	float t0, t1;
	// if(VR_Limb_Allowed(e))
	t0 = qc::VR_Limb_Allowed (e) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return cvar_hget(cvarh_vr_limbs) && !e.vr_gib && (e.flags & FL_MONSTER) && isragdoll(e) && !e.vr_headless &&
	t0 = qbi::cvar_hget (G->cvarh_vr_limbs);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !E (e)->vr_gib;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		bi::isragdoll (e);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = !E (e)->vr_headless;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (ragdolllimbs(e, 2) != 0) && (ragdolllimbs(e, 3) >= 0);
		t1 = bi::ragdolllimbs (e, 2.0f) != 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = bi::ragdolllimbs (e, 3.0f) >= 0.0f;
	}
	return t0 && t1;
}

// vr_limbs.qc:86
float VR_Limb_At (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_At);
	float b;
	// float b = ragdolllimb(e, xAt);
	b = bi::ragdolllimb (e, xAt);
	// if(b < 0 || b == ragdolllimbs(e, 3))
	if (b < 0.0f || b == bi::ragdolllimbs (e, 3.0f))
	{
		// return -1;
		return -1.0f;
	}
	// return b;
	return b;
}

// vr_limbs.qc:97
float VR_Limb_Arm (Ent targ, Ent attacker, glm::vec3 xAt, glm::vec3 xVel, float xHow, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Arm);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	bool t0;
	// if(xBone < 0 || !VR_Limb_Allowed(targ) || !VR_Decap_HowOn(xHow) ||
	t0 = xBone < 0.0f;
	if (!t0)
	{
		t1 = !qc::VR_Limb_Allowed (targ);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = !qc::VR_Decap_HowOn (xHow);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// (targ.health <= 0 && (!VR_Decap_IsPop(xHow) || !cvar_hget(cvarh_vr_limbs_corpses))))
		t1 = E (targ)->health <= 0.0f && (!qc::VR_Decap_IsPop (xHow) || !qbi::cvar_hget (G->cvarh_vr_limbs_corpses));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_ent = targ;
	G->vr_decap_ent = targ;
	// vr_decap_by = attacker;
	G->vr_decap_by = attacker;
	// vr_decap_time = time;
	G->vr_decap_time = G->time;
	// vr_decap_vel = xVel;
	G->vr_decap_vel = xVel;
	// vr_decap_at = xAt;
	G->vr_decap_at = xAt;
	// vr_decap_how = xHow;
	G->vr_decap_how = xHow;
	// vr_decap_chance = 1;
	G->vr_decap_chance = 1.0f;
	// vr_decap_limb = xBone;
	G->vr_decap_limb = xBone;
	// vr_decap_why = "";
	G->vr_decap_why = qstr::empty;
	// return TRUE;
	return G->TRUE_;
}

// vr_limbs.qc:118
Ent VR_Limb_Throw (Ent c, Str m, float xBone, glm::vec3 xAt, glm::vec3 xAng, glm::vec3 xVel, glm::vec3 xSpin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Throw);
	int h;
	// VR_Limb_MakeRoom();
	qc::VR_Limb_MakeRoom ();
	// precache_model(m); // (made as it loads: the engine's vr_limbmodel.cpp; precached late, as the dummy's enemies)
	bi::precache_model (m);
	// entity h = spawn();
	h = bi::spawn ().ofs ();
	// h.classname = "vr_limb";
	Ent (h).set (&qfields::classname, qstr::vr_limb);
	// setmodel(h, m);
	bi::setmodel (Ent (h), m);
	// h.frame = 0;
	Ent (h).set (&qfields::frame, 0.0f);
	// h.skin = c.skin;
	Ent (h).set (&qfields::skin, E (c)->skin);
	// h.model_scale = c.model_scale;
	Ent (h).set (&qfields::model_scale, E (c)->model_scale);
	// setorigin(h, xAt);
	bi::setorigin (Ent (h), xAt);
	// h.angles = xAng;
	Ent (h).set (&qfields::angles, xAng);
	// h.movetype = MOVETYPE_BOUNCE;
	Ent (h).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// h.takedamage = DAMAGE_NO;
	Ent (h).set (&qfields::takedamage, 0.0f);
	// h.solid = SOLID_NOT;
	Ent (h).set (&qfields::solid, 0.0f);
	// h.velocity = xVel;
	Ent (h).set (&qfields::velocity, xVel);
	// h.avelocity = '0 0 0';
	Ent (h).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.flags = 0;
	Ent (h).set (&qfields::flags, 0.0f);
	// h.think = SUB_Remove;
	Ent (h).set (&qfields::think, G->SUB_Remove);
	// h.nextthink = time + 10;
	Ent (h).set (&qfields::nextthink, G->time + 10.0f);
	// h.vr_limb_bone = xBone;
	Ent (h).set (&qfields::vr_limb_bone, xBone);
	// VR_MakeGibGrabbable(h);
	qc::VR_MakeGibGrabbable (Ent (h));
	// VR_Gib_MakeDestroyable(h, 1.2);
	qc::VR_Gib_MakeDestroyable (Ent (h), 1.20000005f);
	// VR_SmallGib_CarryMults(c, h); // (vr_smallgibs.qc) it carries its enemy's gib counts: bursting it later
	qc::VR_SmallGib_CarryMults (c, Ent (h));
	// VR_Gore_WatchFling(h); // (it may stick to a ceiling or a wall)
	qc::VR_Gore_WatchFling (Ent (h));
	// h.vr_rigid = 1;
	Ent (h).set (&qfields::vr_rigid, 1.0f);
	// h.vr_spin = xSpin;
	Ent (h).set (&qfields::vr_spin, xSpin);
	// VR_Limb_SetMass(h, c, xBone);
	qc::VR_Limb_SetMass (Ent (h), c, xBone);
	// h.vr_limb_end = limbpiece(c, xBone, 1); // (its cut end, model space: the tests' look at its cap)
	qvr::box3d::limbMade (PROG_TO_EDICT (h), PROG_TO_EDICT (c.ofs ()), (int)xBone); // (limbsys: bent as it was on the body)
	Ent (h).set (&qfields::vr_limb_end, bi::limbpiece (c, xBone, 1.0f));
	// VR_Limb_EndFountain(h, c, xBone, FALSE);
	qc::VR_Limb_EndFountain (Ent (h), c, xBone, G->cVR_OffHand);
	// particle2(xAt, xVel * 0.3, QVR_PARTICLE_PRESET_BLOOD, 20);
	bi::particle2 (xAt, xVel * 0.300000012f, G->TRUE_, 20.0f);
	// vr_limb_last = h;
	G->vr_limb_last = Ent (h);
	// return h;
	return Ent (h);
}

// vr_limbs.qc:158
void VR_Limb_SetMass (Ent h, Ent c, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_SetMass);
	float scale;
	glm::vec3 piece;
	// float scale = max(0.05, cvar_hget(cvarh_vr_limbs_mass_scale));
	scale = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_limbs_mass_scale));
	// vector piece = limbpiece(c, xBone, 0);
	piece = bi::limbpiece (c, xBone, 0.0f);
	// if(piece_x > 0)
	if (piece.x > 0.0f)
	{
		// h.vr_prop_mass = max(0.05, piece_x * scale);
		h.set (&qfields::vr_prop_mass, qbi::max_ (0.0500000007f, piece.x * scale));
	}
	// };
}

// vr_limbs.qc:170
void VR_Limb_EndFountainThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_EndFountainThink);
	float age, s, n, t3;
	int t4 = I (82770); // (read before written on a path: the VM's slot)
	int h;
	glm::vec3 off, out, jitter, v0, v1;
	// entity h = self.owner;
	h = self->owner.ofs ();
	// float age = time - self.ltime;
	age = G->time - self->ltime;
	// if(age > self.wait || h.model == "" || h.model != self.netname || h.vr_gib_made != self.vr_limb_born)
	t3 = age > qbi::max_ (self->wait, self->delay);
	if (!QI (t3))
	{
		t4 = QI (QCPP_SEQ (E (h)->model, qstr::empty));
	}
	t3 = t3 || QF (t4);
	if (!QI (t3))
	{
		t4 = QI (QCPP_SNE (E (h)->model, self->netname));
	}
	t3 = t3 || QF (t4);
	if (!QI (t3))
	{
		t4 = QI (E (h)->vr_gib_made != self->vr_limb_born);
	}
	if (t3 || QF (t4))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.nextthink = time + VR_DECAP_SPURT_TICK;
	self.set (&qfields::nextthink, G->time + G->VR_MELEE_FREE_GRIP_);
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
	// vector off = modelpoint(h, h.angles, self.vr_limb_end);
	off = bi::modelpoint (Ent (h), E (h)->angles, qvr::box3d::limbEnd (PROG_TO_EDICT (h), self->vr_limb_end));
	// vector out = normalize(off);
	out = qbi::normalize (off);
	// (stumppulse: as the stump it came off beats: vr_stumppulse.h)
	s = stumppulse::at (age, self->wait, G->VR_DECAP_BEAT_).strength;
	// jitter_x = crandom() * 10;
	jitter.x = qc::crandom () * 10.0f;
	// jitter_y = crandom() * 10;
	jitter.y = qc::crandom () * 10.0f;
	// jitter_z = crandom() * 6;
	jitter.z = qc::crandom () * 6.0f;
	// float n = 1 + ceil(4 * s);
	n = 1.0f + qbi::ceil (4.0f * s);
	// particle2(h.origin + off + out * 0.5, out * (3 + 5 * s) + jitter * 0.03 + h.velocity * (1 / 18), QVR_PARTICLE_PRESET_BLOODTRAIL, n);
	v0 = (E (h)->origin + off) + (out * 0.5f);
	v1 = (out * (3.0f + (5.0f * s))) + (jitter * 0.0299999993f);
	bi::particle2 (v0, v1 + (E (h)->velocity * 0.055555556f), G->IID_HORN_OF_CONJURING_, n);
	// vr_limb_endspurts = vr_limb_endspurts + n;
	G->vr_limb_endspurts = G->vr_limb_endspurts + n;
	// };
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
	float len, k2, t, t9, t10;
	int f;
	glm::vec3 end, neck, ax, ay, az, lo, hi, half, d, v0;
	// float len = cvar_hget(cvarh_vr_limbs_end_fountain);
	len = qbi::cvar_hget (G->cvarh_vr_limbs_end_fountain);
	// vector end = limbpiece(c, xBone, 1);
	end = bi::limbpiece (c, xBone, 1.0f);
	// if(len <= 0 || end == '0 0 0' || h.model == "")
	t10 = qveq (end, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (((len <= 0.0f) || t10) || QCPP_SEQ (E (h)->model, qstr::empty))
	{
		// return;
		return;
	}
	// vector neck = ragdollcut(c, 4, xBone) - h.origin;
	bi::ragdollcut (c, 4.0f, xBone);
	neck = QV (OFS_RETURN) - E (h)->origin;
	// if(xHead && vlen(neck) < 32)
	t9 = xHead != 0.0f;
	if (QI (t9))
	{
		t9 = qbi::vlen (neck) < 32.0f;
	}
	if (xHead && t9)
	{
		// vector ax = modelpoint(h, h.angles, '1 0 0');
		ax = bi::modelpoint (h, E (h)->angles, glm::vec3 (1.0f, 0.0f, 0.0f));
		// vector ay = modelpoint(h, h.angles, '0 1 0');
		ay = bi::modelpoint (h, E (h)->angles, glm::vec3 (0.0f, 1.0f, 0.0f));
		// vector az = modelpoint(h, h.angles, '0 0 1');
		az = bi::modelpoint (h, E (h)->angles, glm::vec3 (0.0f, 0.0f, 1.0f));
		// float k2 = max(0.0001, ax * ax);
		k2 = qbi::max_ (9.99999975e-05f, qdot (ax, ax));
		// end_x = (neck * ax) / k2;
		end.x = qdot (neck, ax) / k2;
		// end_y = (neck * ay) / k2;
		end.y = qdot (neck, ay) / k2;
		// end_z = (neck * az) / k2;
		end.z = qdot (neck, az) / k2;
		// else if(xHead)
	}
	else if (xHead != 0.0f)
	{
		// vector lo = modelbounds(h, 0);
		lo = bi::modelbounds (h, 0.0f);
		// vector hi = modelbounds(h, 1);
		hi = bi::modelbounds (h, 1.0f);
		// vector half = (hi - lo) * 0.5;
		half = (hi - lo) * 0.5f;
		// vector d = normalize(end);
		d = qbi::normalize (end);
		// float t = 1000;
		t = 1000.0f;
		// if(fabs(d_x) > 0.001) { t = min(t, half_x / fabs(d_x)); }
		t9 = qbi::fabs (d.x) > 0.00100000005f;
		if (QI (t9))
		{
			t9 = half.x / qbi::fabs (d.x);
			t = qbi::min_ (t, t9);
		}
		// if(fabs(d_y) > 0.001) { t = min(t, half_y / fabs(d_y)); }
		t9 = qbi::fabs (d.y) > 0.00100000005f;
		if (QI (t9))
		{
			t9 = half.y / qbi::fabs (d.y);
			t = qbi::min_ (t, t9);
		}
		// if(fabs(d_z) > 0.001) { t = min(t, half_z / fabs(d_z)); }
		t9 = qbi::fabs (d.z) > 0.00100000005f;
		if (QI (t9))
		{
			t9 = half.z / qbi::fabs (d.z);
			t = qbi::min_ (t, t9);
		}
		// end = (lo + hi) * 0.5 + d * t;
		end = ((lo + hi) * 0.5f) + (d * t);
	}
	limbEndsMakeRoom ();
	// entity f = spawn();
	f = bi::spawn ().ofs ();
	// f.classname = "vr_limb_fountain";
	Ent (f).set (&qfields::classname, qstr::vr_limb_fountain);
	// f.owner = h;
	Ent (f).set (&qfields::owner, h);
	// f.enemy = c;
	Ent (f).set (&qfields::enemy, c);
	// f.vr_limb_bone = xBone;
	Ent (f).set (&qfields::vr_limb_bone, xBone);
	// f.netname = h.model;
	Ent (f).set (&qfields::netname, E (h)->model);
	// f.vr_limb_born = h.vr_gib_made;
	Ent (f).set (&qfields::vr_limb_born, E (h)->vr_gib_made);
	// f.vr_limb_end = end;
	Ent (f).set (&qfields::vr_limb_end, end);
	// f.ltime = time;
	Ent (f).set (&qfields::ltime, G->time);
	// f.wait = len;
	Ent (f).set (&qfields::wait, len);
	// (nothing pours out of a clean training dummy's or a statue's)
	Ent (f).set (&qfields::delay,
	             qc::VR_Dummy_Clean (c) != 0.0f || qc::VR_Hit_Statue (c) != 0.0f ? 0.0f : qvr::vr_limbs_end_stream_time.value);
	// f.think = VR_Limb_EndFountainThink;
	Ent (f).set (&qfields::think, G->VR_Limb_EndFountainThink);
	// f.nextthink = time;
	Ent (f).set (&qfields::nextthink, G->time);
	// f.dest = h.origin + modelpoint(h, h.angles, end);
	v0 = E (h)->origin;
	v0 = v0 + bi::modelpoint (h, E (h)->angles, end);
	Ent (f).set (&qfields::dest, v0);
	// f.dmg = vlen(f.dest - ragdollcut(c, 4, xBone));
	v0 = E (f)->dest;
	Ent (f).set (&qfields::dmg, qbi::vlen (v0 - bi::ragdollcut (c, 4.0f, xBone)));
	// };
}

// vr_limbs.qc:250
void VR_Limb_MakeRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_MakeRoom);
	float t2 = F (82801); // (read before written on a path: the VM's slot)
	float most, n, first;
	int t1 = I (82770); // (read before written on a path: the VM's slot)
	int e, oldest, t0;
	// float most = max(1, cvar_hget(cvarh_vr_limbs_max));
	most = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_limbs_max));
	// float n = 0;
	n = 0.0f;
	// entity oldest = world;
	oldest = G->world.ofs ();
	// for(e = find(world, classname, "vr_limb"); e; e = find(e, classname, "vr_limb"))
	e = bi::find (G->world, fld::classname, qstr::vr_limb).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n++;
		n = n + 1.0f;
		// if(e.carry_player == world && e.vr_skewer_p == world && (oldest == world || e.vr_gib_made < oldest.vr_gib_made))
		t0 = QI (E (e)->carry_player == G->world);
		if (t0)
		{
			t1 = QI (E (e)->vr_skewer_p == G->world);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (oldest == G->world.ofs ());
			if (!t1)
			{
				t2 = E (e)->vr_gib_made < E (oldest)->vr_gib_made;
			}
			t1 = QI (QF (t1) || t2);
		}
		if (QF (t0) && QF (t1))
		{
			// oldest = e;
			oldest = e;
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::vr_limb).ofs ();
	}
	// float first = TRUE;
	first = G->TRUE_;
	// while(n >= most)
	for (;;)
	{
		frame.loop ();
		if (!(n >= most))
			break;
		// if(!first)
		if (!QI (first))
		{
			// oldest = world;
			oldest = G->world.ofs ();
			// for(e = find(world, classname, "vr_limb"); e; e = find(e, classname, "vr_limb"))
			e = bi::find (G->world, fld::classname, qstr::vr_limb).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// if(e.carry_player == world && e.vr_skewer_p == world && (oldest == world || e.vr_gib_made < oldest.vr_gib_made))
				t0 = QI (E (e)->carry_player == G->world);
				if (t0)
				{
					t1 = QI (E (e)->vr_skewer_p == G->world);
				}
				t0 = QI (QF (t0) && QF (t1));
				if (t0)
				{
					t1 = QI (oldest == G->world.ofs ());
					if (!t1)
					{
						t2 = E (e)->vr_gib_made < E (oldest)->vr_gib_made;
					}
					t1 = QI (QF (t1) || t2);
				}
				if (QF (t0) && QF (t1))
				{
					// oldest = e;
					oldest = e;
				}
				// }
				e = bi::find (Ent (e), fld::classname, qstr::vr_limb).ofs ();
			}
		}
		// first = FALSE;
		first = G->cVR_OffHand;
		// if(oldest == world)
		if (oldest == G->world.ofs ())
		{
			// return;
			return;
		}
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("limbs: the oldest limb removed (the most is %g)\n", most));
		t0 = QI (qbi::cvar_hget (G->cvarh_developer) != 0.0f);
		if (t0)
		{
			bi::dprint (bi::sprintf (qstr::limbs_the_oldest_limb_removed_the, most));
		}
		// oldest.classname = "vr_limb_gone";
		Ent (oldest).set (&qfields::classname, qstr::vr_limb_gone);
		// oldest.nextthink2 = 0;
		Ent (oldest).set (&qfields::nextthink2, 0.0f);
		// remove(oldest);
		bi::remove (Ent (oldest));
		// n--;
		n = n + -1.0f;
	}
	// }
	// };
}

// vr_limbs.qc:295
void VR_Limb_Stump (Ent e, float xBone, glm::vec3 xVel, float xPop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Stump);
	float i, len, t9;
	int f;
	glm::vec3 at, out, side, ternary, side2, v, v0, v1;
	// vector at = ragdollcut(e, 4, xBone);
	at = bi::ragdollcut (e, 4.0f, xBone);
	// vector out = ragdollcut(e, 5, xBone);
	out = bi::ragdollcut (e, 5.0f, xBone);
	// side_x = out_y;
	side.x = out.y;
	// side_y = -out_x;
	side.y = 0.0f - out.x;
	// side_z = 0;
	side.z = 0.0f;
	// side = (vlen(side) > 0.1) ? normalize(side) : '1 0 0';
	t9 = qbi::vlen (side) > 0.100000001f;
	if (QI (t9))
	{
		v0 = qbi::normalize (side);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	side = ternary;
	// side2_x = out_y * side_z - out_z * side_y;
	side2.x = (out.y * side.z) - (out.z * side.y);
	// side2_y = out_z * side_x - out_x * side_z;
	side2.y = (out.z * side.x) - (out.x * side.z);
	// side2_z = out_x * side_y - out_y * side_x;
	side2.z = (out.x * side.y) - (out.y * side.x);
	// woundevent(e, at + out * 3, out * -1, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, at + (out * 3.0f), out * -1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 50.0f, 0.0f);
	// woundevent(e, at + side * 3, side * -1, QVR_WOUND_MELEE, 40, 0);
	bi::woundevent (e, at + (side * 3.0f), side * -1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 40.0f, 0.0f);
	// woundevent(e, at - side * 3, side, QVR_WOUND_MELEE, 40, 0);
	bi::woundevent (e, at - (side * 3.0f), side, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 40.0f, 0.0f);
	// woundevent(e, at + side2 * 3, side2 * -1, QVR_WOUND_MELEE, 40, 0);
	bi::woundevent (e, at + (side2 * 3.0f), side2 * -1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 40.0f, 0.0f);
	// woundevent(e, at - side2 * 3, side2, QVR_WOUND_MELEE, 40, 0);
	bi::woundevent (e, at - (side2 * 3.0f), side2, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 40.0f, 0.0f);
	// if(!xPop)
	if (!QI (xPop))
	{
		// VR_SoundVaried(e, CHAN_AUTO, VR_Gib_SquishSound(FALSE), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_Gib_SquishSound (G->cVR_OffHand).id ();
		qc::VR_SoundVaried (e, G->cVR_OffHand, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// VR_BloodMist(at, xVel, 0.5);
		qc::VR_BloodMist (at, xVel, 0.5f);
		// VR_Gore_Burst(at, out, 0.4);
		qc::VR_Gore_Burst (at, out, 0.400000006f);
		// if(cvar_hget(cvarh_vr_smallgibs))
		t9 = qbi::cvar_hget (G->cvarh_vr_smallgibs) != 0.0f;
		if (QI (t9))
		{
			// for(float i = 0; i < 2; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 2.0f))
					break;
				// vector v = out * (50 + random() * 50) + normalize(xVel) * 40 + side * (crandom() * 40) + '0 0 40';
				t9 = qbi::random () * 50.0f;
				v0 = out * (50.0f + t9);
				v1 = qbi::normalize (xVel) * 40.0f;
				v0 = v0 + v1;
				t9 = qc::crandom () * 40.0f;
				v = (v0 + (side * t9)) + glm::vec3 (0.0f, 0.0f, 40.0f);
				// VR_SmallGib_Tag(VR_SmallGib_Spawn(at + out * 2, v, e), QVR_SGIB_SIT_MELEE);
				F (OFS_PARM0) = qc::VR_SmallGib_Spawn (at + (out * 2.0f), v, e).bits ();
				F (OFS_PARM1) = G->TRUE_;
				QCPP_CALL (233130, 2, qct::VR_SmallGib_Tag);
				// }
				i = i + 1.0f;
			}
		}
		// float len = cvar_hget(cvarh_vr_decap_fountain);
	}
	len = qbi::cvar_hget (G->cvarh_vr_decap_fountain);
	// if(len > 0)
	if (len > 0.0f)
	{
		// entity f = spawn();
		f = bi::spawn ().ofs ();
		// f.classname = "vr_decap_fountain";
		Ent (f).set (&qfields::classname, qstr::vr_decap_fountain);
		// f.owner = e;
		Ent (f).set (&qfields::owner, e);
		// f.ltime = time;
		Ent (f).set (&qfields::ltime, G->time);
		// f.wait = len * 0.8;
		Ent (f).set (&qfields::wait, len * 0.800000012f);
		// f.cnt = e.modelindex;
		Ent (f).set (&qfields::cnt, E (e)->modelindex);
		// f.vr_limb_bone = xBone;
		Ent (f).set (&qfields::vr_limb_bone, xBone);
		// f.think = VR_Decap_FountainThink;
		Ent (f).set (&qfields::think, G->VR_Decap_FountainThink);
		// f.nextthink = time;
		Ent (f).set (&qfields::nextthink, G->time);
	}
	// };
}

// vr_limbs.qc:344
void VR_Limb_PopEffects (Ent e, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_PopEffects);
	// VR_BloodMist(xAt, xVel, VR_LIMB_POP_SIZE);
	qc::VR_BloodMist (xAt, xVel, G->TRUE_);
	// VR_Gore_Burst(xAt, xVel, VR_LIMB_POP_SIZE);
	qc::VR_Gore_Burst (xAt, xVel, G->TRUE_);
	// VR_SmallGib_Burst(xAt, xVel, VR_LIMB_POP_SIZE, e);
	qc::VR_SmallGib_Burst (xAt, xVel, G->TRUE_, e);
	// VR_SoundVaried(e, CHAN_AUTO, VR_Gib_SquishSound(FALSE), 1, ATTN_NORM);
	I (OFS_RETURN) = qc::VR_Gib_SquishSound (G->cVR_OffHand).id ();
	qc::VR_SoundVaried (e, G->cVR_OffHand, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// vr_limb_pops++;
	G->vr_limb_pops = G->vr_limb_pops + 1.0f;
	// };
}

// vr_limbs.qc:356
float VR_Limb_Cut (Ent e, Ent by, glm::vec3 xVel, float xHow, float xBone, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Cut);
	float t1 = F (77522); // (read before written on a path: the VM's slot)
	float oldSolid, pop, cutBefore, settle, ternary, cutNow, t0;
	int m, piece;
	glm::vec3 mid, ternary_77515, v0, v1;
	// float oldSolid = e.solid;
	oldSolid = E (e)->solid;
	// if(e.solid != SOLID_NOT && e.solid != SOLID_NOT_BUT_TOUCHABLE)
	t0 = E (e)->solid != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = E (e)->solid != G->AID_LAVA_NAILS_;
	}
	if (t0 && t1)
	{
		// e.solid = SOLID_NOT; // (a dead monster to the engine: its ragdoll)
		e.set (&qfields::solid, 0.0f);
	}
	// float pop = VR_Decap_IsPop(xHow);
	pop = qc::VR_Decap_IsPop (xHow);
	// float cutBefore = ragdolllimbs(e, 2); // (its bones cut off so far: what this cut takes, VR_ADGun_LimbCut)
	cutBefore = bi::ragdolllimbs (e, 2.0f);
	// float settle = xLive ? max(0, cvar_hget(cvarh_vr_limbs_body_speed)) : 1;
	if (xLive != 0.0f)
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_limbs_body_speed));
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	settle = ternary;
	// if(pop && !xLive)
	if (pop && (!xLive))
	{
		// settle = max(0, cvar_hget(cvarh_vr_decap_pop_body_speed)) * 0.5 + 0.5;
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_body_speed)) * 0.5f;
		settle = t0 + 0.5f;
	}
	// VR_AgArmor_CutPrepare(e, ragdolllimbs(e, 4, xBone)); // (the plates it carries: vr_agarmor.qc)
	qc::VR_AgArmor_CutPrepare (e, bi::ragdolllimbs (e, 4.0f, xBone));
	// VR_AxeStick_CutPrepare(e, ragdolllimbs(e, 4, xBone)); // (the blades stuck in it fall: vr_axestick.qc)
	qc::VR_AxeStick_CutPrepare (e, bi::ragdolllimbs (e, 4.0f, xBone));
	// if(!ragdollcutlimb(e, xBone, xVel, settle))
	t0 = bi::ragdollcutlimb (e, xBone, xVel, settle, by);
	if (!QI (t0))
	{
		// VR_AgArmor_CutDone(e, FALSE, xVel);
		qc::VR_AgArmor_CutDone (e, G->cVR_OffHand, xVel);
		// e.solid = oldSolid;
		e.set (&qfields::solid, oldSolid);
		// dprint(sprintf("limbs: no: %s's limb %g can't be cut (Ragdolls off? cut already?)\n", e.classname, xBone));
		bi::dprint (bi::sprintf (qstr::limbs_no_s_s_limb_g, E (e)->classname.bits (), xBone));
		// return FALSE;
		return 0.0f;
	}
	// vector mid = ragdollcut(e, 0);
	mid = bi::ragdollcut (e, 0.0f);
	// VR_AgArmor_CutDone(e, TRUE, pop ? xVel * 0.5 : ragdollcut(e, 2)); // (dislodged, flying off with the limb's way)
	if (pop != 0.0f)
	{
		ternary_77515 = xVel * 0.5f;
	}
	else
	{
		ternary_77515 = bi::ragdollcut (e, 2.0f);
	}
	qc::VR_AgArmor_CutDone (e, G->TRUE_, ternary_77515);
	// VR_AxeStick_CutDone(e);
	qc::VR_AxeStick_CutDone (e);
	// if(pop)
	if (pop != 0.0f)
	{
		// VR_Limb_PopEffects(e, mid, xVel);
		qc::VR_Limb_PopEffects (e, mid, xVel);
		// dprint(sprintf("limbs: %s's limb %g popped by %s (%s)\n", e.classname, xBone, by.classname, VR_Decap_HowName(xHow)));
		I (OFS_RETURN) = qc::VR_Decap_HowName (xHow).id ();
		bi::dprint (
		    bi::sprintf (qstr::limbs_s_s_limb_g_popped, E (e)->classname.bits (), xBone, E (by)->classname.bits (), F (OFS_RETURN)));
		// else
		// string m = limbmodel(e, xBone);
	}
	else
	{
		m = bi::limbmodel (e, xBone).id ();
		// if(m != "")
		if (QI (QCPP_SNE (m, qstr::empty)))
		{
			// entity piece = VR_Limb_Throw(e, m, xBone, mid, ragdollcut(e, 1), ragdollcut(e, 2), ragdollcut(e, 3));
			v0 = bi::ragdollcut (e, 1.0f);
			v1 = bi::ragdollcut (e, 2.0f);
			piece = qc::VR_Limb_Throw (e, Str (m), xBone, mid, v0, v1, bi::ragdollcut (e, 3.0f)).ofs ();
			// VR_Skewer_CutOn(piece, e, by, xHow, ragdollcut(e, 4, xBone)); // (on the blade that cut it: vr_skewer.qc)
			qc::VR_Skewer_CutOn (Ent (piece), e, by, xHow, bi::ragdollcut (e, 4.0f, xBone));
		}
		// vr_limb_cuts++;
		G->vr_limb_cuts = G->vr_limb_cuts + 1.0f;
		// VR_GoreSnd_Tear(e, ragdollcut(e, 4, xBone)); // (the rip and the bone's crack: vr_decap.qc)
		qc::VR_GoreSnd_Tear (e, bi::ragdollcut (e, 4.0f, xBone));
		// VR_Decap_HowName(xHow), vlen(xVel) / VRMetersToUnits(), m, vlen(ragdollcut(e, 2))));
		t0 = qc::VR_Decap_HowName (xHow).bits ();
		t1 = qbi::vlen (xVel);
		t1 = t1 / qc::VRMetersToUnits ();
		F (OFS_RETURN) = qbi::vlen (bi::ragdollcut (e, 2.0f));
		bi::dprint (bi::sprintf (qstr::limbs_s_s_limb_g_cut,
		                         E (e)->classname.bits (),
		                         xBone,
		                         E (by)->classname.bits (),
		                         t0,
		                         t1,
		                         m,
		                         F (OFS_RETURN)));
		// VR_Limb_Stump(e, xBone, xVel, pop);
	}
	qc::VR_Limb_Stump (e, xBone, xVel, pop);
	// float cutNow = ragdolllimbs(e, 2);
	cutNow = bi::ragdolllimbs (e, 2.0f);
	// VR_ADGun_LimbCut(e, cutNow - (cutNow & cutBefore)); // (AD support: Freddie's gun arm drops its super nailgun)
	qc::VR_ADGun_LimbCut (e, cutNow - (float)((int)cutNow & (int)cutBefore));
	// return TRUE;
	return G->TRUE_;
}

// vr_limbs.qc:408
void VR_Limb_Killed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Killed);
	float t0;
	// if(!VR_Decap_Roll(e) || !VR_Limb_Cut(e, vr_decap_by, vr_decap_vel, vr_decap_how, vr_decap_limb, TRUE))
	if (!qc::VR_Decap_Roll (e) ||
	    !qc::VR_Limb_Cut (e, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, G->TRUE_))
	{
		// return;
		return;
	}
	// if(e.health < -1)
	if (E (e)->health < -1.0f)
	{
		// e.health = -1;
		e.set (&qfields::health, -1.0f);
	}
	// if(VR_Limb_IsZombie(e))
	t0 = qc::VR_Limb_IsZombie (e) != 0.0f;
	if (QI (t0))
	{
		// e.th_die = VR_Decap_ZombieDie;
		e.set (&qfields::th_die, G->VR_Decap_ZombieDie);
	}
	// };
}

// vr_limbs.qc:429
float VR_Limb_Blow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Blow);
	float t2 = F (82801); // (read before written on a path: the VM's slot)
	float bone, zombieLight, bc, how, t0, t1;
	int b;
	glm::vec3 v3, v4, v6, v7;
	// if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || attacker != self || !(self.flags & FL_CLIENT) ||
	t0 = (G->hit_kind != G->TRUE_) || (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the foot too)
	t1 = attacker != self;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// targ.health <= 0 || !VR_Limb_Allowed(targ))
		t1 = E (targ)->health <= 0.0f;
	}
	if ((t0 || t1) || !qc::VR_Limb_Allowed (targ))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity b = VR_Blow(hit_hand);
	b = qc::VR_Blow (self, G->hit_hand).ofs ();
	// if(b.mh_kind == VR_MKIND_SLAP)
	if (E (b)->mh_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return FALSE; // a slap never takes a limb off (vr_melee_slap)
		return 0.0f;
	}
	// float bone = VR_Limb_At(targ, b.mh_c_pos);
	bone = qc::VR_Limb_At (targ, E (b)->mh_c_pos);
	// if(bone < 0)
	if (bone < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float zombieLight = VR_Limb_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN;
	t0 = qc::VR_Limb_IsZombie (targ);
	t1 = xDamage < G->IID_ROCKETS_;
	zombieLight = t0 && t1;
	// if(b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR || b.mh_thing == VR_MTHING_FIST || b.mh_thing == VR_MTHING_GUN ||
	t0 = E (b)->mh_kind == G->VR_ATT_DAGGER_;
	if (!QI (t0))
	{
		t1 = E (b)->mh_wid == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->cVR_OffHand;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// b.mh_thing == VR_MTHING_CROWBAR || b.mh_thing == VR_MTHING_CLUB)
		t1 = E (b)->mh_thing == G->AID_PLASMA_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->AID_LAVA_NAILS_;
	}
	if (t0 || t1)
	{
		// if(zombieLight || !VR_Limb_Arm(targ, attacker, b.mh_c_pos, VRGetHandVel(hit_hand) * VRMetersToUnits(), QVR_DECAP_BLUNT, bone))
		if (!(zombieLight != 0.0f))
		{
			v4 = qc::VR_BlowHandVel (self, G->hit_hand);
			v3 = v4 * qc::VRMetersToUnits ();
			t1 = !qc::VR_Limb_Arm (targ, attacker, E (b)->mh_c_pos, v3, G->AID_PLASMA_, bone);
		}
		if (zombieLight || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// float bc = VR_Decap_BluntClass(b, b.mh_thing);
		bc = qc::VR_Decap_BluntClass (Ent (b), E (b)->mh_thing);
		// vr_decap_chance = VR_Decap_BluntChance(bc, b.mh_speed, xDamage);
		G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, E (b)->mh_speed, xDamage);
		// vr_decap_why = sprintf("%s %.1f m/s %.0f damage at limb %g", VR_Decap_BluntName(bc), b.mh_speed, xDamage, bone);
		I (OFS_RETURN) = qc::VR_Decap_BluntName (bc).id ();
		G->vr_decap_why = game::Str (
		    bi::sprintf (qstr::s_1f_m_s_0f_damage, F (OFS_RETURN), E (b)->mh_speed, xDamage, bone).id ());
		// return TRUE;
		return G->TRUE_;
	}
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	t1 = E (b)->mh_thing != G->TRUE_;
	if (QI (t1))
	{
		t2 = E (b)->mh_thing != G->VR_ATT_DAGGER_;
	}
	if ((t1 && t2) && E (b)->mh_thing != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_quiet = TRUE;
	G->vr_decap_quiet = G->TRUE_;
	// float how = VR_Decap_Slash(hit_hand, b.mh_c_pos, TRUE);
	how = qc::VR_Decap_Slash (self, G->hit_hand, E (b)->mh_c_pos, G->TRUE_);
	// vr_decap_quiet = FALSE;
	G->vr_decap_quiet = G->cVR_OffHand;
	// if(how && VR_Limb_Arm(targ, attacker, b.mh_c_pos, vr_decap_slashvel, how, bone))
	if (how != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Limb_Arm (targ, attacker, E (b)->mh_c_pos, G->vr_decap_slashvel, how, bone);
	}
	if (how && F (OFS_RETURN))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!how)
	if (!QI (how))
	{
		// dprint(sprintf("limbs: no: %s at limb %g of %s\n", vr_decap_no, bone, targ.classname));
		bi::dprint (bi::sprintf (qstr::limbs_no_s_at_limb_g, G->vr_decap_no, bone, E (targ)->classname.bits ()));
	}
	// if(VR_Decap_QuadPops(attacker) && !zombieLight)
	t1 = qc::VR_Decap_QuadPops (attacker);
	if (t1 && (!zombieLight))
	{
		// return VR_Limb_Arm(targ, attacker, b.mh_c_pos, VRGetHandVel(hit_hand) * VRMetersToUnits(), QVR_DECAP_QUAD, bone);
		v6 = qc::VR_BlowHandVel (self, G->hit_hand);
		v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Limb_Arm (targ, attacker, E (b)->mh_c_pos, v7, G->QVR_HS_RIGHT_UPPER_HOLSTER_, bone);
	}
	// return FALSE;
	return 0.0f;
}

// vr_limbs.qc:483
float VR_Limb_CorpseBlow (Ent c, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_CorpseBlow);
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	float t8 = F (82832); // (read before written on a path: the VM's slot)
	float bone, thing, speed, dmg, ternary, bc, how, t0, t6;
	int b;
	glm::vec3 v6, v7;
	// if(!cvar_hget(cvarh_vr_limbs_corpses) || !VR_Limb_Allowed(c))
	t0 = !qbi::cvar_hget (G->cvarh_vr_limbs_corpses);
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (c);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float bone = VR_Limb_At(c, xAt);
	bone = qc::VR_Limb_At (c, xAt);
	// if(bone < 0)
	if (bone < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (game::self (), xHand).ofs ();
	// float thing = VR_Melee_Thing(self, xHand);
	thing = qc::VR_Melee_Thing (G->self, xHand);
	// vr_decap_limb = bone;
	G->vr_decap_limb = bone;
	// if((b.mh_thing == thing && (b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR)) || thing == VR_MTHING_FIST || thing == VR_MTHING_GUN ||
	t0 = E (b)->mh_thing == thing;
	if (QI (t0))
	{
		t1 = E (b)->mh_kind == G->VR_ATT_DAGGER_ || E (b)->mh_wid == 3.0f;
	}
	t0 = t0 && t1;
	t0 = t0 || (thing == G->cVR_OffHand);
	t0 = t0 || (thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// thing == VR_MTHING_CROWBAR || thing == VR_MTHING_CLUB)
	t0 = t0 || (thing == G->AID_PLASMA_);
	if (t0 || (thing == G->AID_LAVA_NAILS_))
	{
		// float speed = vlen(VRGetHandVel(xHand));
		speed = qbi::vlen ((E (G->self)->handvel * float (xHand != G->cVR_OffHand)) +
		                   (E (G->self)->offhandvel * float (xHand == G->cVR_OffHand)));
		// float dmg = VR_Gib_StrikeDamage(speed) * (VRIsHandWeaponless(self, xHand) ? 1 : 1.5);
		t1 = qc::VR_Gib_StrikeDamage (speed);
		if ((((E (G->self)->weapon * (xHand != G->cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) ==
		     0.0f) != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 1.5f;
		}
		dmg = t1 * ternary;
		// float bc = VR_Decap_BluntClass(b, thing);
		bc = qc::VR_Decap_BluntClass (Ent (b), thing);
		// vr_decap_by = self;
		G->vr_decap_by = G->self;
		// vr_decap_chance = VR_Decap_BluntChance(bc, speed, dmg);
		G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, speed, dmg);
		// vr_decap_how = QVR_DECAP_BLUNT;
		G->vr_decap_how = G->AID_PLASMA_;
		// vr_decap_why = sprintf("%s at a corpse's limb %.1f m/s %.0f damage", VR_Decap_BluntName(bc), speed, dmg);
		I (OFS_RETURN) = qc::VR_Decap_BluntName (bc).id ();
		G->vr_decap_why = game::Str (bi::sprintf (qstr::s_at_a_corpse_s_limb, F (OFS_RETURN), speed, dmg).id ());
		// if(!VR_Decap_Roll(c))
		t1 = qc::VR_Decap_Roll (c);
		if (!QI (t1))
		{
			// return FALSE;
			return 0.0f;
		}
		// return VR_Limb_Cut(c, self, VRGetHandVel(xHand) * VRMetersToUnits(), QVR_DECAP_BLUNT, bone, FALSE);
		v6 = (E (G->self)->handvel * float (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhandvel * float (xHand == G->cVR_OffHand));
		v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Limb_Cut (c, G->self, v7, G->AID_PLASMA_, bone, G->cVR_OffHand);
	}
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	t6 = E (b)->mh_thing != G->TRUE_;
	if (QI (t6))
	{
		t8 = E (b)->mh_thing != G->VR_ATT_DAGGER_;
	}
	if ((t6 && t8) && E (b)->mh_thing != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_quiet = TRUE;
	G->vr_decap_quiet = G->TRUE_;
	// float how = VR_Decap_Slash(xHand, xAt, FALSE);
	how = qc::VR_Decap_Slash (game::self (), xHand, xAt, G->cVR_OffHand);
	// vr_decap_quiet = FALSE;
	G->vr_decap_quiet = G->cVR_OffHand;
	// if(!how || !VR_Decap_HowOn(how))
	if (!how || !qc::VR_Decap_HowOn (how))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_by = self;
	G->vr_decap_by = G->self;
	// vr_decap_chance = 1;
	G->vr_decap_chance = 1.0f;
	// vr_decap_how = how;
	G->vr_decap_how = how;
	// vr_decap_why = "a slash at a corpse's limb";
	G->vr_decap_why = qstr::a_slash_at_a_corpse_s;
	// return VR_Decap_Roll(c) && VR_Limb_Cut(c, self, vr_decap_slashvel, how, bone, FALSE);
	t6 = qc::VR_Decap_Roll (c);
	if (t6 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Limb_Cut (c, G->self, G->vr_decap_slashvel, how, bone, G->cVR_OffHand);
	}
	return t6 && F (OFS_RETURN);
}

// vr_limbs.qc:544
float VR_Limb_PieceAt (Ent targ, glm::vec3 xAt, float xHead, float xLimbs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_PieceAt);
	float bone, ternary;
	bool t0;
	// if(xHead && ragdollhead(targ, xAt, 0) > 0)
	t0 = xHead != 0.0f;
	if (t0)
	{
		t0 = bi::ragdollhead (targ, xAt, 0.0f) > 0.0f;
	}
	if (xHead && t0)
	{
		// return 0;
		return 0.0f;
	}
	// if(!xLimbs)
	if (!QI (xLimbs))
	{
		// return -1;
		return -1.0f;
	}
	// float bone = VR_Limb_At(targ, xAt);
	bone = qc::VR_Limb_At (targ, xAt);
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
	float t0;
	// return VR_Limb_PieceAt(targ, xAt, !targ.vr_headless && cvar_hget(cvarh_vr_decap) && cvar_hget(cvarh_vr_decap_corpses),
	t0 = !E (targ)->vr_headless && qbi::cvar_hget (G->cvarh_vr_decap);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_corpses);
	}
	// TRUE);
	return qc::VR_Limb_PieceAt (targ, xAt, float (t0 && F (OFS_RETURN)), G->TRUE_);
}

// vr_limbs.qc:566
void VR_Limb_WearPellet (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearPellet);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float i, piece, t0;
	// if(!vr_sgib_blast || e.health > 0 || !isragdoll(e) || !VR_Limb_WearAllowed(e))
	t0 = !G->vr_sgib_blast;
	if (!QI (t0))
	{
		t1 = E (e)->health > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !bi::isragdoll (e);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_WearAllowed (e);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(e.vr_limb_wserial != vr_sgib_blastserial)
	if (E (e)->vr_limb_wserial != G->vr_sgib_blastserial)
	{
		// e.vr_limb_wserial = vr_sgib_blastserial;
		e.set (&qfields::vr_limb_wserial, G->vr_sgib_blastserial);
		// for(float i = 0; i < VR_LIMB_JOINTS; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 24.0f))
				break;
			// e.vr_limb_wn[i] = 0;
			qc::ArrayGet_vr_limb_wn (i);
			QSETF (e, I (OFS_RETURN), 233793, 0.0f);
			// }
			i = i + 1.0f;
		}
		// e.vr_limb_wtotal = 0;
		e.set (&qfields::vr_limb_wtotal, 0.0f);
	}
	// e.vr_limb_wtotal = e.vr_limb_wtotal + 1;
	e.set (&qfields::vr_limb_wtotal, E (e)->vr_limb_wtotal + 1.0f);
	// float piece = VR_Limb_WearPiece(e, xAt);
	piece = qc::VR_Limb_WearPiece (e, xAt);
	// if(piece >= 0)
	if (piece >= 0.0f)
	{
		// e.vr_limb_wn[piece] = e.vr_limb_wn[piece] + 1;
		qc::ArrayGet_vr_limb_wn (piece);
		t0 = F (OFS_RETURN);
		t1 = QCPP_LOADF (e, (qc::ArrayGet_vr_limb_wn (piece), I (OFS_RETURN)));
		QSETF (e, QI (t0), 233816, t1 + 1.0f);
	}
	// };
}

// vr_limbs.qc:590
float VR_Limb_WearHow (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearHow);
	float ternary;
	// if(xKind == QVR_CDMG_BLADES) { return QVR_DECAP_SWING; }
	if (xKind == G->AID_PLASMA_)
	{
		return G->TRUE_;
	}
	// if(xKind == QVR_CDMG_CHAINSAW) { return QVR_DECAP_SAW; }
	if (xKind == G->FL_CLIENT_)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(xKind == QVR_CDMG_SHOTS)
	if (xKind == G->TRUE_)
	{
		// return (vr_decap_weapon == QVR_DECAP_SSG || vr_decap_weapon == QVR_DECAP_REVOLVER) ? vr_decap_weapon : QVR_DECAP_SHOTGUN;
		if ((G->vr_decap_weapon == G->AID_LAVA_NAILS_) || (G->vr_decap_weapon == G->IID_EMPATHY_SHIELDS_))
		{
			ternary = G->vr_decap_weapon;
			return ternary;
		}
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		return ternary;
	}
	// if(xKind == QVR_CDMG_LIGHTNING) { return QVR_DECAP_LIGHTNING; }
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(xKind == QVR_CDMG_NAILS) { return QVR_DECAP_LASER; } // (nails, lasers, AD's pellets: a shot's pop)
	if (xKind == G->VR_ATT_DAGGER_)
	{
		return G->IID_WETSUIT_;
	}
	// return QVR_DECAP_BLUNT;
	return G->AID_PLASMA_;
}

// vr_limbs.qc:605
float VR_Limb_WearInto (Ent targ, Ent attacker, float xPiece, float xDamage, glm::vec3 xVel, float xHow, float xHp, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_WearInto);
	float t0, t1;
	// targ.vr_limb_corpse_dmg[xPiece] = targ.vr_limb_corpse_dmg[xPiece] + xDamage;
	qc::ArrayGet_vr_limb_corpse_dmg (xPiece);
	t0 = F (OFS_RETURN);
	t1 = QCPP_LOADF (targ, (qc::ArrayGet_vr_limb_corpse_dmg (xPiece), I (OFS_RETURN)));
	QSETF (targ, QI (t0), 233849, t1 + xDamage);
	// targ.vr_limb_corpse_dmg[xPiece], xHp));
	qc::ArrayGet_vr_limb_corpse_dmg (xPiece);
	bi::dprint (bi::sprintf (qstr::corpse_limb_s_joint_g_s,
	                         E (targ)->classname.bits (),
	                         xPiece,
	                         xWhat,
	                         QCPP_LOADF (targ, I (OFS_RETURN)),
	                         xHp));
	// if(targ.vr_limb_corpse_dmg[xPiece] < xHp)
	t0 = QCPP_LOADF (targ, (qc::ArrayGet_vr_limb_corpse_dmg (xPiece), I (OFS_RETURN)));
	if (t0 < xHp)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_AgArmor_Holds(targ, xPiece))
	t0 = qc::VR_AgArmor_Holds (targ, xPiece) != 0.0f;
	if (QI (t0))
	{
		// targ.vr_limb_corpse_dmg[xPiece] = xHp - 0.01;
		qc::ArrayGet_vr_limb_corpse_dmg (xPiece);
		QSETF (targ, I (OFS_RETURN), 233876, xHp - 0.00999999978f);
		// dprint(sprintf("corpse limb: %s joint %g held on by its armour\n", targ.classname, xPiece));
		bi::dprint (bi::sprintf (qstr::corpse_limb_s_joint_g_held, E (targ)->classname.bits (), xPiece));
		// return FALSE;
		return 0.0f;
	}
	// if(xPiece == 0)
	if (xPiece == 0.0f)
	{
		// return VR_Decap_Cut(targ, attacker, xVel, xHow);
		return qc::VR_Decap_Cut (targ, attacker, xVel, xHow);
	}
	// return VR_Limb_Cut(targ, attacker, xVel, xHow, xPiece, FALSE);
	return qc::VR_Limb_Cut (targ, attacker, xVel, xHow, xPiece, G->cVR_OffHand);
}

// vr_limbs.qc:630
float VR_Limb_CorpseWear (Ent targ, Ent inflictor, Ent attacker, float damage, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_CorpseWear);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float how, hp, i, total, left, n, share, piece, t0;
	int kindName;
	glm::vec3 dir, ternary, at, vel, d, ternary_77528;
	// if(!VR_Limb_WearAllowed(targ) || !cvar_hget(cvarh_vr_limbs_corpses) || !isragdoll(targ) || damage <= 0 ||
	t0 = !qc::VR_Limb_WearAllowed (targ);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_limbs_corpses);
	}
	t0 = (t0 || t1) || !bi::isragdoll (targ);
	t0 = t0 || (damage <= 0.0f);
	// kind == QVR_CDMG_EXPLOSIONS || kind == QVR_CDMG_FIRE || hit_kind == QVR_HITKIND_SPLASH ||
	t0 = t0 || (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (kind == G->MOVETYPE_BOUNCE_);
	t0 = t0 || (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// hit_kind == QVR_HITKIND_BLEED)
	t1 = G->hit_kind == G->AID_PLASMA_;
	if (t0 || t1)
	{
		// return damage;
		return damage;
	}
	// string kindName = VR_Corpse_DamageKindName(kind);
	kindName = qc::VR_Corpse_DamageKindName (kind).id ();
	// float how = VR_Limb_WearHow(kind);
	how = qc::VR_Limb_WearHow (kind);
	// VR_Corpse_Parts(targ);
	qc::VR_Corpse_Parts (targ);
	// float hp = max(1, VR_Corpse_Health());
	F (OFS_RETURN) = qc::VR_Corpse_Health ();
	hp = qbi::max_ (1.0f, F (OFS_RETURN));
	// if(VR_Hit_Pellets() > 0 && targ.vr_limb_wserial == vr_sgib_blastserial && targ.vr_limb_wtotal > 0)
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
		// float total = targ.vr_limb_wtotal;
		total = E (targ)->vr_limb_wtotal;
		// vector dir = normalize(hit_dir != '0 0 0' ? hit_dir : ((targ.absmin + targ.absmax) * 0.5 - vr_decap_src));
		if (qvne (G->hit_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary = G->hit_dir;
		}
		else
		{
			ternary = ((E (targ)->absmin + E (targ)->absmax) * 0.5f) - G->vr_decap_src;
		}
		dir = qbi::normalize (ternary);
		// float left = damage;
		left = damage;
		// for(i = 0; i < VR_LIMB_JOINTS; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 24.0f))
				break;
			// float n = targ.vr_limb_wn[i];
			n = QCPP_LOADF (targ, (qc::ArrayGet_vr_limb_wn (i), I (OFS_RETURN)));
			// targ.vr_limb_wn[i] = 0; // (worn in: a later hit of the same blast counts its own pellets)
			qc::ArrayGet_vr_limb_wn (i);
			QSETF (targ, I (OFS_RETURN), 233972, 0.0f);
			// if(n <= 0 || (i == 0 && targ.vr_headless))
			t0 = n <= 0.0f;
			if (!QI (t0))
			{
				t1 = (i == 0.0f) && E (targ)->vr_headless;
			}
			if (t0 || t1)
			{
				// continue;
				// float share = damage * n / total;
			}
			else
			{
				share = (damage * n) / total;
				// left = left - share;
				left = left - share;
				// VR_Limb_WearInto(targ, attacker, i, share, dir * VR_DECAP_SHOT_SPEED, how, hp, kindName);
				qc::VR_Limb_WearInto (targ, attacker, i, share, dir * G->VR_GRENSHOT_KNOCK_MIN_, how, hp, Str (kindName));
				// }
			}
			i = i + 1.0f;
		}
		// targ.vr_limb_wtotal = 0;
		targ.set (&qfields::vr_limb_wtotal, 0.0f);
		// if(left < damage)
		if (left < damage)
		{
			// dprint(sprintf("corpse limb: %s blast %.1f of %.1f worn into its pieces\n", targ.classname, damage - left, damage));
			bi::dprint (bi::sprintf (qstr::corpse_limb_s_blast_1f_of, E (targ)->classname.bits (), damage - left, damage));
		}
		// return max(0, left);
		return qbi::max_ (0.0f, left);
	}
	// if(vr_limb_wear_ent == targ && vr_limb_wear_time == time)
	if ((G->vr_limb_wear_ent == targ) && (G->vr_limb_wear_time == G->time))
	{
		// at = vr_limb_wear_at;
		at = G->vr_limb_wear_at;
		// else if(hit_kind != QVR_HITKIND_NONE && hit_pos != '0 0 0')
	}
	else if ((G->hit_kind != G->cVR_OffHand) && qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// at = hit_pos;
		at = G->hit_pos;
		// else if(VR_Hit_On(targ) && hit_at != '0 0 0')
	}
	else
	{
		t0 = qc::VR_Hit_On (targ);
		if (t0 && qvne (G->hit_at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// at = hit_at;
			at = G->hit_at;
			// else if(inflictor != attacker && inflictor != world && inflictor != targ)
		}
		else
		{
			t0 = (inflictor != attacker) && (inflictor != G->world);
			if (t0 && (inflictor != targ))
			{
				// at = inflictor.origin;
				at = E (inflictor)->origin;
				// else
				// return damage; // (nowhere known: the whole body's)
			}
			else
			{
				return damage;
				// float piece = VR_Limb_WearPiece(targ, at);
			}
		}
	}
	piece = qc::VR_Limb_WearPiece (targ, at);
	// if(piece < 0)
	if (piece < 0.0f)
	{
		// dprint(sprintf("corpse limb: %s %s torso hit, whole-body damage\n", targ.classname, kindName));
		bi::dprint (bi::sprintf (qstr::corpse_limb_s_s_torso_hit, E (targ)->classname.bits (), kindName));
		// return damage;
		return damage;
	}
	// if(hit_kind == QVR_HITKIND_NONE && inflictor != attacker && inflictor != world)
	t0 = (G->hit_kind == G->cVR_OffHand) && (inflictor != attacker);
	if (t0 && (inflictor != G->world))
	{
		// vel = inflictor.velocity;
		vel = E (inflictor)->velocity;
		// else
		// vector d = hit_dir;
	}
	else
	{
		d = G->hit_dir;
		// if(d == '0 0 0')
		if (qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// d = (inflictor != attacker && inflictor != world) ? inflictor.velocity : at - (attacker.origin + attacker.view_ofs);
			if ((inflictor != attacker) && (inflictor != G->world))
			{
				ternary_77528 = E (inflictor)->velocity;
			}
			else
			{
				ternary_77528 = at - (E (attacker)->origin + E (attacker)->view_ofs);
			}
			d = ternary_77528;
		}
		// vel = normalize(d) * VR_DECAP_SHOT_SPEED;
		QSETV (OFS_RETURN, qbi::normalize (d));
		vel = QV (OFS_RETURN) * G->VR_GRENSHOT_KNOCK_MIN_;
		// VR_Limb_WearInto(targ, attacker, piece, damage, vel, how, hp, kindName);
	}
	qc::VR_Limb_WearInto (targ, attacker, piece, damage, vel, how, hp, Str (kindName));
	// return 0;
	return 0.0f;
}

// vr_limbs.qc:719
float VR_Limb_Saw (Ent e, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Saw);
	float bone, ternary, ternary_77510, t0;
	int b;
	glm::vec3 vel, v0;
	// if(!cvar_hget(cvarh_vr_decap_chainsaw) || !VR_Limb_Allowed(e))
	if (!qbi::cvar_hget (G->cvarh_vr_decap_chainsaw) || !qc::VR_Limb_Allowed (e))
	{
		// return 0;
		return 0.0f;
	}
	// float bone = VR_Limb_At(e, xAt);
	bone = qc::VR_Limb_At (e, xAt);
	// if(bone < 0)
	if (bone < 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (game::self (), xHand).ofs ();
	// vector vel = VR_Blow_ToWorld(VR_Melee_PointVel(b, 1)) * VRMetersToUnits();
	v0 = qc::VR_Blow_ToWorld (game::self (), qc::VR_Melee_PointVel (Ent (b), 1.0f));
	vel = v0 * qc::VRMetersToUnits ();
	// if(e.health <= 0 || e.vr_corpse == 2 || e.vr_corpse_dying)
	t0 = E (e)->health <= 0.0f || E (e)->vr_corpse == 2.0f;
	if (t0 || E (e)->vr_corpse_dying)
	{
		// if(!cvar_hget(cvarh_vr_limbs_corpses))
		t0 = qbi::cvar_hget (G->cvarh_vr_limbs_corpses);
		if (!QI (t0))
		{
			// return 0;
			return 0.0f;
		}
		// vr_decap_limb = bone;
		G->vr_decap_limb = bone;
		// vr_decap_by = self;
		G->vr_decap_by = G->self;
		// vr_decap_chance = 1;
		G->vr_decap_chance = 1.0f;
		// vr_decap_how = QVR_DECAP_SAW;
		G->vr_decap_how = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// return (VR_Decap_Roll(e) && VR_Limb_Cut(e, self, vel, QVR_DECAP_SAW, bone, FALSE)) ? 2 : 0;
		t0 = qc::VR_Decap_Roll (e);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Limb_Cut (e, G->self, vel, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, bone, G->cVR_OffHand);
		}
		if (t0 && F (OFS_RETURN))
		{
			ternary = 2.0f;
			return ternary;
		}
		ternary = 0.0f;
		return ternary;
	}
	// return VR_Limb_Arm(e, self, xAt, vel, QVR_DECAP_SAW, bone) ? 1 : 0;
	t0 = qc::VR_Limb_Arm (e, G->self, xAt, vel, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, bone) != 0.0f;
	if (QI (t0))
	{
		ternary_77510 = 1.0f;
		return ternary_77510;
	}
	ternary_77510 = 0.0f;
	return ternary_77510;
}

// vr_limbs.qc:749
float VR_Limb_RagdollPiece (Ent targ, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_RagdollPiece);
	float t0;
	// if(targ.health <= 0)
	if (E (targ)->health <= 0.0f)
	{
		// return VR_Limb_WearPiece(targ, xAt);
		return qc::VR_Limb_WearPiece (targ, xAt);
	}
	// return VR_Limb_PieceAt(targ, xAt, !targ.vr_headless && VR_Decap_Allowed(targ), TRUE);
	t0 = !E (targ)->vr_headless;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Decap_Allowed (targ);
	}
	return qc::VR_Limb_PieceAt (targ, xAt, float (t0 && F (OFS_RETURN)), G->TRUE_);
}

// vr_limbs.qc:763
float VR_Limb_RagdollHit (Ent targ, Ent by, glm::vec3 xAt, glm::vec3 xVel, float xDamage, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_RagdollHit);
	float piece;
	// float piece = VR_Limb_RagdollPiece(targ, xAt);
	piece = qc::VR_Limb_RagdollPiece (targ, xAt);
	// if(targ.health > 0)
	if (E (targ)->health > 0.0f)
	{
		// if(piece == 0)
		if (piece == 0.0f)
		{
			// VR_Decap_Arm(targ, by, xAt, xVel, xHow);
			qc::VR_Decap_Arm (targ, by, xAt, xVel, xHow);
			// else if(piece > 0)
		}
		else if (piece > 0.0f)
		{
			// VR_Limb_Arm(targ, by, xAt, xVel, xHow, piece);
			qc::VR_Limb_Arm (targ, by, xAt, xVel, xHow, piece);
		}
		// else
		// vr_limb_wear_at = xAt; // (the piece it wears: VR_Limb_CorpseWear)
	}
	else
	{
		G->vr_limb_wear_at = xAt;
		// vr_limb_wear_ent = targ;
		G->vr_limb_wear_ent = targ;
		// vr_limb_wear_time = time;
		G->vr_limb_wear_time = G->time;
		// T_Damage(targ, by, by, xDamage);
	}
	qc::T_Damage (targ, by, by, xDamage);
	// vr_limb_wear_ent = world;
	G->vr_limb_wear_ent = G->world;
	// return piece;
	return piece;
}

// vr_limbs.qc:790
float VR_Limb_Thrown (Ent m, Ent xAxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Thrown);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float bone, t0;
	int by;
	glm::vec3 vel, at;
	// if(!cvar_hget(cvarh_vr_decap_thrown) || !VR_Limb_Allowed(m))
	t0 = !qbi::cvar_hget (G->cvarh_vr_decap_thrown);
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (m);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector vel = xAxe.velocity;
	vel = E (xAxe)->velocity;
	// vector at = xAxe.vr_stick_at;
	at = E (xAxe)->vr_stick_at;
	// float bone = VR_Limb_At(m, at);
	bone = qc::VR_Limb_At (m, at);
	// if(bone < 0 || vlen(vel) / VRMetersToUnits() < cvar_hget(cvarh_vr_decap_speed))
	t0 = bone < 0.0f;
	if (!QI (t0))
	{
		t1 = qbi::vlen (vel);
		t1 = t1 / qc::VRMetersToUnits ();
		t1 = t1 < qbi::cvar_hget (G->cvarh_vr_decap_speed);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity by = VR_Throw_Thrower(xAxe);
	by = qc::VR_Throw_Thrower (xAxe).ofs ();
	// if(m.health > 0)
	if (E (m)->health > 0.0f)
	{
		// return VR_Limb_Arm(m, by, at, vel, QVR_DECAP_THROWN, bone);
		return qc::VR_Limb_Arm (m, Ent (by), at, vel, G->VR_ATT_DAGGER_, bone);
	}
	// if(time - m.vr_decap_died < VR_DECAP_DIED_LATE)
	if ((G->time - E (m)->vr_decap_died) < G->VR_BLADE_FROM_CLUB_)
	{
		// VR_Limb_Cut(m, by, vel, QVR_DECAP_THROWN, bone, TRUE);
		qc::VR_Limb_Cut (m, Ent (by), vel, G->VR_ATT_DAGGER_, bone, G->TRUE_);
	}
	// return FALSE;
	return 0.0f;
}

// vr_limbs.qc:816
void VR_Limb_Pellet (Ent e, float xDamage, glm::vec3 xAt, glm::vec3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_Pellet);
	float i, bone, t0, t1;
	// if(!vr_decap_weapon || !vr_sgib_blast || !VR_Limb_Allowed(e))
	t1 = !G->vr_sgib_blast;
	t0 = (!G->vr_decap_weapon) || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (e);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(e.vr_limb_bserial != vr_sgib_blastserial)
	if (E (e)->vr_limb_bserial != G->vr_sgib_blastserial)
	{
		// e.vr_limb_bserial = vr_sgib_blastserial;
		e.set (&qfields::vr_limb_bserial, G->vr_sgib_blastserial);
		// for(float i = 0; i < VR_LIMB_JOINTS; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 24.0f))
				break;
			// e.vr_limb_bdmg[i] = 0;
			qc::ArrayGet_vr_limb_bdmg (i);
			QSETF (e, I (OFS_RETURN), 234298, 0.0f);
			// }
			i = i + 1.0f;
		}
		// e.vr_limb_btotal = 0;
		e.set (&qfields::vr_limb_btotal, 0.0f);
		// e.vr_limb_bat = '0 0 0';
		e.set (&qfields::vr_limb_bat, glm::vec3 (0.0f, 0.0f, 0.0f));
		// e.vr_limb_bn = 0;
		e.set (&qfields::vr_limb_bn, 0.0f);
	}
	// e.vr_limb_btotal = e.vr_limb_btotal + xDamage;
	e.set (&qfields::vr_limb_btotal, E (e)->vr_limb_btotal + xDamage);
	// float bone = VR_Limb_At(e, xAt);
	bone = qc::VR_Limb_At (e, xAt);
	// if(bone >= 0 && bone < VR_LIMB_JOINTS)
	if ((bone >= 0.0f) && (bone < 24.0f))
	{
		// e.vr_limb_bdmg[bone] = e.vr_limb_bdmg[bone] + xDamage;
		qc::ArrayGet_vr_limb_bdmg (bone);
		t0 = F (OFS_RETURN);
		t1 = QCPP_LOADF (e, (qc::ArrayGet_vr_limb_bdmg (bone), I (OFS_RETURN)));
		QSETF (e, QI (t0), 234327, t1 + xDamage);
		// e.vr_limb_bat = e.vr_limb_bat + xAt;
		e.set (&qfields::vr_limb_bat, E (e)->vr_limb_bat + xAt);
		// e.vr_limb_bn = e.vr_limb_bn + 1;
		e.set (&qfields::vr_limb_bn, E (e)->vr_limb_bn + 1.0f);
	}
	// };
}

// vr_limbs.qc:845
float VR_Limb_BlastArm (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BlastArm);
	float best, bestDmg, i, share, least, t0, t1;
	glm::vec3 at, dir;
	// if(!vr_decap_weapon || !vr_sgib_blast || !(self.flags & FL_CLIENT) || targ.vr_limb_bserial != vr_sgib_blastserial ||
	t1 = !G->vr_sgib_blast;
	t0 = (!G->vr_decap_weapon) || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->vr_limb_bserial != G->vr_sgib_blastserial;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// targ.vr_limb_bn <= 0)
		t1 = E (targ)->vr_limb_bn <= 0.0f;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float best = -1;
	best = -1.0f;
	// float bestDmg = 0;
	bestDmg = 0.0f;
	// for(float i = 0; i < VR_LIMB_JOINTS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 24.0f))
			break;
		// if(targ.vr_limb_bdmg[i] > bestDmg)
		t0 = QCPP_LOADF (targ, (qc::ArrayGet_vr_limb_bdmg (i), I (OFS_RETURN)));
		if (t0 > bestDmg)
		{
			// bestDmg = targ.vr_limb_bdmg[i];
			bestDmg = QCPP_LOADF (targ, (qc::ArrayGet_vr_limb_bdmg (i), I (OFS_RETURN)));
			// best = i;
			best = i;
		}
		// }
		i = i + 1.0f;
	}
	// float share = bestDmg / max(0.001, targ.vr_limb_btotal);
	share = bestDmg / qbi::max_ (0.00100000005f, E (targ)->vr_limb_btotal);
	// float least = min(1, max(0, cvar_hget(cvarh_vr_decap_head_share)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_head_share);
	least = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	// if(best < 0 || (share < least && !VR_Decap_QuadPops(self)))
	if (best < 0.0f || (share < least && !qc::VR_Decap_QuadPops (self)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Limb_IsZombie(targ) && targ.vr_limb_btotal < VR_DECAP_ZOMBIE_DOWN)
	t0 = qc::VR_Limb_IsZombie (targ);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (targ)->vr_limb_btotal < G->IID_ROCKETS_;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector at = targ.vr_limb_bat * (1 / targ.vr_limb_bn);
	at = E (targ)->vr_limb_bat * (1.0f / E (targ)->vr_limb_bn);
	// vector dir = normalize(at - vr_decap_src);
	dir = qbi::normalize (at - G->vr_decap_src);
	// if(!VR_Limb_Arm(targ, self, at, dir * VR_DECAP_SHOT_SPEED, vr_decap_weapon, best))
	t0 = qc::VR_Limb_Arm (targ, self, at, dir * G->VR_GRENSHOT_KNOCK_MIN_, G->vr_decap_weapon, best);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = VR_Decap_PopChance(vr_decap_weapon, vlen(at - vr_decap_src), share);
	F (OFS_RETURN) = qbi::vlen (at - G->vr_decap_src);
	G->vr_decap_chance = qc::VR_Decap_PopChance (G->vr_decap_weapon, F (OFS_RETURN), share);
	// vr_decap_why = sprintf("%.0f%% of the blast at limb %g", share * 100, best);
	G->vr_decap_why = game::Str (bi::sprintf (qstr::n0f_of_the_blast_at_limb, share * 100.0f, best).id ());
	// return TRUE;
	return G->TRUE_;
}

// vr_limbs.qc:885
float VR_Limb_BoltArm (Ent self, Ent targ, glm::vec3 xAt, glm::vec3 xDir, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BoltArm);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float bone, t0;
	// if(vr_decap_weapon != QVR_DECAP_LIGHTNING || !(self.flags & FL_CLIENT) || !targ.takedamage || !VR_Limb_Allowed(targ))
	t0 = G->vr_decap_weapon != G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !E (targ)->takedamage;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (targ);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float bone = VR_Limb_At(targ, xAt);
	bone = qc::VR_Limb_At (targ, xAt);
	// if(bone < 0 || (VR_Limb_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN))
	t0 = bone < 0.0f;
	if (!QI (t0))
	{
		t1 = qc::VR_Limb_IsZombie (targ);
		t1 = t1 && (xDamage < G->IID_ROCKETS_);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Limb_Arm(targ, self, xAt, normalize(xDir) * VR_DECAP_SHOT_SPEED, QVR_DECAP_LIGHTNING, bone))
	t0 = qc::VR_Limb_Arm (targ, self, xAt, qbi::normalize (xDir) * G->VR_GRENSHOT_KNOCK_MIN_, G->QVR_HS_RIGHT_HIP_HOLSTER_, bone);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = VR_Decap_PopChance(QVR_DECAP_LIGHTNING, vlen(xAt - (self.origin + self.view_ofs)), 1);
	G->vr_decap_chance = qc::VR_Decap_PopChance (G->QVR_HS_RIGHT_HIP_HOLSTER_,
	                                             qbi::vlen (xAt - (self->origin + self->view_ofs)),
	                                             1.0f);
	// vr_decap_why = "a bolt at a limb";
	G->vr_decap_why = qstr::a_bolt_at_a_limb;
	// return TRUE;
	return G->TRUE_;
}

// vr_limbs.qc:907
float VR_Limb_ThrownArm (Ent targ, Ent xThing, Ent by, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_ThrownArm);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float t2 = F (82834); // (read before written on a path: the VM's slot)
	float quad, bone, mass, chance, ternary, t0;
	// if(!(by.flags & FL_CLIENT) || targ.health <= 0 || !VR_Limb_Allowed(targ) || (vr_decap_ent == targ && vr_decap_time == time))
	t0 = !(float)((int)E (by)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (targ);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t2 = G->vr_decap_time == G->time;
		t1 = (G->vr_decap_ent == targ) && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float quad = VR_Decap_QuadPops(by);
	quad = qc::VR_Decap_QuadPops (by);
	// if(xThing.classname == "thrown_weapon" && !quad &&
	t1 = !quad;
	t0 = QCPP_SEQ (E (xThing)->classname, qstr::thrown_weapon) && t1;
	if (QI (t0))
	{
		// (xThing.weapon == WID_SWORD || xThing.weapon == WID_AXE || xThing.weapon == WID_CHAINSAW || xThing.weapon == WID_SUPERAXE))
		t1 = E (xThing)->weapon == 13.0f;
		if (!QI (t1))
		{
			t2 = E (xThing)->weapon == 2.0f;
		}
		t1 = t1 || t2;
		if (!QI (t1))
		{
			t2 = E (xThing)->weapon == 14.0f;
		}
		t1 = (t1 || t2) || E (xThing)->weapon == 18.0f;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float bone = VR_Limb_At(targ, xThing.origin);
	bone = qc::VR_Limb_At (targ, E (xThing)->origin);
	// if(bone < 0 || (VR_Limb_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN))
	t0 = bone < 0.0f;
	if (!QI (t0))
	{
		t1 = qc::VR_Limb_IsZombie (targ);
		t1 = t1 && (xDamage < G->IID_ROCKETS_);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float mass = VR_Thrown_Mass(xThing);
	mass = qc::VR_Thrown_Mass (xThing);
	// float chance = (mass >= cvar_hget(cvarh_vr_decap_pop_thrown_mass) || quad) ? 1 :
	t0 = mass >= qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_mass);
	if (t0 || quad)
	{
		ternary = 1.0f;
		// min(1, max(0, cvar_hget(cvarh_vr_decap_pop_thrown_light_chance)));
	}
	else
	{
		ternary = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_light_chance)));
	}
	chance = ternary;
	// if(chance <= 0 || !VR_Limb_Arm(targ, by, xThing.origin, xThing.velocity, QVR_DECAP_THROWN_BLUNT, bone))
	if (chance <= 0.0f || !qc::VR_Limb_Arm (targ, by, E (xThing)->origin, E (xThing)->velocity, G->FL_CLIENT_, bone))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = chance;
	G->vr_decap_chance = chance;
	// vr_decap_why = sprintf("%.1f kg at limb %g", mass, bone);
	G->vr_decap_why = game::Str (bi::sprintf (qstr::n1f_kg_at_limb_g, mass, bone).id ());
	// return TRUE;
	return G->TRUE_;
}

// vr_limbs.qc:937
float VR_Limb_QuadArm (Ent targ, Ent inflictor, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_QuadArm);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float bone, t0, t2;
	glm::vec3 at, dir;
	// if(!VR_Decap_QuadPops(attacker) || vr_decap_weapon || targ.health <= 0 || !targ.takedamage || !VR_Limb_Allowed(targ) ||
	t0 = !qc::VR_Decap_QuadPops (attacker);
	t0 = t0 || G->vr_decap_weapon;
	if (!QI (t0))
	{
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !E (targ)->takedamage;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (targ);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (vr_decap_ent == targ && vr_decap_time == time))
		t1 = (G->vr_decap_ent == targ) && (G->vr_decap_time == G->time);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector dir = inflictor.velocity;
	dir = E (inflictor)->velocity;
	// if(VR_Hit_On(targ))
	t0 = qc::VR_Hit_On (targ) != 0.0f;
	if (QI (t0))
	{
		// at = hit_at;
		at = G->hit_at;
		// if(inflictor == attacker || vlen(dir) < 1)
		t0 = inflictor == attacker;
		if (!QI (t0))
		{
			t1 = qbi::vlen (dir) < 1.0f;
		}
		if (t0 || t1)
		{
			// dir = at - (attacker.origin + attacker.view_ofs);
			dir = at - (E (attacker)->origin + E (attacker)->view_ofs);
		}
		// else if(inflictor != attacker && inflictor != world)
	}
	else
	{
		t1 = inflictor != G->world;
		if ((inflictor != attacker) && t1)
		{
			// at = inflictor.origin;
			at = E (inflictor)->origin;
			// else
			// return FALSE;
		}
		else
		{
			return 0.0f;
			// float bone = VR_Limb_At(targ, at);
		}
	}
	bone = qc::VR_Limb_At (targ, at);
	// if(bone < 0 || (VR_Limb_IsZombie(targ) && xDamage * 4 < VR_DECAP_ZOMBIE_DOWN))
	t0 = bone < 0.0f;
	if (!QI (t0))
	{
		t1 = qc::VR_Limb_IsZombie (targ);
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = (xDamage * 4.0f) < G->IID_ROCKETS_;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Limb_Arm(targ, attacker, at, normalize(dir) * VR_DECAP_SHOT_SPEED, QVR_DECAP_QUAD, bone))
	t0 = qc::VR_Limb_Arm (targ, attacker, at, qbi::normalize (dir) * G->VR_GRENSHOT_KNOCK_MIN_, G->QVR_HS_RIGHT_UPPER_HOLSTER_, bone);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_why = sprintf("%s at limb %g", inflictor.classname, bone);
	G->vr_decap_why = game::Str (bi::sprintf (qstr::s_at_limb_g, E (inflictor)->classname.bits (), bone).id ());
	// return TRUE;
	return G->TRUE_;
}

// vr_limbs.qc:979
float VR_Limb_TopJoints (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_TopJoints);
	float all, top, b, bit, t0, t1;
	// float all = ragdolllimbs(e, 0);
	all = bi::ragdolllimbs (e, 0.0f);
	// float top = 0;
	top = 0.0f;
	// for(float b = 1; b < VR_LIMB_JOINTS; b++)
	b = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b < 24.0f))
			break;
		// float bit = VR_Limb_Bit(b);
		bit = qc::VR_Limb_Bit (b);
		// if((all & bit) && !(all & VR_Limb_Bit(ragdolllimbs(e, 5, b))))
		t0 = (float)((int)all & (int)bit);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)all & (int)qc::VR_Limb_Bit (bi::ragdolllimbs (e, 5.0f, b)));
			t1 = !t1;
		}
		if (t0 && t1)
		{
			// top = top | bit;
			top = (float)((int)top | (int)bit);
		}
		// }
		b = b + 1.0f;
	}
	// return top;
	return top;
}

// vr_limbs.qc:997
float VR_Limb_BlastPops (Ent e, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BlastPops);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float radius, scale, quad, top, n, b, d, c, ternary, r, t0;
	glm::vec3 at, vel;
	// if(vr_limb_blast_time != time || !VR_Limb_Allowed(e) ||
	t0 = G->vr_limb_blast_time != G->time;
	if (!QI (t0))
	{
		t1 = !qc::VR_Limb_Allowed (e);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (!xLive && !cvar_hget(cvarh_vr_limbs_corpses)))
		t1 = !xLive && !qbi::cvar_hget (G->cvarh_vr_limbs_corpses);
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
	// float radius = max(1, cvar_hget(cvarh_vr_limbs_blast_radius));
	radius = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_limbs_blast_radius));
	// float scale = max(0, cvar_hget(cvarh_vr_limbs_chance_scale));
	scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_limbs_chance_scale));
	// float quad = VR_Decap_QuadPops(vr_limb_blast_by);
	quad = qc::VR_Decap_QuadPops (G->vr_limb_blast_by);
	// float top = VR_Limb_TopJoints(e);
	top = qc::VR_Limb_TopJoints (e);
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
	// float n = 0;
	n = 0.0f;
	// for(float b = 1; b < VR_LIMB_JOINTS; b++)
	b = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b < 24.0f))
			break;
		// if(!(top & VR_Limb_Bit(b)))
		t0 = (float)((int)top & (int)qc::VR_Limb_Bit (b));
		if (!QI (t0))
		{
			// continue;
			// vector at = limbplace(e, b, 0);
		}
		else
		{
			at = bi::limbplace (e, b, 0.0f);
			// float d = vlen(at - vr_limb_blast_at);
			d = qbi::vlen (at - G->vr_limb_blast_at);
			// float c = quad ? 1 : min(1, cvar_hget(cvarh_vr_limbs_blast_chance) * max(0, 1 - d / radius) * scale);
			if (quad != 0.0f || b == nearestLimb)
			{
				ternary = 1.0f;
			}
			else
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_limbs_blast_chance);
				F (OFS_PARM0) = 0.0f;
				F (OFS_PARM1) = 1.0f - (d / radius);
				t0 = F (OFS_RETURN);
				QCPP_BUILTIN (234769, 2, 58); // max
				ternary = qbi::min_ (1.0f, (t0 * F (OFS_RETURN)) * scale);
			}
			c = ternary;
			// if(c <= 0)
			if (c <= 0.0f)
			{
				// continue;
				// float r = cvar_hget(cvarh_vr_decap_pop_roll);
			}
			else
			{
				r = qbi::cvar_hget (G->cvarh_vr_decap_pop_roll);
				// if(r < 0)
				if (r < 0.0f)
				{
					// r = random();
					r = qbi::random ();
				}
				// dprint(sprintf("limbs: blast at %.0f units from %s's limb %g: chance %.2f, rolled %.2f\n", d, e.classname, b, c, r));
				bi::dprint (bi::sprintf (qstr::limbs_blast_at_0f_units_from, d, E (e)->classname.bits (), b, c, r));
				// if(r >= c)
				if (r >= c)
				{
					// continue;
					// vector vel = normalize(at - vr_limb_blast_at) * 300;
				}
				else
				{
					vel = qbi::normalize (at - G->vr_limb_blast_at) * 300.0f;
					// if(VR_Limb_Cut(e, vr_limb_blast_by, vel, QVR_DECAP_BLAST, b, xLive))
					t0 = qc::VR_Limb_Cut (e, G->vr_limb_blast_by, vel, G->MOVETYPE_BOUNCE_, b, xLive) != 0.0f;
					if (QI (t0))
					{
						// n++;
						n = n + 1.0f;
					}
					// }
				}
			}
		}
		b = b + 1.0f;
	}
	// return n;
	return n;
}

// vr_limbs.qc:1043
void VR_Limb_BlastKilled (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_BlastKilled);
	float t0;
	// if(hit_kind != QVR_HITKIND_SPLASH || VR_Limb_BlastPops(e, TRUE) <= 0)
	// (a rocket's own damage is no splash: a direct hit's too)
	const bool blast = G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_ || gibblast::direct (e);
	if (!blast || qc::VR_Limb_BlastPops (e, G->TRUE_) <= 0.0f)
	{
		// return;
		return;
	}
	// if(e.health < -1)
	if (E (e)->health < -1.0f)
	{
		// e.health = -1;
		e.set (&qfields::health, -1.0f);
	}
	// if(VR_Limb_IsZombie(e))
	t0 = qc::VR_Limb_IsZombie (e) != 0.0f;
	if (QI (t0))
	{
		// e.th_die = VR_Decap_ZombieDie;
		e.set (&qfields::th_die, G->VR_Decap_ZombieDie);
	}
	// };
}

// vr_limbs.qc:1061
void VR_Limb_GibAll (Ent self, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_GibAll);
	float t4 = F (82832); // (read before written on a path: the VM's slot)
	float top, b, t0;
	int m;
	glm::vec3 vel, spin, v0;
	// if(!cvar_hget(cvarh_vr_gib_limbs) || !cvar_hget(cvarh_vr_limbs) || !(self.flags & FL_MONSTER) || self.vr_gib)
	t0 = !qbi::cvar_hget (G->cvarh_vr_gib_limbs);
	if (!QI (t0))
	{
		t4 = !qbi::cvar_hget (G->cvarh_vr_limbs);
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		t4 = !(float)((int)self->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t4;
	if (t0 || self->vr_gib)
	{
		// return;
		return;
	}
	// float top = VR_Limb_TopJoints(self);
	top = qc::VR_Limb_TopJoints (self);
	// if(!top)
	if (!QI (top))
	{
		// return;
		return;
	}
	// self.vr_limb_gibbed = time;
	self.set (&qfields::vr_limb_gibbed, G->time);
	// for(float b = 1; b < VR_LIMB_JOINTS; b++)
	b = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b < 24.0f))
			break;
		// if(!(top & VR_Limb_Bit(b)))
		t0 = (float)((int)top & (int)qc::VR_Limb_Bit (b));
		if (!QI (t0))
		{
			// continue;
			// string m = limbmodel(self, b);
		}
		else
		{
			m = bi::limbmodel (self, b).id ();
			// if(m == "")
			if (QCPP_SEQ (m, qstr::empty))
			{
				// continue;
				// vector vel = VR_Gore_Fling(VelocityForDamage(dm)) + limbplace(self, b, 2);
			}
			else
			{
				v0 = qc::VR_Gore_Fling (qc::VelocityForDamage (self, dm));
				vel = v0 + bi::limbplace (self, b, 2.0f);
				// spin_x = crandom() * 8;
				spin.x = qc::crandom () * 8.0f;
				// spin_y = crandom() * 8;
				spin.y = qc::crandom () * 8.0f;
				// spin_z = crandom() * 8;
				spin.z = qc::crandom () * 8.0f;
				// VR_Limb_Throw(self, m, b, limbplace(self, b, 0), limbplace(self, b, 1), vel, spin);
				v0 = bi::limbplace (self, b, 0.0f);
				bi::limbplace (self, b, 1.0f);
				qc::VR_Limb_Throw (self, Str (m), b, v0, QV (OFS_RETURN), vel, spin);
				// vr_limb_cuts++;
				G->vr_limb_cuts = G->vr_limb_cuts + 1.0f;
				// }
			}
		}
		b = b + 1.0f;
	}
	// };
}

// vr_limbs.qc:1095
float VR_Limb_GibsWanted (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Limb_GibsWanted);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float t0;
	// if(cvar_hget(cvarh_vr_gib_limbs) != 2 || !cvar_hget(cvarh_vr_limbs))
	if (qbi::cvar_hget (G->cvarh_vr_gib_limbs) != 2.0f || !qbi::cvar_hget (G->cvarh_vr_limbs))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.vr_limb_gibbed == time)
	if (self->vr_limb_gibbed == G->time)
	{
		// return FALSE;
		return 0.0f;
	}
	// return !((self.flags & FL_MONSTER) && !self.vr_gib && VR_Limb_TopJoints(self));
	t0 = (float)((int)self->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !self->vr_gib;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Limb_TopJoints (self);
	}
	return !(t0 && F (OFS_RETURN));
}

// vr_limbs.qc:1111
float VR_Decap_Blow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Blow);
	bool t0;
	// if(VR_Decap_HeadBlow(targ, attacker, xDamage))
	t0 = qc::VR_Decap_HeadBlow (self, targ, attacker, xDamage) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Limb_Blow(targ, attacker, xDamage);
	return qc::VR_Limb_Blow (self, targ, attacker, xDamage);
}

// vr_limbs.qc:1120
float VR_Decap_CorpseBlow (Ent c, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_CorpseBlow);
	bool t0;
	// if(VR_Decap_HeadCorpseBlow(c, xHand, xAt))
	t0 = qc::VR_Decap_HeadCorpseBlow (c, xHand, xAt) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Limb_CorpseBlow(c, xHand, xAt);
	return qc::VR_Limb_CorpseBlow (c, xHand, xAt);
}

// vr_limbs.qc:1129
float VR_Decap_Saw (Ent e, float xHand, glm::vec3 xAt)
{
	const FnFrame frame (fnum::VR_Decap_Saw);
	float r;
	// float r = VR_Decap_HeadSaw(e, xHand, xAt);
	r = qc::VR_Decap_HeadSaw (e, xHand, xAt);
	// if(r)
	if (r != 0.0f)
	{
		// return r;
		return r;
	}
	// return VR_Limb_Saw(e, xHand, xAt);
	return qc::VR_Limb_Saw (e, xHand, xAt);
}

// vr_limbs.qc:1139
float VR_Dismember_Thrown (Ent m, Ent xAxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dismember_Thrown);
	bool t0;
	// if(VR_Decap_HeadThrown(m, xAxe))
	t0 = qc::VR_Decap_HeadThrown (m, xAxe) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Limb_Thrown(m, xAxe);
	return qc::VR_Limb_Thrown (m, xAxe);
}

// vr_limbs.qc:1148
void VR_Decap_Pellet (Ent e, float xDamage, glm::vec3 xAt, glm::vec3 xDir)
{
	const FnFrame frame (fnum::VR_Decap_Pellet);
	// VR_Decap_HeadPellet(e, xDamage, xAt, xDir);
	qc::VR_Decap_HeadPellet (e, xDamage, xAt, xDir);
	// VR_Limb_Pellet(e, xDamage, xAt, xDir);
	qc::VR_Limb_Pellet (e, xDamage, xAt, xDir);
	// VR_Limb_WearPellet(e, xAt); // (a corpse's pieces' own health: VR_Limb_CorpseWear)
	qc::VR_Limb_WearPellet (e, xAt);
	// };
}

// vr_limbs.qc:1155
float VR_Decap_BlastArm (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BlastArm);
	bool t0;
	// if(VR_Decap_HeadBlastArm(targ))
	t0 = qc::VR_Decap_HeadBlastArm (self, targ) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Limb_BlastArm(targ);
	return qc::VR_Limb_BlastArm (self, targ);
}

// vr_limbs.qc:1164
float VR_Decap_BoltArm (Ent self, Ent targ, glm::vec3 xAt, glm::vec3 xDir, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BoltArm);
	bool t0;
	// if(VR_Decap_HeadBoltArm(targ, xAt, xDir, xDamage))
	t0 = qc::VR_Decap_HeadBoltArm (self, targ, xAt, xDir, xDamage) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Limb_BoltArm(targ, xAt, xDir, xDamage);
	return qc::VR_Limb_BoltArm (self, targ, xAt, xDir, xDamage);
}

// vr_limbs.qc:1179
float VR_Decap_ProjArm (Ent targ, Ent attacker, glm::vec3 xAt, glm::vec3 xDir, float xDamage, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ProjArm);
	float chance, ternary, bone, t0, t1;
	int what, ternary_77512;
	// if(xKind != QVR_PROJ_LASER && xKind != QVR_PROJ_BOLT)
	t1 = xKind != G->TRUE_;
	if ((xKind != G->VR_ATT_DAGGER_) && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float chance = min(1, max(0, cvar_hget(xKind == QVR_PROJ_LASER ? cvarh_vr_decap_pop_laser : cvarh_vr_decap_pop_projectile)));
	if (xKind == G->VR_ATT_DAGGER_)
	{
		ternary = G->cvarh_vr_decap_pop_laser;
	}
	else
	{
		ternary = G->cvarh_vr_decap_pop_projectile;
	}
	F (OFS_RETURN) = qbi::cvar_hget (ternary);
	chance = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	// string what = xKind == QVR_PROJ_LASER ? "a laser bolt" : "a projectile";
	if (xKind == G->VR_ATT_DAGGER_)
	{
		ternary_77512 = qstr::a_laser_bolt.id ();
	}
	else
	{
		ternary_77512 = qstr::a_projectile.id ();
	}
	what = ternary_77512;
	// if(chance <= 0 || !targ.takedamage || !(targ.flags & FL_MONSTER) || targ == attacker)
	t0 = chance <= 0.0f;
	if (!QI (t0))
	{
		t1 = !E (targ)->takedamage;
	}
	t0 = (t0 || t1) || !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	if (t0 || (targ == attacker))
	{
		// return FALSE;
		return 0.0f;
	}
	// xDir = normalize(xDir);
	xDir = qbi::normalize (xDir);
	// if(VR_Decap_Allowed(targ) && VR_Decap_OnHead(targ, xAt, xDir))
	t0 = qc::VR_Decap_Allowed (targ);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Decap_OnHead (targ, xAt, xDir);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if((VR_Decap_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN) ||
		t0 = qc::VR_Decap_IsZombie (targ);
		t1 = xDamage < G->IID_ROCKETS_;
		t0 = t0 && t1;
		if (!QI (t0))
		{
			// !VR_Decap_Arm(targ, attacker, xAt, xDir * VR_DECAP_SHOT_SPEED, QVR_DECAP_LASER))
			t1 = !qc::VR_Decap_Arm (targ, attacker, xAt, xDir * G->VR_GRENSHOT_KNOCK_MIN_, G->IID_WETSUIT_);
		}
		if (t0 || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// vr_decap_chance = chance;
		G->vr_decap_chance = chance;
		// vr_decap_why = what;
		G->vr_decap_why = game::Str (what);
		// return TRUE;
		return G->TRUE_;
	}
	// if(!VR_Limb_Allowed(targ))
	t0 = qc::VR_Limb_Allowed (targ);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float bone = VR_Limb_At(targ, xAt);
	bone = qc::VR_Limb_At (targ, xAt);
	// if(bone < 0 || (VR_Limb_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN) ||
	t0 = bone < 0.0f;
	if (!QI (t0))
	{
		t1 = qc::VR_Limb_IsZombie (targ);
		t1 = t1 && (xDamage < G->IID_ROCKETS_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// !VR_Limb_Arm(targ, attacker, xAt, xDir * VR_DECAP_SHOT_SPEED, QVR_DECAP_LASER, bone))
		t1 = !qc::VR_Limb_Arm (targ, attacker, xAt, xDir * G->VR_GRENSHOT_KNOCK_MIN_, G->IID_WETSUIT_, bone);
	}
	if (t0 || t1)
	{
		// dprint(sprintf("limbs: no: %s at %s at %v, its limb %g\n", what, targ.classname, xAt, bone));
		bi::dprint (bi::sprintf (qstr::limbs_no_s_at_s_at, what, E (targ)->classname.bits (), xAt, bone));
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = chance;
	G->vr_decap_chance = chance;
	// vr_decap_why = strcat(what, " at a limb");
	G->vr_decap_why = game::Str (bi::strcat (Str (what), qstr::at_a_limb).id ());
	// return TRUE;
	return G->TRUE_;
}

// vr_limbs.qc:1219
float VR_Dismember_ThrownArm (Ent targ, Ent xThing, Ent by, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dismember_ThrownArm);
	bool t0;
	// if(VR_Decap_HeadThrownArm(targ, xThing, by, xDamage))
	t0 = qc::VR_Decap_HeadThrownArm (targ, xThing, by, xDamage) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Limb_ThrownArm(targ, xThing, by, xDamage);
	return qc::VR_Limb_ThrownArm (targ, xThing, by, xDamage);
}

// vr_limbs.qc:1228
float VR_Decap_QuadArm (Ent targ, Ent inflictor, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_QuadArm);
	bool t0;
	// if(VR_Decap_HeadQuadArm(targ, inflictor, attacker, xDamage))
	t0 = qc::VR_Decap_HeadQuadArm (targ, inflictor, attacker, xDamage) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Limb_QuadArm(targ, inflictor, attacker, xDamage);
	return qc::VR_Limb_QuadArm (targ, inflictor, attacker, xDamage);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_limb_wn ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_limb_wn (F (OFS_PARM0));
}
void ArrayGet_vr_limb_corpse_dmg ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_limb_corpse_dmg (F (OFS_PARM0));
}
void ArrayGet_vr_limb_bdmg ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_limb_bdmg (F (OFS_PARM0));
}
void VR_Limb_Bit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_Bit (F (OFS_PARM0));
}
void VR_Limb_IsZombie ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_IsZombie (Ent (I (OFS_PARM0)));
}
void VR_Limb_Allowed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_Allowed (Ent (I (OFS_PARM0)));
}
void VR_Limb_WearAllowed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_WearAllowed (Ent (I (OFS_PARM0)));
}
void VR_Limb_At ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_At (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Limb_Arm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_Arm (Ent (I (OFS_PARM0)),
	                                  Ent (I (OFS_PARM1)),
	                                  QV (OFS_PARM2),
	                                  QV (OFS_PARM3),
	                                  F (OFS_PARM4),
	                                  F (OFS_PARM5));
}
void VR_Limb_Throw ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Limb_Throw (Ent (I (OFS_PARM0)),
	                                    Str (I (OFS_PARM1)),
	                                    F (OFS_PARM2),
	                                    QV (OFS_PARM3),
	                                    QV (OFS_PARM4),
	                                    QV (OFS_PARM5),
	                                    QV (OFS_PARM6))
	                     .ofs ();
}
void VR_Limb_SetMass ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_SetMass (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Limb_EndFountainThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_EndFountainThink (game::self ());
	QCPP_DONEG ();
}
void VR_Limb_EndFountain ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_EndFountain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Limb_MakeRoom ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_MakeRoom ();
	QCPP_DONEG ();
}
void VR_Limb_Stump ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_Stump (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Limb_PopEffects ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_PopEffects (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Limb_Cut ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_Cut (Ent (I (OFS_PARM0)),
	                                  Ent (I (OFS_PARM1)),
	                                  QV (OFS_PARM2),
	                                  F (OFS_PARM3),
	                                  F (OFS_PARM4),
	                                  F (OFS_PARM5));
}
void VR_Limb_Killed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_Killed (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Limb_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_Blow (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Limb_CorpseBlow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_CorpseBlow (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Limb_PieceAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_PieceAt (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_Limb_WearPiece ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_WearPiece (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Limb_WearPellet ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_WearPellet (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Limb_WearHow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_WearHow (F (OFS_PARM0));
}
void VR_Limb_WearInto ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_WearInto (Ent (I (OFS_PARM0)),
	                                       Ent (I (OFS_PARM1)),
	                                       F (OFS_PARM2),
	                                       F (OFS_PARM3),
	                                       QV (OFS_PARM4),
	                                       F (OFS_PARM5),
	                                       F (OFS_PARM6),
	                                       Str (I (OFS_PARM7)));
}
void VR_Limb_CorpseWear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_CorpseWear (Ent (I (OFS_PARM0)),
	                                         Ent (I (OFS_PARM1)),
	                                         Ent (I (OFS_PARM2)),
	                                         F (OFS_PARM3),
	                                         F (OFS_PARM4));
}
void VR_Limb_Saw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_Saw (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Limb_RagdollPiece ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_RagdollPiece (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Limb_RagdollHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_RagdollHit (Ent (I (OFS_PARM0)),
	                                         Ent (I (OFS_PARM1)),
	                                         QV (OFS_PARM2),
	                                         QV (OFS_PARM3),
	                                         F (OFS_PARM4),
	                                         F (OFS_PARM5));
}
void VR_Limb_Thrown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_Thrown (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Limb_Pellet ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_Pellet (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Limb_BlastArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_BlastArm (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Limb_BoltArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_BoltArm (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Limb_ThrownArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_ThrownArm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Limb_QuadArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_QuadArm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Limb_TopJoints ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_TopJoints (Ent (I (OFS_PARM0)));
}
void VR_Limb_BlastPops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_BlastPops (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Limb_BlastKilled ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_BlastKilled (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Limb_GibAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_Limb_GibAll (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Limb_GibsWanted ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Limb_GibsWanted (game::self ());
}
void VR_Decap_Blow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Blow (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Decap_CorpseBlow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_CorpseBlow (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Decap_Saw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Saw (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Dismember_Thrown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dismember_Thrown (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Decap_Pellet ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_Pellet (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Decap_BlastArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_BlastArm (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Decap_BoltArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_BoltArm (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Decap_ProjArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_ProjArm (Ent (I (OFS_PARM0)),
	                                       Ent (I (OFS_PARM1)),
	                                       QV (OFS_PARM2),
	                                       QV (OFS_PARM3),
	                                       F (OFS_PARM4),
	                                       F (OFS_PARM5));
}
void VR_Dismember_ThrownArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dismember_ThrownArm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Decap_QuadArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_QuadArm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
} // namespace qct
