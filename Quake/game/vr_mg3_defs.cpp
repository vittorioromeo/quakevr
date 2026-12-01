// vr_mg3_defs.cpp -- the game code of QuakeC's vr_mg3_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3_chthon.h"
#include "gview/vr_mg3_defs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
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
	// float() MG3_Campaign = { return cvar_hget(cvarh_vr_campaign) == VR_CAMPAIGN_MG3; };
	return qbi::cvar_hget (G->cvarh_vr_campaign) == G->AID_LAVA_NAILS_;
}

// vr_mg3_defs.qc:36
float MG3_UpgradeMask (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeMask);
	// if(kind == AID_SHELLS) return MG3_upgrade_shells;
	if (kind == G->TRUE_)
	{
		return G->MG3_upgrade_shells;
	}
	// if(kind == AID_NAILS) return MG3_upgrade_nails;
	if (kind == G->VR_ATT_DAGGER_)
	{
		return G->MG3_upgrade_nails;
	}
	// if(kind == AID_ROCKETS) return MG3_upgrade_rockets;
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return G->MG3_upgrade_rockets;
	}
	// if(kind == AID_CELLS) return MG3_upgrade_cells;
	if (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return G->MG3_upgrade_cells;
	}
	// return MG3_upgrade_health;
	return G->MG3_upgrade_health;
}

// vr_mg3_defs.qc:43
void MG3_SetUpgradeMask (float kind, float mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SetUpgradeMask);
	// if(kind == AID_SHELLS) MG3_upgrade_shells = mask;
	if (kind == G->TRUE_)
	{
		G->MG3_upgrade_shells = mask;
		// };
		return;
	}
	// else if(kind == AID_NAILS) MG3_upgrade_nails = mask;
	if (kind == G->VR_ATT_DAGGER_)
	{
		G->MG3_upgrade_nails = mask;
		// };
		return;
	}
	// else if(kind == AID_ROCKETS) MG3_upgrade_rockets = mask;
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		G->MG3_upgrade_rockets = mask;
		// };
		return;
	}
	// else if(kind == AID_CELLS) MG3_upgrade_cells = mask;
	if (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		G->MG3_upgrade_cells = mask;
		// };
		return;
	}
	// else MG3_upgrade_health = mask;
	G->MG3_upgrade_health = mask;
	// };
}

// vr_mg3_defs.qc:50
float MG3_BloodyBits ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyBits);
	// float() MG3_BloodyBits = { return MG3_bloody; };
	return G->MG3_bloody;
}

// vr_mg3_defs.qc:51
void MG3_SetBloodyBits (float bits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SetBloodyBits);
	// void(float bits) MG3_SetBloodyBits = { MG3_bloody = bits; };
	G->MG3_bloody = bits;
}

// vr_mg3_defs.qc:53
void MG3_EncodeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_EncodeParms);
	// parm51 = MG3_upgrade_health; parm52 = MG3_upgrade_shells; parm53 = MG3_upgrade_nails;
	G->parm51 = G->MG3_upgrade_health;
	G->parm52 = G->MG3_upgrade_shells;
	G->parm53 = G->MG3_upgrade_nails;
	// parm54 = MG3_upgrade_rockets; parm55 = MG3_upgrade_cells; parm56 = MG3_bloody;
	G->parm54 = G->MG3_upgrade_rockets;
	G->parm55 = G->MG3_upgrade_cells;
	G->parm56 = G->MG3_bloody;
	// };
}

// vr_mg3_defs.qc:60
void MG3_DecodeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DecodeParms);
	// MG3_upgrade_health = MG3_upgrade_health | parm51; MG3_upgrade_shells = MG3_upgrade_shells | parm52;
	G->MG3_upgrade_health = (float)((int)G->MG3_upgrade_health | (int)G->parm51);
	G->MG3_upgrade_shells = (float)((int)G->MG3_upgrade_shells | (int)G->parm52);
	// MG3_upgrade_nails = MG3_upgrade_nails | parm53; MG3_upgrade_rockets = MG3_upgrade_rockets | parm54;
	G->MG3_upgrade_nails = (float)((int)G->MG3_upgrade_nails | (int)G->parm53);
	G->MG3_upgrade_rockets = (float)((int)G->MG3_upgrade_rockets | (int)G->parm54);
	// MG3_upgrade_cells = MG3_upgrade_cells | parm55; MG3_bloody = MG3_bloody | parm56;
	G->MG3_upgrade_cells = (float)((int)G->MG3_upgrade_cells | (int)G->parm55);
	G->MG3_bloody = (float)((int)G->MG3_bloody | (int)G->parm56);
	// };
}

