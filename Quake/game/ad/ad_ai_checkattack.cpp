// ad_ai_checkattack.cpp -- the game code of QuakeC's ad/ad_ai_checkattack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/base.h"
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
		QSETF(G->self, fld::ad_attack_state, 478842, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 478862, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_chance, 478877, 0.899999976f);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 478879, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) {
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		// if (self.ad_th_melee) self.ad_attack_chance = 0.2;
		if (E(G->self)->ad_th_melee)
		{
			QSETF(G->self, fld::ad_attack_chance, 478886, 0.200000003f);
			// else self.ad_attack_chance = 0.4;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 478889, 0.400000006f);
			// else if (ad_enemy_range == ad_RANGE_MID) {
		}
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_th_melee) self.ad_attack_chance = 0.05;
		if (E(G->self)->ad_th_melee)
		{
			QSETF(G->self, fld::ad_attack_chance, 478896, 0.0500000007f);
			// else self.ad_attack_chance = 0.1;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 478899, 0.100000001f);
			// else self.ad_attack_chance = 0;
		}
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 478902, 0.0f);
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
		QSETF(G->self, fld::ad_attack_state, 478929, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype != ad_CT_MONARMYROCKET && ad_enemy_range == ad_RANGE_MELEE) {
	if ((E(G->self)->ad_classtype != G->ad_CT_MONARMYROCKET) && (G->ad_enemy_range == G->cVR_OffHand))
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 478937, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETV3(G->self, fld::oldorigin, 478962, E(G->self)->origin);
			// if (ad_walkmove(self.angles_y+180, 16)) {
			t0 = qc::ad_walkmove(E(G->self)->angles.y + 180.0f, 16.0f) != 0.0f;
			if (QI(t0))
			{
				// setorigin(self, self.oldorigin);
				QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
				// self.ad_attack_state = ad_AS_MELEE;
				QSETF(G->self, fld::ad_attack_state, 478973, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_chance, 478993, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 478998, 0.400000006f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479003, 0.0500000007f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 479006, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479012, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::lefty, 479029, !E(G->self)->lefty);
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
		QSETF(G->self, fld::ad_attack_state, 479042, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479056, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
	QSETF(G->self, fld::ad_attack_state, 479087, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479095, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETF(G->self, fld::ad_attack_state, 479121, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				t0 = qc::VR_MeleeArc_Launch() != 0.0f;
				if (!QI(t0)) goto s479131;
				QCALLD(E(G->self)->ad_th_melee);
				// return;
				QCPP_LEAVE(); return;
			}
			// else self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 479129, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
s479131:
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
			QSETF(G->self, fld::ad_attack_chance, 479142, F(OFS_RETURN));
			// else {
			// self.ad_attack_chance = 0.1 + (ad_skill * 0.1);
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 479147, 0.100000001f + (G->ad_skill * 0.100000001f));
			// if (random() < self.ad_attack_chance) self.ad_attack_state = ad_AS_MISSILE;
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			QSETF(G->self, fld::ad_attack_state, 479153, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else { self.ad_attack_state = ad_AS_MELEE; if (VR_MeleeArc_Launch()) self.ad_th_melee (); } // AD support: melee arc: facing away, it turns first (ad_ai_run_mel
		QSETF(G->self, fld::ad_attack_state, 479156, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_chance, 479180, F(OFS_RETURN));
		// else self.ad_attack_chance = 0.0 + (ad_skill * 0.2);
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 479184, G->ad_skill * 0.200000003f);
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
		QSETF(G->self, fld::ad_attack_state, 479196, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (!QI(t0)) goto s479206;
		QCALLD(E(G->self)->ad_th_melee);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479204, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s479206:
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
			QSETF(G->self, fld::ad_attack_state, 479215, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
			t0 = qc::VR_MeleeArc_Launch() != 0.0f;
			if (!QI(t0)) goto s479228;
			QCALLD(E(G->self)->ad_th_melee);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479223, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (1 + random());
		qc::ad_SUB_AttackFinished(1.0f + qbi::random());
		// return;
s479228:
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
	QSETF(G->self, fld::ad_attack_state, 479240, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479252, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479271, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_rage) {
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		// self.ad_attack_finished = time + 3;
		QSETF(G->self, fld::ad_attack_finished, 479278, G->time + 3.0f);
		// self.ad_attack_rage = ad_FALSE;
		QSETF(G->self, fld::ad_attack_rage, 479280, 0.0f);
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
	QSETF(G->self, fld::ad_attack_state, 479300, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479312, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479331, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
	QSETF(G->self, fld::ad_attack_state, 479345, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479357, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 479359, 0.0f);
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
	QSETF(G->self, fld::ad_attack_state, 479373, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
		QSETF(G->self, fld::ad_attack_state, 479385, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479415, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479445, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_enemydist, 479460, F(OFS_RETURN));
		// if (self.ad_enemydist > ad_MONAI_RANGESHAL) {
		if (E(G->self)->ad_enemydist > G->GH_HOLD_SPEED_)
		{
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 479465, G->TRUE_);
			// else {
			// if (time < self.ad_attack_finished) {
		}
		else if (G->time < E(G->self)->ad_attack_finished)
		{
			// if (self.ad_enemydist < ad_MONAI_RANGESHAL2)
			if (E(G->self)->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
			{
				// self.ad_attack_state = ad_AS_BACKWARD;
				QSETF(G->self, fld::ad_attack_state, 479474, G->FL_CLIENT_);
				// return;
				QCPP_LEAVE(); return;
			}
			// else self.ad_attack_state = ad_AS_SIDESTEP;
			QSETF(G->self, fld::ad_attack_state, 479477, G->AID_PLASMA_);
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
		QSETF(G->self, fld::ad_attack_chance, 479494, 0.899999976f);
		// self.ad_attack_finished = 0; // If enemy really close, constantly fire!
		QSETF(G->self, fld::ad_attack_finished, 479496, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // < 500
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479501, 0.400000006f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.1; // < 1000
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479506, 0.100000001f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 479509, 0.0f);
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
		QSETF(G->self, fld::ad_attack_state, 479527, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
	QSETF(G->self, fld::ad_attack_state, 479548, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
				QSETF(G->self, fld::ad_attack_state, 479574, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::ad_attack_count, 479584, F(OFS_RETURN));
			// if (ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) {
			t0 = qc::ad_HazardProjectile_CheckLimit(G->self, E(G->self)->ad_attack_count) != 0.0f;
			if (QI(t0))
			{
				// self.ad_attack_state = ad_AS_MELEE;
				QSETF(G->self, fld::ad_attack_state, 479591, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
	QSETF(G->self, fld::ad_attack_state, 479615, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479627, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479653, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch() != 0.0f;
		if (!QI(t0)) goto s479667;
		QCALLD(E(G->self)->ad_th_melee);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479661, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
s479667:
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
	QSETF(G->self, fld::ad_attack_state, 479686, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479697, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479716, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479733, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		if (!(E(G->self)->ad_enemydist < G->VR_THROW_MISSILE_SPEED_)) goto s479765;
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479754, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < self.ad_meleerange) {
	if (E(G->self)->ad_enemydist < E(G->self)->ad_meleerange)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 479762, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) {
s479765:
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
		QSETF(G->self, fld::ad_attack_state, 479781, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
	QSETF(G->self, fld::ad_attack_state, 479795, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + random());
	qc::ad_SUB_AttackFinished(1.0f + qbi::random());
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:739
void ad_FreddieCheckAttack ()
{
	QCPP_ENTERF(10279, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_state, 479815, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 479834, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETV3(G->self, fld::pos1, 479860, QV(OFS_RETURN));
		// self.lip = self.pos1 * v_forward;
		QSETF(G->self, fld::lip, 479864, qdot(E(G->self)->pos1, G->v_forward));
		// if (self.lip > 0.8) {
		if (E(G->self)->lip > 0.800000012f)
		{
			// self.cnt = 0;
			QSETF(G->self, fld::cnt, 479869, 0.0f);
			// self.ad_attack_timer = ad_TRUE;
			QSETF(G->self, fld::ad_attack_timer, 479871, G->TRUE_);
			// ad_SUB_AttackFinished (1 + random());
			qc::ad_SUB_AttackFinished(1.0f + qbi::random());
			// else {
			goto s479897;
		}
		// if (random() < 0.2) {
		t0 = qbi::random() < 0.200000003f;
		if (!QI(t0)) goto s479897;
		// self.ad_attack_timer = ad_FALSE;
		QSETF(G->self, fld::ad_attack_timer, 479880, 0.0f);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479882, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random();
		qc::ad_SUB_AttackFinished(1.0f + t0);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_timer = ad_FALSE;
	QSETF(G->self, fld::ad_attack_timer, 479889, 0.0f);
	// self.ad_attack_state = ad_AS_MISSILE;
	QSETF(G->self, fld::ad_attack_state, 479891, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	// };
s479897:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:802
void ad_WizardCheckAttack ()
{
	QCPP_ENTERF(10280, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
				QSETI(G->self, fld::enemy, 479920, E(G->self)->ad_enemytarget);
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
		QSETF(G->self, fld::ad_attack_state, 479936, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::ad_attack_state, 479949, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		QSETF(G->self, fld::ad_attack_chance, 479954, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479959, 0.600000024f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 479964, 0.200000003f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 479967, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 479973, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_enemy_range == ad_RANGE_MID) {
	if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s479991;
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 479981, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_state != ad_AS_SLIDING) {
	if (E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)
	{
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 479987, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
	}
	// };
s479991:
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
		QSETF(G->self, fld::ad_attack_state, 479999, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_TURRET;
	QSETF(G->self, fld::ad_attack_state, 480002, G->QVR_HS_RIGHT_HIP_HOLSTER_);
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
	QSETF(G->self, fld::ad_attack_state, 480015, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			t1 = QF(QCPP_ADDRESS(G->self, fld::enemy, 480037));
			QCPP_STOREP(QI(t1), E(G->self)->ad_enemytarget);
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEELOSTSOUL,ad_FALSE)) {
	}
	t0 = QI(qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f);
	if (t0)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 480044, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < ad_MONAI_RANGELOSTNEAR) {
	if (E(G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_)
	{
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 480050, G->VR_ATT_DAGGER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_enemydist > ad_MONAI_RANGELOSTFAR) {
	if (E(G->self)->ad_enemydist > G->GH_HOLD_SPEED_)
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 480056, G->TRUE_);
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
		QSETF(G->self, fld::ideal_yaw, 480071, F(OFS_RETURN));
		// self.ad_lostsearch = ad_TRUE;
		QSETF(G->self, fld::ad_lostsearch, 480073, G->TRUE_);
		// self.ad_lostenemy = self.enemy;
		QSETI(G->self, fld::ad_lostenemy, 480076, E(G->self)->enemy);
		// self.ad_losttimer = time + ad_MONAI_LOSTTIMER + random()*5;
		t0 = QI(G->time + G->VR_GRAB_AMMO_POUCH_);
		t1 = qbi::random() * 5.0f;
		t0 = QI(QF(t0) + t1);
		QSETF(G->self, fld::ad_losttimer, 480082, QF(t0));
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		QSETI(G->self, fld::ad_movetarget, 480084, G->world);
		QSETI(G->self, fld::goalentity, 480086, G->world);
		QSETI(G->self, fld::enemy, 480088, G->world);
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
			QSETF(G->self, fld::ad_attack_state, 480106, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else self.ad_attack_state = ad_AS_SLIDING;
			goto s480114;
		}
		QSETF(G->self, fld::ad_attack_state, 480109, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480112, G->VR_ATT_DAGGER_);
	// };
s480114:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:964
void ad_JimCheckAttack ()
{
	QCPP_ENTERF(10283, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_state, 480135, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETI(G->self, fld::enemy, 480153, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480160, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480165, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480170, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480173, 0.0f);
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
				QSETF(G->self, fld::ad_attack_state, 480191, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480204;
		QSETF(G->self, fld::ad_attack_state, 480199, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480202, G->VR_ATT_DAGGER_);
	// };
s480204:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1020
void ad_SweeperCheckAttack ()
{
	QCPP_ENTERF(10284, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
		QSETF(G->self, fld::ad_enemyexit, 480212, G->TRUE_);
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
			QSETF(G->self, fld::ad_weaponstate, 480232, G->TRUE_);
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480234, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETI(G->self, fld::enemy, 480252, E(G->self)->ad_enemytarget);
		}
		// if (self.ad_attack_finished < time && ad_enemy_vis) {
	}
	if ((E(G->self)->ad_attack_finished < G->time) && G->ad_enemy_vis)
	{
		// if (self.ad_enemydist < ad_MONAI_RANGESWEEPER) {
		if (E(G->self)->ad_enemydist < G->VR_THROW_MISSILE_SPEED_)
		{
			// self.ad_weaponstate = ad_FALSE; // Fire plasma
			QSETF(G->self, fld::ad_weaponstate, 480261, 0.0f);
			// ad_SUB_AttackFinished(1);  // Relentless attacks
			qc::ad_SUB_AttackFinished(1.0f);
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480265, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// traceline(self.origin, self.origin + '0 0 -1024', ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, -1024.0f), G->TRUE_, G->self);
		// self.distance = fabs(vlen(trace_endpos - self.origin));
		F(OFS_RETURN) = qbi::fabs(qbi::vlen(G->trace_endpos - E(G->self)->origin));
		QSETF(G->self, fld::distance, 480280, F(OFS_RETURN));
		// if (self.distance > ad_MONAI_RANGEMINESWEEPER) {
		if (E(G->self)->distance > G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// self.ad_weaponstate = ad_TRUE; // Fire Mines
			QSETF(G->self, fld::ad_weaponstate, 480285, G->TRUE_);
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 480290, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range >= ad_RANGE_MID) {
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480303;
		QSETF(G->self, fld::ad_attack_state, 480298, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480301, G->VR_ATT_DAGGER_);
	// };
s480303:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1085
void ad_SentinelCheckAttack ()
{
	QCPP_ENTERF(10285, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETI(G->self, fld::enemy, 480322, E(G->self)->ad_enemytarget);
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
			QSETF(G->self, fld::ad_attack_state, 480336, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
	QSETV3(G->self, fld::ad_finaldest, 480341, E(G->self)->angles);
	// self.ad_finaldest_x = -self.ad_finaldest_x;
	QSETF(G->self, fld::ad_finaldest, 480345, 0.0f - E(G->self)->ad_finaldest.x);
	// if ( !ad_visang(self.enemy, '0 0 0', self.ad_finaldest, ad_FALSE) ) return;
	t0 = QI(qc::ad_visang(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->ad_finaldest, G->cVR_OffHand));
	if (!t0)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_move_state = self.enemy.origin;
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_move_state, 480357, v0);
	// if (self.ad_enemydist < self.distance)
	if (E(G->self)->ad_enemydist < E(G->self)->distance)
	{
		// self.ad_attack_timer = time + self.waitmin;
		QSETF(G->self, fld::ad_attack_timer, 480365, G->time + E(G->self)->waitmin);
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// ad_SUB_AttackFinished(1);
		qc::ad_SUB_AttackFinished(1.0f);
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 480372, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1151
void ad_CenturionCheckAttack ()
{
	QCPP_ENTERF(10287, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_state, 480395, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETI(G->self, fld::enemy, 480413, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480420, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480425, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480430, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480433, 0.0f);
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
				QSETF(G->self, fld::ad_attack_state, 480451, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480464;
		QSETF(G->self, fld::ad_attack_state, 480459, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480462, G->VR_ATT_DAGGER_);
	// };
s480464:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1206
void ad_GargoyleCheckAttack ()
{
	QCPP_ENTERF(10288, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_state, 480485, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETI(G->self, fld::enemy, 480503, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480510, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480515, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480520, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480523, 0.0f);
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
				QSETF(G->self, fld::ad_attack_state, 480541, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480554;
		QSETF(G->self, fld::ad_attack_state, 480549, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480552, G->VR_ATT_DAGGER_);
	// };
s480554:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1262
void ad_GauntCheckAttack ()
{
	QCPP_ENTERF(10289, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_state, 480575, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETI(G->self, fld::enemy, 480593, E(G->self)->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 480600, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480605, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 480610, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 480613, 0.0f);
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
				QSETF(G->self, fld::ad_attack_state, 480631, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480644;
		QSETF(G->self, fld::ad_attack_state, 480639, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480642, G->VR_ATT_DAGGER_);
	// };
s480644:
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
		QSETF(G->self, fld::ad_attack_state, 480650, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::ad_attack_state, 480673, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	}
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480688;
		QSETF(G->self, fld::ad_attack_state, 480683, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480686, G->VR_ATT_DAGGER_);
	// };
s480688:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1360
void ad_WraithCheckAttack ()
{
	QCPP_ENTERF(10292, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_state, 480709, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETI(G->self, fld::enemy, 480727, E(G->self)->ad_enemytarget);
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
			QSETF(G->self, fld::ad_attack_state, 480744, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::ad_attack_state, 480753, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range >= ad_RANGE_MID) {
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480766;
		QSETF(G->self, fld::ad_attack_state, 480761, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	QSETF(G->self, fld::ad_attack_state, 480764, G->VR_ATT_DAGGER_);
	// };
s480766:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1421
void ad_MinotaurCheckAttack ()
{
	QCPP_ENTERF(10293, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_rage, 480784, G->TRUE_);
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
		QSETF(G->self, fld::ad_attack_state, 480794, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 480813, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_rage) {
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (E(G->self)->ad_attack_state != G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_state, 480822, G->TRUE_);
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
		if (!(t0 || t1)) goto s480944;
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
		QSETF(G->self, fld::ad_attack_state, 480847, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s480944;
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 480854, G->TRUE_);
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
						QSETI(G->self, fld::ad_jumptouch, 480897, G->world);
						// self.count = 0;   // Number of times jumped
						QSETF(G->self, fld::count, 480899, 0.0f);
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
		QSETF(G->self, fld::ad_enemydist, 480910, F(OFS_RETURN));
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
			QSETF(G->self, fld::ad_attack_sidedeny, 480922, t0);
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 480924, G->TRUE_);
			// else {
			goto s480944;
		}
		// if (self.ad_attack_sidedeny < time)
		if (!(E(G->self)->ad_attack_sidedeny < G->time)) goto s480944;
		// self.ad_attack_state = ad_AS_SIDESTEP;
		QSETF(G->self, fld::ad_attack_state, 480930, G->AID_PLASMA_);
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
	QSETF(G->self, fld::ad_attack_state, 480942, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s480944:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1535
void ad_DroleCheckAttack ()
{
	QCPP_ENTERF(10294, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
			QSETF(G->self, fld::ad_attack_rage, 480957, G->TRUE_);
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEEDROLE2,ad_MONAI_MELEEZTALL)) {
	}
	t0 = qc::ad_ai_checkmelee(G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 480964, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 480983, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_rage) {
	if (E(G->self)->ad_attack_rage != 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (E(G->self)->ad_attack_state != G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_state, 480992, G->TRUE_);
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
		QSETF(G->self, fld::ad_enemydist, 481003, F(OFS_RETURN));
		// if (self.ad_enemydist > ad_MONAI_RANGEDROLE && random() < 0.3) {
		t0 = E(G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_;
		if (QI(t0))
		{
			t1 = qbi::random() < 0.300000012f;
		}
		if (!(t0 && t1)) goto s481071;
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
		QSETF(G->self, fld::ad_attack_state, 481021, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (!ad_enemy_vis) {
	if (!QI(G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s481071;
		// self.ad_attack_state = ad_AS_STRAIGHT;
		QSETF(G->self, fld::ad_attack_state, 481028, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) {
	if (G->time < E(G->self)->ad_attack_finished)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
		QSETF(G->self, fld::ad_enemydist, 481037, F(OFS_RETURN));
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
			QSETF(G->self, fld::ad_attack_sidedeny, 481049, t0);
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 481051, G->TRUE_);
			// else {
			goto s481071;
		}
		// if (self.ad_attack_sidedeny < time)
		if (!(E(G->self)->ad_attack_sidedeny < G->time)) goto s481071;
		// self.ad_attack_state = ad_AS_SIDESTEP;
		QSETF(G->self, fld::ad_attack_state, 481057, G->AID_PLASMA_);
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
	QSETF(G->self, fld::ad_attack_state, 481069, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s481071:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1628
void ad_DGuardQCheckAttack ()
{
	QCPP_ENTERF(10295, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
		QSETF(G->self, fld::ad_attack_state, 481085, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481104, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481158, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481181, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) {
	if (G->time < E(G->self)->ad_attack_finished)
	{
		// self.height = fabs(self.origin_z - self.enemy.origin_z);
		F(OFS_RETURN) = qbi::fabs(E(G->self)->origin.z - E(E(G->self)->enemy)->origin.z);
		QSETF(G->self, fld::height, 481192, F(OFS_RETURN));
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
		if (!(t0 && QF(t1))) goto s481228;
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
	QSETF(G->self, fld::ad_attack_state, 481226, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
s481228:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1740
void ad_DLordCheckAttack ()
{
	QCPP_ENTERF(10297, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
		QSETF(G->self, fld::ad_attack_state, 481239, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481262, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481288, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist >= ad_MONAI_RANGEDLORD && random() < 0.6) {
	if (E(G->self)->ad_enemydist >= G->MAX_CHARMER_DISTANCE_ && qbi::random() < 0.600000024f)
	{
		// ad_SUB_AttackFinished (5 + random());
		qc::ad_SUB_AttackFinished(5.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481301, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481315, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_count, 481329, 6.0f);
		// else self.ad_attack_count = 12;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_count, 481332, 12.0f);
		// if (self.enemy.flags & ad_FL_MONSTER) self.ad_weaponstate = 2;
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_weaponstate, 481339, 2.0f);
		// else if (self.enemy.origin_z > (self.origin_z+ad_MONAI_STEPLARGE))
	}
	else if (E(E(G->self)->enemy)->origin.z > (E(G->self)->origin.z + G->FL_MONSTER_))
	{
		// self.ad_weaponstate = 2;
		QSETF(G->self, fld::ad_weaponstate, 481348, 2.0f);
		// else if ( !(ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) )
	}
	else
	{
		t0 = qc::ad_HazardProjectile_CheckLimit(G->self, E(G->self)->ad_attack_count);
		if (!QI(t0))
		{
			// self.ad_weaponstate = 2;
			QSETF(G->self, fld::ad_weaponstate, 481356, 2.0f);
			// else if (self.ad_enemydist < ad_MONAI_RANGEDPRINCE) self.ad_weaponstate = 1;
		}
		else if (E(G->self)->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
		{
			QSETF(G->self, fld::ad_weaponstate, 481362, 1.0f);
			// else self.ad_weaponstate = 2;
		}
		else
		{
			QSETF(G->self, fld::ad_weaponstate, 481365, 2.0f);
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
	QSETF(G->self, fld::ad_attack_state, 481384, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481397, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481420, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_enemydist < self.ad_jumprange_x) {
	t1 = E(G->self)->ad_jumprange.x;
	if (E(G->self)->ad_enemydist < t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481427, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETI(G->self, fld::ad_jumptouch, 481461, G->world);
				// self.count = 0;    // Number of times jumped
				QSETF(G->self, fld::count, 481463, 0.0f);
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
		QSETF(G->self, fld::ad_attack_chance, 481488, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 481493, 0.400000006f);
		// else if (ad_enemy_range > ad_RANGE_NEAR && self.jump_flag == ad_LARGE_TIMER) self.ad_attack_chance = 0.4;
	}
	else
	{
		if (G->ad_enemy_range > G->TRUE_ && E(G->self)->jump_flag == G->ad_LARGE_TIMER)
		{
			QSETF(G->self, fld::ad_attack_chance, 481502, 0.400000006f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 481507, 0.0500000007f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 481510, 0.0f);
			// if (random () < self.ad_attack_chance) self.ad_attack_state = ad_AS_MISSILE;
		}
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		QSETF(G->self, fld::ad_attack_state, 481516, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_checkattack.qc:1923
void ad_JusticeCheckAttack ()
{
	QCPP_ENTERF(10300, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy.flags & ad_FL_MONSTER) {
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_enemydist > self.ad_meleerange) self.ad_attack_state = ad_AS_MISSILE;
		if (E(G->self)->ad_enemydist > E(G->self)->ad_meleerange)
		{
			QSETF(G->self, fld::ad_attack_state, 481528, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481531, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481550, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::ad_attack_state, 481565, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481571, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETI(G->self, fld::ad_jumptouch, 481617, G->world);
				// self.count = 0;    // Number of times jumped
				QSETF(G->self, fld::count, 481619, 0.0f);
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
	QSETF(G->self, fld::ad_attack_state, 481628, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::ad_attack_state, 481643, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		QSETF(G->self, fld::ad_attack_state, 481646, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481665, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_chance, 481679, F(OFS_RETURN));
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 481682, 0.0f);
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
		QSETF(G->self, fld::ad_attack_state, 481691, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETI(G->self, fld::ad_jumptouch, 481725, G->world);
				// self.count = 0;    // Number of times jumped
				QSETF(G->self, fld::count, 481727, 0.0f);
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
	QSETF(G->self, fld::ad_attack_state, 481736, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481749, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481766, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
			QSETF(G->self, fld::ad_attack_state, 481779, G->VR_ATT_DAGGER_);
			// self.ad_th_slide ();
			QCALLD(E(G->self)->ad_th_slide);
			// else {
			goto s481791;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 481784, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_th_missile ();
		QCALLD(E(G->self)->ad_th_missile);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_state = ad_AS_STRAIGHT;
	QSETF(G->self, fld::ad_attack_state, 481789, G->TRUE_);
	// };
s481791:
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
		QSETF(G->self, fld::ad_attack_state, 481799, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481809, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_chance = 0.3 + ad_skill*0.1;
	QSETF(G->self, fld::ad_attack_chance, 481818, 0.300000012f + (G->ad_skill * 0.100000001f));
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
			QSETI(G->self, fld::ad_jumptouch, 481837, G->world);
			// self.count = 0;     // Number of times jumped
			QSETF(G->self, fld::count, 481839, 0.0f);
			// self.ad_attack_state = ad_AS_JUMP; // JUMP JUMP JUMP!
			QSETF(G->self, fld::ad_attack_state, 481841, G->AID_LAVA_NAILS_);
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
		QSETF(G->self, fld::ad_attack_state, 481849, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481862, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481877, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_chance, 481886, 0.899999976f);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 481888, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.2;
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 481893, 0.200000003f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05;
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 481898, 0.0500000007f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 481901, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2*random());
		qc::ad_SUB_AttackFinished(2.0f * qbi::random());
		// self.ad_jumptouch = world;   // Reset last object touched
		QSETI(G->self, fld::ad_jumptouch, 481910, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 481912, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP; // JUMP JUMP JUMP!
		QSETF(G->self, fld::ad_attack_state, 481914, G->AID_LAVA_NAILS_);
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
		QSETF(G->self, fld::ad_attack_state, 481922, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 481932, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_enemydist, 481971, F(OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E(G->self)->ad_enemydist < E(G->self)->ad_jumprange.x)
		{
			QCPP_LEAVE(); return;
		}
		// traceline(self.origin, self.origin + '0 0 256', ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, G->self);
		// self.height = fabs(vlen(trace_endpos - self.origin));
		F(OFS_RETURN) = qbi::fabs(qbi::vlen(G->trace_endpos - E(G->self)->origin));
		QSETF(G->self, fld::height, 481990, F(OFS_RETURN));
		// if (self.height < ad_MONAI_JUMPDEMONCHECK) return;
		if (E(G->self)->height < G->VR_HANDGUARD_MAIN_)
		{
			QCPP_LEAVE(); return;
		}
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 481997, E(G->self)->origin);
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.pos1);
		QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->pos1);
		QSETF(G->self, fld::ideal_yaw, 482004, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482018, G->world);
		// self.count = 0;      // Number of times jumped
		QSETF(G->self, fld::count, 482020, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;  // JUMP JUMP JUMP!
		QSETF(G->self, fld::ad_attack_state, 482022, G->AID_LAVA_NAILS_);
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
		QSETF(G->self, fld::ad_attack_state, 482030, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 482048, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
		if (!(E(G->self)->jump_flag < G->time)) goto s482121;
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 482076, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482088, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482090, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482092, G->AID_LAVA_NAILS_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		QSETF(G->self, fld::ad_attack_chance, 482097, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		QSETF(G->self, fld::ad_attack_chance, 482102, 0.600000024f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_attack_chance, 482107, 0.200000003f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 482110, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished(2.0f + qbi::random());
		// self.ad_attack_state = ad_AS_MISSILE;
		QSETF(G->self, fld::ad_attack_state, 482119, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
s482121:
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
		QSETF(G->self, fld::ad_attack_state, 482127, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_attack_state, 482137, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_enemydist, 482176, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482194, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 482196, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482198, G->AID_LAVA_NAILS_);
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
		QSETF(G->self, fld::ad_attack_state, 482206, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETF(G->self, fld::ad_attack_state, 482228, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482235, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482240, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482245, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482248, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482257, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482338;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482338;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482265, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482338;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482338;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482273, G->VR_ATT_DAGGER_);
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
		QSETF(G->self, fld::ad_enemydist, 482314, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482332, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482334, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482336, G->AID_LAVA_NAILS_);
	}
	// };
s482338:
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
		QSETF(G->self, fld::ad_attack_state, 482349, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
		QSETF(G->self, fld::ad_enemydist, 482367, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482379, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482381, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482383, G->AID_LAVA_NAILS_);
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
		QSETF(G->self, fld::ad_attack_state, 482391, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETF(G->self, fld::ad_attack_state, 482413, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482420, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482425, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482430, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482433, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482442, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482523;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482523;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482450, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482523;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482523;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482458, G->VR_ATT_DAGGER_);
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
		QSETF(G->self, fld::ad_enemydist, 482499, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482517, G->world);
		// self.count = 0;    // Number of times jumped
		QSETF(G->self, fld::count, 482519, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482521, G->AID_LAVA_NAILS_);
	}
	// };
s482523:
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
		QSETF(G->self, fld::ad_attack_state, 482529, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETF(G->self, fld::ad_attack_state, 482551, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482558, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482563, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482568, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482571, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482580, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482661;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482661;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482588, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482661;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482661;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482596, G->VR_ATT_DAGGER_);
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
		QSETF(G->self, fld::ad_enemydist, 482637, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482655, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 482657, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482659, G->AID_LAVA_NAILS_);
	}
	// };
s482661:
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
		QSETF(G->self, fld::ad_attack_state, 482667, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
				QSETF(G->self, fld::ad_attack_state, 482689, G->TRUE_);
				// self.ad_th_run ();
				QCALLD(E(G->self)->ad_th_run);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			QSETF(G->self, fld::ad_attack_chance, 482696, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482701, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			QSETF(G->self, fld::ad_attack_chance, 482706, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_chance, 482709, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished(2.0f + qbi::random());
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 482718, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			goto s482799;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E(G->self)->ad_attack_state != G->TRUE_)) goto s482799;
			// self.ad_attack_state = ad_AS_STRAIGHT;
			QSETF(G->self, fld::ad_attack_state, 482726, G->TRUE_);
			// self.ad_th_run ();
			QCALLD(E(G->self)->ad_th_run);
			// else {
			goto s482799;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E(G->self)->ad_attack_state != G->VR_ATT_DAGGER_)) goto s482799;
		// self.ad_attack_state = ad_AS_SLIDING;
		QSETF(G->self, fld::ad_attack_state, 482734, G->VR_ATT_DAGGER_);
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
		QSETF(G->self, fld::ad_enemydist, 482775, F(OFS_RETURN));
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
		QSETI(G->self, fld::ad_jumptouch, 482793, G->world);
		// self.count = 0;     // Number of times jumped
		QSETF(G->self, fld::count, 482795, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		QSETF(G->self, fld::ad_attack_state, 482797, G->AID_LAVA_NAILS_);
	}
	// };
s482799:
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
