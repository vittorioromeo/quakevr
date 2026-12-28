// vr_armedrepl.cpp -- the game code of QuakeC's vr_armedrepl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_consts.h"
#include "vr_armedkinds.h"
#include "vr_ogrevariants.h"
#include "../vr/cvars/vr_cvars_misc_a.hpp"
#include "../vr/vr_loadouts.hpp"
#include "../vr/vr_shared_world.hpp"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_mg3.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "gview/vr_armedrepl.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int vr_ag_native = 976;
constexpr int vr_agr_seed = 4227;
constexpr int vr_agr_pending = 4230;
constexpr int vr_ag_aim = 4003;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGR_Mod = 20443;
constexpr int VR_AGR_Rand = 20444;
constexpr int VR_AGR_SeedSet = 20445;
constexpr int VR_AGR_SeedOf = 20446;
constexpr int VR_AGR_MaybeBayonet = 20447;
constexpr int VR_AGR_InScope = 20448;
constexpr int VR_AGR_ADVariant = 20449;
constexpr int VR_AGR_MapIndex = 20450;
constexpr int VR_AGR_NativeOf = 20451;
constexpr int VR_AGR_Owned = 20452;
constexpr int VR_AGR_TierCode = 20453;
constexpr int VR_AGR_Eligible = 20454;
constexpr int VR_AGR_RareOk = 20455;
constexpr int VR_AGR_TierCount = 20456;
constexpr int VR_AGR_TierPick = 20457;
constexpr int VR_AGR_Unit = 20458;
constexpr int VR_AGR_SkillMult = 20459;
constexpr int VR_AGR_Varied = 20460;
constexpr int VR_AGR_TierAt = 20461;
constexpr int VR_AGR_SideBlade = 20462;
constexpr int VR_AKN_GunOk = 20463;
constexpr int VR_AKN_GunAt = 20464;
constexpr int VR_AKN_GunCount = 20465;
constexpr int VR_AKN_Pick = 20466;
constexpr int VR_AKN_IsKnight = 20467;
constexpr int VR_AGR_Pick = 20468;
constexpr int VR_AGR_MarkNative = 20469;
constexpr int VR_AGR_Replace = 20470;
constexpr int VR_AKN_Replace = 20471;
constexpr int VR_AGR_Unmake = 20472;
constexpr int VR_AGR_Resolve = 20473;
constexpr int VR_AGR_Frame = 20474;
constexpr int VR_AGR_PrecacheCode = 20475;
constexpr int VR_AGR_PrecacheArmour = 20476;
constexpr int VR_AGR_Precache = 20477;
constexpr int VR_AGR_NativeAlone = 20478;
constexpr int VR_AGR_NativeChance = 20479;
constexpr int VR_AGR_NativeFinished = 20480;
constexpr int VR_AGR_NatFrame = 20481;
constexpr int VR_AGR_NatFires = 20482;
constexpr int VR_AGR_NatRefire = 20483;
constexpr int VR_AGR_NatRetry = 20484;
constexpr int VR_AGR_NatStep = 20485;
constexpr int VR_AGR_NativeAttack = 20486;
constexpr int VR_AGR_NativeShot = 20487;
constexpr int VR_AGR_AxeNear = 20488;
constexpr int VR_AGR_GunAxe = 20489;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm and_ {62787}; // " and "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm gun_and_axe_its_gun_spent {72189}; // "gun and axe: its gun spent: thrown away, the axe"
constexpr game::StrImm gun_and_axe_the_axe_0f {72190}; // "gun and axe: the axe (%.0f away)"
constexpr game::StrImm gun_and_axe_the_gun_0f {72192}; // "gun and axe: the gun (%.0f away)"
constexpr game::StrImm its_axe_put_away_for_its {72191}; // "its axe put away for its gun"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm replacement_rolled_s_s_s {72187}; // "replacement rolled: %s%s%s"
constexpr game::StrImm spawned_with_a_bayonet_on_its {72185}; // "spawned with a bayonet on its %s (chance %.2f at skill %g)"
constexpr game::StrImm vr_pack_rip_wav {72188}; // "vr/pack_rip.wav"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;

// What VR_AGR_Odds asks in place of the map's number and the players' weapons.
struct Asked
{
	int map {-1};
	qvr::loadouts::Arms arms {qvr::loadouts::Arms::Theirs};
};
qvr::seat::SharedWorld<Asked, qvr::seat::Replication::Authoritative> askedStorage {"loadout odds"};

[[nodiscard]] bool ruled (float kind)
{
	return !qvr::loadouts::of (static_cast<int> (kind)).empty ();
}

// Row `kind`'s own weapons, as armed codes.
[[nodiscard]] qvr::loadouts::Loadout ownOf (float kind)
{
	if (kind == armed::ogre)
	{
		return {.code = WID_CHAINSAW, .code2 = WID_GRENADE_LAUNCHER};
	}
	if (kind == qk::VR_AM_DGUARD)
	{
		return {.code = static_cast<int> (qk::VR_AG_CODE_ADMELEE + qk::VR_ADMELEE_DGUARD)};
	}
	if (kind == qk::VR_AM_DCROSSBOW)
	{
		return {.code = WID_ADCROSSBOW};
	}
	return {.code = qc::VR_AKN_IsKnight (kind) != 0.0f ? WID_SWORD : static_cast<int> (qc::VR_AGR_NativeOf (kind))};
}

// g_'s own weapons: an add-on's ogre's (vr_ogrevariants.h; `rule` set: its right hand's never the rules'), else its row's.
[[nodiscard]] qvr::loadouts::Loadout ownOfOne (Ent g_, float kind)
{
	const armed::OgreVariant* const ogre = armed::ogreVariant (g_->vr_hum_variant);
	return ogre ? qvr::loadouts::Loadout {.code = ogre->code, .code2 = ogre->code2, .rule = 0} : ownOf (kind);
}

// The rules' questions (qvr::loadouts::Situation).
[[nodiscard]] bool ruleEligible (int code)
{
	return qc::VR_AGR_Eligible (2.0f, static_cast<float> (code)) != 0.0f;
}
[[nodiscard]] bool ruleOwns (int code)
{
	QCPP_VM ();
	if (qc::VR_AG_Decode (static_cast<float> (code)) == 0.0f || qc::VR_IsADGun (G->vr_ag_dec_wid) != 0.0f)
	{
		return false;
	}
	const float wid = G->vr_ag_dec_wid;
	if (askedStorage.get ().arms != qvr::loadouts::Arms::Theirs)
	{
		return askedStorage.get ().arms == qvr::loadouts::Arms::All;
	}
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		if (qc::VR_WeaponUtil_EntHasWeapon (p, wid) != 0.0f)
		{
			return true;
		}
	}
	return false;
}
[[nodiscard]] bool ruleHolds (int kind, int code)
{
	QCPP_VM ();
	if (qc::VR_AG_Decode (static_cast<float> (code)) == 0.0f)
	{
		return false;
	}
	const int klass = static_cast<int> (qc::VR_AG_Class (G->vr_ag_dec_wid));
	qc::VR_AM_Row (static_cast<float> (kind));
	return ((static_cast<int> (G->vr_am_classes) >> klass) & 1) != 0; // (VR_AM_Holds)
}
[[nodiscard]] bool rulePairs (int kind, int code, int code2)
{
	QCPP_VM ();
	if (qc::VR_AG_Decode (static_cast<float> (code2)) == 0.0f)
	{
		return false;
	}
	const float w2 = G->vr_ag_dec_wid, f2 = G->vr_ag_dec_flags;
	if (qc::VR_AG_Decode (static_cast<float> (code)) == 0.0f)
	{
		return false;
	}
	const float w1 = G->vr_ag_dec_wid, f1 = G->vr_ag_dec_flags;
	if (qc::VR_AM_OneSaw (static_cast<float> (kind)) && w1 == armed::chainsaw)
	{
		return w2 != armed::chainsaw;
	}
	// (VR_AG_PairsFor, for one carrying a gun and a melee weapon too)
	return qc::VR_AG_Pairs (w1, f1, w2, f2) != 0.0f ||
	       (qc::VR_AG_DualGun (w1, f1) != 0.0f && qc::VR_AG_OneHanded (w2, f2) != 0.0f) ||
	       (qc::VR_AG_OneHanded (w1, f1) != 0.0f && qc::VR_AG_DualGun (w2, f2) != 0.0f);
}
[[nodiscard]] bool codeMelee (int code)
{
	QCPP_VM ();
	(void)qc::VR_AG_Decode (static_cast<float> (code));
	return qc::VR_AG_Class (G->vr_ag_dec_wid) == armed::classMelee;
}
} // namespace

namespace qc
{

// vr_armedrepl.qc:57
float VR_AGR_Mod (float x, float m)
{
	const FnFrame frame (fnum::VR_AGR_Mod);
	float r, t0;
	// float r = x - m * floor(x / m);
	t0 = m * qbi::floor (x / m);
	r = x - t0;
	// if(r < 0) { r = r + m; }
	if (r < 0.0f)
	{
		r = r + m;
	}
	// if(r >= m) { r = r - m; }
	if (r >= m)
	{
		r = r - m;
	}
	// return r;
	return r;
}

// vr_armedrepl.qc:65
float VR_AGR_Rand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Rand);
	float r, t0;
	// vr_agr_s1 = VR_AGR_Mod(171 * vr_agr_s1, 30269);
	G->vr_agr_s1 = qc::VR_AGR_Mod (171.0f * G->vr_agr_s1, 30269.0f);
	// vr_agr_s2 = VR_AGR_Mod(172 * vr_agr_s2, 30307);
	G->vr_agr_s2 = qc::VR_AGR_Mod (172.0f * G->vr_agr_s2, 30307.0f);
	// vr_agr_s3 = VR_AGR_Mod(170 * vr_agr_s3, 30323);
	G->vr_agr_s3 = qc::VR_AGR_Mod (170.0f * G->vr_agr_s3, 30323.0f);
	// float r = vr_agr_s1 / 30269 + vr_agr_s2 / 30307 + vr_agr_s3 / 30323;
	t0 = (G->vr_agr_s1 / 30269.0f) + (G->vr_agr_s2 / 30307.0f);
	r = t0 + (G->vr_agr_s3 / 30323.0f);
	// return r - floor(r);
	t0 = r - qbi::floor (r);
	return t0;
}

// vr_armedrepl.qc:74
void VR_AGR_SeedSet (glm::vec3 seed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_SeedSet);
	float c, t0;
	// float c = VR_AGR_Mod(fabs(rint(cvar_hget(cvarh_vr_agrunt_repl_seed))), 30011);
	c = qc::VR_AGR_Mod (qbi::fabs (qbi::rint (qbi::cvar_hget (G->cvarh_vr_agrunt_repl_seed))), 30011.0f);
	// (a seed set by hand deals the same in every run: the run's own left out)
	if (G->vr_map_content_seed > 0.0f && qbi::cvar_hget (G->cvarh_vr_agrunt_repl_seed) == 0.0f)
	{
		// c = VR_AGR_Mod(c + 1 + VR_AGR_Mod(vr_map_content_seed, 30010), 30011); // (0: as before)
		t0 = c + 1.0f;
		c = qc::VR_AGR_Mod (t0 + qc::VR_AGR_Mod (G->vr_map_content_seed, 30010.0f), 30011.0f);
	}
	// vr_agr_s1 = 1 + VR_AGR_Mod(seed_x + 17 * c, 30268);
	G->vr_agr_s1 = 1.0f + qc::VR_AGR_Mod (seed.x + (17.0f * c), 30268.0f);
	// vr_agr_s2 = 1 + VR_AGR_Mod(seed_y + 29 * c, 30306);
	G->vr_agr_s2 = 1.0f + qc::VR_AGR_Mod (seed.y + (29.0f * c), 30306.0f);
	// vr_agr_s3 = 1 + VR_AGR_Mod(seed_x * 3 + seed_y + seed_z * 11 + c, 30322);
	G->vr_agr_s3 = 1.0f + qc::VR_AGR_Mod ((((seed.x * 3.0f) + seed.y) + (seed.z * 11.0f)) + c, 30322.0f);
	// VR_AGR_Rand();
	qc::VR_AGR_Rand ();
	// VR_AGR_Rand();
	qc::VR_AGR_Rand ();
	// };
}

// vr_armedrepl.qc:89
glm::vec3 VR_AGR_SeedOf (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_SeedOf);
	float h, n, i, t0, t4;
	glm::vec3 s;
	// float h = 7;
	h = 7.0f;
	// float n = strlen(mapname);
	n = bi::strlen (G->mapname);
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// h = VR_AGR_Mod(h * 31 + str2chr(mapname, i), 30011);
		t0 = h * 31.0f;
		h = qc::VR_AGR_Mod (t0 + bi::str2chr (G->mapname, i), 30011.0f);
		// }
		i = i + 1.0f;
	}
	// s_x = h;
	s.x = h;
	// s_y = VR_AGR_Mod(fabs(rint(e.origin_x)) * 7 + fabs(rint(e.origin_y)) * 13 + fabs(rint(e.origin_z)) * 3, 30011);
	t0 = qbi::fabs (qbi::rint (E (e)->origin.x)) * 7.0f;
	t4 = qbi::fabs (qbi::rint (E (e)->origin.y)) * 13.0f;
	t0 = t0 + t4;
	t4 = qbi::fabs (qbi::rint (E (e)->origin.z)) * 3.0f;
	s.y = qc::VR_AGR_Mod (t0 + t4, 30011.0f);
	// s_z = kind + 1;
	s.z = kind + 1.0f;
	// return s;
	return s;
}

