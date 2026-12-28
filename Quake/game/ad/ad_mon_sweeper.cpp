// ad_mon_sweeper.cpp -- the game code of QuakeC's ad/ad_mon_sweeper.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_sweeper.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int ad_idlebusy = 3502;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int angles_z = 21;
constexpr int pos1_y = 531;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_sweeper_create_attachment = 18370;
constexpr int ad_sweeper_finish_attachment = 18371;
constexpr int ad_sweeper_remove_attachment = 18372;
constexpr int ad_sweeper_setup_attachment = 18373;
constexpr int ad_sweeper_update_attachment = 18374;
constexpr int ad_sweeper_frame = 18375;
constexpr int ad_sweeper_stand = 18376;
constexpr int ad_sweeper_walk = 18377;
constexpr int ad_sweeper_run = 18378;
constexpr int ad_sweeper_fire = 18379;
constexpr int ad_sweeper_fire_hazard = 18380;
constexpr int ad_sweeper_fire_laser = 18381;
constexpr int ad_sweeper_fire_mine = 18382;
constexpr int ad_sweeper_pain = 18383;
constexpr int ad_sweeper_die = 18384;
constexpr int ad_sweeper_shieldon = 18385;
constexpr int ad_sweeper_shieldoff = 18386;
constexpr int ad_sweeper_shield = 18387;
constexpr int ad_sweeper_wakeup = 18388;
constexpr int ad_monster_sweeper = 18389;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_SweeperCheckAttack = 10284;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_power_off_wav {68379}; // "ambience/power_off.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_sweeper1_mdl {69783}; // "progs/gib_sweeper1.mdl"
constexpr game::StrImm progs_gib_sweeper2_mdl {69784}; // "progs/gib_sweeper2.mdl"
constexpr game::StrImm progs_gib_sweeper3_mdl {69785}; // "progs/gib_sweeper3.mdl"
constexpr game::StrImm progs_gib_sweeper4_mdl {69786}; // "progs/gib_sweeper4.mdl"
constexpr game::StrImm progs_mon_sweeper_glow_mdl {69782}; // "progs/mon_sweeper_glow.mdl"
constexpr game::StrImm progs_mon_sweeper_mdl {69781}; // "progs/mon_sweeper.mdl"
constexpr game::StrImm sweeper_explode_major_wav {69790}; // "sweeper/explode_major.wav"
constexpr game::StrImm sweeper_hazard_fire_wav {69775}; // "sweeper/hazard_fire.wav"
constexpr game::StrImm sweeper_hazard_miss_wav {67630}; // "sweeper/hazard_miss.wav"
constexpr game::StrImm sweeper_idle1_wav {69787}; // "sweeper/idle1.wav"
constexpr game::StrImm sweeper_idledrone1_wav {69774}; // "sweeper/idledrone1.wav"
constexpr game::StrImm sweeper_mine_fire_wav {67660}; // "sweeper/mine_fire.wav"
constexpr game::StrImm sweeper_mine_hit_wav {67659}; // "sweeper/mine_hit.wav"
constexpr game::StrImm sweeper_mine_launch_wav {69776}; // "sweeper/mine_launch.wav"
constexpr game::StrImm sweeper_pain1_wav {69788}; // "sweeper/pain1.wav"
constexpr game::StrImm sweeper_pain2_wav {69789}; // "sweeper/pain2.wav"
constexpr game::StrImm sweeper_sight1_wav {69791}; // "sweeper/sight1.wav"
constexpr game::StrImm was_mined_by_a_sweeper_nl {69792}; // " was mined by a Sweeper\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_sweeper.qc:102
void ad_sweeper_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_create_attachment);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
	}
}

// ad/ad_mon_sweeper.qc:113
void ad_sweeper_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_finish_attachment);
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_OFF);
	}
}

// ad/ad_mon_sweeper.qc:122
void ad_sweeper_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_remove_attachment);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_mon_sweeper.qc:131
void ad_sweeper_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_setup_attachment);
	if (!self->ad_attachment)
	{
		qc::ad_sweeper_create_attachment (self);
	}
	self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
	bi::setmodel (self->ad_attachment, self->ad_weaponglow);
	self->ad_attachment.set (&qfields::skin, 0.0f);
}

