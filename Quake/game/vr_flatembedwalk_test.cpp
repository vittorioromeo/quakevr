// vr_flatembedwalk_test.cpp -- the game code of QuakeC's vr_flatembedwalk_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "gview/vr_flatembedwalk_test.h"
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
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int nextthink = 46;
constexpr int velocity = 16;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FW_Finish = 4277;
constexpr int VR_FW_Begin = 4278;
constexpr int VR_FW_Next = 4279;
constexpr int VR_FW_Setup = 4280;
constexpr int VR_FW_How = 4281;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm back_nl {59925}; // "-back\n"
constexpr game::StrImm back_nl_2 {59951}; // "+back\n"
constexpr game::StrImm by_its_edge {58359}; // "by its edge"
constexpr game::StrImm came_out_into_the_hand {59952}; // "came out into the hand"
constexpr game::StrImm crate {59927}; // "crate"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm f_g_in_1f_past_main {59930}; // "f %g in %.1f past main %.1f off %.1f gap main %.1f held %g\n"
constexpr game::StrImm flat_screen_play_only_flatscreenmode {59885}; // "flat-screen play only (-flatscreenmode)"
constexpr game::StrImm flatembedwalk {59926}; // "flatembedwalk"
constexpr game::StrImm flatembedwalk_case_s_nl {59932}; // "flatembedwalk: case %s\n"
constexpr game::StrImm flatembedwalk_f_g_gap_main_1f {59931}; // "flatembedwalk: f %g gap main %.1f off %.1f past %.1f far ..."
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm let_go_it_stays_in {59953}; // "let go, it stays in"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1f_units_in {59934}; // "%.1f units in"
constexpr game::StrImm not_stuck {59935}; // "not stuck"
constexpr game::StrImm ogre {55674}; // "ogre"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm point_first {59937}; // "point first"
constexpr game::StrImm ragdoll {59928}; // "ragdoll"
constexpr game::StrImm reset {59352}; // "reset"
constexpr game::StrImm s_heavy_body_lets_go_and {59960}; // "%s: heavy body lets go and blade stays in (%s, stuck %g, ..."
constexpr game::StrImm s_its_swing_did_g_damage {59938}; // "%s: its swing did %g damage\n"
constexpr game::StrImm s_its_v_went_in_by {59939}; // "%s: its V went in by its edge, not its point (how %g)"
constexpr game::StrImm s_light_body_draws_blade_out {59962}; // "%s: light body draws blade out into hand (%s, %.0f units ..."
constexpr game::StrImm s_release_ease_keeps_weapon_and {59956}; // "%s: release ease keeps weapon and hand locked together (%..."
constexpr game::StrImm s_standing_still_the_blade_stays {59947}; // "%s: standing still, the blade stays in (came back out by ..."
constexpr game::StrImm s_standing_still_the_blade_stays_2 {59950}; // "%s: standing still, the blade stays in the body (nothing ..."
constexpr game::StrImm s_standing_still_the_drawn_hand {59949}; // "%s: standing still, the drawn hand stays on its arm (main..."
constexpr game::StrImm s_stood_still_after_the_stab {59943}; // "%s: stood still after the stab: armgap main %.1f off %.1f..."
constexpr game::StrImm s_the_blade_is_s_in {59936}; // "%s: the blade is %s in (%.1f units of the %.1f it was goi..."
constexpr game::StrImm s_the_hold_ends_as_he {59963}; // "%s: the hold ends as he walks (%s, %.0f units walked)"
constexpr game::StrImm s_the_other_hand_holds_the {59940}; // "%s: the other hand holds the stuck blade too (%g of %g fr..."
constexpr game::StrImm s_the_other_hand_on_its {59942}; // "%s: the other hand on its arm (at most %.1f cm off, %g al..."
constexpr game::StrImm s_the_stab_s_own_half {59948}; // "%s: the stab's own half second, the blade stays in (came ..."
constexpr game::StrImm s_v_s_thrust_sticks_the {59933}; // "%s: V's thrust sticks the blade (%s)"
constexpr game::StrImm s_vr_embed_armpast_reports_positive {59961}; // "%s: .vr_embed_armpast reports positive unclamped past-rea..."
constexpr game::StrImm s_vr_embed_armpast_reports_true {59959}; // "%s: .vr_embed_armpast reports true unclamped past-reach w..."
constexpr game::StrImm s_vr_flat_embed_arm_0 {59964}; // "%s: vr_flat_embed_arm 0 ran (%s, %.0f units walked)"
constexpr game::StrImm s_walked_0f_units_in_g {59954}; // "%s: walked %.0f units in %g frames: %s; the main hand at ..."
constexpr game::StrImm s_walking_away_never_draws_the {59957}; // "%s: walking away never draws the swung axe into the hand ..."
constexpr game::StrImm s_walking_away_the_hand_stays {59955}; // "%s: walking away, the hand stays on the wrist (main %.1f,..."
constexpr game::StrImm s_with_vr_flat_embed_arm {59941}; // "%s: with vr_flat_embed_arm 0 no undroppable off hand atta..."
constexpr game::StrImm s_with_vr_flat_embed_arm_2 {59958}; // "%s: with vr_flat_embed_arm 1 the arm lets go cleanly and ..."
constexpr game::StrImm spear {59881}; // "spear"
constexpr game::StrImm still_held {58265}; // "still held"
constexpr game::StrImm still_stuck {59945}; // "still stuck"
constexpr game::StrImm sword_off {59929}; // "sword+off"
constexpr game::StrImm the_blade_1f_units_in_back {59944}; // "the blade %.1f units in, back out by %.1f on its own; %s\n"
constexpr game::StrImm the_hold_ended {59946}; // "the hold ended"
constexpr game::StrImm timed_out_case_s_state_g {59886}; // "timed out: case %s state %g"
constexpr game::StrImm vr_embed_probe {59351}; // "vr_embed_probe"
constexpr game::StrImm vr_flat_punch_v_nl {59889}; // "vr_flat_punch v\n"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_melee_push {52651}; // "vr_melee_push"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_flatembedwalk_test.qc:55
void VR_FW_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FW_Finish);
	// localcmd("-back\n");
	bi::localcmd (qstr::back_nl);
	// cvar_set("vr_knockdown", ftos(vr_fw_saved_kd));
	bi::cvar_set (qstr::vr_knockdown, Str (QI (bi::ftos (G->vr_fw_saved_kd).bits ())));
	// cvar_set("vr_hit_stagger", ftos(vr_fw_saved_stag));
	bi::cvar_set (qstr::vr_hit_stagger, Str (QI (bi::ftos (G->vr_fw_saved_stag).bits ())));
	// cvar_set("vr_melee_push", ftos(vr_fw_saved_push));
	bi::cvar_set (qstr::vr_melee_push, Str (QI (bi::ftos (G->vr_fw_saved_push).bits ())));
	// cvar_set("vr_embed_probe", "");
	bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
}

