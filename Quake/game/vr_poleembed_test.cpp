// vr_poleembed_test.cpp -- the game code of QuakeC's vr_poleembed_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "gview/vr_poleembed_test.h"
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
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int localcmd = 39;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int weaponanygrip = 85;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PE_Finish = 4283;
constexpr int VR_PE_Begin = 4284;
constexpr int VR_PE_Next = 4285;
constexpr int VR_PE_PoleCheck = 4286;
constexpr int VR_PE_HoldStill = 4287;
constexpr int VR_PE_Grunt = 4288;
constexpr int VR_PE_PoleFrame = 4289;
constexpr int VR_PE_JitterFrame = 4290;
constexpr int VR_VS_To = 4291;
constexpr int VR_VS_Begin = 4292;
constexpr int VR_VS_Next = 4293;
constexpr int VR_VS_Frame = 4294;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_poleembed_test.qc:34
void VR_PE_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Finish, 2);
	// localcmd("-offhandattack\n");
	I(OFS_PARM0) = QSTR(59965, "-offhandattack\n");
	QCPP_BUILTIN(308336, 1, 39); // localcmd
	// cvar_set("vr_knockdown", ftos(vr_pe_saved_kd));
	F(OFS_PARM0) = G->vr_pe_saved_kd;
	QCPP_BUILTIN(308338, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(52552, "vr_knockdown");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(308341, 2, 49); // cvar_set
	// cvar_set("vr_hit_stagger", ftos(vr_pe_saved_stag));
	F(OFS_PARM0) = G->vr_pe_saved_stag;
	QCPP_BUILTIN(308343, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(52436, "vr_hit_stagger");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(308346, 2, 49); // cvar_set
	// cvar_set("vr_melee_push", ftos(vr_pe_saved_push));
	F(OFS_PARM0) = G->vr_pe_saved_push;
	QCPP_BUILTIN(308348, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(52651, "vr_melee_push");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(308351, 2, 49); // cvar_set
	// localcmd("tune_reset vr_embed_ragdoll_smooth_time\n");
	I(OFS_PARM0) = QSTR(59966, "tune_reset vr_embed_ragdoll_smooth_time\n");
	QCPP_BUILTIN(308353, 1, 39); // localcmd
	// cvar_set("vr_embed_probe", "");
	I(OFS_PARM0) = QSTR(59351, "vr_embed_probe");
	I(OFS_PARM1) = QSTR(53425, "");
	QCPP_BUILTIN(308356, 2, 49); // cvar_set
	// VR_Test_Verdict();
	QCPP_CALL(308357, 0, qct::VR_Test_Verdict);
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
}

// vr_poleembed_test.qc:46
void VR_PE_Begin (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Begin, 2);
	int ternary;
	// VR_Test_BeginFlags(xTest == 71 ? "poleembed" : "poleembedjit", VR_TEST_LOUD);
	if (xTest == 71.0f)
	{
		ternary = QSTR(59967, "poleembed");
	}
	else
	{
		ternary = QSTR(59968, "poleembedjit");
	}
	qc::VR_Test_BeginFlags(ternary, G->TRUE_);
	// vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
	G->vr_pe_saved_kd = qbi::cvar_hget(G->cvarh_vr_knockdown);
	// vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	G->vr_pe_saved_stag = qbi::cvar_hget(G->cvarh_vr_hit_stagger);
	// vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
	G->vr_pe_saved_push = qbi::cvar_hget(G->cvarh_vr_melee_push);
	// vr_pe_saved_smooth = cvar_hget(cvarh_vr_embed_ragdoll_smooth_time);
	G->vr_pe_saved_smooth = qbi::cvar_hget(G->cvarh_vr_embed_ragdoll_smooth_time);
	// cvar_set("vr_knockdown", "0");
	QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
	// cvar_set("vr_hit_stagger", "0");
	QBUILTIN(qb::cvar_set, QSTR(52436, "vr_hit_stagger"), QSTR(53525, "0"));
	// cvar_set("vr_melee_push", "0"); // (the blow's push would carry the body off the blade)
	QBUILTIN(qb::cvar_set, QSTR(52651, "vr_melee_push"), QSTR(53525, "0"));
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
	// vr_et_on = xTest;
	G->vr_et_on = xTest;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To(0.0f);
	// };
}

// vr_poleembed_test.qc:62
void VR_PE_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Next, 2);
	// localcmd("-offhandattack\n");
	I(OFS_PARM0) = QSTR(59965, "-offhandattack\n");
	QCPP_BUILTIN(308400, 1, 39); // localcmd
	// VRSetHandEmpty(self, cVR_OffHand);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->cVR_OffHand;
	QCPP_CALL(308403, 2, qct::VRSetHandEmpty);
	// VR_EH_NextCase();
	QCPP_CALL(308404, 0, qct::VR_EH_NextCase);
	// };
}

