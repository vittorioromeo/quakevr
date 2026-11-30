// vr_flatthrust_test.cpp -- the game code of QuakeC's vr_flatthrust_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_flatthrust_test.h"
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
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int dprint = 22;
constexpr int atan2 = 64;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FT_DropCase = 4267;
constexpr int VR_FT_Next = 4268;
constexpr int VR_FT_Case = 4269;
constexpr int VR_FT_Shots = 4270;
constexpr int VR_FT_Last = 4271;
constexpr int VR_FT_Begin = 4272;
constexpr int VR_FT_Frame = 4273;
constexpr int VR_FM5_Begin = 4274;
constexpr int VR_FM5_Case = 4275;
constexpr int VR_FM5_Frame = 4276;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_flatthrust_test.qc:26
float VR_FT_DropCase ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_DropCase, 4);
	// float() VR_FT_DropCase = { return vr_et_on == 59 && vr_et_case == 1; };
	return (G->vr_et_on == 59.0f) && (G->vr_et_case == 1.0f);
}

// vr_flatthrust_test.qc:30
void VR_FT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Next, 4);
	// if(vr_et_on == 59 && vr_et_case == 0)
	if ((G->vr_et_on == 59.0f) && (G->vr_et_case == 0.0f))
	{
		// VR_ET_NextCase();
		qc::VR_ET_NextCase();
		// return;
		return;
	}
	// VR_EH_NextCase();
	qc::VR_EH_NextCase();
	// };
}

// vr_flatthrust_test.qc:40
void VR_FT_Case ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Case, 6);
	float c;
	int ternary;
	// float c = vr_et_case;
	c = G->vr_et_case;
	// vr_ft_wid = WID_SWORD;
	G->vr_ft_wid = 13.0f;
	// vr_ft_flags = 0;
	G->vr_ft_flags = 0.0f;
	// vr_ft_ahead = 40;
	G->vr_ft_ahead = 40.0f;
	// if(vr_et_on == 59) { vr_ft_wid = 0; vr_ft_ahead = 42; vr_ft_name = c == 1 ? "held (the Lance), H" : "held (the Lance)"; return; }
	if (G->vr_et_on == 59.0f)
	{
		G->vr_ft_wid = 0.0f;
		G->vr_ft_ahead = 42.0f;
		if (c == 1.0f)
		{
			ternary = QSTR(59879, "held (the Lance), H");
		}
		else
		{
			ternary = QSTR(59880, "held (the Lance)");
		}
		G->vr_ft_name = game::Str (ternary);
		return;
	}
	// if(c == 0) { vr_ft_name = "sword"; return; }
	if (c == 0.0f)
	{
		G->vr_ft_name = game::Str (QSTR(59838, "sword"));
		return;
	}
	// if(c == 1) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); vr_ft_ahead = 32; vr_ft_name = "dagger"; return; }
	if (c == 1.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		G->vr_ft_ahead = 32.0f;
		G->vr_ft_name = game::Str (QSTR(59825, "dagger"));
		return;
	}
	// if(c == 2) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR); vr_ft_ahead = 42; vr_ft_name = "spear"; return; }
	if (c == 2.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
		G->vr_ft_ahead = 42.0f;
		G->vr_ft_name = game::Str (QSTR(59881, "spear"));
		return;
	}
	// if(c == 3)
	if (c == 3.0f)
	{
		// vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) | QVR_WPNFLAG_REVGRIP;
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		G->vr_ft_flags = (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// vr_ft_ahead = 30;
		G->vr_ft_ahead = 30.0f;
		// vr_ft_name = "dagger flipped";
		G->vr_ft_name = game::Str (QSTR(59882, "dagger flipped"));
		// return;
		return;
	}
	// vr_ft_wid = WID_AXE;
	G->vr_ft_wid = 2.0f;
	// vr_ft_name = "axe";
	G->vr_ft_name = game::Str (QSTR(59883, "axe"));
	// };
}

// vr_flatthrust_test.qc:61
float VR_FT_Shots ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Shots, 2);
	float t0;
	// float() VR_FT_Shots = { return (cvar_hget(cvarh_scratch1) == 1) && (vr_et_on == 58) && (vr_et_case != 2) && (vr_et_case != 4); };
	t0 = qbi::cvar_hget(G->cvarh_scratch1) == 1.0f;
	t0 = t0 && (G->vr_et_on == 58.0f);
	t0 = t0 && (G->vr_et_case != 2.0f);
	return t0 && (G->vr_et_case != 4.0f);
}

// vr_flatthrust_test.qc:63
float VR_FT_Last ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Last, 2);
	float ternary;
	// float() VR_FT_Last = { return vr_et_on == 59 ? 1 : 4; };
	if (G->vr_et_on == 59.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 4.0f;
	return ternary;
}

