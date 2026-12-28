// ad_ai_states.cpp -- the game code of QuakeC's ad/ad_ai_states.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_states.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int origin_z = 12;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ai_stand = 10199;
constexpr int ad_ai_walk = 10200;
constexpr int ad_ai_run = 10201;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_states.qc:13
void ad_ai_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_stand);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	// Save for cinematic interpolation
	game::self ().set (&qfields::ad_lastorigin, E (G->self)->origin);
	// Health < 0, no more standing
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// Check for liquid damage
	qc::ad_monster_liquid_check ();
	// Check for tethering system
	qc::ad_check_tethertimer (game::self ());
	// Found a player?
	if (qc::ad_FindTarget () != 0.0f)
	{
		return;
	}
	if (qc::VR_AD_StealthStand () != 0.0f)
	{
		return;
	}
	int t0 = E (G->self)->goalentity.ofs ();
	if (t0)
	{
		t1 = G->time > E (G->self)->ad_pausetime;
	}
	if (QF (t0) && t1 && (E (G->self)->ad_movespeed >= 0.0f))
	{
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
		bi::ChangeYaw ();
		QCALLD (E (G->self)->ad_th_walk);
		return;
	}
	if ((G->ad_map_bodyflrcheck == 1.0f) && (E (G->self)->ad_classmove == qk::ad_MON_MOVEWALK))
	{
		qc::ad_ent_floorcheck (G->self, qk::ad_FLOOR_TRACE_MONSTER);
	}
}

// ad/ad_ai_states.qc:39
void ad_ai_walk (float ad_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: ad_ai_walk");
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_walk);
	// Health < 0, no more walking
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		QCALLD (E (G->self)->ad_th_stand);
		return;
	}
	// Check for liquid damage
	qc::ad_monster_liquid_check ();
	// VR: struck a moment ago: shorter steps, a leg hit's hitch (vr_hitreact.qc)
	ad_dist = qc::VR_HitReact_Dist (game::self (), ad_dist);
	G->ad_movedist = ad_dist;
	// Found a player?
	if (qc::ad_FindTarget () != 0.0f)
	{
		return;
	}
	if (qc::VR_AD_StealthWalk (ad_dist) != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_classmove == qk::ad_MON_MOVEFLY)
	{
		if (qbi::fabs (E (G->self)->origin.z - E (E (G->self)->goalentity)->origin.z) > qk::ad_MON_ZTOL)
		{
			if (E (G->self)->ad_move_elev == 0.0f)
			{
				game::self ().set (&qfields::ad_move_elev, qk::ad_MON_ZMOVEMENT);
			}
			if (E (G->self)->origin.z < E (E (G->self)->goalentity)->origin.z)
			{
				QSETF (G->self, fld::origin_z, 471855, E (G->self)->origin.z + E (G->self)->ad_move_elev);
			}
			else
			{
				QSETF (G->self, fld::origin_z, 471861, E (G->self)->origin.z - E (G->self)->ad_move_elev);
			}
			glm::vec3 ad_vertdiff = glm::vec3 (0.0f, 0.0f, 0.0f);
			ad_vertdiff.x = qbi::fabs (E (E (G->self)->goalentity)->origin.x - E (G->self)->origin.x);
			ad_vertdiff.y = qbi::fabs (E (E (G->self)->goalentity)->origin.y - E (G->self)->origin.y);
			if ((ad_vertdiff.x < qk::ad_MON_ZTOL) && (ad_vertdiff.y < qk::ad_MON_ZTOL))
			{
				ad_dist = 0.0f;
			}
		}
	}
	qc::ad_movetogoal (game::self (), ad_dist);
}

