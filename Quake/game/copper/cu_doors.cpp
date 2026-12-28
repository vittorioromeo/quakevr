// cu_doors.cpp -- the game code of QuakeC's copper/cu_doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_doors.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int cu_target2 = 4275;
constexpr int nextthink = 46;
constexpr int cu_target4 = 4277;
constexpr int health = 48;
constexpr int cu_target3 = 4276;
constexpr int target = 90;
constexpr int message = 99;
constexpr int cu_attack_finished = 4290;
constexpr int cu_customflags = 4335;
constexpr int targetname = 91;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int classname = 28;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int speed2 = 1983;
constexpr int cu_t_width = 4331;
constexpr int cu_t_length = 4330;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_door_blocked = 22344;
constexpr int cu_door_hit_top = 22345;
constexpr int cu_door_hit_bottom = 22346;
constexpr int cu_door_go_down = 22347;
constexpr int cu_door_go_up = 22348;
constexpr int cu_door_fire = 22349;
constexpr int cu_door_use = 22350;
constexpr int cu_door_trigger_touch = 22351;
constexpr int cu_door_killed = 22352;
constexpr int cu_door_force = 22353;
constexpr int cu_door_touch = 22354;
constexpr int cu_door_lock = 22355;
constexpr int cu_door_lock_do = 22356;
constexpr int cu_door_unlock_do = 22357;
constexpr int cu_door_getslocked = 22358;
constexpr int cu_door_spawn_field = 22359;
constexpr int cu_door_finalize = 22360;
constexpr int cu_door_can_link = 22361;
constexpr int cu_door_link = 22362;
constexpr int cu_door_key_init = 22364;
constexpr int cu_door_set_sound = 22365;
constexpr int cu_door_sounds_init = 22366;
constexpr int cu_func_door = 22367;
constexpr int cu_func_door_spawn = 22368;
constexpr int cu_secretdoor_use = 22369;
constexpr int cu_secret_door_force = 22370;
constexpr int cu_secretdoor_pain = 22371;
constexpr int cu_secret_shadowmonitor_go = 22372;
constexpr int cu_secretdoor_move0 = 22373;
constexpr int cu_secretdoor_move1 = 22374;
constexpr int cu_secretdoor_move2 = 22375;
constexpr int cu_secretdoor_move3 = 22376;
constexpr int cu_secretdoor_move4 = 22377;
constexpr int cu_secretdoor_move5 = 22378;
constexpr int cu_secretdoor_move6 = 22379;
constexpr int cu_secretdoor_done = 22380;
constexpr int cu_secret_blocked = 22381;
constexpr int cu_secret_touch = 22382;
constexpr int cu_secret_door_moves = 22383;
constexpr int cu_secret_door_find = 22384;
constexpr int cu_func_door_secret = 22385;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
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
constexpr game::StrImm doors_locked4_wav {75933}; // "doors/locked4.wav"
constexpr game::StrImm doors_locked5_wav {75932}; // "doors/locked5.wav"
constexpr game::StrImm doors_medtry_wav {55514}; // "doors/medtry.wav"
constexpr game::StrImm doors_meduse_wav {55515}; // "doors/meduse.wav"
constexpr game::StrImm doors_runetry_wav {55512}; // "doors/runetry.wav"
constexpr game::StrImm doors_runeuse_wav {55513}; // "doors/runeuse.wav"
constexpr game::StrImm doors_stndr1_wav {56704}; // "doors/stndr1.wav"
constexpr game::StrImm doors_stndr2_wav {56705}; // "doors/stndr2.wav"
constexpr game::StrImm doors_winch2_wav {56709}; // "doors/winch2.wav"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm target_lock {75925}; // "target_lock"
constexpr game::StrImm udob4 {75924}; // "udob4"
constexpr game::StrImm you_need_the_gold_key {75931}; // "You need the Gold Key"
constexpr game::StrImm you_need_the_gold_keycard {75929}; // "You need the Gold Keycard"
constexpr game::StrImm you_need_the_gold_runekey {75930}; // "You need the Gold Runekey"
constexpr game::StrImm you_need_the_silver_key {75928}; // "You need the Silver Key"
constexpr game::StrImm you_need_the_silver_keycard {75926}; // "You need the Silver Keycard"
constexpr game::StrImm you_need_the_silver_runekey {75927}; // "You need the Silver Runekey"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_doors.qc:36
void cu_door_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_blocked);
	// QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked (G->other);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::cu_DMGTYPE_CRUSH);
	if (E (G->self)->wait >= 0.0f && !(float)((int)E (G->self)->spawnflags & (int)qk::cu_DOOR_CRUSHER))
	{
		if (E (G->self)->state == qk::STATE_DOWN)
		{
			qc::cu_door_go_up ();
			return;
		}
		qc::cu_door_go_down ();
	}
}

// copper/cu_doors.qc:53
void cu_door_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_hit_top);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
	if ((float)((int)self->spawnflags & (int)qk::DOOR_TOGGLE) != 0.0f)
	{
		// don't come down automatically
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::cu_door_go_down));
	self.set (&qfields::nextthink, self->ltime + self->wait);
}

// copper/cu_doors.qc:65
void cu_door_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_hit_bottom);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::frame, self->skin);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
}

// copper/cu_doors.qc:74
void cu_door_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_go_down);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::health, self->max_health);
	}
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::cu_SUB_CalcMoveLight (self, self->pos2, self->pos1, self->speed2, game::Fn (fnum::cu_door_hit_bottom), 1.0f);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
}

