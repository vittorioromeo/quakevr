// cu_plats.cpp -- the game code of QuakeC's copper/cu_plats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "gview/copper/cu_plats.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_t, t0;
	// cu_t = find (world, targetname, self.target);
	cu_t = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if (!cu_t)
	if (!cu_t)
	{
		// dprint("plat with unmatched target\n");
		bi::dprint (qstr::plat_with_unmatched_target_nl);
		// return cu_FALSE;
		return 0.0f;
	}
	// else if ( (cu_t.classname != "trigger_once") && (cu_t.classname != "trigger_multiple") && (cu_t.classname != "trigger_multiple_box") )
	t0 = QI (QCPP_SNE (E (cu_t)->classname, qstr::trigger_once));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (cu_t)->classname, qstr::trigger_multiple));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (cu_t)->classname, qstr::trigger_multiple_box));
	}
	if (QF (t0) && QF (t1))
	{
		// dprint("plat targets a non-trigger\n");
		bi::dprint (qstr::plat_targets_a_non_trigger_nl);
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_dprint3("plat trigger found, ", cu_t.classname, "\n");
	qc::cu_dprint3 (qstr::plat_trigger_found, E (cu_t)->classname, qstr::nl);
	// cu_t.touch = cu_plat_center_touch;
	Ent (cu_t).set (&qfields::touch, G->cu_plat_center_touch);
	// cu_t.think = cu_SUB_Null;
	Ent (cu_t).set (&qfields::think, G->cu_SUB_Null);
	// cu_t.movetype = cu_MOVETYPE_NONE;
	Ent (cu_t).set (&qfields::movetype, 0.0f);
	// cu_t.enemy = self;
	Ent (cu_t).set (&qfields::enemy, self);
	// self.cu_trigger_field = cu_t;
	self.set (&qfields::cu_trigger_field, Ent (cu_t));
	// self.target = "";
	self.set (&qfields::target, qstr::empty);
	// self.think = cu_SUB_Null;
	self.set (&qfields::think, G->cu_SUB_Null);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_plats.qc:44
void cu_plat_spawn_inside_trigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_spawn_inside_trigger);
	float cu_high, cu_low;
	int cu_t, t6;
	glm::vec3 cu_tmin, cu_tmax;
	// if (self.target != cu_string_null)
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		// dprint("overriding plat trigger\n");
		bi::dprint (qstr::overriding_plat_trigger_nl);
		// if (cu_plat_try_find_trigger())
		t6 = QI (qc::cu_plat_try_find_trigger (self) != 0.0f);
		if (t6)
		{
			// return;
			return;
		}
		// cu_t = spawn();
	}
	cu_t = bi::spawn ().ofs ();
	// cu_high = cu_max(self.pos1_z, self.pos2_z) + self.maxs_z;
	F (OFS_RETURN) = qc::cu_max (self->pos1.z, self->pos2.z);
	cu_high = F (OFS_RETURN) + self->maxs.z;
	// cu_low = cu_min(self.pos1_z, self.pos2_z) + self.maxs_z;
	F (OFS_RETURN) = qc::cu_min (self->pos1.z, self->pos2.z);
	cu_low = F (OFS_RETURN) + self->maxs.z;
	// cu_tmin = self.mins + '25 25 0';
	cu_tmin = self->mins + glm::vec3 (25.0f, 25.0f, 0.0f);
	// cu_tmax = self.maxs - '25 25 0';
	cu_tmax = self->maxs - glm::vec3 (25.0f, 25.0f, 0.0f);
	// if (self.size_x <= 50)
	if (self->size.x <= 50.0f)
	{
		// cu_tmin_x = (self.mins_x + self.maxs_x) / 2;
		cu_tmin.x = (self->mins.x + self->maxs.x) / 2.0f;
		// cu_tmax_x = cu_tmin_x + 1;
		cu_tmax.x = cu_tmin.x + 1.0f;
	}
	// if (self.size_y <= 50)
	if (self->size.y <= 50.0f)
	{
		// cu_tmin_y = (self.mins_y + self.maxs_y) / 2;
		cu_tmin.y = (self->mins.y + self->maxs.y) / 2.0f;
		// cu_tmax_y = cu_tmin_y + 1;
		cu_tmax.y = cu_tmin.y + 1.0f;
	}
	// cu_tmin_z = cu_low;
	cu_tmin.z = cu_low;
	// if (self.spawnflags & cu_PLAT_LOW_TRIGGER)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_tmax_z = cu_low + 8;
		cu_tmax.z = cu_low + 8.0f;
		// else
		// cu_tmax_z = cu_high + 8;
	}
	else
	{
		cu_tmax.z = cu_high + 8.0f;
		// cu_t.solid = cu_SOLID_TRIGGER;
	}
	Ent (cu_t).set (&qfields::solid, G->TRUE_);
	// setsize (cu_t, cu_tmin, cu_tmax);
	bi::setsize (Ent (cu_t), cu_tmin, cu_tmax);
	// cu_t.touch = cu_plat_center_touch;
	Ent (cu_t).set (&qfields::touch, G->cu_plat_center_touch);
	// cu_t.think = cu_SUB_Null;
	Ent (cu_t).set (&qfields::think, G->cu_SUB_Null);
	// cu_t.movetype = cu_MOVETYPE_NONE;
	Ent (cu_t).set (&qfields::movetype, 0.0f);
	// cu_t.enemy = self;
	Ent (cu_t).set (&qfields::enemy, self);
	// self.cu_trigger_field = cu_t;
	self.set (&qfields::cu_trigger_field, Ent (cu_t));
	// }
}

// copper/cu_plats.qc:95
void cu_plat_hit_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_hit_top);
	const Ent self = game::self ();
	int t0;
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.state = cu_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// self.think = cu_plat_go_down;
	self.set (&qfields::think, G->cu_plat_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI (self->ltime + self->wait);
	self.set (&qfields::nextthink, QF (t0));
	// cu_SUB_UseTargetsAlt(cu_target2);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
	// }
}

// copper/cu_plats.qc:104
void cu_plat_hit_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_hit_bottom);
	const Ent self = game::self ();
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
	// }
}

// copper/cu_plats.qc:111
void cu_plat_go_down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_go_down);
	const Ent self = game::self ();
	// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	// self.state = cu_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_SUB_CalcMove (self.pos2, self.speed, cu_plat_hit_bottom);
	qc::cu_SUB_CalcMove (self, self->pos2, self->speed, G->cu_plat_hit_bottom);
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
	// }
}

// copper/cu_plats.qc:119
void cu_plat_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_go_up);
	const Ent self = game::self ();
	// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	// self.state = cu_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// cu_SUB_CalcMove (self.pos1, self.speed, cu_plat_hit_top);
	qc::cu_SUB_CalcMove (self, self->pos1, self->speed, G->cu_plat_hit_top);
	// cu_SUB_UseTargetsAlt(target);
	qc::cu_SUB_UseTargetsAlt (fld::target);
	// }
}

