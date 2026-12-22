// rogue_dragon.cpp -- the game code of QuakeC's rogue_dragon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_dragon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_dragon.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int angles_z = 21;
constexpr int velocity_z = 18;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int dragon_stop_attack = 7135;
constexpr int VR_Dragon_ParryInterrupt = 7136;
constexpr int dragon_check_attack = 7137;
constexpr int dragon_move = 7138;
constexpr int dragon_stand1 = 7139;
constexpr int dragon_atk_a1 = 7140;
constexpr int dragon_atk_a2 = 7141;
constexpr int dragon_atk_a3 = 7142;
constexpr int dragon_atk_b1 = 7143;
constexpr int dragon_atk_b2 = 7144;
constexpr int dragon_atk_b3 = 7145;
constexpr int dragon_atk_c1 = 7146;
constexpr int dragon_atk_c2 = 7147;
constexpr int dragon_atk_c3 = 7148;
constexpr int dragon_atk_d1 = 7149;
constexpr int dragon_atk_d2 = 7150;
constexpr int dragon_atk_d3 = 7151;
constexpr int dragon_atk_e1 = 7152;
constexpr int dragon_atk_e2 = 7153;
constexpr int dragon_atk_e3 = 7154;
constexpr int dragon_atk_f1 = 7155;
constexpr int dragon_atk_f2 = 7156;
constexpr int dragon_atk_f3 = 7157;
constexpr int dragon_atk_f4 = 7158;
constexpr int dragon_walk1 = 7159;
constexpr int dragon_walk2 = 7160;
constexpr int dragon_walk3 = 7161;
constexpr int dragon_walk4 = 7162;
constexpr int dragon_walk5 = 7163;
constexpr int dragon_walk6 = 7164;
constexpr int dragon_walk7 = 7165;
constexpr int dragon_walk8 = 7166;
constexpr int dragon_walk9 = 7167;
constexpr int dragon_walk10 = 7168;
constexpr int dragon_walk11 = 7169;
constexpr int dragon_walk12 = 7170;
constexpr int dragon_walk13 = 7171;
constexpr int FireballTouch = 7172;
constexpr int launch_fireball = 7173;
constexpr int dragon_fireball = 7174;
constexpr int dragon_tail_touch = 7175;
constexpr int dragon_tail = 7176;
constexpr int dragon_melee1 = 7177;
constexpr int dragon_melee2 = 7178;
constexpr int dragon_melee3 = 7179;
constexpr int dragon_melee4 = 7180;
constexpr int dragon_melee5 = 7181;
constexpr int dragon_melee6 = 7182;
constexpr int dragon_melee7 = 7183;
constexpr int dragon_melee8 = 7184;
constexpr int dragon_melee9 = 7185;
constexpr int dragon_melee10 = 7186;
constexpr int dragon_melee11 = 7187;
constexpr int dragon_melee12 = 7188;
constexpr int dragon_melee13 = 7189;
constexpr int dragon_painA1 = 7190;
constexpr int dragon_painA2 = 7191;
constexpr int dragon_painA3 = 7192;
constexpr int dragon_painB1 = 7193;
constexpr int dragon_painB2 = 7194;
constexpr int dragon_painB3 = 7195;
constexpr int dragon_painC1 = 7196;
constexpr int dragon_painC2 = 7197;
constexpr int dragon_painC3 = 7198;
constexpr int dragon_painD1 = 7199;
constexpr int dragon_painD2 = 7200;
constexpr int dragon_painD3 = 7201;
constexpr int dragon_painE1 = 7202;
constexpr int dragon_painE2 = 7203;
constexpr int dragon_painE3 = 7204;
constexpr int dragon_painF1 = 7205;
constexpr int dragon_painF2 = 7206;
constexpr int dragon_painF3 = 7207;
constexpr int dragon_pain = 7208;
constexpr int dragon_boom2 = 7209;
constexpr int dragon_boom1 = 7210;
constexpr int dragon_explode = 7211;
constexpr int dragon_squish = 7212;
constexpr int dragon_death1 = 7213;
constexpr int dragon_death2 = 7214;
constexpr int dragon_death3 = 7215;
constexpr int dragon_death4 = 7216;
constexpr int dragon_death5 = 7217;
constexpr int dragon_death6 = 7218;
constexpr int dragon_death7 = 7219;
constexpr int dragon_death8 = 7220;
constexpr int dragon_death9 = 7221;
constexpr int dragon_death10 = 7222;
constexpr int dragon_death11 = 7223;
constexpr int dragon_death12 = 7224;
constexpr int dragon_death13 = 7225;
constexpr int dragon_death14 = 7226;
constexpr int dragon_death15 = 7227;
constexpr int dragon_death16 = 7228;
constexpr int dragon_death17 = 7229;
constexpr int dragon_death18 = 7230;
constexpr int dragon_death19 = 7231;
constexpr int dragon_death20 = 7232;
constexpr int dragon_death21 = 7233;
constexpr int dragon_use = 7234;
constexpr int dragon_activate = 7235;
constexpr int monster_dragon = 7236;
constexpr int trigger_dragon = 7237;
constexpr int dragon_corner_touch = 7238;
constexpr int dragon_corner = 7239;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm dragon_active_wav {62331}; // "dragon/active.wav"
constexpr game::StrImm dragon_attack_wav {62332}; // "dragon/attack.wav"
constexpr game::StrImm dragon_corner_no_target_found {62344}; // "dragon_corner: no target found"
constexpr game::StrImm dragon_corner_no_targetname {62345}; // "dragon_corner: no targetname"
constexpr game::StrImm dragon_death_wav {62338}; // "dragon/death.wav"
constexpr game::StrImm dragon_pain_wav {62333}; // "dragon/pain.wav"
constexpr game::StrImm dragon_see_wav {53661}; // "dragon/see.wav"
constexpr game::StrImm dragondoor {62334}; // "dragondoor"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm error_dragon_cannot_get_to_next {62330}; // "Error: Dragon cannot get to next target!\n"
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm flymonster_in_wall_nl {56752}; // "flymonster in wall!\n"
constexpr game::StrImm monster_can_t_find_target_at {56751}; // "Monster can't find target at "
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_dragon_dead {56597}; // "monster_dragon_dead"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm progs_dragon_mdl {56457}; // "progs/dragon.mdl"
constexpr game::StrImm progs_drggib01_mdl {62335}; // "progs/drggib01.mdl"
constexpr game::StrImm progs_drggib02_mdl {62336}; // "progs/drggib02.mdl"
constexpr game::StrImm progs_drggib03_mdl {62337}; // "progs/drggib03.mdl"
constexpr game::StrImm progs_fireball_mdl {53450}; // "progs/fireball.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_dragon_active_wav {62339}; // "sound/dragon/active.wav"
constexpr game::StrImm sound_dragon_attack_wav {62340}; // "sound/dragon/attack.wav"
constexpr game::StrImm sound_dragon_death_wav {62341}; // "sound/dragon/death.wav"
constexpr game::StrImm sound_dragon_pain_wav {62342}; // "sound/dragon/pain.wav"
constexpr game::StrImm sound_dragon_see_wav {62343}; // "sound/dragon/see.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_dragon.qc:61
void dragon_stop_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_stop_attack);
	float t0;
	// if(self.dragonAttacking == FALSE)
	if (self->dragonAttacking == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// self.attack_finished = time + (random() * 2) + 4;
	t0 = qbi::random () * 2.0f;
	self.set (&qfields::attack_finished, (G->time + t0) + 4.0f);
	// self.attack_finished = self.attack_finished - skill;
	self.set (&qfields::attack_finished, self->attack_finished - G->skill);
	// self.dragonAttacking = FALSE;
	self.set (&qfields::dragonAttacking, 0.0f);
	// traceline (self.origin, self.movetarget.origin, TRUE, world);
	bi::traceline (self->origin, E (self->movetarget)->origin, G->TRUE_, G->world);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return;
		return;
	}
	// bprint("Error: Dragon cannot get to next target!\n");
	bi::bprint (qstr::error_dragon_cannot_get_to_next);
	// };
}

// rogue_dragon.qc:81
void VR_Dragon_ParryInterrupt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dragon_ParryInterrupt);
	// dragon_stop_attack();
	qc::dragon_stop_attack (self);
	// self.attack_finished = max(self.attack_finished, self.vr_parry_stagger_until);
	self.set (&qfields::attack_finished, qbi::max_ (self->attack_finished, self->vr_parry_stagger_until));
	// self.frame = $drgpan1a;
	self.set (&qfields::frame, 62.0f);
	// };
}

