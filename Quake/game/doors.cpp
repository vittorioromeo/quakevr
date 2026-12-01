// doors.cpp -- the game code of QuakeC's doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/doors.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int lefty = 471;
constexpr int message = 99;
constexpr int cnt = 519;
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int door_blocked = 2376;
constexpr int door_hit_top = 2377;
constexpr int door_hit_bottom = 2378;
constexpr int door_go_down = 2379;
constexpr int door_go_up = 2380;
constexpr int door_fire = 2381;
constexpr int door_use = 2382;
constexpr int door_trigger_touch = 2383;
constexpr int door_killed = 2384;
constexpr int door_touch = 2385;
constexpr int spawn_field = 2386;
constexpr int EntitiesTouching = 2387;
constexpr int LinkDoors = 2388;
constexpr int func_door = 2389;
constexpr int fd_secret_use = 2390;
constexpr int fd_secret_use_pain = 2391;
constexpr int fd_secret_move1 = 2392;
constexpr int fd_secret_move2 = 2393;
constexpr int fd_secret_move3 = 2394;
constexpr int fd_secret_move4 = 2395;
constexpr int fd_secret_move5 = 2396;
constexpr int fd_secret_move6 = 2397;
constexpr int fd_secret_done = 2398;
constexpr int secret_blocked = 2399;
constexpr int secret_touch = 2400;
constexpr int func_door_secret = 2401;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cross_connected_doors {56700}; // "cross connected doors"
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm door_fire_self_owner_self {56690}; // "door_fire: self.owner != self"
constexpr game::StrImm doors_airdoor1_wav {56710}; // "doors/airdoor1.wav"
constexpr game::StrImm doors_airdoor2_wav {56711}; // "doors/airdoor2.wav"
constexpr game::StrImm doors_basesec1_wav {56712}; // "doors/basesec1.wav"
constexpr game::StrImm doors_basesec2_wav {56713}; // "doors/basesec2.wav"
constexpr game::StrImm doors_basetry_wav {55510}; // "doors/basetry.wav"
constexpr game::StrImm doors_baseuse_wav {55511}; // "doors/baseuse.wav"
constexpr game::StrImm doors_ddoor1_wav {56706}; // "doors/ddoor1.wav"
constexpr game::StrImm doors_ddoor2_wav {56707}; // "doors/ddoor2.wav"
constexpr game::StrImm doors_doormv1_wav {55538}; // "doors/doormv1.wav"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm doors_hydro1_wav {56702}; // "doors/hydro1.wav"
constexpr game::StrImm doors_hydro2_wav {56703}; // "doors/hydro2.wav"
constexpr game::StrImm doors_latch2_wav {56708}; // "doors/latch2.wav"
constexpr game::StrImm doors_medtry_wav {55514}; // "doors/medtry.wav"
constexpr game::StrImm doors_meduse_wav {55515}; // "doors/meduse.wav"
constexpr game::StrImm doors_runetry_wav {55512}; // "doors/runetry.wav"
constexpr game::StrImm doors_runeuse_wav {55513}; // "doors/runeuse.wav"
constexpr game::StrImm doors_stndr1_wav {56704}; // "doors/stndr1.wav"
constexpr game::StrImm doors_stndr2_wav {56705}; // "doors/stndr2.wav"
constexpr game::StrImm doors_winch2_wav {56709}; // "doors/winch2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm no_worldtype_set_nl {56701}; // "no worldtype set!\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm you_need_the_gold_key {56696}; // "You need the gold key"
constexpr game::StrImm you_need_the_gold_keycard {56694}; // "You need the gold keycard"
constexpr game::StrImm you_need_the_gold_runekey {56695}; // "You need the gold runekey"
constexpr game::StrImm you_need_the_silver_key {56693}; // "You need the silver key"
constexpr game::StrImm you_need_the_silver_keycard {56691}; // "You need the silver keycard"
constexpr game::StrImm you_need_the_silver_runekey {56692}; // "You need the silver runekey"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// doors.qc:32
void door_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_blocked);
	float t0, t1;
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of a lift door's shaft (vr_ai_props.qc); the bounce is Quake's
	qc::VR_Shaft_Blocked (G->other);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
	// if(MG_WorldCampaign() && (self.spawnflags & 64)) return; // Authored crusher, not Honey trigger-on-end.
	t0 = qc::MG_WorldCampaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)64.0f);
	}
	if (t0 && t1)
	{
		return;
	}
	// if(self.wait >= 0)
	if (E (G->self)->wait >= 0.0f)
	{
		// if(self.state == STATE_DOWN)
		if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// door_go_up();
			qc::door_go_up ();
			// };
			return;
		}
		// door_go_down();
		qc::door_go_down (game::self ());
	}
	// };
}

// doors.qc:50
void door_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_hit_top);
	const Ent self = game::self ();
	float t1 = F (80749); // (read before written on a path: the VM's slot)
	int t0;
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.state = STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// if(!VR_OtherFlags() && (self.spawnflags & DOOR_TRIGGER_ON_END))
	t0 = QI (!qc::VR_OtherFlags ());
	if (t0)
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (QF (t0) && t1)
	{
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
	}
	// if(self.spawnflags & DOOR_TOGGLE)
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;        // don't come down automatically
		return;
	}
	// self.think = door_go_down;
	self.set (&qfields::think, G->door_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI (self->ltime + self->wait);
	self.set (&qfields::nextthink, QF (t0));
	// };
}

// doors.qc:66
void door_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_hit_bottom);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// };
}

