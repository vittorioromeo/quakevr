// vr_ad_stealth.cpp -- the game code of QuakeC's vr_ad_stealth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_stealth.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_pausetime = 3063;
constexpr int ad_movetarget = 3064;
constexpr int ad_oldenemy = 3030;
} // namespace fld
namespace qb
{
} // namespace qb
} // namespace

namespace qc
{

// vr_ad_stealth.qc:7
float VR_AD_StealthKind (int m)
{
	QCPP_ENTERF(19574, 3);
	int t1 = I(86632); // (read before written on a path: the VM's slot)
	int t0;
	// if(!m.ad_th_run && !m.ad_th_stand)
	t0 = QI(!(E(m)->ad_th_run));
	if (t0)
	{
		t1 = QI(!(E(m)->ad_th_stand));
	}
	if (QF(t0) && QF(t1))
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(!m.ad_th_stand || !m.ad_th_walk || m.ad_bossflag || m.ad_classmove == ad_MON_MOVEFLY ||
	t0 = QI(!(E(m)->ad_th_stand));
	if (!t0)
	{
		t1 = QI(!(E(m)->ad_th_walk));
	}
	t0 = QI(QF(t0) || QF(t1));
	t1 = QI(E(m)->ad_bossflag);
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(E(m)->ad_classmove == G->VR_ATT_DAGGER_);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// m.ad_classmove == ad_MON_MOVESWIM)
		t1 = QI(E(m)->ad_classmove == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF(t0) || QF(t1))
	{
		// return -1;
		return QRET(-1.0f);
	}
	// if(m.ad_movespeed < 0 || m.ad_classmove == ad_MON_MOVESTATIC || m.ad_th_walk == m.ad_th_stand)
	t0 = QI(E(m)->ad_movespeed < 0.0f);
	if (!t0)
	{
		t1 = QI(E(m)->ad_classmove == G->FL_CLIENT_);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(E(m)->ad_th_walk == E(m)->ad_th_stand);
	}
	if (QF(t0) || QF(t1))
	{
		// return 2; // (a turret: it turns and searches where it stands)
		return QRET(2.0f);
	}
	// return 1;
	return QRET(1.0f);
}

// vr_ad_stealth.qc:26
float VR_AD_StealthPassive (int m)
{
	QCPP_ENTERF(19575, 3);
	// return m.ad_passive_state == ad_MON_PASSIVESTATE_ON;
	return QRET(E(m)->ad_passive_state == G->TRUE_);
}

// vr_ad_stealth.qc:31
void VR_AD_StealthAnim (float xWalking)
{
	QCPP_ENTERF(19576, 2);
	// if(xWalking)
	if (xWalking != 0.0f)
	{
		// self.ad_th_walk();
		QCALLD(E(G->self)->ad_th_walk);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_pausetime = 99999999;
	QSETF(G->self, fld::ad_pausetime, 626249, 100000000.0f);
	// self.ad_th_stand();
	QCALLD(E(G->self)->ad_th_stand);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_stealth.qc:42
int VR_AD_StealthPath (int m)
{
	QCPP_ENTERF(19577, 2);
	// return m.ad_movetarget;
	return QRET(E(m)->ad_movetarget);
}

// vr_ad_stealth.qc:47
void VR_AD_StealthSetPath (int m, int xPath)
{
	QCPP_ENTERF(19578, 3);
	// m.ad_movetarget = xPath;
	QSETI(m, fld::ad_movetarget, 626256, xPath);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_stealth.qc:52
float VR_AD_StealthOnPath (int m)
{
	QCPP_ENTERF(19579, 4);
	float t1 = F(86632); // (read before written on a path: the VM's slot)
	int t0;
	// return m.ad_movetarget.ad_classtype == ad_CT_PATHCORNER && m.ad_pausetime < 99999999;
	t0 = QI(E(E(m)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT);
	if (t0)
	{
		t1 = E(m)->ad_pausetime < 100000000.0f;
	}
	return QRET(QF(t0) && t1);
}

// vr_ad_stealth.qc:57
void VR_AD_StealthFound ()
{
	QCPP_ENTERF(19580, 1);
	// ad_FoundTarget();
	QCPP_CALL(626267, 0, qct::ad_FoundTarget);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_stealth.qc:62
void VR_AD_StealthVoice (int m)
{
	QCPP_ENTERF(19581, 3);
	// if(m.ad_idle_sound != "")
	if (QI(QCPP_SNE(E(m)->ad_idle_sound, QSTR(53425, ""))))
	{
		// sound(m, CHAN_VOICE, m.ad_idle_sound, 0.7, ATTN_NORM);
		qc::sound(m, G->VR_ATT_DAGGER_, QI(QF(E(m)->ad_idle_sound)), 0.699999988f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_stealth.qc:70
void VR_AD_StealthTestReset (int m)
{
	QCPP_ENTERF(19582, 11);
	// m.ad_oldenemy = m.ad_movetarget = world;
	QSETI(m, fld::ad_movetarget, 626279, G->world);
	QSETI(m, fld::ad_oldenemy, 626281, G->world);
	// m.ad_pausetime = 99999999;
	QSETF(m, fld::ad_pausetime, 626283, 100000000.0f);
	// ad_sight_entity = ad_sightgroup_entity = world;
	G->ad_sightgroup_entity = G->world;
	G->ad_sight_entity = G->world;
	// ad_sight_entity_time = ad_sightgroup_entity_time = -100;
	G->ad_sightgroup_entity_time = -100.0f;
	G->ad_sight_entity_time = -100.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_stealth.qc:78
void VR_AD_StealthTestUse ()
{
	QCPP_ENTERF(19583, 2);
	// ad_activator = activator;
	G->ad_activator = G->activator;
	// ad_monster_use();
	QCPP_CALL(626291, 0, qct::ad_monster_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_stealth.qc:86
float VR_AD_StealthTick ()
{
	QCPP_ENTERF(19584, 2);
	float t0;
	int t1 = I(86632); // (read before written on a path: the VM's slot)
	int was;
	// entity was = self.enemy;
	was = E(G->self)->enemy;
	// VR_Stealth_Tick();
	qc::VR_Stealth_Tick();
	// return was == world && self.enemy != world;
	t0 = was == G->world;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->enemy != G->world);
	}
	return QRET(t0 && QF(t1));
}

// vr_ad_stealth.qc:95
float VR_AD_StealthSight (int client)
{
	QCPP_ENTERF(19585, 3);
	float t1 = F(86632); // (read before written on a path: the VM's slot)
	int t0;
	// if(client.classname != "player" || !VR_Stealth_MeterOn())
	t0 = QI(QCPP_SNE(E(client)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = !qc::VR_Stealth_MeterOn();
	}
	if (QF(t0) || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return !(client == ad_sight_entity && ad_sight_entity_time >= time - 0.1 && !(self.spawnflags & ad_MON_AMBUSH));
	t0 = QI(client == G->ad_sight_entity);
	if (t0)
	{
		t1 = G->ad_sight_entity_time >= (G->time - 0.100000001f);
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	}
	return QRET(!(QF(t0) && t1));
}

// vr_ad_stealth.qc:104
float VR_AD_StealthSee (int client)
{
	QCPP_ENTERF(19586, 2);
	// return VR_Stealth_See(client);
	return QRET(qc::VR_Stealth_See(client));
}

// vr_ad_stealth.qc:109
void VR_AD_StealthHostile ()
{
	QCPP_ENTERF(19587, 1);
	// VR_Stealth_Hostile();
	QCPP_CALL(626324, 0, qct::VR_Stealth_Hostile);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_stealth.qc:114
float VR_AD_StealthStand ()
{
	QCPP_ENTERF(19588, 1);
	// return VR_Stealth_Stand();
	QCPP_CALL(626326, 0, qct::VR_Stealth_Stand);
	return QRET(F(OFS_RETURN));
}

// vr_ad_stealth.qc:119
float VR_AD_StealthWalk (float dist)
{
	QCPP_ENTERF(19589, 2);
	// return VR_Stealth_Walk(dist);
	return QRET(qc::VR_Stealth_Walk(dist));
}

// vr_ad_stealth.qc:125
float VR_AD_StealthLose (float xVis)
{
	QCPP_ENTERF(19590, 2);
	float t0;
	// if(!VR_Stealth_Lose(xVis))
	t0 = qc::VR_Stealth_Lose(xVis);
	if (!QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// self.ad_oldenemy = world;
	QSETI(G->self, fld::ad_oldenemy, 626336, G->world);
	// return TRUE;
	return QRET(G->TRUE_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AD_StealthKind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthKind (I(OFS_PARM0));
}
void VR_AD_StealthPassive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthPassive (I(OFS_PARM0));
}
void VR_AD_StealthAnim ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_StealthAnim (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AD_StealthPath ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AD_StealthPath (I(OFS_PARM0));
}
void VR_AD_StealthSetPath ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_StealthSetPath (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AD_StealthOnPath ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthOnPath (I(OFS_PARM0));
}
void VR_AD_StealthFound ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_StealthFound ();
	QCPP_DONEG();
}
void VR_AD_StealthVoice ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_StealthVoice (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AD_StealthTestReset ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_StealthTestReset (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AD_StealthTestUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_StealthTestUse ();
	QCPP_DONEG();
}
void VR_AD_StealthTick ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthTick ();
}
void VR_AD_StealthSight ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthSight (I(OFS_PARM0));
}
void VR_AD_StealthSee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthSee (I(OFS_PARM0));
}
void VR_AD_StealthHostile ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_StealthHostile ();
	QCPP_DONEG();
}
void VR_AD_StealthStand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthStand ();
}
void VR_AD_StealthWalk ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthWalk (F(OFS_PARM0));
}
void VR_AD_StealthLose ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_StealthLose (F(OFS_PARM0));
}
} // namespace qct