// rogue_dragon.qc:91
void dragon_check_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_check_attack);
	const Ent self = game::self ();
	float dot, ternary, t0;
	glm::vec3 vec, v0;
	// if(self.dragonAttacking == TRUE)
	if (self->dragonAttacking == G->TRUE_)
	{
		// return;
		return;
	}
	// if(self.th_missile == SUB_Null)
	if (self->th_missile == G->SUB_Null)
	{
		// return;
		return;
	}
	// if(self.attack_finished > time)
	if (self->attack_finished > G->time)
	{
		// return;
		return;
	}
	// if(self.enemy.health < 0)
	if (E (self->enemy)->health < 0.0f)
	{
		// self.enemy = world;
		self.set (&qfields::enemy, G->world);
	}
	// if(self.enemy.flags & FL_NOTARGET)
	if ((float)((int)E (self->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return;
		return;
	}
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// FindTarget();
		qc::FindTarget ();
		// };
		return;
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if(!visible(self.enemy)) { return; }
	t0 = qc::visible (self, self->enemy);
	if (!QI (t0))
	{
		return;
	}
	// vec = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	vec = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// dot = vec * v_forward;
	dot = qdot (vec, G->v_forward);
	// if(dot > 0.3)
	if (dot > 0.300000012f)
	{
		// traceline(self.origin, VR_AI_Origin(self.enemy), TRUE | (self.vr_ai_gate > 0 ? MOVE_PORTALS : 0), self);
		v0 = qc::VR_AI_Origin (self, self->enemy);
		if (self->vr_ai_gate > 0.0f)
		{
			ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		}
		else
		{
			ternary = 0.0f;
		}
		bi::traceline (self->origin, v0, (float)((int)G->TRUE_ | (int)ternary), G->self);
		// if(trace_fraction == 1 || (self.vr_ai_gate > 0 && trace_fraction > 0.95))
		if (G->trace_fraction == 1.0f || ((self->vr_ai_gate > 0.0f) && (G->trace_fraction > 0.949999988f)))
		{
			// dot = vlen(VR_AI_Origin(self.enemy) - self.origin);
			QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
			dot = qbi::vlen (QV (OFS_RETURN) - self->origin);
			// if(dot < 350 && self.vr_ai_gate <= 0)
			if (dot < 350.0f && self->vr_ai_gate <= 0.0f)
			{
				// self.dragonAttacking = TRUE;
				self.set (&qfields::dragonAttacking, G->TRUE_);
				// self.think = dragon_melee1;
				self.set (&qfields::think, G->dragon_melee1);
				// return;
				return;
			}
			// self.dragonAttacking = TRUE;
			self.set (&qfields::dragonAttacking, G->TRUE_);
			// self.think = self.th_missile;
			self.set (&qfields::think, self->th_missile);
		}
		// };
	}
}

// rogue_dragon.qc:144
void dragon_move (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_move);
	const Ent self = game::self ();
	float leftTurn, rightTurn, turnOffset, t2;
	int oldEnemy;
	glm::vec3 moveDir, moveAngles;
	// if(self.vr_parry_stagger_until > time)
	if (self->vr_parry_stagger_until > G->time)
	{
		// VR_Parry_Hold(self);
		qc::VR_Parry_Hold (G->self);
		// return;
		return;
	}
	// if(self.health < 1)
	if (self->health < 1.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(self.dragonAttacking == FALSE) // && self.dragonInTransit == FALSE)
	if (self->dragonAttacking == G->cVR_OffHand)
	{
		// dragon_check_attack();
		qc::dragon_check_attack ();
	}
	// oldEnemy = self.enemy;
	oldEnemy = self->enemy.ofs ();
	// if(self.dragonAttacking == FALSE)
	if (self->dragonAttacking == G->cVR_OffHand)
	{
		// moveDir = self.movetarget.origin - self.origin;
		moveDir = E (self->movetarget)->origin - self->origin;
		// moveAngles = vectoangles (moveDir);
		moveAngles = bi::vectoangles (moveDir);
		// self.enemy = self.movetarget;
		self.set (&qfields::enemy, self->movetarget);
		// else
		// moveDir = self.enemy.origin - self.origin;
	}
	else
	{
		moveDir = E (self->enemy)->origin - self->origin;
		// moveAngles = vectoangles (moveDir);
		moveAngles = bi::vectoangles (moveDir);
		// turnOffset = self.angles_y - moveAngles_y;
	}
	turnOffset = self->angles.y - moveAngles.y;
	// if(turnOffset != 0)
	if (turnOffset != 0.0f)
	{
		// turnOffset = 180 - self.angles_y;
		turnOffset = 180.0f - self->angles.y;
		// leftTurn = anglemod (moveAngles_y + turnOffset) - 180;
		leftTurn = bi::anglemod (moveAngles.y + turnOffset) - 180.0f;
		// rightTurn = 180 - anglemod (moveAngles_y + turnOffset);
		rightTurn = 180.0f - bi::anglemod (moveAngles.y + turnOffset);
		// if(leftTurn < 0)
		if (leftTurn < 0.0f)
		{
			// leftTurn = 360;
			leftTurn = 360.0f;
			// else if(rightTurn < 0)
		}
		else if (rightTurn < 0.0f)
		{
			// rightTurn = 360;
			rightTurn = 360.0f;
		}
		// self.yaw_speed = 10;
		self.set (&qfields::yaw_speed, 10.0f);
		// if(rightTurn < 180)
		if (rightTurn < 180.0f)
		{
			// if(self.yaw_speed < rightTurn)
			if (self->yaw_speed < rightTurn)
			{
				// self.angles_y = self.angles_y - self.yaw_speed;
				t2 = self->angles.y - self->yaw_speed;
				QSETF (G->self, fld::angles_y, 379539, t2);
				// else
				// self.angles_y = moveAngles_y;
			}
			else
			{
				QSETF (G->self, fld::angles_y, 379542, moveAngles.y);
				// if(rightTurn > 5)
			}
			if (rightTurn > 5.0f)
			{
				// self.angles_z = self.angles_z + 5;
				QSETF (G->self, fld::angles_z, 379548, self->angles.z + 5.0f);
				// if(self.angles_z > 30)
				if (self->angles.z > 30.0f)
				{
					// self.angles_z = 30;
					QSETF (G->self, fld::angles_z, 379553, 30.0f);
				}
				// turnOffset = rightTurn;
			}
			turnOffset = rightTurn;
			// else
			// if(self.yaw_speed < rightTurn)
		}
		else
		{
			if (self->yaw_speed < rightTurn)
			{
				// self.angles_y = self.angles_y + self.yaw_speed;
				t2 = self->angles.y + self->yaw_speed;
				QSETF (G->self, fld::angles_y, 379563, t2);
				// else
				// self.angles_y = moveAngles_y;
			}
			else
			{
				QSETF (G->self, fld::angles_y, 379566, moveAngles.y);
				// if(leftTurn > 5)
			}
			if (leftTurn > 5.0f)
			{
				// self.angles_z = self.angles_z - 5;
				QSETF (G->self, fld::angles_z, 379572, self->angles.z - 5.0f);
				// if(self.angles_z < -30)
				if (self->angles.z < -30.0f)
				{
					// self.angles_z = -30;
					QSETF (G->self, fld::angles_z, 379577, -30.0f);
				}
				// turnOffset = leftTurn;
			}
			turnOffset = leftTurn;
			// else if(self.angles_z != 0)
		}
	}
	else if (self->angles.z != 0.0f)
	{
		// if(self.angles_z < -5)
		if (self->angles.z < -5.0f)
		{
			// self.angles_z = self.angles_z + 5;
			QSETF (G->self, fld::angles_z, 379589, self->angles.z + 5.0f);
			// else if(self.angles_z < 5)
		}
		else if (self->angles.z < 5.0f)
		{
			// self.angles_z = 0;
			QSETF (G->self, fld::angles_z, 379595, 0.0f);
			// else if(self.angles_z > 5)
		}
		else if (self->angles.z > 5.0f)
		{
			// self.angles_z = self.angles_z - 5;
			QSETF (G->self, fld::angles_z, 379603, self->angles.z - 5.0f);
		}
		// if(moveDir_z > 5)
	}
	if (moveDir.z > 5.0f)
	{
		// setorigin(self, self.origin + '0 0 5');
		bi::setorigin (G->self, self->origin + glm::vec3 (0.0f, 0.0f, 5.0f));
		// else if(moveDir_z < -5)
	}
	else if (moveDir.z < -5.0f)
	{
		// setorigin(self, self.origin - '0 0 5');
		bi::setorigin (G->self, self->origin - glm::vec3 (0.0f, 0.0f, 5.0f));
	}
	// moveAngles = self.origin;
	moveAngles = self->origin;
	// walkmove(self.angles_y, dist);
	bi::walkmove (self->angles.y, dist);
	// if(moveAngles == self.origin)
	if (qveq (moveAngles, self->origin))
	{
		// movetogoal (dist);
		bi::movetogoal (dist);
	}
	// self.enemy = oldEnemy;
	self.set (&qfields::enemy, Ent (oldEnemy));
	// };
}

// rogue_dragon.qc:250
void dragon_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_stand1);
	// void() dragon_stand1 = [ $drgfly01, dragon_walk1 ]
	game::self ().state (1.0f, G->dragon_walk1);
	// };
}

