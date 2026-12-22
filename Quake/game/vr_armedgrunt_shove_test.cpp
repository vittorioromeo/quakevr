// vr_armedgrunt_shove_test.cpp -- the game code of QuakeC's vr_armedgrunt_shove_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedgrunt_shove_test.h"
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
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
constexpr int fixangle = 69;
constexpr int vr_eshove_speed = 2075;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if(c == 0) { return WID_SHOTGUN; }
	if (c == 0.0f)
	{
		return 4.0f;
	}
	// if((c == 1) || (c == 2)) { return WID_NAILPISTOL; }
	if ((c == 1.0f) || (c == 2.0f))
	{
		return 29.0f;
	}
	// if(c == 3) { return WID_AXE; }
	if (c == 3.0f)
	{
		return 2.0f;
	}
	// if(c == 5) { return WID_SUPERAXE; }
	if (c == 5.0f)
	{
		return 18.0f;
	}
	// if(c == 6) { return WID_CHAINSAW; }
	if (c == 6.0f)
	{
		return 14.0f;
	}
	// if(c == 7) { return WID_CROWBAR; }
	if (c == 7.0f)
	{
		return 17.0f;
	}
	// if(c == 8) { return -1; }
	if (c == 8.0f)
	{
		return -1.0f;
	}
	// if(c == 9) { return WID_ROCKET_LAUNCHER; }
	if (c == 9.0f)
	{
		return 10.0f;
	}
	// return WID_ENFRIFLE;
	return 16.0f;
}

// vr_armedgrunt_shove_test.qc:43
Str VR_AGSH_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSH_Name);
	// if(c == 0) { return "grunt, shotgun"; }
	if (c == 0.0f)
	{
		return qstr::grunt_shotgun;
	}
	// if(c == 1) { return "grunt, nail pistol"; }
	if (c == 1.0f)
	{
		return qstr::grunt_nail_pistol;
	}
	// if(c == 2) { return "grunt, two nail pistols"; }
	if (c == 2.0f)
	{
		return qstr::grunt_two_nail_pistols;
	}
	// if(c == 3) { return "grunt, axe"; }
	if (c == 3.0f)
	{
		return qstr::grunt_axe;
	}
	// if(c == 5) { return "grunt, super axe"; }
	if (c == 5.0f)
	{
		return qstr::grunt_super_axe;
	}
	// if(c == 6) { return "grunt, chainsaw"; }
	if (c == 6.0f)
	{
		return qstr::grunt_chainsaw;
	}
	// if(c == 7) { return "grunt, two crowbars"; }
	if (c == 7.0f)
	{
		return qstr::grunt_two_crowbars;
	}
	// if(c == 8) { return "grunt, fists"; }
	if (c == 8.0f)
	{
		return qstr::grunt_fists;
	}
	// if(c == 9) { return "grunt, rocket launcher"; }
	if (c == 9.0f)
	{
		return qstr::grunt_rocket_launcher;
	}
	// return "enforcer, laser rifle";
	return qstr::enforcer_laser_rifle;
}

