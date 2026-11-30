// vr_spawnflags.cpp -- the game code of QuakeC's vr_spawnflags.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// vr_spawnflags.qc:36
float VR_SF_Ruleset (int e)
{
	QCPP_ENTERF(596, 2);
	bool t0;
	// if(AD_Run(e))
	t0 = qc::AD_Run(e) != 0.0f;
	if (t0)
	{
		// return VR_RULES_AD;
		return QRET(G->VR_ATT_DAGGER_);
	}
	// return VR_Ruleset();
	return QRET(qc::VR_Ruleset());
}

// vr_spawnflags.qc:46
float VR_SF_Bit (float r, float m)
{
	QCPP_ENTERF(597, 2);
	// if(r == VR_RULES_AD) // (QC/ad/ad_defscustom.qc: MON_SPAWN_*, ENT_STARTOFF, ITEM_RESPAWN; ad_triggers.qc TRIG_CMAPRESETINV)
	if (r == G->VR_ATT_DAGGER_)
	{
		// if(m == VR_SF_MON_DELAYED) return 64;
		if (m == G->TRUE_)
		{
			return QRET(64.0f);
		}
		// if(m == VR_SF_MON_ANGRY) return 128;
		if (m == G->VR_ATT_DAGGER_)
		{
			return QRET(128.0f);
		}
		// if(m == VR_SF_MON_NOSPAWNFX) return 32;
		if (m == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			return QRET(32.0f);
		}
		// if(m == VR_SF_STARTOFF) return 64;
		if (m == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			return QRET(64.0f);
		}
		// if(m == VR_SF_ITEM_RESPAWN) return 16;
		if (m == G->AID_LAVA_NAILS_)
		{
			return QRET(16.0f);
		}
		// if(m == VR_SF_EXIT_RESETINV) return 2;
		if (!(m == G->QVR_HS_RIGHT_HIP_HOLSTER_)) goto s86676;
		return QRET(2.0f);
	}
	// else if(r == VR_RULES_MG) // (the re-release's monsters.qc/subs.qc: not in single player, not in coop)
	if (r == G->TRUE_)
	{
		// if(m == VR_SF_COOP_ONLY) return 32768;
		if (m == G->AID_PLASMA_)
		{
			return QRET(32768.0f);
		}
		// if(m == VR_SF_NOT_COOP) return 131072;
		if (!(m == G->FL_CLIENT_)) goto s86676;
		return QRET(131072.0f);
	}
	// else if(r == VR_RULES_COPPER) // (Copper's constants.qc SPAWN_*; inert until Copper's maps are detected: DWELL.md P1b)
	if (r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(m == VR_SF_MON_DELAYED) return 16;
		if (m == G->TRUE_)
		{
			return QRET(16.0f);
		}
		// if(m == VR_SF_MON_ANGRY) return 128;
		if (m == G->VR_ATT_DAGGER_)
		{
			return QRET(128.0f);
		}
		// if(m == VR_SF_MON_NOSPAWNFX) return 32;
		if (m == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			return QRET(32.0f);
		}
		// if(m == VR_SF_MON_NOTELEFRAG) return 64;
		if (m == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			return QRET(64.0f);
		}
		// if(m == VR_SF_COOP_ONLY) return 4096;
		if (m == G->AID_PLASMA_)
		{
			return QRET(4096.0f);
		}
		// if(m == VR_SF_NOT_COOP) return 8192;
		if (m == G->FL_CLIENT_)
		{
			return QRET(8192.0f);
		}
		// return 0;
	}
s86676:
	return QRET(0.0f);
}

// vr_spawnflags.qc:77
float VR_SF_SpawnInhibited ()
{
	QCPP_ENTERF(598, 1);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float r;
	bool t0;
	// if(MG3_RuneRemoved()) return TRUE; // (MG3's campaign only)
	t0 = qc::MG3_RuneRemoved() != 0.0f;
	if (t0)
	{
		return QRET(G->TRUE_);
	}
	// float r = VR_Ruleset();
	r = qc::VR_Ruleset();
	// if((!coop && (self.spawnflags & VR_SF_Bit(r, VR_SF_COOP_ONLY))) || (coop && (self.spawnflags & VR_SF_Bit(r, VR_SF_NOT_COOP))))
	t0 = !G->coop;
	if (t0)
	{
		t1 = E(G->self)->spawnflags;
		t1 = (float)((int)t1 & (int)qc::VR_SF_Bit(r, G->AID_PLASMA_));
	}
	t0 = t0 && t1;
	if (!t0)
	{
		t1 = G->coop != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->self)->spawnflags;
			t1 = (float)((int)t1 & (int)qc::VR_SF_Bit(r, G->FL_CLIENT_));
		}
		t1 = G->coop && t1;
	}
	if (t0 || t1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// vr_spawnflags.qc:90
float VR_SF_Has (int e, float m)
{
	QCPP_ENTERF(599, 2);
	float t1 = F(77998); // (read before written on a path: the VM's slot)
	float b, t0;
	// float b = VR_SF_Bit(VR_SF_Ruleset(e), m);
	b = qc::VR_SF_Bit(qc::VR_SF_Ruleset(e), m);
	// return b != 0 && (e.spawnflags & b) != 0;
	t0 = b != 0.0f;
	if (QI(t0))
	{
		t1 = (float)((int)E(e)->spawnflags & (int)b) != 0.0f;
	}
	return QRET(t0 && t1);
}

// vr_spawnflags.qc:103
float VR_OtherFlags ()
{
	QCPP_ENTERF(600, 1);
	// return VR_Ruleset() != VR_RULES_ID;
	F(OFS_RETURN) = qc::VR_Ruleset();
	return QRET(F(OFS_RETURN) != G->cVR_OffHand);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SF_Ruleset ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SF_Ruleset (I(OFS_PARM0));
}
void VR_SF_Bit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SF_Bit (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_SF_SpawnInhibited ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SF_SpawnInhibited ();
}
void VR_SF_Has ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SF_Has (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_OtherFlags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_OtherFlags ();
}
} // namespace qct