// rogue_dragon.qc:257
void dragon_atk_a1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_a1);
	// void() dragon_atk_a1=[$drgfix1a, dragon_atk_a2 ]
	game::self ().state (43.0f, G->dragon_atk_a2);
	// { dragon_move(17); };
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:259
void dragon_atk_a2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_a2);
	// void() dragon_atk_a2=[$drgfix1b, dragon_atk_a3 ]
	game::self ().state (44.0f, G->dragon_atk_a3);
	// { dragon_move(17);dragon_fireball();};
	qc::dragon_move (17.0f);
	qc::dragon_fireball (game::self ());
}

// rogue_dragon.qc:261
void dragon_atk_a3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_a3);
	// void() dragon_atk_a3=[$drgfix1c, dragon_walk5 ]
	game::self ().state (45.0f, G->dragon_walk5);
	// { dragon_move(17);dragon_stop_attack();};
	qc::dragon_move (17.0f);
	qc::dragon_stop_attack (game::self ());
}

// rogue_dragon.qc:266
void dragon_atk_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_b1);
	// void() dragon_atk_b1=[$drgfix2a, dragon_atk_b2 ]
	game::self ().state (46.0f, G->dragon_atk_b2);
	// { dragon_move(17); };
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:268
void dragon_atk_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_b2);
	// void() dragon_atk_b2=[$drgfix2b, dragon_atk_b3 ]
	game::self ().state (47.0f, G->dragon_atk_b3);
	// { dragon_move(17);dragon_fireball();};
	qc::dragon_move (17.0f);
	qc::dragon_fireball (game::self ());
}

// rogue_dragon.qc:270
void dragon_atk_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_b3);
	// void() dragon_atk_b3=[$drgfix2c, dragon_walk7 ]
	game::self ().state (48.0f, G->dragon_walk7);
	// { dragon_move(17);dragon_stop_attack();};
	qc::dragon_move (17.0f);
	qc::dragon_stop_attack (game::self ());
}

// rogue_dragon.qc:275
void dragon_atk_c1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_c1);
	// void() dragon_atk_c1=[$drgfix3a, dragon_atk_c2 ]
	game::self ().state (49.0f, G->dragon_atk_c2);
	// {dragon_move(17); };
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:277
void dragon_atk_c2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_c2);
	// void() dragon_atk_c2=[$drgfix3b, dragon_atk_c3 ]
	game::self ().state (50.0f, G->dragon_atk_c3);
	// { dragon_move(17);dragon_fireball();};
	qc::dragon_move (17.0f);
	qc::dragon_fireball (game::self ());
}

// rogue_dragon.qc:279
void dragon_atk_c3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_c3);
	// void() dragon_atk_c3=[$drgfix3c, dragon_walk9 ]
	game::self ().state (51.0f, G->dragon_walk9);
	// { dragon_move(17);dragon_stop_attack();};
	qc::dragon_move (17.0f);
	qc::dragon_stop_attack (game::self ());
}

// rogue_dragon.qc:284
void dragon_atk_d1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_d1);
	// void() dragon_atk_d1=[$drgfix4a, dragon_atk_d2 ]
	game::self ().state (52.0f, G->dragon_atk_d2);
	// { dragon_move(17); };
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:286
void dragon_atk_d2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_d2);
	// void() dragon_atk_d2=[$drgfix4b, dragon_atk_d3 ]
	game::self ().state (53.0f, G->dragon_atk_d3);
	// { dragon_move(17);dragon_fireball();};
	qc::dragon_move (17.0f);
	qc::dragon_fireball (game::self ());
}

// rogue_dragon.qc:288
void dragon_atk_d3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_d3);
	// void() dragon_atk_d3=[$drgfix4c, dragon_walk11 ]
	game::self ().state (54.0f, G->dragon_walk11);
	// { dragon_move(17);dragon_stop_attack();};
	qc::dragon_move (17.0f);
	qc::dragon_stop_attack (game::self ());
}

// rogue_dragon.qc:293
void dragon_atk_e1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_e1);
	// void() dragon_atk_e1=[$drgfix5a, dragon_atk_e2 ]
	game::self ().state (55.0f, G->dragon_atk_e2);
	// { dragon_move(17); };
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:295
void dragon_atk_e2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_e2);
	// void() dragon_atk_e2=[$drgfix5b, dragon_atk_e3 ]
	game::self ().state (56.0f, G->dragon_atk_e3);
	// { dragon_move(17);dragon_fireball();};
	qc::dragon_move (17.0f);
	qc::dragon_fireball (game::self ());
}

// rogue_dragon.qc:297
void dragon_atk_e3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_e3);
	// void() dragon_atk_e3=[$drgfix5c, dragon_walk13 ]
	game::self ().state (57.0f, G->dragon_walk13);
	// { dragon_move(17);dragon_stop_attack();};
	qc::dragon_move (17.0f);
	qc::dragon_stop_attack (game::self ());
}

// rogue_dragon.qc:302
void dragon_atk_f1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_f1);
	// void() dragon_atk_f1=[$drgfix6a, dragon_atk_f2 ]
	game::self ().state (58.0f, G->dragon_atk_f2);
	// {dragon_move(17); };
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:304
void dragon_atk_f2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_f2);
	// void() dragon_atk_f2=[$drgfix6b, dragon_atk_f3 ]
	game::self ().state (59.0f, G->dragon_atk_f3);
	// { dragon_move(17);dragon_fireball();};
	qc::dragon_move (17.0f);
	qc::dragon_fireball (game::self ());
}

// rogue_dragon.qc:306
void dragon_atk_f3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_f3);
	// void() dragon_atk_f3=[$drgfix6c, dragon_atk_f4 ]
	game::self ().state (60.0f, G->dragon_atk_f4);
	// { dragon_move(17); };
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:308
void dragon_atk_f4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_atk_f4);
	// void() dragon_atk_f4=[$drgfix6c, dragon_walk3 ]
	game::self ().state (60.0f, G->dragon_walk3);
	// { dragon_move(17);dragon_stop_attack();};
	qc::dragon_move (17.0f);
	qc::dragon_stop_attack (game::self ());
}

// rogue_dragon.qc:314
void dragon_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk1);
	const Ent self = game::self ();
	float t0;
	// void() dragon_walk1 =[ $drgfly01, dragon_walk2 ]
	self.state (1.0f, G->dragon_walk2);
	// if(self.dragonAttacking)
	if (self->dragonAttacking != 0.0f)
	{
		// dragon_stop_attack();
		qc::dragon_stop_attack (self);
	}
	// self.th_missile=dragon_atk_a1;
	self.set (&qfields::th_missile, G->dragon_atk_a1);
	// self.dragonPainSequence = 1;
	self.set (&qfields::dragonPainSequence, 1.0f);
	// dragon_move(17);
	qc::dragon_move (17.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (QI (t0))
	{
		// sound(self, CHAN_VOICE, "dragon/active.wav", 0.6, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dragon_active_wav, 0.600000024f, G->VR_ATT_DAGGER_);
	}
	// };
}

// rogue_dragon.qc:325
void dragon_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk2);
	const Ent self = game::self ();
	// void() dragon_walk2 =[ $drgfly02, dragon_walk3 ]
	self.state (2.0f, G->dragon_walk3);
	// { self.th_missile=SUB_Null; dragon_move(17);};
	self.set (&qfields::th_missile, G->SUB_Null);
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:327
void dragon_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk3);
	const Ent self = game::self ();
	// void() dragon_walk3 =[ $drgfly03, dragon_walk4 ]
	self.state (3.0f, G->dragon_walk4);
	// self.th_missile=dragon_atk_b1; dragon_move(17);
	self.set (&qfields::th_missile, G->dragon_atk_b1);
	qc::dragon_move (17.0f);
	// self.dragonPainSequence=2;
	self.set (&qfields::dragonPainSequence, 2.0f);
	// };
}

// rogue_dragon.qc:332
void dragon_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk4);
	const Ent self = game::self ();
	// void() dragon_walk4 =[ $drgfly04, dragon_walk5 ]
	self.state (4.0f, G->dragon_walk5);
	// { self.th_missile=SUB_Null; dragon_move(17);};
	self.set (&qfields::th_missile, G->SUB_Null);
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:334
void dragon_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk5);
	const Ent self = game::self ();
	// void() dragon_walk5 =[ $drgfly05, dragon_walk6 ]
	self.state (5.0f, G->dragon_walk6);
	// self.th_missile=dragon_atk_c1; dragon_move(17);
	self.set (&qfields::th_missile, G->dragon_atk_c1);
	qc::dragon_move (17.0f);
	// self.dragonPainSequence=3;
	self.set (&qfields::dragonPainSequence, 3.0f);
	// };
}

