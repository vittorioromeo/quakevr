// cu_doors.cpp -- the game code of QuakeC's copper/cu_doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int cu_target2 = 4275;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int cu_target4 = 4277;
constexpr int takedamage = 59;
constexpr int health = 48;
constexpr int cu_target3 = 4276;
constexpr int target = 90;
constexpr int message = 99;
constexpr int cu_attack_finished = 4290;
constexpr int items = 58;
constexpr int touch = 42;
constexpr int cu_customflags = 4335;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int owner = 95;
constexpr int pos2 = 533;
constexpr int pos1 = 530;
constexpr int style = 461;
constexpr int cu_trigger_field = 4333;
constexpr int enemy = 75;
constexpr int targetname = 91;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int killtarget = 459;
constexpr int classname = 28;
constexpr int wait = 511;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int max_health = 79;
constexpr int speed = 470;
constexpr int speed2 = 1983;
constexpr int dmg = 518;
constexpr int lip = 528;
constexpr int use = 43;
constexpr int distance = 539;
constexpr int cu_th_die = 4287;
constexpr int blocked = 45;
constexpr int cu_lock = 4348;
constexpr int velocity = 16;
constexpr int cu_think1 = 4329;
constexpr int cu_th_pain = 4286;
constexpr int cu_t_width = 4331;
constexpr int cu_t_length = 4330;
constexpr int dest1 = 505;
constexpr int cu_dest2 = 4323;
constexpr int sounds = 100;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int oldorigin = 13;
constexpr int skin = 31;
} // namespace fld
namespace qb
{
constexpr int objerror = 10;
constexpr int find = 17;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int remove = 14;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_doors.qc:36
void cu_door_blocked ()
{
	QCPP_ENTERF(22344, 2);
	// VR_CU_ShaftBlocked(other); // QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked(G->other);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// if (self.wait >= 0 && !(self.spawnflags & cu_DOOR_CRUSHER))
	if (E(G->self)->wait >= 0.0f && !(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		// if (self.state == cu_STATE_DOWN)
		if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// cu_door_go_up ();
			qc::cu_door_go_up();
			// }
			QCPP_LEAVE(); return;
		}
		// cu_door_go_down ();
		qc::cu_door_go_down();
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:53
void cu_door_hit_top ()
{
	QCPP_ENTERF(22345, 6);
	int t0;
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = cu_STATE_TOP;
	QSETF(G->self, fld::state, 799987, 0.0f);
	// cu_SUB_UseTargetsAlt(cu_target2);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target2);
	// if (self.spawnflags & cu_DOOR_TOGGLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;  // don't come down automatically
		QCPP_LEAVE(); return;
	}
	// self.think = cu_door_go_down;
	QSETI(G->self, fld::think, 799996, G->cu_door_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 800001, QF(t0));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:65
void cu_door_hit_bottom ()
{
	QCPP_ENTERF(22346, 6);
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.frame = self.skin;
	QSETF(G->self, fld::frame, 800011, E(G->self)->skin);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 800013, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:74
void cu_door_go_down ()
{
	QCPP_ENTERF(22347, 6);
	// sound (self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 800027, G->TRUE_);
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 800030, E(G->self)->max_health);
	}
	// self.state = cu_STATE_DOWN;
	QSETF(G->self, fld::state, 800032, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_SUB_CalcMoveLight(self.pos2, self.pos1, self.speed2, cu_door_hit_bottom, cu_TRUE);
	qc::cu_SUB_CalcMoveLight(E(G->self)->pos2, E(G->self)->pos1, E(G->self)->speed2, G->cu_door_hit_bottom, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:90
void cu_door_go_up ()
{
	QCPP_ENTERF(22348, 3);
	float t0;
	// if (self.state == cu_STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// return;  // already going up
		QCPP_LEAVE(); return;
	}
	// if (self.state == cu_STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// if (self.spawnflags & cu_DOOR_TOGGLE)
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// return;  // don't come down automatically
			QCPP_LEAVE(); return;
		}
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 800058, t0);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// self.state = cu_STATE_UP;
	QSETF(G->self, fld::state, 800067, G->VR_ATT_DAGGER_);
	// cu_SUB_CalcMoveLight(self.pos1, self.pos2, self.speed, cu_door_hit_top, cu_FALSE);
	qc::cu_SUB_CalcMoveLight(E(G->self)->pos1, E(G->self)->pos2, E(G->self)->speed, G->cu_door_hit_top, G->cVR_OffHand);
	// self.frame = !self.skin;
	QSETF(G->self, fld::frame, 800077, !E(G->self)->skin);
	// if (!cu_SUB_UseTargetsAlt(target))
	t0 = qc::cu_SUB_UseTargetsAlt(fld::target);
	if (!QI(t0))
	{
		// cu_SUB_UseTargetsSilent(); // door messages are for when they *don't* open
		qc::cu_SUB_UseTargetsSilent();
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:121
void cu_door_fire ()
{
	QCPP_ENTERF(22349, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t2;
	int cu_oself = I(77380); // (read before written on a path: the VM's slot)
	int cu_starte, t0;
	// if (self.owner != self)
	if (E(G->self)->owner != G->self)
	{
		// objerror ("door_fire: self.owner != self");
		QBUILTIN(qb::objerror, QSTR(56690, "door_fire: self.owner != self"));
	}
	// if (self.items)
	if (E(G->self)->items != 0.0f)
	{
		// sound (self, cu_CHAN_BODY, self.noise4, 1, cu_ATTN_NORM); // was chan_voice, door move sound was cutting it off
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise4)), 1.0f, G->TRUE_);
	}
	// if (!( self.spawnflags & cu_DOOR_TOGGLE ) )
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)))
	{
		// self.message = cu_string_null;  // no more message
		QSETI(G->self, fld::message, 800102, G->cu_string_null);
		// else
		// cu_oself = self;
	}
	else
	{
		cu_oself = G->self;
		// if (self.state == cu_STATE_TOP || self.state == cu_STATE_UP )
		t0 = QI(E(G->self)->state == G->cVR_OffHand);
		if (!t0)
		{
			t1 = E(G->self)->state == G->VR_ATT_DAGGER_;
		}
		if (QF(t0) || t1)
		{
			// cu_starte = self;
			cu_starte = G->self;
			// cu_door_go_down ();
s800114:
			QCPP_LOOP(1);
			qc::cu_door_go_down();
			// self = self.enemy;
			G->self = E(G->self)->enemy;
			// } while ( (self != cu_starte) && (self != world) );
			if ((G->self != cu_starte) && (G->self != G->world)) goto s800114;
			// self = cu_oself;
			G->self = cu_oself;
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_starte = self;
	}
	cu_starte = G->self;
	// if ( !( self.spawnflags & cu_DOOR_TOGGLE ) ||
	t0 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
	if (!t0)
	{
		// ( self.spawnflags & cu_DOOR_TOGGLE && (self.state == cu_STATE_BOTTOM || (self.state == cu_STATE_DOWN && mapname != "udob4" ) ) ) )
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->self)->state == G->TRUE_ || ((E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && QCPP_SNE(G->mapname, QSTR(75924, "udob4")));
		}
		t1 = t1 && t2;
	}
	if (QF(t0) || t1)
	{
		// cu_door_go_up ();
s800142:
		QCPP_LOOP(1);
		qc::cu_door_go_up();
		// self = self.enemy;
		G->self = E(G->self)->enemy;
		// } while ( (self != cu_starte) && (self != world) );
		if ((G->self != cu_starte) && (G->self != G->world)) goto s800142;
	}
	// self = cu_oself;
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:165
void cu_door_use ()
{
	QCPP_ENTERF(22350, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!( self.spawnflags & cu_DOOR_TOGGLE ) )
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)))
	{
		// self.message = cu_string_null;   // door message are for touch only
		QSETI(G->self, fld::message, 800158, G->cu_string_null);
		// self.owner.message = cu_string_null;
		QSETI(E(G->self)->owner, fld::message, 800161, G->cu_string_null);
		// self.enemy.message = cu_string_null;
		QSETI(E(G->self)->enemy, fld::message, 800164, G->cu_string_null);
	}
	// self.takedamage = cu_DAMAGE_NO; // wil be reset upon return
	QSETF(G->self, fld::takedamage, 800166, 0.0f);
	// cu_SUB_CallAsSelf(cu_door_fire,self.owner);
	qc::cu_SUB_CallAsSelf(G->cu_door_fire, QI(QF(E(G->self)->owner)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:179
void cu_door_trigger_touch ()
{
	QCPP_ENTERF(22351, 3);
	float t0, t1;
	// if (other.health <= 0) return;
	if (E(G->other)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.movetype == cu_MOVETYPE_NOCLIP) return;
	if (E(G->other)->movetype == G->FL_CLIENT_)
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.cu_attack_finished) return;
	if (G->time < E(G->self)->cu_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.flags & cu_FL_MONSTER && other.enemy == world && other.goalentity == world) return;
	t0 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->other)->enemy == G->world;
	}
	if ((t0 && t1) && E(G->other)->goalentity == G->world)
	{
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + 1;
	QSETF(G->self, fld::cu_attack_finished, 800198, G->time + 1.0f);
	// cu_activator = other;
	G->cu_activator = G->other;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// cu_door_use ();
	qc::cu_door_use();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:194
void cu_door_killed ()
{
	QCPP_ENTERF(22352, 6);
	int cu_oself;
	// cu_oself = self;
	cu_oself = G->self;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 800207, E(G->self)->max_health);
	// cu_door_use ();
	qc::cu_door_use();
	// self = cu_oself;
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:205
void cu_door_force (int cu_d)
{
	QCPP_ENTERF(22353, 1);
	int cu_od;
	// cu_od = cu_d.owner;
	cu_od = E(cu_d)->owner;
	// cu_od.items = 0;
s800213:
	QCPP_LOOP(5);
	QSETF(cu_od, fld::items, 800213, 0.0f);
	// cu_od = cu_od.enemy;
	cu_od = E(cu_od)->enemy;
	// } while (cu_od != cu_d);
	if (cu_od != cu_d) goto s800213;
	// cu_SUB_CallAsSelf(cu_door_fire,cu_d.owner);
	qc::cu_SUB_CallAsSelf(G->cu_door_fire, QI(QF(E(cu_d)->owner)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:224
void cu_door_touch ()
{
	QCPP_ENTERF(22354, 1);
	float t0;
	int cu_t, t1;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self = self.owner;
	G->self = E(G->self)->owner;
	// if (self.cu_attack_finished > time)
	if (E(G->self)->cu_attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + 1;
	t1 = QCPP_ADDRESS(G->self, fld::cu_attack_finished, 800232);
	QCPP_STOREP(t1, QI(G->time + 1.0f));
	// if (self.message != cu_string_null && self.state == cu_STATE_BOTTOM && !(self.items))
	t0 = QCPP_SNE(E(G->self)->message, G->cu_string_null);
	if (QI(t0))
	{
		t1 = QI(E(G->self)->state == G->TRUE_);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!E(G->self)->items);
	}
	if (t0 && QF(t1))
	{
		// centerprint (other, self.message);
		qc::centerprint(G->other, QI(QF(E(G->self)->message)));
		// sound (other, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound(G->other, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	}
	// if (!self.items)
	if (!QI(E(G->self)->items))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( (self.items & other.items) != self.items || self.cu_customflags & cu_CFL_LOCKED )
	t0 = (float)((int)E(G->self)->items & (int)E(G->other)->items);
	t1 = QI(E(G->self)->items);
	t0 = t0 != QF(t1);
	if (!QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (t0 || QF(t1))
	{
		// centerprint (other, self.owner.message);
		qc::centerprint(G->other, QI(QF(E(E(G->self)->owner)->message)));
		// sound (self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.items & cu_IT_KEY1)
	if ((float)((int)E(G->self)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// cu_key_take_silver(other);
		qc::cu_key_take_silver(G->other);
		// else if (self.items & cu_IT_KEY2)
	}
	else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// cu_key_take_gold(other);
		qc::cu_key_take_gold(G->other);
		// else
		// other.items = other.items - self.items;
	}
	else
	{
		t0 = E(G->other)->items - E(G->self)->items;
		QSETF(G->other, fld::items, 800295, t0);
		// self.touch = cu_SUB_Null;
	}
	QSETI(G->self, fld::touch, 800297, G->cu_SUB_Null);
	// entity cu_t = self.enemy;
	cu_t = E(G->self)->enemy;
	// while (cu_t != self)// get paired doors
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_t != G->self)) break;
		// cu_t.touch = cu_SUB_Null;
		QSETI(cu_t, fld::touch, 800302, G->cu_SUB_Null);
		// cu_t = cu_t.enemy;
		cu_t = E(cu_t)->enemy;
	}
	// }
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_door_use ();
	qc::cu_door_use();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:278
void cu_door_lock (float cu_unlock)
{
	QCPP_ENTERF(22355, 2);
	int cu_c;
	// if (cu_unlock) cu_door_unlock_do(self);
	if (cu_unlock != 0.0f)
	{
		qc::cu_door_unlock_do(G->self);
		// else cu_door_lock_do(self);
	}
	else
	{
		qc::cu_door_lock_do(G->self);
		// cu_c = self.enemy;
	}
	cu_c = E(G->self)->enemy;
	// if (cu_c.targetname != self.targetname) // outer loop will find this one
s800317:
	QCPP_LOOP(4);
	if (QI(QCPP_SNE(E(cu_c)->targetname, E(G->self)->targetname)))
	{
		// if (cu_unlock) cu_door_unlock_do(cu_c);
		if (cu_unlock != 0.0f)
		{
			qc::cu_door_unlock_do(cu_c);
			// else cu_door_lock_do(cu_c);
		}
		else
		{
			qc::cu_door_lock_do(cu_c);
			// cu_c = cu_c.enemy;
		}
	}
	cu_c = E(cu_c)->enemy;
	// } while (cu_c != self);
	if (cu_c != G->self) goto s800317;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:295
void cu_door_lock_do (int cu_d)
{
	QCPP_ENTERF(22356, 4);
	float t0, t2;
	int cu_e, t1;
	// if (cu_d.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(cu_d)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_d.cu_customflags = cu_d.cu_customflags | cu_CFL_LOCKED;
	t1 = QCPP_ADDRESS(cu_d, fld::cu_customflags, 800339);
	QCPP_STOREP(t1, QI((float)((int)E(cu_d)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
	// if (cu_d.state != cu_STATE_BOTTOM && !(cu_d.spawnflags & cu_DOOR_TOGGLE || cu_d.wait == -1))
	t0 = E(cu_d)->state != G->TRUE_;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(cu_d)->spawnflags & (int)G->FL_MONSTER_));
		t2 = QF(t1) != 0.0f;
		if (!QI(t2))
		{
			t2 = E(cu_d)->wait == -1.0f;
		}
		t1 = QI(!(QF(t1) || t2));
	}
	if (t0 && QF(t1))
	{
		// cu_e = cu_d;
		cu_e = cu_d;
		// cu_SUB_CallAsSelf(cu_door_go_down,cu_e);
s800355:
		QCPP_LOOP(3);
		qc::cu_SUB_CallAsSelf(G->cu_door_go_down, cu_e);
		// cu_e = cu_e.enemy;
		cu_e = E(cu_e)->enemy;
		// while ( cu_e != cu_d && cu_e != world );
		if ((cu_e != cu_d) && (cu_e != G->world)) goto s800355;
	}
	// if (cu_d.max_health)
	if (E(cu_d)->max_health != 0.0f)
	{
		// cu_d.takedamage = cu_DAMAGE_NO;
		QSETF(cu_d, fld::takedamage, 800366, 0.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else./ if (cu_d.owner.cu_trigger_field)
	if (E(E(cu_d)->owner)->cu_trigger_field)
	{
		// cu_d.owner.cu_trigger_field.touch = cu_SUB_Null;
		QSETI(E(E(cu_d)->owner)->cu_trigger_field, fld::touch, 800374, G->cu_SUB_Null);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:327
void cu_door_unlock_do (int cu_d)
{
	QCPP_ENTERF(22357, 3);
	// if (!(cu_d.cu_customflags & cu_CFL_LOCKED))
	if (!QI((float)((int)E(cu_d)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_d.cu_customflags = cu_not(cu_d.cu_customflags, cu_CFL_LOCKED);
	F(OFS_RETURN) = qc::cu_not(E(cu_d)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	QSETF(cu_d, fld::cu_customflags, 800384, F(OFS_RETURN));
	// if (cu_d.max_health)
	if (E(cu_d)->max_health != 0.0f)
	{
		// cu_d.takedamage = cu_DAMAGE_YES;
		QSETF(cu_d, fld::takedamage, 800389, G->TRUE_);
		// cu_d.health = cu_d.max_health;
		QSETF(cu_d, fld::health, 800392, E(cu_d)->max_health);
		// }
		QCPP_LEAVE(); return;
	}
	// else./ if (cu_d.owner.cu_trigger_field)
	if (E(E(cu_d)->owner)->cu_trigger_field)
	{
		// cu_d.owner.cu_trigger_field.touch = cu_door_trigger_touch;
		QSETI(E(E(cu_d)->owner)->cu_trigger_field, fld::touch, 800400, G->cu_door_trigger_touch);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:350
float cu_door_getslocked (int cu_d)
{
	QCPP_ENTERF(22358, 3);
	float cu_found;
	int cu_t;
	// if (cu_d.targetname == cu_string_null)
	if (QCPP_SEQ(E(cu_d)->targetname, G->cu_string_null))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// float cu_found = cu_FALSE;
	cu_found = 0.0f;
	// cu_t = find(world, target, cu_d.targetname);
	cu_t = QBUILTINI(qb::find, G->world, fld::target, QF(E(cu_d)->targetname));
	// while (cu_t) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_t) break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI(QCPP_SNE(E(cu_t)->classname, QSTR(75925, "target_lock"))))
		{
			return QRET(0.0f);
		}
		// cu_t = find(cu_t, target, cu_d.targetname);
		cu_t = QBUILTINI(qb::find, cu_t, fld::target, QF(E(cu_d)->targetname));
	}
	// }
	// cu_t = find(world, cu_target2, cu_d.targetname);
	cu_t = QBUILTINI(qb::find, G->world, fld::cu_target2, QF(E(cu_d)->targetname));
	// while (cu_t) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_t) break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI(QCPP_SNE(E(cu_t)->classname, QSTR(75925, "target_lock"))))
		{
			return QRET(0.0f);
		}
		// cu_t = find(cu_t, cu_target2, cu_d.targetname);
		cu_t = QBUILTINI(qb::find, cu_t, fld::cu_target2, QF(E(cu_d)->targetname));
	}
	// }
	// cu_t = find(world, cu_target3, cu_d.targetname);
	cu_t = QBUILTINI(qb::find, G->world, fld::cu_target3, QF(E(cu_d)->targetname));
	// while (cu_t) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_t) break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI(QCPP_SNE(E(cu_t)->classname, QSTR(75925, "target_lock"))))
		{
			return QRET(0.0f);
		}
		// cu_t = find(cu_t, cu_target3, cu_d.targetname);
		cu_t = QBUILTINI(qb::find, cu_t, fld::cu_target3, QF(E(cu_d)->targetname));
	}
	// }
	// cu_t = find(world, cu_target4, cu_d.targetname);
	cu_t = QBUILTINI(qb::find, G->world, fld::cu_target4, QF(E(cu_d)->targetname));
	// while (cu_t) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_t) break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI(QCPP_SNE(E(cu_t)->classname, QSTR(75925, "target_lock"))))
		{
			return QRET(0.0f);
		}
		// cu_t = find(cu_t, cu_target4, cu_d.targetname);
		cu_t = QBUILTINI(qb::find, cu_t, fld::cu_target4, QF(E(cu_d)->targetname));
	}
	// }
	// return cu_found; // no targeters has to be FALSE
	return QRET(cu_found);
}

// copper/cu_doors.qc:392
int cu_door_spawn_field (glm::vec3 cu_fmins, glm::vec3 cu_fmaxs)
{
	QCPP_ENTERF(22359, 1);
	int cu_trigger;
	glm::vec3 cu_t1, cu_t2;
	// cu_trigger = spawn();
	cu_trigger = QBUILTINI(qb::spawn);
	// cu_trigger.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_trigger, fld::movetype, 800479, 0.0f);
	// cu_trigger.solid = cu_SOLID_TRIGGER;
	QSETF(cu_trigger, fld::solid, 800481, G->TRUE_);
	// cu_trigger.owner = self;
	QSETI(cu_trigger, fld::owner, 800483, G->self);
	// cu_trigger.touch = cu_door_trigger_touch;
	QSETI(cu_trigger, fld::touch, 800485, G->cu_door_trigger_touch);
	// cu_t1 = cu_fmins;
	cu_t1 = cu_fmins;
	// cu_t2 = cu_fmaxs;
	cu_t2 = cu_fmaxs;
	// setsize (cu_trigger, cu_t1 - '60 60 8', cu_t2 + '60 60 8');
	QBUILTIN(qb::setsize, cu_trigger, cu_t1 - glm::vec3(60.0f, 60.0f, 8.0f), cu_t2 + glm::vec3(60.0f, 60.0f, 8.0f));
	// return (cu_trigger);
	return QRET(cu_trigger);
}

// copper/cu_doors.qc:409
void cu_door_finalize (glm::vec3 cu_cmins, glm::vec3 cu_cmaxs)
{
	QCPP_ENTERF(22360, 1);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_t;
	// cu_t = self;
	cu_t = G->self;
	// if (cu_t.spawnflags & cu_DOOR_START_OPEN)
s800497:
	QCPP_LOOP(4);
	if ((float)((int)E(cu_t)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin (cu_t, cu_t.pos2);
		QBUILTIN(qb::setorigin, cu_t, E(cu_t)->pos2);
		// cu_t.pos2 = cu_t.pos1;
		QSETV3(cu_t, fld::pos2, 800505, E(cu_t)->pos1);
		// cu_t.pos1 = cu_t.origin;
		QSETV3(cu_t, fld::pos1, 800508, E(cu_t)->origin);
	}
	// cu_t = cu_t.enemy;
	cu_t = E(cu_t)->enemy;
	// } while (cu_t != self);
	if (cu_t != G->self) goto s800497;
	// if (self.items)
	if (E(G->self)->items != 0.0f)
	{
		// cu_door_key_init();
		qc::cu_door_key_init();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.style < 0)
	if (E(G->self)->style < 0.0f)
	{
		// self.style *= -1;
		QSETF(G->self, fld::style, 800523, E(G->self)->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		t1 = QCPP_ADDRESS(G->self, fld::cu_customflags, 800527);
		QCPP_STOREP(t1, QI((float)((int)E(G->self)->cu_customflags | (int)G->TRUE_)));
	}
	// if (self.spawnflags & cu_DOOR_START_OPEN)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.cu_customflags & cu_CFL_INVLIGHT)
		if ((float)((int)E(G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
		{
			// self.cu_customflags -= cu_CFL_INVLIGHT;
			t1 = QCPP_ADDRESS(G->self, fld::cu_customflags, 800539);
			QCPP_STOREP(t1, QI(E(G->self)->cu_customflags - G->TRUE_));
			// else
			// self.cu_customflags |= cu_CFL_INVLIGHT;
		}
		else
		{
			t1 = QCPP_ADDRESS(G->self, fld::cu_customflags, 800544);
			QCPP_STOREP(t1, QI((float)((int)E(G->self)->cu_customflags | (int)G->TRUE_)));
			// cu_bmodel_lightstyle(self, 1);
		}
	}
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// if (self.health)
	if (E(G->self)->health != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null)))
	{
		// if (!cu_door_getslocked(self) || self.spawnflags & cu_DOOR_TOGGLE)
		t0 = !qc::cu_door_getslocked(G->self);
		if (!QI(t0))
		{
			t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
		}
		if (t0 || QF(t1))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// self.cu_trigger_field = cu_door_spawn_field(cu_cmins, cu_cmaxs);
	}
	I(OFS_RETURN) = qc::cu_door_spawn_field(cu_cmins, cu_cmaxs);
	QSETI(G->self, fld::cu_trigger_field, 800568, I(OFS_RETURN));
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// cu_door_lock(cu_FALSE);
		qc::cu_door_lock(G->cVR_OffHand);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:459
float cu_door_can_link (int cu_door, int cu_master)
{
	QCPP_ENTERF(22361, 2);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (cu_door == cu_master) return cu_TRUE; // first door
	if (cu_door == cu_master)
	{
		return QRET(G->TRUE_);
	}
	// if (cu_door.enemy) return cu_FALSE; // already linked
	if (E(cu_door)->enemy)
	{
		return QRET(0.0f);
	}
	// if (cu_door.spawnflags & cu_DOOR_DONT_LINK) return cu_FALSE; // will finalize itself later
	if ((float)((int)E(cu_door)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		return QRET(0.0f);
	}
	// if (cu_door.targetname != cu_string_null && cu_master.targetname != cu_string_null && cu_master.targetname != cu_door.targetname)
	t0 = QCPP_SNE(E(cu_door)->targetname, G->cu_string_null);
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(cu_master)->targetname, G->cu_string_null));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(cu_master)->targetname, E(cu_door)->targetname));
	}
	if (t0 && QF(t1))
	{
		// return cu_FALSE; // part of different systems, might only touch coincidentally
		return QRET(0.0f);
	}
	// if (cu_door.items && cu_master.items && !(cu_master.items & cu_door.items))
	t0 = E(cu_door)->items;
	t1 = QI(E(cu_master)->items);
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!(float)((int)E(cu_master)->items & (int)E(cu_door)->items));
	}
	if (t0 && QF(t1))
	{
		// return cu_FALSE; // different items requirements
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_doors.qc:479
void cu_door_link ()
{
	QCPP_ENTERF(22362, 2);
	int t7 = I(87872); // (read before written on a path: the VM's slot)
	int cu_t, cu_masterdoor, t0;
	glm::vec3 cu_cmins, cu_cmaxs;
	// if (self.enemy)
	if (E(G->self)->enemy)
	{
		// return;  // already linked by another door
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_DOOR_DONT_LINK)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		QSETI(G->self, fld::enemy, 800621, G->self);
		QSETI(G->self, fld::owner, 800623, G->self);
		// cu_door_finalize(self.mins, self.maxs);
		qc::cu_door_finalize(E(G->self)->mins, E(G->self)->maxs);
		// return;  // don't want to link this door
		QCPP_LEAVE(); return;
	}
	// cu_cmins = self.mins;
	cu_cmins = E(G->self)->mins;
	// cu_cmaxs = self.maxs;
	cu_cmaxs = E(G->self)->maxs;
	// cu_masterdoor = self;
	cu_masterdoor = G->self;
	// cu_t = self;
	cu_t = G->self;
	// self.owner = cu_masterdoor;
s800633:
	QCPP_LOOP(4);
	QSETI(G->self, fld::owner, 800633, cu_masterdoor);
	// if (self != cu_masterdoor)
	t0 = QI(G->self != cu_masterdoor);
	if (t0)
	{
		// if ((self.targetname != cu_string_null && cu_masterdoor.targetname == cu_string_null) ||
		t0 = QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null));
		if (t0)
		{
			t7 = QI(QCPP_SEQ(E(cu_masterdoor)->targetname, G->cu_string_null));
		}
		t0 = QI(QF(t0) && QF(t7));
		if (!t0)
		{
			// self.targetname == cu_masterdoor.targetname)
			t7 = QI(QCPP_SEQ(E(G->self)->targetname, E(cu_masterdoor)->targetname));
		}
		if (QF(t0) || QF(t7))
		{
			// cu_masterdoor.targetname = self.targetname;
			t7 = QCPP_ADDRESS(cu_masterdoor, fld::targetname, 800650);
			QCPP_STOREP(t7, E(G->self)->targetname);
			// self.targetname = cu_string_null;
			QSETI(G->self, fld::targetname, 800652, G->cu_string_null);
		}
		// if (self.items) // keylocked
		if (E(G->self)->items != 0.0f)
		{
			// cu_masterdoor.items |= self.items;
			t0 = QI((float)((int)E(cu_masterdoor)->items | (int)E(G->self)->items));
			QSETF(cu_masterdoor, fld::items, 800660, QF(t0));
			// cu_masterdoor.noise3 = self.noise3;
			QSETI(cu_masterdoor, fld::noise3, 800663, E(G->self)->noise3);
			// cu_masterdoor.noise4 = self.noise4;
			t7 = QCPP_ADDRESS(cu_masterdoor, fld::noise4, 800666);
			QCPP_STOREP(t7, E(G->self)->noise4);
		}
		// if (self.health != 0 && cu_masterdoor.health == 0)
		t0 = QI(E(G->self)->health != 0.0f);
		if (t0)
		{
			t7 = QI(E(cu_masterdoor)->health == 0.0f);
		}
		if (QF(t0) && QF(t7))
		{
			// cu_masterdoor.health = self.health;
			t7 = QCPP_ADDRESS(cu_masterdoor, fld::health, 800676);
			QCPP_STOREP(t7, QI(E(G->self)->health));
		}
		// cu_SUB_MergeTargets(cu_masterdoor);
		qc::cu_SUB_MergeTargets(cu_masterdoor);
		// self.target = cu_string_null;
		QSETI(G->self, fld::target, 800680, G->cu_string_null);
		// self.cu_target2 = cu_string_null;
		QSETI(G->self, fld::cu_target2, 800682, G->cu_string_null);
		// self.cu_target3 = cu_string_null;
		QSETI(G->self, fld::cu_target3, 800684, G->cu_string_null);
		// self.cu_target4 = cu_string_null;
		QSETI(G->self, fld::cu_target4, 800686, G->cu_string_null);
		// self.killtarget = cu_string_null;
		QSETI(G->self, fld::killtarget, 800688, G->cu_string_null);
		// if (self.message != cu_string_null && cu_masterdoor.message == cu_string_null)
		t0 = QI(QCPP_SNE(E(G->self)->message, G->cu_string_null));
		if (t0)
		{
			t7 = QI(QCPP_SEQ(E(cu_masterdoor)->message, G->cu_string_null));
		}
		t0 = QI(QF(t0) && QF(t7));
		if (t0)
		{
			// cu_masterdoor.message = self.message;
			t0 = E(G->self)->message;
			t7 = QCPP_ADDRESS(cu_masterdoor, fld::message, 800698);
			QCPP_STOREP(t7, t0);
		}
		// cu_t = find (cu_t, classname, self.classname);
	}
s800700:
	QCPP_LOOP(4);
	cu_t = QBUILTINI(qb::find, cu_t, fld::classname, QF(E(G->self)->classname));
	// } while (cu_t && (!cu_door_can_link(cu_t,cu_masterdoor) || !cu_EntitiesTouching(self,cu_t)));
	if (cu_t)
	{
		t0 = QI(!qc::cu_door_can_link(cu_t, cu_masterdoor));
		if (!t0)
		{
			t7 = QI(!qc::cu_EntitiesTouching(G->self, cu_t));
		}
		t0 = QI(QF(t0) || QF(t7));
	}
	t0 = QI(QF(cu_t) && QF(t0));
	if (t0) goto s800700;
	// if (!cu_t)
	if (!cu_t)
	{
		// self.enemy = cu_masterdoor;  // make the chain a loop
		QSETI(G->self, fld::enemy, 800719, cu_masterdoor);
		// self = self.owner;
		G->self = E(G->self)->owner;
		// cu_door_finalize(cu_cmins, cu_cmaxs);
		qc::cu_door_finalize(cu_cmins, cu_cmaxs);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_t;
	QSETI(G->self, fld::enemy, 800726, cu_t);
	// self = cu_t;
	G->self = cu_t;
	// cu_cmins_x = cu_min(cu_t.mins_x, cu_cmins_x);
	cu_cmins.x = qc::cu_min(E(cu_t)->mins.x, cu_cmins.x);
	// cu_cmins_y = cu_min(cu_t.mins_y, cu_cmins_y);
	cu_cmins.y = qc::cu_min(E(cu_t)->mins.y, cu_cmins.y);
	// cu_cmins_z = cu_min(cu_t.mins_z, cu_cmins_z);
	cu_cmins.z = qc::cu_min(E(cu_t)->mins.z, cu_cmins.z);
	// cu_cmaxs_x = cu_max(cu_t.maxs_x, cu_cmaxs_x);
	cu_cmaxs.x = qc::cu_max(E(cu_t)->maxs.x, cu_cmaxs.x);
	// cu_cmaxs_y = cu_max(cu_t.maxs_y, cu_cmaxs_y);
	cu_cmaxs.y = qc::cu_max(E(cu_t)->maxs.y, cu_cmaxs.y);
	// cu_cmaxs_z = cu_max(cu_t.maxs_z, cu_cmaxs_z);
	cu_cmaxs.z = qc::cu_max(E(cu_t)->maxs.z, cu_cmaxs.z);
	// } while (cu_t);
	if (cu_t) goto s800633;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:558
void cu_LinkDoors ()
{
	QCPP_ENTERF(22363, 1);
	// void() cu_LinkDoors = {cu_door_link();}
	QCPP_CALL(800755, 0, qct::cu_door_link);
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:561
void cu_door_key_init ()
{
	QCPP_ENTERF(22364, 3);
	int cu_t;
	// if (self.message == cu_string_null)
	if (QCPP_SEQ(E(G->self)->message, G->cu_string_null))
	{
		// if (self.items & cu_IT_KEY1)
		if ((float)((int)E(G->self)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			// if (world.worldtype == 2)
			switch (qcpp_case(E(G->world)->worldtype))
			{
			case 2:
				// self.message = "You need the Silver Keycard";
				QSETI(G->self, fld::message, 800767, QSTR(75926, "You need the Silver Keycard"));
				// else if (world.worldtype == 1)
				break;
			case 1:
				// self.message = "You need the Silver Runekey";
				QSETI(G->self, fld::message, 800773, QSTR(75927, "You need the Silver Runekey"));
				// else if (world.worldtype == 0)
				break;
			case 0:
				// self.message = "You need the Silver Key";
				QSETI(G->self, fld::message, 800779, QSTR(75928, "You need the Silver Key"));
				break;
			}
			// else if (self.items & cu_IT_KEY2)
		}
		else if ((float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// if (world.worldtype == 2)
			switch (qcpp_case(E(G->world)->worldtype))
			{
			case 2:
				// self.message = "You need the Gold Keycard";
				QSETI(G->self, fld::message, 800789, QSTR(75929, "You need the Gold Keycard"));
				// else if (world.worldtype == 1)
				break;
			case 1:
				// self.message = "You need the Gold Runekey";
				QSETI(G->self, fld::message, 800795, QSTR(75930, "You need the Gold Runekey"));
				// else if (world.worldtype == 0)
				break;
			case 0:
				// self.message = "You need the Gold Key";
				QSETI(G->self, fld::message, 800801, QSTR(75931, "You need the Gold Key"));
				break;
			}
			// if (self.items)
		}
	}
	if (E(G->self)->items != 0.0f)
	{
		// if (self.owner != self)
		if (E(G->self)->owner != G->self)
		{
			// self.noise3 = self.owner.noise3;
			QSETI(G->self, fld::noise3, 800811, E(E(G->self)->owner)->noise3);
			// self.noise4 = self.owner.noise4;
			QSETI(G->self, fld::noise4, 800815, E(E(G->self)->owner)->noise4);
		}
		// entity cu_t = self;
		cu_t = G->self;
		// cu_t.wait = -1;
s800818:
		QCPP_LOOP(5);
		QSETF(cu_t, fld::wait, 800818, -1.0f);
		// cu_t = cu_t.enemy;
		cu_t = E(cu_t)->enemy;
		// } while (cu_t != self);
		if (cu_t != G->self) goto s800818;
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:602
void cu_door_set_sound (int cu_nois, int cu_path)
{
	QCPP_ENTERF(22365, 3);
	// if (self.cu_nois == cu_string_null) self.cu_nois = cu_path;
	if (QCPP_SEQ(QCPP_LOAD(G->self, cu_nois), G->cu_string_null))
	{
		QSETI(G->self, cu_nois, 800827, cu_path);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:607
void cu_door_sounds_init ()
{
	QCPP_ENTERF(22366, 4);
	// if (self.items & (cu_IT_KEY1 | cu_IT_KEY2))
	if ((float)((int)E(G->self)->items & (int)393216.0f) != 0.0f)
	{
		// if (world.worldtype == 1)
		if (E(G->world)->worldtype == 1.0f)
		{
			// cu_door_set_sound(noise3, "doors/runetry.wav");
			qc::cu_door_set_sound(fld::noise3, QSTR(55512, "doors/runetry.wav"));
			// cu_door_set_sound(noise4, "doors/runeuse.wav");
			qc::cu_door_set_sound(fld::noise4, QSTR(55513, "doors/runeuse.wav"));
			// else if (world.worldtype == 2)
		}
		else if (E(G->world)->worldtype == 2.0f)
		{
			// cu_door_set_sound(noise3, "doors/basetry.wav");
			qc::cu_door_set_sound(fld::noise3, QSTR(55510, "doors/basetry.wav"));
			// cu_door_set_sound(noise4, "doors/baseuse.wav");
			qc::cu_door_set_sound(fld::noise4, QSTR(55511, "doors/baseuse.wav"));
			// else
			// cu_door_set_sound(noise3, "doors/medtry.wav");
		}
		else
		{
			qc::cu_door_set_sound(fld::noise3, QSTR(55514, "doors/medtry.wav"));
			// cu_door_set_sound(noise4, "doors/meduse.wav");
			qc::cu_door_set_sound(fld::noise4, QSTR(55515, "doors/meduse.wav"));
			// else
			// if (world.worldtype == 2)
		}
	}
	else
	{
		if (E(G->world)->worldtype == 2.0f)
		{
			// cu_door_set_sound(noise3, "doors/locked5.wav");
			qc::cu_door_set_sound(fld::noise3, QSTR(75932, "doors/locked5.wav"));
			// else
			// cu_door_set_sound(noise3, "doors/locked4.wav");
		}
		else
		{
			qc::cu_door_set_sound(fld::noise3, QSTR(75933, "doors/locked4.wav"));
			// cu_door_set_sound(noise4, "misc/null.wav");
		}
		qc::cu_door_set_sound(fld::noise4, QSTR(54326, "misc/null.wav"));
		// if (self.sounds == 0)
	}
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 0:
		// cu_door_set_sound(noise1, "misc/null.wav");
		qc::cu_door_set_sound(fld::noise1, QSTR(54326, "misc/null.wav"));
		// cu_door_set_sound(noise2, "misc/null.wav");
		qc::cu_door_set_sound(fld::noise2, QSTR(54326, "misc/null.wav"));
		// else if (self.sounds == 1)
		break;
	case 1:
		// cu_door_set_sound(noise1, "doors/drclos4.wav");
		qc::cu_door_set_sound(fld::noise1, QSTR(55537, "doors/drclos4.wav"));
		// cu_door_set_sound(noise2, "doors/doormv1.wav");
		qc::cu_door_set_sound(fld::noise2, QSTR(55538, "doors/doormv1.wav"));
		// else if (self.sounds == 2)
		break;
	case 2:
		// cu_door_set_sound(noise1, "doors/hydro2.wav");
		qc::cu_door_set_sound(fld::noise1, QSTR(56703, "doors/hydro2.wav"));
		// cu_door_set_sound(noise2, "doors/hydro1.wav");
		qc::cu_door_set_sound(fld::noise2, QSTR(56702, "doors/hydro1.wav"));
		// else if (self.sounds == 3)
		break;
	case 3:
		// cu_door_set_sound(noise1, "doors/stndr2.wav");
		qc::cu_door_set_sound(fld::noise1, QSTR(56705, "doors/stndr2.wav"));
		// cu_door_set_sound(noise2, "doors/stndr1.wav");
		qc::cu_door_set_sound(fld::noise2, QSTR(56704, "doors/stndr1.wav"));
		// else if (self.sounds == 4)
		break;
	case 4:
		// cu_door_set_sound(noise1, "doors/ddoor2.wav");
		qc::cu_door_set_sound(fld::noise1, QSTR(56707, "doors/ddoor2.wav"));
		// cu_door_set_sound(noise2, "doors/ddoor1.wav");
		qc::cu_door_set_sound(fld::noise2, QSTR(56706, "doors/ddoor1.wav"));
		// else if (self.sounds == 5)
		break;
	case 5:
		// cu_door_set_sound(noise1, "doors/drclos4.wav");
		qc::cu_door_set_sound(fld::noise1, QSTR(55537, "doors/drclos4.wav"));
		// cu_door_set_sound(noise2, "doors/winch2.wav");
		qc::cu_door_set_sound(fld::noise2, QSTR(56709, "doors/winch2.wav"));
		// else if (self.sounds == 6)
		break;
	case 6:
		// cu_door_set_sound(noise1, "doors/basesec2.wav");
		qc::cu_door_set_sound(fld::noise1, QSTR(56713, "doors/basesec2.wav"));
		// cu_door_set_sound(noise2, "doors/basesec1.wav");
		qc::cu_door_set_sound(fld::noise2, QSTR(56712, "doors/basesec1.wav"));
		break;
	}
	// cu_precache_sound_safe(self.noise1);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise1)));
	// cu_precache_sound_safe(self.noise2);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise2)));
	// cu_precache_sound_safe(self.noise3);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise3)));
	// cu_precache_sound_safe(self.noise4);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise4)));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_door (0 .5 .8) ? START_OPEN ? DONT_LINK GOLD_KEY SILVER_KEY TOGGLE CRUSHER
Door. Opens; closes. 
If two doors touch, they are assumed to be connected and operate as a unit. Targets, targetnames, and the Crusher and Toggle spawnflags are safely shared between linked doors automatically.
Doors will not link if either has the "dont_link" spawnflag, if they have different targetnames, or different key requirements.

SPAWNFLAGS
"start_open" causes the door to move to its destination when spawned, and operate in reverse. It is used to temporarily or permanently close off an area when triggered (not usefull for touch or takedamage doors).
"dont_link" don't link to any touching doors
"toggle" causes the door to wait in both the start and end states for a trigger event.
"crusher" do not reverse when blocked

Key doors are always wait -1.

"message"	is printed when the door is touched if it is a trigger door and it hasn't been fired yet.  if locked, will print this instead of default silver/gold message.
"angle"		determines the opening direction
"targetname" if set, no touch field will be spawned and a remote button or trigger activates the door, unless the door is only targeted by a target_lock.
"health"	if set, door must be shot open
"speed"		movement speed (100 default)
"speed2"	make close speed different from open speed
"wait"		wait before returning (3 default, -1 = never return)
"lip"		lip remaining at end of move (8 default)
"distance"	specify movement distance directly, overrides lip (-1 to explicitly not move)
"dmg"		damage to inflict when blocked (2 default)
"noise1-4"	override stop/open/locked/unlocked sounds, respectively
"sounds"
0) silent
1) stone
2) base
3) stone chain
4) hissy metal
5) winchy secret door
6) base secret door

Alt Target Pattern: 'target' when starting to open, 'target2' when opened, 'target3' when starting to close, 'target4' when closed.
*/
// copper/cu_doors.qc:760
void cu_func_door ()
{
	QCPP_ENTERF(22367, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_SetMovedir ();
	qc::cu_SetMovedir();
	// self.max_health = self.health;
	QSETF(G->self, fld::max_health, 800958, E(G->self)->health);
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 100;
		QSETF(G->self, fld::speed, 800962, 100.0f);
	}
	// if (!self.speed2)
	if (!QI(E(G->self)->speed2))
	{
		// self.speed2 = self.speed;
		QSETF(G->self, fld::speed2, 800967, E(G->self)->speed);
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 2.0f);
	QSETF(G->self, fld::dmg, 800972, F(OFS_RETURN));
	// if (!self.lip)
	if (!QI(E(G->self)->lip))
	{
		// self.lip = 8;
		QSETF(G->self, fld::lip, 800976, 8.0f);
	}
	// if (self.spawnflags & cu_DOOR_SILVER_KEY)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.items = cu_IT_KEY1;
		QSETF(G->self, fld::items, 800982, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// self.wait = -1;
		QSETF(G->self, fld::wait, 800984, -1.0f);
		// else if (self.spawnflags & cu_DOOR_GOLD_KEY)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.items = cu_IT_KEY2;
		QSETF(G->self, fld::items, 800991, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// self.wait = -1;
		QSETF(G->self, fld::wait, 800993, -1.0f);
	}
	// cu_door_sounds_init();
	qc::cu_door_sounds_init();
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 3;
		QSETF(G->self, fld::wait, 800998, 3.0f);
	}
	// if (self.spawnflags & 128)
	if ((float)((int)E(G->self)->spawnflags & (int)128.0f) != 0.0f)
	{
		// self.use = cu_func_door_spawn;
		QSETI(G->self, fld::use, 801004, G->cu_func_door_spawn);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_func_door_spawn();
	qc::cu_func_door_spawn();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:799
void cu_func_door_spawn ()
{
	QCPP_ENTERF(22368, 7);
	int t0;
	glm::vec3 v0;
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 801009, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 801011, G->AID_PLASMA_);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// cu_BoundsAngleSize( self.movedir, self.size ) - self.lip);
	F(OFS_RETURN) = qc::cu_BoundsAngleSize(E(G->self)->movedir, E(G->self)->size);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->distance, F(OFS_RETURN) - E(G->self)->lip);
	QSETF(G->self, fld::distance, 801027, F(OFS_RETURN));
	// if (self.pos1 && self.pos2)
	v0 = E(G->self)->pos1;
	t0 = QI(qdot(v0, v0));
	v0 = E(G->self)->pos2;
	if (QF(t0) && qdot(v0, v0))
	{
		// setorigin(self, self.pos1);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
		// else
		// self.pos1 = self.origin;
	}
	else
	{
		QSETV3(G->self, fld::pos1, 801041, E(G->self)->origin);
		// self.pos2 = self.pos1 + self.movedir * self.distance;
		v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(G->self)->distance);
		QSETV3(G->self, fld::pos2, 801048, v0);
		// self.state = cu_STATE_BOTTOM;
	}
	QSETF(G->self, fld::state, 801050, G->TRUE_);
	// if (self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 801055, G->TRUE_);
		// self.cu_th_die = cu_door_killed;
		QSETI(G->self, fld::cu_th_die, 801057, G->cu_door_killed);
	}
	// self.blocked = cu_door_blocked;
	QSETI(G->self, fld::blocked, 801059, G->cu_door_blocked);
	// self.use = cu_door_use;
	QSETI(G->self, fld::use, 801061, G->cu_door_use);
	// self.touch = cu_door_touch;
	QSETI(G->self, fld::touch, 801063, G->cu_door_touch);
	// self.cu_lock = cu_door_lock;
	QSETI(G->self, fld::cu_lock, 801065, G->cu_door_lock);
	// if (self.spawnflags & cu_DOOR_DONT_LINK)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		QSETI(G->self, fld::enemy, 801071, G->self);
		QSETI(G->self, fld::owner, 801073, G->self);
		// cu_door_finalize(self.mins, self.maxs);
		qc::cu_door_finalize(E(G->self)->mins, E(G->self)->maxs);
		// return;  // don't want to link this door
		QCPP_LEAVE(); return;
	}
	// self.think = cu_door_link;
	QSETI(G->self, fld::think, 801079, G->cu_door_link);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 801083, E(G->self)->ltime + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:867
void cu_secretdoor_use ()
{
	QCPP_ENTERF(22369, 7);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 801087, E(G->self)->max_health);
	// if (self.origin != self.oldorigin)
	if (qvne(E(G->self)->origin, E(G->self)->oldorigin))
	{
		// cu_secret_door_force(self);
		qc::cu_secret_door_force(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.message = cu_string_null;  // no more message
	QSETI(G->self, fld::message, 801096, G->cu_string_null);
	// cu_SUB_UseTargetsSilent();    // fire all targets / killtargets
	qc::cu_SUB_UseTargetsSilent();
	// if (!(self.spawnflags & cu_SECRET_NO_SHOOT))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_)))
	{
		// self.takedamage = cu_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 801102, 0.0f);
	}
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 801104, glm::vec3(0.0f, 0.0f, 0.0f));
	// cu_secretdoor_move0();
	qc::cu_secretdoor_move0();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:893
void cu_secret_door_force (int cu_door)
{
	QCPP_ENTERF(22370, 5);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int cu_oself, t0;
	// cu_oself = self;
	cu_oself = G->self;
	// self = cu_door;
	G->self = cu_door;
	// if (self.think == cu_secretdoor_move4) // waiting in open pos, extend timer
	if (E(G->self)->think == G->cu_secretdoor_move4)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = QI(E(G->self)->ltime + E(G->self)->wait);
		QSETF(G->self, fld::nextthink, 801116, QF(t0));
		// else if (self.cu_think1 == cu_secretdoor_move5) // 2nd reverse move in progress or done
	}
	else if (E(G->self)->cu_think1 == G->cu_secretdoor_move5)
	{
		// cu_secretdoor_move2(); // restart 2nd open move
		qc::cu_secretdoor_move2();
		// else if (self.think == cu_secretdoor_move6 || self.origin == self.oldorigin) // 1st reverse move in progress or done
	}
	else
	{
		t0 = QI(E(G->self)->think == G->cu_secretdoor_move6);
		if (!t0)
		{
			t1 = qveq(E(G->self)->origin, E(G->self)->oldorigin);
		}
		if (QF(t0) || t1)
		{
			// cu_secretdoor_move0(); // restart 1st open move
			qc::cu_secretdoor_move0();
		}
		// self = cu_oself;
	}
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:913
void cu_secretdoor_pain (int cu_attacker, float)
{
	QCPP_ENTERF(22371, 3);
	// if (cu_attacker.classname != "player") return; // no monsters opening secrets for you
	if (QI(QCPP_SNE(E(cu_attacker)->classname, QSTR(53483, "player"))))
	{
		QCPP_LEAVE(); return;
	}
	// cu_secretdoor_use();
	qc::cu_secretdoor_use();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:921
void cu_secret_shadowmonitor_go ()
{
	QCPP_ENTERF(22372, 7);
	float cu_done = F(77383); // (read before written on a path: the VM's slot)
	float cu_opac, t0, t1;
	int cu_o;
	glm::vec3 cu_mv, cu_p;
	// entity cu_o = self.owner;
	cu_o = E(G->self)->owner;
	// self.nextthink = time + cu_min(0.05, (cu_o.nextthink - cu_o.ltime));
	F(OFS_RETURN) = qc::cu_min(0.0500000007f, E(cu_o)->nextthink - E(cu_o)->ltime);
	t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 801149));
	QCPP_STOREP(QI(t1), QI(G->time + F(OFS_RETURN)));
	// if (cu_o.think == cu_secretdoor_move2 || cu_o.think == cu_secretdoor_move6)
	t0 = E(cu_o)->think == G->cu_secretdoor_move2;
	if (!QI(t0))
	{
		t1 = E(cu_o)->think == G->cu_secretdoor_move6;
	}
	if (t0 || t1)
	{
		// cu_opac = 1;
		cu_opac = 1.0f;
		// cu_done = cu_TRUE;
		cu_done = G->TRUE_;
		// else if (cu_o.think == cu_SUB_Null)
	}
	else if (E(cu_o)->think == G->cu_SUB_Null)
	{
		// cu_opac = 0;
		cu_opac = 0.0f;
		// if (cu_o.wait == -1)
		if (E(cu_o)->wait == -1.0f)
		{
			// cu_done = cu_TRUE;
			cu_done = G->TRUE_;
		}
		// else if (cu_o.think == cu_secretdoor_move4)
	}
	else if (E(cu_o)->think == G->cu_secretdoor_move4)
	{
		// cu_opac = 0;
		cu_opac = 0.0f;
		// self.nextthink += cu_o.wait;
		t0 = E(G->self)->nextthink + E(cu_o)->wait;
		QSETF(G->self, fld::nextthink, 801177, t0);
		// else
		// cu_mv = cu_o.cu_dest2 - cu_o.dest1;
	}
	else
	{
		cu_mv = E(cu_o)->cu_dest2 - E(cu_o)->dest1;
		// cu_p = cu_o.origin - cu_o.cu_dest2;
		cu_p = E(cu_o)->origin - E(cu_o)->cu_dest2;
		// cu_opac = vlen(cu_p) / vlen(cu_mv);
		t0 = qbi::vlen(cu_p);
		cu_opac = t0 / qbi::vlen(cu_mv);
		// cu_bmodel_lightstyle(cu_o, cu_opac);
	}
	qc::cu_bmodel_lightstyle(cu_o, cu_opac);
	// if (cu_done)
	if (cu_done != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = cu_secret_shadowmonitor_go;
	QSETI(G->self, fld::think, 801200, G->cu_secret_shadowmonitor_go);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:965
void cu_secretdoor_move0 ()
{
	QCPP_ENTERF(22373, 5);
	// self.state = cu_STATE_UP;
	QSETF(G->self, fld::state, 801203, G->VR_ATT_DAGGER_);
	// if (self.noise1 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise1, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	}
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 801216, E(G->self)->ltime + 0.100000001f);
	// cu_SUB_CalcMove(self.dest1, self.speed, cu_secretdoor_move1);
	qc::cu_SUB_CalcMove(E(G->self)->dest1, E(G->self)->speed, G->cu_secretdoor_move1);
	// if (self.noise2 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:977
void cu_secretdoor_move1 ()
{
	QCPP_ENTERF(22374, 9);
	// self.nextthink = self.ltime + 1.0;
	QSETF(G->self, fld::nextthink, 801234, E(G->self)->ltime + 1.0f);
	// self.think = cu_secretdoor_move2;
	QSETI(G->self, fld::think, 801236, G->cu_secretdoor_move2);
	// if (self.noise3 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:986
void cu_secretdoor_move2 ()
{
	QCPP_ENTERF(22375, 3);
	// if (self.noise2 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	}
	// cu_SUB_CalcMoveLight(self.dest1, self.cu_dest2, self.speed2, cu_secretdoor_move3, cu_FALSE);
	qc::cu_SUB_CalcMoveLight(E(G->self)->dest1, E(G->self)->cu_dest2, E(G->self)->speed2, G->cu_secretdoor_move3, G->cVR_OffHand);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:994
void cu_secretdoor_move3 ()
{
	QCPP_ENTERF(22376, 5);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.state = cu_STATE_TOP;
	QSETF(G->self, fld::state, 801264, 0.0f);
	// if (self.noise3 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	}
	// if (!(self.spawnflags & cu_SECRET_OPEN_ONCE) || self.wait > 0)
	t0 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	if (!t0)
	{
		t1 = E(G->self)->wait > 0.0f;
	}
	if (QF(t0) || t1)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = QI(E(G->self)->ltime + E(G->self)->wait);
		QSETF(G->self, fld::nextthink, 801286, QF(t0));
		// self.think = cu_secretdoor_move4;
		QSETI(G->self, fld::think, 801288, G->cu_secretdoor_move4);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = cu_SUB_Null;
	QSETI(G->self, fld::think, 801291, G->cu_SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1009
void cu_secretdoor_move4 ()
{
	QCPP_ENTERF(22377, 5);
	// self.state = cu_STATE_DOWN;
	QSETF(G->self, fld::state, 801294, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.noise2 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	}
	// cu_SUB_CalcMoveLight(self.cu_dest2, self.dest1, self.speed2, cu_secretdoor_move5, cu_TRUE);
	qc::cu_SUB_CalcMoveLight(E(G->self)->cu_dest2, E(G->self)->dest1, E(G->self)->speed2, G->cu_secretdoor_move5, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1018
void cu_secretdoor_move5 ()
{
	QCPP_ENTERF(22378, 9);
	// self.nextthink = self.ltime + 1.0;
	QSETF(G->self, fld::nextthink, 801314, E(G->self)->ltime + 1.0f);
	// self.think = cu_secretdoor_move6;
	QSETI(G->self, fld::think, 801316, G->cu_secretdoor_move6);
	// if (self.noise3 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1027
void cu_secretdoor_move6 ()
{
	QCPP_ENTERF(22379, 3);
	// if (self.noise2 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	}
	// cu_SUB_CalcMove(self.oldorigin, self.speed, cu_secretdoor_done);
	qc::cu_SUB_CalcMove(E(G->self)->oldorigin, E(G->self)->speed, G->cu_secretdoor_done);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1034
void cu_secretdoor_done ()
{
	QCPP_ENTERF(22380, 7);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 801342, G->TRUE_);
	// self.cu_think1 = cu_SUB_Null;
	QSETI(G->self, fld::cu_think1, 801344, G->cu_SUB_Null);
	// if (!self.targetname || self.spawnflags & cu_SECRET_YES_SHOOT)
	t0 = QI(QCPP_SNOT(E(G->self)->targetname));
	if (!t0)
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (QF(t0) || t1)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 801354, E(G->self)->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 801356, G->TRUE_);
		// self.cu_th_pain = cu_secretdoor_pain;
		QSETI(G->self, fld::cu_th_pain, 801358, G->cu_secretdoor_pain);
	}
	// if (self.noise3 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1048
void cu_secret_blocked ()
{
	QCPP_ENTERF(22381, 3);
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + 0.5;
	QSETF(G->self, fld::cu_attack_finished, 801375, G->time + 0.5f);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1063
void cu_secret_touch ()
{
	QCPP_ENTERF(22382, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_attack_finished > time)
	if (E(G->self)->cu_attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + 2;
	QSETF(G->self, fld::cu_attack_finished, 801393, G->time + 2.0f);
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
	{
		// centerprint (other, self.message);
		qc::centerprint(G->other, QI(QF(E(G->self)->message)));
		// sound (other, cu_CHAN_BODY, self.noise4, 1, cu_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise4)), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1079
void cu_secret_door_moves ()
{
	QCPP_ENTERF(22383, 3);
	glm::vec3 cu_firstmove, cu_secondmove, v0;
	// if (!self.dest1 && !self.cu_dest2)
	if (qvnot(E(G->self)->dest1) && qvnot(E(G->self)->cu_dest2))
	{
		// makevectors(self.mangle);
		QBUILTIN(qb::makevectors, E(G->self)->mangle);
		// if (self.spawnflags & cu_SECRET_1ST_LEFT)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// cu_firstmove = v_right * -1;
			cu_firstmove = G->v_right * -1.0f;
			// else if (self.spawnflags & cu_SECRET_1ST_DOWN)
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// cu_firstmove = v_up * -1;
			cu_firstmove = G->v_up * -1.0f;
			// else
			// cu_firstmove = v_right;
		}
		else
		{
			cu_firstmove = G->v_right;
			// cu_secondmove = v_forward;
		}
		cu_secondmove = G->v_forward;
		// else
		// cu_firstmove = normalize(self.dest1);
	}
	else
	{
		cu_firstmove = qbi::normalize(E(G->self)->dest1);
		// cu_secondmove = normalize(self.cu_dest2);
		cu_secondmove = qbi::normalize(E(G->self)->cu_dest2);
		// if (!self.cu_t_width)
	}
	if (!QI(E(G->self)->cu_width))
	{
		// self.cu_t_width = cu_BoundsAngleSize(cu_firstmove, self.size);
		F(OFS_RETURN) = qc::cu_BoundsAngleSize(cu_firstmove, E(G->self)->size);
		QSETF(G->self, fld::cu_t_width, 801443, F(OFS_RETURN));
	}
	// if (!self.cu_t_length)
	if (!QI(E(G->self)->cu_length))
	{
		// self.cu_t_length = cu_BoundsAngleSize(cu_secondmove, self.size);
		F(OFS_RETURN) = qc::cu_BoundsAngleSize(cu_secondmove, E(G->self)->size);
		QSETF(G->self, fld::cu_t_length, 801450, F(OFS_RETURN));
	}
	// self.dest1 = self.origin + cu_firstmove * self.cu_t_width;
	v0 = E(G->self)->origin + (cu_firstmove * E(G->self)->cu_width);
	QSETV3(G->self, fld::dest1, 801456, v0);
	// self.cu_dest2 = self.dest1 + cu_secondmove * self.cu_t_length;
	v0 = E(G->self)->dest1 + (cu_secondmove * E(G->self)->cu_length);
	QSETV3(G->self, fld::cu_dest2, 801462, v0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_doors.qc:1111
void cu_secret_door_find ()
{
	QCPP_ENTERF(22384, 4);
	int t0 = I(87861); // (read before written on a path: the VM's slot)
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_p, cu_p2;
	// entity cu_p = find(world, targetname, self.target);
	cu_p = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// if (cu_p && cu_p.classname == "path_corner" && cu_p.target != cu_string_null)
	if (cu_p)
	{
		t0 = QI(QCPP_SEQ(E(cu_p)->classname, QSTR(55363, "path_corner")));
	}
	t0 = QI(QF(cu_p) && QF(t0));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(cu_p)->target, G->cu_string_null));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		// entity cu_p2 = find(world, targetname, cu_p.target);
		cu_p2 = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(cu_p)->target));
		// if (cu_p2 && cu_p2.classname == "path_corner")
		if (cu_p2)
		{
			t0 = QI(QCPP_SEQ(E(cu_p2)->classname, QSTR(55363, "path_corner")));
		}
		if (QF(cu_p2) && QF(t0))
		{
			// self.dest1 = cu_p.origin - self.mins;
			QSETV3(G->self, fld::dest1, 801492, E(cu_p)->origin - E(G->self)->mins);
			// self.cu_dest2 = cu_p2.origin - self.mins;
			QSETV3(G->self, fld::cu_dest2, 801497, E(cu_p2)->origin - E(G->self)->mins);
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_secret_door_moves();
	}
	qc::cu_secret_door_moves();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_door_secret (0 .5 .8) ? OPEN_ONCE 1ST_LEFT 1ST_DOWN NO_SHOOT ALWAYS_SHOOT
Secret door. Slides back, then to the side. 

There are three ways to configure how this door moves:
1) Set 'Angle'. The secret door will first move to the right of that angle by t_width units, then in the direction of that angle by t_length units. The first move can be altered with the 'move left first' or 'move down first' spawnflags.
2) Set 'dest1' and 'dest2'. These are (x y z) vectors in worldspace corresponding to the first and second move, which will be scaled to the size of t_width and t_length.
3) Target a path_corner which targets a second path_corner. The door will move by its minimum corner like a func_train.

Activating this door with a trigger while it is opening will have no effect. Activating it while it is waiting open will reset its wait time (holding it open). Activating it while it is closing will cause it to reverse direction and open again. This lets you put a trigger_multiple in a secret room behind a func_door_secret to hold it open as long as a player is inside.

Flags:
"open_once" stays open
"1st_left" First move is opposite of v_right, then toward "angle"
"1st_down" First move is down, then toward "angle"
"no_shoot" only opened by trigger
"always_shoot" even if targeted, keep shootable

Keys:
"dmg" damage to inflict when blocked (default: 2). If a secret door has a targetname, it will only be opened by it's button or trigger, not by damage.
"speed" speed of first move, default 50
"speed2" speed of second move, defaults to "speed"
"sounds"
    1 = medieval
    2 = metal
    3 = base
"t_width" override distance for first move
"t_length" override distance for second move
"dest1"+"dest2" if both set, uses dest1 and dest2 for first and second move vectors, ignoring 1st_whatever spawnflags. still needs width and length.
"target" if pointed at a path_corner that targets a second path corner, will use these as the moves instead (relative to min corner, like a func_train) and ignore all of the above.
"wait"  # of seconds before coming back, default 5
*/
// copper/cu_doors.qc:1200
void cu_func_door_secret ()
{
	QCPP_ENTERF(22385, 1);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.sounds = cu_zeroconvertdefault(self.sounds, 3);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->sounds, 3.0f);
	QSETF(G->self, fld::sounds, 801509, F(OFS_RETURN));
	// if (self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// self.noise1 = "doors/latch2.wav";
		QSETI(G->self, fld::noise1, 801514, QSTR(56708, "doors/latch2.wav"));
		// self.noise2 = "doors/winch2.wav";
		QSETI(G->self, fld::noise2, 801516, QSTR(56709, "doors/winch2.wav"));
		// self.noise3 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise3, 801518, QSTR(55537, "doors/drclos4.wav"));
	}
	// if (self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// self.noise1 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise1, 801523, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise2 = "doors/airdoor1.wav";
		QSETI(G->self, fld::noise2, 801525, QSTR(56710, "doors/airdoor1.wav"));
		// self.noise3 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise3, 801527, QSTR(56711, "doors/airdoor2.wav"));
	}
	// if (self.sounds == 3)
	if (E(G->self)->sounds == 3.0f)
	{
		// self.noise1 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise1, 801532, QSTR(56713, "doors/basesec2.wav"));
		// self.noise2 = "doors/basesec1.wav";
		QSETI(G->self, fld::noise2, 801534, QSTR(56712, "doors/basesec1.wav"));
		// self.noise3 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise3, 801536, QSTR(56713, "doors/basesec2.wav"));
	}
	// if (self.noise3 == cu_string_null)
	if (QCPP_SEQ(E(G->self)->noise3, G->cu_string_null))
	{
		// self.noise3 = self.noise1;
		t1 = QCPP_ADDRESS(G->self, fld::noise3, 801542);
		QCPP_STOREP(t1, E(G->self)->noise1);
	}
	// if (self.noise1 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise1, G->cu_string_null)))
	{
		// cu_precache_sound_safe (self.noise1);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise1)));
		// cu_precache_sound_safe (self.noise2);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise2)));
		// cu_precache_sound_safe (self.noise3);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise3)));
	}
	// if (world.worldtype == 2)
	if (E(G->world)->worldtype == 2.0f)
	{
		// cu_door_set_sound(noise4, "doors/locked5.wav");
		qc::cu_door_set_sound(fld::noise4, QSTR(75932, "doors/locked5.wav"));
		// else
		// cu_door_set_sound(noise4, "doors/locked4.wav");
	}
	else
	{
		qc::cu_door_set_sound(fld::noise4, QSTR(75933, "doors/locked4.wav"));
		// cu_precache_sound_safe (self.noise4);
	}
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise4)));
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 2.0f);
	QSETF(G->self, fld::dmg, 801568, F(OFS_RETURN));
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 801571, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 801573, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 801575, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 801577, G->AID_PLASMA_);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.touch = cu_secret_touch;
	QSETI(G->self, fld::touch, 801585, G->cu_secret_touch);
	// self.blocked = cu_secret_blocked;
	QSETI(G->self, fld::blocked, 801587, G->cu_secret_blocked);
	// if (self.speed <= 0) self.speed = 50;
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 801592, 50.0f);
	}
	// if (self.speed2 <= 0) self.speed2 = self.speed;
	if (E(G->self)->speed2 <= 0.0f)
	{
		t1 = QCPP_ADDRESS(G->self, fld::speed2, 801598);
		QCPP_STOREP(t1, QI(E(G->self)->speed));
	}
	// if (self.spawnflags & cu_SECRET_OPEN_ONCE) self.wait = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::wait, 801604, -1.0f);
	}
	// if (!self.wait) self.wait = 5; // 5 seconds before closing
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 801608, 5.0f);
	}
	// if (self.style < 0)
	if (E(G->self)->style < 0.0f)
	{
		// self.style *= -1;
		QSETF(G->self, fld::style, 801615, E(G->self)->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		t1 = QCPP_ADDRESS(G->self, fld::cu_customflags, 801619);
		QCPP_STOREP(t1, QI((float)((int)E(G->self)->cu_customflags | (int)G->TRUE_)));
	}
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// self.use = cu_secretdoor_use;
	QSETI(G->self, fld::use, 801624, G->cu_secretdoor_use);
	// if ( !self.targetname || self.spawnflags & cu_SECRET_YES_SHOOT)
	t0 = QCPP_SNOT(E(G->self)->targetname);
	if (!QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (t0 || QF(t1))
	{
		// if (!self.health)
		if (!QI(E(G->self)->health))
		{
			// self.health = 10;
			QSETF(G->self, fld::health, 801635, 10.0f);
		}
		// self.max_health = self.health;
		QSETF(G->self, fld::max_health, 801638, E(G->self)->health);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 801640, G->TRUE_);
		// self.cu_th_pain = cu_secretdoor_pain;
		QSETI(G->self, fld::cu_th_pain, 801642, G->cu_secretdoor_pain);
		// self.cu_th_die = cu_secretdoor_use;
		QSETI(G->self, fld::cu_th_die, 801644, G->cu_secretdoor_use);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 801647, E(G->self)->origin);
	// self.skin = self.frame;
	QSETF(G->self, fld::skin, 801650, E(G->self)->frame);
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// self.think = cu_secret_door_find;
		QSETI(G->self, fld::think, 801655, G->cu_secret_door_find);
		// self.nextthink = self.ltime + 0.1;
		QSETF(G->self, fld::nextthink, 801659, E(G->self)->ltime + 0.100000001f);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_secret_door_moves();
	qc::cu_secret_door_moves();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_door_blocked ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_blocked ();
	QCPP_DONEG();
}
void cu_door_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_hit_top ();
	QCPP_DONEG();
}
void cu_door_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_hit_bottom ();
	QCPP_DONEG();
}
void cu_door_go_down ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_go_down ();
	QCPP_DONEG();
}
void cu_door_go_up ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_go_up ();
	QCPP_DONEG();
}
void cu_door_fire ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_fire ();
	QCPP_DONEG();
}
void cu_door_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_use ();
	QCPP_DONEG();
}
void cu_door_trigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_trigger_touch ();
	QCPP_DONEG();
}
void cu_door_killed ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_killed ();
	QCPP_DONEG();
}
void cu_door_force ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_force (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_door_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_touch ();
	QCPP_DONEG();
}
void cu_door_lock ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_lock (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_door_lock_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_lock_do (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_door_unlock_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_unlock_do (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_door_getslocked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_door_getslocked (I(OFS_PARM0));
}
void cu_door_spawn_field ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_door_spawn_field (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_door_finalize ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_finalize (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void cu_door_can_link ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_door_can_link (I(OFS_PARM0), I(OFS_PARM1));
}
void cu_door_link ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_link ();
	QCPP_DONEG();
}
void cu_LinkDoors ()
{
	float *const qg = qcvm->globals;
	qc::cu_LinkDoors ();
	QCPP_DONEG();
}
void cu_door_key_init ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_key_init ();
	QCPP_DONEG();
}
void cu_door_set_sound ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_set_sound (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_door_sounds_init ()
{
	float *const qg = qcvm->globals;
	qc::cu_door_sounds_init ();
	QCPP_DONEG();
}
void cu_func_door ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_door ();
	QCPP_DONEG();
}
void cu_func_door_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_door_spawn ();
	QCPP_DONEG();
}
void cu_secretdoor_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_use ();
	QCPP_DONEG();
}
void cu_secret_door_force ()
{
	float *const qg = qcvm->globals;
	qc::cu_secret_door_force (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_secretdoor_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_secret_shadowmonitor_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_secret_shadowmonitor_go ();
	QCPP_DONEG();
}
void cu_secretdoor_move0 ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_move0 ();
	QCPP_DONEG();
}
void cu_secretdoor_move1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_move1 ();
	QCPP_DONEG();
}
void cu_secretdoor_move2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_move2 ();
	QCPP_DONEG();
}
void cu_secretdoor_move3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_move3 ();
	QCPP_DONEG();
}
void cu_secretdoor_move4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_move4 ();
	QCPP_DONEG();
}
void cu_secretdoor_move5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_move5 ();
	QCPP_DONEG();
}
void cu_secretdoor_move6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_move6 ();
	QCPP_DONEG();
}
void cu_secretdoor_done ()
{
	float *const qg = qcvm->globals;
	qc::cu_secretdoor_done ();
	QCPP_DONEG();
}
void cu_secret_blocked ()
{
	float *const qg = qcvm->globals;
	qc::cu_secret_blocked ();
	QCPP_DONEG();
}
void cu_secret_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_secret_touch ();
	QCPP_DONEG();
}
void cu_secret_door_moves ()
{
	float *const qg = qcvm->globals;
	qc::cu_secret_door_moves ();
	QCPP_DONEG();
}
void cu_secret_door_find ()
{
	float *const qg = qcvm->globals;
	qc::cu_secret_door_find ();
	QCPP_DONEG();
}
void cu_func_door_secret ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_door_secret ();
	QCPP_DONEG();
}
} // namespace qct
