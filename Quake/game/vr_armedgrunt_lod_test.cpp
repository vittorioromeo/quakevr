// vr_armedgrunt_lod_test.cpp -- the game code of QuakeC's vr_armedgrunt_lod_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_stealth.h"
#include "gview/vr_armedgrunt_lod_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int aglod_cost = 40727;
constexpr int aglod_count = 40732;
} // namespace g
namespace fld
{
constexpr int enemy = 75;
constexpr int flags = 76;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int vr_aglodc_shots = 4263;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGLOD_Name = 21164;
constexpr int VR_AGLOD_Grunt = 21165;
constexpr int VR_AGLOD_State = 21166;
constexpr int VR_AGLOD_Tally = 21167;
constexpr int VR_AGLOD_PackEnd = 21170;
constexpr int VR_AGLOD_PackAt = 21171;
constexpr int VR_AGLOD_CensusFrame = 21173;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_shotgun_grunt_wearing_a_pack {73663}; // "a shotgun grunt wearing a pack (timed out)"
constexpr game::StrImm aglod_all_thinks_count_frame_1f {73643}; // "aglod all thinks count/frame %.1f (%s, %g frames)"
constexpr game::StrImm aglod_census_hunting_g_of_them {73670}; // "aglod census hunting: %g of them hunting him, the nearest..."
constexpr game::StrImm aglod_census_s_kills_g_skips {73669}; // "aglod census: %s kills %g skips %g monsters %g game %.3f"
constexpr game::StrImm aglod_others_think_frame_1f {73642}; // "aglod others think/frame %.1f"
constexpr game::StrImm aglod_react_g_enemy_g_pose {73656}; // "aglod react %g enemy %g pose %g"
constexpr game::StrImm aglod_s_grunts_1f_think_grunt {73641}; // "aglod %s grunts %.1f think/grunt/frame %.2f think/frame %.1f"
constexpr game::StrImm aglod_wake_g_game_3f {73661}; // "aglod wake %g game %.3f"
constexpr game::StrImm aglod_wake_g_trace_3f {73660}; // "aglod wake %g trace %.3f"
constexpr game::StrImm alert {73635}; // "alert"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm brought_into_his_view_timed_out {73665}; // "brought into his view (timed out)"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fighting {73636}; // "fighting"
constexpr game::StrImm hit {53771}; // "hit"
constexpr game::StrImm idle_seen {73634}; // "idle-seen"
constexpr game::StrImm idle_unseen {73633}; // "idle-unseen"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n128 {56062}; // "128"
constexpr game::StrImm out_of_his_view_its_pack {73666}; // "out of his view: its pack not placed (moved %g of %g fram..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm room_g_units_ahead_and_behind {73645}; // "room %g units ahead and behind him (a map with room: vrar..."
constexpr game::StrImm room_g_units_to_his_right {73664}; // "room %g units to his right (a map with room: vrarena)"
constexpr game::StrImm run_with_vr_worn_backpack_lod {73662}; // "run with vr_worn_backpack_lod_near 128 (aglod_test.sh)"
constexpr game::StrImm seen {64121}; // "seen"
constexpr game::StrImm seen_its_pack_placed_from_the {73667}; // "seen: its pack placed from the first frame (moved %g unit..."
constexpr game::StrImm the_window_counted {73644}; // "the window counted"
constexpr game::StrImm think_lod_g_frames_g_dmg {73668}; // "think_lod %g frames %g dmg %g hits %g shots %g"
constexpr game::StrImm trial_1_attacking_within_4_s {73657}; // "trial 1: attacking within 4 s"
constexpr game::StrImm trial_g_alert_to_him_enemy {73655}; // "trial %g: alert to him (enemy %s, stealth state %g, shots..."
constexpr game::StrImm trial_g_posed_every_frame_since {73658}; // "trial %g: posed every frame since (%g of %g)"
constexpr game::StrImm trial_g_posed_the_frame_it {73648}; // "trial %g: posed the frame it was %s"
constexpr game::StrImm trial_g_unseen_posed_g_times {73647}; // "trial %g: unseen, posed %g times in 64 frames (%g)"
constexpr game::StrImm vr_agrunt_pose_lod_near {51338}; // "vr_agrunt_pose_lod_near"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_lod_test.qc:20
void ArrayGet_aglod_cost (float __indexg)
{
	QCPP_ENTERF (25120);
	// float aglod_cost[5];  // the window's thinks by state
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::aglod_cost);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::aglod_cost + 1);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::aglod_cost + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::aglod_cost + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::aglod_cost + 4);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (g::aglod_cost + 4);
	return;
}

