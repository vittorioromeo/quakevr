// ad_mon_bosseidolon.cpp -- the game code of QuakeC's ad/ad_mon_bosseidolon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bosseidolon.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int frame = 30;
constexpr int angles = 19;
constexpr int pos2_z = 535;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_eidolon_angcheck = 18875;
constexpr int ad_eidolon_FindTarget = 18876;
constexpr int ad_eidolon_WaveSetupHP = 18877;
constexpr int ad_eidolon_WaveCheck = 18878;
constexpr int ad_EidolonCheckAttack = 18879;
constexpr int ad_eidolon_idle = 18880;
constexpr int ad_eidolon_stand1 = 18881;
constexpr int ad_eidolon_move = 18882;
constexpr int ad_eidolon_walk1 = 18883;
constexpr int ad_eidolon_run1 = 18884;
constexpr int ad_eidolon_create_attachment = 18885;
constexpr int ad_eidolon_setup_attachment = 18886;
constexpr int ad_eidolon_finish_attachment = 18887;
constexpr int ad_eidolon_remove_attachment = 18888;
constexpr int ad_Fire_attackA = 18889;
constexpr int ad_Setup_attackA = 18890;
constexpr int ad_eidolon_attackA2 = 18891;
constexpr int ad_eidolon_attackA1 = 18892;
constexpr int ad_Fire_attackC = 18894;
constexpr int ad_eidolon_attackC2 = 18895;
constexpr int ad_eidolon_attackC1 = 18896;
constexpr int ad_Setup_attackE = 18898;
constexpr int ad_eidolon_attackE_firing = 18899;
constexpr int ad_eidolon_attackE2 = 18900;
constexpr int ad_eidolon_attackE_turning = 18901;
constexpr int ad_eidolon_attackE1 = 18902;
constexpr int ad_eidolon_painA2 = 18903;
constexpr int ad_eidolon_painB2 = 18904;
constexpr int ad_eidolon_painA1 = 18905;
constexpr int ad_eidolon_painB1 = 18906;
constexpr int ad_eidolon_pain = 18907;
constexpr int ad_eidolon_explode = 18908;
constexpr int ad_eidolon_die2 = 18909;
constexpr int ad_eidolon_die1 = 18910;
constexpr int ad_eidolon_die = 18911;
constexpr int ad_eidolon_free2 = 18912;
constexpr int ad_eidolon_free1 = 18913;
constexpr int ad_eidolon_wakeup = 18914;
constexpr int ad_eidolon_start = 18915;
constexpr int ad_monster_eidolon = 18916;
constexpr int ad_monster_eidolon_wavetrig = 18917;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_SUB_Null_pain = 9732;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68037}; // "....... "
constexpr game::StrImm eidolon_attacka_wav {70145}; // "eidolon/attacka.wav"
constexpr game::StrImm eidolon_attackc_wav {70173}; // "eidolon/attackc.wav"
constexpr game::StrImm eidolon_attacke_wav {70177}; // "eidolon/attacke.wav"
constexpr game::StrImm eidolon_death_wav {70203}; // "eidolon/death.wav"
constexpr game::StrImm eidolon_elec_arch1_wav {70200}; // "eidolon/elec_arch1.wav"
constexpr game::StrImm eidolon_elec_arch2_wav {70201}; // "eidolon/elec_arch2.wav"
constexpr game::StrImm eidolon_explode_death_wav {70199}; // "eidolon/explode_death.wav"
constexpr game::StrImm eidolon_footstep1_wav {70213}; // "eidolon/footstep1.wav"
constexpr game::StrImm eidolon_footstep2_wav {70214}; // "eidolon/footstep2.wav"
constexpr game::StrImm eidolon_footstep3_wav {70215}; // "eidolon/footstep3.wav"
constexpr game::StrImm eidolon_footstep4_wav {70216}; // "eidolon/footstep4.wav"
constexpr game::StrImm eidolon_idle1_wav {70205}; // "eidolon/idle1.wav"
constexpr game::StrImm eidolon_idle2_wav {70206}; // "eidolon/idle2.wav"
constexpr game::StrImm eidolon_implode_death_wav {70202}; // "eidolon/implode_death.wav"
constexpr game::StrImm eidolon_pain_wav {70207}; // "eidolon/pain.wav"
constexpr game::StrImm eidolon_rock_hit1_wav {67652}; // "eidolon/rock_hit1.wav"
constexpr game::StrImm eidolon_rock_hit2_wav {67653}; // "eidolon/rock_hit2.wav"
constexpr game::StrImm eidolon_sight_wav {70208}; // "eidolon/sight.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm missing_trigger_name_nl {70217}; // "........... Missing trigger name!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm progs_mon_bosseidolon_mdl {70204}; // "progs/mon_bosseidolon.mdl"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm trig {67612}; // ") Trig ("
constexpr game::StrImm was_pulverized_by_the_sculptor_nl {70212}; // " was pulverized by the Sculptor\n"
constexpr game::StrImm wave {69817}; // "...... Wave ("
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bosseidolon.qc:61
float ad_eidolon_angcheck (Ent self, glm::vec3 ad_targorg, float ad_angdiff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_angcheck);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (ad_targorg - self->origin));
	if ((self->ideal_yaw - ad_angdiff) > self->angles.y)
	{
		return 1.0f;
	}
	if ((self->ideal_yaw + ad_angdiff) < self->angles.y)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_mon_bosseidolon.qc:73
