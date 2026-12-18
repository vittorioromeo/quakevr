// vr_armedgrunt_expose_test.cpp -- the game code of QuakeC's vr_armedgrunt_expose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_expose_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "cvar.h"
#include "../vr/cvars/vr_cvars_misc_g.hpp"

#ifdef QVR_TESTS

namespace
{
// vr_geomod_explosions as it was: off in this test, whose cover must stand for all of a case's shots. (The destructible
// world is on by default since 1f8c01f241: the first rocket opened the crate, and the grunt rightly aimed at the chest.)
float geomodKeptForTest = 0.0f;

// A case's shots, and its seconds at most (were 8 and 10: ~50 shots a pooled arm, whose share of hits moves by ~10% from
// seed to seed, as much as the door frame's check allows between the two aims: seed 1 40% against 60%, seed 2 56% and 56%).
constexpr float shotsPerCase = 32.0f;
constexpr float secsPerCase = 40.0f;

namespace g
{
constexpr int vr_agx_xs0 = 41986;
constexpr int vr_agx_pool = 41942;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGX_Wid = 21280;
constexpr int VR_AGX_PartName = 21282;
constexpr int VR_AGX_Blocked = 21283;
constexpr int VR_AGX_Box = 21284;
constexpr int VR_AGX_InFlight = 21285;
constexpr int VR_AGX_End = 21286;
constexpr int VR_AGX_Frame = 21287;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm behind_a_wall {73937}; // "behind a wall"
constexpr game::StrImm belly {73939}; // "belly"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm chest {73938}; // "chest"
constexpr game::StrImm crate {59927}; // "crate"
constexpr game::StrImm door_frame {73936}; // "door frame"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm expose_s_all_guns_hits_0f {73965}; // "expose: %s, all guns: hits %.0f%% of %g shots, before %.0..."
constexpr game::StrImm expose_s_s_s {73962}; // "expose: %s, %s, %s: "
constexpr game::StrImm expose_the_case_s_box_made {73958}; // "expose: the case's box made (timed out)"
constexpr game::StrImm expose_the_last_box_removed_timed {73954}; // "expose: the last box removed (timed out)"
constexpr game::StrImm expose_the_looks_traces_1f_a {73951}; // "expose: the looks' traces %.1f a second per armed grunt (..."
constexpr game::StrImm expose_yaw_1f_your_box_v {73953}; // "expose: yaw %.1f, your box %v..%v, eyes %.1f, headset %.1..."
constexpr game::StrImm floor {61084}; // "floor"
constexpr game::StrImm floorl {73946}; // "floorL"
constexpr game::StrImm floorr {73947}; // "floorR"
constexpr game::StrImm func_qvr_brush {73948}; // "func_qvr_brush"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm headl {73942}; // "headL"
constexpr game::StrImm headr {73943}; // "headR"
constexpr game::StrImm hipl {73944}; // "hipL"
constexpr game::StrImm hipr {73945}; // "hipR"
constexpr game::StrImm in_the_open {73934}; // "in the open"
constexpr game::StrImm legs {61226}; // "legs"
constexpr game::StrImm low_wall {73935}; // "low wall"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm new_ {61431}; // "new"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm old {61430}; // "old"
constexpr game::StrImm s_g {73961}; // " %s %g"
constexpr game::StrImm shots_g_hits_g_0f_held {73963}; // "shots %g, hits %g (%.0f%%), held %g, aimed at:%s"
constexpr game::StrImm shoulderl {73940}; // "shoulderL"
constexpr game::StrImm shoulderr {73941}; // "shoulderR"
constexpr game::StrImm vr_agrunt_aim_exposed {51225}; // "vr_agrunt_aim_exposed"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_brush_box_v_v_nl {73949}; // "vr_brush_box %v %v\n"
constexpr game::StrImm vr_brush_delete_all_nl {73950}; // "vr_brush_delete all\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_expose_test.qc:25
void ArraySet_vr_agx_pool (float indexs___, float value___)
{
	QCPP_ENTERF (25144);
	// float vr_agx_pool[20];  // over the guns: per case, its shots and hits, old then new (case * 4 + 0..3)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 20.0f))
		{
			if (indexs___ < 11.0f)
			{
				if (indexs___ < 6.0f)
				{
					if (indexs___ < 3.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_agx_pool[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_agx_pool[1] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 3.0f)
					{
						G->vr_agx_pool[2] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 4.0f)
					{
						G->vr_agx_pool[3] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 5.0f)
					{
						G->vr_agx_pool[4] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 8.0f)
				{
					if (indexs___ < 6.0f)
					{
						G->vr_agx_pool[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_agx_pool[6] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 8.0f)
				{
					G->vr_agx_pool[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_agx_pool[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_agx_pool[9] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 16.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 11.0f)
					{
						G->vr_agx_pool[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_agx_pool[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					G->vr_agx_pool[12] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_agx_pool[13] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_agx_pool[14] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 16.0f)
				{
					G->vr_agx_pool[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_agx_pool[16] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 18.0f)
			{
				G->vr_agx_pool[17] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 19.0f)
			{
				G->vr_agx_pool[18] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 20.0f)
			{
				G->vr_agx_pool[19] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_expose_test.qc:42
void ArraySet_vr_agx_xs0 (float indexs___, float value___)
{
	QCPP_ENTERF (25145);
	// float vr_agx_xs0[14];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 14.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_agx_xs0[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_agx_xs0[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_agx_xs0[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_agx_xs0[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_agx_xs0[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_agx_xs0[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_agx_xs0[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 11.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_agx_xs0[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_agx_xs0[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_agx_xs0[9] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 11.0f)
			{
				G->vr_agx_xs0[10] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 12.0f)
			{
				G->vr_agx_xs0[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_agx_xs0[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_agx_xs0[13] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_expose_test.qc:42
void ArrayGet_vr_agx_xs0 (float __indexg)
{
	QCPP_ENTERF (25146);
	// float vr_agx_xs0[14];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_agx_xs0);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_agx_xs0 + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_agx_xs0 + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_agx_xs0 + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_agx_xs0 + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_agx_xs0 + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_agx_xs0 + 6);
				return;
			}
		}
		if (__indexg < 11.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_agx_xs0 + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_agx_xs0 + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_agx_xs0 + 9);
				return;
			}
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (g::vr_agx_xs0 + 10);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_agx_xs0 + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_agx_xs0 + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_agx_xs0 + 13);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 14.0f));
	QCPP_RETURNG (g::vr_agx_xs0 + 13);
	return;
}

// vr_armedgrunt_expose_test.qc:25
void ArrayGet_vr_agx_pool (float __indexg)
{
	QCPP_ENTERF (25147);
	// float vr_agx_pool[20];  // over the guns: per case, its shots and hits, old then new (case * 4 + 0..3)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 11.0f)
		{
			if (__indexg < 6.0f)
			{
				if (__indexg < 3.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_agx_pool);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_agx_pool + 1);
						return;
					}
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_agx_pool + 2);
					return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_agx_pool + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_agx_pool + 4);
					return;
				}
			}
			if (__indexg < 8.0f)
			{
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_agx_pool + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_agx_pool + 6);
					return;
				}
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 9);
				return;
			}
		}
		if (__indexg < 16.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_agx_pool + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_agx_pool + 11);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 12);
				return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 13);
				return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 14);
				return;
			}
		}
		if (__indexg < 18.0f)
		{
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_agx_pool + 16);
				return;
			}
		}
		if (__indexg < 18.0f)
		{
			QCPP_RETURNG (g::vr_agx_pool + 17);
			return;
		}
		if (__indexg < 19.0f)
		{
			QCPP_RETURNG (g::vr_agx_pool + 18);
			return;
		}
		if (__indexg < 20.0f)
		{
			QCPP_RETURNG (g::vr_agx_pool + 19);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 20.0f));
	QCPP_RETURNG (g::vr_agx_pool + 19);
	return;
}


