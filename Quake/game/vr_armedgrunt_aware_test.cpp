// vr_armedgrunt_aware_test.cpp -- the game code of QuakeC's vr_armedgrunt_aware_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_aware_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGAW_Name = 21017;
constexpr int VR_AGAW_Wid = 21018;
constexpr int VR_AGAW_Dual = 21019;
constexpr int VR_AGAW_Holds = 21020;
constexpr int VR_AGAW_PunchFrom = 21021;
constexpr int VR_AGAW_PunchThrough = 21022;
constexpr int VR_AGAW_Target = 21023;
constexpr int VR_AGAW_Calm = 21024;
constexpr int VR_AGAW_End = 21025;
constexpr int VR_AGAW_Spawn = 21026;
constexpr int VR_AGAW_DualBlow = 21027;
constexpr int VR_AGAW_Watch = 21028;
constexpr int VR_AGAW_Frame = 21029;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_aware_test.qc:43
Str VR_AGAW_Name (float c)
{
	QCPP_FN (VR_AGAW_Name);
	if (c == 0.0f)
	{
		return QS ("punch on an unaware grunt's shotgun");
	}
	if (c == 1.0f)
	{
		return QS ("a shot on its shotgun, roll lost, notarget");
	}
	if (c == 2.0f)
	{
		return QS ("a shot on its shotgun, roll won, notarget");
	}
	if (c == 3.0f)
	{
		return QS ("a strike into its raised parry, it after nobody");
	}
	if (c == 4.0f)
	{
		return QS ("a blow on an unaware sword grunt's blade");
	}
	if (c == 5.0f)
	{
		return QS ("dual swords, left then right");
	}
	if (c == 6.0f)
	{
		return QS ("dual swords, right then left");
	}
	if (c == 7.0f)
	{
		return QS ("dual nail pistols, left then right");
	}
	if (c == 8.0f)
	{
		return QS ("dual nail pistols, right then left");
	}
	if (c == 9.0f)
	{
		return QS ("dual swords, lying: the left one struck out");
	}
	return QS ("a straight punch at an unaware grunt's shotgun (on into its body)");
}