float ad_eidolon_FindTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_FindTarget);
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	int ad_client = bi::checkclient ().ofs ();
	if (!ad_client)
	{
		return 0.0f;
	}
	if (!QI ((float)((int)E (ad_client)->flags & (int)qk::FL_CLIENT)))
	{
		return 0.0f;
	}
	if ((float)((int)E (ad_client)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return 0.0f;
	}
	if ((float)((int)E (ad_client)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
	{
		return 0.0f;
	}
	G->ad_enemy_vis = qc::ad_visible (self, Ent (ad_client));
	if (!QI (G->ad_enemy_vis))
	{
		return 0.0f;
	}
	if (!QI (qc::ad_infront (self, Ent (ad_client))))
	{
		return 0.0f;
	}
	self.set (&qfields::enemy, Ent (ad_client));
	// Save origin
	self.set (&qfields::oldorigin, self->origin);
	// Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	if (self->style == qk::ad_EIDOLON_PHASE1)
	{
		return 0.0f;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// Start running
	self.set (&qfields::think, self->ad_th_run);
	// wait a while before first attack
	qc::ad_SUB_AttackFinished (self, 1.0f);
	return 1.0f;
}

// ad/ad_mon_bosseidolon.qc:118
void ad_eidolon_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_WaveSetupHP);
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		self.set (&qfields::health, self->ad_bosswaveqty);
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
	}
	else
	{
		self.set (&qfields::health, ((self->ad_bosswavetotal - self->ad_bosswave) + 1.0f) * self->ad_bosswaveqty);
		self.set (&qfields::ad_bosswavetrig, self->health - self->ad_bosswaveqty);
	}
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
}

// ad/ad_mon_bosseidolon.qc:144
float ad_eidolon_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_WaveCheck);
	if (E (G->self)->health > 1.0f && E (G->self)->health < E (G->self)->ad_bosswavetrig)
	{
		game::self ().set (&qfields::noise, qstr::empty);
		switch (qcpp_case (E (G->self)->ad_bosswave))
		{
			case 1:
				game::self ().set (&qfields::noise, E (G->self)->noise1);
				break;
			case 2:
				game::self ().set (&qfields::noise, E (G->self)->noise2);
				break;
			case 3:
				game::self ().set (&qfields::noise, E (G->self)->noise3);
				break;
			case 4:
				game::self ().set (&qfields::noise, E (G->self)->noise4);
				break;
		}
		if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
		{
			game::self ().set (&qfields::ad_attachment2, bi::find (G->world, fld::targetname, E (G->self)->noise));
			if (E (E (G->self)->ad_attachment2)->ad_classtype == qk::ad_CT_MONEIDOLONWAVE)
			{
				if (QI (QCPP_SNE (E (E (G->self)->ad_attachment2)->target, qstr::empty)))
				{
					qc::ad_trigger_strs (Str (QI (E (E (G->self)->ad_attachment2)->target.bits ())), G->self);
				}
				QCALLD (E (G->self)->ad_th_summon);
			}
		}
		game::self ().set (&qfields::ad_bosswave, E (G->self)->ad_bosswave + 1.0f);
		// Reset trigger/hp
		qc::ad_eidolon_WaveSetupHP (game::self ());
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_mon_bosseidolon.qc:179
void ad_EidolonCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EidolonCheckAttack);
	if (qc::ad_eidolon_WaveCheck () == 1.0f)
	{
		return;
	}
	float ad_currentdist = qbi::vlen (E (G->self)->origin - E (E (G->self)->ad_movelast)->origin);
	if (ad_currentdist > E (G->self)->ad_tetherrange)
	{
		if (G->ad_enemy_vis != 0.0f)
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
			return;
		}
		game::self ().set (&qfields::ad_enemytarget, E (G->self)->enemy);
		game::self ().set (&qfields::enemy, G->world);
		float t0 = E (G->self)->ad_movelast.bits ();
		game::self ().set (&qfields::ad_movetarget, Ent (QI (t0)));
		game::self ().set (&qfields::goalentity, Ent (QI (t0)));
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		game::self ().set (&qfields::think, E (G->self)->ad_th_walk);
		return;
	}
	if (E (G->self)->ad_enemydist < qk::ad_MONAI_CLOSEEIDO)
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (G->time > E (G->self)->ad_attack_finished)
	{
		if ((E (G->self)->ad_enemydist < qk::ad_MONAI_MEDIUMEIDO) && (qbi::random () < 0.75f))
		{
			game::self ().set (&qfields::ad_attack_speed, (4.0f - G->ad_skill) * 0.75f);
			game::self ().set (&qfields::ad_attack_finished, (G->time + E (G->self)->ad_attack_speed) + qbi::random ());
			game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
			return;
		}
		game::self ().set (&qfields::ad_attack_speed, 4.0f - G->ad_skill);
		game::self ().set (&qfields::ad_attack_finished, (G->time + E (G->self)->ad_attack_speed) + qbi::random ());
		game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
		return;
	}
}

// ad/ad_mon_bosseidolon.qc:241
void ad_eidolon_idle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_idle);
	if (self->health < 1.0f)
	{
		return;
	}
	if (self->ad_walkframe == 1.0f)
	{
		qc::ad_monster_idle_sound (self);
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 14.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $stand1 + self.ad_walkframe;
	self.set (&qfields::frame, self->ad_walkframe);
	qc::ad_eidolon_FindTarget (self);
	if (self->style == qk::ad_EIDOLON_PHASE1)
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			if (qc::ad_eidolon_angcheck (self, E (self->enemy)->origin, 60.0f) != 0.0f)
			{
				self.set (&qfields::think, self->ad_th_walk);
			}
		}
	}
}

