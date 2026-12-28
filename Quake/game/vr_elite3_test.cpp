// vr_elite3_test.cpp -- the game code of QuakeC's vr_elite3_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_elite3_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_E3_Spawn = 21064;
constexpr int VR_E3_Clear = 21065;
constexpr int VR_E3_Thresholds = 21066;
constexpr int VR_E3_Watch = 21067;
constexpr int VR_E3_Begin = 21068;
constexpr int VR_E3_Over = 21069;
constexpr int VR_E3_Frame = 21070;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_elite3_test.qc:29
void VR_E3_Spawn ()
{
	QCPP_FN (VR_E3_Spawn);
	G->vr_att_dist = 200.0f;
	G->e3_ents[0] = qc::VR_ATT_Spawn (0.0f, WID_SHOTGUN, -70.0f, 0.0f).ofs ();
	G->e3_ents[1] = qc::VR_ATT_Spawn (0.0f, WID_SHOTGUN, 70.0f, qk::VR_ATTR_ELITE).ofs ();
	G->vr_att_dist = 0.0f;
	G->e3_done[1] = 0.0f;
	G->e3_done[0] = 0.0f;
	G->e3_rose[1] = 0.0f;
	G->e3_rose[0] = 0.0f;
	G->e3_took[1] = 0.0f;
	G->e3_took[0] = 0.0f;
}

// vr_elite3_test.qc:39
void VR_E3_Clear ()
{
	QCPP_FN (VR_E3_Clear);
	qc::VR_AGT_Remove (Ent (G->e3_ents[0]));
	qc::VR_AGT_Remove (Ent (G->e3_ents[1]));
	G->e3_ents[1] = G->world.ofs ();
	G->e3_ents[0] = G->world.ofs ();
}

// vr_elite3_test.qc:47
void VR_E3_Thresholds ()
{
	QCPP_FN (VR_E3_Thresholds);
	int n = G->e3_ents[0];
	int e = G->e3_ents[1];
	float steady = qbi::cvar_hget (G->cvarh_vr_elite_steady);
	float getup = qbi::cvar_hget (G->cvarh_vr_elite_getup);
	float recover = qbi::cvar_hget (G->cvarh_vr_elite_recover);
	float t0 = qc::VR_Attrs (Ent (e));
	F (OFS_RETURN) = qc::VR_Attrs (Ent (n));
	bi::sprintf (QS ("elite3: the elite is one (%g), the other not (%g)"), t0, F (OFS_RETURN));
	t0 = F (OFS_RETURN);
	float t90 = qc::VR_Attrs (Ent (e));
	float t1 = (float)((int)t90 & (int)qk::VR_ATTR_ELITE);
	float t2 = (t1 != 0.0f) && !qc::VR_Attrs (Ent (n));
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	t0 = qc::VR_KD_Scale (Ent (e));
	F (OFS_RETURN) = qc::VR_KD_Scale (Ent (n));
	bi::sprintf (QS ("elite3: knockdown chances x%.3f (1 / vr_elite_steady %g)"),
	             t0 / qbi::max_ (0.00100000005f, F (OFS_RETURN)),
	             steady);
	t0 = F (OFS_RETURN);
	t1 = qc::VR_KD_Scale (Ent (e)) * steady;
	float t92 = qc::VR_ATT_Near (t1, qc::VR_KD_Scale (Ent (n)));
	qc::VR_AGT_Check (Str (QI (t0)), t92);
	F (OFS_RETURN) = qc::VR_KD_DownScale (Ent (e));
	t0 = F (OFS_RETURN);
	bi::sprintf (QS ("elite3: time down x%.3f (1 / vr_elite_getup %g)"), t0 / qc::VR_KD_DownScale (Ent (n)), getup);
	t0 = F (OFS_RETURN);
	t1 = qc::VR_KD_DownScale (Ent (e)) * getup;
	float t93 = qc::VR_KD_DownScale (Ent (n));
	F (OFS_RETURN) = qc::VR_ATT_Near (t1, t93);
	qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
	int body = bi::spawn ().ofs ();
	Ent (body).set (&qfields::classname, QS ("elite3_body"));
	bi::setorigin (Ent (body), E (n)->origin + glm::vec3 (0.0f, 0.0f, 40.0f));
	qc::VR_KdTrig_Class (Ent (n), 80.0f);
	float tier = qbi::cvar_hget (G->cvarh_vr_ragknock_stagger) * 1.14999998f;
	float speed = ((tier * G->vr_kdt_tweight) * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_speed))) / 80.0f;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_agt_player)->angles.y);
	Ent (e).set (&qfields::vr_kdt_bump, 0.0f);
	Ent (n).set (&qfields::vr_kdt_bump, 0.0f);
	qc::VR_KdTrig_BodyHit (Ent (n), Ent (body), 80.0f, G->v_forward * speed);
	bi::setorigin (Ent (body), E (e)->origin + glm::vec3 (0.0f, 0.0f, 40.0f));
	qc::VR_KdTrig_BodyHit (Ent (e), Ent (body), 80.0f, G->v_forward * speed);
	bi::remove (Ent (body));
	bi::sprintf (QS ("elite3: a thrown body at strike %.2f (%.0f u/s): the ordinary one staggers (%g), the elite stands (%g)"),
	             tier,
	             speed,
	             E (n)->vr_kdt_bump,
	             E (e)->vr_kdt_bump);
	t0 = E (n)->vr_kdt_bump >= 1.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (e)->vr_kdt_bump == 0.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	G->vr_parry_noragdoll = 1.0f;
	qc::VR_Parry_InterruptFor (Ent (e), G->vr_agt_player, 1.0f);
	float elite = G->vr_parry_last_stagger;
	G->vr_parry_noragdoll = 0.0f;
	bi::sprintf (QS ("elite3: a parry's 1 s stagger on the elite %.3f s (1 / vr_elite_recover %g)"), elite, recover);
	t0 = F (OFS_RETURN);
	qc::VR_AGT_Check (Str (QI (t0)), qc::VR_ATT_Near (elite * recover, 1.0f));
}

