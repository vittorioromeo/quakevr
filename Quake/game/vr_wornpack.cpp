// vr_wornpack.cpp -- the game code of QuakeC's vr_wornpack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr_armedkinds.h"
#include "vr_dmgflags.h"
#include "vr/vr_agpose_shared.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
constexpr int backpack_think = 876;
constexpr int SUB_Null = 879;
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
constexpr game::StrImm s_lost_its_pack_alive_reserve {72197}; // "%s lost its pack alive: reserve now %g (shells in the pac..."
constexpr game::StrImm s_on_its_pack_1f_units {72212}; // "%s on its pack (%.1f units off): %.1f damage counted, %.1..."
constexpr game::StrImm s_removed_its_pack_with_it {72206}; // "%s removed: its pack with it"
constexpr game::StrImm s_wears_a_pack {72211}; // "%s wears a pack"
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm tug_0f_n_g_hands_main {72204}; // "tug: %.0f N (%g hands; main %.1f, off %.1f units)"
constexpr game::StrImm vr_adpoison {70635}; // "vr_adpoison"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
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
	if (qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::wornpack_s_nl, s));
	}
}

// vr_wornpack.qc:55
float VR_WP_Scale (Ent pk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Scale);
	float ternary;
	float t0 = qc::VR_AM_KnightBody (E (pk)->vr_ag_kind) != 0.0f;
	if (E (pk)->vr_ag_kind == 1.0f) // (VR_AM_ENFORCER: its own pack, enfpack)
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_worn_backpack_enforcer_scale);
	}
	else if (E (pk)->vr_ag_kind == armed::ogre)
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_worn_backpack_ogre_scale);
	}
	else if (QI (t0))
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_worn_backpack_knight_scale);
	}
	else
	{
		ternary = E (pk)->vr_ag_kind == qk::VR_AM_DKNIGHT ? qbi::cvar_hget (G->cvarh_vr_worn_backpack_dknight_scale)
		                                                  : qbi::cvar_hget (G->cvarh_vr_worn_backpack_grunt_scale);
	}
	float s = ternary;
	return qbi::min_ (2.0f, qbi::max_ (0.100000001f, s));
}

// vr_wornpack.qc:63
void VR_WP_Size (Ent pk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Size);
	float s = qc::VR_WP_Scale (pk);
	if (s != E (pk)->vr_wp_size)
	{
		pk.set (&qfields::vr_wp_size, s);
		qc::VR_ScaleUtil_SetScale (pk, qc::VR_ScaleUtil_GetUniformScaleVector (s));
	}
}

// vr_wornpack.qc:75
float VR_WP_Place (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Place);
	// (20..23 found at once: 30 its 20, then 31..33 its 21..23)
	glm::vec3 o = bi::limbpiece (g_, 0.0f, 30.0f);
	if (qveq (o, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return 0.0f;
	}
	pk.set (&qfields::angles, bi::limbpiece (g_, 0.0f, 31.0f));
	// (linked once, by setsize below: setorigin's link as well cost a second one each frame, archive/PERF_1102.md)
	pk.set (&qfields::origin, o);
	glm::vec3 mid = bi::limbpiece (g_, 0.0f, 32.0f) - o;
	// (the level box round its model's box as it is turned)
	glm::vec3 ext = bi::limbpiece (g_, 0.0f, 33.0f);
	if (qveq (ext, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ext = glm::vec3 (16.6000004f, 16.6000004f, 16.6000004f) * qc::VR_WP_Scale (pk);
	}
	bi::setsize (pk, mid - ext, mid + ext);
	pk.set (&qfields::velocity, E (g_)->velocity);
	return 1.0f;
}

// vr_wornpack.qc:96
void VR_WP_Stock (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Stock);
	pk.set (&qfields::ammo_shells, E (pk)->ammo_shells + E (g_)->ammo_shells);
	pk.set (&qfields::ammo_nails, E (pk)->ammo_nails + E (g_)->ammo_nails);
	pk.set (&qfields::ammo_rockets, E (pk)->ammo_rockets + E (g_)->ammo_rockets);
	pk.set (&qfields::ammo_cells, E (pk)->ammo_cells + E (g_)->ammo_cells);
	pk.set (&qfields::ammo_lava_nails, E (pk)->ammo_lava_nails + E (g_)->ammo_lava_nails);
	pk.set (&qfields::ammo_multi_rockets, E (pk)->ammo_multi_rockets + E (g_)->ammo_multi_rockets);
	pk.set (&qfields::ammo_plasma, E (pk)->ammo_plasma + E (g_)->ammo_plasma);
	g_.set (&qfields::ammo_cells, 0.0f);
	g_.set (&qfields::ammo_rockets, 0.0f);
	g_.set (&qfields::ammo_nails, 0.0f);
	g_.set (&qfields::ammo_shells, 0.0f);
	g_.set (&qfields::ammo_plasma, 0.0f);
	g_.set (&qfields::ammo_multi_rockets, 0.0f);
	g_.set (&qfields::ammo_lava_nails, 0.0f);
	if (!QI (qc::Backpack_HasAmmo (pk)))
	{
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (pk, G->vr_am_loot_aid, G->vr_am_loot_n);
	}
}

