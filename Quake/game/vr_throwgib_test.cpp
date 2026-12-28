// vr_throwgib_test.cpp -- the game code of QuakeC's vr_throwgib_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_throwgib_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_TG_Flags = 4372;
constexpr int VR_TG_Begin = 4373;
constexpr int VR_TG_Gibbed = 4374;
constexpr int VR_TG_KillSpeed = 4375;
constexpr int VR_TG_KillPush = 4376;
constexpr int VR_TG_Frame = 4377;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dagger {59825}; // "dagger"
constexpr game::StrImm kill_push_a_thrown_axe_s {60293}; // "kill push: a thrown axe's %.1f u/s, %.2f of the player's ..."
constexpr game::StrImm kill_push_a_thrown_shotgun_s {60294}; // "kill push: a thrown shotgun's %.1f u/s, unchanged (the pl..."
constexpr game::StrImm kill_push_a_thrown_sword_s {60292}; // "kill push: a thrown sword's %.1f u/s, %.2f of the player'..."
constexpr game::StrImm kill_push_the_player_s_blow {60291}; // "kill push: the player's blow throws the body (%.1f u/s)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_at_g_m_s_the {60298}; // "%s at %g m/s: the throw killed it (health %g of %g)"
constexpr game::StrImm s_deep_in_it_1f_units {60302}; // "%s: deep in it: %.1f units of the blade's %.1f (%.0f%%; a..."
constexpr game::StrImm s_gibbed_as_before_model_s {60303}; // "%s: gibbed, as before (model %s, health %g)"
constexpr game::StrImm s_it_dies_whole_no_gibs {60299}; // "%s: it dies whole, no gibs (model %s, health %g)"
constexpr game::StrImm s_its_blow_counted_blade_first {60301}; // "%s: its blow counted blade first (%g), point first by its..."
constexpr game::StrImm s_its_blow_not_counted_blade {60305}; // "%s: its blow not counted blade first (%g; health %g of %g)"
constexpr game::StrImm s_its_box_s_blow_counted {60308}; // "%s: its box's blow counted point first (%g)"
constexpr game::StrImm s_no_blade_in_it_kind {60304}; // "%s: no blade in it (kind %g)"
constexpr game::StrImm s_no_blade_sticks_kind_g {60307}; // "%s: no blade sticks (kind %g)"
constexpr game::StrImm s_not_point_first_by_its {60306}; // "%s: not point first by its box (VR_Throw_PointFirst %g)"
constexpr game::StrImm s_the_blade_still_in_the {60300}; // "%s: the blade still in the body (kind %g, how %g)"
constexpr game::StrImm sword {59838}; // "sword"
constexpr game::StrImm sword_handle_first {60296}; // "sword handle first"
constexpr game::StrImm sword_under_quad {60295}; // "sword under Quad"
constexpr game::StrImm sword_vr_embed_0 {60297}; // "sword, vr_embed 0"
constexpr game::StrImm throwgib {60289}; // "throwgib"
constexpr game::StrImm throwgib_kill_push_from_s_1f {60290}; // "throwgib: kill push from %s: %.1f u/s (health %g)\n"
constexpr game::StrImm timed_out_case_g_state_g {59521}; // "timed out: case %g state %g"
constexpr game::StrImm vr_embed {51991}; // "vr_embed"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_throwgib_test.qc:26
float VR_TG_Flags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Flags);
	// float() VR_TG_Flags = { return (vr_et_case == 1) ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0; };
	if (G->vr_et_case == 1.0f)
	{
		return qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
	}
	return 0.0f;
}

// vr_throwgib_test.qc:29
void VR_TG_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Begin);
	qc::VR_Test_BeginFlags (qstr::throwgib, qk::VR_TEST_LOUD);
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	G->vr_et_on = 41.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_throwgib_test.qc:41
float VR_TG_Gibbed (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Gibbed);
	return QCPP_SNE (E (m)->model, G->vr_tg_model) || E (m)->vr_gib;
}