// ad/ad_ai_states.qc:76
void ad_ai_run (float ad_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: ad_ai_run");
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run);
	// Health < 0, no more running
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// Check for liquid damage
	qc::ad_monster_liquid_check ();
	// VR: struck a moment ago: shorter steps, a leg hit's hitch (vr_hitreact.qc)
	ad_dist = qc::VR_HitReact_Dist (game::self (), ad_dist);
	G->ad_movedist = ad_dist;
	if ((qc::ad_SUB_healthEnemyTarget (game::self ()) < 1.0f) ||
	    (qc::ad_SUB_takedEnemyTarget (game::self ()) == qk::DAMAGE_NO) || E (G->self)->ad_enemyexit)
	{
		game::self ().set (&qfields::ad_enemyexit, 0.0f);
		qc::ad_SUB_switchEnemyTarget (game::self ());
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::enemy, G->world);
		if ((E (E (G->self)->ad_oldenemy)->health > 0.0f) && (E (E (G->self)->ad_oldenemy)->takedamage > 0.0f))
		{
			game::self ().set (&qfields::enemy, E (G->self)->ad_oldenemy);
			qc::ad_HuntTarget (game::self ());
		}
		else
		{
			if (E (G->self)->ad_passive_mode == 1.0f)
			{
				game::self ().set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_RESET);
				qc::ad_check_passivestate_system (G->self);
				return;
			}
			if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
			{
				game::self ().set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
			}
			if (E (E (G->self)->ad_movetarget)->ad_classtype == qk::ad_CT_PATHCORNER)
			{
				game::self ().set (&qfields::goalentity, E (G->self)->ad_movetarget);
				game::self ().set (&qfields::think, E (G->self)->ad_th_walk);
				return;
			}
			game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
			return;
		}
	}
	game::self ().set (&qfields::ad_show_hostile, G->time + 1.0f);
	G->ad_enemy_vis = qc::ad_visible (game::self (), game::Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
	if (G->ad_enemy_vis != 0.0f)
	{
		game::self ().set (&qfields::ad_search_time, G->time + 5.0f);
		game::self ().set (&qfields::ad_enemylastseen, G->time);
	}
	if (qc::VR_AD_StealthLose (G->ad_enemy_vis) != 0.0f)
	{
		return;
	}
	if (G->coop && (G->coop != 0.0f) && (E (G->self)->ad_search_time < G->time))
	{
		if (qc::ad_FindTarget () != 0.0f)
		{
			return;
		}
	}
	G->ad_enemy_infront = qc::ad_infront (game::self (), game::Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
	G->ad_enemy_range = qc::ad_range (game::self (), game::Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (game::self ()));
	G->ad_enemy_yaw = bi::vectoyaw (QV (OFS_RETURN) - E (G->self)->origin);
	F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (game::self ()).bits ();
	F (OFS_PARM1) = 0.0f;
	QCPP_CALL (472002, 2, game::entrySelf<qc::ad_range_distance>);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	if (((E (E (G->self)->ad_turretactive)->ad_classtype == qk::ad_CT_TRIGMONTURRET) && G->ad_enemy_vis) &&
	    E (G->self)->ad_th_missile.bits ())
	{
		if (E (G->self)->ad_turrettimer < G->time)
		{
			if (qbi::random () < E (E (G->self)->ad_turretactive)->count)
			{
				game::self ().set (&qfields::ad_turrettimer, (G->time + 1.0f) + (qbi::random () * 2.0f));
			}
			game::self ().set (&qfields::ad_attack_state, qk::ad_AS_TURRET);
			qc::ad_ai_run_missile ();
			return;
		}
	}
	if (qc::ad_check_tethersystem (game::self ()) && (E (G->self)->health > 0.0f))
	{
		game::self ().set (&qfields::ad_tetherlock, 1.0f);
		if (E (G->self)->ad_th_tether)
		{
			game::self ().set (&qfields::think, E (G->self)->ad_th_tether);
		}
		return;
	}
	if (qc::ad_check_passivestate_system (G->self) != 0.0f)
	{
		return;
	}
	qc::ad_CheckBlockedBreakable (game::self ());
	if (E (G->self)->ad_attack_state == qk::AS_MISSILE)
	{
		qc::ad_ai_run_missile ();
		return;
	}
	if (E (G->self)->ad_attack_state == qk::ad_AS_JUMP)
	{
		qc::ad_ai_run_jump ();
		return;
	}
	if (E (G->self)->ad_attack_state == qk::AS_MELEE)
	{
		qc::ad_ai_run_melee ();
		return;
	}
	if (E (G->self)->ad_enemymaxdist || (E (G->self)->ad_enemydist < qk::ad_MON_MAX_RANGE))
	{
		QCALLD (E (G->self)->ad_th_checkattack);
	}
	if (E (G->self)->ad_attack_state == qk::AS_SLIDING)
	{
		qc::ad_ai_run_slide (game::self (), ad_dist);
		return;
	}
	if (E (G->self)->ad_attack_state == qk::ad_AS_SIDESTEP)
	{
		qc::ad_ai_run_sidestep (game::self (), ad_dist);
		return;
	}
	if (E (G->self)->ad_attack_state == qk::ad_AS_BACKWARD)
	{
		qc::ad_ai_run_backward (game::self (), ad_dist);
		return;
	}
	qc::ad_movetogoal (game::self (), ad_dist);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