// copper/cu_plats.qc:137
float cu_plat_can_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_can_go);
	const Ent self = game::self ();
	float t0;
	// if (!coop) return cu_TRUE;
	if (!QI (G->coop))
	{
		return G->TRUE_;
	}
	// if (time < self.cu_attack_finished)
	if (G->time < self->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.cu_attack_finished > 0)
	if (self->cu_attack_finished > 0.0f)
	{
		// self.cu_attack_finished = 0;
		self.set (&qfields::cu_attack_finished, 0.0f);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_plat_check_other_clients())
	t0 = qc::cu_plat_check_other_clients () != 0.0f;
	if (QI (t0))
	{
		// sound (self.enemy, cu_CHAN_VOICE, self.enemy.noise1, 1, cu_ATTN_NORM);
		qc::sound (self->enemy, G->VR_ATT_DAGGER_, game::Str (QI (E (self->enemy)->noise1.bits ())), 1.0f, G->TRUE_);
		// self.cu_attack_finished = time + 1.2;
		self.set (&qfields::cu_attack_finished, G->time + 1.20000005f);
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_plats.qc:162
float cu_plat_check_other_clients ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_check_other_clients);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_cl;
	int cu_pl, cu_oself;
	bool t0;
	// float cu_cl = 0;
	cu_cl = 0.0f;
	// entity cu_pl = world;
	cu_pl = G->world.ofs ();
	// while (cu_cl < cu_clients)
	for (;;)
	{
		frame.loop ();
		if (!(cu_cl < G->cu_clients))
			break;
		// cu_pl = find(cu_pl, classname, "player");
		cu_pl = bi::find (Ent (cu_pl), fld::classname, qstr::player).ofs ();
		// if (!cu_pl) break;
		if (!cu_pl)
		{
			// return cu_FALSE;
			return 0.0f;
		}
		// if (cu_pl != self && // players can't block themselves
		t0 = cu_pl != G->self.ofs ();
		if (t0)
		{
			// vlen(other.origin - cu_pl.origin) < 192 && // within 192u
			t1 = qbi::vlen (E (G->other)->origin - E (cu_pl)->origin) < 192.0f;
		}
		t0 = t0 && t1;
		if (t0)
		{
			// !cu_EntitiesTouching(cu_pl,self) && // not already aboard
			t1 = !qc::cu_EntitiesTouching (Ent (cu_pl), G->self);
		}
		t0 = t0 && t1;
		if (t0)
		{
			// normalize(other.origin - cu_pl.origin) * cu_pl.velocity > -100 ) // not moving away
			t1 = qdot (qbi::normalize (E (G->other)->origin - E (cu_pl)->origin), E (cu_pl)->velocity) > -100.0f;
		}
		if (t0 && t1)
		{
			// cu_oself = self;
			cu_oself = G->self.ofs ();
			// self = other;
			G->self = G->other;
			// if (cu_visible(cu_pl)) // visible to the first player
			t0 = qc::cu_visible (game::self (), Ent (cu_pl)) != 0.0f;
			if (t0)
			{
				// self = cu_oself;
				G->self = Ent (cu_oself);
				// return cu_TRUE;
				return G->TRUE_;
			}
			// self = cu_oself;
			G->self = Ent (cu_oself);
		}
		// cu_cl++;
		cu_cl = cu_cl + 1.0f;
	}
	// }
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_plats.qc:192
void cu_plat_center_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_center_touch);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// if (self.enemy.state == cu_STATE_BOTTOM)
	if (E (self->enemy)->state == G->TRUE_)
	{
		// if (cu_plat_can_go())
		t0 = qc::cu_plat_can_go () != 0.0f;
		if (!QI (t0))
		{
			return;
		}
		// cu_SUB_CallAsSelf(cu_plat_go_up, self.enemy);
		qc::cu_SUB_CallAsSelf (G->cu_plat_go_up, self->enemy);
		// }
		return;
	}
	// else if (self.enemy.state == cu_STATE_TOP)
	if (E (self->enemy)->state == G->cVR_OffHand)
	{
		// self.enemy.nextthink = cu_max(self.enemy.nextthink, self.enemy.ltime + 1); // delay going down
		t0 = self->enemy.bits ();
		F (OFS_RETURN) = qc::cu_max (E (self->enemy)->nextthink, E (self->enemy)->ltime + 1.0f);
		Ent (QI (t0)).set (&qfields::nextthink, F (OFS_RETURN));
	}
	// }
}

// copper/cu_plats.qc:215
void cu_plat_trigger_use ()
{
	const FnFrame frame (fnum::cu_plat_trigger_use);
	const Ent self = game::self ();
	// if (self.think)
	if (self->think)
	{
		// return;  // already activated
		return;
	}
	// cu_plat_go_down();
	qc::cu_plat_go_down ();
	// }
}

// copper/cu_plats.qc:223
void cu_plat_crush ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_crush);
	// VR_CU_ShaftBlocked(other); // QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked (G->other);
	// if (self.dmg)
	if (E (G->self)->dmg != 0.0f)
	{
		// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
		qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	}
	// if (self.state == cu_STATE_UP)
	if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		// cu_plat_go_down ();
		qc::cu_plat_go_down ();
		// }
		return;
	}
	// else if (self.state == cu_STATE_DOWN)
	if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// cu_plat_go_up ();
		qc::cu_plat_go_up ();
		// }
		return;
	}
	// dprint("plat_crush: bad self.state\n");
	bi::dprint (qstr::plat_crush_bad_self_state_nl);
	// }
}

// copper/cu_plats.qc:238
void cu_plat_force (Ent cu_p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_force);
	// if (cu_p.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E (cu_p)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// if (cu_p.state == cu_STATE_TOP || cu_p.state == cu_STATE_UP)
	if (E (cu_p)->state == G->cVR_OffHand || E (cu_p)->state == G->VR_ATT_DAGGER_)
	{
		// cu_SUB_CallAsSelf(cu_plat_go_down, cu_p);
		qc::cu_SUB_CallAsSelf (G->cu_plat_go_down, cu_p);
		// }
		return;
	}
	// cu_SUB_CallAsSelf(cu_plat_go_up, cu_p);
	qc::cu_SUB_CallAsSelf (G->cu_plat_go_up, cu_p);
	// }
}

// copper/cu_plats.qc:247
void cu_plat_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_use);
	const Ent self = game::self ();
	// self.use = cu_SUB_Null;
	self.set (&qfields::use, G->cu_SUB_Null);
	// if (self.state != cu_STATE_UP)
	if (self->state != G->VR_ATT_DAGGER_)
	{
		// dprint("plat_use: not in up state\n");
		bi::dprint (qstr::plat_use_not_in_up_state);
	}
	// cu_plat_go_down();
	qc::cu_plat_go_down ();
	// }
}

// copper/cu_plats.qc:255
void cu_plat_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_lock);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.cu_trigger_field.touch = cu_plat_center_touch;
		self->cu_trigger_field.set (&qfields::touch, G->cu_plat_center_touch);
		// if (self.targetname != cu_string_null)
		if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
		{
			// self.use = cu_plat_use;
			self.set (&qfields::use, G->cu_plat_use);
		}
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_LOCKED);
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		// }
		return;
	}
	// self.cu_trigger_field.touch = cu_SUB_Null;
	self->cu_trigger_field.set (&qfields::touch, G->cu_SUB_Null);
	// self.use = cu_SUB_Null;
	self.set (&qfields::use, G->cu_SUB_Null);
	// self.cu_customflags |= cu_CFL_LOCKED;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// }
}

// copper/cu_plats.qc:272
void cu_plat_finalize (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_plat_finalize);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_plat_spawn_inside_trigger (); // the "start moving" trigger
	qc::cu_plat_spawn_inside_trigger (self);
	// if (self.targetname != cu_string_null && !cu_door_getslocked(self))
	t0 = QI (QCPP_SNE (self->targetname, G->cu_string_null));
	if (t0)
	{
		t1 = !qc::cu_door_getslocked (self);
	}
	if (QF (t0) && t1)
	{
		// setorigin (self, self.pos1);
		bi::setorigin (self, self->pos1);
		// self.state = cu_STATE_UP;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
		// self.use = cu_plat_use;
		self.set (&qfields::use, G->cu_plat_use);
		// }
		return;
	}
	// setorigin (self, self.pos2);
	bi::setorigin (self, self->pos2);
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// }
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
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe (self, self->model);
	// if (self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// self.sounds = 2;
		self.set (&qfields::sounds, 2.0f);
	}
	// if (self.sounds == -1)
	if (self->sounds == -1.0f)
	{
		// if (!self.noise)
		if (QCPP_SNOT (self->noise))
		{
			// self.noise = ("misc/null.wav");
			self.set (&qfields::noise, qstr::misc_null_wav);
		}
		// if (!self.noise1)
		if (QCPP_SNOT (self->noise1))
		{
			// self.noise1 = ("misc/null.wav");
			self.set (&qfields::noise1, qstr::misc_null_wav);
		}
		// cu_precache_sound_safe(self.noise);
		qc::cu_precache_sound_safe (self->noise);
		// cu_precache_sound_safe(self.noise1);
		qc::cu_precache_sound_safe (self->noise1);
	}
	// if (self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// cu_precache_sound_safe ("plats/plat1.wav");
		qc::cu_precache_sound_safe (qstr::plats_plat1_wav);
		// cu_precache_sound_safe ("plats/plat2.wav");
		qc::cu_precache_sound_safe (qstr::plats_plat2_wav);
		// self.noise = "plats/plat1.wav";
		self.set (&qfields::noise, qstr::plats_plat1_wav);
		// self.noise1 = "plats/plat2.wav";
		self.set (&qfields::noise1, qstr::plats_plat2_wav);
	}
	// if (self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// cu_precache_sound_safe ("plats/medplat1.wav");
		qc::cu_precache_sound_safe (qstr::plats_medplat1_wav);
		// cu_precache_sound_safe ("plats/medplat2.wav");
		qc::cu_precache_sound_safe (qstr::plats_medplat2_wav);
		// self.noise = "plats/medplat1.wav";
		self.set (&qfields::noise, qstr::plats_medplat1_wav);
		// self.noise1 = "plats/medplat2.wav";
		self.set (&qfields::noise1, qstr::plats_medplat2_wav);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setsize (self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 150;
		self.set (&qfields::speed, 150.0f);
	}
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 3;
		self.set (&qfields::wait, 3.0f);
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 1);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 1.0f));
	// if (!self.height)
	if (!QI (self->height))
	{
		// if (self.distance)
		if (self->distance != 0.0f)
		{
			// self.height = self.distance;
			t1 = QCPP_ADDRESS (self, fld::height, 806141);
			QCPP_STOREP (t1, QI (self->distance));
			// else
			// if (!self.lip) self.lip = 8;
		}
		else
		{
			if (!QI (self->lip))
			{
				self.set (&qfields::lip, 8.0f);
			}
			// self.height = self.size_z - self.lip;
			t0 = self->size.z - self->lip;
			t1 = QCPP_ADDRESS (self, fld::height, 806151);
			QCPP_STOREP (t1, QI (t0));
			// if (!self.height)
		}
	}
	if (!QI (self->height))
	{
		// dprint("\bwarning:\b func_plat had 0 height - are you using lip correctly?");
		bi::dprint (qstr::func_plat_had_0_height_are);
		// self.height = self.size_z;
		t1 = QCPP_ADDRESS (self, fld::height, 806158);
		QCPP_STOREP (t1, QI (self->size.z));
	}
	// if (!self.pos1 && !self.pos2)
	t0 = qvnot (self->pos1);
	if (QI (t0))
	{
		t1 = QI (qvnot (self->pos2));
	}
	if (t0 && QF (t1))
	{
		// self.pos1 = self.origin;
		self.set (&qfields::pos1, self->origin);
		// self.pos2 = self.origin;
		self.set (&qfields::pos2, self->origin);
		// if (self.height)
		if (self->height != 0.0f)
		{
			// self.pos2_z = self.origin_z - self.height;
			t0 = self->origin.z - self->height;
			QSETF (self, fld::pos2_z, 806179, t0);
		}
		// self.blocked = cu_plat_crush;
	}
	self.set (&qfields::blocked, G->cu_plat_crush);
	// self.use = cu_plat_trigger_use;
	self.set (&qfields::use, G->cu_plat_trigger_use);
	// self.cu_lock = cu_plat_lock;
	self.set (&qfields::cu_lock, G->cu_plat_lock);
	// self.think = cu_plat_finalize;
	self.set (&qfields::think, G->cu_plat_finalize);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// }
}

