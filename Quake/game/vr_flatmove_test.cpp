// vr_flatmove_test.cpp -- the game code of QuakeC's vr_flatmove_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_flatmove_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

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
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int tracebox = 208;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FMT_End = 4528;
constexpr int VR_FMT_Ledge = 4529;
constexpr int VR_FMT_ScanRow = 4530;
constexpr int VR_FMT_DeepRow = 4531;
constexpr int VR_FlatMoveTest_Frame = 4532;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_flatmove_test.qc:32
void VR_FMT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_End, 4);
	// vr_fmt_on = 0;
	G->vr_fmt_on = 0.0f;
	// cvar_set("vr_flatmove_test", "0");
	I(OFS_PARM0) = QSTR(52282, "vr_flatmove_test");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(330280, 2, 49); // cvar_set
	// };
}

// vr_flatmove_test.qc:40
float VR_FMT_Ledge (int pl, glm::vec3 p, glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_Ledge, 9);
	float t0;
	glm::vec3 back;
	// traceline(p + '0 0 8', p + '0 0 8' + d * 24, TRUE, pl);
	QBUILTIN(qb::traceline, p + glm::vec3(0.0f, 0.0f, 8.0f), (p + glm::vec3(0.0f, 0.0f, 8.0f)) + (d * 24.0f), G->TRUE_, pl);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// traceline(p + '0 0 32', p + '0 0 32' + d * 24, TRUE, pl);
	QBUILTIN(qb::traceline, p + glm::vec3(0.0f, 0.0f, 32.0f), (p + glm::vec3(0.0f, 0.0f, 32.0f)) + (d * 24.0f), G->TRUE_, pl);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector back = p - d * 48;
	back = p - (d * 48.0f);
	// if(pointcontents(back) != CONTENT_WATER)
	QBUILTIN(qb::pointcontents, back);
	if (F(OFS_RETURN) != G->CONTENT_WATER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// tracebox(back, pl.mins, pl.maxs, p, TRUE, pl);
	QBUILTIN(qb::tracebox, back, E(pl)->mins, E(pl)->maxs, p, G->TRUE_, pl);
	// return !trace_startsolid && !trace_allsolid && trace_fraction == 1;
	t0 = (!G->trace_startsolid) && (!G->trace_allsolid);
	return t0 && (G->trace_fraction == 1.0f);
}

// vr_flatmove_test.qc:61
void VR_FMT_ScanRow (int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_ScanRow, 4);
	float x, y, a, t0, t4;
	glm::vec3 p, d, v0;
	// float x = vr_fmt_from_x - VR_FMT_SCAN + vr_fmt_n * 16;
	x = (G->vr_fmt_from.x - G->FL_ONGROUND_) + (G->vr_fmt_n * 16.0f);
	// for(float y = vr_fmt_from_y - VR_FMT_SCAN; y <= vr_fmt_from_y + VR_FMT_SCAN && vr_fmt_found < 8; y += 16)
	y = G->vr_fmt_from.y - G->FL_ONGROUND_;
	for (;;)
	{
		frame.loop (5);
		t4 = G->vr_fmt_found < 8.0f;
		if (!((y <= (G->vr_fmt_from.y + G->FL_ONGROUND_)) && t4)) break;
		// vector p = [x, y, vr_fmt_from_z];
		v0.x = x;
		v0.y = y;
		v0.z = G->vr_fmt_from.z;
		p = v0;
		// if(pointcontents(p + '0 0 4') != CONTENT_WATER || pointcontents(p + '0 0 22') == CONTENT_WATER)
		QBUILTIN(qb::pointcontents, p + glm::vec3(0.0f, 0.0f, 4.0f));
		t0 = F(OFS_RETURN) != G->CONTENT_WATER_;
		if (!QI(t0))
		{
			QBUILTIN(qb::pointcontents, p + glm::vec3(0.0f, 0.0f, 22.0f));
			t4 = F(OFS_RETURN) == G->CONTENT_WATER_;
		}
		if (t0 || t4)
		{
			// continue; // not waterlevel 2
			// tracebox(p, pl.mins, pl.maxs, p, TRUE, pl);
		}
		else
		{
			QBUILTIN(qb::tracebox, p, E(pl)->mins, E(pl)->maxs, p, G->TRUE_, pl);
			// if(trace_startsolid || trace_allsolid)
			if (G->trace_startsolid || G->trace_allsolid)
			{
				// continue;
				// for(float a = 0; a < 360; a += 22.5)
			}
			else
			{
				a = 0.0f;
				for (;;)
				{
					frame.loop (2);
					if (!(a < 360.0f)) break;
					// vector d = [cos(a * 3.14159265 / 180), sin(a * 3.14159265 / 180), 0];
					F(OFS_RETURN) = qbi::cos((a * 3.14159274f) / 180.0f);
					F(OFS_PARM0) = (a * 3.14159274f) / 180.0f;
					t0 = F(OFS_RETURN);
					QCPP_BUILTIN(330369, 1, 54); // sin
					v0.x = t0;
					v0.y = F(OFS_RETURN);
					v0.z = 0.0f;
					d = v0;
					// if(VR_FMT_Ledge(pl, p, d))
					t0 = qc::VR_FMT_Ledge(pl, p, d) != 0.0f;
					if (QI(t0))
					{
						// vr_fmt_found++;
						G->vr_fmt_found = G->vr_fmt_found + 1.0f;
						// bprint(sprintf("flatmove: ledge %.0f %.0f %.0f yaw %g\n", p_x, p_y, p_z, a));
						QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60757, "flatmove: ledge %.0f %.0f %.0f yaw %g\n"), p.x, p.y, p.z, a));
						// break;
						break;
					}
					// }
					a = a + 22.5f;
				}
				// }
			}
		}
		y = y + 16.0f;
	}
	// };
}

