// cu_doors.cpp -- the game code of QuakeC's copper/cu_doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_doors.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// VR_CU_ShaftBlocked(other); // QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked (G->other);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// if (self.wait >= 0 && !(self.spawnflags & cu_DOOR_CRUSHER))
	if (E (G->self)->wait >= 0.0f && !(float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		// if (self.state == cu_STATE_DOWN)
		if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// cu_door_go_up ();
			qc::cu_door_go_up ();
			// }
			return;
		}
		// cu_door_go_down ();
		qc::cu_door_go_down ();
	}
	// }
}

// copper/cu_doors.qc:53
void cu_door_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_hit_top);
	const Ent self = game::self ();
	int t0;
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.state = cu_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// cu_SUB_UseTargetsAlt(cu_target2);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
	// if (self.spawnflags & cu_DOOR_TOGGLE)
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;  // don't come down automatically
		return;
	}
	// self.think = cu_door_go_down;
	self.set (&qfields::think, G->cu_door_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI (self->ltime + self->wait);
	self.set (&qfields::nextthink, QF (t0));
	// }
}

// copper/cu_doors.qc:65
void cu_door_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_hit_bottom);
	const Ent self = game::self ();
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.frame = self.skin;
	self.set (&qfields::frame, self->skin);
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
	// }
}

// copper/cu_doors.qc:74
void cu_door_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_go_down);
	const Ent self = game::self ();
	// sound (self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
	}
	// self.state = cu_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_SUB_CalcMoveLight(self.pos2, self.pos1, self.speed2, cu_door_hit_bottom, cu_TRUE);
	qc::cu_SUB_CalcMoveLight (self, self->pos2, self->pos1, self->speed2, G->cu_door_hit_bottom, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
	// }
}

// copper/cu_doors.qc:90
void cu_door_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_go_up);
	const Ent self = game::self ();
	float t0;
	// if (self.state == cu_STATE_UP)
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// return;  // already going up
		return;
	}
	// if (self.state == cu_STATE_TOP)
	if (self->state == G->cVR_OffHand)
	{
		// if (self.spawnflags & cu_DOOR_TOGGLE)
		if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// return;  // don't come down automatically
			return;
		}
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	// self.state = cu_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// cu_SUB_CalcMoveLight(self.pos1, self.pos2, self.speed, cu_door_hit_top, cu_FALSE);
	qc::cu_SUB_CalcMoveLight (self, self->pos1, self->pos2, self->speed, G->cu_door_hit_top, G->cVR_OffHand);
	// self.frame = !self.skin;
	self.set (&qfields::frame, !self->skin);
	// if (!cu_SUB_UseTargetsAlt(target))
	t0 = qc::cu_SUB_UseTargetsAlt (fld::target);
	if (!QI (t0))
	{
		// cu_SUB_UseTargetsSilent(); // door messages are for when they *don't* open
		qc::cu_SUB_UseTargetsSilent ();
	}
	// }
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
	// if (self.owner != self)
	if (E (G->self)->owner != G->self)
	{
		// objerror ("door_fire: self.owner != self");
		bi::objerror (qstr::door_fire_self_owner_self);
	}
	// if (self.items)
	if (E (G->self)->items != 0.0f)
	{
		// sound (self, cu_CHAN_BODY, self.noise4, 1, cu_ATTN_NORM); // was chan_voice, door move sound was cutting it off
		qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, game::Str (QI (E (G->self)->noise4.bits ())), 1.0f, G->TRUE_);
	}
	// if (!( self.spawnflags & cu_DOOR_TOGGLE ) )
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_)))
	{
		// self.message = cu_string_null;  // no more message
		game::self ().set (&qfields::message, G->cu_string_null);
		// else
		// cu_oself = self;
	}
	else
	{
		cu_oself = G->self.ofs ();
		// if (self.state == cu_STATE_TOP || self.state == cu_STATE_UP )
		t0 = QI (E (G->self)->state == G->cVR_OffHand);
		if (!t0)
		{
			t1 = E (G->self)->state == G->VR_ATT_DAGGER_;
		}
		if (QF (t0) || t1)
		{
			// cu_starte = self;
			cu_starte = G->self.ofs ();
			// cu_door_go_down ();
			do
			{
				frame.loop ();
				qc::cu_door_go_down ();
				// self = self.enemy;
				G->self = E (G->self)->enemy;
				// } while ( (self != cu_starte) && (self != world) );
			} while ((G->self.ofs () != cu_starte) && (G->self != G->world));
			// self = cu_oself;
			G->self = Ent (cu_oself);
			// return;
			return;
		}
		// cu_starte = self;
	}
	cu_starte = G->self.ofs ();
	// if ( !( self.spawnflags & cu_DOOR_TOGGLE ) ||
	t0 = QI (!(float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_));
	if (!t0)
	{
		// ( self.spawnflags & cu_DOOR_TOGGLE && (self.state == cu_STATE_BOTTOM || (self.state == cu_STATE_DOWN && mapname != "udob4" ) ) ) )
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_);
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = E (G->self)->state == G->TRUE_ ||
			     ((E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && QCPP_SNE (G->mapname, qstr::udob4));
		}
		t1 = t1 && t2;
	}
	if (QF (t0) || t1)
	{
		// cu_door_go_up ();
		do
		{
			frame.loop ();
			qc::cu_door_go_up ();
			// self = self.enemy;
			G->self = E (G->self)->enemy;
			// } while ( (self != cu_starte) && (self != world) );
		} while ((G->self.ofs () != cu_starte) && (G->self != G->world));
	}
	// self = cu_oself;
	G->self = Ent (cu_oself);
	// }
}

// copper/cu_doors.qc:165
void cu_door_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_use);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// if (!( self.spawnflags & cu_DOOR_TOGGLE ) )
	if (!QI ((float)((int)self->spawnflags & (int)G->FL_MONSTER_)))
	{
		// self.message = cu_string_null;   // door message are for touch only
		self.set (&qfields::message, G->cu_string_null);
		// self.owner.message = cu_string_null;
		self->owner.set (&qfields::message, G->cu_string_null);
		// self.enemy.message = cu_string_null;
		self->enemy.set (&qfields::message, G->cu_string_null);
	}
	// self.takedamage = cu_DAMAGE_NO; // wil be reset upon return
	self.set (&qfields::takedamage, 0.0f);
	// cu_SUB_CallAsSelf(cu_door_fire,self.owner);
	qc::cu_SUB_CallAsSelf (G->cu_door_fire, self->owner);
	// }
}

// copper/cu_doors.qc:179
void cu_door_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_trigger_touch);
	float t0, t1;
	// if (other.health <= 0) return;
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	// if (other.movetype == cu_MOVETYPE_NOCLIP) return;
	if (E (G->other)->movetype == G->FL_CLIENT_)
	{
		return;
	}
	// if (time < self.cu_attack_finished) return;
	if (G->time < E (G->self)->cu_attack_finished)
	{
		return;
	}
	// if (other.flags & cu_FL_MONSTER && other.enemy == world && other.goalentity == world) return;
	t0 = (float)((int)E (G->other)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->other)->enemy == G->world;
	}
	if ((t0 && t1) && E (G->other)->goalentity == G->world)
	{
		return;
	}
	// self.cu_attack_finished = time + 1;
	game::self ().set (&qfields::cu_attack_finished, G->time + 1.0f);
	// cu_activator = other;
	G->cu_activator = G->other;
	// self = self.owner;
	G->self = E (G->self)->owner;
	// cu_door_use ();
	qc::cu_door_use ();
	// }
}

// copper/cu_doors.qc:194
void cu_door_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_killed);
	// cu_oself = self;
	// self = self.owner;
	const SelfScope selfScope (E (G->self)->owner);
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// cu_door_use ();
	qc::cu_door_use ();
	// self = cu_oself;
	// }
}

