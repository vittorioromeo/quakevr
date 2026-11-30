// vr_embed_1108b_test.cpp -- the game code of QuakeC's vr_embed_1108b_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_embed.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_embed_1108b_test.h"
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
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int localcmd = 39;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int strcat = 9630;
constexpr int anglemod = 283;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int propvalue = 118;
constexpr int physicspush = 148;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_E9_Begin = 4233;
constexpr int VR_E9_Next = 4234;
constexpr int VR_E9_Step = 4235;
constexpr int VR_EP_Begin = 4236;
constexpr int VR_EP_Next = 4237;
constexpr int VR_EP_Crate = 4238;
constexpr int VR_EP_Step = 4239;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_embed_1108b_test.qc:37
void VR_E9_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E9_Begin, 3);
	// VR_Test_BeginFlags("embed1108b", VR_TEST_LOUD);
	I(OFS_PARM0) = QSTR(59721, "embed1108b");
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(302242, 2, qct::VR_Test_BeginFlags);
	// vr_e9_snap = cvar_hget(cvarh_vr_snap_turn);
	F(OFS_PARM0) = G->cvarh_vr_snap_turn;
	QCPP_BUILTIN(302244, 1, 241); // cvar_hget
	G->vr_e9_snap = F(OFS_RETURN);
	// vr_e9_flat = cvar_hget(cvarh_vr_flatplay) != 0;
	F(OFS_PARM0) = G->cvarh_vr_flatplay;
	QCPP_BUILTIN(302247, 1, 241); // cvar_hget
	G->vr_e9_flat = F(OFS_RETURN) != 0.0f;
	// vr_e9_face = VR_Player().angles;
	I(OFS_PARM0) = G->world.ofs ();
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(302252, 3, 17); // find
	G->vr_e9_face = E(I(OFS_RETURN))->angles;
	// vr_eh_home = VR_Player().origin;
	I(OFS_PARM0) = G->world.ofs ();
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(302257, 3, 17); // find
	G->vr_eh_home = E(I(OFS_RETURN))->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	I(OFS_PARM0) = QSTR(59510, "vr_mock_hand_to_absolute 1\n");
	QCPP_BUILTIN(302260, 1, 39); // localcmd
	// cvar_set("vr_embed_probe", "on");
	I(OFS_PARM0) = QSTR(59351, "vr_embed_probe");
	I(OFS_PARM1) = QSTR(58909, "on");
	QCPP_BUILTIN(302263, 2, 49); // cvar_set
	// vr_et_on = 29;
	G->vr_et_on = 29.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(302267, 1, qct::VR_ET_To);
	// };
}

// vr_embed_1108b_test.qc:51
void VR_E9_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E9_Next, 2);
	// localcmd("vr_mock_stick main 0 0\nvr_mock_stick off 0 0\n");
	QBUILTIN(qb::localcmd, QSTR(59722, "vr_mock_stick main 0 0\nvr_mock_stick off 0 0\n"));
	// if(vr_e9_flat)
	if (G->vr_e9_flat != 0.0f)
	{
		// localcmd("-right\n-forward\n-speed\n");
		QBUILTIN(qb::localcmd, QSTR(59723, "-right\n-forward\n-speed\n"));
	}
	// cvar_set("vr_carry_local", "1");
	QBUILTIN(qb::cvar_set, QSTR(59724, "vr_carry_local"), QSTR(54853, "1"));
	// cvar_set("vr_snap_turn", ftos(vr_e9_snap));
	QBUILTIN(qb::ftos, G->vr_e9_snap);
	QBUILTIN(qb::cvar_set, QSTR(53198, "vr_snap_turn"), F(OFS_RETURN));
	// VR_EH_NextCase();
	qc::VR_EH_NextCase();
	// };
}