// vr_armedgrunt_lod_test.qc:20
void ArraySet_aglod_cost (float indexs___, float value___)
{
	QCPP_ENTERF (25121);
	// float aglod_cost[5];  // the window's thinks by state
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 5.0f))
		{
			if (indexs___ < 3.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->aglod_cost[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->aglod_cost[1] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 3.0f)
			{
				G->aglod_cost[2] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 4.0f)
			{
				G->aglod_cost[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->aglod_cost[4] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_lod_test.qc:21
void ArrayGet_aglod_count (float __indexg)
{
	QCPP_ENTERF (25122);
	// float aglod_count[5]; // its grunt-frames by state
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::aglod_count);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::aglod_count + 1);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::aglod_count + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::aglod_count + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::aglod_count + 4);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (g::aglod_count + 4);
	return;
}

// vr_armedgrunt_lod_test.qc:21
void ArraySet_aglod_count (float indexs___, float value___)
{
	QCPP_ENTERF (25123);
	// float aglod_count[5]; // its grunt-frames by state
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 5.0f))
		{
			if (indexs___ < 3.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->aglod_count[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->aglod_count[1] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 3.0f)
			{
				G->aglod_count[2] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 4.0f)
			{
				G->aglod_count[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->aglod_count[4] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_armedgrunt_lod_test.qc:25
Str VR_AGLOD_Name (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLOD_Name);
	// if(s == 0) { return "idle-unseen"; }
	if (s == 0.0f)
	{
		return qstr::idle_unseen;
	}
	// if(s == 1) { return "idle-seen"; }
	if (s == 1.0f)
	{
		return qstr::idle_seen;
	}
	// if(s == 2) { return "alert"; }
	if (s == 2.0f)
	{
		return qstr::alert;
	}
	// if(s == 3) { return "fighting"; }
	if (s == 3.0f)
	{
		return qstr::fighting;
	}
	// return "dead";
	return qstr::dead;
}

// vr_armedgrunt_lod_test.qc:35
Ent VR_AGLOD_Grunt (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLOD_Grunt);
	float t0, t1;
	int o;
	// if(e.vr_ag && (e.flags & FL_MONSTER))
	t0 = E (e)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		// return e;
		return e;
	}
	// entity o = e.owner;
	o = E (e)->owner.ofs ();
	// if(o && o.vr_ag && (o.flags & FL_MONSTER))
	if ((QF (o) && E (o)->vr_ag) && (float)((int)E (o)->flags & (int)G->FL_MONSTER_))
	{
		// return o;
		return Ent (o);
	}
	// return world;
	return G->world;
}

// vr_armedgrunt_lod_test.qc:49
float VR_AGLOD_State (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLOD_State);
	float sees, ternary, ternary_77503, t0;
	// if(g.health <= 0)
	if (E (g_)->health <= 0.0f)
	{
		// return 4;
		return 4.0f;
	}
	// if(g.enemy)
	if (E (g_)->enemy)
	{
		// entity keep = self;
		// self = g;
		{
			const SelfScope selfScope (g_);
			// float sees = visible(g.enemy);
			sees = qc::visible (game::self (), E (g_)->enemy);
			// self = keep;
		}
		// return sees ? 3 : 2;
		if (sees != 0.0f)
		{
			ternary = 3.0f;
			return ternary;
		}
		ternary = 2.0f;
		return ternary;
	}
	// return unseenfar(g, cvar_hget(cvarh_vr_agrunt_pose_lod_near)) ? 0 : 1;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_near);
	t0 = bi::unseenfar (g_, F (OFS_RETURN)) != 0.0f;
	if (QI (t0))
	{
		ternary_77503 = 0.0f;
		return ternary_77503;
	}
	ternary_77503 = 1.0f;
	return ternary_77503;
}

// vr_armedgrunt_lod_test.qc:67
void VR_AGLOD_Tally ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLOD_Tally);
	float c, s, t0;
	int e, g_;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float c = thinkruns(e, TRUE);
		c = bi::thinkruns (Ent (e), G->TRUE_);
		// entity g = VR_AGLOD_Grunt(e);
		g_ = qc::VR_AGLOD_Grunt (Ent (e)).ofs ();
		// if(g)
		if (g_)
		{
			// float s = VR_AGLOD_State(g);
			s = qc::VR_AGLOD_State (Ent (g_));
			// aglod_cost[s] = aglod_cost[s] + c;
			t0 = (qc::ArrayGet_aglod_cost (s), F (OFS_RETURN)) + c;
			qc::ArraySet_aglod_cost (s, t0);
			// if(g == e)
			if (g_ == e)
			{
				// aglod_count[s] = aglod_count[s] + 1;
				t0 = (qc::ArrayGet_aglod_count (s), F (OFS_RETURN)) + 1.0f;
				qc::ArraySet_aglod_count (s, t0);
			}
			// else
			// aglod_other = aglod_other + c;
		}
		else
		{
			G->aglod_other = G->aglod_other + c;
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// };
}