// vr_throwgib_test.qc:48
float VR_TG_KillSpeed (Ent m, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_KillSpeed);
	int p = G->self.ofs ();
	m.set (&qfields::health, 1.0f);
	int inf = p;
	if (xWid >= 0.0f)
	{
		int t90 = qc::WeaponInst_New (0.0f).ofs ();
		glm::vec3 v0 = E (m)->origin;
		int t0 = t90;
		v0 = v0 - (qbi::normalize (E (m)->origin - E (p)->origin) * 40.0f);
		float t91 = qc::WeaponIdToThrowDamage (xWid);
		F (54559) = 0.0f;
		F (54562) = 1.0f;
		F (54605) = t91;
		inf = QCALLI (qc::CreateThrownWeapon,
		              p,
		              xWid,
		              0.0f,
		              t0,
		              v0,
		              glm::vec3 (0.0f, 0.0f, 0.0f),
		              glm::vec3 (0.0f, 0.0f, 0.0f),
		              glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	qc::T_Damage (m, Ent (inf), Ent (p), 20.0f);
	glm::vec3 v = E (m)->velocity;
	v.z = 0.0f;
	float s = qbi::vlen (v);
	bi::dprint (bi::sprintf (qstr::throwgib_kill_push_from_s_1f, E (inf)->classname.bits (), s, E (m)->health));
	if (inf != p)
	{
		bi::remove (Ent (inf));
	}
	bi::remove (m);
	G->vr_et_m = G->world;
	return s;
}

// vr_throwgib_test.qc:75
void VR_TG_KillPush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_KillPush);
	float k = qbi::floor (G->vr_et_s / 2.0f);
	if (k < 4.0f && (float)((int)G->vr_et_s & (int)1.0f) == 0.0f)
	{
		G->vr_et_m = qc::VR_ET_Grunt (110.0f);
		qc::VR_ET_To (G->vr_et_s + 1.0f);
		return;
	}
	if (k < 4.0f)
	{
		if (!QI (E (G->vr_et_m)->takedamage))
		{
			return;
		}
		float wid = -1.0f;
		if (k == 1.0f)
		{
			wid = WID_SWORD;
		}
		if (k == 2.0f)
		{
			wid = WID_AXE;
		}
		if (k == 3.0f)
		{
			wid = WID_SHOTGUN;
		}
		float sp = qc::VR_TG_KillSpeed (G->vr_et_m, wid);
		if (k == 0.0f)
		{
			G->vr_tg_own = sp;
		}
		if (k == 1.0f)
		{
			G->vr_tg_sword = sp;
		}
		if (k == 2.0f)
		{
			G->vr_tg_axe = sp;
		}
		if (k == 3.0f)
		{
			G->vr_tg_gun = sp;
		}
		qc::VR_ET_To (G->vr_et_s + 1.0f);
		return;
	}
	float mult = qbi::cvar_hget (G->cvarh_vr_throw_kill_push);
	float own = G->vr_tg_own;
	float sword = G->vr_tg_sword;
	float axe = G->vr_tg_axe;
	float gun = G->vr_tg_gun;
	float t0 = own > 50.0f;
	bi::sprintf (qstr::kill_push_the_player_s_blow, own);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = qbi::fabs (sword - (own * mult)) < 1.0f;
	bi::sprintf (qstr::kill_push_a_thrown_sword_s, sword, sword / qbi::max_ (1.0f, own), own, mult);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = qbi::fabs (axe - (own * mult)) < 1.0f;
	bi::sprintf (qstr::kill_push_a_thrown_axe_s, axe, axe / qbi::max_ (1.0f, own), mult);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = qbi::fabs (gun - own) < 1.0f;
	bi::sprintf (qstr::kill_push_a_thrown_shotgun_s, gun, own);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ET_To (9.0f);
}

