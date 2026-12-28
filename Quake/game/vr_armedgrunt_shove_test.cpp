// vr_armedgrunt_shove_test.cpp -- the game code of QuakeC's vr_armedgrunt_shove_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedgrunt_shove_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
constexpr int fixangle = 69;
constexpr int vr_eshove_speed = 2075;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGSH_Wid = 21599;
constexpr int VR_AGSH_Name = 21600;
constexpr int VR_AGSH_CheckKeys = 21601;
constexpr int VR_AGSH_Hold = 21602;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agtest_shove_s_eyeshot_held_at {75224}; // "agtest: shove %s: eyeshot, held at its push key, %s\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_laser_rifle {75208}; // "enforcer, laser rifle"
constexpr game::StrImm front {72483}; // "front"
constexpr game::StrImm grunt_axe {75202}; // "grunt, axe"
constexpr game::StrImm grunt_chainsaw {75204}; // "grunt, chainsaw"
constexpr game::StrImm grunt_fists {75206}; // "grunt, fists"
constexpr game::StrImm grunt_nail_pistol {75200}; // "grunt, nail pistol"
constexpr game::StrImm grunt_rocket_launcher {75207}; // "grunt, rocket launcher"
constexpr game::StrImm grunt_shotgun {75199}; // "grunt, shotgun"
constexpr game::StrImm grunt_super_axe {75203}; // "grunt, super axe"
constexpr game::StrImm grunt_two_crowbars {75205}; // "grunt, two crowbars"
constexpr game::StrImm grunt_two_nail_pistols {75201}; // "grunt, two nail pistols"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm shove_debug_act_g_frame_g {75214}; // "shove debug: act %g frame %g near %g next %g enemy %s tim..."
constexpr game::StrImm shove_s_it_starts_its_shove {75213}; // "shove %s: it starts its shove %.2f s after you stopped (%..."
constexpr game::StrImm shove_s_its_monster_gone {75211}; // "shove %s: its monster gone:"
constexpr game::StrImm shove_s_over_at_3f_s {75219}; // "shove %s: over at %.3f s (its %.2f s; its frames' think e..."
constexpr game::StrImm shove_s_push_keys_as_specified {75210}; // "shove %s: push keys as specified:"
constexpr game::StrImm shove_s_push_keys_off_hand {75209}; // "shove %s: push keys: off hand %g, right place %v turn %v,..."
constexpr game::StrImm shove_s_the_push_at_its {75220}; // "shove %s: the push at its push phase's end (%.3f s, due %..."
constexpr game::StrImm shove_s_the_push_landed_at {75217}; // "shove %s: the push landed at %.3f s (its push phase ends ..."
constexpr game::StrImm shove_s_the_push_moved_you {75221}; // "shove %s: the push moved you (%.0f units/s):"
constexpr game::StrImm shove_s_timed_out_no_shove {75215}; // "shove %s: timed out (no shove in 10 s; act %g):"
constexpr game::StrImm shove_s_wind_up_over_at {75216}; // "shove %s: wind-up over at %.3f s (its %.2f), the push begins"
constexpr game::StrImm shove_s_you_stand_0f_units {75212}; // "shove %s: you stand %.0f units from it at %.2f s"
constexpr game::StrImm shove_s_your_speed_the_frame {75218}; // "shove %s: your speed the frame after %.0f units/s"
constexpr game::StrImm side {72482}; // "side"
constexpr game::StrImm vr_agrunt_shove {51423}; // "vr_agrunt_shove"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm vr_eyeshot {72741}; // "vr_eyeshot"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_shove_test.qc:31
float VR_AGSH_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGSH_Wid);
	if (c == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if ((c == 1.0f) || (c == 2.0f))
	{
		return WID_NAILPISTOL;
	}
	if (c == 3.0f)
	{
		return WID_AXE;
	}
	// if(c == 5) { return WID_SUPERAXE; }
	if (c == 5.0f)
	{
		return 18.0f;
	}
	if (c == 6.0f)
	{
		return WID_CHAINSAW;
	}
	if (c == 7.0f)
	{
		return WID_CROWBAR;
	}
	if (c == 8.0f)
	{
		return -1.0f;
	}
	if (c == 9.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	return WID_ENFRIFLE;
}

// vr_armedgrunt_shove_test.qc:43
Str VR_AGSH_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSH_Name);
	if (c == 0.0f)
	{
		return qstr::grunt_shotgun;
	}
	if (c == 1.0f)
	{
		return qstr::grunt_nail_pistol;
	}
	if (c == 2.0f)
	{
		return qstr::grunt_two_nail_pistols;
	}
	if (c == 3.0f)
	{
		return qstr::grunt_axe;
	}
	if (c == 5.0f)
	{
		return qstr::grunt_super_axe;
	}
	if (c == 6.0f)
	{
		return qstr::grunt_chainsaw;
	}
	if (c == 7.0f)
	{
		return qstr::grunt_two_crowbars;
	}
	if (c == 8.0f)
	{
		return qstr::grunt_fists;
	}
	if (c == 9.0f)
	{
		return qstr::grunt_rocket_launcher;
	}
	return qstr::enforcer_laser_rifle;
}

