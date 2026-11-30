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
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int ragdollpoint = 179;
constexpr int ragdollcut = 181;
constexpr int sprintf = 65;
constexpr int ragdolllimbs = 184;
constexpr int remove = 14;
constexpr int cvar_set = 49;
constexpr int isragdoll = 149;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_crush_test.qc:31
int VR_CST_Mover (int xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Mover, 4);
	// return find(world, targetname, xName);
	return QBUILTINI(qb::find, G->world, fld::targetname, xName);
}

// vr_crush_test.qc:37
void VR_CST_Put (int m, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Put, 15);
	glm::vec3 c;
	// vector c = (m.mins + m.maxs) * 0.5;
	c = (E(m)->mins + E(m)->maxs) * 0.5f;
	// c_z = m.mins_z;
	c.z = E(m)->mins.z;
	// m.velocity = '0 0 0';
	Ent (m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// m.think = SUB_Null;
	Ent (m).set (&qfields::think, G->SUB_Null);
	// m.nextthink = 0;
	Ent (m).set (&qfields::nextthink, 0.0f);
	// setorigin(m, xAt - c);
	QBUILTIN(qb::setorigin, m, xAt - c);
	// };
}

// vr_crush_test.qc:48
void VR_CST_Move (int m, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Move, 11);
	int oldSelf;
	glm::vec3 c;
	// vector c = (m.mins + m.maxs) * 0.5;
	c = (E(m)->mins + E(m)->maxs) * 0.5f;
	// c_z = m.mins_z;
	c.z = E(m)->mins.z;
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = m;
	G->self = Ent (m);
	// SUB_CalcMove(xTo - c, 100, SUB_Null);
	qc::SUB_CalcMove(xTo - c, 100.0f, G->SUB_Null.num ());
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_crush_test.qc:58
void VR_CST_Park (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Park, 9);
	// m.velocity = '0 0 0';
	Ent (m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// m.think = SUB_Null;
	Ent (m).set (&qfields::think, G->SUB_Null);
	// m.nextthink = 0;
	Ent (m).set (&qfields::nextthink, 0.0f);
	// setorigin(m, '0 0 0');
	QBUILTIN(qb::setorigin, m, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// vr_crush_test.qc:66
void VR_CST_ParkAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_ParkAll, 2);
	// VR_CST_Park(VR_CST_Mover("crush_small"));
	I(OFS_PARM0) = QSTR(72669, "crush_small");
	QCPP_CALL(707245, 1, qct::VR_CST_Mover);
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(707247, 1, qct::VR_CST_Park);
	// VR_CST_Park(VR_CST_Mover("crush_big"));
	I(OFS_PARM0) = QSTR(72670, "crush_big");
	QCPP_CALL(707249, 1, qct::VR_CST_Mover);
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(707251, 1, qct::VR_CST_Park);
	// VR_CST_Park(VR_CST_Mover("crush_pair_a"));
	I(OFS_PARM0) = QSTR(72671, "crush_pair_a");
	QCPP_CALL(707253, 1, qct::VR_CST_Mover);
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(707255, 1, qct::VR_CST_Park);
	// VR_CST_Park(VR_CST_Mover("crush_pair_b"));
	I(OFS_PARM0) = QSTR(72672, "crush_pair_b");
	QCPP_CALL(707257, 1, qct::VR_CST_Mover);
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(707259, 1, qct::VR_CST_Park);
	// VR_CST_Park(VR_CST_Mover("crush_lift"));
	I(OFS_PARM0) = QSTR(72673, "crush_lift");
	QCPP_CALL(707261, 1, qct::VR_CST_Mover);
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(707263, 1, qct::VR_CST_Park);
	// };
}

