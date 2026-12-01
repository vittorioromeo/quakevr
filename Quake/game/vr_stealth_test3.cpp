// vr_stealth_test3.cpp -- the game code of QuakeC's vr_stealth_test3.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_stealth.h"
#include "gview/vr_stealth_test3.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_knock_reaching_0f_of_the {56111}; // "a knock reaching %.0f of the %.0f units through the gate:..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g_crossings_2_back_in_room {56089}; // "%g crossings (2), back in room %g (1), %.0f from its post..."
constexpr game::StrImm gate_dog {56112}; // "gate_dog"
constexpr game::StrImm gate_dog_off {56114}; // "gate_dog_off"
constexpr game::StrImm gate_noise {56105}; // "gate_noise"
constexpr game::StrImm gate_noise_off {56108}; // "gate_noise_off"
constexpr game::StrImm gate_noise_reach {56110}; // "gate_noise_reach"
constexpr game::StrImm gate_quake_ai {56116}; // "gate_quake_ai"
constexpr game::StrImm gate_seen {56104}; // "gate_seen"
constexpr game::StrImm gates {56093}; // "gates"
constexpr game::StrImm in_u_came_within_0f_of {56086}; // "in U came within %.0f of the spot (96)%s"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n128 {56062}; // "128"
constexpr game::StrImm s_back {56088}; // "%s_back"
constexpr game::StrImm s_point {56106}; // "%s_point"
constexpr game::StrImm s_walk {56085}; // "%s_walk"
constexpr game::StrImm saw_him_g_in_u_after {56113}; // "saw him %g, in U after %.1f s (25), state %g, enemy %s, a..."
constexpr game::StrImm skip_not_on_vrteleporters_in_room {56094}; // "SKIP: not on vrteleporters in room U (gate %g, at %v), or..."
constexpr game::StrImm state_g_after_1f_s_at {56107}; // "state %g after %.1f s, at %v (the image %v: %.0f off, 40)..."
constexpr game::StrImm stealthtest_gates_done_g_failed_nl {56118}; // "stealthtest: gates done, %g failed\n"
constexpr game::StrImm vr_ai_enhanced {51540}; // "vr_ai_enhanced"
constexpr game::StrImm vr_ai_enhanced_0_the_dog {56117}; // "vr_ai_enhanced 0: the dog's enemy %s (none), gate %g, roo..."
constexpr game::StrImm vr_stealth_gates {53214}; // "vr_stealth_gates"
constexpr game::StrImm vr_stealth_gates_0_meter_2f {56115}; // "vr_stealth_gates 0: meter %.2f, state %g, enemy %s, in ro..."
constexpr game::StrImm vr_stealth_gates_0_state_g {56109}; // "vr_stealth_gates 0: state %g, heard at %.1f (0)"
constexpr game::StrImm vr_stealth_light_force {53221}; // "vr_stealth_light_force"
constexpr game::StrImm went_hostile {56087}; // "; went hostile"
} // namespace qstr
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
	bool t0;
	// if(o_x > -1600 && o_x < -960 && o_y > 300 && o_y < 768)
	t0 = (o.x > -1600.0f) && (o.x < -960.0f);
	t0 = t0 && (o.y > 300.0f);
	if (t0 && (o.y < 768.0f))
	{
		// return 1;
		return 1.0f;
	}
	// if(o_x > -1700 && o_x < -960 && o_y > 1100)
	t0 = (o.x > -1700.0f) && (o.x < -960.0f);
	if (t0 && (o.y > 1100.0f))
	{
		// return 2;
		return 2.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_stealth_test3.qc:38
float VR_STT3_Gate (glm::vec3 mid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT3_Gate);
	float n, g_;
	bool t0;
	// float n = portal_ai_gateinfo(0, 0);
	n = bi::portal_ai_gateinfo (0.0f, 0.0f);
	// for(float g = 1; g <= n; g++)
	g_ = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(g_ <= n))
			break;
		// if(vlen(portal_ai_gate(g, 0, VEC_ORIGIN) - mid) < 8)
		t0 = qbi::vlen (bi::portal_ai_gate (g_, 0.0f, G->VEC_ORIGIN_) - mid) < 8.0f;
		if (t0)
		{
			// return g;
			return g_;
		}
		// }
		g_ = g_ + 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_stealth_test3.qc:51