// copper/cu_doors.qc:90
void cu_door_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_go_up);
	const Ent self = game::self ();
	if (self->state == qk::STATE_UP)
	{
		// already going up
		return;
	}
	if (self->state == qk::STATE_TOP)
	{
		if ((float)((int)self->spawnflags & (int)qk::DOOR_TOGGLE) != 0.0f)
		{
			// don't come down automatically
			return;
		}
		self.set (&qfields::nextthink, self->ltime + self->wait);
		return;
	}
	qc::sound (G->self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::cu_SUB_CalcMoveLight (self, self->pos1, self->pos2, self->speed, game::Fn (fnum::cu_door_hit_top), 0.0f);
	self.set (&qfields::frame, !self->skin);
	if (!QI (qc::cu_SUB_UseTargetsAlt (fld::target)))
	{
		// door messages are for when they *don't* open
		qc::cu_SUB_UseTargetsSilent ();
	}
}

// copper/cu_doors.qc:121
void cu_door_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_fire);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t2;
	int cu_oself = I (77380); // (read before written on a path: the VM's slot)
	int cu_starte, t0;
	if (E (G->self)->owner != G->self)
	{
		bi::objerror (qstr::door_fire_self_owner_self);
	}
	if (E (G->self)->items != 0.0f)
	{
		// was chan_voice, door move sound was cutting it off
		qc::sound (G->self, qk::CHAN_BODY, game::Str (QI (E (G->self)->noise4.bits ())), 1.0f, qk::ATTN_NORM);
	}
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::DOOR_TOGGLE)))
	{
		// no more message
		game::self ().set (&qfields::message, G->cu_string_null);
	}
	else
	{
		cu_oself = G->self.ofs ();
		t0 = QI (E (G->self)->state == qk::STATE_TOP);
		if (!t0)
		{
			t1 = E (G->self)->state == qk::STATE_UP;
		}
		if (QF (t0) || t1)
		{
			cu_starte = G->self.ofs ();
			do
			{
				frame.loop ();
				qc::cu_door_go_down ();
				G->self = E (G->self)->enemy;
			} while ((G->self.ofs () != cu_starte) && (G->self != G->world));
			G->self = Ent (cu_oself);
			return;
		}
	}
	cu_starte = G->self.ofs ();
	t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)qk::DOOR_TOGGLE));
	if (!t0)
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::DOOR_TOGGLE);
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = E (G->self)->state == qk::STATE_BOTTOM ||
			     ((E (G->self)->state == qk::STATE_DOWN) && QCPP_SNE (G->mapname, qstr::udob4));
		}
		t1 = t1 && t2;
	}
	if (QF (t0) || t1)
	{
		do
		{
			frame.loop ();
			qc::cu_door_go_up ();
			G->self = E (G->self)->enemy;
		} while ((G->self.ofs () != cu_starte) && (G->self != G->world));
	}
	G->self = Ent (cu_oself);
}

// copper/cu_doors.qc:165
void cu_door_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_use);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::DOOR_TOGGLE)))
	{
		// door message are for touch only
		self.set (&qfields::message, G->cu_string_null);
		self->owner.set (&qfields::message, G->cu_string_null);
		self->enemy.set (&qfields::message, G->cu_string_null);
	}
	// wil be reset upon return
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_door_fire), self->owner);
}

// copper/cu_doors.qc:179
void cu_door_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_trigger_touch);
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
	{
		return;
	}
	if (G->time < E (G->self)->cu_attack_finished)
	{
		return;
	}
	if (((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) && (E (G->other)->enemy == G->world)) &&
	    E (G->other)->goalentity == G->world)
	{
		return;
	}
	game::self ().set (&qfields::cu_attack_finished, G->time + 1.0f);
	G->cu_activator = G->other;
	G->self = E (G->self)->owner;
	qc::cu_door_use ();
}

// copper/cu_doors.qc:194
void cu_door_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_killed);
	const SelfScope selfScope (E (G->self)->owner);
	game::self ().set (&qfields::health, E (G->self)->max_health);
	qc::cu_door_use ();
}

// copper/cu_doors.qc:205
void cu_door_force (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_force);
	int cu_od;
	cu_od = E (cu_d)->owner.ofs ();
	do
	{
		frame.loop ();
		Ent (cu_od).set (&qfields::items, 0.0f);
		cu_od = E (cu_od)->enemy.ofs ();
	} while (cu_od != cu_d.ofs ());
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_door_fire), E (cu_d)->owner);
}