// vr_crush_test.qc:75
int VR_CST_Name (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Name, 2);
	// if(xCase == 1) { return "arm"; }
	if (xCase == 1.0f)
	{
		return QSTR(72674, "arm");
	}
	// if(xCase == 2) { return "head"; }
	if (xCase == 2.0f)
	{
		return QSTR(57789, "head");
	}
	// if(xCase == 3) { return "whole body"; }
	if (xCase == 3.0f)
	{
		return QSTR(72675, "whole body");
	}
	// if(xCase == 4) { return "near miss"; }
	if (xCase == 4.0f)
	{
		return QSTR(72676, "near miss");
	}
	// if(xCase == 5) { return "lift"; }
	if (xCase == 5.0f)
	{
		return QSTR(72677, "lift");
	}
	// return "double door";
	return QSTR(72678, "double door");
}

// vr_crush_test.qc:86
glm::vec3 VR_CST_Spot (float xCase)
{
	const FnFrame frame (fnum::VR_CST_Spot, 5);
	// return '1 0 0' * (-640 + 256 * (xCase - 1));
	return glm::vec3(1.0f, 0.0f, 0.0f) * (-640.0f + (256.0f * (xCase - 1.0f)));
}

// vr_crush_test.qc:96
float VR_CST_InBox (glm::vec3 xAt, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_InBox, 3);
	float t1 = F(87690); // (read before written on a path: the VM's slot)
	float t0;
	// return (xAt_x >= xLo_x - VR_CST_GIRTH) && (xAt_x <= xHi_x + VR_CST_GIRTH) && (xAt_y >= xLo_y - VR_CST_GIRTH) &&
	t0 = xAt.x >= (xLo.x - G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (QI(t0))
	{
		t1 = xAt.x <= (xHi.x + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = xAt.y >= (xLo.y - G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (xAt_y <= xHi_y + VR_CST_GIRTH);
		t1 = xAt.y <= (xHi.y + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	return t0 && t1;
}

// vr_crush_test.qc:102
float VR_CST_Clear (int g_, glm::vec3 xLo, glm::vec3 xHi, float xAllowed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Clear, 1);
	float b, t0;
	bool t1;
	// for(float b = 0; b < 20; b++)
	b = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(b < 20.0f)) break;
		// if(xAllowed & VR_Limb_Bit(b))
		t0 = (float)((int)xAllowed & (int)qc::VR_Limb_Bit(b));
		if (t0 != 0.0f)
		{
			// continue;
			// if(VR_CST_InBox(ragdollpoint(g, b, '0 0 0', 2), xLo, xHi) || (b > 0 && VR_CST_InBox(ragdollcut(g, 4, b), xLo, xHi)))
		}
		else
		{
			t0 = qc::VR_CST_InBox(QBUILTINV(qb::ragdollpoint, g_, b, glm::vec3(0.0f, 0.0f, 0.0f), 2.0f), xLo, xHi);
			t1 = t0 != 0.0f;
			if (!t1)
			{
				t1 = b > 0.0f && qc::VR_CST_InBox(QBUILTINV(qb::ragdollcut, g_, 4.0f, b), xLo, xHi);
			}
			if (t0 || t1)
			{
				// VR_Test_Print(sprintf("crushtest: part %g lies under the doors\n", b));
				qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72680, "crushtest: part %g lies under the doors\n"), b)));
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
glm::vec3 VR_CST_Across (int g_, float j)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Across, 6);
	float t0;
	glm::vec3 along, ternary, v0;
	// vector along = ragdollpoint(g, j + 1, '0 0 0', 2) - ragdollpoint(g, j, '0 0 0', 2);
	QBUILTIN(qb::ragdollpoint, g_, j + 1.0f, glm::vec3(0.0f, 0.0f, 0.0f), 2.0f);
	v0 = QV(OFS_RETURN);
	along = v0 - QBUILTINV(qb::ragdollpoint, g_, j, glm::vec3(0.0f, 0.0f, 0.0f), 2.0f);
	// return (fabs(along_x) < fabs(along_y)) ? '1 0 0' : '0 1 0';
	t0 = qbi::fabs(along.x);
	t0 = t0 < qbi::fabs(along.y);
	if (QI(t0))
	{
		ternary = glm::vec3(1.0f, 0.0f, 0.0f);
		return ternary;
	}
	ternary = glm::vec3(0.0f, 1.0f, 0.0f);
	return ternary;
}