// vr_poleembed_test.qc:70
void VR_PE_PoleCheck (int xState)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_PoleCheck, 2);
	float d, r, n, f, t0;
	// float d = cvar_hget(cvarh_vr_embed_probe_pdist);
	d = qbi::cvar_hget(G->cvarh_vr_embed_probe_pdist);
	// float r = cvar_hget(cvarh_vr_embed_probe_pturn);
	r = qbi::cvar_hget(G->cvarh_vr_embed_probe_pturn);
	// float n = cvar_hget(cvarh_vr_embed_probe_pon);
	n = qbi::cvar_hget(G->cvarh_vr_embed_probe_pon);
	// float f = cvar_hget(cvarh_vr_embed_probe_pmet);
	f = qbi::cvar_hget(G->cvarh_vr_embed_probe_pmet);
	// VR_Test_Check(n >= VR_PE_FRAMES && d >= 0 && d <= VR_PE_DIST && r >= 0 && r <= VR_PE_TURN && f >= VR_PE_FINGERS,
	t0 = (n >= G->MOVETYPE_BOUNCE_) && (d >= 0.0f);
	t0 = t0 && (d <= G->TRUE_);
	t0 = t0 && (r >= 0.0f);
	t0 = t0 && (r <= G->AID_LAVA_NAILS_);
	t0 = t0 && (f >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// vr_pe_name, xState, d, r, f, n));
	QBUILTIN(qb::sprintf, QSTR(59969, "%s, %s: the other hand round the drawn shaft (%.2f cm off it..."), G->vr_pe_name, xState, d, r, f, n);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// if(cvar_hget(cvarh_vr_embed_probe_shots))
	t0 = qbi::cvar_hget(G->cvarh_vr_embed_probe_shots) != 0.0f;
	if (QI(t0))
	{
		// localcmd("screenshot\n"); // (flatgrip3: vr_embed_probe_shots 1 for a picture of each state, the probe's last frame)
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
	}
	// };
}

// vr_poleembed_test.qc:86
void VR_PE_HoldStill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_HoldStill, 2);
	float t1 = F(85358); // (read before written on a path: the VM's slot)
	float t0;
	// if(vr_et_m != world && (vr_et_m.flags & FL_MONSTER) && vr_et_m.health > 0 && vr_et_m.takedamage)
	t0 = G->vr_et_m != G->world;
	if (QI(t0))
	{
		t1 = (float)((int)E(G->vr_et_m)->flags & (int)G->FL_MONSTER_);
	}
	t0 = (t0 && t1) && E(G->vr_et_m)->health > 0.0f;
	if (t0 && E(G->vr_et_m)->takedamage)
	{
		// vr_et_m.nextthink = time + 0.5;
		Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		Ent (G->vr_et_m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// };
}

// vr_poleembed_test.qc:97
void VR_PE_Grunt (float xAhead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Grunt, 4);
	int p;
	// entity p = self;
	p = G->self.ofs ();
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// vr_et_m = VR_ET_Grunt(xAhead);
	G->vr_et_m = Ent (qc::VR_ET_Grunt(xAhead));
	// setorigin(vr_et_m, p.origin + v_forward * xAhead - '0 0 1');
	QBUILTIN(qb::setorigin, G->vr_et_m, (E(p)->origin + (G->v_forward * xAhead)) - glm::vec3(0.0f, 0.0f, 1.0f));
	// };
}