// vr_armedrepl.qc:113
void VR_AGR_MaybeBayonet (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_MaybeBayonet);
	float chance, ternary, ternary_77503, ternary_77504, k1, k2, k3, r, t0;
	int p, t2;
	glm::vec3 fits;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// if(!p || g.vr_ag_prop2 || !p.weaponinst || p.weaponinst.wi_attach || VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE)
	t2 = E (g_)->vr_ag_prop2.ofs ();
	t0 = QCPP_ENOT (p) || QF (t2);
	if (!QI (t0))
	{
		t2 = QI (QCPP_ENOT (E (p)->weaponinst));
	}
	t0 = t0 || QF (t2);
	if (!QI (t0))
	{
		t2 = QI (E (E (p)->weaponinst)->wi_attach);
	}
	t0 = t0 || QF (t2);
	if (!QI (t0))
	{
		t2 = QI (qc::VR_AG_Class (E (p)->weapon) == 1.0f);
	}
	if (t0 || QF (t2))
	{
		// return;
		return;
	}
	// float chance = cvar_hget(skill < 1 ? cvarh_vr_agrunt_bayonet_chance_easy : skill < 2 ? cvarh_vr_agrunt_bayonet_chance_normal :
	if (G->skill < 1.0f)
	{
		ternary = G->cvarh_vr_agrunt_bayonet_chance_easy;
	}
	else
	{
		if (G->skill < 2.0f)
		{
			ternary_77503 = G->cvarh_vr_agrunt_bayonet_chance_normal;
			// skill < 3 ? cvarh_vr_agrunt_bayonet_chance_hard : cvarh_vr_agrunt_bayonet_chance_nm);
		}
		else
		{
			if (G->skill < 3.0f)
			{
				ternary_77504 = G->cvarh_vr_agrunt_bayonet_chance_hard;
			}
			else
			{
				ternary_77504 = G->cvarh_vr_agrunt_bayonet_chance_nm;
			}
			ternary_77503 = ternary_77504;
		}
		ternary = ternary_77503;
	}
	chance = qbi::cvar_hget (ternary);
	// if(chance <= 0)
	if (chance <= 0.0f)
	{
		// return;
		return;
	}
	// vector fits = attachinfo(AD_WeaponModel(p.weapon, p.weaponflags, p.weaponinst), VR_ATT_BAYONET, 0);
	F (OFS_PARM0) = qc::AD_WeaponModel (E (p)->weapon, E (p)->weaponflags, E (p)->weaponinst).bits ();
	F (OFS_PARM1) = qk::VR_ATT_BAYONET;
	F (OFS_PARM2) = 0.0f;
	QCPP_BUILTIN (686469, 3, 126); // attachinfo
	fits = QV (OFS_RETURN);
	// if(fits_x <= 0)
	if (fits.x <= 0.0f)
	{
		// return; // (a gun no bayonet fits: the flare gun, the chainsaw, a pistol with no mount)
		return;
	}
	// float k1 = vr_agr_s1; // (the replacements' own sequence kept as it was)
	k1 = G->vr_agr_s1;
	// float k2 = vr_agr_s2;
	k2 = G->vr_agr_s2;
	// float k3 = vr_agr_s3;
	k3 = G->vr_agr_s3;
	// VR_AGR_SeedSet(VR_AGR_SeedOf(g, 900 + g.vr_ag_kind));
	qc::VR_AGR_SeedSet (qc::VR_AGR_SeedOf (g_, 900.0f + E (g_)->vr_ag_kind));
	// float r = VR_AGR_Rand();
	r = qc::VR_AGR_Rand ();
	// vr_agr_s1 = k1;
	G->vr_agr_s1 = k1;
	// vr_agr_s2 = k2;
	G->vr_agr_s2 = k2;
	// vr_agr_s3 = k3;
	G->vr_agr_s3 = k3;
	// if(r >= chance)
	if (r >= chance)
	{
		// return;
		return;
	}
	// p.weaponinst.wi_attach = VR_ATT_BAYONET;
	E (p)->weaponinst.set (&qfields::wi_attach, qk::VR_ATT_BAYONET);
	// vr_agr_bayonets = vr_agr_bayonets + 1;
	G->vr_agr_bayonets = G->vr_agr_bayonets + 1.0f;
	// VR_AG_Log(sprintf("spawned with a bayonet on its %s (chance %.2f at skill %g)", p.netname, chance, skill));
	qc::VR_AG_Log (
	    Str (QI (bi::sprintf (qstr::spawned_with_a_bayonet_on_its, E (p)->netname.bits (), chance, G->skill).bits ())));
	// };
}

// vr_armedrepl.qc:153
float VR_AGR_InScope ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_InScope);
	float c, t0;
	// float c = cvar_hget(cvarh_vr_campaign);
	c = qbi::cvar_hget (G->cvarh_vr_campaign);
	// if(AD_Rules() || c == 6)
	t0 = qc::AD_Rules ();
	if (t0 || (c == 6.0f))
	{
		// return cvar_hget(cvarh_vr_agrunt_repl_ad) != 0;
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_ad) != 0.0f;
		return t0;
	}
	// if(c == 1 || c == 2)
	if ((c == 1.0f) || (c == 2.0f))
	{
		// return cvar_hget(cvarh_vr_agrunt_repl_mp) != 0;
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_mp) != 0.0f;
		return t0;
	}
	// return cvar_hget(cvarh_vr_agrunt_repl_id) != 0;
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_id) != 0.0f;
	return t0;
}

// vr_armedrepl.qc:173
float VR_AGR_ADVariant (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_ADVariant);
	float t0, t1;
	// return AD_Rules() && (e.spawnflags & (8192 | 4096));
	t0 = qc::AD_Rules ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (e)->spawnflags & (int)12288.0f);
	}
	return t0 && t1;
}

// vr_armedrepl.qc:179
float VR_AGR_MapIndex ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_MapIndex);
	float n, best, i, c, before, v, j, t0, t1;
	if (askedStorage.get ().map >= 0)
	{
		return static_cast<float> (askedStorage.get ().map);
	}
	// float n = strlen(mapname);
	n = bi::strlen (G->mapname);
	// float best = 0;
	best = 0.0f;
	// for(i = 1; i + 1 < n; i++)
	i = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i + 1.0f) < n))
			break;
		// float c = str2chr(mapname, i);
		c = bi::str2chr (G->mapname, i);
		// float before = str2chr(mapname, i - 1);
		before = bi::str2chr (G->mapname, i - 1.0f);
		// if(c == 109 && before >= 48 && before <= 57) // ('m' after a digit)
		t0 = (c == 109.0f) && (before >= 48.0f);
		t1 = before <= 57.0f;
		if (t0 && t1)
		{
			// float v = 0;
			v = 0.0f;
			// float j = i + 1;
			j = i + 1.0f;
			// while(j < n && str2chr(mapname, j) >= 48 && str2chr(mapname, j) <= 57)
			for (;;)
			{
				frame.loop ();
				t0 = j < n;
				if (QI (t0))
				{
					t1 = bi::str2chr (G->mapname, j) >= 48.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = bi::str2chr (G->mapname, j) <= 57.0f;
				}
				if (!(t0 && t1))
					break;
				// v = v * 10 + (str2chr(mapname, j) - 48);
				t0 = v * 10.0f;
				t1 = bi::str2chr (G->mapname, j) - 48.0f;
				v = t0 + t1;
				// j = j + 1;
				j = j + 1.0f;
			}
			// }
			// if(j > i + 1)
			if (j > (i + 1.0f))
			{
				// best = v;
				best = v;
			}
			// }
		}
		i = i + 1.0f;
	}
	// return best;
	return best;
}

// vr_armedrepl.qc:206
float VR_AGR_NativeOf (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NativeOf);
	float ternary;
	// float(float kind) VR_AGR_NativeOf = { return kind == VR_AM_ENFORCER ? WID_ENFRIFLE : WID_GRUNTGUN; };
	if (kind == qk::VR_AM_ENFORCER)
	{
		ternary = 16.0f;
		return ternary;
	}
	ternary = 15.0f;
	return ternary;
}

// vr_armedrepl.qc:210
float VR_AGR_Owned (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Owned);
	int p;
	bool t0;
	if (askedStorage.get ().arms == qvr::loadouts::Arms::All)
	{
		return qc::VR_Pack_WeaponAvailable (wid);
	}
	if (askedStorage.get ().arms == qvr::loadouts::Arms::None)
	{
		return wid == WID_FIST || wid == WID_AXE || wid == WID_SHOTGUN ? 1.0f : 0.0f; // (every player is eligible for them)
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(VR_WeaponUtil_EntIsEligibleForWeapon(p, wid))
		t0 = qc::VR_WeaponUtil_EntIsEligibleForWeapon (Ent (p), wid) != 0.0f;
		if (t0)
		{
			// return TRUE;
			return 1.0f;
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_armedrepl.qc:225
float VR_AGR_TierCode (float t, float i)
{
	const FnFrame frame (fnum::VR_AGR_TierCode);
	float ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// if(t == 1)
	if (t == 1.0f)
	{
		// return i == 0 ? WID_SHOTGUN : i == 1 ? WID_NAILPISTOL : -1;
		if (i == 0.0f)
		{
			ternary = 4.0f;
			return ternary;
		}
		if (i == 1.0f)
		{
			ternary_77502 = 29.0f;
		}
		else
		{
			ternary_77502 = -1.0f;
		}
		ternary = ternary_77502;
		return ternary;
	}
	// if(t == 2)
	if (t == 2.0f)
	{
		// return i == 0 ? WID_SUPER_SHOTGUN : i == 1 ? WID_NAILGUN : i == 2 ? WID_SUPER_NAILGUN : -1;
		if (i == 0.0f)
		{
			ternary_77503 = 5.0f;
			return ternary_77503;
		}
		if (i == 1.0f)
		{
			ternary_77504 = 6.0f;
		}
		else
		{
			if (i == 2.0f)
			{
				ternary_77505 = 7.0f;
			}
			else
			{
				ternary_77505 = -1.0f;
			}
			ternary_77504 = ternary_77505;
		}
		ternary_77503 = ternary_77504;
		return ternary_77503;
	}
	// if(i == 0) { return WID_GRENADE_LAUNCHER; }
	if (i == 0.0f)
	{
		return 8.0f;
	}
	// if(i == 1) { return WID_ROCKET_LAUNCHER; }
	if (i == 1.0f)
	{
		return 10.0f;
	}
	// if(i == 2) { return WID_LIGHTNING; }
	if (i == 2.0f)
	{
		return 11.0f;
	}
	// if(i == 3) { return WID_AXE; }
	if (i == 3.0f)
	{
		return 2.0f;
	}
	// if(i == 4) { return WID_SWORD; }
	if (i == 4.0f)
	{
		return 13.0f;
	}
	// if(i == 5) { return WID_CROWBAR; }
	if (i == 5.0f)
	{
		return 17.0f;
	}
	// if(i == 6) { return WID_CHAINSAW; }
	if (i == 6.0f)
	{
		return 14.0f;
	}
	// if(i == 7) { return WID_MJOLNIR; }
	if (i == 7.0f)
	{
		return 3.0f;
	}
	// if(i == 8) { return WID_LASER_CANNON; }
	if (i == 8.0f)
	{
		return 12.0f;
	}
	// if(i == 9) { return WID_PROXIMITY_GUN; }
	if (i == 9.0f)
	{
		return 9.0f;
	}
	// if(i == 10) { return WID_ADROCKET; }
	if (i == 10.0f)
	{
		return 20.0f;
	}
	// if(i == 11) { return WID_ADGRENADE; }
	if (i == 11.0f)
	{
		return 21.0f;
	}
	// if(i == 12) { return WID_ADPLASMA; }
	if (i == 12.0f)
	{
		return 22.0f;
	}
	// if(i == 13) { return WID_ADDEFENDER; }
	if (i == 13.0f)
	{
		return 23.0f;
	}
	// if(i == 14) { return WID_ADCENTURION; }
	if (i == 14.0f)
	{
		return 25.0f;
	}
	// if(i == 15) { return WID_ADCROSSBOW; }
	if (i == 15.0f)
	{
		return 28.0f;
	}
	// if(i == 16) { return WID_REVOLVER; } // (the heavy revolver: rare, vr_revolver.qc)
	if (i == 16.0f)
	{
		return 31.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_armedrepl.qc:257
float VR_AGR_Eligible (float t, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Eligible);
	float t0;
	// if(!VR_AG_Decode(code))
	t0 = qc::VR_AG_Decode (code);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(t == 1)
	if (t == 1.0f)
	{
		// return TRUE;
		return 1.0f;
	}
	// if(VR_IsADGun(code))
	t0 = qc::VR_IsADGun (code) != 0.0f;
	if (QI (t0))
	{
		// return AD_Rules();
		return qc::AD_Rules ();
	}
	// return cvar_hget(cvarh_vr_run_wildweapons) || VR_AGR_Owned(vr_ag_dec_wid); // (Wild Weaponry: owned or not)
	t0 = qbi::cvar_hget (G->cvarh_vr_run_wildweapons);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_AGR_Owned (G->vr_ag_dec_wid);
	}
	return t0 || F (OFS_RETURN);
}

// vr_armedrepl.qc:275
float VR_AGR_RareOk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_RareOk);
	float from, t0, t1;
	// float from = cvar_hget(cvarh_vr_agrunt_repl_rare_map);
	from = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_rare_map);
	// return cvar_hget(cvarh_vr_run_wildweapons) || from <= 0 || VR_AGR_MapIndex() >= max(1, from);
	t0 = qbi::cvar_hget (G->cvarh_vr_run_wildweapons);
	t1 = from <= 0.0f;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qc::VR_AGR_MapIndex ();
		t1 = t1 >= qbi::max_ (1.0f, from);
	}
	return t0 || t1;
}

