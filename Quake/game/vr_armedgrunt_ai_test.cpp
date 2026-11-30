// vr_armedgrunt_ai_test.cpp -- the game code of QuakeC's vr_armedgrunt_ai_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_ai_test.h"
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
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
constexpr int velocity_y = 17;
constexpr int health = 48;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int sprintf = 65;
constexpr int strcat = 9630;
constexpr int setorigin = 3;
constexpr int localcmd = 39;
constexpr int makevectors = 2;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGAIT_Setup = 21288;
constexpr int VR_AGAIT_Defaults = 21289;
constexpr int VR_AGAIT_Table = 21290;
constexpr int VR_AGAIT_Begin = 21291;
constexpr int VR_AGAIT_Frame = 21292;
constexpr int VR_AGLT_Frame = 21293;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_ai_test.qc:37
void ArraySet_vr_agait_val (float indexs___, float value___)
{
	QCPP_ENTERF(25148, 2);
	// float vr_agait_val[25]; // each case's measure (the checks compare them)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 25.0f))
		{
			if (indexs___ < 13.0f)
			{
				if (indexs___ < 7.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_agait_val[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_agait_val[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_agait_val[2] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->vr_agait_val[3] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 5.0f)
					{
						G->vr_agait_val[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_agait_val[5] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->vr_agait_val[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_agait_val[7] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 9.0f)
					{
						G->vr_agait_val[8] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->vr_agait_val[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_agait_val[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->vr_agait_val[11] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 19.0f)
			{
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_agait_val[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_agait_val[13] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 15.0f)
					{
						G->vr_agait_val[14] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 16.0f)
				{
					G->vr_agait_val[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_agait_val[16] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 18.0f)
				{
					G->vr_agait_val[17] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 22.0f)
			{
				if (indexs___ < 19.0f)
				{
					G->vr_agait_val[18] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 20.0f)
				{
					G->vr_agait_val[19] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 21.0f)
				{
					G->vr_agait_val[20] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 22.0f)
			{
				G->vr_agait_val[21] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 23.0f)
			{
				G->vr_agait_val[22] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 24.0f)
			{
				G->vr_agait_val[23] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 25.0f)
			{
				G->vr_agait_val[24] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_armedgrunt_ai_test.qc:50
void VR_AGAIT_Setup (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAIT_Setup, 13);
	float sk, agg, acc, react, ret, fr, imp, rng, punch;
	int ternary;
	// float sk = 1;
	sk = 1.0f;
	// float agg = 1, acc = 1, react = 1, ret = 1, fr = 1, imp = 1, rng = 384, punch = 0;
	agg = 1.0f;
	acc = 1.0f;
	react = 1.0f;
	ret = 1.0f;
	fr = 1.0f;
	imp = 1.0f;
	rng = 384.0f;
	punch = 0.0f;
	// vr_agait_native = 0;
	G->vr_agait_native = 0.0f;
	// vr_agait_wid = WID_SHOTGUN;
	G->vr_agait_wid = 4.0f;
	// if(c <= 6)
	if (c <= 6.0f)
	{
		// vr_agait_kind = VR_AGAIT_REACT;
		G->vr_agait_kind = G->cVR_OffHand;
		// if(c == 0) { vr_agait_name = "reaction 1 (Normal)"; }
		if (c == 0.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73966, "reaction 1 (Normal)"));
		}
		// if(c == 1) { vr_agait_name = "reaction 0.3"; react = 0.3; }
		if (c == 1.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73967, "reaction 0.3"));
			react = 0.300000012f;
		}
		// if(c == 2) { vr_agait_name = "reaction 2"; react = 2; }
		if (c == 2.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73968, "reaction 2"));
			react = 2.0f;
		}
		// if(c == 3) { vr_agait_name = "reaction, Easy"; sk = 0; }
		if (c == 3.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73969, "reaction, Easy"));
			sk = 0.0f;
		}
		// if(c == 4) { vr_agait_name = "reaction, Hard"; sk = 2; }
		if (c == 4.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73970, "reaction, Hard"));
			sk = 2.0f;
		}
		// if(c == 5) { vr_agait_name = "reaction, Nightmare"; sk = 3; }
		if (c == 5.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73971, "reaction, Nightmare"));
			sk = 3.0f;
		}
		// if(c == 6) { vr_agait_name = "reaction, Hard, impact 0"; sk = 2; imp = 0; }
		if (c == 6.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73972, "reaction, Hard, impact 0"));
			sk = 2.0f;
			imp = 0.0f;
		}
		// else if(c <= 12)
	}
	else if (c <= 12.0f)
	{
		// vr_agait_kind = VR_AGAIT_AIM;
		G->vr_agait_kind = G->TRUE_;
		// if(c == 7) { vr_agait_name = "accuracy 1"; }
		if (c == 7.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73973, "accuracy 1"));
		}
		// if(c == 8) { vr_agait_name = "accuracy 2"; acc = 2; }
		if (c == 8.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73974, "accuracy 2"));
			acc = 2.0f;
		}
		// if(c == 9) { vr_agait_name = "accuracy 0.5"; acc = 0.5; }
		if (c == 9.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73975, "accuracy 0.5"));
			acc = 0.5f;
		}
		// if(c == 10) { vr_agait_name = "accuracy, Nightmare"; sk = 3; }
		if (c == 10.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73976, "accuracy, Nightmare"));
			sk = 3.0f;
		}
		// if(c == 11) { vr_agait_name = "accuracy 1, its own gun"; vr_agait_wid = WID_GRUNTGUN; vr_agait_native = 1; }
		if (c == 11.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73977, "accuracy 1, its own gun"));
			G->vr_agait_wid = 15.0f;
			G->vr_agait_native = 1.0f;
		}
		// if(c == 12) { vr_agait_name = "accuracy 0.5, its own gun"; vr_agait_wid = WID_GRUNTGUN; vr_agait_native = 1; acc = 0.5; }
		if (c == 12.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73978, "accuracy 0.5, its own gun"));
			G->vr_agait_wid = 15.0f;
			G->vr_agait_native = 1.0f;
			acc = 0.5f;
		}
		// else if(c <= 16)
	}
	else if (c <= 16.0f)
	{
		// vr_agait_kind = VR_AGAIT_PRESS;
		G->vr_agait_kind = G->VR_ATT_DAGGER_;
		// if(c == 13) { vr_agait_name = "aggressiveness 1"; }
		if (c == 13.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73979, "aggressiveness 1"));
		}
		// if(c == 14) { vr_agait_name = "aggressiveness 2"; agg = 2; }
		if (c == 14.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73980, "aggressiveness 2"));
			agg = 2.0f;
		}
		// if(c == 15) { vr_agait_name = "aggressiveness 0.5"; agg = 0.5; }
		if (c == 15.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73981, "aggressiveness 0.5"));
			agg = 0.5f;
		}
		// if(c == 16) { vr_agait_name = "fire rate 2"; fr = 2; }
		if (c == 16.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73982, "fire rate 2"));
			fr = 2.0f;
		}
		// else if(c <= 19)
	}
	else if (c <= 19.0f)
	{
		// vr_agait_kind = VR_AGAIT_BACK;
		G->vr_agait_kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// vr_agait_wid = WID_NAILGUN;
		G->vr_agait_wid = 6.0f;
		// if(c == 17) { vr_agait_name = "retreat 1"; }
		if (c == 17.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73983, "retreat 1"));
		}
		// if(c == 18) { vr_agait_name = "retreat 0"; ret = 0; }
		if (c == 18.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73984, "retreat 0"));
			ret = 0.0f;
		}
		// if(c == 19) { vr_agait_name = "retreat 2"; ret = 2; }
		if (c == 19.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73985, "retreat 2"));
			ret = 2.0f;
		}
		// else
		// vr_agait_kind = VR_AGAIT_SEEK;
	}
	else
	{
		G->vr_agait_kind = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// vr_agait_wid = -1;
		G->vr_agait_wid = -1.0f;
		// if(c == 20) { vr_agait_name = "weapon search 384"; }
		if (c == 20.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73986, "weapon search 384"));
		}
		// if(c == 21) { vr_agait_name = "weapon search 100"; rng = 100; }
		if (c == 21.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73987, "weapon search 100"));
			rng = 100.0f;
		}
		// if(c == 22) { vr_agait_name = "weapon search 384, punches within 200"; punch = 200; }
		if (c == 22.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73988, "weapon search 384, punches within 200"));
			punch = 200.0f;
		}
		// if(c == 23) { vr_agait_name = "weapon search 384, punches within 100"; punch = 100; }
		if (c == 23.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73989, "weapon search 384, punches within 100"));
			punch = 100.0f;
		}
		// if(c == 24) { vr_agait_name = "weapon search 384, Nightmare"; sk = 3; }
		if (c == 24.0f)
		{
			G->vr_agait_name = game::Str (QSTR(73990, "weapon search 384, Nightmare"));
			sk = 3.0f;
		}
		// skill = sk;
	}
	G->skill = sk;
	// cvar_set("skill", ftos(sk)); // (StartFrame takes it each frame)
	QBUILTIN(qb::ftos, sk);
	QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_ai_aggression", ftos(agg));
	QBUILTIN(qb::ftos, agg);
	QBUILTIN(qb::cvar_set, QSTR(51219, "vr_agrunt_ai_aggression"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_ai_accuracy", ftos(acc));
	QBUILTIN(qb::ftos, acc);
	QBUILTIN(qb::cvar_set, QSTR(51218, "vr_agrunt_ai_accuracy"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_ai_reaction", ftos(react));
	QBUILTIN(qb::ftos, react);
	QBUILTIN(qb::cvar_set, QSTR(51221, "vr_agrunt_ai_reaction"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_ai_retreat", ftos(ret));
	QBUILTIN(qb::ftos, ret);
	QBUILTIN(qb::cvar_set, QSTR(51222, "vr_agrunt_ai_retreat"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_ai_firerate", ftos(fr));
	QBUILTIN(qb::ftos, fr);
	QBUILTIN(qb::cvar_set, QSTR(51220, "vr_agrunt_ai_firerate"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_ai_skill", ftos(imp));
	QBUILTIN(qb::ftos, imp);
	QBUILTIN(qb::cvar_set, QSTR(51223, "vr_agrunt_ai_skill"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_rearm_range", ftos(rng));
	QBUILTIN(qb::ftos, rng);
	QBUILTIN(qb::cvar_set, QSTR(51369, "vr_agrunt_rearm_range"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_rearm_punch", ftos(punch));
	QBUILTIN(qb::ftos, punch);
	QBUILTIN(qb::cvar_set, QSTR(51368, "vr_agrunt_rearm_punch"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_range", vr_agait_kind == VR_AGAIT_AIM ? "0" : "1"); // (the aim: it comes straight on, in sight)
	if (G->vr_agait_kind == G->TRUE_)
	{
		ternary = QSTR(53525, "0");
	}
	else
	{
		ternary = QSTR(54853, "1");
	}
	QBUILTIN(qb::cvar_set, QSTR(51362, "vr_agrunt_range"), ternary);
	// };
}

// vr_armedgrunt_ai_test.qc:116
void VR_AGAIT_Defaults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAIT_Defaults, 3);
	// cvar_set("vr_agrunt_ai_aggression", "1");
	I(OFS_PARM0) = QSTR(51219, "vr_agrunt_ai_aggression");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(745963, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_ai_accuracy", "1");
	I(OFS_PARM0) = QSTR(51218, "vr_agrunt_ai_accuracy");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(745966, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_ai_reaction", "1");
	I(OFS_PARM0) = QSTR(51221, "vr_agrunt_ai_reaction");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(745969, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_ai_retreat", "1");
	I(OFS_PARM0) = QSTR(51222, "vr_agrunt_ai_retreat");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(745972, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_ai_firerate", "1");
	I(OFS_PARM0) = QSTR(51220, "vr_agrunt_ai_firerate");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(745975, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_ai_skill", "1");
	I(OFS_PARM0) = QSTR(51223, "vr_agrunt_ai_skill");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(745978, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_rearm_range", "384");
	I(OFS_PARM0) = QSTR(51369, "vr_agrunt_rearm_range");
	I(OFS_PARM1) = QSTR(73991, "384");
	QCPP_BUILTIN(745981, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_rearm_punch", "0");
	I(OFS_PARM0) = QSTR(51368, "vr_agrunt_rearm_punch");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(745984, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_range", "1");
	I(OFS_PARM0) = QSTR(51362, "vr_agrunt_range");
	I(OFS_PARM1) = QSTR(54853, "1");
	QCPP_BUILTIN(745987, 2, 49); // cvar_set
	// };
}

// vr_armedgrunt_ai_test.qc:131
void VR_AGAIT_Table ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAIT_Table, 2);
	float ok, imp, sk, t0, t1, t2;
	int row;
	// float ok = TRUE;
	ok = G->TRUE_;
	// for(imp = 1; imp >= 0; imp = imp - 1)
	imp = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(imp >= 0.0f)) break;
		// cvar_set("vr_agrunt_ai_skill", ftos(imp));
		QBUILTIN(qb::ftos, imp);
		QBUILTIN(qb::cvar_set, QSTR(51223, "vr_agrunt_ai_skill"), F(OFS_RETURN));
		// for(sk = 0; sk <= 3; sk++)
		sk = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(sk <= 3.0f)) break;
			// skill = sk;
			G->skill = sk;
			// VR_AGAI_Aggression(), VR_AGAI_Accuracy(), VR_AGAI_Reaction());
			t0 = qc::VR_AGAI_Aggression();
			t1 = qc::VR_AGAI_Accuracy();
			F(OFS_RETURN) = qc::VR_AGAI_Reaction();
			row = QBUILTINI(qb::sprintf, QSTR(73992, "ai: table, impact %g, skill %g: aggressiveness %.2f accuracy..."), imp, sk, t0, t1, F(OFS_RETURN));
			// VR_AGT_Print(strcat(row, sprintf(" retreat %.2f fire rate %.2f parry chance %.2f reaction %.2f", VR_AGAI_Retreat(),
			// VR_AGAI_FireRate(), VR_AGPar_SkillChance(), VR_AGPar_SkillReact())));
			t0 = qc::VR_AGAI_Retreat();
			t1 = qc::VR_AGAI_FireRate();
			t2 = qc::VR_AGPar_SkillChance();
			F(OFS_RETURN) = qc::VR_AGPar_SkillReact();
			QBUILTIN(qb::sprintf, QSTR(73993, " retreat %.2f fire rate %.2f parry chance %.2f reaction %.2f"), t0, t1, t2, F(OFS_RETURN));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::strcat, row, F(OFS_RETURN))));
			// if((sk == 1 || imp == 0) && (VR_AGAI_Aggression() != 1 || VR_AGAI_Accuracy() != 1 || VR_AGAI_Reaction() != 1 ||
			t1 = imp == 0.0f;
			t0 = (sk == 1.0f) || t1;
			if (QI(t0))
			{
				t1 = qc::VR_AGAI_Aggression() != 1.0f;
				if (!QI(t1))
				{
					t2 = qc::VR_AGAI_Accuracy() != 1.0f;
				}
				t1 = t1 || t2;
				if (!QI(t1))
				{
					t2 = qc::VR_AGAI_Reaction() != 1.0f;
				}
				t1 = t1 || t2;
				if (!QI(t1))
				{
					// VR_AGAI_Retreat() != 1 || VR_AGAI_FireRate() != 1 || VR_AGPar_SkillChance() != 1 || VR_AGPar_SkillReact() != 1))
					t2 = qc::VR_AGAI_Retreat() != 1.0f;
				}
				t1 = t1 || t2;
				if (!QI(t1))
				{
					t2 = qc::VR_AGAI_FireRate() != 1.0f;
				}
				t1 = t1 || t2;
				if (!QI(t1))
				{
					t2 = qc::VR_AGPar_SkillChance() != 1.0f;
				}
				t1 = t1 || t2;
				if (!QI(t1))
				{
					t2 = qc::VR_AGPar_SkillReact() != 1.0f;
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// ok = FALSE;
				ok = G->cVR_OffHand;
			}
			// }
			sk = sk + 1.0f;
		}
		// }
		imp = imp - 1.0f;
	}
	// cvar_set("vr_agrunt_ai_skill", "1");
	QBUILTIN(qb::cvar_set, QSTR(51223, "vr_agrunt_ai_skill"), QSTR(54853, "1"));
	// VR_AGT_Check("ai: table: Normal and impact 0 every knob 1:", ok);
	qc::VR_AGT_Check(QSTR(73994, "ai: table: Normal and impact 0 every knob 1:"), ok);
	// };
}

// vr_armedgrunt_ai_test.qc:157
void VR_AGAIT_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAIT_Begin, 3);
	float dist, ternary, ternary_77502, ternary_77503, ternary_77504;
	int p, src, g_;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step != 3)
	if (G->vr_agt_step != 3.0f)
	{
		// vr_agait_lying = world;
		G->vr_agait_lying = G->world;
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
	}
	// setorigin(p, vr_agait_start);
	QBUILTIN(qb::setorigin, p, G->vr_agait_start);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.angles_y = vr_agait_yaw0;
	QSETF(p, fld::angles_y, 746087, G->vr_agait_yaw0);
	// p.v_angle_y = vr_agait_yaw0;
	QSETF(p, fld::v_angle_y, 746089, G->vr_agait_yaw0);
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// VR_AGAIT_Setup(vr_agait_case);
	qc::VR_AGAIT_Setup(G->vr_agait_case);
	// float dist = (vr_agait_kind == VR_AGAIT_REACT) ? 260 : (vr_agait_kind == VR_AGAIT_PRESS) ? 400 :
	if (G->vr_agait_kind == G->cVR_OffHand)
	{
		ternary = 260.0f;
	}
	else
	{
		if (G->vr_agait_kind == G->VR_ATT_DAGGER_)
		{
			ternary_77502 = 400.0f;
			// (vr_agait_kind == VR_AGAIT_AIM) ? 300 : (vr_agait_kind == VR_AGAIT_BACK) ? 150 : 160;
		}
		else
		{
			if (G->vr_agait_kind == G->TRUE_)
			{
				ternary_77503 = 300.0f;
			}
			else
			{
				if (G->vr_agait_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
				{
					ternary_77504 = 150.0f;
				}
				else
				{
					ternary_77504 = 160.0f;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	dist = ternary;
	// if(vr_agait_kind == VR_AGAIT_SEEK && !vr_agait_lying)
	if ((G->vr_agait_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && QCPP_ENOT(G->vr_agait_lying))
	{
		// entity src = VR_AGT_Spawn(WID_SHOTGUN, 300);
		src = qc::VR_AGT_Spawn(4.0f, 300.0f);
		// vr_agait_lying = VR_AG_DropHeld(src, '0 0 0');
		G->vr_agait_lying = Ent (qc::VR_AG_DropHeld(src, glm::vec3(0.0f, 0.0f, 0.0f)));
		// VR_AGT_Remove(src);
		qc::VR_AGT_Remove(src);
		// vr_agait_t0 = time;
		G->vr_agait_t0 = G->time;
		// return;
		return;
	}
	// vr_agt_grunt = VR_AGT_Spawn(vr_agait_wid, dist);
	G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(G->vr_agait_wid, dist));
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agait_native)
	if (G->vr_agait_native != 0.0f)
	{
		// VR_AGR_MarkNative(g); // (a replacement's own gun: its monster's own shots)
		qc::VR_AGR_MarkNative(g_);
	}
	// VR_AGT_Hunt(g);
	qc::VR_AGT_Hunt(g_);
	// vr_agait_gate = max(0, g.attack_finished - time);
	G->vr_agait_gate = qbi::max_(0.0f, E(g_)->attack_finished - G->time);
	// vr_agait_t0 = time;
	G->vr_agait_t0 = G->time;
	// vr_agait_shots0 = g.vr_ag_total_shots;
	G->vr_agait_shots0 = E(g_)->vr_ag_total_shots;
	// vr_agait_first = -1;
	G->vr_agait_first = -1.0f;
	// vr_agait_dsum = 0;
	G->vr_agait_dsum = 0.0f;
	// vr_agait_dn = 0;
	G->vr_agait_dn = 0.0f;
	// vr_agait_backs0 = vr_ag_range_backs;
	G->vr_agait_backs0 = G->vr_ag_range_backs;
	// vr_agait_aim_sum = 0;
	G->vr_agait_aim_sum = 0.0f;
	// vr_agait_aim_n = 0;
	G->vr_agait_aim_n = 0.0f;
	// vr_fire_dev_sum = 0;
	G->vr_fire_dev_sum = 0.0f;
	// vr_fire_dev_n = 0;
	G->vr_fire_dev_n = 0.0f;
	// vr_agait_hits = 0;
	G->vr_agait_hits = 0.0f;
	// vr_agait_hp = p.health;
	G->vr_agait_hp = E(p)->health;
	// vr_agait_dmg = vr_ag_player_dmg;
	G->vr_agait_dmg = G->vr_ag_player_dmg;
	// vr_agait_went = 0;
	G->vr_agait_went = 0.0f;
	// };
}

// vr_armedgrunt_ai_test.qc:206
void VR_AGAIT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAIT_Frame, 4);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float ternary, ternary_77502, alive, shots, ternary_77505, t, done, c, mean, ok, want, aim, dev, ternary_77515, backs, t0;
	int p, g_, s, ternary_77516, ternary_77518, ternary_77519;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agait_start = p.origin;
		G->vr_agait_start = E(p)->origin;
		// vr_agait_yaw0 = p.angles_y;
		G->vr_agait_yaw0 = E(p)->angles.y;
		// vr_agait_skill0 = skill;
		G->vr_agait_skill0 = G->skill;
		// VR_AGAIT_Table();
		qc::VR_AGAIT_Table();
		// vr_agait_case = rint(cvar_hget(cvarh_scratch1)) > 0 ? rint(cvar_hget(cvarh_scratch1)) - 1 : 0; // (scratch1 N: case N - 1 alone)
		t0 = qbi::rint(qbi::cvar_hget(G->cvarh_scratch1)) > 0.0f;
		if (QI(t0))
		{
			ternary = qbi::rint(qbi::cvar_hget(G->cvarh_scratch1)) - 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_agait_case = ternary;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGAIT_Begin();
		qc::VR_AGAIT_Begin();
		// vr_agt_step = vr_agait_lying ? 3 : 2;
		if (G->vr_agait_lying)
		{
			ternary_77502 = 3.0f;
		}
		else
		{
			ternary_77502 = 2.0f;
		}
		G->vr_agt_step = ternary_77502;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if((vr_agait_lying.velocity != '0 0 0' || time - vr_agait_t0 < 0.5) && time - vr_agait_t0 < 2)
		t0 = qvne(E(G->vr_agait_lying)->velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			t1 = (G->time - G->vr_agait_t0) < 0.5f;
		}
		t0 = t0 || t1;
		if (QI(t0))
		{
			t1 = (G->time - G->vr_agait_t0) < 2.0f;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// VR_AGT_Print(sprintf("ai: the shotgun lies %.0f from you", vlen(vr_agait_lying.origin - p.origin)));
		F(OFS_RETURN) = qbi::vlen(E(G->vr_agait_lying)->origin - E(p)->origin);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73995, "ai: the shotgun lies %.0f from you"), F(OFS_RETURN))));
		// VR_AGAIT_Begin();
		qc::VR_AGAIT_Begin();
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// p.velocity_x = 0;
	QSETF(p, fld::velocity, 746222, 0.0f);
	// p.velocity_y = 0;
	QSETF(p, fld::velocity_y, 746224, 0.0f);
	// p.health = 500;
	t0 = QF(QCPP_ADDRESS(p, fld::health, 746226));
	QCPP_STOREP(QI(t0), I(5172));
	// float alive = (g && g.health > 0);
	if (g_)
	{
		t0 = E(g_)->health > 0.0f;
	}
	alive = QF(g_) && t0;
	// float shots = alive ? g.vr_ag_total_shots - vr_agait_shots0 : 0;
	if (alive != 0.0f)
	{
		ternary_77505 = E(g_)->vr_ag_total_shots - G->vr_agait_shots0;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	shots = ternary_77505;
	// float t = time - vr_agait_t0;
	t = G->time - G->vr_agait_t0;
	// if(alive)
	if (alive != 0.0f)
	{
		// vr_agait_dsum = vr_agait_dsum + vlen(g.origin - p.origin);
		G->vr_agait_dsum = G->vr_agait_dsum + qbi::vlen(E(g_)->origin - E(p)->origin);
		// vr_agait_dn = vr_agait_dn + 1;
		G->vr_agait_dn = G->vr_agait_dn + 1.0f;
		// if(shots > 0 && vr_agait_first < 0)
		if ((shots > 0.0f) && (G->vr_agait_first < 0.0f))
		{
			// vr_agait_first = t;
			G->vr_agait_first = t;
		}
		// if(shots > vr_agait_aim_n && !vr_agait_native)
		t1 = !G->vr_agait_native;
		if ((shots > G->vr_agait_aim_n) && t1)
		{
			// vr_agait_aim_sum = vr_agait_aim_sum + vr_ag_last_aimdev; // (its last shot's aim off you)
			G->vr_agait_aim_sum = G->vr_agait_aim_sum + G->vr_ag_last_aimdev;
			// vr_agait_aim_n = shots;
			G->vr_agait_aim_n = shots;
		}
		// if(vr_ag_player_dmg > vr_agait_dmg)
		if (G->vr_ag_player_dmg > G->vr_agait_dmg)
		{
			// vr_agait_hits = vr_agait_hits + 1; // (a frame it hurt you: a volley one)
			G->vr_agait_hits = G->vr_agait_hits + 1.0f;
		}
		// if(g.vr_ag_seek)
		if (E(g_)->vr_ag_seek)
		{
			// vr_agait_went = 1;
			G->vr_agait_went = 1.0f;
		}
		// p.health = 500;
	}
	Ent (p).set (&qfields::health, 500.0f);
	// vr_agait_hp = p.health;
	G->vr_agait_hp = E(p)->health;
	// vr_agait_dmg = vr_ag_player_dmg;
	G->vr_agait_dmg = G->vr_ag_player_dmg;
	// float done = !alive;
	done = !alive;
	// if(vr_agait_kind == VR_AGAIT_REACT) { done = (done || (shots > 0) || (t > 6)); }
	if (G->vr_agait_kind == G->cVR_OffHand)
	{
		t1 = t > 6.0f;
		done = (done || (shots > 0.0f)) || t1;
		// else if(vr_agait_kind == VR_AGAIT_AIM) { done = (done || (shots >= VR_AGAIT_AIM_SHOTS) || (t > 90)); }
	}
	else if (G->vr_agait_kind == G->TRUE_)
	{
		t1 = t > 90.0f;
		done = (done || (shots >= G->IID_NAILS_)) || t1;
		// else if(vr_agait_kind == VR_AGAIT_PRESS) { done = (done || (t >= 8)); }
	}
	else if (G->vr_agait_kind == G->VR_ATT_DAGGER_)
	{
		done = done || (t >= 8.0f);
		// else if(vr_agait_kind == VR_AGAIT_BACK) { done = (done || (t >= 5)); }
	}
	else if (G->vr_agait_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		done = done || (t >= 5.0f);
		// else { done = (done || vr_agait_went || (t >= 4)); }
	}
	else
	{
		t1 = t >= 4.0f;
		done = (done || G->vr_agait_went) || t1;
		// if(!done)
	}
	if (!QI(done))
	{
		// return;
		return;
	}
	// float c = vr_agait_case;
	c = G->vr_agait_case;
	// float mean = vr_agait_dsum / max(1, vr_agait_dn);
	mean = G->vr_agait_dsum / qbi::max_(1.0f, G->vr_agait_dn);
	// string s = strcat("ai: ", vr_agait_name);
	s = QBUILTINI(qb::strcat, QSTR(73996, "ai: "), G->vr_agait_name);
	// float ok = TRUE;
	ok = G->TRUE_;
	// if(vr_agait_kind == VR_AGAIT_REACT)
	if (G->vr_agait_kind == G->cVR_OffHand)
	{
		// vr_agait_val[c] = vr_agait_first;
		qc::ArraySet_vr_agait_val(c, G->vr_agait_first);
		// float want = VR_AGAI_Reaction(); // (the case's skill still set)
		want = qc::VR_AGAI_Reaction();
		// s = strcat(s, sprintf(": waits %.2f s, first shot after %.2f s (reaction %.2f s)", vr_agait_gate, vr_agait_first, want));
		QBUILTIN(qb::sprintf, QSTR(73998, ": waits %.2f s, first shot after %.2f s (reaction %.2f s)"), G->vr_agait_gate, G->vr_agait_first, want);
		s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		// ok = (fabs(vr_agait_gate - want) < 0.02 && vr_agait_first >= want - 0.05 && vr_agait_first <= want + 2.5);
		t0 = qbi::fabs(G->vr_agait_gate - want) < 0.0199999996f;
		if (QI(t0))
		{
			t1 = G->vr_agait_first >= (want - 0.0500000007f);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = G->vr_agait_first <= (want + 2.5f);
		}
		ok = t0 && t1;
		// else if(vr_agait_kind == VR_AGAIT_AIM)
	}
	else if (G->vr_agait_kind == G->TRUE_)
	{
		// float aim = vr_agait_aim_sum / max(1, vr_agait_aim_n);
		aim = G->vr_agait_aim_sum / qbi::max_(1.0f, G->vr_agait_aim_n);
		// float dev = vr_fire_dev_sum / max(1, vr_fire_dev_n);
		dev = G->vr_fire_dev_sum / qbi::max_(1.0f, G->vr_fire_dev_n);
		// vr_agait_val[c] = vr_agait_native ? dev : aim + dev;
		if (G->vr_agait_native != 0.0f)
		{
			ternary_77515 = dev;
		}
		else
		{
			ternary_77515 = aim + dev;
		}
		qc::ArraySet_vr_agait_val(c, ternary_77515);
		// alive ? "" : " (it died)", aim, dev, vr_agait_hits));
		if (alive != 0.0f)
		{
			ternary_77516 = QSTR(53425, "");
		}
		else
		{
			ternary_77516 = QSTR(74000, " (it died)");
		}
		QBUILTIN(qb::sprintf, QSTR(73999, ": %g shots in %.1f s%s, aim off %.2f deg, pellets off it %.2..."), shots, t, ternary_77516, aim, dev, G->vr_agait_hits);
		s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		// ok = (shots >= VR_AGAIT_AIM_SHOTS || vr_agait_native);
		ok = (shots >= G->IID_NAILS_) || G->vr_agait_native;
		// if(c == 8) { ok = (ok && vr_agait_val[8] < 0.7 * vr_agait_val[7]); }
		if (c == 8.0f)
		{
			t0 = ok != 0.0f;
			if (QI(t0))
			{
				t0 = G->vr_agait_val[8] < (0.699999988f * G->vr_agait_val[7]);
			}
			ok = ok && t0;
		}
		// if(c == 9) { ok = (ok && vr_agait_val[9] > 1.4 * vr_agait_val[7]); }
		if (c == 9.0f)
		{
			t0 = ok != 0.0f;
			if (QI(t0))
			{
				t0 = G->vr_agait_val[9] > (1.39999998f * G->vr_agait_val[7]);
			}
			ok = ok && t0;
		}
		// if(c == 10) { ok = (ok && vr_agait_val[10] < vr_agait_val[7]); }
		if (c == 10.0f)
		{
			ok = ok && (G->vr_agait_val[10] < G->vr_agait_val[7]);
		}
		// if(c == 12) { ok = (ok && shots > 0 && vr_agait_val[12] > 1.25 * vr_agait_val[11]); }
		if (c == 12.0f)
		{
			t0 = ok && (shots > 0.0f);
			if (QI(t0))
			{
				t1 = G->vr_agait_val[12] > (1.25f * G->vr_agait_val[11]);
			}
			ok = t0 && t1;
		}
		// else if(vr_agait_kind == VR_AGAIT_PRESS)
	}
	else if (G->vr_agait_kind == G->VR_ATT_DAGGER_)
	{
		// vr_agait_val[c] = mean;
		qc::ArraySet_vr_agait_val(c, mean);
		// if(c == 13)
		if (c == 13.0f)
		{
			// vr_agait_press_shots = shots;
			G->vr_agait_press_shots = shots;
		}
		// s = strcat(s, sprintf(": mean distance %.0f, %g shots in 8 s", mean, shots));
		QBUILTIN(qb::sprintf, QSTR(74001, ": mean distance %.0f, %g shots in 8 s"), mean, shots);
		s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		// if(c == 14) { ok = (mean < vr_agait_val[13] - 20); }
		if (c == 14.0f)
		{
			ok = mean < (G->vr_agait_val[13] - 20.0f);
		}
		// if(c == 15) { ok = (mean > vr_agait_val[13] + 20); }
		if (c == 15.0f)
		{
			ok = mean > (G->vr_agait_val[13] + 20.0f);
		}
		// if(c == 16) { ok = shots > vr_agait_press_shots; }
		if (c == 16.0f)
		{
			ok = shots > G->vr_agait_press_shots;
		}
		// else if(vr_agait_kind == VR_AGAIT_BACK)
	}
	else if (G->vr_agait_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// float backs = vr_ag_range_backs - vr_agait_backs0;
		backs = G->vr_ag_range_backs - G->vr_agait_backs0;
		// vr_agait_val[c] = mean;
		qc::ArraySet_vr_agait_val(c, mean);
		// s = strcat(s, sprintf(": mean distance %.0f, %g steps backing off", mean, backs));
		QBUILTIN(qb::sprintf, QSTR(74002, ": mean distance %.0f, %g steps backing off"), mean, backs);
		s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		// if(c == 17) { ok = (backs > 0 && mean > 170); }
		if (c == 17.0f)
		{
			t1 = mean > 170.0f;
			ok = (backs > 0.0f) && t1;
		}
		// if(c == 18) { ok = backs == 0; }
		if (c == 18.0f)
		{
			ok = backs == 0.0f;
		}
		// if(c == 19) { ok = mean > vr_agait_val[17]; }
		if (c == 19.0f)
		{
			ok = mean > G->vr_agait_val[17];
		}
		// else
		// s = strcat(s, sprintf(": %s (after %.1f s)", vr_agait_went ? "went for the weapon" : "left it", t));
	}
	else
	{
		if (G->vr_agait_went != 0.0f)
		{
			ternary_77518 = QSTR(74004, "went for the weapon");
		}
		else
		{
			ternary_77518 = QSTR(74005, "left it");
		}
		QBUILTIN(qb::sprintf, QSTR(74003, ": %s (after %.1f s)"), ternary_77518, t);
		s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		// ok = ((c == 21 || c == 22) ? !vr_agait_went : vr_agait_went);
		t1 = c == 22.0f;
		if ((c == 21.0f) || t1)
		{
			ternary_77519 = QI(!G->vr_agait_went);
		}
		else
		{
			ternary_77519 = QI(G->vr_agait_went);
		}
		ok = QF(ternary_77519);
		// VR_AGT_Check(strcat(s, ":"), ok);
	}
	qc::VR_AGT_Check(QI(QBUILTINF(qb::strcat, s, QSTR(72407, ":"))), ok);
	// vr_agait_case = vr_agait_case + 1;
	G->vr_agait_case = G->vr_agait_case + 1.0f;
	// vr_agt_step = 1;
	G->vr_agt_step = 1.0f;
	// if(vr_agait_case >= VR_AGAIT_N || rint(cvar_hget(cvarh_scratch1)) > 0)
	if (G->vr_agait_case >= G->IID_ROCKETS_ || qbi::rint(qbi::cvar_hget(G->cvarh_scratch1)) > 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// VR_AGAIT_Defaults();
		qc::VR_AGAIT_Defaults();
		// VR_AGAIT_Table(); // (again at the end: the first can be lost to the map's load in a run's log)
		qc::VR_AGAIT_Table();
		// skill = vr_agait_skill0;
		G->skill = G->vr_agait_skill0;
		// cvar_set("skill", ftos(vr_agait_skill0));
		QBUILTIN(qb::ftos, G->vr_agait_skill0);
		QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), F(OFS_RETURN));
		// setorigin(p, vr_agait_start);
		QBUILTIN(qb::setorigin, p, G->vr_agait_start);
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	}
	// };
}

// vr_armedgrunt_ai_test.qc:357
void VR_AGLT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLT_Frame, 4);
	float t, speed, ternary, dir, ternary_77505, t0;
	int t1 = I(87717); // (read before written on a path: the VM's slot)
	int p, g_;
	glm::vec3 at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 120);
		G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(4.0f, 120.0f));
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_aglt_phase = 0;
		G->vr_aglt_phase = 0.0f;
		// vr_aglt_t0 = time;
		G->vr_aglt_t0 = G->time;
		// vr_aglt_home = '0 0 0';
		G->vr_aglt_home = glm::vec3(0.0f, 0.0f, 0.0f);
		// localcmd("vr_agrunt_lean_info clear\n");
		QBUILTIN(qb::localcmd, QSTR(74006, "vr_agrunt_lean_info clear\n"));
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// p.velocity_x = 0;
	QSETF(p, fld::velocity, 746537, 0.0f);
	// p.velocity_y = 0;
	QSETF(p, fld::velocity_y, 746539, 0.0f);
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!(g.flags & FL_ONGROUND) && time - vr_aglt_t0 < 2)
		t0 = !(float)((int)E(g_)->flags & (int)G->FL_ONGROUND_);
		if (QI(t0))
		{
			t1 = QI((G->time - G->vr_aglt_t0) < 2.0f);
		}
		if (t0 && QF(t1))
		{
			// return; // (landed first: its spawn's drop)
			return;
		}
		// g.think = SUB_Null; // (it stands; its weapon's think still poses it)
		Ent (g_).set (&qfields::think, G->SUB_Null);
		// g.nextthink = 0;
		Ent (g_).set (&qfields::nextthink, 0.0f);
		// g.velocity = '0 0 0';
		Ent (g_).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_aglt_home = g.origin;
		G->vr_aglt_home = E(g_)->origin;
		// makevectors(g.angles);
		QBUILTIN(qb::makevectors, E(g_)->angles);
		// vr_aglt_side = v_right;
		G->vr_aglt_side = G->v_right;
		// vr_aglt_side_z = 0;
		G->vr_aglt_side.z = 0.0f;
		// vr_aglt_t0 = time;
		G->vr_aglt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// "aglean lines; the turn's verdict: aglean twist):", vr_aglt_phase, cvar_hget(cvarh_vr_agrunt_strafe_lean),
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_strafe_lean);
		// cvar_hget(cvarh_vr_agrunt_strafe_turn)), g != world);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_strafe_turn);
		QBUILTIN(qb::sprintf, QSTR(74007, "lean: %g phases moved, vr_agrunt_strafe_lean %g, vr_agrunt_s..."), G->vr_aglt_phase, t0, F(OFS_RETURN));
		qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(g_ != G->world.ofs ()));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
		// return;
		return;
	}
	// float t = time - vr_aglt_t0;
	t = G->time - G->vr_aglt_t0;
	// float speed = vr_aglt_phase < 6 ? vr_aglt_phase * 20 : 0;
	if (G->vr_aglt_phase < 6.0f)
	{
		ternary = G->vr_aglt_phase * 20.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	speed = ternary;
	// float dir = (vr_aglt_phase & 1) ? -1 : 1;
	if ((float)((int)G->vr_aglt_phase & (int)1.0f) != 0.0f)
	{
		ternary_77505 = -1.0f;
	}
	else
	{
		ternary_77505 = 1.0f;
	}
	dir = ternary_77505;
	// vector at = g.origin + vr_aglt_side * (dir * speed * frametime);
	at = E(g_)->origin + (G->vr_aglt_side * ((dir * speed) * G->frametime));
	// if(fabs((at - vr_aglt_home) * vr_aglt_side) > 40)
	t0 = qbi::fabs(qdot(at - G->vr_aglt_home, G->vr_aglt_side)) > 40.0f;
	if (QI(t0))
	{
		// vr_aglt_side = -vr_aglt_side;
		G->vr_aglt_side = glm::vec3(0.0f, 0.0f, 0.0f) - G->vr_aglt_side;
		// at = g.origin + vr_aglt_side * (dir * speed * frametime);
		at = E(g_)->origin + (G->vr_aglt_side * ((dir * speed) * G->frametime));
	}
	// setorigin(g, at);
	QBUILTIN(qb::setorigin, g_, at);
	// if(cvar_hget(cvarh_scratch1) == 1 && (vr_aglt_phase == 4 || vr_aglt_phase == 0) && t >= VR_AGLT_SECS * 0.5 &&
	t0 = qbi::cvar_hget(G->cvarh_scratch1) == 1.0f;
	if (QI(t0))
	{
		t1 = QI((G->vr_aglt_phase == 4.0f) || (G->vr_aglt_phase == 0.0f));
	}
	t0 = t0 && QF(t1);
	t1 = QI(t >= 0.75f);
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// t - frametime < VR_AGLT_SECS * 0.5)
		t1 = QI((t - G->frametime) < 0.75f);
	}
	if (t0 && QF(t1))
	{
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
	}
	// if(t < VR_AGLT_SECS)
	if (t < G->VR_MELEE_GUN_LAND_)
	{
		// return;
		return;
	}
	// VR_AGT_Print(sprintf("lean: phase %g: %g u/s sideways done", vr_aglt_phase, speed));
	qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(74008, "lean: phase %g: %g u/s sideways done"), G->vr_aglt_phase, speed)));
	// vr_aglt_phase = vr_aglt_phase + 1;
	G->vr_aglt_phase = G->vr_aglt_phase + 1.0f;
	// vr_aglt_t0 = time;
	G->vr_aglt_t0 = G->time;
	// if(vr_aglt_phase < VR_AGLT_PHASES)
	if (G->vr_aglt_phase < G->AID_PLASMA_)
	{
		// return;
		return;
	}
	// localcmd("vr_agrunt_lean_info\n");
	QBUILTIN(qb::localcmd, QSTR(74009, "vr_agrunt_lean_info\n"));
	// vr_agt_step = 3;
	G->vr_agt_step = 3.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_agait_val ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_agait_val (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGAIT_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAIT_Setup (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAIT_Defaults ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAIT_Defaults ();
	QCPP_DONEG();
}
void VR_AGAIT_Table ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAIT_Table ();
	QCPP_DONEG();
}
void VR_AGAIT_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAIT_Begin ();
	QCPP_DONEG();
}
void VR_AGAIT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAIT_Frame ();
	QCPP_DONEG();
}
void VR_AGLT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGLT_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
