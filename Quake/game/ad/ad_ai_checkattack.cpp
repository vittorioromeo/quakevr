// ad_ai_checkattack.cpp -- the game code of QuakeC's ad/ad_ai_checkattack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_checkattack.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int enemy = 75;
constexpr int ad_finaldest = 3068;
} // namespace fld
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
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEKNIGHT, 0.0f) && E (G->self)->ad_th_melee.bits ())
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if ((E (G->self)->ad_movespeed < 0.0f) && E (G->self)->ad_th_missile.bits ())
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!E (G->self)->ad_th_missile)
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_MELEE)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		game::self ().set (&qfields::ad_attack_finished, 0.0f);
	}
	else if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		if (E (G->self)->ad_th_melee)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
		}
	}
	else if (G->ad_enemy_range == qk::RANGE_MID)
	{
		if (E (G->self)->ad_th_melee)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.100000001f);
		}
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
	}
	if (qbi::random () < E (G->self)->ad_attack_chance)
	{
		qc::ad_SUB_AttackFinished (game::self (), 2.0f * qbi::random ());
		QCALLD (E (G->self)->ad_th_missile);
	}
}

// ad/ad_ai_checkattack.qc:76
void ad_SoldierCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SoldierCheckAttack);
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if ((E (G->self)->ad_classtype != qk::ad_CT_MONARMYROCKET) && (G->ad_enemy_range == qk::RANGE_MELEE))
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (!QI (qc::ad_visxray (game::self (),
	                         Ent (QI (E (G->self)->enemy.bits ())),
	                         E (G->self)->ad_attack_offset,
	                         glm::vec3 (0.0f, 0.0f, 0.0f),
	                         0.0f)))
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONARMYROCKET)
	{
		if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_RANGEARMYR, 0.0f) != 0.0f)
		{
			game::self ().set (&qfields::oldorigin, E (G->self)->origin);
			if (qc::ad_walkmove (game::self (), E (G->self)->angles.y + 180.0f, 16.0f) != 0.0f)
			{
				bi::setorigin (G->self, E (G->self)->oldorigin);
				game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
				// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
				{
					QCALLD (E (G->self)->ad_th_melee);
				}
				return;
			}
			bi::setorigin (G->self, E (G->self)->oldorigin);
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR)
	{
		return;
	}
	// range < 120 map units
	if (G->ad_enemy_range == qk::RANGE_MELEE)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// range < 500 map units
	}
	else if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
		// range < 1000 map units
	}
	else if (G->ad_enemy_range == qk::RANGE_MID)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
	}
	if (qbi::random () < E (G->self)->ad_attack_chance)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		if (E (G->self)->ad_classtype == qk::ad_CT_MONARMYROCKET)
		{
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		}
		else
		{
			qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
		}
		if (qbi::random () < 0.300000012f)
		{
			game::self ().set (&qfields::lefty, !E (G->self)->lefty);
		}
	}
}

// ad/ad_ai_checkattack.qc:138
void ad_PyroCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PyroCheckAttack);
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_RANGEPYRO, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
}

// ad/ad_ai_checkattack.qc:154
void ad_ShamCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ShamCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESHAM, qk::ad_MONAI_MELEEZTALL) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (E (G->self)->ad_enemydist > qk::ad_MONAI_SHAMRANGE && !E (G->self)->ad_attack_sniper)
	{
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + (2.0f * qbi::random ()));
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
}

// ad/ad_ai_checkattack.qc:206
void ad_BogLordCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BogLordCheckAttack);
	if (E (G->self)->ad_attack_rage > 0.0f)
	{
		if ((G->time > E (G->self)->ad_attack_finished) && G->ad_enemy_vis)
		{
			if (E (G->self)->ad_attack_rage > qbi::random ())
			{
				// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight
				game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
				if (!(qc::VR_MeleeArc_Launch (game::self ()) != 0.0f))
				{
					return;
				}
				QCALLD (E (G->self)->ad_th_melee);
				return;
			}
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_BOGLORDMELEE, qk::ad_MONAI_MELEEZTALL) != 0.0f)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			game::self ().set (&qfields::ad_attack_chance, qbi::random ());
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.100000001f + (G->ad_skill * 0.100000001f));
		}
		if (qbi::random () < E (G->self)->ad_attack_chance)
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		// AD support: melee arc: facing away, it turns first (ad_ai_run_mel
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_chance, qbi::random ());
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, G->ad_skill * 0.200000003f);
	}
	if (!QI (E (G->self)->ad_tethered))
	{
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + (2.0f * qbi::random ()));
	}
	if (qbi::random () > E (G->self)->ad_attack_chance)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (!(qc::VR_MeleeArc_Launch (game::self ()) != 0.0f))
		{
			return;
		}
		QCALLD (E (G->self)->ad_th_melee);
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
}

// ad/ad_ai_checkattack.qc:270
void ad_SeekerCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SeekerCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELRAGESEEKER, qk::ad_MONAI_MELEEZTALL) != 0.0f)
	{
		if (E (G->self)->state == 0.0f)
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
			// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
			if (!(qc::VR_MeleeArc_Launch (game::self ()) != 0.0f))
			{
				return;
			}
			QCALLD (E (G->self)->ad_th_melee);
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:307
void ad_SantaCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SantaCheckAttack);
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEESANTA, 0.0f) != 0.0f)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (self, self->enemy) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (self->ad_attack_rage != 0.0f)
	{
		self.set (&qfields::ad_attack_finished, G->time + 3.0f);
		self.set (&qfields::ad_attack_rage, 0.0f);
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	if (qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 2.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:353
void ad_RaindeerCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RaindeerCheckAttack);
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEERAINDEER, 0.0f) != 0.0f)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (self, self->enemy) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 2.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:388
void ad_SnowmanCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SnowmanCheckAttack);
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEESNOWMAN, 0.0f) != 0.0f)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		self.set (&qfields::ad_attack_finished, 0.0f);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 2.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:415
void ad_GolemCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GolemCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (E (G->self)->ad_enemydist < qk::ad_MONAI_MELEEGOLEM)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if ((E (G->self)->ad_enemydist < qk::ad_MONAI_GOLEMRANGE) && (qbi::random () < 0.300000012f))
	{
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + (2.0f * qbi::random ()));
		QCALLD (E (G->self)->ad_th_slide);
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (!E (G->self)->ad_th_missile)
	{
		return;
	}
	if (!QI (qc::ad_visblocked_wide (game::self (),
	                                 Ent (QI (E (G->self)->enemy.bits ())),
	                                 E (G->self)->ad_attack_offset,
	                                 glm::vec3 (0.0f, 0.0f, 24.0f))))
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + (2.0f * qbi::random ()));
	}
}