// vr_mg3_defs.qc:76
float MG3_BitCount (float mask)
{
	const FnFrame frame (fnum::MG3_BitCount);
	float n;
	// float n = 0;
	n = 0.0f;
	// while(mask >= 1) { if(mask & 1) n++; mask = floor(mask / 2); }
	for (;;)
	{
		frame.loop ();
		if (!(mask >= 1.0f))
			break;
		if ((float)((int)mask & (int)1.0f) != 0.0f)
		{
			n = n + 1.0f;
		}
		mask = qbi::floor (mask / 2.0f);
	}
	// return n;
	return n;
}

// vr_mg3_defs.qc:81
float MG3_Capacity (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Capacity);
	float base;
	// if(deathmatch) {
	if (G->deathmatch != 0.0f)
	{
		// if(kind == AID_NAILS || kind == AID_CELLS) return 200;
		if ((kind == G->VR_ATT_DAGGER_) || (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
		{
			return 200.0f;
		}
		// return 100;
		return 100.0f;
	}
	// float base = MG3_BASE_HEALTH;
	base = G->MG3_BASE_HEALTH_;
	// if(kind == AID_SHELLS) base = MG3_BASE_SHELLS;
	if (kind == G->TRUE_)
	{
		base = G->MG3_BASE_HEALTH_;
		// else if(kind == AID_NAILS) base = MG3_BASE_NAILS;
	}
	else if (kind == G->VR_ATT_DAGGER_)
	{
		base = G->VR_SHOVE_MINSPEED_;
		// else if(kind == AID_ROCKETS) base = MG3_BASE_ROCKETS;
	}
	else if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		base = G->VR_MELEE_JUMP_;
		// else if(kind == AID_CELLS) base = MG3_BASE_CELLS;
	}
	else if (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		base = G->VR_SHOVE_MINSPEED_;
	}
	// return base + MG3_UPGRADE_AMOUNT * MG3_BitCount(MG3_UpgradeMask(kind));
	F (OFS_RETURN) = qc::MG3_BitCount (qc::MG3_UpgradeMask (kind));
	return base + (G->MOVETYPE_BOUNCE_ * F (OFS_RETURN));
}

// vr_mg3_defs.qc:117
float MG3_RuneCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RuneCount);
	float n;
	// float n = 0;
	n = 0.0f;
	// if(serverflags & MG3_SF_RUNE1) n++;
	if ((float)((int)G->serverflags & (int)G->TRUE_) != 0.0f)
	{
		n = n + 1.0f;
	}
	// if(serverflags & MG3_SF_RUNE2) n++;
	if ((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		n = n + 1.0f;
	}
	// if(serverflags & MG3_SF_RUNE3) n++;
	if ((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		n = n + 1.0f;
	}
	// if(serverflags & MG3_SF_RUNE4) n++;
	if ((float)((int)G->serverflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		n = n + 1.0f;
	}
	// return n;
	return n;
}

// vr_mg3_defs.qc:130
float MG3_RuneRemoved (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RuneRemoved);
	float bit, n;
	// if(!MG3_Campaign() || self.spawnflags < MG3_NOT_IF_0_RUNES) return FALSE;
	if (!qc::MG3_Campaign () || self->spawnflags < G->QVR_VRBITS0_MAINHAND_BUSY_)
	{
		return 0.0f;
	}
	// float bit = MG3_NOT_IF_0_RUNES, n = MG3_RuneCount();
	bit = G->QVR_VRBITS0_MAINHAND_BUSY_;
	n = qc::MG3_RuneCount ();
	// while(n > 0) { bit = bit * 2; n--; }
	for (;;)
	{
		frame.loop ();
		if (!(n > 0.0f))
			break;
		bit = bit * 2.0f;
		n = n + -1.0f;
	}
	// if(!(self.spawnflags & bit)) return FALSE;
	if (!QI ((float)((int)self->spawnflags & (int)bit)))
	{
		return 0.0f;
	}
	// remove(self);
	bi::remove (self);
	// return TRUE;
	return G->TRUE_;
}

// vr_mg3_defs.qc:142
float MG3_BloodyNightmare ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmare);
	float t0;
	// float() MG3_BloodyNightmare = { return MG3_Campaign() && (serverflags & MG3_SF_BN_ACTIVE); };
	t0 = qc::MG3_Campaign ();
	return t0 && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
}

