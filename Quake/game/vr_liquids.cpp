// vr_liquids.cpp -- the game code of QuakeC's vr_liquids.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_liquid_next = 2591;
constexpr int vr_liquid_air = 2593;
constexpr int flags = 76;
constexpr int takedamage = 59;
} // namespace fld
namespace qb
{
} // namespace qb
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
	return (xContents <= G->CONTENT_WATER_) && (xContents >= G->CONTENT_LAVA_);
}

// vr_liquids.qc:53
float VR_Liquid_IsWet (float xContents)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_IsWet);
	// float(float xContents) VR_Liquid_IsWet = { return xContents == CONTENT_WATER || xContents == CONTENT_SLIME; };
	return (xContents == G->CONTENT_WATER_) || (xContents == G->CONTENT_SLIME_);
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
	float t0;
	glm::vec3 mid;
	// if(e.flags & FL_CLIENT)
	if ((float)((int)E (e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return e.waterlevel >= 1 && VR_Liquid_Is(e.watertype);
		t0 = E (e)->waterlevel >= 1.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Liquid_Is (E (e)->watertype);
		}
		return t0 && F (OFS_RETURN);
	}
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// if(VR_Liquid_Is(pointcontents(mid)))
	t0 = qc::VR_Liquid_Is (bi::pointcontents (mid)) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// mid_z = e.absmin_z + 2;
	mid.z = E (e)->absmin.z + 2.0f;
	// return VR_Liquid_Is(pointcontents(mid));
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
	// if(xKind == CONTENT_LAVA) return 10 * xLevel;
	if (xKind == G->CONTENT_LAVA_)
	{
		return 10.0f * xLevel;
	}
	// if(xKind == CONTENT_SLIME) return 4 * xLevel;
	if (xKind == G->CONTENT_SLIME_)
	{
		return 4.0f * xLevel;
	}
	// return 0;
	return 0.0f;
}

// vr_liquids.qc:86
float VR_Liquid_BurnEvery (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_BurnEvery);
	float ternary;
	// float(float xKind) VR_Liquid_BurnEvery = { return xKind == CONTENT_LAVA ? 0.2 : 1; };
	if (xKind == G->CONTENT_LAVA_)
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
	// if(xKind == CONTENT_LAVA) return 100;
	if (xKind == G->CONTENT_LAVA_)
	{
		return 100.0f;
	}
	// if(xKind == CONTENT_SLIME) return 30;
	if (xKind == G->CONTENT_SLIME_)
	{
		return 30.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_liquids.qc:101
float VR_Liquid_Level (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Level);
	float headContents, c, t1;
	glm::vec3 head, p;
	// if(isragdoll(e))
	t1 = bi::isragdoll (e) != 0.0f;
	if (QI (t1))
	{
		// vector head = ragdollcut(e, 6);
		head = bi::ragdollcut (e, 6.0f);
		// float headContents = pointcontents(head);
		headContents = bi::pointcontents (head);
		// if(headContents <= CONTENT_WATER && headContents >= CONTENT_LAVA)
		if ((headContents <= G->CONTENT_WATER_) && (headContents >= G->CONTENT_LAVA_))
		{
			// vr_liquid_type = headContents;
			G->vr_liquid_type = headContents;
			// return 3;
			return 3.0f;
		}
		// vector p = e.origin;
	}
	p = E (e)->origin;
	// p_z = e.origin_z + e.mins_z + 1;
	p.z = (E (e)->origin.z + E (e)->mins.z) + 1.0f;
	// float c = pointcontents(p);
	c = bi::pointcontents (p);
	// if(c != CONTENT_WATER && c != CONTENT_SLIME && c != CONTENT_LAVA)
	t1 = (c != G->CONTENT_WATER_) && (c != G->CONTENT_SLIME_);
	if (t1 && (c != G->CONTENT_LAVA_))
	{
		// vr_liquid_type = CONTENT_EMPTY;
		G->vr_liquid_type = G->MGH_HORDE_SQUAD_CAT_ERROR_;
		// return 0;
		return 0.0f;
	}
	// vr_liquid_type = c;
	G->vr_liquid_type = c;
	// p_z = e.origin_z + (e.mins_z + e.maxs_z) * 0.5;
	p.z = E (e)->origin.z + ((E (e)->mins.z + E (e)->maxs.z) * 0.5f);
	// c = pointcontents(p);
	c = bi::pointcontents (p);
	// if(c > CONTENT_WATER || c < CONTENT_LAVA)
	if ((c > G->CONTENT_WATER_) || (c < G->CONTENT_LAVA_))
	{
		// return 1;
		return 1.0f;
	}
	// if(isragdoll(e))
	t1 = bi::isragdoll (e) != 0.0f;
	if (QI (t1))
	{
		// p = ragdollcut(e, 6);
		p = bi::ragdollcut (e, 6.0f);
		// else if(e.view_ofs_z > 0)
	}
	else if (E (e)->view_ofs.z > 0.0f)
	{
		// p_z = e.origin_z + e.view_ofs_z;
		p.z = E (e)->origin.z + E (e)->view_ofs.z;
		// else
		// p_z = e.origin_z + e.mins_z + (e.maxs_z - e.mins_z) * 0.75;
	}
	else
	{
		t1 = E (e)->origin.z + E (e)->mins.z;
		p.z = t1 + ((E (e)->maxs.z - E (e)->mins.z) * 0.75f);
		// c = pointcontents(p);
	}
	c = bi::pointcontents (p);
	// if(c > CONTENT_WATER || c < CONTENT_LAVA)
	if ((c > G->CONTENT_WATER_) || (c < G->CONTENT_LAVA_))
	{
		// return 2;
		return 2.0f;
	}
	// return 3;
	return 3.0f;
}