// ad/ad_ai_checkattack.qc:450
void ad_ShalCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ShalCheckAttack);
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		if (!QI ((float)((int)self->spawnflags & (int)qk::ad_MON_SHALRATH_MINIONS)))
		{
			if (qc::ad_visblocked (self, self->enemy) != 0.0f)
			{
				return;
			}
			qc::ad_SUB_AttackFinished (self, 2.0f * qbi::random ());
		}
		else
		{
			qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		}
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	float t0 = (float)((int)self->spawnflags & (int)qk::ad_MON_SHALRATH_MINIONS);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
		if (self->ad_enemydist > qk::ad_MONAI_RANGESHAL)
		{
			self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		}
		else if (G->time < self->ad_attack_finished)
		{
			if (self->ad_enemydist < qk::ad_MONAI_RANGESHAL2)
			{
				self.set (&qfields::ad_attack_state, qk::ad_AS_BACKWARD);
				return;
			}
			self.set (&qfields::ad_attack_state, qk::ad_AS_SIDESTEP);
			return;
		}
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR)
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_MELEE)
	{
		// < 120
		self.set (&qfields::ad_attack_chance, 0.899999976f);
		// If enemy really close, constantly fire!
		self.set (&qfields::ad_attack_finished, 0.0f);
		// < 500
	}
	else if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		self.set (&qfields::ad_attack_chance, 0.400000006f);
		// < 1000
	}
	else if (G->ad_enemy_range == qk::RANGE_MID)
	{
		self.set (&qfields::ad_attack_chance, 0.100000001f);
	}
	else
	{
		self.set (&qfields::ad_attack_chance, 0.0f);
	}
	if (qbi::random () < self->ad_attack_chance)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_SHALRATH_MINIONS) != 0.0f)
		{
			qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		}
		else
		{
			qc::ad_SUB_AttackFinished (self, 2.0f * qbi::random ());
		}
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	}
}

// ad/ad_ai_checkattack.qc:521
void ad_EliminatorCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EliminatorCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR && !self->ad_attack_sniper)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:543
void ad_DeflectorCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DeflectorCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	float t0 = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_RANGEDEFLECT, 0.0f);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (t0 && F (OFS_RETURN))
	{
		if (E (G->self)->ad_attack_timer < G->time)
		{
			if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_DEFLECTOR_PLASMA) != 0.0f)
			{
				game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
				// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
				{
					QCALLD (E (G->self)->ad_th_melee);
				}
				return;
			}
			float t90 = qc::ad_SpriteCount_Flame (E (G->self)->ad_proj_attqty);
			game::self ().set (&qfields::ad_attack_count, t90);
			if (qc::ad_HazardProjectile_CheckLimit (G->self, E (G->self)->ad_attack_count) != 0.0f)
			{
				game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
				// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
				if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
				{
					QCALLD (E (G->self)->ad_th_melee);
				}
				return;
			}
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR && !E (G->self)->ad_attack_sniper)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:590
void ad_DefenderCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DefenderCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_RANGEDEFSSG, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR)
	{
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (E (E (G->self)->enemy)->ad_bouncegrenade != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (!(qc::VR_MeleeArc_Launch (game::self ()) != 0.0f))
		{
			return;
		}
		QCALLD (E (G->self)->ad_th_melee);
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (game::self (), 1.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:628
void ad_FloydCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FloydCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR && !self->ad_attack_sniper)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:651
void ad_OgreCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_OgreCheckAttack);
	if (self->ad_enemydist < self->ad_meleerange)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (self, self->enemy) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	if (!QI (E (self->enemy)->ad_bouncegrenade))
	{
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		if (self->ad_classtype == qk::ad_CT_MONOGREFISH)
		{
			qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
			return;
		}
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
	}
}

// ad/ad_ai_checkattack.qc:694
void ad_OgreHamCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_OgreHamCheckAttack);
	float t0;
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_HOGRE_METAL) != 0.0f)
	{
		if (!(self->ad_enemydist < qk::ad_MONAI_MELEEOGREHAM))
			goto s479765;
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_enemydist < self->ad_meleerange)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
s479765:
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		t0 = 2.0f * qbi::random ();
		qc::ad_SUB_AttackFinished (self, 1.0f + t0);
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	t0 = qc::ad_visblocked (self, self->enemy) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
}