// doors.qc:72
void door_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_go_down);
	float returnSpeed, ternary, t0;
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	// if(self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
	}
	// if(MG_WorldCampaign()) { returnSpeed = self.speed2 ? self.speed2 : self.speed; }
	t0 = qc::MG_WorldCampaign () != 0.0f;
	if (QI (t0))
	{
		if (self->speed2 != 0.0f)
		{
			ternary = self->speed2;
		}
		else
		{
			ternary = self->speed;
		}
		returnSpeed = ternary;
		// else if(self.cnt) { returnSpeed = self.speed * self.cnt; }
	}
	else if (self->cnt != 0.0f)
	{
		returnSpeed = self->speed * self->cnt;
		// else { returnSpeed = self.speed; }
	}
	else
	{
		returnSpeed = self->speed;
		// self.state = STATE_DOWN;
	}
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove(self.pos1, returnSpeed, door_hit_bottom);
	qc::SUB_CalcMove (self, self->pos1, returnSpeed, G->door_hit_bottom);
	// };
}

// doors.qc:92
void door_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_go_up);
	const Ent self = game::self ();
	float t0, t1;
	// if(self.state == STATE_UP)
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// return;        // allready going up
		return;
	}
	// if(self.state == STATE_TOP)
	if (self->state == G->cVR_OffHand)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// SUB_CalcMove (self.pos2, self.speed, door_hit_top);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->door_hit_top);
	// if(MG_WorldCampaign() || !(self.spawnflags & DOOR_TRIGGER_ON_END)) { // HONEY
	t0 = qc::MG_WorldCampaign ();
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = !(float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 || t1)
	{
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
	}
	// };
}

// doors.qc:121
void door_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_fire);
	float t1 = F (80749); // (read before written on a path: the VM's slot)
	int oself, starte, t0;
	// if(self.owner != self)
	if (E (G->self)->owner != G->self)
	{
		// objerror ("door_fire: self.owner != self");
		bi::objerror (qstr::door_fire_self_owner_self);
	}
	// if(self.vr_itemId)
	if (E (G->self)->vr_itemId != 0.0f)
	{
		// sound(self, CHAN_ITEM, self.noise4, 1, ATTN_NORM);
		qc::sound (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, game::Str (QI (E (G->self)->noise4.bits ())), 1.0f, G->TRUE_);
		// if(self.lefty)
		if (E (G->self)->lefty != 0.0f)
		{
			// self.vr_itemId = 0;
			game::self ().set (&qfields::vr_itemId, 0.0f);
			// self.touch = SUB_Null;
			game::self ().set (&qfields::touch, G->SUB_Null);
			// self.goalentity = activator; // Save activator here
			game::self ().set (&qfields::goalentity, G->activator);
			// SUB_DoLater(door_fire, self.lefty); // Delay opening
			qc::SUB_DoLater (G->door_fire, E (G->self)->lefty);
			// return;
			return;
		}
		// if(self.lefty)
	}
	if (E (G->self)->lefty != 0.0f)
	{
		// activator = self.goalentity; //Restore activator here
		G->activator = E (G->self)->goalentity;
		// self.lefty = 0;
		game::self ().set (&qfields::lefty, 0.0f);
	}
	// self.message = string_null;        // no more message
	game::self ().set (&qfields::message, G->string_null);
	// oself = self;
	oself = G->self.ofs ();
	// if(self.spawnflags & DOOR_TOGGLE)
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if(self.state == STATE_UP || self.state == STATE_TOP)
		t0 = QI (E (G->self)->state == G->VR_ATT_DAGGER_);
		if (!t0)
		{
			t1 = E (G->self)->state == G->cVR_OffHand;
		}
		if (QF (t0) || t1)
		{
			// starte = self;
			starte = G->self.ofs ();
			// door_go_down();
			do
			{
				frame.loop ();
				qc::door_go_down (game::self ());
				// self = self.enemy;
				G->self = E (G->self)->enemy;
				// } while((self != starte) && (self != world));
			} while ((G->self.ofs () != starte) && (G->self != G->world));
			// self = oself;
			G->self = Ent (oself);
			// return;
			return;
		}
		// starte = self;
	}
	starte = G->self.ofs ();
	// door_go_up();
	do
	{
		frame.loop ();
		qc::door_go_up ();
		// self = self.enemy;
		G->self = E (G->self)->enemy;
		// } while((self != starte) && (self != world));
	} while ((G->self.ofs () != starte) && (G->self != G->world));
	// self = oself;
	G->self = Ent (oself);
	// };
}

// doors.qc:183
void door_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_use);
	// self.message = "";            // door message are for touch only
	game::self ().set (&qfields::message, qstr::empty);
	// self.owner.message = "";
	Ent (E (G->self)->owner).set (&qfields::message, qstr::empty);
	// self.enemy.message = "";
	Ent (E (G->self)->enemy).set (&qfields::message, qstr::empty);
	// oself = self;
	// self = self.owner;
	const SelfScope selfScope (E (G->self)->owner);
	// door_fire();
	qc::door_fire ();
	// self = oself;
	// };
}

// doors.qc:197
void door_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_trigger_touch);
	// if(other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(time < self.attack_finished)
	if (G->time < E (G->self)->attack_finished)
	{
		// return;
		return;
	}
	// self.attack_finished = time + 1;
	game::self ().set (&qfields::attack_finished, G->time + 1.0f);
	// activator = other;
	G->activator = G->other;
	// self = self.owner;
	G->self = E (G->self)->owner;
	// door_use();
	qc::door_use ();
	// };
}

