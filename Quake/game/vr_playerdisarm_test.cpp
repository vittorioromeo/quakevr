// vr_playerdisarm_test.cpp -- the game code of QuakeC's vr_playerdisarm_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_playerdisarm_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
float keptGruntDisarm = -1.0f; // vr_agrunt_disarm before the melee test (-1: not set by it)
}

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PDT_To = 20367;
constexpr int VR_PDT_End = 20368;
constexpr int VR_PDT_Arm = 20369;
constexpr int VR_PDT_Shooter = 20370;
constexpr int VR_PDT_Aim = 20371;
constexpr int VR_PDT_Blast = 20372;
constexpr int VR_PDT_Laser = 20373;
constexpr int VR_PDT_Run = 20374;
constexpr int VR_PDT_Grunt = 20375;
constexpr int VR_PDT_Melee = 20376;
constexpr int VR_PDT_RuleBlow = 20377;
constexpr int VR_PDT_Rules = 20378;
constexpr int VR_PDT_IsMelee = 20379;
constexpr int VR_PlayerDisarmTest_Frame = 20380;
constexpr int walkmonster_start_go = 2453;
constexpr int wpnthrow_handtouch = 3022;
constexpr int Laser_Touch = 5110;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_playerdisarm_test.qc:31
void VR_PDT_To (float s, float frames)
{
	QCPP_FN (VR_PDT_To);
	G->vr_pdt_s = s;
	G->vr_pdt_wait = frames;
	G->vr_pdt_t0 = G->time;
	G->vr_pdt_n = 0.0f;
}

// vr_playerdisarm_test.qc:39
void VR_PDT_End ()
{
	QCPP_FN (VR_PDT_End);
	if (keptGruntDisarm >= 0.0f)
	{
		bi::cvar_set (Str::engine ("vr_agrunt_disarm"), Str (QI (bi::ftos (keptGruntDisarm).bits ())));
		keptGruntDisarm = -1.0f;
	}
	// (PvE as it was: off by default)
	bi::cvar_set (QS ("vr_player_disarm"), Str (QI (bi::ftos (G->vr_pdt_pve).bits ())));
	bi::cvar_set (QS ("vr_player_disarm_chance"), Str (QI (bi::ftos (G->vr_pdt_chance).bits ())));
	bi::cvar_set (QS ("vr_player_disarm_jolts"), Str (QI (bi::ftos (G->vr_pdt_jolts).bits ())));
	bi::cvar_set (QS ("vr_player_disarm_window"), Str (QI (bi::ftos (G->vr_pdt_window).bits ())));
	if (G->vr_pdt_shooter)
	{
		bi::remove (G->vr_pdt_shooter);
		G->vr_pdt_shooter = G->world;
	}
	bi::localcmd (QS ("vr_mock_hand main; vr_mock_hand off\n"));
	qc::VR_Test_Verdict ();
	G->vr_pdt_on = 0.0f;
	bi::cvar_set (QS ("vr_pd_test"), QS ("0"));
}

// vr_playerdisarm_test.qc:56
void VR_PDT_Arm (Ent self, Ent p)
{
	QCPP_FN (VR_PDT_Arm);
	int ternary;
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, qk::VR_PDT_CLIP);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
	// (held with the mock's grip unpressed)
	qc::VR_Scene_HoldGiven (p, qk::cVR_MainHand);
	p.set (&qfields::health, 100.0f);
	G->vr_pdt_dis0 = G->vr_pd_disarms;
	G->vr_pdt_hits0 = G->vr_pd_hits;
	G->vr_pdt_warn0 = G->vr_pd_warns;
	// (a fresh grip: no jolts kept from the case before)
	float h = 0.0f;
	while (frame.turn () && (h <= 1.0f))
	{
		if (h == qk::cVR_MainHand)
		{
			ternary = E (p)->vr_pd_main.ofs ();
		}
		else
		{
			ternary = E (p)->vr_pd_off.ofs ();
		}
		int st = ternary;
		if (st)
		{
			Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
			Ent (st).set (&qfields::vr_pd_jnew, 0.0f);
			Ent (st).set (&qfields::vr_pd_sum, 0.0f);
		}
		h = h + 1.0f;
	}
}

