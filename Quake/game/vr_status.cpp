// vr_status.cpp -- the game code of QuakeC's vr_status.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "gview/vr_status.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Status_Soak = 4015;
constexpr int VR_Status_Wet = 4016;
constexpr int VR_Status = 4017;
constexpr int VR_Status_Ignite = 4018;
constexpr int VR_Status_Douse = 4019;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_status.qc:24
void VR_Status_Soak (Ent e, float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Status_Soak);
	if (xLevel >= 1.0f)
	{
		e.set (&qfields::st_wet_t, G->time);
		e.set (&qfields::st_wet_level, xLevel);
	}
}

// vr_status.qc:34
float VR_Status_Wet (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Status_Wet);
	float ternary, ternary_77503;
	if ((float)((int)E (e)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ternary = E (e)->waterlevel;
	}
	else
	{
		ternary = qc::VR_Liquid_Level (e);
	}
	float level = ternary;
	if ((float)((int)E (e)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ternary_77503 = E (e)->watertype;
	}
	else
	{
		ternary_77503 = G->vr_liquid_type;
	}
	float liquid = ternary_77503;
	if (qc::VR_Liquid_IsWet (liquid) != 0.0f)
	{
		qc::VR_Status_Soak (e, level);
	}
	if (!QI (E (e)->st_wet_t))
	{
		return 0.0f;
	}
	float dry = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_wounds_wet_time));
	float dt = G->time - E (e)->st_wet_t;
	if (dt <= (dry * 0.25f))
	{
		return 1.0f;
	}
	return qbi::max_ (0.0f, 1.0f - ((dt - (dry * 0.25f)) / (dry * 0.75f)));
}

// vr_status.qc:55
float VR_Status (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Status);
	float s = 0.0f;
	if (E (e)->burn_fire != G->world)
	{
		s = (float)((int)s | (int)qk::VR_STATUS_BURNING);
	}
	if (qc::VR_Status_Wet (e) > 0.0f)
	{
		s = (float)((int)s | (int)qk::VR_STATUS_WET);
	}
	if (E (e)->vr_shock_until > G->time)
	{
		s = (float)((int)s | (int)qk::VR_STATUS_SHOCKED);
	}
	if (E (e)->vr_knockdown || (E (e)->vr_parry_stagger_until > G->time))
	{
		s = (float)((int)s | (int)qk::VR_STATUS_STUNNED);
	}
	return s;
}

// vr_status.qc:78
void VR_Status_Ignite (Ent e, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Status_Ignite);
	glm::vec3 mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// VR_Burn_Ignite(e, xBy, mid, '0 0 1', VR_BURN_TOUCH);
	qc::VR_Burn_Ignite (e, xBy, mid, glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f);
}

// vr_status.qc:84
void VR_Status_Douse (Ent e, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Status_Douse);
	if (E (e)->burn_fire != G->world)
	{
		qc::VR_Burn_Out (E (e)->burn_fire, xWhy);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
