// vr_burnmark_test.cpp -- the game code of QuakeC's vr_burnmark_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BurnMark_TestFrame = 4029;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm burnmark_g_cells_g_nl {58734}; // "burnmark: %g: cells %g\n"
constexpr game::StrImm burnmark_loaded_nl {58738}; // "burnmark: loaded\n"
constexpr game::StrImm impulse_161_nl {58716}; // "impulse 161\n"
constexpr game::StrImm impulse_9_nl {58714}; // "impulse 9\n"
constexpr game::StrImm load_bm_test_nl {58736}; // "load bm_test\n"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n1_2 {54936}; // "-1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm vr_burnmark_test {51684}; // "vr_burnmark_test"
constexpr game::StrImm vr_mock_look_0_0_nl {58730}; // "vr_mock_look 0 0\nvr_mock_hand main 0.2 1.2 -0.4 70 0 0\n"
constexpr game::StrImm vr_permdecal_info_nl_save_bm {58735}; // "vr_permdecal_info\nsave bm_test\n"
constexpr game::StrImm vr_permdecal_info_nl_screenshot_nl {58737}; // "vr_permdecal_info\nscreenshot\n"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_burnmark_test.qc:30
void VR_BurnMark_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BurnMark_TestFrame);
	float ask, t0;
	int p, t1;
	// float ask = cvar_hget(cvarh_vr_burnmark_test);
	ask = qbi::cvar_hget (G->cvarh_vr_burnmark_test);
	// if(ask > 0)
	if (ask > 0.0f)
	{
		// cvar_set("vr_burnmark_test", "0");
		bi::cvar_set (qstr::vr_burnmark_test, qstr::n0);
		// vr_bmt_case = ask;
		G->vr_bmt_case = ask;
		// vr_bmt_frame = 0;
		G->vr_bmt_frame = 0.0f;
		// cvar_set("vr_weapon_grip_mode", "1"); // (a weapon stays in the mock's hand, not gripping)
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// localcmd("vr_mock_look 0 0\nvr_mock_hand main 0.2 1.2 -0.4 70 0 0\n");
		bi::localcmd (qstr::vr_mock_look_0_0_nl);
	}
	// if(!vr_bmt_case)
	if (!QI (G->vr_bmt_case))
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
	// vr_bmt_frame = vr_bmt_frame + 1;
	G->vr_bmt_frame = G->vr_bmt_frame + 1.0f;
	// p.movetype = MOVETYPE_NOCLIP;
	Ent (p).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	// setorigin(p, VR_BMT_EYE - p.view_ofs);
	bi::setorigin (Ent (p), qk::VR_BMT_EYE - E (p)->view_ofs);
	// p.angles = '0 270 0';
	Ent (p).set (&qfields::angles, glm::vec3 (0.0f, 270.0f, 0.0f));
	// p.v_angle = '0 270 0';
	Ent (p).set (&qfields::v_angle, glm::vec3 (0.0f, 270.0f, 0.0f));
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, 1.0f);
	// if(vr_bmt_frame == VR_BMT_FRAME_GIVE)
	if (G->vr_bmt_frame == qk::VR_BMT_FRAME_GIVE)
	{
		// localcmd("impulse 9\n");
		bi::localcmd (qstr::impulse_9_nl);
		// else if(vr_bmt_frame == VR_BMT_FRAME_HAND)
	}
	else if (G->vr_bmt_frame == qk::VR_BMT_FRAME_HAND)
	{
		// localcmd("impulse 161\n");
		bi::localcmd (qstr::impulse_161_nl);
		// else if(vr_bmt_frame == VR_BMT_FRAME_BEFORE || vr_bmt_frame == VR_BMT_FRAME_AFTER)
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_BEFORE) || (G->vr_bmt_frame == qk::VR_BMT_FRAME_AFTER))
	{
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// else if(vr_bmt_frame == VR_BMT_FRAME_FIRE && vr_bmt_case == 1)
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_FIRE) && (G->vr_bmt_case == 1.0f))
	{
		// localcmd("+attack\n");
		bi::localcmd (qstr::attack_nl);
		// else if(vr_bmt_frame == VR_BMT_FRAME_STOP && vr_bmt_case == 1)
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_STOP) && (G->vr_bmt_case == 1.0f))
	{
		// localcmd("-attack\n");
		bi::localcmd (qstr::attack_nl_2);
		// else if(vr_bmt_frame == VR_BMT_FRAME_SAVE && ask == 0)
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_SAVE) && (ask == 0.0f))
	{
		// bprint(sprintf("burnmark: %g: cells %g\n", vr_bmt_case, p.ammo_cells));
		bi::bprint (bi::sprintf (qstr::burnmark_g_cells_g_nl, G->vr_bmt_case, E (p)->ammo_cells));
		// localcmd("vr_permdecal_info\nsave bm_test\n");
		bi::localcmd (qstr::vr_permdecal_info_nl_save_bm);
		// else if(vr_bmt_frame == VR_BMT_FRAME_LOAD && ask == 0)
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_LOAD) && (ask == 0.0f))
	{
		// cvar_set("vr_burnmark_test", "-1");
		bi::cvar_set (qstr::vr_burnmark_test, qstr::n1_2);
		// localcmd("load bm_test\n");
		bi::localcmd (qstr::load_bm_test_nl);
		// else if(vr_bmt_frame == VR_BMT_FRAME_LOADED && ask == -1)
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_LOADED) && (ask == -1.0f))
	{
		// localcmd("vr_permdecal_info\nscreenshot\n");
		bi::localcmd (qstr::vr_permdecal_info_nl_screenshot_nl);
		// else if(vr_bmt_frame == VR_BMT_FRAME_END && ask == -1)
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_END) && (ask == -1.0f))
	{
		// cvar_set("vr_burnmark_test", "0");
		bi::cvar_set (qstr::vr_burnmark_test, qstr::n0);
		// bprint("burnmark: loaded\n");
		bi::bprint (qstr::burnmark_loaded_nl);
		// vr_bmt_case = 0;
		G->vr_bmt_case = 0.0f;
	}
	// if(vr_bmt_case == 2 && vr_bmt_frame >= VR_BMT_FRAME_FIRE && vr_bmt_frame < VR_BMT_FRAME_STOP)
	t0 = (G->vr_bmt_case == 2.0f) && (G->vr_bmt_frame >= qk::VR_BMT_FRAME_FIRE);
	if (t0 && (G->vr_bmt_frame < qk::VR_BMT_FRAME_STOP))
	{
		// if(vr_bmt_caster == world)
		if (G->vr_bmt_caster == G->world)
		{
			// vr_bmt_mark = spawn();
			G->vr_bmt_mark = Ent (bi::spawn ().ofs ());
			// setorigin(vr_bmt_mark, VR_BMT_SPOT - '0 0 16');
			bi::setorigin (G->vr_bmt_mark, glm::vec3 (-400.0f, -480.0f, 54.0f));
			// vr_bmt_caster = spawn();
			G->vr_bmt_caster = Ent (bi::spawn ().ofs ());
			// vr_bmt_caster.classname = "monster_shambler";
			G->vr_bmt_caster.set (&qfields::classname, qstr::monster_shambler);
			// vr_bmt_caster.flags = FL_MONSTER;
			G->vr_bmt_caster.set (&qfields::flags, qk::FL_MONSTER);
			// setorigin(vr_bmt_caster, VR_BMT_EYE - '0 0 40');
			bi::setorigin (G->vr_bmt_caster, glm::vec3 (-400.0f, -350.0f, 30.0f));
			// vr_bmt_caster.enemy = vr_bmt_mark;
			G->vr_bmt_caster.set (&qfields::enemy, G->vr_bmt_mark);
		}
		// if(vr_bmt_frame - VR_BMT_FRAME_FIRE == floor((vr_bmt_frame - VR_BMT_FRAME_FIRE) / 7) * 7)
		t0 = G->vr_bmt_frame - qk::VR_BMT_FRAME_FIRE;
		t1 = QI (qbi::floor ((G->vr_bmt_frame - qk::VR_BMT_FRAME_FIRE) / 7.0f) * 7.0f);
		if (t0 == QF (t1))
		{
			// entity oself = self;
			// self = vr_bmt_caster;
			const SelfScope selfScope (G->vr_bmt_caster);
			// CastLightning();
			qc::CastLightning ();
			// self = oself;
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
	float* const qg = qcvm->globals;
	qc::VR_BurnMark_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