void VR_STT3_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT3_End);
	float t0;
	// cvar_set("vr_stealth_gates", "1");
	bi::cvar_set (qstr::vr_stealth_gates, qstr::n1);
	// cvar_set("vr_ai_enhanced", "1");
	bi::cvar_set (qstr::vr_ai_enhanced, qstr::n1);
	// stt2_p.flags = stt2_p.flags - (stt2_p.flags & FL_NOTARGET);
	t0 = E (G->stt2_p)->flags - (float)((int)E (G->stt2_p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	G->stt2_p.set (&qfields::flags, t0);
	// VR_STT2_RemoveAll();
	qc::VR_STT2_RemoveAll ();
	// VR_STT2_End();
	qc::VR_STT2_End ();
	// };
}

// vr_stealth_test3.qc:60
void VR_STT3_Next (float xNext)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT3_Next);
	// VR_STT2_RemoveAll();
	qc::VR_STT2_RemoveAll ();
	// stt2_step = xNext;
	G->stt2_step = xNext;
	// stt2_v = 0;
	G->stt2_v = 0.0f;
	// VR_STT2_Stage(0);
	qc::VR_STT2_Stage (0.0f);
	// };
}

// vr_stealth_test3.qc:69
float VR_STT3_Walk (Ent m, game::Str xName, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT3_Walk);
	float r, t0, t1, t4;
	int ternary;
	glm::vec3 d, home;
	// float r = VR_STT3_Room(m.origin);
	r = qc::VR_STT3_Room (E (m)->origin);
	// if(r && stt3_room && r != stt3_room)
	t1 = r != G->stt3_room;
	if ((r && G->stt3_room) && t1)
	{
		// stt3_cross = stt3_cross + 1;
		G->stt3_cross = G->stt3_cross + 1.0f;
	}
	// if(r)
	if (r != 0.0f)
	{
		// stt3_room = r;
		G->stt3_room = r;
	}
	// if(r == 2)
	if (r == 2.0f)
	{
		// vector d = m.origin - stt3_spot;
		d = E (m)->origin - G->stt3_spot;
		// d_z = 0;
		d.z = 0.0f;
		// stt3_near = min(stt3_near, vlen(d));
		G->stt3_near = qbi::min_ (G->stt3_near, qbi::vlen (d));
	}
	// if(m.enemy != world)
	if (E (m)->enemy != G->world)
	{
		// stt3_hostile = TRUE;
		G->stt3_hostile = G->TRUE_;
	}
	// if(t < 60 && m.health > 0 && m.stl_state == STL_ALERT)
	t0 = t < 60.0f;
	if (QI (t0))
	{
		t1 = E (m)->health > 0.0f;
	}
	if ((t0 && t1) && E (m)->stl_state == G->TRUE_)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector home = m.origin - stt3_post;
	home = E (m)->origin - G->stt3_post;
	// home_z = 0;
	home.z = 0.0f;
	// VR_STT2_Report(sprintf("%s_walk", xName), stt3_near < 96 && !stt3_hostile,
	bi::sprintf (qstr::s_walk, xName);
	t1 = F (OFS_RETURN);
	t0 = (G->stt3_near < 96.0f) && (!G->stt3_hostile);
	// sprintf("in U came within %.0f of the spot (96)%s", stt3_near, stt3_hostile ? "; went hostile" : ""));
	if (G->stt3_hostile != 0.0f)
	{
		ternary = qstr::went_hostile.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::sprintf (qstr::in_u_came_within_0f_of, G->stt3_near, ternary);
	qc::VR_STT2_Report (game::Str (QI (t1)), t0, game::Str (QI (F (OFS_RETURN))));
	// VR_STT2_Report(sprintf("%s_back", xName), stt3_cross == 2 && r == 1 && vlen(home) < 48 && m.stl_state == STL_IDLE,
	bi::sprintf (qstr::s_back, xName);
	t1 = F (OFS_RETURN);
	t4 = r == 1.0f;
	t0 = (G->stt3_cross == 2.0f) && t4;
	if (QI (t0))
	{
		t4 = qbi::vlen (home) < 48.0f;
	}
	t0 = (t0 && t4) && E (m)->stl_state == G->cVR_OffHand;
	// vlen(home), m.stl_state, t));
	F (OFS_RETURN) = qbi::vlen (home);
	bi::sprintf (qstr::g_crossings_2_back_in_room, G->stt3_cross, r, F (OFS_RETURN), E (m)->stl_state, t);
	qc::VR_STT2_Report (game::Str (QI (t1)), t0, game::Str (QI (F (OFS_RETURN))));
	// return TRUE;
	return G->TRUE_;
}