// vr_armedgrunt_shove_test.qc:58
void VR_AGSH_CheckKeys (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSH_CheckKeys);
	float ok, t0, t2;
	int p;
	glm::vec3 own;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// VR_AGK_Keys(g, p);
	qc::VR_AGK_Keys (g_, Ent (p));
	// VR_AGSH_Name(c), vr_agk_mode, vr_agk_rp, vr_agk_rr, vr_agk_lp, vr_agk_lr, vr_agk_t));
	I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::shove_s_push_keys_off_hand,
	                 F (OFS_RETURN),
	                 G->vr_agk_mode,
	                 G->vr_agk_rp,
	                 G->vr_agk_rr,
	                 G->vr_agk_lp,
	                 G->vr_agk_lr,
	                 G->vr_agk_t)
	        .bits ())));
	// vector own = weapondrawnpose(world, g.vr_ag_kind * VR_AGK_KIND + VR_AGK_Class(g, p) * 1000 + 201, 11);
	t0 = E (g_)->vr_ag_kind * 100000.0f;
	t2 = qc::VR_AGK_Class (g_, Ent (p)) * 1000.0f;
	own = bi::weapondrawnpose (G->world, (t0 + t2) + 201.0f, 11.0f);
	// if((c == 0) || (c == 4))
	t2 = c == 4.0f;
	if ((c == 0.0f) || t2)
	{
		// ok = ((vr_agk_mode == VR_AGK_OFF_GUN) && (vr_agk_rr_z > 60) && (own_x > 4));
		t0 = (G->vr_agk_mode == 1.0f) && (G->vr_agk_rr.z > 60.0f);
		ok = t0 && (own.x > 4.0f);
		// else if(c == 1)
	}
	else
	{
		switch (qcpp_case (c))
		{
			case 1:
				// ok = ((vr_agk_mode == VR_AGK_OFF_FREE) && (vr_agk_lp_x > 10) && (vr_agk_lp_z > 10) && (own_x < 0));
				t0 = (G->vr_agk_mode == 2.0f) && (G->vr_agk_lp.x > 10.0f);
				t0 = t0 && (G->vr_agk_lp.z > 10.0f);
				ok = t0 && (own.x < 0.0f);
				// else if(c == 2)
				break;
			case 2:
				// ok = ((vlen(vr_agk_rr) > 90) && (vlen(vr_agk_lr) > 90) && (vr_agk_rp_x > 4) && (vr_agk_lp_x > 4));
				t0 = qbi::vlen (G->vr_agk_rr) > 90.0f && qbi::vlen (G->vr_agk_lr) > 90.0f;
				t0 = t0 && (G->vr_agk_rp.x > 4.0f);
				ok = t0 && (G->vr_agk_lp.x > 4.0f);
				// else if(c == 3)
				break;
			case 3:
				// ok = ((vr_agk_lp_x > 8) && (own_x < 0));
				ok = (G->vr_agk_lp.x > 8.0f) && (own.x < 0.0f);
				// else
				// ok = TRUE; // (the other classes, scratch2 1: the eyeshots, and the torso's lean below)
				break;
			default:
				ok = G->TRUE_;
				// VR_AGT_Check(sprintf("shove %s: push keys as specified:", VR_AGSH_Name(c)), ok && (vr_agk_t_y > 5));
				break;
		}
	}
	I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
	t0 = bi::sprintf (qstr::shove_s_push_keys_as_specified, F (OFS_RETURN)).bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float (ok && (G->vr_agk_t.y > 5.0f)));
	// vr_agk_on = FALSE;
	G->vr_agk_on = G->cVR_OffHand;
	// };
}

// vr_armedgrunt_shove_test.qc:96
void VR_AGSH_Hold (Ent g_, float yaw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSH_Hold);
	float t0;
	int pl;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// g.nextthink = time + 1;
	g_.set (&qfields::nextthink, G->time + 1.0f);
	// g.velocity = '0 0 0';
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.enemy = pl;
	g_.set (&qfields::enemy, Ent (pl));
	// g.vr_ag_act = VR_AGP_SHOVE;
	g_.set (&qfields::vr_ag_act, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// VR_AGP_Times(g);
	qc::VR_AGP_Times (g_);
	// g.vr_ag_act_at = time - vr_agp_tw - vr_agp_ts - 0.0005;
	g_.set (&qfields::vr_ag_act_at, ((G->time - G->vr_agp_tw) - G->vr_agp_ts) - 0.000500000024f);
	// g.vr_ag_act_hit = 2;
	g_.set (&qfields::vr_ag_act_hit, 2.0f);
	// g.vr_ag_act_tick = time;
	g_.set (&qfields::vr_ag_act_tick, G->time);
	// g.frame = VR_AM_StandFrame(g, 0);
	g_.set (&qfields::frame, qc::VR_AM_StandFrame (g_, 0.0f));
	// g.angles_y = vectoyaw(pl.origin - g.origin) + yaw + 0.01;
	t0 = bi::vectoyaw (E (pl)->origin - E (g_)->origin) + yaw;
	QSETF (g_, fld::angles_y, 767478, t0 + 0.00999999978f);
	// VR_AGP_ShoveAim(g);
	qc::VR_AGP_ShoveAim (g_);
	// };
}