// copper/cu_doors.qc:224
void cu_door_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_touch);
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	G->self = E (G->self)->owner;
	if (E (G->self)->cu_attack_finished > G->time)
	{
		return;
	}
	QSETF (G->self, fld::cu_attack_finished, 800232, G->time + 1.0f);
	if (QCPP_SNE (E (G->self)->message, G->cu_string_null) && (E (G->self)->state == qk::STATE_BOTTOM) && !E (G->self)->items)
	{
		qc::centerprint (G->other, game::Str (QI (E (G->self)->message.bits ())));
		qc::sound (G->other, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
	}
	if (!QI (E (G->self)->items))
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->items & (int)E (G->other)->items);
	if ((t0 != E (G->self)->items) || (float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LOCKED))
	{
		qc::centerprint (G->other, game::Str (QI (E (E (G->self)->owner)->message.bits ())));
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	if ((float)((int)E (G->self)->items & (int)qk::IT_KEY1) != 0.0f)
	{
		qc::cu_key_take_silver (G->other);
	}
	else if ((float)((int)E (G->self)->items & (int)qk::IT_KEY2) != 0.0f)
	{
		qc::cu_key_take_gold (G->other);
	}
	else
	{
		G->other.set (&qfields::items, E (G->other)->items - E (G->self)->items);
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	int cu_t = E (G->self)->enemy.ofs ();
	// get paired doors
	while (frame.turn () && (cu_t != G->self.ofs ()))
	{
		Ent (cu_t).set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
		cu_t = E (cu_t)->enemy.ofs ();
	}
	G->cu_activator = G->other;
	qc::cu_door_use ();
}

// copper/cu_doors.qc:278
void cu_door_lock (float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_lock);
	const Ent self = game::self ();
	int cu_c;
	if (cu_unlock != 0.0f)
	{
		qc::cu_door_unlock_do (G->self);
	}
	else
	{
		qc::cu_door_lock_do (G->self);
	}
	cu_c = self->enemy.ofs ();
	// outer loop will find this one
	do
	{
		frame.loop ();
		if (QI (QCPP_SNE (E (cu_c)->targetname, self->targetname)))
		{
			if (cu_unlock != 0.0f)
			{
				qc::cu_door_unlock_do (Ent (cu_c));
			}
			else
			{
				qc::cu_door_lock_do (Ent (cu_c));
			}
		}
		cu_c = E (cu_c)->enemy.ofs ();
	} while (cu_c != G->self.ofs ());
}

// copper/cu_doors.qc:295
void cu_door_lock_do (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_lock_do);
	float t0, t2;
	int cu_e, t1;
	if ((float)((int)E (cu_d)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	t1 = QCPP_ADDRESS (cu_d, fld::cu_customflags, 800339);
	QCPP_STOREP (t1, QI ((float)((int)E (cu_d)->cu_customflags | (int)qk::cu_CFL_LOCKED)));
	t0 = E (cu_d)->state != qk::STATE_BOTTOM;
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (cu_d)->spawnflags & (int)qk::DOOR_TOGGLE));
		t2 = QF (t1) != 0.0f;
		if (!QI (t2))
		{
			t2 = E (cu_d)->wait == -1.0f;
		}
		t1 = QI (!(QF (t1) || t2));
	}
	if (t0 && QF (t1))
	{
		cu_e = cu_d.ofs ();
		do
		{
			frame.loop ();
			qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_door_go_down), Ent (cu_e));
			cu_e = E (cu_e)->enemy.ofs ();
		} while ((cu_e != cu_d.ofs ()) && (cu_e != G->world.ofs ()));
	}
	if (E (cu_d)->max_health != 0.0f)
	{
		cu_d.set (&qfields::takedamage, qk::DAMAGE_NO);
		return;
	}
	// else./ if (cu_d.owner.cu_trigger_field)
	if (E (E (cu_d)->owner)->cu_trigger_field)
	{
		Ent (E (E (cu_d)->owner)->cu_trigger_field).set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	}
}

// copper/cu_doors.qc:327
void cu_door_unlock_do (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_unlock_do);
	if (!QI ((float)((int)E (cu_d)->cu_customflags & (int)qk::cu_CFL_LOCKED)))
	{
		return;
	}
	cu_d.set (&qfields::cu_customflags, qc::cu_not (E (cu_d)->cu_customflags, qk::cu_CFL_LOCKED));
	if (E (cu_d)->max_health != 0.0f)
	{
		cu_d.set (&qfields::takedamage, qk::DAMAGE_YES);
		cu_d.set (&qfields::health, E (cu_d)->max_health);
		return;
	}
	// else./ if (cu_d.owner.cu_trigger_field)
	if (E (E (cu_d)->owner)->cu_trigger_field)
	{
		Ent (E (E (cu_d)->owner)->cu_trigger_field).set (&qfields::touch, game::Fn (fnum::cu_door_trigger_touch));
	}
}

// copper/cu_doors.qc:350
float cu_door_getslocked (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_getslocked);
	if (QCPP_SEQ (E (cu_d)->targetname, G->cu_string_null))
	{
		return 0.0f;
	}
	float cu_found = 0.0f;
	int cu_t = bi::find (G->world, fld::target, E (cu_d)->targetname).ofs ();
	while (frame.turn () && cu_t)
	{
		cu_found = 1.0f;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		cu_t = bi::find (Ent (cu_t), fld::target, E (cu_d)->targetname).ofs ();
	}
	cu_t = bi::find (G->world, fld::cu_target2, E (cu_d)->targetname).ofs ();
	while (frame.turn () && cu_t)
	{
		cu_found = 1.0f;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		cu_t = bi::find (Ent (cu_t), fld::cu_target2, E (cu_d)->targetname).ofs ();
	}
	cu_t = bi::find (G->world, fld::cu_target3, E (cu_d)->targetname).ofs ();
	while (frame.turn () && cu_t)
	{
		cu_found = 1.0f;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		cu_t = bi::find (Ent (cu_t), fld::cu_target3, E (cu_d)->targetname).ofs ();
	}
	cu_t = bi::find (G->world, fld::cu_target4, E (cu_d)->targetname).ofs ();
	while (frame.turn () && cu_t)
	{
		cu_found = 1.0f;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		cu_t = bi::find (Ent (cu_t), fld::cu_target4, E (cu_d)->targetname).ofs ();
	}
	// no targeters has to be FALSE
	return cu_found;
}

