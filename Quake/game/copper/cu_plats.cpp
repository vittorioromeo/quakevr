// cu_plats.cpp -- the game code of QuakeC's copper/cu_plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "gview/copper/cu_plats.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target4 = 4277;
constexpr int cu_target3 = 4276;
constexpr int classname = 28;
constexpr int height = 536;
constexpr int pos2_z = 535;
constexpr int pos1_z = 532;
constexpr int dest_x = 502;
constexpr int dest_y = 503;
constexpr int dest_z = 504;
constexpr int cu_oldenemy = 4289;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_plat_try_find_trigger = 22515;
constexpr int cu_plat_spawn_inside_trigger = 22516;
constexpr int cu_plat_hit_top = 22517;
constexpr int cu_plat_hit_bottom = 22518;
constexpr int cu_plat_go_down = 22519;
constexpr int cu_plat_go_up = 22520;
constexpr int cu_plat_can_go = 22521;
constexpr int cu_plat_check_other_clients = 22522;
constexpr int cu_plat_center_touch = 22523;
constexpr int cu_plat_trigger_use = 22524;
constexpr int cu_plat_crush = 22525;
constexpr int cu_plat_force = 22526;
constexpr int cu_plat_use = 22527;
constexpr int cu_plat_lock = 22528;
constexpr int cu_plat_finalize = 22529;
constexpr int cu_func_plat = 22530;
constexpr int cu_train_sounds = 22531;
constexpr int cu_flytrain_ghost_die = 22532;
constexpr int cu_flytrain_ghost_resume = 22533;
constexpr int cu_flytrain_ghost_blocked = 22534;
constexpr int cu_flytrain_blocked = 22535;
constexpr int cu_flytrain_killed = 22536;
constexpr int cu_flytrain_think = 22537;
constexpr int cu_flytrain_init = 22538;
constexpr int cu_flytrain_setup = 22539;
constexpr int cu_func_flytrain = 22540;
constexpr int cu_func_flytrain_point = 22541;
constexpr int cu_train_blocked = 22542;
constexpr int cu_train_killed = 22543;
constexpr int cu_train_lock = 22544;
constexpr int cu_train_off = 22545;
constexpr int cu_train_on = 22546;
constexpr int cu_train_use = 22547;
constexpr int cu_train_wait = 22548;
constexpr int cu_train_next = 22549;
constexpr int cu_func_train_find = 22550;
constexpr int cu_func_train_setup = 22551;
constexpr int cu_func_train = 22552;
constexpr int cu_func_train_point = 22553;
constexpr int cu_func_bobbing_blocked = 22554;
constexpr int cu_func_bobbing_use = 22555;
constexpr int cu_func_bobbing_pos = 22556;
constexpr int cu_func_bobbing_think = 22557;
constexpr int cu_func_bobbing = 22558;
constexpr int cu_func_bobbing_spawn = 22559;
constexpr int cu_func_bobbing_point = 22560;
constexpr int cu_teleball_init = 22561;
constexpr int cu_misc_teleporttrain = 22562;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flytrain_without_a_target_at {75983}; // "flytrain without a target at "
constexpr game::StrImm func_flytrain {75987}; // "func_flytrain"
constexpr game::StrImm func_flytrain_ghost {75985}; // "func_flytrain_ghost"
constexpr game::StrImm func_plat_had_0_height_are {75982}; // "........ func_plat had 0 height - are you using lip corre..."
constexpr game::StrImm func_train_without_a_target {56766}; // "func_train without a target"
constexpr game::StrImm in_flytrain_nl {75986}; // "in flytrain\n"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm overriding_plat_trigger_nl {75980}; // "overriding plat trigger\n"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm plat_crush_bad_self_state_nl {56759}; // "plat_crush: bad self.state\n"
constexpr game::StrImm plat_targets_a_non_trigger_nl {75978}; // "plat targets a non-trigger\n"
constexpr game::StrImm plat_trigger_found {75979}; // "plat trigger found, "
constexpr game::StrImm plat_use_not_in_up_state {75981}; // "plat_use: not in up state\n"
constexpr game::StrImm plat_with_unmatched_target_nl {75976}; // "plat with unmatched target\n"
constexpr game::StrImm plats_medplat1_wav {56763}; // "plats/medplat1.wav"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm plats_plat1_wav {56761}; // "plats/plat1.wav"
constexpr game::StrImm plats_plat2_wav {56762}; // "plats/plat2.wav"
constexpr game::StrImm plats_train1_wav {56768}; // "plats/train1.wav"
constexpr game::StrImm plats_train2_wav {56767}; // "plats/train2.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_teleport_mdl {56773}; // "progs/teleport.mdl"
constexpr game::StrImm train {56769}; // "train"
constexpr game::StrImm train_next_no_next_target_after {75989}; // "train_next: no next target after curve point\n"
constexpr game::StrImm train_next_no_next_target_nl {75988}; // "train_next: no next target\n"
constexpr game::StrImm trigger_multiple {55123}; // "trigger_multiple"
constexpr game::StrImm trigger_multiple_box {75977}; // "trigger_multiple_box"
constexpr game::StrImm trigger_once {55124}; // "trigger_once"
constexpr game::StrImm will_hover_in_place_nl {75984}; // " will hover in place\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_plats.qc:16
float cu_plat_try_find_trigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_try_find_trigger);
	int cu_t = bi::find (G->world, fld::targetname, self->target).ofs ();
	if (!cu_t)
	{
		bi::dprint (qstr::plat_with_unmatched_target_nl);
		return 0.0f;
	}
	if (QCPP_SNE (E (cu_t)->classname, qstr::trigger_once) && QCPP_SNE (E (cu_t)->classname, qstr::trigger_multiple) &&
	    QCPP_SNE (E (cu_t)->classname, qstr::trigger_multiple_box))
	{
		bi::dprint (qstr::plat_targets_a_non_trigger_nl);
		return 0.0f;
	}
	qc::cu_dprint3 (qstr::plat_trigger_found, E (cu_t)->classname, qstr::nl);
	Ent (cu_t).set (&qfields::touch, game::Fn (fnum::cu_plat_center_touch));
	Ent (cu_t).set (&qfields::think, game::Fn (fnum::cu_SUB_Null));
	Ent (cu_t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (cu_t).set (&qfields::enemy, self);
	self.set (&qfields::cu_trigger_field, Ent (cu_t));
	self.set (&qfields::target, qstr::empty);
	self.set (&qfields::think, game::Fn (fnum::cu_SUB_Null));
	return 1.0f;
}

