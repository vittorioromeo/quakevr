// ad_mon_dcrossbow.cpp -- the game code of QuakeC's ad/ad_mon_dcrossbow.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon_dcrossbow.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dcrossbow.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_dcrossbow.qc:96
float VR_ADKnightBoltSpeed ()
{
	QCPP_FN (VR_ADKnightBoltSpeed);
	return (qk::ad_SPEED_DCROSS + (G->ad_skill * qk::ad_SPEED_BOLTSKILL)) *
	       qbi::cvar_hget (G->cvarh_vr_adknight_bolt_scale);
}

// ad/ad_mon_dcrossbow.qc:248
static void ad_dcrossbow_stand10_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_stand10 =[ $stand10, ad_dcrossbow_stand1 ] {
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	if (qbi::random () < qk::ad_MON_IDLE_ANIMATION)
	{
		game::self ().set (&qfields::ad_idlebusy, 1.0f);
		game::self ().set (&qfields::lefty, E (G->self)->lip);
		for (;;)
		{
			QCPP_LOOP ();
			if (!(E (G->self)->lefty == E (G->self)->lip))
				break;
			game::self ().set (&qfields::lefty, qbi::rint (qbi::random () * 6.0f));
		}
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		// Scratch back
		if (E (G->self)->lip < 1.0f)
		{
			game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_standE1));
			// Look at weapon
		}
		else if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_standD1));
			// Ready, steady, hold!
		}
		else if (E (G->self)->lip < 3.0f)
		{
			game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_standC1));
			// Dust off crossbow
		}
		else if (E (G->self)->lip < 4.0f)
		{
			game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_standF1));
			// Look around
		}
		else if (E (G->self)->lip < 5.0f)
		{
			game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_standA1));
			// Hold crossbow up
		}
		else
		{
			game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_standB1));
		}
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_dcrossbow.qc:267
static void ad_dcrossbow_walk1_act (Ent)
{
	// void() ad_dcrossbow_walk1 =[ $walk1,  ad_dcrossbow_walk2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dcrossbow.qc:286
static void ad_dcrossbow_run1_act (Ent)
{
	// void() ad_dcrossbow_run1 =[ $run1, ad_dcrossbow_run2 ] { ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dcrossbow.qc:307
void ad_dcrossbow_shot (Ent self)
{
	QCPP_FN (ad_dcrossbow_shot);
	glm::vec3 ad_dir;
	// AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::ad_dcrossbow_shot), qk::VR_AIM_NARROW) != 0.0f)
	{
		return;
	}
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, QS ("weapons/crossbow_fire.wav"), 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_attack_speed, qc::VR_ADKnightBoltSpeed ());
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_DCROSSTRACK) != 0.0f)
	{
		ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
	}
	else
	{
		ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
	}
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_BOLT1, self->ad_attack_speed);
}

// ad/ad_mon_dcrossbow.qc:351
static void ad_dcrossbow_fire15_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_fire15 =[ $tfire15, ad_dcrossbow_fire16] {
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = qk::CHAN_WEAPON;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (552387, 5, game::entry<qc::sound>);
}

// ad/ad_mon_dcrossbow.qc:366
void ad_dcrossbow_checkattack ()
{
	QCPP_FN (ad_dcrossbow_checkattack);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		game::playFrame (game::Fn (fnum::ad_dcrossbow_stop1));
		return;
	}
	if (qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		game::self ().set (&qfields::ad_weaponswitch, G->time + qk::ad_CROSS_TIMEOUT);
		if (QI (qc::ad_visblocked_wide (game::self (),
		                                Ent (QI (E (G->self)->enemy.bits ())),
		                                E (G->self)->ad_attack_offset,
		                                glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			return;
		}
		if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEKNIGHT, 0.0f) != 0.0f)
		{
			QCALLD (E (G->self)->ad_th_melee);
			return;
		}
		float ad_boltspeed = qc::VR_ADKnightBoltSpeed ();
		QSETV (OFS_RETURN,
		       qc::ad_SUB_Tracking (game::self (),
		                            E (G->self)->ad_attack_track,
		                            E (G->self)->ad_attack_offset,
		                            Ent (QI (E (G->self)->enemy.bits ())),
		                            ad_boltspeed));
		QSETV3 (G->self, fld::ad_attack_track, 552449, QV (OFS_RETURN));
		game::self ().set (&qfields::ad_attack_chance, E (G->self)->ad_attack_chance + 0.200000003f);
		if (!(qbi::random () < E (G->self)->ad_attack_chance))
		{
			return;
		}
		game::playFrame (game::Fn (fnum::ad_dcrossbow_fire1));
		return;
	}
	if (E (G->self)->ad_weaponswitch < (G->time + 0.100000001f))
	{
		game::playFrame (game::Fn (fnum::ad_dcrossbow_stop1));
		return;
	}
	if (E (G->self)->ad_attack_state == qk::AS_MISSILE)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_slide1));
	}
}

// ad/ad_mon_dcrossbow.qc:406
static void ad_dcrossbow_slide1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slide1 =[ $tslide1, ad_dcrossbow_slide2 ] {ad_ai_run_slide(4);
	qc::ad_ai_run_slide (game::self (), 4.0f);
	// Update type of attack
	game::self ().set (&qfields::ad_attack_state, qk::AS_SLIDING);
	// higher chance to attack because moving
	game::self ().set (&qfields::ad_attack_chance, 0.5f);
	// reset enemy origin ready for tracking
	glm::vec3 v0 = E (E (G->self)->enemy)->origin;
	game::self ().set (&qfields::ad_attack_track, v0);
	// Start tracking the player
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:414
static void ad_dcrossbow_slide4_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slide4 =[ $tslide4, ad_dcrossbow_slide5 ] {ad_ai_run_slide(2);ad_dcrossbow_checkattack();ad_monster_footstep(ad_FALSE);};
	qc::ad_ai_run_slide (game::self (), 2.0f);
	qc::ad_dcrossbow_checkattack ();
	qc::ad_monster_footstep (game::self (), 0.0f);
}

// ad/ad_mon_dcrossbow.qc:418
static void ad_dcrossbow_slide8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slide8 =[ $tslide8, ad_dcrossbow_slide1 ] {ad_ai_run_slide(2);
	qc::ad_ai_run_slide (game::self (), 2.0f);
	if (!QI (qc::ad_visblocked_wide (game::self (),
	                                 Ent (QI (E (G->self)->enemy.bits ())),
	                                 glm::vec3 (0.0f, 0.0f, 28.0f),
	                                 glm::vec3 (0.0f, 0.0f, 0.0f))))
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_hold1));
		return;
	}
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:425
static void ad_dcrossbow_slideup1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slideup1 =[ $tready1, ad_dcrossbow_slideup2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Crossbow animation state
	self.set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN);
	// Randomize strafe direction
	self.set (&qfields::lefty, qbi::rint (qbi::random ()));
}

// ad/ad_mon_dcrossbow.qc:434
static void ad_dcrossbow_slideup7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slideup7 =[ $tready7, ad_dcrossbow_slide1 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Don't exit straight away
	self.set (&qfields::ad_weaponswitch, G->time + qk::ad_CROSS_TIMEOUT);
	// Crossbow animation in correct state for slide/hold
	self.set (&qfields::ad_weaponstate, qk::ad_CROSS_UP);
}

