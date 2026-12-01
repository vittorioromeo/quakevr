// vr_embeddual_test.cpp -- the game code of QuakeC's vr_embeddual_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_embeddual_test.h"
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
constexpr int VR_ED_Begin = 4253;
constexpr int VR_ED_Give = 4254;
constexpr int VR_ED_HandName = 4255;
constexpr int VR_ED_Blade = 4256;
constexpr int VR_ED_Bit = 4257;
constexpr int VR_ED_Next = 4258;
constexpr int VR_ED_Step = 4259;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm case_0_pulled_out_dual_wielding {59819}; // "case 0, pulled out: dual wielding again, no hand on the g..."
constexpr game::StrImm case_0_pulled_out_the_axe {59818}; // "case 0, pulled out: the axe is in the main hand again (we..."
constexpr game::StrImm case_1_let_go_the_free {59821}; // "case 1, let go: the free hand goes onto the gun, the iron..."
constexpr game::StrImm case_1_let_go_the_off {59820}; // "case 1, let go: the off hand is empty, the axe still in t..."
constexpr game::StrImm case_g_before_dual_wielding_no {59807}; // "case %g, before: dual wielding, no hand on the gun, RMB n..."
constexpr game::StrImm case_g_embedded_each_mouse_button {59815}; // "case %g, embedded: each mouse button its own hand's, LMB ..."
constexpr game::StrImm case_g_embedded_the_gun_stays {59813}; // "case %g, embedded: the gun stays one-handed, no hand on i..."
constexpr game::StrImm case_g_embedded_the_ironsight_refused {59814}; // "case %g, embedded: the ironsight refused though asked for..."
constexpr game::StrImm case_g_embedded_the_s_hand {59812}; // "case %g, embedded: the %s hand is drawn on the blade it h..."
constexpr game::StrImm case_g_the_axe_s_swing {59808}; // "case %g: the axe's swing stays in the grunt, held (%g swi..."
constexpr game::StrImm case_g_the_axe_stuck_in {59810}; // "case %g: the axe stuck in the grunt, held by the %s hand ..."
constexpr game::StrImm embeddual {59802}; // "embeddual"
constexpr game::StrImm flat_play_off_run_with_flatscreenmode {59804}; // "flat play off: run with -flatscreenmode (Misc/quakevr/emb..."
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_case_g_the_axe_in {59805}; // "%s: case %g: the axe in the %s hand, the shotgun in the %..."
constexpr game::StrImm the_test_let_go {59817}; // "the test: let go"
constexpr game::StrImm the_test_pulled_out {59816}; // "the test: pulled out"
constexpr game::StrImm vr_flat_aim_0_nl {59803}; // "vr_flat_aim 0\n"
constexpr game::StrImm vr_flat_aim_1_nl {59811}; // "vr_flat_aim 1\n"
constexpr game::StrImm vr_flat_punch_s_nl {59809}; // "vr_flat_punch %s\n"
constexpr game::StrImm vr_flat_route_probe_nl {59806}; // "vr_flat_route_probe\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_embeddual_test.qc:19
void VR_ED_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Begin);
	// VR_Test_BeginFlags("embeddual", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::embeddual, G->TRUE_);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_et_on = 52;
	G->vr_et_on = 52.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_embeddual_test.qc:28
void VR_ED_Give (Ent self, float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Give);
	// VRSetEntWeapon(self, xHand, xWid);
	qc::VRSetEntWeapon (self, xHand, xWid);
	// VRSetEntWeaponFlags(self, xHand, 0);
	qc::VRSetEntWeaponFlags (self, xHand, 0.0f);
	// VRSetEntWeaponInst(self, xHand, WeaponInst_New(0));
	I (OFS_RETURN) = qc::WeaponInst_New (0.0f).ofs ();
	qc::VRSetEntWeaponInst (self, xHand, Ent (QI (F (OFS_RETURN))));
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// };
}

// vr_embeddual_test.qc:36
game::Str VR_ED_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_HandName);
	int ternary;
	// return xHand == cVR_MainHand ? "main" : "off";
	if (xHand == G->TRUE_)
	{
		ternary = qstr::main.id ();
		return game::Str (ternary);
	}
	ternary = qstr::off.id ();
	return game::Str (ternary);
}

