// vr_wornpack.cpp -- the game code of QuakeC's vr_wornpack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/vr_stealth.h"
#include "decls/weapons.h"
#include "gview/vr_wornpack.h"
#include "game_fields.h"
#include "game_ent.h"
#include "decls/combat.h"
#include "vr_dmgflags.h"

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
constexpr int VR_WP_Log = 20490;
constexpr int VR_WP_Scale = 20491;
constexpr int VR_WP_Size = 20492;
constexpr int VR_WP_Place = 20493;
constexpr int VR_WP_Stock = 20494;
constexpr int VR_WP_Lose = 20495;
constexpr int VR_WP_Free = 20496;
constexpr int VR_WP_Off = 20497;
constexpr int VR_WP_Rip = 20498;
constexpr int VR_WP_HandPull = 20499;
constexpr int VR_WP_Lift = 20500;
constexpr int VR_WP_Pull = 20501;
constexpr int VR_WP_Pulls = 20502;
constexpr int VR_WP_Tug = 20503;
constexpr int VR_WP_Dead = 20504;
constexpr int VR_AG_RemoveWith = 20505;
constexpr int VR_WP_Think = 20506;
constexpr int VR_WP_Ranged = 20507;
constexpr int VR_WP_CarriesRanged = 20508;
constexpr int VR_WP_Packless = 20509;
constexpr int VR_WP_Spawn = 20510;
constexpr int VR_WP_Refit = 20511;
constexpr int VR_WP_Hit = 20512;
constexpr int VR_WP_Impact = 20513;
constexpr int VR_WP_Taken = 20514;
constexpr int VR_WP_HandOnPack = 20515;
constexpr int VR_WP_DeathLoot = 20516;
constexpr int item_vr_enfpack = 25218;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_landing_at_1f_m_s {72213}; // "a landing at %.1f m/s"
constexpr game::StrImm backpack {60523}; // "backpack"
constexpr game::StrImm blast {63823}; // "blast"
constexpr game::StrImm down_already {72202}; // "down already"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fire {55238}; // "fire"
constexpr game::StrImm gibbed {57819}; // "gibbed"
constexpr game::StrImm hand_g_s_hold_force_0f {72199}; // "hand %g's hold: force %.0f N, the held point %.2f units o..."
constexpr game::StrImm held_3f_s_pull_0f_n {72203}; // "held %.3f s: pull %.0f N (%g hands)"
constexpr game::StrImm hit {53771}; // "hit"
constexpr game::StrImm its_wearer_dead_takeable_shells_g {72205}; // "its wearer dead: takeable (shells %g nails %g)"
constexpr game::StrImm its_wearer_gone {72209}; // "its wearer gone"
constexpr game::StrImm its_wearer_removed_the_pack_with {72208}; // "its wearer removed: the pack with it"
constexpr game::StrImm landing {72214}; // "landing"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm pack_of_s_torn_off_s {72198}; // "pack of %s torn off (%s)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm pulled_at_0f_n_g_hands {72201}; // "pulled at %.0f N (%g hands): %s lifted by its pack (%s), ..."
constexpr game::StrImm pulled_at_0f_n_s_can {72200}; // "pulled at %.0f N: %s can't be lifted now"
constexpr game::StrImm s_has_a_lift_zone_on {72210}; // "%s has a lift zone on its model's pack"
constexpr game::StrImm s_lost_its_pack_alive_reserve {72197}; // "%s lost its pack alive: reserve now %g (shells in the pac..."
constexpr game::StrImm s_on_its_pack_1f_units {72212}; // "%s on its pack (%.1f units off): %.1f damage counted, %.1..."
constexpr game::StrImm s_removed_its_pack_with_it {72206}; // "%s removed: its pack with it"
constexpr game::StrImm s_wears_a_pack {72211}; // "%s wears a pack"
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm tug_0f_n_g_hands_main {72204}; // "tug: %.0f N (%g hands; main %.1f, off %.1f units)"
constexpr game::StrImm vr_adflame {70654}; // "vr_adflame"
constexpr game::StrImm vr_adpoison {70635}; // "vr_adpoison"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_fueltank_gone {72207}; // "vr_fueltank_gone"
constexpr game::StrImm vr_fueltank_worn {55117}; // "vr_fueltank_worn"
constexpr game::StrImm vr_wornpack {58772}; // "vr_wornpack"
constexpr game::StrImm wornpack_s_nl {72193}; // "wornpack: %s\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_wornpack.qc:46
void VR_WP_Log (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Log);
	bool t0;
	// if(cvar_hget(cvarh_vr_worn_backpack_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) != 0.0f;
	if (t0)
	{
		// dprint(sprintf("wornpack: %s\n", s));
		bi::dprint (bi::sprintf (qstr::wornpack_s_nl, s));
	}
	// };
}

// vr_wornpack.qc:55
float VR_WP_Scale (Ent pk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Scale);
	float s, ternary, ternary_77502, t0;
	// float s = VR_AM_KnightBody(pk.vr_ag_kind) ? cvar_hget(cvarh_vr_worn_backpack_knight_scale) :
	t0 = qc::VR_AM_KnightBody (E (pk)->vr_ag_kind) != 0.0f;
	if (E (pk)->vr_ag_kind == G->TRUE_) // (VR_AM_ENFORCER: its own pack, enfpack)
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_worn_backpack_enforcer_scale);
	}
	else if (QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_knight_scale);
		ternary = t0;
		// pk.vr_ag_kind == VR_AM_DKNIGHT ? cvar_hget(cvarh_vr_worn_backpack_dknight_scale) : cvar_hget(cvarh_vr_worn_backpack_grunt_scale);
	}
	else
	{
		if (E (pk)->vr_ag_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_dknight_scale);
			ternary_77502 = t0;
		}
		else
		{
			ternary_77502 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_grunt_scale);
		}
		ternary = ternary_77502;
	}
	s = ternary;
	// return min(2, max(0.1, s));
	return qbi::min_ (2.0f, qbi::max_ (0.100000001f, s));
}

// vr_wornpack.qc:63
void VR_WP_Size (Ent pk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Size);
	float s;
	// float s = VR_WP_Scale(pk);
	s = qc::VR_WP_Scale (pk);
	// if(s != pk.vr_wp_size)
	if (s != E (pk)->vr_wp_size)
	{
		// pk.vr_wp_size = s;
		pk.set (&qfields::vr_wp_size, s);
		// VR_ScaleUtil_SetScale(pk, VR_ScaleUtil_GetUniformScaleVector(s));
		qc::VR_ScaleUtil_SetScale (pk, qc::VR_ScaleUtil_GetUniformScaleVector (s));
	}
	// };
}