// vr_armedgrunt_lod_test.qc:91
void VR_AGLOD_Frame (float t)
{
	QCPP_ENTERF (21168);
	float s, all, ternary, t0, t1, t2;
	int p, keep, g_;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(aglod_step == 0)
	if (G->aglod_step == 0.0f)
	{
		// if(t == 227)
		if (t == 227.0f)
		{
			// entity keep = self;
			keep = G->self.ofs ();
			// entity g = nextent(world);
			g_ = bi::nextent (G->world).ofs ();
			// while(g)
			for (;;)
			{
				QCPP_LOOP ();
				if (!g_)
					break;
				// if(g.vr_ag && (g.flags & FL_MONSTER) && g.health > 0 && !g.enemy)
				t0 = E (g_)->vr_ag;
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = (float)((int)E (g_)->flags & (int)G->FL_MONSTER_);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (g_)->health > 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = QCPP_ENOT (E (g_)->enemy);
				}
				if (t0 && t1)
				{
					// self = g;
					G->self = Ent (g_);
					// g.enemy = p;
					QSETI (g_, fld::enemy, 735243, p);
					// FoundTarget();
					qc::FoundTarget (game::self ());
				}
				// g = nextent(g);
				g_ = bi::nextent (Ent (g_)).ofs ();
			}
			// }
			// self = keep;
			G->self = Ent (keep);
		}
		// for(s = 0; s < 5; s++)
		s = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(s < 5.0f))
				break;
			// aglod_cost[s] = 0;
			qc::ArraySet_aglod_cost (s, 0.0f);
			// aglod_count[s] = 0;
			qc::ArraySet_aglod_count (s, 0.0f);
			// }
			s = s + 1.0f;
		}
		// aglod_other = 0;
		G->aglod_other = 0.0f;
		// aglod_frames = 0;
		G->aglod_frames = 0.0f;
		// VR_AGLOD_Tally(); // (zeroes the counts: the window starts now)
		qc::VR_AGLOD_Tally ();
		// for(s = 0; s < 5; s++)
		s = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(s < 5.0f))
				break;
			// aglod_cost[s] = 0;
			qc::ArraySet_aglod_cost (s, 0.0f);
			// aglod_count[s] = 0;
			qc::ArraySet_aglod_count (s, 0.0f);
			// }
			s = s + 1.0f;
		}
		// aglod_other = 0;
		G->aglod_other = 0.0f;
		// aglod_step = 1;
		G->aglod_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// VR_AGLOD_Tally();
	qc::VR_AGLOD_Tally ();
	// aglod_frames = aglod_frames + 1;
	G->aglod_frames = G->aglod_frames + 1.0f;
	// if(aglod_frames < AGLOD_FRAMES)
	if (G->aglod_frames < G->ad_ART_JUMPHEIGHT)
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float all = aglod_other;
	all = G->aglod_other;
	// for(s = 0; s < 5; s++)
	s = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(s < 5.0f))
			break;
		// all = all + aglod_cost[s];
		all = all + (qc::ArrayGet_aglod_cost (s), F (OFS_RETURN));
		// VR_AGT_Print(sprintf("aglod %s grunts %.1f think/grunt/frame %.2f think/frame %.1f", VR_AGLOD_Name(s),
		I (OFS_RETURN) = qc::VR_AGLOD_Name (s).id ();
		// aglod_count[s] / aglod_frames, aglod_count[s] ? aglod_cost[s] / aglod_count[s] : 0, aglod_cost[s] / aglod_frames));
		t0 = F (OFS_RETURN);
		qc::ArrayGet_aglod_count (s);
		t1 = F (OFS_RETURN) / G->aglod_frames;
		t2 = (qc::ArrayGet_aglod_count (s), F (OFS_RETURN)) != 0.0f;
		if (QI (t2))
		{
			qc::ArrayGet_aglod_cost (s);
			t2 = F (OFS_RETURN);
			ternary = t2 / (qc::ArrayGet_aglod_count (s), F (OFS_RETURN));
		}
		else
		{
			ternary = 0.0f;
		}
		qc::ArrayGet_aglod_cost (s);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::aglod_s_grunts_1f_think_grunt, t0, t1, ternary, F (OFS_RETURN) / G->aglod_frames).bits ())));
		// }
		s = s + 1.0f;
	}
	// VR_AGT_Print(sprintf("aglod others think/frame %.1f", aglod_other / aglod_frames));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::aglod_others_think_frame_1f, G->aglod_other / G->aglod_frames).bits ())));
	// VR_AGT_Print(sprintf("aglod all thinks count/frame %.1f (%s, %g frames)", all / aglod_frames, mapname, aglod_frames));
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::aglod_all_thinks_count_frame_1f, all / G->aglod_frames, G->mapname, G->aglod_frames).bits ())));
	// VR_AGT_Check("the window counted", aglod_frames == AGLOD_FRAMES);
	qc::VR_AGT_Check (qstr::the_window_counted, float (G->aglod_frames == G->ad_ART_JUMPHEIGHT));
	// aglod_step = 0;
	G->aglod_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_lod_test.qc:168
