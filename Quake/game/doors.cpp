// doors.cpp -- the game code of QuakeC's doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int health = 48;
constexpr int lefty = 471;
constexpr int message = 99;
constexpr int cnt = 519;
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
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
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int door_temp_trigger_touch = 8371;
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
	// QVR: a monster in the way walks out of a lift door's shaft (vr_ai_props.qc); the bounce is Quake's
	qc::VR_Shaft_Blocked (G->other);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
	// Authored crusher, not Honey trigger-on-end.
	float t0 = qc::MG_WorldCampaign ();
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)64.0f);
	}
	if (t0 && t1)
	{
		return;
	}
	if (E (G->self)->wait >= 0.0f)
	{
		if (E (G->self)->state == qk::STATE_DOWN)
		{
			qc::door_go_up ();
			return;
		}
		qc::door_go_down (game::self ());
	}
}

// doors.qc:50
void door_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_hit_top);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::DOOR_TRIGGER_ON_END))
	{
		qc::SUB_UseTargets ();
	}
	if ((float)((int)self->spawnflags & (int)qk::DOOR_TOGGLE) != 0.0f)
	{
		// don't come down automatically
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::door_go_down));
	self.set (&qfields::nextthink, self->ltime + self->wait);
}

// doors.qc:66
void door_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_hit_bottom);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
}

// doors.qc:72
void door_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_go_down);
	float returnSpeed, ternary;
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::health, self->max_health);
	}
	if (qc::MG_WorldCampaign () != 0.0f)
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
	}
	else if (self->cnt != 0.0f)
	{
		returnSpeed = self->speed * self->cnt;
	}
	else
	{
		returnSpeed = self->speed;
	}
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::SUB_CalcMove (self, self->pos1, returnSpeed, game::Fn (fnum::door_hit_bottom));
}

// doors.qc:92
void door_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_go_up);
	const Ent self = game::self ();
	if (self->state == qk::STATE_UP)
	{
		// allready going up
		return;
	}
	if (self->state == qk::STATE_TOP)
	{
		self.set (&qfields::nextthink, self->ltime + self->wait);
		return;
	}
	qc::sound (G->self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::door_hit_top));
	// HONEY
	if (qc::MG_WorldCampaign () || !(float)((int)self->spawnflags & (int)qk::DOOR_TRIGGER_ON_END))
	{
		qc::SUB_UseTargets ();
	}
}

// doors.qc:121
void door_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_fire);
	float t1 = F (80749); // (read before written on a path: the VM's slot)
	int oself, starte, t0;
	if (E (G->self)->owner != G->self)
	{
		bi::objerror (qstr::door_fire_self_owner_self);
	}
	if (E (G->self)->vr_itemId != 0.0f)
	{
		qc::sound (G->self, qk::CHAN_ITEM, game::Str (QI (E (G->self)->noise4.bits ())), 1.0f, qk::ATTN_NORM);
		if (E (G->self)->lefty != 0.0f)
		{
			game::self ().set (&qfields::vr_itemId, 0.0f);
			game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
			// Save activator here
			game::self ().set (&qfields::goalentity, G->activator);
			// Delay opening
			qc::SUB_DoLater (game::Fn (fnum::door_fire), E (G->self)->lefty);
			return;
		}
	}
	if (E (G->self)->lefty != 0.0f)
	{
		// Restore activator here
		G->activator = E (G->self)->goalentity;
		game::self ().set (&qfields::lefty, 0.0f);
	}
	// no more message
	game::self ().set (&qfields::message, G->string_null);
	oself = G->self.ofs ();
	if ((float)((int)E (G->self)->spawnflags & (int)qk::DOOR_TOGGLE) != 0.0f)
	{
		t0 = QI (E (G->self)->state == qk::STATE_UP);
		if (!t0)
		{
			t1 = E (G->self)->state == qk::STATE_TOP;
		}
		if (QF (t0) || t1)
		{
			starte = G->self.ofs ();
			do
			{
				frame.loop ();
				qc::door_go_down (game::self ());
				G->self = E (G->self)->enemy;
			} while ((G->self.ofs () != starte) && (G->self != G->world));
			G->self = Ent (oself);
			return;
		}
	}
	starte = G->self.ofs ();
	do
	{
		frame.loop ();
		qc::door_go_up ();
		G->self = E (G->self)->enemy;
	} while ((G->self.ofs () != starte) && (G->self != G->world));
	G->self = Ent (oself);
}

