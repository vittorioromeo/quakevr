// vr_systems_test.cpp -- the game code of QuakeC's vr_systems_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_systems_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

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
constexpr int VR_SysTest_MatLine = 3952;
constexpr int VR_SysTest_MatDump = 3953;
constexpr int VR_ST_At = 3954;
constexpr int VR_ST_Make = 3955;
constexpr int VR_ST_Grunt = 3956;
constexpr int VR_ST_End = 3957;
constexpr int VR_ST_Next = 3958;
constexpr int VR_ST_Run = 3959;
constexpr int VR_SysTest_Frame = 3960;
constexpr int item_rockets = 858;
constexpr int SUB_Null = 879;
constexpr int vr_crate = 1604;
constexpr int button_touch_any = 2265;
constexpr int light_torch_small_walltorch = 2410;
constexpr int walkmonster_start_go = 2453;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_monster_on_it_s_a {58605}; // "a monster on it: %s; a weapon flung by none: %s; thrown b..."
constexpr game::StrImm burncan_g_burnwood_g_hitmetal_g {58587}; // " burncan %g burnwood %g hitmetal %g cratewood %g\n"
constexpr game::StrImm burning {58599}; // "burning"
constexpr game::StrImm disarmed_by_a_box_thrown_by {58610}; // "disarmed by a box thrown by %s"
constexpr game::StrImm echo_systems_test_the_command_button {58604}; // "echo systems_test: the command button ran\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm g_lit_by_the_blast_s {58595}; // "%g lit by the blast: %s; the grunt %s"
constexpr game::StrImm g_s {58589}; // "%g: %s"
constexpr game::StrImm item_rockets {51083}; // "item_rockets"
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm lit_doused_soaked_dried_after_0 {58617}; // "lit, doused, soaked; dried after 0.5 s of 0.4: wetness le..."
constexpr game::StrImm lit_g_doused_g_dry_at {58615}; // "lit %g, doused %g, dry at first %g, soaked %g"
constexpr game::StrImm matdump_s_s_at_v_mat {58586}; // "matdump: %s %s at %v: mat %g fleshy %g"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_4 {58616}; // "0.4"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm no_command_button_resting_in_this {58603}; // "no command button resting in this map (vrstart has them)"
constexpr game::StrImm no_touch_button_resting_in_this {58600}; // "no touch button resting in this map"
constexpr game::StrImm nobody_credited {58612}; // "nobody credited"
constexpr game::StrImm not_ {58598}; // "not"
constexpr game::StrImm not_pressed {58602}; // "not pressed"
constexpr game::StrImm not_pressed_2 {58607}; // "NOT pressed"
constexpr game::StrImm not_the_near_crate {58597}; // "not the near crate"
constexpr game::StrImm off_s_on_s {58601}; // "off: %s, on: %s"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pressed {53513}; // "pressed"
constexpr game::StrImm pressed_2 {58606}; // "PRESSED"
constexpr game::StrImm systems_test {58632}; // "systems_test"
constexpr game::StrImm systems_test_10_the_burning_grunt {58590}; // "systems_test: 10: the burning grunt lit the crate after %..."
constexpr game::StrImm systems_test_15_at_2f_s {58624}; // "systems_test: 15: at %.2f s the body at %v (ragdoll %g), ..."
constexpr game::StrImm systems_test_15_the_corpse_s {58627}; // "systems_test: 15: the corpse %s, the torch %s\n"
constexpr game::StrImm systems_test_15_the_flung_corpse {58628}; // "systems_test: 15: the flung corpse knocked the torch off ..."
constexpr game::StrImm systems_test_matdump_g_entities_nl {58588}; // "systems_test: matdump %g entities\n"
constexpr game::StrImm the_blast {58626}; // "the blast"
constexpr game::StrImm the_blast_s_body_never_knocked {58629}; // "the blast's body never knocked the torch off (corpse at %..."
constexpr game::StrImm the_burning_crate_lit_the_grunt {58592}; // "the burning crate lit the grunt after %.1f s"
constexpr game::StrImm the_crate_by_the_burning_grunt {58591}; // "the crate by the burning grunt never caught (grunt burnin..."
constexpr game::StrImm the_dropped_crate_s_stagger_chance {58621}; // "the dropped crate's stagger chance %.3f, the one let go o..."
constexpr game::StrImm the_fallen_torch_lit_a_crate {58630}; // "the fallen torch lit a crate after %.1f s"
constexpr game::StrImm the_grunt_by_the_burning_crate {58593}; // "the grunt by the burning crate never caught"
constexpr game::StrImm the_near_crate {58596}; // "the near crate"
constexpr game::StrImm the_other_grunt_credited {58611}; // "the other grunt (credited)"
constexpr game::StrImm the_second_grunt_holds_no_weapon {58609}; // "the second grunt holds no weapon"
constexpr game::StrImm the_status_test {58614}; // "the status test"
constexpr game::StrImm the_thrown_crate_never_knocked_its {58613}; // "the thrown crate never knocked its weapon away"
constexpr game::StrImm the_torch_lit_g_at_v {58631}; // "the torch (lit %g, at %v) lit no crate"
constexpr game::StrImm the_torch_was_knocked_off_by {58625}; // "the torch was knocked off by %s, not the flung corpse"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_crate {55168}; // "vr_crate"
constexpr game::StrImm vr_monsters_press_buttons {52692}; // "vr_monsters_press_buttons"
constexpr game::StrImm vr_systems_test {53264}; // "vr_systems_test"
constexpr game::StrImm vr_wounds_wet_time {53424}; // "vr_wounds_wet_time"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_systems_test.qc:10
void VR_SysTest_MatLine (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SysTest_MatLine);
	float m = qc::VR_MaterialOf (e);
	float t90 = qc::VR_Material_Fleshy (m);
	bi::dprint (
	    bi::sprintf (qstr::matdump_s_s_at_v_mat, E (e)->classname.bits (), E (e)->model.bits (), E (e)->origin, m, t90));
	float t0 = qc::VR_Burn_Can (e);
	float t1 = qc::VR_Burn_Wood (e);
	float t2 = qc::VR_Hit_Metal (e);
	bi::dprint (bi::sprintf (qstr::burncan_g_burnwood_g_hitmetal_g, t0, t1, t2, qc::VR_Crate_Wooden (e)));
}