// vr_flatmove_test.qc:90
void VR_FMT_DeepRow (int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FMT_DeepRow, 4);
	float x, y, z, t0, t4;
	glm::vec3 p, v0;
	// float x = vr_fmt_from_x - VR_FMT_SCAN + vr_fmt_n * 32;
	x = (G->vr_fmt_from.x - G->FL_ONGROUND_) + (G->vr_fmt_n * 32.0f);
	// for(float y = vr_fmt_from_y - VR_FMT_SCAN; y <= vr_fmt_from_y + VR_FMT_SCAN && vr_fmt_found < 4; y += 32)
	y = G->vr_fmt_from.y - G->FL_ONGROUND_;
	for (;;)
	{
		frame.loop (5);
		if (!((y <= (G->vr_fmt_from.y + G->FL_ONGROUND_)) && (G->vr_fmt_found < 4.0f))) break;
		// for(float z = vr_fmt_from_z - 256; z <= vr_fmt_from_z + 256 && vr_fmt_found < 4; z += 32)
		z = G->vr_fmt_from.z - 256.0f;
		for (;;)
		{
			frame.loop (5);
			t4 = G->vr_fmt_found < 4.0f;
			if (!((z <= (G->vr_fmt_from.z + 256.0f)) && t4)) break;
			// vector p = [x, y, z];
			v0.x = x;
			v0.y = y;
			v0.z = z;
			p = v0;
			// if(pointcontents(p + '0 0 150') != CONTENT_WATER || pointcontents(p - '0 0 152') != CONTENT_WATER ||
			QBUILTIN(qb::pointcontents, p + glm::vec3(0.0f, 0.0f, 150.0f));
			t0 = F(OFS_RETURN) != G->CONTENT_WATER_;
			if (!QI(t0))
			{
				QBUILTIN(qb::pointcontents, p - glm::vec3(0.0f, 0.0f, 152.0f));
				t4 = F(OFS_RETURN) != G->CONTENT_WATER_;
			}
			t0 = t0 || t4;
			if (!QI(t0))
			{
				// pointcontents(p) != CONTENT_WATER)
				QBUILTIN(qb::pointcontents, p);
				t4 = F(OFS_RETURN) != G->CONTENT_WATER_;
			}
			if (t0 || t4)
			{
				// continue;
				// tracebox(p, pl.mins, pl.maxs, p + '0 0 128', TRUE, pl);
			}
			else
			{
				QBUILTIN(qb::tracebox, p, E(pl)->mins, E(pl)->maxs, p + glm::vec3(0.0f, 0.0f, 128.0f), G->TRUE_, pl);
				// if(trace_startsolid || trace_allsolid || trace_fraction < 1)
				if ((G->trace_startsolid || G->trace_allsolid) || (G->trace_fraction < 1.0f))
				{
					// continue;
					// tracebox(p, pl.mins, pl.maxs, p - '0 0 128', TRUE, pl);
				}
				else
				{
					QBUILTIN(qb::tracebox, p, E(pl)->mins, E(pl)->maxs, p - glm::vec3(0.0f, 0.0f, 128.0f), G->TRUE_, pl);
					// if(trace_fraction < 1)
					if (G->trace_fraction < 1.0f)
					{
						// continue;
						// vr_fmt_found++;
					}
					else
					{
						G->vr_fmt_found = G->vr_fmt_found + 1.0f;
						// bprint(sprintf("flatmove: deep %.0f %.0f %.0f\n", p_x, p_y, p_z));
						QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60761, "flatmove: deep %.0f %.0f %.0f\n"), p.x, p.y, p.z));
						// }
					}
				}
			}
			z = z + 32.0f;
		}
		// }
		y = y + 32.0f;
	}
	// };
}

