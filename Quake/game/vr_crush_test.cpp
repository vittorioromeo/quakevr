// vr_crush_test.cpp -- the game code of QuakeC's vr_crush_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "gview/vr_crush_test.h"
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
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_CST_Mover = 20878;
constexpr int VR_CST_Put = 20879;
constexpr int VR_CST_Move = 20880;
constexpr int VR_CST_Park = 20881;
constexpr int VR_CST_ParkAll = 20882;
constexpr int VR_CST_Name = 20883;
constexpr int VR_CST_Spot = 20884;
constexpr int VR_CST_InBox = 20885;
constexpr int VR_CST_Clear = 20886;
constexpr int VR_CST_Across = 20887;
constexpr int VR_CST_Forearm = 20888;
constexpr int VR_CST_Finish = 20889;
constexpr int VR_CST_Next = 20890;
constexpr int VR_CST_Spawn = 20891;
constexpr int VR_CST_Begin = 20892;
constexpr int VR_CST_Again = 20893;
constexpr int VR_CST_Doors = 20894;
constexpr int VR_CST_Judge = 20895;
constexpr int VR_CrushTest_Frame = 20896;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm arm {72674}; // "arm"
constexpr game::StrImm crush_big {72670}; // "crush_big"
constexpr game::StrImm crush_lift {72673}; // "crush_lift"
constexpr game::StrImm crush_pair_a {72671}; // "crush_pair_a"
constexpr game::StrImm crush_pair_b {72672}; // "crush_pair_b"
constexpr game::StrImm crush_small {72669}; // "crush_small"
constexpr game::StrImm crushtest {72682}; // "crushtest"
constexpr game::StrImm crushtest_part_g_lies_under_the {72680}; // "crushtest: part %g lies under the doors\n"
constexpr game::StrImm crushtest_s_doors_moving_body_at {72689}; // "crushtest: %s: doors moving (body at %v, joint %g)\n"
constexpr game::StrImm crushtest_s_g_crushes_bones_cut {72690}; // "crushtest: %s: %g crushes, bones cut %g, gibbed %g, headl..."
constexpr game::StrImm crushtest_s_grunt_g_lies_with {72684}; // "crushtest: %s: grunt %g lies with the piece too near the ..."
constexpr game::StrImm double_door {72678}; // "double door"
constexpr game::StrImm func_wall {64033}; // "func_wall"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm lift {72677}; // "lift"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm near_miss {72676}; // "near miss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_a_grunt_lying_with_the {72685}; // "%s: a grunt lying with the piece clear of the rest of it ..."
constexpr game::StrImm s_a_grunt_spawned {72681}; // "%s: a grunt spawned"
constexpr game::StrImm s_beheaded_no_gib {72692}; // "%s: beheaded, no gib"
constexpr game::StrImm s_gibbed {72693}; // "%s: gibbed"
constexpr game::StrImm s_nothing_crushed {72694}; // "%s: nothing crushed"
constexpr game::StrImm s_the_body_carried_up_0f {72695}; // "%s: the body carried up (%.0f units)"
constexpr game::StrImm s_the_forearm_s_arm_cut {72691}; // "%s: the forearm's arm cut (bones %g of %g), nothing else,..."
constexpr game::StrImm s_timed_out_in_state_g {58976}; // "%s: timed out in state %g"
constexpr game::StrImm the_map_s_movers_map_vrcrush {72683}; // "the map's movers (map vrcrush)"
constexpr game::StrImm vr_crush_test {51795}; // "vr_crush_test"
constexpr game::StrImm whole_body {72675}; // "whole body"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_crush_test.qc:31
Ent VR_CST_Mover (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Mover);
	// return find(world, targetname, xName);
	return bi::find (G->world, fld::targetname, xName);
}

// vr_crush_test.qc:37
void VR_CST_Put (Ent m, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Put);
	glm::vec3 c;
	// vector c = (m.mins + m.maxs) * 0.5;
	c = (E (m)->mins + E (m)->maxs) * 0.5f;
	// c_z = m.mins_z;
	c.z = E (m)->mins.z;
	// m.velocity = '0 0 0';
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.think = SUB_Null;
	m.set (&qfields::think, G->SUB_Null);
	// m.nextthink = 0;
	m.set (&qfields::nextthink, 0.0f);
	// setorigin(m, xAt - c);
	bi::setorigin (m, xAt - c);
	// };
}

