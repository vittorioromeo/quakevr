// vr_rigseq_test.cpp -- the game code of QuakeC's vr_rigseq_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_rigseq_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int vr_rigseq_on = 3993;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RST_HoldThink = 21589;
constexpr int VR_RST_KeysFrame = 21590;
constexpr int VR_AG_SeqEvent = 19991;
constexpr int vr_ag_taunt_wait = 19992;
constexpr int VR_RST_Event = 21585;
constexpr int VR_RST_TauntEvent = 21587;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_rigseq_test.qc:20
void VR_RST_Event (Str seq, Str ev, float frame)
{
	QCPP_ENTERF (21585);
	float dt = G->time - G->vr_rst_t0;
	qc::VR_AGT_Print (Str (
	    QI (bi::sprintf (QS ("rigseq: %s: event %s at frame %g, %.3f s after the start"), seq, ev, frame, dt).bits ())));
	if (QCPP_SEQ (ev, QS ("end")))
	{
		G->vr_rst_end = dt;
		QCPP_LEAVE ();
		return;
	}
	if (QCPP_SEQ (ev, QS ("stopped")))
	{
		G->vr_rst_stopped = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	G->vr_rst_events = G->vr_rst_events + 1.0f;
	if (dt >= ((frame / 10.0f) - 0.00100000005f) && dt <= ((frame / 10.0f) + 0.0209999997f))
	{
		G->vr_rst_timely = G->vr_rst_timely + 1.0f;
	}
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:42
void VR_RST_Frame ()
{
	QCPP_ENTERF (21586);
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_rst_freeze = qbi::cvar_hget (G->cvarh_vr_agrunt_freeze);
		bi::cvar_set (QS ("vr_agrunt_freeze"), QS ("1"));
		G->vr_rst_frames = 0.0f;
		G->vr_rst_len = 0.0f;
		G->vr_rst_stopped = 0.0f;
		G->vr_rst_timely = 0.0f;
		G->vr_rst_events = 0.0f;
		G->vr_rst_end = 0.0f;
		G->vr_rst_lastframe = -1.0f;
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 160.0f);
		bi::localcmd (QS ("vr_rig2anim_check fixture seq\n"));
		G->vr_agt_until = G->time + 0.5f;
		G->vr_agt_step = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			QCPP_LEAVE ();
			return;
		}
		QSETI (g_, fld::vr_rigseq_on, 766494, game::Fn (fnum::VR_RST_Event));
		qc::VR_RigSeq_Play (Ent (g_), QS ("rstest"));
		G->vr_rst_t0 = G->time;
		G->vr_agt_until = G->time + 3.0f;
		G->vr_agt_step = 2.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (!G->vr_rst_len && E (g_)->vr_rigseq_len != 0.0f)
		{
			G->vr_rst_len = E (g_)->vr_rigseq_len;
		}
		if (E (g_)->vr_rigseq_frame > G->vr_rst_lastframe)
		{
			G->vr_rst_frames = G->vr_rst_frames + 1.0f;
			G->vr_rst_lastframe = E (g_)->vr_rigseq_frame;
		}
		if (((G->vr_rst_end > 0.0f) || G->vr_rst_stopped) || (G->vr_rst_len < 0.0f) || (G->time > G->vr_agt_until))
		{
			G->vr_agt_step = 3.0f;
		}
		QCPP_LEAVE ();
		return;
	}
	bi::sprintf (QS ("rigseq: its length %g s (1)"), G->vr_rst_len);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), qbi::fabs (G->vr_rst_len - 1.0f) < 0.00100000005f);
	bi::sprintf (QS ("rigseq: %g events, %g at their frames' times (2, 2)"), G->vr_rst_events, G->vr_rst_timely);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_rst_events == 2.0f) && (G->vr_rst_timely == 2.0f)));
	bi::sprintf (QS ("rigseq: its end at %.3f s (1)"), G->vr_rst_end);
	float t0 = (G->vr_rst_end >= 0.999000013f) && (G->vr_rst_end <= 1.02100003f);
	float t2 = !G->vr_rst_stopped;
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && t2));
	bi::sprintf (QS ("rigseq: its frame climbed through %g values, -1 after its end (%g)"),
	             G->vr_rst_frames,
	             E (g_)->vr_rigseq_frame);
	t0 = G->vr_rst_frames >= 8.0f;
	float t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (g_)->vr_rigseq_frame == -1.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	qc::VR_Test_VerdictPart (QS ("rigseq:"));
	bi::localcmd (QS ("vr_rig2anim_check fixture off\n"));
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	bi::cvar_set (QS ("vr_agrunt_freeze"), Str (QI (bi::ftos (G->vr_rst_freeze).bits ())));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:110
void VR_RST_TauntEvent (Ent self, Str seq, Str ev, float frame)
{
	QCPP_ENTERF (21587);
	float dt = G->time - E (self)->vr_rigseq_t0;
	qc::VR_AGT_Print (
	    Str (QI (bi::sprintf (QS ("taunt: event %s at frame %g, %.3f s after its start"), ev, frame, dt).bits ())));
	if (QCPP_SEQ (ev, QS ("shout")) && (!G->vr_rst_shout))
	{
		G->vr_rst_shout = dt;
	}
	if (QCPP_SEQ (ev, QS ("end")))
	{
		G->vr_rst_tend = dt;
	}
	qc::VR_AG_SeqEvent (self, seq, ev, frame);
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:124
void VR_RST_TauntFrame ()
{
	QCPP_ENTERF (21588);
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_rst_taunt = qbi::cvar_hget (G->cvarh_vr_agrunt_taunt);
		bi::cvar_set (QS ("vr_agrunt_taunt"), QS ("1"));
		G->vr_rst_tend = 0.0f;
		G->vr_rst_shout = 0.0f;
		G->vr_rst_len = 0.0f;
		G->vr_rst_waiting = 0.0f;
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 200.0f);
		G->vr_agt_until = G->time + 0.300000012f;
		G->vr_agt_step = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			QCPP_LEAVE ();
			return;
		}
		// (it sees you: its th_run, the taunt first)
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_rst_t0 = G->time;
		G->vr_agt_until = G->time + 5.0f;
		G->vr_agt_step = 2.0f;
		qc::VR_AGT_Print (QS ("taunt: it sees you"));
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (E (g_)->vr_rigseq_on == game::Fn (fnum::VR_AG_SeqEvent))
		{
			// (its events seen: its taunt started by its th_run)
			QSETI (g_, fld::vr_rigseq_on, 766648, game::Fn (fnum::VR_RST_TauntEvent));
		}
		if (!G->vr_rst_len && E (g_)->vr_rigseq_len != 0.0f)
		{
			G->vr_rst_len = E (g_)->vr_rigseq_len;
			qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("taunt: its sequence %g s long"), G->vr_rst_len).bits ())));
		}
		if (E (g_)->think == game::Fn (fnum::vr_ag_taunt_wait))
		{
			G->vr_rst_waiting = G->vr_rst_waiting + 1.0f;
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_rst_waiting > 0.0f) || (G->time > G->vr_agt_until))
		{
			G->vr_rst_end = G->time - G->vr_rst_t0;
			G->vr_agt_step = 3.0f;
		}
		QCPP_LEAVE ();
		return;
	}
	bi::sprintf (QS ("taunt: its taunt %g s long (1.6)"), G->vr_rst_len);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), qbi::fabs (G->vr_rst_len - 1.60000002f) < 0.00100000005f);
	bi::sprintf (QS ("taunt: it stood %g frames in it, then went on after %.2f s"), G->vr_rst_waiting, G->vr_rst_end);
	float t0 = (G->vr_rst_waiting > 50.0f) && (G->vr_rst_end >= 1.5f);
	float t2 = G->vr_rst_end <= 2.0999999f;
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && t2));
	bi::sprintf (QS ("taunt: taunted once (%g), hunting you now (%s)"),
	             E (g_)->vr_ag_taunted,
	             E (E (g_)->enemy)->classname.bits ());
	t0 = E (g_)->vr_ag_taunted == 1.0f;
	float t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (g_)->enemy == G->vr_agt_player;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	bi::sprintf (QS ("taunt: its shout at %.3f s (frame 6: 0.6), its end at %.3f s (1.6)"), G->vr_rst_shout, G->vr_rst_tend);
	t0 = (G->vr_rst_shout >= 0.598999977f) && (G->vr_rst_shout <= 0.620999992f) && (G->vr_rst_tend >= 1.59899998f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (G->vr_rst_tend <= 1.62100005f)));
	qc::VR_Test_VerdictPart (QS ("taunt:"));
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	bi::cvar_set (QS ("vr_agrunt_taunt"), Str (QI (bi::ftos (G->vr_rst_taunt).bits ())));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:194
void VR_RST_HoldThink (Ent self)
{
	QCPP_FN (VR_RST_HoldThink);
	self.set (&qfields::frame, G->vr_rst_hold);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// vr_rigseq_test.qc:200
void VR_RST_KeysFrame ()
{
	QCPP_FN (VR_RST_KeysFrame);
	int ternary, ternary_77503;
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 160.0f);
		g_ = G->vr_agt_grunt.ofs ();
		Ent (g_).set (&qfields::enemy, G->world);
		Ent (g_).set (&qfields::think, game::Fn (fnum::VR_RST_HoldThink));
		Ent (g_).set (&qfields::nextthink, G->time + 0.0500000007f);
		G->vr_rst_keysframe = 3.0f;
		G->vr_rst_hold = 29.0f + G->vr_rst_keysframe;
		Ent (g_).set (&qfields::frame, G->vr_rst_hold);
		bi::localcmd (QS ("vr_rig2anim_check fixture keys\nvr_rigseq 0\n"));
		// (its frame's lerp over, the upper body's hold settled)
		G->vr_agt_until = G->time + 0.600000024f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (G->vr_rst_keysframe == 3.0f)
		{
			ternary = QS ("screenshot\nvr_rig2anim_check keep\nvr_rigseq 1\n").id ();
		}
		else
		{
			ternary = QS ("vr_rig2anim_check keep\nvr_rigseq 1\n").id ();
		}
		bi::localcmd (Str (ternary));
		G->vr_agt_until = G->time + 0.300000012f;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		bi::localcmd (bi::sprintf (QS ("vr_rig2anim_check load %g\n"), G->vr_rst_keysframe));
		if (G->vr_rst_keysframe == 3.0f)
		{
			// (the eyeshots: its frame 3 unkeyed, then keyed)
			bi::localcmd (QS ("screenshot\n"));
			G->vr_rst_keysframe = 7.0f;
			G->vr_rst_hold = 29.0f + G->vr_rst_keysframe;
			bi::localcmd (QS ("vr_rigseq 0\n"));
			G->vr_agt_until = G->time + 0.600000024f;
			G->vr_agt_step = 1.0f;
			return;
		}
		G->vr_agt_until = G->time + 0.100000001f;
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		bi::cvar_set (QS ("vr_rig2anim_check_failed"), QS ("-1"));
		bi::localcmd (QS ("vr_rig2anim_check end\n"));
		// (a give-up only: the engine sets it at its next command buffer)
		G->vr_agt_until = G->time + 2.0f;
		G->vr_agt_step = 4.0f;
		return;
	}
	float pa = qbi::cvar_hget (G->cvarh_vr_rig2anim_check_passed);
	float fa = qbi::cvar_hget (G->cvarh_vr_rig2anim_check_failed);
	if ((fa < 0.0f) && (G->time < G->vr_agt_until))
	{
		return;
	}
	if (fa < 0.0f)
	{
		ternary_77503 = QS ("rig2anim: timed out waiting for the check's totals").id ();
	}
	else
	{
		ternary_77503 = bi::sprintf (QS ("rig2anim: the check %g passed, %g failed"), pa, fa).id ();
	}
	qc::VR_AGT_Check (Str (ternary_77503), float ((fa == 0.0f) && (pa > 0.0f)));
	bi::localcmd (QS ("vr_rig2anim_check fixture off\n"));
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
