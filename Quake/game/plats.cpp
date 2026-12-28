// plats.cpp -- the game code of QuakeC's plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/plats.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/tunables/vr_tunables_nav.hpp"
#include "../vr/vr_nav.hpp"
#include "../vr/vr_navshaft.hpp"
#include "../vr/tunables/vr_tunables_misc_s.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1_z = 532;
constexpr int pos2_z = 535;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int plat_spawn_inside_trigger = 2459;
constexpr int plat_hit_top = 2460;
constexpr int plat_hit_bottom = 2461;
constexpr int plat_go_down = 2462;
constexpr int plat_go_up = 2463;
constexpr int plat_center_touch = 2464;
constexpr int VR_NAV_CallLift = 2465;
constexpr int plat_outside_touch = 2466;
constexpr int plat_trigger_use = 2467;
constexpr int plat_crush = 2468;
constexpr int plat_use = 2469;
constexpr int func_plat = 2470;
constexpr int train_blocked = 2471;
constexpr int train_use = 2472;
constexpr int train_wait = 2473;
constexpr int train_next = 2474;
constexpr int func_train_find = 2475;
constexpr int func_train = 2476;
constexpr int misc_teleporttrain = 2477;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm func_train_without_a_target {56766}; // "func_train without a target"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm plat {56292}; // "plat"
constexpr game::StrImm plat_crush_bad_self_state_nl {56759}; // "plat_crush: bad self.state\n"
constexpr game::StrImm plat_use_not_in_up_state {56760}; // "plat_use: not in up state"
constexpr game::StrImm plats_medplat1_wav {56763}; // "plats/medplat1.wav"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm plats_plat1_wav {56761}; // "plats/plat1.wav"
constexpr game::StrImm plats_plat2_wav {56762}; // "plats/plat2.wav"
constexpr game::StrImm plats_train1_wav {56768}; // "plats/train1.wav"
constexpr game::StrImm plats_train2_wav {56767}; // "plats/train2.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_teleport_mdl {56773}; // "progs/teleport.mdl"
constexpr game::StrImm train {56769}; // "train"
constexpr game::StrImm train_next_no_next_target {56765}; // "train_next: no next target"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// plats.qc:4
void plat_spawn_inside_trigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_spawn_inside_trigger);
	int trigger;
	glm::vec3 tmin, tmax;
	// trigger = spawn();
	trigger = bi::spawn ().ofs ();
	// trigger.touch = plat_center_touch;
	Ent (trigger).set (&qfields::touch, G->plat_center_touch);
	// trigger.movetype = MOVETYPE_NONE;
	Ent (trigger).set (&qfields::movetype, 0.0f);
	// trigger.solid = SOLID_TRIGGER;
	Ent (trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	// trigger.enemy = self;
	Ent (trigger).set (&qfields::enemy, self);
	// tmin = self.mins + '25 25 0';
	tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	// tmax = self.maxs - '25 25 -8';
	tmax = self->maxs - glm::vec3 (25.0f, 25.0f, -8.0f);
	// tmin_z = tmax_z - (self.pos1_z - self.pos2_z + 8);
	tmin.z = tmax.z - ((self->pos1.z - self->pos2.z) + 8.0f);
	// if(self.spawnflags & PLAT_LOW_TRIGGER)
	if ((float)((int)self->spawnflags & (int)qk::PLAT_LOW_TRIGGER) != 0.0f)
	{
		// tmax_z = tmin_z + 8;
		tmax.z = tmin.z + 8.0f;
	}
	// if(self.size_x <= 50)
	if (self->size.x <= 50.0f)
	{
		// tmin_x = (self.mins_x + self.maxs_x) / 2;
		tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		// tmax_x = tmin_x + 1;
		tmax.x = tmin.x + 1.0f;
	}
	// if(self.size_y <= 50)
	if (self->size.y <= 50.0f)
	{
		// tmin_y = (self.mins_y + self.maxs_y) / 2;
		tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		// tmax_y = tmin_y + 1;
		tmax.y = tmin.y + 1.0f;
	}
	// setsize(trigger, tmin, tmax);
	bi::setsize (Ent (trigger), tmin, tmax);
	// };
}

