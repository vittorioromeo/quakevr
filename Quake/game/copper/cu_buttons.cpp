// cu_buttons.cpp -- the game code of QuakeC's copper/cu_buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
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
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int cu_target2 = 4275;
constexpr int cu_target4 = 4277;
constexpr int takedamage = 59;
constexpr int cu_target3 = 4276;
constexpr int target = 90;
constexpr int enemy = 75;
constexpr int cu_customflags = 4335;
constexpr int health = 48;
constexpr int noise = 101;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int lip = 528;
constexpr int use = 43;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int distance = 539;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int blocked = 45;
constexpr int cu_lock = 4348;
constexpr int max_health = 79;
constexpr int cu_th_die = 4287;
constexpr int touch = 42;
constexpr int speed2 = 1983;
constexpr int owner = 95;
constexpr int style = 461;
constexpr int cu_strength = 4341;
constexpr int netname = 74;
constexpr int message = 99;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_buttons.qc:15
void cu_button_wait ()
{
	QCPP_ENTERF(22386, 16);
	int t0;
	// self.state = cu_STATE_TOP;
	QSETF(G->self, fld::state, 801664, 0.0f);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 801669, QF(t0));
	// self.think = cu_button_return;
	QSETI(G->self, fld::think, 801671, G->cu_button_return);
	// cu_activator = self.enemy;
	G->cu_activator = E(G->self)->enemy;
	// self.frame = 1;   // use alternate textures
	QSETF(G->self, fld::frame, 801674, 1.0f);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!cu_SUB_UseTargetsAlt(cu_target2))
	t0 = QI(qc::cu_SUB_UseTargetsAlt(fld::cu_target2));
	if (!t0)
	{
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets();
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:27
void cu_button_done ()
{
	QCPP_ENTERF(22387, 8);
	// self.frame = 0;   // use normal textures
	QSETF(G->self, fld::frame, 801687, 0.0f);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 801689, G->TRUE_);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:35
void cu_button_return ()
{
	QCPP_ENTERF(22388, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = cu_STATE_DOWN;
	QSETF(G->self, fld::state, 801704, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_SUB_CalcMove (self.pos1, self.speed, cu_button_done);
	qc::cu_SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->cu_button_done);
	// self.frame = 0;   // use normal textures
	QSETF(G->self, fld::frame, 801710, 0.0f);
	// if (self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES; // can be shot again
		QSETF(G->self, fld::takedamage, 801715, G->TRUE_);
	}
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:47
void cu_button_blocked ()
{
	QCPP_ENTERF(22389, 1);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:52
void cu_button_fire ()
{
	QCPP_ENTERF(22390, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == cu_STATE_UP || self.state == cu_STATE_TOP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_ || E(G->self)->state == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.noise != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// self.state = cu_STATE_UP;
	QSETF(G->self, fld::state, 801743, G->VR_ATT_DAGGER_);
	// cu_SUB_UseTargetsAlt(target);
	qc::cu_SUB_UseTargetsAlt(fld::target);
	// cu_SUB_CalcMove (self.pos2, self.speed, cu_button_wait);
	qc::cu_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->cu_button_wait);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:67
void cu_button_use ()
{
	QCPP_ENTERF(22391, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 801757, G->cu_activator);
	// if (self.state == cu_STATE_UP || self.state == cu_STATE_DOWN)
	if (E(G->self)->state == G->VR_ATT_DAGGER_ || E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_button_fire ();
	qc::cu_button_fire();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:78
void cu_button_touch ()
{
	QCPP_ENTERF(22392, 4);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.classname != "player" || other.health <= 0)
	t0 = QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 801782, G->other);
	// cu_button_fire ();
	qc::cu_button_fire();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:89
void cu_button_done_unlock ()
{
	QCPP_ENTERF(22393, 1);
	// cu_button_done();
	qc::cu_button_done();
	// self.cu_customflags = cu_not(self.cu_customflags,cu_CFL_LOCKED);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	QSETF(G->self, fld::cu_customflags, 801790, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:95
void cu_button_lock (float cu_unlock)
{
	QCPP_ENTERF(22394, 2);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// if (self.max_health)
		if (E(G->self)->max_health != 0.0f)
		{
			// self.takedamage = cu_DAMAGE_YES;
			QSETF(G->self, fld::takedamage, 801798, G->TRUE_);
			// self.health = self.max_health;
			QSETF(G->self, fld::health, 801801, E(G->self)->max_health);
		}
		// self.frame = 0;   // use normal textures
		QSETF(G->self, fld::frame, 801803, 0.0f);
		// self.state = cu_STATE_DOWN;
		QSETF(G->self, fld::state, 801805, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// cu_SUB_CalcMove (self.pos1, self.speed, cu_button_done_unlock);
		qc::cu_SUB_CalcMove(E(G->self)->pos1, E(G->self)->speed, G->cu_button_done_unlock);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_customflags |= cu_CFL_LOCKED;
	QSETF(G->self, fld::cu_customflags, 801814, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 801819, 0.0f);
	}
	// self.state = cu_STATE_UP;
	QSETF(G->self, fld::state, 801821, G->VR_ATT_DAGGER_);
	// cu_SUB_CalcMove (self.pos2, self.speed, cu_button_wait);
	qc::cu_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->cu_button_wait);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:149
void cu_button_killed ()
{
	QCPP_ENTERF(22395, 4);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_damage_attacker;
	QSETI(G->self, fld::enemy, 801833, G->cu_damage_attacker);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 801836, E(G->self)->max_health);
	// self.takedamage = cu_DAMAGE_NO; // wil be reset upon return
	QSETF(G->self, fld::takedamage, 801838, 0.0f);
	// cu_button_fire();
	qc::cu_button_fire();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:158
void cu_button_force (int cu_b)
{
	QCPP_ENTERF(22396, 5);
	// cu_b.enemy = self;
	QSETI(cu_b, fld::enemy, 801842, G->self);
	// cu_SUB_CallAsSelf(cu_button_fire, cu_b);
	qc::cu_SUB_CallAsSelf(G->cu_button_fire, cu_b);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:164
void cu_button_sounds ()
{
	QCPP_ENTERF(22397, 3);
	// if (self.sounds == 0)
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 0:
		// self.noise = "buttons/airbut1.wav";
		QSETI(G->self, fld::noise, 801851, QSTR(56434, "buttons/airbut1.wav"));
		// else if (self.sounds == 1)
		break;
	case 1:
		// self.noise = "buttons/switch21.wav";
		QSETI(G->self, fld::noise, 801857, QSTR(56435, "buttons/switch21.wav"));
		// else if (self.sounds == 2)
		break;
	case 2:
		// self.noise = "buttons/switch02.wav";
		QSETI(G->self, fld::noise, 801863, QSTR(56436, "buttons/switch02.wav"));
		// else if (self.sounds == 3)
		break;
	case 3:
		// self.noise = "buttons/switch04.wav";
		QSETI(G->self, fld::noise, 801869, QSTR(56437, "buttons/switch04.wav"));
		// else if (self.sounds == 4)
		break;
	case 4:
		// self.noise = "misc/trigger1.wav";
		QSETI(G->self, fld::noise, 801875, QSTR(56846, "misc/trigger1.wav"));
		break;
	}
	// cu_precache_sound_safe (self.noise);
	qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_button (0 .5 .8) ? - - - - - - - START_INVIS
When a button is touched, it moves some distance in the direction of its angle, triggers all of its targets, waits some time, then returns to its original position where it can be triggered again.
Acts as if touched when triggered. Will depress itself when locked by a target_lock to look inactive.

"angle"		determines the opening direction
"target"	all entities with a matching targetname will be used
"speed"		override the default 40 speed
"wait"		override the default 1 second wait (-1 = never return)
"lip"		override the default 4 pixel lip remaining at end of move
"health"	if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
4) trigger noise (big light switch)

Alt Target Pattern: 'target' when touched, 'target2' when fully depressed, 'target3' when returning, 'target4' when fully out.
*/
// copper/cu_buttons.qc:233
void cu_func_button ()
{
	QCPP_ENTERF(22398, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_button_sounds();
	qc::cu_button_sounds();
	// cu_SetMovedir ();
	qc::cu_SetMovedir();
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 40;
		QSETF(G->self, fld::speed, 801888, 40.0f);
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 801892, 1.0f);
	}
	// if (!self.lip)
	if (!QI(E(G->self)->lip))
	{
		// self.lip = 4;
		QSETF(G->self, fld::lip, 801896, 4.0f);
	}
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 801898, G->TRUE_);
	// if (self.spawnflags & 128)
	if ((float)((int)E(G->self)->spawnflags & (int)128.0f) != 0.0f)
	{
		// self.use = cu_func_button_spawn;
		QSETI(G->self, fld::use, 801904, G->cu_func_button_spawn);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_func_button_spawn();
	qc::cu_func_button_spawn();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:254
void cu_func_button_spawn ()
{
	QCPP_ENTERF(22399, 7);
	glm::vec3 v0;
	// self.movetype = cu_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 801909, G->AID_PLASMA_);
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 801911, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// fabs(self.movedir*self.size) - self.lip);
	F(OFS_RETURN) = qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size));
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->distance, F(OFS_RETURN) - E(G->self)->lip);
	QSETF(G->self, fld::distance, 801925, F(OFS_RETURN));
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 801928, E(G->self)->origin);
	// self.pos2 = self.pos1 + self.movedir * self.distance;
	v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(G->self)->distance);
	QSETV3(G->self, fld::pos2, 801935, v0);
	// self.blocked = cu_button_blocked;
	QSETI(G->self, fld::blocked, 801937, G->cu_button_blocked);
	// self.use = cu_button_use;
	QSETI(G->self, fld::use, 801939, G->cu_button_use);
	// self.cu_lock = cu_button_lock;
	QSETI(G->self, fld::cu_lock, 801941, G->cu_button_lock);
	// if (self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.max_health = self.health;
		QSETF(G->self, fld::max_health, 801947, E(G->self)->health);
		// self.cu_th_die = cu_button_killed;
		QSETI(G->self, fld::cu_th_die, 801949, G->cu_button_killed);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 801951, G->TRUE_);
		// else
		// self.touch = cu_button_touch;
	}
	else
	{
		QSETI(G->self, fld::touch, 801954, G->cu_button_touch);
		// if (self.cu_customflags & cu_CFL_LOCKED)
	}
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// cu_button_lock(cu_FALSE);
		qc::cu_button_lock(G->cVR_OffHand);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:300