// vr_systems_test.qc:18
void VR_SysTest_MatDump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SysTest_MatDump);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QI (QCPP_SNE (E (e)->classname, qstr::empty)))
		{
			qc::VR_SysTest_MatLine (Ent (e));
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (bi::sprintf (qstr::systems_test_matdump_g_entities_nl, n));
}

// vr_systems_test.qc:56
glm::vec3 VR_ST_At (float xAhead, float xLeft, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_At);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 v0 = E (p)->origin + (G->v_forward * xAhead);
	v0 = v0 - (G->v_right * xLeft);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp);
}

// vr_systems_test.qc:63
Ent VR_ST_Make (game::Fn xSpawn, Str xClass, glm::vec3 xAt, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Make);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, xClass);
	Ent (e).set (&qfields::spawnflags, xFlags);
	bi::setorigin (Ent (e), xAt);
	{
		const SelfScope selfScope {Ent (e)};
		QCALLD (xSpawn);
	}
	return Ent (e);
}

// vr_systems_test.qc:77
Ent VR_ST_Grunt (glm::vec3 xAt, float xFreeze)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Grunt);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, xAt);
	QSETF (G->self, fld::angles_y, 268160, E (p)->angles.y + 180.0f);
	// (an armed grunt: VR_AGT_Spawn's way)
	game::self ().set (&qfields::weapon, WID_SHOTGUN);
	qc::VR_AM_Spawn (qk::VR_AM_GRUNT);
	// (no plates: a kill is one blow, its material flesh)
	qc::VR_AgArmor_Give (G->self, 0.0f, 0.0f);
	int g_ = G->self.ofs ();
	if (E (G->self)->think == game::Fn (fnum::walkmonster_start_go))
	{
		// (its spawn's last step now: takedamage, its eyes)
		qc::walkmonster_start_go ();
	}
	if (xFreeze != 0.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
		game::self ().set (&qfields::nextthink, 0.0f);
	}
	G->self = Ent (oself);
	return Ent (g_);
}

// vr_systems_test.qc:101
void VR_ST_End (float xOk, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_End);
	bi::sprintf (qstr::g_s, G->vr_st_case, xWhy);
	qc::VR_Test_Check (xOk, Str (QI (F (OFS_RETURN))));
	G->vr_st_case = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_systems_test.qc:107
void VR_ST_Next (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Next);
	// void(float xStep) VR_ST_Next = { vr_st_step = xStep; vr_st_t0 = time; };
	G->vr_st_step = xStep;
	G->vr_st_t0 = G->time;
}

