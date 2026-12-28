// honey_misc2.cpp -- the game code of QuakeC's honey_misc2.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_zombie.h"
#include "decls/weapons.h"
#include "gview/honey_misc2.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
constexpr int velocity_z = 18;
constexpr int dest_z = 504;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int misc_tree = 8348;
constexpr int info_stuffcmd_do = 8349;
constexpr int info_stuffcmd = 8350;
constexpr int trigger_settarget_use = 8351;
constexpr int trigger_settarget = 8352;
constexpr int trigger_setmessage_use = 8353;
constexpr int trigger_setmessage = 8354;
constexpr int func_refwall = 8355;
constexpr int missile_check_aimhelp = 8356;
constexpr int info_aimhelp_rocket = 8357;
constexpr int PlayerLingerInPit = 8358;
constexpr int PlayerHitPitBottom = 8359;
constexpr int PlayerStartFallInPit = 8360;
constexpr int deathpit_getDepthFraction = 8361;
constexpr int deathpit_checkplayer_think = 8362;
constexpr int deathpit_checkmonster_think = 8363;
constexpr int deathpit_MissileTouch = 8364;
constexpr int deathpit_GrenadeTouch = 8365;
constexpr int deathpit_ZombieGrenadeTouch = 8366;
constexpr int deathpit_touch = 8367;
constexpr int trigger_deathpit = 8368;
constexpr int door_do = 8369;
constexpr int door_temp_trigger_check = 8370;
constexpr int door_temp_trigger_touch = 8371;
constexpr int func_door_temp = 8372;
constexpr int hublevel_touch = 8373;
constexpr int trigger_backtohub = 8374;
constexpr int ghost_func = 8375;
constexpr int ghost_think = 8376;
constexpr int ghost_think_OLD = 8377;
constexpr int ghost_touch = 8378;
constexpr int ghost = 8379;
constexpr int func_pump_use = 8380;
constexpr int func_pump_blocked = 8381;
constexpr int func_pump_think = 8382;
constexpr int func_pump = 8383;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int SUB_Remove = 881;
constexpr int execute_changelevel = 2318;
constexpr int door_blocked = 2376;
constexpr int door_go_down = 2379;
constexpr int door_go_up = 2380;
constexpr int LinkDoors = 2388;
constexpr int func_wall_use = 2435;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_windfly_wav {56865}; // "ambience/windfly.wav"
constexpr game::StrImm backtohub_without_level_flag_set {62837}; // "backtohub without level flag set"
constexpr game::StrImm door_temp {62836}; // "door_temp"
constexpr game::StrImm doors_ddoor1_wav {56706}; // "doors/ddoor1.wav"
constexpr game::StrImm doors_ddoor2_wav {56707}; // "doors/ddoor2.wav"
constexpr game::StrImm doors_doormv1_wav {55538}; // "doors/doormv1.wav"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm doors_hydro1_wav {56702}; // "doors/hydro1.wav"
constexpr game::StrImm doors_hydro2_wav {56703}; // "doors/hydro2.wav"
constexpr game::StrImm doors_stndr1_wav {56704}; // "doors/stndr1.wav"
constexpr game::StrImm doors_stndr2_wav {56705}; // "doors/stndr2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exited_the_level_nl {56531}; // " exited the level\n"
constexpr game::StrImm ghost_manager {62838}; // "ghost_manager"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm h_end {54070}; // "h_end"
constexpr game::StrImm h_hub1 {54068}; // "h_hub1"
constexpr game::StrImm h_hub2 {54069}; // "h_hub2"
constexpr game::StrImm honey_ting1_wav {61169}; // "honey/ting1.wav"
constexpr game::StrImm honey_ting4_wav {61172}; // "honey/ting4.wav"
constexpr game::StrImm info_aimhelp_rocket {62832}; // "info_aimhelp_rocket"
constexpr game::StrImm info_stuffcmd {62825}; // "info_stuffcmd"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_runekey_wav {53968}; // "misc/runekey.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm nl_noclip_nl {62834}; // "\nnoclip\n"
constexpr game::StrImm nl_oh_no_nl {62833}; // "\nOh no!\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_land2_wav {56591}; // "player/land2.wav"
constexpr game::StrImm progs_tree1_mdl {62824}; // "progs/tree1.mdl"
constexpr game::StrImm saved_by_the_godmode_nl {62835}; // "Saved by the godmode!\n"
constexpr game::StrImm setmessage_with_no_message_nl {62829}; // "setMessage with no Message!\n"
constexpr game::StrImm setmessage_with_no_target_nl {62828}; // "setMessage with no Target!\n"
constexpr game::StrImm settarget_with_no_message_nl {62827}; // "setTarget with no Message!\n"
constexpr game::StrImm settarget_with_no_target_nl {62826}; // "setTarget with no Target!\n"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm warning_refwall_without_valid_reference {62830}; // "Warning: RefWall without valid reference! (target = "
constexpr game::StrImm zgrenade {62060}; // "zgrenade"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// honey_misc2.qc:36
void misc_tree (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_tree);
	if (!QI (bi::fileexists (qstr::progs_tree1_mdl)))
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_tree1_mdl);
	bi::setmodel (self, qstr::progs_tree1_mdl);
	// QVR: the toolgun's stays an entity (made static, the edict went: nothing spawned)
	if (G->vr_spawn_live != 0.0f)
	{
		return;
	}
	bi::makestatic (self);
}

