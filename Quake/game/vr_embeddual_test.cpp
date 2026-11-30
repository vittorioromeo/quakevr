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
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int localcmd = 39;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_embeddual_test.qc:19
void VR_ED_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Begin, 3);
	// VR_Test_BeginFlags("embeddual", VR_TEST_LOUD);
	I(OFS_PARM0) = QSTR(59802, "embeddual");
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(304543, 2, qct::VR_Test_BeginFlags);
	// vr_eh_home = VR_Player().origin;
	I(OFS_PARM0) = G->world.ofs ();
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(304547, 3, 17); // find
	G->vr_eh_home = E(I(OFS_RETURN))->origin;
	// vr_et_on = 52;
	G->vr_et_on = 52.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(304552, 1, qct::VR_ET_To);
	// };
}

// vr_embeddual_test.qc:28
void VR_ED_Give (float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Give, 4);
	// VRSetEntWeapon(self, xHand, xWid);
	qc::VRSetEntWeapon(G->self.ofs (), xHand, xWid);
	// VRSetEntWeaponFlags(self, xHand, 0);
	qc::VRSetEntWeaponFlags(G->self.ofs (), xHand, 0.0f);
	// VRSetEntWeaponInst(self, xHand, WeaponInst_New(0));
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	qc::VRSetEntWeaponInst(G->self.ofs (), xHand, QI(F(OFS_RETURN)));
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// };
}

// vr_embeddual_test.qc:36
int VR_ED_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_HandName, 2);
	int ternary;
	// return xHand == cVR_MainHand ? "main" : "off";
	if (xHand == G->TRUE_)
	{
		ternary = QSTR(53500, "main");
		return ternary;
	}
	ternary = QSTR(53501, "off");
	return ternary;
}

// vr_embeddual_test.qc:41
int VR_ED_Blade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Blade, 2);
	const Ent self = game::self ();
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
		return ternary_77501;
	}
	ternary_77501 = G->world.ofs ();
	return ternary_77501;
}

// vr_embeddual_test.qc:46
float VR_ED_Bit (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Bit, 3);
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
	const FnFrame frame (fnum::VR_ED_Next, 2);
	// localcmd("vr_flat_aim 0\n");
	I(OFS_PARM0) = QSTR(59803, "vr_flat_aim 0\n");
	QCPP_BUILTIN(304601, 1, 39); // localcmd
	// VR_ET_Clean();
	QCPP_CALL(304602, 0, qct::VR_ET_Clean);
	// vr_et_case = vr_et_case + 1;
	G->vr_et_case = G->vr_et_case + 1.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(304605, 1, qct::VR_ET_To);
	// };
}

