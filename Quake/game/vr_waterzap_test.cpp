// vr_waterzap_test.cpp -- the game code of QuakeC's vr_waterzap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_embed.h" // (VR_EH_HandTo)
#include "decls/vr_util.h"
#include "gview/vr_waterzap_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
// Mjolnir's blow in the mock headset: the hand drawn back, then driven forward into the knight as an arm does it, the
// hammer upright, its head leading (vr_mock_swing's quick wave round the shoulder comes too short a way for a blow:
// VR_Melee_CameFar, VR_Melee_WristMoved).
constexpr float drawBackFrame = 28.0f; // the hand goes back here; the knight's place is found until then
constexpr float drawBack = 36.0f; // units
constexpr float blowReach = 46.0f; // units forward from there: past where it was, into him
constexpr float blowTime = 0.2f; // s: it lands at about 10 m/s, a hard swing
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_waterzap_test.qc:39
float VR_WZ_WaterAt (glm::vec3 xAt)
{
	QCPP_FN (VR_WZ_WaterAt);
	return qc::VR_Liquid_Is (bi::pointcontents (xAt - glm::vec3 (0.0f, 0.0f, 8.0f))) &&
	       (bi::pointcontents (xAt + glm::vec3 (0.0f, 0.0f, 8.0f)) == qk::CONTENT_EMPTY);
}

// vr_waterzap_test.qc:45
float VR_WZ_Stretch (glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_FN (VR_WZ_Stretch);
	float d = 32.f;
	while (frame.turn () && d <= qk::VR_WZ_REACH && qc::VR_WZ_WaterAt (xAt + xDir * d))
		d += 32.f;
	return d - 32.f;
}

// vr_waterzap_test.qc:55
glm::vec3 VR_WZ_Dir (float xYaw)
{
	const FnFrame frame (fnum::VR_WZ_Dir);
	return {xYaw == 0.f ? 1.f : xYaw == 180.f ? -1.f : 0.f, xYaw == 90.f ? 1.f : xYaw == 270.f ? -1.f : 0.f, 0.f};
}

static glm::vec3 casterAt (glm::vec3 surface, glm::vec3 dir)
{
	return surface + dir * 150.f + glm::vec3 (0.f, 0.f, 110.f);
}

// vr_waterzap_test.qc:65
float VR_WZ_FindWater ()
{
	QCPP_FN (VR_WZ_FindWater);
	float best = -1.f;
	const glm::vec3 dx (96.f, 0.f, 0.f), dy (0.f, 96.f, 0.f);
	for (float x = -4032.f; frame.turn () && x <= 4032.f; x += 64.f)
	{
		for (float y = -4032.f; frame.turn () && y <= 4032.f; y += 64.f)
		{
			const glm::vec3 top (x, y, 4032.f);
			const glm::vec3 at = bi::liquidentry (top, top - glm::vec3 (0.f, 0.f, 8064.f));
			if (qveq (at, top) || !qc::VR_WZ_WaterAt (at) || !qc::VR_WZ_WaterAt (at + dx) ||
			    !qc::VR_WZ_WaterAt (at - dx) || !qc::VR_WZ_WaterAt (at + dy) || !qc::VR_WZ_WaterAt (at - dy))
				continue;

			bi::traceline (at, at + glm::vec3 (0.f, 0.f, 170.f), 1.f, G->world);
			if (G->trace_fraction != 1.f)
				continue;
			for (float yaw = 0.f; yaw < 360.f; yaw += 90.f)
			{
				const glm::vec3 dir = qc::VR_WZ_Dir (yaw);
				const float along = qc::VR_WZ_Stretch (at, dir);
				if (along <= best)
					continue;
				if (G->vr_wz_case == 4.f)
				{
					// An overhang can block CastLightning even with open water directly below it (E1M1).
					// VR_AI_Lightning traces from the muzzle to an endpoint relative to the caster's feet.
					const glm::vec3 caster = casterAt (at, dir);
					const glm::vec3 from = caster + glm::vec3 (0.f, 0.f, 40.f);
					bi::traceline (from, caster + qbi::normalize (at - from) * 600.f, 1.f, G->world);
					if (G->trace_startsolid || G->trace_endpos.z >= at.z)
						continue;
				}
				best = along;
				G->vr_wz_surface = at;
				G->vr_wz_yaw = yaw;
			}
		}
	}
	return best >= 96.f;
}

// vr_waterzap_test.qc:102
float VR_WZ_Pitch (float xCase)
{
	const FnFrame frame (fnum::VR_WZ_Pitch);
	if (xCase == 1.0f)
	{
		return 55.0f;
	}
	if (xCase == 2.0f)
	{
		return 14.0f;
	}
	if (xCase == 3.0f)
	{
		return 0.0f;
	}
	return 30.0f;
}