// ad/ad_mon_sweeper.qc:141
void ad_sweeper_update_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_update_attachment);
	bi::setorigin (self->ad_attachment, self->origin);
	self->ad_attachment.set (&qfields::angles, self->angles);
	self->ad_attachment.set (&qfields::frame, self->frame);
	int t0 = self->ad_attachment.ofs ();
	Ent (t0).set (&qfields::alpha, 0.300000012f + (qbi::random () * 0.699999988f));
}

// ad/ad_mon_sweeper.qc:150
void ad_sweeper_frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_frame);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_SW_DEATH)
	{
		return;
	}
	if (E (G->self)->t_width < G->time)
	{
		game::self ().set (&qfields::t_width, G->time + 0.899999976f);
		qc::sound (G->self, qk::CHAN_AUTO, qstr::sweeper_idledrone1_wav, 0.5f, qk::ad_ATTN_WEAPON);
	}
	QSETF (G->self, fld::nextthink, 594039, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_sweeper_frame));
	if ((E (G->self)->ad_walkframe == 0.0f) && QCPP_ENOT (E (G->self)->enemy))
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	if (E (G->self)->state == qk::ad_SW_WALK2STAND)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLEND)
		{
			QSETF (G->self, fld::ad_idlebusy, 594066, G->time + 0.5f);
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			game::self ().set (&qfields::state, qk::ad_SW_STAND);
			// else self.frame = $wakeup1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			QSETF (G->self, fld::frame, 594078, 11.0f + (qk::ad_SW_ANIMBLEND - E (G->self)->ad_walkframe));
		}
	}
	else if (E (G->self)->state == qk::ad_SW_RUN2STAND)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLEND)
		{
			QSETF (G->self, fld::ad_idlebusy, 594096, G->time + 0.5f);
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			game::self ().set (&qfields::state, qk::ad_SW_STAND);
			// else self.frame = $open1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			QSETF (G->self, fld::frame, 594108, 31.0f + (qk::ad_SW_ANIMBLEND - E (G->self)->ad_walkframe));
		}
	}
	if (E (G->self)->state == qk::ad_SW_STAND)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
		if ((E (G->self)->ad_walkframe == 0.0f) && !(float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SWEEPER_SHIELD))
		{
			// self.ad_idleframe = $stand1;
			game::self ().set (&qfields::ad_idleframe, 1.0f);
			float t90 = qbi::random ();
			if ((t90 < qk::ad_MON_IDLE_ANIMATION) && (E (G->self)->ad_idlebusy < G->time))
			{
				game::self ().set (&qfields::ad_idlebusy, G->time + 0.5f);
				// if (self.lefty) self.ad_idleframe = $idleA1;
				if (E (G->self)->lefty != 0.0f)
				{
					game::self ().set (&qfields::ad_idleframe, 71.0f);
					// else self.ad_idleframe = $idleB1;
				}
				else
				{
					game::self ().set (&qfields::ad_idleframe, 81.0f);
				}
				game::self ().set (&qfields::lefty, 1.0f - E (G->self)->lefty);
			}
		}
		game::self ().set (&qfields::frame, E (G->self)->ad_idleframe + E (G->self)->ad_walkframe);
		QSETF (G->self, fld::ad_walkframe, 594156, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLOCK)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		if ((E (G->self)->velocity.x == 0.0f) && (E (G->self)->velocity.y == 0.0f))
		{
			if (E (G->self)->ad_attack_timer < G->time)
			{
				game::self ().set (&qfields::ad_attack_timer, G->time + 1.0f);
				if (E (G->self)->lip < 1.0f)
				{
					game::self ().set (&qfields::lip, 1.0f);
				}
				else
				{
					game::self ().set (&qfields::lip, -1.0f);
				}
				QSETF (G->self, fld::velocity_z, 594186, 4.0f * E (G->self)->lip);
			}
		}
		else
		{
			game::self ().set (&qfields::velocity, E (G->self)->velocity * E (G->self)->ad_velocityfriction);
			if ((E (G->self)->velocity.x > -5.0f) && (E (G->self)->velocity.x < 5.0f))
			{
				QSETF (G->self, fld::velocity, 594201, 0.0f);
			}
			if ((E (G->self)->velocity.y > -5.0f) && (E (G->self)->velocity.y < 5.0f))
			{
				QSETF (G->self, fld::velocity_y, 594210, 0.0f);
			}
			if ((E (G->self)->velocity.z > -5.0f) && (E (G->self)->velocity.z < 5.0f))
			{
				QSETF (G->self, fld::velocity_z, 594219, 0.0f);
			}
			game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SWEEPER_SHIELD) != 0.0f)
		{
			qc::ad_sweeper_update_attachment (game::self ());
		}
		else
		{
			qc::ad_ai_stand ();
		}
	}
	if (E (G->self)->state == qk::ad_SW_STAND2WALK)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLEND)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			game::self ().set (&qfields::state, qk::ad_SW_WALK);
			// else self.frame = $wakeup1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 11.0f + E (G->self)->ad_walkframe);
		}
	}
	else if (E (G->self)->state == qk::ad_SW_RUN2WALK)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLEND)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			game::self ().set (&qfields::state, qk::ad_SW_WALK);
			// else self.frame = $open1 + (ad_SW_ANIMBLEND - self.ad_walkframe);
		}
		else
		{
			game::self ().set (&qfields::frame, 31.0f + (qk::ad_SW_ANIMBLEND - E (G->self)->ad_walkframe));
		}
	}
	if (E (G->self)->state == qk::ad_SW_WALK)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.frame = $walk1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 21.0f + E (G->self)->ad_walkframe);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLOCK)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		qc::ad_ai_walk (6.0f);
	}
	if (E (G->self)->state == qk::ad_SW_STAND2RUN)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLEND)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			game::self ().set (&qfields::state, qk::ad_SW_RUN);
			// else self.frame = $open1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 31.0f + E (G->self)->ad_walkframe);
		}
	}
	else if (E (G->self)->state == qk::ad_SW_WALK2RUN)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLEND)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			game::self ().set (&qfields::state, qk::ad_SW_RUN);
			// else self.frame = $open1 + self.ad_walkframe;
		}
		else
		{
			game::self ().set (&qfields::frame, 31.0f + E (G->self)->ad_walkframe);
		}
	}
	if (E (G->self)->state == qk::ad_SW_RUN)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.frame = $run1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 41.0f + E (G->self)->ad_walkframe);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLOCK)
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (qc::ad_SUB_entEnemyTarget (game::self ()).bits ())));
		if (G->ad_enemy_vis != 0.0f)
		{
			qc::ad_ai_run (12.0f);
		}
		else
		{
			qc::ad_ai_run (0.0f);
		}
		if (E (G->self)->ad_movespeed != 0.0f)
		{
			qc::ad_ai_face (game::self ());
		}
	}
	if (E (G->self)->state == qk::ad_SW_PAIN)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 2.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLOCK)
		{
			// reset pitch/roll
			QSETF (G->self, fld::angles_z, 594401, 0.0f);
			QSETF (G->self, fld::angles, 594403, 0.0f);
			// reset animation
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// Back to running
			game::self ().set (&qfields::state, qk::ad_SW_RUN);
			return;
		}
		game::self ().set (&qfields::angles, E (G->self)->angles + (E (G->self)->pos1 * 0.25f));
		// self.frame = $spin1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 51.0f + E (G->self)->ad_walkframe);
		return;
	}
	if (E (G->self)->state == qk::ad_SW_ATTACKSPIN)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		// self.frame = $spin1 + self.ad_walkframe;
		QSETF (G->self, fld::frame, 594430, 51.0f + E (G->self)->ad_walkframe);
		if (E (G->self)->ad_walkframe < 2.0f)
		{
			qc::ad_ai_trackenemy (game::self ());
		}
		if ((E (G->self)->ad_walkframe > 0.0f) && (E (G->self)->ad_walkframe < 8.0f))
		{
			qc::ad_sweeper_fire_hazard (game::self (), E (G->self)->ad_walkframe - 4.0f);
		}
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		if (!(E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLOCK))
		{
			return;
		}
		// reset animation
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// Back to running
		game::self ().set (&qfields::state, qk::ad_SW_RUN);
		return;
	}
	if (E (G->self)->state == qk::ad_SW_ATTACKMINE)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		// self.frame = $mine1 + self.ad_walkframe;
		QSETF (G->self, fld::frame, 594467, 61.0f + E (G->self)->ad_walkframe);
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			game::self ().set (&qfields::ad_attack_track, E (E (G->self)->enemy)->origin);
		}
		else
		{
			if ((E (G->self)->ad_walkframe > 0.0f) && (E (G->self)->ad_walkframe < 3.0f))
			{
				qc::ad_ai_trackenemy (game::self ());
			}
		}
		if (E (G->self)->ad_walkframe == 3.0f)
		{
			qc::ad_sweeper_fire_mine (game::self ());
		}
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		if (!(E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLOCK))
		{
			return;
		}
		// reset animation
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// Back to running
		game::self ().set (&qfields::state, qk::ad_SW_RUN);
		return;
	}
	if (E (G->self)->state == qk::ad_SW_ATTACKLASER)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		// self.frame = $laser1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 91.0f + E (G->self)->ad_walkframe);
		qc::ad_ai_trackenemy (game::self ());
		if (E (G->self)->ad_walkframe == 3.0f)
		{
			qc::ad_sweeper_fire_laser (game::self (), 0.0f);
		}
		else if ((E (G->self)->ad_walkframe == 5.0f) && (G->ad_skill > qk::ad_SKILL_EASY))
		{
			qc::ad_sweeper_fire_laser (game::self (), -2.0f);
		}
		else if ((E (G->self)->ad_walkframe == 7.0f) && (G->ad_skill > qk::ad_SKILL_NORMAL))
		{
			qc::ad_sweeper_fire_laser (game::self (), 2.0f);
		}
		game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
		if (E (G->self)->ad_walkframe >= qk::ad_SW_ANIMBLOCK)
		{
			// reset animation
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// Back to running
			game::self ().set (&qfields::state, qk::ad_SW_RUN);
		}
	}
}