// vr_armedrepl.qc:281
float VR_AGR_TierCount (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_TierCount);
	float n, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; VR_AGR_TierCode(t, i) >= 0; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t0 = qc::VR_AGR_TierCode (t, i) >= 0.0f;
		if (!t0)
			break;
		// if(VR_AGR_Eligible(t, VR_AGR_TierCode(t, i)))
		F (OFS_RETURN) = qc::VR_AGR_TierCode (t, i);
		t0 = qc::VR_AGR_Eligible (t, F (OFS_RETURN)) != 0.0f;
		if (t0)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_armedrepl.qc:299
float VR_AGR_TierPick (float t, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_TierPick);
	float n, ternary, ternary_77503, k, i, code, t0;
	// float n = t == 1 ? vr_agr_n1 : t == 2 ? vr_agr_n2 : vr_agr_n3;
	if (t == 1.0f)
	{
		ternary = G->vr_agr_n1;
	}
	else
	{
		if (t == 2.0f)
		{
			ternary_77503 = G->vr_agr_n2;
		}
		else
		{
			ternary_77503 = G->vr_agr_n3;
		}
		ternary = ternary_77503;
	}
	n = ternary;
	// if(n < 1)
	if (n < 1.0f)
	{
		// return -1;
		return -1.0f;
	}
	// float k = min(n - 1, floor(r * n));
	t0 = n - 1.0f;
	k = qbi::min_ (t0, qbi::floor (r * n));
	// for(i = 0; VR_AGR_TierCode(t, i) >= 0; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t0 = qc::VR_AGR_TierCode (t, i) >= 0.0f;
		if (!QI (t0))
			break;
		// float code = VR_AGR_TierCode(t, i);
		code = qc::VR_AGR_TierCode (t, i);
		// if(VR_AGR_Eligible(t, code))
		t0 = qc::VR_AGR_Eligible (t, code) != 0.0f;
		if (QI (t0))
		{
			// if(k < 1)
			if (k < 1.0f)
			{
				// return code;
				return code;
			}
			// k = k - 1;
			k = k - 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_armedrepl.qc:322
float VR_AGR_Unit (float x)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Unit);
	// float(float x) VR_AGR_Unit = { return min(1, max(0, x)); };
	return qbi::min_ (1.0f, qbi::max_ (0.0f, x));
}

// vr_armedrepl.qc:326
float VR_AGR_SkillMult ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_SkillMult);
	float sk, h, ternary, ternary_77502, ternary_77503;
	// float sk = rint(skill);
	sk = qbi::rint (G->skill);
	// float h = sk <= 0 ? cvarh_vr_agrunt_repl_skill0 : (sk == 1 ? cvarh_vr_agrunt_repl_skill1
	if (sk <= 0.0f)
	{
		ternary = G->cvarh_vr_agrunt_repl_skill0;
	}
	else
	{
		if (sk == 1.0f)
		{
			ternary_77502 = G->cvarh_vr_agrunt_repl_skill1;
			// : (sk == 2 ? cvarh_vr_agrunt_repl_skill2 : cvarh_vr_agrunt_repl_skill3));
		}
		else
		{
			if (sk == 2.0f)
			{
				ternary_77503 = G->cvarh_vr_agrunt_repl_skill2;
			}
			else
			{
				ternary_77503 = G->cvarh_vr_agrunt_repl_skill3;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	h = ternary;
	// return max(0, cvar_hget(h));
	return qbi::max_ (0.0f, qbi::cvar_hget (h));
}

// vr_armedrepl.qc:335
float VR_AGR_Varied ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Varied);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float t0;
	// return cvar_hget(cvarh_vr_agrunt_repl_common) > 0 || cvar_hget(cvarh_vr_agrunt_repl_uncommon) > 0 || cvar_hget(cvarh_vr_agrunt_repl_rare) > 0 ||
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_common) > 0.0f;
	if (!QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_uncommon) > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_rare) > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// cvar_hget(cvarh_vr_agrunt_repl_dual) > 0 || cvar_hget(cvarh_vr_agrunt_repl_gunaxe) > 0;
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_dual) > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_gunaxe) > 0.0f;
	}
	return t0 || t1;
}

// vr_armedrepl.qc:346
float VR_AGR_TierAt (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_TierAt);
	float ternary, ternary_77501, ternary_77502;
	// return r < vr_agr_cr ? 3 : r < vr_agr_cr + vr_agr_cu ? 2 : r < vr_agr_cr + vr_agr_cu + vr_agr_cc ? 1 : 0;
	if (r < G->vr_agr_cr)
	{
		ternary = 3.0f;
		return ternary;
	}
	if (r < (G->vr_agr_cr + G->vr_agr_cu))
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		if (r < ((G->vr_agr_cr + G->vr_agr_cu) + G->vr_agr_cc))
		{
			ternary_77502 = 1.0f;
		}
		else
		{
			ternary_77502 = 0.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedrepl.qc:353
float VR_AGR_SideBlade (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_SideBlade);
	float wa, wd, ternary;
	// float wa = max(0, cvar_hget(cvarh_vr_agrunt_w_axe));
	wa = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_axe));
	// float wd = max(0, cvar_hget(cvarh_vr_agrunt_w_dagger));
	wd = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_dagger));
	// if(wd <= 0)
	if (wd <= 0.0f)
	{
		// return WID_AXE;
		return 2.0f;
	}
	// return r * (wa + wd) < wa ? WID_AXE : VR_AG_CODE_DAGGER;
	if ((r * (wa + wd)) < wa)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = qk::VR_AG_CODE_DAGGER;
	return ternary;
}

// vr_armedrepl.qc:376
float VR_AKN_GunOk (float t, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKN_GunOk);
	float c, t0;
	bool t1;
	// if(code == WID_ADCROSSBOW || code == WID_CHAINSAW || (t == 3 && !VR_AGR_RareOk()) || !VR_AGR_Eligible(t, code))
	t1 = code == 14.0f;
	t0 = (code == 28.0f) || t1;
	if (!QI (t0))
	{
		t1 = t == 3.0f && !qc::VR_AGR_RareOk ();
	}
	if ((t0 || t1) || !qc::VR_AGR_Eligible (t, code))
	{
		// return FALSE;
		return 0.0f;
	}
	// float c = VR_AG_Class(vr_ag_dec_wid);
	c = qc::VR_AG_Class (G->vr_ag_dec_wid);
	// return c != VR_AG_CLASS_MELEE && c != VR_AG_CLASS_FISTS;
	return (c != 1.0f) && (c != 0.0f);
}

// vr_armedrepl.qc:387
float VR_AKN_GunAt (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKN_GunAt);
	float t, i;
	bool t0;
	// for(t = 1; t <= 3; t++)
	t = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t <= 3.0f))
			break;
		// for(i = 0; VR_AGR_TierCode(t, i) >= 0; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			t0 = qc::VR_AGR_TierCode (t, i) >= 0.0f;
			if (!t0)
				break;
			// if(VR_AKN_GunOk(t, VR_AGR_TierCode(t, i)))
			F (OFS_RETURN) = qc::VR_AGR_TierCode (t, i);
			t0 = qc::VR_AKN_GunOk (t, F (OFS_RETURN)) != 0.0f;
			if (t0)
			{
				// if(k < 1)
				if (k < 1.0f)
				{
					// return VR_AGR_TierCode(t, i);
					return qc::VR_AGR_TierCode (t, i);
				}
				// k = k - 1;
				k = k - 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// }
		t = t + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_armedrepl.qc:408
float VR_AKN_GunCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKN_GunCount);
	float n, t, i;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// for(t = 1; t <= 3; t++)
	t = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t <= 3.0f))
			break;
		// for(i = 0; VR_AGR_TierCode(t, i) >= 0; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			t0 = qc::VR_AGR_TierCode (t, i) >= 0.0f;
			if (!t0)
				break;
			// if(VR_AKN_GunOk(t, VR_AGR_TierCode(t, i)))
			F (OFS_RETURN) = qc::VR_AGR_TierCode (t, i);
			t0 = qc::VR_AKN_GunOk (t, F (OFS_RETURN)) != 0.0f;
			if (t0)
			{
				// n = n + 1;
				n = n + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// }
		t = t + 1.0f;
	}
	// return n;
	return n;
}

// vr_armedrepl.qc:428
void VR_AKN_Pick (float, glm::vec3 seed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKN_Pick);
	float ws, wx, ternary, wc, ternary_77507, wg, ternary_77509, r, r2, rk, t0;
	// VR_AGR_SeedSet(seed);
	qc::VR_AGR_SeedSet (seed);
	// vr_agr_code = WID_SWORD;
	G->vr_agr_code = 13.0f;
	// vr_agr_code2 = 0;
	G->vr_agr_code2 = 0.0f;
	// vr_agr_gunaxe = 0;
	G->vr_agr_gunaxe = 0.0f;
	// vr_agr_tier = 0;
	G->vr_agr_tier = 0.0f;
	// vr_akn_ngun = VR_AKN_GunCount();
	G->vr_akn_ngun = qc::VR_AKN_GunCount ();
	// float ws = max(0, cvar_hget(cvarh_vr_rangedknights_w_sword));
	ws = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_rangedknights_w_sword));
	// float wx = (VR_AG_Decode(WID_ADCROSSBOW) && AD_Rules()) ? max(0, cvar_hget(cvarh_vr_rangedknights_w_crossbow)) : 0;
	t0 = qc::VR_AG_Decode (28.0f);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::AD_Rules ();
	}
	if (t0 && F (OFS_RETURN))
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_rangedknights_w_crossbow));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	wx = ternary;
	// float wc = VR_AG_Decode(WID_CHAINSAW) ? max(0, cvar_hget(cvarh_vr_rangedknights_w_chainsaw)) : 0;
	t0 = qc::VR_AG_Decode (14.0f) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_rangedknights_w_chainsaw));
		ternary_77507 = t0;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	wc = ternary_77507;
	// float wg = vr_akn_ngun > 0 ? max(0, cvar_hget(cvarh_vr_rangedknights_w_gun)) : 0;
	if (G->vr_akn_ngun > 0.0f)
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_rangedknights_w_gun));
		ternary_77509 = t0;
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	wg = ternary_77509;
	// float r = VR_AGR_Rand() * (ws + wx + wc + wg);
	r = qc::VR_AGR_Rand () * (((ws + wx) + wc) + wg);
	// float r2 = VR_AGR_Rand();
	r2 = qc::VR_AGR_Rand ();
	// float rk = VR_AGR_Rand();
	rk = qc::VR_AGR_Rand ();
	// if(ws + wx + wc + wg <= 0 || r < ws)
	if (((((ws + wx) + wc) + wg) <= 0.0f) || (r < ws))
	{
		// if(r2 < VR_AGR_Unit(cvar_hget(cvarh_vr_rangedknights_dual)))
		t0 = r2 < qc::VR_AGR_Unit (qbi::cvar_hget (G->cvarh_vr_rangedknights_dual));
		if (QI (t0))
		{
			// vr_agr_code2 = WID_SWORD; // (two swords: VR_AG_Pairs' one-handed blades)
			G->vr_agr_code2 = 13.0f;
		}
		// return;
		return;
	}
	// if(r < ws + wx)
	if (r < (ws + wx))
	{
		// vr_agr_code = WID_ADCROSSBOW;
		G->vr_agr_code = 28.0f;
		// vr_agr_tier = 1;
		G->vr_agr_tier = 1.0f;
		// if(r2 < VR_AGR_Unit(cvar_hget(cvarh_vr_rangedknights_xbow_sword)))
		t0 = r2 < qc::VR_AGR_Unit (qbi::cvar_hget (G->cvarh_vr_rangedknights_xbow_sword));
		if (QI (t0))
		{
			// vr_agr_code2 = WID_SWORD; // (the crossbow and his sword: VR_AGR_GunAxe's gun and blade)
			G->vr_agr_code2 = 13.0f;
			// vr_agr_gunaxe = 1;
			G->vr_agr_gunaxe = 1.0f;
		}
		// return;
		return;
	}
	// if(r < ws + wx + wc)
	if (r < ((ws + wx) + wc))
	{
		// vr_agr_code = WID_CHAINSAW;
		G->vr_agr_code = 14.0f;
		// vr_agr_tier = 2;
		G->vr_agr_tier = 2.0f;
		// return;
		return;
	}
	// vr_agr_code = VR_AKN_GunAt(min(vr_akn_ngun - 1, floor(rk * vr_akn_ngun)));
	t0 = G->vr_akn_ngun - 1.0f;
	G->vr_agr_code = qc::VR_AKN_GunAt (qbi::min_ (t0, qbi::floor (rk * G->vr_akn_ngun)));
	// vr_agr_tier = 3;
	G->vr_agr_tier = 3.0f;
	// if(vr_agr_code < 0)
	if (G->vr_agr_code < 0.0f)
	{
		// vr_agr_code = WID_SWORD;
		G->vr_agr_code = 13.0f;
		// vr_agr_tier = 0;
		G->vr_agr_tier = 0.0f;
	}
	// };
}

// vr_armedrepl.qc:476
float VR_AKN_IsKnight (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKN_IsKnight);
	float t0;
	// float(float kind) VR_AKN_IsKnight = { return kind == VR_AM_KNIGHT || kind == VR_AM_DKNIGHT || kind == VR_AM_DGUARD || kind == VR_AM_DCROSSBOW; };
	t0 = (kind == qk::VR_AM_KNIGHT) || (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (kind == qk::VR_AM_DGUARD);
	return t0 || (kind == qk::VR_AM_DCROSSBOW);
}