// rogue_dragon.qc:339
void dragon_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk6);
	const Ent self = game::self ();
	// void() dragon_walk6 =[ $drgfly06, dragon_walk7 ]
	self.state (6.0f, G->dragon_walk7);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	self.set (&qfields::th_missile, G->SUB_Null);
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:341
void dragon_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk7);
	const Ent self = game::self ();
	// void() dragon_walk7 =[ $drgfly07, dragon_walk8 ]
	self.state (7.0f, G->dragon_walk8);
	// self.th_missile=dragon_atk_d1; dragon_move(17);
	self.set (&qfields::th_missile, G->dragon_atk_d1);
	qc::dragon_move (17.0f);
	// self.dragonPainSequence=4;
	self.set (&qfields::dragonPainSequence, 4.0f);
	// };
}

// rogue_dragon.qc:346
void dragon_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk8);
	const Ent self = game::self ();
	// void() dragon_walk8 =[ $drgfly08, dragon_walk9 ]
	self.state (8.0f, G->dragon_walk9);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	self.set (&qfields::th_missile, G->SUB_Null);
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:348
void dragon_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk9);
	const Ent self = game::self ();
	// void() dragon_walk9 =[ $drgfly09, dragon_walk10 ]
	self.state (9.0f, G->dragon_walk10);
	// self.th_missile=dragon_atk_e1; dragon_move(17);
	self.set (&qfields::th_missile, G->dragon_atk_e1);
	qc::dragon_move (17.0f);
	// self.dragonPainSequence=5;
	self.set (&qfields::dragonPainSequence, 5.0f);
	// };
}

// rogue_dragon.qc:353
void dragon_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk10);
	const Ent self = game::self ();
	// void() dragon_walk10 =[ $drgfly10, dragon_walk11 ]
	self.state (10.0f, G->dragon_walk11);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	self.set (&qfields::th_missile, G->SUB_Null);
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:355
void dragon_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk11);
	const Ent self = game::self ();
	// void() dragon_walk11 =[ $drgfly11, dragon_walk12 ]
	self.state (11.0f, G->dragon_walk12);
	// self.th_missile=dragon_atk_f1; dragon_move(17);
	self.set (&qfields::th_missile, G->dragon_atk_f1);
	qc::dragon_move (17.0f);
	// self.dragonPainSequence=6;
	self.set (&qfields::dragonPainSequence, 6.0f);
	// };
}

// rogue_dragon.qc:360
void dragon_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk12);
	const Ent self = game::self ();
	// void() dragon_walk12 =[ $drgfly12, dragon_walk13 ]
	self.state (12.0f, G->dragon_walk13);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	self.set (&qfields::th_missile, G->SUB_Null);
	qc::dragon_move (17.0f);
}

// rogue_dragon.qc:362
void dragon_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_walk13);
	const Ent self = game::self ();
	// void() dragon_walk13 =[ $drgfly13, dragon_walk1 ]
	self.state (13.0f, G->dragon_walk1);
	// { self.th_missile=SUB_Null; dragon_move(17); self.dragonPainSequence=1;};
	self.set (&qfields::th_missile, G->SUB_Null);
	qc::dragon_move (17.0f);
	self.set (&qfields::dragonPainSequence, 1.0f);
}

// rogue_dragon.qc:370
void FireballTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FireballTouch);
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(self.owner.classname == "monster_dragon")
	if (QCPP_SEQ (E (E (G->self)->owner)->classname, qstr::monster_dragon))
	{
		// T_RadiusDamage(self, self.owner, 90, self.owner);
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 90.0f, Ent (QI (E (G->self)->owner.bits ())));
		// else
		// T_RadiusDamage(self, self.owner, 30, world);
	}
	else
	{
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 30.0f, G->world);
		// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	}
	qc::sound (G->self, G->TRUE_, qstr::weapons_r_exp3_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// WriteByte(MSG_BROADCAST, 228);  // 247
	qc::WriteByte (to::everyoneLossy (), 228.0f);
	// WriteByte(MSG_BROADCAST, 5);
	qc::WriteByte (to::everyoneLossy (), 5.0f);
	// remove(self);
	bi::remove (G->self);
	// };
}

// rogue_dragon.qc:391
Ent launch_fireball (Ent self, glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::launch_fireball);
	float fireSpeed, t0;
	int fireball;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// fireball = spawn();
	fireball = bi::spawn ().ofs ();
	// fireball.owner = self;
	Ent (fireball).set (&qfields::owner, self);
	// VR_AI_Tag(fireball);
	qc::VR_AI_Tag (self, Ent (fireball));
	// fireball.movetype = MOVETYPE_FLYMISSILE;
	Ent (fireball).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// fireball.solid = SOLID_BBOX;
	Ent (fireball).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// fireball.classname = "fireball";
	Ent (fireball).set (&qfields::classname, qstr::fireball);
	// setmodel(fireball, "progs/fireball.mdl");
	bi::setmodel (Ent (fireball), qstr::progs_fireball_mdl);
	// setorigin(fireball, org);
	bi::setorigin (Ent (fireball), org);
	// setsize(fireball, '0 0 0', '0 0 0');
	bi::setsize (Ent (fireball), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// fireSpeed = random() * 300 + 900;
	t0 = qbi::random () * 300.0f;
	fireSpeed = t0 + 900.0f;
	// fireball.velocity = dir * fireSpeed;
	Ent (fireball).set (&qfields::velocity, dir * fireSpeed);
	// fireball.avelocity = '0 0 300';
	Ent (fireball).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 300.0f));
	// fireball.angles = vectoangles(fireball.velocity);
	Ent (fireball).set (&qfields::angles, bi::vectoangles (E (fireball)->velocity));
	// fireball.enemy = self.enemy;
	Ent (fireball).set (&qfields::enemy, self->enemy);
	// fireball.touch = FireballTouch;
	Ent (fireball).set (&qfields::touch, G->FireballTouch);
	// fireball.nextthink = time + 6;
	Ent (fireball).set (&qfields::nextthink, G->time + 6.0f);
	// fireball.think = SUB_Remove;
	Ent (fireball).set (&qfields::think, G->SUB_Remove);
	// return fireball;
	return Ent (fireball);
}

// rogue_dragon.qc:423
void dragon_fireball (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_fireball);
	float fireCount, distortion, fireType, t0;
	glm::vec3 org, dir, v0;
	// sound(self, CHAN_VOICE, "dragon/attack.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::dragon_attack_wav, 1.0f, G->TRUE_);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// org = self.origin + v_forward*112 + v_up*32;
	v0 = self->origin + (G->v_forward * 112.0f);
	org = v0 + (G->v_up * 32.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		return;
	}
	// if(random() > 0.66)
	t0 = qbi::random () > 0.660000026f;
	if (QI (t0))
	{
		// fireCount = 1;
		fireCount = 1.0f;
		// if(skill > 1)
		if (G->skill > 1.0f)
		{
			// fireCount = 2;
			fireCount = 2.0f;
		}
		// fireType = FIRE_PLASMA;
		fireType = G->TRUE_;
		// else
		// fireType = FIRE_FIREBALL;
	}
	else
	{
		fireType = G->VR_ATT_DAGGER_;
		// fireCount = random() * skill;            // easy 0, med 0-1, hard 0-2
		F (OFS_RETURN) = qbi::random ();
		fireCount = F (OFS_RETURN) * G->skill;
		// fireCount = rint (fireCount) + 1;
		fireCount = qbi::rint (fireCount) + 1.0f;
		// while (fireCount > 0)
	}
	for (;;)
	{
		frame.loop ();
		if (!(fireCount > 0.0f))
			break;
		// distortion = (random() - 0.5) * 0.25;
		t0 = qbi::random () - 0.5f;
		distortion = t0 * 0.25f;
		// dir = normalize(VR_AI_Origin(self.enemy) - org);
		dir = qbi::normalize (qc::VR_AI_Origin (self, self->enemy) - org);
		// makevectors(dir);
		bi::makevectors (dir);
		// dir = dir + v_right * distortion;
		dir = dir + (G->v_right * distortion);
		// if(fireType == FIRE_FIREBALL)
		if (fireType == G->VR_ATT_DAGGER_)
		{
			// launch_fireball(org, dir);
			qc::launch_fireball (self, org, dir);
			// else
			// launch_plasma(org, dir);
		}
		else
		{
			qc::launch_plasma (self, org, dir);
			// fireCount = fireCount - 1;
		}
		fireCount = fireCount - 1.0f;
	}
	// }
	// };
}