// ad/ad_mon_bosseidolon.qc:279
void ad_eidolon_move (float ad_fstate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_move);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 23.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	QSETF (G->self, fld::frame, 605374, 15.0f + E (G->self)->ad_walkframe);
	// if (self.frame == $walk1) ad_monster_idle_sound();
	if (E (G->self)->frame == 15.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.frame == $walk2 || self.frame == $walk14)
	if ((E (G->self)->frame == 16.0f) || (E (G->self)->frame == 28.0f))
	{
		qc::ad_monster_footstep (game::self (), 0.0f);
	}
	if (E (G->self)->style == qk::ad_EIDOLON_PHASE1)
	{
		if (qc::ad_eidolon_angcheck (game::self (), E (E (G->self)->enemy)->origin, 10.0f) != 0.0f)
		{
			bi::ChangeYaw ();
			return;
		}
		if (!((E (G->self)->ad_walkframe < 4.0f) || (E (G->self)->ad_walkframe > 20.0f)))
		{
			return;
		}
		game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
		return;
	}
	if ((E (G->self)->style == qk::ad_EIDOLON_PHASE2) && (ad_fstate == qk::ad_EIDOLON_WALK))
	{
		if (qc::ad_eidolon_FindTarget (game::self ()) != 0.0f)
		{
			return;
		}
		game::self ().set (&qfields::ad_enemydist, qbi::vlen (E (E (G->self)->ad_movelast)->origin - E (G->self)->origin));
		if (E (G->self)->ad_enemydist < qk::ad_MONAI_SPAWNEIDO)
		{
			if ((float)((int)E (E (G->self)->ad_enemytarget)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				game::self ().set (&qfields::enemy, E (G->self)->ad_enemytarget);
				game::self ().set (&qfields::ad_enemytarget, G->world);
			}
			if (qc::ad_eidolon_angcheck (game::self (), E (E (G->self)->enemy)->origin, 10.0f) != 0.0f)
			{
				bi::ChangeYaw ();
				return;
			}
			game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
			return;
		}
		qc::ad_movetogoal (game::self (), 6.0f);
		return;
	}
	if ((ad_fstate == qk::ad_EIDOLON_RUN) && E (G->self)->enemy.bits ())
	{
		qc::ad_ai_run (6.0f);
	}
}

// ad/ad_mon_bosseidolon.qc:337
void ad_eidolon_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_create_attachment);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_EIDO1));
	}
}

// ad/ad_mon_bosseidolon.qc:349
void ad_eidolon_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_setup_attachment);
	if (self->health < 1.0f)
	{
		return;
	}
	if (!self->ad_attachment)
	{
		qc::ad_eidolon_create_attachment (self);
	}
	self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_EMPTY));
	bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (self->ad_attachment, self->origin);
	self->ad_attachment.set (&qfields::angles, self->angles);
	float t0 = self->ad_attachment.bits ();
	self->ad_attachment.set (&qfields::skin, 0.0f);
	Ent (QI (t0)).set (&qfields::frame, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:369
void ad_eidolon_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_finish_attachment);
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_OFF);
	}
}

// ad/ad_mon_bosseidolon.qc:378
void ad_eidolon_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_remove_attachment);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_mon_bosseidolon.qc:390
void ad_Fire_attackA (Ent self, glm::vec3 ad_rockofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_attackA);
	qc::ad_eidolon_finish_attachment (self);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_rockofs);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	float ad_foffset = 8.0f;
	float ad_offset = 0.0f - ad_foffset;
	float ad_shotcount = 3.0f;
	while (frame.turn () && (ad_shotcount > 0.0f))
	{
		glm::vec3 ad_offang = bi::vectoangles ((E (self->enemy)->origin - glm::vec3 (0.0f, 0.0f, 24.0f)) - ad_org);
		ad_offang.y = ad_offang.y + ad_offset;
		bi::makevectors (ad_offang);
		glm::vec3 ad_sorg = ad_org + (G->v_up * (5.0f + (qbi::random () * 10.0f)));
		glm::vec3 ad_dir = qbi::normalize (G->v_forward);
		// Slight wiggle up/down
		ad_dir.z = (0.0f - ad_dir.z) + ((qbi::random () - 0.5f) * 0.100000001f);
		glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
		self.set (&qfields::ad_attack_speed,
		          (qk::ad_SPEED_EIDOROCK + (G->ad_skill * qk::ad_SPEED_EIDOSKILL)) + (qbi::random () * 10.0f));
		qc::ad_Launch_Missile (self, ad_sorg, ad_dir, ad_avel, qk::ad_CT_PROJ_EIDO1, self->ad_attack_speed);
		ad_offset = ad_offset + ad_foffset;
		ad_shotcount = ad_shotcount - 1.0f;
	}
}

