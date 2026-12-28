// vr_flatmove_test.cpp -- the game code of QuakeC's vr_flatmove_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_flatmove_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FMT_End = 4528;
constexpr int VR_FMT_Ledge = 4529;
constexpr int VR_FMT_ScanRow = 4530;
constexpr int VR_FMT_DeepRow = 4531;
constexpr int VR_FlatMoveTest_Frame = 4532;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm flatmove_deep_0f_0f_0f_nl {60761}; // "flatmove: deep %.0f %.0f %.0f\n"
constexpr game::StrImm flatmove_deep_spots_g_nl {60763}; // "flatmove: deep spots %g\n"
constexpr game::StrImm flatmove_flat_play_off_run_with {60762}; // "flatmove: flat play off: run with -flatscreenmode\n"
constexpr game::StrImm flatmove_ledge_0f_0f_0f_yaw {60757}; // "flatmove: ledge %.0f %.0f %.0f yaw %g\n"
constexpr game::StrImm flatmove_ledges_g_nl {60764}; // "flatmove: ledges %g\n"
constexpr game::StrImm flatmove_no_mode_g_1_speed {60773}; // "flatmove: no mode %g (1 speed, 2 swim, 3 out of the water..."
constexpr game::StrImm flatmove_out_z_1f_waterjumped_g {60768}; // "flatmove: out z %.1f waterjumped %g\n"
constexpr game::StrImm flatmove_room_eye_1f_ceiling_1f {60772}; // "flatmove: room eye %.1f ceiling %.1f crouched %g\n"
constexpr game::StrImm flatmove_speed_1f_crouched_g_eye {60766}; // "flatmove: speed %.1f crouched %g eye %.1f\n"
constexpr game::StrImm flatmove_swim_dz_1f_dxy_1f {60767}; // "flatmove: swim dz %.1f dxy %.1f waterlevel %g\n"
constexpr game::StrImm flatmove_timed_out_mode_g_speed {60765}; // "flatmove: timed out: mode %g, speed %.1f, waterlevel %g, ..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_flatmove_test {52282}; // "vr_flatmove_test"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_flatmove_test.qc:32
void VR_FMT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_End);
	G->vr_fmt_on = 0.0f;
	bi::cvar_set (qstr::vr_flatmove_test, qstr::n0);
}

// vr_flatmove_test.qc:40
float VR_FMT_Ledge (Ent pl, glm::vec3 p, glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_Ledge);
	bi::traceline (p + glm::vec3 (0.0f, 0.0f, 8.0f), (p + glm::vec3 (0.0f, 0.0f, 8.0f)) + (d * 24.0f), 1.0f, pl);
	if (G->trace_fraction == 1.0f)
	{
		return 0.0f;
	}
	bi::traceline (p + glm::vec3 (0.0f, 0.0f, 32.0f), (p + glm::vec3 (0.0f, 0.0f, 32.0f)) + (d * 24.0f), 1.0f, pl);
	if (G->trace_fraction < 1.0f)
	{
		return 0.0f;
	}
	glm::vec3 back = p - (d * 48.0f);
	if (bi::pointcontents (back) != qk::CONTENT_WATER)
	{
		return 0.0f;
	}
	bi::tracebox (back, E (pl)->mins, E (pl)->maxs, p, 1.0f, pl);
	return (!G->trace_startsolid) && (!G->trace_allsolid) && (G->trace_fraction == 1.0f);
}

// vr_flatmove_test.qc:61
void VR_FMT_ScanRow (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_ScanRow);
	glm::vec3 v0;
	float x = (G->vr_fmt_from.x - qk::VR_FMT_SCAN) + (G->vr_fmt_n * 16.0f);
	float y = G->vr_fmt_from.y - qk::VR_FMT_SCAN;
	while (frame.turn ())
	{
		float t4 = G->vr_fmt_found < 8.0f;
		if (!((y <= (G->vr_fmt_from.y + qk::VR_FMT_SCAN)) && t4))
			break;
		v0.x = x;
		v0.y = y;
		v0.z = G->vr_fmt_from.z;
		glm::vec3 p = v0;
		if ((bi::pointcontents (p + glm::vec3 (0.0f, 0.0f, 4.0f)) != qk::CONTENT_WATER) ||
		    (bi::pointcontents (p + glm::vec3 (0.0f, 0.0f, 22.0f)) == qk::CONTENT_WATER))
		{
			// not waterlevel 2
		}
		else
		{
			bi::tracebox (p, E (pl)->mins, E (pl)->maxs, p, 1.0f, pl);
			if (G->trace_startsolid || G->trace_allsolid)
			{
			}
			else
			{
				float a = 0.0f;
				while (frame.turn () && (a < 360.0f))
				{
					F (OFS_RETURN) = qbi::cos ((a * 3.14159274f) / 180.0f);
					F (OFS_PARM0) = (a * 3.14159274f) / 180.0f;
					float t0 = F (OFS_RETURN);
					QCPP_BUILTIN (330369, 1, 54); // sin
					v0.x = t0;
					v0.y = F (OFS_RETURN);
					v0.z = 0.0f;
					glm::vec3 d = v0;
					t0 = qc::VR_FMT_Ledge (pl, p, d) != 0.0f;
					if (QI (t0))
					{
						G->vr_fmt_found = G->vr_fmt_found + 1.0f;
						bi::bprint (bi::sprintf (qstr::flatmove_ledge_0f_0f_0f_yaw, p.x, p.y, p.z, a));
						break;
					}
					a = a + 22.5f;
				}
			}
		}
		y = y + 16.0f;
	}
}