// vr_armedgrunt_expose_test.qc:45
float VR_AGX_Wid (float i)
{
	const FnFrame frame (fnum::VR_AGX_Wid);
	// if(i == 0) { return WID_SHOTGUN; }
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) { return WID_NAILGUN; }
	if (i == 1.0f)
	{
		return 6.0f;
	}
	// if(i == 2) { return WID_ENFRIFLE; }
	if (i == 2.0f)
	{
		return 16.0f;
	}
	// if(i == 3) { return WID_REVOLVER; }
	if (i == 3.0f)
	{
		return 31.0f;
	}
	// return WID_ROCKET_LAUNCHER;
	return 10.0f;
}

// vr_armedgrunt_expose_test.qc:54
Str VR_AGX_CaseName (float c)
{
	QCPP_ENTERF (21281);
	// if(c == 0) { return "in the open"; }
	if (c == 0.0f)
	{
		return Str (QRET (qstr::in_the_open.id ()));
	}
	// if(c == 1) { return "low wall"; }
	if (c == 1.0f)
	{
		return Str (QRET (qstr::low_wall.id ()));
	}
	// if(c == 2) { return "door frame"; }
	if (c == 2.0f)
	{
		return Str (QRET (qstr::door_frame.id ()));
	}
	// if(c == 3) { return "crate"; }
	if (c == 3.0f)
	{
		return Str (QRET (qstr::crate.id ()));
	}
	// return "behind a wall";
	return Str (QRET (qstr::behind_a_wall.id ()));
}