// What the settings give one of `kind`, no loadout rule asked (vr_agr_code, vr_agr_code2, vr_agr_gunaxe, vr_agr_tier).
// vr_armedrepl.qc:481
static void VR_AGR_SettingsPick (float kind, glm::vec3 seed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Pick);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float native, m, rareOk, ternary, ternary_77507, ternary_77508, sum, t, rw, rd, rg, w1, f1, k, t2, c2,
	    ternary_77519, t0;
	if (kind == armed::ogre || kind == qk::VR_AM_DGUARD || kind == qk::VR_AM_DCROSSBOW ||
	    (qc::VR_AKN_IsKnight (kind) != 0.0f && qbi::cvar_hget (G->cvarh_vr_run_rangedknights) == 0.0f))
	{
		const qvr::loadouts::Loadout own = ownOf (kind);
		qc::VR_AGR_SeedSet (seed);
		G->vr_agr_code = static_cast<float> (own.code);
		G->vr_agr_code2 = static_cast<float> (own.code2);
		G->vr_agr_gunaxe = own.code2 != 0 ? 1.0f : 0.0f;
		G->vr_agr_tier = 0.0f;
		return;
	}
	// if(VR_AKN_IsKnight(kind))
	t0 = qc::VR_AKN_IsKnight (kind) != 0.0f;
	if (QI (t0))
	{
		// VR_AKN_Pick(kind, seed);
		qc::VR_AKN_Pick (kind, seed);
		// return;
		return;
	}
	// VR_AGR_SeedSet(seed);
	qc::VR_AGR_SeedSet (seed);
	// float native = VR_AGR_NativeOf(kind);
	native = qc::VR_AGR_NativeOf (kind);
	// vr_agr_code = native;
	G->vr_agr_code = native;
	// vr_agr_code2 = 0;
	G->vr_agr_code2 = 0.0f;
	// vr_agr_gunaxe = 0;
	G->vr_agr_gunaxe = 0.0f;
	// vr_agr_tier = 0;
	G->vr_agr_tier = 0.0f;
	// float m = VR_AGR_SkillMult();
	m = qc::VR_AGR_SkillMult ();
	// vr_agr_n1 = VR_AGR_TierCount(1);
	G->vr_agr_n1 = qc::VR_AGR_TierCount (1.0f);
	// vr_agr_n2 = VR_AGR_TierCount(2);
	G->vr_agr_n2 = qc::VR_AGR_TierCount (2.0f);
	// vr_agr_n3 = VR_AGR_TierCount(3);
	G->vr_agr_n3 = qc::VR_AGR_TierCount (3.0f);
	// float rareOk = VR_AGR_RareOk();
	rareOk = qc::VR_AGR_RareOk ();
	// vr_agr_cr = (rareOk && (vr_agr_n3 > 0)) ? VR_AGR_Unit(cvar_hget(cvarh_vr_agrunt_repl_rare) * m) : 0;
	if (rareOk && (G->vr_agr_n3 > 0.0f))
	{
		t0 = qc::VR_AGR_Unit (qbi::cvar_hget (G->cvarh_vr_agrunt_repl_rare) * m);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agr_cr = ternary;
	// vr_agr_cu = (vr_agr_n2 > 0) ? VR_AGR_Unit(cvar_hget(cvarh_vr_agrunt_repl_uncommon) * m) : 0;
	if (G->vr_agr_n2 > 0.0f)
	{
		t0 = qc::VR_AGR_Unit (qbi::cvar_hget (G->cvarh_vr_agrunt_repl_uncommon) * m);
		ternary_77507 = t0;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	G->vr_agr_cu = ternary_77507;
	// vr_agr_cc = (vr_agr_n1 > 0) ? VR_AGR_Unit(cvar_hget(cvarh_vr_agrunt_repl_common) * m) : 0;
	if (G->vr_agr_n1 > 0.0f)
	{
		t0 = qc::VR_AGR_Unit (qbi::cvar_hget (G->cvarh_vr_agrunt_repl_common) * m);
		ternary_77508 = t0;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	G->vr_agr_cc = ternary_77508;
	// float sum = vr_agr_cr + vr_agr_cu + vr_agr_cc;
	sum = (G->vr_agr_cr + G->vr_agr_cu) + G->vr_agr_cc;
	// if(sum > 1)
	if (sum > 1.0f)
	{
		// vr_agr_cr = vr_agr_cr / sum;
		G->vr_agr_cr = G->vr_agr_cr / sum;
		// vr_agr_cu = vr_agr_cu / sum;
		G->vr_agr_cu = G->vr_agr_cu / sum;
		// vr_agr_cc = vr_agr_cc / sum;
		G->vr_agr_cc = G->vr_agr_cc / sum;
	}
	// float t = VR_AGR_TierAt(VR_AGR_Rand());
	t = qc::VR_AGR_TierAt (qc::VR_AGR_Rand ());
	// float rw = VR_AGR_Rand();
	rw = qc::VR_AGR_Rand ();
	// float rd = VR_AGR_Rand();
	rd = qc::VR_AGR_Rand ();
	// float rg = VR_AGR_Rand();
	rg = qc::VR_AGR_Rand ();
	// if(t > 0)
	if (t > 0.0f)
	{
		// vr_agr_code = VR_AGR_TierPick(t, rw);
		G->vr_agr_code = qc::VR_AGR_TierPick (t, rw);
		// vr_agr_tier = t;
		G->vr_agr_tier = t;
	}
	// if(!VR_AG_Decode(vr_agr_code))
	t0 = qc::VR_AG_Decode (G->vr_agr_code);
	if (!QI (t0))
	{
		// vr_agr_code = native;
		G->vr_agr_code = native;
		// vr_agr_tier = 0;
		G->vr_agr_tier = 0.0f;
		// VR_AG_Decode(native);
		qc::VR_AG_Decode (native);
	}
	// float w1 = vr_ag_dec_wid;
	w1 = G->vr_ag_dec_wid;
	// float f1 = vr_ag_dec_flags;
	f1 = G->vr_ag_dec_flags;
	// if(rd < VR_AGR_Unit(cvar_hget(cvarh_vr_agrunt_repl_dual) * m) && VR_AG_Pairable(w1, f1) && !VR_AG_Big(w1, f1))
	t0 = rd < qc::VR_AGR_Unit (qbi::cvar_hget (G->cvarh_vr_agrunt_repl_dual) * m) && qc::VR_AG_Pairable (w1, f1);
	if (QI (t0))
	{
		t1 = !qc::VR_AG_Big (w1, f1);
	}
	if (t0 && t1)
	{
		// for(k = 0; k < 12 && vr_agr_code2 == 0; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!((k < 12.0f) && (G->vr_agr_code2 == 0.0f)))
			{
				return;
			}
			// float t2 = VR_AGR_TierAt(VR_AGR_Rand());
			t2 = qc::VR_AGR_TierAt (qc::VR_AGR_Rand ());
			// float c2 = t2 > 0 ? VR_AGR_TierPick(t2, VR_AGR_Rand()) : native;
			if (t2 > 0.0f)
			{
				F (OFS_RETURN) = qc::VR_AGR_Rand ();
				t0 = qc::VR_AGR_TierPick (t2, F (OFS_RETURN));
				ternary_77519 = t0;
			}
			else
			{
				ternary_77519 = native;
			}
			c2 = ternary_77519;
			// if(c2 > 0 && VR_AG_Decode(c2) && VR_AG_Pairs(w1, f1, vr_ag_dec_wid, vr_ag_dec_flags))
			t0 = c2 > 0.0f && qc::VR_AG_Decode (c2);
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AG_Pairs (w1, f1, G->vr_ag_dec_wid, G->vr_ag_dec_flags);
			}
			if (t0 && F (OFS_RETURN))
			{
				// vr_agr_code2 = c2;
				G->vr_agr_code2 = c2;
			}
			// }
			k = k + 1.0f;
		}
	}
	// else if(rg < VR_AGR_Unit(cvar_hget(cvarh_vr_agrunt_repl_gunaxe) * m) && VR_AG_DualGun(w1, f1))
	t0 = rg < qc::VR_AGR_Unit (qbi::cvar_hget (G->cvarh_vr_agrunt_repl_gunaxe) * m);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AG_DualGun (w1, f1);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vr_agr_code2 = VR_AGR_SideBlade(VR_AGR_Rand()); // (its own roll, the last: every other loadout as before)
		G->vr_agr_code2 = qc::VR_AGR_SideBlade (qc::VR_AGR_Rand ());
		// vr_agr_gunaxe = 1;
		G->vr_agr_gunaxe = 1.0f;
	}
	// };
}

// The settings' pick, then the loadout rules on it. The settings' random sequence goes on as if there were none.
// `one`: the monster it is for, whose own weapons may not be its row's (ownOfOne); null: any of `kind`.
static qvr::loadouts::Loadout VR_AGR_RuledPick (float kind, glm::vec3 seed, Ent one = Ent {})
{
	QCPP_VM ();
	VR_AGR_SettingsPick (kind, seed);
	const bool variant = one && armed::ogreVariant (one->vr_hum_variant);
	if (variant)
	{
		const qvr::loadouts::Loadout own = ownOfOne (one, kind);
		G->vr_agr_code = static_cast<float> (own.code);
		G->vr_agr_code2 = static_cast<float> (own.code2);
		G->vr_agr_gunaxe = 0.0f;
	}
	qvr::loadouts::Loadout got {.code = static_cast<int> (G->vr_agr_code), .code2 = static_cast<int> (G->vr_agr_code2)};
	got.rule = variant ? 0 : -1;
	if (!ruled (kind))
	{
		return got;
	}
	const float s1 = G->vr_agr_s1, s2 = G->vr_agr_s2, s3 = G->vr_agr_s3;
	qc::VR_AGR_SeedSet (seed);
	const za::U64 own = (static_cast<za::U64> (G->vr_agr_s1) << 32) ^ (static_cast<za::U64> (G->vr_agr_s2) << 16) ^
	                    static_cast<za::U64> (G->vr_agr_s3);
	G->vr_agr_s1 = s1;
	G->vr_agr_s2 = s2;
	G->vr_agr_s3 = s3;
	const float sk = qbi::rint (G->skill);
	const qvr::loadouts::Situation at {.skill = sk <= 0.0f   ? 0
	                                            : sk >= 3.0f ? 3
	                                                         : static_cast<int> (sk),
	                                   .map = static_cast<int> (qc::VR_AGR_MapIndex ()),
	                                   .eligible = ruleEligible,
	                                   .owns = ruleOwns,
	                                   .holds = ruleHolds,
	                                   .pairs = rulePairs};
	qvr::loadouts::apply (static_cast<int> (kind), at, own, got);
	if (got.rule >= 0 || got.rule2 >= 0)
	{
		G->vr_agr_code = static_cast<float> (got.code);
		G->vr_agr_code2 = static_cast<float> (got.code2);
		G->vr_agr_gunaxe = got.code2 > 0 && codeMelee (got.code) != codeMelee (got.code2) ? 1.0f : 0.0f;
	}
	return got;
}

// The one pick of an armed humanoid's loadout, a map's replacement or not (vr_agr_code, vr_agr_code2: its right hand's
// armed code and its left's, 0 empty; vr_agr_gunaxe: .vr_ag_gunaxe): `kind` an armed row, `seed` any numbers: the same
// ones, the same loadout. Outside a map's replacements: VR_AGR_PrecacheRules (kind) as the map loads.
void VR_AGR_Pick (float kind, glm::vec3 seed)
{
	(void)VR_AGR_RuledPick (kind, seed);
}

bool VR_AGR_RollRules (Ent self, float kind)
{
	QCPP_VM ();
	if (!ruled (kind))
	{
		return false;
	}
	const glm::vec3 seed = qc::VR_AGR_SeedOf (self, kind);
	self.set (&qfields::vr_agr_seed, seed);
	if (!qc::VR_Player ())
	{
		self.set (&qfields::vr_agr_pending, 1.0f); // (the map's own: its own weapons till a player is in: VR_AGR_Frame)
		G->vr_agr_npending = G->vr_agr_npending + 1.0f;
		return false;
	}
	(void)VR_AGR_RuledPick (kind, seed, self);
	self.set (&qfields::weapon, G->vr_agr_code);
	self.set (&qfields::weaponflags, 0.0f);
	self.set (&qfields::weapon2, G->vr_agr_code2);
	self.set (&qfields::weaponflags2, 0.0f);
	self.set (&qfields::vr_ag_gunaxe, G->vr_agr_gunaxe);
	return true;
}

// `count` more spawns rolled for the Loadout Rules window, on `skill` and map number `map`.
void VR_AGR_Odds (int kind, int skill, int map, qvr::loadouts::Arms arms, int count, qvr::loadouts::Odds& out)
{
	QCPP_VM ();
	const float keepSkill = G->skill;
	G->skill = static_cast<float> (skill);
	askedStorage.get () = {.map = map, .arms = arms};
	const auto row = [] (int code)
	{
		const int w = code > 0 ? qvr::loadouts::weaponOfCode (code) : -1;
		return w >= 0 ? w : qvr::loadouts::weaponCount ();
	};
	for (int i = 0; i < count; i++)
	{
		vm->qcpp_iters = 0; // (each a run of its own for the runaway check)
		const int n = out.rolls++;
		const glm::vec3 seed (static_cast<float> ((n * 7919 + 11) % 30011),
		                      static_cast<float> ((n * 10457 + 5) % 29989),
		                      static_cast<float> (kind + 1));
		const qvr::loadouts::Loadout got = VR_AGR_RuledPick (static_cast<float> (kind), seed);
		out.usual += got.rule < 0 && got.rule2 < 0 ? 1 : 0;
		out.right[row (got.code)]++;
		out.left[row (got.code2)]++;
		if (got.rule >= 0)
		{
			out.rule[got.rule]++;
		}
		if (got.rule2 >= 0 && got.rule2 != got.rule)
		{
			out.rule[got.rule2]++;
		}
	}
	askedStorage.get () = {};
	G->skill = keepSkill;
}