// copper/cu_plats.qc:44
void cu_plat_spawn_inside_trigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_spawn_inside_trigger);
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		bi::dprint (qstr::overriding_plat_trigger_nl);
		if (qc::cu_plat_try_find_trigger (self) != 0.0f)
		{
			return;
		}
	}
	int cu_t = bi::spawn ().ofs ();
	float t90 = qc::cu_max (self->pos1.z, self->pos2.z);
	float cu_high = t90 + self->maxs.z;
	float t91 = qc::cu_min (self->pos1.z, self->pos2.z);
	float cu_low = t91 + self->maxs.z;
	glm::vec3 cu_tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	glm::vec3 cu_tmax = self->maxs - glm::vec3 (25.0f, 25.0f, 0.0f);
	if (self->size.x <= 50.0f)
	{
		cu_tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		cu_tmax.x = cu_tmin.x + 1.0f;
	}
	if (self->size.y <= 50.0f)
	{
		cu_tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		cu_tmax.y = cu_tmin.y + 1.0f;
	}
	cu_tmin.z = cu_low;
	if ((float)((int)self->spawnflags & (int)qk::PLAT_LOW_TRIGGER) != 0.0f)
	{
		cu_tmax.z = cu_low + 8.0f;
	}
	else
	{
		cu_tmax.z = cu_high + 8.0f;
	}
	Ent (cu_t).set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (Ent (cu_t), cu_tmin, cu_tmax);
	Ent (cu_t).set (&qfields::touch, game::Fn (fnum::cu_plat_center_touch));
	Ent (cu_t).set (&qfields::think, game::Fn (fnum::cu_SUB_Null));
	Ent (cu_t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (cu_t).set (&qfields::enemy, self);
	self.set (&qfields::cu_trigger_field, Ent (cu_t));
}

// copper/cu_plats.qc:95
void cu_plat_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_hit_top);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
	self.set (&qfields::think, game::Fn (fnum::cu_plat_go_down));
	self.set (&qfields::nextthink, self->ltime + self->wait);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
}

// copper/cu_plats.qc:104
void cu_plat_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_hit_bottom);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
}

// copper/cu_plats.qc:111
void cu_plat_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_go_down);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::cu_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::cu_plat_hit_bottom));
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
}

// copper/cu_plats.qc:119
void cu_plat_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_go_up);
	const Ent self = game::self ();
	qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::cu_SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::cu_plat_hit_top));
	qc::cu_SUB_UseTargetsAlt (fld::target);
}

// copper/cu_plats.qc:137
float cu_plat_can_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_can_go);
	const Ent self = game::self ();
	if (!QI (G->coop))
	{
		return 1.0f;
	}
	if (G->time < self->cu_attack_finished)
	{
		return 0.0f;
	}
	if (self->cu_attack_finished > 0.0f)
	{
		self.set (&qfields::cu_attack_finished, 0.0f);
		return 1.0f;
	}
	if (qc::cu_plat_check_other_clients () != 0.0f)
	{
		qc::sound (self->enemy, qk::CHAN_VOICE, game::Str (QI (E (self->enemy)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		self.set (&qfields::cu_attack_finished, G->time + 1.20000005f);
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_plats.qc:162
float cu_plat_check_other_clients ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_check_other_clients);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_cl = 0.0f;
	int cu_pl = G->world.ofs ();
	while (frame.turn () && (cu_cl < G->cu_clients))
	{
		cu_pl = bi::find (Ent (cu_pl), fld::classname, qstr::player).ofs ();
		if (!cu_pl)
		{
			return 0.0f;
		}
		// players can't block themselves
		bool t0 = cu_pl != G->self.ofs ();
		if (t0)
		{
			// within 192u
			t1 = qbi::vlen (E (G->other)->origin - E (cu_pl)->origin) < 192.0f;
		}
		t0 = t0 && t1;
		if (t0)
		{
			// not already aboard
			t1 = !qc::cu_EntitiesTouching (Ent (cu_pl), G->self);
		}
		t0 = t0 && t1;
		if (t0)
		{
			// not moving away
			t1 = qdot (qbi::normalize (E (G->other)->origin - E (cu_pl)->origin), E (cu_pl)->velocity) > -100.0f;
		}
		if (t0 && t1)
		{
			int cu_oself = G->self.ofs ();
			G->self = G->other;
			// visible to the first player
			if (qc::cu_visible (game::self (), Ent (cu_pl)) != 0.0f)
			{
				G->self = Ent (cu_oself);
				return 1.0f;
			}
			G->self = Ent (cu_oself);
		}
		cu_cl = cu_cl + 1.0f;
	}
	return 0.0f;
}

// copper/cu_plats.qc:192
void cu_plat_center_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_center_touch);
	const Ent self = game::self ();
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if (E (self->enemy)->state == qk::STATE_BOTTOM)
	{
		if (!(qc::cu_plat_can_go () != 0.0f))
		{
			return;
		}
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_plat_go_up), self->enemy);
		return;
	}
	if (E (self->enemy)->state == qk::STATE_TOP)
	{
		// delay going down
		float t0 = self->enemy.bits ();
		float t90 = qc::cu_max (E (self->enemy)->nextthink, E (self->enemy)->ltime + 1.0f);
		Ent (QI (t0)).set (&qfields::nextthink, t90);
	}
}

// copper/cu_plats.qc:215
void cu_plat_trigger_use ()
{
	const FnFrame frame (fnum::cu_plat_trigger_use);
	const Ent self = game::self ();
	if (self->think)
	{
		// already activated
		return;
	}
	qc::cu_plat_go_down ();
}

// copper/cu_plats.qc:223
void cu_plat_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_crush);
	// QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked (G->other);
	if (E (G->self)->dmg != 0.0f)
	{
		qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::cu_DMGTYPE_CRUSH);
	}
	if (E (G->self)->state == qk::STATE_UP)
	{
		qc::cu_plat_go_down ();
		return;
	}
	if (E (G->self)->state == qk::STATE_DOWN)
	{
		qc::cu_plat_go_up ();
		return;
	}
	bi::dprint (qstr::plat_crush_bad_self_state_nl);
}

// copper/cu_plats.qc:238
void cu_plat_force (Ent cu_p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_force);
	if ((float)((int)E (cu_p)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (E (cu_p)->state == qk::STATE_TOP || E (cu_p)->state == qk::STATE_UP)
	{
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_plat_go_down), cu_p);
		return;
	}
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_plat_go_up), cu_p);
}

