// vr_armedgrunt_bugs_test.cpp -- the game code of QuakeC's vr_armedgrunt_bugs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_bugs_test.h"
#include "game_fields.h"
#include "game_ent.h"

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
namespace qb
{
} // namespace qb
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// vr_armedgrunt_bugs_test.qc:23
void ArrayGet_vr_agbt_row (float __indexg)
{
	QCPP_ENTERF (25090);
	// entity vr_agbt_row[8];  // test 63: four gunners, four friends
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_agbt_row);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_agbt_row + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_agbt_row + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_agbt_row + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_agbt_row + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_agbt_row + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_agbt_row + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_agbt_row + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_agbt_row + 7);
	return;
}

// vr_armedgrunt_bugs_test.qc:23
void ArraySet_vr_agbt_row (float indexs___, int value___)
{
	QCPP_ENTERF (25091);
	// entity vr_agbt_row[8];  // test 63: four gunners, four friends
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_agbt_row[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_agbt_row[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_agbt_row[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_agbt_row[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_agbt_row[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_agbt_row[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_agbt_row[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_agbt_row[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_armedgrunt_bugs_test.qc:26
float VR_AGBT_MeleeWid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_MeleeWid);
	// if(i == 0) { return WID_AXE; }
	if (i == 0.0f)
	{
		return 2.0f;
	}
	// if(i == 1) { return WID_SWORD; }
	if (i == 1.0f)
	{
		return 13.0f;
	}
	// if(i == 2) { return WID_CROWBAR; }
	if (i == 2.0f)
	{
		return 17.0f;
	}
	// if(i == 3) { return WID_CHAINSAW; }
	if (i == 3.0f)
	{
		return 14.0f;
	}
	// if(i == 4) { return WID_MJOLNIR; }
	if (i == 4.0f)
	{
		return 3.0f;
	}
	// return VR_AG_CODE_DAGGER; // (the knight's sword of the dagger's kind: VR_AG_Decode)
	return G->ad_PARTICLE_STYLE_MEGAH;
}

// vr_armedgrunt_bugs_test.qc:36
Str VR_AGBT_Source (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Source);
	int ternary, ternary_77501, ternary_77502;
	// return s == 0 ? "lying" : s == 1 ? "after its disarm" : s == 2 ? "thrown by you" : "after a knockdown";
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
	// vr_agbt_wid = VR_AGBT_MeleeWid(floor(c / VR_AGBT_SOURCES) - VR_AGBT_MELEE * vr_agbt_kind);
	G->vr_agbt_wid = qc::VR_AGBT_MeleeWid (
	    qbi::floor (c / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) - (G->QVR_HS_RIGHT_HIP_HOLSTER_ * G->vr_agbt_kind));
	// vr_agbt_srcn = c - VR_AGBT_SOURCES * floor(c / VR_AGBT_SOURCES);
	G->vr_agbt_srcn = c - (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ * qbi::floor (c / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// };
}

// vr_armedgrunt_bugs_test.qc:56
void VR_AGBT_PickupBegin (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_PickupBegin);
	float wid, src, t0;
	int p, g_, dropper;
	glm::vec3 fw, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// VR_AGBT_Decode(c);
	qc::VR_AGBT_Decode (c);
	// float wid = vr_agbt_wid;
	wid = G->vr_agbt_wid;
	// float src = vr_agbt_srcn;
	src = G->vr_agbt_srcn;
	// cvar_set("vr_agrunt_test_kind", ftos(vr_agbt_kind));
	bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agbt_kind).bits ())));
	// VR_AGT_ClearWeapons();
	qc::VR_AGT_ClearWeapons ();
	// p.flags = p.flags | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// vr_agbt_kd_at = 0;
	G->vr_agbt_kd_at = 0.0f;
	// if(src == 1 || src == 3)
	if ((src == 1.0f) || (src == 3.0f))
	{
		// g = VR_AGT_Spawn(wid, 160);
		g_ = qc::VR_AGT_Spawn (wid, 160.0f).ofs ();
		// if(src == 1)
		if (src == 1.0f)
		{
			// VR_AG_Disarm(g, '0 1 0', 60, "the test");
			qc::VR_AG_Disarm (Ent (g_), glm::vec3 (0.0f, 1.0f, 0.0f), 60.0f, qstr::the_test);
			// else
			// vr_agbt_kd_at = time + 0.5; // (floored then: it lets go, gets up, takes it back)
		}
		else
		{
			G->vr_agbt_kd_at = G->time + 0.5f;
			// vr_agbt_src = world;
		}
		G->vr_agbt_src = G->world;
		// else
		// g = VR_AGT_Spawn(-1, 200);
	}
	else
	{
		g_ = qc::VR_AGT_Spawn (-1.0f, 200.0f).ofs ();
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vector fw = v_forward;
		fw = G->v_forward;
		// fw_z = 0;
		fw.z = 0.0f;
		// fw = normalize(fw);
		fw = qbi::normalize (fw);
		// if(src == 0)
		if (src == 0.0f)
		{
			// p.angles_y = p.angles_y + 25;
			QSETF (p, fld::angles_y, 728812, E (p)->angles.y + 25.0f);
			// entity dropper = VR_AGT_Spawn(wid, 150); // (another dropping it: it lies there)
			dropper = qc::VR_AGT_Spawn (wid, 150.0f).ofs ();
			// p.angles_y = p.angles_y - 25;
			QSETF (p, fld::angles_y, 728820, E (p)->angles.y - 25.0f);
			// vr_agbt_src = VR_AG_DropHeld(dropper, '0 0 0');
			G->vr_agbt_src = qc::VR_AG_DropHeld (Ent (dropper), glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_AGT_Remove(dropper);
			qc::VR_AGT_Remove (Ent (dropper));
			// else
			// VR_AG_Decode(wid); // (a code: the dagger's)
		}
		else
		{
			qc::VR_AG_Decode (wid);
			// vr_agbt_src = CreateThrownWeapon(p, vr_ag_dec_wid, vr_ag_dec_flags, WeaponInst_New(VR_AG_ClipSize(vr_ag_dec_wid)),
			I (OFS_RETURN) = qc::WeaponInst_New (qc::VR_AG_ClipSize (G->vr_ag_dec_wid)).ofs ();
			// p.origin + fw * 60 + '0 0 -16', p.angles, fw * 120, '0 0 0', FALSE, FALSE,
			v0 = (E (p)->origin + (fw * 60.0f)) + glm::vec3 (0.0f, 0.0f, -16.0f);
			v1 = fw * 120.0f;
			// WeaponIdToThrowDamage(vr_ag_dec_wid));
			t0 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::WeaponIdToThrowDamage (G->vr_ag_dec_wid);
			F (54559) = G->cVR_OffHand;
			F (54562) = G->cVR_OffHand;
			F (54605) = F (OFS_RETURN);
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
			// vr_agt_grunt = g;
		}
	}
	G->vr_agt_grunt = Ent (g_);
	// vr_agbt_val = g.vr_ag_pickups;
	G->vr_agbt_val = E (g_)->vr_ag_pickups;
	// };
}

// vr_armedgrunt_bugs_test.qc:110
void VR_AGBT_Pickup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Pickup);
	float t1 = F (77519); // (read before written on a path: the VM's slot)
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float ternary, kept, kind, wid, spawned, d, ternary_77510, ternary_77517, t0;
	int g_, p, pr, fresh, want, s, why, ternary_77513, what, ternary_77515, ternary_77516;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agbt_count = 2 * VR_AGBT_MELEE * VR_AGBT_SOURCES;
		G->vr_agbt_count = 48.0f;
		// vr_agbt_keep = cvar_hget(cvarh_scratch1);
		G->vr_agbt_keep = qbi::cvar_hget (G->cvarh_scratch1);
		// vr_agbt_case = vr_agbt_keep > 0 ? vr_agbt_keep - 1 : 0;
		if (G->vr_agbt_keep > 0.0f)
		{
			ternary = G->vr_agbt_keep - 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_agbt_case = ternary;
		// vr_agbt_val2 = cvar_hget(cvarh_vr_agrunt_test_kind);
		G->vr_agbt_val2 = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(vr_agbt_case >= vr_agbt_count || (vr_agbt_keep > 0 && vr_agbt_case != vr_agbt_keep - 1))
		t0 = G->vr_agbt_case >= G->vr_agbt_count;
		if (!QI (t0))
		{
			t1 = G->vr_agbt_keep > 0.0f;
			if (QI (t1))
			{
				t2 = G->vr_agbt_case != (G->vr_agbt_keep - 1.0f);
			}
			t1 = t1 && t2;
		}
		if (t0 || t1)
		{
			// VR_Test_VerdictPart("pickups:");
			qc::VR_Test_VerdictPart (qstr::pickups);
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// cvar_set("vr_agrunt_test_kind", ftos(vr_agbt_val2));
			bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agbt_val2).bits ())));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// VR_AGBT_PickupBegin(vr_agbt_case);
		qc::VR_AGBT_PickupBegin (G->vr_agbt_case);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 15;
		G->vr_agt_until = G->time + 15.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(vr_agbt_kd_at > 0 && time >= vr_agbt_kd_at)
		t1 = G->time >= G->vr_agbt_kd_at;
		if ((G->vr_agbt_kd_at > 0.0f) && t1)
		{
			// vr_agbt_kd_at = -time; // (floored: VR_AG_FallDrop lets it go, or it keeps it through the fall)
			G->vr_agbt_kd_at = 0.0f - G->time;
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start (Ent (g_));
		}
		// float kept = vr_agbt_kd_at < 0 && time > 6 - vr_agbt_kd_at && g.vr_ag_prop && !g.vr_knockdown &&
		t0 = G->vr_agbt_kd_at < 0.0f && G->time > (6.0f - G->vr_agbt_kd_at);
		t1 = E (g_)->vr_ag_prop.bits ();
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_knockdown;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// g.vr_ag_pickups <= vr_agbt_val;
			t1 = E (g_)->vr_ag_pickups <= G->vr_agbt_val;
		}
		kept = t0 && t1;
		// if((g.vr_ag_pickups <= vr_agbt_val || time < g.vr_ag_took_grab + 0.8) && time < vr_agt_until && g.health > 0 &&
		t0 = E (g_)->vr_ag_pickups <= G->vr_agbt_val || G->time < (E (g_)->vr_ag_took_grab + 0.800000012f);
		t1 = G->time < G->vr_agt_until;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (g_)->health > 0.0f;
		}
		t0 = t0 && t1;
		// !kept)
		if (t0 && (!kept))
		{
			// return;
			return;
		}
		// VR_AGBT_Decode(vr_agbt_case);
		qc::VR_AGBT_Decode (G->vr_agbt_case);
		// float kind = vr_agbt_kind;
		kind = G->vr_agbt_kind;
		// float wid = vr_agbt_wid;
		wid = G->vr_agbt_wid;
		// entity pr = g.vr_ag_prop;
		pr = E (g_)->vr_ag_prop.ofs ();
		// entity fresh = VR_AGT_Spawn(wid, 320); // (the spawn path's prop, the same weapon: its model's index)
		fresh = qc::VR_AGT_Spawn (wid, 320.0f).ofs ();
		// float spawned = fresh.vr_ag_prop.modelindex;
		spawned = E (E (fresh)->vr_ag_prop)->modelindex;
		// string want = fresh.vr_ag_prop.model;
		want = E (E (fresh)->vr_ag_prop)->model.id ();
		// VR_AGT_Remove(fresh);
		qc::VR_AGT_Remove (Ent (fresh));
		// float d = pr ? vlen(pr.origin - g.origin) : -1;
		if (pr)
		{
			t0 = qbi::vlen (E (pr)->origin - E (g_)->origin);
			ternary_77510 = t0;
		}
		else
		{
			ternary_77510 = -1.0f;
		}
		d = ternary_77510;
		// if(g.vr_ag_pickups <= vr_agbt_val && !kept)
		if ((E (g_)->vr_ag_pickups <= G->vr_agbt_val) && (!kept))
		{
			// entity s = vr_agbt_src;
			s = G->vr_agbt_src.ofs ();
			// vr_agbt_case, s ? s.classname : "gone", s.vr_drop_fade, VR_EnemyWeapons_Spared(s), VR_AG_Shunned(g, s),
			if (s)
			{
				ternary_77513 = E (s)->classname.id ();
			}
			else
			{
				ternary_77513 = qstr::gone.id ();
			}
			t0 = qc::VR_EnemyWeapons_Spared (Ent (s));
			// vlen(s.origin - g.origin));
			t1 = qc::VR_AG_Shunned (Ent (g_), Ent (s));
			F (OFS_RETURN) = qbi::vlen (E (s)->origin - E (g_)->origin);
			why = bi::sprintf (qstr::pickup_case_g_not_taken_its,
			                   G->vr_agbt_case,
			                   ternary_77513,
			                   E (s)->vr_drop_fade,
			                   t0,
			                   t1,
			                   F (OFS_RETURN))
			          .id ();
			// why = strcat(why, sprintf("sought %g, enemy %s, knockdown %g, the weapon it seeks %s", g.vr_ag_seek == s,
			// g.enemy.classname, g.vr_knockdown, g.vr_ag_seek.classname));
			bi::sprintf (qstr::sought_g_enemy_s_knockdown_g,
			             float (E (g_)->vr_ag_seek.ofs () == s),
			             E (E (g_)->enemy)->classname.bits (),
			             E (g_)->vr_knockdown,
			             E (E (g_)->vr_ag_seek)->classname.bits ());
			why = bi::strcat (Str (why), Str (QI (F (OFS_RETURN)))).id ();
			// VR_AGT_Print(strcat(why, sprintf(" (it at %v, the weapon at %v)", g.origin, s.origin)));
			bi::sprintf (qstr::it_at_v_the_weapon_at, E (g_)->origin, E (s)->origin);
			qc::VR_AGT_Print (Str (QI (bi::strcat (Str (why), Str (QI (F (OFS_RETURN)))).bits ())));
		}
		// VR_AG_Decode(wid);
		qc::VR_AG_Decode (wid);
		// string what = sprintf("pickup %s %s %s: %g pickups, model %s", kind ? "enforcer" : "grunt",
		if (kind != 0.0f)
		{
			ternary_77515 = qstr::enforcer.id ();
		}
		else
		{
			ternary_77515 = qstr::grunt.id ();
			// WeaponNameOf(vr_ag_dec_wid, vr_ag_dec_flags),
		}
		// VR_AGBT_Source(vr_agbt_srcn), g.vr_ag_pickups - vr_agbt_val,
		t0 = qc::WeaponNameOf (G->vr_ag_dec_wid, G->vr_ag_dec_flags).bits ();
		I (OFS_RETURN) = qc::VR_AGBT_Source (G->vr_agbt_srcn).id ();
		t1 = E (g_)->vr_ag_pickups - G->vr_agbt_val;
		// pr ? pr.model : "none"); // (sprintf: 8 values at most)
		t2 = F (OFS_RETURN);
		if (pr)
		{
			ternary_77516 = E (pr)->model.id ();
		}
		else
		{
			ternary_77516 = qstr::none.id ();
		}
		what = bi::sprintf (qstr::pickup_s_s_s_g_pickups, ternary_77515, t0, t2, t1, ternary_77516).id ();
		// pr.modelindex, spawned, pr.effects, pr.alpha, d, vr_agbt_src ? vr_agbt_src.vr_stick_kind : 0), pr && pr.modelindex > 0 && pr.modelindex == spawned && pr.model =
		if (G->vr_agbt_src)
		{
			ternary_77517 = E (G->vr_agbt_src)->vr_stick_kind;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		t0 = bi::sprintf (qstr::s_index_g_spawned_g_effects, what, E (pr)->modelindex, spawned, E (pr)->effects, E (pr)->alpha, d, ternary_77517)
		         .bits ();
		if (pr)
		{
			t1 = E (pr)->modelindex > 0.0f;
		}
		t1 = QF (pr) && t1;
		if (QI (t1))
		{
			t2 = E (pr)->modelindex == spawned;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = QCPP_SEQ (E (pr)->model, want);
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			// (pr.effects & VR_AG_EF_HELD) && (pr.alpha == 0 || pr.alpha >= 0.5) && d < 64 &&
			t2 = (float)((int)E (pr)->effects & (int)G->VR_HANDGUARD_MAIN_);
		}
		t1 = (t1 && t2) && (E (pr)->alpha == 0.0f || E (pr)->alpha >= 0.5f);
		t2 = d < 64.0f;
		t1 = t1 && t2;
		if (QI (t1))
		{
			// (g.vr_ag_pickups > vr_agbt_val || kept));
			t2 = (E (g_)->vr_ag_pickups > G->vr_agbt_val) || kept;
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
		// if(vr_agbt_keep > 0)
		if (G->vr_agbt_keep > 0.0f)
		{
			// vr_agbt_case = vr_agbt_count; // (left standing for an eyeshot)
			G->vr_agbt_case = G->vr_agbt_count;
			// vr_agt_step = 1;
			G->vr_agt_step = 1.0f;
			// return;
			return;
		}
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agbt_case = vr_agbt_case + 1;
		G->vr_agbt_case = G->vr_agbt_case + 1.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// };
}

// vr_armedgrunt_bugs_test.qc:194
float VR_AGBT_WalkWid (float i)
{
	const FnFrame frame (fnum::VR_AGBT_WalkWid);
	// if(i < 5) { return VR_AGBT_MeleeWid(i); }
	if (i < 5.0f)
	{
		return qc::VR_AGBT_MeleeWid (i);
	}
	// if(i == 5) { return -1; }
	if (i == 5.0f)
	{
		return -1.0f;
	}
	// if(i == 6) { return WID_SHOTGUN; }
	if (i == 6.0f)
	{
		return 4.0f;
	}
	// return WID_NAILGUN;
	return 6.0f;
}

// vr_armedgrunt_bugs_test.qc:202
void VR_AGBT_WalkIn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_WalkIn);
	int g_, p;
	glm::vec3 to;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agbt_count = 8;
		G->vr_agbt_count = 8.0f;
		// vr_agbt_case = 0;
		G->vr_agbt_case = 0.0f;
		// vr_agbt_val2 = 0;
		G->vr_agbt_val2 = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(vr_agbt_case >= vr_agbt_count)
		if (G->vr_agbt_case >= G->vr_agbt_count)
		{
			// VR_AGT_Check(sprintf("walkin: %g drops:", vr_agbt_val2), vr_agbt_val2 == 0);
			bi::sprintf (qstr::walkin_g_drops, G->vr_agbt_val2);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agbt_val2 == 0.0f));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// vr_agt_grunt = VR_AGT_Spawn(VR_AGBT_WalkWid(vr_agbt_case), 90);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGBT_WalkWid (G->vr_agbt_case), 90.0f);
		// vr_agbt_val = vr_ag_player_dmg;
		G->vr_agbt_val = G->vr_ag_player_dmg;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.4;
		G->vr_agt_until = G->time + 0.400000006f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 10;
		G->vr_agt_until = G->time + 10.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && g.health > 0)
	if (G->time < G->vr_agt_until && E (g_)->health > 0.0f)
	{
		// vector to = g.origin - p.origin;
		to = E (g_)->origin - E (p)->origin;
		// to_z = 0;
		to.z = 0.0f;
		// if(vlen(to) > 24 && (p.flags & FL_ONGROUND))
		if (qbi::vlen (to) > 24.0f && (float)((int)E (p)->flags & (int)G->FL_ONGROUND_))
		{
			// to = normalize(to) * 200;
			to = qbi::normalize (to) * 200.0f;
			// p.velocity_x = to_x;
			QSETF (p, fld::velocity_x, 729192, to.x);
			// p.velocity_y = to_y;
			QSETF (p, fld::velocity_y, 729194, to.y);
		}
		// return;
		return;
	}
	// VR_AGT_Print(sprintf("walkin %s: %g disarms, %g blows, %g damage to you", VR_AGT_Name(VR_AGBT_WalkWid(vr_agbt_case)),
	I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGBT_WalkWid (G->vr_agbt_case)).id ();
	// g.vr_ag_disarms, g.vr_ag_strikes, vr_ag_player_dmg - vr_agbt_val));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::walkin_s_g_disarms_g_blows,
	                                        F (OFS_RETURN),
	                                        E (g_)->vr_ag_disarms,
	                                        E (g_)->vr_ag_strikes,
	                                        G->vr_ag_player_dmg - G->vr_agbt_val)
	                               .bits ())));
	// vr_agbt_val2 = vr_agbt_val2 + g.vr_ag_disarms;
	G->vr_agbt_val2 = G->vr_agbt_val2 + E (g_)->vr_ag_disarms;
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agbt_case = vr_agbt_case + 1;
	G->vr_agbt_case = G->vr_agbt_case + 1.0f;
	// vr_agt_step = 1;
	G->vr_agt_step = 1.0f;
	// };
}

