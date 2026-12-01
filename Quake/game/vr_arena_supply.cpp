// vr_arena_supply.cpp -- the game code of QuakeC's vr_arena_supply.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_supply.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int ar_sc_at = 39303;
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
constexpr int VR_ARENA_Opt_Scatter = 20736;
constexpr int VR_ARENA_Opt_Shards = 20737;
constexpr int VR_ARENA_DropSeed = 20738;
constexpr int VR_ARENA_DropRand = 20739;
constexpr int VR_ARENA_ShardCount = 20740;
constexpr int VR_ARNAV_Frame = 20741;
constexpr int VR_ARNAV_Ready = 20742;
constexpr int VR_ARENA_ScatterBegin = 20743;
constexpr int VR_ARENA_ScatterCrowded = 20744;
constexpr int VR_ARENA_SupplyRoom = 20745;
constexpr int VR_ARENA_ScatterPlace = 20746;
constexpr int VR_ARENA_ListAdd = 20747;
constexpr int VR_ARENA_SupplyLine = 20748;
constexpr int VR_ARENA_SupplyFrame = 20749;
constexpr int VR_ARENA_SupplyReset = 20750;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_box_of_shells {60955}; // "a box of shells"
constexpr game::StrImm a_medkit {72389}; // "a medkit"
constexpr game::StrImm a_megahealth {72393}; // "a megahealth"
constexpr game::StrImm a_pentagram {72397}; // "a PENTAGRAM"
constexpr game::StrImm a_quad_damage {72395}; // "a QUAD DAMAGE"
constexpr game::StrImm a_ring_of_shadows {72396}; // "a RING OF SHADOWS"
constexpr game::StrImm an_armour_shard {72391}; // "an armour shard"
constexpr game::StrImm arena_supply_places_g_g_high {72385}; // "arena: supply places %g (%g high), lowest floor %g%s\n"
constexpr game::StrImm arena_supply_places_no_floor_under {72384}; // "arena: supply places: no floor under the start %s\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g_armour_shards {72392}; // "%g armour shards"
constexpr game::StrImm g_boxes_of_shells {72394}; // "%g boxes of shells"
constexpr game::StrImm g_medkits {72390}; // "%g medkits"
constexpr game::StrImm green_armour {60513}; // "green armour"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm red_armour {60515}; // "red armour"
constexpr game::StrImm s_nl {70758}; // "%s\n"
constexpr game::StrImm s_s {60272}; // "%s, %s"
constexpr game::StrImm s_s_2 {72398}; // "%s: %s"
constexpr game::StrImm supplies {72400}; // "Supplies"
constexpr game::StrImm supplies_around_the_arena {72399}; // "Supplies around the arena"
constexpr game::StrImm the_cap {72386}; // " (the cap)"
constexpr game::StrImm yellow_armour {60514}; // "yellow armour"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_arena_supply.qc:38
void ArrayGet_ar_sc_at (float __indexg)
{
	QCPP_ENTERF (25051);
	// vector ar_sc_at[AR_SCATTER_MAX]; // this clear's supplies so far (ar_sc_n of them, ar_sc_high up high: vr_arena.qc)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::ar_sc_at);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::ar_sc_at + 3);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::ar_sc_at + 6);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::ar_sc_at + 9);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::ar_sc_at + 12);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::ar_sc_at + 15);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::ar_sc_at + 18);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::ar_sc_at + 21);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::ar_sc_at + 24);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::ar_sc_at + 27);
			return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (g::ar_sc_at + 30);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::ar_sc_at + 33);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 12.0f));
	QCPP_RETURNG (g::ar_sc_at + 33);
	return;
}

