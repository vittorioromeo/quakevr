// vr_embed_edge_test.cpp -- the game code of QuakeC's vr_embed_edge_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_embed.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_embed_edge_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_EE_Blades = 4217;
constexpr int VR_EE_Verdict = 4218;
constexpr int VR_EE_NextCase = 4219;
constexpr int VR_EE_Stab = 4220;
constexpr int VR_EE_Teleport = 4221;
constexpr int VR_EE_InHand = 4222;
constexpr int VR_EE_Step = 4223;
constexpr int VR_EE_Rest = 4224;
constexpr int VR_EE_Scene = 4225;
constexpr int VR_EE_After = 4226;
constexpr int VR_EE_Heavy = 4227;
constexpr int VR_EE_Frame = 4228;
constexpr int VR_EE_Ask = 4229;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embed_edge_test.qc:19
float VR_EE_Blades ()
{
	QCPP_FN (VR_EE_Blades);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return n;
}

// vr_embed_edge_test.qc:29
void VR_EE_Verdict ()
{
	QCPP_FN (VR_EE_Verdict);
	bi::localcmd (QS ("vr_mock_hand_to_absolute 0\nvr_slowmo 1\n"));
	bi::cvar_set (QS ("vr_embed"), QS ("1"));
	G->vr_et_on = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_embed_edge_test.qc:37
void VR_EE_NextCase (Ent self)
{
	QCPP_FN (VR_EE_NextCase);
	// localcmd(sprintf("-grabmain\n-graboff\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\nvr_slowmo 1\nvr_mock_hand_to off %v\nvr_mock_walk_to off\nvr_mock_stick
	bi::localcmd (
	    bi::sprintf (QS ("-grabmain\n-graboff\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\nvr_slowmo 1\nvr_mock_hand_to off %v\nvr_mock_walk_to off\nvr_mock_stick off 0 0\n"),
	                 G->vr_ee_offhome));
	int w = qc::VR_EH_Blade (self).ofs ();
	if (w != G->world.ofs ())
	{
		qc::VR_Embed_DropHands (Ent (w), QS ("test"));
	}
	qc::VRSetHandEmpty (self, qk::cVR_MainHand);
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	G->vr_eh_down = 0.0f;
	G->vr_ee_target = G->world;
	G->vr_et_v = 0.0f;
	G->vr_et_v2 = 0.0f;
	bi::localcmd (QS ("tune vr_embed_stagger_sword 0.6\n"));
	if (G->vr_ee_m2 != G->world)
	{
		bi::remove (G->vr_ee_m2);
		G->vr_ee_m2 = G->world;
	}
	qc::VR_EH_ClearGibs ();
	qc::VR_ET_NextCase ();
	G->vr_ee_blades0 = G->vr_et_on == 13.0f ? qc::VR_EE_Blades () : 0.0f;
}

namespace
{
constexpr float mostStabs = 4.0f; // stabs a case may take
} // namespace

// vr_embed_edge_test.qc:63
void VR_EE_Stab (float xSpeed, float t)
{
	QCPP_FN (VR_EE_Stab);
	// (its grunt in front of the headset: in VR .angles is the main hand's aim, wherever the last case left it, and a stab
	// to the side or behind misses more often)
	if (G->vr_et_s == 0.0f)
		G->self.set (&qfields::angles, glm::vec3 (0.0f, G->self->v_viewangle.y, 0.0f));
	if (G->vr_et_s == 3.0f && (G->vr_et_case == 8.0f || G->vr_et_case == 9.0f))
	{
		// (the hand drawn back waits here for a moment: a staggering or falling body has moved on meanwhile, and the
		// thrust went by it. The thrust is VR_EH_Blow's own: 10 units past the target.)
		const Ent b = qc::VR_Blow (G->self, 1.0f);
		const glm::vec3 line = b->mh_far - b->mh_grip;
		const glm::vec3 end = qc::VR_EH_Target (G->vr_et_m) - line + (G->vr_eh_fw * 10.0f);
		if (const glm::vec3 moved = end - G->vr_eh_end; qbi::vlen (moved) > 0.5f)
		{
			G->vr_eh_end = end;
			G->vr_eh_start = G->vr_eh_start + moved;
			qc::VR_EH_HandTo (G->vr_eh_start, 0.0f);
		}
	}
	if (qc::VR_EH_Blow (WID_SWORD, xSpeed, 0.0f, 0.0f, t) != 0.0f)
	{
		G->vr_et_w = qc::VR_EH_Blade (game::self ());
		if (const float tries = E (G->vr_et_m)->count + 1.0f;
		    G->vr_et_w == G->world && tries < mostStabs && E (G->vr_et_m)->health > 0.0f)
		{
			G->vr_et_m.set (&qfields::count, tries); // (no monster's own: a new body starts at 0)
			// (a mock stab may miss, a body on its feet or going down: the same body again)
			Con_Printf ("embededge: case %g: stab %g missed, once more\n", G->vr_et_case, tries);
			G->vr_ee_target = G->vr_et_m;
			qc::VR_ET_To (0.0f);
			return;
		}
		// VR_Test_Check(vr_et_w != world, sprintf("case %g: stuck (holds %g)", vr_et_case, VRGetEntWeapon(self, cVR_MainHand)));
		float t0 = G->vr_et_w != G->world;
		bi::sprintf (QS ("case %g: stuck (holds %g)"), G->vr_et_case, E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_et_w == G->world)
		{
			qc::VR_EE_NextCase (game::self ());
			return;
		}
		qc::VR_ET_To (10.0f);
	}
}

// vr_embed_edge_test.qc:79
void VR_EE_Teleport (Ent xWho, glm::vec3 xBy)
{
	QCPP_FN (VR_EE_Teleport);
	int d = bi::spawn ().ofs ();
	Ent (d).set (&qfields::classname, QS ("info_teleport_destination"));
	Ent (d).set (&qfields::targetname, QS ("vr_ee_dest"));
	bi::setorigin (Ent (d), E (xWho)->origin + xBy);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, QS ("trigger_teleport"));
	Ent (t).set (&qfields::target, QS ("vr_ee_dest"));
	int was = G->self.ofs ();
	int wasOther = G->other.ofs ();
	G->self = Ent (t);
	G->other = xWho;
	qc::teleport_touch ();
	G->self = Ent (was);
	G->other = Ent (wasOther);
	bi::remove (Ent (t));
	bi::remove (Ent (d));
}