// ad/ad_mon_bosseidolon.qc:431
void ad_Setup_attackA (Ent self, glm::vec3 ad_rockofs, float ad_rockframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_attackA);
	if (!self->ad_attachment)
	{
		qc::ad_eidolon_create_attachment (self);
	}
	if (ad_rockframe == 0.0f)
	{
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		qc::sound (self, qk::CHAN_WEAPON, qstr::eidolon_attacka_wav, 1.0f, qk::ATTN_NORM);
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_rockofs);
	bi::setorigin (self->ad_attachment, ad_org);
	self->ad_attachment.set (&qfields::angles, self->angles);
	QSETF (self->ad_attachment.ofs (), fld::angles, 605649, qbi::random () * 360.0f);
	self->ad_attachment.set (&qfields::frame, ad_rockframe);
	int t0 = self->ad_attachment.ofs ();
	int t1 = QI (qbi::random () * 10.0f);
	qc::ad_particle_explode (self, E (t0)->origin, 10.0f + QF (t1), 0.5f + qbi::random (), qk::ad_PARTICLE_BURST_WHITE, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:463
void ad_eidolon_attackA2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackA2);
	if (self->health < 0.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 19.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.frame = $spell1 + self.ad_walkframe;
	self.set (&qfields::frame, 39.0f + self->ad_walkframe);
	// if (self.frame < $spell14) ad_ai_face();
	if (self->frame < 52.0f)
	{
		qc::ad_ai_face (self);
	}
	// if (self.frame == $spell3) ad_eidolon_setup_attachment();
	if (self->frame == 41.0f)
	{
		qc::ad_eidolon_setup_attachment (self);
		return;
	}
	// else if (self.frame == $spell4) ad_Setup_attackA('60 18 64',0);
	if (self->frame == 42.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (60.0f, 18.0f, 64.0f), 0.0f);
		return;
	}
	// else if (self.frame == $spell5) ad_Setup_attackA('62 18 68',1);
	if (self->frame == 43.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (62.0f, 18.0f, 68.0f), 1.0f);
		return;
	}
	// else if (self.frame == $spell6) ad_Setup_attackA('64 18 72',2);
	if (self->frame == 44.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (64.0f, 18.0f, 72.0f), 2.0f);
		return;
	}
	// else if (self.frame == $spell7) ad_Setup_attackA('68 18 78',3);
	if (self->frame == 45.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (68.0f, 18.0f, 78.0f), 3.0f);
		return;
	}
	// else if (self.frame == $spell8) ad_Setup_attackA('72 18 86',4);
	if (self->frame == 46.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (72.0f, 18.0f, 86.0f), 4.0f);
		return;
	}
	// else if (self.frame == $spell9) ad_Setup_attackA('74 18 96',5);
	if (self->frame == 47.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (74.0f, 18.0f, 96.0f), 5.0f);
		return;
	}
	// else if (self.frame == $spell10) ad_Setup_attackA('70 18 104',6);
	if (self->frame == 48.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (70.0f, 18.0f, 104.0f), 6.0f);
		return;
	}
	// else if (self.frame == $spell11) ad_Setup_attackA('72 18 112',7);
	if (self->frame == 49.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (72.0f, 18.0f, 112.0f), 7.0f);
		return;
	}
	// else if (self.frame == $spell12) ad_Setup_attackA('73 18 112',7);
	if (self->frame == 50.0f)
	{
		qc::ad_Setup_attackA (self, glm::vec3 (73.0f, 18.0f, 112.0f), 7.0f);
		return;
	}
	// else if (self.frame == $spell13) ad_Fire_attackA('73 18 112');
	if (self->frame == 51.0f)
	{
		qc::ad_Fire_attackA (self, glm::vec3 (73.0f, 18.0f, 112.0f));
	}
}

// ad/ad_mon_bosseidolon.qc:492
static void ad_eidolon_attackA1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_eidolon_attackA1 = [ $spell1, ad_eidolon_attackA2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	self.set (&qfields::ad_walkframe, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:510
void ad_Fire_attackC (Ent self, glm::vec3 ad_rockofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_attackC);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (ad_rockofs);
	int t0 = QI (qc::ad_crandom () * 8.0f);
	v0 = v0 + (G->v_right * QF (t0));
	t0 = QI (qc::ad_crandom () * 16.0f);
	glm::vec3 ad_org = v0 + (G->v_up * QF (t0));
	glm::vec3 ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
	qc::ad_particle_explode (self,
	                         ad_org,
	                         5.0f + qbi::rint (qbi::random () * 5.0f),
	                         2.0f,
	                         qk::ad_PARTICLE_BURST_WHITE,
	                         qk::ad_PARTICLE_BURST_UPWARD);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_EIDOSPIKE + (G->ad_skill * qk::ad_SPEED_EIDOSKILLSP));
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_GROCK, self->ad_attack_speed);
}

// ad/ad_mon_bosseidolon.qc:530
void ad_eidolon_attackC2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackC2);
	if (self->health < 0.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	qc::ad_ai_face (self);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 43.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.frame = $breath1 + self.ad_walkframe;
	QSETF (self, fld::frame, 605845, 156.0f + self->ad_walkframe);
	// if (self.frame == $breath4)
	if (self->frame == 159.0f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::eidolon_attackc_wav, 1.0f, qk::ATTN_NORM);
	}
	// if (self.frame > $breath17 && self.frame < $breath35)
	if ((self->frame > 172.0f) && (self->frame < 190.0f))
	{
		qc::ad_Fire_attackC (self, glm::vec3 (56.0f, 0.0f, 44.0f));
	}
}