// vr_flatthrust_test.qc:66
void VR_FT_Begin (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Begin, 3);
	// VR_Test_BeginFlags("flatthrust", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(59884, "flatthrust"), G->TRUE_);
	// cvar_set("vr_knockdown", "0"); // (a blow's chance of one takes the body from the blade)
	QBUILTIN(qb::cvar_set, QSTR(52552, "vr_knockdown"), QSTR(53525, "0"));
	// cvar_set("vr_hit_stagger", "0"); // (a blow's own chance of a stagger moves the body off the stab)
	QBUILTIN(qb::cvar_set, QSTR(52436, "vr_hit_stagger"), QSTR(53525, "0"));
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")))->origin;
	// vr_et_on = xOn;
	G->vr_et_on = xOn;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To(0.0f);
	// };
}

// vr_flatthrust_test.qc:77
void VR_FT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Frame, 4);
	float t1 = F(77508); // (read before written on a path: the VM's slot)
	float t8 = F(77515); // (read before written on a path: the VM's slot)
	float t, h, dmg, ternary, still, ternary_77506, t0, t7, t12;
	int p, w;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p);
	if (!QI(t0))
	{
		// VR_Test_Check(FALSE, "flat-screen play only (-flatscreenmode)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(59885, "flat-screen play only (-flatscreenmode)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %s state %g", vr_ft_name, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59886, "timed out: case %s state %g"), G->vr_ft_name, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_FT_Next();
		qc::VR_FT_Next();
		// return;
		return;
	}
	// if(vr_et_case > VR_FT_Last())
	F(OFS_RETURN) = qc::VR_FT_Last();
	if (G->vr_et_case > F(OFS_RETURN))
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_m != world && vr_et_m.health > 0)
	if (G->vr_et_m != G->world && E(G->vr_et_m)->health > 0.0f)
	{
		// vr_et_m.nextthink = time + 0.5; // (the body stands where it is, its blow's anger put off)
		Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		Ent (G->vr_et_m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if(vr_et_s == 2 && VR_FT_Shots() && vr_ft_shot == 0 && t >= 0.18) // (the windup's end: 0.16 s, a frame on)
	t0 = G->vr_et_s == 2.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_FT_Shots();
	}
	t0 = (t0 && F(OFS_RETURN)) && (G->vr_ft_shot == 0.0f);
	if (t0 && (t >= 0.180000007f))
	{
		// vr_ft_shot = 1;
		G->vr_ft_shot = 1.0f;
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
	}
	// if(vr_et_s == 2 && VR_FT_Shots() && vr_ft_shot == 1 && ((t >= 0.3) || (w != world))) // (the strike's end, 0.31 s)
	t0 = G->vr_et_s == 2.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_FT_Shots();
	}
	t1 = G->vr_ft_shot == 1.0f;
	if (((t0 && F(OFS_RETURN)) && t1) && ((t >= 0.300000012f) || (w != G->world.ofs ())))
	{
		// vr_ft_shot = 2;
		G->vr_ft_shot = 2.0f;
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// VR_FT_Case();
		qc::VR_FT_Case();
		// setorigin(p, vr_eh_home - '0 40 0'); // (back from the hall's obstacle ahead of where you began)
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// if(vr_ft_wid != 0)
		if (G->vr_ft_wid != 0.0f)
		{
			// VR_EH_Give(vr_ft_wid, vr_ft_flags);
			qc::VR_EH_Give(G->vr_ft_wid, G->vr_ft_flags);
		}
		// vr_et_m = VR_ET_Grunt(vr_ft_ahead);
		G->vr_et_m = Ent (qc::VR_ET_Grunt(G->vr_ft_ahead));
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// setorigin(vr_et_m, p.origin + v_forward * vr_ft_ahead - '0 0 1');
		QBUILTIN(qb::setorigin, G->vr_et_m, (E(p)->origin + (G->v_forward * G->vr_ft_ahead)) - glm::vec3(0.0f, 0.0f, 1.0f));
		// vr_ft_n = 0;
		G->vr_ft_n = 0.0f;
		// vr_ft_stuck = 0;
		G->vr_ft_stuck = 0.0f;
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.3 && VRGetEntWeapon(p, h) != WID_FIST) // (drawn, a flip turned over)
	if (((G->vr_et_s == 1.0f) && (t > 0.300000012f)) && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) != 0.0f)
	{
		// if(vr_et_on == 59 && vr_et_case == 0)
		if ((G->vr_et_on == 59.0f) && (G->vr_et_case == 0.0f))
		{
			// VR_Test_Check(VRGet2HAiming(p), "held (the Lance): off hand attached 2H immediately on equip without swinging");
			qc::VR_Test_Check(float(!float(!(float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_))), QSTR(59887, "held (the Lance): off hand attached 2H immediately on equip ..."));
		}
		// vr_ft_hp = vr_et_m.health;
		G->vr_ft_hp = E(G->vr_et_m)->health;
		// if(VR_FT_Shots() && (vr_et_case == 0))
		t7 = qc::VR_FT_Shots();
		if (t7 && (G->vr_et_case == 0.0f))
		{
			// localcmd("screenshot\n"); // (the sword at rest)
			QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		}
		// vr_ft_shot = 0;
		G->vr_ft_shot = 0.0f;
		// dprint(sprintf("flatthrust: case %s\n", vr_ft_name));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59888, "flatthrust: case %s\n"), G->vr_ft_name));
		// localcmd("vr_flat_punch v\n");
		QBUILTIN(qb::localcmd, QSTR(59889, "vr_flat_punch v\n"));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && ((w != world) || (t > 0.9))) // (stuck, or the thrust's 0.64 s over)
	t7 = G->vr_et_s == 2.0f;
	if (QI(t7))
	{
		t8 = (w != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t7 && t8)
	{
		// float dmg = vr_ft_hp - vr_et_m.health;
		dmg = G->vr_ft_hp - E(G->vr_et_m)->health;
		// if(vr_ft_wid == WID_AXE)
		if (G->vr_ft_wid == 2.0f)
		{
			// dprint(sprintf("flatthrust: the axe's V did %g damage\n", dmg));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59890, "flatthrust: the axe's V did %g damage\n"), dmg));
			// VR_FT_Next();
			qc::VR_FT_Next();
			// return;
			return;
		}
		// VR_Test_Check(dmg > 0, sprintf("%s: V's thrust hurts a grunt %g ahead (%g damage)", vr_ft_name, vr_ft_ahead, dmg));
		t7 = dmg > 0.0f;
		QBUILTIN(qb::sprintf, QSTR(59891, "%s: V's thrust hurts a grunt %g ahead (%g damage)"), G->vr_ft_name, G->vr_ft_ahead, dmg);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// vr_ft_stuck = ((w != world) && (w.vr_stick_embed == AXESTICK_POINT));
		t7 = w != G->world.ofs ();
		if (QI(t7))
		{
			t8 = E(w)->vr_stick_embed == G->TRUE_;
		}
		G->vr_ft_stuck = t7 && t8;
		// VR_Test_Check(vr_ft_stuck, sprintf("%s: stuck in it by its point (depth %.1f units)", vr_ft_name, (w != world) ? w.vr_stick_depth : 0));
		if (w != G->world.ofs ())
		{
			ternary = E(w)->vr_stick_depth;
		}
		else
		{
			ternary = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(59892, "%s: stuck in it by its point (depth %.1f units)"), G->vr_ft_name, ternary);
		qc::VR_Test_Check(G->vr_ft_stuck, QI(F(OFS_RETURN)));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && VR_FT_DropCase() && w != world && t > 0.75)
	t7 = G->vr_et_s == 3.0f;
	if (QI(t7))
	{
		F(OFS_RETURN) = qc::VR_FT_DropCase();
	}
	t7 = (t7 && F(OFS_RETURN)) && (w != G->world.ofs ());
	if (t7 && (t > 0.75f))
	{
		// vr_ft_held = w;
		G->vr_ft_held = Ent (w);
		// localcmd("vr_mock_key b down\n"); // (tap B: unified flat throw/drop key lets go of stuck blade)
		QBUILTIN(qb::localcmd, QSTR(59893, "vr_mock_key b down\n"));
		// VR_ET_To(6);
		qc::VR_ET_To(6.0f);
		// };
		return;
	}
	// else if(vr_et_s == 6 && t > 0.04)
	if ((G->vr_et_s == 6.0f) && (t > 0.0399999991f))
	{
		// localcmd("vr_mock_key b up\n");
		QBUILTIN(qb::localcmd, QSTR(59894, "vr_mock_key b up\n"));
		// VR_ET_To(5);
		qc::VR_ET_To(5.0f);
		// };
		return;
	}
	// else if(vr_et_s == 5 && t > 1) // (tap B taken, and a second for anything carrying it out)
	if ((G->vr_et_s == 5.0f) && (t > 1.0f))
	{
		// float still = vr_ft_held != world && VR_AxeStick_IsStuck(vr_ft_held);
		still = G->vr_ft_held != G->world && qc::VR_AxeStick_IsStuck(G->vr_ft_held.ofs ());
		// VR_Test_Check(w == world && VRIsHandWeaponless(p, h), sprintf("%s: tap B lets go of the stuck Lance, the hand empty", vr_ft_name));
		t7 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(59895, "%s: tap B lets go of the stuck Lance, the hand empty"), G->vr_ft_name);
		qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		// VR_Test_Check(still, sprintf("%s: it stays in the grunt (depth %.1f units)", vr_ft_name, still ? vr_ft_held.vr_stick_depth : 0));
		if (still != 0.0f)
		{
			ternary_77506 = E(G->vr_ft_held)->vr_stick_depth;
		}
		else
		{
			ternary_77506 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(59896, "%s: it stays in the grunt (depth %.1f units)"), G->vr_ft_name, ternary_77506);
		qc::VR_Test_Check(still, QI(F(OFS_RETURN)));
		// vr_ft_held = world;
		G->vr_ft_held = G->world;
		// VR_FT_Next();
		qc::VR_FT_Next();
		// };
		return;
	}
	// else if(vr_et_s == 3 && w != world && t > 0.75 && vr_ft_n < 8) // (the last pull's 0.65 s over)
	t7 = (G->vr_et_s == 3.0f) && (w != G->world.ofs ());
	t7 = t7 && (t > 0.75f);
	if (t7 && (G->vr_ft_n < 8.0f))
	{
		// localcmd("+attack\n"); // (a fresh press of the fire button pulls a stuck blade: VR_Embed_FlatPull)
		QBUILTIN(qb::localcmd, QSTR(58719, "+attack\n"));
		// vr_ft_n = vr_ft_n + 1;
		G->vr_ft_n = G->vr_ft_n + 1.0f;
		// VR_ET_To(4);
		qc::VR_ET_To(4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > 0.1)
	t12 = t > 0.100000001f;
	if ((G->vr_et_s == 4.0f) && t12)
	{
		// localcmd("-attack\n"); // (let go: the next press is a fresh one)
		QBUILTIN(qb::localcmd, QSTR(58720, "-attack\n"));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && (w == world || vr_ft_n >= 8) && t > 0.75)
	t7 = G->vr_et_s == 3.0f && ((w == G->world.ofs ()) || (G->vr_ft_n >= 8.0f));
	if (t7 && (t > 0.75f))
	{
		// if(vr_ft_stuck)
		if (G->vr_ft_stuck != 0.0f)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) != WID_FIST,
			t7 = w == G->world.ofs () && ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) != 0.0f;
			// sprintf("%s: fire pulls it out (%g presses), back in the hand", vr_ft_name, vr_ft_n));
			QBUILTIN(qb::sprintf, QSTR(59897, "%s: fire pulls it out (%g presses), back in the hand"), G->vr_ft_name, G->vr_ft_n);
			qc::VR_Test_Check(t7, QI(F(OFS_RETURN)));
		}
		// VR_FT_Next();
		qc::VR_FT_Next();
	}
	// };
}