// doors.qc:214
void door_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_killed);
	// oself = self;
	// self = self.owner;
	const SelfScope selfScope (E (G->self)->owner);
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// self.takedamage = DAMAGE_NO;    // wil be reset upon return
	game::self ().set (&qfields::takedamage, 0.0f);
	// door_use();
	qc::door_use ();
	// self = oself;
	// };
}

// doors.qc:234
void door_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_touch);
	const Ent self = game::self ();
	float ternary, t1;
	int t0;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(self.owner.attack_finished > time)
	if (E (self->owner)->attack_finished > G->time)
	{
		// return;
		return;
	}
	// self.owner.attack_finished = time + 2;
	t1 = G->time + 2.0f;
	self->owner.set (&qfields::attack_finished, t1);
	// if(self.owner.message != "")
	if (QI (QCPP_SNE (E (self->owner)->message, qstr::empty)))
	{
		// centerprint(other, self.owner.message);
		qc::centerprint (G->other, game::Str (QI (E (self->owner)->message.bits ())));
		// sound(other, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
		qc::sound (G->other, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->TRUE_);
	}
	// if(!self.vr_itemId)
	if (!QI (self->vr_itemId))
	{
		// return;
		return;
	}
	// if(!VR_ItemUtil_EntHasItem(other, self.vr_itemId))
	t0 = QI (qc::VR_ItemUtil_EntHasItem (G->other, self->vr_itemId));
	if (!t0)
	{
		// if(self.owner.vr_itemId == IID_KEY1)
		if (E (self->owner)->vr_itemId == G->AID_LAVA_NAILS_)
		{
			// if(world.worldtype == 2)
			if (E (G->world)->worldtype == 2.0f)
			{
				// centerprint(other, "You need the silver keycard");
				qc::centerprint (G->other, qstr::you_need_the_silver_keycard);
				// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
				// else if(world.worldtype == 1)
				return;
			}
			if (E (G->world)->worldtype == 1.0f)
			{
				// centerprint(other, "You need the silver runekey");
				qc::centerprint (G->other, qstr::you_need_the_silver_runekey);
				// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
				// else if((world.worldtype == 0 || world.worldtype == 3))
				return;
			}
			t0 = QI (E (G->world)->worldtype == 0.0f);
			if (!t0)
			{
				t1 = E (G->world)->worldtype == 3.0f;
			}
			if (!(QF (t0) || t1))
			{
				return;
			}
			// centerprint(other, "You need the silver key");
			qc::centerprint (G->other, qstr::you_need_the_silver_key);
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// if(world.worldtype == 2)
		if (E (G->world)->worldtype == 2.0f)
		{
			// centerprint(other, "You need the gold keycard");
			qc::centerprint (G->other, qstr::you_need_the_gold_keycard);
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// else if(world.worldtype == 1)
		if (E (G->world)->worldtype == 1.0f)
		{
			// centerprint(other, "You need the gold runekey");
			qc::centerprint (G->other, qstr::you_need_the_gold_runekey);
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// else if((world.worldtype == 0 || world.worldtype == 3))
		t0 = QI (E (G->world)->worldtype == 0.0f);
		if (!t0)
		{
			t1 = E (G->world)->worldtype == 3.0f;
		}
		if (QF (t0) || t1)
		{
			// centerprint(other, "You need the gold key");
			qc::centerprint (G->other, qstr::you_need_the_gold_key);
			// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
		}
		// return;
		return;
	}
	// if(MGH_Active()) MGH_horde_key_spend(self.vr_itemId == IID_KEY1 ? IT_KEY1 : IT_KEY2);
	t0 = QI (qc::MGH_Active () != 0.0f);
	if (t0)
	{
		if (self->vr_itemId == G->AID_LAVA_NAILS_)
		{
			ternary = G->SPAWNFLAG_SF_AI_BBOX_CHECK_;
		}
		else
		{
			ternary = G->QVR_VRBITS0_MAINHAND_BUSY_;
		}
		qc::MGH_horde_key_spend (ternary);
		// else VR_ItemUtil_EntDelItem(other, self.vr_itemId);
	}
	else
	{
		qc::VR_ItemUtil_EntDelItem (G->other, self->vr_itemId);
		// self.touch = SUB_Null;
	}
	self.set (&qfields::touch, G->SUB_Null);
	// if(self.enemy)
	if (self->enemy)
	{
		// self.enemy.touch = SUB_Null;    // get paired door
		self->enemy.set (&qfields::touch, G->SUB_Null);
	}
	// activator = other;
	G->activator = G->other;
	// door_use();
	qc::door_use ();
	// };
}

// doors.qc:320
Ent spawn_field (Ent self, glm::vec3 fmins, glm::vec3 fmaxs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_field);
	int trigger;
	glm::vec3 t1, t2;
	// trigger = spawn();
	trigger = bi::spawn ().ofs ();
	// trigger.movetype = MOVETYPE_NONE;
	Ent (trigger).set (&qfields::movetype, 0.0f);
	// trigger.solid = SOLID_TRIGGER;
	Ent (trigger).set (&qfields::solid, G->TRUE_);
	// trigger.owner = self; //Always the master door...
	Ent (trigger).set (&qfields::owner, self);
	// if(self.cnt)
	if (self->cnt != 0.0f)
	{
		// trigger.touch = door_temp_trigger_touch;
		Ent (trigger).set (&qfields::touch, G->door_temp_trigger_touch);
		// else
		// trigger.touch = door_trigger_touch;
	}
	else
	{
		Ent (trigger).set (&qfields::touch, G->door_trigger_touch);
		// t1 = fmins;
	}
	t1 = fmins;
	// t2 = fmaxs;
	t2 = fmaxs;
	// setsize(trigger, t1 - '60 60 8', t2 + '60 60 8');
	bi::setsize (Ent (trigger), t1 - glm::vec3 (60.0f, 60.0f, 8.0f), t2 + glm::vec3 (60.0f, 60.0f, 8.0f));
	// return (trigger);
	return Ent (trigger);
}

// doors.qc:347
float EntitiesTouching (Ent e1, Ent e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::EntitiesTouching);
	// if(e1.mins_x > e2.maxs_x)
	if (E (e1)->mins.x > E (e2)->maxs.x)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e1.mins_y > e2.maxs_y)
	if (E (e1)->mins.y > E (e2)->maxs.y)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e1.mins_z > e2.maxs_z)
	if (E (e1)->mins.z > E (e2)->maxs.z)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e1.maxs_x < e2.mins_x)
	if (E (e1)->maxs.x < E (e2)->mins.x)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e1.maxs_y < e2.mins_y)
	if (E (e1)->maxs.y < E (e2)->mins.y)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e1.maxs_z < e2.mins_z)
	if (E (e1)->maxs.z < E (e2)->mins.z)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// doors.qc:373