// ad/ad_mon_bosseidolon.qc:553
static void ad_eidolon_attackC1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_eidolon_attackC1 = [ $breath1, ad_eidolon_attackC2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	self.set (&qfields::ad_walkframe, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:571
void ad_Setup_attackE (glm::vec3 ad_rockofs, float ad_rockframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_attackE);
	const Ent self = game::self ();
	if (!self->ad_attachment)
	{
		qc::ad_eidolon_create_attachment (self);
	}
	if (ad_rockframe == 0.0f)
	{
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		bi::setorigin (self->ad_attachment, self->origin);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment.set (&qfields::skin, 1.0f);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::eidolon_attacke_wav, 1.0f, qk::ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
	}
	if (ad_rockframe == 7.0f)
	{
		qc::ad_eidolon_finish_attachment (self);
		if (!QI (QCPP_SNE (E (self->ad_attachment2)->ad_target2, qstr::empty)))
		{
			return;
		}
		qc::ad_trigger_strs (Str (QI (E (self->ad_attachment2)->ad_target2.bits ())), G->self);
		return;
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_rockofs);
	bi::setorigin (self->ad_attachment, ad_org);
	self->ad_attachment.set (&qfields::angles, self->angles);
	QSETF (self->ad_attachment.ofs (), fld::angles, 605943, qbi::random () * 360.0f);
	self->ad_attachment.set (&qfields::frame, ad_rockframe);
	int t0 = self->ad_attachment.ofs ();
	int t1 = QI (qbi::random () * 10.0f);
	qc::ad_particle_explode (self, E (t0)->origin, 10.0f + QF (t1), 0.5f + qbi::random (), qk::ad_PARTICLE_BURST_BLUE, 0.0f);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment)->origin.z);
	qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment2)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment2)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (self->ad_attachment2)->origin.z);
}

// ad/ad_mon_bosseidolon.qc:626
void ad_eidolon_attackE_firing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackE_firing);
	const Ent self = game::self ();
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 19.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
		self.set (&qfields::ad_walkframe, 0.0f);
		qc::ad_Resist_ChangeType (G->self, 0.0f);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::goalentity, self->enemy);
	}
	// self.frame = $power1 + self.ad_walkframe;
	self.set (&qfields::frame, 199.0f + self->ad_walkframe);
	// if (self.frame == $power7) ad_Setup_attackE('68 16 84',0);
	if (self->frame == 205.0f)
	{
		qc::ad_Setup_attackE (glm::vec3 (68.0f, 16.0f, 84.0f), 0.0f);
		return;
	}
	// else if (self.frame == $power8) ad_Setup_attackE('72 16 92',1);
	if (self->frame == 206.0f)
	{
		qc::ad_Setup_attackE (glm::vec3 (72.0f, 16.0f, 92.0f), 1.0f);
		return;
	}
	// else if (self.frame == $power9) ad_Setup_attackE('74 16 94',2);
	if (self->frame == 207.0f)
	{
		qc::ad_Setup_attackE (glm::vec3 (74.0f, 16.0f, 94.0f), 2.0f);
		return;
	}
	// else if (self.frame == $power10) ad_Setup_attackE('76 16 98',3);
	if (self->frame == 208.0f)
	{
		qc::ad_Setup_attackE (glm::vec3 (76.0f, 16.0f, 98.0f), 3.0f);
		return;
	}
	// else if (self.frame == $power11) ad_Setup_attackE('76 16 102',4);
	if (self->frame == 209.0f)
	{
		qc::ad_Setup_attackE (glm::vec3 (76.0f, 16.0f, 102.0f), 4.0f);
		return;
	}
	// else if (self.frame == $power12) ad_Setup_attackE('78 16 104',5);
	if (self->frame == 210.0f)
	{
		qc::ad_Setup_attackE (glm::vec3 (78.0f, 16.0f, 104.0f), 5.0f);
		return;
	}
	// else if (self.frame == $power13) ad_Setup_attackE('80 16 104',7);
	if (self->frame == 211.0f)
	{
		qc::ad_Setup_attackE (glm::vec3 (80.0f, 16.0f, 104.0f), 7.0f);
	}
}

// ad/ad_mon_bosseidolon.qc:657
void ad_eidolon_attackE_turning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackE_turning);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	if (qc::ad_eidolon_angcheck (self, E (self->ad_attachment2)->origin, 5.0f) != 0.0f)
	{
		bi::ChangeYaw ();
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 23.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_eidolon_attackE2));
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	QSETF (self, fld::frame, 606104, 15.0f + self->ad_walkframe);
	// if (self.frame == $walk2 || self.frame == $walk14)
	if ((self->frame == 16.0f) || (self->frame == 28.0f))
	{
		qc::ad_monster_footstep (self, 0.0f);
	}
	self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->ad_attachment2, 0.0f));
	if (self->ad_enemydist > qk::ad_MONAI_CLOSEEIDO)
	{
		qc::ad_movetogoal (self, 6.0f);
		return;
	}
	qc::ad_walkmove (self, self->ideal_yaw - 180.0f, 3.0f);
}

// ad/ad_mon_bosseidolon.qc:682
static void ad_eidolon_attackE1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_eidolon_attackE1 = [ $walk1, ad_eidolon_attackE_turning ] {
	qc::ad_Resist_ChangeType (self, 1.0f);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::goalentity, self->ad_attachment2);
	// Turning slowly
	self.set (&qfields::yaw_speed, 6.0f);
	// Reset animation counter
	self.set (&qfields::ad_walkframe, 0.0f);
	if (!QI (qc::ad_eidolon_angcheck (self, E (self->ad_attachment2)->origin, 5.0f)))
	{
		self.set (&qfields::think, game::Fn (fnum::ad_eidolon_attackE2));
	}
}

// ad/ad_mon_bosseidolon.qc:699
void ad_eidolon_painA2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_painA2);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 8.0f)
	{
		// self.frame = $painA8;
		self.set (&qfields::frame, 226.0f);
		self.set (&qfields::think, game::Fn (fnum::ad_eidolon_run1));
		return;
	}
	// else self.frame = $painA1 + self.ad_walkframe;
	self.set (&qfields::frame, 219.0f + self->ad_walkframe);
}

