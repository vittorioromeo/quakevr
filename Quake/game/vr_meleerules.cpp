// vr_meleerules.cpp -- the game code of QuakeC's vr_meleerules.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_meleerules.h"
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
constexpr int VR_MeleeRule_Of = 20432;
constexpr int VR_MeleeRule_Reach = 20433;
constexpr int VR_MeleeArc_Shown = 20434;
constexpr int VR_MeleeArc_ShowSwing = 20435;
constexpr int VR_MeleeArc_ShowSwings = 20436;
constexpr int VR_MeleeArc_ShowLanded = 20437;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_meleerules.qc:8
float VR_MeleeRule_Of (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeRule_Of);
	int t1 = I (87638); // (read before written on a path: the VM's slot)
	int t0;
	// if(m.classname == "monster_dragon")
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		// return VR_MELEE_RULE_ROUND; // (its tail all round it: rogue_dragon.qc dragon_tail, dragon_tail_touch)
		return qk::VR_MELEE_RULE_ROUND;
	}
	// if(m.vr_ag)
	if (E (m)->vr_ag != 0.0f)
	{
		// return VR_MELEE_RULE_ARC; // (an armed humanoid's blows: its weapon's reach and the arc, vr_armedgrunt_pose.qc)
		return 0.0f;
	}
	// if(m.th_melee == tbaby_jump1)
	if (E (m)->th_melee == G->tbaby_jump1)
	{
		// return VR_MELEE_RULE_LEAP; // (the spawn's, the MG3 slime's)
		return qk::VR_MELEE_RULE_LEAP;
	}
	// if(m.th_melee == zombie_missile || m.th_melee == armagon_stop1 || m.th_melee == spikemine_Home ||
	t0 = QI (E (m)->th_melee == G->zombie_missile);
	if (!t0)
	{
		t1 = QI (E (m)->th_melee == G->armagon_stop1);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (m)->th_melee == G->spikemine_Home);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// m.th_melee == lavaman_fire1 || m.th_melee == eel_attack1 || m.th_melee == SUB_Null)
		t1 = QI (E (m)->th_melee == G->lavaman_fire1);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (m)->th_melee == G->eel_attack1);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (m)->th_melee == G->SUB_Null);
	}
	if (QF (t0) || QF (t1))
	{
		// return -1;
		return -1.0f;
	}
	// if(m.th_melee || AD_HasMelee(m))
	t0 = E (m)->th_melee.num ();
	if (!t0)
	{
		F (OFS_RETURN) = qc::AD_HasMelee (m);
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		// return VR_MELEE_RULE_ARC;
		return 0.0f;
	}
	// if(m.th_vrshove && cvar_hget(cvarh_vr_enemy_shove))
	t0 = E (m)->th_vrshove.num ();
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// return VR_MELEE_RULE_SHOVE; // (a grunt's, an enforcer's, a vore's: vr_enemyshove.qc)
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return -1;
	return -1.0f;
}

// vr_meleerules.qc:40
float VR_MeleeRule_Reach (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeRule_Reach);
	float r, ternary;
	int t1 = I (87638); // (read before written on a path: the VM's slot)
	int os, t0;
	// if(m.classname == "monster_dragon")
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		// return 250;
		return 250.0f;
	}
	// if(m.th_melee == tbaby_jump1)
	if (E (m)->th_melee == G->tbaby_jump1)
	{
		// return 120;
		return 120.0f;
	}
	// if(m.th_vrshove && !m.th_melee)
	t0 = E (m)->th_vrshove.num ();
	if (t0)
	{
		t1 = QI (!(E (m)->th_melee));
	}
	if (QF (t0) && QF (t1))
	{
		// return VR_EnemyShove_Reach(m) + 16;
		t0 = QI (qc::VR_EnemyShove_Reach (m) + 16.0f);
		return QF (t0);
	}
	// if(m.vr_ag)
	if (E (m)->vr_ag != 0.0f)
	{
		// entity os = self;
		os = G->self.ofs ();
		// self = m;
		G->self = m;
		// float r = cvar_hget(cvarh_vr_enemy_melee_arc) ? VR_MeleeArc_Reach(VR_AG_BlowBase(m, m.vr_ag_prop)) :
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc) != 0.0f);
		if (t0)
		{
			t0 = QI (qc::VR_MeleeArc_Reach (game::self (), qc::VR_AG_BlowBase (m, E (m)->vr_ag_prop)));
			ternary = QF (t0);
			// VR_AG_BlowBase(m, m.vr_ag_prop);
		}
		else
		{
			ternary = qc::VR_AG_BlowBase (m, E (m)->vr_ag_prop);
		}
		r = ternary;
		// self = os;
		G->self = game::Ent (os);
		// return r;
		return r;
	}
	// return m.vr_melee_reach;
	return E (m)->vr_melee_reach;
}