// vr_embeddual_test.qc:59
void VR_ED_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ED_Step, 8);
	float t25 = F(85262); // (read before written on a path: the VM's slot)
	float t26 = F(85264); // (read before written on a path: the VM's slot)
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
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_s == 0 && !VR_FlatPlay(p))
	if (G->vr_et_s == 0.0f && !qc::VR_FlatPlay(p))
	{
		// VR_Test_Check(FALSE, "flat play off: run with -flatscreenmode (Misc/quakevr/embeddual_test.sh)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(59804, "flat play off: run with -flatscreenmode (Misc/quakevr/embedd..."));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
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
		QBUILTIN(qb::setorigin, p, G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.ammo_shells = 50;
		Ent (p).set (&qfields::ammo_shells, 50.0f);
		// VR_ED_Give(vr_ed_hand, WID_AXE);
		qc::VR_ED_Give(G->vr_ed_hand, 2.0f);
		// VR_ED_Give(gun, WID_SHOTGUN);
		qc::VR_ED_Give(gun, 4.0f);
		// vr_et_m = VR_ET_Grunt(44);
		G->vr_et_m = Ent (qc::VR_ET_Grunt(44.0f));
		// VR_ED_HandName(vr_ed_hand), VR_ED_HandName(gun), VR_FlatPlay(p)));
		I(OFS_RETURN) = qc::VR_ED_HandName(G->vr_ed_hand);
		t4 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VR_ED_HandName(gun);
		t5 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_FlatPlay(p);
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(59805, "%s: case %g: the axe in the %s hand, the shotgun in the %s h..."), G->vr_test_tag, G->vr_et_case, t4, t5, F(OFS_RETURN))));
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// return;
		return;
	}
	// if(vr_et_s == 1 && t > 0.6) // (the weapons taken up: their pose eased in)
	if ((G->vr_et_s == 1.0f) && (t > 0.600000024f))
	{
		// localcmd("vr_flat_route_probe\n");
		QBUILTIN(qb::localcmd, QSTR(59806, "vr_flat_route_probe\n"));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// return;
		return;
	}
	// if(vr_et_s == 2 && t > 0.05)
	t5 = t > 0.0500000007f;
	if ((G->vr_et_s == 2.0f) && t5)
	{
		// vr_ed_bits = cvar_hget(cvarh_vr_flat_route_seen);
		G->vr_ed_bits = qbi::cvar_hget(G->cvarh_vr_flat_route_seen);
		// VR_Test_Check(!VR_ED_Bit(256) && !VR_ED_Bit(16), sprintf("case %g, before: dual wielding, no hand on the gun, RMB not the ironsight's (bits %g)", vr_et_case, vr
		t4 = !qc::VR_ED_Bit(256.0f);
		if (QI(t4))
		{
			t5 = !qc::VR_ED_Bit(16.0f);
		}
		t4 = t4 && t5;
		QBUILTIN(qb::sprintf, QSTR(59807, "case %g, before: dual wielding, no hand on the gun, RMB not ..."), G->vr_et_case, G->vr_ed_bits);
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// return;
		return;
	}
	// if(vr_et_s == 3)
	if (G->vr_et_s == 3.0f)
	{
		// if(VR_ED_Blade() != world)
		I(OFS_RETURN) = qc::VR_ED_Blade();
		if (I(OFS_RETURN) != G->world.ofs ())
		{
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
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
				QBUILTIN(qb::sprintf, QSTR(59808, "case %g: the axe's swing stays in the grunt, held (%g swings..."), G->vr_et_case, G->vr_ed_swings);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_ED_Next();
				qc::VR_ED_Next();
				// return;
				return;
			}
			// if(vr_et_m == world || vr_et_m.health <= 0)
			t4 = G->vr_et_m == G->world;
			if (!QI(t4))
			{
				t5 = E(G->vr_et_m)->health <= 0.0f;
			}
			if (t4 || t5)
			{
				// vr_et_m = VR_ET_Grunt(44);
				G->vr_et_m = Ent (qc::VR_ET_Grunt(44.0f));
			}
			// vr_et_m.health = 1000;
			Ent (G->vr_et_m).set (&qfields::health, 1000.0f);
			// localcmd(sprintf("vr_flat_punch %s\n", VR_ED_HandName(vr_ed_hand)));
			I(OFS_RETURN) = qc::VR_ED_HandName(G->vr_ed_hand);
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59809, "vr_flat_punch %s\n"), F(OFS_RETURN)));
			// vr_ed_swings = vr_ed_swings + 1;
			G->vr_ed_swings = G->vr_ed_swings + 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
		}
		// return;
		return;
	}
	// entity w = VR_ED_Blade();
	w = qc::VR_ED_Blade();
	// if(vr_et_s == 4 && t > 0.4) // (stuck: the hold settled)
	if ((G->vr_et_s == 4.0f) && (t > 0.400000006f))
	{
		// VR_Test_Check(w != world, sprintf("case %g: the axe stuck in the grunt, held by the %s hand (swing %g)", vr_et_case, VR_ED_HandName(vr_ed_hand), vr_ed_swings));
		t4 = w != G->world.ofs ();
		I(OFS_RETURN) = qc::VR_ED_HandName(G->vr_ed_hand);
		QBUILTIN(qb::sprintf, QSTR(59810, "case %g: the axe stuck in the grunt, held by the %s hand (sw..."), G->vr_et_case, F(OFS_RETURN), G->vr_ed_swings);
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// localcmd("vr_flat_aim 1\n");
		QBUILTIN(qb::localcmd, QSTR(59811, "vr_flat_aim 1\n"));
		// VR_ET_To(5);
		qc::VR_ET_To(5.0f);
		// return;
		return;
	}
	// if(vr_et_s == 5 && t > 0.5) // (past the ironsight's travel, were it to come up)
	if ((G->vr_et_s == 5.0f) && (t > 0.5f))
	{
		// localcmd("vr_flat_route_probe\n");
		QBUILTIN(qb::localcmd, QSTR(59806, "vr_flat_route_probe\n"));
		// VR_ET_To(6);
		qc::VR_ET_To(6.0f);
		// return;
		return;
	}
	// if(vr_et_s == 6 && t > 0.05)
	if ((G->vr_et_s == 6.0f) && (t > 0.0500000007f))
	{
		// vr_ed_bits = cvar_hget(cvarh_vr_flat_route_seen);
		G->vr_ed_bits = qbi::cvar_hget(G->cvarh_vr_flat_route_seen);
		// float onBlade = VR_ED_Bit(vr_ed_hand == cVR_MainHand ? 512 : 1024);
		if (G->vr_ed_hand == G->TRUE_)
		{
			ternary_77505 = 512.0f;
		}
		else
		{
			ternary_77505 = 1024.0f;
		}
		onBlade = qc::VR_ED_Bit(ternary_77505);
		// VR_Test_Check(w != world && onBlade, sprintf("case %g, embedded: the %s hand is drawn on the blade it holds (held %g, drawn on it %g)", vr_et_case,
		t4 = (w != G->world.ofs ()) && onBlade;
		// VR_ED_HandName(vr_ed_hand), w != world, onBlade));
		I(OFS_RETURN) = qc::VR_ED_HandName(G->vr_ed_hand);
		QBUILTIN(qb::sprintf, QSTR(59812, "case %g, embedded: the %s hand is drawn on the blade it hold..."), G->vr_et_case, F(OFS_RETURN), float(w != G->world.ofs ()), onBlade);
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// VR_Test_Check(!VR_ED_Bit(256) && !VRGet2HAiming(p), sprintf("case %g, embedded: the gun stays one-handed, no hand on it (bits %g, 2H aiming %g)", vr_et_case, vr
		t4 = !qc::VR_ED_Bit(256.0f) && !(!(!(float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_)));
		t11 = !(!(float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_));
		QBUILTIN(qb::sprintf, QSTR(59813, "case %g, embedded: the gun stays one-handed, no hand on it (..."), G->vr_et_case, G->vr_ed_bits, t11);
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// VR_Test_Check(!VR_ED_Bit(32) && !VR_ED_Bit(16), sprintf("case %g, embedded: the ironsight refused though asked for, RMB not its (bits %g)", vr_et_case, vr_ed_bi
		t4 = !qc::VR_ED_Bit(32.0f) && !qc::VR_ED_Bit(16.0f);
		QBUILTIN(qb::sprintf, QSTR(59814, "case %g, embedded: the ironsight refused though asked for, R..."), G->vr_et_case, G->vr_ed_bits);
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_ED_Bit(1) && VR_ED_Bit(8), sprintf("case %g, embedded: each mouse button its own hand's, LMB the main, RMB the off (bits %g)", vr_et_case, vr_e
		t4 = qc::VR_ED_Bit(1.0f);
		if (t4 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_ED_Bit(8.0f);
		}
		t4 = t4 && F(OFS_RETURN);
		QBUILTIN(qb::sprintf, QSTR(59815, "case %g, embedded: each mouse button its own hand's, LMB the..."), G->vr_et_case, G->vr_ed_bits);
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// if(vr_et_case == 0)
			if (G->vr_et_case == 0.0f)
			{
				// VR_Embed_Free(w, "the test: pulled out");
				qc::VR_Embed_Free(w, QSTR(59816, "the test: pulled out"));
				// else
				// VR_Embed_DropHand(w, vr_ed_hand, "the test: let go");
			}
			else
			{
				qc::VR_Embed_DropHand(w, G->vr_ed_hand, QSTR(59817, "the test: let go"));
				// vr_et_w = w;
			}
		}
		G->vr_et_w = Ent (w);
		// VR_ET_To(7);
		qc::VR_ET_To(7.0f);
		// return;
		return;
	}
	// if(vr_et_s == 7 && t > 0.8) // (the hand's ease off the blade, and onto the gun or into the ironsight)
	if ((G->vr_et_s == 7.0f) && (t > 0.800000012f))
	{
		// localcmd("vr_flat_route_probe\n");
		QBUILTIN(qb::localcmd, QSTR(59806, "vr_flat_route_probe\n"));
		// VR_ET_To(8);
		qc::VR_ET_To(8.0f);
		// return;
		return;
	}
	// if(vr_et_s == 8 && t > 0.05)
	if ((G->vr_et_s == 8.0f) && (t > 0.0500000007f))
	{
		// vr_ed_bits = cvar_hget(cvarh_vr_flat_route_seen);
		G->vr_ed_bits = qbi::cvar_hget(G->cvarh_vr_flat_route_seen);
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_Test_Check(VRGetEntWeapon(p, vr_ed_hand) == WID_AXE && w == world, sprintf("case 0, pulled out: the axe is in the main hand again (weapon %g)", VRGetEntWeapo
			t14 = ((E(p)->weapon * (G->vr_ed_hand != G->cVR_OffHand)) + (E(p)->weapon2 * (G->vr_ed_hand == G->cVR_OffHand))) == 2.0f;
			t14 = t14 && (w == G->world.ofs ());
			t19 = G->vr_ed_hand == G->cVR_OffHand;
			QBUILTIN(qb::sprintf, QSTR(59818, "case 0, pulled out: the axe is in the main hand again (weapo..."), (E(p)->weapon * (G->vr_ed_hand != G->cVR_OffHand)) + (E(p)->weapon2 * t19));
			qc::VR_Test_Check(t14, QI(F(OFS_RETURN)));
			// VR_Test_Check(!VR_ED_Bit(256) && !VR_ED_Bit(32) && !VR_ED_Bit(16), sprintf("case 0, pulled out: dual wielding again, no hand on the gun, no ironsight (bits %g)"
			t14 = !qc::VR_ED_Bit(256.0f);
			if (QI(t14))
			{
				t19 = !qc::VR_ED_Bit(32.0f);
			}
			t14 = (t14 && t19) && !qc::VR_ED_Bit(16.0f);
			QBUILTIN(qb::sprintf, QSTR(59819, "case 0, pulled out: dual wielding again, no hand on the gun,..."), G->vr_ed_bits);
			qc::VR_Test_Check(t14, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(w == world && VRIsHandWeaponless(p, vr_ed_hand) && vr_et_w != world && vr_et_w.vr_stick_kind != 0,
		}
		else
		{
			t14 = w == G->world.ofs ();
			if (QI(t14))
			{
				t25 = E(p)->weapon2 * (G->vr_ed_hand == G->cVR_OffHand);
				t26 = ((E(p)->weapon * (G->vr_ed_hand != G->cVR_OffHand)) + t25) == 0.0f;
			}
			t24 = G->vr_et_w != G->world;
			t14 = ((t14 && t26) && t24) && E(G->vr_et_w)->vr_stick_kind != 0.0f;
			// sprintf("case 1, let go: the off hand is empty, the axe still in the grunt (stuck %g)", vr_et_w != world && vr_et_w.vr_stick_kind != 0));
			t24 = G->vr_et_w != G->world;
			if (QI(t24))
			{
				t25 = E(G->vr_et_w)->vr_stick_kind != 0.0f;
			}
			QBUILTIN(qb::sprintf, QSTR(59820, "case 1, let go: the off hand is empty, the axe still in the ..."), float(t24 && t25));
			qc::VR_Test_Check(t14, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_ED_Bit(256) && VR_ED_Bit(32), sprintf("case 1, let go: the free hand goes onto the gun, the ironsight asked for comes up (bits %g)", vr_ed_bits
			t14 = qc::VR_ED_Bit(256.0f);
			if (t14 != 0.0f)
			{
				F(OFS_RETURN) = qc::VR_ED_Bit(32.0f);
			}
			t14 = t14 && F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(59821, "case 1, let go: the free hand goes onto the gun, the ironsig..."), G->vr_ed_bits);
			qc::VR_Test_Check(t14, QI(F(OFS_RETURN)));
			// VR_ED_Next();
		}
		qc::VR_ED_Next();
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
	float *const qg = qcvm->globals;
	qc::VR_ED_Begin ();
	QCPP_DONEG();
}
void VR_ED_Give ()
{
	float *const qg = qcvm->globals;
	qc::VR_ED_Give (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ED_HandName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ED_HandName (F(OFS_PARM0));
}
void VR_ED_Blade ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ED_Blade ();
}
void VR_ED_Bit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ED_Bit (F(OFS_PARM0));
}
void VR_ED_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_ED_Next ();
	QCPP_DONEG();
}
void VR_ED_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_ED_Step ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