void LinkDoors ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LinkDoors);
	int t7 = I (80749); // (read before written on a path: the VM's slot)
	int t, starte, t0;
	glm::vec3 cmins, cmaxs;
	// if(self.enemy)
	if (E (G->self)->enemy)
	{
		// return;        // already linked by another door
		return;
	}
	// if(self.spawnflags & DOOR_DONT_LINK)
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		game::self ().set (&qfields::enemy, G->self);
		game::self ().set (&qfields::owner, G->self);
		// return;        // don't want to link this door
		return;
	}
	// cmins = self.mins;
	cmins = E (G->self)->mins;
	// cmaxs = self.maxs;
	cmaxs = E (G->self)->maxs;
	// starte = self;
	starte = G->self.ofs ();
	// t = self;
	t = G->self.ofs ();
	// self.owner = starte;            // master door
	for (;;)
	{
		frame.loop ();
		game::self ().set (&qfields::owner, Ent (starte));
		// if(self.health)
		if (E (G->self)->health != 0.0f)
		{
			// starte.health = self.health;
			t7 = QCPP_ADDRESS (starte, fld::health, 184611);
			QCPP_STOREP (t7, QI (E (G->self)->health));
		}
		// if(self.cnt)
		if (E (G->self)->cnt != 0.0f)
		{
			// starte.cnt = self.cnt;
			t7 = QCPP_ADDRESS (starte, fld::cnt, 184617);
			QCPP_STOREP (t7, QI (E (G->self)->cnt));
		}
		// if(self.lefty)
		if (E (G->self)->lefty != 0.0f)
		{
			// starte.lefty = self.lefty;
			t7 = QCPP_ADDRESS (starte, fld::lefty, 184623);
			QCPP_STOREP (t7, QI (E (G->self)->lefty));
		}
		// if(self.targetname != NULLSTR)
		if (QI (QCPP_SNE (E (G->self)->targetname, I (616))))
		{
			// starte.targetname = self.targetname;
			t7 = QCPP_ADDRESS (starte, fld::targetname, 184629);
			QCPP_STOREP (t7, E (G->self)->targetname);
		}
		// if(self.message != "")
		if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
		{
			// starte.message = self.message;
			t7 = QCPP_ADDRESS (starte, fld::message, 184635);
			QCPP_STOREP (t7, E (G->self)->message);
		}
		// t = find(t, classname, self.classname);
		t = bi::find (Ent (t), fld::classname, E (G->self)->classname).ofs ();
		// if(!t)
		if (!t)
		{
			// self.enemy = starte;        // make the chain a loop
			game::self ().set (&qfields::enemy, Ent (starte));
			// self = self.owner;
			G->self = E (G->self)->owner;
			// if(self.health)
			if (E (G->self)->health != 0.0f)
			{
				// return;
				return;
			}
			// if(self.targetname != "" && /* HONEY ./ !self.cnt)
			t0 = QI (QCPP_SNE (E (G->self)->targetname, qstr::empty));
			if (t0)
			{
				t7 = QI (!E (G->self)->cnt);
			}
			if (QF (t0) && QF (t7))
			{
				// return;
				return;
			}
			// if(self.vr_itemId)
			if (E (G->self)->vr_itemId != 0.0f)
			{
				// return;
				return;
			}
			// self.owner.trigger_field = spawn_field(cmins, cmaxs);
			t0 = E (G->self)->owner.ofs ();
			Ent (t0).set (&qfields::trigger_field, qc::spawn_field (game::self (), cmins, cmaxs));
			// return;
			return;
		}
		// if(EntitiesTouching(self,t))
		t0 = QI (qc::EntitiesTouching (G->self, Ent (t)) != 0.0f);
		if (!t0)
			continue;
		// if(t.enemy)
		if (E (t)->enemy)
		{
			// objerror ("cross connected doors");
			bi::objerror (qstr::cross_connected_doors);
		}
		// self.enemy = t;
		game::self ().set (&qfields::enemy, Ent (t));
		// self = t;
		G->self = Ent (t);
		// if(t.mins_x < cmins_x)
		if (E (t)->mins.x < cmins.x)
		{
			// cmins_x = t.mins_x;
			cmins.x = E (t)->mins.x;
		}
		// if(t.mins_y < cmins_y)
		if (E (t)->mins.y < cmins.y)
		{
			// cmins_y = t.mins_y;
			cmins.y = E (t)->mins.y;
		}
		// if(t.mins_z < cmins_z)
		if (E (t)->mins.z < cmins.z)
		{
			// cmins_z = t.mins_z;
			cmins.z = E (t)->mins.z;
		}
		// if(t.maxs_x > cmaxs_x)
		if (E (t)->maxs.x > cmaxs.x)
		{
			// cmaxs_x = t.maxs_x;
			cmaxs.x = E (t)->maxs.x;
		}
		// if(t.maxs_y > cmaxs_y)
		if (E (t)->maxs.y > cmaxs.y)
		{
			// cmaxs_y = t.maxs_y;
			cmaxs.y = E (t)->maxs.y;
		}
		// if(t.maxs_z > cmaxs_z)
		if (!(E (t)->maxs.z > cmaxs.z))
			continue;
		// cmaxs_z = t.maxs_z;
		cmaxs.z = E (t)->maxs.z;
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
void func_door (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_door);
	float t3 = F (80749); // (read before written on a path: the VM's slot)
	float mgExplicitMove, t2;
	glm::vec3 v0, v1, v2;
	// if(VR_SF_SpawnInhibited()) return;
	t2 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t2))
	{
		return;
	}
	// float mgExplicitMove = MG_ExplicitMoveDir();
	mgExplicitMove = qc::MG_ExplicitMoveDir (self);
	// if((world.worldtype == 0 || world.worldtype == 3))
	if (E (G->world)->worldtype == 0.0f || E (G->world)->worldtype == 3.0f)
	{
		// precache_sound("doors/medtry.wav");
		bi::precache_sound (qstr::doors_medtry_wav);
		// precache_sound("doors/meduse.wav");
		bi::precache_sound (qstr::doors_meduse_wav);
		// self.noise3 = "doors/medtry.wav";
		self.set (&qfields::noise3, qstr::doors_medtry_wav);
		// self.noise4 = "doors/meduse.wav";
		self.set (&qfields::noise4, qstr::doors_meduse_wav);
		// else if(world.worldtype == 1)
	}
	else if (E (G->world)->worldtype == 1.0f)
	{
		// precache_sound("doors/runetry.wav");
		bi::precache_sound (qstr::doors_runetry_wav);
		// precache_sound("doors/runeuse.wav");
		bi::precache_sound (qstr::doors_runeuse_wav);
		// self.noise3 = "doors/runetry.wav";
		self.set (&qfields::noise3, qstr::doors_runetry_wav);
		// self.noise4 = "doors/runeuse.wav";
		self.set (&qfields::noise4, qstr::doors_runeuse_wav);
		// else if(world.worldtype == 2)
	}
	else if (E (G->world)->worldtype == 2.0f)
	{
		// precache_sound("doors/basetry.wav");
		bi::precache_sound (qstr::doors_basetry_wav);
		// precache_sound("doors/baseuse.wav");
		bi::precache_sound (qstr::doors_baseuse_wav);
		// self.noise3 = "doors/basetry.wav";
		self.set (&qfields::noise3, qstr::doors_basetry_wav);
		// self.noise4 = "doors/baseuse.wav";
		self.set (&qfields::noise4, qstr::doors_baseuse_wav);
		// else
		// dprint("no worldtype set!\n");
	}
	else
	{
		bi::dprint (qstr::no_worldtype_set_nl);
		// if(self.sounds == 0)
	}
	switch (qcpp_case (self->sounds))
	{
		case 0:
			// precache_sound("misc/null.wav");
			bi::precache_sound (qstr::misc_null_wav);
			// precache_sound("misc/null.wav");
			bi::precache_sound (qstr::misc_null_wav);
			// self.noise1 = "misc/null.wav";
			self.set (&qfields::noise1, qstr::misc_null_wav);
			// self.noise2 = "misc/null.wav";
			self.set (&qfields::noise2, qstr::misc_null_wav);
			// else if(self.sounds == 1)
			break;
		case 1:
			// precache_sound("doors/drclos4.wav");
			bi::precache_sound (qstr::doors_drclos4_wav);
			// precache_sound("doors/doormv1.wav");
			bi::precache_sound (qstr::doors_doormv1_wav);
			// self.noise1 = "doors/drclos4.wav";
			self.set (&qfields::noise1, qstr::doors_drclos4_wav);
			// self.noise2 = "doors/doormv1.wav";
			self.set (&qfields::noise2, qstr::doors_doormv1_wav);
			// else if(self.sounds == 2)
			break;
		case 2:
			// precache_sound("doors/hydro1.wav");
			bi::precache_sound (qstr::doors_hydro1_wav);
			// precache_sound("doors/hydro2.wav");
			bi::precache_sound (qstr::doors_hydro2_wav);
			// self.noise2 = "doors/hydro1.wav";
			self.set (&qfields::noise2, qstr::doors_hydro1_wav);
			// self.noise1 = "doors/hydro2.wav";
			self.set (&qfields::noise1, qstr::doors_hydro2_wav);
			// else if(self.sounds == 3)
			break;
		case 3:
			// precache_sound("doors/stndr1.wav");
			bi::precache_sound (qstr::doors_stndr1_wav);
			// precache_sound("doors/stndr2.wav");
			bi::precache_sound (qstr::doors_stndr2_wav);
			// self.noise2 = "doors/stndr1.wav";
			self.set (&qfields::noise2, qstr::doors_stndr1_wav);
			// self.noise1 = "doors/stndr2.wav";
			self.set (&qfields::noise1, qstr::doors_stndr2_wav);
			// else if(self.sounds == 4)
			break;
		case 4:
			// precache_sound("doors/ddoor1.wav");
			bi::precache_sound (qstr::doors_ddoor1_wav);
			// precache_sound("doors/ddoor2.wav");
			bi::precache_sound (qstr::doors_ddoor2_wav);
			// self.noise1 = "doors/ddoor2.wav";
			self.set (&qfields::noise1, qstr::doors_ddoor2_wav);
			// self.noise2 = "doors/ddoor1.wav";
			self.set (&qfields::noise2, qstr::doors_ddoor1_wav);
			break;
	}
	// if(!self.movedir)
	if (qvnot (self->movedir))
	{
		// SetMovedir();
		qc::SetMovedir (self);
	}
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.classname = "door";
	self.set (&qfields::classname, qstr::door);
	// self.blocked = door_blocked;
	self.set (&qfields::blocked, G->door_blocked);
	// self.use = door_use;
	self.set (&qfields::use, G->door_use);
	// if(self.spawnflags & DOOR_SILVER_KEY)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.vr_itemId = IID_KEY1;
		self.set (&qfields::vr_itemId, G->AID_LAVA_NAILS_);
	}
	// if(self.spawnflags & DOOR_GOLD_KEY)
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.vr_itemId = IID_KEY2;
		self.set (&qfields::vr_itemId, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if(!self.speed) { self.speed = 100; }
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	// if(!self.wait)  { self.wait = 3; }
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	// if(!self.lip)   { self.lip = 8; }
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 8.0f);
	}
	// if(!self.dmg)   { self.dmg = 2; }
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	// if(VR_GameUtil_EnableHoneyExtensions() && !self.lefty)
	t2 = qc::VR_GameUtil_EnableHoneyExtensions ();
	t3 = t2 != 0.0f;
	if (QI (t3))
	{
		t3 = !self->lefty;
	}
	if (t2 && t3)
	{
		// self.lefty = 1;
		self.set (&qfields::lefty, 1.0f);
	}
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// tempVect = self.movedir;
	v0 = self->movedir;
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
		self.set (&qfields::pos2, self->pos1 + self->movedir);
		// self.angles = '0 0 0';
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// else if(!self.pos2) // HONEY
	}
	else if (qvnot (self->pos2))
	{
		// self.pos2 = self.pos1 + self.movedir*(fabs(tempVect*self.size) - self.lip);
		v1 = self->pos1;
		v2 = self->movedir;
		v1 = v1 + (v2 * (qbi::fabs (qdot (v0, self->size)) - self->lip));
		self.set (&qfields::pos2, v1);
		// else
		// self.pos2 = self.pos1 + self.pos2;
	}
	else
	{
		self.set (&qfields::pos2, self->pos1 + self->pos2);
		// if(self.spawnflags & DOOR_START_OPEN)
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin(self, self.pos2);
		bi::setorigin (self, self->pos2);
		// self.pos2 = self.pos1;
		self.set (&qfields::pos2, self->pos1);
		// self.pos1 = self.origin;
		self.set (&qfields::pos1, self->origin);
	}
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.th_die = door_killed;
		self.set (&qfields::th_die, G->door_killed);
	}
	// if(self.vr_itemId)
	if (self->vr_itemId != 0.0f)
	{
		// self.wait = -1;
		self.set (&qfields::wait, -1.0f);
	}
	// self.touch = door_touch;
	self.set (&qfields::touch, G->door_touch);
	// self.think = LinkDoors;
	self.set (&qfields::think, G->LinkDoors);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// };
}