// honey_misc2.qc:50
void info_stuffcmd_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_stuffcmd_do);
	int isc = bi::find (G->world, fld::classname, qstr::info_stuffcmd).ofs ();
	while (frame.turn () && isc)
	{
		qc::stuffcmd (self, E (isc)->message);
		qc::stuffcmd (self, qstr::nl);
		isc = bi::find (Ent (isc), fld::classname, qstr::info_stuffcmd).ofs ();
	}
}

/*QUAKED info_stuffcmd (0 .5 .8) ?
    puts the specified message into the console when the client spawns.

*/
// honey_misc2.qc:65
void info_stuffcmd (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_stuffcmd);
	if (QCPP_SEQ (self->message, qstr::empty))
	{
		qc::SUB_Remove (self);
	}
}

// honey_misc2.qc:74
void trigger_settarget_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_settarget_use);
	int t = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && t)
	{
		Ent (t).set (&qfields::target, self->message);
		t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
	}
	qc::SUB_Remove (self);
}

/*QUAKED trigger_settarget (0 .5 .8) ?
    When triggered this enetity changes the target field of the target entity to its
    own message field. Useful for path_corners or trigger_teleports

*/
// honey_misc2.qc:90
void trigger_settarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_settarget);
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::settarget_with_no_target_nl);
		qc::SUB_Remove (self);
		return;
	}
	if (QCPP_SNOT (self->message))
	{
		bi::objerror (qstr::settarget_with_no_message_nl);
		qc::SUB_Remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::trigger_settarget_use));
}

// honey_misc2.qc:113
void trigger_setmessage_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setmessage_use);
	int t = bi::find (G->world, fld::targetname, self->target).ofs ();
	while (frame.turn () && t)
	{
		Ent (t).set (&qfields::message, self->message);
		t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
	}
	qc::SUB_Remove (self);
}

/*QUAKED trigger_setmessage (0 .5 .8) ?
    When triggered this enetity changes the target field of the target entity to its
    own message field. Useful for path_corners or trigger_teleports

*/
// honey_misc2.qc:129
void trigger_setmessage (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setmessage);
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::setmessage_with_no_target_nl);
		qc::SUB_Remove (self);
		return;
	}
	if (QCPP_SNOT (self->message))
	{
		bi::objerror (qstr::setmessage_with_no_message_nl);
		qc::SUB_Remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::trigger_setmessage_use));
}

/*QUAKED func_refwall (0 .5 .8) ?
This is just a solid wall that grabs model from a pre-existing func_wall or external bmodel

Doesn't work very well.

Fuck this dumb shit forever!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
*/
// honey_misc2.qc:161
void func_refwall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_refwall);
	int myModel;
	glm::vec3 refOrigin;
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		int ref = bi::find (G->world, fld::targetname, self->target).ofs ();
		if (!ref)
		{
			bi::objerror (qstr::warning_refwall_without_valid_reference);
			bi::objerror (self->target);
			bi::objerror (qstr::nl_2);
			qc::SUB_Remove (self);
			return;
		}
		refOrigin = E (ref)->pos1;
		myModel = E (ref)->model.id ();
	}
	else if (QI (QCPP_SNE (self->model, I (616))))
	{
		refOrigin = glm::vec3 (0.0f, 0.0f, 0.0f);
		myModel = self->model.id ();
		bi::precache_model (self->model);
	}
	else
	{
		qc::SUB_Remove (self);
		return;
	}
	self.set (&qfields::origin, self->origin - refOrigin);
	if ((float)((int)self->spawnflags & (int)qk::REFWALL_NOSOLID) != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::solid, qk::SOLID_NOT);
		// so it doesn't get pushed by anything
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
	}
	self.set (&qfields::use, game::Fn (fnum::func_wall_use));
	bi::setmodel (self, Str (myModel));
	bi::setorigin (self, self->origin);
}

