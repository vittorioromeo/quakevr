// vr_armedgrunt_parry_test.cpp -- the game code of QuakeC's vr_armedgrunt_parry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_parry_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int mh_pp = 6507;
constexpr int mh_cp = 6534;
} // namespace g
namespace fld
{
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGPT2_Print = 21001;
constexpr int VR_AGPT2_Check = 21002;
constexpr int VR_AGPT2_Hold = 21003;
constexpr int VR_AGPT2_Miss = 21004;
constexpr int VR_AGPT2_Blow = 21005;
constexpr int VR_AGPT2_At = 21006;
constexpr int VR_AGPT2_WeaponBlow = 21007;
constexpr int VR_AGPT2_End = 21008;
constexpr int VR_AGPar_Test = 21009;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blade_through_its_weapon_1f {73015}; // "(a blade through its weapon: %.1f units from it, %g damag..."
constexpr game::StrImm agparry {73014}; // "agparry"
constexpr game::StrImm agparry_s_nl {73013}; // "agparry: %s\n"
constexpr game::StrImm behind_parried_g_g_damage_unparried {73028}; // "behind: parried %g, %g damage (unparried %g), why '%s' (a..."
constexpr game::StrImm from_behind {71907}; // "from behind"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm its_parry_down_able_g_s {73030}; // "(its parry down: able %g '%s', ready in %.2f, seen %.2f a..."
constexpr game::StrImm its_parry_s_pose_its_weapon {73031}; // "(its parry's pose: its weapon's middle %v, its line %v, b..."
constexpr game::StrImm legs {61226}; // "legs"
constexpr game::StrImm missed_its_weapon {71943}; // "missed its weapon"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm ogre_its_parry_up_2f_parried {73033}; // "ogre: its parry up %.2f, parried %g, %g damage (kept %g o..."
constexpr game::StrImm s_1f_units_from_its_weapon {73027}; // "%s: %.1f units from its weapon, parried %g, %g damage (un..."
constexpr game::StrImm second_parried_g_in_all_g {73017}; // "second: parried %g in all, %g damage, disarmed %g, lying ..."
constexpr game::StrImm the_chainsaw_s_way_meets_its {73029}; // "(the chainsaw's way meets its weapon held ready: %g, its ..."
constexpr game::StrImm the_ogre_at_v_the_blow {73032}; // "(the ogre at %v, the blow's point %v, body space)"
constexpr game::StrImm vr_agrunt_dual_pickup {51271}; // "vr_agrunt_dual_pickup"
constexpr game::StrImm vr_agrunt_parry {51302}; // "vr_agrunt_parry"
constexpr game::StrImm vr_agrunt_parry_chance {51303}; // "vr_agrunt_parry_chance"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm weapon_parried_g_g_damage_kept {73016}; // "weapon: parried %g, %g damage (kept %g of 20), still arme..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_parry_test.qc:24
void VR_AGPT2_Print (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Print);
	// void(string s) VR_AGPT2_Print = { bprint(sprintf("agparry: %s\n", s)); };
	bi::bprint (bi::sprintf (qstr::agparry_s_nl, s));
}

// vr_armedgrunt_parry_test.qc:27
void VR_AGPT2_Check (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Check);
	int tag = G->vr_test_tag.id ();
	G->vr_test_tag = qstr::agparry;
	qc::VR_Test_Check (ok, what);
	G->vr_test_tag = game::Str (tag);
}

// vr_armedgrunt_parry_test.qc:36
void VR_AGPT2_Hold (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Hold);
	g_.set (&qfields::think, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::nextthink, -1.0f);
	g_.set (&qfields::enemy, G->vr_agt_player);
	g_.set (&qfields::health, 1000.0f);
	g_.set (&qfields::pain_finished, 0.0f);
	g_.set (&qfields::vr_ag_act, 0.0f);
	g_.set (&qfields::vr_ar_type, 0.0f);
	g_.set (&qfields::vr_ar_mask, 0.0f);
}