// doors.qc:671
void fd_secret_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_use);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 v0;
	// self.health = 10000;
	self.set (&qfields::health, 10000.0f);
	// if(self.origin != self.oldorigin)
	if (qvne (self->origin, self->oldorigin))
	{
		// return;
		return;
	}
	// self.message = string_null;        // no more message
	self.set (&qfields::message, G->string_null);
	// SUB_UseTargets();                // fire all targets / killtargets
	qc::SUB_UseTargets ();
	// if(!(self.spawnflags & SECRET_NO_SHOOT))
	if (!QI ((float)((int)self->spawnflags & (int)G->FL_CLIENT_)))
	{
		// self.th_pain = SUB_NullPain;
		self.set (&qfields::th_pain, G->SUB_NullPain);
		// self.takedamage = DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
	}
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// temp = 1 - (self.spawnflags & SECRET_1ST_LEFT);    // 1 or -1
	t0 = 1.0f - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	// makevectors(self.mangle);
	bi::makevectors (self->mangle);
	// if(!self.t_width)
	if (!QI (self->t_width))
	{
		// if(self.spawnflags & SECRET_1ST_DOWN)
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self. t_width = fabs(v_up * self.size);
			self.set (&qfields::t_width, qbi::fabs (qdot (G->v_up, self->size)));
			// else
			// self. t_width = fabs(v_right * self.size);
		}
		else
		{
			self.set (&qfields::t_width, qbi::fabs (qdot (G->v_right, self->size)));
			// if(!self.t_length)
		}
	}
	if (!QI (self->t_length))
	{
		// self. t_length = fabs(v_forward * self.size);
		self.set (&qfields::t_length, qbi::fabs (qdot (G->v_forward, self->size)));
	}
	// if(!(self.dest1_x|self.dest1_y|self.dest1_z)) // HONEY
	t1 = QI ((float)((int)self->dest1.x | (int)self->dest1.y));
	if (!QI ((float)((int)QF (t1) | (int)self->dest1.z)))
	{
		// if(self.spawnflags & SECRET_1ST_DOWN)
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.dest1 = self.origin - v_up * self.t_width;
			v0 = self->origin - (G->v_up * self->t_width);
			self.set (&qfields::dest1, v0);
			// else
			// self.dest1 = self.origin + v_right * (self.t_width * temp);
		}
		else
		{
			v0 = self->origin + (G->v_right * (self->t_width * t0));
			self.set (&qfields::dest1, v0);
			// if(!(self.dest2_x|self.dest2_y|self.dest2_z)) // HONEY
		}
	}
	t1 = QI ((float)((int)self->dest2.x | (int)self->dest2.y));
	if (!QI ((float)((int)QF (t1) | (int)self->dest2.z)))
	{
		// self.dest2 = self.dest1 + v_forward * self.t_length;
		v0 = self->dest1 + (G->v_forward * self->t_length);
		self.set (&qfields::dest2, v0);
	}
	// SUB_CalcMove(self.dest1, self.speed, fd_secret_move1);
	qc::SUB_CalcMove (self, self->dest1, self->speed, G->fd_secret_move1);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	// };
}

