// vr_status.cpp -- the game code of QuakeC's vr_status.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int st_wet_t = 2670;
constexpr int st_wet_level = 2671;
} // namespace fld
namespace qb
{
} // namespace qb
} // namespace

namespace qc
{

// vr_status.qc:24
void VR_Status_Soak (int e, float xLevel)
{
	QCPP_ENTERF(4015, 2);
	// if(xLevel >= 1)
	if (xLevel >= 1.0f)
	{
		// e.st_wet_t = time;
		QSETF(e, fld::st_wet_t, 272005, G->time);
		// e.st_wet_level = xLevel;
		QSETF(e, fld::st_wet_level, 272007, xLevel);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_status.qc:34
float VR_Status_Wet (int e)
{
	QCPP_ENTERF(4016, 4);
	float level, ternary, liquid, ternary_77503, dry, dt, t0;
	// float level = (e.flags & FL_CLIENT) ? e.waterlevel : VR_Liquid_Level(e);
	if ((float)((int)E(e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary = E(e)->waterlevel;
	}
	else
	{
		ternary = qc::VR_Liquid_Level(e);
	}
	level = ternary;
	// float liquid = (e.flags & FL_CLIENT) ? e.watertype : vr_liquid_type;
	if ((float)((int)E(e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary_77503 = E(e)->watertype;
	}
	else
	{
		ternary_77503 = G->vr_liquid_type;
	}
	liquid = ternary_77503;
	// if(VR_Liquid_IsWet(liquid))
	t0 = qc::VR_Liquid_IsWet(liquid) != 0.0f;
	if (QI(t0))
	{
		// VR_Status_Soak(e, level);
		qc::VR_Status_Soak(e, level);
	}
	// if(!e.st_wet_t)
	if (!QI(E(e)->st_wet_t))
	{
		// return 0;
		return QRET(0.0f);
	}
	// float dry = max(0.01, cvar_hget(cvarh_vr_wounds_wet_time));
	dry = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_wounds_wet_time));
	// float dt = time - e.st_wet_t;
	dt = G->time - E(e)->st_wet_t;
	// if(dt <= dry * 0.25)
	if (dt <= (dry * 0.25f))
	{
		// return 1;
		return QRET(1.0f);
	}
	// return max(0, 1 - (dt - dry * 0.25) / (dry * 0.75));
	return QRET(qbi::max_(0.0f, 1.0f - ((dt - (dry * 0.25f)) / (dry * 0.75f))));
}

// vr_status.qc:55
float VR_Status (int e)
{
	QCPP_ENTERF(4017, 4);
	float s, t1;
	int t0;
	// float s = 0;
	s = 0.0f;
	// if(e.burn_fire != world)
	if (E(e)->burn_fire != G->world)
	{
		// s = s | VR_STATUS_BURNING;
		s = (float)((int)s | (int)G->TRUE_);
	}
	// if(VR_Status_Wet(e) > 0)
	t0 = QI(qc::VR_Status_Wet(e) > 0.0f);
	if (t0)
	{
		// s = s | VR_STATUS_WET;
		s = (float)((int)s | (int)G->VR_ATT_DAGGER_);
	}
	// if(e.vr_shock_until > time)
	if (E(e)->vr_shock_until > G->time)
	{
		// s = s | VR_STATUS_SHOCKED;
		s = (float)((int)s | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if(e.vr_knockdown || e.vr_parry_stagger_until > time)
	t0 = QI(E(e)->vr_knockdown);
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = E(e)->vr_parry_stagger_until > G->time;
	}
	if (QF(t0) || t1)
	{
		// s = s | VR_STATUS_STUNNED;
		s = (float)((int)s | (int)G->FL_CLIENT_);
	}
	// return s;
	return QRET(s);
}

// vr_status.qc:78
void VR_Status_Ignite (int e, int xBy)
{
	QCPP_ENTERF(4018, 10);
	glm::vec3 mid;
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E(e)->absmin + E(e)->absmax) * 0.5f;
	// VR_Burn_Ignite(e, xBy, mid, '0 0 1', VR_BURN_TOUCH);
	qc::VR_Burn_Ignite(e, xBy, mid, glm::vec3(0.0f, 0.0f, 1.0f), G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// vr_status.qc:84
void VR_Status_Douse (int e, int xWhy)
{
	QCPP_ENTERF(4019, 3);
	// if(e.burn_fire != world)
	if (E(e)->burn_fire != G->world)
	{
		// VR_Burn_Out(e.burn_fire, xWhy);
		qc::VR_Burn_Out(QI(QF(E(e)->burn_fire)), xWhy);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Status_Soak ()
{
	float *const qg = qcvm->globals;
	qc::VR_Status_Soak (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Status_Wet ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Status_Wet (I(OFS_PARM0));
}
void VR_Status ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Status (I(OFS_PARM0));
}
void VR_Status_Ignite ()
{
	float *const qg = qcvm->globals;
	qc::VR_Status_Ignite (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Status_Douse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Status_Douse (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