// vr_wornpack.qc:116
void VR_WP_Lose (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Lose);
	float share = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_reserve)));
	float n = qbi::floor (E (g_)->vr_ag_reserve * share);
	qc::VR_AG_Pocket (pk, E (g_)->vr_ag_wid, E (g_)->vr_ag_wflags, n);
	g_.set (&qfields::vr_ag_reserve, E (g_)->vr_ag_reserve - n);
	if (E (g_)->vr_ag_prop2)
	{
		n = qbi::floor (E (g_)->vr_ag_reserve2 * share);
		qc::VR_AG_Pocket (pk, E (g_)->vr_ag_wid2, E (g_)->vr_ag_wflags2, n);
		g_.set (&qfields::vr_ag_reserve2, E (g_)->vr_ag_reserve2 - n);
	}
	if (E (g_)->vr_ag_main_wid > 0.0f)
	{
		n = qbi::floor (E (g_)->vr_ag_main_reserve * share);
		qc::VR_AG_Pocket (pk, E (g_)->vr_ag_main_wid, E (g_)->vr_ag_main_wflags, n);
		g_.set (&qfields::vr_ag_main_reserve, E (g_)->vr_ag_main_reserve - n);
	}
	qc::VR_WP_Stock (pk, g_);
	qc::VR_WP_Log (Str (QI (
	    bi::sprintf (qstr::s_lost_its_pack_alive_reserve, E (g_)->classname.bits (), E (g_)->vr_ag_reserve, E (pk)->ammo_shells)
	        .bits ())));
}

// vr_wornpack.qc:140
void VR_WP_Free (Ent pk, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Free);
	glm::vec3 mn = E (pk)->mins;
	glm::vec3 mx = E (pk)->maxs;
	qc::Backpack_Setup (pk, qc::VR_WP_Scale (pk));
	bi::setmodel (pk, qc::VR_WP_Model (E (pk)->vr_ag_kind)); // (Backpack_Setup's is backpack.mdl: the enforcer's its own)
	// (its box round it as it was turned on the back)
	bi::setsize (pk, mn, mx);
	// (it can't hurt players just yet: VR_Prop_Flung)
	pk.set (&qfields::vr_monster_drop, G->time);
	pk.set (&qfields::velocity, vel);
	pk.set (&qfields::flags, E (pk)->flags - (float)((int)E (pk)->flags & (int)qk::FL_ONGROUND));
}

// vr_wornpack.qc:152
void VR_WP_Off (Ent pk, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Off);
	int g_ = E (pk)->vr_wp_wearer.ofs ();
	float t0 = E (pk)->vr_wp_state == qk::VR_WP_OFF;
	if (QI (t0))
	{
		return;
	}
	if (g_)
	{
		t0 = E (g_)->vr_wp_pack == pk;
	}
	if (QF (g_) && t0)
	{
		bi::ragdollbone (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), qk::QVR_WORNPACK);
		if (E (pk)->vr_wp_state == qk::VR_WP_WORN)
		{
			qc::VR_WP_Lose (pk, Ent (g_));
		}
		else
		{
			if (!QI (qc::Backpack_HasAmmo (pk)))
			{
				// (dead, its loot not yet counted: SoldierDrop's not run, gibbed first)
				qc::VR_WP_Stock (pk, Ent (g_));
			}
		}
		Ent (g_).set (&qfields::vr_wp_worn, 0.0f);
	}
	pk.set (&qfields::vr_wp_state, qk::VR_WP_OFF);
	// sound(pk, CHAN_AUTO, VR_WP_RIP_SOUND, min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_volume))), ATTN_NORM);
	qc::sound (pk,
	           0.0f,
	           Str (G->VR_WP_RIP_SOUND_),
	           qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_volume))),
	           qk::ATTN_NORM);
	G->vr_wp_rips = G->vr_wp_rips + 1.0f;
	G->vr_wp_rip_why = why;
	// vr_wp_rip_sound = VR_WP_RIP_SOUND;
	G->vr_wp_rip_sound = game::Str (G->VR_WP_RIP_SOUND_);
	G->vr_wp_rip_pack = pk;
	qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::pack_of_s_torn_off_s, E (g_)->classname.bits (), why).bits ())));
}