void cu_skillbutton_go_up ()
{
	QCPP_ENTERF(22400, 3);
	float cu_spd;
	// if (self.state == cu_STATE_UP || self.state == cu_STATE_TOP) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_ || E(G->self)->state == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = cu_STATE_UP;
	QSETF(G->self, fld::state, 801971, G->VR_ATT_DAGGER_);
	// self.frame = 1;
	QSETF(G->self, fld::frame, 801973, 1.0f);
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 801978, 0.0f);
	}
	// if (cu_initCleanup || time < 1.2)
	if (G->cu_initCleanup || (G->time < 1.20000005f))
	{
		// cu_spd = cu_A_SHITLOAD;
		cu_spd = G->cu_A_SHITLOAD;
		// else
		// if (self.noise != cu_string_null)
	}
	else
	{
		if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
		{
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		}
		// cu_spd = self.speed;
		cu_spd = E(G->self)->speed;
		// cu_SUB_CalcMoveLight(self.pos1, self.pos2, cu_spd, cu_skillbutton_hit_top, cu_FALSE);
	}
	qc::cu_SUB_CalcMoveLight(E(G->self)->pos1, E(G->self)->pos2, cu_spd, G->cu_skillbutton_hit_top, G->cVR_OffHand);
	// cu_SUB_UseTargetsAlt(target);
	qc::cu_SUB_UseTargetsAlt(fld::target);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:324