// vr_elite3_test.qc:85
void VR_E3_Watch (float i)
{
	QCPP_FN (VR_E3_Watch);
	int g_ = game::at (G->e3_ents, i);
	if (game::at (G->e3_done, i) || (g_ == G->world.ofs ()))
	{
		return;
	}
	if (((G->e3_case == 2.0f) && E (g_)->vr_kd_rise) && !game::at (G->e3_rose, i))
	{
		game::ref (G->e3_rose, i) = G->time - G->e3_t0;
	}
	if (E (g_)->health <= 0.0f)
	{
		game::ref (G->e3_done, i) = 2.0f;
	}
	else if (!QI (E (g_)->vr_knockdown))
	{
		// (back on its feet: VR_Knockdown_Afoot)
		game::ref (G->e3_done, i) = 1.0f;
	}
	else
	{
		if (G->e3_case == 1.0f && !E (g_)->vr_kd_stagger)
		{
			// (its stagger over, still down: it fell instead)
			game::ref (G->e3_done, i) = 2.0f;
		}
	}
	game::ref (G->e3_took, i) = G->time - G->e3_t0;
}

// vr_elite3_test.qc:111
void VR_E3_Begin ()
{
	QCPP_FN (VR_E3_Begin);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_agt_player)->angles.y);
	G->e3_t0 = G->time;
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		int g_ = game::at (G->e3_ents, i);
		if (G->e3_case == 1.0f)
		{
			// Compare stagger recovery on both subjects below the threshold for a full fall.
			Ent (g_).set (&qfields::velocity, (G->v_forward * 160.0f) + glm::vec3 (0.0f, 0.0f, 32.0f));
			float t0 = !qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward, 1.0f, 1.0f);
			if (!QI (t0))
			{
				t1 = !E (g_)->vr_kd_stagger;
			}
			if (t0 || t1)
			{
				game::ref (G->e3_done, i) = 2.0f;
			}
		}
		else
		{
			if (!QI (qc::VR_Knockdown_Start (Ent (g_))))
			{
				game::ref (G->e3_done, i) = 2.0f;
			}
		}
		i = i + 1.0f;
	}
}

