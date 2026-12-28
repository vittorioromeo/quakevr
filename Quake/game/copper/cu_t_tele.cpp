// cu_t_tele.cpp -- the game code of QuakeC's copper/cu_t_tele.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_t_tele.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int dest_z = 504;
constexpr int classname = 28;
constexpr int ideal_yaw = 85;
constexpr int count = 527;
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_teleport_flash = 22450;
constexpr int cu_teleport_flasher = 22451;
constexpr int cu_teleport_flash_delay = 22452;
constexpr int cu_teleport_enter_limbo = 22453;
constexpr int cu_teleport_exit_limbo = 22454;
constexpr int cu_teleport_limbo_think = 22455;
constexpr int cu_teleport_check_for_client = 22456;
constexpr int cu_teleport = 22457;
constexpr int cu_tpush_touch = 22458;
constexpr int cu_spawn_tpush = 22459;
constexpr int cu_tdeath_touch = 22460;
constexpr int cu_spawn_tdeath = 22461;
constexpr int cu_teleport_touch = 22462;
constexpr int cu_info_teleport_destination = 22463;
constexpr int cu_teleport_target_acton = 22464;
constexpr int cu_teleport_target_check = 22465;
constexpr int cu_teleport_target_use = 22466;
constexpr int cu_info_teleport_target = 22467;
constexpr int cu_teleport_hum = 22468;
constexpr int cu_teleport_use = 22469;
constexpr int cu_teleport_reactivate = 22470;
constexpr int cu_trigger_teleport_setup = 22471;
constexpr int cu_trigger_teleport = 22472;
constexpr int cu_trigger_teleport_box = 22473;
constexpr int cu_SUB_Null = 21828;
constexpr int cu_SUB_Remove = 21829;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm act_on_targets_with_no_target {75950}; // "act_on_targets with no target set"
constexpr game::StrImm ambience_hum1_wav {56864}; // "ambience/hum1.wav"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm info_notnull {75682}; // "info_notnull"
constexpr game::StrImm info_teleport_destination {59625}; // "info_teleport_destination"
constexpr game::StrImm info_teleport_target {75946}; // "info_teleport_target"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm misc_teleporttrain {62003}; // "misc_teleporttrain"
constexpr game::StrImm no_target {56863}; // "no target"
constexpr game::StrImm no_targetname {56862}; // "no targetname"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_eyes_mdl {56552}; // "progs/eyes.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm teleport_target_is_locked_not {75949}; // "  teleport_target is locked: not teleporting\n"
constexpr game::StrImm teleporter_couldn_t_find_target {75948}; // "teleporter couldn't find target"
constexpr game::StrImm telepush {75947}; // "telepush"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_t_tele.qc:28
void cu_teleport_flash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_flash);
	int cu_snd;
	float cu_v = qbi::random () * 5.0f;
	if (cu_v < 1.0f)
	{
		cu_snd = qstr::misc_r_tele1_wav.id ();
	}
	else if (cu_v < 2.0f)
	{
		cu_snd = qstr::misc_r_tele2_wav.id ();
	}
	else if (cu_v < 3.0f)
	{
		cu_snd = qstr::misc_r_tele3_wav.id ();
	}
	else if (cu_v < 4.0f)
	{
		cu_snd = qstr::misc_r_tele4_wav.id ();
	}
	else
	{
		cu_snd = qstr::misc_r_tele5_wav.id ();
	}
	qc::sound (self, qk::CHAN_VOICE, Str (cu_snd), 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
}

// copper/cu_t_tele.qc:58
void cu_teleport_flasher (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_flasher);
	qc::cu_teleport_flash (self);
	bi::remove (self);
}

// copper/cu_t_tele.qc:64
void cu_teleport_flash_delay (Ent self, float cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_flash_delay);
	if (cu_d != 0.0f)
	{
		int cu_flash = bi::spawn ().ofs ();
		bi::setorigin (Ent (cu_flash), self->origin);
		Ent (cu_flash).set (&qfields::think, game::Fn (fnum::cu_teleport_flasher));
		Ent (cu_flash).set (&qfields::nextthink, G->time + cu_d);
		return;
	}
	qc::cu_teleport_flash (self);
}