// vr_playerdisarm_test.qc:79
Ent VR_PDT_Shooter (Str cls_)
{
	QCPP_FN (VR_PDT_Shooter);
	if (G->vr_pdt_shooter)
	{
		bi::remove (G->vr_pdt_shooter);
	}
	G->vr_pdt_shooter = Ent (bi::spawn ().ofs ());
	G->vr_pdt_shooter.set (&qfields::classname, cls_);
	G->vr_pdt_shooter.set (&qfields::flags, qk::FL_MONSTER);
	G->vr_pdt_shooter.set (&qfields::takedamage, qk::DAMAGE_AIM);
	G->vr_pdt_shooter.set (&qfields::health, 100.0f);
	return G->vr_pdt_shooter;
}

// vr_playerdisarm_test.qc:96
void VR_PDT_Aim (Ent p, float xLow)
{
	QCPP_FN (VR_PDT_Aim);
	glm::vec3 side, ternary;
	qc::VR_Parry_WeaponLine (p, qk::cVR_MainHand);
	// (out ahead of your box: the laser's touch)
	glm::vec3 mid = G->vr_parry_butt + ((G->vr_parry_end - G->vr_parry_butt) * 0.75f);
	glm::vec3 fwd = G->vr_parry_end - G->vr_parry_butt;
	fwd.z = 0.0f;
	fwd = qbi::normalize (fwd);
	side.x = fwd.y;
	side.y = 0.0f - fwd.x;
	side.z = 0.0f;
	if (xLow != 0.0f)
	{
		ternary = E (p)->origin;
	}
	else
	{
		ternary = mid;
	}
	glm::vec3 at = ternary;
	// (never inside a wall)
	bi::traceline (at, at + (side * 200.0f), 1.0f, p);
	G->vr_pdt_from = G->trace_endpos - (side * 8.0f);
	G->vr_pdt_dir = qbi::normalize (at - G->vr_pdt_from);
}

// vr_playerdisarm_test.qc:113
void VR_PDT_Blast (Ent)
{
	QCPP_FN (VR_PDT_Blast);
	int oldSelf = G->self.ofs ();
	G->self = qc::VR_PDT_Shooter (QS ("monster_army"));
	bi::setorigin (G->self, G->vr_pdt_from);
	qc::FireBulletsImpl (6.0f, G->vr_pdt_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->vr_pdt_from, 2048.0f, 0.0f);
	G->self = Ent (oldSelf);
}

// vr_playerdisarm_test.qc:123
void VR_PDT_Laser (Ent)
{
	QCPP_FN (VR_PDT_Laser);
	int oldSelf = G->self.ofs ();
	G->self = qc::VR_PDT_Shooter (QS ("monster_enforcer"));
	bi::setorigin (G->self, G->vr_pdt_from);
	G->vr_pdt_laser = qc::LaunchLaser (game::self (), G->vr_pdt_from, G->vr_pdt_dir);
	// (straight at it: no aim cone)
	G->vr_pdt_laser.set (&qfields::velocity, G->vr_pdt_dir * 600.0f);
	G->self = Ent (oldSelf);
}

