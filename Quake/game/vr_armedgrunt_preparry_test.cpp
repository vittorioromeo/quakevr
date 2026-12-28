// vr_armedgrunt_preparry_test.cpp -- the game code of QuakeC's vr_armedgrunt_preparry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_preparry_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGPP_KeepName = 21091;
constexpr int VR_AGPP_KeepAll = 21092;
constexpr int VR_AGPP_Hands = 21093;
constexpr int VR_AGPP_Place = 21094;
constexpr int VR_AGPP_Setup = 21095;
constexpr int VR_AGPP_Cases = 21096;
constexpr int VR_AGPP_Name = 21097;
constexpr int VR_AGPP_Track = 21098;
constexpr int VR_AGPP_In = 21099;
constexpr int VR_AGPP_Note = 21100;
constexpr int VR_AGPP_Strike = 21101;
constexpr int VR_AGPP_Punch = 21102;
constexpr int VR_AGPP_Rolls = 21103;
constexpr int VR_AGPP_Frame = 21104;
constexpr int VR_AGPP_Case95 = 21105;
constexpr int VR_AGPP_Case96 = 21106;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_armedgrunt_preparry_test.qc:57
Str VR_AGPP_KeepName (float i)
{
	QCPP_FN (VR_AGPP_KeepName);
	if (i == 0.0f)
	{
		return QS ("vr_agrunt_preparry_chance");
	}
	if (i == 1.0f)
	{
		return QS ("vr_agrunt_preparry_interval");
	}
	if (i == 2.0f)
	{
		return QS ("vr_agrunt_preparry_delay_min");
	}
	if (i == 3.0f)
	{
		return QS ("vr_agrunt_preparry_delay_max");
	}
	if (i == 4.0f)
	{
		return QS ("vr_agrunt_preparry_guard_min");
	}
	if (i == 5.0f)
	{
		return QS ("vr_agrunt_preparry_guard_max");
	}
	if (i == 6.0f)
	{
		return QS ("vr_agrunt_preparry_recover_min");
	}
	if (i == 7.0f)
	{
		return QS ("vr_agrunt_preparry_recover_max");
	}
	if (i == 8.0f)
	{
		return QS ("vr_agrunt_windup_chance");
	}
	if (i == 9.0f)
	{
		return QS ("vr_agrunt_windup_read");
	}
	if (i == 10.0f)
	{
		return QS ("vr_agrunt_windup_delay_min");
	}
	if (i == 11.0f)
	{
		return QS ("vr_agrunt_windup_delay_max");
	}
	if (i == 12.0f)
	{
		return QS ("vr_agrunt_windup_guard_min");
	}
	if (i == 13.0f)
	{
		return QS ("vr_agrunt_windup_guard_max");
	}
	if (i == 14.0f)
	{
		return QS ("vr_agrunt_windup_recover_min");
	}
	if (i == 15.0f)
	{
		return QS ("vr_agrunt_windup_recover_max");
	}
	if (i == 16.0f)
	{
		return QS ("vr_agrunt_windup_rearm");
	}
	if (i == 17.0f)
	{
		return QS ("vr_agrunt_pcat_fist_chance");
	}
	if (i == 18.0f)
	{
		return QS ("vr_agrunt_pcat_fist_delay");
	}
	if (i == 19.0f)
	{
		return QS ("vr_agrunt_pcat_fist_guard");
	}
	if (i == 20.0f)
	{
		return QS ("vr_agrunt_pcat_fist_range");
	}
	if (i == 21.0f)
	{
		return QS ("vr_agrunt_pcat_fist_windup");
	}
	if (i == 22.0f)
	{
		return QS ("vr_agrunt_pcat_fist_pre");
	}
	if (i == 23.0f)
	{
		return QS ("vr_agrunt_strike_beat");
	}
	if (i == 24.0f)
	{
		return QS ("vr_agrunt_preparry");
	}
	if (i == 25.0f)
	{
		return QS ("vr_agrunt_windup_parry");
	}
	if (i == 26.0f)
	{
		return QS ("vr_agrunt_react_parry");
	}
	if (i == 27.0f)
	{
		return QS ("vr_agrunt_parry");
	}
	return QS ("");
}

// vr_armedgrunt_preparry_test.qc:91
void VR_AGPP_KeepAll (float restore)
{
	QCPP_FN (VR_AGPP_KeepAll);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AGPP_KEEPS))
	{
		int n = qc::VR_AGPP_KeepName (i).id ();
		if (!QI (restore))
		{
			game::ref (G->vr_agpp_keep, i) = bi::cvar (Str (n));
		}
		else
		{
			int ternary = i < qk::VR_AGPP_KEEP_CVARS ? QS ("tune ").id () : QS ("").id ();
			float t90 = game::at (G->vr_agpp_keep, i);
			bi::localcmd (bi::sprintf (QS ("%s%s %g\n"), ternary, n, t90));
		}
		i = i + 1.0f;
	}
}