// copper/cu_plats.qc:432
void cu_train_sounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_sounds);
	// if (self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// if (!self.noise)
		if (QCPP_SNOT (self->noise))
		{
			// self.noise = ("misc/null.wav");
			self.set (&qfields::noise, qstr::misc_null_wav);
		}
		// if (!self.noise1)
		if (QCPP_SNOT (self->noise1))
		{
			// self.noise1 = ("misc/null.wav");
			self.set (&qfields::noise1, qstr::misc_null_wav);
		}
		// cu_precache_sound_safe(self.noise);
		qc::cu_precache_sound_safe (self->noise);
		// cu_precache_sound_safe(self.noise1);
		qc::cu_precache_sound_safe (self->noise1);
	}
	// if (self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// self.noise = ("plats/train2.wav");
		self.set (&qfields::noise, qstr::plats_train2_wav);
		// cu_precache_sound_safe ("plats/train2.wav");
		qc::cu_precache_sound_safe (qstr::plats_train2_wav);
		// self.noise1 = ("plats/train1.wav");
		self.set (&qfields::noise1, qstr::plats_train1_wav);
		// cu_precache_sound_safe ("plats/train1.wav");
		qc::cu_precache_sound_safe (qstr::plats_train1_wav);
	}
	// if (self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// cu_precache_sound_safe ("plats/plat1.wav");
		qc::cu_precache_sound_safe (qstr::plats_plat1_wav);
		// cu_precache_sound_safe ("plats/plat2.wav");
		qc::cu_precache_sound_safe (qstr::plats_plat2_wav);
		// self.noise1 = "plats/plat1.wav";
		self.set (&qfields::noise1, qstr::plats_plat1_wav);
		// self.noise = "plats/plat2.wav";
		self.set (&qfields::noise, qstr::plats_plat2_wav);
	}
	// }
}

// copper/cu_plats.qc:480
void cu_flytrain_ghost_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_ghost_die);
	const Ent self = game::self ();
	// if (self.owner.cu_th_melee)
	if (E (self->owner)->cu_th_melee)
	{
		// cu_SUB_CallAsSelf(self.owner.cu_th_melee, self.owner);
		qc::cu_SUB_CallAsSelf (game::Fn (QI (E (self->owner)->cu_th_melee.bits ())), self->owner);
		// else
		// remove(self.owner);
	}
	else
	{
		bi::remove (self->owner);
		// remove(self);
	}
	bi::remove (G->self);
	// }
}

// copper/cu_plats.qc:489
void cu_flytrain_ghost_resume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_ghost_resume);
	// if (self.state == cu_STATE_OFF) // already deactivated
	if (E (G->self)->state == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// if (self.pos2)
	if (!qvnot (E (G->self)->pos2))
	{
		// cu_SUB_CalcMoveCurveSeg();
		qc::cu_SUB_CalcMoveCurveSeg ();
		// }
		return;
	}
	// cu_SUB_CalcMove (self.enemy.origin - self.movedir, self.speed, self.cu_th_stand);
	qc::cu_SUB_CalcMove (game::self (),
	                     E (E (G->self)->enemy)->origin - E (G->self)->movedir,
	                     E (G->self)->speed,
	                     game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
	// }
}

// copper/cu_plats.qc:500
void cu_flytrain_ghost_blocked (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_ghost_blocked);
	float t0;
	// if (self.state == cu_STATE_OFF) // already deactivated
	if (self->state == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// self.velocity = cu_VEC_ORIGIN;
	self.set (&qfields::velocity, G->VEC_ORIGIN_);
	// self.think = cu_flytrain_ghost_resume;
	self.set (&qfields::think, G->cu_flytrain_ghost_resume);
	// self.nextthink = cu_localtime(self) + 0.05;
	t0 = qc::cu_localtime (self) + 0.0500000007f;
	self.set (&qfields::nextthink, t0);
	// }
}

// copper/cu_plats.qc:510
void cu_flytrain_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_blocked);
	// if (self.cu_buddy.state == cu_STATE_ON)
	if (E (E (G->self)->cu_buddy)->state == G->TRUE_)
	{
		// cu_SUB_CallAsSelf(cu_flytrain_ghost_blocked, self.cu_buddy);
		qc::cu_SUB_CallAsSelf (G->cu_flytrain_ghost_blocked, Ent (QI (E (G->self)->cu_buddy.bits ())));
	}
	// if (time < self.cu_attack_finished)
	if (G->time < E (G->self)->cu_attack_finished)
	{
		// return;
		return;
	}
	// self.cu_attack_finished = time + self.cu_dmgtime;
	game::self ().set (&qfields::cu_attack_finished, G->time + E (G->self)->cu_dmgtime);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// }
}

// copper/cu_plats.qc:521
void cu_flytrain_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_killed);
	const Ent self = game::self ();
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// cu_activator = cu_damage_attacker;
	G->cu_activator = G->cu_damage_attacker;
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// cu_SUB_CallAsSelf(cu_train_use, self.cu_buddy);
	qc::cu_SUB_CallAsSelf (G->cu_train_use, self->cu_buddy);
	// }
}

// copper/cu_plats.qc:529
void cu_flytrain_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_think);
	float cu_d, cu_t;
	int t0;
	glm::vec3 cu_ang = QV (77400); // (read before written on a path: the VM's slot)
	glm::vec3 cu_delta, cu_wishvel, v0;
	// self.takedamage = self.cu_buddy.takedamage;
	self.set (&qfields::takedamage, E (self->cu_buddy)->takedamage);
	// if (self.cu_buddy.teleport_time)
	if (E (self->cu_buddy)->teleport_time != 0.0f)
	{
		// self.cu_buddy.teleport_time = 0;
		self->cu_buddy.set (&qfields::teleport_time, 0.0f);
		// setorigin(self, self.cu_buddy.origin - self.movedir);
		bi::setorigin (self, E (self->cu_buddy)->origin - self->movedir);
		// self.velocity = self.cu_buddy.velocity;
		v0 = E (self->cu_buddy)->velocity;
		self.set (&qfields::velocity, v0);
		// else
		// cu_t = cu_localtime(self) + self.lip;
	}
	else
	{
		F (OFS_RETURN) = qc::cu_localtime (self);
		cu_t = F (OFS_RETURN) + self->lip;
		// cu_ang_y = (cu_sin(self.dest_x * cu_t) + cu_cos(self.dest_y * cu_t)) * 90 + cu_t;
		F (OFS_RETURN) = qc::cu_sin (self->dest.x * cu_t);
		F (OFS_PARM0) = self->dest.y * cu_t;
		t0 = QI (F (OFS_RETURN));
		QCPP_CALL (806347, 1, qct::cu_cos);
		cu_ang.y = ((QF (t0) + F (OFS_RETURN)) * 90.0f) + cu_t;
		// cu_d = cu_cos(cu_t * self.dest_z);
		cu_d = qc::cu_cos (cu_t * self->dest.z);
		// cu_ang_z = cu_d * 180;
		cu_ang.z = cu_d * 180.0f;
		// makevectors(cu_ang);
		bi::makevectors (cu_ang);
		// self.pos1 = v_forward * self.cu_width * cu_d;
		v0 = (G->v_forward * self->cu_width) * cu_d;
		self.set (&qfields::pos1, v0);
		// self.pos1_z = v_right_z * self.height;
		QSETF (self, fld::pos1_z, 806365, G->v_right.z * self->height);
		// cu_delta = (self.cu_buddy.origin + self.pos1) - self.origin - self.movedir;
		v0 = E (self->cu_buddy)->origin + self->pos1;
		v0 = v0 - self->origin;
		cu_delta = v0 - self->movedir;
		// cu_wishvel = self.cu_buddy.velocity + cu_delta;
		cu_wishvel = E (self->cu_buddy)->velocity + cu_delta;
		// self.velocity = (self.velocity * 4 + cu_wishvel) * 0.2;
		self.set (&qfields::velocity, ((self->velocity * 4.0f) + cu_wishvel) * 0.200000003f);
		// self.nextthink = cu_localtime(self) + 0.05;
	}
	t0 = QI (qc::cu_localtime (self) + 0.0500000007f);
	self.set (&qfields::nextthink, QF (t0));
	// }
}