// doors.qc:728
void fd_secret_use_pain (Ent, float)
{
	const FnFrame frame (fnum::fd_secret_use_pain);
	// fd_secret_use();
	qc::fd_secret_use ();
	// }
}

// doors.qc:734
void fd_secret_move1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move1);
	// self.nextthink = self.ltime + 1.0;
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	// self.think = fd_secret_move2;
	self.set (&qfields::think, G->fd_secret_move2);
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	// };
}

// doors.qc:742
void fd_secret_move2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move2);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	F (OFS_PARM2) = self->noise2.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (185076, 5, qct::sound);
	// SUB_CalcMove(self.dest2, self.speed, fd_secret_move3);
	qc::SUB_CalcMove (self, self->dest2, self->speed, G->fd_secret_move3);
	// };
}

// doors.qc:749
void fd_secret_move3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move3);
	float t0;
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	// if(!(self.spawnflags & SECRET_OPEN_ONCE))
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// self.think = fd_secret_move4;
		self.set (&qfields::think, G->fd_secret_move4);
	}
	// };
}

// doors.qc:760
void fd_secret_move4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move4);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	F (OFS_PARM2) = self->noise2.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (185104, 5, qct::sound);
	// SUB_CalcMove(self.dest1, self.speed, fd_secret_move5);
	qc::SUB_CalcMove (self, self->dest1, self->speed, G->fd_secret_move5);
	// };
}