// vr_armedgrunt_expose_test.qc:63
Str VR_AGX_PartName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_PartName);
	// if(i == 1) { return "chest"; }
	if (i == 1.0f)
	{
		return qstr::chest;
	}
	// if(i == 2) { return "head"; }
	if (i == 2.0f)
	{
		return qstr::head;
	}
	// if(i == 3) { return "belly"; }
	if (i == 3.0f)
	{
		return qstr::belly;
	}
	// if(i == 4) { return "shoulderL"; }
	if (i == 4.0f)
	{
		return qstr::shoulderl;
	}
	// if(i == 5) { return "shoulderR"; }
	if (i == 5.0f)
	{
		return qstr::shoulderr;
	}
	// if(i == 6) { return "headL"; }
	if (i == 6.0f)
	{
		return qstr::headl;
	}
	// if(i == 7) { return "headR"; }
	if (i == 7.0f)
	{
		return qstr::headr;
	}
	// if(i == 8) { return "hipL"; }
	if (i == 8.0f)
	{
		return qstr::hipl;
	}
	// if(i == 9) { return "hipR"; }
	if (i == 9.0f)
	{
		return qstr::hipr;
	}
	// if(i == 10) { return "legs"; }
	if (i == 10.0f)
	{
		return qstr::legs;
	}
	// if(i == 11) { return "floor"; }
	if (i == 11.0f)
	{
		return qstr::floor;
	}
	// if(i == 12) { return "floorL"; }
	if (i == 12.0f)
	{
		return qstr::floorl;
	}
	// if(i == 13) { return "floorR"; }
	if (i == 13.0f)
	{
		return qstr::floorr;
	}
	// return "none";
	return qstr::none;
}

// vr_armedgrunt_expose_test.qc:84
float VR_AGX_Blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_Blocked);
	// traceline(vr_agx_boxc, vr_agx_boxc - '0 0 200', TRUE, vr_agt_player);
	bi::traceline (G->vr_agx_boxc, G->vr_agx_boxc - glm::vec3 (0.0f, 0.0f, 200.0f), G->TRUE_, G->vr_agt_player);
	// return trace_ent.classname == "func_qvr_brush";
	return QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_qvr_brush);
}

// vr_armedgrunt_expose_test.qc:92
void VR_AGX_Box (float lo, float hi, float top, float depth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_Box);
	glm::vec3 c, a, b;
	// vector c = vr_agx_start + vr_agx_fw * depth;
	c = G->vr_agx_start + (G->vr_agx_fw * depth);
	// c_z = min(vr_agx_start_z, vr_agx_spot_z) + vr_agt_player.mins_z - 1;
	c.z = (qbi::min_ (G->vr_agx_start.z, G->vr_agx_spot.z) + E (G->vr_agt_player)->mins.z) - 1.0f;
	// vector a = c - vr_agx_fw * 4 + vr_agx_side * lo;
	a = (c - (G->vr_agx_fw * 4.0f)) + (G->vr_agx_side * lo);
	// vector b = c + vr_agx_fw * 4 + vr_agx_side * hi;
	b = (c + (G->vr_agx_fw * 4.0f)) + (G->vr_agx_side * hi);
	// b_z = vr_agx_start_z + top;
	b.z = G->vr_agx_start.z + top;
	// vr_agx_boxc = c - vr_agx_side * 15;
	G->vr_agx_boxc = c - (G->vr_agx_side * 15.0f);
	// vr_agx_boxc_z = b_z + 40;
	G->vr_agx_boxc.z = b.z + 40.0f;
	// localcmd(sprintf("vr_brush_box %v %v\n", a, b));
	bi::localcmd (bi::sprintf (qstr::vr_brush_box_v_v_nl, a, b));
	// };
}