// ad/ad_ai_checkattack.qc:739
void ad_FreddieCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FreddieCheckAttack);
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEEFREDDIE, qk::ad_MONAI_MELEEZTALL) != 0.0f)
	{
		if ((G->ad_skill < qk::ad_SKILL_HARD) || (G->ad_skill > qk::ad_SKILL_NORMAL && qbi::random () < 0.699999988f))
		{
			self.set (&qfields::ad_attack_state, qk::AS_MELEE);
			return;
		}
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (self, self->enemy) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	if ((self->ad_enemydist > qk::ad_MONAI_RANGEFREDDIE) && (G->ad_skill > qk::ad_SKILL_EASY))
	{
		bi::makevectors (self->angles);
		self.set (&qfields::pos1, qbi::normalize (E (self->enemy)->origin - self->origin));
		self.set (&qfields::lip, qdot (self->pos1, G->v_forward));
		if (self->lip > 0.800000012f)
		{
			self.set (&qfields::cnt, 0.0f);
			self.set (&qfields::ad_attack_timer, 1.0f);
			qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
			return;
		}
		if (!(qbi::random () < 0.200000003f))
		{
			return;
		}
		self.set (&qfields::ad_attack_timer, 0.0f);
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		return;
	}
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:802
void ad_WizardCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WizardCheckAttack);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_WIZARD_ABOVE) != 0.0f)
	{
		if (!QI (G->ad_enemy_vis))
		{
			qc::ad_SUB_switchEnemyTarget (game::self ());
			return;
		}
		if ((E (E (G->self)->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (E (G->self)->height > 0.0f))
		{
			if (qc::ad_SUB_setupEnemyTarget (game::self (),
			                                 Ent (QI (E (G->self)->enemy.bits ())),
			                                 E (G->self)->height,
			                                 qk::ad_MONAI_ABOVETIMER) != 0.0f)
			{
				game::self ().set (&qfields::enemy, E (G->self)->ad_enemytarget);
			}
		}
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if ((G->ad_enemy_range == qk::RANGE_FAR) ||
	    qc::ad_visblocked (game::self (), Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ()))))
	{
		if (E (G->self)->ad_attack_state != qk::AS_STRAIGHT)
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		}
		return;
	}
	// range < 120 map units
	if (G->ad_enemy_range == qk::RANGE_MELEE)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// range < 500 map units
	}
	else if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
		// range < 1000 map units
	}
	else if (G->ad_enemy_range == qk::RANGE_MID)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
	}
	if (qbi::random () < E (G->self)->ad_attack_chance)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_MID)
	{
		if (!(E (G->self)->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	if (E (G->self)->ad_attack_state != qk::AS_SLIDING)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
		QCALLD (E (G->self)->ad_th_slide);
	}
}

// ad/ad_ai_checkattack.qc:870
void ad_SkullWizCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SkullWizCheckAttack);
	if (self->ad_enemydist < qk::ad_MONAI_MELEESKULLW && !self->ad_bodystatic)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::ad_AS_TURRET);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
}