// vr_systems_test.qc:110
void VR_ST_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ST_Run);
	float t0;
	int t1 = I (83932); // (read before written on a path: the VM's slot)
	[[maybe_unused]] glm::vec3 mid;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float t = G->time - G->vr_st_t0;
	if (G->vr_st_case == 10.0f)
	{
		if (G->vr_st_step == 0.0f)
		{
			QSETV (OFS_PARM0, qc::VR_ST_At (160.0f, 0.0f, 0.0f));
			F (OFS_PARM1) = 1.0f;
			QCPP_CALL (268212, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_a = Ent (I (OFS_RETURN));
			QSETV (OFS_RETURN, qc::VR_ST_At (160.0f, 31.0f, 0.0f));
			G->vr_st_b = qc::VR_ST_Make (game::Fn (fnum::vr_crate), qstr::vr_crate, QV (OFS_RETURN), 0.0f);
			// VR_Burn_Ignite(vr_st_a, p, vr_st_a.origin, '0 0 1', VR_BURN_TOUCH);
			qc::VR_Burn_Ignite (G->vr_st_a, Ent (p), E (G->vr_st_a)->origin, glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f);
			qc::VR_ST_Next (1.0f);
			return;
		}
		if (G->vr_st_step == 1.0f)
		{
			if (E (G->vr_st_b)->burn_fire != G->world)
			{
				bi::dprint (bi::sprintf (qstr::systems_test_10_the_burning_grunt, t));
				QSETV (OFS_RETURN, qc::VR_ST_At (320.0f, 0.0f, 0.0f));
				G->vr_st_c = qc::VR_ST_Make (game::Fn (fnum::vr_crate), qstr::vr_crate, QV (OFS_RETURN), 0.0f);
				QSETV (OFS_PARM0, qc::VR_ST_At (320.0f, 31.0f, 0.0f));
				F (OFS_PARM1) = 1.0f;
				QCPP_CALL (268259, 2, game::entry<qc::VR_ST_Grunt>);
				G->vr_st_d = Ent (I (OFS_RETURN));
				// VR_Burn_Ignite(vr_st_c, p, vr_st_c.origin, '0 0 1', VR_BURN_TOUCH);
				qc::VR_Burn_Ignite (G->vr_st_c, Ent (p), E (G->vr_st_c)->origin, glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f);
				qc::VR_ST_Next (2.0f);
				return;
			}
			if (!(t > 8.0f))
			{
				return;
			}
			bi::sprintf (qstr::the_crate_by_the_burning_grunt,
			             float (E (G->vr_st_a)->burn_fire != G->world),
			             E (G->vr_st_a)->health,
			             E (G->vr_st_a)->absmin,
			             E (G->vr_st_a)->absmax,
			             E (G->vr_st_b)->absmin,
			             E (G->vr_st_b)->absmax);
			qc::VR_ST_End (0.0f, Str (QI (F (OFS_RETURN))));
			return;
		}
		if (E (G->vr_st_d)->burn_fire != G->world)
		{
			bi::sprintf (qstr::the_burning_crate_lit_the_grunt, t);
			qc::VR_ST_End (1.0f, Str (QI (F (OFS_RETURN))));
			return;
		}
		if ((t > 15.0f) || (E (G->vr_st_c)->burn_fire == G->world))
		{
			qc::VR_ST_End (0.0f, qstr::the_grunt_by_the_burning_crate);
		}
		return;
	}
	if (G->vr_st_case == 11.0f)
	{
		if (G->vr_st_step == 0.0f)
		{
			// 40 from the blast: inside half its radius (70)
			QSETV (OFS_RETURN, qc::VR_ST_At (220.0f, 40.0f, 0.0f));
			G->vr_st_a = qc::VR_ST_Make (game::Fn (fnum::vr_crate), qstr::vr_crate, QV (OFS_RETURN), 0.0f);
			// 110: past half, inside the radius (140)
			QSETV (OFS_RETURN, qc::VR_ST_At (220.0f, -110.0f, 0.0f));
			G->vr_st_b = qc::VR_ST_Make (game::Fn (fnum::vr_crate), qstr::vr_crate, QV (OFS_RETURN), 0.0f);
			QSETV (OFS_PARM0, qc::VR_ST_At (260.0f, 0.0f, 0.0f));
			F (OFS_PARM1) = 1.0f;
			QCPP_CALL (268336, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_c = Ent (I (OFS_RETURN));
			qc::VR_ST_Next (1.0f);
			return;
		}
		if ((G->vr_st_step == 1.0f) && (t > 0.300000012f))
		{
			G->vr_st_n = G->vr_burn_blasted;
			int blast = bi::spawn ().ofs ();
			QSETV (OFS_RETURN, qc::VR_ST_At (220.0f, 0.0f, 0.0f));
			bi::setorigin (Ent (blast), QV (OFS_RETURN));
			qc::T_RadiusDamage (Ent (blast), Ent (p), 100.0f, G->world);
			bi::remove (Ent (blast));
			float lit = G->vr_burn_blasted - G->vr_st_n;
			t0 = (lit == 1.0f) && (G->vr_burn_blast_last == G->vr_st_a) && (E (G->vr_st_c)->burn_fire == G->world);
			bi::sprintf (qstr::g_lit_by_the_blast_s,
			             lit,
			             G->vr_burn_blast_last == G->vr_st_a ? qstr::the_near_crate.id () : qstr::not_the_near_crate.id (),
			             E (G->vr_st_c)->burn_fire == G->world ? qstr::not_.id () : qstr::burning.id ());
			qc::VR_ST_End (t0, Str (QI (F (OFS_RETURN))));
		}
		return;
	}
	if (G->vr_st_case == 12.0f)
	{
		int b = bi::find (G->world, fld::classname, qstr::func_button).ofs ();
		while (frame.turn ())
		{
			t0 = b != G->world.ofs ();
			if (QI (t0))
			{
				t1 = QI ((E (b)->state != qk::STATE_BOTTOM) || (E (b)->touch != game::Fn (fnum::button_touch_any)));
			}
			if (!(t0 && QF (t1)))
				break;
			b = bi::find (Ent (b), fld::classname, qstr::func_button).ofs ();
		}
		if (b == G->world.ofs ())
		{
			qc::VR_ST_End (0.0f, qstr::no_touch_button_resting_in_this);
			return;
		}
		QSETV (OFS_PARM0, qc::VR_ST_At (160.0f, 0.0f, 0.0f));
		F (OFS_PARM1) = 1.0f;
		QCPP_CALL (268425, 2, game::entry<qc::VR_ST_Grunt>);
		int g_ = I (OFS_RETURN);
		glm::vec3 md = E (b)->movedir;
		// (as a floor button)
		Ent (b).set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -8.0f));
		int oself = G->self.ofs ();
		int oother = G->other.ofs ();
		bi::cvar_set (qstr::vr_monsters_press_buttons, qstr::n0);
		G->self = Ent (b);
		G->other = Ent (g_);
		qc::button_touch_any ();
		float off = E (b)->state;
		bi::cvar_set (qstr::vr_monsters_press_buttons, qstr::n1);
		qc::button_touch_any ();
		float on = E (b)->state;
		bi::cvar_set (qstr::vr_monsters_press_buttons, qstr::n0);
		G->self = Ent (oself);
		G->other = Ent (oother);
		Ent (b).set (&qfields::movedir, md);
		t0 = (off == qk::STATE_BOTTOM) && (on != qk::STATE_BOTTOM);
		bi::sprintf (qstr::off_s_on_s,
		             off == qk::STATE_BOTTOM ? qstr::not_pressed.id () : qstr::pressed.id (),
		             on != qk::STATE_BOTTOM ? qstr::pressed.id () : qstr::not_pressed.id ());
		qc::VR_ST_End (t0, Str (QI (F (OFS_RETURN))));
		return;
	}
	if (G->vr_st_case == 17.0f)
	{
		int cb = bi::find (G->world, fld::classname, qstr::func_button).ofs ();
		while (frame.turn ())
		{
			t0 = cb != G->world.ofs ();
			if (QI (t0))
			{
				t1 = QI ((E (cb)->buttonEffect != 3.0f) || (E (cb)->state != qk::STATE_BOTTOM) ||
				         (E (cb)->touch != game::Fn (fnum::button_touch_any)));
			}
			if (!(t0 && QF (t1)))
				break;
			cb = bi::find (Ent (cb), fld::classname, qstr::func_button).ofs ();
		}
		if (cb == G->world.ofs ())
		{
			// VR_ST_End(FALSE, "no command button resting in this map (vrstart has them)");
			qc::VR_ST_End (0.0f, qstr::no_command_button_resting_in_this);
			return;
		}
		int was = E (cb)->targetname.id ();
		Ent (cb).set (&qfields::targetname, qstr::echo_systems_test_the_command_button);
		QSETV (OFS_PARM0, qc::VR_ST_At (160.0f, 0.0f, 0.0f));
		F (OFS_PARM1) = 1.0f;
		QCPP_CALL (268514, 2, game::entry<qc::VR_ST_Grunt>);
		int cg = I (OFS_RETURN);
		int cw = bi::spawn ().ofs ();
		// (VR_Button_Thrown's: a thing flung at it, fast enough)
		Ent (cw).set (&qfields::classname, qstr::thrown_weapon);
		Ent (cw).set (&qfields::velocity,
		              glm::vec3 (0.0f, 0.0f, -1.0f) * (qbi::cvar_hget (G->cvarh_vr_button_throw_speed) + 100.0f));
		QSETV (OFS_RETURN, qc::realorigin (Ent (cb)));
		bi::setorigin (Ent (cw), QV (OFS_RETURN));
		int cself = G->self.ofs ();
		int cother = G->other.ofs ();
		G->self = Ent (cb);
		glm::vec3 cbDir = E (cb)->movedir;
		Ent (cb).set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -8.0f));
		bi::cvar_set (qstr::vr_monsters_press_buttons, qstr::n1);
		G->other = Ent (cg);
		qc::button_touch_any ();
		bi::cvar_set (qstr::vr_monsters_press_buttons, qstr::n0);
		Ent (cb).set (&qfields::movedir, cbDir);
		float byMonster = E (cb)->state;
		G->other = Ent (cw);
		qc::button_touch_any ();
		float byFlung = E (cb)->state;
		Ent (cw).set (&qfields::owner, Ent (p));
		qc::button_touch_any ();
		float byPlayer = E (cb)->state;
		G->self = Ent (cself);
		G->other = Ent (cother);
		Ent (cb).set (&qfields::targetname, game::Str (was));
		bi::remove (Ent (cw));
		bi::remove (Ent (cg));
		t0 = (byMonster == qk::STATE_BOTTOM) && (byFlung == qk::STATE_BOTTOM) && (byPlayer != qk::STATE_BOTTOM);
		int ternary_77528 = byMonster == qk::STATE_BOTTOM ? qstr::not_pressed.id () : qstr::pressed_2.id ();
		bi::sprintf (qstr::a_monster_on_it_s_a,
		             ternary_77528,
		             byFlung == qk::STATE_BOTTOM ? qstr::not_pressed.id () : qstr::pressed_2.id (),
		             byPlayer != qk::STATE_BOTTOM ? qstr::pressed.id () : qstr::not_pressed_2.id ());
		qc::VR_ST_End (t0, Str (QI (F (OFS_RETURN))));
		return;
	}
	if (G->vr_st_case == 14.0f)
	{
		if (G->vr_st_step == 0.0f)
		{
			QSETV (OFS_PARM0, qc::VR_ST_At (200.0f, 70.0f, 0.0f));
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (268602, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_a = Ent (I (OFS_RETURN));
			QSETV (OFS_PARM0, qc::VR_ST_At (200.0f, -70.0f, 0.0f));
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (268610, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_b = Ent (I (OFS_RETURN));
			qc::VR_ST_Next (1.0f);
			return;
		}
		if ((G->vr_st_step == 1.0f) && (t > 0.5f))
		{
			if (!E (G->vr_st_b)->vr_ag_prop)
			{
				qc::VR_ST_End (0.0f, qstr::the_second_grunt_holds_no_weapon);
				return;
			}
			qc::VR_AG_WeaponLine (G->vr_st_b);
			mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
			G->vr_st_c = qc::VR_ST_Make (game::Fn (fnum::item_rockets),
			                             qstr::item_rockets,
			                             E (G->vr_st_a)->origin + glm::vec3 (0.0f, 0.0f, 200.0f),
			                             0.0f);
			G->vr_st_n = 0.0f;
			qc::VR_ST_Next (3.0f);
			return;
		}
		if ((G->vr_st_step == 3.0f) && (t > 0.300000012f))
		{
			qc::VR_AG_WeaponLine (G->vr_st_b);
			glm::vec3 mid2 = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
			glm::vec3 dir = qbi::normalize (mid2 - E (G->vr_st_a)->origin);
			bi::setorigin (G->vr_st_c, mid2 - (dir * 60.0f));
			// (thrown by the other grunt)
			G->vr_st_c.set (&qfields::owner, G->vr_st_a);
			G->vr_st_c.set (&qfields::flags,
			                E (G->vr_st_c)->flags - (float)((int)E (G->vr_st_c)->flags & (int)qk::FL_ONGROUND));
			G->vr_st_c.set (&qfields::velocity, dir * 900.0f);
			qc::VR_ST_Next (2.0f);
			return;
		}
		if (G->vr_st_step == 2.0f)
		{
			if (!E (G->vr_st_b)->vr_ag_prop)
			{
				t0 = G->vr_ag_last_try_by == G->vr_st_a;
				bi::sprintf (qstr::disarmed_by_a_box_thrown_by,
				             G->vr_ag_last_try_by == G->vr_st_a ? qstr::the_other_grunt_credited.id ()
				                                                : qstr::nobody_credited.id ());
				qc::VR_ST_End (t0, Str (QI (F (OFS_RETURN))));
				return;
			}
			if (t > 2.0f)
			{
				qc::VR_ST_End (0.0f, qstr::the_thrown_crate_never_knocked_its);
			}
		}
		return;
	}
	if (G->vr_st_case == 13.0f)
	{
		if (G->vr_st_step == 0.0f)
		{
			QSETV (OFS_PARM0, qc::VR_ST_At (160.0f, 0.0f, 0.0f));
			F (OFS_PARM1) = 1.0f;
			QCPP_CALL (268705, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_a = Ent (I (OFS_RETURN));
			qc::VR_Status_Ignite (G->vr_st_a, Ent (p));
			float t90 = qc::VR_Status (G->vr_st_a);
			t0 = (float)((int)t90 & (int)qk::VR_STATUS_BURNING);
			t1 = QI ((t0 != 0.0f) && (E (G->vr_st_a)->burn_fire != G->world));
			float lit_77541 = t0 && QF (t1);
			qc::VR_Status_Douse (G->vr_st_a, qstr::the_status_test);
			float t91 = qc::VR_Status (G->vr_st_a);
			t0 = !(float)((int)t91 & (int)qk::VR_STATUS_BURNING);
			if (QI (t0))
			{
				t1 = QI (E (G->vr_st_a)->burn_fire == G->world);
			}
			float out = t0 && QF (t1);
			F (OFS_RETURN) = qc::VR_Status (G->vr_st_a);
			t0 = !(float)((int)F (OFS_RETURN) & (int)qk::VR_STATUS_WET);
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_Status (Ent (p));
				t1 = QI (!(float)((int)F (OFS_RETURN) & (int)qk::VR_STATUS_WET));
			}
			float dry0 = t0 && QF (t1);
			qc::VR_Status_Soak (G->vr_st_a, 1.0f);
			qc::VR_Status_Soak (Ent (p), 2.0f);
			t0 = qc::VR_Status_Wet (G->vr_st_a) == 1.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_Status (Ent (p));
				t1 = QI ((float)((int)F (OFS_RETURN) & (int)qk::VR_STATUS_WET));
			}
			float wet = t0 && QF (t1);
			if (!(((lit_77541 && out) && dry0) && wet))
			{
				bi::sprintf (qstr::lit_g_doused_g_dry_at, lit_77541, out, dry0, wet);
				qc::VR_ST_End (0.0f, Str (QI (F (OFS_RETURN))));
				return;
			}
			G->vr_st_n = qbi::cvar_hget (G->cvarh_vr_wounds_wet_time);
			bi::cvar_set (qstr::vr_wounds_wet_time, qstr::n0_4);
			qc::VR_ST_Next (1.0f);
			return;
		}
		if (t > 0.5f)
		{
			F (OFS_RETURN) = qc::VR_Status_Wet (G->vr_st_a);
			t0 = F (OFS_RETURN);
			float left = t0 + qc::VR_Status_Wet (Ent (p));
			bi::cvar_set (qstr::vr_wounds_wet_time, Str (QI (bi::ftos (G->vr_st_n).bits ())));
			t0 = left == 0.0f;
			bi::sprintf (qstr::lit_doused_soaked_dried_after_0, left);
			qc::VR_ST_End (t0, Str (QI (F (OFS_RETURN))));
		}
		return;
	}
	if (G->vr_st_case == 16.0f)
	{
		if (G->vr_st_step == 0.0f)
		{
			QSETV (OFS_PARM0, qc::VR_ST_At (200.0f, 60.0f, 0.0f));
			F (OFS_PARM1) = 1.0f;
			QCPP_CALL (268808, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_a = Ent (I (OFS_RETURN));
			QSETV (OFS_PARM0, qc::VR_ST_At (200.0f, -60.0f, 0.0f));
			F (OFS_PARM1) = 1.0f;
			QCPP_CALL (268816, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_b = Ent (I (OFS_RETURN));
			// (alive after the hit: its chance is rolled)
			G->vr_st_b.set (&qfields::max_health, 100.0f);
			G->vr_st_a.set (&qfields::max_health, 100.0f);
			G->vr_st_b.set (&qfields::health, 100.0f);
			G->vr_st_a.set (&qfields::health, 100.0f);
			G->vr_st_b.set (&qfields::vr_hst_last_chance, -1.0f);
			G->vr_st_a.set (&qfields::vr_hst_last_chance, -1.0f);
			// dropped: no hand, no owner
			G->vr_st_c = qc::VR_ST_Make (game::Fn (fnum::vr_crate),
			                             qstr::vr_crate,
			                             E (G->vr_st_a)->origin + glm::vec3 (0.0f, 0.0f, 120.0f),
			                             0.0f);
			// let go of by your hand
			G->vr_st_d = qc::VR_ST_Make (game::Fn (fnum::vr_crate),
			                             qstr::vr_crate,
			                             E (G->vr_st_b)->origin + glm::vec3 (0.0f, 0.0f, 120.0f),
			                             0.0f);
			G->vr_st_d.set (&qfields::carry_letgo, Ent (p));
			G->vr_st_d.set (&qfields::carry_letgo_time, G->time);
			G->vr_st_c.set (&qfields::flags,
			                E (G->vr_st_c)->flags - (float)((int)E (G->vr_st_c)->flags & (int)qk::FL_ONGROUND));
			G->vr_st_d.set (&qfields::flags,
			                E (G->vr_st_d)->flags - (float)((int)E (G->vr_st_d)->flags & (int)qk::FL_ONGROUND));
			qc::VR_ST_Next (1.0f);
			return;
		}
		if (G->vr_st_step == 1.0f)
		{
			if (!(t > 0.300000012f))
			{
				return;
			}
			G->vr_st_d.set (&qfields::carry_letgo_time, G->time);
			bi::setorigin (G->vr_st_c, E (G->vr_st_a)->origin + glm::vec3 (0.0f, 0.0f, 120.0f));
			bi::setorigin (G->vr_st_d, E (G->vr_st_b)->origin + glm::vec3 (0.0f, 0.0f, 120.0f));
			G->vr_st_d.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -250.0f));
			G->vr_st_c.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -250.0f));
			qc::VR_ST_Next (2.0f);
			return;
		}
		float ca = E (G->vr_st_a)->vr_hst_last_chance;
		float cb_77547 = E (G->vr_st_b)->vr_hst_last_chance;
		if (((ca >= 0.0f) && (cb_77547 >= 0.0f)) || (t > 3.0f))
		{
			t0 = (ca > 0.0f) && (cb_77547 > 0.0f) && (qbi::fabs (ca - cb_77547) < 0.00999999978f);
			bi::sprintf (qstr::the_dropped_crate_s_stagger_chance, ca, cb_77547);
			qc::VR_ST_End (t0, Str (QI (F (OFS_RETURN))));
		}
		return;
	}
	if (G->vr_st_case == 15.0f)
	{
		if (G->vr_st_step == 0.0f)
		{
			QSETV (OFS_PARM0, qc::VR_ST_At (220.0f, 0.0f, 0.0f));
			F (OFS_PARM1) = 1.0f;
			QCPP_CALL (268922, 2, game::entry<qc::VR_ST_Grunt>);
			G->vr_st_a = Ent (I (OFS_RETURN));
			QSETV (OFS_RETURN, qc::VR_ST_At (300.0f, 0.0f, 6.0f));
			G->vr_st_b = qc::VR_ST_Make (game::Fn (fnum::light_torch_small_walltorch),
			                             qstr::light_torch_small_walltorch,
			                             QV (OFS_RETURN),
			                             0.0f);
			QSETV (OFS_RETURN, qc::VR_ST_At (350.0f, 0.0f, 0.0f));
			G->vr_st_c = qc::VR_ST_Make (game::Fn (fnum::vr_crate), qstr::vr_crate, QV (OFS_RETURN), 1.0f);
			QSETV (OFS_RETURN, qc::VR_ST_At (392.0f, 0.0f, 0.0f));
			G->vr_st_d = qc::VR_ST_Make (game::Fn (fnum::vr_crate), qstr::vr_crate, QV (OFS_RETURN), 1.0f);
			qc::VR_ST_Next (1.0f);
			return;
		}
		if ((G->vr_st_step == 1.0f) && (t > 0.300000012f))
		{
			G->vr_mount_last_by = G->world;
			int bl = bi::spawn ().ofs ();
			QSETV (OFS_RETURN, qc::VR_ST_At (185.0f, 0.0f, -8.0f));
			bi::setorigin (Ent (bl), QV (OFS_RETURN));
			float td = E (G->vr_st_b)->takedamage;
			G->vr_st_b.set (&qfields::takedamage, qk::DAMAGE_NO);
			qc::T_RadiusDamage (Ent (bl), Ent (p), 120.0f, G->world);
			G->vr_st_b.set (&qfields::takedamage, td);
			bi::remove (Ent (bl));
			qc::VR_ST_Next (3.0f);
			return;
		}
		if (G->vr_st_step == 3.0f)
		{
			if (G->time >= G->vr_st_n)
			{
				G->vr_st_n = G->time + 0.100000001f;
				bi::isragdoll (G->vr_st_a);
				bi::dprint (bi::sprintf (qstr::systems_test_15_at_2f_s,
				                         t,
				                         E (G->vr_st_a)->origin,
				                         F (OFS_RETURN),
				                         E (G->vr_st_b)->origin));
			}
			if (E (G->vr_st_b)->wt_state != 0.0f)
			{
				// (the corpse: its ragdoll's entity)
				if ((G->vr_mount_last_by == G->world) ||
				    QCPP_SNE (E (G->vr_mount_last_by)->classname, E (G->vr_st_a)->classname))
				{
					bi::sprintf (qstr::the_torch_was_knocked_off_by,
					             G->vr_mount_last_by == G->world ? qstr::the_blast.id ()
					                                             : bi::vtos (E (G->vr_mount_last_by)->origin).id ());
					qc::VR_ST_End (0.0f, Str (QI (F (OFS_RETURN))));
					t0 = bi::vtos (E (G->vr_st_a)->origin).bits ();
					bi::dprint (
					    bi::sprintf (qstr::systems_test_15_the_corpse_s, t0, bi::vtos (E (G->vr_st_b)->origin).bits ()));
					return;
				}
				bi::dprint (bi::sprintf (qstr::systems_test_15_the_flung_corpse, t));
				qc::VR_ST_Next (4.0f);
				return;
			}
			if (!(t > 4.0f))
			{
				return;
			}
			bi::sprintf (qstr::the_blast_s_body_never_knocked, E (G->vr_st_a)->origin, E (G->vr_st_b)->origin);
			qc::VR_ST_End (0.0f, Str (QI (F (OFS_RETURN))));
			return;
		}
		if ((E (G->vr_st_c)->burn_fire != G->world) || (E (G->vr_st_d)->burn_fire != G->world))
		{
			bi::sprintf (qstr::the_fallen_torch_lit_a_crate, t);
			qc::VR_ST_End (1.0f, Str (QI (F (OFS_RETURN))));
			return;
		}
		if (t > 8.0f)
		{
			bi::sprintf (qstr::the_torch_lit_g_at_v, E (G->vr_st_b)->wt_fire, E (G->vr_st_b)->origin);
			qc::VR_ST_End (0.0f, Str (QI (F (OFS_RETURN))));
		}
		return;
	}
}