// vr_wornpack.qc:75
float VR_WP_Place (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Place);
	glm::vec3 o, mid, ext;
	// vector o = limbpiece(g, 0, 30); // (20..23 found at once: 30 its 20, then 31..33 its 21..23)
	o = bi::limbpiece (g_, 0.0f, 30.0f);
	// if(o == '0 0 0')
	if (qveq (o, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return FALSE;
		return 0.0f;
	}
	// pk.angles = limbpiece(g, 0, 31);
	pk.set (&qfields::angles, bi::limbpiece (g_, 0.0f, 31.0f));
	// pk.origin = o; // (linked once, by setsize below: setorigin's link as well cost a second one each frame, archive/PERF_1102.md)
	pk.set (&qfields::origin, o);
	// vector mid = limbpiece(g, 0, 32) - o;
	mid = bi::limbpiece (g_, 0.0f, 32.0f) - o;
	// vector ext = limbpiece(g, 0, 33); // (the level box round its model's box as it is turned)
	ext = bi::limbpiece (g_, 0.0f, 33.0f);
	// if(ext == '0 0 0')
	if (qveq (ext, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// ext = '1 1 1' * 16.6 * VR_WP_Scale(pk);
		ext = glm::vec3 (16.6000004f, 16.6000004f, 16.6000004f) * qc::VR_WP_Scale (pk);
	}
	// setsize(pk, mid - ext, mid + ext);
	bi::setsize (pk, mid - ext, mid + ext);
	// pk.velocity = g.velocity;
	pk.set (&qfields::velocity, E (g_)->velocity);
	// return TRUE;
	return G->TRUE_;
}

// vr_wornpack.qc:96
void VR_WP_Stock (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Stock);
	float t0;
	// pk.ammo_shells = pk.ammo_shells + g.ammo_shells;
	t0 = E (pk)->ammo_shells + E (g_)->ammo_shells;
	pk.set (&qfields::ammo_shells, t0);
	// pk.ammo_nails = pk.ammo_nails + g.ammo_nails;
	t0 = E (pk)->ammo_nails + E (g_)->ammo_nails;
	pk.set (&qfields::ammo_nails, t0);
	// pk.ammo_rockets = pk.ammo_rockets + g.ammo_rockets;
	t0 = E (pk)->ammo_rockets + E (g_)->ammo_rockets;
	pk.set (&qfields::ammo_rockets, t0);
	// pk.ammo_cells = pk.ammo_cells + g.ammo_cells;
	t0 = E (pk)->ammo_cells + E (g_)->ammo_cells;
	pk.set (&qfields::ammo_cells, t0);
	// pk.ammo_lava_nails = pk.ammo_lava_nails + g.ammo_lava_nails;
	t0 = E (pk)->ammo_lava_nails + E (g_)->ammo_lava_nails;
	pk.set (&qfields::ammo_lava_nails, t0);
	// pk.ammo_multi_rockets = pk.ammo_multi_rockets + g.ammo_multi_rockets;
	t0 = E (pk)->ammo_multi_rockets + E (g_)->ammo_multi_rockets;
	pk.set (&qfields::ammo_multi_rockets, t0);
	// pk.ammo_plasma = pk.ammo_plasma + g.ammo_plasma;
	t0 = E (pk)->ammo_plasma + E (g_)->ammo_plasma;
	pk.set (&qfields::ammo_plasma, t0);
	// g.ammo_shells = g.ammo_nails = g.ammo_rockets = g.ammo_cells = 0;
	g_.set (&qfields::ammo_cells, 0.0f);
	g_.set (&qfields::ammo_rockets, 0.0f);
	g_.set (&qfields::ammo_nails, 0.0f);
	g_.set (&qfields::ammo_shells, 0.0f);
	// g.ammo_lava_nails = g.ammo_multi_rockets = g.ammo_plasma = 0;
	g_.set (&qfields::ammo_plasma, 0.0f);
	g_.set (&qfields::ammo_multi_rockets, 0.0f);
	g_.set (&qfields::ammo_lava_nails, 0.0f);
	// if(!Backpack_HasAmmo(pk))
	t0 = qc::Backpack_HasAmmo (pk);
	if (!QI (t0))
	{
		// VR_AM_Row(g.vr_ag_kind);
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(pk, vr_am_loot_aid, vr_am_loot_n);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (pk, G->vr_am_loot_aid, G->vr_am_loot_n);
	}
	// };
}

// vr_wornpack.qc:116
void VR_WP_Lose (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Lose);
	float share, n;
	// float share = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_reserve)));
	share = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_reserve)));
	// float n = floor(g.vr_ag_reserve * share);
	n = qbi::floor (E (g_)->vr_ag_reserve * share);
	// VR_AG_Pocket(pk, g.vr_ag_wid, g.vr_ag_wflags, n);
	qc::VR_AG_Pocket (pk, E (g_)->vr_ag_wid, E (g_)->vr_ag_wflags, n);
	// g.vr_ag_reserve = g.vr_ag_reserve - n;
	g_.set (&qfields::vr_ag_reserve, E (g_)->vr_ag_reserve - n);
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// n = floor(g.vr_ag_reserve2 * share);
		n = qbi::floor (E (g_)->vr_ag_reserve2 * share);
		// VR_AG_Pocket(pk, g.vr_ag_wid2, g.vr_ag_wflags2, n);
		qc::VR_AG_Pocket (pk, E (g_)->vr_ag_wid2, E (g_)->vr_ag_wflags2, n);
		// g.vr_ag_reserve2 = g.vr_ag_reserve2 - n;
		g_.set (&qfields::vr_ag_reserve2, E (g_)->vr_ag_reserve2 - n);
	}
	// if(g.vr_ag_main_wid > 0)
	if (E (g_)->vr_ag_main_wid > 0.0f)
	{
		// n = floor(g.vr_ag_main_reserve * share);
		n = qbi::floor (E (g_)->vr_ag_main_reserve * share);
		// VR_AG_Pocket(pk, g.vr_ag_main_wid, g.vr_ag_main_wflags, n);
		qc::VR_AG_Pocket (pk, E (g_)->vr_ag_main_wid, E (g_)->vr_ag_main_wflags, n);
		// g.vr_ag_main_reserve = g.vr_ag_main_reserve - n;
		g_.set (&qfields::vr_ag_main_reserve, E (g_)->vr_ag_main_reserve - n);
	}
	// VR_WP_Stock(pk, g);
	qc::VR_WP_Stock (pk, g_);
	// pk.ammo_shells));
	qc::VR_WP_Log (Str (QI (
	    bi::sprintf (qstr::s_lost_its_pack_alive_reserve, E (g_)->classname.bits (), E (g_)->vr_ag_reserve, E (pk)->ammo_shells)
	        .bits ())));
	// };
}

// vr_wornpack.qc:140
void VR_WP_Free (Ent pk, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Free);
	int t0;
	glm::vec3 mn, mx;
	// vector mn = pk.mins;
	mn = E (pk)->mins;
	// vector mx = pk.maxs;
	mx = E (pk)->maxs;
	// Backpack_Setup(pk, VR_WP_Scale(pk));
	qc::Backpack_Setup (pk, qc::VR_WP_Scale (pk));
	bi::setmodel (pk, qc::VR_WP_Model (E (pk)->vr_ag_kind)); // (Backpack_Setup's is backpack.mdl: the enforcer's its own)
	// setsize(pk, mn, mx); // (its box round it as it was turned on the back)
	bi::setsize (pk, mn, mx);
	// pk.vr_monster_drop = time; // (it can't hurt players just yet: VR_Prop_Flung)
	pk.set (&qfields::vr_monster_drop, G->time);
	// pk.velocity = vel;
	pk.set (&qfields::velocity, vel);
	// pk.flags = pk.flags - (pk.flags & FL_ONGROUND);
	t0 = QI (E (pk)->flags - (float)((int)E (pk)->flags & (int)G->FL_ONGROUND_));
	pk.set (&qfields::flags, QF (t0));
	// };
}

// vr_wornpack.qc:152
void VR_WP_Off (Ent pk, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Off);
	float t0;
	int g_;
	// entity g = pk.vr_wp_wearer;
	g_ = E (pk)->vr_wp_wearer.ofs ();
	// if(pk.vr_wp_state == VR_WP_OFF)
	t0 = E (pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(g && g.vr_wp_pack == pk)
	if (g_)
	{
		t0 = E (g_)->vr_wp_pack == pk;
	}
	if (QF (g_) && t0)
	{
		// ragdollbone(g, '1 0 0', QVR_WORNPACK);
		bi::ragdollbone (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), G->QVR_WORNPACK_);
		// if(pk.vr_wp_state == VR_WP_WORN)
		if (E (pk)->vr_wp_state == G->TRUE_)
		{
			// VR_WP_Lose(pk, g);
			qc::VR_WP_Lose (pk, Ent (g_));
			// else if(!Backpack_HasAmmo(pk))
		}
		else
		{
			t0 = qc::Backpack_HasAmmo (pk);
			if (!QI (t0))
			{
				// VR_WP_Stock(pk, g); // (dead, its loot not yet counted: SoldierDrop's not run, gibbed first)
				qc::VR_WP_Stock (pk, Ent (g_));
			}
			// g.vr_wp_worn = 0;
		}
		Ent (g_).set (&qfields::vr_wp_worn, 0.0f);
	}
	// pk.vr_wp_state = VR_WP_OFF;
	pk.set (&qfields::vr_wp_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound(pk, CHAN_AUTO, VR_WP_RIP_SOUND, min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_volume))), ATTN_NORM);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_worn_backpack_volume);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	F (OFS_RETURN) = qbi::min_ (1.0f, F (OFS_RETURN));
	qc::sound (pk, G->cVR_OffHand, Str (G->VR_WP_RIP_SOUND_), F (OFS_RETURN), G->TRUE_);
	// vr_wp_rips = vr_wp_rips + 1;
	G->vr_wp_rips = G->vr_wp_rips + 1.0f;
	// vr_wp_rip_why = why;
	G->vr_wp_rip_why = why;
	// vr_wp_rip_sound = VR_WP_RIP_SOUND;
	G->vr_wp_rip_sound = game::Str (G->VR_WP_RIP_SOUND_);
	// vr_wp_rip_pack = pk;
	G->vr_wp_rip_pack = pk;
	// VR_WP_Log(sprintf("pack of %s torn off (%s)", g.classname, why));
	qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::pack_of_s_torn_off_s, E (g_)->classname.bits (), why).bits ())));
	// };
}