// copper/cu_doors.qc:205
void cu_door_force (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_force);
	int cu_od;
	// cu_od = cu_d.owner;
	cu_od = E (cu_d)->owner.ofs ();
	// cu_od.items = 0;
	do
	{
		frame.loop ();
		Ent (cu_od).set (&qfields::items, 0.0f);
		// cu_od = cu_od.enemy;
		cu_od = E (cu_od)->enemy.ofs ();
		// } while (cu_od != cu_d);
	} while (cu_od != cu_d.ofs ());
	// cu_SUB_CallAsSelf(cu_door_fire,cu_d.owner);
	qc::cu_SUB_CallAsSelf (G->cu_door_fire, E (cu_d)->owner);
	// }
}

// copper/cu_doors.qc:224
void cu_door_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_touch);
	float t0;
	int cu_t, t1;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// self = self.owner;
	G->self = E (G->self)->owner;
	// if (self.cu_attack_finished > time)
	if (E (G->self)->cu_attack_finished > G->time)
	{
		// return;
		return;
	}
	// self.cu_attack_finished = time + 1;
	t1 = QCPP_ADDRESS (G->self, fld::cu_attack_finished, 800232);
	QCPP_STOREP (t1, QI (G->time + 1.0f));
	// if (self.message != cu_string_null && self.state == cu_STATE_BOTTOM && !(self.items))
	t0 = QCPP_SNE (E (G->self)->message, G->cu_string_null);
	if (QI (t0))
	{
		t1 = QI (E (G->self)->state == G->TRUE_);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!E (G->self)->items);
	}
	if (t0 && QF (t1))
	{
		// centerprint (other, self.message);
		qc::centerprint (G->other, game::Str (QI (E (G->self)->message.bits ())));
		// sound (other, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound (G->other, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise3.bits ())), 1.0f, G->TRUE_);
	}
	// if (!self.items)
	if (!QI (E (G->self)->items))
	{
		// return;
		return;
	}
	// if ( (self.items & other.items) != self.items || self.cu_customflags & cu_CFL_LOCKED )
	t0 = (float)((int)E (G->self)->items & (int)E (G->other)->items);
	t1 = QI (E (G->self)->items);
	t0 = t0 != QF (t1);
	if (!QI (t0))
	{
		t1 = QI ((float)((int)E (G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (t0 || QF (t1))
	{
		// centerprint (other, self.owner.message);
		qc::centerprint (G->other, game::Str (QI (E (E (G->self)->owner)->message.bits ())));
		// sound (self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise3.bits ())), 1.0f, G->TRUE_);
		// return;
		return;
	}
	// if (self.items & cu_IT_KEY1)
	if ((float)((int)E (G->self)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// cu_key_take_silver(other);
		qc::cu_key_take_silver (G->other);
		// else if (self.items & cu_IT_KEY2)
	}
	else if ((float)((int)E (G->self)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// cu_key_take_gold(other);
		qc::cu_key_take_gold (G->other);
		// else
		// other.items = other.items - self.items;
	}
	else
	{
		t0 = E (G->other)->items - E (G->self)->items;
		G->other.set (&qfields::items, t0);
		// self.touch = cu_SUB_Null;
	}
	game::self ().set (&qfields::touch, G->cu_SUB_Null);
	// entity cu_t = self.enemy;
	cu_t = E (G->self)->enemy.ofs ();
	// while (cu_t != self)// get paired doors
	for (;;)
	{
		frame.loop ();
		if (!(cu_t != G->self.ofs ()))
			break;
		// cu_t.touch = cu_SUB_Null;
		Ent (cu_t).set (&qfields::touch, G->cu_SUB_Null);
		// cu_t = cu_t.enemy;
		cu_t = E (cu_t)->enemy.ofs ();
	}
	// }
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_door_use ();
	qc::cu_door_use ();
	// }
}

// copper/cu_doors.qc:278
void cu_door_lock (float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_lock);
	const Ent self = game::self ();
	int cu_c;
	// if (cu_unlock) cu_door_unlock_do(self);
	if (cu_unlock != 0.0f)
	{
		qc::cu_door_unlock_do (G->self);
		// else cu_door_lock_do(self);
	}
	else
	{
		qc::cu_door_lock_do (G->self);
		// cu_c = self.enemy;
	}
	cu_c = self->enemy.ofs ();
	// if (cu_c.targetname != self.targetname) // outer loop will find this one
	do
	{
		frame.loop ();
		if (QI (QCPP_SNE (E (cu_c)->targetname, self->targetname)))
		{
			// if (cu_unlock) cu_door_unlock_do(cu_c);
			if (cu_unlock != 0.0f)
			{
				qc::cu_door_unlock_do (Ent (cu_c));
				// else cu_door_lock_do(cu_c);
			}
			else
			{
				qc::cu_door_lock_do (Ent (cu_c));
				// cu_c = cu_c.enemy;
			}
		}
		cu_c = E (cu_c)->enemy.ofs ();
		// } while (cu_c != self);
	} while (cu_c != G->self.ofs ());
	// }
}

// copper/cu_doors.qc:295
void cu_door_lock_do (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_lock_do);
	float t0, t2;
	int cu_e, t1;
	// if (cu_d.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E (cu_d)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		return;
	}
	// cu_d.cu_customflags = cu_d.cu_customflags | cu_CFL_LOCKED;
	t1 = QCPP_ADDRESS (cu_d, fld::cu_customflags, 800339);
	QCPP_STOREP (t1, QI ((float)((int)E (cu_d)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
	// if (cu_d.state != cu_STATE_BOTTOM && !(cu_d.spawnflags & cu_DOOR_TOGGLE || cu_d.wait == -1))
	t0 = E (cu_d)->state != G->TRUE_;
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (cu_d)->spawnflags & (int)G->FL_MONSTER_));
		t2 = QF (t1) != 0.0f;
		if (!QI (t2))
		{
			t2 = E (cu_d)->wait == -1.0f;
		}
		t1 = QI (!(QF (t1) || t2));
	}
	if (t0 && QF (t1))
	{
		// cu_e = cu_d;
		cu_e = cu_d.ofs ();
		// cu_SUB_CallAsSelf(cu_door_go_down,cu_e);
		do
		{
			frame.loop ();
			qc::cu_SUB_CallAsSelf (G->cu_door_go_down, Ent (cu_e));
			// cu_e = cu_e.enemy;
			cu_e = E (cu_e)->enemy.ofs ();
			// while ( cu_e != cu_d && cu_e != world );
		} while ((cu_e != cu_d.ofs ()) && (cu_e != G->world.ofs ()));
	}
	// if (cu_d.max_health)
	if (E (cu_d)->max_health != 0.0f)
	{
		// cu_d.takedamage = cu_DAMAGE_NO;
		cu_d.set (&qfields::takedamage, 0.0f);
		// }
		return;
	}
	// else./ if (cu_d.owner.cu_trigger_field)
	if (E (E (cu_d)->owner)->cu_trigger_field)
	{
		// cu_d.owner.cu_trigger_field.touch = cu_SUB_Null;
		Ent (E (E (cu_d)->owner)->cu_trigger_field).set (&qfields::touch, G->cu_SUB_Null);
	}
	// }
}

// copper/cu_doors.qc:327
void cu_door_unlock_do (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_unlock_do);
	// if (!(cu_d.cu_customflags & cu_CFL_LOCKED))
	if (!QI ((float)((int)E (cu_d)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// return;
		return;
	}
	// cu_d.cu_customflags = cu_not(cu_d.cu_customflags, cu_CFL_LOCKED);
	cu_d.set (&qfields::cu_customflags, qc::cu_not (E (cu_d)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// if (cu_d.max_health)
	if (E (cu_d)->max_health != 0.0f)
	{
		// cu_d.takedamage = cu_DAMAGE_YES;
		cu_d.set (&qfields::takedamage, G->TRUE_);
		// cu_d.health = cu_d.max_health;
		cu_d.set (&qfields::health, E (cu_d)->max_health);
		// }
		return;
	}
	// else./ if (cu_d.owner.cu_trigger_field)
	if (E (E (cu_d)->owner)->cu_trigger_field)
	{
		// cu_d.owner.cu_trigger_field.touch = cu_door_trigger_touch;
		Ent (E (E (cu_d)->owner)->cu_trigger_field).set (&qfields::touch, G->cu_door_trigger_touch);
	}
	// }
}

// copper/cu_doors.qc:350
float cu_door_getslocked (Ent cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_getslocked);
	float cu_found;
	int cu_t;
	// if (cu_d.targetname == cu_string_null)
	if (QCPP_SEQ (E (cu_d)->targetname, G->cu_string_null))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// float cu_found = cu_FALSE;
	cu_found = 0.0f;
	// cu_t = find(world, target, cu_d.targetname);
	cu_t = bi::find (G->world, fld::target, E (cu_d)->targetname).ofs ();
	// while (cu_t) {
	for (;;)
	{
		frame.loop ();
		if (!cu_t)
			break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		// cu_t = find(cu_t, target, cu_d.targetname);
		cu_t = bi::find (Ent (cu_t), fld::target, E (cu_d)->targetname).ofs ();
	}
	// }
	// cu_t = find(world, cu_target2, cu_d.targetname);
	cu_t = bi::find (G->world, fld::cu_target2, E (cu_d)->targetname).ofs ();
	// while (cu_t) {
	for (;;)
	{
		frame.loop ();
		if (!cu_t)
			break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		// cu_t = find(cu_t, cu_target2, cu_d.targetname);
		cu_t = bi::find (Ent (cu_t), fld::cu_target2, E (cu_d)->targetname).ofs ();
	}
	// }
	// cu_t = find(world, cu_target3, cu_d.targetname);
	cu_t = bi::find (G->world, fld::cu_target3, E (cu_d)->targetname).ofs ();
	// while (cu_t) {
	for (;;)
	{
		frame.loop ();
		if (!cu_t)
			break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		// cu_t = find(cu_t, cu_target3, cu_d.targetname);
		cu_t = bi::find (Ent (cu_t), fld::cu_target3, E (cu_d)->targetname).ofs ();
	}
	// }
	// cu_t = find(world, cu_target4, cu_d.targetname);
	cu_t = bi::find (G->world, fld::cu_target4, E (cu_d)->targetname).ofs ();
	// while (cu_t) {
	for (;;)
	{
		frame.loop ();
		if (!cu_t)
			break;
		// cu_found = cu_TRUE;
		cu_found = G->TRUE_;
		// if (cu_t.classname != "target_lock") return cu_FALSE;
		if (QI (QCPP_SNE (E (cu_t)->classname, qstr::target_lock)))
		{
			return 0.0f;
		}
		// cu_t = find(cu_t, cu_target4, cu_d.targetname);
		cu_t = bi::find (Ent (cu_t), fld::cu_target4, E (cu_d)->targetname).ofs ();
	}
	// }
	// return cu_found; // no targeters has to be FALSE
	return cu_found;
}

// copper/cu_doors.qc:392
Ent cu_door_spawn_field (Ent self, glm::vec3 cu_fmins, glm::vec3 cu_fmaxs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_spawn_field);
	int cu_trigger;
	glm::vec3 cu_t1, cu_t2;
	// cu_trigger = spawn();
	cu_trigger = bi::spawn ().ofs ();
	// cu_trigger.movetype = cu_MOVETYPE_NONE;
	Ent (cu_trigger).set (&qfields::movetype, 0.0f);
	// cu_trigger.solid = cu_SOLID_TRIGGER;
	Ent (cu_trigger).set (&qfields::solid, G->TRUE_);
	// cu_trigger.owner = self;
	Ent (cu_trigger).set (&qfields::owner, self);
	// cu_trigger.touch = cu_door_trigger_touch;
	Ent (cu_trigger).set (&qfields::touch, G->cu_door_trigger_touch);
	// cu_t1 = cu_fmins;
	cu_t1 = cu_fmins;
	// cu_t2 = cu_fmaxs;
	cu_t2 = cu_fmaxs;
	// setsize (cu_trigger, cu_t1 - '60 60 8', cu_t2 + '60 60 8');
	bi::setsize (Ent (cu_trigger), cu_t1 - glm::vec3 (60.0f, 60.0f, 8.0f), cu_t2 + glm::vec3 (60.0f, 60.0f, 8.0f));
	// return (cu_trigger);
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
	// cu_t = self;
	cu_t = G->self.ofs ();
	// if (cu_t.spawnflags & cu_DOOR_START_OPEN)
	do
	{
		frame.loop ();
		if ((float)((int)E (cu_t)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// setorigin (cu_t, cu_t.pos2);
			bi::setorigin (Ent (cu_t), E (cu_t)->pos2);
			// cu_t.pos2 = cu_t.pos1;
			Ent (cu_t).set (&qfields::pos2, E (cu_t)->pos1);
			// cu_t.pos1 = cu_t.origin;
			Ent (cu_t).set (&qfields::pos1, E (cu_t)->origin);
		}
		// cu_t = cu_t.enemy;
		cu_t = E (cu_t)->enemy.ofs ();
		// } while (cu_t != self);
	} while (cu_t != G->self.ofs ());
	// if (self.items)
	if (self->items != 0.0f)
	{
		// cu_door_key_init();
		qc::cu_door_key_init (self);
		// return;
		return;
	}
	// if (self.style < 0)
	if (self->style < 0.0f)
	{
		// self.style *= -1;
		self.set (&qfields::style, self->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		t1 = QCPP_ADDRESS (G->self, fld::cu_customflags, 800527);
		QCPP_STOREP (t1, QI ((float)((int)self->cu_customflags | (int)G->TRUE_)));
	}
	// if (self.spawnflags & cu_DOOR_START_OPEN)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.cu_customflags & cu_CFL_INVLIGHT)
		if ((float)((int)self->cu_customflags & (int)G->TRUE_) != 0.0f)
		{
			// self.cu_customflags -= cu_CFL_INVLIGHT;
			t1 = QCPP_ADDRESS (G->self, fld::cu_customflags, 800539);
			QCPP_STOREP (t1, QI (self->cu_customflags - G->TRUE_));
			// else
			// self.cu_customflags |= cu_CFL_INVLIGHT;
		}
		else
		{
			t1 = QCPP_ADDRESS (G->self, fld::cu_customflags, 800544);
			QCPP_STOREP (t1, QI ((float)((int)self->cu_customflags | (int)G->TRUE_)));
			// cu_bmodel_lightstyle(self, 1);
		}
	}
	qc::cu_bmodel_lightstyle (G->self, 1.0f);
	// if (self.health)
	if (self->health != 0.0f)
	{
		// return;
		return;
	}
	// if (self.targetname != cu_string_null)
	if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
	{
		// if (!cu_door_getslocked(self) || self.spawnflags & cu_DOOR_TOGGLE)
		t0 = !qc::cu_door_getslocked (G->self);
		if (!QI (t0))
		{
			t1 = QI ((float)((int)self->spawnflags & (int)G->FL_MONSTER_));
		}
		if (t0 || QF (t1))
		{
			// return;
			return;
		}
		// self.cu_trigger_field = cu_door_spawn_field(cu_cmins, cu_cmaxs);
	}
	self.set (&qfields::cu_trigger_field, qc::cu_door_spawn_field (self, cu_cmins, cu_cmaxs));
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// cu_door_lock(cu_FALSE);
		qc::cu_door_lock (G->cVR_OffHand);
	}
	// }
}

// copper/cu_doors.qc:459
float cu_door_can_link (Ent cu_door, Ent cu_master)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_can_link);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (cu_door == cu_master) return cu_TRUE; // first door
	if (cu_door == cu_master)
	{
		return G->TRUE_;
	}
	// if (cu_door.enemy) return cu_FALSE; // already linked
	if (E (cu_door)->enemy)
	{
		return 0.0f;
	}
	// if (cu_door.spawnflags & cu_DOOR_DONT_LINK) return cu_FALSE; // will finalize itself later
	if ((float)((int)E (cu_door)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		return 0.0f;
	}
	// if (cu_door.targetname != cu_string_null && cu_master.targetname != cu_string_null && cu_master.targetname != cu_door.targetname)
	t0 = QCPP_SNE (E (cu_door)->targetname, G->cu_string_null);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (cu_master)->targetname, G->cu_string_null));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (cu_master)->targetname, E (cu_door)->targetname));
	}
	if (t0 && QF (t1))
	{
		// return cu_FALSE; // part of different systems, might only touch coincidentally
		return 0.0f;
	}
	// if (cu_door.items && cu_master.items && !(cu_master.items & cu_door.items))
	t0 = E (cu_door)->items;
	t1 = QI (E (cu_master)->items);
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!(float)((int)E (cu_master)->items & (int)E (cu_door)->items));
	}
	if (t0 && QF (t1))
	{
		// return cu_FALSE; // different items requirements
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_doors.qc:479
void cu_door_link ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_link);
	int t7 = I (87872); // (read before written on a path: the VM's slot)
	int cu_t, cu_masterdoor, t0;
	glm::vec3 cu_cmins, cu_cmaxs;
	// if (self.enemy)
	if (E (G->self)->enemy)
	{
		// return;  // already linked by another door
		return;
	}
	// if (self.spawnflags & cu_DOOR_DONT_LINK)
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		game::self ().set (&qfields::enemy, G->self);
		game::self ().set (&qfields::owner, G->self);
		// cu_door_finalize(self.mins, self.maxs);
		qc::cu_door_finalize (E (G->self)->mins, E (G->self)->maxs);
		// return;  // don't want to link this door
		return;
	}
	// cu_cmins = self.mins;
	cu_cmins = E (G->self)->mins;
	// cu_cmaxs = self.maxs;
	cu_cmaxs = E (G->self)->maxs;
	// cu_masterdoor = self;
	cu_masterdoor = G->self.ofs ();
	// cu_t = self;
	cu_t = G->self.ofs ();
	// self.owner = cu_masterdoor;
	do
	{
		frame.loop ();
		game::self ().set (&qfields::owner, Ent (cu_masterdoor));
		// if (self != cu_masterdoor)
		t0 = QI (G->self.ofs () != cu_masterdoor);
		if (t0)
		{
			// if ((self.targetname != cu_string_null && cu_masterdoor.targetname == cu_string_null) ||
			t0 = QI (QCPP_SNE (E (G->self)->targetname, G->cu_string_null));
			if (t0)
			{
				t7 = QI (QCPP_SEQ (E (cu_masterdoor)->targetname, G->cu_string_null));
			}
			t0 = QI (QF (t0) && QF (t7));
			if (!t0)
			{
				// self.targetname == cu_masterdoor.targetname)
				t7 = QI (QCPP_SEQ (E (G->self)->targetname, E (cu_masterdoor)->targetname));
			}
			if (QF (t0) || QF (t7))
			{
				// cu_masterdoor.targetname = self.targetname;
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::targetname, 800650);
				QCPP_STOREP (t7, E (G->self)->targetname);
				// self.targetname = cu_string_null;
				game::self ().set (&qfields::targetname, G->cu_string_null);
			}
			// if (self.items) // keylocked
			if (E (G->self)->items != 0.0f)
			{
				// cu_masterdoor.items |= self.items;
				t0 = QI ((float)((int)E (cu_masterdoor)->items | (int)E (G->self)->items));
				Ent (cu_masterdoor).set (&qfields::items, QF (t0));
				// cu_masterdoor.noise3 = self.noise3;
				Ent (cu_masterdoor).set (&qfields::noise3, E (G->self)->noise3);
				// cu_masterdoor.noise4 = self.noise4;
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::noise4, 800666);
				QCPP_STOREP (t7, E (G->self)->noise4);
			}
			// if (self.health != 0 && cu_masterdoor.health == 0)
			t0 = QI (E (G->self)->health != 0.0f);
			if (t0)
			{
				t7 = QI (E (cu_masterdoor)->health == 0.0f);
			}
			if (QF (t0) && QF (t7))
			{
				// cu_masterdoor.health = self.health;
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::health, 800676);
				QCPP_STOREP (t7, QI (E (G->self)->health));
			}
			// cu_SUB_MergeTargets(cu_masterdoor);
			qc::cu_SUB_MergeTargets (game::self (), Ent (cu_masterdoor));
			// self.target = cu_string_null;
			game::self ().set (&qfields::target, G->cu_string_null);
			// self.cu_target2 = cu_string_null;
			game::self ().set (&qfields::cu_target2, G->cu_string_null);
			// self.cu_target3 = cu_string_null;
			game::self ().set (&qfields::cu_target3, G->cu_string_null);
			// self.cu_target4 = cu_string_null;
			game::self ().set (&qfields::cu_target4, G->cu_string_null);
			// self.killtarget = cu_string_null;
			game::self ().set (&qfields::killtarget, G->cu_string_null);
			// if (self.message != cu_string_null && cu_masterdoor.message == cu_string_null)
			t0 = QI (QCPP_SNE (E (G->self)->message, G->cu_string_null));
			if (t0)
			{
				t7 = QI (QCPP_SEQ (E (cu_masterdoor)->message, G->cu_string_null));
			}
			t0 = QI (QF (t0) && QF (t7));
			if (t0)
			{
				// cu_masterdoor.message = self.message;
				t0 = E (G->self)->message.id ();
				t7 = QCPP_ADDRESS (cu_masterdoor, fld::message, 800698);
				QCPP_STOREP (t7, t0);
			}
			// cu_t = find (cu_t, classname, self.classname);
		}
		do
		{
			frame.loop ();
			cu_t = bi::find (Ent (cu_t), fld::classname, E (G->self)->classname).ofs ();
			// } while (cu_t && (!cu_door_can_link(cu_t,cu_masterdoor) || !cu_EntitiesTouching(self,cu_t)));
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
		// if (!cu_t)
		if (!cu_t)
		{
			// self.enemy = cu_masterdoor;  // make the chain a loop
			game::self ().set (&qfields::enemy, Ent (cu_masterdoor));
			// self = self.owner;
			G->self = E (G->self)->owner;
			// cu_door_finalize(cu_cmins, cu_cmaxs);
			qc::cu_door_finalize (cu_cmins, cu_cmaxs);
			// return;
			return;
		}
		// self.enemy = cu_t;
		game::self ().set (&qfields::enemy, Ent (cu_t));
		// self = cu_t;
		G->self = Ent (cu_t);
		// cu_cmins_x = cu_min(cu_t.mins_x, cu_cmins_x);
		cu_cmins.x = qc::cu_min (E (cu_t)->mins.x, cu_cmins.x);
		// cu_cmins_y = cu_min(cu_t.mins_y, cu_cmins_y);
		cu_cmins.y = qc::cu_min (E (cu_t)->mins.y, cu_cmins.y);
		// cu_cmins_z = cu_min(cu_t.mins_z, cu_cmins_z);
		cu_cmins.z = qc::cu_min (E (cu_t)->mins.z, cu_cmins.z);
		// cu_cmaxs_x = cu_max(cu_t.maxs_x, cu_cmaxs_x);
		cu_cmaxs.x = qc::cu_max (E (cu_t)->maxs.x, cu_cmaxs.x);
		// cu_cmaxs_y = cu_max(cu_t.maxs_y, cu_cmaxs_y);
		cu_cmaxs.y = qc::cu_max (E (cu_t)->maxs.y, cu_cmaxs.y);
		// cu_cmaxs_z = cu_max(cu_t.maxs_z, cu_cmaxs_z);
		cu_cmaxs.z = qc::cu_max (E (cu_t)->maxs.z, cu_cmaxs.z);
		// } while (cu_t);
	} while (cu_t);
	// }
}