// ad/ad_ai_checkattack.qc:898
void ad_LostCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LostCheckAttack);
	if ((E (E (G->self)->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (E (G->self)->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (game::self (),
		                                 Ent (QI (E (G->self)->enemy.bits ())),
		                                 E (G->self)->height,
		                                 qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			float t1 = QF (QCPP_ADDRESS (G->self, fld::enemy, 480037));
			QCPP_STOREP (QI (t1), E (G->self)->ad_enemytarget);
		}
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEELOSTSOUL, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (E (G->self)->ad_enemydist < qk::ad_MONAI_RANGELOSTNEAR)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
		return;
	}
	if (E (G->self)->ad_enemydist > qk::ad_MONAI_RANGELOSTFAR)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	if (!G->ad_enemy_vis && (E (G->self)->ad_lostsearch == 0.0f))
	{
		qc::ad_SUB_switchEnemyTarget (game::self ());
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->enemy)->origin - E (G->self)->origin));
		game::self ().set (&qfields::ad_lostsearch, 1.0f);
		game::self ().set (&qfields::ad_lostenemy, E (G->self)->enemy);
		game::self ().set (&qfields::ad_losttimer, (G->time + qk::ad_MONAI_LOSTTIMER) + (qbi::random () * 5.0f));
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::enemy, G->world);
		QCALLD (E (G->self)->ad_th_altstand);
		return;
	}
	if (G->time > E (G->self)->ad_attack_finished)
	{
		int t90 = qc::ad_SUB_entEnemyTarget (game::self ()).ofs ();
		if (!QI (qc::ad_visblocked_wide (game::self (), Ent (t90), E (G->self)->view_ofs, glm::vec3 (0.0f, 0.0f, 24.0f))))
		{
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:964
void ad_JimCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JimCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		qc::ad_SUB_switchEnemyTarget (self);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		}
		return;
	}
	if ((E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (self->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	if (G->time > self->ad_attack_finished)
	{
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < self->ad_attack_chance)
		{
			int t92 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			if (!QI (qc::ad_visblocked_wide (self, Ent (t92), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
			{
				if (G->ad_enemy_range != qk::RANGE_MELEE)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
				return;
			}
		}
	}
	if (G->ad_enemy_range >= qk::RANGE_MID)
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:1020
void ad_SweeperCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SweeperCheckAttack);
	if (!G->ad_enemy_vis && (self->ad_enemylastseen < (G->time - 20.0f)))
	{
		self.set (&qfields::ad_enemyexit, 1.0f);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			// Mines/Lasers
			self.set (&qfields::ad_weaponstate, 1.0f);
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		}
		return;
	}
	if ((E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (self->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	if ((self->ad_attack_finished < G->time) && G->ad_enemy_vis)
	{
		if (self->ad_enemydist < qk::ad_MONAI_RANGESWEEPER)
		{
			// Fire plasma
			self.set (&qfields::ad_weaponstate, 0.0f);
			// Relentless attacks
			qc::ad_SUB_AttackFinished (self, 1.0f);
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		bi::traceline (self->origin, self->origin + glm::vec3 (0.0f, 0.0f, -1024.0f), 1.0f, self);
		self.set (&qfields::distance, qbi::fabs (qbi::vlen (G->trace_endpos - self->origin)));
		if (self->distance > qk::ad_MONAI_RANGEMINESWEEPER)
		{
			// Fire Mines
			self.set (&qfields::ad_weaponstate, 1.0f);
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
	}
	if (G->ad_enemy_range >= qk::RANGE_MID)
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:1085
void ad_SentinelCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SentinelCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		qc::ad_SUB_switchEnemyTarget (self);
		return;
	}
	if ((E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (self->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	if (G->time > self->ad_attack_finished)
	{
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			qc::ad_SUB_AttackFinished (self, 1.0f);
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
	}
}

// ad/ad_ai_checkattack.qc:1116
void ad_TurretbCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TurretbCheckAttack);
	self.set (&qfields::ad_finaldest, self->angles);
	QSETF (self, fld::ad_finaldest, 480345, 0.0f - self->ad_finaldest.x);
	if (!QI (qc::ad_visang (self, self->enemy, glm::vec3 (0.0f, 0.0f, 0.0f), self->ad_finaldest, 0.0f)))
	{
		return;
	}
	glm::vec3 v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_move_state, v0);
	if (self->ad_enemydist < self->distance)
	{
		self.set (&qfields::ad_attack_timer, G->time + self->waitmin);
	}
	if (G->time > self->ad_attack_finished)
	{
		qc::ad_SUB_AttackFinished (self, 1.0f);
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
	}
}

// ad/ad_ai_checkattack.qc:1151
void ad_CenturionCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CenturionCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		qc::ad_SUB_switchEnemyTarget (self);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		}
		return;
	}
	if ((E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (self->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	if (G->time > self->ad_attack_finished)
	{
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < self->ad_attack_chance)
		{
			int t92 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			if (!QI (qc::ad_visblocked_wide (self, Ent (t92), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
			{
				if (G->ad_enemy_range != qk::RANGE_MELEE)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
				return;
			}
		}
	}
	if (G->ad_enemy_range >= qk::RANGE_MID)
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:1206
void ad_GargoyleCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GargoyleCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		qc::ad_SUB_switchEnemyTarget (self);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		}
		return;
	}
	if ((E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (self->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	if (G->time > self->ad_attack_finished)
	{
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < self->ad_attack_chance)
		{
			int t92 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			if (!QI (qc::ad_visblocked_wide (self, Ent (t92), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
			{
				if (G->ad_enemy_range != qk::RANGE_MELEE)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
				return;
			}
		}
	}
	if (G->ad_enemy_range >= qk::RANGE_MID)
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:1262
void ad_GauntCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GauntCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		qc::ad_SUB_switchEnemyTarget (self);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		}
		return;
	}
	if ((E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (self->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	if (G->time > self->ad_attack_finished)
	{
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			self.set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			self.set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			self.set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			self.set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < self->ad_attack_chance)
		{
			int t92 = qc::ad_SUB_entEnemyTarget (self).ofs ();
			if (!QI (qc::ad_visblocked_wide (self, Ent (t92), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
			{
				if (G->ad_enemy_range != qk::RANGE_MELEE)
				{
					qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
				}
				self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
				return;
			}
		}
	}
	if (G->ad_enemy_range >= qk::RANGE_MID)
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:1318
void ad_FishCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FishCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEKNIGHT, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
}

// ad/ad_ai_checkattack.qc:1334
void ad_EelCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EelCheckAttack);
	if (G->time > self->ad_attack_finished)
	{
		if (!QI (qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			if (G->ad_enemy_range != qk::RANGE_MELEE)
			{
				qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			}
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
	}
	if ((G->ad_enemy_range >= qk::RANGE_MID) || (!G->ad_enemy_vis))
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:1360
void ad_WraithCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WraithCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		qc::ad_SUB_switchEnemyTarget (self);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		int t90 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t90), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		}
		return;
	}
	if ((E (self->enemy)->ad_classtype != qk::ad_CT_ENEMYTARGET) && (self->height > 0.0f))
	{
		if (qc::ad_SUB_setupEnemyTarget (self, self->enemy, self->height, qk::ad_MONAI_ABOVETIMER) != 0.0f)
		{
			self.set (&qfields::enemy, self->ad_enemytarget);
		}
	}
	if (G->time > self->ad_attack_finished)
	{
		int t91 = qc::ad_SUB_entEnemyTarget (self).ofs ();
		if (!QI (qc::ad_visblocked_wide (self, Ent (t91), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			if (G->ad_enemy_range != qk::RANGE_MELEE)
			{
				qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
			}
			self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (self->ad_attack_state != qk::AS_STRAIGHT)
		{
			self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		}
		return;
	}
	if (G->ad_enemy_range >= qk::RANGE_MID)
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
}

// ad/ad_ai_checkattack.qc:1421
void ad_MinotaurCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MinotaurCheckAttack);
	if (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_MINOTAUR_MINIONS) && (E (G->self)->ad_movespeed >= 0.0f))
	{
		if ((E (G->self)->health < (E (G->self)->max_health * 0.5f)) && !E (G->self)->ad_attack_rage)
		{
			game::self ().set (&qfields::ad_attack_rage, 1.0f);
			// Short howl at the sky
			QCALLD (E (G->self)->ad_th_charge);
			return;
		}
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEMINOTAUR, qk::ad_MONAI_MELEEZTALL) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + (2.0f * qbi::random ()));
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (E (G->self)->ad_attack_rage != 0.0f)
	{
		if (E (G->self)->ad_attack_state != qk::AS_STRAIGHT)
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		}
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (!(!qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) || (qbi::random () < 0.100000001f)))
		{
			return;
		}
		if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + (2.0f * qbi::random ()));
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		if (!(E (G->self)->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	if (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_MINOTAUR_MINIONS) && (qbi::random () < 0.349999994f))
	{
		if ((E (G->self)->jump_flag < G->time) && qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
		{
			QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (Ent (QI (E (G->self)->enemy.bits ()))));
			if (!QI (qc::ad_visblocked_wide (game::self (),
			                                 Ent (QI (E (G->self)->enemy.bits ())),
			                                 E (G->self)->view_ofs,
			                                 QV (OFS_RETURN))))
			{
				if (E (E (G->self)->enemy)->origin.z <= E (G->self)->origin.z)
				{
					if ((E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.x) &&
					    (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y))
					{
						qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
						// Reset last object touched
						game::self ().set (&qfields::ad_jumptouch, G->world);
						// Number of times jumped
						game::self ().set (&qfields::count, 0.0f);
						QCALLD (E (G->self)->ad_th_jump);
						return;
					}
				}
			}
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		float t91 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
		game::self ().set (&qfields::ad_enemydist, t91);
		if ((qbi::random () < 0.150000006f) && (E (G->self)->ad_enemydist > qk::ad_MONAI_RANGEMINOTAUR))
		{
			game::self ().set (&qfields::ad_attack_sidedeny, (G->time + 1.0f) + qbi::random ());
			game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
			return;
		}
		if (!(E (G->self)->ad_attack_sidedeny < G->time))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::ad_AS_SIDESTEP);
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + (2.0f * qbi::random ()));
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
}

// ad/ad_ai_checkattack.qc:1535
void ad_DroleCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DroleCheckAttack);
	if (self->ad_movespeed >= 0.0f)
	{
		if ((self->health < (self->max_health * 0.699999988f)) && !self->ad_attack_rage)
		{
			self.set (&qfields::ad_attack_rage, 1.0f);
		}
	}
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEEDROLE2, qk::ad_MONAI_MELEEZTALL) != 0.0f)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (self, self->enemy) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (self->ad_attack_rage != 0.0f)
	{
		if (self->ad_attack_state != qk::AS_STRAIGHT)
		{
			self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		}
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		if (G->time < self->ad_attack_finished)
		{
			return;
		}
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 0.0f));
		if (!((self->ad_enemydist > qk::ad_MONAI_RANGEDROLE) && (qbi::random () < 0.300000012f)))
		{
			return;
		}
		if (qc::ad_visblocked (self, self->enemy) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
		self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		if (!(self->ad_attack_state != qk::AS_STRAIGHT))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 0.0f));
		if ((qbi::random () < 0.150000006f) && (self->ad_enemydist > qk::ad_MONAI_RANGEDROLE))
		{
			self.set (&qfields::ad_attack_sidedeny, (G->time + 1.0f) + qbi::random ());
			self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
			return;
		}
		if (!(self->ad_attack_sidedeny < G->time))
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::ad_AS_SIDESTEP);
		return;
	}
	if (qc::ad_visblocked (self, self->enemy) != 0.0f)
	{
		return;
	}
	qc::ad_SUB_AttackFinished (self, 1.0f + (2.0f * qbi::random ()));
	self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
}

// ad/ad_ai_checkattack.qc:1628
void ad_DGuardQCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DGuardQCheckAttack);
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_FAR)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEDGUARDQ, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (E (G->self)->ad_movespeed > 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (game::self (), (1.39999998f * qbi::random ()) + 0.800000012f);
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if ((E (G->self)->ad_enemydist > qk::ad_MONAI_CHARGEDGARDQ1) && (E (G->self)->ad_enemydist < qk::ad_MONAI_CHARGEDGARDQ2))
	{
		if ((G->time > E (G->self)->ad_attack_finished) && (qbi::random () < 0.200000003f))
		{
			qc::ad_SUB_AttackFinished (game::self (), (1.39999998f * qbi::random ()) + 0.800000012f);
			QCALLD (E (G->self)->ad_th_missile);
			return;
		}
		QCALLD (E (G->self)->ad_th_charge);
		return;
	}
	if (E (G->self)->ad_enemydist > qk::ad_MONAI_RANGEDGARDQ)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (qbi::random () < 0.5f)
		{
			qc::ad_SUB_AttackFinished (game::self (), (1.39999998f * qbi::random ()) + 0.800000012f);
			QCALLD (E (G->self)->ad_th_missile);
		}
	}
}