// vr_flatthrust_test.qc:216
void VR_FM5_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FM5_Begin, 3);
	// VR_Test_BeginFlags("flatmelee5", VR_TEST_LOUD);
	I(OFS_PARM0) = QSTR(59898, "flatmelee5");
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(307071, 2, qct::VR_Test_BeginFlags);
	// cvar_set("vr_knockdown", "0");
	I(OFS_PARM0) = QSTR(52552, "vr_knockdown");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(307074, 2, 49); // cvar_set
	// cvar_set("vr_hit_stagger", "0");
	I(OFS_PARM0) = QSTR(52436, "vr_hit_stagger");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(307077, 2, 49); // cvar_set
	// vr_eh_home = VR_Player().origin;
	I(OFS_PARM0) = G->world.ofs ();
	I(OFS_PARM1) = fld::classname;
	I(OFS_PARM2) = QSTR(53483, "player");
	QCPP_BUILTIN(307081, 3, 17); // find
	G->vr_eh_home = E(I(OFS_RETURN))->origin;
	// vr_et_on = 60;
	G->vr_et_on = 60.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(307086, 1, qct::VR_ET_To);
	// };
}

// vr_flatthrust_test.qc:227
void VR_FM5_Case ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FM5_Case, 6);
	float c;
	// float c = vr_et_case;
	c = G->vr_et_case;
	// vr_ft_wid = WID_SWORD;
	G->vr_ft_wid = 13.0f;
	// vr_ft_flags = 0;
	G->vr_ft_flags = 0.0f;
	// vr_ft_ahead = 36;
	G->vr_ft_ahead = 36.0f;
	// if(c == 0) { vr_ft_name = "2h equip sword"; return; }
	if (c == 0.0f)
	{
		G->vr_ft_name = game::Str (QSTR(59899, "2h equip sword"));
		return;
	}
	// if(c == 1) { vr_ft_wid = WID_AXE; vr_ft_name = "2h equip axe"; return; }
	if (c == 1.0f)
	{
		G->vr_ft_wid = 2.0f;
		G->vr_ft_name = game::Str (QSTR(59900, "2h equip axe"));
		return;
	}
	// if(c == 2) { vr_ft_wid = WID_MJOLNIR; vr_ft_name = "2h equip mjolnir"; return; }
	if (c == 2.0f)
	{
		G->vr_ft_wid = 3.0f;
		G->vr_ft_name = game::Str (QSTR(59901, "2h equip mjolnir"));
		return;
	}
	// if(c == 3) { vr_ft_wid = WID_SUPERAXE; vr_ft_name = "2h equip superaxe"; return; }
	if (c == 3.0f)
	{
		G->vr_ft_wid = 18.0f;
		G->vr_ft_name = game::Str (QSTR(59902, "2h equip superaxe"));
		return;
	}
	// if(c == 4) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR); vr_ft_name = "2h equip spear"; return; }
	if (c == 4.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
		G->vr_ft_name = game::Str (QSTR(59903, "2h equip spear"));
		return;
	}
	// if(c == 5) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); vr_ft_name = "1h equip dagger"; return; }
	if (c == 5.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		G->vr_ft_name = game::Str (QSTR(59904, "1h equip dagger"));
		return;
	}
	// if(c == 6) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) | QVR_WPNFLAG_REVGRIP; vr_ft_name = "rev throw dagger"; return; }
	if (c == 6.0f)
	{
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		G->vr_ft_flags = (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		G->vr_ft_name = game::Str (QSTR(59905, "rev throw dagger"));
		return;
	}
	// if(c == 7) { vr_ft_flags = QVR_WPNFLAG_REVGRIP; vr_ft_name = "rev throw sword"; return; }
	if (c == 7.0f)
	{
		G->vr_ft_flags = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
		G->vr_ft_name = game::Str (QSTR(59906, "rev throw sword"));
		return;
	}
	// if(c == 8) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR) | QVR_WPNFLAG_REVGRIP; vr_ft_name = "rev throw spear"; return; }
	if (c == 8.0f)
	{
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
		G->vr_ft_flags = (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		G->vr_ft_name = game::Str (QSTR(59907, "rev throw spear"));
		return;
	}
	// if(c == 9) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) | QVR_WPNFLAG_REVGRIP; vr_ft_ahead = 30; vr_ft_name = "rev swing dagger"; return; }
	if (c == 9.0f)
	{
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		G->vr_ft_flags = (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		G->vr_ft_ahead = 30.0f;
		G->vr_ft_name = game::Str (QSTR(59908, "rev swing dagger"));
		return;
	}
	// if(c == 10) { vr_ft_flags = QVR_WPNFLAG_REVGRIP; vr_ft_ahead = 36; vr_ft_name = "rev swing sword"; return; }
	if (c == 10.0f)
	{
		G->vr_ft_flags = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
		G->vr_ft_ahead = 36.0f;
		G->vr_ft_name = game::Str (QSTR(59909, "rev swing sword"));
		return;
	}
	// if(c == 11) { vr_ft_flags = QVR_WPNFLAG_REVGRIP; vr_ft_ahead = 36; vr_ft_name = "rev thrust sword"; return; }
	if (c == 11.0f)
	{
		G->vr_ft_flags = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
		G->vr_ft_ahead = 36.0f;
		G->vr_ft_name = game::Str (QSTR(59910, "rev thrust sword"));
		return;
	}
	// if(c == 12) { vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR) | QVR_WPNFLAG_REVGRIP; vr_ft_ahead = 40; vr_ft_name = "rev thrust spear"; return; }
	if (c == 12.0f)
	{
		F(OFS_RETURN) = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
		G->vr_ft_flags = (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		G->vr_ft_ahead = 40.0f;
		G->vr_ft_name = game::Str (QSTR(59911, "rev thrust spear"));
		return;
	}
	// if(c == 13) { vr_ft_ahead = 24; vr_ft_name = "close sword swing"; return; }
	if (c == 13.0f)
	{
		G->vr_ft_ahead = 24.0f;
		G->vr_ft_name = game::Str (QSTR(59912, "close sword swing"));
		return;
	}
	// if(c == 14) { vr_ft_ahead = 24; vr_ft_name = "close sword thrust"; return; }
	if (c == 14.0f)
	{
		G->vr_ft_ahead = 24.0f;
		G->vr_ft_name = game::Str (QSTR(59913, "close sword thrust"));
		return;
	}
	// vr_ft_flags = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR);
	G->vr_ft_flags = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
	// vr_ft_ahead = 24;
	G->vr_ft_ahead = 24.0f;
	// vr_ft_name = "close spear thrust";
	G->vr_ft_name = game::Str (QSTR(59914, "close spear thrust"));
	// };
}

// vr_flatthrust_test.qc:253
void VR_FM5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FM5_Frame, 4);
	float t1 = F(77515); // (read before written on a path: the VM's slot)
	float t, h, is2h, c, deg, dmg, stuck, ternary, t0, t3, t4;
	int p, w, bh, d;
	glm::vec3 tline;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p);
	if (!QI(t0))
	{
		// VR_Test_Check(FALSE, "flat-screen play only (-flatscreenmode)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(59885, "flat-screen play only (-flatscreenmode)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %s state %g", vr_ft_name, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59886, "timed out: case %s state %g"), G->vr_ft_name, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_EH_NextCase();
		qc::VR_EH_NextCase();
		// return;
		return;
	}
	// if(vr_et_case > 15)
	if (G->vr_et_case > 15.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_m != world && vr_et_m.health > 0)
	if (G->vr_et_m != G->world && E(G->vr_et_m)->health > 0.0f)
	{
		// vr_et_m.nextthink = time + 0.5;
		Ent (G->vr_et_m).set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		Ent (G->vr_et_m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if(vr_et_case >= 9 && vr_et_s == 2 && vr_et_m != world && !vr_fm5_hit && vr_et_m.health < vr_ft_hp)
	t0 = (G->vr_et_case >= 9.0f) && (G->vr_et_s == 2.0f);
	t0 = t0 && (G->vr_et_m != G->world);
	t1 = !G->vr_fm5_hit;
	if ((t0 && t1) && E(G->vr_et_m)->health < G->vr_ft_hp)
	{
		// entity bh = VR_Blow(h);
		bh = qc::VR_Blow(h);
		// vr_fm5_kind = bh.mh_kind;
		G->vr_fm5_kind = E(bh)->mh_kind;
		// vr_fm5_cf = bh.mh_c_f;
		G->vr_fm5_cf = E(bh)->mh_c_f;
		// vr_fm5_hit = TRUE;
		G->vr_fm5_hit = G->TRUE_;
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// VR_FM5_Case();
		qc::VR_FM5_Case();
		// setorigin(p, vr_eh_home - '0 40 0');
		QBUILTIN(qb::setorigin, p, G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// W_SetCurrentAmmoFor(cVR_OffHand);
		qc::W_SetCurrentAmmoFor(G->cVR_OffHand);
		// VR_EH_Give(vr_ft_wid, vr_ft_flags);
		qc::VR_EH_Give(G->vr_ft_wid, G->vr_ft_flags);
		// vr_fm5_hit = FALSE;
		G->vr_fm5_hit = G->cVR_OffHand;
		// vr_fm5_kind = -1;
		G->vr_fm5_kind = -1.0f;
		// vr_fm5_cf = 0;
		G->vr_fm5_cf = 0.0f;
		// if(vr_et_case >= 9)
		if (G->vr_et_case >= 9.0f)
		{
			// vr_et_m = VR_ET_Grunt(vr_ft_ahead);
			G->vr_et_m = Ent (qc::VR_ET_Grunt(G->vr_ft_ahead));
			// makevectors('0 1 0' * p.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
			// setorigin(vr_et_m, p.origin + v_forward * vr_ft_ahead - '0 0 1');
			QBUILTIN(qb::setorigin, G->vr_et_m, (E(p)->origin + (G->v_forward * G->vr_ft_ahead)) - glm::vec3(0.0f, 0.0f, 1.0f));
		}
		// VR_ET_To(1);
		qc::VR_ET_To(1.0f);
		// };
		return;
	}
	// else if(vr_et_case <= 5 && vr_et_s == 1 && t > 0.7)
	t0 = (G->vr_et_case <= 5.0f) && (G->vr_et_s == 1.0f);
	if (t0 && (t > 0.699999988f))
	{
		// float is2h = VRGet2HAiming(p);
		is2h = !(!(float)((int)E(p)->vrbits0 & (int)G->FL_MONSTER_));
		// if(vr_et_case == 5)
		if (G->vr_et_case == 5.0f)
		{
			// VR_Test_Check(!is2h, sprintf("%s: stays 1H with empty off hand (2H=%g)", vr_ft_name, is2h));
			t3 = !is2h;
			QBUILTIN(qb::sprintf, QSTR(59915, "%s: stays 1H with empty off hand (2H=%g)"), G->vr_ft_name, is2h);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(is2h, sprintf("%s: attaches off hand 2H immediately without swinging (2H=%g)", vr_ft_name, is2h));
		}
		else
		{
			QBUILTIN(qb::sprintf, QSTR(59916, "%s: attaches off hand 2H immediately without swinging (2H=%g..."), G->vr_ft_name, is2h);
			qc::VR_Test_Check(is2h, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
		}
		qc::VR_EH_NextCase();
		// };
		return;
	}
	// else if(vr_et_case >= 6 && vr_et_case <= 8 && vr_et_s == 1 && t > 0.45)
	t3 = (G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f);
	t3 = t3 && (G->vr_et_s == 1.0f);
	if (t3 && (t > 0.449999988f))
	{
		// vr_fm5_thrown0 = vr_flatthrow_count;
		G->vr_fm5_thrown0 = G->vr_flatthrow_count;
		// localcmd("vr_mock_key b down\n");
		QBUILTIN(qb::localcmd, QSTR(59893, "vr_mock_key b down\n"));
		// VR_ET_To(2);
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_case >= 6 && vr_et_case <= 8 && vr_et_s == 2 && t > 0.30)
	t3 = (G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f);
	t3 = t3 && (G->vr_et_s == 2.0f);
	if (t3 && (t > 0.300000012f))
	{
		// VR_Melee_Line(p, h, VR_MTHING_SWORD);
		qc::VR_Melee_Line(p, h, G->TRUE_);
		// vr_fm5_line = normalize(vr_mline_far - vr_mline_grip);
		G->vr_fm5_line = qbi::normalize(G->vr_mline_far - G->vr_mline_grip);
		// localcmd("vr_mock_key b up\n");
		QBUILTIN(qb::localcmd, QSTR(59894, "vr_mock_key b up\n"));
		// VR_ET_To(3);
		qc::VR_ET_To(3.0f);
		// };
		return;
	}
	// else if(vr_et_case >= 6 && vr_et_case <= 8 && vr_et_s == 3 && (vr_flatthrow_count > vr_fm5_thrown0 || t > 0.5))
	t3 = (G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f);
	t4 = G->vr_et_s == 3.0f;
	t3 = t3 && t4;
	if (QI(t3))
	{
		t4 = (G->vr_flatthrow_count > G->vr_fm5_thrown0) || (t > 0.5f);
	}
	if (t3 && t4)
	{
		// entity d = vr_flatthrow_last;
		d = G->vr_flatthrow_last.ofs ();
		// VR_Test_Check(d != world && vr_flatthrow_count > vr_fm5_thrown0, sprintf("%s: thrown weapon spawned", vr_ft_name));
		t3 = (d != G->world.ofs ()) && (G->vr_flatthrow_count > G->vr_fm5_thrown0);
		QBUILTIN(qb::sprintf, QSTR(59917, "%s: thrown weapon spawned"), G->vr_ft_name);
		qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		// if(d != world)
		if (d != G->world.ofs ())
		{
			// vector tline = normalize(weaponmuzzle(d) - d.origin);
			QSETV(OFS_RETURN, qc::weaponmuzzle(d));
			tline = qbi::normalize(QV(OFS_RETURN) - E(d)->origin);
			// float c = tline * vr_fm5_line;
			c = qdot(tline, G->vr_fm5_line);
			// float deg = atan2(sqrt(max(0, 1 - c * c)), c) * 57.29578;
			deg = QBUILTINF(qb::atan2, qbi::sqrt(qbi::max_(0.0f, 1.0f - (c * c))), c) * 57.2957802f;
			// VR_Test_Check(c > 0.96, sprintf("%s: spawned matching held inverted angle (cos %.3f, %.1f deg off)", vr_ft_name, c, deg));
			t3 = c > 0.959999979f;
			QBUILTIN(qb::sprintf, QSTR(59919, "%s: spawned matching held inverted angle (cos %.3f, %.1f deg..."), G->vr_ft_name, c, deg);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
			// remove(d);
			QBUILTIN(qb::remove, d);
			// vr_flatthrow_last = world;
			G->vr_flatthrow_last = G->world;
		}
		// VR_EH_NextCase();
		qc::VR_EH_NextCase();
		// };
		return;
	}
	// else if(vr_et_case >= 9 && vr_et_s == 1 && t > 0.5)
	t3 = (G->vr_et_case >= 9.0f) && (G->vr_et_s == 1.0f);
	if (t3 && (t > 0.5f))
	{
		// vr_ft_hp = vr_et_m.health;
		G->vr_ft_hp = E(G->vr_et_m)->health;
		// if(vr_et_case == 9 || vr_et_case == 10 || vr_et_case == 13)
		t3 = (G->vr_et_case == 9.0f) || (G->vr_et_case == 10.0f);
		if (t3 || (G->vr_et_case == 13.0f))
		{
			// localcmd("vr_flat_punch main\n");
			QBUILTIN(qb::localcmd, QSTR(59498, "vr_flat_punch main\n"));
			// else
			// localcmd("vr_flat_punch v\n");
		}
		else
		{
			QBUILTIN(qb::localcmd, QSTR(59889, "vr_flat_punch v\n"));
			// VR_ET_To(2);
		}
		qc::VR_ET_To(2.0f);
		// };
		return;
	}
	// else if(vr_et_case >= 9 && vr_et_s == 2 && ((vr_fm5_hit && vr_et_case != 11 && vr_et_case != 12) || w != world || t > 0.9))
	t4 = G->vr_et_s == 2.0f;
	t3 = (G->vr_et_case >= 9.0f) && t4;
	if (QI(t3))
	{
		t4 = (G->vr_fm5_hit && (G->vr_et_case != 11.0f)) && (G->vr_et_case != 12.0f);
		t4 = t4 || (w != G->world.ofs ());
		t4 = t4 || (t > 0.899999976f);
	}
	if (t3 && t4)
	{
		// float dmg = vr_ft_hp - vr_et_m.health;
		dmg = G->vr_ft_hp - E(G->vr_et_m)->health;
		// VR_Test_Check(dmg > 0, sprintf("%s: attack connects and deals damage (%g dmg, kind %g, f %.2f)", vr_ft_name, dmg, vr_fm5_kind, vr_fm5_cf));
		t3 = dmg > 0.0f;
		QBUILTIN(qb::sprintf, QSTR(59920, "%s: attack connects and deals damage (%g dmg, kind %g, f %.2..."), G->vr_ft_name, dmg, G->vr_fm5_kind, G->vr_fm5_cf);
		qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		// if(vr_et_case == 11 || vr_et_case == 12)
		t4 = G->vr_et_case == 12.0f;
		if ((G->vr_et_case == 11.0f) || t4)
		{
			// float stuck = ((w != world) && (w.vr_stick_embed == AXESTICK_POINT));
			t3 = w != G->world.ofs ();
			if (QI(t3))
			{
				t4 = E(w)->vr_stick_embed == G->TRUE_;
			}
			stuck = t3 && t4;
			// VR_Test_Check(stuck, sprintf("%s: flipped thrust embeds by point (depth %.1f)", vr_ft_name, (w != world) ? w.vr_stick_depth : 0));
			if (w != G->world.ofs ())
			{
				ternary = E(w)->vr_stick_depth;
			}
			else
			{
				ternary = 0.0f;
			}
			QBUILTIN(qb::sprintf, QSTR(59921, "%s: flipped thrust embeds by point (depth %.1f)"), G->vr_ft_name, ternary);
			qc::VR_Test_Check(stuck, QI(F(OFS_RETURN)));
		}
		// if(vr_et_case == 13)
		if (G->vr_et_case == 13.0f)
		{
			// VR_Test_Check(vr_fm5_kind != VR_MKIND_POMMEL && vr_fm5_kind >= 0, sprintf("%s: registers as blade/tip, not hilt (kind %g)", vr_ft_name, vr_fm5_kind));
			t3 = (G->vr_fm5_kind != G->VR_ATT_DAGGER_) && (G->vr_fm5_kind >= 0.0f);
			QBUILTIN(qb::sprintf, QSTR(59922, "%s: registers as blade/tip, not hilt (kind %g)"), G->vr_ft_name, G->vr_fm5_kind);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		}
		// if(vr_et_case == 14)
		if (G->vr_et_case == 14.0f)
		{
			// VR_Test_Check(vr_fm5_kind == VR_MKIND_STAB, sprintf("%s: registers as tip stab, not hilt (kind %g)", vr_ft_name, vr_fm5_kind));
			t3 = G->vr_fm5_kind == G->TRUE_;
			QBUILTIN(qb::sprintf, QSTR(59923, "%s: registers as tip stab, not hilt (kind %g)"), G->vr_ft_name, G->vr_fm5_kind);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		}
		// if(vr_et_case == 15)
		if (G->vr_et_case == 15.0f)
		{
			// VR_Test_Check(vr_fm5_kind == VR_MKIND_STAB && vr_fm5_cf >= 0.7, sprintf("%s: registers as tip/head stab, not hilt/shaft (kind %g, f %.2f)", vr_ft_name, vr_fm5_k
			t3 = (G->vr_fm5_kind == G->TRUE_) && (G->vr_fm5_cf >= 0.699999988f);
			QBUILTIN(qb::sprintf, QSTR(59924, "%s: registers as tip/head stab, not hilt/shaft (kind %g, f %..."), G->vr_ft_name, G->vr_fm5_kind, G->vr_fm5_cf);
			qc::VR_Test_Check(t3, QI(F(OFS_RETURN)));
		}
		// VR_EH_NextCase();
		qc::VR_EH_NextCase();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FT_DropCase ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FT_DropCase ();
}
void VR_FT_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_FT_Next ();
	QCPP_DONEG();
}
void VR_FT_Case ()
{
	float *const qg = qcvm->globals;
	qc::VR_FT_Case ();
	QCPP_DONEG();
}
void VR_FT_Shots ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FT_Shots ();
}
void VR_FT_Last ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FT_Last ();
}
void VR_FT_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_FT_Begin (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FT_Frame ();
	QCPP_DONEG();
}
void VR_FM5_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_FM5_Begin ();
	QCPP_DONEG();
}
void VR_FM5_Case ()
{
	float *const qg = qcvm->globals;
	qc::VR_FM5_Case ();
	QCPP_DONEG();
}
void VR_FM5_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FM5_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