// vr_arena_supply.qc:38
void ArraySet_ar_sc_at (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (25052);
	// vector ar_sc_at[AR_SCATTER_MAX]; // this clear's supplies so far (ar_sc_n of them, ar_sc_high up high: vr_arena.qc)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 12.0f))
		{
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ar_sc_at[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->ar_sc_at[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->ar_sc_at[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->ar_sc_at[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->ar_sc_at[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->ar_sc_at[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 10.0f)
			{
				if (indexs___ < 7.0f)
				{
					G->ar_sc_at[6] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 8.0f)
				{
					G->ar_sc_at[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->ar_sc_at[8] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 10.0f)
			{
				G->ar_sc_at[9] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 11.0f)
			{
				G->ar_sc_at[10] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 12.0f)
			{
				G->ar_sc_at[11] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_arena_supply.qc:42
float VR_ARENA_Opt_Scatter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_Scatter);
	float t0;
	// float() VR_ARENA_Opt_Scatter = { return cvar_hget(cvarh_vr_arena_scatter) != 0; }
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_scatter) != 0.0f;
	return t0;
}

// vr_arena_supply.qc:43
float VR_ARENA_Opt_Shards ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_Shards);
	// float() VR_ARENA_Opt_Shards  = { return clamp(floor(cvar_hget(cvarh_vr_arena_shards)), 0, AR_SHARDS_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_shards;
	QCPP_BUILTIN (696715, 1, 241); // cvar_hget
	F (OFS_PARM0) = F (OFS_RETURN);
	QCPP_BUILTIN (696717, 1, 33); // floor
	return qc::clamp (F (OFS_RETURN), 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// vr_arena_supply.qc:50
void VR_ARENA_DropSeed (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropSeed);
	float base, t0;
	// float base = VR_ARENA_Mod(cvar_hget(cvarh_vr_arena_seed), 30000);
	base = qc::VR_ARENA_Mod (qbi::cvar_hget (G->cvarh_vr_arena_seed), 30000.0f);
	// if(cvar_hget(cvarh_vr_arena_seed) <= 0) { base = 1 + floor(29998 * random()); }
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_seed) <= 0.0f;
	if (QI (t0))
	{
		base = 1.0f + qbi::floor (29998.0f * qbi::random ());
	}
	// base = base + 7919 * (xWave + AR_DROP_SALT);
	base = base + (7919.0f * (xWave + G->VR_LEAN_RANGE_));
	// ar_ds1 = 1 + VR_ARENA_Mod(base, 30268);
	G->ar_ds1 = 1.0f + qc::VR_ARENA_Mod (base, 30268.0f);
	// ar_ds2 = 1 + VR_ARENA_Mod(3 * base + 17, 30306);
	G->ar_ds2 = 1.0f + qc::VR_ARENA_Mod ((3.0f * base) + 17.0f, 30306.0f);
	// ar_ds3 = 1 + VR_ARENA_Mod(7 * base + 29, 30322);
	G->ar_ds3 = 1.0f + qc::VR_ARENA_Mod ((7.0f * base) + 29.0f, 30322.0f);
	// }
}

// vr_arena_supply.qc:60
float VR_ARENA_DropRand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropRand);
	float r, t0;
	// ar_ds1 = VR_ARENA_Mod(171 * ar_ds1, 30269);
	G->ar_ds1 = qc::VR_ARENA_Mod (171.0f * G->ar_ds1, 30269.0f);
	// ar_ds2 = VR_ARENA_Mod(172 * ar_ds2, 30307);
	G->ar_ds2 = qc::VR_ARENA_Mod (172.0f * G->ar_ds2, 30307.0f);
	// ar_ds3 = VR_ARENA_Mod(170 * ar_ds3, 30323);
	G->ar_ds3 = qc::VR_ARENA_Mod (170.0f * G->ar_ds3, 30323.0f);
	// float r = ar_ds1 / 30269 + ar_ds2 / 30307 + ar_ds3 / 30323;
	t0 = (G->ar_ds1 / 30269.0f) + (G->ar_ds2 / 30307.0f);
	r = t0 + (G->ar_ds3 / 30323.0f);
	// return r - floor(r);
	t0 = r - qbi::floor (r);
	return t0;
}

// vr_arena_supply.qc:70
float VR_ARENA_ShardCount ()
{
	const FnFrame frame (fnum::VR_ARENA_ShardCount);
	float most, t0;
	// float most = VR_ARENA_Opt_Shards();
	most = qc::VR_ARENA_Opt_Shards ();
	// if(most <= 0) { return 0; }
	if (most <= 0.0f)
	{
		return 0.0f;
	}
	// return min(most, 1 + floor(VR_ARENA_DropRand() * most));
	t0 = 1.0f + qbi::floor (qc::VR_ARENA_DropRand () * most);
	return qbi::min_ (most, t0);
}

// vr_arena_supply.qc:82
void VR_ARNAV_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARNAV_Frame);
	float k, t3;
	int s, p, ternary;
	glm::vec3 from, walked, o, h;
	// if(ar_nav_state == 2) { return; }
	if (G->ar_nav_state == 2.0f)
	{
		return;
	}
	// ar_nav_state = 2;
	G->ar_nav_state = 2.0f;
	// ar_nav_n = 0;
	G->ar_nav_n = 0.0f;
	// ar_nav_hi_n = 0;
	G->ar_nav_hi_n = 0.0f;
	// entity s = find(world, classname, "info_player_start");
	s = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	// if(s) { from = s.origin; }
	if (s)
	{
		from = E (s)->origin;
		// else
		// entity p = VR_PlayerAlive();
	}
	else
	{
		p = qc::VR_PlayerAlive ().ofs ();
		// if(!p) { ar_nav_state = 0; return; }
		if (!p)
		{
			G->ar_nav_state = 0.0f;
			return;
		}
		// from = p.origin;
		from = E (p)->origin;
		// tracebox(from + '0 0 32', VEC_HULL_MIN, VEC_HULL_MAX, from - '0 0 128', TRUE, world); // (a start's origin may sit low: vrarena's is 8 over its pad)
	}
	bi::tracebox (from + glm::vec3 (0.0f, 0.0f, 32.0f),
	              G->VEC_HULL_MIN_,
	              G->VEC_HULL_MAX_,
	              from - glm::vec3 (0.0f, 0.0f, 128.0f),
	              G->TRUE_,
	              G->world);
	// if(trace_startsolid || trace_fraction >= 1)
	if (G->trace_startsolid || (G->trace_fraction >= 1.0f))
	{
		// dprint(sprintf("arena: supply places: no floor under the start %s\n", vtos(from)));
		bi::dprint (bi::sprintf (qstr::arena_supply_places_no_floor_under, bi::vtos (from).bits ()));
		// return;
		return;
	}
	// vector walked = navplace(-1, trace_endpos, AR_NAV_GRID, AR_NAV_MAX);
	walked = bi::navplace (-1.0f, G->trace_endpos, G->VR_MELEE_RIBS_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// ar_nav_n = walked_x;
	G->ar_nav_n = walked.x;
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->ar_nav_n))
			break;
		// vector o = navplace(k);
		o = bi::navplace (k);
		// if(k == 0 || o_z < ar_nav_low) { ar_nav_low = o_z; }
		if ((k == 0.0f) || (o.z < G->ar_nav_low))
		{
			G->ar_nav_low = o.z;
		}
		// }
		k = k + 1.0f;
	}
	// for(k = 0; k < ar_nav_n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->ar_nav_n))
			break;
		// vector h = navplace(k);
		h = bi::navplace (k);
		// if(h_z - ar_nav_low >= AR_NAV_HIGH) { ar_nav_hi_n = ar_nav_hi_n + 1; }
		if ((h.z - G->ar_nav_low) >= G->VR_HANDGUARD_MAIN_)
		{
			G->ar_nav_hi_n = G->ar_nav_hi_n + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// dprint(sprintf("arena: supply places %g (%g high), lowest floor %g%s\n", ar_nav_n, ar_nav_hi_n, ar_nav_low - 24,
	t3 = G->ar_nav_low - 24.0f;
	// ar_nav_n >= AR_NAV_MAX ? " (the cap)" : ""));
	if (G->ar_nav_n >= G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		ternary = qstr::the_cap.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::arena_supply_places_g_g_high, G->ar_nav_n, G->ar_nav_hi_n, t3, ternary));
	// }
}

