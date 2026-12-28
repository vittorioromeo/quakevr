// vr_arena_supply.cpp -- the game code of QuakeC's vr_arena_supply.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_arena.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_supply.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_arena_supply.qc:42
float VR_ARENA_Opt_Scatter ()
{
	QCPP_FN (VR_ARENA_Opt_Scatter);
	// float() VR_ARENA_Opt_Scatter = { return cvar_hget(cvarh_vr_arena_scatter) != 0; }
	return float (qbi::cvar_hget (G->cvarh_vr_arena_scatter) != 0.0f);
}

// vr_arena_supply.qc:43
float VR_ARENA_Opt_Shards ()
{
	QCPP_FN (VR_ARENA_Opt_Shards);
	// float() VR_ARENA_Opt_Shards  = { return clamp(floor(cvar_hget(cvarh_vr_arena_shards)), 0, AR_SHARDS_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_shards;
	QCPP_BUILTIN (696715, 1, 241); // cvar_hget
	F (OFS_PARM0) = F (OFS_RETURN);
	QCPP_BUILTIN (696717, 1, 33); // floor
	return qc::clamp (F (OFS_RETURN), 0.0f, qk::AR_SHARDS_MAX);
}

// vr_arena_supply.qc:50
void VR_ARENA_DropSeed (float xWave)
{
	QCPP_FN (VR_ARENA_DropSeed);
	float base = qc::VR_ARENA_Mod (qbi::cvar_hget (G->cvarh_vr_arena_seed), 30000.0f);
	if (qbi::cvar_hget (G->cvarh_vr_arena_seed) <= 0.0f)
	{
		base = 1.0f + qbi::floor (29998.0f * qbi::random ());
	}
	base = base + (7919.0f * (xWave + qk::AR_DROP_SALT));
	G->ar_ds1 = 1.0f + qc::VR_ARENA_Mod (base, 30268.0f);
	G->ar_ds2 = 1.0f + qc::VR_ARENA_Mod ((3.0f * base) + 17.0f, 30306.0f);
	G->ar_ds3 = 1.0f + qc::VR_ARENA_Mod ((7.0f * base) + 29.0f, 30322.0f);
}

// vr_arena_supply.qc:60
float VR_ARENA_DropRand ()
{
	QCPP_FN (VR_ARENA_DropRand);
	G->ar_ds1 = qc::VR_ARENA_Mod (171.0f * G->ar_ds1, 30269.0f);
	G->ar_ds2 = qc::VR_ARENA_Mod (172.0f * G->ar_ds2, 30307.0f);
	G->ar_ds3 = qc::VR_ARENA_Mod (170.0f * G->ar_ds3, 30323.0f);
	float r = ((G->ar_ds1 / 30269.0f) + (G->ar_ds2 / 30307.0f)) + (G->ar_ds3 / 30323.0f);
	return r - qbi::floor (r);
}

// vr_arena_supply.qc:70
float VR_ARENA_ShardCount ()
{
	const FnFrame frame (fnum::VR_ARENA_ShardCount);
	float most = qc::VR_ARENA_Opt_Shards ();
	if (most <= 0.0f)
	{
		return 0.0f;
	}
	return qbi::min_ (most, 1.0f + qbi::floor (qc::VR_ARENA_DropRand () * most));
}

