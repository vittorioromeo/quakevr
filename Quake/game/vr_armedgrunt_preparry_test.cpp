// vr_armedgrunt_preparry_test.cpp -- the game code of QuakeC's vr_armedgrunt_preparry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agpp_keep = 40428;
} // namespace g
namespace fld
{
constexpr int weapon2 = 125;
constexpr int vrbits0 = 343;
constexpr int handpos = 219;
constexpr int offhandpos = 242;
constexpr int handvel = 225;
constexpr int offhandvel = 248;
constexpr int weapon = 50;
constexpr int weaponinst = 129;
constexpr int vr_agg_state = 934;
constexpr int flags = 76;
constexpr int vr_agg_next = 938;
constexpr int vr_agg_wup0 = 941;
constexpr int vr_agg_wup1 = 942;
constexpr int vr_agg_wread0 = 943;
constexpr int vr_agg_wread1 = 944;
constexpr int vr_eshove_next = 2070;
constexpr int health = 48;
constexpr int pain_finished = 476;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int cvar = 38;
constexpr int localcmd = 39;
constexpr int strcat = 9630;
constexpr int cvar_set = 49;
constexpr int substring = 62;
} // namespace qb
} // namespace

namespace qc
{

// vr_armedgrunt_preparry_test.qc:53
void ArraySet_vr_agpp_keep (float indexs___, float value___)
{
	QCPP_ENTERF(25088, 2);
	// float vr_agpp_keep[28];   // ... as they were
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 28.0f))
		{
			if (indexs___ < 15.0f)
			{
				if (indexs___ < 8.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_agpp_keep[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_agpp_keep[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_agpp_keep[2] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->vr_agpp_keep[3] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 5.0f)
					{
						G->vr_agpp_keep[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_agpp_keep[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_agpp_keep[6] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 8.0f)
					{
						G->vr_agpp_keep[7] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 9.0f)
					{
						G->vr_agpp_keep[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_agpp_keep[9] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 11.0f)
				{
					G->vr_agpp_keep[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->vr_agpp_keep[11] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 13.0f)
				{
					G->vr_agpp_keep[12] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_agpp_keep[13] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 22.0f)
			{
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 15.0f)
					{
						G->vr_agpp_keep[14] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 16.0f)
					{
						G->vr_agpp_keep[15] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_agpp_keep[16] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->vr_agpp_keep[17] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 19.0f)
				{
					G->vr_agpp_keep[18] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 20.0f)
				{
					G->vr_agpp_keep[19] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 21.0f)
				{
					G->vr_agpp_keep[20] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 22.0f)
				{
					G->vr_agpp_keep[21] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_agpp_keep[22] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_agpp_keep[23] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 25.0f)
			{
				G->vr_agpp_keep[24] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 26.0f)
			{
				G->vr_agpp_keep[25] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 27.0f)
			{
				G->vr_agpp_keep[26] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 28.0f)
			{
				G->vr_agpp_keep[27] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:53
void ArrayGet_vr_agpp_keep (float __indexg)
{
	QCPP_ENTERF(25089, 2);
	// float vr_agpp_keep[28];   // ... as they were
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 15.0f)
		{
			if (__indexg < 8.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::vr_agpp_keep); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_agpp_keep + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_agpp_keep + 2); return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 3); return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 6); return;
				}
			}
			if (__indexg < 11.0f)
			{
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 7); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 9); return;
				}
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 10); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 11); return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 12); return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 13); return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 18.0f)
			{
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 14); return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_agpp_keep + 16); return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 17); return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 18); return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 19); return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 20); return;
			}
		}
		if (__indexg < 25.0f)
		{
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_agpp_keep + 23); return;
			}
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG(g::vr_agpp_keep + 24); return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG(g::vr_agpp_keep + 25); return;
		}
		if (__indexg < 27.0f)
		{
			QCPP_RETURNG(g::vr_agpp_keep + 26); return;
		}
		if (__indexg < 28.0f)
		{
			QCPP_RETURNG(g::vr_agpp_keep + 27); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 28.0f));
	QCPP_RETURNG(g::vr_agpp_keep + 27); return;
}


// vr_armedgrunt_preparry_test.qc:57
int VR_AGPP_KeepName (float i)
{
	QCPP_ENTERF(21091, 2);
	// if(i == 0) { return "vr_agrunt_preparry_chance"; }
	if (i == 0.0f)
	{
		return QRET(QSTR(51340, "vr_agrunt_preparry_chance"));
	}
	// if(i == 1) { return "vr_agrunt_preparry_interval"; }
	if (i == 1.0f)
	{
		return QRET(QSTR(51345, "vr_agrunt_preparry_interval"));
	}
	// if(i == 2) { return "vr_agrunt_preparry_delay_min"; }
	if (i == 2.0f)
	{
		return QRET(QSTR(51342, "vr_agrunt_preparry_delay_min"));
	}
	// if(i == 3) { return "vr_agrunt_preparry_delay_max"; }
	if (i == 3.0f)
	{
		return QRET(QSTR(51341, "vr_agrunt_preparry_delay_max"));
	}
	// if(i == 4) { return "vr_agrunt_preparry_guard_min"; }
	if (i == 4.0f)
	{
		return QRET(QSTR(51344, "vr_agrunt_preparry_guard_min"));
	}
	// if(i == 5) { return "vr_agrunt_preparry_guard_max"; }
	if (i == 5.0f)
	{
		return QRET(QSTR(51343, "vr_agrunt_preparry_guard_max"));
	}
	// if(i == 6) { return "vr_agrunt_preparry_recover_min"; }
	if (i == 6.0f)
	{
		return QRET(QSTR(51349, "vr_agrunt_preparry_recover_min"));
	}
	// if(i == 7) { return "vr_agrunt_preparry_recover_max"; }
	if (i == 7.0f)
	{
		return QRET(QSTR(51348, "vr_agrunt_preparry_recover_max"));
	}
	// if(i == 8) { return "vr_agrunt_windup_chance"; }
	if (i == 8.0f)
	{
		return QRET(QSTR(51525, "vr_agrunt_windup_chance"));
	}
	// if(i == 9) { return "vr_agrunt_windup_read"; }
	if (i == 9.0f)
	{
		return QRET(QSTR(51534, "vr_agrunt_windup_read"));
	}
	// if(i == 10) { return "vr_agrunt_windup_delay_min"; }
	if (i == 10.0f)
	{
		return QRET(QSTR(51527, "vr_agrunt_windup_delay_min"));
	}
	// if(i == 11) { return "vr_agrunt_windup_delay_max"; }
	if (i == 11.0f)
	{
		return QRET(QSTR(51526, "vr_agrunt_windup_delay_max"));
	}
	// if(i == 12) { return "vr_agrunt_windup_guard_min"; }
	if (i == 12.0f)
	{
		return QRET(QSTR(51529, "vr_agrunt_windup_guard_min"));
	}
	// if(i == 13) { return "vr_agrunt_windup_guard_max"; }
	if (i == 13.0f)
	{
		return QRET(QSTR(51528, "vr_agrunt_windup_guard_max"));
	}
	// if(i == 14) { return "vr_agrunt_windup_recover_min"; }
	if (i == 14.0f)
	{
		return QRET(QSTR(51537, "vr_agrunt_windup_recover_min"));
	}
	// if(i == 15) { return "vr_agrunt_windup_recover_max"; }
	if (i == 15.0f)
	{
		return QRET(QSTR(51536, "vr_agrunt_windup_recover_max"));
	}
	// if(i == 16) { return "vr_agrunt_windup_rearm"; }
	if (i == 16.0f)
	{
		return QRET(QSTR(51535, "vr_agrunt_windup_rearm"));
	}
	// if(i == 17) { return "vr_agrunt_pcat_fist_chance"; }
	if (i == 17.0f)
	{
		return QRET(QSTR(51312, "vr_agrunt_pcat_fist_chance"));
	}
	// if(i == 18) { return "vr_agrunt_pcat_fist_delay"; }
	if (i == 18.0f)
	{
		return QRET(QSTR(51313, "vr_agrunt_pcat_fist_delay"));
	}
	// if(i == 19) { return "vr_agrunt_pcat_fist_guard"; }
	if (i == 19.0f)
	{
		return QRET(QSTR(51314, "vr_agrunt_pcat_fist_guard"));
	}
	// if(i == 20) { return "vr_agrunt_pcat_fist_range"; }
	if (i == 20.0f)
	{
		return QRET(QSTR(51316, "vr_agrunt_pcat_fist_range"));
	}
	// if(i == 21) { return "vr_agrunt_pcat_fist_windup"; }
	if (i == 21.0f)
	{
		return QRET(QSTR(51317, "vr_agrunt_pcat_fist_windup"));
	}
	// if(i == 22) { return "vr_agrunt_pcat_fist_pre"; }
	if (i == 22.0f)
	{
		return QRET(QSTR(51315, "vr_agrunt_pcat_fist_pre"));
	}
	// if(i == 23) { return "vr_agrunt_strike_beat"; }
	if (i == 23.0f)
	{
		return QRET(QSTR(51430, "vr_agrunt_strike_beat"));
	}
	// if(i == 24) { return "vr_agrunt_preparry"; }
	if (i == 24.0f)
	{
		return QRET(QSTR(51339, "vr_agrunt_preparry"));
	}
	// if(i == 25) { return "vr_agrunt_windup_parry"; }
	if (i == 25.0f)
	{
		return QRET(QSTR(51532, "vr_agrunt_windup_parry"));
	}
	// if(i == 26) { return "vr_agrunt_react_parry"; }
	if (i == 26.0f)
	{
		return QRET(QSTR(51365, "vr_agrunt_react_parry"));
	}
	// if(i == 27) { return "vr_agrunt_parry"; }
	if (i == 27.0f)
	{
		return QRET(QSTR(51302, "vr_agrunt_parry"));
	}
	// return "";
	return QRET(QSTR(53425, ""));
}

