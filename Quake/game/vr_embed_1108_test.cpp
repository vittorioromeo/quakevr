// vr_embed_1108_test.cpp -- the game code of QuakeC's vr_embed_1108_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr_embed.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_embed_1108_test.h"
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
constexpr int VR_E8_Begin = 4230;
constexpr int VR_E8_Next = 4231;
constexpr int VR_E8_Step = 4232;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embed_1108_test.qc:24
void VR_E8_Begin ()
{
	QCPP_FN (VR_E8_Begin);
	qc::VR_Test_BeginFlags (QS ("embed1108"), qk::VR_TEST_LOUD);
	// (as test 7: a blow's chance of one takes the body from the hand)
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	F (OFS_PARM0) = G->cvarh_vr_embed_brake;
	QCPP_BUILTIN (301480, 1, 241); // cvar_hget
	G->vr_e8_brake = F (OFS_RETURN);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
	G->vr_et_on = 28.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_embed_1108_test.qc:36
void VR_E8_Next (Ent self)
{
	QCPP_FN (VR_E8_Next);
	bi::sprintf (QS ("tune vr_embed_brake %g\n"), G->vr_e8_brake);
	bi::localcmd (Str (QI (F (OFS_RETURN))));
	qc::VR_EH_NextCase (self);
}

// vr_embed_1108_test.qc:42
void VR_E8_Step ()
{
	QCPP_FN (VR_E8_Step);
	float t10 = F (85061); // (read before written on a path: the VM's slot)
	float off, t0;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (G->vr_et_case == 4.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->vr_et_m = qc::VR_ET_Grunt (54.0f);
			qc::VR_ET_To (1.0f);
			return;
		}
		if ((G->vr_et_s == 1.0f) && E (G->vr_et_m)->takedamage && (t > 0.100000001f))
		{
			G->vr_et_m.set (&qfields::health, 1.0f);
			qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) && (t > 2.0f))
		{
			glm::vec3 at = bi::limbplace (G->vr_et_m, 0.0f, 3.0f);
			float b = bi::ragdolllimbs (G->vr_et_m, 0.0f);
			// for(float k = 0; k < VR_LIMB_JOINTS; k++)
			float k = 0.0f;
			while (frame.turn () && (k < 24.0f))
			{
				if ((float)((int)b & (int)qc::VR_AgArmor_Bit (k)))
				{
					at = bi::limbplace (G->vr_et_m, k, 3.0f);
				}
				k = k + 1.0f;
			}
			glm::vec3 mid = (E (G->vr_et_m)->absmin + E (G->vr_et_m)->absmax) * 0.5f;
			glm::vec3 eye = E (p)->origin + E (p)->view_ofs;
			G->hit_where = glm::vec3 (0.0f, 0.0f, 0.0f);
			QSETV (OFS_RETURN, qbi::normalize (at - eye));
			qc::VR_Corpse_Struck (qk::cVR_MainHand, G->vr_et_m, at, QV (OFS_RETURN), 400.0f, 0.0f);
			t0 = qbi::vlen (G->hit_where - at) < 1.0f;
			// sprintf("case 4: a blade's strike on a dead ragdoll wounds where it struck (%.1f units off it; its box's middle %.1f off)", vlen(hit_where - at), vlen(mid - at)
			float t1 = qbi::vlen (G->hit_where - at);
			F (OFS_RETURN) = qbi::vlen (mid - at);
			bi::sprintf (QS ("case 4: a blade's strike on a dead ragdoll wounds where it struck (%.1f units off it; its box's middle %.1f off)"),
			             t1,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_E8_Next (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 5.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::localcmd (QS ("+grabmain\n"));
			qc::VR_ET_To (1.0f);
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand) && t > 0.1)
		t0 = G->vr_et_s == 1.0f;
		if (QI (t0))
		{
			float t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
			t10 = t4 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
		}
		if ((t0 && t10) && (t > 0.100000001f))
		{
			qc::VR_EH_Give (game::self (), WID_SWORD, 0.0f);
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) && (t > 0.300000012f))
		{
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_e8_g = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN));
			qc::VR_ETS_PutOn (G->vr_e8_g, 0.0f);
			qc::VR_ETS_Blow (Ent (p), G->vr_e8_g, qk::VR_MKIND_STAB, 6.0f);
			qc::VR_ET_To (3.0f);
			return;
		}
		if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
		{
			qc::VR_Test_Check (float (E (G->vr_e8_g)->vr_skewer_p.ofs () == p),
			                   QS ("case 5: a gib skewered on the blade in the hand"));
			if (E (G->vr_e8_g)->vr_skewer_p.ofs () == p)
			{
				bi::makevectors (E (p)->angles);
				glm::vec3 from = E (G->vr_e8_g)->vr_skewer_c + (G->v_right * 60.0f);
				glm::vec3 to = E (G->vr_e8_g)->vr_skewer_c - (G->v_right * 60.0f);
				// traceline(from, to, MOVE_HITGIBS | MOVE_HITMODEL, p);
				bi::traceline (from, to, 768.0f, Ent (p));
				float before = G->trace_ent == G->vr_e8_g;
				G->trace_fraction = 1.0f;
				G->trace_ent = G->world;
				// (FireBulletsImpl's, after its traceline)
				qc::VR_Gib_TraceHeld (game::self (), from, to);
				t0 = (G->trace_ent == G->vr_e8_g) && (E (G->vr_e8_g)->vr_skewer_p == G->world) && E (G->vr_e8_g)->takedamage;
				bi::sprintf (QS ("a shot across it hits it, off the blade (the trace alone met it %g; it hit %s)"),
				             before,
				             E (G->trace_ent)->classname.bits ());
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			// (loose now, or still on the blade: nothing removed it)
			bi::remove (G->vr_e8_g);
			qc::VR_E8_Next (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 6.0f)
	{
		if ((G->vr_et_s == 0.0f) && (G->vr_e8_rag == 0.0f))
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->vr_et_m = qc::VR_ET_Grunt (44.0f);
			G->vr_e8_rag = 1.0f;
			G->vr_e8_limbs = qbi::cvar_hget (G->cvarh_vr_limbs_corpses);
			G->vr_e8_decap = qbi::cvar_hget (G->cvarh_vr_decap_corpses);
			bi::cvar_set (QS ("vr_limbs_corpses"), QS ("0"));
			bi::cvar_set (QS ("vr_decap_corpses"), QS ("0"));
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 0.0f) && (G->vr_e8_rag == 1.0f))
		{
			if ((E (G->vr_et_m)->health > 0.0f) && (t > 0.100000001f))
			{
				G->vr_et_m.set (&qfields::health, 1.0f);
				qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
				G->vr_et_t0 = G->time;
				return;
			}
			if ((E (G->vr_et_m)->health <= 0.0f) && (t > 2.5f))
			{
				qc::VR_Test_Check (float (bi::isragdoll (G->vr_et_m) && !E (G->vr_et_m)->vr_gib),
				                   QS ("case 6: the grunt lies dead, a ragdoll"));
				G->vr_ee_target = G->vr_et_m;
				G->vr_eh_down = 1.0f;
				// closeswing: at its chest joint itself (vr_eh_part 2: limb 0's middle). VR_ET_Chest's 6 units over it are up
				// a standing grunt's chest; over a lying one they are in the air, and the axe passed 1.4 to 2.8 units over him.
				G->vr_eh_part = 2.0f;
				G->vr_eh_limb = 0.0f;
				// From `reach` units off it, as the other cases' axes stand off theirs: he falls up to 60 units from you,
				// where the arm ended 14 units short of him (VR_EH_Blow stands you at vr_eh_home).
				{
					constexpr float reach = 44.0f;
					const glm::vec3 lies = bi::limbplace (G->vr_et_m, 0.0f, 3.0f);
					glm::vec3 off = G->vr_eh_home - lies;
					off.z = 0.0f;
					G->vr_la_home = G->vr_eh_home; // (back there after the case)
					G->vr_eh_home = glm::vec3 (lies.x, lies.y, G->vr_eh_home.z) + qbi::normalize (off) * reach;
				}
				G->vr_e8_rag = 2.0f;
				G->vr_corpse_last_hit = -1.0f;
			}
			return;
		}
		if (qc::VR_EH_Blow (WID_AXE, 7.0f, 0.0f, 1.0f, t) != 0.0f)
		{
			// VR_Test_Check(!vr_et_m.vr_gib && vr_et_m.model != string_null, sprintf("an axe swung into it doesn't gib it (its blow %.1f on its corpse health, overkill %g)",
			t0 = !E (G->vr_et_m)->vr_gib && QCPP_SNE (E (G->vr_et_m)->model, G->string_null);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_corpse_gib_overkill);
			bi::sprintf (QS ("an axe swung into it doesn't gib it (its blow %.1f on its corpse health, overkill %g)"),
			             G->vr_corpse_last_hit,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			int t90 = qc::VR_EH_Blade (game::self ()).ofs ();
			qc::VR_Test_Check (float (t90 != G->world.ofs ()), QS ("the axe stays in it, held"));
			G->vr_ee_target = G->world;
			G->vr_eh_down = 0.0f;
			G->vr_eh_part = 0.0f;
			G->vr_eh_home = G->vr_la_home;
			G->vr_e8_rag = 0.0f;
			bi::cvar_set (QS ("vr_limbs_corpses"), Str (QI (bi::ftos (G->vr_e8_limbs).bits ())));
			bi::cvar_set (QS ("vr_decap_corpses"), Str (QI (bi::ftos (G->vr_e8_decap).bits ())));
			qc::VR_E8_Next (game::self ());
		}
		return;
	}
	if ((G->vr_et_case >= 7.0f) && (G->vr_et_case <= 10.0f))
	{
		float dummy = G->vr_et_case <= 8.0f;
		float wid = (G->vr_et_case == 7.0f) || (G->vr_et_case == 9.0f) ? WID_AXE : WID_SWORD;
		if ((G->vr_et_s == 0.0f) && (G->vr_e8_rag == 0.0f))
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::localcmd (QS ("vr_wounds_debug 1\n"));
			int g_ = qc::VR_ET_Grunt (wid == WID_AXE ? 44.0f : 54.0f).ofs ();
			if (dummy != 0.0f)
			{
				int d = bi::spawn ().ofs ();
				// (as the map's: the dummy stands as a grunt)
				Ent (d).set (&qfields::classname, QS ("monster_army"));
				bi::setorigin (Ent (d), E (g_)->origin);
				Ent (d).set (&qfields::angles, E (g_)->angles);
				bi::remove (Ent (g_));
				{
					const SelfScope selfScope {Ent (d)};
					qc::vr_dummy ();
				}
				g_ = d;
			}
			else
			{
				Ent (g_).set (&qfields::health, 500.0f);
			}
			G->vr_et_m = Ent (g_);
			G->vr_e8_rag = 1.0f;
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 0.0f) && (G->vr_e8_rag == 1.0f))
		{
			if (t > 0.600000024f)
			{
				G->vr_ee_target = G->vr_et_m;
				G->vr_e8_rag = 2.0f;
			}
			return;
		}
		if (G->vr_et_s < 10.0f)
		{
			if (!dummy && E (G->vr_et_m)->health > 0.0f)
			{
				// (stands still for the blow)
				G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
				G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			if (qc::VR_EH_Blow (wid, wid == WID_AXE ? 7.0f : 6.0f, 0.0f, float (wid == WID_AXE), t) != 0.0f)
			{
				I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
				t0 = I (OFS_RETURN) != G->world.ofs ();
				// wid == WID_AXE ? "axe swung" : "sword's stab", dummy ? "dummy" : "grunt"));
				bi::sprintf (QS ("case %g: the %s stays in the %s"),
				             G->vr_et_case,
				             wid == 2.0f ? QS ("axe swung").id () : QS ("sword's stab").id (),
				             dummy != 0.0f ? QS ("dummy").id () : QS ("grunt").id ());
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				qc::VR_ET_To (10.0f);
			}
			return;
		}
		// (before the stuck blade's own bleeding adds to it)
		if ((G->vr_et_s == 10.0f) && (t > 0.200000003f))
		{
			bi::localcmd (bi::sprintf (QS ("echo embedblood: %g stuck\nvr_gore_hands_info\n"), G->vr_et_case));
			if (w != G->world.ofs ())
			{
				// VR_EH_HandTo(VRGetHandPos(cVR_MainHand) - w.vr_stick_dir * 50, 1.6);
				// testfails3: in 0.8 s, not 1.6: eased in, that tug read 0.40 of the 0.80 m/s an axe in a living body needs.
				// closeswing: 0.6: at 0.8 it read 0.78 in some runs ("tugged too gently"), and the axe stayed in.
				qc::VR_EH_HandTo (((E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f)) -
				                      (E (w)->vr_stick_dir * 50.0f),
				                  0.600000024f);
			}
			qc::VR_ET_To (11.0f);
			return;
		}
		// else if(vr_et_s == 11 && ((w == world && VRGetEntWeapon(p, cVR_MainHand) == wid) || t > 4))
		if ((G->vr_et_s == 11.0f) &&
		    (((w == G->world.ofs ()) && ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == wid)) || (t > 4.0f)))
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, cVR_MainHand) == wid, "pulled out: back in the hand");
			qc::VR_Test_Check (float ((w == G->world.ofs ()) && ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == wid)),
			                   QS ("pulled out: back in the hand"));
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.5f))
		{
			bi::localcmd (
			    bi::sprintf (QS ("echo embedblood: %g in hand\nvr_gore_hands_info\nvr_wounds_debug 0\n"), G->vr_et_case));
			qc::VR_ET_To (13.0f);
			return;
		}
		if ((G->vr_et_s == 13.0f) && (t > 0.300000012f))
		{
			G->vr_ee_target = G->world;
			G->vr_e8_rag = 0.0f;
			if (dummy != 0.0f)
			{
				// (the dummy: not a grunt the cases clean up)
				bi::remove (G->vr_et_m);
				G->vr_et_m = G->world;
			}
			qc::VR_E8_Next (game::self ());
		}
		return;
	}
	if (G->vr_et_case > 10.0f)
	{
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if ((G->vr_et_m != G->world) && (E (G->vr_et_m)->health > 0.0f))
	{
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (G->vr_et_case <= 2.0f)
		{
			// (1, 2: a body the stab kills is no longer solid: nothing but the blade stops you running on, his case)
			G->vr_et_m.set (&qfields::health, 1.0f);
		}
	}
	if (G->vr_et_s < 10.0f)
	{
		if (G->vr_et_case == 2.0f)
		{
			// (a tunable: set ahead, it takes a frame or so)
			bi::localcmd (QS ("tune vr_embed_brake 0\n"));
		}
		if (qc::VR_EH_Blow (WID_SWORD, 6.0f, 0.0f, 0.0f, t) != 0.0f)
		{
			qc::VR_ET_To (10.0f);
		}
		return;
	}
	if ((G->vr_et_case == 0.0f) && (G->vr_et_s == 10.0f))
	{
		t0 = (w != G->world.ofs ()) && (E (G->vr_et_m)->health <= 0.0f);
		bi::sprintf (QS ("case 0: a stab that kills is stuck (blade %g, health %g)"),
		             float (w != G->world.ofs ()),
		             E (G->vr_et_m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_E8_Next (game::self ());
			return;
		}
		G->vr_et_w = Ent (w);
		t0 = E (w)->vr_stick_kind == qk::AXESTICK_MODEL;
		bi::sprintf (QS ("in the dying body's model, not its box (kind %g)"), E (w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// (let go: it stays in the body)
		bi::localcmd (QS ("-grabmain\n"));
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((G->vr_et_case == 0.0f) && (G->vr_et_s == 11.0f) && (t > 2.0f))
	{
		glm::vec3 torso = bi::limbplace (G->vr_et_m, 0.0f, 3.0f);
		off = qbi::vlen (E (G->vr_et_w)->vr_stick_at - torso);
		t0 = qc::VR_AxeStick_InMonster (G->vr_et_w) && !qc::VR_Embed_Held (G->vr_et_w);
		bi::sprintf (QS ("let go: it stays in the body (kind %g)"), E (G->vr_et_w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(off < 32, sprintf("the body fallen, the blade with it: its wound %.1f units from the torso (at %v, the torso %v)", off, vr_et_w.vr_stick_at, torso
		t0 = off < 32.0f;
		bi::sprintf (QS ("the body fallen, the blade with it: its wound %.1f units from the torso (at %v, the torso %v)"),
		             off,
		             E (G->vr_et_w)->vr_stick_at,
		             torso);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_E8_Next (game::self ());
		return;
	}
	if (((G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f)) && (G->vr_et_s == 10.0f))
	{
		t0 = w != G->world.ofs ();
		bi::sprintf (QS ("case %g: stuck"), G->vr_et_case);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_E8_Next (game::self ());
			return;
		}
		if (G->vr_et_case == 2.0f)
		{
		}
		G->vr_et_w = Ent (w);
		// (the way in, level)
		G->vr_e8_at = G->vr_eh_fw;
		// (running at it)
		Ent (p).set (&qfields::velocity, G->vr_e8_at * 320.0f);
		G->vr_embed_braked = 0.0f;
		G->vr_e8_v = 0.0f;
		qc::VR_ET_To (12.0f);
		return;
	}
	if (((G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f)) && (G->vr_et_s == 12.0f))
	{
		t0 = qdot (E (p)->velocity, G->vr_e8_at);
		float along = t0 / qc::VRMetersToUnits ();
		if (G->vr_et_case == 1.0f)
		{
			// VR_Test_Check(vr_embed_braked > 1.5, sprintf("running on into it (8.4 m/s): the blade pushes back, %.1f m/s off in a frame (%.1f m/s left)", vr_embed_braked, al
			t0 = G->vr_embed_braked > 1.5f;
			bi::sprintf (QS ("running on into it (8.4 m/s): the blade pushes back, %.1f m/s off in a frame (%.1f m/s left)"),
			             G->vr_embed_braked,
			             along);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = G->vr_embed_braked == 0.0f;
			bi::sprintf (QS ("Brake 0: nothing taken off (%.1f m/s; %.1f m/s left)"), G->vr_embed_braked, along);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_E8_Next (game::self ());
		return;
	}
	if ((G->vr_et_case == 3.0f) && (G->vr_et_s == 10.0f))
	{
		qc::VR_Test_Check (float (w != G->world.ofs ()), QS ("case 3: stuck"));
		if (w == G->world.ofs ())
		{
			qc::VR_E8_Next (game::self ());
			return;
		}
		G->vr_et_w = Ent (w);
		bi::localcmd (QS ("-grabmain\n"));
		qc::VR_ET_To (13.0f);
		return;
	}
	if ((G->vr_et_case == 3.0f) && (G->vr_et_s == 13.0f) && (t > 0.300000012f))
	{
		glm::vec3 c = qc::VR_Forcegrab_Centre (G->vr_et_w);
		glm::vec3 from_77538 = (c - (G->vr_eh_fw * 60.0f)) + glm::vec3 (0.0f, 0.0f, 4.0f);
		bi::traceline (from_77538, c, MOVE_PORTALS, Ent (p));
		float behind = G->trace_ent == G->vr_et_m;
		QSETV (OFS_RETURN, qbi::normalize (c - from_77538));
		int found = qc::VR_Forcegrab_FindTargetAlong (game::self (), from_77538, QV (OFS_RETURN)).ofs ();
		// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && found == vr_et_w, sprintf("a force grab finds the blade in its own host (found %s, the line meets the body first
		t0 = qc::VR_AxeStick_InMonster (G->vr_et_w) && (found == G->vr_et_w.ofs ());
		bi::sprintf (QS ("a force grab finds the blade in its own host (found %s, the line meets the body first %g)"),
		             E (found)->classname.bits (),
		             behind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_E8_Next (game::self ());
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