// rogue_dragon.qc:471
void dragon_tail_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_tail_touch);
	float tailDamage, t0;
	glm::vec3 delta;
	// if(self.vr_parry_stagger_until > time)
	if (E (G->self)->vr_parry_stagger_until > G->time)
	{
		// return;
		return;
	}
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// ai_charge(10);
	qc::ai_charge (game::self (), 10.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// tailDamage = vlen(delta);
	tailDamage = qbi::vlen (delta);
	// if(!VR_MeleeBlow_Radius(vlen(delta), 150))
	t0 = qc::VR_MeleeBlow_Radius (game::self (), qbi::vlen (delta), 150.0f);
	if (!QI (t0))
	{
		// return; // QVR: (all round, no arc; its reach for the parry: fight.qc VR_MeleeBlow_Radius)
		return;
	}
	// tailDamage = (random() * 30) + 30;
	t0 = qbi::random () * 30.0f;
	tailDamage = t0 + 30.0f;
	// T_Damage(self.enemy, self, self, tailDamage);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, tailDamage);
	// };
}

// rogue_dragon.qc:496
void dragon_tail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_tail);
	float dist, t0;
	glm::vec3 dir;
	// if(self.vr_parry_stagger_until > time)
	if (E (G->self)->vr_parry_stagger_until > G->time)
	{
		// return;
		return;
	}
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// dragon_move(10);
	qc::dragon_move (10.0f);
	// dir = self.enemy.origin - self.origin;
	dir = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// dist = vlen(dir);
	dist = qbi::vlen (dir);
	// if(VR_MeleeBlow_Radius(dist, 250)) // QVR: (all round, no arc; its reach for the parry)
	t0 = qc::VR_MeleeBlow_Radius (game::self (), dist, 250.0f) != 0.0f;
	if (QI (t0))
	{
		// T_Damage(self.enemy, self, self, 30);
		qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, 30.0f);
		// if(self.vr_parry_stagger_until > time)
		if (E (G->self)->vr_parry_stagger_until > G->time)
		{
			// return; // the parry owns push and recovery; no tail launch or second scheduler reset
			return;
		}
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// self.enemy.velocity = dir * 500;
		Ent (E (G->self)->enemy).set (&qfields::velocity, dir * 500.0f);
		// self.enemy.velocity_z = 350;
		QSETF (E (G->self)->enemy, fld::velocity_z, 380064, 350.0f);
	}
	// dragon_stop_attack();
	qc::dragon_stop_attack (game::self ());
	// };
}

// rogue_dragon.qc:526
void dragon_melee1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee1);
	// void() dragon_melee1=[$drgslh01, dragon_melee2 ] { dragon_move(12);};
	game::self ().state (20.0f, G->dragon_melee2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:527
void dragon_melee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee2);
	// void() dragon_melee2=[$drgslh02, dragon_melee3 ] { dragon_move(12);};
	game::self ().state (21.0f, G->dragon_melee3);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:528
void dragon_melee3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee3);
	// void() dragon_melee3=[$drgslh03, dragon_melee4 ] { dragon_move(12);};
	game::self ().state (22.0f, G->dragon_melee4);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:529
void dragon_melee4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee4);
	// void() dragon_melee4=[$drgslh04, dragon_melee5 ] { dragon_move(12);};
	game::self ().state (23.0f, G->dragon_melee5);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:530
void dragon_melee5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee5);
	// void() dragon_melee5=[$drgslh05, dragon_melee6 ] { dragon_move(12);};
	game::self ().state (24.0f, G->dragon_melee6);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:531
void dragon_melee6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee6);
	// void() dragon_melee6=[$drgslh06, dragon_melee7 ] { dragon_move(12);};
	game::self ().state (25.0f, G->dragon_melee7);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:532
void dragon_melee7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee7);
	// void() dragon_melee7=[$drgslh07, dragon_melee8 ] { dragon_move(12);};
	game::self ().state (26.0f, G->dragon_melee8);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:533
void dragon_melee8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee8);
	// void() dragon_melee8=[$drgslh08, dragon_melee9 ] { dragon_move(12);};
	game::self ().state (27.0f, G->dragon_melee9);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:534
void dragon_melee9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee9);
	// void() dragon_melee9=[$drgslh09, dragon_melee10] { dragon_move(12);};
	game::self ().state (28.0f, G->dragon_melee10);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:535
void dragon_melee10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee10);
	// void() dragon_melee10=[$drgslh10, dragon_melee11] { dragon_tail();};
	game::self ().state (29.0f, G->dragon_melee11);
	qc::dragon_tail ();
}

// rogue_dragon.qc:536
void dragon_melee11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee11);
	// void() dragon_melee11=[$drgslh11, dragon_melee12] { dragon_move(10);};
	game::self ().state (30.0f, G->dragon_melee12);
	qc::dragon_move (10.0f);
}

// rogue_dragon.qc:537
void dragon_melee12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee12);
	// void() dragon_melee12=[$drgslh12, dragon_melee13] { dragon_move(10);};
	game::self ().state (31.0f, G->dragon_melee13);
	qc::dragon_move (10.0f);
}

// rogue_dragon.qc:538
void dragon_melee13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_melee13);
	// void() dragon_melee13=[$drgslh13, dragon_walk1 ]
	game::self ().state (32.0f, G->dragon_walk1);
	// { dragon_move(10);};
	qc::dragon_move (10.0f);
}

// rogue_dragon.qc:544
void dragon_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painA1);
	// void() dragon_painA1 = [ $drgpan1a, dragon_painA2 ] {dragon_move(12);};
	game::self ().state (62.0f, G->dragon_painA2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:545
void dragon_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painA2);
	// void() dragon_painA2 = [ $drgpan1b, dragon_painA3 ] {dragon_move(12);};
	game::self ().state (63.0f, G->dragon_painA3);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:546
void dragon_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painA3);
	// void() dragon_painA3 = [ $drgpan1c, dragon_walk5 ] {dragon_move(12);};
	game::self ().state (64.0f, G->dragon_walk5);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:548
void dragon_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painB1);
	// void() dragon_painB1 = [ $drgpan2a, dragon_painB2 ] {dragon_move(12);};
	game::self ().state (65.0f, G->dragon_painB2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:549
void dragon_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painB2);
	// void() dragon_painB2 = [ $drgpan2b, dragon_painB3 ] {dragon_move(12);};
	game::self ().state (66.0f, G->dragon_painB3);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:550
void dragon_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painB3);
	// void() dragon_painB3 = [ $drgpan2c, dragon_walk7 ] {dragon_move(12);};
	game::self ().state (67.0f, G->dragon_walk7);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:552
void dragon_painC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painC1);
	// void() dragon_painC1 = [ $drgpan3a, dragon_painC2 ] {dragon_move(12);};
	game::self ().state (68.0f, G->dragon_painC2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:553
void dragon_painC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painC2);
	// void() dragon_painC2 = [ $drgpan3b, dragon_painC3 ] {dragon_move(12);};
	game::self ().state (69.0f, G->dragon_painC3);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:554
void dragon_painC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painC3);
	// void() dragon_painC3 = [ $drgpan3c, dragon_walk9 ] {dragon_move(12);};
	game::self ().state (70.0f, G->dragon_walk9);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:556
void dragon_painD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painD1);
	// void() dragon_painD1 = [ $drgpan4a, dragon_painD2 ] {dragon_move(12);};
	game::self ().state (71.0f, G->dragon_painD2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:557
void dragon_painD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painD2);
	// void() dragon_painD2 = [ $drgpan4b, dragon_painD3 ] {dragon_move(12);};
	game::self ().state (72.0f, G->dragon_painD3);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:558
void dragon_painD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painD3);
	// void() dragon_painD3 = [ $drgpan4c, dragon_walk11 ] {dragon_move(12);};
	game::self ().state (73.0f, G->dragon_walk11);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:560
void dragon_painE1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painE1);
	// void() dragon_painE1 = [ $drgpan5a, dragon_painE2 ] {dragon_move(12);};
	game::self ().state (74.0f, G->dragon_painE2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:561
void dragon_painE2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painE2);
	// void() dragon_painE2 = [ $drgpan5b, dragon_painE3 ] {dragon_move(12);};
	game::self ().state (75.0f, G->dragon_painE3);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:562
void dragon_painE3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painE3);
	// void() dragon_painE3 = [ $drgpan5c, dragon_walk13 ] {dragon_move(12);};
	game::self ().state (76.0f, G->dragon_walk13);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:564
void dragon_painF1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painF1);
	// void() dragon_painF1 = [ $drgpan6a, dragon_painF2 ] {dragon_move(12);};
	game::self ().state (77.0f, G->dragon_painF2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:565
void dragon_painF2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painF2);
	// void() dragon_painF2 = [ $drgpan6b, dragon_painF3 ] {dragon_move(12);};
	game::self ().state (78.0f, G->dragon_painF3);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:566
void dragon_painF3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_painF3);
	// void() dragon_painF3 = [ $drgpan6c, dragon_walk2 ] {dragon_move(12);};
	game::self ().state (79.0f, G->dragon_walk2);
	qc::dragon_move (12.0f);
}