// copper/cu_doors.qc:392
Ent cu_door_spawn_field (Ent self, glm::vec3 cu_fmins, glm::vec3 cu_fmaxs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_spawn_field);
	int cu_trigger = bi::spawn ().ofs ();
	Ent (cu_trigger).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (cu_trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (cu_trigger).set (&qfields::owner, self);
	Ent (cu_trigger).set (&qfields::touch, game::Fn (fnum::cu_door_trigger_touch));
	glm::vec3 cu_t1 = cu_fmins;
	glm::vec3 cu_t2 = cu_fmaxs;
	bi::setsize (Ent (cu_trigger), cu_t1 - glm::vec3 (60.0f, 60.0f, 8.0f), cu_t2 + glm::vec3 (60.0f, 60.0f, 8.0f));
	return Ent (cu_trigger);
}

// copper/cu_doors.qc:409
void cu_door_finalize (glm::vec3 cu_cmins, glm::vec3 cu_cmaxs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_finalize);
	const Ent self = game::self ();
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_t;
	cu_t = G->self.ofs ();
	do
	{
		frame.loop ();
		if ((float)((int)E (cu_t)->spawnflags & (int)qk::DOOR_START_OPEN) != 0.0f)
		{
			bi::setorigin (Ent (cu_t), E (cu_t)->pos2);
			Ent (cu_t).set (&qfields::pos2, E (cu_t)->pos1);
			Ent (cu_t).set (&qfields::pos1, E (cu_t)->origin);
		}
		cu_t = E (cu_t)->enemy.ofs ();
	} while (cu_t != G->self.ofs ());
	if (self->items != 0.0f)
	{
		qc::cu_door_key_init (self);
		return;
	}
	if (self->style < 0.0f)
	{
		self.set (&qfields::style, self->style * -1.0f);
		t1 = QCPP_ADDRESS (G->self, fld::cu_customflags, 800527);
		QCPP_STOREP (t1, QI ((float)((int)self->cu_customflags | (int)qk::cu_CFL_INVLIGHT)));
	}
	if ((float)((int)self->spawnflags & (int)qk::DOOR_START_OPEN) != 0.0f)
	{
		if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_INVLIGHT) != 0.0f)
		{
			t1 = QCPP_ADDRESS (G->self, fld::cu_customflags, 800539);
			QCPP_STOREP (t1, QI (self->cu_customflags - qk::cu_CFL_INVLIGHT));
		}
		else
		{
			t1 = QCPP_ADDRESS (G->self, fld::cu_customflags, 800544);
			QCPP_STOREP (t1, QI ((float)((int)self->cu_customflags | (int)qk::cu_CFL_INVLIGHT)));
		}
	}
	qc::cu_bmodel_lightstyle (G->self, 1.0f);
	if (self->health != 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
	{
		t0 = !qc::cu_door_getslocked (G->self);
		if (!QI (t0))
		{
			t1 = QI ((float)((int)self->spawnflags & (int)qk::DOOR_TOGGLE));
		}
		if (t0 || QF (t1))
		{
			return;
		}
	}
	self.set (&qfields::cu_trigger_field, qc::cu_door_spawn_field (self, cu_cmins, cu_cmaxs));
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		qc::cu_door_lock (0.0f);
	}
}