// vr_throwgib_test.qc:116
void VR_TG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TG_Frame);
	float t0;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::super_damage_finished, 0.0f);
		bi::cvar_set (qstr::vr_embed, qstr::n1);
		qc::VR_ET_NextCase ();
		return;
	}
	if (G->vr_et_case >= qk::VR_TG_CASES)
	{
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (G->vr_et_case == 5.0f)
	{
		qc::VR_TG_KillPush ();
		if (G->vr_et_s >= 9.0f)
		{
			qc::VR_ET_NextCase ();
		}
		return;
	}
	int name = G->vr_et_case == 1.0f ? qstr::dagger.id () : qstr::sword.id ();
	if (G->vr_et_case == 2.0f)
	{
		name = qstr::sword_under_quad.id ();
	}
	if (G->vr_et_case == 3.0f)
	{
		name = qstr::sword_handle_first.id ();
	}
	if (G->vr_et_case == 4.0f)
	{
		name = qstr::sword_vr_embed_0.id ();
	}
	if (G->vr_et_s == 0.0f)
	{
		// (the last case's gibs would take the throw)
		qc::VR_EH_ClearGibs ();
		int sg = bi::find (G->world, fld::classname, qstr::vr_smallgib).ofs ();
		while (frame.turn () && sg)
		{
			int sgn = bi::find (Ent (sg), fld::classname, qstr::vr_smallgib).ofs ();
			bi::remove (Ent (sg));
			sg = sgn;
		}
		bi::setorigin (Ent (p), G->vr_eh_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (p).set (&qfields::super_damage_finished, G->vr_et_case == 2.0f ? G->time + 30.0f : 0.0f);
		bi::cvar_set (qstr::vr_embed, Str (G->vr_et_case == 4.0f ? qstr::n0.id () : qstr::n1.id ()));
		G->vr_tg_count0 = G->vr_throw_bladein_count;
		G->vr_et_m = qc::VR_ET_Grunt (110.0f);
		// (a grunt's own)
		G->vr_et_m.set (&qfields::health, 30.0f);
		G->vr_tg_model = E (G->vr_et_m)->model;
		G->vr_tg_hp = E (G->vr_et_m)->health;
		G->vr_et_flags = qc::VR_TG_Flags ();
		glm::vec3 at = qc::VR_ET_Chest (G->vr_et_m);
		glm::vec3 go = at - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f));
		go.z = 0.0f;
		go = qbi::normalize (go);
		G->vr_et_w = qc::VR_ET_ThrowSword (game::self (),
		                                   WID_SWORD,
		                                   at - (go * 80.0f),
		                                   go,
		                                   G->vr_et_case == 3.0f ? go * -1.0f : go,
		                                   1.0f);
		G->vr_et_flags = 0.0f;
		float t90 = qc::VRMetersToUnits ();
		G->vr_et_w.set (&qfields::velocity, go * (qk::VR_TG_SPEED * t90));
		G->vr_tg_pf = qc::VR_Throw_PointFirst (G->vr_et_w, G->vr_et_m);
		G->vr_tg_at = at - (go * 8.0f);
		qc::VR_ET_To (1.0f);
		return;
	}
	if (G->vr_et_s == 1.0f)
	{
		if (G->vr_et_case == 4.0f && E (G->vr_et_w)->throwhit == qk::QVR_THROWHIT_NEVER_HIT && E (G->vr_et_m)->takedamage)
		{
			bi::setorigin (G->vr_et_w, G->vr_tg_at);
			int oldself = G->self.ofs ();
			int oldother = G->other.ofs ();
			G->self = G->vr_et_w;
			G->other = G->vr_et_m;
			qc::forcegrabbable_touch ();
			G->self = Ent (oldself);
			G->other = Ent (oldother);
		}
		if (qc::VR_ET_Resolved (G->vr_et_w) || ((E (G->vr_et_w)->throwhit == qk::QVR_THROWHIT_HIT) && (t > 0.300000012f)))
		{
			G->vr_tg_dead = (E (G->vr_et_m)->health <= 0.0f) || qc::VR_TG_Gibbed (G->vr_et_m);
			qc::VR_ET_To (2.0f);
		}
		return;
	}
	if ((G->vr_et_s == 2.0f) && (t >= 0.5f))
	{
		int m = G->vr_et_m.ofs ();
		int w = G->vr_et_w.ofs ();
		float in = E (w)->vr_stick_depth + E (w)->vr_stick_slide;
		float blade = qbi::max_ (1.0f, E (w)->vr_stick_bladelen);
		float counted = G->vr_throw_bladein_count - G->vr_tg_count0;
		if (G->vr_et_case != 3.0f)
		{
			bi::sprintf (qstr::s_at_g_m_s_the, name, qk::VR_TG_SPEED, E (m)->health, G->vr_tg_hp);
			qc::VR_Test_Check (G->vr_tg_dead, Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case <= 1.0f)
		{
			t0 = !qc::VR_TG_Gibbed (Ent (m));
			bi::sprintf (qstr::s_it_dies_whole_no_gibs, name, E (m)->model.bits (), E (m)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qc::VR_AxeStick_InMonster (Ent (w)) && (E (w)->vr_stick_embed == qk::AXESTICK_POINT);
			bi::sprintf (qstr::s_the_blade_still_in_the, name, E (w)->vr_stick_kind, E (w)->vr_stick_embed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = (counted >= 1.0f) && G->vr_tg_pf;
			bi::sprintf (qstr::s_its_blow_counted_blade_first, name, counted, G->vr_tg_pf);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			float want = (blade * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_throw_kill_depth))) * 0.00999999978f;
			t0 = in >= (want - 1.0f);
			float t1 = (in / blade) * 100.0f;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_throw_kill_depth);
			bi::sprintf (qstr::s_deep_in_it_1f_units, name, in, blade, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else if (G->vr_et_case == 2.0f)
		{
			F (OFS_RETURN) = qc::VR_TG_Gibbed (Ent (m));
			t0 = F (OFS_RETURN);
			bi::sprintf (qstr::s_gibbed_as_before_model_s, name, E (m)->model.bits (), E (m)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else if (G->vr_et_case == 3.0f)
		{
			t0 = !qc::VR_AxeStick_IsStuck (Ent (w));
			bi::sprintf (qstr::s_no_blade_in_it_kind, name, E (w)->vr_stick_kind);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = counted == 0.0f;
			bi::sprintf (qstr::s_its_blow_not_counted_blade, name, counted, E (m)->health, G->vr_tg_hp);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = !G->vr_tg_pf;
			bi::sprintf (qstr::s_not_point_first_by_its, name, G->vr_tg_pf);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = !qc::VR_AxeStick_IsStuck (Ent (w));
			bi::sprintf (qstr::s_no_blade_sticks_kind_g, name, E (w)->vr_stick_kind);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = counted >= 1.0f;
			bi::sprintf (qstr::s_its_box_s_blow_counted, name, counted);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = !qc::VR_TG_Gibbed (Ent (m));
			bi::sprintf (qstr::s_it_dies_whole_no_gibs, name, E (m)->model.bits (), E (m)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::cvar_set (qstr::vr_embed, qstr::n1);
		}
		Ent (p).set (&qfields::super_damage_finished, 0.0f);
		qc::VR_ET_NextCase ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