// plats.qc:38
void plat_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_hit_top);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// self.think = plat_go_down;
	self.set (&qfields::think, G->plat_go_down);
	// self.nextthink = self.ltime + 3;
	self.set (&qfields::nextthink, self->ltime + 3.0f);
	// };
}

// plats.qc:46
void plat_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_hit_bottom);
	// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// QVR: resting below till then (vr_nav_lift_rest): a monster on it (plat_center_touch) sends it up no sooner, so one
	// that rode it down steps off first (his VR note e1m1_2026-11-30_17-11-03: it went straight back up with them on it).
	// (A plat's attack_finished is free: Quake's plats never use it.)
	self.set (&qfields::attack_finished, G->time + qbi::max_ (0.0f, qvr::vr_nav_lift_rest.value));
	// };
}

// plats.qc:52
void plat_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_go_down);
	// QVR (lifts2; his flat session 2026-12-01: monsters under a lift he stood on were hurt as it came down): a lift at
	// rest about to come down waits while a monster stands under it, which is sent out of the shaft as one that blocked
	// it (VR_Shaft_Blocked), at most vr_shaft_lift_wait seconds (the time it gave up by kept in the plat's unused
	// pain_finished), then comes down as Quake's (plat_crush sends it back, now without hurting a monster).
	if (qvr::vr_shaft_lift_wait.value > 0.0f && self->velocity == glm::vec3 (0.0f))
	{
		edict_t* under = qvr::navshaft::monsterUnder (PROG_TO_EDICT (self.ofs ()));
		if (under && self->pain_finished <= 0.0f)
		{
			self.set (&qfields::pain_finished, G->time + qvr::vr_shaft_lift_wait.value);
		}
		if (under && G->time < self->pain_finished)
		{
			qc::VR_Shaft_Blocked (Ent (EDICT_TO_PROG (under)));
			self.set (&qfields::think, G->plat_go_down);
			self.set (&qfields::nextthink, self->ltime + 0.25f);
			return;
		}
	}
	self.set (&qfields::pain_finished, 0.0f);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos2, self.speed, plat_hit_bottom);
	qc::SUB_CalcMove (self, self->pos2, self->speed, G->plat_hit_bottom);
	// };
}

// plats.qc:59
void plat_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_go_up);
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// self.state = STATE_UP;
	self.set (&qfields::state, qk::STATE_UP);
	// SUB_CalcMove (self.pos1, self.speed, plat_hit_top);
	qc::SUB_CalcMove (self, self->pos1, self->speed, G->plat_hit_top);
	// };
}

// plats.qc:66
void plat_center_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_center_touch);
	float t1 = F (80749); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// if(!(other.flags & FL_MONSTER) || !cvar_hget(cvarh_vr_nav) || !cvar_hget(cvarh_vr_nav_plat_monsters))
		t0 = QI (!(float)((int)E (G->other)->flags & (int)qk::FL_MONSTER));
		if (!t0)
		{
			t1 = !qbi::cvar_hget (G->cvarh_vr_nav);
		}
		t0 = QI (QF (t0) || t1);
		if (!t0)
		{
			t1 = !qbi::cvar_hget (G->cvarh_vr_nav_plat_monsters);
		}
		if (QF (t0) || t1)
		{
			// return;
			return;
		}
		// if(other.health <= 0)
	}
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// self = self.enemy;
	G->self = E (G->self)->enemy;
	// if(self.state == STATE_BOTTOM)
	if (E (G->self)->state == qk::STATE_BOTTOM)
	{
		// QVR: a monster only when its path means to ride it up from here (not one that rode it down and stays on it,
		// fighting: qvr::nav::wantsRide), and once the plat has rested below (plat_hit_bottom: vr_nav_lift_rest, so a
		// rider steps off before another boarding sends it up); a player at once.
		if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)) &&
		    (G->time < E (G->self)->attack_finished ||
		     !qvr::nav::wantsRide (PROG_TO_EDICT (G->other.ofs ()), PROG_TO_EDICT (G->self.ofs ()))))
		{
			return;
		}
		// plat_go_up();
		qc::plat_go_up (game::self ());
		// };
		return;
	}
	// else if(self.state == STATE_TOP && other.classname == "player")
	t0 = QI (E (G->self)->state == qk::STATE_TOP);
	if (t0)
	{
		t1 = QCPP_SEQ (E (G->other)->classname, qstr::player);
	}
	if (QF (t0) && t1)
	{
		// self.nextthink = self.ltime + 1;    // delay going down (QVR: a player's stand only: a monster on it rides it down,
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 1.0f);
	}
	// };
}