void VR_AGLOD_WakeFrame ()
{
	QCPP_ENTERF (21169);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t3 = F (87719); // (read before written on a path: the VM's slot)
	float room, ternary, ternary_77504, thinkEvery, want, kf, s, k, t0;
	int t2 = I (87718); // (read before written on a path: the VM's slot)
	int p, g_, ternary_77503, ternary_77508;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(aglod_step == 0)
	if (G->aglod_step == 0.0f)
	{
		// if(aglod_trial >= AGLOD_TRIALS)
		if (G->aglod_trial >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// cvar_set("vr_agrunt_pose_lod_near", ftos(aglod_keepnear));
			bi::cvar_set (qstr::vr_agrunt_pose_lod_near, Str (QI (bi::ftos (G->aglod_keepnear).bits ())));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			QSETF (p, fld::flags, 735361, t0);
			// aglod_trial = 0;
			G->aglod_trial = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(aglod_trial == 0)
		if (G->aglod_trial == 0.0f)
		{
			// aglod_keepnear = cvar_hget(cvarh_vr_agrunt_pose_lod_near);
			G->aglod_keepnear = qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_near);
			// cvar_set("vr_agrunt_pose_lod_near", "128");
			bi::cvar_set (qstr::vr_agrunt_pose_lod_near, qstr::n128);
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET; // (unheard, unseen behind him)
		QSETF (p, fld::flags, 735379, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// aglod_fw = v_forward;
		G->aglod_fw = G->v_forward;
		// aglod_fw_z = 0;
		G->aglod_fw.z = 0.0f;
		// aglod_fw = normalize(aglod_fw);
		G->aglod_fw = qbi::normalize (G->aglod_fw);
		// traceline(p.origin, p.origin - aglod_fw * (AGLOD_WAKE_DIST + 40), TRUE, p);
		bi::traceline (E (p)->origin, E (p)->origin - (G->aglod_fw * 440.0f), G->TRUE_, Ent (p));
		// float room = trace_fraction * (AGLOD_WAKE_DIST + 40);
		room = G->trace_fraction * 440.0f;
		// traceline(p.origin, p.origin + aglod_fw * (AGLOD_WAKE_DIST + 40), TRUE, p);
		bi::traceline (E (p)->origin, E (p)->origin + (G->aglod_fw * 440.0f), G->TRUE_, Ent (p));
		// if(room < AGLOD_WAKE_DIST + 30 || trace_fraction < 1)
		if ((room < 430.0f) || (G->trace_fraction < 1.0f))
		{
			// VR_AGT_Check(sprintf("room %g units ahead and behind him (a map with room: vrarena)", AGLOD_WAKE_DIST), FALSE);
			F (OFS_PARM0) = bi::sprintf (qstr::room_g_units_ahead_and_behind, G->GH_HOLD_SPEED_).bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (735414, 2, qct::VR_AGT_Check);
			// aglod_trial = AGLOD_TRIALS;
			G->aglod_trial = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// vr_agt_grunt = g = VR_AGT_Spawn(aglod_trial < 2 ? WID_SHOTGUN : -1, 64); // (2, 3: its fists)
		if (G->aglod_trial < 2.0f)
		{
			ternary = 4.0f;
		}
		else
		{
			ternary = -1.0f;
		}
		I (OFS_RETURN) = qc::VR_AGT_Spawn (ternary, 64.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// setorigin(g, p.origin - aglod_fw * AGLOD_WAKE_DIST);
		bi::setorigin (Ent (g_), E (p)->origin - (G->aglod_fw * G->GH_HOLD_SPEED_));
		// g.angles_y = vectoyaw(aglod_fw); // (its back to him: it faces the way he does)
		bi::vectoyaw (G->aglod_fw);
		QSETF (g_, fld::angles_y, 735435, F (OFS_RETURN));
		// aglod_t0 = time;
		G->aglod_t0 = G->time;
		// aglod_poses = 0;
		G->aglod_poses = 0.0f;
		// aglod_lastpose = -1;
		G->aglod_lastpose = -1.0f;
		// aglod_step = 1;
		G->aglod_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(aglod_step == 1)
	if (G->aglod_step == 1.0f)
	{
		// if(!g.takedamage || !(aglod_trial < 2 ? g.vr_ag_prop : g.vr_ag_poser) || time < aglod_t0 + 0.6)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			if (G->aglod_trial < 2.0f)
			{
				ternary_77503 = E (g_)->vr_ag_prop.ofs ();
			}
			else
			{
				ternary_77503 = E (g_)->vr_ag_poser.ofs ();
			}
			t1 = QCPP_ENOT (ternary_77503);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = G->time < (G->aglod_t0 + 0.600000024f);
		}
		if (t0 || t1)
		{
			// return; // (its spawn done)
			QCPP_LEAVE ();
			return;
		}
		// aglod_t0 = time;
		G->aglod_t0 = G->time;
		// aglod_poses = 0;
		G->aglod_poses = 0.0f;
		// aglod_lastpose = g.vr_agp_lod_pose;
		G->aglod_lastpose = E (g_)->vr_agp_lod_pose;
		// aglod_step = 2;
		G->aglod_step = 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(aglod_step == 2)
	if (G->aglod_step == 2.0f)
	{
		// if(g.vr_agp_lod_pose != aglod_lastpose)
		if (E (g_)->vr_agp_lod_pose != G->aglod_lastpose)
		{
			// aglod_poses = aglod_poses + 1;
			G->aglod_poses = G->aglod_poses + 1.0f;
			// aglod_lastpose = g.vr_agp_lod_pose;
			G->aglod_lastpose = E (g_)->vr_agp_lod_pose;
		}
		// if(time < aglod_t0 + 64 / 72 - 0.001)
		if (G->time < ((G->aglod_t0 + 0.888888896f) - 0.00100000005f))
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// aglod_every = floor(cvar_hget(cvarh_vr_agrunt_pose_lod_frames)); // (0 or 1: every frame, no LOD)
		G->aglod_every = qbi::floor (qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod_frames));
		// aglod_every = (cvar_hget(cvarh_vr_agrunt_pose_lod) && aglod_every >= 2) ? aglod_every : 1;
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_pose_lod);
		if (t0 && (G->aglod_every >= 2.0f))
		{
			ternary_77504 = G->aglod_every;
		}
		else
		{
			ternary_77504 = 1.0f;
		}
		G->aglod_every = ternary_77504;
		// float thinkEvery = floor(cvar_hget(cvarh_vr_agrunt_think_lod_frames));
		thinkEvery = qbi::floor (qbi::cvar_hget (G->cvarh_vr_agrunt_think_lod_frames));
		// if(cvar_hget(cvarh_vr_agrunt_think_lod) && thinkEvery > aglod_every && g.vr_ag_prop) // (armed: its weapon's think)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_think_lod);
		t0 = t0 && (thinkEvery > G->aglod_every);
		if (t0 && E (g_)->vr_ag_prop.bits ())
		{
			// aglod_every = thinkEvery;
			G->aglod_every = thinkEvery;
		}
		// float want = floor(64 / aglod_every);
		want = qbi::floor (64.0f / G->aglod_every);
		// VR_AGT_Check(sprintf("trial %g: unseen, posed %g times in 64 frames (%g)", aglod_trial, aglod_poses, want),
		bi::sprintf (qstr::trial_g_unseen_posed_g_times, G->aglod_trial, G->aglod_poses, want);
		// fabs(aglod_poses - want) <= 1 && g.enemy == world);
		t0 = F (OFS_RETURN);
		t1 = qbi::fabs (G->aglod_poses - want) <= 1.0f;
		if (QI (t1))
		{
			t2 = QI (E (g_)->enemy == G->world);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && QF (t2)));
		// if(aglod_trial == 0)
		if (G->aglod_trial == 0.0f)
		{
			// setorigin(g, p.origin + aglod_fw * AGLOD_WAKE_DIST);
			bi::setorigin (Ent (g_), E (p)->origin + (G->aglod_fw * G->GH_HOLD_SPEED_));
			// g.angles_y = vectoyaw(p.origin - g.origin);
			bi::vectoyaw (E (p)->origin - E (g_)->origin);
			QSETF (g_, fld::angles_y, 735539, F (OFS_RETURN));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			QSETF (p, fld::flags, 735545, t0);
			// else if(aglod_trial == 2)
		}
		else if (G->aglod_trial == 2.0f)
		{
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			QSETF (p, fld::flags, 735554, t0);
			// VR_Stealth_Noise(p.origin, 1000, p, STL_N_GUN); // (his shot's sound, heard behind him)
			qc::VR_Stealth_Noise (E (p)->origin, 1000.0f, Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
		}
		else
		{
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			QSETF (p, fld::flags, 735566, t0);
			// T_Damage(g, p, p, 1);
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), 1.0f);
			// aglod_wake = time;
		}
		G->aglod_wake = G->time;
		// aglod_attacked = 0;
		G->aglod_attacked = 0.0f;
		// aglod_hash = 0;
		G->aglod_hash = 0.0f;
		// aglod_game = 0;
		G->aglod_game = 0.0f;
		// aglod_poses = 0;
		G->aglod_poses = 0.0f;
		// aglod_react_e = -1;
		G->aglod_react_e = -1.0f;
		// aglod_react_p = -1;
		G->aglod_react_p = -1.0f;
		// aglod_step = 3;
		G->aglod_step = 3.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float kf = floor((time - aglod_wake) * 72 + 0.5);
	kf = qbi::floor (((G->time - G->aglod_wake) * 72.0f) + 0.5f);
	// if(aglod_react_e < 0 && g.enemy)
	if ((G->aglod_react_e < 0.0f) && E (g_)->enemy.bits ())
	{
		// aglod_react_e = kf;
		G->aglod_react_e = kf;
		// aglod_react_t = time - frametime;
		G->aglod_react_t = G->time - G->frametime;
	}
	// if(aglod_react_e >= 0 && aglod_react_p < 0 && g.vr_agp_lod_pose >= aglod_react_t - 0.0001)
	t1 = G->aglod_react_p < 0.0f;
	t0 = (G->aglod_react_e >= 0.0f) && t1;
	if (QI (t0))
	{
		t2 = QI (G->aglod_react_t - 9.99999975e-05f);
		t1 = E (g_)->vr_agp_lod_pose >= QF (t2);
	}
	if (t0 && t1)
	{
		// aglod_react_p = kf - aglod_react_e;
		G->aglod_react_p = kf - G->aglod_react_e;
	}
	// if(aglod_step == 3)
	if (G->aglod_step == 3.0f)
	{
		// if(aglod_trial != 2) // (the sound: heard in a later frame, its reaction's line)
		if (G->aglod_trial != 2.0f)
		{
			// VR_AGT_Check(sprintf("trial %g: posed the frame it was %s", aglod_trial, aglod_trial == 0 ? "seen" : "hit"),
			if (G->aglod_trial == 0.0f)
			{
				ternary_77508 = qstr::seen.id ();
			}
			else
			{
				ternary_77508 = qstr::hit.id ();
			}
			bi::sprintf (qstr::trial_g_posed_the_frame_it, G->aglod_trial, ternary_77508);
			// g.vr_agp_lod_pose == aglod_wake);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_agp_lod_pose == G->aglod_wake));
		}
		// aglod_step = 4;
		G->aglod_step = 4.0f;
	}
	// if(g.vr_agp_lod_pose >= time - frametime - 0.0001)
	if (E (g_)->vr_agp_lod_pose >= ((G->time - G->frametime) - 9.99999975e-05f))
	{
		// aglod_poses = aglod_poses + 1;
		G->aglod_poses = G->aglod_poses + 1.0f;
	}
	// if(g.vr_ag_act || g.vr_ag_shots > 0)
	t0 = E (g_)->vr_ag_act;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (g_)->vr_ag_shots > 0.0f;
	}
	if (t0 || t1)
	{
		// aglod_attacked = 1;
		G->aglod_attacked = 1.0f;
	}
	// float s = time - aglod_wake;
	s = G->time - G->aglod_wake;
	// if(s <= 3)
	if (s <= 3.0f)
	{
		// float k = floor(s * 72 + 0.5);
		k = qbi::floor ((s * 72.0f) + 0.5f);
		// aglod_game = aglod_game + (g.origin * '1 3 7' + g.frame * 11 + p.health * 19 + g.angles_y * 23 + g.stl_state * 29 +
		t0 = qdot (E (g_)->origin, glm::vec3 (1.0f, 3.0f, 7.0f)) + (E (g_)->frame * 11.0f);
		t0 = t0 + (E (p)->health * 19.0f);
		t0 = t0 + (E (g_)->angles.y * 23.0f);
		t0 = t0 + (E (g_)->stl_state * 29.0f);
		// g.vr_ag_shots * 31) * (1 + (k & 7));
		t0 = t0 + (E (g_)->vr_ag_shots * 31.0f);
		G->aglod_game = G->aglod_game + (t0 * (1.0f + (float)((int)k & (int)7.0f)));
		// aglod_hash = aglod_hash + (g.origin * '1 3 7' + g.frame * 11 + g.vr_ag_prop.origin * '5 13 17' + p.health * 19 +
		t0 = qdot (E (g_)->origin, glm::vec3 (1.0f, 3.0f, 7.0f)) + (E (g_)->frame * 11.0f);
		t0 = t0 + qdot (E (E (g_)->vr_ag_prop)->origin, glm::vec3 (5.0f, 13.0f, 17.0f));
		t0 = t0 + (E (p)->health * 19.0f);
		// g.angles_y * 23 + g.stl_state * 29) * (1 + (k & 7));
		t0 = t0 + (E (g_)->angles.y * 23.0f);
		t0 = t0 + (E (g_)->stl_state * 29.0f);
		G->aglod_hash = G->aglod_hash + (t0 * (1.0f + (float)((int)k & (int)7.0f)));
	}
	// if(s < 4)
	if (s < 4.0f)
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// VR_AGT_Check(sprintf("trial %g: alert to him (enemy %s, stealth state %g, shots %g, act %g)", aglod_trial, g.enemy.classname,
	// g.stl_state, g.vr_ag_shots, g.vr_ag_act), g.enemy == p || (aglod_trial == 2 && g.stl_state == STL_ALERT));
	bi::sprintf (qstr::trial_g_alert_to_him_enemy,
	             G->aglod_trial,
	             E (E (g_)->enemy)->classname.bits (),
	             E (g_)->stl_state,
	             E (g_)->vr_ag_shots,
	             E (g_)->vr_ag_act);
	t0 = E (g_)->enemy.ofs () == p;
	t1 = F (OFS_RETURN);
	if (!QI (t0))
	{
		t2 = QI (G->aglod_trial == 2.0f);
		if (t2)
		{
			t3 = E (g_)->stl_state == G->TRUE_;
		}
		t2 = QI (QF (t2) && t3);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 || QF (t2)));
	// VR_AGT_Print(sprintf("aglod react %g enemy %g pose %g", aglod_trial, aglod_react_e, aglod_react_p));
	qc::VR_AGT_Print (Str (
	    QI (bi::sprintf (qstr::aglod_react_g_enemy_g_pose, G->aglod_trial, G->aglod_react_e, G->aglod_react_p).bits ())));
	// if(aglod_trial == 1)
	if (G->aglod_trial == 1.0f)
	{
		// VR_AGT_Check("trial 1: attacking within 4 s", aglod_attacked); // (seen 400 units ahead it closes in first: its trace, the same in every run, says it fights as
		qc::VR_AGT_Check (qstr::trial_1_attacking_within_4_s, G->aglod_attacked);
	}
	// VR_AGT_Check(sprintf("trial %g: posed every frame since (%g of %g)", aglod_trial, aglod_poses, floor(4 * 72 + 0.5)),
	bi::sprintf (qstr::trial_g_posed_every_frame_since, G->aglod_trial, G->aglod_poses, 288.0f);
	// aglod_trial != 0 || aglod_poses >= floor(4 * 72 + 0.5) - 1); // (shot or heard: behind him, alert, posed as before: every other frame till it aims)
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->aglod_trial != 0.0f) || (G->aglod_poses >= 287.0f)));
	// VR_AGT_Print(sprintf("aglod wake %g trace %.3f", aglod_trial, aglod_hash));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::aglod_wake_g_trace_3f, G->aglod_trial, G->aglod_hash).bits ())));
	// VR_AGT_Print(sprintf("aglod wake %g game %.3f", aglod_trial, aglod_game));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::aglod_wake_g_game_3f, G->aglod_trial, G->aglod_game).bits ())));
	// aglod_trial = aglod_trial + 1;
	G->aglod_trial = G->aglod_trial + 1.0f;
	// aglod_step = 0;
	G->aglod_step = 0.0f;
	// };
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_lod_test.qc:346
void VR_AGLOD_PackEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLOD_PackEnd);
	float t0;
	// vr_agt_player.flags = vr_agt_player.flags - (vr_agt_player.flags & FL_NOTARGET);
	t0 = E (G->vr_agt_player)->flags - (float)((int)E (G->vr_agt_player)->flags & (int)G->VR_HANDGUARD_MAIN_);
	G->vr_agt_player.set (&qfields::flags, t0);
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// aglod_step = 0;
	G->aglod_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_lod_test.qc:355
