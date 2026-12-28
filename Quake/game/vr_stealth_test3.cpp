// vr_stealth_test3.cpp -- the game code of QuakeC's vr_stealth_test3.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_stealth.h"
#include "gview/vr_stealth_test3.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT3_Room = 2174;
constexpr int VR_STT3_Gate = 2175;
constexpr int VR_STT3_End = 2176;
constexpr int VR_STT3_Next = 2177;
constexpr int VR_STT3_Walk = 2178;
constexpr int VR_STT3_Frame = 2179;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_stealth_test3.qc:24
float VR_STT3_Room (glm::vec3 o)
{
	const FnFrame frame (fnum::VR_STT3_Room);
	if ((o.x > -1600.0f) && (o.x < -960.0f) && (o.y > 300.0f) && (o.y < 768.0f))
	{
		return 1.0f;
	}
	if ((o.x > -1700.0f) && (o.x < -960.0f) && (o.y > 1100.0f))
	{
		return 2.0f;
	}
	return 0.0f;
}

// vr_stealth_test3.qc:38
float VR_STT3_Gate (glm::vec3 mid)
{
	QCPP_FN (VR_STT3_Gate);
	float n = bi::portal_ai_gateinfo (0.0f, 0.0f);
	float g_ = 1.0f;
	while (frame.turn () && (g_ <= n))
	{
		if (qbi::vlen (bi::portal_ai_gate (g_, 0.0f, qk::VEC_ORIGIN) - mid) < 8.0f)
		{
			return g_;
		}
		g_ = g_ + 1.0f;
	}
	return 0.0f;
}

// vr_stealth_test3.qc:51
void VR_STT3_End ()
{
	QCPP_FN (VR_STT3_End);
	bi::cvar_set (QS ("vr_stealth_gates"), QS ("1"));
	bi::cvar_set (QS ("vr_ai_enhanced"), QS ("1"));
	G->stt2_p.set (&qfields::flags, E (G->stt2_p)->flags - (float)((int)E (G->stt2_p)->flags & (int)qk::FL_NOTARGET));
	qc::VR_STT2_RemoveAll ();
	qc::VR_STT2_End ();
}

// vr_stealth_test3.qc:60
void VR_STT3_Next (float xNext)
{
	QCPP_FN (VR_STT3_Next);
	qc::VR_STT2_RemoveAll ();
	G->stt2_step = xNext;
	G->stt2_v = 0.0f;
	qc::VR_STT2_Stage (0.0f);
}

// vr_stealth_test3.qc:69
float VR_STT3_Walk (Ent m, game::Str xName, float t)
{
	QCPP_FN (VR_STT3_Walk);
	float r = qc::VR_STT3_Room (E (m)->origin);
	if ((r && G->stt3_room) && (r != G->stt3_room))
	{
		G->stt3_cross = G->stt3_cross + 1.0f;
	}
	if (r != 0.0f)
	{
		G->stt3_room = r;
	}
	if (r == 2.0f)
	{
		glm::vec3 d = E (m)->origin - G->stt3_spot;
		d.z = 0.0f;
		G->stt3_near = qbi::min_ (G->stt3_near, qbi::vlen (d));
	}
	if (E (m)->enemy != G->world)
	{
		G->stt3_hostile = 1.0f;
	}
	if (((t < 60.0f) && (E (m)->health > 0.0f)) && E (m)->stl_state == qk::STL_ALERT)
	{
		return 0.0f;
	}
	glm::vec3 home = E (m)->origin - G->stt3_post;
	home.z = 0.0f;
	bi::sprintf (QS ("%s_walk"), xName);
	float t1 = F (OFS_RETURN);
	float t0 = (G->stt3_near < 96.0f) && (!G->stt3_hostile);
	bi::sprintf (QS ("in U came within %.0f of the spot (96)%s"),
	             G->stt3_near,
	             G->stt3_hostile != 0.0f ? QS ("; went hostile").id () : QS ("").id ());
	qc::VR_STT2_Report (game::Str (QI (t1)), t0, game::Str (QI (F (OFS_RETURN))));
	bi::sprintf (QS ("%s_back"), xName);
	t1 = F (OFS_RETURN);
	t0 = ((G->stt3_cross == 2.0f) && (r == 1.0f) && (qbi::vlen (home) < 48.0f)) && E (m)->stl_state == qk::STL_IDLE;
	F (OFS_RETURN) = qbi::vlen (home);
	bi::sprintf (QS ("%g crossings (2), back in room %g (1), %.0f from its post (48), state %g, after %.1f s"),
	             G->stt3_cross,
	             r,
	             F (OFS_RETURN),
	             E (m)->stl_state,
	             t);
	qc::VR_STT2_Report (game::Str (QI (t1)), t0, game::Str (QI (F (OFS_RETURN))));
	return 1.0f;
}