// copper/cu_t_tele.qc:95
void cu_teleport_enter_limbo (Ent cu_client, Ent cu_dst, float cu_tfog, float cu_nofwd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_enter_limbo);
	// remove powerups to clear glows/tints
	qc::cu_ClearItemEffects (cu_client);
	qc::cu_TintScreen (cu_client, 255.0f);
	cu_client.set (&qfields::flags, (float)((int)E (cu_client)->flags | (int)qk::FL_NOTARGET));
	cu_client.set (&qfields::cu_customflags, (float)((int)E (cu_client)->cu_customflags | (int)qk::cu_CFL_LIMBO));
	cu_client.set (&qfields::takedamage, qk::DAMAGE_NO);
	cu_client.set (&qfields::solid, qk::SOLID_NOT);
	cu_client.set (&qfields::movetype, qk::MOVETYPE_NONE);
	cu_client.set (&qfields::goalentity, cu_dst);
	// z is for the 'force' flag
	cu_client.set (&qfields::dest, qc::cu_Vector (cu_tfog, cu_nofwd, 0.0f));
	cu_client.set (&qfields::velocity, qk::VEC_ORIGIN);
	cu_client.set (&qfields::model, G->cu_string_null);
	// allow forcing a telefrag after 1000ms
	cu_client.set (&qfields::cu_attack_finished, G->time + 1.0f);
	cu_client.set (&qfields::cu_search_time, G->time + 0.100000001f);
	// gust of wind at the spot to hasten the process
	qc::cu_spawn_tpush (cu_dst, cu_client);
}

// copper/cu_t_tele.qc:117
void cu_teleport_exit_limbo (Ent self, Ent cu_client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_exit_limbo);
	qc::cu_TintScreen (cu_client, 0.0f);
	qc::cu_RestoreItemEffects (cu_client);
	cu_client.set (&qfields::flags, qc::cu_not (E (cu_client)->flags, qk::FL_NOTARGET));
	cu_client.set (&qfields::cu_customflags, qc::cu_not (E (cu_client)->cu_customflags, qk::cu_CFL_LIMBO));
	cu_client.set (&qfields::takedamage, qk::DAMAGE_AIM);
	cu_client.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	cu_client.set (&qfields::movetype, qk::MOVETYPE_WALK);
	// don't shoot on the first frame
	self.set (&qfields::cu_attack_finished, G->time + 0.100000001f);
	cu_client.set (&qfields::dest, qk::VEC_ORIGIN);
	if (qc::cu_has_invis (cu_client) != 0.0f)
	{
		cu_client.set (&qfields::modelindex, G->cu_modelindex_eyes);
		cu_client.set (&qfields::model, qstr::progs_eyes_mdl);
		return;
	}
	cu_client.set (&qfields::modelindex, G->cu_modelindex_player);
	cu_client.set (&qfields::model, qstr::progs_player_mdl);
}

// copper/cu_t_tele.qc:143
void cu_teleport_limbo_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_limbo_think);
	if (G->time >= E (G->self)->cu_attack_finished)
	{
		// autoforce after 5 seconds
		if (E (G->self)->button1 || E (G->self)->button2 || E (G->self)->button0 ||
		    (G->time >= (E (G->self)->cu_attack_finished + 4.0f)))
		{
			QSETF (G->self, fld::dest_z, 803555, 1.0f);
		}
	}
	if (G->time >= E (G->self)->cu_search_time)
	{
		game::self ().set (&qfields::cu_search_time, G->time + 0.100000001f);
		qc::cu_teleport (G->self, Ent (QI (E (G->self)->goalentity.bits ())), E (G->self)->dest.x, E (G->self)->dest.y);
	}
}