// vr_armedgrunt_preparry_test.qc:110
void VR_AGPP_Hands (Ent p, float closed)
{
	QCPP_FN (VR_AGPP_Hands);
	qc::VR_AGPT_EmptyHand (p);
	p.set (&qfields::weapon2, WID_FIST);
	// p.vrbits0 = p.vrbits0 - (p.vrbits0 & (QVR_VRBITS0_MAINHAND_GRABBING | QVR_VRBITS0_OFFHAND_GRABBING));
	p.set (&qfields::vrbits0, E (p)->vrbits0 - (float)((int)E (p)->vrbits0 & (int)10.0f));
	if (closed != 0.0f)
	{
		p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
	}
}

// vr_armedgrunt_preparry_test.qc:123
void VR_AGPP_Place (Ent p, Ent g_, float pose)
{
	const FnFrame frame (fnum::VR_AGPP_Place);
	float mu = qc::VRMetersToUnits ();
	glm::vec3 head = qc::VRGetHeadPos (p);
	glm::vec3 fw = E (g_)->origin - head;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	glm::vec3 rt = qc::VR_Cross (fw, glm::vec3 (0.0f, 0.0f, 1.0f));
	glm::vec3 rest = (head + ((fw * 0.300000012f) * mu)) - (glm::vec3 (0.0f, 0.0f, 0.5f) * mu);
	glm::vec3 at = rest;
	if (pose == 1.0f)
	{
		at = (head + (glm::vec3 (0.0f, 0.0f, 0.150000006f) * mu)) + ((rt * 0.100000001f) * mu);
	}
	if (pose == 2.0f)
	{
		at = (head + ((rt * 0.550000012f) * mu)) - (glm::vec3 (0.0f, 0.0f, 0.200000003f) * mu);
	}
	p.set (&qfields::handpos, at);
	p.set (&qfields::offhandpos, rest - ((rt * 0.200000003f) * mu));
	p.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	p.set (&qfields::offhandvel, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_armedgrunt_preparry_test.qc:142
Str VR_AGPP_Setup (float t, float c)
{
	QCPP_FN (VR_AGPP_Setup);
	float ternary, ternary_77503;
	int s = QS ("tune vr_agrunt_pcat_fist_chance 1; tune vr_agrunt_pcat_fist_delay 1; tune vr_agrunt_pcat_fist_guard 1; tune vr_agrunt_pcat_fist_range 1; tune vr_agrunt_pcat_fist_windup 1; tune vr_agrunt_pcat_fist_pre 1; tune vr_agrunt_strike_beat 0; vr_agrunt_parry 1; vr_agrunt_react_parry 0\n")
	            .id ();
	if (t == 96.0f)
	{
		s = bi::strcat (Str (s),
		                QS ("vr_agrunt_preparry 1; vr_agrunt_windup_parry 0; tune vr_agrunt_preparry_interval 0.1\n"))
		        .id ();
		if (c == 5.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		bi::sprintf (QS ("tune vr_agrunt_preparry_chance %g\n"), ternary);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		if (c == 7.0f)
		{
			s = bi::strcat (Str (s),
			                QS ("tune vr_agrunt_preparry_delay_min 0.1; tune vr_agrunt_preparry_delay_max 0.4; tune vr_agrunt_preparry_guard_min 0.3; tune vr_agrunt_preparry_guard_max 0.6; tune vr_agrunt_preparry_recover_min 0.2; tune vr_agrunt_preparry_recover_max 0.5\n"))
			        .id ();
			return Str (s);
		}
		s = bi::strcat (Str (s),
		                QS ("tune vr_agrunt_preparry_delay_min 0.2; tune vr_agrunt_preparry_delay_max 0.2; tune vr_agrunt_preparry_guard_min 0.8; tune vr_agrunt_preparry_guard_max 0.8; tune vr_agrunt_preparry_recover_min 0.6; tune vr_agrunt_preparry_recover_max 0.6\n"))
		        .id ();
		return Str (s);
	}
	s = bi::strcat (Str (s),
	                QS ("vr_agrunt_preparry 0; vr_agrunt_windup_parry 1; tune vr_agrunt_windup_read 0.08; tune vr_agrunt_windup_rearm 1\n"))
	        .id ();
	if (c == 5.0f)
	{
		return bi::strcat (Str (s),
		                   QS ("tune vr_agrunt_windup_chance 0.5; tune vr_agrunt_preparry_chance 0.5; tune vr_agrunt_windup_delay_min 0.1; tune vr_agrunt_windup_delay_max 0.3; tune vr_agrunt_preparry_delay_min 0.1; tune vr_agrunt_preparry_delay_max 0.3\n"));
	}
	if (c == 4.0f)
	{
		ternary_77503 = 0.0f;
	}
	else
	{
		ternary_77503 = 1.0f;
	}
	bi::sprintf (QS ("tune vr_agrunt_windup_chance %g\n"), ternary_77503);
	s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
	return bi::strcat (Str (s),
	                   QS ("tune vr_agrunt_windup_delay_min 0.15; tune vr_agrunt_windup_delay_max 0.15; tune vr_agrunt_windup_guard_min 0.5; tune vr_agrunt_windup_guard_max 0.5; tune vr_agrunt_windup_recover_min 0.6; tune vr_agrunt_windup_recover_max 0.6\n"));
}

// vr_armedgrunt_preparry_test.qc:177
float VR_AGPP_Cases (float t)
{
	const FnFrame frame (fnum::VR_AGPP_Cases);
	float ternary;
	// float(float t) VR_AGPP_Cases = { return t == 96 ? 8 : 6; };
	if (t == 96.0f)
	{
		ternary = 8.0f;
		return ternary;
	}
	ternary = 6.0f;
	return ternary;
}

// vr_armedgrunt_preparry_test.qc:180
Str VR_AGPP_Name (float t, float c)
{
	QCPP_FN (VR_AGPP_Name);
	if (t == 96.0f)
	{
		if (c == 0.0f)
		{
			return QS ("96.0 shove ready: no guard");
		}
		if (c == 1.0f)
		{
			return QS (
			    "96.1 shove cooling: guard 0.2 s after the roll, 0.8 s; strike in it parried, in the recovery disarms");
		}
		if (c == 2.0f)
		{
			return QS ("96.2 recovery 0.6 s, then the guard again");
		}
		if (c == 3.0f)
		{
			return QS ("96.3 punch through its barrel: in the guard parried, in the recovery disarmed in full");
		}
		if (c == 4.0f)
		{
			return QS ("96.4 176 units off: no guard");
		}
		if (c == 5.0f)
		{
			return QS ("96.5 chance 0: never");
		}
		if (c == 6.0f)
		{
			return QS ("96.6 a sword grunt, shove ready: guards");
		}
		return QS ("96.7 random times within their ranges");
	}
	if (c == 0.0f)
	{
		return QS ("98.0 hand at rest: no guard");
	}
	if (c == 1.0f)
	{
		return QS ("98.1 raised overhead: guard after read + delay, 0.5 s; bait, strike in the recovery disarms");
	}
	if (c == 2.0f)
	{
		return QS ("98.2 held overhead: one guard; lowered and raised again: a second");
	}
	if (c == 3.0f)
	{
		return QS ("98.3 cocked to the side: guards");
	}
	if (c == 4.0f)
	{
		return QS ("98.4 chance 0: one roll, no guard");
	}
	return QS ("98.5 an axe raised: parried more often and sooner than a shotgun");
}

// vr_armedgrunt_preparry_test.qc:202
void VR_AGPP_Track (Ent g_)
{
	QCPP_FN (VR_AGPP_Track);
	float s = E (g_)->vr_agg_state;
	if (s == G->vr_agpp_prev)
	{
		return;
	}
	if (s == 1.0f)
	{
		G->vr_agpp_t1 = G->time;
	}
	if (s == 2.0f)
	{
		G->vr_agpp_tR = G->time;
		G->vr_agpp_raises = G->vr_agpp_raises + 1.0f;
	}
	if (s == 3.0f)
	{
		G->vr_agpp_tD = G->time;
	}
	// (its recovery over: idle, or a roll won at once)
	if (G->vr_agpp_prev == 3.0f)
	{
		G->vr_agpp_tE = G->time;
	}
	G->vr_agpp_prev = s;
}

// vr_armedgrunt_preparry_test.qc:216
float VR_AGPP_In (float x, float lo, float hi)
{
	QCPP_FN (VR_AGPP_In);
	// float(float x, float lo, float hi) VR_AGPP_In = { return x >= lo - VR_AGPP_FRAME * 1.5 && x <= hi + VR_AGPP_FRAME * 1.5; };
	return (x >= (lo - 0.020849999f)) && (x <= (hi + 0.020849999f));
}

// vr_armedgrunt_preparry_test.qc:220
void VR_AGPP_Note (float ok, Str what)
{
	QCPP_FN (VR_AGPP_Note);
	G->vr_agpp_ok = G->vr_agpp_ok && ok;
	qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("  guard %g.%g: %s%s"),
	                                        qbi::cvar_hget (G->cvarh_vr_agrunt_test),
	                                        G->vr_agpp_case,
	                                        ok != 0.0f ? QS ("").id () : QS ("[x] ").id (),
	                                        what)
	                               .bits ())));
}