// copper/cu_doors.qc:459
float cu_door_can_link (Ent cu_door, Ent cu_master)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_can_link);
	// first door
	if (cu_door == cu_master)
	{
		return 1.0f;
	}
	// already linked
	if (E (cu_door)->enemy)
	{
		return 0.0f;
	}
	// will finalize itself later
	if ((float)((int)E (cu_door)->spawnflags & (int)qk::DOOR_DONT_LINK) != 0.0f)
	{
		return 0.0f;
	}
	if (QCPP_SNE (E (cu_door)->targetname, G->cu_string_null) && QCPP_SNE (E (cu_master)->targetname, G->cu_string_null) &&
	    QCPP_SNE (E (cu_master)->targetname, E (cu_door)->targetname))
	{
		// part of different systems, might only touch coincidentally
		return 0.0f;
	}
	if (E (cu_door)->items && E (cu_master)->items && !(float)((int)E (cu_master)->items & (int)E (cu_door)->items))
	{
		// different items requirements
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_doors.qc:479
void cu_door_link ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_link);
	int t7 = I (87872); // (read before written on a path: the VM's slot)
	int cu_t, cu_masterdoor, t0;
	glm::vec3 cu_cmins, cu_cmaxs;
	if (E (G->self)->enemy)
	{
		// already linked by another door
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::DOOR_DONT_LINK) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->self);
		game::self ().set (&qfields::owner, G->self);
		qc::cu_door_finalize (E (G->self)->mins, E (G->self)->maxs);
		// don't want to link this door
		return;
	}
	cu_cmins = E (G->self)->mins;
	cu_cmaxs = E (G->self)->maxs;
	cu_masterdoor = G->self.ofs ();
	cu_t = G->self.ofs ();
	do
	{
		frame.loop ();
		game::self ().set (&qfields::owner, Ent (cu_masterdoor));
		t0 = QI (G->self.ofs () != cu_masterdoor);
		if (t0)
		{
			t0 = QI (QCPP_SNE (E (G->self)->targetname, G->cu_string_null));
			if (t0)
			{
				t7 = QI (QCPP_SEQ (E (cu_masterdoor)->targetname, G->cu_string_null));
			}
			t0 = QI (QF (t0) && QF (t7));
			if (!t0)
			{
				t7 = QI (QCPP_SEQ (E (G->self)->targetname, E (cu_masterdoor)->targetname));
			}
			if (QF (t0) || QF (t7))
			{
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::targetname, 800650);
				QCPP_STOREP (t7, E (G->self)->targetname);
				game::self ().set (&qfields::targetname, G->cu_string_null);
			}
			// keylocked
			if (E (G->self)->items != 0.0f)
			{
				t0 = QI ((float)((int)E (cu_masterdoor)->items | (int)E (G->self)->items));
				Ent (cu_masterdoor).set (&qfields::items, QF (t0));
				Ent (cu_masterdoor).set (&qfields::noise3, E (G->self)->noise3);
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::noise4, 800666);
				QCPP_STOREP (t7, E (G->self)->noise4);
			}
			t0 = QI (E (G->self)->health != 0.0f);
			if (t0)
			{
				t7 = QI (E (cu_masterdoor)->health == 0.0f);
			}
			if (QF (t0) && QF (t7))
			{
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::health, 800676);
				QCPP_STOREP (t7, QI (E (G->self)->health));
			}
			qc::cu_SUB_MergeTargets (game::self (), Ent (cu_masterdoor));
			game::self ().set (&qfields::target, G->cu_string_null);
			game::self ().set (&qfields::cu_target2, G->cu_string_null);
			game::self ().set (&qfields::cu_target3, G->cu_string_null);
			game::self ().set (&qfields::cu_target4, G->cu_string_null);
			game::self ().set (&qfields::killtarget, G->cu_string_null);
			t0 = QI (QCPP_SNE (E (G->self)->message, G->cu_string_null));
			if (t0)
			{
				t7 = QI (QCPP_SEQ (E (cu_masterdoor)->message, G->cu_string_null));
			}
			t0 = QI (QF (t0) && QF (t7));
			if (t0)
			{
				t0 = E (G->self)->message.id ();
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::message, 800698);
				QCPP_STOREP (t7, t0);
			}
		}
		do
		{
			frame.loop ();
			cu_t = bi::find (Ent (cu_t), fld::classname, E (G->self)->classname).ofs ();
			if (cu_t)
			{
				t0 = QI (!qc::cu_door_can_link (Ent (cu_t), Ent (cu_masterdoor)));
				if (!t0)
				{
					t7 = QI (!qc::cu_EntitiesTouching (G->self, Ent (cu_t)));
				}
				t0 = QI (QF (t0) || QF (t7));
			}
			t0 = QI (QF (cu_t) && QF (t0));
		} while (t0);
		if (!cu_t)
		{
			// make the chain a loop
			game::self ().set (&qfields::enemy, Ent (cu_masterdoor));
			G->self = E (G->self)->owner;
			qc::cu_door_finalize (cu_cmins, cu_cmaxs);
			return;
		}
		game::self ().set (&qfields::enemy, Ent (cu_t));
		G->self = Ent (cu_t);
		cu_cmins.x = qc::cu_min (E (cu_t)->mins.x, cu_cmins.x);
		cu_cmins.y = qc::cu_min (E (cu_t)->mins.y, cu_cmins.y);
		cu_cmins.z = qc::cu_min (E (cu_t)->mins.z, cu_cmins.z);
		cu_cmaxs.x = qc::cu_max (E (cu_t)->maxs.x, cu_cmaxs.x);
		cu_cmaxs.y = qc::cu_max (E (cu_t)->maxs.y, cu_cmaxs.y);
		cu_cmaxs.z = qc::cu_max (E (cu_t)->maxs.z, cu_cmaxs.z);
	} while (cu_t);
}

// copper/cu_doors.qc:561
void cu_door_key_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_key_init);
	int cu_t;
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		if ((float)((int)self->items & (int)qk::IT_KEY1) != 0.0f)
		{
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
					self.set (&qfields::message, qstr::you_need_the_silver_keycard);
					break;
				case 1:
					self.set (&qfields::message, qstr::you_need_the_silver_runekey);
					break;
				case 0:
					self.set (&qfields::message, qstr::you_need_the_silver_key);
					break;
			}
		}
		else if ((float)((int)self->items & (int)qk::IT_KEY2) != 0.0f)
		{
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
					self.set (&qfields::message, qstr::you_need_the_gold_keycard);
					break;
				case 1:
					self.set (&qfields::message, qstr::you_need_the_gold_runekey);
					break;
				case 0:
					self.set (&qfields::message, qstr::you_need_the_gold_key);
					break;
			}
		}
	}
	if (self->items != 0.0f)
	{
		if (self->owner != self)
		{
			self.set (&qfields::noise3, E (self->owner)->noise3);
			self.set (&qfields::noise4, E (self->owner)->noise4);
		}
		cu_t = self.ofs ();
		do
		{
			frame.loop ();
			Ent (cu_t).set (&qfields::wait, -1.0f);
			cu_t = E (cu_t)->enemy.ofs ();
		} while (cu_t != self.ofs ());
	}
}

// copper/cu_doors.qc:602
void cu_door_set_sound (Ent self, int cu_nois, game::Str cu_path)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_set_sound);
	if (QCPP_SEQ (QCPP_LOAD (self, cu_nois), G->cu_string_null))
	{
		QSETI (self, cu_nois, 800827, cu_path);
	}
}

