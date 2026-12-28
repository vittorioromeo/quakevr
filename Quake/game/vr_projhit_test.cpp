// vr_projhit_test.cpp -- the game code of QuakeC's vr_projhit_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/ad_ai.h"
#include "decls/combat.h"
#include "decls/rogue.h"
#include "decls/vr_ad.h"
#include "decls/weapons.h"
#include "gview/vr_projhit_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ProjTest_Launch = 19764;
constexpr int VR_ProjTest_Way = 19765;
constexpr int VR_ProjTest_Report = 19766;
constexpr int VR_ProjTest_Fire = 19767;
constexpr int AD_ProjHitTest = 19768;
constexpr int SUB_Null = 879;
constexpr int monster_army = 6104;
constexpr int VR_ADGun_PlasmaTouch = 19626;
constexpr int VR_ADGun_BoltTouch = 19628;
constexpr int AD_ShotsPain = 19758;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm damage {61478}; // "damage"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm limbs_g_moved_2f_gib_g {70984}; // " limbs %g moved %.2f gib %g proj-path %g\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm projhit_kind_g_case_g_no {70985}; // "projhit: kind %g case %g: no clear way to the part: FAIL\n"
constexpr game::StrImm projhit_kind_g_no_such_projectile {70979}; // "projhit: kind %g: no such projectile\n"
constexpr game::StrImm projhit_kind_g_s_case_g {70983}; // "projhit: kind %g (%s) case %g: health %g headless %g"
constexpr game::StrImm projhit_knocked_down_g_nl {70986}; // "projhit: knocked down %g\n"
constexpr game::StrImm vr_corpse_nogib {51768}; // "vr_corpse_nogib"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_projhit_test.qc:24
Ent VR_ProjTest_Launch (Ent self, float xKind, glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Launch);
	float ternary, ternary_77510;
	int m = G->world.ofs ();
	float speed = 800.0f;
	if (xKind == 5.0f)
	{
		m = qc::HIP_LaunchLaser (self, from, dir, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f).ofs ();
	}
	else
	{
		if ((xKind == 6.0f) || (xKind == 8.0f) || (xKind == 11.0f))
		{
			if (xKind == 6.0f)
			{
				ternary = qk::ad_CT_PROJ_BOLT1;
			}
			else
			{
				if (xKind == 8.0f)
				{
					ternary_77510 = qk::ad_CT_PROJ_NG;
				}
				else
				{
					ternary_77510 = qk::ad_CT_PROJ_LASER;
				}
				ternary = ternary_77510;
			}
			float t = ternary;
			qc::ad_launch_projectile (self, from, dir, t, speed);
			m = G->ad_newmis.ofs ();
			if (xKind == 6.0f)
			{
				Ent (m).set (&qfields::touch, game::Fn (fnum::VR_ADGun_BoltTouch));
				Ent (m).set (&qfields::vr_adgun_wid, WID_ADCROSSBOW);
				Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (WID_ADCROSSBOW, qstr::damage));
			}
		}
		else
		{
			switch (qcpp_case (xKind))
			{
				case 7:
					// (the plasma soldier's dropped rifle's: VR_ADGun_FirePlasma)
					qc::ad_launch_plasma (self, from, dir, qk::ad_CT_MONARMYPLASMA, speed);
					m = G->ad_newmis.ofs ();
					Ent (m).set (&qfields::touch, game::Fn (fnum::VR_ADGun_PlasmaTouch));
					Ent (m).set (&qfields::vr_adgun_wid, WID_ADPLASMA);
					Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (WID_ADPLASMA, qstr::damage));
					Ent (m).set (&qfields::vr_adgun_splash, 0.0f);
					break;
				case 9:
					m = qc::launch_lava_spike (self, from, dir).ofs ();
					break;
				case 12:
					m = qc::launch_plasma (self, from, dir).ofs ();
					break;
			}
		}
	}
	if (m == G->world.ofs ())
	{
		bi::bprint (bi::sprintf (qstr::projhit_kind_g_no_such_projectile, xKind));
		return G->world;
	}
	bi::setorigin (Ent (m), from);
	glm::vec3 v0 = dir * qbi::max_ (speed, qbi::vlen (E (m)->velocity));
	Ent (m).set (&qfields::velocity, v0);
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	return Ent (m);
}

