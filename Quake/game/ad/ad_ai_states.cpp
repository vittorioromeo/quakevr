// ad_ai_states.cpp -- the game code of QuakeC's ad/ad_ai_states.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_lastorigin = 3091;
constexpr int ideal_yaw = 85;
constexpr int ad_move_elev = 3401;
constexpr int origin_z = 12;
constexpr int ad_enemyexit = 3379;
constexpr int ad_movetarget = 3064;
constexpr int goalentity = 88;
constexpr int enemy = 75;
constexpr int ad_passive_state = 3835;
constexpr int targetname = 91;
constexpr int think = 44;
constexpr int ad_show_hostile = 3047;
constexpr int ad_search_time = 3031;
constexpr int ad_enemylastseen = 3378;
constexpr int ad_enemydist = 3518;
constexpr int ad_turrettimer = 3480;
constexpr int ad_attack_state = 3032;
constexpr int ad_tetherlock = 3090;
} // namespace fld
namespace qb
{
constexpr int vectoyaw = 12;
constexpr int ChangeYaw = 43;
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_states.qc:13
void ad_ai_stand ()
{
	QCPP_ENTERF(10199, 6);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_lastorigin = self.origin;  // Save for cinematic interpolation
	QSETV3(G->self, fld::ad_lastorigin, 471761, E(G->self)->origin);
	// if (self.health < 1) return;  // Health < 0, no more standing
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_liquid_check();    // Check for liquid damage
	qc::ad_monster_liquid_check();
	// ad_check_tethertimer();    // Check for tethering system
	qc::ad_check_tethertimer();
	// if (ad_FindTarget ()) return;   // Found a player?
	t0 = QI(qc::ad_FindTarget() != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_AD_StealthStand()) return;
	t0 = QI(qc::VR_AD_StealthStand() != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.goalentity && time > self.ad_pausetime && self.ad_movespeed >= 0) {
	t0 = E(G->self)->goalentity;
	if (t0)
	{
		t1 = G->time > E(G->self)->ad_pausetime;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(G->self)->ad_movespeed >= 0.0f;
	}
	if (QF(t0) && t1)
	{
		// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
		QBUILTIN(qb::vectoyaw, E(E(G->self)->goalentity)->origin - E(G->self)->origin);
		QSETF(G->self, fld::ideal_yaw, 471792, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
		// self.ad_th_walk ();
		QCALLD(E(G->self)->ad_th_walk);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_map_bodyflrcheck == ad_TRUE && self.ad_classmove == ad_MON_MOVEWALK)
	t0 = QI(G->ad_map_bodyflrcheck == G->TRUE_);
	if (t0)
	{
		t1 = E(G->self)->ad_classmove == G->TRUE_;
	}
	if (QF(t0) && t1)
	{
		// ad_ent_floorcheck(self, ad_FLOOR_TRACE_MONSTER);
		qc::ad_ent_floorcheck(G->self, G->IID_ANTIGRAV_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_states.qc:39
void ad_ai_walk (float ad_dist)
{
	QCPP_ENTERF(10200, 3);
	float t2;
	glm::vec3 ad_vertdiff;
	// if (self.health < 1) return;  // Health < 0, no more walking
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) { self.ad_th_stand(); return; }
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		QCALLD(E(G->self)->ad_th_stand);
		QCPP_LEAVE(); return;
	}
	// ad_monster_liquid_check();    // Check for liquid damage
	qc::ad_monster_liquid_check();
	// ad_dist = VR_HitReact_Dist(ad_dist); // VR: struck a moment ago: shorter steps, a leg hit's hitch (vr_hitreact.qc)
	ad_dist = qc::VR_HitReact_Dist(ad_dist);
	// ad_movedist = ad_dist;
	G->ad_movedist = ad_dist;
	// if (ad_FindTarget ()) return;   // Found a player?
	t2 = qc::ad_FindTarget() != 0.0f;
	if (QI(t2))
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_AD_StealthWalk(ad_dist)) return;
	t2 = qc::VR_AD_StealthWalk(ad_dist) != 0.0f;
	if (QI(t2))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classmove == ad_MON_MOVEFLY) {
	if (E(G->self)->ad_classmove == G->VR_ATT_DAGGER_)
	{
		// if (fabs(self.origin_z - self.goalentity.origin_z) > ad_MON_ZTOL) {
		if (qbi::fabs(E(G->self)->origin.z - E(E(G->self)->goalentity)->origin.z) > G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// if (self.ad_move_elev == 0) self.ad_move_elev = ad_MON_ZMOVEMENT;
			if (E(G->self)->ad_move_elev == 0.0f)
			{
				QSETF(G->self, fld::ad_move_elev, 471845, G->FL_CLIENT_);
			}
			// if (self.origin_z < self.goalentity.origin_z)
			if (E(G->self)->origin.z < E(E(G->self)->goalentity)->origin.z)
			{
				// self.origin_z = self.origin_z + self.ad_move_elev;
				t2 = E(G->self)->origin.z + E(G->self)->ad_move_elev;
				QSETF(G->self, fld::origin_z, 471855, t2);
				// else self.origin_z = self.origin_z - self.ad_move_elev;
			}
			else
			{
				t2 = E(G->self)->origin.z - E(G->self)->ad_move_elev;
				QSETF(G->self, fld::origin_z, 471861, t2);
				// ad_vertdiff = '0 0 0';
			}
			ad_vertdiff = glm::vec3(0.0f, 0.0f, 0.0f);
			// ad_vertdiff_x = fabs(self.goalentity.origin_x - self.origin_x);
			ad_vertdiff.x = qbi::fabs(E(E(G->self)->goalentity)->origin.x - E(G->self)->origin.x);
			// ad_vertdiff_y = fabs(self.goalentity.origin_y - self.origin_y);
			ad_vertdiff.y = qbi::fabs(E(E(G->self)->goalentity)->origin.y - E(G->self)->origin.y);
			// if (ad_vertdiff_x < ad_MON_ZTOL && ad_vertdiff_y < ad_MON_ZTOL) ad_dist = 0;
			if ((ad_vertdiff.x < G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) && (ad_vertdiff.y < G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
			{
				ad_dist = 0.0f;
			}
			// ad_movetogoal (ad_dist);
		}
	}
	qc::ad_movetogoal(ad_dist);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_states.qc:76
void ad_ai_run (float ad_dist)
{
	QCPP_ENTERF(10201, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.health < 1) return; // Health < 0, no more running
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_liquid_check();   // Check for liquid damage
	qc::ad_monster_liquid_check();
	// ad_dist = VR_HitReact_Dist(ad_dist); // VR: struck a moment ago: shorter steps, a leg hit's hitch (vr_hitreact.qc)
	ad_dist = qc::VR_HitReact_Dist(ad_dist);
	// ad_movedist = ad_dist;
	G->ad_movedist = ad_dist;
	// if (ad_SUB_healthEnemyTarget() < 1 || ad_SUB_takedEnemyTarget() == ad_DAMAGE_NO || self.ad_enemyexit) {
	t0 = qc::ad_SUB_healthEnemyTarget() < 1.0f;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::ad_SUB_takedEnemyTarget();
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	t0 = t0 || t1;
	t1 = E(G->self)->ad_enemyexit;
	if (t0 || t1)
	{
		// self.ad_enemyexit = ad_FALSE;
		QSETF(G->self, fld::ad_enemyexit, 471902, 0.0f);
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		QSETI(G->self, fld::ad_movetarget, 471905, G->world);
		QSETI(G->self, fld::goalentity, 471907, G->world);
		QSETI(G->self, fld::enemy, 471909, G->world);
		// if (self.ad_oldenemy.health > 0 && self.ad_oldenemy.takedamage > 0) {
		t0 = E(E(G->self)->ad_oldenemy)->health > 0.0f;
		if (QI(t0))
		{
			t1 = E(E(G->self)->ad_oldenemy)->takedamage > 0.0f;
		}
		if (t0 && t1)
		{
			// self.enemy = self.ad_oldenemy;
			QSETI(G->self, fld::enemy, 471921, E(G->self)->ad_oldenemy);
			// ad_HuntTarget ();
			qc::ad_HuntTarget();
			// else {
			// if (self.ad_passive_mode == ad_TRUE) {
		}
		else
		{
			if (E(G->self)->ad_passive_mode == G->TRUE_)
			{
				// self.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
				QSETF(G->self, fld::ad_passive_state, 471928, G->AID_LAVA_NAILS_);
				// ad_check_passivestate_system(self);
				qc::ad_check_passivestate_system(G->self);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (self.target != "")
			if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
			{
				// self.ad_movetarget = find(world, targetname, self.target);
				QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
				QSETI(G->self, fld::ad_movetarget, 471940, I(OFS_RETURN));
			}
			// if (self.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
			if (E(E(G->self)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.goalentity = self.ad_movetarget;
				QSETI(G->self, fld::goalentity, 471947, E(G->self)->ad_movetarget);
				// self.think = self.ad_th_walk;
				QSETI(G->self, fld::think, 471950, E(G->self)->ad_th_walk);
				// return;
				QCPP_LEAVE(); return;
			}
			// else self.think = self.ad_th_stand;
			QSETI(G->self, fld::think, 471954, E(G->self)->ad_th_stand);
			// return;
			QCPP_LEAVE(); return;
			// self.ad_show_hostile = time + 1;
		}
	}
	QSETF(G->self, fld::ad_show_hostile, 471958, G->time + 1.0f);
	// ad_enemy_vis = ad_visible(ad_SUB_entEnemyTarget());
	G->ad_enemy_vis = qc::ad_visible(QI(QF(qc::ad_SUB_entEnemyTarget())));
	// if (ad_enemy_vis) {
	if (G->ad_enemy_vis != 0.0f)
	{
		// self.ad_search_time = time + 5;
		QSETF(G->self, fld::ad_search_time, 471967, G->time + 5.0f);
		// self.ad_enemylastseen = time;
		QSETF(G->self, fld::ad_enemylastseen, 471969, G->time);
	}
	// if (VR_AD_StealthLose(ad_enemy_vis)) return;
	t0 = qc::VR_AD_StealthLose(G->ad_enemy_vis) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (coop && self.ad_search_time < time) {
	t0 = G->coop != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->ad_search_time < G->time;
	}
	if (G->coop && t0)
	{
		// if (ad_FindTarget ()) return;
		t0 = qc::ad_FindTarget() != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_enemy_infront = ad_infront(ad_SUB_entEnemyTarget());
	}
	G->ad_enemy_infront = qc::ad_infront(QI(QF(qc::ad_SUB_entEnemyTarget())));
	// ad_enemy_range = ad_range(ad_SUB_entEnemyTarget());
	G->ad_enemy_range = qc::ad_range(QI(QF(qc::ad_SUB_entEnemyTarget())));
	// ad_enemy_yaw = vectoyaw(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	G->ad_enemy_yaw = QBUILTINF(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_FALSE);
	F(OFS_PARM0) = QF(qc::ad_SUB_entEnemyTarget());
	F(OFS_PARM1) = G->cVR_OffHand;
	QCPP_CALL(472002, 2, qct::ad_range_distance);
	QSETF(G->self, fld::ad_enemydist, 472003, F(OFS_RETURN));
	// if (self.ad_turretactive.ad_classtype == ad_CT_TRIGMONTURRET && ad_enemy_vis && self.ad_th_missile) {
	if (((E(E(G->self)->ad_turretactive)->ad_classtype == G->ad_CT_TRIGMONTURRET) && G->ad_enemy_vis) && QF(E(G->self)->ad_th_missile))
	{
		// if (self.ad_turrettimer < time) {
		if (E(G->self)->ad_turrettimer < G->time)
		{
			// if (random() < self.ad_turretactive.count)
			F(OFS_RETURN) = qbi::random();
			if (F(OFS_RETURN) < E(E(G->self)->ad_turretactive)->count)
			{
				// self.ad_turrettimer = time + 1 + random()*2;
				t0 = G->time + 1.0f;
				t1 = qbi::random() * 2.0f;
				t0 = t0 + t1;
				QSETF(G->self, fld::ad_turrettimer, 472024, t0);
			}
			// self.ad_attack_state = ad_AS_TURRET;
			QSETF(G->self, fld::ad_attack_state, 472026, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// ad_ai_run_missile ();
			qc::ad_ai_run_missile();
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_check_tethersystem() && self.health > 0) {
	}
	t0 = qc::ad_check_tethersystem();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.ad_tetherlock = ad_TRUE;
		QSETF(G->self, fld::ad_tetherlock, 472038, G->TRUE_);
		// if (self.ad_th_tether) self.think = self.ad_th_tether;
		if (E(G->self)->ad_th_tether)
		{
			QSETI(G->self, fld::think, 472043, E(G->self)->ad_th_tether);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_check_passivestate_system(self)) return;
	t0 = qc::ad_check_passivestate_system(G->self) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_CheckBlockedBreakable();
	qc::ad_CheckBlockedBreakable();
	// if (self.ad_attack_state == ad_AS_MISSILE) {
	if (E(G->self)->ad_attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ad_ai_run_missile (); return;
		qc::ad_ai_run_missile();
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_attack_state == ad_AS_JUMP) {
	if (E(G->self)->ad_attack_state == G->AID_LAVA_NAILS_)
	{
		// ad_ai_run_jump (); return;
		qc::ad_ai_run_jump();
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_attack_state == ad_AS_MELEE) {
	if (E(G->self)->ad_attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// ad_ai_run_melee (); return;
		qc::ad_ai_run_melee();
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemymaxdist || self.ad_enemydist < ad_MON_MAX_RANGE)
	t0 = E(G->self)->ad_enemymaxdist;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->self)->ad_enemydist < G->VR_DUMMY_HEALTH_;
	}
	if (t0 || t1)
	{
		// self.ad_th_checkattack ();
		QCALLD(E(G->self)->ad_th_checkattack);
	}
	// if (self.ad_attack_state == ad_AS_SLIDING) {
	if (E(G->self)->ad_attack_state == G->VR_ATT_DAGGER_)
	{
		// ad_ai_run_slide (ad_dist); return;
		qc::ad_ai_run_slide(ad_dist);
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_attack_state == ad_AS_SIDESTEP) {
	if (E(G->self)->ad_attack_state == G->AID_PLASMA_)
	{
		// ad_ai_run_sidestep (ad_dist); return;
		qc::ad_ai_run_sidestep(ad_dist);
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_attack_state == ad_AS_BACKWARD) {
	if (E(G->self)->ad_attack_state == G->FL_CLIENT_)
	{
		// ad_ai_run_backward (ad_dist); return;
		qc::ad_ai_run_backward(ad_dist);
		QCPP_LEAVE(); return;
	}
	// ad_movetogoal (ad_dist);
	qc::ad_movetogoal(ad_dist);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ai_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_stand ();
	QCPP_DONEG();
}
void ad_ai_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_walk (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_run (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