// vr_flatmove_test.qc:90
void VR_FMT_DeepRow (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_DeepRow);
	glm::vec3 v0;
	float x = (G->vr_fmt_from.x - qk::VR_FMT_SCAN) + (G->vr_fmt_n * 32.0f);
	float y = G->vr_fmt_from.y - qk::VR_FMT_SCAN;
	while (frame.turn () && (y <= (G->vr_fmt_from.y + qk::VR_FMT_SCAN)) && (G->vr_fmt_found < 4.0f))
	{
		float z = G->vr_fmt_from.z - 256.0f;
		while (frame.turn ())
		{
			float t4 = G->vr_fmt_found < 4.0f;
			if (!((z <= (G->vr_fmt_from.z + 256.0f)) && t4))
				break;
			v0.x = x;
			v0.y = y;
			v0.z = z;
			glm::vec3 p = v0;
			if ((bi::pointcontents (p + glm::vec3 (0.0f, 0.0f, 150.0f)) != qk::CONTENT_WATER) ||
			    (bi::pointcontents (p - glm::vec3 (0.0f, 0.0f, 152.0f)) != qk::CONTENT_WATER) ||
			    (bi::pointcontents (p) != qk::CONTENT_WATER))
			{
			}
			else
			{
				bi::tracebox (p, E (pl)->mins, E (pl)->maxs, p + glm::vec3 (0.0f, 0.0f, 128.0f), 1.0f, pl);
				if ((G->trace_startsolid || G->trace_allsolid) || (G->trace_fraction < 1.0f))
				{
				}
				else
				{
					bi::tracebox (p, E (pl)->mins, E (pl)->maxs, p - glm::vec3 (0.0f, 0.0f, 128.0f), 1.0f, pl);
					if (G->trace_fraction < 1.0f)
					{
					}
					else
					{
						G->vr_fmt_found = G->vr_fmt_found + 1.0f;
						bi::bprint (bi::sprintf (qstr::flatmove_deep_0f_0f_0f_nl, p.x, p.y, p.z));
					}
				}
			}
			z = z + 32.0f;
		}
		y = y + 32.0f;
	}
}