// vr_armedgrunt_preparry_test.qc:227
void VR_AGPP_Strike (Ent g_)
{
	QCPP_FN (VR_AGPP_Strike);
	int w = E (g_)->vr_ag_prop.ofs ();
	qc::VR_AG_WeaponLine (Ent (w));
	glm::vec3 along = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
	glm::vec3 side = qbi::normalize (qc::VR_Cross (along, glm::vec3 (0.0f, 0.0f, 1.0f)));
	glm::vec3 bar = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * 0.75f);
	float step = (6.0f * qc::VRMetersToUnits ()) / 72.0f;
	// VR_AGST_Blow(bar + side * step * 0.5, '0 0 0', bar - side * step * 0.5, '0 0 0', 1, side * -1, 6, TRUE, VR_MTHING_FIST);
	F (54559) = 0.0f;
	QCALL (qc::VR_AGST_Blow,
	       bar + ((side * step) * 0.5f),
	       glm::vec3 (0.0f, 0.0f, 0.0f),
	       bar - ((side * step) * 0.5f),
	       glm::vec3 (0.0f, 0.0f, 0.0f),
	       1.0f,
	       side * -1.0f,
	       6.0f,
	       1.0f);
	qc::VR_AG_WeaponStruck (g_, Ent (w));
}

// vr_armedgrunt_preparry_test.qc:240
float VR_AGPP_Punch (Ent g_)
{
	QCPP_FN (VR_AGPP_Punch);
	int w = E (g_)->vr_ag_prop.ofs ();
	qc::VR_AG_WeaponLine (Ent (w));
	glm::vec3 along = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
	glm::vec3 side = qbi::normalize (qc::VR_Cross (along, glm::vec3 (0.0f, 0.0f, 1.0f)));
	glm::vec3 bar = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * 0.75f);
	float step = (6.0f * qc::VRMetersToUnits ()) / 72.0f;
	glm::vec3 a = bar + ((side * step) * 0.5f);
	glm::vec3 b = bar - ((side * step) * 0.5f);
	// VR_AGST_Blow(a, '0 0 0', b, '0 0 0', 1, normalize(b - a), 6, TRUE, VR_MTHING_FIST);
	QSETV (OFS_RETURN, qbi::normalize (b - a));
	F (54559) = 0.0f;
	QCALL (qc::VR_AGST_Blow, a, glm::vec3 (0.0f, 0.0f, 0.0f), b, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, QV (OFS_RETURN), 6.0f, 1.0f);
	QSETV (OFS_RETURN, qc::VR_AGPar_Chest (g_));
	QSETV (OFS_RETURN, qc::VR_AGPT2_At (g_, QV (OFS_RETURN)));
	return qc::VR_AGST_Melee (g_, QV (OFS_RETURN), qbi::normalize (b - a));
}

