// vr_mg_defs.cpp -- the game code of QuakeC's vr_mg_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/vr.h"
#include "gview/vr_mg_defs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int MG_registered = 1961;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int Dopa_Campaign = 1696;
constexpr int MG_WorldCampaign = 1697;
constexpr int MG_ExplicitMoveDir = 1698;
constexpr int MG_WorldGuard = 1699;
constexpr int MG_RegisterFrameTickEntity = 1700;
constexpr int MG_RemoveFrameTickEntity = 1701;
constexpr int MG_WorldFrame = 1702;
constexpr int MG_mod = 1703;
constexpr int MG_sin = 1704;
constexpr int MG_cos = 1705;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_defs.qc:30
float Dopa_Campaign ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Dopa_Campaign);
	return qbi::cvar_hget (G->cvarh_vr_campaign) == qk::VR_CAMPAIGN_DOPA;
}

// vr_mg_defs.qc:31
float MG_WorldCampaign ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_WorldCampaign);
	// (MG's campaigns: their ruleset, vr_rules.cpp)
	return qc::VR_Ruleset () == qk::VR_RULES_MG;
}

// vr_mg_defs.qc:33
float MG_ExplicitMoveDir (Ent self)
{
	const FnFrame frame (fnum::MG_ExplicitMoveDir);
	return qc::MG_WorldCampaign () && qvne (self->movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_mg_defs.qc:34
float MG_WorldGuard (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_WorldGuard);
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		return 1.0f;
	}
	bi::remove (self);
	return 0.0f;
}

// vr_mg_defs.qc:35
void MG_RegisterFrameTickEntity (Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_RegisterFrameTickEntity);
	ent.set (&qfields::MG_registered, 1.0f);
}

// vr_mg_defs.qc:36
void MG_RemoveFrameTickEntity (Ent ent)
{
	const FnFrame frame (fnum::MG_RemoveFrameTickEntity);
	ent.set (&qfields::MG_registered, 0.0f);
}

// vr_mg_defs.qc:41
void MG_WorldFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_WorldFrame);
	float t0 = qc::MG_WorldCampaign ();
	if (!QI (t0))
	{
		return;
	}
	int oself = G->self.ofs ();
	int ent = bi::nextent (G->world).ofs ();
	if (ent)
	{
		t0 = !E (ent)->MG_registered;
	}
	if (QF (ent) && t0)
	{
		ent = bi::findflags (Ent (ent), fld::MG_registered, 1.0f).ofs ();
	}
	while (frame.turn () && ent)
	{
		G->self = Ent (ent);
		ent = bi::nextent (Ent (ent)).ofs ();
		t0 = E (G->self)->MG_registered && E (G->self)->MG_tick.bits ();
		if (QI (t0))
		{
			t0 = E (G->self)->MG_tick.bits ();
			QCALLD (QI (t0), G->frametime);
		}
		if (ent)
		{
			t0 = !E (ent)->MG_registered;
		}
		if (!(QF (ent) && t0))
			continue;
		ent = bi::findflags (Ent (ent), fld::MG_registered, 1.0f).ofs ();
	}
	G->self = Ent (oself);
}

// vr_mg_defs.qc:54
float MG_mod (float value, float modulus)
{
	const FnFrame frame (fnum::MG_mod);
	return value - (qbi::floor (value / modulus) * modulus);
}

// vr_mg_defs.qc:55
float MG_sin (float degrees)
{
	const FnFrame frame (fnum::MG_sin);
	return qbi::sin (degrees * 0.0174532924f);
}

// vr_mg_defs.qc:56
float MG_cos (float degrees)
{
	const FnFrame frame (fnum::MG_cos);
	return qbi::cos (degrees * 0.0174532924f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