// vr_armedgrunt_expose_test.qc:105
float VR_AGX_InFlight (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_InFlight);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	int e, t0;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.owner == g && (e.movetype == MOVETYPE_FLYMISSILE || e.movetype == MOVETYPE_FLY || e.movetype == MOVETYPE_BOUNCE))
		t0 = QI (E (e)->owner == g_);
		if (t0)
		{
			t1 = E (e)->movetype == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
			if (!QI (t1))
			{
				t2 = E (e)->movetype == G->AID_LAVA_NAILS_;
			}
			t1 = t1 || t2;
			if (!QI (t1))
			{
				t2 = E (e)->movetype == G->MOVETYPE_BOUNCE_;
			}
			t1 = t1 || t2;
		}
		if (QF (t0) && t1)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_expose_test.qc:119
void VR_AGX_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_End);
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// localcmd("vr_brush_delete all\n");
	bi::localcmd (qstr::vr_brush_delete_all_nl);
	// setorigin(vr_agt_player, vr_agx_start);
	bi::setorigin (G->vr_agt_player, G->vr_agx_start);
	// cvar_set("vr_agrunt_aim_exposed", ftos(vr_agx_keep));
	bi::cvar_set (qstr::vr_agrunt_aim_exposed, Str (QI (bi::ftos (G->vr_agx_keep).bits ())));
	Cvar_SetValueQuick (&qvr::vr_geomod_explosions, geomodKeptForTest);
	// vr_agx_tr_n / max(0.1, vr_agx_tr_secs), vr_agx_tr_n, vr_agx_tr_secs));
	F (OFS_RETURN) = qbi::max_ (0.100000001f, G->vr_agx_tr_secs);
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::expose_the_looks_traces_1f_a, G->vr_agx_tr_n / F (OFS_RETURN), G->vr_agx_tr_n, G->vr_agx_tr_secs)
	        .bits ())));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_expose_test.qc:130
