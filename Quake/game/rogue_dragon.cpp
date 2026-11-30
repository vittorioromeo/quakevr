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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int attack_finished = 475;
constexpr int dragonAttacking = 2810;
constexpr int frame = 30;
constexpr int enemy = 75;
constexpr int think = 44;
constexpr int yaw_speed = 86;
constexpr int angles_y = 20;
constexpr int angles_z = 21;
constexpr int th_missile = 465;
constexpr int dragonPainSequence = 2811;
constexpr int effects = 32;
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int velocity_z = 18;
constexpr int pain_finished = 476;
constexpr int target = 90;
constexpr int dragonDeathState = 2820;
constexpr int dragonLastVelocity = 2812;
constexpr int use = 43;
constexpr int flags = 76;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int takedamage = 59;
constexpr int ideal_yaw = 85;
constexpr int view_ofs = 62;
constexpr int targetname = 91;
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int dragonInRoom = 2808;
constexpr int dragonInTransit = 2809;
constexpr int playerInRoom = 2806;
constexpr int playerInTransit = 2807;
constexpr int health = 48;
constexpr int th_run = 464;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int modelindex = 0;
constexpr int model = 29;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int bprint = 21;
constexpr int makevectors = 2;
constexpr int remove = 14;
constexpr int vectoangles = 44;
constexpr int anglemod = 283;
constexpr int setorigin = 3;
constexpr int walkmove = 29;
constexpr int movetogoal = 45;
constexpr int WriteVec3 = 273;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int objerror = 10;
} // namespace qb
} // namespace

