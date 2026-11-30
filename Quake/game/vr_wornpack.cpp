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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_wp_size = 4233;
constexpr int angles = 19;
constexpr int origin = 10;
constexpr int velocity = 16;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int ammo_lava_nails = 2787;
constexpr int ammo_multi_rockets = 2788;
constexpr int ammo_plasma = 2789;
constexpr int vr_ag_reserve = 868;
constexpr int vr_ag_reserve2 = 883;
constexpr int vr_ag_main_reserve = 4035;
constexpr int vr_monster_drop = 1152;
constexpr int flags = 76;
constexpr int vr_wp_worn = 1005;
constexpr int vr_wp_state = 1008;
constexpr int vr_wp_over_at = 4236;
constexpr int vr_kd_until = 1048;
constexpr int vr_wp_lifted = 4238;
constexpr int vr_wp_hold_at = 4235;
constexpr int vr_wp_peak = 1010;
constexpr int classname = 28;
constexpr int model_offset = 116;
constexpr int movetype = 8;
constexpr int vr_rigid = 348;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int nextthink2 = 123;
constexpr int vr_wp_pack = 1006;
constexpr int weaponinst = 129;
constexpr int vr_ag_prop2 = 882;
constexpr int vr_ag_prop = 867;
constexpr int vr_fuellink = 822;
constexpr int vr_ag_poser = 4055;
constexpr int netname = 74;
constexpr int solid = 9;
constexpr int vr_wp_baked = 4234;
constexpr int vr_wp_wearer = 1009;
constexpr int vr_ag_kind = 864;
constexpr int vr_wp_had = 1007;
constexpr int vr_wp_dmg = 4237;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int limbpiece = 187;
constexpr int setsize = 5;
constexpr int ragdollbone = 176;
constexpr int isragdoll = 149;
constexpr int nextent = 41;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int unseenfar = 150;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// vr_wornpack.qc:46
void VR_WP_Log (int s)
{
	QCPP_ENTERF(20490, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_worn_backpack_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug) != 0.0f;
	if (t0)
	{
		// dprint(sprintf("wornpack: %s\n", s));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(72193, "wornpack: %s\n"), s));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:55
float VR_WP_Scale (int pk)
{
	QCPP_ENTERF(20491, 2);
	float s, ternary, ternary_77502, t0;
	// float s = VR_AM_KnightBody(pk.vr_ag_kind) ? cvar_hget(cvarh_vr_worn_backpack_knight_scale) :
	t0 = qc::VR_AM_KnightBody(E(pk)->vr_ag_kind) != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_knight_scale);
		ternary = t0;
		// pk.vr_ag_kind == VR_AM_DKNIGHT ? cvar_hget(cvarh_vr_worn_backpack_dknight_scale) : cvar_hget(cvarh_vr_worn_backpack_grunt_scale);
	}
	else
	{
		if (E(pk)->vr_ag_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			t0 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_dknight_scale);
			ternary_77502 = t0;
		}
		else
		{
			ternary_77502 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_grunt_scale);
		}
		ternary = ternary_77502;
	}
	s = ternary;
	// return min(2, max(0.1, s));
	F(OFS_RETURN) = qbi::max_(0.100000001f, s);
	return QRET(qbi::min_(2.0f, F(OFS_RETURN)));
}