// vr_elite3_test.qc:134
void VR_E3_Over ()
{
	QCPP_FN (VR_E3_Over);
	float t0, t1, t2;
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		if (game::at (G->e3_n, i) > 0.0f)
		{
			t0 = game::at (G->e3_sum, i);
			t0 = t0 / game::at (G->e3_n, i);
			game::ref (G->e3_sum, i) = t0;
			t0 = game::at (G->e3_risesum, i);
			t0 = t0 / game::at (G->e3_n, i);
			game::ref (G->e3_risesum, i) = t0;
		}
		i = i + 1.0f;
	}
	float want = 1.0f / qbi::cvar_hget (G->cvarh_vr_elite_recover);
	if (G->e3_case == 1.0f)
	{
		bi::sprintf (QS ("elite3: stagger to back on its feet: ordinary %.2f s, elite %.2f s (x%.2f; 1 / vr_elite_recover %.2f), %g and %g of %g recovered"),
		             G->e3_sum[0],
		             G->e3_sum[1],
		             G->e3_sum[0] > 0.0f ? G->e3_sum[1] / G->e3_sum[0] : 0.0f,
		             want,
		             G->e3_n[0],
		             G->e3_n[1],
		             qk::E3_TRIALS);
		t1 = F (OFS_RETURN);
		t0 = (G->e3_n[0] == qk::E3_TRIALS) && float (G->e3_n[1] == qk::E3_TRIALS);
		if (QI (t0))
		{
			t2 = G->e3_sum[1] < (G->e3_sum[0] * qk::E3_STAGGER_MOST);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		return;
	}
	want = 1.0f / qbi::cvar_hget (G->cvarh_vr_elite_getup);
	float rise0 = G->e3_sum[0] - G->e3_risesum[0];
	float rise1 = G->e3_sum[1] - G->e3_risesum[1];
	bi::sprintf (QS ("elite3: knocked down, its get-up due: ordinary %.2f s, elite %.2f s (x%.2f; 1 / vr_elite_getup %.2f)"),
	             G->e3_risesum[0],
	             G->e3_risesum[1],
	             G->e3_risesum[0] > 0.0f ? G->e3_risesum[1] / G->e3_risesum[0] : 0.0f,
	             want);
	t1 = F (OFS_RETURN);
	t2 = G->e3_n[1] == qk::E3_TRIALS;
	t0 = (G->e3_n[0] == qk::E3_TRIALS) && t2;
	if (QI (t0))
	{
		t2 = qbi::fabs (G->e3_risesum[1] - (G->e3_risesum[0] * want)) < 0.119999997f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	bi::sprintf (QS ("elite3: its get-up to standing: ordinary %.2f s, elite %.2f s (x%.2f); down to standing %.2f s against %.2f s"),
	             rise0,
	             rise1,
	             rise0 > 0.0f ? rise1 / rise0 : 0.0f,
	             G->e3_sum[1],
	             G->e3_sum[0]);
	t0 = rise1 > 0.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = rise1 < (rise0 * 0.920000017f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2 && (G->e3_sum[1] < G->e3_sum[0])));
}