// vr_armedgrunt_preparry_test.qc:91
void VR_AGPP_KeepAll (float restore)
{
	QCPP_ENTERF(21092, 1);
	float i;
	int n, ternary;
	// for(i = 0; i < VR_AGPP_KEEPS; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < G->SVC_FOUNDSECRET_)) break;
		// string n = VR_AGPP_KeepName(i);
		n = qc::VR_AGPP_KeepName(i);
		// if(!restore)
		if (!QI(restore))
		{
			// vr_agpp_keep[i] = cvar(n);
			QBUILTIN(qb::cvar, n);
			qc::ArraySet_vr_agpp_keep(i, F(OFS_RETURN));
			// else
			// localcmd(sprintf("%s%s %g\n", i < VR_AGPP_KEEP_CVARS ? "tune " : "", n, vr_agpp_keep[i]));
		}
		else
		{
			if (i < G->IID_NAILS_)
			{
				ternary = QSTR(73321, "tune ");
			}
			else
			{
				ternary = QSTR(53425, "");
			}
			qc::ArrayGet_vr_agpp_keep(i);
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73320, "%s%s %g\n"), ternary, n, F(OFS_RETURN)));
			// }
		}
		i = i + 1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:110
void VR_AGPP_Hands (int p, float closed)
{
	QCPP_ENTERF(21093, 2);
	int t0;
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand(p);
	// p.weapon2 = WID_FIST;
	QSETF(p, fld::weapon2, 727485, 0.0f);
	// p.vrbits0 = p.vrbits0 - (p.vrbits0 & (QVR_VRBITS0_MAINHAND_GRABBING | QVR_VRBITS0_OFFHAND_GRABBING));
	t0 = QI(E(p)->vrbits0 - (float)((int)E(p)->vrbits0 & (int)10.0f));
	QSETF(p, fld::vrbits0, 727491, QF(t0));
	// if(closed)
	if (closed != 0.0f)
	{
		// p.vrbits0 = p.vrbits0 | QVR_VRBITS0_MAINHAND_GRABBING;
		QSETF(p, fld::vrbits0, 727497, (float)((int)E(p)->vrbits0 | (int)G->FL_CLIENT_));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:123
void VR_AGPP_Place (int p, int g_, float pose)
{
	QCPP_ENTERF(21094, 1);
	float mu;
	glm::vec3 head, fw, rt, rest, at;
	// float mu = VRMetersToUnits();
	mu = qc::VRMetersToUnits();
	// vector head = VRGetHeadPos(p);
	head = qc::VRGetHeadPos(p);
	// vector fw = g.origin - head;
	fw = E(g_)->origin - head;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize(fw);
	// vector rt = VR_Cross(fw, '0 0 1');
	rt = qc::VR_Cross(fw, glm::vec3(0.0f, 0.0f, 1.0f));
	// vector rest = head + fw * 0.3 * mu - '0 0 1' * 0.5 * mu;
	rest = (head + ((fw * 0.300000012f) * mu)) - (glm::vec3(0.0f, 0.0f, 0.5f) * mu);
	// vector at = rest;
	at = rest;
	// if(pose == 1) { at = head + '0 0 1' * 0.15 * mu + rt * 0.1 * mu; }
	if (pose == 1.0f)
	{
		at = (head + (glm::vec3(0.0f, 0.0f, 0.150000006f) * mu)) + ((rt * 0.100000001f) * mu);
	}
	// if(pose == 2) { at = head + rt * 0.55 * mu - '0 0 1' * 0.2 * mu; }
	if (pose == 2.0f)
	{
		at = (head + ((rt * 0.550000012f) * mu)) - (glm::vec3(0.0f, 0.0f, 0.200000003f) * mu);
	}
	// p.handpos = at;
	QSETV3(p, fld::handpos, 727535, at);
	// p.offhandpos = rest - rt * 0.2 * mu;
	QSETV3(p, fld::offhandpos, 727540, rest - ((rt * 0.200000003f) * mu));
	// p.handvel = '0 0 0';
	QSETV3(p, fld::handvel, 727542, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.offhandvel = '0 0 0';
	QSETV3(p, fld::offhandvel, 727544, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:142
int VR_AGPP_Setup (float t, float c)
{
	QCPP_ENTERF(21095, 3);
	float ternary, ternary_77503;
	int s;
	// string s = "tune vr_agrunt_pcat_fist_chance 1; tune vr_agrunt_pcat_fist_delay 1; tune vr_agrunt_pcat_fist_guard 1; "
	s = QSTR(73323, "tune vr_agrunt_pcat_fist_chance 1; tune vr_agrunt_pcat_fist_...");
	// if(t == 96)
	if (t == 96.0f)
	{
		// s = strcat(s, "vr_agrunt_preparry 1; vr_agrunt_windup_parry 0; tune vr_agrunt_preparry_interval 0.1\n");
		s = QBUILTINI(qb::strcat, s, QSTR(73324, "vr_agrunt_preparry 1; vr_agrunt_windup_parry 0; tune vr_agru..."));
		// s = strcat(s, sprintf("tune vr_agrunt_preparry_chance %g\n", c == 5 ? 0 : 1));
		if (c == 5.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(73325, "tune vr_agrunt_preparry_chance %g\n"), ternary);
		s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		// if(c == 7)
		if (c == 7.0f)
		{
			// "tune vr_agrunt_preparry_recover_min 0.2; tune vr_agrunt_preparry_recover_max 0.5\n");
			s = QBUILTINI(qb::strcat, s, QSTR(73326, "tune vr_agrunt_preparry_delay_min 0.1; tune vr_agrunt_prepar..."));
			// return s;
			return QRET(s);
		}
		// "tune vr_agrunt_preparry_recover_min 0.6; tune vr_agrunt_preparry_recover_max 0.6\n");
		s = QBUILTINI(qb::strcat, s, QSTR(73327, "tune vr_agrunt_preparry_delay_min 0.2; tune vr_agrunt_prepar..."));
		// return s;
		return QRET(s);
	}
	// s = strcat(s, "vr_agrunt_preparry 0; vr_agrunt_windup_parry 1; tune vr_agrunt_windup_read 0.08; tune vr_agrunt_windup_rearm 1\n");
	s = QBUILTINI(qb::strcat, s, QSTR(73328, "vr_agrunt_preparry 0; vr_agrunt_windup_parry 1; tune vr_agru..."));
	// if(c == 5)
	if (c == 5.0f)
	{
		// "tune vr_agrunt_preparry_delay_min 0.1; tune vr_agrunt_preparry_delay_max 0.3\n");
		return QRET(QBUILTINI(qb::strcat, s, QSTR(73329, "tune vr_agrunt_windup_chance 0.5; tune vr_agrunt_preparry_ch...")));
	}
	// s = strcat(s, sprintf("tune vr_agrunt_windup_chance %g\n", c == 4 ? 0 : 1));
	if (c == 4.0f)
	{
		ternary_77503 = 0.0f;
	}
	else
	{
		ternary_77503 = 1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(73330, "tune vr_agrunt_windup_chance %g\n"), ternary_77503);
	s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
	// "tune vr_agrunt_windup_recover_min 0.6; tune vr_agrunt_windup_recover_max 0.6\n");
	return QRET(QBUILTINI(qb::strcat, s, QSTR(73331, "tune vr_agrunt_windup_delay_min 0.15; tune vr_agrunt_windup_...")));
}

// vr_armedgrunt_preparry_test.qc:177
float VR_AGPP_Cases (float t)
{
	QCPP_ENTERF(21096, 2);
	float ternary;
	// float(float t) VR_AGPP_Cases = { return t == 96 ? 8 : 6; };
	if (t == 96.0f)
	{
		ternary = 8.0f;
		return QRET(ternary);
	}
	ternary = 6.0f;
	return QRET(ternary);
}

// vr_armedgrunt_preparry_test.qc:180
int VR_AGPP_Name (float t, float c)
{
	QCPP_ENTERF(21097, 2);
	// if(t == 96)
	if (t == 96.0f)
	{
		// if(c == 0) { return "96.0 shove ready: no guard"; }
		if (c == 0.0f)
		{
			return QRET(QSTR(73332, "96.0 shove ready: no guard"));
		}
		// if(c == 1) { return "96.1 shove cooling: guard 0.2 s after the roll, 0.8 s; strike in it parried, in the recovery disarms"; }
		if (c == 1.0f)
		{
			return QRET(QSTR(73333, "96.1 shove cooling: guard 0.2 s after the roll, 0.8 s; strik..."));
		}
		// if(c == 2) { return "96.2 recovery 0.6 s, then the guard again"; }
		if (c == 2.0f)
		{
			return QRET(QSTR(73334, "96.2 recovery 0.6 s, then the guard again"));
		}
		// if(c == 3) { return "96.3 punch through its barrel: in the guard parried, in the recovery disarmed in full"; }
		if (c == 3.0f)
		{
			return QRET(QSTR(73335, "96.3 punch through its barrel: in the guard parried, in the ..."));
		}
		// if(c == 4) { return "96.4 176 units off: no guard"; }
		if (c == 4.0f)
		{
			return QRET(QSTR(73336, "96.4 176 units off: no guard"));
		}
		// if(c == 5) { return "96.5 chance 0: never"; }
		if (c == 5.0f)
		{
			return QRET(QSTR(73337, "96.5 chance 0: never"));
		}
		// if(c == 6) { return "96.6 a sword grunt, shove ready: guards"; }
		if (c == 6.0f)
		{
			return QRET(QSTR(73338, "96.6 a sword grunt, shove ready: guards"));
		}
		// return "96.7 random times within their ranges";
		return QRET(QSTR(73339, "96.7 random times within their ranges"));
	}
	// if(c == 0) { return "98.0 hand at rest: no guard"; }
	if (c == 0.0f)
	{
		return QRET(QSTR(73340, "98.0 hand at rest: no guard"));
	}
	// if(c == 1) { return "98.1 raised overhead: guard after read + delay, 0.5 s; bait, strike in the recovery disarms"; }
	if (c == 1.0f)
	{
		return QRET(QSTR(73341, "98.1 raised overhead: guard after read + delay, 0.5 s; bait,..."));
	}
	// if(c == 2) { return "98.2 held overhead: one guard; lowered and raised again: a second"; }
	if (c == 2.0f)
	{
		return QRET(QSTR(73342, "98.2 held overhead: one guard; lowered and raised again: a s..."));
	}
	// if(c == 3) { return "98.3 cocked to the side: guards"; }
	if (c == 3.0f)
	{
		return QRET(QSTR(73343, "98.3 cocked to the side: guards"));
	}
	// if(c == 4) { return "98.4 chance 0: one roll, no guard"; }
	if (c == 4.0f)
	{
		return QRET(QSTR(73344, "98.4 chance 0: one roll, no guard"));
	}
	// return "98.5 an axe raised: parried more often and sooner than a shotgun";
	return QRET(QSTR(73345, "98.5 an axe raised: parried more often and sooner than a sho..."));
}

// vr_armedgrunt_preparry_test.qc:202
void VR_AGPP_Track (int g_)
{
	QCPP_ENTERF(21098, 3);
	float s;
	// float s = g.vr_agg_state;
	s = E(g_)->vr_agg_state;
	// if(s == vr_agpp_prev)
	if (s == G->vr_agpp_prev)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(s == 1) { vr_agpp_t1 = time; }
	if (s == 1.0f)
	{
		G->vr_agpp_t1 = G->time;
	}
	// if(s == 2) { vr_agpp_tR = time; vr_agpp_raises = vr_agpp_raises + 1; }
	if (s == 2.0f)
	{
		G->vr_agpp_tR = G->time;
		G->vr_agpp_raises = G->vr_agpp_raises + 1.0f;
	}
	// if(s == 3) { vr_agpp_tD = time; }
	if (s == 3.0f)
	{
		G->vr_agpp_tD = G->time;
	}
	// if(vr_agpp_prev == 3) { vr_agpp_tE = time; } // (its recovery over: idle, or a roll won at once)
	if (G->vr_agpp_prev == 3.0f)
	{
		G->vr_agpp_tE = G->time;
	}
	// vr_agpp_prev = s;
	G->vr_agpp_prev = s;
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:216
float VR_AGPP_In (float x, float lo, float hi)
{
	QCPP_ENTERF(21099, 3);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float t0;
	// float(float x, float lo, float hi) VR_AGPP_In = { return x >= lo - VR_AGPP_FRAME * 1.5 && x <= hi + VR_AGPP_FRAME * 1.5; };
	t0 = x >= (lo - 0.020849999f);
	if (QI(t0))
	{
		t1 = x <= (hi + 0.020849999f);
	}
	return QRET(t0 && t1);
}

// vr_armedgrunt_preparry_test.qc:220
void VR_AGPP_Note (float ok, int what)
{
	QCPP_ENTERF(21100, 4);
	float t1;
	int ternary;
	// vr_agpp_ok = (vr_agpp_ok && ok);
	G->vr_agpp_ok = G->vr_agpp_ok && ok;
	// VR_AGT_Print(sprintf("  guard %g.%g: %s%s", cvar_hget(cvarh_vr_agrunt_test), vr_agpp_case, (ok ? "" : "[x] "), what));
	t1 = qbi::cvar_hget(G->cvarh_vr_agrunt_test);
	if (ok != 0.0f)
	{
		ternary = QSTR(53425, "");
	}
	else
	{
		ternary = QSTR(73348, "[x] ");
	}
	qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73347, "  guard %g.%g: %s%s"), t1, G->vr_agpp_case, ternary, what)));
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:227
void VR_AGPP_Strike (int g_)
{
	QCPP_ENTERF(21101, 3);
	float step, t0;
	int w;
	glm::vec3 along, side, bar;
	// entity w = g.vr_ag_prop;
	w = E(g_)->vr_ag_prop;
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine(w);
	// vector along = normalize(vr_ag_wb - vr_ag_wa);
	along = qbi::normalize(G->vr_ag_wb - G->vr_ag_wa);
	// vector side = normalize(VR_Cross(along, '0 0 1'));
	side = qbi::normalize(qc::VR_Cross(along, glm::vec3(0.0f, 0.0f, 1.0f)));
	// vector bar = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * 0.75;
	bar = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * 0.75f);
	// float step = 6 * VRMetersToUnits() / 72;
	t0 = 6.0f * qc::VRMetersToUnits();
	step = t0 / 72.0f;
	// VR_AGST_Blow(bar + side * step * 0.5, '0 0 0', bar - side * step * 0.5, '0 0 0', 1, side * -1, 6, TRUE, VR_MTHING_FIST);
	F(54559) = G->cVR_OffHand;
	QCALL(qc::VR_AGST_Blow, bar + ((side * step) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), bar - ((side * step) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, side * -1.0f, 6.0f, G->TRUE_);
	// VR_AG_WeaponStruck(g, w);
	qc::VR_AG_WeaponStruck(g_, w);
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:240
float VR_AGPP_Punch (int g_)
{
	QCPP_ENTERF(21102, 3);
	float step, t0;
	int w;
	glm::vec3 along, side, bar, a, b, v0;
	// entity w = g.vr_ag_prop;
	w = E(g_)->vr_ag_prop;
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine(w);
	// vector along = normalize(vr_ag_wb - vr_ag_wa);
	along = qbi::normalize(G->vr_ag_wb - G->vr_ag_wa);
	// vector side = normalize(VR_Cross(along, '0 0 1'));
	side = qbi::normalize(qc::VR_Cross(along, glm::vec3(0.0f, 0.0f, 1.0f)));
	// vector bar = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * 0.75;
	bar = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * 0.75f);
	// float step = 6 * VRMetersToUnits() / 72;
	t0 = 6.0f * qc::VRMetersToUnits();
	step = t0 / 72.0f;
	// vector a = bar + side * step * 0.5;
	a = bar + ((side * step) * 0.5f);
	// vector b = bar - side * step * 0.5;
	b = bar - ((side * step) * 0.5f);
	// VR_AGST_Blow(a, '0 0 0', b, '0 0 0', 1, normalize(b - a), 6, TRUE, VR_MTHING_FIST);
	QSETV(OFS_RETURN, qbi::normalize(b - a));
	F(54559) = G->cVR_OffHand;
	QCALL(qc::VR_AGST_Blow, a, glm::vec3(0.0f, 0.0f, 0.0f), b, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, QV(OFS_RETURN), 6.0f, G->TRUE_);
	// return VR_AGST_Melee(g, VR_AGPT2_At(g, VR_AGPar_Chest(g)), normalize(b - a));
	QSETV(OFS_RETURN, qc::VR_AGPar_Chest(g_));
	QSETV(OFS_RETURN, qc::VR_AGPT2_At(g_, QV(OFS_RETURN)));
	v0 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qbi::normalize(b - a));
	return QRET(qc::VR_AGST_Melee(g_, v0, QV(OFS_RETURN)));
}

// vr_armedgrunt_preparry_test.qc:256
float VR_AGPP_Rolls (int g_, float wid, float kind, float n)
{
	QCPP_ENTERF(21103, 10);
	float won, sum, i, ternary;
	int p, t0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// p.weapon = wid;
	QSETF(p, fld::weapon, 727784, wid);
	// p.weaponinst = world;
	QSETI(p, fld::weaponinst, 727786, G->world);
	// float won = 0;
	won = 0.0f;
	// float sum = 0;
	sum = 0.0f;
	// vr_agpp_d_lo = 100;
	G->vr_agpp_d_lo = 100.0f;
	// vr_agpp_d_hi = 0;
	G->vr_agpp_d_hi = 0.0f;
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// g.vr_agg_state = 0;
		QSETF(g_, fld::vr_agg_state, 727795, 0.0f);
		// if(VR_AGG_Roll(g, p, cVR_MainHand, kind))
		t0 = QI(qc::VR_AGG_Roll(g_, p, G->TRUE_, kind) != 0.0f);
		if (t0)
		{
			// won = won + 1;
			won = won + 1.0f;
			// sum = sum + vr_agg_last_delay;
			sum = sum + G->vr_agg_last_delay;
			// vr_agpp_d_lo = min(vr_agpp_d_lo, vr_agg_last_delay);
			G->vr_agpp_d_lo = qbi::min_(G->vr_agpp_d_lo, G->vr_agg_last_delay);
			// vr_agpp_d_hi = max(vr_agpp_d_hi, vr_agg_last_delay);
			G->vr_agpp_d_hi = qbi::max_(G->vr_agpp_d_hi, G->vr_agg_last_delay);
		}
		// }
		i = i + 1.0f;
	}
	// g.vr_agg_state = 0;
	QSETF(g_, fld::vr_agg_state, 727816, 0.0f);
	// p.weapon = WID_FIST;
	QSETF(p, fld::weapon, 727818, 0.0f);
	// vr_agpp_tE = won > 0 ? sum / won : 0;
	if (won > 0.0f)
	{
		ternary = sum / won;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agpp_tE = ternary;
	// return won / n;
	return QRET(won / n);
}

// vr_armedgrunt_preparry_test.qc:286
void VR_AGPP_Frame (float t)
{
	QCPP_ENTERF(21104, 4);
	float wid, ternary, tuned, ternary_77506, t0;
	int ternary_77505 = I(77505); // (read before written on a path: the VM's slot)
	int t1 = I(87717); // (read before written on a path: the VM's slot)
	int p, g_;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agpp_case == 0)
		if (G->vr_agpp_case == 0.0f)
		{
			// VR_AGPP_KeepAll(FALSE);
			qc::VR_AGPP_KeepAll(G->cVR_OffHand);
			// p.flags = p.flags | FL_NOTARGET;
			QSETF(p, fld::flags, 727838, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		}
		// if(vr_agpp_case >= VR_AGPP_Cases(t))
		F(OFS_RETURN) = qc::VR_AGPP_Cases(t);
		if (G->vr_agpp_case >= F(OFS_RETURN))
		{
			// VR_AGPP_KeepAll(TRUE);
			qc::VR_AGPP_KeepAll(G->TRUE_);
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear();
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			QSETF(p, fld::flags, 727851, t0);
			// p.vrbits0 = p.vrbits0 - (p.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
			t0 = E(p)->vrbits0 - (float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_);
			QSETF(p, fld::vrbits0, 727857, t0);
			// vr_agpp_case = 0;
			G->vr_agpp_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// VR_AGPP_Hands(p, t == 98);
		qc::VR_AGPP_Hands(p, float(t == 98.0f));
		// localcmd(VR_AGPP_Setup(t, vr_agpp_case));
		QBUILTIN(qb::localcmd, QF(qc::VR_AGPP_Setup(t, G->vr_agpp_case)));
		// float wid = WID_SHOTGUN;
		wid = 4.0f;
		// if(t == 96 && vr_agpp_case == 6) { wid = WID_SWORD; }
		if ((t == 96.0f) && (G->vr_agpp_case == 6.0f))
		{
			wid = 13.0f;
		}
		// vr_agt_grunt = VR_AGT_Spawn(wid, (t == 96 && vr_agpp_case == 4) ? 200 : 60);
		if ((t == 96.0f) && (G->vr_agpp_case == 4.0f))
		{
			ternary = 200.0f;
		}
		else
		{
			ternary = 60.0f;
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn(wid, ternary);
		// vr_agpp_until = time + 5;
		G->vr_agpp_until = G->time + 5.0f;
		// vr_agpp_ok = TRUE;
		G->vr_agpp_ok = G->TRUE_;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGPP_Hands(p, t == 98);
		qc::VR_AGPP_Hands(p, float(t == 98.0f));
		// if(t == 98) { VR_AGPP_Place(p, g, 0); }
		if (t == 98.0f)
		{
			qc::VR_AGPP_Place(p, g_, 0.0f);
		}
		// float tuned = cvar_hget(cvarh_vr_agrunt_pcat_fist_pre) == 1 && cvar_hget(cvarh_vr_agrunt_react_parry) == 0 &&
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_pcat_fist_pre) == 1.0f;
		if (QI(t0))
		{
			t1 = QI(qbi::cvar_hget(G->cvarh_vr_agrunt_react_parry) == 0.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			// (t == 96 ? cvar_hget(cvarh_vr_agrunt_preparry_interval) == 0.1 : cvar_hget(cvarh_vr_agrunt_windup_rearm) == 1);
			if (t == 96.0f)
			{
				ternary_77505 = QI(qbi::cvar_hget(G->cvarh_vr_agrunt_preparry_interval) == 0.100000001f);
			}
			else
			{
				ternary_77505 = QI(qbi::cvar_hget(G->cvarh_vr_agrunt_windup_rearm) == 1.0f);
			}
		}
		tuned = t0 && QF(ternary_77505);
		// if(!(g.takedamage && g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && tuned))
		t0 = E(g_)->takedamage;
		t1 = E(g_)->vr_ag_prop;
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(E(g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f);
		}
		if (!((t0 && QF(t1)) && tuned))
		{
			// if(time > vr_agpp_until)
			if (G->time > G->vr_agpp_until)
			{
				// VR_AGT_Check(sprintf("guard %s: timed out (takedamage %g, weapon %g, tuned %g)", VR_AGPP_Name(t, vr_agpp_case),
				I(OFS_RETURN) = qc::VR_AGPP_Name(t, G->vr_agpp_case);
				// g.takedamage, g.vr_ag_prop != world, tuned), FALSE);
				F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(73349, "guard %s: timed out (takedamage %g, weapon %g, tuned %g)"), F(OFS_RETURN), E(g_)->takedamage, float(E(g_)->vr_ag_prop != G->world), tuned);
				F(OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL(727952, 2, qct::VR_AGT_Check);
				// vr_agt_step = 3;
				G->vr_agt_step = 3.0f;
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGST_Hold(g, 1); // (aware of you, its parry down)
		qc::VR_AGST_Hold(g_, 1.0f);
		// g.vr_agg_state = 0;
		QSETF(g_, fld::vr_agg_state, 727958, 0.0f);
		// g.vr_agg_next = 0;
		QSETF(g_, fld::vr_agg_next, 727960, 0.0f);
		// g.vr_agg_wup0 = 0;
		QSETF(g_, fld::vr_agg_wup0, 727962, 0.0f);
		// g.vr_agg_wup1 = 0;
		QSETF(g_, fld::vr_agg_wup1, 727964, 0.0f);
		// g.vr_agg_wread0 = 0;
		QSETF(g_, fld::vr_agg_wread0, 727966, 0.0f);
		// g.vr_agg_wread1 = 0;
		QSETF(g_, fld::vr_agg_wread1, 727968, 0.0f);
		// g.vr_eshove_next = (t == 96 && (vr_agpp_case == 0 || vr_agpp_case == 6)) ? 0 : (time + 1000);
		t0 = t == 96.0f;
		if (QI(t0))
		{
			t1 = QI((G->vr_agpp_case == 0.0f) || (G->vr_agpp_case == 6.0f));
		}
		if (t0 && QF(t1))
		{
			ternary_77506 = 0.0f;
		}
		else
		{
			ternary_77506 = G->time + 1000.0f;
		}
		QSETF(g_, fld::vr_eshove_next, 727980, ternary_77506);
		// vr_agpp_t0 = time;
		G->vr_agpp_t0 = G->time;
		// vr_agpp_prev = 0;
		G->vr_agpp_prev = 0.0f;
		// vr_agpp_t1 = 0;
		G->vr_agpp_t1 = 0.0f;
		// vr_agpp_tR = 0;
		G->vr_agpp_tR = 0.0f;
		// vr_agpp_tD = 0;
		G->vr_agpp_tD = 0.0f;
		// vr_agpp_tE = 0;
		G->vr_agpp_tE = 0.0f;
		// vr_agpp_raises = 0;
		G->vr_agpp_raises = 0.0f;
		// vr_agpp_rolls0 = vr_agg_rolls;
		G->vr_agpp_rolls0 = G->vr_agg_rolls;
		// vr_agpp_sub = 0;
		G->vr_agpp_sub = 0.0f;
		// vr_agpp_tRaise = 0;
		G->vr_agpp_tRaise = 0.0f;
		// vr_agpp_pose = 0;
		G->vr_agpp_pose = 0.0f;
		// vr_agpp_n0 = vr_agpar_n;
		G->vr_agpp_n0 = G->vr_agpar_n;
		// vr_agpp_d_lo = 100;
		G->vr_agpp_d_lo = 100.0f;
		// vr_agpp_d_hi = 0;
		G->vr_agpp_d_hi = 0.0f;
		// vr_agpp_until = time + 10;
		G->vr_agpp_until = G->time + 10.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AGPP_Hands(p, t == 98);
		qc::VR_AGPP_Hands(p, float(t == 98.0f));
		// if(g.vr_ag_prop)
		if (E(g_)->vr_ag_prop)
		{
			// g.health = 1000;
			QSETF(g_, fld::health, 728007, 1000.0f);
			// g.pain_finished = 0;
			QSETF(g_, fld::pain_finished, 728009, 0.0f);
		}
		// VR_AGPP_Track(g);
		qc::VR_AGPP_Track(g_);
		// if(time > vr_agpp_until)
		if (G->time > G->vr_agpp_until)
		{
			// VR_AGPP_Note(FALSE, sprintf("timed out at its step %g (state %g)", vr_agpp_sub, g.vr_agg_state));
			QBUILTIN(qb::sprintf, QSTR(73350, "timed out at its step %g (state %g)"), G->vr_agpp_sub, E(g_)->vr_agg_state);
			qc::VR_AGPP_Note(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// else if(t == 96)
		}
		else if (t == 96.0f)
		{
			// VR_AGPP_Case95(g, vr_agpp_case);
			qc::VR_AGPP_Case95(g_, G->vr_agpp_case);
			// else
			// VR_AGPP_Case96(g, vr_agpp_case);
		}
		else
		{
			qc::VR_AGPP_Case96(g_, G->vr_agpp_case);
			// if(vr_agt_step == 3)
		}
		if (G->vr_agt_step == 3.0f)
		{
			// VR_AGT_Check(sprintf("guard %s", VR_AGPP_Name(t, vr_agpp_case)), vr_agpp_ok);
			I(OFS_RETURN) = qc::VR_AGPP_Name(t, G->vr_agpp_case);
			F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(73351, "guard %s"), F(OFS_RETURN));
			F(OFS_PARM1) = G->vr_agpp_ok;
			QCPP_CALL(728043, 2, qct::VR_AGT_Check);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove(g_);
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_agpp_case = vr_agpp_case + 1;
	G->vr_agpp_case = G->vr_agpp_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:397
void VR_AGPP_Case95 (int g_, float c)
{
	QCPP_ENTERF(21105, 8);
	float el, rolls, d, gd, rd, dl, n0, dmg, kept, gt, dmg2, kept2, rt, again, t0, t1;
	int ternary, lab, ternary_77510, ternary_77513, ternary_77515, ternary_77518;
	// float el = time - vr_agpp_t0;
	el = G->time - G->vr_agpp_t0;
	// float rolls = vr_agg_rolls - vr_agpp_rolls0;
	rolls = G->vr_agg_rolls - G->vr_agpp_rolls0;
	// if(c == 0 || c == 4 || c == 5)
	t0 = (c == 0.0f) || (c == 4.0f);
	t1 = c == 5.0f;
	if (t0 || t1)
	{
		// if(el < 1)
		if (el < 1.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGPP_Note(vr_agpp_raises == 0 && vr_agpp_t1 == 0, sprintf("guards %g", vr_agpp_raises));
		t0 = (G->vr_agpp_raises == 0.0f) && (G->vr_agpp_t1 == 0.0f);
		QBUILTIN(qb::sprintf, QSTR(73352, "guards %g"), G->vr_agpp_raises);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// VR_AGPP_Note(c == 5 ? rolls >= 8 : rolls == 0, sprintf("rolls %g in 1 s", rolls));
		if (c == 5.0f)
		{
			ternary = QI(rolls >= 8.0f);
		}
		else
		{
			ternary = QI(rolls == 0.0f);
		}
		QBUILTIN(qb::sprintf, QSTR(73353, "rolls %g in 1 s"), rolls);
		qc::VR_AGPP_Note(QF(ternary), QI(F(OFS_RETURN)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(c == 6)
	if (c == 6.0f)
	{
		// if(vr_agpp_raises > 0)
		if (G->vr_agpp_raises > 0.0f)
		{
			// VR_AGPP_Note(TRUE, sprintf("raised %.2f s in", vr_agpp_tR - vr_agpp_t0));
			QBUILTIN(qb::sprintf, QSTR(73354, "raised %.2f s in"), G->vr_agpp_tR - G->vr_agpp_t0);
			qc::VR_AGPP_Note(G->TRUE_, QI(F(OFS_RETURN)));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(el > 1)
		if (el > 1.0f)
		{
			// VR_AGPP_Note(FALSE, "no guard in 1 s");
			qc::VR_AGPP_Note(G->cVR_OffHand, QSTR(73355, "no guard in 1 s"));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(c == 7)
	if (c == 7.0f)
	{
		// if(vr_agpp_sub < 4)
		if (G->vr_agpp_sub < 4.0f)
		{
			// if(g.vr_agg_state == 2 && vr_agpp_raises == vr_agpp_sub + 1 && vr_agpp_tR == time)
			t0 = E(g_)->vr_agg_state == 2.0f;
			if (QI(t0))
			{
				t1 = G->vr_agpp_raises == (G->vr_agpp_sub + 1.0f);
			}
			t0 = t0 && t1;
			if (t0 && (G->vr_agpp_tR == G->time))
			{
				// float d = vr_agpp_tR - vr_agpp_t1;
				d = G->vr_agpp_tR - G->vr_agpp_t1;
				// vr_agpp_d_lo = min(vr_agpp_d_lo, d);
				G->vr_agpp_d_lo = qbi::min_(G->vr_agpp_d_lo, d);
				// vr_agpp_d_hi = max(vr_agpp_d_hi, d);
				G->vr_agpp_d_hi = qbi::max_(G->vr_agpp_d_hi, d);
				// VR_AGPP_Note(VR_AGPP_In(d, 0.1, 0.4), sprintf("delay %.3f", d));
				F(OFS_RETURN) = qc::VR_AGPP_In(d, 0.100000001f, 0.400000006f);
				t0 = F(OFS_RETURN);
				QBUILTIN(qb::sprintf, QSTR(73356, "delay %.3f"), d);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			}
			// if(g.vr_agg_state == 3 && vr_agpp_tD == time)
			if ((E(g_)->vr_agg_state == 3.0f) && (G->vr_agpp_tD == G->time))
			{
				// float gd = vr_agpp_tD - vr_agpp_tR;
				gd = G->vr_agpp_tD - G->vr_agpp_tR;
				// VR_AGPP_Note(VR_AGPP_In(gd, 0.3, 0.6), sprintf("guard %.3f", gd));
				F(OFS_RETURN) = qc::VR_AGPP_In(gd, 0.300000012f, 0.600000024f);
				t0 = F(OFS_RETURN);
				QBUILTIN(qb::sprintf, QSTR(73357, "guard %.3f"), gd);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			}
			// if(g.vr_agg_state <= 1 && vr_agpp_tE == time && vr_agpp_tD > 0)
			t0 = (E(g_)->vr_agg_state <= 1.0f) && (G->vr_agpp_tE == G->time);
			if (t0 && (G->vr_agpp_tD > 0.0f))
			{
				// float rd = vr_agpp_tE - vr_agpp_tD;
				rd = G->vr_agpp_tE - G->vr_agpp_tD;
				// VR_AGPP_Note(VR_AGPP_In(rd, 0.2, 0.5), sprintf("recovery %.3f", rd));
				F(OFS_RETURN) = qc::VR_AGPP_In(rd, 0.200000003f, 0.5f);
				t0 = F(OFS_RETURN);
				QBUILTIN(qb::sprintf, QSTR(73358, "recovery %.3f"), rd);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
				// vr_agpp_sub = vr_agpp_sub + 1;
				G->vr_agpp_sub = G->vr_agpp_sub + 1.0f;
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGPP_Note(vr_agpp_d_hi - vr_agpp_d_lo > VR_AGPP_FRAME * 1.5, sprintf("delays %.3f-%.3f (not all one)",
		t0 = (G->vr_agpp_d_hi - G->vr_agpp_d_lo) > 0.020849999f;
		// vr_agpp_d_lo, vr_agpp_d_hi));
		QBUILTIN(qb::sprintf, QSTR(73359, "delays %.3f-%.3f (not all one)"), G->vr_agpp_d_lo, G->vr_agpp_d_hi);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agpp_sub == 0)
	if (G->vr_agpp_sub == 0.0f)
	{
		// if(g.vr_agg_state == 2 && g.vr_agpar_w >= 0.9)
		t0 = E(g_)->vr_agg_state == 2.0f;
		if (QI(t0))
		{
			t1 = E(g_)->vr_agpar_w >= 0.899999976f;
		}
		if (t0 && t1)
		{
			// float dl = vr_agpp_tR - vr_agpp_t1;
			dl = G->vr_agpp_tR - G->vr_agpp_t1;
			// VR_AGPP_Note(VR_AGPP_In(dl, 0.2, 0.2), sprintf("raised %.3f s after the roll", dl));
			F(OFS_RETURN) = qc::VR_AGPP_In(dl, 0.200000003f, 0.200000003f);
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(73360, "raised %.3f s after the roll"), dl);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			// if(c == 1)
			if (c == 1.0f)
			{
				// string lab = VR_AGG_Label(g);
				lab = qc::VR_AGG_Label(g_);
				// VR_AGPP_Note(substring(lab, 0, 8) == "preparry", sprintf("label '%s'", lab));
				t0 = QCPP_SEQ(QBUILTINI(qb::substring, lab, 0.0f, 8.0f), QSTR(71959, "preparry"));
				QBUILTIN(qb::sprintf, QSTR(73361, "label '%s'"), lab);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
				// float n0 = vr_agpar_n;
				n0 = G->vr_agpar_n;
				// VR_AGPP_Strike(g);
				qc::VR_AGPP_Strike(g_);
				// VR_AGPP_Note(vr_agpar_n > n0 && g.vr_ag_prop != world, sprintf("a strike in it: parried %g, %s (%s)",
				t0 = G->vr_agpar_n > n0 && E(g_)->vr_ag_prop != G->world;
				// vr_agpar_n - n0, g.vr_ag_prop ? "armed" : "disarmed", vr_ag_strike_why));
				t1 = G->vr_agpar_n - n0;
				if (E(g_)->vr_ag_prop)
				{
					ternary_77510 = QSTR(57471, "armed");
				}
				else
				{
					ternary_77510 = QSTR(72801, "disarmed");
				}
				QBUILTIN(qb::sprintf, QSTR(73362, "a strike in it: parried %g, %s (%s)"), t1, ternary_77510, G->vr_ag_strike_why);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			}
			// if(c == 3)
			if (c == 3.0f)
			{
				// float dmg = VR_AGPP_Punch(g);
				dmg = qc::VR_AGPP_Punch(g_);
				// float kept = 20 * cvar_hget(cvarh_vr_agrunt_parry_damage);
				kept = 20.0f * qbi::cvar_hget(G->cvarh_vr_agrunt_parry_damage);
				// VR_AGPP_Note(fabs(dmg - kept) < 0.01 && g.vr_ag_prop != world, sprintf("a punch in it: %g damage (parried %g), %s",
				t0 = qbi::fabs(dmg - kept) < 0.00999999978f;
				if (QI(t0))
				{
					t1 = E(g_)->vr_ag_prop != G->world;
				}
				t0 = t0 && t1;
				// dmg, kept, g.vr_ag_prop ? "armed" : "disarmed"));
				if (E(g_)->vr_ag_prop)
				{
					ternary_77513 = QSTR(57471, "armed");
				}
				else
				{
					ternary_77513 = QSTR(72801, "disarmed");
				}
				QBUILTIN(qb::sprintf, QSTR(73363, "a punch in it: %g damage (parried %g), %s"), dmg, kept, ternary_77513);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			}
			// vr_agpp_sub = 1;
			G->vr_agpp_sub = 1.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agpp_sub == 1)
	if (G->vr_agpp_sub == 1.0f)
	{
		// if(g.vr_agg_state == 3 && vr_agpp_tD > 0)
		t1 = G->vr_agpp_tD > 0.0f;
		if ((E(g_)->vr_agg_state == 3.0f) && t1)
		{
			// float gt = vr_agpp_tD - vr_agpp_tR;
			gt = G->vr_agpp_tD - G->vr_agpp_tR;
			// VR_AGPP_Note(VR_AGPP_In(gt, 0.8, 0.8), sprintf("guard %.3f s", gt));
			F(OFS_RETURN) = qc::VR_AGPP_In(gt, 0.800000012f, 0.800000012f);
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(73364, "guard %.3f s"), gt);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			// if(c == 1)
			if (c == 1.0f)
			{
				// VR_AGPP_Strike(g);
				qc::VR_AGPP_Strike(g_);
				// VR_AGPP_Note(!g.vr_ag_prop, sprintf("a strike in the recovery: %s (%s)", g.vr_ag_prop ? "armed" : "disarmed",
				t0 = QCPP_ENOT(E(g_)->vr_ag_prop);
				if (E(g_)->vr_ag_prop)
				{
					ternary_77515 = QSTR(57471, "armed");
				}
				else
				{
					ternary_77515 = QSTR(72801, "disarmed");
					// vr_ag_strike_why));
				}
				QBUILTIN(qb::sprintf, QSTR(73365, "a strike in the recovery: %s (%s)"), ternary_77515, G->vr_ag_strike_why);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
				// vr_agt_step = 3;
				G->vr_agt_step = 3.0f;
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(c == 3)
			if (c == 3.0f)
			{
				// float dmg2 = VR_AGPP_Punch(g);
				dmg2 = qc::VR_AGPP_Punch(g_);
				// float kept2 = 20 * cvar_hget(cvarh_vr_agrunt_parry_damage);
				kept2 = 20.0f * qbi::cvar_hget(G->cvarh_vr_agrunt_parry_damage);
				// VR_AGPP_Note(dmg2 > kept2 + 0.01 && !g.vr_ag_prop, sprintf("a punch in the recovery: %g damage, %s",
				t0 = dmg2 > (kept2 + 0.00999999978f) && QCPP_ENOT(E(g_)->vr_ag_prop);
				// dmg2, g.vr_ag_prop ? "armed" : "disarmed"));
				if (E(g_)->vr_ag_prop)
				{
					ternary_77518 = QSTR(57471, "armed");
				}
				else
				{
					ternary_77518 = QSTR(72801, "disarmed");
				}
				QBUILTIN(qb::sprintf, QSTR(73366, "a punch in the recovery: %g damage, %s"), dmg2, ternary_77518);
				qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
				// vr_agt_step = 3;
				G->vr_agt_step = 3.0f;
				// return;
				QCPP_LEAVE(); return;
			}
			// VR_AGPP_Note(!VR_AGPar_Able(g, vr_agt_player), sprintf("can't parry: %s", vr_agpar_why));
			t0 = !qc::VR_AGPar_Able(g_, G->vr_agt_player);
			QBUILTIN(qb::sprintf, QSTR(73367, "can't parry: %s"), G->vr_agpar_why);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			// vr_agpp_sub = 2;
			G->vr_agpp_sub = 2.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agpp_raises >= 2)
	if (G->vr_agpp_raises >= 2.0f)
	{
		// float rt = vr_agpp_tE - vr_agpp_tD;
		rt = G->vr_agpp_tE - G->vr_agpp_tD;
		// VR_AGPP_Note(VR_AGPP_In(rt, 0.6, 0.6), sprintf("recovery %.3f s", rt));
		F(OFS_RETURN) = qc::VR_AGPP_In(rt, 0.600000024f, 0.600000024f);
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::sprintf, QSTR(73368, "recovery %.3f s"), rt);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// float again = vr_agpp_tR - vr_agpp_tE;
		again = G->vr_agpp_tR - G->vr_agpp_tE;
		// VR_AGPP_Note(again <= 0.1 + 0.2 + VR_AGPP_FRAME * 3, sprintf("raised again %.3f s after", again));
		t0 = again <= 0.341700017f;
		QBUILTIN(qb::sprintf, QSTR(73370, "raised again %.3f s after"), again);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_preparry_test.qc:524
void VR_AGPP_Case96 (int g_, float c)
{
	QCPP_ENTERF(21106, 5);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float el, rolls, sk, mw, md, lo, hi, mr, mx, gw, gdl, pm, pg, pose, dl, gt, t0;
	int p, ternary, lab, lab2, ternary_77521;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// float el = time - vr_agpp_t0;
	el = G->time - G->vr_agpp_t0;
	// float rolls = vr_agg_rolls - vr_agpp_rolls0;
	rolls = G->vr_agg_rolls - G->vr_agpp_rolls0;
	// if(c == 5)
	if (c == 5.0f)
	{
		// float sk = VR_AGPar_SkillReact();
		sk = qc::VR_AGPar_SkillReact();
		// float mw = VR_AGPP_Rolls(g, WID_AXE, 2, 400);
		mw = qc::VR_AGPP_Rolls(g_, 2.0f, 2.0f, 400.0f);
		// float md = vr_agpp_tE;
		md = G->vr_agpp_tE;
		// float lo = vr_agpp_d_lo;
		lo = G->vr_agpp_d_lo;
		// float hi = vr_agpp_d_hi;
		hi = G->vr_agpp_d_hi;
		// float mr = 0.1 * VR_AGG_Mult(0, 1) * sk;
		t0 = 0.100000001f * qc::VR_AGG_Mult(0.0f, 1.0f);
		mr = t0 * sk;
		// float mx = 0.3 * VR_AGG_Mult(0, 1) * sk;
		t0 = 0.300000012f * qc::VR_AGG_Mult(0.0f, 1.0f);
		mx = t0 * sk;
		// VR_AGPP_Note(lo >= mr - 0.0001 && hi <= mx + 0.0001, sprintf("axe delays %.3f-%.3f in %.3f-%.3f", lo, hi, mr, mx));
		t0 = lo >= (mr - 9.99999975e-05f) && hi <= (mx + 9.99999975e-05f);
		QBUILTIN(qb::sprintf, QSTR(73371, "axe delays %.3f-%.3f in %.3f-%.3f"), lo, hi, mr, mx);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// float gw = VR_AGPP_Rolls(g, WID_SHOTGUN, 2, 400);
		gw = qc::VR_AGPP_Rolls(g_, 4.0f, 2.0f, 400.0f);
		// float gdl = vr_agpp_tE;
		gdl = G->vr_agpp_tE;
		// mr = 0.1 * VR_AGG_Mult(1, 1) * sk;
		t0 = 0.100000001f * qc::VR_AGG_Mult(1.0f, 1.0f);
		mr = t0 * sk;
		// mx = 0.3 * VR_AGG_Mult(1, 1) * sk;
		t0 = 0.300000012f * qc::VR_AGG_Mult(1.0f, 1.0f);
		mx = t0 * sk;
		// VR_AGPP_Note(vr_agpp_d_lo >= mr - 0.0001 && vr_agpp_d_hi <= mx + 0.0001, sprintf("shotgun delays %.3f-%.3f in %.3f-%.3f",
		t0 = G->vr_agpp_d_lo >= (mr - 9.99999975e-05f) && G->vr_agpp_d_hi <= (mx + 9.99999975e-05f);
		// vr_agpp_d_lo, vr_agpp_d_hi, mr, mx));
		QBUILTIN(qb::sprintf, QSTR(73372, "shotgun delays %.3f-%.3f in %.3f-%.3f"), G->vr_agpp_d_lo, G->vr_agpp_d_hi, mr, mx);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// VR_AGPP_Note(mw > gw + 0.1, sprintf("wind-up parried: axe %.2f, shotgun %.2f", mw, gw));
		t0 = mw > (gw + 0.100000001f);
		QBUILTIN(qb::sprintf, QSTR(73373, "wind-up parried: axe %.2f, shotgun %.2f"), mw, gw);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// VR_AGPP_Note(md < gdl, sprintf("mean delay: axe %.3f s, shotgun %.3f s", md, gdl));
		t0 = md < gdl;
		QBUILTIN(qb::sprintf, QSTR(73374, "mean delay: axe %.3f s, shotgun %.3f s"), md, gdl);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// float pm = VR_AGPP_Rolls(g, WID_AXE, 1, 400);
		pm = qc::VR_AGPP_Rolls(g_, 2.0f, 1.0f, 400.0f);
		// float pg = VR_AGPP_Rolls(g, WID_SHOTGUN, 1, 400);
		pg = qc::VR_AGPP_Rolls(g_, 4.0f, 1.0f, 400.0f);
		// VR_AGPP_Note(pm > pg + 0.1, sprintf("preventive: axe %.2f, shotgun %.2f", pm, pg));
		t0 = pm > (pg + 0.100000001f);
		QBUILTIN(qb::sprintf, QSTR(73375, "preventive: axe %.2f, shotgun %.2f"), pm, pg);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// float pose = 0;
	pose = 0.0f;
	// if(c == 1 || c == 2 || c == 4) { pose = 1; }
	t0 = (c == 1.0f) || (c == 2.0f);
	if (t0 || (c == 4.0f))
	{
		pose = 1.0f;
	}
	// if(c == 3) { pose = 2; }
	if (c == 3.0f)
	{
		pose = 2.0f;
	}
	// if(c == 1 && vr_agpp_sub >= 1) { pose = 0; } // (lowered once its guard dropped)
	if ((c == 1.0f) && (G->vr_agpp_sub >= 1.0f))
	{
		pose = 0.0f;
	}
	// if(c == 2 && vr_agpp_sub == 1) { pose = 0; } // (lowered for 0.2 s)
	if ((c == 2.0f) && (G->vr_agpp_sub == 1.0f))
	{
		pose = 0.0f;
	}
	// if(pose != vr_agpp_pose && pose > 0)
	if ((pose != G->vr_agpp_pose) && (pose > 0.0f))
	{
		// vr_agpp_tRaise = time;
		G->vr_agpp_tRaise = G->time;
	}
	// vr_agpp_pose = pose;
	G->vr_agpp_pose = pose;
	// VR_AGPP_Place(p, g, pose);
	qc::VR_AGPP_Place(p, g_, pose);
	// if(c == 0 || c == 4)
	t1 = c == 4.0f;
	if ((c == 0.0f) || t1)
	{
		// if(el < 1)
		if (el < 1.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGPP_Note(vr_agpp_raises == 0, sprintf("guards %g", vr_agpp_raises));
		t0 = G->vr_agpp_raises == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(73352, "guards %g"), G->vr_agpp_raises);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// VR_AGPP_Note(c == 4 ? rolls == 1 : rolls == 0, sprintf("rolls %g in 1 s", rolls));
		if (c == 4.0f)
		{
			ternary = QI(rolls == 1.0f);
		}
		else
		{
			ternary = QI(rolls == 0.0f);
		}
		QBUILTIN(qb::sprintf, QSTR(73353, "rolls %g in 1 s"), rolls);
		qc::VR_AGPP_Note(QF(ternary), QI(F(OFS_RETURN)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(c == 3)
	if (c == 3.0f)
	{
		// if(vr_agpp_raises > 0)
		if (G->vr_agpp_raises > 0.0f)
		{
			// VR_AGPP_Note(TRUE, sprintf("raised %.3f s after the raise", vr_agpp_tR - vr_agpp_tRaise));
			QBUILTIN(qb::sprintf, QSTR(73376, "raised %.3f s after the raise"), G->vr_agpp_tR - G->vr_agpp_tRaise);
			qc::VR_AGPP_Note(G->TRUE_, QI(F(OFS_RETURN)));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(el > 1)
		if (el > 1.0f)
		{
			// VR_AGPP_Note(FALSE, sprintf("no guard in 1 s (rolls %g)", rolls));
			QBUILTIN(qb::sprintf, QSTR(73377, "no guard in 1 s (rolls %g)"), rolls);
			qc::VR_AGPP_Note(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(c == 1)
	if (c == 1.0f)
	{
		// if(vr_agpp_sub == 0 && g.vr_agg_state == 2 && vr_agpp_tR == time)
		t0 = G->vr_agpp_sub == 0.0f && E(g_)->vr_agg_state == 2.0f;
		t1 = G->vr_agpp_tR == G->time;
		if (t0 && t1)
		{
			// float dl = vr_agpp_tR - vr_agpp_tRaise;
			dl = G->vr_agpp_tR - G->vr_agpp_tRaise;
			// VR_AGPP_Note(VR_AGPP_In(dl, 0.08 + 0.15, 0.08 + 0.15 + VR_AGPP_FRAME), sprintf("raised %.3f s after the raise", dl));
			F(OFS_RETURN) = qc::VR_AGPP_In(dl, 0.230000004f, 0.243900001f);
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(73376, "raised %.3f s after the raise"), dl);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			// string lab = VR_AGG_Label(g);
			lab = qc::VR_AGG_Label(g_);
			// VR_AGPP_Note(substring(lab, 0, 6) == "windup", sprintf("label '%s'", lab));
			t0 = QCPP_SEQ(QBUILTINI(qb::substring, lab, 0.0f, 6.0f), QSTR(61257, "windup"));
			QBUILTIN(qb::sprintf, QSTR(73361, "label '%s'"), lab);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		}
		// if(vr_agpp_sub == 0 && g.vr_agg_state == 3 && vr_agpp_tD > 0)
		t0 = G->vr_agpp_sub == 0.0f && E(g_)->vr_agg_state == 3.0f;
		t1 = G->vr_agpp_tD > 0.0f;
		if (t0 && t1)
		{
			// float gt = vr_agpp_tD - vr_agpp_tR;
			gt = G->vr_agpp_tD - G->vr_agpp_tR;
			// VR_AGPP_Note(VR_AGPP_In(gt, 0.5, 0.5), sprintf("guard %.3f s", gt));
			F(OFS_RETURN) = qc::VR_AGPP_In(gt, 0.5f, 0.5f);
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(73364, "guard %.3f s"), gt);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			// string lab2 = VR_AGG_Label(g);
			lab2 = qc::VR_AGG_Label(g_);
			// VR_AGPP_Note(substring(lab2, 0, 10) == "recovering", sprintf("label '%s'", lab2));
			t0 = QCPP_SEQ(QBUILTINI(qb::substring, lab2, 0.0f, 10.0f), QSTR(73380, "recovering"));
			QBUILTIN(qb::sprintf, QSTR(73361, "label '%s'"), lab2);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			// vr_agpp_sub = 1; // (lowered from the next frame)
			G->vr_agpp_sub = 1.0f;
			// vr_agpp_tRaise = time;
			G->vr_agpp_tRaise = G->time;
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_agpp_sub == 1 && time - vr_agpp_tRaise >= 0.1)
		t0 = G->vr_agpp_sub == 1.0f;
		if (QI(t0))
		{
			t1 = (G->time - G->vr_agpp_tRaise) >= 0.100000001f;
		}
		if (t0 && t1)
		{
			// VR_AGPP_Strike(g);
			qc::VR_AGPP_Strike(g_);
			// VR_AGPP_Note(!g.vr_ag_prop, sprintf("a strike in the recovery: %s (%s)", g.vr_ag_prop ? "armed" : "disarmed",
			t0 = QCPP_ENOT(E(g_)->vr_ag_prop);
			if (E(g_)->vr_ag_prop)
			{
				ternary_77521 = QSTR(57471, "armed");
			}
			else
			{
				ternary_77521 = QSTR(72801, "disarmed");
				// vr_ag_strike_why));
			}
			QBUILTIN(qb::sprintf, QSTR(73365, "a strike in the recovery: %s (%s)"), ternary_77521, G->vr_ag_strike_why);
			qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agpp_sub == 0 && el >= 2)
	t1 = el >= 2.0f;
	if ((G->vr_agpp_sub == 0.0f) && t1)
	{
		// VR_AGPP_Note(vr_agpp_raises == 1 && rolls == 1, sprintf("held 2 s: guards %g, rolls %g", vr_agpp_raises, rolls));
		t0 = (G->vr_agpp_raises == 1.0f) && (rolls == 1.0f);
		QBUILTIN(qb::sprintf, QSTR(73381, "held 2 s: guards %g, rolls %g"), G->vr_agpp_raises, rolls);
		qc::VR_AGPP_Note(t0, QI(F(OFS_RETURN)));
		// vr_agpp_sub = 1;
		G->vr_agpp_sub = 1.0f;
		// vr_agpp_tD = time;
		G->vr_agpp_tD = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agpp_sub == 1 && time - vr_agpp_tD >= 0.2)
	if (G->vr_agpp_sub == 1.0f && (G->time - G->vr_agpp_tD) >= 0.200000003f)
	{
		// vr_agpp_sub = 2;
		G->vr_agpp_sub = 2.0f;
		// vr_agpp_tD = time;
		G->vr_agpp_tD = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agpp_sub == 2)
	if (G->vr_agpp_sub == 2.0f)
	{
		// if(vr_agpp_raises >= 2)
		if (G->vr_agpp_raises >= 2.0f)
		{
			// VR_AGPP_Note(TRUE, sprintf("raised again: %.3f s after", time - vr_agpp_tD));
			QBUILTIN(qb::sprintf, QSTR(73382, "raised again: %.3f s after"), G->time - G->vr_agpp_tD);
			qc::VR_AGPP_Note(G->TRUE_, QI(F(OFS_RETURN)));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// };
			QCPP_LEAVE(); return;
		}
		// else if(time - vr_agpp_tD > 1)
		if ((G->time - G->vr_agpp_tD) > 1.0f)
		{
			// VR_AGPP_Note(FALSE, "not raised again in 1 s");
			qc::VR_AGPP_Note(G->cVR_OffHand, QSTR(73383, "not raised again in 1 s"));
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
		}
		// };
	}
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_agpp_keep ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_agpp_keep (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_agpp_keep ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_agpp_keep (F(OFS_PARM0));
}
void VR_AGPP_KeepName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGPP_KeepName (F(OFS_PARM0));
}
void VR_AGPP_KeepAll ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_KeepAll (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGPP_Hands ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Hands (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGPP_Place ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Place (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AGPP_Setup ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGPP_Setup (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_AGPP_Cases ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPP_Cases (F(OFS_PARM0));
}
void VR_AGPP_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGPP_Name (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_AGPP_Track ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Track (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGPP_In ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPP_In (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_AGPP_Note ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Note (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGPP_Strike ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Strike (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGPP_Punch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPP_Punch (I(OFS_PARM0));
}
void VR_AGPP_Rolls ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPP_Rolls (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_AGPP_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGPP_Case95 ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Case95 (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGPP_Case96 ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPP_Case96 (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
