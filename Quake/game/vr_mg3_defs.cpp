// vr_mg3_defs.cpp -- the game code of QuakeC's vr_mg3_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3_chthon.h"
#include "gview/vr_mg3_defs.h"
#include "game_fields.h"
#include "game_ent.h"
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
constexpr int MG3_Campaign = 1901;
constexpr int MG3_UpgradeMask = 1902;
constexpr int MG3_SetUpgradeMask = 1903;
constexpr int MG3_BloodyBits = 1904;
constexpr int MG3_SetBloodyBits = 1905;
constexpr int MG3_EncodeParms = 1906;
constexpr int MG3_DecodeParms = 1907;
constexpr int MG3_BitCount = 1908;
constexpr int MG3_Capacity = 1909;
constexpr int MG3_RuneCount = 1910;
constexpr int MG3_RuneRemoved = 1911;
constexpr int MG3_BloodyNightmare = 1912;
constexpr int MG3_BloodyNightmareDamage = 1913;
constexpr int MG3_DamageFilter = 1914;
constexpr int MG3_BNKeeps = 1915;
constexpr int MG3_BNHas = 1916;
constexpr int MG3_BNPutBack = 1917;
constexpr int MG3_BloodyNightmareStrip = 1918;
constexpr int MG3_BloodyNightmareLevel = 1919;
constexpr int MG3_Frame = 1920;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss2 {55734}; // "boss2"
constexpr game::StrImm mg3_selected_bloody_nightmare {55735}; // "$mg3_selected_bloody_nightmare"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm vr_mg3_bn_start {52670}; // "vr_mg3_bn_start"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_defs.qc:23
float MG3_Campaign ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Campaign);
	return qbi::cvar_hget (G->cvarh_vr_campaign) == qk::VR_CAMPAIGN_MG3;
}

// vr_mg3_defs.qc:36
float MG3_UpgradeMask (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeMask);
	if (kind == qk::AID_SHELLS)
	{
		return G->MG3_upgrade_shells;
	}
	if (kind == qk::AID_NAILS)
	{
		return G->MG3_upgrade_nails;
	}
	if (kind == qk::AID_ROCKETS)
	{
		return G->MG3_upgrade_rockets;
	}
	if (kind == qk::AID_CELLS)
	{
		return G->MG3_upgrade_cells;
	}
	return G->MG3_upgrade_health;
}

// vr_mg3_defs.qc:43
void MG3_SetUpgradeMask (float kind, float mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SetUpgradeMask);
	if (kind == qk::AID_SHELLS)
	{
		G->MG3_upgrade_shells = mask;
		return;
	}
	if (kind == qk::AID_NAILS)
	{
		G->MG3_upgrade_nails = mask;
		return;
	}
	if (kind == qk::AID_ROCKETS)
	{
		G->MG3_upgrade_rockets = mask;
		return;
	}
	if (kind == qk::AID_CELLS)
	{
		G->MG3_upgrade_cells = mask;
		return;
	}
	G->MG3_upgrade_health = mask;
}

// vr_mg3_defs.qc:50
float MG3_BloodyBits ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyBits);
	return G->MG3_bloody;
}

// vr_mg3_defs.qc:51
void MG3_SetBloodyBits (float bits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SetBloodyBits);
	G->MG3_bloody = bits;
}

// vr_mg3_defs.qc:53
void MG3_EncodeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_EncodeParms);
	G->parm51 = G->MG3_upgrade_health;
	G->parm52 = G->MG3_upgrade_shells;
	G->parm53 = G->MG3_upgrade_nails;
	G->parm54 = G->MG3_upgrade_rockets;
	G->parm55 = G->MG3_upgrade_cells;
	G->parm56 = G->MG3_bloody;
}

// vr_mg3_defs.qc:60
void MG3_DecodeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DecodeParms);
	G->MG3_upgrade_health = (float)((int)G->MG3_upgrade_health | (int)G->parm51);
	G->MG3_upgrade_shells = (float)((int)G->MG3_upgrade_shells | (int)G->parm52);
	G->MG3_upgrade_nails = (float)((int)G->MG3_upgrade_nails | (int)G->parm53);
	G->MG3_upgrade_rockets = (float)((int)G->MG3_upgrade_rockets | (int)G->parm54);
	G->MG3_upgrade_cells = (float)((int)G->MG3_upgrade_cells | (int)G->parm55);
	G->MG3_bloody = (float)((int)G->MG3_bloody | (int)G->parm56);
}

