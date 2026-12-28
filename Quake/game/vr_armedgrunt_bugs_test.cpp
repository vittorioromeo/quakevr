// vr_armedgrunt_bugs_test.cpp -- the game code of QuakeC's vr_armedgrunt_bugs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_bugs_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agbt_row = 40479;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGBT_MeleeWid = 21107;
constexpr int VR_AGBT_Source = 21108;
constexpr int VR_AGBT_Decode = 21109;
constexpr int VR_AGBT_PickupBegin = 21110;
constexpr int VR_AGBT_Pickup = 21111;
constexpr int VR_AGBT_WalkWid = 21112;
constexpr int VR_AGBT_WalkIn = 21113;
constexpr int VR_AGBT_GunWid = 21114;
constexpr int VR_AGBT_RowRemove = 21115;
constexpr int VR_AGBT_Friendly = 21116;
constexpr int VR_AGBT_Crowd = 21117;
constexpr int VR_AGBT_Frame = 21118;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm after_a_knockdown {73386}; // "after a knockdown"
constexpr game::StrImm after_its_disarm {73384}; // "after its disarm"
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm friendly_care_g_g_friendly_hits {73398}; // "friendly care %g: %g friendly hits (%g damage), %g shots,..."
constexpr game::StrImm friendly_fire_g_hits_careless_g {73399}; // "friendly fire: %g hits careless, %g careful, %g damage to..."
constexpr game::StrImm gone {57367}; // "gone"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm it_at_v_the_weapon_at {73390}; // " (it at %v, the weapon at %v)"
constexpr game::StrImm lying {58570}; // "lying"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm pickup_case_g_not_taken_its {73388}; // "pickup case %g: not taken: its source %s, fading %g, spar..."
constexpr game::StrImm pickup_s_s_s_g_pickups {73391}; // "pickup %s %s %s: %g pickups, model %s"
constexpr game::StrImm pickups {73387}; // "pickups:"
constexpr game::StrImm s_index_g_spawned_g_effects {73392}; // "%s (index %g, spawned %g), effects %g, alpha %g, %.0f fro..."
constexpr game::StrImm sought_g_enemy_s_knockdown_g {73389}; // "sought %g, enemy %s, knockdown %g, the weapon it seeks %s"
constexpr game::StrImm the_test {54858}; // "the test"
constexpr game::StrImm thrown_by_you {73385}; // "thrown by you"
constexpr game::StrImm tune_vr_agrunt_friendly_care_g {73397}; // "tune vr_agrunt_friendly_care %g\n"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm walkin_g_drops {73393}; // "walkin: %g drops:"
constexpr game::StrImm walkin_s_g_disarms_g_blows {73394}; // "walkin %s: %g disarms, %g blows, %g damage to you"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_armedgrunt_bugs_test.qc:26
float VR_AGBT_MeleeWid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_MeleeWid);
	if (i == 0.0f)
	{
		return WID_AXE;
	}
	if (i == 1.0f)
	{
		return WID_SWORD;
	}
	if (i == 2.0f)
	{
		return WID_CROWBAR;
	}
	if (i == 3.0f)
	{
		return WID_CHAINSAW;
	}
	if (i == 4.0f)
	{
		return WID_MJOLNIR;
	}
	// (the knight's sword of the dagger's kind: VR_AG_Decode)
	return qk::VR_AG_CODE_DAGGER;
}

// vr_armedgrunt_bugs_test.qc:36
Str VR_AGBT_Source (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Source);
	int ternary, ternary_77501, ternary_77502;
	if (s == 0.0f)
	{
		ternary = qstr::lying.id ();
		return Str (ternary);
	}
	if (s == 1.0f)
	{
		ternary_77501 = qstr::after_its_disarm.id ();
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77502 = qstr::thrown_by_you.id ();
		}
		else
		{
			ternary_77502 = qstr::after_a_knockdown.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_bugs_test.qc:48
void VR_AGBT_Decode (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Decode);
	// vr_agbt_kind = floor(c / (VR_AGBT_MELEE * VR_AGBT_SOURCES));
	G->vr_agbt_kind = qbi::floor (c / 24.0f);
	G->vr_agbt_wid = qc::VR_AGBT_MeleeWid (qbi::floor (c / qk::VR_AGBT_SOURCES) - (qk::VR_AGBT_MELEE * G->vr_agbt_kind));
	G->vr_agbt_srcn = c - (qk::VR_AGBT_SOURCES * qbi::floor (c / qk::VR_AGBT_SOURCES));
}