// vr_wornpack.qc:63
void VR_WP_Size (int pk)
{
	QCPP_ENTERF(20492, 2);
	float s;
	// float s = VR_WP_Scale(pk);
	s = qc::VR_WP_Scale(pk);
	// if(s != pk.vr_wp_size)
	if (s != E(pk)->vr_wp_size)
	{
		// pk.vr_wp_size = s;
		QSETF(pk, fld::vr_wp_size, 688236, s);
		// VR_ScaleUtil_SetScale(pk, VR_ScaleUtil_GetUniformScaleVector(s));
		QSETV(OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector(s));
		qc::VR_ScaleUtil_SetScale(pk, QV(OFS_RETURN));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:75
float VR_WP_Place (int pk, int g_)
{
	QCPP_ENTERF(20493, 4);
	glm::vec3 o, mid, ext;
	// vector o = limbpiece(g, 0, 30); // (20..23 found at once: 30 its 20, then 31..33 its 21..23)
	o = QBUILTINV(qb::limbpiece, g_, 0.0f, 30.0f);
	// if(o == '0 0 0')
	if (qveq(o, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// pk.angles = limbpiece(g, 0, 31);
	QBUILTIN(qb::limbpiece, g_, 0.0f, 31.0f);
	QSETV3(pk, fld::angles, 688256, QV(OFS_RETURN));
	// pk.origin = o; // (linked once, by setsize below: setorigin's link as well cost a second one each frame, archive/PERF_1102.md)
	QSETV3(pk, fld::origin, 688258, o);
	// vector mid = limbpiece(g, 0, 32) - o;
	mid = QBUILTINV(qb::limbpiece, g_, 0.0f, 32.0f) - o;
	// vector ext = limbpiece(g, 0, 33); // (the level box round its model's box as it is turned)
	ext = QBUILTINV(qb::limbpiece, g_, 0.0f, 33.0f);
	// if(ext == '0 0 0')
	if (qveq(ext, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// ext = '1 1 1' * 16.6 * VR_WP_Scale(pk);
		ext = glm::vec3(16.6000004f, 16.6000004f, 16.6000004f) * qc::VR_WP_Scale(pk);
	}
	// setsize(pk, mid - ext, mid + ext);
	QBUILTIN(qb::setsize, pk, mid - ext, mid + ext);
	// pk.velocity = g.velocity;
	QSETV3(pk, fld::velocity, 688282, E(g_)->velocity);
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_wornpack.qc:96
void VR_WP_Stock (int pk, int g_)
{
	QCPP_ENTERF(20494, 51);
	float t0;
	// pk.ammo_shells = pk.ammo_shells + g.ammo_shells;
	t0 = E(pk)->ammo_shells + E(g_)->ammo_shells;
	QSETF(pk, fld::ammo_shells, 688288, t0);
	// pk.ammo_nails = pk.ammo_nails + g.ammo_nails;
	t0 = E(pk)->ammo_nails + E(g_)->ammo_nails;
	QSETF(pk, fld::ammo_nails, 688293, t0);
	// pk.ammo_rockets = pk.ammo_rockets + g.ammo_rockets;
	t0 = E(pk)->ammo_rockets + E(g_)->ammo_rockets;
	QSETF(pk, fld::ammo_rockets, 688298, t0);
	// pk.ammo_cells = pk.ammo_cells + g.ammo_cells;
	t0 = E(pk)->ammo_cells + E(g_)->ammo_cells;
	QSETF(pk, fld::ammo_cells, 688303, t0);
	// pk.ammo_lava_nails = pk.ammo_lava_nails + g.ammo_lava_nails;
	t0 = E(pk)->ammo_lava_nails + E(g_)->ammo_lava_nails;
	QSETF(pk, fld::ammo_lava_nails, 688308, t0);
	// pk.ammo_multi_rockets = pk.ammo_multi_rockets + g.ammo_multi_rockets;
	t0 = E(pk)->ammo_multi_rockets + E(g_)->ammo_multi_rockets;
	QSETF(pk, fld::ammo_multi_rockets, 688313, t0);
	// pk.ammo_plasma = pk.ammo_plasma + g.ammo_plasma;
	t0 = E(pk)->ammo_plasma + E(g_)->ammo_plasma;
	QSETF(pk, fld::ammo_plasma, 688318, t0);
	// g.ammo_shells = g.ammo_nails = g.ammo_rockets = g.ammo_cells = 0;
	QSETF(g_, fld::ammo_cells, 688320, 0.0f);
	QSETF(g_, fld::ammo_rockets, 688322, 0.0f);
	QSETF(g_, fld::ammo_nails, 688324, 0.0f);
	QSETF(g_, fld::ammo_shells, 688326, 0.0f);
	// g.ammo_lava_nails = g.ammo_multi_rockets = g.ammo_plasma = 0;
	QSETF(g_, fld::ammo_plasma, 688328, 0.0f);
	QSETF(g_, fld::ammo_multi_rockets, 688330, 0.0f);
	QSETF(g_, fld::ammo_lava_nails, 688332, 0.0f);
	// if(!Backpack_HasAmmo(pk))
	t0 = qc::Backpack_HasAmmo(pk);
	if (!QI(t0))
	{
		// VR_AM_Row(g.vr_ag_kind);
		qc::VR_AM_Row(E(g_)->vr_ag_kind);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(pk, vr_am_loot_aid, vr_am_loot_n);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId(pk, G->vr_am_loot_aid, G->vr_am_loot_n);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:116
void VR_WP_Lose (int pk, int g_)
{
	QCPP_ENTERF(20495, 2);
	float share, n;
	// float share = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_reserve)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_worn_backpack_reserve);
	share = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// float n = floor(g.vr_ag_reserve * share);
	n = qbi::floor(E(g_)->vr_ag_reserve * share);
	// VR_AG_Pocket(pk, g.vr_ag_wid, g.vr_ag_wflags, n);
	qc::VR_AG_Pocket(pk, E(g_)->vr_ag_wid, E(g_)->vr_ag_wflags, n);
	// g.vr_ag_reserve = g.vr_ag_reserve - n;
	QSETF(g_, fld::vr_ag_reserve, 688365, E(g_)->vr_ag_reserve - n);
	// if(g.vr_ag_prop2)
	if (E(g_)->vr_ag_prop2)
	{
		// n = floor(g.vr_ag_reserve2 * share);
		n = qbi::floor(E(g_)->vr_ag_reserve2 * share);
		// VR_AG_Pocket(pk, g.vr_ag_wid2, g.vr_ag_wflags2, n);
		qc::VR_AG_Pocket(pk, E(g_)->vr_ag_wid2, E(g_)->vr_ag_wflags2, n);
		// g.vr_ag_reserve2 = g.vr_ag_reserve2 - n;
		QSETF(g_, fld::vr_ag_reserve2, 688380, E(g_)->vr_ag_reserve2 - n);
	}
	// if(g.vr_ag_main_wid > 0)
	if (E(g_)->vr_ag_main_wid > 0.0f)
	{
		// n = floor(g.vr_ag_main_reserve * share);
		n = qbi::floor(E(g_)->vr_ag_main_reserve * share);
		// VR_AG_Pocket(pk, g.vr_ag_main_wid, g.vr_ag_main_wflags, n);
		qc::VR_AG_Pocket(pk, E(g_)->vr_ag_main_wid, E(g_)->vr_ag_main_wflags, n);
		// g.vr_ag_main_reserve = g.vr_ag_main_reserve - n;
		QSETF(g_, fld::vr_ag_main_reserve, 688396, E(g_)->vr_ag_main_reserve - n);
	}
	// VR_WP_Stock(pk, g);
	qc::VR_WP_Stock(pk, g_);
	// pk.ammo_shells));
	qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72197, "%s lost its pack alive: reserve now %g (shells in the pack %..."), QF(E(g_)->classname), E(g_)->vr_ag_reserve, E(pk)->ammo_shells)));
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:140
void VR_WP_Free (int pk, glm::vec3 vel)
{
	QCPP_ENTERF(20496, 4);
	int t0;
	glm::vec3 mn, mx;
	// vector mn = pk.mins;
	mn = E(pk)->mins;
	// vector mx = pk.maxs;
	mx = E(pk)->maxs;
	// Backpack_Setup(pk, VR_WP_Scale(pk));
	F(OFS_RETURN) = qc::VR_WP_Scale(pk);
	qc::Backpack_Setup(pk, F(OFS_RETURN));
	// setsize(pk, mn, mx); // (its box round it as it was turned on the back)
	QBUILTIN(qb::setsize, pk, mn, mx);
	// pk.vr_monster_drop = time; // (it can't hurt players just yet: VR_Prop_Flung)
	QSETF(pk, fld::vr_monster_drop, 688420, G->time);
	// pk.velocity = vel;
	QSETV3(pk, fld::velocity, 688422, vel);
	// pk.flags = pk.flags - (pk.flags & FL_ONGROUND);
	t0 = QI(E(pk)->flags - (float)((int)E(pk)->flags & (int)G->FL_ONGROUND_));
	QSETF(pk, fld::flags, 688428, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:152
void VR_WP_Off (int pk, int why)
{
	QCPP_ENTERF(20497, 4);
	float t0;
	int g_;
	// entity g = pk.vr_wp_wearer;
	g_ = E(pk)->vr_wp_wearer;
	// if(pk.vr_wp_state == VR_WP_OFF)
	t0 = E(pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(g && g.vr_wp_pack == pk)
	if (g_)
	{
		t0 = E(g_)->vr_wp_pack == pk;
	}
	if (QF(g_) && t0)
	{
		// ragdollbone(g, '1 0 0', QVR_WORNPACK);
		QBUILTIN(qb::ragdollbone, g_, glm::vec3(1.0f, 0.0f, 0.0f), G->QVR_WORNPACK_);
		// if(pk.vr_wp_state == VR_WP_WORN)
		if (E(pk)->vr_wp_state == G->TRUE_)
		{
			// VR_WP_Lose(pk, g);
			qc::VR_WP_Lose(pk, g_);
			// else if(!Backpack_HasAmmo(pk))
		}
		else
		{
			t0 = qc::Backpack_HasAmmo(pk);
			if (!QI(t0))
			{
				// VR_WP_Stock(pk, g); // (dead, its loot not yet counted: SoldierDrop's not run, gibbed first)
				qc::VR_WP_Stock(pk, g_);
			}
			// g.vr_wp_worn = 0;
		}
		QSETF(g_, fld::vr_wp_worn, 688459, 0.0f);
	}
	// pk.vr_wp_state = VR_WP_OFF;
	QSETF(pk, fld::vr_wp_state, 688461, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound(pk, CHAN_AUTO, VR_WP_RIP_SOUND, min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_volume))), ATTN_NORM);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_worn_backpack_volume);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	F(OFS_RETURN) = qbi::min_(1.0f, F(OFS_RETURN));
	qc::sound(pk, G->cVR_OffHand, G->VR_WP_RIP_SOUND_, F(OFS_RETURN), G->TRUE_);
	// vr_wp_rips = vr_wp_rips + 1;
	G->vr_wp_rips = G->vr_wp_rips + 1.0f;
	// vr_wp_rip_why = why;
	G->vr_wp_rip_why = why;
	// vr_wp_rip_sound = VR_WP_RIP_SOUND;
	G->vr_wp_rip_sound = G->VR_WP_RIP_SOUND_;
	// vr_wp_rip_pack = pk;
	G->vr_wp_rip_pack = pk;
	// VR_WP_Log(sprintf("pack of %s torn off (%s)", g.classname, why));
	qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72198, "pack of %s torn off (%s)"), QF(E(g_)->classname), why)));
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:182
void VR_WP_Rip (int pk, int why, glm::vec3 vel)
{
	QCPP_ENTERF(20498, 3);
	// if(pk.vr_wp_state == VR_WP_OFF)
	if (E(pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_WP_Off(pk, why);
	qc::VR_WP_Off(pk, why);
	// VR_WP_Free(pk, vel);
	qc::VR_WP_Free(pk, vel);
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:194
float VR_WP_HandPull (int g_, int pl, float pnum, float hand)
{
	QCPP_ENTERF(20499, 2);
	float f, s, t0;
	int ternary;
	glm::vec3 v0;
	// if(VR_Hand_Thing(pl, hand) != g)
	if (hand == G->cVR_OffHand)
	{
		ternary = E(pl)->offhand_held;
	}
	else
	{
		ternary = E(pl)->mainhand_held;
	}
	if (ternary != g_)
	{
		// return -1;
		return QRET(-1.0f);
	}
	// float f = ragdollbone(g, [2, pnum, hand], QVR_WORNPACK);
	v0.x = 2.0f;
	v0.y = pnum;
	v0.z = hand;
	f = QBUILTINF(qb::ragdollbone, g_, v0, G->QVR_WORNPACK_);
	// if(f < 0)
	if (f < 0.0f)
	{
		// return -1; // (not held by its pack)
		return QRET(-1.0f);
	}
	// float s = ragdollbone(g, [3, pnum, hand], QVR_WORNPACK);
	v0.x = 3.0f;
	v0.y = pnum;
	v0.z = hand;
	s = QBUILTINF(qb::ragdollbone, g_, v0, G->QVR_WORNPACK_);
	// if(cvar_hget(cvarh_vr_worn_backpack_debug) >= 2)
	t0 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug) >= 2.0f;
	if (QI(t0))
	{
		// -pl.velocity_z));
		qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72199, "hand %g's hold: force %.0f N, the held point %.2f units off ..."), hand, f, s, 0.0f - E(pl)->velocity.z)));
	}
	// return max(f, s * max(0, cvar_hget(cvarh_vr_worn_backpack_lift_stiffness)));
	t0 = s * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_lift_stiffness));
	return QRET(qbi::max_(f, t0));
}

