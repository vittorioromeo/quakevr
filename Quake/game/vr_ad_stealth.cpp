// vr_ad_stealth.cpp -- the game code of QuakeC's vr_ad_stealth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_stealth.h"
#include "gview/vr_ad_stealth.h"
#include "game_fields.h"
#include "game_ent.h"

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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AD_StealthKind = 19574;
constexpr int VR_AD_StealthPassive = 19575;
constexpr int VR_AD_StealthAnim = 19576;
constexpr int VR_AD_StealthPath = 19577;
constexpr int VR_AD_StealthSetPath = 19578;
constexpr int VR_AD_StealthOnPath = 19579;
constexpr int VR_AD_StealthFound = 19580;
constexpr int VR_AD_StealthVoice = 19581;
constexpr int VR_AD_StealthTestReset = 19582;
constexpr int VR_AD_StealthTestUse = 19583;
constexpr int VR_AD_StealthTick = 19584;
constexpr int VR_AD_StealthSight = 19585;
constexpr int VR_AD_StealthSee = 19586;
constexpr int VR_AD_StealthHostile = 19587;
constexpr int VR_AD_StealthStand = 19588;
constexpr int VR_AD_StealthWalk = 19589;
constexpr int VR_AD_StealthLose = 19590;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
} // namespace

namespace qc
{

// vr_ad_stealth.qc:7
float VR_AD_StealthKind (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthKind);
	int t1 = I (86632); // (read before written on a path: the VM's slot)
	int t0;
	// if(!m.ad_th_run && !m.ad_th_stand)
	t0 = QI (!(E (m)->ad_th_run));
	if (t0)
	{
		t1 = QI (!(E (m)->ad_th_stand));
	}
	if (QF (t0) && QF (t1))
	{
		// return 0;
		return 0.0f;
	}
	// if(!m.ad_th_stand || !m.ad_th_walk || m.ad_bossflag || m.ad_classmove == ad_MON_MOVEFLY ||
	t0 = QI (!(E (m)->ad_th_stand));
	if (!t0)
	{
		t1 = QI (!(E (m)->ad_th_walk));
	}
	t0 = QI (QF (t0) || QF (t1));
	t1 = QI (E (m)->ad_bossflag);
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (m)->ad_classmove == qk::ad_MON_MOVEFLY);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// m.ad_classmove == ad_MON_MOVESWIM)
		t1 = QI (E (m)->ad_classmove == qk::ad_MON_MOVESWIM);
	}
	if (QF (t0) || QF (t1))
	{
		// return -1;
		return -1.0f;
	}
	// if(m.ad_movespeed < 0 || m.ad_classmove == ad_MON_MOVESTATIC || m.ad_th_walk == m.ad_th_stand)
	t0 = QI (E (m)->ad_movespeed < 0.0f);
	if (!t0)
	{
		t1 = QI (E (m)->ad_classmove == qk::ad_MON_MOVESTATIC);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (m)->ad_th_walk == E (m)->ad_th_stand);
	}
	if (QF (t0) || QF (t1))
	{
		// return 2; // (a turret: it turns and searches where it stands)
		return 2.0f;
	}
	// return 1;
	return 1.0f;
}

// vr_ad_stealth.qc:26
float VR_AD_StealthPassive (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthPassive);
	// return m.ad_passive_state == ad_MON_PASSIVESTATE_ON;
	return E (m)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON;
}

// vr_ad_stealth.qc:31
void VR_AD_StealthAnim (float xWalking)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthAnim);
	// if(xWalking)
	if (xWalking != 0.0f)
	{
		// self.ad_th_walk();
		QCALLD (E (G->self)->ad_th_walk);
		// return;
		return;
	}
	// self.ad_pausetime = 99999999;
	game::self ().set (&qfields::ad_pausetime, 100000000.0f);
	// self.ad_th_stand();
	QCALLD (E (G->self)->ad_th_stand);
	// };
}

// vr_ad_stealth.qc:42
Ent VR_AD_StealthPath (Ent m)
{
	const FnFrame frame (fnum::VR_AD_StealthPath);
	// return m.ad_movetarget;
	return E (m)->ad_movetarget;
}

// vr_ad_stealth.qc:47
void VR_AD_StealthSetPath (Ent m, Ent xPath)
{
	const FnFrame frame (fnum::VR_AD_StealthSetPath);
	// m.ad_movetarget = xPath;
	m.set (&qfields::ad_movetarget, xPath);
	// };
}

// vr_ad_stealth.qc:52
float VR_AD_StealthOnPath (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthOnPath);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	int t0;
	// return m.ad_movetarget.ad_classtype == ad_CT_PATHCORNER && m.ad_pausetime < 99999999;
	t0 = QI (E (E (m)->ad_movetarget)->ad_classtype == qk::ad_CT_PATHCORNER);
	if (t0)
	{
		t1 = E (m)->ad_pausetime < 100000000.0f;
	}
	return QF (t0) && t1;
}

// vr_ad_stealth.qc:57
void VR_AD_StealthFound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthFound);
	// ad_FoundTarget();
	QCPP_CALL (626267, 0, qct::ad_FoundTarget);
	// };
}

