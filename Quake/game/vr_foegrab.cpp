// vr_foegrab.cpp -- the game code of QuakeC's vr_foegrab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr_foegrab_notice.h"
#include "decls/base.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "console.h"
#include "q_items.h"
#include "../vr/cvars/vr_cvars_foegrab.hpp"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "decls/vr_stealth.h"
#include "gview/vr_foegrab.h"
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
constexpr int VR_FoeGrab_Size = 2239;
constexpr int VR_FoeGrab_Strength = 2240;
constexpr int VR_FoeGrab_Taken = 2241;
constexpr int VR_FoeGrab_Released = 2242;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_super_wrath {53774}; // "monster_super_wrath"
constexpr game::StrImm touched_held {56401}; // "touched (held)"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_foegrab.qc:15
float VR_FoeGrab_Size (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Size);
	float mass;
	int c;
	// string c = m.classname;
	c = E (m)->classname.id ();
	// if(c == "monster_shalrath" || c == "monster_super_wrath")
	if (QCPP_SEQ (c, qstr::monster_shalrath) || QCPP_SEQ (c, qstr::monster_super_wrath))
	{
		// return 2; // (a vore stands as tall as an ogre, and roots itself)
		return 2.0f;
	}
	// float mass = VR_Grapple_MonsterMass(m);
	mass = qc::VR_Grapple_MonsterMass (m);
	// if(mass <= 150)
	if (mass <= 150.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(mass <= 300)
	if (mass <= 300.0f)
	{
		// return 1;
		return 1.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_foegrab.qc:34
float VR_FoeGrab_Strength (Ent m, float, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Strength);
	float s, own, light, heavy, size, ternary, ternary_77508, t0;
	// float own = monstergroupget(m, MGP_HOLD); // (its monster group's, Combat > Monster Groups; below 0: as below)
	own = bi::monstergroupget (m, qk::MGP_HOLD);
	// if(own >= 0)
	if (own >= 0.0f)
	{
		// s = own;
		s = own;
		// else if(cvar_hget(cvarh_vr_foegrab_by_mass))
	}
	else
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_foegrab_by_mass) != 0.0f;
		if (QI (t0))
		{
			// float light = cvar_hget(cvarh_vr_foegrab_mass_light);
			light = qbi::cvar_hget (G->cvarh_vr_foegrab_mass_light);
			// float heavy = max(light + 1, cvar_hget(cvarh_vr_foegrab_mass_heavy));
			t0 = light + 1.0f;
			heavy = qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_foegrab_mass_heavy));
			// s = (heavy - VR_Grapple_MonsterMass(m)) / (heavy - light);
			t0 = heavy - qc::VR_Grapple_MonsterMass (m);
			s = t0 / (heavy - light);
			// else
			// float size = VR_FoeGrab_Size(m);
		}
		else
		{
			size = qc::VR_FoeGrab_Size (m);
			// s = size == 0 ? cvar_hget(cvarh_vr_foegrab_strength_small) :
			if (size == 0.0f)
			{
				t0 = qbi::cvar_hget (G->cvarh_vr_foegrab_strength_small);
				ternary = t0;
				// (size == 1 ? cvar_hget(cvarh_vr_foegrab_strength_medium) : cvar_hget(cvarh_vr_foegrab_strength_large));
			}
			else
			{
				if (size == 1.0f)
				{
					t0 = qbi::cvar_hget (G->cvarh_vr_foegrab_strength_medium);
					ternary_77508 = t0;
				}
				else
				{
					ternary_77508 = qbi::cvar_hget (G->cvarh_vr_foegrab_strength_large);
				}
				ternary = ternary_77508;
			}
			s = ternary;
			// return min(1, max(0, s));
		}
	}
	return qbi::min_ (1.0f, qbi::max_ (0.0f, s));
}

// vr_foegrab.qc:59
// A hand on a limb is direct contact, including when a second player picks up a
// downed monster. Preserve an existing fight, a dummy and a charmed ally.
void noticeHolder (Ent m, Ent player)
{
	QCPP_VM ();
	if (!m || !player || m->health <= 0.f || player->health <= 0.f || m->enemy != G->world || m->charmed ||
	    qc::VR_IsDummy (m) || (!m->th_run.bits () && !qc::VR_Stealth_AD (m)))
		return;
	if (qc::VR_Stealth_Applies (m))
		qc::VR_Stealth_Log (m, qstr::touched_held);
	if (qvr::vr_foegrab_debug.value)
		Con_Printf ("foegrab: waking %d on contact with player %d\n", NUM_FOR_EDICT (m.ed ()), NUM_FOR_EDICT (player.ed ()));
	// Use the usual alert for a visible player. Direct contact still gives away a
	// hidden grabber to this monster, without relaying the sighting. AD's normal
	// alert replaces think, so also keep the local path on a downed AD enemy.
	const bool ad = qc::VR_Stealth_AD (m) != 0.f;
	if (((int)player->flags & FL_NOTARGET) == 0 && !((int)player->items & IT_INVISIBILITY) && !(ad && m->vr_knockdown))
	{
		qc::VR_Stealth_Spot (m, player);
		return;
	}
	// Never flip the player's flag or broadcast a sight/stealth alert to other
	// monsters. HuntTarget already preserves a knockdown's think and recovery.
	const game::SelfScope asMonster (m);
	m.set (&qfields::enemy, player);
	m.set (&qfields::stl_state, 0.f);
	m.set (&qfields::stl_meter, 0.f);
	m.set (&qfields::stl_relay, 0.f);
	if (ad)
	{
		qc::ad_monster_sightsound (m);
		if (!m->vr_knockdown)
			qc::ad_HuntTarget (m);
		return;
	}
	qc::SightSound (m);
	qc::HuntTarget (m);
}

float VR_FoeGrab_Taken (Ent m, float xHand, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Taken);
	qc::VR_Haptic_GrabFoe (xHand);
	noticeHolder (m, G->self);
	return 0.f;
}

// vr_foegrab.qc:75
float VR_FoeGrab_Released (Ent, float xHand, float xWhy)
{
	const FnFrame frame (fnum::VR_FoeGrab_Released);
	// if(xWhy == 1 || xWhy == 2)
	if ((xWhy == 1.0f) || (xWhy == 2.0f))
	{
		// VR_Haptic_FoeTorn(xHand); // torn from the hand
		qc::VR_Haptic_FoeTorn (xHand);
		// return 0;
		return 0.0f;
	}
	// else if(xWhy == 4 || xWhy == 5)
	if ((xWhy == 4.0f) || (xWhy == 5.0f))
	{
		// VR_Haptic_FoeDown(xHand); // thrown down
		qc::VR_Haptic_FoeDown (xHand);
	}
	// return 0;
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FoeGrab_Size ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_Size (Ent (I (OFS_PARM0)));
}
void VR_FoeGrab_Strength ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_Strength (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FoeGrab_Taken ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_Taken (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FoeGrab_Released ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_Released (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct
