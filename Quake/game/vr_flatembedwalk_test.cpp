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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int nextthink = 46;
constexpr int velocity = 16;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FW_Finish = 4277;
constexpr int VR_FW_Begin = 4278;
constexpr int VR_FW_Next = 4279;
constexpr int VR_FW_Setup = 4280;
constexpr int VR_FW_How = 4281;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_flatembedwalk_test.qc:55
void VR_FW_Finish ()
{
	QCPP_FN (VR_FW_Finish);
	bi::localcmd (QS ("-back\n"));
	bi::cvar_set (QS ("vr_knockdown"), Str (QI (bi::ftos (G->vr_fw_saved_kd).bits ())));
	bi::cvar_set (QS ("vr_hit_stagger"), Str (QI (bi::ftos (G->vr_fw_saved_stag).bits ())));
	bi::cvar_set (QS ("vr_melee_push"), Str (QI (bi::ftos (G->vr_fw_saved_push).bits ())));
	bi::cvar_set (QS ("vr_embed_probe"), QS (""));
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
}

// vr_flatembedwalk_test.qc:66
void VR_FW_Begin ()
{
	QCPP_FN (VR_FW_Begin);
	qc::VR_Test_BeginFlags (QS ("flatembedwalk"), qk::VR_TEST_LOUD);
	F (OFS_PARM0) = G->cvarh_vr_knockdown;
	QCPP_BUILTIN (307538, 1, 241); // cvar_hget
	G->vr_fw_saved_kd = F (OFS_RETURN);
	F (OFS_PARM0) = G->cvarh_vr_hit_stagger;
	QCPP_BUILTIN (307541, 1, 241); // cvar_hget
	G->vr_fw_saved_stag = F (OFS_RETURN);
	F (OFS_PARM0) = G->cvarh_vr_melee_push;
	QCPP_BUILTIN (307544, 1, 241); // cvar_hget
	G->vr_fw_saved_push = F (OFS_RETURN);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	// (the blow's push would carry the body off the blade before the walk)
	bi::cvar_set (QS ("vr_melee_push"), QS ("0"));
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	G->vr_et_on = 64.0f;
	// (scratch2: the first case)
	F (OFS_PARM0) = G->cvarh_scratch2;
	QCPP_BUILTIN (307562, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (307565, 2, 58); // max
	G->vr_et_case = F (OFS_RETURN);
	qc::VR_ET_To (0.0f);
}

// vr_flatembedwalk_test.qc:81
void VR_FW_Next (Ent self)
{
	QCPP_FN (VR_FW_Next);
	bi::localcmd (QS ("-back\n"));
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	qc::VR_EH_NextCase (self);
}

// vr_flatembedwalk_test.qc:90
void VR_FW_Setup ()
{
	QCPP_FN (VR_FW_Setup);
	float ternary;
	int ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508;
	int p = G->self.ofs ();
	float c = G->vr_et_case;
	float ahead = 40.0f;
	float flags = 0.0f;
	qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
	if (c == 4.0f)
	{
		flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		ahead = 42.0f;
	}
	if (c == 6.0f)
	{
		// (the axe's swing reaches shorter than a thrust: at 40 its V meets nothing, flat play's punch line included)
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
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	if (c == 0.0f)
	{
		G->vr_fw_name = QS ("crate");
		G->vr_et_m = qc::VR_EP_Crate (2.0f, 44.0f);
		return;
	}
	if (c == 1.0f)
	{
		ternary_77504 = QS ("ragdoll").id ();
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77505 = QS ("grunt").id ();
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77506 = QS ("ogre").id ();
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77507 = QS ("spear").id ();
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77508 = QS ("sword+off").id ();
					}
					else
					{
						ternary_77508 = QS ("axe").id ();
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
	if (c == 3.0f)
	{
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, QS ("monster_ogre"));
		bi::setorigin (G->self, E (p)->origin + (G->v_forward * 52.0f));
		QSETF (G->self, fld::angles_y, 307652, E (p)->v_viewangle.y + 180.0f);
		qc::VR_AGR_StockOgre (game::self ());
		G->vr_et_m = G->self;
		G->self = Ent (p);
		G->vr_et_m.set (&qfields::health, 1000.0f);
		return;
	}
	G->vr_et_m = qc::VR_ET_Grunt (ahead);
	bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * ahead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
}

// vr_flatembedwalk_test.qc:132
float VR_FW_How (Ent self, Ent p, Ent)
{
	QCPP_FN (VR_FW_How);
	int t90 = qc::VR_EH_Blade (self).ofs ();
	if (t90 != G->world.ofs ())
	{
		return 3.0f;
	}
	// if(!VRIsHandWeaponless(p, cVR_MainHand))
	if (!((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f))
	{
		return 1.0f;
	}
	return 2.0f;
}

// vr_flatembedwalk_test.qc:145
void VR_FW_Frame ()
{
	QCPP_ENTERF (4282);
	float t3;
	float t0;
	int ternary_77506;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (!QI (qc::VR_FlatPlay (Ent (p))))
	{
		qc::VR_Test_Check (0.0f, QS ("flat-screen play only (-flatscreenmode)"));
		qc::VR_FW_Finish ();
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_et_case > qk::VR_FW_LAST)
	{
		qc::VR_FW_Finish ();
		QCPP_LEAVE ();
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (QS ("timed out: case %s state %g"), G->vr_fw_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_FW_Next (game::self ());
		QCPP_LEAVE ();
		return;
	}
	if ((w != G->world.ofs ()) && ((G->vr_et_s == 2.0f) || ((G->vr_et_s >= 3.0f) && (G->vr_et_s <= 6.0f))))
	{
		float d = E (w)->vr_stick_depth + E (w)->vr_stick_slide;
		if (G->vr_et_s <= 3.0f)
		{
			G->vr_fw_dcut3 = qbi::max_ (G->vr_fw_dcut3, G->vr_fw_dmax - d);
			G->vr_fw_dmax = qbi::max_ (G->vr_fw_dmax, d);
		}
		else
		{
			G->vr_fw_dcut = qbi::max_ (G->vr_fw_dcut, G->vr_fw_dmax6 - d);
			G->vr_fw_dmax6 = qbi::max_ (G->vr_fw_dmax6, d);
		}
		if ((qbi::cvar_hget (G->cvarh_scratch1) == 3.0f) && (G->vr_et_s == 6.0f))
		{
			// VR_Test_Print(sprintf("f %g in %.1f past main %.1f off %.1f gap main %.1f held %g\n", time, d, p.vr_embed_armpast_y, p.vr_embed_armpast_x, p.vr_embed_armgap_y,
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (QS ("f %g in %.1f past main %.1f off %.1f gap main %.1f held %g\n"),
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
	if (((G->vr_et_m != G->world) && (float)((int)E (G->vr_et_m)->flags & (int)qk::FL_MONSTER)) &&
	    E (G->vr_et_m)->health > 0.0f && E (G->vr_et_m)->takedamage &&
	    ((G->vr_et_s < 3.0f) || (G->vr_et_s == 6.0f) || (G->vr_et_case == 3.0f) || (G->vr_et_case >= 4.0f)))
	{
		QSETF (G->vr_et_m, fld::nextthink, 307784, G->time + 0.5f);
		QSETV3 (G->vr_et_m, fld::velocity, 307786, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if ((G->vr_et_s >= 3.0f) && (G->vr_et_s <= 6.0f))
	{
		G->vr_fw_gapmain = qbi::max_ (G->vr_fw_gapmain, E (p)->vr_embed_armgap.y);
		G->vr_fw_gapoff = qbi::max_ (G->vr_fw_gapoff, G->vr_et_case >= 4.0f ? E (p)->vr_embed_armgap.x : 0.0f);
		if (qbi::cvar_hget (G->cvarh_scratch1) == 2.0f)
		{
			float ternary_77504 = G->vr_fw_w != G->world ? E (G->vr_fw_w)->vr_hold_far : -1.0f;
			t0 = w != G->world.ofs ();
			float ternary_77505 = G->vr_fw_w != G->world ? E (G->vr_fw_w)->vr_stick_depth + E (G->vr_fw_w)->vr_stick_slide
			                                             : -1.0f;
			bi::dprint (
			    bi::sprintf (QS ("flatembedwalk: f %g gap main %.1f off %.1f past %.1f far %.1f held %g in %.1f\n"),
			                 G->vr_fw_frames,
			                 E (p)->vr_embed_armgap.y,
			                 E (p)->vr_embed_armgap.x,
			                 E (p)->vr_embed_armpast.y,
			                 ternary_77504,
			                 t0,
			                 ternary_77505));
		}
	}
	if (G->vr_et_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		QSETV3 (p, fld::velocity, 307839, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_FW_Setup ();
		G->vr_fw_gapmain = 0.0f;
		G->vr_fw_gapoff = 0.0f;
		G->vr_fw_frames = 0.0f;
		G->vr_fw_end = 0.0f;
		G->vr_fw_bothmin = 0.0f;
		G->vr_fw_hold = 0.0f;
		G->vr_fw_pastmain = -1000.0f;
		G->vr_fw_pastoff = -1000.0f;
		G->vr_fw_stillgapm = 0.0f;
		G->vr_fw_stillgapo = 0.0f;
		G->vr_fw_walkpast = -1000.0f;
		G->vr_fw_stillin = 1.0f;
		G->vr_fw_dmax = 0.0f;
		G->vr_fw_dmax6 = 0.0f;
		G->vr_fw_dcut = 0.0f;
		G->vr_fw_dcut3 = 0.0f;
		G->vr_fw_w = G->world;
		qc::VR_ET_To (1.0f);
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_et_s == 1 && t > 0.4 && VRGetEntWeapon(p, cVR_MainHand) != WID_FIST && (vr_et_case == 0 || vr_et_m.takedamage))
	if ((G->vr_et_s == 1.0f) && (t > 0.400000006f) && ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) != WID_FIST) &&
	    ((G->vr_et_case == 0.0f) || E (G->vr_et_m)->takedamage))
	{
		bi::dprint (bi::sprintf (QS ("flatembedwalk: case %s\n"), G->vr_fw_name));
		G->vr_fw_hp = E (G->vr_et_m)->health;
		bi::localcmd (QS ("vr_flat_punch v\n"));
		qc::VR_ET_To (2.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_et_s == 2.0f) && ((w != G->world.ofs ()) || (t > 0.899999976f)))
	{
		t0 = w != G->world.ofs ();
		if (w != G->world.ofs ())
		{
			t3 = bi::sprintf (QS ("%.1f units in"), E (w)->vr_stick_depth).bits ();
			ternary_77506 = QI (t3);
		}
		else
		{
			ternary_77506 = QS ("not stuck").id ();
		}
		bi::sprintf (QS ("%s: V's thrust sticks the blade (%s)"), G->vr_fw_name, ternary_77506);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_FW_Next (game::self ());
			QCPP_LEAVE ();
			return;
		}
		G->vr_fw_w = Ent (w);
		// VR_Test_Print(sprintf("%s: the blade is %s in (%.1f units of the %.1f it was going to)\n", vr_test_tag, w.vr_stick_embed == AXESTICK_POINT ? "point first" : "by
		int ternary_77507 = E (w)->vr_stick_embed == qk::AXESTICK_POINT ? QS ("point first").id () : QS ("by its edge").id ();
		qc::VR_Test_Print (Str (
		    QI (bi::sprintf (QS ("%s: the blade is %s in (%.1f units of the %.1f it was going to)\n"),
		                     G->vr_test_tag,
		                     ternary_77507,
		                     E (w)->vr_stick_depth + E (w)->vr_stick_slide,
		                     E (w)->vr_stick_goal)
		            .bits ())));
		if (G->vr_et_case == 6.0f)
		{
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (QS ("%s: its swing did %g damage\n"), G->vr_test_tag, G->vr_fw_hp - E (G->vr_et_m)->health)
			        .bits ())));
			t0 = E (w)->vr_stick_embed == qk::AXESTICK_EDGE;
			bi::sprintf (QS ("%s: its V went in by its edge, not its point (how %g)"), G->vr_fw_name, E (w)->vr_stick_embed);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 1.0f)
		{
			QSETF (G->vr_et_m, fld::health, 307957, 1.0f);
			// (a ragdoll with the sword in)
			qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
		}
		qc::VR_ET_To (3.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_et_s == 3.0f) && (G->vr_et_case >= 4.0f))
	{
		G->vr_fw_hold = G->vr_fw_hold + 1.0f;
		// if(w != world && VR_Hand_Kind(p, cVR_OffHand) == VR_HOLD_EMBED && VR_Hand_BusyEnt(p, cVR_OffHand) == w)
		if ((w != G->world.ofs ()) &&
		    ((I (617) ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) == qk::VR_HOLD_EMBED) &&
		    ((I (617) ? E (p)->vr_hold_ent_off.ofs () : E (p)->vr_hold_ent_main.ofs ()) == w))
		{
			G->vr_fw_bothmin = G->vr_fw_bothmin + 1.0f;
		}
		if (!(t > 1.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		float armOn3 = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f;
		if (armOn3 != 0.0f)
		{
			// VR_Test_Check(vr_fw_bothmin >= vr_fw_hold - 1, sprintf("%s: the other hand holds the stuck blade too (%g of %g frames)", vr_fw_name, vr_fw_bothmin, vr_fw_hold))
			t0 = G->vr_fw_bothmin >= (G->vr_fw_hold - 1.0f);
			bi::sprintf (QS ("%s: the other hand holds the stuck blade too (%g of %g frames)"),
			             G->vr_fw_name,
			             G->vr_fw_bothmin,
			             G->vr_fw_hold);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_fw_bothmin == 0, sprintf("%s: with vr_flat_embed_arm 0 no undroppable off hand attaches (%g of %g frames)", vr_fw_name, vr_fw_bothmin, vr_fw_ho
		}
		else
		{
			t0 = G->vr_fw_bothmin == 0.0f;
			bi::sprintf (QS ("%s: with vr_flat_embed_arm 0 no undroppable off hand attaches (%g of %g frames)"),
			             G->vr_fw_name,
			             G->vr_fw_bothmin,
			             G->vr_fw_hold);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		t0 = G->vr_fw_gapoff <= qk::VR_FW_TOL;
		bi::sprintf (QS ("%s: the other hand on its arm (at most %.1f cm off, %g allowed)"),
		             G->vr_fw_name,
		             G->vr_fw_gapoff,
		             qk::VR_FW_TOL);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_ET_To (6.0f);
		QCPP_LEAVE ();
		return;
	}
	// (the stretch eased in, the ragdoll fallen)
	if ((G->vr_et_s == 3.0f) && (t > 0.5f))
	{
		qc::VR_ET_To (6.0f);
		QCPP_LEAVE ();
		return;
	}
	// (standing still: nothing moves the drawn hand off its arm, nothing pulls the blade out)
	if (G->vr_et_s == 6.0f)
	{
		G->vr_fw_pastmain = qbi::max_ (G->vr_fw_pastmain, E (p)->vr_embed_armpast.y);
		G->vr_fw_stillgapm = qbi::max_ (G->vr_fw_stillgapm, E (p)->vr_embed_armgap.y);
		if (G->vr_et_case >= 4.0f)
		{
			G->vr_fw_pastoff = qbi::max_ (G->vr_fw_pastoff, E (p)->vr_embed_armpast.x);
			G->vr_fw_stillgapo = qbi::max_ (G->vr_fw_stillgapo, E (p)->vr_embed_armgap.x);
		}
		if (w == G->world.ofs ())
		{
			G->vr_fw_stillin = 0.0f;
		}
		if (!(t > 0.5f))
		{
			QCPP_LEAVE ();
			return;
		}
		bi::sprintf (QS ("%s: stood still after the stab: armgap main %.1f off %.1f, armpast main %.1f off %.1f cm; "),
		             G->vr_test_tag,
		             G->vr_fw_stillgapm,
		             G->vr_fw_stillgapo,
		             G->vr_fw_pastmain,
		             G->vr_fw_pastoff);
		t3 = F (OFS_RETURN);
		bi::sprintf (QS ("the blade %.1f units in, back out by %.1f on its own; %s\n"),
		             G->vr_fw_dmax6,
		             G->vr_fw_dcut,
		             G->vr_fw_stillin != 0.0f ? QS ("still stuck").id () : QS ("the hold ended").id ());
		qc::VR_Test_Print (Str (QI (bi::strcat (Str (QI (t3)), Str (QI (F (OFS_RETURN)))).bits ())));
		// VR_Test_Check(vr_fw_dcut <= VR_FW_CREEPTOL, sprintf("%s: standing still, the blade stays in (came back out by %.1f units on its own, %g allowed)", vr_fw_name, v
		t0 = G->vr_fw_dcut <= qk::VR_FW_CREEPTOL;
		bi::sprintf (QS ("%s: standing still, the blade stays in (came back out by %.1f units on its own, %g allowed)"),
		             G->vr_fw_name,
		             G->vr_fw_dcut,
		             qk::VR_FW_CREEPTOL);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_et_case == 1 || vr_fw_dcut3 <= VR_FW_CREEPTOL, sprintf("%s: the stab's own half second, the blade stays in (came back out by %.1f units, %g all
		t0 = (G->vr_et_case == 1.0f) || (G->vr_fw_dcut3 <= qk::VR_FW_CREEPTOL);
		bi::sprintf (QS ("%s: the stab's own half second, the blade stays in (came back out by %.1f units, %g allowed)"),
		             G->vr_fw_name,
		             G->vr_fw_dcut3,
		             qk::VR_FW_CREEPTOL);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->vr_fw_stillgapm <= qk::VR_FW_TOL) && (G->vr_fw_stillgapo <= qk::VR_FW_TOL);
		// sprintf("%s: standing still, the drawn hand stays on its arm (main %.1f, off %.1f cm off, %g allowed)", vr_fw_name, vr_fw_stillgapm, vr_fw_stillgapo, VR_FW_TOL)
		bi::sprintf (QS ("%s: standing still, the drawn hand stays on its arm (main %.1f, off %.1f cm off, %g allowed)"),
		             G->vr_fw_name,
		             G->vr_fw_stillgapm,
		             G->vr_fw_stillgapo,
		             qk::VR_FW_TOL);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_fw_stillin, sprintf("%s: standing still, the blade stays in the body (nothing moves the drawn hand: %s)", vr_fw_name, vr_fw_stillin ? "" : "the
		bi::sprintf (QS ("%s: standing still, the blade stays in the body (nothing moves the drawn hand: %s)"),
		             G->vr_fw_name,
		             G->vr_fw_stillin != 0.0f ? QS ("").id () : QS ("the hold ended").id ());
		qc::VR_Test_Check (G->vr_fw_stillin, Str (QI (F (OFS_RETURN))));
		G->vr_fw_from = E (p)->origin;
		bi::cvar_set (QS ("vr_embed_probe"), QS ("reset"));
		bi::localcmd (QS ("+back\n"));
		qc::VR_ET_To (4.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_et_s == 4.0f)
	{
		G->vr_fw_frames = G->vr_fw_frames + 1.0f;
		if (w != G->world.ofs ())
		{
			G->vr_fw_walkpast = qbi::max_ (G->vr_fw_walkpast, E (p)->vr_embed_armpast.y);
		}
		if (!((w == G->world.ofs ()) || (t > 3.0f)))
		{
			QCPP_LEAVE ();
			return;
		}
		G->vr_fw_end = qc::VR_FW_How (game::self (), Ent (p), G->vr_fw_w);
		bi::localcmd (QS ("-back\n"));
		qc::VR_ET_To (5.0f);
		QCPP_LEAVE ();
		return;
	}
	// (the hand's ease back to its arm over)
	if ((G->vr_et_s == 5.0f) && (t > 0.5f))
	{
		float armOn = qbi::cvar_hget (G->cvarh_vr_flat_embed_arm) != 0.0f;
		int how = G->vr_fw_end == 1.0f
		              ? QS ("came out into the hand").id ()
		              : (G->vr_fw_end == 2.0f ? QS ("let go, it stays in").id () : QS ("still held").id ());
		float walked = qbi::vlen (E (p)->origin - G->vr_fw_from);
		float stillStuck = G->vr_fw_w != G->world && qc::VR_AxeStick_IsStuck (G->vr_fw_w);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("%s: walked %.0f units in %g frames: %s; the main hand at most %.1f cm off its arm, the off hand %.1f\n"),
		                 G->vr_test_tag,
		                 walked,
		                 G->vr_fw_frames,
		                 how,
		                 G->vr_fw_gapmain,
		                 G->vr_fw_gapoff)
		        .bits ())));
		t0 = (G->vr_fw_gapmain <= qk::VR_FW_TOL) && (G->vr_fw_gapoff <= qk::VR_FW_TOL);
		// sprintf("%s: walking away, the hand stays on the wrist (main %.1f, off %.1f cm off its arm at most, %g allowed)", vr_fw_name, vr_fw_gapmain, vr_fw_gapoff, VR_FW
		bi::sprintf (QS ("%s: walking away, the hand stays on the wrist (main %.1f, off %.1f cm off its arm at most, %g allowed)"),
		             G->vr_fw_name,
		             G->vr_fw_gapmain,
		             G->vr_fw_gapoff,
		             3.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_fw_end == 1.0f)
		{
			float easeGrip = qbi::cvar_hget (G->cvarh_vr_embed_probe_grip);
			float easedN = qbi::cvar_hget (G->cvarh_vr_embed_probe_eased);
			t0 = (easedN > 0.0f) && (easeGrip >= 0.0f) && (easeGrip <= qk::VR_FW_EASEGRIPTOL);
			bi::sprintf (QS ("%s: release ease keeps weapon and hand locked together (%.2f cm off over %g frames, %g allowed)"),
			             G->vr_fw_name,
			             easeGrip,
			             easedN,
			             qk::VR_FW_EASEGRIPTOL);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 6.0f)
		{
			t0 = G->vr_fw_end != 1.0f;
			bi::sprintf (QS ("%s: walking away never draws the swung axe into the hand (%s, %.0f units walked)"),
			             G->vr_fw_name,
			             how,
			             walked);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			if (armOn != 0.0f)
			{
				t0 = ((G->vr_fw_end == 2.0f) && stillStuck) && (walked < 150.0f);
				bi::sprintf (QS ("%s: with vr_flat_embed_arm 1 the arm lets go cleanly and axe stays in (%s, stuck %g, %.0f units walked)"),
				             G->vr_fw_name,
				             how,
				             stillStuck,
				             walked);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				t0 = G->vr_fw_walkpast > qbi::cvar_hget (G->cvarh_vr_embed_arm_letgo);
				bi::sprintf (QS ("%s: .vr_embed_armpast reports true unclamped past-reach while clamped (%.1f cm)"),
				             G->vr_fw_name,
				             G->vr_fw_walkpast);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
		}
		else if (armOn != 0.0f)
		{
			if (G->vr_et_case == 3.0f)
			{
				t0 = (G->vr_fw_end == 2.0f) && stillStuck;
				bi::sprintf (QS ("%s: heavy body lets go and blade stays in (%s, stuck %g, %.0f units walked)"),
				             G->vr_fw_name,
				             how,
				             stillStuck,
				             walked);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				t0 = G->vr_fw_walkpast > 0.0f;
				bi::sprintf (QS ("%s: .vr_embed_armpast reports positive unclamped past-reach while clamped (%.1f cm)"),
				             G->vr_fw_name,
				             G->vr_fw_walkpast);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			else
			{
				if ((G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f) || (G->vr_et_case == 4.0f) || (G->vr_et_case == 5.0f))
				{
					t0 = G->vr_fw_end == 1.0f;
					bi::sprintf (QS ("%s: light body draws blade out into hand (%s, %.0f units walked)"),
					             G->vr_fw_name,
					             how,
					             walked);
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				else
				{
					t0 = (G->vr_fw_end == 1.0f) || (G->vr_fw_end == 2.0f);
					bi::sprintf (QS ("%s: the hold ends as he walks (%s, %.0f units walked)"), G->vr_fw_name, how, walked);
					qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				}
			}
		}
		else
		{
			t0 = (G->vr_fw_end == 1.0f) || (G->vr_fw_end == 2.0f) || (G->vr_fw_end == 3.0f);
			bi::sprintf (QS ("%s: vr_flat_embed_arm 0 ran (%s, %.0f units walked)"), G->vr_fw_name, how, walked);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_FW_Next (game::self ());
	}
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
