// ad_ai_checkattack.cpp -- the game code of QuakeC's ad/ad_ai_checkattack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_checkattack.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int enemy = 75;
constexpr int ad_finaldest = 3068;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_CheckAttack = 10261;
constexpr int ad_SoldierCheckAttack = 10262;
constexpr int ad_PyroCheckAttack = 10263;
constexpr int ad_ShamCheckAttack = 10264;
constexpr int ad_BogLordCheckAttack = 10266;
constexpr int ad_SeekerCheckAttack = 10267;
constexpr int ad_SantaCheckAttack = 10268;
constexpr int ad_RaindeerCheckAttack = 10269;
constexpr int ad_SnowmanCheckAttack = 10270;
constexpr int ad_GolemCheckAttack = 10271;
constexpr int ad_ShalCheckAttack = 10272;
constexpr int ad_EliminatorCheckAttack = 10273;
constexpr int ad_DeflectorCheckAttack = 10274;
constexpr int ad_DefenderCheckAttack = 10275;
constexpr int ad_FloydCheckAttack = 10276;
constexpr int ad_OgreCheckAttack = 10277;
constexpr int ad_OgreHamCheckAttack = 10278;
constexpr int ad_FreddieCheckAttack = 10279;
constexpr int ad_WizardCheckAttack = 10280;
constexpr int ad_SkullWizCheckAttack = 10281;
constexpr int ad_LostCheckAttack = 10282;
constexpr int ad_JimCheckAttack = 10283;
constexpr int ad_SweeperCheckAttack = 10284;
constexpr int ad_SentinelCheckAttack = 10285;
constexpr int ad_TurretbCheckAttack = 10286;
constexpr int ad_CenturionCheckAttack = 10287;
constexpr int ad_GargoyleCheckAttack = 10288;
constexpr int ad_GauntCheckAttack = 10289;
constexpr int ad_FishCheckAttack = 10290;
constexpr int ad_EelCheckAttack = 10291;
constexpr int ad_WraithCheckAttack = 10292;
constexpr int ad_MinotaurCheckAttack = 10293;
constexpr int ad_DroleCheckAttack = 10294;
constexpr int ad_DGuardQCheckAttack = 10295;
constexpr int ad_DSergeantCheckAttack = 10296;
constexpr int ad_DLordCheckAttack = 10297;
constexpr int ad_DPrinceCheckAttack = 10298;
constexpr int ad_DFuryCheckAttack = 10299;
constexpr int ad_JusticeCheckAttack = 10300;
constexpr int ad_DCrossCheckAttack = 10302;
constexpr int ad_ZombiekCheckAttack = 10303;
constexpr int ad_BoilCheckAttack = 10304;
constexpr int ad_SpawnCheckAttack = 10305;
constexpr int ad_DemonCheckAttack = 10306;
constexpr int ad_ScorpionCheckAttack = 10307;
constexpr int ad_DogCheckAttack = 10308;
constexpr int ad_SpiderCheckAttack = 10309;
constexpr int ad_SteelclawCheckAttack = 10310;
constexpr int ad_ElfCheckAttack = 10311;
constexpr int ad_VorelingCheckAttack = 10312;
constexpr int ad_SwamplingCheckAttack = 10313;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_checkattack.qc:16
void ad_CheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckAttack);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE) && self.ad_th_melee) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	if (t0 && E (G->self)->ad_th_melee.bits ())
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (self.ad_movespeed < 0 && self.ad_th_missile) {
	if ((E (G->self)->ad_movespeed < 0.0f) && E (G->self)->ad_th_missile.bits ())
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!self.ad_th_missile) return;
	if (!E (G->self)->ad_th_missile)
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) {
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		// self.ad_attack_chance = 0.9;
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// self.ad_attack_finished = 0;
		game::self ().set (&qfields::ad_attack_finished, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) {
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		// if (self.ad_th_melee) self.ad_attack_chance = 0.2;
		if (E (G->self)->ad_th_melee)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0.4;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
			// else if (ad_enemy_range == ad_RANGE_MID) {
		}
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_th_melee) self.ad_attack_chance = 0.05;
		if (E (G->self)->ad_th_melee)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
			// else self.ad_attack_chance = 0.1;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.100000001f);
			// else self.ad_attack_chance = 0;
		}
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2*random());
		qc::ad_SUB_AttackFinished (game::self (), 2.0f * qbi::random ());
		// self.ad_th_missile ();
		QCALLD (E (G->self)->ad_th_missile);
	}
	// };
}

// ad/ad_ai_checkattack.qc:76
void ad_SoldierCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SoldierCheckAttack);
	float t0;
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_classtype != ad_CT_MONARMYROCKET && ad_enemy_range == ad_RANGE_MELEE) {
	if ((E (G->self)->ad_classtype != G->ad_CT_MONARMYROCKET) && (G->ad_enemy_range == G->cVR_OffHand))
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = qc::ad_visxray (game::self (),
	                     Ent (QI (E (G->self)->enemy.bits ())),
	                     E (G->self)->ad_attack_offset,
	                     glm::vec3 (0.0f, 0.0f, 0.0f),
	                     G->cVR_OffHand);
	if (!QI (t0))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONARMYROCKET) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONARMYROCKET)
	{
		// if (ad_ai_checkmelee(ad_MONAI_RANGEARMYR,ad_FALSE)) {
		t0 = qc::ad_ai_checkmelee (game::self (), G->QVR_VRBITS0_OFFHAND_RELOADING_, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			// self.oldorigin = self.origin;
			game::self ().set (&qfields::oldorigin, E (G->self)->origin);
			// if (ad_walkmove(self.angles_y+180, 16)) {
			t0 = qc::ad_walkmove (game::self (), E (G->self)->angles.y + 180.0f, 16.0f) != 0.0f;
			if (QI (t0))
			{
				// setorigin(self, self.oldorigin);
				bi::setorigin (G->self, E (G->self)->oldorigin);
				// self.ad_attack_state = ad_AS_MELEE;
				game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
				if (QI (t0))
				{
					QCALLD (E (G->self)->ad_th_melee);
				}
				// return;
				return;
			}
			// else setorigin(self, self.oldorigin);
			bi::setorigin (G->self, E (G->self)->oldorigin);
		}
		// if (time < self.ad_attack_finished) return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (self.ad_classtype == ad_CT_MONARMYROCKET) ad_SUB_AttackFinished (2 + random());
		if (E (G->self)->ad_classtype == G->ad_CT_MONARMYROCKET)
		{
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			// else ad_SUB_AttackFinished (1 + random());
		}
		else
		{
			qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
			// if (random() < 0.3) self.lefty = !self.lefty;
		}
		t0 = qbi::random () < 0.300000012f;
		if (QI (t0))
		{
			game::self ().set (&qfields::lefty, !E (G->self)->lefty);
		}
		// };
	}
}

// ad/ad_ai_checkattack.qc:138
void ad_PyroCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PyroCheckAttack);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_RANGEPYRO,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// };
}

// ad/ad_ai_checkattack.qc:154
void ad_ShamCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ShamCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM,ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_enemydist > ad_MONAI_SHAMRANGE && !self.ad_attack_sniper) return;
	if (E (G->self)->ad_enemydist > G->VR_TRAILER_CLEAN_RADIUS_ && !E (G->self)->ad_attack_sniper)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_SUB_AttackFinished (2 + (2*random()));
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + t0);
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_ai_checkattack.qc:206
void ad_BogLordCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BogLordCheckAttack);
	float t0;
	// if (self.ad_attack_rage > 0) {
	if (E (G->self)->ad_attack_rage > 0.0f)
	{
		// if (time > self.ad_attack_finished && ad_enemy_vis) {
		if ((G->time > E (G->self)->ad_attack_finished) && G->ad_enemy_vis)
		{
			// if (self.ad_attack_rage > random()) {
			t0 = E (G->self)->ad_attack_rage;
			t0 = t0 > qbi::random ();
			if (QI (t0))
			{
				// self.ad_attack_state = ad_AS_MELEE; if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight
				game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
				if (!QI (t0))
				{
					return;
				}
				QCALLD (E (G->self)->ad_th_melee);
				// return;
				return;
			}
			// else self.ad_attack_state = ad_AS_MISSILE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// if (ad_ai_checkmelee(ad_MONAI_BOGLORDMELEE,ad_MONAI_MELEEZTALL)) {
	}
	t0 = qc::ad_ai_checkmelee (game::self (), G->MAX_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.ad_attack_chance = random();
			F (OFS_RETURN) = qbi::random ();
			game::self ().set (&qfields::ad_attack_chance, F (OFS_RETURN));
			// else {
			// self.ad_attack_chance = 0.1 + (ad_skill * 0.1);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.100000001f + (G->ad_skill * 0.100000001f));
			// if (random() < self.ad_attack_chance) self.ad_attack_state = ad_AS_MISSILE;
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
		{
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// else { self.ad_attack_state = ad_AS_MELEE; if (VR_MeleeArc_Launch()) self.ad_th_melee (); } // AD support: melee arc: facing away, it turns first (ad_ai_run_mel
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.spawnflags & ad_MON_BOGL_STRONG) self.ad_attack_chance = random();
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::ad_attack_chance, F (OFS_RETURN));
		// else self.ad_attack_chance = 0.0 + (ad_skill * 0.2);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, G->ad_skill * 0.200000003f);
		// if (!self.ad_tethered) ad_SUB_AttackFinished (1 + 2*random());
	}
	if (!QI (E (G->self)->ad_tethered))
	{
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + t0);
	}
	// if (random() > self.ad_attack_chance) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) > E (G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (!QI (t0))
		{
			return;
		}
		QCALLD (E (G->self)->ad_th_melee);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_ai_checkattack.qc:270