// ad/ad_mon_sweeper.qc:371
void ad_sweeper_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_stand);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::ad_idlebusy, G->time + 0.5f);
	// self.ad_idleframe = $stand1;
	game::self ().set (&qfields::ad_idleframe, 1.0f);
	if (E (G->self)->state == qk::ad_SW_WALK)
	{
		game::self ().set (&qfields::state, qk::ad_SW_WALK2STAND);
	}
	else if (E (G->self)->state == qk::ad_SW_RUN)
	{
		game::self ().set (&qfields::state, qk::ad_SW_RUN2STAND);
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_SW_STAND);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SEEK_SHIELD) != 0.0f)
	{
		qc::ad_sweeper_setup_attachment (game::self ());
	}
	qc::ad_sweeper_frame ();
}

// ad/ad_mon_sweeper.qc:382
void ad_sweeper_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_walk);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	if (E (G->self)->state == qk::ad_SW_STAND)
	{
		game::self ().set (&qfields::state, qk::ad_SW_STAND2WALK);
	}
	else if (E (G->self)->state == qk::ad_SW_RUN)
	{
		game::self ().set (&qfields::state, qk::ad_SW_RUN2WALK);
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_SW_WALK);
	}
	qc::ad_sweeper_frame ();
}

// ad/ad_mon_sweeper.qc:390
void ad_sweeper_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_run);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	if (E (G->self)->ad_attack_chance != 0.0f)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.300000012f);
		// Default = mines/lasers
		game::self ().set (&qfields::ad_weaponstate, 1.0f);
	}
	if (E (G->self)->state == qk::ad_SW_STAND)
	{
		game::self ().set (&qfields::state, qk::ad_SW_STAND2RUN);
	}
	else if (E (G->self)->state == qk::ad_SW_WALK)
	{
		game::self ().set (&qfields::state, qk::ad_SW_WALK2RUN);
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_SW_RUN);
	}
	qc::ad_sweeper_frame ();
}