// vr_wornpack.qc:182
void VR_WP_Rip (Ent pk, Str why, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Rip);
	if (E (pk)->vr_wp_state == qk::VR_WP_OFF)
	{
		return;
	}
	qc::VR_WP_Off (pk, why);
	qc::VR_WP_Free (pk, vel);
}

// vr_wornpack.qc:194
float VR_WP_HandPull (Ent g_, Ent pl, float pnum, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_HandPull);
	glm::vec3 v0;
	if ((hand == qk::cVR_OffHand ? E (pl)->offhand_held.ofs () : E (pl)->mainhand_held.ofs ()) != g_.ofs ())
	{
		return -1.0f;
	}
	v0.x = 2.0f;
	v0.y = pnum;
	v0.z = hand;
	float f = bi::ragdollbone (g_, v0, qk::QVR_WORNPACK);
	if (f < 0.0f)
	{
		// (not held by its pack)
		return -1.0f;
	}
	v0.x = 3.0f;
	v0.y = pnum;
	v0.z = hand;
	float s = bi::ragdollbone (g_, v0, qk::QVR_WORNPACK);
	if (qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) >= 2.0f)
	{
		qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::hand_g_s_hold_force_0f, hand, f, s, 0.0f - E (pl)->velocity.z).bits ())));
	}
	return qbi::max_ (f, s * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_stiffness)));
}

// vr_wornpack.qc:222
float VR_WP_Lift (Ent pk, Ent g_, Ent, float pnum, float pull, float hands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Lift);
	glm::vec3 v0;
	if (((E (g_)->health <= 0.0f) || (E (pk)->vr_wp_lifted > 0.0f)) ||
	    pull < qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_force)))
	{
		pk.set (&qfields::vr_wp_over_at, E (pk)->vr_wp_lifted > 0.0f ? E (pk)->vr_wp_over_at : 0.0f);
		return 0.0f;
	}
	if (E (pk)->vr_wp_over_at <= 0.0f)
	{
		pk.set (&qfields::vr_wp_over_at, G->time);
	}
	if ((G->time - E (pk)->vr_wp_over_at) < qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_hold)))
	{
		return 0.0f;
	}
	float down = bi::isragdoll (g_);
	if (down != 0.0f)
	{
		if (!QI (E (g_)->vr_knockdown))
		{
			// (staggering: a hand on it takes it down first, then it can be lifted)
			return 0.0f;
		}
		float t0 = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_foegrab_lift_time)) + 1.0f;
		t0 = t0 * qc::VR_KD_DownScale (g_);
		g_.set (&qfields::vr_kd_until, qbi::max_ (E (g_)->vr_kd_until, G->time + t0));
	}
	v0.x = 8.0f;
	v0.y = pnum;
	v0.z = 0.0f;
	float held = bi::ragdollbone (g_, v0, qk::QVR_WORNPACK);
	if (held < 1.0f)
	{
		qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::pulled_at_0f_n_s_can, pull, E (g_)->classname.bits ()).bits ())));
		pk.set (&qfields::vr_wp_over_at, 0.0f);
		return 0.0f;
	}
	pk.set (&qfields::vr_wp_lifted, G->time);
	G->vr_wp_lifts = G->vr_wp_lifts + 1.0f;
	G->vr_wp_lift_pull = pull;
	G->vr_wp_two_hands = hands;
	qc::VR_WP_Log (Str (QI (
	    bi::sprintf (qstr::pulled_at_0f_n_g_hands,
	                 pull,
	                 hands,
	                 E (g_)->classname.bits (),
	                 down != 0.0f ? qstr::down_already.id () : qstr::standing.id (),
	                 held)
	        .bits ())));
	return 1.0f;
}

// vr_wornpack.qc:264
void VR_WP_Pull (Ent pk, Ent g_, Ent pl, float pnum, float pull, float hands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Pull);
	if (E (pk)->vr_wp_hold_at <= 0.0f)
	{
		pk.set (&qfields::vr_wp_hold_at, G->time);
	}
	if (qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) >= 2.0f)
	{
		qc::VR_WP_Log (
		    Str (QI (bi::sprintf (qstr::held_3f_s_pull_0f_n, G->time - E (pk)->vr_wp_hold_at, pull, hands).bits ())));
	}
	if ((G->time - E (pk)->vr_wp_hold_at) < qk::VR_WP_PULL_SETTLE)
	{
		return;
	}
	pk.set (&qfields::vr_wp_peak, qbi::max_ (E (pk)->vr_wp_peak, pull));
	qc::VR_WP_Lift (pk, g_, pl, pnum, pull, hands);
}