// vr_embeddual_test.qc:41
Ent VR_ED_Blade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Blade);
	float ternary;
	int ternary_77500, ternary_77501;
	// return VR_Hand_Kind(self, vr_ed_hand) == VR_HOLD_EMBED ? VR_Hand_BusyEnt(self, vr_ed_hand) : world;
	if (G->vr_ed_hand == G->cVR_OffHand)
	{
		ternary = self->vr_hold_kind_off;
	}
	else
	{
		ternary = self->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		if (G->vr_ed_hand == G->cVR_OffHand)
		{
			ternary_77500 = self->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77500 = self->vr_hold_ent_main.ofs ();
		}
		ternary_77501 = ternary_77500;
		return Ent (ternary_77501);
	}
	ternary_77501 = G->world.ofs ();
	return Ent (ternary_77501);
}

// vr_embeddual_test.qc:46
float VR_ED_Bit (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Bit);
	float ternary;
	// return (vr_ed_bits & xBit) ? 1 : 0;
	if ((float)((int)G->vr_ed_bits & (int)xBit) != 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_embeddual_test.qc:51
void VR_ED_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Next);
	// localcmd("vr_flat_aim 0\n");
	bi::localcmd (qstr::vr_flat_aim_0_nl);
	// VR_ET_Clean();
	qc::VR_ET_Clean ();
	// vr_et_case = vr_et_case + 1;
	G->vr_et_case = G->vr_et_case + 1.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_embeddual_test.qc:59