// copper/cu_plats.qc:247
void cu_plat_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_use);
	const Ent self = game::self ();
	self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
	if (self->state != qk::STATE_UP)
	{
		bi::dprint (qstr::plat_use_not_in_up_state);
	}
	qc::cu_plat_go_down ();
}

// copper/cu_plats.qc:255
void cu_plat_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_lock);
	if (cu_unlock != 0.0f)
	{
		self->cu_trigger_field.set (&qfields::touch, game::Fn (fnum::cu_plat_center_touch));
		if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
		{
			self.set (&qfields::use, game::Fn (fnum::cu_plat_use));
		}
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, qk::cu_CFL_LOCKED));
		return;
	}
	self->cu_trigger_field.set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_LOCKED));
}

// copper/cu_plats.qc:272
void cu_plat_finalize (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_finalize);
	// the "start moving" trigger
	qc::cu_plat_spawn_inside_trigger (self);
	if (QCPP_SNE (self->targetname, G->cu_string_null) && !qc::cu_door_getslocked (self))
	{
		bi::setorigin (self, self->pos1);
		self.set (&qfields::state, qk::STATE_UP);
		self.set (&qfields::use, game::Fn (fnum::cu_plat_use));
		return;
	}
	bi::setorigin (self, self->pos2);
	self.set (&qfields::state, qk::STATE_BOTTOM);
}

/*cu:QUAKED func_plat (0 .5 .8) ? PLAT_LOW_TRIGGER
Plats are always drawn in the extended position, so they will light correctly.
If the plat is the target of another trigger or button, it will start out disabled in the top position until it is triggered, when it will lower and become a normal plat.
If the plat targets a trigger once/multiple/multiple_box, it will override the plat's default activation zone (consuming the trigger).

"PLAT_LOW_TRIGGER" activation zone will only be at the bottom of the movement course, instead of the whole vertical

"speed"		default 150
"lip"		implicitly determine the distance the plat moves
"height"	explicitly determine the distance the plat moves
"pos1"&"pos2"	directly override top and bottom positions - plat can be built anywhere else in the map
"wait"		time to pause at apex in seconds, default 3
"sounds"
	1: base fast
	2: chain slow (default if 0)
	-1: silent

Alt Target Pattern: 'target' upon rising, 'target2' upon reaching top, 'target3' upon descending, 'target4' upon reaching bottom.
*/
// copper/cu_plats.qc:342
void cu_func_plat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_plat);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, self->model);
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 2.0f);
	}
	if (self->sounds == -1.0f)
	{
		if (QCPP_SNOT (self->noise))
		{
			self.set (&qfields::noise, qstr::misc_null_wav);
		}
		if (QCPP_SNOT (self->noise1))
		{
			self.set (&qfields::noise1, qstr::misc_null_wav);
		}
		qc::cu_precache_sound_safe (self->noise);
		qc::cu_precache_sound_safe (self->noise1);
	}
	if (self->sounds == 1.0f)
	{
		qc::cu_precache_sound_safe (qstr::plats_plat1_wav);
		qc::cu_precache_sound_safe (qstr::plats_plat2_wav);
		self.set (&qfields::noise, qstr::plats_plat1_wav);
		self.set (&qfields::noise1, qstr::plats_plat2_wav);
	}
	if (self->sounds == 2.0f)
	{
		qc::cu_precache_sound_safe (qstr::plats_medplat1_wav);
		qc::cu_precache_sound_safe (qstr::plats_medplat2_wav);
		self.set (&qfields::noise, qstr::plats_medplat1_wav);
		self.set (&qfields::noise1, qstr::plats_medplat2_wav);
	}
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 150.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 1.0f));
	if (!QI (self->height))
	{
		if (self->distance != 0.0f)
		{
			QSETF (self, fld::height, 806141, self->distance);
		}
		else
		{
			if (!QI (self->lip))
			{
				self.set (&qfields::lip, 8.0f);
			}
			QSETF (self, fld::height, 806151, self->size.z - self->lip);
		}
	}
	if (!QI (self->height))
	{
		bi::dprint (qstr::func_plat_had_0_height_are);
		QSETF (self, fld::height, 806158, self->size.z);
	}
	if (qvnot (self->pos1) && qvnot (self->pos2))
	{
		self.set (&qfields::pos1, self->origin);
		self.set (&qfields::pos2, self->origin);
		if (self->height != 0.0f)
		{
			QSETF (self, fld::pos2_z, 806179, self->origin.z - self->height);
		}
	}
	self.set (&qfields::blocked, game::Fn (fnum::cu_plat_crush));
	self.set (&qfields::use, game::Fn (fnum::cu_plat_trigger_use));
	self.set (&qfields::cu_lock, game::Fn (fnum::cu_plat_lock));
	self.set (&qfields::think, game::Fn (fnum::cu_plat_finalize));
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
}

// copper/cu_plats.qc:432
void cu_train_sounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_sounds);
	if (self->sounds == 0.0f)
	{
		if (QCPP_SNOT (self->noise))
		{
			self.set (&qfields::noise, qstr::misc_null_wav);
		}
		if (QCPP_SNOT (self->noise1))
		{
			self.set (&qfields::noise1, qstr::misc_null_wav);
		}
		qc::cu_precache_sound_safe (self->noise);
		qc::cu_precache_sound_safe (self->noise1);
	}
	if (self->sounds == 1.0f)
	{
		self.set (&qfields::noise, qstr::plats_train2_wav);
		qc::cu_precache_sound_safe (qstr::plats_train2_wav);
		self.set (&qfields::noise1, qstr::plats_train1_wav);
		qc::cu_precache_sound_safe (qstr::plats_train1_wav);
	}
	if (self->sounds == 2.0f)
	{
		qc::cu_precache_sound_safe (qstr::plats_plat1_wav);
		qc::cu_precache_sound_safe (qstr::plats_plat2_wav);
		self.set (&qfields::noise1, qstr::plats_plat1_wav);
		self.set (&qfields::noise, qstr::plats_plat2_wav);
	}
}

// copper/cu_plats.qc:480
void cu_flytrain_ghost_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_ghost_die);
	const Ent self = game::self ();
	if (E (self->owner)->cu_th_melee)
	{
		qc::cu_SUB_CallAsSelf (game::Fn (QI (E (self->owner)->cu_th_melee.bits ())), self->owner);
	}
	else
	{
		bi::remove (self->owner);
	}
	bi::remove (G->self);
}