// vr_crush_test.qc:48
void VR_CST_Move (Ent m, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Move);
	glm::vec3 c;
	// vector c = (m.mins + m.maxs) * 0.5;
	c = (E (m)->mins + E (m)->maxs) * 0.5f;
	// c_z = m.mins_z;
	c.z = E (m)->mins.z;
	// entity oldSelf = self;
	// self = m;
	const SelfScope selfScope (m);
	// SUB_CalcMove(xTo - c, 100, SUB_Null);
	qc::SUB_CalcMove (game::self (), xTo - c, 100.0f, G->SUB_Null);
	// self = oldSelf;
	// };
}

// vr_crush_test.qc:58
void VR_CST_Park (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Park);
	// m.velocity = '0 0 0';
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.think = SUB_Null;
	m.set (&qfields::think, G->SUB_Null);
	// m.nextthink = 0;
	m.set (&qfields::nextthink, 0.0f);
	// setorigin(m, '0 0 0');
	bi::setorigin (m, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_crush_test.qc:66
void VR_CST_ParkAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_ParkAll);
	// VR_CST_Park(VR_CST_Mover("crush_small"));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_small).bits ())));
	// VR_CST_Park(VR_CST_Mover("crush_big"));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_big).bits ())));
	// VR_CST_Park(VR_CST_Mover("crush_pair_a"));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_pair_a).bits ())));
	// VR_CST_Park(VR_CST_Mover("crush_pair_b"));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_pair_b).bits ())));
	// VR_CST_Park(VR_CST_Mover("crush_lift"));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_lift).bits ())));
	// };
}

// vr_crush_test.qc:75
Str VR_CST_Name (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Name);
	// if(xCase == 1) { return "arm"; }
	if (xCase == 1.0f)
	{
		return qstr::arm;
	}
	// if(xCase == 2) { return "head"; }
	if (xCase == 2.0f)
	{
		return qstr::head;
	}
	// if(xCase == 3) { return "whole body"; }
	if (xCase == 3.0f)
	{
		return qstr::whole_body;
	}
	// if(xCase == 4) { return "near miss"; }
	if (xCase == 4.0f)
	{
		return qstr::near_miss;
	}
	// if(xCase == 5) { return "lift"; }
	if (xCase == 5.0f)
	{
		return qstr::lift;
	}
	// return "double door";
	return qstr::double_door;
}

// vr_crush_test.qc:86
glm::vec3 VR_CST_Spot (float xCase)
{
	const FnFrame frame (fnum::VR_CST_Spot);
	// return '1 0 0' * (-640 + 256 * (xCase - 1));
	return glm::vec3 (1.0f, 0.0f, 0.0f) * (-640.0f + (256.0f * (xCase - 1.0f)));
}

// vr_crush_test.qc:96
float VR_CST_InBox (glm::vec3 xAt, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_InBox);
	float t1 = F (87690); // (read before written on a path: the VM's slot)
	float t0;
	// return (xAt_x >= xLo_x - VR_CST_GIRTH) && (xAt_x <= xHi_x + VR_CST_GIRTH) && (xAt_y >= xLo_y - VR_CST_GIRTH) &&
	t0 = xAt.x >= (xLo.x - G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (QI (t0))
	{
		t1 = xAt.x <= (xHi.x + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = xAt.y >= (xLo.y - G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (xAt_y <= xHi_y + VR_CST_GIRTH);
		t1 = xAt.y <= (xHi.y + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	return t0 && t1;
}

// vr_crush_test.qc:102
float VR_CST_Clear (Ent g_, glm::vec3 xLo, glm::vec3 xHi, float xAllowed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Clear);
	float b, t0;
	bool t1;
	// for(float b = 0; b < 20; b++)
	b = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b < 20.0f))
			break;
		// if(xAllowed & VR_Limb_Bit(b))
		t0 = (float)((int)xAllowed & (int)qc::VR_Limb_Bit (b));
		if (t0 != 0.0f)
		{
			// continue;
			// if(VR_CST_InBox(ragdollpoint(g, b, '0 0 0', 2), xLo, xHi) || (b > 0 && VR_CST_InBox(ragdollcut(g, 4, b), xLo, xHi)))
		}
		else
		{
			t0 = qc::VR_CST_InBox (bi::ragdollpoint (g_, b, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f), xLo, xHi);
			t1 = t0 != 0.0f;
			if (!t1)
			{
				t1 = b > 0.0f && qc::VR_CST_InBox (bi::ragdollcut (g_, 4.0f, b), xLo, xHi);
			}
			if (t0 || t1)
			{
				// VR_Test_Print(sprintf("crushtest: part %g lies under the doors\n", b));
				qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::crushtest_part_g_lies_under_the, b).bits ())));
				// return FALSE;
				return 0.0f;
			}
			// }
		}
		b = b + 1.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_crush_test.qc:122