// vr_playerdisarm_test.qc:133
void VR_PDT_Run (Ent p)
{
	QCPP_FN (VR_PDT_Run);
	float t0, t2;
	G->vr_pdt_n = G->vr_pdt_n + 1.0f;
	if (G->vr_pdt_s == 0.0f)
	{
		qc::VR_PDT_Arm (game::self (), p);
		qc::VR_PDT_To (1.0f, qk::VR_PDT_POSE_FRAMES);
		return;
	}
	if (G->vr_pdt_s == 1.0f)
	{
		qc::VR_Test_Check (qc::VR_Parry_WeaponLine (p, qk::cVR_MainHand),
		                   QS ("the shotgun held out in the main hand: its line"));
		qc::VR_PDT_Aim (p, 0.0f);
		qc::VR_PDT_Blast (p);
		t0 = G->vr_pd_hits > G->vr_pdt_hits0;
		bi::sprintf (QS ("a blast across the gun: hits counted on it (%g)"), G->vr_pd_hits - G->vr_pdt_hits0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// (the roll: the next PlayerPostThink)
		qc::VR_PDT_To (2.0f, 2.0f);
		return;
	}
	if (G->vr_pdt_s == 2.0f)
	{
		t0 = (G->vr_pd_disarms == (G->vr_pdt_dis0 + 1.0f)) && (G->vr_pd_last_hand == qk::cVR_MainHand) &&
		     (G->vr_pd_warns == G->vr_pdt_warn0);
		bi::sprintf (QS ("a full blast across the gun (two jolts at once): knocked out of the main hand (%g), no warning first (%g)"),
		             G->vr_pd_disarms - G->vr_pdt_dis0,
		             G->vr_pd_warns - G->vr_pdt_warn0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VRIsHandWeaponless(p, cVR_MainHand), "the main hand empty");
		qc::VR_Test_Check (float ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f), QS ("the main hand empty"));
		t2 = G->vr_pd_sounds == G->vr_pd_disarms;
		bi::sprintf (QS ("its sounds started (the clang, the sting): %g of %g disarms"), G->vr_pd_sounds, G->vr_pd_disarms);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		G->vr_pdt_drop = G->vr_wpn_dropped;
		t2 = (G->vr_pdt_drop != G->world) && QCPP_SEQ (E (G->vr_pdt_drop)->classname, QS ("thrown_weapon")) &&
		     (E (G->vr_pdt_drop)->weapon == WID_SHOTGUN) &&
		     (E (G->vr_pdt_drop)->handtouch == game::Fn (fnum::wpnthrow_handtouch));
		bi::sprintf (QS ("dropped as a world weapon you can take: %s, weapon %g"),
		             E (G->vr_pdt_drop)->classname.bits (),
		             E (G->vr_pdt_drop)->weapon);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		t2 = E (E (G->vr_pdt_drop)->weaponinst)->wi_clip == qk::VR_PDT_CLIP;
		bi::sprintf (QS ("its clip kept: %g (was %g)"), E (E (G->vr_pdt_drop)->weaponinst)->wi_clip, qk::VR_PDT_CLIP);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		qc::VR_PDT_To (3.0f, 0.0f);
		return;
	}
	if (G->vr_pdt_s == 3.0f)
	{
		if ((G->vr_pdt_drop == G->world) || (qbi::vlen (E (G->vr_pdt_drop)->velocity) > 1.0f))
		{
			G->vr_pdt_n = 0.0f;
			return;
		}
		if (G->vr_pdt_n < 10.0f)
		{
			return;
		}
		bi::traceline (E (G->vr_pdt_drop)->origin, E (G->vr_pdt_drop)->origin - glm::vec3 (0.0f, 0.0f, 32.0f), 1.0f, G->vr_pdt_drop);
		t2 = (G->trace_fraction < 1.0f) && ((E (G->vr_pdt_drop)->origin.z - G->trace_endpos.z) < 16.0f) &&
		     (E (G->vr_pdt_drop)->origin.z < E (p)->origin.z);
		bi::sprintf (QS ("it lies on the floor: %.1f units over it (you at %.1f, it at %.1f)"),
		             E (G->vr_pdt_drop)->origin.z - G->trace_endpos.z,
		             E (p)->origin.z,
		             E (G->vr_pdt_drop)->origin.z);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		bi::remove (G->vr_pdt_drop);
		G->vr_pdt_drop = G->world;
		qc::VR_PDT_Arm (game::self (), p);
		qc::VR_PDT_To (4.0f, qk::VR_PDT_POSE_FRAMES);
		return;
	}
	if (G->vr_pdt_s == 4.0f)
	{
		qc::VR_PDT_Aim (p, 1.0f);
		qc::VR_PDT_Blast (p);
		qc::VR_PDT_To (5.0f, 2.0f);
		return;
	}
	if (G->vr_pdt_s == 5.0f)
	{
		// VR_Test_Check(vr_pd_disarms == vr_pdt_dis0 && vr_pd_hits == vr_pdt_hits0 && !VRIsHandWeaponless(p, cVR_MainHand),
		t2 = (G->vr_pd_disarms == G->vr_pdt_dis0) && (G->vr_pd_hits == G->vr_pdt_hits0) &&
		     !((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f);
		bi::sprintf (QS ("a blast across the body: no hit on the gun (%g), not disarmed (%g)"),
		             G->vr_pd_hits - G->vr_pdt_hits0,
		             G->vr_pd_disarms - G->vr_pdt_dis0);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		qc::VR_PDT_Arm (game::self (), p);
		qc::VR_PDT_Aim (p, 0.0f);
		qc::VR_PDT_Laser (p);
		G->vr_pdt_case = 0.0f;
		qc::VR_PDT_To (6.0f, 0.0f);
		return;
	}
	if (G->vr_pdt_s == 6.0f)
	{
		if ((G->vr_pd_disarms == G->vr_pdt_dis0) && (E (G->vr_pdt_laser)->solid == qk::SOLID_BBOX) &&
		    (E (G->vr_pdt_laser)->touch == game::Fn (fnum::Laser_Touch)))
		{
			// (on its way: 200 units at 600 a second)
			return;
		}
		if (G->vr_pdt_n < 2.0f)
		{
			// (its jolt read: the next PlayerPostThink)
			return;
		}
		if (G->vr_pdt_case == 0.0f)
		{
			// VR_Test_Check(vr_pd_warns == vr_pdt_warn0 + 1 && vr_pd_disarms == vr_pdt_dis0 && !VRIsHandWeaponless(p, cVR_MainHand),
			t2 = (G->vr_pd_warns == (G->vr_pdt_warn0 + 1.0f)) && (G->vr_pd_disarms == G->vr_pdt_dis0) &&
			     !((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f);
			bi::sprintf (QS ("an enforcer's laser across the gun (15 damage: one jolt): the warning (%g), still held (%g disarms)"),
			             G->vr_pd_warns - G->vr_pdt_warn0,
			             G->vr_pd_disarms - G->vr_pdt_dis0);
			qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
			G->vr_pdt_case = 1.0f;
			qc::VR_PDT_Aim (p, 0.0f);
			qc::VR_PDT_Laser (p);
			qc::VR_PDT_To (6.0f, 0.0f);
			return;
		}
		// VR_Test_Check(vr_pd_disarms == vr_pdt_dis0 + 1 && VRIsHandWeaponless(p, cVR_MainHand),
		t2 = (G->vr_pd_disarms == (G->vr_pdt_dis0 + 1.0f)) && ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f);
		bi::sprintf (QS ("a second laser within the window: knocked out (%g)"), G->vr_pd_disarms - G->vr_pdt_dis0);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		if (G->vr_wpn_dropped != G->world)
		{
			bi::remove (G->vr_wpn_dropped);
			G->vr_wpn_dropped = G->world;
		}
		qc::VR_PDT_Arm (game::self (), p);
		// its default: off in 1.1 (checked in state 7)
		bi::localcmd (QS ("reset vr_player_disarm\n"));
		qc::VR_PDT_To (7.0f, qk::VR_PDT_POSE_FRAMES);
		return;
	}
	if (G->vr_pdt_s == 7.0f)
	{
		qc::VR_Test_Check (float (!qbi::cvar_hget (G->cvarh_vr_player_disarm)),
		                   QS ("vr_player_disarm defaults to 0 (off in 1.1)"));
		qc::VR_PDT_Aim (p, 0.0f);
		qc::VR_PDT_Blast (p);
		qc::VR_PDT_To (8.0f, 2.0f);
		return;
	}
	if (G->vr_pdt_s == 8.0f)
	{
		// VR_Test_Check(vr_pd_disarms == vr_pdt_dis0 && vr_pd_hits == vr_pdt_hits0 && !VRIsHandWeaponless(p, cVR_MainHand),
		t2 = (G->vr_pd_disarms == G->vr_pdt_dis0) && (G->vr_pd_hits == G->vr_pdt_hits0) &&
		     !((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f);
		bi::sprintf (QS ("vr_player_disarm 0 (the default): a blast across the gun does nothing (%g hits, %g disarms)"),
		             G->vr_pd_hits - G->vr_pdt_hits0,
		             G->vr_pd_disarms - G->vr_pdt_dis0);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		qc::VR_PDT_End ();
	}
}

// vr_playerdisarm_test.qc:278
Ent VR_PDT_Grunt (float wid, float wid2)
{
	QCPP_FN (VR_PDT_Grunt);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * 70.0f), 1.0f, Ent (p));
	glm::vec3 at = G->trace_endpos - (fw * 16.0f);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 680017, F (OFS_RETURN));
	game::self ().set (&qfields::weapon, wid);
	game::self ().set (&qfields::weapon2, wid2);
	qc::VR_AM_Spawn (qk::VR_AM_GRUNT);
	int g_ = G->self.ofs ();
	if (E (g_)->think == game::Fn (fnum::walkmonster_start_go))
	{
		qc::walkmonster_start_go ();
	}
	Ent (g_).set (&qfields::enemy, Ent (p));
	qc::FoundTarget (game::self ());
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_playerdisarm_test.qc:305
void VR_PDT_Melee (Ent p)
{
	QCPP_FN (VR_PDT_Melee);
	G->vr_pdt_n = G->vr_pdt_n + 1.0f;
	if (G->vr_pdt_s == 0.0f)
	{
		qc::VR_PDT_Arm (game::self (), p);
		p.set (&qfields::health, 1000.0f);
		G->vr_pdt_hurt = 0.0f;
		G->vr_pdt_g = qc::VR_PDT_Grunt (G->vr_pdt_case == 0.0f ? WID_SHOTGUN : WID_AXE,
		                                G->vr_pdt_case == 0.0f ? WID_AXE : 0.0f);
		G->vr_pdt_h0 = G->vr_drp_held_n;
		G->vr_pdt_hd0 = G->vr_drp_held_done;
		G->vr_pdt_pr0 = G->vr_drp_parries;
		G->vr_pdt_rolls0 = G->vr_pd_rolls;
		G->vr_pdt_strikes0 = E (G->vr_pdt_g)->vr_ag_strikes;
		float t0 = (G->vr_pdt_case == 1.0f) ||
		           ((E (G->vr_pdt_g)->vr_ag_gunaxe && (E (G->vr_pdt_g)->vr_ag_wid == WID_SHOTGUN)) &&
		            E (G->vr_pdt_g)->vr_ag_wid2 == WID_AXE);
		bi::sprintf (QS ("case %g: spawned holding %g and %g (gun and axe %g)"),
		             G->vr_pdt_case,
		             E (G->vr_pdt_g)->vr_ag_wid,
		             E (G->vr_pdt_g)->vr_ag_wid2,
		             E (G->vr_pdt_g)->vr_ag_gunaxe);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PDT_To (1.0f, 0.0f);
		return;
	}
	if (E (p)->health < 1000.0f)
	{
		G->vr_pdt_hurt = (G->vr_pdt_hurt + 1000.0f) - E (p)->health;
		p.set (&qfields::health, 1000.0f);
	}
	// if(VRIsHandWeaponless(p, cVR_MainHand))
	if ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f)
	{
		if (G->vr_wpn_dropped != G->world)
		{
			bi::remove (G->vr_wpn_dropped);
			G->vr_wpn_dropped = G->world;
		}
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, qk::VR_PDT_CLIP);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		qc::VR_Scene_HoldGiven (p, qk::cVR_MainHand);
	}
	int g_ = G->vr_pdt_g.ofs ();
	// (your parries' staggers never kill it)
	F (OFS_RETURN) = qbi::max_ (E (g_)->health, 500.0f);
	Ent (g_).set (&qfields::health, F (OFS_RETURN));
	float blows = E (g_)->vr_ag_strikes - G->vr_pdt_strikes0;
	if (blows < 4.0f || E (g_)->vr_drp_pend > 0.0f)
	{
		return;
	}
	float held = G->vr_drp_held_n - G->vr_pdt_h0;
	float ended = G->vr_drp_held_done - G->vr_pdt_hd0;
	float rolls = G->vr_pd_rolls - G->vr_pdt_rolls0;
	float dis = G->vr_pd_disarms - G->vr_pdt_dis0;
	int what = G->vr_pdt_case == 0.0f ? QS ("gun and axe").id () : QS ("axe only").id ();
	float t2 = held == ended;
	bi::sprintf (QS ("%s: %g blows; every one held back for your weapon near its way ended (%g of %g)"), what, blows, ended, held);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	t2 = G->vr_pdt_hurt > 0.0f;
	bi::sprintf (QS ("%s: the blows that landed hurt you (%g damage; %g parried)"),
	             what,
	             G->vr_pdt_hurt,
	             G->vr_drp_parries - G->vr_pdt_pr0);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	t2 = (rolls > 0.0f) && (dis == rolls);
	bi::sprintf (QS ("%s: blows landing on your weapon jolted it (%g warnings), the jolts reached knocked it out each time at a certain chance (%g of %g)"),
	             what,
	             G->vr_pd_warns - G->vr_pdt_warn0,
	             dis,
	             rolls);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	bi::remove (E (g_)->vr_ag_prop);
	if (E (g_)->vr_ag_prop2)
	{
		bi::remove (E (g_)->vr_ag_prop2);
	}
	bi::remove (Ent (g_));
	G->vr_pdt_g = G->world;
	G->vr_pdt_case = G->vr_pdt_case + 1.0f;
	if (G->vr_pdt_case < 2.0f)
	{
		qc::VR_PDT_To (0.0f, qk::VR_PDT_POSE_FRAMES);
		return;
	}
	bi::cvar_set (QS ("vr_agrunt_vol_blow"), Str (QI (bi::ftos (G->vr_pdt_volblow).bits ())));
	qc::VR_PDT_End ();
}