// vr_wornpack.qc:182
void VR_WP_Rip (Ent pk, Str why, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Rip);
	// if(pk.vr_wp_state == VR_WP_OFF)
	if (E (pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// VR_WP_Off(pk, why);
	qc::VR_WP_Off (pk, why);
	// VR_WP_Free(pk, vel);
	qc::VR_WP_Free (pk, vel);
	// };
}

// vr_wornpack.qc:194
float VR_WP_HandPull (Ent g_, Ent pl, float pnum, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_HandPull);
	float f, s, t0;
	int ternary;
	glm::vec3 v0;
	// if(VR_Hand_Thing(pl, hand) != g)
	if (hand == G->cVR_OffHand)
	{
		ternary = E (pl)->offhand_held.ofs ();
	}
	else
	{
		ternary = E (pl)->mainhand_held.ofs ();
	}
	if (ternary != g_.ofs ())
	{
		// return -1;
		return -1.0f;
	}
	// float f = ragdollbone(g, [2, pnum, hand], QVR_WORNPACK);
	v0.x = 2.0f;
	v0.y = pnum;
	v0.z = hand;
	f = bi::ragdollbone (g_, v0, G->QVR_WORNPACK_);
	// if(f < 0)
	if (f < 0.0f)
	{
		// return -1; // (not held by its pack)
		return -1.0f;
	}
	// float s = ragdollbone(g, [3, pnum, hand], QVR_WORNPACK);
	v0.x = 3.0f;
	v0.y = pnum;
	v0.z = hand;
	s = bi::ragdollbone (g_, v0, G->QVR_WORNPACK_);
	// if(cvar_hget(cvarh_vr_worn_backpack_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) >= 2.0f;
	if (QI (t0))
	{
		// -pl.velocity_z));
		qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::hand_g_s_hold_force_0f, hand, f, s, 0.0f - E (pl)->velocity.z).bits ())));
	}
	// return max(f, s * max(0, cvar_hget(cvarh_vr_worn_backpack_lift_stiffness)));
	t0 = s * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_stiffness));
	return qbi::max_ (f, t0);
}

// vr_wornpack.qc:222
float VR_WP_Lift (Ent pk, Ent g_, Ent, float pnum, float pull, float hands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Lift);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float ternary, down, held, t0;
	int ternary_77508;
	glm::vec3 v0;
	// if(g.health <= 0 || pk.vr_wp_lifted > 0 || pull < max(1, cvar_hget(cvarh_vr_worn_backpack_lift_force)))
	t0 = E (g_)->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = E (pk)->vr_wp_lifted > 0.0f;
	}
	if ((t0 || t1) || pull < qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_force)))
	{
		// pk.vr_wp_over_at = pk.vr_wp_lifted > 0 ? pk.vr_wp_over_at : 0;
		if (E (pk)->vr_wp_lifted > 0.0f)
		{
			ternary = E (pk)->vr_wp_over_at;
		}
		else
		{
			ternary = 0.0f;
		}
		pk.set (&qfields::vr_wp_over_at, ternary);
		// return FALSE;
		return 0.0f;
	}
	// if(pk.vr_wp_over_at <= 0)
	if (E (pk)->vr_wp_over_at <= 0.0f)
	{
		// pk.vr_wp_over_at = time;
		pk.set (&qfields::vr_wp_over_at, G->time);
	}
	// if(time - pk.vr_wp_over_at < max(0, cvar_hget(cvarh_vr_worn_backpack_lift_hold)))
	t0 = G->time - E (pk)->vr_wp_over_at;
	t0 = t0 < qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_hold));
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float down = isragdoll(g);
	down = bi::isragdoll (g_);
	// if(down)
	if (down != 0.0f)
	{
		// if(!g.vr_knockdown)
		if (!QI (E (g_)->vr_knockdown))
		{
			// return FALSE; // (staggering: a hand on it takes it down first, then it can be lifted)
			return 0.0f;
		}
		// g.vr_kd_until = max(g.vr_kd_until, time + (max(0.1, cvar_hget(cvarh_vr_foegrab_lift_time)) + 1) * VR_KD_DownScale(g));
		t0 = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_foegrab_lift_time)) + 1.0f;
		t0 = t0 * qc::VR_KD_DownScale (g_);
		g_.set (&qfields::vr_kd_until, qbi::max_ (E (g_)->vr_kd_until, G->time + t0));
	}
	// float held = ragdollbone(g, [8, pnum, 0], QVR_WORNPACK);
	v0.x = 8.0f;
	v0.y = pnum;
	v0.z = 0.0f;
	held = bi::ragdollbone (g_, v0, G->QVR_WORNPACK_);
	// if(held < 1)
	if (held < 1.0f)
	{
		// VR_WP_Log(sprintf("pulled at %.0f N: %s can't be lifted now", pull, g.classname));
		qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::pulled_at_0f_n_s_can, pull, E (g_)->classname.bits ()).bits ())));
		// pk.vr_wp_over_at = 0;
		pk.set (&qfields::vr_wp_over_at, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// pk.vr_wp_lifted = time;
	pk.set (&qfields::vr_wp_lifted, G->time);
	// vr_wp_lifts = vr_wp_lifts + 1;
	G->vr_wp_lifts = G->vr_wp_lifts + 1.0f;
	// vr_wp_lift_pull = pull;
	G->vr_wp_lift_pull = pull;
	// vr_wp_two_hands = hands;
	G->vr_wp_two_hands = hands;
	// down ? "down already" : "standing", held));
	if (down != 0.0f)
	{
		ternary_77508 = qstr::down_already.id ();
	}
	else
	{
		ternary_77508 = qstr::standing.id ();
	}
	qc::VR_WP_Log (Str (QI (
	    bi::sprintf (qstr::pulled_at_0f_n_g_hands, pull, hands, E (g_)->classname.bits (), ternary_77508, held).bits ())));
	// return TRUE;
	return G->TRUE_;
}

// vr_wornpack.qc:264
void VR_WP_Pull (Ent pk, Ent g_, Ent pl, float pnum, float pull, float hands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Pull);
	float t0;
	// if(pk.vr_wp_hold_at <= 0)
	if (E (pk)->vr_wp_hold_at <= 0.0f)
	{
		// pk.vr_wp_hold_at = time;
		pk.set (&qfields::vr_wp_hold_at, G->time);
	}
	// if(cvar_hget(cvarh_vr_worn_backpack_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) >= 2.0f;
	if (QI (t0))
	{
		// VR_WP_Log(sprintf("held %.3f s: pull %.0f N (%g hands)", time - pk.vr_wp_hold_at, pull, hands));
		qc::VR_WP_Log (
		    Str (QI (bi::sprintf (qstr::held_3f_s_pull_0f_n, G->time - E (pk)->vr_wp_hold_at, pull, hands).bits ())));
	}
	// if(time - pk.vr_wp_hold_at < VR_WP_PULL_SETTLE)
	if ((G->time - E (pk)->vr_wp_hold_at) < G->VR_COUNTER_PULSE_EVERY_)
	{
		// return;
		return;
	}
	// pk.vr_wp_peak = max(pk.vr_wp_peak, pull);
	pk.set (&qfields::vr_wp_peak, qbi::max_ (E (pk)->vr_wp_peak, pull));
	// VR_WP_Lift(pk, g, pl, pnum, pull, hands);
	qc::VR_WP_Lift (pk, g_, pl, pnum, pull, hands);
	// };
}