// honey_misc2.qc:213
glm::vec3 missile_check_aimhelp (Ent client, glm::vec3 morg, glm::vec3 defaultvec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::missile_check_aimhelp);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	if (qbi::cvar_hget (G->cvarh_sv_aim) >= 3.0f)
	{
		return defaultvec;
	}
	int aimhelp = bi::find (G->world, fld::classname, qstr::info_aimhelp_rocket).ofs ();
	while (frame.turn () && aimhelp)
	{
		float dist = qbi::vlen (morg - E (aimhelp)->origin);
		// 160 = radiusdamage done by rockets
		float t0 = dist < E (aimhelp)->distance;
		if (QI (t0))
		{
			t1 = dist > E (aimhelp)->volume;
		}
		if (t0 && t1)
		{
			bi::traceline (morg, E (aimhelp)->origin, 0.0f, client);
			if (G->trace_fraction == 1.0f)
			{
				glm::vec3 aimPoint = morg + (defaultvec * dist);
				dist = qbi::vlen (aimPoint - E (aimhelp)->origin);
				if (dist < E (aimhelp)->lip)
				{
					return qbi::normalize (E (aimhelp)->origin - morg);
				}
			}
		}
		aimhelp = bi::find (Ent (aimhelp), fld::classname, qstr::info_aimhelp_rocket).ofs ();
	}
	return defaultvec;
}

/*QUAKED info_aimhelp_rocket (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a helpful aim target for rockets.
*/
// honey_misc2.qc:263
void info_aimhelp_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_aimhelp_rocket);
	if (!QI (self->distance))
	{
		// Max distance
		self.set (&qfields::distance, 768.0f);
	}
	if (!QI (self->volume))
	{
		// Min distance
		self.set (&qfields::volume, 160.0f);
	}
	if (!QI (self->lip))
	{
		// Maximum path correction in distance aimed away from self, not degrees
		self.set (&qfields::lip, 32.0f);
	}
}

// honey_misc2.qc:286
void PlayerLingerInPit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerLingerInPit);
	qc::fog_setOverride (self, self, glm::vec3 (0.0f, 0.0f, 0.0f), 16.0f, 0.0f, 10.0f);
}

// honey_misc2.qc:292
void PlayerHitPitBottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerHitPitBottom);
	qc::sound (self, qk::CHAN_VOICE, qstr::player_land2_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::items, self->items - (float)((int)self->items & (int)qk::IT_INVISIBILITY));
	// don't die as eyes
	self.set (&qfields::invisible_finished, 0.0f);
	self.set (&qfields::invincible_finished, 0.0f);
	self.set (&qfields::super_damage_finished, 0.0f);
	self.set (&qfields::radsuit_finished, 0.0f);
	// don't use eyes
	self.set (&qfields::modelindex, G->modelindex_player);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, -8.0f));
	self.set (&qfields::state, 0.0f);
	QSETF (self, fld::angles_x, 396409, 0.0f);
	QSETF (self, fld::angles_z, 396411, 0.0f);
	qc::fog_releaseOverride (self, self);
	qc::fog_setOverride (self, self, glm::vec3 (1.0f, 0.0f, 0.0f), 16.0f, 1.0f, 0.100000001f);
	qc::ClientObituary (self, self, self->enemy);
	self.set (&qfields::deadflag, qk::DEAD_DEAD);
	self.set (&qfields::health, -45.0f - (30.0f * qbi::random ()));
	self.set (&qfields::nextthink, G->time + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::PlayerLingerInPit));
}

