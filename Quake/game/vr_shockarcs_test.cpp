// vr_shockarcs_test.cpp -- the game code of QuakeC's vr_shockarcs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_stealth.h"
#include "gview/vr_shockarcs_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SA_FindYaw = 4027;
constexpr int VR_ShockArcs_TestFrame = 4028;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm flatcrouch_nl {58728}; // "-flatcrouch\n"
constexpr game::StrImm impulse_161_nl {58716}; // "impulse 161\n"
constexpr game::StrImm impulse_9_nl {58714}; // "impulse 9\n"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm screenshot_nl_vr_shock_self_info {58727}; // "screenshot\nvr_shock_self_info\n"
constexpr game::StrImm shockarcs_case_g_looking_along_yaw {58726}; // "shockarcs: case %g: looking along yaw %g, %g down\n"
constexpr game::StrImm shockarcs_g_crouched_g_pitch_g {58729}; // "shockarcs: %g: crouched %g, pitch %g: the screenshot's ta..."
constexpr game::StrImm tune_vr_flat_crouch_drop_8 {58725}; // "tune vr_flat_crouch_drop 8\n+flatcrouch\n"
constexpr game::StrImm vr_shockarcs_test {53088}; // "vr_shockarcs_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_shockarcs_test.qc:37
float VR_SA_FindYaw (glm::vec3 xEye)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SA_FindYaw);
	float best = -1.0f;
	float bestYaw = 0.0f;
	float yaw = 0.0f;
	while (frame.turn () && (yaw < 360.0f))
	{
		glm::vec3 dir = qc::VR_WZ_Dir (yaw);
		bi::traceline (xEye, xEye - (dir * qk::VR_SA_BEHIND), 1.0f, G->world);
		if (G->trace_fraction != 1.0f)
		{
			// traceline(xEye, xEye + dir * (VR_SA_AHEAD * 4), TRUE, world);
		}
		else
		{
			bi::traceline (xEye, xEye + (dir * 384.0f), 1.0f, G->world);
			if (G->trace_fraction > best)
			{
				best = G->trace_fraction;
				bestYaw = yaw;
			}
		}
		yaw = yaw + 90.0f;
	}
	return bestYaw;
}

// vr_shockarcs_test.qc:59
void VR_ShockArcs_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShockArcs_TestFrame);
	float ask = qbi::cvar_hget (G->cvarh_vr_shockarcs_test);
	if (ask != 0.0f)
	{
		bi::cvar_set (qstr::vr_shockarcs_test, qstr::n0);
		G->vr_sa_pitch = 0.0f;
		G->vr_sa_swing = 0.0f;
		if (ask == 1.0f)
		{
			G->vr_sa_pitch = 0.0f;
		}
		if (ask == 2.0f)
		{
			G->vr_sa_pitch = 35.0f;
		}
		if (ask == 3.0f)
		{
			bi::localcmd (qstr::tune_vr_flat_crouch_drop_8);
		}
		if (ask == 4.0f)
		{
			G->vr_sa_swing = 1.0f;
		}
		G->vr_sa_case = ask;
		G->vr_sa_frame = 0.0f;
		G->vr_sa_caster = G->world;
		int who = bi::find (G->world, fld::classname, qstr::player).ofs ();
		G->vr_sa_yaw = who == G->world.ofs () ? 0.0f : qc::VR_SA_FindYaw (E (who)->origin + E (who)->view_ofs);
		bi::bprint (bi::sprintf (qstr::shockarcs_case_g_looking_along_yaw, ask, G->vr_sa_yaw, G->vr_sa_pitch));
	}
	if (!QI (G->vr_sa_case))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	G->vr_sa_frame = G->vr_sa_frame + 1.0f;
	// (frames from the first bolt)
	float since = G->vr_sa_frame - qk::VR_SA_FRAME_FIRE;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	glm::vec3 look = glm::vec3 (0.0f, 0.0f, 0.0f);
	look.x = G->vr_sa_pitch + (G->vr_sa_swing * (since > 0.0f ? since : 0.0f));
	look.y = G->vr_sa_yaw;
	Ent (p).set (&qfields::angles, look);
	Ent (p).set (&qfields::v_angle, look);
	Ent (p).set (&qfields::fixangle, 1.0f);
	if (G->vr_sa_frame == qk::VR_SA_FRAME_GIVE)
	{
		bi::localcmd (qstr::impulse_9_nl);
	}
	else if (G->vr_sa_frame == qk::VR_SA_FRAME_HAND)
	{
		bi::localcmd (qstr::impulse_161_nl);
	}
	// if(since >= 0 && since < VR_SA_BOLTS * VR_SA_BOLT_EVERY && since == floor(since / VR_SA_BOLT_EVERY) * VR_SA_BOLT_EVERY)
	if ((since >= 0.0f) && (since < 21.0f) && (since == (qbi::floor (since / qk::VR_SA_BOLT_EVERY) * qk::VR_SA_BOLT_EVERY)))
	{
		if (G->vr_sa_caster == G->world)
		{
			G->vr_sa_caster = Ent (bi::spawn ().ofs ());
			G->vr_sa_caster.set (&qfields::classname, qstr::monster_shambler);
			G->vr_sa_caster.set (&qfields::flags, qk::FL_MONSTER);
			G->vr_sa_caster.set (&qfields::takedamage, qk::DAMAGE_NO);
			glm::vec3 v0 = E (p)->origin;
			QSETV (OFS_RETURN, qc::VR_WZ_Dir (G->vr_sa_yaw));
			bi::setorigin (G->vr_sa_caster, v0 - (QV (OFS_RETURN) * qk::VR_SA_BEHIND));
			G->vr_sa_caster.set (&qfields::enemy, Ent (p));
		}
		bi::vectoyaw (E (p)->origin - E (G->vr_sa_caster)->origin);
		QSETF (G->vr_sa_caster, fld::angles_y, 272803, F (OFS_RETURN));
		G->vr_sa_caster.set (&qfields::ideal_yaw, E (G->vr_sa_caster)->angles.y);
		G->vr_sa_caster.set (&qfields::yaw_speed, 360.0f);
		const SelfScope selfScope (G->vr_sa_caster);
		qc::CastLightning ();
	}
	// float lastShot = VR_SA_FRAME_SHOT + (VR_SA_SHOTS - 1) * VR_SA_SHOT_EVERY;
	float lastShot = 46.0f;
	int t1 = QI (since <= lastShot);
	float t0 = (since >= qk::VR_SA_FRAME_SHOT) && QF (t1);
	if (QI (t0))
	{
		t1 = QI (since - qk::VR_SA_FRAME_SHOT);
		t1 = QI (QF (t1) == (qbi::floor ((since - qk::VR_SA_FRAME_SHOT) / qk::VR_SA_SHOT_EVERY) * qk::VR_SA_SHOT_EVERY));
	}
	if (t0 && QF (t1))
	{
		bi::localcmd (qstr::screenshot_nl_vr_shock_self_info);
		return;
	}
	if (since == (lastShot + qk::VR_SA_FRAME_END))
	{
		bi::localcmd (qstr::flatcrouch_nl);
		float t90 = qc::VR_Stealth_CrouchShare (Ent (p));
		bi::bprint (bi::sprintf (qstr::shockarcs_g_crouched_g_pitch_g, G->vr_sa_case, t90, look.x));
		G->vr_sa_case = 0.0f;
		if (G->vr_sa_caster != G->world)
		{
			bi::remove (G->vr_sa_caster);
			G->vr_sa_caster = G->world;
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