glm::vec3 VR_CST_Across (Ent g_, float j)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Across);
	float t0;
	glm::vec3 along, ternary, v0;
	// vector along = ragdollpoint(g, j + 1, '0 0 0', 2) - ragdollpoint(g, j, '0 0 0', 2);
	v0 = bi::ragdollpoint (g_, j + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	along = v0 - bi::ragdollpoint (g_, j, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	// return (fabs(along_x) < fabs(along_y)) ? '1 0 0' : '0 1 0';
	t0 = qbi::fabs (along.x);
	t0 = t0 < qbi::fabs (along.y);
	if (QI (t0))
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
		return ternary;
	}
	ternary = glm::vec3 (0.0f, 1.0f, 0.0f);
	return ternary;
}

// vr_crush_test.qc:130
float VR_CST_Forearm (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Forearm);
	float j, t0;
	glm::vec3 at, half, side, v0, v1;
	// for(float j = 7; j <= 11; j = j + 4)
	j = 7.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j <= 11.0f))
			break;
		// if(ragdolllimbs(g, 5, j) != j - 1)
		if (bi::ragdolllimbs (g_, 5.0f, j) != (j - 1.0f))
		{
			// continue;
			// vector at = ragdollpoint(g, j + 1, '0 0 0', 2);
		}
		else
		{
			at = bi::ragdollpoint (g_, j + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
			// vector half = '8 8 0';
			half = glm::vec3 (8.0f, 8.0f, 0.0f);
			// if(vr_cst_case == 6)
			if (G->vr_cst_case == 6.0f)
			{
				// vector side = VR_CST_Across(g, j);
				side = qc::VR_CST_Across (g_, j);
				// half = side * 10 + ('1 1 0' - side) * 8; // (between the two slabs' inner faces as they start)
				half = (side * 10.0f) + ((glm::vec3 (1.0f, 1.0f, 0.0f) - side) * 8.0f);
			}
			// at_z = 0;
			at.z = 0.0f;
			// if(VR_CST_Clear(g, at - half - '0 0 2', at + half + '0 0 48', VR_Limb_Bit(j) | VR_Limb_Bit(j + 1) | VR_Limb_Bit(VR_CST_WEAPON)))
			v0 = (at - half) - glm::vec3 (0.0f, 0.0f, 2.0f);
			v1 = (at + half) + glm::vec3 (0.0f, 0.0f, 48.0f);
			t0 = qc::VR_Limb_Bit (j);
			t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit (j + 1.0f));
			t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit (G->ad_OGREFISH_FISHING));
			t0 = qc::VR_CST_Clear (g_, v0, v1, t0) != 0.0f;
			if (QI (t0))
			{
				// return j;
				return j;
			}
			// }
		}
		j = j + 4.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_crush_test.qc:154
void VR_CST_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Finish);
	// VR_CST_ParkAll();
	qc::VR_CST_ParkAll ();
	// vr_cst_state = 0;
	G->vr_cst_state = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_crush_test.qc:164
void VR_CST_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Next);
	// vr_cst_case = vr_cst_case + 1;
	G->vr_cst_case = G->vr_cst_case + 1.0f;
	// if(vr_cst_case > vr_cst_last)
	if (G->vr_cst_case > G->vr_cst_last)
	{
		// VR_CST_Finish();
		qc::VR_CST_Finish ();
		// return;
		return;
	}
	// vr_cst_tries = 0;
	G->vr_cst_tries = 0.0f;
	// VR_CST_Spawn(FALSE);
	qc::VR_CST_Spawn (G->cVR_OffHand);
	// };
}