// ad/ad_ai_checkattack.qc:1684
void ad_DSergeantCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DSergeantCheckAttack);
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEFRONT, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (!QI (qc::ad_visxray (game::self (),
		                         Ent (QI (E (G->self)->enemy.bits ())),
		                         E (G->self)->ad_attack_offset,
		                         glm::vec3 (0.0f, 0.0f, 10.0f),
		                         0.0f)))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		game::self ().set (&qfields::height, qbi::fabs (E (G->self)->origin.z - E (E (G->self)->enemy)->origin.z));
		// if (ad_ai_checkmelee(ad_MONAI_CHARGEFLAIL,ad_FALSE) && self.height < ad_MONAI_CHARGEZAXIS
		float t0 = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_CHARGEFLAIL, 0.0f);
		if (!(t0 && (t0 != 0.0f) && (E (G->self)->height < qk::ad_MONAI_CHARGEZAXIS) &&
		      (E (G->self)->ad_attack_timer < G->time)))
		{
			return;
		}
		if (E (G->self)->ad_attack_finished < G->time)
		{
			qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
		}
		QCALLD (E (G->self)->ad_th_charge);
		return;
	}
	if (!QI (qc::ad_visxray (game::self (),
	                         Ent (QI (E (G->self)->enemy.bits ())),
	                         E (G->self)->ad_attack_offset,
	                         glm::vec3 (0.0f, 0.0f, 10.0f),
	                         0.0f)))
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
}