// plats.qc:88
void VR_NAV_CallLift (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_CallLift);
	// if(!cvar_hget(cvarh_vr_nav) || !cvar_hget(cvarh_vr_nav_plat_monsters))
	if (!qbi::cvar_hget (G->cvarh_vr_nav) || !qbi::cvar_hget (G->cvarh_vr_nav_plat_monsters))
	{
		// return;
		return;
	}
	// if(self.state == STATE_BOTTOM)   (QVR: once it has rested below: plat_hit_bottom, vr_nav_lift_rest)
	if (self->state == qk::STATE_BOTTOM && G->time >= self->attack_finished)
	{
		// plat_go_up();
		qc::plat_go_up (self);
	}
	// };
}

// plats.qc:96
void plat_outside_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_outside_touch);
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// self = self.enemy;
	G->self = E (G->self)->enemy;
	// if(self.state == STATE_TOP)
	if (E (G->self)->state == qk::STATE_TOP)
	{
		// plat_go_down();
		qc::plat_go_down (game::self ());
	}
	// };
}

// plats.qc:110
void plat_trigger_use (Ent self)
{
	const FnFrame frame (fnum::plat_trigger_use);
	// if(self.think)
	if (self->think)
	{
		// return;        // allready activated
		return;
	}
	// plat_go_down();
	qc::plat_go_down (self);
	// };
}

// plats.qc:118
void plat_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_crush);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Quake's
	qc::VR_Shaft_Blocked (G->other);
	// T_Damage(other, self, self, 1);
	// QVR (lifts2): a live monster in the way is sent back from, not hurt (vr_shaft_lift_wait; 0: Quake's 1 damage)
	if (!(qvr::vr_shaft_lift_wait.value > 0.0f && qvr::vr_shaft.value != 0.0f &&
	      ((int)E (G->other)->flags & (int)qk::FL_MONSTER) && E (G->other)->health > 0.0f))
	{
		qc::T_Damage (G->other, G->self, G->self, 1.0f);
	}
	// if(self.state == STATE_UP)
	if (E (G->self)->state == qk::STATE_UP)
	{
		// plat_go_down();
		qc::plat_go_down (game::self ());
		// };
		return;
	}
	// else if(self.state == STATE_DOWN)
	if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// plat_go_up();
		qc::plat_go_up (game::self ());
		// };
		return;
	}
	// objerror ("plat_crush: bad self.state\n");
	bi::objerror (qstr::plat_crush_bad_self_state_nl);
	// };
}

// plats.qc:133
void plat_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_use);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// if(self.state != STATE_UP)
	if (self->state != qk::STATE_UP)
	{
		// objerror ("plat_use: not in up state");
		bi::objerror (qstr::plat_use_not_in_up_state);
	}
	// plat_go_down();
	qc::plat_go_down (self);
	// };
}