// vr_wornpack.qc:284
void VR_WP_Pulls (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Pulls);
	int t1 = I (77509); // (read before written on a path: the VM's slot)
	int pl = bi::nextent (G->world).ofs ();
	float pnum = 1.0f;
	float held = 0.0f;
	while (frame.turn ())
	{
		float t0 = QF (pl) && (pnum <= 16.0f);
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
		if (QCPP_SEQ (E (pl)->classname, qstr::player))
		{
			float pm = qc::VR_WP_HandPull (g_, Ent (pl), pnum, qk::cVR_MainHand);
			float po = qc::VR_WP_HandPull (g_, Ent (pl), pnum, qk::cVR_OffHand);
			t1 = QI (po >= 0.0f);
			if ((pm >= 0.0f) || QF (t1))
			{
				held = 1.0f;
				t1 = QI (po >= 0.0f);
				float hands = (pm >= 0.0f) + QF (t1);
				float pull = qbi::max_ (0.0f, pm) + qbi::max_ (0.0f, po);
				if (hands == 2.0f)
				{
					pull = pull * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_two_hand_mult));
				}
				qc::VR_WP_Pull (pk, g_, Ent (pl), pnum, pull, hands);
			}
		}
		pl = bi::nextent (Ent (pl)).ofs ();
		pnum = pnum + 1.0f;
	}
	if (!QI (held))
	{
		// (let go of: the next hold settles again)
		pk.set (&qfields::vr_wp_hold_at, 0.0f);
		pk.set (&qfields::vr_wp_over_at, 0.0f);
		pk.set (&qfields::vr_wp_lifted, 0.0f);
	}
}

// vr_wornpack.qc:322
void VR_WP_Tug (Ent pk, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Tug);
	int t1 = I (77510); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	int pl = bi::nextent (G->world).ofs ();
	float pnum = 1.0f;
	float held = 0.0f;
	while (frame.turn ())
	{
		float t0 = QF (pl) && (pnum <= 16.0f);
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
		if (QCPP_SEQ (E (pl)->classname, qstr::player))
		{
			v0.x = 5.0f;
			v0.y = pnum;
			v0.z = qk::cVR_MainHand;
			float sm = bi::ragdollbone (g_, v0, qk::QVR_WORNPACK);
			v0.x = 5.0f;
			v0.y = pnum;
			v0.z = qk::cVR_OffHand;
			float so = bi::ragdollbone (g_, v0, qk::QVR_WORNPACK);
			t1 = QI (so >= 0.0f);
			if ((sm >= 0.0f) || QF (t1))
			{
				held = 1.0f;
				t1 = QI (so >= 0.0f);
				float hands = (sm >= 0.0f) + QF (t1);
				float force = (qbi::max_ (0.0f, sm) + qbi::max_ (0.0f, so)) *
				              qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_lift_stiffness));
				force = force *
				        (hands == 2.0f ? qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_two_hand_mult)) : 1.0f);
				F (OFS_RETURN) = qbi::max_ (E (pk)->vr_wp_peak, force);
				pk.set (&qfields::vr_wp_peak, F (OFS_RETURN));
				if (qbi::cvar_hget (G->cvarh_vr_worn_backpack_debug) >= 2.0f)
				{
					qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::tug_0f_n_g_hands_main, force, hands, sm, so).bits ())));
				}
				if (qc::VR_WP_Lift (pk, g_, Ent (pl), pnum, force, hands) != 0.0f)
				{
					return;
				}
			}
		}
		pl = bi::nextent (Ent (pl)).ofs ();
		pnum = pnum + 1.0f;
	}
	if (!QI (held))
	{
		pk.set (&qfields::vr_wp_over_at, 0.0f);
		pk.set (&qfields::vr_wp_lifted, 0.0f);
	}
}

// vr_wornpack.qc:362
void VR_WP_Dead (Ent pk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Dead);
	if (E (pk)->vr_wp_state != qk::VR_WP_WORN)
	{
		return;
	}
	pk.set (&qfields::vr_wp_state, qk::VR_WP_DEAD);
	glm::vec3 mn = E (pk)->mins;
	glm::vec3 mx = E (pk)->maxs;
	qc::Backpack_Setup (pk, qc::VR_WP_Scale (pk));
	bi::setmodel (pk, qc::VR_WP_Model (E (pk)->vr_ag_kind)); // (Backpack_Setup's is backpack.mdl: the enforcer's its own)
	bi::setsize (pk, mn, mx);
	// (drawn where it sits on the back: not a lying item's offset)
	pk.set (&qfields::model_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (placed on its back each frame, not falling: VR_WP_Think)
	pk.set (&qfields::movetype, qk::MOVETYPE_NONE);
	pk.set (&qfields::vr_rigid, 0.0f);
	pk.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	pk.set (&qfields::think, game::Fn (fnum::VR_WP_Think));
	pk.set (&qfields::nextthink, G->time);
	// (no fading while it is worn)
	pk.set (&qfields::nextthink2, 0.0f);
	qc::VR_WP_Log (Str (
	    QI (bi::sprintf (qstr::its_wearer_dead_takeable_shells_g, E (pk)->ammo_shells, E (pk)->ammo_nails).bits ())));
}