// vr_armedgrunt_parry_test.qc:52
float VR_AGPT2_Miss (Ent g_, glm::vec3 c0, glm::vec3 c1, glm::vec3 along)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Miss);
	qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
	float best = 100000.0f;
	float k = 0.0f;
	while (frame.turn () && (k <= 8.0f))
	{
		glm::vec3 c = c0 + ((c1 - c0) * (k / 8.0f));
		best = qbi::min_ (best, qc::VR_AG_SegDist (c - (along * 26.0f), c + (along * 6.0f), G->vr_ag_wa, G->vr_ag_wb));
		k = k + 1.0f;
	}
	return best;
}

// vr_armedgrunt_parry_test.qc:68
float VR_AGPT2_Blow (Ent g_, glm::vec3 c0, glm::vec3 c1, glm::vec3 along, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_Blow);
	float h0;
	int p = G->vr_agt_player.ofs ();
	{
		const SelfScope selfScope {Ent (p)};
		Ent (p).set (&qfields::weapon, WID_SWORD);
		int b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
		Ent (b).set (&qfields::mh_n, 2.0f);
		QSETV3 (b, fld::mh_pp, 718842, c0 - (along * 26.0f));
		QSETV3 (b, I (g::mh_pp + 3), 718846, c0 + (along * 6.0f));
		QSETV3 (b, fld::mh_cp, 718850, c1 - (along * 26.0f));
		QSETV3 (b, I (g::mh_cp + 3), 718854, c1 + (along * 6.0f));
		glm::vec3 dir = qbi::normalize (c1 - c0);
		float mult = qc::VR_Melee_Positional (g_, at, dir);
		G->vr_agpt2_expect = qc::VR_Melee_CapDamage (20.0f * mult, mult);
		h0 = E (g_)->health;
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
		qc::T_Damage_VRMelee (g_, Ent (p), Ent (p), 20.0f);
		qc::VR_Hit_End ();
		Ent (b).set (&qfields::mh_n, 0.0f);
	}
	return h0 - E (g_)->health;
}

// vr_armedgrunt_parry_test.qc:92
glm::vec3 VR_AGPT2_At (Ent g_, glm::vec3 l)
{
	const FnFrame frame (fnum::VR_AGPT2_At);
	// vector(entity g, vector l) VR_AGPT2_At = { VR_AGP_Body(g); return g.origin + VR_AGP_ToWorld(l); };
	qc::VR_AGP_Body (g_);
	glm::vec3 v0 = E (g_)->origin;
	v0 = v0 + qc::VR_AGP_ToWorld (l);
	return v0;
}

// vr_armedgrunt_parry_test.qc:96
float VR_AGPT2_WeaponBlow (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_WeaponBlow);
	qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
	glm::vec3 mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
	glm::vec3 along = E (g_)->origin - E (G->vr_agt_player)->origin;
	along.z = 0.0f;
	along = qbi::normalize (along);
	glm::vec3 side = qc::VR_Cross (along, glm::vec3 (0.0f, 0.0f, 1.0f));
	float miss = qc::VR_AGPT2_Miss (g_, mid - (side * 14.0f), mid + (side * 14.0f), along);
	glm::vec3 at = qc::VR_AGPT2_At (g_, qc::VR_AGPar_Chest (g_));
	if (qdot (at - mid, along) < 0.0f)
	{
		at = mid + (along * 4.0f);
	}
	float d = qc::VR_AGPT2_Blow (g_, mid - (side * 14.0f), mid + (side * 14.0f), along, at);
	qc::VR_AGPT2_Print (Str (
	    QI (bi::sprintf (qstr::a_blade_through_its_weapon_1f, miss, d, G->vr_agpt2_expect, G->vr_agpar_why).bits ())));
	return d;
}