// vr_armedgrunt_shove_test.qc:58
void VR_AGSH_CheckKeys (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSH_CheckKeys);
	float ok;
	int p = E (g_)->vr_ag_prop.ofs ();
	qc::VR_AGK_Keys (g_, Ent (p));
	int t90 = qc::VR_AGSH_Name (c).id ();
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::shove_s_push_keys_off_hand, QF (t90), G->vr_agk_mode, G->vr_agk_rp, G->vr_agk_rr, G->vr_agk_lp, G->vr_agk_lr, G->vr_agk_t)
	        .bits ())));
	// vector own = weapondrawnpose(world, g.vr_ag_kind * VR_AGK_KIND + VR_AGK_Class(g, p) * 1000 + 201, 11);
	float t0 = E (g_)->vr_ag_kind * 100000.0f;
	float t2 = qc::VR_AGK_Class (g_, Ent (p)) * 1000.0f;
	glm::vec3 own = bi::weapondrawnpose (G->world, (t0 + t2) + 201.0f, 11.0f);
	if ((c == 0.0f) || (c == 4.0f))
	{
		ok = (G->vr_agk_mode == VR_AGK_OFF_GUN) && (G->vr_agk_rr.z > 60.0f) && (own.x > 4.0f);
	}
	else
	{
		switch (qcpp_case (c))
		{
			case 1:
				ok = (G->vr_agk_mode == VR_AGK_OFF_FREE) && (G->vr_agk_lp.x > 10.0f) && (G->vr_agk_lp.z > 10.0f) &&
				     (own.x < 0.0f);
				break;
			case 2:
				ok = qbi::vlen (G->vr_agk_rr) > 90.0f && qbi::vlen (G->vr_agk_lr) > 90.0f && (G->vr_agk_rp.x > 4.0f) &&
				     (G->vr_agk_lp.x > 4.0f);
				break;
			case 3:
				ok = (G->vr_agk_lp.x > 8.0f) && (own.x < 0.0f);
				// (the other classes, scratch2 1: the eyeshots, and the torso's lean below)
				break;
			default:
				ok = 1.0f;
				break;
		}
	}
	int t91 = qc::VR_AGSH_Name (c).id ();
	t0 = bi::sprintf (qstr::shove_s_push_keys_as_specified, QF (t91)).bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float (ok && (G->vr_agk_t.y > 5.0f)));
	G->vr_agk_on = 0.0f;
}

// vr_armedgrunt_shove_test.qc:96
void VR_AGSH_Hold (Ent g_, float yaw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSH_Hold);
	int pl = G->vr_agt_player.ofs ();
	g_.set (&qfields::nextthink, G->time + 1.0f);
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::enemy, Ent (pl));
	g_.set (&qfields::vr_ag_act, qk::VR_AGP_SHOVE);
	qc::VR_AGP_Times (g_);
	g_.set (&qfields::vr_ag_act_at, ((G->time - G->vr_agp_tw) - G->vr_agp_ts) - 0.000500000024f);
	g_.set (&qfields::vr_ag_act_hit, 2.0f);
	g_.set (&qfields::vr_ag_act_tick, G->time);
	g_.set (&qfields::frame, qc::VR_AM_StandFrame (g_, 0.0f));
	QSETF (g_, fld::angles_y, 767478, (bi::vectoyaw (E (pl)->origin - E (g_)->origin) + yaw) + 0.00999999978f);
	qc::VR_AGP_ShoveAim (g_);
}