// copper/cu_doors.qc:607
void cu_door_sounds_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_sounds_init);
	// if (self.items & (cu_IT_KEY1 | cu_IT_KEY2))
	if ((float)((int)self->items & (int)393216.0f) != 0.0f)
	{
		if (E (G->world)->worldtype == 1.0f)
		{
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_runetry_wav);
			qc::cu_door_set_sound (self, fld::noise4, qstr::doors_runeuse_wav);
		}
		else if (E (G->world)->worldtype == 2.0f)
		{
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_basetry_wav);
			qc::cu_door_set_sound (self, fld::noise4, qstr::doors_baseuse_wav);
		}
		else
		{
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_medtry_wav);
			qc::cu_door_set_sound (self, fld::noise4, qstr::doors_meduse_wav);
		}
	}
	else
	{
		if (E (G->world)->worldtype == 2.0f)
		{
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_locked5_wav);
		}
		else
		{
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_locked4_wav);
		}
		qc::cu_door_set_sound (self, fld::noise4, qstr::misc_null_wav);
	}
	switch (qcpp_case (self->sounds))
	{
		case 0:
			qc::cu_door_set_sound (self, fld::noise1, qstr::misc_null_wav);
			qc::cu_door_set_sound (self, fld::noise2, qstr::misc_null_wav);
			break;
		case 1:
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_drclos4_wav);
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_doormv1_wav);
			break;
		case 2:
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_hydro2_wav);
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_hydro1_wav);
			break;
		case 3:
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_stndr2_wav);
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_stndr1_wav);
			break;
		case 4:
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_ddoor2_wav);
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_ddoor1_wav);
			break;
		case 5:
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_drclos4_wav);
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_winch2_wav);
			break;
		case 6:
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_basesec2_wav);
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_basesec1_wav);
			break;
	}
	qc::cu_precache_sound_safe (self->noise1);
	qc::cu_precache_sound_safe (self->noise2);
	qc::cu_precache_sound_safe (self->noise3);
	qc::cu_precache_sound_safe (self->noise4);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_door);
	const Ent self = game::self ();
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_SetMovedir (self);
	self.set (&qfields::max_health, self->health);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (!QI (self->speed2))
	{
		self.set (&qfields::speed2, self->speed);
	}
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 8.0f);
	}
	if ((float)((int)self->spawnflags & (int)qk::DOOR_SILVER_KEY) != 0.0f)
	{
		self.set (&qfields::items, qk::IT_KEY1);
		self.set (&qfields::wait, -1.0f);
	}
	else if ((float)((int)self->spawnflags & (int)qk::DOOR_GOLD_KEY) != 0.0f)
	{
		self.set (&qfields::items, qk::IT_KEY2);
		self.set (&qfields::wait, -1.0f);
	}
	qc::cu_door_sounds_init (self);
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_func_door_spawn));
		return;
	}
	qc::cu_func_door_spawn ();
}

// copper/cu_doors.qc:799
void cu_func_door_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_door_spawn);
	const Ent self = game::self ();
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (G->self, self->origin);
	bi::setmodel (G->self, self->model);
	float t90 = qc::cu_BoundsAngleSize (self->movedir, self->size);
	self.set (&qfields::distance, qc::cu_zeroconvertdefault (self->distance, t90 - self->lip));
	glm::vec3 v0 = self->pos1;
	int t0 = QI (qdot (v0, v0));
	v0 = self->pos2;
	if (QF (t0) && qdot (v0, v0))
	{
		bi::setorigin (G->self, self->pos1);
	}
	else
	{
		self.set (&qfields::pos1, self->origin);
		self.set (&qfields::pos2, self->pos1 + (self->movedir * self->distance));
	}
	self.set (&qfields::state, qk::STATE_BOTTOM);
	if (self->health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::cu_th_die, game::Fn (fnum::cu_door_killed));
	}
	self.set (&qfields::blocked, game::Fn (fnum::cu_door_blocked));
	self.set (&qfields::use, game::Fn (fnum::cu_door_use));
	self.set (&qfields::touch, game::Fn (fnum::cu_door_touch));
	self.set (&qfields::cu_lock, game::Fn (fnum::cu_door_lock));
	if ((float)((int)self->spawnflags & (int)qk::DOOR_DONT_LINK) != 0.0f)
	{
		self.set (&qfields::enemy, G->self);
		self.set (&qfields::owner, G->self);
		qc::cu_door_finalize (self->mins, self->maxs);
		// don't want to link this door
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::cu_door_link));
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
}

// copper/cu_doors.qc:867
void cu_secretdoor_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_use);
	const Ent self = game::self ();
	self.set (&qfields::health, self->max_health);
	if (qvne (self->origin, self->oldorigin))
	{
		qc::cu_secret_door_force (G->self);
		return;
	}
	// no more message
	self.set (&qfields::message, G->cu_string_null);
	// fire all targets / killtargets
	qc::cu_SUB_UseTargetsSilent ();
	if (!QI ((float)((int)self->spawnflags & (int)qk::SECRET_NO_SHOOT)))
	{
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
	}
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::cu_secretdoor_move0 (self);
}