// ad/ad_ai_checkattack.qc:1740
void ad_DLordCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DLordCheckAttack);
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEFRONT, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (!QI (qc::ad_visxray (game::self (),
		                         Ent (QI (E (G->self)->enemy.bits ())),
		                         E (G->self)->ad_attack_offset,
		                         glm::vec3 (0.0f, 0.0f, 0.0f),
		                         0.0f)))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (!QI (qc::ad_visxray (game::self (),
	                         Ent (QI (E (G->self)->enemy.bits ())),
	                         E (G->self)->ad_attack_offset,
	                         glm::vec3 (0.0f, 0.0f, 0.0f),
	                         0.0f)))
	{
		return;
	}
	if ((E (G->self)->ad_enemydist < qk::ad_MONAI_RANGEDLORD) && (qbi::random () < 0.400000006f))
	{
		qc::ad_SUB_AttackFinished (game::self (), 3.0f + (qbi::random () * 2.0f));
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (E (G->self)->ad_enemydist >= qk::ad_MONAI_RANGEDLORD && qbi::random () < 0.600000024f)
	{
		qc::ad_SUB_AttackFinished (game::self (), 5.0f + qbi::random ());
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
}

// ad/ad_ai_checkattack.qc:1793
void ad_DPrinceCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DPrinceCheckAttack);
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEFRONT, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (G->ad_skill <= qk::ad_SKILL_NORMAL)
	{
		game::self ().set (&qfields::ad_attack_count, 6.0f);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_count, 12.0f);
	}
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		game::self ().set (&qfields::ad_weaponstate, 2.0f);
	}
	else if (E (E (G->self)->enemy)->origin.z > (E (G->self)->origin.z + qk::ad_MONAI_STEPLARGE))
	{
		game::self ().set (&qfields::ad_weaponstate, 2.0f);
	}
	else
	{
		if (!QI (qc::ad_HazardProjectile_CheckLimit (G->self, E (G->self)->ad_attack_count)))
		{
			game::self ().set (&qfields::ad_weaponstate, 2.0f);
		}
		else if (E (G->self)->ad_enemydist < qk::ad_MONAI_RANGEDPRINCE)
		{
			game::self ().set (&qfields::ad_weaponstate, 1.0f);
		}
		else
		{
			game::self ().set (&qfields::ad_weaponstate, 2.0f);
		}
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
	}
	else if (E (G->self)->ad_weaponstate > 1.0f)
	{
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
	}
	else
	{
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + qbi::random ());
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
}

// ad/ad_ai_checkattack.qc:1849
void ad_DFuryCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DFuryCheckAttack);
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEFRONT, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (!QI (qc::ad_visxray (game::self (),
		                         Ent (QI (E (G->self)->enemy.bits ())),
		                         E (G->self)->ad_attack_offset,
		                         glm::vec3 (0.0f, 0.0f, 0.0f),
		                         0.0f)))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		QCALLD (E (G->self)->ad_th_slide);
		return;
	}
	if (E (G->self)->jump_flag < G->time && qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) &&
	    !qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
	{
		if (E (E (G->self)->enemy)->origin.z <= E (G->self)->origin.z)
		{
			if ((E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.x) &&
			    (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y))
			{
				qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
				// Reset last object touched
				game::self ().set (&qfields::ad_jumptouch, G->world);
				// Number of times jumped
				game::self ().set (&qfields::count, 0.0f);
				if (qbi::random () < 0.649999976f)
				{
					QCALLD (E (G->self)->ad_th_jump);
					return;
				}
				QCALLD (E (G->self)->ad_th_charge);
				return;
			}
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (!QI (qc::ad_visxray (game::self (),
	                         Ent (QI (E (G->self)->enemy.bits ())),
	                         E (G->self)->ad_attack_offset,
	                         glm::vec3 (0.0f, 0.0f, 0.0f),
	                         0.0f)))
	{
		return;
	}
	// range < 120 map units
	if (G->ad_enemy_range == qk::RANGE_MELEE)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// range < 500 map units
	}
	else if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
	}
	else
	{
		if (G->ad_enemy_range > qk::RANGE_NEAR && E (G->self)->jump_flag == qk::ad_LARGE_TIMER)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.400000006f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
		}
	}
	if (qbi::random () < E (G->self)->ad_attack_chance)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	}
}

// ad/ad_ai_checkattack.qc:1923
void ad_JusticeCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JusticeCheckAttack);
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if (E (G->self)->ad_enemydist > E (G->self)->ad_meleerange)
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (game::self (), 1.0f + (2.0f * qbi::random ()));
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEJUSTICE, 0.0f) != 0.0f)
	{
		if ((E (G->self)->ad_enemydist > qk::ad_MONAI_CLOSEJUSTICE) && (qbi::random () < 0.5f))
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (!QI (qc::ad_visxray (game::self (),
	                         Ent (QI (E (G->self)->enemy.bits ())),
	                         E (G->self)->ad_attack_offset,
	                         glm::vec3 (0.0f, 0.0f, 0.0f),
	                         0.0f)))
	{
		return;
	}
	int t0 = QI (E (G->self)->jump_flag < G->time);
	if (t0)
	{
		F (OFS_RETURN) = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (QF (t0) && F (OFS_RETURN) && !qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
	{
		if (E (E (G->self)->enemy)->origin.z <= E (G->self)->origin.z)
		{
			if ((E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.x) &&
			    (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y))
			{
				qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
				// Reset last object touched
				game::self ().set (&qfields::ad_jumptouch, G->world);
				// Number of times jumped
				game::self ().set (&qfields::count, 0.0f);
				QCALLD (E (G->self)->ad_th_jump);
				return;
			}
		}
	}
	if (E (G->self)->ad_enemydist < qk::ad_MONAI_RANGEJUSTICE)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
}

// ad/ad_ai_checkattack.qc:2076
void ad_DCrossCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DCrossCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEKNIGHT, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if (!QI (qc::ad_visblocked_wide (game::self (),
		                                 Ent (QI (E (G->self)->enemy.bits ())),
		                                 E (G->self)->ad_attack_offset,
		                                 glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if ((G->ad_enemy_range == qk::RANGE_NEAR) || E (G->self)->ad_enemymaxdist)
	{
		if (!QI (qc::ad_visblocked_wide (game::self (),
		                                 Ent (QI (E (G->self)->enemy.bits ())),
		                                 E (G->self)->ad_attack_offset,
		                                 glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
			QCALLD (E (G->self)->ad_th_slide);
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		QCALLD (E (G->self)->ad_th_missile);
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
}

// ad/ad_ai_checkattack.qc:2121
void ad_ZombiekCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ZombiekCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEEKNIGHT, 0.0f) != 0.0f)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (qbi::random () < qk::ad_MONAI_TURRETMODE)
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	self.set (&qfields::ad_attack_chance, 0.300000012f + (G->ad_skill * 0.100000001f));
	if (qbi::random () < self->ad_attack_chance)
	{
		if ((self->ad_enemydist > self->ad_jumprange.x) && (self->ad_enemydist < self->ad_jumprange.y))
		{
			qc::ad_SUB_AttackFinished (self, 2.0f + (qbi::random () * 2.0f));
			// Reset last object touched
			self.set (&qfields::ad_jumptouch, G->world);
			// Number of times jumped
			self.set (&qfields::count, 0.0f);
			// JUMP JUMP JUMP!
			self.set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
		}
	}
}

// ad/ad_ai_checkattack.qc:2159
void ad_BoilCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BoilCheckAttack);
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (self->ad_enemydist < qk::ad_MONAI_MELEEBOIL)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
	}
}

// ad/ad_ai_checkattack.qc:2170
void ad_SpawnCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnCheckAttack);
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESPAWN, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (qbi::random () < qk::ad_MONAI_TURRETMODE)
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (G->ad_enemy_range == qk::RANGE_MELEE)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		game::self ().set (&qfields::ad_attack_finished, 0.0f);
	}
	else if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
	}
	else if (G->ad_enemy_range == qk::RANGE_MID)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0500000007f);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
	}
	if (qbi::random () < E (G->self)->ad_attack_chance)
	{
		qc::ad_SUB_AttackFinished (game::self (), 2.0f * qbi::random ());
		// Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		// JUMP JUMP JUMP!
		game::self ().set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}