// vr_crush_test.qc:176
void VR_CST_Spawn (float xAgain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Spawn);
	int p;
	glm::vec3 spot;
	// if(xAgain && vr_cst_g)
	if (xAgain && G->vr_cst_g.bits ())
	{
		// remove(vr_cst_g);
		bi::remove (G->vr_cst_g);
	}
	// vr_cst_tries = vr_cst_tries + 1;
	G->vr_cst_tries = G->vr_cst_tries + 1.0f;
	// VR_CST_ParkAll();
	qc::VR_CST_ParkAll ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// vector spot = VR_CST_Spot(vr_cst_case);
	spot = qc::VR_CST_Spot (G->vr_cst_case);
	// if(vr_cst_case == 5)
	if (G->vr_cst_case == 5.0f)
	{
		// VR_CST_Put(VR_CST_Mover("crush_lift"), spot);
		qc::VR_CST_Put (Ent (QI (qc::VR_CST_Mover (qstr::crush_lift).bits ())), spot);
		// spot_z = 16;
		spot.z = 16.0f;
	}
	// vr_cst_g = VR_Test_Spawn(p, 0, spot + '0 0 24', 90);
	G->vr_cst_g = qc::VR_Test_Spawn (Ent (p), 0.0f, spot + glm::vec3 (0.0f, 0.0f, 24.0f), 90.0f);
	// vr_cst_state = 1;
	G->vr_cst_state = 1.0f;
	// vr_cst_frames = 0;
	G->vr_cst_frames = 0.0f;
	// vr_cst_still = 0;
	G->vr_cst_still = 0.0f;
	// if(vr_cst_g == world)
	if (G->vr_cst_g == G->world)
	{
		// VR_Test_Check(FALSE, sprintf("%s: a grunt spawned", VR_CST_Name(vr_cst_case)));
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		bi::sprintf (qstr::s_a_grunt_spawned, F (OFS_RETURN));
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_CST_Next();
		qc::VR_CST_Next ();
	}
	// };
}

// vr_crush_test.qc:202
void VR_CST_Begin (Ent, float xFirst, float xLast)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Begin);
	// VR_Test_Begin("crushtest");
	qc::VR_Test_Begin (qstr::crushtest);
	// if(!VR_CST_Mover("crush_small") || !VR_CST_Mover("crush_lift"))
	if (QCPP_ENOT (qc::VR_CST_Mover (qstr::crush_small)) || QCPP_ENOT (qc::VR_CST_Mover (qstr::crush_lift)))
	{
		// VR_Test_Check(FALSE, "the map's movers (map vrcrush)");
		qc::VR_Test_Check (G->cVR_OffHand, qstr::the_map_s_movers_map_vrcrush);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// vr_cst_case = xFirst - 1;
	G->vr_cst_case = xFirst - 1.0f;
	// vr_cst_last = xLast;
	G->vr_cst_last = xLast;
	// VR_CST_Next();
	qc::VR_CST_Next ();
	// };
}

// vr_crush_test.qc:217
void VR_CST_Again ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Again);
	// VR_Test_Print(sprintf("crushtest: %s: grunt %g lies with the piece too near the rest of it: another\n", VR_CST_Name(vr_cst_case),
	I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
	// vr_cst_tries));
	qc::VR_Test_Print (
	    Str (QI (bi::sprintf (qstr::crushtest_s_grunt_g_lies_with, F (OFS_RETURN), G->vr_cst_tries).bits ())));
	// if(vr_cst_tries >= 12)
	if (G->vr_cst_tries >= 12.0f)
	{
		// VR_Test_Check(FALSE, sprintf("%s: a grunt lying with the piece clear of the rest of it (12 tries)", VR_CST_Name(vr_cst_case)));
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		bi::sprintf (qstr::s_a_grunt_lying_with_the, F (OFS_RETURN));
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_CST_Next();
		qc::VR_CST_Next ();
		// return;
		return;
	}
	// VR_CST_Spawn(TRUE);
	qc::VR_CST_Spawn (G->TRUE_);
	// };
}