// vr_embed_1108b_test.qc:63
void VR_E9_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E9_Step, 4);
	float t10 = F(85074); // (read before written on a path: the VM's slot)
	float t, turn, walk, off, n, turned, moved, jit, did, most, ternary_77515, ternary_77516, t0, t1, t4;
	int p, ternary, ternary_77504, what, ternary_77511, ternary_77513, ternary_77517, ternary_77518, ternary_77519;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_case > 4)
	if (G->vr_et_case > 4.0f)
	{
		// cvar_set("vr_embed_probe", "");
		QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(53425, ""));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home);
		QBUILTIN(qb::setorigin, p, G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// if(vr_e9_flat)
		if (G->vr_e9_flat != 0.0f)
		{
			// p.angles = vr_e9_face;
			Ent (p).set (&qfields::angles, G->vr_e9_face);
			// p.fixangle = TRUE;
			Ent (p).set (&qfields::fixangle, G->TRUE_);
		}
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand) && t > 0.1)
	t0 = G->vr_et_s == 1.0f;
	if (QI(t0))
	{
		t4 = !(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_));
		t10 = t4 + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f);
	}
	if ((t0 && t10) && (t > 0.100000001f))
	{
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give(13.0f, 0.0f);
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && t > 0.3)
	if ((G->vr_et_s == 2.0f) && (t > 0.300000012f))
	{
		// vr_e9_g = VR_ETS_Gib(p, VR_ETS_OnLine(0));
		QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
		G->vr_e9_g = Ent (qc::VR_ETS_Gib(p, QV(OFS_RETURN)));
		// VR_ETS_PutOn(vr_e9_g, 0);
		qc::VR_ETS_PutOn(G->vr_e9_g.ofs (), 0.0f);
		// VR_ETS_Blow(p, vr_e9_g, VR_MKIND_STAB, 6);
		qc::VR_ETS_Blow(p, G->vr_e9_g.ofs (), G->TRUE_, 6.0f);
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && t > 0.2)
	t1 = t > 0.200000003f;
	if ((G->vr_et_s == 3.0f) && t1)
	{
		// VR_Test_Check(vr_e9_g.vr_skewer_p == p, sprintf("case %g: a gib on the blade in the hand", vr_et_case));
		t0 = E(G->vr_e9_g)->vr_skewer_p.ofs () == p;
		QBUILTIN(qb::sprintf, QSTR(59725, "case %g: a gib on the blade in the hand"), G->vr_et_case);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(vr_e9_g.vr_skewer_p != p)
		if (E(G->vr_e9_g)->vr_skewer_p.ofs () != p)
		{
			// VR_E9_Next();
			qc::VR_E9_Next();
			// return;
			return;
		}
		// if(vr_et_case == 1)
		if (G->vr_et_case == 1.0f)
		{
			// if(vr_e9_flat)
			if (G->vr_e9_flat != 0.0f)
			{
				// localcmd("+speed\n");
				QBUILTIN(qb::localcmd, QSTR(59726, "+speed\n"));
				// else
				// cvar_set("vr_snap_turn", "45");
			}
			else
			{
				QBUILTIN(qb::cvar_set, QSTR(53198, "vr_snap_turn"), QSTR(56353, "45"));
				// if(vr_et_case == 4)
			}
		}
		if (G->vr_et_case == 4.0f)
		{
			// cvar_set("vr_carry_local", "0");
			QBUILTIN(qb::cvar_set, QSTR(59724, "vr_carry_local"), QSTR(53525, "0"));
		}
		// float turn = vr_et_case != 2;
		turn = G->vr_et_case != 2.0f;
		// float walk = vr_et_case >= 2;
		walk = G->vr_et_case >= 2.0f;
		// if(vr_e9_flat)
		if (G->vr_e9_flat != 0.0f)
		{
			// localcmd(strcat(turn ? "+right\n" : "", walk ? "+forward\n" : ""));
			if (turn != 0.0f)
			{
				ternary = QSTR(59727, "+right\n");
			}
			else
			{
				ternary = QSTR(53425, "");
			}
			if (walk != 0.0f)
			{
				ternary_77504 = QSTR(59728, "+forward\n");
			}
			else
			{
				ternary_77504 = QSTR(53425, "");
			}
			QBUILTIN(qb::localcmd, QBUILTINF(qb::strcat, ternary, ternary_77504));
			// else
			// localcmd(sprintf("vr_mock_stick main %g 0\nvr_mock_stick off 0 %g\n", turn, walk));
		}
		else
		{
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59729, "vr_mock_stick main %g 0\nvr_mock_stick off 0 %g\n"), turn, walk));
			// cvar_set("vr_embed_probe_skew", "-1");
		}
		QBUILTIN(qb::cvar_set, QSTR(52060, "vr_embed_probe_skew"), QSTR(54936, "-1"));
		// cvar_set("vr_embed_probe_skewn", "0");
		QBUILTIN(qb::cvar_set, QSTR(52062, "vr_embed_probe_skewn"), QSTR(53525, "0"));
		// cvar_set("vr_embed_probe_skewj", "0");
		QBUILTIN(qb::cvar_set, QSTR(52061, "vr_embed_probe_skewj"), QSTR(53525, "0"));
		// vr_e9_yaw = p.angles_y;
		G->vr_e9_yaw = E(p)->angles.y;
		// vr_e9_at = p.origin;
		G->vr_e9_at = E(p)->origin;
		// vr_e9_shots = 0;
		G->vr_e9_shots = 0.0f;
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && vr_e9_g.vr_skewer_p == p && t <= VR_E9_HOLD)
	t0 = G->vr_et_s == 4.0f && E(G->vr_e9_g)->vr_skewer_p.ofs () == p;
	t1 = t <= G->VR_BLADE_FROM_AXE_;
	if (t0 && t1)
	{
		// if(vr_et_case == 3 && cvar_hget(cvarh_scratch1) == 29 && vr_e9_shots < VR_E9_SHOTS && t >= (vr_e9_shots + 1) * VR_E9_SHOT_EVERY)
		t0 = G->vr_et_case == 3.0f && qbi::cvar_hget(G->cvarh_scratch1) == 29.0f;
		t1 = G->vr_e9_shots < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = t >= ((G->vr_e9_shots + 1.0f) * G->VR_PARRY_ROCK_);
		}
		if (!(t0 && t1)) goto s302574;
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// vr_e9_shots = vr_e9_shots + 1;
		G->vr_e9_shots = G->vr_e9_shots + 1.0f;
		// };
		return;
	}
	// else if(vr_et_s == 4 && vr_e9_g.vr_skewer_p == p && t > VR_E9_HOLD)
	t0 = G->vr_et_s == 4.0f && E(G->vr_e9_g)->vr_skewer_p.ofs () == p;
	t1 = t > G->VR_BLADE_FROM_AXE_;
	if (t0 && t1)
	{
		// float off = cvar_hget(cvarh_vr_embed_probe_skew);
		off = qbi::cvar_hget(G->cvarh_vr_embed_probe_skew);
		// float n = cvar_hget(cvarh_vr_embed_probe_skewn);
		n = qbi::cvar_hget(G->cvarh_vr_embed_probe_skewn);
		// float turned = fabs(anglemod(p.angles_y - vr_e9_yaw + 180) - 180);
		turned = qbi::fabs(QBUILTINF(qb::anglemod, (E(p)->angles.y - G->vr_e9_yaw) + 180.0f) - 180.0f);
		// float moved = vlen(p.origin - vr_e9_at);
		moved = qbi::vlen(E(p)->origin - G->vr_e9_at);
		// float jit = cvar_hget(cvarh_vr_embed_probe_skewj);
		jit = qbi::cvar_hget(G->cvarh_vr_embed_probe_skewj);
		// vr_e9_flat ? "flat" : "headset", turned, moved, n, off, jit);
		if (G->vr_e9_flat != 0.0f)
		{
			ternary_77511 = QSTR(57420, "flat");
		}
		else
		{
			ternary_77511 = QSTR(59731, "headset");
		}
		what = QBUILTINI(qb::sprintf, QSTR(59730, "(%s: turned %.0f deg, moved %.0f units; %g frames; at most %..."), ternary_77511, turned, moved, n, off, jit);
		// if(vr_et_case == 4)
		if (G->vr_et_case == 4.0f)
		{
			// VR_Test_Check(n > 10 && off > VR_E9_MOST, sprintf("vr_carry_local 0: the gib lags the drawn blade %s", what));
			t0 = (n > 10.0f) && (off > G->cVR_Forcegrab_AfterFoe);
			QBUILTIN(qb::sprintf, QSTR(59732, "vr_carry_local 0: the gib lags the drawn blade %s"), what);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// float did = vr_et_case == 2 ? moved > 32 : turned > 30;
		}
		else
		{
			if (G->vr_et_case == 2.0f)
			{
				ternary_77513 = QI(moved > 32.0f);
			}
			else
			{
				ternary_77513 = QI(turned > 30.0f);
			}
			did = QF(ternary_77513);
			// float most = vr_e9_flat ? VR_E9_JITTER : (vr_et_case == 1 ? VR_E9_JITTER_SNAP : VR_E9_JITTER_TURN);
			if (G->vr_e9_flat != 0.0f)
			{
				ternary_77515 = G->VR_MELEE_RELOAD_FROM_;
			}
			else
			{
				if (G->vr_et_case == 1.0f)
				{
					ternary_77516 = G->TRUE_;
				}
				else
				{
					ternary_77516 = G->cVR_Forcegrab_AfterFoe;
				}
				ternary_77515 = ternary_77516;
			}
			most = ternary_77515;
			// VR_Test_Check(did && n > 10 && off >= 0 && off <= VR_E9_MOST && jit <= most,
			t0 = (did && (n > 10.0f)) && (off >= 0.0f);
			t0 = t0 && (off <= G->cVR_Forcegrab_AfterFoe);
			t0 = t0 && (jit <= most);
			// vr_et_case == 0 ? "smooth turn" : (vr_et_case == 1 ? "snap turns" : (vr_et_case == 2 ? "a move" : "a turn and a move")), what));
			if (G->vr_et_case == 0.0f)
			{
				ternary_77517 = QSTR(59734, "smooth turn");
			}
			else
			{
				if (G->vr_et_case == 1.0f)
				{
					ternary_77518 = QSTR(59735, "snap turns");
				}
				else
				{
					if (G->vr_et_case == 2.0f)
					{
						ternary_77519 = QSTR(59736, "a move");
					}
					else
					{
						ternary_77519 = QSTR(59737, "a turn and a move");
					}
					ternary_77518 = ternary_77519;
				}
				ternary_77517 = ternary_77518;
			}
			QBUILTIN(qb::sprintf, QSTR(59733, "case %g (%s): the drawn gib stays on the drawn blade %s"), G->vr_et_case, ternary_77517, what);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_E9_Next();
		}
		qc::VR_E9_Next();
		// };
		return;
	}
	// else if(vr_et_s == 4 && vr_e9_g.vr_skewer_p != p)
	t0 = G->vr_et_s == 4.0f;
	if (QI(t0))
	{
		t1 = E(G->vr_e9_g)->vr_skewer_p.ofs () != p;
	}
	if (t0 && t1)
	{
		// VR_Test_Check(FALSE, sprintf("case %g: the gib came off the blade while turning or moving", vr_et_case));
		QBUILTIN(qb::sprintf, QSTR(59738, "case %g: the gib came off the blade while turning or moving"), G->vr_et_case);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_E9_Next();
		qc::VR_E9_Next();
	}
	// };