// vr_mg3_defs.qc:76
float MG3_BitCount (float mask)
{
	const FnFrame frame (fnum::MG3_BitCount);
	float n = 0.0f;
	while (frame.turn () && (mask >= 1.0f))
	{
		if ((float)((int)mask & (int)1.0f) != 0.0f)
		{
			n = n + 1.0f;
		}
		mask = qbi::floor (mask / 2.0f);
	}
	return n;
}

// vr_mg3_defs.qc:81
float MG3_Capacity (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Capacity);
	if (G->deathmatch != 0.0f)
	{
		if ((kind == qk::AID_NAILS) || (kind == qk::AID_CELLS))
		{
			return 200.0f;
		}
		return 100.0f;
	}
	float base = qk::MG3_BASE_HEALTH;
	if (kind == qk::AID_SHELLS)
	{
		base = qk::MG3_BASE_SHELLS;
	}
	else if (kind == qk::AID_NAILS)
	{
		base = qk::MG3_BASE_NAILS;
	}
	else if (kind == qk::AID_ROCKETS)
	{
		base = qk::MG3_BASE_ROCKETS;
	}
	else if (kind == qk::AID_CELLS)
	{
		base = qk::MG3_BASE_CELLS;
	}
	return base + (qk::MG3_UPGRADE_AMOUNT * qc::MG3_BitCount (qc::MG3_UpgradeMask (kind)));
}

// vr_mg3_defs.qc:117
float MG3_RuneCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RuneCount);
	float n = 0.0f;
	// if(serverflags & MG3_SF_RUNE1) n++;
	if ((float)((int)G->serverflags & 1) != 0.0f)
	{
		n = n + 1.0f;
	}
	if ((float)((int)G->serverflags & (int)qk::MG3_SF_RUNE2) != 0.0f)
	{
		n = n + 1.0f;
	}
	if ((float)((int)G->serverflags & (int)qk::MG3_SF_RUNE3) != 0.0f)
	{
		n = n + 1.0f;
	}
	if ((float)((int)G->serverflags & (int)qk::MG3_SF_RUNE4) != 0.0f)
	{
		n = n + 1.0f;
	}
	return n;
}

// vr_mg3_defs.qc:130
float MG3_RuneRemoved (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RuneRemoved);
	if (!qc::MG3_Campaign () || self->spawnflags < qk::MG3_NOT_IF_0_RUNES)
	{
		return 0.0f;
	}
	float bit = qk::MG3_NOT_IF_0_RUNES;
	float n = qc::MG3_RuneCount ();
	while (frame.turn () && (n > 0.0f))
	{
		bit = bit * 2.0f;
		n = n + -1.0f;
	}
	if (!QI ((float)((int)self->spawnflags & (int)bit)))
	{
		return 0.0f;
	}
	bi::remove (self);
	return 1.0f;
}

// vr_mg3_defs.qc:142
float MG3_BloodyNightmare ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmare);
	return qc::MG3_Campaign () && (float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE);
}

// vr_mg3_defs.qc:145
float MG3_BloodyNightmareDamage (Ent targ, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmareDamage);
	if (QCPP_SEQ (E (attacker)->classname, qstr::player) && QCPP_SNE (E (targ)->classname, qstr::player))
	{
		return damage * 0.800000012f;
	}
	if (QCPP_SEQ (E (targ)->classname, qstr::player) && QCPP_SNE (E (attacker)->classname, qstr::player))
	{
		return damage * 1.20000005f;
	}
	return damage;
}

// vr_mg3_defs.qc:155
float MG3_DamageFilter (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DamageFilter);
	if (qc::MG3_BloodyNightmare () != 0.0f)
	{
		damage = qc::MG3_BloodyNightmareDamage (targ, attacker, damage);
	}
	if (E (targ)->mg3_lavaman != 0.0f)
	{
		damage = qc::MG3_LavaManDamage (targ, inflictor, attacker, damage);
		if (damage <= 0.0f)
		{
			return 0.0f;
		}
	}
	if (E (targ)->mg3_shub_immune != 0.0f)
	{
		return 0.0f;
	}
	if (E (targ)->mg3_chthon != 0.0f)
	{
		damage = qc::MG3_ChthonDamage (targ, inflictor, attacker, damage);
		if (damage <= 0.0f)
		{
			return 0.0f;
		}
	}
	G->mg3_damage = damage;
	return 1.0f;
}