// copper/cu_t_tele.qc:165
float cu_teleport_check_for_client (Ent self, Ent cu_spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_check_for_client);
	float cu_cl, t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_pl;
	cu_cl = 0.0f;
	cu_pl = G->world.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(cu_cl < G->cu_clients))
			break;
		cu_pl = bi::find (Ent (cu_pl), fld::classname, qstr::player).ofs ();
		if (!cu_pl)
		{
			break;
		}
		t0 = E (cu_pl)->health <= 0.0f;
		if (!QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (cu_pl)->cu_type, qstr::head));
		}
		if (t0 || QF (t1))
		{
			continue;
		}
		// players can't block themselves
		if (cu_pl != self.ofs ())
		{
			t0 = qc::cu_BoundsTouching (E (cu_spot)->absmin, E (cu_spot)->absmax, E (cu_pl)->absmin, E (cu_pl)->absmax, 2.0f) !=
			     0.0f;
			if (QI (t0))
			{
				return 1.0f;
			}
		}
		cu_cl = cu_cl + 1.0f;
	}
	cu_pl = G->world.ofs ();
	do
	{
		frame.loop ();
		cu_pl = bi::find (Ent (cu_pl), fld::classname, qstr::teledeath).ofs ();
		if (cu_pl)
		{
			if (QCPP_SEQ (E (E (cu_pl)->owner)->classname, qstr::player))
			{
				t0 = qc::cu_BoundsTouching (E (cu_spot)->absmin, E (cu_spot)->absmax, E (cu_pl)->absmin, E (cu_pl)->absmax, 2.0f) !=
				     0.0f;
				if (QI (t0))
				{
					return 1.0f;
				}
			}
		}
	} while (cu_pl);
	return 0.0f;
}

// copper/cu_t_tele.qc:204
void cu_teleport (Ent cu_traveler, Ent cu_dst, float cu_tfog, float cu_nofwd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport);
	float t2 = F (87872); // (read before written on a path: the VM's slot)
	float cu_flash, t1;
	int cu_t;
	glm::vec3 cu_vdir;
	// 1 = @org, 2 = @dest, 3 = both
	cu_flash = 3.0f;
	t1 = G->coop != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (cu_traveler)->classname, qstr::player);
	}
	if (G->coop && t1)
	{
		t1 = qc::cu_teleport_check_for_client (game::self (), cu_dst) != 0.0f;
		if (QI (t1))
		{
			if (!QI ((float)((int)E (cu_traveler)->cu_customflags & (int)qk::cu_CFL_LIMBO)))
			{
				qc::cu_teleport_enter_limbo (cu_traveler, cu_dst, cu_tfog, cu_nofwd);
				cu_flash = 1.0f;
				goto s803660;
			}
			if (E (cu_traveler)->dest.z != 0.0f)
			{
				qc::cu_teleport_exit_limbo (game::self (), cu_traveler);
				cu_flash = 2.0f;
				// stay in limbo
				goto s803660;
			}
			return;
		}
		if ((float)((int)E (cu_traveler)->cu_customflags & (int)qk::cu_CFL_LIMBO) != 0.0f)
		{
			qc::cu_teleport_exit_limbo (game::self (), cu_traveler);
			cu_flash = 2.0f;
		}
	}
