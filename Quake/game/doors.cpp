// doors.cpp -- the game code of QuakeC's doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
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
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int takedamage = 59;
constexpr int health = 48;
constexpr int vr_itemId = 119;
constexpr int touch = 42;
constexpr int goalentity = 88;
constexpr int lefty = 471;
constexpr int message = 99;
constexpr int attack_finished = 475;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int owner = 95;
constexpr int enemy = 75;
constexpr int cnt = 519;
constexpr int targetname = 91;
constexpr int classname = 28;
constexpr int trigger_field = 513;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int max_health = 79;
constexpr int blocked = 45;
constexpr int use = 43;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int lip = 528;
constexpr int dmg = 518;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int angles = 19;
constexpr int th_die = 468;
constexpr int th_pain = 467;
constexpr int velocity = 16;
constexpr int t_width = 501;
constexpr int t_length = 500;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int sounds = 100;
constexpr int mangle = 497;
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
constexpr int objerror = 10;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// doors.qc:32
void door_blocked ()
{
	QCPP_ENTERF(2376, 2);
	float t0, t1;
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of a lift door's shaft (vr_ai_props.qc); the bounce is Quake's
	qc::VR_Shaft_Blocked(G->other);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
	// if(MG_WorldCampaign() && (self.spawnflags & 64)) return; // Authored crusher, not Honey trigger-on-end.
	t0 = qc::MG_WorldCampaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)64.0f);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if(self.wait >= 0)
	if (E(G->self)->wait >= 0.0f)
	{
		// if(self.state == STATE_DOWN)
		if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// door_go_up();
			qc::door_go_up();
			// };
			QCPP_LEAVE(); return;
		}
		// door_go_down();
		qc::door_go_down();
	}
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:50
void door_hit_top ()
{
	QCPP_ENTERF(2377, 6);
	float t1 = F(80749); // (read before written on a path: the VM's slot)
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	QSETF(G->self, fld::state, 184172, 0.0f);
	// if(!VR_OtherFlags() && (self.spawnflags & DOOR_TRIGGER_ON_END))
	t0 = QI(!qc::VR_OtherFlags());
	if (t0)
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (QF(t0) && t1)
	{
		// SUB_UseTargets();
		qc::SUB_UseTargets();
	}
	// if(self.spawnflags & DOOR_TOGGLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;        // don't come down automatically
		QCPP_LEAVE(); return;
	}
	// self.think = door_go_down;
	QSETI(G->self, fld::think, 184187, G->door_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 184192, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:66
void door_hit_bottom ()
{
	QCPP_ENTERF(2378, 6);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 184201, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:72
void door_go_down ()
{
	QCPP_ENTERF(2379, 6);
	float returnSpeed, ternary, t0;
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// if(self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 184213, G->TRUE_);
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 184216, E(G->self)->max_health);
	}
	// if(MG_WorldCampaign()) { returnSpeed = self.speed2 ? self.speed2 : self.speed; }
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		if (E(G->self)->speed2 != 0.0f)
		{
			ternary = E(G->self)->speed2;
		}
		else
		{
			ternary = E(G->self)->speed;
		}
		returnSpeed = ternary;
		// else if(self.cnt) { returnSpeed = self.speed * self.cnt; }
	}
	else if (E(G->self)->cnt != 0.0f)
	{
		returnSpeed = E(G->self)->speed * E(G->self)->cnt;
		// else { returnSpeed = self.speed; }
	}
	else
	{
		returnSpeed = E(G->self)->speed;
		// self.state = STATE_DOWN;
	}
	QSETF(G->self, fld::state, 184237, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove(self.pos1, returnSpeed, door_hit_bottom);
	qc::SUB_CalcMove(E(G->self)->pos1, returnSpeed, G->door_hit_bottom);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:92
void door_go_up ()
{
	QCPP_ENTERF(2380, 3);
	float t0, t1;
	// if(self.state == STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// return;        // allready going up
		QCPP_LEAVE(); return;
	}
	// if(self.state == STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 184254, t0);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	QSETF(G->self, fld::state, 184263, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos2, self.speed, door_hit_top);
	qc::SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->door_hit_top);
	// if(MG_WorldCampaign() || !(self.spawnflags & DOOR_TRIGGER_ON_END)) { // HONEY
	t0 = qc::MG_WorldCampaign();
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 || t1)
	{
		// SUB_UseTargets();
		qc::SUB_UseTargets();
	}
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:121
void door_fire ()
{
	QCPP_ENTERF(2381, 3);
	float t1 = F(80749); // (read before written on a path: the VM's slot)
	int oself, starte, t0;
	// if(self.owner != self)
	if (E(G->self)->owner != G->self)
	{
		// objerror ("door_fire: self.owner != self");
		QBUILTIN(qb::objerror, QSTR(56690, "door_fire: self.owner != self"));
	}
	// if(self.vr_itemId)
	if (E(G->self)->vr_itemId != 0.0f)
	{
		// sound(self, CHAN_ITEM, self.noise4, 1, ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise4)), 1.0f, G->TRUE_);
		// if(self.lefty)
		if (E(G->self)->lefty != 0.0f)
		{
			// self.vr_itemId = 0;
			QSETF(G->self, fld::vr_itemId, 184297, 0.0f);
			// self.touch = SUB_Null;
			QSETI(G->self, fld::touch, 184299, G->SUB_Null);
			// self.goalentity = activator; // Save activator here
			QSETI(G->self, fld::goalentity, 184301, G->activator);
			// SUB_DoLater(door_fire, self.lefty); // Delay opening
			qc::SUB_DoLater(G->door_fire, E(G->self)->lefty);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.lefty)
	}
	if (E(G->self)->lefty != 0.0f)
	{
		// activator = self.goalentity; //Restore activator here
		G->activator = E(G->self)->goalentity;
		// self.lefty = 0;
		QSETF(G->self, fld::lefty, 184311, 0.0f);
	}
	// self.message = string_null;        // no more message
	QSETI(G->self, fld::message, 184313, G->string_null);
	// oself = self;
	oself = G->self;
	// if(self.spawnflags & DOOR_TOGGLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if(self.state == STATE_UP || self.state == STATE_TOP)
		t0 = QI(E(G->self)->state == G->VR_ATT_DAGGER_);
		if (!t0)
		{
			t1 = E(G->self)->state == G->cVR_OffHand;
		}
		if (QF(t0) || t1)
		{
			// starte = self;
			starte = G->self;
			// door_go_down();
s184328:
			QCPP_LOOP(1);
			qc::door_go_down();
			// self = self.enemy;
			G->self = E(G->self)->enemy;
			// } while((self != starte) && (self != world));
			if ((G->self != starte) && (G->self != G->world)) goto s184328;
			// self = oself;
			G->self = oself;
			// return;
			QCPP_LEAVE(); return;
		}
		// starte = self;
	}
	starte = G->self;
	// door_go_up();