// vr_armedgrunt_shove_test.qc:112
void VR_AGSH_Frame ()
{
	QCPP_ENTERF (21603);
	float t3 = F (87733); // (read before written on a path: the VM's slot)
	float c, ternary_77506, ternary_77507, s, due, ternary_77513, ternary_77515, t0, t1;
	int pl, g_, ternary, ternary_77514;
	glm::vec3 fw, to, v0, v1;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_agsh_case;
	c = G->vr_agsh_case;
	// if((vr_agsh_step == 0) && (c == 0) && cvar_hget(cvarh_scratch2))
	t1 = c == 0.0f;
	if (((G->vr_agsh_step == 0.0f) && t1) && qbi::cvar_hget (G->cvarh_scratch2))
	{
		// vr_agsh_case = VR_AGSH_N; // (scratch2 1: the other classes)
		G->vr_agsh_case = G->AID_LAVA_NAILS_;
		// c = vr_agsh_case;
		c = G->vr_agsh_case;
		// vr_agsh_home = pl.origin;
		G->vr_agsh_home = E (pl)->origin;
		// vr_agsh_yaw = pl.angles_y;
		G->vr_agsh_yaw = E (pl)->angles.y;
		// vr_agsh_keep = cvar_hget(cvarh_vr_agrunt_shove);
		G->vr_agsh_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_shove);
		// cvar_set("vr_agrunt_shove", "2");
		bi::cvar_set (qstr::vr_agrunt_shove, qstr::n2);
		// else if((vr_agsh_step == 0) && (c == 0))
	}
	else
	{
		t1 = c == 0.0f;
		if ((G->vr_agsh_step == 0.0f) && t1)
		{
			// vr_agsh_home = pl.origin;
			G->vr_agsh_home = E (pl)->origin;
			// vr_agsh_yaw = pl.angles_y;
			G->vr_agsh_yaw = E (pl)->angles.y;
			// vr_agsh_keep = cvar_hget(cvarh_vr_agrunt_shove);
			G->vr_agsh_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_shove);
			// cvar_set("vr_agrunt_shove", "2");
			bi::cvar_set (qstr::vr_agrunt_shove, qstr::n2);
		}
		// makevectors([0, vr_agsh_yaw, 0]);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_agsh_yaw);
	// vector fw = v_forward; // (the way you faced at the start)
	fw = G->v_forward;
	// if(vr_agsh_step == 0)
	t0 = G->vr_agsh_step == 0.0f;
	if (QI (t0))
	{
		// if(g && g.classname != "" && g.health > 0) { VR_AGT_Remove(g); }
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		t0 = QF (g_) && t0;
		if (QI (t0))
		{
			t1 = E (g_)->health > 0.0f;
		}
		if (t0 && t1)
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// pl.angles_y = vr_agsh_yaw;
		QSETF (pl, fld::angles_y, 767534, G->vr_agsh_yaw);
		// pl.v_angle_y = vr_agsh_yaw;
		QSETF (pl, fld::v_angle_y, 767536, G->vr_agsh_yaw);
		// pl.fixangle = TRUE;
		QSETF (pl, fld::fixangle, 767538, G->TRUE_);
		// setorigin(pl, vr_agsh_home);
		bi::setorigin (Ent (pl), G->vr_agsh_home);
		// pl.velocity = '0 0 0';
		QSETV3 (pl, fld::velocity, 767543, glm::vec3 (0.0f, 0.0f, 0.0f));
		// pl.vr_eshove_speed = 0;
		QSETF (pl, fld::vr_eshove_speed, 767545, 0.0f);
		// cvar_set("vr_agrunt_test_kind", c == 4 ? "1" : "0");
		if (c == 4.0f)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		// (vr_agrunt_test_kind asked for a kind past the ones this test goes through: that one alone)
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind) <= 3.0f)
		{
			bi::cvar_set (qstr::vr_agrunt_test_kind, Str (ternary));
		}
		// vr_agt_weapon2 = (c == 2) ? WID_NAILPISTOL : ((c == 7) ? WID_CROWBAR : 0);
		if (c == 2.0f)
		{
			ternary_77506 = 29.0f;
		}
		else
		{
			if (c == 7.0f)
			{
				ternary_77507 = 17.0f;
			}
			else
			{
				ternary_77507 = 0.0f;
			}
			ternary_77506 = ternary_77507;
		}
		G->vr_agt_weapon2 = ternary_77506;
		// vr_agt_grunt = VR_AGT_Spawn(VR_AGSH_Wid(c), 160);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGSH_Wid (c), 160.0f);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// VR_AGT_Hunt(vr_agt_grunt);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		// vr_agsh_at = time;
		G->vr_agsh_at = G->time;
		// vr_agsh_hitat = -1;
		G->vr_agsh_hitat = -1.0f;
		// vr_agsh_ph = 0;
		G->vr_agsh_ph = 0.0f;
		// vr_agsh_step = 1;
		G->vr_agsh_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(!g || (g.health <= 0))
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = E (g_)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// VR_AGT_Check(sprintf("shove %s: its monster gone:", VR_AGSH_Name(c)), FALSE);
		I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
		F (OFS_PARM0) = bi::sprintf (qstr::shove_s_its_monster_gone, F (OFS_RETURN)).bits ();
		F (OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL (767593, 2, qct::VR_AGT_Check);
		// vr_agsh_step = 9;
		G->vr_agsh_step = 9.0f;
	}
	// vector to = g.origin - pl.origin;
	to = E (g_)->origin - E (pl)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// if((vr_agsh_step == 1) || (vr_agsh_step == 2))
	t1 = G->vr_agsh_step == 2.0f;
	if ((G->vr_agsh_step == 1.0f) || t1)
	{
		// pl.angles_y = vectoyaw(to); // (you face it as you follow it: the eyeshot as the push lands sees it)
		bi::vectoyaw (to);
		QSETF (pl, fld::angles_y, 767605, F (OFS_RETURN));
		// pl.v_angle_y = pl.angles_y;
		t1 = QF (QCPP_ADDRESS (pl, fld::v_angle_y, 767608));
		QCPP_STOREP (QI (t1), QI (E (pl)->angles.y));
		// pl.fixangle = TRUE;
		QSETF (pl, fld::fixangle, 767610, G->TRUE_);
	}
	// if(vr_agsh_step == 1)
	if (G->vr_agsh_step == 1.0f)
	{
		// if(vlen(to) > 36)
		t0 = qbi::vlen (to) > 36.0f;
		if (QI (t0))
		{
			// setorigin(pl, pl.origin + normalize(to) * min(3, vlen(to) - 36));
			v0 = E (pl)->origin;
			v1 = qbi::normalize (to);
			t0 = qbi::vlen (to) - 36.0f;
			v1 = v1 * qbi::min_ (3.0f, t0);
			bi::setorigin (Ent (pl), v0 + v1);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_AGT_Print(sprintf("shove %s: you stand %.0f units from it at %.2f s", VR_AGSH_Name(c), vlen(to), time - vr_agsh_at));
		t0 = qc::VR_AGSH_Name (c).bits ();
		F (OFS_RETURN) = qbi::vlen (to);
		qc::VR_AGT_Print (Str (
		    QI (bi::sprintf (qstr::shove_s_you_stand_0f_units, t0, F (OFS_RETURN), G->time - G->vr_agsh_at).bits ())));
		// vr_agsh_step = 2;
		G->vr_agsh_step = 2.0f;
		// vr_agsh_at = time;
		G->vr_agsh_at = G->time;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agsh_step == 2)
	if (G->vr_agsh_step == 2.0f)
	{
		// if((vlen(to) > 36) && (g.vr_ag_act != VR_AGP_SHOVE))
		t0 = qbi::vlen (to) > 36.0f;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_act != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		if (t0 && t1)
		{
			// setorigin(pl, pl.origin + normalize(to) * min(3, vlen(to) - 36)); // (it backs off to its fighting distance: you follow)
			v0 = E (pl)->origin;
			v1 = qbi::normalize (to);
			t0 = qbi::vlen (to) - 36.0f;
			v1 = v1 * qbi::min_ (3.0f, t0);
			bi::setorigin (Ent (pl), v0 + v1);
		}
		// if(g.vr_ag_act == VR_AGP_SHOVE)
		if (E (g_)->vr_ag_act == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// VR_AGSH_Name(c), time - vr_agsh_at, vlen(to)));
			I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
			t0 = G->time - G->vr_agsh_at;
			t1 = F (OFS_RETURN);
			F (OFS_RETURN) = qbi::vlen (to);
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::shove_s_it_starts_its_shove, t1, t0, F (OFS_RETURN)).bits ())));
			// VR_AGP_Times(g);
			qc::VR_AGP_Times (Ent (g_));
			// vr_agsh_due = vr_agp_tw + vr_agp_ts;
			G->vr_agsh_due = G->vr_agp_tw + G->vr_agp_ts;
			// vr_agsh_wind = vr_agp_tw;
			G->vr_agsh_wind = G->vr_agp_tw;
			// vr_agsh_len = vr_agp_tw + vr_agp_ts + vr_agp_th + vr_agp_tr;
			G->vr_agsh_len = ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th) + G->vr_agp_tr;
			// vr_agsh_step = 3;
			G->vr_agsh_step = 3.0f;
			// else if(cvar_hget(cvarh_scratch1) && floor((time - vr_agsh_at) * 2) != floor((time - vr_agsh_at - frametime) * 2))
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
				// g.vr_eshove_near, g.vr_eshove_next, g.enemy.classname, time));
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::shove_debug_act_g_frame_g,
				                 E (g_)->vr_ag_act,
				                 E (g_)->frame,
				                 E (g_)->vr_eshove_near,
				                 E (g_)->vr_eshove_next,
				                 E (E (g_)->enemy)->classname.bits (),
				                 G->time)
				        .bits ())));
				// else if(time - vr_agsh_at > 10)
			}
			else
			{
				if ((G->time - G->vr_agsh_at) > 10.0f)
				{
					// VR_AGT_Check(sprintf("shove %s: timed out (no shove in 10 s; act %g):", VR_AGSH_Name(c), g.vr_ag_act), FALSE);
					I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
					F (OFS_PARM0) = bi::sprintf (qstr::shove_s_timed_out_no_shove, F (OFS_RETURN), E (g_)->vr_ag_act).bits ();
					F (OFS_PARM1) = G->cVR_OffHand;
					QCPP_CALL (767739, 2, qct::VR_AGT_Check);
					// vr_agsh_step = 9;
					G->vr_agsh_step = 9.0f;
					// return;
					QCPP_LEAVE ();
					return;
				}
				// return;
				QCPP_LEAVE ();
				return;
				// if(vr_agsh_step == 3)
			}
		}
	}
	if (G->vr_agsh_step == 3.0f)
	{
		// float s = time - g.vr_ag_act_at;
		s = G->time - E (g_)->vr_ag_act_at;
		// float due = vr_agsh_due;
		due = G->vr_agsh_due;
		// if(vr_agsh_ph < 1 && s >= vr_agsh_wind)
		t1 = s >= G->vr_agsh_wind;
		if ((G->vr_agsh_ph < 1.0f) && t1)
		{
			// vr_agsh_ph = 1;
			G->vr_agsh_ph = 1.0f;
			// VR_AGT_Print(sprintf("shove %s: wind-up over at %.3f s (its %.2f), the push begins", VR_AGSH_Name(c), s, vr_agsh_wind));
			I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::shove_s_wind_up_over_at, F (OFS_RETURN), s, G->vr_agsh_wind).bits ())));
		}
		// if(vr_agsh_hitat < 0 && pl.vr_eshove_speed > 0)
		if (G->vr_agsh_hitat < 0.0f && E (pl)->vr_eshove_speed > 0.0f)
		{
			// vr_agsh_hitat = g.vr_ag_shove_s;
			G->vr_agsh_hitat = E (g_)->vr_ag_shove_s;
			// vr_agsh_ph = 2;
			G->vr_agsh_ph = 2.0f;
			// cvar_set("vr_eyeshot", "1"); // (your view as the push lands)
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
			// VR_AGSH_Name(c), vr_agsh_hitat, due, pl.vr_eshove_speed));
			I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::shove_s_the_push_landed_at, F (OFS_RETURN), G->vr_agsh_hitat, due, E (pl)->vr_eshove_speed)
			        .bits ())));
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(vr_agsh_ph == 2)
		if (G->vr_agsh_ph == 2.0f)
		{
			// vr_agsh_ph = 3;
			G->vr_agsh_ph = 3.0f;
			// vr_agsh_speed = vlen([pl.velocity_x, pl.velocity_y, 0]);
			v0.x = E (pl)->velocity.x;
			v0.y = E (pl)->velocity.y;
			v0.z = 0.0f;
			G->vr_agsh_speed = qbi::vlen (v0);
			// VR_AGT_Print(sprintf("shove %s: your speed the frame after %.0f units/s", VR_AGSH_Name(c), vr_agsh_speed));
			I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::shove_s_your_speed_the_frame, F (OFS_RETURN), G->vr_agsh_speed).bits ())));
		}
		// if(g.vr_ag_act == VR_AGP_SHOVE)
		if (E (g_)->vr_ag_act == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_AGT_Print(sprintf("shove %s: over at %.3f s (its %.2f s; its frames' think every 0.1 s)", VR_AGSH_Name(c), s,
		I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
		// vr_agsh_len));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::shove_s_over_at_3f_s, F (OFS_RETURN), s, G->vr_agsh_len).bits ())));
		// VR_AGT_Check(sprintf("shove %s: the push at its push phase's end (%.3f s, due %.2f):", VR_AGSH_Name(c), vr_agsh_hitat,
		I (OFS_RETURN) = qc::VR_AGSH_Name (c).id ();
		// due), (vr_agsh_hitat >= due - 0.002) && (vr_agsh_hitat <= due + 1 / 72));
		bi::sprintf (qstr::shove_s_the_push_at_its, F (OFS_RETURN), G->vr_agsh_hitat, due);
		t0 = G->vr_agsh_hitat >= (due - 0.00200000009f);
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t3 = G->vr_agsh_hitat <= (due + 0.013888889f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t3));
		// VR_AGT_Check(sprintf("shove %s: the push moved you (%.0f units/s):", VR_AGSH_Name(c), vr_agsh_speed), vr_agsh_speed > 100);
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
		// setorigin(pl, vr_agsh_home);
		bi::setorigin (Ent (pl), G->vr_agsh_home);
		// pl.velocity = '0 0 0';
		QSETV3 (pl, fld::velocity, 767859, glm::vec3 (0.0f, 0.0f, 0.0f));
		// pl.vr_eshove_speed = 0;
		QSETF (pl, fld::vr_eshove_speed, 767861, 0.0f);
		// setorigin(g, vr_agsh_home + fw * 64);
		bi::setorigin (Ent (g_), G->vr_agsh_home + (fw * 64.0f));
		// pl.angles_y = vr_agsh_yaw;
		QSETF (pl, fld::angles_y, 767868, G->vr_agsh_yaw);
		// pl.v_angle_y = vr_agsh_yaw;
		QSETF (pl, fld::v_angle_y, 767870, G->vr_agsh_yaw);
		// pl.fixangle = TRUE;
		QSETF (pl, fld::fixangle, 767872, G->TRUE_);
		// vr_agsh_frames = 0;
		G->vr_agsh_frames = 0.0f;
		// vr_agsh_step = 4;
		G->vr_agsh_step = 4.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if((vr_agsh_step == 4) || (vr_agsh_step == 5))
	t1 = G->vr_agsh_step == 5.0f;
	if ((G->vr_agsh_step == 4.0f) || t1)
	{
		// VR_AGSH_Hold(g, vr_agsh_step == 5 ? 90 : 0);
		if (G->vr_agsh_step == 5.0f)
		{
			ternary_77513 = 90.0f;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		qc::VR_AGSH_Hold (Ent (g_), ternary_77513);
		// vr_agsh_frames = vr_agsh_frames + 1;
		G->vr_agsh_frames = G->vr_agsh_frames + 1.0f;
		// if(vr_agsh_frames == 2 && vr_agsh_step == 4)
		if ((G->vr_agsh_frames == 2.0f) && (G->vr_agsh_step == 4.0f))
		{
			// VR_AGSH_CheckKeys(g, c);
			qc::VR_AGSH_CheckKeys (Ent (g_), c);
		}
		// if(vr_agsh_frames == 29)
		if (G->vr_agsh_frames == 29.0f)
		{
			// cvar_set("vr_eyeshot", "1");
			bi::cvar_set (qstr::vr_eyeshot, qstr::n1);
			// dprint(sprintf("agtest: shove %s: eyeshot, held at its push key, %s\n", VR_AGSH_Name(c),
			// vr_agsh_step == 5 ? "side" : "front"));
			t1 = qc::VR_AGSH_Name (c).bits ();
			if (G->vr_agsh_step == 5.0f)
			{
				ternary_77514 = qstr::side.id ();
			}
			else
			{
				ternary_77514 = qstr::front.id ();
			}
			bi::dprint (bi::sprintf (qstr::agtest_shove_s_eyeshot_held_at, t1, ternary_77514));
		}
		// if(vr_agsh_frames >= 31)
		if (G->vr_agsh_frames >= 31.0f)
		{
			// vr_agsh_frames = 0;
			G->vr_agsh_frames = 0.0f;
			// vr_agsh_step = vr_agsh_step + 1;
			G->vr_agsh_step = G->vr_agsh_step + 1.0f;
			// if(vr_agsh_step == 6)
			if (G->vr_agsh_step == 6.0f)
			{
				// vr_agsh_step = 9;
				G->vr_agsh_step = 9.0f;
			}
			// return;
		}
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agsh_step == 9)
	t0 = G->vr_agsh_step == 9.0f;
	if (QI (t0))
	{
		// if(g && g.classname != "" && g.health > 0) { VR_AGT_Remove(g); }
		if (g_)
		{
			t0 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if ((QF (g_) && t0) && E (g_)->health > 0.0f)
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_agsh_case = vr_agsh_case + 1;
		G->vr_agsh_case = G->vr_agsh_case + 1.0f;
		// vr_agsh_step = 0;
		G->vr_agsh_step = 0.0f;
		// if(vr_agsh_case >= VR_AGSH_N * (cvar_hget(cvarh_scratch2) ? 2 : 1))
		t0 = qbi::cvar_hget (G->cvarh_scratch2) != 0.0f;
		if (QI (t0))
		{
			ternary_77515 = 2.0f;
		}
		else
		{
			ternary_77515 = 1.0f;
		}
		if (G->vr_agsh_case >= (G->AID_LAVA_NAILS_ * ternary_77515))
		{
			// vr_agsh_case = 0;
			G->vr_agsh_case = 0.0f;
			// cvar_set("vr_agrunt_shove", ftos(vr_agsh_keep));
			bi::cvar_set (qstr::vr_agrunt_shove, Str (QI (bi::ftos (G->vr_agsh_keep).bits ())));
			// cvar_set("vr_agrunt_test_kind", "0");
			bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		}
		// };
	}
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGSH_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGSH_Wid (F (OFS_PARM0));
}
void VR_AGSH_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGSH_Name (F (OFS_PARM0)).id ();
}
void VR_AGSH_CheckKeys ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGSH_CheckKeys (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGSH_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGSH_Hold (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGSH_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGSH_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