s803660:
	if (QCPP_SEQ (E (cu_dst)->classname, qstr::misc_teleporttrain))
	{
		t1 = (float)((int)E (cu_traveler)->flags & (int)qk::FL_MONSTER);
		t2 = E (cu_traveler)->enemy.bits ();
		if (t1 && t2)
		{
			cu_vdir = bi::vectoangles (E (E (cu_traveler)->enemy)->origin - E (cu_dst)->origin);
		}
		else
		{
			t1 = E (cu_dst)->cu_buddy.bits ();
			if (QI (t1))
			{
				t2 = qveq (E (E (cu_dst)->cu_buddy)->velocity, qk::VEC_ORIGIN);
			}
			if (t1 && t2)
			{
				cu_vdir = bi::vectoangles (E (cu_dst)->origin - E (cu_traveler)->origin);
				cu_nofwd = 1.0f;
			}
			else
			{
				cu_vdir = bi::vectoangles (E (cu_dst)->velocity);
				// null pitch
			}
		}
		cu_vdir.x = 0.0f;
	}
	else
	{
		cu_vdir = E (cu_dst)->mangle;
	}
	if (cu_tfog != 0.0f)
	{
		if ((float)((int)cu_flash & (int)1.0f) != 0.0f)
		{
			// flash at departure point
			qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_teleport_flash), cu_traveler);
		}
		if ((float)((int)cu_flash & (int)2.0f) != 0.0f)
		{
			cu_t = bi::spawn ().ofs ();
			if (QCPP_SEQ (E (cu_traveler)->classname, qstr::player))
			{
				bi::makevectors (cu_vdir);
				bi::setorigin (Ent (cu_t), E (cu_dst)->origin + (G->v_forward * 16.0f));
			}
			else
			{
				bi::setorigin (Ent (cu_t), E (cu_dst)->origin);
			}
			Ent (cu_t).set (&qfields::think, game::Fn (fnum::cu_teleport_flasher));
			t2 = QF (QCPP_ADDRESS (cu_t, fld::nextthink, 803727));
			QCPP_STOREP (QI (t2), QI (G->time + 0.0500000007f));
		}
	}
	if ((float)((int)E (cu_traveler)->cu_customflags & (int)qk::cu_CFL_LIMBO) != 0.0f)
	{
		return;
	}
	qc::cu_spawn_tdeath (E (cu_dst)->origin, cu_traveler);
	bi::setorigin (cu_traveler, E (cu_dst)->origin);
	cu_traveler.set (&qfields::angles, cu_vdir);
	if ((float)((int)E (cu_traveler)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		t2 = QF (QCPP_ADDRESS (cu_traveler, fld::ideal_yaw, 803747));
		QCPP_STOREP (QI (t2), QI (E (cu_traveler)->angles.y));
	}
	if (QCPP_SEQ (E (cu_traveler)->classname, qstr::player))
	{
		qc::cu_fog_setFromEnt (cu_traveler, cu_dst);
		// turn this way immediately
		cu_traveler.set (&qfields::fixangle, 1.0f);
		bi::makevectors (cu_vdir);
		t1 = QCPP_SEQ (E (cu_dst)->classname, qstr::info_teleport_destination);
		if (!QI (t1))
		{
			t2 = QCPP_SEQ (E (cu_dst)->classname, qstr::info_teleport_target);
		}
		t1 = t1 || t2;
		if (!QI (t1))
		{
			t2 = QCPP_SEQ (E (cu_dst)->classname, qstr::misc_teleporttrain);
		}
		t1 = t1 || t2;
		if (!QI (t1))
		{
			t2 = QCPP_SEQ (E (cu_dst)->classname, qstr::info_notnull);
		}
		if (t1 || t2)
		{
			cu_t = G->self.ofs ();
			G->self = cu_dst;
			G->cu_activator = cu_traveler;
			qc::cu_SUB_UseTargets ();
			G->self = Ent (cu_t);
		}
		if (cu_nofwd != 0.0f)
		{
			cu_traveler.set (&qfields::velocity, qk::VEC_ORIGIN);
		}
		else
		{
			cu_traveler.set (&qfields::teleport_time, G->time + 0.699999988f);
			cu_traveler.set (&qfields::velocity, G->v_forward * 300.0f);
		}
	}
	else
	{
		cu_traveler.set (&qfields::velocity, qk::VEC_ORIGIN);
	}
	cu_traveler.set (&qfields::flags, qc::cu_not (E (cu_traveler)->flags, qk::FL_ONGROUND));
}

// copper/cu_t_tele.qc:333
void cu_tpush_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tpush_touch);
	// don't telepush monsters
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if (G->other == self->owner)
	{
		qc::cu_SUB_RemoveSoon (self);
		return;
	}
	if (G->time != self->cu_dmgtime)
	{
		if (G->time < self->cu_attack_finished)
		{
			return;
		}
	}
	G->other.set (&qfields::velocity, self->mangle);
	self.set (&qfields::cu_dmgtime, G->time);
	self.set (&qfields::cu_attack_finished, G->time + 0.100000001f);
}