// ad/ad_ai_checkattack.qc:2224
void ad_DemonCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DemonCheckAttack);
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEEDEMON, 0.0f) != 0.0f)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (qbi::random () < qk::ad_MONAI_TURRETMODE)
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->jump_flag < G->time)
	{
		if ((self->origin.z + self->mins.z) >
		    ((E (self->enemy)->origin.z + E (self->enemy)->mins.z) + (0.75f * E (self->enemy)->size.z)))
		{
			return;
		}
		if ((self->origin.z + self->maxs.z) <
		    ((E (self->enemy)->origin.z + E (self->enemy)->mins.z) + (0.25f * E (self->enemy)->size.z)))
		{
			return;
		}
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
		if (self->ad_enemydist < self->ad_jumprange.x)
		{
			return;
		}
		bi::traceline (self->origin, self->origin + glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, self);
		self.set (&qfields::height, qbi::fabs (qbi::vlen (G->trace_endpos - self->origin)));
		if (self->height < qk::ad_MONAI_JUMPDEMONCHECK)
		{
			return;
		}
		self.set (&qfields::pos1, self->origin);
		self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->pos1));
		if (!QI (qc::ad_walkmove (self, self->ideal_yaw, 16.0f)))
		{
			bi::setorigin (self, self->pos1);
			return;
		}
		// walkmove successful, move demon back
		bi::setorigin (self, self->pos1);
		// Reset last object touched
		self.set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		self.set (&qfields::count, 0.0f);
		// JUMP JUMP JUMP!
		self.set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}

// ad/ad_ai_checkattack.qc:2283
void ad_ScorpionCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ScorpionCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESCORPION, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		// AD support: melee arc: facing away, it turns first (ad_ai_run_melee; fight.qc)
		if (qc::VR_MeleeArc_Launch (game::self ()) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
		}
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SCORPION_STINGER) != 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (Ent (QI (E (G->self)->enemy.bits ()))));
		if (!QI (qc::ad_visblocked_wide (game::self (), G->self, E (G->self)->ad_attack_offset, QV (OFS_RETURN))))
		{
			return;
		}
		if (!(E (G->self)->jump_flag < G->time))
		{
			return;
		}
		float t90 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
		game::self ().set (&qfields::ad_enemydist, t90);
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		// Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		game::self ().set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
		return;
	}
	// range < 120 map units
	if (G->ad_enemy_range == qk::RANGE_MELEE)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
		// range < 500 map units
	}
	else if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
		// range < 1000 map units
	}
	else if (G->ad_enemy_range == qk::RANGE_MID)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
	}
	if (qbi::random () < E (G->self)->ad_attack_chance)
	{
		qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	}
}