// vr_armedgrunt_bugs_test.qc:258
float VR_AGBT_GunWid (float i)
{
	const FnFrame frame (fnum::VR_AGBT_GunWid);
	// if(i == 0) { return WID_SHOTGUN; }
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) { return WID_NAILGUN; }
	if (i == 1.0f)
	{
		return 6.0f;
	}
	// if(i == 2) { return WID_SUPER_SHOTGUN; }
	if (i == 2.0f)
	{
		return 5.0f;
	}
	// return WID_GRUNTGUN;
	return 15.0f;
}

// vr_armedgrunt_bugs_test.qc:266
void VR_AGBT_RowRemove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_RowRemove);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float k, t0;
	// for(k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 8.0f))
			break;
		// if(vr_agbt_row[k] && vr_agbt_row[k].vr_ag && vr_agbt_row[k].health > 0)
		t0 = (qc::ArrayGet_vr_agbt_row (k), F (OFS_RETURN));
		if (QI (t0))
		{
			t1 = E ((qc::ArrayGet_vr_agbt_row (k), I (OFS_RETURN)))->vr_ag;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E ((qc::ArrayGet_vr_agbt_row (k), I (OFS_RETURN)))->health;
			t1 = t1 > 0.0f;
		}
		if (t0 && t1)
		{
			// VR_AGT_Remove(vr_agbt_row[k]);
			qc::VR_AGT_Remove (Ent (QI ((qc::ArrayGet_vr_agbt_row (k), F (OFS_RETURN)))));
		}
		// vr_agbt_row[k] = world;
		qc::ArraySet_vr_agbt_row (k, G->world.ofs ());
		// }
		k = k + 1.0f;
	}
	// };
}

