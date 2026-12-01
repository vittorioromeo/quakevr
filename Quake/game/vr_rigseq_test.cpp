// vr_rigseq_test.cpp -- the game code of QuakeC's vr_rigseq_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_rigseq_test.h"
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
constexpr int vr_rigseq_on = 3993;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RST_HoldThink = 21589;
constexpr int VR_RST_KeysFrame = 21590;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm end {71508}; // "end"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n1_2 {54936}; // "-1"
constexpr game::StrImm rig2anim_the_check_g_passed_g {75181}; // "rig2anim: the check %g passed, %g failed"
constexpr game::StrImm rig2anim_timed_out_waiting_for_the {75180}; // "rig2anim: timed out waiting for the check's totals"
constexpr game::StrImm rigseq {75160}; // "rigseq:"
constexpr game::StrImm rigseq_g_events_g_at_their {75156}; // "rigseq: %g events, %g at their frames' times (2, 2)"
constexpr game::StrImm rigseq_its_end_at_3f_s {75157}; // "rigseq: its end at %.3f s (1)"
constexpr game::StrImm rigseq_its_frame_climbed_through_g {75159}; // "rigseq: its frame climbed through %g values, -1 after its..."
constexpr game::StrImm rigseq_its_length_g_s_1 {75155}; // "rigseq: its length %g s (1)"
constexpr game::StrImm rigseq_s_event_s_at_frame {75151}; // "rigseq: %s: event %s at frame %g, %.3f s after the start"
constexpr game::StrImm rstest {75154}; // "rstest"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm screenshot_nl_vr_rig2anim_check_keep {75175}; // "screenshot\nvr_rig2anim_check keep\nvr_rigseq 1\n"
constexpr game::StrImm shout {71507}; // "shout"
constexpr game::StrImm stopped {57694}; // "stopped"
constexpr game::StrImm taunt {75173}; // "taunt:"
constexpr game::StrImm taunt_event_s_at_frame_g {75162}; // "taunt: event %s at frame %g, %.3f s after its start"
constexpr game::StrImm taunt_it_sees_you {75163}; // "taunt: it sees you"
constexpr game::StrImm taunt_it_stood_g_frames_in {75166}; // "taunt: it stood %g frames in it, then went on after %.2f s"
constexpr game::StrImm taunt_its_sequence_g_s_long {75164}; // "taunt: its sequence %g s long"
constexpr game::StrImm taunt_its_shout_at_3f_s {75168}; // "taunt: its shout at %.3f s (frame 6: 0.6), its end at %.3..."
constexpr game::StrImm taunt_its_taunt_g_s_long {75165}; // "taunt: its taunt %g s long (1.6)"
constexpr game::StrImm taunt_taunted_once_g_hunting_you {75167}; // "taunt: taunted once (%g), hunting you now (%s)"
constexpr game::StrImm vr_agrunt_freeze {51281}; // "vr_agrunt_freeze"
constexpr game::StrImm vr_agrunt_taunt {51440}; // "vr_agrunt_taunt"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_rig2anim_check_end_nl {75179}; // "vr_rig2anim_check end\n"
constexpr game::StrImm vr_rig2anim_check_failed {53049}; // "vr_rig2anim_check_failed"
constexpr game::StrImm vr_rig2anim_check_fixture_keys_nl {75174}; // "vr_rig2anim_check fixture keys\nvr_rigseq 0\n"
constexpr game::StrImm vr_rig2anim_check_fixture_off_nl {75161}; // "vr_rig2anim_check fixture off\n"
constexpr game::StrImm vr_rig2anim_check_fixture_seq_nl {75153}; // "vr_rig2anim_check fixture seq\n"
constexpr game::StrImm vr_rig2anim_check_keep_nl_vr {75176}; // "vr_rig2anim_check keep\nvr_rigseq 1\n"
constexpr game::StrImm vr_rig2anim_check_load_g_nl {75177}; // "vr_rig2anim_check load %g\n"
constexpr game::StrImm vr_rigseq_0_nl {75178}; // "vr_rigseq 0\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_rigseq_test.qc:20
void VR_RST_Event (Str seq, Str ev, float frame)
{
	QCPP_ENTERF (21585);
	float dt;
	// float dt = time - vr_rst_t0;
	dt = G->time - G->vr_rst_t0;
	// VR_AGT_Print(sprintf("rigseq: %s: event %s at frame %g, %.3f s after the start", seq, ev, frame, dt));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::rigseq_s_event_s_at_frame, seq, ev, frame, dt).bits ())));
	// if(ev == "end")
	if (QCPP_SEQ (ev, qstr::end))
	{
		// vr_rst_end = dt;
		G->vr_rst_end = dt;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(ev == "stopped")
	if (QCPP_SEQ (ev, qstr::stopped))
	{
		// vr_rst_stopped = 1;
		G->vr_rst_stopped = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// vr_rst_events = vr_rst_events + 1;
	G->vr_rst_events = G->vr_rst_events + 1.0f;
	// if(dt >= frame / 10 - 0.001 && dt <= frame / 10 + 0.021)
	if (dt >= ((frame / 10.0f) - 0.00100000005f) && dt <= ((frame / 10.0f) + 0.0209999997f))
	{
		// vr_rst_timely = vr_rst_timely + 1;
		G->vr_rst_timely = G->vr_rst_timely + 1.0f;
	}
	// };
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:42
void VR_RST_Frame ()
{
	QCPP_ENTERF (21586);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float t0, t2;
	int g_;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_rst_freeze = cvar_hget(cvarh_vr_agrunt_freeze);
		G->vr_rst_freeze = qbi::cvar_hget (G->cvarh_vr_agrunt_freeze);
		// cvar_set("vr_agrunt_freeze", "1");
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n1);
		// vr_rst_end = vr_rst_events = vr_rst_timely = vr_rst_stopped = vr_rst_len = vr_rst_frames = 0;
		G->vr_rst_frames = 0.0f;
		G->vr_rst_len = 0.0f;
		G->vr_rst_stopped = 0.0f;
		G->vr_rst_timely = 0.0f;
		G->vr_rst_events = 0.0f;
		G->vr_rst_end = 0.0f;
		// vr_rst_lastframe = -1;
		G->vr_rst_lastframe = -1.0f;
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 160);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 160.0f);
		// localcmd("vr_rig2anim_check fixture seq\n");
		bi::localcmd (qstr::vr_rig2anim_check_fixture_seq_nl);
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until)
		if (G->time < G->vr_agt_until)
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// g.vr_rigseq_on = VR_RST_Event;
		QSETI (g_, fld::vr_rigseq_on, 766494, G->VR_RST_Event);
		// VR_RigSeq_Play(g, "rstest");
		qc::VR_RigSeq_Play (Ent (g_), qstr::rstest);
		// vr_rst_t0 = time;
		G->vr_rst_t0 = G->time;
		// vr_agt_until = time + 3;
		G->vr_agt_until = G->time + 3.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(!vr_rst_len && g.vr_rigseq_len != 0)
		if (!G->vr_rst_len && E (g_)->vr_rigseq_len != 0.0f)
		{
			// vr_rst_len = g.vr_rigseq_len;
			G->vr_rst_len = E (g_)->vr_rigseq_len;
		}
		// if(g.vr_rigseq_frame > vr_rst_lastframe)
		if (E (g_)->vr_rigseq_frame > G->vr_rst_lastframe)
		{
			// vr_rst_frames = vr_rst_frames + 1;
			G->vr_rst_frames = G->vr_rst_frames + 1.0f;
			// vr_rst_lastframe = g.vr_rigseq_frame;
			G->vr_rst_lastframe = E (g_)->vr_rigseq_frame;
		}
		// if(vr_rst_end > 0 || vr_rst_stopped || vr_rst_len < 0 || time > vr_agt_until)
		t0 = ((G->vr_rst_end > 0.0f) || G->vr_rst_stopped) || (G->vr_rst_len < 0.0f);
		if (t0 || (G->time > G->vr_agt_until))
		{
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// VR_AGT_Check(sprintf("rigseq: its length %g s (1)", vr_rst_len), fabs(vr_rst_len - 1) < 0.001);
	bi::sprintf (qstr::rigseq_its_length_g_s_1, G->vr_rst_len);
	t0 = F (OFS_RETURN);
	t1 = qbi::fabs (G->vr_rst_len - 1.0f) < 0.00100000005f;
	qc::VR_AGT_Check (Str (QI (t0)), t1);
	// VR_AGT_Check(sprintf("rigseq: %g events, %g at their frames' times (2, 2)", vr_rst_events, vr_rst_timely),
	bi::sprintf (qstr::rigseq_g_events_g_at_their, G->vr_rst_events, G->vr_rst_timely);
	// vr_rst_events == 2 && vr_rst_timely == 2);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_rst_events == 2.0f) && (G->vr_rst_timely == 2.0f)));
	// VR_AGT_Check(sprintf("rigseq: its end at %.3f s (1)", vr_rst_end), vr_rst_end >= 0.999 && vr_rst_end <= 1.021 && !vr_rst_stopped);
	bi::sprintf (qstr::rigseq_its_end_at_3f_s, G->vr_rst_end);
	t0 = (G->vr_rst_end >= 0.999000013f) && (G->vr_rst_end <= 1.02100003f);
	t2 = !G->vr_rst_stopped;
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && t2));
	// VR_AGT_Check(sprintf("rigseq: its frame climbed through %g values, -1 after its end (%g)", vr_rst_frames, g.vr_rigseq_frame),
	bi::sprintf (qstr::rigseq_its_frame_climbed_through_g, G->vr_rst_frames, E (g_)->vr_rigseq_frame);
	// vr_rst_frames >= 8 && g.vr_rigseq_frame == -1);
	t0 = G->vr_rst_frames >= 8.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (g_)->vr_rigseq_frame == -1.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// VR_Test_VerdictPart("rigseq:");
	qc::VR_Test_VerdictPart (qstr::rigseq);
	// localcmd("vr_rig2anim_check fixture off\n");
	bi::localcmd (qstr::vr_rig2anim_check_fixture_off_nl);
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// cvar_set("vr_agrunt_freeze", ftos(vr_rst_freeze));
	bi::cvar_set (qstr::vr_agrunt_freeze, Str (QI (bi::ftos (G->vr_rst_freeze).bits ())));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:110