// rogue_dragon.qc:569
void dragon_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_pain);
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random ();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// dragon_stop_attack();
		qc::dragon_stop_attack (self);
		// sound(self, CHAN_VOICE, "dragon/pain.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::dragon_pain_wav, 1.0f, G->TRUE_);
		// self.pain_finished = time + 2;
		self.set (&qfields::pain_finished, G->time + 2.0f);
		// if(self.dragonPainSequence == 1)
		if (self->dragonPainSequence == 1.0f)
		{
			// self.think = dragon_painA1;
			self.set (&qfields::think, G->dragon_painA1);
			// };
			return;
		}
		// else if(self.dragonPainSequence == 2)
		if (self->dragonPainSequence == 2.0f)
		{
			// self.think = dragon_painF1;
			self.set (&qfields::think, G->dragon_painF1);
			// };
			return;
		}
		// else if(self.dragonPainSequence == 3)
		if (self->dragonPainSequence == 3.0f)
		{
			// self.think = dragon_painE1;
			self.set (&qfields::think, G->dragon_painE1);
			// };
			return;
		}
		// else if(self.dragonPainSequence == 4)
		if (self->dragonPainSequence == 4.0f)
		{
			// self.think = dragon_painD1;
			self.set (&qfields::think, G->dragon_painD1);
			// };
			return;
		}
		// else if(self.dragonPainSequence == 5)
		if (self->dragonPainSequence == 5.0f)
		{
			// self.think = dragon_painC1;
			self.set (&qfields::think, G->dragon_painC1);
			// };
			return;
		}
		// else if(self.dragonPainSequence == 6)
		if (self->dragonPainSequence == 6.0f)
		{
			// self.think = dragon_painB1;
			self.set (&qfields::think, G->dragon_painB1);
		}
		// };
	}
}

// rogue_dragon.qc:603
void dragon_boom2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_boom2);
	const Ent self = game::self ();
	// self.velocity = self.dragonLastVelocity;
	self.set (&qfields::velocity, self->dragonLastVelocity);
	// ViolentDeath(15);
	qc::ViolentDeath (self, 15.0f);
	// self.target = "dragondoor";
	self.set (&qfields::target, qstr::dragondoor);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// rogue_dragon.qc:612
void dragon_boom1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_boom1);
	// if(self.dragonDeathState > DDIE_STOPPED)
	if (self->dragonDeathState > G->VR_ATT_DAGGER_)
	{
		// return;
		return;
	}
	// self.dragonDeathState = DDIE_EXPLODED;
	self.set (&qfields::dragonDeathState, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ThrowGib("progs/drggib01.mdl", -100);
	qc::ThrowGib (self, qstr::progs_drggib01_mdl, -100.0f);
	// ThrowGib("progs/drggib02.mdl", -100);
	qc::ThrowGib (self, qstr::progs_drggib02_mdl, -100.0f);
	// ThrowGib("progs/drggib03.mdl", -100);
	qc::ThrowGib (self, qstr::progs_drggib03_mdl, -100.0f);
	// sound(self, CHAN_BODY, "player/tornoff2.wav", 1, ATTN_NONE);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_tornoff2_wav, 1.0f, G->cVR_OffHand);
	// self.think = dragon_boom2;
	self.set (&qfields::think, G->dragon_boom2);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_dragon.qc:627
void dragon_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_explode);
	// if(self.dragonDeathState > DDIE_FALLING)
	if (self->dragonDeathState > G->TRUE_)
	{
		// return;
		return;
	}
	// if(vlen(self.velocity) < 100 || self.flags & FL_INWATER)
	if (qbi::vlen (self->velocity) < 100.0f || (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
	{
		// self.dragonDeathState = DDIE_STOPPED;
		self.set (&qfields::dragonDeathState, G->VR_ATT_DAGGER_);
		// dragon_boom1();
		qc::dragon_boom1 (self);
		// };
		return;
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.velocity = self.velocity - 40 * v_up;
	self.set (&qfields::velocity, self->velocity - (40.0f * G->v_up));
	// self.dragonLastVelocity = self.velocity;
	self.set (&qfields::dragonLastVelocity, self->velocity);
	// };
}

// rogue_dragon.qc:646
void dragon_squish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_squish);
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// self.classname = "monster_dragon_dead";
		game::self ().set (&qfields::classname, qstr::monster_dragon_dead);
		// T_Damage(other, self, self, 200);
		qc::T_Damage (G->other, G->self, G->self, 200.0f);
	}
	// if(other == world)
	if (G->other == G->world)
	{
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// dragon_explode();
		qc::dragon_explode (game::self ());
	}
	// };
}

// rogue_dragon.qc:659
void dragon_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death1);
	float t0;
	// void() dragon_death1 = [ $drgdth01, dragon_death2 ]
	self.state (80.0f, G->dragon_death2);
	// if(self.dragonDeathState > 0)
	if (self->dragonDeathState > 0.0f)
	{
		// return;
		return;
	}
	// self.dragonDeathState = DDIE_FALLING;
	self.set (&qfields::dragonDeathState, G->TRUE_);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.velocity = 300 * v_forward - 40 * v_up;
	self.set (&qfields::velocity, (300.0f * G->v_forward) - (40.0f * G->v_up));
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.touch = dragon_squish;
	self.set (&qfields::touch, G->dragon_squish);
	// sound(self, CHAN_VOICE, "dragon/death.wav", 1, ATTN_NONE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::dragon_death_wav, 1.0f, G->cVR_OffHand);
	// self.dragonAttacking = FALSE;
	self.set (&qfields::dragonAttacking, 0.0f);
	// };
}

// rogue_dragon.qc:676
void dragon_death2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death2);
	// void() dragon_death2 = [ $drgdth02, dragon_death3 ] {dragon_explode();};
	self.state (81.0f, G->dragon_death3);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:677
void dragon_death3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death3);
	// void() dragon_death3 = [ $drgdth03, dragon_death4 ] {dragon_explode();};
	self.state (82.0f, G->dragon_death4);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:678
void dragon_death4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death4);
	// void() dragon_death4 = [ $drgdth04, dragon_death5 ] {dragon_explode();};
	self.state (83.0f, G->dragon_death5);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:679
void dragon_death5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death5);
	// void() dragon_death5 = [ $drgdth05, dragon_death6 ] {dragon_explode();};
	self.state (84.0f, G->dragon_death6);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:680
void dragon_death6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death6);
	// void() dragon_death6 = [ $drgdth06, dragon_death7 ] {dragon_explode();};
	self.state (85.0f, G->dragon_death7);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:681
void dragon_death7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death7);
	// void() dragon_death7 = [ $drgdth07, dragon_death8 ] {dragon_explode();};
	self.state (86.0f, G->dragon_death8);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:682
void dragon_death8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death8);
	// void() dragon_death8 = [ $drgdth08, dragon_death9 ] {dragon_explode();};
	self.state (87.0f, G->dragon_death9);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:683
void dragon_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death9);
	// void() dragon_death9 = [ $drgdth09, dragon_death10 ] {dragon_explode();};
	self.state (88.0f, G->dragon_death10);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:684
void dragon_death10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death10);
	// void() dragon_death10 = [ $drgdth10, dragon_death11 ] {dragon_explode();};
	self.state (89.0f, G->dragon_death11);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:685
void dragon_death11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death11);
	// void() dragon_death11 = [ $drgdth11, dragon_death12 ] {dragon_explode();};
	self.state (90.0f, G->dragon_death12);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:686
void dragon_death12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death12);
	// void() dragon_death12 = [ $drgdth12, dragon_death13 ] {dragon_explode();};
	self.state (91.0f, G->dragon_death13);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:687
void dragon_death13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death13);
	// void() dragon_death13 = [ $drgdth13, dragon_death14 ] {dragon_explode();};
	self.state (92.0f, G->dragon_death14);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:688
void dragon_death14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death14);
	// void() dragon_death14 = [ $drgdth14, dragon_death15 ] {dragon_explode();};
	self.state (93.0f, G->dragon_death15);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:689
void dragon_death15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death15);
	// void() dragon_death15 = [ $drgdth15, dragon_death16 ] {dragon_explode();};
	self.state (94.0f, G->dragon_death16);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:690
void dragon_death16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death16);
	// void() dragon_death16 = [ $drgdth16, dragon_death17 ] {dragon_explode();};
	self.state (95.0f, G->dragon_death17);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:691
void dragon_death17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death17);
	// void() dragon_death17 = [ $drgdth17, dragon_death18 ] {dragon_explode();};
	self.state (96.0f, G->dragon_death18);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:692
void dragon_death18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death18);
	// void() dragon_death18 = [ $drgdth18, dragon_death19 ] {dragon_explode();};
	self.state (97.0f, G->dragon_death19);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:693