// vr_crush_test.qc:130
float VR_CST_Forearm (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Forearm, 1);
	float j, t0;
	glm::vec3 at, half, side, v0, v1;
	// for(float j = 7; j <= 11; j = j + 4)
	j = 7.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j <= 11.0f)) break;
		// if(ragdolllimbs(g, 5, j) != j - 1)
		QBUILTIN(qb::ragdolllimbs, g_, 5.0f, j);
		if (F(OFS_RETURN) != (j - 1.0f))
		{
			// continue;
			// vector at = ragdollpoint(g, j + 1, '0 0 0', 2);
		}
		else
		{
			at = QBUILTINV(qb::ragdollpoint, g_, j + 1.0f, glm::vec3(0.0f, 0.0f, 0.0f), 2.0f);
			// vector half = '8 8 0';
			half = glm::vec3(8.0f, 8.0f, 0.0f);
			// if(vr_cst_case == 6)
			if (G->vr_cst_case == 6.0f)
			{
				// vector side = VR_CST_Across(g, j);
				side = qc::VR_CST_Across(g_, j);
				// half = side * 10 + ('1 1 0' - side) * 8; // (between the two slabs' inner faces as they start)
				half = (side * 10.0f) + ((glm::vec3(1.0f, 1.0f, 0.0f) - side) * 8.0f);
			}
			// at_z = 0;
			at.z = 0.0f;
			// if(VR_CST_Clear(g, at - half - '0 0 2', at + half + '0 0 48', VR_Limb_Bit(j) | VR_Limb_Bit(j + 1) | VR_Limb_Bit(VR_CST_WEAPON)))
			v0 = (at - half) - glm::vec3(0.0f, 0.0f, 2.0f);
			v1 = (at + half) + glm::vec3(0.0f, 0.0f, 48.0f);
			F(OFS_RETURN) = qc::VR_Limb_Bit(j);
			t0 = F(OFS_RETURN);
			t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit(j + 1.0f));
			t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit(G->ad_OGREFISH_FISHING));
			t0 = qc::VR_CST_Clear(g_, v0, v1, t0) != 0.0f;
			if (QI(t0))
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
	const FnFrame frame (fnum::VR_CST_Finish, 1);
	// VR_CST_ParkAll();
	QCPP_CALL(707422, 0, qct::VR_CST_ParkAll);
	// vr_cst_state = 0;
	G->vr_cst_state = 0.0f;
	// VR_Test_Verdict();
	QCPP_CALL(707424, 0, qct::VR_Test_Verdict);
	// };
}

// vr_crush_test.qc:164
void VR_CST_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Next, 3);
	// vr_cst_case = vr_cst_case + 1;
	G->vr_cst_case = G->vr_cst_case + 1.0f;
	// if(vr_cst_case > vr_cst_last)
	if (G->vr_cst_case > G->vr_cst_last)
	{
		// VR_CST_Finish();
		qc::VR_CST_Finish();
		// return;
		return;
	}
	// vr_cst_tries = 0;
	G->vr_cst_tries = 0.0f;
	// VR_CST_Spawn(FALSE);
	qc::VR_CST_Spawn(G->cVR_OffHand);
	// };
}