// vr_embed_edge_test.qc:100
void VR_EE_InHand (Ent self, Str xWhat)
{
	QCPP_FN (VR_EE_InHand);
	int p = self.ofs ();
	float h = qk::cVR_MainHand;
	// VR_Test_Check(VR_EH_Blade() == world && VRGetEntWeapon(p, h) == WID_SWORD && !VR_Hand_HeldOff(p, h), sprintf("%s: in the hand (holds %g, kind %g)", xWhat, VRGet
	I (OFS_RETURN) = qc::VR_EH_Blade (self).ofs ();
	float t0 = ((I (OFS_RETURN) == G->world.ofs ()) &&
	            (((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD)) &&
	           !qc::VR_Hand_HeldOff (Ent (p), h);
	float t11 = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
	bi::sprintf (QS ("%s: in the hand (holds %g, kind %g)"),
	             xWhat,
	             t11,
	             h == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	F (OFS_RETURN) = qc::VR_EE_Blades ();
	float stuck = F (OFS_RETURN) - G->vr_ee_blades0;
	t0 = stuck <= 0.0f;
	bi::sprintf (QS ("%s: no blade left behind (%g, %g before)"), xWhat, stuck, G->vr_ee_blades0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_embed_edge_test.qc:112
void VR_EE_Step ()
{
	QCPP_FN (VR_EE_Step);
	float t2 = F (77551); // (read before written on a path: the VM's slot)
	float t19;
	float t0, t18;
	glm::vec3 v9;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	float off = qk::cVR_OffHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int m = G->vr_et_m.ofs ();
	float c = G->vr_et_case;
	if (m != G->world.ofs () && E (m)->health > 0.0f && (c != 8.0f) && (c != 9.0f) && (c != 12.0f) && !E (m)->vr_knockdown)
	{
		QSETF (m, fld::nextthink, 299498, G->time + 0.5f);
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (c == 0.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			bi::cvar_set (QS ("vr_embed"), QS ("0"));
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && ((w == G->world.ofs ()) || (t > 1.0f)))
		{
			qc::VR_EE_InHand (game::self (), QS ("vr_embed off during a hold"));
			bi::cvar_set (QS ("vr_embed"), QS ("1"));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	float t1 = c == 2.0f;
	if ((c == 1.0f) || t1)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (c == 1.0f ? 4.0f : 6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			int who = c == 1.0f ? m : p;
			glm::vec3 was = E (who)->origin;
			qc::VR_EE_Teleport (Ent (who), c == 1.0f ? G->v_forward * 300.0f : G->v_forward * -300.0f);
			// VR_Test_Check(vlen(who.origin - was) > 250, sprintf("case %g: it went through the teleporter (%.0f units; solid %g, health %g)", c, vlen(who.origin - was), who.
			t0 = qbi::vlen (E (who)->origin - was) > 250.0f;
			F (OFS_RETURN) = qbi::vlen (E (who)->origin - was);
			bi::sprintf (QS ("case %g: it went through the teleporter (%.0f units; solid %g, health %g)"),
			             c,
			             F (OFS_RETURN),
			             E (who)->solid,
			             E (who)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && ((w == G->world.ofs ()) || (t > 2.0f)))
		{
			qc::VR_EE_InHand (game::self (),
			                  Str (c == 1.0f ? QS ("the body teleported").id () : QS ("the holder teleported").id ()));
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) <
			                          0.0f),
			                   QS ("no spring left on it"));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 3.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			bi::localcmd (QS ("-grabmain\n"));
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) &&
		    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
		    (t > 0.100000001f))
		{
			G->vr_et_v = qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			qc::VR_EE_Teleport (Ent (m), G->v_right * 200.0f);
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.300000012f))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && fabs(vlen(vr_et_w.origin - m.origin) - vr_et_v) < 16, sprintf("left in a body: it goes with it (%.1f from it, wa
			t0 = qc::VR_AxeStick_InMonster (G->vr_et_w) &&
			     (qbi::fabs (qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin) - G->vr_et_v) < 16.0f);
			F (OFS_RETURN) = qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin);
			bi::sprintf (QS ("left in a body: it goes with it (%.1f from it, was %.1f)"), F (OFS_RETURN), G->vr_et_v);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 4.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			// (empty handed: it looks for a weapon)
			G->vr_ee_m2 = qc::VR_ART_SpawnKind (Ent (p), 40.0f, 0.0f, 70.0f);
			G->vr_ee_m2.set (&qfields::enemy, G->world);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && (t > 0.100000001f))
		{
			int seeker = G->vr_ee_m2.ofs ();
			Ent (seeker).set (&qfields::nextthink, G->time + 1.0f);
			int was_77517 = G->self.ofs ();
			G->self = Ent (seeker);
			int found = qc::VR_AG_FindWeapon ().ofs ();
			G->self = Ent (was_77517);
			t0 = found != G->vr_et_w.ofs ();
			bi::sprintf (QS ("an armed enemy doesn't look for one held (found %s)"), E (found)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (!qc::VR_EnemyWeapons_Counted (G->vr_et_w)),
			                   QS ("the drop cap doesn't count one held"));
			qc::VR_Embed_DropHands (G->vr_et_w, QS ("test"));
			bi::localcmd (QS ("-grabmain\n"));
			G->self = Ent (seeker);
			found = qc::VR_AG_FindWeapon ().ofs ();
			G->self = Ent (was_77517);
			t0 = found != G->vr_et_w.ofs ();
			bi::sprintf (QS ("nor for one left (found %s)"), E (found)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (!qc::VR_EnemyWeapons_Counted (G->vr_et_w)),
			                   QS ("the drop cap doesn't count one left"));
			// vr_et_w2 = CreateThrownWeapon(p, WID_SWORD, 0, WeaponInst_New(0), seeker.origin + '12 0 0', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
			int t90 = qc::WeaponInst_New (0.0f).ofs ();
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = 0.0f;
			G->vr_et_w2 = Ent (
			    QCALLI (qc::CreateThrownWeapon,
			            p,
			            13.0f,
			            0.0f,
			            QF (t90),
			            E (seeker)->origin + glm::vec3 (12.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f)));
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.600000024f))
		{
			int was2 = G->self.ofs ();
			G->vr_ee_m2.set (&qfields::nextthink, G->time + 1.0f);
			G->self = G->vr_ee_m2;
			int found2 = qc::VR_AG_FindWeapon ().ofs ();
			G->self = Ent (was2);
			t0 = found2 == G->vr_et_w2.ofs ();
			bi::sprintf (QS ("the control: one lying at its feet it does (found %s, %g)"),
			             E (found2)->classname.bits (),
			             E (G->vr_et_w2)->weapon);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 5.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			bi::localcmd (QS ("-grabmain\n"));
			qc::VR_ET_To (11.0f);
			return;
		}
		t0 = G->vr_et_s == 11.0f;
		if (QI (t0))
		{
			t2 = (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
			t1 = !(((!(!t2)) * (h != qk::cVR_OffHand)) + ((!(!(float)((int)E (p)->vrbits0 & 2))) * (h == qk::cVR_OffHand)));
		}
		if (t0 && t1 && (t > 0.100000001f))
		{
			Ent (m).set (&qfields::health, 1.0f);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 2.0f);
			qc::VR_ET_To (12.0f);
			return;
		}
		t1 = t > 1.0f;
		if ((G->vr_et_s == 12.0f) && t1)
		{
			t0 = E (m)->health <= 0.0f && qc::VR_AxeStick_InMonster (G->vr_et_w);
			bi::sprintf (QS ("it stays in the corpse (health %g, kind %g)"), E (m)->health, E (G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// (what fading out and every other going comes to: SUB_Remove, the arena's)
			bi::remove (Ent (m));
			G->vr_et_m = G->world;
			qc::VR_ET_To (13.0f);
			return;
		}
		t0 = G->vr_et_s == 13.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (G->vr_et_w)->flags & (int)qk::FL_ONGROUND);
			t2 = t > 3.0f;
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// VR_Test_Check(vr_et_w.classname == "thrown_weapon" && vr_et_w.vr_stick_kind == AXESTICK_OUT && vr_et_w.weapon == WID_SWORD, sprintf("the body gone: it falls, a
			t0 = QCPP_SEQ (E (G->vr_et_w)->classname, QS ("thrown_weapon")) &&
			     (E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_OUT) && (E (G->vr_et_w)->weapon == WID_SWORD);
			bi::sprintf (QS ("the body gone: it falls, a weapon (kind %g, on the ground %g)"),
			             E (G->vr_et_w)->vr_stick_kind,
			             (float)((int)E (G->vr_et_w)->flags & (int)qk::FL_ONGROUND));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (!qc::VR_AxeStick_Kept (G->vr_et_w)), QS ("lying there, as any weapon"));
			G->vr_et_v2 = 0.0f;
			G->vr_eh_end = E (G->vr_et_w)->origin;
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			qc::VR_ET_To (14.0f);
			return;
		}
		t0 = (G->vr_et_s == 14.0f) && (t > 0.100000001f);
		if (QI (t0))
		{
			glm::vec3 v4 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			               (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			t2 = qbi::vlen (v4 - E (G->vr_et_w)->origin) > 2.0f;
		}
		if (t0 && t2 && (G->vr_et_v2 < 10.0f))
		{
			G->vr_eh_end = (G->vr_eh_end + E (G->vr_et_w)->origin) -
			               ((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand)));
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			G->vr_et_v2 = G->vr_et_v2 + 1.0f;
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 14.0f) && (t > 0.100000001f))
		{
			bi::localcmd (QS ("+grabmain\n"));
			qc::VR_ET_To (15.0f);
			return;
		}
		if ((G->vr_et_s == 15.0f) &&
		    ((((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) ||
		     (t > 0.5f)))
		{
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD, sprintf("a grip on it takes it (holds %g, %.1f from it)", VRGetEntWeapon(p, h), vlen(VRGetHandPos(h) - vr_et_w.
			float t10 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
			float t17 = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
			glm::vec3 v10 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			F (OFS_RETURN) = qbi::vlen (v10 - E (G->vr_et_w)->origin);
			bi::sprintf (QS ("a grip on it takes it (holds %g, %.1f from it)"), t17, F (OFS_RETURN));
			qc::VR_Test_Check (t10, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if ((c == 6.0f) || (c == 7.0f))
	{
		// (the hand that stays on longer)
		float keeper = c == 6.0f ? off : h;
		float first = c == 6.0f ? h : off;
		if ((G->vr_et_s == 3.0f) && (G->vr_et_v2 != -1.0f))
		{
			v9 = E (qc::VR_Blow (game::self (), h))->mh_far;
			glm::vec3 lineN = qbi::normalize (v9 - E (qc::VR_Blow (game::self (), h))->mh_grip);
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n+graboff\n"),
			                           G->vr_eh_start + (lineN * 12.0f)));
			G->vr_et_v2 = -1.0f;
			// (time for the grip to close)
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 3.0f) && (t < 0.300000012f))
		{
			return;
		}
		float wasS = G->vr_et_s;
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			if (!((wasS == 3.0f) && (G->vr_et_s == 4.0f)))
			{
				return;
			}
			v9 = E (qc::VR_Blow (game::self (), h))->mh_far;
			glm::vec3 lineM = qbi::normalize (v9 - E (qc::VR_Blow (game::self (), h))->mh_grip);
			t18 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
			bi::bprint (bi::sprintf (QS ("embededge: two hands: aiming %g, the other's grip %g\n"),
			                         t18,
			                         bi::weaponanygrip (Ent (p), off)));
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to off %v\n"), G->vr_eh_end + (lineM * 12.0f)));
			return;
		}
		if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f && (t > 0.200000003f))
		{
			// VR_Test_Check(vr_et_w.vr_hold_hands == 3 && vr_et_w.vr_hold_handle == 2, sprintf("a two-handed stab: both on it, the main by its handle (hands %g, handle %g)",
			t18 = E (G->vr_et_w)->vr_hold_hands == 3.0f && E (G->vr_et_w)->vr_hold_handle == 2.0f;
			bi::sprintf (QS ("a two-handed stab: both on it, the main by its handle (hands %g, handle %g)"),
			             E (G->vr_et_w)->vr_hold_hands,
			             E (G->vr_et_w)->vr_hold_handle);
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			float ternary_77532 = off == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
			qc::VR_Test_Check (float ((ternary_77532 == qk::VR_HOLD_EMBED) && qc::VR_Hand_HeldOff (Ent (p), off)),
			                   QS ("the other hand is held off too"));
			// VR_Test_Check(ragdolltug(m, p, h, 1) >= 0 && ragdolltug(m, p, off, 1) < 0, sprintf("one spring, on the handle's hand (%g, %g)", ragdolltug(m, p, h, 1), ragdollt
			t18 = qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f &&
			      qc::ragdolltug (Ent (m), Ent (p), off, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f;
			t19 = qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), off, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (QS ("one spring, on the handle's hand (%g, %g)"), t19, F (OFS_RETURN));
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			bi::localcmd (Str (first == h ? QS ("-grabmain\n").id () : QS ("-graboff\n").id ()));
			qc::VR_ET_To (11.0f);
			return;
		}
		if (G->vr_et_s == 11.0f &&
		    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (first != 0.0f)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (first == 0.0f))) &&
		    (t > 0.150000006f))
		{
			t18 = qc::VR_Hand_Free (Ent (p), first, 0.0f) &&
			      ((keeper == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) == qk::VR_HOLD_EMBED);
			if (QI (t18))
			{
				F (OFS_RETURN) = qc::VR_Embed_Held (G->vr_et_w);
			}
			qc::VR_Test_Check (float (t18 && F (OFS_RETURN)), QS ("one opens: the other holds on"));
			t18 = E (G->vr_et_w)->vr_hold_handle;
			t18 = t18 == (keeper == h ? 2.0f : 1.0f);
			bi::sprintf (QS ("the handle's the hand left (%g)"), E (G->vr_et_w)->vr_hold_handle);
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(ragdolltug(m, p, keeper, 1) >= 0 && ragdolltug(m, p, first, 1) < 0, sprintf("the spring goes with it (%g, %g)", ragdolltug(m, p, keeper, 1), ragdo
			t18 = qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f &&
			      qc::ragdolltug (Ent (m), Ent (p), first, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f;
			t19 = qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), first, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (QS ("the spring goes with it (%g, %g)"), t19, F (OFS_RETURN));
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			bi::localcmd (Str (keeper == h ? QS ("-grabmain\n").id () : QS ("-graboff\n").id ()));
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) &&
		    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (keeper != 0.0f)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (keeper == 0.0f))) &&
		    (t > 0.150000006f))
		{
			qc::VR_Test_Check (float (qc::VR_AxeStick_InMonster (G->vr_et_w) && !qc::VR_Embed_Held (G->vr_et_w) &&
			                          qc::VR_Hand_Free (Ent (p), keeper, 0.0f)),
			                   QS ("both open: it stays"));
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) <
			                          0.0f),
			                   QS ("no spring"));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 8.0f)
	{
		if ((G->vr_et_s == 0.0f) && !G->vr_et_v)
		{
			G->vr_et_m = qc::VR_ET_Grunt (54.0f);
			G->vr_et_v = 1.0f;
			return;
		}
		if (((G->vr_et_s == 0.0f) && (E (m)->health > 0.0f)) && !E (m)->vr_knockdown)
		{
			qc::VR_Test_Check (qc::VR_Knockdown_Start (Ent (m)), QS ("knocked down"));
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 0.0f) && (t > 0.699999988f))
		{
			G->vr_et_v = 0.0f;
			G->vr_eh_down = 1.20000005f;
			G->vr_ee_target = Ent (m);
			qc::VR_ET_To (1.0f);
			bi::localcmd (QS ("+grabmain\n"));
			return;
		}
		if ((G->vr_et_s > 0.0f) && (G->vr_et_s < 10.0f))
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f)
		{
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >=
			                          0.0f),
			                   QS ("a body knocked down: held by the limb it's in"));
			int t95 = qc::VR_EH_Blade (game::self ()).ofs ();
			qc::VR_Test_Check (float (t95 == G->vr_et_w.ofs ()), QS ("held"));
			G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 50.0f), 1.60000002f);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && ((w == G->world.ofs ()) || (t > 4.0f)))
		{
			qc::VR_EE_InHand (game::self (), QS ("pulled out of a knocked down body"));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 9.0f)
	{
		if ((G->vr_et_s == 0.0f) && !G->vr_et_v)
		{
			bi::localcmd (QS ("tune vr_embed_stagger_sword 4\n"));
			G->vr_et_v = 1.0f;
		}
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.5f, t);
			return;
		}
		if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f && (G->vr_et_v == 2.0f))
		{
			t19 = E (m)->vr_knockdown;
			float t20 = t19 != 0.0f;
			if (QI (t20))
			{
				I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
				t20 = I (OFS_RETURN) == G->vr_et_w.ofs ();
			}
			t19 = t19 && t20;
			bi::sprintf (QS ("stabbed again while it staggers: held (down %g)"), E (m)->vr_knockdown);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >=
			                          0.0f),
			                   QS ("the spring on it"));
			qc::VR_EE_NextCase (game::self ());
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			t19 = E (m)->vr_knockdown && E (m)->vr_kd_stagger;
			bi::sprintf (QS ("a real stab: staggering (%g, %g)"), E (m)->vr_knockdown, E (m)->vr_kd_stagger);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 44.0f), 0.800000012f);
			qc::VR_ET_To (11.0f);
			return;
		}
		if (G->vr_et_s == 11.0f && ((w == G->world.ofs ()) || (t > 2.0f)))
		{
			qc::VR_EE_InHand (game::self (), QS ("out of a staggering body"));
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.0500000007f))
		{
			G->vr_ee_target = Ent (m);
			G->vr_eh_down = 0.0f;
			G->vr_et_s = 1.0f;
			G->vr_et_t0 = G->time;
			G->vr_et_v = 2.0f;
		}
		return;
	}
	qc::VR_EE_Rest ();
}