// copper/cu_plats.qc:563
void cu_flytrain_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_init);
	// setorigin (self, self.cu_buddy.origin - self.movedir);
	bi::setorigin (self, E (self->cu_buddy)->origin - self->movedir);
	// self.think = cu_flytrain_think;
	self.set (&qfields::think, G->cu_flytrain_think);
	// cu_flytrain_think();
	qc::cu_flytrain_think (self);
	// }
}

// copper/cu_plats.qc:570
void cu_flytrain_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_flytrain_setup);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// self.cu_buddy = spawn();
	self.set (&qfields::cu_buddy, bi::spawn ());
	// self.cu_buddy.spawnflags = self.spawnflags | cu_TRAIN_INHERIT | cu_TRAIN_SMOOTHSPEED; // flytrains always inherit speed
	self->cu_buddy.set (&qfields::spawnflags,
	                    (float)((int)(float)((int)self->spawnflags | (int)G->TRUE_) |
	                            (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// self.cu_buddy.speed = self.speed;
	self->cu_buddy.set (&qfields::speed, self->speed);
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	// if (!self.cu_dmgtime)
	if (!QI (self->cu_dmgtime))
	{
		// self.cu_dmgtime = 0.5;
		self.set (&qfields::cu_dmgtime, 0.5f);
	}
	// self.cu_buddy.pausetime = self.pausetime;
	self->cu_buddy.set (&qfields::pausetime, self->pausetime);
	// self.cu_buddy.health = self.health;
	self->cu_buddy.set (&qfields::health, self->health);
	// self.cu_buddy.sounds = self.sounds;
	self->cu_buddy.set (&qfields::sounds, self->sounds);
	// self.cu_buddy.solid = -1;
	self->cu_buddy.set (&qfields::solid, -1.0f);
	// if (!self.target)
	if (QCPP_SNOT (self->target))
	{
		// cu_dprint3("flytrain without a target at ", vtos(self.origin + self.movedir), " will hover in place\n");
		qc::cu_dprint3 (qstr::flytrain_without_a_target_at,
		                game::Str (QI (bi::vtos (self->origin + self->movedir).bits ())),
		                qstr::will_hover_in_place_nl);
		// self.cu_buddy.enemy = spawn();
		t0 = self->cu_buddy.ofs ();
		Ent (t0).set (&qfields::enemy, bi::spawn ());
		// setorigin(self.cu_buddy.enemy, self.origin + self.movedir);
		bi::setorigin (E (self->cu_buddy)->enemy, self->origin + self->movedir);
		// self.cu_buddy.enemy.classname = "path_corner";
		Ent (E (self->cu_buddy)->enemy).set (&qfields::classname, qstr::path_corner);
		// self.cu_buddy.enemy.wait = -1;
		Ent (E (self->cu_buddy)->enemy).set (&qfields::wait, -1.0f);
	}
	// cu_SUB_CopyTargets(self.cu_buddy);
	qc::cu_SUB_CopyTargets (self, self->cu_buddy);
	// self.cu_buddy.targetname = self.targetname;
	self->cu_buddy.set (&qfields::targetname, self->targetname);
	// self.cu_buddy.owner = self;
	self->cu_buddy.set (&qfields::owner, G->self);
	// cu_SUB_CallAsSelf(cu_func_train_point, self.cu_buddy);
	qc::cu_SUB_CallAsSelf (G->cu_func_train_point, self->cu_buddy);
	// self.cu_buddy.classname = "func_flytrain_ghost";
	self->cu_buddy.set (&qfields::classname, qstr::func_flytrain_ghost);
	// self.cu_buddy.cu_th_stand = cu_train_wait;
	self->cu_buddy.set (&qfields::cu_th_stand, G->cu_train_wait);
	// self.cu_buddy.cu_th_melee = cu_flytrain_ghost_die;
	self->cu_buddy.set (&qfields::cu_th_melee, G->cu_flytrain_ghost_die);
	// self.cu_width = cu_zeroconvertdefault(self.cu_width, 8);
	self.set (&qfields::cu_width, qc::cu_zeroconvertdefault (self->cu_width, 8.0f));
	// self.height = cu_zeroconvertdefault(self.height, 8);
	self.set (&qfields::height, qc::cu_zeroconvertdefault (self->height, 8.0f));
	// self.max_health = 0;
	self.set (&qfields::max_health, 0.0f);
	// self.blocked = cu_flytrain_blocked;
	self.set (&qfields::blocked, G->cu_flytrain_blocked);
	// self.solid = cu_zeroconvertdefault(self.solid, cu_SOLID_BSP);
	self.set (&qfields::solid, qc::cu_zeroconvertdefault (self->solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// if (!self.solid)
	if (!QI (self->solid))
	{
		// self.movetype = cu_MOVETYPE_NOCLIP;
		self.set (&qfields::movetype, G->FL_CLIENT_);
		// else
		// self.movetype = cu_MOVETYPE_PUSH;
	}
	else
	{
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// if (self.health)
		if (self->health != 0.0f)
		{
			// self.max_health = self.health;
			self.set (&qfields::max_health, self->health);
			// self.cu_th_die = cu_flytrain_killed;
			self.set (&qfields::cu_th_die, G->cu_flytrain_killed);
			// self.takedamage = cu_DAMAGE_YES;
			self.set (&qfields::takedamage, G->TRUE_);
		}
		// self.dest_x = 3 + random();
	}
	t0 = QI (3.0f + qbi::random ());
	QSETF (G->self, fld::dest_x, 806527, QF (t0));
	// self.dest_y = 1 + random();
	t0 = QI (1.0f + qbi::random ());
	QSETF (G->self, fld::dest_y, 806531, QF (t0));
	// self.dest_z = 4 + random();
	t0 = QI (4.0f + qbi::random ());
	QSETF (G->self, fld::dest_z, 806535, QF (t0));
	// if (self.speed2 <= 0) self.speed2 = 10;
	if (self->speed2 <= 0.0f)
	{
		self.set (&qfields::speed2, 10.0f);
	}
	// self.dest *= self.speed2;
	v0 = self->dest * self->speed2;
	QSETV3 (G->self, fld::dest_x, 806545, v0);
	// self.lip = random() * 20;
	t0 = QI (qbi::random () * 20.0f);
	self.set (&qfields::lip, QF (t0));
	// self.think = cu_flytrain_init; // wait for buddy to call train_find
	self.set (&qfields::think, G->cu_flytrain_init);
	// self.nextthink = cu_localtime(self) + 0.25; // magic amount of time :|
	t0 = QI (qc::cu_localtime (G->self) + 0.25f);
	self.set (&qfields::nextthink, QF (t0));
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// dprint("in flytrain\n");
	bi::dprint (qstr::in_flytrain_nl);
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe (self, self->model);
	// setmodel (self, self.model);
	bi::setmodel (G->self, self->model);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (G->self, self->mins, self->maxs);
	// self.movedir = (self.mins + self.maxs) * 0.5;
	self.set (&qfields::movedir, (self->mins + self->maxs) * 0.5f);
	// cu_flytrain_setup();
	qc::cu_flytrain_setup ();
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe (self, self->model);
	// setmodel (self, self.model);
	bi::setmodel (G->self, self->model);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (G->self, self->mins, self->maxs);
	// self.classname = "func_flytrain";
	self.set (&qfields::classname, qstr::func_flytrain);
	// self.movedir = '0 0 0';
	self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	// cu_flytrain_setup();
	qc::cu_flytrain_setup ();
	// }
}

// copper/cu_plats.qc:711
void cu_train_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_blocked);
	// VR_CU_ShaftBlocked(other); // QVR: lift shafts kept clear (vr_copper_bridge.qc)
	qc::VR_CU_ShaftBlocked (G->other);
	// if (time < self.cu_attack_finished)
	if (G->time < E (G->self)->cu_attack_finished)
	{
		// return;
		return;
	}
	// self.cu_attack_finished = time + self.cu_dmgtime;
	game::self ().set (&qfields::cu_attack_finished, G->time + E (G->self)->cu_dmgtime);
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// }
}

// copper/cu_plats.qc:720
void cu_train_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_killed);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E (G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// cu_activator = cu_damage_attacker;
	G->cu_activator = G->cu_damage_attacker;
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// cu_train_use();
	qc::cu_train_use ();
	// }
}

// copper/cu_plats.qc:728
void cu_train_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_lock);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_LOCKED);
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		// if (self.max_health)
		if (!(self->max_health != 0.0f))
		{
			return;
		}
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// }
		return;
	}
	// self.cu_customflags |= cu_CFL_LOCKED;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.takedamage = cu_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// }
}