// vr_crush_test.qc:176
void VR_CST_Spawn (float xAgain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Spawn, 3);
	int p;
	glm::vec3 spot;
	// if(xAgain && vr_cst_g)
	if (xAgain && G->vr_cst_g.bits ())
	{
		// remove(vr_cst_g);
		QBUILTIN(qb::remove, G->vr_cst_g);
	}
	// vr_cst_tries = vr_cst_tries + 1;
	G->vr_cst_tries = G->vr_cst_tries + 1.0f;
	// VR_CST_ParkAll();
	qc::VR_CST_ParkAll();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// vector spot = VR_CST_Spot(vr_cst_case);
	spot = qc::VR_CST_Spot(G->vr_cst_case);
	// if(vr_cst_case == 5)
	if (G->vr_cst_case == 5.0f)
	{
		// VR_CST_Put(VR_CST_Mover("crush_lift"), spot);
		qc::VR_CST_Put(QI(QF(qc::VR_CST_Mover(QSTR(72673, "crush_lift")))), spot);
		// spot_z = 16;
		spot.z = 16.0f;
	}
	// vr_cst_g = VR_Test_Spawn(p, 0, spot + '0 0 24', 90);
	G->vr_cst_g = Ent (qc::VR_Test_Spawn(p, 0.0f, spot + glm::vec3(0.0f, 0.0f, 24.0f), 90.0f));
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
		I(OFS_RETURN) = qc::VR_CST_Name(G->vr_cst_case);
		QBUILTIN(qb::sprintf, QSTR(72681, "%s: a grunt spawned"), F(OFS_RETURN));
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_CST_Next();
		qc::VR_CST_Next();
	}
	// };
}

// vr_crush_test.qc:202
void VR_CST_Begin (int, float xFirst, float xLast)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Begin, 2);
	// VR_Test_Begin("crushtest");
	qc::VR_Test_Begin(QSTR(72682, "crushtest"));
	// if(!VR_CST_Mover("crush_small") || !VR_CST_Mover("crush_lift"))
	if (QCPP_ENOT(qc::VR_CST_Mover(QSTR(72669, "crush_small"))) || QCPP_ENOT(qc::VR_CST_Mover(QSTR(72673, "crush_lift"))))
	{
		// VR_Test_Check(FALSE, "the map's movers (map vrcrush)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(72683, "the map's movers (map vrcrush)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// vr_cst_case = xFirst - 1;
	G->vr_cst_case = xFirst - 1.0f;
	// vr_cst_last = xLast;
	G->vr_cst_last = xLast;
	// VR_CST_Next();
	qc::VR_CST_Next();
	// };
}

// vr_crush_test.qc:217
void VR_CST_Again ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Again, 2);
	// VR_Test_Print(sprintf("crushtest: %s: grunt %g lies with the piece too near the rest of it: another\n", VR_CST_Name(vr_cst_case),
	I(OFS_RETURN) = qc::VR_CST_Name(G->vr_cst_case);
	// vr_cst_tries));
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72684, "crushtest: %s: grunt %g lies with the piece too near the res..."), F(OFS_RETURN), G->vr_cst_tries)));
	// if(vr_cst_tries >= 12)
	if (G->vr_cst_tries >= 12.0f)
	{
		// VR_Test_Check(FALSE, sprintf("%s: a grunt lying with the piece clear of the rest of it (12 tries)", VR_CST_Name(vr_cst_case)));
		I(OFS_RETURN) = qc::VR_CST_Name(G->vr_cst_case);
		QBUILTIN(qb::sprintf, QSTR(72685, "%s: a grunt lying with the piece clear of the rest of it (12..."), F(OFS_RETURN));
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_CST_Next();
		qc::VR_CST_Next();
		// return;
		return;
	}
	// VR_CST_Spawn(TRUE);
	qc::VR_CST_Spawn(G->TRUE_);
	// };
}