// vr_poleembed_test.qc:105
void VR_PE_PoleFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_PoleFrame, 4);
	float t, h, ternary_77504, ternary_77505, t0, t8, t9;
	int p, w, ternary;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(vr_et_case > 1)
	if (G->vr_et_case > 1.0f)
	{
		// VR_PE_Finish();
		qc::VR_PE_Finish();
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %s state %g", vr_pe_name, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59886, "timed out: case %s state %g"), G->vr_pe_name, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_PE_Next();
		qc::VR_PE_Next();
		// return;
		return;
	}
	// VR_PE_HoldStill();
	qc::VR_PE_HoldStill();
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// vr_pe_name = vr_et_case == 0 ? "spear" : "Crystal Lance";
		if (G->vr_et_case == 0.0f)
		{
			ternary = QSTR(59881, "spear");
		}
		else
		{
			ternary = QSTR(59970, "Crystal Lance");
		}
		G->vr_pe_name = game::Str (ternary);
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_EH_Give(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_SPEAR));
			F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
			qc::VR_EH_Give(13.0f, F(OFS_RETURN));
			// else
			// VRSetHandEmpty(p, h);
		}
		else
		{
			qc::VRSetHandEmpty(p, h);
			// localcmd("vr_ad_test 207\n"); // (the Lance in the main hand, as Dwell's own draw sets it up)
			QBUILTIN(qb::localcmd, QSTR(59971, "vr_ad_test 207\n"));
			// vr_et_m = world;
		}
		G->vr_et_m = G->world;
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.8)
	if ((G->vr_et_s == 1.0f) && (t > 0.800000012f))
	{
		// VR_Test_Check(VR_PoleHeld(h), sprintf("%s held in the main hand (a pole weapon; holds %g)", vr_pe_name, VRGetEntWeapon(p, h)));
		t0 = qc::VR_PoleHeld(h);
		QBUILTIN(qb::sprintf, QSTR(59972, "%s held in the main hand (a pole weapon; holds %g)"), G->vr_pe_name, (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 2.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("held upright");
		qc::VR_PE_PoleCheck(QSTR(59974, "held upright"));
		// localcmd("impulse 43\n"); // (no other ammo: its grip flips)
		QBUILTIN(qb::localcmd, QSTR(59865, "impulse 43\n"));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && t > 0.4)
	if ((G->vr_et_s == 3.0f) && (t > 0.400000006f))
	{
		// VR_Test_Check(VRGetEntWeaponFlags(p, h) & QVR_WPNFLAG_REVGRIP, sprintf("%s: impulse 43 flips its grip", vr_pe_name));
		t8 = (float)((int)((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		QBUILTIN(qb::sprintf, QSTR(59975, "%s: impulse 43 flips its grip"), G->vr_pe_name);
		qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 4.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("the flipped grip");
		qc::VR_PE_PoleCheck(QSTR(59976, "the flipped grip"));
		// localcmd("impulse 43\n");
		QBUILTIN(qb::localcmd, QSTR(59865, "impulse 43\n"));
		// VR_ET_To(5);
		qc::VR_ET_To(5.0f);
		// };
		return;
	}
	// else if(vr_et_s == 5 && t > 0.4)
	if ((G->vr_et_s == 5.0f) && (t > 0.400000006f))
	{
		// localcmd("+offhandattack\n"); // (the right mouse button held: the parry guard)
		QBUILTIN(qb::localcmd, QSTR(59977, "+offhandattack\n"));
		// VR_ET_To(6);
		qc::VR_ET_To(6.0f);
		// };
		return;
	}
	// else if(vr_et_s == 6 && t > 0.5)
	if ((G->vr_et_s == 6.0f) && (t > 0.5f))
	{
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_ET_To(7);
		qc::VR_ET_To(7.0f);
		// };
		return;
	}
	// else if(vr_et_s == 7 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 7.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("the parry guard");
		qc::VR_PE_PoleCheck(QSTR(59978, "the parry guard"));
		// localcmd("-offhandattack\n");
		QBUILTIN(qb::localcmd, QSTR(59965, "-offhandattack\n"));
		// VR_PE_Grunt(vr_et_case == 0 ? VR_PE_SPEAR_AHEAD : 42);
		if (G->vr_et_case == 0.0f)
		{
			ternary_77504 = G->FL_MONSTER_;
		}
		else
		{
			ternary_77504 = 42.0f;
		}
		qc::VR_PE_Grunt(ternary_77504);
		// VR_ET_To(8);
		qc::VR_ET_To(8.0f);
		// };
		return;
	}
	// else if(vr_et_s == 8 && t > 0.6)
	t9 = t > 0.600000024f;
	if ((G->vr_et_s == 8.0f) && t9)
	{
		// localcmd("vr_flat_punch v\n");
		QBUILTIN(qb::localcmd, QSTR(59889, "vr_flat_punch v\n"));
		// VR_ET_To(9);
		qc::VR_ET_To(9.0f);
		// };
		return;
	}
	// else if(vr_et_s == 9 && (w != world || t > 0.9))
	t8 = G->vr_et_s == 9.0f;
	if (QI(t8))
	{
		t9 = (w != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t8 && t9)
	{
		// VR_Test_Check(w != world, sprintf("%s: V's thrust sticks it in the grunt", vr_pe_name));
		t8 = w != G->world.ofs ();
		QBUILTIN(qb::sprintf, QSTR(59979, "%s: V's thrust sticks it in the grunt"), G->vr_pe_name);
		qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_PE_Next();
			qc::VR_PE_Next();
			// return;
			return;
		}
		// VR_ET_To(10);
		qc::VR_ET_To(10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && t > 0.3)
	t9 = t > 0.300000012f;
	if ((G->vr_et_s == 10.0f) && t9)
	{
		// VR_Test_Check(w != world && w.vr_hold_hands == 3, sprintf("%s: stuck, both hands on it (hands %g)", vr_pe_name, w != world ? w.vr_hold_hands : 0));
		t8 = w != G->world.ofs () && E(w)->vr_hold_hands == 3.0f;
		if (w != G->world.ofs ())
		{
			ternary_77505 = E(w)->vr_hold_hands;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(59980, "%s: stuck, both hands on it (hands %g)"), G->vr_pe_name, ternary_77505);
		qc::VR_Test_Check(t8, QI(F(OFS_RETURN)));
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_ET_To(11);
		qc::VR_ET_To(11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 11.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("stuck in a body");
		qc::VR_PE_PoleCheck(QSTR(59981, "stuck in a body"));
		// VR_PE_Next();
		qc::VR_PE_Next();
	}
	// };
}

// vr_poleembed_test.qc:210
void VR_PE_JitterFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_JitterFrame, 3);
	float t, raw, drawn, lag, n, hoff, most, ternary_77510, t0, t1;
	int p, w, ternary, ternary_77503;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(vr_et_case > 1)
	if (G->vr_et_case > 1.0f)
	{
		// VR_PE_Finish();
		qc::VR_PE_Finish();
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %s state %g", vr_pe_name, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59886, "timed out: case %s state %g"), G->vr_pe_name, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_PE_Next();
		qc::VR_PE_Next();
		// return;
		return;
	}
	// if(vr_et_s < 3)
	if (G->vr_et_s < 3.0f)
	{
		// VR_PE_HoldStill();
		qc::VR_PE_HoldStill();
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// vr_pe_name = vr_et_case == 0 ? "smoothed" : "smoothing off";
		if (G->vr_et_case == 0.0f)
		{
			ternary = QSTR(59982, "smoothed");
		}
		else
		{
			ternary = QSTR(59983, "smoothing off");
		}
		G->vr_pe_name = game::Str (ternary);
		// localcmd(vr_et_case == 0 ? "tune_reset vr_embed_ragdoll_smooth_time\n" : "tune vr_embed_ragdoll_smooth_time 0\n");
		if (G->vr_et_case == 0.0f)
		{
			ternary_77503 = QSTR(59966, "tune_reset vr_embed_ragdoll_smooth_time\n");
		}
		else
		{
			ternary_77503 = QSTR(59984, "tune vr_embed_ragdoll_smooth_time 0\n");
		}
		QBUILTIN(qb::localcmd, ternary_77503);
		// cvar_set("vr_embed_probe", "on"); // (the hand's place on the sword held, kept before it goes in: embedGripProbe)
		QBUILTIN(qb::cvar_set, QSTR(59351, "vr_embed_probe"), QSTR(58909, "on"));
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give(13.0f, 0.0f);
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt(42.0f);
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.4 && vr_et_m.takedamage)
	t0 = (G->vr_et_s == 1.0f) && (t > 0.400000006f);
	t1 = E(G->vr_et_m)->takedamage;
	if (t0 && t1)
	{
		// localcmd("vr_flat_punch v\n");
		QBUILTIN(qb::localcmd, QSTR(59889, "vr_flat_punch v\n"));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && (w != world || t > 0.9))
	t0 = G->vr_et_s == 2.0f;
	if (QI(t0))
	{
		t1 = (w != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(w != world, sprintf("%s: V's thrust sticks the sword in the grunt", vr_pe_name));
		t0 = w != G->world.ofs ();
		QBUILTIN(qb::sprintf, QSTR(59985, "%s: V's thrust sticks the sword in the grunt"), G->vr_pe_name);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_PE_Next();
			qc::VR_PE_Next();
			// return;
			return;
		}
		// vr_et_m.health = 1;
		Ent (G->vr_et_m).set (&qfields::health, 1.0f);
		// T_Damage(vr_et_m, p, p, 2); // (a ragdoll with the sword in, the hand on it)
		qc::T_Damage(G->vr_et_m.ofs (), p, p, 2.0f);
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && (t > VR_PE_FALL || w == world))
	t0 = G->vr_et_s == 3.0f;
	if (QI(t0))
	{
		t1 = (t > G->TRUE_) || (w == G->world.ofs ());
	}
	if (t0 && t1)
	{
		// float raw = cvar_hget(cvarh_vr_embed_probe_jraw);
		raw = qbi::cvar_hget(G->cvarh_vr_embed_probe_jraw);
		// float drawn = cvar_hget(cvarh_vr_embed_probe_jdrawn);
		drawn = qbi::cvar_hget(G->cvarh_vr_embed_probe_jdrawn);
		// float lag = cvar_hget(cvarh_vr_embed_probe_jlag);
		lag = qbi::cvar_hget(G->cvarh_vr_embed_probe_jlag);
		// float n = cvar_hget(cvarh_vr_embed_probe_jon);
		n = qbi::cvar_hget(G->cvarh_vr_embed_probe_jon);
		// float hoff = cvar_hget(cvarh_vr_embed_probe_hoff);
		hoff = qbi::cvar_hget(G->cvarh_vr_embed_probe_hoff);
		// float most = cvar_hget(cvarh_vr_embed_ragdoll_smooth_max_pos);
		most = qbi::cvar_hget(G->cvarh_vr_embed_ragdoll_smooth_max_pos);
		// vr_test_tag, n, raw, drawn, lag, hoff));
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(59986, "%s: %g frames, jitter in the body %.3f, drawn %.3f, the most..."), G->vr_test_tag, n, raw, drawn, lag, hoff)));
		// VR_Test_Check(n >= 20, sprintf("%s: the held blade measured in the ragdoll (%g frames, held %g)", vr_pe_name, n, w != world));
		t0 = n >= 20.0f;
		QBUILTIN(qb::sprintf, QSTR(59987, "%s: the held blade measured in the ragdoll (%g frames, held ..."), G->vr_pe_name, n, float(w != G->world.ofs ()));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(raw > 0, sprintf("%s: the ragdoll moves it (jitter %.3f in the body)", vr_pe_name, raw));
		t0 = raw > 0.0f;
		QBUILTIN(qb::sprintf, QSTR(59988, "%s: the ragdoll moves it (jitter %.3f in the body)"), G->vr_pe_name, raw);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_Test_Check(vr_pe_saved_smooth > 0, sprintf("vr_embed_ragdoll_smooth_time on by default (%g)", vr_pe_saved_smooth));
			t0 = G->vr_pe_saved_smooth > 0.0f;
			QBUILTIN(qb::sprintf, QSTR(59989, "vr_embed_ragdoll_smooth_time on by default (%g)"), G->vr_pe_saved_smooth);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(drawn <= raw * VR_PE_CALM, sprintf("%s: drawn with less jitter than in the body (%.3f of %.3f: %.0f%%, at most %.0f%%)", vr_pe_name,
			t0 = drawn <= (raw * G->VR_SKEWER_HILT_);
			// drawn, raw, raw > 0 ? drawn / raw * 100 : 0, VR_PE_CALM * 100));
			t1 = raw > 0.0f;
			if (QI(t1))
			{
				t1 = drawn / raw;
				ternary_77510 = t1 * 100.0f;
			}
			else
			{
				ternary_77510 = 0.0f;
			}
			QBUILTIN(qb::sprintf, QSTR(59990, "%s: drawn with less jitter than in the body (%.3f of %.3f: %..."), G->vr_pe_name, drawn, raw, ternary_77510, 85.0f);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(lag >= 0 && lag <= most + 0.1, sprintf("%s: the drawn blade trails its wound by %.2f cm at most (vr_embed_ragdoll_smooth_max_pos %g)", vr_pe_name,
			t0 = lag >= 0.0f && lag <= (most + 0.100000001f);
			QBUILTIN(qb::sprintf, QSTR(59991, "%s: the drawn blade trails its wound by %.2f cm at most (vr_..."), G->vr_pe_name, lag, most);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(fabs(drawn - raw) <= raw * 0.02 + 0.001, sprintf("%s: drawn as in the body (jitter %.3f of %.3f)", vr_pe_name, drawn, raw));
		}
		else
		{
			t0 = qbi::fabs(drawn - raw) <= ((raw * 0.0199999996f) + 0.00100000005f);
			QBUILTIN(qb::sprintf, QSTR(59992, "%s: drawn as in the body (jitter %.3f of %.3f)"), G->vr_pe_name, drawn, raw);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(lag >= 0 && lag < 0.05, sprintf("%s: no lag (%.2f cm)", vr_pe_name, lag));
			t0 = (lag >= 0.0f) && (lag < 0.0500000007f);
			QBUILTIN(qb::sprintf, QSTR(59993, "%s: no lag (%.2f cm)"), G->vr_pe_name, lag);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(hoff >= 0 && hoff <= VR_PE_HANDLE, sprintf("%s: the hand on the handle as the blade is drawn (%.2f cm off it)", vr_pe_name, hoff));
		}
		t0 = (hoff >= 0.0f) && (hoff <= G->cVR_Forcegrab_AfterFoe);
		QBUILTIN(qb::sprintf, QSTR(59994, "%s: the hand on the handle as the blade is drawn (%.2f cm of..."), G->vr_pe_name, hoff);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_PE_Next();
		qc::VR_PE_Next();
	}
	// };
}

// vr_poleembed_test.qc:313
void VR_VS_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_To, 3);
	// vr_vs_s = xS;
	G->vr_vs_s = xS;
	// vr_vs_t0 = time;
	G->vr_vs_t0 = G->time;
	// };
}

// vr_poleembed_test.qc:319
void VR_VS_Begin (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Begin, 3);
	float ternary, ternary_77501;
	// VR_Test_BeginFlags("vrspear", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(59995, "vrspear"), G->TRUE_);
	// vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
	G->vr_pe_saved_kd = qbi::cvar_hget(G->cvarh_vr_knockdown);
	// vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	G->vr_pe_saved_stag = qbi::cvar_hget(G->cvarh_vr_hit_stagger);
	// vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
	G->vr_pe_saved_push = qbi::cvar_hget(G->cvarh_vr_melee_push);
	// cvar_set("vr_knockdown", "0");
	QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
	// cvar_set("vr_hit_stagger", "0");
	QBUILTIN(qb::cvar_set, QSTR(52436, "vr_hit_stagger"), QSTR(53525, "0"));
	// cvar_set("vr_melee_push", "0");
	QBUILTIN(qb::cvar_set, QSTR(52651, "vr_melee_push"), QSTR(53525, "0"));
	// localcmd("vr_mock_hand_to_absolute 1\n");
	QBUILTIN(qb::localcmd, QSTR(59510, "vr_mock_hand_to_absolute 1\n"));
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
	// vr_et_on = 75;
	G->vr_et_on = 75.0f;
	// vr_et_case = xAsk == 76 ? 2 : 0; // (76: the fixed spear alone, a run of its own: a third case's off hand in one run never took the pole)
	if (xAsk == 76.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_et_case = ternary;
	// vr_vs_last = xAsk == 76 ? 2 : 1;
	if (xAsk == 76.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		ternary_77501 = 1.0f;
	}
	G->vr_vs_last = ternary_77501;
	// VR_VS_To(0);
	qc::VR_VS_To(0.0f);
	// VR_ET_To(0);
	qc::VR_ET_To(0.0f);
	// };
}

// vr_poleembed_test.qc:337
void VR_VS_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Next, 2);
	// localcmd("-grableft\nvr_mock_button off grip 0\nvr_mock_hand_glide 0\n");
	I(OFS_PARM0) = QSTR(59996, "-grableft\nvr_mock_button off grip 0\nvr_mock_hand_glide 0\n");
	QCPP_BUILTIN(308983, 1, 39); // localcmd
	// VRSetHandEmpty(self, cVR_OffHand);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->cVR_OffHand;
	QCPP_CALL(308986, 2, qct::VRSetHandEmpty);
	// VR_VS_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(308988, 1, qct::VR_VS_To);
	// VR_EH_NextCase();
	QCPP_CALL(308989, 0, qct::VR_EH_NextCase);
	// };
}

