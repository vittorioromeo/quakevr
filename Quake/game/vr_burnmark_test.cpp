// vr_burnmark_test.cpp -- the game code of QuakeC's vr_burnmark_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/orig_mon_shambler.h"
#include "gview/vr_burnmark_test.h"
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
constexpr int localcmd = 39;
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int spawn = 13;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BurnMark_TestFrame = 4029;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_burnmark_test.qc:30
void VR_BurnMark_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BurnMark_TestFrame, 2);
	float ask, t0;
	int p, oself, t1;
	// float ask = cvar_hget(cvarh_vr_burnmark_test);
	ask = qbi::cvar_hget(G->cvarh_vr_burnmark_test);
	// if(ask > 0)
	if (ask > 0.0f)
	{
		// cvar_set("vr_burnmark_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51684, "vr_burnmark_test"), QSTR(53525, "0"));
		// vr_bmt_case = ask;
		G->vr_bmt_case = ask;
		// vr_bmt_frame = 0;
		G->vr_bmt_frame = 0.0f;
		// cvar_set("vr_weapon_grip_mode", "1"); // (a weapon stays in the mock's hand, not gripping)
		QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), QSTR(54853, "1"));
		// localcmd("vr_mock_look 0 0\nvr_mock_hand main 0.2 1.2 -0.4 70 0 0\n");
		QBUILTIN(qb::localcmd, QSTR(58730, "vr_mock_look 0 0\nvr_mock_hand main 0.2 1.2 -0.4 70 0 0\n"));
	}
	// if(!vr_bmt_case)
	if (!QI(G->vr_bmt_case))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// vr_bmt_frame = vr_bmt_frame + 1;
	G->vr_bmt_frame = G->vr_bmt_frame + 1.0f;
	// p.movetype = MOVETYPE_NOCLIP;
	Ent (p).set (&qfields::movetype, G->FL_CLIENT_);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE;
	Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// setorigin(p, VR_BMT_EYE - p.view_ofs);
	QBUILTIN(qb::setorigin, p, G->VR_BMT_EYE_ - E(p)->view_ofs);
	// p.angles = '0 270 0';
	Ent (p).set (&qfields::angles, glm::vec3(0.0f, 270.0f, 0.0f));
	// p.v_angle = '0 270 0';
	Ent (p).set (&qfields::v_angle, glm::vec3(0.0f, 270.0f, 0.0f));
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// if(vr_bmt_frame == VR_BMT_FRAME_GIVE)
	if (G->vr_bmt_frame == G->VR_ATT_DAGGER_)
	{
		// localcmd("impulse 9\n");
		QBUILTIN(qb::localcmd, QSTR(58714, "impulse 9\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_HAND)
	}
	else if (G->vr_bmt_frame == G->FL_CLIENT_)
	{
		// localcmd("impulse 161\n");
		QBUILTIN(qb::localcmd, QSTR(58716, "impulse 161\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_BEFORE || vr_bmt_frame == VR_BMT_FRAME_AFTER)
	}
	else if ((G->vr_bmt_frame == G->IID_ANTIGRAV_) || (G->vr_bmt_frame == G->GH_HOLD_SPEED_))
	{
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_FIRE && vr_bmt_case == 1)
	}
	else if ((G->vr_bmt_frame == G->VR_BMT_FRAME_FIRE_) && (G->vr_bmt_case == 1.0f))
	{
		// localcmd("+attack\n");
		QBUILTIN(qb::localcmd, QSTR(58719, "+attack\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_STOP && vr_bmt_case == 1)
	}
	else if ((G->vr_bmt_frame == G->VR_BMT_FRAME_STOP_) && (G->vr_bmt_case == 1.0f))
	{
		// localcmd("-attack\n");
		QBUILTIN(qb::localcmd, QSTR(58720, "-attack\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_SAVE && ask == 0)
	}
	else if ((G->vr_bmt_frame == G->VR_BMT_FRAME_SAVE_) && (ask == 0.0f))
	{
		// bprint(sprintf("burnmark: %g: cells %g\n", vr_bmt_case, p.ammo_cells));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58734, "burnmark: %g: cells %g\n"), G->vr_bmt_case, E(p)->ammo_cells));
		// localcmd("vr_permdecal_info\nsave bm_test\n");
		QBUILTIN(qb::localcmd, QSTR(58735, "vr_permdecal_info\nsave bm_test\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_LOAD && ask == 0)
	}
	else if ((G->vr_bmt_frame == G->VR_BMT_FRAME_LOAD_) && (ask == 0.0f))
	{
		// cvar_set("vr_burnmark_test", "-1");
		QBUILTIN(qb::cvar_set, QSTR(51684, "vr_burnmark_test"), QSTR(54936, "-1"));
		// localcmd("load bm_test\n");
		QBUILTIN(qb::localcmd, QSTR(58736, "load bm_test\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_LOADED && ask == -1)
	}
	else if ((G->vr_bmt_frame == G->VR_BMT_FRAME_LOADED_) && (ask == -1.0f))
	{
		// localcmd("vr_permdecal_info\nscreenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58737, "vr_permdecal_info\nscreenshot\n"));
		// else if(vr_bmt_frame == VR_BMT_FRAME_END && ask == -1)
	}
	else if ((G->vr_bmt_frame == G->VR_BMT_FRAME_END_) && (ask == -1.0f))
	{
		// cvar_set("vr_burnmark_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51684, "vr_burnmark_test"), QSTR(53525, "0"));
		// bprint("burnmark: loaded\n");
		QBUILTIN(qb::bprint, QSTR(58738, "burnmark: loaded\n"));
		// vr_bmt_case = 0;
		G->vr_bmt_case = 0.0f;
	}
	// if(vr_bmt_case == 2 && vr_bmt_frame >= VR_BMT_FRAME_FIRE && vr_bmt_frame < VR_BMT_FRAME_STOP)
	t0 = (G->vr_bmt_case == 2.0f) && (G->vr_bmt_frame >= G->VR_BMT_FRAME_FIRE_);
	if (t0 && (G->vr_bmt_frame < G->VR_BMT_FRAME_STOP_))
	{
		// if(vr_bmt_caster == world)
		if (G->vr_bmt_caster == G->world)
		{
			// vr_bmt_mark = spawn();
			G->vr_bmt_mark = Ent (QBUILTINI(qb::spawn));
			// setorigin(vr_bmt_mark, VR_BMT_SPOT - '0 0 16');
			QBUILTIN(qb::setorigin, G->vr_bmt_mark, glm::vec3(-400.0f, -480.0f, 54.0f));
			// vr_bmt_caster = spawn();
			G->vr_bmt_caster = Ent (QBUILTINI(qb::spawn));
			// vr_bmt_caster.classname = "monster_shambler";
			Ent (G->vr_bmt_caster).set (&qfields::classname, game::Str (QSTR(53630, "monster_shambler")));
			// vr_bmt_caster.flags = FL_MONSTER;
			Ent (G->vr_bmt_caster).set (&qfields::flags, G->FL_MONSTER_);
			// setorigin(vr_bmt_caster, VR_BMT_EYE - '0 0 40');
			QBUILTIN(qb::setorigin, G->vr_bmt_caster, glm::vec3(-400.0f, -350.0f, 30.0f));
			// vr_bmt_caster.enemy = vr_bmt_mark;
			Ent (G->vr_bmt_caster).set (&qfields::enemy, G->vr_bmt_mark);
		}
		// if(vr_bmt_frame - VR_BMT_FRAME_FIRE == floor((vr_bmt_frame - VR_BMT_FRAME_FIRE) / 7) * 7)
		t0 = G->vr_bmt_frame - G->VR_BMT_FRAME_FIRE_;
		t1 = QI(qbi::floor((G->vr_bmt_frame - G->VR_BMT_FRAME_FIRE_) / 7.0f) * 7.0f);
		if (t0 == QF(t1))
		{
			// entity oself = self;
			oself = G->self.ofs ();
			// self = vr_bmt_caster;
			G->self = G->vr_bmt_caster;
			// CastLightning();
			qc::CastLightning();
			// self = oself;
			G->self = Ent (oself);
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_BurnMark_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_BurnMark_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