// copper/cu_plats.qc:489
void cu_flytrain_ghost_resume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_ghost_resume);
	// already deactivated
	if (E (G->self)->state == qk::cu_STATE_OFF)
	{
		return;
	}
	if (!qvnot (E (G->self)->pos2))
	{
		qc::cu_SUB_CalcMoveCurveSeg ();
		return;
	}
	qc::cu_SUB_CalcMove (game::self (),
	                     E (E (G->self)->enemy)->origin - E (G->self)->movedir,
	                     E (G->self)->speed,
	                     game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
}

// copper/cu_plats.qc:500
void cu_flytrain_ghost_blocked (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_ghost_blocked);
	// already deactivated
	if (self->state == qk::cu_STATE_OFF)
	{
		return;
	}
	self.set (&qfields::velocity, qk::VEC_ORIGIN);
	self.set (&qfields::think, game::Fn (fnum::cu_flytrain_ghost_resume));
	self.set (&qfields::nextthink, qc::cu_localtime (self) + 0.0500000007f);
}

// copper/cu_plats.qc:510
void cu_flytrain_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_blocked);
	if (E (E (G->self)->cu_buddy)->state == qk::cu_STATE_ON)
	{
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_flytrain_ghost_blocked), Ent (QI (E (G->self)->cu_buddy.bits ())));
	}
	if (G->time < E (G->self)->cu_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::cu_attack_finished, G->time + E (G->self)->cu_dmgtime);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::cu_DMGTYPE_CRUSH);
}

// copper/cu_plats.qc:521
void cu_flytrain_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_killed);
	const Ent self = game::self ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	G->cu_activator = G->cu_damage_attacker;
	self.set (&qfields::health, self->max_health);
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_train_use), self->cu_buddy);
}

// copper/cu_plats.qc:529
void cu_flytrain_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_think);
	int t0;
	glm::vec3 cu_ang = QV (77400); // (read before written on a path: the VM's slot)
	self.set (&qfields::takedamage, E (self->cu_buddy)->takedamage);
	if (E (self->cu_buddy)->teleport_time != 0.0f)
	{
		self->cu_buddy.set (&qfields::teleport_time, 0.0f);
		bi::setorigin (self, E (self->cu_buddy)->origin - self->movedir);
		self.set (&qfields::velocity, E (self->cu_buddy)->velocity);
	}
	else
	{
		float t90 = qc::cu_localtime (self);
		float cu_t = t90 + self->lip;
		F (OFS_RETURN) = qc::cu_sin (self->dest.x * cu_t);
		F (OFS_PARM0) = self->dest.y * cu_t;
		t0 = QI (F (OFS_RETURN));
		QCPP_CALL (806347, 1, game::entry<qc::cu_cos>);
		cu_ang.y = ((QF (t0) + F (OFS_RETURN)) * 90.0f) + cu_t;
		float cu_d = qc::cu_cos (cu_t * self->dest.z);
		cu_ang.z = cu_d * 180.0f;
		bi::makevectors (cu_ang);
		self.set (&qfields::pos1, (G->v_forward * self->cu_width) * cu_d);
		QSETF (self, fld::pos1_z, 806365, G->v_right.z * self->height);
		glm::vec3 cu_delta = ((E (self->cu_buddy)->origin + self->pos1) - self->origin) - self->movedir;
		glm::vec3 cu_wishvel = E (self->cu_buddy)->velocity + cu_delta;
		self.set (&qfields::velocity, ((self->velocity * 4.0f) + cu_wishvel) * 0.200000003f);
	}
	t0 = QI (qc::cu_localtime (self) + 0.0500000007f);
	self.set (&qfields::nextthink, QF (t0));
}

// copper/cu_plats.qc:563
void cu_flytrain_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_init);
	bi::setorigin (self, E (self->cu_buddy)->origin - self->movedir);
	self.set (&qfields::think, game::Fn (fnum::cu_flytrain_think));
	qc::cu_flytrain_think (self);
}

// copper/cu_plats.qc:570
void cu_flytrain_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_setup);
	const Ent self = game::self ();
	int t0;
	self.set (&qfields::cu_buddy, bi::spawn ());
	// flytrains always inherit speed
	self->cu_buddy.set (&qfields::spawnflags,
	                    (float)((int)(float)((int)self->spawnflags | (int)qk::cu_TRAIN_INHERIT) |
	                            (int)qk::cu_TRAIN_SMOOTHSPEED));
	self->cu_buddy.set (&qfields::speed, self->speed);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	if (!QI (self->cu_dmgtime))
	{
		self.set (&qfields::cu_dmgtime, 0.5f);
	}
	self->cu_buddy.set (&qfields::pausetime, self->pausetime);
	self->cu_buddy.set (&qfields::health, self->health);
	self->cu_buddy.set (&qfields::sounds, self->sounds);
	self->cu_buddy.set (&qfields::solid, -1.0f);
	if (QCPP_SNOT (self->target))
	{
		qc::cu_dprint3 (qstr::flytrain_without_a_target_at,
		                game::Str (QI (bi::vtos (self->origin + self->movedir).bits ())),
		                qstr::will_hover_in_place_nl);
		t0 = self->cu_buddy.ofs ();
		Ent (t0).set (&qfields::enemy, bi::spawn ());
		bi::setorigin (E (self->cu_buddy)->enemy, self->origin + self->movedir);
		Ent (E (self->cu_buddy)->enemy).set (&qfields::classname, qstr::path_corner);
		Ent (E (self->cu_buddy)->enemy).set (&qfields::wait, -1.0f);
	}
	qc::cu_SUB_CopyTargets (self, self->cu_buddy);
	self->cu_buddy.set (&qfields::targetname, self->targetname);
	self->cu_buddy.set (&qfields::owner, G->self);
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_func_train_point), self->cu_buddy);
	self->cu_buddy.set (&qfields::classname, qstr::func_flytrain_ghost);
	self->cu_buddy.set (&qfields::cu_th_stand, game::Fn (fnum::cu_train_wait));
	self->cu_buddy.set (&qfields::cu_th_melee, game::Fn (fnum::cu_flytrain_ghost_die));
	self.set (&qfields::cu_width, qc::cu_zeroconvertdefault (self->cu_width, 8.0f));
	self.set (&qfields::height, qc::cu_zeroconvertdefault (self->height, 8.0f));
	self.set (&qfields::max_health, 0.0f);
	self.set (&qfields::blocked, game::Fn (fnum::cu_flytrain_blocked));
	self.set (&qfields::solid, qc::cu_zeroconvertdefault (self->solid, qk::SOLID_BSP));
	if (!QI (self->solid))
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		if (self->health != 0.0f)
		{
			self.set (&qfields::max_health, self->health);
			self.set (&qfields::cu_th_die, game::Fn (fnum::cu_flytrain_killed));
			self.set (&qfields::takedamage, qk::DAMAGE_YES);
		}
	}
	QSETF (G->self, fld::dest_x, 806527, 3.0f + qbi::random ());
	QSETF (G->self, fld::dest_y, 806531, 1.0f + qbi::random ());
	QSETF (G->self, fld::dest_z, 806535, 4.0f + qbi::random ());
	if (self->speed2 <= 0.0f)
	{
		self.set (&qfields::speed2, 10.0f);
	}
	QSETV3 (G->self, fld::dest_x, 806545, self->dest * self->speed2);
	self.set (&qfields::lip, qbi::random () * 20.0f);
	// wait for buddy to call train_find
	self.set (&qfields::think, game::Fn (fnum::cu_flytrain_init));
	// magic amount of time :|
	t0 = QI (qc::cu_localtime (G->self) + 0.25f);
	self.set (&qfields::nextthink, QF (t0));
}