// ad/ad_mon_sweeper.qc:405
void ad_sweeper_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	if (E (G->self)->ad_weaponstate != 0.0f)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SWEEPER_LASER) != 0.0f)
		{
			game::self ().set (&qfields::state, qk::ad_SW_ATTACKLASER);
		}
		else
		{
			game::self ().set (&qfields::state, qk::ad_SW_ATTACKMINE);
		}
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_SW_ATTACKSPIN);
	}
	qc::ad_sweeper_frame ();
}

// ad/ad_mon_sweeper.qc:420
void ad_sweeper_fire_hazard (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire_hazard);
	float ad_haz_loop;
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::sweeper_hazard_fire_wav, 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_meleeoffset);
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		ad_haz_loop = 1.0f;
	}
	else
	{
		ad_haz_loop = 2.0f;
	}
	while (frame.turn () && (ad_haz_loop > 0.0f))
	{
		ad_haz_loop = ad_haz_loop - 1.0f;
		glm::vec3 ad_torg = qc::ad_SUB_orgEnemyTarget (self);
		int t3 = QI (qc::ad_crandom () * 64.0f);
		ad_torg.x = ad_torg.x + QF (t3);
		t3 = QI (qc::ad_crandom () * 64.0f);
		ad_torg.y = ad_torg.y + QF (t3);
		float ad_targetang = qc::ad_SUB_Elevation (self, qk::ad_ELEV_DEFAULT, self->origin, ad_torg, qk::ad_SPEED_SWEEPER);
		glm::vec3 ad_ang = bi::vectoangles (ad_torg - ad_org);
		// Negative = upwards angle
		ad_ang.x = 0.0f - ad_targetang;
		bi::makevectors (ad_ang);
		glm::vec3 ad_dir = ((G->v_forward * (1.0f + (qbi::random () * 0.5f))) + (G->v_right * (ad_offset * 0.100000001f))) *
		                   qk::ad_SPEED_SWEEPER;
		glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
		qc::ad_Launch_Hazard (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_SWEEPER2);
	}
}