// vr_crush_test.qc:231
void VR_CST_Doors ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Doors, 4);
	float t0;
	int g_, s, a, b, h, w;
	glm::vec3 at, side, base, out, lo, v0;
	// entity g = vr_cst_g;
	g_ = G->vr_cst_g.ofs ();
	// vr_cst_cut0 = ragdolllimbs(g, 2);
	G->vr_cst_cut0 = QBUILTINF(qb::ragdolllimbs, g_, 2.0f);
	// vr_cst_calls0 = vr_crush_calls;
	G->vr_cst_calls0 = G->vr_crush_calls;
	// vr_cst_gibs0 = vr_crush_gibs;
	G->vr_cst_gibs0 = G->vr_crush_gibs;
	// vr_cst_z0 = g.origin_z;
	G->vr_cst_z0 = E(g_)->origin.z;
	// vr_cst_joint = -1;
	G->vr_cst_joint = -1.0f;
	// if(vr_cst_case == 1 || vr_cst_case == 6)
	if ((G->vr_cst_case == 1.0f) || (G->vr_cst_case == 6.0f))
	{
		// vr_cst_joint = VR_CST_Forearm(g);
		G->vr_cst_joint = qc::VR_CST_Forearm(g_);
		// if(vr_cst_joint < 0)
		if (G->vr_cst_joint < 0.0f)
		{
			// VR_CST_Again();
			qc::VR_CST_Again();
			// return;
			return;
		}
		// vr_cst_arm = ragdolllimbs(g, 4, vr_cst_joint - 1); // (the whole arm from its shoulder, before the cut)
		G->vr_cst_arm = QBUILTINF(qb::ragdolllimbs, g_, 4.0f, G->vr_cst_joint - 1.0f);
		// at = ragdollpoint(g, vr_cst_joint + 1, '0 0 0', 2); // (its hand: the arm's end, clear of the body)
		at = QBUILTINV(qb::ragdollpoint, g_, G->vr_cst_joint + 1.0f, glm::vec3(0.0f, 0.0f, 0.0f), 2.0f);
		// if(vr_cst_case == 1)
		if (G->vr_cst_case == 1.0f)
		{
			// entity s = VR_CST_Mover("crush_small");
			s = qc::VR_CST_Mover(QSTR(72669, "crush_small"));
			// VR_CST_Put(s, at + '0 0 40');
			qc::VR_CST_Put(s, at + glm::vec3(0.0f, 0.0f, 40.0f));
			// VR_CST_Move(s, at - '0 0 1' * (at_z - 1));
			qc::VR_CST_Move(s, at - (glm::vec3(0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
			// else
			// vector side = VR_CST_Across(g, vr_cst_joint);
		}
		else
		{
			side = qc::VR_CST_Across(g_, G->vr_cst_joint);
			// entity a = VR_CST_Mover("crush_pair_a");
			a = qc::VR_CST_Mover(QSTR(72671, "crush_pair_a"));
			// entity b = VR_CST_Mover("crush_pair_b");
			b = qc::VR_CST_Mover(QSTR(72672, "crush_pair_b"));
			// vector base = at;
			base = at;
			// base_z = 1;
			base.z = 1.0f;
			// VR_CST_Put(a, base - side * 18);
			qc::VR_CST_Put(a, base - (side * 18.0f));
			// VR_CST_Put(b, base + side * 18);
			qc::VR_CST_Put(b, base + (side * 18.0f));
			// VR_CST_Move(a, base - side * 8.5);
			qc::VR_CST_Move(a, base - (side * 8.5f));
			// VR_CST_Move(b, base + side * 8.5);
			qc::VR_CST_Move(b, base + (side * 8.5f));
			// else if(vr_cst_case == 2)
		}
	}
	else if (G->vr_cst_case == 2.0f)
	{
		// at = ragdollpoint(g, ragdolllimbs(g, 3), '0 0 0', 2);
		QBUILTIN(qb::ragdolllimbs, g_, 3.0f);
		at = QBUILTINV(qb::ragdollpoint, g_, F(OFS_RETURN), glm::vec3(0.0f, 0.0f, 0.0f), 2.0f);
		// vector out = at - g.origin; // (from its pelvis out through its head: the block's middle 5 units past the head's,
		out = at - E(g_)->origin;
		// out_z = 0;                  // clear of its chest)
		out.z = 0.0f;
		// at = at + normalize(out) * 5;
		v0 = qbi::normalize(out) * 5.0f;
		at = at + v0;
		// vector lo = at - '8 8 0';
		lo = at - glm::vec3(8.0f, 8.0f, 0.0f);
		// lo_z = -2;
		lo.z = -2.0f;
		// if(!VR_CST_Clear(g, lo, at + '8 8 48', VR_Limb_Bit(3) | VR_Limb_Bit(4))) // (its head, or its neck: the head's cut)
		v0 = at + glm::vec3(8.0f, 8.0f, 48.0f);
		F(OFS_RETURN) = qc::VR_Limb_Bit(3.0f);
		t0 = F(OFS_RETURN);
		t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit(4.0f));
		t0 = qc::VR_CST_Clear(g_, lo, v0, t0);
		if (!QI(t0))
		{
			// VR_CST_Again();
			qc::VR_CST_Again();
			// return;
			return;
		}
		// entity h = VR_CST_Mover("crush_small");
		h = qc::VR_CST_Mover(QSTR(72669, "crush_small"));
		// VR_CST_Put(h, at + '0 0 40');
		qc::VR_CST_Put(h, at + glm::vec3(0.0f, 0.0f, 40.0f));
		// VR_CST_Move(h, at - '0 0 1' * (at_z - 1));
		qc::VR_CST_Move(h, at - (glm::vec3(0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
		// else if(vr_cst_case == 3 || vr_cst_case == 4)
	}
	else if ((G->vr_cst_case == 3.0f) || (G->vr_cst_case == 4.0f))
	{
		// entity w = VR_CST_Mover("crush_big");
		w = qc::VR_CST_Mover(QSTR(72670, "crush_big"));
		// at = (g.absmin + g.absmax) * 0.5;
		at = (E(g_)->absmin + E(g_)->absmax) * 0.5f;
		// if(vr_cst_case == 4)
		if (G->vr_cst_case == 4.0f)
		{
			// at_x = g.absmax_x + 24 + (w.maxs_x - w.mins_x) * 0.5; // (its near edge 24 units off the body's box)
			at.x = (E(g_)->absmax.x + 24.0f) + ((E(w)->maxs.x - E(w)->mins.x) * 0.5f);
		}
		// at_z = 1;
		at.z = 1.0f;
		// VR_CST_Put(w, at + '0 0 64');
		qc::VR_CST_Put(w, at + glm::vec3(0.0f, 0.0f, 64.0f));
		// VR_CST_Move(w, at);
		qc::VR_CST_Move(w, at);
		// else
		// VR_CST_Move(VR_CST_Mover("crush_lift"), VR_CST_Spot(5) + '0 0 96');
	}
	else
	{
		I(OFS_RETURN) = qc::VR_CST_Mover(QSTR(72673, "crush_lift"));
		t0 = F(OFS_RETURN);
		v0 = qc::VR_CST_Spot(5.0f) + glm::vec3(0.0f, 0.0f, 96.0f);
		qc::VR_CST_Move(QI(t0), v0);
		// VR_Test_Print(sprintf("crushtest: %s: doors moving (body at %v, joint %g)\n", VR_CST_Name(vr_cst_case), g.origin, vr_cst_joint));
	}
	I(OFS_RETURN) = qc::VR_CST_Name(G->vr_cst_case);
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72689, "crushtest: %s: doors moving (body at %v, joint %g)\n"), F(OFS_RETURN), E(g_)->origin, G->vr_cst_joint)));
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
	const FnFrame frame (fnum::VR_CST_Judge, 3);
	float cut, gibbed, calls, arm, t0, t1;
	int g_, n;
	// entity g = vr_cst_g;
	g_ = G->vr_cst_g.ofs ();
	// string n = VR_CST_Name(vr_cst_case);
	n = qc::VR_CST_Name(G->vr_cst_case);
	// float cut = ragdolllimbs(g, 2) - (ragdolllimbs(g, 2) & vr_cst_cut0);
	QBUILTIN(qb::ragdolllimbs, g_, 2.0f);
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::ragdolllimbs, g_, 2.0f);
	cut = t0 - (float)((int)F(OFS_RETURN) & (int)G->vr_cst_cut0);
	// float gibbed = vr_crush_gibs > vr_cst_gibs0;
	gibbed = G->vr_crush_gibs > G->vr_cst_gibs0;
	// float calls = vr_crush_calls - vr_cst_calls0;
	calls = G->vr_crush_calls - G->vr_cst_calls0;
	// cut, gibbed, g.vr_headless, g.origin_z, vr_cst_z0));
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72690, "crushtest: %s: %g crushes, bones cut %g, gibbed %g, headless..."), n, calls, cut, gibbed, E(g_)->vr_headless, E(g_)->origin.z, G->vr_cst_z0)));
	// if(vr_cst_case == 1 || vr_cst_case == 6)
	t1 = G->vr_cst_case == 6.0f;
	if ((G->vr_cst_case == 1.0f) || t1)
	{
		// float arm = vr_cst_arm;
		arm = G->vr_cst_arm;
		// VR_Test_Check((cut != 0) && ((cut & arm) == cut) && !gibbed && !g.vr_headless,
		t0 = cut != 0.0f && (float)((int)cut & (int)arm) == cut;
		t1 = !gibbed;
		t0 = (t0 && t1) && !E(g_)->vr_headless;
		// sprintf("%s: the forearm's arm cut (bones %g of %g), nothing else, no gib", n, cut, arm));
		QBUILTIN(qb::sprintf, QSTR(72691, "%s: the forearm's arm cut (bones %g of %g), nothing else, no..."), n, cut, arm);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// else if(vr_cst_case == 2)
	}
	else if (G->vr_cst_case == 2.0f)
	{
		// VR_Test_Check(g.vr_headless && !gibbed, sprintf("%s: beheaded, no gib", n));
		t0 = E(g_)->vr_headless;
		t0 = t0 && (!gibbed);
		QBUILTIN(qb::sprintf, QSTR(72692, "%s: beheaded, no gib"), n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// else if(vr_cst_case == 3)
	}
	else if (G->vr_cst_case == 3.0f)
	{
		// VR_Test_Check(gibbed, sprintf("%s: gibbed", n));
		QBUILTIN(qb::sprintf, QSTR(72693, "%s: gibbed"), n);
		qc::VR_Test_Check(gibbed, QI(F(OFS_RETURN)));
		// else if(vr_cst_case == 4)
	}
	else if (G->vr_cst_case == 4.0f)
	{
		// VR_Test_Check((calls == 0) && (cut == 0) && !gibbed, sprintf("%s: nothing crushed", n));
		t0 = (calls == 0.0f) && (cut == 0.0f);
		t0 = t0 && (!gibbed);
		QBUILTIN(qb::sprintf, QSTR(72694, "%s: nothing crushed"), n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// else
		// VR_Test_Check((calls == 0) && (cut == 0) && !gibbed, sprintf("%s: nothing crushed", n));
	}
	else
	{
		t0 = (calls == 0.0f) && (cut == 0.0f);
		t0 = t0 && (!gibbed);
		QBUILTIN(qb::sprintf, QSTR(72694, "%s: nothing crushed"), n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(g.origin_z > vr_cst_z0 + 60, sprintf("%s: the body carried up (%.0f units)", n, g.origin_z - vr_cst_z0));
		t0 = E(g_)->origin.z > (G->vr_cst_z0 + 60.0f);
		QBUILTIN(qb::sprintf, QSTR(72695, "%s: the body carried up (%.0f units)"), n, E(g_)->origin.z - G->vr_cst_z0);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(!gibbed && g)
	}
	if ((!gibbed) && QF(g_))
	{
		// remove(g);
		QBUILTIN(qb::remove, g_);
	}
	// VR_CST_Next();
	qc::VR_CST_Next();
	// };
}

// vr_crush_test.qc:349
void VR_CrushTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrushTest_Frame, 4);
	float t2 = F(87690); // (read before written on a path: the VM's slot)
	float t3 = F(87691); // (read before written on a path: the VM's slot)
	float req, ternary, moving, ternary_77510, t1;
	int p, e;
	glm::vec3 spot, m;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(vr_cst_state == 0)
	if (G->vr_cst_state == 0.0f)
	{
		// float req = cvar_hget(cvarh_vr_crush_test);
		req = qbi::cvar_hget(G->cvarh_vr_crush_test);
		// if(!req || !p)
		if ((!req) || QCPP_ENOT(p))
		{
			// return;
			return;
		}
		// cvar_set("vr_crush_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51795, "vr_crush_test"), QSTR(53525, "0"));
		// if(req == 1)
		if (req == 1.0f)
		{
			// VR_CST_Begin(p, 1, 6);
			qc::VR_CST_Begin(p, 1.0f, 6.0f);
			// return;
			return;
		}
		// else if(req >= 2 && req <= 7)
		if ((req >= 2.0f) && (req <= 7.0f))
		{
			// VR_CST_Begin(p, req - 1, req - 1);
			qc::VR_CST_Begin(p, req - 1.0f, req - 1.0f);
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
		I(OFS_RETURN) = qc::VR_CST_Name(G->vr_cst_case);
		QBUILTIN(qb::sprintf, QSTR(58976, "%s: timed out in state %g"), F(OFS_RETURN), G->vr_cst_state);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_CST_Next();
		qc::VR_CST_Next();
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
		spot = qc::VR_CST_Spot(G->vr_cst_case) + glm::vec3(0.0f, 0.0f, 24.0f);
		// if(vr_cst_case == 5)
		if (G->vr_cst_case == 5.0f)
		{
			// spot_z = spot_z + 16;
			spot.z = spot.z + 16.0f;
		}
		// vr_cst_g.velocity = '0 0 0';
		Ent (G->vr_cst_g).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(vr_cst_g, spot);
		QBUILTIN(qb::setorigin, G->vr_cst_g, spot);
		// T_Damage(vr_cst_g, vr_cst_g, p, vr_cst_g.health + 1); // (no knock: it dies where it is put)
		qc::T_Damage(G->vr_cst_g.ofs (), G->vr_cst_g.ofs (), p, E(G->vr_cst_g)->health + 1.0f);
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
		m = (E(G->vr_cst_g)->absmin + E(G->vr_cst_g)->absmax) * 0.5f;
		// vr_cst_still = (vlen(m - vr_cst_mid) < 0.6) ? vr_cst_still + 1 : 0;
		t1 = qbi::vlen(m - G->vr_cst_mid) < 0.600000024f;
		if (QI(t1))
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
		t1 = QBUILTINF(qb::isragdoll, G->vr_cst_g);
		if (t1 && (G->vr_cst_still >= 36.0f))
		{
			// VR_CST_Doors();
			qc::VR_CST_Doors();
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
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(64033, "func_wall"));
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.velocity != '0 0 0')
			if (qvne(E(e)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
			{
				// moving = TRUE;
				moving = G->TRUE_;
			}
			// }
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(64033, "func_wall"));
		}
		// if(vr_crush_gibs != vr_cst_gibs0)
		if (G->vr_crush_gibs != G->vr_cst_gibs0)
		{
			// VR_CST_Judge();
			qc::VR_CST_Judge();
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
	if (QI(t1))
	{
		t2 = G->vr_crush_gibs != G->vr_cst_gibs0;
		if (!QI(t2))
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
		qc::VR_CST_Judge();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_CST_Mover ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_CST_Mover (I(OFS_PARM0));
}
void VR_CST_Put ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Put (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_CST_Move ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Move (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_CST_Park ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Park (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_CST_ParkAll ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_ParkAll ();
	QCPP_DONEG();
}
void VR_CST_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_CST_Name (F(OFS_PARM0));
}
void VR_CST_Spot ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_CST_Spot (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_CST_InBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_CST_InBox (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_CST_Clear ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_CST_Clear (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void VR_CST_Across ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_CST_Across (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_CST_Forearm ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_CST_Forearm (I(OFS_PARM0));
}
void VR_CST_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Finish ();
	QCPP_DONEG();
}
void VR_CST_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Next ();
	QCPP_DONEG();
}
void VR_CST_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Spawn (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_CST_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Begin (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_CST_Again ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Again ();
	QCPP_DONEG();
}
void VR_CST_Doors ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Doors ();
	QCPP_DONEG();
}
void VR_CST_Judge ()
{
	float *const qg = qcvm->globals;
	qc::VR_CST_Judge ();
	QCPP_DONEG();
}
void VR_CrushTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_CrushTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