// vr_wornpack.qc:388
void VR_AG_RemoveWith (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RemoveWith);
	float t1 = F (87644); // (read before written on a path: the VM's slot)
	int t0 = I (87640); // (read before written on a path: the VM's slot)
	int pk = E (e)->vr_wp_pack.ofs ();
	if (pk)
	{
		t0 = QI (E (pk)->vr_wp_wearer == e);
	}
	t0 = QI (QF (pk) && QF (t0));
	if (t0)
	{
		t1 = E (pk)->vr_wp_state != qk::VR_WP_OFF;
	}
	if (QF (t0) && t1)
	{
		qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::s_removed_its_pack_with_it, E (e)->classname.bits ()).bits ())));
		bi::remove (Ent (pk));
		G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
	}
	e.set (&qfields::vr_wp_pack, G->world);
	e.set (&qfields::vr_wp_worn, 0.0f);
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		t0 = QI (i == 0.0f);
		int w = t0 ? E (e)->vr_ag_prop.ofs () : E (e)->vr_ag_prop2.ofs ();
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
			if (E (w)->weapon == WID_CHAINSAW)
			{
				// (its engine's loop)
				qc::sound (Ent (w), qk::CHAN_WEAPON, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
			}
			Ent (w).set (&qfields::weaponinst, G->world);
			bi::remove (Ent (w));
			G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
		}
		i = i + 1.0f;
	}
	e.set (&qfields::vr_ag_prop2, G->world);
	e.set (&qfields::vr_ag_prop, G->world);
	int t = bi::find (G->world, fld::classname, qstr::vr_fueltank_worn).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->owner == e)
		{
			qc::VR_FuelTank_Hush (Ent (t));
			Ent (t).set (&qfields::vr_fuellink, G->world);
			// (find goes on past it)
			Ent (t).set (&qfields::classname, qstr::vr_fueltank_gone);
			bi::remove (Ent (t));
			G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
		}
		t = bi::find (Ent (t), fld::classname, qstr::vr_fueltank_worn).ofs ();
	}
	t0 = E (e)->vr_ag_poser.ofs ();
	if (t0)
	{
		t1 = E (E (e)->vr_ag_poser)->owner == e;
	}
	if (QF (t0) && t1)
	{
		bi::remove (E (e)->vr_ag_poser);
		e.set (&qfields::vr_ag_poser, G->world);
	}
}