// vr_meleerules.qc:74
float VR_MeleeArc_Shown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Shown);
	float t0;
	// return cvar_hget(cvarh_vr_enemy_melee_arc_show) || meleeshowfoe(world, -2, '0 0 0', '0 0 0', 0);
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show);
	if (!(t0 != 0.0f))
	{
		bi::meleeshowfoe (G->world, -2.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	}
	return t0 || F (OFS_RETURN);
}

// vr_meleerules.qc:80
void VR_MeleeArc_ShowSwing (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShowSwing);
	float s, fast, t0;
	int pair, ternary, ternary_77503;
	// if(!w || VR_AG_Class(w.weapon) != VR_AG_CLASS_MELEE)
	if (QCPP_ENOT (w) || qc::VR_AG_Class (E (w)->weapon) != 1.0f)
	{
		// return;
		return;
	}
	// entity pair = w == g.vr_ag_prop ? g.vr_ag_prop2 : g.vr_ag_prop;
	t0 = w == E (g_)->vr_ag_prop;
	if (QI (t0))
	{
		ternary = E (g_)->vr_ag_prop2.ofs ();
	}
	else
	{
		ternary = E (g_)->vr_ag_prop.ofs ();
	}
	pair = ternary;
	// if(pair && VR_AG_Class(pair.weapon) == VR_AG_CLASS_MELEE)
	if (pair)
	{
		t0 = qc::VR_AG_Class (E (pair)->weapon) == 1.0f;
	}
	if (QF (pair) && t0)
	{
		// if(w.vr_ag_left ? g.vr_ag_act_hand == 0 : g.vr_ag_act_hand == 1)
		if (E (w)->vr_ag_left != 0.0f)
		{
			ternary_77503 = QI (E (g_)->vr_ag_act_hand == 0.0f);
		}
		else
		{
			ternary_77503 = QI (E (g_)->vr_ag_act_hand == 1.0f);
		}
		if (ternary_77503)
		{
			// return;
			return;
		}
		// VR_AGP_Times(g);
	}
	qc::VR_AGP_Times (g_);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine (w);
	// float fast = s >= vr_agp_tw && s < vr_agp_tw + vr_agp_ts;
	fast = s >= G->vr_agp_tw && s < (G->vr_agp_tw + G->vr_agp_ts);
	// meleeshowfoe(w, 0, w.origin, vr_ag_wb, fast);
	bi::meleeshowfoe (w, 0.0f, E (w)->origin, G->vr_ag_wb, fast);
	// meleeshowfoe(w, 1, vr_ag_wa, '0 0 0', 0);
	bi::meleeshowfoe (w, 1.0f, G->vr_ag_wa, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// vr_meleearc_swing_sent = vr_meleearc_swing_sent + 1;
	G->vr_meleearc_swing_sent = G->vr_meleearc_swing_sent + 1.0f;
	// vr_meleearc_swing_fast = vr_meleearc_swing_fast + fast;
	G->vr_meleearc_swing_fast = G->vr_meleearc_swing_fast + fast;
	// };
}

// vr_meleerules.qc:104
void VR_MeleeArc_ShowSwings (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShowSwings);
	float t1 = F (87638); // (read before written on a path: the VM's slot)
	float t0;
	// if((g.vr_ag_act != VR_AGP_SWING && g.vr_ag_act != VR_AGP_SAW) || g.health <= 0 || !(g.enemy.flags & FL_CLIENT))
	t0 = E (g_)->vr_ag_act != qk::VR_AGP_SWING;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_act != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		t1 = E (g_)->health <= 0.0f;
	}
	if ((t0 || t1) || !(float)((int)E (E (g_)->enemy)->flags & (int)qk::FL_CLIENT))
	{
		// return;
		return;
	}
	// VR_MeleeArc_ShowSwing(g, g.vr_ag_prop);
	qc::VR_MeleeArc_ShowSwing (g_, E (g_)->vr_ag_prop);
	// VR_MeleeArc_ShowSwing(g, g.vr_ag_prop2);
	qc::VR_MeleeArc_ShowSwing (g_, E (g_)->vr_ag_prop2);
	// };
}

// vr_meleerules.qc:113
void VR_MeleeArc_ShowLanded (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShowLanded);
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// meleeshowfoe(p, 6, vr_ag_wb, '0 0 0', -1);
	bi::meleeshowfoe (p, 6.0f, G->vr_ag_wb, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MeleeRule_Of ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MeleeRule_Of (Ent (I (OFS_PARM0)));
}
void VR_MeleeRule_Reach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MeleeRule_Reach (Ent (I (OFS_PARM0)));
}
void VR_MeleeArc_Shown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MeleeArc_Shown ();
}
void VR_MeleeArc_ShowSwing ()
{
	float* const qg = qcvm->globals;
	qc::VR_MeleeArc_ShowSwing (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_MeleeArc_ShowSwings ()
{
	float* const qg = qcvm->globals;
	qc::VR_MeleeArc_ShowSwings (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MeleeArc_ShowLanded ()
{
	float* const qg = qcvm->globals;
	qc::VR_MeleeArc_ShowLanded (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