// copper/cu_doors.qc:561
void cu_door_key_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_key_init);
	int cu_t;
	// if (self.message == cu_string_null)
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		// if (self.items & cu_IT_KEY1)
		if ((float)((int)self->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			// if (world.worldtype == 2)
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
					// self.message = "You need the Silver Keycard";
					self.set (&qfields::message, qstr::you_need_the_silver_keycard);
					// else if (world.worldtype == 1)
					break;
				case 1:
					// self.message = "You need the Silver Runekey";
					self.set (&qfields::message, qstr::you_need_the_silver_runekey);
					// else if (world.worldtype == 0)
					break;
				case 0:
					// self.message = "You need the Silver Key";
					self.set (&qfields::message, qstr::you_need_the_silver_key);
					break;
			}
			// else if (self.items & cu_IT_KEY2)
		}
		else if ((float)((int)self->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// if (world.worldtype == 2)
			switch (qcpp_case (E (G->world)->worldtype))
			{
				case 2:
					// self.message = "You need the Gold Keycard";
					self.set (&qfields::message, qstr::you_need_the_gold_keycard);
					// else if (world.worldtype == 1)
					break;
				case 1:
					// self.message = "You need the Gold Runekey";
					self.set (&qfields::message, qstr::you_need_the_gold_runekey);
					// else if (world.worldtype == 0)
					break;
				case 0:
					// self.message = "You need the Gold Key";
					self.set (&qfields::message, qstr::you_need_the_gold_key);
					break;
			}
			// if (self.items)
		}
	}
	if (self->items != 0.0f)
	{
		// if (self.owner != self)
		if (self->owner != self)
		{
			// self.noise3 = self.owner.noise3;
			self.set (&qfields::noise3, E (self->owner)->noise3);
			// self.noise4 = self.owner.noise4;
			self.set (&qfields::noise4, E (self->owner)->noise4);
		}
		// entity cu_t = self;
		cu_t = self.ofs ();
		// cu_t.wait = -1;
		do
		{
			frame.loop ();
			Ent (cu_t).set (&qfields::wait, -1.0f);
			// cu_t = cu_t.enemy;
			cu_t = E (cu_t)->enemy.ofs ();
			// } while (cu_t != self);
		} while (cu_t != self.ofs ());
	}
	// }
}