// vr_mg3_defs.qc:179
float MG3_BNKeeps (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BNKeeps);
	if ((wid == WID_FIST) || (wid == WID_AXE) || (wid == WID_SHOTGUN) || (wid == WID_MJOLNIR))
	{
		return 1.0f;
	}
	return (wid == WID_SUPER_SHOTGUN) &&
	       (float)((int)(float)((int)G->MG3_bloody | (int)G->parm56) & (int)qk::MG3_BLOODY_SSG);
}

// vr_mg3_defs.qc:183
float MG3_BNHas (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BNHas);
	return (G->parm8 == wid) || (G->parm10 == wid) || (G->parm11 == wid) || (G->parm12 == wid) || (G->parm13 == wid) ||
	       (G->parm14 == wid) || (G->parm15 == wid) || (G->parm16 == wid);
}

// vr_mg3_defs.qc:188
void MG3_BNPutBack (float wid, float preferred)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BNPutBack);
	if (qc::MG3_BNHas (wid) != 0.0f)
	{
		return;
	}
	if ((preferred == 13.0f) && (G->parm13 == WID_FIST))
	{
		G->parm13 = wid;
		G->parm27 = 0.0f;
		G->parm35 = 0.0f;
		G->parm45 = 0.0f;
		return;
	}
	if ((preferred == 14.0f) && (G->parm14 == WID_FIST))
	{
		G->parm14 = wid;
		G->parm28 = 0.0f;
		G->parm36 = 0.0f;
		G->parm46 = 0.0f;
		return;
	}
	if (G->parm11 == WID_FIST)
	{
		G->parm11 = wid;
		G->parm25 = 0.0f;
		G->parm33 = 0.0f;
		G->parm43 = 0.0f;
		return;
	}
	if (G->parm12 == WID_FIST)
	{
		G->parm12 = wid;
		G->parm26 = 0.0f;
		G->parm34 = 0.0f;
		G->parm44 = 0.0f;
		return;
	}
	if (G->parm13 == WID_FIST)
	{
		G->parm13 = wid;
		G->parm27 = 0.0f;
		G->parm35 = 0.0f;
		G->parm45 = 0.0f;
		return;
	}
	if (G->parm14 == WID_FIST)
	{
		G->parm14 = wid;
		G->parm28 = 0.0f;
		G->parm36 = 0.0f;
		G->parm46 = 0.0f;
		return;
	}
	if (G->parm15 == WID_FIST)
	{
		G->parm15 = wid;
		G->parm29 = 0.0f;
		G->parm37 = 0.0f;
		G->parm47 = 0.0f;
		return;
	}
	if (G->parm16 == WID_FIST)
	{
		G->parm16 = wid;
		G->parm30 = 0.0f;
		G->parm38 = 0.0f;
		G->parm48 = 0.0f;
		return;
	}
	if (G->parm8 == WID_FIST)
	{
		G->parm8 = wid;
		G->parm23 = 0.0f;
		G->parm31 = 0.0f;
		G->parm41 = 0.0f;
		return;
	}
	if (G->parm10 == WID_FIST)
	{
		G->parm10 = wid;
		G->parm24 = 0.0f;
		G->parm32 = 0.0f;
		G->parm42 = 0.0f;
	}
}

