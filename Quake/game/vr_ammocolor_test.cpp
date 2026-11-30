// vr_ammocolor_test.cpp -- the game code of QuakeC's vr_ammocolor_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ammocolor_test.h"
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
constexpr int remove = 14;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int bprint = 21;
constexpr int dprint = 22;
constexpr int sprintf = 65;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ACT_Gun = 21727;
constexpr int VR_ACT_Fill = 21728;
constexpr int VR_ACT_Wid = 21729;
constexpr int VR_ACT_Name = 21730;
constexpr int VR_ACT_Give = 21731;
constexpr int VR_ACT_End = 21732;
constexpr int VR_ACT_Start = 21733;
constexpr int VR_AmmoColor_TestFrame = 21734;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ammocolor_test.qc:34
float VR_ACT_Gun (float c)
{
	const FnFrame frame (fnum::VR_ACT_Gun, 2);
	// if(c >= 19) { return 0; }
	if (c >= 19.0f)
	{
		return 0.0f;
	}
	// if(c < 15) { return floor(c / 3); }
	if (c < 15.0f)
	{
		return qbi::floor(c / 3.0f);
	}
	// if(c < 17) { return 1; }
	if (c < 17.0f)
	{
		return 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_ammocolor_test.qc:42
float VR_ACT_Fill (float c)
{
	const FnFrame frame (fnum::VR_ACT_Fill, 2);
	float ternary, ternary_77501, t0;
	// if(c >= 19) { return c == 19 ? 0 : (c == 20 || c == 22) ? 1 : 2; }
	if (c >= 19.0f)
	{
		if (c == 19.0f)
		{
			ternary = 0.0f;
			return ternary;
		}
		if ((c == 20.0f) || (c == 22.0f))
		{
			ternary_77501 = 1.0f;
		}
		else
		{
			ternary_77501 = 2.0f;
		}
		ternary = ternary_77501;
		return ternary;
	}
	// if(c < 15) { return c - 3 * floor(c / 3); }
	if (c < 15.0f)
	{
		t0 = 3.0f * qbi::floor(c / 3.0f);
		return c - t0;
	}
	// if(c == 15 || c == 18) { return 1; }
	if ((c == 15.0f) || (c == 18.0f))
	{
		return 1.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_ammocolor_test.qc:51
float VR_ACT_Wid (float g_)
{
	const FnFrame frame (fnum::VR_ACT_Wid, 2);
	// if(g == 1) { return WID_NAILGUN; }
	if (g_ == 1.0f)
	{
		return 6.0f;
	}
	// if(g == 2) { return WID_NAILPISTOL; }
	if (g_ == 2.0f)
	{
		return 29.0f;
	}
	// if(g == 3) { return WID_REVOLVER; }
	if (g_ == 3.0f)
	{
		return 31.0f;
	}
	// if(g == 4) { return WID_SUPER_SHOTGUN; }
	if (g_ == 4.0f)
	{
		return 5.0f;
	}
	// return WID_SHOTGUN;
	return 4.0f;
}

// vr_ammocolor_test.qc:60
int VR_ACT_Name (float g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ACT_Name, 2);
	// if(g == 1) { return "nailgun"; }
	if (g_ == 1.0f)
	{
		return QSTR(58998, "nailgun");
	}
	// if(g == 2) { return "nail pistol"; }
	if (g_ == 2.0f)
	{
		return QSTR(72223, "nail pistol");
	}
	// if(g == 3) { return "revolver"; }
	if (g_ == 3.0f)
	{
		return QSTR(58166, "revolver");
	}
	// if(g == 4) { return "Widowmaker"; }
	if (g_ == 4.0f)
	{
		return QSTR(70372, "Widowmaker");
	}
	// return "shotgun";
	return QSTR(58864, "shotgun");
}

// vr_ammocolor_test.qc:70
float VR_ACT_Give (float xHand, float g_, float xFill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ACT_Give, 13);
	float size, clip;
	int p, os, inst;
	// entity p = vr_act_player;
	p = G->vr_act_player.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	Ent (p).set (&qfields::ammo_rockets, 100.0f);
	Ent (p).set (&qfields::ammo_nails, 100.0f);
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// VRGiveEntWeapon(p, xHand, VR_ACT_Wid(g), 0, 0);
	F(OFS_RETURN) = qc::VR_ACT_Wid(g_);
	qc::VRGiveEntWeapon(p, xHand, F(OFS_RETURN), 0.0f, 0.0f);
	// if(g == 4)
	if (g_ == 4.0f)
	{
		// entity inst = VRGetEntWeaponInst(p, xHand);
		inst = qc::VRGetEntWeaponInst(p, xHand);
		// if(inst != world)
		if (inst != G->world.ofs ())
		{
			// inst.wi_adup = inst.wi_adup | ad_IT_UPGRADE_SSG; // (AD's upgrade: the super shotgun is the Widowmaker)
			Ent (inst).set (&qfields::wi_adup, (float)((int)E(inst)->wi_adup | (int)G->VR_ATT_DAGGER_));
		}
		// float size = VR_ClipSizeIn(p, xHand);
	}
	size = qc::VR_ClipSizeIn(p, xHand);
	// float clip = size;
	clip = size;
	// if(xFill == 1) { clip = max(1, floor(size * 0.2)); }
	if (xFill == 1.0f)
	{
		clip = qbi::max_(1.0f, qbi::floor(size * 0.200000003f));
	}
	// if(xFill == 2) { clip = 0; }
	if (xFill == 2.0f)
	{
		clip = 0.0f;
	}
	// VRSetEntWeaponClip(p, xHand, clip);
	qc::VRSetEntWeaponClip(p, xHand, clip);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// updateAmmoCounters();
	qc::updateAmmoCounters();
	// self = os;
	G->self = Ent (os);
	// vr_act_loaded = clip;
	G->vr_act_loaded = clip;
	// return size;
	return size;
}

// vr_ammocolor_test.qc:97
void VR_ACT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ACT_End, 1);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// if(vr_act_prop != world) { remove(vr_act_prop); vr_act_prop = world; }
	if (G->vr_act_prop != G->world)
	{
		QBUILTIN(qb::remove, G->vr_act_prop);
		G->vr_act_prop = G->world;
	}
	// cvar_set("vr_ammo_color_probe", "-1");
	QBUILTIN(qb::cvar_set, QSTR(75639, "vr_ammo_color_probe"), QSTR(54936, "-1"));
	// cvar_set("vr_ammo_color_warn", ftos(vr_act_warn));
	QBUILTIN(qb::ftos, G->vr_act_warn);
	QBUILTIN(qb::cvar_set, QSTR(51549, "vr_ammo_color_warn"), F(OFS_RETURN));
	// cvar_set("vr_ammo_color_debug", ftos(vr_act_debug));
	QBUILTIN(qb::ftos, G->vr_act_debug);
	QBUILTIN(qb::cvar_set, QSTR(51544, "vr_ammo_color_debug"), F(OFS_RETURN));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_act_grip));
	QBUILTIN(qb::ftos, G->vr_act_grip);
	QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), F(OFS_RETURN));
	// cvar_set("vr_wofs_wpntxtmode_37", ftos(vr_act_npText));
	QBUILTIN(qb::ftos, G->vr_act_npText);
	QBUILTIN(qb::cvar_set, QSTR(53394, "vr_wofs_wpntxtmode_37"), F(OFS_RETURN));
	// cvar_set("vr_wofs_wpntxtmode_39", ftos(vr_act_rvText));
	QBUILTIN(qb::ftos, G->vr_act_rvText);
	QBUILTIN(qb::cvar_set, QSTR(53395, "vr_wofs_wpntxtmode_39"), F(OFS_RETURN));
	// vr_act_case = -1;
	G->vr_act_case = -1.0f;
	// };
}