s184337:
	QCPP_LOOP(1);
	qc::door_go_up();
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// } while((self != starte) && (self != world));
	if ((G->self != starte) && (G->self != G->world)) goto s184337;
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:183
void door_use ()
{
	QCPP_ENTERF(2382, 11);
	int oself;
	// self.message = "";            // door message are for touch only
	QSETI(G->self, fld::message, 184345, QSTR(53425, ""));
	// self.owner.message = "";
	QSETI(E(G->self)->owner, fld::message, 184348, QSTR(53425, ""));
	// self.enemy.message = "";
	QSETI(E(G->self)->enemy, fld::message, 184351, QSTR(53425, ""));
	// oself = self;
	oself = G->self;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// door_fire();
	qc::door_fire();
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:197
void door_trigger_touch ()
{
	QCPP_ENTERF(2383, 3);
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + 1;
	QSETF(G->self, fld::attack_finished, 184367, G->time + 1.0f);
	// activator = other;
	G->activator = G->other;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// door_use();
	qc::door_use();
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:214
void door_killed ()
{
	QCPP_ENTERF(2384, 8);
	int oself;
	// oself = self;
	oself = G->self;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 184376, E(G->self)->max_health);
	// self.takedamage = DAMAGE_NO;    // wil be reset upon return
	QSETF(G->self, fld::takedamage, 184378, 0.0f);
	// door_use();
	qc::door_use();
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:234
void door_touch ()
{
	QCPP_ENTERF(2385, 3);
	float ternary, t1;
	int t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.owner.attack_finished > time)
	if (E(E(G->self)->owner)->attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.owner.attack_finished = time + 2;
	t1 = G->time + 2.0f;
	QSETF(E(G->self)->owner, fld::attack_finished, 184394, t1);
	// if(self.owner.message != "")
	if (QI(QCPP_SNE(E(E(G->self)->owner)->message, QSTR(53425, ""))))
	{
		// centerprint(other, self.owner.message);
		qc::centerprint(G->other, QI(QF(E(E(G->self)->owner)->message)));
		// sound(other, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
		qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	}
	// if(!self.vr_itemId)
	if (!QI(E(G->self)->vr_itemId))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_ItemUtil_EntHasItem(other, self.vr_itemId))
	t0 = QI(qc::VR_ItemUtil_EntHasItem(G->other, E(G->self)->vr_itemId));
	if (!t0)
	{
		// if(self.owner.vr_itemId == IID_KEY1)
		if (E(E(G->self)->owner)->vr_itemId == G->AID_LAVA_NAILS_)
		{
			// if(world.worldtype == 2)
			if (E(G->world)->worldtype == 2.0f)
			{
				// centerprint(other, "You need the silver keycard");
				qc::centerprint(G->other, QSTR(56691, "You need the silver keycard"));
				// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
				// else if(world.worldtype == 1)
				goto s184507;
			}
			if (E(G->world)->worldtype == 1.0f)
			{
				// centerprint(other, "You need the silver runekey");
				qc::centerprint(G->other, QSTR(56692, "You need the silver runekey"));
				// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
				// else if((world.worldtype == 0 || world.worldtype == 3))
				goto s184507;
			}
			t0 = QI(E(G->world)->worldtype == 0.0f);
			if (!t0)
			{
				t1 = E(G->world)->worldtype == 3.0f;
			}
			if (!(QF(t0) || t1)) goto s184507;
			// centerprint(other, "You need the silver key");
			qc::centerprint(G->other, QSTR(56693, "You need the silver key"));
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(world.worldtype == 2)
		if (E(G->world)->worldtype == 2.0f)
		{
			// centerprint(other, "You need the gold keycard");
			qc::centerprint(G->other, QSTR(56694, "You need the gold keycard"));
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(world.worldtype == 1)
		if (E(G->world)->worldtype == 1.0f)
		{
			// centerprint(other, "You need the gold runekey");
			qc::centerprint(G->other, QSTR(56695, "You need the gold runekey"));
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if((world.worldtype == 0 || world.worldtype == 3))
		t0 = QI(E(G->world)->worldtype == 0.0f);
		if (!t0)
		{
			t1 = E(G->world)->worldtype == 3.0f;
		}
		if (QF(t0) || t1)
		{
			// centerprint(other, "You need the gold key");
			qc::centerprint(G->other, QSTR(56696, "You need the gold key"));
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
		}
		// return;
s184507:
		QCPP_LEAVE(); return;
	}
	// if(MGH_Active()) MGH_horde_key_spend(self.vr_itemId == IID_KEY1 ? IT_KEY1 : IT_KEY2);
	t0 = QI(qc::MGH_Active() != 0.0f);
	if (t0)
	{
		if (E(G->self)->vr_itemId == G->AID_LAVA_NAILS_)
		{
			ternary = G->SPAWNFLAG_SF_AI_BBOX_CHECK_;
		}
		else
		{
			ternary = G->QVR_VRBITS0_MAINHAND_BUSY_;
		}
		qc::MGH_horde_key_spend(ternary);
		// else VR_ItemUtil_EntDelItem(other, self.vr_itemId);
	}
	else
	{
		qc::VR_ItemUtil_EntDelItem(G->other, E(G->self)->vr_itemId);
		// self.touch = SUB_Null;
	}
	QSETI(G->self, fld::touch, 184523, G->SUB_Null);
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// self.enemy.touch = SUB_Null;    // get paired door
		QSETI(E(G->self)->enemy, fld::touch, 184528, G->SUB_Null);
	}
	// activator = other;
	G->activator = G->other;
	// door_use();
	qc::door_use();
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:320
int spawn_field (glm::vec3 fmins, glm::vec3 fmaxs)
{
	QCPP_ENTERF(2386, 1);
	int trigger;
	glm::vec3 t1, t2;
	// trigger = spawn();
	trigger = QBUILTINI(qb::spawn);
	// trigger.movetype = MOVETYPE_NONE;
	QSETF(trigger, fld::movetype, 184535, 0.0f);
	// trigger.solid = SOLID_TRIGGER;
	QSETF(trigger, fld::solid, 184537, G->TRUE_);
	// trigger.owner = self; //Always the master door...
	QSETI(trigger, fld::owner, 184539, G->self);
	// if(self.cnt)
	if (E(G->self)->cnt != 0.0f)
	{
		// trigger.touch = door_temp_trigger_touch;
		QSETI(trigger, fld::touch, 184544, G->door_temp_trigger_touch);
		// else
		// trigger.touch = door_trigger_touch;
	}
	else
	{
		QSETI(trigger, fld::touch, 184547, G->door_trigger_touch);
		// t1 = fmins;
	}
	t1 = fmins;
	// t2 = fmaxs;
	t2 = fmaxs;
	// setsize(trigger, t1 - '60 60 8', t2 + '60 60 8');
	QBUILTIN(qb::setsize, trigger, t1 - glm::vec3(60.0f, 60.0f, 8.0f), t2 + glm::vec3(60.0f, 60.0f, 8.0f));
	// return (trigger);
	return QRET(trigger);
}

// doors.qc:347
float EntitiesTouching (int e1, int e2)
{
	QCPP_ENTERF(2387, 4);
	// if(e1.mins_x > e2.maxs_x)
	if (E(e1)->mins.x > E(e2)->maxs.x)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(e1.mins_y > e2.maxs_y)
	if (E(e1)->mins.y > E(e2)->maxs.y)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(e1.mins_z > e2.maxs_z)
	if (E(e1)->mins.z > E(e2)->maxs.z)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(e1.maxs_x < e2.mins_x)
	if (E(e1)->maxs.x < E(e2)->mins.x)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(e1.maxs_y < e2.mins_y)
	if (E(e1)->maxs.y < E(e2)->mins.y)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(e1.maxs_z < e2.mins_z)
	if (E(e1)->maxs.z < E(e2)->mins.z)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// doors.qc:373
void LinkDoors ()
{
	QCPP_ENTERF(2388, 2);
	int t7 = I(80749); // (read before written on a path: the VM's slot)
	int t, starte, t0;
	glm::vec3 cmins, cmaxs;
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// return;        // already linked by another door
		QCPP_LEAVE(); return;
	}
	// if(self.spawnflags & DOOR_DONT_LINK)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		QSETI(G->self, fld::enemy, 184596, G->self);
		QSETI(G->self, fld::owner, 184598, G->self);
		// return;        // don't want to link this door
		QCPP_LEAVE(); return;
	}
	// cmins = self.mins;
	cmins = E(G->self)->mins;
	// cmaxs = self.maxs;
	cmaxs = E(G->self)->maxs;
	// starte = self;
	starte = G->self;
	// t = self;
	t = G->self;
	// self.owner = starte;            // master door
	for (;;)
	{
		QCPP_LOOP(5);
		QSETI(G->self, fld::owner, 184605, starte);
		// if(self.health)
		if (E(G->self)->health != 0.0f)
		{
			// starte.health = self.health;
			t7 = QCPP_ADDRESS(starte, fld::health, 184611);
			QCPP_STOREP(t7, QI(E(G->self)->health));
		}
		// if(self.cnt)
		if (E(G->self)->cnt != 0.0f)
		{
			// starte.cnt = self.cnt;
			t7 = QCPP_ADDRESS(starte, fld::cnt, 184617);
			QCPP_STOREP(t7, QI(E(G->self)->cnt));
		}
		// if(self.lefty)
		if (E(G->self)->lefty != 0.0f)
		{
			// starte.lefty = self.lefty;
			t7 = QCPP_ADDRESS(starte, fld::lefty, 184623);
			QCPP_STOREP(t7, QI(E(G->self)->lefty));
		}
		// if(self.targetname != NULLSTR)
		if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
		{
			// starte.targetname = self.targetname;
			t7 = QCPP_ADDRESS(starte, fld::targetname, 184629);
			QCPP_STOREP(t7, E(G->self)->targetname);
		}
		// if(self.message != "")
		if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
		{
			// starte.message = self.message;
			t7 = QCPP_ADDRESS(starte, fld::message, 184635);
			QCPP_STOREP(t7, E(G->self)->message);
		}
		// t = find(t, classname, self.classname);
		t = QBUILTINI(qb::find, t, fld::classname, QF(E(G->self)->classname));
		// if(!t)
		if (!t)
		{
			// self.enemy = starte;        // make the chain a loop
			QSETI(G->self, fld::enemy, 184643, starte);
			// self = self.owner;
			G->self = E(G->self)->owner;
			// if(self.health)
			if (E(G->self)->health != 0.0f)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// if(self.targetname != "" && /* HONEY ./ !self.cnt)
			t0 = QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, "")));
			if (t0)
			{
				t7 = QI(!E(G->self)->cnt);
			}
			if (QF(t0) && QF(t7))
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// if(self.vr_itemId)
			if (E(G->self)->vr_itemId != 0.0f)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// self.owner.trigger_field = spawn_field(cmins, cmaxs);
			t0 = E(G->self)->owner;
			I(OFS_RETURN) = qc::spawn_field(cmins, cmaxs);
			QSETI(t0, fld::trigger_field, 184666, I(OFS_RETURN));
			// return;
			QCPP_LEAVE(); return;
		}
		// if(EntitiesTouching(self,t))
		t0 = QI(qc::EntitiesTouching(G->self, t) != 0.0f);
		if (!t0) continue;
		// if(t.enemy)
		if (E(t)->enemy)
		{
			// objerror ("cross connected doors");
			QBUILTIN(qb::objerror, QSTR(56700, "cross connected doors"));
		}
		// self.enemy = t;
		QSETI(G->self, fld::enemy, 184678, t);
		// self = t;
		G->self = t;
		// if(t.mins_x < cmins_x)
		if (E(t)->mins.x < cmins.x)
		{
			// cmins_x = t.mins_x;
			cmins.x = E(t)->mins.x;
		}
		// if(t.mins_y < cmins_y)
		if (E(t)->mins.y < cmins.y)
		{
			// cmins_y = t.mins_y;
			cmins.y = E(t)->mins.y;
		}
		// if(t.mins_z < cmins_z)
		if (E(t)->mins.z < cmins.z)
		{
			// cmins_z = t.mins_z;
			cmins.z = E(t)->mins.z;
		}
		// if(t.maxs_x > cmaxs_x)
		if (E(t)->maxs.x > cmaxs.x)
		{
			// cmaxs_x = t.maxs_x;
			cmaxs.x = E(t)->maxs.x;
		}
		// if(t.maxs_y > cmaxs_y)
		if (E(t)->maxs.y > cmaxs.y)
		{
			// cmaxs_y = t.maxs_y;
			cmaxs.y = E(t)->maxs.y;
		}
		// if(t.maxs_z > cmaxs_z)
		if (!(E(t)->maxs.z > cmaxs.z)) continue;
		// cmaxs_z = t.maxs_z;
		cmaxs.z = E(t)->maxs.z;
	}
	// } while(1);
}