// copper/cu_doors.qc:893
void cu_secret_door_force (Ent cu_door)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_door_force);
	const SelfScope selfScope (cu_door);
	// waiting in open pos, extend timer
	if (E (G->self)->think == game::Fn (fnum::cu_secretdoor_move4))
	{
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + E (G->self)->wait);
		// 2nd reverse move in progress or done
	}
	else if (E (G->self)->cu_think1 == game::Fn (fnum::cu_secretdoor_move5))
	{
		// restart 2nd open move
		qc::cu_secretdoor_move2 (game::self ());
		// 1st reverse move in progress or done
	}
	else
	{
		if ((E (G->self)->think == game::Fn (fnum::cu_secretdoor_move6)) ||
		    qveq (E (G->self)->origin, E (G->self)->oldorigin))
		{
			// restart 1st open move
			qc::cu_secretdoor_move0 (game::self ());
		}
	}
}

// copper/cu_doors.qc:913
void cu_secretdoor_pain (Ent cu_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_pain);
	// no monsters opening secrets for you
	if (QI (QCPP_SNE (E (cu_attacker)->classname, qstr::player)))
	{
		return;
	}
	qc::cu_secretdoor_use ();
}

// copper/cu_doors.qc:921
void cu_secret_shadowmonitor_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_shadowmonitor_go);
	float cu_done = F (77383); // (read before written on a path: the VM's slot)
	float cu_opac;
	int cu_o = self->owner.ofs ();
	F (OFS_RETURN) = qc::cu_min (0.0500000007f, E (cu_o)->nextthink - E (cu_o)->ltime);
	QSETF (self, fld::nextthink, 801149, G->time + F (OFS_RETURN));
	if ((E (cu_o)->think == game::Fn (fnum::cu_secretdoor_move2)) ||
	    (E (cu_o)->think == game::Fn (fnum::cu_secretdoor_move6)))
	{
		cu_opac = 1.0f;
		cu_done = 1.0f;
	}
	else if (E (cu_o)->think == game::Fn (fnum::cu_SUB_Null))
	{
		cu_opac = 0.0f;
		if (E (cu_o)->wait == -1.0f)
		{
			cu_done = 1.0f;
		}
	}
	else if (E (cu_o)->think == game::Fn (fnum::cu_secretdoor_move4))
	{
		cu_opac = 0.0f;
		self.set (&qfields::nextthink, self->nextthink + E (cu_o)->wait);
	}
	else
	{
		glm::vec3 cu_mv = E (cu_o)->cu_dest2 - E (cu_o)->dest1;
		glm::vec3 cu_p = E (cu_o)->origin - E (cu_o)->cu_dest2;
		cu_opac = qbi::vlen (cu_p) / qbi::vlen (cu_mv);
	}
	qc::cu_bmodel_lightstyle (Ent (cu_o), cu_opac);
	if (cu_done != 0.0f)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::cu_secret_shadowmonitor_go));
}

// copper/cu_doors.qc:965
void cu_secretdoor_move0 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move0);
	self.set (&qfields::state, qk::STATE_UP);
	if (QI (QCPP_SNE (self->noise1, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	qc::cu_SUB_CalcMove (self, self->dest1, self->speed, game::Fn (fnum::cu_secretdoor_move1));
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	}
}

// copper/cu_doors.qc:977
void cu_secretdoor_move1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move1);
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::cu_secretdoor_move2));
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
	}
}

// copper/cu_doors.qc:986
void cu_secretdoor_move2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move2);
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	}
	qc::cu_SUB_CalcMoveLight (self, self->dest1, self->cu_dest2, self->speed2, game::Fn (fnum::cu_secretdoor_move3), 0.0f);
}

// copper/cu_doors.qc:994
void cu_secretdoor_move3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move3);
	self.set (&qfields::state, qk::STATE_TOP);
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
	}
	if (!(float)((int)self->spawnflags & (int)qk::SECRET_OPEN_ONCE) || (self->wait > 0.0f))
	{
		self.set (&qfields::nextthink, self->ltime + self->wait);
		self.set (&qfields::think, game::Fn (fnum::cu_secretdoor_move4));
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::cu_SUB_Null));
}

// copper/cu_doors.qc:1009
void cu_secretdoor_move4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move4);
	self.set (&qfields::state, qk::STATE_DOWN);
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	}
	qc::cu_SUB_CalcMoveLight (self, self->cu_dest2, self->dest1, self->speed2, game::Fn (fnum::cu_secretdoor_move5), 1.0f);
}

// copper/cu_doors.qc:1018
void cu_secretdoor_move5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move5);
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::cu_secretdoor_move6));
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
	}
}

// copper/cu_doors.qc:1027
void cu_secretdoor_move6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move6);
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	}
	qc::cu_SUB_CalcMove (self, self->oldorigin, self->speed, game::Fn (fnum::cu_secretdoor_done));
}

// copper/cu_doors.qc:1034
void cu_secretdoor_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_done);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::cu_think1, game::Fn (fnum::cu_SUB_Null));
	if (QCPP_SNOT (self->targetname) || (float)((int)self->spawnflags & (int)qk::SECRET_YES_SHOOT))
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::cu_th_pain, game::Fn (fnum::cu_secretdoor_pain));
	}
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise3, 1.0f, qk::ATTN_NORM);
	}
}

// copper/cu_doors.qc:1048
void cu_secret_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_blocked);
	if (G->time < E (G->self)->cu_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.5f);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::cu_DMGTYPE_CRUSH);
}

// copper/cu_doors.qc:1063
void cu_secret_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_touch);
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if (self->cu_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::cu_attack_finished, G->time + 2.0f);
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		qc::centerprint (G->other, self->message);
		qc::sound (G->other, qk::CHAN_BODY, self->noise4, 1.0f, qk::ATTN_NORM);
	}
}