// copper/cu_doors.qc:602
void cu_door_set_sound (Ent self, int cu_nois, game::Str cu_path)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_set_sound);
	// if (self.cu_nois == cu_string_null) self.cu_nois = cu_path;
	if (QCPP_SEQ (QCPP_LOAD (self, cu_nois), G->cu_string_null))
	{
		QSETI (self, cu_nois, 800827, cu_path);
	}
	// }
}

// copper/cu_doors.qc:607
void cu_door_sounds_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_door_sounds_init);
	// if (self.items & (cu_IT_KEY1 | cu_IT_KEY2))
	if ((float)((int)self->items & (int)393216.0f) != 0.0f)
	{
		// if (world.worldtype == 1)
		if (E (G->world)->worldtype == 1.0f)
		{
			// cu_door_set_sound(noise3, "doors/runetry.wav");
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_runetry_wav);
			// cu_door_set_sound(noise4, "doors/runeuse.wav");
			qc::cu_door_set_sound (self, fld::noise4, qstr::doors_runeuse_wav);
			// else if (world.worldtype == 2)
		}
		else if (E (G->world)->worldtype == 2.0f)
		{
			// cu_door_set_sound(noise3, "doors/basetry.wav");
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_basetry_wav);
			// cu_door_set_sound(noise4, "doors/baseuse.wav");
			qc::cu_door_set_sound (self, fld::noise4, qstr::doors_baseuse_wav);
			// else
			// cu_door_set_sound(noise3, "doors/medtry.wav");
		}
		else
		{
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_medtry_wav);
			// cu_door_set_sound(noise4, "doors/meduse.wav");
			qc::cu_door_set_sound (self, fld::noise4, qstr::doors_meduse_wav);
			// else
			// if (world.worldtype == 2)
		}
	}
	else
	{
		if (E (G->world)->worldtype == 2.0f)
		{
			// cu_door_set_sound(noise3, "doors/locked5.wav");
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_locked5_wav);
			// else
			// cu_door_set_sound(noise3, "doors/locked4.wav");
		}
		else
		{
			qc::cu_door_set_sound (self, fld::noise3, qstr::doors_locked4_wav);
			// cu_door_set_sound(noise4, "misc/null.wav");
		}
		qc::cu_door_set_sound (self, fld::noise4, qstr::misc_null_wav);
		// if (self.sounds == 0)
	}
	switch (qcpp_case (self->sounds))
	{
		case 0:
			// cu_door_set_sound(noise1, "misc/null.wav");
			qc::cu_door_set_sound (self, fld::noise1, qstr::misc_null_wav);
			// cu_door_set_sound(noise2, "misc/null.wav");
			qc::cu_door_set_sound (self, fld::noise2, qstr::misc_null_wav);
			// else if (self.sounds == 1)
			break;
		case 1:
			// cu_door_set_sound(noise1, "doors/drclos4.wav");
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_drclos4_wav);
			// cu_door_set_sound(noise2, "doors/doormv1.wav");
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_doormv1_wav);
			// else if (self.sounds == 2)
			break;
		case 2:
			// cu_door_set_sound(noise1, "doors/hydro2.wav");
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_hydro2_wav);
			// cu_door_set_sound(noise2, "doors/hydro1.wav");
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_hydro1_wav);
			// else if (self.sounds == 3)
			break;
		case 3:
			// cu_door_set_sound(noise1, "doors/stndr2.wav");
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_stndr2_wav);
			// cu_door_set_sound(noise2, "doors/stndr1.wav");
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_stndr1_wav);
			// else if (self.sounds == 4)
			break;
		case 4:
			// cu_door_set_sound(noise1, "doors/ddoor2.wav");
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_ddoor2_wav);
			// cu_door_set_sound(noise2, "doors/ddoor1.wav");
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_ddoor1_wav);
			// else if (self.sounds == 5)
			break;
		case 5:
			// cu_door_set_sound(noise1, "doors/drclos4.wav");
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_drclos4_wav);
			// cu_door_set_sound(noise2, "doors/winch2.wav");
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_winch2_wav);
			// else if (self.sounds == 6)
			break;
		case 6:
			// cu_door_set_sound(noise1, "doors/basesec2.wav");
			qc::cu_door_set_sound (self, fld::noise1, qstr::doors_basesec2_wav);
			// cu_door_set_sound(noise2, "doors/basesec1.wav");
			qc::cu_door_set_sound (self, fld::noise2, qstr::doors_basesec1_wav);
			break;
	}
	// cu_precache_sound_safe(self.noise1);
	qc::cu_precache_sound_safe (self->noise1);
	// cu_precache_sound_safe(self.noise2);
	qc::cu_precache_sound_safe (self->noise2);
	// cu_precache_sound_safe(self.noise3);
	qc::cu_precache_sound_safe (self->noise3);
	// cu_precache_sound_safe(self.noise4);
	qc::cu_precache_sound_safe (self->noise4);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_SetMovedir ();
	qc::cu_SetMovedir (self);
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// if (!self.speed2)
	if (!QI (self->speed2))
	{
		// self.speed2 = self.speed;
		self.set (&qfields::speed2, self->speed);
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	// if (!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = 8;
		self.set (&qfields::lip, 8.0f);
	}
	// if (self.spawnflags & cu_DOOR_SILVER_KEY)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.items = cu_IT_KEY1;
		self.set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// self.wait = -1;
		self.set (&qfields::wait, -1.0f);
		// else if (self.spawnflags & cu_DOOR_GOLD_KEY)
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.items = cu_IT_KEY2;
		self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// self.wait = -1;
		self.set (&qfields::wait, -1.0f);
	}
	// cu_door_sounds_init();
	qc::cu_door_sounds_init (self);
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 3;
		self.set (&qfields::wait, 3.0f);
	}
	// if (self.spawnflags & 128)
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		// self.use = cu_func_door_spawn;
		self.set (&qfields::use, G->cu_func_door_spawn);
		// }
		return;
	}
	// cu_func_door_spawn();
	qc::cu_func_door_spawn ();
	// }
}