// ad/ad_mon_bosseidolon.qc:715
void ad_eidolon_painB2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_painB2);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 19.0f)
	{
		// self.frame = $painB20;
		self.set (&qfields::frame, 247.0f);
		self.set (&qfields::think, game::Fn (fnum::ad_eidolon_run1));
		return;
	}
	// else self.frame = $painB1 + self.ad_walkframe;
	self.set (&qfields::frame, 228.0f + self->ad_walkframe);
}

// ad/ad_mon_bosseidolon.qc:735
void ad_eidolon_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_pain);
	qc::ad_eidolon_finish_attachment (game::self ());
	if (qc::ad_eidolon_WaveCheck () == 1.0f)
	{
		return;
	}
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, qk::ATTN_NORM);
		if ((E (G->self)->ad_pain_check == 1.0f) || (E (G->self)->ad_pain_check == 2.0f))
		{
			// Short recoil
			if (qbi::random () < 0.699999988f)
			{
				game::playFrame (game::Fn (fnum::ad_eidolon_painA1));
				return;
			}
			// Long recoil
			game::playFrame (game::Fn (fnum::ad_eidolon_painB1));
			// long animation
			game::self ().set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
	}
}

// ad/ad_mon_bosseidolon.qc:763
void ad_eidolon_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_explode);
	const Ent self = game::self ();
	if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_message2, G->self);
	}
	qc::ad_entity_hide (G->self);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	qc::WriteByte (to::everyoneLossy (), 35.0f);
	qc::WriteByte (to::everyoneLossy (), 8.0f);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_PLASMA_BIG, self->origin, qstr::eidolon_explode_death_wav);
	self.set (&qfields::max_health, qk::ad_MON_GIBEXPLOSION);
	// Small Golem rock
	qc::ad_ThrowGib (self, 11.0f, 10.0f + qbi::rint (qbi::random () * 10.0f));
	// Large Golem rock
	qc::ad_ThrowGib (self, 12.0f, 10.0f + qbi::rint (qbi::random () * 10.0f));
	// Some flesh bits
	qc::ad_ThrowGib (self, 4.0f, 5.0f + qbi::rint (qbi::random () * 3.0f));
	qc::ad_ThrowGib (self, 5.0f, 5.0f + qbi::rint (qbi::random () * 3.0f));
}

// ad/ad_mon_bosseidolon.qc:792
void ad_eidolon_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_die2);
	const Ent self = game::self ();
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.frame == $crouch3) self.solid = ad_SOLID_NOT;
	if (self->frame == 89.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	if (self->ad_walkframe < 30.0f)
	{
		self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
		// self.frame = $crouch1 + self.ad_walkframe;
		self.set (&qfields::frame, 87.0f + self->ad_walkframe);
		return;
	}
	// self.frame = $crouch30;
	self.set (&qfields::frame, 116.0f);
	if (qbi::random () < 0.5f)
	{
		qc::ad_particle_implode (self, self->origin, 20.0f + (qbi::random () * 20.0f), 100.0f, 100.0f, qk::ad_PARTICLE_BURST_WHITE);
	}
	else
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 100.0f, 300.0f);
		qc::ad_particle_dust (self, self->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_WHITE);
	}
	if (qbi::random () < 0.5f)
	{
		self.set (&qfields::pos1, self->origin - glm::vec3 (0.0f, 0.0f, 16.0f));
		self.set (&qfields::pos2, qc::ad_vecrand (0.0f, 50.0f, 1.0f));
		// Always up!
		QSETF (G->self, fld::pos2_z, 606371, 25.0f + (qbi::random () * 25.0f));
		self.set (&qfields::ad_pos3, qbi::normalize (self->pos2));
		bi::traceline (self->pos1, self->pos1 + (self->ad_pos3 * 600.0f), 0.0f, G->self);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
		qc::WriteEntity (to::everyoneLossy (), G->self);
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteCoord (to::everyoneLossy (), self->origin.x);
		qc::WriteCoord (to::everyoneLossy (), self->origin.y);
		qc::WriteCoord (to::everyoneLossy (), self->origin.z);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
		if (qbi::random () < 0.5f)
		{
			if (qbi::random () < 0.5f)
			{
				qc::sound (G->self, qk::CHAN_BODY, qstr::eidolon_elec_arch1_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				qc::sound (G->self, qk::CHAN_BODY, qstr::eidolon_elec_arch2_wav, 1.0f, qk::ATTN_NORM);
			}
		}
	}
	self.set (&qfields::lip, self->lip + 1.0f);
	// Slow down to regular time
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->lip == 26.0f)
	{
		qc::sound (G->self, qk::CHAN_AUTO, qstr::eidolon_implode_death_wav, 1.0f, qk::ATTN_NONE);
	}
	if (self->lip > 40.0f)
	{
		qc::ad_eidolon_explode ();
	}
}

// ad/ad_mon_bosseidolon.qc:855
void ad_eidolon_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_die);
	// the rock finally crashed
	self.set (&qfields::deadflag, qk::DEAD_DEAD);
	// Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// Remove any attachments
	qc::ad_eidolon_finish_attachment (self);
	qc::ad_eidolon_remove_attachment (self);
	qc::sound (self, qk::CHAN_VOICE, qstr::eidolon_death_wav, 1.0f, qk::ATTN_NORM);
	game::playFrame (game::Fn (fnum::ad_eidolon_die1), self);
}

