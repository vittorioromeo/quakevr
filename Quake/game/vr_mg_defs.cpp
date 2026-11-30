// vr_mg_defs.cpp -- the game code of QuakeC's vr_mg_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int MG_registered = 1961;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int nextent = 41;
constexpr int findflags = 304;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_defs.qc:30
float Dopa_Campaign ()
{
	QCPP_ENTERF(1696, 2);
	// float() Dopa_Campaign = { return cvar_hget(cvarh_vr_campaign) == VR_CAMPAIGN_DOPA; };
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_campaign);
	return QRET(F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// vr_mg_defs.qc:31
float MG_WorldCampaign ()
{
	QCPP_ENTERF(1697, 1);
	// float() MG_WorldCampaign = { return VR_Ruleset() == VR_RULES_MG; }; // (MG's campaigns: their ruleset, vr_rules.cpp)
	F(OFS_RETURN) = qc::VR_Ruleset();
	return QRET(F(OFS_RETURN) == G->TRUE_);
}

// vr_mg_defs.qc:33
float MG_ExplicitMoveDir ()
{
	QCPP_ENTERF(1698, 1);
	float t0;
	bool t1;
	// float() MG_ExplicitMoveDir = { return MG_WorldCampaign() && self.movedir != '0 0 0'; };
	t0 = qc::MG_WorldCampaign();
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qvne(E(G->self)->movedir, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	return QRET(t0 && t1);
}

// vr_mg_defs.qc:34
float MG_WorldGuard ()
{
	QCPP_ENTERF(1699, 1);
	bool t0;
	// float() MG_WorldGuard = { if(MG_WorldCampaign()) return TRUE; remove(self); return FALSE; };
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (t0)
	{
		return QRET(G->TRUE_);
	}
	QBUILTIN(qb::remove, G->self);
	return QRET(0.0f);
}

// vr_mg_defs.qc:35
void MG_RegisterFrameTickEntity (int ent)
{
	QCPP_ENTERF(1700, 3);
	// void(entity ent) MG_RegisterFrameTickEntity = { ent.MG_registered = TRUE; };
	QSETF(ent, fld::MG_registered, 147535, G->TRUE_);
	QCPP_LEAVE(); return;
}

// vr_mg_defs.qc:36
void MG_RemoveFrameTickEntity (int ent)
{
	QCPP_ENTERF(1701, 3);
	// void(entity ent) MG_RemoveFrameTickEntity = { ent.MG_registered = FALSE; };
	QSETF(ent, fld::MG_registered, 147538, 0.0f);
	QCPP_LEAVE(); return;
}

// vr_mg_defs.qc:41
void MG_WorldFrame ()
{
	QCPP_ENTERF(1702, 1);
	float t0;
	int oself, ent;
	// if(!MG_WorldCampaign()) return;
	t0 = qc::MG_WorldCampaign();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// entity oself = self;
	oself = G->self;
	// entity ent = nextent(world);
	ent = QBUILTINI(qb::nextent, G->world);
	// if(ent && !ent.MG_registered) ent = findflags(ent, MG_registered, 1);
	if (ent)
	{
		t0 = !E(ent)->MG_registered;
	}
	if (QF(ent) && t0)
	{
		ent = QBUILTINI(qb::findflags, ent, fld::MG_registered, 1.0f);
	}
	// while(ent) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ent) break;
		// self = ent;
		G->self = ent;
		// ent = nextent(ent);
		ent = QBUILTINI(qb::nextent, ent);
		// if(self.MG_registered && self.MG_tick) self.MG_tick(frametime);
		t0 = E(G->self)->MG_registered;
		t0 = t0 && QF(E(G->self)->MG_tick);
		if (QI(t0))
		{
			t0 = QF(E(G->self)->MG_tick);
			QCALLD(QI(t0), G->frametime);
		}
		// if(ent && !ent.MG_registered) ent = findflags(ent, MG_registered, 1);
		if (ent)
		{
			t0 = !E(ent)->MG_registered;
		}
		if (!(QF(ent) && t0)) continue;
		ent = QBUILTINI(qb::findflags, ent, fld::MG_registered, 1.0f);
	}
	// }
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_defs.qc:54
float MG_mod (float value, float modulus)
{
	QCPP_ENTERF(1703, 2);
	float t0;
	// float(float value, float modulus) MG_mod = { return value - floor(value / modulus) * modulus; };
	t0 = qbi::floor(value / modulus) * modulus;
	return QRET(value - t0);
}

// vr_mg_defs.qc:55
float MG_sin (float degrees)
{
	QCPP_ENTERF(1704, 2);
	// float(float degrees) MG_sin = { return sin(degrees * 0.01745329252); };
	return QRET(qbi::sin(degrees * 0.0174532924f));
}

// vr_mg_defs.qc:56
float MG_cos (float degrees)
{
	QCPP_ENTERF(1705, 2);
	// float(float degrees) MG_cos = { return cos(degrees * 0.01745329252); };
	return QRET(qbi::cos(degrees * 0.0174532924f));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void Dopa_Campaign ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::Dopa_Campaign ();
}
void MG_WorldCampaign ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_WorldCampaign ();
}
void MG_ExplicitMoveDir ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_ExplicitMoveDir ();
}
void MG_WorldGuard ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_WorldGuard ();
}
void MG_RegisterFrameTickEntity ()
{
	float *const qg = qcvm->globals;
	qc::MG_RegisterFrameTickEntity (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG_RemoveFrameTickEntity ()
{
	float *const qg = qcvm->globals;
	qc::MG_RemoveFrameTickEntity (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG_WorldFrame ()
{
	float *const qg = qcvm->globals;
	qc::MG_WorldFrame ();
	QCPP_DONEG();
}
void MG_mod ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_mod (F(OFS_PARM0), F(OFS_PARM1));
}
void MG_sin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_sin (F(OFS_PARM0));
}
void MG_cos ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_cos (F(OFS_PARM0));
}
} // namespace qct