// copper/cu_doors.qc:799
void cu_func_door_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_door_spawn);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin (self, self.origin);
	bi::setorigin (G->self, self->origin);
	// setmodel (self, self.model);
	bi::setmodel (G->self, self->model);
	// cu_BoundsAngleSize( self.movedir, self.size ) - self.lip);
	F (OFS_RETURN) = qc::cu_BoundsAngleSize (self->movedir, self->size);
	F (OFS_RETURN) = qc::cu_zeroconvertdefault (self->distance, F (OFS_RETURN) - self->lip);
	self.set (&qfields::distance, F (OFS_RETURN));
	// if (self.pos1 && self.pos2)
	v0 = self->pos1;
	t0 = QI (qdot (v0, v0));
	v0 = self->pos2;
	if (QF (t0) && qdot (v0, v0))
	{
		// setorigin(self, self.pos1);
		bi::setorigin (G->self, self->pos1);
		// else
		// self.pos1 = self.origin;
	}
	else
	{
		self.set (&qfields::pos1, self->origin);
		// self.pos2 = self.pos1 + self.movedir * self.distance;
		v0 = self->pos1 + (self->movedir * self->distance);
		self.set (&qfields::pos2, v0);
		// self.state = cu_STATE_BOTTOM;
	}
	self.set (&qfields::state, G->TRUE_);
	// if (self.health)
	if (self->health != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.cu_th_die = cu_door_killed;
		self.set (&qfields::cu_th_die, G->cu_door_killed);
	}
	// self.blocked = cu_door_blocked;
	self.set (&qfields::blocked, G->cu_door_blocked);
	// self.use = cu_door_use;
	self.set (&qfields::use, G->cu_door_use);
	// self.touch = cu_door_touch;
	self.set (&qfields::touch, G->cu_door_touch);
	// self.cu_lock = cu_door_lock;
	self.set (&qfields::cu_lock, G->cu_door_lock);
	// if (self.spawnflags & cu_DOOR_DONT_LINK)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		self.set (&qfields::enemy, G->self);
		self.set (&qfields::owner, G->self);
		// cu_door_finalize(self.mins, self.maxs);
		qc::cu_door_finalize (self->mins, self->maxs);
		// return;  // don't want to link this door
		return;
	}
	// self.think = cu_door_link;
	self.set (&qfields::think, G->cu_door_link);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// }
}