// doors.qc:183
void door_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_use);
	// door message are for touch only
	game::self ().set (&qfields::message, qstr::empty);
	Ent (E (G->self)->owner).set (&qfields::message, qstr::empty);
	Ent (E (G->self)->enemy).set (&qfields::message, qstr::empty);
	const SelfScope selfScope (E (G->self)->owner);
	qc::door_fire ();
}

// doors.qc:197
void door_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_trigger_touch);
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	if (G->time < E (G->self)->attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::attack_finished, G->time + 1.0f);
	G->activator = G->other;
	G->self = E (G->self)->owner;
	qc::door_use ();
}

// doors.qc:214
void door_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_killed);
	const SelfScope selfScope (E (G->self)->owner);
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// wil be reset upon return
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::door_use ();
}

// doors.qc:234
void door_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_touch);
	const Ent self = game::self ();
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (self->owner)->attack_finished > G->time)
	{
		return;
	}
	self->owner.set (&qfields::attack_finished, G->time + 2.0f);
	if (QI (QCPP_SNE (E (self->owner)->message, qstr::empty)))
	{
		qc::centerprint (G->other, game::Str (QI (E (self->owner)->message.bits ())));
		qc::sound (G->other, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
	}
	if (!QI (self->vr_itemId))
	{
		return;
	}
	if (!QI (qc::VR_ItemUtil_EntHasItem (G->other, self->vr_itemId)))
	{
		if (E (self->owner)->vr_itemId == qk::IID_KEY1)
		{
			if (E (G->world)->worldtype == 2.0f)
			{
				qc::centerprint (G->other, qstr::you_need_the_silver_keycard);
				qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
				return;
			}
			if (E (G->world)->worldtype == 1.0f)
			{
				qc::centerprint (G->other, qstr::you_need_the_silver_runekey);
				qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
				return;
			}
			if (!((E (G->world)->worldtype == 0.0f) || (E (G->world)->worldtype == 3.0f)))
			{
				return;
			}
			qc::centerprint (G->other, qstr::you_need_the_silver_key);
			qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
			return;
		}
		if (E (G->world)->worldtype == 2.0f)
		{
			qc::centerprint (G->other, qstr::you_need_the_gold_keycard);
			qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
			return;
		}
		if (E (G->world)->worldtype == 1.0f)
		{
			qc::centerprint (G->other, qstr::you_need_the_gold_runekey);
			qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
			return;
		}
		if ((E (G->world)->worldtype == 0.0f) || (E (G->world)->worldtype == 3.0f))
		{
			qc::centerprint (G->other, qstr::you_need_the_gold_key);
			qc::sound (G->self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
		}
		return;
	}
	if (qc::MGH_Active () != 0.0f)
	{
		qc::MGH_horde_key_spend (self->vr_itemId == qk::IID_KEY1 ? qk::IT_KEY1 : qk::IT_KEY2);
	}
	else
	{
		qc::VR_ItemUtil_EntDelItem (G->other, self->vr_itemId);
	}
	self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	if (self->enemy)
	{
		// get paired door
		self->enemy.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	}
	G->activator = G->other;
	qc::door_use ();
}

// doors.qc:320
Ent spawn_field (Ent self, glm::vec3 fmins, glm::vec3 fmaxs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_field);
	int trigger = bi::spawn ().ofs ();
	Ent (trigger).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	// Always the master door...
	Ent (trigger).set (&qfields::owner, self);
	if (self->cnt != 0.0f)
	{
		Ent (trigger).set (&qfields::touch, game::Fn (fnum::door_temp_trigger_touch));
	}
	else
	{
		Ent (trigger).set (&qfields::touch, game::Fn (fnum::door_trigger_touch));
	}
	bi::setsize (Ent (trigger), fmins - glm::vec3 (60.0f, 60.0f, 8.0f), fmaxs + glm::vec3 (60.0f, 60.0f, 8.0f));
	return Ent (trigger);
}