// vr_embed_edge_test.qc:439
void VR_EE_Rest ()
{
	QCPP_FN (VR_EE_Rest);
	float t9;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	float off = qk::cVR_OffHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int m = G->vr_et_m.ofs ();
	float c = G->vr_et_case;
	if ((c == 10.0f) || (c == 11.0f))
	{
		if ((G->vr_et_s == 0.0f) && (c == 11.0f))
		{
			bi::localcmd (QS ("tune vr_embed_stagger_sword 4\n"));
		}
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (c == 11.0f ? 6.5f : 4.19999981f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			int ternary_77507 = c == 10.0f ? QI (!E (m)->vr_knockdown) : QI (E (m)->vr_knockdown);
			bi::sprintf (QS ("standing or staggering as the case asks (%g)"), E (m)->vr_knockdown);
			qc::VR_Test_Check (QF (ternary_77507), Str (QI (F (OFS_RETURN))));
			bi::localcmd (
			    bi::sprintf (QS ("vr_mock_hand_to off %v\n"), qc::VR_ET_Chest (Ent (m)) + glm::vec3 (0.0f, 0.0f, 10.0f)));
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && (t > 0.150000006f))
		{
			bi::localcmd (QS ("+graboff\n"));
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.400000006f))
		{
			// bprint(sprintf("embededge: case %g: the other hand's fist on it: its kind %g (foe %g, ragdoll %g), the blade %s, body down %g\n", c, VR_Hand_Kind(p, off), VR_HO
			float ternary_77508 = off == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
			bi::bprint (
			    bi::sprintf (QS ("embededge: case %g: the other hand's fist on it: its kind %g (foe %g, ragdoll %g), the blade %s, body down %g\n"),
			                 c,
			                 ternary_77508,
			                 6.0f,
			                 2.0f,
			                 w == G->world.ofs () ? QS ("not held").id () : QS ("held").id (),
			                 E (m)->vr_knockdown));
			float t0 = w == G->vr_et_w.ofs () ||
			           ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
			bi::sprintf (QS ("the blade held still, or in the hand (holds %g)"),
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("-graboff\n"));
			qc::VR_ET_To (13.0f);
			return;
		}
		if ((G->vr_et_s == 13.0f) &&
		    !(((!(!((float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING)))) * (off != 0.0f)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (off == 0.0f))) &&
		    (t > 0.150000006f))
		{
			F (OFS_RETURN) = qc::VR_Hand_Free (Ent (p), off, 0.0f);
			t9 = F (OFS_RETURN);
			bi::sprintf (QS ("the fist let go (kind %g)"), off == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main);
			qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
			if (w != G->world.ofs ())
			{
				G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
				              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
				qc::VR_EH_HandTo (G->vr_et_at - (E (w)->vr_stick_dir * 60.0f), 0.800000012f);
			}
			qc::VR_ET_To (14.0f);
			return;
		}
		if ((G->vr_et_s == 14.0f) && ((w == G->world.ofs ()) || (t > 3.0f)))
		{
			qc::VR_EE_InHand (game::self (), QS ("after the fist let go, pulled"));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 12.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::localcmd (QS ("vr_slowmo 0.3\n"));
			G->vr_et_v = G->vr_hand_time_scale;
		}
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f) && (t > 0.0500000007f))
		{
			// bprint(sprintf("embededge: bullet time: hand scale %.2f, the blow read %.1f m/s, %.1f units in\n", vr_hand_time_scale, VR_Blow(h).mh_speed, vr_et_w.vr_stick_dep
			I (OFS_RETURN) = qc::VR_Blow (game::self (), h).ofs ();
			bi::bprint (
			    bi::sprintf (QS ("embededge: bullet time: hand scale %.2f, the blow read %.1f m/s, %.1f units in\n"),
			                 G->vr_hand_time_scale,
			                 E (I (OFS_RETURN))->mh_speed,
			                 E (G->vr_et_w)->vr_stick_depth + E (G->vr_et_w)->vr_stick_slide));
			t9 = G->vr_hand_time_scale < 0.5f;
			bi::sprintf (QS ("it runs (%.2f)"), G->vr_hand_time_scale);
			qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
			G->vr_ee_real = E (G->vr_et_w)->vr_stick_slide;
			G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 8.0f), 0.0500000007f);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && (t > 0.300000012f))
		{
			// bprint(sprintf("embededge: bullet time: a hard pull of 8 units: the blade slid %.1f to %.1f, err %.1f, held %g\n", vr_ee_real, w.vr_stick_slide, w.vr_hold_err,
			bi::bprint (
			    bi::sprintf (QS ("embededge: bullet time: a hard pull of 8 units: the blade slid %.1f to %.1f, err %.1f, held %g\n"),
			                 G->vr_ee_real,
			                 E (w)->vr_stick_slide,
			                 E (w)->vr_hold_err,
			                 float (w != G->world.ofs ())));
			// VR_Test_Check(w == world || w.vr_stick_slide < vr_ee_real - 0.5 || fabs(w.vr_hold_err) > 1, sprintf("the pull counts (%.1f, %.1f)", w.vr_stick_slide, w.vr_hold_
			float t10 = ((w == G->world.ofs ()) || (E (w)->vr_stick_slide < (G->vr_ee_real - 0.5f))) ||
			            qbi::fabs (E (w)->vr_hold_err) > 1.0f;
			bi::sprintf (QS ("the pull counts (%.1f, %.1f)"), E (w)->vr_stick_slide, E (w)->vr_hold_err);
			qc::VR_Test_Check (t10, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("vr_slowmo 1\n"));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	qc::VR_EE_Verdict ();
}