// vr_playerdisarm_test.qc:390
Str VR_PDT_RuleBlow (Ent p, float k)
{
	QCPP_FN (VR_PDT_RuleBlow);
	float ternary_77509;
	int ternary;
	int cls_ = QS ("monster_knight").id ();
	float dmg = 5.0f;
	float onW = 1.0f;
	float line = 1.0f;
	float ag = 0.0f;
	int name = QS ("a light blade blow (5) on your weapon").id ();
	if (k == 1.0f)
	{
		name = QS ("a second one within the window").id ();
	}
	if (k == 2.0f)
	{
		dmg = 20.0f;
		name = QS ("a heavy blade blow (20) on your weapon").id ();
	}
	if ((k == 3.0f) || (k == 4.0f))
	{
		cls_ = QS ("monster_army").id ();
		ag = 1.0f;
		onW = 0.0f;
		line = 0.0f;
		if (k == 3.0f)
		{
			ternary = QS ("an armed humanoid's fist (5) on your body").id ();
		}
		else
		{
			ternary = QS ("its fist again after the window (0.25 s)").id ();
		}
		name = ternary;
	}
	if (k == 5.0f)
	{
		cls_ = QS ("monster_dog").id ();
		dmg = 8.0f;
		onW = 0.0f;
		line = 0.0f;
		name = QS ("a dog's bite (8) on your body").id ();
	}
	if (k == 6.0f)
	{
		dmg = 8.0f;
		onW = 0.0f;
		name = QS ("a blade blow (8) on your body, not your weapon").id ();
	}
	if (k == 7.0f)
	{
		cls_ = QS ("monster_shambler").id ();
		dmg = 20.0f;
		onW = 0.0f;
		line = 0.0f;
		name = QS ("a heavy claw (20) on your body").id ();
	}
	if (k == 8.0f)
	{
		dmg = 20.0f;
		name = QS ("vr_player_disarm 0: a heavy blade blow on your weapon").id ();
	}
	if (k == 9.0f)
	{
		name = QS ("vr_player_disarm_jolts 1: a light blade blow on your weapon").id ();
	}
	if (k == 8.0f)
	{
		bi::cvar_set (QS ("vr_player_disarm"), QS ("0"));
	}
	if (k == 9.0f)
	{
		bi::cvar_set (QS ("vr_player_disarm_jolts"), QS ("1"));
	}
	int by = qc::VR_PDT_Shooter (Str (cls_)).ofs ();
	Ent (by).set (&qfields::vr_ag, ag);
	bi::setorigin (Ent (by), E (p)->origin + glm::vec3 (40.0f, 0.0f, 0.0f));
	G->vr_pdt_d0 = G->vr_pd_disarms;
	G->vr_pdt_w0 = G->vr_pd_warns;
	G->vr_pdt_j0 = G->vr_pd_jolted;
	if (onW != 0.0f)
	{
		ternary_77509 = qk::cVR_MainHand;
	}
	else
	{
		ternary_77509 = -1.0f;
	}
	qc::VR_PD_Blow (p, Ent (by), ternary_77509, dmg, 0.0f, line);
	return Str (name);
}