// vr_flatmove_test.qc:119
void VR_FlatMoveTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatMoveTest_Frame);
	glm::vec3 v0;
	float ask = qbi::cvar_hget (G->cvarh_vr_flatmove_test);
	if (!QI (ask))
	{
		G->vr_fmt_on = 0.0f;
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (G->vr_fmt_on != ask)
	{
		G->vr_fmt_on = ask;
		G->vr_fmt_n = 0.0f;
		G->vr_fmt_same = 0.0f;
		G->vr_fmt_last = -1.0f;
		G->vr_fmt_from = E (p)->origin;
		G->vr_fmt_jumped = 0.0f;
		G->vr_fmt_found = 0.0f;
		if (!QI (qc::VR_FlatPlay (Ent (p))))
		{
			bi::bprint (qstr::flatmove_flat_play_off_run_with);
		}
	}
	G->vr_fmt_n = G->vr_fmt_n + 1.0f;
	if (ask == 8.0f)
	{
		qc::VR_FMT_DeepRow (Ent (p));
		// if(vr_fmt_n * 32 > VR_FMT_SCAN * 2 || vr_fmt_found >= 4)
		if (((G->vr_fmt_n * 32.0f) > 1024.0f) || (G->vr_fmt_found >= 4.0f))
		{
			bi::bprint (bi::sprintf (qstr::flatmove_deep_spots_g_nl, G->vr_fmt_found));
			qc::VR_FMT_End ();
		}
		return;
	}
	if (ask == 9.0f)
	{
		qc::VR_FMT_ScanRow (Ent (p));
		// if(vr_fmt_n * 16 > VR_FMT_SCAN * 2 || vr_fmt_found >= 8)
		if (((G->vr_fmt_n * 16.0f) > 1024.0f) || (G->vr_fmt_found >= 8.0f))
		{
			bi::bprint (bi::sprintf (qstr::flatmove_ledges_g_nl, G->vr_fmt_found));
			qc::VR_FMT_End ();
		}
		return;
	}
	if (G->vr_fmt_n > qk::VR_FMT_GIVEUP)
	{
		v0.x = E (p)->velocity.x;
		v0.y = E (p)->velocity.y;
		v0.z = 0.0f;
		bi::bprint (bi::sprintf (qstr::flatmove_timed_out_mode_g_speed,
		                         ask,
		                         qbi::vlen (v0),
		                         E (p)->waterlevel,
		                         E (p)->origin.z,
		                         G->vr_fmt_jumped));
		qc::VR_FMT_End ();
		return;
	}
	if (ask == 1.0f)
	{
		float t1 = E (p)->velocity.y;
		v0.x = E (p)->velocity.x;
		v0.y = t1;
		v0.z = 0.0f;
		float s = qbi::vlen (v0);
		G->vr_fmt_same = (s > 50.0f) && (qbi::fabs (s - G->vr_fmt_last) < 0.5f) ? G->vr_fmt_same + 1.0f : 0.0f;
		G->vr_fmt_last = s;
		if (G->vr_fmt_same >= 24.0f)
		{
			// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED) ? 1 : 0, p.headpos_z - p.absmin_z));
			bi::bprint (bi::sprintf (qstr::flatmove_speed_1f_crouched_g_eye,
			                         s,
			                         !((!(float)((int)E (p)->vrbits0 & (int)8388608.0f)) != 0.0f) ? 1.0f : 0.0f,
			                         E (p)->headpos.z - E (p)->absmin.z));
			qc::VR_FMT_End ();
		}
		return;
	}
	if (ask == 2.0f)
	{
		if (G->vr_fmt_n >= 36.0f)
		{
			glm::vec3 d = E (p)->origin - G->vr_fmt_from;
			v0.x = d.x;
			v0.y = d.y;
			v0.z = 0.0f;
			bi::bprint (bi::sprintf (qstr::flatmove_swim_dz_1f_dxy_1f, d.z, qbi::vlen (v0), E (p)->waterlevel));
			qc::VR_FMT_End ();
		}
		return;
	}
	if (ask == 3.0f)
	{
		if ((float)((int)E (p)->flags & (int)qk::FL_WATERJUMP) != 0.0f)
		{
			G->vr_fmt_jumped = 1.0f;
		}
		if ((E (p)->waterlevel == 0.0f) && (float)((int)E (p)->flags & (int)qk::FL_ONGROUND))
		{
			bi::bprint (bi::sprintf (qstr::flatmove_out_z_1f_waterjumped_g, E (p)->origin.z, G->vr_fmt_jumped));
			qc::VR_FMT_End ();
		}
		return;
	}
	if (ask == 4.0f)
	{
		float feet = E (p)->origin.z + E (p)->mins.z;
		float eye = qveq (E (p)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)) ? 0.0f : E (p)->headpos.z - feet;
		G->vr_fmt_same = qbi::fabs (eye - G->vr_fmt_last) < 0.100000001f ? G->vr_fmt_same + 1.0f : 0.0f;
		G->vr_fmt_last = eye;
		if (G->vr_fmt_same >= 12.0f)
		{
			float roof = 100.0f;
			float k = 0.0f;
			while (frame.turn () && (k < 5.0f))
			{
				v0.x = E (p)->origin.x;
				v0.y = E (p)->origin.y;
				v0.z = feet + 1.0f;
				glm::vec3 at = v0;
				if (k > 0.0f)
				{
					at.x = at.x + ((k == 1.0f) || (k == 2.0f) ? E (p)->mins.x + 1.0f : E (p)->maxs.x - 1.0f);
					at.y = at.y + ((k == 1.0f) || (k == 3.0f) ? E (p)->mins.y + 1.0f : E (p)->maxs.y - 1.0f);
				}
				bi::traceline (at, at + glm::vec3 (0.0f, 0.0f, 99.0f), 1.0f, Ent (p));
				roof = qbi::min_ (roof, G->trace_endpos.z - feet);
				k = k + 1.0f;
			}
			// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED) ? 1 : 0));
			bi::bprint (bi::sprintf (qstr::flatmove_room_eye_1f_ceiling_1f,
			                         eye,
			                         roof,
			                         !((!(float)((int)E (p)->vrbits0 & (int)8388608.0f)) != 0.0f) ? 1.0f : 0.0f));
			qc::VR_FMT_End ();
		}
		return;
	}
	bi::bprint (bi::sprintf (qstr::flatmove_no_mode_g_1_speed, ask));
	qc::VR_FMT_End ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