// copper/cu_t_tele.qc:355
void cu_spawn_tpush (Ent cu_spot, Ent cu_pusher)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spawn_tpush);
	glm::vec3 cu_dir;
	int cu_p = bi::spawn ().ofs ();
	Ent (cu_p).set (&qfields::classname, qstr::telepush);
	Ent (cu_p).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (cu_p).set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (Ent (cu_p),
	             E (cu_pusher)->mins - glm::vec3 (1.0f, 1.0f, 1.0f),
	             E (cu_pusher)->maxs + glm::vec3 (1.0f, 1.0f, 1.0f));
	bi::setorigin (Ent (cu_p), E (cu_spot)->origin);
	if (qvne (E (cu_spot)->mangle, qk::VEC_ORIGIN))
	{
		cu_dir = E (cu_spot)->mangle;
	}
	else
	{
		cu_dir = E (cu_spot)->angles;
	}
	bi::makevectors (cu_dir);
	Ent (cu_p).set (&qfields::mangle, (G->v_forward * 300.0f) + glm::vec3 (0.0f, 0.0f, 50.0f));
	Ent (cu_p).set (&qfields::touch, game::Fn (fnum::cu_tpush_touch));
	Ent (cu_p).set (&qfields::nextthink, G->time + 1.0f);
	Ent (cu_p).set (&qfields::think, game::Fn (fnum::cu_SUB_Remove));
	Ent (cu_p).set (&qfields::owner, cu_pusher);
	// make sure even still objects get hit
	G->force_retouch = 2.0f;
}

// copper/cu_t_tele.qc:383
void cu_tdeath_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tdeath_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (!QI (qc::cu_BoundsTouching (E (G->self)->absmin,
	                                E (G->self)->absmax,
	                                E (E (G->self)->owner)->absmin,
	                                E (E (G->self)->owner)->absmax,
	                                2.0f)))
	{
		qc::cu_SUB_RemoveSoon (game::self ());
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		if (qc::cu_has_invuln (G->other) != 0.0f)
		{
			game::self ().set (&qfields::classname, qstr::teledeath2);
		}
		if (QI (QCPP_SNE (E (E (G->self)->owner)->classname, qstr::player)))
		{
			qc::cu_T_Damage (Ent (QI (E (G->self)->owner.bits ())), G->self, G->self, 50000.0f, qk::cu_DMGTYPE_TELEFRAG);
			// our purpose is served
			bi::remove (G->self);
			return;
		}
	}
	if (E (G->other)->health != 0.0f)
	{
		qc::cu_T_Damage (G->other, G->self, G->self, 50000.0f, qk::cu_DMGTYPE_TELEFRAG);
	}
}

// copper/cu_t_tele.qc:413
Ent cu_spawn_tdeath (glm::vec3 cu_org, Ent cu_death_owner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_spawn_tdeath);
	int cu_death = bi::spawn ().ofs ();
	Ent (cu_death).set (&qfields::classname, qstr::teledeath);
	Ent (cu_death).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (cu_death).set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (Ent (cu_death),
	             E (cu_death_owner)->mins - glm::vec3 (0.100000001f, 0.100000001f, 0.100000001f),
	             E (cu_death_owner)->maxs + glm::vec3 (0.100000001f, 0.100000001f, 0.100000001f));
	bi::setorigin (Ent (cu_death), cu_org);
	Ent (cu_death).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (cu_death).set (&qfields::touch, game::Fn (fnum::cu_tdeath_touch));
	Ent (cu_death).set (&qfields::nextthink, G->time + 0.200000003f);
	Ent (cu_death).set (&qfields::think, game::Fn (fnum::cu_SUB_Remove));
	Ent (cu_death).set (&qfields::owner, cu_death_owner);
	// make sure even still objects get hit
	G->force_retouch = 2.0f;
	return Ent (cu_death);
}