// vr_armedgrunt_preparry_test.qc:256
float VR_AGPP_Rolls (Ent g_, float wid, float kind, float n)
{
	QCPP_FN (VR_AGPP_Rolls);
	float ternary;
	int p = G->vr_agt_player.ofs ();
	Ent (p).set (&qfields::weapon, wid);
	Ent (p).set (&qfields::weaponinst, G->world);
	float won = 0.0f;
	float sum = 0.0f;
	G->vr_agpp_d_lo = 100.0f;
	G->vr_agpp_d_hi = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		g_.set (&qfields::vr_agg_state, 0.0f);
		if (qc::VR_AGG_Roll (g_, Ent (p), qk::cVR_MainHand, kind) != 0.0f)
		{
			won = won + 1.0f;
			sum = sum + G->vr_agg_last_delay;
			G->vr_agpp_d_lo = qbi::min_ (G->vr_agpp_d_lo, G->vr_agg_last_delay);
			G->vr_agpp_d_hi = qbi::max_ (G->vr_agpp_d_hi, G->vr_agg_last_delay);
		}
		i = i + 1.0f;
	}
	g_.set (&qfields::vr_agg_state, 0.0f);
	Ent (p).set (&qfields::weapon, WID_FIST);
	if (won > 0.0f)
	{
		ternary = sum / won;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agpp_tE = ternary;
	return won / n;
}