// vr_arena_supply.qc:82
void VR_ARNAV_Frame ()
{
	QCPP_FN (VR_ARNAV_Frame);
	glm::vec3 from;
	if (G->ar_nav_state == 2.0f)
	{
		return;
	}
	G->ar_nav_state = 2.0f;
	G->ar_nav_n = 0.0f;
	G->ar_nav_hi_n = 0.0f;
	int s = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
	if (s)
	{
		from = E (s)->origin;
	}
	else
	{
		int p = qc::VR_PlayerAlive ().ofs ();
		if (!p)
		{
			G->ar_nav_state = 0.0f;
			return;
		}
		from = E (p)->origin;
		// (a start's origin may sit low: vrarena's is 8 over its pad)
	}
	bi::tracebox (from + glm::vec3 (0.0f, 0.0f, 32.0f),
	              qk::VEC_HULL_MIN,
	              qk::VEC_HULL_MAX,
	              from - glm::vec3 (0.0f, 0.0f, 128.0f),
	              1.0f,
	              G->world);
	if (G->trace_startsolid || (G->trace_fraction >= 1.0f))
	{
		bi::dprint (bi::sprintf (QS ("arena: supply places: no floor under the start %s\n"), bi::vtos (from).bits ()));
		return;
	}
	glm::vec3 walked = bi::navplace (-1.0f, G->trace_endpos, qk::AR_NAV_GRID, qk::AR_NAV_MAX);
	G->ar_nav_n = walked.x;
	float k = 0.0f;
	while (frame.turn () && (k < G->ar_nav_n))
	{
		glm::vec3 o = bi::navplace (k);
		if ((k == 0.0f) || (o.z < G->ar_nav_low))
		{
			G->ar_nav_low = o.z;
		}
		k = k + 1.0f;
	}
	k = 0.0f;
	while (frame.turn () && (k < G->ar_nav_n))
	{
		glm::vec3 h = bi::navplace (k);
		if ((h.z - G->ar_nav_low) >= qk::AR_NAV_HIGH)
		{
			G->ar_nav_hi_n = G->ar_nav_hi_n + 1.0f;
		}
		k = k + 1.0f;
	}
	bi::dprint (bi::sprintf (QS ("arena: supply places %g (%g high), lowest floor %g%s\n"),
	                         G->ar_nav_n,
	                         G->ar_nav_hi_n,
	                         G->ar_nav_low - 24.0f,
	                         G->ar_nav_n >= qk::AR_NAV_MAX ? QS (" (the cap)").id () : QS ("").id ()));
}

// vr_arena_supply.qc:121
float VR_ARNAV_Ready ()
{
	QCPP_FN (VR_ARNAV_Ready);
	// float() VR_ARNAV_Ready = { return ar_nav_state == 2 && ar_nav_n > 0; }
	return (G->ar_nav_state == 2.0f) && (G->ar_nav_n > 0.0f);
}

// vr_arena_supply.qc:129
void VR_ARENA_ScatterBegin (float xWave)
{
	QCPP_FN (VR_ARENA_ScatterBegin);
	qc::VR_ARENA_DropSeed (xWave);
	G->ar_sc_n = 0.0f;
	G->ar_sc_high = 0.0f;
	if (qc::VR_ARENA_Opt_Scatter () != 0.0f)
	{
		qc::VR_ARNAV_Frame ();
	}
}

// vr_arena_supply.qc:137
float VR_ARENA_ScatterCrowded (glm::vec3 f)
{
	QCPP_FN (VR_ARENA_ScatterCrowded);
	float k = 0.0f;
	while (frame.turn () && (k < G->ar_sc_n))
	{
		if (qbi::vlen (game::at (G->ar_sc_at, (k * 3.0f) / 3.0f) - f) < qk::AR_SCATTER_GAP)
		{
			return 1.0f;
		}
		k = k + 1.0f;
	}
	return 0.0f;
}

// vr_arena_supply.qc:146
float VR_ARENA_SupplyRoom (glm::vec3 f)
{
	QCPP_FN (VR_ARENA_SupplyRoom);
	glm::vec3 o = f + glm::vec3 (0.0f, 0.0f, 24.0f);
	if ((bi::pointcontents (o) != qk::CONTENT_EMPTY) ||
	    (bi::pointcontents (f + glm::vec3 (0.0f, 0.0f, 2.0f)) != qk::CONTENT_EMPTY))
	{
		return 0.0f;
	}
	bi::tracebox (o, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, o, 1.0f, G->world);
	if (G->trace_startsolid != 0.0f)
	{
		return 0.0f;
	}
	bi::traceline (f + glm::vec3 (0.0f, 0.0f, 2.0f), f - glm::vec3 (0.0f, 0.0f, 8.0f), 1.0f, G->world);
	if (G->trace_fraction >= 1.0f)
	{
		return 0.0f;
	}
	int t90 = qc::VR_ARENA_BoxBlocker (f + glm::vec3 (-24.0f, -24.0f, 0.0f), f + glm::vec3 (24.0f, 24.0f, 64.0f), G->world)
	              .ofs ();
	return t90 == G->world.ofs ();
}