// vr_arena_supply.qc:121
float VR_ARNAV_Ready ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARNAV_Ready);
	// float() VR_ARNAV_Ready = { return ar_nav_state == 2 && ar_nav_n > 0; }
	return (G->ar_nav_state == 2.0f) && (G->ar_nav_n > 0.0f);
}

// vr_arena_supply.qc:129
void VR_ARENA_ScatterBegin (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ScatterBegin);
	bool t0;
	// VR_ARENA_DropSeed(xWave);
	qc::VR_ARENA_DropSeed (xWave);
	// ar_sc_n = 0;
	G->ar_sc_n = 0.0f;
	// ar_sc_high = 0;
	G->ar_sc_high = 0.0f;
	// if(VR_ARENA_Opt_Scatter()) { VR_ARNAV_Frame(); }
	t0 = qc::VR_ARENA_Opt_Scatter () != 0.0f;
	if (t0)
	{
		qc::VR_ARNAV_Frame ();
	}
	// }
}

// vr_arena_supply.qc:137
float VR_ARENA_ScatterCrowded (glm::vec3 f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ScatterCrowded);
	float k;
	// for(k = 0; k < ar_sc_n; k++) { if(vlen(ar_sc_at[k] - f) < AR_SCATTER_GAP) { return TRUE; } }
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->ar_sc_n))
			break;
		F (OFS_RETURN) = qbi::vlen ((qc::ArrayGet_ar_sc_at ((k * 3.0f) / 3.0f), QV (OFS_RETURN)) - f);
		if (F (OFS_RETURN) < G->ad_SPEED_ROCSTEERDIS)
		{
			return G->TRUE_;
		}
		k = k + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_arena_supply.qc:146