// vr_waterzap_test.qc:110
void VR_WaterZap_TestFrame ()
{
	QCPP_FN (VR_WaterZap_TestFrame);
	float t0;
	int ternary;
	glm::vec3 ahead, head;
	float ask = qvr::vr_waterzap_test.value;
	if (ask != 0.0f)
	{
		bi::cvar_set (QS ("vr_waterzap_test"), QS ("0"));
		G->vr_wz_case = ask;
		if (!QI (qc::VR_WZ_FindWater ()))
		{
			G->vr_wz_case = 0.f;
			bi::bprint (QS ("waterzap: no open water on this map: the screenshot's taken\n"));
			return;
		}
		G->vr_wz_frame = 0.0f;
		G->vr_wz_lit = 0.0f;
		G->vr_wz_shot = 0.0f;
		G->vr_wz_eye = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 80.0f);
		if (ask == 3.0f)
		{
			G->vr_wz_eye = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 50.0f);
		}
		if (ask == 4.0f)
		{
			G->vr_wz_eye = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 6.0f);
		}
		bi::bprint (bi::sprintf (QS ("waterzap: case %g: the surface at %v, looking along yaw %g\n"),
		                         ask,
		                         G->vr_wz_surface,
		                         G->vr_wz_yaw));
		// (a weapon stays in the mock's hand, not gripping)
		bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
		t0 = qc::VR_WZ_Pitch (ask);
		bi::localcmd (bi::sprintf (QS ("vr_mock_look %g 0\nvr_mock_hand main 0.2 1.2 -0.4 %g 0 0\n"),
		                           t0,
		                           70.0f - qc::VR_WZ_Pitch (ask)));
	}
	if (!QI (G->vr_wz_case))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	G->vr_wz_frame = G->vr_wz_frame + 1.0f;
	Ent (p).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	if (G->vr_wz_frame == qk::VR_WZ_FRAME_FIRE)
	{
		G->vr_wz_drawn = bi::watershockdrawn ();
	}
	float t4 = !G->vr_wz_lit;
	t0 = (G->vr_wz_frame > qk::VR_WZ_FRAME_FIRE) && t4;
	if (QI (t0))
	{
		bi::watershockdrawn ();
		t4 = F (OFS_RETURN) > G->vr_wz_drawn;
	}
	if (t0 && t4)
	{
		G->vr_wz_lit = G->vr_wz_frame;
		if (G->vr_wz_case == 3.0f)
		{
			glm::vec3 v0 = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 150.0f);
			G->vr_wz_eye = v0 - (qc::VR_WZ_Dir (G->vr_wz_yaw) * 90.0f);
			bi::localcmd (QS ("vr_mock_look 35 0\n"));
		}
		else if (G->vr_wz_case == 4.f)
		{
			// The bolt can fill the camera when it passes through the player. After it conducts,
			// pull back for the picture of the water surface, as for the hammer above.
			G->vr_wz_eye = G->vr_wz_surface + glm::vec3 (0.f, 0.f, 48.f) - qc::VR_WZ_Dir (G->vr_wz_yaw) * 64.f;
		}
		// if(!vr_wz_shot && (vr_wz_lit ? vr_wz_frame >= vr_wz_lit + VR_WZ_FRAME_LIT : vr_wz_frame >= VR_WZ_FRAME_FIRE + VR_WZ_FRAME_GIVEUP))
	}
	t0 = !G->vr_wz_shot;
	if (QI (t0))
	{
		ternary = G->vr_wz_lit != 0.0f ? QI (G->vr_wz_frame >= (G->vr_wz_lit + qk::VR_WZ_FRAME_LIT))
		                               : QI (G->vr_wz_frame >= 160.0f);
	}
	if (t0 && QF (ternary))
	{
		G->vr_wz_shot = G->vr_wz_frame;
		bi::localcmd (QS ("screenshot\n"));
	}
	bi::setorigin (Ent (p), G->vr_wz_eye - E (p)->view_ofs);
	glm::vec3 look = glm::vec3 (0.0f, 0.0f, 0.0f);
	look.x = (G->vr_wz_case == 3.0f) && G->vr_wz_lit ? 35.0f : qc::VR_WZ_Pitch (G->vr_wz_case);
	look.y = G->vr_wz_yaw;
	Ent (p).set (&qfields::angles, look);
	Ent (p).set (&qfields::v_angle, look);
	Ent (p).set (&qfields::fixangle, 1.0f);
	if (G->vr_wz_frame == qk::VR_WZ_FRAME_GIVE)
	{
		bi::localcmd (QS ("impulse 9\n"));
	}
	else if (G->vr_wz_frame == qk::VR_WZ_FRAME_HAND)
	{
		bi::localcmd (Str (G->vr_wz_case == 3.0f ? QS ("impulse 153\n").id () : QS ("impulse 161\n").id ()));
		// else if(vr_wz_frame == VR_WZ_FRAME_HAND + 6 && vr_wz_case == 3)
	}
	else if ((G->vr_wz_frame == 14.0f) && (G->vr_wz_case == 3.0f))
	{
		bi::localcmd (QS ("impulse 241\n"));
	}
	else if ((G->vr_wz_frame == drawBackFrame) && (G->vr_wz_case == 3.0f))
	{
		qc::VR_EH_HandTo (E (p)->handpos - (qc::VR_WZ_Dir (G->vr_wz_yaw) * drawBack), 0.0f);
	}
	else if ((G->vr_wz_frame == qk::VR_WZ_FRAME_FIRE) && (G->vr_wz_case == 3.0f))
	{
		// (the trigger: flat-screen's blow)
		bi::localcmd (QS ("+attack\n"));
		qc::VR_EH_HandTo (E (p)->handpos + (qc::VR_WZ_Dir (G->vr_wz_yaw) * blowReach), blowTime);
	}
	else if ((G->vr_wz_frame == qk::VR_WZ_FRAME_FIRE) && (G->vr_wz_case != 4.0f))
	{
		bi::localcmd (QS ("+attack\n"));
	}
	else
	{
		if (G->vr_wz_shot && (G->vr_wz_shot != 0.0f) && (G->vr_wz_frame == (G->vr_wz_shot + qk::VR_WZ_FRAME_END)))
		{
			bi::localcmd (QS ("-attack\n"));
			bi::bprint (bi::sprintf (QS ("waterzap: %g: the screenshot's taken\n"), G->vr_wz_case));
			G->vr_wz_case = 0.0f;
		}
		// if(vr_wz_case == 3 && vr_wz_frame > VR_WZ_FRAME_HAND + 6)
	}
	if ((G->vr_wz_case == 3.0f) && (G->vr_wz_frame > 14.0f))
	{
		// (the knight impulse 241 made, by its name: the maps' own grunts come first among the monsters)
		int m = bi::find (G->world, fld::classname, QS ("monster_knight")).ofs ();
		if (m)
		{
			Ent (m).set (&qfields::movetype, qk::MOVETYPE_NONE);
			Ent (m).set (&qfields::health, 5000.0f);
			// (DAMAGE_AIM: his start's own think gives it, held off below; without it no VR blow strikes him)
			Ent (m).set (&qfields::takedamage, 2.0f);
			Ent (m).set (&qfields::nextthink, G->time + 1.0f);
			// (his place, until the hand goes back)
			if (G->vr_wz_frame < drawBackFrame)
			{
				{
					const SelfScope selfScope {Ent (p)};
					ahead = qc::VRGetWeaponFireRotFwd (game::self (), qk::cVR_MainHand);
					// vector head = VRGetMuzzlePos(cVR_MainHand);
					head = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
				}
				ahead.z = 0.0f;
				G->vr_wz_knight = (head + (qbi::normalize (ahead) * 14.0f)) - glm::vec3 (0.0f, 0.0f, 12.0f);
			}
			bi::setorigin (Ent (m), G->vr_wz_knight);
		}
	}
	if ((G->vr_wz_case == 4.0f) && (G->vr_wz_frame >= qk::VR_WZ_FRAME_FIRE) && !G->vr_wz_lit && !G->vr_wz_shot)
	{
		if (G->vr_wz_caster == G->world)
		{
			G->vr_wz_caster = Ent (bi::spawn ().ofs ());
			G->vr_wz_caster.set (&qfields::classname, QS ("monster_shambler"));
			G->vr_wz_caster.set (&qfields::flags, qk::FL_MONSTER);
			bi::setorigin (G->vr_wz_caster, casterAt (G->vr_wz_surface, qc::VR_WZ_Dir (G->vr_wz_yaw)));
			G->vr_wz_caster.set (&qfields::enemy, Ent (p));
		}
		if ((G->vr_wz_frame - qk::VR_WZ_FRAME_FIRE) == (qbi::floor ((G->vr_wz_frame - qk::VR_WZ_FRAME_FIRE) / 7.0f) * 7.0f))
		{
			const SelfScope selfScope2 (G->vr_wz_caster);
			qc::CastLightning ();
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