// vr_stealth_test3.qc:104
void VR_STT3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT3_Frame);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float t3 = F (80715); // (read before written on a path: the VM's slot)
	float t, ternary, ternary_77503, t0;
	int p, m, name, ternary_77505;
	glm::vec3 miss;
	// entity p = stt2_p;
	p = G->stt2_p.ofs ();
	// float t = time - stt2_t0;
	t = G->time - G->stt2_t0;
	// entity m = stt2_m1;
	m = G->stt2_m1.ofs ();
	// if(stt2_stage == 0)
	if (G->stt2_stage == 0.0f)
	{
		// stt3_gate = VR_STT3_Gate('-1280 768 48');
		G->stt3_gate = qc::VR_STT3_Gate (glm::vec3 (-1280.0f, 768.0f, 48.0f));
		// if(!stt3_gate || VR_STT3_Room(p.origin) != 2)
		t0 = !G->stt3_gate;
		if (!QI (t0))
		{
			t1 = qc::VR_STT3_Room (E (p)->origin) != 2.0f;
		}
		if (t0 || t1)
		{
			// stt3_gate, p.origin));
			bi::sprintf (qstr::skip_not_on_vrteleporters_in_room, G->stt3_gate, E (p)->origin);
			qc::VR_STT2_Report (qstr::gates, G->cVR_OffHand, game::Str (QI (F (OFS_RETURN))));
			// VR_STT3_End();
			qc::VR_STT3_End ();
			// return;
			return;
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// cvar_set("vr_stealth_light_force", "128");
		bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
		// cvar_set("vr_stealth_gates", "1");
		bi::cvar_set (qstr::vr_stealth_gates, qstr::n1);
		// cvar_set("vr_ai_enhanced", "1");
		bi::cvar_set (qstr::vr_ai_enhanced, qstr::n1);
		// stt3_spot = p.origin;
		G->stt3_spot = E (p)->origin;
		// stt3_post = '-1280 450 24';
		G->stt3_post = glm::vec3 (-1280.0f, 450.0f, 24.0f);
		// stt3_room = 1;
		G->stt3_room = 1.0f;
		// stt3_cross = 0;
		G->stt3_cross = 0.0f;
		// stt3_near = 9999;
		G->stt3_near = 9999.0f;
		// stt3_hostile = FALSE;
		G->stt3_hostile = G->cVR_OffHand;
		// stt2_m1 = VR_STT2_Spawn(stt3_post, (stt2_step == 111) ? 270 : 90, (stt2_step == 112 || stt2_step == 113) ? 7 : 0);
		if (G->stt2_step == 111.0f)
		{
			ternary = 270.0f;
		}
		else
		{
			ternary = 90.0f;
		}
		if ((G->stt2_step == 112.0f) || (G->stt2_step == 113.0f))
		{
			ternary_77503 = 7.0f;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		G->stt2_m1 = qc::VR_STT2_Spawn (G->stt3_post, ternary, ternary_77503);
		// if(stt2_step == 113)
		if (G->stt2_step == 113.0f)
		{
			// stt2_m2 = VR_STT2_Spawn(stt3_post + '96 0 0', 90, 0);
			G->stt2_m2 = qc::VR_STT2_Spawn (G->stt3_post + glm::vec3 (96.0f, 0.0f, 0.0f), 90.0f, 0.0f);
		}
		// VR_STT2_Stage(1);
		qc::VR_STT2_Stage (1.0f);
		// return;
		return;
	}
	// if(stt2_stage == 1)
	if (G->stt2_stage == 1.0f)
	{
		// if(t < 0.6)
		if (t < 0.600000024f)
		{
			// return;
			return;
		}
		// VR_STT2_Calm(m, m.angles_y);
		qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
		// VR_STT2_Calm(stt2_m2, 90);
		qc::VR_STT2_Calm (G->stt2_m2, 90.0f);
		// if(stt2_step == 113)
		if (G->stt2_step == 113.0f)
		{
			// cvar_set("vr_ai_enhanced", "0");
			bi::cvar_set (qstr::vr_ai_enhanced, qstr::n0);
		}
		// if(stt2_step == 111)
		if (G->stt2_step == 111.0f)
		{
			// stt3_image = portal_ai_map(stt3_gate, stt3_spot, FALSE);
			G->stt3_image = bi::portal_ai_map (G->stt3_gate, G->stt3_spot, G->cVR_OffHand);
			// VR_Stealth_Noise(stt3_spot, 600, world, STL_N_PROP);
			qc::VR_Stealth_Noise (G->stt3_spot, 600.0f, G->world, G->VR_ATT_DAGGER_);
			// else
			// stt3_image = portal_ai_map(stt3_gate, stt3_spot, FALSE);
		}
		else
		{
			G->stt3_image = bi::portal_ai_map (G->stt3_gate, G->stt3_spot, G->cVR_OffHand);
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// VR_STT2_Stage(2);
		}
		qc::VR_STT2_Stage (2.0f);
		// return;
		return;
	}
	// if(stt2_step == 110 || stt2_step == 111)
	t1 = G->stt2_step == 111.0f;
	if ((G->stt2_step == 110.0f) || t1)
	{
		// string name = stt2_step == 110 ? "gate_seen" : "gate_noise";
		if (G->stt2_step == 110.0f)
		{
			ternary_77505 = qstr::gate_seen.id ();
		}
		else
		{
			ternary_77505 = qstr::gate_noise.id ();
		}
		name = ternary_77505;
		// if(stt2_stage == 2)
		if (G->stt2_stage == 2.0f)
		{
			// if(m.stl_state != STL_ALERT && t < 10)
			if ((E (m)->stl_state != G->TRUE_) && (t < 10.0f))
			{
				// return;
				return;
			}
			// p.flags = p.flags | FL_NOTARGET; // (out of its sight from now: it investigates)
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// vector miss = m.stl_point - stt3_image;
			miss = E (m)->stl_point - G->stt3_image;
			// miss_z = 0;
			miss.z = 0.0f;
			// VR_STT2_Report(sprintf("%s_point", name), m.stl_state == STL_ALERT && vlen(miss) < 40 && m.stl_via == stt3_gate,
			bi::sprintf (qstr::s_point, name);
			t0 = E (m)->stl_state == G->TRUE_;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t3 = qbi::vlen (miss) < 40.0f;
			}
			t0 = (t0 && t3) && E (m)->stl_via == G->stt3_gate;
			// m.stl_point, stt3_image, vlen(miss), m.stl_via, stt3_gate));
			F (OFS_RETURN) = qbi::vlen (miss);
			bi::sprintf (qstr::state_g_after_1f_s_at,
			             E (m)->stl_state,
			             t,
			             E (m)->stl_point,
			             G->stt3_image,
			             F (OFS_RETURN),
			             E (m)->stl_via,
			             G->stt3_gate);
			qc::VR_STT2_Report (game::Str (QI (t1)), t0, game::Str (QI (F (OFS_RETURN))));
			// if(m.stl_state != STL_ALERT)
			if (E (m)->stl_state != G->TRUE_)
			{
				// VR_STT3_Next(stt2_step + 1);
				qc::VR_STT3_Next (G->stt2_step + 1.0f);
				// return;
				return;
			}
			// VR_STT2_Stage(3);
			qc::VR_STT2_Stage (3.0f);
			// return;
			return;
		}
		// if(stt2_stage == 3)
		if (G->stt2_stage == 3.0f)
		{
			// if(!VR_STT3_Walk(m, name, t))
			t0 = qc::VR_STT3_Walk (Ent (m), game::Str (name), t);
			if (!QI (t0))
			{
				// return;
				return;
			}
			// if(stt2_step == 111)
			if (G->stt2_step == 111.0f)
			{
				// setorigin(m, stt3_post);
				bi::setorigin (Ent (m), G->stt3_post);
				// VR_STT2_Calm(m, 270);
				qc::VR_STT2_Calm (Ent (m), 270.0f);
				// cvar_set("vr_stealth_gates", "0");
				bi::cvar_set (qstr::vr_stealth_gates, qstr::n0);
				// VR_Stealth_Noise(stt3_spot, 600, world, STL_N_PROP);
				qc::VR_Stealth_Noise (G->stt3_spot, 600.0f, G->world, G->VR_ATT_DAGGER_);
				// VR_STT2_Stage(4);
				qc::VR_STT2_Stage (4.0f);
				// return;
				return;
			}
			// VR_STT3_Next(111);
			qc::VR_STT3_Next (111.0f);
			// return;
			return;
		}
		// if(stt2_stage == 4 && t > 1)
		t1 = t > 1.0f;
		if ((G->stt2_stage == 4.0f) && t1)
		{
			// VR_STT2_Report("gate_noise_off", m.stl_state == STL_IDLE && m.stl_heard == 0,
			t0 = E (m)->stl_state == G->cVR_OffHand && E (m)->stl_heard == 0.0f;
			// sprintf("vr_stealth_gates 0: state %g, heard at %.1f (0)", m.stl_state, m.stl_heard));
			bi::sprintf (qstr::vr_stealth_gates_0_state_g, E (m)->stl_state, E (m)->stl_heard);
			qc::VR_STT2_Report (qstr::gate_noise_off, t0, game::Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_stealth_gates", "1");
			bi::cvar_set (qstr::vr_stealth_gates, qstr::n1);
			// stt2_w = vlen(stt3_image - (m.origin + m.view_ofs));
			G->stt2_w = qbi::vlen (G->stt3_image - (E (m)->origin + E (m)->view_ofs));
			// VR_Stealth_Noise(stt3_spot, stt2_w * 0.85, world, STL_N_PROP);
			qc::VR_Stealth_Noise (G->stt3_spot, G->stt2_w * 0.850000024f, G->world, G->VR_ATT_DAGGER_);
			// VR_STT2_Stage(5);
			qc::VR_STT2_Stage (5.0f);
			// return;
			return;
		}
		// if(stt2_stage == 5 && t > 1)
		t1 = t > 1.0f;
		if ((G->stt2_stage == 5.0f) && t1)
		{
			// VR_STT2_Report("gate_noise_reach", m.stl_state == STL_IDLE && m.stl_heard == 0,
			t0 = E (m)->stl_state == G->cVR_OffHand;
			if (QI (t0))
			{
				t1 = E (m)->stl_heard == 0.0f;
			}
			t0 = t0 && t1;
			// stt2_w * 0.85, stt2_w, m.stl_state, m.stl_heard));
			bi::sprintf (qstr::a_knock_reaching_0f_of_the, G->stt2_w * 0.850000024f, G->stt2_w, E (m)->stl_state, E (m)->stl_heard);
			qc::VR_STT2_Report (qstr::gate_noise_reach, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT3_Next(112);
			qc::VR_STT3_Next (112.0f);
		}
		// return;
		return;
	}
	// if(stt2_step == 112)
	if (G->stt2_step == 112.0f)
	{
		// if(stt2_stage == 2)
		if (G->stt2_stage == 2.0f)
		{
			// if(m.stl_meter > 0 || m.stl_state == STL_ALERT || m.enemy == p)
			t0 = E (m)->stl_meter > 0.0f;
			if (!QI (t0))
			{
				t1 = E (m)->stl_state == G->TRUE_;
			}
			if ((t0 || t1) || E (m)->enemy.ofs () == p)
			{
				// stt2_v = TRUE;
				G->stt2_v = G->TRUE_;
			}
			// if(VR_STT3_Room(m.origin) != 2 && t < 25)
			t0 = qc::VR_STT3_Room (E (m)->origin) != 2.0f;
			if (t0 && (t < 25.0f))
			{
				// return;
				return;
			}
			// VR_STT2_Report("gate_dog", stt2_v && VR_STT3_Room(m.origin) == 2,
			t0 = G->stt2_v != 0.0f;
			if (QI (t0))
			{
				t0 = qc::VR_STT3_Room (E (m)->origin) == 2.0f;
			}
			t0 = G->stt2_v && t0;
			// m.enemy.classname, m.origin));
			bi::sprintf (qstr::saw_him_g_in_u_after,
			             G->stt2_v,
			             t,
			             E (m)->stl_state,
			             E (E (m)->enemy)->classname.bits (),
			             E (m)->origin);
			qc::VR_STT2_Report (qstr::gate_dog, t0, game::Str (QI (F (OFS_RETURN))));
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// setorigin(m, stt3_post);
			bi::setorigin (Ent (m), G->stt3_post);
			// VR_STT2_Calm(m, 90);
			qc::VR_STT2_Calm (Ent (m), 90.0f);
			// cvar_set("vr_stealth_gates", "0");
			bi::cvar_set (qstr::vr_stealth_gates, qstr::n0);
			// VR_STT2_Stage(3);
			qc::VR_STT2_Stage (3.0f);
			// return;
			return;
		}
		// if(stt2_stage == 3 && t > 0.3)
		t1 = t > 0.300000012f;
		if ((G->stt2_stage == 3.0f) && t1)
		{
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// VR_STT2_Stage(4);
			qc::VR_STT2_Stage (4.0f);
			// return;
			return;
		}
		// if(stt2_stage == 4)
		if (G->stt2_stage == 4.0f)
		{
			// if(m.stl_meter > 0 || m.enemy != world || m.stl_state == STL_ALERT)
			t0 = E (m)->stl_meter > 0.0f;
			if (!QI (t0))
			{
				t1 = E (m)->enemy != G->world;
			}
			if ((t0 || t1) || E (m)->stl_state == G->TRUE_)
			{
				// stt2_v = 2;
				G->stt2_v = 2.0f;
			}
			// if(t < 5 && stt2_v != 2)
			t1 = G->stt2_v != 2.0f;
			if ((t < 5.0f) && t1)
			{
				// return;
				return;
			}
			// VR_STT2_Report("gate_dog_off", stt2_v != 2 && VR_STT3_Room(m.origin) == 1,
			t0 = G->stt2_v != 2.0f && qc::VR_STT3_Room (E (m)->origin) == 1.0f;
			// m.enemy.classname, VR_STT3_Room(m.origin)));
			t1 = E (m)->enemy.bits ();
			F (OFS_RETURN) = qc::VR_STT3_Room (E (m)->origin);
			bi::sprintf (qstr::vr_stealth_gates_0_meter_2f,
			             E (m)->stl_meter,
			             E (m)->stl_state,
			             E (QI (t1))->classname.bits (),
			             F (OFS_RETURN));
			qc::VR_STT2_Report (qstr::gate_dog_off, t0, game::Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_stealth_gates", "1");
			bi::cvar_set (qstr::vr_stealth_gates, qstr::n1);
			// VR_STT3_Next(113);
			qc::VR_STT3_Next (113.0f);
		}
		// return;
		return;
	}
	// if(stt2_step == 113 && stt2_stage == 2)
	t1 = G->stt2_stage == 2.0f;
	if ((G->stt2_step == 113.0f) && t1)
	{
		// if(t < 5 && stt2_m2.enemy == world)
		t0 = t < 5.0f;
		if (QI (t0))
		{
			t1 = E (G->stt2_m2)->enemy == G->world;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// VR_STT2_Report("gate_quake_ai", m.enemy == world && m.vr_ai_gate == 0 && VR_STT3_Room(m.origin) == 1 &&
		t0 = E (m)->enemy == G->world;
		if (QI (t0))
		{
			t1 = E (m)->vr_ai_gate == 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qc::VR_STT3_Room (E (m)->origin) == 1.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// stt2_m2.enemy == p, sprintf("vr_ai_enhanced 0: the dog's enemy %s (none), gate %g, room %g; the grunt's enemy %s "
			t1 = E (G->stt2_m2)->enemy.ofs () == p;
		}
		t0 = t0 && t1;
		// "(player) after %.1f s", m.enemy.classname, m.vr_ai_gate, VR_STT3_Room(m.origin), stt2_m2.enemy.classname, t));
		t1 = E (m)->enemy.bits ();
		F (OFS_RETURN) = qc::VR_STT3_Room (E (m)->origin);
		bi::sprintf (qstr::vr_ai_enhanced_0_the_dog,
		             E (QI (t1))->classname.bits (),
		             E (m)->vr_ai_gate,
		             F (OFS_RETURN),
		             E (E (G->stt2_m2)->enemy)->classname.bits (),
		             t);
		qc::VR_STT2_Report (qstr::gate_quake_ai, t0, game::Str (QI (F (OFS_RETURN))));
		// bprint(sprintf("stealthtest: gates done, %g failed\n", stt2_fails));
		bi::bprint (bi::sprintf (qstr::stealthtest_gates_done_g_failed_nl, G->stt2_fails));
		// VR_STT3_End();
		qc::VR_STT3_End ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_STT3_Room ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT3_Room (QV (OFS_PARM0));
}
void VR_STT3_Gate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT3_Gate (QV (OFS_PARM0));
}
void VR_STT3_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT3_End ();
	QCPP_DONEG ();
}
void VR_STT3_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT3_Next (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT3_Walk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT3_Walk (Ent (I (OFS_PARM0)), game::Str (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_STT3_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT3_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