void ad_SeekerCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SeekerCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELRAGESEEKER,ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// if (self.state == 0) {
		if (E (G->self)->state == 0.0f)
		{
			// self.ad_attack_state = ad_AS_MELEE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
			t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
			if (!QI (t0))
			{
				return;
			}
			QCALLD (E (G->self)->ad_th_melee);
			// return;
			return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (1 + random());
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:307
void ad_SantaCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SantaCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESANTA,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_SHOVE_MINSPEED_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_attack_rage) {
	if (self->ad_attack_rage != 0.0f)
	{
		// self.ad_attack_finished = time + 3;
		self.set (&qfields::ad_attack_finished, G->time + 3.0f);
		// self.ad_attack_rage = ad_FALSE;
		self.set (&qfields::ad_attack_rage, 0.0f);
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if ( ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0') ) return;
	t0 = qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 2.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:353
void ad_RaindeerCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RaindeerCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEERAINDEER,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 2.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:388
void ad_SnowmanCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SnowmanCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESNOWMAN,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_attack_finished = 0;
		self.set (&qfields::ad_attack_finished, 0.0f);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 2.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:415
void ad_GolemCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GolemCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_MELEEGOLEM) {
	if (E (G->self)->ad_enemydist < G->VR_SHOVE_MINSPEED_)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_GOLEMRANGE && random() < 0.3) {
	t0 = E (G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_;
	if (QI (t0))
	{
		t1 = qbi::random () < 0.300000012f;
	}
	if (t0 && t1)
	{
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + t0);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (!self.ad_th_missile) return;
	if (!E (G->self)->ad_th_missile)
	{
		return;
	}
	// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 24')) {
	t0 = qc::ad_visblocked_wide (game::self (),
	                             Ent (QI (E (G->self)->enemy.bits ())),
	                             E (G->self)->ad_attack_offset,
	                             glm::vec3 (0.0f, 0.0f, 24.0f));
	if (!QI (t0))
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (2 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + t0);
	}
	// };
}

// ad/ad_ai_checkattack.qc:450
void ad_ShalCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ShalCheckAttack);
	float t0, t1;
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (!(self.spawnflags & ad_MON_SHALRATH_MINIONS)) {
		if (!QI ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
		{
			// if (ad_visblocked(self.enemy)) return;
			t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
			if (QI (t0))
			{
				return;
			}
			// ad_SUB_AttackFinished (2*random());
			qc::ad_SUB_AttackFinished (self, 2.0f * qbi::random ());
			// else ad_SUB_AttackFinished (1 + 2*random());
		}
		else
		{
			t0 = 2.0f * qbi::random ();
			qc::ad_SUB_AttackFinished (self, 1.0f + t0);
			// self.ad_attack_state = ad_AS_MISSILE;
		}
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.spawnflags & ad_MON_SHALRATH_MINIONS && self.enemy.flags & ad_FL_CLIENT) {
	t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->TRUE_));
		// if (self.ad_enemydist > ad_MONAI_RANGESHAL) {
		if (self->ad_enemydist > G->GH_HOLD_SPEED_)
		{
			// self.ad_attack_state = ad_AS_STRAIGHT;
			self.set (&qfields::ad_attack_state, G->TRUE_);
			// else {
			// if (time < self.ad_attack_finished) {
		}
		else if (G->time < self->ad_attack_finished)
		{
			// if (self.ad_enemydist < ad_MONAI_RANGESHAL2)
			if (self->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
			{
				// self.ad_attack_state = ad_AS_BACKWARD;
				self.set (&qfields::ad_attack_state, G->FL_CLIENT_);
				// return;
				return;
			}
			// else self.ad_attack_state = ad_AS_SIDESTEP;
			self.set (&qfields::ad_attack_state, G->AID_PLASMA_);
			// return;
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
	}
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) {
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		// self.ad_attack_chance = 0.9; // < 120
		self.set (&qfields::ad_attack_chance, 0.899999976f);
		// self.ad_attack_finished = 0; // If enemy really close, constantly fire!
		self.set (&qfields::ad_attack_finished, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // < 500
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		self.set (&qfields::ad_attack_chance, 0.400000006f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.1; // < 1000
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::ad_attack_chance, 0.100000001f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		self.set (&qfields::ad_attack_chance, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < self->ad_attack_chance)
	{
		// if (self.spawnflags & ad_MON_SHALRATH_MINIONS) ad_SUB_AttackFinished (1 + 2*random());
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			t0 = 2.0f * qbi::random ();
			qc::ad_SUB_AttackFinished (self, 1.0f + t0);
			// else ad_SUB_AttackFinished (2*random());
		}
		else
		{
			qc::ad_SUB_AttackFinished (self, 2.0f * qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
		}
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:521
void ad_EliminatorCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EliminatorCheckAttack);
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR && !self.ad_attack_sniper) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && !self->ad_attack_sniper)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:543
void ad_DeflectorCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DeflectorCheckAttack);
	float t0, t1;
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_RANGEDEFLECT,ad_FALSE) && ad_infront(self.enemy) ) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_BUZZ_FLING_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (t0 && F (OFS_RETURN))
	{
		// if (self.ad_attack_timer < time) {
		if (E (G->self)->ad_attack_timer < G->time)
		{
			// if (self.spawnflags & ad_MON_DEFLECTOR_PLASMA) {
			if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// self.ad_attack_state = ad_AS_MELEE;
				game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
				if (QI (t0))
				{
					QCALLD (E (G->self)->ad_th_melee);
				}
				// return;
				return;
			}
			// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
			F (OFS_RETURN) = qc::ad_SpriteCount_Flame (E (G->self)->ad_proj_attqty);
			game::self ().set (&qfields::ad_attack_count, F (OFS_RETURN));
			// if (ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) {
			t0 = qc::ad_HazardProjectile_CheckLimit (G->self, E (G->self)->ad_attack_count) != 0.0f;
			if (QI (t0))
			{
				// self.ad_attack_state = ad_AS_MELEE;
				game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
				if (QI (t0))
				{
					QCALLD (E (G->self)->ad_th_melee);
				}
				// return;
				return;
			}
			// if (time < self.ad_attack_finished) return;
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR && !self.ad_attack_sniper) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && !E (G->self)->ad_attack_sniper)
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:590
void ad_DefenderCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DefenderCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_RANGEDEFSSG,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.enemy.ad_bouncegrenade) {
	if (E (E (G->self)->enemy)->ad_bouncegrenade != 0.0f)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (!QI (t0))
		{
			return;
		}
		QCALLD (E (G->self)->ad_th_melee);
		// };
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (game::self (), 1.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:628
void ad_FloydCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FloydCheckAttack);
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR && !self.ad_attack_sniper) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && !self->ad_attack_sniper)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:651
void ad_OgreCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_OgreCheckAttack);
	float t0;
	// if (self.ad_enemydist < self.ad_meleerange) {
	if (self->ad_enemydist < self->ad_meleerange)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!self.enemy.ad_bouncegrenade) {
	if (!QI (E (self->enemy)->ad_bouncegrenade))
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (self.ad_classtype == ad_CT_MONOGREFISH)
		if (self->ad_classtype == G->ad_CT_MONOGREFISH)
		{
			// ad_SUB_AttackFinished (1 + random());
			qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
			// };
			return;
		}
		// else ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
	}
	// };
}