// vr_armedgrunt_shove_test.qc:112
void VR_AGSH_Frame ()
{
	QCPP_ENTERF (21603);
	float t3 = F (87733); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 v0;
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_agsh_case;
	if (((G->vr_agsh_step == 0.0f) && (c == 0.0f)) && qbi::cvar_hget (G->cvarh_scratch2))
	{
		// (scratch2 1: the other classes)
		G->vr_agsh_case = qk::VR_AGSH_N;
		c = G->vr_agsh_case;
		G->vr_agsh_home = E (pl)->origin;
		G->vr_agsh_yaw = E (pl)->angles.y;
		G->vr_agsh_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_shove);
		bi::cvar_set (qstr::vr_agrunt_shove, qstr::n2);
	}
	else
	{
		if ((G->vr_agsh_step == 0.0f) && (c == 0.0f))
		{
			G->vr_agsh_home = E (pl)->origin;
			G->vr_agsh_yaw = E (pl)->angles.y;
			G->vr_agsh_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_shove);
			bi::cvar_set (qstr::vr_agrunt_shove, qstr::n2);
		}
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_agsh_yaw);
	// (the way you faced at the start)
	glm::vec3 fw = G->v_forward;
	float t0 = G->vr_agsh_step == 0.0f;
	if (QI (t0))
	{
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if (QF (g_) && t0 && (E (g_)->health > 0.0f))
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		qc::VR_AGT_ClearWeapons ();
		QSETF (pl, fld::angles_y, 767534, G->vr_agsh_yaw);
		QSETF (pl, fld::v_angle_y, 767536, G->vr_agsh_yaw);
		QSETF (pl, fld::fixangle, 767538, 1.0f);
		bi::setorigin (Ent (pl), G->vr_agsh_home);
		QSETV3 (pl, fld::velocity, 767543, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (pl, fld::vr_eshove_speed, 767545, 0.0f);
		int ternary = c == 4.0f ? qstr::n1.id () : qstr::n0.id ();
		// (vr_agrunt_test_kind asked for a kind past the ones this test goes through: that one alone)
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind) <= 3.0f)
		{
			bi::cvar_set (qstr::vr_agrunt_test_kind, Str (ternary));
		}
		G->vr_agt_weapon2 = c == 2.0f ? WID_NAILPISTOL : (c == 7.0f ? WID_CROWBAR : 0.0f);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGSH_Wid (c), 160.0f);
		G->vr_agt_weapon2 = 0.0f;
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		G->vr_agsh_at = G->time;
		G->vr_agsh_hitat = -1.0f;
		G->vr_agsh_ph = 0.0f;
		G->vr_agsh_step = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (QCPP_ENOT (g_) || (E (g_)->health <= 0.0f))
	{
		I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
		F (OFS_PARM0) = bi::sprintf (qstr::shove_s_its_monster_gone, F (OFS_RETURN)).bits ();
		F (OFS_PARM1) = 0.0f;
		QCPP_CALL (767593, 2, game::entry<qc::VR_AGT_Check>);
		G->vr_agsh_step = 9.0f;
	}
	glm::vec3 to = E (g_)->origin - E (pl)->origin;
	to.z = 0.0f;
	if ((G->vr_agsh_step == 1.0f) || (G->vr_agsh_step == 2.0f))
	{
		// (you face it as you follow it: the eyeshot as the push lands sees it)
		bi::vectoyaw (to);
		QSETF (pl, fld::angles_y, 767605, F (OFS_RETURN));
		QSETF (pl, fld::v_angle_y, 767608, E (pl)->angles.y);
		QSETF (pl, fld::fixangle, 767610, 1.0f);
	}
	if (G->vr_agsh_step == 1.0f)
	{
		if (qbi::vlen (to) > 36.0f)
		{
			bi::setorigin (Ent (pl), E (pl)->origin + (qbi::normalize (to) * qbi::min_ (3.0f, qbi::vlen (to) - 36.0f)));
			QCPP_LEAVE ();
			return;
		}
		t0 = qc::VR_AGSH_Name (c).bits ();
		qc::VR_AGT_Print (Str (
		    QI (bi::sprintf (qstr::shove_s_you_stand_0f_units, t0, qbi::vlen (to), G->time - G->vr_agsh_at).bits ())));
		G->vr_agsh_step = 2.0f;
		G->vr_agsh_at = G->time;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_agsh_step == 2.0f)
	{
		if ((qbi::vlen (to) > 36.0f) && (E (g_)->vr_ag_act != qk::VR_AGP_SHOVE))
		{
			// (it backs off to its fighting distance: you follow)
			v0 = E (pl)->origin;
			bi::setorigin (Ent (pl), v0 + (qbi::normalize (to) * qbi::min_ (3.0f, qbi::vlen (to) - 36.0f)));
		}
		if (E (g_)->vr_ag_act == qk::VR_AGP_SHOVE)
		{
			int t91 = qc::VR_AGSH_Name (c).id ();
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::shove_s_it_starts_its_shove, QF (t91), G->time - G->vr_agsh_at, qbi::vlen (to)).bits ())));
			qc::VR_AGP_Times (Ent (g_));
			G->vr_agsh_due = G->vr_agp_tw + G->vr_agp_ts;
			G->vr_agsh_wind = G->vr_agp_tw;
			G->vr_agsh_len = ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th) + G->vr_agp_tr;
			G->vr_agsh_step = 3.0f;
		}
		else
		{
			t0 = qbi::cvar_hget (G->cvarh_scratch1);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				F (OFS_RETURN) = qbi::floor ((G->time - G->vr_agsh_at) * 2.0f);
				F (OFS_PARM0) = ((G->time - G->vr_agsh_at) - G->frametime) * 2.0f;
				t1 = F (OFS_RETURN);
				QCPP_BUILTIN (767712, 1, 33); // floor
				t1 = t1 != F (OFS_RETURN);
			}
			if (t0 && t1)
			{
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::shove_debug_act_g_frame_g,
				                 E (g_)->vr_ag_act,
				                 E (g_)->frame,
				                 E (g_)->vr_eshove_near,
				                 E (g_)->vr_eshove_next,
				                 E (E (g_)->enemy)->classname.bits (),
				                 G->time)
				        .bits ())));
			}
			else
			{
				if ((G->time - G->vr_agsh_at) > 10.0f)
				{
					int t93 = qc::VR_AGSH_Name (c).id ();
					F (OFS_PARM0) = bi::sprintf (qstr::shove_s_timed_out_no_shove, QF (t93), E (g_)->vr_ag_act).bits ();
					F (OFS_PARM1) = 0.0f;
					QCPP_CALL (767739, 2, game::entry<qc::VR_AGT_Check>);
					G->vr_agsh_step = 9.0f;
					QCPP_LEAVE ();
					return;
				}
				QCPP_LEAVE ();
				return;
			}
		}
	}
	if (G->vr_agsh_step == 3.0f)
	{
		float s = G->time - E (g_)->vr_ag_act_at;
		float due = G->vr_agsh_due;
		if ((G->vr_agsh_ph < 1.0f) && (s >= G->vr_agsh_wind))
		{
			G->vr_agsh_ph = 1.0f;
			int t94 = qc::VR_AGSH_Name (c).id ();
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::shove_s_wind_up_over_at, QF (t94), s, G->vr_agsh_wind).bits ())));
		}
		if (G->vr_agsh_hitat < 0.0f && E (pl)->vr_eshove_speed > 0.0f)
		{
			G->vr_agsh_hitat = E (g_)->vr_ag_shove_s;
			G->vr_agsh_ph = 2.0f;
			// (your view as the push lands)
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
			int t95 = qc::VR_AGSH_Name (c).id ();
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::shove_s_the_push_landed_at, QF (t95), G->vr_agsh_hitat, due, E (pl)->vr_eshove_speed)
			        .bits ())));
			QCPP_LEAVE ();
			return;
		}
		if (G->vr_agsh_ph == 2.0f)
		{
			G->vr_agsh_ph = 3.0f;
			v0.x = E (pl)->velocity.x;
			v0.y = E (pl)->velocity.y;
			v0.z = 0.0f;
			G->vr_agsh_speed = qbi::vlen (v0);
			int t96 = qc::VR_AGSH_Name (c).id ();
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::shove_s_your_speed_the_frame, QF (t96), G->vr_agsh_speed).bits ())));
		}
		if (E (g_)->vr_ag_act == qk::VR_AGP_SHOVE)
		{
			QCPP_LEAVE ();
			return;
		}
		int t97 = qc::VR_AGSH_Name (c).id ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::shove_s_over_at_3f_s, QF (t97), s, G->vr_agsh_len).bits ())));
		I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
		bi::sprintf (qstr::shove_s_the_push_at_its, F (OFS_RETURN), G->vr_agsh_hitat, due);
		t0 = G->vr_agsh_hitat >= (due - 0.00200000009f);
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t3 = G->vr_agsh_hitat <= (due + 0.013888889f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t3));
		I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
		bi::sprintf (qstr::shove_s_the_push_moved_you, F (OFS_RETURN), G->vr_agsh_speed);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agsh_speed > 100.0f));
		// (as long as its phases by their multipliers and the difficulty, VR_AGP_Times, and at most the think it ends in;
		// 0.4 .. 0.68 s before the multipliers' defaults, 8360548338, made the shove 0.84 s)
		const bool asPlanned = s >= G->vr_agsh_len - 0.002f && s <= G->vr_agsh_len + 0.1f + 1.0f / 72.0f;
		qc::VR_AGT_Check (bi::sprintf (Str::engine ("shove %s: its length %.3f s (its phases' %.3f s, over at its next think):"),
		                               qc::VR_AGSH_Name (c),
		                               s,
		                               G->vr_agsh_len),
		                  float (asPlanned));
		bi::setorigin (Ent (pl), G->vr_agsh_home);
		QSETV3 (pl, fld::velocity, 767859, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (pl, fld::vr_eshove_speed, 767861, 0.0f);
		bi::setorigin (Ent (g_), G->vr_agsh_home + (fw * 64.0f));
		QSETF (pl, fld::angles_y, 767868, G->vr_agsh_yaw);
		QSETF (pl, fld::v_angle_y, 767870, G->vr_agsh_yaw);
		QSETF (pl, fld::fixangle, 767872, 1.0f);
		G->vr_agsh_frames = 0.0f;
		G->vr_agsh_step = 4.0f;
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_agsh_step == 4.0f) || (G->vr_agsh_step == 5.0f))
	{
		qc::VR_AGSH_Hold (Ent (g_), G->vr_agsh_step == 5.0f ? 90.0f : 0.0f);
		G->vr_agsh_frames = G->vr_agsh_frames + 1.0f;
		if ((G->vr_agsh_frames == 2.0f) && (G->vr_agsh_step == 4.0f))
		{
			qc::VR_AGSH_CheckKeys (Ent (g_), c);
		}
		if (G->vr_agsh_frames == 29.0f)
		{
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
			t1 = qc::VR_AGSH_Name (c).bits ();
			bi::dprint (bi::sprintf (qstr::agtest_shove_s_eyeshot_held_at,
			                         t1,
			                         G->vr_agsh_step == 5.0f ? qstr::side.id () : qstr::front.id ()));
		}
		if (G->vr_agsh_frames >= 31.0f)
		{
			G->vr_agsh_frames = 0.0f;
			G->vr_agsh_step = G->vr_agsh_step + 1.0f;
			if (G->vr_agsh_step == 6.0f)
			{
				G->vr_agsh_step = 9.0f;
			}
		}
		QCPP_LEAVE ();
		return;
	}
	t0 = G->vr_agsh_step == 9.0f;
	if (QI (t0))
	{
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if ((QF (g_) && t0) && E (g_)->health > 0.0f)
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		G->vr_agt_grunt = G->world;
		G->vr_agsh_case = G->vr_agsh_case + 1.0f;
		G->vr_agsh_step = 0.0f;
		if (G->vr_agsh_case >= (qk::VR_AGSH_N * (qbi::cvar_hget (G->cvarh_scratch2) != 0.0f ? 2.0f : 1.0f)))
		{
			G->vr_agsh_case = 0.0f;
			bi::cvar_set (qstr::vr_agrunt_shove, Str (QI (bi::ftos (G->vr_agsh_keep).bits ())));
			bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		}
	}
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