// vr_mg3_defs.qc:145
float MG3_BloodyNightmareDamage (Ent targ, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmareDamage);
	int t1 = I (80529); // (read before written on a path: the VM's slot)
	int t0;
	// if(attacker.classname == "player" && targ.classname != "player") return damage * 0.8;
	t0 = QI (QCPP_SEQ (E (attacker)->classname, qstr::player));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (targ)->classname, qstr::player));
	}
	if (QF (t0) && QF (t1))
	{
		return damage * 0.800000012f;
	}
	// if(targ.classname == "player" && attacker.classname != "player") return damage * 1.2;
	t0 = QI (QCPP_SEQ (E (targ)->classname, qstr::player));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (attacker)->classname, qstr::player));
	}
	if (QF (t0) && QF (t1))
	{
		return damage * 1.20000005f;
	}
	// return damage;
	return damage;
}

// vr_mg3_defs.qc:155
float MG3_DamageFilter (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DamageFilter);
	float t0;
	// if(MG3_BloodyNightmare()) damage = MG3_BloodyNightmareDamage(targ, attacker, damage);
	t0 = qc::MG3_BloodyNightmare () != 0.0f;
	if (QI (t0))
	{
		damage = qc::MG3_BloodyNightmareDamage (targ, attacker, damage);
	}
	// if(targ.mg3_lavaman) {
	if (E (targ)->mg3_lavaman != 0.0f)
	{
		// damage = MG3_LavaManDamage(targ, inflictor, attacker, damage);
		damage = qc::MG3_LavaManDamage (targ, inflictor, attacker, damage);
		// if(damage <= 0) return FALSE;
		if (damage <= 0.0f)
		{
			return 0.0f;
		}
		// if(targ.mg3_shub_immune) return FALSE;
	}
	if (E (targ)->mg3_shub_immune != 0.0f)
	{
		return 0.0f;
	}
	// if(targ.mg3_chthon) {
	if (E (targ)->mg3_chthon != 0.0f)
	{
		// damage = MG3_ChthonDamage(targ, inflictor, attacker, damage);
		damage = qc::MG3_ChthonDamage (targ, inflictor, attacker, damage);
		// if(damage <= 0) return FALSE;
		if (damage <= 0.0f)
		{
			return 0.0f;
		}
		// mg3_damage = damage;
	}
	G->mg3_damage = damage;
	// return TRUE;
	return G->TRUE_;
}

// vr_mg3_defs.qc:179
float MG3_BNKeeps (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BNKeeps);
	float t0, t1;
	// if(wid == WID_FIST || wid == WID_AXE || wid == WID_SHOTGUN || wid == WID_MJOLNIR) return TRUE;
	t0 = (wid == 0.0f) || (wid == 2.0f);
	t0 = t0 || (wid == 4.0f);
	t1 = wid == 3.0f;
	if (t0 || t1)
	{
		return G->TRUE_;
	}
	// return wid == WID_SUPER_SHOTGUN && ((MG3_bloody | parm56) & MG3_BLOODY_SSG);
	t0 = wid == 5.0f;
	if (QI (t0))
	{
		t1 = (float)((int)(float)((int)G->MG3_bloody | (int)G->parm56) & (int)G->VR_ATT_DAGGER_);
	}
	return t0 && t1;
}