// honey_misc2.qc:325
void PlayerStartFallInPit (Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerStartFallInPit);
	if (E (client)->state == qk::STATE_FALLING)
	{
		return;
	}
	client.set (&qfields::state, qk::STATE_FALLING);
	qc::sound (G->other, qk::CHAN_VOICE, qstr::ambience_windfly_wav, 1.0f, qk::ATTN_NORM);
	qc::centerprint (client, qstr::nl_oh_no_nl);
	client.set (&qfields::weaponmodel, qstr::empty);
	client.set (&qfields::nextthink, -1.0f);
	client.set (&qfields::deadflag, qk::DEAD_DYING);
	client.set (&qfields::flags, E (client)->flags - (float)((int)E (client)->flags & (int)qk::FL_ONGROUND));
	client.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	client.set (&qfields::enemy, E (G->self)->owner);
	const SelfScope selfScope (client);
	qc::SUB_DoLater (game::Fn (fnum::PlayerHitPitBottom), 1.5f + (qbi::random () * 2.5f));
}

// honey_misc2.qc:352
float deathpit_getDepthFraction (Ent pit, glm::vec3 point)
{
	const FnFrame frame (fnum::deathpit_getDepthFraction);
	float depth;
	float max_z = E (pit)->height;
	float min_z = E (pit)->lip;
	// Above the pit.
	if (max_z <= point.z)
	{
		depth = 1.0f;
	}
	// Below the pit.
	if (min_z >= point.z)
	{
		depth = 0.0f;
		return depth;
	}
	depth = (point.z - min_z) / (max_z - min_z);
	return depth;
}

// honey_misc2.qc:368
void deathpit_checkplayer_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_checkplayer_think);
	const Ent self = game::self ();
	float depth = qc::deathpit_getDepthFraction (self->owner, E (self->enemy)->origin);
	// FUCK YOU FUUUUUUCK
	if (depth <= 1.0f)
	{
		depth = 1.0f - depth;
		depth = 1.0f - (depth * depth);
	}
	qc::fog_setOverrideFraction (self, self->enemy, 1.0f - depth);
	if (depth <= 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	if (depth <= 0.649999976f)
	{
		if ((float)((int)E (self->enemy)->flags & (int)qk::FL_GODMODE) != 0.0f)
		{
			glm::vec3 o = E (self->enemy)->origin;
			o.z = 0.0f;
			bi::setorigin (self->enemy, o);
			qc::stuffcmd (self->enemy, qstr::nl_noclip_nl);
			qc::centerprint (self->enemy, qstr::saved_by_the_godmode_nl);
			self->enemy.set (&qfields::trigger_field, G->world);
			qc::fog_releaseOverride (self, self->enemy);
			bi::remove (G->self);
			return;
		}
		qc::PlayerStartFallInPit (self->enemy);
	}
	else if (depth >= 1.0f)
	{
		qc::fog_releaseOverride (self, self->enemy);
		self->enemy.set (&qfields::trigger_field, G->world);
		bi::remove (G->self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// honey_misc2.qc:412
void deathpit_checkmonster_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_checkmonster_think);
	const Ent self = game::self ();
	float depth = qc::deathpit_getDepthFraction (self->owner, E (self->enemy)->origin);
	if (depth <= 0.100000001f)
	{
		qc::Killed (self->enemy, self->owner);
		bi::remove (self->enemy);
		bi::remove (G->self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// honey_misc2.qc:428
void deathpit_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_MissileTouch);
	float depth = qc::deathpit_getDepthFraction (Ent (QI (E (G->self)->groundentity.bits ())), E (G->self)->origin);
	// Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		qc::SUB_Remove (game::self ());
		return;
	}
	qc::T_MissileTouch ();
}

// honey_misc2.qc:442
void deathpit_GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_GrenadeTouch);
	float depth = qc::deathpit_getDepthFraction (Ent (QI (E (G->self)->groundentity.bits ())), E (G->self)->origin);
	// Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		qc::SUB_Remove (game::self ());
		return;
	}
	qc::GrenadeTouch ();
}

// honey_misc2.qc:458
void deathpit_ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_ZombieGrenadeTouch);
	float depth = qc::deathpit_getDepthFraction (Ent (QI (E (G->self)->groundentity.bits ())), E (G->self)->origin);
	// Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		qc::SUB_Remove (game::self ());
		return;
	}
	qc::ZombieGrenadeTouch ();
}