// vr_flatembedwalk_test.qc:66
void VR_FW_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FW_Begin);
	// VR_Test_BeginFlags("flatembedwalk", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::flatembedwalk, qk::VR_TEST_LOUD);
	// vr_fw_saved_kd = cvar_hget(cvarh_vr_knockdown);
	F (OFS_PARM0) = G->cvarh_vr_knockdown;
	QCPP_BUILTIN (307538, 1, 241); // cvar_hget
	G->vr_fw_saved_kd = F (OFS_RETURN);
	// vr_fw_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	F (OFS_PARM0) = G->cvarh_vr_hit_stagger;
	QCPP_BUILTIN (307541, 1, 241); // cvar_hget
	G->vr_fw_saved_stag = F (OFS_RETURN);
	// vr_fw_saved_push = cvar_hget(cvarh_vr_melee_push);
	F (OFS_PARM0) = G->cvarh_vr_melee_push;
	QCPP_BUILTIN (307544, 1, 241); // cvar_hget
	G->vr_fw_saved_push = F (OFS_RETURN);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0");
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// cvar_set("vr_melee_push", "0"); // (the blow's push would carry the body off the blade before the walk)
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_et_on = 64;
	G->vr_et_on = 64.0f;
	// vr_et_case = max(0, cvar_hget(cvarh_scratch2)); // (scratch2: the first case)
	F (OFS_PARM0) = G->cvarh_scratch2;
	QCPP_BUILTIN (307562, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (307565, 2, 58); // max
	G->vr_et_case = F (OFS_RETURN);
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_flatembedwalk_test.qc:81
void VR_FW_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FW_Next);
	// localcmd("-back\n");
	bi::localcmd (qstr::back_nl);
	// VRSetHandEmpty(self, cVR_OffHand);
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	// VR_EH_NextCase();
	qc::VR_EH_NextCase (self);
	// };
}

// vr_flatembedwalk_test.qc:90
void VR_FW_Setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FW_Setup);
	float c, ahead, flags, ternary;
	int p, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508;
	// entity p = self;
	p = G->self.ofs ();
	// float c = vr_et_case;
	c = G->vr_et_case;
	// float ahead = 40;
	ahead = 40.0f;
	// float flags = 0;
	flags = 0.0f;
	// VRSetHandEmpty(p, cVR_OffHand);
	qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
	// if(c == 4)
	if (c == 4.0f)
	{
		// flags = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR);
		flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		// ahead = 42;
		ahead = 42.0f;
	}
	// if(c == 6)
	if (c == 6.0f)
	{
		// ahead = 28; // (the axe's swing reaches shorter than a thrust: at 40 its V meets nothing, flat play's punch line included)
		ahead = 28.0f;
	}
	// VR_EH_Give(c == 6 ? WID_AXE : WID_SWORD, flags);
	if (c == 6.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 13.0f;
	}
	qc::VR_EH_Give (game::self (), ternary, flags);
	// makevectors('0 1 0' * p.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	// if(c == 0)
	if (c == 0.0f)
	{
		// vr_fw_name = "crate";
		G->vr_fw_name = qstr::crate;
		// vr_et_m = VR_EP_Crate(2, 44);
		G->vr_et_m = qc::VR_EP_Crate (2.0f, 44.0f);
		// return;
		return;
	}
	// vr_fw_name = c == 1 ? "ragdoll" : (c == 2 ? "grunt" : (c == 3 ? "ogre" : (c == 4 ? "spear" : (c == 5 ? "sword+off" : "axe"))));
	if (c == 1.0f)
	{
		ternary_77504 = qstr::ragdoll.id ();
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77505 = qstr::grunt.id ();
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77506 = qstr::ogre.id ();
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77507 = qstr::spear.id ();
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77508 = qstr::sword_off.id ();
					}
					else
					{
						ternary_77508 = qstr::axe.id ();
					}
					ternary_77507 = ternary_77508;
				}
				ternary_77506 = ternary_77507;
			}
			ternary_77505 = ternary_77506;
		}
		ternary_77504 = ternary_77505;
	}
	G->vr_fw_name = game::Str (ternary_77504);
	// if(c == 3)
	if (c == 3.0f)
	{
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// self.classname = "monster_ogre";
		game::self ().set (&qfields::classname, qstr::monster_ogre);
		// setorigin(self, p.origin + v_forward * 52);
		bi::setorigin (G->self, E (p)->origin + (G->v_forward * 52.0f));
		// self.angles_y = p.v_viewangle_y + 180;
		QSETF (G->self, fld::angles_y, 307652, E (p)->v_viewangle.y + 180.0f);
		// monster_ogre();
		qc::VR_AGR_StockOgre (game::self ());
		// vr_et_m = self;
		G->vr_et_m = G->self;
		// self = p;
		G->self = Ent (p);
		// vr_et_m.health = 1000;
		G->vr_et_m.set (&qfields::health, 1000.0f);
		// return;
		return;
	}
	// vr_et_m = VR_ET_Grunt(ahead);
	G->vr_et_m = qc::VR_ET_Grunt (ahead);
	// setorigin(vr_et_m, p.origin + v_forward * ahead - '0 0 1');
	bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * ahead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
	// };
}