// vr_wornpack.qc:222
float VR_WP_Lift (int pk, int g_, int, float pnum, float pull, float hands)
{
	QCPP_ENTERF(20500, 3);
	float t1 = F(87644); // (read before written on a path: the VM's slot)
	float ternary, down, held, t0;
	int ternary_77508;
	glm::vec3 v0;
	// if(g.health <= 0 || pk.vr_wp_lifted > 0 || pull < max(1, cvar_hget(cvarh_vr_worn_backpack_lift_force)))
	t0 = E(g_)->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = E(pk)->vr_wp_lifted > 0.0f;
	}
	if ((t0 || t1) || pull < qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_lift_force)))
	{
		// pk.vr_wp_over_at = pk.vr_wp_lifted > 0 ? pk.vr_wp_over_at : 0;
		if (E(pk)->vr_wp_lifted > 0.0f)
		{
			ternary = E(pk)->vr_wp_over_at;
		}
		else
		{
			ternary = 0.0f;
		}
		QSETF(pk, fld::vr_wp_over_at, 688571, ternary);
		// return FALSE;
		return QRET(0.0f);
	}
	// if(pk.vr_wp_over_at <= 0)
	if (E(pk)->vr_wp_over_at <= 0.0f)
	{
		// pk.vr_wp_over_at = time;
		QSETF(pk, fld::vr_wp_over_at, 688577, G->time);
	}
	// if(time - pk.vr_wp_over_at < max(0, cvar_hget(cvarh_vr_worn_backpack_lift_hold)))
	t0 = G->time - E(pk)->vr_wp_over_at;
	t0 = t0 < qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_lift_hold));
	if (QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float down = isragdoll(g);
	down = QBUILTINF(qb::isragdoll, g_);
	// if(down)
	if (down != 0.0f)
	{
		// if(!g.vr_knockdown)
		if (!QI(E(g_)->vr_knockdown))
		{
			// return FALSE; // (staggering: a hand on it takes it down first, then it can be lifted)
			return QRET(0.0f);
		}
		// g.vr_kd_until = max(g.vr_kd_until, time + (max(0.1, cvar_hget(cvarh_vr_foegrab_lift_time)) + 1) * VR_KD_DownScale(g));
		t0 = qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_foegrab_lift_time)) + 1.0f;
		t0 = t0 * qc::VR_KD_DownScale(g_);
		F(OFS_RETURN) = qbi::max_(E(g_)->vr_kd_until, G->time + t0);
		QSETF(g_, fld::vr_kd_until, 688610, F(OFS_RETURN));
	}
	// float held = ragdollbone(g, [8, pnum, 0], QVR_WORNPACK);
	v0.x = 8.0f;
	v0.y = pnum;
	v0.z = 0.0f;
	held = QBUILTINF(qb::ragdollbone, g_, v0, G->QVR_WORNPACK_);
	// if(held < 1)
	if (held < 1.0f)
	{
		// VR_WP_Log(sprintf("pulled at %.0f N: %s can't be lifted now", pull, g.classname));
		qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72200, "pulled at %.0f N: %s can't be lifted now"), pull, QF(E(g_)->classname))));
		// pk.vr_wp_over_at = 0;
		QSETF(pk, fld::vr_wp_over_at, 688628, 0.0f);
		// return FALSE;
		return QRET(0.0f);
	}
	// pk.vr_wp_lifted = time;
	QSETF(pk, fld::vr_wp_lifted, 688631, G->time);
	// vr_wp_lifts = vr_wp_lifts + 1;
	G->vr_wp_lifts = G->vr_wp_lifts + 1.0f;
	// vr_wp_lift_pull = pull;
	G->vr_wp_lift_pull = pull;
	// vr_wp_two_hands = hands;
	G->vr_wp_two_hands = hands;
	// down ? "down already" : "standing", held));
	if (down != 0.0f)
	{
		ternary_77508 = QSTR(72202, "down already");
	}
	else
	{
		ternary_77508 = QSTR(58499, "standing");
	}
	qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72201, "pulled at %.0f N (%g hands): %s lifted by its pack (%s), hel..."), pull, hands, QF(E(g_)->classname), ternary_77508, held)));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_wornpack.qc:264