// ad/ad_mon_bosseidolon.qc:869
void ad_eidolon_free2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_free2);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 27.0f)
	{
		// Average Speed
		self.set (&qfields::yaw_speed, 20.0f);
		// Default resistance
		qc::ad_Resist_ChangeType (self, 0.0f);
		// Start running!
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.frame = $howl1 + self.ad_walkframe;
	self.set (&qfields::frame, 59.0f + self->ad_walkframe);
}

// ad/ad_mon_bosseidolon.qc:886
static void ad_eidolon_free1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_eidolon_free1 = [ $howl1, ad_eidolon_free2 ] {
	// Enable resistance effects
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	qc::sound (self, qk::CHAN_VOICE, self->ad_sight_sound, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_walkframe, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:896
void ad_eidolon_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_wakeup);
	// No more triggers
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Free to fight
	self.set (&qfields::style, qk::ad_EIDOLON_PHASE2);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_eidolon_stand1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_eidolon_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_eidolon_run1));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_eidolon_attackC1));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_eidolon_attackA1));
	self.set (&qfields::ad_th_summon, game::Fn (fnum::ad_eidolon_attackE1));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_eidolon_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_eidolon_die));
	// Make pain go away
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// Reset attack system
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	self.set (&qfields::think, game::Fn (fnum::ad_eidolon_free1));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_bosseidolon.qc:920
void ad_eidolon_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_start);
	// Suppress trigger events
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Trapped in cage
	self.set (&qfields::style, qk::ad_EIDOLON_PHASE1);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// Setup model
	bi::setmodel (self, self->mdl);
	// Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	bi::setorigin (self, self->origin);
	// Really slow while in cage
	self.set (&qfields::yaw_speed, 6.0f);
	// Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// used to stop death re-triggering
	self.set (&qfields::deadflag, qk::DEAD_NO);
	// Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// Immune to damage
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Special death sequence
	self.set (&qfields::ad_gibhealth, -1000.0f);
	self.set (&qfields::ad_attack_finished, 0.0f);
	self.set (&qfields::ad_pain_finished, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.75f);
	self.set (&qfields::ad_resist_nails, 0.75f);
	// Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, 1.0f);
	// Prevent axe damage
	self.set (&qfields::ad_reflectaxe, 1.0f);
	// Save for Later
	qc::ad_Resist_Save (self);
	// resist everything
	qc::ad_Resist_ChangeType (self, 1.0f);
	self.set (&qfields::ad_bosswave, 1.0f);
	self.set (&qfields::ad_bosswavetotal, 5.0f);
	self.set (&qfields::ad_bosswaveqty, 500.0f);
	self.set (&qfields::max_health, self->ad_bosswavetotal * self->ad_bosswaveqty);
	qc::ad_eidolon_WaveSetupHP (self);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_EidolonCheckAttack));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_SUB_Null_pain));
	QSETF (self, fld::origin_z, 606636, self->origin.z + 1.0f);
	bi::droptofloor ();
	if (!QI (qc::ad_walkmove (self, 0.0f, 0.0f)))
	{
		game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->classname, qstr::at, self->origin, qstr::nl_2);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
	}
	self.set (&qfields::ad_movelast, bi::spawn ());
	self->ad_movelast.set (&qfields::owner, self);
	self->ad_movelast.set (&qfields::ad_classtype, qk::ad_CT_TETHERENT);
	self->ad_movelast.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_movelast.set (&qfields::solid, qk::SOLID_NOT);
	self->ad_movelast.set (&qfields::origin, self->origin);
	bi::setsize (self->ad_movelast, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	qc::ad_spawn_marker (E (self->ad_movelast)->origin + glm::vec3 (0.0f, 0.0f, 8.0f), qk::ad_SPNMARK_RED);
	if (self->ad_tetherrange < 32.0f)
	{
		self.set (&qfields::ad_tetherrange, qk::ad_MONAI_MAXEIDO);
	}
	self.set (&qfields::ad_message2, self->target);
	self.set (&qfields::ad_deathtarget, qstr::empty);
	self.set (&qfields::ad_target2, qstr::empty);
	self.set (&qfields::target, qstr::empty);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_eidolon_stand1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_eidolon_walk1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_eidolon_walk1));
	self.set (&qfields::think, self->ad_th_stand);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::use, game::Fn (fnum::ad_eidolon_wakeup));
}