// vr_wornpack.qc:284
void VR_WP_Pulls (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Pulls);
	float pnum, held, pm, po, hands, pull, t0;
	int t1 = I (77509); // (read before written on a path: the VM's slot)
	int pl;
	// entity pl = nextent(world);
	pl = bi::nextent (G->world).ofs ();
	// float pnum = 1;
	pnum = 1.0f;
	// float held = FALSE;
	held = 0.0f;
	// while(pl && pnum <= 16 && (pl.classname == "player" || find(pl, classname, "player")))
	for (;;)
	{
		frame.loop ();
		t0 = QF (pl) && (pnum <= 16.0f);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (pl)->classname, qstr::player));
			if (!t1)
			{
				bi::find (Ent (pl), fld::classname, qstr::player);
			}
			t1 = QI (QF (t1) || F (OFS_RETURN));
		}
		if (!(t0 && QF (t1)))
			break;
		// if(pl.classname == "player")
		if (QCPP_SEQ (E (pl)->classname, qstr::player))
		{
			// float pm = VR_WP_HandPull(g, pl, pnum, cVR_MainHand);
			pm = qc::VR_WP_HandPull (g_, Ent (pl), pnum, G->TRUE_);
			// float po = VR_WP_HandPull(g, pl, pnum, cVR_OffHand);
			po = qc::VR_WP_HandPull (g_, Ent (pl), pnum, G->cVR_OffHand);
			// if(pm >= 0 || po >= 0)
			t1 = QI (po >= 0.0f);
			if ((pm >= 0.0f) || QF (t1))
			{
				// held = TRUE;
				held = G->TRUE_;
				// float hands = (pm >= 0) + (po >= 0);
				t1 = QI (po >= 0.0f);
				hands = (pm >= 0.0f) + QF (t1);
				// float pull = max(0, pm) + max(0, po);
				t0 = qbi::max_ (0.0f, pm);
				pull = t0 + qbi::max_ (0.0f, po);
				// if(hands == 2)
				if (hands == 2.0f)
				{
					// pull = pull * max(1, cvar_hget(cvarh_vr_worn_backpack_two_hand_mult));
					pull = pull * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_two_hand_mult));
				}
				// VR_WP_Pull(pk, g, pl, pnum, pull, hands);
				qc::VR_WP_Pull (pk, g_, Ent (pl), pnum, pull, hands);
			}
			// pl = nextent(pl);
		}
		pl = bi::nextent (Ent (pl)).ofs ();
		// pnum = pnum + 1;
		pnum = pnum + 1.0f;
	}
	// }
	// if(!held)
	if (!QI (held))
	{
		// pk.vr_wp_hold_at = 0; // (let go of: the next hold settles again)
		pk.set (&qfields::vr_wp_hold_at, 0.0f);
		// pk.vr_wp_over_at = 0;
		pk.set (&qfields::vr_wp_over_at, 0.0f);
		// pk.vr_wp_lifted = 0;
		pk.set (&qfields::vr_wp_lifted, 0.0f);
	}
	// };
}

// vr_wornpack.qc:322
void VR_WP_Tug (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Tug);
	float pnum, held, sm, so, hands, force, ternary, t0;
	int t1 = I (77510); // (read before written on a path: the VM's slot)
	int pl;
	glm::vec3 v0;
	// entity pl = nextent(world);
	pl = bi::nextent (G->world).ofs ();
	// float pnum = 1;
	pnum = 1.0f;
	// float held = FALSE;
	held = 0.0f;
	// while(pl && pnum <= 16 && (pl.classname == "player" || find(pl, classname, "player")))
	for (;;)
	{
		frame.loop ();
		t0 = QF (pl) && (pnum <= 16.0f);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (pl)->classname, qstr::player));
			if (!t1)
			{
				bi::find (Ent (pl), fld::classname, qstr::player);
			}
			t1 = QI (QF (t1) || F (OFS_RETURN));
		}
		if (!(t0 && QF (t1)))
			break;
		// if(pl.classname == "player")
		if (QCPP_SEQ (E (pl)->classname, qstr::player))
		{
			// float sm = ragdollbone(g, [5, pnum, cVR_MainHand], QVR_WORNPACK);
			v0.x = 5.0f;
			v0.y = pnum;
			v0.z = G->TRUE_;
			sm = bi::ragdollbone (g_, v0, G->QVR_WORNPACK_);
			// float so = ragdollbone(g, [5, pnum, cVR_OffHand], QVR_WORNPACK);
			v0.x = 5.0f;
			v0.y = pnum;
			v0.z = G->cVR_OffHand;
			so = bi::ragdollbone (g_, v0, G->QVR_WORNPACK_);
			// if(sm >= 0 || so >= 0)
			t1 = QI (so >= 0.0f);
			if ((sm >= 0.0f) || QF (t1))
			{
				// held = TRUE;
				held = G->TRUE_;
				// float hands = (sm >= 0) + (so >= 0);
				t1 = QI (so >= 0.0f);
				hands = (sm >= 0.0f) + QF (t1);
				// float force = (max(0, sm) + max(0, so)) * max(0, cvar_hget(cvarh_vr_worn_backpack_lift_stiffness));
				t0 = qbi::max_ (0.0f, sm);
				t0 = t0 + qbi::max_ (0.0f, so);
				force = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_stiffness));
				// force = force * (hands == 2 ? max(1, cvar_hget(cvarh_vr_worn_backpack_two_hand_mult)) : 1);
				if (hands == 2.0f)
				{
					t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_two_hand_mult));
					ternary = t0;
				}
				else
				{
					ternary = 1.0f;
				}
				force = force * ternary;
				// pk.vr_wp_peak = max(pk.vr_wp_peak, force);
				F (OFS_RETURN) = qbi::max_ (E (pk)->vr_wp_peak, force);
				pk.set (&qfields::vr_wp_peak, F (OFS_RETURN));
				// if(cvar_hget(cvarh_vr_worn_backpack_debug) >= 2)
				t0 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) >= 2.0f;
				if (QI (t0))
				{
					// VR_WP_Log(sprintf("tug: %.0f N (%g hands; main %.1f, off %.1f units)", force, hands, sm, so));
					qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::tug_0f_n_g_hands_main, force, hands, sm, so).bits ())));
				}
				// if(VR_WP_Lift(pk, g, pl, pnum, force, hands))
				t0 = qc::VR_WP_Lift (pk, g_, Ent (pl), pnum, force, hands) != 0.0f;
				if (QI (t0))
				{
					// return;
					return;
				}
				// pl = nextent(pl);
			}
		}
		pl = bi::nextent (Ent (pl)).ofs ();
		// pnum = pnum + 1;
		pnum = pnum + 1.0f;
	}
	// }
	// if(!held)
	if (!QI (held))
	{
		// pk.vr_wp_over_at = 0;
		pk.set (&qfields::vr_wp_over_at, 0.0f);
		// pk.vr_wp_lifted = 0;
		pk.set (&qfields::vr_wp_lifted, 0.0f);
	}
	// };
}