void VR_AGR_Census ()
{
	QCPP_VM ();
	unsigned hash = 2166136261u;
	int count = 0;
	for (Ent e = bi::nextent (G->world); e; e = bi::nextent (e))
	{
		if (!E (e)->vr_ag_prop)
		{
			continue;
		}
		const Ent one = E (e)->vr_ag_prop, two = E (e)->vr_ag_prop2;
		const int kind = static_cast<int> (E (e)->vr_ag_kind), w1 = static_cast<int> (E (one)->weapon),
		          f1 = static_cast<int> (E (one)->weaponflags), w2 = two ? static_cast<int> (E (two)->weapon) : 0;
		const glm::vec3 seed = E (e)->vr_agr_seed;
		Con_Printf ("loadouts: kind %d from %g %g: %d (flags %d), %d\n", kind, seed.x, seed.y, w1, f1, w2);
		unsigned mine = 2166136261u; // (summed: the edicts' order left out)
		for (const int v : {kind, static_cast<int> (seed.x), static_cast<int> (seed.y), w1, f1, w2})
		{
			mine = (mine ^ static_cast<unsigned> (v)) * 16777619u;
		}
		hash += mine;
		count++;
	}
	Con_Printf ("loadouts: %s: %d armed, hash %08x\n",
	            bi::strlen (G->mapname) > 0.0f ? PR_GetString (G->mapname.id ()) : "?",
	            count,
	            hash);
}

// vr_armedrepl.qc:552
void VR_AGR_MarkNative (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_MarkNative);
	float native;
	int t1 = I (87644); // (read before written on a path: the VM's slot)
	int t0;
	if (E (g_)->vr_ag_kind == armed::ogre)
	{
		qc::VR_AM_OgreOwn (g_); // (its launcher, whatever its other hand holds)
		return;
	}
	if (qc::VR_AKN_IsKnight (E (g_)->vr_ag_kind) != 0.0f)
	{
		return; // (runpreset2: a knight's never a native gun's, whose firing is a grunt's or an enforcer's own frames)
	}
	// float native = VR_AGR_NativeOf(g.vr_ag_kind);
	native = qc::VR_AGR_NativeOf (E (g_)->vr_ag_kind);
	// if(g.vr_ag_prop && g.vr_ag_prop.weapon == native)
	t0 = E (g_)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop)->weapon == native);
	}
	if (QF (t0) && QF (t1))
	{
		// g.vr_ag_prop.vr_ag_native = 1;
		t1 = QCPP_ADDRESS (E (g_)->vr_ag_prop, fld::vr_ag_native, 687285);
		QCPP_STOREP (t1, I (617));
	}
	// if(g.vr_ag_prop2 && g.vr_ag_prop2.weapon == native)
	t0 = E (g_)->vr_ag_prop2.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop2)->weapon == native);
	}
	if (QF (t0) && QF (t1))
	{
		// g.vr_ag_prop2.vr_ag_native = 1;
		E (g_)->vr_ag_prop2.set (&qfields::vr_ag_native, 1.0f);
	}
	// };
}

// vr_armedrepl.qc:567
float VR_AGR_Replace (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Replace);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float t0;
	int ternary, me;
	// if(vr_am_spawning || vr_agr_hold > 0 || !cvar_hget(cvarh_vr_agrunt_repl))
	if ((G->vr_am_spawning || (G->vr_agr_hold > 0.0f)) || !qbi::cvar_hget (G->cvarh_vr_agrunt_repl))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.classname != (kind == VR_AM_ENFORCER ? "monster_enforcer" : "monster_army") || self.vr_mg3_infected ||
	t0 = E (G->self)->classname.bits ();
	if (kind == qk::VR_AM_ENFORCER)
	{
		ternary = qstr::monster_enforcer.id ();
	}
	else
	{
		ternary = qstr::monster_army.id ();
	}
	t1 = E (G->self)->vr_mg3_infected;
	t0 = QCPP_SNE (QI (t0), ternary) || t1;
	if (!QI (t0))
	{
		// (!VR_OtherFlags() && (self.spawnflags & (SPAWNFLAG_TRIGGER_SPAWN | SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE))) ||
		t1 = !qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)49152.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// !VR_AGR_InScope() || VR_AGR_ADVariant(self))
		t1 = !qc::VR_AGR_InScope ();
	}
	if ((t0 || t1) || qc::VR_AGR_ADVariant (G->self))
	{
		// return FALSE;
		return 0.0f;
	}
	// self.vr_agr = 1;
	// (2: the map names its weapon: no loadout rule asked)
	const bool mapArmed = E (G->self)->weapon != 0.0f || E (G->self)->weapon2 != 0.0f;
	game::self ().set (&qfields::vr_agr, mapArmed ? 2.0f : 1.0f);
	// (runpreset2: an enforcer Promote Humanoids made of a grunt rolls the grunt's gun: its loadout as that kind)
	const float rollKind = qc::VR_RunPromote_RollKind (G->self, kind);
	// self.vr_agr_seed = VR_AGR_SeedOf(self, kind);
	QSETV (OFS_RETURN, qc::VR_AGR_SeedOf (G->self, rollKind));
	QSETV3 (G->self, fld::vr_agr_seed, 687340, QV (OFS_RETURN));
	// self.weapon = VR_AGR_NativeOf(kind);
	F (OFS_RETURN) = qc::VR_AGR_NativeOf (rollKind);
	game::self ().set (&qfields::weapon, F (OFS_RETURN));
	// self.weaponflags = 0;
	game::self ().set (&qfields::weaponflags, 0.0f);
	// self.weapon2 = 0;
	game::self ().set (&qfields::weapon2, 0.0f);
	// self.weaponflags2 = 0;
	game::self ().set (&qfields::weaponflags2, 0.0f);
	// if(VR_AGR_Varied())
	t0 = qc::VR_AGR_Varied () != 0.0f || (!mapArmed && ruled (rollKind));
	if (QI (t0))
	{
		// if(VR_Player())
		t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
		if (QI (t0))
		{
			// VR_AGR_Pick(kind, self.vr_agr_seed); // (a spawner's, a player in: rolled now)
			(mapArmed ? VR_AGR_SettingsPick : qc::VR_AGR_Pick) (rollKind, E (G->self)->vr_agr_seed);
			// self.weapon = vr_agr_code;
			game::self ().set (&qfields::weapon, G->vr_agr_code);
			// self.weapon2 = vr_agr_code2;
			game::self ().set (&qfields::weapon2, G->vr_agr_code2);
			// self.vr_ag_gunaxe = vr_agr_gunaxe;
			game::self ().set (&qfields::vr_ag_gunaxe, G->vr_agr_gunaxe);
			// else
			// self.vr_agr_pending = 1; // (the map's own: before any player, its own gun meanwhile)
		}
		else
		{
			game::self ().set (&qfields::vr_agr_pending, 1.0f);
			// vr_agr_npending = vr_agr_npending + 1;
			G->vr_agr_npending = G->vr_agr_npending + 1.0f;
			// entity me = self;
		}
	}
	me = G->self.ofs ();
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn (kind);
	// if(me.vr_ag)
	if (E (me)->vr_ag != 0.0f)
	{
		// VR_AGR_MarkNative(me);
		qc::VR_AGR_MarkNative (Ent (me));
		// vr_agr_made = vr_agr_made + 1;
		G->vr_agr_made = G->vr_agr_made + 1.0f;
	}
	// return TRUE;
	return 1.0f;
}

// `self` spawned as id's own ogre, never its armed version (a test's).
void VR_AGR_StockOgre (Ent self)
{
	QCPP_VM ();
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::monster_ogre (self);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
}

// vr_armedrepl.qc:613
float VR_AKN_Replace ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKN_Replace);
	float kind, ternary, ternary_77501, ternary_77502, t1;
	int t0;
	// float kind = self.classname == "monster_knight" ? VR_AM_KNIGHT : self.classname == "monster_hell_knight" ? VR_AM_DKNIGHT : -1;
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_knight))
	{
		ternary = qk::VR_AM_KNIGHT;
	}
	else
	{
		if (QCPP_SEQ (E (G->self)->classname, qstr::monster_hell_knight))
		{
			ternary_77501 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else if (QCPP_SEQ (E (G->self)->classname, qstr::monster_ogre) && E (G->self)->vr_mg3_mon == 0.0f)
		{
			ternary_77501 = armed::ogre;
		}
		else
		{
			ternary_77501 = -1.0f;
		}
		ternary = ternary_77501;
	}
	kind = ternary;
	// if(vr_am_spawning || vr_agr_hold > 0 || kind < 0 || self.vr_mg3_infected ||
	t0 = QI ((G->vr_am_spawning || (G->vr_agr_hold > 0.0f)) || (kind < 0.0f));
	t1 = E (G->self)->vr_mg3_infected;
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		// !cvar_hget(kind == VR_AM_KNIGHT ? cvarh_vr_agknight : cvarh_vr_agdknight))
		if (kind == qk::VR_AM_KNIGHT)
		{
			ternary_77502 = G->cvarh_vr_agknight;
		}
		else
		{
			ternary_77502 = G->cvarh_vr_agdknight;
		}
		t1 = kind == armed::ogre ? qvr::vr_agogre.value == 0.0f : !qbi::cvar_hget (ternary_77502);
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & (2 | SPAWNFLAG_TRIGGER_SPAWN | SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)))
	t0 = QI (!qc::VR_OtherFlags ());
	if (t0)
	{
		// (2: a knight's a statue; an ogre's Rogue's multi-grenade one, below)
		t1 = (float)((int)E (G->self)->spawnflags & (kind == armed::ogre ? 49152 : 49154));
	}
	if (QF (t0) && t1)
	{
		// return FALSE; // (a statue; a trigger's copies: their maker keeps its own spawn)
		return 0.0f;
	}
	// if(!VR_AGR_InScope() || VR_AGR_ADVariant(self))
	t0 = QI (!qc::VR_AGR_InScope ());
	if (!t0)
	{
		F (OFS_RETURN) = qc::VR_AGR_ADVariant (G->self);
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		// return FALSE; // (a campaign switched off, as the grunts; AD's own variants never)
		return 0.0f;
	}
	if (kind == armed::ogre)
	{
		const Ent me = G->self;
		if (!qc::VR_OtherFlags () && (static_cast<int> (me->spawnflags) & 2) != 0)
		{
			return qc::VR_HUM_Replace (armed::ogreBoss); // (Rogue's, its multi-grenades its launcher's)
		}
		const bool rolled = me->weapon == 0.0f && me->weapon2 == 0.0f && qc::VR_AGR_RollRules (me, kind);
		qc::monster_vr_ogre (); // (its own chainsaw and launcher, the rules' weapons or the map's "weapon"s)
		if (rolled)
		{
			qc::VR_AGR_MarkNative (me);
		}
		return 1.0f;
	}
	// (runpreset2: one Promote Humanoids made of a grunt or an enforcer holds its old kind's gun, rolled as
	// VR_AGR_Replace rolls it for that kind; of a knight, the knight's roll)
	const float rollKind = qc::VR_RunPromote_RollKind (G->self, kind);
	if (rollKind != kind && !QI (qc::VR_AKN_IsKnight (rollKind)))
	{
		QSETV (OFS_RETURN, qc::VR_AGR_SeedOf (G->self, rollKind));
		QSETV3 (G->self, fld::vr_agr_seed, 687443, QV (OFS_RETURN));
		game::self ().set (&qfields::weapon, qc::VR_AGR_NativeOf (rollKind));
		game::self ().set (&qfields::weaponflags, 0.0f);
		game::self ().set (&qfields::weapon2, 0.0f);
		game::self ().set (&qfields::weaponflags2, 0.0f);
		if (qc::VR_AGR_Varied () != 0.0f || ruled (rollKind))
		{
			if (bi::find (G->world, fld::classname, qstr::player))
			{
				qc::VR_AGR_Pick (rollKind, E (G->self)->vr_agr_seed);
				game::self ().set (&qfields::weapon, G->vr_agr_code);
				game::self ().set (&qfields::weapon2, G->vr_agr_code2);
				game::self ().set (&qfields::vr_ag_gunaxe, G->vr_agr_gunaxe);
			}
			else
			{
				game::self ().set (&qfields::vr_agr_pending, 1.0f);
				G->vr_agr_npending = G->vr_agr_npending + 1.0f;
			}
		}
	}
	// if(!self.weapon)
	else if (!QI (E (G->self)->weapon))
	{
		// self.weapon = WID_SWORD;
		game::self ().set (&qfields::weapon, 13.0f);
		// if(cvar_hget(cvarh_vr_run_rangedknights)) // (Ranged Knights: his pool's roll, as a grunt replacement's)
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_run_rangedknights) != 0.0f || ruled (rollKind) ? 1.0f : 0.0f);
		if (t0)
		{
			// self.vr_agr_seed = VR_AGR_SeedOf(self, kind);
			QSETV (OFS_RETURN, qc::VR_AGR_SeedOf (G->self, rollKind));
			QSETV3 (G->self, fld::vr_agr_seed, 687443, QV (OFS_RETURN));
			// if(VR_Player())
			t0 = QI (bi::find (G->world, fld::classname, qstr::player).bits ());
			if (t0)
			{
				// VR_AKN_Pick(kind, self.vr_agr_seed);
				qc::VR_AGR_Pick (rollKind, E (G->self)->vr_agr_seed);
				// self.weapon = vr_agr_code;
				game::self ().set (&qfields::weapon, G->vr_agr_code);
				// self.weapon2 = vr_agr_code2;
				game::self ().set (&qfields::weapon2, G->vr_agr_code2);
				// self.vr_ag_gunaxe = vr_agr_gunaxe;
				game::self ().set (&qfields::vr_ag_gunaxe, G->vr_agr_gunaxe);
				// else
				// self.vr_agr_pending = 1; // (the map's own: before any player, his sword meanwhile: VR_AGR_Frame)
			}
			else
			{
				game::self ().set (&qfields::vr_agr_pending, 1.0f);
				// vr_agr_npending = vr_agr_npending + 1;
				G->vr_agr_npending = G->vr_agr_npending + 1.0f;
				// VR_AM_Spawn(kind);
			}
		}
	}
	qc::VR_AM_Spawn (kind);
	// return TRUE;
	return 1.0f;
}