// vr_poleembed_test.qc:345
void VR_VS_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Frame, 5);
	float t4 = F(85369); // (read before written on a path: the VM's slot)
	float t, u, off, fixed, ternary_77507, ternary_77509, ternary_77510, ternary_77511, ternary_77512, slid, ternary_77514, at, ternary_77516, t0, t1, t3;
	int p, w, ternary, ternary_77506, ternary_77508;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float u = time - vr_vs_t0;
	u = G->time - G->vr_vs_t0;
	// float off = cVR_OffHand;
	off = 0.0f;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// float fixed = vr_et_case != 1; // (the sliding case second: the third case's off hand never took the pole, whichever it was)
	fixed = G->vr_et_case != 1.0f;
	// if(vr_et_case > vr_vs_last)
	if (G->vr_et_case > G->vr_vs_last)
	{
		// localcmd("vr_pole_grip_fixed 1\nvr_mock_hand_to_absolute 0\n");
		QBUILTIN(qb::localcmd, QSTR(59997, "vr_pole_grip_fixed 1\nvr_mock_hand_to_absolute 0\n"));
		// VR_PE_Finish();
		qc::VR_PE_Finish();
		// return;
		return;
	}
	// if((vr_vs_s == 0 && t > VR_ET_GIVEUP) || (vr_vs_s > 0 && u > VR_ET_GIVEUP))
	t1 = t > G->MOVETYPE_BOUNCE_;
	t0 = (G->vr_vs_s == 0.0f) && t1;
	if (!QI(t0))
	{
		t1 = (G->vr_vs_s > 0.0f) && (u > G->MOVETYPE_BOUNCE_);
	}
	if (t0 || t1)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g/%g", vr_et_case, vr_et_s, vr_vs_s));
		QBUILTIN(qb::sprintf, QSTR(59998, "timed out: case %g state %g/%g"), G->vr_et_case, G->vr_et_s, G->vr_vs_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_VS_Next();
		qc::VR_VS_Next();
		// return;
		return;
	}
	// VR_PE_HoldStill();
	qc::VR_PE_HoldStill();
	// if(vr_vs_s == 0)
	if (G->vr_vs_s == 0.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_pe_name = vr_et_case == 0 ? "Crystal Lance" : (fixed ? "spear" : "spear, sliding");
			if (G->vr_et_case == 0.0f)
			{
				ternary = QSTR(59970, "Crystal Lance");
			}
			else
			{
				if (fixed != 0.0f)
				{
					ternary_77506 = QSTR(59881, "spear");
				}
				else
				{
					ternary_77506 = QSTR(59999, "spear, sliding");
				}
				ternary = ternary_77506;
			}
			G->vr_pe_name = game::Str (ternary);
			// localcmd(sprintf("vr_pole_grip_fixed %g\nvr_embed_probe reset\n", fixed));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60000, "vr_pole_grip_fixed %g\nvr_embed_probe reset\n"), fixed));
			// VRSetHandEmpty(p, off);
			qc::VRSetHandEmpty(p, off);
			// vr_eh_flags = vr_et_case == 0 ? 0 : VR_ADMelee_Flags(VR_SWORDKIND_SPEAR);
			if (G->vr_et_case == 0.0f)
			{
				ternary_77507 = 0.0f;
			}
			else
			{
				ternary_77507 = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
			}
			G->vr_eh_flags = ternary_77507;
			// vr_eh_givecmd = vr_et_case == 0 ? "vr_ad_test 207\n" : "";
			if (G->vr_et_case == 0.0f)
			{
				ternary_77508 = QSTR(59971, "vr_ad_test 207\n");
			}
			else
			{
				ternary_77508 = QSTR(53425, "");
			}
			G->vr_eh_givecmd = game::Str (ternary_77508);
			// vr_vs_spot = vr_et_case == 0 ? 0.6 : 0.55;
			if (G->vr_et_case == 0.0f)
			{
				ternary_77509 = 0.600000024f;
			}
			else
			{
				ternary_77509 = 0.550000012f;
			}
			G->vr_vs_spot = ternary_77509;
			// vr_vs_cm = vr_et_case == 0 ? 1 : 2; // (the hand's point that far over the shaft: its fist touches it, as grabbing anywhere needs)
			if (G->vr_et_case == 0.0f)
			{
				ternary_77510 = 1.0f;
			}
			else
			{
				ternary_77510 = 2.0f;
			}
			G->vr_vs_cm = ternary_77510;
		}
		// if(vr_et_s == 3)
		if (G->vr_et_s == 3.0f)
		{
			// VR_VS_To(1); // (aimed, the hand back at the stab's start: the off hand's turn)
			qc::VR_VS_To(1.0f);
			// return;
			return;
		}
		// VR_EH_Blow(vr_et_case == 0 ? WID_LIGHTNING : WID_SWORD, 6, 0, FALSE, t);
		if (G->vr_et_case == 0.0f)
		{
			ternary_77511 = 11.0f;
		}
		else
		{
			ternary_77511 = 13.0f;
		}
		qc::VR_EH_Blow(ternary_77511, 6.0f, 0.0f, G->cVR_OffHand, t);
		// return;
		return;
	}
	// if(vr_vs_s == 1 && u > 0.3)
	t1 = u > 0.300000012f;
	if ((G->vr_vs_s == 1.0f) && t1)
	{
		// if(!VR_PoleHeld(cVR_MainHand) || vr_vs_cm == (vr_et_case == 0 ? 1 : 2))
		t0 = !qc::VR_PoleHeld(G->TRUE_);
		if (!QI(t0))
		{
			if (G->vr_et_case == 0.0f)
			{
				ternary_77512 = 1.0f;
			}
			else
			{
				ternary_77512 = 2.0f;
			}
			t1 = G->vr_vs_cm == ternary_77512;
		}
		if (t0 || t1)
		{
			// VR_Test_Check(VR_PoleHeld(cVR_MainHand), sprintf("%s held in the main hand (a pole weapon; holds %g)", vr_pe_name, VRGetEntWeapon(p, cVR_MainHand)));
			t0 = qc::VR_PoleHeld(G->TRUE_);
			t1 = E(p)->weapon;
			QBUILTIN(qb::sprintf, QSTR(59972, "%s held in the main hand (a pole weapon; holds %g)"), G->vr_pe_name, t1 + (E(p)->weapon2 * 0.0f));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		}
		// localcmd(sprintf("vr_mock_hand_to off held %g %g\n", vr_vs_spot, vr_vs_cm));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60001, "vr_mock_hand_to off held %g %g\n"), G->vr_vs_spot, G->vr_vs_cm));
		// VR_VS_To(2);
		qc::VR_VS_To(2.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 2 && u > 0.1)
	if ((G->vr_vs_s == 2.0f) && (u > 0.100000001f))
	{
		// localcmd(sprintf("vr_mock_hand_to off held %g %g\n", vr_vs_spot, vr_vs_cm)); // (again: from where it got to)
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60001, "vr_mock_hand_to off held %g %g\n"), G->vr_vs_spot, G->vr_vs_cm));
		// VR_VS_To(3);
		qc::VR_VS_To(3.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 3 && u > 0.1)
	t3 = u > 0.100000001f;
	if ((G->vr_vs_s == 3.0f) && t3)
	{
		// localcmd("+grableft\nvr_mock_button off grip 1\n");
		QBUILTIN(qb::localcmd, QSTR(60002, "+grableft\nvr_mock_button off grip 1\n"));
		// if(vr_et_case > 0)
		if (G->vr_et_case > 0.0f)
		{
			// localcmd("vr_mock_fingers main 0 1\n"); // (the main hand's grip closed: it holds, it doesn't slide)
			QBUILTIN(qb::localcmd, QSTR(60003, "vr_mock_fingers main 0 1\n"));
		}
		// VR_VS_To(4);
		qc::VR_VS_To(4.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 4 && weaponanygrip(p, off) == 0 && u > 0.6 && vr_vs_cm > -2)
	t0 = G->vr_vs_s == 4.0f && QBUILTINF(qb::weaponanygrip, p, off) == 0.0f;
	t0 = t0 && (u > 0.600000024f);
	t3 = G->vr_vs_cm > -2.0f;
	if (t0 && t3)
	{
		// vr_vs_cm = vr_vs_cm - 1;
		G->vr_vs_cm = G->vr_vs_cm - 1.0f;
		// localcmd("-grableft\nvr_mock_button off grip 0\n");
		QBUILTIN(qb::localcmd, QSTR(60004, "-grableft\nvr_mock_button off grip 0\n"));
		// VR_VS_To(1);
		qc::VR_VS_To(1.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 4 && ((weaponanygrip(p, off) != 0 && u > 0.3) || u > 1.5))
	t0 = G->vr_vs_s == 4.0f;
	if (QI(t0))
	{
		t3 = QBUILTINF(qb::weaponanygrip, p, off) != 0.0f;
		t3 = t3 && (u > 0.300000012f);
		t4 = u > 1.5f;
		t3 = t3 || t4;
	}
	if (t0 && t3)
	{
		// VR_Test_Check(weaponanygrip(p, off) != 0, sprintf("%s: the off hand %g of the way up, %g cm over the shaft, takes the pole", vr_pe_name, vr_vs_spot, vr_vs_cm));
		t0 = QBUILTINF(qb::weaponanygrip, p, off) != 0.0f;
		QBUILTIN(qb::sprintf, QSTR(60005, "%s: the off hand %g of the way up, %g cm over the shaft, tak..."), G->vr_pe_name, G->vr_vs_spot, G->vr_vs_cm);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(weaponanygrip(p, off) == 0)
		t0 = QBUILTINF(qb::weaponanygrip, p, off) == 0.0f;
		if (QI(t0))
		{
			// VR_VS_Next();
			qc::VR_VS_Next();
			// return;
			return;
		}
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_VS_To(5);
		qc::VR_VS_To(5.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 5 && u > VR_PE_MEASURE)
	if ((G->vr_vs_s == 5.0f) && (u > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck(sprintf("held (the hand put %g cm over the shaft)", vr_vs_cm));
		qc::VR_PE_PoleCheck(QI(QBUILTINF(qb::sprintf, QSTR(60006, "held (the hand put %g cm over the shaft)"), G->vr_vs_cm)));
		// localcmd(sprintf("vr_embed_probe reset\nvr_mock_hand_to off held %g %g\n", vr_vs_spot + VR_VS_SLIDE, vr_vs_cm));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60007, "vr_embed_probe reset\nvr_mock_hand_to off held %g %g\n"), G->vr_vs_spot + G->VR_PARRY_ROCK_, G->vr_vs_cm));
		// VR_VS_To(6);
		qc::VR_VS_To(6.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 6 && u > 0.4)
	t3 = u > 0.400000006f;
	if ((G->vr_vs_s == 6.0f) && t3)
	{
		// float slid = cvar_hget(cvarh_vr_embed_probe_pslide);
		slid = qbi::cvar_hget(G->cvarh_vr_embed_probe_pslide);
		// if(fixed)
		if (fixed != 0.0f)
		{
			// VR_Test_Check(slid >= 0 && slid <= VR_VS_STILL && weaponanygrip(p, off) != 0,
			t3 = slid <= G->TRUE_;
			t0 = ((slid >= 0.0f) && t3) && QBUILTINF(qb::weaponanygrip, p, off) != 0.0f;
			// sprintf("%s: the hand moved along the pole, the drawn hand stays where it took hold (%.2f cm along it; holds %g)", vr_pe_name, slid, weaponanygrip(p, off)));
			QBUILTIN(qb::weaponanygrip, p, off);
			QBUILTIN(qb::sprintf, QSTR(60008, "%s: the hand moved along the pole, the drawn hand stays wher..."), G->vr_pe_name, slid, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(slid >= VR_VS_SLID && weaponanygrip(p, off) != 0,
		}
		else
		{
			t0 = slid >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && QBUILTINF(qb::weaponanygrip, p, off) != 0.0f;
			// sprintf("vr_pole_grip_fixed 0: the drawn hand slides along the pole with it (%.2f cm; holds %g)", slid, weaponanygrip(p, off)));
			QBUILTIN(qb::weaponanygrip, p, off);
			QBUILTIN(qb::sprintf, QSTR(60009, "vr_pole_grip_fixed 0: the drawn hand slides along the pole w..."), slid, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// localcmd(sprintf("vr_mock_hand_to off held %g %g\n", vr_vs_spot, vr_vs_cm)); // (back where it took hold)
		}
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60001, "vr_mock_hand_to off held %g %g\n"), G->vr_vs_spot, G->vr_vs_cm));
		// VR_VS_To(7);
		qc::VR_VS_To(7.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 7 && u > 0.4)
	if ((G->vr_vs_s == 7.0f) && (u > 0.400000006f))
	{
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_VS_To(8);
		qc::VR_VS_To(8.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 8 && u > 0.2)
	t3 = u > 0.200000003f;
	if ((G->vr_vs_s == 8.0f) && t3)
	{
		// vr_vs_along = cvar_hget(cvarh_vr_embed_probe_palong);
		G->vr_vs_along = qbi::cvar_hget(G->cvarh_vr_embed_probe_palong);
		// VR_EH_Blow(vr_et_case == 0 ? WID_LIGHTNING : WID_SWORD, 6, 0, FALSE, t); // (its state 3: the main hand's stab glide)
		if (G->vr_et_case == 0.0f)
		{
			ternary_77514 = 11.0f;
		}
		else
		{
			ternary_77514 = 13.0f;
		}
		qc::VR_EH_Blow(ternary_77514, 6.0f, 0.0f, G->cVR_OffHand, t);
		// localcmd(sprintf("vr_mock_hand_to off by %v\n", vr_eh_end - vr_eh_start)); // (the off hand with it, as glided)
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60010, "vr_mock_hand_to off by %v\n"), G->vr_eh_end - G->vr_eh_start));
		// VR_VS_To(9);
		qc::VR_VS_To(9.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 9 && (w != world || u > vr_eh_for + 0.4))
	t0 = G->vr_vs_s == 9.0f;
	if (QI(t0))
	{
		t3 = w != G->world.ofs () || u > (G->vr_eh_for + 0.400000006f);
	}
	if (t0 && t3)
	{
		// VR_Test_Check(w != world, sprintf("%s: the stab with both hands sticks it in the grunt", vr_pe_name));
		t0 = w != G->world.ofs ();
		QBUILTIN(qb::sprintf, QSTR(60011, "%s: the stab with both hands sticks it in the grunt"), G->vr_pe_name);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_VS_Next();
			qc::VR_VS_Next();
			// return;
			return;
		}
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_VS_To(10);
		qc::VR_VS_To(10.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 10 && u > 0.1)
	if ((G->vr_vs_s == 10.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(w.vr_hold_hands == 3, sprintf("%s: stuck, both hands on it (hands %g)", vr_pe_name, w.vr_hold_hands));
		t0 = E(w)->vr_hold_hands == 3.0f;
		QBUILTIN(qb::sprintf, QSTR(59980, "%s: stuck, both hands on it (hands %g)"), G->vr_pe_name, E(w)->vr_hold_hands);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("vr_embed_probe reset\n");
		QBUILTIN(qb::localcmd, QSTR(59973, "vr_embed_probe reset\n"));
		// VR_VS_To(11);
		qc::VR_VS_To(11.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 11 && u > VR_PE_MEASURE)
	t3 = u > G->cVR_Forcegrab_AfterFoe;
	if ((G->vr_vs_s == 11.0f) && t3)
	{
		// float at = cvar_hget(cvarh_vr_embed_probe_palong);
		at = qbi::cvar_hget(G->cvarh_vr_embed_probe_palong);
		// VR_Test_Check(w != world && w.vr_hold_hands == 3, sprintf("%s: the off hand still on it %.1f s on (hands %g)", vr_pe_name, VR_PE_MEASURE + 0.1, w != world ? w.v
		t0 = w != G->world.ofs () && E(w)->vr_hold_hands == 3.0f;
		t3 = w != G->world.ofs ();
		if (QI(t3))
		{
			ternary_77516 = E(w)->vr_hold_hands;
		}
		else
		{
			ternary_77516 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(60012, "%s: the off hand still on it %.1f s on (hands %g)"), G->vr_pe_name, 0.600000024f, ternary_77516);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_PE_PoleCheck("stuck in the grunt");
		qc::VR_PE_PoleCheck(QSTR(59876, "stuck in the grunt"));
		// VR_Test_Check(fabs(at - vr_vs_along) <= VR_VS_KEEP && cvar_hget(cvarh_vr_embed_probe_pslide) <= VR_VS_STILL,
		t0 = qbi::fabs(at - G->vr_vs_along) <= G->VR_ATT_DAGGER_ && qbi::cvar_hget(G->cvarh_vr_embed_probe_pslide) <= G->TRUE_;
		// cvar_hget(cvarh_vr_embed_probe_pslide)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_probe_pslide);
		QBUILTIN(qb::sprintf, QSTR(60013, "%s: the off hand stays where it held the shaft (%.2f cm alon..."), G->vr_pe_name, at, G->vr_vs_along, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_VS_Next();
		qc::VR_VS_Next();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PE_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_Finish ();
	QCPP_DONEG();
}
void VR_PE_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_Begin (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PE_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_Next ();
	QCPP_DONEG();
}
void VR_PE_PoleCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_PoleCheck (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PE_HoldStill ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_HoldStill ();
	QCPP_DONEG();
}
void VR_PE_Grunt ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_Grunt (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PE_PoleFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_PoleFrame ();
	QCPP_DONEG();
}
void VR_PE_JitterFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PE_JitterFrame ();
	QCPP_DONEG();
}
void VR_VS_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_VS_To (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_VS_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_VS_Begin (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_VS_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_VS_Next ();
	QCPP_DONEG();
}
void VR_VS_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_VS_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