void VR_RST_TauntEvent (Ent self, Str seq, Str ev, float frame)
{
	QCPP_ENTERF (21587);
	float dt;
	// float dt = time - self.vr_rigseq_t0;
	dt = G->time - E (self)->vr_rigseq_t0;
	// VR_AGT_Print(sprintf("taunt: event %s at frame %g, %.3f s after its start", ev, frame, dt));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::taunt_event_s_at_frame_g, ev, frame, dt).bits ())));
	// if(ev == "shout" && !vr_rst_shout)
	if (QCPP_SEQ (ev, qstr::shout) && (!G->vr_rst_shout))
	{
		// vr_rst_shout = dt;
		G->vr_rst_shout = dt;
	}
	// if(ev == "end")
	if (QCPP_SEQ (ev, qstr::end))
	{
		// vr_rst_tend = dt;
		G->vr_rst_tend = dt;
	}
	// VR_AG_SeqEvent(seq, ev, frame);
	qc::VR_AG_SeqEvent (self, seq, ev, frame);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:124
void VR_RST_TauntFrame ()
{
	QCPP_ENTERF (21588);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float t0, t2;
	int g_;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_rst_taunt = cvar_hget(cvarh_vr_agrunt_taunt);
		G->vr_rst_taunt = qbi::cvar_hget (G->cvarh_vr_agrunt_taunt);
		// cvar_set("vr_agrunt_taunt", "1");
		bi::cvar_set (qstr::vr_agrunt_taunt, qstr::n1);
		// vr_rst_waiting = vr_rst_len = vr_rst_shout = vr_rst_tend = 0;
		G->vr_rst_tend = 0.0f;
		G->vr_rst_shout = 0.0f;
		G->vr_rst_len = 0.0f;
		G->vr_rst_waiting = 0.0f;
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 200);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 200.0f);
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until)
		if (G->time < G->vr_agt_until)
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_AGT_Hunt(g); // (it sees you: its th_run, the taunt first)
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_rst_t0 = time;
		G->vr_rst_t0 = G->time;
		// vr_agt_until = time + 5;
		G->vr_agt_until = G->time + 5.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// VR_AGT_Print("taunt: it sees you");
		qc::VR_AGT_Print (qstr::taunt_it_sees_you);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(g.vr_rigseq_on == VR_AG_SeqEvent)
		if (E (g_)->vr_rigseq_on == G->VR_AG_SeqEvent)
		{
			// g.vr_rigseq_on = VR_RST_TauntEvent; // (its events seen: its taunt started by its th_run)
			QSETI (g_, fld::vr_rigseq_on, 766648, G->VR_RST_TauntEvent);
		}
		// if(!vr_rst_len && g.vr_rigseq_len != 0)
		if (!G->vr_rst_len && E (g_)->vr_rigseq_len != 0.0f)
		{
			// vr_rst_len = g.vr_rigseq_len;
			G->vr_rst_len = E (g_)->vr_rigseq_len;
			// VR_AGT_Print(sprintf("taunt: its sequence %g s long", vr_rst_len));
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::taunt_its_sequence_g_s_long, G->vr_rst_len).bits ())));
		}
		// if(g.think == vr_ag_taunt_wait)
		if (E (g_)->think == G->vr_ag_taunt_wait)
		{
			// vr_rst_waiting = vr_rst_waiting + 1;
			G->vr_rst_waiting = G->vr_rst_waiting + 1.0f;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// else if(vr_rst_waiting > 0 || time > vr_agt_until)
		if ((G->vr_rst_waiting > 0.0f) || (G->time > G->vr_agt_until))
		{
			// vr_rst_end = time - vr_rst_t0;
			G->vr_rst_end = G->time - G->vr_rst_t0;
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// VR_AGT_Check(sprintf("taunt: its taunt %g s long (1.6)", vr_rst_len), fabs(vr_rst_len - 1.6) < 0.001);
	bi::sprintf (qstr::taunt_its_taunt_g_s_long, G->vr_rst_len);
	t0 = F (OFS_RETURN);
	t1 = qbi::fabs (G->vr_rst_len - 1.60000002f) < 0.00100000005f;
	qc::VR_AGT_Check (Str (QI (t0)), t1);
	// VR_AGT_Check(sprintf("taunt: it stood %g frames in it, then went on after %.2f s", vr_rst_waiting, vr_rst_end),
	bi::sprintf (qstr::taunt_it_stood_g_frames_in, G->vr_rst_waiting, G->vr_rst_end);
	// vr_rst_waiting > 50 && vr_rst_end >= 1.5 && vr_rst_end <= 2.1);
	t0 = (G->vr_rst_waiting > 50.0f) && (G->vr_rst_end >= 1.5f);
	t2 = G->vr_rst_end <= 2.0999999f;
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && t2));
	// VR_AGT_Check(sprintf("taunt: taunted once (%g), hunting you now (%s)", g.vr_ag_taunted, g.enemy.classname),
	bi::sprintf (qstr::taunt_taunted_once_g_hunting_you, E (g_)->vr_ag_taunted, E (E (g_)->enemy)->classname.bits ());
	// g.vr_ag_taunted == 1 && g.enemy == vr_agt_player);
	t0 = E (g_)->vr_ag_taunted == 1.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (g_)->enemy == G->vr_agt_player;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// VR_AGT_Check(sprintf("taunt: its shout at %.3f s (frame 6: 0.6), its end at %.3f s (1.6)", vr_rst_shout, vr_rst_tend),
	bi::sprintf (qstr::taunt_its_shout_at_3f_s, G->vr_rst_shout, G->vr_rst_tend);
	// vr_rst_shout >= 0.599 && vr_rst_shout <= 0.621 && vr_rst_tend >= 1.599 && vr_rst_tend <= 1.621);
	t0 = (G->vr_rst_shout >= 0.598999977f) && (G->vr_rst_shout <= 0.620999992f);
	t0 = t0 && (G->vr_rst_tend >= 1.59899998f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (G->vr_rst_tend <= 1.62100005f)));
	// VR_Test_VerdictPart("taunt:");
	qc::VR_Test_VerdictPart (qstr::taunt);
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// cvar_set("vr_agrunt_taunt", ftos(vr_rst_taunt));
	bi::cvar_set (qstr::vr_agrunt_taunt, Str (QI (bi::ftos (G->vr_rst_taunt).bits ())));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_rigseq_test.qc:194