// vr_systems_test.qc:434
void VR_SysTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SysTest_Frame);
	if (G->vr_st_case != 0.0f)
	{
		qc::VR_ST_Run ();
	}
	qc::VR_CrucTest_Frame (); // (vr_crucified_test.cpp: 19-20's frames)
	qc::VR_MagMomTest_Frame (); // (vr_magmom_test.cpp: 21's frames)
	qc::VR_EmbedGhostTest_Frame (); // (vr_embedghost_test.cpp: 22's frames)
	qc::VR_MomentumTest_Frame (); // (vr_momentum_test.cpp: 94's frames)
	qc::VR_AiHearTest_Frame (); // (vr_aihear_test.cpp: 31-32's frames)
	qc::VR_PropBayonetTest_Frame (); // (vr_propbayonet_test.cpp: 23's frames)
	qc::VR_WpnStateTest_Frame (); // (vr_wpnstate_test.cpp: 41's frames)
	qc::VR_BladeDropTest_Frame (); // (vr_bladedrop_test.cpp: 42's frames)
	qc::VR_WpnAnyTest_Frame (); // (vr_wpnany_test.cpp: 43's frames)
	qc::VR_HoldPointTest_Frame (); // (vr_holdpoint_test.cpp: 45's frames)
	qc::VR_MpWpnHandsTest_Frame (); // (vr_mpwpnhands_test.cpp: 47's frames)
	qc::VR_BladePropTest_Frame (); // (vr_bladeprop_test.cpp: 56's frames)
	qc::VR_Bayonet3Test_Frame (); // (vr_bayonet3_test.cpp: 87's frames)
	qc::VR_BladesTest_Frame (); // (vr_blades_test.cpp: 91's frames)
	qc::VR_VRBladeTest_Frame (); // (vr_vrblade_test.cpp: 92's frames)
	qc::VR_BayoThrowTest_Frame (); // (vr_bayothrow_test.cpp: 93's frames)
	qc::VR_CloseSwingTest_Frame (); // (vr_closeswing_test.cpp: 102's frames)
	qc::VR_StuckAwayTest_Frame (); // (vr_wpnstate_test.cpp: 103's frames)
	qc::VR_PropGunsTest_Frame (); // (vr_propguns_test.cpp: 88's frames)
	qc::VR_SysHands2Test_Frame (); // (vr_syshands2_test.cpp: 72-75's frames)
	qc::VR_EliteReloadTest_Frame (); // (vr_elitereload_test.cpp: 97's frames)
	qc::VR_PitKillTest_Frame (); // (vr_pitkill_test.cpp: 98's frames)
	qc::VR_MpGameTest_Frame (); // (vr_mpgame_test.cpp: 99-100's frames)
	qc::VR_SysPrefsTest_Frame (); // (vr_sysprefs_test.cpp: 86's frames)
	float ask = qbi::cvar_hget (G->cvarh_vr_systems_test);
	if (!QI (ask))
	{
		return;
	}
	bi::cvar_set (qstr::vr_systems_test, qstr::n0);
	if (ask == 1.0f)
	{
		qc::VR_SysTest_MatDump ();
	}
	// Hipnotic's func_clock (hip_clock_test.cpp: synchronous, its own verdict)
	if (ask == 18.0f)
	{
		qc::HipClock_Test ();
	}
	// if(ask == 19) // a crucified zombie shot off its wall (vr_crucified_test.cpp, in start)
	if (ask == 19.0f)
	{
		qc::VR_CrucTest_Start (19.0f);
	}
	// one struck off by a thrown crate
	if (ask == 20.0f)
	{
		qc::VR_CrucTest_Start (20.0f);
	}
	// a magazine let out while running carries his motion, flat and VR (vr_magmom_test.cpp, any map)
	if (ask == 21.0f)
	{
		qc::VR_MagMomTest_Start ();
	}
	// every bayonet gun stuck in a grunt, its eject pressed and let go of: no ghost gun in the hand (vr_embedghost_test.cpp)
	if (ask == 22.0f)
	{
		qc::VR_EmbedGhostTest_Start ();
	}
	// who hears a shot: the map's own monsters, a spot each, dark (vr_aihear_test.cpp)
	if (ask == 31.0f)
	{
		qc::VR_AiHearTest_Start (31.0f);
	}
	// allies seen hit, spotting or alerted: two grunts ahead (vr_aihear_test.cpp)
	if (ask == 32.0f)
	{
		qc::VR_AiHearTest_Start (32.0f);
	}
	// if(ask == 33) // a fight where you stand (e1m1's bridge): who of the map's monsters reacts (vr_aihear_test.cpp)
	if (ask == 33.0f)
	{
		qc::VR_AiHearTest_Start (33.0f);
	}
	// a fixed set of noises beside the map's monsters, timed: who heard what (vr_aihear_test.cpp)
	if (ask == 34.0f)
	{
		qc::VR_AiHearTest_Start (34.0f);
	}
	// if(ask == 23) // propbayonet: a bayonet gun held off its grip stabs in and sticks, never fires stuck (vr_propbayonet_test.cpp)
	if (ask == 23.0f)
	{
		qc::VR_PropBayonetTest_Start ();
	}
	// wpnstate: a weapon's state one, in the hand, held anywhere, stuck, let go (vr_wpnstate_test.cpp)
	if (ask == 41.0f)
	{
		qc::VR_WpnStateTest_Start ();
	}
	// bayostick: a dagger, a sword, a bayonet gun dropped point down, thrown, dropped flat (vr_bladedrop_test.cpp)
	if (ask == 42.0f)
	{
		qc::VR_BladeDropTest_Start ();
	}
	// wpnany: a lying gun's magazine knocked out by a hit, a live round back into the pouch (vr_wpnany_test.cpp)
	if (ask == 43.0f)
	{
		qc::VR_WpnAnyTest_Start ();
	}
	// holdpoint: a gun carried by a hotspot stabs; a stuck weapon gripped anywhere stays held there (vr_holdpoint_test.cpp)
	if (ask == 45.0f)
	{
		qc::VR_HoldPointTest_Start ();
	}
	// mpwpnhands: another player's hands on the gun in yours, his holster (vr_mpwpnhands_test.cpp)
	if (ask == 47.0f)
	{
		qc::VR_MpWpnHandsTest_Start ();
	}
	// sysaudit: the systems audit's game-code fixes (vr_sysaudit_test.cpp: synchronous, its own verdict)
	if (ask == 52.0f)
	{
		qc::VR_SysAuditTest_Start ();
	}
	// if(ask == 56) // sysauditB: a blade carried as a prop (the loose bayonet) stabs, stays in, comes out carried (vr_bladeprop_test.cpp)
	if (ask == 56.0f)
	{
		qc::VR_BladePropTest_Start ();
	}
	// if(ask == 87) // bayonet3 (flat): a force-grabbed loose bayonet in the fist, point-blank blows with it land (vr_bayonet3_test.cpp)
	if (ask == 87.0f)
	{
		qc::VR_Bayonet3Test_Start ();
	}
	// if(ask == 91) // blades: a loose bayonet thrown or stabbed sticks in a dummy; every blade form heats in a flame; an attached bayonet glows (vr_blades_test.cpp)
	if (ask == 91.0f)
	{
		qc::VR_BladesTest_Start ();
	}
	// if(ask == 92) // vrblade: in VR a carried loose bayonet's thrust stabs and sticks, its sweep slashes, its hilt never stabs (vr_vrblade_test.cpp)
	if (ask == 92.0f)
	{
		qc::VR_VRBladeTest_Start ();
	}
	// if(ask == 94) // momentummelee: a still sword carried by momentum strikes as a swing (vr_momentum_test.cpp)
	if (ask == 94.0f)
	{
		qc::VR_MomentumTest_Start ();
	}
	// if(ask == 95) // momentummelee2: the live scenarios (a real rocket jump, snap turn and fall; vr_momentum_test.cpp)
	if (ask == 95.0f)
	{
		qc::VR_MomentumLiveTest_Start ();
	}
	// if(ask == 96) // momentummelee3: a rope's swing (the Tarzan swing, vrropesdemo) carries the still sword into a grunt
	if (ask == 96.0f)
	{
		qc::VR_MomentumRopeTest_Start ();
	}
	// if(ask == 93) // bayothrow: a loose bayonet thrown from the hand (VR swing, flat key) sticks in a grunt, the wall, the floor and a crate as the dagger does (vr_bayothrow_test.cpp)
	if (ask == 93.0f)
	{
		qc::VR_BayoThrowTest_Start ();
	}
	// if(ask == 102) // closeswing (flat): the fire button's swings at a grunt close ahead land (vr_closeswing_test.cpp)
	if (ask == 102.0f)
	{
		qc::VR_CloseSwingTest_Start ();
	}
	// if(ask == 103) // player11: a weapon stuck in a grunt, held, and every way it, its holder or the body can go (vr_wpnstate_test.cpp)
	if (ask == 103.0f)
	{
		qc::VR_StuckAwayTest_Start ();
	}
	// if(ask == 57) // sysauditB2: the pouch trigger while steadying, a loose blade point first and sharp, thrown tuning, the pouch by a lying gun (vr_sysauditb2_test.cpp)
	if (ask == 57.0f)
	{
		qc::VR_SysAuditB2Test_Start ();
	}
	// (systhrow: one strike for thrown things, NPC throws, the two-hand throw, foe throws, the slam, magazines)
	// systhrow (vr_systhrow_test.cpp: synchronous, its own verdict)
	if (ask == 60.0f)
	{
		qc::VR_SysThrowTest_Start ();
	}
	// (sysitems2: one set of grab rules, the flat grab's touch pickups, AD's hand pickups)
	// sysitems2 (vr_sysitems2_test.cpp: synchronous, its own verdict)
	if (ask == 83.0f)
	{
		qc::VR_SysItems2Test_Start ();
	}
	// sysweap: a steadying hand not free, a bot's two hands, pouch magazines, idle ammo, the disarm's hold (vr_sysweap_test.cpp)
	if (ask == 58.0f)
	{
		qc::VR_SysWeapTest_Start ();
	}
	// if(ask == 76) // sysweap2: one loader for guns nobody holds: a lying revolver, super shotgun, magazine, bayonet (vr_sysweap2_test.cpp)
	if (ask == 76.0f)
	{
		qc::VR_SysWeap2Test_Start ();
	}
	// propguns: guns with parts as props, their shapes and a hand's work on them (vr_propguns_test.cpp)
	if (ask == 88.0f)
	{
		qc::VR_PropGunsTest_Start ();
	}
	// if(ask == 71) // syshands: every weapon's hands answers from weapons.txt's hands/melee keys (vr_syshands_test.cpp: synchronous)
	if (ask == 71.0f)
	{
		qc::VR_SysHandsTest_Start ();
	}
	// sysbayonet: bots' two hands from weapons.txt hands, heatable keys, the loose bayonet's record through a fit, the
	// Dwell variants' ammo (vr_sysbayonet_test.cpp: synchronous)
	// if(ask == 79) // sysbayonet (vr_sysbayonet_test.cpp)
	if (ask == 79.0f)
	{
		qc::VR_SysBayonetTest_Start ();
	}
	// if(ask == 72) // syshands2: the wind-up guard reads the player who threatens most (vr_syshands2_test.cpp)
	if (ask == 72.0f)
	{
		qc::VR_SysHands2Test_Start (72.0f);
	}
	// syshands2: an armed NPC's reload time from weapons.txt's ag_reload (vr_syshands2_test.cpp)
	if (ask == 73.0f)
	{
		qc::VR_SysHands2Test_Start (73.0f);
	}
	// if(ask == 74) // syshands2: a flat button swing's hand lines read by the directional parry (vr_syshands2_test.cpp)
	if (ask == 74.0f)
	{
		qc::VR_SysHands2Test_Start (74.0f);
	}
	// if(ask == 75) // syshands2: the vore's shove kind a field, not its classname (vr_syshands2_test.cpp)
	if (ask == 75.0f)
	{
		qc::VR_SysHands2Test_Start (75.0f);
	}
	// if(ask == 97) // elitereload: an elite reloads vr_elite_reload times quicker (vr_elitereload_test.cpp)
	if (ask == 97.0f)
	{
		qc::VR_EliteReloadTest_Start ();
	}
	// fixes1206: a grunt knocked down over a deadly pit dies in it at once, its gibs gone quietly (vr_pitkill_test.cpp)
	if (ask == 98.0f)
	{
		qc::VR_PitKillTest_Start ();
	}
	// mpgame (his MP notes 2026-12-07): 99 a bot hurt by the Lance's thrust in coop, 100 an infected knight's dog rises
	// alive, 101 the front kick's height follows the camera up to its cap (vr_mpgame_test.cpp)
	// lancebot
	if (ask == 99.0f)
	{
		qc::VR_MpGameTest_Start (ask);
	}
	// if(ask == 100) // infectdog
	if (ask == 100.0f)
	{
		qc::VR_MpGameTest_Start (ask);
	}
	// if(ask == 101) // kickaim
	if (ask == 101.0f)
	{
		qc::VR_MpGameTest_Start (ask);
	}
	// if(ask == 77) // sysitems: party-aware loot, one powerup table, a weapon walked over with both hands busy (vr_sysitems_test.cpp: synchronous)
	if (ask == 77.0f)
	{
		qc::VR_SysItemsTest_Start ();
	}
	// if(ask == 78) // sysitems: the headset's let-go at a holster through VR_Hand_StowAt (vr_sysitems_vr_test.cpp: synchronous)
	if (ask == 78.0f)
	{
		qc::VR_SysItemsVrTest_Start ();
	}
	// if(ask == 86) // systests: the throw damage multipliers by kind, the drawn shot line's single player gate (vr_sysprefs_test.cpp)
	if (ask == 86.0f)
	{
		qc::VR_SysPrefsTest_Start ();
	}
	if ((ask >= 10.0f) && (ask <= 17.0f))
	{
		qc::VR_Test_Begin (qstr::systems_test);
		G->vr_st_case = ask;
		qc::VR_ST_Next (0.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