// ad/ad_ai_checkattack.qc:694
void ad_OgreHamCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_OgreHamCheckAttack);
	float t0;
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.ad_enemydist < ad_MONAI_MELEEOGREHAM) {
		if (!(self->ad_enemydist < G->VR_THROW_MISSILE_SPEED_))
			goto s479765;
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_enemydist < self.ad_meleerange) {
	if (self->ad_enemydist < self->ad_meleerange)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
s479765:
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + random());
	qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
	// };
}

// ad/ad_ai_checkattack.qc:739
void ad_FreddieCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FreddieCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFREDDIE,ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// if (ad_skill < ad_SKILL_HARD || (ad_skill > ad_SKILL_NORMAL && random() < 0.7)) {
		t0 = G->ad_skill < G->VR_ATT_DAGGER_;
		if (!QI (t0))
		{
			t1 = G->ad_skill > G->TRUE_ && qbi::random () < 0.699999988f;
		}
		if (t0 || t1)
		{
			// self.ad_attack_state = ad_AS_MELEE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// if (self.ad_movespeed < 0) {
	}
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.ad_enemydist > ad_MONAI_RANGEFREDDIE && ad_skill > ad_SKILL_EASY) {
	if ((self->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_) && (G->ad_skill > G->cVR_OffHand))
	{
		// makevectors (self.angles);
		bi::makevectors (self->angles);
		// self.pos1 = normalize (self.enemy.origin - self.origin);
		self.set (&qfields::pos1, qbi::normalize (E (self->enemy)->origin - self->origin));
		// self.lip = self.pos1 * v_forward;
		self.set (&qfields::lip, qdot (self->pos1, G->v_forward));
		// if (self.lip > 0.8) {
		if (self->lip > 0.800000012f)
		{
			// self.cnt = 0;
			self.set (&qfields::cnt, 0.0f);
			// self.ad_attack_timer = ad_TRUE;
			self.set (&qfields::ad_attack_timer, G->TRUE_);
			// ad_SUB_AttackFinished (1 + random());
			qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
			// else {
			return;
		}
		// if (random() < 0.2) {
		t0 = qbi::random () < 0.200000003f;
		if (!QI (t0))
		{
			return;
		}
		// self.ad_attack_timer = ad_FALSE;
		self.set (&qfields::ad_attack_timer, 0.0f);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// };
		return;
	}
	// self.ad_attack_timer = ad_FALSE;
	self.set (&qfields::ad_attack_timer, 0.0f);
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:802
void ad_WizardCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WizardCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.spawnflags & ad_MON_WIZARD_ABOVE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (!ad_enemy_vis) {
		if (!QI (G->ad_enemy_vis))
		{
			// ad_SUB_switchEnemyTarget();
			qc::ad_SUB_switchEnemyTarget (game::self ());
			// return;
			return;
		}
		// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
		t0 = E (E (G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
		if (QI (t0))
		{
			t1 = E (G->self)->height > 0.0f;
		}
		if (t0 && t1)
		{
			// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
			t0 = qc::ad_SUB_setupEnemyTarget (game::self (),
			                                  Ent (QI (E (G->self)->enemy.bits ())),
			                                  E (G->self)->height,
			                                  G->VR_ATT_DAGGER_) != 0.0f;
			if (QI (t0))
			{
				// self.enemy = self.ad_enemytarget;
				game::self ().set (&qfields::enemy, E (G->self)->ad_enemytarget);
			}
			// if (!ad_enemy_vis) return;
		}
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(ad_SUB_entEnemyTarget()) ) {
	t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::ad_visblocked (game::self (), Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
	}
	if (t0 || F (OFS_RETURN))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (E (G->self)->ad_attack_state != G->TRUE_)
		{
			// self.ad_attack_state = ad_AS_STRAIGHT;
			game::self ().set (&qfields::ad_attack_state, G->TRUE_);
		}
		// return;
		return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
	{
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// else if (ad_enemy_range == ad_RANGE_MID) {
	if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E (G->self)->ad_attack_state != G->TRUE_))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// if (self.ad_attack_state != ad_AS_SLIDING) {
	if (E (G->self)->ad_attack_state != G->VR_ATT_DAGGER_)
	{
		// self.ad_attack_state = ad_AS_SLIDING;
		game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
	}
	// };
}

// ad/ad_ai_checkattack.qc:870
void ad_SkullWizCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SkullWizCheckAttack);
	float t0;
	// if (self.ad_enemydist < ad_MONAI_MELEESKULLW && !self.ad_bodystatic) {
	if (self->ad_enemydist < G->QVR_WPNFLAG_SSG_SPENT_ && !self->ad_bodystatic)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// else self.ad_attack_state = ad_AS_TURRET;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
	// };
}