// ad/ad_mon_dcrossbow.qc:441
void ad_dcrossbow_checkslide ()
{
	QCPP_FN (ad_dcrossbow_checkslide);
	if (E (G->self)->ad_weaponstate == qk::ad_CROSS_DOWN)
	{
		game::playFrame (game::Fn (fnum::ad_dcrossbow_slideup1));
		return;
	}
	game::playFrame (game::Fn (fnum::ad_dcrossbow_slide1));
}

// ad/ad_mon_dcrossbow.qc:449
static void ad_dcrossbow_hold1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_hold1 =[ $thold1, ad_dcrossbow_hold2 ] {ad_ai_face();
	qc::ad_ai_face (game::self ());
	// Update type of attack
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	if (E (G->self)->ad_attack_chance < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.5f);
		// Initial chance of attack is low
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// reset enemy origin ready for tracking
	}
	glm::vec3 v0 = E (E (G->self)->enemy)->origin;
	game::self ().set (&qfields::ad_attack_track, v0);
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:461
static void ad_dcrossbow_hold6_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_hold6 =[ $thold6, ad_dcrossbow_hold1 ] {
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_dcrossbow_slide1));
		return;
	}
	qc::ad_dcrossbow_checkattack ();
}

// ad/ad_mon_dcrossbow.qc:468
static void ad_dcrossbow_ready1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_ready1 =[ $tready1, ad_dcrossbow_ready2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Crossbow animation state
	self.set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN);
	// Randomize strafe direction
	self.set (&qfields::lefty, qbi::rint (qbi::random ()));
}

// ad/ad_mon_dcrossbow.qc:477
static void ad_dcrossbow_ready7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_ready7 =[ $tready7, ad_dcrossbow_hold1 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Don't exit straight away
	self.set (&qfields::ad_weaponswitch, G->time + qk::ad_CROSS_TIMEOUT);
	// Crossbow animation in correct state for slide/hold
	self.set (&qfields::ad_weaponstate, qk::ad_CROSS_UP);
}

// ad/ad_mon_dcrossbow.qc:507
static void ad_dcrossbow_smash7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_smash7 =[ $smash8, ad_dcrossbow_smash8 ] {ad_monster_footstep(ad_FALSE);self.ad_meleecontact=ad_TRUE;ad_ai_meleesmash(15);};
	qc::ad_monster_footstep (game::self (), 0.0f);
	game::self ().set (&qfields::ad_meleecontact, 1.0f);
	qc::ad_ai_meleesmash (15.0f);
}

// ad/ad_mon_dcrossbow.qc:508
static void ad_dcrossbow_smash8_act (Ent)
{
	// void() ad_dcrossbow_smash8 =[ $smash9, ad_dcrossbow_smash9 ] {ad_ai_charge(3);ad_ai_melee();self.ad_meleecontact=ad_FALSE;};
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
}

// ad/ad_mon_dcrossbow.qc:515
void ad_dcrossbow_melee (Ent self)
{
	QCPP_FN (ad_dcrossbow_melee);
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (game::Fn (fnum::ad_dcrossbow_slice1), self);
		return;
	}
	game::playFrame (game::Fn (fnum::ad_dcrossbow_smash1), self);
	self.set (&qfields::ad_meleeattack, 0.0f);
}

// ad/ad_mon_dcrossbow.qc:524
void ad_dcrossbow_checkmelee ()
{
	QCPP_FN (ad_dcrossbow_checkmelee);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		qc::ad_ai_run (0.0f);
		return;
	}
	if (!QI (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEKNIGHT, 0.0f)))
	{
		// Start with higher percentage
		game::self ().set (&qfields::ad_attack_chance, -1.0f);
		// Raise up crossbow ready
		game::playFrame (game::Fn (fnum::ad_dcrossbow_ready1));
		return;
	}
	qc::ad_dcrossbow_melee (game::self ());
}

// ad/ad_mon_dcrossbow.qc:561
void ad_dcrossbow_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_FN (ad_dcrossbow_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->ad_pain_check > 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		if (self->ad_pain_check == 1.0f)
		{
			// classic, body recoil
			if (qbi::random () < 0.850000024f)
			{
				game::playFrame (game::Fn (fnum::ad_dcrossbow_painA1), self);
				return;
			}
			// Cool stumble, hand over mouth
			game::playFrame (game::Fn (fnum::ad_dcrossbow_painD1), self);
			// long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			return;
		}
		if (self->ad_pain_check == 2.0f)
		{
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			self.set (&qfields::ad_axhitme, 0.0f);
			game::playFrame (game::Fn (fnum::ad_dcrossbow_painD1), self);
		}
	}
}

// ad/ad_mon_dcrossbow.qc:588
static void ad_dcrossbow_die3_act (Ent)
{
	// void() ad_dcrossbow_die3 =[ $death3, ad_dcrossbow_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dcrossbow.qc:594
static void ad_dcrossbow_die8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_die8 =[ $death8, ad_dcrossbow_die9 ] {ad_ai_forward(10);
	qc::ad_ai_forward (self, 10.0f);
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_WOOD), 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_dcrossbow.qc:624
void ad_dcrossbow_die ()
{
	QCPP_FN (ad_dcrossbow_die);
	qc::ad_monster_death_precheck ();
	qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, QS ("knight/kdeath.wav"), 1.0f, qk::ATTN_NORM);
		if (qbi::random () > 0.5f)
		{
			game::playFrame (game::Fn (fnum::ad_dcrossbow_die1));
			return;
		}
		game::playFrame (game::Fn (fnum::ad_dcrossbow_dieb1));
	}
}