// honey_misc2.qc:474
void deathpit_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_touch);
	int t0;
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		if (E (G->other)->trigger_field)
		{
			return;
		}
		t0 = bi::spawn ().ofs ();
		Ent (t0).set (&qfields::enemy, G->other);
		Ent (t0).set (&qfields::owner, G->self);
		G->other.set (&qfields::trigger_field, Ent (t0));
		Ent (t0).set (&qfields::think, game::Fn (fnum::deathpit_checkplayer_think));
		Ent (t0).set (&qfields::nextthink, G->time + 0.100000001f);
		G->self = Ent (t0);
		qc::fog_setOverrideConditional (game::self (),
		                                Ent (QI (E (G->self)->enemy.bits ())),
		                                glm::vec3 (0.0f, 0.0f, 0.0f),
		                                3.0f,
		                                0.0f);
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::missile))
	{
		G->other.set (&qfields::groundentity, G->self);
		G->other.set (&qfields::touch, game::Fn (fnum::deathpit_MissileTouch));
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::grenade))
	{
		G->other.set (&qfields::groundentity, G->self);
		G->other.set (&qfields::touch, game::Fn (fnum::deathpit_GrenadeTouch));
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::zgrenade))
	{
		G->other.set (&qfields::groundentity, G->self);
		G->other.set (&qfields::touch, game::Fn (fnum::deathpit_ZombieGrenadeTouch));
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if (E (G->other)->trigger_field)
		{
			return;
		}
		t0 = bi::spawn ().ofs ();
		G->other.set (&qfields::trigger_field, Ent (t0));
		// monster
		Ent (t0).set (&qfields::enemy, G->other);
		// pit
		Ent (t0).set (&qfields::owner, G->self);
		Ent (t0).set (&qfields::think, game::Fn (fnum::deathpit_checkmonster_think));
		Ent (t0).set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	float depth = qc::deathpit_getDepthFraction (G->self, E (G->other)->origin);
	if (depth < 0.100000001f)
	{
		G->self = G->other;
		qc::SUB_DoLater (game::Fn (fnum::SUB_Remove), 0.100000001f);
	}
}

/*QUAKED trigger_deathpit (.5 .5 .5) ?
Causes fog to fade to black as the player falls into it and eventually kills him.
Also causes rockets and grenades inside it to not explode.

//TODO: Change this so it's just heights specified in the worldspawn (or elsewhere), so we don't run into problems
//    OK, but what about missiles and grenades then? huh?!
//        just check in grenade_touch for depth before exploding.

*/
// honey_misc2.qc:542
void trigger_deathpit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_deathpit);
	bi::precache_sound (qstr::ambience_windfly_wav);
	qc::InitTrigger (self);
	if (!QI (self->height))
	{
		self.set (&qfields::height, self->absmax.z);
	}
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, self->absmin.z + 160.0f);
	}
	self.set (&qfields::touch, game::Fn (fnum::deathpit_touch));
}

// honey_misc2.qc:572
void door_do (game::Fn action)
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_do);
	int starte;
	starte = G->self.ofs ();
	do
	{
		frame.loop ();
		QCALLD (action);
		G->self = E (G->self)->enemy;
	} while ((G->self.ofs () != starte) && (G->self != G->world));
}

// honey_misc2.qc:589
void door_temp_trigger_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_temp_trigger_check);
	float player_inside;
	int oself;
	oself = G->self.ofs ();
	if (E (G->self)->state == qk::DTT_STATE_CLOSED)
	{
		return;
	}
	G->activator = E (G->self)->enemy;
	player_inside = qc::trigger_touching (game::self (), G->activator);
	if (E (G->activator)->health <= 0.0f)
	{
		player_inside = 0.0f;
	}
	if (player_inside != 0.0f)
	{
		if (E (G->self)->state == qk::DTT_STATE_ENTERED)
		{
			game::self ().set (&qfields::state, qk::DTT_STATE_OPENING);
			G->self = E (G->self)->owner;
			if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
			{
				qc::centerprint (G->activator, Str (QI (E (G->self)->message.bits ())));
				qc::sound (G->activator, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
			}
			qc::door_do (game::Fn (fnum::door_go_up));
		}
		else
		{
			if (E (G->self)->state == qk::DTT_STATE_OPENING)
			{
				// Hit the top
				if (!(E (E (G->self)->owner)->state == qk::STATE_TOP))
					goto s396791;
				// Bye bye
				qc::SUB_Remove (game::self ());
				return;
			}
			if (E (G->self)->state == qk::DTT_STATE_CLOSING)
			{
				game::self ().set (&qfields::state, qk::DTT_STATE_OPENING);
				G->self = E (G->self)->owner;
				qc::door_do (game::Fn (fnum::door_go_up));
			}
			// Player is NOT inside
		}
	}
	else
	{
		if (E (G->self)->state == qk::DTT_STATE_ENTERED)
		{
			game::self ().set (&qfields::state, qk::DTT_STATE_CLOSED);
			// how did we even get here?
			return;
		}
		if (E (G->self)->state == qk::DTT_STATE_OPENING)
		{
			game::self ().set (&qfields::state, qk::DTT_STATE_CLOSING);
			G->self = E (G->self)->owner;
			qc::door_do (game::Fn (fnum::door_go_down));
		}
		else if (E (G->self)->state == qk::DTT_STATE_CLOSING)
		{
			// Hit the bottom
			if (E (E (G->self)->owner)->state == qk::STATE_BOTTOM)
			{
				game::self ().set (&qfields::state, qk::DTT_STATE_CLOSED);
				return;
			}
		}
	}
s396791:
	G->self = Ent (oself);
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// honey_misc2.qc:655
void door_temp_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_temp_trigger_touch);
	// Already started opening it
	if (E (G->self)->state != qk::DTT_STATE_CLOSED)
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::state, qk::DTT_STATE_ENTERED);
	game::self ().set (&qfields::think, game::Fn (fnum::door_temp_trigger_check));
	// Activator
	game::self ().set (&qfields::enemy, G->other);
	qc::door_temp_trigger_check ();
}