// ad/ad_ai_checkattack.qc:898
void ad_LostCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LostCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = QI (E (E (G->self)->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_);
	if (t0)
	{
		t1 = E (G->self)->height > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = QI (qc::ad_SUB_setupEnemyTarget (game::self (),
		                                      Ent (QI (E (G->self)->enemy.bits ())),
		                                      E (G->self)->height,
		                                      G->VR_ATT_DAGGER_) != 0.0f);
		if (t0)
		{
			// self.enemy = self.ad_enemytarget;
			t1 = QF (QCPP_ADDRESS (G->self, fld::enemy, 480037));
			QCPP_STOREP (QI (t1), E (G->self)->ad_enemytarget);
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEELOSTSOUL,ad_FALSE)) {
	}
	t0 = QI (qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f);
	if (t0)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_RANGELOSTNEAR) {
	if (E (G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_)
	{
		// self.ad_attack_state = ad_AS_SLIDING;
		game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
		// return;
		return;
	}
	// else if (self.ad_enemydist > ad_MONAI_RANGELOSTFAR) {
	if (E (G->self)->ad_enemydist > G->GH_HOLD_SPEED_)
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
		// return;
		return;
	}
	// if (!ad_enemy_vis && self.ad_lostsearch == ad_FALSE) {
	t0 = QI (!G->ad_enemy_vis);
	if (t0)
	{
		t1 = E (G->self)->ad_lostsearch == G->cVR_OffHand;
	}
	if (QF (t0) && t1)
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (game::self ());
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->enemy)->origin - E (G->self)->origin));
		// self.ad_lostsearch = ad_TRUE;
		game::self ().set (&qfields::ad_lostsearch, G->TRUE_);
		// self.ad_lostenemy = self.enemy;
		game::self ().set (&qfields::ad_lostenemy, E (G->self)->enemy);
		// self.ad_losttimer = time + ad_MONAI_LOSTTIMER + random()*5;
		t0 = QI (G->time + G->VR_GRAB_AMMO_POUCH_);
		t1 = qbi::random () * 5.0f;
		t0 = QI (QF (t0) + t1);
		game::self ().set (&qfields::ad_losttimer, QF (t0));
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::enemy, G->world);
		// self.ad_th_altstand();
		QCALLD (E (G->self)->ad_th_altstand);
		// return;
		return;
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > E (G->self)->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.view_ofs, '0 0 24')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (game::self ()).ofs ();
		t0 = QI (qc::ad_visblocked_wide (game::self (),
		                                 Ent (QI (F (OFS_RETURN))),
		                                 E (G->self)->view_ofs,
		                                 glm::vec3 (0.0f, 0.0f, 24.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else self.ad_attack_state = ad_AS_SLIDING;
			return;
		}
		game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:964
void ad_JimCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JimCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (self);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI (t0))
	{
		t1 = self->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > self->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < self->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (!QI (t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:1020
void ad_SweeperCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SweeperCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis && self.ad_enemylastseen < (time - 20) ) {
	t0 = !G->ad_enemy_vis;
	if (QI (t0))
	{
		t1 = self->ad_enemylastseen < (G->time - 20.0f);
	}
	if (t0 && t1)
	{
		// self.ad_enemyexit = ad_TRUE;
		self.set (&qfields::ad_enemyexit, G->TRUE_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_weaponstate = ad_TRUE;  // Mines/Lasers
			self.set (&qfields::ad_weaponstate, G->TRUE_);
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI (t0))
	{
		t1 = self->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// if (self.ad_attack_finished < time && ad_enemy_vis) {
	}
	if ((self->ad_attack_finished < G->time) && G->ad_enemy_vis)
	{
		// if (self.ad_enemydist < ad_MONAI_RANGESWEEPER) {
		if (self->ad_enemydist < G->VR_THROW_MISSILE_SPEED_)
		{
			// self.ad_weaponstate = ad_FALSE; // Fire plasma
			self.set (&qfields::ad_weaponstate, 0.0f);
			// ad_SUB_AttackFinished(1);  // Relentless attacks
			qc::ad_SUB_AttackFinished (self, 1.0f);
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// traceline(self.origin, self.origin + '0 0 -1024', ad_TRUE, self);
		bi::traceline (self->origin, self->origin + glm::vec3 (0.0f, 0.0f, -1024.0f), G->TRUE_, self);
		// self.distance = fabs(vlen(trace_endpos - self.origin));
		self.set (&qfields::distance, qbi::fabs (qbi::vlen (G->trace_endpos - self->origin)));
		// if (self.distance > ad_MONAI_RANGEMINESWEEPER) {
		if (self->distance > G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// self.ad_weaponstate = ad_TRUE; // Fire Mines
			self.set (&qfields::ad_weaponstate, G->TRUE_);
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// if (ad_enemy_range >= ad_RANGE_MID) {
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:1085
void ad_SentinelCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SentinelCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (self);
		// return;
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = QI (E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_);
	if (t0)
	{
		t1 = self->height > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = QI (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f);
		if (t0)
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > self->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = QI (
		    qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished(1);
			qc::ad_SUB_AttackFinished (self, 1.0f);
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// };
	}
}

// ad/ad_ai_checkattack.qc:1116
void ad_TurretbCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TurretbCheckAttack);
	int t0;
	glm::vec3 v0;
	// self.ad_finaldest = self.angles;
	self.set (&qfields::ad_finaldest, self->angles);
	// self.ad_finaldest_x = -self.ad_finaldest_x;
	QSETF (self, fld::ad_finaldest, 480345, 0.0f - self->ad_finaldest.x);
	// if ( !ad_visang(self.enemy, '0 0 0', self.ad_finaldest, ad_FALSE) ) return;
	t0 = QI (qc::ad_visang (self, self->enemy, glm::vec3 (0.0f, 0.0f, 0.0f), self->ad_finaldest, G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// self.ad_move_state = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_move_state, v0);
	// if (self.ad_enemydist < self.distance)
	if (self->ad_enemydist < self->distance)
	{
		// self.ad_attack_timer = time + self.waitmin;
		self.set (&qfields::ad_attack_timer, G->time + self->waitmin);
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > self->ad_attack_finished)
	{
		// ad_SUB_AttackFinished(1);
		qc::ad_SUB_AttackFinished (self, 1.0f);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:1151
void ad_CenturionCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CenturionCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (self);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI (t0))
	{
		t1 = self->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > self->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < self->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (!QI (t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:1206
void ad_GargoyleCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GargoyleCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (self);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI (t0))
	{
		t1 = self->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > self->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < self->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (!QI (t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:1262
void ad_GauntCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GauntCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (self);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI (t0))
	{
		t1 = self->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > self->ad_attack_finished)
	{
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < self->ad_attack_chance)
		{
			// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
			I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
			t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (!QI (t0))
			{
				// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
				if (G->ad_enemy_range != G->cVR_OffHand)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				// self.ad_attack_state = ad_AS_MISSILE;
				self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// return;
				return;
			}
			// if (ad_enemy_range >= ad_RANGE_MID) {
		}
	}
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:1318
void ad_FishCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FishCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// };
}

// ad/ad_ai_checkattack.qc:1334
void ad_EelCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EelCheckAttack);
	float t0;
	// if (time > self.ad_attack_finished) {
	if (G->time > self->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
		t0 = qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
			if (G->ad_enemy_range != G->cVR_OffHand)
			{
				qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			}
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	}
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:1360
void ad_WraithCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WraithCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// ad_SUB_switchEnemyTarget();
		qc::ad_SUB_switchEnemyTarget (self);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// ad_SUB_AttackFinished(2 + random());
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// return;
		return;
	}
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET && self.height > 0) {
	t0 = E (self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_;
	if (QI (t0))
	{
		t1 = self->height > 0.0f;
	}
	if (t0 && t1)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, G->VR_ATT_DAGGER_) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.ad_enemytarget;
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
		// if (time > self.ad_attack_finished) {
	}
	if (G->time > self->ad_attack_finished)
	{
		// if (!ad_visblocked_wide(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 0')) {
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		t0 = qc::ad_visblocked_wide (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// if (ad_enemy_range != ad_RANGE_MELEE) ad_SUB_AttackFinished(2 + random());
			if (G->ad_enemy_range != G->cVR_OffHand)
			{
				qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			}
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// if (self.ad_movespeed < 0) {
	}
	if (self->ad_movespeed < 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (self->ad_attack_state != G->TRUE_)
		{
			self.set (&qfields::ad_attack_state, G->TRUE_);
		}
		// return;
		return;
	}
	// if (ad_enemy_range >= ad_RANGE_MID) {
	if (G->ad_enemy_range >= G->VR_ATT_DAGGER_)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_ai_checkattack.qc:1421
void ad_MinotaurCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MinotaurCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if ( !(self.spawnflags & ad_MON_MINOTAUR_MINIONS) && self.ad_movespeed >= 0) {
	t0 = !(float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (QI (t0))
	{
		t1 = E (G->self)->ad_movespeed >= 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health < self.max_health*0.5 && !self.ad_attack_rage) {
		t1 = E (G->self)->max_health * 0.5f;
		t0 = E (G->self)->health < t1;
		if (QI (t0))
		{
			t1 = !E (G->self)->ad_attack_rage;
		}
		if (t0 && t1)
		{
			// self.ad_attack_rage = ad_TRUE;
			game::self ().set (&qfields::ad_attack_rage, G->TRUE_);
			// self.ad_th_charge(); // Short howl at the sky
			QCALLD (E (G->self)->ad_th_charge);
			// return;
			return;
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEEMINOTAUR,ad_MONAI_MELEEZTALL)) {
	}
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_attack_rage) {
	if (E (G->self)->ad_attack_rage != 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (E (G->self)->ad_attack_state != G->TRUE_)
		{
			game::self ().set (&qfields::ad_attack_state, G->TRUE_);
		}
		// if (!ad_enemy_vis) return;
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (!ad_infront(self.enemy) || random() < 0.1) {
		t0 = !qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		if (!QI (t0))
		{
			t1 = qbi::random () < 0.100000001f;
		}
		if (!(t0 || t1))
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (2 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(E (G->self)->ad_attack_state != G->TRUE_))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// if ( !(self.spawnflags & ad_MON_MINOTAUR_MINIONS) && random() < 0.35) {
	t0 = !(float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (QI (t0))
	{
		t1 = qbi::random () < 0.349999994f;
	}
	if (t0 && t1)
	{
		// if ( self.jump_flag < time && ad_infront(self.enemy)) {
		t0 = E (G->self)->jump_flag < G->time;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		}
		if (t0 && F (OFS_RETURN))
		{
			// if (!ad_visblocked_wide(self.enemy, self.view_ofs, VR_AD_ViewOfs(self.enemy)) ) {
			QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (Ent (QI (E (G->self)->enemy.bits ()))));
			t0 = qc::ad_visblocked_wide (game::self (),
			                             Ent (QI (E (G->self)->enemy.bits ())),
			                             E (G->self)->view_ofs,
			                             QV (OFS_RETURN));
			if (!QI (t0))
			{
				// if (self.enemy.origin_z <= self.origin_z) {
				t1 = E (G->self)->origin.z;
				if (E (E (G->self)->enemy)->origin.z <= t1)
				{
					// if (self.ad_enemydist > self.ad_jumprange_x &&
					t1 = E (G->self)->ad_jumprange.x;
					t0 = E (G->self)->ad_enemydist > t1;
					if (QI (t0))
					{
						// self.ad_enemydist < self.ad_jumprange_y) {
						t1 = E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y;
					}
					if (t0 && t1)
					{
						// ad_SUB_AttackFinished (random());
						qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
						// self.ad_jumptouch = world; // Reset last object touched
						game::self ().set (&qfields::ad_jumptouch, G->world);
						// self.count = 0;   // Number of times jumped
						game::self ().set (&qfields::count, 0.0f);
						// self.ad_th_jump ();
						QCALLD (E (G->self)->ad_th_jump);
						// return;
						return;
					}
					// if (time < self.ad_attack_finished) {
				}
			}
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (random() < 0.15 && self.ad_enemydist > ad_MONAI_RANGEMINOTAUR) {
		t0 = qbi::random () < 0.150000006f;
		if (QI (t0))
		{
			t1 = E (G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_;
		}
		if (t0 && t1)
		{
			// self.ad_attack_sidedeny = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random ();
			game::self ().set (&qfields::ad_attack_sidedeny, t0);
			// self.ad_attack_state = ad_AS_STRAIGHT;
			game::self ().set (&qfields::ad_attack_state, G->TRUE_);
			// else {
			return;
		}
		// if (self.ad_attack_sidedeny < time)
		if (!(E (G->self)->ad_attack_sidedeny < G->time))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_SIDESTEP;
		game::self ().set (&qfields::ad_attack_state, G->AID_PLASMA_);
		// };
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + t0);
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_ai_checkattack.qc:1535
void ad_DroleCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DroleCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_movespeed >= 0) {
	if (self->ad_movespeed >= 0.0f)
	{
		// if (self.health < self.max_health*0.7 && !self.ad_attack_rage) {
		t1 = self->max_health * 0.699999988f;
		t0 = self->health < t1;
		if (QI (t0))
		{
			t1 = !self->ad_attack_rage;
		}
		if (t0 && t1)
		{
			// self.ad_attack_rage = ad_TRUE;
			self.set (&qfields::ad_attack_rage, G->TRUE_);
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEEDROLE2,ad_MONAI_MELEEZTALL)) {
	}
	t0 = qc::ad_ai_checkmelee (self, G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_attack_rage) {
	if (self->ad_attack_rage != 0.0f)
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (self->ad_attack_state != G->TRUE_)
		{
			self.set (&qfields::ad_attack_state, G->TRUE_);
		}
		// if (!ad_enemy_vis) return;
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->cVR_OffHand));
		// if (self.ad_enemydist > ad_MONAI_RANGEDROLE && random() < 0.3) {
		t0 = self->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_;
		if (QI (t0))
		{
			t1 = qbi::random () < 0.300000012f;
		}
		if (!(t0 && t1))
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// if (!ad_enemy_vis) {
	if (!QI (G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT)
		if (!(self->ad_attack_state != G->TRUE_))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_STRAIGHT;
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// if (time < self.ad_attack_finished) {
	if (G->time < self->ad_attack_finished)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->cVR_OffHand));
		// if (random() < 0.15 && self.ad_enemydist > ad_MONAI_RANGEDROLE) {
		t0 = qbi::random () < 0.150000006f;
		if (QI (t0))
		{
			t1 = self->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_;
		}
		if (t0 && t1)
		{
			// self.ad_attack_sidedeny = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random ();
			self.set (&qfields::ad_attack_sidedeny, t0);
			// self.ad_attack_state = ad_AS_STRAIGHT;
			self.set (&qfields::ad_attack_state, G->TRUE_);
			// else {
			return;
		}
		// if (self.ad_attack_sidedeny < time)
		if (!(self->ad_attack_sidedeny < G->time))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_SIDESTEP;
		self.set (&qfields::ad_attack_state, G->AID_PLASMA_);
		// };
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_SUB_AttackFinished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
	// self.ad_attack_state = ad_AS_MISSILE;
	self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_ai_checkattack.qc:1628
void ad_DGuardQCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DGuardQCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_FAR) return;
	if (G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEDGUARDQ,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (self.ad_movespeed > 0) {
	if (E (G->self)->ad_movespeed > 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// ad_SUB_AttackFinished ((1.4 * random()) + 0.8);
		t0 = 1.39999998f * qbi::random ();
		qc::ad_SUB_AttackFinished (game::self (), t0 + 0.800000012f);
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_enemydist > ad_MONAI_CHARGEDGARDQ1 &&
	t0 = E (G->self)->ad_enemydist > G->VR_SA_BEHIND_;
	if (QI (t0))
	{
		// self.ad_enemydist < ad_MONAI_CHARGEDGARDQ2) {
		t1 = E (G->self)->ad_enemydist < G->ad_MONAI_CHARGEDGARDQ2;
	}
	if (t0 && t1)
	{
		// if (time > self.ad_attack_finished && random() < 0.2) {
		t0 = G->time > E (G->self)->ad_attack_finished;
		if (QI (t0))
		{
			t1 = qbi::random () < 0.200000003f;
		}
		if (t0 && t1)
		{
			// ad_SUB_AttackFinished ((1.4 * random()) + 0.8);
			t0 = 1.39999998f * qbi::random ();
			qc::ad_SUB_AttackFinished (game::self (), t0 + 0.800000012f);
			// self.ad_th_missile ();
			QCALLD (E (G->self)->ad_th_missile);
			// return;
			return;
		}
		// else self.ad_th_charge ();
		QCALLD (E (G->self)->ad_th_charge);
		// return;
		return;
	}
	// if (self.ad_enemydist > ad_MONAI_RANGEDGARDQ) {
	if (E (G->self)->ad_enemydist > G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (random() < 0.5) {
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// ad_SUB_AttackFinished ((1.4 * random()) + 0.8);
			t0 = 1.39999998f * qbi::random ();
			qc::ad_SUB_AttackFinished (game::self (), t0 + 0.800000012f);
			// self.ad_th_missile ();
			QCALLD (E (G->self)->ad_th_missile);
		}
		// };
	}
}

// ad/ad_ai_checkattack.qc:1684
void ad_DSergeantCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DSergeantCheckAttack);
	float t0;
	int t1;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 10', ad_FALSE)) return;
		t0 = qc::ad_visxray (game::self (),
		                     Ent (QI (E (G->self)->enemy.bits ())),
		                     E (G->self)->ad_attack_offset,
		                     glm::vec3 (0.0f, 0.0f, 10.0f),
		                     G->cVR_OffHand);
		if (!QI (t0))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) {
	if (G->time < E (G->self)->ad_attack_finished)
	{
		// self.height = fabs(self.origin_z - self.enemy.origin_z);
		game::self ().set (&qfields::height, qbi::fabs (E (G->self)->origin.z - E (E (G->self)->enemy)->origin.z));
		// if (ad_ai_checkmelee(ad_MONAI_CHARGEFLAIL,ad_FALSE) && self.height < ad_MONAI_CHARGEZAXIS
		t0 = qc::ad_ai_checkmelee (game::self (), G->VR_BUZZ_FLING_, G->cVR_OffHand);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (G->self)->height < G->VR_MELEE_JUMP_);
		}
		t0 = t0 && QF (t1);
		// && self.ad_attack_timer < time) {
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_attack_timer < G->time);
		}
		if (!(t0 && QF (t1)))
		{
			return;
		}
		// if (self.ad_attack_finished < time) ad_SUB_AttackFinished (random());
		if (E (G->self)->ad_attack_finished < G->time)
		{
			qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
		}
		// self.ad_th_charge ();
		QCALLD (E (G->self)->ad_th_charge);
		// return;
		return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 10', ad_FALSE)) return;
	t0 = qc::ad_visxray (game::self (),
	                     Ent (QI (E (G->self)->enemy.bits ())),
	                     E (G->self)->ad_attack_offset,
	                     glm::vec3 (0.0f, 0.0f, 10.0f),
	                     G->cVR_OffHand);
	if (!QI (t0))
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_ai_checkattack.qc:1740
void ad_DLordCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DLordCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
		t0 = qc::ad_visxray (game::self (),
		                     Ent (QI (E (G->self)->enemy.bits ())),
		                     E (G->self)->ad_attack_offset,
		                     glm::vec3 (0.0f, 0.0f, 0.0f),
		                     G->cVR_OffHand);
		if (!QI (t0))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = qc::ad_visxray (game::self (),
	                     Ent (QI (E (G->self)->enemy.bits ())),
	                     E (G->self)->ad_attack_offset,
	                     glm::vec3 (0.0f, 0.0f, 0.0f),
	                     G->cVR_OffHand);
	if (!QI (t0))
	{
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_RANGEDLORD && random() < 0.4) {
	t0 = E (G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_;
	if (QI (t0))
	{
		t1 = qbi::random () < 0.400000006f;
	}
	if (t0 && t1)
	{
		// ad_SUB_AttackFinished (3 + random()*2);
		t0 = qbi::random () * 2.0f;
		qc::ad_SUB_AttackFinished (game::self (), 3.0f + t0);
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_enemydist >= ad_MONAI_RANGEDLORD && random() < 0.6) {
	if (E (G->self)->ad_enemydist >= G->MAX_CHARMER_DISTANCE_ && qbi::random () < 0.600000024f)
	{
		// ad_SUB_AttackFinished (5 + random());
		qc::ad_SUB_AttackFinished (game::self (), 5.0f + qbi::random ());
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// };
}

// ad/ad_ai_checkattack.qc:1793
void ad_DPrinceCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DPrinceCheckAttack);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_skill <= ad_SKILL_NORMAL) self.ad_attack_count = 6;
	if (G->ad_skill <= G->TRUE_)
	{
		game::self ().set (&qfields::ad_attack_count, 6.0f);
		// else self.ad_attack_count = 12;
	}
	else
	{
		game::self ().set (&qfields::ad_attack_count, 12.0f);
		// if (self.enemy.flags & ad_FL_MONSTER) self.ad_weaponstate = 2;
	}
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_weaponstate, 2.0f);
		// else if (self.enemy.origin_z > (self.origin_z+ad_MONAI_STEPLARGE))
	}
	else if (E (E (G->self)->enemy)->origin.z > (E (G->self)->origin.z + G->FL_MONSTER_))
	{
		// self.ad_weaponstate = 2;
		game::self ().set (&qfields::ad_weaponstate, 2.0f);
		// else if ( !(ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) )
	}
	else
	{
		t0 = qc::ad_HazardProjectile_CheckLimit (G->self, E (G->self)->ad_attack_count);
		if (!QI (t0))
		{
			// self.ad_weaponstate = 2;
			game::self ().set (&qfields::ad_weaponstate, 2.0f);
			// else if (self.ad_enemydist < ad_MONAI_RANGEDPRINCE) self.ad_weaponstate = 1;
		}
		else if (E (G->self)->ad_enemydist < G->VR_GRENSHOT_KNOCK_MIN_)
		{
			game::self ().set (&qfields::ad_weaponstate, 1.0f);
			// else self.ad_weaponstate = 2;
		}
		else
		{
			game::self ().set (&qfields::ad_weaponstate, 2.0f);
			// if (self.ad_movespeed < 0) ad_SUB_AttackFinished (1 + random());
		}
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
		// else {
		// if (self.ad_weaponstate > 1) ad_SUB_AttackFinished (2 + random());
	}
	else if (E (G->self)->ad_weaponstate > 1.0f)
	{
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		// else ad_SUB_AttackFinished (1 + random());
	}
	else
	{
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
		// self.ad_attack_state = ad_AS_MISSILE;
	}
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_ai_checkattack.qc:1849
void ad_DFuryCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DFuryCheckAttack);
	float t0, t1;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
		t0 = qc::ad_visxray (game::self (),
		                     Ent (QI (E (G->self)->enemy.bits ())),
		                     E (G->self)->ad_attack_offset,
		                     glm::vec3 (0.0f, 0.0f, 0.0f),
		                     G->cVR_OffHand);
		if (!QI (t0))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_enemydist < self.ad_jumprange_x) {
	t1 = E (G->self)->ad_jumprange.x;
	if (E (G->self)->ad_enemydist < t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
		// return;
		return;
	}
	// if ( self.jump_flag < time && ad_infront(self.enemy) && !ad_visblocked(self.enemy) ) {
	t0 = E (G->self)->jump_flag < G->time && qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (QI (t0))
	{
		t1 = !qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (t0 && t1)
	{
		// if (self.enemy.origin_z <= self.origin_z) {
		t1 = E (G->self)->origin.z;
		if (E (E (G->self)->enemy)->origin.z <= t1)
		{
			// if (self.ad_enemydist > self.ad_jumprange_x &&
			t1 = E (G->self)->ad_jumprange.x;
			t0 = E (G->self)->ad_enemydist > t1;
			if (QI (t0))
			{
				// self.ad_enemydist < self.ad_jumprange_y) {
				t1 = E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y;
			}
			if (t0 && t1)
			{
				// ad_SUB_AttackFinished (random());
				qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
				// self.ad_jumptouch = world;  // Reset last object touched
				game::self ().set (&qfields::ad_jumptouch, G->world);
				// self.count = 0;    // Number of times jumped
				game::self ().set (&qfields::count, 0.0f);
				// if (random() < 0.65) self.ad_th_jump ();
				t0 = qbi::random () < 0.649999976f;
				if (QI (t0))
				{
					QCALLD (E (G->self)->ad_th_jump);
					// return;
					return;
				}
				// else self.ad_th_charge ();
				QCALLD (E (G->self)->ad_th_charge);
				// return;
				return;
			}
			// if (time < self.ad_attack_finished) return;
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = qc::ad_visxray (game::self (),
	                     Ent (QI (E (G->self)->enemy.bits ())),
	                     E (G->self)->ad_attack_offset,
	                     glm::vec3 (0.0f, 0.0f, 0.0f),
	                     G->cVR_OffHand);
	if (!QI (t0))
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.4; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
		// else if (ad_enemy_range > ad_RANGE_NEAR && self.jump_flag == ad_LARGE_TIMER) self.ad_attack_chance = 0.4;
	}
	else
	{
		if (G->ad_enemy_range > G->TRUE_ && E (G->self)->jump_flag == G->ad_LARGE_TIMER)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) self.ad_attack_state = ad_AS_MISSILE;
		}
	}
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
	{
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:1923
void ad_JusticeCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JusticeCheckAttack);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy.flags & ad_FL_MONSTER) {
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_enemydist > self.ad_meleerange) self.ad_attack_state = ad_AS_MISSILE;
		if (E (G->self)->ad_enemydist > E (G->self)->ad_meleerange)
		{
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (ad_visblocked(self.enemy)) return;
		t0 = QI (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f);
		if (t0)
		{
			return;
		}
		// ad_SUB_AttackFinished (1 + 2*random());
		t0 = QI (2.0f * qbi::random ());
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + QF (t0));
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEJUSTICE,ad_FALSE)) {
	t0 = QI (qc::ad_ai_checkmelee (game::self (), G->MAX_CHARMER_DISTANCE_, G->cVR_OffHand) != 0.0f);
	if (t0)
	{
		// if (self.ad_enemydist > ad_MONAI_CLOSEJUSTICE && random() < 0.5) {
		t0 = QI (E (G->self)->ad_enemydist > G->VR_SHOVE_MINSPEED_);
		if (t0)
		{
			t1 = qbi::random () < 0.5f;
		}
		if (QF (t0) && t1)
		{
			// self.ad_attack_state = ad_AS_MISSILE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			// return;
			return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (!ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) return;
	t0 = QI (qc::ad_visxray (game::self (),
	                         Ent (QI (E (G->self)->enemy.bits ())),
	                         E (G->self)->ad_attack_offset,
	                         glm::vec3 (0.0f, 0.0f, 0.0f),
	                         G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// if ( self.jump_flag < time && ad_infront(self.enemy) && !ad_visblocked(self.enemy) ) {
	t0 = QI (E (G->self)->jump_flag < G->time);
	if (t0)
	{
		F (OFS_RETURN) = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		t1 = !qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (QF (t0) && t1)
	{
		// if (self.enemy.origin_z <= self.origin_z) {
		if (E (E (G->self)->enemy)->origin.z <= E (G->self)->origin.z)
		{
			// if (self.ad_enemydist > self.ad_jumprange_x &&
			t1 = E (G->self)->ad_jumprange.x;
			t0 = QI (E (G->self)->ad_enemydist > t1);
			if (t0)
			{
				// self.ad_enemydist < self.ad_jumprange_y) {
				t1 = E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y;
			}
			if (QF (t0) && t1)
			{
				// ad_SUB_AttackFinished (random());
				qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
				// self.ad_jumptouch = world;  // Reset last object touched
				game::self ().set (&qfields::ad_jumptouch, G->world);
				// self.count = 0;    // Number of times jumped
				game::self ().set (&qfields::count, 0.0f);
				// self.ad_th_jump ();
				QCALLD (E (G->self)->ad_th_jump);
				// return;
				return;
			}
			// if (self.ad_enemydist < ad_MONAI_RANGEJUSTICE) return;
		}
	}
	if (E (G->self)->ad_enemydist < G->VR_THROW_MISSILE_SPEED_)
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
	// };
}

// ad/ad_ai_checkattack.qc:2076
void ad_DCrossCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DCrossCheckAttack);
	float t0;
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) return;
		t0 = qc::ad_visblocked_wide (game::self (),
		                             Ent (QI (E (G->self)->enemy.bits ())),
		                             E (G->self)->ad_attack_offset,
		                             glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (ad_enemy_range == ad_RANGE_NEAR || self.ad_enemymaxdist) {
	if ((G->ad_enemy_range == G->TRUE_) || E (G->self)->ad_enemymaxdist)
	{
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
		t0 = qc::ad_visblocked_wide (game::self (),
		                             Ent (QI (E (G->self)->enemy.bits ())),
		                             E (G->self)->ad_attack_offset,
		                             glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// self.ad_attack_state = ad_AS_SLIDING;
			game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
			// self.ad_th_slide ();
			QCALLD (E (G->self)->ad_th_slide);
			// else {
			return;
		}
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_th_missile ();
		QCALLD (E (G->self)->ad_th_missile);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_STRAIGHT;
	game::self ().set (&qfields::ad_attack_state, G->TRUE_);
	// };
}

// ad/ad_ai_checkattack.qc:2121
void ad_ZombiekCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ZombiekCheckAttack);
	float t0;
	int t1;
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// self.ad_attack_chance = 0.3 + ad_skill*0.1;
	self.set (&qfields::ad_attack_chance, 0.300000012f + (G->ad_skill * 0.100000001f));
	// if (random() < self.ad_attack_chance) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < self->ad_attack_chance)
	{
		// if (self.ad_enemydist > self.ad_jumprange_x && self.ad_enemydist < self.ad_jumprange_y) {
		t1 = QI (self->ad_jumprange.x);
		t0 = self->ad_enemydist > QF (t1);
		if (QI (t0))
		{
			t1 = QI (self->ad_enemydist < self->ad_jumprange.y);
		}
		if (t0 && QF (t1))
		{
			// ad_SUB_AttackFinished (2 + random()*2);
			t0 = qbi::random () * 2.0f;
			qc::ad_SUB_AttackFinished (self, 2.0f + t0);
			// self.ad_jumptouch = world;   // Reset last object touched
			self.set (&qfields::ad_jumptouch, G->world);
			// self.count = 0;     // Number of times jumped
			self.set (&qfields::count, 0.0f);
			// self.ad_attack_state = ad_AS_JUMP; // JUMP JUMP JUMP!
			self.set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
		}
		// };
	}
}

// ad/ad_ai_checkattack.qc:2159
void ad_BoilCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BoilCheckAttack);
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_MELEEBOIL) self.ad_attack_state = ad_AS_MELEE;
	if (self->ad_enemydist < G->VR_TD_FROM_)
	{
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2170
void ad_SpawnCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnCheckAttack);
	float t0;
	// if (ad_visblocked(self.enemy)) return;
	t0 = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEESPAWN,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) {
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		// self.ad_attack_chance = 0.9;
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// self.ad_attack_finished = 0;
		game::self ().set (&qfields::ad_attack_finished, 0.0f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.2;
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.05;
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2*random());
		qc::ad_SUB_AttackFinished (game::self (), 2.0f * qbi::random ());
		// self.ad_jumptouch = world;   // Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;     // Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP; // JUMP JUMP JUMP!
		game::self ().set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2224
void ad_DemonCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DemonCheckAttack);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEDEMON,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.jump_flag < time) {
	if (self->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = self->origin.z + self->mins.z;
		t1 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E (self->enemy)->size.z)))
		{
			return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = self->origin.z + self->maxs.z;
		t1 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E (self->enemy)->size.z)))
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->TRUE_));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (self->ad_enemydist < self->ad_jumprange.x)
		{
			return;
		}
		// traceline(self.origin, self.origin + '0 0 256', ad_TRUE, self);
		bi::traceline (self->origin, self->origin + glm::vec3 (0.0f, 0.0f, 256.0f), G->TRUE_, self);
		// self.height = fabs(vlen(trace_endpos - self.origin));
		self.set (&qfields::height, qbi::fabs (qbi::vlen (G->trace_endpos - self->origin)));
		// if (self.height < ad_MONAI_JUMPDEMONCHECK) return;
		if (self->height < G->VR_HANDGUARD_MAIN_)
		{
			return;
		}
		// self.pos1 = self.origin;
		self.set (&qfields::pos1, self->origin);
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.pos1);
		self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->pos1));
		// if (!ad_walkmove(self.ideal_yaw, 16)) {
		t0 = qc::ad_walkmove (self, self->ideal_yaw, 16.0f);
		if (!QI (t0))
		{
			// setorigin(self, self.pos1);
			bi::setorigin (self, self->pos1);
			// return;
			return;
		}
		// setorigin(self, self.pos1);   // walkmove successful, move demon back
		bi::setorigin (self, self->pos1);
		// self.ad_jumptouch = world;    // Reset last object touched
		self.set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;      // Number of times jumped
		self.set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;  // JUMP JUMP JUMP!
		self.set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2283
