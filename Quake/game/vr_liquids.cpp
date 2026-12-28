// vr_liquids.cpp -- the game code of QuakeC's vr_liquids.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/vr_liquids.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int vr_liquid_next = 2591;
constexpr int vr_liquid_air = 2593;
constexpr int flags = 76;
constexpr int takedamage = 59;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Liquid_Is = 3851;
constexpr int VR_Liquid_IsWet = 3852;
constexpr int VR_Liquid_WetAt = 3853;
constexpr int VR_Liquid_Touches = 3854;
constexpr int VR_Liquid_AtFeet = 3855;
constexpr int VR_Liquid_BurnDamage = 3856;
constexpr int VR_Liquid_BurnEvery = 3857;
constexpr int VR_Liquid_LandDamage = 3858;
constexpr int VR_Liquid_Level = 3859;
constexpr int VR_Liquid_Immune = 3860;
constexpr int VR_Liquid_BurnEffect = 3861;
constexpr int VR_Liquid_Monster = 3862;
constexpr int VR_Liquids_Frame = 3863;
constexpr int VR_AirSupply = 3864;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm lava {55304}; // "lava"
constexpr game::StrImm liquid_s_drowned_for_g_health {58487}; // "liquid: %s drowned for %g, health %g\n"
constexpr game::StrImm liquid_s_in_s_level_g {58488}; // "liquid: %s in %s (level %g) not burnt (vr_enemy_liquid_da..."
constexpr game::StrImm liquid_s_in_s_level_g_2 {58490}; // "liquid: %s in %s (level %g) burnt for %g at %g s, health ..."
constexpr game::StrImm monster_armagon {53658}; // "monster_armagon"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_oldone {53858}; // "monster_oldone"
constexpr game::StrImm monster_oldone_new {53860}; // "monster_oldone_new"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm player_inlava_wav {56565}; // "player/inlava.wav"
constexpr game::StrImm player_slimbrn2_wav {56567}; // "player/slimbrn2.wav"
constexpr game::StrImm slime {58489}; // "slime"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_liquids.qc:50
float VR_Liquid_Is (float xContents)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Is);
	// float(float xContents) VR_Liquid_Is = { return xContents <= CONTENT_WATER && xContents >= CONTENT_LAVA; };
	return (xContents <= qk::CONTENT_WATER) && (xContents >= qk::CONTENT_LAVA);
}

// vr_liquids.qc:53
float VR_Liquid_IsWet (float xContents)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_IsWet);
	// float(float xContents) VR_Liquid_IsWet = { return xContents == CONTENT_WATER || xContents == CONTENT_SLIME; };
	return (xContents == qk::CONTENT_WATER) || (xContents == qk::CONTENT_SLIME);
}

// vr_liquids.qc:56
float VR_Liquid_WetAt (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_WetAt);
	// float(vector p) VR_Liquid_WetAt = { return VR_Liquid_IsWet(pointcontents(p)); };
	return qc::VR_Liquid_IsWet (bi::pointcontents (p));
}

// vr_liquids.qc:61
float VR_Liquid_Touches (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Touches);
	if ((float)((int)E (e)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		return (E (e)->waterlevel >= 1.0f) && qc::VR_Liquid_Is (E (e)->watertype);
	}
	glm::vec3 mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	if (qc::VR_Liquid_Is (bi::pointcontents (mid)) != 0.0f)
	{
		return 1.0f;
	}
	mid.z = E (e)->absmin.z + 2.0f;
	return qc::VR_Liquid_Is (bi::pointcontents (mid));
}

// vr_liquids.qc:76
float VR_Liquid_AtFeet (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_AtFeet);
	// float(entity e) VR_Liquid_AtFeet = { return pointcontents(e.origin + '0 0 1' * (e.mins_z + 1)); };
	return bi::pointcontents (E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (e)->mins.z + 1.0f)));
}

// vr_liquids.qc:81
float VR_Liquid_BurnDamage (float xKind, float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_BurnDamage);
	if (xKind == qk::CONTENT_LAVA)
	{
		return 10.0f * xLevel;
	}
	if (xKind == qk::CONTENT_SLIME)
	{
		return 4.0f * xLevel;
	}
	return 0.0f;
}

// vr_liquids.qc:86
float VR_Liquid_BurnEvery (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_BurnEvery);
	float ternary;
	// float(float xKind) VR_Liquid_BurnEvery = { return xKind == CONTENT_LAVA ? 0.2 : 1; };
	if (xKind == qk::CONTENT_LAVA)
	{
		ternary = 0.200000003f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_liquids.qc:90
float VR_Liquid_LandDamage (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_LandDamage);
	if (xKind == qk::CONTENT_LAVA)
	{
		return 100.0f;
	}
	if (xKind == qk::CONTENT_SLIME)
	{
		return 30.0f;
	}
	return 0.0f;
}