void VR_WP_Pull (int pk, int g_, int pl, float pnum, float pull, float hands)
{
	QCPP_ENTERF(20501, 3);
	float t0;
	// if(pk.vr_wp_hold_at <= 0)
	if (E(pk)->vr_wp_hold_at <= 0.0f)
	{
		// pk.vr_wp_hold_at = time;
		QSETF(pk, fld::vr_wp_hold_at, 688654, G->time);
	}
	// if(cvar_hget(cvarh_vr_worn_backpack_debug) >= 2)
	t0 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug) >= 2.0f;
	if (QI(t0))
	{
		// VR_WP_Log(sprintf("held %.3f s: pull %.0f N (%g hands)", time - pk.vr_wp_hold_at, pull, hands));
		qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72203, "held %.3f s: pull %.0f N (%g hands)"), G->time - E(pk)->vr_wp_hold_at, pull, hands)));
	}
	// if(time - pk.vr_wp_hold_at < VR_WP_PULL_SETTLE)
	if ((G->time - E(pk)->vr_wp_hold_at) < G->VR_COUNTER_PULSE_EVERY_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// pk.vr_wp_peak = max(pk.vr_wp_peak, pull);
	F(OFS_RETURN) = qbi::max_(E(pk)->vr_wp_peak, pull);
	QSETF(pk, fld::vr_wp_peak, 688677, F(OFS_RETURN));
	// VR_WP_Lift(pk, g, pl, pnum, pull, hands);
	qc::VR_WP_Lift(pk, g_, pl, pnum, pull, hands);
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:284
void VR_WP_Pulls (int pk, int g_)
{
	QCPP_ENTERF(20502, 2);
	float pnum, held, pm, po, hands, pull, t0;
	int t1 = I(77509); // (read before written on a path: the VM's slot)
	int pl;
	// entity pl = nextent(world);
	pl = QBUILTINI(qb::nextent, G->world);
	// float pnum = 1;
	pnum = 1.0f;
	// float held = FALSE;
	held = 0.0f;
	// while(pl && pnum <= 16 && (pl.classname == "player" || find(pl, classname, "player")))
	for (;;)
	{
		QCPP_LOOP(3);
		t0 = QF(pl) && (pnum <= 16.0f);
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(pl)->classname, QSTR(53483, "player")));
			if (!t1)
			{
				QBUILTIN(qb::find, pl, fld::classname, QSTR(53483, "player"));
			}
			t1 = QI(QF(t1) || F(OFS_RETURN));
		}
		if (!(t0 && QF(t1))) break;
		// if(pl.classname == "player")
		if (QCPP_SEQ(E(pl)->classname, QSTR(53483, "player")))
		{
			// float pm = VR_WP_HandPull(g, pl, pnum, cVR_MainHand);
			pm = qc::VR_WP_HandPull(g_, pl, pnum, G->TRUE_);
			// float po = VR_WP_HandPull(g, pl, pnum, cVR_OffHand);
			po = qc::VR_WP_HandPull(g_, pl, pnum, G->cVR_OffHand);
			// if(pm >= 0 || po >= 0)
			t1 = QI(po >= 0.0f);
			if ((pm >= 0.0f) || QF(t1))
			{
				// held = TRUE;
				held = G->TRUE_;
				// float hands = (pm >= 0) + (po >= 0);
				t1 = QI(po >= 0.0f);
				hands = (pm >= 0.0f) + QF(t1);
				// float pull = max(0, pm) + max(0, po);
				t0 = qbi::max_(0.0f, pm);
				pull = t0 + qbi::max_(0.0f, po);
				// if(hands == 2)
				if (hands == 2.0f)
				{
					// pull = pull * max(1, cvar_hget(cvarh_vr_worn_backpack_two_hand_mult));
					pull = pull * qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_two_hand_mult));
				}
				// VR_WP_Pull(pk, g, pl, pnum, pull, hands);
				qc::VR_WP_Pull(pk, g_, pl, pnum, pull, hands);
			}
			// pl = nextent(pl);
		}
		pl = QBUILTINI(qb::nextent, pl);
		// pnum = pnum + 1;
		pnum = pnum + 1.0f;
	}
	// }
	// if(!held)
	if (!QI(held))
	{
		// pk.vr_wp_hold_at = 0; // (let go of: the next hold settles again)
		QSETF(pk, fld::vr_wp_hold_at, 688757, 0.0f);
		// pk.vr_wp_over_at = 0;
		QSETF(pk, fld::vr_wp_over_at, 688759, 0.0f);
		// pk.vr_wp_lifted = 0;
		QSETF(pk, fld::vr_wp_lifted, 688761, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:322
void VR_WP_Tug (int pk, int g_)
{
	QCPP_ENTERF(20503, 2);
	float pnum, held, sm, so, hands, force, ternary, t0;
	int t1 = I(77510); // (read before written on a path: the VM's slot)
	int pl;
	glm::vec3 v0;
	// entity pl = nextent(world);
	pl = QBUILTINI(qb::nextent, G->world);
	// float pnum = 1;
	pnum = 1.0f;
	// float held = FALSE;
	held = 0.0f;
	// while(pl && pnum <= 16 && (pl.classname == "player" || find(pl, classname, "player")))
	for (;;)
	{
		QCPP_LOOP(3);
		t0 = QF(pl) && (pnum <= 16.0f);
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(pl)->classname, QSTR(53483, "player")));
			if (!t1)
			{
				QBUILTIN(qb::find, pl, fld::classname, QSTR(53483, "player"));
			}
			t1 = QI(QF(t1) || F(OFS_RETURN));
		}
		if (!(t0 && QF(t1))) break;
		// if(pl.classname == "player")
		if (QCPP_SEQ(E(pl)->classname, QSTR(53483, "player")))
		{
			// float sm = ragdollbone(g, [5, pnum, cVR_MainHand], QVR_WORNPACK);
			v0.x = 5.0f;
			v0.y = pnum;
			v0.z = G->TRUE_;
			sm = QBUILTINF(qb::ragdollbone, g_, v0, G->QVR_WORNPACK_);
			// float so = ragdollbone(g, [5, pnum, cVR_OffHand], QVR_WORNPACK);
			v0.x = 5.0f;
			v0.y = pnum;
			v0.z = G->cVR_OffHand;
			so = QBUILTINF(qb::ragdollbone, g_, v0, G->QVR_WORNPACK_);
			// if(sm >= 0 || so >= 0)
			t1 = QI(so >= 0.0f);
			if ((sm >= 0.0f) || QF(t1))
			{
				// held = TRUE;
				held = G->TRUE_;
				// float hands = (sm >= 0) + (so >= 0);
				t1 = QI(so >= 0.0f);
				hands = (sm >= 0.0f) + QF(t1);
				// float force = (max(0, sm) + max(0, so)) * max(0, cvar_hget(cvarh_vr_worn_backpack_lift_stiffness));
				t0 = qbi::max_(0.0f, sm);
				t0 = t0 + qbi::max_(0.0f, so);
				force = t0 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_lift_stiffness));
				// force = force * (hands == 2 ? max(1, cvar_hget(cvarh_vr_worn_backpack_two_hand_mult)) : 1);
				if (hands == 2.0f)
				{
					t0 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_two_hand_mult));
					ternary = t0;
				}
				else
				{
					ternary = 1.0f;
				}
				force = force * ternary;
				// pk.vr_wp_peak = max(pk.vr_wp_peak, force);
				F(OFS_RETURN) = qbi::max_(E(pk)->vr_wp_peak, force);
				QSETF(pk, fld::vr_wp_peak, 688838, F(OFS_RETURN));
				// if(cvar_hget(cvarh_vr_worn_backpack_debug) >= 2)
				t0 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug) >= 2.0f;
				if (QI(t0))
				{
					// VR_WP_Log(sprintf("tug: %.0f N (%g hands; main %.1f, off %.1f units)", force, hands, sm, so));
					qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72204, "tug: %.0f N (%g hands; main %.1f, off %.1f units)"), force, hands, sm, so)));
				}
				// if(VR_WP_Lift(pk, g, pl, pnum, force, hands))
				t0 = qc::VR_WP_Lift(pk, g_, pl, pnum, force, hands) != 0.0f;
				if (QI(t0))
				{
					// return;
					QCPP_LEAVE(); return;
				}
				// pl = nextent(pl);
			}
		}
		pl = QBUILTINI(qb::nextent, pl);
		// pnum = pnum + 1;
		pnum = pnum + 1.0f;
	}
	// }
	// if(!held)
	if (!QI(held))
	{
		// pk.vr_wp_over_at = 0;
		QSETF(pk, fld::vr_wp_over_at, 688868, 0.0f);
		// pk.vr_wp_lifted = 0;
		QSETF(pk, fld::vr_wp_lifted, 688870, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:362
void VR_WP_Dead (int pk)
{
	QCPP_ENTERF(20504, 3);
	glm::vec3 mn, mx;
	// if(pk.vr_wp_state != VR_WP_WORN)
	if (E(pk)->vr_wp_state != G->TRUE_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// pk.vr_wp_state = VR_WP_DEAD;
	QSETF(pk, fld::vr_wp_state, 688877, G->VR_ATT_DAGGER_);
	// vector mn = pk.mins;
	mn = E(pk)->mins;
	// vector mx = pk.maxs;
	mx = E(pk)->maxs;
	// Backpack_Setup(pk, VR_WP_Scale(pk));
	F(OFS_RETURN) = qc::VR_WP_Scale(pk);
	qc::Backpack_Setup(pk, F(OFS_RETURN));
	// setsize(pk, mn, mx);
	QBUILTIN(qb::setsize, pk, mn, mx);
	// pk.model_offset = '0 0 0'; // (drawn where it sits on the back: not a lying item's offset)
	QSETV3(pk, fld::model_offset, 688890, glm::vec3(0.0f, 0.0f, 0.0f));
	// pk.movetype = MOVETYPE_NONE; // (placed on its back each frame, not falling: VR_WP_Think)
	QSETF(pk, fld::movetype, 688892, 0.0f);
	// pk.vr_rigid = 0;
	QSETF(pk, fld::vr_rigid, 688894, 0.0f);
	// pk.velocity = '0 0 0';
	QSETV3(pk, fld::velocity, 688896, glm::vec3(0.0f, 0.0f, 0.0f));
	// pk.think = VR_WP_Think;
	QSETI(pk, fld::think, 688898, G->VR_WP_Think);
	// pk.nextthink = time;
	QSETF(pk, fld::nextthink, 688900, G->time);
	// pk.nextthink2 = 0; // (no fading while it is worn)
	QSETF(pk, fld::nextthink2, 688902, 0.0f);
	// VR_WP_Log(sprintf("its wearer dead: takeable (shells %g nails %g)", pk.ammo_shells, pk.ammo_nails));
	qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72205, "its wearer dead: takeable (shells %g nails %g)"), E(pk)->ammo_shells, E(pk)->ammo_nails)));
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:388
void VR_AG_RemoveWith (int e)
{
	QCPP_ENTERF(20505, 2);
	float t1 = F(87644); // (read before written on a path: the VM's slot)
	float i;
	int t0 = I(87640); // (read before written on a path: the VM's slot)
	int pk, w, ternary, t;
	// entity pk = e.vr_wp_pack;
	pk = E(e)->vr_wp_pack;
	// if(pk && pk.vr_wp_wearer == e && pk.vr_wp_state != VR_WP_OFF)
	if (pk)
	{
		t0 = QI(E(pk)->vr_wp_wearer == e);
	}
	t0 = QI(QF(pk) && QF(t0));
	if (t0)
	{
		t1 = E(pk)->vr_wp_state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) && t1)
	{
		// VR_WP_Log(sprintf("%s removed: its pack with it", e.classname));
		qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72206, "%s removed: its pack with it"), QF(E(e)->classname))));
		// remove(pk);
		QBUILTIN(qb::remove, pk);
		// vr_ag_removed_with++;
		G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
	}
	// e.vr_wp_pack = world;
	QSETI(e, fld::vr_wp_pack, 688929, G->world);
	// e.vr_wp_worn = 0;
	QSETF(e, fld::vr_wp_worn, 688931, 0.0f);
	// for(float i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < 2.0f)) break;
		// entity w = i == 0 ? e.vr_ag_prop : e.vr_ag_prop2;
		t0 = QI(i == 0.0f);
		if (t0)
		{
			ternary = E(e)->vr_ag_prop;
		}
		else
		{
			ternary = E(e)->vr_ag_prop2;
		}
		w = ternary;
		// if(w && w.owner == e && w.classname == "vr_ag_weapon")
		if (w)
		{
			t0 = QI(E(w)->owner == e);
		}
		t0 = QI(QF(w) && QF(t0));
		if (t0)
		{
			t1 = QCPP_SEQ(E(w)->classname, QSTR(54163, "vr_ag_weapon"));
		}
		if (QF(t0) && t1)
		{
			// if(w.weapon == WID_CHAINSAW)
			if (E(w)->weapon == 14.0f)
			{
				// sound(w, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM); // (its engine's loop)
				qc::sound(w, G->TRUE_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
			}
			// w.weaponinst = world;
			QSETI(w, fld::weaponinst, 688960, G->world);
			// remove(w);
			QBUILTIN(qb::remove, w);
			// vr_ag_removed_with++;
			G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// e.vr_ag_prop = e.vr_ag_prop2 = world;
	QSETI(e, fld::vr_ag_prop2, 688967, G->world);
	QSETI(e, fld::vr_ag_prop, 688969, G->world);
	// for(entity t = find(world, classname, "vr_fueltank_worn"); t; t = find(t, classname, "vr_fueltank_worn"))
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55117, "vr_fueltank_worn"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(t.owner == e)
		if (E(t)->owner == e)
		{
			// VR_FuelTank_Hush(t);
			qc::VR_FuelTank_Hush(t);
			// t.vr_fuellink = world;
			QSETI(t, fld::vr_fuellink, 688982, G->world);
			// t.classname = "vr_fueltank_gone"; // (find goes on past it)
			QSETI(t, fld::classname, 688984, QSTR(72207, "vr_fueltank_gone"));
			// remove(t);
			QBUILTIN(qb::remove, t);
			// vr_ag_removed_with++;
			G->vr_ag_removed_with = G->vr_ag_removed_with + 1.0f;
		}
		// }
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(55117, "vr_fueltank_worn"));
	}
	// if(e.vr_ag_poser && e.vr_ag_poser.owner == e)
	t0 = E(e)->vr_ag_poser;
	if (t0)
	{
		t1 = E(E(e)->vr_ag_poser)->owner == e;
	}
	if (QF(t0) && t1)
	{
		// remove(e.vr_ag_poser);
		QBUILTIN(qb::remove, QF(E(e)->vr_ag_poser));
		// e.vr_ag_poser = world;
		QSETI(e, fld::vr_ag_poser, 689004, G->world);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:434
void VR_WP_Think ()
{
	QCPP_ENTERF(20506, 5);
	float lodNear, t0, t1;
	int pk, g_;
	glm::vec3 v0, v1;
	// entity pk = self;
	pk = G->self;
	// entity g = pk.vr_wp_wearer;
	g_ = E(pk)->vr_wp_wearer;
	// if(pk.vr_wp_state == VR_WP_OFF)
	if (E(pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_AG_Freed(g) && g.vr_wp_pack == pk)
	t0 = qc::VR_AG_Freed(g_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(g_)->vr_wp_pack == pk;
	}
	if (t0 && t1)
	{
		// VR_WP_Log("its wearer removed: the pack with it"); // (removed outright, not dying: never a pack left behind)
		qc::VR_WP_Log(QSTR(72208, "its wearer removed: the pack with it"));
		// remove(pk);
		QBUILTIN(qb::remove, pk);
		// return;
		QCPP_LEAVE(); return;
	}
	// pk.nextthink = time;
	QSETF(pk, fld::nextthink, 689027, G->time);
	// if(pk.vr_wp_baked)
	if (E(pk)->vr_wp_baked != 0.0f)
	{
		// if(!g || g.vr_wp_pack != pk || g.health <= 0)
		t0 = QCPP_ENOT(g_);
		if (!QI(t0))
		{
			t1 = E(g_)->vr_wp_pack != pk;
		}
		t0 = (t0 || t1) || E(g_)->health <= 0.0f;
		if (QI(t0))
		{
			// if(g && g.vr_wp_pack == pk)
			if (g_)
			{
				t0 = E(g_)->vr_wp_pack == pk;
			}
			if (QF(g_) && t0)
			{
				// ragdollbone(g, '1 0 0', QVR_WORNPACK);
				QBUILTIN(qb::ragdollbone, g_, glm::vec3(1.0f, 0.0f, 0.0f), G->QVR_WORNPACK_);
				// g.vr_wp_worn = 0;
				QSETF(g_, fld::vr_wp_worn, 689051, 0.0f);
				// g.vr_wp_pack = world;
				QSETI(g_, fld::vr_wp_pack, 689053, G->world);
			}
			// remove(pk);
			QBUILTIN(qb::remove, pk);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(g.model == "" || g.MG_deferred)
		if (QCPP_SEQ(E(g_)->model, QSTR(53425, "")) || E(g_)->MG_deferred)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(isragdoll(g))
		t0 = QBUILTINF(qb::isragdoll, g_) != 0.0f;
		if (QI(t0))
		{
			// VR_WP_Pulls(pk, g);
			qc::VR_WP_Pulls(pk, g_);
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_WP_Tug(pk, g);
		qc::VR_WP_Tug(pk, g_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!g || g.vr_wp_pack != pk)
	if (QCPP_ENOT(g_) || E(g_)->vr_wp_pack != pk)
	{
		// VR_WP_Rip(pk, "its wearer gone", pk.velocity); // (removed, faded)
		qc::VR_WP_Rip(pk, QSTR(72209, "its wearer gone"), E(pk)->velocity);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(g.health <= 0 && pk.vr_wp_state == VR_WP_WORN)
	if (E(g_)->health <= 0.0f && E(pk)->vr_wp_state == G->TRUE_)
	{
		// VR_WP_Dead(pk); // (its loot counted as it drops it: VR_WP_DeathLoot)
		qc::VR_WP_Dead(pk);
	}
	// if(g.model == "" || g.MG_deferred)
	t1 = E(g_)->MG_deferred;
	if (QCPP_SEQ(E(g_)->model, QSTR(53425, "")) || t1)
	{
		// setmodel(pk, ""); // (unseen with it)
		QBUILTIN(qb::setmodel, pk, QSTR(53425, ""));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(pk.model == "")
	if (QCPP_SEQ(E(pk)->model, QSTR(53425, "")))
	{
		// setmodel(pk, "progs/backpack.mdl");
		QBUILTIN(qb::setmodel, pk, QSTR(54033, "progs/backpack.mdl"));
	}
	// float lodNear = cvar_hget(cvarh_vr_worn_backpack_lod_near);
	lodNear = qbi::cvar_hget(G->cvarh_vr_worn_backpack_lod_near);
	// if(lodNear > 0 && pk.vr_wp_state == VR_WP_WORN && g.health > 0 && !isragdoll(g) && unseenfar(g, lodNear, pk))
	t0 = lodNear > 0.0f;
	if (QI(t0))
	{
		t1 = E(pk)->vr_wp_state == G->TRUE_;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !QBUILTINF(qb::isragdoll, g_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		QBUILTIN(qb::unseenfar, g_, lodNear, pk);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_WP_Size(pk);
	qc::VR_WP_Size(pk);
	// if(!VR_WP_Place(pk, g))
	t0 = qc::VR_WP_Place(pk, g_);
	if (!QI(t0))
	{
		// VR_WP_Rip(pk, "gibbed", g.velocity + [crandom() * 150, crandom() * 150, 250]);
		v0 = E(g_)->velocity;
		t0 = qc::crandom() * 150.0f;
		t1 = qc::crandom() * 150.0f;
		v1.x = t0;
		v1.y = t1;
		v1.z = 250.0f;
		qc::VR_WP_Rip(pk, QSTR(57819, "gibbed"), v0 + v1);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(isragdoll(g))
	t0 = QBUILTINF(qb::isragdoll, g_) != 0.0f;
	if (QI(t0))
	{
		// VR_WP_Pulls(pk, g);
		qc::VR_WP_Pulls(pk, g_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(pk.vr_wp_state == VR_WP_WORN && g.health > 0)
	if (E(pk)->vr_wp_state == G->TRUE_ && E(g_)->health > 0.0f)
	{
		// VR_WP_Tug(pk, g);
		qc::VR_WP_Tug(pk, g_);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:521
float VR_WP_Ranged (float wid)
{
	QCPP_ENTERF(20507, 2);
	float t1 = F(87644); // (read before written on a path: the VM's slot)
	float t0;
	// return wid > 0 && VR_AG_Class(wid) != VR_AG_CLASS_FISTS && VR_AG_Class(wid) != VR_AG_CLASS_MELEE;
	t0 = wid > 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_AG_Class(wid) != 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VR_AG_Class(wid) != 1.0f;
	}
	return QRET(t0 && t1);
}

// vr_wornpack.qc:527
float VR_WP_CarriesRanged (int e)
{
	QCPP_ENTERF(20508, 2);
	float t0, t1;
	// return VR_WP_Ranged(e.vr_ag_wid) || (e.vr_ag_prop2 && VR_WP_Ranged(e.vr_ag_wid2)) || VR_WP_Ranged(e.vr_ag_main_wid);
	t0 = qc::VR_WP_Ranged(E(e)->vr_ag_wid);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = QF(E(e)->vr_ag_prop2);
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::VR_WP_Ranged(E(e)->vr_ag_wid2);
		}
		t1 = t1 && F(OFS_RETURN);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_WP_Ranged(E(e)->vr_ag_main_wid);
	}
	return QRET(t0 || F(OFS_RETURN));
}

// vr_wornpack.qc:534
float VR_WP_Packless (int e)
{
	QCPP_ENTERF(20509, 3);
	float t0, t1;
	// return e.vr_ag && e.vr_ag_kind != VR_AM_ENFORCER && !e.vr_wp_had && !MG3_NoBackpack(e);
	t0 = E(e)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->vr_ag_kind != G->TRUE_;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(e)->vr_wp_had;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !qc::MG3_NoBackpack(e);
	}
	return QRET(t0 && t1);
}

// vr_wornpack.qc:539
void VR_WP_Spawn (int e)
{
	QCPP_ENTERF(20510, 7);
	float t0;
	int zone, pk, t1;
	// if(!e.vr_ag || e.vr_wp_pack || e.vr_dummy_dead)
	t0 = (!E(e)->vr_ag) || QF(E(e)->vr_wp_pack);
	if (t0 || E(e)->vr_dummy_dead)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(e.vr_ag_kind == VR_AM_ENFORCER)
	if (E(e)->vr_ag_kind == G->TRUE_)
	{
		// entity zone = spawn();
		zone = QBUILTINI(qb::spawn);
		// zone.classname = "vr_wornpack";
		QSETI(zone, fld::classname, 689233, QSTR(58772, "vr_wornpack"));
		// zone.netname = "backpack";
		QSETI(zone, fld::netname, 689235, QSTR(60523, "backpack"));
		// zone.solid = SOLID_NOT;
		QSETF(zone, fld::solid, 689237, 0.0f);
		// zone.movetype = MOVETYPE_NONE;
		QSETF(zone, fld::movetype, 689239, 0.0f);
		// zone.vr_wp_baked = 1;
		QSETF(zone, fld::vr_wp_baked, 689241, 1.0f);
		// zone.vr_wp_wearer = e;
		QSETI(zone, fld::vr_wp_wearer, 689243, e);
		// zone.vr_wp_state = VR_WP_WORN;
		QSETF(zone, fld::vr_wp_state, 689245, G->TRUE_);
		// zone.think = VR_WP_Think;
		QSETI(zone, fld::think, 689247, G->VR_WP_Think);
		// zone.nextthink = time;
		QSETF(zone, fld::nextthink, 689249, G->time);
		// e.vr_wp_pack = zone;
		QSETI(e, fld::vr_wp_pack, 689251, zone);
		// e.vr_wp_worn = 1; // (the engine's hold, lift and ragdoll box on its model's pack; not .vr_wp_had: its loot its own)
		QSETF(e, fld::vr_wp_worn, 689253, 1.0f);
		// setorigin(zone, e.origin);
		QBUILTIN(qb::setorigin, zone, E(e)->origin);
		// VR_WP_Log(sprintf("%s has a lift zone on its model's pack", e.classname));
		qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72210, "%s has a lift zone on its model's pack"), QF(E(e)->classname))));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(MG3_NoBackpack(e) || !VR_WP_CarriesRanged(e))
	t0 = qc::MG3_NoBackpack(e);
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		t1 = QI(!qc::VR_WP_CarriesRanged(e));
	}
	if (t0 || QF(t1))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/backpack.mdl");
	QBUILTIN(qb::precache_model, QSTR(54033, "progs/backpack.mdl"));
	// precache_sound(VR_WP_RIP_SOUND);
	QBUILTIN(qb::precache_sound, G->VR_WP_RIP_SOUND_);
	// entity pk = spawn();
	pk = QBUILTINI(qb::spawn);
	// pk.classname = "vr_wornpack";
	QSETI(pk, fld::classname, 689281, QSTR(58772, "vr_wornpack"));
	// pk.netname = "backpack";
	QSETI(pk, fld::netname, 689283, QSTR(60523, "backpack"));
	// setmodel(pk, "progs/backpack.mdl");
	QBUILTIN(qb::setmodel, pk, QSTR(54033, "progs/backpack.mdl"));
	// pk.vr_ag_kind = e.vr_ag_kind;
	QSETF(pk, fld::vr_ag_kind, 689289, E(e)->vr_ag_kind);
	// VR_WP_Size(pk);
	qc::VR_WP_Size(pk);
	// pk.solid = SOLID_NOT; // (no hand takes it from the living, no force grab finds it)
	QSETF(pk, fld::solid, 689293, 0.0f);
	// pk.movetype = MOVETYPE_NONE;
	QSETF(pk, fld::movetype, 689295, 0.0f);
	// pk.vr_wp_wearer = e;
	QSETI(pk, fld::vr_wp_wearer, 689297, e);
	// pk.vr_wp_state = VR_WP_WORN;
	QSETF(pk, fld::vr_wp_state, 689299, G->TRUE_);
	// pk.think = VR_WP_Think;
	QSETI(pk, fld::think, 689301, G->VR_WP_Think);
	// pk.nextthink = time;
	QSETF(pk, fld::nextthink, 689303, G->time);
	// e.vr_wp_pack = pk;
	QSETI(e, fld::vr_wp_pack, 689305, pk);
	// e.vr_wp_worn = 1;
	QSETF(e, fld::vr_wp_worn, 689307, 1.0f);
	// e.vr_wp_had = 1;
	QSETF(e, fld::vr_wp_had, 689309, 1.0f);
	// setorigin(pk, e.origin);
	QBUILTIN(qb::setorigin, pk, E(e)->origin);
	// VR_WP_Log(sprintf("%s wears a pack", e.classname));
	qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72211, "%s wears a pack"), QF(E(e)->classname))));
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:590
void VR_WP_Refit (int e)
{
	QCPP_ENTERF(20511, 2);
	int t1 = I(87644); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.vr_wp_pack && !e.vr_wp_pack.vr_wp_baked && !VR_WP_CarriesRanged(e))
	t0 = E(e)->vr_wp_pack;
	if (t0)
	{
		t1 = QI(!E(E(e)->vr_wp_pack)->vr_wp_baked);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(!qc::VR_WP_CarriesRanged(e));
	}
	if (QF(t0) && QF(t1))
	{
		// remove(e.vr_wp_pack);
		QBUILTIN(qb::remove, QF(E(e)->vr_wp_pack));
		// e.vr_wp_pack = world;
		QSETI(e, fld::vr_wp_pack, 689334, G->world);
		// e.vr_wp_worn = 0;
		QSETF(e, fld::vr_wp_worn, 689336, 0.0f);
		// e.vr_wp_had = 0;
		QSETF(e, fld::vr_wp_had, 689338, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_WP_Spawn(e);
	qc::VR_WP_Spawn(e);
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:609
void VR_WP_Hit (int targ, int inflictor, int attacker, float take)
{
	QCPP_ENTERF(20512, 6);
	float share, d, ternary, pool, torn, chance, t0, t1;
	int pk, kind, ternary_77523;
	glm::vec3 from, ternary_77514, dir, ternary_77520;
	// entity pk = targ.vr_wp_pack;
	pk = E(targ)->vr_wp_pack;
	// vr_wp_hit_counted = 0;
	G->vr_wp_hit_counted = 0.0f;
	// if(!pk || pk.vr_wp_baked || pk.vr_wp_state != VR_WP_WORN || pk.vr_wp_wearer != targ || inflictor == world || take <= 0)
	t1 = E(pk)->vr_wp_baked;
	t0 = QCPP_ENOT(pk) || t1;
	if (!QI(t0))
	{
		t1 = E(pk)->vr_wp_state != G->TRUE_;
	}
	t0 = (t0 || t1) || E(pk)->vr_wp_wearer != targ;
	t0 = t0 || (inflictor == G->world);
	t1 = take <= 0.0f;
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(inflictor.classname == "vr_adpoison" || inflictor.vr_adgun_poison > 0)
	t0 = QCPP_SEQ(E(inflictor)->classname, QSTR(70635, "vr_adpoison"));
	if (!QI(t0))
	{
		t1 = E(inflictor)->vr_adgun_poison > 0.0f;
	}
	if (t0 || t1)
	{
		// return; // (poison: the pack doesn't mind)
		QCPP_LEAVE(); return;
	}
	// float share = 1;
	share = 1.0f;
	// string kind = "hit";
	kind = QSTR(53771, "hit");
	// float d = 0;
	d = 0.0f;
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// share = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_pool_blast)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool_blast);
		share = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
		// kind = "blast";
		kind = QSTR(63823, "blast");
		// else if(inflictor.classname == "vr_burn" || inflictor.classname == "vr_adflame")
	}
	else
	{
		t0 = QCPP_SEQ(E(inflictor)->classname, QSTR(55234, "vr_burn"));
		if (!QI(t0))
		{
			t1 = QCPP_SEQ(E(inflictor)->classname, QSTR(70654, "vr_adflame"));
		}
		if (t0 || t1)
		{
			// share = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_pool_fire)));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool_fire);
			share = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
			// kind = "fire";
			kind = QSTR(55238, "fire");
			// else
			// VR_HitReact_Where(targ, inflictor, attacker);
		}
		else
		{
			qc::VR_HitReact_Where(targ, inflictor, attacker);
			// if(vr_hr_at == (targ.absmin + targ.absmax) * 0.5)
			if (qveq(G->vr_hr_at, (E(targ)->absmin + E(targ)->absmax) * 0.5f))
			{
				// return; // (where it struck isn't known)
				QCPP_LEAVE(); return;
			}
			// d = ragdollbone(targ, vr_hr_at, QVR_WORNPACK_AT);
			d = QBUILTINF(qb::ragdollbone, targ, G->vr_hr_at, G->QVR_WORNPACK_AT_);
			// if(d < 0 || d > (hit_kind == QVR_HITKIND_SHOT ? VR_WP_SHOT_REACH : VR_WP_HIT_REACH))
			t0 = d < 0.0f;
			if (!QI(t0))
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
				QCPP_LEAVE(); return;
			}
			// if(share <= 0)
		}
	}
	if (share <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_wp_hit_counted = take * share;
	G->vr_wp_hit_counted = take * share;
	// pk.vr_wp_dmg = pk.vr_wp_dmg + vr_wp_hit_counted;
	QSETF(pk, fld::vr_wp_dmg, 689438, E(pk)->vr_wp_dmg + G->vr_wp_hit_counted);
	// float pool = max(0, cvar_hget(cvarh_vr_worn_backpack_pool));
	pool = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool));
	// pool));
	qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72212, "%s on its pack (%.1f units off): %.1f damage counted, %.1f o..."), kind, d, G->vr_wp_hit_counted, E(pk)->vr_wp_dmg, pool)));
	// if((attacker.flags & FL_CLIENT) && targ.enemy == world && targ.health > 0 && (targ.th_run || VR_Stealth_AD(targ)))
	t0 = (float)((int)E(attacker)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(targ)->enemy == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(targ)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = QF(E(targ)->th_run);
		if (!QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Stealth_AD(targ);
		}
		t1 = t1 || F(OFS_RETURN);
	}
	if (t0 && t1)
	{
		// VR_Stealth_Spot(targ, attacker);
		qc::VR_Stealth_Spot(targ, attacker);
	}
	// float torn = FALSE;
	torn = 0.0f;
	// if(pool > 0)
	if (pool > 0.0f)
	{
		// torn = pk.vr_wp_dmg >= pool;
		torn = E(pk)->vr_wp_dmg >= pool;
	}
	// if(!torn)
	if (!QI(torn))
	{
		// if(kind == "hit")
		if (QCPP_SEQ(kind, QSTR(53771, "hit")))
		{
			// float chance = min(1, max(0, cvar_hget(cvarh_vr_worn_backpack_hit_roll)) * take / max(1, cvar_hget(cvarh_vr_worn_backpack_hit_ref)));
			t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_roll)) * take;
			t0 = t0 / qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_ref));
			chance = qbi::min_(1.0f, t0);
			// if(chance > 0)
			if (chance > 0.0f)
			{
				// torn = random() < chance;
				torn = qbi::random() < chance;
			}
			// if(!torn)
		}
	}
	if (!QI(torn))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector from = kind == "hit" ? vr_hr_at : limbpiece(targ, 0, 22);
	if (QCPP_SEQ(kind, QSTR(53771, "hit")))
	{
		ternary_77514 = G->vr_hr_at;
	}
	else
	{
		ternary_77514 = QBUILTINV(qb::limbpiece, targ, 0.0f, 22.0f);
	}
	from = ternary_77514;
	// vector dir = normalize(from - (inflictor.origin == from ? attacker.origin : inflictor.origin));
	if (qveq(E(inflictor)->origin, from))
	{
		ternary_77520 = E(attacker)->origin;
	}
	else
	{
		ternary_77520 = E(inflictor)->origin;
	}
	dir = qbi::normalize(from - ternary_77520);
	// VR_WP_Rip(pk, kind == "hit" ? "hit" : kind, targ.velocity + dir * 180 + '0 0 120');
	if (QCPP_SEQ(kind, QSTR(53771, "hit")))
	{
		ternary_77523 = QSTR(53771, "hit");
	}
	else
	{
		ternary_77523 = kind;
	}
	qc::VR_WP_Rip(pk, ternary_77523, (E(targ)->velocity + (dir * 180.0f)) + glm::vec3(0.0f, 0.0f, 120.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:685
void VR_WP_Impact (int m, glm::vec3, float xSpeed)
{
	QCPP_ENTERF(20513, 5);
	float t1;
	int pk;
	bool t0;
	// entity pk = m.vr_wp_pack;
	pk = E(m)->vr_wp_pack;
	// if(!pk || pk.vr_wp_baked || pk.vr_wp_state == VR_WP_OFF || xSpeed < max(0.5, cvar_hget(cvarh_vr_worn_backpack_impact)) || !isragdoll(m))
	t1 = E(pk)->vr_wp_baked;
	t0 = QCPP_ENOT(pk) || t1;
	if (!t0)
	{
		t1 = E(pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = xSpeed < qbi::max_(0.5f, qbi::cvar_hget(G->cvarh_vr_worn_backpack_impact));
	}
	if ((t0 || t1) || !QBUILTINF(qb::isragdoll, m))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_WP_Log(sprintf("a landing at %.1f m/s", xSpeed));
	qc::VR_WP_Log(QI(QBUILTINF(qb::sprintf, QSTR(72213, "a landing at %.1f m/s"), xSpeed)));
	// VR_WP_Rip(pk, "landing", m.velocity * 0.5 + '0 0 160');
	qc::VR_WP_Rip(pk, QSTR(72214, "landing"), (E(m)->velocity * 0.5f) + glm::vec3(0.0f, 0.0f, 160.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:696
void VR_WP_Taken (int e)
{
	QCPP_ENTERF(20514, 3);
	float t1 = F(87644); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.classname != "vr_wornpack" || e.vr_wp_state == VR_WP_OFF)
	t0 = QI(QCPP_SNE(E(e)->classname, QSTR(58772, "vr_wornpack")));
	if (!t0)
	{
		t1 = E(e)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_WP_Off(e, "taken");
	qc::VR_WP_Off(e, QSTR(57365, "taken"));
	// e.think = backpack_think;
	QSETI(e, fld::think, 689587, G->backpack_think);
	// e.nextthink = time + 0.02;
	QSETF(e, fld::nextthink, 689590, G->time + 0.0199999996f);
	// e.nextthink2 = time + 120;
	QSETF(e, fld::nextthink2, 689593, G->time + 120.0f);
	// e.movetype = MOVETYPE_TOSS;
	QSETF(e, fld::movetype, 689595, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// e.vr_rigid = 1;
	QSETF(e, fld::vr_rigid, 689597, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_wornpack.qc:710
float VR_WP_HandOnPack (int m, int pl, float hand)
{
	QCPP_ENTERF(20515, 3);
	float d;
	int pk;
	// entity pk = m.vr_wp_pack;
	pk = E(m)->vr_wp_pack;
	// if(!pk || pk.vr_wp_state != VR_WP_DEAD)
	if (QCPP_ENOT(pk) || E(pk)->vr_wp_state != G->VR_ATT_DAGGER_)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float d = ragdollbone(m, VRGetEntHandPos(pl, hand), QVR_WORNPACK_AT);
	d = QBUILTINF(qb::ragdollbone, m, (E(pl)->handpos * float(hand != G->cVR_OffHand)) + (E(pl)->offhandpos * float(hand == G->cVR_OffHand)), G->QVR_WORNPACK_AT_);
	// return d >= 0 && d <= VR_WP_HAND_REACH;
	return QRET((d >= 0.0f) && (d <= G->VR_AGP_SAW_REACH_R_));
}

// vr_wornpack.qc:723
float VR_WP_DeathLoot ()
{
	QCPP_ENTERF(20516, 2);
	float t0;
	int pk;
	// if(!self.vr_wp_had)
	t0 = E(G->self)->vr_wp_had;
	if (!QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// vr_wp_deathloots = vr_wp_deathloots + 1;
	G->vr_wp_deathloots = G->vr_wp_deathloots + 1.0f;
	// entity pk = self.vr_wp_pack;
	pk = E(G->self)->vr_wp_pack;
	// if(pk && pk.vr_wp_wearer == self && pk.vr_wp_state != VR_WP_OFF)
	if (pk)
	{
		t0 = E(pk)->vr_wp_wearer == G->self;
	}
	if ((QF(pk) && t0) && E(pk)->vr_wp_state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_WP_Stock(pk, self);
		qc::VR_WP_Stock(pk, G->self);
		// VR_WP_Dead(pk);
		qc::VR_WP_Dead(pk);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_WP_Log ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Log (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WP_Scale ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_Scale (I(OFS_PARM0));
}
void VR_WP_Size ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Size (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WP_Place ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_Place (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_WP_Stock ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Stock (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WP_Lose ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Lose (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WP_Free ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Free (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WP_Off ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Off (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WP_Rip ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Rip (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WP_HandPull ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_HandPull (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_WP_Lift ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_Lift (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void VR_WP_Pull ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Pull (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
void VR_WP_Pulls ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Pulls (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WP_Tug ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Tug (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WP_Dead ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Dead (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AG_RemoveWith ()
{
	float *const qg = qcvm->globals;
	qc::VR_AG_RemoveWith (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WP_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Think ();
	QCPP_DONEG();
}
void VR_WP_Ranged ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_Ranged (F(OFS_PARM0));
}
void VR_WP_CarriesRanged ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_CarriesRanged (I(OFS_PARM0));
}
void VR_WP_Packless ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_Packless (I(OFS_PARM0));
}
void VR_WP_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Spawn (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WP_Refit ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Refit (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WP_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Hit (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_WP_Impact ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Impact (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WP_Taken ()
{
	float *const qg = qcvm->globals;
	qc::VR_WP_Taken (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WP_HandOnPack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_HandOnPack (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_WP_DeathLoot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WP_DeathLoot ();
}
} // namespace qct