// vr_ammocolor_test.qc:110
void VR_ACT_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ACT_Start, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float c, g_, fill, warn, ternary_77504, ternary_77505, ternary_77506, ternary_77508, ternary_77509, t0;
	int ternary, p, os;
	// float c = vr_act_case;
	c = G->vr_act_case;
	// float g = VR_ACT_Gun(c);
	g_ = qc::VR_ACT_Gun(c);
	// float fill = VR_ACT_Fill(c);
	fill = qc::VR_ACT_Fill(c);
	// float warn = c < 17 || (c >= 19 && c < 24);
	t0 = c < 17.0f;
	if (!QI(t0))
	{
		t1 = (c >= 19.0f) && (c < 24.0f);
	}
	warn = t0 || t1;
	// cvar_set("vr_ammo_color_warn", warn ? "1" : "0");
	if (warn != 0.0f)
	{
		ternary = QSTR(54853, "1");
	}
	else
	{
		ternary = QSTR(53525, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(51549, "vr_ammo_color_warn"), ternary);
	// vr_act_hand = (c == 15 || c == 16) ? cVR_OffHand : cVR_MainHand;
	if ((c == 15.0f) || (c == 16.0f))
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->TRUE_;
	}
	G->vr_act_hand = ternary_77504;
	// vr_act_mode = c < 19 ? 0 : c < 22 ? 1 : 2;
	if (c < 19.0f)
	{
		ternary_77505 = 0.0f;
	}
	else
	{
		if (c < 22.0f)
		{
			ternary_77506 = 1.0f;
		}
		else
		{
			ternary_77506 = 2.0f;
		}
		ternary_77505 = ternary_77506;
	}
	G->vr_act_mode = ternary_77505;
	// if(vr_act_prop != world) { remove(vr_act_prop); vr_act_prop = world; }
	if (G->vr_act_prop != G->world)
	{
		QBUILTIN(qb::remove, G->vr_act_prop);
		G->vr_act_prop = G->world;
	}
	// cvar_set("vr_ammo_color_probe", "-1");
	QBUILTIN(qb::cvar_set, QSTR(75639, "vr_ammo_color_probe"), QSTR(54936, "-1"));
	// cvar_set("vr_ammo_color_seen", "-1");
	QBUILTIN(qb::cvar_set, QSTR(51545, "vr_ammo_color_seen"), QSTR(54936, "-1"));
	// cvar_set("vr_ammo_color_seen2", "-1");
	QBUILTIN(qb::cvar_set, QSTR(51546, "vr_ammo_color_seen2"), QSTR(54936, "-1"));
	// cvar_set("vr_ammo_color_seen3", "-1");
	QBUILTIN(qb::cvar_set, QSTR(51547, "vr_ammo_color_seen3"), QSTR(54936, "-1"));
	// cvar_set("vr_ammo_color_seen4", "-1");
	QBUILTIN(qb::cvar_set, QSTR(51548, "vr_ammo_color_seen4"), QSTR(54936, "-1"));
	// entity p = vr_act_player;
	p = G->vr_act_player.ofs ();
	// if(vr_act_mode == 2)
	if (G->vr_act_mode == 2.0f)
	{
		// vr_act_size = WeaponIdToBaseClipSize(WID_SHOTGUN);
		G->vr_act_size = qc::WeaponIdToBaseClipSize(4.0f);
		// vr_act_loaded = fill == 0 ? vr_act_size : fill == 1 ? max(1, floor(vr_act_size * 0.2)) : 0;
		if (fill == 0.0f)
		{
			ternary_77508 = G->vr_act_size;
		}
		else
		{
			if (fill == 1.0f)
			{
				t0 = qbi::max_(1.0f, qbi::floor(G->vr_act_size * 0.200000003f));
				ternary_77509 = t0;
			}
			else
			{
				ternary_77509 = 0.0f;
			}
			ternary_77508 = ternary_77509;
		}
		G->vr_act_loaded = ternary_77508;
		// vr_act_prop = CreateThrownWeapon(p, WID_SHOTGUN, 0, WeaponInst_New(vr_act_loaded),
		I(OFS_RETURN) = qc::WeaponInst_New(G->vr_act_loaded);
		// p.origin + '0 0 30', '0 0 0', '0 0 0', '0 0 0', 0, 0, 0);
		F(54559) = 0.0f;
		F(54562) = 0.0f;
		F(54605) = 0.0f;
		G->vr_act_prop = Ent (QCALLI(qc::CreateThrownWeapon, p, 4.0f, 0.0f, F(OFS_RETURN), E(p)->origin + glm::vec3(0.0f, 0.0f, 30.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
		// else
		// vr_act_size = VR_ACT_Give(vr_act_hand, g, fill);
	}
	else
	{
		G->vr_act_size = qc::VR_ACT_Give(G->vr_act_hand, g_, fill);
		// if(vr_act_mode == 1)
	}
	if (G->vr_act_mode == 1.0f)
	{
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// setHolsterWeapon(QVR_HS_LEFT_HIP_HOLSTER, WID_FIST); // (the left hip emptied: the last case's gun, a start's axe)
		qc::setHolsterWeapon(G->AID_LAVA_NAILS_, 0.0f);
		// setHolsterWeaponModel(QVR_HS_LEFT_HIP_HOLSTER, WeaponIdToModel(WID_FIST, 0));
		I(OFS_RETURN) = qc::WeaponIdToModel(0.0f, 0.0f);
		qc::setHolsterWeaponModel(G->AID_LAVA_NAILS_, QI(F(OFS_RETURN)));
		// setHolsterWeaponFlags(QVR_HS_LEFT_HIP_HOLSTER, 0);
		qc::setHolsterWeaponFlags(G->AID_LAVA_NAILS_, 0.0f);
		// VRSetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER, world);
		qc::VRSetEntHolsterWeaponInst(p, G->AID_LAVA_NAILS_, G->world.ofs ());
		// VRHolsterHandWeapon(p, vr_act_hand, QVR_HS_LEFT_HIP_HOLSTER); // (files the record under self)
		qc::VRHolsterHandWeapon(p, G->vr_act_hand, G->AID_LAVA_NAILS_);
		// self = os;
		G->self = Ent (os);
		// cvar_set("vr_ammo_color_probe", "2"); // (the left hip's stat: body::LeftHip)
		QBUILTIN(qb::cvar_set, QSTR(75639, "vr_ammo_color_probe"), QSTR(54925, "2"));
	}
	// if(g == 4 && vr_act_size <= 2)
	if ((g_ == 4.0f) && (G->vr_act_size <= 2.0f))
	{
		// VR_Test_Print("ammocolor: SKIP the Widowmaker (AD's upgrades are not on here)\n");
		qc::VR_Test_Print(QSTR(75640, "ammocolor: SKIP the Widowmaker (AD's upgrades are not on her..."));
		// vr_act_case = vr_act_case + 3;
		G->vr_act_case = G->vr_act_case + 3.0f;
		// if(vr_act_case >= VR_ACT_CASES) { VR_ACT_End(); return; }
		if (G->vr_act_case >= G->IID_ROCKETS_)
		{
			qc::VR_ACT_End();
			return;
		}
		// VR_ACT_Start();
		qc::VR_ACT_Start();
		// return;
		return;
	}
	// vr_act_expect = 0;
	G->vr_act_expect = 0.0f;
	// if(warn)
	if (warn != 0.0f)
	{
		// if(vr_act_loaded <= 0) { vr_act_expect = 2; }
		if (G->vr_act_loaded <= 0.0f)
		{
			G->vr_act_expect = 2.0f;
			// else if(vr_act_loaded < 0.25 * vr_act_size) { vr_act_expect = 1; }
		}
		else if (G->vr_act_loaded < (0.25f * G->vr_act_size))
		{
			G->vr_act_expect = 1.0f;
		}
		// vr_act_frames = 0;
	}
	G->vr_act_frames = 0.0f;
	// };
}

// vr_ammocolor_test.qc:168
void VR_AmmoColor_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoColor_TestFrame, 2);
	float req, seen, ternary, ternary_77502, ternary_77503, wantLoaded, ternary_77505, loaded, size, state, ok, t0, t1;
	int what, ternary_77511, ternary_77512, ternary_77513, ternary_77514, ternary_77515;
	// float req = cvar_hget(cvarh_vr_ammocolor_test);
	req = qbi::cvar_hget(G->cvarh_vr_ammocolor_test);
	// if(req)
	if (req != 0.0f)
	{
		// cvar_set("vr_ammocolor_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51554, "vr_ammocolor_test"), QSTR(53525, "0"));
		// vr_act_player = VR_Player();
		G->vr_act_player = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
		// if(!vr_act_player) { bprint("ammocolor: no player\n"); return; }
		if (!G->vr_act_player)
		{
			QBUILTIN(qb::bprint, QSTR(75641, "ammocolor: no player\n"));
			return;
		}
		// if(req == 2)
		if (req == 2.0f)
		{
			// VR_ACT_Give(cVR_MainHand, 0, 1);
			qc::VR_ACT_Give(G->TRUE_, 0.0f, 1.0f);
			// VR_ACT_Give(cVR_OffHand, 1, 2);
			qc::VR_ACT_Give(G->cVR_OffHand, 1.0f, 2.0f);
			// dprint("ammocolor: scene: a shotgun at a fifth in the main hand, an empty nailgun in the off hand\n");
			QBUILTIN(qb::dprint, QSTR(75642, "ammocolor: scene: a shotgun at a fifth in the main hand, an ..."));
			// return;
			return;
		}
		// if(req == 3)
		if (req == 3.0f)
		{
			// VR_ACT_Give(cVR_MainHand, 1, 2);
			qc::VR_ACT_Give(G->TRUE_, 1.0f, 2.0f);
			// dprint("ammocolor: scene: an empty nailgun in the main hand\n");
			QBUILTIN(qb::dprint, QSTR(75643, "ammocolor: scene: an empty nailgun in the main hand\n"));
			// return;
			return;
		}
		// VR_Test_BeginFlags("ammocolor", VR_TEST_LOUD); // (broadcast: its verdict ends a run without developer 1)
		qc::VR_Test_BeginFlags(QSTR(75644, "ammocolor"), G->TRUE_);
		// vr_act_warn = cvar_hget(cvarh_vr_ammo_color_warn);
		G->vr_act_warn = qbi::cvar_hget(G->cvarh_vr_ammo_color_warn);
		// vr_act_debug = cvar_hget(cvarh_vr_ammo_color_debug);
		G->vr_act_debug = qbi::cvar_hget(G->cvarh_vr_ammo_color_debug);
		// vr_act_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_act_grip = qbi::cvar_hget(G->cvarh_vr_weapon_grip_mode);
		// cvar_set("vr_weapon_grip_mode", "1");
		QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), QSTR(54853, "1"));
		// vr_act_npText = cvar_hget(cvarh_vr_wofs_wpntxtmode_37);
		G->vr_act_npText = qbi::cvar_hget(G->cvarh_vr_wofs_wpntxtmode_37);
		// vr_act_rvText = cvar_hget(cvarh_vr_wofs_wpntxtmode_39);
		G->vr_act_rvText = qbi::cvar_hget(G->cvarh_vr_wofs_wpntxtmode_39);
		// cvar_set("vr_wofs_wpntxtmode_37", "1");
		QBUILTIN(qb::cvar_set, QSTR(53394, "vr_wofs_wpntxtmode_37"), QSTR(54853, "1"));
		// cvar_set("vr_wofs_wpntxtmode_39", "1");
		QBUILTIN(qb::cvar_set, QSTR(53395, "vr_wofs_wpntxtmode_39"), QSTR(54853, "1"));
		// cvar_set("vr_ammo_color_debug", "1");
		QBUILTIN(qb::cvar_set, QSTR(51544, "vr_ammo_color_debug"), QSTR(54853, "1"));
		// vr_act_case = 0;
		G->vr_act_case = 0.0f;
		// VR_ACT_Start();
		qc::VR_ACT_Start();
		// return;
		return;
	}
	// if(vr_act_case < 0 || !vr_act_player)
	if ((G->vr_act_case < 0.0f) || QCPP_ENOT(G->vr_act_player))
	{
		// return;
		return;
	}
	// float seen = cvar_hget(vr_act_mode == 1 ? cvarh_vr_ammo_color_seen3 : vr_act_mode == 2 ? cvarh_vr_ammo_color_seen4 :
	if (G->vr_act_mode == 1.0f)
	{
		ternary = G->cvarh_vr_ammo_color_seen3;
	}
	else
	{
		if (G->vr_act_mode == 2.0f)
		{
			ternary_77502 = G->cvarh_vr_ammo_color_seen4;
			// vr_act_hand == cVR_OffHand ? cvarh_vr_ammo_color_seen2 : cvarh_vr_ammo_color_seen);
		}
		else
		{
			if (G->vr_act_hand == G->cVR_OffHand)
			{
				ternary_77503 = G->cvarh_vr_ammo_color_seen2;
			}
			else
			{
				ternary_77503 = G->cvarh_vr_ammo_color_seen;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	seen = qbi::cvar_hget(ternary);
	// float wantLoaded = cvar_hget(cvarh_vr_ammo_color_warn) ? vr_act_loaded : 0;
	t0 = qbi::cvar_hget(G->cvarh_vr_ammo_color_warn) != 0.0f;
	if (QI(t0))
	{
		ternary_77505 = G->vr_act_loaded;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	wantLoaded = ternary_77505;
	// float loaded = floor(seen / 10000);
	loaded = qbi::floor(seen / 10000.0f);
	// float size = floor((seen - loaded * 10000) / 10);
	size = qbi::floor((seen - (loaded * 10000.0f)) / 10.0f);
	// float state = seen - loaded * 10000 - size * 10;
	state = (seen - (loaded * 10000.0f)) - (size * 10.0f);
	// vr_act_frames = vr_act_frames + 1;
	G->vr_act_frames = G->vr_act_frames + 1.0f;
	// if(seen < 0 || loaded != wantLoaded || size != vr_act_size)
	t0 = (seen < 0.0f) || (loaded != wantLoaded);
	if (t0 || (size != G->vr_act_size))
	{
		// if(vr_act_frames > 90) // (a safety net: the readout shows a case within a few frames)
		if (G->vr_act_frames > 90.0f)
		{
			// VR_ACT_Name(VR_ACT_Gun(vr_act_case)), seen));
			I(OFS_RETURN) = qc::VR_ACT_Name(qc::VR_ACT_Gun(G->vr_act_case));
			qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(75645, "ammocolor: FAIL case %g (%s): timed out, the readout at %g\n"), G->vr_act_case, F(OFS_RETURN), seen)));
			// vr_test_fail = vr_test_fail + 1;
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			// else
			goto s782057;
		}
		// return;
		return;
	}
	// float ok = state == vr_act_expect;
	ok = state == G->vr_act_expect;
	// string what = sprintf("case %g: %s, %s, %g of %g loaded", vr_act_case, VR_ACT_Name(VR_ACT_Gun(vr_act_case)),
	I(OFS_RETURN) = qc::VR_ACT_Name(qc::VR_ACT_Gun(G->vr_act_case));
	// vr_act_mode == 1 ? "holstered" : vr_act_mode == 2 ? "lying" : vr_act_hand == cVR_OffHand ? "off hand" : "main hand", vr_act_loaded, vr_act_size);
	t1 = F(OFS_RETURN);
	if (G->vr_act_mode == 1.0f)
	{
		ternary_77511 = QSTR(75647, "holstered");
	}
	else
	{
		if (G->vr_act_mode == 2.0f)
		{
			ternary_77512 = QSTR(58570, "lying");
		}
		else
		{
			if (G->vr_act_hand == G->cVR_OffHand)
			{
				ternary_77513 = QSTR(55896, "off hand");
			}
			else
			{
				ternary_77513 = QSTR(55897, "main hand");
			}
			ternary_77512 = ternary_77513;
		}
		ternary_77511 = ternary_77512;
	}
	what = QBUILTINI(qb::sprintf, QSTR(75646, "case %g: %s, %s, %g of %g loaded"), G->vr_act_case, t1, ternary_77511, G->vr_act_loaded, G->vr_act_size);
	// VR_Test_Print(sprintf("ammocolor: %s %s%s: state %g (want %g)\n", ok ? "PASS" : "FAIL", what,
	if (ok != 0.0f)
	{
		ternary_77514 = QSTR(53506, "PASS");
	}
	else
	{
		ternary_77514 = QSTR(53507, "FAIL");
		// cvar_hget(cvarh_vr_ammo_color_warn) ? "" : ", the option off", state, vr_act_expect));
	}
	t0 = qbi::cvar_hget(G->cvarh_vr_ammo_color_warn) != 0.0f;
	if (QI(t0))
	{
		ternary_77515 = QSTR(53425, "");
	}
	else
	{
		ternary_77515 = QSTR(75649, ", the option off");
	}
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(75648, "ammocolor: %s %s%s: state %g (want %g)\n"), ternary_77514, what, ternary_77515, state, G->vr_act_expect)));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// vr_act_case = vr_act_case + 1;
s782057:
	G->vr_act_case = G->vr_act_case + 1.0f;
	// if(vr_act_case >= VR_ACT_CASES)
	if (G->vr_act_case >= G->IID_ROCKETS_)
	{
		// VR_ACT_End();
		qc::VR_ACT_End();
		// return;
		return;
	}
	// VR_ACT_Start();
	qc::VR_ACT_Start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ACT_Gun ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ACT_Gun (F(OFS_PARM0));
}
void VR_ACT_Fill ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ACT_Fill (F(OFS_PARM0));
}
void VR_ACT_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ACT_Wid (F(OFS_PARM0));
}
void VR_ACT_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ACT_Name (F(OFS_PARM0));
}
void VR_ACT_Give ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ACT_Give (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_ACT_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_ACT_End ();
	QCPP_DONEG();
}
void VR_ACT_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_ACT_Start ();
	QCPP_DONEG();
}
void VR_AmmoColor_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AmmoColor_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