// ad/ad_mon_bosseidolon.qc:1007
void ad_monster_eidolon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eidolon);
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_bosseidolon_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (Str (G->ad_MODEL_PROJ_EIDO1));
	bi::precache_model (Str (G->ad_MODEL_PROJ_GROCK1));
	bi::precache_model (Str (G->ad_MODEL_PROJ_GROCK2));
	// small golem rock
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_GROCK1));
	// medium golem rock
	self.set (&qfields::ad_gib2mdl, game::Str (G->ad_MODEL_PROJ_GROCK2));
	self.set (&qfields::ad_gib2frame, 9.0f);
	self.set (&qfields::ad_gib1frame, 9.0f);
	self.set (&qfields::ad_idle_sound, qstr::eidolon_idle1_wav);
	self.set (&qfields::ad_idle_sound2, qstr::eidolon_idle2_wav);
	self.set (&qfields::ad_pain_sound, qstr::eidolon_pain_wav);
	self.set (&qfields::ad_sight_sound, qstr::eidolon_sight_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound2);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_sight_sound);
	bi::precache_sound (qstr::eidolon_death_wav);
	bi::precache_sound (qstr::eidolon_explode_death_wav);
	bi::precache_sound (qstr::eidolon_implode_death_wav);
	bi::precache_sound (qstr::eidolon_elec_arch1_wav);
	bi::precache_sound (qstr::eidolon_elec_arch2_wav);
	bi::precache_sound (qstr::eidolon_attacka_wav);
	bi::precache_sound (qstr::eidolon_rock_hit1_wav);
	bi::precache_sound (qstr::eidolon_rock_hit2_wav);
	bi::precache_sound (qstr::eidolon_attackc_wav);
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK1));
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK2));
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK3));
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK4));
	bi::precache_sound (qstr::eidolon_attacke_wav);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Special Size
	self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 128.0f));
	self.set (&qfields::ad_bboxtype, qk::ad_BBOX_CUSTOM);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, 1.0f);
	// Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_deathstring, qstr::was_pulverized_by_the_sculptor_nl);
	// Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// Model animations at 20fps
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	qc::ad_setup_passivestate_boss (self);
	self.set (&qfields::max_health, qk::ad_MEGADEATH);
	self.set (&qfields::health, qk::ad_MEGADEATH);
	self.set (&qfields::ad_pain_finished, G->time + qk::ad_LARGE_TIMER);
	// Immune to damage
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// 1/2 Shambler level
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// Stop constant pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// Crazy damage, noinfighting
	self.set (&qfields::ad_infightextra, 3.0f);
	// New rocky skin
	self.set (&qfields::skin, 1.0f);
	self.set (&qfields::ad_stepc1, qstr::eidolon_footstep1_wav);
	self.set (&qfields::ad_stepc2, qstr::eidolon_footstep2_wav);
	self.set (&qfields::ad_stepc3, qstr::eidolon_footstep3_wav);
	self.set (&qfields::ad_stepc4, qstr::eidolon_footstep4_wav);
	self.set (&qfields::ad_stepc5, qstr::eidolon_footstep1_wav);
	bi::precache_sound (self->ad_stepc1);
	bi::precache_sound (self->ad_stepc2);
	bi::precache_sound (self->ad_stepc3);
	bi::precache_sound (self->ad_stepc4);
	bi::precache_sound (self->ad_stepc5);
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPECUSTOM);
	self.set (&qfields::ad_classtype, qk::ad_CT_MONEIDOLON);
	self.set (&qfields::ad_classgroup, qk::ad_CG_STONE);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	self.set (&qfields::style, 0.0f);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::missing_trigger_name_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	G->total_monsters = G->total_monsters + 1.0f;
	self.set (&qfields::use, game::Fn (fnum::ad_eidolon_start));
}

// ad/ad_mon_bosseidolon.qc:1120
void ad_monster_eidolon_wavetrig (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eidolon_wavetrig);
	self.set (&qfields::ad_classtype, qk::ad_CT_MONEIDOLONWAVE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bosseidolon[] = {
	// ad/ad_mon_bosseidolon.qc:267
	{fnum::ad_eidolon_stand1, 0, fnum::ad_eidolon_idle, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); }}, // $stand1

	// ad/ad_mon_bosseidolon.qc:330
	{fnum::ad_eidolon_walk1, 15, fnum::ad_eidolon_walk1, [] (Ent) { qc::ad_eidolon_move (qk::ad_EIDOLON_WALK); }}, // $walk1

	// ad/ad_mon_bosseidolon.qc:331
	{fnum::ad_eidolon_run1, 15, fnum::ad_eidolon_run1, [] (Ent) { qc::ad_eidolon_move (qk::ad_EIDOLON_RUN); }}, // $walk1

	// ad/ad_mon_bosseidolon.qc:492
	{fnum::ad_eidolon_attackA1, 39, fnum::ad_eidolon_attackA2, ad_eidolon_attackA1_act}, // $spell1

	// ad/ad_mon_bosseidolon.qc:553
	{fnum::ad_eidolon_attackC1, 156, fnum::ad_eidolon_attackC2, ad_eidolon_attackC1_act}, // $breath1

	// ad/ad_mon_bosseidolon.qc:652
	{fnum::ad_eidolon_attackE2, 199, fnum::ad_eidolon_attackE_firing, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); }}, // $power1
	{fnum::ad_eidolon_attackE1, 15, fnum::ad_eidolon_attackE_turning, ad_eidolon_attackE1_act}, // $walk1

	// ad/ad_mon_bosseidolon.qc:730
	{fnum::ad_eidolon_painA1, 219, fnum::ad_eidolon_painA2, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); }}, // $painA1

	// ad/ad_mon_bosseidolon.qc:731
	{fnum::ad_eidolon_painB1, 228, fnum::ad_eidolon_painB2, [] (Ent self) { self.set (&qfields::ad_walkframe, 0.0f); }}, // $painB1

	// ad/ad_mon_bosseidolon.qc:849
	{fnum::ad_eidolon_die1, 87, fnum::ad_eidolon_die2, [] (Ent self) { self.set (&qfields::lip, 0.0f); self.set (&qfields::ad_walkframe, 0.0f); }}, // $crouch1

	// ad/ad_mon_bosseidolon.qc:886
	{fnum::ad_eidolon_free1, 59, fnum::ad_eidolon_free2, ad_eidolon_free1_act}, // $howl1
};
// clang-format on
extern const game::FrameTable ad_mon_bosseidolon_frames {frames_ad_mon_bosseidolon,
                                                         (int)Q_COUNTOF (frames_ad_mon_bosseidolon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