// vr_armedgrunt_bugs_test.qc:56
void VR_AGBT_PickupBegin (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_PickupBegin);
	int g_;
	int p = G->vr_agt_player.ofs ();
	qc::VR_AGBT_Decode (c);
	float wid = G->vr_agbt_wid;
	float src = G->vr_agbt_srcn;
	bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agbt_kind).bits ())));
	qc::VR_AGT_ClearWeapons ();
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
	G->vr_agbt_kd_at = 0.0f;
	if ((src == 1.0f) || (src == 3.0f))
	{
		g_ = qc::VR_AGT_Spawn (wid, 160.0f).ofs ();
		if (src == 1.0f)
		{
			qc::VR_AG_Disarm (Ent (g_), glm::vec3 (0.0f, 1.0f, 0.0f), 60.0f, qstr::the_test);
			// (floored then: it lets go, gets up, takes it back)
		}
		else
		{
			G->vr_agbt_kd_at = G->time + 0.5f;
		}
		G->vr_agbt_src = G->world;
	}
	else
	{
		g_ = qc::VR_AGT_Spawn (-1.0f, 200.0f).ofs ();
		bi::makevectors (E (p)->angles);
		glm::vec3 fw = G->v_forward;
		fw.z = 0.0f;
		fw = qbi::normalize (fw);
		if (src == 0.0f)
		{
			QSETF (p, fld::angles_y, 728812, E (p)->angles.y + 25.0f);
			// (another dropping it: it lies there)
			int dropper = qc::VR_AGT_Spawn (wid, 150.0f).ofs ();
			QSETF (p, fld::angles_y, 728820, E (p)->angles.y - 25.0f);
			G->vr_agbt_src = qc::VR_AG_DropHeld (Ent (dropper), glm::vec3 (0.0f, 0.0f, 0.0f));
			qc::VR_AGT_Remove (Ent (dropper));
			// (a code: the dagger's)
		}
		else
		{
			qc::VR_AG_Decode (wid);
			int t90 = qc::WeaponInst_New (qc::VR_AG_ClipSize (G->vr_ag_dec_wid)).ofs ();
			glm::vec3 v0 = (E (p)->origin + (fw * 60.0f)) + glm::vec3 (0.0f, 0.0f, -16.0f);
			glm::vec3 v1 = fw * 120.0f;
			float t0 = QF (t90);
			float t91 = qc::WeaponIdToThrowDamage (G->vr_ag_dec_wid);
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = t91;
			G->vr_agbt_src = Ent (
			    QCALLI (qc::CreateThrownWeapon,
			            p,
			            G->vr_ag_dec_wid,
			            G->vr_ag_dec_flags,
			            t0,
			            v0,
			            E (p)->angles,
			            v1,
			            glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
	}
	G->vr_agt_grunt = Ent (g_);
	G->vr_agbt_val = E (g_)->vr_ag_pickups;
}

// vr_armedgrunt_bugs_test.qc:110
void VR_AGBT_Pickup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Pickup);
	float t1;
	float t2;
	float t0;
	int g_ = G->vr_agt_grunt.ofs ();
	int p = G->vr_agt_player.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agbt_count = 2 * VR_AGBT_MELEE * VR_AGBT_SOURCES;
		G->vr_agbt_count = 48.0f;
		G->vr_agbt_keep = qbi::cvar_hget (G->cvarh_scratch1);
		G->vr_agbt_case = G->vr_agbt_keep > 0.0f ? G->vr_agbt_keep - 1.0f : 0.0f;
		G->vr_agbt_val2 = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		G->vr_agt_step = 1.0f;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if ((G->vr_agbt_case >= G->vr_agbt_count) ||
		    ((G->vr_agbt_keep > 0.0f) && (G->vr_agbt_case != (G->vr_agbt_keep - 1.0f))))
		{
			qc::VR_Test_VerdictPart (qstr::pickups);
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agbt_val2).bits ())));
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			return;
		}
		qc::VR_AGBT_PickupBegin (G->vr_agbt_case);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 15.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if ((G->vr_agbt_kd_at > 0.0f) && (G->time >= G->vr_agbt_kd_at))
		{
			// (floored: VR_AG_FallDrop lets it go, or it keeps it through the fall)
			G->vr_agbt_kd_at = 0.0f - G->time;
			qc::VR_Knockdown_Start (Ent (g_));
		}
		float kept = G->vr_agbt_kd_at < 0.0f && G->time > (6.0f - G->vr_agbt_kd_at) && E (g_)->vr_ag_prop.bits () &&
		             !E (g_)->vr_knockdown && (E (g_)->vr_ag_pickups <= G->vr_agbt_val);
		if ((E (g_)->vr_ag_pickups <= G->vr_agbt_val || G->time < (E (g_)->vr_ag_took_grab + 0.800000012f)) &&
		    (G->time < G->vr_agt_until) && (E (g_)->health > 0.0f) && (!kept))
		{
			return;
		}
		qc::VR_AGBT_Decode (G->vr_agbt_case);
		float kind = G->vr_agbt_kind;
		float wid = G->vr_agbt_wid;
		int pr = E (g_)->vr_ag_prop.ofs ();
		// (the spawn path's prop, the same weapon: its model's index)
		int fresh = qc::VR_AGT_Spawn (wid, 320.0f).ofs ();
		float spawned = E (E (fresh)->vr_ag_prop)->modelindex;
		int want = E (E (fresh)->vr_ag_prop)->model.id ();
		qc::VR_AGT_Remove (Ent (fresh));
		float d = pr ? qbi::vlen (E (pr)->origin - E (g_)->origin) : -1.0f;
		if ((E (g_)->vr_ag_pickups <= G->vr_agbt_val) && (!kept))
		{
			int s = G->vr_agbt_src.ofs ();
			int ternary_77513 = s ? E (s)->classname.id () : qstr::gone.id ();
			t0 = qc::VR_EnemyWeapons_Spared (Ent (s));
			t1 = qc::VR_AG_Shunned (Ent (g_), Ent (s));
			F (OFS_RETURN) = qbi::vlen (E (s)->origin - E (g_)->origin);
			int why = bi::sprintf (qstr::pickup_case_g_not_taken_its,
			                       G->vr_agbt_case,
			                       ternary_77513,
			                       E (s)->vr_drop_fade,
			                       t0,
			                       t1,
			                       F (OFS_RETURN))
			              .id ();
			bi::sprintf (qstr::sought_g_enemy_s_knockdown_g,
			             float (E (g_)->vr_ag_seek.ofs () == s),
			             E (E (g_)->enemy)->classname.bits (),
			             E (g_)->vr_knockdown,
			             E (E (g_)->vr_ag_seek)->classname.bits ());
			why = bi::strcat (Str (why), Str (QI (F (OFS_RETURN)))).id ();
			bi::sprintf (qstr::it_at_v_the_weapon_at, E (g_)->origin, E (s)->origin);
			qc::VR_AGT_Print (Str (QI (bi::strcat (Str (why), Str (QI (F (OFS_RETURN)))).bits ())));
		}
		qc::VR_AG_Decode (wid);
		int ternary_77515 = kind != 0.0f ? qstr::enforcer.id () : qstr::grunt.id ();
		t0 = qc::WeaponNameOf (G->vr_ag_dec_wid, G->vr_ag_dec_flags).bits ();
		int t90 = qc::VR_AGBT_Source (G->vr_agbt_srcn).id ();
		t1 = E (g_)->vr_ag_pickups - G->vr_agbt_val;
		// (sprintf: 8 values at most)
		int what = bi::sprintf (qstr::pickup_s_s_s_g_pickups,
		                        ternary_77515,
		                        t0,
		                        QF (t90),
		                        t1,
		                        pr ? E (pr)->model.id () : qstr::none.id ())
		               .id ();
		// pr.modelindex, spawned, pr.effects, pr.alpha, d, vr_agbt_src ? vr_agbt_src.vr_stick_kind : 0), pr && pr.modelindex > 0 && pr.modelindex == spawned && pr.model =
		t0 = bi::sprintf (qstr::s_index_g_spawned_g_effects,
		                  what,
		                  E (pr)->modelindex,
		                  spawned,
		                  E (pr)->effects,
		                  E (pr)->alpha,
		                  d,
		                  G->vr_agbt_src ? E (G->vr_agbt_src)->vr_stick_kind : 0.0f)
		         .bits ();
		if (pr)
		{
			t1 = E (pr)->modelindex > 0.0f;
		}
		t1 = (QF (pr) && t1 && (E (pr)->modelindex == spawned) && QCPP_SEQ (E (pr)->model, want) &&
		      (float)((int)E (pr)->effects & (int)qk::VR_AG_EF_HELD)) &&
		     (E (pr)->alpha == 0.0f || E (pr)->alpha >= 0.5f) && float (d < 64.0f);
		if (QI (t1))
		{
			t2 = (E (g_)->vr_ag_pickups > G->vr_agbt_val) || kept;
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
		if (G->vr_agbt_keep > 0.0f)
		{
			// (left standing for an eyeshot)
			G->vr_agbt_case = G->vr_agbt_count;
			G->vr_agt_step = 1.0f;
			return;
		}
		qc::VR_AGT_Remove (Ent (g_));
		G->vr_agbt_case = G->vr_agbt_case + 1.0f;
		G->vr_agt_step = 1.0f;
	}
}