// ad/ad_mon_dcrossbow.qc:641
void ad_dcrossbow_crossbow_sound (Ent self)
{
	QCPP_FN (ad_dcrossbow_crossbow_sound);
	qc::sound (self, qk::CHAN_WEAPON, QS ("weapons/crossbow_swipe.wav"), 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_dcrossbow.qc:649
void ad_monster_dcrossbow ()
{
	QCPP_FN (ad_monster_dcrossbow);
	if (qc::ad_monster_checkspawn (game::self ()) == 1.0f)
	{
		return;
	}
	// AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	if (qc::VR_HUM_Replace (qk::VR_HUM_V_CROSSBOW) != 0.0f)
	{
		return;
	}
	// crossbow guy
	game::self ().set (&qfields::mdl, QS ("progs/mon_dcrossbow.mdl"));
	game::self ().set (&qfields::ad_headmdl, QS ("progs/h_dcrossbow.mdl"));
	// Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, QS ("progs/w_dcrossbow.mdl"));
	// left foot
	game::self ().set (&qfields::ad_gib2mdl, QS ("progs/gib_knfoot_l.mdl"));
	// right foot
	game::self ().set (&qfields::ad_gib3mdl, QS ("progs/gib_knfoot_r.mdl"));
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT1));
	bi::precache_model (E (G->self)->ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	game::self ().set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_WOOD);
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	game::self ().set (&qfields::ad_idle_sound, QS ("dknight/dcross_idle.wav"));
	bi::precache_sound (E (G->self)->ad_idle_sound);
	game::self ().set (&qfields::ad_idle_soundcom, QS ("dknight/dcross_idlecom.wav"));
	bi::precache_sound (E (G->self)->ad_idle_soundcom);
	game::self ().set (&qfields::ad_pain_sound, QS ("knight/khurt.wav"));
	bi::precache_sound (E (G->self)->ad_pain_sound);
	bi::precache_sound (QS ("knight/kdeath.wav"));
	bi::precache_sound (QS ("weapons/bolt_hit1.wav"));
	bi::precache_sound (QS ("weapons/bolt_hit2.wav"));
	bi::precache_sound (QS ("weapons/bolt_hit3.wav"));
	bi::precache_sound (QS ("weapons/bolt_hit4.wav"));
	bi::precache_sound (QS ("weapons/crossbow_fire.wav"));
	bi::precache_sound (QS ("weapons/crossbow_swipe.wav"));
	game::self ().set (&qfields::ad_meleehitsound, QS ("weapons/crossbow_hit1.wav"));
	bi::precache_sound (E (G->self)->ad_meleehitsound);
	game::self ().set (&qfields::ad_sight_sound, QS ("weapons/crossbow_rdy.wav"));
	bi::precache_sound (E (G->self)->ad_sight_sound);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// precache gibs
		qc::ad_precache_poisongibs ();
		// Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
		// Green poison bolt
		bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT2));
		// Greener Green+++ Skin!?!
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		game::self ().set (&qfields::skin, 1.0f);
	}
	// No interaction with world
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
	}
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 75.0f);
	}
	// Can be gib from a rocket/grenade
	game::self ().set (&qfields::ad_gibhealth, -25.0f);
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	game::self ().set (&qfields::ad_pain_flinch, 40.0f);
	game::self ().set (&qfields::ad_pain_longanim, 1.0f);
	game::self ().set (&qfields::ad_steptype, qk::ad_FS_TYPEMEDIUM);
	// Maintain crossbow state
	game::self ().set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN);
	// Smash contact
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// Smash attack
	game::self ().set (&qfields::ad_meleerange, qk::ad_MONAI_MELEEFRONT);
	// Where to fire bolt from
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 12.0f, 28.0f));
	game::self ().set (&qfields::ad_deathstring, QS (" was skewered by a Crossbow Knight\n"));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_DCROSSSNIPER) != 0.0f)
	{
		game::self ().set (&qfields::ad_enemymaxdist, 1.0f);
	}
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	game::self ().set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_DCrossCheckAttack));
	game::self ().set (&qfields::ad_th_stand, game::Fn (fnum::ad_dcrossbow_stand1));
	game::self ().set (&qfields::ad_th_walk, game::Fn (fnum::ad_dcrossbow_walk1));
	game::self ().set (&qfields::ad_th_run, game::Fn (fnum::ad_dcrossbow_run1));
	game::self ().set (&qfields::ad_th_melee, game::Fn (fnum::ad_dcrossbow_melee));
	game::self ().set (&qfields::ad_th_missile, game::Fn (fnum::ad_dcrossbow_ready1));
	game::self ().set (&qfields::ad_th_slide, game::Fn (fnum::ad_dcrossbow_checkslide));
	game::self ().set (&qfields::ad_th_pain, game::Fn (fnum::ad_dcrossbow_pain));
	game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_dcrossbow_die));
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MONDCROSS);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_KNIGHT);
	game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dcrossbow[] = {
	// ad/ad_mon_dcrossbow.qc:104
	{fnum::ad_dcrossbow_standA1, 10, fnum::ad_dcrossbow_standA2, [] (Ent) { qc::ad_ai_stand (); }}, // $standA1
	{fnum::ad_dcrossbow_standA2, 11, fnum::ad_dcrossbow_standA3, [] (Ent) { qc::ad_ai_stand (); }}, // $standA2
	{fnum::ad_dcrossbow_standA3, 12, fnum::ad_dcrossbow_standA4, [] (Ent) { qc::ad_ai_stand (); }}, // $standA3
	{fnum::ad_dcrossbow_standA4, 13, fnum::ad_dcrossbow_standA5, [] (Ent) { qc::ad_ai_stand (); }}, // $standA4
	{fnum::ad_dcrossbow_standA5, 14, fnum::ad_dcrossbow_standA6, [] (Ent) { qc::ad_ai_stand (); }}, // $standA5
	{fnum::ad_dcrossbow_standA6, 15, fnum::ad_dcrossbow_standA7, [] (Ent) { qc::ad_ai_stand (); }}, // $standA6
	{fnum::ad_dcrossbow_standA7, 16, fnum::ad_dcrossbow_standA8, [] (Ent) { qc::ad_ai_stand (); }}, // $standA7
	{fnum::ad_dcrossbow_standA8, 17, fnum::ad_dcrossbow_standA9, [] (Ent) { qc::ad_ai_stand (); }}, // $standA8
	{fnum::ad_dcrossbow_standA9, 18, fnum::ad_dcrossbow_standA10, [] (Ent) { qc::ad_ai_stand (); }}, // $standA9
	{fnum::ad_dcrossbow_standA10, 19, fnum::ad_dcrossbow_standA11, [] (Ent) { qc::ad_ai_stand (); }}, // $standA10
	{fnum::ad_dcrossbow_standA11, 20, fnum::ad_dcrossbow_standA12, [] (Ent) { qc::ad_ai_stand (); }}, // $standA11
	{fnum::ad_dcrossbow_standA12, 21, fnum::ad_dcrossbow_standA13, [] (Ent) { qc::ad_ai_stand (); }}, // $standA12
	{fnum::ad_dcrossbow_standA13, 22, fnum::ad_dcrossbow_standA14, [] (Ent) { qc::ad_ai_stand (); }}, // $standA13
	{fnum::ad_dcrossbow_standA14, 23, fnum::ad_dcrossbow_standA15, [] (Ent) { qc::ad_ai_stand (); }}, // $standA14
	{fnum::ad_dcrossbow_standA15, 24, fnum::ad_dcrossbow_standA16, [] (Ent) { qc::ad_ai_stand (); }}, // $standA15
	{fnum::ad_dcrossbow_standA16, 25, fnum::ad_dcrossbow_standA17, [] (Ent) { qc::ad_ai_stand (); }}, // $standA16
	{fnum::ad_dcrossbow_standA17, 26, fnum::ad_dcrossbow_standA18, [] (Ent) { qc::ad_ai_stand (); }}, // $standA17
	{fnum::ad_dcrossbow_standA18, 27, fnum::ad_dcrossbow_standA19, [] (Ent) { qc::ad_ai_stand (); }}, // $standA18
	{fnum::ad_dcrossbow_standA19, 28, fnum::ad_dcrossbow_standA20, [] (Ent) { qc::ad_ai_stand (); }}, // $standA19
	{fnum::ad_dcrossbow_standA20, 29, fnum::ad_dcrossbow_standA21, [] (Ent) { qc::ad_ai_stand (); }}, // $standA20
	{fnum::ad_dcrossbow_standA21, 30, fnum::ad_dcrossbow_standA22, [] (Ent) { qc::ad_ai_stand (); }}, // $standA21
	{fnum::ad_dcrossbow_standA22, 31, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standA22

	// ad/ad_mon_dcrossbow.qc:128
	{fnum::ad_dcrossbow_standB1, 32, fnum::ad_dcrossbow_standB2, [] (Ent) { qc::ad_ai_stand (); }}, // $standB1
	{fnum::ad_dcrossbow_standB2, 33, fnum::ad_dcrossbow_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $standB2
	{fnum::ad_dcrossbow_standB3, 34, fnum::ad_dcrossbow_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $standB3
	{fnum::ad_dcrossbow_standB4, 35, fnum::ad_dcrossbow_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $standB4
	{fnum::ad_dcrossbow_standB5, 36, fnum::ad_dcrossbow_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $standB5
	{fnum::ad_dcrossbow_standB6, 37, fnum::ad_dcrossbow_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $standB6
	{fnum::ad_dcrossbow_standB7, 38, fnum::ad_dcrossbow_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $standB7
	{fnum::ad_dcrossbow_standB8, 39, fnum::ad_dcrossbow_standB9, [] (Ent) { qc::ad_ai_stand (); }}, // $standB8
	{fnum::ad_dcrossbow_standB9, 40, fnum::ad_dcrossbow_standB10, [] (Ent) { qc::ad_ai_stand (); }}, // $standB9
	{fnum::ad_dcrossbow_standB10, 41, fnum::ad_dcrossbow_standB11, [] (Ent) { qc::ad_ai_stand (); }}, // $standB10
	{fnum::ad_dcrossbow_standB11, 42, fnum::ad_dcrossbow_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $standB11
	{fnum::ad_dcrossbow_standB12, 43, fnum::ad_dcrossbow_standB13, [] (Ent) { qc::ad_ai_stand (); }}, // $standB12
	{fnum::ad_dcrossbow_standB13, 44, fnum::ad_dcrossbow_standB14, [] (Ent) { qc::ad_ai_stand (); }}, // $standB13
	{fnum::ad_dcrossbow_standB14, 45, fnum::ad_dcrossbow_standB15, [] (Ent) { qc::ad_ai_stand (); }}, // $standB14
	{fnum::ad_dcrossbow_standB15, 46, fnum::ad_dcrossbow_standB16, [] (Ent) { qc::ad_ai_stand (); }}, // $standB15
	{fnum::ad_dcrossbow_standB16, 47, fnum::ad_dcrossbow_standB17, [] (Ent) { qc::ad_ai_stand (); }}, // $standB16
	{fnum::ad_dcrossbow_standB17, 48, fnum::ad_dcrossbow_standB18, [] (Ent) { qc::ad_ai_stand (); }}, // $standB17
	{fnum::ad_dcrossbow_standB18, 49, fnum::ad_dcrossbow_standB19, [] (Ent) { qc::ad_ai_stand (); }}, // $standB18
	{fnum::ad_dcrossbow_standB19, 50, fnum::ad_dcrossbow_standB20, [] (Ent) { qc::ad_ai_stand (); }}, // $standB19
	{fnum::ad_dcrossbow_standB20, 51, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standB20

	// ad/ad_mon_dcrossbow.qc:150
	{fnum::ad_dcrossbow_standC1, 161, fnum::ad_dcrossbow_standC2, [] (Ent) { qc::ad_ai_stand (); }}, // $tready1
	{fnum::ad_dcrossbow_standC2, 162, fnum::ad_dcrossbow_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $tready2
	{fnum::ad_dcrossbow_standC3, 163, fnum::ad_dcrossbow_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $tready3
	{fnum::ad_dcrossbow_standC4, 164, fnum::ad_dcrossbow_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $tready4
	{fnum::ad_dcrossbow_standC5, 165, fnum::ad_dcrossbow_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $tready5
	{fnum::ad_dcrossbow_standC6, 166, fnum::ad_dcrossbow_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $tready6
	{fnum::ad_dcrossbow_standC7, 167, fnum::ad_dcrossbow_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $tready7
	{fnum::ad_dcrossbow_standC8, 168, fnum::ad_dcrossbow_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $thold1
	{fnum::ad_dcrossbow_standC9, 169, fnum::ad_dcrossbow_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $thold2
	{fnum::ad_dcrossbow_standC10, 170, fnum::ad_dcrossbow_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $thold3
	{fnum::ad_dcrossbow_standC11, 171, fnum::ad_dcrossbow_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $thold4
	{fnum::ad_dcrossbow_standC12, 172, fnum::ad_dcrossbow_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $thold5
	{fnum::ad_dcrossbow_standC13, 173, fnum::ad_dcrossbow_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $thold6
	{fnum::ad_dcrossbow_standC14, 193, fnum::ad_dcrossbow_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop1
	{fnum::ad_dcrossbow_standC15, 194, fnum::ad_dcrossbow_standC16, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop2
	{fnum::ad_dcrossbow_standC16, 195, fnum::ad_dcrossbow_standC17, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop3
	{fnum::ad_dcrossbow_standC17, 196, fnum::ad_dcrossbow_standC18, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop4
	{fnum::ad_dcrossbow_standC18, 197, fnum::ad_dcrossbow_standC19, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop5
	{fnum::ad_dcrossbow_standC19, 198, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop6

	// ad/ad_mon_dcrossbow.qc:171
	{fnum::ad_dcrossbow_standD1, 52, fnum::ad_dcrossbow_standD2, [] (Ent) { qc::ad_ai_stand (); }}, // $standD1
	{fnum::ad_dcrossbow_standD2, 53, fnum::ad_dcrossbow_standD3, [] (Ent) { qc::ad_ai_stand (); }}, // $standD2
	{fnum::ad_dcrossbow_standD3, 54, fnum::ad_dcrossbow_standD4, [] (Ent) { qc::ad_ai_stand (); }}, // $standD3
	{fnum::ad_dcrossbow_standD4, 55, fnum::ad_dcrossbow_standD5, [] (Ent) { qc::ad_ai_stand (); }}, // $standD4
	{fnum::ad_dcrossbow_standD5, 56, fnum::ad_dcrossbow_standD6, [] (Ent) { qc::ad_ai_stand (); }}, // $standD5
	{fnum::ad_dcrossbow_standD6, 57, fnum::ad_dcrossbow_standD7, [] (Ent) { qc::ad_ai_stand (); }}, // $standD6
	{fnum::ad_dcrossbow_standD7, 58, fnum::ad_dcrossbow_standD8, [] (Ent) { qc::ad_ai_stand (); }}, // $standD7
	{fnum::ad_dcrossbow_standD8, 59, fnum::ad_dcrossbow_standD9, [] (Ent) { qc::ad_ai_stand (); }}, // $standD8
	{fnum::ad_dcrossbow_standD9, 60, fnum::ad_dcrossbow_standD10, [] (Ent) { qc::ad_ai_stand (); }}, // $standD9
	{fnum::ad_dcrossbow_standD10, 61, fnum::ad_dcrossbow_standD11, [] (Ent) { qc::ad_ai_stand (); }}, // $standD10
	{fnum::ad_dcrossbow_standD11, 62, fnum::ad_dcrossbow_standD12, [] (Ent) { qc::ad_ai_stand (); }}, // $standD11
	{fnum::ad_dcrossbow_standD12, 63, fnum::ad_dcrossbow_standD13, [] (Ent) { qc::ad_ai_stand (); }}, // $standD12
	{fnum::ad_dcrossbow_standD13, 64, fnum::ad_dcrossbow_standD14, [] (Ent) { qc::ad_ai_stand (); }}, // $standD13
	{fnum::ad_dcrossbow_standD14, 65, fnum::ad_dcrossbow_standD15, [] (Ent) { qc::ad_ai_stand (); }}, // $standD14
	{fnum::ad_dcrossbow_standD15, 66, fnum::ad_dcrossbow_standD16, [] (Ent) { qc::ad_ai_stand (); }}, // $standD15
	{fnum::ad_dcrossbow_standD16, 67, fnum::ad_dcrossbow_standD17, [] (Ent) { qc::ad_ai_stand (); }}, // $standD16
	{fnum::ad_dcrossbow_standD17, 68, fnum::ad_dcrossbow_standD18, [] (Ent) { qc::ad_ai_stand (); }}, // $standD17
	{fnum::ad_dcrossbow_standD18, 69, fnum::ad_dcrossbow_standD19, [] (Ent) { qc::ad_ai_stand (); }}, // $standD18
	{fnum::ad_dcrossbow_standD19, 70, fnum::ad_dcrossbow_standD20, [] (Ent) { qc::ad_ai_stand (); }}, // $standD19
	{fnum::ad_dcrossbow_standD20, 71, fnum::ad_dcrossbow_standD21, [] (Ent) { qc::ad_ai_stand (); }}, // $standD20
	{fnum::ad_dcrossbow_standD21, 72, fnum::ad_dcrossbow_standD22, [] (Ent) { qc::ad_ai_stand (); }}, // $standD21
	{fnum::ad_dcrossbow_standD22, 73, fnum::ad_dcrossbow_standD23, [] (Ent) { qc::ad_ai_stand (); }}, // $standD22
	{fnum::ad_dcrossbow_standD23, 74, fnum::ad_dcrossbow_standD24, [] (Ent) { qc::ad_ai_stand (); }}, // $standD23
	{fnum::ad_dcrossbow_standD24, 75, fnum::ad_dcrossbow_standD25, [] (Ent) { qc::ad_ai_stand (); }}, // $standD24
	{fnum::ad_dcrossbow_standD25, 76, fnum::ad_dcrossbow_standD26, [] (Ent) { qc::ad_ai_stand (); }}, // $standD25
	{fnum::ad_dcrossbow_standD26, 77, fnum::ad_dcrossbow_standD27, [] (Ent) { qc::ad_ai_stand (); }}, // $standD26
	{fnum::ad_dcrossbow_standD27, 78, fnum::ad_dcrossbow_standD28, [] (Ent) { qc::ad_ai_stand (); }}, // $standD27
	{fnum::ad_dcrossbow_standD28, 79, fnum::ad_dcrossbow_standD29, [] (Ent) { qc::ad_ai_stand (); }}, // $standD28
	{fnum::ad_dcrossbow_standD29, 80, fnum::ad_dcrossbow_standD30, [] (Ent) { qc::ad_ai_stand (); }}, // $standD29
	{fnum::ad_dcrossbow_standD30, 81, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standD30

	// ad/ad_mon_dcrossbow.qc:203
	{fnum::ad_dcrossbow_standE1, 82, fnum::ad_dcrossbow_standE2, [] (Ent) { qc::ad_ai_stand (); }}, // $standE1
	{fnum::ad_dcrossbow_standE2, 83, fnum::ad_dcrossbow_standE3, [] (Ent) { qc::ad_ai_stand (); }}, // $standE2
	{fnum::ad_dcrossbow_standE3, 84, fnum::ad_dcrossbow_standE4, [] (Ent) { qc::ad_ai_stand (); }}, // $standE3
	{fnum::ad_dcrossbow_standE4, 85, fnum::ad_dcrossbow_standE5, [] (Ent) { qc::ad_ai_stand (); }}, // $standE4
	{fnum::ad_dcrossbow_standE5, 86, fnum::ad_dcrossbow_standE6, [] (Ent) { qc::ad_ai_stand (); }}, // $standE5
	{fnum::ad_dcrossbow_standE6, 87, fnum::ad_dcrossbow_standE7, [] (Ent) { qc::ad_ai_stand (); }}, // $standE6
	{fnum::ad_dcrossbow_standE7, 88, fnum::ad_dcrossbow_standE8, [] (Ent) { qc::ad_ai_stand (); }}, // $standE7
	{fnum::ad_dcrossbow_standE8, 89, fnum::ad_dcrossbow_standE9, [] (Ent) { qc::ad_ai_stand (); }}, // $standE8
	{fnum::ad_dcrossbow_standE9, 90, fnum::ad_dcrossbow_standE10, [] (Ent) { qc::ad_ai_stand (); }}, // $standE9
	{fnum::ad_dcrossbow_standE10, 91, fnum::ad_dcrossbow_standE11, [] (Ent) { qc::ad_ai_stand (); }}, // $standE10
	{fnum::ad_dcrossbow_standE11, 92, fnum::ad_dcrossbow_standE12, [] (Ent) { qc::ad_ai_stand (); }}, // $standE11
	{fnum::ad_dcrossbow_standE12, 93, fnum::ad_dcrossbow_standE13, [] (Ent) { qc::ad_ai_stand (); }}, // $standE12
	{fnum::ad_dcrossbow_standE13, 94, fnum::ad_dcrossbow_standE14, [] (Ent) { qc::ad_ai_stand (); }}, // $standE13
	{fnum::ad_dcrossbow_standE14, 95, fnum::ad_dcrossbow_standE15, [] (Ent) { qc::ad_ai_stand (); }}, // $standE14
	{fnum::ad_dcrossbow_standE15, 96, fnum::ad_dcrossbow_standE16, [] (Ent) { qc::ad_ai_stand (); }}, // $standE15
	{fnum::ad_dcrossbow_standE16, 97, fnum::ad_dcrossbow_standE17, [] (Ent) { qc::ad_ai_stand (); }}, // $standE16
	{fnum::ad_dcrossbow_standE17, 98, fnum::ad_dcrossbow_standE18, [] (Ent) { qc::ad_ai_stand (); }}, // $standE17
	{fnum::ad_dcrossbow_standE18, 99, fnum::ad_dcrossbow_standE19, [] (Ent) { qc::ad_ai_stand (); }}, // $standE18
	{fnum::ad_dcrossbow_standE19, 100, fnum::ad_dcrossbow_standE20, [] (Ent) { qc::ad_ai_stand (); }}, // $standE19
	{fnum::ad_dcrossbow_standE20, 101, fnum::ad_dcrossbow_standE21, [] (Ent) { qc::ad_ai_stand (); }}, // $standE20
	{fnum::ad_dcrossbow_standE21, 102, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standE21

	// ad/ad_mon_dcrossbow.qc:226
	{fnum::ad_dcrossbow_standF1, 103, fnum::ad_dcrossbow_standF2, [] (Ent) { qc::ad_ai_stand (); }}, // $standF1
	{fnum::ad_dcrossbow_standF2, 104, fnum::ad_dcrossbow_standF3, [] (Ent) { qc::ad_ai_stand (); }}, // $standF2
	{fnum::ad_dcrossbow_standF3, 105, fnum::ad_dcrossbow_standF4, [] (Ent) { qc::ad_ai_stand (); }}, // $standF3
	{fnum::ad_dcrossbow_standF4, 106, fnum::ad_dcrossbow_standF5, [] (Ent) { qc::ad_ai_stand (); }}, // $standF4
	{fnum::ad_dcrossbow_standF5, 107, fnum::ad_dcrossbow_standF6, [] (Ent) { qc::ad_ai_stand (); }}, // $standF5
	{fnum::ad_dcrossbow_standF6, 108, fnum::ad_dcrossbow_standF7, [] (Ent) { qc::ad_ai_stand (); }}, // $standF6
	{fnum::ad_dcrossbow_standF7, 109, fnum::ad_dcrossbow_standF8, [] (Ent) { qc::ad_ai_stand (); }}, // $standF7
	{fnum::ad_dcrossbow_standF8, 110, fnum::ad_dcrossbow_standF9, [] (Ent) { qc::ad_ai_stand (); }}, // $standF8
	{fnum::ad_dcrossbow_standF9, 111, fnum::ad_dcrossbow_standF10, [] (Ent) { qc::ad_ai_stand (); }}, // $standF9
	{fnum::ad_dcrossbow_standF10, 112, fnum::ad_dcrossbow_standF11, [] (Ent) { qc::ad_ai_stand (); }}, // $standF10
	{fnum::ad_dcrossbow_standF11, 113, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standF11

	// ad/ad_mon_dcrossbow.qc:239
	{fnum::ad_dcrossbow_stand1, 0, fnum::ad_dcrossbow_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dcrossbow_stand2, 1, fnum::ad_dcrossbow_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dcrossbow_stand3, 2, fnum::ad_dcrossbow_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dcrossbow_stand4, 3, fnum::ad_dcrossbow_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dcrossbow_stand5, 4, fnum::ad_dcrossbow_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dcrossbow_stand6, 5, fnum::ad_dcrossbow_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dcrossbow_stand7, 6, fnum::ad_dcrossbow_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dcrossbow_stand8, 7, fnum::ad_dcrossbow_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dcrossbow_stand9, 8, fnum::ad_dcrossbow_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_dcrossbow_stand10, 9, fnum::ad_dcrossbow_stand1, ad_dcrossbow_stand10_act}, // $stand10

	// ad/ad_mon_dcrossbow.qc:267
	{fnum::ad_dcrossbow_walk1, 114, fnum::ad_dcrossbow_walk2, ad_dcrossbow_walk1_act}, // $walk1
	{fnum::ad_dcrossbow_walk2, 115, fnum::ad_dcrossbow_walk3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dcrossbow_walk3, 116, fnum::ad_dcrossbow_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dcrossbow_walk4, 117, fnum::ad_dcrossbow_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dcrossbow_walk5, 118, fnum::ad_dcrossbow_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dcrossbow_walk6, 119, fnum::ad_dcrossbow_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dcrossbow_walk7, 120, fnum::ad_dcrossbow_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dcrossbow_walk8, 121, fnum::ad_dcrossbow_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); qc::ad_monster_footstep (game::self (), 0.0f); }}, // $walk8
	{fnum::ad_dcrossbow_walk9, 122, fnum::ad_dcrossbow_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dcrossbow_walk10, 123, fnum::ad_dcrossbow_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dcrossbow_walk11, 124, fnum::ad_dcrossbow_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dcrossbow_walk12, 125, fnum::ad_dcrossbow_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dcrossbow_walk13, 126, fnum::ad_dcrossbow_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dcrossbow_walk14, 127, fnum::ad_dcrossbow_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14

	// ad/ad_mon_dcrossbow.qc:286
	{fnum::ad_dcrossbow_run1, 128, fnum::ad_dcrossbow_run2, ad_dcrossbow_run1_act}, // $run1
	{fnum::ad_dcrossbow_run2, 129, fnum::ad_dcrossbow_run3, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run2
	{fnum::ad_dcrossbow_run3, 130, fnum::ad_dcrossbow_run4, [] (Ent) { qc::ad_ai_run (7.0f); }}, // $run3
	{fnum::ad_dcrossbow_run4, 131, fnum::ad_dcrossbow_run5, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run4
	{fnum::ad_dcrossbow_run5, 132, fnum::ad_dcrossbow_run6, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run5
	{fnum::ad_dcrossbow_run6, 133, fnum::ad_dcrossbow_run1, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $run6

	// ad/ad_mon_dcrossbow.qc:297
	{fnum::ad_dcrossbow_stop1, 193, fnum::ad_dcrossbow_stop2, [] (Ent self) { self.set (&qfields::ad_weaponstate, qk::ad_CROSS_UP); }}, // $tstop1
	{fnum::ad_dcrossbow_stop2, 194, fnum::ad_dcrossbow_stop3}, // $tstop2
	{fnum::ad_dcrossbow_stop3, 195, fnum::ad_dcrossbow_stop4}, // $tstop3
	{fnum::ad_dcrossbow_stop4, 196, fnum::ad_dcrossbow_stop5}, // $tstop4
	{fnum::ad_dcrossbow_stop5, 197, fnum::ad_dcrossbow_stop6}, // $tstop5
	{fnum::ad_dcrossbow_stop6, 198, fnum::ad_dcrossbow_stop7}, // $tstop6
	{fnum::ad_dcrossbow_stop7, 199, fnum::ad_dcrossbow_run1, [] (Ent self) { self.set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN); }}, // $tstop7

	// ad/ad_mon_dcrossbow.qc:341
	{fnum::ad_dcrossbow_fire1, 174, fnum::ad_dcrossbow_fire2, [] (Ent self) { qc::ad_dcrossbow_shot (self); }}, // $tfire1
	{fnum::ad_dcrossbow_fire2, 175, fnum::ad_dcrossbow_fire3, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire2
	{fnum::ad_dcrossbow_fire3, 176, fnum::ad_dcrossbow_fire5, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire3
	{fnum::ad_dcrossbow_fire5, 177, fnum::ad_dcrossbow_fire7}, // $tfire5
	{fnum::ad_dcrossbow_fire7, 178, fnum::ad_dcrossbow_fire9}, // $tfire7
	{fnum::ad_dcrossbow_fire9, 179, fnum::ad_dcrossbow_fire11}, // $tfire9
	{fnum::ad_dcrossbow_fire11, 180, fnum::ad_dcrossbow_fire12}, // $tfire11
	{fnum::ad_dcrossbow_fire12, 181, fnum::ad_dcrossbow_fire13}, // $tfire12
	{fnum::ad_dcrossbow_fire13, 182, fnum::ad_dcrossbow_fire14}, // $tfire13
	{fnum::ad_dcrossbow_fire14, 183, fnum::ad_dcrossbow_fire15}, // $tfire14
	{fnum::ad_dcrossbow_fire15, 184, fnum::ad_dcrossbow_fire16, ad_dcrossbow_fire15_act}, // $tfire15
	{fnum::ad_dcrossbow_fire16, 185, fnum::ad_dcrossbow_fire18}, // $tfire16
	{fnum::ad_dcrossbow_fire18, 186, fnum::ad_dcrossbow_fire20}, // $tfire18
	{fnum::ad_dcrossbow_fire20, 187, fnum::ad_dcrossbow_fire22}, // $tfire20
	{fnum::ad_dcrossbow_fire22, 188, fnum::ad_dcrossbow_fire24}, // $tfire22
	{fnum::ad_dcrossbow_fire24, 189, fnum::ad_dcrossbow_fire26}, // $tfire24
	{fnum::ad_dcrossbow_fire26, 190, fnum::ad_dcrossbow_fire28, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire26
	{fnum::ad_dcrossbow_fire28, 191, fnum::ad_dcrossbow_fire30, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire28
	// Don't exit straight away
	{fnum::ad_dcrossbow_fire30, 192, fnum::ad_dcrossbow_hold1, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); self.set (&qfields::ad_weaponswitch, G->time + qk::ad_CROSS_TIMEOUT); }}, // $tfire30

	// ad/ad_mon_dcrossbow.qc:406
	{fnum::ad_dcrossbow_slide1, 201, fnum::ad_dcrossbow_slide2, ad_dcrossbow_slide1_act}, // $tslide1
	{fnum::ad_dcrossbow_slide2, 202, fnum::ad_dcrossbow_slide3, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide2
	{fnum::ad_dcrossbow_slide3, 203, fnum::ad_dcrossbow_slide4, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide3
	{fnum::ad_dcrossbow_slide4, 204, fnum::ad_dcrossbow_slide5, ad_dcrossbow_slide4_act}, // $tslide4
	{fnum::ad_dcrossbow_slide5, 205, fnum::ad_dcrossbow_slide6, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide5
	{fnum::ad_dcrossbow_slide6, 206, fnum::ad_dcrossbow_slide7, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide6
	{fnum::ad_dcrossbow_slide7, 207, fnum::ad_dcrossbow_slide8, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide7
	{fnum::ad_dcrossbow_slide8, 208, fnum::ad_dcrossbow_slide1, ad_dcrossbow_slide8_act}, // $tslide8

	// ad/ad_mon_dcrossbow.qc:425
	{fnum::ad_dcrossbow_slideup1, 161, fnum::ad_dcrossbow_slideup2, ad_dcrossbow_slideup1_act}, // $tready1
	{fnum::ad_dcrossbow_slideup2, 162, fnum::ad_dcrossbow_slideup3}, // $tready2
	{fnum::ad_dcrossbow_slideup3, 163, fnum::ad_dcrossbow_slideup4, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready3
	{fnum::ad_dcrossbow_slideup4, 164, fnum::ad_dcrossbow_slideup5}, // $tready4
	{fnum::ad_dcrossbow_slideup5, 165, fnum::ad_dcrossbow_slideup6, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready5
	{fnum::ad_dcrossbow_slideup6, 166, fnum::ad_dcrossbow_slideup7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $tready6
	{fnum::ad_dcrossbow_slideup7, 167, fnum::ad_dcrossbow_slide1, ad_dcrossbow_slideup7_act}, // $tready7

	// ad/ad_mon_dcrossbow.qc:449
	{fnum::ad_dcrossbow_hold1, 168, fnum::ad_dcrossbow_hold2, ad_dcrossbow_hold1_act}, // $thold1
	{fnum::ad_dcrossbow_hold2, 169, fnum::ad_dcrossbow_hold3, [] (Ent) { qc::ad_dcrossbow_checkattack (); }}, // $thold2
	{fnum::ad_dcrossbow_hold3, 170, fnum::ad_dcrossbow_hold4, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dcrossbow_checkattack (); }}, // $thold3
	{fnum::ad_dcrossbow_hold4, 171, fnum::ad_dcrossbow_hold5, [] (Ent) { qc::ad_dcrossbow_checkattack (); }}, // $thold4
	{fnum::ad_dcrossbow_hold5, 172, fnum::ad_dcrossbow_hold6, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dcrossbow_checkattack (); }}, // $thold5
	{fnum::ad_dcrossbow_hold6, 173, fnum::ad_dcrossbow_hold1, ad_dcrossbow_hold6_act}, // $thold6

	// ad/ad_mon_dcrossbow.qc:468
	{fnum::ad_dcrossbow_ready1, 161, fnum::ad_dcrossbow_ready2, ad_dcrossbow_ready1_act}, // $tready1
	{fnum::ad_dcrossbow_ready2, 162, fnum::ad_dcrossbow_ready3}, // $tready2
	{fnum::ad_dcrossbow_ready3, 163, fnum::ad_dcrossbow_ready4, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready3
	{fnum::ad_dcrossbow_ready4, 164, fnum::ad_dcrossbow_ready5}, // $tready4
	{fnum::ad_dcrossbow_ready5, 165, fnum::ad_dcrossbow_ready6, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready5
	{fnum::ad_dcrossbow_ready6, 166, fnum::ad_dcrossbow_ready7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $tready6
	{fnum::ad_dcrossbow_ready7, 167, fnum::ad_dcrossbow_hold1, ad_dcrossbow_ready7_act}, // $tready7

	// ad/ad_mon_dcrossbow.qc:487
	{fnum::ad_dcrossbow_slice1, 135, fnum::ad_dcrossbow_slice2, [] (Ent self) { self.set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN); qc::ad_ai_face (self); }}, // $slice2
	{fnum::ad_dcrossbow_slice2, 136, fnum::ad_dcrossbow_slice3, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dcrossbow_crossbow_sound (self); }}, // $slice3
	{fnum::ad_dcrossbow_slice3, 137, fnum::ad_dcrossbow_slice4, [] (Ent self) { qc::ad_ai_face (self); }}, // $slice4
	{fnum::ad_dcrossbow_slice4, 138, fnum::ad_dcrossbow_slice5, [] (Ent) { qc::ad_ai_melee (); }}, // $slice5
	{fnum::ad_dcrossbow_slice5, 139, fnum::ad_dcrossbow_slice6, [] (Ent self) { self.set (&qfields::ad_meleecontact, 1.0f); qc::ad_ai_meleesmash (15.0f); }}, // $slice6
	{fnum::ad_dcrossbow_slice6, 140, fnum::ad_dcrossbow_slice7, [] (Ent) { qc::ad_ai_melee (); game::self ().set (&qfields::ad_meleecontact, 0.0f); }}, // $slice7
	{fnum::ad_dcrossbow_slice7, 141, fnum::ad_dcrossbow_slice8}, // $slice8
	{fnum::ad_dcrossbow_slice8, 142, fnum::ad_dcrossbow_slice9}, // $slice9
	{fnum::ad_dcrossbow_slice9, 143, fnum::ad_dcrossbow_slice10}, // $slice10
	{fnum::ad_dcrossbow_slice10, 144, fnum::ad_dcrossbow_slice11, [] (Ent self) { qc::ad_ai_face (self); }}, // $slice11
	{fnum::ad_dcrossbow_slice11, 145, fnum::ad_dcrossbow_slice1, [] (Ent) { qc::ad_dcrossbow_checkmelee (); }}, // $slice12

	// ad/ad_mon_dcrossbow.qc:501
	{fnum::ad_dcrossbow_smash1, 147, fnum::ad_dcrossbow_smash2, [] (Ent self) { self.set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN); qc::ad_ai_charge (self, 1.0f); }}, // $smash2
	{fnum::ad_dcrossbow_smash2, 148, fnum::ad_dcrossbow_smash3, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $smash3
	{fnum::ad_dcrossbow_smash3, 149, fnum::ad_dcrossbow_smash4, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_charge (self, 4.0f); }}, // $smash4
	{fnum::ad_dcrossbow_smash4, 150, fnum::ad_dcrossbow_smash5, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash5
	{fnum::ad_dcrossbow_smash5, 151, fnum::ad_dcrossbow_smash6, [] (Ent self) { qc::ad_dcrossbow_crossbow_sound (self); qc::ad_ai_charge (self, 3.0f); }}, // $smash6
	{fnum::ad_dcrossbow_smash6, 152, fnum::ad_dcrossbow_smash7, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); }}, // $smash7
	{fnum::ad_dcrossbow_smash7, 153, fnum::ad_dcrossbow_smash8, ad_dcrossbow_smash7_act}, // $smash8
	{fnum::ad_dcrossbow_smash8, 154, fnum::ad_dcrossbow_smash9, ad_dcrossbow_smash8_act}, // $smash9
	{fnum::ad_dcrossbow_smash9, 155, fnum::ad_dcrossbow_smash10, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash10
	{fnum::ad_dcrossbow_smash10, 157, fnum::ad_dcrossbow_smash11, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash12
	{fnum::ad_dcrossbow_smash11, 158, fnum::ad_dcrossbow_smash1, [] (Ent) { qc::ad_dcrossbow_checkmelee (); }}, // $smash13

	// ad/ad_mon_dcrossbow.qc:542
	{fnum::ad_dcrossbow_painA1, 209, fnum::ad_dcrossbow_painA2, [] (Ent self) { self.set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN); }}, // $painA1
	{fnum::ad_dcrossbow_painA2, 210, fnum::ad_dcrossbow_painA3}, // $painA2
	{fnum::ad_dcrossbow_painA3, 211, fnum::ad_dcrossbow_painA4}, // $painA3
	{fnum::ad_dcrossbow_painA4, 212, fnum::ad_dcrossbow_painA5}, // $painA4
	{fnum::ad_dcrossbow_painA5, 213, fnum::ad_dcrossbow_run1}, // $painA5

	// ad/ad_mon_dcrossbow.qc:548
	{fnum::ad_dcrossbow_painD1, 214, fnum::ad_dcrossbow_painD2, [] (Ent self) { self.set (&qfields::ad_weaponstate, qk::ad_CROSS_DOWN); }}, // $painD1
	{fnum::ad_dcrossbow_painD2, 215, fnum::ad_dcrossbow_painD3}, // $painD2
	{fnum::ad_dcrossbow_painD3, 216, fnum::ad_dcrossbow_painD4}, // $painD3
	{fnum::ad_dcrossbow_painD4, 217, fnum::ad_dcrossbow_painD5, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $painD4
	{fnum::ad_dcrossbow_painD5, 218, fnum::ad_dcrossbow_painD6}, // $painD5
	{fnum::ad_dcrossbow_painD6, 219, fnum::ad_dcrossbow_painD7}, // $painD6
	{fnum::ad_dcrossbow_painD7, 220, fnum::ad_dcrossbow_painD8}, // $painD7
	{fnum::ad_dcrossbow_painD8, 221, fnum::ad_dcrossbow_painD9, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $painD8
	{fnum::ad_dcrossbow_painD9, 222, fnum::ad_dcrossbow_painD10}, // $painD9
	{fnum::ad_dcrossbow_painD10, 223, fnum::ad_dcrossbow_painD11}, // $painD10
	{fnum::ad_dcrossbow_painD11, 224, fnum::ad_dcrossbow_run1}, // $painD11

	// ad/ad_mon_dcrossbow.qc:586
	{fnum::ad_dcrossbow_die1, 225, fnum::ad_dcrossbow_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_dcrossbow_die2, 226, fnum::ad_dcrossbow_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_dcrossbow_die3, 227, fnum::ad_dcrossbow_die4, ad_dcrossbow_die3_act}, // $death3
	{fnum::ad_dcrossbow_die4, 228, fnum::ad_dcrossbow_die5}, // $death4
	{fnum::ad_dcrossbow_die5, 229, fnum::ad_dcrossbow_die6}, // $death5
	{fnum::ad_dcrossbow_die6, 230, fnum::ad_dcrossbow_die7}, // $death6
	{fnum::ad_dcrossbow_die7, 231, fnum::ad_dcrossbow_die8}, // $death7
	{fnum::ad_dcrossbow_die8, 232, fnum::ad_dcrossbow_die9, ad_dcrossbow_die8_act}, // $death8
	{fnum::ad_dcrossbow_die9, 233, fnum::ad_dcrossbow_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_dcrossbow_die10, 234, fnum::ad_dcrossbow_die11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death10
	{fnum::ad_dcrossbow_die11, 235, fnum::ad_dcrossbow_die11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death11

	// ad/ad_mon_dcrossbow.qc:600
	{fnum::ad_dcrossbow_dieb1, 236, fnum::ad_dcrossbow_dieb2}, // $deathb1
	{fnum::ad_dcrossbow_dieb2, 237, fnum::ad_dcrossbow_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dcrossbow_dieb3, 238, fnum::ad_dcrossbow_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dcrossbow_dieb4, 239, fnum::ad_dcrossbow_dieb5}, // $deathb4
	{fnum::ad_dcrossbow_dieb5, 240, fnum::ad_dcrossbow_dieb6}, // $deathb5
	{fnum::ad_dcrossbow_dieb6, 241, fnum::ad_dcrossbow_dieb7}, // $deathb6
	{fnum::ad_dcrossbow_dieb7, 242, fnum::ad_dcrossbow_dieb8, [] (Ent self) { QCPP_VM (); qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_WOOD), 1.0f, qk::ATTN_NORM); }}, // $deathb7
	{fnum::ad_dcrossbow_dieb8, 243, fnum::ad_dcrossbow_dieb9}, // $deathb8
	{fnum::ad_dcrossbow_dieb9, 244, fnum::ad_dcrossbow_dieb10}, // $deathb9
	{fnum::ad_dcrossbow_dieb10, 245, fnum::ad_dcrossbow_dieb11}, // $deathb10
	{fnum::ad_dcrossbow_dieb11, 246, fnum::ad_dcrossbow_dieb12}, // $deathb11
	{fnum::ad_dcrossbow_dieb12, 247, fnum::ad_dcrossbow_dieb13}, // $deathb12
	{fnum::ad_dcrossbow_dieb13, 248, fnum::ad_dcrossbow_dieb14}, // $deathb13
	{fnum::ad_dcrossbow_dieb14, 249, fnum::ad_dcrossbow_dieb15}, // $deathb14
	{fnum::ad_dcrossbow_dieb15, 250, fnum::ad_dcrossbow_dieb16}, // $deathb15
	{fnum::ad_dcrossbow_dieb16, 251, fnum::ad_dcrossbow_dieb17}, // $deathb16
	{fnum::ad_dcrossbow_dieb17, 252, fnum::ad_dcrossbow_dieb18}, // $deathb17
	{fnum::ad_dcrossbow_dieb18, 253, fnum::ad_dcrossbow_dieb19}, // $deathb18
	{fnum::ad_dcrossbow_dieb19, 254, fnum::ad_dcrossbow_dieb20, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb19
	{fnum::ad_dcrossbow_dieb20, 255, fnum::ad_dcrossbow_dieb20, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb20
};
// clang-format on
extern const game::FrameTable ad_mon_dcrossbow_frames {frames_ad_mon_dcrossbow, (int)Q_COUNTOF (frames_ad_mon_dcrossbow)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