/*QUAKED func_door (0 .5 .8) ? START_OPEN x DOOR_DONT_LINK GOLD_KEY SILVER_KEY TOGGLE
if two doors touch, they are assumed to be connected and operate as a unit.

TOGGLE causes the door to wait in both the start and end states for a trigger event.

START_OPEN causes the door to move to its destination when spawned, and operate in reverse.  It is used to temporarily or permanently close off an area when triggered (not usefull for touch or takedamage doors).

Key doors are allways wait -1.

"message"    is printed when the door is touched if it is a trigger door and it hasn't been fired yet
"angle"        determines the opening direction
"targetname" if set, no touch field will be spawned and a remote button or trigger field activates the door.
"health"    if set, door must be shot open
"speed"        movement speed (100 default)
"wait"        wait before returning (3 default, -1 = never return)
"lip"        lip remaining at end of move (8 default)
"dmg"        damage to inflict when blocked (2 default)
"sounds"
0)    no sound
1)    stone
2)    base
3)    stone chain
4)    screechy metal
*/
// doors.qc:489
void func_door ()
{
	QCPP_ENTERF(2389, 1);
	float t3 = F(80749); // (read before written on a path: the VM's slot)
	float mgExplicitMove, t2;
	glm::vec3 v0, v1, v2;
	// if(VR_SF_SpawnInhibited()) return;
	t2 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t2))
	{
		QCPP_LEAVE(); return;
	}
	// float mgExplicitMove = MG_ExplicitMoveDir();
	mgExplicitMove = qc::MG_ExplicitMoveDir();
	// if((world.worldtype == 0 || world.worldtype == 3))
	if (E(G->world)->worldtype == 0.0f || E(G->world)->worldtype == 3.0f)
	{
		// precache_sound("doors/medtry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55514, "doors/medtry.wav"));
		// precache_sound("doors/meduse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55515, "doors/meduse.wav"));
		// self.noise3 = "doors/medtry.wav";
		QSETI(G->self, fld::noise3, 184724, QSTR(55514, "doors/medtry.wav"));
		// self.noise4 = "doors/meduse.wav";
		QSETI(G->self, fld::noise4, 184726, QSTR(55515, "doors/meduse.wav"));
		// else if(world.worldtype == 1)
	}
	else if (E(G->world)->worldtype == 1.0f)
	{
		// precache_sound("doors/runetry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55512, "doors/runetry.wav"));
		// precache_sound("doors/runeuse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55513, "doors/runeuse.wav"));
		// self.noise3 = "doors/runetry.wav";
		QSETI(G->self, fld::noise3, 184736, QSTR(55512, "doors/runetry.wav"));
		// self.noise4 = "doors/runeuse.wav";
		QSETI(G->self, fld::noise4, 184738, QSTR(55513, "doors/runeuse.wav"));
		// else if(world.worldtype == 2)
	}
	else if (E(G->world)->worldtype == 2.0f)
	{
		// precache_sound("doors/basetry.wav");
		QBUILTIN(qb::precache_sound, QSTR(55510, "doors/basetry.wav"));
		// precache_sound("doors/baseuse.wav");
		QBUILTIN(qb::precache_sound, QSTR(55511, "doors/baseuse.wav"));
		// self.noise3 = "doors/basetry.wav";
		QSETI(G->self, fld::noise3, 184748, QSTR(55510, "doors/basetry.wav"));
		// self.noise4 = "doors/baseuse.wav";
		QSETI(G->self, fld::noise4, 184750, QSTR(55511, "doors/baseuse.wav"));
		// else
		// dprint("no worldtype set!\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(56701, "no worldtype set!\n"));
		// if(self.sounds == 0)
	}
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 0:
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
		// self.noise1 = "misc/null.wav";
		QSETI(G->self, fld::noise1, 184762, QSTR(54326, "misc/null.wav"));
		// self.noise2 = "misc/null.wav";
		QSETI(G->self, fld::noise2, 184764, QSTR(54326, "misc/null.wav"));
		// else if(self.sounds == 1)
		break;
	case 1:
		// precache_sound("doors/drclos4.wav");
		QBUILTIN(qb::precache_sound, QSTR(55537, "doors/drclos4.wav"));
		// precache_sound("doors/doormv1.wav");
		QBUILTIN(qb::precache_sound, QSTR(55538, "doors/doormv1.wav"));
		// self.noise1 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise1, 184774, QSTR(55537, "doors/drclos4.wav"));
		// self.noise2 = "doors/doormv1.wav";
		QSETI(G->self, fld::noise2, 184776, QSTR(55538, "doors/doormv1.wav"));
		// else if(self.sounds == 2)
		break;
	case 2:
		// precache_sound("doors/hydro1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56702, "doors/hydro1.wav"));
		// precache_sound("doors/hydro2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56703, "doors/hydro2.wav"));
		// self.noise2 = "doors/hydro1.wav";
		QSETI(G->self, fld::noise2, 184786, QSTR(56702, "doors/hydro1.wav"));
		// self.noise1 = "doors/hydro2.wav";
		QSETI(G->self, fld::noise1, 184788, QSTR(56703, "doors/hydro2.wav"));
		// else if(self.sounds == 3)
		break;
	case 3:
		// precache_sound("doors/stndr1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56704, "doors/stndr1.wav"));
		// precache_sound("doors/stndr2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56705, "doors/stndr2.wav"));
		// self.noise2 = "doors/stndr1.wav";
		QSETI(G->self, fld::noise2, 184798, QSTR(56704, "doors/stndr1.wav"));
		// self.noise1 = "doors/stndr2.wav";
		QSETI(G->self, fld::noise1, 184800, QSTR(56705, "doors/stndr2.wav"));
		// else if(self.sounds == 4)
		break;
	case 4:
		// precache_sound("doors/ddoor1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56706, "doors/ddoor1.wav"));
		// precache_sound("doors/ddoor2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56707, "doors/ddoor2.wav"));
		// self.noise1 = "doors/ddoor2.wav";
		QSETI(G->self, fld::noise1, 184810, QSTR(56707, "doors/ddoor2.wav"));
		// self.noise2 = "doors/ddoor1.wav";
		QSETI(G->self, fld::noise2, 184812, QSTR(56706, "doors/ddoor1.wav"));
		break;
	}
	// if(!self.movedir)
	if (qvnot(E(G->self)->movedir))
	{
		// SetMovedir();
		qc::SetMovedir();
	}
	// self.max_health = self.health;
	QSETF(G->self, fld::max_health, 184819, E(G->self)->health);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 184821, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 184823, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.classname = "door";
	QSETI(G->self, fld::classname, 184831, QSTR(55536, "door"));
	// self.blocked = door_blocked;
	QSETI(G->self, fld::blocked, 184833, G->door_blocked);
	// self.use = door_use;
	QSETI(G->self, fld::use, 184835, G->door_use);
	// if(self.spawnflags & DOOR_SILVER_KEY)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.vr_itemId = IID_KEY1;
		QSETF(G->self, fld::vr_itemId, 184841, G->AID_LAVA_NAILS_);
	}
	// if(self.spawnflags & DOOR_GOLD_KEY)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.vr_itemId = IID_KEY2;
		QSETF(G->self, fld::vr_itemId, 184847, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if(!self.speed) { self.speed = 100; }
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 184851, 100.0f);
	}
	// if(!self.wait)  { self.wait = 3; }
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 184855, 3.0f);
	}
	// if(!self.lip)   { self.lip = 8; }
	if (!QI(E(G->self)->lip))
	{
		QSETF(G->self, fld::lip, 184859, 8.0f);
	}
	// if(!self.dmg)   { self.dmg = 2; }
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 184863, 2.0f);
	}
	// if(VR_GameUtil_EnableHoneyExtensions() && !self.lefty)
	t2 = qc::VR_GameUtil_EnableHoneyExtensions();
	t3 = t2 != 0.0f;
	if (QI(t3))
	{
		t3 = !E(G->self)->lefty;
	}
	if (t2 && t3)
	{
		// self.lefty = 1;
		QSETF(G->self, fld::lefty, 184873, 1.0f);
	}
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 184876, E(G->self)->origin);
	// tempVect = self.movedir;
	v0 = E(G->self)->movedir;
	// if(tempVect_x < 0)
	if (v0.x < 0.0f)
	{
		// tempVect_x = 0 - tempVect_x;
		v0.x = 0.0f - v0.x;
	}
	// if(tempVect_y < 0)
	if (v0.y < 0.0f)
	{
		// tempVect_y = 0 - tempVect_y;
		v0.y = 0.0f - v0.y;
	}
	// if(mgExplicitMove) {
	if (mgExplicitMove != 0.0f)
	{
		// self.pos2 = self.pos1 + self.movedir;
		QSETV3(G->self, fld::pos2, 184890, E(G->self)->pos1 + E(G->self)->movedir);
		// self.angles = '0 0 0';
		QSETV3(G->self, fld::angles, 184892, glm::vec3(0.0f, 0.0f, 0.0f));
		// else if(!self.pos2) // HONEY
	}
	else if (qvnot(E(G->self)->pos2))
	{
		// self.pos2 = self.pos1 + self.movedir*(fabs(tempVect*self.size) - self.lip);
		v1 = E(G->self)->pos1;
		v2 = E(G->self)->movedir;
		v1 = v1 + (v2 * (qbi::fabs(qdot(v0, E(G->self)->size)) - E(G->self)->lip));
		QSETV3(G->self, fld::pos2, 184907, v1);
		// else
		// self.pos2 = self.pos1 + self.pos2;
	}
	else
	{
		QSETV3(G->self, fld::pos2, 184913, E(G->self)->pos1 + E(G->self)->pos2);
		// if(self.spawnflags & DOOR_START_OPEN)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin(self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// self.pos2 = self.pos1;
		QSETV3(G->self, fld::pos2, 184923, E(G->self)->pos1);
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 184926, E(G->self)->origin);
	}
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 184928, G->TRUE_);
	// if(self.health)
	if (E(G->self)->health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 184933, G->TRUE_);
		// self.th_die = door_killed;
		QSETI(G->self, fld::th_die, 184935, G->door_killed);
	}
	// if(self.vr_itemId)
	if (E(G->self)->vr_itemId != 0.0f)
	{
		// self.wait = -1;
		QSETF(G->self, fld::wait, 184940, -1.0f);
	}
	// self.touch = door_touch;
	QSETI(G->self, fld::touch, 184942, G->door_touch);
	// self.think = LinkDoors;
	QSETI(G->self, fld::think, 184944, G->LinkDoors);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 184948, E(G->self)->ltime + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:671