// copper/cu_doors.qc:867
void cu_secretdoor_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_use);
	const Ent self = game::self ();
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// if (self.origin != self.oldorigin)
	if (qvne (self->origin, self->oldorigin))
	{
		// cu_secret_door_force(self);
		qc::cu_secret_door_force (G->self);
		// return;
		return;
	}
	// self.message = cu_string_null;  // no more message
	self.set (&qfields::message, G->cu_string_null);
	// cu_SUB_UseTargetsSilent();    // fire all targets / killtargets
	qc::cu_SUB_UseTargetsSilent ();
	// if (!(self.spawnflags & cu_SECRET_NO_SHOOT))
	if (!QI ((float)((int)self->spawnflags & (int)G->FL_CLIENT_)))
	{
		// self.takedamage = cu_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
	}
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// cu_secretdoor_move0();
	qc::cu_secretdoor_move0 (self);
	// }
}

// copper/cu_doors.qc:893
void cu_secret_door_force (Ent cu_door)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_door_force);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_oself = self;
	// self = cu_door;
	const SelfScope selfScope (cu_door);
	// if (self.think == cu_secretdoor_move4) // waiting in open pos, extend timer
	if (E (G->self)->think == G->cu_secretdoor_move4)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = QI (E (G->self)->ltime + E (G->self)->wait);
		game::self ().set (&qfields::nextthink, QF (t0));
		// else if (self.cu_think1 == cu_secretdoor_move5) // 2nd reverse move in progress or done
	}
	else if (E (G->self)->cu_think1 == G->cu_secretdoor_move5)
	{
		// cu_secretdoor_move2(); // restart 2nd open move
		qc::cu_secretdoor_move2 (game::self ());
		// else if (self.think == cu_secretdoor_move6 || self.origin == self.oldorigin) // 1st reverse move in progress or done
	}
	else
	{
		t0 = QI (E (G->self)->think == G->cu_secretdoor_move6);
		if (!t0)
		{
			t1 = qveq (E (G->self)->origin, E (G->self)->oldorigin);
		}
		if (QF (t0) || t1)
		{
			// cu_secretdoor_move0(); // restart 1st open move
			qc::cu_secretdoor_move0 (game::self ());
		}
		// self = cu_oself;
	}
	// }
}

// copper/cu_doors.qc:913
void cu_secretdoor_pain (Ent cu_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_pain);
	// if (cu_attacker.classname != "player") return; // no monsters opening secrets for you
	if (QI (QCPP_SNE (E (cu_attacker)->classname, qstr::player)))
	{
		return;
	}
	// cu_secretdoor_use();
	qc::cu_secretdoor_use ();
	// }
}

// copper/cu_doors.qc:921
void cu_secret_shadowmonitor_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_shadowmonitor_go);
	float cu_done = F (77383); // (read before written on a path: the VM's slot)
	float cu_opac, t0, t1;
	int cu_o;
	glm::vec3 cu_mv, cu_p;
	// entity cu_o = self.owner;
	cu_o = self->owner.ofs ();
	// self.nextthink = time + cu_min(0.05, (cu_o.nextthink - cu_o.ltime));
	F (OFS_RETURN) = qc::cu_min (0.0500000007f, E (cu_o)->nextthink - E (cu_o)->ltime);
	t1 = QF (QCPP_ADDRESS (self, fld::nextthink, 801149));
	QCPP_STOREP (QI (t1), QI (G->time + F (OFS_RETURN)));
	// if (cu_o.think == cu_secretdoor_move2 || cu_o.think == cu_secretdoor_move6)
	t0 = E (cu_o)->think == G->cu_secretdoor_move2;
	if (!QI (t0))
	{
		t1 = E (cu_o)->think == G->cu_secretdoor_move6;
	}
	if (t0 || t1)
	{
		// cu_opac = 1;
		cu_opac = 1.0f;
		// cu_done = cu_TRUE;
		cu_done = G->TRUE_;
		// else if (cu_o.think == cu_SUB_Null)
	}
	else if (E (cu_o)->think == G->cu_SUB_Null)
	{
		// cu_opac = 0;
		cu_opac = 0.0f;
		// if (cu_o.wait == -1)
		if (E (cu_o)->wait == -1.0f)
		{
			// cu_done = cu_TRUE;
			cu_done = G->TRUE_;
		}
		// else if (cu_o.think == cu_secretdoor_move4)
	}
	else if (E (cu_o)->think == G->cu_secretdoor_move4)
	{
		// cu_opac = 0;
		cu_opac = 0.0f;
		// self.nextthink += cu_o.wait;
		t0 = self->nextthink + E (cu_o)->wait;
		self.set (&qfields::nextthink, t0);
		// else
		// cu_mv = cu_o.cu_dest2 - cu_o.dest1;
	}
	else
	{
		cu_mv = E (cu_o)->cu_dest2 - E (cu_o)->dest1;
		// cu_p = cu_o.origin - cu_o.cu_dest2;
		cu_p = E (cu_o)->origin - E (cu_o)->cu_dest2;
		// cu_opac = vlen(cu_p) / vlen(cu_mv);
		t0 = qbi::vlen (cu_p);
		cu_opac = t0 / qbi::vlen (cu_mv);
		// cu_bmodel_lightstyle(cu_o, cu_opac);
	}
	qc::cu_bmodel_lightstyle (Ent (cu_o), cu_opac);
	// if (cu_done)
	if (cu_done != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.think = cu_secret_shadowmonitor_go;
	self.set (&qfields::think, G->cu_secret_shadowmonitor_go);
	// }
}