// vr_playerdisarm_test.qc:426
void VR_PDT_Rules (Ent p)
{
	QCPP_FN (VR_PDT_Rules);
	G->vr_pdt_n = G->vr_pdt_n + 1.0f;
	float k = G->vr_pdt_k;
	if (G->vr_pdt_s == 0.0f)
	{
		// (those build on the case before)
		if ((k != 1.0f) && (k != 4.0f))
		{
			qc::VR_PDT_Arm (game::self (), p);
			qc::VR_PDT_To (1.0f, qk::VR_PDT_POSE_FRAMES);
			return;
		}
		// (case 4: the 0.25 s window over)
		qc::VR_PDT_To (1.0f, k == 4.0f ? 30.0f : 0.0f);
		return;
	}
	if (G->vr_pdt_s == 1.0f)
	{
		G->vr_pdt_name = qc::VR_PDT_RuleBlow (p, k);
		// (its jolts read: the next PlayerPostThink)
		qc::VR_PDT_To (2.0f, 2.0f);
		return;
	}
	float d = G->vr_pd_disarms - G->vr_pdt_d0;
	float w = G->vr_pd_warns - G->vr_pdt_w0;
	float j = G->vr_pd_jolted - G->vr_pdt_j0;
	// float held = !VRIsHandWeaponless(p, cVR_MainHand);
	float held = !((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f);
	float wantD = (k == 1.0f) || (k == 2.0f) || (k == 9.0f);
	float wantW = (k == 0.0f) || (k == 3.0f) || (k == 4.0f) || (k == 7.0f);
	float wantJ = k == 2.0f ? 2.0f : ((k == 5.0f) || (k == 6.0f) || (k == 8.0f) ? 0.0f : 1.0f);
	float t2 = ((d == wantD) && (w == wantW) && (j == wantJ)) && held == (!wantD);
	bi::sprintf (QS ("%s: %s (jolts %g, warnings %g, knocked out %g, held %g)"),
	             G->vr_pdt_name,
	             wantD != 0.0f ? QS ("knocked out").id ()
	                           : (wantW != 0.0f ? QS ("the warning, still held").id () : QS ("nothing").id ()),
	             j,
	             w,
	             d,
	             held);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	if (k == 8.0f)
	{
		bi::cvar_set (QS ("vr_player_disarm"), QS ("1"));
	}
	if (k == 9.0f)
	{
		bi::cvar_set (QS ("vr_player_disarm_jolts"), Str (QI (bi::ftos (G->vr_pdt_jolts).bits ())));
	}
	if ((G->vr_wpn_dropped != G->world) && (!held))
	{
		bi::remove (G->vr_wpn_dropped);
		G->vr_wpn_dropped = G->world;
	}
	G->vr_pdt_k = k + 1.0f;
	if (G->vr_pdt_k >= qk::VR_PDT_RULES)
	{
		qc::VR_PDT_End ();
		return;
	}
	qc::VR_PDT_To (0.0f, 0.0f);
}

// vr_playerdisarm_test.qc:473
float VR_PDT_IsMelee ()
{
	QCPP_FN (VR_PDT_IsMelee);
	// float() VR_PDT_IsMelee = { return vr_pdt_on == 2; }; // (the melee test: vr_pd_test 2)
	return G->vr_pdt_on == 2.0f;
}

// vr_playerdisarm_test.qc:476
void VR_PlayerDisarmTest_Frame ()
{
	QCPP_FN (VR_PlayerDisarmTest_Frame);
	int ternary_77502;
	float ask = qbi::cvar_hget (G->cvarh_vr_pd_test);
	if (!QI (ask))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (G->vr_pdt_on != ask)
	{
		qc::VR_Test_BeginFlags (QS ("pdtest"), qk::VR_TEST_LOUD);
		G->vr_pdt_on = ask;
		G->vr_pdt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		G->vr_pdt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		G->vr_pdt_jolts = qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts);
		G->vr_pdt_window = qbi::cvar_hget (G->cvarh_vr_player_disarm_window);
		G->vr_pdt_k = 0.0f;
		if (G->vr_pdt_on == 3.0f)
		{
			// (case 4: the grip recovered after it)
			bi::cvar_set (QS ("vr_player_disarm_window"), QS ("0.25"));
		}
		// (PvE: the grunts' and enforcers' shots and blows)
		bi::cvar_set (QS ("vr_player_disarm"), QS ("1"));
		// (certain)
		bi::cvar_set (QS ("vr_player_disarm_chance"), QS ("100"));
		// localcmd(sprintf("%s\n", VR_PDT_POSE));
		bi::localcmd (bi::sprintf (QS ("%s\n"), G->VR_PDT_POSE_));
		qc::VR_PDT_To (0.0f, qk::VR_PDT_POSE_FRAMES);
		G->vr_pdt_case = 0.0f;
		G->vr_pdt_volblow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_blow);
		if (qc::VR_PDT_IsMelee () != 0.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_vol_blow"), QS ("40"));
			// The gun a blow knocks out of your hand can fly into the grunt and take its axe: no blows left to count.
			keptGruntDisarm = qvr::vr_agrunt_disarm.value;
			bi::cvar_set (Str::engine ("vr_agrunt_disarm"), Str::engine ("0"));
		}
	}
	if (G->vr_pdt_wait > 0.0f)
	{
		G->vr_pdt_wait = G->vr_pdt_wait - 1.0f;
		return;
	}
	// (test 2: four blows, each a swing's while)
	float t0 = G->time - G->vr_pdt_t0;
	float ternary = qc::VR_PDT_IsMelee () != 0.0f ? 25.0f : qk::VR_PDT_GIVEUP;
	if (t0 > ternary)
	{
		if (!G->vr_pdt_g)
		{
			ternary_77502 = QS ("").id ();
		}
		else
		{
			t0 = E (G->vr_pdt_g)->vr_ag_strikes - G->vr_pdt_strikes0;
			float t1 = G->vr_drp_held_n - G->vr_pdt_h0;
			float t2 = G->vr_drp_held_done - G->vr_pdt_hd0;
			glm::vec3 v0 = E (G->vr_pdt_g)->origin;
			glm::vec3 v1 = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
			F (OFS_RETURN) = qbi::vlen (v0 - v1);
			ternary_77502 = bi::sprintf (QS (" (blows %g, held %g, ended %g, pending %g, act %g, its weapon %g, %.0f away)"),
			                             t0,
			                             t1,
			                             t2,
			                             E (G->vr_pdt_g)->vr_drp_pend,
			                             E (G->vr_pdt_g)->vr_ag_act,
			                             E (G->vr_pdt_g)->vr_ag_wid,
			                             F (OFS_RETURN))
			                    .id ();
		}
		bi::sprintf (QS ("timed out: state %g, case %g, rule case %g%s"), G->vr_pdt_s, G->vr_pdt_case, G->vr_pdt_k, ternary_77502);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		if (qc::VR_PDT_IsMelee () != 0.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_vol_blow"), Str (QI (bi::ftos (G->vr_pdt_volblow).bits ())));
		}
		qc::VR_PDT_End ();
		return;
	}
	int oldSelf = G->self.ofs ();
	// (the hands' getters read self)
	G->self = Ent (p);
	switch (qcpp_case (ask))
	{
		case 1:
			qc::VR_PDT_Run (Ent (p));
			break;
		case 2:
			qc::VR_PDT_Melee (Ent (p));
			break;
		case 3:
			qc::VR_PDT_Rules (Ent (p));
			break;
		default:
			qc::VR_PDT_End ();
			break;
	}
	G->self = Ent (oldSelf);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