// vr_armedgrunt_aware_test.qc:57
float VR_AGAW_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGAW_Wid);
	float ternary, ternary_77501;
	// float(float c) VR_AGAW_Wid = { return (c == 4 || c == 5 || c == 6 || c == 9) ? WID_SWORD : ((c == 7 || c == 8) ? WID_NAILPISTOL : WID_SHOTGUN); };
	if ((c == 4.0f) || (c == 5.0f) || (c == 6.0f) || (c == 9.0f))
	{
		ternary = 13.0f;
		return ternary;
	}
	if ((c == 7.0f) || (c == 8.0f))
	{
		ternary_77501 = 29.0f;
	}
	else
	{
		ternary_77501 = 4.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_aware_test.qc:58
float VR_AGAW_Dual (float c)
{
	const FnFrame frame (fnum::VR_AGAW_Dual);
	// float(float c) VR_AGAW_Dual = { return c >= 5 && c <= 9; };
	return (c >= 5.0f) && (c <= 9.0f);
}

// vr_armedgrunt_aware_test.qc:61
Str VR_AGAW_Holds (Ent g_)
{
	QCPP_FN (VR_AGAW_Holds);
	int ternary, ternary_77501;
	if (E (g_)->vr_ag_prop)
	{
		ternary = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary = QS ("-").id ();
	}
	if (E (g_)->vr_ag_prop2)
	{
		ternary_77501 = E (E (g_)->vr_ag_prop2)->netname.id ();
	}
	else
	{
		ternary_77501 = QS ("-").id ();
	}
	return bi::sprintf (QS ("%s, %s"), ternary, ternary_77501);
}

// vr_armedgrunt_aware_test.qc:68
void VR_AGAW_PunchFrom (glm::vec3 at)
{
	QCPP_FN (VR_AGAW_PunchFrom);
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	bi::localcmd (bi::sprintf (QS ("vr_mock_hand_glide 0\nvr_mock_hand_to off %s\nvr_mock_button off grip 1\n"),
	                           qc::VR_AGTP_Xyz (at - (G->vr_agaw_way * 28.0f)).bits ()));
}

// vr_armedgrunt_aware_test.qc:74
void VR_AGAW_PunchThrough (glm::vec3 at)
{
	QCPP_FN (VR_AGAW_PunchThrough);
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	bi::localcmd (bi::sprintf (QS ("vr_mock_hand_glide 0.2\nvr_mock_hand_to off %s\n"),
	                           qc::VR_AGTP_Xyz (at + (G->vr_agaw_way * 10.0f)).bits ()));
}

// vr_armedgrunt_aware_test.qc:83
glm::vec3 VR_AGAW_Target (Ent g_, Ent w)
{
	QCPP_FN (VR_AGAW_Target);
	if (qc::VR_AG_Class (E (w)->weapon) == VR_AG_CLASS_MELEE)
	{
		qc::VR_AGS_HandLine (g_, w);
		return G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * 0.200000003f);
	}
	qc::VR_AG_WeaponLine (w);
	return (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
}

// vr_armedgrunt_aware_test.qc:95
void VR_AGAW_Calm (Ent g_)
{
	QCPP_FN (VR_AGAW_Calm);
	int p = G->vr_agt_player.ofs ();
	g_.set (&qfields::enemy, G->world);
	g_.set (&qfields::oldenemy, G->world);
	g_.set (&qfields::goalentity, G->world);
	g_.set (&qfields::vr_parry_stagger_until, 0.0f);
	bi::setorigin (g_, G->vr_agaw_home);
	bi::vectoyaw (E (p)->origin - E (g_)->origin);
	QSETF (g_, fld::angles_y, 720429, F (OFS_RETURN));
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	const SelfScope selfScope (g_);
	QCALLD (E (G->self)->th_stand);
}

// vr_armedgrunt_aware_test.qc:111
void VR_AGAW_End ()
{
	QCPP_FN (VR_AGAW_End);
	int p = G->vr_agt_player.ofs ();
	bi::localcmd (QS ("vr_mock_button off grip 0\nvr_mock_hand_glide 0\n"));
	bi::cvar_set (QS ("vr_agrunt_shotdisarm_chance"), Str (QI (bi::ftos (G->vr_agaw_keep_chance).bits ())));
	bi::cvar_set (QS ("vr_agrunt_shotdisarm_chance_scale"), Str (QI (bi::ftos (G->vr_agaw_keep_scale).bits ())));
	// (a tunable: set by `tune`)
	bi::localcmd (bi::sprintf (QS ("tune vr_agrunt_strike_beat %g\n"), G->vr_agaw_keep_beat));
	bi::cvar_set (QS ("vr_agrunt_disarm_yank"), Str (QI (bi::ftos (G->vr_agaw_keep_yank).bits ())));
	qc::VR_AGPT_Clear ();
	G->vr_agt_grunt = G->world;
	Ent (p).set (&qfields::enemy, G->world);
	// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)192.0f));
	Ent (p).set (&qfields::vrbits0, E (p)->vrbits0 - (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
	G->vr_agaw_case = 0.0f;
	G->vr_agaw_step = 0.0f;
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_aware_test.qc:130
void VR_AGAW_Spawn (float c)
{
	QCPP_FN (VR_AGAW_Spawn);
	float ternary;
	qc::VR_AGPT_Clear ();
	float wid = qc::VR_AGAW_Wid (c);
	if (qc::VR_AGAW_Dual (c) != 0.0f)
	{
		ternary = wid;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agt_weapon2 = ternary;
	G->vr_agt_grunt = qc::VR_AGT_Spawn (wid, 60.0f);
	G->vr_agt_weapon2 = 0.0f;
	G->vr_agaw_home = E (G->vr_agt_grunt)->origin;
	G->vr_agaw_round = 0.0f;
}

// vr_armedgrunt_aware_test.qc:144
void VR_AGAW_DualBlow (Ent g_)
{
	QCPP_FN (VR_AGAW_DualBlow);
	glm::vec3 at = qc::VR_AGAW_Target (g_, G->vr_agaw_aim);
	qc::VR_AG_WeaponLine (G->vr_agaw_aim);
	glm::vec3 side = qbi::normalize (
	    qc::VR_Cross (qbi::normalize (G->vr_ag_wb - G->vr_ag_wa), glm::vec3 (0.0f, 0.0f, 1.0f)));
	float t0 = 6.0f * qc::VRMetersToUnits ();
	float st = t0 / 72.0f;
	// VR_AGST_Blow(at + side * st * 0.5, '0 0 0', at - side * st * 0.5, '0 0 0', 1, side * -1, 6, TRUE, VR_MTHING_FIST);
	F (54559) = 0.0f;
	QCALL (qc::VR_AGST_Blow,
	       at + ((side * st) * 0.5f),
	       glm::vec3 (0.0f, 0.0f, 0.0f),
	       at - ((side * st) * 0.5f),
	       glm::vec3 (0.0f, 0.0f, 0.0f),
	       1.0f,
	       side * -1.0f,
	       6.0f,
	       1.0f);
	int first = E (g_)->vr_ag_prop.ofs ();
	int second = E (g_)->vr_ag_prop2.ofs ();
	const SelfScope selfScope {Ent (first)};
	qc::VR_AG_PropThink ();
	// (still held: not removed by a drop)
	if (second)
	{
		t0 = (E (g_)->vr_ag_prop.ofs () == second) || (E (g_)->vr_ag_prop2.ofs () == second);
	}
	if (QF (second) && t0)
	{
		G->self = Ent (second);
		qc::VR_AG_PropThink ();
	}
}

// vr_armedgrunt_aware_test.qc:165
void VR_AGAW_Watch (Ent g_)
{
	QCPP_FN (VR_AGAW_Watch);
	G->vr_agaw_stag = qbi::max_ (G->vr_agaw_stag, E (g_)->vr_parry_stagger_until);
}

// vr_armedgrunt_aware_test.qc:170
void VR_AGAW_Frame ()
{
	QCPP_FN (VR_AGAW_Frame);
	float t2 = F (87702); // (read before written on a path: the VM's slot)
	float t0;
	int t1;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_agaw_case;
	QSETF (p, fld::flags, 720567, (float)((int)(float)((int)E (p)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET));
	if (G->vr_agaw_step == 0.0f)
	{
		if (G->time < G->vr_agaw_until)
		{
			// (the last punch's fist on its way back; the last grunt gone a while)
			return;
		}
		if (g_)
		{
			qc::VR_AGPT_Clear ();
			G->vr_agt_grunt = G->world;
			G->vr_agaw_until = G->time + 0.300000012f;
			return;
		}
		if (c == 0.0f)
		{
			G->vr_agaw_keep_chance = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance);
			G->vr_agaw_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance_scale);
			G->vr_agaw_keep_beat = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_beat);
			G->vr_agaw_keep_yank = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
			// (no grab by the fist's own touch: a punch)
			bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
			qc::VR_AGPT_EmptyHand (Ent (p));
			Ent (p).set (&qfields::weapon2, WID_FIST);
			bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
			bi::cvar_set (QS ("vr_mock_hand_pull_off"), QS ("0"));
			bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
		}
		if (c >= qk::VR_AGAW_CASES)
		{
			qc::VR_AGAW_End ();
			return;
		}
		qc::VR_AGAW_Spawn (c);
		G->vr_agaw_step = 1.0f;
		// (armed and standing: its weapons placed, drawn)
		G->vr_agaw_until = G->time + 0.5f;
		return;
	}
	if (G->vr_agaw_step == 1.0f)
	{
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		int t90 = qc::VR_AGAW_Name (c).id ();
		t0 = QF (t90);
		I (OFS_RETURN) = qc::VR_AGAW_Holds (Ent (g_)).id ();
		t2 = F (OFS_RETURN);
		bi::sprintf (QS ("aware %g (%s): set up: armed (%s), after nobody (%s)"),
		             c,
		             t0,
		             t2,
		             E (g_)->enemy ? E (E (g_)->enemy)->classname.id () : QS ("-").id ());
		t0 = E (g_)->vr_ag_prop != G->world;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = (!qc::VR_AGAW_Dual (c) || (G->vr_agaw_round == 1.0f)) || E (g_)->vr_ag_prop2 != G->world;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (g_)->enemy.ofs () != p;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		G->vr_agaw_stag = 0.0f;
		G->vr_agaw_tries0 = G->vr_ag_tries;
		G->vr_agaw_shots = 0.0f;
		if ((c == 1.0f) || (c == 2.0f))
		{
			G->vr_agaw_shots = 1.0f;
			bi::cvar_set (QS ("vr_agrunt_shotdisarm_chance"), Str (c == 1.0f ? QS ("0").id () : QS ("1").id ()));
			bi::cvar_set (QS ("vr_agrunt_shotdisarm_chance_scale"),
			              Str (c == 1.0f ? QS ("0").id () : bi::ftos (G->vr_agaw_keep_scale).id ()));
			G->vr_agst_dist = 64.0f;
			G->vr_agst_kind = 0.0f;
			G->vr_agst_aim = 0.0f;
			// (one shotgun blast on its gun's middle: vr_armedgrunt_shot_test.qc)
			qc::VR_AGST_Fire (Ent (g_), E (g_)->vr_ag_prop);
			G->vr_agaw_step = 4.0f;
			// (its roll: the next frame)
			G->vr_agaw_until = G->time + 0.300000012f;
			return;
		}
		if ((c == 3.0f) || (c == 4.0f))
		{
			if (c == 3.0f)
			{
				bi::localcmd (QS ("tune vr_agrunt_strike_beat 0\n"));
				qc::VR_AGST_Hold (Ent (g_), 2.0f);
				// (its parry up, but after nobody: you came at it, VR_AGPar_Able's other way)
				Ent (g_).set (&qfields::enemy, G->world);
				Ent (p).set (&qfields::enemy, Ent (g_));
			}
			G->vr_agaw_step = 3.0f;
			return;
		}
		int left = E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f ? E (g_)->vr_ag_prop.ofs () : E (g_)->vr_ag_prop2.ofs ();
		int right = E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f ? E (g_)->vr_ag_prop2.ofs () : E (g_)->vr_ag_prop.ofs ();
		G->vr_agaw_aim = E (g_)->vr_ag_prop;
		if (qc::VR_AGAW_Dual (c) != 0.0f)
		{
			float leftFirst = (c == 5.0f) || (c == 7.0f) || (c == 9.0f);
			G->vr_agaw_aim = Ent (leftFirst == (G->vr_agaw_round == 0.0f) ? left : right);
		}
		if (G->vr_agaw_round == 1.0f)
		{
			// (the one left: in its right hand now, VR_AG_Settle)
			G->vr_agaw_aim = E (g_)->vr_ag_prop;
		}
		G->vr_agaw_other = Ent (
		    G->vr_agaw_aim == E (g_)->vr_ag_prop ? E (g_)->vr_ag_prop2.ofs () : E (g_)->vr_ag_prop.ofs ());
		if ((c == 9.0f) && (G->vr_agaw_step == 1.0f))
		{
			qc::VR_Knockdown_Start (Ent (g_));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, 0.0f, 40.0f);
			G->vr_agaw_step = 7.0f;
			G->vr_agaw_until = G->time + 1.5f;
			return;
		}
		if (qc::VR_AGAW_Dual (c) != 0.0f)
		{
			qc::VR_AGAW_DualBlow (Ent (g_));
			G->vr_agaw_step = 5.0f;
			// (checked now)
			G->vr_agaw_until = G->time;
			return;
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		G->vr_agaw_way = c == 10.0f ? G->v_forward : G->v_right;
		qc::VR_AGT_HandToHeight (Ent (p), E (G->vr_agaw_aim)->origin.z);
		qc::VR_AGAW_PunchFrom (qc::VR_AGAW_Target (Ent (g_), G->vr_agaw_aim));
		G->vr_agaw_step = 2.0f;
		// (the fist there: the mock's hand at rest)
		G->vr_agaw_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agaw_step == 2.0f)
	{
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		qc::VR_AGAW_PunchThrough (qc::VR_AGAW_Target (Ent (g_), G->vr_agaw_aim));
		G->vr_agaw_gap = 999.0f;
		G->vr_agaw_step = 5.0f;
		// (safety net: the punch takes 0.2 s)
		G->vr_agaw_until = G->time + 0.5f;
		return;
	}
	if (G->vr_agaw_step == 3.0f)
	{
		int w = E (g_)->vr_ag_prop.ofs ();
		qc::VR_AG_WeaponLine (Ent (w));
		glm::vec3 along = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
		glm::vec3 side = qbi::normalize (qc::VR_Cross (along, glm::vec3 (0.0f, 0.0f, 1.0f)));
		glm::vec3 at = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * (c == 4.0f ? 0.899999976f : 0.75f));
		float st = (6.0f * qc::VRMetersToUnits ()) / 72.0f;
		// VR_AGST_Blow(at + side * st * 0.5, '0 0 0', at - side * st * 0.5, '0 0 0', 1, side * -1, 6, TRUE, VR_MTHING_FIST);
		F (54559) = 0.0f;
		QCALL (qc::VR_AGST_Blow,
		       at + ((side * st) * 0.5f),
		       glm::vec3 (0.0f, 0.0f, 0.0f),
		       at - ((side * st) * 0.5f),
		       glm::vec3 (0.0f, 0.0f, 0.0f),
		       1.0f,
		       side * -1.0f,
		       6.0f,
		       1.0f);
		float pn = G->vr_agpar_n;
		float bn = G->vr_agbc_n;
		qc::VR_AG_WeaponStruck (Ent (g_), Ent (w));
		Ent (p).set (&qfields::enemy, G->world);
		if (c == 3.0f)
		{
			I (OFS_RETURN) = qc::VR_AGAW_Holds (Ent (g_)).id ();
			bi::sprintf (QS ("aware 3: parried (%s; %s): hunting you (%s)"),
			             G->vr_ag_strike_why,
			             QI (F (OFS_RETURN)),
			             E (g_)->enemy ? E (E (g_)->enemy)->classname.id () : QS ("-").id ());
			t0 = G->vr_agpar_n > pn;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t2 = E (g_)->vr_ag_prop.ofs () == w;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = E (g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		}
		else
		{
			bi::sprintf (QS ("aware 4: a blade contact (%s): still armed, hunting you (%s)"),
			             G->vr_agbc_why,
			             E (g_)->enemy ? E (E (g_)->enemy)->classname.id () : QS ("-").id ());
			t0 = G->vr_agbc_n > bn;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t2 = E (g_)->vr_ag_prop.ofs () == w;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = E (g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		}
		bi::sprintf (QS ("aware %g: one disarm attempt counted (%g)"), c, G->vr_ag_tries - G->vr_agaw_tries0);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_ag_tries - G->vr_agaw_tries0) == 1.0f));
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		G->vr_agaw_step = 0.0f;
		return;
	}
	if (G->vr_agaw_step == 4.0f)
	{
		qc::VR_AGAW_Watch (Ent (g_));
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		if ((c == 2.0f) && E (g_)->vr_ag_prop.bits () && (G->vr_agaw_shots < 3.0f))
		{
			E (g_)->vr_ag_prop.set (&qfields::vr_ags_cool, 0.0f);
			qc::VR_AGST_Fire (Ent (g_), E (g_)->vr_ag_prop);
			G->vr_agaw_shots = G->vr_agaw_shots + 1.0f;
			G->vr_agaw_until = G->time + 0.300000012f;
			return;
		}
		if (c == 1.0f)
		{
			I (OFS_RETURN) = qc::VR_AGAW_Holds (Ent (g_)).id ();
			bi::sprintf (QS ("aware 1: the roll lost: still armed (%s), hunting you (%s), attempts %g"),
			             QI (F (OFS_RETURN)),
			             E (g_)->enemy ? E (E (g_)->enemy)->classname.id () : QS ("-").id (),
			             G->vr_ag_tries - G->vr_agaw_tries0);
			t0 = E (g_)->vr_ag_prop != G->world;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t2 = E (g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2 && (G->vr_ag_tries > G->vr_agaw_tries0)));
		}
		else
		{
			I (OFS_RETURN) = qc::VR_AGAW_Holds (Ent (g_)).id ();
			bi::sprintf (QS ("aware 2: shot out (%s), staggered (%.2f s on), hunting you (%s)"),
			             F (OFS_RETURN),
			             G->vr_agaw_stag - G->time,
			             E (g_)->enemy ? E (E (g_)->enemy)->classname.id () : QS ("-").id ());
			t1 = QI (F (OFS_RETURN));
			t0 = QCPP_ENOT (E (g_)->vr_ag_prop) && float (G->vr_agaw_stag > 0.0f);
			if (QI (t0))
			{
				t2 = E (g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		}
		bi::cvar_set (QS ("vr_agrunt_shotdisarm_chance"), Str (QI (bi::ftos (G->vr_agaw_keep_chance).bits ())));
		bi::cvar_set (QS ("vr_agrunt_shotdisarm_chance_scale"), Str (QI (bi::ftos (G->vr_agaw_keep_scale).bits ())));
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		G->vr_agaw_step = 0.0f;
		return;
	}
	if (G->vr_agaw_step == 7.0f)
	{
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		float u = qc::VRMetersToUnits ();
		I (OFS_RETURN) = qc::VR_AGAW_Holds (Ent (g_)).id ();
		bi::sprintf (QS ("aware 9: floored gently, it holds both (%s; knockdown %g)"), F (OFS_RETURN), E (g_)->vr_knockdown);
		t0 = (E (g_)->vr_knockdown == 1.0f) && E (g_)->vr_ag_prop.bits ();
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && E (g_)->vr_ag_prop2.bits ()));
		qc::VR_AGAW_DualBlow (Ent (g_));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		bi::ragdollfling (Ent (g_), (((G->v_forward * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.300000012f)) * 6.0f) * u);
		G->vr_agaw_step = 8.0f;
		// (its body come to rest: the fall rule's impacts measured)
		G->vr_agaw_until = G->time + 1.0f;
		return;
	}
	if (G->vr_agaw_step == 8.0f)
	{
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		float gone9 = (E (g_)->vr_ag_prop != G->vr_agaw_aim) && (E (g_)->vr_ag_prop2 != G->vr_agaw_aim);
		float kept9 = (G->vr_agaw_other != G->world) &&
		              ((E (g_)->vr_ag_prop == G->vr_agaw_other) || (E (g_)->vr_ag_prop2 == G->vr_agaw_other));
		int t91 = qc::VR_AGAW_Holds (Ent (g_)).id ();
		t0 = E (g_)->vr_ag_fall_hit;
		t1 = t91;
		t0 = t0 / qc::VRMetersToUnits ();
		t0 = bi::sprintf (QS ("aware 9: lying, its left weapon struck out, its body knocked: the other kept (%s; strike: %s; hardest impact %.1f m/s)"),
		                  t1,
		                  G->vr_ag_strike_why,
		                  t0)
		         .bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float (gone9 && kept9));
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		G->vr_agaw_step = 0.0f;
		return;
	}
	if (G->vr_agaw_step == 5.0f)
	{
		qc::VR_AGAW_Watch (Ent (g_));
		float gone = (E (g_)->vr_ag_prop != G->vr_agaw_aim) && (E (g_)->vr_ag_prop2 != G->vr_agaw_aim);
		if (!QI (gone))
		{
			// vector hp = VRGetEntHandPos(p, cVR_OffHand);
			glm::vec3 hp = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
			t0 = qc::VR_AGS_HullGap (Ent (g_), G->vr_agaw_aim, 1.0f, hp, hp, 0.0f);
			float t92 = qc::VR_AGS_HullGap (Ent (g_), G->vr_agaw_aim, 2.0f, hp, hp, 0.0f);
			G->vr_agaw_gap = qbi::min_ (G->vr_agaw_gap, qbi::min_ (t0, t92));
		}
		if ((!gone) && (G->time < G->vr_agaw_until))
		{
			return;
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		bi::localcmd (bi::sprintf (QS ("vr_mock_button off grip 0\nvr_mock_hand_glide 0\nvr_mock_hand_to off %s\n"),
		                           qc::VR_AGTP_Xyz (((E (p)->origin - (G->v_forward * 12.0f)) - (G->v_right * 20.0f)) +
		                                            glm::vec3 (0.0f, 0.0f, 8.0f))
		                               .bits ()));
		if (!QI (gone))
		{
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("aware %g: the fist's least gap to the struck weapon or its hand %.1f"), c, G->vr_agaw_gap)
			        .bits ())));
		}
		G->vr_agaw_until = G->time + 0.100000001f;
		if ((c == 0.0f) || (c == 10.0f))
		{
			int t93 = qc::VR_AGAW_Holds (Ent (g_)).id ();
			t0 = G->vr_agaw_stag - G->time;
			t0 = bi::sprintf (QS ("aware %g: punched out of its hand (%s; strike: %s), staggered (%.2f s on), hunting you (%s)"),
			                  c,
			                  QF (t93),
			                  G->vr_ag_strike_why,
			                  t0,
			                  E (g_)->enemy ? E (E (g_)->enemy)->classname.id () : QS ("-").id ())
			         .bits ();
			t1 = QI (gone && (G->vr_agaw_stag > 0.0f));
			if (t1)
			{
				t2 = E (g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check (Str (QI (t0)), float (QF (t1) && t2));
			G->vr_agaw_case = G->vr_agaw_case + 1.0f;
			G->vr_agaw_step = 0.0f;
			return;
		}
		float kept = (E (g_)->vr_ag_prop == G->vr_agaw_other) || (E (g_)->vr_ag_prop2 == G->vr_agaw_other);
		t0 = G->vr_agaw_round + 1.0f;
		int ternary_77542 = E (G->vr_agaw_aim)->vr_ag_left != 0.0f ? QS ("left").id () : QS ("right").id ();
		int t94 = qc::VR_AGAW_Holds (Ent (g_)).id ();
		t0 = bi::sprintf (QS ("aware %g round %g: the struck %s weapon alone dropped: holds %s (strike: %s), hunting you %g"),
		                  c,
		                  t0,
		                  ternary_77542,
		                  QF (t94),
		                  G->vr_ag_strike_why,
		                  float (E (g_)->enemy.ofs () == p))
		         .bits ();
		t1 = QI (gone && ((G->vr_agaw_round == 1.0f) || kept));
		if (t1)
		{
			t2 = E (g_)->enemy.ofs () == p;
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (QF (t1) && t2));
		if ((G->vr_agaw_round == 0.0f) && E (g_)->vr_ag_prop.bits ())
		{
			G->vr_agaw_round = 1.0f;
			qc::VR_AGAW_Calm (Ent (g_));
			G->vr_agaw_step = 1.0f;
			// (its weapon placed in its other hand: drawn)
			G->vr_agaw_until = G->time + 0.5f;
			return;
		}
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		G->vr_agaw_step = 0.0f;
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
