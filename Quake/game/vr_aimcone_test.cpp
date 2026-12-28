// vr_aimcone_test.cpp -- the game code of QuakeC's vr_aimcone_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "gview/vr_aimcone_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AimConeTest_Place = 4793;
constexpr int VR_AimConeTest_Start = 4794;
constexpr int VR_AimCone_HoldThink = 780;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_aimcone_test.qc:25
void VR_AimConeTest_Place (Ent m, Ent p, float angle, float)
{
	QCPP_FN (VR_AimConeTest_Place);
	float t0 = bi::vectoyaw (E (p)->origin - E (m)->origin) + angle;
	bi::anglemod (t0 + E (m)->yaw_speed);
	QSETF (m, fld::angles_y, 352078, F (OFS_RETURN));
}

// vr_aimcone_test.qc:30
void VR_AimConeTest_Start (Ent p, float request)
{
	QCPP_FN (VR_AimConeTest_Start);
	float t0;
	float angle = request - (qbi::floor (request / 1000.0f) * 1000.0f);
	float dist = request >= 1000.0f ? qbi::floor (request / 1000.0f) : 300.0f;
	int best = G->world.ofs ();
	float bestd = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && (E (e)->health > 0.0f) && (E (e)->deadflag == qk::DEAD_NO) &&
		    (qbi::vlen (E (e)->origin - E (p)->origin) < bestd))
		{
			best = e;
			bestd = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (!best)
	{
		bi::bprint (QS ("aimcone: no monster: FAIL\n"));
		return;
	}
	glm::vec3 d = E (best)->origin - E (p)->origin;
	d.z = 0.0f;
	d = qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)) ? glm::vec3 (1.0f, 0.0f, 0.0f) : qbi::normalize (d);
	glm::vec3 o = E (p)->origin + (d * dist);
	o.z = E (best)->origin.z;
	bi::setorigin (Ent (best), o);
	bi::anglemod (bi::vectoyaw (-1.0f * d));
	QSETF (best, fld::angles_y, 352156, F (OFS_RETURN));
	Ent (best).set (&qfields::ideal_yaw, E (best)->angles.y);
	p.set (&qfields::health, 1000.0f);
	p.set (&qfields::armorvalue, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	{
		const SelfScope selfScope {Ent (best)};
		// AD support: AD's monsters by AD's AI
		float ad = qc::AD_TestWake (game::self (), p);
		if (!QI (ad))
		{
			game::self ().set (&qfields::enemy, p);
			qc::FoundTarget (game::self ());
		}
		// (as set: waking may turn it)
		bi::anglemod (bi::vectoyaw (-1.0f * d));
		QSETF (G->self, fld::angles_y, 352180, F (OFS_RETURN));
		if (ad != 0.0f)
		{
			F (OFS_RETURN) = qc::AD_HasMissile (G->self);
		}
		if (ad && F (OFS_RETURN))
		{
			QCALLD (E (G->self)->ad_th_missile);
		}
		else if (E (G->self)->th_missile)
		{
			QCALLD (E (G->self)->th_missile);
		}
		else
		{
			bi::bprint (bi::sprintf (QS ("aimcone: %s has no ranged attack: FAIL\n"), E (G->self)->classname.bits ()));
		}
	}
	G->vr_act_mon = Ent (best);
	G->vr_act_angle = angle;
	G->vr_act_dist = dist;
	G->vr_act_start = G->time;
	G->vr_act_shots = 0.0f;
	G->vr_act_dmg = 0.0f;
	G->vr_act_hits = 0.0f;
	G->vr_act_first_bent = -1.0f;
	G->vr_act_first_off = -1.0f;
	G->vr_act_first = -1.0f;
	G->vr_act_shottime = G->vr_aimcone_last_time;
	G->vr_act_waits0 = G->vr_aimcone_waits;
	qc::VR_AimConeTest_Place (Ent (best), p, angle, dist);
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_cone);
	float t1 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_angle);
	float t2 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_fire);
	float t90 = qbi::cvar_hget (G->cvarh_vr_enemy_aim_delay);
	bi::bprint (bi::sprintf (QS ("aimcone: start %s angle %g dist %g on %g (aim %g fire %g delay %g)\n"),
	                         E (best)->classname.bits (),
	                         angle,
	                         dist,
	                         t0,
	                         t1,
	                         t2,
	                         t90));
}

// vr_aimcone_test.qc:95
void VR_AimConeTest_Frame ()
{
	QCPP_ENTERF (4795);
	float request = qbi::cvar_hget (G->cvarh_vr_test_aimcone);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (request != 0.0f)
	{
		bi::cvar_set (QS ("vr_test_aimcone"), QS ("0"));
		if (p)
		{
			qc::VR_AimConeTest_Start (Ent (p), request);
		}
	}
	if (QCPP_ENOT (G->vr_act_mon) || QCPP_ENOT (p))
	{
		QCPP_LEAVE ();
		return;
	}
	int m = G->vr_act_mon.ofs ();
	if (G->vr_aimcone_last_time != G->vr_act_shottime)
	{
		G->vr_act_shottime = G->vr_aimcone_last_time;
		G->vr_act_shots = G->vr_act_shots + 1.0f;
		if (qbi::cvar_hget (G->cvarh_vr_enemy_aim_debug) != 0.0f)
		{
			glm::vec3 d = E (p)->origin - E (m)->origin;
			float t0 = G->time - G->vr_act_start;
			float t1 = qbi::fabs (qc::VR_AimCone_Yaw (Ent (m), d));
			bi::bprint (
			    bi::sprintf (QS ("aimcone: test shot at %.2f: he is %.0f deg off its facing now, %.0f away, its think %s\n"),
			                 t0,
			                 t1,
			                 qbi::vlen (d),
			                 E (m)->think == game::Fn (fnum::VR_AimCone_HoldThink) ? QS ("hold").id () : QS ("frame").id ()));
		}
		if (G->vr_act_first < 0.0f)
		{
			G->vr_act_first = G->time - G->vr_act_start;
			G->vr_act_first_off = G->vr_aimcone_last_off;
			G->vr_act_first_bent = G->vr_aimcone_last_bent;
		}
	}
	if (E (p)->health < 1000.0f)
	{
		G->vr_act_hits = G->vr_act_hits + 1.0f;
		G->vr_act_dmg = G->vr_act_dmg + (1000.0f - E (p)->health);
		QSETF (p, fld::health, 352312, 1000.0f);
	}
	if (((G->time - G->vr_act_start) >= 2.5f) || (E (m)->health <= 0.0f))
	{
		bi::bprint (bi::sprintf (QS ("aimcone: result %s angle %g dist %g on %g: shots %g first %.2f off %.0f"),
		                         E (m)->classname.bits (),
		                         G->vr_act_angle,
		                         G->vr_act_dist,
		                         qbi::cvar_hget (G->cvarh_vr_enemy_aim_cone),
		                         G->vr_act_shots,
		                         G->vr_act_first,
		                         G->vr_act_first_off));
		bi::bprint (bi::sprintf (QS (" bent %.0f waits %g (last %.2f s) hits %g dmg %.0f\n"),
		                         G->vr_act_first_bent,
		                         G->vr_aimcone_waits - G->vr_act_waits0,
		                         G->vr_aimcone_waits > G->vr_act_waits0 ? G->vr_aimcone_last_wait : 0.0f,
		                         G->vr_act_hits,
		                         G->vr_act_dmg));
		G->vr_act_mon = G->world;
		QCPP_LEAVE ();
		return;
	}
	qc::VR_AimConeTest_Place (Ent (m), Ent (p), G->vr_act_angle, G->vr_act_dist);
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