void VR_RST_HoldThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_HoldThink);
	// self.frame = vr_rst_hold;
	self.set (&qfields::frame, G->vr_rst_hold);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// vr_rigseq_test.qc:200
void VR_RST_KeysFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_KeysFrame);
	float pa, fa;
	int g_, ternary, ternary_77503;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 160);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 160.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// g.enemy = world;
		Ent (g_).set (&qfields::enemy, G->world);
		// g.think = VR_RST_HoldThink;
		Ent (g_).set (&qfields::think, G->VR_RST_HoldThink);
		// g.nextthink = time + 0.05;
		Ent (g_).set (&qfields::nextthink, G->time + 0.0500000007f);
		// vr_rst_keysframe = 3;
		G->vr_rst_keysframe = 3.0f;
		// vr_rst_hold = 29 + vr_rst_keysframe;
		G->vr_rst_hold = 29.0f + G->vr_rst_keysframe;
		// g.frame = vr_rst_hold;
		Ent (g_).set (&qfields::frame, G->vr_rst_hold);
		// localcmd("vr_rig2anim_check fixture keys\nvr_rigseq 0\n");
		bi::localcmd (qstr::vr_rig2anim_check_fixture_keys_nl);
		// vr_agt_until = time + 0.6; // (its frame's lerp over, the upper body's hold settled)
		G->vr_agt_until = G->time + 0.600000024f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until)
	if (G->time < G->vr_agt_until)
	{
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// localcmd(vr_rst_keysframe == 3 ? "screenshot\nvr_rig2anim_check keep\nvr_rigseq 1\n" : "vr_rig2anim_check keep\nvr_rigseq 1\n");
		if (G->vr_rst_keysframe == 3.0f)
		{
			ternary = qstr::screenshot_nl_vr_rig2anim_check_keep.id ();
		}
		else
		{
			ternary = qstr::vr_rig2anim_check_keep_nl_vr.id ();
		}
		bi::localcmd (Str (ternary));
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// localcmd(sprintf("vr_rig2anim_check load %g\n", vr_rst_keysframe));
		bi::localcmd (bi::sprintf (qstr::vr_rig2anim_check_load_g_nl, G->vr_rst_keysframe));
		// if(vr_rst_keysframe == 3)
		if (G->vr_rst_keysframe == 3.0f)
		{
			// localcmd("screenshot\n"); // (the eyeshots: its frame 3 unkeyed, then keyed)
			bi::localcmd (qstr::screenshot_nl);
			// vr_rst_keysframe = 7;
			G->vr_rst_keysframe = 7.0f;
			// vr_rst_hold = 29 + vr_rst_keysframe;
			G->vr_rst_hold = 29.0f + G->vr_rst_keysframe;
			// localcmd("vr_rigseq 0\n");
			bi::localcmd (qstr::vr_rigseq_0_nl);
			// vr_agt_until = time + 0.6;
			G->vr_agt_until = G->time + 0.600000024f;
			// vr_agt_step = 1;
			G->vr_agt_step = 1.0f;
			// return;
			return;
		}
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// cvar_set("vr_rig2anim_check_failed", "-1");
		bi::cvar_set (qstr::vr_rig2anim_check_failed, qstr::n1_2);
		// localcmd("vr_rig2anim_check end\n");
		bi::localcmd (qstr::vr_rig2anim_check_end_nl);
		// vr_agt_until = time + 2; // (a give-up only: the engine sets it at its next command buffer)
		G->vr_agt_until = G->time + 2.0f;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// float pa = cvar_hget(cvarh_vr_rig2anim_check_passed);
	pa = qbi::cvar_hget (G->cvarh_vr_rig2anim_check_passed);
	// float fa = cvar_hget(cvarh_vr_rig2anim_check_failed);
	fa = qbi::cvar_hget (G->cvarh_vr_rig2anim_check_failed);
	// if(fa < 0 && time < vr_agt_until)
	if ((fa < 0.0f) && (G->time < G->vr_agt_until))
	{
		// return;
		return;
	}
	// VR_AGT_Check(fa < 0 ? "rig2anim: timed out waiting for the check's totals" : sprintf("rig2anim: the check %g passed, %g failed",
	if (fa < 0.0f)
	{
		ternary_77503 = qstr::rig2anim_timed_out_waiting_for_the.id ();
		// pa, fa), fa == 0 && pa > 0);
	}
	else
	{
		ternary_77503 = bi::sprintf (qstr::rig2anim_the_check_g_passed_g, pa, fa).id ();
	}
	qc::VR_AGT_Check (Str (ternary_77503), float ((fa == 0.0f) && (pa > 0.0f)));
	// localcmd("vr_rig2anim_check fixture off\n");
	bi::localcmd (qstr::vr_rig2anim_check_fixture_off_nl);
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RST_Event ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_Event (Str (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_RST_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_Frame ();
	QCPP_DONEG ();
}
void VR_RST_TauntEvent ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_TauntEvent (game::self (), Str (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_RST_TauntFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_TauntFrame ();
	QCPP_DONEG ();
}
void VR_RST_HoldThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_HoldThink (game::self ());
	QCPP_DONEG ();
}
void VR_RST_KeysFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_KeysFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