// vr_wornpack.qc:362
void VR_WP_Dead (Ent pk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Dead);
	glm::vec3 mn, mx;
	// if(pk.vr_wp_state != VR_WP_WORN)
	if (E (pk)->vr_wp_state != G->TRUE_)
	{
		// return;
		return;
	}
	// pk.vr_wp_state = VR_WP_DEAD;
	pk.set (&qfields::vr_wp_state, G->VR_ATT_DAGGER_);
	// vector mn = pk.mins;
	mn = E (pk)->mins;
	// vector mx = pk.maxs;
	mx = E (pk)->maxs;
	// Backpack_Setup(pk, VR_WP_Scale(pk));
	qc::Backpack_Setup (pk, qc::VR_WP_Scale (pk));
	bi::setmodel (pk, qc::VR_WP_Model (E (pk)->vr_ag_kind)); // (Backpack_Setup's is backpack.mdl: the enforcer's its own)
	// setsize(pk, mn, mx);
	bi::setsize (pk, mn, mx);
	// pk.model_offset = '0 0 0'; // (drawn where it sits on the back: not a lying item's offset)
	pk.set (&qfields::model_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
	// pk.movetype = MOVETYPE_NONE; // (placed on its back each frame, not falling: VR_WP_Think)
	pk.set (&qfields::movetype, 0.0f);
	// pk.vr_rigid = 0;
	pk.set (&qfields::vr_rigid, 0.0f);
	// pk.velocity = '0 0 0';
	pk.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// pk.think = VR_WP_Think;
	pk.set (&qfields::think, G->VR_WP_Think);
	// pk.nextthink = time;
	pk.set (&qfields::nextthink, G->time);
	// pk.nextthink2 = 0; // (no fading while it is worn)
	pk.set (&qfields::nextthink2, 0.0f);
	// VR_WP_Log(sprintf("its wearer dead: takeable (shells %g nails %g)", pk.ammo_shells, pk.ammo_nails));
	qc::VR_WP_Log (Str (
	    QI (bi::sprintf (qstr::its_wearer_dead_takeable_shells_g, E (pk)->ammo_shells, E (pk)->ammo_nails).bits ())));
	// };
}

// vr_wornpack.qc:388
void VR_AG_RemoveWith (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RemoveWith);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float i;
	int t0 = I (87640); // (read before written on a path: the VM's slot)
	int pk, w, ternary, t;
	// entity pk = e.vr_wp_pack;
	pk = E (e)->vr_wp_pack.ofs ();
	// if(pk && pk.vr_wp_wearer == e && pk.vr_wp_state != VR_WP_OFF)
	if (pk)
	{
		t0 = QI (E (pk)->vr_wp_wearer == e);
	}
	t0 = QI (QF (pk) && QF (t0));
	if (t0)
	{
		t1 = E (pk)->vr_wp_state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF (t0) && t1)
	{
		// VR_WP_Log(sprintf("%s removed: its pack with it", e.classname));
		qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::s_removed_its_pack_with_it, E (e)->classname.bits ()).bits ())));
		// remove(pk);
		bi::remove (Ent (pk));
		// vr_ag_removed_with++;
		G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
	}
	// e.vr_wp_pack = world;
	e.set (&qfields::vr_wp_pack, G->world);
	// e.vr_wp_worn = 0;
	e.set (&qfields::vr_wp_worn, 0.0f);
	// for(float i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// entity w = i == 0 ? e.vr_ag_prop : e.vr_ag_prop2;
		t0 = QI (i == 0.0f);
		if (t0)
		{
			ternary = E (e)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary = E (e)->vr_ag_prop2.ofs ();
		}
		w = ternary;
		// if(w && w.owner == e && w.classname == "vr_ag_weapon")
		if (w)
		{
			t0 = QI (E (w)->owner == e);
		}
		t0 = QI (QF (w) && QF (t0));
		if (t0)
		{
			t1 = QCPP_SEQ (E (w)->classname, qstr::vr_ag_weapon);
		}
		if (QF (t0) && t1)
		{
			// if(w.weapon == WID_CHAINSAW)
			if (E (w)->weapon == 14.0f)
			{
				// sound(w, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM); // (its engine's loop)
				qc::sound (Ent (w), G->TRUE_, qstr::misc_null_wav, 1.0f, G->TRUE_);
			}
			// w.weaponinst = world;
			Ent (w).set (&qfields::weaponinst, G->world);
			// remove(w);
			bi::remove (Ent (w));
			// vr_ag_removed_with++;
			G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// e.vr_ag_prop = e.vr_ag_prop2 = world;
	e.set (&qfields::vr_ag_prop2, G->world);
	e.set (&qfields::vr_ag_prop, G->world);
	// for(entity t = find(world, classname, "vr_fueltank_worn"); t; t = find(t, classname, "vr_fueltank_worn"))
	t = bi::find (G->world, fld::classname, qstr::vr_fueltank_worn).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.owner == e)
		if (E (t)->owner == e)
		{
			// VR_FuelTank_Hush(t);
			qc::VR_FuelTank_Hush (Ent (t));
			// t.vr_fuellink = world;
			Ent (t).set (&qfields::vr_fuellink, G->world);
			// t.classname = "vr_fueltank_gone"; // (find goes on past it)
			Ent (t).set (&qfields::classname, qstr::vr_fueltank_gone);
			// remove(t);
			bi::remove (Ent (t));
			// vr_ag_removed_with++;
			G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::vr_fueltank_worn).ofs ();
	}
	// if(e.vr_ag_poser && e.vr_ag_poser.owner == e)
	t0 = E (e)->vr_ag_poser.ofs ();
	if (t0)
	{
		t1 = E (E (e)->vr_ag_poser)->owner == e;
	}
	if (QF (t0) && t1)
	{
		// remove(e.vr_ag_poser);
		bi::remove (E (e)->vr_ag_poser);
		// e.vr_ag_poser = world;
		e.set (&qfields::vr_ag_poser, G->world);
	}
	// };
}