/*QUAKED func_door_temp (0 .5 .8)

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
// honey_misc2.qc:691
void func_door_temp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_door_temp);
	if (self->sounds == 0.0f)
	{
		bi::precache_sound (qstr::misc_null_wav);
		bi::precache_sound (qstr::misc_null_wav);
		self.set (&qfields::noise1, qstr::misc_null_wav);
		self.set (&qfields::noise2, qstr::misc_null_wav);
	}
	if (self->sounds == 1.0f)
	{
		bi::precache_sound (qstr::doors_drclos4_wav);
		bi::precache_sound (qstr::doors_doormv1_wav);
		self.set (&qfields::noise1, qstr::doors_drclos4_wav);
		self.set (&qfields::noise2, qstr::doors_doormv1_wav);
	}
	if (self->sounds == 2.0f)
	{
		bi::precache_sound (qstr::doors_hydro1_wav);
		bi::precache_sound (qstr::doors_hydro2_wav);
		self.set (&qfields::noise2, qstr::doors_hydro1_wav);
		self.set (&qfields::noise1, qstr::doors_hydro2_wav);
	}
	if (self->sounds == 3.0f)
	{
		bi::precache_sound (qstr::doors_stndr1_wav);
		bi::precache_sound (qstr::doors_stndr2_wav);
		self.set (&qfields::noise2, qstr::doors_stndr1_wav);
		self.set (&qfields::noise1, qstr::doors_stndr2_wav);
	}
	if (self->sounds == 4.0f)
	{
		bi::precache_sound (qstr::doors_ddoor1_wav);
		bi::precache_sound (qstr::doors_ddoor2_wav);
		self.set (&qfields::noise1, qstr::doors_ddoor2_wav);
		self.set (&qfields::noise2, qstr::doors_ddoor1_wav);
	}
	if (qvnot (self->movedir))
	{
		qc::SetMovedir (self);
	}
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	self.set (&qfields::classname, qstr::door_temp);
	// Clear all but this one
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags & (int)qk::DOOR_START_OPEN));
	// Add this one
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::DOOR_TRIGGER_ON_END));
	self.set (&qfields::blocked, game::Fn (fnum::door_blocked));
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	self.set (&qfields::wait, -1.0f);
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 8.0f);
	}
	if (!QI (self->cnt))
	{
		// How many times faster it closes than opens
		self.set (&qfields::cnt, 5.0f);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	self.set (&qfields::pos1, self->origin);
	if (qvnot (self->pos2))
	{
		glm::vec3 v0 = self->pos1;
		glm::vec3 v1 = self->movedir;
		v0 = v0 + (v1 * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip));
		self.set (&qfields::pos2, v0);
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
	self.set (&qfields::think, game::Fn (fnum::LinkDoors));
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
}

// honey_misc2.qc:787
void hublevel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hublevel_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	float noexit = qbi::cvar_hget (G->cvarh_noexit);
	if ((noexit == 1.0f) || ((noexit == 2.0f) && QCPP_SNE (G->mapname, qstr::start)))
	{
		qc::T_Damage (G->other, G->self, G->self, 50000.0f);
		return;
	}
	if (G->coop || G->deathmatch)
	{
		bi::bprint (E (G->other)->netname);
		bi::bprint (qstr::exited_the_level_nl);
	}
	G->serverflags = (float)((int)G->serverflags | (int)E (G->self)->spawnflags);
	// if((serverflags & (LEVEL_1|LEVEL_2)) == (LEVEL_1|LEVEL_2)){
	if ((float)((int)G->serverflags & (int)6.0f) == 6.0f)
	{
		G->nextmap = qstr::h_end;
	}
	else if ((float)((int)G->serverflags & (int)qk::LEVEL_1) != 0.0f)
	{
		G->nextmap = qstr::h_hub1;
	}
	else if ((float)((int)G->serverflags & (int)qk::LEVEL_2) != 0.0f)
	{
		G->nextmap = qstr::h_hub2;
	}
	qc::SUB_UseTargets ();
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) && (G->deathmatch == 0.0f))
	{
		qc::GotoNextMap ();
		return;
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
	game::self ().set (&qfields::think, game::Fn (fnum::execute_changelevel));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED trigger_backtohub (0.5 0.5 0.5) LEVEL_1 LEVEL_2
When the player touches this, he gets sent back to the hub.

*/
// honey_misc2.qc:837
void trigger_backtohub (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_backtohub);
	// Don't ask
	bi::precache_sound (qstr::misc_null_wav);
	// Don't ask
	bi::precache_sound (qstr::misc_runekey_wav);
	if (!QI (self->spawnflags))
	{
		bi::objerror (qstr::backtohub_without_level_flag_set);
	}
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::hublevel_touch));
}