// vr_flatmove_test.qc:119
void VR_FlatMoveTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatMoveTest_Frame, 2);
	float t3 = F(77522); // (read before written on a path: the VM's slot)
	float ask, s, ternary, ternary_77503, feet, eye, ternary_77509, ternary_77510, roof, k, ternary_77516, ternary_77517, ternary_77518, t0, t1;
	int p;
	glm::vec3 d, at, v0;
	// float ask = cvar_hget(cvarh_vr_flatmove_test);
	ask = qbi::cvar_hget(G->cvarh_vr_flatmove_test);
	// if(!ask)
	if (!QI(ask))
	{
		// vr_fmt_on = 0;
		G->vr_fmt_on = 0.0f;
		// return;
		return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(vr_fmt_on != ask)
	if (G->vr_fmt_on != ask)
	{
		// vr_fmt_on = ask;
		G->vr_fmt_on = ask;
		// vr_fmt_n = 0;
		G->vr_fmt_n = 0.0f;
		// vr_fmt_same = 0;
		G->vr_fmt_same = 0.0f;
		// vr_fmt_last = -1;
		G->vr_fmt_last = -1.0f;
		// vr_fmt_from = p.origin;
		G->vr_fmt_from = E(p)->origin;
		// vr_fmt_jumped = 0;
		G->vr_fmt_jumped = 0.0f;
		// vr_fmt_found = 0;
		G->vr_fmt_found = 0.0f;
		// if(!VR_FlatPlay(p))
		t0 = qc::VR_FlatPlay(p);
		if (!QI(t0))
		{
			// bprint("flatmove: flat play off: run with -flatscreenmode\n");
			QBUILTIN(qb::bprint, QSTR(60762, "flatmove: flat play off: run with -flatscreenmode\n"));
		}
		// vr_fmt_n++;
	}
	G->vr_fmt_n = G->vr_fmt_n + 1.0f;
	// if(ask == 8)
	if (ask == 8.0f)
	{
		// VR_FMT_DeepRow(p);
		qc::VR_FMT_DeepRow(p);
		// if(vr_fmt_n * 32 > VR_FMT_SCAN * 2 || vr_fmt_found >= 4)
		if (((G->vr_fmt_n * 32.0f) > 1024.0f) || (G->vr_fmt_found >= 4.0f))
		{
			// bprint(sprintf("flatmove: deep spots %g\n", vr_fmt_found));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60763, "flatmove: deep spots %g\n"), G->vr_fmt_found));
			// VR_FMT_End();
			qc::VR_FMT_End();
		}
		// return;
		return;
	}
	// if(ask == 9)
	if (ask == 9.0f)
	{
		// VR_FMT_ScanRow(p);
		qc::VR_FMT_ScanRow(p);
		// if(vr_fmt_n * 16 > VR_FMT_SCAN * 2 || vr_fmt_found >= 8)
		if (((G->vr_fmt_n * 16.0f) > 1024.0f) || (G->vr_fmt_found >= 8.0f))
		{
			// bprint(sprintf("flatmove: ledges %g\n", vr_fmt_found));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60764, "flatmove: ledges %g\n"), G->vr_fmt_found));
			// VR_FMT_End();
			qc::VR_FMT_End();
		}
		// return;
		return;
	}
	// if(vr_fmt_n > VR_FMT_GIVEUP)
	if (G->vr_fmt_n > G->VR_FMT_GIVEUP_)
	{
		// vlen([p.velocity_x, p.velocity_y, 0]), p.waterlevel, p.origin_z, vr_fmt_jumped));
		v0.x = E(p)->velocity.x;
		v0.y = E(p)->velocity.y;
		v0.z = 0.0f;
		F(OFS_RETURN) = qbi::vlen(v0);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60765, "flatmove: timed out: mode %g, speed %.1f, waterlevel %g, z %..."), ask, F(OFS_RETURN), E(p)->waterlevel, E(p)->origin.z, G->vr_fmt_jumped));
		// VR_FMT_End();
		qc::VR_FMT_End();
		// return;
		return;
	}
	// if(ask == 1)
	if (ask == 1.0f)
	{
		// float s = vlen([p.velocity_x, p.velocity_y, 0]);
		t1 = E(p)->velocity.y;
		v0.x = E(p)->velocity.x;
		v0.y = t1;
		v0.z = 0.0f;
		s = qbi::vlen(v0);
		// vr_fmt_same = ((s > 50) && (fabs(s - vr_fmt_last) < 0.5)) ? vr_fmt_same + 1 : 0;
		t0 = s > 50.0f;
		if (QI(t0))
		{
			t1 = qbi::fabs(s - G->vr_fmt_last) < 0.5f;
		}
		if (t0 && t1)
		{
			ternary = G->vr_fmt_same + 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_fmt_same = ternary;
		// vr_fmt_last = s;
		G->vr_fmt_last = s;
		// if(vr_fmt_same >= 24)
		if (G->vr_fmt_same >= 24.0f)
		{
			// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED) ? 1 : 0, p.headpos_z - p.absmin_z));
			if (!((!(float)((int)E(p)->vrbits0 & (int)8388608.0f)) != 0.0f))
			{
				ternary_77503 = 1.0f;
			}
			else
			{
				ternary_77503 = 0.0f;
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60766, "flatmove: speed %.1f crouched %g eye %.1f\n"), s, ternary_77503, E(p)->headpos.z - E(p)->absmin.z));
			// VR_FMT_End();
			qc::VR_FMT_End();
		}
		// return;
		return;
	}
	// if(ask == 2)
	if (ask == 2.0f)
	{
		// if(vr_fmt_n >= 36)
		if (G->vr_fmt_n >= 36.0f)
		{
			// vector d = p.origin - vr_fmt_from;
			d = E(p)->origin - G->vr_fmt_from;
			// bprint(sprintf("flatmove: swim dz %.1f dxy %.1f waterlevel %g\n", d_z, vlen([d_x, d_y, 0]), p.waterlevel));
			v0.x = d.x;
			v0.y = d.y;
			v0.z = 0.0f;
			F(OFS_RETURN) = qbi::vlen(v0);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60767, "flatmove: swim dz %.1f dxy %.1f waterlevel %g\n"), d.z, F(OFS_RETURN), E(p)->waterlevel));
			// VR_FMT_End();
			qc::VR_FMT_End();
		}
		// return;
		return;
	}
	// if(ask == 3)
	if (ask == 3.0f)
	{
		// if(p.flags & FL_WATERJUMP)
		if ((float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// vr_fmt_jumped = 1;
			G->vr_fmt_jumped = 1.0f;
		}
		// if(p.waterlevel == 0 && (p.flags & FL_ONGROUND))
		t0 = E(p)->waterlevel == 0.0f;
		if (QI(t0))
		{
			t3 = (float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
		}
		if (t0 && t3)
		{
			// bprint(sprintf("flatmove: out z %.1f waterjumped %g\n", p.origin_z, vr_fmt_jumped));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60768, "flatmove: out z %.1f waterjumped %g\n"), E(p)->origin.z, G->vr_fmt_jumped));
			// VR_FMT_End();
			qc::VR_FMT_End();
		}
		// return;
		return;
	}
	// if(ask == 4)
	if (ask == 4.0f)
	{
		// float feet = p.origin_z + p.mins_z;
		feet = E(p)->origin.z + E(p)->mins.z;
		// float eye = p.headpos == '0 0 0' ? 0 : p.headpos_z - feet;
		if (qveq(E(p)->headpos, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			ternary_77509 = 0.0f;
		}
		else
		{
			ternary_77509 = E(p)->headpos.z - feet;
		}
		eye = ternary_77509;
		// vr_fmt_same = (fabs(eye - vr_fmt_last) < 0.1) ? vr_fmt_same + 1 : 0;
		t0 = qbi::fabs(eye - G->vr_fmt_last) < 0.100000001f;
		if (QI(t0))
		{
			ternary_77510 = G->vr_fmt_same + 1.0f;
		}
		else
		{
			ternary_77510 = 0.0f;
		}
		G->vr_fmt_same = ternary_77510;
		// vr_fmt_last = eye;
		G->vr_fmt_last = eye;
		// if(vr_fmt_same >= 12)
		if (G->vr_fmt_same >= 12.0f)
		{
			// float roof = 100;
			roof = 100.0f;
			// for(float k = 0; k < 5; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(k < 5.0f)) break;
				// vector at = [p.origin_x, p.origin_y, feet + 1];
				v0.x = E(p)->origin.x;
				v0.y = E(p)->origin.y;
				v0.z = feet + 1.0f;
				at = v0;
				// if(k > 0)
				if (k > 0.0f)
				{
					// at_x += ((k == 1) || (k == 2)) ? (p.mins_x + 1) : (p.maxs_x - 1);
					if ((k == 1.0f) || (k == 2.0f))
					{
						ternary_77516 = E(p)->mins.x + 1.0f;
					}
					else
					{
						ternary_77516 = E(p)->maxs.x - 1.0f;
					}
					at.x = at.x + ternary_77516;
					// at_y += ((k == 1) || (k == 3)) ? (p.mins_y + 1) : (p.maxs_y - 1);
					if ((k == 1.0f) || (k == 3.0f))
					{
						ternary_77517 = E(p)->mins.y + 1.0f;
					}
					else
					{
						ternary_77517 = E(p)->maxs.y - 1.0f;
					}
					at.y = at.y + ternary_77517;
				}
				// traceline(at, at + '0 0 99', TRUE, p);
				QBUILTIN(qb::traceline, at, at + glm::vec3(0.0f, 0.0f, 99.0f), G->TRUE_, p);
				// roof = min(roof, trace_endpos_z - feet);
				roof = qbi::min_(roof, G->trace_endpos.z - feet);
				// }
				k = k + 1.0f;
			}
			// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED) ? 1 : 0));
			if (!((!(float)((int)E(p)->vrbits0 & (int)8388608.0f)) != 0.0f))
			{
				ternary_77518 = 1.0f;
			}
			else
			{
				ternary_77518 = 0.0f;
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60772, "flatmove: room eye %.1f ceiling %.1f crouched %g\n"), eye, roof, ternary_77518));
			// VR_FMT_End();
			qc::VR_FMT_End();
		}
		// return;
		return;
	}
	// bprint(sprintf("flatmove: no mode %g (1 speed, 2 swim, 3 out of the water, 4 eyes under a ceiling, 8 deep water, 9 ledges)\n", ask));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(60773, "flatmove: no mode %g (1 speed, 2 swim, 3 out of the water, 4..."), ask));
	// VR_FMT_End();
	qc::VR_FMT_End();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FMT_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_FMT_End ();
	QCPP_DONEG();
}
void VR_FMT_Ledge ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FMT_Ledge (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_FMT_ScanRow ()
{
	float *const qg = qcvm->globals;
	qc::VR_FMT_ScanRow (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FMT_DeepRow ()
{
	float *const qg = qcvm->globals;
	qc::VR_FMT_DeepRow (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatMoveTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatMoveTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