// vr_wornpack.qc:434
void VR_WP_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Think);
	float lodNear, t0, t1;
	int pk, g_;
	glm::vec3 v0, v1;
	// entity pk = self;
	pk = self.ofs ();
	// entity g = pk.vr_wp_wearer;
	g_ = E (pk)->vr_wp_wearer.ofs ();
	// if(pk.vr_wp_state == VR_WP_OFF)
	if (E (pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// if(VR_AG_Freed(g) && g.vr_wp_pack == pk)
	t0 = qc::VR_AG_Freed (Ent (g_));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (g_)->vr_wp_pack.ofs () == pk;
	}
	if (t0 && t1)
	{
		// VR_WP_Log("its wearer removed: the pack with it"); // (removed outright, not dying: never a pack left behind)
		qc::VR_WP_Log (qstr::its_wearer_removed_the_pack_with);
		// remove(pk);
		bi::remove (Ent (pk));
		// return;
		return;
	}
	// pk.nextthink = time;
	Ent (pk).set (&qfields::nextthink, G->time);
	// if(pk.vr_wp_baked)
	if (E (pk)->vr_wp_baked != 0.0f)
	{
		// if(!g || g.vr_wp_pack != pk || g.health <= 0)
		t0 = QCPP_ENOT (g_);
		if (!QI (t0))
		{
			t1 = E (g_)->vr_wp_pack.ofs () != pk;
		}
		t0 = (t0 || t1) || E (g_)->health <= 0.0f;
		if (QI (t0))
		{
			// if(g && g.vr_wp_pack == pk)
			if (g_)
			{
				t0 = E (g_)->vr_wp_pack.ofs () == pk;
			}
			if (QF (g_) && t0)
			{
				// ragdollbone(g, '1 0 0', QVR_WORNPACK);
				bi::ragdollbone (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), G->QVR_WORNPACK_);
				// g.vr_wp_worn = 0;
				Ent (g_).set (&qfields::vr_wp_worn, 0.0f);
				// g.vr_wp_pack = world;
				Ent (g_).set (&qfields::vr_wp_pack, G->world);
			}
			// remove(pk);
			bi::remove (Ent (pk));
			// return;
			return;
		}
		// if(g.model == "" || g.MG_deferred)
		if (QCPP_SEQ (E (g_)->model, qstr::empty) || E (g_)->MG_deferred)
		{
			// return;
			return;
		}
		// if(isragdoll(g))
		t0 = bi::isragdoll (Ent (g_)) != 0.0f;
		if (QI (t0))
		{
			// VR_WP_Pulls(pk, g);
			qc::VR_WP_Pulls (Ent (pk), Ent (g_));
			// return;
			return;
		}
		// VR_WP_Tug(pk, g);
		qc::VR_WP_Tug (Ent (pk), Ent (g_));
		// return;
		return;
	}
	// if(!g || g.vr_wp_pack != pk)
	if (QCPP_ENOT (g_) || E (g_)->vr_wp_pack.ofs () != pk)
	{
		// VR_WP_Rip(pk, "its wearer gone", pk.velocity); // (removed, faded)
		qc::VR_WP_Rip (Ent (pk), qstr::its_wearer_gone, E (pk)->velocity);
		// return;
		return;
	}
	// if(g.health <= 0 && pk.vr_wp_state == VR_WP_WORN)
	if (E (g_)->health <= 0.0f && E (pk)->vr_wp_state == G->TRUE_)
	{
		// VR_WP_Dead(pk); // (its loot counted as it drops it: VR_WP_DeathLoot)
		qc::VR_WP_Dead (Ent (pk));
	}
	// if(g.model == "" || g.MG_deferred)
	t1 = E (g_)->MG_deferred;
	if (QCPP_SEQ (E (g_)->model, qstr::empty) || t1)
	{
		// setmodel(pk, ""); // (unseen with it)
		bi::setmodel (Ent (pk), qstr::empty);
		// return;
		return;
	}
	// if(pk.model == "")
	if (QCPP_SEQ (E (pk)->model, qstr::empty))
	{
		// setmodel(pk, "progs/backpack.mdl");
		bi::setmodel (Ent (pk), qc::VR_WP_Model (E (pk)->vr_ag_kind));
	}
	// float lodNear = cvar_hget(cvarh_vr_worn_backpack_lod_near);
	lodNear = qbi::cvar_hget (G->cvarh_vr_worn_backpack_lod_near);
	// if(lodNear > 0 && pk.vr_wp_state == VR_WP_WORN && g.health > 0 && !isragdoll(g) && unseenfar(g, lodNear, pk))
	t0 = lodNear > 0.0f;
	if (QI (t0))
	{
		t1 = E (pk)->vr_wp_state == G->TRUE_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !bi::isragdoll (Ent (g_));
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		bi::unseenfar (Ent (g_), lodNear, Ent (pk));
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// VR_WP_Size(pk);
	qc::VR_WP_Size (Ent (pk));
	// if(!VR_WP_Place(pk, g))
	t0 = qc::VR_WP_Place (Ent (pk), Ent (g_));
	if (!QI (t0))
	{
		// VR_WP_Rip(pk, "gibbed", g.velocity + [crandom() * 150, crandom() * 150, 250]);
		v0 = E (g_)->velocity;
		t0 = qc::crandom () * 150.0f;
		t1 = qc::crandom () * 150.0f;
		v1.x = t0;
		v1.y = t1;
		v1.z = 250.0f;
		qc::VR_WP_Rip (Ent (pk), qstr::gibbed, v0 + v1);
		// return;
		return;
	}
	// if(isragdoll(g))
	t0 = bi::isragdoll (Ent (g_)) != 0.0f;
	if (QI (t0))
	{
		// VR_WP_Pulls(pk, g);
		qc::VR_WP_Pulls (Ent (pk), Ent (g_));
		// };
		return;
	}
	// else if(pk.vr_wp_state == VR_WP_WORN && g.health > 0)
	if (E (pk)->vr_wp_state == G->TRUE_ && E (g_)->health > 0.0f)
	{
		// VR_WP_Tug(pk, g);
		qc::VR_WP_Tug (Ent (pk), Ent (g_));
	}
	// };
}

// vr_wornpack.qc:521
float VR_WP_Ranged (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Ranged);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	float t0;
	// return wid > 0 && VR_AG_Class(wid) != VR_AG_CLASS_FISTS && VR_AG_Class(wid) != VR_AG_CLASS_MELEE;
	t0 = wid > 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_AG_Class (wid) != 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_AG_Class (wid) != 1.0f;
	}
	return t0 && t1;
}

// vr_wornpack.qc:527
float VR_WP_CarriesRanged (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_CarriesRanged);
	float t0, t1;
	// return VR_WP_Ranged(e.vr_ag_wid) || (e.vr_ag_prop2 && VR_WP_Ranged(e.vr_ag_wid2)) || VR_WP_Ranged(e.vr_ag_main_wid);
	t0 = qc::VR_WP_Ranged (E (e)->vr_ag_wid);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (e)->vr_ag_prop2.bits ();
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_WP_Ranged (E (e)->vr_ag_wid2);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_WP_Ranged (E (e)->vr_ag_main_wid);
	}
	return t0 || F (OFS_RETURN);
}

// vr_wornpack.qc:534
float VR_WP_Packless (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Packless);
	float t0, t1;
	// return e.vr_ag && !e.vr_wp_had && !MG3_NoBackpack(e); // (enfpack2: the enforcer as the others, one rule for all)
	t0 = E (e)->vr_ag;
	if (QI (t0))
	{
		t1 = !E (e)->vr_wp_had;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::MG3_NoBackpack (e);
	}
	return t0 && t1;
}

// The worn pack's model by its wearer's kind: the enforcer's own (cut out of progs/vrenforcer.mdl: enfpack), else
// progs/backpack.mdl. (C++ only.)
Str VR_WP_Model (float kind)
{
	QCPP_VM ();
	return kind == G->TRUE_ ? Str::engine ("progs/vrenfpack.mdl") : Str (qstr::progs_backpack_mdl); // (VR_AM_ENFORCER)
}

// vr_wornpack.qc:539
void VR_WP_Spawn (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Spawn);
	float t0;
	int pk, t1;
	// if(!e.vr_ag || e.vr_wp_pack || e.vr_dummy_dead)
	t0 = (!E (e)->vr_ag) || E (e)->vr_wp_pack.bits ();
	if (t0 || E (e)->vr_dummy_dead)
	{
		// return;
		return;
	}
	// (One rule for every armed humanoid, the enforcer too since enfpack2: a ranged weapon carried, not in MG3's
	// campaign; the enforcer's pack is its own model, VR_WP_Model.)
	// if(MG3_NoBackpack(e) || !VR_WP_CarriesRanged(e))
	t0 = qc::MG3_NoBackpack (e);
	t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI (!qc::VR_WP_CarriesRanged (e));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	const Str model = qc::VR_WP_Model (E (e)->vr_ag_kind);
	// precache_model("progs/backpack.mdl");
	bi::precache_model (model);
	// precache_sound(VR_WP_RIP_SOUND);
	bi::precache_sound (Str (G->VR_WP_RIP_SOUND_));
	// entity pk = spawn();
	pk = bi::spawn ().ofs ();
	// pk.classname = "vr_wornpack";
	Ent (pk).set (&qfields::classname, qstr::vr_wornpack);
	// pk.netname = "backpack";
	Ent (pk).set (&qfields::netname, qstr::backpack);
	// setmodel(pk, "progs/backpack.mdl");
	bi::setmodel (Ent (pk), model);
	// pk.vr_ag_kind = e.vr_ag_kind;
	Ent (pk).set (&qfields::vr_ag_kind, E (e)->vr_ag_kind);
	// VR_WP_Size(pk);
	qc::VR_WP_Size (Ent (pk));
	// pk.solid = SOLID_NOT; // (no hand takes it from the living, no force grab finds it)
	Ent (pk).set (&qfields::solid, 0.0f);
	// pk.movetype = MOVETYPE_NONE;
	Ent (pk).set (&qfields::movetype, 0.0f);
	// pk.vr_wp_wearer = e;
	Ent (pk).set (&qfields::vr_wp_wearer, e);
	// pk.vr_wp_state = VR_WP_WORN;
	Ent (pk).set (&qfields::vr_wp_state, G->TRUE_);
	// pk.think = VR_WP_Think;
	Ent (pk).set (&qfields::think, G->VR_WP_Think);
	// pk.nextthink = time;
	Ent (pk).set (&qfields::nextthink, G->time);
	// e.vr_wp_pack = pk;
	e.set (&qfields::vr_wp_pack, Ent (pk));
	// e.vr_wp_worn = 1;
	e.set (&qfields::vr_wp_worn, 1.0f);
	// e.vr_wp_had = 1;
	e.set (&qfields::vr_wp_had, 1.0f);
	// setorigin(pk, e.origin);
	bi::setorigin (Ent (pk), E (e)->origin);
	// VR_WP_Log(sprintf("%s wears a pack", e.classname));
	qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::s_wears_a_pack, E (e)->classname.bits ()).bits ())));
	// };
}