s302574:
}

// vr_embed_1108b_test.qc:194
void VR_EP_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EP_Begin, 3);
	// VR_Test_BeginFlags("embedprops", VR_TEST_LOUD);
	I(OFS_PARM0) = QSTR(59739, "embedprops");
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(302577, 2, qct::VR_Test_BeginFlags);
	// cvar_set("vr_knockdown", "0");
	I(OFS_PARM0) = QSTR(52552, "vr_knockdown");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(302580, 2, 49); // cvar_set
	// vr_ep_props = cvar_hget(cvarh_vr_embed_props);
	F(OFS_PARM0) = G->cvarh_vr_embed_props;
	QCPP_BUILTIN(302582, 1, 241); // cvar_hget
	G->vr_ep_props = F(OFS_RETURN);
	// vr_eh_home = VR_Player().origin;
	I(OFS_PARM0) = G->world.ofs ();
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(302587, 3, 17); // find
	G->vr_eh_home = E(I(OFS_RETURN))->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	I(OFS_PARM0) = QSTR(59510, "vr_mock_hand_to_absolute 1\n");
	QCPP_BUILTIN(302590, 1, 39); // localcmd
	// vr_et_on = 30;
	G->vr_et_on = 30.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(302594, 1, qct::VR_ET_To);
	// };
}