// vr_mg3_defs.qc:183
float MG3_BNHas (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BNHas);
	float t0;
	// return parm8 == wid || parm10 == wid || parm11 == wid || parm12 == wid || parm13 == wid || parm14 == wid
	t0 = (G->parm8 == wid) || (G->parm10 == wid);
	t0 = t0 || (G->parm11 == wid);
	t0 = t0 || (G->parm12 == wid);
	t0 = t0 || (G->parm13 == wid);
	t0 = t0 || (G->parm14 == wid);
	// || parm15 == wid || parm16 == wid;
	t0 = t0 || (G->parm15 == wid);
	return t0 || (G->parm16 == wid);
}

// vr_mg3_defs.qc:188
void MG3_BNPutBack (float wid, float preferred)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BNPutBack);
	bool t0;
	// if(MG3_BNHas(wid)) return;
	t0 = qc::MG3_BNHas (wid) != 0.0f;
	if (t0)
	{
		return;
	}
	// if(preferred == 13 && parm13 == WID_FIST) { parm13 = wid; parm27 = 0; parm35 = 0; parm45 = 0; return; }
	if ((preferred == 13.0f) && (G->parm13 == 0.0f))
	{
		G->parm13 = wid;
		G->parm27 = 0.0f;
		G->parm35 = 0.0f;
		G->parm45 = 0.0f;
		return;
	}
	// if(preferred == 14 && parm14 == WID_FIST) { parm14 = wid; parm28 = 0; parm36 = 0; parm46 = 0; return; }
	if ((preferred == 14.0f) && (G->parm14 == 0.0f))
	{
		G->parm14 = wid;
		G->parm28 = 0.0f;
		G->parm36 = 0.0f;
		G->parm46 = 0.0f;
		return;
	}
	// if(parm11 == WID_FIST) { parm11 = wid; parm25 = 0; parm33 = 0; parm43 = 0; return; }
	if (G->parm11 == 0.0f)
	{
		G->parm11 = wid;
		G->parm25 = 0.0f;
		G->parm33 = 0.0f;
		G->parm43 = 0.0f;
		return;
	}
	// if(parm12 == WID_FIST) { parm12 = wid; parm26 = 0; parm34 = 0; parm44 = 0; return; }
	if (G->parm12 == 0.0f)
	{
		G->parm12 = wid;
		G->parm26 = 0.0f;
		G->parm34 = 0.0f;
		G->parm44 = 0.0f;
		return;
	}
	// if(parm13 == WID_FIST) { parm13 = wid; parm27 = 0; parm35 = 0; parm45 = 0; return; }
	if (G->parm13 == 0.0f)
	{
		G->parm13 = wid;
		G->parm27 = 0.0f;
		G->parm35 = 0.0f;
		G->parm45 = 0.0f;
		return;
	}
	// if(parm14 == WID_FIST) { parm14 = wid; parm28 = 0; parm36 = 0; parm46 = 0; return; }
	if (G->parm14 == 0.0f)
	{
		G->parm14 = wid;
		G->parm28 = 0.0f;
		G->parm36 = 0.0f;
		G->parm46 = 0.0f;
		return;
	}
	// if(parm15 == WID_FIST) { parm15 = wid; parm29 = 0; parm37 = 0; parm47 = 0; return; }
	if (G->parm15 == 0.0f)
	{
		G->parm15 = wid;
		G->parm29 = 0.0f;
		G->parm37 = 0.0f;
		G->parm47 = 0.0f;
		return;
	}
	// if(parm16 == WID_FIST) { parm16 = wid; parm30 = 0; parm38 = 0; parm48 = 0; return; }
	if (G->parm16 == 0.0f)
	{
		G->parm16 = wid;
		G->parm30 = 0.0f;
		G->parm38 = 0.0f;
		G->parm48 = 0.0f;
		return;
	}
	// if(parm8 == WID_FIST) { parm8 = wid; parm23 = 0; parm31 = 0; parm41 = 0; return; }
	if (G->parm8 == 0.0f)
	{
		G->parm8 = wid;
		G->parm23 = 0.0f;
		G->parm31 = 0.0f;
		G->parm41 = 0.0f;
		return;
	}
	// if(parm10 == WID_FIST) { parm10 = wid; parm24 = 0; parm32 = 0; parm42 = 0; }
	if (G->parm10 == 0.0f)
	{
		G->parm10 = wid;
		G->parm24 = 0.0f;
		G->parm32 = 0.0f;
		G->parm42 = 0.0f;
	}
	// };
}