// vr_mg3_defs.qc:201
void MG3_BloodyNightmareStrip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmareStrip);
	if (!qc::MG3_Campaign () || !(float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE))
	{
		return;
	}
	// the skill was changed: no longer Bloody Nightmare
	if (G->skill != 3.0f)
	{
		G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE);
		return;
	}
	// if(!MG3_BNKeeps(parm8)) { parm8 = WID_FIST; parm23 = 0; parm31 = 0; parm41 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm8)))
	{
		G->parm8 = 0.0f;
		G->parm23 = 0.0f;
		G->parm31 = 0.0f;
		G->parm41 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm10)) { parm10 = WID_FIST; parm24 = 0; parm32 = 0; parm42 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm10)))
	{
		G->parm10 = 0.0f;
		G->parm24 = 0.0f;
		G->parm32 = 0.0f;
		G->parm42 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm11)) { parm11 = WID_FIST; parm25 = 0; parm33 = 0; parm43 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm11)))
	{
		G->parm11 = 0.0f;
		G->parm25 = 0.0f;
		G->parm33 = 0.0f;
		G->parm43 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm12)) { parm12 = WID_FIST; parm26 = 0; parm34 = 0; parm44 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm12)))
	{
		G->parm12 = 0.0f;
		G->parm26 = 0.0f;
		G->parm34 = 0.0f;
		G->parm44 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm13)) { parm13 = WID_FIST; parm27 = 0; parm35 = 0; parm45 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm13)))
	{
		G->parm13 = 0.0f;
		G->parm27 = 0.0f;
		G->parm35 = 0.0f;
		G->parm45 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm14)) { parm14 = WID_FIST; parm28 = 0; parm36 = 0; parm46 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm14)))
	{
		G->parm14 = 0.0f;
		G->parm28 = 0.0f;
		G->parm36 = 0.0f;
		G->parm46 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm15)) { parm15 = WID_FIST; parm29 = 0; parm37 = 0; parm47 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm15)))
	{
		G->parm15 = 0.0f;
		G->parm29 = 0.0f;
		G->parm37 = 0.0f;
		G->parm47 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm16)) { parm16 = WID_FIST; parm30 = 0; parm38 = 0; parm48 = 0; }
	if (!QI (qc::MG3_BNKeeps (G->parm16)))
	{
		G->parm16 = 0.0f;
		G->parm30 = 0.0f;
		G->parm38 = 0.0f;
		G->parm48 = 0.0f;
	}
	qc::MG3_BNPutBack (WID_AXE, 13.0f);
	qc::MG3_BNPutBack (WID_SHOTGUN, 14.0f);
	// float items = IT_SHOTGUN | IT_AXE;
	float items = 4097.0f;
	if ((float)((int)(float)((int)G->MG3_bloody | (int)G->parm56) & (int)qk::MG3_BLOODY_SSG) != 0.0f)
	{
		qc::MG3_BNPutBack (WID_SUPER_SHOTGUN, 0.0f);
		items = (float)((int)items | (int)qk::IT_SUPER_SHOTGUN);
	}
	// (no armour left: none worn)
	if (G->parm3 <= 0.0f)
	{
	}
	else if ((float)((int)G->parm1 & (int)qk::IT_ARMOR3) != 0.0f)
	{
		items = (float)((int)items | (int)qk::IT_ARMOR3);
	}
	else if ((float)((int)G->parm1 & (int)qk::IT_ARMOR2) != 0.0f)
	{
		items = (float)((int)items | (int)qk::IT_ARMOR2);
	}
	else if ((float)((int)G->parm1 & (int)qk::IT_ARMOR1) != 0.0f)
	{
		items = (float)((int)items | (int)qk::IT_ARMOR1);
	}
	G->parm1 = items;
}

// vr_mg3_defs.qc:226
void MG3_BloodyNightmareLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmareLevel);
	if (qc::MG3_Campaign () && QCPP_SEQ (G->mapname, qstr::boss2) && (G->skill == 3.0f))
	{
		G->serverflags = (float)((int)(float)((int)G->serverflags | (int)qk::MG3_SF_BN_ACTIVE) |
		                         (int)qk::MG3_SF_BN_DISCOVERED);
	}
}

// vr_mg3_defs.qc:232
void MG3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Frame);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_mg3_bn_start)))
	{
		return;
	}
	// (once the player is in: he is told)
	if (G->time < 1.0f || QCPP_ENOT (bi::find (G->world, fld::classname, qstr::player).ofs ()))
	{
		return;
	}
	bi::cvar_set (qstr::vr_mg3_bn_start, qstr::n0);
	if (!QI (qc::MG3_Campaign ()))
	{
		return;
	}
	G->serverflags = (float)((int)(float)((int)G->serverflags | (int)qk::MG3_SF_BN_ACTIVE) | (int)qk::MG3_SF_BN_DISCOVERED);
	bi::cvar_set (qstr::skill, qstr::n3);
	G->skill = 3.0f;
	// (centre printed: a broadcast this early may come before the client)
	qc::MG_PrintAll (qstr::mg3_selected_bloody_nightmare);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