// vr_elite3_test.qc:163
void VR_E3_Frame ()
{
	QCPP_FN (VR_E3_Frame);
	float t0;
	if ((G->e3_frames == 0.0f) && (G->e3_case == 0.0f))
	{
		qc::VR_AGT_Print (QS ("elite3: an ordinary and an elite armed grunt: thresholds, staggers, get-ups"));
		G->e3_keep_min = qbi::cvar_hget (G->cvarh_vr_knockdown_time_min);
		G->e3_keep_max = qbi::cvar_hget (G->cvarh_vr_knockdown_time_max);
		G->e3_trial = 0.0f;
		G->e3_n[1] = 0.0f;
		G->e3_n[0] = 0.0f;
		G->e3_risesum[1] = 0.0f;
		G->e3_risesum[0] = 0.0f;
		G->e3_sum[1] = 0.0f;
		G->e3_sum[0] = 0.0f;
	}
	G->e3_frames = G->e3_frames + 1.0f;
	if (G->e3_frames == 1.0f)
	{
		qc::VR_E3_Spawn ();
		return;
	}
	if (G->e3_case == 0.0f)
	{
		if (G->e3_frames == 3.0f)
		{
			qc::VR_E3_Thresholds ();
			qc::VR_E3_Clear ();
			G->e3_case = 1.0f;
			G->e3_frames = 0.0f;
		}
		return;
	}
	if (G->e3_frames == 3.0f)
	{
		if (G->e3_case == 2.0f)
		{
			bi::cvar_set (QS ("vr_knockdown_time_min"), Str (QI (bi::ftos (qk::E3_DOWN).bits ())));
			bi::cvar_set (QS ("vr_knockdown_time_max"), Str (QI (bi::ftos (qk::E3_DOWN).bits ())));
		}
		qc::VR_E3_Begin ();
		return;
	}
	if (G->e3_frames < 3.0f)
	{
		return;
	}
	qc::VR_E3_Watch (0.0f);
	qc::VR_E3_Watch (1.0f);
	float timedOut = (G->time - G->e3_t0) > qk::E3_GIVEUP;
	if ((!(G->e3_done[0] && G->e3_done[1])) && (!timedOut))
	{
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		int ternary = i != 0.0f ? QS ("elite").id () : QS ("ordinary").id ();
		int ternary_77502 = game::at (G->e3_done, i) == 1.0f
		                        ? QS ("up").id ()
		                        : (game::at (G->e3_done, i) == 2.0f ? QS ("fell").id () : QS ("still going").id ());
		t0 = game::at (G->e3_took, i);
		float t2 = game::at (G->e3_rose, i);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("elite3: case %g trial %g: the %s one %s after %.2f s (get-up due %.2f)%s"),
		                 G->e3_case,
		                 G->e3_trial,
		                 ternary,
		                 ternary_77502,
		                 t0,
		                 t2,
		                 timedOut != 0.0f ? QS (" (timed out)").id () : QS ("").id ())
		        .bits ())));
		i = i + 1.0f;
	}
	if (timedOut != 0.0f)
	{
		F (OFS_PARM0) = bi::sprintf (QS ("elite3: case %g trial %g timed out"), G->e3_case, G->e3_trial).bits ();
		F (OFS_PARM1) = 0.0f;
		QCPP_CALL (724910, 2, game::entry<qc::VR_AGT_Check>);
	}
	i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		if (game::at (G->e3_done, i) == 1.0f)
		{
			t0 = game::at (G->e3_sum, i);
			t0 = t0 + game::at (G->e3_took, i);
			game::ref (G->e3_sum, i) = t0;
			t0 = game::at (G->e3_risesum, i);
			t0 = t0 + game::at (G->e3_rose, i);
			game::ref (G->e3_risesum, i) = t0;
			t0 = game::at (G->e3_n, i) + 1.0f;
			game::ref (G->e3_n, i) = t0;
		}
		i = i + 1.0f;
	}
	qc::VR_E3_Clear ();
	G->e3_frames = 0.0f;
	G->e3_trial = G->e3_trial + 1.0f;
	if (G->e3_trial < qk::E3_TRIALS)
	{
		return;
	}
	qc::VR_E3_Over ();
	G->e3_trial = 0.0f;
	G->e3_n[1] = 0.0f;
	G->e3_n[0] = 0.0f;
	G->e3_risesum[1] = 0.0f;
	G->e3_risesum[0] = 0.0f;
	G->e3_sum[1] = 0.0f;
	G->e3_sum[0] = 0.0f;
	if (G->e3_case == 1.0f)
	{
		G->e3_case = 2.0f;
		return;
	}
	bi::cvar_set (QS ("vr_knockdown_time_min"), Str (QI (bi::ftos (G->e3_keep_min).bits ())));
	bi::cvar_set (QS ("vr_knockdown_time_max"), Str (QI (bi::ftos (G->e3_keep_max).bits ())));
	G->e3_case = 0.0f;
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