/*cu:QUAKED func_flytrain (0 .5 .8) ? - TOGGLE
Acts as a func_train with PATH_SPEED and SMOOTH_SPEED set, with additional random motion and and gentle smoothing at stops, starts, and hard corners.

"width"		Horizontal drift range, default 8 (-1 for 0)
"height"	Vertical drift range, default 8 (-1 for 0)
"lip"		Length of 'leash', default 64 (increase if train jumps around at high speeds)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:662
void cu_func_flytrain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_flytrain);
	const Ent self = game::self ();
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	bi::dprint (qstr::in_flytrain_nl);
	qc::cu_precache_model_safe (self, self->model);
	bi::setmodel (G->self, self->model);
	bi::setsize (G->self, self->mins, self->maxs);
	self.set (&qfields::movedir, (self->mins + self->maxs) * 0.5f);
	qc::cu_flytrain_setup ();
}

/*cu:QUAKED func_flytrain_point (0 .5 .8) (-8 -8 -8) (8 8 8) - TOGGLE
Acts as a func_train with PATH_SPEED and SMOOTH_SPEED set, with additional random motion and and gentle smoothing at stops, starts, and hard corners.

"model"		model to use
"width"		Horizontal drift range, default 8 (-1 for 0)
"height"	Vertical drift range, default 8 (-1 for 0)
"lip"		Length of 'leash', default 64 (increase if train jumps around at high speeds)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:696
void cu_func_flytrain_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_flytrain_point);
	const Ent self = game::self ();
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, self->model);
	bi::setmodel (G->self, self->model);
	bi::setsize (G->self, self->mins, self->maxs);
	self.set (&qfields::classname, qstr::func_flytrain);
	self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::cu_flytrain_setup ();
}

// copper/cu_plats.qc:711
void cu_train_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_blocked);
	// QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked (G->other);
	if (G->time < E (G->self)->cu_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::cu_attack_finished, G->time + E (G->self)->cu_dmgtime);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::cu_DMGTYPE_CRUSH);
}

// copper/cu_plats.qc:720
void cu_train_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_killed);
	if ((float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	G->cu_activator = G->cu_damage_attacker;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	qc::cu_train_use ();
}

// copper/cu_plats.qc:728
void cu_train_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_lock);
	if (cu_unlock != 0.0f)
	{
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, qk::cu_CFL_LOCKED));
		if (!(self->max_health != 0.0f))
		{
			return;
		}
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		return;
	}
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_LOCKED));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
}

// copper/cu_plats.qc:746
void cu_train_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_off);
	self.set (&qfields::state, qk::cu_STATE_OFF);
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
}

// copper/cu_plats.qc:756
void cu_train_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_on);
	self.set (&qfields::state, qk::cu_STATE_ON);
	if (self->max_health && !(float)((int)self->spawnflags & (int)qk::cu_TRAIN_TOGGLE))
	{
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
	}
}

// copper/cu_plats.qc:763
void cu_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_use);
	// .enemy is used so we store activating player here
	game::self ().set (&qfields::aiment, G->cu_activator);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TRAIN_TOGGLE) &&
	    qvne (E (G->self)->origin + E (G->self)->movedir, E (E (G->self)->enemy)->origin))
	{
		if (E (G->self)->state == qk::cu_STATE_ON)
		{
			qc::cu_train_off (game::self ());
			game::self ().set (&qfields::velocity, qk::VEC_ORIGIN);
			game::self ().set (&qfields::nextthink, 0.0f);
			qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
			return;
		}
		qc::cu_train_on (game::self ());
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		if (!qvnot (E (G->self)->pos2))
		{
			qc::cu_SUB_CalcMoveCurveSeg ();
			return;
		}
		qc::cu_SUB_CalcMove (game::self (),
		                     E (E (G->self)->enemy)->origin - E (G->self)->movedir,
		                     E (G->self)->speed,
		                     game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
		return;
	}
	// already activated
	if (E (G->self)->state == qk::cu_STATE_ON)
	{
		return;
	}
	qc::cu_train_next ();
}

// copper/cu_plats.qc:793
void cu_train_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_wait);
	int cu_corner = E (G->self)->enemy.ofs ();
	if (E (cu_corner)->wait != 0.0f)
	{
		game::self ().set (&qfields::wait, E (cu_corner)->wait);
	}
	else
	{
		game::self ().set (&qfields::wait, E (G->self)->pausetime);
	}
	G->cu_activator = E (G->self)->aiment;
	if (QI (QCPP_SNE (E (G->cu_activator)->classname, qstr::player)))
	{
		G->cu_activator = qc::cu_get_closest_client (game::self ());
		game::self ().set (&qfields::aiment, G->cu_activator);
	}
	qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
	if (E (G->self)->wait == -1.0f)
	{
		qc::cu_train_off (game::self ());
		game::self ().set (&qfields::use, game::Fn (fnum::cu_train_use));
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	else if (E (G->self)->wait > 0.0f)
	{
		// allow triggering while waiting
		qc::cu_train_off (game::self ());
		game::self ().set (&qfields::think, game::Fn (fnum::cu_train_next));
		float t90 = qc::cu_localtime (G->self);
		game::self ().set (&qfields::nextthink, t90 + E (G->self)->wait);
		if (E (G->self)->wait > 0.100000001f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
		}
		// self.wait is 0 or a garbage value
	}
	else
	{
		qc::cu_train_next ();
	}
	qc::cu_SUB_UseEntTargets (Ent (cu_corner));
}

// copper/cu_plats.qc:835
void cu_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_next);
	float cu_dspeed, cu_segs;
	int cu_ctrl = I (77413); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	int cu_corner = qc::cu_findunlockedtarget (Ent (QI (E (G->self)->enemy.bits ())), G->world).ofs ();
	if (!cu_corner)
	{
		bi::dprint (qstr::train_next_no_next_target_nl);
		if (E (G->self)->cu_th_melee)
		{
			QCALLD (E (G->self)->cu_th_melee);
		}
		else
		{
			bi::remove (G->self);
		}
		qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
		return;
	}
	int t1 = QCPP_ADDRESS (G->self, fld::cu_oldenemy, 806815);
	QCPP_STOREP (t1, E (G->self)->enemy);
	if ((float)((int)E (cu_corner)->spawnflags & (int)16.0f) != 0.0f)
	{
		cu_ctrl = cu_corner;
		cu_corner = qc::cu_findunlockedtarget (Ent (cu_ctrl), G->world).ofs ();
		if (!cu_corner)
		{
			bi::dprint (qstr::train_next_no_next_target_after);
			if (E (G->self)->cu_th_melee)
			{
				QCALLD (E (G->self)->cu_th_melee);
			}
			else
			{
				bi::remove (G->self);
			}
			qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
			return;
		}
	}
	game::self ().set (&qfields::enemy, Ent (cu_corner));
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
	qc::cu_train_on (game::self ());
	if (E (E (G->self)->cu_oldenemy)->speed == -1.0f)
	{
		bi::setorigin (G->self, E (cu_corner)->origin - E (G->self)->movedir);
		game::self ().set (&qfields::teleport_time, G->time);
		QCALLD (E (G->self)->cu_th_stand);
		return;
	}
	if ((E (E (G->self)->cu_oldenemy)->speed > 0.0f) && (float)((int)E (G->self)->spawnflags & (int)qk::cu_TRAIN_INHERIT))
	{
		game::self ().set (&qfields::speed, E (E (G->self)->cu_oldenemy)->speed);
	}
	qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
	if (cu_ctrl)
	{
		t0 = QI ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TRAIN_INHERIT));
		t1 = QI (QF (t0) != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TRAIN_SMOOTHSPEED));
		}
		if (QF (t0) && QF (t1) && (E (cu_corner)->speed > 0.0f))
		{
			cu_dspeed = E (cu_corner)->speed;
		}
		else
		{
			cu_dspeed = E (G->self)->speed;
		}
		if (E (cu_ctrl)->count != 0.0f)
		{
			cu_segs = E (cu_ctrl)->count;
		}
		else
		{
			t0 = QI (6.0f * qc::cu_bez_lenApprox (E (G->self)->origin + E (G->self)->movedir,
			                                      E (cu_ctrl)->origin,
			                                      E (cu_corner)->origin));
			cu_segs = qbi::ceil (QF (t0) / ((E (G->self)->speed + cu_dspeed) / 2.0f));
		}
		v0 = E (cu_corner)->origin - E (G->self)->movedir;
		qc::cu_SUB_CalcMoveCurve (v0,
		                          E (cu_ctrl)->origin - E (G->self)->movedir,
		                          cu_segs,
		                          E (G->self)->speed,
		                          cu_dspeed,
		                          game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
		return;
	}
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TRAIN_INHERIT));
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TRAIN_SMOOTHSPEED));
	}
	if (QF (t0) && QF (t1) && (E (E (G->self)->enemy)->speed > 0.0f))
	{
		glm::vec3 cu_travel = (E (cu_corner)->origin - E (G->self)->movedir) - E (G->self)->origin;
		// pick an intelligent segment count
		cu_segs = qc::cu_max (2.0f, qbi::floor (qbi::vlen (cu_travel) / 64.0f));
		v0 = E (cu_corner)->origin - E (G->self)->movedir;
		qc::cu_SUB_CalcMoveCurve (v0,
		                          E (G->self)->origin + (cu_travel * 0.5f),
		                          cu_segs,
		                          E (G->self)->speed,
		                          E (E (G->self)->enemy)->speed,
		                          game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
		return;
	}
	qc::cu_SUB_CalcMove (game::self (),
	                     E (cu_corner)->origin - E (G->self)->movedir,
	                     E (G->self)->speed,
	                     game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
}

// copper/cu_plats.qc:913
void cu_func_train_find ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_train_find);
	if (!E (G->self)->enemy)
	{
		int t90 = qc::cu_findunlockedtarget (G->self, G->world).ofs ();
		game::self ().set (&qfields::enemy, Ent (t90));
	}
	bi::setorigin (G->self, E (E (G->self)->enemy)->origin - E (G->self)->movedir);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TRAIN_INHERIT) && (E (E (G->self)->enemy)->speed > 0.0f))
	{
		game::self ().set (&qfields::speed, E (E (G->self)->enemy)->speed);
	}
	if (QCPP_SEQ (E (G->self)->targetname, G->cu_string_null))
	{
		// still go through wait in case we start at a wait -1 corner
		qc::cu_train_wait ();
	}
}

// copper/cu_plats.qc:928
void cu_func_train_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_train_setup);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (QCPP_SNOT (self->target) && QCPP_ENOT (self->enemy))
	{
		bi::objerror (qstr::func_train_without_a_target);
	}
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	if (!QI (self->cu_dmgtime))
	{
		self.set (&qfields::cu_dmgtime, 0.5f);
	}
	self.set (&qfields::pausetime, qc::cu_zeroconvertdefault (self->pausetime, 0.100000001f));
	// this is american mcgee's fault
	self.set (&qfields::wait, 0.0f);
	qc::cu_train_sounds (self);
	self.set (&qfields::solid, qc::cu_zeroconvertdefault (self->solid, qk::SOLID_BSP));
	if (!QI (self->solid))
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	}
	self.set (&qfields::blocked, game::Fn (fnum::cu_train_blocked));
	self.set (&qfields::use, game::Fn (fnum::cu_train_use));
	self.set (&qfields::cu_lock, game::Fn (fnum::cu_train_lock));
	self.set (&qfields::classname, qstr::train);
	self.set (&qfields::max_health, 0.0f);
	if (self->health != 0.0f)
	{
		self.set (&qfields::max_health, self->health);
		self.set (&qfields::cu_th_die, game::Fn (fnum::cu_train_killed));
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	qc::cu_train_off (self);
	self.set (&qfields::think, game::Fn (fnum::cu_func_train_find));
	self.set (&qfields::nextthink, qc::cu_localtime (self) + 0.100000001f);
}

/*cu:QUAKED func_train (0 .5 .8) ? PATH_SPEED TOGGLE SMOOTHSPEED
Trains are moving platforms that players can ride. Its origin is the min corner of the train. 
The train spawns at the first target it is pointing at. If the train is the target of a button or trigger, it will not begin moving until activated.
A train will fire all targets of a pathcorner on arrival.

Keys:
"speed"	default 100
"dmg"	default	2
"sounds"
	0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
	1) ratchet metal
	2) base plat
"pausetime"	pausetime at a pathcorner that doesn't specify a wait, default 0.1, -1 for continuous motion
"health" allow the train to be shot to trigger it whenever it could normally be triggered (toggle spawnflag applies)

Spawnflags:
PATH_SPEED: train will inherit 'speed' value from path_corners as it reaches them
If a path_corner's speed is -1, the func_train's move when LEAVING that corner will be to snap instantly to the next corner.
TOGGLE: allow starting/stopping motion anywhere on its path (default is to ignore triggerings when in motion)
SMOOTH_SPEED: if PATH_SPEED, train will smoothly blend to its destination's 'speed' as it travels to it

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:1014
void cu_func_train (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_train);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_func_train_setup (self);
	self.set (&qfields::cu_th_stand, game::Fn (fnum::cu_train_wait));
	qc::cu_precache_model_safe (self, self->model);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::movedir, self->mins);
}

/*cu:QUAKED func_train_point (0 .5 .8) (-8 -8 -8) (8 8 8) PATH_SPEED
Trains are moving platforms that players can ride.
The targets origin specifies the min point of the train at each corner. The train spawns at the first target it is pointing at.
If the train is the target of a button or trigger, it will not begin moving until activated.
A train will fire all targets of a pathcorner on arrival.
Keys:
"model" model to use
"speed"	default 100
"dmg"	default	2
"sounds"
	0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
	1) ratchet metal
	2) base plat
"pausetime"	pausetime at a pathcorner that doesn't specify a wait, default 0.1, -1 for continuous motion

Spawnflags:
PATH_SPEED: train will inherit 'speed' value from path_corners as it reaches them

Alt Target Pattern: 'target' selects path start, 'target2' on each pathcorner arrival, 'target3' on each departure, 'target4' on termination
*/
// copper/cu_plats.qc:1067
void cu_func_train_point (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_train_point);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_func_train_setup (self);
	self.set (&qfields::cu_th_stand, game::Fn (fnum::cu_train_wait));
	qc::cu_precache_model_safe (self, self->model);
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	bi::setorigin (self, self->origin);
	self.set (&qfields::movedir, qk::VEC_ORIGIN);
}