// copper/cu_plats.qc:746
void cu_train_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_off);
	// self.state = cu_STATE_OFF;
	self.set (&qfields::state, 0.0f);
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// if (self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// }
}

// copper/cu_plats.qc:756
void cu_train_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_on);
	float t1;
	int t0;
	// self.state = cu_STATE_ON;
	self.set (&qfields::state, G->TRUE_);
	// if (self.max_health && !(self.spawnflags & cu_TRAIN_TOGGLE))
	t0 = QI (self->max_health);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (QF (t0) && t1)
	{
		// self.takedamage = cu_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
	}
	// }
}

// copper/cu_plats.qc:763
void cu_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_use);
	float t1;
	int t0;
	glm::vec3 v0;
	// self.aiment = cu_activator; // .enemy is used so we store activating player here
	game::self ().set (&qfields::aiment, G->cu_activator);
	// if ((self.spawnflags & cu_TRAIN_TOGGLE) && (self.origin + self.movedir) != self.enemy.origin)
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		v0 = E (G->self)->origin + E (G->self)->movedir;
		t1 = qvne (v0, E (E (G->self)->enemy)->origin);
	}
	if (QF (t0) && t1)
	{
		// if (self.state == cu_STATE_ON)
		if (E (G->self)->state == G->TRUE_)
		{
			// cu_train_off();
			qc::cu_train_off (game::self ());
			// self.velocity = cu_VEC_ORIGIN;
			game::self ().set (&qfields::velocity, G->VEC_ORIGIN_);
			// self.nextthink = 0;
			game::self ().set (&qfields::nextthink, 0.0f);
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
			// return;
			return;
		}
		// cu_train_on();
		qc::cu_train_on (game::self ());
		// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise1.bits ())), 1.0f, G->TRUE_);
		// if (self.pos2)
		if (!qvnot (E (G->self)->pos2))
		{
			// cu_SUB_CalcMoveCurveSeg();
			qc::cu_SUB_CalcMoveCurveSeg ();
			// return;
			return;
		}
		// cu_SUB_CalcMove (self.enemy.origin - self.movedir, self.speed, self.cu_th_stand);
		qc::cu_SUB_CalcMove (game::self (),
		                     E (E (G->self)->enemy)->origin - E (G->self)->movedir,
		                     E (G->self)->speed,
		                     game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
		// return;
		return;
	}
	// if (self.state == cu_STATE_ON) // already activated
	if (E (G->self)->state == G->TRUE_)
	{
		// return;
		return;
	}
	// cu_train_next();
	qc::cu_train_next ();
	// }
}

// copper/cu_plats.qc:793
void cu_train_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_wait);
	int cu_corner;
	// entity cu_corner = self.enemy;
	cu_corner = E (G->self)->enemy.ofs ();
	// if (cu_corner.wait)
	if (E (cu_corner)->wait != 0.0f)
	{
		// self.wait = cu_corner.wait;
		game::self ().set (&qfields::wait, E (cu_corner)->wait);
		// else
		// self.wait = self.pausetime;
	}
	else
	{
		game::self ().set (&qfields::wait, E (G->self)->pausetime);
		// cu_activator = self.aiment;
	}
	G->cu_activator = E (G->self)->aiment;
	// if (cu_activator.classname != "player")
	if (QI (QCPP_SNE (E (G->cu_activator)->classname, qstr::player)))
	{
		// cu_activator = cu_get_closest_client();
		G->cu_activator = qc::cu_get_closest_client (game::self ());
		// self.aiment = cu_activator;
		game::self ().set (&qfields::aiment, G->cu_activator);
	}
	// cu_SUB_UseTargetsAlt(cu_target2);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
	// if (self.wait == -1)
	if (E (G->self)->wait == -1.0f)
	{
		// cu_train_off();
		qc::cu_train_off (game::self ());
		// self.use = cu_train_use;
		game::self ().set (&qfields::use, G->cu_train_use);
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
		// else if (self.wait > 0)
	}
	else if (E (G->self)->wait > 0.0f)
	{
		// cu_train_off(); // allow triggering while waiting
		qc::cu_train_off (game::self ());
		// self.think = cu_train_next;
		game::self ().set (&qfields::think, G->cu_train_next);
		// self.nextthink = cu_localtime(self) + self.wait;
		F (OFS_RETURN) = qc::cu_localtime (G->self);
		game::self ().set (&qfields::nextthink, F (OFS_RETURN) + E (G->self)->wait);
		// if (self.wait > 0.1)
		if (E (G->self)->wait > 0.100000001f)
		{
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
		}
		// else  // self.wait is 0 or a garbage value
		// cu_train_next();
	}
	else
	{
		qc::cu_train_next ();
		// cu_SUB_UseEntTargets(cu_corner);
	}
	qc::cu_SUB_UseEntTargets (Ent (cu_corner));
	// }
}