// vr_projhit_test.qc:77
float VR_ProjTest_Way (Ent g_, glm::vec3 xAt, float xPart, float xDist, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Way);
	float t1 = F (86936); // (read before written on a path: the VM's slot)
	float elevation = 0.0f;
	while (frame.turn () && (elevation < 3.0f))
	{
		float angle = 0.0f;
		while (frame.turn () && (angle < 16.0f))
		{
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * angle) * 22.5f);
			glm::vec3 trial = xAt +
			                  (qbi::normalize (G->v_forward + (glm::vec3 (0.0f, 0.0f, 0.600000024f) * elevation)) * xDist);
			glm::vec3 flight = qbi::normalize (xAt - trial);
			// traceline(trial, xAt + flight * 8, MOVE_HITMODEL | MOVE_HITGIBS, p);
			bi::traceline (trial, xAt + (flight * 8.0f), 768.0f, p);
			if ((G->trace_ent != g_) || G->trace_startsolid)
			{
			}
			else
			{
				float head = qc::VR_Decap_OnHead (g_, G->trace_endpos, flight);
				float limb = qc::VR_Limb_At (g_, G->trace_endpos);
				bool t0 = (xPart == 0.0f) && head;
				if (!t0)
				{
					t1 = (xPart > 0.0f) && (limb == xPart) && (!head);
				}
				t0 = t0 || t1;
				if (!t0)
				{
					t1 = (xPart < 0.0f) && (!head) && (limb < 0.0f);
				}
				if (t0 || t1)
				{
					G->vr_projtest_from = trial;
					G->vr_projtest_dir = flight;
					return 1.0f;
				}
			}
			angle = angle + 1.0f;
		}
		elevation = elevation + 1.0f;
	}
	return 0.0f;
}

// vr_projhit_test.qc:104
void VR_ProjTest_Report (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Report);
	int g_ = G->vr_projtest_g.ofs ();
	bi::limbplace (Ent (g_), 1.0f, 3.0f);
	float moved = qbi::vlen (QV (OFS_RETURN) - G->vr_projtest_mark);
	bi::bprint (bi::sprintf (qstr::projhit_kind_g_s_case_g,
	                         self->weapon,
	                         self->netname.bits (),
	                         self->count,
	                         E (g_)->health,
	                         E (g_)->vr_headless));
	float t0 = (float)((int)bi::ragdolllimbs (Ent (g_), 2.0f) & (int)2047.0f);
	bi::bprint (
	    bi::sprintf (qstr::limbs_g_moved_2f_gib_g, t0, moved, E (g_)->vr_gib, G->vr_proj_hits - G->vr_projtest_hits0));
	bi::remove (self);
}

// vr_projhit_test.qc:115
void VR_ProjTest_Fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Fire);
	float ternary, ternary_77504, ternary_77508;
	glm::vec3 at;
	int report = G->self.ofs ();
	int p = E (G->self)->owner.ofs ();
	int g_ = G->vr_projtest_g.ofs ();
	if (E (report)->count == 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (E (report)->count == 1.0f)
		{
			ternary_77504 = 5.0f;
		}
		else
		{
			ternary_77504 = -1.0f;
		}
		ternary = ternary_77504;
	}
	float part = ternary;
	if (E (report)->count == 0.0f)
	{
		qc::VR_Decap_HeadZone (Ent (g_));
		bi::makevectors (E (g_)->angles);
		glm::vec3 v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	else
	{
		if (part > 0.0f)
		{
			ternary_77508 = part;
		}
		else
		{
			ternary_77508 = 1.0f;
		}
		at = bi::limbplace (Ent (g_), ternary_77508, 3.0f);
	}
	G->self = Ent (p);
	if (!QI (qc::VR_ProjTest_Way (Ent (g_), at, part, 48.0f, Ent (p))))
	{
		bi::bprint (bi::sprintf (qstr::projhit_kind_g_case_g_no, E (report)->weapon, E (report)->count));
		G->self = Ent (report);
		bi::remove (Ent (report));
		return;
	}
	G->vr_projtest_mark = bi::limbplace (Ent (g_), 1.0f, 3.0f);
	G->vr_projtest_hits0 = G->vr_proj_hits;
	G->vr_projtest_m = qc::VR_Test_FireFrom (E (report)->weapon, G->vr_projtest_from, G->vr_projtest_dir);
	Ent (report).set (&qfields::netname, E (G->vr_projtest_m)->classname);
	G->self = Ent (report);
	Ent (report).set (&qfields::think, game::Fn (fnum::VR_ProjTest_Report));
	Ent (report).set (&qfields::nextthink, G->time + 0.600000024f);
}

