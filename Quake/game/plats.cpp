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
namespace fld
{
constexpr int pos1_z = 532;
constexpr int pos2_z = 535;
constexpr int targetname = 91;
} // namespace fld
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
constexpr int SUB_Null = 879;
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
	int trigger = bi::spawn ().ofs ();
	Ent (trigger).set (&qfields::touch, game::Fn (fnum::plat_center_touch));
	Ent (trigger).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (trigger).set (&qfields::enemy, self);
	glm::vec3 tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	glm::vec3 tmax = self->maxs - glm::vec3 (25.0f, 25.0f, -8.0f);
	tmin.z = tmax.z - ((self->pos1.z - self->pos2.z) + 8.0f);
	if ((float)((int)self->spawnflags & (int)qk::PLAT_LOW_TRIGGER) != 0.0f)
	{
		tmax.z = tmin.z + 8.0f;
	}
	if (self->size.x <= 50.0f)
	{
		tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		tmax.x = tmin.x + 1.0f;
	}
	if (self->size.y <= 50.0f)
	{
		tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		tmax.y = tmin.y + 1.0f;
	}
	bi::setsize (Ent (trigger), tmin, tmax);
}

// plats.qc:38
void plat_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_hit_top);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
	self.set (&qfields::think, game::Fn (fnum::plat_go_down));
	self.set (&qfields::nextthink, self->ltime + 3.0f);
}

// plats.qc:46
void plat_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_hit_bottom);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// QVR: resting below till then (vr_nav_lift_rest): a monster on it (plat_center_touch) sends it up no sooner, so one
	// that rode it down steps off first (his VR note e1m1_2026-11-30_17-11-03: it went straight back up with them on it).
	// (A plat's attack_finished is free: Quake's plats never use it.)
	self.set (&qfields::attack_finished, G->time + qbi::max_ (0.0f, qvr::vr_nav_lift_rest.value));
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
			self.set (&qfields::think, game::Fn (fnum::plat_go_down));
			self.set (&qfields::nextthink, self->ltime + 0.25f);
			return;
		}
	}
	self.set (&qfields::pain_finished, 0.0f);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::plat_hit_bottom));
}

// plats.qc:59
void plat_go_up (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_go_up);
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::plat_hit_top));
}

// plats.qc:66
void plat_center_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_center_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		if (!(float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) || !qbi::cvar_hget (G->cvarh_vr_nav) ||
		    !qbi::cvar_hget (G->cvarh_vr_nav_plat_monsters))
		{
			return;
		}
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	G->self = E (G->self)->enemy;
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
		qc::plat_go_up (game::self ());
		return;
	}
	if ((E (G->self)->state == qk::STATE_TOP) && QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// delay going down (QVR: a player's stand only: a monster on it rides it down,
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 1.0f);
	}
}

// plats.qc:88
void VR_NAV_CallLift (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_CallLift);
	if (!qbi::cvar_hget (G->cvarh_vr_nav) || !qbi::cvar_hget (G->cvarh_vr_nav_plat_monsters))
	{
		return;
	}
	// if(self.state == STATE_BOTTOM)   (QVR: once it has rested below: plat_hit_bottom, vr_nav_lift_rest)
	if (self->state == qk::STATE_BOTTOM && G->time >= self->attack_finished)
	{
		qc::plat_go_up (self);
	}
}

// plats.qc:96
void plat_outside_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_outside_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	G->self = E (G->self)->enemy;
	if (E (G->self)->state == qk::STATE_TOP)
	{
		qc::plat_go_down (game::self ());
	}
}

// plats.qc:110
void plat_trigger_use (Ent self)
{
	const FnFrame frame (fnum::plat_trigger_use);
	if (self->think)
	{
		// allready activated
		return;
	}
	qc::plat_go_down (self);
}

// plats.qc:118
void plat_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_crush);
	// QVR: a monster in the way walks out of the shaft (vr_ai_props.qc); the bounce is Quake's
	qc::VR_Shaft_Blocked (G->other);
	// QVR (lifts2): a live monster in the way is sent back from, not hurt (vr_shaft_lift_wait; 0: Quake's 1 damage)
	if (!(qvr::vr_shaft_lift_wait.value > 0.0f && qvr::vr_shaft.value != 0.0f &&
	      ((int)E (G->other)->flags & (int)qk::FL_MONSTER) && E (G->other)->health > 0.0f))
	{
		qc::T_Damage (G->other, G->self, G->self, 1.0f);
	}
	if (E (G->self)->state == qk::STATE_UP)
	{
		qc::plat_go_down (game::self ());
		return;
	}
	if (E (G->self)->state == qk::STATE_DOWN)
	{
		qc::plat_go_up (game::self ());
		return;
	}
	bi::objerror (qstr::plat_crush_bad_self_state_nl);
}