// vr_ad_stealth.qc:62
void VR_AD_StealthVoice (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthVoice);
	// if(m.ad_idle_sound != "")
	if (QI (QCPP_SNE (E (m)->ad_idle_sound, qstr::empty)))
	{
		// sound(m, CHAN_VOICE, m.ad_idle_sound, 0.7, ATTN_NORM);
		qc::sound (m, qk::CHAN_VOICE, E (m)->ad_idle_sound, 0.699999988f, qk::ATTN_NORM);
	}
	// };
}

// vr_ad_stealth.qc:70
void VR_AD_StealthTestReset (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthTestReset);
	// m.ad_oldenemy = m.ad_movetarget = world;
	m.set (&qfields::ad_movetarget, G->world);
	m.set (&qfields::ad_oldenemy, G->world);
	// m.ad_pausetime = 99999999;
	m.set (&qfields::ad_pausetime, 100000000.0f);
	// ad_sight_entity = ad_sightgroup_entity = world;
	G->ad_sightgroup_entity = G->world;
	G->ad_sight_entity = G->world;
	// ad_sight_entity_time = ad_sightgroup_entity_time = -100;
	G->ad_sightgroup_entity_time = -100.0f;
	G->ad_sight_entity_time = -100.0f;
	// };
}

// vr_ad_stealth.qc:78
void VR_AD_StealthTestUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthTestUse);
	// ad_activator = activator;
	G->ad_activator = G->activator;
	// ad_monster_use();
	qc::ad_monster_use ();
	// };
}

// vr_ad_stealth.qc:86
float VR_AD_StealthTick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthTick);
	const Ent self = game::self ();
	float t0;
	int t1 = I (86632); // (read before written on a path: the VM's slot)
	int was;
	// entity was = self.enemy;
	was = self->enemy.ofs ();
	// VR_Stealth_Tick();
	qc::VR_Stealth_Tick ();
	// return was == world && self.enemy != world;
	t0 = was == G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (self->enemy != G->world);
	}
	return t0 && QF (t1);
}

// vr_ad_stealth.qc:95
float VR_AD_StealthSight (Ent self, Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthSight);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	int t0;
	// if(client.classname != "player" || !VR_Stealth_MeterOn())
	t0 = QI (QCPP_SNE (E (client)->classname, qstr::player));
	if (!t0)
	{
		t1 = !qc::VR_Stealth_MeterOn (self);
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return !(client == ad_sight_entity && ad_sight_entity_time >= time - 0.1 && !(self.spawnflags & ad_MON_AMBUSH));
	t0 = QI (client == G->ad_sight_entity);
	if (t0)
	{
		t1 = G->ad_sight_entity_time >= (G->time - 0.100000001f);
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !(float)((int)self->spawnflags & (int)qk::ad_MON_AMBUSH);
	}
	return !(QF (t0) && t1);
}

// vr_ad_stealth.qc:104
float VR_AD_StealthSee (Ent client)
{
	const FnFrame frame (fnum::VR_AD_StealthSee);
	// return VR_Stealth_See(client);
	return qc::VR_Stealth_See (client);
}

// vr_ad_stealth.qc:109
void VR_AD_StealthHostile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthHostile);
	// VR_Stealth_Hostile();
	qc::VR_Stealth_Hostile (self);
	// };
}

// vr_ad_stealth.qc:114
float VR_AD_StealthStand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthStand);
	// return VR_Stealth_Stand();
	return qc::VR_Stealth_Stand ();
}

// vr_ad_stealth.qc:119
float VR_AD_StealthWalk (float dist)
{
	const FnFrame frame (fnum::VR_AD_StealthWalk);
	// return VR_Stealth_Walk(dist);
	return qc::VR_Stealth_Walk (dist);
}

// vr_ad_stealth.qc:125
float VR_AD_StealthLose (float xVis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_StealthLose);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Stealth_Lose(xVis))
	t0 = qc::VR_Stealth_Lose (xVis);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// self.ad_oldenemy = world;
	self.set (&qfields::ad_oldenemy, G->world);
	// return TRUE;
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AD_StealthKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthKind (Ent (I (OFS_PARM0)));
}
void VR_AD_StealthPassive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthPassive (Ent (I (OFS_PARM0)));
}
void VR_AD_StealthAnim ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_StealthAnim (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AD_StealthPath ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AD_StealthPath (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AD_StealthSetPath ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_StealthSetPath (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AD_StealthOnPath ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthOnPath (Ent (I (OFS_PARM0)));
}
void VR_AD_StealthFound ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_StealthFound ();
	QCPP_DONEG ();
}
void VR_AD_StealthVoice ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_StealthVoice (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AD_StealthTestReset ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_StealthTestReset (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AD_StealthTestUse ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_StealthTestUse ();
	QCPP_DONEG ();
}
void VR_AD_StealthTick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthTick ();
}
void VR_AD_StealthSight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthSight (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AD_StealthSee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthSee (Ent (I (OFS_PARM0)));
}
void VR_AD_StealthHostile ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_StealthHostile (game::self ());
	QCPP_DONEG ();
}
void VR_AD_StealthStand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthStand ();
}
void VR_AD_StealthWalk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthWalk (F (OFS_PARM0));
}
void VR_AD_StealthLose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_StealthLose (F (OFS_PARM0));
}
} // namespace qct