// vr_mg3_defs.qc:201
void MG3_BloodyNightmareStrip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmareStrip);
	float items, t0;
	// if(!MG3_Campaign() || !(serverflags & MG3_SF_BN_ACTIVE)) return;
	if (!qc::MG3_Campaign () || !(float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		return;
	}
	// if(skill != 3) { // the skill was changed: no longer Bloody Nightmare
	if (G->skill != 3.0f)
	{
		// serverflags = serverflags - (serverflags & MG3_SF_BN_ACTIVE);
		G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// return;
		return;
	}
	// if(!MG3_BNKeeps(parm8)) { parm8 = WID_FIST; parm23 = 0; parm31 = 0; parm41 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm8);
	if (!QI (t0))
	{
		G->parm8 = 0.0f;
		G->parm23 = 0.0f;
		G->parm31 = 0.0f;
		G->parm41 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm10)) { parm10 = WID_FIST; parm24 = 0; parm32 = 0; parm42 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm10);
	if (!QI (t0))
	{
		G->parm10 = 0.0f;
		G->parm24 = 0.0f;
		G->parm32 = 0.0f;
		G->parm42 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm11)) { parm11 = WID_FIST; parm25 = 0; parm33 = 0; parm43 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm11);
	if (!QI (t0))
	{
		G->parm11 = 0.0f;
		G->parm25 = 0.0f;
		G->parm33 = 0.0f;
		G->parm43 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm12)) { parm12 = WID_FIST; parm26 = 0; parm34 = 0; parm44 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm12);
	if (!QI (t0))
	{
		G->parm12 = 0.0f;
		G->parm26 = 0.0f;
		G->parm34 = 0.0f;
		G->parm44 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm13)) { parm13 = WID_FIST; parm27 = 0; parm35 = 0; parm45 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm13);
	if (!QI (t0))
	{
		G->parm13 = 0.0f;
		G->parm27 = 0.0f;
		G->parm35 = 0.0f;
		G->parm45 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm14)) { parm14 = WID_FIST; parm28 = 0; parm36 = 0; parm46 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm14);
	if (!QI (t0))
	{
		G->parm14 = 0.0f;
		G->parm28 = 0.0f;
		G->parm36 = 0.0f;
		G->parm46 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm15)) { parm15 = WID_FIST; parm29 = 0; parm37 = 0; parm47 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm15);
	if (!QI (t0))
	{
		G->parm15 = 0.0f;
		G->parm29 = 0.0f;
		G->parm37 = 0.0f;
		G->parm47 = 0.0f;
	}
	// if(!MG3_BNKeeps(parm16)) { parm16 = WID_FIST; parm30 = 0; parm38 = 0; parm48 = 0; }
	t0 = qc::MG3_BNKeeps (G->parm16);
	if (!QI (t0))
	{
		G->parm16 = 0.0f;
		G->parm30 = 0.0f;
		G->parm38 = 0.0f;
		G->parm48 = 0.0f;
	}
	// MG3_BNPutBack(WID_AXE, 13);
	qc::MG3_BNPutBack (2.0f, 13.0f);
	// MG3_BNPutBack(WID_SHOTGUN, 14);
	qc::MG3_BNPutBack (4.0f, 14.0f);
	// float items = IT_SHOTGUN | IT_AXE;
	items = 4097.0f;
	// if((MG3_bloody | parm56) & MG3_BLOODY_SSG) { MG3_BNPutBack(WID_SUPER_SHOTGUN, 0); items = items | IT_SUPER_SHOTGUN; }
	if ((float)((int)(float)((int)G->MG3_bloody | (int)G->parm56) & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::MG3_BNPutBack (5.0f, 0.0f);
		items = (float)((int)items | (int)G->VR_ATT_DAGGER_);
	}
	// if(parm3 <= 0) {} // (no armour left: none worn)
	if (G->parm3 <= 0.0f)
	{
		// else if(parm1 & IT_ARMOR3) items = items | IT_ARMOR3;
	}
	else if ((float)((int)G->parm1 & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		items = (float)((int)items | (int)G->FL_FORCEGRABBABLE_);
		// else if(parm1 & IT_ARMOR2) items = items | IT_ARMOR2;
	}
	else if ((float)((int)G->parm1 & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		items = (float)((int)items | (int)G->QVR_VRBITS0_HANDSTRACKED_);
		// else if(parm1 & IT_ARMOR1) items = items | IT_ARMOR1;
	}
	else if ((float)((int)G->parm1 & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		items = (float)((int)items | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	// parm1 = items;
	G->parm1 = items;
	// };
}

// vr_mg3_defs.qc:226
void MG3_BloodyNightmareLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BloodyNightmareLevel);
	float t0;
	// if(MG3_Campaign() && mapname == "boss2" && skill == 3) serverflags = serverflags | MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED;
	t0 = qc::MG3_Campaign ();
	t0 = t0 && QCPP_SEQ (G->mapname, qstr::boss2);
	if (t0 && (G->skill == 3.0f))
	{
		G->serverflags = (float)((int)(float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
		                         (int)G->VR_HANDGUARD_MAIN_);
	}
	// };
}

// vr_mg3_defs.qc:232
void MG3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Frame);
	float t0;
	// if(!cvar_hget(cvarh_vr_mg3_bn_start)) return;
	t0 = qbi::cvar_hget (G->cvarh_vr_mg3_bn_start);
	if (!QI (t0))
	{
		return;
	}
	// if(time < 1 || !VR_Player()) return; // (once the player is in: he is told)
	if (G->time < 1.0f || QCPP_ENOT (bi::find (G->world, fld::classname, qstr::player).ofs ()))
	{
		return;
	}
	// cvar_set("vr_mg3_bn_start", "0");
	bi::cvar_set (qstr::vr_mg3_bn_start, qstr::n0);
	// if(!MG3_Campaign()) return;
	t0 = qc::MG3_Campaign ();
	if (!QI (t0))
	{
		return;
	}
	// serverflags = serverflags | MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED;
	G->serverflags = (float)((int)(float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                         (int)G->VR_HANDGUARD_MAIN_);
	// cvar_set("skill", "3");
	bi::cvar_set (qstr::skill, qstr::n3);
	// skill = 3;
	G->skill = 3.0f;
	// MG_PrintAll("$mg3_selected_bloody_nightmare"); // (centre printed: a broadcast this early may come before the client)
	qc::MG_PrintAll (qstr::mg3_selected_bloody_nightmare);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Campaign ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Campaign ();
}
void MG3_UpgradeMask ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_UpgradeMask (F (OFS_PARM0));
}
void MG3_SetUpgradeMask ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SetUpgradeMask (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_BloodyBits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
}
void MG3_SetBloodyBits ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SetBloodyBits (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_EncodeParms ()
{
	float* const qg = qcvm->globals;
	qc::MG3_EncodeParms ();
	QCPP_DONEG ();
}
void MG3_DecodeParms ()
{
	float* const qg = qcvm->globals;
	qc::MG3_DecodeParms ();
	QCPP_DONEG ();
}
void MG3_BitCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BitCount (F (OFS_PARM0));
}
void MG3_Capacity ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Capacity (F (OFS_PARM0));
}
void MG3_RuneCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_RuneCount ();
}
void MG3_RuneRemoved ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_RuneRemoved (game::self ());
}
void MG3_BloodyNightmare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BloodyNightmare ();
}
void MG3_BloodyNightmareDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BloodyNightmareDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void MG3_DamageFilter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_DamageFilter (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void MG3_BNKeeps ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BNKeeps (F (OFS_PARM0));
}
void MG3_BNHas ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BNHas (F (OFS_PARM0));
}
void MG3_BNPutBack ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BNPutBack (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_BloodyNightmareStrip ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BloodyNightmareStrip ();
	QCPP_DONEG ();
}
void MG3_BloodyNightmareLevel ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BloodyNightmareLevel ();
	QCPP_DONEG ();
}
void MG3_Frame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