// copper/cu_plats.qc:835
void cu_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_train_next);
	float cu_dspeed, cu_segs;
	int cu_ctrl = I (77413); // (read before written on a path: the VM's slot)
	int cu_corner, t0, t1;
	glm::vec3 cu_travel, v0;
	// cu_corner = cu_findunlockedtarget(self.enemy, world);
	cu_corner = qc::cu_findunlockedtarget (Ent (QI (E (G->self)->enemy.bits ())), G->world).ofs ();
	// if (!cu_corner)
	if (!cu_corner)
	{
		// dprint("train_next: no next target\n");
		bi::dprint (qstr::train_next_no_next_target_nl);
		// if (self.cu_th_melee)
		if (E (G->self)->cu_th_melee)
		{
			// self.cu_th_melee();
			QCALLD (E (G->self)->cu_th_melee);
			// else
			// remove(self);
		}
		else
		{
			bi::remove (G->self);
			// cu_SUB_UseTargetsAlt(cu_target4);
		}
		qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
		// return;
		return;
	}
	// self.cu_oldenemy = self.enemy;
	t1 = QCPP_ADDRESS (G->self, fld::cu_oldenemy, 806815);
	QCPP_STOREP (t1, E (G->self)->enemy);
	// if (cu_corner.spawnflags & 16)
	if ((float)((int)E (cu_corner)->spawnflags & (int)16.0f) != 0.0f)
	{
		// cu_ctrl = cu_corner;
		cu_ctrl = cu_corner;
		// cu_corner = cu_findunlockedtarget(cu_ctrl, world);
		cu_corner = qc::cu_findunlockedtarget (Ent (cu_ctrl), G->world).ofs ();
		// if (!cu_corner)
		if (!cu_corner)
		{
			// dprint("train_next: no next target after curve point\n");
			bi::dprint (qstr::train_next_no_next_target_after);
			// if (self.cu_th_melee)
			if (E (G->self)->cu_th_melee)
			{
				// self.cu_th_melee();
				QCALLD (E (G->self)->cu_th_melee);
				// else
				// remove(self);
			}
			else
			{
				bi::remove (G->self);
				// cu_SUB_UseTargetsAlt(cu_target4);
			}
			qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
			// return;
			return;
		}
		// self.enemy = cu_corner;
	}
	game::self ().set (&qfields::enemy, Ent (cu_corner));
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
	// cu_train_on();
	qc::cu_train_on (game::self ());
	// if (self.cu_oldenemy.speed == -1)
	if (E (E (G->self)->cu_oldenemy)->speed == -1.0f)
	{
		// setorigin(self, cu_corner.origin - self.movedir);
		bi::setorigin (G->self, E (cu_corner)->origin - E (G->self)->movedir);
		// self.teleport_time = time;
		game::self ().set (&qfields::teleport_time, G->time);
		// self.cu_th_stand();
		QCALLD (E (G->self)->cu_th_stand);
		// return;
		return;
	}
	// else if (self.cu_oldenemy.speed > 0 && self.spawnflags & cu_TRAIN_INHERIT)
	t0 = QI (E (E (G->self)->cu_oldenemy)->speed > 0.0f);
	if (t0)
	{
		t1 = QI ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_));
	}
	if (QF (t0) && QF (t1))
	{
		// self.speed = self.cu_oldenemy.speed;
		game::self ().set (&qfields::speed, E (E (G->self)->cu_oldenemy)->speed);
	}
	// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise1.bits ())), 1.0f, G->TRUE_);
	// if (cu_ctrl)
	if (cu_ctrl)
	{
		// if ((self.spawnflags & cu_TRAIN_INHERIT) && (self.spawnflags & cu_TRAIN_SMOOTHSPEED) && cu_corner.speed > 0)
		t0 = QI ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_));
		t1 = QI (QF (t0) != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (E (cu_corner)->speed > 0.0f);
		}
		if (QF (t0) && QF (t1))
		{
			// cu_dspeed = cu_corner.speed;
			cu_dspeed = E (cu_corner)->speed;
			// else
			// cu_dspeed = self.speed;
		}
		else
		{
			cu_dspeed = E (G->self)->speed;
			// if (cu_ctrl.count)
		}
		if (E (cu_ctrl)->count != 0.0f)
		{
			// cu_segs = cu_ctrl.count;
			cu_segs = E (cu_ctrl)->count;
			// else
			// cu_segs = ceil(6 * cu_bez_lenApprox(self.origin + self.movedir, cu_ctrl.origin, cu_corner.origin) / ((self.speed + cu_dspeed) / 2));
		}
		else
		{
			t0 = QI (6.0f * qc::cu_bez_lenApprox (E (G->self)->origin + E (G->self)->movedir,
			                                      E (cu_ctrl)->origin,
			                                      E (cu_corner)->origin));
			cu_segs = qbi::ceil (QF (t0) / ((E (G->self)->speed + cu_dspeed) / 2.0f));
			// cu_SUB_CalcMoveCurve(cu_corner.origin - self.movedir, cu_ctrl.origin - self.movedir, cu_segs, self.speed, cu_dspeed, self.cu_th_stand);
		}
		v0 = E (cu_corner)->origin - E (G->self)->movedir;
		qc::cu_SUB_CalcMoveCurve (v0,
		                          E (cu_ctrl)->origin - E (G->self)->movedir,
		                          cu_segs,
		                          E (G->self)->speed,
		                          cu_dspeed,
		                          game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
		// return;
		return;
	}
	// if ((self.spawnflags & cu_TRAIN_INHERIT) && (self.spawnflags & cu_TRAIN_SMOOTHSPEED) && self.enemy.speed > 0)
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_));
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (E (G->self)->enemy)->speed > 0.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// vector cu_travel = (cu_corner.origin - self.movedir) - self.origin;
		v0 = E (cu_corner)->origin - E (G->self)->movedir;
		cu_travel = v0 - E (G->self)->origin;
		// cu_segs = cu_max( 2, floor( vlen(cu_travel) / 64 ) ); // pick an intelligent segment count
		cu_segs = qc::cu_max (2.0f, qbi::floor (qbi::vlen (cu_travel) / 64.0f));
		// cu_SUB_CalcMoveCurve(cu_corner.origin - self.movedir, self.origin + cu_travel * 0.5, cu_segs, self.speed, self.enemy.speed, self.cu_th_stand);
		v0 = E (cu_corner)->origin - E (G->self)->movedir;
		qc::cu_SUB_CalcMoveCurve (v0,
		                          E (G->self)->origin + (cu_travel * 0.5f),
		                          cu_segs,
		                          E (G->self)->speed,
		                          E (E (G->self)->enemy)->speed,
		                          game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
		// }
		return;
	}
	// cu_SUB_CalcMove (cu_corner.origin - self.movedir, self.speed, self.cu_th_stand);
	qc::cu_SUB_CalcMove (game::self (),
	                     E (cu_corner)->origin - E (G->self)->movedir,
	                     E (G->self)->speed,
	                     game::Fn (QI (E (G->self)->cu_th_stand.bits ())));
	// }
}

// copper/cu_plats.qc:913
void cu_func_train_find ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_train_find);
	float t1;
	int t0;
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// self.enemy = cu_findunlockedtarget(self, world);
		I (OFS_RETURN) = qc::cu_findunlockedtarget (G->self, G->world).ofs ();
		game::self ().set (&qfields::enemy, Ent (I (OFS_RETURN)));
	}
	// setorigin (self, self.enemy.origin - self.movedir);
	bi::setorigin (G->self, E (E (G->self)->enemy)->origin - E (G->self)->movedir);
	// if ((self.spawnflags & cu_TRAIN_INHERIT) && self.enemy.speed > 0)
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = E (E (G->self)->enemy)->speed > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// self.speed = self.enemy.speed;
		game::self ().set (&qfields::speed, E (E (G->self)->enemy)->speed);
	}
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ (E (G->self)->targetname, G->cu_string_null))
	{
		// cu_train_wait(); // still go through wait in case we start at a wait -1 corner
		qc::cu_train_wait ();
	}
	// }
}

// copper/cu_plats.qc:928
void cu_func_train_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_train_setup);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// if (!self.target && !self.enemy)
	t0 = QCPP_SNOT (self->target);
	if (QI (t0))
	{
		t1 = QI (QCPP_ENOT (self->enemy));
	}
	if (t0 && QF (t1))
	{
		// objerror("func_train without a target");
		bi::objerror (qstr::func_train_without_a_target);
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	// if (!self.cu_dmgtime)
	if (!QI (self->cu_dmgtime))
	{
		// self.cu_dmgtime = 0.5;
		self.set (&qfields::cu_dmgtime, 0.5f);
	}
	// self.pausetime = cu_zeroconvertdefault(self.pausetime, 0.1);
	self.set (&qfields::pausetime, qc::cu_zeroconvertdefault (self->pausetime, 0.100000001f));
	// self.wait = 0; // this is american mcgee's fault
	self.set (&qfields::wait, 0.0f);
	// cu_train_sounds();
	qc::cu_train_sounds (self);
	// self.solid = cu_zeroconvertdefault(self.solid, cu_SOLID_BSP);
	self.set (&qfields::solid, qc::cu_zeroconvertdefault (self->solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// if (!self.solid)
	if (!QI (self->solid))
	{
		// self.movetype = cu_MOVETYPE_NOCLIP;
		self.set (&qfields::movetype, G->FL_CLIENT_);
		// else
		// self.movetype = cu_MOVETYPE_PUSH;
	}
	else
	{
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.blocked = cu_train_blocked;
	}
	self.set (&qfields::blocked, G->cu_train_blocked);
	// self.use = cu_train_use;
	self.set (&qfields::use, G->cu_train_use);
	// self.cu_lock = cu_train_lock;
	self.set (&qfields::cu_lock, G->cu_train_lock);
	// self.classname = "train";
	self.set (&qfields::classname, qstr::train);
	// self.max_health = 0;
	self.set (&qfields::max_health, 0.0f);
	// if (self.health)
	if (self->health != 0.0f)
	{
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.cu_th_die = cu_train_killed;
		self.set (&qfields::cu_th_die, G->cu_train_killed);
		// self.takedamage = cu_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// cu_train_off();
	qc::cu_train_off (self);
	// self.think = cu_func_train_find;
	self.set (&qfields::think, G->cu_func_train_find);
	// self.nextthink = cu_localtime(self) + 0.1;
	t0 = qc::cu_localtime (self) + 0.100000001f;
	self.set (&qfields::nextthink, t0);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_func_train_setup();
	qc::cu_func_train_setup (self);
	// self.cu_th_stand = cu_train_wait;
	self.set (&qfields::cu_th_stand, G->cu_train_wait);
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe (self, self->model);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// self.movedir = self.mins;
	self.set (&qfields::movedir, self->mins);
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_func_train_setup();
	qc::cu_func_train_setup (self);
	// self.cu_th_stand = cu_train_wait;
	self.set (&qfields::cu_th_stand, G->cu_train_wait);
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe (self, self->model);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// setsize (self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// self.movedir = cu_VEC_ORIGIN;
	self.set (&qfields::movedir, G->VEC_ORIGIN_);
	// }
}

// copper/cu_plats.qc:1114
void cu_func_bobbing_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_blocked);
	float t0;
	// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_CRUSH);
	qc::cu_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// if (self.spawnflags & cu_SFLAG_BOB_CRUSHER) // don't reverse
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return;
		return;
	}
	// self.delay = (self.delay * -1) + 1 + (self.cu_length / self.wait);
	t0 = ((E (G->self)->delay * -1.0f) + 1.0f) + (E (G->self)->cu_length / E (G->self)->wait);
	game::self ().set (&qfields::delay, t0);
	// self.cu_search_time = time - self.delay * self.wait - self.cu_length;
	t0 = G->time - (E (G->self)->delay * E (G->self)->wait);
	t0 = t0 - E (G->self)->cu_length;
	game::self ().set (&qfields::cu_search_time, t0);
	// cu_func_bobbing_think();
	qc::cu_func_bobbing_think (game::self ());
	// }
}