/*QUAKED func_plat (0 .5 .8) ? PLAT_LOW_TRIGGER
speed    default 150

Plats are always drawn in the extended position, so they will light correctly.

If the plat is the target of another trigger or button, it will start out disabled in the extended position until it is triggered, when it will lower and become a normal plat.

If the "height" key is set, that will determine the amount the plat moves, instead of being implicitly determined by the model's height.
Set "sounds" to one of the following:
1) base fast
2) chain slow
*/
// plats.qc:155
void func_plat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_plat);
	float t0;
	// if(!self.t_length)
	if (!QI (self->t_length))
	{
		// self.t_length = 80;
		self.set (&qfields::t_length, 80.0f);
	}
	// if(!self.t_width)
	if (!QI (self->t_width))
	{
		// self.t_width = 10;
		self.set (&qfields::t_width, 10.0f);
	}
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// self.sounds = 2;
		self.set (&qfields::sounds, 2.0f);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("plats/plat1.wav");
		bi::precache_sound (qstr::plats_plat1_wav);
		// precache_sound("plats/plat2.wav");
		bi::precache_sound (qstr::plats_plat2_wav);
		// self.noise = "plats/plat1.wav";
		self.set (&qfields::noise, qstr::plats_plat1_wav);
		// self.noise1 = "plats/plat2.wav";
		self.set (&qfields::noise1, qstr::plats_plat2_wav);
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("plats/medplat1.wav");
		bi::precache_sound (qstr::plats_medplat1_wav);
		// precache_sound("plats/medplat2.wav");
		bi::precache_sound (qstr::plats_medplat2_wav);
		// self.noise = "plats/medplat1.wav";
		self.set (&qfields::noise, qstr::plats_medplat1_wav);
		// self.noise1 = "plats/medplat2.wav";
		self.set (&qfields::noise1, qstr::plats_medplat2_wav);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.classname = "plat";
	self.set (&qfields::classname, qstr::plat);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, qk::SOLID_BSP);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// self.blocked = plat_crush;
	self.set (&qfields::blocked, G->plat_crush);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 150;
		self.set (&qfields::speed, 150.0f);
	}
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// if(self.distance)
	if (self->distance != 0.0f)
	{
		// self.pos1_z = self.origin_z + self.distance;
		t0 = self->origin.z + self->distance;
		QSETF (self, fld::pos1_z, 187439, t0);
	}
	// self.pos2 = self.origin;
	self.set (&qfields::pos2, self->origin);
	// if(self.height)
	if (self->height != 0.0f)
	{
		// self.pos2_z = self.origin_z - self.height;
		t0 = self->origin.z - self->height;
		QSETF (self, fld::pos2_z, 187450, t0);
		// else
		// self.pos2_z = self.origin_z - self.size_z + 8;
	}
	else
	{
		t0 = (self->origin.z - self->size.z) + 8.0f;
		QSETF (self, fld::pos2_z, 187457, t0);
		// self.use = plat_trigger_use;
	}
	self.set (&qfields::use, G->plat_trigger_use);
	// plat_spawn_inside_trigger();    // the "start moving" trigger
	qc::plat_spawn_inside_trigger (self);
	// if(self.targetname != NULLSTR)
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		// self.state = STATE_UP;
		self.set (&qfields::state, qk::STATE_UP);
		// self.use = plat_use;
		self.set (&qfields::use, G->plat_use);
		// };
		return;
	}
	// setorigin(self, self.pos2);
	bi::setorigin (self, self->pos2);
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// };
}

// plats.qc:231
void train_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_blocked);
	// if(time < self.attack_finished)
	if (G->time < E (G->self)->attack_finished)
	{
		// return;
		return;
	}
	// self.attack_finished = time + 0.5;
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// VR_Shaft_Blocked(other); // QVR: a monster in the way walks out of the shaft (vr_ai_props.qc)
	qc::VR_Shaft_Blocked (G->other);
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
	// };
}