// doors.qc:767
void fd_secret_move5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move5);
	// self.nextthink = self.ltime + 1.0;
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	// self.think = fd_secret_move6;
	self.set (&qfields::think, G->fd_secret_move6);
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	// };
}

// doors.qc:774
void fd_secret_move6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move6);
	// sound(self, CHAN_VOICE, self.noise2, 1, ATTN_NORM);
	F (OFS_PARM2) = self->noise2.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (185128, 5, qct::sound);
	// SUB_CalcMove(self.oldorigin, self.speed, fd_secret_done);
	qc::SUB_CalcMove (self, self->oldorigin, self->speed, G->fd_secret_done);
	// };
}

// doors.qc:780
void fd_secret_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_done);
	float t1 = F (80749); // (read before written on a path: the VM's slot)
	int t0;
	// if(!self.targetname || self.spawnflags&SECRET_YES_SHOOT)
	t0 = QI (QCPP_SNOT (self->targetname));
	if (!t0)
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (QF (t0) || t1)
	{
		// self.health = 10000;
		self.set (&qfields::health, 10000.0f);
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.th_pain = fd_secret_use_pain;
		self.set (&qfields::th_pain, G->fd_secret_use_pain);
	}
	// sound(self, CHAN_VOICE, self.noise3, 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	// };
}

// doors.qc:791
void secret_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::secret_blocked);
	// if(time < self.attack_finished)
	if (G->time < E (G->self)->attack_finished)
	{
		// return;
		return;
	}
	// self.attack_finished = time + 0.5;
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
	// };
}