void VR_AGX_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_Frame);
	float t1 = F (77520); // (read before written on a path: the VM's slot)
	float i, ternary, shots, hits, held, chest, aimed, n, pool, ok, oldHit, newHit, pooled, t0, t2, t3;
	int p, g_, parts, what, ternary_77511, ternary_77517, ternary_77518;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agx_start = p.origin;
		G->vr_agx_start = E (p)->origin;
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vr_agx_fw = v_forward;
		G->vr_agx_fw = G->v_forward;
		// vr_agx_fw_z = 0;
		G->vr_agx_fw.z = 0.0f;
		// vr_agx_fw = normalize(vr_agx_fw);
		G->vr_agx_fw = qbi::normalize (G->vr_agx_fw);
		// vr_agx_side_x = vr_agx_fw_y;
		G->vr_agx_side.x = G->vr_agx_fw.y;
		// vr_agx_side_y = -vr_agx_fw_x;
		G->vr_agx_side.y = 0.0f - G->vr_agx_fw.x;
		// vr_agx_side_z = 0;
		G->vr_agx_side.z = 0.0f;
		// vr_agx_keep = cvar_hget(cvarh_vr_agrunt_aim_exposed);
		G->vr_agx_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_exposed);
		geomodKeptForTest = qvr::vr_geomod_explosions.value;
		Cvar_SetValueQuick (&qvr::vr_geomod_explosions, 0.0f);
		// vr_agx_w = 0;
		G->vr_agx_w = 0.0f;
		// vr_agx_case = 0;
		G->vr_agx_case = 0.0f;
		// vr_agx_mode = 0;
		G->vr_agx_mode = 0.0f;
		// vr_agx_tr_n = 0;
		G->vr_agx_tr_n = 0.0f;
		// vr_agx_tr_secs = 0;
		G->vr_agx_tr_secs = 0.0f;
		// for(i = 0; i < 20; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 20.0f))
				break;
			// vr_agx_pool[i] = 0;
			qc::ArraySet_vr_agx_pool (i, 0.0f);
			// }
			i = i + 1.0f;
		}
		// p.mins, p.maxs, p.view_ofs_z, p.headpos != '0 0 0' ? p.headpos_z - p.origin_z : p.view_ofs_z, VR_AGT_Kind()));
		if (qvne (E (p)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			t1 = E (p)->origin.z;
			ternary = E (p)->headpos.z - t1;
		}
		else
		{
			ternary = E (p)->view_ofs.z;
		}
		F (OFS_RETURN) = qc::VR_AGT_Kind ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::expose_yaw_1f_your_box_v, E (p)->angles.y, E (p)->mins, E (p)->maxs, E (p)->view_ofs.z, ternary, F (OFS_RETURN))
		        .bits ())));
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// setorigin(p, vr_agx_start); // (you held in place: its shots' knock-back)
	bi::setorigin (Ent (p), G->vr_agx_start);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(g)
	if (g_)
	{
		// setorigin(g, vr_agx_spot); // (it too: its fighting distance's steps)
		bi::setorigin (Ent (g_), G->vr_agx_spot);
		// g.velocity = '0 0 0';
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(vr_agt_step == 4)
		if (G->vr_agt_step == 4.0f)
		{
			// g.attack_finished = min(g.attack_finished, time + 0.3); // (its pauses between attacks shorter: more shots)
			F (OFS_RETURN) = qbi::min_ (E (g_)->attack_finished, G->time + 0.300000012f);
			Ent (g_).set (&qfields::attack_finished, F (OFS_RETURN));
		}
		// if(vr_agt_step == 1)
	}
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// localcmd("vr_brush_delete all\n");
		bi::localcmd (qstr::vr_brush_delete_all_nl);
		// vr_agx_t0 = time;
		G->vr_agx_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(VR_AGX_Blocked())
		t0 = qc::VR_AGX_Blocked () != 0.0f;
		if (QI (t0))
		{
			// if(time - vr_agx_t0 > 2)
			if ((G->time - G->vr_agx_t0) > 2.0f)
			{
				// VR_AGT_Check("expose: the last box removed (timed out)", FALSE);
				qc::VR_AGT_Check (qstr::expose_the_last_box_removed_timed, G->cVR_OffHand);
				// VR_AGX_End();
				qc::VR_AGX_End ();
			}
			// return;
			return;
		}
		// cvar_set("vr_agrunt_aim_exposed", ftos(vr_agx_mode));
		bi::cvar_set (qstr::vr_agrunt_aim_exposed, Str (QI (bi::ftos (G->vr_agx_mode).bits ())));
		// vr_agt_grunt = VR_AGT_Spawn(VR_AGX_Wid(vr_agx_w), 300);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGX_Wid (G->vr_agx_w), 300.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// traceline(g.origin, g.origin - '0 0 512', TRUE, g);
		bi::traceline (E (g_)->origin, E (g_)->origin - glm::vec3 (0.0f, 0.0f, 512.0f), G->TRUE_, Ent (g_));
		// vr_agx_spot = trace_endpos - '0 0 1' * g.mins_z + '0 0 0.25'; // (held on the floor under it)
		G->vr_agx_spot = (G->trace_endpos - (glm::vec3 (0.0f, 0.0f, 1.0f) * E (g_)->mins.z)) + glm::vec3 (0.0f, 0.0f, 0.25f);
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// g.attack_finished = time + 0.5; // (no attack before its box stands)
		Ent (g_).set (&qfields::attack_finished, G->time + 0.5f);
		// if(vr_agx_case == 1) { VR_AGX_Box(-64, 64, 14, 40); }
		switch (qcpp_case (G->vr_agx_case))
		{
			case 1:
				qc::VR_AGX_Box (-64.0f, 64.0f, 14.0f, 40.0f);
				// else if(vr_agx_case == 2) { VR_AGX_Box(-64, -1, 80, 40); }
				break;
			case 2:
				qc::VR_AGX_Box (-64.0f, -1.0f, 80.0f, 40.0f);
				// else if(vr_agx_case == 3) { VR_AGX_Box(-20, 20, 17, 40); }
				break;
			case 3:
				qc::VR_AGX_Box (-20.0f, 20.0f, 17.0f, 40.0f);
				// else if(vr_agx_case == 4) { VR_AGX_Box(-64, 64, 80, 40); }
				break;
			case 4:
				qc::VR_AGX_Box (-64.0f, 64.0f, 80.0f, 40.0f);
				break;
		}
		// vr_agx_t0 = time;
		G->vr_agx_t0 = G->time;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(vr_agx_case > 0 && !VR_AGX_Blocked())
		t0 = G->vr_agx_case > 0.0f;
		if (QI (t0))
		{
			t1 = !qc::VR_AGX_Blocked ();
		}
		if (t0 && t1)
		{
			// if(time - vr_agx_t0 > 2)
			if ((G->time - G->vr_agx_t0) > 2.0f)
			{
				// VR_AGT_Check("expose: the case's box made (timed out)", FALSE);
				qc::VR_AGT_Check (qstr::expose_the_case_s_box_made, G->cVR_OffHand);
				// VR_AGX_End();
				qc::VR_AGX_End ();
			}
			// return;
			return;
		}
		// vr_agx_shots0 = vr_ag_shots_fired;
		G->vr_agx_shots0 = G->vr_ag_shots_fired;
		// vr_agx_hits0 = vr_agr_pl_hits;
		G->vr_agx_hits0 = G->vr_agr_pl_hits;
		// vr_agx_held0 = vr_ag_xheld;
		G->vr_agx_held0 = G->vr_ag_xheld;
		// vr_agx_tr0 = vr_ag_xtraces;
		G->vr_agx_tr0 = G->vr_ag_xtraces;
		// for(i = 0; i < 14; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 14.0f))
				break;
			// vr_agx_xs0[i] = vr_ag_xshots[i];
			qc::ArrayGet_vr_ag_xshots (i);
			qc::ArraySet_vr_agx_xs0 (i, F (OFS_RETURN));
			// }
			i = i + 1.0f;
		}
		// vr_agx_t0 = time;
		G->vr_agx_t0 = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	t0 = G->vr_agt_step == 4.0f;
	if (QI (t0))
	{
		// if(g && g.health > 0 && vr_ag_shots_fired - vr_agx_shots0 < VR_AGX_SHOTS && time - vr_agx_t0 < VR_AGX_SECS)
		if (g_)
		{
			t0 = E (g_)->health > 0.0f;
		}
		t0 = QF (g_) && t0;
		if (QI (t0))
		{
			t1 = (G->vr_ag_shots_fired - G->vr_agx_shots0) < shotsPerCase;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->time - G->vr_agx_t0) < secsPerCase;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// vr_agx_t1 = time;
		G->vr_agx_t1 = G->time;
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// if(g && VR_AGX_InFlight(g) && ((time - vr_agx_t1) < 2))
		if (g_)
		{
			F (OFS_RETURN) = qc::VR_AGX_InFlight (Ent (g_));
		}
		t0 = QF (g_) && F (OFS_RETURN);
		if (QI (t0))
		{
			t1 = (G->time - G->vr_agx_t1) < 2.0f;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// float shots = vr_ag_shots_fired - vr_agx_shots0;
		shots = G->vr_ag_shots_fired - G->vr_agx_shots0;
		// float hits = vr_agr_pl_hits - vr_agx_hits0;
		hits = G->vr_agr_pl_hits - G->vr_agx_hits0;
		// float held = vr_ag_xheld - vr_agx_held0;
		held = G->vr_ag_xheld - G->vr_agx_held0;
		// string parts = "";
		parts = qstr::empty.id ();
		// float chest = 0;
		chest = 0.0f;
		// float aimed = 0;
		aimed = 0.0f;
		// for(i = 0; i < 14; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 14.0f))
				break;
			// float n = vr_ag_xshots[i] - vr_agx_xs0[i];
			qc::ArrayGet_vr_ag_xshots (i);
			t0 = F (OFS_RETURN);
			n = t0 - (qc::ArrayGet_vr_agx_xs0 (i), F (OFS_RETURN));
			// if(n > 0)
			if (n > 0.0f)
			{
				// parts = strcat(parts, sprintf(" %s %g", VR_AGX_PartName(i), n));
				I (OFS_RETURN) = qc::VR_AGX_PartName (i).id ();
				bi::sprintf (qstr::s_g, F (OFS_RETURN), n);
				parts = bi::strcat (Str (parts), Str (QI (F (OFS_RETURN)))).id ();
				// aimed = aimed + n;
				aimed = aimed + n;
				// if(i == 1) { chest = n; }
				if (i == 1.0f)
				{
					chest = n;
				}
				// }
			}
			i = i + 1.0f;
		}
		// string what = sprintf("expose: %s, %s, %s: ", VR_AGT_Name(VR_AGX_Wid(vr_agx_w)), VR_AGX_CaseName(vr_agx_case),
		I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGX_Wid (G->vr_agx_w)).id ();
		t0 = F (OFS_RETURN);
		I (OFS_RETURN) = qc::VR_AGX_CaseName (G->vr_agx_case).id ();
		// vr_agx_mode ? "new" : "old");
		t2 = F (OFS_RETURN);
		if (G->vr_agx_mode != 0.0f)
		{
			ternary_77511 = qstr::new_.id ();
		}
		else
		{
			ternary_77511 = qstr::old.id ();
		}
		what = bi::sprintf (qstr::expose_s_s_s, t0, t2, ternary_77511).id ();
		// 100 * hits / max(1, shots), held, parts));
		t0 = 100.0f * hits;
		t0 = t0 / qbi::max_ (1.0f, shots);
		bi::sprintf (qstr::shots_g_hits_g_0f_held, shots, hits, t0, held, parts);
		what = bi::strcat (Str (what), Str (QI (F (OFS_RETURN)))).id ();
		// float pool = vr_agx_case * 4 + vr_agx_mode * 2;
		pool = (G->vr_agx_case * 4.0f) + (G->vr_agx_mode * 2.0f);
		// vr_agx_pool[pool] = vr_agx_pool[pool] + shots;
		t0 = (qc::ArrayGet_vr_agx_pool (pool), F (OFS_RETURN)) + shots;
		qc::ArraySet_vr_agx_pool (pool, t0);
		// vr_agx_pool[pool + 1] = vr_agx_pool[pool + 1] + hits;
		t0 = pool + 1.0f;
		t1 = (qc::ArrayGet_vr_agx_pool (pool + 1.0f), F (OFS_RETURN)) + hits;
		qc::ArraySet_vr_agx_pool (t0, t1);
		// if(vr_agx_mode == 0)
		if (G->vr_agx_mode == 0.0f)
		{
			// VR_AGT_Print(what);
			qc::VR_AGT_Print (Str (what));
			// vr_agx_mode = 1;
			G->vr_agx_mode = 1.0f;
			// else
			// vr_agx_tr_n = vr_agx_tr_n + vr_ag_xtraces - vr_agx_tr0;
		}
		else
		{
			G->vr_agx_tr_n = (G->vr_agx_tr_n + G->vr_ag_xtraces) - G->vr_agx_tr0;
			// vr_agx_tr_secs = vr_agx_tr_secs + time - vr_agx_t0;
			G->vr_agx_tr_secs = (G->vr_agx_tr_secs + G->time) - G->vr_agx_t0;
			// if(vr_agx_case == 0)
			switch (qcpp_case (G->vr_agx_case))
			{
				case 0:
					// ok = (shots > 0 && chest >= 0.7 * aimed);
					t0 = shots > 0.0f;
					if (QI (t0))
					{
						t1 = chest >= (0.699999988f * aimed);
					}
					ok = t0 && t1;
					// else if(vr_agx_case == 4)
					break;
				case 4:
					// ok = shots == 0;
					ok = shots == 0.0f;
					// else if(vr_agx_case == 2)
					break;
				case 2:
					// ok = shots > 0;
					ok = shots > 0.0f;
					// else
					// ok = (shots > 0 && chest == 0); // (your chest behind it)
					break;
				default:
					t1 = chest == 0.0f;
					ok = (shots > 0.0f) && t1;
					// VR_AGT_Check(what, ok);
					break;
			}
			qc::VR_AGT_Check (Str (what), ok);
			// vr_agx_mode = 0;
			G->vr_agx_mode = 0.0f;
			// vr_agx_case = vr_agx_case + 1;
			G->vr_agx_case = G->vr_agx_case + 1.0f;
			// if(vr_agx_case >= VR_AGX_CASES)
			if (G->vr_agx_case >= G->AID_LAVA_NAILS_)
			{
				// vr_agx_case = 0;
				G->vr_agx_case = 0.0f;
				// vr_agx_w = vr_agx_w + 1;
				G->vr_agx_w = G->vr_agx_w + 1.0f;
			}
			// if(vr_agx_w >= VR_AGX_GUNS || (cvar_hget(cvarh_scratch1) > 0 && vr_agx_w >= cvar_hget(cvarh_scratch1)))
		}
		t0 = G->vr_agx_w >= G->AID_LAVA_NAILS_;
		if (!QI (t0))
		{
			t1 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
			if (QI (t1))
			{
				t2 = G->vr_agx_w >= qbi::cvar_hget (G->cvarh_scratch1);
			}
			t1 = t1 && t2;
		}
		if (t0 || t1)
		{
			// for(i = 0; i < VR_AGX_CASES - 1; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 4.0f))
					break;
				// float oldHit = vr_agx_pool[i * 4 + 1] / max(1, vr_agx_pool[i * 4]);
				qc::ArrayGet_vr_agx_pool ((i * 4.0f) + 1.0f);
				t0 = F (OFS_RETURN);
				qc::ArrayGet_vr_agx_pool (i * 4.0f);
				oldHit = t0 / qbi::max_ (1.0f, F (OFS_RETURN));
				// float newHit = vr_agx_pool[i * 4 + 3] / max(1, vr_agx_pool[i * 4 + 2]);
				qc::ArrayGet_vr_agx_pool ((i * 4.0f) + 3.0f);
				F (OFS_PARM0) = (i * 4.0f) + 2.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (745727, 1, qct::ArrayGet_vr_agx_pool);
				newHit = t0 / qbi::max_ (1.0f, F (OFS_RETURN));
				// float pooled = i == 0 ? newHit >= oldHit - 0.1 :
				if (i == 0.0f)
				{
					ternary_77517 = QI (newHit >= (oldHit - 0.100000001f));
					// i == 2 ? (newHit >= 0.25 && newHit >= oldHit - 0.1) : (newHit >= 0.25 && newHit > oldHit);
				}
				else
				{
					if (i == 2.0f)
					{
						t0 = newHit >= 0.25f;
						if (QI (t0))
						{
							t1 = newHit >= (oldHit - 0.100000001f);
						}
						ternary_77518 = QI (t0 && t1);
					}
					else
					{
						ternary_77518 = QI ((newHit >= 0.25f) && (newHit > oldHit));
					}
					ternary_77517 = ternary_77518;
				}
				pooled = QF (ternary_77517);
				// VR_AGT_Check(sprintf("expose: %s, all guns: hits %.0f%% of %g shots, before %.0f%% of %g", VR_AGX_CaseName(i), 100 * newHit,
				I (OFS_RETURN) = qc::VR_AGX_CaseName (i).id ();
				t0 = 100.0f * newHit;
				// vr_agx_pool[i * 4 + 2], 100 * oldHit, vr_agx_pool[i * 4]), pooled);
				F (OFS_PARM0) = (i * 4.0f) + 2.0f;
				t1 = F (OFS_RETURN);
				QCPP_CALL (745756, 1, qct::ArrayGet_vr_agx_pool);
				t2 = 100.0f * oldHit;
				t3 = F (OFS_RETURN);
				qc::ArrayGet_vr_agx_pool (i * 4.0f);
				qc::VR_AGT_Check (Str (QI (
				                      bi::sprintf (qstr::expose_s_all_guns_hits_0f, t1, t0, t3, t2, F (OFS_RETURN)).bits ())),
				                  pooled);
				// }
				i = i + 1.0f;
			}
			// VR_AGX_End();
			qc::VR_AGX_End ();
			// return;
			return;
		}
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_agx_pool ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agx_pool (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_agx_xs0 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agx_xs0 (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_agx_xs0 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agx_xs0 (F (OFS_PARM0));
}
void ArrayGet_vr_agx_pool ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agx_pool (F (OFS_PARM0));
}
void VR_AGX_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGX_Wid (F (OFS_PARM0));
}
void VR_AGX_CaseName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGX_CaseName (F (OFS_PARM0)).id ();
}
void VR_AGX_PartName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGX_PartName (F (OFS_PARM0)).id ();
}
void VR_AGX_Blocked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGX_Blocked ();
}
void VR_AGX_Box ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGX_Box (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGX_InFlight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGX_InFlight (Ent (I (OFS_PARM0)));
}
void VR_AGX_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGX_End ();
	QCPP_DONEG ();
}
void VR_AGX_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGX_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
