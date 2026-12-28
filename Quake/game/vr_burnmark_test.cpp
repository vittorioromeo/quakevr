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
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BurnMark_TestFrame = 4029;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_burnmark_test.qc:30
void VR_BurnMark_TestFrame ()
{
	QCPP_FN (VR_BurnMark_TestFrame);
	float ask = qbi::cvar_hget (G->cvarh_vr_burnmark_test);
	if (ask > 0.0f)
	{
		bi::cvar_set (QS ("vr_burnmark_test"), QS ("0"));
		G->vr_bmt_case = ask;
		G->vr_bmt_frame = 0.0f;
		// (a weapon stays in the mock's hand, not gripping)
		bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
		bi::localcmd (QS ("vr_mock_look 0 0\nvr_mock_hand main 0.2 1.2 -0.4 70 0 0\n"));
	}
	if (!QI (G->vr_bmt_case))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	G->vr_bmt_frame = G->vr_bmt_frame + 1.0f;
	Ent (p).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	bi::setorigin (Ent (p), qk::VR_BMT_EYE - E (p)->view_ofs);
	Ent (p).set (&qfields::angles, glm::vec3 (0.0f, 270.0f, 0.0f));
	Ent (p).set (&qfields::v_angle, glm::vec3 (0.0f, 270.0f, 0.0f));
	Ent (p).set (&qfields::fixangle, 1.0f);
	if (G->vr_bmt_frame == qk::VR_BMT_FRAME_GIVE)
	{
		bi::localcmd (QS ("impulse 9\n"));
	}
	else if (G->vr_bmt_frame == qk::VR_BMT_FRAME_HAND)
	{
		bi::localcmd (QS ("impulse 161\n"));
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_BEFORE) || (G->vr_bmt_frame == qk::VR_BMT_FRAME_AFTER))
	{
		bi::localcmd (QS ("screenshot\n"));
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_FIRE) && (G->vr_bmt_case == 1.0f))
	{
		bi::localcmd (QS ("+attack\n"));
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_STOP) && (G->vr_bmt_case == 1.0f))
	{
		bi::localcmd (QS ("-attack\n"));
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_SAVE) && (ask == 0.0f))
	{
		bi::bprint (bi::sprintf (QS ("burnmark: %g: cells %g\n"), G->vr_bmt_case, E (p)->ammo_cells));
		bi::localcmd (QS ("vr_permdecal_info\nsave bm_test\n"));
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_LOAD) && (ask == 0.0f))
	{
		bi::cvar_set (QS ("vr_burnmark_test"), QS ("-1"));
		bi::localcmd (QS ("load bm_test\n"));
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_LOADED) && (ask == -1.0f))
	{
		bi::localcmd (QS ("vr_permdecal_info\nscreenshot\n"));
	}
	else if ((G->vr_bmt_frame == qk::VR_BMT_FRAME_END) && (ask == -1.0f))
	{
		bi::cvar_set (QS ("vr_burnmark_test"), QS ("0"));
		bi::bprint (QS ("burnmark: loaded\n"));
		G->vr_bmt_case = 0.0f;
	}
	if ((G->vr_bmt_case == 2.0f) && (G->vr_bmt_frame >= qk::VR_BMT_FRAME_FIRE) && (G->vr_bmt_frame < qk::VR_BMT_FRAME_STOP))
	{
		if (G->vr_bmt_caster == G->world)
		{
			G->vr_bmt_mark = Ent (bi::spawn ().ofs ());
			// setorigin(vr_bmt_mark, VR_BMT_SPOT - '0 0 16');
			bi::setorigin (G->vr_bmt_mark, glm::vec3 (-400.0f, -480.0f, 54.0f));
			G->vr_bmt_caster = Ent (bi::spawn ().ofs ());
			G->vr_bmt_caster.set (&qfields::classname, QS ("monster_shambler"));
			G->vr_bmt_caster.set (&qfields::flags, qk::FL_MONSTER);
			// setorigin(vr_bmt_caster, VR_BMT_EYE - '0 0 40');
			bi::setorigin (G->vr_bmt_caster, glm::vec3 (-400.0f, -350.0f, 30.0f));
			G->vr_bmt_caster.set (&qfields::enemy, G->vr_bmt_mark);
		}
		if ((G->vr_bmt_frame - qk::VR_BMT_FRAME_FIRE) ==
		    (qbi::floor ((G->vr_bmt_frame - qk::VR_BMT_FRAME_FIRE) / 7.0f) * 7.0f))
		{
			const SelfScope selfScope (G->vr_bmt_caster);
			qc::CastLightning ();
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