// vr_liquids.qc:153
float VR_Liquid_Immune (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Immune);
	float t0;
	int t1 = I (83838); // (read before written on a path: the VM's slot)
	// if(e.flags & FL_SWIM)
	if ((float)((int)E (e)->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(e.classname == "monster_boss" || e.classname == "monster_oldone" || e.classname == "monster_oldone_new" || e.classname == "monster_armagon" ||
	t0 = QCPP_SEQ (E (e)->classname, qstr::monster_boss);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_oldone));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_oldone_new));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_armagon));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// e.classname == "monster_dragon" || e.classname == "monster_lava_man" || VR_IsDummy(e))
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_dragon));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_lava_man));
	}
	if ((t0 || QF (t1)) || qc::VR_IsDummy (e))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(MG3_Campaign() && (e.spawnflags & 16384) && (e.flags & FL_MONSTER))
	t0 = qc::MG3_Campaign ();
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (e)->spawnflags & (int)16384.0f));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (e)->flags & (int)G->FL_MONSTER_));
	}
	if (t0 && QF (t1))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_liquids.qc:174
void VR_Liquid_BurnEffect (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_BurnEffect);
	glm::vec3 top, at, r, v0, v1;
	// vector top = e.origin + '0 0 1' * (e.maxs_z + 8);
	top = E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (e)->maxs.z + 8.0f));
	// vector at = liquidentry(top, e.origin + '0 0 1' * e.mins_z);
	at = bi::liquidentry (top, E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (e)->mins.z));
	// if(at == top)
	if (qveq (at, top))
	{
		// at = e.origin;
		at = E (e)->origin;
	}
	// vector r = '1 0 0' * crandom() * e.maxs_x * 0.6 + '0 1 0' * crandom() * e.maxs_y * 0.6;
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
	v0 = (v0 * E (e)->maxs.x) * 0.600000024f;
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
	r = v0 + ((v1 * E (e)->maxs.y) * 0.600000024f);
	// particle2(at + r, '0 0 1', QVR_PARTICLE_PRESET_LAVASPIKE, 6); // embers (the lava nails' sparkles)
	bi::particle2 (at + r, glm::vec3 (0.0f, 0.0f, 1.0f), G->MOVETYPE_BOUNCE_, 6.0f);
	// particle2(at + r, '0 0 1', QVR_PARTICLE_PRESET_SMOKE, 4);
	bi::particle2 (at + r, glm::vec3 (0.0f, 0.0f, 1.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 4.0f);
	// };
}