// vr_embed_1108b_test.qc:206
void VR_EP_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EP_Next, 3);
	// localcmd(sprintf("tune vr_embed_props %g\n", vr_ep_props));
	I(OFS_PARM0) = QSTR(59740, "tune vr_embed_props %g\n");
	F(OFS_PARM1) = G->vr_ep_props;
	QCPP_BUILTIN(302598, 2, 65); // sprintf
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(302600, 1, 39); // localcmd
	// vr_ee_target = world; // (VR_ET_Clean removes it: it is vr_et_m)
	G->vr_ee_target = G->world;
	// VR_EH_NextCase();
	QCPP_CALL(302602, 0, qct::VR_EH_NextCase);
	// };
}

// vr_embed_1108b_test.qc:214
int VR_EP_Crate (float xKind, float xAhead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EP_Crate, 4);
	float ternary;
	int p, c;
	// entity p = self;
	p = G->self.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// entity c = spawn();
	c = QBUILTINI(qb::spawn);
	// setorigin(c, p.origin + v_forward * xAhead);
	QBUILTIN(qb::setorigin, c, E(p)->origin + (G->v_forward * xAhead));
	// c.angles_y = p.angles_y;
	QSETF(c, fld::angles_y, 302617, E(p)->angles.y);
	// c.spawnflags = xKind == 2 ? 1 : 0;
	if (xKind == 2.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (c).set (&qfields::spawnflags, ternary);
	// self = c;
	G->self = Ent (c);
	// if(xKind == 3)
	if (xKind == 3.0f)
	{
		// vr_barrel();
		qc::vr_barrel();
		// else
		// vr_crate();
	}
	else
	{
		qc::vr_crate();
		// self = p;
	}
	G->self = Ent (p);
	// return c;
	return c;
}