// plats.qc:239
void train_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_use);
	// if(self.think != func_train_find)
	if (self->think != G->func_train_find)
	{
		// return;        // already activated
		return;
	}
	// train_next();
	qc::train_next (self);
	// };
}

// plats.qc:246
void train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_wait);
	float t0;
	// if(self.wait)
	if (self->wait != 0.0f)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
		// else
		// self.nextthink = self.ltime + 0.1;
	}
	else
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		// self.think = train_next;
	}
	self.set (&qfields::think, G->train_next);
	// };
}

// plats.qc:259
void train_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_next);
	int targ;
	// targ = find(world, targetname, self.target);
	targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	// self.target = targ.target;
	self.set (&qfields::target, E (targ)->target);
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror ("train_next: no next target");
		bi::objerror (qstr::train_next_no_next_target);
	}
	// if(targ.wait)
	if (E (targ)->wait != 0.0f)
	{
		// self.wait = targ.wait;
		self.set (&qfields::wait, E (targ)->wait);
		// else
		// self.wait = 0;
	}
	else
	{
		self.set (&qfields::wait, 0.0f);
		// sound(self, CHAN_VOICE, self.noise1, 1, ATTN_NORM);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// SUB_CalcMove (targ.origin - self.mins, self.speed, train_wait);
	qc::SUB_CalcMove (self, E (targ)->origin - self->mins, self->speed, G->train_wait);
	// };
}

// plats.qc:276
void func_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_train_find);
	int targ;
	// targ = find(world, targetname, self.target);
	targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	// self.target = targ.target;
	self.set (&qfields::target, E (targ)->target);
	// setorigin(self, targ.origin - self.mins);
	bi::setorigin (self, E (targ)->origin - self->mins);
	// if(!self.targetname)
	if (QCPP_SNOT (self->targetname))
	{
		// self.nextthink = self.ltime + 0.1;
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		// self.think = train_next;
		self.set (&qfields::think, G->train_next);
	}
	// };
}

/*QUAKED func_train (0 .5 .8) ?
Trains are moving platforms that players can ride.
The targets origin specifies the min point of the train at each corner.
The train spawns at the first target it is pointing at.
If the train is the target of a button or trigger, it will not begin moving until activated.
speed    default 100
dmg        default    2
sounds
1) ratchet metal

*/
// plats.qc:301
void func_train (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_train);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror ("func_train without a target");
		bi::objerror (qstr::func_train_without_a_target);
	}
	// if(!self.dmg)
	if (!QI (self->dmg))
	{
		// self.dmg = 2;
		self.set (&qfields::dmg, 2.0f);
	}
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// self.noise = ("misc/null.wav");
		self.set (&qfields::noise, qstr::misc_null_wav);
		// precache_sound("misc/null.wav");
		bi::precache_sound (qstr::misc_null_wav);
		// self.noise1 = ("misc/null.wav");
		self.set (&qfields::noise1, qstr::misc_null_wav);
		// precache_sound("misc/null.wav");
		bi::precache_sound (qstr::misc_null_wav);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// self.noise = ("plats/train2.wav");
		self.set (&qfields::noise, qstr::plats_train2_wav);
		// precache_sound("plats/train2.wav");
		bi::precache_sound (qstr::plats_train2_wav);
		// self.noise1 = ("plats/train1.wav");
		self.set (&qfields::noise1, qstr::plats_train1_wav);
		// precache_sound("plats/train1.wav");
		bi::precache_sound (qstr::plats_train1_wav);
	}
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, qk::SOLID_BSP);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// self.blocked = train_blocked;
	self.set (&qfields::blocked, G->train_blocked);
	// self.use = train_use;
	self.set (&qfields::use, G->train_use);
	// self.classname = "train";
	self.set (&qfields::classname, qstr::train);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setsize(self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// self.think = func_train_find;
	self.set (&qfields::think, G->func_train_find);
	// };
}