// ad/ad_mon_sweeper.qc:458
void ad_sweeper_fire_laser (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire_laser);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (self).bits ();
	QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETV (OFS_PARM2, glm::vec3 (0.0f, 0.0f, 12.0f));
	F (OFS_PARM3) = 0.0f;
	QCPP_CALL (594721, 4, game::entrySelf<qc::ad_visxray>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_FIRE), 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->angles);
	glm::vec3 ad_org = self->origin + (G->v_right * ad_offset);
	glm::vec3 ad_dir = qc::ad_SUB_orgEnemyTarget (self) + glm::vec3 (0.0f, 0.0f, 12.0f);
	glm::vec3 ad_vec = qbi::normalize (ad_dir - ad_org);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_SWEEPERPROJ + (G->ad_skill * qk::ad_SPEED_SWEEPERPROJSKILL));
	qc::ad_launch_projectile (self, ad_org, ad_vec, qk::ad_CT_PROJ_LASER, self->ad_attack_speed);
}

// ad/ad_mon_sweeper.qc:485
void ad_sweeper_fire_mine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_fire_mine);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::sweeper_mine_launch_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_SWEEPERPROJ + (G->ad_skill * qk::ad_SPEED_SWEEPERPROJSKILL));
	qc::ad_ai_trackenemy (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	bi::traceline (self->origin, self->origin - glm::vec3 (0.0f, 0.0f, 1024.0f), 1.0f, self);
	float ad_veclen = qbi::vlen (self->origin - G->trace_endpos);
	if (ad_veclen > 100.0f)
	{
		ad_veclen = 100.0f;
	}
	float ad_vecdown = (ad_veclen * 0.00400000019f) + (qbi::random () * (ad_veclen * 0.00499999989f));
	glm::vec3 ad_dir = qbi::normalize (self->ad_attack_track - ad_org) +
	                   ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * ad_vecdown);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (400.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_SWEEP1, self->ad_attack_speed);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, self->origin + glm::vec3 (0.0f, 0.0f, -24.0f), qstr::empty);
	qc::ad_SpawnProjectileSmoke (self->origin, 50.0f, -25.0f, -25.0f);
}