void dragon_death19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death19);
	// void() dragon_death19 = [ $drgdth19, dragon_death20 ] {dragon_explode();};
	self.state (98.0f, G->dragon_death20);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:694
void dragon_death20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death20);
	// void() dragon_death20 = [ $drgdth20, dragon_death21 ] {dragon_explode();};
	self.state (99.0f, G->dragon_death21);
	qc::dragon_explode (self);
}

// rogue_dragon.qc:695
void dragon_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_death21);
	const Ent self = game::self ();
	// void() dragon_death21 = [ $drgdth21, dragon_death21 ]
	self.state (100.0f, G->dragon_death21);
	// ViolentDeath(39);
	qc::ViolentDeath (self, 39.0f);
	// self.target = "dragondoor";
	self.set (&qfields::target, qstr::dragondoor);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// rogue_dragon.qc:707
void dragon_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_use);
	// if(self.health < 1)
	if (self->health < 1.0f)
	{
		// self.use = SUB_Null;
		self.set (&qfields::use, G->SUB_Null);
		// return;
		return;
	}
	// self.th_stand = dragon_walk1;
	self.set (&qfields::th_stand, G->dragon_walk1);
	// self.th_walk = dragon_walk1;
	self.set (&qfields::th_walk, G->dragon_walk1);
	// self.think = dragon_walk1;
	self.set (&qfields::think, G->dragon_walk1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_dragon.qc:724
void dragon_activate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_activate);
	int t0;
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	self.set (&qfields::ideal_yaw, qdot (self->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI (self->yaw_speed))
	{
		// self.yaw_speed = 10;
		self.set (&qfields::yaw_speed, 10.0f);
	}
	// self.view_ofs = '0 0 25';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// self.flags = self.flags | FL_FLY;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// if(!walkmove(0,0))
	t0 = QI (bi::walkmove (0.0f, 0.0f));
	if (!t0)
	{
		// dprint("flymonster in wall!\n");
		bi::dprint (qstr::flymonster_in_wall_nl);
		// dprint(self.classname);
		bi::dprint (self->classname);
		// dprint(" at ");
		bi::dprint (qstr::at);
		// dprint(vtos(self.origin));
		bi::dprint (bi::vtos (self->origin));
		// dprint("\n");
		bi::dprint (qstr::nl);
	}
	// if(self.target != NULLSTR)
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		// self.movetarget = find(world, targetname, self.target);
		self.set (&qfields::movetarget, bi::find (G->world, fld::targetname, self->target));
		// self.goalentity = self.movetarget;
		self.set (&qfields::goalentity, self->movetarget);
		// if(!self.movetarget)
		if (!self->movetarget)
		{
			// dprint("Monster can't find target at ");
			bi::dprint (qstr::monster_can_t_find_target_at);
			// dprint(vtos(self.origin));
			bi::dprint (bi::vtos (self->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
		}
		// if(self.targetname != NULLSTR)
	}
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		// self.use = dragon_use;
		self.set (&qfields::use, G->dragon_use);
		// };
		return;
	}
	// dragon_use();
	qc::dragon_use (self);
	// };
}

/*QUAKED monster_dragon (1 0 0) (-32 -32 -24) (32 32 64) Ambush
*/
// rogue_dragon.qc:765
void monster_dragon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_dragon);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/dragon.mdl", "progs/drggib01.mdl", "progs/drggib02.mdl", "progs/drggib03.mdl") && VR_Has4("progs/fireball.mdl", "sound/d
	t0 = qc::VR_Has4 (qstr::progs_dragon_mdl, qstr::progs_drggib01_mdl, qstr::progs_drggib02_mdl, qstr::progs_drggib03_mdl);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::progs_fireball_mdl,
		                              qstr::sound_dragon_active_wav,
		                              qstr::sound_dragon_attack_wav,
		                              qstr::sound_dragon_death_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_dragon_pain_wav, qstr::sound_dragon_see_wav, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/dragon.mdl");
	bi::precache_model (qstr::progs_dragon_mdl);
	// precache_model("progs/fireball.mdl");
	bi::precache_model (qstr::progs_fireball_mdl);
	// precache_model("progs/drggib01.mdl");
	bi::precache_model (qstr::progs_drggib01_mdl);
	// precache_model("progs/drggib02.mdl");
	bi::precache_model (qstr::progs_drggib02_mdl);
	// precache_model("progs/drggib03.mdl");
	bi::precache_model (qstr::progs_drggib03_mdl);
	// precache_sound("dragon/see.wav");
	bi::precache_sound (qstr::dragon_see_wav);
	// precache_sound("dragon/active.wav");
	bi::precache_sound (qstr::dragon_active_wav);
	// precache_sound("dragon/attack.wav");
	bi::precache_sound (qstr::dragon_attack_wav);
	// precache_sound("dragon/pain.wav");
	bi::precache_sound (qstr::dragon_pain_wav);
	// precache_sound("dragon/death.wav");
	bi::precache_sound (qstr::dragon_death_wav);
	// self.dragonInRoom = DT_ROOM_A;
	self.set (&qfields::dragonInRoom, G->TRUE_);
	// self.dragonInTransit = 0;
	self.set (&qfields::dragonInTransit, 0.0f);
	// self.dragonAttacking = FALSE;
	self.set (&qfields::dragonAttacking, 0.0f);
	// self.playerInRoom = DT_ROOM_A;
	self.set (&qfields::playerInRoom, G->TRUE_);
	// self.playerInTransit = 0;
	self.set (&qfields::playerInTransit, 0.0f);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/dragon.mdl");
	bi::setmodel (self, qstr::progs_dragon_mdl);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	bi::setsize (self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self.health = 3000 + (1000 * cvar_hget(cvarh_skill));
	t0 = 1000.0f * qbi::cvar_hget (G->cvarh_skill);
	self.set (&qfields::health, 3000.0f + t0);
	// self.th_run = dragon_walk1;
	self.set (&qfields::th_run, G->dragon_walk1);
	// self.th_pain = dragon_pain;
	self.set (&qfields::th_pain, G->dragon_pain);
	// self.th_die = dragon_death1;
	self.set (&qfields::th_die, G->dragon_death1);
	// self.dragonPainSequence=1;
	self.set (&qfields::dragonPainSequence, 1.0f);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.nextthink = self.nextthink + 0.1;
	self.set (&qfields::nextthink, self->nextthink + 0.100000001f);
	// self.think = dragon_activate;
	self.set (&qfields::think, G->dragon_activate);
	// };
}

/*QUAKED trigger_dragon (.5 .5 .5) ? A B C
Trigger to let dragon know what room you're in.

Set the A,B,C to which room this trigger is at.

Point the trigger towards the room. If the player is going
the direction the trigger points, he is entering the room.
If not, he is leaving.
*/
// rogue_dragon.qc:824
void trigger_dragon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_dragon);
	// remove(self);
	bi::remove (self);
	// };
}

// rogue_dragon.qc:833
void dragon_corner_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_corner_touch);
	// if(other.movetarget != self)
	if (E (G->other)->movetarget != self)
	{
		// return;
		return;
	}
	// if(other.classname != "monster_dragon")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::monster_dragon)))
	{
		// return;
		return;
	}
	// other.movetarget = find(world, targetname, self.target);
	bi::find (G->world, fld::targetname, self->target);
	G->other.set (&qfields::movetarget, Ent (I (OFS_RETURN)));
	// other.goalentity = other.movetarget;
	G->other.set (&qfields::goalentity, E (G->other)->movetarget);
	// other.target = self.target;
	G->other.set (&qfields::target, self->target);
	// if(!other.movetarget)
	if (!E (G->other)->movetarget)
	{
		// objerror ("dragon_corner: no target found");
		bi::objerror (qstr::dragon_corner_no_target_found);
	}
	// };
}