float VR_ARENA_SupplyRoom (glm::vec3 f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SupplyRoom);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 o;
	// vector o = f + '0 0 24';
	o = f + glm::vec3 (0.0f, 0.0f, 24.0f);
	// if(pointcontents(o) != CONTENT_EMPTY || pointcontents(f + '0 0 2') != CONTENT_EMPTY) { return FALSE; }
	t0 = bi::pointcontents (o) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
	if (!QI (t0))
	{
		t1 = bi::pointcontents (f + glm::vec3 (0.0f, 0.0f, 2.0f)) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	// tracebox(o, VEC_HULL_MIN, VEC_HULL_MAX, o, TRUE, world);
	bi::tracebox (o, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, o, G->TRUE_, G->world);
	// if(trace_startsolid) { return FALSE; }
	if (G->trace_startsolid != 0.0f)
	{
		return 0.0f;
	}
	// traceline(f + '0 0 2', f - '0 0 8', TRUE, world);
	bi::traceline (f + glm::vec3 (0.0f, 0.0f, 2.0f), f - glm::vec3 (0.0f, 0.0f, 8.0f), G->TRUE_, G->world);
	// if(trace_fraction >= 1) { return FALSE; }
	if (G->trace_fraction >= 1.0f)
	{
		return 0.0f;
	}
	// return VR_ARENA_BoxBlocker(f + '-24 -24 0', f + '24 24 64', world) == world;
	I (OFS_RETURN) = qc::VR_ARENA_BoxBlocker (f + glm::vec3 (-24.0f, -24.0f, 0.0f), f + glm::vec3 (24.0f, 24.0f, 64.0f), G->world)
	                     .ofs ();
	return I (OFS_RETURN) == G->world.ofs ();
}

