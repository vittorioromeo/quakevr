// ad_ai_states.cpp -- the game code of QuakeC's ad/ad_ai_states.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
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
	int t0;
	// self.ad_lastorigin = self.origin;  // Save for cinematic interpolation
	game::self ().set (&qfields::ad_lastorigin, E (G->self)->origin);
	// if (self.health < 1) return;  // Health < 0, no more standing
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_monster_liquid_check();    // Check for liquid damage
	qc::ad_monster_liquid_check ();
	// ad_check_tethertimer();    // Check for tethering system
	qc::ad_check_tethertimer (game::self ());
	// if (ad_FindTarget ()) return;   // Found a player?
	t0 = QI (qc::ad_FindTarget () != 0.0f);
	if (t0)
	{
		return;
	}
	// if (VR_AD_StealthStand()) return;
	t0 = QI (qc::VR_AD_StealthStand () != 0.0f);
	if (t0)
	{
		return;
	}
	// if (self.goalentity && time > self.ad_pausetime && self.ad_movespeed >= 0) {
	t0 = E (G->self)->goalentity.ofs ();
	if (t0)
	{
		t1 = G->time > E (G->self)->ad_pausetime;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (G->self)->ad_movespeed >= 0.0f;
	}
	if (QF (t0) && t1)
	{
		// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// self.ad_th_walk ();
		QCALLD (E (G->self)->ad_th_walk);
		// };
		return;
	}
	// if (ad_map_bodyflrcheck == ad_TRUE && self.ad_classmove == ad_MON_MOVEWALK)
	t0 = QI (G->ad_map_bodyflrcheck == G->TRUE_);
	if (t0)
	{
		t1 = E (G->self)->ad_classmove == G->TRUE_;
	}
	if (QF (t0) && t1)
	{
		// ad_ent_floorcheck(self, ad_FLOOR_TRACE_MONSTER);
		qc::ad_ent_floorcheck (G->self, G->IID_ANTIGRAV_);
	}
	// };
}