// vr_armedgrunt_parry_test.qc:118
void VR_AGPT2_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPT2_End);
	int p = G->vr_agt_player.ofs ();
	bi::cvar_set (qstr::vr_agrunt_parry_chance, Str (QI (bi::ftos (G->vr_agpt2_chance).bits ())));
	bi::cvar_set (qstr::vr_agrunt_parry, Str (QI (bi::ftos (G->vr_agpt2_parry).bits ())));
	bi::cvar_set (qstr::vr_agrunt_dual_pickup, Str (QI (bi::ftos (G->vr_agpt2_dual).bits ())));
	if (G->vr_agpt2_ogre)
	{
		bi::remove (G->vr_agpt2_ogre);
		G->vr_agpt2_ogre = G->world;
	}
	int tag = G->vr_test_tag.id ();
	// (its checks' prefix: VR_AGPT2_Check; agtest's again for its "test N over")
	G->vr_test_tag = qstr::agparry;
	qc::VR_Test_Verdict ();
	G->vr_test_tag = game::Str (tag);
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_parry_test.qc:139
void VR_AGPar_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPar_Test);
	float t6 = F (87702); // (read before written on a path: the VM's slot)
	float t0;
	int what, t1;
	glm::vec3 c0 = QV (77270); // (read before written on a path: the VM's slot)
	glm::vec3 c1 = QV (77273); // (read before written on a path: the VM's slot)
	glm::vec3 at, v0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_agpt2_chance = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_chance);
		G->vr_agpt2_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
		bi::cvar_set (qstr::vr_agrunt_parry_chance, qstr::n1);
		bi::cvar_set (qstr::vr_agrunt_parry, qstr::n1);
		G->vr_agpt2_dual = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_pickup);
		bi::cvar_set (qstr::vr_agrunt_dual_pickup, qstr::n0);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SWORD, 70.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		if (G->vr_agpt2_ogre)
		{
			// (its chainsaw's attack under way: the grunt sees it coming)
			G->vr_agpt2_ogre.set (&qfields::vr_melee_begun, G->time);
			G->vr_melee_begun_last = G->time;
		}
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGPT2_Hold (Ent (g_));
		G->vr_agpt2_n0 = G->vr_agpar_n;
		float d1 = qc::VR_AGPT2_WeaponBlow (Ent (g_));
		float kept = 20.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
		bi::sprintf (qstr::weapon_parried_g_g_damage_kept,
		             G->vr_agpar_n - G->vr_agpt2_n0,
		             d1,
		             kept,
		             float (E (g_)->vr_ag_prop != G->world));
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 1.0f);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d1 - kept) < 0.00999999978f;
		}
		t0 = t0 && t6;
		if (QI (t0))
		{
			t6 = E (g_)->vr_ag_prop != G->world;
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6));
		qc::VR_AGPT2_Hold (Ent (g_));
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.600000024f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		qc::VR_AGPT2_Hold (Ent (g_));
		G->vr_agpt2_fb0 = G->vr_ag_feedbacks;
		float d2 = qc::VR_AGPT2_WeaponBlow (Ent (g_));
		int lying = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
		t6 = G->vr_ag_feedbacks - G->vr_agpt2_fb0;
		bi::sprintf (qstr::second_parried_g_in_all_g,
		             G->vr_agpar_n - G->vr_agpt2_n0,
		             d2,
		             float (E (g_)->vr_ag_prop == G->world),
		             E (lying)->netname.bits (),
		             t6);
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 2.0f);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = E (g_)->vr_ag_prop == G->world;
		}
		t0 = t0 && t6 && float (lying != G->world.ofs ());
		if (QI (t0))
		{
			t6 = G->vr_ag_feedbacks == (G->vr_agpt2_fb0 + 1.0f);
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6));
		qc::VR_AGT_Remove (Ent (g_));
		qc::VR_AGT_ClearWeapons ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SWORD, 70.0f);
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if ((G->vr_agt_step == 3.0f) || (G->vr_agt_step == 4.0f))
	{
		qc::VR_AGPT2_Hold (Ent (g_));
		G->vr_agpt2_n0 = G->vr_agpar_n;
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		qc::VR_AGP_Body (Ent (g_));
		glm::vec3 along = E (g_)->origin - E (p)->origin;
		along.z = 0.0f;
		along = qbi::normalize (along);
		if (G->vr_agt_step == 3.0f)
		{
			glm::vec3 wl = qc::VR_AGP_ToLocal (((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) - E (g_)->origin);
			float hz = E (g_)->view_ofs.z > 0.0f ? E (g_)->view_ofs.z : 22.0f;
			float y = 0.0f;
			float off = 6.0f;
			while (frame.turn () && (off <= 10.0f))
			{
				y = wl.y < 0.0f ? off : 0.0f - off;
				v0.x = 2.0f;
				v0.y = y;
				v0.z = hz + 16.0f;
				c0 = qc::VR_AGPT2_At (Ent (g_), v0);
				v0.x = 2.0f;
				v0.y = y;
				v0.z = hz - 4.0f;
				c1 = qc::VR_AGPT2_At (Ent (g_), v0);
				t0 = qc::VR_AGPT2_Miss (Ent (g_), c0 - (along * 4.0f), c1 - (along * 4.0f), along) >= 8.0f;
				if (QI (t0))
				{
					break;
				}
				off = off + 2.0f;
			}
			v0.x = 2.0f;
			v0.y = y * 0.5f;
			v0.z = hz;
			at = qc::VR_AGPT2_At (Ent (g_), v0);
			what = qstr::head.id ();
		}
		else
		{
			c0 = qc::VR_AGPT2_At (Ent (g_), glm::vec3 (6.0f, -14.0f, -16.0f));
			c1 = qc::VR_AGPT2_At (Ent (g_), glm::vec3 (6.0f, 14.0f, -16.0f));
			at = qc::VR_AGPT2_At (Ent (g_), glm::vec3 (2.0f, 0.0f, -16.0f));
			what = qstr::legs.id ();
		}
		float miss = qc::VR_AGPT2_Miss (Ent (g_), c0 - (along * 4.0f), c1 - (along * 4.0f), along);
		float d = qc::VR_AGPT2_Blow (Ent (g_), c0 - (along * 4.0f), c1 - (along * 4.0f), along, at);
		bi::sprintf (qstr::s_1f_units_from_its_weapon, what, miss, G->vr_agpar_n - G->vr_agpt2_n0, d, G->vr_agpt2_expect, G->vr_agpar_why);
		t0 = G->vr_agpar_n == G->vr_agpt2_n0;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d - G->vr_agpt2_expect) < 0.00999999978f;
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6 && (d > 0.0f) && QCPP_SEQ (G->vr_agpar_why, qstr::missed_its_weapon)));
		qc::VR_AGT_Remove (Ent (g_));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SWORD, 70.0f);
		if (G->vr_agt_step == 4.0f)
		{
			// (its back to you)
			QSETF (G->vr_agt_grunt, fld::angles_y, 719263, E (G->vr_agt_grunt)->angles.y + 180.0f);
		}
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		qc::VR_AGPT2_Hold (Ent (g_));
		G->vr_agpt2_n0 = G->vr_agpar_n;
		float d5 = qc::VR_AGPT2_WeaponBlow (Ent (g_));
		t6 = E (g_)->vr_ag_took_at > 0.0f;
		bi::sprintf (qstr::behind_parried_g_g_damage_unparried,
		             G->vr_agpar_n - G->vr_agpt2_n0,
		             d5,
		             G->vr_agpt2_expect,
		             G->vr_agpar_why,
		             float (E (g_)->vr_ag_prop != G->world),
		             t6,
		             float (E (g_)->vr_ag_tug_pl != G->world));
		t0 = G->vr_agpar_n == G->vr_agpt2_n0;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d5 - G->vr_agpt2_expect) < 0.00999999978f;
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6 && QCPP_SEQ (G->vr_agpar_why, qstr::from_behind)));
		qc::VR_AGT_Remove (Ent (g_));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SWORD, 110.0f);
		g_ = G->vr_agt_grunt.ofs ();
		glm::vec3 to = E (p)->origin - E (g_)->origin;
		to.z = 0.0f;
		int oldself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, E (g_)->origin + (qbi::normalize (to) * 56.0f));
		game::self ().set (&qfields::classname, qstr::monster_ogre);
		qc::VR_AGR_StockOgre (game::self ());
		bi::vectoyaw (E (g_)->origin - E (G->self)->origin);
		QSETF (G->self, fld::angles_y, 719333, F (OFS_RETURN));
		G->vr_agpt2_ogre = G->self;
		G->self = Ent (oldself);
		G->vr_agt_step = 6.0f;
		// (its start: walkmonster_start_go, up to 0.6 s on)
		G->vr_agt_until = G->time + 1.0f;
		return;
	}
	if (G->vr_agt_step == 6.0f)
	{
		qc::VR_AGPT2_Hold (Ent (g_));
		Ent (g_).set (&qfields::enemy, G->vr_agpt2_ogre);
		glm::vec3 toP = E (p)->origin - E (g_)->origin;
		toP.z = 0.0f;
		bi::setorigin (G->vr_agpt2_ogre,
		               (E (g_)->origin + (qbi::normalize (toP) * 56.0f)) +
		                   (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (G->vr_agpt2_ogre)->origin.z - E (g_)->origin.z)));
		G->vr_agpt2_ogre.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::vectoyaw (E (g_)->origin - E (G->vr_agpt2_ogre)->origin);
		QSETF (G->vr_agpt2_ogre, fld::angles_y, 719369, F (OFS_RETURN));
		bi::vectoyaw (E (G->vr_agpt2_ogre)->origin - E (g_)->origin);
		QSETF (g_, fld::angles_y, 719375, F (OFS_RETURN));
		G->vr_agpt2_ogre.set (&qfields::think, game::Fn (fnum::SUB_Null));
		G->vr_agpt2_ogre.set (&qfields::nextthink, -1.0f);
		G->vr_agpt2_ogre.set (&qfields::enemy, Ent (g_));
		G->vr_agpt2_ogre.set (&qfields::vr_melee_begun, G->time);
		G->vr_melee_begun_last = G->time;
		float t90 = qc::VR_AGPar_MonsterMeets (Ent (g_), G->vr_agpt2_ogre);
		qc::VR_AGPT2_Print (Str (QI (bi::sprintf (qstr::the_chainsaw_s_way_meets_its, t90, E (g_)->vr_agpar_w).bits ())));
		G->vr_agt_step = 7.0f;
		G->vr_agt_until = G->time + 0.600000024f;
		return;
	}
	if (G->vr_agt_step == 7.0f)
	{
		int o = G->vr_agpt2_ogre.ofs ();
		if (E (g_)->vr_agpar_w < 0.5f)
		{
			float able = qc::VR_AGPar_Able (Ent (g_), Ent (o));
			qc::VR_AGPT2_Print (Str (QI (
			    bi::sprintf (qstr::its_parry_down_able_g_s,
			                 able,
			                 G->vr_agpar_why,
			                 E (g_)->vr_agpar_ready - G->time,
			                 G->time - E (g_)->vr_agpar_seen,
			                 E (g_)->vr_agg_state)
			        .bits ())));
		}
		G->vr_agpt2_n0 = G->vr_agpar_n;
		float h0 = E (g_)->health;
		{
			const SelfScope selfScope {Ent (o)};
			qc::T_Damage (Ent (g_), Ent (o), Ent (o), 10.0f);
		}
		float d7 = h0 - E (g_)->health;
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		qc::VR_AGP_Body (Ent (g_));
		v0 = qc::VR_AGP_ToLocal (((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) - E (g_)->origin);
		QSETV (OFS_RETURN, qc::VR_AGP_ToLocal (qbi::normalize (G->vr_ag_wb - G->vr_ag_wa)));
		qc::VR_AGPT2_Print (Str (QI (bi::sprintf (qstr::its_parry_s_pose_its_weapon, v0, QV (OFS_RETURN)).bits ())));
		QSETV (OFS_RETURN, qc::VR_AGP_ToLocal (E (o)->origin - E (g_)->origin));
		qc::VR_AGPT2_Print (
		    Str (QI (bi::sprintf (qstr::the_ogre_at_v_the_blow, QV (OFS_RETURN), E (g_)->vr_agpar_t).bits ())));
		float kept7 = 10.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
		bi::sprintf (qstr::ogre_its_parry_up_2f_parried, E (g_)->vr_agpar_w, G->vr_agpar_n - G->vr_agpt2_n0, d7, kept7, G->vr_agpar_why);
		// (T_Damage rounds up)
		t0 = G->vr_agpar_n == (G->vr_agpt2_n0 + 1.0f);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t6 = qbi::fabs (d7 - qbi::ceil (kept7)) < 0.00999999978f;
		}
		qc::VR_AGPT2_Check (Str (t1), float (t0 && t6));
		qc::VR_AGT_Remove (Ent (g_));
		qc::VR_AGPT2_End ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