// vr_armedgrunt_bugs_test.qc:194
float VR_AGBT_WalkWid (float i)
{
	const FnFrame frame (fnum::VR_AGBT_WalkWid);
	if (i < 5.0f)
	{
		return qc::VR_AGBT_MeleeWid (i);
	}
	if (i == 5.0f)
	{
		return -1.0f;
	}
	if (i == 6.0f)
	{
		return WID_SHOTGUN;
	}
	return WID_NAILGUN;
}

// vr_armedgrunt_bugs_test.qc:202
void VR_AGBT_WalkIn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_WalkIn);
	int g_ = G->vr_agt_grunt.ofs ();
	int p = G->vr_agt_player.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agbt_count = 8.0f;
		G->vr_agbt_case = 0.0f;
		G->vr_agbt_val2 = 0.0f;
		G->vr_agt_step = 1.0f;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (G->vr_agbt_case >= G->vr_agbt_count)
		{
			bi::sprintf (qstr::walkin_g_drops, G->vr_agbt_val2);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agbt_val2 == 0.0f));
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			return;
		}
		qc::VR_AGT_ClearWeapons ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGBT_WalkWid (G->vr_agbt_case), 90.0f);
		G->vr_agbt_val = G->vr_ag_player_dmg;
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.400000006f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 10.0f;
		return;
	}
	if (G->time < G->vr_agt_until && E (g_)->health > 0.0f)
	{
		glm::vec3 to = E (g_)->origin - E (p)->origin;
		to.z = 0.0f;
		if (qbi::vlen (to) > 24.0f && (float)((int)E (p)->flags & (int)qk::FL_ONGROUND))
		{
			to = qbi::normalize (to) * 200.0f;
			QSETF (p, fld::velocity_x, 729192, to.x);
			QSETF (p, fld::velocity_y, 729194, to.y);
		}
		return;
	}
	int t90 = qc::VR_AGT_Name (qc::VR_AGBT_WalkWid (G->vr_agbt_case)).id ();
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::walkin_s_g_disarms_g_blows,
	                                        QF (t90),
	                                        E (g_)->vr_ag_disarms,
	                                        E (g_)->vr_ag_strikes,
	                                        G->vr_ag_player_dmg - G->vr_agbt_val)
	                               .bits ())));
	G->vr_agbt_val2 = G->vr_agbt_val2 + E (g_)->vr_ag_disarms;
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agbt_case = G->vr_agbt_case + 1.0f;
	G->vr_agt_step = 1.0f;
}