// vr_arena_supply.qc:159
glm::vec3 VR_ARENA_ScatterPlace ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ScatterPlace);
	float t2 = F (87669); // (read before written on a path: the VM's slot)
	float high, t, up, t0;
	int p;
	glm::vec3 o, f;
	// ar_place_ok = FALSE;
	G->ar_place_ok = G->cVR_OffHand;
	// if(!VR_ARENA_Opt_Scatter() || !VR_ARNAV_Ready()) { return '0 0 0'; }
	t0 = !qc::VR_ARENA_Opt_Scatter ();
	if (!QI (t0))
	{
		t2 = !qc::VR_ARNAV_Ready ();
	}
	if (t0 || t2)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// float high = ar_nav_hi_n > 0 && VR_ARENA_DropRand() < AR_SCATTER_HIGH;
	t0 = G->ar_nav_hi_n > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARENA_DropRand ();
		t2 = F (OFS_RETURN) < G->VR_MELEE_POMMEL_RUN_;
	}
	high = t0 && t2;
	// for(t = 0; t < AR_SCATTER_TRIES; t++)
	t = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t < G->QVR_VRBITS0_OFFHAND_RELOADING_))
			break;
		// if(t == AR_SCATTER_TRIES / 2) { high = FALSE; } // (no room up high: anywhere)
		if (t == 32.0f)
		{
			high = G->cVR_OffHand;
		}
		// vector o = navplace(min(ar_nav_n - 1, floor(VR_ARENA_DropRand() * ar_nav_n)));
		t0 = G->ar_nav_n - 1.0f;
		F (OFS_RETURN) = qc::VR_ARENA_DropRand ();
		F (OFS_RETURN) = qbi::floor (F (OFS_RETURN) * G->ar_nav_n);
		o = bi::navplace (qbi::min_ (t0, F (OFS_RETURN)));
		// float up = o_z - ar_nav_low >= AR_NAV_HIGH;
		up = (o.z - G->ar_nav_low) >= G->VR_HANDGUARD_MAIN_;
		// if(high && !up) { continue; } // (a pick up high: one of the high places, drawn again until it is)
		if (high && (!up))
		{
			// vector f = o - '0 0 24';
		}
		else
		{
			f = o - glm::vec3 (0.0f, 0.0f, 24.0f);
			// if(p != world && vlen(o - p.origin) < AR_SCATTER_NEAR) { continue; }
			t0 = p != G->world.ofs ();
			if (QI (t0))
			{
				t2 = qbi::vlen (o - E (p)->origin) < G->QVR_VRBITS0_MAINHAND_RELOADING_;
			}
			if (t0 && t2)
			{
				// if(VR_ARENA_ScatterCrowded(f)) { continue; }
			}
			else
			{
				t0 = qc::VR_ARENA_ScatterCrowded (f) != 0.0f;
				if (QI (t0))
				{
					// if(!VR_ARENA_SupplyRoom(f)) { continue; }
				}
				else
				{
					t0 = qc::VR_ARENA_SupplyRoom (f);
					if (!QI (t0))
					{
						// if(ar_sc_n < AR_SCATTER_MAX) { ar_sc_at[ar_sc_n] = f; ar_sc_n = ar_sc_n + 1; }
					}
					else
					{
						if (G->ar_sc_n < 12.0f)
						{
							qc::ArraySet_ar_sc_at ((G->ar_sc_n * 3.0f) / 3.0f, f);
							G->ar_sc_n = G->ar_sc_n + 1.0f;
						}
						// if(up) { ar_sc_high = ar_sc_high + 1; }
						if (up != 0.0f)
						{
							G->ar_sc_high = G->ar_sc_high + 1.0f;
						}
						// ar_sc_scattered = ar_sc_scattered + 1;
						G->ar_sc_scattered = G->ar_sc_scattered + 1.0f;
						// ar_place_ok = TRUE;
						G->ar_place_ok = G->TRUE_;
						// return f;
						return f;
						// }
					}
				}
			}
		}
		t = t + 1.0f;
	}
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_arena_supply.qc:190
game::Str VR_ARENA_ListAdd (game::Str xSoFar, game::Str xMore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ListAdd);
	// if(xSoFar == "") { return xMore; }
	if (QCPP_SEQ (xSoFar, qstr::empty))
	{
		return xMore;
	}
	// return sprintf("%s, %s", xSoFar, xMore);
	return bi::sprintf (qstr::s_s, xSoFar, xMore);
}