// ad/ad_mon_sweeper.qc:521
void ad_sweeper_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (qbi::random () < 0.5f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
	}
	qc::ad_particle_dust (self, self->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
	self.set (&qfields::pos2, self->origin - E (ad_attacker)->origin);
	self.set (&qfields::pos1, bi::vectoangles (self->pos2));
	QSETF (self, fld::pos1_y, 594872, 0.0f);
	self.set (&qfields::state, qk::ad_SW_PAIN);
	self.set (&qfields::ad_walkframe, 0.0f);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// ad/ad_mon_sweeper.qc:547
void ad_sweeper_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_die);
	qc::ad_monster_death_precheck ();
	qc::ad_particle_dust (game::self (), E (G->self)->origin, 10.0f + (qbi::random () * 10.0f), 16.0f, qk::ad_PARTICLE_BURST_YELLOW);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 150.0f, 50.0f, 150.0f);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, E (G->self)->origin, Str (QI (E (G->self)->ad_death_sound.bits ())));
	qc::ad_entity_hide (G->self);
	game::self ().set (&qfields::state, qk::ad_SW_DEATH);
	qc::ad_sweeper_remove_attachment (game::self ());
	game::self ().set (&qfields::max_health, qk::ad_MON_GIBFOUNTAIN);
	game::self ().set (&qfields::health, -100.0f);
	game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_METAL);
	// middle piece with light
	qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
	// top rotating part with spikes
	qc::ad_ThrowGib (game::self (), 12.0f, 1.0f + qbi::rint (qbi::random () * 2.0f));
	// bottom rotating part
	qc::ad_ThrowGib (game::self (), 13.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	// spike from top
	qc::ad_ThrowGib (game::self (), 14.0f, 1.0f + qbi::rint (qbi::random () * 2.0f));
	// Generic metal
	qc::ad_ThrowGib (game::self (), 15.0f, 2.0f + qbi::rint (qbi::random () * 3.0f));
}

// ad/ad_mon_sweeper.qc:576
void ad_sweeper_shieldon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_shieldon);
	// Grenades bounce off
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	// Warning to other monsters
	self.set (&qfields::ad_bouncegrenade, 1.0f);
	// Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, 1.0f);
	// Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, 1.0f);
	// Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, 1.0f);
	// Prevent axe damage
	self.set (&qfields::ad_reflectaxe, 1.0f);
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
}

// ad/ad_mon_sweeper.qc:590
void ad_sweeper_shieldoff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_shieldoff);
	// Grenades can make contact
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// Reset to default
	self.set (&qfields::ad_bouncegrenade, 0.0f);
	// Allow nail projectiles
	self.set (&qfields::ad_reflectnails, 0.0f);
	// Allow lightning strikes
	self.set (&qfields::ad_reflectlightning, 0.0f);
	// Allow plasma projectiles
	self.set (&qfields::ad_reflectplasma, 0.0f);
	// Allow axe damage
	self.set (&qfields::ad_reflectaxe, 0.0f);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	// Double damage from grenades/rockets
	self.set (&qfields::ad_resist_rockets, -1.0f);
}

// ad/ad_mon_sweeper.qc:604
void ad_sweeper_shield ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_shield);
	game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_FFIELD);
	game::self ().set (&qfields::ad_spr_frame, qk::ad_PARTICLE_BURST_BLUE);
	// Bounding box volume
	game::self ().set (&qfields::ad_part_vol, glm::vec3 (12.0f, 12.0f, 24.0f));
	// Medium amount of particles
	game::self ().set (&qfields::ad_part_limit, 50.0f);
	// Longer lifetime
	game::self ().set (&qfields::ad_part_life, 4.0f);
	// Move up from monster origin
	game::self ().set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Move up from monster origin
	game::self ().set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 4.0f));
	int t90 = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, qk::ad_PARTICLE_START_ON).ofs ();
	game::self ().set (&qfields::ad_part_emitter, Ent (t90));
	qc::ad_sweeper_stand ();
}

// ad/ad_mon_sweeper.qc:620
void ad_sweeper_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sweeper_wakeup);
	const Ent self = game::self ();
	if (self->health < 0.0f)
	{
		return;
	}
	// no re-trigger
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Remove shield + spawnflag
	qc::ad_sweeper_finish_attachment (self);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_MON_SWEEPER_SHIELD));
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::ambience_power_off_wav, 1.0f, qk::ATTN_NORM);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off (self, self->ad_part_emitter);
	}
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->self);
	}
	self.set (&qfields::ad_target2, qstr::empty);
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_sweeper_stand));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_sweeper_walk));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_sweeper_run));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_sweeper_fire));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_sweeper_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_sweeper_die));
	// Ammo resist + reflection
	qc::ad_sweeper_shieldoff (self);
	// Check for targets
	qc::ad_monster_targets (self);
}

