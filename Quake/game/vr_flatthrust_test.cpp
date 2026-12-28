// vr_flatthrust_test.cpp -- the game code of QuakeC's vr_flatthrust_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flatthrust_test.qc:26
float VR_FT_DropCase ()
{
	QCPP_FN (VR_FT_DropCase);
	// float() VR_FT_DropCase = { return vr_et_on == 59 && vr_et_case == 1; };
	return (G->vr_et_on == 59.0f) && (G->vr_et_case == 1.0f);
}

// vr_flatthrust_test.qc:30
void VR_FT_Next (Ent self)
{
	QCPP_FN (VR_FT_Next);
	if ((G->vr_et_on == 59.0f) && (G->vr_et_case == 0.0f))
	{
		qc::VR_ET_NextCase ();
		return;
	}
	qc::VR_EH_NextCase (self);
}

// vr_flatthrust_test.qc:40
void VR_FT_Case ()
{
	QCPP_FN (VR_FT_Case);
	float c = G->vr_et_case;
	G->vr_ft_wid = WID_SWORD;
	G->vr_ft_flags = 0.0f;
	G->vr_ft_ahead = 40.0f;
	if (G->vr_et_on == 59.0f)
	{
		G->vr_ft_wid = 0.0f;
		G->vr_ft_ahead = 42.0f;
		G->vr_ft_name = game::Str (c == 1.0f ? QS ("held (the Lance), H").id () : QS ("held (the Lance)").id ());
		return;
	}
	if (c == 0.0f)
	{
		G->vr_ft_name = QS ("sword");
		return;
	}
	if (c == 1.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_ahead = 32.0f;
		G->vr_ft_name = QS ("dagger");
		return;
	}
	if (c == 2.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_ahead = 42.0f;
		G->vr_ft_name = QS ("spear");
		return;
	}
	if (c == 3.0f)
	{
		float t90 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_flags = (float)((int)t90 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_ahead = 30.0f;
		G->vr_ft_name = QS ("dagger flipped");
		return;
	}
	G->vr_ft_wid = WID_AXE;
	G->vr_ft_name = QS ("axe");
}

// vr_flatthrust_test.qc:61
float VR_FT_Shots ()
{
	QCPP_FN (VR_FT_Shots);
	// float() VR_FT_Shots = { return (cvar_hget(cvarh_scratch1) == 1) && (vr_et_on == 58) && (vr_et_case != 2) && (vr_et_case != 4); };
	return (qbi::cvar_hget (G->cvarh_scratch1) == 1.0f) && (G->vr_et_on == 58.0f) && (G->vr_et_case != 2.0f) &&
	       (G->vr_et_case != 4.0f);
}

// vr_flatthrust_test.qc:63
float VR_FT_Last ()
{
	QCPP_FN (VR_FT_Last);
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
	QCPP_FN (VR_FT_Begin);
	qc::VR_Test_BeginFlags (QS ("flatthrust"), qk::VR_TEST_LOUD);
	// (a blow's chance of one takes the body from the blade)
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	// (a blow's own chance of a stagger moves the body off the stab)
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	G->vr_et_on = xOn;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_flatthrust_test.qc:77
void VR_FT_Frame ()
{
	QCPP_FN (VR_FT_Frame);
	float t7;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (!QI (qc::VR_FlatPlay (Ent (p))))
	{
		qc::VR_Test_Check (0.0f, QS ("flat-screen play only (-flatscreenmode)"));
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (QS ("timed out: case %s state %g"), G->vr_ft_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_FT_Next (game::self ());
		return;
	}
	F (OFS_RETURN) = qc::VR_FT_Last ();
	if (G->vr_et_case > F (OFS_RETURN))
	{
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (G->vr_et_m != G->world && E (G->vr_et_m)->health > 0.0f)
	{
		// (the body stands where it is, its blow's anger put off)
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (the windup's end: 0.16 s, a frame on)
	float t0 = G->vr_et_s == 2.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_FT_Shots ();
	}
	if ((t0 && F (OFS_RETURN)) && (G->vr_ft_shot == 0.0f) && (t >= 0.180000007f))
	{
		G->vr_ft_shot = 1.0f;
		bi::localcmd (QS ("screenshot\n"));
	}
	// (the strike's end, 0.31 s)
	t0 = G->vr_et_s == 2.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_FT_Shots ();
	}
	if (((t0 && F (OFS_RETURN)) && (G->vr_ft_shot == 1.0f)) && ((t >= 0.300000012f) || (w != G->world.ofs ())))
	{
		G->vr_ft_shot = 2.0f;
		bi::localcmd (QS ("screenshot\n"));
	}
	if (G->vr_et_s == 0.0f)
	{
		qc::VR_FT_Case ();
		// (back from the hall's obstacle ahead of where you began)
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (G->vr_ft_wid != 0.0f)
		{
			qc::VR_EH_Give (game::self (), G->vr_ft_wid, G->vr_ft_flags);
		}
		G->vr_et_m = qc::VR_ET_Grunt (G->vr_ft_ahead);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * G->vr_ft_ahead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
		G->vr_ft_n = 0.0f;
		G->vr_ft_stuck = 0.0f;
		qc::VR_ET_To (1.0f);
		return;
	}
	// (drawn, a flip turned over)
	if (((G->vr_et_s == 1.0f) && (t > 0.300000012f)) &&
	    ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) != WID_FIST)
	{
		if ((G->vr_et_on == 59.0f) && (G->vr_et_case == 0.0f))
		{
			qc::VR_Test_Check (float (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING))),
			                   QS ("held (the Lance): off hand attached 2H immediately on equip without swinging"));
		}
		G->vr_ft_hp = E (G->vr_et_m)->health;
		if (qc::VR_FT_Shots () && (G->vr_et_case == 0.0f))
		{
			// (the sword at rest)
			bi::localcmd (QS ("screenshot\n"));
		}
		G->vr_ft_shot = 0.0f;
		bi::dprint (bi::sprintf (QS ("flatthrust: case %s\n"), G->vr_ft_name));
		bi::localcmd (QS ("vr_flat_punch v\n"));
		qc::VR_ET_To (2.0f);
		return;
	}
	// (stuck, or the thrust's 0.64 s over)
	if ((G->vr_et_s == 2.0f) && ((w != G->world.ofs ()) || (t > 0.899999976f)))
	{
		float dmg = G->vr_ft_hp - E (G->vr_et_m)->health;
		if (G->vr_ft_wid == WID_AXE)
		{
			bi::dprint (bi::sprintf (QS ("flatthrust: the axe's V did %g damage\n"), dmg));
			qc::VR_FT_Next (game::self ());
			return;
		}
		t7 = dmg > 0.0f;
		bi::sprintf (QS ("%s: V's thrust hurts a grunt %g ahead (%g damage)"), G->vr_ft_name, G->vr_ft_ahead, dmg);
		qc::VR_Test_Check (t7, game::Str (QI (F (OFS_RETURN))));
		G->vr_ft_stuck = (w != G->world.ofs ()) && (E (w)->vr_stick_embed == qk::AXESTICK_POINT);
		bi::sprintf (QS ("%s: stuck in it by its point (depth %.1f units)"),
		             G->vr_ft_name,
		             w != G->world.ofs () ? E (w)->vr_stick_depth : 0.0f);
		qc::VR_Test_Check (G->vr_ft_stuck, game::Str (QI (F (OFS_RETURN))));
		qc::VR_ET_To (3.0f);
		return;
	}
	t7 = G->vr_et_s == 3.0f;
	if (QI (t7))
	{
		F (OFS_RETURN) = qc::VR_FT_DropCase ();
	}
	if ((t7 && F (OFS_RETURN)) && (w != G->world.ofs ()) && (t > 0.75f))
	{
		G->vr_ft_held = Ent (w);
		// (tap B: unified flat throw/drop key lets go of stuck blade)
		bi::localcmd (QS ("vr_mock_key b down\n"));
		qc::VR_ET_To (6.0f);
		return;
	}
	if ((G->vr_et_s == 6.0f) && (t > 0.0399999991f))
	{
		bi::localcmd (QS ("vr_mock_key b up\n"));
		qc::VR_ET_To (5.0f);
		return;
	}
	// (tap B taken, and a second for anything carrying it out)
	if ((G->vr_et_s == 5.0f) && (t > 1.0f))
	{
		float still = G->vr_ft_held != G->world && qc::VR_AxeStick_IsStuck (G->vr_ft_held);
		t7 = w == G->world.ofs () &&
		     ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f;
		bi::sprintf (QS ("%s: tap B lets go of the stuck Lance, the hand empty"), G->vr_ft_name);
		qc::VR_Test_Check (t7, game::Str (QI (F (OFS_RETURN))));
		bi::sprintf (QS ("%s: it stays in the grunt (depth %.1f units)"),
		             G->vr_ft_name,
		             still != 0.0f ? E (G->vr_ft_held)->vr_stick_depth : 0.0f);
		qc::VR_Test_Check (still, game::Str (QI (F (OFS_RETURN))));
		G->vr_ft_held = G->world;
		qc::VR_FT_Next (game::self ());
		return;
	}
	// (the last pull's 0.65 s over)
	if ((G->vr_et_s == 3.0f) && (w != G->world.ofs ()) && (t > 0.75f) && (G->vr_ft_n < 8.0f))
	{
		// (a fresh press of the fire button pulls a stuck blade: VR_Embed_FlatPull)
		bi::localcmd (QS ("+attack\n"));
		G->vr_ft_n = G->vr_ft_n + 1.0f;
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > 0.100000001f))
	{
		// (let go: the next press is a fresh one)
		bi::localcmd (QS ("-attack\n"));
		qc::VR_ET_To (3.0f);
		return;
	}
	if (G->vr_et_s == 3.0f && ((w == G->world.ofs ()) || (G->vr_ft_n >= 8.0f)) && (t > 0.75f))
	{
		if (G->vr_ft_stuck != 0.0f)
		{
			t7 = w == G->world.ofs () &&
			     ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) != WID_FIST;
			bi::sprintf (QS ("%s: fire pulls it out (%g presses), back in the hand"), G->vr_ft_name, G->vr_ft_n);
			qc::VR_Test_Check (t7, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_FT_Next (game::self ());
	}
}

// vr_flatthrust_test.qc:216
void VR_FM5_Begin ()
{
	QCPP_FN (VR_FM5_Begin);
	qc::VR_Test_BeginFlags (QS ("flatmelee5"), qk::VR_TEST_LOUD);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	G->vr_et_on = 60.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_flatthrust_test.qc:227
void VR_FM5_Case ()
{
	QCPP_FN (VR_FM5_Case);
	float c = G->vr_et_case;
	G->vr_ft_wid = WID_SWORD;
	G->vr_ft_flags = 0.0f;
	G->vr_ft_ahead = 36.0f;
	if (c == 0.0f)
	{
		G->vr_ft_name = QS ("2h equip sword");
		return;
	}
	if (c == 1.0f)
	{
		G->vr_ft_wid = WID_AXE;
		G->vr_ft_name = QS ("2h equip axe");
		return;
	}
	if (c == 2.0f)
	{
		G->vr_ft_wid = WID_MJOLNIR;
		G->vr_ft_name = QS ("2h equip mjolnir");
		return;
	}
	// if(c == 3) { vr_ft_wid = WID_SUPERAXE; vr_ft_name = "2h equip superaxe"; return; }
	if (c == 3.0f)
	{
		G->vr_ft_wid = 18.0f;
		G->vr_ft_name = QS ("2h equip superaxe");
		return;
	}
	if (c == 4.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_name = QS ("2h equip spear");
		return;
	}
	if (c == 5.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_name = QS ("1h equip dagger");
		return;
	}
	if (c == 6.0f)
	{
		float t90 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_flags = (float)((int)t90 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_name = QS ("rev throw dagger");
		return;
	}
	if (c == 7.0f)
	{
		G->vr_ft_flags = qk::QVR_WPNFLAG_REVGRIP;
		G->vr_ft_name = QS ("rev throw sword");
		return;
	}
	if (c == 8.0f)
	{
		float t91 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_flags = (float)((int)t91 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_name = QS ("rev throw spear");
		return;
	}
	if (c == 9.0f)
	{
		float t92 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_flags = (float)((int)t92 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_ahead = 30.0f;
		G->vr_ft_name = QS ("rev swing dagger");
		return;
	}
	if (c == 10.0f)
	{
		G->vr_ft_flags = qk::QVR_WPNFLAG_REVGRIP;
		G->vr_ft_ahead = 36.0f;
		G->vr_ft_name = QS ("rev swing sword");
		return;
	}
	if (c == 11.0f)
	{
		G->vr_ft_flags = qk::QVR_WPNFLAG_REVGRIP;
		G->vr_ft_ahead = 36.0f;
		G->vr_ft_name = QS ("rev thrust sword");
		return;
	}
	if (c == 12.0f)
	{
		float t93 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_flags = (float)((int)t93 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_ahead = 40.0f;
		G->vr_ft_name = QS ("rev thrust spear");
		return;
	}
	if (c == 13.0f)
	{
		G->vr_ft_ahead = 24.0f;
		G->vr_ft_name = QS ("close sword swing");
		return;
	}
	if (c == 14.0f)
	{
		G->vr_ft_ahead = 24.0f;
		G->vr_ft_name = QS ("close sword thrust");
		return;
	}
	G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
	G->vr_ft_ahead = 24.0f;
	G->vr_ft_name = QS ("close spear thrust");
}

// vr_flatthrust_test.qc:253
void VR_FM5_Frame ()
{
	QCPP_FN (VR_FM5_Frame);
	float t3;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (!QI (qc::VR_FlatPlay (Ent (p))))
	{
		qc::VR_Test_Check (0.0f, QS ("flat-screen play only (-flatscreenmode)"));
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (QS ("timed out: case %s state %g"), G->vr_ft_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if (G->vr_et_case > 15.0f)
	{
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (G->vr_et_m != G->world && E (G->vr_et_m)->health > 0.0f)
	{
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (((G->vr_et_case >= 9.0f) && (G->vr_et_s == 2.0f) && (G->vr_et_m != G->world) && !G->vr_fm5_hit) &&
	    E (G->vr_et_m)->health < G->vr_ft_hp)
	{
		int bh = qc::VR_Blow (game::self (), h).ofs ();
		G->vr_fm5_kind = E (bh)->mh_kind;
		G->vr_fm5_cf = E (bh)->mh_c_f;
		G->vr_fm5_hit = 1.0f;
	}
	if (G->vr_et_s == 0.0f)
	{
		// closeswing: not while the last case's blow still runs (case 12's thrust ends the case as it sticks): the sword
		// given then finished that thrust in case 13's grunt, stuck in him, and the swing's press pulled it out instead.
		if (qc::VR_HandMotionAction (Ent (p), h) != 0.0f)
			return;
		qc::VR_FM5_Case ();
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
		qc::VR_EH_Give (game::self (), G->vr_ft_wid, G->vr_ft_flags);
		G->vr_fm5_hit = 0.0f;
		G->vr_fm5_kind = -1.0f;
		G->vr_fm5_cf = 0.0f;
		if (G->vr_et_case >= 9.0f)
		{
			G->vr_et_m = qc::VR_ET_Grunt (G->vr_ft_ahead);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * G->vr_ft_ahead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_case <= 5.0f) && (G->vr_et_s == 1.0f) && (t > 0.699999988f))
	{
		float is2h = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		if (G->vr_et_case == 5.0f)
		{
			t3 = !is2h;
			bi::sprintf (QS ("%s: stays 1H with empty off hand (2H=%g)"), G->vr_ft_name, is2h);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		else
		{
			bi::sprintf (QS ("%s: attaches off hand 2H immediately without swinging (2H=%g)"), G->vr_ft_name, is2h);
			qc::VR_Test_Check (is2h, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if ((G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f) && (G->vr_et_s == 1.0f) && (t > 0.449999988f))
	{
		G->vr_fm5_thrown0 = G->vr_flatthrow_count;
		bi::localcmd (QS ("vr_mock_key b down\n"));
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f) && (G->vr_et_s == 2.0f) && (t > 0.300000012f))
	{
		qc::VR_Melee_Line (Ent (p), h, qk::VR_MTHING_SWORD);
		G->vr_fm5_line = qbi::normalize (G->vr_mline_far - G->vr_mline_grip);
		bi::localcmd (QS ("vr_mock_key b up\n"));
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f) && (G->vr_et_s == 3.0f) &&
	    ((G->vr_flatthrow_count > G->vr_fm5_thrown0) || (t > 0.5f)))
	{
		int d = G->vr_flatthrow_last.ofs ();
		t3 = (d != G->world.ofs ()) && (G->vr_flatthrow_count > G->vr_fm5_thrown0);
		bi::sprintf (QS ("%s: thrown weapon spawned"), G->vr_ft_name);
		qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		if (d != G->world.ofs ())
		{
			QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (d)));
			glm::vec3 tline = qbi::normalize (QV (OFS_RETURN) - E (d)->origin);
			float c = qdot (tline, G->vr_fm5_line);
			float deg = bi::atan2 (qbi::sqrt (qbi::max_ (0.0f, 1.0f - (c * c))), c) * 57.2957802f;
			t3 = c > 0.959999979f;
			bi::sprintf (QS ("%s: spawned matching held inverted angle (cos %.3f, %.1f deg off)"), G->vr_ft_name, c, deg);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
			bi::remove (Ent (d));
			G->vr_flatthrow_last = G->world;
		}
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if ((G->vr_et_case >= 9.0f) && (G->vr_et_s == 1.0f) && (t > 0.5f))
	{
		G->vr_ft_hp = E (G->vr_et_m)->health;
		if ((G->vr_et_case == 9.0f) || (G->vr_et_case == 10.0f) || (G->vr_et_case == 13.0f))
		{
			bi::localcmd (QS ("vr_flat_punch main\n"));
		}
		else
		{
			bi::localcmd (QS ("vr_flat_punch v\n"));
		}
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_case >= 9.0f) && (G->vr_et_s == 2.0f) &&
	    (((G->vr_fm5_hit && (G->vr_et_case != 11.0f)) && (G->vr_et_case != 12.0f)) || (w != G->world.ofs ()) ||
	     (t > 0.899999976f)))
	{
		float dmg = G->vr_ft_hp - E (G->vr_et_m)->health;
		t3 = dmg > 0.0f;
		bi::sprintf (QS ("%s: attack connects and deals damage (%g dmg, kind %g, f %.2f)"),
		             G->vr_ft_name,
		             dmg,
		             G->vr_fm5_kind,
		             G->vr_fm5_cf);
		qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		if ((G->vr_et_case == 11.0f) || (G->vr_et_case == 12.0f))
		{
			float stuck = (w != G->world.ofs ()) && (E (w)->vr_stick_embed == qk::AXESTICK_POINT);
			bi::sprintf (QS ("%s: flipped thrust embeds by point (depth %.1f)"),
			             G->vr_ft_name,
			             w != G->world.ofs () ? E (w)->vr_stick_depth : 0.0f);
			qc::VR_Test_Check (stuck, game::Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 13.0f)
		{
			t3 = (G->vr_fm5_kind != qk::VR_MKIND_POMMEL) && (G->vr_fm5_kind >= 0.0f);
			bi::sprintf (QS ("%s: registers as blade/tip, not hilt (kind %g)"), G->vr_ft_name, G->vr_fm5_kind);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 14.0f)
		{
			t3 = G->vr_fm5_kind == qk::VR_MKIND_STAB;
			bi::sprintf (QS ("%s: registers as tip stab, not hilt (kind %g)"), G->vr_ft_name, G->vr_fm5_kind);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 15.0f)
		{
			// VR_Test_Check(vr_fm5_kind == VR_MKIND_STAB && vr_fm5_cf >= 0.7, sprintf("%s: registers as tip/head stab, not hilt/shaft (kind %g, f %.2f)", vr_ft_name, vr_fm5_k
			t3 = (G->vr_fm5_kind == qk::VR_MKIND_STAB) && (G->vr_fm5_cf >= 0.699999988f);
			bi::sprintf (QS ("%s: registers as tip/head stab, not hilt/shaft (kind %g, f %.2f)"),
			             G->vr_ft_name,
			             G->vr_fm5_kind,
			             G->vr_fm5_cf);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_EH_NextCase (game::self ());
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