// vr_liquids.qc:188
void VR_Liquid_Monster (Ent e, float hurt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquid_Monster);
	float level, kind, drownDamage, ternary, dmg, t0;
	int ternary_77505, ternary_77507, t1;
	// e.vr_liquid_next = time + VR_LIQUID_LOOK;
	e.set (&qfields::vr_liquid_next, G->time + G->VR_MELEE_RELOAD_FROM_);
	// if(e.health <= 0)
	if (E (e)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(VR_Liquid_Immune(e))
	t0 = qc::VR_Liquid_Immune (e) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// float level = VR_Liquid_Level(e);
	level = qc::VR_Liquid_Level (e);
	// if(VR_Liquid_IsWet(vr_liquid_type))
	t0 = qc::VR_Liquid_IsWet (G->vr_liquid_type) != 0.0f;
	if (QI (t0))
	{
		// VR_Status_Soak(e, level); // (wet: the status component, vr_status.qc)
		qc::VR_Status_Soak (e, level);
	}
	// float kind = vr_liquid_type;
	kind = G->vr_liquid_type;
	// if(kind == CONTENT_WATER && level == 3 && hurt)
	t1 = QI (level == 3.0f);
	if (((kind == G->CONTENT_WATER_) && QF (t1)) && hurt)
	{
		// if(!e.vr_liquid_air)
		if (!QI (E (e)->vr_liquid_air))
		{
			// e.vr_liquid_air = time + 12;
			t1 = QCPP_ADDRESS (e, fld::vr_liquid_air, 261226);
			QCPP_STOREP (t1, QI (G->time + 12.0f));
			// e.vr_liquid_dmg = 2;
			e.set (&qfields::vr_liquid_dmg, 2.0f);
		}
		// if(time >= e.vr_liquid_air && time >= e.vr_liquid_drown)
		t0 = G->time >= E (e)->vr_liquid_air;
		if (QI (t0))
		{
			t1 = QI (G->time >= E (e)->vr_liquid_drown);
		}
		if (t0 && QF (t1))
		{
			// e.vr_liquid_drown = time + 1;
			e.set (&qfields::vr_liquid_drown, G->time + 1.0f);
			// if(VR_Knockdown_Drown(e))
			t0 = qc::VR_Knockdown_Drown (e) != 0.0f;
			if (QI (t0))
			{
				// e.vr_liquid_in = kind;
				e.set (&qfields::vr_liquid_in, kind);
				// return;
				return;
			}
			// e.vr_liquid_dmg = min(15, e.vr_liquid_dmg + 2);
			e.set (&qfields::vr_liquid_dmg, qbi::min_ (15.0f, E (e)->vr_liquid_dmg + 2.0f));
			// float drownDamage = e.classname == "monster_zombie" ? e.health + 40 : e.vr_liquid_dmg;
			if (QCPP_SEQ (E (e)->classname, qstr::monster_zombie))
			{
				ternary = E (e)->health + 40.0f;
			}
			else
			{
				ternary = E (e)->vr_liquid_dmg;
			}
			drownDamage = ternary;
			// T_Damage(e, world, world, drownDamage);
			qc::T_Damage (e, G->world, G->world, drownDamage);
			// dprint(sprintf("liquid: %s drowned for %g, health %g\n", e.classname, e.vr_liquid_dmg, e.health));
			bi::dprint (
			    bi::sprintf (qstr::liquid_s_drowned_for_g_health, E (e)->classname.bits (), E (e)->vr_liquid_dmg, E (e)->health));
		}
		// e.vr_liquid_in = kind;
		e.set (&qfields::vr_liquid_in, kind);
		// return;
		return;
	}
	// e.vr_liquid_air = 0;
	e.set (&qfields::vr_liquid_air, 0.0f);
	// e.vr_liquid_dmg = 0;
	e.set (&qfields::vr_liquid_dmg, 0.0f);
	// if(kind != CONTENT_SLIME && kind != CONTENT_LAVA)
	if ((kind != G->CONTENT_SLIME_) && (kind != G->CONTENT_LAVA_))
	{
		// e.vr_liquid_in = kind;
		e.set (&qfields::vr_liquid_in, kind);
		// return;
		return;
	}
	// if(!hurt)
	if (!QI (hurt))
	{
		// e.vr_liquid_in = 0;
		e.set (&qfields::vr_liquid_in, 0.0f);
		// e.vr_liquid_next = time + 1;
		e.set (&qfields::vr_liquid_next, G->time + 1.0f);
		// e.classname, kind == CONTENT_LAVA ? "lava" : "slime", level, time, e.health));
		if (kind == G->CONTENT_LAVA_)
		{
			ternary_77505 = qstr::lava.id ();
		}
		else
		{
			ternary_77505 = qstr::slime.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::liquid_s_in_s_level_g, E (e)->classname.bits (), ternary_77505, level, G->time, E (e)->health));
		// return;
		return;
	}
	// if(e.vr_liquid_in != kind)
	if (E (e)->vr_liquid_in != kind)
	{
		// e.vr_liquid_in = kind;
		e.set (&qfields::vr_liquid_in, kind);
		// if(kind == CONTENT_LAVA)
		if (kind == G->CONTENT_LAVA_)
		{
			// sound(e, CHAN_BODY, "player/inlava.wav", 1, ATTN_NORM);
			qc::sound (e, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_inlava_wav, 1.0f, G->TRUE_);
			// else
			// sound(e, CHAN_BODY, "player/slimbrn2.wav", 1, ATTN_NORM);
		}
		else
		{
			qc::sound (e, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_slimbrn2_wav, 1.0f, G->TRUE_);
			// if(kind == CONTENT_LAVA)
		}
	}
	if (kind == G->CONTENT_LAVA_)
	{
		// e.vr_liquid_next = time + VR_Liquid_BurnEvery(kind);
		F (OFS_RETURN) = qc::VR_Liquid_BurnEvery (kind);
		t1 = QCPP_ADDRESS (e, fld::vr_liquid_next, 261334);
		QCPP_STOREP (t1, QI (G->time + F (OFS_RETURN)));
		// dmg = VR_Liquid_BurnDamage(kind, level);
		dmg = qc::VR_Liquid_BurnDamage (kind, level);
		// if(e.health > 0 && e.classname == "monster_zombie")
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_zombie));
		}
		if (t0 && QF (t1))
		{
			// dmg = e.health + 40; // burnt up: a zombie only dies of a hit its size (zombie_pain)
			dmg = E (e)->health + 40.0f;
		}
		// VR_Liquid_BurnEffect(e);
		qc::VR_Liquid_BurnEffect (e);
		// else
		// e.vr_liquid_next = time + VR_Liquid_BurnEvery(kind);
	}
	else
	{
		F (OFS_RETURN) = qc::VR_Liquid_BurnEvery (kind);
		e.set (&qfields::vr_liquid_next, G->time + F (OFS_RETURN));
		// dmg = VR_Liquid_BurnDamage(kind, level);
		dmg = qc::VR_Liquid_BurnDamage (kind, level);
		// T_Damage(e, world, world, dmg);
	}
	qc::T_Damage (e, G->world, G->world, dmg);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// kind == CONTENT_LAVA ? "lava" : "slime", level, dmg, time, e.health));
		if (kind == G->CONTENT_LAVA_)
		{
			ternary_77507 = qstr::lava.id ();
		}
		else
		{
			ternary_77507 = qstr::slime.id ();
		}
		bi::dprint (bi::sprintf (qstr::liquid_s_in_s_level_g_2,
		                         E (e)->classname.bits (),
		                         ternary_77507,
		                         level,
		                         dmg,
		                         G->time,
		                         E (e)->health));
	}
	// };
}