void VR_ED_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Step);
	float t25 = F (85262); // (read before written on a path: the VM's slot)
	float t26 = F (85264); // (read before written on a path: the VM's slot)
	float t, gun, ternary, onBlade, ternary_77505, t4, t5, t11, t14, t19, t24;
	int p, w;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float gun = VRGetOtherHand(vr_ed_hand);
	gun = (G->cVR_OffHand * (G->vr_ed_hand != G->cVR_OffHand)) + (G->vr_ed_hand == G->cVR_OffHand);
	// if(vr_et_case > 1)
	if (G->vr_et_case > 1.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_s == 0 && !VR_FlatPlay(p))
	if (G->vr_et_s == 0.0f && !qc::VR_FlatPlay (Ent (p)))
	{
		// VR_Test_Check(FALSE, "flat play off: run with -flatscreenmode (Misc/quakevr/embeddual_test.sh)");
		qc::VR_Test_Check (G->cVR_OffHand, qstr::flat_play_off_run_with_flatscreenmode);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// vr_ed_hand = vr_et_case == 0 ? cVR_MainHand : cVR_OffHand;
		if (G->vr_et_case == 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		G->vr_ed_hand = ternary;
		// gun = VRGetOtherHand(vr_ed_hand);
		gun = (G->cVR_OffHand * (G->vr_ed_hand != G->cVR_OffHand)) + (G->vr_ed_hand == G->cVR_OffHand);
		// vr_ed_swings = 0;
		G->vr_ed_swings = 0.0f;
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// p.ammo_shells = 50;
		Ent (p).set (&qfields::ammo_shells, 50.0f);
		// VR_ED_Give(vr_ed_hand, WID_AXE);
		qc::VR_ED_Give (game::self (), G->vr_ed_hand, 2.0f);
		// VR_ED_Give(gun, WID_SHOTGUN);
		qc::VR_ED_Give (game::self (), gun, 4.0f);
		// vr_et_m = VR_ET_Grunt(44);
		G->vr_et_m = qc::VR_ET_Grunt (44.0f);
		// VR_ED_HandName(vr_ed_hand), VR_ED_HandName(gun), VR_FlatPlay(p)));
		I (OFS_RETURN) = qc::VR_ED_HandName (G->vr_ed_hand).id ();
		t4 = F (OFS_RETURN);
		I (OFS_RETURN) = qc::VR_ED_HandName (gun).id ();
		t5 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_FlatPlay (Ent (p));
		qc::VR_Test_Print (game::Str (
		    QI (bi::sprintf (qstr::s_case_g_the_axe_in, G->vr_test_tag, G->vr_et_case, t4, t5, F (OFS_RETURN)).bits ())));
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// return;
		return;
	}
	// if(vr_et_s == 1 && t > 0.6) // (the weapons taken up: their pose eased in)
	if ((G->vr_et_s == 1.0f) && (t > 0.600000024f))
	{
		// localcmd("vr_flat_route_probe\n");
		bi::localcmd (qstr::vr_flat_route_probe_nl);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// return;
		return;
	}
	// if(vr_et_s == 2 && t > 0.05)
	t5 = t > 0.0500000007f;
	if ((G->vr_et_s == 2.0f) && t5)
	{
		// vr_ed_bits = cvar_hget(cvarh_vr_flat_route_seen);
		G->vr_ed_bits = qbi::cvar_hget (G->cvarh_vr_flat_route_seen);
		// VR_Test_Check(!VR_ED_Bit(256) && !VR_ED_Bit(16), sprintf("case %g, before: dual wielding, no hand on the gun, RMB not the ironsight's (bits %g)", vr_et_case, vr
		t4 = !qc::VR_ED_Bit (256.0f);
		if (QI (t4))
		{
			t5 = !qc::VR_ED_Bit (16.0f);
		}
		t4 = t4 && t5;
		bi::sprintf (qstr::case_g_before_dual_wielding_no, G->vr_et_case, G->vr_ed_bits);
		qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
		// VR_ET_To(3);
		qc::VR_ET_To (3.0f);
		// return;
		return;
	}
	// if(vr_et_s == 3)
	if (G->vr_et_s == 3.0f)
	{
		// if(VR_ED_Blade() != world)
		I (OFS_RETURN) = qc::VR_ED_Blade (game::self ()).ofs ();
		if (I (OFS_RETURN) != G->world.ofs ())
		{
			// VR_ET_To(4);
			qc::VR_ET_To (4.0f);
			// return;
			return;
		}
		// if(vr_ed_swings == 0 || t > 1.2) // (a swing and its way back; one that missed or didn't stay in: again)
		t5 = t > 1.20000005f;
		if ((G->vr_ed_swings == 0.0f) || t5)
		{
			// if(vr_ed_swings >= 4)
			if (G->vr_ed_swings >= 4.0f)
			{
				// VR_Test_Check(FALSE, sprintf("case %g: the axe's swing stays in the grunt, held (%g swings)", vr_et_case, vr_ed_swings));
				bi::sprintf (qstr::case_g_the_axe_s_swing, G->vr_et_case, G->vr_ed_swings);
				qc::VR_Test_Check (G->cVR_OffHand, game::Str (QI (F (OFS_RETURN))));
				// VR_ED_Next();
				qc::VR_ED_Next ();
				// return;
				return;
			}
			// if(vr_et_m == world || vr_et_m.health <= 0)
			t4 = G->vr_et_m == G->world;
			if (!QI (t4))
			{
				t5 = E (G->vr_et_m)->health <= 0.0f;
			}
			if (t4 || t5)
			{
				// vr_et_m = VR_ET_Grunt(44);
				G->vr_et_m = qc::VR_ET_Grunt (44.0f);
			}
			// vr_et_m.health = 1000;
			G->vr_et_m.set (&qfields::health, 1000.0f);
			// localcmd(sprintf("vr_flat_punch %s\n", VR_ED_HandName(vr_ed_hand)));
			I (OFS_RETURN) = qc::VR_ED_HandName (G->vr_ed_hand).id ();
			bi::localcmd (bi::sprintf (qstr::vr_flat_punch_s_nl, F (OFS_RETURN)));
			// vr_ed_swings = vr_ed_swings + 1;
			G->vr_ed_swings = G->vr_ed_swings + 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
		}
		// return;
		return;
	}
	// entity w = VR_ED_Blade();
	w = qc::VR_ED_Blade (game::self ()).ofs ();
	// if(vr_et_s == 4 && t > 0.4) // (stuck: the hold settled)
	if ((G->vr_et_s == 4.0f) && (t > 0.400000006f))
	{
		// VR_Test_Check(w != world, sprintf("case %g: the axe stuck in the grunt, held by the %s hand (swing %g)", vr_et_case, VR_ED_HandName(vr_ed_hand), vr_ed_swings));
		t4 = w != G->world.ofs ();
		I (OFS_RETURN) = qc::VR_ED_HandName (G->vr_ed_hand).id ();
		bi::sprintf (qstr::case_g_the_axe_stuck_in, G->vr_et_case, F (OFS_RETURN), G->vr_ed_swings);
		qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
		// localcmd("vr_flat_aim 1\n");
		bi::localcmd (qstr::vr_flat_aim_1_nl);
		// VR_ET_To(5);
		qc::VR_ET_To (5.0f);
		// return;
		return;
	}
	// if(vr_et_s == 5 && t > 0.5) // (past the ironsight's travel, were it to come up)
	if ((G->vr_et_s == 5.0f) && (t > 0.5f))
	{
		// localcmd("vr_flat_route_probe\n");
		bi::localcmd (qstr::vr_flat_route_probe_nl);
		// VR_ET_To(6);
		qc::VR_ET_To (6.0f);
		// return;
		return;
	}
	// if(vr_et_s == 6 && t > 0.05)
	if ((G->vr_et_s == 6.0f) && (t > 0.0500000007f))
	{
		// vr_ed_bits = cvar_hget(cvarh_vr_flat_route_seen);
		G->vr_ed_bits = qbi::cvar_hget (G->cvarh_vr_flat_route_seen);
		// float onBlade = VR_ED_Bit(vr_ed_hand == cVR_MainHand ? 512 : 1024);
		if (G->vr_ed_hand == G->TRUE_)
		{
			ternary_77505 = 512.0f;
		}
		else
		{
			ternary_77505 = 1024.0f;
		}
		onBlade = qc::VR_ED_Bit (ternary_77505);
		// VR_Test_Check(w != world && onBlade, sprintf("case %g, embedded: the %s hand is drawn on the blade it holds (held %g, drawn on it %g)", vr_et_case,
		t4 = (w != G->world.ofs ()) && onBlade;
		// VR_ED_HandName(vr_ed_hand), w != world, onBlade));
		I (OFS_RETURN) = qc::VR_ED_HandName (G->vr_ed_hand).id ();
		bi::sprintf (qstr::case_g_embedded_the_s_hand, G->vr_et_case, F (OFS_RETURN), float (w != G->world.ofs ()), onBlade);
		qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(!VR_ED_Bit(256) && !VRGet2HAiming(p), sprintf("case %g, embedded: the gun stays one-handed, no hand on it (bits %g, 2H aiming %g)", vr_et_case, vr
		t4 = !qc::VR_ED_Bit (256.0f) && !(!(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_)));
		t11 = !(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_));
		bi::sprintf (qstr::case_g_embedded_the_gun_stays, G->vr_et_case, G->vr_ed_bits, t11);
		qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(!VR_ED_Bit(32) && !VR_ED_Bit(16), sprintf("case %g, embedded: the ironsight refused though asked for, RMB not its (bits %g)", vr_et_case, vr_ed_bi
		t4 = !qc::VR_ED_Bit (32.0f) && !qc::VR_ED_Bit (16.0f);
		bi::sprintf (qstr::case_g_embedded_the_ironsight_refused, G->vr_et_case, G->vr_ed_bits);
		qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_ED_Bit(1) && VR_ED_Bit(8), sprintf("case %g, embedded: each mouse button its own hand's, LMB the main, RMB the off (bits %g)", vr_et_case, vr_e
		t4 = qc::VR_ED_Bit (1.0f);
		if (t4 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_ED_Bit (8.0f);
		}
		t4 = t4 && F (OFS_RETURN);
		bi::sprintf (qstr::case_g_embedded_each_mouse_button, G->vr_et_case, G->vr_ed_bits);
		qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// if(vr_et_case == 0)
			if (G->vr_et_case == 0.0f)
			{
				// VR_Embed_Free(w, "the test: pulled out");
				qc::VR_Embed_Free (Ent (w), qstr::the_test_pulled_out);
				// else
				// VR_Embed_DropHand(w, vr_ed_hand, "the test: let go");
			}
			else
			{
				qc::VR_Embed_DropHand (Ent (w), G->vr_ed_hand, qstr::the_test_let_go);
				// vr_et_w = w;
			}
		}
		G->vr_et_w = Ent (w);
		// VR_ET_To(7);
		qc::VR_ET_To (7.0f);
		// return;
		return;
	}
	// if(vr_et_s == 7 && t > 0.8) // (the hand's ease off the blade, and onto the gun or into the ironsight)
	if ((G->vr_et_s == 7.0f) && (t > 0.800000012f))
	{
		// localcmd("vr_flat_route_probe\n");
		bi::localcmd (qstr::vr_flat_route_probe_nl);
		// VR_ET_To(8);
		qc::VR_ET_To (8.0f);
		// return;
		return;
	}
	// if(vr_et_s == 8 && t > 0.05)
	if ((G->vr_et_s == 8.0f) && (t > 0.0500000007f))
	{
		// vr_ed_bits = cvar_hget(cvarh_vr_flat_route_seen);
		G->vr_ed_bits = qbi::cvar_hget (G->cvarh_vr_flat_route_seen);
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_Test_Check(VRGetEntWeapon(p, vr_ed_hand) == WID_AXE && w == world, sprintf("case 0, pulled out: the axe is in the main hand again (weapon %g)", VRGetEntWeapo
			t14 = ((E (p)->weapon * (G->vr_ed_hand != G->cVR_OffHand)) +
			       (E (p)->weapon2 * (G->vr_ed_hand == G->cVR_OffHand))) == 2.0f;
			t14 = t14 && (w == G->world.ofs ());
			t19 = G->vr_ed_hand == G->cVR_OffHand;
			bi::sprintf (qstr::case_0_pulled_out_the_axe,
			             (E (p)->weapon * (G->vr_ed_hand != G->cVR_OffHand)) + (E (p)->weapon2 * t19));
			qc::VR_Test_Check (t14, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!VR_ED_Bit(256) && !VR_ED_Bit(32) && !VR_ED_Bit(16), sprintf("case 0, pulled out: dual wielding again, no hand on the gun, no ironsight (bits %g)"
			t14 = !qc::VR_ED_Bit (256.0f);
			if (QI (t14))
			{
				t19 = !qc::VR_ED_Bit (32.0f);
			}
			t14 = (t14 && t19) && !qc::VR_ED_Bit (16.0f);
			bi::sprintf (qstr::case_0_pulled_out_dual_wielding, G->vr_ed_bits);
			qc::VR_Test_Check (t14, game::Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(w == world && VRIsHandWeaponless(p, vr_ed_hand) && vr_et_w != world && vr_et_w.vr_stick_kind != 0,
		}
		else
		{
			t14 = w == G->world.ofs ();
			if (QI (t14))
			{
				t25 = E (p)->weapon2 * (G->vr_ed_hand == G->cVR_OffHand);
				t26 = ((E (p)->weapon * (G->vr_ed_hand != G->cVR_OffHand)) + t25) == 0.0f;
			}
			t24 = G->vr_et_w != G->world;
			t14 = ((t14 && t26) && t24) && E (G->vr_et_w)->vr_stick_kind != 0.0f;
			// sprintf("case 1, let go: the off hand is empty, the axe still in the grunt (stuck %g)", vr_et_w != world && vr_et_w.vr_stick_kind != 0));
			t24 = G->vr_et_w != G->world;
			if (QI (t24))
			{
				t25 = E (G->vr_et_w)->vr_stick_kind != 0.0f;
			}
			bi::sprintf (qstr::case_1_let_go_the_off, float (t24 && t25));
			qc::VR_Test_Check (t14, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_ED_Bit(256) && VR_ED_Bit(32), sprintf("case 1, let go: the free hand goes onto the gun, the ironsight asked for comes up (bits %g)", vr_ed_bits
			t14 = qc::VR_ED_Bit (256.0f);
			if (t14 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_ED_Bit (32.0f);
			}
			t14 = t14 && F (OFS_RETURN);
			bi::sprintf (qstr::case_1_let_go_the_free, G->vr_ed_bits);
			qc::VR_Test_Check (t14, game::Str (QI (F (OFS_RETURN))));
			// VR_ED_Next();
		}
		qc::VR_ED_Next ();
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ED_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_ED_Begin ();
	QCPP_DONEG ();
}
void VR_ED_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_ED_Give (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ED_HandName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ED_HandName (F (OFS_PARM0)).id ();
}
void VR_ED_Blade ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ED_Blade (game::self ()).ofs ();
}
void VR_ED_Bit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ED_Bit (F (OFS_PARM0));
}
void VR_ED_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_ED_Next ();
	QCPP_DONEG ();
}
void VR_ED_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_ED_Step ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