// vr_wornpack.qc:434
void VR_WP_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Think);
	float t0;
	glm::vec3 v1;
	int pk = self.ofs ();
	int g_ = E (pk)->vr_wp_wearer.ofs ();
	if (E (pk)->vr_wp_state == qk::VR_WP_OFF)
	{
		return;
	}
	if (qc::VR_AG_Freed (Ent (g_)) && (E (g_)->vr_wp_pack.ofs () == pk))
	{
		// (removed outright, not dying: never a pack left behind)
		qc::VR_WP_Log (qstr::its_wearer_removed_the_pack_with);
		bi::remove (Ent (pk));
		return;
	}
	Ent (pk).set (&qfields::nextthink, G->time);
	if (E (pk)->vr_wp_baked != 0.0f)
	{
		t0 = (QCPP_ENOT (g_) || (E (g_)->vr_wp_pack.ofs () != pk)) || E (g_)->health <= 0.0f;
		if (QI (t0))
		{
			if (g_)
			{
				t0 = E (g_)->vr_wp_pack.ofs () == pk;
			}
			if (QF (g_) && t0)
			{
				bi::ragdollbone (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), qk::QVR_WORNPACK);
				Ent (g_).set (&qfields::vr_wp_worn, 0.0f);
				Ent (g_).set (&qfields::vr_wp_pack, G->world);
			}
			bi::remove (Ent (pk));
			return;
		}
		if (QCPP_SEQ (E (g_)->model, qstr::empty) || E (g_)->MG_deferred)
		{
			return;
		}
		if (bi::isragdoll (Ent (g_)) != 0.0f)
		{
			qc::VR_WP_Pulls (Ent (pk), Ent (g_));
			return;
		}
		qc::VR_WP_Tug (Ent (pk), Ent (g_));
		return;
	}
	if (QCPP_ENOT (g_) || E (g_)->vr_wp_pack.ofs () != pk)
	{
		// (removed, faded)
		qc::VR_WP_Rip (Ent (pk), qstr::its_wearer_gone, E (pk)->velocity);
		return;
	}
	if (E (g_)->health <= 0.0f && E (pk)->vr_wp_state == qk::VR_WP_WORN)
	{
		// (its loot counted as it drops it: VR_WP_DeathLoot)
		qc::VR_WP_Dead (Ent (pk));
	}
	if (QCPP_SEQ (E (g_)->model, qstr::empty) || E (g_)->MG_deferred)
	{
		// (unseen with it)
		bi::setmodel (Ent (pk), qstr::empty);
		return;
	}
	if (QCPP_SEQ (E (pk)->model, qstr::empty))
	{
		bi::setmodel (Ent (pk), qc::VR_WP_Model (E (pk)->vr_ag_kind));
	}
	float lodNear = qbi::cvar_hget (G->cvarh_vr_worn_backpack_lod_near);
	t0 = (lodNear > 0.0f) && (E (pk)->vr_wp_state == qk::VR_WP_WORN) && (E (g_)->health > 0.0f) &&
	     !bi::isragdoll (Ent (g_));
	if (QI (t0))
	{
		bi::unseenfar (Ent (g_), lodNear, Ent (pk));
	}
	if (t0 && F (OFS_RETURN))
	{
		return;
	}
	qc::VR_WP_Size (Ent (pk));
	if (!QI (qc::VR_WP_Place (Ent (pk), Ent (g_))))
	{
		glm::vec3 v0 = E (g_)->velocity;
		t0 = qc::crandom () * 150.0f;
		float t1 = qc::crandom () * 150.0f;
		v1.x = t0;
		v1.y = t1;
		v1.z = 250.0f;
		qc::VR_WP_Rip (Ent (pk), qstr::gibbed, v0 + v1);
		return;
	}
	if (bi::isragdoll (Ent (g_)) != 0.0f)
	{
		qc::VR_WP_Pulls (Ent (pk), Ent (g_));
		return;
	}
	if (E (pk)->vr_wp_state == qk::VR_WP_WORN && E (g_)->health > 0.0f)
	{
		qc::VR_WP_Tug (Ent (pk), Ent (g_));
	}
}

// vr_wornpack.qc:521
float VR_WP_Ranged (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Ranged);
	return (wid > 0.0f) && (qc::VR_AG_Class (wid) != VR_AG_CLASS_FISTS) && (qc::VR_AG_Class (wid) != VR_AG_CLASS_MELEE);
}

// vr_wornpack.qc:527
float VR_WP_CarriesRanged (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_CarriesRanged);
	float t0 = qc::VR_WP_Ranged (E (e)->vr_ag_wid);
	float t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (e)->vr_ag_prop2.bits ();
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_WP_Ranged (E (e)->vr_ag_wid2);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	return t0 || t1 || qc::VR_WP_Ranged (E (e)->vr_ag_main_wid);
}

// vr_wornpack.qc:534
float VR_WP_Packless (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Packless);
	float t1;
	// return e.vr_ag && !e.vr_wp_had && !MG3_NoBackpack(e); // (enfpack2: the enforcer as the others, one rule for all)
	float t0 = E (e)->vr_ag;
	if (QI (t0))
	{
		t1 = !E (e)->vr_wp_had;
	}
	return t0 && t1 && !qc::MG3_NoBackpack (e);
}

// The worn pack's model by its wearer's kind: the enforcer's own (cut out of progs/vrenforcer.mdl: enfpack), else
// progs/backpack.mdl. (C++ only.)
Str VR_WP_Model (float kind)
{
	QCPP_VM ();
	return kind == 1.0f ? Str::engine ("progs/vrenfpack.mdl") : Str (qstr::progs_backpack_mdl); // (VR_AM_ENFORCER)
}