// copper/cu_t_tele.qc:436
void cu_teleport_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_touch);
	if ((float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	// only teleport living creatures
	if (E (G->other)->health <= 0.0f || E (G->other)->solid != qk::SOLID_SLIDEBOX)
	{
		return;
	}
	if (E (G->other)->movetype == qk::MOVETYPE_NOCLIP)
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_PLAYER_ONLY);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SNE (E (G->other)->classname, qstr::player);
	}
	if (t0 && t1)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_MONSTER_ONLY) &&
	    !(float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_NOTRIGGER) == 0.0f)
	{
		if (QI (QCPP_SNE (E (G->self)->targetname, G->cu_string_null)))
		{
			// not trigger first
			if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_TRIGGER_FIRST) == 0.0f)
			{
				if (E (G->self)->nextthink < G->time)
				{
					return;
				}
				// find (world, targetname, self.target);
			}
		}
	}
	int cu_t = qc::cu_findunlockedtarget (G->self, G->world).ofs ();
	if (!cu_t)
	{
		bi::objerror (qstr::teleporter_couldn_t_find_target);
		return;
	}
	qc::cu_playercount_convert (game::self (), fld::count);
	if (!QI (E (G->self)->count))
	{
		qc::cu_SUB_RemoveSoon (game::self ());
		return;
	}
	if (E (G->self)->count > 0.0f)
	{
		game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
	}
	qc::cu_teleport (G->other,
	                 Ent (cu_t),
	                 float ((float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_NOFLASH) == 0.0f),
	                 0.0f);
	if (QCPP_SEQ (E (cu_t)->classname, qstr::misc_teleporttrain))
	{
		return;
	}
	G->cu_activator = G->other;
	qc::cu_SUB_UseTargets ();
}

/*cu:QUAKED info_teleport_destination (.8 0 .9) (-16 -16 0) (16 16 48)
This is the destination marker for a teleporter.

Keys:
"angle" new view angle after teleporting
"targetname" value used by teleporter
"fog_color"/"fog_density" set the fog for anyone teleporting here
*/
// copper/cu_t_tele.qc:492
void cu_info_teleport_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_teleport_destination);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->targetname))
	{
		bi::objerror (qstr::no_targetname);
	}
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::model, G->cu_string_null);
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
	bi::setsize (self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	qc::cu_fog_fixKeys (self);
}

// copper/cu_t_tele.qc:513
float cu_teleport_target_acton (int cu_fld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_target_acton);
	if (QCPP_SEQ (QCPP_LOAD (G->self, cu_fld), G->cu_string_null))
	{
		return 0.0f;
	}
	float cu_did = 0.0f;
	int cu_t = bi::find (G->world, fld::targetname, Str (QI (QCPP_LOADF (G->self, cu_fld)))).ofs ();
	while (frame.turn () && cu_t)
	{
		if (qc::cu_teleport_target_check (game::self (), Ent (cu_t)) != 0.0f)
		{
			qc::cu_teleport (Ent (cu_t),
			                 G->self,
			                 float (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_NOFLASH)),
			                 float (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_PUSH)));
			Ent (cu_t).set (&qfields::cu_jump_flag, 0.0f);
			cu_did = 1.0f;
		}
		cu_t = bi::find (Ent (cu_t), fld::targetname, Str (QI (QCPP_LOADF (G->self, cu_fld)))).ofs ();
	}
	return cu_did;
}