// vr_armedgrunt_bugs_test.qc:258
float VR_AGBT_GunWid (float i)
{
	const FnFrame frame (fnum::VR_AGBT_GunWid);
	if (i == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 2.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	return WID_GRUNTGUN;
}

// vr_armedgrunt_bugs_test.qc:266
void VR_AGBT_RowRemove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_RowRemove);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		float t0 = F (g::vr_agbt_row + game::arrayIndex (k, 8));
		if (QI (t0))
		{
			t1 = E (game::at (G->vr_agbt_row, k))->vr_ag;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (game::at (G->vr_agbt_row, k))->health;
			t1 = t1 > 0.0f;
		}
		if (t0 && t1)
		{
			qc::VR_AGT_Remove (Ent (QI (F (g::vr_agbt_row + game::arrayIndex (k, 8)))));
		}
		game::ref (G->vr_agbt_row, k) = G->world.ofs ();
		k = k + 1.0f;
	}
}

// vr_armedgrunt_bugs_test.qc:279
void VR_AGBT_Friendly ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Friendly);
	float k;
	int p = G->vr_agt_player.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agbt_care = qbi::cvar_hget (G->cvarh_vr_agrunt_friendly_care);
		G->vr_agbt_case = 0.0f;
		G->vr_agt_step = 1.0f;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_ClearWeapons ();
		// (a tunable)
		bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_friendly_care_g, G->vr_agbt_case == 0.0f ? 0.0f : G->vr_agbt_care));
		bi::makevectors (E (p)->angles);
		glm::vec3 side = G->v_right;
		side.z = 0.0f;
		side = qbi::normalize (side);
		glm::vec3 keep = E (p)->origin;
		k = 0.0f;
		while (frame.turn () && (k < 4.0f))
		{
			bi::setorigin (Ent (p), keep + (side * ((k - 1.5f) * 70.0f)));
			I (OFS_RETURN) = qc::VR_AGT_Spawn (qc::VR_AGBT_GunWid (k), 420.0f).ofs ();
			game::ref (G->vr_agbt_row, k) = QI (F (OFS_RETURN));
			// Each shooter aims at the player at the centre, not straight ahead.
			// Put the blocker on that ray at its own distance from the player.
			bi::setorigin (Ent (p), keep + side * ((k - 1.5f) * 70.0f * (200.0f / 420.0f)));
			float t0 = k + 4.0f;
			int t90 = qc::VR_AGT_Spawn (-1.0f, 200.0f).ofs ();
			F (OFS_PARM0) = t0;
			F (OFS_PARM1) = QF (t90);
			game::ref (G->vr_agbt_row, F (OFS_PARM0)) = I (OFS_PARM1);
			// (they stand there: never killed by a stray shot)
			Ent (game::at (G->vr_agbt_row, k + 4.0f)).set (&qfields::health, 1000.0f);
			k = k + 1.0f;
		}
		bi::setorigin (Ent (p), keep);
		G->vr_agbt_val = G->vr_ag_ff_hits;
		G->vr_agbt_val2 = G->vr_ag_ff_dmg;
		G->vr_agt_dmg0 = G->vr_ag_player_dmg;
		G->vr_agt_clip = G->vr_ag_shots_fired;
		G->vr_agt_index = G->vr_ag_ff_held;
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.400000006f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		k = 0.0f;
		while (frame.turn () && (k < 4.0f))
		{
			qc::VR_AGT_Hunt (Ent (QI (F (g::vr_agbt_row + game::arrayIndex (k, 8)))));
			k = k + 1.0f;
		}
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 15.0f;
		return;
	}
	k = 4.0f;
	while (frame.turn () && (k < 8.0f))
	{
		int f = game::at (G->vr_agbt_row, k);
		if (E (f)->health > 0.0f)
		{
			Ent (f).set (&qfields::nextthink, G->time + 0.200000003f);
			Ent (f).set (&qfields::enemy, G->world);
			QSETV3 (f, fld::velocity_x, 729359, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		k = k + 1.0f;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	float hits = G->vr_ag_ff_hits - G->vr_agbt_val;
	float pdmg = G->vr_ag_player_dmg - G->vr_agt_dmg0;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_friendly_care);
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::friendly_care_g_g_friendly_hits,
	                 F (OFS_RETURN),
	                 hits,
	                 G->vr_ag_ff_dmg - G->vr_agbt_val2,
	                 G->vr_ag_shots_fired - G->vr_agt_clip,
	                 G->vr_ag_ff_held - G->vr_agt_index,
	                 pdmg)
	        .bits ())));
	qc::VR_AGBT_RowRemove ();
	if (G->vr_agbt_case == 0.0f)
	{
		// (the first run's hits; not the tally's vr_test_fail, which counts failed checks)
		G->vr_agbt_careless = hits;
		G->vr_agbt_case = 1.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	bi::sprintf (qstr::friendly_fire_g_hits_careless_g, G->vr_agbt_careless, hits, pdmg);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
	                  float (((hits < G->vr_agbt_careless) || (G->vr_agbt_careless == 0.0f)) && (pdmg > 0.0f)));
	bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_friendly_care_g, G->vr_agbt_care));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_bugs_test.qc:363