// vr_armedgrunt_preparry_test.qc:286
void VR_AGPP_Frame (float t)
{
	QCPP_FN (VR_AGPP_Frame);
	int ternary_77505;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_agpp_case == 0.0f)
		{
			qc::VR_AGPP_KeepAll (0.0f);
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		}
		float t90 = qc::VR_AGPP_Cases (t);
		if (G->vr_agpp_case >= t90)
		{
			qc::VR_AGPP_KeepAll (1.0f);
			qc::VR_AGPT_Clear ();
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			Ent (p).set (&qfields::vrbits0,
			             E (p)->vrbits0 - (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
			G->vr_agpp_case = 0.0f;
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		qc::VR_AGPT_Clear ();
		qc::VR_AGPP_Hands (Ent (p), float (t == 98.0f));
		bi::localcmd (Str (QI (qc::VR_AGPP_Setup (t, G->vr_agpp_case).bits ())));
		float wid = WID_SHOTGUN;
		if ((t == 96.0f) && (G->vr_agpp_case == 6.0f))
		{
			wid = WID_SWORD;
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn (wid, (t == 96.0f) && (G->vr_agpp_case == 4.0f) ? 200.0f : 60.0f);
		G->vr_agpp_until = G->time + 5.0f;
		G->vr_agpp_ok = 1.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGPP_Hands (Ent (p), float (t == 98.0f));
		if (t == 98.0f)
		{
			qc::VR_AGPP_Place (Ent (p), Ent (g_), 0.0f);
		}
		float t0 = (qbi::cvar_hget (G->cvarh_vr_agrunt_pcat_fist_pre) == 1.0f) &&
		           (qbi::cvar_hget (G->cvarh_vr_agrunt_react_parry) == 0.0f);
		if (QI (t0))
		{
			ternary_77505 = t == 96.0f ? QI (qbi::cvar_hget (G->cvarh_vr_agrunt_preparry_interval) == 0.100000001f)
			                           : QI (qbi::cvar_hget (G->cvarh_vr_agrunt_windup_rearm) == 1.0f);
		}
		float tuned = t0 && QF (ternary_77505);
		t0 = E (g_)->takedamage;
		int t1 = E (g_)->vr_ag_prop.ofs ();
		if (!((t0 && QF (t1) && (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f)) && tuned))
		{
			if (G->time > G->vr_agpp_until)
			{
				int t91 = qc::VR_AGPP_Name (t, G->vr_agpp_case).id ();
				F (OFS_PARM0) = bi::sprintf (QS ("guard %s: timed out (takedamage %g, weapon %g, tuned %g)"),
				                             QF (t91),
				                             E (g_)->takedamage,
				                             float (E (g_)->vr_ag_prop != G->world),
				                             tuned)
				                    .bits ();
				F (OFS_PARM1) = 0.0f;
				QCPP_CALL (727952, 2, game::entry<qc::VR_AGT_Check>);
				G->vr_agt_step = 3.0f;
			}
			return;
		}
		// (aware of you, its parry down)
		qc::VR_AGST_Hold (Ent (g_), 1.0f);
		Ent (g_).set (&qfields::vr_agg_state, 0.0f);
		Ent (g_).set (&qfields::vr_agg_next, 0.0f);
		Ent (g_).set (&qfields::vr_agg_wup0, 0.0f);
		Ent (g_).set (&qfields::vr_agg_wup1, 0.0f);
		Ent (g_).set (&qfields::vr_agg_wread0, 0.0f);
		Ent (g_).set (&qfields::vr_agg_wread1, 0.0f);
		Ent (g_).set (&qfields::vr_eshove_next,
		              (t == 96.0f) && ((G->vr_agpp_case == 0.0f) || (G->vr_agpp_case == 6.0f)) ? 0.0f : G->time + 1000.0f);
		G->vr_agpp_t0 = G->time;
		G->vr_agpp_prev = 0.0f;
		G->vr_agpp_t1 = 0.0f;
		G->vr_agpp_tR = 0.0f;
		G->vr_agpp_tD = 0.0f;
		G->vr_agpp_tE = 0.0f;
		G->vr_agpp_raises = 0.0f;
		G->vr_agpp_rolls0 = G->vr_agg_rolls;
		G->vr_agpp_sub = 0.0f;
		G->vr_agpp_tRaise = 0.0f;
		G->vr_agpp_pose = 0.0f;
		G->vr_agpp_n0 = G->vr_agpar_n;
		G->vr_agpp_d_lo = 100.0f;
		G->vr_agpp_d_hi = 0.0f;
		G->vr_agpp_until = G->time + 10.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		qc::VR_AGPP_Hands (Ent (p), float (t == 98.0f));
		if (E (g_)->vr_ag_prop)
		{
			Ent (g_).set (&qfields::health, 1000.0f);
			Ent (g_).set (&qfields::pain_finished, 0.0f);
		}
		qc::VR_AGPP_Track (Ent (g_));
		if (G->time > G->vr_agpp_until)
		{
			bi::sprintf (QS ("timed out at its step %g (state %g)"), G->vr_agpp_sub, E (g_)->vr_agg_state);
			qc::VR_AGPP_Note (0.0f, Str (QI (F (OFS_RETURN))));
			G->vr_agt_step = 3.0f;
		}
		else if (t == 96.0f)
		{
			qc::VR_AGPP_Case95 (Ent (g_), G->vr_agpp_case);
		}
		else
		{
			qc::VR_AGPP_Case96 (Ent (g_), G->vr_agpp_case);
		}
		if (G->vr_agt_step == 3.0f)
		{
			int t92 = qc::VR_AGPP_Name (t, G->vr_agpp_case).id ();
			F (OFS_PARM0) = bi::sprintf (QS ("guard %s"), QF (t92)).bits ();
			F (OFS_PARM1) = G->vr_agpp_ok;
			QCPP_CALL (728043, 2, game::entry<qc::VR_AGT_Check>);
		}
		return;
	}
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	G->vr_agpp_case = G->vr_agpp_case + 1.0f;
	G->vr_agt_step = 0.0f;
}

// vr_armedgrunt_preparry_test.qc:397
void VR_AGPP_Case95 (Ent g_, float c)
{
	QCPP_FN (VR_AGPP_Case95);
	float t0;
	float el = G->time - G->vr_agpp_t0;
	float rolls = G->vr_agg_rolls - G->vr_agpp_rolls0;
	if ((c == 0.0f) || (c == 4.0f) || (c == 5.0f))
	{
		if (el < 1.0f)
		{
			return;
		}
		t0 = (G->vr_agpp_raises == 0.0f) && (G->vr_agpp_t1 == 0.0f);
		bi::sprintf (QS ("guards %g"), G->vr_agpp_raises);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		int ternary = c == 5.0f ? QI (rolls >= 8.0f) : QI (rolls == 0.0f);
		bi::sprintf (QS ("rolls %g in 1 s"), rolls);
		qc::VR_AGPP_Note (QF (ternary), Str (QI (F (OFS_RETURN))));
		G->vr_agt_step = 3.0f;
		return;
	}
	if (c == 6.0f)
	{
		if (G->vr_agpp_raises > 0.0f)
		{
			bi::sprintf (QS ("raised %.2f s in"), G->vr_agpp_tR - G->vr_agpp_t0);
			qc::VR_AGPP_Note (1.0f, Str (QI (F (OFS_RETURN))));
			G->vr_agt_step = 3.0f;
			return;
		}
		if (el > 1.0f)
		{
			qc::VR_AGPP_Note (0.0f, QS ("no guard in 1 s"));
			G->vr_agt_step = 3.0f;
		}
		return;
	}
	if (c == 7.0f)
	{
		if (G->vr_agpp_sub < 4.0f)
		{
			if ((E (g_)->vr_agg_state == 2.0f) && (G->vr_agpp_raises == (G->vr_agpp_sub + 1.0f)) &&
			    (G->vr_agpp_tR == G->time))
			{
				float d = G->vr_agpp_tR - G->vr_agpp_t1;
				G->vr_agpp_d_lo = qbi::min_ (G->vr_agpp_d_lo, d);
				G->vr_agpp_d_hi = qbi::max_ (G->vr_agpp_d_hi, d);
				F (OFS_RETURN) = qc::VR_AGPP_In (d, 0.100000001f, 0.400000006f);
				t0 = F (OFS_RETURN);
				bi::sprintf (QS ("delay %.3f"), d);
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			}
			if ((E (g_)->vr_agg_state == 3.0f) && (G->vr_agpp_tD == G->time))
			{
				float gd = G->vr_agpp_tD - G->vr_agpp_tR;
				F (OFS_RETURN) = qc::VR_AGPP_In (gd, 0.300000012f, 0.600000024f);
				t0 = F (OFS_RETURN);
				bi::sprintf (QS ("guard %.3f"), gd);
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			}
			if ((E (g_)->vr_agg_state <= 1.0f) && (G->vr_agpp_tE == G->time) && (G->vr_agpp_tD > 0.0f))
			{
				float rd = G->vr_agpp_tE - G->vr_agpp_tD;
				F (OFS_RETURN) = qc::VR_AGPP_In (rd, 0.200000003f, 0.5f);
				t0 = F (OFS_RETURN);
				bi::sprintf (QS ("recovery %.3f"), rd);
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
				G->vr_agpp_sub = G->vr_agpp_sub + 1.0f;
			}
			return;
		}
		// VR_AGPP_Note(vr_agpp_d_hi - vr_agpp_d_lo > VR_AGPP_FRAME * 1.5, sprintf("delays %.3f-%.3f (not all one)",
		t0 = (G->vr_agpp_d_hi - G->vr_agpp_d_lo) > 0.020849999f;
		bi::sprintf (QS ("delays %.3f-%.3f (not all one)"), G->vr_agpp_d_lo, G->vr_agpp_d_hi);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agpp_sub == 0.0f)
	{
		if ((E (g_)->vr_agg_state == 2.0f) && (E (g_)->vr_agpar_w >= 0.899999976f))
		{
			float dl = G->vr_agpp_tR - G->vr_agpp_t1;
			F (OFS_RETURN) = qc::VR_AGPP_In (dl, 0.200000003f, 0.200000003f);
			t0 = F (OFS_RETURN);
			bi::sprintf (QS ("raised %.3f s after the roll"), dl);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			if (c == 1.0f)
			{
				int lab = qc::VR_AGG_Label (g_).id ();
				t0 = QCPP_SEQ (bi::substring (Str (lab), 0.0f, 8.0f).id (), QS ("preparry"));
				bi::sprintf (QS ("label '%s'"), lab);
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
				float n0 = G->vr_agpar_n;
				qc::VR_AGPP_Strike (g_);
				t0 = G->vr_agpar_n > n0 && E (g_)->vr_ag_prop != G->world;
				bi::sprintf (QS ("a strike in it: parried %g, %s (%s)"),
				             G->vr_agpar_n - n0,
				             E (g_)->vr_ag_prop ? QS ("armed").id () : QS ("disarmed").id (),
				             G->vr_ag_strike_why);
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			}
			if (c == 3.0f)
			{
				float dmg = qc::VR_AGPP_Punch (g_);
				float kept = 20.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
				t0 = (qbi::fabs (dmg - kept) < 0.00999999978f) && (E (g_)->vr_ag_prop != G->world);
				bi::sprintf (QS ("a punch in it: %g damage (parried %g), %s"),
				             dmg,
				             kept,
				             E (g_)->vr_ag_prop ? QS ("armed").id () : QS ("disarmed").id ());
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			}
			G->vr_agpp_sub = 1.0f;
		}
		return;
	}
	if (G->vr_agpp_sub == 1.0f)
	{
		if ((E (g_)->vr_agg_state == 3.0f) && (G->vr_agpp_tD > 0.0f))
		{
			float gt = G->vr_agpp_tD - G->vr_agpp_tR;
			F (OFS_RETURN) = qc::VR_AGPP_In (gt, 0.800000012f, 0.800000012f);
			t0 = F (OFS_RETURN);
			bi::sprintf (QS ("guard %.3f s"), gt);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			if (c == 1.0f)
			{
				qc::VR_AGPP_Strike (g_);
				t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
				bi::sprintf (QS ("a strike in the recovery: %s (%s)"),
				             E (g_)->vr_ag_prop ? QS ("armed").id () : QS ("disarmed").id (),
				             G->vr_ag_strike_why);
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
				G->vr_agt_step = 3.0f;
				return;
			}
			if (c == 3.0f)
			{
				float dmg2 = qc::VR_AGPP_Punch (g_);
				float kept2 = 20.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
				t0 = dmg2 > (kept2 + 0.00999999978f) && QCPP_ENOT (E (g_)->vr_ag_prop);
				bi::sprintf (QS ("a punch in the recovery: %g damage, %s"),
				             dmg2,
				             E (g_)->vr_ag_prop ? QS ("armed").id () : QS ("disarmed").id ());
				qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
				G->vr_agt_step = 3.0f;
				return;
			}
			t0 = !qc::VR_AGPar_Able (g_, G->vr_agt_player);
			bi::sprintf (QS ("can't parry: %s"), G->vr_agpar_why);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			G->vr_agpp_sub = 2.0f;
		}
		return;
	}
	if (G->vr_agpp_raises >= 2.0f)
	{
		float rt = G->vr_agpp_tE - G->vr_agpp_tD;
		F (OFS_RETURN) = qc::VR_AGPP_In (rt, 0.600000024f, 0.600000024f);
		t0 = F (OFS_RETURN);
		bi::sprintf (QS ("recovery %.3f s"), rt);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		float again = G->vr_agpp_tR - G->vr_agpp_tE;
		// VR_AGPP_Note(again <= 0.1 + 0.2 + VR_AGPP_FRAME * 3, sprintf("raised again %.3f s after", again));
		t0 = again <= 0.341700017f;
		bi::sprintf (QS ("raised again %.3f s after"), again);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		G->vr_agt_step = 3.0f;
	}
}

// vr_armedgrunt_preparry_test.qc:524
void VR_AGPP_Case96 (Ent g_, float c)
{
	QCPP_FN (VR_AGPP_Case96);
	float t0;
	int p = G->vr_agt_player.ofs ();
	float el = G->time - G->vr_agpp_t0;
	float rolls = G->vr_agg_rolls - G->vr_agpp_rolls0;
	if (c == 5.0f)
	{
		float sk = qc::VR_AGPar_SkillReact ();
		// float mw = VR_AGPP_Rolls(g, WID_AXE, 2, 400);
		float mw = qc::VR_AGPP_Rolls (g_, 2.0f, 2.0f, 400.0f);
		float md = G->vr_agpp_tE;
		float lo = G->vr_agpp_d_lo;
		float hi = G->vr_agpp_d_hi;
		float mr = (0.100000001f * qc::VR_AGG_Mult (0.0f, 1.0f)) * sk;
		float mx = (0.300000012f * qc::VR_AGG_Mult (0.0f, 1.0f)) * sk;
		t0 = lo >= (mr - 9.99999975e-05f) && hi <= (mx + 9.99999975e-05f);
		bi::sprintf (QS ("axe delays %.3f-%.3f in %.3f-%.3f"), lo, hi, mr, mx);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		float gw = qc::VR_AGPP_Rolls (g_, WID_SHOTGUN, 2.0f, 400.0f);
		float gdl = G->vr_agpp_tE;
		mr = (0.100000001f * qc::VR_AGG_Mult (1.0f, 1.0f)) * sk;
		mx = (0.300000012f * qc::VR_AGG_Mult (1.0f, 1.0f)) * sk;
		t0 = G->vr_agpp_d_lo >= (mr - 9.99999975e-05f) && G->vr_agpp_d_hi <= (mx + 9.99999975e-05f);
		bi::sprintf (QS ("shotgun delays %.3f-%.3f in %.3f-%.3f"), G->vr_agpp_d_lo, G->vr_agpp_d_hi, mr, mx);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		t0 = mw > (gw + 0.100000001f);
		bi::sprintf (QS ("wind-up parried: axe %.2f, shotgun %.2f"), mw, gw);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		t0 = md < gdl;
		bi::sprintf (QS ("mean delay: axe %.3f s, shotgun %.3f s"), md, gdl);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		float pm = qc::VR_AGPP_Rolls (g_, WID_AXE, 1.0f, 400.0f);
		float pg = qc::VR_AGPP_Rolls (g_, WID_SHOTGUN, 1.0f, 400.0f);
		t0 = pm > (pg + 0.100000001f);
		bi::sprintf (QS ("preventive: axe %.2f, shotgun %.2f"), pm, pg);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		G->vr_agt_step = 3.0f;
		return;
	}
	float pose = 0.0f;
	if ((c == 1.0f) || (c == 2.0f) || (c == 4.0f))
	{
		pose = 1.0f;
	}
	if (c == 3.0f)
	{
		pose = 2.0f;
	}
	// (lowered once its guard dropped)
	if ((c == 1.0f) && (G->vr_agpp_sub >= 1.0f))
	{
		pose = 0.0f;
	}
	// (lowered for 0.2 s)
	if ((c == 2.0f) && (G->vr_agpp_sub == 1.0f))
	{
		pose = 0.0f;
	}
	if ((pose != G->vr_agpp_pose) && (pose > 0.0f))
	{
		G->vr_agpp_tRaise = G->time;
	}
	G->vr_agpp_pose = pose;
	qc::VR_AGPP_Place (Ent (p), g_, pose);
	if ((c == 0.0f) || (c == 4.0f))
	{
		if (el < 1.0f)
		{
			return;
		}
		t0 = G->vr_agpp_raises == 0.0f;
		bi::sprintf (QS ("guards %g"), G->vr_agpp_raises);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		int ternary = c == 4.0f ? QI (rolls == 1.0f) : QI (rolls == 0.0f);
		bi::sprintf (QS ("rolls %g in 1 s"), rolls);
		qc::VR_AGPP_Note (QF (ternary), Str (QI (F (OFS_RETURN))));
		G->vr_agt_step = 3.0f;
		return;
	}
	if (c == 3.0f)
	{
		if (G->vr_agpp_raises > 0.0f)
		{
			bi::sprintf (QS ("raised %.3f s after the raise"), G->vr_agpp_tR - G->vr_agpp_tRaise);
			qc::VR_AGPP_Note (1.0f, Str (QI (F (OFS_RETURN))));
			G->vr_agt_step = 3.0f;
			return;
		}
		if (el > 1.0f)
		{
			bi::sprintf (QS ("no guard in 1 s (rolls %g)"), rolls);
			qc::VR_AGPP_Note (0.0f, Str (QI (F (OFS_RETURN))));
			G->vr_agt_step = 3.0f;
		}
		return;
	}
	if (c == 1.0f)
	{
		if (G->vr_agpp_sub == 0.0f && E (g_)->vr_agg_state == 2.0f && (G->vr_agpp_tR == G->time))
		{
			float dl = G->vr_agpp_tR - G->vr_agpp_tRaise;
			// VR_AGPP_Note(VR_AGPP_In(dl, 0.08 + 0.15, 0.08 + 0.15 + VR_AGPP_FRAME), sprintf("raised %.3f s after the raise", dl));
			F (OFS_RETURN) = qc::VR_AGPP_In (dl, 0.230000004f, 0.243900001f);
			t0 = F (OFS_RETURN);
			bi::sprintf (QS ("raised %.3f s after the raise"), dl);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			int lab = qc::VR_AGG_Label (g_).id ();
			t0 = QCPP_SEQ (bi::substring (Str (lab), 0.0f, 6.0f).id (), QS ("windup"));
			bi::sprintf (QS ("label '%s'"), lab);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_agpp_sub == 0.0f && E (g_)->vr_agg_state == 3.0f && (G->vr_agpp_tD > 0.0f))
		{
			float gt = G->vr_agpp_tD - G->vr_agpp_tR;
			F (OFS_RETURN) = qc::VR_AGPP_In (gt, 0.5f, 0.5f);
			t0 = F (OFS_RETURN);
			bi::sprintf (QS ("guard %.3f s"), gt);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			int lab2 = qc::VR_AGG_Label (g_).id ();
			t0 = QCPP_SEQ (bi::substring (Str (lab2), 0.0f, 10.0f).id (), QS ("recovering"));
			bi::sprintf (QS ("label '%s'"), lab2);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			// (lowered from the next frame)
			G->vr_agpp_sub = 1.0f;
			G->vr_agpp_tRaise = G->time;
			return;
		}
		if ((G->vr_agpp_sub == 1.0f) && ((G->time - G->vr_agpp_tRaise) >= 0.100000001f))
		{
			qc::VR_AGPP_Strike (g_);
			t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
			bi::sprintf (QS ("a strike in the recovery: %s (%s)"),
			             E (g_)->vr_ag_prop ? QS ("armed").id () : QS ("disarmed").id (),
			             G->vr_ag_strike_why);
			qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
			G->vr_agt_step = 3.0f;
		}
		return;
	}
	if ((G->vr_agpp_sub == 0.0f) && (el >= 2.0f))
	{
		t0 = (G->vr_agpp_raises == 1.0f) && (rolls == 1.0f);
		bi::sprintf (QS ("held 2 s: guards %g, rolls %g"), G->vr_agpp_raises, rolls);
		qc::VR_AGPP_Note (t0, Str (QI (F (OFS_RETURN))));
		G->vr_agpp_sub = 1.0f;
		G->vr_agpp_tD = G->time;
		return;
	}
	if (G->vr_agpp_sub == 1.0f && (G->time - G->vr_agpp_tD) >= 0.200000003f)
	{
		G->vr_agpp_sub = 2.0f;
		G->vr_agpp_tD = G->time;
		return;
	}
	if (G->vr_agpp_sub == 2.0f)
	{
		if (G->vr_agpp_raises >= 2.0f)
		{
			bi::sprintf (QS ("raised again: %.3f s after"), G->time - G->vr_agpp_tD);
			qc::VR_AGPP_Note (1.0f, Str (QI (F (OFS_RETURN))));
			G->vr_agt_step = 3.0f;
			return;
		}
		if ((G->time - G->vr_agpp_tD) > 1.0f)
		{
			qc::VR_AGPP_Note (0.0f, QS ("not raised again in 1 s"));
			G->vr_agt_step = 3.0f;
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
