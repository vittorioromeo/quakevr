// ad_ai_checkattack.cpp -- the game code of QuakeC's ad/ad_ai_checkattack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_state = 3032;
constexpr int ad_attack_chance = 3421;
constexpr int ad_attack_finished = 3034;
constexpr int oldorigin = 13;
constexpr int lefty = 471;
constexpr int ad_attack_rage = 3440;
constexpr int ad_enemydist = 3518;
constexpr int ad_attack_count = 3427;
constexpr int pos1 = 530;
constexpr int lip = 528;
constexpr int cnt = 519;
constexpr int ad_attack_timer = 3424;
constexpr int enemy = 75;
constexpr int ideal_yaw = 85;
constexpr int ad_lostsearch = 3522;
constexpr int ad_lostenemy = 3520;
constexpr int ad_losttimer = 3521;
constexpr int ad_movetarget = 3064;
constexpr int goalentity = 88;
constexpr int ad_enemyexit = 3379;
constexpr int ad_weaponstate = 3462;
constexpr int distance = 539;
constexpr int ad_finaldest = 3068;
constexpr int ad_move_state = 3402;
constexpr int ad_jumptouch = 3533;
constexpr int count = 527;
constexpr int ad_attack_sidedeny = 3444;
constexpr int height = 536;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int vectoyaw = 12;
constexpr int traceline = 15;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_checkattack.qc:16
void ad_CheckAttack ()
{
	QCPP_ENTERF(10261, 2);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE) && self.ad_th_melee) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	if (t0 && QF(E(G->self)->ad_th_melee))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 478833, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0 && self.ad_th_missile) {
	if ((E(G->self)->ad_movespeed < 0.0f) && QF(E(G->self)->ad_th_missile))
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished(2.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 478853, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_th_missile) return;
	if (!E(G->self)->ad_th_missile)
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) {
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		// self.ad_attack_chance = 0.9;
		QSETF(G->self, fld::ad_attack_chance, 478868, 0.899999976f);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 478870, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) {
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		// if (self.ad_th_melee) self.ad_attack_chance = 0.2;
		if (E(G->self)->ad_th_melee)
		{
			QSETF(G->self, fld::ad_attack_chance, 478877, 0.200000003f);
			// else self.ad_attack_chance = 0.4;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 478880, 0.400000006f);
			// else if (ad_enemy_range == ad_RANGE_MID) {
		}
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_th_melee) self.ad_attack_chance = 0.05;
		if (E(G->self)->ad_th_melee)
		{
			QSETF(G->self, fld::ad_attack_chance, 478887, 0.0500000007f);
			// else self.ad_attack_chance = 0.1;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 478890, 0.100000001f);
			// else self.ad_attack_chance = 0;
		}
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 478893, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2*random());
		qc::ad_SUB_AttackFinished(2.0f * qbi::random());
		// self.ad_th_missile ();
		QCALLD(E(G->self)->ad_th_missile);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:76