// vr_stealth_test3.qc:104
void VR_STT3_Frame ()
{
	QCPP_FN (VR_STT3_Frame);
	float t1;
	float t3 = F (80715); // (read before written on a path: the VM's slot)
	float t0;
	int p = G->stt2_p.ofs ();
	float t = G->time - G->stt2_t0;
	int m = G->stt2_m1.ofs ();
	if (G->stt2_stage == 0.0f)
	{
		G->stt3_gate = qc::VR_STT3_Gate (glm::vec3 (-1280.0f, 768.0f, 48.0f));
		if (!G->stt3_gate || (qc::VR_STT3_Room (E (p)->origin) != 2.0f))
		{
			bi::sprintf (QS ("SKIP: not on vrteleporters in room U (gate %g, at %v), or teleporters off"),
			             G->stt3_gate,
			             E (p)->origin);
			qc::VR_STT2_Report (QS ("gates"), 0.0f, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT3_End ();
			return;
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		bi::cvar_set (QS ("vr_stealth_light_force"), QS ("128"));
		bi::cvar_set (QS ("vr_stealth_gates"), QS ("1"));
		bi::cvar_set (QS ("vr_ai_enhanced"), QS ("1"));
		G->stt3_spot = E (p)->origin;
		G->stt3_post = glm::vec3 (-1280.0f, 450.0f, 24.0f);
		G->stt3_room = 1.0f;
		G->stt3_cross = 0.0f;
		G->stt3_near = 9999.0f;
		G->stt3_hostile = 0.0f;
		G->stt2_m1 = qc::VR_STT2_Spawn (G->stt3_post,
		                                G->stt2_step == 111.0f ? 270.0f : 90.0f,
		                                (G->stt2_step == 112.0f) || (G->stt2_step == 113.0f) ? 7.0f : 0.0f);
		if (G->stt2_step == 113.0f)
		{
			G->stt2_m2 = qc::VR_STT2_Spawn (G->stt3_post + glm::vec3 (96.0f, 0.0f, 0.0f), 90.0f, 0.0f);
		}
		qc::VR_STT2_Stage (1.0f);
		return;
	}
	if (G->stt2_stage == 1.0f)
	{
		if (t < 0.600000024f)
		{
			return;
		}
		qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
		qc::VR_STT2_Calm (G->stt2_m2, 90.0f);
		if (G->stt2_step == 113.0f)
		{
			bi::cvar_set (QS ("vr_ai_enhanced"), QS ("0"));
		}
		if (G->stt2_step == 111.0f)
		{
			G->stt3_image = bi::portal_ai_map (G->stt3_gate, G->stt3_spot, 0.0f);
			qc::VR_Stealth_Noise (G->stt3_spot, 600.0f, G->world, qk::STL_N_PROP);
		}
		else
		{
			G->stt3_image = bi::portal_ai_map (G->stt3_gate, G->stt3_spot, 0.0f);
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		}
		qc::VR_STT2_Stage (2.0f);
		return;
	}
	if ((G->stt2_step == 110.0f) || (G->stt2_step == 111.0f))
	{
		int name = G->stt2_step == 110.0f ? QS ("gate_seen").id () : QS ("gate_noise").id ();
		if (G->stt2_stage == 2.0f)
		{
			if ((E (m)->stl_state != qk::STL_ALERT) && (t < 10.0f))
			{
				return;
			}
			// (out of its sight from now: it investigates)
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
			glm::vec3 miss = E (m)->stl_point - G->stt3_image;
			miss.z = 0.0f;
			bi::sprintf (QS ("%s_point"), name);
			t0 = E (m)->stl_state == qk::STL_ALERT;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t3 = qbi::vlen (miss) < 40.0f;
			}
			t0 = (t0 && t3) && E (m)->stl_via == G->stt3_gate;
			F (OFS_RETURN) = qbi::vlen (miss);
			bi::sprintf (QS ("state %g after %.1f s, at %v (the image %v: %.0f off, 40), via %g (gate %g)"),
			             E (m)->stl_state,
			             t,
			             E (m)->stl_point,
			             G->stt3_image,
			             F (OFS_RETURN),
			             E (m)->stl_via,
			             G->stt3_gate);
			qc::VR_STT2_Report (game::Str (QI (t1)), t0, game::Str (QI (F (OFS_RETURN))));
			if (E (m)->stl_state != qk::STL_ALERT)
			{
				qc::VR_STT3_Next (G->stt2_step + 1.0f);
				return;
			}
			qc::VR_STT2_Stage (3.0f);
			return;
		}
		if (G->stt2_stage == 3.0f)
		{
			if (!QI (qc::VR_STT3_Walk (Ent (m), game::Str (name), t)))
			{
				return;
			}
			if (G->stt2_step == 111.0f)
			{
				bi::setorigin (Ent (m), G->stt3_post);
				qc::VR_STT2_Calm (Ent (m), 270.0f);
				bi::cvar_set (QS ("vr_stealth_gates"), QS ("0"));
				qc::VR_Stealth_Noise (G->stt3_spot, 600.0f, G->world, qk::STL_N_PROP);
				qc::VR_STT2_Stage (4.0f);
				return;
			}
			qc::VR_STT3_Next (111.0f);
			return;
		}
		if ((G->stt2_stage == 4.0f) && (t > 1.0f))
		{
			t0 = E (m)->stl_state == qk::STL_IDLE && E (m)->stl_heard == 0.0f;
			bi::sprintf (QS ("vr_stealth_gates 0: state %g, heard at %.1f (0)"), E (m)->stl_state, E (m)->stl_heard);
			qc::VR_STT2_Report (QS ("gate_noise_off"), t0, game::Str (QI (F (OFS_RETURN))));
			bi::cvar_set (QS ("vr_stealth_gates"), QS ("1"));
			G->stt2_w = qbi::vlen (G->stt3_image - (E (m)->origin + E (m)->view_ofs));
			qc::VR_Stealth_Noise (G->stt3_spot, G->stt2_w * 0.850000024f, G->world, qk::STL_N_PROP);
			qc::VR_STT2_Stage (5.0f);
			return;
		}
		if ((G->stt2_stage == 5.0f) && (t > 1.0f))
		{
			t0 = (E (m)->stl_state == qk::STL_IDLE) && (E (m)->stl_heard == 0.0f);
			bi::sprintf (QS ("a knock reaching %.0f of the %.0f units through the gate: state %g, heard at %.1f (0)"),
			             G->stt2_w * 0.850000024f,
			             G->stt2_w,
			             E (m)->stl_state,
			             E (m)->stl_heard);
			qc::VR_STT2_Report (QS ("gate_noise_reach"), t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT3_Next (112.0f);
		}
		return;
	}
	if (G->stt2_step == 112.0f)
	{
		if (G->stt2_stage == 2.0f)
		{
			if (((E (m)->stl_meter > 0.0f) || (E (m)->stl_state == qk::STL_ALERT)) || E (m)->enemy.ofs () == p)
			{
				G->stt2_v = 1.0f;
			}
			if ((qc::VR_STT3_Room (E (m)->origin) != 2.0f) && (t < 25.0f))
			{
				return;
			}
			t0 = (G->stt2_v != 0.0f) && (qc::VR_STT3_Room (E (m)->origin) == 2.0f);
			t0 = G->stt2_v && t0;
			bi::sprintf (QS ("saw him %g, in U after %.1f s (25), state %g, enemy %s, at %v"),
			             G->stt2_v,
			             t,
			             E (m)->stl_state,
			             E (E (m)->enemy)->classname.bits (),
			             E (m)->origin);
			qc::VR_STT2_Report (QS ("gate_dog"), t0, game::Str (QI (F (OFS_RETURN))));
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
			bi::setorigin (Ent (m), G->stt3_post);
			qc::VR_STT2_Calm (Ent (m), 90.0f);
			bi::cvar_set (QS ("vr_stealth_gates"), QS ("0"));
			qc::VR_STT2_Stage (3.0f);
			return;
		}
		if ((G->stt2_stage == 3.0f) && (t > 0.300000012f))
		{
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			qc::VR_STT2_Stage (4.0f);
			return;
		}
		if (G->stt2_stage == 4.0f)
		{
			if (((E (m)->stl_meter > 0.0f) || (E (m)->enemy != G->world)) || E (m)->stl_state == qk::STL_ALERT)
			{
				G->stt2_v = 2.0f;
			}
			if ((t < 5.0f) && (G->stt2_v != 2.0f))
			{
				return;
			}
			t0 = G->stt2_v != 2.0f && qc::VR_STT3_Room (E (m)->origin) == 1.0f;
			t1 = E (m)->enemy.bits ();
			F (OFS_RETURN) = qc::VR_STT3_Room (E (m)->origin);
			bi::sprintf (QS ("vr_stealth_gates 0: meter %.2f, state %g, enemy %s, in room %g (1)"),
			             E (m)->stl_meter,
			             E (m)->stl_state,
			             E (QI (t1))->classname.bits (),
			             F (OFS_RETURN));
			qc::VR_STT2_Report (QS ("gate_dog_off"), t0, game::Str (QI (F (OFS_RETURN))));
			bi::cvar_set (QS ("vr_stealth_gates"), QS ("1"));
			qc::VR_STT3_Next (113.0f);
		}
		return;
	}
	if ((G->stt2_step == 113.0f) && (G->stt2_stage == 2.0f))
	{
		if ((t < 5.0f) && (E (G->stt2_m2)->enemy == G->world))
		{
			return;
		}
		t0 = (E (m)->enemy == G->world) && (E (m)->vr_ai_gate == 0.0f) && (qc::VR_STT3_Room (E (m)->origin) == 1.0f) &&
		     (E (G->stt2_m2)->enemy.ofs () == p);
		t1 = E (m)->enemy.bits ();
		F (OFS_RETURN) = qc::VR_STT3_Room (E (m)->origin);
		bi::sprintf (QS ("vr_ai_enhanced 0: the dog's enemy %s (none), gate %g, room %g; the grunt's enemy %s (player) after %.1f s"),
		             E (QI (t1))->classname.bits (),
		             E (m)->vr_ai_gate,
		             F (OFS_RETURN),
		             E (E (G->stt2_m2)->enemy)->classname.bits (),
		             t);
		qc::VR_STT2_Report (QS ("gate_quake_ai"), t0, game::Str (QI (F (OFS_RETURN))));
		bi::bprint (bi::sprintf (QS ("stealthtest: gates done, %g failed\n"), G->stt2_fails));
		qc::VR_STT3_End ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
