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
namespace g
{
} // namespace g
namespace fld
{
constexpr int MG_registered = 1961;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// float() Dopa_Campaign = { return cvar_hget(cvarh_vr_campaign) == VR_CAMPAIGN_DOPA; };
	return qbi::cvar_hget (G->cvarh_vr_campaign) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_mg_defs.qc:31
float MG_WorldCampaign ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_WorldCampaign);
	// float() MG_WorldCampaign = { return VR_Ruleset() == VR_RULES_MG; }; // (MG's campaigns: their ruleset, vr_rules.cpp)
	F (OFS_RETURN) = qc::VR_Ruleset ();
	return F (OFS_RETURN) == qk::VR_RULES_MG;
}

// vr_mg_defs.qc:33
float MG_ExplicitMoveDir (Ent self)
{
	const FnFrame frame (fnum::MG_ExplicitMoveDir);
	float t0;
	bool t1;
	// float() MG_ExplicitMoveDir = { return MG_WorldCampaign() && self.movedir != '0 0 0'; };
	t0 = qc::MG_WorldCampaign ();
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qvne (self->movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	return t0 && t1;
}

// vr_mg_defs.qc:34
float MG_WorldGuard (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_WorldGuard);
	bool t0;
	// float() MG_WorldGuard = { if(MG_WorldCampaign()) return TRUE; remove(self); return FALSE; };
	t0 = qc::MG_WorldCampaign () != 0.0f;
	if (t0)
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
	// void(entity ent) MG_RegisterFrameTickEntity = { ent.MG_registered = TRUE; };
	ent.set (&qfields::MG_registered, 1.0f);
}

// vr_mg_defs.qc:36
void MG_RemoveFrameTickEntity (Ent ent)
{
	const FnFrame frame (fnum::MG_RemoveFrameTickEntity);
	// void(entity ent) MG_RemoveFrameTickEntity = { ent.MG_registered = FALSE; };
	ent.set (&qfields::MG_registered, 0.0f);
}

// vr_mg_defs.qc:41
void MG_WorldFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_WorldFrame);
	float t0;
	int oself, ent;
	// if(!MG_WorldCampaign()) return;
	t0 = qc::MG_WorldCampaign ();
	if (!QI (t0))
	{
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// entity ent = nextent(world);
	ent = bi::nextent (G->world).ofs ();
	// if(ent && !ent.MG_registered) ent = findflags(ent, MG_registered, 1);
	if (ent)
	{
		t0 = !E (ent)->MG_registered;
	}
	if (QF (ent) && t0)
	{
		ent = bi::findflags (Ent (ent), fld::MG_registered, 1.0f).ofs ();
	}
	// while(ent) {
	for (;;)
	{
		frame.loop ();
		if (!ent)
			break;
		// self = ent;
		G->self = Ent (ent);
		// ent = nextent(ent);
		ent = bi::nextent (Ent (ent)).ofs ();
		// if(self.MG_registered && self.MG_tick) self.MG_tick(frametime);
		t0 = E (G->self)->MG_registered;
		t0 = t0 && E (G->self)->MG_tick.bits ();
		if (QI (t0))
		{
			t0 = E (G->self)->MG_tick.bits ();
			QCALLD (QI (t0), G->frametime);
		}
		// if(ent && !ent.MG_registered) ent = findflags(ent, MG_registered, 1);
		if (ent)
		{
			t0 = !E (ent)->MG_registered;
		}
		if (!(QF (ent) && t0))
			continue;
		ent = bi::findflags (Ent (ent), fld::MG_registered, 1.0f).ofs ();
	}
	// }
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_mg_defs.qc:54
float MG_mod (float value, float modulus)
{
	const FnFrame frame (fnum::MG_mod);
	float t0;
	// float(float value, float modulus) MG_mod = { return value - floor(value / modulus) * modulus; };
	t0 = qbi::floor (value / modulus) * modulus;
	return value - t0;
}

// vr_mg_defs.qc:55
float MG_sin (float degrees)
{
	const FnFrame frame (fnum::MG_sin);
	// float(float degrees) MG_sin = { return sin(degrees * 0.01745329252); };
	return qbi::sin (degrees * 0.0174532924f);
}

// vr_mg_defs.qc:56
float MG_cos (float degrees)
{
	const FnFrame frame (fnum::MG_cos);
	// float(float degrees) MG_cos = { return cos(degrees * 0.01745329252); };
	return qbi::cos (degrees * 0.0174532924f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void Dopa_Campaign ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::Dopa_Campaign ();
}
void MG_WorldCampaign ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_WorldCampaign ();
}
void MG_ExplicitMoveDir ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_ExplicitMoveDir (game::self ());
}
void MG_WorldGuard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_WorldGuard (game::self ());
}
void MG_RegisterFrameTickEntity ()
{
	float* const qg = qcvm->globals;
	qc::MG_RegisterFrameTickEntity (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG_RemoveFrameTickEntity ()
{
	float* const qg = qcvm->globals;
	qc::MG_RemoveFrameTickEntity (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG_WorldFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG_WorldFrame ();
	QCPP_DONEG ();
}
void MG_mod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_mod (F (OFS_PARM0), F (OFS_PARM1));
}
void MG_sin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_sin (F (OFS_PARM0));
}
void MG_cos ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_cos (F (OFS_PARM0));
}
} // namespace qct