// copper/cu_plats.qc:1114
void cu_func_bobbing_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_blocked);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::cu_DMGTYPE_CRUSH);
	// don't reverse
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SFLAG_BOB_CRUSHER) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::delay,
	                   ((E (G->self)->delay * -1.0f) + 1.0f) + (E (G->self)->cu_length / E (G->self)->wait));
	game::self ().set (&qfields::cu_search_time,
	                   (G->time - (E (G->self)->delay * E (G->self)->wait)) - E (G->self)->cu_length);
	qc::cu_func_bobbing_think (game::self ());
}

// copper/cu_plats.qc:1135
void cu_func_bobbing_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_use);
	game::self ().set (&qfields::think, game::Fn (fnum::cu_func_bobbing_think));
	// a future stop was requested but we never reached it
	if (E (G->self)->state == 2.0f)
	{
		// go back to being plain old 'on'
		game::self ().set (&qfields::state, 1.0f);
	}
	else
	{
		game::self ().set (&qfields::state, !E (G->self)->state);
		// start immediately
	}
	if (E (G->self)->state != 0.0f)
	{
		game::self ().set (&qfields::cu_search_time, G->time - (E (G->self)->delay * E (G->self)->wait));
		// move
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		QCALLD (E (G->self)->think);
		return;
	}
	// stop at an apex, not immediately
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SFLAG_BOB_STOP) != 0.0f)
	{
		game::self ().set (&qfields::state, 2.0f);
		return;
	}
	// cut off move sound with stop sound
	qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::nextthink, 0.0f);
}