// ad/ad_ai_states.qc:39
void ad_ai_walk (float ad_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: ad_ai_walk");
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_walk);
	float t2;
	glm::vec3 ad_vertdiff;
	// if (self.health < 1) return;  // Health < 0, no more walking
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_movespeed < 0) { self.ad_th_stand(); return; }
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		QCALLD (E (G->self)->ad_th_stand);
		return;
	}
	// ad_monster_liquid_check();    // Check for liquid damage
	qc::ad_monster_liquid_check ();
	// ad_dist = VR_HitReact_Dist(ad_dist); // VR: struck a moment ago: shorter steps, a leg hit's hitch (vr_hitreact.qc)
	ad_dist = qc::VR_HitReact_Dist (game::self (), ad_dist);
	// ad_movedist = ad_dist;
	G->ad_movedist = ad_dist;
	// if (ad_FindTarget ()) return;   // Found a player?
	t2 = qc::ad_FindTarget () != 0.0f;
	if (QI (t2))
	{
		return;
	}
	// if (VR_AD_StealthWalk(ad_dist)) return;
	t2 = qc::VR_AD_StealthWalk (ad_dist) != 0.0f;
	if (QI (t2))
	{
		return;
	}
	// if (self.ad_classmove == ad_MON_MOVEFLY) {
	if (E (G->self)->ad_classmove == G->VR_ATT_DAGGER_)
	{
		// if (fabs(self.origin_z - self.goalentity.origin_z) > ad_MON_ZTOL) {
		if (qbi::fabs (E (G->self)->origin.z - E (E (G->self)->goalentity)->origin.z) > G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// if (self.ad_move_elev == 0) self.ad_move_elev = ad_MON_ZMOVEMENT;
			if (E (G->self)->ad_move_elev == 0.0f)
			{
				game::self ().set (&qfields::ad_move_elev, G->FL_CLIENT_);
			}
			// if (self.origin_z < self.goalentity.origin_z)
			if (E (G->self)->origin.z < E (E (G->self)->goalentity)->origin.z)
			{
				// self.origin_z = self.origin_z + self.ad_move_elev;
				t2 = E (G->self)->origin.z + E (G->self)->ad_move_elev;
				QSETF (G->self, fld::origin_z, 471855, t2);
				// else self.origin_z = self.origin_z - self.ad_move_elev;
			}
			else
			{
				t2 = E (G->self)->origin.z - E (G->self)->ad_move_elev;
				QSETF (G->self, fld::origin_z, 471861, t2);
				// ad_vertdiff = '0 0 0';
			}
			ad_vertdiff = glm::vec3 (0.0f, 0.0f, 0.0f);
			// ad_vertdiff_x = fabs(self.goalentity.origin_x - self.origin_x);
			ad_vertdiff.x = qbi::fabs (E (E (G->self)->goalentity)->origin.x - E (G->self)->origin.x);
			// ad_vertdiff_y = fabs(self.goalentity.origin_y - self.origin_y);
			ad_vertdiff.y = qbi::fabs (E (E (G->self)->goalentity)->origin.y - E (G->self)->origin.y);
			// if (ad_vertdiff_x < ad_MON_ZTOL && ad_vertdiff_y < ad_MON_ZTOL) ad_dist = 0;
			if ((ad_vertdiff.x < G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) &&
			    (ad_vertdiff.y < G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
			{
				ad_dist = 0.0f;
			}
			// ad_movetogoal (ad_dist);
		}
	}
	qc::ad_movetogoal (game::self (), ad_dist);
	// };
}

// ad/ad_ai_states.qc:76
void ad_ai_run (float ad_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: ad_ai_run");
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.health < 1) return; // Health < 0, no more running
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_monster_liquid_check();   // Check for liquid damage
	qc::ad_monster_liquid_check ();
	// ad_dist = VR_HitReact_Dist(ad_dist); // VR: struck a moment ago: shorter steps, a leg hit's hitch (vr_hitreact.qc)
	ad_dist = qc::VR_HitReact_Dist (game::self (), ad_dist);
	// ad_movedist = ad_dist;
	G->ad_movedist = ad_dist;
	// if (ad_SUB_healthEnemyTarget() < 1 || ad_SUB_takedEnemyTarget() == ad_DAMAGE_NO || self.ad_enemyexit) {
	t0 = qc::ad_SUB_healthEnemyTarget (game::self ()) < 1.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::ad_SUB_takedEnemyTarget (game::self ());
		t1 = F (OFS_RETURN) == G->cVR_OffHand;
	}
	t0 = t0 || t1;
	t1 = E (G->self)->ad_enemyexit;
	if (t0 || t1)
	{
		// self.ad_enemyexit = ad_FALSE;
		game::self ().set (&qfields::ad_enemyexit, 0.0f);
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (game::self ());
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::enemy, G->world);
		// if (self.ad_oldenemy.health > 0 && self.ad_oldenemy.takedamage > 0) {
		t0 = E (E (G->self)->ad_oldenemy)->health > 0.0f;
		if (QI (t0))
		{
			t1 = E (E (G->self)->ad_oldenemy)->takedamage > 0.0f;
		}
		if (t0 && t1)
		{
			// self.enemy = self.ad_oldenemy;
			game::self ().set (&qfields::enemy, E (G->self)->ad_oldenemy);
			// ad_HuntTarget ();
			qc::ad_HuntTarget (game::self ());
			// else {
			// if (self.ad_passive_mode == ad_TRUE) {
		}
		else
		{
			if (E (G->self)->ad_passive_mode == G->TRUE_)
			{
				// self.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
				game::self ().set (&qfields::ad_passive_state, G->AID_LAVA_NAILS_);
				// ad_check_passivestate_system(self);
				qc::ad_check_passivestate_system (G->self);
				// return;
				return;
			}
			// if (self.target != "")
			if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
			{
				// self.ad_movetarget = find(world, targetname, self.target);
				game::self ().set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
			}
			// if (self.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
			if (E (E (G->self)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.goalentity = self.ad_movetarget;
				game::self ().set (&qfields::goalentity, E (G->self)->ad_movetarget);
				// self.think = self.ad_th_walk;
				game::self ().set (&qfields::think, E (G->self)->ad_th_walk);
				// return;
				return;
			}
			// else self.think = self.ad_th_stand;
			game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
			// return;
			return;
			// self.ad_show_hostile = time + 1;
		}
	}
	game::self ().set (&qfields::ad_show_hostile, G->time + 1.0f);
	// ad_enemy_vis = ad_visible(ad_SUB_entEnemyTarget());
	G->ad_enemy_vis = qc::ad_visible (game::self (), game::Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
	// if (ad_enemy_vis) {
	if (G->ad_enemy_vis != 0.0f)
	{
		// self.ad_search_time = time + 5;
		game::self ().set (&qfields::ad_search_time, G->time + 5.0f);
		// self.ad_enemylastseen = time;
		game::self ().set (&qfields::ad_enemylastseen, G->time);
	}
	// if (VR_AD_StealthLose(ad_enemy_vis)) return;
	t0 = qc::VR_AD_StealthLose (G->ad_enemy_vis) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (coop && self.ad_search_time < time) {
	t0 = G->coop != 0.0f;
	if (QI (t0))
	{
		t0 = E (G->self)->ad_search_time < G->time;
	}
	if (G->coop && t0)
	{
		// if (ad_FindTarget ()) return;
		t0 = qc::ad_FindTarget () != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_enemy_infront = ad_infront(ad_SUB_entEnemyTarget());
	}
	G->ad_enemy_infront = qc::ad_infront (game::self (), game::Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
	// ad_enemy_range = ad_range(ad_SUB_entEnemyTarget());
	G->ad_enemy_range = qc::ad_range (game::self (), game::Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
	// ad_enemy_yaw = vectoyaw(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (game::self ()));
	G->ad_enemy_yaw = bi::vectoyaw (QV (OFS_RETURN) - E (G->self)->origin);
	// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_FALSE);
	F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (game::self ()).bits ();
	F (OFS_PARM1) = G->cVR_OffHand;
	QCPP_CALL (472002, 2, qct::ad_range_distance);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// if (self.ad_turretactive.ad_classtype == ad_CT_TRIGMONTURRET && ad_enemy_vis && self.ad_th_missile) {
	if (((E (E (G->self)->ad_turretactive)->ad_classtype == G->ad_CT_TRIGMONTURRET) && G->ad_enemy_vis) &&
	    E (G->self)->ad_th_missile.bits ())
	{
		// if (self.ad_turrettimer < time) {
		if (E (G->self)->ad_turrettimer < G->time)
		{
			// if (random() < self.ad_turretactive.count)
			F (OFS_RETURN) = qbi::random ();
			if (F (OFS_RETURN) < E (E (G->self)->ad_turretactive)->count)
			{
				// self.ad_turrettimer = time + 1 + random()*2;
				t0 = G->time + 1.0f;
				t1 = qbi::random () * 2.0f;
				t0 = t0 + t1;
				game::self ().set (&qfields::ad_turrettimer, t0);
			}
			// self.ad_attack_state = ad_AS_TURRET;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// ad_ai_run_missile ();
			qc::ad_ai_run_missile ();
			// return;
			return;
		}
		// if (ad_check_tethersystem() && self.health > 0) {
	}
	t0 = qc::ad_check_tethersystem (game::self ());
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.ad_tetherlock = ad_TRUE;
		game::self ().set (&qfields::ad_tetherlock, G->TRUE_);
		// if (self.ad_th_tether) self.think = self.ad_th_tether;
		if (E (G->self)->ad_th_tether)
		{
			game::self ().set (&qfields::think, E (G->self)->ad_th_tether);
		}
		// return;
		return;
	}
	// if (ad_check_passivestate_system(self)) return;
	t0 = qc::ad_check_passivestate_system (G->self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_CheckBlockedBreakable();
	qc::ad_CheckBlockedBreakable (game::self ());
	// if (self.ad_attack_state == ad_AS_MISSILE) {
	if (E (G->self)->ad_attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ad_ai_run_missile (); return;
		qc::ad_ai_run_missile ();
		return;
	}
	// else if (self.ad_attack_state == ad_AS_JUMP) {
	if (E (G->self)->ad_attack_state == G->AID_LAVA_NAILS_)
	{
		// ad_ai_run_jump (); return;
		qc::ad_ai_run_jump ();
		return;
	}
	// else if (self.ad_attack_state == ad_AS_MELEE) {
	if (E (G->self)->ad_attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// ad_ai_run_melee (); return;
		qc::ad_ai_run_melee ();
		return;
	}
	// if (self.ad_enemymaxdist || self.ad_enemydist < ad_MON_MAX_RANGE)
	t0 = E (G->self)->ad_enemymaxdist;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->self)->ad_enemydist < G->VR_DUMMY_HEALTH_;
	}
	if (t0 || t1)
	{
		// self.ad_th_checkattack ();
		QCALLD (E (G->self)->ad_th_checkattack);
	}
	// if (self.ad_attack_state == ad_AS_SLIDING) {
	if (E (G->self)->ad_attack_state == G->VR_ATT_DAGGER_)
	{
		// ad_ai_run_slide (ad_dist); return;
		qc::ad_ai_run_slide (game::self (), ad_dist);
		return;
	}
	// else if (self.ad_attack_state == ad_AS_SIDESTEP) {
	if (E (G->self)->ad_attack_state == G->AID_PLASMA_)
	{
		// ad_ai_run_sidestep (ad_dist); return;
		qc::ad_ai_run_sidestep (game::self (), ad_dist);
		return;
	}
	// else if (self.ad_attack_state == ad_AS_BACKWARD) {
	if (E (G->self)->ad_attack_state == G->FL_CLIENT_)
	{
		// ad_ai_run_backward (ad_dist); return;
		qc::ad_ai_run_backward (game::self (), ad_dist);
		return;
	}
	// ad_movetogoal (ad_dist);
	qc::ad_movetogoal (game::self (), ad_dist);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ai_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_ai_stand ();
	QCPP_DONEG ();
}
void ad_ai_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_ai_walk (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_ai_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_ai_run (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
