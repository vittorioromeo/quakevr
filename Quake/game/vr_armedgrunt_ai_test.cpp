// vr_armedgrunt_ai_test.cpp -- the game code of QuakeC's vr_armedgrunt_ai_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_ai_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
constexpr int velocity_y = 17;
constexpr int health = 48;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGAIT_Setup = 21288;
constexpr int VR_AGAIT_Defaults = 21289;
constexpr int VR_AGAIT_Table = 21290;
constexpr int VR_AGAIT_Begin = 21291;
constexpr int VR_AGAIT_Frame = 21292;
constexpr int VR_AGLT_Frame = 21293;
constexpr int SUB_Null = 879;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_armedgrunt_ai_test.qc:50
void VR_AGAIT_Setup (float c)
{
	QCPP_FN (VR_AGAIT_Setup);
	int ternary;
	float sk = 1.0f;
	float agg = 1.0f;
	float acc = 1.0f;
	float react = 1.0f;
	float ret = 1.0f;
	float fr = 1.0f;
	float imp = 1.0f;
	float rng = 384.0f;
	float punch = 0.0f;
	G->vr_agait_native = 0.0f;
	G->vr_agait_wid = WID_SHOTGUN;
	if (c <= 6.0f)
	{
		G->vr_agait_kind = qk::VR_AGAIT_REACT;
		if (c == 0.0f)
		{
			G->vr_agait_name = QS ("reaction 1 (Normal)");
		}
		if (c == 1.0f)
		{
			G->vr_agait_name = QS ("reaction 0.3");
			react = 0.300000012f;
		}
		if (c == 2.0f)
		{
			G->vr_agait_name = QS ("reaction 2");
			react = 2.0f;
		}
		if (c == 3.0f)
		{
			G->vr_agait_name = QS ("reaction, Easy");
			sk = 0.0f;
		}
		if (c == 4.0f)
		{
			G->vr_agait_name = QS ("reaction, Hard");
			sk = 2.0f;
		}
		if (c == 5.0f)
		{
			G->vr_agait_name = QS ("reaction, Nightmare");
			sk = 3.0f;
		}
		if (c == 6.0f)
		{
			G->vr_agait_name = QS ("reaction, Hard, impact 0");
			sk = 2.0f;
			imp = 0.0f;
		}
	}
	else if (c <= 12.0f)
	{
		G->vr_agait_kind = qk::VR_AGAIT_AIM;
		if (c == 7.0f)
		{
			G->vr_agait_name = QS ("accuracy 1");
		}
		if (c == 8.0f)
		{
			G->vr_agait_name = QS ("accuracy 2");
			acc = 2.0f;
		}
		if (c == 9.0f)
		{
			G->vr_agait_name = QS ("accuracy 0.5");
			acc = 0.5f;
		}
		if (c == 10.0f)
		{
			G->vr_agait_name = QS ("accuracy, Nightmare");
			sk = 3.0f;
		}
		if (c == 11.0f)
		{
			G->vr_agait_name = QS ("accuracy 1, its own gun");
			G->vr_agait_wid = WID_GRUNTGUN;
			G->vr_agait_native = 1.0f;
		}
		if (c == 12.0f)
		{
			G->vr_agait_name = QS ("accuracy 0.5, its own gun");
			G->vr_agait_wid = WID_GRUNTGUN;
			G->vr_agait_native = 1.0f;
			acc = 0.5f;
		}
	}
	else if (c <= 16.0f)
	{
		G->vr_agait_kind = qk::VR_AGAIT_PRESS;
		if (c == 13.0f)
		{
			G->vr_agait_name = QS ("aggressiveness 1");
		}
		if (c == 14.0f)
		{
			G->vr_agait_name = QS ("aggressiveness 2");
			agg = 2.0f;
		}
		if (c == 15.0f)
		{
			G->vr_agait_name = QS ("aggressiveness 0.5");
			agg = 0.5f;
		}
		if (c == 16.0f)
		{
			G->vr_agait_name = QS ("fire rate 2");
			fr = 2.0f;
		}
	}
	else if (c <= 19.0f)
	{
		G->vr_agait_kind = qk::VR_AGAIT_BACK;
		G->vr_agait_wid = WID_NAILGUN;
		if (c == 17.0f)
		{
			G->vr_agait_name = QS ("retreat 1");
		}
		if (c == 18.0f)
		{
			G->vr_agait_name = QS ("retreat 0");
			ret = 0.0f;
		}
		if (c == 19.0f)
		{
			G->vr_agait_name = QS ("retreat 2");
			ret = 2.0f;
		}
	}
	else
	{
		G->vr_agait_kind = qk::VR_AGAIT_SEEK;
		G->vr_agait_wid = -1.0f;
		if (c == 20.0f)
		{
			G->vr_agait_name = QS ("weapon search 384");
		}
		if (c == 21.0f)
		{
			G->vr_agait_name = QS ("weapon search 100");
			rng = 100.0f;
		}
		if (c == 22.0f)
		{
			G->vr_agait_name = QS ("weapon search 384, punches within 200");
			punch = 200.0f;
		}
		if (c == 23.0f)
		{
			G->vr_agait_name = QS ("weapon search 384, punches within 100");
			punch = 100.0f;
		}
		if (c == 24.0f)
		{
			G->vr_agait_name = QS ("weapon search 384, Nightmare");
			sk = 3.0f;
		}
	}
	// No elites (vr_elite_spawn, on since 2026-12-05): at Hard and Nightmare one spawned in seven is one, its reaction a
	// quarter: the skill's own times are what is measured.
	bi::cvar_set (game::Str::engine ("vr_elite_spawn"), QS ("0"));
	G->skill = sk;
	// (StartFrame takes it each frame)
	bi::cvar_set (QS ("skill"), Str (QI (bi::ftos (sk).bits ())));
	bi::cvar_set (QS ("vr_agrunt_ai_aggression"), Str (QI (bi::ftos (agg).bits ())));
	bi::cvar_set (QS ("vr_agrunt_ai_accuracy"), Str (QI (bi::ftos (acc).bits ())));
	bi::cvar_set (QS ("vr_agrunt_ai_reaction"), Str (QI (bi::ftos (react).bits ())));
	bi::cvar_set (QS ("vr_agrunt_ai_retreat"), Str (QI (bi::ftos (ret).bits ())));
	bi::cvar_set (QS ("vr_agrunt_ai_firerate"), Str (QI (bi::ftos (fr).bits ())));
	bi::cvar_set (QS ("vr_agrunt_ai_skill"), Str (QI (bi::ftos (imp).bits ())));
	bi::cvar_set (QS ("vr_agrunt_rearm_range"), Str (QI (bi::ftos (rng).bits ())));
	bi::cvar_set (QS ("vr_agrunt_rearm_punch"), Str (QI (bi::ftos (punch).bits ())));
	// (the aim: it comes straight on, in sight)
	if (G->vr_agait_kind == qk::VR_AGAIT_AIM)
	{
		ternary = QS ("0").id ();
	}
	else
	{
		ternary = QS ("1").id ();
	}
	bi::cvar_set (QS ("vr_agrunt_range"), Str (ternary));
}