// ad/ad_mon_sweeper.qc:652
void ad_monster_sweeper ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sweeper);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	// Sentinel clone
	self.set (&qfields::mdl, qstr::progs_mon_sweeper_mdl);
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_sweeper_glow_mdl);
	// middle piece with light
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_sweeper1_mdl);
	// top rotating part with spikes
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_sweeper2_mdl);
	// bottom rotating part
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_sweeper3_mdl);
	// spike from top
	self.set (&qfields::ad_gib4mdl, qstr::progs_gib_sweeper4_mdl);
	// generic metal chunk
	self.set (&qfields::ad_gib5mdl, qstr::progs_gib_metal1_mdl);
	// Sweeper
	bi::precache_model (self->mdl);
	// Glowing blue shield
	bi::precache_model (self->ad_weaponglow);
	// middle piece with light
	bi::precache_model (self->ad_gib1mdl);
	// top rotating part with spikes
	bi::precache_model (self->ad_gib2mdl);
	// bottom rotating part
	bi::precache_model (self->ad_gib3mdl);
	// spike from top
	bi::precache_model (self->ad_gib4mdl);
	// generic metal chunk
	bi::precache_model (self->ad_gib5mdl);
	self.set (&qfields::ad_idle_sound, qstr::sweeper_idle1_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (qstr::sweeper_idledrone1_wav);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SWEEPER_LASER) != 0.0f)
	{
		if (self->ad_exactskin == 0.0f)
		{
			self.set (&qfields::ad_exactskin, 1.0f);
		}
		// Copy of enforcer laser
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
		bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
		self.set (&qfields::ad_part_trstyle, qk::ad_PARTICLE_TRAIL_RED);
		// Red hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_SWEEPER2R));
		// Floating mine
	}
	else
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_SWEEPER1));
		bi::precache_sound (qstr::sweeper_mine_launch_wav);
		bi::precache_sound (qstr::sweeper_mine_fire_wav);
		bi::precache_sound (qstr::sweeper_mine_hit_wav);
		self.set (&qfields::ad_part_trstyle, qk::ad_PARTICLE_TRAIL_BLUE);
		// Blue hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_SWEEPER2B));
	}
	bi::precache_model (self->ad_attack_proj2);
	bi::precache_sound (qstr::sweeper_hazard_fire_wav);
	bi::precache_sound (qstr::sweeper_hazard_miss_wav);
	self.set (&qfields::ad_pain_sound, qstr::sweeper_pain1_wav);
	self.set (&qfields::ad_pain_sound2, qstr::sweeper_pain2_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound2);
	self.set (&qfields::ad_death_sound, qstr::sweeper_explode_major_wav);
	bi::precache_sound (self->ad_death_sound);
	bi::precache_sound (qstr::ambience_power_off_wav);
	self.set (&qfields::ad_sight_sound, qstr::sweeper_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
	}
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// Special explosion death
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	self.set (&qfields::ad_gibbed, 0.0f);
	// Sometimes flinch
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// Silent feet
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// No humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// if (self.height < 1) self.height = (ad_MONAI_ABOVEDIST * 0.5);
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, 64.0f);
	}
	// Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, 1.0f);
	// Top of body
	self.set (&qfields::ad_meleeoffset, glm::vec3 (0.0f, 0.0f, 16.0f));
	// Bottom of body
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, -16.0f));
	// Super fast turning
	self.set (&qfields::yaw_speed, 45.0f);
	if (self->ad_velocityfriction <= 0.0f)
	{
		self.set (&qfields::ad_velocityfriction, 0.800000012f + (qbi::random () * 0.100000001f));
	}
	// Has no front facing
	self.set (&qfields::ad_sight_nofront, 1.0f);
	self.set (&qfields::ad_deathstring, qstr::was_mined_by_a_sweeper_nl);
	// First time attack setup
	self.set (&qfields::ad_attack_chance, 1.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SWEEPER_SHIELD) != 0.0f)
	{
		// Ammo resist + reflection
		qc::ad_sweeper_shieldon (self);
		// Setup Shield
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_sweeper_shield));
		// Wakeup function when triggered
		self.set (&qfields::ad_think1, game::Fn (fnum::ad_sweeper_wakeup));
		// Ammo resist + reflection
	}
	else
	{
		qc::ad_sweeper_shieldoff (self);
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_sweeper_stand));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_sweeper_walk));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_sweeper_run));
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_sweeper_fire));
		self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_sweeper_pain));
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_sweeper_die));
	}
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_SweeperCheckAttack));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONSWEEPER);
	self.set (&qfields::ad_classgroup, qk::ad_CG_ROBOT);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	qc::ad_monster_start ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
