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
#include "vr/vr_agpose_shared.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MeleeRule_Of = 20432;
constexpr int VR_MeleeRule_Reach = 20433;
constexpr int VR_MeleeArc_Shown = 20434;
constexpr int VR_MeleeArc_ShowSwing = 20435;
constexpr int VR_MeleeArc_ShowSwings = 20436;
constexpr int VR_MeleeArc_ShowLanded = 20437;
constexpr int SUB_Null = 879;
constexpr int tbaby_jump1 = 6170;
constexpr int zombie_missile = 6352;
constexpr int spikemine_Home = 6528;
constexpr int armagon_stop1 = 6673;
constexpr int eel_attack1 = 7273;
constexpr int lavaman_fire1 = 7493;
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
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		// (its tail all round it: rogue_dragon.qc dragon_tail, dragon_tail_touch)
		return qk::VR_MELEE_RULE_ROUND;
	}
	if (E (m)->vr_ag != 0.0f)
	{
		// (an armed humanoid's blows: its weapon's reach and the arc, vr_armedgrunt_pose.qc)
		return qk::VR_MELEE_RULE_ARC;
	}
	if (E (m)->th_melee == game::Fn (fnum::tbaby_jump1))
	{
		// (the spawn's, the MG3 slime's)
		return qk::VR_MELEE_RULE_LEAP;
	}
	if ((E (m)->th_melee == game::Fn (fnum::zombie_missile)) || (E (m)->th_melee == game::Fn (fnum::armagon_stop1)) ||
	    (E (m)->th_melee == game::Fn (fnum::spikemine_Home)) || (E (m)->th_melee == game::Fn (fnum::lavaman_fire1)) ||
	    (E (m)->th_melee == game::Fn (fnum::eel_attack1)) || (E (m)->th_melee == game::Fn (fnum::SUB_Null)))
	{
		return -1.0f;
	}
	int t0 = E (m)->th_melee.num ();
	if (!t0)
	{
		F (OFS_RETURN) = qc::AD_HasMelee (m);
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		return qk::VR_MELEE_RULE_ARC;
	}
	t0 = E (m)->th_vrshove.num ();
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_shove);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// (a grunt's, an enforcer's, a vore's: vr_enemyshove.qc)
		return qk::VR_MELEE_RULE_SHOVE;
	}
	return -1.0f;
}

// vr_meleerules.qc:40
float VR_MeleeRule_Reach (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeRule_Reach);
	float ternary;
	int t1 = I (87638); // (read before written on a path: the VM's slot)
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		return 250.0f;
	}
	if (E (m)->th_melee == game::Fn (fnum::tbaby_jump1))
	{
		return 120.0f;
	}
	int t0 = E (m)->th_vrshove.num ();
	if (t0)
	{
		t1 = QI (!(E (m)->th_melee));
	}
	if (QF (t0) && QF (t1))
	{
		t0 = QI (qc::VR_EnemyShove_Reach (m) + 16.0f);
		return QF (t0);
	}
	if (E (m)->vr_ag != 0.0f)
	{
		int os = G->self.ofs ();
		G->self = m;
		if (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc) != 0.0f)
		{
			t0 = QI (qc::VR_MeleeArc_Reach (game::self (), qc::VR_AG_BlowBase (m, E (m)->vr_ag_prop)));
			ternary = QF (t0);
		}
		else
		{
			ternary = qc::VR_AG_BlowBase (m, E (m)->vr_ag_prop);
		}
		float r = ternary;
		G->self = game::Ent (os);
		return r;
	}
	return E (m)->vr_melee_reach;
}

// vr_meleerules.qc:74
float VR_MeleeArc_Shown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_Shown);
	float t0 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show);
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
	if (QCPP_ENOT (w) || qc::VR_AG_Class (E (w)->weapon) != VR_AG_CLASS_MELEE)
	{
		return;
	}
	float t0 = w == E (g_)->vr_ag_prop;
	int pair = QI (t0) ? E (g_)->vr_ag_prop2.ofs () : E (g_)->vr_ag_prop.ofs ();
	if (pair)
	{
		t0 = qc::VR_AG_Class (E (pair)->weapon) == VR_AG_CLASS_MELEE;
	}
	if (QF (pair) && t0)
	{
		if (E (w)->vr_ag_left != 0.0f ? QI (E (g_)->vr_ag_act_hand == 0.0f) : QI (E (g_)->vr_ag_act_hand == 1.0f))
		{
			return;
		}
	}
	qc::VR_AGP_Times (g_);
	float s = G->time - E (g_)->vr_ag_act_at;
	qc::VR_AG_WeaponLine (w);
	float fast = s >= G->vr_agp_tw && s < (G->vr_agp_tw + G->vr_agp_ts);
	bi::meleeshowfoe (w, 0.0f, E (w)->origin, G->vr_ag_wb, fast);
	bi::meleeshowfoe (w, 1.0f, G->vr_ag_wa, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	G->vr_meleearc_swing_sent = G->vr_meleearc_swing_sent + 1.0f;
	G->vr_meleearc_swing_fast = G->vr_meleearc_swing_fast + fast;
}

// vr_meleerules.qc:104
void VR_MeleeArc_ShowSwings (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShowSwings);
	if ((((E (g_)->vr_ag_act != qk::VR_AGP_SWING) && (E (g_)->vr_ag_act != qk::VR_AGP_SAW)) || (E (g_)->health <= 0.0f)) ||
	    !(float)((int)E (E (g_)->enemy)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	qc::VR_MeleeArc_ShowSwing (g_, E (g_)->vr_ag_prop);
	qc::VR_MeleeArc_ShowSwing (g_, E (g_)->vr_ag_prop2);
}

// vr_meleerules.qc:113
void VR_MeleeArc_ShowLanded (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArc_ShowLanded);
	qc::VR_AG_WeaponLine (p);
	bi::meleeshowfoe (p, 6.0f, G->vr_ag_wb, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