// vr_crush_test.qc:231
void VR_CST_Doors ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Doors);
	float t0;
	int g_, s, a, b, h, w;
	glm::vec3 at, side, base, out, lo, v0;
	// entity g = vr_cst_g;
	g_ = G->vr_cst_g.ofs ();
	// vr_cst_cut0 = ragdolllimbs(g, 2);
	G->vr_cst_cut0 = bi::ragdolllimbs (Ent (g_), 2.0f);
	// vr_cst_calls0 = vr_crush_calls;
	G->vr_cst_calls0 = G->vr_crush_calls;
	// vr_cst_gibs0 = vr_crush_gibs;
	G->vr_cst_gibs0 = G->vr_crush_gibs;
	// vr_cst_z0 = g.origin_z;
	G->vr_cst_z0 = E (g_)->origin.z;
	// vr_cst_joint = -1;
	G->vr_cst_joint = -1.0f;
	// if(vr_cst_case == 1 || vr_cst_case == 6)
	if ((G->vr_cst_case == 1.0f) || (G->vr_cst_case == 6.0f))
	{
		// vr_cst_joint = VR_CST_Forearm(g);
		G->vr_cst_joint = qc::VR_CST_Forearm (Ent (g_));
		// if(vr_cst_joint < 0)
		if (G->vr_cst_joint < 0.0f)
		{
			// VR_CST_Again();
			qc::VR_CST_Again ();
			// return;
			return;
		}
		// vr_cst_arm = ragdolllimbs(g, 4, vr_cst_joint - 1); // (the whole arm from its shoulder, before the cut)
		G->vr_cst_arm = bi::ragdolllimbs (Ent (g_), 4.0f, G->vr_cst_joint - 1.0f);
		// at = ragdollpoint(g, vr_cst_joint + 1, '0 0 0', 2); // (its hand: the arm's end, clear of the body)
		at = bi::ragdollpoint (Ent (g_), G->vr_cst_joint + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		// if(vr_cst_case == 1)
		if (G->vr_cst_case == 1.0f)
		{
			// entity s = VR_CST_Mover("crush_small");
			s = qc::VR_CST_Mover (qstr::crush_small).ofs ();
			// VR_CST_Put(s, at + '0 0 40');
			qc::VR_CST_Put (Ent (s), at + glm::vec3 (0.0f, 0.0f, 40.0f));
			// VR_CST_Move(s, at - '0 0 1' * (at_z - 1));
			qc::VR_CST_Move (Ent (s), at - (glm::vec3 (0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
			// else
			// vector side = VR_CST_Across(g, vr_cst_joint);
		}
		else
		{
			side = qc::VR_CST_Across (Ent (g_), G->vr_cst_joint);
			// entity a = VR_CST_Mover("crush_pair_a");
			a = qc::VR_CST_Mover (qstr::crush_pair_a).ofs ();
			// entity b = VR_CST_Mover("crush_pair_b");
			b = qc::VR_CST_Mover (qstr::crush_pair_b).ofs ();
			// vector base = at;
			base = at;
			// base_z = 1;
			base.z = 1.0f;
			// VR_CST_Put(a, base - side * 18);
			qc::VR_CST_Put (Ent (a), base - (side * 18.0f));
			// VR_CST_Put(b, base + side * 18);
			qc::VR_CST_Put (Ent (b), base + (side * 18.0f));
			// VR_CST_Move(a, base - side * 8.5);
			qc::VR_CST_Move (Ent (a), base - (side * 8.5f));
			// VR_CST_Move(b, base + side * 8.5);
			qc::VR_CST_Move (Ent (b), base + (side * 8.5f));
			// else if(vr_cst_case == 2)
		}
	}
	else if (G->vr_cst_case == 2.0f)
	{
		// at = ragdollpoint(g, ragdolllimbs(g, 3), '0 0 0', 2);
		at = bi::ragdollpoint (Ent (g_), bi::ragdolllimbs (Ent (g_), 3.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		// vector out = at - g.origin; // (from its pelvis out through its head: the block's middle 5 units past the head's,
		out = at - E (g_)->origin;
		// out_z = 0;                  // clear of its chest)
		out.z = 0.0f;
		// at = at + normalize(out) * 5;
		v0 = qbi::normalize (out) * 5.0f;
		at = at + v0;
		// vector lo = at - '8 8 0';
		lo = at - glm::vec3 (8.0f, 8.0f, 0.0f);
		// lo_z = -2;
		lo.z = -2.0f;
		// if(!VR_CST_Clear(g, lo, at + '8 8 48', VR_Limb_Bit(3) | VR_Limb_Bit(4))) // (its head, or its neck: the head's cut)
		v0 = at + glm::vec3 (8.0f, 8.0f, 48.0f);
		t0 = qc::VR_Limb_Bit (3.0f);
		t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit (4.0f));
		t0 = qc::VR_CST_Clear (Ent (g_), lo, v0, t0);
		if (!QI (t0))
		{
			// VR_CST_Again();
			qc::VR_CST_Again ();
			// return;
			return;
		}
		// entity h = VR_CST_Mover("crush_small");
		h = qc::VR_CST_Mover (qstr::crush_small).ofs ();
		// VR_CST_Put(h, at + '0 0 40');
		qc::VR_CST_Put (Ent (h), at + glm::vec3 (0.0f, 0.0f, 40.0f));
		// VR_CST_Move(h, at - '0 0 1' * (at_z - 1));
		qc::VR_CST_Move (Ent (h), at - (glm::vec3 (0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
		// else if(vr_cst_case == 3 || vr_cst_case == 4)
	}
	else if ((G->vr_cst_case == 3.0f) || (G->vr_cst_case == 4.0f))
	{
		// entity w = VR_CST_Mover("crush_big");
		w = qc::VR_CST_Mover (qstr::crush_big).ofs ();
		// at = (g.absmin + g.absmax) * 0.5;
		at = (E (g_)->absmin + E (g_)->absmax) * 0.5f;
		// if(vr_cst_case == 4)
		if (G->vr_cst_case == 4.0f)
		{
			// at_x = g.absmax_x + 24 + (w.maxs_x - w.mins_x) * 0.5; // (its near edge 24 units off the body's box)
			at.x = (E (g_)->absmax.x + 24.0f) + ((E (w)->maxs.x - E (w)->mins.x) * 0.5f);
		}
		// at_z = 1;
		at.z = 1.0f;
		// VR_CST_Put(w, at + '0 0 64');
		qc::VR_CST_Put (Ent (w), at + glm::vec3 (0.0f, 0.0f, 64.0f));
		// VR_CST_Move(w, at);
		qc::VR_CST_Move (Ent (w), at);
		// else
		// VR_CST_Move(VR_CST_Mover("crush_lift"), VR_CST_Spot(5) + '0 0 96');
	}
	else
	{
		t0 = qc::VR_CST_Mover (qstr::crush_lift).bits ();
		v0 = qc::VR_CST_Spot (5.0f) + glm::vec3 (0.0f, 0.0f, 96.0f);
		qc::VR_CST_Move (Ent (QI (t0)), v0);
		// VR_Test_Print(sprintf("crushtest: %s: doors moving (body at %v, joint %g)\n", VR_CST_Name(vr_cst_case), g.origin, vr_cst_joint));
	}
	I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::crushtest_s_doors_moving_body_at, F (OFS_RETURN), E (g_)->origin, G->vr_cst_joint).bits ())));
	// vr_cst_state = 3;
	G->vr_cst_state = 3.0f;
	// vr_cst_frames = 0;
	G->vr_cst_frames = 0.0f;
	// };
}

// vr_crush_test.qc:310
void VR_CST_Judge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Judge);
	float cut, gibbed, calls, arm, t0, t1;
	int g_, n;
	// entity g = vr_cst_g;
	g_ = G->vr_cst_g.ofs ();
	// string n = VR_CST_Name(vr_cst_case);
	n = qc::VR_CST_Name (G->vr_cst_case).id ();
	// float cut = ragdolllimbs(g, 2) - (ragdolllimbs(g, 2) & vr_cst_cut0);
	t0 = bi::ragdolllimbs (Ent (g_), 2.0f);
	bi::ragdolllimbs (Ent (g_), 2.0f);
	cut = t0 - (float)((int)F (OFS_RETURN) & (int)G->vr_cst_cut0);
	// float gibbed = vr_crush_gibs > vr_cst_gibs0;
	gibbed = G->vr_crush_gibs > G->vr_cst_gibs0;
	// float calls = vr_crush_calls - vr_cst_calls0;
	calls = G->vr_crush_calls - G->vr_cst_calls0;
	// cut, gibbed, g.vr_headless, g.origin_z, vr_cst_z0));
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::crushtest_s_g_crushes_bones_cut, n, calls, cut, gibbed, E (g_)->vr_headless, E (g_)->origin.z, G->vr_cst_z0)
	        .bits ())));
	// if(vr_cst_case == 1 || vr_cst_case == 6)
	t1 = G->vr_cst_case == 6.0f;
	if ((G->vr_cst_case == 1.0f) || t1)
	{
		// float arm = vr_cst_arm;
		arm = G->vr_cst_arm;
		// VR_Test_Check((cut != 0) && ((cut & arm) == cut) && !gibbed && !g.vr_headless,
		t0 = cut != 0.0f && (float)((int)cut & (int)arm) == cut;
		t1 = !gibbed;
		t0 = (t0 && t1) && !E (g_)->vr_headless;
		// sprintf("%s: the forearm's arm cut (bones %g of %g), nothing else, no gib", n, cut, arm));
		bi::sprintf (qstr::s_the_forearm_s_arm_cut, n, cut, arm);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// else if(vr_cst_case == 2)
	}
	else if (G->vr_cst_case == 2.0f)
	{
		// VR_Test_Check(g.vr_headless && !gibbed, sprintf("%s: beheaded, no gib", n));
		t0 = E (g_)->vr_headless;
		t0 = t0 && (!gibbed);
		bi::sprintf (qstr::s_beheaded_no_gib, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// else if(vr_cst_case == 3)
	}
	else if (G->vr_cst_case == 3.0f)
	{
		// VR_Test_Check(gibbed, sprintf("%s: gibbed", n));
		bi::sprintf (qstr::s_gibbed, n);
		qc::VR_Test_Check (gibbed, Str (QI (F (OFS_RETURN))));
		// else if(vr_cst_case == 4)
	}
	else if (G->vr_cst_case == 4.0f)
	{
		// VR_Test_Check((calls == 0) && (cut == 0) && !gibbed, sprintf("%s: nothing crushed", n));
		t0 = (calls == 0.0f) && (cut == 0.0f);
		t0 = t0 && (!gibbed);
		bi::sprintf (qstr::s_nothing_crushed, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// else
		// VR_Test_Check((calls == 0) && (cut == 0) && !gibbed, sprintf("%s: nothing crushed", n));
	}
	else
	{
		t0 = (calls == 0.0f) && (cut == 0.0f);
		t0 = t0 && (!gibbed);
		bi::sprintf (qstr::s_nothing_crushed, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(g.origin_z > vr_cst_z0 + 60, sprintf("%s: the body carried up (%.0f units)", n, g.origin_z - vr_cst_z0));
		t0 = E (g_)->origin.z > (G->vr_cst_z0 + 60.0f);
		bi::sprintf (qstr::s_the_body_carried_up_0f, n, E (g_)->origin.z - G->vr_cst_z0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(!gibbed && g)
	}
	if ((!gibbed) && QF (g_))
	{
		// remove(g);
		bi::remove (Ent (g_));
	}
	// VR_CST_Next();
	qc::VR_CST_Next ();
	// };
}

// vr_crush_test.qc:349
void VR_CrushTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrushTest_Frame);
	float t2 = F (87690); // (read before written on a path: the VM's slot)
	float t3 = F (87691); // (read before written on a path: the VM's slot)
	float req, ternary, moving, ternary_77510, t1;
	int p, e;
	glm::vec3 spot, m;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(vr_cst_state == 0)
	if (G->vr_cst_state == 0.0f)
	{
		// float req = cvar_hget(cvarh_vr_crush_test);
		req = qbi::cvar_hget (G->cvarh_vr_crush_test);
		// if(!req || !p)
		if ((!req) || QCPP_ENOT (p))
		{
			// return;
			return;
		}
		// cvar_set("vr_crush_test", "0");
		bi::cvar_set (qstr::vr_crush_test, qstr::n0);
		// if(req == 1)
		if (req == 1.0f)
		{
			// VR_CST_Begin(p, 1, 6);
			qc::VR_CST_Begin (Ent (p), 1.0f, 6.0f);
			// return;
			return;
		}
		// else if(req >= 2 && req <= 7)
		if ((req >= 2.0f) && (req <= 7.0f))
		{
			// VR_CST_Begin(p, req - 1, req - 1);
			qc::VR_CST_Begin (Ent (p), req - 1.0f, req - 1.0f);
		}
		// return;
		return;
	}
	// vr_cst_frames = vr_cst_frames + 1;
	G->vr_cst_frames = G->vr_cst_frames + 1.0f;
	// if(vr_cst_frames > VR_CST_GIVEUP)
	if (G->vr_cst_frames > G->VR_SLT_GIVEUP_)
	{
		// VR_Test_Check(FALSE, sprintf("%s: timed out in state %g", VR_CST_Name(vr_cst_case), vr_cst_state));
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		bi::sprintf (qstr::s_timed_out_in_state_g, F (OFS_RETURN), G->vr_cst_state);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_CST_Next();
		qc::VR_CST_Next ();
		// return;
		return;
	}
	// if(vr_cst_state == 1)
	if (G->vr_cst_state == 1.0f)
	{
		// if(vr_cst_frames < 10)
		if (G->vr_cst_frames < 10.0f)
		{
			// return; // (its spawn done: its health set as it starts)
			return;
		}
		// vector spot = VR_CST_Spot(vr_cst_case) + '0 0 24'; // (put back on its spot: it may have stepped off; the lift's: on it)
		spot = qc::VR_CST_Spot (G->vr_cst_case) + glm::vec3 (0.0f, 0.0f, 24.0f);
		// if(vr_cst_case == 5)
		if (G->vr_cst_case == 5.0f)
		{
			// spot_z = spot_z + 16;
			spot.z = spot.z + 16.0f;
		}
		// vr_cst_g.velocity = '0 0 0';
		G->vr_cst_g.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(vr_cst_g, spot);
		bi::setorigin (G->vr_cst_g, spot);
		// T_Damage(vr_cst_g, vr_cst_g, p, vr_cst_g.health + 1); // (no knock: it dies where it is put)
		qc::T_Damage (G->vr_cst_g, G->vr_cst_g, Ent (p), E (G->vr_cst_g)->health + 1.0f);
		// vr_cst_state = 2;
		G->vr_cst_state = 2.0f;
		// vr_cst_frames = 0;
		G->vr_cst_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_cst_state == 2)
	if (G->vr_cst_state == 2.0f)
	{
		// vector m = (vr_cst_g.absmin + vr_cst_g.absmax) * 0.5;
		m = (E (G->vr_cst_g)->absmin + E (G->vr_cst_g)->absmax) * 0.5f;
		// vr_cst_still = (vlen(m - vr_cst_mid) < 0.6) ? vr_cst_still + 1 : 0;
		t1 = qbi::vlen (m - G->vr_cst_mid) < 0.600000024f;
		if (QI (t1))
		{
			ternary = G->vr_cst_still + 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_cst_still = ternary;
		// vr_cst_mid = m;
		G->vr_cst_mid = m;
		// if(isragdoll(vr_cst_g) && (vr_cst_still >= 36))
		t1 = bi::isragdoll (G->vr_cst_g);
		if (t1 && (G->vr_cst_still >= 36.0f))
		{
			// VR_CST_Doors();
			qc::VR_CST_Doors ();
		}
		// return;
		return;
	}
	// if(vr_cst_state == 3)
	if (G->vr_cst_state == 3.0f)
	{
		// float moving = FALSE;
		moving = 0.0f;
		// for(entity e = find(world, classname, "func_wall"); e; e = find(e, classname, "func_wall"))
		e = bi::find (G->world, fld::classname, qstr::func_wall).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.velocity != '0 0 0')
			if (qvne (E (e)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// moving = TRUE;
				moving = G->TRUE_;
			}
			// }
			e = bi::find (Ent (e), fld::classname, qstr::func_wall).ofs ();
		}
		// if(vr_crush_gibs != vr_cst_gibs0)
		if (G->vr_crush_gibs != G->vr_cst_gibs0)
		{
			// VR_CST_Judge();
			qc::VR_CST_Judge ();
			// return;
			return;
		}
		// if((vr_cst_frames < 3) || moving)
		if ((G->vr_cst_frames < 3.0f) || moving)
		{
			// return;
			return;
		}
		// vr_cst_state = 4; // (then a while with the doors shut on it, or resting on the stopped lift)
		G->vr_cst_state = 4.0f;
		// vr_cst_frames = 0;
		G->vr_cst_frames = 0.0f;
		// return;
		return;
	}
	// if((vr_cst_state == 4) && ((vr_crush_gibs != vr_cst_gibs0) || (vr_cst_frames >= ((vr_cst_case == 5) ? 36 : 12))))
	t1 = G->vr_cst_state == 4.0f;
	if (QI (t1))
	{
		t2 = G->vr_crush_gibs != G->vr_cst_gibs0;
		if (!QI (t2))
		{
			if (G->vr_cst_case == 5.0f)
			{
				ternary_77510 = 36.0f;
			}
			else
			{
				ternary_77510 = 12.0f;
			}
			t3 = G->vr_cst_frames >= ternary_77510;
		}
		t2 = t2 || t3;
	}
	if (t1 && t2)
	{
		// VR_CST_Judge();
		qc::VR_CST_Judge ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_CST_Mover ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_CST_Mover (Str (I (OFS_PARM0))).ofs ();
}
void VR_CST_Put ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Put (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_CST_Move ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Move (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_CST_Park ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Park (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_CST_ParkAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_ParkAll ();
	QCPP_DONEG ();
}
void VR_CST_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_CST_Name (F (OFS_PARM0)).id ();
}
void VR_CST_Spot ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_CST_Spot (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_CST_InBox ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_CST_InBox (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_CST_Clear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_CST_Clear (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_CST_Across ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_CST_Across (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_CST_Forearm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_CST_Forearm (Ent (I (OFS_PARM0)));
}
void VR_CST_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Finish ();
	QCPP_DONEG ();
}
void VR_CST_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Next ();
	QCPP_DONEG ();
}
void VR_CST_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Spawn (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_CST_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Begin (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_CST_Again ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Again ();
	QCPP_DONEG ();
}
void VR_CST_Doors ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Doors ();
	QCPP_DONEG ();
}
void VR_CST_Judge ()
{
	float* const qg = qcvm->globals;
	qc::VR_CST_Judge ();
	QCPP_DONEG ();
}
void VR_CrushTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_CrushTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