/*QUAKED dragon_corner (0.5 0.3 0) (-16 -16 -16) (16 16 16)
Only for use with monster_dragon. Use only as transitions
between rooms.
*/
// rogue_dragon.qc:855
void dragon_corner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dragon_corner);
	// if(!self.targetname)
	if (QCPP_SNOT (self->targetname))
	{
		// objerror ("dragon_corner: no targetname");
		bi::objerror (qstr::dragon_corner_no_targetname);
	}
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.touch = dragon_corner_touch;
	self.set (&qfields::touch, G->dragon_corner_touch);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// setsize(self, '-16 -16 -16', '16 16 16');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dragon_stop_attack ()
{
	float* const qg = qcvm->globals;
	qc::dragon_stop_attack (game::self ());
	QCPP_DONEG ();
}
void VR_Dragon_ParryInterrupt ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dragon_ParryInterrupt (game::self ());
	QCPP_DONEG ();
}
void dragon_check_attack ()
{
	float* const qg = qcvm->globals;
	qc::dragon_check_attack ();
	QCPP_DONEG ();
}
void dragon_move ()
{
	float* const qg = qcvm->globals;
	qc::dragon_move (F (OFS_PARM0));
	QCPP_DONEG ();
}
void dragon_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_stand1 ();
	QCPP_DONEG ();
}
void dragon_atk_a1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_a1 ();
	QCPP_DONEG ();
}
void dragon_atk_a2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_a2 ();
	QCPP_DONEG ();
}
void dragon_atk_a3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_a3 ();
	QCPP_DONEG ();
}
void dragon_atk_b1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_b1 ();
	QCPP_DONEG ();
}
void dragon_atk_b2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_b2 ();
	QCPP_DONEG ();
}
void dragon_atk_b3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_b3 ();
	QCPP_DONEG ();
}
void dragon_atk_c1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_c1 ();
	QCPP_DONEG ();
}
void dragon_atk_c2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_c2 ();
	QCPP_DONEG ();
}
void dragon_atk_c3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_c3 ();
	QCPP_DONEG ();
}
void dragon_atk_d1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_d1 ();
	QCPP_DONEG ();
}
void dragon_atk_d2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_d2 ();
	QCPP_DONEG ();
}
void dragon_atk_d3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_d3 ();
	QCPP_DONEG ();
}
void dragon_atk_e1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_e1 ();
	QCPP_DONEG ();
}
void dragon_atk_e2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_e2 ();
	QCPP_DONEG ();
}
void dragon_atk_e3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_e3 ();
	QCPP_DONEG ();
}
void dragon_atk_f1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_f1 ();
	QCPP_DONEG ();
}
void dragon_atk_f2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_f2 ();
	QCPP_DONEG ();
}
void dragon_atk_f3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_f3 ();
	QCPP_DONEG ();
}
void dragon_atk_f4 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_atk_f4 ();
	QCPP_DONEG ();
}
void dragon_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk1 ();
	QCPP_DONEG ();
}
void dragon_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk2 ();
	QCPP_DONEG ();
}
void dragon_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk3 ();
	QCPP_DONEG ();
}
void dragon_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk4 ();
	QCPP_DONEG ();
}
void dragon_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk5 ();
	QCPP_DONEG ();
}
void dragon_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk6 ();
	QCPP_DONEG ();
}
void dragon_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk7 ();
	QCPP_DONEG ();
}
void dragon_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk8 ();
	QCPP_DONEG ();
}
void dragon_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk9 ();
	QCPP_DONEG ();
}
void dragon_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk10 ();
	QCPP_DONEG ();
}
void dragon_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk11 ();
	QCPP_DONEG ();
}
void dragon_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk12 ();
	QCPP_DONEG ();
}
void dragon_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_walk13 ();
	QCPP_DONEG ();
}
void FireballTouch ()
{
	float* const qg = qcvm->globals;
	qc::FireballTouch ();
	QCPP_DONEG ();
}
void launch_fireball ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::launch_fireball (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void dragon_fireball ()
{
	float* const qg = qcvm->globals;
	qc::dragon_fireball (game::self ());
	QCPP_DONEG ();
}
void dragon_tail_touch ()
{
	float* const qg = qcvm->globals;
	qc::dragon_tail_touch ();
	QCPP_DONEG ();
}
void dragon_tail ()
{
	float* const qg = qcvm->globals;
	qc::dragon_tail ();
	QCPP_DONEG ();
}
void dragon_melee1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee1 ();
	QCPP_DONEG ();
}
void dragon_melee2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee2 ();
	QCPP_DONEG ();
}
void dragon_melee3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee3 ();
	QCPP_DONEG ();
}
void dragon_melee4 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee4 ();
	QCPP_DONEG ();
}
void dragon_melee5 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee5 ();
	QCPP_DONEG ();
}
void dragon_melee6 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee6 ();
	QCPP_DONEG ();
}
void dragon_melee7 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee7 ();
	QCPP_DONEG ();
}
void dragon_melee8 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee8 ();
	QCPP_DONEG ();
}
void dragon_melee9 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee9 ();
	QCPP_DONEG ();
}
void dragon_melee10 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee10 ();
	QCPP_DONEG ();
}
void dragon_melee11 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee11 ();
	QCPP_DONEG ();
}
void dragon_melee12 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee12 ();
	QCPP_DONEG ();
}
void dragon_melee13 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_melee13 ();
	QCPP_DONEG ();
}
void dragon_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painA1 ();
	QCPP_DONEG ();
}
void dragon_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painA2 ();
	QCPP_DONEG ();
}
void dragon_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painA3 ();
	QCPP_DONEG ();
}
void dragon_painB1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painB1 ();
	QCPP_DONEG ();
}
void dragon_painB2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painB2 ();
	QCPP_DONEG ();
}
void dragon_painB3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painB3 ();
	QCPP_DONEG ();
}
void dragon_painC1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painC1 ();
	QCPP_DONEG ();
}
void dragon_painC2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painC2 ();
	QCPP_DONEG ();
}
void dragon_painC3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painC3 ();
	QCPP_DONEG ();
}
void dragon_painD1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painD1 ();
	QCPP_DONEG ();
}
void dragon_painD2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painD2 ();
	QCPP_DONEG ();
}
void dragon_painD3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painD3 ();
	QCPP_DONEG ();
}
void dragon_painE1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painE1 ();
	QCPP_DONEG ();
}
void dragon_painE2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painE2 ();
	QCPP_DONEG ();
}
void dragon_painE3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painE3 ();
	QCPP_DONEG ();
}
void dragon_painF1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painF1 ();
	QCPP_DONEG ();
}
void dragon_painF2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painF2 ();
	QCPP_DONEG ();
}
void dragon_painF3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_painF3 ();
	QCPP_DONEG ();
}
void dragon_pain ()
{
	float* const qg = qcvm->globals;
	qc::dragon_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dragon_boom2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_boom2 ();
	QCPP_DONEG ();
}
void dragon_boom1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_boom1 (game::self ());
	QCPP_DONEG ();
}
void dragon_explode ()
{
	float* const qg = qcvm->globals;
	qc::dragon_explode (game::self ());
	QCPP_DONEG ();
}
void dragon_squish ()
{
	float* const qg = qcvm->globals;
	qc::dragon_squish ();
	QCPP_DONEG ();
}
void dragon_death1 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death1 (game::self ());
	QCPP_DONEG ();
}
void dragon_death2 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death2 (game::self ());
	QCPP_DONEG ();
}
void dragon_death3 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death3 (game::self ());
	QCPP_DONEG ();
}
void dragon_death4 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death4 (game::self ());
	QCPP_DONEG ();
}
void dragon_death5 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death5 (game::self ());
	QCPP_DONEG ();
}
void dragon_death6 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death6 (game::self ());
	QCPP_DONEG ();
}
void dragon_death7 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death7 (game::self ());
	QCPP_DONEG ();
}
void dragon_death8 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death8 (game::self ());
	QCPP_DONEG ();
}
void dragon_death9 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death9 (game::self ());
	QCPP_DONEG ();
}
void dragon_death10 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death10 (game::self ());
	QCPP_DONEG ();
}
void dragon_death11 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death11 (game::self ());
	QCPP_DONEG ();
}
void dragon_death12 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death12 (game::self ());
	QCPP_DONEG ();
}
void dragon_death13 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death13 (game::self ());
	QCPP_DONEG ();
}
void dragon_death14 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death14 (game::self ());
	QCPP_DONEG ();
}
void dragon_death15 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death15 (game::self ());
	QCPP_DONEG ();
}
void dragon_death16 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death16 (game::self ());
	QCPP_DONEG ();
}
void dragon_death17 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death17 (game::self ());
	QCPP_DONEG ();
}
void dragon_death18 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death18 (game::self ());
	QCPP_DONEG ();
}
void dragon_death19 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death19 (game::self ());
	QCPP_DONEG ();
}
void dragon_death20 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death20 (game::self ());
	QCPP_DONEG ();
}
void dragon_death21 ()
{
	float* const qg = qcvm->globals;
	qc::dragon_death21 ();
	QCPP_DONEG ();
}
void dragon_use ()
{
	float* const qg = qcvm->globals;
	qc::dragon_use (game::self ());
	QCPP_DONEG ();
}
void dragon_activate ()
{
	float* const qg = qcvm->globals;
	qc::dragon_activate (game::self ());
	QCPP_DONEG ();
}
void monster_dragon ()
{
	float* const qg = qcvm->globals;
	qc::monster_dragon (game::self ());
	QCPP_DONEG ();
}
void trigger_dragon ()
{
	float* const qg = qcvm->globals;
	qc::trigger_dragon (game::self ());
	QCPP_DONEG ();
}
void dragon_corner_touch ()
{
	float* const qg = qcvm->globals;
	qc::dragon_corner_touch (game::self ());
	QCPP_DONEG ();
}
void dragon_corner ()
{
	float* const qg = qcvm->globals;
	qc::dragon_corner (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
