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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float best, bestYaw, yaw;
	glm::vec3 dir;
	// float best = -1;
	best = -1.0f;
	// float bestYaw = 0;
	bestYaw = 0.0f;
	// for(float yaw = 0; yaw < 360; yaw = yaw + 90)
	yaw = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(yaw < 360.0f))
			break;
		// vector dir = VR_WZ_Dir(yaw);
		dir = qc::VR_WZ_Dir (yaw);
		// traceline(xEye, xEye - dir * VR_SA_BEHIND, TRUE, world);
		bi::traceline (xEye, xEye - (dir * qk::VR_SA_BEHIND), 1.0f, G->world);
		// if(trace_fraction != 1)
		if (G->trace_fraction != 1.0f)
		{
			// continue;
			// traceline(xEye, xEye + dir * (VR_SA_AHEAD * 4), TRUE, world);
		}
		else
		{
			bi::traceline (xEye, xEye + (dir * 384.0f), 1.0f, G->world);
			// if(trace_fraction > best)
			if (G->trace_fraction > best)
			{
				// best = trace_fraction;
				best = G->trace_fraction;
				// bestYaw = yaw;
				bestYaw = yaw;
			}
			// }
		}
		yaw = yaw + 90.0f;
	}
	// return bestYaw;
	return bestYaw;
}