// plats.qc:133
void plat_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::plat_use);
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
	if (self->state != qk::STATE_UP)
	{
		bi::objerror (qstr::plat_use_not_in_up_state);
	}
	qc::plat_go_down (self);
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
	if (!QI (self->t_length))
	{
		self.set (&qfields::t_length, 80.0f);
	}
	if (!QI (self->t_width))
	{
		self.set (&qfields::t_width, 10.0f);
	}
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 2.0f);
	}
	if (self->sounds == 1.0f)
	{
		bi::precache_sound (qstr::plats_plat1_wav);
		bi::precache_sound (qstr::plats_plat2_wav);
		self.set (&qfields::noise, qstr::plats_plat1_wav);
		self.set (&qfields::noise1, qstr::plats_plat2_wav);
	}
	if (self->sounds == 2.0f)
	{
		bi::precache_sound (qstr::plats_medplat1_wav);
		bi::precache_sound (qstr::plats_medplat2_wav);
		self.set (&qfields::noise, qstr::plats_medplat1_wav);
		self.set (&qfields::noise1, qstr::plats_medplat2_wav);
	}
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::classname, qstr::plat);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::blocked, game::Fn (fnum::plat_crush));
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 150.0f);
	}
	self.set (&qfields::pos1, self->origin);
	if (self->distance != 0.0f)
	{
		QSETF (self, fld::pos1_z, 187439, self->origin.z + self->distance);
	}
	self.set (&qfields::pos2, self->origin);
	if (self->height != 0.0f)
	{
		QSETF (self, fld::pos2_z, 187450, self->origin.z - self->height);
	}
	else
	{
		QSETF (self, fld::pos2_z, 187457, (self->origin.z - self->size.z) + 8.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::plat_trigger_use));
	// the "start moving" trigger
	qc::plat_spawn_inside_trigger (self);
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		self.set (&qfields::state, qk::STATE_UP);
		self.set (&qfields::use, game::Fn (fnum::plat_use));
		return;
	}
	bi::setorigin (self, self->pos2);
	self.set (&qfields::state, qk::STATE_BOTTOM);
}

// plats.qc:231
void train_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_blocked);
	if (G->time < E (G->self)->attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// QVR: a monster in the way walks out of the shaft (vr_ai_props.qc)
	qc::VR_Shaft_Blocked (G->other);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
}

// plats.qc:239
void train_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_use);
	if (self->think != game::Fn (fnum::func_train_find))
	{
		// already activated
		return;
	}
	qc::train_next (self);
}

// plats.qc:246
void train_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_wait);
	if (self->wait != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + self->wait);
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	}
	self.set (&qfields::think, game::Fn (fnum::train_next));
}

// plats.qc:259
void train_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::train_next);
	int targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	self.set (&qfields::target, E (targ)->target);
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::train_next_no_next_target);
	}
	if (E (targ)->wait != 0.0f)
	{
		self.set (&qfields::wait, E (targ)->wait);
	}
	else
	{
		self.set (&qfields::wait, 0.0f);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	qc::SUB_CalcMove (self, E (targ)->origin - self->mins, self->speed, game::Fn (fnum::train_wait));
}

// plats.qc:276
void func_train_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_train_find);
	int targ = bi::find (G->world, fld::targetname, self->target).ofs ();
	self.set (&qfields::target, E (targ)->target);
	bi::setorigin (self, E (targ)->origin - self->mins);
	if (QCPP_SNOT (self->targetname))
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::train_next));
	}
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
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::func_train_without_a_target);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::noise, qstr::misc_null_wav);
		bi::precache_sound (qstr::misc_null_wav);
		self.set (&qfields::noise1, qstr::misc_null_wav);
		bi::precache_sound (qstr::misc_null_wav);
	}
	if (self->sounds == 1.0f)
	{
		self.set (&qfields::noise, qstr::plats_train2_wav);
		bi::precache_sound (qstr::plats_train2_wav);
		self.set (&qfields::noise1, qstr::plats_train1_wav);
		bi::precache_sound (qstr::plats_train1_wav);
	}
	self.set (&qfields::cnt, 1.0f);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::blocked, game::Fn (fnum::train_blocked));
	self.set (&qfields::use, game::Fn (fnum::train_use));
	self.set (&qfields::classname, qstr::train);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::func_train_find));
}

/*QUAKED misc_teleporttrain (0 .5 .8) (-8 -8 -8) (8 8 8)
This is used for the final bos
*/
// plats.qc:346
void misc_teleporttrain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_teleporttrain);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::func_train_without_a_target);
	}
	self.set (&qfields::cnt, 1.0f);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::blocked, game::Fn (fnum::train_blocked));
	self.set (&qfields::use, game::Fn (fnum::train_use));
	self.set (&qfields::avelocity, glm::vec3 (100.0f, 200.0f, 300.0f));
	self.set (&qfields::noise, qstr::misc_null_wav);
	bi::precache_sound (qstr::misc_null_wav);
	self.set (&qfields::noise1, qstr::misc_null_wav);
	bi::precache_sound (qstr::misc_null_wav);
	bi::precache_model2 (qstr::progs_teleport_mdl);
	bi::setmodel (self, qstr::progs_teleport_mdl);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::func_train_find));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