// copper/cu_t_tele.qc:534
float cu_teleport_target_check (Ent self, Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_target_check);
	if ((float)((int)self->spawnflags & (int)qk::cu_TELEPORT_PLAYER_ONLY) != 0.0f)
	{
		if (QI (QCPP_SNE (E (cu_e)->classname, qstr::player)))
		{
			return 0.0f;
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_TELEPORT_MONSTER_ONLY) != 0.0f)
	{
		if (!QI ((float)((int)E (cu_e)->flags & (int)qk::FL_MONSTER)))
		{
			return 0.0f;
		}
		// if (cu_e.movetype == cu_MOVETYPE_NOCLIP &&
	}
	// force if using dev cheats
	if ((E (cu_e)->movetype == qk::MOVETYPE_NOCLIP) &&
	    !((E (cu_e)->impulse == 100.0f) || (E (cu_e)->impulse >= 20.0f && E (cu_e)->impulse <= 40.0f)))
	{
		return 0.0f;
	}
	if (E (cu_e)->health <= 0.0f || E (cu_e)->solid != qk::SOLID_SLIDEBOX)
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_t_tele.qc:552
void cu_teleport_target_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_target_use);
	if ((float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		bi::dprint (qstr::teleport_target_is_locked_not);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - 4.0f);
		return;
	}
	qc::cu_playercount_convert (game::self (), fld::count);
	if (!QI (E (G->self)->count))
	{
		qc::cu_SUB_RemoveSoon (game::self ());
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		float t0 = qc::cu_teleport_target_acton (fld::target);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::cu_teleport_target_acton (fld::cu_target2);
		}
		if (t0 || F (OFS_RETURN) || qc::cu_teleport_target_acton (fld::cu_target3) ||
		    qc::cu_teleport_target_acton (fld::cu_target4))
		{
			if (E (G->self)->count > 0.0f)
			{
				game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
			}
		}
	}
	else
	{
		if (!QI (qc::cu_teleport_target_check (game::self (), G->cu_activator)))
		{
			return;
		}
		if (E (G->self)->count > 0.0f)
		{
			game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
		}
		qc::cu_teleport (G->cu_activator,
		                 G->self,
		                 float (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_NOFLASH)),
		                 float (!(float)((int)E (G->self)->spawnflags & (int)qk::cu_TELEPORT_PUSH)));
		G->cu_activator.set (&qfields::cu_jump_flag, 0.0f);
	}
	if (!QI (E (G->self)->count))
	{
		bi::remove (G->self);
	}
}

/*cu:QUAKED info_teleport_target (.5 .75 .25) (-16 -16 -8) (16 16 40) PLAYER_ONLY PUSH TRIGGER_FIRST ACT_ON_TARGETS NOFLASH MONSTER_ONLY
This is a usable destination marker that acts as its own teleporter.  When triggered, the activator is teleported to this spot.

Flags:
PLAYER_ONLY		only players will teleport
PUSH			chuck the player forward like a trigger_teleport does
TRIGGER_FIRST	first use turns it on, and every subsequent use teleports
ACT_ON_TARGETS	teleport its targets intead of firing them and ignore the activator
NOFLASH			don't spawn telefog or make noise
MONSTER_ONLY	only monsters will teleport

Keys:
"fog_color"/"fog_density" set the fog for anyone teleporting here
"count"		remove after this many uses
*/
// copper/cu_t_tele.qc:642
void cu_info_teleport_target (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_teleport_target);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, G->cu_string_null) && !self->impulse)
	{
		bi::objerror (qstr::no_targetname);
	}
	if ((float)((int)self->spawnflags & (int)8.0f) && QCPP_SEQ (self->target, G->cu_string_null) &&
	    QCPP_SEQ (self->cu_target2, G->cu_string_null) && QCPP_SEQ (self->cu_target3, G->cu_string_null) &&
	    QCPP_SEQ (self->cu_target4, G->cu_string_null))
	{
		bi::objerror (qstr::act_on_targets_with_no_target);
	}
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (self, self->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	bi::setsize (self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	self.set (&qfields::count, qc::cu_zeroconvertdefault (self->count, -1.0f));
	self.set (&qfields::use, game::Fn (fnum::cu_teleport_target_use));
	qc::cu_fog_fixKeys (self);
}

// copper/cu_t_tele.qc:666
void cu_teleport_hum (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_hum);
	glm::vec3 cu_o;
	if (qvne (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		cu_o = self->origin;
	}
	else
	{
		cu_o = (self->absmin + self->absmax) * 0.5f;
	}
	bi::ambientsound (cu_o, qstr::ambience_hum1_wav, 0.5f, qk::ATTN_STATIC);
}

// copper/cu_t_tele.qc:676
void cu_teleport_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_use);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// make sure even still objects get hit
	G->force_retouch = 2.0f;
	self.set (&qfields::think, game::Fn (fnum::cu_SUB_Null));
}