void cu_skillbutton_hit_top ()
{
	QCPP_ENTERF(22401, 4);
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.state = cu_STATE_TOP;
	QSETF(G->self, fld::state, 802005, 0.0f);
	// if (!cu_SUB_UseTargetsAlt(cu_target2))
	t0 = QI(qc::cu_SUB_UseTargetsAlt(fld::cu_target2));
	if (!t0)
	{
		// cu_SUB_UseTargetsSilent();
		qc::cu_SUB_UseTargetsSilent();
	}
	// cu_bmodel_lightstyle(self, 0);
	qc::cu_bmodel_lightstyle(G->self, 0.0f);
	// if (self.enemy && self.enemy.classname == "player")
	t0 = E(G->self)->enemy;
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player")));
	}
	if (QF(t0) && QF(t1))
	{
		// cu_centerprintall(self.message);
		qc::cu_centerprintall(QI(QF(E(G->self)->message)));
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 802024, G->world);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:342
void cu_skillbutton_go_down ()
{
	QCPP_ENTERF(22402, 3);
	float cu_spd;
	// if (self.state == cu_STATE_DOWN || self.state == cu_STATE_BOTTOM) return;
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ || E(G->self)->state == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = cu_STATE_DOWN;
	QSETF(G->self, fld::state, 802035, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 802037, G->world);
	// if (cu_initCleanup || time < 1.2)
	if (G->cu_initCleanup || (G->time < 1.20000005f))
	{
		// cu_spd = cu_A_SHITLOAD;
		cu_spd = G->cu_A_SHITLOAD;
		// else
		// cu_spd = self.speed2;
	}
	else
	{
		cu_spd = E(G->self)->speed2;
		// cu_SUB_CalcMoveLight(self.pos2, self.pos1, cu_spd, cu_skillbutton_hit_bottom, cu_TRUE);
	}
	qc::cu_SUB_CalcMoveLight(E(G->self)->pos2, E(G->self)->pos1, cu_spd, G->cu_skillbutton_hit_bottom, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:360
void cu_skillbutton_hit_bottom ()
{
	QCPP_ENTERF(22403, 7);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 802055, G->TRUE_);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 802057, 0.0f);
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 802065, G->TRUE_);
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 802068, E(G->self)->max_health);
	}
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:373
void cu_skillbutton_activate ()
{
	QCPP_ENTERF(22404, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_match;
	int t2 = I(87873); // (read before written on a path: the VM's slot)
	bool t0;
	// cu_match = ((cu_skill_str == cu_string_null && cu_skill == self.cu_strength) ||
	t0 = QCPP_SEQ(G->cu_skill_str, G->cu_string_null);
	if (t0)
	{
		t1 = G->cu_skill == E(G->self)->cu_strength;
	}
	t0 = t0 && t1;
	if (!t0)
	{
		// (cu_skill_str != cu_string_null && cu_skill_str == self.netname));
		t1 = QCPP_SNE(G->cu_skill_str, G->cu_string_null);
		if (QI(t1))
		{
			t2 = QI(QCPP_SEQ(G->cu_skill_str, E(G->self)->netname));
		}
		t1 = t1 && QF(t2);
	}
	cu_match = t0 || t1;
	// if (cu_match)
	if (cu_match != 0.0f)
	{
		// cu_skillbutton_go_up();
		qc::cu_skillbutton_go_up();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_skillbutton_go_down();
	qc::cu_skillbutton_go_down();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:388
void cu_skillbutton_touch ()
{
	QCPP_ENTERF(22405, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state != cu_STATE_BOTTOM) return;
	if (E(G->self)->state != G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 802099, G->other);
	// cu_skill_set(self.netname);
	qc::cu_skill_set(QI(QF(E(G->self)->netname)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:396
void cu_skillbutton_use ()
{
	QCPP_ENTERF(22406, 4);
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 802104, G->cu_activator);
	// cu_skill_set(self.netname);
	qc::cu_skill_set(QI(QF(E(G->self)->netname)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_buttons.qc:401
void cu_skillbutton_die ()
{
	QCPP_ENTERF(22407, 4);
	// self.enemy = cu_damage_attacker;
	QSETI(G->self, fld::enemy, 802109, G->cu_damage_attacker);
	// cu_skill_set(self.netname);
	qc::cu_skill_set(QI(QF(E(G->self)->netname)));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED func_button_skill (0 .5 .8) ? EASY NORMAL HARD NIGHTMARE SILENT
Special button for selecting skill level. Will always be pressed when the skill corresponding to the chosen spawnflag is set. Changes its state automatically when other skill buttons are pressed, when trigger_setskills are touched, or when skill is changed live at the console.

"message"	override message printed to clients when button is touched or used (or use SILENT spawnflag for no message)
"angle"		determines the opening direction
"target"	all entities with a matching targetname will be used
"speed"		override the default 40 speed
"wait"		override the default 1 second wait (-1 = never return)
"lip"		override the default 4 pixel lip remaining at end of move
"health"	if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
4) trigger noise (big light switch)

Alt Target Pattern: 'target' when touched, 'target2' when fully depressed, 'target3' when returning, 'target4' when fully out.
*/
// copper/cu_buttons.qc:456
void cu_func_button_skill ()
{
	QCPP_ENTERF(22408, 1);
	float t0;
	glm::vec3 v0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_button_sounds();
	qc::cu_button_sounds();
	// cu_SetMovedir ();
	qc::cu_SetMovedir();
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 40;
		QSETF(G->self, fld::speed, 802122, 40.0f);
	}
	// if (!self.speed2)
	if (!QI(E(G->self)->speed2))
	{
		// self.speed2 = self.speed;
		QSETF(G->self, fld::speed2, 802127, E(G->self)->speed);
	}
	// if (!self.lip)
	if (!QI(E(G->self)->lip))
	{
		// self.lip = 4;
		QSETF(G->self, fld::lip, 802131, 4.0f);
	}
	// if (cu_skill_head)
	if (G->cu_skill_head)
	{
		// self.owner = cu_skill_head;
		QSETI(G->self, fld::owner, 802134, G->cu_skill_head);
	}
	// cu_skill_head = self;
	G->cu_skill_head = G->self;
	// if (self.style || self.cu_switchshadstyle)
	t0 = E(G->self)->style;
	if (t0 || E(G->self)->cu_switchshadstyle)
	{
		// if (self.style < 0)
		if (E(G->self)->style < 0.0f)
		{
			// self.style *= -1;
			QSETF(G->self, fld::style, 802147, E(G->self)->style * -1.0f);
			// self.cu_customflags |= cu_CFL_INVLIGHT;
			QSETF(G->self, fld::cu_customflags, 802151, (float)((int)E(G->self)->cu_customflags | (int)G->TRUE_));
		}
		// cu_bmodel_lightstyle(self, 1);
		qc::cu_bmodel_lightstyle(G->self, 1.0f);
	}
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 802156, G->TRUE_);
	// self.movetype = cu_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 802158, G->AID_PLASMA_);
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 802160, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// fabs(self.movedir*self.size) - self.lip);
	F(OFS_RETURN) = qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size));
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->distance, F(OFS_RETURN) - E(G->self)->lip);
	QSETF(G->self, fld::distance, 802174, F(OFS_RETURN));
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 802177, E(G->self)->origin);
	// self.pos2 = self.pos1 + self.movedir * self.distance;
	v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(G->self)->distance);
	QSETV3(G->self, fld::pos2, 802184, v0);
	// self.blocked = cu_button_blocked;
	QSETI(G->self, fld::blocked, 802186, G->cu_button_blocked);
	// self.use = cu_skillbutton_use;
	QSETI(G->self, fld::use, 802188, G->cu_skillbutton_use);
	// if (self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.max_health = self.health;
		QSETF(G->self, fld::max_health, 802194, E(G->self)->health);
		// self.cu_th_die = cu_skillbutton_die;
		QSETI(G->self, fld::cu_th_die, 802196, G->cu_skillbutton_die);
		// self.takedamage = cu_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 802198, G->TRUE_);
		// else
		// self.touch = cu_skillbutton_touch;
	}
	else
	{
		QSETI(G->self, fld::touch, 802201, G->cu_skillbutton_touch);
		// if (self.spawnflags & 1)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cu_strength = 0;
		QSETF(G->self, fld::cu_strength, 802207, 0.0f);
		// self.netname = "0";
		QSETI(G->self, fld::netname, 802209, QSTR(53525, "0"));
		// else if (self.spawnflags & 4)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.cu_strength = 2;
		QSETF(G->self, fld::cu_strength, 802216, 2.0f);
		// self.netname = "2";
		QSETI(G->self, fld::netname, 802218, QSTR(54925, "2"));
		// else if (self.spawnflags & 8)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		// self.cu_strength = 3;
		QSETF(G->self, fld::cu_strength, 802225, 3.0f);
		// self.netname = "3";
		QSETI(G->self, fld::netname, 802227, QSTR(54890, "3"));
		// else // 2 or default
		// self.cu_strength = 1;
	}
	else
	{
		QSETF(G->self, fld::cu_strength, 802230, 1.0f);
		// self.netname = "1";
		QSETI(G->self, fld::netname, 802232, QSTR(54853, "1"));
		// if (self.spawnflags & 16) // silent
	}
	if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
	{
		// self.message = cu_string_null;
		QSETI(G->self, fld::message, 802238, G->cu_string_null);
		// else if (self.message == cu_string_null)
	}
	else if (QCPP_SEQ(E(G->self)->message, G->cu_string_null))
	{
		// if (self.spawnflags & 1)
		if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
		{
			// self.message = "EASY skill selected";
			QSETI(G->self, fld::message, 802248, QSTR(75934, "EASY skill selected"));
			// else if (self.spawnflags & 4)
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			// self.message = "HARD skill selected";
			QSETI(G->self, fld::message, 802255, QSTR(75935, "HARD skill selected"));
			// else if (self.spawnflags & 8)
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			// self.message = "\bNIGHTMARE\b skill selected";
			QSETI(G->self, fld::message, 802262, QSTR(75936, "......... skill selected"));
			// else // 2 or default
			// self.message = "NORMAL skill selected";
		}
		else
		{
			QSETI(G->self, fld::message, 802265, QSTR(75937, "NORMAL skill selected"));
			// self.think = cu_skillbutton_activate; // assume correct position and set up any related target states
		}
	}
	QSETI(G->self, fld::think, 802267, G->cu_skillbutton_activate);
	// self.nextthink = self.ltime + 0.2;
	QSETF(G->self, fld::nextthink, 802271, E(G->self)->ltime + 0.200000003f);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_button_wait ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_wait ();
	QCPP_DONEG();
}
void cu_button_done ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_done ();
	QCPP_DONEG();
}
void cu_button_return ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_return ();
	QCPP_DONEG();
}
void cu_button_blocked ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_blocked ();
	QCPP_DONEG();
}
void cu_button_fire ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_fire ();
	QCPP_DONEG();
}
void cu_button_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_use ();
	QCPP_DONEG();
}
void cu_button_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_touch ();
	QCPP_DONEG();
}
void cu_button_done_unlock ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_done_unlock ();
	QCPP_DONEG();
}
void cu_button_lock ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_lock (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_button_killed ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_killed ();
	QCPP_DONEG();
}
void cu_button_force ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_force (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_button_sounds ()
{
	float *const qg = qcvm->globals;
	qc::cu_button_sounds ();
	QCPP_DONEG();
}
void cu_func_button ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_button ();
	QCPP_DONEG();
}
void cu_func_button_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_button_spawn ();
	QCPP_DONEG();
}
void cu_skillbutton_go_up ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_go_up ();
	QCPP_DONEG();
}
void cu_skillbutton_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_hit_top ();
	QCPP_DONEG();
}
void cu_skillbutton_go_down ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_go_down ();
	QCPP_DONEG();
}
void cu_skillbutton_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_hit_bottom ();
	QCPP_DONEG();
}
void cu_skillbutton_activate ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_activate ();
	QCPP_DONEG();
}
void cu_skillbutton_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_touch ();
	QCPP_DONEG();
}
void cu_skillbutton_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_use ();
	QCPP_DONEG();
}
void cu_skillbutton_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_skillbutton_die ();
	QCPP_DONEG();
}
void cu_func_button_skill ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_button_skill ();
	QCPP_DONEG();
}
} // namespace qct