// vr_arena_supply.qc:197
game::Str VR_ARENA_SupplyLine ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SupplyLine);
	float t0;
	int s, ternary, ternary_77501, ternary_77502, ternary_77503;
	// string s = "";
	s = qstr::empty.id ();
	// if(ar_drop_health == 1) { s = "a medkit"; }
	if (G->ar_drop_health == 1.0f)
	{
		s = qstr::a_medkit.id ();
		// else if(ar_drop_health > 1) { s = sprintf("%g medkits", ar_drop_health); }
	}
	else if (G->ar_drop_health > 1.0f)
	{
		s = bi::sprintf (qstr::g_medkits, G->ar_drop_health).id ();
	}
	// if(ar_drop_armour > 0)
	if (G->ar_drop_armour > 0.0f)
	{
		// s = VR_ARENA_ListAdd(s, ar_drop_armour_kind == 4 ? "red armour" : ar_drop_armour_kind == 3 ? "yellow armour" : "green armour");
		if (G->ar_drop_armour_kind == 4.0f)
		{
			ternary = qstr::red_armour.id ();
		}
		else
		{
			if (G->ar_drop_armour_kind == 3.0f)
			{
				ternary_77501 = qstr::yellow_armour.id ();
			}
			else
			{
				ternary_77501 = qstr::green_armour.id ();
			}
			ternary = ternary_77501;
		}
		s = qc::VR_ARENA_ListAdd (game::Str (s), game::Str (ternary)).id ();
	}
	// if(ar_drop_shards == 1) { s = VR_ARENA_ListAdd(s, "an armour shard"); }
	if (G->ar_drop_shards == 1.0f)
	{
		s = qc::VR_ARENA_ListAdd (game::Str (s), qstr::an_armour_shard).id ();
		// else if(ar_drop_shards > 1) { s = VR_ARENA_ListAdd(s, sprintf("%g armour shards", ar_drop_shards)); }
	}
	else if (G->ar_drop_shards > 1.0f)
	{
		bi::sprintf (qstr::g_armour_shards, G->ar_drop_shards);
		s = qc::VR_ARENA_ListAdd (game::Str (s), game::Str (QI (F (OFS_RETURN)))).id ();
	}
	// if(ar_dir_drop_mega > 0) { s = VR_ARENA_ListAdd(s, "a megahealth"); }
	if (G->ar_dir_drop_mega > 0.0f)
	{
		s = qc::VR_ARENA_ListAdd (game::Str (s), qstr::a_megahealth).id ();
	}
	// if(ar_dir_drop_ammo > 0) { s = VR_ARENA_ListAdd(s, ar_dir_drop_ammo > 1 ? sprintf("%g boxes of shells", ar_dir_drop_ammo) : "a box of shells"); }
	if (G->ar_dir_drop_ammo > 0.0f)
	{
		if (G->ar_dir_drop_ammo > 1.0f)
		{
			t0 = bi::sprintf (qstr::g_boxes_of_shells, G->ar_dir_drop_ammo).bits ();
			ternary_77502 = QI (t0);
		}
		else
		{
			ternary_77502 = qstr::a_box_of_shells.id ();
		}
		s = qc::VR_ARENA_ListAdd (game::Str (s), game::Str (ternary_77502)).id ();
	}
	// if(ar_dir_drop_power == 9) { s = VR_ARENA_ListAdd(s, "a QUAD DAMAGE"); }
	switch (qcpp_case (G->ar_dir_drop_power))
	{
		case 9:
			s = qc::VR_ARENA_ListAdd (game::Str (s), qstr::a_quad_damage).id ();
			// else if(ar_dir_drop_power == 10) { s = VR_ARENA_ListAdd(s, "a RING OF SHADOWS"); }
			break;
		case 10:
			s = qc::VR_ARENA_ListAdd (game::Str (s), qstr::a_ring_of_shadows).id ();
			// else if(ar_dir_drop_power == 11) { s = VR_ARENA_ListAdd(s, "a PENTAGRAM"); }
			break;
		case 11:
			s = qc::VR_ARENA_ListAdd (game::Str (s), qstr::a_pentagram).id ();
			break;
	}
	// if(s == "") { return ""; }
	if (QCPP_SEQ (s, qstr::empty))
	{
		return qstr::empty;
	}
	// return sprintf("%s: %s", ar_sc_n > 0 ? "Supplies around the arena" : "Supplies", s);
	if (G->ar_sc_n > 0.0f)
	{
		ternary_77503 = qstr::supplies_around_the_arena.id ();
	}
	else
	{
		ternary_77503 = qstr::supplies.id ();
	}
	return bi::sprintf (qstr::s_s_2, ternary_77503, s);
}