/*QUAKED item_vr_enfpack (0 .5 .5) (-7 -10 0) (7 10 28)
Quake VR: an enforcer's backpack lying loose (progs/vrenfpack.mdl, as an enforcer drops it), with the ammo an
enforcer's pack holds; taken, carried and thrown as a dropped backpack is (the toolgun's Items, "Enforcer's Backpack").
"angle": its yaw.
C++ only (enfpack2): Backpack_Setup as a dropped pack is (VR_WP_Free), its own model and size, kept (a dropped pack
goes in 120 s; a placed one stays).
*/
// vr_wornpack.qc:900
void item_vr_enfpack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_vr_enfpack);
	const Str model = qc::VR_WP_Model (G->TRUE_); // (VR_AM_ENFORCER)
	bi::precache_model (model);
	self.set (&qfields::vr_ag_kind, G->TRUE_); // (VR_WP_Scale: the enforcer pack's scale)
	const float s = qc::VR_WP_Scale (self);
	qc::Backpack_Setup (self, s);
	bi::setmodel (self, model);
	bi::setsize (self, glm::vec3 (-7.0f, -10.0f, 0.0f) * s, glm::vec3 (7.0f, 10.0f, 28.0f) * s);
	self.set (&qfields::classname, Str::engine ("item_vr_enfpack")); // (kept for the toolgun's permanent placements)
	self.set (&qfields::netname, qstr::backpack);
	self.set (&qfields::think2, G->SUB_Null);
	self.set (&qfields::nextthink2, 0.0f);
	qc::VR_AM_Row (G->TRUE_); // (the loot an enforcer's pack holds: VR_WP_Stock's)
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (self, G->vr_am_loot_aid, G->vr_am_loot_n);
}

// vr_wornpack.qc:590
void VR_WP_Refit (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Refit);
	int t1 = I (87644); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.vr_wp_pack && !e.vr_wp_pack.vr_wp_baked && !VR_WP_CarriesRanged(e))
	t0 = E (e)->vr_wp_pack.ofs ();
	if (t0)
	{
		t1 = QI (!E (E (e)->vr_wp_pack)->vr_wp_baked);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (!qc::VR_WP_CarriesRanged (e));
	}
	if (QF (t0) && QF (t1))
	{
		// remove(e.vr_wp_pack);
		bi::remove (E (e)->vr_wp_pack);
		// e.vr_wp_pack = world;
		e.set (&qfields::vr_wp_pack, G->world);
		// e.vr_wp_worn = 0;
		e.set (&qfields::vr_wp_worn, 0.0f);
		// e.vr_wp_had = 0;
		e.set (&qfields::vr_wp_had, 0.0f);
		// return;
		return;
	}
	// VR_WP_Spawn(e);
	qc::VR_WP_Spawn (e);
	// };
}

// vr_wornpack.qc:609
void VR_WP_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Hit);
	float share, d, ternary, pool, torn, chance, t0, t1;
	int pk, kind, ternary_77523;
	glm::vec3 from, ternary_77514, dir, ternary_77520;
	// entity pk = targ.vr_wp_pack;
	pk = E (targ)->vr_wp_pack.ofs ();
	// vr_wp_hit_counted = 0;
	G->vr_wp_hit_counted = 0.0f;
	// if(!pk || pk.vr_wp_baked || pk.vr_wp_state != VR_WP_WORN || pk.vr_wp_wearer != targ || inflictor == world || take <= 0)
	t1 = E (pk)->vr_wp_baked;
	t0 = QCPP_ENOT (pk) || t1;
	if (!QI (t0))
	{
		t1 = E (pk)->vr_wp_state != G->TRUE_;
	}
	t0 = (t0 || t1) || E (pk)->vr_wp_wearer != targ;
	t0 = t0 || (inflictor == G->world);
	t1 = take <= 0.0f;
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(inflictor.classname == "vr_adpoison" || inflictor.vr_adgun_poison > 0)
	t0 = QCPP_SEQ (E (inflictor)->classname, qstr::vr_adpoison);
	if (!QI (t0))
	{
		t1 = E (inflictor)->vr_adgun_poison > 0.0f;
	}
	if (t0 || t1)
	{
		// return; // (poison: the pack doesn't mind)
		return;
	}
	// float share = 1;
	share = 1.0f;
	// string kind = "hit";
	kind = qstr::hit.id ();
	// float d = 0;
	d = 0.0f;
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// share = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_pool_blast)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_worn_backpack_pool_blast);
		share = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
		// kind = "blast";
		kind = qstr::blast.id ();
		// else if(inflictor.classname == "vr_burn" || inflictor.classname == "vr_adflame")
	}
	else
	{
		// (sysdmg: a pure burn by its flags: a burn's ticks, AD's flame in a hand or a pyro's)
		const int df = qc::VR_Hit_InflictorFlags (inflictor);
		if ((df & dmgf::fire) != 0 && (df & dmgf::noImpulse) != 0)
		{
			// share = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_pool_fire)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_worn_backpack_pool_fire);
			share = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
			// kind = "fire";
			kind = qstr::fire.id ();
			// else
			// VR_HitReact_Where(targ, inflictor, attacker);
		}
		else
		{
			qc::VR_HitReact_Where (targ, inflictor, attacker);
			// if(vr_hr_at == (targ.absmin + targ.absmax) * 0.5)
			if (qveq (G->vr_hr_at, (E (targ)->absmin + E (targ)->absmax) * 0.5f))
			{
				// return; // (where it struck isn't known)
				return;
			}
			// d = ragdollbone(targ, vr_hr_at, QVR_WORNPACK_AT);
			d = bi::ragdollbone (targ, G->vr_hr_at, G->QVR_WORNPACK_AT_);
			// if(d < 0 || d > (hit_kind == QVR_HITKIND_SHOT ? VR_WP_SHOT_REACH : VR_WP_HIT_REACH))
			t0 = d < 0.0f;
			if (!QI (t0))
			{
				if (G->hit_kind == G->AID_LAVA_NAILS_)
				{
					ternary = G->VR_MELEE_RELOAD_FROM_;
				}
				else
				{
					ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				t1 = d > ternary;
			}
			if (t0 || t1)
			{
				// return;
				return;
			}
			// if(share <= 0)
		}
	}
	if (share <= 0.0f)
	{
		// return;
		return;
	}
	// vr_wp_hit_counted = take * share;
	G->vr_wp_hit_counted = take * share;
	// pk.vr_wp_dmg = pk.vr_wp_dmg + vr_wp_hit_counted;
	Ent (pk).set (&qfields::vr_wp_dmg, E (pk)->vr_wp_dmg + G->vr_wp_hit_counted);
	// float pool = max(0, cvar_hget(cvarh_vr_worn_backpack_pool));
	pool = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_pool));
	// pool));
	qc::VR_WP_Log (Str (
	    QI (bi::sprintf (qstr::s_on_its_pack_1f_units, kind, d, G->vr_wp_hit_counted, E (pk)->vr_wp_dmg, pool).bits ())));
	// if((attacker.flags & FL_CLIENT) && targ.enemy == world && targ.health > 0 && (targ.th_run || VR_Stealth_AD(targ)))
	t0 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (targ)->enemy == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (targ)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (targ)->th_run.bits ();
		if (!QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Stealth_AD (targ);
		}
		t1 = t1 || F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		// VR_Stealth_Spot(targ, attacker);
		qc::VR_Stealth_Spot (targ, attacker);
	}
	// float torn = FALSE;
	torn = 0.0f;
	// if(pool > 0)
	if (pool > 0.0f)
	{
		// torn = pk.vr_wp_dmg >= pool;
		torn = E (pk)->vr_wp_dmg >= pool;
	}
	// if(!torn)
	if (!QI (torn))
	{
		// if(kind == "hit")
		if (QCPP_SEQ (kind, qstr::hit))
		{
			// float chance = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_hit_roll)) * take / max(1, cvar_hget(cvarh_vr_worn_backpack_hit_ref)));
			t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_hit_roll)) * take;
			t0 = t0 / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_hit_ref));
			chance = qbi::min_ (1.0f, t0);
			// if(chance > 0)
			if (chance > 0.0f)
			{
				// torn = random() < chance;
				torn = qbi::random () < chance;
			}
			// if(!torn)
		}
	}
	if (!QI (torn))
	{
		// return;
		return;
	}
	// vector from = kind == "hit" ? vr_hr_at : limbpiece(targ, 0, 22);
	if (QCPP_SEQ (kind, qstr::hit))
	{
		ternary_77514 = G->vr_hr_at;
	}
	else
	{
		ternary_77514 = bi::limbpiece (targ, 0.0f, 22.0f);
	}
	from = ternary_77514;
	// vector dir = normalize(from - (inflictor.origin == from ? attacker.origin : inflictor.origin));
	if (qveq (E (inflictor)->origin, from))
	{
		ternary_77520 = E (attacker)->origin;
	}
	else
	{
		ternary_77520 = E (inflictor)->origin;
	}
	dir = qbi::normalize (from - ternary_77520);
	// VR_WP_Rip(pk, kind == "hit" ? "hit" : kind, targ.velocity + dir * 180 + '0 0 120');
	if (QCPP_SEQ (kind, qstr::hit))
	{
		ternary_77523 = qstr::hit.id ();
	}
	else
	{
		ternary_77523 = kind;
	}
	qc::VR_WP_Rip (Ent (pk), Str (ternary_77523), (E (targ)->velocity + (dir * 180.0f)) + glm::vec3 (0.0f, 0.0f, 120.0f));
	// };
}