// vr_armedgrunt_bugs_test.qc:279
void VR_AGBT_Friendly ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Friendly);
	float k, ternary, hits, pdmg, t0;
	int p, f;
	glm::vec3 side, keep;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agbt_care = cvar_hget(cvarh_vr_agrunt_friendly_care);
		G->vr_agbt_care = qbi::cvar_hget (G->cvarh_vr_agrunt_friendly_care);
		// vr_agbt_case = 0;
		G->vr_agbt_case = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// localcmd(sprintf("tune vr_agrunt_friendly_care %g\n", vr_agbt_case == 0 ? 0 : vr_agbt_care)); // (a tunable)
		if (G->vr_agbt_case == 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = G->vr_agbt_care;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_friendly_care_g, ternary));
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vector side = v_right;
		side = G->v_right;
		// side_z = 0;
		side.z = 0.0f;
		// side = normalize(side);
		side = qbi::normalize (side);
		// vector keep = p.origin;
		keep = E (p)->origin;
		// for(k = 0; k < 4; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 4.0f))
				break;
			// setorigin(p, keep + side * ((k - 1.5) * 70));
			bi::setorigin (Ent (p), keep + (side * ((k - 1.5f) * 70.0f)));
			// vr_agbt_row[k] = VR_AGT_Spawn(VR_AGBT_GunWid(k), 420);
			I (OFS_RETURN) = qc::VR_AGT_Spawn (qc::VR_AGBT_GunWid (k), 420.0f).ofs ();
			qc::ArraySet_vr_agbt_row (k, QI (F (OFS_RETURN)));
			// Each shooter aims at the player at the centre, not straight ahead.
			// Put the blocker on that ray at its own distance from the player.
			bi::setorigin (Ent (p), keep + side * ((k - 1.5f) * 70.0f * (200.0f / 420.0f)));
			// vr_agbt_row[k + 4] = VR_AGT_Spawn(-1, 200);
			t0 = k + 4.0f;
			I (OFS_RETURN) = qc::VR_AGT_Spawn (-1.0f, 200.0f).ofs ();
			F (OFS_PARM0) = t0;
			F (OFS_PARM1) = F (OFS_RETURN);
			QCPP_CALL (729310, 2, qct::ArraySet_vr_agbt_row);
			// vr_agbt_row[k + 4].health = 1000; // (they stand there: never killed by a stray shot)
			qc::ArrayGet_vr_agbt_row (k + 4.0f);
			Ent (I (OFS_RETURN)).set (&qfields::health, 1000.0f);
			// }
			k = k + 1.0f;
		}
		// setorigin(p, keep);
		bi::setorigin (Ent (p), keep);
		// vr_agbt_val = vr_ag_ff_hits;
		G->vr_agbt_val = G->vr_ag_ff_hits;
		// vr_agbt_val2 = vr_ag_ff_dmg;
		G->vr_agbt_val2 = G->vr_ag_ff_dmg;
		// vr_agt_dmg0 = vr_ag_player_dmg;
		G->vr_agt_dmg0 = G->vr_ag_player_dmg;
		// vr_agt_clip = vr_ag_shots_fired;
		G->vr_agt_clip = G->vr_ag_shots_fired;
		// vr_agt_index = vr_ag_ff_held;
		G->vr_agt_index = G->vr_ag_ff_held;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.4;
		G->vr_agt_until = G->time + 0.400000006f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// for(k = 0; k < 4; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 4.0f))
				break;
			// VR_AGT_Hunt(vr_agbt_row[k]);
			qc::VR_AGT_Hunt (Ent (QI ((qc::ArrayGet_vr_agbt_row (k), F (OFS_RETURN)))));
			// }
			k = k + 1.0f;
		}
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 15;
		G->vr_agt_until = G->time + 15.0f;
		// return;
		return;
	}
	// for(k = 4; k < 8; k++)
	k = 4.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 8.0f))
			break;
		// entity f = vr_agbt_row[k];
		f = (qc::ArrayGet_vr_agbt_row (k), I (OFS_RETURN));
		// if(f.health > 0)
		if (E (f)->health > 0.0f)
		{
			// f.nextthink = time + 0.2;
			Ent (f).set (&qfields::nextthink, G->time + 0.200000003f);
			// f.enemy = world;
			Ent (f).set (&qfields::enemy, G->world);
			// f.velocity = '0 0 0';
			QSETV3 (f, fld::velocity_x, 729359, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// }
		k = k + 1.0f;
	}
	// if(time < vr_agt_until)
	if (G->time < G->vr_agt_until)
	{
		// return;
		return;
	}
	// float hits = vr_ag_ff_hits - vr_agbt_val;
	hits = G->vr_ag_ff_hits - G->vr_agbt_val;
	// float pdmg = vr_ag_player_dmg - vr_agt_dmg0;
	pdmg = G->vr_ag_player_dmg - G->vr_agt_dmg0;
	// cvar_hget(cvarh_vr_agrunt_friendly_care), hits, vr_ag_ff_dmg - vr_agbt_val2, vr_ag_shots_fired - vr_agt_clip,
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_friendly_care);
	// vr_ag_ff_held - vr_agt_index, pdmg));
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::friendly_care_g_g_friendly_hits,
	                 F (OFS_RETURN),
	                 hits,
	                 G->vr_ag_ff_dmg - G->vr_agbt_val2,
	                 G->vr_ag_shots_fired - G->vr_agt_clip,
	                 G->vr_ag_ff_held - G->vr_agt_index,
	                 pdmg)
	        .bits ())));
	// VR_AGBT_RowRemove();
	qc::VR_AGBT_RowRemove ();
	// if(vr_agbt_case == 0)
	if (G->vr_agbt_case == 0.0f)
	{
		// vr_agbt_careless = hits; // (the first run's hits; not the tally's vr_test_fail, which counts failed checks)
		G->vr_agbt_careless = hits;
		// vr_agbt_case = 1;
		G->vr_agbt_case = 1.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// VR_AGT_Check(sprintf("friendly fire: %g hits careless, %g careful, %g damage to you", vr_agbt_careless, hits, pdmg),
	bi::sprintf (qstr::friendly_fire_g_hits_careless_g, G->vr_agbt_careless, hits, pdmg);
	// (hits < vr_agbt_careless || vr_agbt_careless == 0) && pdmg > 0);
	t0 = (hits < G->vr_agbt_careless) || (G->vr_agbt_careless == 0.0f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (pdmg > 0.0f)));
	// localcmd(sprintf("tune vr_agrunt_friendly_care %g\n", vr_agbt_care));
	bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_friendly_care_g, G->vr_agbt_care));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_bugs_test.qc:363