// ad/ad_ai_checkattack.qc:2339
void ad_DogCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DogCheckAttack);
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEEDOG, 0.0f) != 0.0f)
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->ad_movespeed < 0.0f)
	{
		if (qbi::random () < qk::ad_MONAI_TURRETMODE)
		{
			return;
		}
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (self->jump_flag < G->time)
	{
		if ((self->origin.z + self->mins.z) >
		    ((E (self->enemy)->origin.z + E (self->enemy)->mins.z) + (0.75f * E (self->enemy)->size.z)))
		{
			return;
		}
		if ((self->origin.z + self->maxs.z) <
		    ((E (self->enemy)->origin.z + E (self->enemy)->mins.z) + (0.25f * E (self->enemy)->size.z)))
		{
			return;
		}
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
		if (self->ad_enemydist < self->ad_jumprange.x)
		{
			return;
		}
		if (self->ad_enemydist > self->ad_jumprange.y)
		{
			return;
		}
		if (E (self->enemy)->origin.z > self->origin.z)
		{
			return;
		}
		// Reset last object touched
		self.set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		self.set (&qfields::count, 0.0f);
		self.set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}

// ad/ad_ai_checkattack.qc:2383
void ad_SpiderCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpiderCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESPIDER, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SPIDER_LARGE) != 0.0f)
	{
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if ((G->ad_enemy_range == qk::RANGE_FAR) ||
		    qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
		{
			if (E (G->self)->ad_attack_state != qk::AS_STRAIGHT)
			{
				game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
				QCALLD (E (G->self)->ad_th_run);
			}
			return;
		}
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < E (G->self)->ad_attack_chance)
		{
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		if (G->ad_enemy_range == qk::RANGE_MID)
		{
			if (!(E (G->self)->ad_attack_state != qk::AS_STRAIGHT))
			{
				return;
			}
			game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
			QCALLD (E (G->self)->ad_th_run);
			return;
		}
		if (!(E (G->self)->ad_attack_state != qk::AS_SLIDING))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
		QCALLD (E (G->self)->ad_th_slide);
		return;
	}
	if (E (G->self)->jump_flag < G->time)
	{
		float t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		if (t0 > ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		if (t0 < ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		float t92 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
		game::self ().set (&qfields::ad_enemydist, t92);
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		game::self ().set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}

// ad/ad_ai_checkattack.qc:2460
void ad_SteelclawCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SteelclawCheckAttack);
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEESTEELCLAW, 0.0f) && (qbi::random () < 0.5f))
	{
		self.set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	QSETV (OFS_RETURN, qc::VR_AD_ViewOfs (self->enemy));
	if (!QI (qc::ad_visblocked_wide (self, self, self->ad_attack_offset, QV (OFS_RETURN))))
	{
		return;
	}
	if (self->jump_flag < G->time)
	{
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
		if (self->ad_enemydist < self->ad_jumprange.x)
		{
			return;
		}
		if (self->ad_enemydist > self->ad_jumprange.y)
		{
			return;
		}
		// Reset last object touched
		self.set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		self.set (&qfields::count, 0.0f);
		self.set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}

// ad/ad_ai_checkattack.qc:2491
void ad_ElfCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ElfCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEELF, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_ELF_MAGIC) != 0.0f)
	{
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if ((G->ad_enemy_range == qk::RANGE_FAR) ||
		    qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
		{
			if (E (G->self)->ad_attack_state != qk::AS_STRAIGHT)
			{
				game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
				QCALLD (E (G->self)->ad_th_run);
			}
			return;
		}
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < E (G->self)->ad_attack_chance)
		{
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		if (G->ad_enemy_range == qk::RANGE_MID)
		{
			if (!(E (G->self)->ad_attack_state != qk::AS_STRAIGHT))
			{
				return;
			}
			game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
			QCALLD (E (G->self)->ad_th_run);
			return;
		}
		if (!(E (G->self)->ad_attack_state != qk::AS_SLIDING))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
		QCALLD (E (G->self)->ad_th_slide);
		return;
	}
	if (E (G->self)->jump_flag < G->time)
	{
		float t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		if (t0 > ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		if (t0 < ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		float t92 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
		game::self ().set (&qfields::ad_enemydist, t92);
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		game::self ().set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}

// ad/ad_ai_checkattack.qc:2568
void ad_VorelingCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_VorelingCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEVORELING, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_VORELING_LARGE) != 0.0f)
	{
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if ((G->ad_enemy_range == qk::RANGE_FAR) ||
		    qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
		{
			if (E (G->self)->ad_attack_state != qk::AS_STRAIGHT)
			{
				game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
				QCALLD (E (G->self)->ad_th_run);
			}
			return;
		}
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < E (G->self)->ad_attack_chance)
		{
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		if (G->ad_enemy_range == qk::RANGE_MID)
		{
			if (!(E (G->self)->ad_attack_state != qk::AS_STRAIGHT))
			{
				return;
			}
			game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
			QCALLD (E (G->self)->ad_th_run);
			return;
		}
		if (!(E (G->self)->ad_attack_state != qk::AS_SLIDING))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
		QCALLD (E (G->self)->ad_th_slide);
		return;
	}
	if (E (G->self)->jump_flag < G->time)
	{
		float t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		if (t0 > ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		if (t0 < ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		float t92 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
		game::self ().set (&qfields::ad_enemydist, t92);
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		game::self ().set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}

// ad/ad_ai_checkattack.qc:2646
void ad_SwamplingCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SwamplingCheckAttack);
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESWAMPLING, 0.0f) != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SWAMPLING_LARGE) != 0.0f)
	{
		if (!QI (G->ad_enemy_vis))
		{
			return;
		}
		if (G->time < E (G->self)->ad_attack_finished)
		{
			return;
		}
		if ((G->ad_enemy_range == qk::RANGE_FAR) ||
		    qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
		{
			if (E (G->self)->ad_attack_state != qk::AS_STRAIGHT)
			{
				game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
				QCALLD (E (G->self)->ad_th_run);
			}
			return;
		}
		// range < 120 map units
		if (G->ad_enemy_range == qk::RANGE_MELEE)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.899999976f);
			// range < 500 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_NEAR)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.600000024f);
			// range < 1000 map units
		}
		else if (G->ad_enemy_range == qk::RANGE_MID)
		{
			game::self ().set (&qfields::ad_attack_chance, 0.200000003f);
		}
		else
		{
			game::self ().set (&qfields::ad_attack_chance, 0.0f);
		}
		if (qbi::random () < E (G->self)->ad_attack_chance)
		{
			qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		if (G->ad_enemy_range == qk::RANGE_MID)
		{
			if (!(E (G->self)->ad_attack_state != qk::AS_STRAIGHT))
			{
				return;
			}
			game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
			QCALLD (E (G->self)->ad_th_run);
			return;
		}
		if (!(E (G->self)->ad_attack_state != qk::AS_SLIDING))
		{
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
		QCALLD (E (G->self)->ad_th_slide);
		return;
	}
	if (E (G->self)->jump_flag < G->time)
	{
		float t0 = E (G->self)->origin.z + E (G->self)->mins.z;
		if (t0 > ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.75f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		t0 = E (G->self)->origin.z + E (G->self)->maxs.z;
		if (t0 < ((E (E (G->self)->enemy)->origin.z + E (E (G->self)->enemy)->mins.z) +
		          (0.25f * E (E (G->self)->enemy)->size.z)))
		{
			return;
		}
		float t92 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
		game::self ().set (&qfields::ad_enemydist, t92);
		if (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.x)
		{
			return;
		}
		if (E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.y)
		{
			return;
		}
		if (E (E (G->self)->enemy)->origin.z > E (G->self)->origin.z)
		{
			return;
		}
		// Reset last object touched
		game::self ().set (&qfields::ad_jumptouch, G->world);
		// Number of times jumped
		game::self ().set (&qfields::count, 0.0f);
		game::self ().set (&qfields::ad_attack_state, qk::ad_AS_JUMP);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