// honey_misc2.qc:856
float ghost_func (float t, float d)
{
	const FnFrame frame (fnum::ghost_func);
	float at = qc::mod (t, d);
	at = at / d;
	float min_ = 0.0f;
	float max_ = 1.0f;
	if (at < 0.5f)
	{
		at = at * 2.0f;
		return qc::tween_f (min_, max_, at);
	}
	at = (at - 0.5f) * 2.0f;
	return qc::tween_f_sq (max_, min_, at);
}

// honey_misc2.qc:877
void ghost_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_think);
	float value, value2;
	int starte, e;
	e = self->owner.ofs ();
	starte = e;
	do
	{
		frame.loop ();
		value = qc::sin_interpolate (((G->time + E (e)->delay) * E (e)->speed) * 10.0f);
		value2 = qc::sin_interpolate (((G->time + E (e)->delay) * E (e)->speed) * 12.0f);
		Ent (e).set (&qfields::alpha, ((value2 + 1.0f) * 0.200000003f) + 0.200000003f);
		QSETF (e, fld::velocity_z, 397073, value * 5.0f);
		e = E (e)->oldenemy.ofs ();
	} while ((e != G->world.ofs ()) && (e != starte));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// honey_misc2.qc:899
void ghost_think_OLD (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_think_OLD);
	float value, value2, dist, caunt, t0;
	int starte, e;
	e = self->owner.ofs ();
	starte = e;
	caunt = 0.0f;
	do
	{
		frame.loop ();
		value = qc::ghost_func (G->time + E (e)->delay, E (e)->speed);
		value2 = qc::ghost_func (G->time + E (e)->delay, E (e)->speed * 0.5f);
		Ent (e).set (&qfields::alpha, (value2 * 0.5f) + 0.300000012f);
		dist = E (e)->origin.z - E (e)->oldorigin.z;
		if (dist > 15.0f)
		{
			Ent (e).set (&qfields::dmg, -10.0f);
		}
		else if (dist < -15.0f)
		{
			Ent (e).set (&qfields::dmg, 10.0f);
		}
		t0 = ((value - 0.5f) * 50.0f) + E (e)->dmg;
		QSETF (e, fld::velocity_z, 397121, t0);
		caunt = caunt + 1.0f;
		e = E (e)->oldenemy.ofs ();
	} while ((e != G->world.ofs ()) && (e != starte));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// honey_misc2.qc:930
void ghost_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->self)->attack_finished > G->time)
	{
		return;
	}
	if (QCPP_SEQ (E (G->self)->message, qstr::empty))
	{
		return;
	}
	int oself = G->self.ofs ();
	G->self = G->other;
	if (!QI (qc::infront_v (game::self (), E (oself)->dest)))
	{
		G->self = Ent (oself);
		return;
	}
	G->self = Ent (oself);
	game::self ().set (&qfields::attack_finished, G->time + 2.0f);
	qc::centerprint (G->other, Str (QI (E (G->self)->message.bits ())));
	qc::sound (G->other, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
}