/*QUAKED misc_teleporttrain (0 .5 .8) (-8 -8 -8) (8 8 8)
This is used for the final bos
*/
// plats.qc:346
void misc_teleporttrain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_teleporttrain);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror ("func_train without a target");
		bi::objerror (qstr::func_train_without_a_target);
	}
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// self.blocked = train_blocked;
	self.set (&qfields::blocked, G->train_blocked);
	// self.use = train_use;
	self.set (&qfields::use, G->train_use);
	// self.avelocity = '100 200 300';
	self.set (&qfields::avelocity, glm::vec3 (100.0f, 200.0f, 300.0f));
	// self.noise = ("misc/null.wav");
	self.set (&qfields::noise, qstr::misc_null_wav);
	// precache_sound("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// self.noise1 = ("misc/null.wav");
	self.set (&qfields::noise1, qstr::misc_null_wav);
	// precache_sound("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// precache_model2("progs/teleport.mdl");
	bi::precache_model2 (qstr::progs_teleport_mdl);
	// setmodel(self, "progs/teleport.mdl");
	bi::setmodel (self, qstr::progs_teleport_mdl);
	// setsize(self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// self.think = func_train_find;
	self.set (&qfields::think, G->func_train_find);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void plat_spawn_inside_trigger ()
{
	float* const qg = qcvm->globals;
	qc::plat_spawn_inside_trigger (game::self ());
	QCPP_DONEG ();
}
void plat_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::plat_hit_top (game::self ());
	QCPP_DONEG ();
}
void plat_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::plat_hit_bottom (game::self ());
	QCPP_DONEG ();
}
void plat_go_down ()
{
	float* const qg = qcvm->globals;
	qc::plat_go_down (game::self ());
	QCPP_DONEG ();
}
void plat_go_up ()
{
	float* const qg = qcvm->globals;
	qc::plat_go_up (game::self ());
	QCPP_DONEG ();
}
void plat_center_touch ()
{
	float* const qg = qcvm->globals;
	qc::plat_center_touch ();
	QCPP_DONEG ();
}
void VR_NAV_CallLift ()
{
	float* const qg = qcvm->globals;
	qc::VR_NAV_CallLift (game::self ());
	QCPP_DONEG ();
}
void plat_outside_touch ()
{
	float* const qg = qcvm->globals;
	qc::plat_outside_touch ();
	QCPP_DONEG ();
}
void plat_trigger_use ()
{
	float* const qg = qcvm->globals;
	qc::plat_trigger_use (game::self ());
	QCPP_DONEG ();
}
void plat_crush ()
{
	float* const qg = qcvm->globals;
	qc::plat_crush ();
	QCPP_DONEG ();
}
void plat_use ()
{
	float* const qg = qcvm->globals;
	qc::plat_use (game::self ());
	QCPP_DONEG ();
}
void func_plat ()
{
	float* const qg = qcvm->globals;
	qc::func_plat (game::self ());
	QCPP_DONEG ();
}
void train_blocked ()
{
	float* const qg = qcvm->globals;
	qc::train_blocked ();
	QCPP_DONEG ();
}
void train_use ()
{
	float* const qg = qcvm->globals;
	qc::train_use (game::self ());
	QCPP_DONEG ();
}
void train_wait ()
{
	float* const qg = qcvm->globals;
	qc::train_wait (game::self ());
	QCPP_DONEG ();
}
void train_next ()
{
	float* const qg = qcvm->globals;
	qc::train_next (game::self ());
	QCPP_DONEG ();
}
void func_train_find ()
{
	float* const qg = qcvm->globals;
	qc::func_train_find (game::self ());
	QCPP_DONEG ();
}
void func_train ()
{
	float* const qg = qcvm->globals;
	qc::func_train (game::self ());
	QCPP_DONEG ();
}
void misc_teleporttrain ()
{
	float* const qg = qcvm->globals;
	qc::misc_teleporttrain (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