// copper/cu_plats.qc:1163
glm::vec3 cu_func_bobbing_pos (Ent self, float cu_phase)
{
	const FnFrame frame (fnum::cu_func_bobbing_pos);
	// flip -1/1 and scale to 0-1
	float cu_cosD = (1.0f - qc::cu_cos (360.0f * cu_phase)) / 2.0f;
	glm::vec3 cu_pos = self->pos1 + (cu_cosD * (self->pos2 - self->pos1));
	return cu_pos;
}

// copper/cu_plats.qc:1173
void cu_func_bobbing_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_think);
	float cu_stop = F (77425); // (read before written on a path: the VM's slot)
	if (!QI (self->state))
	{
		self.set (&qfields::velocity, qk::VEC_ORIGIN);
		return;
	}
	float cu_phase = qc::mod ((G->time - self->cu_search_time) / self->wait, 1.0f);
	if (cu_phase < self->delay)
	{
		// don't wrap yet
		cu_phase = cu_phase + 1.0f;
	}
	float cu_atLow = (self->delay < 0.5f) && (cu_phase >= 0.5f);
	float cu_atHigh = (self->delay < 1.0f) && (cu_phase >= 1.0f);
	// stop at our earliest convenience
	if (self->state == 2.0f)
	{
		float t0 = cu_atLow != 0.0f;
		if (QI (t0))
		{
			t0 = (float)((int)self->spawnflags & (int)qk::cu_SFLAG_BOB_STOPLOW);
		}
		if (cu_atLow && t0)
		{
			cu_phase = 0.5f;
			cu_stop = 1.0f;
		}
		else
		{
			t0 = cu_atHigh != 0.0f;
			if (QI (t0))
			{
				t0 = (float)((int)self->spawnflags & (int)qk::cu_SFLAG_BOB_STOPHI);
			}
			if (cu_atHigh && t0)
			{
				cu_phase = 0.0f;
				cu_stop = 1.0f;
			}
			else if ((float)((int)self->spawnflags & (int)qk::cu_SFLAG_BOB_STOPMID) != 0.0f)
			{
				if ((self->delay < 0.25f) && (cu_phase >= 0.25f))
				{
					cu_phase = 0.25f;
					cu_stop = 1.0f;
				}
				else if ((self->delay < 0.75f) && (cu_phase >= 0.75f))
				{
					cu_phase = 0.75f;
					cu_stop = 1.0f;
				}
			}
		}
	}
	else if (cu_atLow || cu_atHigh)
	{
		// move
		qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
		// stop
		qc::sound (self, qk::CHAN_BODY, self->noise, 1.0f, qk::ATTN_NORM);
	}
	if (cu_stop != 0.0f)
	{
		self.set (&qfields::state, 0.0f);
		// cut off move sound with stop sound
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::delay, cu_phase);
	// now we can wrap
	if (self->delay > 1.0f)
	{
		self.set (&qfields::delay, self->delay - 1.0f);
	}
	glm::vec3 cu_dst = qc::cu_func_bobbing_pos (self, cu_phase);
	self.set (&qfields::velocity, (cu_dst - self->origin) * (1.0f / self->cu_length));
	self.set (&qfields::nextthink, self->ltime + self->cu_length);
}