// vr_wornpack.qc:539
void VR_WP_Spawn (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Spawn);
	if ((!E (e)->vr_ag) || E (e)->vr_wp_pack.bits () || E (e)->vr_dummy_dead)
	{
		return;
	}
	// (One rule for every armed humanoid, the enforcer too since enfpack2: a ranged weapon carried, not in MG3's
	// campaign; the enforcer's pack is its own model, VR_WP_Model.)
	if (qc::MG3_NoBackpack (e) || !qc::VR_WP_CarriesRanged (e))
	{
		return;
	}
	const Str model = qc::VR_WP_Model (E (e)->vr_ag_kind);
	bi::precache_model (model);
	// precache_sound(VR_WP_RIP_SOUND);
	bi::precache_sound (Str (G->VR_WP_RIP_SOUND_));
	int pk = bi::spawn ().ofs ();
	Ent (pk).set (&qfields::classname, qstr::vr_wornpack);
	Ent (pk).set (&qfields::netname, qstr::backpack);
	bi::setmodel (Ent (pk), model);
	Ent (pk).set (&qfields::vr_ag_kind, E (e)->vr_ag_kind);
	qc::VR_WP_Size (Ent (pk));
	// (no hand takes it from the living, no force grab finds it)
	Ent (pk).set (&qfields::solid, qk::SOLID_NOT);
	Ent (pk).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (pk).set (&qfields::vr_wp_wearer, e);
	Ent (pk).set (&qfields::vr_wp_state, qk::VR_WP_WORN);
	Ent (pk).set (&qfields::think, game::Fn (fnum::VR_WP_Think));
	Ent (pk).set (&qfields::nextthink, G->time);
	e.set (&qfields::vr_wp_pack, Ent (pk));
	e.set (&qfields::vr_wp_worn, 1.0f);
	e.set (&qfields::vr_wp_had, 1.0f);
	bi::setorigin (Ent (pk), E (e)->origin);
	qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::s_wears_a_pack, E (e)->classname.bits ()).bits ())));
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
	const Str model = qc::VR_WP_Model (1.0f); // (VR_AM_ENFORCER)
	bi::precache_model (model);
	self.set (&qfields::vr_ag_kind, 1.0f); // (VR_WP_Scale: the enforcer pack's scale)
	const float s = qc::VR_WP_Scale (self);
	qc::Backpack_Setup (self, s);
	bi::setmodel (self, model);
	bi::setsize (self, glm::vec3 (-7.0f, -10.0f, 0.0f) * s, glm::vec3 (7.0f, 10.0f, 28.0f) * s);
	self.set (&qfields::classname, Str::engine ("item_vr_enfpack")); // (kept for the toolgun's permanent placements)
	self.set (&qfields::netname, qstr::backpack);
	self.set (&qfields::think2, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink2, 0.0f);
	qc::VR_AM_Row (1.0f); // (the loot an enforcer's pack holds: VR_WP_Stock's)
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (self, G->vr_am_loot_aid, G->vr_am_loot_n);
}

// vr_wornpack.qc:590
void VR_WP_Refit (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Refit);
	int t1 = I (87644); // (read before written on a path: the VM's slot)
	int t0 = E (e)->vr_wp_pack.ofs ();
	if (t0)
	{
		t1 = QI (!E (E (e)->vr_wp_pack)->vr_wp_baked);
	}
	if (QF (t0) && QF (t1) && !qc::VR_WP_CarriesRanged (e))
	{
		bi::remove (E (e)->vr_wp_pack);
		e.set (&qfields::vr_wp_pack, G->world);
		e.set (&qfields::vr_wp_worn, 0.0f);
		e.set (&qfields::vr_wp_had, 0.0f);
		return;
	}
	qc::VR_WP_Spawn (e);
}