// vr_armedrepl.qc:654
void VR_AGR_Unmake (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Unmake);
	// if(!p)
	if (!p)
	{
		// return;
		return;
	}
	// if(p.weaponinst)
	if (E (p)->weaponinst)
	{
		// remove(p.weaponinst);
		bi::remove (E (p)->weaponinst);
	}
	// p.weaponinst = world;
	p.set (&qfields::weaponinst, G->world);
	// remove(p);
	bi::remove (p);
	// };
}

// vr_armedrepl.qc:669
void VR_AGR_Resolve (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Resolve);
	float want, want2, flags;
	int inst, ternary_77506, ternary_77507, ternary_77508;
	// g.vr_agr_pending = 0;
	g_.set (&qfields::vr_agr_pending, 0.0f);
	// (runpreset2: a promoted one rolls as the kind it was: VR_RunPromote_RollKind)
	const float rollKind = qc::VR_RunPromote_RollKind (g_, E (g_)->vr_ag_kind);
	// VR_AGR_Pick(g.vr_ag_kind, g.vr_agr_seed);
	if (E (g_)->vr_agr == 2.0f)
	{
		VR_AGR_SettingsPick (rollKind, E (g_)->vr_agr_seed);
	}
	else
	{
		(void)VR_AGR_RuledPick (rollKind, E (g_)->vr_agr_seed, g_);
	}
	// if(vr_agr_code == (VR_AKN_IsKnight(g.vr_ag_kind) ? WID_SWORD : VR_AGR_NativeOf(g.vr_ag_kind)) && vr_agr_code2 == 0)
	const qvr::loadouts::Loadout own = ownOfOne (g_, rollKind);
	if (G->vr_agr_code == static_cast<float> (own.code) && G->vr_agr_code2 == static_cast<float> (own.code2))
	{
		// return; // (its own gun, a knight's sword, as it spawned)
		return;
	}
	// entity oldself = self;
	// self = g;
	const SelfScope selfScope (g_);
	// VR_AGR_Unmake(self.vr_ag_prop);
	qc::VR_AGR_Unmake (Ent (QI (E (G->self)->vr_ag_prop.bits ())));
	// VR_AGR_Unmake(self.vr_ag_prop2);
	qc::VR_AGR_Unmake (Ent (QI (E (G->self)->vr_ag_prop2.bits ())));
	// self.vr_ag_prop = world;
	game::self ().set (&qfields::vr_ag_prop, G->world);
	// self.vr_ag_prop2 = world;
	game::self ().set (&qfields::vr_ag_prop2, G->world);
	// self.vr_ag_wid = -1;
	game::self ().set (&qfields::vr_ag_wid, -1.0f);
	// self.vr_ag_wid2 = -1;
	game::self ().set (&qfields::vr_ag_wid2, -1.0f);
	// self.vr_ag_dual = 0;
	game::self ().set (&qfields::vr_ag_dual, 0.0f);
	// self.vr_ag_gunaxe = vr_agr_gunaxe;
	game::self ().set (&qfields::vr_ag_gunaxe, G->vr_agr_gunaxe);
	// float want = vr_agr_code;
	want = G->vr_agr_code;
	// float want2 = vr_agr_code2;
	want2 = G->vr_agr_code2;
	// entity inst = world;
	inst = G->world.ofs ();
	// VR_AG_Decode(want);
	qc::VR_AG_Decode (want);
	// want = vr_ag_dec_wid;
	want = G->vr_ag_dec_wid;
	// float flags = vr_ag_dec_flags;
	flags = G->vr_ag_dec_flags;
	// if(vr_ag_dec_up)
	if (G->vr_ag_dec_up != 0.0f)
	{
		// inst = WeaponInst_New(0);
		inst = qc::WeaponInst_New (0.0f).ofs ();
		// inst.wi_adup = vr_ag_dec_up;
		qc::VR_AG_DecodedInst (Ent (inst));
		// inst.wi_clip = VR_AG_ClipOf(want, inst);
		Ent (inst).set (&qfields::wi_clip, qc::VR_AG_ClipOf (game::self (), want, Ent (inst)));
	}
	// self.vr_ag_code = vr_agr_code;
	game::self ().set (&qfields::vr_ag_code, G->vr_agr_code);
	// vr_ag_arm_rolled = want2 == 0; // (a flare gun too: its seed's next number, after its loadout's)
	G->vr_ag_arm_rolled = want2 == 0.0f;
	// vr_ag_arm_roll = VR_AGR_Rand();
	G->vr_ag_arm_roll = qc::VR_AGR_Rand ();
	// VR_AM_ArmAll(want, flags, inst, want2, 0);
	qc::VR_AM_ArmAll (want, flags, Ent (inst), want2, 0.0f);
	// VR_AGR_MarkNative(self);
	qc::VR_AGR_MarkNative (G->self);
	// VR_WP_Refit(self); // (its pack by its new loadout: no player has seen it yet)
	qc::VR_WP_Refit (G->self);
	// VR_HUM_Look(self); // (its recolour by it: vr_humrepl.qc)
	qc::VR_HUM_Look (G->self);
	// VR_AG_Log(sprintf("replacement rolled: %s%s%s", self.vr_ag_prop ? self.vr_ag_prop.netname : "fists",
	if (E (G->self)->vr_ag_prop)
	{
		ternary_77506 = E (E (G->self)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77506 = qstr::fists.id ();
		// self.vr_ag_prop2 ? " and " : "", self.vr_ag_prop2 ? self.vr_ag_prop2.netname : ""));
	}
	if (E (G->self)->vr_ag_prop2)
	{
		ternary_77507 = qstr::and_.id ();
	}
	else
	{
		ternary_77507 = qstr::empty.id ();
	}
	if (E (G->self)->vr_ag_prop2)
	{
		ternary_77508 = E (E (G->self)->vr_ag_prop2)->netname.id ();
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
	}
	qc::VR_AG_Log (
	    Str (QI (bi::sprintf (qstr::replacement_rolled_s_s_s, ternary_77506, ternary_77507, ternary_77508).bits ())));
	// self = oldself;
	// };
}

// vr_armedrepl.qc:712
void VR_AGR_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Frame);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float t0;
	int e, next;
	// if(vr_agr_npending <= 0 || !VR_Player())
	t0 = G->vr_agr_npending <= 0.0f;
	if (!QI (t0))
	{
		t1 = QCPP_ENOT (bi::find (G->world, fld::classname, qstr::player).ofs ());
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// vr_agr_npending = 0;
	G->vr_agr_npending = 0.0f;
	// entity e = findflags(world, vr_agr_pending, 1);
	e = bi::findflags (G->world, fld::vr_agr_pending, 1.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, vr_agr_pending, 1);
		next = bi::findflags (Ent (e), fld::vr_agr_pending, 1.0f).ofs ();
		// if(e.vr_ag && e.health > 0)
		t0 = E (e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// VR_AGR_Resolve(e);
			qc::VR_AGR_Resolve (Ent (e));
		}
		// e.vr_agr_pending = 0;
		Ent (e).set (&qfields::vr_agr_pending, 0.0f);
		// e = next;
		e = next;
	}
	// }
	// };
}

// vr_armedrepl.qc:733
void VR_AGR_PrecacheCode (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_PrecacheCode);
	float t0;
	// if(!VR_AG_Decode(code))
	t0 = qc::VR_AG_Decode (code);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// VR_ADGun_Placed(vr_ag_dec_wid);
	qc::VR_ADGun_Placed (G->vr_ag_dec_wid);
	// VR_ADMelee_Placed(vr_ag_dec_wid, vr_ag_dec_flags);
	qc::VR_ADMelee_Placed (G->vr_ag_dec_wid, G->vr_ag_dec_flags);
	// precache_model(AD_WeaponModel(vr_ag_dec_wid, vr_ag_dec_flags, world));
	bi::precache_model (Str (QI (qc::AD_WeaponModel (G->vr_ag_dec_wid, G->vr_ag_dec_flags, G->world).bits ())));
	// };
}

void VR_AGR_PrecacheRules (float kind)
{
	QCPP_VM ();
	for (const qvr::loadouts::Rule& rule : qvr::loadouts::of (static_cast<int> (kind)))
	{
		const float code = static_cast<float> (qvr::loadouts::weaponCode (rule.weapon));
		if (qc::VR_AG_Decode (code) == 0.0f)
		{
			continue; // (not in this game's data: never given)
		}
		qc::VR_AGR_PrecacheCode (code);
		if (G->vr_ag_dec_up < 0.0f)
		{
			bi::precache_model (qc::DW_VRModelOf (G->vr_ag_dec_wid));
		}
		else if (G->vr_ag_dec_up > 0.0f)
		{
			const Str model = qc::AD_VRModelName (G->vr_ag_dec_wid); // (an AD upgrade's own)
			qc::AD_EnsureVRModel (model);
			bi::precache_model (model);
		}
	}
}

// vr_armedrepl.qc:747
void VR_AGR_PrecacheArmour ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_PrecacheArmour);
	float k;
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// return;
		return;
	}
	// precache_model("progs/backpack.mdl"); // (a replacement's worn pack comes as its loadout is rolled: VR_WP_Refit)
	bi::precache_model (qstr::progs_backpack_mdl);
	// precache_sound(VR_WP_RIP_SOUND_FILE);
	bi::precache_sound (qstr::vr_pack_rip_wav);
	// for(k = 0; k < VR_AM_COUNT; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < qk::VR_AM_COUNT))
			break;
		// VR_AM_Row(k);
		qc::VR_AM_Row (k);
		// precache_model(vr_am_model);
		bi::precache_model (G->vr_am_model);
		// VR_AgArmor_PrecacheOf(vr_am_model);
		qc::VR_AgArmor_PrecacheOf (G->vr_am_model);
		// }
		k = k + 1.0f;
	}
	// };
}

// vr_armedrepl.qc:766
void VR_AGR_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_Precache);
	float t, i, k, code, t0, t1;
	const bool knights = qbi::cvar_hget (G->cvarh_vr_agknight) != 0.0f;
	const bool on[] = {qbi::cvar_hget (G->cvarh_vr_agrunt_repl) != 0.0f,
	                   qbi::cvar_hget (G->cvarh_vr_agrunt_repl) != 0.0f,
	                   knights,
	                   qbi::cvar_hget (G->cvarh_vr_agdknight) != 0.0f,
	                   knights,
	                   knights,
	                   qvr::vr_agogre.value != 0.0f};
	static_assert (sizeof (on) / sizeof (on[0]) == qvr::loadouts::kindCount);
	for (int row = 0; row < qvr::loadouts::kindCount; row++)
	{
		if (on[row])
		{
			qc::VR_AGR_PrecacheRules (static_cast<float> (row));
		}
	}
	// if(cvar_hget(cvarh_vr_run_rangedknights) && (cvar_hget(cvarh_vr_agknight) || cvar_hget(cvarh_vr_agdknight)))
	t0 = qbi::cvar_hget (G->cvarh_vr_run_rangedknights);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_agknight);
		if (!(t1 != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agdknight);
		}
		t1 = t1 || F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		// VR_AGR_PrecacheCode(WID_SWORD);
		qc::VR_AGR_PrecacheCode (13.0f);
		// VR_AGR_PrecacheCode(WID_CHAINSAW);
		qc::VR_AGR_PrecacheCode (14.0f);
		// if(AD_Rules())
		t0 = qc::AD_Rules () != 0.0f;
		if (QI (t0))
		{
			// VR_AGR_PrecacheCode(WID_ADCROSSBOW);
			qc::VR_AGR_PrecacheCode (28.0f);
		}
		// for(t = 1; t <= 3; t++)
		t = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(t <= 3.0f))
				break;
			// for(i = 0; VR_AGR_TierCode(t, i) >= 0; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				t0 = qc::VR_AGR_TierCode (t, i) >= 0.0f;
				if (!QI (t0))
					break;
				// if(!VR_IsADGun(VR_AGR_TierCode(t, i)) || AD_Rules())
				if (!qc::VR_IsADGun (qc::VR_AGR_TierCode (t, i)) || qc::AD_Rules ())
				{
					// VR_AGR_PrecacheCode(VR_AGR_TierCode(t, i));
					qc::VR_AGR_PrecacheCode (qc::VR_AGR_TierCode (t, i));
				}
				// }
				i = i + 1.0f;
			}
			// }
			t = t + 1.0f;
		}
		// precache_sound("weapons/lock4.wav");
		bi::precache_sound (qstr::weapons_lock4_wav);
		// precache_sound("weapons/pkup.wav");
		bi::precache_sound (qstr::weapons_pkup_wav);
		// VR_AG_PlayPrecache();
		qc::VR_AG_PlayPrecache ();
	}
	// if(!cvar_hget(cvarh_vr_agrunt_repl))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// for(k = 0; k < VR_AM_GUN_KINDS; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < qk::VR_AM_GUN_KINDS))
			break;
		// VR_AM_Row(k);
		qc::VR_AM_Row (k);
		// precache_model(vr_am_model);
		bi::precache_model (G->vr_am_model);
		// VR_AGR_PrecacheCode(VR_AGR_NativeOf(k));
		qc::VR_AGR_PrecacheCode (qc::VR_AGR_NativeOf (k));
		// }
		k = k + 1.0f;
	}
	// precache_sound("weapons/lock4.wav");
	bi::precache_sound (qstr::weapons_lock4_wav);
	// precache_sound("weapons/pkup.wav");
	bi::precache_sound (qstr::weapons_pkup_wav);
	// precache_sound("weapons/ax1.wav");
	bi::precache_sound (qstr::weapons_ax1_wav);
	// precache_sound("weapons/tink1.wav");
	bi::precache_sound (qstr::weapons_tink1_wav);
	// VR_AG_PlayPrecache();
	qc::VR_AG_PlayPrecache ();
	// if(!VR_AGR_Varied())
	t0 = qc::VR_AGR_Varied ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// for(t = 1; t <= 3; t++)
	t = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t <= 3.0f))
			break;
		// for(i = 0; VR_AGR_TierCode(t, i) >= 0; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			t0 = qc::VR_AGR_TierCode (t, i) >= 0.0f;
			if (!QI (t0))
				break;
			// float code = VR_AGR_TierCode(t, i);
			code = qc::VR_AGR_TierCode (t, i);
			// if(!VR_IsADGun(code) || AD_Rules())
			if (!qc::VR_IsADGun (code) || qc::AD_Rules ())
			{
				// VR_AGR_PrecacheCode(code);
				qc::VR_AGR_PrecacheCode (code);
			}
			// }
			i = i + 1.0f;
		}
		// }
		t = t + 1.0f;
	}
	// VR_AGR_PrecacheCode(WID_AXE);           // (a gun and a melee weapon's blades: VR_AGR_SideBlade)
	qc::VR_AGR_PrecacheCode (2.0f);
	// VR_AGR_PrecacheCode(VR_AG_CODE_DAGGER);
	qc::VR_AGR_PrecacheCode (qk::VR_AG_CODE_DAGGER);
	// };
}