// vr_arena_supply.qc:159
glm::vec3 VR_ARENA_ScatterPlace ()
{
	QCPP_FN (VR_ARENA_ScatterPlace);
	float t2 = F (87669); // (read before written on a path: the VM's slot)
	G->ar_place_ok = 0.0f;
	float t0 = !qc::VR_ARENA_Opt_Scatter ();
	if (!QI (t0))
	{
		t2 = !qc::VR_ARNAV_Ready ();
	}
	if (t0 || t2)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	t0 = G->ar_nav_hi_n > 0.0f;
	if (QI (t0))
	{
		float t90 = qc::VR_ARENA_DropRand ();
		t2 = t90 < qk::AR_SCATTER_HIGH;
	}
	float high = t0 && t2;
	float t = 0.0f;
	while (frame.turn () && (t < qk::AR_SCATTER_TRIES))
	{
		// if(t == AR_SCATTER_TRIES / 2) { high = FALSE; } // (no room up high: anywhere)
		if (t == 32.0f)
		{
			high = 0.0f;
		}
		t0 = G->ar_nav_n - 1.0f;
		float t91 = qc::VR_ARENA_DropRand ();
		glm::vec3 o = bi::navplace (qbi::min_ (t0, qbi::floor (t91 * G->ar_nav_n)));
		float up = (o.z - G->ar_nav_low) >= qk::AR_NAV_HIGH;
		// (a pick up high: one of the high places, drawn again until it is)
		if (high && (!up))
		{
		}
		else
		{
			glm::vec3 f = o - glm::vec3 (0.0f, 0.0f, 24.0f);
			// if(p != world && vlen(o - p.origin) < AR_SCATTER_NEAR) { continue; } (any living player)
			int p = qc::VR_ARENA_PlayerNear (o).ofs ();
			t0 = p != G->world.ofs ();
			if (QI (t0))
			{
				t2 = qbi::vlen (o - E (p)->origin) < qk::AR_SCATTER_NEAR;
			}
			if (t0 && t2)
			{
			}
			else
			{
				if (qc::VR_ARENA_ScatterCrowded (f) != 0.0f)
				{
				}
				else
				{
					if (!QI (qc::VR_ARENA_SupplyRoom (f)))
					{
						// if(ar_sc_n < AR_SCATTER_MAX) { ar_sc_at[ar_sc_n] = f; ar_sc_n = ar_sc_n + 1; }
					}
					else
					{
						if (G->ar_sc_n < 12.0f)
						{
							game::ref (G->ar_sc_at, (G->ar_sc_n * 3.0f) / 3.0f) = f;
							G->ar_sc_n = G->ar_sc_n + 1.0f;
						}
						if (up != 0.0f)
						{
							G->ar_sc_high = G->ar_sc_high + 1.0f;
						}
						G->ar_sc_scattered = G->ar_sc_scattered + 1.0f;
						G->ar_place_ok = 1.0f;
						return f;
					}
				}
			}
		}
		t = t + 1.0f;
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_arena_supply.qc:190
game::Str VR_ARENA_ListAdd (game::Str xSoFar, game::Str xMore)
{
	QCPP_FN (VR_ARENA_ListAdd);
	if (QCPP_SEQ (xSoFar, QS ("")))
	{
		return xMore;
	}
	return bi::sprintf (QS ("%s, %s"), xSoFar, xMore);
}

// vr_arena_supply.qc:197
game::Str VR_ARENA_SupplyLine ()
{
	QCPP_FN (VR_ARENA_SupplyLine);
	int ternary_77502;
	int s = QS ("").id ();
	if (G->ar_drop_health == 1.0f)
	{
		s = QS ("a medkit").id ();
	}
	else if (G->ar_drop_health > 1.0f)
	{
		s = bi::sprintf (QS ("%g medkits"), G->ar_drop_health).id ();
	}
	if (G->ar_drop_armour > 0.0f)
	{
		s = qc::VR_ARENA_ListAdd (game::Str (s),
		                          game::Str (G->ar_drop_armour_kind == 4.0f
		                                         ? QS ("red armour").id ()
		                                         : (G->ar_drop_armour_kind == 3.0f ? QS ("yellow armour").id ()
		                                                                           : QS ("green armour").id ())))
		        .id ();
	}
	if (G->ar_drop_shards == 1.0f)
	{
		s = qc::VR_ARENA_ListAdd (game::Str (s), QS ("an armour shard")).id ();
	}
	else if (G->ar_drop_shards > 1.0f)
	{
		bi::sprintf (QS ("%g armour shards"), G->ar_drop_shards);
		s = qc::VR_ARENA_ListAdd (game::Str (s), game::Str (QI (F (OFS_RETURN)))).id ();
	}
	if (G->ar_dir_drop_mega > 0.0f)
	{
		s = qc::VR_ARENA_ListAdd (game::Str (s), QS ("a megahealth")).id ();
	}
	if (G->ar_dir_drop_ammo > 0.0f)
	{
		if (G->ar_dir_drop_ammo > 1.0f)
		{
			float t0 = bi::sprintf (QS ("%g boxes of shells"), G->ar_dir_drop_ammo).bits ();
			ternary_77502 = QI (t0);
		}
		else
		{
			ternary_77502 = QS ("a box of shells").id ();
		}
		s = qc::VR_ARENA_ListAdd (game::Str (s), game::Str (ternary_77502)).id ();
	}
	switch (qcpp_case (G->ar_dir_drop_power))
	{
		case 9:
			s = qc::VR_ARENA_ListAdd (game::Str (s), QS ("a QUAD DAMAGE")).id ();
			break;
		case 10:
			s = qc::VR_ARENA_ListAdd (game::Str (s), QS ("a RING OF SHADOWS")).id ();
			break;
		case 11:
			s = qc::VR_ARENA_ListAdd (game::Str (s), QS ("a PENTAGRAM")).id ();
			break;
	}
	if (QCPP_SEQ (s, QS ("")))
	{
		return QS ("");
	}
	return bi::sprintf (QS ("%s: %s"), G->ar_sc_n > 0.0f ? QS ("Supplies around the arena").id () : QS ("Supplies").id (), s);
}

// vr_arena_supply.qc:218
void VR_ARENA_SupplyFrame ()
{
	QCPP_FN (VR_ARENA_SupplyFrame);
	float ternary;
	if (G->ar_nav_state == 0.0f && qc::VR_ARENA_Opt_Scatter ())
	{
		qc::VR_ARNAV_Frame ();
	}
	// (the clear's own line stands when no cards came up)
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
	if ((G->ar_supply_say == 1.0f) && (!G->ark_open))
	{
		G->ar_supply_say = 0.0f;
		int s = qc::VR_ARENA_SupplyLine ().id ();
		if (QI (QCPP_SNE (s, QS (""))))
		{
			F (OFS_PARM0) = bi::sprintf (QS ("%s\n"), s).bits ();
			F (OFS_PARM1) = qk::AR_SAY;
			QCPP_CALL (697151, 2, game::entry<qc::VR_ARENA_ShowAll>);
		}
	}
}

// vr_arena_supply.qc:231
void VR_ARENA_SupplyReset ()
{
	QCPP_FN (VR_ARENA_SupplyReset);
	G->ar_nav_state = 0.0f;
	G->ar_nav_n = 0.0f;
	G->ar_nav_hi_n = 0.0f;
	G->ar_sc_n = 0.0f;
	G->ar_sc_high = 0.0f;
	G->ar_sc_scattered = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
