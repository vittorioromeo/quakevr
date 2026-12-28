// vr_armedgrunt_second_test.cpp -- the game code of QuakeC's vr_armedgrunt_second_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_second_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGSN_Dist = 21182;
constexpr int VR_AGSN_Combat = 21183;
constexpr int VR_AGSN_Frame = 21184;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_second_test.qc:20
float VR_AGSN_Dist (float c)
{
	const FnFrame frame (fnum::VR_AGSN_Dist);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float c) VR_AGSN_Dist = { return c == 0 ? 120 : c == 1 ? 300 : c == 2 ? 110 : c == 3 ? 52 : 140; };
	if (c == 0.0f)
	{
		ternary = 120.0f;
		return ternary;
	}
	if (c == 1.0f)
	{
		ternary_77501 = 300.0f;
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = 110.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = 52.0f;
			}
			else
			{
				ternary_77503 = 140.0f;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_second_test.qc:21
float VR_AGSN_Combat (float c)
{
	const FnFrame frame (fnum::VR_AGSN_Combat);
	// float(float c) VR_AGSN_Combat = { return c == 2 || c == 3; };
	return (c == 2.0f) || (c == 3.0f);
}

// vr_armedgrunt_second_test.qc:24
void VR_AGSN_Frame ()
{
	QCPP_FN (VR_AGSN_Frame);
	float t2 = F (77521); // (read before written on a path: the VM's slot)
	float t0;
	int t1;
	int p = G->vr_agt_player.ofs ();
	float c = G->vr_agsn_case;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	if (G->vr_agt_step == 0.0f)
	{
		if (c >= 5.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_dual_pickup"), Str (QI (bi::ftos (G->vr_agsn_keep_pickup).bits ())));
			// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)192.0f));
			qc::VR_Test_VerdictPart (QS ("test 211 over:"));
			G->vr_agsn_case = 0.0f;
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		if (c == 0.0f)
		{
			G->vr_agsn_keep_pickup = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_pickup);
			bi::cvar_set (QS ("vr_agrunt_dual_pickup"), QS ("1"));
		}
		qc::VR_AGT_ClearWeapons ();
		if (qc::VR_AGSN_Combat (c) != 0.0f)
		{
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		}
		else
		{
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		}
		G->vr_agsn_g = qc::VR_AGT_Spawn (WID_SHOTGUN, 260.0f);
		int src = qc::VR_AGT_Spawn (WID_NAILGUN, 220.0f).ofs ();
		glm::vec3 at = E (src)->origin;
		qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_AGT_Remove (Ent (src));
		G->vr_agsn_w = qc::VR_AGT_LyingNear (at);
		bi::makevectors (E (G->vr_agsn_g)->angles);
		glm::vec3 v0 = E (G->vr_agsn_g)->origin;
		float t90 = qc::VR_AGSN_Dist (c);
		glm::vec3 spot = v0 + (G->v_right * t90);
		bi::traceline (spot, spot - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, G->vr_agsn_w);
		bi::setorigin (G->vr_agsn_w, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f));
		G->vr_agsn_w.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_agsn_home = E (G->vr_agsn_g)->origin;
		G->vr_agsn_t0 = 0.0f;
		G->vr_agsn_t1 = 0.0f;
		G->vr_agsn_gave = 0.0f;
		if (qc::VR_AGSN_Combat (c) != 0.0f)
		{
			// (at once: before it can look for a weapon as an idle one)
			qc::VR_AGT_Hunt (G->vr_agsn_g);
		}
		// (a take's safety net; the others' window)
		G->vr_agt_until = G->time + 8.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	int g_ = G->vr_agsn_g.ofs ();
	if (G->vr_agt_step == 2.0f)
	{
		if (E (g_)->vr_ag_seek.bits () && !G->vr_agsn_t0)
		{
			G->vr_agsn_t0 = G->time;
			if (c == 4.0f)
			{
				G->vr_agsn_gave = 1.0f;
				G->vr_agsn_w.set (&qfields::weaponinst, G->world);
				// (a freed entity keeps its classname: what a pick-up by another does)
				G->vr_agsn_w.set (&qfields::classname, QS ("taken"));
				// (taken away by someone else)
				bi::remove (G->vr_agsn_w);
			}
		}
		if (c == 4.0f)
		{
			if (G->vr_agsn_gave && QCPP_ENOT (E (g_)->vr_ag_seek) && (G->time > (G->vr_agsn_t0 + 0.200000003f)))
			{
				// (nothing else to go for: watched a while)
				G->vr_agt_until = G->time + 3.0f;
				G->vr_agt_step = 3.0f;
				return;
			}
			if (G->time >= G->vr_agt_until)
			{
				qc::VR_AGT_Check (QS ("second 4: never set out"), 0.0f);
				G->vr_agsn_case = c + 1.0f;
				G->vr_agt_step = 0.0f;
			}
			return;
		}
		t1 = QI (c == 2.0f);
		if ((c == 1.0f) || QF (t1))
		{
			if (c == 2.0f)
			{
				// (a hunter walks about and would pass the weapon: held where it stands, fire only)
				bi::setorigin (Ent (g_), G->vr_agsn_home);
				Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			// (5 s: ten looks of its 0.5 s)
			if (G->time >= (G->vr_agt_until - 3.0f))
			{
				int ternary = c == 1.0f ? QS ("idle, far").id () : QS ("in a fight, past the combat range").id ();
				F (OFS_RETURN) = qc::VR_AGSN_Dist (c);
				bi::sprintf (QS ("second %g: %s weapon %.0f away left: set out %s, pickups %g, left hand %s"),
				             c,
				             ternary,
				             QI (F (OFS_RETURN)),
				             G->vr_agsn_t0 != 0.0f ? QS ("yes").id () : QS ("no").id (),
				             E (g_)->vr_ag_pickups,
				             E (g_)->vr_ag_prop2 ? QS ("full").id () : QS ("empty").id ());
				t0 = !G->vr_agsn_t0;
				t1 = QI (F (OFS_RETURN));
				if (QI (t0))
				{
					t2 = E (g_)->vr_ag_pickups == 0.0f;
				}
				t0 = t0 && t2;
				if (QI (t0))
				{
					t2 = QCPP_ENOT (E (g_)->vr_ag_prop2);
				}
				qc::VR_AGT_Check (Str (t1), float (t0 && t2));
				qc::VR_AGT_Remove (Ent (g_));
				G->vr_agsn_case = c + 1.0f;
				G->vr_agt_step = 0.0f;
			}
			return;
		}
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_took_at <= 0.0f);
		}
		if (t0 && QF (t1))
		{
			G->vr_agsn_t1 = G->time;
			float trip = G->vr_agsn_t1 - G->vr_agsn_t0;
			int ternary_77513 = c == 0.0f ? QS ("idle").id () : QS ("in a fight").id ();
			F (OFS_RETURN) = qc::VR_AGSN_Dist (c);
			bi::sprintf (QS ("second %g: %s, %.0f away: took it up, the trip (downtime, not firing) %.2f s, left hand %s"),
			             c,
			             ternary_77513,
			             F (OFS_RETURN),
			             trip,
			             E (E (g_)->vr_ag_prop2)->netname.bits ());
			t0 = E (g_)->vr_ag_pickups == 1.0f;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t2 = c == 0.0f ||
				     trip < ((qbi::cvar_hget (G->cvarh_vr_agrunt_second_combat_time) + qk::VR_AG_SECOND_TAKE) + 0.5f);
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2));
			qc::VR_AGT_Remove (Ent (g_));
			G->vr_agsn_case = c + 1.0f;
			G->vr_agt_step = 0.0f;
			return;
		}
		if (G->time >= G->vr_agt_until)
		{
			float t91 = qc::VR_AGSN_Dist (c);
			F (OFS_PARM0) = bi::sprintf (QS ("second %g: %.0f away: not taken in time"), c, t91).bits ();
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (737178, 2, game::entry<qc::VR_AGT_Check>);
			qc::VR_AGT_Remove (Ent (g_));
			G->vr_agsn_case = c + 1.0f;
			G->vr_agt_step = 0.0f;
		}
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		bi::sprintf (QS ("second 4: weapon taken away on the way: gave up (pickups %g, left hand %s, seek %s)"),
		             E (g_)->vr_ag_pickups,
		             E (g_)->vr_ag_prop2 ? QS ("full").id () : QS ("empty").id (),
		             E (g_)->vr_ag_seek ? QS ("still set").id () : QS ("cleared").id ());
		t0 = E (g_)->vr_ag_pickups == 0.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_prop2);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_seek);
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		qc::VR_AGT_Remove (Ent (g_));
		G->vr_agsn_case = c + 1.0f;
		G->vr_agt_step = 0.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