void VR_AGBT_Crowd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBT_Crowd);
	float k, ternary, ternary_77508, t1, t2;
	int p;
	glm::vec3 side, keep;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector side = v_right;
	side = G->v_right;
	// side_z = 0;
	side.z = 0.0f;
	// side = normalize(side);
	side = qbi::normalize (side);
	// vector keep = p.origin;
	keep = E (p)->origin;
	// for(k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 8.0f))
			break;
		// setorigin(p, keep + side * ((k - 4 * floor(k / 4) - 1.5) * 64 + (k >= 4 ? 20 : 0)));
		t1 = 4.0f * qbi::floor (k / 4.0f);
		t1 = ((k - t1) - 1.5f) * 64.0f;
		if (k >= 4.0f)
		{
			ternary = 20.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		bi::setorigin (Ent (p), keep + (side * (t1 + ternary)));
		// VR_AGT_Hunt(VR_AGT_Spawn(VR_AGBT_GunWid(k - 4 * floor(k / 4)), k >= 4 ? 460 : 300));
		t1 = 4.0f * qbi::floor (k / 4.0f);
		t2 = qc::VR_AGBT_GunWid (k - t1);
		if (k >= 4.0f)
		{
			ternary_77508 = 460.0f;
		}
		else
		{
			ternary_77508 = 300.0f;
		}
		qc::VR_AGT_Hunt (Ent (QI (qc::VR_AGT_Spawn (t2, ternary_77508).bits ())));
		// }
		k = k + 1.0f;
	}
	// setorigin(p, keep);
	bi::setorigin (Ent (p), keep);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_bugs_test.qc:382