// doors.qc:806
void secret_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::secret_touch);
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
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
	// self.attack_finished = time + 2;
	self.set (&qfields::attack_finished, G->time + 2.0f);
	// if(self.message != NULLSTR)
	if (QI (QCPP_SNE (self->message, I (616))))
	{
		// centerprint(other, self.message);
		qc::centerprint (G->other, self->message);
		// sound(other, CHAN_BODY, "misc/talk.wav", 1, ATTN_NORM);
		qc::sound (G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_talk_wav, 1.0f, G->TRUE_);
	}
	// };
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
void func_door_secret (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_door_secret);
	float t0, t1;
	glm::vec3 v0;
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// self.sounds = 3;
		self.set (&qfields::sounds, 3.0f);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("doors/latch2.wav");
		bi::precache_sound (qstr::doors_latch2_wav);
		// precache_sound("doors/winch2.wav");
		bi::precache_sound (qstr::doors_winch2_wav);
		// precache_sound("doors/drclos4.wav");
		bi::precache_sound (qstr::doors_drclos4_wav);
		// self.noise1 = "doors/latch2.wav";
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		// self.noise2 = "doors/winch2.wav";
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		// self.noise3 = "doors/drclos4.wav";
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("doors/airdoor1.wav");
		bi::precache_sound (qstr::doors_airdoor1_wav);
		// precache_sound("doors/airdoor2.wav");
		bi::precache_sound (qstr::doors_airdoor2_wav);
		// self.noise2 = "doors/airdoor1.wav";
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		// self.noise1 = "doors/airdoor2.wav";
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		// self.noise3 = "doors/airdoor2.wav";
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	// if(self.sounds == 3)
	if (self->sounds == 3.0f)
	{
		// precache_sound("doors/basesec1.wav");
		bi::precache_sound (qstr::doors_basesec1_wav);
		// precache_sound("doors/basesec2.wav");
		bi::precache_sound (qstr::doors_basesec2_wav);
		// self.noise2 = "doors/basesec1.wav";
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		// self.noise1 = "doors/basesec2.wav";
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		// self.noise3 = "doors/basesec2.wav";
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	// if(!self.dmg)
	if (!QI (self->dmg))
	{
		// self.dmg = 2;
		self.set (&qfields::dmg, 2.0f);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.classname = "door";
	self.set (&qfields::classname, qstr::door);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// if(self.dest2_x|self.dest2_y|self.dest2_z)
	t0 = (float)((int)self->dest2.x | (int)self->dest2.y);
	if ((float)((int)t0 | (int)self->dest2.z) != 0.0f)
	{
		// self.dest2 = self.origin + self.dest2 + self.dest1;
		v0 = self->origin + self->dest2;
		self.set (&qfields::dest2, v0 + self->dest1);
	}
	// if(self.dest1_x|self.dest1_y|self.dest1_z)
	t0 = (float)((int)self->dest1.x | (int)self->dest1.y);
	t1 = self->dest1.z;
	if ((float)((int)t0 | (int)t1) != 0.0f)
	{
		// self.dest1 = self.origin + self.dest1;
		self.set (&qfields::dest1, self->origin + self->dest1);
	}
	// self.touch = secret_touch;
	self.set (&qfields::touch, G->secret_touch);
	// self.blocked = secret_blocked;
	self.set (&qfields::blocked, G->secret_blocked);
	// if(!self.speed) // HONEY
	if (!QI (self->speed))
	{
		// self.speed = 50;
		self.set (&qfields::speed, 50.0f);
	}
	// self.use = fd_secret_use;
	self.set (&qfields::use, G->fd_secret_use);
	// if(!self.targetname || self.spawnflags&SECRET_YES_SHOOT)
	if (QCPP_SNOT (self->targetname) || (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
	{
		// self.health = 10000;
		self.set (&qfields::health, 10000.0f);
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.th_pain = fd_secret_use_pain;
		self.set (&qfields::th_pain, G->fd_secret_use_pain);
		// self.th_die = fd_secret_use;
		self.set (&qfields::th_die, G->fd_secret_use);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 5;        // 5 seconds before closing
		self.set (&qfields::wait, 5.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void door_blocked ()
{
	float* const qg = qcvm->globals;
	qc::door_blocked ();
	QCPP_DONEG ();
}
void door_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::door_hit_top ();
	QCPP_DONEG ();
}
void door_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::door_hit_bottom (game::self ());
	QCPP_DONEG ();
}
void door_go_down ()
{
	float* const qg = qcvm->globals;
	qc::door_go_down (game::self ());
	QCPP_DONEG ();
}
void door_go_up ()
{
	float* const qg = qcvm->globals;
	qc::door_go_up ();
	QCPP_DONEG ();
}
void door_fire ()
{
	float* const qg = qcvm->globals;
	qc::door_fire ();
	QCPP_DONEG ();
}
void door_use ()
{
	float* const qg = qcvm->globals;
	qc::door_use ();
	QCPP_DONEG ();
}
void door_trigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::door_trigger_touch ();
	QCPP_DONEG ();
}
void door_killed ()
{
	float* const qg = qcvm->globals;
	qc::door_killed ();
	QCPP_DONEG ();
}
void door_touch ()
{
	float* const qg = qcvm->globals;
	qc::door_touch ();
	QCPP_DONEG ();
}
void spawn_field ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::spawn_field (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void EntitiesTouching ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::EntitiesTouching (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void LinkDoors ()
{
	float* const qg = qcvm->globals;
	qc::LinkDoors ();
	QCPP_DONEG ();
}
void func_door ()
{
	float* const qg = qcvm->globals;
	qc::func_door (game::self ());
	QCPP_DONEG ();
}
void fd_secret_use ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_use ();
	QCPP_DONEG ();
}
void fd_secret_use_pain ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_use_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void fd_secret_move1 ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_move1 (game::self ());
	QCPP_DONEG ();
}
void fd_secret_move2 ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_move2 (game::self ());
	QCPP_DONEG ();
}
void fd_secret_move3 ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_move3 (game::self ());
	QCPP_DONEG ();
}
void fd_secret_move4 ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_move4 (game::self ());
	QCPP_DONEG ();
}
void fd_secret_move5 ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_move5 (game::self ());
	QCPP_DONEG ();
}
void fd_secret_move6 ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_move6 (game::self ());
	QCPP_DONEG ();
}
void fd_secret_done ()
{
	float* const qg = qcvm->globals;
	qc::fd_secret_done (game::self ());
	QCPP_DONEG ();
}
void secret_blocked ()
{
	float* const qg = qcvm->globals;
	qc::secret_blocked ();
	QCPP_DONEG ();
}
void secret_touch ()
{
	float* const qg = qcvm->globals;
	qc::secret_touch (game::self ());
	QCPP_DONEG ();
}
void func_door_secret ()
{
	float* const qg = qcvm->globals;
	qc::func_door_secret (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
