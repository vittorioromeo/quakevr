// vr_flatkeys_test.cpp -- the game code of QuakeC's vr_flatkeys_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_flatkeys_test.h"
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
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FlatKeysTest_Frame = 4445;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm empty {57035}; // "empty"
constexpr game::StrImm flatkeys_carry_s_s_torch_lit {60512}; // "flatkeys: carry %s %s torch lit %g worn %g\n"
constexpr game::StrImm flatkeys_crouched_g_stand_g_eye {60511}; // "flatkeys: crouched %g stand %g eye %.1f origin %.1f hands..."
constexpr game::StrImm flatkeys_dropped_g_main_hand_weaponless {
    60510}; // "flatkeys: dropped %g: main hand weaponless %g, hand now %s\n"
constexpr game::StrImm flatkeys_flat_play_off_run_with {60500}; // "flatkeys: flat play off: run with -flatscreenmode (Left C..."
constexpr game::StrImm flatkeys_g_sent_impulse_47_main {60509}; // "flatkeys: G sent (impulse 47), main hand held weapon %g\n"
constexpr game::StrImm flatkeys_held_main_s_0f_0f {60506}; // "flatkeys: held main %s %.0f %.0f %.0f "
constexpr game::StrImm flatkeys_spawned_gib_at_0f_0f {60505}; // "flatkeys: spawned gib at %.0f %.0f %.0f (vr_gib %g)\n"
constexpr game::StrImm grab_g_wpn_g_g_me {60508}; // "grab %g wpn %g %g me %.0f %.0f %.0f\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm off_s_0f_0f_0f {60507}; // "off %s %.0f %.0f %.0f "
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm vr_flatkeys_test {52281}; // "vr_flatkeys_test"
constexpr game::StrImm vr_test_gib {60501}; // "vr_test_gib"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flatkeys_test.qc:16
void VR_FlatKeysTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatKeysTest_Frame);
	float mode, ternary_77505, ternary_77506, ternary_77507, ternary_77509, ternary_77510, ternary_77511, ternary_77512,
	    ternary_77514, eye, ternary_77517, state, lit, worn, ternary_77523, t0, t3, t5, t7, t10, t12, t14, t19, t20;
	int player, g_, hMain, hOff, ternary, ternary_77508, left, ternary_77515, cMain, cOff, ternary_77524, ternary_77525;
	// float mode = cvar_hget(cvarh_vr_flatkeys_test);
	mode = qbi::cvar_hget (G->cvarh_vr_flatkeys_test);
	// if(!mode)
	if (!QI (mode))
	{
		// return;
		return;
	}
	// entity player = VR_Player();
	player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(player == world)
	if (player == G->world.ofs ())
	{
		// cvar_set("vr_flatkeys_test", "0");
		bi::cvar_set (qstr::vr_flatkeys_test, qstr::n0);
		// return;
		return;
	}
	// if(!VR_FlatPlay(player))
	t0 = qc::VR_FlatPlay (Ent (player));
	if (!QI (t0))
	{
		// bprint("flatkeys: flat play off: run with -flatscreenmode (Left Ctrl, F and G belong to the flatscreen)\n");
		bi::bprint (qstr::flatkeys_flat_play_off_run_with);
		// cvar_set("vr_flatkeys_test", "0");
		bi::cvar_set (qstr::vr_flatkeys_test, qstr::n0);
		// return;
		return;
	}
	// if(mode == 3)
	if (mode == 3.0f)
	{
		// makevectors('0 1 0' * player.v_angle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (player)->v_angle.y);
		// entity g = spawn();
		g_ = bi::spawn ().ofs ();
		// g.classname = "vr_test_gib";
		Ent (g_).set (&qfields::classname, qstr::vr_test_gib);
		// setmodel(g, "progs/gib2.mdl");
		bi::setmodel (Ent (g_), qstr::progs_gib2_mdl);
		// g.movetype = MOVETYPE_BOUNCE;
		Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		// g.velocity = '0 0 -10';
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -10.0f));
		// setorigin(g, player.origin + v_forward * 52 + '0 0 8');
		bi::setorigin (Ent (g_), (E (player)->origin + (G->v_forward * 52.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
		// VR_MakeGibGrabbable(g);
		qc::VR_MakeGibGrabbable (Ent (g_));
		// bprint(sprintf("flatkeys: spawned gib at %.0f %.0f %.0f (vr_gib %g)\n", g.origin_x, g.origin_y, g.origin_z, g.vr_gib));
		bi::bprint (bi::sprintf (qstr::flatkeys_spawned_gib_at_0f_0f,
		                         E (g_)->origin.x,
		                         E (g_)->origin.y,
		                         E (g_)->origin.z,
		                         E (g_)->vr_gib));
		// cvar_set("vr_flatkeys_test", "0");
		bi::cvar_set (qstr::vr_flatkeys_test, qstr::n0);
		// return;
		return;
	}
	// if(mode == 4)
	if (mode == 4.0f)
	{
		// entity hMain = VR_FlatGrab_Held(player, cVR_MainHand); // (a big prop dragged too)
		hMain = qc::VR_FlatGrab_Held (Ent (player), qk::cVR_MainHand).ofs ();
		// entity hOff = VR_FlatGrab_Held(player, cVR_OffHand);
		hOff = qc::VR_FlatGrab_Held (Ent (player), qk::cVR_OffHand).ofs ();
		// bprint(sprintf("flatkeys: held main %s %.0f %.0f %.0f ", hMain == world ? "-" : hMain.classname,
		if (hMain == G->world.ofs ())
		{
			ternary = qstr::dash.id ();
		}
		else
		{
			ternary = E (hMain)->classname.id ();
			// hMain == world ? 0 : hMain.origin_x, hMain == world ? 0 : hMain.origin_y, hMain == world ? 0 : hMain.origin_z));
		}
		if (hMain == G->world.ofs ())
		{
			ternary_77505 = 0.0f;
		}
		else
		{
			ternary_77505 = E (hMain)->origin.x;
		}
		if (hMain == G->world.ofs ())
		{
			ternary_77506 = 0.0f;
		}
		else
		{
			ternary_77506 = E (hMain)->origin.y;
		}
		if (hMain == G->world.ofs ())
		{
			ternary_77507 = 0.0f;
		}
		else
		{
			ternary_77507 = E (hMain)->origin.z;
		}
		bi::bprint (bi::sprintf (qstr::flatkeys_held_main_s_0f_0f, ternary, ternary_77505, ternary_77506, ternary_77507));
		// bprint(sprintf("off %s %.0f %.0f %.0f ", hOff == world ? "-" : hOff.classname,
		if (hOff == G->world.ofs ())
		{
			ternary_77508 = qstr::dash.id ();
		}
		else
		{
			ternary_77508 = E (hOff)->classname.id ();
			// hOff == world ? 0 : hOff.origin_x, hOff == world ? 0 : hOff.origin_y, hOff == world ? 0 : hOff.origin_z));
		}
		if (hOff == G->world.ofs ())
		{
			ternary_77509 = 0.0f;
		}
		else
		{
			ternary_77509 = E (hOff)->origin.x;
		}
		if (hOff == G->world.ofs ())
		{
			ternary_77510 = 0.0f;
		}
		else
		{
			ternary_77510 = E (hOff)->origin.y;
		}
		if (hOff == G->world.ofs ())
		{
			ternary_77511 = 0.0f;
		}
		else
		{
			ternary_77511 = E (hOff)->origin.z;
		}
		bi::bprint (bi::sprintf (qstr::off_s_0f_0f_0f, ternary_77508, ternary_77509, ternary_77510, ternary_77511));
		// bprint(sprintf("grab %g wpn %g %g me %.0f %.0f %.0f\n", player.vr_flatgrab_hands, VRGetEntWeapon(player, cVR_MainHand),
		t0 = E (player)->weapon;
		t3 = t0 + (E (player)->weapon2 * 0.0f);
		// VRGetEntWeapon(player, cVR_OffHand), player.origin_x, player.origin_y, player.origin_z));
		t5 = E (player)->weapon2;
		bi::bprint (bi::sprintf (qstr::grab_g_wpn_g_g_me,
		                         E (player)->vr_flatgrab_hands,
		                         t3,
		                         (E (player)->weapon * 0.0f) + t5,
		                         E (player)->origin.x,
		                         E (player)->origin.y,
		                         E (player)->origin.z));
		// cvar_set("vr_flatkeys_test", "0");
		bi::cvar_set (qstr::vr_flatkeys_test, qstr::n0);
		// return;
		return;
	}
	// if(mode == 2)
	if (mode == 2.0f)
	{
		// if(flatkeysTestStep <= 0)
		if (G->flatkeysTestStep <= 0.0f)
		{
			// flatkeysTestWas = VRIsHandWeaponless(player, cVR_MainHand) ? 0 : VRGetEntWeapon(player, cVR_MainHand);
			t3 = E (player)->weapon;
			if (((t3 + (E (player)->weapon2 * 0.0f)) == 0.0f) != 0.0f)
			{
				ternary_77512 = 0.0f;
			}
			else
			{
				t7 = E (player)->weapon;
				ternary_77512 = t7 + (E (player)->weapon2 * 0.0f);
			}
			G->flatkeysTestWas = ternary_77512;
			// player.impulse = 47; // G, through the game's own impulse path
			Ent (player).set (&qfields::impulse, 47.0f);
			// flatkeysTestStep = 3;
			G->flatkeysTestStep = 3.0f;
			// bprint(sprintf("flatkeys: G sent (impulse 47), main hand held weapon %g\n", flatkeysTestWas));
			bi::bprint (bi::sprintf (qstr::flatkeys_g_sent_impulse_47_main, G->flatkeysTestWas));
			// return;
			return;
		}
		// if(--flatkeysTestStep > 0)
		G->flatkeysTestStep = G->flatkeysTestStep + -1.0f;
		if (G->flatkeysTestStep > 0.0f)
		{
			// return;
			return;
		}
		// entity left = VR_Carry_Held(player, cVR_MainHand);
		left = qc::VR_Carry_Held (Ent (player), qk::cVR_MainHand).ofs ();
		// VRIsHandWeaponless(player, cVR_MainHand) ? 1 : 0, left == world ? "empty" : left.classname));
		t10 = E (player)->weapon;
		if (((t10 + (E (player)->weapon2 * 0.0f)) == 0.0f) != 0.0f)
		{
			ternary_77514 = 1.0f;
		}
		else
		{
			ternary_77514 = 0.0f;
		}
		if (left == G->world.ofs ())
		{
			ternary_77515 = qstr::empty.id ();
		}
		else
		{
			ternary_77515 = E (left)->classname.id ();
		}
		bi::bprint (
		    bi::sprintf (qstr::flatkeys_dropped_g_main_hand_weaponless, G->flatkeysTestWas, ternary_77514, ternary_77515));
		// cvar_set("vr_flatkeys_test", "0");
		bi::cvar_set (qstr::vr_flatkeys_test, qstr::n0);
		// return;
		return;
	}
	// float eye = player.headpos == '0 0 0' ? 0 : player.headpos_z - player.absmin_z;
	if (qveq (E (player)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary_77517 = 0.0f;
	}
	else
	{
		ternary_77517 = E (player)->headpos.z - E (player)->absmin.z;
	}
	eye = ternary_77517;
	// float state = player.vr_flashlight_state;
	state = E (player)->vr_flashlight_state;
	// float lit = state - floor(state / 2) * 2;             // bit 0: the lamp lit
	t12 = qbi::floor (state / 2.0f) * 2.0f;
	lit = state - t12;
	// float worn = floor(state / 2) - floor(state / 16) * 8; // bits 1..3: mounted, held, returning, on the gun, on the head
	t12 = qbi::floor (state / 2.0f);
	t14 = qbi::floor (state / 16.0f) * 8.0f;
	worn = t12 - t14;
	// entity cMain = VR_Carry_Held(player, cVR_MainHand);
	cMain = qc::VR_Carry_Held (Ent (player), qk::cVR_MainHand).ofs ();
	// entity cOff = VR_Carry_Held(player, cVR_OffHand);
	cOff = qc::VR_Carry_Held (Ent (player), qk::cVR_OffHand).ofs ();
	// VRHasBit(player.vrbits0, QVR_VRBITS0_CROUCHED) ? 1 : 0, player.vr_stand, eye, player.origin_z,
	if (!((!(float)((int)E (player)->vrbits0 & (int)8388608.0f)) != 0.0f))
	{
		ternary_77523 = 1.0f;
	}
	else
	{
		ternary_77523 = 0.0f;
		// VRGetEntWeapon(player, cVR_MainHand), VRGetEntWeapon(player, cVR_OffHand)));
	}
	t12 = E (player)->weapon;
	t20 = t12 + (E (player)->weapon2 * 0.0f);
	t19 = E (player)->weapon2;
	bi::bprint (bi::sprintf (qstr::flatkeys_crouched_g_stand_g_eye,
	                         ternary_77523,
	                         E (player)->vr_stand,
	                         eye,
	                         E (player)->origin.z,
	                         t20,
	                         (E (player)->weapon * 0.0f) + t19));
	// bprint(sprintf("flatkeys: carry %s %s torch lit %g worn %g\n", cMain == world ? "-" : cMain.classname,
	if (cMain == G->world.ofs ())
	{
		ternary_77524 = qstr::dash.id ();
	}
	else
	{
		ternary_77524 = E (cMain)->classname.id ();
		// cOff == world ? "-" : cOff.classname, lit, worn));
	}
	if (cOff == G->world.ofs ())
	{
		ternary_77525 = qstr::dash.id ();
	}
	else
	{
		ternary_77525 = E (cOff)->classname.id ();
	}
	bi::bprint (bi::sprintf (qstr::flatkeys_carry_s_s_torch_lit, ternary_77524, ternary_77525, lit, worn));
	// cvar_set("vr_flatkeys_test", "0");
	bi::cvar_set (qstr::vr_flatkeys_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatKeysTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatKeysTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