void VR_AGBT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGBT_Frame);
	// if(t == 61) { VR_AGBT_Pickup(); }
	if (t == 61.0f)
	{
		qc::VR_AGBT_Pickup ();
		// };
		return;
	}
	// else if(t == 62) { VR_AGBT_WalkIn(); }
	if (t == 62.0f)
	{
		qc::VR_AGBT_WalkIn ();
		// };
		return;
	}
	// else if(t == 63) { VR_AGBT_Friendly(); }
	if (t == 63.0f)
	{
		qc::VR_AGBT_Friendly ();
		// };
		return;
	}
	// else if(t == 64) { VR_AGBT_Crowd(); }
	if (t == 64.0f)
	{
		qc::VR_AGBT_Crowd ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_agbt_row ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agbt_row (F (OFS_PARM0));
}
void ArraySet_vr_agbt_row ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agbt_row (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGBT_MeleeWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGBT_MeleeWid (F (OFS_PARM0));
}
void VR_AGBT_Source ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGBT_Source (F (OFS_PARM0)).id ();
}
void VR_AGBT_Decode ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_Decode (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGBT_PickupBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_PickupBegin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGBT_Pickup ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_Pickup ();
	QCPP_DONEG ();
}
void VR_AGBT_WalkWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGBT_WalkWid (F (OFS_PARM0));
}
void VR_AGBT_WalkIn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_WalkIn ();
	QCPP_DONEG ();
}
void VR_AGBT_GunWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGBT_GunWid (F (OFS_PARM0));
}
void VR_AGBT_RowRemove ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_RowRemove ();
	QCPP_DONEG ();
}
void VR_AGBT_Friendly ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_Friendly ();
	QCPP_DONEG ();
}
void VR_AGBT_Crowd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_Crowd ();
	QCPP_DONEG ();
}
void VR_AGBT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGBT_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