void fd_secret_use ()
{
	QCPP_ENTERF(2390, 6);
	float t0;
	int t1;
	glm::vec3 v0;
	// self.health = 10000;
	QSETF(G->self, fld::health, 184951, 10000.0f);
	// if(self.origin != self.oldorigin)
	if (qvne(E(G->self)->origin, E(G->self)->oldorigin))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.message = string_null;        // no more message
	QSETI(G->self, fld::message, 184958, G->string_null);
	// SUB_UseTargets();                // fire all targets / killtargets
	qc::SUB_UseTargets();
	// if(!(self.spawnflags & SECRET_NO_SHOOT))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_)))
	{
		// self.th_pain = SUB_NullPain;
		QSETI(G->self, fld::th_pain, 184964, G->SUB_NullPain);
		// self.takedamage = DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 184966, 0.0f);
	}
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 184968, glm::vec3(0.0f, 0.0f, 0.0f));
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 184978, E(G->self)->ltime + 0.100000001f);
	// temp = 1 - (self.spawnflags & SECRET_1ST_LEFT);    // 1 or -1
	t0 = 1.0f - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	// makevectors(self.mangle);
	QBUILTIN(qb::makevectors, E(G->self)->mangle);
	// if(!self.t_width)
	if (!QI(E(G->self)->t_width))
	{
		// if(self.spawnflags & SECRET_1ST_DOWN)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self. t_width = fabs(v_up * self.size);
			F(OFS_RETURN) = qbi::fabs(qdot(G->v_up, E(G->self)->size));
			QSETF(G->self, fld::t_width, 184994, F(OFS_RETURN));
			// else
			// self. t_width = fabs(v_right * self.size);
		}
		else
		{
			F(OFS_RETURN) = qbi::fabs(qdot(G->v_right, E(G->self)->size));
			QSETF(G->self, fld::t_width, 185000, F(OFS_RETURN));
			// if(!self.t_length)
		}
	}
	if (!QI(E(G->self)->t_length))
	{
		// self. t_length = fabs(v_forward * self.size);
		F(OFS_RETURN) = qbi::fabs(qdot(G->v_forward, E(G->self)->size));
		QSETF(G->self, fld::t_length, 185007, F(OFS_RETURN));
	}
	// if(!(self.dest1_x|self.dest1_y|self.dest1_z)) // HONEY
	t1 = QI((float)((int)E(G->self)->dest1.x | (int)E(G->self)->dest1.y));
	if (!QI((float)((int)QF(t1) | (int)E(G->self)->dest1.z)))
	{
		// if(self.spawnflags & SECRET_1ST_DOWN)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.dest1 = self.origin - v_up * self.t_width;
			v0 = E(G->self)->origin - (G->v_up * E(G->self)->t_width);
			QSETV3(G->self, fld::dest1, 185023, v0);
			// else
			// self.dest1 = self.origin + v_right * (self.t_width * temp);
		}
		else
		{
			v0 = E(G->self)->origin + (G->v_right * (E(G->self)->t_width * t0));
			QSETV3(G->self, fld::dest1, 185031, v0);
			// if(!(self.dest2_x|self.dest2_y|self.dest2_z)) // HONEY
		}
	}
	t1 = QI((float)((int)E(G->self)->dest2.x | (int)E(G->self)->dest2.y));
	if (!QI((float)((int)QF(t1) | (int)E(G->self)->dest2.z)))
	{
		// self.dest2 = self.dest1 + v_forward * self.t_length;
		v0 = E(G->self)->dest1 + (G->v_forward * E(G->self)->t_length);
		QSETV3(G->self, fld::dest2, 185043, v0);
	}
	// SUB_CalcMove(self.dest1, self.speed, fd_secret_move1);
	qc::SUB_CalcMove(E(G->self)->dest1, E(G->self)->speed, G->fd_secret_move1);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:728