// vr_armedrepl.qc:832
float VR_AGR_NativeAlone (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NativeAlone);
	int t1 = I (87644); // (read before written on a path: the VM's slot)
	int t0;
	if (E (g_)->vr_ag_kind == armed::ogre)
	{
		return 0.0f; // (its launcher is fired by its posed arms alone: no soldier's frames)
	}
	// float(entity g) VR_AGR_NativeAlone = { return g.vr_ag_prop && g.vr_ag_prop.vr_ag_native && !g.vr_ag_prop2; };
	t0 = E (g_)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_native);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop2));
	}
	return QF (t0) && QF (t1);
}

// vr_armedrepl.qc:836
float VR_AGR_NativeChance (Ent self, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NativeChance);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// if(self.vr_ag_kind == VR_AM_ENFORCER)
	if (self->vr_ag_kind == qk::VR_AM_ENFORCER)
	{
		// return r == RANGE_MELEE ? 0.9 : r == RANGE_NEAR ? 0.4 : r == RANGE_MID ? 0.1 : 0;
		if (r == qk::RANGE_MELEE)
		{
			ternary = 0.899999976f;
			return ternary;
		}
		if (r == qk::RANGE_NEAR)
		{
			ternary_77501 = 0.400000006f;
		}
		else
		{
			if (r == qk::RANGE_MID)
			{
				ternary_77502 = 0.100000001f;
			}
			else
			{
				ternary_77502 = 0.0f;
			}
			ternary_77501 = ternary_77502;
		}
		ternary = ternary_77501;
		return ternary;
	}
	// return r == RANGE_MELEE ? 0.9 : r == RANGE_NEAR ? 0.4 : r == RANGE_MID ? 0.05 : 0;
	if (r == qk::RANGE_MELEE)
	{
		ternary_77503 = 0.899999976f;
		return ternary_77503;
	}
	if (r == qk::RANGE_NEAR)
	{
		ternary_77504 = 0.400000006f;
	}
	else
	{
		if (r == qk::RANGE_MID)
		{
			ternary_77505 = 0.0500000007f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		ternary_77504 = ternary_77505;
	}
	ternary_77503 = ternary_77504;
	return ternary_77503;
}

// vr_armedrepl.qc:846
void VR_AGR_NativeFinished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NativeFinished);
	// if(self.vr_ag_kind == VR_AM_ENFORCER)
	if (self->vr_ag_kind == qk::VR_AM_ENFORCER)
	{
		// VR_AGAI_AttackFinished(2 * random()); // (vr_agrunt_ai_firerate: vr_armedgrunt_ai.qc)
		qc::VR_AGAI_AttackFinished (self, 2.0f * qbi::random ());
		// return;
		return;
	}
	// VR_AGAI_AttackFinished(1 + random());
	qc::VR_AGAI_AttackFinished (self, 1.0f + qbi::random ());
	// };
}

// vr_armedrepl.qc:858
float VR_AGR_NatFrame (float kind, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NatFrame);
	float ternary;
	// if(kind == VR_AM_ENFORCER)
	if (kind == qk::VR_AM_ENFORCER)
	{
		// if(s > 14) { return -1; }
		if (s > 14.0f)
		{
			return -1.0f;
		}
		// if(s <= 8) { return max(0, s - 2); }
		if (s <= 8.0f)
		{
			return qbi::max_ (0.0f, s - 2.0f);
		}
		// return s - 6;
		return s - 6.0f;
	}
	// return s > 9 ? -1 : s - 1;
	if (s > 9.0f)
	{
		ternary = -1.0f;
		return ternary;
	}
	ternary = s - 1.0f;
	return ternary;
}

// vr_armedrepl.qc:870
float VR_AGR_NatFires (float kind, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NatFires);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float t0;
	// if(kind == VR_AM_ENFORCER)
	if (kind == qk::VR_AM_ENFORCER)
	{
		// return s == 6 || s == 10;
		return (s == 6.0f) || (s == 10.0f);
	}
	// return s == 5 || ((s == 6 || s == 7) && cvar_hget(cvarh_vr_grunt_burst));
	t0 = s == 5.0f;
	if (!QI (t0))
	{
		t1 = ((s == 6.0f) || (s == 7.0f)) && qbi::cvar_hget (G->cvarh_vr_grunt_burst);
	}
	return t0 || t1;
}

// vr_armedrepl.qc:879
float VR_AGR_NatRefire (float kind, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NatRefire);
	int ternary;
	// float(float kind, float s) VR_AGR_NatRefire = { return kind == VR_AM_ENFORCER ? s == 14 : s == 7; };
	if (kind == qk::VR_AM_ENFORCER)
	{
		ternary = QI (s == 14.0f);
		return QF (ternary);
	}
	ternary = QI (s == 7.0f);
	return QF (ternary);
}

// vr_armedrepl.qc:882
void VR_AGR_NatRetry ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NatRetry);
	// void() VR_AGR_NatRetry = { self.vr_ag_nstep = self.vr_ag_nstep - 1; VR_AGR_NatStep(); }; // (its step again)
	game::self ().set (&qfields::vr_ag_nstep, E (G->self)->vr_ag_nstep - 1.0f);
	qc::VR_AGR_NatStep ();
}