void VR_AGBT_Crowd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Crowd);
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (E (p)->angles);
	glm::vec3 side = G->v_right;
	side.z = 0.0f;
	side = qbi::normalize (side);
	glm::vec3 keep = E (p)->origin;
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		bi::setorigin (Ent (p),
		               keep + (side *
		                       ((((k - (4.0f * qbi::floor (k / 4.0f))) - 1.5f) * 64.0f) + (k >= 4.0f ? 20.0f : 0.0f))));
		float t2 = qc::VR_AGBT_GunWid (k - (4.0f * qbi::floor (k / 4.0f)));
		qc::VR_AGT_Hunt (Ent (QI (qc::VR_AGT_Spawn (t2, k >= 4.0f ? 460.0f : 300.0f).bits ())));
		k = k + 1.0f;
	}
	bi::setorigin (Ent (p), keep);
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_bugs_test.qc:382
void VR_AGBT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGBT_Frame);
	if (t == 61.0f)
	{
		qc::VR_AGBT_Pickup ();
		return;
	}
	if (t == 62.0f)
	{
		qc::VR_AGBT_WalkIn ();
		return;
	}
	if (t == 63.0f)
	{
		qc::VR_AGBT_Friendly ();
		return;
	}
	if (t == 64.0f)
	{
		qc::VR_AGBT_Crowd ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