void ad_ScorpionCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ScorpionCheckAttack);
	float t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESCORPION,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (VR_MeleeArc_Launch()) self.ad_th_melee (); // AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		t0 = qc::VR_MeleeArc_Launch (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SCORPION_STINGER) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (!ad_visblocked_wide(self, self.ad_attack_offset, VR_AD_ViewOfs(self.enemy))) return;
		QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (Ent (QI (E (G->self)->enemy.bits ()))));
		t0 = qc::ad_visblocked_wide (game::self (), G->self, E (G->self)->ad_attack_offset, QV (OFS_RETURN));
		if (!QI (t0))
		{
			return;
		}
		// if (self.jump_flag < time) {
		if (!(E (G->self)->jump_flag < G->time))
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;    // Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		game::self ().set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
		// };
		return;
	}
	// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
	if (G->ad_enemy_range == G->cVR_OffHand)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
	}
	else if (G->ad_enemy_range == G->TRUE_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
		// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
	}
	else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		// else self.ad_attack_chance = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// if (random () < self.ad_attack_chance) {
	}
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
	{
		// ad_SUB_AttackFinished (2 + random());
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2339
void ad_DogCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DogCheckAttack);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEDOG,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.ad_movespeed < 0) {
	if (self->ad_movespeed < 0.0f)
	{
		// if (random() < ad_MONAI_TURRETMODE) return;
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < G->VR_BLADE_FROM_CLUB_)
		{
			return;
		}
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.jump_flag < time) {
	if (self->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = self->origin.z + self->mins.z;
		t1 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E (self->enemy)->size.z)))
		{
			return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = self->origin.z + self->maxs.z;
		t1 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E (self->enemy)->size.z)))
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->TRUE_));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (self->ad_enemydist < self->ad_jumprange.x)
		{
			return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (self->ad_enemydist > self->ad_jumprange.y)
		{
			return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E (self->enemy)->origin.z > self->origin.z)
		{
			return;
		}
		// self.ad_jumptouch = world;   // Reset last object touched
		self.set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;     // Number of times jumped
		self.set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		self.set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2383
void ad_SpiderCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpiderCheckAttack);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		}
		if (t0 || F (OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E (G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				game::self ().set (&qfields::ad_attack_state, G->TRUE_);
				// self.ad_th_run ();
				QCALLD (E (G->self)->ad_th_run);
			}
			// return;
			return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			return;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E (G->self)->ad_attack_state != G->TRUE_))
			{
				return;
			}
			// self.ad_attack_state = ad_AS_STRAIGHT;
			game::self ().set (&qfields::ad_attack_state, G->TRUE_);
			// self.ad_th_run ();
			QCALLD (E (G->self)->ad_th_run);
			// else {
			return;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E (G->self)->ad_attack_state != G->VR_ATT_DAGGER_))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_SLIDING;
		game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
		// };
		return;
	}
	// if (self.jump_flag < time) {
	if (E (G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;    // Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		game::self ().set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2460
void ad_SteelclawCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SteelclawCheckAttack);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESTEELCLAW,ad_FALSE) && random() < 0.5) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::random () < 0.5f;
	}
	if (t0 && t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_visblocked_wide(self, self.ad_attack_offset, VR_AD_ViewOfs(self.enemy))) return;
	QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (self->enemy));
	t0 = qc::ad_visblocked_wide (self, self, self->ad_attack_offset, QV (OFS_RETURN));
	if (!QI (t0))
	{
		return;
	}
	// if (self.jump_flag < time) {
	if (self->jump_flag < G->time)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->TRUE_));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (self->ad_enemydist < self->ad_jumprange.x)
		{
			return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (self->ad_enemydist > self->ad_jumprange.y)
		{
			return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		self.set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;    // Number of times jumped
		self.set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		self.set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2491
void ad_ElfCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ElfCheckAttack);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEELF,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.spawnflags & ad_MON_ELF_MAGIC) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		}
		if (t0 || F (OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E (G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				game::self ().set (&qfields::ad_attack_state, G->TRUE_);
				// self.ad_th_run ();
				QCALLD (E (G->self)->ad_th_run);
			}
			// return;
			return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			return;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E (G->self)->ad_attack_state != G->TRUE_))
			{
				return;
			}
			// self.ad_attack_state = ad_AS_STRAIGHT;
			game::self ().set (&qfields::ad_attack_state, G->TRUE_);
			// self.ad_th_run ();
			QCALLD (E (G->self)->ad_th_run);
			// else {
			return;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E (G->self)->ad_attack_state != G->VR_ATT_DAGGER_))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_SLIDING;
		game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
		// };
		return;
	}
	// if (self.jump_flag < time) {
	if (E (G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// self.ad_jumptouch = world;  // Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;    // Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		game::self ().set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2568
void ad_VorelingCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_VorelingCheckAttack);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		}
		if (t0 || F (OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E (G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				game::self ().set (&qfields::ad_attack_state, G->TRUE_);
				// self.ad_th_run ();
				QCALLD (E (G->self)->ad_th_run);
			}
			// return;
			return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			return;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E (G->self)->ad_attack_state != G->TRUE_))
			{
				return;
			}
			// self.ad_attack_state = ad_AS_STRAIGHT;
			game::self ().set (&qfields::ad_attack_state, G->TRUE_);
			// self.ad_th_run ();
			QCALLD (E (G->self)->ad_th_run);
			// else {
			return;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E (G->self)->ad_attack_state != G->VR_ATT_DAGGER_))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_SLIDING;
		game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
		// };
		return;
	}
	// if (self.jump_flag < time) {
	if (E (G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// self.ad_jumptouch = world;   // Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;     // Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		game::self ().set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}

// ad/ad_ai_checkattack.qc:2646
void ad_SwamplingCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SwamplingCheckAttack);
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESWAMPLING,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.spawnflags & ad_MON_SWAMPLING_LARGE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!ad_enemy_vis) return;
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		// if (time < self.ad_attack_finished) return;
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		// if (ad_enemy_range == ad_RANGE_FAR || ad_visblocked(self.enemy)) {
		t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		}
		if (t0 || F (OFS_RETURN))
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (E (G->self)->ad_attack_state != G->TRUE_)
			{
				// self.ad_attack_state = ad_AS_STRAIGHT;
				game::self ().set (&qfields::ad_attack_state, G->TRUE_);
				// self.ad_th_run ();
				QCALLD (E (G->self)->ad_th_run);
			}
			// return;
			return;
		}
		// if (ad_enemy_range == ad_RANGE_MELEE) self.ad_attack_chance = 0.9;  // range < 120 map units
		if (G->ad_enemy_range == G->cVR_OffHand)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// else if (ad_enemy_range == ad_RANGE_NEAR) self.ad_attack_chance = 0.6; // range < 500 map units
		}
		else if (G->ad_enemy_range == G->TRUE_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// else if (ad_enemy_range == ad_RANGE_MID) self.ad_attack_chance = 0.2; // range < 1000 map units
		}
		else if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
			// else self.ad_attack_chance = 0;
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
			// if (random () < self.ad_attack_chance) {
		}
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
		{
			// ad_SUB_AttackFinished (2 + random());
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			// self.ad_attack_state = ad_AS_MISSILE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (ad_enemy_range == ad_RANGE_MID) {
			return;
		}
		if (G->ad_enemy_range == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_attack_state != ad_AS_STRAIGHT) {
			if (!(E (G->self)->ad_attack_state != G->TRUE_))
			{
				return;
			}
			// self.ad_attack_state = ad_AS_STRAIGHT;
			game::self ().set (&qfields::ad_attack_state, G->TRUE_);
			// self.ad_th_run ();
			QCALLD (E (G->self)->ad_th_run);
			// else {
			return;
		}
		// if (self.ad_attack_state != ad_AS_SLIDING) {
		if (!(E (G->self)->ad_attack_state != G->VR_ATT_DAGGER_))
		{
			return;
		}
		// self.ad_attack_state = ad_AS_SLIDING;
		game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
		// };
		return;
	}
	// if (self.jump_flag < time) {
	if (E (G->self)->jump_flag < G->time)
	{
		// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.75 * self.enemy.size_z) return;
		if (t0 > (t1 + (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		t1 = E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z;
		// + 0.25 * self.enemy.size_z) return;
		if (t0 < (t1 + (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist < self.ad_jumprange_x) return;
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		// if (self.ad_enemydist > self.ad_jumprange_y) return;
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		// if (self.enemy.origin_z > self.origin_z) return;
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// self.ad_jumptouch = world;   // Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// self.count = 0;     // Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		// self.ad_attack_state = ad_AS_JUMP;
		game::self ().set (&qfields::ad_attack_state, G->AID_LAVA_NAILS_);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_CheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckAttack ();
	QCPP_DONEG ();
}
void ad_SoldierCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SoldierCheckAttack ();
	QCPP_DONEG ();
}
void ad_PyroCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_PyroCheckAttack ();
	QCPP_DONEG ();
}
void ad_ShamCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_ShamCheckAttack ();
	QCPP_DONEG ();
}
void ad_BogLordCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_BogLordCheckAttack ();
	QCPP_DONEG ();
}
void ad_SeekerCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SeekerCheckAttack ();
	QCPP_DONEG ();
}
void ad_SantaCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SantaCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_RaindeerCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_RaindeerCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_SnowmanCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SnowmanCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_GolemCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_GolemCheckAttack ();
	QCPP_DONEG ();
}
void ad_ShalCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_ShalCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_EliminatorCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_EliminatorCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_DeflectorCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DeflectorCheckAttack ();
	QCPP_DONEG ();
}
void ad_DefenderCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DefenderCheckAttack ();
	QCPP_DONEG ();
}
void ad_FloydCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_FloydCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_OgreCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_OgreCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_OgreHamCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_OgreHamCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_FreddieCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_FreddieCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_WizardCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_WizardCheckAttack ();
	QCPP_DONEG ();
}
void ad_SkullWizCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SkullWizCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_LostCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_LostCheckAttack ();
	QCPP_DONEG ();
}
void ad_JimCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_JimCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_SweeperCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SweeperCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_SentinelCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SentinelCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_TurretbCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_TurretbCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_CenturionCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_CenturionCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_GargoyleCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_GargoyleCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_GauntCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_GauntCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_FishCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_FishCheckAttack ();
	QCPP_DONEG ();
}
void ad_EelCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_EelCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_WraithCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_WraithCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_MinotaurCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_MinotaurCheckAttack ();
	QCPP_DONEG ();
}
void ad_DroleCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DroleCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_DGuardQCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DGuardQCheckAttack ();
	QCPP_DONEG ();
}
void ad_DSergeantCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DSergeantCheckAttack ();
	QCPP_DONEG ();
}
void ad_DLordCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DLordCheckAttack ();
	QCPP_DONEG ();
}
void ad_DPrinceCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DPrinceCheckAttack ();
	QCPP_DONEG ();
}
void ad_DFuryCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DFuryCheckAttack ();
	QCPP_DONEG ();
}
void ad_JusticeCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_JusticeCheckAttack ();
	QCPP_DONEG ();
}
void ad_DCrossCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DCrossCheckAttack ();
	QCPP_DONEG ();
}
void ad_ZombiekCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_ZombiekCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_BoilCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_BoilCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_SpawnCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SpawnCheckAttack ();
	QCPP_DONEG ();
}
void ad_DemonCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DemonCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_ScorpionCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_ScorpionCheckAttack ();
	QCPP_DONEG ();
}
void ad_DogCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_DogCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_SpiderCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SpiderCheckAttack ();
	QCPP_DONEG ();
}
void ad_SteelclawCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SteelclawCheckAttack (game::self ());
	QCPP_DONEG ();
}
void ad_ElfCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_ElfCheckAttack ();
	QCPP_DONEG ();
}
void ad_VorelingCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_VorelingCheckAttack ();
	QCPP_DONEG ();
}
void ad_SwamplingCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_SwamplingCheckAttack ();
	QCPP_DONEG ();
}
} // namespace qct