// doors.qc:347
float EntitiesTouching (Ent e1, Ent e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::EntitiesTouching);
	if (E (e1)->mins.x > E (e2)->maxs.x)
	{
		return 0.0f;
	}
	if (E (e1)->mins.y > E (e2)->maxs.y)
	{
		return 0.0f;
	}
	if (E (e1)->mins.z > E (e2)->maxs.z)
	{
		return 0.0f;
	}
	if (E (e1)->maxs.x < E (e2)->mins.x)
	{
		return 0.0f;
	}
	if (E (e1)->maxs.y < E (e2)->mins.y)
	{
		return 0.0f;
	}
	if (E (e1)->maxs.z < E (e2)->mins.z)
	{
		return 0.0f;
	}
	return 1.0f;
}

// doors.qc:373
void LinkDoors ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LinkDoors);
	int t7;
	int t0;
	if (E (G->self)->enemy)
	{
		// already linked by another door
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::DOOR_DONT_LINK) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->self);
		game::self ().set (&qfields::owner, G->self);
		// don't want to link this door
		return;
	}
	glm::vec3 cmins = E (G->self)->mins;
	glm::vec3 cmaxs = E (G->self)->maxs;
	int starte = G->self.ofs ();
	int t = G->self.ofs ();
	// master door
	while (frame.turn ())
	{
		game::self ().set (&qfields::owner, Ent (starte));
		if (E (G->self)->health != 0.0f)
		{
			QSETF (starte, fld::health, 184611, E (G->self)->health);
		}
		if (E (G->self)->cnt != 0.0f)
		{
			QSETF (starte, fld::cnt, 184617, E (G->self)->cnt);
		}
		if (E (G->self)->lefty != 0.0f)
		{
			QSETF (starte, fld::lefty, 184623, E (G->self)->lefty);
		}
		if (QI (QCPP_SNE (E (G->self)->targetname, I (616))))
		{
			t7 = QCPP_ADDRESS (starte, fld::targetname, 184629);
			QCPP_STOREP (t7, E (G->self)->targetname);
		}
		if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
		{
			t7 = QCPP_ADDRESS (starte, fld::message, 184635);
			QCPP_STOREP (t7, E (G->self)->message);
		}
		t = bi::find (Ent (t), fld::classname, E (G->self)->classname).ofs ();
		if (!t)
		{
			// make the chain a loop
			game::self ().set (&qfields::enemy, Ent (starte));
			G->self = E (G->self)->owner;
			if (E (G->self)->health != 0.0f)
			{
				return;
			}
			// if(self.targetname != "" && /* HONEY ./ !self.cnt)
			if (QCPP_SNE (E (G->self)->targetname, qstr::empty) && !E (G->self)->cnt)
			{
				return;
			}
			if (E (G->self)->vr_itemId != 0.0f)
			{
				return;
			}
			t0 = E (G->self)->owner.ofs ();
			Ent (t0).set (&qfields::trigger_field, qc::spawn_field (game::self (), cmins, cmaxs));
			return;
		}
		t0 = QI (qc::EntitiesTouching (G->self, Ent (t)) != 0.0f);
		if (!t0)
			continue;
		if (E (t)->enemy)
		{
			bi::objerror (qstr::cross_connected_doors);
		}
		game::self ().set (&qfields::enemy, Ent (t));
		G->self = Ent (t);
		if (E (t)->mins.x < cmins.x)
		{
			cmins.x = E (t)->mins.x;
		}
		if (E (t)->mins.y < cmins.y)
		{
			cmins.y = E (t)->mins.y;
		}
		if (E (t)->mins.z < cmins.z)
		{
			cmins.z = E (t)->mins.z;
		}
		if (E (t)->maxs.x > cmaxs.x)
		{
			cmaxs.x = E (t)->maxs.x;
		}
		if (E (t)->maxs.y > cmaxs.y)
		{
			cmaxs.y = E (t)->maxs.y;
		}
		if (!(E (t)->maxs.z > cmaxs.z))
			continue;
		cmaxs.z = E (t)->maxs.z;
	}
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
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	float mgExplicitMove = qc::MG_ExplicitMoveDir (self);
	if (E (G->world)->worldtype == 0.0f || E (G->world)->worldtype == 3.0f)
	{
		bi::precache_sound (qstr::doors_medtry_wav);
		bi::precache_sound (qstr::doors_meduse_wav);
		self.set (&qfields::noise3, qstr::doors_medtry_wav);
		self.set (&qfields::noise4, qstr::doors_meduse_wav);
	}
	else if (E (G->world)->worldtype == 1.0f)
	{
		bi::precache_sound (qstr::doors_runetry_wav);
		bi::precache_sound (qstr::doors_runeuse_wav);
		self.set (&qfields::noise3, qstr::doors_runetry_wav);
		self.set (&qfields::noise4, qstr::doors_runeuse_wav);
	}
	else if (E (G->world)->worldtype == 2.0f)
	{
		bi::precache_sound (qstr::doors_basetry_wav);
		bi::precache_sound (qstr::doors_baseuse_wav);
		self.set (&qfields::noise3, qstr::doors_basetry_wav);
		self.set (&qfields::noise4, qstr::doors_baseuse_wav);
	}
	else
	{
		bi::dprint (qstr::no_worldtype_set_nl);
	}
	switch (qcpp_case (self->sounds))
	{
		case 0:
			bi::precache_sound (qstr::misc_null_wav);
			bi::precache_sound (qstr::misc_null_wav);
			self.set (&qfields::noise1, qstr::misc_null_wav);
			self.set (&qfields::noise2, qstr::misc_null_wav);
			break;
		case 1:
			bi::precache_sound (qstr::doors_drclos4_wav);
			bi::precache_sound (qstr::doors_doormv1_wav);
			self.set (&qfields::noise1, qstr::doors_drclos4_wav);
			self.set (&qfields::noise2, qstr::doors_doormv1_wav);
			break;
		case 2:
			bi::precache_sound (qstr::doors_hydro1_wav);
			bi::precache_sound (qstr::doors_hydro2_wav);
			self.set (&qfields::noise2, qstr::doors_hydro1_wav);
			self.set (&qfields::noise1, qstr::doors_hydro2_wav);
			break;
		case 3:
			bi::precache_sound (qstr::doors_stndr1_wav);
			bi::precache_sound (qstr::doors_stndr2_wav);
			self.set (&qfields::noise2, qstr::doors_stndr1_wav);
			self.set (&qfields::noise1, qstr::doors_stndr2_wav);
			break;
		case 4:
			bi::precache_sound (qstr::doors_ddoor1_wav);
			bi::precache_sound (qstr::doors_ddoor2_wav);
			self.set (&qfields::noise1, qstr::doors_ddoor2_wav);
			self.set (&qfields::noise2, qstr::doors_ddoor1_wav);
			break;
	}
	if (qvnot (self->movedir))
	{
		qc::SetMovedir (self);
	}
	self.set (&qfields::max_health, self->health);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	self.set (&qfields::classname, qstr::door);
	self.set (&qfields::blocked, game::Fn (fnum::door_blocked));
	self.set (&qfields::use, game::Fn (fnum::door_use));
	if ((float)((int)self->spawnflags & (int)qk::DOOR_SILVER_KEY) != 0.0f)
	{
		self.set (&qfields::vr_itemId, qk::IID_KEY1);
	}
	if ((float)((int)self->spawnflags & (int)qk::DOOR_GOLD_KEY) != 0.0f)
	{
		self.set (&qfields::vr_itemId, qk::IID_KEY2);
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 8.0f);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	if (qc::VR_GameUtil_EnableHoneyExtensions () && !self->lefty)
	{
		self.set (&qfields::lefty, 1.0f);
	}
	self.set (&qfields::pos1, self->origin);
	glm::vec3 v0 = self->movedir;
	if (v0.x < 0.0f)
	{
		v0.x = 0.0f - v0.x;
	}
	if (v0.y < 0.0f)
	{
		v0.y = 0.0f - v0.y;
	}
	if (mgExplicitMove != 0.0f)
	{
		self.set (&qfields::pos2, self->pos1 + self->movedir);
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// HONEY
	}
	else if (qvnot (self->pos2))
	{
		glm::vec3 v1 = self->pos1;
		glm::vec3 v2 = self->movedir;
		v1 = v1 + (v2 * (qbi::fabs (qdot (v0, self->size)) - self->lip));
		self.set (&qfields::pos2, v1);
	}
	else
	{
		self.set (&qfields::pos2, self->pos1 + self->pos2);
	}
	if ((float)((int)self->spawnflags & (int)qk::DOOR_START_OPEN) != 0.0f)
	{
		bi::setorigin (self, self->pos2);
		self.set (&qfields::pos2, self->pos1);
		self.set (&qfields::pos1, self->origin);
	}
	self.set (&qfields::state, qk::STATE_BOTTOM);
	if (self->health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::th_die, game::Fn (fnum::door_killed));
	}
	if (self->vr_itemId != 0.0f)
	{
		self.set (&qfields::wait, -1.0f);
	}
	self.set (&qfields::touch, game::Fn (fnum::door_touch));
	self.set (&qfields::think, game::Fn (fnum::LinkDoors));
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
}