// vr_embed_edge_test.qc:530
void VR_EE_Scene ()
{
	QCPP_FN (VR_EE_Scene);
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	if (G->vr_et_s < 10.0f)
	{
		qc::VR_EE_Stab (G->vr_ee_mode == 14.0f ? 4.19999981f : 6.5f, t);
		return;
	}
	if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f)
	{
		if (G->vr_ee_mode == 17.0f)
		{
			bi::localcmd (QS ("-grabmain\n"));
		}
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((G->vr_et_s == 11.0f) && (t > 0.200000003f))
	{
		// bprint(sprintf("embedsave: blade %s, hands %g, body down %g, spring %g\n", vr_et_w.netname, vr_et_w.vr_hold_hands, vr_et_m.vr_knockdown, ragdolltug(vr_et_m, p,
		float t90 = qc::ragdolltug (G->vr_et_m, Ent (p), 1.0f, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::bprint (bi::sprintf (QS ("embedsave: blade %s, hands %g, body down %g, spring %g\n"),
		                         E (G->vr_et_w)->netname.bits (),
		                         E (G->vr_et_w)->vr_hold_hands,
		                         E (G->vr_et_m)->vr_knockdown,
		                         t90));
		bi::bprint (QS ("embedsave: ready\n"));
		// (player11: the script's own alias, to save and load: a script waiting for the line above holds up the test's
		// commands too, its grip never closed: alias embed_ready "save x;wait10;load x;wait60;vr_embed_test 15")
		bi::localcmd (Str::engine ("embed_ready\n"));
		G->vr_et_on = 0.0f;
	}
}

// vr_embed_edge_test.qc:555
void VR_EE_After (Ent self)
{
	QCPP_FN (VR_EE_After);
	float t6;
	int p = self.ofs ();
	float h = qk::cVR_MainHand;
	float t = G->time - G->vr_et_t0;
	int w = qc::VR_EH_Blade (self).ofs ();
	if (G->vr_et_s == 0.0f)
	{
		G->vr_et_w = G->world;
		int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		while (frame.turn () && e)
		{
			if (qc::VR_AxeStick_IsStuck (Ent (e)) != 0.0f)
			{
				G->vr_et_w = Ent (e);
			}
			e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
		}
		qc::VR_Test_Check (float ((G->vr_et_w != G->world) && qc::VR_AxeStick_InMonster (G->vr_et_w)),
		                   QS ("the blade's still in the body"));
		if (G->vr_et_w == G->world)
		{
			qc::VR_EE_Verdict ();
			return;
		}
		// bprint(sprintf("embedafter: mode %g: hands %g, the hand's kind %g, body down %g, stagger %g, spring %g, holds %g\n", vr_ee_mode, vr_et_w.vr_hold_hands, VR_Hand_
		float ternary = h == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
		float t0 = qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::bprint (
		    bi::sprintf (QS ("embedafter: mode %g: hands %g, the hand's kind %g, body down %g, stagger %g, spring %g, holds %g\n"),
		                 G->vr_ee_mode,
		                 E (G->vr_et_w)->vr_hold_hands,
		                 ternary,
		                 E (G->vr_et_m)->vr_knockdown,
		                 E (G->vr_et_m)->vr_kd_stagger,
		                 t0,
		                 (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))));
		if (G->vr_ee_mode == 17.0f)
		{
			qc::VR_Test_Check (float (!qc::VR_Embed_Held (G->vr_et_w) && qc::VR_Hand_Free (Ent (p), h, 0.0f)),
			                   QS ("left: no hand on it"));
			G->vr_eh_end = E (G->vr_et_w)->origin;
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			G->vr_et_v2 = 0.0f;
			qc::VR_ET_To (1.0f);
			return;
		}
		qc::VR_Test_Check (float ((w == G->vr_et_w.ofs ()) && qc::VR_Hand_HeldOff (Ent (p), h)),
		                   QS ("the hand's on it still"));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.100000001f) &&
	    (qbi::vlen (((self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand))) -
	                E (G->vr_et_w)->origin) > 2.0f) &&
	    (G->vr_et_v2 < 10.0f))
	{
		G->vr_eh_end = (G->vr_eh_end + E (G->vr_et_w)->origin) -
		               ((self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand)));
		qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
		G->vr_et_v2 = G->vr_et_v2 + 1.0f;
		G->vr_et_t0 = G->time;
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.100000001f))
	{
		bi::localcmd (QS ("+grabmain\n"));
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && ((w != G->world.ofs ()) || (t > 0.5f)))
	{
		t6 = w == G->vr_et_w.ofs ();
		float ternary_77505 = h == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
		glm::vec3 v10 = (self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand));
		F (OFS_RETURN) = qbi::vlen (v10 - E (G->vr_et_w)->origin);
		bi::sprintf (QS ("a grip takes it again (kind %g, %.1f from it)"), ternary_77505, F (OFS_RETURN));
		qc::VR_Test_Check (t6, Str (QI (F (OFS_RETURN))));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > 0.300000012f))
	{
		if ((G->vr_ee_mode == 16.0f) && (w != G->world.ofs ()))
		{
			// VR_Test_Check(vr_et_m.vr_knockdown == 0 || ragdolltug(vr_et_m, p, h, 1) >= 0, sprintf("a spring on it again, if it's a ragdoll still (%g, %g)", vr_et_m.vr_knock
			t6 = E (G->vr_et_m)->vr_knockdown == 0.0f ||
			     qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f;
			F (OFS_RETURN) = qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (QS ("a spring on it again, if it's a ragdoll still (%g, %g)"),
			             E (G->vr_et_m)->vr_knockdown,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t6, Str (QI (F (OFS_RETURN))));
		}
		if (w != G->world.ofs ())
		{
			G->vr_et_at = (self->handpos * float (h != qk::cVR_OffHand)) +
			              (self->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (w)->vr_stick_dir * 60.0f), 1.60000002f);
		}
		qc::VR_ET_To (5.0f);
		return;
	}
	if ((G->vr_et_s == 5.0f) && ((w == G->world.ofs ()) || (t > 5.0f)))
	{
		qc::VR_EE_InHand (self, QS ("pulled after the load"));
		qc::VR_EE_Verdict ();
	}
}