void ad_SoldierCheckAttack ()
{
	QCPP_ENTERF(10262, 3);
	float t0;
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished(2.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 478920, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype != ad_CT_MONARMYROCKET && ad_enemy_range == ad_RANGE_MELEE) {
	if ((E(G->self)->ad_classtype != G->ad_CT_MONARMYROCKET) && (G->ad_enemy_range == G->cVR_OffHand))
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 478928, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_MONARMYROCKET) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONARMYROCKET)
	{
		// if (ad_ai_checkmelee(ad_MONAI_RANGEARMYR,ad_FALSE)) {
		t0 = qc::ad_ai_checkmelee(G->QVR_VRBITS0_OFFHAND_RELOADING_, G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			// self.oldorigin = self.origin;
			QSETV3(G->self, fld::oldorigin, 478953, E(G->self)->origin);
			// if (ad_walkmove(self.angles_y+180, 16)) {
			t0 = qc::ad_walkmove(E(G->self)->angles.y + 180.0f, 16.0f) != 0.0f;
			if (QI(t0))
			{
				// setorigin(self, self.oldorigin);
				QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
				// self.ad_attack_state = ad_AS_MELEE;
				QSETF(G->self, fld::ad_attack_state, 478964, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				t0 = qc::VR_MeleeArc_Launch() != 0.0f;
				if (QI(t0))
				{
					QCALLD(E(G->self)->ad_th_melee);
				}
				// return;
				QCPP_LEAVE(); return;
			}
			// else setorigin(self, self.oldorigin);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
		}
		// if (time < self.ad_attack_finished) return;
	}
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		QSETF(G->self, fld::ad_attack_chance, 478984, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 478989, 0.400000006f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 478994, 0.0500000007f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 478997, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479003, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (self.ad_classtype == ad_CT_MONARMYROCKET) ad_SUB_AttackFinished (2 + random());
		if (E(G->self)->ad_classtype == G->ad_CT_MONARMYROCKET)
		{
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// else ad_SUB_AttackFinished (1 + random());
		}
		else
		{
			qc::ad_SUB_AttackFinished(1.0f + qbi::random());
			// if (random() < 0.3) self.lefty = !self.lefty;
		}
		t0 = qbi::random() < 0.300000012f;
		if (QI(t0))
		{
			QSETF(G->self, fld::lefty, 479020, !E(G->self)->lefty);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:138
void ad_PyroCheckAttack ()
{
	QCPP_ENTERF(10263, 2);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_RANGEPYRO,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479033, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:154
void ad_ShamCheckAttack ()
{
	QCPP_ENTERF(10264, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM,ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479047, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist > ad_MONAI_SHAMRANGE && !self.ad_attack_sniper) return;
	if (E(G->self)->ad_enemydist > G->VR_TRAILER_CLEAN_RADIUS_ && !E(G->self)->ad_attack_sniper)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_SUB_AttackFinished (2 + (2*random()));
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479078, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:185
void ad_GugCheckAttack ()
{
	QCPP_ENTERF(10265, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEGUG,ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->ad_MONAI_MELEEGUG, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479086, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:206
void ad_BogLordCheckAttack ()
{
	QCPP_ENTERF(10266, 3);
	float t0;
	// if (self.ad_attack_rage > 0) {
	if (E(G->self)->ad_attack_rage > 0.0f)
	{
		// if (time > self.ad_attack_finished && ad_enemy_vis) {
		if ((G->time > E(G->self)->ad_attack_finished) && G->ad_enemy_vis)
		{
			// if (self.ad_attack_rage > random()) {
			t0 = E(G->self)->ad_attack_rage;
			t0 = t0 > qbi::random();
			if (QI(t0))
			{
				// self.ad_attack_state = ad_AS_MELEE; if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight
				QSETF(G->self, fld::ad_attack_state, 479112, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				t0 = qc::VR_MeleeArc_Launch() != 0.0f;
				if (!QI(t0)) goto s479122;
				QCALLD(E(G->self)->ad_th_melee);
				// return;
				QCPP_LEAVE(); return;
			}
			// else self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 479120, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
s479122:
			QCPP_LEAVE(); return;
		}
		// if (ad_ai_checkmelee(ad_MONAI_BOGLORDMELEE,ad_MONAI_MELEEZTALL)) {
	}
	t0 = qc::ad_ai_checkmelee(G->MAX_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.ad_attack_chance = random();
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::ad_attack_chance, 479133, F(OFS_RETURN));
			// else {
			// self.ad_attack_chance = 0.1 + (ad_skill * 0.1);
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 479138, 0.100000001f + (G->ad_skill * 0.100000001f));
			// if (random() < self.ad_attack_chance) self.ad_attack_state = ad_AS_MISSILE;
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			QSETF(G->self, fld::ad_attack_state, 479144, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else { self.ad_attack_state = ad_AS_MELEE; if (VR_MeleeArc_Launch()) self.ad_th_melee (); } // AD support: melee arc: facing away, it turns first (ad_ai_run_mel
		QSETF(G->self, fld::ad_attack_state, 479147, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_BOGL_STRONG) self.ad_attack_chance = random();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::ad_attack_chance, 479171, F(OFS_RETURN));
		// else self.ad_attack_chance = 0.0 + (ad_skill * 0.2);
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 479175, G->ad_skill * 0.200000003f);
		// if (!self.ad_tethered) ad_SUB_AttackFinished (1 + 2*random());
	}
	if (!QI(E(G->self)->ad_tethered))
	{
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
	}
	// if (random() > self.ad_attack_chance) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) > E(G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479187, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (!QI(t0)) goto s479197;
		QCALLD(E(G->self)->ad_th_melee);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479195, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s479197:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:270
void ad_SeekerCheckAttack ()
{
	QCPP_ENTERF(10267, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELRAGESEEKER,ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// if (self.state == 0) {
		if (E(G->self)->state == 0.0f)
		{
			// self.ad_attack_state = ad_AS_MELEE;
			QSETF(G->self, fld::ad_attack_state, 479206, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
			t0 = qc::VR_MeleeArc_Launch() != 0.0f;
			if (!QI(t0)) goto s479219;
			QCALLD(E(G->self)->ad_th_melee);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479214, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (1 + random());
		qc::ad_SUB_AttackFinished(1.0f + qbi::random());
		// return;
s479219:
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479231, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:307
void ad_SantaCheckAttack ()
{
	QCPP_ENTERF(10268, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESANTA,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479243, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479262, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_rage) {
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		// self.ad_attack_finished = time + 3;
		QSETF(G->self, fld::ad_attack_finished, 479269, G->time + 3.0f);
		// self.ad_attack_rage = ad_FALSE;
		QSETF(G->self, fld::ad_attack_rage, 479271, 0.0f);
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if ( ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0') ) return;
	t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f)) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479291, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:353
void ad_RaindeerCheckAttack ()
{
	QCPP_ENTERF(10269, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEERAINDEER,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479303, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479322, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479336, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:388
void ad_SnowmanCheckAttack ()
{
	QCPP_ENTERF(10270, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESNOWMAN,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479348, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 479350, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479364, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:415
void ad_GolemCheckAttack ()
{
	QCPP_ENTERF(10271, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < ad_MONAI_MELEEGOLEM) {
	if (E(G->self)->ad_enemydist < G->VR_SHOVE_MINSPEED_)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479376, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < ad_MONAI_GOLEMRANGE && random() < 0.3) {
	t0 = E(G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_;
	if (QI(t0))
	{
		t1 = qbi::random() < 0.300000012f;
	}
	if (t0 && t1)
	{
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_th_missile) return;
	if (!E(G->self)->ad_th_missile)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 24')) {
	t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 24.0f));
	if (!QI(t0))
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479406, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (2 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(2.0f + t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:450
void ad_ShalCheckAttack ()
{
	QCPP_ENTERF(10272, 3);
	float t0, t1;
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!(self.spawnflags & ad_MON_SHALRATH_MINIONS)) {
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
		{
			// if (ad_visblocked(self.enemy)) return;
			t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
			if (QI(t0))
			{
				QCPP_LEAVE(); return;
			}
			// ad_SUB_AttackFinished (2*random());
			qc::ad_SUB_AttackFinished(2.0f * qbi::random());
			// else ad_SUB_AttackFinished (1 + 2*random());
		}
		else
		{
			t0 = 2.0f * qbi::random();
			qc::ad_SUB_AttackFinished(1.0f + t0);
			// self.ad_attack_state = ad_AS_MISSILE;
		}
		QSETF(G->self, fld::ad_attack_state, 479436, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_SHALRATH_MINIONS && self.enemy.flags & ad_FL_CLIENT) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 479451, F(OFS_RETURN));
		// if (self.ad_enemydist > ad_MONAI_RANGESHAL) {
		if (E(G->self)->ad_enemydist > G->GH_HOLD_SPEED_)
		{
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 479456, G->TRUE_);
			// else {
			// if (time < self.ad_attack_finished) {
		}
		else if (G->time < E(G->self)->ad_attack_finished)
		{
			// if (self.ad_enemydist < ad_MONAI_RANGESHAL2)
			if (E(G->self)->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
			{
				// self.ad_attack_state = ad_AS_BACKWARD;
				QSETF(G->self, fld::ad_attack_state, 479465, G->FL_CLIENT_);
				// return;
				QCPP_LEAVE(); return;
			}
			// else self.ad_attack_state = ad_AS_SIDESTEP;
			QSETF(G->self, fld::ad_attack_state, 479468, G->AID_PLASMA_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
	}
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) {
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		// self.ad_attack_chance = 0.9; // < 120
		QSETF(G->self, fld::ad_attack_chance, 479485, 0.899999976f);
		// self.ad_attack_finished = 0; // If enemy really close, constantly fire!
		QSETF(G->self, fld::ad_attack_finished, 479487, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // < 500
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479492, 0.400000006f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.1; // < 1000
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479497, 0.100000001f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 479500, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// if (self.spawnflags & ad_MON_SHALRATH_MINIONS) ad_SUB_AttackFinished (1 + 2*random());
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			t0 = 2.0f * qbi::random();
			qc::ad_SUB_AttackFinished(1.0f + t0);
			// else ad_SUB_AttackFinished (2*random());
		}
		else
		{
			qc::ad_SUB_AttackFinished(2.0f * qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
		}
		QSETF(G->self, fld::ad_attack_state, 479518, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:521
void ad_EliminatorCheckAttack ()
{
	QCPP_ENTERF(10273, 1);
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR && !self.ad_attack_sniper) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && !E(G->self)->ad_attack_sniper)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479539, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:543
void ad_DeflectorCheckAttack ()
{
	QCPP_ENTERF(10274, 1);
	float t0, t1;
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_RANGEDEFLECT,ad_FALSE) && ad_infront(self.enemy) ) {
	t0 = qc::ad_ai_checkmelee(G->VR_BUZZ_FLING_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(E(G->self)->enemy)));
	}
	if (t0 && F(OFS_RETURN))
	{
		// if (self.ad_attack_timer < time) {
		if (E(G->self)->ad_attack_timer < G->time)
		{
			// if (self.spawnflags & ad_MON_DEFLECTOR_PLASMA) {
			if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// self.ad_attack_state = ad_AS_MELEE;
				QSETF(G->self, fld::ad_attack_state, 479565, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				t0 = qc::VR_MeleeArc_Launch() != 0.0f;
				if (QI(t0))
				{
					QCALLD(E(G->self)->ad_th_melee);
				}
				// return;
				QCPP_LEAVE(); return;
			}
			// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
			F(OFS_RETURN) = qc::ad_SpriteCount_Flame(E(G->self)->ad_proj_attqty);
			QSETF(G->self, fld::ad_attack_count, 479575, F(OFS_RETURN));
			// if (ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) {
			t0 = qc::ad_HazardProjectile_CheckLimit(G->self, E(G->self)->ad_attack_count) != 0.0f;
			if (QI(t0))
			{
				// self.ad_attack_state = ad_AS_MELEE;
				QSETF(G->self, fld::ad_attack_state, 479582, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				t0 = qc::VR_MeleeArc_Launch() != 0.0f;
				if (QI(t0))
				{
					QCALLD(E(G->self)->ad_th_melee);
				}
				// return;
				QCPP_LEAVE(); return;
			}
			// if (time < self.ad_attack_finished) return;
		}
	}
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR && !self.ad_attack_sniper) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && !E(G->self)->ad_attack_sniper)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479606, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:590
void ad_DefenderCheckAttack ()
{
	QCPP_ENTERF(10275, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_RANGEDEFSSG,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479618, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_bouncegrenade) {
	if (E(E(G->self)->enemy)->ad_bouncegrenade != 0.0f)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479644, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (!QI(t0)) goto s479658;
		QCALLD(E(G->self)->ad_th_melee);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479652, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
s479658:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:628
void ad_FloydCheckAttack ()
{
	QCPP_ENTERF(10276, 1);
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR && !self.ad_attack_sniper) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && !E(G->self)->ad_attack_sniper)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479677, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:651
void ad_OgreCheckAttack ()
{
	QCPP_ENTERF(10277, 4);
	float t0;
	// if (self.ad_enemydist < self.ad_meleerange) {
	if (E(G->self)->ad_enemydist < E(G->self)->ad_meleerange)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479688, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479707, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.ad_bouncegrenade) {
	if (!QI(E(E(G->self)->enemy)->ad_bouncegrenade))
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479724, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (self.ad_classtype == ad_CT_MONOGREFISH)
		if (E(G->self)->ad_classtype == G->ad_CT_MONOGREFISH)
		{
			// ad_SUB_AttackFinished (1 + random());
			qc::ad_SUB_AttackFinished(1.0f + qbi::random());
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:694
void ad_OgreHamCheckAttack ()
{
	QCPP_ENTERF(10278, 4);
	float t0;
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.ad_enemydist < ad_MONAI_MELEEOGREHAM) {
		if (!(E(G->self)->ad_enemydist < G->VR_THROW_MISSILE_SPEED_)) goto s479756;
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479745, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < self.ad_meleerange) {
	if (E(G->self)->ad_enemydist < E(G->self)->ad_meleerange)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479753, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
s479756:
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479772, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479786, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + random());
	qc::ad_SUB_AttackFinished(1.0f + qbi::random());
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:739
void ad_FreddieCheckAttack ()
{
	QCPP_ENTERF(10279, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFREDDIE,ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// if (ad_skill < ad_SKILL_HARD || (ad_skill > ad_SKILL_NORMAL && random() < 0.7)) {
		t0 = G->ad_skill < G->VR_ATT_DAGGER_;
		if (!QI(t0))
		{
			t1 = G->ad_skill > G->TRUE_ && qbi::random() < 0.699999988f;
		}
		if (t0 || t1)
		{
			// self.ad_attack_state = ad_AS_MELEE;
			QSETF(G->self, fld::ad_attack_state, 479806, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.ad_movespeed < 0) {
	}
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479825, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist > ad_MONAI_RANGEFREDDIE && ad_skill > ad_SKILL_EASY) {
	if ((E(G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_) && (G->ad_skill > G->cVR_OffHand))
	{
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.pos1 = normalize (self.enemy.origin - self.origin);
		QSETV(OFS_RETURN, qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin));
		QSETV3(G->self, fld::pos1, 479851, QV(OFS_RETURN));
		// self.lip = self.pos1 * v_forward;
		QSETF(G->self, fld::lip, 479855, qdot(E(G->self)->pos1, G->v_forward));
		// if (self.lip > 0.8) {
		if (E(G->self)->lip > 0.800000012f)
		{
			// self.cnt = 0;
			QSETF(G->self, fld::cnt, 479860, 0.0f);
			// self.ad_attack_timer = ad_TRUE;
			QSETF(G->self, fld::ad_attack_timer, 479862, G->TRUE_);
			// ad_SUB_AttackFinished (1 + random());
			qc::ad_SUB_AttackFinished(1.0f + qbi::random());
			// else {
			goto s479888;
		}
		// if (random() < 0.2) {
		t0 = qbi::random() < 0.200000003f;
		if (!QI(t0)) goto s479888;
		// self.ad_attack_timer = ad_FALSE;
		QSETF(G->self, fld::ad_attack_timer, 479871, 0.0f);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479873, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_timer = ad_FALSE;
	QSETF(G->self, fld::ad_attack_timer, 479880, 0.0f);
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479882, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
s479888:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:802
void ad_WizardCheckAttack ()
{
	QCPP_ENTERF(10280, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.spawnflags & ad_MON_WIZARD_ABOVE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (!ad_enemy_vis) {
		if (!QI(G->ad_enemy_vis))
		{
			// ad_SUB_switchEnemyTarget();
			qc::ad_SUB_switchEnemyTarget();
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
		t0 = E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
		if (QI(t0))
		{
			t1 = E(G->self)->height > 0.0f;
		}
		if (t0 && t1)
		{
			// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
			t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
			if (QI(t0))
			{
				// self.enemy = self.ad_enemytarget;
				QSETI(G->self, fld::enemy, 479911, E(G->self)->ad_enemytarget);
			}
			// if (!ad_enemy_vis) return;
		}
	}
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479927, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(ad_SUB_entEnemyTarget()) ) {
	t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::ad_visblocked(QI(QF(qc::ad_SUB_entEnemyTarget())));
	}
	if (t0 || F(OFS_RETURN))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (E(G->self)->ad_attack_state != G->TRUE_)
		{
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 479940, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		QSETF(G->self, fld::ad_attack_chance, 479945, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479950, 0.600000024f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479955, 0.200000003f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 479958, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479964, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_enemy_range == ad_RANGE_MID) {
	if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s479982;
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 479972, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_state != ad_AS_SLIDING) {
	if (E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)
	{
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 479978, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
	}
	// };
s479982:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:870
void ad_SkullWizCheckAttack ()
{
	QCPP_ENTERF(10281, 3);
	float t0;
	// if (self.ad_enemydist < ad_MONAI_MELEESKULLW && !self.ad_bodystatic) {
	if (E(G->self)->ad_enemydist < G->QVR_WPNFLAG_SSG_SPENT_ && !E(G->self)->ad_bodystatic)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479990, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_TURRET;
	QSETF(G->self, fld::ad_attack_state, 479993, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 480006, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:898
void ad_LostCheckAttack ()
{
	QCPP_ENTERF(10282, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = QI(E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_);
	if (t0)
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (QF(t0) && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = QI(qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f);
		if (t0)
		{
			// self.enemy = self.ad_enemytarget;
			t1 = QF(QCPP_ADDRESS(G->self, fld::enemy, 480028));
			QCPP_STOREP(QI(t1), E(G->self)->ad_enemytarget);
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEELOSTSOUL,ad_FALSE)) {
	}
	t0 = QI(qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f);
	if (t0)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 480035, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < ad_MONAI_RANGELOSTNEAR) {
	if (E(G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_)
	{
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 480041, G->VR_ATT_DAGGER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_enemydist > ad_MONAI_RANGELOSTFAR) {
	if (E(G->self)->ad_enemydist > G->GH_HOLD_SPEED_)
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 480047, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis && self.ad_lostsearch == ad_FALSE) {
	t0 = QI(!G->ad_enemy_vis);
	if (t0)
	{
		t1 = E(G->self)->ad_lostsearch == G->cVR_OffHand;
	}
	if (QF(t0) && t1)
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
		QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
		QSETF(G->self, fld::ideal_yaw, 480062, F(OFS_RETURN));
		// self.ad_lostsearch = ad_TRUE;
		QSETF(G->self, fld::ad_lostsearch, 480064, G->TRUE_);
		// self.ad_lostenemy = self.enemy;
		QSETI(G->self, fld::ad_lostenemy, 480067, E(G->self)->enemy);
		// self.ad_losttimer = time + ad_MONAI_LOSTTIMER + random()*5;
		t0 = QI(G->time + G->VR_GRAB_AMMO_POUCH_);
		t1 = qbi::random() * 5.0f;
		t0 = QI(QF(t0) + t1);
		QSETF(G->self, fld::ad_losttimer, 480073, QF(t0));
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		QSETI(G->self, fld::ad_movetarget, 480075, G->world);
		QSETI(G->self, fld::goalentity, 480077, G->world);
		QSETI(G->self, fld::enemy, 480079, G->world);
		// self.ad_th_altstand();
		QCALLD(E(G->self)->ad_th_altstand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.view_ofs, '0 0 24')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = QI(qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->view_ofs, glm::vec3(0.0f, 0.0f, 24.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480097, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else self.ad_attack_state = ad_AS_SLIDING;
			goto s480105;
		}
		QSETF(G->self, fld::ad_attack_state, 480100, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480103, G->VR_ATT_DAGGER_);
	// };
s480105:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:964
void ad_JimCheckAttack ()
{
	QCPP_ENTERF(10283, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480126, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI(t0))
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 480144, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480151, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480156, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480161, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480164, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
			if (!QI(t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished(2.0f + qbi::random());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				QSETF(G->self, fld::ad_attack_state, 480182, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480195;
		QSETF(G->self, fld::ad_attack_state, 480190, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480193, G->VR_ATT_DAGGER_);
	// };
s480195:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1020
void ad_SweeperCheckAttack ()
{
	QCPP_ENTERF(10284, 2);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis && self.ad_enemylastseen < (time - 20) ) {
	t0 = !G->ad_enemy_vis;
	if (QI(t0))
	{
		t1 = E(G->self)->ad_enemylastseen < (G->time - 20.0f);
	}
	if (t0 && t1)
	{
		// self.ad_enemyexit = ad_TRUE;
		QSETF(G->self, fld::ad_enemyexit, 480203, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_weaponstate = ad_TRUE;  // Mines/Lasers
			QSETF(G->self, fld::ad_weaponstate, 480223, G->TRUE_);
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480225, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI(t0))
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 480243, E(G->self)->ad_enemytarget);
		}
		// if (self.ad_attack_finished < time && ad_enemy_vis) {
	}
	if ((E(G->self)->ad_attack_finished < G->time) && G->ad_enemy_vis)
	{
		// if (self.ad_enemydist < ad_MONAI_RANGESWEEPER) {
		if (E(G->self)->ad_enemydist < G->VR_THROW_MISSILE_SPEED_)
		{
			// self.ad_weaponstate = ad_FALSE; // Fire plasma
			QSETF(G->self, fld::ad_weaponstate, 480252, 0.0f);
			// ad_SUB_AttackFinished(1);  // Relentless attacks
			qc::ad_SUB_AttackFinished(1.0f);
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480256, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// traceline(self.origin, self.origin + '0 0 -1024', ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, -1024.0f), G->TRUE_, G->self);
		// self.distance = fabs(vlen(trace_endpos - self.origin));
		F(OFS_RETURN) = qbi::fabs(qbi::vlen(G->trace_endpos - E(G->self)->origin));
		QSETF(G->self, fld::distance, 480271, F(OFS_RETURN));
		// if (self.distance > ad_MONAI_RANGEMINESWEEPER) {
		if (E(G->self)->distance > G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// self.ad_weaponstate = ad_TRUE; // Fire Mines
			QSETF(G->self, fld::ad_weaponstate, 480276, G->TRUE_);
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480281, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range >= ad_RANGE_MID) {
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480294;
		QSETF(G->self, fld::ad_attack_state, 480289, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480292, G->VR_ATT_DAGGER_);
	// };
s480294:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1085
void ad_SentinelCheckAttack ()
{
	QCPP_ENTERF(10285, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = QI(E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_);
	if (t0)
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (QF(t0) && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = QI(qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f);
		if (t0)
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 480313, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = QI(qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished(1);
			qc::ad_SUB_AttackFinished(1.0f);
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480327, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1116
void ad_TurretbCheckAttack ()
{
	QCPP_ENTERF(10286, 12);
	int t0;
	glm::vec3 v0;
	// self.ad_finaldest = self.angles;
	QSETV3(G->self, fld::ad_finaldest, 480332, E(G->self)->angles);
	// self.ad_finaldest_x = -self.ad_finaldest_x;
	QSETF(G->self, fld::ad_finaldest, 480336, 0.0f - E(G->self)->ad_finaldest.x);
	// if ( !ad_visang(self.enemy, '0 0 0', self.ad_finaldest, ad_FALSE) ) return;
	t0 = QI(qc::ad_visang(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->ad_finaldest, G->cVR_OffHand));
	if (!t0)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_move_state = self.enemy.origin;
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_move_state, 480348, v0);
	// if (self.ad_enemydist < self.distance)
	if (E(G->self)->ad_enemydist < E(G->self)->distance)
	{
		// self.ad_attack_timer = time + self.waitmin;
		QSETF(G->self, fld::ad_attack_timer, 480356, G->time + E(G->self)->waitmin);
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// ad_SUB_AttackFinished(1);
		qc::ad_SUB_AttackFinished(1.0f);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 480363, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1151
void ad_CenturionCheckAttack ()
{
	QCPP_ENTERF(10287, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480386, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI(t0))
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 480404, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480411, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480416, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480421, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480424, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
			if (!QI(t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished(2.0f + qbi::random());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				QSETF(G->self, fld::ad_attack_state, 480442, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480455;
		QSETF(G->self, fld::ad_attack_state, 480450, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480453, G->VR_ATT_DAGGER_);
	// };
s480455:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1206
void ad_GargoyleCheckAttack ()
{
	QCPP_ENTERF(10288, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480476, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI(t0))
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 480494, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480501, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480506, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480511, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480514, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
			if (!QI(t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished(2.0f + qbi::random());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				QSETF(G->self, fld::ad_attack_state, 480532, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480545;
		QSETF(G->self, fld::ad_attack_state, 480540, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480543, G->VR_ATT_DAGGER_);
	// };
s480545:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1262
void ad_GauntCheckAttack ()
{
	QCPP_ENTERF(10289, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480566, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI(t0))
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 480584, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480591, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480596, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480601, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480604, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
			t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
			if (!QI(t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished(2.0f + qbi::random());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				QSETF(G->self, fld::ad_attack_state, 480622, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480635;
		QSETF(G->self, fld::ad_attack_state, 480630, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480633, G->VR_ATT_DAGGER_);
	// };
s480635:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1318
void ad_FishCheckAttack ()
{
	QCPP_ENTERF(10290, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 480641, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1334
void ad_EelCheckAttack ()
{
	QCPP_ENTERF(10291, 3);
	float t0;
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
		t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
			if (G->ad_enemy_range != G->cVR_OffHand)
			{
				qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			}
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480664, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	}
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480679;
		QSETF(G->self, fld::ad_attack_state, 480674, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480677, G->VR_ATT_DAGGER_);
	// };
s480679:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1360
void ad_WraithCheckAttack ()
{
	QCPP_ENTERF(10292, 1);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480700, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E(E(G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI(t0))
	{
		t1 = E(G->self)->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget(QI(QF(E(G->self)->enemy)), E(G->self)->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.ad_enemytarget;
			QSETI(G->self, fld::enemy, 480718, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = qc::ad_visblocked_wide(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
			if (G->ad_enemy_range != G->cVR_OffHand)
			{
				qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			}
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480735, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.ad_movespeed < 0) {
	}
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (E(G->self)->ad_attack_state != G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_state, 480744, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range >= ad_RANGE_MID) {
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480757;
		QSETF(G->self, fld::ad_attack_state, 480752, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480755, G->VR_ATT_DAGGER_);
	// };
s480757:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1421
void ad_MinotaurCheckAttack ()
{
	QCPP_ENTERF(10293, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if ( !(self.spawnflags & ad_MON_MINOTAUR_MINIONS) && self.ad_movespeed >= 0) {
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (QI(t0))
	{
		t1 = E(G->self)->ad_movespeed >= 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health < self.max_health*0.5 && !self.ad_attack_rage) {
		t1 = E(G->self)->max_health * 0.5f;
		t0 = E(G->self)->health < t1;
		if (QI(t0))
		{
			t1 = !E(G->self)->ad_attack_rage;
		}
		if (t0 && t1)
		{
			// self.ad_attack_rage = ad_TRUE;
			QSETF(G->self, fld::ad_attack_rage, 480775, G->TRUE_);
			// self.ad_th_charge(); // Short howl at the sky
			QCALLD(E(G->self)->ad_th_charge);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR,ad_MONAI_MELEEZTALL)) {
	}
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 480785, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 480804, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_rage) {
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (E(G->self)->ad_attack_state != G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_state, 480813, G->TRUE_);
		}
		// if (!ad_enemy_vis) return;
		if (!QI(G->ad_enemy_vis))
		{
			QCPP_LEAVE(); return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_infront(self.enemy) || random() < 0.1) {
		t0 = !qc::ad_infront(QI(QF(E(G->self)->enemy)));
		if (!QI(t0))
		{
			t1 = qbi::random() < 0.100000001f;
		}
		if (!(t0 || t1)) goto s480935;
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (2 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(2.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 480838, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480935;
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 480845, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if ( !(self.spawnflags & ad_MON_MINOTAUR_MINIONS) && random() < 0.35) {
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (QI(t0))
	{
		t1 = qbi::random() < 0.349999994f;
	}
	if (t0 && t1)
	{
		// if ( self.jump_flag < time && ad_infront(self.enemy)) {
		t0 = E(G->self)->jump_flag < G->time;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::ad_infront(QI(QF(E(G->self)->enemy)));
		}
		if (t0 && F(OFS_RETURN))
		{
			// if (!ad_visblocked_wide(self.enemy, self.view_ofs, VR_AD_ViewOfs(self.enemy)) ) {
			QSETV(OFS_RETURN, qc::VR_AD_ViewOfs(QI(QF(E(G->self)->enemy))));
			t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->view_ofs, QV(OFS_RETURN));
			if (!QI(t0))
			{
				// if (self.enemy.origin_z <= self.origin_z) {
				t1 = E(G->self)->origin.z;
				if (E(E(G->self)->enemy)->origin.z <= t1)
				{
					// if (self.ad_enemydist > self.ad_jumprange_x &&
					t1 = E(G->self)->ad_jumprange.x;
					t0 = E(G->self)->ad_enemydist > t1;
					if (QI(t0))
					{
						// self.ad_enemydist < self.ad_jumprange_y) {
						t1 = E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.y;
					}
					if (t0 && t1)
					{
						// ad_SUB_AttackFinished (random());
						qc::ad_SUB_AttackFinished(qbi::random());
						// self.ad_jumptouch = world; // Reset last object touched
						QSETI(G->self, fld::ad_jumptouch, 480888, G->world);
						// self.count = 0;   // Number of times jumped
						QSETF(G->self, fld::count, 480890, 0.0f);
						// self.ad_th_jump ();
						QCALLD(E(G->self)->ad_th_jump);
						// return;
						QCPP_LEAVE(); return;
					}
					// if (time < self.ad_attack_finished) {
				}
			}
		}
	}
	if (G->time < E(G->self)->ad_attack_finished)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 480901, F(OFS_RETURN));
		// if (random() < 0.15 && self.ad_enemydist > ad_MONAI_RANGEMINOTAUR) {
		t0 = qbi::random() < 0.150000006f;
		if (QI(t0))
		{
			t1 = E(G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_;
		}
		if (t0 && t1)
		{
			// self.ad_attack_sidedeny = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random();
			QSETF(G->self, fld::ad_attack_sidedeny, 480913, t0);
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 480915, G->TRUE_);
			// else {
			goto s480935;
		}
		// if (self.ad_attack_sidedeny < time)
		if (!(E(G->self)->ad_attack_sidedeny < G->time)) goto s480935;
		// self.ad_attack_state = ad_AS_SIDESTEP;
		QSETF(G->self, fld::ad_attack_state, 480921, G->AID_PLASMA_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(2.0f + t0);
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 480933, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s480935:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1535
void ad_DroleCheckAttack ()
{
	QCPP_ENTERF(10294, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_movespeed >= 0) {
	if (E(G->self)->ad_movespeed >= 0.0f)
	{
		// if (self.health < self.max_health*0.7 && !self.ad_attack_rage) {
		t1 = E(G->self)->max_health * 0.699999988f;
		t0 = E(G->self)->health < t1;
		if (QI(t0))
		{
			t1 = !E(G->self)->ad_attack_rage;
		}
		if (t0 && t1)
		{
			// self.ad_attack_rage = ad_TRUE;
			QSETF(G->self, fld::ad_attack_rage, 480948, G->TRUE_);
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEEDROLE2,ad_MONAI_MELEEZTALL)) {
	}
	t0 = qc::ad_ai_checkmelee(G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 480955, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 480974, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_rage) {
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (E(G->self)->ad_attack_state != G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_state, 480983, G->TRUE_);
		}
		// if (!ad_enemy_vis) return;
		if (!QI(G->ad_enemy_vis))
		{
			QCPP_LEAVE(); return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
		QSETF(G->self, fld::ad_enemydist, 480994, F(OFS_RETURN));
		// if (self.ad_enemydist > ad_MONAI_RANGEDROLE && random() < 0.3) {
		t0 = E(G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_;
		if (QI(t0))
		{
			t1 = qbi::random() < 0.300000012f;
		}
		if (!(t0 && t1)) goto s481062;
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481012, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s481062;
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 481019, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) {
	if (G->time < E(G->self)->ad_attack_finished)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
		QSETF(G->self, fld::ad_enemydist, 481028, F(OFS_RETURN));
		// if (random() < 0.15 && self.ad_enemydist > ad_MONAI_RANGEDROLE) {
		t0 = qbi::random() < 0.150000006f;
		if (QI(t0))
		{
			t1 = E(G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_;
		}
		if (t0 && t1)
		{
			// self.ad_attack_sidedeny = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random();
			QSETF(G->self, fld::ad_attack_sidedeny, 481040, t0);
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 481042, G->TRUE_);
			// else {
			goto s481062;
		}
		// if (self.ad_attack_sidedeny < time)
		if (!(E(G->self)->ad_attack_sidedeny < G->time)) goto s481062;
		// self.ad_attack_state = ad_AS_SIDESTEP;
		QSETF(G->self, fld::ad_attack_state, 481048, G->AID_PLASMA_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 481060, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s481062:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1628
void ad_DGuardQCheckAttack ()
{
	QCPP_ENTERF(10295, 2);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEDGUARDQ,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481076, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed > 0) {
	if (E(G->self)->ad_movespeed > 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished ((1.4 * random()) + 0.8);
		t0 = 1.39999998f * qbi::random();
		qc::ad_SUB_AttackFinished(t0 + 0.800000012f);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481095, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist > ad_MONAI_CHARGEDGARDQ1 &&
	t0 = E(G->self)->ad_enemydist > G->VR_SA_BEHIND_;
	if (QI(t0))
	{
		// self.ad_enemydist < ad_MONAI_CHARGEDGARDQ2) {
		t1 = E(G->self)->ad_enemydist < G->ad_MONAI_CHARGEDGARDQ2;
	}
	if (t0 && t1)
	{
		// if (time > self.ad_attack_finished && random() < 0.2) {
		t0 = G->time > E(G->self)->ad_attack_finished;
		if (QI(t0))
		{
			t1 = qbi::random() < 0.200000003f;
		}
		if (t0 && t1)
		{
			// ad_SUB_AttackFinished ((1.4 * random()) + 0.8);
			t0 = 1.39999998f * qbi::random();
			qc::ad_SUB_AttackFinished(t0 + 0.800000012f);
			// self.ad_th_missile ();
			QCALLD(E(G->self)->ad_th_missile);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_th_charge ();
		QCALLD(E(G->self)->ad_th_charge);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist > ad_MONAI_RANGEDGARDQ) {
	if (E(G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (random() < 0.5) {
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// ad_SUB_AttackFinished ((1.4 * random()) + 0.8);
			t0 = 1.39999998f * qbi::random();
			qc::ad_SUB_AttackFinished(t0 + 0.800000012f);
			// self.ad_th_missile ();
			QCALLD(E(G->self)->ad_th_missile);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1684
void ad_DSergeantCheckAttack ()
{
	QCPP_ENTERF(10296, 2);
	float t0;
	int t1;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481149, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 10', ad_FALSE)) return;
		t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 10.0f), G->cVR_OffHand);
		if (!QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481172, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) {
	if (G->time < E(G->self)->ad_attack_finished)
	{
		// self.height = fabs(self.origin_z - self.enemy.origin_z);
		F(OFS_RETURN) = qbi::fabs(E(G->self)->origin.z - E(E(G->self)->enemy)->origin.z);
		QSETF(G->self, fld::height, 481183, F(OFS_RETURN));
		// if (ad_ai_checkmelee(ad_MONAI_CHARGEFLAIL,ad_FALSE) && self.height < ad_MONAI_CHARGEZAXIS
		t0 = qc::ad_ai_checkmelee(G->VR_BUZZ_FLING_, G->cVR_OffHand);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->height < G->VR_MELEE_JUMP_);
		}
		t0 = t0 && QF(t1);
		// && self.ad_attack_timer < time) {
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_attack_timer < G->time);
		}
		if (!(t0 && QF(t1))) goto s481219;
		// if (self.ad_attack_finished < time) ad_SUB_AttackFinished (random());
		if (E(G->self)->ad_attack_finished < G->time)
		{
			qc::ad_SUB_AttackFinished(qbi::random());
		}
		// self.ad_th_charge ();
		QCALLD(E(G->self)->ad_th_charge);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 10', ad_FALSE)) return;
	t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 10.0f), G->cVR_OffHand);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 481217, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s481219:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1740
void ad_DLordCheckAttack ()
{
	QCPP_ENTERF(10297, 2);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481230, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
		t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand);
		if (!QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481253, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < ad_MONAI_RANGEDLORD && random() < 0.4) {
	t0 = E(G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_;
	if (QI(t0))
	{
		t1 = qbi::random() < 0.400000006f;
	}
	if (t0 && t1)
	{
		// ad_SUB_AttackFinished (3 + random()*2);
		t0 = qbi::random() * 2.0f;
		qc::ad_SUB_AttackFinished(3.0f + t0);
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481279, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist >= ad_MONAI_RANGEDLORD && random() < 0.6) {
	if (E(G->self)->ad_enemydist >= G->MAX_CHARMER_DISTANCE_ && qbi::random() < 0.600000024f)
	{
		// ad_SUB_AttackFinished (5 + random());
		qc::ad_SUB_AttackFinished(5.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481292, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1793
void ad_DPrinceCheckAttack ()
{
	QCPP_ENTERF(10298, 2);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481306, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_skill <= ad_SKILL_NORMAL) self.ad_attack_count = 6;
	if (G->ad_skill <= G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_count, 481320, 6.0f);
		// else self.ad_attack_count = 12;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_count, 481323, 12.0f);
		// if (self.enemy.flags & ad_FL_MONSTER) self.ad_weaponstate = 2;
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_weaponstate, 481330, 2.0f);
		// else if (self.enemy.origin_z > (self.origin_z+ad_MONAI_STEPLARGE))
	}
	else if (E(E(G->self)->enemy)->origin.z > (E(G->self)->origin.z + G->FL_MONSTER_))
	{
		// self.ad_weaponstate = 2;
		QSETF(G->self, fld::ad_weaponstate, 481339, 2.0f);
		// else if ( !(ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) )
	}
	else
	{
		t0 = qc::ad_HazardProjectile_CheckLimit(G->self, E(G->self)->ad_attack_count);
		if (!QI(t0))
		{
			// self.ad_weaponstate = 2;
			QSETF(G->self, fld::ad_weaponstate, 481347, 2.0f);
			// else if (self.ad_enemydist < ad_MONAI_RANGEDPRINCE) self.ad_weaponstate = 1;
		}
		else if (E(G->self)->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
		{
			QSETF(G->self, fld::ad_weaponstate, 481353, 1.0f);
			// else self.ad_weaponstate = 2;
		}
		else
		{
			QSETF(G->self, fld::ad_weaponstate, 481356, 2.0f);
			// if (self.ad_movespeed < 0) ad_SUB_AttackFinished (1 + random());
		}
	}
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		qc::ad_SUB_AttackFinished(1.0f + qbi::random());
		// else {
		// if (self.ad_weaponstate > 1) ad_SUB_AttackFinished (2 + random());
	}
	else if (E(G->self)->ad_weaponstate > 1.0f)
	{
		qc::ad_SUB_AttackFinished(2.0f + qbi::random());
		// else ad_SUB_AttackFinished (1 + random());
	}
	else
	{
		qc::ad_SUB_AttackFinished(1.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
	}
	QSETF(G->self, fld::ad_attack_state, 481375, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1849
void ad_DFuryCheckAttack ()
{
	QCPP_ENTERF(10299, 2);
	float t0, t1;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481388, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
		t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand);
		if (!QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481411, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < self.ad_jumprange_x) {
	t1 = E(G->self)->ad_jumprange.x;
	if (E(G->self)->ad_enemydist < t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481418, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( self.jump_flag < time && ad_infront(self.enemy) && !ad_visblocked(self.enemy) ) {
	t0 = E(G->self)->jump_flag < G->time && qc::ad_infront(QI(QF(E(G->self)->enemy)));
	if (QI(t0))
	{
		t1 = !qc::ad_visblocked(QI(QF(E(G->self)->enemy)));
	}
	if (t0 && t1)
	{
		// if (self.enemy.origin_z <= self.origin_z) {
		t1 = E(G->self)->origin.z;
		if (E(E(G->self)->enemy)->origin.z <= t1)
		{
			// if (self.ad_enemydist > self.ad_jumprange_x &&
			t1 = E(G->self)->ad_jumprange.x;
			t0 = E(G->self)->ad_enemydist > t1;
			if (QI(t0))
			{
				// self.ad_enemydist < self.ad_jumprange_y) {
				t1 = E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.y;
			}
			if (t0 && t1)
			{
				// ad_SUB_AttackFinished (random());
				qc::ad_SUB_AttackFinished(qbi::random());
				// self.ad_jumptouch = world;  // Reset last object touched
				QSETI(G->self, fld::ad_jumptouch, 481452, G->world);
				// self.count = 0;    // Number of times jumped
				QSETF(G->self, fld::count, 481454, 0.0f);
				// if (random() < 0.65) self.ad_th_jump ();
				t0 = qbi::random() < 0.649999976f;
				if (QI(t0))
				{
					QCALLD(E(G->self)->ad_th_jump);
					// return;
					QCPP_LEAVE(); return;
				}
				// else self.ad_th_charge ();
				QCALLD(E(G->self)->ad_th_charge);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (time < self.ad_attack_finished) return;
		}
	}
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		QSETF(G->self, fld::ad_attack_chance, 481479, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 481484, 0.400000006f);
		// else if (ad_enemy_range > ad_RANGE_NEAR && self.jump_flag == ad_LARGE_TIMER) self.ad_attack_chance = 0.4;
	}
	else
	{
		if (G->ad_enemy_range > G->TRUE_ && E(G->self)->jump_flag == G->ad_LARGE_TIMER)
		{
			QSETF(G->self, fld::ad_attack_chance, 481493, 0.400000006f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 481498, 0.0500000007f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 481501, 0.0f);
			// if (random () < self.ad_attack_chance) self.ad_attack_state = ad_AS_MISSILE;
		}
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		QSETF(G->self, fld::ad_attack_state, 481507, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1923
void ad_JusticeCheckAttack ()
{
	QCPP_ENTERF(10300, 5);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy.flags & ad_FL_MONSTER) {
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_enemydist > self.ad_meleerange) self.ad_attack_state = ad_AS_MISSILE;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_meleerange)
		{
			QSETF(G->self, fld::ad_attack_state, 481519, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481522, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = QI(qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f);
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = QI(2.0f * qbi::random());
		qc::ad_SUB_AttackFinished(1.0f + QF(t0));
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481541, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEJUSTICE,ad_FALSE)) {
	t0 = QI(qc::ad_ai_checkmelee(G->MAX_CHARMER_DISTANCE_, G->cVR_OffHand) != 0.0f);
	if (t0)
	{
		// if (self.ad_enemydist > ad_MONAI_CLOSEJUSTICE && random() < 0.5) {
		t0 = QI(E(G->self)->ad_enemydist > G->VR_SHOVE_MINSPEED_);
		if (t0)
		{
			t1 = qbi::random() < 0.5f;
		}
		if (QF(t0) && t1)
		{
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 481556, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481562, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = QI(qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		QCPP_LEAVE(); return;
	}
	// if ( self.jump_flag < time && ad_infront(self.enemy) && !ad_visblocked(self.enemy) ) {
	t0 = QI(E(G->self)->jump_flag < G->time);
	if (t0)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(E(G->self)->enemy)));
	}
	t0 = QI(QF(t0) && F(OFS_RETURN));
	if (t0)
	{
		t1 = !qc::ad_visblocked(QI(QF(E(G->self)->enemy)));
	}
	if (QF(t0) && t1)
	{
		// if (self.enemy.origin_z <= self.origin_z) {
		if (E(E(G->self)->enemy)->origin.z <= E(G->self)->origin.z)
		{
			// if (self.ad_enemydist > self.ad_jumprange_x &&
			t1 = E(G->self)->ad_jumprange.x;
			t0 = QI(E(G->self)->ad_enemydist > t1);
			if (t0)
			{
				// self.ad_enemydist < self.ad_jumprange_y) {
				t1 = E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.y;
			}
			if (QF(t0) && t1)
			{
				// ad_SUB_AttackFinished (random());
				qc::ad_SUB_AttackFinished(qbi::random());
				// self.ad_jumptouch = world;  // Reset last object touched
				QSETI(G->self, fld::ad_jumptouch, 481608, G->world);
				// self.count = 0;    // Number of times jumped
				QSETF(G->self, fld::count, 481610, 0.0f);
				// self.ad_th_jump ();
				QCALLD(E(G->self)->ad_th_jump);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (self.ad_enemydist < ad_MONAI_RANGEJUSTICE) return;
		}
	}
	if (E(G->self)->ad_enemydist < G->VR_THROW_MISSILE_SPEED_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 481619, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2000
void ad_BaronCheckAttack ()
{
	QCPP_ENTERF(10301, 5);
	float t1;
	int t0;
	// if (self.enemy.flags & ad_FL_MONSTER) {
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_enemydist > self.ad_meleerange) self.ad_attack_state = ad_AS_MISSILE;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_meleerange)
		{
			QSETF(G->self, fld::ad_attack_state, 481634, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481637, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = QI(qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f);
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = QI(2.0f * qbi::random());
		qc::ad_SUB_AttackFinished(1.0f + QF(t0));
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481656, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.flags & ad_FL_CLIENT && self.enemy.ad_moditems & ad_IT_ARTBLASTBELT)
	t0 = QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(E(G->self)->enemy)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (QF(t0) && t1)
	{
		// self.ad_attack_chance = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::ad_attack_chance, 481670, F(OFS_RETURN));
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 481673, 0.0f);
		// if (self.ad_enemydist < ad_MONAI_MELEEBARON && self.ad_attack_chance < 0.5) {
	}
	t0 = QI(E(G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_);
	if (t0)
	{
		t1 = E(G->self)->ad_attack_chance < 0.5f;
	}
	if (QF(t0) && t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481682, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = QI(qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if ( self.jump_flag < time && ad_infront(self.enemy) ) {
	t0 = QI(E(G->self)->jump_flag < G->time);
	if (t0)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(E(G->self)->enemy)));
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// if (self.enemy.origin_z <= self.origin_z) {
		if (E(E(G->self)->enemy)->origin.z <= E(G->self)->origin.z)
		{
			// if (self.ad_enemydist > self.ad_jumprange_x &&
			t1 = E(G->self)->ad_jumprange.x;
			t0 = QI(E(G->self)->ad_enemydist > t1);
			if (t0)
			{
				// self.ad_enemydist < self.ad_jumprange_y) {
				t1 = E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.y;
			}
			if (QF(t0) && t1)
			{
				// ad_SUB_AttackFinished (random());
				qc::ad_SUB_AttackFinished(qbi::random());
				// self.ad_jumptouch = world;  // Reset last object touched
				QSETI(G->self, fld::ad_jumptouch, 481716, G->world);
				// self.count = 0;    // Number of times jumped
				QSETF(G->self, fld::count, 481718, 0.0f);
				// self.ad_th_jump ();
				QCALLD(E(G->self)->ad_th_jump);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (time < self.ad_attack_finished) return;
		}
	}
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 481727, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + random());
	qc::ad_SUB_AttackFinished(1.0f + qbi::random());
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2076
void ad_DCrossCheckAttack ()
{
	QCPP_ENTERF(10302, 1);
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481740, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) return;
		t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481757, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_NEAR || self.ad_enemymaxdist) {
	if ((G->ad_enemy_range == G->TRUE_) || E(G->self)->ad_enemymaxdist)
	{
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
		t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (!QI(t0))
		{
			// self.ad_attack_state = ad_AS_SLIDING;
			QSETF(G->self, fld::ad_attack_state, 481770, G->VR_ATT_DAGGER_);
			// self.ad_th_slide ();
			QCALLD(E(G->self)->ad_th_slide);
			// else {
			goto s481782;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481775, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_th_missile ();
		QCALLD(E(G->self)->ad_th_missile);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_STRAIGHT;
	QSETF(G->self, fld::ad_attack_state, 481780, G->TRUE_);
	// };
s481782:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2121
void ad_ZombiekCheckAttack ()
{
	QCPP_ENTERF(10303, 1);
	float t0;
	int t1;
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481790, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481800, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_chance = 0.3 + ad_skill*0.1;
	QSETF(G->self, fld::ad_attack_chance, 481809, 0.300000012f + (G->ad_skill * 0.100000001f));
	// if (random() < self.ad_attack_chance) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// if (self.ad_enemydist > self.ad_jumprange_x && self.ad_enemydist < self.ad_jumprange_y) {
		t1 = QI(E(G->self)->ad_jumprange.x);
		t0 = E(G->self)->ad_enemydist > QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.y);
		}
		if (t0 && QF(t1))
		{
			// ad_SUB_AttackFinished (2 + random()*2);
			t0 = qbi::random() * 2.0f;
			qc::ad_SUB_AttackFinished(2.0f + t0);
			// self.ad_jumptouch = world;   // Reset last object touched
			QSETI(G->self, fld::ad_jumptouch, 481828, G->world);
			// self.count = 0;     // Number of times jumped
			QSETF(G->self, fld::count, 481830, 0.0f);
			// self.ad_attack_state = ad_AS_JUMP; // JUMP JUMP JUMP!
			QSETF(G->self, fld::ad_attack_state, 481832, G->AID_LAVA_NAILS_);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2159
void ad_BoilCheckAttack ()
{
	QCPP_ENTERF(10304, 1);
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < ad_MONAI_MELEEBOIL) self.ad_attack_state = ad_AS_MELEE;
	if (E(G->self)->ad_enemydist < G->VR_TD_FROM_)
	{
		QSETF(G->self, fld::ad_attack_state, 481840, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2170
void ad_SpawnCheckAttack ()
{
	QCPP_ENTERF(10305, 2);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEESPAWN,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481853, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481868, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) {
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		// self.ad_attack_chance = 0.9;
		QSETF(G->self, fld::ad_attack_chance, 481877, 0.899999976f);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 481879, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.2;
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 481884, 0.200000003f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05;
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 481889, 0.0500000007f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 481892, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2*random());
		qc::ad_SUB_AttackFinished(2.0f * qbi::random());
		// self.ad_jumptouch = world;   // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 481901, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 481903, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP; // JUMP JUMP JUMP!
		QSETF(G->self, fld::ad_attack_state, 481905, G->AID_LAVA_NAILS_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2224
void ad_DemonCheckAttack ()
{
	QCPP_ENTERF(10306, 3);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEDEMON,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481913, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481923, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.jump_flag < time) {
	if (E(G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->mins.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->maxs.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 481962, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// traceline(self.origin, self.origin + '0 0 256', ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, G->self);
		// self.height = fabs(vlen(trace_endpos - self.origin));
		F(OFS_RETURN) = qbi::fabs(qbi::vlen(G->trace_endpos - E(G->self)->origin));
		QSETF(G->self, fld::height, 481981, F(OFS_RETURN));
		// if (self.height < ad_MONAI_JUMPDEMONCHECK) return;
		if (E(G->self)->height < G->VR_HANDGUARD_MAIN_)
		{
			QCPP_LEAVE(); return;
		}
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 481988, E(G->self)->origin);
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.pos1);
		QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->pos1);
		QSETF(G->self, fld::ideal_yaw, 481995, F(OFS_RETURN));
		// if (!ad_walkmove(self.ideal_yaw, 16)) {
		t0 = qc::ad_walkmove(E(G->self)->ideal_yaw, 16.0f);
		if (!QI(t0))
		{
			// setorigin(self, self.pos1);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
			// return;
			QCPP_LEAVE(); return;
		}
		// setorigin(self, self.pos1);   // walkmove successful, move demon back
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
		// self.ad_jumptouch = world;    // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482009, G->world);
		// self.count = 0;      // Number of times jumped
		QSETF(G->self, fld::count, 482011, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;  // JUMP JUMP JUMP!
		QSETF(G->self, fld::ad_attack_state, 482013, G->AID_LAVA_NAILS_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2283
void ad_ScorpionCheckAttack ()
{
	QCPP_ENTERF(10307, 3);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESCORPION,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482021, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished(2.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 482039, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_SCORPION_STINGER) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (!ad_visblocked_wide(self, self.ad_attack_offset, VR_AD_ViewOfs(self.enemy))) return;
		QSETV(OFS_RETURN, qc::VR_AD_ViewOfs(QI(QF(E(G->self)->enemy))));
		t0 = qc::ad_visblocked_wide(G->self, E(G->self)->ad_attack_offset, QV(OFS_RETURN));
		if (!QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.jump_flag < time) {
		if (!(E(G->self)->jump_flag < G->time)) goto s482112;
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482067, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_jumprange.y)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482079, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482081, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482083, G->AID_LAVA_NAILS_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		QSETF(G->self, fld::ad_attack_chance, 482088, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 482093, 0.600000024f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 482098, 0.200000003f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 482101, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished(2.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 482110, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
s482112:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2339
void ad_DogCheckAttack ()
{
	QCPP_ENTERF(10308, 3);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEDOG,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482118, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482128, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.jump_flag < time) {
	if (E(G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->mins.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->maxs.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482167, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_jumprange.y)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E(E(G->self)->enemy)->origin.z > E(G->self)->origin.z)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_jumptouch = world;   // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482185, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 482187, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482189, G->AID_LAVA_NAILS_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2383
void ad_SpiderCheckAttack ()
{
	QCPP_ENTERF(10309, 3);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482197, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI(G->ad_enemy_vis))
		{
			QCPP_LEAVE(); return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::ad_visblocked(QI(QF(E(G->self)->enemy)));
		}
		if (t0 || F(OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E(G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				QSETF(G->self, fld::ad_attack_state, 482219, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482226, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482231, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482236, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482239, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482248, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482329;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482329;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482256, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482329;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482329;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482264, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.jump_flag < time) {
	if (E(G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->mins.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->maxs.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482305, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_jumprange.y)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E(E(G->self)->enemy)->origin.z > E(G->self)->origin.z)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482323, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482325, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482327, G->AID_LAVA_NAILS_);
	}
	// };
s482329:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2460
void ad_SteelclawCheckAttack ()
{
	QCPP_ENTERF(10310, 3);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESTEELCLAW,ad_FALSE) && random() < 0.5) {
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qbi::random() < 0.5f;
	}
	if (t0 && t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482340, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_visblocked_wide(self, self.ad_attack_offset, VR_AD_ViewOfs(self.enemy))) return;
	QSETV(OFS_RETURN, qc::VR_AD_ViewOfs(QI(QF(E(G->self)->enemy))));
	t0 = qc::ad_visblocked_wide(G->self, E(G->self)->ad_attack_offset, QV(OFS_RETURN));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.jump_flag < time) {
	if (E(G->self)->jump_flag < G->time)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482358, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_jumprange.y)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482370, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482372, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482374, G->AID_LAVA_NAILS_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2491
void ad_ElfCheckAttack ()
{
	QCPP_ENTERF(10311, 3);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEELF,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482382, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_ELF_MAGIC) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI(G->ad_enemy_vis))
		{
			QCPP_LEAVE(); return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::ad_visblocked(QI(QF(E(G->self)->enemy)));
		}
		if (t0 || F(OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E(G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				QSETF(G->self, fld::ad_attack_state, 482404, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482411, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482416, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482421, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482424, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482433, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482514;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482514;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482441, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482514;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482514;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482449, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.jump_flag < time) {
	if (E(G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->mins.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->maxs.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482490, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_jumprange.y)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E(E(G->self)->enemy)->origin.z > E(G->self)->origin.z)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482508, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482510, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482512, G->AID_LAVA_NAILS_);
	}
	// };
s482514:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2568
void ad_VorelingCheckAttack ()
{
	QCPP_ENTERF(10312, 3);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482520, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI(G->ad_enemy_vis))
		{
			QCPP_LEAVE(); return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::ad_visblocked(QI(QF(E(G->self)->enemy)));
		}
		if (t0 || F(OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E(G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				QSETF(G->self, fld::ad_attack_state, 482542, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482549, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482554, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482559, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482562, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482571, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482652;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482652;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482579, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482652;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482652;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482587, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.jump_flag < time) {
	if (E(G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->mins.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->maxs.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482628, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_jumprange.y)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E(E(G->self)->enemy)->origin.z > E(G->self)->origin.z)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_jumptouch = world;   // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482646, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 482648, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482650, G->AID_LAVA_NAILS_);
	}
	// };
s482652:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:2646
void ad_SwamplingCheckAttack ()
{
	QCPP_ENTERF(10313, 3);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESWAMPLING,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 482658, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_SWAMPLING_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI(G->ad_enemy_vis))
		{
			QCPP_LEAVE(); return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E(G->self)->ad_attack_finished)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qc::ad_visblocked(QI(QF(E(G->self)->enemy)));
		}
		if (t0 || F(OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E(G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				QSETF(G->self, fld::ad_attack_state, 482680, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482687, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482692, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482697, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482700, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482709, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482790;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482790;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482717, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482790;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482790;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482725, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.jump_flag < time) {
	if (E(G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->mins.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E(G->self)->origin.z + E(G->self)->maxs.z;
		t1 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E(E(G->self)->enemy)->size.z)))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482766, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_jumprange.y)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E(E(G->self)->enemy)->origin.z > E(G->self)->origin.z)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_jumptouch = world;   // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 482784, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 482786, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482788, G->AID_LAVA_NAILS_);
	}
	// };
s482790:
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_CheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckAttack ();
	QCPP_DONEG();
}
void ad_SoldierCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SoldierCheckAttack ();
	QCPP_DONEG();
}
void ad_PyroCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_PyroCheckAttack ();
	QCPP_DONEG();
}
void ad_ShamCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_ShamCheckAttack ();
	QCPP_DONEG();
}
void ad_GugCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_GugCheckAttack ();
	QCPP_DONEG();
}
void ad_BogLordCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_BogLordCheckAttack ();
	QCPP_DONEG();
}
void ad_SeekerCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SeekerCheckAttack ();
	QCPP_DONEG();
}
void ad_SantaCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SantaCheckAttack ();
	QCPP_DONEG();
}
void ad_RaindeerCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_RaindeerCheckAttack ();
	QCPP_DONEG();
}
void ad_SnowmanCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SnowmanCheckAttack ();
	QCPP_DONEG();
}
void ad_GolemCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_GolemCheckAttack ();
	QCPP_DONEG();
}
void ad_ShalCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_ShalCheckAttack ();
	QCPP_DONEG();
}
void ad_EliminatorCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_EliminatorCheckAttack ();
	QCPP_DONEG();
}
void ad_DeflectorCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DeflectorCheckAttack ();
	QCPP_DONEG();
}
void ad_DefenderCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DefenderCheckAttack ();
	QCPP_DONEG();
}
void ad_FloydCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_FloydCheckAttack ();
	QCPP_DONEG();
}
void ad_OgreCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_OgreCheckAttack ();
	QCPP_DONEG();
}
void ad_OgreHamCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_OgreHamCheckAttack ();
	QCPP_DONEG();
}
void ad_FreddieCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_FreddieCheckAttack ();
	QCPP_DONEG();
}
void ad_WizardCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_WizardCheckAttack ();
	QCPP_DONEG();
}
void ad_SkullWizCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SkullWizCheckAttack ();
	QCPP_DONEG();
}
void ad_LostCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_LostCheckAttack ();
	QCPP_DONEG();
}
void ad_JimCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_JimCheckAttack ();
	QCPP_DONEG();
}
void ad_SweeperCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SweeperCheckAttack ();
	QCPP_DONEG();
}
void ad_SentinelCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SentinelCheckAttack ();
	QCPP_DONEG();
}
void ad_TurretbCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_TurretbCheckAttack ();
	QCPP_DONEG();
}
void ad_CenturionCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_CenturionCheckAttack ();
	QCPP_DONEG();
}
void ad_GargoyleCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_GargoyleCheckAttack ();
	QCPP_DONEG();
}
void ad_GauntCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_GauntCheckAttack ();
	QCPP_DONEG();
}
void ad_FishCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_FishCheckAttack ();
	QCPP_DONEG();
}
void ad_EelCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_EelCheckAttack ();
	QCPP_DONEG();
}
void ad_WraithCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_WraithCheckAttack ();
	QCPP_DONEG();
}
void ad_MinotaurCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_MinotaurCheckAttack ();
	QCPP_DONEG();
}
void ad_DroleCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DroleCheckAttack ();
	QCPP_DONEG();
}
void ad_DGuardQCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DGuardQCheckAttack ();
	QCPP_DONEG();
}
void ad_DSergeantCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DSergeantCheckAttack ();
	QCPP_DONEG();
}
void ad_DLordCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DLordCheckAttack ();
	QCPP_DONEG();
}
void ad_DPrinceCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DPrinceCheckAttack ();
	QCPP_DONEG();
}
void ad_DFuryCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DFuryCheckAttack ();
	QCPP_DONEG();
}
void ad_JusticeCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_JusticeCheckAttack ();
	QCPP_DONEG();
}
void ad_BaronCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_BaronCheckAttack ();
	QCPP_DONEG();
}
void ad_DCrossCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DCrossCheckAttack ();
	QCPP_DONEG();
}
void ad_ZombiekCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_ZombiekCheckAttack ();
	QCPP_DONEG();
}
void ad_BoilCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_BoilCheckAttack ();
	QCPP_DONEG();
}
void ad_SpawnCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnCheckAttack ();
	QCPP_DONEG();
}
void ad_DemonCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DemonCheckAttack ();
	QCPP_DONEG();
}
void ad_ScorpionCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_ScorpionCheckAttack ();
	QCPP_DONEG();
}
void ad_DogCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_DogCheckAttack ();
	QCPP_DONEG();
}
void ad_SpiderCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpiderCheckAttack ();
	QCPP_DONEG();
}
void ad_SteelclawCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SteelclawCheckAttack ();
	QCPP_DONEG();
}
void ad_ElfCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_ElfCheckAttack ();
	QCPP_DONEG();
}
void ad_VorelingCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_VorelingCheckAttack ();
	QCPP_DONEG();
}
void ad_SwamplingCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_SwamplingCheckAttack ();
	QCPP_DONEG();
}
} // namespace qct