// copper/cu_plats.qc:1135
void cu_func_bobbing_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_use);
	int t0;
	// self.think = cu_func_bobbing_think;
	game::self ().set (&qfields::think, G->cu_func_bobbing_think);
	// if (self.state == 2) // a future stop was requested but we never reached it
	if (E (G->self)->state == 2.0f)
	{
		// self.state = 1;  // go back to being plain old 'on'
		game::self ().set (&qfields::state, 1.0f);
		// else
		// self.state = !self.state;
	}
	else
	{
		game::self ().set (&qfields::state, !E (G->self)->state);
		// if (self.state) // start immediately
	}
	if (E (G->self)->state != 0.0f)
	{
		// self.cu_search_time = time - self.delay * self.wait;
		t0 = QI (G->time - (E (G->self)->delay * E (G->self)->wait));
		game::self ().set (&qfields::cu_search_time, QF (t0));
		// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM); // move
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise1.bits ())), 1.0f, G->TRUE_);
		// self.think();
		QCALLD (E (G->self)->think);
		// return;
		return;
	}
	// if (self.spawnflags & cu_SFLAG_BOB_STOP) // stop at an apex, not immediately
	if ((float)((int)E (G->self)->spawnflags & (int)G->SVC_FOUNDSECRET_) != 0.0f)
	{
		// self.state = 2;
		game::self ().set (&qfields::state, 2.0f);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM); // cut off move sound with stop sound
	qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
	// self.nextthink = 0;
	game::self ().set (&qfields::nextthink, 0.0f);
	// }
}

// copper/cu_plats.qc:1163
glm::vec3 cu_func_bobbing_pos (Ent self, float cu_phase)
{
	const FnFrame frame (fnum::cu_func_bobbing_pos);
	float cu_cosD, t0;
	glm::vec3 cu_pos;
	// cu_cosD = (1 - cu_cos(360 * cu_phase)) / 2; // flip -1/1 and scale to 0-1
	t0 = 1.0f - qc::cu_cos (360.0f * cu_phase);
	cu_cosD = t0 / 2.0f;
	// cu_pos = self.pos1 + (cu_cosD * (self.pos2 - self.pos1));
	cu_pos = self->pos1 + (cu_cosD * (self->pos2 - self->pos1));
	// return cu_pos;
	return cu_pos;
}

// copper/cu_plats.qc:1173
void cu_func_bobbing_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_think);
	float cu_stop = F (77425); // (read before written on a path: the VM's slot)
	float cu_phase, cu_atLow, cu_atHigh, t0;
	glm::vec3 cu_dst, v0;
	// if (!self.state)
	if (!QI (self->state))
	{
		// self.velocity = cu_VEC_ORIGIN;
		self.set (&qfields::velocity, G->VEC_ORIGIN_);
		// return;
		return;
	}
	// cu_phase = ((time - self.cu_search_time) / self.wait) % 1;
	cu_phase = qc::mod ((G->time - self->cu_search_time) / self->wait, 1.0f);
	// if (cu_phase < self.delay)
	if (cu_phase < self->delay)
	{
		// cu_phase += 1; // don't wrap yet
		cu_phase = cu_phase + 1.0f;
	}
	// cu_atLow = (self.delay < 0.5 && cu_phase >= 0.5);
	cu_atLow = (self->delay < 0.5f) && (cu_phase >= 0.5f);
	// cu_atHigh = (self.delay < 1 && cu_phase >= 1);
	cu_atHigh = (self->delay < 1.0f) && (cu_phase >= 1.0f);
	// if (self.state == 2) // stop at our earliest convenience
	if (self->state == 2.0f)
	{
		// if (cu_atLow && (self.spawnflags & cu_SFLAG_BOB_STOPLOW))
		t0 = cu_atLow != 0.0f;
		if (QI (t0))
		{
			t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		if (cu_atLow && t0)
		{
			// cu_phase = 0.5;
			cu_phase = 0.5f;
			// cu_stop = cu_TRUE;
			cu_stop = G->TRUE_;
			// else if (cu_atHigh && (self.spawnflags & cu_SFLAG_BOB_STOPHI))
		}
		else
		{
			t0 = cu_atHigh != 0.0f;
			if (QI (t0))
			{
				t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			}
			if (cu_atHigh && t0)
			{
				// cu_phase = 0;
				cu_phase = 0.0f;
				// cu_stop = cu_TRUE;
				cu_stop = G->TRUE_;
				// else if (self.spawnflags & cu_SFLAG_BOB_STOPMID)
			}
			else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// if (self.delay < 0.25 && cu_phase >= 0.25)
				if ((self->delay < 0.25f) && (cu_phase >= 0.25f))
				{
					// cu_phase = 0.25;
					cu_phase = 0.25f;
					// cu_stop = cu_TRUE;
					cu_stop = G->TRUE_;
					// else if (self.delay < 0.75 && cu_phase >= 0.75)
				}
				else if ((self->delay < 0.75f) && (cu_phase >= 0.75f))
				{
					// cu_phase = 0.75;
					cu_phase = 0.75f;
					// cu_stop = cu_TRUE;
					cu_stop = G->TRUE_;
				}
				// else if ( cu_atLow || cu_atHigh )
			}
		}
	}
	else if (cu_atLow || cu_atHigh)
	{
		// sound (self, cu_CHAN_VOICE, self.noise1, 1, cu_ATTN_NORM); // move
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, 1.0f, G->TRUE_);
		// sound (self, cu_CHAN_BODY, self.noise, 1, cu_ATTN_NORM); // stop
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, self->noise, 1.0f, G->TRUE_);
	}
	// if (cu_stop)
	if (cu_stop != 0.0f)
	{
		// self.state = 0;
		self.set (&qfields::state, 0.0f);
		// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM); // cut off move sound with stop sound
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	}
	// self.delay = cu_phase;
	self.set (&qfields::delay, cu_phase);
	// if (self.delay > 1) // now we can wrap
	if (self->delay > 1.0f)
	{
		// self.delay -= 1;
		self.set (&qfields::delay, self->delay - 1.0f);
	}
	// cu_dst = cu_func_bobbing_pos(cu_phase);
	cu_dst = qc::cu_func_bobbing_pos (self, cu_phase);
	// self.velocity = (cu_dst - self.origin) / self.cu_length;
	v0 = (cu_dst - self->origin) * (1.0f / self->cu_length);
	self.set (&qfields::velocity, v0);
	// self.nextthink = self.ltime + self.cu_length;
	t0 = self->ltime + self->cu_length;
	self.set (&qfields::nextthink, t0);
	// }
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
	float t0;
	glm::vec3 v0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe (self, self->model);
	// cu_train_sounds();
	qc::cu_train_sounds (self);
	// cu_SetMovedir();
	qc::cu_SetMovedir (self);
	// if (!self.distance)
	if (!QI (self->distance))
	{
		// self.distance = 64;
		self.set (&qfields::distance, 64.0f);
	}
	// if (self.wait <= 0)
	if (self->wait <= 0.0f)
	{
		// self.wait = 4;
		self.set (&qfields::wait, 4.0f);
	}
	// self.dmg = cu_zeroconvertdefault(self.dmg, 2);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 2.0f));
	// if (!self.pos1 && !self.pos2)
	if (qvnot (self->pos1) && qvnot (self->pos2))
	{
		// self.pos1 = self.origin + self.distance * 0.5 * self.movedir;
		v0 = self->origin + ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos1, v0);
		// self.pos2 = self.origin - self.distance * 0.5 * self.movedir;
		v0 = self->origin - ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos2, v0);
	}
	// self.cu_length = cu_min(0.1, self.wait / 6);
	self.set (&qfields::cu_length, qc::cu_min (0.100000001f, self->wait / 6.0f));
	// if (self.spawnflags & 128)
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		// self.use = cu_func_bobbing_spawn;
		self.set (&qfields::use, G->cu_func_bobbing_spawn);
		// }
		return;
	}
	// cu_func_bobbing_spawn();
	qc::cu_func_bobbing_spawn (self);
	// }
}