namespace qc
{

// rogue_dragon.qc:61
void dragon_stop_attack ()
{
	QCPP_ENTERF(7135, 3);
	float t0;
	// if(self.dragonAttacking == FALSE)
	if (E(G->self)->dragonAttacking == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + (random() * 2) + 4;
	t0 = qbi::random() * 2.0f;
	QSETF(G->self, fld::attack_finished, 379352, (G->time + t0) + 4.0f);
	// self.attack_finished = self.attack_finished - skill;
	QSETF(G->self, fld::attack_finished, 379356, E(G->self)->attack_finished - G->skill);
	// self.dragonAttacking = FALSE;
	QSETF(G->self, fld::dragonAttacking, 379358, 0.0f);
	// traceline (self.origin, self.movetarget.origin, TRUE, world);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->movetarget)->origin, G->TRUE_, G->world);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint("Error: Dragon cannot get to next target!\n");
	QBUILTIN(qb::bprint, QSTR(62330, "Error: Dragon cannot get to next target!\n"));
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:81
void VR_Dragon_ParryInterrupt ()
{
	QCPP_ENTERF(7136, 1);
	// dragon_stop_attack();
	qc::dragon_stop_attack();
	// self.attack_finished = max(self.attack_finished, self.vr_parry_stagger_until);
	F(OFS_RETURN) = qbi::max_(E(G->self)->attack_finished, E(G->self)->vr_parry_stagger_until);
	QSETF(G->self, fld::attack_finished, 379376, F(OFS_RETURN));
	// self.frame = $drgpan1a;
	QSETF(G->self, fld::frame, 379378, 62.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:91
void dragon_check_attack ()
{
	QCPP_ENTERF(7137, 3);
	float dot, ternary, t0;
	glm::vec3 vec, v0;
	// if(self.dragonAttacking == TRUE)
	if (E(G->self)->dragonAttacking == G->TRUE_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.th_missile == SUB_Null)
	if (E(G->self)->th_missile == G->SUB_Null)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.attack_finished > time)
	if (E(G->self)->attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.enemy.health < 0)
	if (E(E(G->self)->enemy)->health < 0.0f)
	{
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 379397, G->world);
	}
	// if(self.enemy.flags & FL_NOTARGET)
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// FindTarget();
		qc::FindTarget();
		// };
		QCPP_LEAVE(); return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// if(!visible(self.enemy)) { return; }
	t0 = qc::visible(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// vec = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	vec = qbi::normalize(QV(OFS_RETURN) - E(G->self)->origin);
	// dot = vec * v_forward;
	dot = qdot(vec, G->v_forward);
	// if(dot > 0.3)
	if (dot > 0.300000012f)
	{
		// traceline(self.origin, VR_AI_Origin(self.enemy), TRUE | (self.vr_ai_gate > 0 ? MOVE_PORTALS : 0), self);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
		v0 = QV(OFS_RETURN);
		if (E(G->self)->vr_ai_gate > 0.0f)
		{
			ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		}
		else
		{
			ternary = 0.0f;
		}
		QBUILTIN(qb::traceline, E(G->self)->origin, v0, (float)((int)G->TRUE_ | (int)ternary), G->self);
		// if(trace_fraction == 1 || (self.vr_ai_gate > 0 && trace_fraction > 0.95))
		if (G->trace_fraction == 1.0f || ((E(G->self)->vr_ai_gate > 0.0f) && (G->trace_fraction > 0.949999988f)))
		{
			// dot = vlen(VR_AI_Origin(self.enemy) - self.origin);
			QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
			dot = qbi::vlen(QV(OFS_RETURN) - E(G->self)->origin);
			// if(dot < 350 && self.vr_ai_gate <= 0)
			if (dot < 350.0f && E(G->self)->vr_ai_gate <= 0.0f)
			{
				// self.dragonAttacking = TRUE;
				QSETF(G->self, fld::dragonAttacking, 379461, G->TRUE_);
				// self.think = dragon_melee1;
				QSETI(G->self, fld::think, 379463, G->dragon_melee1);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.dragonAttacking = TRUE;
			QSETF(G->self, fld::dragonAttacking, 379466, G->TRUE_);
			// self.think = self.th_missile;
			QSETI(G->self, fld::think, 379469, E(G->self)->th_missile);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:144
void dragon_move (float dist)
{
	QCPP_ENTERF(7138, 3);
	float leftTurn, rightTurn, turnOffset, t2;
	int oldEnemy;
	glm::vec3 moveDir, moveAngles;
	// if(self.vr_parry_stagger_until > time)
	if (E(G->self)->vr_parry_stagger_until > G->time)
	{
		// VR_Parry_Hold(self);
		qc::VR_Parry_Hold(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.health < 1)
	if (E(G->self)->health < 1.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.dragonAttacking == FALSE) // && self.dragonInTransit == FALSE)
	if (E(G->self)->dragonAttacking == G->cVR_OffHand)
	{
		// dragon_check_attack();
		qc::dragon_check_attack();
	}
	// oldEnemy = self.enemy;
	oldEnemy = E(G->self)->enemy;
	// if(self.dragonAttacking == FALSE)
	if (E(G->self)->dragonAttacking == G->cVR_OffHand)
	{
		// moveDir = self.movetarget.origin - self.origin;
		moveDir = E(E(G->self)->movetarget)->origin - E(G->self)->origin;
		// moveAngles = vectoangles (moveDir);
		moveAngles = QBUILTINV(qb::vectoangles, moveDir);
		// self.enemy = self.movetarget;
		QSETI(G->self, fld::enemy, 379500, E(G->self)->movetarget);
		// else
		// moveDir = self.enemy.origin - self.origin;
	}
	else
	{
		moveDir = E(E(G->self)->enemy)->origin - E(G->self)->origin;
		// moveAngles = vectoangles (moveDir);
		moveAngles = QBUILTINV(qb::vectoangles, moveDir);
		// turnOffset = self.angles_y - moveAngles_y;
	}
	turnOffset = E(G->self)->angles.y - moveAngles.y;
	// if(turnOffset != 0)
	if (turnOffset != 0.0f)
	{
		// turnOffset = 180 - self.angles_y;
		turnOffset = 180.0f - E(G->self)->angles.y;
		// leftTurn = anglemod (moveAngles_y + turnOffset) - 180;
		leftTurn = QBUILTINF(qb::anglemod, moveAngles.y + turnOffset) - 180.0f;
		// rightTurn = 180 - anglemod (moveAngles_y + turnOffset);
		rightTurn = 180.0f - QBUILTINF(qb::anglemod, moveAngles.y + turnOffset);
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
		QSETF(G->self, fld::yaw_speed, 379529, 10.0f);
		// if(rightTurn < 180)
		if (rightTurn < 180.0f)
		{
			// if(self.yaw_speed < rightTurn)
			if (E(G->self)->yaw_speed < rightTurn)
			{
				// self.angles_y = self.angles_y - self.yaw_speed;
				t2 = E(G->self)->angles.y - E(G->self)->yaw_speed;
				QSETF(G->self, fld::angles_y, 379539, t2);
				// else
				// self.angles_y = moveAngles_y;
			}
			else
			{
				QSETF(G->self, fld::angles_y, 379542, moveAngles.y);
				// if(rightTurn > 5)
			}
			if (rightTurn > 5.0f)
			{
				// self.angles_z = self.angles_z + 5;
				QSETF(G->self, fld::angles_z, 379548, E(G->self)->angles.z + 5.0f);
				// if(self.angles_z > 30)
				if (E(G->self)->angles.z > 30.0f)
				{
					// self.angles_z = 30;
					QSETF(G->self, fld::angles_z, 379553, 30.0f);
				}
				// turnOffset = rightTurn;
			}
			turnOffset = rightTurn;
			// else
			// if(self.yaw_speed < rightTurn)
		}
		else
		{
			if (E(G->self)->yaw_speed < rightTurn)
			{
				// self.angles_y = self.angles_y + self.yaw_speed;
				t2 = E(G->self)->angles.y + E(G->self)->yaw_speed;
				QSETF(G->self, fld::angles_y, 379563, t2);
				// else
				// self.angles_y = moveAngles_y;
			}
			else
			{
				QSETF(G->self, fld::angles_y, 379566, moveAngles.y);
				// if(leftTurn > 5)
			}
			if (leftTurn > 5.0f)
			{
				// self.angles_z = self.angles_z - 5;
				QSETF(G->self, fld::angles_z, 379572, E(G->self)->angles.z - 5.0f);
				// if(self.angles_z < -30)
				if (E(G->self)->angles.z < -30.0f)
				{
					// self.angles_z = -30;
					QSETF(G->self, fld::angles_z, 379577, -30.0f);
				}
				// turnOffset = leftTurn;
			}
			turnOffset = leftTurn;
			// else if(self.angles_z != 0)
		}
	}
	else if (E(G->self)->angles.z != 0.0f)
	{
		// if(self.angles_z < -5)
		if (E(G->self)->angles.z < -5.0f)
		{
			// self.angles_z = self.angles_z + 5;
			QSETF(G->self, fld::angles_z, 379589, E(G->self)->angles.z + 5.0f);
			// else if(self.angles_z < 5)
		}
		else if (E(G->self)->angles.z < 5.0f)
		{
			// self.angles_z = 0;
			QSETF(G->self, fld::angles_z, 379595, 0.0f);
			// else if(self.angles_z > 5)
		}
		else if (E(G->self)->angles.z > 5.0f)
		{
			// self.angles_z = self.angles_z - 5;
			QSETF(G->self, fld::angles_z, 379603, E(G->self)->angles.z - 5.0f);
		}
		// if(moveDir_z > 5)
	}
	if (moveDir.z > 5.0f)
	{
		// setorigin(self, self.origin + '0 0 5');
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 5.0f));
		// else if(moveDir_z < -5)
	}
	else if (moveDir.z < -5.0f)
	{
		// setorigin(self, self.origin - '0 0 5');
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 5.0f));
	}
	// moveAngles = self.origin;
	moveAngles = E(G->self)->origin;
	// walkmove(self.angles_y, dist);
	QBUILTIN(qb::walkmove, E(G->self)->angles.y, dist);
	// if(moveAngles == self.origin)
	if (qveq(moveAngles, E(G->self)->origin))
	{
		// movetogoal (dist);
		QBUILTIN(qb::movetogoal, dist);
	}
	// self.enemy = oldEnemy;
	QSETI(G->self, fld::enemy, 379629, oldEnemy);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:250
void dragon_stand1 ()
{
	QCPP_ENTERF(7139, 2);
	// void() dragon_stand1 = [ $drgfly01, dragon_walk1 ]
	QCPP_STATE(1.0f, G->dragon_walk1);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:257
void dragon_atk_a1 ()
{
	QCPP_ENTERF(7140, 3);
	// void() dragon_atk_a1=[$drgfix1a, dragon_atk_a2 ]
	QCPP_STATE(43.0f, G->dragon_atk_a2);
	// { dragon_move(17); };
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379636, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:259
void dragon_atk_a2 ()
{
	QCPP_ENTERF(7141, 3);
	// void() dragon_atk_a2=[$drgfix1b, dragon_atk_a3 ]
	QCPP_STATE(44.0f, G->dragon_atk_a3);
	// { dragon_move(17);dragon_fireball();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379640, 1, qct::dragon_move);
	QCPP_CALL(379641, 0, qct::dragon_fireball);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:261
void dragon_atk_a3 ()
{
	QCPP_ENTERF(7142, 3);
	// void() dragon_atk_a3=[$drgfix1c, dragon_walk5 ]
	QCPP_STATE(45.0f, G->dragon_walk5);
	// { dragon_move(17);dragon_stop_attack();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379645, 1, qct::dragon_move);
	QCPP_CALL(379646, 0, qct::dragon_stop_attack);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:266
void dragon_atk_b1 ()
{
	QCPP_ENTERF(7143, 3);
	// void() dragon_atk_b1=[$drgfix2a, dragon_atk_b2 ]
	QCPP_STATE(46.0f, G->dragon_atk_b2);
	// { dragon_move(17); };
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379650, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:268
void dragon_atk_b2 ()
{
	QCPP_ENTERF(7144, 3);
	// void() dragon_atk_b2=[$drgfix2b, dragon_atk_b3 ]
	QCPP_STATE(47.0f, G->dragon_atk_b3);
	// { dragon_move(17);dragon_fireball();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379654, 1, qct::dragon_move);
	QCPP_CALL(379655, 0, qct::dragon_fireball);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:270
void dragon_atk_b3 ()
{
	QCPP_ENTERF(7145, 3);
	// void() dragon_atk_b3=[$drgfix2c, dragon_walk7 ]
	QCPP_STATE(48.0f, G->dragon_walk7);
	// { dragon_move(17);dragon_stop_attack();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379659, 1, qct::dragon_move);
	QCPP_CALL(379660, 0, qct::dragon_stop_attack);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:275
void dragon_atk_c1 ()
{
	QCPP_ENTERF(7146, 3);
	// void() dragon_atk_c1=[$drgfix3a, dragon_atk_c2 ]
	QCPP_STATE(49.0f, G->dragon_atk_c2);
	// {dragon_move(17); };
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379664, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:277
void dragon_atk_c2 ()
{
	QCPP_ENTERF(7147, 3);
	// void() dragon_atk_c2=[$drgfix3b, dragon_atk_c3 ]
	QCPP_STATE(50.0f, G->dragon_atk_c3);
	// { dragon_move(17);dragon_fireball();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379668, 1, qct::dragon_move);
	QCPP_CALL(379669, 0, qct::dragon_fireball);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:279
void dragon_atk_c3 ()
{
	QCPP_ENTERF(7148, 3);
	// void() dragon_atk_c3=[$drgfix3c, dragon_walk9 ]
	QCPP_STATE(51.0f, G->dragon_walk9);
	// { dragon_move(17);dragon_stop_attack();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379673, 1, qct::dragon_move);
	QCPP_CALL(379674, 0, qct::dragon_stop_attack);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:284
void dragon_atk_d1 ()
{
	QCPP_ENTERF(7149, 3);
	// void() dragon_atk_d1=[$drgfix4a, dragon_atk_d2 ]
	QCPP_STATE(52.0f, G->dragon_atk_d2);
	// { dragon_move(17); };
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379678, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:286
void dragon_atk_d2 ()
{
	QCPP_ENTERF(7150, 3);
	// void() dragon_atk_d2=[$drgfix4b, dragon_atk_d3 ]
	QCPP_STATE(53.0f, G->dragon_atk_d3);
	// { dragon_move(17);dragon_fireball();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379682, 1, qct::dragon_move);
	QCPP_CALL(379683, 0, qct::dragon_fireball);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:288
void dragon_atk_d3 ()
{
	QCPP_ENTERF(7151, 3);
	// void() dragon_atk_d3=[$drgfix4c, dragon_walk11 ]
	QCPP_STATE(54.0f, G->dragon_walk11);
	// { dragon_move(17);dragon_stop_attack();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379687, 1, qct::dragon_move);
	QCPP_CALL(379688, 0, qct::dragon_stop_attack);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:293
void dragon_atk_e1 ()
{
	QCPP_ENTERF(7152, 3);
	// void() dragon_atk_e1=[$drgfix5a, dragon_atk_e2 ]
	QCPP_STATE(55.0f, G->dragon_atk_e2);
	// { dragon_move(17); };
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379692, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:295
void dragon_atk_e2 ()
{
	QCPP_ENTERF(7153, 3);
	// void() dragon_atk_e2=[$drgfix5b, dragon_atk_e3 ]
	QCPP_STATE(56.0f, G->dragon_atk_e3);
	// { dragon_move(17);dragon_fireball();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379696, 1, qct::dragon_move);
	QCPP_CALL(379697, 0, qct::dragon_fireball);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:297
void dragon_atk_e3 ()
{
	QCPP_ENTERF(7154, 3);
	// void() dragon_atk_e3=[$drgfix5c, dragon_walk13 ]
	QCPP_STATE(57.0f, G->dragon_walk13);
	// { dragon_move(17);dragon_stop_attack();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379701, 1, qct::dragon_move);
	QCPP_CALL(379702, 0, qct::dragon_stop_attack);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:302
void dragon_atk_f1 ()
{
	QCPP_ENTERF(7155, 3);
	// void() dragon_atk_f1=[$drgfix6a, dragon_atk_f2 ]
	QCPP_STATE(58.0f, G->dragon_atk_f2);
	// {dragon_move(17); };
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379706, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:304
void dragon_atk_f2 ()
{
	QCPP_ENTERF(7156, 3);
	// void() dragon_atk_f2=[$drgfix6b, dragon_atk_f3 ]
	QCPP_STATE(59.0f, G->dragon_atk_f3);
	// { dragon_move(17);dragon_fireball();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379710, 1, qct::dragon_move);
	QCPP_CALL(379711, 0, qct::dragon_fireball);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:306
void dragon_atk_f3 ()
{
	QCPP_ENTERF(7157, 3);
	// void() dragon_atk_f3=[$drgfix6c, dragon_atk_f4 ]
	QCPP_STATE(60.0f, G->dragon_atk_f4);
	// { dragon_move(17); };
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379715, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:308
void dragon_atk_f4 ()
{
	QCPP_ENTERF(7158, 3);
	// void() dragon_atk_f4=[$drgfix6c, dragon_walk3 ]
	QCPP_STATE(60.0f, G->dragon_walk3);
	// { dragon_move(17);dragon_stop_attack();};
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(379719, 1, qct::dragon_move);
	QCPP_CALL(379720, 0, qct::dragon_stop_attack);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:314
void dragon_walk1 ()
{
	QCPP_ENTERF(7159, 4);
	float t0;
	// void() dragon_walk1 =[ $drgfly01, dragon_walk2 ]
	QCPP_STATE(1.0f, G->dragon_walk2);
	// if(self.dragonAttacking)
	if (E(G->self)->dragonAttacking != 0.0f)
	{
		// dragon_stop_attack();
		qc::dragon_stop_attack();
	}
	// self.th_missile=dragon_atk_a1;
	QSETI(G->self, fld::th_missile, 379727, G->dragon_atk_a1);
	// self.dragonPainSequence = 1;
	QSETF(G->self, fld::dragonPainSequence, 379729, 1.0f);
	// dragon_move(17);
	qc::dragon_move(17.0f);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		// sound(self, CHAN_VOICE, "dragon/active.wav", 0.6, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62331, "dragon/active.wav"), 0.600000024f, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:325
void dragon_walk2 ()
{
	QCPP_ENTERF(7160, 5);
	// void() dragon_walk2 =[ $drgfly02, dragon_walk3 ]
	QCPP_STATE(2.0f, G->dragon_walk3);
	// { self.th_missile=SUB_Null; dragon_move(17);};
	QSETI(G->self, fld::th_missile, 379744, G->SUB_Null);
	qc::dragon_move(17.0f);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:327
void dragon_walk3 ()
{
	QCPP_ENTERF(7161, 5);
	// void() dragon_walk3 =[ $drgfly03, dragon_walk4 ]
	QCPP_STATE(3.0f, G->dragon_walk4);
	// self.th_missile=dragon_atk_b1; dragon_move(17);
	QSETI(G->self, fld::th_missile, 379750, G->dragon_atk_b1);
	qc::dragon_move(17.0f);
	// self.dragonPainSequence=2;
	QSETF(G->self, fld::dragonPainSequence, 379754, 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:332
void dragon_walk4 ()
{
	QCPP_ENTERF(7162, 5);
	// void() dragon_walk4 =[ $drgfly04, dragon_walk5 ]
	QCPP_STATE(4.0f, G->dragon_walk5);
	// { self.th_missile=SUB_Null; dragon_move(17);};
	QSETI(G->self, fld::th_missile, 379758, G->SUB_Null);
	qc::dragon_move(17.0f);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:334
void dragon_walk5 ()
{
	QCPP_ENTERF(7163, 5);
	// void() dragon_walk5 =[ $drgfly05, dragon_walk6 ]
	QCPP_STATE(5.0f, G->dragon_walk6);
	// self.th_missile=dragon_atk_c1; dragon_move(17);
	QSETI(G->self, fld::th_missile, 379764, G->dragon_atk_c1);
	qc::dragon_move(17.0f);
	// self.dragonPainSequence=3;
	QSETF(G->self, fld::dragonPainSequence, 379768, 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:339
void dragon_walk6 ()
{
	QCPP_ENTERF(7164, 5);
	// void() dragon_walk6 =[ $drgfly06, dragon_walk7 ]
	QCPP_STATE(6.0f, G->dragon_walk7);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	QSETI(G->self, fld::th_missile, 379772, G->SUB_Null);
	qc::dragon_move(17.0f);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:341
void dragon_walk7 ()
{
	QCPP_ENTERF(7165, 5);
	// void() dragon_walk7 =[ $drgfly07, dragon_walk8 ]
	QCPP_STATE(7.0f, G->dragon_walk8);
	// self.th_missile=dragon_atk_d1; dragon_move(17);
	QSETI(G->self, fld::th_missile, 379778, G->dragon_atk_d1);
	qc::dragon_move(17.0f);
	// self.dragonPainSequence=4;
	QSETF(G->self, fld::dragonPainSequence, 379782, 4.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:346
void dragon_walk8 ()
{
	QCPP_ENTERF(7166, 5);
	// void() dragon_walk8 =[ $drgfly08, dragon_walk9 ]
	QCPP_STATE(8.0f, G->dragon_walk9);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	QSETI(G->self, fld::th_missile, 379786, G->SUB_Null);
	qc::dragon_move(17.0f);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:348
void dragon_walk9 ()
{
	QCPP_ENTERF(7167, 5);
	// void() dragon_walk9 =[ $drgfly09, dragon_walk10 ]
	QCPP_STATE(9.0f, G->dragon_walk10);
	// self.th_missile=dragon_atk_e1; dragon_move(17);
	QSETI(G->self, fld::th_missile, 379792, G->dragon_atk_e1);
	qc::dragon_move(17.0f);
	// self.dragonPainSequence=5;
	QSETF(G->self, fld::dragonPainSequence, 379796, 5.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:353
void dragon_walk10 ()
{
	QCPP_ENTERF(7168, 5);
	// void() dragon_walk10 =[ $drgfly10, dragon_walk11 ]
	QCPP_STATE(10.0f, G->dragon_walk11);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	QSETI(G->self, fld::th_missile, 379800, G->SUB_Null);
	qc::dragon_move(17.0f);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:355
void dragon_walk11 ()
{
	QCPP_ENTERF(7169, 5);
	// void() dragon_walk11 =[ $drgfly11, dragon_walk12 ]
	QCPP_STATE(11.0f, G->dragon_walk12);
	// self.th_missile=dragon_atk_f1; dragon_move(17);
	QSETI(G->self, fld::th_missile, 379806, G->dragon_atk_f1);
	qc::dragon_move(17.0f);
	// self.dragonPainSequence=6;
	QSETF(G->self, fld::dragonPainSequence, 379810, 6.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:360
void dragon_walk12 ()
{
	QCPP_ENTERF(7170, 5);
	// void() dragon_walk12 =[ $drgfly12, dragon_walk13 ]
	QCPP_STATE(12.0f, G->dragon_walk13);
	// { self.th_missile=SUB_Null; dragon_move(17); };
	QSETI(G->self, fld::th_missile, 379814, G->SUB_Null);
	qc::dragon_move(17.0f);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:362
void dragon_walk13 ()
{
	QCPP_ENTERF(7171, 5);
	// void() dragon_walk13 =[ $drgfly13, dragon_walk1 ]
	QCPP_STATE(13.0f, G->dragon_walk1);
	// { self.th_missile=SUB_Null; dragon_move(17); self.dragonPainSequence=1;};
	QSETI(G->self, fld::th_missile, 379820, G->SUB_Null);
	qc::dragon_move(17.0f);
	QSETF(G->self, fld::dragonPainSequence, 379824, 1.0f);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:370
void FireballTouch ()
{
	QCPP_ENTERF(7172, 3);
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;        // don't explode on owner
		QCPP_LEAVE(); return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(self.owner.classname == "monster_dragon")
	if (QCPP_SEQ(E(E(G->self)->owner)->classname, QSTR(53660, "monster_dragon")))
	{
		// T_RadiusDamage(self, self.owner, 90, self.owner);
		qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), 90.0f, QI(QF(E(G->self)->owner)));
		// else
		// T_RadiusDamage(self, self.owner, 30, world);
	}
	else
	{
		qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), 30.0f, G->world);
		// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	}
	qc::sound(G->self, G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteByte(MSG_BROADCAST, 228);  // 247
	qc::WriteByte(G->cVR_OffHand, 228.0f);
	// WriteByte(MSG_BROADCAST, 5);
	qc::WriteByte(G->cVR_OffHand, 5.0f);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:391
int launch_fireball (glm::vec3 org, glm::vec3 dir)
{
	QCPP_ENTERF(7173, 5);
	float fireSpeed, t0;
	int fireball;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 379875, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// fireball = spawn();
	fireball = QBUILTINI(qb::spawn);
	// fireball.owner = self;
	QSETI(fireball, fld::owner, 379879, G->self);
	// VR_AI_Tag(fireball);
	qc::VR_AI_Tag(fireball);
	// fireball.movetype = MOVETYPE_FLYMISSILE;
	QSETF(fireball, fld::movetype, 379883, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// fireball.solid = SOLID_BBOX;
	QSETF(fireball, fld::solid, 379885, G->VR_ATT_DAGGER_);
	// fireball.classname = "fireball";
	QSETI(fireball, fld::classname, 379887, QSTR(55310, "fireball"));
	// setmodel(fireball, "progs/fireball.mdl");
	QBUILTIN(qb::setmodel, fireball, QSTR(53450, "progs/fireball.mdl"));
	// setorigin(fireball, org);
	QBUILTIN(qb::setorigin, fireball, org);
	// setsize(fireball, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, fireball, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// fireSpeed = random() * 300 + 900;
	t0 = qbi::random() * 300.0f;
	fireSpeed = t0 + 900.0f;
	// fireball.velocity = dir * fireSpeed;
	QSETV3(fireball, fld::velocity, 379903, dir * fireSpeed);
	// fireball.avelocity = '0 0 300';
	QSETV3(fireball, fld::avelocity, 379905, glm::vec3(0.0f, 0.0f, 300.0f));
	// fireball.angles = vectoangles(fireball.velocity);
	QBUILTIN(qb::vectoangles, E(fireball)->velocity);
	QSETV3(fireball, fld::angles, 379909, QV(OFS_RETURN));
	// fireball.enemy = self.enemy;
	QSETI(fireball, fld::enemy, 379912, E(G->self)->enemy);
	// fireball.touch = FireballTouch;
	QSETI(fireball, fld::touch, 379914, G->FireballTouch);
	// fireball.nextthink = time + 6;
	QSETF(fireball, fld::nextthink, 379917, G->time + 6.0f);
	// fireball.think = SUB_Remove;
	QSETI(fireball, fld::think, 379919, G->SUB_Remove);
	// return fireball;
	return QRET(fireball);
}

// rogue_dragon.qc:423
void dragon_fireball ()
{
	QCPP_ENTERF(7174, 6);
	float fireCount, distortion, fireType, t0;
	glm::vec3 org, dir, v0;
	// sound(self, CHAN_VOICE, "dragon/attack.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62332, "dragon/attack.wav"), 1.0f, G->TRUE_);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// org = self.origin + v_forward*112 + v_up*32;
	v0 = E(G->self)->origin + (G->v_forward * 112.0f);
	org = v0 + (G->v_up * 32.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(random() > 0.66)
	t0 = qbi::random() > 0.660000026f;
	if (QI(t0))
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
		F(OFS_RETURN) = qbi::random();
		fireCount = F(OFS_RETURN) * G->skill;
		// fireCount = rint (fireCount) + 1;
		fireCount = qbi::rint(fireCount) + 1.0f;
		// while (fireCount > 0)
	}
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(fireCount > 0.0f)) break;
		// distortion = (random() - 0.5) * 0.25;
		t0 = qbi::random() - 0.5f;
		distortion = t0 * 0.25f;
		// dir = normalize(VR_AI_Origin(self.enemy) - org);
		dir = qbi::normalize(qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))) - org);
		// makevectors(dir);
		QBUILTIN(qb::makevectors, dir);
		// dir = dir + v_right * distortion;
		dir = dir + (G->v_right * distortion);
		// if(fireType == FIRE_FIREBALL)
		if (fireType == G->VR_ATT_DAGGER_)
		{
			// launch_fireball(org, dir);
			qc::launch_fireball(org, dir);
			// else
			// launch_plasma(org, dir);
		}
		else
		{
			qc::launch_plasma(org, dir);
			// fireCount = fireCount - 1;
		}
		fireCount = fireCount - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:471
void dragon_tail_touch ()
{
	QCPP_ENTERF(7175, 3);
	float tailDamage, t0;
	glm::vec3 delta;
	// if(self.vr_parry_stagger_until > time)
	if (E(G->self)->vr_parry_stagger_until > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// ai_charge(10);
	qc::ai_charge(10.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// tailDamage = vlen(delta);
	tailDamage = qbi::vlen(delta);
	// if(!VR_MeleeBlow_Radius(vlen(delta), 150))
	t0 = qc::VR_MeleeBlow_Radius(qbi::vlen(delta), 150.0f);
	if (!QI(t0))
	{
		// return; // QVR: (all round, no arc; its reach for the parry: fight.qc VR_MeleeBlow_Radius)
		QCPP_LEAVE(); return;
	}
	// tailDamage = (random() * 30) + 30;
	t0 = qbi::random() * 30.0f;
	tailDamage = t0 + 30.0f;
	// T_Damage(self.enemy, self, self, tailDamage);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, tailDamage);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:496
void dragon_tail ()
{
	QCPP_ENTERF(7176, 3);
	float dist, t0;
	glm::vec3 dir;
	// if(self.vr_parry_stagger_until > time)
	if (E(G->self)->vr_parry_stagger_until > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// dragon_move(10);
	qc::dragon_move(10.0f);
	// dir = self.enemy.origin - self.origin;
	dir = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// dist = vlen(dir);
	dist = qbi::vlen(dir);
	// if(VR_MeleeBlow_Radius(dist, 250)) // QVR: (all round, no arc; its reach for the parry)
	t0 = qc::VR_MeleeBlow_Radius(dist, 250.0f) != 0.0f;
	if (QI(t0))
	{
		// T_Damage(self.enemy, self, self, 30);
		qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, 30.0f);
		// if(self.vr_parry_stagger_until > time)
		if (E(G->self)->vr_parry_stagger_until > G->time)
		{
			// return; // the parry owns push and recovery; no tail launch or second scheduler reset
			QCPP_LEAVE(); return;
		}
		// dir = normalize(dir);
		dir = qbi::normalize(dir);
		// self.enemy.velocity = dir * 500;
		QSETV3(E(G->self)->enemy, fld::velocity, 380061, dir * 500.0f);
		// self.enemy.velocity_z = 350;
		QSETF(E(G->self)->enemy, fld::velocity_z, 380064, 350.0f);
	}
	// dragon_stop_attack();
	qc::dragon_stop_attack();
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:526
void dragon_melee1 ()
{
	QCPP_ENTERF(7177, 3);
	// void() dragon_melee1=[$drgslh01, dragon_melee2 ] { dragon_move(12);};
	QCPP_STATE(20.0f, G->dragon_melee2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380070, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:527
void dragon_melee2 ()
{
	QCPP_ENTERF(7178, 3);
	// void() dragon_melee2=[$drgslh02, dragon_melee3 ] { dragon_move(12);};
	QCPP_STATE(21.0f, G->dragon_melee3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380074, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:528
void dragon_melee3 ()
{
	QCPP_ENTERF(7179, 3);
	// void() dragon_melee3=[$drgslh03, dragon_melee4 ] { dragon_move(12);};
	QCPP_STATE(22.0f, G->dragon_melee4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380078, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:529
void dragon_melee4 ()
{
	QCPP_ENTERF(7180, 3);
	// void() dragon_melee4=[$drgslh04, dragon_melee5 ] { dragon_move(12);};
	QCPP_STATE(23.0f, G->dragon_melee5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380082, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:530
void dragon_melee5 ()
{
	QCPP_ENTERF(7181, 3);
	// void() dragon_melee5=[$drgslh05, dragon_melee6 ] { dragon_move(12);};
	QCPP_STATE(24.0f, G->dragon_melee6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380086, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:531
void dragon_melee6 ()
{
	QCPP_ENTERF(7182, 3);
	// void() dragon_melee6=[$drgslh06, dragon_melee7 ] { dragon_move(12);};
	QCPP_STATE(25.0f, G->dragon_melee7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380090, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:532
void dragon_melee7 ()
{
	QCPP_ENTERF(7183, 3);
	// void() dragon_melee7=[$drgslh07, dragon_melee8 ] { dragon_move(12);};
	QCPP_STATE(26.0f, G->dragon_melee8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380094, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:533
void dragon_melee8 ()
{
	QCPP_ENTERF(7184, 3);
	// void() dragon_melee8=[$drgslh08, dragon_melee9 ] { dragon_move(12);};
	QCPP_STATE(27.0f, G->dragon_melee9);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380098, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:534
void dragon_melee9 ()
{
	QCPP_ENTERF(7185, 3);
	// void() dragon_melee9=[$drgslh09, dragon_melee10] { dragon_move(12);};
	QCPP_STATE(28.0f, G->dragon_melee10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380102, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:535
void dragon_melee10 ()
{
	QCPP_ENTERF(7186, 2);
	// void() dragon_melee10=[$drgslh10, dragon_melee11] { dragon_tail();};
	QCPP_STATE(29.0f, G->dragon_melee11);
	QCPP_CALL(380105, 0, qct::dragon_tail);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:536
void dragon_melee11 ()
{
	QCPP_ENTERF(7187, 3);
	// void() dragon_melee11=[$drgslh11, dragon_melee12] { dragon_move(10);};
	QCPP_STATE(30.0f, G->dragon_melee12);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(380109, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:537
void dragon_melee12 ()
{
	QCPP_ENTERF(7188, 3);
	// void() dragon_melee12=[$drgslh12, dragon_melee13] { dragon_move(10);};
	QCPP_STATE(31.0f, G->dragon_melee13);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(380113, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:538
void dragon_melee13 ()
{
	QCPP_ENTERF(7189, 3);
	// void() dragon_melee13=[$drgslh13, dragon_walk1 ]
	QCPP_STATE(32.0f, G->dragon_walk1);
	// { dragon_move(10);};
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(380117, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:544
void dragon_painA1 ()
{
	QCPP_ENTERF(7190, 3);
	// void() dragon_painA1 = [ $drgpan1a, dragon_painA2 ] {dragon_move(12);};
	QCPP_STATE(62.0f, G->dragon_painA2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380121, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:545
void dragon_painA2 ()
{
	QCPP_ENTERF(7191, 3);
	// void() dragon_painA2 = [ $drgpan1b, dragon_painA3 ] {dragon_move(12);};
	QCPP_STATE(63.0f, G->dragon_painA3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380125, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:546
void dragon_painA3 ()
{
	QCPP_ENTERF(7192, 3);
	// void() dragon_painA3 = [ $drgpan1c, dragon_walk5 ] {dragon_move(12);};
	QCPP_STATE(64.0f, G->dragon_walk5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380129, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:548
void dragon_painB1 ()
{
	QCPP_ENTERF(7193, 3);
	// void() dragon_painB1 = [ $drgpan2a, dragon_painB2 ] {dragon_move(12);};
	QCPP_STATE(65.0f, G->dragon_painB2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380133, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:549
void dragon_painB2 ()
{
	QCPP_ENTERF(7194, 3);
	// void() dragon_painB2 = [ $drgpan2b, dragon_painB3 ] {dragon_move(12);};
	QCPP_STATE(66.0f, G->dragon_painB3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380137, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:550
void dragon_painB3 ()
{
	QCPP_ENTERF(7195, 3);
	// void() dragon_painB3 = [ $drgpan2c, dragon_walk7 ] {dragon_move(12);};
	QCPP_STATE(67.0f, G->dragon_walk7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380141, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:552
void dragon_painC1 ()
{
	QCPP_ENTERF(7196, 3);
	// void() dragon_painC1 = [ $drgpan3a, dragon_painC2 ] {dragon_move(12);};
	QCPP_STATE(68.0f, G->dragon_painC2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380145, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:553
void dragon_painC2 ()
{
	QCPP_ENTERF(7197, 3);
	// void() dragon_painC2 = [ $drgpan3b, dragon_painC3 ] {dragon_move(12);};
	QCPP_STATE(69.0f, G->dragon_painC3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380149, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:554
void dragon_painC3 ()
{
	QCPP_ENTERF(7198, 3);
	// void() dragon_painC3 = [ $drgpan3c, dragon_walk9 ] {dragon_move(12);};
	QCPP_STATE(70.0f, G->dragon_walk9);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380153, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:556
void dragon_painD1 ()
{
	QCPP_ENTERF(7199, 3);
	// void() dragon_painD1 = [ $drgpan4a, dragon_painD2 ] {dragon_move(12);};
	QCPP_STATE(71.0f, G->dragon_painD2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380157, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:557
void dragon_painD2 ()
{
	QCPP_ENTERF(7200, 3);
	// void() dragon_painD2 = [ $drgpan4b, dragon_painD3 ] {dragon_move(12);};
	QCPP_STATE(72.0f, G->dragon_painD3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380161, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:558
void dragon_painD3 ()
{
	QCPP_ENTERF(7201, 3);
	// void() dragon_painD3 = [ $drgpan4c, dragon_walk11 ] {dragon_move(12);};
	QCPP_STATE(73.0f, G->dragon_walk11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380165, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:560
void dragon_painE1 ()
{
	QCPP_ENTERF(7202, 3);
	// void() dragon_painE1 = [ $drgpan5a, dragon_painE2 ] {dragon_move(12);};
	QCPP_STATE(74.0f, G->dragon_painE2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380169, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:561
void dragon_painE2 ()
{
	QCPP_ENTERF(7203, 3);
	// void() dragon_painE2 = [ $drgpan5b, dragon_painE3 ] {dragon_move(12);};
	QCPP_STATE(75.0f, G->dragon_painE3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380173, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:562
void dragon_painE3 ()
{
	QCPP_ENTERF(7204, 3);
	// void() dragon_painE3 = [ $drgpan5c, dragon_walk13 ] {dragon_move(12);};
	QCPP_STATE(76.0f, G->dragon_walk13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380177, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:564
void dragon_painF1 ()
{
	QCPP_ENTERF(7205, 3);
	// void() dragon_painF1 = [ $drgpan6a, dragon_painF2 ] {dragon_move(12);};
	QCPP_STATE(77.0f, G->dragon_painF2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380181, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:565
void dragon_painF2 ()
{
	QCPP_ENTERF(7206, 3);
	// void() dragon_painF2 = [ $drgpan6b, dragon_painF3 ] {dragon_move(12);};
	QCPP_STATE(78.0f, G->dragon_painF3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380185, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:566
void dragon_painF3 ()
{
	QCPP_ENTERF(7207, 3);
	// void() dragon_painF3 = [ $drgpan6c, dragon_walk2 ] {dragon_move(12);};
	QCPP_STATE(79.0f, G->dragon_walk2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(380189, 1, qct::dragon_move);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:569
void dragon_pain (int, float)
{
	QCPP_ENTERF(7208, 3);
	float r;
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// r = random();
	r = qbi::random();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// dragon_stop_attack();
		qc::dragon_stop_attack();
		// sound(self, CHAN_VOICE, "dragon/pain.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62333, "dragon/pain.wav"), 1.0f, G->TRUE_);
		// self.pain_finished = time + 2;
		QSETF(G->self, fld::pain_finished, 380207, G->time + 2.0f);
		// if(self.dragonPainSequence == 1)
		if (E(G->self)->dragonPainSequence == 1.0f)
		{
			// self.think = dragon_painA1;
			QSETI(G->self, fld::think, 380212, G->dragon_painA1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if(self.dragonPainSequence == 2)
		if (E(G->self)->dragonPainSequence == 2.0f)
		{
			// self.think = dragon_painF1;
			QSETI(G->self, fld::think, 380218, G->dragon_painF1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if(self.dragonPainSequence == 3)
		if (E(G->self)->dragonPainSequence == 3.0f)
		{
			// self.think = dragon_painE1;
			QSETI(G->self, fld::think, 380224, G->dragon_painE1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if(self.dragonPainSequence == 4)
		if (E(G->self)->dragonPainSequence == 4.0f)
		{
			// self.think = dragon_painD1;
			QSETI(G->self, fld::think, 380230, G->dragon_painD1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if(self.dragonPainSequence == 5)
		if (E(G->self)->dragonPainSequence == 5.0f)
		{
			// self.think = dragon_painC1;
			QSETI(G->self, fld::think, 380236, G->dragon_painC1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if(self.dragonPainSequence == 6)
		if (E(G->self)->dragonPainSequence == 6.0f)
		{
			// self.think = dragon_painB1;
			QSETI(G->self, fld::think, 380242, G->dragon_painB1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:603
void dragon_boom2 ()
{
	QCPP_ENTERF(7209, 5);
	// self.velocity = self.dragonLastVelocity;
	QSETV3(G->self, fld::velocity, 380246, E(G->self)->dragonLastVelocity);
	// ViolentDeath(15);
	qc::ViolentDeath(15.0f);
	// self.target = "dragondoor";
	QSETI(G->self, fld::target, 380250, QSTR(62334, "dragondoor"));
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:612
void dragon_boom1 ()
{
	QCPP_ENTERF(7210, 3);
	// if(self.dragonDeathState > DDIE_STOPPED)
	if (E(G->self)->dragonDeathState > G->VR_ATT_DAGGER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.dragonDeathState = DDIE_EXPLODED;
	QSETF(G->self, fld::dragonDeathState, 380260, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ThrowGib("progs/drggib01.mdl", -100);
	qc::ThrowGib(QSTR(62335, "progs/drggib01.mdl"), -100.0f);
	// ThrowGib("progs/drggib02.mdl", -100);
	qc::ThrowGib(QSTR(62336, "progs/drggib02.mdl"), -100.0f);
	// ThrowGib("progs/drggib03.mdl", -100);
	qc::ThrowGib(QSTR(62337, "progs/drggib03.mdl"), -100.0f);
	// sound(self, CHAN_BODY, "player/tornoff2.wav", 1, ATTN_NONE);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55763, "player/tornoff2.wav"), 1.0f, G->cVR_OffHand);
	// self.think = dragon_boom2;
	QSETI(G->self, fld::think, 380277, G->dragon_boom2);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 380280, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:627
void dragon_explode ()
{
	QCPP_ENTERF(7211, 3);
	// if(self.dragonDeathState > DDIE_FALLING)
	if (E(G->self)->dragonDeathState > G->TRUE_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vlen(self.velocity) < 100 || self.flags & FL_INWATER)
	if (qbi::vlen(E(G->self)->velocity) < 100.0f || (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
	{
		// self.dragonDeathState = DDIE_STOPPED;
		QSETF(G->self, fld::dragonDeathState, 380295, G->VR_ATT_DAGGER_);
		// dragon_boom1();
		qc::dragon_boom1();
		// };
		QCPP_LEAVE(); return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = self.velocity - 40 * v_up;
	QSETV3(G->self, fld::velocity, 380304, E(G->self)->velocity - (40.0f * G->v_up));
	// self.dragonLastVelocity = self.velocity;
	QSETV3(G->self, fld::dragonLastVelocity, 380307, E(G->self)->velocity);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:646
void dragon_squish ()
{
	QCPP_ENTERF(7212, 3);
	// if(other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// self.classname = "monster_dragon_dead";
		QSETI(G->self, fld::classname, 380313, QSTR(56597, "monster_dragon_dead"));
		// T_Damage(other, self, self, 200);
		qc::T_Damage(G->other, G->self, G->self, 200.0f);
	}
	// if(other == world)
	if (G->other == G->world)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 380322, glm::vec3(0.0f, 0.0f, 0.0f));
		// dragon_explode();
		qc::dragon_explode();
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:659
void dragon_death1 ()
{
	QCPP_ENTERF(7213, 4);
	float t0;
	// void() dragon_death1 = [ $drgdth01, dragon_death2 ]
	QCPP_STATE(80.0f, G->dragon_death2);
	// if(self.dragonDeathState > 0)
	if (E(G->self)->dragonDeathState > 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.dragonDeathState = DDIE_FALLING;
	QSETF(G->self, fld::dragonDeathState, 380331, G->TRUE_);
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 380333, G->SUB_Null);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = 300 * v_forward - 40 * v_up;
	QSETV3(G->self, fld::velocity, 380340, (300.0f * G->v_forward) - (40.0f * G->v_up));
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 380346, t0);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.touch = dragon_squish;
	QSETI(G->self, fld::touch, 380352, G->dragon_squish);
	// sound(self, CHAN_VOICE, "dragon/death.wav", 1, ATTN_NONE);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62338, "dragon/death.wav"), 1.0f, G->cVR_OffHand);
	// self.dragonAttacking = FALSE;
	QSETF(G->self, fld::dragonAttacking, 380360, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:676
void dragon_death2 ()
{
	QCPP_ENTERF(7214, 2);
	// void() dragon_death2 = [ $drgdth02, dragon_death3 ] {dragon_explode();};
	QCPP_STATE(81.0f, G->dragon_death3);
	QCPP_CALL(380364, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:677
void dragon_death3 ()
{
	QCPP_ENTERF(7215, 2);
	// void() dragon_death3 = [ $drgdth03, dragon_death4 ] {dragon_explode();};
	QCPP_STATE(82.0f, G->dragon_death4);
	QCPP_CALL(380367, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:678
void dragon_death4 ()
{
	QCPP_ENTERF(7216, 2);
	// void() dragon_death4 = [ $drgdth04, dragon_death5 ] {dragon_explode();};
	QCPP_STATE(83.0f, G->dragon_death5);
	QCPP_CALL(380370, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:679
void dragon_death5 ()
{
	QCPP_ENTERF(7217, 2);
	// void() dragon_death5 = [ $drgdth05, dragon_death6 ] {dragon_explode();};
	QCPP_STATE(84.0f, G->dragon_death6);
	QCPP_CALL(380373, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:680
void dragon_death6 ()
{
	QCPP_ENTERF(7218, 2);
	// void() dragon_death6 = [ $drgdth06, dragon_death7 ] {dragon_explode();};
	QCPP_STATE(85.0f, G->dragon_death7);
	QCPP_CALL(380376, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:681
void dragon_death7 ()
{
	QCPP_ENTERF(7219, 2);
	// void() dragon_death7 = [ $drgdth07, dragon_death8 ] {dragon_explode();};
	QCPP_STATE(86.0f, G->dragon_death8);
	QCPP_CALL(380379, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:682
void dragon_death8 ()
{
	QCPP_ENTERF(7220, 2);
	// void() dragon_death8 = [ $drgdth08, dragon_death9 ] {dragon_explode();};
	QCPP_STATE(87.0f, G->dragon_death9);
	QCPP_CALL(380382, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:683
void dragon_death9 ()
{
	QCPP_ENTERF(7221, 2);
	// void() dragon_death9 = [ $drgdth09, dragon_death10 ] {dragon_explode();};
	QCPP_STATE(88.0f, G->dragon_death10);
	QCPP_CALL(380385, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:684
void dragon_death10 ()
{
	QCPP_ENTERF(7222, 2);
	// void() dragon_death10 = [ $drgdth10, dragon_death11 ] {dragon_explode();};
	QCPP_STATE(89.0f, G->dragon_death11);
	QCPP_CALL(380388, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:685
void dragon_death11 ()
{
	QCPP_ENTERF(7223, 2);
	// void() dragon_death11 = [ $drgdth11, dragon_death12 ] {dragon_explode();};
	QCPP_STATE(90.0f, G->dragon_death12);
	QCPP_CALL(380391, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:686
void dragon_death12 ()
{
	QCPP_ENTERF(7224, 2);
	// void() dragon_death12 = [ $drgdth12, dragon_death13 ] {dragon_explode();};
	QCPP_STATE(91.0f, G->dragon_death13);
	QCPP_CALL(380394, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:687
void dragon_death13 ()
{
	QCPP_ENTERF(7225, 2);
	// void() dragon_death13 = [ $drgdth13, dragon_death14 ] {dragon_explode();};
	QCPP_STATE(92.0f, G->dragon_death14);
	QCPP_CALL(380397, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:688
void dragon_death14 ()
{
	QCPP_ENTERF(7226, 2);
	// void() dragon_death14 = [ $drgdth14, dragon_death15 ] {dragon_explode();};
	QCPP_STATE(93.0f, G->dragon_death15);
	QCPP_CALL(380400, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:689
void dragon_death15 ()
{
	QCPP_ENTERF(7227, 2);
	// void() dragon_death15 = [ $drgdth15, dragon_death16 ] {dragon_explode();};
	QCPP_STATE(94.0f, G->dragon_death16);
	QCPP_CALL(380403, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:690
void dragon_death16 ()
{
	QCPP_ENTERF(7228, 2);
	// void() dragon_death16 = [ $drgdth16, dragon_death17 ] {dragon_explode();};
	QCPP_STATE(95.0f, G->dragon_death17);
	QCPP_CALL(380406, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:691
void dragon_death17 ()
{
	QCPP_ENTERF(7229, 2);
	// void() dragon_death17 = [ $drgdth17, dragon_death18 ] {dragon_explode();};
	QCPP_STATE(96.0f, G->dragon_death18);
	QCPP_CALL(380409, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:692
void dragon_death18 ()
{
	QCPP_ENTERF(7230, 2);
	// void() dragon_death18 = [ $drgdth18, dragon_death19 ] {dragon_explode();};
	QCPP_STATE(97.0f, G->dragon_death19);
	QCPP_CALL(380412, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:693
void dragon_death19 ()
{
	QCPP_ENTERF(7231, 2);
	// void() dragon_death19 = [ $drgdth19, dragon_death20 ] {dragon_explode();};
	QCPP_STATE(98.0f, G->dragon_death20);
	QCPP_CALL(380415, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:694
void dragon_death20 ()
{
	QCPP_ENTERF(7232, 2);
	// void() dragon_death20 = [ $drgdth20, dragon_death21 ] {dragon_explode();};
	QCPP_STATE(99.0f, G->dragon_death21);
	QCPP_CALL(380418, 0, qct::dragon_explode);
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:695
void dragon_death21 ()
{
	QCPP_ENTERF(7233, 3);
	// void() dragon_death21 = [ $drgdth21, dragon_death21 ]
	QCPP_STATE(100.0f, G->dragon_death21);
	// ViolentDeath(39);
	qc::ViolentDeath(39.0f);
	// self.target = "dragondoor";
	QSETI(G->self, fld::target, 380423, QSTR(62334, "dragondoor"));
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:707
void dragon_use ()
{
	QCPP_ENTERF(7234, 3);
	// if(self.health < 1)
	if (E(G->self)->health < 1.0f)
	{
		// self.use = SUB_Null;
		QSETI(G->self, fld::use, 380432, G->SUB_Null);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.th_stand = dragon_walk1;
	QSETI(G->self, fld::th_stand, 380435, G->dragon_walk1);
	// self.th_walk = dragon_walk1;
	QSETI(G->self, fld::th_walk, 380437, G->dragon_walk1);
	// self.think = dragon_walk1;
	QSETI(G->self, fld::think, 380439, G->dragon_walk1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 380442, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:724
void dragon_activate ()
{
	QCPP_ENTERF(7235, 8);
	int t0;
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 380445, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF(G->self, fld::ideal_yaw, 380449, qdot(E(G->self)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI(E(G->self)->yaw_speed))
	{
		// self.yaw_speed = 10;
		QSETF(G->self, fld::yaw_speed, 380453, 10.0f);
	}
	// self.view_ofs = '0 0 25';
	QSETV3(G->self, fld::view_ofs, 380455, glm::vec3(0.0f, 0.0f, 25.0f));
	// self.flags = self.flags | FL_FLY;
	QSETF(G->self, fld::flags, 380459, (float)((int)E(G->self)->flags | (int)G->TRUE_));
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 380463, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// if(!walkmove(0,0))
	t0 = QI(QBUILTINF(qb::walkmove, 0.0f, 0.0f));
	if (!t0)
	{
		// dprint("flymonster in wall!\n");
		QBUILTIN(qb::dprint, QSTR(56752, "flymonster in wall!\n"));
		// dprint(self.classname);
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint(" at ");
		QBUILTIN(qb::dprint, QSTR(53810, " at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	}
	// if(self.target != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->target, I(616))))
	{
		// self.movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::movetarget, 380489, I(OFS_RETURN));
		// self.goalentity = self.movetarget;
		QSETI(G->self, fld::goalentity, 380492, E(G->self)->movetarget);
		// if(!self.movetarget)
		if (!E(G->self)->movetarget)
		{
			// dprint("Monster can't find target at ");
			QBUILTIN(qb::dprint, QSTR(56751, "Monster can't find target at "));
			// dprint(vtos(self.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		}
		// if(self.targetname != NULLSTR)
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
	{
		// self.use = dragon_use;
		QSETI(G->self, fld::use, 380507, G->dragon_use);
		// };
		QCPP_LEAVE(); return;
	}
	// dragon_use();
	qc::dragon_use();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_dragon (1 0 0) (-32 -32 -24) (32 32 64) Ambush
*/
// rogue_dragon.qc:765
void monster_dragon ()
{
	QCPP_ENTERF(7236, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/dragon.mdl", "progs/drggib01.mdl", "progs/drggib02.mdl", "progs/drggib03.mdl") && VR_Has4("progs/fireball.mdl", "sound/d
	t0 = qc::VR_Has4(QSTR(56457, "progs/dragon.mdl"), QSTR(62335, "progs/drggib01.mdl"), QSTR(62336, "progs/drggib02.mdl"), QSTR(62337, "progs/drggib03.mdl"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53450, "progs/fireball.mdl"), QSTR(62339, "sound/dragon/active.wav"), QSTR(62340, "sound/dragon/attack.wav"), QSTR(62341, "sound/dragon/death.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62342, "sound/dragon/pain.wav"), QSTR(62343, "sound/dragon/see.wav"), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/dragon.mdl");
	QBUILTIN(qb::precache_model, QSTR(56457, "progs/dragon.mdl"));
	// precache_model("progs/fireball.mdl");
	QBUILTIN(qb::precache_model, QSTR(53450, "progs/fireball.mdl"));
	// precache_model("progs/drggib01.mdl");
	QBUILTIN(qb::precache_model, QSTR(62335, "progs/drggib01.mdl"));
	// precache_model("progs/drggib02.mdl");
	QBUILTIN(qb::precache_model, QSTR(62336, "progs/drggib02.mdl"));
	// precache_model("progs/drggib03.mdl");
	QBUILTIN(qb::precache_model, QSTR(62337, "progs/drggib03.mdl"));
	// precache_sound("dragon/see.wav");
	QBUILTIN(qb::precache_sound, QSTR(53661, "dragon/see.wav"));
	// precache_sound("dragon/active.wav");
	QBUILTIN(qb::precache_sound, QSTR(62331, "dragon/active.wav"));
	// precache_sound("dragon/attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(62332, "dragon/attack.wav"));
	// precache_sound("dragon/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(62333, "dragon/pain.wav"));
	// precache_sound("dragon/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(62338, "dragon/death.wav"));
	// self.dragonInRoom = DT_ROOM_A;
	QSETF(G->self, fld::dragonInRoom, 380563, G->TRUE_);
	// self.dragonInTransit = 0;
	QSETF(G->self, fld::dragonInTransit, 380565, 0.0f);
	// self.dragonAttacking = FALSE;
	QSETF(G->self, fld::dragonAttacking, 380567, 0.0f);
	// self.playerInRoom = DT_ROOM_A;
	QSETF(G->self, fld::playerInRoom, 380569, G->TRUE_);
	// self.playerInTransit = 0;
	QSETF(G->self, fld::playerInTransit, 380571, 0.0f);
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 380573, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 380575, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/dragon.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56457, "progs/dragon.mdl"));
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self.health = 3000 + (1000 * cvar_hget(cvarh_skill));
	t0 = 1000.0f * qbi::cvar_hget(G->cvarh_skill);
	QSETF(G->self, fld::health, 380588, 3000.0f + t0);
	// self.th_run = dragon_walk1;
	QSETI(G->self, fld::th_run, 380590, G->dragon_walk1);
	// self.th_pain = dragon_pain;
	QSETI(G->self, fld::th_pain, 380592, G->dragon_pain);
	// self.th_die = dragon_death1;
	QSETI(G->self, fld::th_die, 380594, G->dragon_death1);
	// self.dragonPainSequence=1;
	QSETF(G->self, fld::dragonPainSequence, 380596, 1.0f);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.nextthink = self.nextthink + 0.1;
	QSETF(G->self, fld::nextthink, 380601, E(G->self)->nextthink + 0.100000001f);
	// self.think = dragon_activate;
	QSETI(G->self, fld::think, 380603, G->dragon_activate);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_dragon (.5 .5 .5) ? A B C
Trigger to let dragon know what room you're in.

Set the A,B,C to which room this trigger is at.

Point the trigger towards the room. If the player is going
the direction the trigger points, he is entering the room.
If not, he is leaving.
*/
// rogue_dragon.qc:824
void trigger_dragon ()
{
	QCPP_ENTERF(7237, 2);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(380607, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// rogue_dragon.qc:833
void dragon_corner_touch ()
{
	QCPP_ENTERF(7238, 3);
	// if(other.movetarget != self)
	if (E(G->other)->movetarget != G->self)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname != "monster_dragon")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53660, "monster_dragon"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.movetarget = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->other, fld::movetarget, 380621, I(OFS_RETURN));
	// other.goalentity = other.movetarget;
	QSETI(G->other, fld::goalentity, 380624, E(G->other)->movetarget);
	// other.target = self.target;
	QSETI(G->other, fld::target, 380627, E(G->self)->target);
	// if(!other.movetarget)
	if (!E(G->other)->movetarget)
	{
		// objerror ("dragon_corner: no target found");
		QBUILTIN(qb::objerror, QSTR(62344, "dragon_corner: no target found"));
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED dragon_corner (0.5 0.3 0) (-16 -16 -16) (16 16 16)
Only for use with monster_dragon. Use only as transitions
between rooms.
*/
// rogue_dragon.qc:855
void dragon_corner ()
{
	QCPP_ENTERF(7239, 3);
	// if(!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// objerror ("dragon_corner: no targetname");
		QBUILTIN(qb::objerror, QSTR(62345, "dragon_corner: no targetname"));
	}
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 380639, G->TRUE_);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 380641, 0.0f);
	// self.touch = dragon_corner_touch;
	QSETI(G->self, fld::touch, 380643, G->dragon_corner_touch);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 380645, 0.0f);
	// self.model = "";
	QSETI(G->self, fld::model, 380647, QSTR(53425, ""));
	// setsize(self, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dragon_stop_attack ()
{
	float *const qg = qcvm->globals;
	qc::dragon_stop_attack ();
	QCPP_DONEG();
}
void VR_Dragon_ParryInterrupt ()
{
	float *const qg = qcvm->globals;
	qc::VR_Dragon_ParryInterrupt ();
	QCPP_DONEG();
}
void dragon_check_attack ()
{
	float *const qg = qcvm->globals;
	qc::dragon_check_attack ();
	QCPP_DONEG();
}
void dragon_move ()
{
	float *const qg = qcvm->globals;
	qc::dragon_move (F(OFS_PARM0));
	QCPP_DONEG();
}
void dragon_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_stand1 ();
	QCPP_DONEG();
}
void dragon_atk_a1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_a1 ();
	QCPP_DONEG();
}
void dragon_atk_a2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_a2 ();
	QCPP_DONEG();
}
void dragon_atk_a3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_a3 ();
	QCPP_DONEG();
}
void dragon_atk_b1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_b1 ();
	QCPP_DONEG();
}
void dragon_atk_b2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_b2 ();
	QCPP_DONEG();
}
void dragon_atk_b3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_b3 ();
	QCPP_DONEG();
}
void dragon_atk_c1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_c1 ();
	QCPP_DONEG();
}
void dragon_atk_c2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_c2 ();
	QCPP_DONEG();
}
void dragon_atk_c3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_c3 ();
	QCPP_DONEG();
}
void dragon_atk_d1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_d1 ();
	QCPP_DONEG();
}
void dragon_atk_d2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_d2 ();
	QCPP_DONEG();
}
void dragon_atk_d3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_d3 ();
	QCPP_DONEG();
}
void dragon_atk_e1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_e1 ();
	QCPP_DONEG();
}
void dragon_atk_e2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_e2 ();
	QCPP_DONEG();
}
void dragon_atk_e3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_e3 ();
	QCPP_DONEG();
}
void dragon_atk_f1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_f1 ();
	QCPP_DONEG();
}
void dragon_atk_f2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_f2 ();
	QCPP_DONEG();
}
void dragon_atk_f3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_f3 ();
	QCPP_DONEG();
}
void dragon_atk_f4 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_atk_f4 ();
	QCPP_DONEG();
}
void dragon_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk1 ();
	QCPP_DONEG();
}
void dragon_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk2 ();
	QCPP_DONEG();
}
void dragon_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk3 ();
	QCPP_DONEG();
}
void dragon_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk4 ();
	QCPP_DONEG();
}
void dragon_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk5 ();
	QCPP_DONEG();
}
void dragon_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk6 ();
	QCPP_DONEG();
}
void dragon_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk7 ();
	QCPP_DONEG();
}
void dragon_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk8 ();
	QCPP_DONEG();
}
void dragon_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk9 ();
	QCPP_DONEG();
}
void dragon_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk10 ();
	QCPP_DONEG();
}
void dragon_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk11 ();
	QCPP_DONEG();
}
void dragon_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk12 ();
	QCPP_DONEG();
}
void dragon_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_walk13 ();
	QCPP_DONEG();
}
void FireballTouch ()
{
	float *const qg = qcvm->globals;
	qc::FireballTouch ();
	QCPP_DONEG();
}
void launch_fireball ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::launch_fireball (QV(OFS_PARM0), QV(OFS_PARM1));
}
void dragon_fireball ()
{
	float *const qg = qcvm->globals;
	qc::dragon_fireball ();
	QCPP_DONEG();
}
void dragon_tail_touch ()
{
	float *const qg = qcvm->globals;
	qc::dragon_tail_touch ();
	QCPP_DONEG();
}
void dragon_tail ()
{
	float *const qg = qcvm->globals;
	qc::dragon_tail ();
	QCPP_DONEG();
}
void dragon_melee1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee1 ();
	QCPP_DONEG();
}
void dragon_melee2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee2 ();
	QCPP_DONEG();
}
void dragon_melee3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee3 ();
	QCPP_DONEG();
}
void dragon_melee4 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee4 ();
	QCPP_DONEG();
}
void dragon_melee5 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee5 ();
	QCPP_DONEG();
}
void dragon_melee6 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee6 ();
	QCPP_DONEG();
}
void dragon_melee7 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee7 ();
	QCPP_DONEG();
}
void dragon_melee8 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee8 ();
	QCPP_DONEG();
}
void dragon_melee9 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee9 ();
	QCPP_DONEG();
}
void dragon_melee10 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee10 ();
	QCPP_DONEG();
}
void dragon_melee11 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee11 ();
	QCPP_DONEG();
}
void dragon_melee12 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee12 ();
	QCPP_DONEG();
}
void dragon_melee13 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_melee13 ();
	QCPP_DONEG();
}
void dragon_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painA1 ();
	QCPP_DONEG();
}
void dragon_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painA2 ();
	QCPP_DONEG();
}
void dragon_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painA3 ();
	QCPP_DONEG();
}
void dragon_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painB1 ();
	QCPP_DONEG();
}
void dragon_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painB2 ();
	QCPP_DONEG();
}
void dragon_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painB3 ();
	QCPP_DONEG();
}
void dragon_painC1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painC1 ();
	QCPP_DONEG();
}
void dragon_painC2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painC2 ();
	QCPP_DONEG();
}
void dragon_painC3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painC3 ();
	QCPP_DONEG();
}
void dragon_painD1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painD1 ();
	QCPP_DONEG();
}
void dragon_painD2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painD2 ();
	QCPP_DONEG();
}
void dragon_painD3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painD3 ();
	QCPP_DONEG();
}
void dragon_painE1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painE1 ();
	QCPP_DONEG();
}
void dragon_painE2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painE2 ();
	QCPP_DONEG();
}
void dragon_painE3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painE3 ();
	QCPP_DONEG();
}
void dragon_painF1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painF1 ();
	QCPP_DONEG();
}
void dragon_painF2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painF2 ();
	QCPP_DONEG();
}
void dragon_painF3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_painF3 ();
	QCPP_DONEG();
}
void dragon_pain ()
{
	float *const qg = qcvm->globals;
	qc::dragon_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dragon_boom2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_boom2 ();
	QCPP_DONEG();
}
void dragon_boom1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_boom1 ();
	QCPP_DONEG();
}
void dragon_explode ()
{
	float *const qg = qcvm->globals;
	qc::dragon_explode ();
	QCPP_DONEG();
}
void dragon_squish ()
{
	float *const qg = qcvm->globals;
	qc::dragon_squish ();
	QCPP_DONEG();
}
void dragon_death1 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death1 ();
	QCPP_DONEG();
}
void dragon_death2 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death2 ();
	QCPP_DONEG();
}
void dragon_death3 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death3 ();
	QCPP_DONEG();
}
void dragon_death4 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death4 ();
	QCPP_DONEG();
}
void dragon_death5 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death5 ();
	QCPP_DONEG();
}
void dragon_death6 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death6 ();
	QCPP_DONEG();
}
void dragon_death7 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death7 ();
	QCPP_DONEG();
}
void dragon_death8 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death8 ();
	QCPP_DONEG();
}
void dragon_death9 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death9 ();
	QCPP_DONEG();
}
void dragon_death10 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death10 ();
	QCPP_DONEG();
}
void dragon_death11 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death11 ();
	QCPP_DONEG();
}
void dragon_death12 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death12 ();
	QCPP_DONEG();
}
void dragon_death13 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death13 ();
	QCPP_DONEG();
}
void dragon_death14 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death14 ();
	QCPP_DONEG();
}
void dragon_death15 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death15 ();
	QCPP_DONEG();
}
void dragon_death16 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death16 ();
	QCPP_DONEG();
}
void dragon_death17 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death17 ();
	QCPP_DONEG();
}
void dragon_death18 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death18 ();
	QCPP_DONEG();
}
void dragon_death19 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death19 ();
	QCPP_DONEG();
}
void dragon_death20 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death20 ();
	QCPP_DONEG();
}
void dragon_death21 ()
{
	float *const qg = qcvm->globals;
	qc::dragon_death21 ();
	QCPP_DONEG();
}
void dragon_use ()
{
	float *const qg = qcvm->globals;
	qc::dragon_use ();
	QCPP_DONEG();
}
void dragon_activate ()
{
	float *const qg = qcvm->globals;
	qc::dragon_activate ();
	QCPP_DONEG();
}
void monster_dragon ()
{
	float *const qg = qcvm->globals;
	qc::monster_dragon ();
	QCPP_DONEG();
}
void trigger_dragon ()
{
	float *const qg = qcvm->globals;
	qc::trigger_dragon ();
	QCPP_DONEG();
}
void dragon_corner_touch ()
{
	float *const qg = qcvm->globals;
	qc::dragon_corner_touch ();
	QCPP_DONEG();
}
void dragon_corner ()
{
	float *const qg = qcvm->globals;
	qc::dragon_corner ();
	QCPP_DONEG();
}
} // namespace qct