// vr_wornpack.qc:685
void VR_WP_Impact (Ent m, glm::vec3, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Impact);
	float t1;
	int pk;
	bool t0;
	// entity pk = m.vr_wp_pack;
	pk = E (m)->vr_wp_pack.ofs ();
	// if(!pk || pk.vr_wp_baked || pk.vr_wp_state == VR_WP_OFF || xSpeed < max(0.5, cvar_hget(cvarh_vr_worn_backpack_impact)) || !isragdoll(m))
	t1 = E (pk)->vr_wp_baked;
	t0 = QCPP_ENOT (pk) || t1;
	if (!t0)
	{
		t1 = E (pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = xSpeed < qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_impact));
	}
	if ((t0 || t1) || !bi::isragdoll (m))
	{
		// return;
		return;
	}
	// VR_WP_Log(sprintf("a landing at %.1f m/s", xSpeed));
	qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::a_landing_at_1f_m_s, xSpeed).bits ())));
	// VR_WP_Rip(pk, "landing", m.velocity * 0.5 + '0 0 160');
	qc::VR_WP_Rip (Ent (pk), qstr::landing, (E (m)->velocity * 0.5f) + glm::vec3 (0.0f, 0.0f, 160.0f));
	// };
}

// vr_wornpack.qc:696
void VR_WP_Taken (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Taken);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.classname != "vr_wornpack" || e.vr_wp_state == VR_WP_OFF)
	t0 = QI (QCPP_SNE (E (e)->classname, qstr::vr_wornpack));
	if (!t0)
	{
		t1 = E (e)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// VR_WP_Off(e, "taken");
	qc::VR_WP_Off (e, qstr::taken);
	// e.think = backpack_think;
	e.set (&qfields::think, G->backpack_think);
	// e.nextthink = time + 0.02;
	e.set (&qfields::nextthink, G->time + 0.0199999996f);
	// e.nextthink2 = time + 120;
	e.set (&qfields::nextthink2, G->time + 120.0f);
	// e.movetype = MOVETYPE_TOSS;
	e.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// e.vr_rigid = 1;
	e.set (&qfields::vr_rigid, 1.0f);
	// };
}

// vr_wornpack.qc:710
float VR_WP_HandOnPack (Ent m, Ent pl, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_HandOnPack);
	float d;
	int pk;
	// entity pk = m.vr_wp_pack;
	pk = E (m)->vr_wp_pack.ofs ();
	// if(!pk || pk.vr_wp_state != VR_WP_DEAD)
	if (QCPP_ENOT (pk) || E (pk)->vr_wp_state != G->VR_ATT_DAGGER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// float d = ragdollbone(m, VRGetEntHandPos(pl, hand), QVR_WORNPACK_AT);
	d = bi::ragdollbone (m,
	                     (E (pl)->handpos * float (hand != G->cVR_OffHand)) +
	                         (E (pl)->offhandpos * float (hand == G->cVR_OffHand)),
	                     G->QVR_WORNPACK_AT_);
	// return d >= 0 && d <= VR_WP_HAND_REACH;
	return (d >= 0.0f) && (d <= G->VR_AGP_SAW_REACH_R_);
}

// vr_wornpack.qc:723
float VR_WP_DeathLoot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_DeathLoot);
	float t0;
	int pk;
	// if(!self.vr_wp_had)
	t0 = self->vr_wp_had;
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_wp_deathloots = vr_wp_deathloots + 1;
	G->vr_wp_deathloots = G->vr_wp_deathloots + 1.0f;
	// entity pk = self.vr_wp_pack;
	pk = self->vr_wp_pack.ofs ();
	// if(pk && pk.vr_wp_wearer == self && pk.vr_wp_state != VR_WP_OFF)
	if (pk)
	{
		t0 = E (pk)->vr_wp_wearer == self;
	}
	if ((QF (pk) && t0) && E (pk)->vr_wp_state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_WP_Stock(pk, self);
		qc::VR_WP_Stock (Ent (pk), self);
		// VR_WP_Dead(pk);
		qc::VR_WP_Dead (Ent (pk));
	}
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_WP_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Log (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_WP_Scale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_Scale (Ent (I (OFS_PARM0)));
}
void VR_WP_Size ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Size (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_WP_Place ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_Place (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_WP_Stock ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Stock (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_WP_Lose ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Lose (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_WP_Free ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Free (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_WP_Off ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Off (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_WP_Rip ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Rip (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_WP_HandPull ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_HandPull (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_WP_Lift ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_Lift (Ent (I (OFS_PARM0)),
	                                 Ent (I (OFS_PARM1)),
	                                 Ent (I (OFS_PARM2)),
	                                 F (OFS_PARM3),
	                                 F (OFS_PARM4),
	                                 F (OFS_PARM5));
}
void VR_WP_Pull ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Pull (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_WP_Pulls ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Pulls (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_WP_Tug ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Tug (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_WP_Dead ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Dead (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_RemoveWith ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_RemoveWith (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_WP_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Think (game::self ());
	QCPP_DONEG ();
}
void VR_WP_Ranged ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_Ranged (F (OFS_PARM0));
}
void VR_WP_CarriesRanged ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_CarriesRanged (Ent (I (OFS_PARM0)));
}
void VR_WP_Packless ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_Packless (Ent (I (OFS_PARM0)));
}
void VR_WP_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Spawn (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void item_vr_enfpack ()
{
	float* const qg = qcvm->globals;
	qc::item_vr_enfpack (game::self ());
	QCPP_DONEG ();
}
void VR_WP_Refit ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Refit (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_WP_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_WP_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Impact (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_WP_Taken ()
{
	float* const qg = qcvm->globals;
	qc::VR_WP_Taken (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_WP_HandOnPack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_HandOnPack (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_WP_DeathLoot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WP_DeathLoot (game::self ());
}
} // namespace qct