// vr_projhit_test.qc:147
void AD_ProjHitTest (float, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ProjHitTest);
	float kind = qbi::cvar_hget (G->cvarh_scratch1);
	float scenario = qbi::cvar_hget (G->cvarh_scratch2);
	int os = G->self.ofs ();
	if ((G->vr_projtest_g != G->world) && !E (G->vr_projtest_g)->vr_gib &&
	    QCPP_SEQ (E (G->vr_projtest_g)->classname, qstr::monster_army))
	{
		// (the last case's body out of the way)
		qc::VR_Knockdown_RemoveBody (G->vr_projtest_g);
	}
	G->self = p;
	bi::makevectors (E (p)->angles);
	int g_ = qc::AD_TestSpawn (qstr::monster_army,
	                           game::Fn (fnum::monster_army),
	                           (E (p)->origin + (G->v_forward * 160.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f))
	             .ofs ();
	G->self = Ent (os);
	if (QI (QCPP_SNE (E (g_)->mdl, qstr::empty)))
	{
		bi::setmodel (Ent (g_), E (g_)->mdl);
	}
	bi::setsize (Ent (g_), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	Ent (g_).set (&qfields::flags, (float)((int)(float)((int)E (g_)->flags | (int)qk::FL_MONSTER) | (int)qk::FL_ONGROUND));
	Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::frame, 0.0f);
	Ent (g_).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_STEP);
	Ent (g_).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (g_).set (&qfields::nextthink2, 0.0f);
	Ent (g_).set (&qfields::think2, game::Fn (fnum::SUB_Null));
	bi::setorigin (Ent (g_), E (g_)->origin);
	Ent (g_).set (&qfields::health, scenario == 0.0f ? 1.0f : 100.0f);
	Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
	Ent (g_).set (&qfields::nextthink, -1.0f);
	Ent (g_).set (&qfields::th_pain, game::Fn (fnum::AD_ShotsPain));
	G->vr_projtest_g = Ent (g_);
	float wait = 0.100000001f;
	// (the push's corpse kept whole: its motion measured)
	bi::cvar_set (qstr::vr_corpse_nogib, Str (scenario == 2.0f ? qstr::n1.id () : qstr::n0.id ()));
	if ((scenario == 1.0f) || (scenario == 2.0f))
	{
		// (a corpse: a ragdoll in a moment)
		qc::T_Damage (Ent (g_), Ent (g_), p, E (g_)->health + 1.0f);
		wait = 2.5f;
	}
	else if (scenario == 3.0f)
	{
		G->self = p;
		float t0 = bi::canragdoll (Ent (g_));
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Knockdown_Start (Ent (g_));
		}
		float down = t0 && F (OFS_RETURN);
		G->self = Ent (os);
		bi::bprint (bi::sprintf (qstr::projhit_knocked_down_g_nl, down));
		wait = 1.0f;
	}
	int r = bi::spawn ().ofs ();
	Ent (r).set (&qfields::owner, p);
	Ent (r).set (&qfields::weapon, kind);
	Ent (r).set (&qfields::count, scenario);
	Ent (r).set (&qfields::think, game::Fn (fnum::VR_ProjTest_Fire));
	Ent (r).set (&qfields::nextthink, G->time + wait);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