/*cu:QUAKED func_bobbing (0 .5 .8) ? START_OFF CRUSHER STOP_LOW STOP_MID STOP_HIGH - - START_INVIS
Bobbing platform. Moves in a smooth sine wave. Build at the center of motion, specify 'wait' for the wavelength in seconds and 'distance' for the amplitude (distance from end to end) in units.
Trigger to freeze/reactivate.

"angle" set bob axis
"distance" total distance of bob, will move half this far in either direction
"pos1"/"pos2" ignore angle/distance and set apex offsets directly
"wait" wavelength of bob in seconds
"delay" phase offset to start at (0 = pos1, 0.5 = pos2, 1.0 = back at pos1 again)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Spawnflags
START_OFF	start off
CRUSHER		don't reverse when blocked
STOP_*		when triggered off, keep oscillating until reaching the low/high/midpoint and stop there. checking more than one adds eligible stopping places, and the bobber will stop at the first one reached.
*/
// copper/cu_plats.qc:1288
void cu_func_bobbing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, self->model);
	qc::cu_train_sounds (self);
	qc::cu_SetMovedir (self);
	if (!QI (self->distance))
	{
		self.set (&qfields::distance, 64.0f);
	}
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 4.0f);
	}
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	if (qvnot (self->pos1) && qvnot (self->pos2))
	{
		glm::vec3 v0 = self->origin + ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos1, v0);
		v0 = self->origin - ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos2, v0);
	}
	self.set (&qfields::cu_length, qc::cu_min (0.100000001f, self->wait / 6.0f));
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_func_bobbing_spawn));
		return;
	}
	qc::cu_func_bobbing_spawn (self);
}

// copper/cu_plats.qc:1316
void cu_func_bobbing_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_spawn);
	if (!QI ((float)((int)self->spawnflags & (int)qk::START_OFF)))
	{
		self.set (&qfields::think, game::Fn (fnum::cu_func_bobbing_use));
		// wait for items and monsters to rest on it
		self.set (&qfields::nextthink, 0.300000012f);
	}
	self.set (&qfields::use, game::Fn (fnum::cu_func_bobbing_use));
	self.set (&qfields::blocked, game::Fn (fnum::cu_func_bobbing_blocked));
	self.set (&qfields::solid, qc::cu_zeroconvertdefault (self->solid, qk::SOLID_BSP));
	if (!QI (self->solid))
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	}
	bi::setmodel (self, self->model);
	bi::setsize (self, self->mins, self->maxs);
	QSETV (OFS_RETURN, qc::cu_func_bobbing_pos (self, self->delay));
	bi::setorigin (self, QV (OFS_RETURN));
}

/*cu:QUAKED func_bobbing_point (0 .5 .8) (-8 -8 -8) (8 8 8) START_OFF CRUSHER STOP_LOW STOP_MID STOP_HIGH - - START_INVIS
Bobbing platform. Moves in a smooth sine wave. Build at the center of motion, specify 'wait' for the wavelength in seconds and 'distance' for the amplitude (distance from end to end) in units.
Trigger to freeze/reactivate.

"angle" set bobaxis
"distance" total distance of bob, will move half this far in either direction
"pos1"/"pos2" ignore angle/distance and set apex offsets directly
"wait" wavelength of bob in seconds
"delay" phase offset to start at (0 = pos1, 0.5 = pos2, 1.0 = back at pos1 again)
"sounds"
0) none, or, set your own with 'noise' (stop sound) and 'noise1' (move sound)
1) ratchet metal
2) base plat

Spawnflags
START_OFF	start off
CRUSHER		don't reverse when blocked
STOP_*		when triggered off, keep oscillating until reaching the low/high/midpoint and stop there. checking more than one adds eligible stopping places, and the bobber will stop at the first one reached.
*/
// copper/cu_plats.qc:1365
void cu_func_bobbing_point (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_point);
	qc::cu_func_bobbing (self);
}

// copper/cu_plats.qc:1370
void cu_teleball_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleball_init);
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - 1.0f);
		bi::setmodel (self, qstr::progs_teleport_mdl);
		bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	float t0 = qc::cu_crandom ();
	int t1 = QI (qc::cu_crandom ());
	float t90 = qc::cu_crandom ();
	self.set (&qfields::avelocity, 50.0f * qc::cu_Vector (t0, QF (t1), t90));
	self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
}

/*cu:QUAKED misc_teleporttrain (0 .5 .8) (-16 -16 -16) (16 16 16) START_INVIS
Annoying spiky ball which players who have beaten Quake understand as a moving teleport target.

Inherits movement speed from each path_corner's "speed" key. 

Spawnflags
START_INVIS	Invisible until triggered
*/
// copper/cu_plats.qc:1403
void cu_misc_teleporttrain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_teleporttrain);
	const Ent self = game::self ();
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	bi::precache_model2 (qstr::progs_teleport_mdl);
	bi::setorigin (G->self, self->origin);
	int cu_path = bi::spawn ().ofs ();
	bi::setorigin (Ent (cu_path), self->origin);
	Ent (cu_path).set (&qfields::classname, qstr::path_corner);
	// dumb, but unique!
	Ent (cu_path).set (&qfields::targetname, bi::vtos (self->origin));
	Ent (cu_path).set (&qfields::target, self->target);
	self.set (&qfields::target, E (cu_path)->targetname);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	// old teletrains have old dumb speed2 values from old dumb fly code
	self.set (&qfields::speed2, self->speed2 / 6.0f);
	self.set (&qfields::pausetime, -1.0f);
	self.set (&qfields::solid, -1.0f);
	qc::cu_flytrain_setup ();
	// for avelocity
	self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		qc::cu_teleball_init (self);
		bi::setmodel (G->self, qstr::progs_teleport_mdl);
		bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::cu_teleball_init));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