// vr_shockarcs_test.qc:59
void VR_ShockArcs_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShockArcs_TestFrame);
	float ask, ternary, since, ternary_77507, lastShot, t0;
	int who, p, t1;
	glm::vec3 look, v0;
	// float ask = cvar_hget(cvarh_vr_shockarcs_test);
	ask = qbi::cvar_hget (G->cvarh_vr_shockarcs_test);
	// if(ask)
	if (ask != 0.0f)
	{
		// cvar_set("vr_shockarcs_test", "0");
		bi::cvar_set (qstr::vr_shockarcs_test, qstr::n0);
		// vr_sa_pitch = 0;
		G->vr_sa_pitch = 0.0f;
		// vr_sa_swing = 0;
		G->vr_sa_swing = 0.0f;
		// if(ask == 1)
		if (ask == 1.0f)
		{
			// vr_sa_pitch = 0;
			G->vr_sa_pitch = 0.0f;
		}
		// if(ask == 2)
		if (ask == 2.0f)
		{
			// vr_sa_pitch = 35;
			G->vr_sa_pitch = 35.0f;
		}
		// if(ask == 3)
		if (ask == 3.0f)
		{
			// localcmd("tune vr_flat_crouch_drop 8\n+flatcrouch\n");
			bi::localcmd (qstr::tune_vr_flat_crouch_drop_8);
		}
		// if(ask == 4)
		if (ask == 4.0f)
		{
			// vr_sa_swing = 1;
			G->vr_sa_swing = 1.0f;
		}
		// vr_sa_case = ask;
		G->vr_sa_case = ask;
		// vr_sa_frame = 0;
		G->vr_sa_frame = 0.0f;
		// vr_sa_caster = world;
		G->vr_sa_caster = G->world;
		// entity who = VR_Player();
		who = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// vr_sa_yaw = who == world ? 0 : VR_SA_FindYaw(who.origin + who.view_ofs);
		if (who == G->world.ofs ())
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = qc::VR_SA_FindYaw (E (who)->origin + E (who)->view_ofs);
		}
		G->vr_sa_yaw = ternary;
		// bprint(sprintf("shockarcs: case %g: looking along yaw %g, %g down\n", ask, vr_sa_yaw, vr_sa_pitch));
		bi::bprint (bi::sprintf (qstr::shockarcs_case_g_looking_along_yaw, ask, G->vr_sa_yaw, G->vr_sa_pitch));
	}
	// if(!vr_sa_case)
	if (!QI (G->vr_sa_case))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// vr_sa_frame = vr_sa_frame + 1;
	G->vr_sa_frame = G->vr_sa_frame + 1.0f;
	// float since = vr_sa_frame - VR_SA_FRAME_FIRE; // (frames from the first bolt)
	since = G->vr_sa_frame - qk::VR_SA_FRAME_FIRE;
	// p.flags = p.flags | FL_GODMODE;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	// vector look = '0 0 0';
	look = glm::vec3 (0.0f, 0.0f, 0.0f);
	// look_x = vr_sa_pitch + vr_sa_swing * (since > 0 ? since : 0);
	if (since > 0.0f)
	{
		ternary_77507 = since;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	look.x = G->vr_sa_pitch + (G->vr_sa_swing * ternary_77507);
	// look_y = vr_sa_yaw;
	look.y = G->vr_sa_yaw;
	// p.angles = look;
	Ent (p).set (&qfields::angles, look);
	// p.v_angle = look;
	Ent (p).set (&qfields::v_angle, look);
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, 1.0f);
	// if(vr_sa_frame == VR_SA_FRAME_GIVE)
	if (G->vr_sa_frame == qk::VR_SA_FRAME_GIVE)
	{
		// localcmd("impulse 9\n");
		bi::localcmd (qstr::impulse_9_nl);
		// else if(vr_sa_frame == VR_SA_FRAME_HAND)
	}
	else if (G->vr_sa_frame == qk::VR_SA_FRAME_HAND)
	{
		// localcmd("impulse 161\n");
		bi::localcmd (qstr::impulse_161_nl);
	}
	// if(since >= 0 && since < VR_SA_BOLTS * VR_SA_BOLT_EVERY && since == floor(since / VR_SA_BOLT_EVERY) * VR_SA_BOLT_EVERY)
	t1 = QI (since < 21.0f);
	t0 = (since >= 0.0f) && QF (t1);
	if (QI (t0))
	{
		t1 = QI (since == (qbi::floor (since / qk::VR_SA_BOLT_EVERY) * qk::VR_SA_BOLT_EVERY));
	}
	if (t0 && QF (t1))
	{
		// if(vr_sa_caster == world)
		if (G->vr_sa_caster == G->world)
		{
			// vr_sa_caster = spawn();
			G->vr_sa_caster = Ent (bi::spawn ().ofs ());
			// vr_sa_caster.classname = "monster_shambler";
			G->vr_sa_caster.set (&qfields::classname, qstr::monster_shambler);
			// vr_sa_caster.flags = FL_MONSTER;
			G->vr_sa_caster.set (&qfields::flags, qk::FL_MONSTER);
			// vr_sa_caster.takedamage = DAMAGE_NO;
			G->vr_sa_caster.set (&qfields::takedamage, 0.0f);
			// setorigin(vr_sa_caster, p.origin - VR_WZ_Dir(vr_sa_yaw) * VR_SA_BEHIND);
			v0 = E (p)->origin;
			QSETV (OFS_RETURN, qc::VR_WZ_Dir (G->vr_sa_yaw));
			bi::setorigin (G->vr_sa_caster, v0 - (QV (OFS_RETURN) * qk::VR_SA_BEHIND));
			// vr_sa_caster.enemy = p;
			G->vr_sa_caster.set (&qfields::enemy, Ent (p));
		}
		// vr_sa_caster.angles_y = vectoyaw(p.origin - vr_sa_caster.origin);
		bi::vectoyaw (E (p)->origin - E (G->vr_sa_caster)->origin);
		QSETF (G->vr_sa_caster, fld::angles_y, 272803, F (OFS_RETURN));
		// vr_sa_caster.ideal_yaw = vr_sa_caster.angles_y;
		G->vr_sa_caster.set (&qfields::ideal_yaw, E (G->vr_sa_caster)->angles.y);
		// vr_sa_caster.yaw_speed = 360;
		G->vr_sa_caster.set (&qfields::yaw_speed, 360.0f);
		// entity oself = self;
		// self = vr_sa_caster;
		const SelfScope selfScope (G->vr_sa_caster);
		// CastLightning();
		qc::CastLightning ();
		// self = oself;
	}
	// float lastShot = VR_SA_FRAME_SHOT + (VR_SA_SHOTS - 1) * VR_SA_SHOT_EVERY;
	lastShot = 46.0f;
	// if(since >= VR_SA_FRAME_SHOT && since <= lastShot && (since - VR_SA_FRAME_SHOT) == floor((since - VR_SA_FRAME_SHOT) / VR_SA_SHOT_EVERY) * VR_SA_SHOT_EVERY)
	t1 = QI (since <= lastShot);
	t0 = (since >= qk::VR_SA_FRAME_SHOT) && QF (t1);
	if (QI (t0))
	{
		t1 = QI (since - qk::VR_SA_FRAME_SHOT);
		t1 = QI (QF (t1) == (qbi::floor ((since - qk::VR_SA_FRAME_SHOT) / G->QVR_HS_LEFT_SHOULDER_HOLSTER_) *
		                     G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
	}
	if (t0 && QF (t1))
	{
		// localcmd("screenshot\nvr_shock_self_info\n");
		bi::localcmd (qstr::screenshot_nl_vr_shock_self_info);
		// };
		return;
	}
	// else if(since == lastShot + VR_SA_FRAME_END)
	if (since == (lastShot + qk::VR_SA_FRAME_END))
	{
		// localcmd("-flatcrouch\n");
		bi::localcmd (qstr::flatcrouch_nl);
		// bprint(sprintf("shockarcs: %g: crouched %g, pitch %g: the screenshot's taken\n", vr_sa_case, VR_Stealth_CrouchShare(p), look_x));
		F (OFS_RETURN) = qc::VR_Stealth_CrouchShare (Ent (p));
		bi::bprint (bi::sprintf (qstr::shockarcs_g_crouched_g_pitch_g, G->vr_sa_case, F (OFS_RETURN), look.x));
		// vr_sa_case = 0;
		G->vr_sa_case = 0.0f;
		// if(vr_sa_caster != world)
		if (G->vr_sa_caster != G->world)
		{
			// remove(vr_sa_caster);
			bi::remove (G->vr_sa_caster);
			// vr_sa_caster = world;
			G->vr_sa_caster = G->world;
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SA_FindYaw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SA_FindYaw (QV (OFS_PARM0));
}
void VR_ShockArcs_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShockArcs_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