// copper/cu_doors.qc:1079
void cu_secret_door_moves (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_door_moves);
	glm::vec3 cu_firstmove, cu_secondmove;
	if (qvnot (self->dest1) && qvnot (self->cu_dest2))
	{
		bi::makevectors (self->mangle);
		if ((float)((int)self->spawnflags & (int)qk::SECRET_1ST_LEFT) != 0.0f)
		{
			cu_firstmove = G->v_right * -1.0f;
		}
		else if ((float)((int)self->spawnflags & (int)qk::SECRET_1ST_DOWN) != 0.0f)
		{
			cu_firstmove = G->v_up * -1.0f;
		}
		else
		{
			cu_firstmove = G->v_right;
		}
		cu_secondmove = G->v_forward;
	}
	else
	{
		cu_firstmove = qbi::normalize (self->dest1);
		cu_secondmove = qbi::normalize (self->cu_dest2);
	}
	if (!QI (self->cu_width))
	{
		QSETF (self, fld::cu_t_width, 801443, qc::cu_BoundsAngleSize (cu_firstmove, self->size));
	}
	if (!QI (self->cu_length))
	{
		QSETF (self, fld::cu_t_length, 801450, qc::cu_BoundsAngleSize (cu_secondmove, self->size));
	}
	self.set (&qfields::dest1, self->origin + (cu_firstmove * self->cu_width));
	self.set (&qfields::cu_dest2, self->dest1 + (cu_secondmove * self->cu_length));
}

// copper/cu_doors.qc:1111
void cu_secret_door_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_door_find);
	int t0 = I (87861); // (read before written on a path: the VM's slot)
	int cu_p = bi::find (G->world, fld::targetname, self->target).ofs ();
	if (cu_p)
	{
		t0 = QI (QCPP_SEQ (E (cu_p)->classname, qstr::path_corner));
	}
	t0 = QI (QF (cu_p) && QF (t0) && QCPP_SNE (E (cu_p)->target, G->cu_string_null));
	if (t0)
	{
		int cu_p2 = bi::find (G->world, fld::targetname, E (cu_p)->target).ofs ();
		if (cu_p2)
		{
			t0 = QI (QCPP_SEQ (E (cu_p2)->classname, qstr::path_corner));
		}
		if (QF (cu_p2) && QF (t0))
		{
			self.set (&qfields::dest1, E (cu_p)->origin - self->mins);
			self.set (&qfields::cu_dest2, E (cu_p2)->origin - self->mins);
			return;
		}
	}
	qc::cu_secret_door_moves (self);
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
void cu_func_door_secret (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_door_secret);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::sounds, qc::cu_zeroconvertdefault (self->sounds, 3.0f));
	if (self->sounds == 1.0f)
	{
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	if (self->sounds == 2.0f)
	{
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	if (self->sounds == 3.0f)
	{
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	if (QCPP_SEQ (self->noise3, G->cu_string_null))
	{
		int t1 = QCPP_ADDRESS (self, fld::noise3, 801542);
		QCPP_STOREP (t1, self->noise1);
	}
	if (QI (QCPP_SNE (self->noise1, G->cu_string_null)))
	{
		qc::cu_precache_sound_safe (self->noise1);
		qc::cu_precache_sound_safe (self->noise2);
		qc::cu_precache_sound_safe (self->noise3);
	}
	if (E (G->world)->worldtype == 2.0f)
	{
		qc::cu_door_set_sound (self, fld::noise4, qstr::doors_locked5_wav);
	}
	else
	{
		qc::cu_door_set_sound (self, fld::noise4, qstr::doors_locked4_wav);
	}
	qc::cu_precache_sound_safe (self->noise4);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setmodel (self, self->model);
	bi::setorigin (self, self->origin);
	self.set (&qfields::touch, game::Fn (fnum::cu_secret_touch));
	self.set (&qfields::blocked, game::Fn (fnum::cu_secret_blocked));
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 50.0f);
	}
	if (self->speed2 <= 0.0f)
	{
		QSETF (self, fld::speed2, 801598, self->speed);
	}
	if ((float)((int)self->spawnflags & (int)qk::SECRET_OPEN_ONCE) != 0.0f)
	{
		self.set (&qfields::wait, -1.0f);
	}
	// 5 seconds before closing
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 5.0f);
	}
	if (self->style < 0.0f)
	{
		self.set (&qfields::style, self->style * -1.0f);
		QSETF (self, fld::cu_customflags, 801619, (float)((int)self->cu_customflags | (int)qk::cu_CFL_INVLIGHT));
	}
	qc::cu_bmodel_lightstyle (self, 1.0f);
	self.set (&qfields::use, game::Fn (fnum::cu_secretdoor_use));
	if (QCPP_SNOT (self->targetname) || (float)((int)self->spawnflags & (int)qk::SECRET_YES_SHOOT))
	{
		if (!QI (self->health))
		{
			self.set (&qfields::health, 10.0f);
		}
		self.set (&qfields::max_health, self->health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::cu_th_pain, game::Fn (fnum::cu_secretdoor_pain));
		self.set (&qfields::cu_th_die, game::Fn (fnum::cu_secretdoor_use));
	}
	self.set (&qfields::oldorigin, self->origin);
	self.set (&qfields::skin, self->frame);
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		self.set (&qfields::think, game::Fn (fnum::cu_secret_door_find));
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		return;
	}
	qc::cu_secret_door_moves (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