// vr_wornpack.qc:609
void VR_WP_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Hit);
	int pk = E (targ)->vr_wp_pack.ofs ();
	G->vr_wp_hit_counted = 0.0f;
	if ((QCPP_ENOT (pk) || E (pk)->vr_wp_baked || (E (pk)->vr_wp_state != qk::VR_WP_WORN)) ||
	    E (pk)->vr_wp_wearer != targ || (inflictor == G->world) || (take <= 0.0f))
	{
		return;
	}
	if (QCPP_SEQ (E (inflictor)->classname, qstr::vr_adpoison) || (E (inflictor)->vr_adgun_poison > 0.0f))
	{
		// (poison: the pack doesn't mind)
		return;
	}
	float share = 1.0f;
	int kind = qstr::hit.id ();
	float d = 0.0f;
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_worn_backpack_pool_blast);
		share = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
		kind = qstr::blast.id ();
	}
	else
	{
		// (sysdmg: a pure burn by its flags: a burn's ticks, AD's flame in a hand or a pyro's)
		const int df = qc::VR_Hit_InflictorFlags (inflictor);
		if ((df & dmgf::fire) != 0 && (df & dmgf::noImpulse) != 0)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_worn_backpack_pool_fire);
			share = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
			kind = qstr::fire.id ();
		}
		else
		{
			qc::VR_HitReact_Where (targ, inflictor, attacker);
			if (qveq (G->vr_hr_at, (E (targ)->absmin + E (targ)->absmax) * 0.5f))
			{
				// (where it struck isn't known)
				return;
			}
			d = bi::ragdollbone (targ, G->vr_hr_at, qk::QVR_WORNPACK_AT);
			if ((d < 0.0f) || (d > (G->hit_kind == qk::QVR_HITKIND_SHOT ? qk::VR_WP_SHOT_REACH : qk::VR_WP_HIT_REACH)))
			{
				return;
			}
		}
	}
	if (share <= 0.0f)
	{
		return;
	}
	G->vr_wp_hit_counted = take * share;
	Ent (pk).set (&qfields::vr_wp_dmg, E (pk)->vr_wp_dmg + G->vr_wp_hit_counted);
	float pool = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_pool));
	qc::VR_WP_Log (Str (
	    QI (bi::sprintf (qstr::s_on_its_pack_1f_units, kind, d, G->vr_wp_hit_counted, E (pk)->vr_wp_dmg, pool).bits ())));
	float t0 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	float t1 = (t0 != 0.0f) && (E (targ)->enemy == G->world);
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
		qc::VR_Stealth_Spot (targ, attacker);
	}
	float torn = 0.0f;
	if (pool > 0.0f)
	{
		torn = E (pk)->vr_wp_dmg >= pool;
	}
	if (!QI (torn))
	{
		if (QCPP_SEQ (kind, qstr::hit))
		{
			t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_hit_roll)) * take;
			float chance = qbi::min_ (1.0f, t0 / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_hit_ref)));
			if (chance > 0.0f)
			{
				torn = qbi::random () < chance;
			}
		}
	}
	if (!QI (torn))
	{
		return;
	}
	glm::vec3 from = QCPP_SEQ (kind, qstr::hit) ? G->vr_hr_at : bi::limbpiece (targ, 0.0f, 22.0f);
	glm::vec3 dir = qbi::normalize (
	    from - (qveq (E (inflictor)->origin, from) ? E (attacker)->origin : E (inflictor)->origin));
	qc::VR_WP_Rip (Ent (pk),
	               Str (QCPP_SEQ (kind, qstr::hit) ? qstr::hit.id () : kind),
	               (E (targ)->velocity + (dir * 180.0f)) + glm::vec3 (0.0f, 0.0f, 120.0f));
}

// vr_wornpack.qc:685
void VR_WP_Impact (Ent m, glm::vec3, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Impact);
	int pk = E (m)->vr_wp_pack.ofs ();
	float t1 = E (pk)->vr_wp_baked;
	if ((QCPP_ENOT (pk) || t1 || (E (pk)->vr_wp_state == qk::VR_WP_OFF) ||
	     (xSpeed < qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_worn_backpack_impact)))) ||
	    !bi::isragdoll (m))
	{
		return;
	}
	qc::VR_WP_Log (Str (QI (bi::sprintf (qstr::a_landing_at_1f_m_s, xSpeed).bits ())));
	qc::VR_WP_Rip (Ent (pk), qstr::landing, (E (m)->velocity * 0.5f) + glm::vec3 (0.0f, 0.0f, 160.0f));
}

// vr_wornpack.qc:696
void VR_WP_Taken (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_Taken);
	if (QCPP_SNE (E (e)->classname, qstr::vr_wornpack) || (E (e)->vr_wp_state == qk::VR_WP_OFF))
	{
		return;
	}
	qc::VR_WP_Off (e, qstr::taken);
	e.set (&qfields::think, game::Fn (fnum::backpack_think));
	e.set (&qfields::nextthink, G->time + 0.0199999996f);
	e.set (&qfields::nextthink2, G->time + 120.0f);
	e.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	e.set (&qfields::vr_rigid, 1.0f);
}

// vr_wornpack.qc:710
float VR_WP_HandOnPack (Ent m, Ent pl, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_HandOnPack);
	int pk = E (m)->vr_wp_pack.ofs ();
	if (QCPP_ENOT (pk) || E (pk)->vr_wp_state != qk::VR_WP_DEAD)
	{
		return 0.0f;
	}
	float d = bi::ragdollbone (m,
	                           (E (pl)->handpos * float (hand != qk::cVR_OffHand)) +
	                               (E (pl)->offhandpos * float (hand == qk::cVR_OffHand)),
	                           qk::QVR_WORNPACK_AT);
	return (d >= 0.0f) && (d <= qk::VR_WP_HAND_REACH);
}

// vr_wornpack.qc:723
float VR_WP_DeathLoot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WP_DeathLoot);
	float t0 = self->vr_wp_had;
	if (!QI (t0))
	{
		return 0.0f;
	}
	G->vr_wp_deathloots = G->vr_wp_deathloots + 1.0f;
	int pk = self->vr_wp_pack.ofs ();
	if (pk)
	{
		t0 = E (pk)->vr_wp_wearer == self;
	}
	if ((QF (pk) && t0) && E (pk)->vr_wp_state != qk::VR_WP_OFF)
	{
		qc::VR_WP_Stock (Ent (pk), self);
		qc::VR_WP_Dead (Ent (pk));
	}
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