// vr_arena_supply.qc:218
void VR_ARENA_SupplyFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SupplyFrame);
	float ternary;
	int s;
	// if(ar_nav_state == 0 && VR_ARENA_Opt_Scatter()) { VR_ARNAV_Frame(); }
	if (G->ar_nav_state == 0.0f && qc::VR_ARENA_Opt_Scatter ())
	{
		qc::VR_ARNAV_Frame ();
	}
	// if(ar_supply_say == 2) { ar_supply_say = ark_open ? 1 : 0; } // (the clear's own line stands when no cards came up)
	if (G->ar_supply_say == 2.0f)
	{
		if (G->ark_open != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->ar_supply_say = ternary;
	}
	// if(ar_supply_say == 1 && !ark_open)
	if ((G->ar_supply_say == 1.0f) && (!G->ark_open))
	{
		// ar_supply_say = 0;
		G->ar_supply_say = 0.0f;
		// string s = VR_ARENA_SupplyLine();
		s = qc::VR_ARENA_SupplyLine ().id ();
		// if(s != "") { VR_ARENA_ShowAll(sprintf("%s\n", s), AR_SAY); }
		if (QI (QCPP_SNE (s, qstr::empty)))
		{
			F (OFS_PARM0) = bi::sprintf (qstr::s_nl, s).bits ();
			F (OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			QCPP_CALL (697151, 2, qct::VR_ARENA_ShowAll);
		}
		// }
	}
}

// vr_arena_supply.qc:231
void VR_ARENA_SupplyReset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SupplyReset);
	// ar_nav_state = 0;
	G->ar_nav_state = 0.0f;
	// ar_nav_n = 0;
	G->ar_nav_n = 0.0f;
	// ar_nav_hi_n = 0;
	G->ar_nav_hi_n = 0.0f;
	// ar_sc_n = 0;
	G->ar_sc_n = 0.0f;
	// ar_sc_high = 0;
	G->ar_sc_high = 0.0f;
	// ar_sc_scattered = 0;
	G->ar_sc_scattered = 0.0f;
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_ar_sc_at ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_sc_at (F (OFS_PARM0));
}
void ArraySet_ar_sc_at ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_sc_at (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ARENA_Opt_Scatter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_Scatter ();
}
void VR_ARENA_Opt_Shards ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_Shards ();
}
void VR_ARENA_DropSeed ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_DropSeed (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_DropRand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DropRand ();
}
void VR_ARENA_ShardCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ShardCount ();
}
void VR_ARNAV_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARNAV_Frame ();
	QCPP_DONEG ();
}
void VR_ARNAV_Ready ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARNAV_Ready ();
}
void VR_ARENA_ScatterBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_ScatterBegin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_ScatterCrowded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ScatterCrowded (QV (OFS_PARM0));
}
void VR_ARENA_SupplyRoom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SupplyRoom (QV (OFS_PARM0));
}
void VR_ARENA_ScatterPlace ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARENA_ScatterPlace ();
	QSETV (OFS_RETURN, r);
}
void VR_ARENA_ListAdd ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_ListAdd (game::Str (I (OFS_PARM0)), game::Str (I (OFS_PARM1))).id ();
}
void VR_ARENA_SupplyLine ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_SupplyLine ().id ();
}
void VR_ARENA_SupplyFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_SupplyFrame ();
	QCPP_DONEG ();
}
void VR_ARENA_SupplyReset ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_SupplyReset ();
	QCPP_DONEG ();
}
} // namespace qct