// copper/cu_doors.qc:965
void cu_secretdoor_move0 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move0);
	// self.state = cu_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// if (self.noise1 != cu_string_null)
	if (QI (QCPP_SNE (self->noise1, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	}
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// cu_SUB_CalcMove(self.dest1, self.speed, cu_secretdoor_move1);
	qc::cu_SUB_CalcMove (self, self->dest1, self->speed, G->cu_secretdoor_move1);
	// if (self.noise2 != cu_string_null)
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_doors.qc:977
void cu_secretdoor_move1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move1);
	// self.nextthink = self.ltime + 1.0;
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	// self.think = cu_secretdoor_move2;
	self.set (&qfields::think, G->cu_secretdoor_move2);
	// if (self.noise3 != cu_string_null)
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_doors.qc:986
void cu_secretdoor_move2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move2);
	// if (self.noise2 != cu_string_null)
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	}
	// cu_SUB_CalcMoveLight(self.dest1, self.cu_dest2, self.speed2, cu_secretdoor_move3, cu_FALSE);
	qc::cu_SUB_CalcMoveLight (self, self->dest1, self->cu_dest2, self->speed2, G->cu_secretdoor_move3, G->cVR_OffHand);
	// }
}

// copper/cu_doors.qc:994
void cu_secretdoor_move3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move3);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.state = cu_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// if (self.noise3 != cu_string_null)
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	}
	// if (!(self.spawnflags & cu_SECRET_OPEN_ONCE) || self.wait > 0)
	t0 = QI (!(float)((int)self->spawnflags & (int)G->TRUE_));
	if (!t0)
	{
		t1 = self->wait > 0.0f;
	}
	if (QF (t0) || t1)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = QI (self->ltime + self->wait);
		self.set (&qfields::nextthink, QF (t0));
		// self.think = cu_secretdoor_move4;
		self.set (&qfields::think, G->cu_secretdoor_move4);
		// return;
		return;
	}
	// self.think = cu_SUB_Null;
	self.set (&qfields::think, G->cu_SUB_Null);
	// }
}

// copper/cu_doors.qc:1009
void cu_secretdoor_move4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move4);
	// self.state = cu_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.noise2 != cu_string_null)
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	}
	// cu_SUB_CalcMoveLight(self.cu_dest2, self.dest1, self.speed2, cu_secretdoor_move5, cu_TRUE);
	qc::cu_SUB_CalcMoveLight (self, self->cu_dest2, self->dest1, self->speed2, G->cu_secretdoor_move5, G->TRUE_);
	// }
}

// copper/cu_doors.qc:1018
void cu_secretdoor_move5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move5);
	// self.nextthink = self.ltime + 1.0;
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	// self.think = cu_secretdoor_move6;
	self.set (&qfields::think, G->cu_secretdoor_move6);
	// if (self.noise3 != cu_string_null)
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_doors.qc:1027
void cu_secretdoor_move6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_move6);
	// if (self.noise2 != cu_string_null)
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise2, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, 1.0f, G->TRUE_);
	}
	// cu_SUB_CalcMove(self.oldorigin, self.speed, cu_secretdoor_done);
	qc::cu_SUB_CalcMove (self, self->oldorigin, self->speed, G->cu_secretdoor_done);
	// }
}

// copper/cu_doors.qc:1034
void cu_secretdoor_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secretdoor_done);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.cu_think1 = cu_SUB_Null;
	self.set (&qfields::cu_think1, G->cu_SUB_Null);
	// if (!self.targetname || self.spawnflags & cu_SECRET_YES_SHOOT)
	t0 = QI (QCPP_SNOT (self->targetname));
	if (!t0)
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (QF (t0) || t1)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.cu_th_pain = cu_secretdoor_pain;
		self.set (&qfields::cu_th_pain, G->cu_secretdoor_pain);
	}
	// if (self.noise3 != cu_string_null)
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		// sound(self, cu_CHAN_VOICE, self.noise3, 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_doors.qc:1048
void cu_secret_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_blocked);
	// if (time < self.cu_attack_finished)
	if (G->time < E (G->self)->cu_attack_finished)
	{
		// return;
		return;
	}
	// self.cu_attack_finished = time + 0.5;
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.5f);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// }
}

// copper/cu_doors.qc:1063
void cu_secret_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_touch);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// if (self.cu_attack_finished > time)
	if (self->cu_attack_finished > G->time)
	{
		// return;
		return;
	}
	// self.cu_attack_finished = time + 2;
	self.set (&qfields::cu_attack_finished, G->time + 2.0f);
	// if (self.message != cu_string_null)
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		// centerprint (other, self.message);
		qc::centerprint (G->other, self->message);
		// sound (other, cu_CHAN_BODY, self.noise4, 1, cu_ATTN_NORM);
		qc::sound (G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, self->noise4, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_doors.qc:1079
void cu_secret_door_moves (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_door_moves);
	glm::vec3 cu_firstmove, cu_secondmove, v0;
	// if (!self.dest1 && !self.cu_dest2)
	if (qvnot (self->dest1) && qvnot (self->cu_dest2))
	{
		// makevectors(self.mangle);
		bi::makevectors (self->mangle);
		// if (self.spawnflags & cu_SECRET_1ST_LEFT)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// cu_firstmove = v_right * -1;
			cu_firstmove = G->v_right * -1.0f;
			// else if (self.spawnflags & cu_SECRET_1ST_DOWN)
		}
		else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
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
		cu_firstmove = qbi::normalize (self->dest1);
		// cu_secondmove = normalize(self.cu_dest2);
		cu_secondmove = qbi::normalize (self->cu_dest2);
		// if (!self.cu_t_width)
	}
	if (!QI (self->cu_width))
	{
		// self.cu_t_width = cu_BoundsAngleSize(cu_firstmove, self.size);
		F (OFS_RETURN) = qc::cu_BoundsAngleSize (cu_firstmove, self->size);
		QSETF (self, fld::cu_t_width, 801443, F (OFS_RETURN));
	}
	// if (!self.cu_t_length)
	if (!QI (self->cu_length))
	{
		// self.cu_t_length = cu_BoundsAngleSize(cu_secondmove, self.size);
		F (OFS_RETURN) = qc::cu_BoundsAngleSize (cu_secondmove, self->size);
		QSETF (self, fld::cu_t_length, 801450, F (OFS_RETURN));
	}
	// self.dest1 = self.origin + cu_firstmove * self.cu_t_width;
	v0 = self->origin + (cu_firstmove * self->cu_width);
	self.set (&qfields::dest1, v0);
	// self.cu_dest2 = self.dest1 + cu_secondmove * self.cu_t_length;
	v0 = self->dest1 + (cu_secondmove * self->cu_length);
	self.set (&qfields::cu_dest2, v0);
	// }
}