// copper/cu_plats.qc:1316
void cu_func_bobbing_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_bobbing_spawn);
	// if (!(self.spawnflags & cu_START_OFF))
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.think = cu_func_bobbing_use;
		self.set (&qfields::think, G->cu_func_bobbing_use);
		// self.nextthink = 0.3; // wait for items and monsters to rest on it
		self.set (&qfields::nextthink, 0.300000012f);
	}
	// self.use = cu_func_bobbing_use;
	self.set (&qfields::use, G->cu_func_bobbing_use);
	// self.blocked = cu_func_bobbing_blocked;
	self.set (&qfields::blocked, G->cu_func_bobbing_blocked);
	// self.solid = cu_zeroconvertdefault(self.solid, cu_SOLID_BSP);
	self.set (&qfields::solid, qc::cu_zeroconvertdefault (self->solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// if (!self.solid)
	if (!QI (self->solid))
	{
		// self.movetype = cu_MOVETYPE_NOCLIP;
		self.set (&qfields::movetype, G->FL_CLIENT_);
		// else
		// self.movetype = cu_MOVETYPE_PUSH;
	}
	else
	{
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// setmodel (self, self.model);
	}
	bi::setmodel (self, self->model);
	// setsize (self, self.mins, self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// setorigin (self, cu_func_bobbing_pos(self.delay));
	QSETV (OFS_RETURN, qc::cu_func_bobbing_pos (self, self->delay));
	bi::setorigin (self, QV (OFS_RETURN));
	// }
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
	// void() cu_func_bobbing_point = {cu_func_bobbing();}
	qc::cu_func_bobbing (self);
}

// copper/cu_plats.qc:1370
void cu_teleball_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleball_init);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.spawnflags -= 1;
		self.set (&qfields::spawnflags, self->spawnflags - 1.0f);
		// setmodel (self, "progs/teleport.mdl");
		bi::setmodel (self, qstr::progs_teleport_mdl);
		// setsize (self, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
		bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// self.avelocity = 50 * cu_Vector(cu_crandom(), cu_crandom(), cu_crandom());
	t0 = qc::cu_crandom ();
	t1 = QI (qc::cu_crandom ());
	F (OFS_RETURN) = qc::cu_crandom ();
	v0 = 50.0f * qc::cu_Vector (t0, QF (t1), F (OFS_RETURN));
	self.set (&qfields::avelocity, v0);
	// self.use = cu_SUB_Null;
	self.set (&qfields::use, G->cu_SUB_Null);
	// }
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
	float t0;
	int cu_path;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// precache_model2 ("progs/teleport.mdl");
	bi::precache_model2 (qstr::progs_teleport_mdl);
	// setorigin (self, self.origin);
	bi::setorigin (G->self, self->origin);
	// entity cu_path = spawn();
	cu_path = bi::spawn ().ofs ();
	// setorigin(cu_path, self.origin);
	bi::setorigin (Ent (cu_path), self->origin);
	// cu_path.classname = "path_corner";
	Ent (cu_path).set (&qfields::classname, qstr::path_corner);
	// cu_path.targetname = vtos(self.origin); // dumb, but unique!
	Ent (cu_path).set (&qfields::targetname, bi::vtos (self->origin));
	// cu_path.target = self.target;
	Ent (cu_path).set (&qfields::target, self->target);
	// self.target = cu_path.targetname;
	self.set (&qfields::target, E (cu_path)->targetname);
	// if (!self.speed) self.speed = 100;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	// self.speed2 /= 6; // old teletrains have old dumb speed2 values from old dumb fly code
	self.set (&qfields::speed2, self->speed2 / 6.0f);
	// self.pausetime = -1;
	self.set (&qfields::pausetime, -1.0f);
	// self.solid = -1;
	self.set (&qfields::solid, -1.0f);
	// cu_flytrain_setup();
	qc::cu_flytrain_setup ();
	// self.movetype = cu_MOVETYPE_NOCLIP; // for avelocity
	self.set (&qfields::movetype, G->FL_CLIENT_);
	// if (!(self.spawnflags & 1))
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		// cu_teleball_init();
		qc::cu_teleball_init (self);
		// setmodel (self, "progs/teleport.mdl");
		bi::setmodel (G->self, qstr::progs_teleport_mdl);
		// setsize (self, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
		bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// }
		return;
	}
	// self.use = cu_teleball_init;
	self.set (&qfields::use, G->cu_teleball_init);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_plat_try_find_trigger ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_plat_try_find_trigger (game::self ());
}
void cu_plat_spawn_inside_trigger ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_spawn_inside_trigger (game::self ());
	QCPP_DONEG ();
}
void cu_plat_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_hit_top ();
	QCPP_DONEG ();
}
void cu_plat_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_hit_bottom ();
	QCPP_DONEG ();
}
void cu_plat_go_down ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_go_down ();
	QCPP_DONEG ();
}
void cu_plat_go_up ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_go_up ();
	QCPP_DONEG ();
}
void cu_plat_can_go ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_plat_can_go ();
}
void cu_plat_check_other_clients ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_plat_check_other_clients ();
}
void cu_plat_center_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_center_touch ();
	QCPP_DONEG ();
}
void cu_plat_trigger_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_trigger_use ();
	QCPP_DONEG ();
}
void cu_plat_crush ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_crush ();
	QCPP_DONEG ();
}
void cu_plat_force ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_force (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_plat_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_use ();
	QCPP_DONEG ();
}
void cu_plat_lock ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_lock (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_plat_finalize ()
{
	float* const qg = qcvm->globals;
	qc::cu_plat_finalize (game::self ());
	QCPP_DONEG ();
}
void cu_func_plat ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_plat (game::self ());
	QCPP_DONEG ();
}
void cu_train_sounds ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_sounds (game::self ());
	QCPP_DONEG ();
}
void cu_flytrain_ghost_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_ghost_die ();
	QCPP_DONEG ();
}
void cu_flytrain_ghost_resume ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_ghost_resume ();
	QCPP_DONEG ();
}
void cu_flytrain_ghost_blocked ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_ghost_blocked (game::self ());
	QCPP_DONEG ();
}
void cu_flytrain_blocked ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_blocked ();
	QCPP_DONEG ();
}
void cu_flytrain_killed ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_killed ();
	QCPP_DONEG ();
}
void cu_flytrain_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_think (game::self ());
	QCPP_DONEG ();
}
void cu_flytrain_init ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_init (game::self ());
	QCPP_DONEG ();
}
void cu_flytrain_setup ()
{
	float* const qg = qcvm->globals;
	qc::cu_flytrain_setup ();
	QCPP_DONEG ();
}
void cu_func_flytrain ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_flytrain ();
	QCPP_DONEG ();
}
void cu_func_flytrain_point ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_flytrain_point ();
	QCPP_DONEG ();
}
void cu_train_blocked ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_blocked ();
	QCPP_DONEG ();
}
void cu_train_killed ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_killed ();
	QCPP_DONEG ();
}
void cu_train_lock ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_lock (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_train_off ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_off (game::self ());
	QCPP_DONEG ();
}
void cu_train_on ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_on (game::self ());
	QCPP_DONEG ();
}
void cu_train_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_use ();
	QCPP_DONEG ();
}
void cu_train_wait ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_wait ();
	QCPP_DONEG ();
}
void cu_train_next ()
{
	float* const qg = qcvm->globals;
	qc::cu_train_next ();
	QCPP_DONEG ();
}
void cu_func_train_find ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_train_find ();
	QCPP_DONEG ();
}
void cu_func_train_setup ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_train_setup (game::self ());
	QCPP_DONEG ();
}
void cu_func_train ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_train (game::self ());
	QCPP_DONEG ();
}
void cu_func_train_point ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_train_point (game::self ());
	QCPP_DONEG ();
}
void cu_func_bobbing_blocked ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_bobbing_blocked ();
	QCPP_DONEG ();
}
void cu_func_bobbing_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_bobbing_use ();
	QCPP_DONEG ();
}
void cu_func_bobbing_pos ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_func_bobbing_pos (game::self (), F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void cu_func_bobbing_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_bobbing_think (game::self ());
	QCPP_DONEG ();
}
void cu_func_bobbing ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_bobbing (game::self ());
	QCPP_DONEG ();
}
void cu_func_bobbing_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_bobbing_spawn (game::self ());
	QCPP_DONEG ();
}
void cu_func_bobbing_point ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_bobbing_point (game::self ());
	QCPP_DONEG ();
}
void cu_teleball_init ()
{
	float* const qg = qcvm->globals;
	qc::cu_teleball_init (game::self ());
	QCPP_DONEG ();
}
void cu_misc_teleporttrain ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_teleporttrain ();
	QCPP_DONEG ();
}
} // namespace qct