// vr_liquids.qc:101
float VR_Liquid_Level (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Level);
	if (bi::isragdoll (e) != 0.0f)
	{
		glm::vec3 head = bi::ragdollcut (e, 6.0f);
		float headContents = bi::pointcontents (head);
		if ((headContents <= qk::CONTENT_WATER) && (headContents >= qk::CONTENT_LAVA))
		{
			G->vr_liquid_type = headContents;
			return 3.0f;
		}
	}
	glm::vec3 p = E (e)->origin;
	p.z = (E (e)->origin.z + E (e)->mins.z) + 1.0f;
	float c = bi::pointcontents (p);
	if ((c != qk::CONTENT_WATER) && (c != qk::CONTENT_SLIME) && (c != qk::CONTENT_LAVA))
	{
		G->vr_liquid_type = qk::CONTENT_EMPTY;
		return 0.0f;
	}
	G->vr_liquid_type = c;
	p.z = E (e)->origin.z + ((E (e)->mins.z + E (e)->maxs.z) * 0.5f);
	c = bi::pointcontents (p);
	if ((c > qk::CONTENT_WATER) || (c < qk::CONTENT_LAVA))
	{
		return 1.0f;
	}
	if (bi::isragdoll (e) != 0.0f)
	{
		p = bi::ragdollcut (e, 6.0f);
	}
	else if (E (e)->view_ofs.z > 0.0f)
	{
		p.z = E (e)->origin.z + E (e)->view_ofs.z;
	}
	else
	{
		p.z = (E (e)->origin.z + E (e)->mins.z) + ((E (e)->maxs.z - E (e)->mins.z) * 0.75f);
	}
	c = bi::pointcontents (p);
	if ((c > qk::CONTENT_WATER) || (c < qk::CONTENT_LAVA))
	{
		return 2.0f;
	}
	return 3.0f;
}

// vr_liquids.qc:153
float VR_Liquid_Immune (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Immune);
	if ((float)((int)E (e)->flags & (int)qk::FL_SWIM) != 0.0f)
	{
		return 1.0f;
	}
	if ((QCPP_SEQ (E (e)->classname, qstr::monster_boss) || QCPP_SEQ (E (e)->classname, qstr::monster_oldone) ||
	     QCPP_SEQ (E (e)->classname, qstr::monster_oldone_new) || QCPP_SEQ (E (e)->classname, qstr::monster_armagon) ||
	     QCPP_SEQ (E (e)->classname, qstr::monster_dragon) || QCPP_SEQ (E (e)->classname, qstr::monster_lava_man)) ||
	    qc::VR_IsDummy (e))
	{
		return 1.0f;
	}
	float t0 = qc::MG3_Campaign ();
	int t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (e)->spawnflags & (int)16384.0f));
	}
	if (t0 && QF (t1) && (float)((int)E (e)->flags & (int)qk::FL_MONSTER))
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_liquids.qc:174
void VR_Liquid_BurnEffect (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_BurnEffect);
	glm::vec3 top = E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (e)->maxs.z + 8.0f));
	glm::vec3 at = bi::liquidentry (top, E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (e)->mins.z));
	if (qveq (at, top))
	{
		at = E (e)->origin;
	}
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
	v0 = (v0 * E (e)->maxs.x) * 0.600000024f;
	glm::vec3 v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
	glm::vec3 r = v0 + ((v1 * E (e)->maxs.y) * 0.600000024f);
	// embers (the lava nails' sparkles)
	bi::particle2 (at + r, glm::vec3 (0.0f, 0.0f, 1.0f), qk::QVR_PARTICLE_PRESET_LAVASPIKE, 6.0f);
	bi::particle2 (at + r, glm::vec3 (0.0f, 0.0f, 1.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 4.0f);
}