// copper/cu_t_tele.qc:683
void cu_teleport_reactivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_teleport_reactivate);
	qc::cu_trigger_reactivate (self);
	if ((float)((int)self->spawnflags & (int)qk::cu_TELEPORT_TRIGGER_FIRST) &&
	    !(float)((int)self->spawnflags & (int)qk::cu_TELEPORT_SILENT))
	{
		qc::cu_teleport_hum (self);
	}
	self.set (&qfields::use, game::Fn (fnum::cu_teleport_use));
}

// copper/cu_t_tele.qc:693
void cu_trigger_teleport_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_teleport_setup);
	self.set (&qfields::touch, game::Fn (fnum::cu_teleport_touch));
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::no_target);
	}
	self.set (&qfields::use, game::Fn (fnum::cu_teleport_use));
	self.set (&qfields::count, qc::cu_zeroconvertdefault (self->count, -1.0f));
	if (!QI ((float)((int)self->spawnflags & (int)qk::cu_TELEPORT_SILENT)))
	{
		qc::cu_precache_sound_safe (qstr::ambience_hum1_wav);
		if (!QI ((float)((int)self->spawnflags & (int)qk::cu_TELEPORT_TRIGGER_FIRST)))
		{
			qc::cu_teleport_hum (self);
		}
	}
}

/*cu:QUAKED trigger_teleport (.5 .0 .5) ? PLAYER_ONLY SILENT TRIGGER_FIRST NOTRIGGER NOFLASH MONSTER_ONLY
Any object touching this will be transported to the corresponding info_teleport_destination entity.
You must set the "target" field, and create an object with a "targetname" field that matches.

Flags:
"player_only" only players will teleport
"silent" no whispering from the slipgate
"trigger_first" won't be touchable until triggered once by something else
"notrigger" default behavior for a teleporter with a targetname is to only teleport what's touching it
	when triggered.  this will preserve ordinary no-targetname behavior (if you're using the teleporter's
	targetname for a killtarget for example)
"noflash" don't spawn tfog or make noise
"monster_only" only monsters will teleport

Keys:
"target" targetname of info_teleport_destination (required)
"targetname" entity name (required)
"count" remove after this many uses
*/
// copper/cu_t_tele.qc:747
void cu_trigger_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_teleport);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_InitTrigger (self);
	// after inittrigger, so that size/model is set, so the telehum hums in the right place
	qc::cu_trigger_teleport_setup (self);
	if ((float)((int)self->spawnflags & (int)qk::cu_TELEPORT_TRIGGER_FIRST) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_teleport_reactivate));
	}
}

/*cu:QUAKED trigger_teleport_box (.5 .0 .5) (-8 -8 -8) (8 8 8) PLAYER_ONLY SILENT TRIGGER_FIRST NOTRIGGER
Any object touching this will be transported to the corresponding info_teleport_destination entity.
You must set the "target" field, and create an object with a "targetname" field that matches.
Quoth2-style edict-saving bounding box trigger: define bounds size with 'size' - trigger volume will be centered on the trigger's origin.

Flags:
"player_only" only players will teleport
"silent" no whispering from the slipgate
"trigger_first" won't be touchable until triggered once by something else
"notrigger" default behavior for a teleporter with a targetname is to only teleport what's touching it
	when triggered.  this will preserve ordinary no-targetname behavior (if you're using the teleporter's
	targetname for a killtarget for example)
"noflash" don't spawn tfog or make noise

Keys:
"target" targetname of info_teleport_destination (required)
"targetname" entity name (required)
*/
// copper/cu_t_tele.qc:782
void cu_trigger_teleport_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_teleport_box);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_InitTriggerBounds (self);
	qc::cu_trigger_teleport_setup (self);
	if ((float)((int)self->spawnflags & (int)qk::cu_TELEPORT_TRIGGER_FIRST) != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_teleport_reactivate));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