// doors.qc:671
void fd_secret_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_use);
	const Ent self = game::self ();
	self.set (&qfields::health, 10000.0f);
	if (qvne (self->origin, self->oldorigin))
	{
		return;
	}
	// no more message
	self.set (&qfields::message, G->string_null);
	// fire all targets / killtargets
	qc::SUB_UseTargets ();
	if (!QI ((float)((int)self->spawnflags & (int)qk::SECRET_NO_SHOOT)))
	{
		self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
	}
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// 1 or -1
	float t0 = 1.0f - (float)((int)self->spawnflags & (int)qk::SECRET_1ST_LEFT);
	bi::makevectors (self->mangle);
	if (!QI (self->t_width))
	{
		if ((float)((int)self->spawnflags & (int)qk::SECRET_1ST_DOWN) != 0.0f)
		{
			self.set (&qfields::t_width, qbi::fabs (qdot (G->v_up, self->size)));
		}
		else
		{
			self.set (&qfields::t_width, qbi::fabs (qdot (G->v_right, self->size)));
		}
	}
	if (!QI (self->t_length))
	{
		self.set (&qfields::t_length, qbi::fabs (qdot (G->v_forward, self->size)));
	}
	// HONEY
	if (!QI ((float)((int)((float)((int)self->dest1.x | (int)self->dest1.y)) | (int)self->dest1.z)))
	{
		if ((float)((int)self->spawnflags & (int)qk::SECRET_1ST_DOWN) != 0.0f)
		{
			self.set (&qfields::dest1, self->origin - (G->v_up * self->t_width));
		}
		else
		{
			self.set (&qfields::dest1, self->origin + (G->v_right * (self->t_width * t0)));
			// HONEY
		}
	}
	if (!QI ((float)((int)((float)((int)self->dest2.x | (int)self->dest2.y)) | (int)self->dest2.z)))
	{
		self.set (&qfields::dest2, self->dest1 + (G->v_forward * self->t_length));
	}
	qc::SUB_CalcMove (self, self->dest1, self->speed, game::Fn (fnum::fd_secret_move1));
	qc::sound (G->self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
}