// vr_liquids.qc:188
void VR_Liquid_Monster (Ent e, float hurt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Monster);
	float dmg;
	e.set (&qfields::vr_liquid_next, G->time + qk::VR_LIQUID_LOOK);
	if (E (e)->health <= 0.0f)
	{
		return;
	}
	if (qc::VR_Liquid_Immune (e) != 0.0f)
	{
		return;
	}
	float level = qc::VR_Liquid_Level (e);
	if (qc::VR_Liquid_IsWet (G->vr_liquid_type) != 0.0f)
	{
		// (wet: the status component, vr_status.qc)
		qc::VR_Status_Soak (e, level);
	}
	float kind = G->vr_liquid_type;
	if (((kind == qk::CONTENT_WATER) && (level == 3.0f)) && hurt)
	{
		if (!QI (E (e)->vr_liquid_air))
		{
			QSETF (e, fld::vr_liquid_air, 261226, G->time + 12.0f);
			e.set (&qfields::vr_liquid_dmg, 2.0f);
		}
		if ((G->time >= E (e)->vr_liquid_air) && (G->time >= E (e)->vr_liquid_drown))
		{
			e.set (&qfields::vr_liquid_drown, G->time + 1.0f);
			if (qc::VR_Knockdown_Drown (e) != 0.0f)
			{
				e.set (&qfields::vr_liquid_in, kind);
				return;
			}
			e.set (&qfields::vr_liquid_dmg, qbi::min_ (15.0f, E (e)->vr_liquid_dmg + 2.0f));
			float drownDamage = QCPP_SEQ (E (e)->classname, qstr::monster_zombie) ? E (e)->health + 40.0f : E (e)->vr_liquid_dmg;
			qc::T_Damage (e, G->world, G->world, drownDamage);
			bi::dprint (
			    bi::sprintf (qstr::liquid_s_drowned_for_g_health, E (e)->classname.bits (), E (e)->vr_liquid_dmg, E (e)->health));
		}
		e.set (&qfields::vr_liquid_in, kind);
		return;
	}
	e.set (&qfields::vr_liquid_air, 0.0f);
	e.set (&qfields::vr_liquid_dmg, 0.0f);
	if ((kind != qk::CONTENT_SLIME) && (kind != qk::CONTENT_LAVA))
	{
		e.set (&qfields::vr_liquid_in, kind);
		return;
	}
	if (!QI (hurt))
	{
		e.set (&qfields::vr_liquid_in, 0.0f);
		e.set (&qfields::vr_liquid_next, G->time + 1.0f);
		bi::dprint (bi::sprintf (qstr::liquid_s_in_s_level_g,
		                         E (e)->classname.bits (),
		                         kind == qk::CONTENT_LAVA ? qstr::lava.id () : qstr::slime.id (),
		                         level,
		                         G->time,
		                         E (e)->health));
		return;
	}
	if (E (e)->vr_liquid_in != kind)
	{
		e.set (&qfields::vr_liquid_in, kind);
		if (kind == qk::CONTENT_LAVA)
		{
			qc::sound (e, qk::CHAN_BODY, qstr::player_inlava_wav, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (e, qk::CHAN_BODY, qstr::player_slimbrn2_wav, 1.0f, qk::ATTN_NORM);
		}
	}
	if (kind == qk::CONTENT_LAVA)
	{
		F (OFS_RETURN) = qc::VR_Liquid_BurnEvery (kind);
		QSETF (e, fld::vr_liquid_next, 261334, G->time + F (OFS_RETURN));
		dmg = qc::VR_Liquid_BurnDamage (kind, level);
		if ((E (e)->health > 0.0f) && QCPP_SEQ (E (e)->classname, qstr::monster_zombie))
		{
			// burnt up: a zombie only dies of a hit its size (zombie_pain)
			dmg = E (e)->health + 40.0f;
		}
		qc::VR_Liquid_BurnEffect (e);
	}
	else
	{
		float t90 = qc::VR_Liquid_BurnEvery (kind);
		e.set (&qfields::vr_liquid_next, G->time + t90);
		dmg = qc::VR_Liquid_BurnDamage (kind, level);
	}
	qc::T_Damage (e, G->world, G->world, dmg);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::liquid_s_in_s_level_g_2,
		                         E (e)->classname.bits (),
		                         kind == qk::CONTENT_LAVA ? qstr::lava.id () : qstr::slime.id (),
		                         level,
		                         dmg,
		                         G->time,
		                         E (e)->health));
	}
}

// vr_liquids.qc:290
void VR_Liquids_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquids_Frame);
	float hurt = qbi::cvar_hget (G->cvarh_vr_enemy_liquid_damage);
	if (!hurt && !qbi::cvar_hget (G->cvarh_vr_debug_shots))
	{
		return;
	}
	// live order, interval/eligibility gates in the engine (vr_builtins.cpp)
	int e = bi::findflagsdue (G->world, fld::flags, qk::FL_MONSTER, fld::vr_liquid_next, G->time, fld::takedamage).ofs ();
	while (frame.turn () && e)
	{
		qc::VR_Liquid_Monster (Ent (e), hurt);
		e = bi::findflagsdue (Ent (e), fld::flags, qk::FL_MONSTER, fld::vr_liquid_next, G->time, fld::takedamage).ofs ();
	}
}

// vr_liquids.qc:311
float VR_AirSupply ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AirSupply);
	float scale = qbi::cvar_hget (G->cvarh_vr_air_supply);
	if (scale < 1.0f)
	{
		scale = 1.0f;
	}
	if (scale > 4.0f)
	{
		scale = 4.0f;
	}
	return 12.0f * scale;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