// vr_armedgrunt_ai_test.qc:116
void VR_AGAIT_Defaults ()
{
	QCPP_FN (VR_AGAIT_Defaults);
	bi::cvar_set (game::Str::engine ("vr_elite_spawn"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_ai_aggression"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_ai_accuracy"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_ai_reaction"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_ai_retreat"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_ai_firerate"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_ai_skill"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_rearm_range"), QS ("384"));
	bi::cvar_set (QS ("vr_agrunt_rearm_punch"), QS ("0"));
	bi::cvar_set (QS ("vr_agrunt_range"), QS ("1"));
}

// vr_armedgrunt_ai_test.qc:131
void VR_AGAIT_Table (Ent self)
{
	QCPP_FN (VR_AGAIT_Table);
	float ok = 1.0f;
	float imp = 1.0f;
	while (frame.turn () && (imp >= 0.0f))
	{
		bi::cvar_set (QS ("vr_agrunt_ai_skill"), Str (QI (bi::ftos (imp).bits ())));
		float sk = 0.0f;
		while (frame.turn () && (sk <= 3.0f))
		{
			G->skill = sk;
			float t0 = qc::VR_AGAI_Aggression (self);
			float t1 = qc::VR_AGAI_Accuracy (self);
			float t90 = qc::VR_AGAI_Reaction (self);
			int row = bi::sprintf (QS ("ai: table, impact %g, skill %g: aggressiveness %.2f accuracy %.2f reaction %.2f"),
			                       imp,
			                       sk,
			                       t0,
			                       t1,
			                       t90)
			              .id ();
			t0 = qc::VR_AGAI_Retreat ();
			t1 = qc::VR_AGAI_FireRate (self);
			float t2 = qc::VR_AGPar_SkillChance ();
			F (OFS_RETURN) = qc::VR_AGPar_SkillReact ();
			bi::sprintf (QS (" retreat %.2f fire rate %.2f parry chance %.2f reaction %.2f"), t0, t1, t2, F (OFS_RETURN));
			qc::VR_AGT_Print (Str (QI (bi::strcat (Str (row), Str (QI (F (OFS_RETURN)))).bits ())));
			t1 = imp == 0.0f;
			if (((sk == 1.0f) || t1) &&
			    ((qc::VR_AGAI_Aggression (self) != 1.0f) || (qc::VR_AGAI_Accuracy (self) != 1.0f) ||
			     (qc::VR_AGAI_Reaction (self) != 1.0f) || (qc::VR_AGAI_Retreat () != 1.0f) ||
			     (qc::VR_AGAI_FireRate (self) != 1.0f) || (qc::VR_AGPar_SkillChance () != 1.0f) ||
			     (qc::VR_AGPar_SkillReact () != 1.0f)))
			{
				ok = 0.0f;
			}
			sk = sk + 1.0f;
		}
		imp = imp - 1.0f;
	}
	bi::cvar_set (QS ("vr_agrunt_ai_skill"), QS ("1"));
	qc::VR_AGT_Check (QS ("ai: table: Normal and impact 0 every knob 1:"), ok);
}

// vr_armedgrunt_ai_test.qc:157
void VR_AGAIT_Begin ()
{
	QCPP_FN (VR_AGAIT_Begin);
	float ternary, ternary_77502, ternary_77503, ternary_77504;
	int p = G->vr_agt_player.ofs ();
	if (G->vr_agt_step != 3.0f)
	{
		G->vr_agait_lying = G->world;
		qc::VR_AGPT_Clear ();
	}
	bi::setorigin (Ent (p), G->vr_agait_start);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (p, fld::angles_y, 746087, G->vr_agait_yaw0);
	QSETF (p, fld::v_angle_y, 746089, G->vr_agait_yaw0);
	Ent (p).set (&qfields::fixangle, 1.0f);
	qc::VR_AGAIT_Setup (G->vr_agait_case);
	if (G->vr_agait_kind == qk::VR_AGAIT_REACT)
	{
		ternary = 260.0f;
	}
	else
	{
		if (G->vr_agait_kind == qk::VR_AGAIT_PRESS)
		{
			ternary_77502 = 400.0f;
		}
		else
		{
			if (G->vr_agait_kind == qk::VR_AGAIT_AIM)
			{
				ternary_77503 = 300.0f;
			}
			else
			{
				if (G->vr_agait_kind == qk::VR_AGAIT_BACK)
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
	float dist = ternary;
	if ((G->vr_agait_kind == qk::VR_AGAIT_SEEK) && QCPP_ENOT (G->vr_agait_lying))
	{
		int src = qc::VR_AGT_Spawn (WID_SHOTGUN, 300.0f).ofs ();
		G->vr_agait_lying = qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_AGT_Remove (Ent (src));
		G->vr_agait_t0 = G->time;
		return;
	}
	G->vr_agt_grunt = qc::VR_AGT_Spawn (G->vr_agait_wid, dist);
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agait_native != 0.0f)
	{
		// (a replacement's own gun: its monster's own shots)
		qc::VR_AGR_MarkNative (Ent (g_));
	}
	qc::VR_AGT_Hunt (Ent (g_));
	G->vr_agait_gate = qbi::max_ (0.0f, E (g_)->attack_finished - G->time);
	G->vr_agait_t0 = G->time;
	G->vr_agait_shots0 = E (g_)->vr_ag_total_shots;
	G->vr_agait_first = -1.0f;
	G->vr_agait_dsum = 0.0f;
	G->vr_agait_dn = 0.0f;
	G->vr_agait_backs0 = G->vr_ag_range_backs;
	G->vr_agait_aim_sum = 0.0f;
	G->vr_agait_aim_n = 0.0f;
	G->vr_fire_dev_sum = 0.0f;
	G->vr_fire_dev_n = 0.0f;
	G->vr_agait_hits = 0.0f;
	G->vr_agait_hp = E (p)->health;
	G->vr_agait_dmg = G->vr_ag_player_dmg;
	G->vr_agait_went = 0.0f;
}

// vr_armedgrunt_ai_test.qc:206
void VR_AGAIT_Frame ()
{
	QCPP_FN (VR_AGAIT_Frame);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agait_start = E (p)->origin;
		G->vr_agait_yaw0 = E (p)->angles.y;
		G->vr_agait_skill0 = G->skill;
		qc::VR_AGAIT_Table (game::self ());
		// (scratch1 N: case N - 1 alone)
		G->vr_agait_case = qbi::rint (qbi::cvar_hget (G->cvarh_scratch1)) > 0.0f
		                       ? qbi::rint (qbi::cvar_hget (G->cvarh_scratch1)) - 1.0f
		                       : 0.0f;
		G->vr_agt_step = 1.0f;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGAIT_Begin ();
		G->vr_agt_step = G->vr_agait_lying ? 3.0f : 2.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if ((qvne (E (G->vr_agait_lying)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) || ((G->time - G->vr_agait_t0) < 0.5f)) &&
		    ((G->time - G->vr_agait_t0) < 2.0f))
		{
			return;
		}
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("ai: the shotgun lies %.0f from you"),
		                                        qbi::vlen (E (G->vr_agait_lying)->origin - E (p)->origin))
		                               .bits ())));
		qc::VR_AGAIT_Begin ();
		G->vr_agt_step = 2.0f;
		return;
	}
	QSETF (p, fld::velocity, 746222, 0.0f);
	QSETF (p, fld::velocity_y, 746224, 0.0f);
	float t0 = QF (QCPP_ADDRESS (p, fld::health, 746226));
	QCPP_STOREP (QI (t0), I (5172));
	if (g_)
	{
		t0 = E (g_)->health > 0.0f;
	}
	float alive = QF (g_) && t0;
	float shots = alive != 0.0f ? E (g_)->vr_ag_total_shots - G->vr_agait_shots0 : 0.0f;
	float t = G->time - G->vr_agait_t0;
	if (alive != 0.0f)
	{
		G->vr_agait_dsum = G->vr_agait_dsum + qbi::vlen (E (g_)->origin - E (p)->origin);
		G->vr_agait_dn = G->vr_agait_dn + 1.0f;
		if ((shots > 0.0f) && (G->vr_agait_first < 0.0f))
		{
			G->vr_agait_first = t;
		}
		if ((shots > G->vr_agait_aim_n) && !G->vr_agait_native)
		{
			// (its last shot's aim off you)
			G->vr_agait_aim_sum = G->vr_agait_aim_sum + G->vr_ag_last_aimdev;
			G->vr_agait_aim_n = shots;
		}
		if (G->vr_ag_player_dmg > G->vr_agait_dmg)
		{
			// (a frame it hurt you: a volley one)
			G->vr_agait_hits = G->vr_agait_hits + 1.0f;
		}
		if (E (g_)->vr_ag_seek)
		{
			G->vr_agait_went = 1.0f;
		}
	}
	Ent (p).set (&qfields::health, 500.0f);
	G->vr_agait_hp = E (p)->health;
	G->vr_agait_dmg = G->vr_ag_player_dmg;
	float done = !alive;
	if (G->vr_agait_kind == qk::VR_AGAIT_REACT)
	{
		done = (done || (shots > 0.0f)) || float (t > 6.0f);
	}
	else if (G->vr_agait_kind == qk::VR_AGAIT_AIM)
	{
		done = (done || (shots >= qk::VR_AGAIT_AIM_SHOTS)) || float (t > 90.0f);
	}
	else if (G->vr_agait_kind == qk::VR_AGAIT_PRESS)
	{
		done = done || (t >= 8.0f);
	}
	else if (G->vr_agait_kind == qk::VR_AGAIT_BACK)
	{
		done = done || (t >= 5.0f);
	}
	else
	{
		done = (done || G->vr_agait_went) || float (t >= 4.0f);
	}
	if (!QI (done))
	{
		return;
	}
	float c = G->vr_agait_case;
	float mean = G->vr_agait_dsum / qbi::max_ (1.0f, G->vr_agait_dn);
	int s = bi::strcat (QS ("ai: "), G->vr_agait_name).id ();
	float ok = 1.0f;
	if (G->vr_agait_kind == qk::VR_AGAIT_REACT)
	{
		game::ref (G->vr_agait_val, c) = G->vr_agait_first;
		// (the case's skill still set)
		float want = qc::VR_AGAI_Reaction (game::self ());
		bi::sprintf (QS (": waits %.2f s, first shot after %.2f s (reaction %.2f s)"), G->vr_agait_gate, G->vr_agait_first, want);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		ok = (qbi::fabs (G->vr_agait_gate - want) < 0.0199999996f) && (G->vr_agait_first >= (want - 0.0500000007f)) &&
		     (G->vr_agait_first <= (want + 2.5f));
	}
	else if (G->vr_agait_kind == qk::VR_AGAIT_AIM)
	{
		float aim = G->vr_agait_aim_sum / qbi::max_ (1.0f, G->vr_agait_aim_n);
		float dev = G->vr_fire_dev_sum / qbi::max_ (1.0f, G->vr_fire_dev_n);
		float ternary_77515 = G->vr_agait_native != 0.0f ? dev : aim + dev;
		game::ref (G->vr_agait_val, c) = ternary_77515;
		bi::sprintf (QS (": %g shots in %.1f s%s, aim off %.2f deg, pellets off it %.2f deg, hits %g"),
		             shots,
		             t,
		             alive != 0.0f ? QS ("").id () : QS (" (it died)").id (),
		             aim,
		             dev,
		             G->vr_agait_hits);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		ok = (shots >= qk::VR_AGAIT_AIM_SHOTS) || G->vr_agait_native;
		if (c == 8.0f)
		{
			ok = ok && (G->vr_agait_val[8] < (0.699999988f * G->vr_agait_val[7]));
		}
		if (c == 9.0f)
		{
			ok = ok && (G->vr_agait_val[9] > (1.39999998f * G->vr_agait_val[7]));
		}
		if (c == 10.0f)
		{
			ok = ok && (G->vr_agait_val[10] < G->vr_agait_val[7]);
		}
		if (c == 12.0f)
		{
			ok = ok && (shots > 0.0f) && (G->vr_agait_val[12] > (1.25f * G->vr_agait_val[11]));
		}
	}
	else if (G->vr_agait_kind == qk::VR_AGAIT_PRESS)
	{
		game::ref (G->vr_agait_val, c) = mean;
		if (c == 13.0f)
		{
			G->vr_agait_press_shots = shots;
		}
		bi::sprintf (QS (": mean distance %.0f, %g shots in 8 s"), mean, shots);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		if (c == 14.0f)
		{
			ok = mean < (G->vr_agait_val[13] - 20.0f);
		}
		if (c == 15.0f)
		{
			ok = mean > (G->vr_agait_val[13] + 20.0f);
		}
		if (c == 16.0f)
		{
			ok = shots > G->vr_agait_press_shots;
		}
	}
	else if (G->vr_agait_kind == qk::VR_AGAIT_BACK)
	{
		float backs = G->vr_ag_range_backs - G->vr_agait_backs0;
		game::ref (G->vr_agait_val, c) = mean;
		bi::sprintf (QS (": mean distance %.0f, %g steps backing off"), mean, backs);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		if (c == 17.0f)
		{
			ok = (backs > 0.0f) && float (mean > 170.0f);
		}
		if (c == 18.0f)
		{
			ok = backs == 0.0f;
		}
		if (c == 19.0f)
		{
			ok = mean > G->vr_agait_val[17];
		}
	}
	else
	{
		bi::sprintf (QS (": %s (after %.1f s)"),
		             G->vr_agait_went != 0.0f ? QS ("went for the weapon").id () : QS ("left it").id (),
		             t);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		int ternary_77519 = (c == 21.0f) || float (c == 22.0f) ? QI (!G->vr_agait_went) : QI (G->vr_agait_went);
		ok = QF (ternary_77519);
	}
	qc::VR_AGT_Check (Str (QI (bi::strcat (Str (s), QS (":")).bits ())), ok);
	G->vr_agait_case = G->vr_agait_case + 1.0f;
	G->vr_agt_step = 1.0f;
	if (G->vr_agait_case >= qk::VR_AGAIT_N || qbi::rint (qbi::cvar_hget (G->cvarh_scratch1)) > 0.0f)
	{
		qc::VR_AGPT_Clear ();
		qc::VR_AGAIT_Defaults ();
		// (again at the end: the first can be lost to the map's load in a run's log)
		qc::VR_AGAIT_Table (game::self ());
		G->skill = G->vr_agait_skill0;
		bi::cvar_set (QS ("skill"), Str (QI (bi::ftos (G->vr_agait_skill0).bits ())));
		bi::setorigin (Ent (p), G->vr_agait_start);
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_ai_test.qc:357
void VR_AGLT_Frame ()
{
	QCPP_FN (VR_AGLT_Frame);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 120.0f);
		g_ = G->vr_agt_grunt.ofs ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_aglt_phase = 0.0f;
		G->vr_aglt_t0 = G->time;
		G->vr_aglt_home = glm::vec3 (0.0f, 0.0f, 0.0f);
		bi::localcmd (QS ("vr_agrunt_lean_info clear\n"));
		G->vr_agt_step = 1.0f;
		return;
	}
	QSETF (p, fld::velocity, 746537, 0.0f);
	QSETF (p, fld::velocity_y, 746539, 0.0f);
	if (G->vr_agt_step == 1.0f)
	{
		if (!(float)((int)E (g_)->flags & (int)qk::FL_ONGROUND) && ((G->time - G->vr_aglt_t0) < 2.0f))
		{
			// (landed first: its spawn's drop)
			return;
		}
		// (it stands; its weapon's think still poses it)
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::nextthink, 0.0f);
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_aglt_home = E (g_)->origin;
		bi::makevectors (E (g_)->angles);
		G->vr_aglt_side = G->v_right;
		G->vr_aglt_side.z = 0.0f;
		G->vr_aglt_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		float t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_strafe_lean);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_strafe_turn);
		bi::sprintf (QS ("lean: %g phases moved, vr_agrunt_strafe_lean %g, vr_agrunt_strafe_turn %g (the numbers: aglean lines; the turn's verdict: aglean twist):"),
		             G->vr_aglt_phase,
		             t0,
		             F (OFS_RETURN));
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (g_ != G->world.ofs ()));
		qc::VR_AGPT_Clear ();
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
		return;
	}
	float t = G->time - G->vr_aglt_t0;
	float speed = G->vr_aglt_phase < 6.0f ? G->vr_aglt_phase * 20.0f : 0.0f;
	float dir = (float)((int)G->vr_aglt_phase & (int)1.0f) != 0.0f ? -1.0f : 1.0f;
	glm::vec3 at = E (g_)->origin + (G->vr_aglt_side * ((dir * speed) * G->frametime));
	if (qbi::fabs (qdot (at - G->vr_aglt_home, G->vr_aglt_side)) > 40.0f)
	{
		G->vr_aglt_side = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_aglt_side;
		at = E (g_)->origin + (G->vr_aglt_side * ((dir * speed) * G->frametime));
	}
	bi::setorigin (Ent (g_), at);
	// if(cvar_hget(cvarh_scratch1) == 1 && (vr_aglt_phase == 4 || vr_aglt_phase == 0) && t >= VR_AGLT_SECS * 0.5 &&
	// t - frametime < VR_AGLT_SECS * 0.5)
	if ((qbi::cvar_hget (G->cvarh_scratch1) == 1.0f) && ((G->vr_aglt_phase == 4.0f) || (G->vr_aglt_phase == 0.0f)) &&
	    (t >= 0.75f) && ((t - G->frametime) < 0.75f))
	{
		bi::localcmd (QS ("screenshot\n"));
	}
	if (t < qk::VR_AGLT_SECS)
	{
		return;
	}
	qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("lean: phase %g: %g u/s sideways done"), G->vr_aglt_phase, speed).bits ())));
	G->vr_aglt_phase = G->vr_aglt_phase + 1.0f;
	G->vr_aglt_t0 = G->time;
	if (G->vr_aglt_phase < qk::VR_AGLT_PHASES)
	{
		return;
	}
	bi::localcmd (QS ("vr_agrunt_lean_info\n"));
	G->vr_agt_step = 3.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