// honey_misc2.qc:956
void ghost (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost);
	if (!E (G->ghost_boss)->think)
	{
		G->ghost_boss = Ent (bi::spawn ().ofs ());
		G->ghost_boss.set (&qfields::classname, qstr::ghost_manager);
		G->ghost_boss.set (&qfields::think, game::Fn (fnum::ghost_think));
		G->ghost_boss.set (&qfields::nextthink, G->time + 1.0f);
		G->ghost_boss.set (&qfields::owner, self);
		G->ghost_boss.set (&qfields::enemy, self);
		self.set (&qfields::oldenemy, G->ghost_boss);
	}
	else
	{
		self.set (&qfields::oldenemy, E (G->ghost_boss)->owner);
		Ent (E (G->ghost_boss)->enemy).set (&qfields::oldenemy, self);
		G->ghost_boss.set (&qfields::enemy, self);
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 1.0f + (qbi::random () * 3.0f));
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 1.0f + (qbi::random () * self->speed));
	}
	self.set (&qfields::dmg, 8.0f);
	QSETV3 (self, fld::angles_x, 397210, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::touch, game::Fn (fnum::ghost_touch));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::th_die, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	bi::setorigin (self, self->origin);
	self.set (&qfields::oldorigin, self->origin);
	bi::setmodel (self, self->model);
	self.set (&qfields::dest, (self->mins + self->maxs) * 0.5f);
	QSETF (self, fld::dest_z, 397241, self->dest.z - 15.0f);
	bi::setsize (self, self->mins - glm::vec3 (60.0f, 60.0f, 30.0f), self->maxs + glm::vec3 (60.0f, 60.0f, 30.0f));
}

// honey_misc2.qc:1006
void func_pump_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_use);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, -1.0f);
	qc::sound (self, qk::CHAN_VOICE, self->noise3, 0.800000012f, 1.79999995f);
	qc::sound (self, qk::CHAN_WEAPON, qstr::misc_null_wav, 0.800000012f, 1.79999995f);
}

// honey_misc2.qc:1015
void func_pump_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_blocked);
	if (G->time < E (G->self)->attack_finished)
	{
		return;
	}
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
}

// honey_misc2.qc:1023
void func_pump_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_think);
	if (!QI (self->search_time))
	{
		self.set (&qfields::search_time, self->ltime);
	}
	// Magyck numbre!!
	float t = (((self->ltime - self->search_time) + self->delay) * self->speed) + 5.5999999f;
	float sin = qc::sin_interpolate (t);
	self.set (&qfields::velocity, self->pos2 * sin);
	float dir = qbi::ceil (sin);
	if (dir != self->state)
	{
		self.set (&qfields::state, 1.0f - self->state);
		if (self->state != 0.0f)
		{
			qc::sound (self, qk::CHAN_VOICE, self->noise1, 0.600000024f, 1.79999995f);
		}
		else
		{
			qc::sound (self, qk::CHAN_WEAPON, self->noise2, 0.600000024f, 1.79999995f);
		}
	}
	self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
}

// honey_misc2.qc:1053
void func_pump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump);
	QSETV3 (self, fld::angles_x, 397335, glm::vec3 (0.0f, 0.0f, 0.0f));
	// so it doesn't get pushed by anything
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::think, game::Fn (fnum::func_pump_think));
	self.set (&qfields::blocked, game::Fn (fnum::func_pump_blocked));
	self.set (&qfields::use, game::Fn (fnum::func_pump_use));
	bi::setmodel (self, self->model);
	if (qvnot (self->pos2))
	{
		self.set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 20.0f));
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 12.75f);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 5.0f);
	}
	self.set (&qfields::pos2, self->pos2 * 1.20000005f);
	if (QCPP_SNOT (self->noise1))
	{
		self.set (&qfields::noise1, qstr::honey_ting1_wav);
	}
	if (QCPP_SNOT (self->noise2))
	{
		self.set (&qfields::noise2, qstr::honey_ting4_wav);
	}
	if (QCPP_SNOT (self->noise3))
	{
		self.set (&qfields::noise3, qstr::misc_null_wav);
	}
	bi::precache_sound (self->noise1);
	bi::precache_sound (self->noise2);
	bi::precache_sound (self->noise3);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