// vr_embed_edge_test.qc:630
void VR_EE_Heavy ()
{
	QCPP_FN (VR_EE_Heavy);
	float t0;
	int p = G->self.ofs ();
	float h = qk::cVR_MainHand;
	float t = G->time - G->vr_et_t0;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int m = G->vr_et_m.ofs ();
	if ((G->vr_et_s == 0.0f) && (G->vr_ee_target == G->world))
	{
		int best = G->world.ofs ();
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			// if((e.flags & FL_MONSTER) && e.health > 0 && (e.classname == "monster_ogre" || e.classname == "monster_shambler" || e.classname == "monster_boss" || e.classname
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			float t1 = (t0 != 0.0f) && (E (e)->health > 0.0f);
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = QCPP_SEQ (E (e)->classname, QS ("monster_ogre")) ||
				     QCPP_SEQ (E (e)->classname, QS ("monster_shambler")) ||
				     QCPP_SEQ (E (e)->classname, QS ("monster_boss")) ||
				     QCPP_SEQ (E (e)->classname, QS ("monster_shalrath")) ||
				     QCPP_SEQ (E (e)->classname, QS ("monster_demon1"));
			}
			if (t0 && t1)
			{
				t0 = best == G->world.ofs ();
				if (!QI (t0))
				{
					t1 = qbi::vlen (E (e)->origin - E (p)->origin);
					t1 = t1 < qbi::vlen (E (best)->origin - E (p)->origin);
				}
				if (t0 || t1)
				{
					best = e;
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		qc::VR_Test_Check (float (best != G->world.ofs ()), QS ("the map has one"));
		if (best == G->world.ofs ())
		{
			qc::VR_EE_Verdict ();
			return;
		}
		G->vr_ee_target = Ent (best);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (best)->angles.y);
		G->vr_eh_home = E (best)->origin + (G->v_forward * 64.0f);
		G->vr_eh_home.z = ((E (best)->origin.z + E (best)->mins.z) - E (p)->mins.z) + 1.0f;
		// bprint(sprintf("embedheavy: %s (%g health), hold %.2f, light %g, from %v at %v\n", best.classname, best.health, VR_FoeGrab_Strength(best, 0, 0), VR_Embed_Light(
		t0 = qc::VR_FoeGrab_Strength (Ent (best), 0.0f, 0.0f);
		F (OFS_RETURN) = qc::VR_Embed_Light (Ent (best));
		bi::bprint (bi::sprintf (QS ("embedheavy: %s (%g health), hold %.2f, light %g, from %v at %v\n"),
		                         E (best)->classname.bits (),
		                         E (best)->health,
		                         t0,
		                         F (OFS_RETURN),
		                         G->vr_eh_home,
		                         E (best)->origin));
	}
	if ((m != G->world.ofs ()) && (E (m)->health > 0.0f))
	{
		QSETF (m, fld::nextthink, 301177, G->time + 0.5f);
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (G->vr_et_s < 10.0f)
	{
		qc::VR_EE_Stab (9.0f, t);
		if (!(G->vr_et_s == 10.0f))
		{
			return;
		}
		t0 = !qc::VR_Embed_Light (G->vr_et_m);
		bi::sprintf (QS ("%s: not light"), E (G->vr_et_m)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = !E (G->vr_et_m)->vr_knockdown;
		bi::sprintf (QS ("%s: a very strong stab doesn't stagger it"), E (G->vr_et_m)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		return;
	}
	if ((G->vr_et_s == 10.0f) && ((w == G->world.ofs ()) || (E (w)->vr_stick_goal == 0.0f)))
	{
		G->vr_et_at = E (m)->origin;
		G->vr_em_share = 1.0f;
		qc::VR_EM_Walk (game::self (), G->vr_eh_fw * -1.0f);
		qc::VR_ET_To (11.0f);
		return;
	}
	if (G->vr_et_s == 11.0f)
	{
		G->vr_em_share = qbi::min_ (G->vr_em_share, E (p)->vr_heavy_move);
		if ((w == G->world.ofs ()) || (t > 3.0f))
		{
			qc::VR_EM_Walk (game::self (), glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("%s: walking off, it comes out into the hand (%.2f s, holds %g)", m.classname, t, VRGetEn
			t0 = w == G->world.ofs () &&
			     ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
			bi::sprintf (QS ("%s: walking off, it comes out into the hand (%.2f s, holds %g)"),
			             E (m)->classname.bits (),
			             t,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * float (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qbi::vlen (E (m)->origin - G->vr_et_at) < 1.0f;
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->vr_et_at);
			bi::sprintf (QS ("%s: never dragged (%.1f units)"), E (m)->classname.bits (), F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = !E (m)->vr_knockdown &&
			     (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f);
			bi::sprintf (QS ("%s: no ragdoll, no hold"), E (m)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = G->vr_em_share < 0.400000006f;
			bi::sprintf (QS ("%s: you slowed while it held (%.2f)"), E (m)->classname.bits (), G->vr_em_share);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_Verdict ();
		}
	}
}

// vr_embed_edge_test.qc:699
float VR_EE_Frame (Ent)
{
	QCPP_FN (VR_EE_Frame);
	if (G->vr_et_on == 13.0f)
	{
		if ((G->time - G->vr_et_t0) > qk::VR_ET_GIVEUP)
		{
			bi::sprintf (QS ("timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			bi::cvar_set (QS ("vr_embed"), QS ("1"));
			qc::VR_EE_NextCase (game::self ());
		}
		qc::VR_EE_Step ();
		return 1.0f;
	}
	if (G->vr_et_on == 14.0f)
	{
		qc::VR_EE_Scene ();
		return 1.0f;
	}
	if (G->vr_et_on == 15.0f)
	{
		qc::VR_EE_After (game::self ());
		return 1.0f;
	}
	if (G->vr_et_on == 19.0f)
	{
		if ((G->time - G->vr_et_t0) > qk::VR_ET_GIVEUP)
		{
			bi::sprintf (QS ("timed out: state %g"), G->vr_et_s);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_Verdict ();
			return 1.0f;
		}
		qc::VR_EE_Heavy ();
		return 1.0f;
	}
	return 0.0f;
}

// vr_embed_edge_test.qc:737
void VR_EE_Ask (float ask)
{
	QCPP_FN (VR_EE_Ask);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	G->vr_eh_home = E (p)->origin;
	// vr_ee_offhome = VRGetEntHandPos(p, cVR_OffHand);
	G->vr_ee_offhome = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	G->vr_ee_target = G->world;
	G->vr_eh_down = 0.0f;
	G->vr_et_case = 0.0f;
	G->vr_ee_blades0 = 0.0f;
	qc::VR_ET_To (0.0f);
	if (ask == 13.0f)
	{
		qc::VR_Test_BeginFlags (QS ("embededge"), qk::VR_TEST_LOUD);
		// (a blow's own chances: what's looked at is the blade's)
		bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
		bi::cvar_set (QS ("vr_kdtrig"), QS ("0"));
		bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
		G->vr_et_on = 13.0f;
		G->vr_ee_blades0 = qc::VR_EE_Blades ();
		return;
	}
	if ((ask == 14.0f) || (ask == 16.0f) || (ask == 17.0f))
	{
		bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
		bi::cvar_set (QS ("vr_kdtrig"), QS ("0"));
		bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
		if (ask != 14.0f)
		{
			bi::localcmd (QS ("tune vr_embed_stagger_sword 4\n"));
		}
		G->vr_ee_mode = ask;
		G->vr_et_on = 14.0f;
		return;
	}
	if (ask == 15.0f)
	{
		qc::VR_Test_BeginFlags (QS ("embedafter"), qk::VR_TEST_LOUD);
		G->vr_et_on = 15.0f;
		return;
	}
	if ((ask == 18.0f) || (ask == 20.0f))
	{
		qc::VR_Test_BeginFlags (QS ("embedlevel"), qk::VR_TEST_LOUD);
		// float wid = VRGetEntWeapon(p, cVR_MainHand);
		float wid = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		// bprint(sprintf("embedlevel: main hand holds %g (%s), kind %g, sword %g; thrown weapons in this level: %g\n", wid, wid == WID_SWORD ? "the sword" : "not the swor
		int ternary = wid == WID_SWORD ? QS ("the sword").id () : QS ("not the sword").id ();
		float ternary_77503 = I (616) ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
		bi::find (G->world, fld::classname, QS ("thrown_weapon"));
		bi::bprint (
		    bi::sprintf (QS ("embedlevel: main hand holds %g (%s), kind %g, sword %g; thrown weapons in this level: %g\n"),
		                 wid,
		                 ternary,
		                 ternary_77503,
		                 13.0f,
		                 float (I (OFS_RETURN) != G->world.ofs ())));
		if (ask == 18.0f)
		{
			// VR_Test_Check(wid == WID_SWORD && VR_Hand_Free(p, cVR_MainHand, VR_HANDFREE_LOCKED) && !VR_Hand_HeldOff(p, cVR_MainHand), "a blade held as the level ended: in t
			qc::VR_Test_Check (float (wid == WID_SWORD &&
			                          qc::VR_Hand_Free (Ent (p), qk::cVR_MainHand, qk::VR_HANDFREE_LOCKED) &&
			                          !qc::VR_Hand_HeldOff (Ent (p), qk::cVR_MainHand)),
			                   QS ("a blade held as the level ended: in the hand in the next"));
		}
		qc::VR_Test_Verdict ();
		return;
	}
	if (ask == 19.0f)
	{
		qc::VR_Test_BeginFlags (QS ("embedheavy"), qk::VR_TEST_LOUD);
		bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
		bi::cvar_set (QS ("vr_kdtrig"), QS ("0"));
		bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
		G->vr_et_on = 19.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