// doors.qc:728
void fd_secret_use_pain (Ent, float)
{
	const FnFrame frame (fnum::fd_secret_use_pain);
	qc::fd_secret_use ();
}

// doors.qc:734
void fd_secret_move1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move1);
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::fd_secret_move2));
	qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
}

// doors.qc:742
void fd_secret_move2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move2);
	F (OFS_PARM2) = self->noise2.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = qk::CHAN_VOICE;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (185076, 5, game::entry<qc::sound>);
	qc::SUB_CalcMove (self, self->dest2, self->speed, game::Fn (fnum::fd_secret_move3));
}

// doors.qc:749
void fd_secret_move3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move3);
	qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
	if (!QI ((float)((int)self->spawnflags & (int)qk::SECRET_OPEN_ONCE)))
	{
		self.set (&qfields::nextthink, self->ltime + self->wait);
		self.set (&qfields::think, game::Fn (fnum::fd_secret_move4));
	}
}

// doors.qc:760
void fd_secret_move4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move4);
	F (OFS_PARM2) = self->noise2.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = qk::CHAN_VOICE;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (185104, 5, game::entry<qc::sound>);
	qc::SUB_CalcMove (self, self->dest1, self->speed, game::Fn (fnum::fd_secret_move5));
}

// doors.qc:767
void fd_secret_move5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move5);
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::fd_secret_move6));
	qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
}