void fd_secret_use_pain (int, float)
{
	QCPP_ENTERF(2391, 1);
	// fd_secret_use();
	qc::fd_secret_use();
	// }
	QCPP_LEAVE(); return;
}

// doors.qc:734
void fd_secret_move1 ()
{
	QCPP_ENTERF(2392, 12);
	// self.nextthink = self.ltime + 1.0;
	QSETF(G->self, fld::nextthink, 185060, E(G->self)->ltime + 1.0f);
	// self.think = fd_secret_move2;
	QSETI(G->self, fld::think, 185062, G->fd_secret_move2);
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:742
void fd_secret_move2 ()
{
	QCPP_ENTERF(2393, 6);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	F(OFS_PARM2) = QF(E(G->self)->noise2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(185076, 5, qct::sound);
	// SUB_CalcMove(self.dest2, self.speed, fd_secret_move3);
	QSETV(OFS_PARM0, E(G->self)->dest2);
	F(OFS_PARM1) = E(G->self)->speed;
	I(OFS_PARM2) = G->fd_secret_move3;
	QCPP_CALL(185080, 3, qct::SUB_CalcMove);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:749
void fd_secret_move3 ()
{
	QCPP_ENTERF(2394, 6);
	float t0;
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	// if(!(self.spawnflags & SECRET_OPEN_ONCE))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 185094, t0);
		// self.think = fd_secret_move4;
		QSETI(G->self, fld::think, 185096, G->fd_secret_move4);
	}
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:760
void fd_secret_move4 ()
{
	QCPP_ENTERF(2395, 6);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	F(OFS_PARM2) = QF(E(G->self)->noise2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(185104, 5, qct::sound);
	// SUB_CalcMove(self.dest1, self.speed, fd_secret_move5);
	QSETV(OFS_PARM0, E(G->self)->dest1);
	F(OFS_PARM1) = E(G->self)->speed;
	I(OFS_PARM2) = G->fd_secret_move5;
	QCPP_CALL(185108, 3, qct::SUB_CalcMove);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:767
void fd_secret_move5 ()
{
	QCPP_ENTERF(2396, 12);
	// self.nextthink = self.ltime + 1.0;
	QSETF(G->self, fld::nextthink, 185112, E(G->self)->ltime + 1.0f);
	// self.think = fd_secret_move6;
	QSETI(G->self, fld::think, 185114, G->fd_secret_move6);
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:774
void fd_secret_move6 ()
{
	QCPP_ENTERF(2397, 6);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	F(OFS_PARM2) = QF(E(G->self)->noise2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(185128, 5, qct::sound);
	// SUB_CalcMove(self.oldorigin, self.speed, fd_secret_done);
	QSETV(OFS_PARM0, E(G->self)->oldorigin);
	F(OFS_PARM1) = E(G->self)->speed;
	I(OFS_PARM2) = G->fd_secret_done;
	QCPP_CALL(185132, 3, qct::SUB_CalcMove);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:780
void fd_secret_done ()
{
	QCPP_ENTERF(2398, 3);
	float t1 = F(80749); // (read before written on a path: the VM's slot)
	int t0;
	// if(!self.targetname || self.spawnflags&SECRET_YES_SHOOT)
	t0 = QI(QCPP_SNOT(E(G->self)->targetname));
	if (!t0)
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (QF(t0) || t1)
	{
		// self.health = 10000;
		QSETF(G->self, fld::health, 185141, 10000.0f);
		// self.takedamage = DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 185143, G->TRUE_);
		// self.th_pain = fd_secret_use_pain;
		QSETI(G->self, fld::th_pain, 185145, G->fd_secret_use_pain);
	}
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:791
void secret_blocked ()
{
	QCPP_ENTERF(2399, 3);
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.attack_finished = time + 0.5;
	QSETF(G->self, fld::attack_finished, 185159, G->time + 0.5f);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
	// };
	QCPP_LEAVE(); return;
}

// doors.qc:806
void secret_touch ()
{
	QCPP_ENTERF(2400, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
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
	// self.attack_finished = time + 2;
	QSETF(G->self, fld::attack_finished, 185176, G->time + 2.0f);
	// if(self.message != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->message, I(616))))
	{
		// centerprint(other, self.message);
		qc::centerprint(G->other, QI(QF(E(G->self)->message)));
		// sound(other, CHAN_BODY, "misc/talk.wav", 1, ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_door_secret (0 .5 .8) ? open_once 1st_left 1st_down no_shoot always_shoot
Basic secret door. Slides back, then to the side. Angle determines direction.
wait  = # of seconds before coming back
1st_left = 1st move is left of arrow
1st_down = 1st move is down from arrow
always_shoot = even if targeted, keep shootable
t_width = override WIDTH to move back (or height if going down)
t_length = override LENGTH to move sideways
"dmg"        damage to inflict when blocked (2 default)

If a secret door has a targetname, it will only be opened by it's botton or trigger, not by damage.
"sounds"
1) medieval
2) metal
3) base
*/
// doors.qc:840
void func_door_secret ()
{
	QCPP_ENTERF(2401, 3);
	float t0, t1;
	glm::vec3 v0;
	// if(self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// self.sounds = 3;
		QSETF(G->self, fld::sounds, 185194, 3.0f);
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// precache_sound("doors/latch2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56708, "doors/latch2.wav"));
		// precache_sound("doors/winch2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56709, "doors/winch2.wav"));
		// precache_sound("doors/drclos4.wav");
		QBUILTIN(qb::precache_sound, QSTR(55537, "doors/drclos4.wav"));
		// self.noise1 = "doors/latch2.wav";
		QSETI(G->self, fld::noise1, 185205, QSTR(56708, "doors/latch2.wav"));
		// self.noise2 = "doors/winch2.wav";
		QSETI(G->self, fld::noise2, 185207, QSTR(56709, "doors/winch2.wav"));
		// self.noise3 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise3, 185209, QSTR(55537, "doors/drclos4.wav"));
	}
	// if(self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// precache_sound("doors/airdoor1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56710, "doors/airdoor1.wav"));
		// precache_sound("doors/airdoor2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise2 = "doors/airdoor1.wav";
		QSETI(G->self, fld::noise2, 185218, QSTR(56710, "doors/airdoor1.wav"));
		// self.noise1 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise1, 185220, QSTR(56711, "doors/airdoor2.wav"));
		// self.noise3 = "doors/airdoor2.wav";
		QSETI(G->self, fld::noise3, 185222, QSTR(56711, "doors/airdoor2.wav"));
	}
	// if(self.sounds == 3)
	if (E(G->self)->sounds == 3.0f)
	{
		// precache_sound("doors/basesec1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56712, "doors/basesec1.wav"));
		// precache_sound("doors/basesec2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56713, "doors/basesec2.wav"));
		// self.noise2 = "doors/basesec1.wav";
		QSETI(G->self, fld::noise2, 185231, QSTR(56712, "doors/basesec1.wav"));
		// self.noise1 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise1, 185233, QSTR(56713, "doors/basesec2.wav"));
		// self.noise3 = "doors/basesec2.wav";
		QSETI(G->self, fld::noise3, 185235, QSTR(56713, "doors/basesec2.wav"));
	}
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 2;
		QSETF(G->self, fld::dmg, 185239, 2.0f);
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 185242, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 185244, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 185246, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 185248, G->AID_PLASMA_);
	// self.classname = "door";
	QSETI(G->self, fld::classname, 185250, QSTR(55536, "door"));
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// if(self.dest2_x|self.dest2_y|self.dest2_z)
	t0 = (float)((int)E(G->self)->dest2.x | (int)E(G->self)->dest2.y);
	if ((float)((int)t0 | (int)E(G->self)->dest2.z) != 0.0f)
	{
		// self.dest2 = self.origin + self.dest2 + self.dest1;
		v0 = E(G->self)->origin + E(G->self)->dest2;
		QSETV3(G->self, fld::dest2, 185270, v0 + E(G->self)->dest1);
	}
	// if(self.dest1_x|self.dest1_y|self.dest1_z)
	t0 = (float)((int)E(G->self)->dest1.x | (int)E(G->self)->dest1.y);
	t1 = E(G->self)->dest1.z;
	if ((float)((int)t0 | (int)t1) != 0.0f)
	{
		// self.dest1 = self.origin + self.dest1;
		QSETV3(G->self, fld::dest1, 185282, E(G->self)->origin + E(G->self)->dest1);
	}
	// self.touch = secret_touch;
	QSETI(G->self, fld::touch, 185284, G->secret_touch);
	// self.blocked = secret_blocked;
	QSETI(G->self, fld::blocked, 185286, G->secret_blocked);
	// if(!self.speed) // HONEY
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 50;
		QSETF(G->self, fld::speed, 185290, 50.0f);
	}
	// self.use = fd_secret_use;
	QSETI(G->self, fld::use, 185292, G->fd_secret_use);
	// if(!self.targetname || self.spawnflags&SECRET_YES_SHOOT)
	if (QCPP_SNOT(E(G->self)->targetname) || (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
	{
		// self.health = 10000;
		QSETF(G->self, fld::health, 185301, 10000.0f);
		// self.takedamage = DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 185303, G->TRUE_);
		// self.th_pain = fd_secret_use_pain;
		QSETI(G->self, fld::th_pain, 185305, G->fd_secret_use_pain);
		// self.th_die = fd_secret_use;
		QSETI(G->self, fld::th_die, 185307, G->fd_secret_use);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 185310, E(G->self)->origin);
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 5;        // 5 seconds before closing
		QSETF(G->self, fld::wait, 185314, 5.0f);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void door_blocked ()
{
	float *const qg = qcvm->globals;
	qc::door_blocked ();
	QCPP_DONEG();
}
void door_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::door_hit_top ();
	QCPP_DONEG();
}
void door_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::door_hit_bottom ();
	QCPP_DONEG();
}
void door_go_down ()
{
	float *const qg = qcvm->globals;
	qc::door_go_down ();
	QCPP_DONEG();
}
void door_go_up ()
{
	float *const qg = qcvm->globals;
	qc::door_go_up ();
	QCPP_DONEG();
}
void door_fire ()
{
	float *const qg = qcvm->globals;
	qc::door_fire ();
	QCPP_DONEG();
}
void door_use ()
{
	float *const qg = qcvm->globals;
	qc::door_use ();
	QCPP_DONEG();
}
void door_trigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::door_trigger_touch ();
	QCPP_DONEG();
}
void door_killed ()
{
	float *const qg = qcvm->globals;
	qc::door_killed ();
	QCPP_DONEG();
}
void door_touch ()
{
	float *const qg = qcvm->globals;
	qc::door_touch ();
	QCPP_DONEG();
}
void spawn_field ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::spawn_field (QV(OFS_PARM0), QV(OFS_PARM1));
}
void EntitiesTouching ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::EntitiesTouching (I(OFS_PARM0), I(OFS_PARM1));
}
void LinkDoors ()
{
	float *const qg = qcvm->globals;
	qc::LinkDoors ();
	QCPP_DONEG();
}
void func_door ()
{
	float *const qg = qcvm->globals;
	qc::func_door ();
	QCPP_DONEG();
}
void fd_secret_use ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_use ();
	QCPP_DONEG();
}
void fd_secret_use_pain ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_use_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void fd_secret_move1 ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_move1 ();
	QCPP_DONEG();
}
void fd_secret_move2 ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_move2 ();
	QCPP_DONEG();
}
void fd_secret_move3 ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_move3 ();
	QCPP_DONEG();
}
void fd_secret_move4 ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_move4 ();
	QCPP_DONEG();
}
void fd_secret_move5 ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_move5 ();
	QCPP_DONEG();
}
void fd_secret_move6 ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_move6 ();
	QCPP_DONEG();
}
void fd_secret_done ()
{
	float *const qg = qcvm->globals;
	qc::fd_secret_done ();
	QCPP_DONEG();
}
void secret_blocked ()
{
	float *const qg = qcvm->globals;
	qc::secret_blocked ();
	QCPP_DONEG();
}
void secret_touch ()
{
	float *const qg = qcvm->globals;
	qc::secret_touch ();
	QCPP_DONEG();
}
void func_door_secret ()
{
	float *const qg = qcvm->globals;
	qc::func_door_secret ();
	QCPP_DONEG();
}
} // namespace qct