glm::vec3 VR_AGLOD_PackAt (float ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLOD_PackAt);
	float t1;
	glm::vec3 at;
	// makevectors('0 1 0' * (vectoyaw(aglod_fw) - ang));
	t1 = bi::vectoyaw (G->aglod_fw) - ang;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * t1);
	// vector at = vr_agt_player.origin + v_forward * AGLOD_PK_DIST;
	at = E (G->vr_agt_player)->origin + (G->v_forward * G->GH_HOLD_SPEED_);
	// at_z = vr_agt_grunt.origin_z;
	at.z = E (G->vr_agt_grunt)->origin.z;
	// return at;
	return at;
}

// vr_armedgrunt_lod_test.qc:363
void VR_AGLOD_PackFrame ()
{
	QCPP_ENTERF (21172);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I (77506); // (read before written on a path: the VM's slot)
	int p, g_, pk;
	glm::vec3 at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity pk = g.vr_wp_pack;
	pk = E (g_)->vr_wp_pack.ofs ();
	// if(aglod_step == 0)
	if (G->aglod_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// if(cvar_hget(cvarh_vr_worn_backpack_lod_near) > AGLOD_PK_DIST - 50)
		t0 = qbi::cvar_hget (G->cvarh_vr_worn_backpack_lod_near) > 350.0f;
		if (QI (t0))
		{
			// VR_AGT_Check("run with vr_worn_backpack_lod_near 128 (aglod_test.sh)", FALSE);
			qc::VR_AGT_Check (qstr::run_with_vr_worn_backpack_lod, G->cVR_OffHand);
			// VR_AGLOD_PackEnd();
			qc::VR_AGLOD_PackEnd ();
			// return;
			QCPP_LEAVE ();
			return;
		}
		// p.flags = p.flags | FL_NOTARGET; // (it stands still)
		QSETF (p, fld::flags, 735788, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// makevectors(p.v_angle);
		bi::makevectors (E (p)->v_angle);
		// aglod_fw = v_forward;
		G->aglod_fw = G->v_forward;
		// aglod_fw_z = 0;
		G->aglod_fw.z = 0.0f;
		// aglod_fw = normalize(aglod_fw);
		G->aglod_fw = qbi::normalize (G->aglod_fw);
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 64);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 64.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// aglod_t0 = time;
		G->aglod_t0 = G->time;
		// aglod_step = 1;
		G->aglod_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(aglod_step == 1)
	if (G->aglod_step == 1.0f)
	{
		// if(time > aglod_t0 + 5)
		if (G->time > (G->aglod_t0 + 5.0f))
		{
			// VR_AGT_Check("a shotgun grunt wearing a pack (timed out)", FALSE);
			qc::VR_AGT_Check (qstr::a_shotgun_grunt_wearing_a_pack, G->cVR_OffHand);
			// VR_AGLOD_PackEnd();
			qc::VR_AGLOD_PackEnd ();
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(!g.takedamage || !pk || pk.vr_wp_state != VR_WP_WORN || pk.model == "" || time < aglod_t0 + 0.6)
		t1 = QI (QCPP_ENOT (pk));
		t0 = (!E (g_)->takedamage) || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (pk)->vr_wp_state != G->TRUE_);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (pk)->model, qstr::empty));
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (G->time < (G->aglod_t0 + 0.600000024f));
		}
		if (t0 || QF (t1))
		{
			// return; // (its spawn done, its pack on)
			QCPP_LEAVE ();
			return;
		}
		// aglod_pk_ang = 110;
		G->aglod_pk_ang = 110.0f;
		// vector at = VR_AGLOD_PackAt(aglod_pk_ang);
		at = qc::VR_AGLOD_PackAt (G->aglod_pk_ang);
		// traceline(p.origin, at, TRUE, p);
		bi::traceline (E (p)->origin, at, G->TRUE_, Ent (p));
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// VR_AGT_Check(sprintf("room %g units to his right (a map with room: vrarena)", AGLOD_PK_DIST), FALSE);
			F (OFS_PARM0) = bi::sprintf (qstr::room_g_units_to_his_right, G->GH_HOLD_SPEED_).bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (735849, 2, qct::VR_AGT_Check);
			// VR_AGLOD_PackEnd();
			qc::VR_AGLOD_PackEnd ();
			// return;
			QCPP_LEAVE ();
			return;
		}
		// setorigin(g, at);
		bi::setorigin (Ent (g_), at);
		// g.angles_y = vectoyaw(p.origin - g.origin);
		bi::vectoyaw (E (p)->origin - E (g_)->origin);
		QSETF (g_, fld::angles_y, 735859, F (OFS_RETURN));
		// aglod_frames = 0;
		G->aglod_frames = 0.0f;
		// aglod_pk_moved = 0;
		G->aglod_pk_moved = 0.0f;
		// aglod_pk_unseen = 0;
		G->aglod_pk_unseen = 0.0f;
		// aglod_step = 2;
		G->aglod_step = 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(aglod_step == 2)
	if (G->aglod_step == 2.0f)
	{
		// aglod_frames = aglod_frames + 1;
		G->aglod_frames = G->aglod_frames + 1.0f;
		// if(aglod_frames > 200)
		if (G->aglod_frames > 200.0f)
		{
			// VR_AGT_Check("brought into his view (timed out)", FALSE);
			qc::VR_AGT_Check (qstr::brought_into_his_view_timed_out, G->cVR_OffHand);
			// VR_AGLOD_PackEnd();
			qc::VR_AGLOD_PackEnd ();
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(aglod_frames > 1 && aglod_pk_unseen && vlen(pk.origin - aglod_pk_last) > 0.01)
		t0 = (G->aglod_frames > 1.0f) && G->aglod_pk_unseen;
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (E (pk)->origin - G->aglod_pk_last) > 0.00999999978f);
		}
		if (t0 && QF (t1))
		{
			// aglod_pk_moved = aglod_pk_moved + 1;
			G->aglod_pk_moved = G->aglod_pk_moved + 1.0f;
		}
		// aglod_pk_last = pk.origin;
		G->aglod_pk_last = E (pk)->origin;
		// aglod_pk_ang = aglod_pk_ang - 0.5; // (3.5 units at 400)
		G->aglod_pk_ang = G->aglod_pk_ang - 0.5f;
		// setorigin(g, VR_AGLOD_PackAt(aglod_pk_ang));
		bi::setorigin (Ent (g_), qc::VR_AGLOD_PackAt (G->aglod_pk_ang));
		// aglod_pk_unseen = unseenfar(g, 128);
		G->aglod_pk_unseen = bi::unseenfar (Ent (g_), 128.0f);
		// if(aglod_pk_unseen)
		if (G->aglod_pk_unseen != 0.0f)
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// aglod_pk_moved, aglod_frames - 1, aglod_pk_ang), aglod_pk_moved == 0 && aglod_frames > 10);
		bi::sprintf (qstr::out_of_his_view_its_pack, G->aglod_pk_moved, G->aglod_frames - 1.0f, G->aglod_pk_ang);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->aglod_pk_moved == 0.0f) && (G->aglod_frames > 10.0f)));
		// aglod_step = 3;
		G->aglod_step = 3.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(aglod_step == 3)
	if (G->aglod_step == 3.0f)
	{
		// aglod_step = 4; // (its pack's think after this frame's: placed by the next)
		G->aglod_step = 4.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// vlen(pk.origin - aglod_pk_last), vlen(pk.origin - g.origin)), vlen(pk.origin - aglod_pk_last) > 1 &&
	t0 = qbi::vlen (E (pk)->origin - G->aglod_pk_last);
	F (OFS_RETURN) = qbi::vlen (E (pk)->origin - E (g_)->origin);
	bi::sprintf (qstr::seen_its_pack_placed_from_the, t0, F (OFS_RETURN));
	t0 = F (OFS_RETURN);
	t1 = QI (qbi::vlen (E (pk)->origin - G->aglod_pk_last) > 1.0f);
	if (t1)
	{
		// vlen(pk.origin - g.origin) < 64);
		t2 = qbi::vlen (E (pk)->origin - E (g_)->origin) < 64.0f;
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (QF (t1) && t2));
	// VR_AGLOD_PackEnd();
	qc::VR_AGLOD_PackEnd ();
	// };
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_lod_test.qc:466
void VR_AGLOD_CensusFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGLOD_CensusFrame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float want, h, n, hunting, dmin, t0;
	int p, e, head;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!aglodc_start)
	if (!QI (G->aglodc_start))
	{
		// aglodc_start = time;
		G->aglodc_start = G->time;
		// aglodc_hits = 0;
		G->aglodc_hits = 0.0f;
		// aglodc_shots = 0;
		G->aglodc_shots = 0.0f;
		// aglodc_kills = 0;
		G->aglodc_kills = 0.0f;
		// aglodc_frames = 0;
		G->aglodc_frames = 0.0f;
		// aglodc_skips0 = vr_aglod_skips;
		G->aglodc_skips0 = G->vr_aglod_skips;
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// p.health = 100000;
		Ent (p).set (&qfields::health, 100000.0f);
		// p.armorvalue = 0;
		Ent (p).set (&qfields::armorvalue, 0.0f);
		// aglodc_hp = p.health;
		G->aglodc_hp = E (p)->health;
		// return;
		return;
	}
	// aglodc_frames = aglodc_frames + 1;
	G->aglodc_frames = G->aglodc_frames + 1.0f;
	// if(p.health < aglodc_hp)
	if (E (p)->health < G->aglodc_hp)
	{
		// aglodc_hits = aglodc_hits + 1;
		G->aglodc_hits = G->aglodc_hits + 1.0f;
	}
	// aglodc_hp = p.health;
	G->aglodc_hp = E (p)->health;
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.flags & FL_MONSTER)
		if ((float)((int)E (e)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if(e.vr_ag_shots > e.vr_aglodc_shots)
			if (E (e)->vr_ag_shots > E (e)->vr_aglodc_shots)
			{
				// aglodc_shots = aglodc_shots + (e.vr_ag_shots - e.vr_aglodc_shots);
				G->aglodc_shots = G->aglodc_shots + (E (e)->vr_ag_shots - E (e)->vr_aglodc_shots);
			}
			// e.vr_aglodc_shots = e.vr_ag_shots;
			t1 = QF (QCPP_ADDRESS (e, fld::vr_aglodc_shots, 735995));
			QCPP_STOREP (QI (t1), QI (E (e)->vr_ag_shots));
			// if(e.health <= 0 && !e.vr_aglodc_dead)
			t0 = E (e)->health <= 0.0f;
			if (QI (t0))
			{
				t1 = !E (e)->vr_aglodc_dead;
			}
			if (t0 && t1)
			{
				// e.vr_aglodc_dead = 1;
				Ent (e).set (&qfields::vr_aglodc_dead, 1.0f);
				// aglodc_kills = aglodc_kills + 1;
				G->aglodc_kills = G->aglodc_kills + 1.0f;
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// float want = AGLODC_FRAMES;
	want = G->VR_RT_GIVEUP_;
	// if(aglodc_frames < want)
	if (G->aglodc_frames < want)
	{
		// return;
		return;
	}
	// float h = p.health * 19;
	h = E (p)->health * 19.0f;
	// float n = 0;
	n = 0.0f;
	// float hunting = 0;
	hunting = 0.0f;
	// float dmin = 100000;
	dmin = 100000.0f;
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.flags & FL_MONSTER)
		if ((float)((int)E (e)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// n = n + 1;
			n = n + 1.0f;
			// if(e.health > 0 && e.enemy == p)
			if (E (e)->health > 0.0f && E (e)->enemy.ofs () == p)
			{
				// hunting = hunting + 1;
				hunting = hunting + 1.0f;
				// dmin = min(dmin, vlen(e.origin - p.origin));
				dmin = qbi::min_ (dmin, qbi::vlen (E (e)->origin - E (p)->origin));
			}
			// h = h + (e.origin * '1 3 7' + e.health * 11 + e.frame * 13 + (e.enemy.origin * '1 1 1') * 17) * (1 + (n & 7));
			t0 = qdot (E (e)->origin, glm::vec3 (1.0f, 3.0f, 7.0f)) + (E (e)->health * 11.0f);
			t0 = t0 + (E (e)->frame * 13.0f);
			t0 = t0 + (qdot (E (E (e)->enemy)->origin, glm::vec3 (1.0f, 1.0f, 1.0f)) * 17.0f);
			t1 = 1.0f + (float)((int)n & (int)7.0f);
			h = h + (t0 * t1);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// string head = sprintf("think_lod %g frames %g dmg %g hits %g shots %g", cvar_hget(cvarh_vr_agrunt_think_lod),
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_think_lod);
	// aglodc_frames, 100000 - p.health, aglodc_hits, aglodc_shots);
	head = bi::sprintf (qstr::think_lod_g_frames_g_dmg,
	                    F (OFS_RETURN),
	                    G->aglodc_frames,
	                    100000.0f - E (p)->health,
	                    G->aglodc_hits,
	                    G->aglodc_shots)
	           .id ();
	// vr_aglod_skips - aglodc_skips0, n, h));
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::aglod_census_s_kills_g_skips, head, G->aglodc_kills, G->vr_aglod_skips - G->aglodc_skips0, n, h)
	        .bits ())));
	// p.flags));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::aglod_census_hunting_g_of_them, hunting, dmin, E (p)->flags).bits ())));
	// aglodc_start = 0;
	G->aglodc_start = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_aglod_cost ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_aglod_cost (F (OFS_PARM0));
}
void ArraySet_aglod_cost ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_aglod_cost (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_aglod_count ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_aglod_count (F (OFS_PARM0));
}
void ArraySet_aglod_count ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_aglod_count (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGLOD_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGLOD_Name (F (OFS_PARM0)).id ();
}
void VR_AGLOD_Grunt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGLOD_Grunt (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AGLOD_State ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGLOD_State (Ent (I (OFS_PARM0)));
}
void VR_AGLOD_Tally ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGLOD_Tally ();
	QCPP_DONEG ();
}
void VR_AGLOD_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGLOD_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGLOD_WakeFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGLOD_WakeFrame ();
	QCPP_DONEG ();
}
void VR_AGLOD_PackEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGLOD_PackEnd ();
	QCPP_DONEG ();
}
void VR_AGLOD_PackAt ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGLOD_PackAt (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGLOD_PackFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGLOD_PackFrame ();
	QCPP_DONEG ();
}
void VR_AGLOD_CensusFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGLOD_CensusFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