// doors.qc:774
void fd_secret_move6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_move6);
	F (OFS_PARM2) = self->noise2.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = qk::CHAN_VOICE;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (185128, 5, game::entry<qc::sound>);
	qc::SUB_CalcMove (self, self->oldorigin, self->speed, game::Fn (fnum::fd_secret_done));
}

// doors.qc:780
void fd_secret_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fd_secret_done);
	if (QCPP_SNOT (self->targetname) || (float)((int)self->spawnflags & (int)qk::SECRET_YES_SHOOT))
	{
		self.set (&qfields::health, 10000.0f);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::th_pain, game::Fn (fnum::fd_secret_use_pain));
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
}

// doors.qc:791
void secret_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::secret_blocked);
	if (G->time < E (G->self)->attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
}

// doors.qc:806
void secret_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::secret_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (self->attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::attack_finished, G->time + 2.0f);
	if (QI (QCPP_SNE (self->message, I (616))))
	{
		qc::centerprint (G->other, self->message);
		qc::sound (G->other, qk::CHAN_BODY, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
	}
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
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 3.0f);
	}
	if (self->sounds == 1.0f)
	{
		bi::precache_sound (qstr::doors_latch2_wav);
		bi::precache_sound (qstr::doors_winch2_wav);
		bi::precache_sound (qstr::doors_drclos4_wav);
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	if (self->sounds == 2.0f)
	{
		bi::precache_sound (qstr::doors_airdoor1_wav);
		bi::precache_sound (qstr::doors_airdoor2_wav);
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	if (self->sounds == 3.0f)
	{
		bi::precache_sound (qstr::doors_basesec1_wav);
		bi::precache_sound (qstr::doors_basesec2_wav);
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::classname, qstr::door);
	bi::setmodel (self, self->model);
	bi::setorigin (self, self->origin);
	if ((float)((int)((float)((int)self->dest2.x | (int)self->dest2.y)) | (int)self->dest2.z) != 0.0f)
	{
		self.set (&qfields::dest2, (self->origin + self->dest2) + self->dest1);
	}
	if ((float)((int)((float)((int)self->dest1.x | (int)self->dest1.y)) | (int)self->dest1.z) != 0.0f)
	{
		self.set (&qfields::dest1, self->origin + self->dest1);
	}
	self.set (&qfields::touch, game::Fn (fnum::secret_touch));
	self.set (&qfields::blocked, game::Fn (fnum::secret_blocked));
	// HONEY
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 50.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::fd_secret_use));
	if (QCPP_SNOT (self->targetname) || (float)((int)self->spawnflags & (int)qk::SECRET_YES_SHOOT))
	{
		self.set (&qfields::health, 10000.0f);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::th_pain, game::Fn (fnum::fd_secret_use_pain));
		self.set (&qfields::th_die, game::Fn (fnum::fd_secret_use));
	}
	self.set (&qfields::oldorigin, self->origin);
	if (!QI (self->wait))
	{
		// 5 seconds before closing
		self.set (&qfields::wait, 5.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