// vr_armedrepl.qc:885
void VR_AGR_NatStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NatStep);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float s, idx, t0;
	int p;
	// float s = self.vr_ag_nstep + 1;
	s = E (G->self)->vr_ag_nstep + 1.0f;
	// self.vr_ag_nstep = s;
	game::self ().set (&qfields::vr_ag_nstep, s);
	// float idx = VR_AGR_NatFrame(self.vr_ag_kind, s);
	idx = qc::VR_AGR_NatFrame (E (G->self)->vr_ag_kind, s);
	// entity p = self.vr_ag_prop;
	p = E (G->self)->vr_ag_prop.ofs ();
	// if(idx < 0 || !VR_AGR_NativeAlone(self))
	if (idx < 0.0f || !qc::VR_AGR_NativeAlone (G->self))
	{
		// VR_AG_AfterAttack(); // (over, or its gun gone or a second taken mid-attack)
		qc::VR_AG_AfterAttack ();
		// return;
		return;
	}
	// VR_AM_Anim(VR_AM_A_ATK, idx, VR_AGR_NatStep);
	qc::VR_AM_Anim (game::self (), qk::VR_AM_A_ATK, idx, G->VR_AGR_NatStep);
	// ai_face();
	qc::ai_face (game::self ());
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// VR_AG_WalkFire(0.1, TRUE); // (walking as it fires: its fighting distance, vr_armedgrunt.qc)
	qc::VR_AG_WalkFire (game::self (), 0.100000001f, 1.0f);
	// if(s >= 3)
	if (s >= 3.0f)
	{
		// vr_ag_aim_mult = -1; // (its gun drawn on its target: no aim error, the monster's own shots have their own)
		G->vr_ag_aim_mult = -1.0f;
		// self.vr_ag_aim = VR_AG_AimDir(p.origin);
		QSETV (OFS_RETURN, qc::VR_AG_AimDir (game::self (), E (p)->origin));
		QSETV3 (G->self, fld::vr_ag_aim, 687907, QV (OFS_RETURN));
		// vr_ag_aim_mult = 0;
		G->vr_ag_aim_mult = 0.0f;
	}
	// if(VR_AGR_NatFires(self.vr_ag_kind, s))
	t0 = qc::VR_AGR_NatFires (E (G->self)->vr_ag_kind, s) != 0.0f;
	if (QI (t0))
	{
		// if((self.vr_ag_kind == VR_AM_ENFORCER || s == 5) && VR_AimCone_Wait(VR_AGR_NatRetry, VR_AIM_NARROW))
		if (((E (G->self)->vr_ag_kind == qk::VR_AM_ENFORCER) || (s == 5.0f)) &&
		    qc::VR_AimCone_Wait (game::self (), G->VR_AGR_NatRetry, qk::VR_AIM_NARROW))
		{
			// return;
			return;
		}
		// VR_AG_Shoot();
		qc::VR_AG_Shoot ();
	}
	// if(VR_AGR_NatRefire(self.vr_ag_kind, s) && skill == 3 && self.cnt != 1 && visible(self.enemy))
	t0 = qc::VR_AGR_NatRefire (E (G->self)->vr_ag_kind, s);
	t1 = G->skill == 3.0f;
	if (((t0 && t1) && E (G->self)->cnt != 1.0f) && qc::visible (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
	{
		// self.cnt = 1; // (SUB_CheckRefire's: once more on nightmare)
		game::self ().set (&qfields::cnt, 1.0f);
		// self.vr_ag_nstep = 0;
		game::self ().set (&qfields::vr_ag_nstep, 0.0f);
	}
	// };
}

// vr_armedrepl.qc:926
void VR_AGR_NativeAttack ()
{
	const FnFrame frame (fnum::VR_AGR_NativeAttack);
	// self.vr_ag_nstep = 0;
	game::self ().set (&qfields::vr_ag_nstep, 0.0f);
	// self.vr_ag_shots = 0;
	game::self ().set (&qfields::vr_ag_shots, 0.0f);
	// VR_AGR_NatStep();
	qc::VR_AGR_NatStep ();
	// };
}

// vr_armedrepl.qc:935
void VR_AGR_NativeShot (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_NativeShot);
	int laser, t0;
	glm::vec3 from, ternary, org, ternary_77509, aimAt, ternary_77515, ldir, ternary_77521, v0;
	// vector from = '0 0 0';
	from = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(p)
	// (bulletorigin, 2026-12-01, his words: "For armed humanoids, shots should come out of their weapon's muzzles."
	// Every native shot now leaves its drawn gun's muzzle, a single gun's too; before, only a dual wielder's or a
	// ragdoll's did, and a single gun's left the body (EnemyFireBullets' 10 units in front at 0.7 of its height, the
	// enforcer's laser 30 in front, 8.5 right, 16 up). The same muzzle as a picked-up gun's (VR_AG_SetHand).)
	if (p)
	{
		// VR_AG_PlaceProp(self, p);
		qc::VR_AG_PlaceProp (G->self, p);
		// from = VR_AG_DrawnMuzzle(p, vr_ag_rf_dir != '0 0 0' ? vr_ag_rf_dir : normalize(VR_AI_Origin(self.enemy) - p.origin));
		if (qvne (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary = G->vr_ag_rf_dir;
		}
		else
		{
			QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
			ternary = qbi::normalize (QV (OFS_RETURN) - E (p)->origin);
		}
		from = qc::VR_AG_DrawnMuzzle (p, ternary);
	}
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// vr_agr_native_fire = 1;
	G->vr_agr_native_fire = 1.0f;
	// vr_agr_native_from = from;
	G->vr_agr_native_from = from;
	if (E (p)->weapon == armed::grenadeLauncher) // (an armed ogre's: id's ogre's grenade)
	{
		qc::OgreFireGrenade (game::self ());
	}
	// if(p.weapon == WID_ENFRIFLE)
	else if (E (p)->weapon == 16.0f)
	{
		// vector org = from != '0 0 0' ? from : self.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
		if (qvne (from, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary_77509 = from;
		}
		else
		{
			v0 = E (G->self)->origin + (G->v_forward * 30.0f);
			ternary_77509 = (v0 + (G->v_right * 8.5f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
		}
		org = ternary_77509;
		// if(VR_AI_ShotReady(org))
		t0 = QI (qc::VR_AI_ShotReady (game::self (), org) != 0.0f);
		if (t0)
		{
			// vector aimAt = VR_AI_Origin(self.enemy) + ((self.enemy.flags & FL_CLIENT) ? '0 0 6' : '0 0 0');
			v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
			if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				ternary_77515 = glm::vec3 (0.0f, 0.0f, 6.0f);
			}
			else
			{
				ternary_77515 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			aimAt = v0 + ternary_77515;
			// if(VR_AG_XOn(self.enemy))
			t0 = QI (qc::VR_AG_XOn (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f);
			if (t0)
			{
				// VR_AG_Expose(FALSE);
				qc::VR_AG_Expose (game::self (), 0.0f);
				// aimAt = VR_AI_Origin(self.enemy) + self.vr_ag_xofs; // (the part of you it can hit: vr_agrunt_aim_exposed)
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
				aimAt = QV (OFS_RETURN) + E (G->self)->vr_ag_xofs;
			}
			// vector ldir = vr_ag_rf_dir != '0 0 0' ? vr_ag_rf_dir : aimAt - org; // (a ragdoll's: VR_AG_RagFire's line)
			if (qvne (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				ternary_77521 = G->vr_ag_rf_dir;
			}
			else
			{
				ternary_77521 = aimAt - org;
			}
			ldir = ternary_77521;
			// if(VR_AGAI_Accuracy() < 1 && vr_ag_rf_dir == '0 0 0')
			t0 = QI (qc::VR_AGAI_Accuracy (game::self ()) < 1.0f);
			if (QF (t0) && qveq (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// ldir = VR_AGAI_LaserError(ldir); // (vr_agrunt_ai_accuracy under 1: off by some of its aim error)
				ldir = qc::VR_AGAI_LaserError (game::self (), ldir);
				// makevectors(self.angles);
				bi::makevectors (E (G->self)->angles);
			}
			// entity laser = LaunchLaser(org, ldir);
			laser = qc::LaunchLaser (game::self (), org, ldir).ofs ();
			// laser.vr_ag_native = 1;
			Ent (laser).set (&qfields::vr_ag_native, 1.0f);
			// MG3_EnforcerAltLaser(org);
			qc::MG3_EnforcerAltLaser (game::self (), org);
			// vr_agr_shots_enf = vr_agr_shots_enf + 1;
			G->vr_agr_shots_enf = G->vr_agr_shots_enf + 1.0f;
		}
		// else
		// vr_fire_spread_extra = VR_AGAI_SpreadExtra(0); // (vr_agrunt_ai_accuracy: its bullets' spread; 0 at 1)
	}
	else
	{
		G->vr_fire_spread_extra = qc::VR_AGAI_SpreadExtra (game::self (), 0.0f);
		// if(cvar_hget(cvarh_vr_grunt_burst))
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_grunt_burst) != 0.0f);
		if (t0)
		{
			// army_burst_round();
			qc::army_burst_round ();
			// else
			// army_fire();
		}
		else
		{
			qc::army_fire ();
			// vr_fire_spread_extra = 0;
		}
		G->vr_fire_spread_extra = 0.0f;
		// vr_agr_native_fire = 0;
	}
	G->vr_agr_native_fire = 0.0f;
	// vr_agr_native_from = '0 0 0';
	G->vr_agr_native_from = glm::vec3 (0.0f, 0.0f, 0.0f);
	// weaponfired(p, -1); // its muzzle flash on the held weapon (vr_weaponfx.cpp)
	bi::weaponfired (p, -1.0f);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	// p.vr_ag_kick_at = time;
	p.set (&qfields::vr_ag_kick_at, G->time);
	// self.vr_ag_kick_at = time;
	game::self ().set (&qfields::vr_ag_kick_at, G->time);
	// self.vr_ag_shots = self.vr_ag_shots + 1;
	game::self ().set (&qfields::vr_ag_shots, E (G->self)->vr_ag_shots + 1.0f);
	// self.vr_ag_total_shots = self.vr_ag_total_shots + 1;
	game::self ().set (&qfields::vr_ag_total_shots, E (G->self)->vr_ag_total_shots + 1.0f);
	// p.vr_ag_total_shots = p.vr_ag_total_shots + 1;
	p.set (&qfields::vr_ag_total_shots, E (p)->vr_ag_total_shots + 1.0f);
	// vr_ag_shots_fired = vr_ag_shots_fired + 1;
	G->vr_ag_shots_fired = G->vr_ag_shots_fired + 1.0f;
	// };
}

// vr_armedrepl.qc:1008
// (ogrepress) How near an enemy makes `g_`, a gun and a blade with it, take the blade: a launcher's from where it cannot
// fire it, no distance between at which it does neither; out of patience (VR_AG_Rushing) at any.
static float BladeFrom (Ent g_)
{
	QCPP_VM ();
	const Ent a = g_->vr_ag_prop, b = g_->vr_ag_prop2;
	const float fire = qbi::max_ (a ? qc::VR_AG_FireMin (g_, E (a)->weapon) : 0.0f,
	                              b ? qc::VR_AG_FireMin (g_, E (b)->weapon) : 0.0f);
	return qbi::max_ (qk::VR_AGR_AXE_NEAR * qc::VR_AM_Rush (g_->vr_ag_kind), fire);
}

float VR_AGR_BladeFrom (Ent g_)
{
	return qc::VR_AG_Rushing (g_) ? 1.0e9f : BladeFrom (g_);
}

// ... and how far off that enemy makes it put the blade away for the gun again (as much further, no swapping to and fro).
float VR_AGR_GunFrom (Ent g_)
{
	QCPP_VM ();
	return qbi::max_ (150.0f * qc::VR_AM_Rush (g_->vr_ag_kind), BladeFrom (g_) + (150.0f - qk::VR_AGR_AXE_NEAR));
}

float VR_AGR_AxeNear (Ent g_, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_AxeNear);
	float t0;
	// float(entity g, float d) VR_AGR_AxeNear = { return g.vr_ag_gunaxe && g.vr_ag_prop2 && d < VR_AGR_AXE_NEAR; };
	t0 = E (g_)->vr_ag_gunaxe;
	t0 = t0 && E (g_)->vr_ag_prop2.bits ();
	return t0 && d < qc::VR_AGR_BladeFrom (g_);
}

// vr_armedrepl.qc:1012
void VR_AGR_GunAxe (float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGR_GunAxe);
	const Ent self = game::self ();
	float onAxe, rounds, ternary_77506, t0, t1;
	int a, b, gun, ternary;
	// entity a = self.vr_ag_prop;
	a = self->vr_ag_prop.ofs ();
	// entity b = self.vr_ag_prop2;
	b = self->vr_ag_prop2.ofs ();
	// if(!a || !b || self.vr_ag_tug_pl || self.vr_ag_took_at > 0)
	t0 = QCPP_ENOT (a) || QCPP_ENOT (b);
	t1 = self->vr_ag_tug_pl.bits ();
	if ((t0 || t1) || self->vr_ag_took_at > 0.0f)
	{
		// return;
		return;
	}
	// float onAxe = VR_AG_Class(a.weapon) == VR_AG_CLASS_MELEE;
	onAxe = qc::VR_AG_Class (E (a)->weapon) == 1.0f;
	// if(onAxe == (VR_AG_Class(b.weapon) == VR_AG_CLASS_MELEE))
	t0 = qc::VR_AG_Class (E (b)->weapon) == 1.0f;
	if (onAxe == t0)
	{
		// return; // (two guns or two blades: not a gun and an axe any more)
		return;
	}
	// entity gun = onAxe ? b : a;
	if (onAxe != 0.0f)
	{
		ternary = b;
	}
	else
	{
		ternary = a;
	}
	gun = ternary;
	// float rounds = gun.vr_ag_native || gun.weaponinst.wi_clip > 0 || (onAxe ? self.vr_ag_reserve2 : self.vr_ag_reserve) > 0;
	t0 = E (gun)->vr_ag_native;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (E (gun)->weaponinst)->wi_clip > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		if (onAxe != 0.0f)
		{
			ternary_77506 = self->vr_ag_reserve2;
		}
		else
		{
			ternary_77506 = self->vr_ag_reserve;
		}
		t1 = ternary_77506 > 0.0f;
	}
	rounds = t0 || t1;
	// if(!rounds)
	if (!QI (rounds))
	{
		if (!qc::VR_AG_DryFired (Ent (gun)))
		{
			return; // (its empty click first)
		}
		// if(onAxe)
		if (onAxe != 0.0f)
		{
			// VR_AG_Swap(self);
			qc::VR_AG_Swap (G->self);
		}
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// VR_AG_DropHeld(self, v_right * 90 + v_forward * 40 + '0 0 120');
		qc::VR_AG_DropHeld (G->self, ((G->v_right * 90.0f) + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 120.0f));
		// self.vr_agr_switches = self.vr_agr_switches + 1;
		self.set (&qfields::vr_agr_switches, self->vr_agr_switches + 1.0f);
		// VR_AG_Log("gun and axe: its gun spent: thrown away, the axe");
		qc::VR_AG_Log (qstr::gun_and_axe_its_gun_spent);
		// return;
		return;
	}
	if ((!onAxe) && (d < qc::VR_AGR_BladeFrom (self)))
	{
		// VR_AG_Swap(self);
		qc::VR_AG_Swap (G->self);
		// self.vr_agr_switches = self.vr_agr_switches + 1;
		self.set (&qfields::vr_agr_switches, self->vr_agr_switches + 1.0f);
		// VR_AG_Log(sprintf("gun and axe: the axe (%.0f away)", d));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::gun_and_axe_the_axe_0f, d).bits ())));
		// };
		return;
	}
	// else if(onAxe && d > VR_AGR_GUN_FAR && rounds)
	if ((onAxe && !qc::VR_AG_Rushing (self) && (d > qc::VR_AGR_GunFrom (self))) && rounds)
	{
		// VR_DRP_DropHeld(self, "its axe put away for its gun");
		qc::VR_DRP_DropHeld (G->self, qstr::its_axe_put_away_for_its);
		// VR_AG_Swap(self);
		qc::VR_AG_Swap (G->self);
		// self.vr_agr_switches = self.vr_agr_switches + 1;
		self.set (&qfields::vr_agr_switches, self->vr_agr_switches + 1.0f);
		// VR_AG_Log(sprintf("gun and axe: the gun (%.0f away)", d));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::gun_and_axe_the_gun_0f, d).bits ())));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGR_Mod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_Mod (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGR_Rand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_Rand ();
}
void VR_AGR_SeedSet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_SeedSet (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGR_SeedOf ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGR_SeedOf (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AGR_MaybeBayonet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_MaybeBayonet (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGR_InScope ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_InScope ();
}
void VR_AGR_ADVariant ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_ADVariant (Ent (I (OFS_PARM0)));
}
void VR_AGR_MapIndex ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_MapIndex ();
}
void VR_AGR_NativeOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_NativeOf (F (OFS_PARM0));
}
void VR_AGR_Owned ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_Owned (F (OFS_PARM0));
}
void VR_AGR_TierCode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_TierCode (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGR_Eligible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_Eligible (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGR_RareOk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_RareOk ();
}
void VR_AGR_TierCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_TierCount (F (OFS_PARM0));
}
void VR_AGR_TierPick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_TierPick (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGR_Unit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_Unit (F (OFS_PARM0));
}
void VR_AGR_SkillMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_SkillMult ();
}
void VR_AGR_Varied ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_Varied ();
}
void VR_AGR_TierAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_TierAt (F (OFS_PARM0));
}
void VR_AGR_SideBlade ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_SideBlade (F (OFS_PARM0));
}
void VR_AKN_GunOk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKN_GunOk (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AKN_GunAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKN_GunAt (F (OFS_PARM0));
}
void VR_AKN_GunCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKN_GunCount ();
}
void VR_AKN_Pick ()
{
	float* const qg = qcvm->globals;
	qc::VR_AKN_Pick (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AKN_IsKnight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKN_IsKnight (F (OFS_PARM0));
}
void VR_AGR_Pick ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_Pick (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGR_MarkNative ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_MarkNative (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGR_Replace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_Replace (F (OFS_PARM0));
}
void VR_AKN_Replace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKN_Replace ();
}
void VR_AGR_Unmake ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_Unmake (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGR_Resolve ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_Resolve (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGR_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_Frame ();
	QCPP_DONEG ();
}
void VR_AGR_PrecacheCode ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_PrecacheCode (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGR_PrecacheArmour ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_PrecacheArmour ();
	QCPP_DONEG ();
}
void VR_AGR_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_Precache ();
	QCPP_DONEG ();
}
void VR_AGR_NativeAlone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_NativeAlone (Ent (I (OFS_PARM0)));
}
void VR_AGR_NativeChance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_NativeChance (game::self (), F (OFS_PARM0));
}
void VR_AGR_NativeFinished ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_NativeFinished (game::self ());
	QCPP_DONEG ();
}
void VR_AGR_NatFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_NatFrame (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGR_NatFires ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_NatFires (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGR_NatRefire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_NatRefire (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGR_NatRetry ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_NatRetry ();
	QCPP_DONEG ();
}
void VR_AGR_NatStep ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_NatStep ();
	QCPP_DONEG ();
}
void VR_AGR_NativeAttack ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_NativeAttack ();
	QCPP_DONEG ();
}
void VR_AGR_NativeShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_NativeShot (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGR_AxeNear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGR_AxeNear (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGR_GunAxe ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGR_GunAxe (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