// vr_flatembedwalk_test.qc:132
float VR_FW_How (Ent self, Ent p, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FW_How);
	float t0;
	// if(VR_EH_Blade() != world)
	I (OFS_RETURN) = qc::VR_EH_Blade (self).ofs ();
	if (I (OFS_RETURN) != G->world.ofs ())
	{
		// return 3;
		return 3.0f;
	}
	// if(!VRIsHandWeaponless(p, cVR_MainHand))
	t0 = E (p)->weapon;
	if (!((t0 + (E (p)->weapon2 * 0.0f)) == 0.0f))
	{
		// return 1;
		return 1.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_flatembedwalk_test.qc:145
void VR_FW_Frame ()
{
	QCPP_ENTERF (4282);
	float t1 = F (77522); // (read before written on a path: the VM's slot)
	float t2 = F (77523); // (read before written on a path: the VM's slot)
	float t3 = F (77524); // (read before written on a path: the VM's slot)
	float t, d, ternary, ternary_77504, ternary_77505, ternary_77508, armOn3, armOn, walked, stillStuck, easeGrip,
	    easedN, t0;
	int p, w, ternary_77506, ternary_77507, ternary_77509, ternary_77511, ternary_77512, how, ternary_77515, ternary_77516;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (Ent (p));
	if (!QI (t0))
	{
		// VR_Test_Check(FALSE, "flat-screen play only (-flatscreenmode)");
		qc::VR_Test_Check (0.0f, qstr::flat_screen_play_only_flatscreenmode);
		// VR_FW_Finish();
		qc::VR_FW_Finish ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_et_case > VR_FW_LAST)
	if (G->vr_et_case > qk::VR_FW_LAST)
	{
		// VR_FW_Finish();
		qc::VR_FW_Finish ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > qk::VR_ET_GIVEUP)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %s state %g", vr_fw_name, vr_et_s));
		bi::sprintf (qstr::timed_out_case_s_state_g, G->vr_fw_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_FW_Next();
		qc::VR_FW_Next (game::self ());
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(w != world && (vr_et_s == 2 || (vr_et_s >= 3 && vr_et_s <= 6)))
	t0 = w != G->world.ofs ();
	if (QI (t0))
	{
		t1 = G->vr_et_s == 2.0f;
		if (!QI (t1))
		{
			t3 = G->vr_et_s <= 6.0f;
			t2 = (G->vr_et_s >= 3.0f) && t3;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// float d = w.vr_stick_depth + w.vr_stick_slide;
		d = E (w)->vr_stick_depth + E (w)->vr_stick_slide;
		// if(vr_et_s <= 3)
		if (G->vr_et_s <= 3.0f)
		{
			// vr_fw_dcut3 = max(vr_fw_dcut3, vr_fw_dmax - d);
			G->vr_fw_dcut3 = qbi::max_ (G->vr_fw_dcut3, G->vr_fw_dmax - d);
			// vr_fw_dmax = max(vr_fw_dmax, d);
			G->vr_fw_dmax = qbi::max_ (G->vr_fw_dmax, d);
			// else
			// vr_fw_dcut = max(vr_fw_dcut, vr_fw_dmax6 - d);
		}
		else
		{
			G->vr_fw_dcut = qbi::max_ (G->vr_fw_dcut, G->vr_fw_dmax6 - d);
			// vr_fw_dmax6 = max(vr_fw_dmax6, d);
			G->vr_fw_dmax6 = qbi::max_ (G->vr_fw_dmax6, d);
			// if(cvar_hget(cvarh_scratch1) == 3 && vr_et_s == 6)
		}
		t0 = qbi::cvar_hget (G->cvarh_scratch1) == 3.0f;
		t1 = G->vr_et_s == 6.0f;
		if (t0 && t1)
		{
			// VR_Test_Print(sprintf("f %g in %.1f past main %.1f off %.1f gap main %.1f held %g\n", time, d, p.vr_embed_armpast_y, p.vr_embed_armpast_x, p.vr_embed_armgap_y,
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::f_g_in_1f_past_main,
			                 G->time,
			                 d,
			                 E (p)->vr_embed_armpast.y,
			                 E (p)->vr_embed_armpast.x,
			                 E (p)->vr_embed_armgap.y,
			                 E (w)->vr_hold_hands)
			        .bits ())));
		}
		// if(vr_et_m != world && (vr_et_m.flags & FL_MONSTER) && vr_et_m.health > 0 && vr_et_m.takedamage && (vr_et_s < 3 || vr_et_s == 6 || vr_et_case == 3 || vr_et_case
	}
	t0 = G->vr_et_m != G->world;
	if (QI (t0))
	{
		t1 = (float)((int)E (G->vr_et_m)->flags & (int)qk::FL_MONSTER);
	}
	t0 = (t0 && t1) && E (G->vr_et_m)->health > 0.0f;
	t1 = E (G->vr_et_m)->takedamage;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (G->vr_et_s < 3.0f) || (G->vr_et_s == 6.0f);
		t1 = t1 || (G->vr_et_case == 3.0f);
		t1 = t1 || (G->vr_et_case >= 4.0f);
	}
	if (t0 && t1)
	{
		// vr_et_m.nextthink = time + 0.5;
		QSETF (G->vr_et_m, fld::nextthink, 307784, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		QSETV3 (G->vr_et_m, fld::velocity, 307786, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if(vr_et_s >= 3 && vr_et_s <= 6)
	if ((G->vr_et_s >= 3.0f) && (G->vr_et_s <= 6.0f))
	{
		// vr_fw_gapmain = max(vr_fw_gapmain, p.vr_embed_armgap_y);
		G->vr_fw_gapmain = qbi::max_ (G->vr_fw_gapmain, E (p)->vr_embed_armgap.y);
		// vr_fw_gapoff = max(vr_fw_gapoff, (vr_et_case >= 4) ? p.vr_embed_armgap_x : 0);
		if (G->vr_et_case >= 4.0f)
		{
			ternary = E (p)->vr_embed_armgap.x;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_fw_gapoff = qbi::max_ (G->vr_fw_gapoff, ternary);
		// if(cvar_hget(cvarh_scratch1) == 2)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) == 2.0f;
		if (QI (t0))
		{
			// vr_fw_w != world ? vr_fw_w.vr_hold_far : -1, w != world, vr_fw_w != world ? vr_fw_w.vr_stick_depth + vr_fw_w.vr_stick_slide : -1));
			if (G->vr_fw_w != G->world)
			{
				ternary_77504 = E (G->vr_fw_w)->vr_hold_far;
			}
			else
			{
				ternary_77504 = -1.0f;
			}
			t0 = w != G->world.ofs ();
			if (G->vr_fw_w != G->world)
			{
				ternary_77505 = E (G->vr_fw_w)->vr_stick_depth + E (G->vr_fw_w)->vr_stick_slide;
			}
			else
			{
				ternary_77505 = -1.0f;
			}
			bi::dprint (bi::sprintf (qstr::flatembedwalk_f_g_gap_main_1f,
			                         G->vr_fw_frames,
			                         E (p)->vr_embed_armgap.y,
			                         E (p)->vr_embed_armgap.x,
			                         E (p)->vr_embed_armpast.y,
			                         ternary_77504,
			                         t0,
			                         ternary_77505));
		}
		// if(vr_et_s == 0)
	}
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		QSETV3 (p, fld::velocity, 307839, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_FW_Setup();
		qc::VR_FW_Setup ();
		// vr_fw_gapmain = 0;
		G->vr_fw_gapmain = 0.0f;
		// vr_fw_gapoff = 0;
		G->vr_fw_gapoff = 0.0f;
		// vr_fw_frames = 0;
		G->vr_fw_frames = 0.0f;
		// vr_fw_end = 0;
		G->vr_fw_end = 0.0f;
		// vr_fw_bothmin = 0;
		G->vr_fw_bothmin = 0.0f;
		// vr_fw_hold = 0;
		G->vr_fw_hold = 0.0f;
		// vr_fw_pastmain = -1000;
		G->vr_fw_pastmain = -1000.0f;
		// vr_fw_pastoff = -1000;
		G->vr_fw_pastoff = -1000.0f;
		// vr_fw_stillgapm = 0;
		G->vr_fw_stillgapm = 0.0f;
		// vr_fw_stillgapo = 0;
		G->vr_fw_stillgapo = 0.0f;
		// vr_fw_walkpast = -1000;
		G->vr_fw_walkpast = -1000.0f;
		// vr_fw_stillin = 1;
		G->vr_fw_stillin = 1.0f;
		// vr_fw_dmax = 0;
		G->vr_fw_dmax = 0.0f;
		// vr_fw_dmax6 = 0;
		G->vr_fw_dmax6 = 0.0f;
		// vr_fw_dcut = 0;
		G->vr_fw_dcut = 0.0f;
		// vr_fw_dcut3 = 0;
		G->vr_fw_dcut3 = 0.0f;
		// vr_fw_w = world;
		G->vr_fw_w = G->world;
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 1 && t > 0.4 && VRGetEntWeapon(p, cVR_MainHand) != WID_FIST && (vr_et_case == 0 || vr_et_m.takedamage))
	t0 = (G->vr_et_s == 1.0f) && (t > 0.400000006f);
	if (QI (t0))
	{
		t1 = E (p)->weapon;
		t3 = (t1 + (E (p)->weapon2 * 0.0f)) != 0.0f;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = (G->vr_et_case == 0.0f) || E (G->vr_et_m)->takedamage;
	}
	if (t0 && t3)
	{
		// dprint(sprintf("flatembedwalk: case %s\n", vr_fw_name));
		bi::dprint (bi::sprintf (qstr::flatembedwalk_case_s_nl, G->vr_fw_name));
		// vr_fw_hp = vr_et_m.health;
		G->vr_fw_hp = E (G->vr_et_m)->health;
		// localcmd("vr_flat_punch v\n");
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 2 && (w != world || t > 0.9))
	t0 = G->vr_et_s == 2.0f;
	if (QI (t0))
	{
		t3 = (w != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t0 && t3)
	{
		// VR_Test_Check(w != world, sprintf("%s: V's thrust sticks the blade (%s)", vr_fw_name, w != world ? sprintf("%.1f units in", w.vr_stick_depth) : "not stuck"));
		t0 = w != G->world.ofs ();
		if (w != G->world.ofs ())
		{
			t3 = bi::sprintf (qstr::n1f_units_in, E (w)->vr_stick_depth).bits ();
			ternary_77506 = QI (t3);
		}
		else
		{
			ternary_77506 = qstr::not_stuck.id ();
		}
		bi::sprintf (qstr::s_v_s_thrust_sticks_the, G->vr_fw_name, ternary_77506);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_FW_Next();
			qc::VR_FW_Next (game::self ());
			// return;
			QCPP_LEAVE ();
			return;
		}
		// vr_fw_w = w;
		G->vr_fw_w = Ent (w);
		// VR_Test_Print(sprintf("%s: the blade is %s in (%.1f units of the %.1f it was going to)\n", vr_test_tag, w.vr_stick_embed == AXESTICK_POINT ? "point first" : "by
		if (E (w)->vr_stick_embed == qk::AXESTICK_POINT)
		{
			ternary_77507 = qstr::point_first.id ();
		}
		else
		{
			ternary_77507 = qstr::by_its_edge.id ();
			// w.vr_stick_depth + w.vr_stick_slide, w.vr_stick_goal));
		}
		qc::VR_Test_Print (Str (
		    QI (bi::sprintf (qstr::s_the_blade_is_s_in,
		                     G->vr_test_tag,
		                     ternary_77507,
		                     E (w)->vr_stick_depth + E (w)->vr_stick_slide,
		                     E (w)->vr_stick_goal)
		            .bits ())));
		// if(vr_et_case == 6)
		if (G->vr_et_case == 6.0f)
		{
			// VR_Test_Print(sprintf("%s: its swing did %g damage\n", vr_test_tag, vr_fw_hp - vr_et_m.health));
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::s_its_swing_did_g_damage, G->vr_test_tag, G->vr_fw_hp - E (G->vr_et_m)->health).bits ())));
			// VR_Test_Check(w.vr_stick_embed == AXESTICK_EDGE, sprintf("%s: its V went in by its edge, not its point (how %g)", vr_fw_name, w.vr_stick_embed));
			t0 = E (w)->vr_stick_embed == qk::AXESTICK_EDGE;
			bi::sprintf (qstr::s_its_v_went_in_by, G->vr_fw_name, E (w)->vr_stick_embed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(vr_et_case == 1)
		if (G->vr_et_case == 1.0f)
		{
			// vr_et_m.health = 1;
			QSETF (G->vr_et_m, fld::health, 307957, 1.0f);
			// T_Damage(vr_et_m, p, p, 2); // (a ragdoll with the sword in)
			qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
		}
		// VR_ET_To(3);
		qc::VR_ET_To (3.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 3 && vr_et_case >= 4)
	t3 = G->vr_et_case >= 4.0f;
	if ((G->vr_et_s == 3.0f) && t3)
	{
		// vr_fw_hold = vr_fw_hold + 1;
		G->vr_fw_hold = G->vr_fw_hold + 1.0f;
		// if(w != world && VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED && VR_Hand_BusyEnt(p, cVR_OffHand) == w)
		t0 = w != G->world.ofs ();
		if (QI (t0))
		{
			if (I (617))
			{
				ternary_77508 = E (p)->vr_hold_kind_off;
			}
			else
			{
				ternary_77508 = E (p)->vr_hold_kind_main;
			}
			t3 = ternary_77508 == qk::VR_HOLD_EMBED;
		}
		t0 = t0 && t3;
		if (QI (t0))
		{
			if (I (617))
			{
				ternary_77509 = E (p)->vr_hold_ent_off.ofs ();
			}
			else
			{
				ternary_77509 = E (p)->vr_hold_ent_main.ofs ();
			}
			t3 = ternary_77509 == w;
		}
		if (t0 && t3)
		{
			// vr_fw_bothmin = vr_fw_bothmin + 1;
			G->vr_fw_bothmin = G->vr_fw_bothmin + 1.0f;
		}
		// if(t > 1)
		if (!(t > 1.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		// float armOn3 = (cvar_hget(cvarh_vr_flat_embed_arm) != 0);
		armOn3 = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f;
		// if(armOn3)
		if (armOn3 != 0.0f)
		{
			// VR_Test_Check(vr_fw_bothmin >= vr_fw_hold - 1, sprintf("%s: the other hand holds the stuck blade too (%g of %g frames)", vr_fw_name, vr_fw_bothmin, vr_fw_hold))
			t0 = G->vr_fw_bothmin >= (G->vr_fw_hold - 1.0f);
			bi::sprintf (qstr::s_the_other_hand_holds_the, G->vr_fw_name, G->vr_fw_bothmin, G->vr_fw_hold);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(vr_fw_bothmin == 0, sprintf("%s: with vr_flat_embed_arm 0 no undroppable off hand attaches (%g of %g frames)", vr_fw_name, vr_fw_bothmin, vr_fw_ho
		}
		else
		{
			t0 = G->vr_fw_bothmin == 0.0f;
			bi::sprintf (qstr::s_with_vr_flat_embed_arm, G->vr_fw_name, G->vr_fw_bothmin, G->vr_fw_hold);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_fw_gapoff <= VR_FW_TOL, sprintf("%s: the other hand on its arm (at most %.1f cm off, %g allowed)", vr_fw_name, vr_fw_gapoff, VR_FW_TOL));
		}
		t0 = G->vr_fw_gapoff <= G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		bi::sprintf (qstr::s_the_other_hand_on_its, G->vr_fw_name, G->vr_fw_gapoff, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ET_To(6);
		qc::VR_ET_To (6.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 3 && t > 0.5) // (the stretch eased in, the ragdoll fallen)
	if ((G->vr_et_s == 3.0f) && (t > 0.5f))
	{
		// VR_ET_To(6);
		qc::VR_ET_To (6.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 6) // (standing still: nothing moves the drawn hand off its arm, nothing pulls the blade out)
	if (G->vr_et_s == 6.0f)
	{
		// vr_fw_pastmain = max(vr_fw_pastmain, p.vr_embed_armpast_y);
		G->vr_fw_pastmain = qbi::max_ (G->vr_fw_pastmain, E (p)->vr_embed_armpast.y);
		// vr_fw_stillgapm = max(vr_fw_stillgapm, p.vr_embed_armgap_y);
		G->vr_fw_stillgapm = qbi::max_ (G->vr_fw_stillgapm, E (p)->vr_embed_armgap.y);
		// if(vr_et_case >= 4)
		if (G->vr_et_case >= 4.0f)
		{
			// vr_fw_pastoff = max(vr_fw_pastoff, p.vr_embed_armpast_x);
			G->vr_fw_pastoff = qbi::max_ (G->vr_fw_pastoff, E (p)->vr_embed_armpast.x);
			// vr_fw_stillgapo = max(vr_fw_stillgapo, p.vr_embed_armgap_x);
			G->vr_fw_stillgapo = qbi::max_ (G->vr_fw_stillgapo, E (p)->vr_embed_armgap.x);
		}
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// vr_fw_stillin = 0;
			G->vr_fw_stillin = 0.0f;
		}
		// if(t > 0.5)
		if (!(t > 0.5f))
		{
			QCPP_LEAVE ();
			return;
		}
		// vr_test_tag, vr_fw_stillgapm, vr_fw_stillgapo, vr_fw_pastmain, vr_fw_pastoff),
		bi::sprintf (qstr::s_stood_still_after_the_stab,
		             G->vr_test_tag,
		             G->vr_fw_stillgapm,
		             G->vr_fw_stillgapo,
		             G->vr_fw_pastmain,
		             G->vr_fw_pastoff);
		// vr_fw_dmax6, vr_fw_dcut, vr_fw_stillin ? "still stuck" : "the hold ended")));
		t3 = F (OFS_RETURN);
		if (G->vr_fw_stillin != 0.0f)
		{
			ternary_77511 = qstr::still_stuck.id ();
		}
		else
		{
			ternary_77511 = qstr::the_hold_ended.id ();
		}
		bi::sprintf (qstr::the_blade_1f_units_in_back, G->vr_fw_dmax6, G->vr_fw_dcut, ternary_77511);
		qc::VR_Test_Print (Str (QI (bi::strcat (Str (QI (t3)), Str (QI (F (OFS_RETURN)))).bits ())));
		// VR_Test_Check(vr_fw_dcut <= VR_FW_CREEPTOL, sprintf("%s: standing still, the blade stays in (came back out by %.1f units on its own, %g allowed)", vr_fw_name, v
		t0 = G->vr_fw_dcut <= qk::VR_FW_CREEPTOL;
		bi::sprintf (qstr::s_standing_still_the_blade_stays, G->vr_fw_name, G->vr_fw_dcut, qk::VR_FW_CREEPTOL);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_et_case == 1 || vr_fw_dcut3 <= VR_FW_CREEPTOL, sprintf("%s: the stab's own half second, the blade stays in (came back out by %.1f units, %g all
		t0 = (G->vr_et_case == 1.0f) || (G->vr_fw_dcut3 <= qk::VR_FW_CREEPTOL);
		bi::sprintf (qstr::s_the_stab_s_own_half, G->vr_fw_name, G->vr_fw_dcut3, qk::VR_FW_CREEPTOL);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_fw_stillgapm <= VR_FW_TOL && vr_fw_stillgapo <= VR_FW_TOL,
		t0 = (G->vr_fw_stillgapm <= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) &&
		     (G->vr_fw_stillgapo <= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// sprintf("%s: standing still, the drawn hand stays on its arm (main %.1f, off %.1f cm off, %g allowed)", vr_fw_name, vr_fw_stillgapm, vr_fw_stillgapo, VR_FW_TOL)
		bi::sprintf (qstr::s_standing_still_the_drawn_hand,
		             G->vr_fw_name,
		             G->vr_fw_stillgapm,
		             G->vr_fw_stillgapo,
		             G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_fw_stillin, sprintf("%s: standing still, the blade stays in the body (nothing moves the drawn hand: %s)", vr_fw_name, vr_fw_stillin ? "" : "the
		if (G->vr_fw_stillin != 0.0f)
		{
			ternary_77512 = qstr::empty.id ();
		}
		else
		{
			ternary_77512 = qstr::the_hold_ended.id ();
		}
		bi::sprintf (qstr::s_standing_still_the_blade_stays_2, G->vr_fw_name, ternary_77512);
		qc::VR_Test_Check (G->vr_fw_stillin, Str (QI (F (OFS_RETURN))));
		// vr_fw_from = p.origin;
		G->vr_fw_from = E (p)->origin;
		// cvar_set("vr_embed_probe", "reset");
		bi::cvar_set (qstr::vr_embed_probe, qstr::reset);
		// localcmd("+back\n");
		bi::localcmd (qstr::back_nl_2);
		// VR_ET_To(4);
		qc::VR_ET_To (4.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 4)
	if (G->vr_et_s == 4.0f)
	{
		// vr_fw_frames = vr_fw_frames + 1;
		G->vr_fw_frames = G->vr_fw_frames + 1.0f;
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// vr_fw_walkpast = max(vr_fw_walkpast, p.vr_embed_armpast_y);
			G->vr_fw_walkpast = qbi::max_ (G->vr_fw_walkpast, E (p)->vr_embed_armpast.y);
		}
		// if(w == world || t > 3)
		if (!((w == G->world.ofs ()) || (t > 3.0f)))
		{
			QCPP_LEAVE ();
			return;
		}
		// vr_fw_end = VR_FW_How(p, vr_fw_w);
		G->vr_fw_end = qc::VR_FW_How (game::self (), Ent (p), G->vr_fw_w);
		// localcmd("-back\n");
		bi::localcmd (qstr::back_nl);
		// VR_ET_To(5);
		qc::VR_ET_To (5.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 5 && t > 0.5) // (the hand's ease back to its arm over)
	if ((G->vr_et_s == 5.0f) && (t > 0.5f))
	{
		// float armOn = (cvar_hget(cvarh_vr_flat_embed_arm) != 0);
		armOn = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f;
		// string how = vr_fw_end == 1 ? "came out into the hand" : (vr_fw_end == 2 ? "let go, it stays in" : "still held");
		if (G->vr_fw_end == 1.0f)
		{
			ternary_77515 = qstr::came_out_into_the_hand.id ();
		}
		else
		{
			if (G->vr_fw_end == 2.0f)
			{
				ternary_77516 = qstr::let_go_it_stays_in.id ();
			}
			else
			{
				ternary_77516 = qstr::still_held.id ();
			}
			ternary_77515 = ternary_77516;
		}
		how = ternary_77515;
		// float walked = vlen(p.origin - vr_fw_from);
		walked = qbi::vlen (E (p)->origin - G->vr_fw_from);
		// float stillStuck = (vr_fw_w != world && VR_AxeStick_IsStuck(vr_fw_w));
		stillStuck = G->vr_fw_w != G->world && qc::VR_AxeStick_IsStuck (G->vr_fw_w);
		// vr_test_tag, walked, vr_fw_frames, how, vr_fw_gapmain, vr_fw_gapoff));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_walked_0f_units_in_g, G->vr_test_tag, walked, G->vr_fw_frames, how, G->vr_fw_gapmain, G->vr_fw_gapoff)
		        .bits ())));
		// VR_Test_Check(vr_fw_gapmain <= VR_FW_TOL && vr_fw_gapoff <= VR_FW_TOL,
		t0 = (G->vr_fw_gapmain <= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) &&
		     (G->vr_fw_gapoff <= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// sprintf("%s: walking away, the hand stays on the wrist (main %.1f, off %.1f cm off its arm at most, %g allowed)", vr_fw_name, vr_fw_gapmain, vr_fw_gapoff, VR_FW
		bi::sprintf (qstr::s_walking_away_the_hand_stays,
		             G->vr_fw_name,
		             G->vr_fw_gapmain,
		             G->vr_fw_gapoff,
		             G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_fw_end == 1)
		if (G->vr_fw_end == 1.0f)
		{
			// float easeGrip = cvar_hget(cvarh_vr_embed_probe_grip);
			easeGrip = qbi::cvar_hget (G->cvarh_vr_embed_probe_grip);
			// float easedN = cvar_hget(cvarh_vr_embed_probe_eased);
			easedN = qbi::cvar_hget (G->cvarh_vr_embed_probe_eased);
			// VR_Test_Check(easedN > 0 && easeGrip >= 0 && easeGrip <= VR_FW_EASEGRIPTOL,
			t0 = (easedN > 0.0f) && (easeGrip >= 0.0f);
			t0 = t0 && (easeGrip <= qk::VR_FW_EASEGRIPTOL);
			// sprintf("%s: release ease keeps weapon and hand locked together (%.2f cm off over %g frames, %g allowed)", vr_fw_name, easeGrip, easedN, VR_FW_EASEGRIPTOL));
			bi::sprintf (qstr::s_release_ease_keeps_weapon_and, G->vr_fw_name, easeGrip, easedN, qk::VR_FW_EASEGRIPTOL);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(vr_et_case == 6)
		if (G->vr_et_case == 6.0f)
		{
			// VR_Test_Check(vr_fw_end != 1, sprintf("%s: walking away never draws the swung axe into the hand (%s, %.0f units walked)", vr_fw_name, how, walked));
			t0 = G->vr_fw_end != 1.0f;
			bi::sprintf (qstr::s_walking_away_never_draws_the, G->vr_fw_name, how, walked);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// if(armOn)
			if (armOn != 0.0f)
			{
				// VR_Test_Check(vr_fw_end == 2 && stillStuck && walked < 150,
				t0 = ((G->vr_fw_end == 2.0f) && stillStuck) && (walked < 150.0f);
				// sprintf("%s: with vr_flat_embed_arm 1 the arm lets go cleanly and axe stays in (%s, stuck %g, %.0f units walked)", vr_fw_name, how, stillStuck, walked));
				bi::sprintf (qstr::s_with_vr_flat_embed_arm_2, G->vr_fw_name, how, stillStuck, walked);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// VR_Test_Check(vr_fw_walkpast > cvar_hget(cvarh_vr_embed_arm_letgo),
				t0 = G->vr_fw_walkpast > qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo);
				// sprintf("%s: .vr_embed_armpast reports true unclamped past-reach while clamped (%.1f cm)", vr_fw_name, vr_fw_walkpast));
				bi::sprintf (qstr::s_vr_embed_armpast_reports_true, G->vr_fw_name, G->vr_fw_walkpast);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			// else if(armOn)
		}
		else if (armOn != 0.0f)
		{
			// if(vr_et_case == 3)
			if (G->vr_et_case == 3.0f)
			{
				// VR_Test_Check(vr_fw_end == 2 && stillStuck,
				t0 = (G->vr_fw_end == 2.0f) && stillStuck;
				// sprintf("%s: heavy body lets go and blade stays in (%s, stuck %g, %.0f units walked)", vr_fw_name, how, stillStuck, walked));
				bi::sprintf (qstr::s_heavy_body_lets_go_and, G->vr_fw_name, how, stillStuck, walked);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// VR_Test_Check(vr_fw_walkpast > 0,
				t0 = G->vr_fw_walkpast > 0.0f;
				// sprintf("%s: .vr_embed_armpast reports positive unclamped past-reach while clamped (%.1f cm)", vr_fw_name, vr_fw_walkpast));
				bi::sprintf (qstr::s_vr_embed_armpast_reports_positive, G->vr_fw_name, G->vr_fw_walkpast);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// else if(vr_et_case == 1 || vr_et_case == 2 || vr_et_case == 4 || vr_et_case == 5)
			}
			else
			{
				t0 = (G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f);
				t0 = t0 || (G->vr_et_case == 4.0f);
				if (t0 || (G->vr_et_case == 5.0f))
				{
					// VR_Test_Check(vr_fw_end == 1,
					t0 = G->vr_fw_end == 1.0f;
					// sprintf("%s: light body draws blade out into hand (%s, %.0f units walked)", vr_fw_name, how, walked));
					bi::sprintf (qstr::s_light_body_draws_blade_out, G->vr_fw_name, how, walked);
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
					// else
					// VR_Test_Check(vr_fw_end == 1 || vr_fw_end == 2,
				}
				else
				{
					t0 = (G->vr_fw_end == 1.0f) || (G->vr_fw_end == 2.0f);
					// sprintf("%s: the hold ends as he walks (%s, %.0f units walked)", vr_fw_name, how, walked));
					bi::sprintf (qstr::s_the_hold_ends_as_he, G->vr_fw_name, how, walked);
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
					// else
					// VR_Test_Check(vr_fw_end == 1 || vr_fw_end == 2 || vr_fw_end == 3,
				}
			}
		}
		else
		{
			t0 = (G->vr_fw_end == 1.0f) || (G->vr_fw_end == 2.0f);
			t0 = t0 || (G->vr_fw_end == 3.0f);
			// sprintf("%s: vr_flat_embed_arm 0 ran (%s, %.0f units walked)", vr_fw_name, how, walked));
			bi::sprintf (qstr::s_vr_flat_embed_arm_0, G->vr_fw_name, how, walked);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_FW_Next();
		}
		qc::VR_FW_Next (game::self ());
	}
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FW_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_FW_Finish ();
	QCPP_DONEG ();
}
void VR_FW_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_FW_Begin ();
	QCPP_DONEG ();
}
void VR_FW_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_FW_Next (game::self ());
	QCPP_DONEG ();
}
void VR_FW_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_FW_Setup ();
	QCPP_DONEG ();
}
void VR_FW_How ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FW_How (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_FW_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FW_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