// vr_embed_1108b_test.qc:235
void VR_EP_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EP_Step, 4);
	float t1 = F(77517); // (read before written on a path: the VM's slot)
	float t3 = F(77519); // (read before written on a path: the VM's slot)
	float t9 = F(85062); // (read before written on a path: the VM's slot)
	float t, wid, ternary, ternary_77503, ternary_77504, moved, rose, went, off, t0, t5, t6, t7;
	int p, c, w, what, ternary_77508;
	glm::vec3 across, v3, v6;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_case > 4)
	if (G->vr_et_case > 4.0f)
	{
		// cvar_set("vr_embed_probe", "");
		QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(53425, ""));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// float wid = vr_et_case == 3 ? WID_AXE : WID_SWORD;
	if (G->vr_et_case == 3.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 13.0f;
	}
	wid = ternary;
	// if(vr_et_s < 10)
	if (G->vr_et_s < 10.0f)
	{
		// if(vr_et_s == 0 && vr_ee_target == world)
		if ((G->vr_et_s == 0.0f) && (G->vr_ee_target == G->world))
		{
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// vr_ee_target = VR_EP_Crate(vr_et_case == 3 ? 3 : 1, vr_et_case == 3 ? 42 : 50);
			if (G->vr_et_case == 3.0f)
			{
				ternary_77503 = 3.0f;
			}
			else
			{
				ternary_77503 = 1.0f;
			}
			if (G->vr_et_case == 3.0f)
			{
				ternary_77504 = 42.0f;
			}
			else
			{
				ternary_77504 = 50.0f;
			}
			G->vr_ee_target = Ent (qc::VR_EP_Crate(ternary_77503, ternary_77504));
			// if(vr_et_case == 0)
			if (G->vr_et_case == 0.0f)
			{
				// cvar_set("vr_embed_probe", "reset"); // (the hand on the handle against the hand that held the sword: below)
				QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(59352, "reset"));
			}
			// if(vr_et_case == 4)
			if (G->vr_et_case == 4.0f)
			{
				// localcmd("tune vr_embed_props 0\n");
				QBUILTIN(qb::localcmd, QSTR(59741, "tune vr_embed_props 0\n"));
			}
			// if(VR_EH_Blow(wid, 6, 0, vr_et_case == 3, t))
		}
		t0 = qc::VR_EH_Blow(wid, 6.0f, 0.0f, float(G->vr_et_case == 3.0f), t) != 0.0f;
		if (QI(t0))
		{
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
		}
		// return;
		return;
	}
	// entity c = vr_et_m;
	c = G->vr_et_m.ofs ();
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// string what = vr_et_case == 3 ? "an axe's swing into a barrel" : "a sword's stab into a crate";
	if (G->vr_et_case == 3.0f)
	{
		ternary_77508 = QSTR(59742, "an axe's swing into a barrel");
	}
	else
	{
		ternary_77508 = QSTR(59743, "a sword's stab into a crate");
	}
	what = ternary_77508;
	// if(vr_et_s == 10)
	if (G->vr_et_s == 10.0f)
	{
		// if(vr_et_case == 4)
		if (G->vr_et_case == 4.0f)
		{
			// VR_Test_Check(w == world, sprintf("case 4: Crates: Blades Stick off: %s doesn't stay in (blade %g)", what, w != world));
			t0 = w == G->world.ofs ();
			QBUILTIN(qb::sprintf, QSTR(59744, "case 4: Crates: Blades Stick off: %s doesn't stay in (blade ..."), what, float(w != G->world.ofs ()));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_EP_Next();
			qc::VR_EP_Next();
			// return;
			return;
		}
		// VR_Test_Check(w != world && w.vr_stick_kind == AXESTICK_PROP && w.vr_stick_ent == c,
		t0 = w != G->world.ofs ();
		if (QI(t0))
		{
			t1 = E(w)->vr_stick_kind == G->VR_ATT_DAGGER_;
		}
		t0 = (t0 && t1) && E(w)->vr_stick_ent.ofs () == c;
		// sprintf("case %g: %s stays in, held (kind %g, in %s)", vr_et_case, what, w.vr_stick_kind, w.vr_stick_ent.classname));
		QBUILTIN(qb::sprintf, QSTR(59745, "case %g: %s stays in, held (kind %g, in %s)"), G->vr_et_case, what, E(w)->vr_stick_kind, E(E(w)->vr_stick_ent)->classname.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(w == world || vr_et_case == 3)
		if ((w == G->world.ofs ()) || (G->vr_et_case == 3.0f))
		{
			// VR_EP_Next();
			qc::VR_EP_Next();
			// return;
			return;
		}
		// vr_et_w = w;
		G->vr_et_w = Ent (w);
		// vr_ep_at = c.origin;
		G->vr_ep_at = E(c)->origin;
		// vr_ep_from = VRGetHandPos(cVR_MainHand);
		G->vr_ep_from = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_EH_HandTo(vr_ep_from + VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90) * 30, 0.6); // (aside, slowly)
			v3 = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f) * 30.0f;
			qc::VR_EH_HandTo(G->vr_ep_from + v3, 0.600000024f);
			// VR_ET_To(11);
			qc::VR_ET_To(11.0f);
			// return;
			return;
		}
		// else if(vr_et_case == 1)
		if (G->vr_et_case == 1.0f)
		{
			// VR_EH_HandTo(vr_ep_from - vr_eh_fw * 40, 0.35); // (back along it)
			qc::VR_EH_HandTo(G->vr_ep_from - (G->vr_eh_fw * 40.0f), 0.349999994f);
			// VR_ET_To(20);
			qc::VR_ET_To(20.0f);
			// return;
			return;
		}
		// T_Damage(c, p, p, 1000);
		qc::T_Damage(c, p, p, 1000.0f);
		// VR_ET_To(30);
		qc::VR_ET_To(30.0f);
		// return;
		return;
	}
	// if(vr_et_s == 11 && t > 1)
	t1 = t > 1.0f;
	if ((G->vr_et_s == 11.0f) && t1)
	{
		// VR_Test_Check(cvar_hget(cvarh_vr_embed_probe_hoff) >= 0 && cvar_hget(cvarh_vr_embed_probe_hoff) < 0.2 && cvar_hget(cvarh_vr_embed_probe_hturn) < 1,
		t0 = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff) >= 0.0f;
		if (QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff) < 0.200000003f;
		}
		t0 = (t0 && t1) && qbi::cvar_hget(G->cvarh_vr_embed_probe_hturn) < 1.0f;
		// sprintf("in a crate: the hand on the handle is drawn as it held the sword (%.2f cm, %.2f degrees off; under 0.2, 1)", cvar_hget(cvarh_vr_embed_probe_hoff), cvar
		t1 = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_hturn);
		QBUILTIN(qb::sprintf, QSTR(59746, "in a crate: the hand on the handle is drawn as it held the s..."), t1, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	}
	// if(vr_et_s == 11 && t > 1)
	if ((G->vr_et_s == 11.0f) && (t > 1.0f))
	{
		// vector across = VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90);
		across = qc::VR_AxeStick_Turn(G->vr_eh_fw, glm::vec3(0.0f, 0.0f, 1.0f), 90.0f);
		// float moved = (c.origin - vr_ep_at) * across;
		moved = qdot(E(c)->origin - G->vr_ep_at, across);
		// VR_Test_Check(w == vr_et_w && moved > 8, sprintf("the hand moved 30 units aside: the crate dragged %.1f units (held %g, pull %.0f N)", moved, w == vr_et_w, vr_e
		t0 = (w == G->vr_et_w.ofs ()) && (moved > 8.0f);
		QBUILTIN(qb::sprintf, QSTR(59747, "the hand moved 30 units aside: the crate dragged %.1f units ..."), moved, float(w == G->vr_et_w.ofs ()), E(G->vr_et_w)->vr_hold_proppull);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_ep_at = c.origin;
		G->vr_ep_at = E(c)->origin;
		// vr_ep_from = VRGetHandPos(cVR_MainHand);
		G->vr_ep_from = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		// VR_EH_HandTo(vr_ep_from + '0 0 30', 0.6);
		qc::VR_EH_HandTo(G->vr_ep_from + glm::vec3(0.0f, 0.0f, 30.0f), 0.600000024f);
		// VR_ET_To(12);
		qc::VR_ET_To(12.0f);
		// return;
		return;
	}
	// if(vr_et_s == 12 && t > 1)
	if ((G->vr_et_s == 12.0f) && (t > 1.0f))
	{
		// float rose = c.origin_z - vr_ep_at_z;
		rose = E(c)->origin.z - G->vr_ep_at.z;
		// VR_Test_Check(rose < 6, sprintf("the hand moved 30 units up: one hand can't lift it (it rose %.1f units; %.0f kg; held %g, pull %.0f N)", rose, propvalue(c, "ma
		t0 = rose < 6.0f;
		QBUILTIN(qb::propvalue, c, QSTR(54238, "mass"));
		QBUILTIN(qb::sprintf, QSTR(59748, "the hand moved 30 units up: one hand can't lift it (it rose ..."), rose, F(OFS_RETURN), float(w == G->vr_et_w.ofs ()), E(G->vr_et_w)->vr_hold_proppull);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// VR_ET_To(13);
		qc::VR_ET_To(13.0f);
		// return;
		return;
	}
	// if(vr_et_s == 13 && t > 0.4)
	t1 = t > 0.400000006f;
	if ((G->vr_et_s == 13.0f) && t1)
	{
		// VR_Test_Check(VR_EH_Blade() == world && vr_et_w.vr_stick_kind == AXESTICK_PROP && vr_et_w.vr_stick_ent == c && !VR_Embed_Held(vr_et_w),
		I(OFS_RETURN) = qc::VR_EH_Blade();
		t0 = I(OFS_RETURN) == G->world.ofs ();
		if (QI(t0))
		{
			t1 = E(G->vr_et_w)->vr_stick_kind == G->VR_ATT_DAGGER_;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(G->vr_et_w)->vr_stick_ent.ofs () == c;
		}
		t0 = (t0 && t1) && !qc::VR_Embed_Held(G->vr_et_w.ofs ());
		// sprintf("let go of: it stays in the crate (kind %g)", vr_et_w.vr_stick_kind));
		QBUILTIN(qb::sprintf, QSTR(59749, "let go of: it stays in the crate (kind %g)"), E(G->vr_et_w)->vr_stick_kind);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_ep_off = vr_et_w.origin - c.origin;
		G->vr_ep_off = E(G->vr_et_w)->origin - E(c)->origin;
		// vr_ep_at = c.origin;
		G->vr_ep_at = E(c)->origin;
		// physicspush(c, (c.absmin + c.absmax) * 0.5, vr_eh_fw * 250);
		v6 = (E(c)->absmin + E(c)->absmax) * 0.5f;
		QBUILTIN(qb::physicspush, c, v6, G->vr_eh_fw * 250.0f);
		// VR_ET_To(14);
		qc::VR_ET_To(14.0f);
		// return;
		return;
	}
	// if(vr_et_s == 14 && t > 0.6)
	t1 = t > 0.600000024f;
	if ((G->vr_et_s == 14.0f) && t1)
	{
		// float went = vlen(c.origin - vr_ep_at);
		went = qbi::vlen(E(c)->origin - G->vr_ep_at);
		// float off = vlen((vr_et_w.origin - c.origin) - vr_ep_off);
		off = qbi::vlen((E(G->vr_et_w)->origin - E(c)->origin) - G->vr_ep_off);
		// VR_Test_Check(went > 4 && vr_et_w.vr_stick_kind == AXESTICK_PROP && off < 12,
		t0 = went > 4.0f;
		if (QI(t0))
		{
			t1 = E(G->vr_et_w)->vr_stick_kind == G->VR_ATT_DAGGER_;
		}
		t0 = t0 && t1;
		t0 = t0 && (off < 12.0f);
		// sprintf("the crate pushed away %.1f units: the blade rides it (%.1f units off its place, turned with it)", went, off));
		QBUILTIN(qb::sprintf, QSTR(59750, "the crate pushed away %.1f units: the blade rides it (%.1f u..."), went, off);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_EP_Next();
		qc::VR_EP_Next();
		// return;
		return;
	}
	// if(vr_et_s == 20 && (w == world || t > 1.2))
	t0 = G->vr_et_s == 20.0f;
	if (QI(t0))
	{
		t1 = (w == G->world.ofs ()) || (t > 1.20000005f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(w == world && VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && vlen(c.origin - vr_ep_at) < 16,
		t0 = w == G->world.ofs ();
		if (QI(t0))
		{
			t1 = E(p)->weapon;
			t3 = (t1 + (E(p)->weapon2 * 0.0f)) == 13.0f;
		}
		t0 = (t0 && t3) && qbi::vlen(E(c)->origin - G->vr_ep_at) < 16.0f;
		// sprintf("pulled back along the blade: out, in the hand (weapon %g; the crate moved %.1f units)", VRGetEntWeapon(p, cVR_MainHand), vlen(c.origin - vr_ep_at)));
		t3 = E(p)->weapon;
		t6 = t3 + (E(p)->weapon2 * 0.0f);
		F(OFS_RETURN) = qbi::vlen(E(c)->origin - G->vr_ep_at);
		QBUILTIN(qb::sprintf, QSTR(59751, "pulled back along the blade: out, in the hand (weapon %g; th..."), t6, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_EP_Next();
		qc::VR_EP_Next();
		// return;
		return;
	}
	// if(vr_et_s == 30 && t > 0.2)
	if ((G->vr_et_s == 30.0f) && (t > 0.200000003f))
	{
		// VR_Test_Check(!VR_Crate_Is(c) && w == world && VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD,
		t0 = !qc::VR_Crate_Is(c);
		t0 = t0 && (w == G->world.ofs ());
		if (QI(t0))
		{
			t5 = E(p)->weapon;
			t9 = (t5 + (E(p)->weapon2 * 0.0f)) == 13.0f;
		}
		t0 = t0 && t9;
		// sprintf("the crate broken: the blade back in the hand (a crate %g, weapon %g)", VR_Crate_Is(c), VRGetEntWeapon(p, cVR_MainHand)));
		t9 = qc::VR_Crate_Is(c);
		t7 = E(p)->weapon;
		QBUILTIN(qb::sprintf, QSTR(59752, "the crate broken: the blade back in the hand (a crate %g, we..."), t9, t7 + (E(p)->weapon2 * 0.0f));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_et_m = world; // (gone)
		G->vr_et_m = G->world;
		// VR_EP_Next();
		qc::VR_EP_Next();
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_E9_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_E9_Begin ();
	QCPP_DONEG();
}
void VR_E9_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_E9_Next ();
	QCPP_DONEG();
}
void VR_E9_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_E9_Step ();
	QCPP_DONEG();
}
void VR_EP_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_EP_Begin ();
	QCPP_DONEG();
}
void VR_EP_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_EP_Next ();
	QCPP_DONEG();
}
void VR_EP_Crate ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_EP_Crate (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_EP_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_EP_Step ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