// vr_liquids.qc:290
void VR_Liquids_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Liquids_Frame);
	float hurt;
	int e;
	// float hurt = cvar_hget(cvarh_vr_enemy_liquid_damage);
	hurt = qbi::cvar_hget (G->cvarh_vr_enemy_liquid_damage);
	// if(!hurt && !cvar_hget(cvarh_vr_debug_shots))
	if (!hurt && !qbi::cvar_hget (G->cvarh_vr_debug_shots))
	{
		// return;
		return;
	}
	// entity e = findflagsdue(world, flags, FL_MONSTER, vr_liquid_next, time, takedamage); // live order, interval/eligibility gates in the engine (vr_builtins.cpp)
	e = bi::findflagsdue (G->world, fld::flags, G->FL_MONSTER_, fld::vr_liquid_next, G->time, fld::takedamage).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// VR_Liquid_Monster(e, hurt);
		qc::VR_Liquid_Monster (Ent (e), hurt);
		// e = findflagsdue(e, flags, FL_MONSTER, vr_liquid_next, time, takedamage);
		e = bi::findflagsdue (Ent (e), fld::flags, G->FL_MONSTER_, fld::vr_liquid_next, G->time, fld::takedamage).ofs ();
	}
	// }
	// };
}

// vr_liquids.qc:311
float VR_AirSupply ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AirSupply);
	float scale;
	// local float scale = cvar_hget(cvarh_vr_air_supply);
	scale = qbi::cvar_hget (G->cvarh_vr_air_supply);
	// if(scale < 1)
	if (scale < 1.0f)
	{
		// scale = 1;
		scale = 1.0f;
	}
	// if(scale > 4)
	if (scale > 4.0f)
	{
		// scale = 4;
		scale = 4.0f;
	}
	// return 12 * scale;
	return 12.0f * scale;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Liquid_Is ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_Is (F (OFS_PARM0));
}
void VR_Liquid_IsWet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_IsWet (F (OFS_PARM0));
}
void VR_Liquid_WetAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_WetAt (QV (OFS_PARM0));
}
void VR_Liquid_Touches ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_Touches (Ent (I (OFS_PARM0)));
}
void VR_Liquid_AtFeet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_AtFeet (Ent (I (OFS_PARM0)));
}
void VR_Liquid_BurnDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_BurnDamage (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Liquid_BurnEvery ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_BurnEvery (F (OFS_PARM0));
}
void VR_Liquid_LandDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_LandDamage (F (OFS_PARM0));
}
void VR_Liquid_Level ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_Level (Ent (I (OFS_PARM0)));
}
void VR_Liquid_Immune ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Liquid_Immune (Ent (I (OFS_PARM0)));
}
void VR_Liquid_BurnEffect ()
{
	float* const qg = qcvm->globals;
	qc::VR_Liquid_BurnEffect (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Liquid_Monster ()
{
	float* const qg = qcvm->globals;
	qc::VR_Liquid_Monster (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Liquids_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Liquids_Frame ();
	QCPP_DONEG ();
}
void VR_AirSupply ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AirSupply ();
}
} // namespace qct