// copper/cu_doors.qc:1111
void cu_secret_door_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_secret_door_find);
	int t0 = I (87861); // (read before written on a path: the VM's slot)
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_p, cu_p2;
	// entity cu_p = find(world, targetname, self.target);
	cu_p = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if (cu_p && cu_p.classname == "path_corner" && cu_p.target != cu_string_null)
	if (cu_p)
	{
		t0 = QI (QCPP_SEQ (E (cu_p)->classname, qstr::path_corner));
	}
	t0 = QI (QF (cu_p) && QF (t0));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (cu_p)->target, G->cu_string_null));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		// entity cu_p2 = find(world, targetname, cu_p.target);
		cu_p2 = bi::find (G->world, fld::targetname, E (cu_p)->target).ofs ();
		// if (cu_p2 && cu_p2.classname == "path_corner")
		if (cu_p2)
		{
			t0 = QI (QCPP_SEQ (E (cu_p2)->classname, qstr::path_corner));
		}
		if (QF (cu_p2) && QF (t0))
		{
			// self.dest1 = cu_p.origin - self.mins;
			self.set (&qfields::dest1, E (cu_p)->origin - self->mins);
			// self.cu_dest2 = cu_p2.origin - self.mins;
			self.set (&qfields::cu_dest2, E (cu_p2)->origin - self->mins);
			// return;
			return;
		}
		// cu_secret_door_moves();
	}
	qc::cu_secret_door_moves (self);
	// }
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
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.sounds = cu_zeroconvertdefault(self.sounds, 3);
	self.set (&qfields::sounds, qc::cu_zeroconvertdefault (self->sounds, 3.0f));
	// if (self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// self.noise1 = "doors/latch2.wav";
		self.set (&qfields::noise1, qstr::doors_latch2_wav);
		// self.noise2 = "doors/winch2.wav";
		self.set (&qfields::noise2, qstr::doors_winch2_wav);
		// self.noise3 = "doors/drclos4.wav";
		self.set (&qfields::noise3, qstr::doors_drclos4_wav);
	}
	// if (self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// self.noise1 = "doors/airdoor2.wav";
		self.set (&qfields::noise1, qstr::doors_airdoor2_wav);
		// self.noise2 = "doors/airdoor1.wav";
		self.set (&qfields::noise2, qstr::doors_airdoor1_wav);
		// self.noise3 = "doors/airdoor2.wav";
		self.set (&qfields::noise3, qstr::doors_airdoor2_wav);
	}
	// if (self.sounds == 3)
	if (self->sounds == 3.0f)
	{
		// self.noise1 = "doors/basesec2.wav";
		self.set (&qfields::noise1, qstr::doors_basesec2_wav);
		// self.noise2 = "doors/basesec1.wav";
		self.set (&qfields::noise2, qstr::doors_basesec1_wav);
		// self.noise3 = "doors/basesec2.wav";
		self.set (&qfields::noise3, qstr::doors_basesec2_wav);
	}
	// if (self.noise3 == cu_string_null)
	if (QCPP_SEQ (self->noise3, G->cu_string_null))
	{
		// self.noise3 = self.noise1;
		t1 = QCPP_ADDRESS (self, fld::noise3, 801542);
		QCPP_STOREP (t1, self->noise1);
	}
	// if (self.noise1 != cu_string_null)
	if (QI (QCPP_SNE (self->noise1, G->cu_string_null)))
	{
		// cu_precache_sound_safe (self.noise1);
		qc::cu_precache_sound_safe (self->noise1);
		// cu_precache_sound_safe (self.noise2);
		qc::cu_precache_sound_safe (self->noise2);
		// cu_precache_sound_safe (self.noise3);
		qc::cu_precache_sound_safe (self->noise3);
	}
	// if (world.worldtype == 2)
	if (E (G->world)->worldtype == 2.0f)
	{
		// cu_door_set_sound(noise4, "doors/locked5.wav");
		qc::cu_door_set_sound (self, fld::noise4, qstr::doors_locked5_wav);
		// else
		// cu_door_set_sound(noise4, "doors/locked4.wav");
	}
	else
	{
		qc::cu_door_set_sound (self, fld::noise4, qstr::doors_locked4_wav);
		// cu_precache_sound_safe (self.noise4);
	}
	qc::cu_precache_sound_safe (self->noise4);
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// self.touch = cu_secret_touch;
	self.set (&qfields::touch, G->cu_secret_touch);
	// self.blocked = cu_secret_blocked;
	self.set (&qfields::blocked, G->cu_secret_blocked);
	// if (self.speed <= 0) self.speed = 50;
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 50.0f);
	}
	// if (self.speed2 <= 0) self.speed2 = self.speed;
	if (self->speed2 <= 0.0f)
	{
		t1 = QCPP_ADDRESS (self, fld::speed2, 801598);
		QCPP_STOREP (t1, QI (self->speed));
	}
	// if (self.spawnflags & cu_SECRET_OPEN_ONCE) self.wait = -1;
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		self.set (&qfields::wait, -1.0f);
	}
	// if (!self.wait) self.wait = 5; // 5 seconds before closing
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 5.0f);
	}
	// if (self.style < 0)
	if (self->style < 0.0f)
	{
		// self.style *= -1;
		self.set (&qfields::style, self->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		t1 = QCPP_ADDRESS (self, fld::cu_customflags, 801619);
		QCPP_STOREP (t1, QI ((float)((int)self->cu_customflags | (int)G->TRUE_)));
	}
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle (self, 1.0f);
	// self.use = cu_secretdoor_use;
	self.set (&qfields::use, G->cu_secretdoor_use);
	// if ( !self.targetname || self.spawnflags & cu_SECRET_YES_SHOOT)
	t0 = QCPP_SNOT (self->targetname);
	if (!QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (t0 || QF (t1))
	{
		// if (!self.health)
		if (!QI (self->health))
		{
			// self.health = 10;
			self.set (&qfields::health, 10.0f);
		}
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.cu_th_pain = cu_secretdoor_pain;
		self.set (&qfields::cu_th_pain, G->cu_secretdoor_pain);
		// self.cu_th_die = cu_secretdoor_use;
		self.set (&qfields::cu_th_die, G->cu_secretdoor_use);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.skin = self.frame;
	self.set (&qfields::skin, self->frame);
	// if (self.target != cu_string_null)
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		// self.think = cu_secret_door_find;
		self.set (&qfields::think, G->cu_secret_door_find);
		// self.nextthink = self.ltime + 0.1;
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		// }
		return;
	}
	// cu_secret_door_moves();
	qc::cu_secret_door_moves (self);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_door_blocked ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_blocked ();
	QCPP_DONEG ();
}
void cu_door_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_hit_top ();
	QCPP_DONEG ();
}
void cu_door_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_hit_bottom ();
	QCPP_DONEG ();
}
void cu_door_go_down ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_go_down ();
	QCPP_DONEG ();
}
void cu_door_go_up ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_go_up ();
	QCPP_DONEG ();
}
void cu_door_fire ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_fire ();
	QCPP_DONEG ();
}
void cu_door_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_use ();
	QCPP_DONEG ();
}
void cu_door_trigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_trigger_touch ();
	QCPP_DONEG ();
}
void cu_door_killed ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_killed ();
	QCPP_DONEG ();
}
void cu_door_force ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_force (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_door_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_touch ();
	QCPP_DONEG ();
}
void cu_door_lock ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_lock (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_door_lock_do ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_lock_do (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_door_unlock_do ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_unlock_do (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_door_getslocked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_door_getslocked (Ent (I (OFS_PARM0)));
}
void cu_door_spawn_field ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_door_spawn_field (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void cu_door_finalize ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_finalize (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_door_can_link ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_door_can_link (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void cu_door_link ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_link ();
	QCPP_DONEG ();
}
void cu_door_key_init ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_key_init (game::self ());
	QCPP_DONEG ();
}
void cu_door_set_sound ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_set_sound (game::self (), I (OFS_PARM0), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void cu_door_sounds_init ()
{
	float* const qg = qcvm->globals;
	qc::cu_door_sounds_init (game::self ());
	QCPP_DONEG ();
}
void cu_func_door ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_door ();
	QCPP_DONEG ();
}
void cu_func_door_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_door_spawn ();
	QCPP_DONEG ();
}
void cu_secretdoor_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_use ();
	QCPP_DONEG ();
}
void cu_secret_door_force ()
{
	float* const qg = qcvm->globals;
	qc::cu_secret_door_force (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_secretdoor_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_secret_shadowmonitor_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_secret_shadowmonitor_go (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_move0 ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_move0 (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_move1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_move1 (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_move2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_move2 (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_move3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_move3 (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_move4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_move4 (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_move5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_move5 (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_move6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_move6 (game::self ());
	QCPP_DONEG ();
}
void cu_secretdoor_done ()
{
	float* const qg = qcvm->globals;
	qc::cu_secretdoor_done (game::self ());
	QCPP_DONEG ();
}
void cu_secret_blocked ()
{
	float* const qg = qcvm->globals;
	qc::cu_secret_blocked ();
	QCPP_DONEG ();
}
void cu_secret_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_secret_touch (game::self ());
	QCPP_DONEG ();
}
void cu_secret_door_moves ()
{
	float* const qg = qcvm->globals;
	qc::cu_secret_door_moves (game::self ());
	QCPP_DONEG ();
}
void cu_secret_door_find ()
{
	float* const qg = qcvm->globals;
	qc::cu_secret_door_find (game::self ());
	QCPP_DONEG ();
}
void cu_func_door_secret ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_door_secret (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
