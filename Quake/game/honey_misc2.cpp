// honey_misc2.cpp -- the game code of QuakeC's honey_misc2.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
constexpr int velocity_z = 18;
constexpr int dest_z = 504;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0;
	// if(!fileexists("progs/tree1.mdl")) { remove(self); return; }
	t0 = bi::fileexists (qstr::progs_tree1_mdl);
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// precache_model("progs/tree1.mdl");
	bi::precache_model (qstr::progs_tree1_mdl);
	// setmodel(self, "progs/tree1.mdl");
	bi::setmodel (self, qstr::progs_tree1_mdl);
	// if(vr_spawn_live) return; // QVR: the toolgun's stays an entity (made static, the edict went: nothing spawned)
	if (G->vr_spawn_live != 0.0f)
	{
		return;
	}
	// makestatic(self);
	bi::makestatic (self);
	// }
}

// honey_misc2.qc:50
void info_stuffcmd_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_stuffcmd_do);
	int isc;
	// isc = find(world, classname, "info_stuffcmd");
	isc = bi::find (G->world, fld::classname, qstr::info_stuffcmd).ofs ();
	// while(isc){
	for (;;)
	{
		frame.loop ();
		if (!isc)
			break;
		// stuffcmd(self, isc.message);
		qc::stuffcmd (self, E (isc)->message);
		// stuffcmd(self, "\n");
		qc::stuffcmd (self, qstr::nl);
		// isc = find(isc, classname, "info_stuffcmd");
		isc = bi::find (Ent (isc), fld::classname, qstr::info_stuffcmd).ofs ();
	}
	// }
	// }
}

/*QUAKED info_stuffcmd (0 .5 .8) ?
    puts the specified message into the console when the client spawns.

*/
// honey_misc2.qc:65
void info_stuffcmd (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_stuffcmd);
	// if(self.message == "") SUB_Remove();
	if (QCPP_SEQ (self->message, qstr::empty))
	{
		qc::SUB_Remove (self);
	}
	// }
}

// honey_misc2.qc:74
void trigger_settarget_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_settarget_use);
	int t;
	// t = find(world, targetname, self.target);
	t = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(t){
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// t.target = self.message;
		Ent (t).set (&qfields::target, self->message);
		// t = find(t, targetname, self.target);
		t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
	}
	// }
	// SUB_Remove();
	qc::SUB_Remove (self);
	// }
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
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror("setTarget with no Target!\n");
		bi::objerror (qstr::settarget_with_no_target_nl);
		// SUB_Remove();
		qc::SUB_Remove (self);
		// return;
		return;
	}
	// if(!self.message)
	if (QCPP_SNOT (self->message))
	{
		// objerror("setTarget with no Message!\n");
		bi::objerror (qstr::settarget_with_no_message_nl);
		// SUB_Remove();
		qc::SUB_Remove (self);
		// return;
		return;
	}
	// self.use = trigger_settarget_use;
	self.set (&qfields::use, G->trigger_settarget_use);
	// }
}

// honey_misc2.qc:113
void trigger_setmessage_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setmessage_use);
	int t;
	// t = find(world, targetname, self.target);
	t = bi::find (G->world, fld::targetname, self->target).ofs ();
	// while(t){
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// t.message = self.message;
		Ent (t).set (&qfields::message, self->message);
		// t = find(t, targetname, self.target);
		t = bi::find (Ent (t), fld::targetname, self->target).ofs ();
	}
	// }
	// SUB_Remove();
	qc::SUB_Remove (self);
	// }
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
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror("setMessage with no Target!\n");
		bi::objerror (qstr::setmessage_with_no_target_nl);
		// SUB_Remove();
		qc::SUB_Remove (self);
		// return;
		return;
	}
	// if(!self.message)
	if (QCPP_SNOT (self->message))
	{
		// objerror("setMessage with no Message!\n");
		bi::objerror (qstr::setmessage_with_no_message_nl);
		// SUB_Remove();
		qc::SUB_Remove (self);
		// return;
		return;
	}
	// self.use = trigger_setmessage_use;
	self.set (&qfields::use, G->trigger_setmessage_use);
	// }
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
	int ref, myModel;
	glm::vec3 refOrigin;
	// if(self.target != NULLSTR)
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		// ref = find(world, targetname, self.target);
		ref = bi::find (G->world, fld::targetname, self->target).ofs ();
		// if(!ref)
		if (!ref)
		{
			// {    objerror("Warning: RefWall without valid reference! (target = ");
			bi::objerror (qstr::warning_refwall_without_valid_reference);
			// objerror(self.target);
			bi::objerror (self->target);
			// objerror(")\n");
			bi::objerror (qstr::nl_2);
			// SUB_Remove();
			qc::SUB_Remove (self);
			// return;
			return;
		}
		// refOrigin = ref.pos1;
		refOrigin = E (ref)->pos1;
		// myModel = ref.model;
		myModel = E (ref)->model.id ();
		// }else if(self.model != NULLSTR){
	}
	else if (QI (QCPP_SNE (self->model, I (616))))
	{
		// refOrigin = '0 0 0';
		refOrigin = glm::vec3 (0.0f, 0.0f, 0.0f);
		// myModel = self.model;
		myModel = self->model.id ();
		// precache_model(self.model);
		bi::precache_model (self->model);
		// }else{
		// SUB_Remove();
	}
	else
	{
		qc::SUB_Remove (self);
		// return;
		return;
		// self.origin = self.origin - refOrigin;
	}
	self.set (&qfields::origin, self->origin - refOrigin);
	// if(self.spawnflags & REFWALL_NOSOLID)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// }else{
		// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	}
	else
	{
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.use = func_wall_use;
	}
	self.set (&qfields::use, G->func_wall_use);
	// setmodel(self, myModel);
	bi::setmodel (self, Str (myModel));
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// }
}

// honey_misc2.qc:213
glm::vec3 missile_check_aimhelp (Ent client, glm::vec3 morg, glm::vec3 defaultvec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::missile_check_aimhelp);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float dist, t0;
	int aimhelp;
	glm::vec3 aimPoint;
	// if(cvar_hget(cvarh_sv_aim) >= 3)
	t0 = qbi::cvar_hget (G->cvarh_sv_aim) >= 3.0f;
	if (QI (t0))
	{
		// return defaultvec;
		return defaultvec;
	}
	// aimhelp = find(world, classname, "info_aimhelp_rocket");
	aimhelp = bi::find (G->world, fld::classname, qstr::info_aimhelp_rocket).ofs ();
	// while(aimhelp)
	for (;;)
	{
		frame.loop ();
		if (!aimhelp)
			break;
		// dist = vlen(morg - aimhelp.origin);
		dist = qbi::vlen (morg - E (aimhelp)->origin);
		// if(dist < aimhelp.distance && dist > aimhelp.volume) //160 = radiusdamage done by rockets
		t0 = dist < E (aimhelp)->distance;
		if (QI (t0))
		{
			t1 = dist > E (aimhelp)->volume;
		}
		if (t0 && t1)
		{
			// traceline (morg, aimhelp.origin, FALSE, client);
			bi::traceline (morg, E (aimhelp)->origin, G->cVR_OffHand, client);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// aimPoint = morg + (defaultvec * dist);
				aimPoint = morg + (defaultvec * dist);
				// dist = vlen(aimPoint - aimhelp.origin);
				dist = qbi::vlen (aimPoint - E (aimhelp)->origin);
				// if(dist < aimhelp.lip){
				if (dist < E (aimhelp)->lip)
				{
					// return normalize(aimhelp.origin - morg);
					return qbi::normalize (E (aimhelp)->origin - morg);
				}
				// aimhelp = find(aimhelp, classname, "info_aimhelp_rocket");
			}
		}
		aimhelp = bi::find (Ent (aimhelp), fld::classname, qstr::info_aimhelp_rocket).ofs ();
	}
	// }
	// return defaultvec;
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
	// if(!self.distance)
	if (!QI (self->distance))
	{
		// self.distance = 768; //Max distance
		self.set (&qfields::distance, 768.0f);
	}
	// if(!self.volume)
	if (!QI (self->volume))
	{
		// self.volume = 160; //Min distance
		self.set (&qfields::volume, 160.0f);
	}
	// if(!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = 32; //Maximum path correction in distance aimed away from self, not degrees
		self.set (&qfields::lip, 32.0f);
	}
	// };
}

// honey_misc2.qc:286
void PlayerLingerInPit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerLingerInPit);
	// fog_setOverride(self, '0 0 0', 16, 0.0 , 10);
	qc::fog_setOverride (self, self, glm::vec3 (0.0f, 0.0f, 0.0f), 16.0f, 0.0f, 10.0f);
	// }
}

// honey_misc2.qc:292
void PlayerHitPitBottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerHitPitBottom);
	float t0;
	// sound(self, CHAN_VOICE, "player/land2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_land2_wav, 1.0f, G->TRUE_);
	// self.items = self.items - (self.items & IT_INVISIBILITY);
	t0 = self->items - (float)((int)self->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	self.set (&qfields::items, t0);
	// self.invisible_finished = 0;    // don't die as eyes
	self.set (&qfields::invisible_finished, 0.0f);
	// self.invincible_finished = 0;
	self.set (&qfields::invincible_finished, 0.0f);
	// self.super_damage_finished = 0;
	self.set (&qfields::super_damage_finished, 0.0f);
	// self.radsuit_finished = 0;
	self.set (&qfields::radsuit_finished, 0.0f);
	// self.modelindex = modelindex_player;    // don't use eyes
	self.set (&qfields::modelindex, G->modelindex_player);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.view_ofs = '0 0 -8';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, -8.0f));
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// self.angles_x = 0;
	QSETF (self, fld::angles_x, 396409, 0.0f);
	// self.angles_z = 0;
	QSETF (self, fld::angles_z, 396411, 0.0f);
	// fog_releaseOverride(self);
	qc::fog_releaseOverride (self, self);
	// fog_setOverride(self, '1 0 0', 16, 1.0, 0.1);
	qc::fog_setOverride (self, self, glm::vec3 (1.0f, 0.0f, 0.0f), 16.0f, 1.0f, 0.100000001f);
	// ClientObituary(self, self.enemy);
	qc::ClientObituary (self, self, self->enemy);
	// self.deadflag = DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.health = -45 - (30*random());
	t0 = 30.0f * qbi::random ();
	self.set (&qfields::health, -45.0f - t0);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// self.think = PlayerLingerInPit;
	self.set (&qfields::think, G->PlayerLingerInPit);
	// }
}

// honey_misc2.qc:325
void PlayerStartFallInPit (Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerStartFallInPit);
	float t0;
	// if(client.state == STATE_FALLING) return;
	if (E (client)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// client.state = STATE_FALLING;
	client.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// sound(other, CHAN_VOICE, "ambience/windfly.wav", 1, ATTN_NORM);
	qc::sound (G->other, G->VR_ATT_DAGGER_, qstr::ambience_windfly_wav, 1.0f, G->TRUE_);
	// centerprint(client, "\nOh no!\n");
	qc::centerprint (client, qstr::nl_oh_no_nl);
	// client.weaponmodel="";
	client.set (&qfields::weaponmodel, qstr::empty);
	// client.nextthink = -1;
	client.set (&qfields::nextthink, -1.0f);
	// client.deadflag = DEAD_DYING;
	client.set (&qfields::deadflag, G->TRUE_);
	// client.flags = client.flags - (client.flags & FL_ONGROUND);
	t0 = E (client)->flags - (float)((int)E (client)->flags & (int)G->FL_ONGROUND_);
	client.set (&qfields::flags, t0);
	// client.movetype = MOVETYPE_TOSS;
	client.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// client.enemy = self.owner;
	client.set (&qfields::enemy, E (G->self)->owner);
	// oself = self;
	// self = client;
	const SelfScope selfScope (client);
	// SUB_DoLater(PlayerHitPitBottom, 1.5 + (random() * 2.5));
	t0 = qbi::random () * 2.5f;
	qc::SUB_DoLater (G->PlayerHitPitBottom, 1.5f + t0);
	// self = oself;
	// };
}

// honey_misc2.qc:352
float deathpit_getDepthFraction (Ent pit, glm::vec3 point)
{
	const FnFrame frame (fnum::deathpit_getDepthFraction);
	float depth, min_z, max_z;
	// max_z = pit.height;
	max_z = E (pit)->height;
	// min_z = pit.lip;
	min_z = E (pit)->lip;
	// if(max_z <= point_z) depth = 1; //Above the pit.
	if (max_z <= point.z)
	{
		depth = 1.0f;
	}
	// if(min_z >= point_z) depth = 0; //Below the pit.
	if (min_z >= point.z)
	{
		depth = 0.0f;
		// return depth;
		return depth;
	}
	// else depth =  (point_z - min_z) / (max_z - min_z);
	depth = (point.z - min_z) / (max_z - min_z);
	// return depth;
	return depth;
}

// honey_misc2.qc:368
void deathpit_checkplayer_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_checkplayer_think);
	const Ent self = game::self ();
	float depth;
	glm::vec3 o;
	// depth = deathpit_getDepthFraction(self.owner, self.enemy.origin);
	depth = qc::deathpit_getDepthFraction (self->owner, E (self->enemy)->origin);
	// if(depth <= 1){ //FUCK YOU FUUUUUUCK
	if (depth <= 1.0f)
	{
		// depth = 1 - depth;
		depth = 1.0f - depth;
		// depth = 1 - (depth * depth);
		depth = 1.0f - (depth * depth);
	}
	// fog_setOverrideFraction(self.enemy, 1 - depth);
	qc::fog_setOverrideFraction (self, self->enemy, 1.0f - depth);
	// if(depth <= 0){
	if (depth <= 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// }else if(depth <= 0.65){
	if (depth <= 0.649999976f)
	{
		// if(self.enemy.flags & FL_GODMODE) {
		if ((float)((int)E (self->enemy)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// o = self.enemy.origin;
			o = E (self->enemy)->origin;
			// o_z = 0;
			o.z = 0.0f;
			// setorigin(self.enemy, o);
			bi::setorigin (self->enemy, o);
			// stuffcmd(self.enemy, "\nnoclip\n");
			qc::stuffcmd (self->enemy, qstr::nl_noclip_nl);
			// centerprint(self.enemy,"Saved by the godmode!\n");
			qc::centerprint (self->enemy, qstr::saved_by_the_godmode_nl);
			// self.enemy.trigger_field = world;
			self->enemy.set (&qfields::trigger_field, G->world);
			// fog_releaseOverride(self.enemy);
			qc::fog_releaseOverride (self, self->enemy);
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// PlayerStartFallInPit(self.enemy);
		qc::PlayerStartFallInPit (self->enemy);
		// }else if(depth >= 1){
	}
	else if (depth >= 1.0f)
	{
		// fog_releaseOverride(self.enemy);
		qc::fog_releaseOverride (self, self->enemy);
		// self.enemy.trigger_field = world;
		self->enemy.set (&qfields::trigger_field, G->world);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// }
}

// honey_misc2.qc:412
void deathpit_checkmonster_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_checkmonster_think);
	const Ent self = game::self ();
	float depth;
	// depth = deathpit_getDepthFraction(self.owner, self.enemy.origin);
	depth = qc::deathpit_getDepthFraction (self->owner, E (self->enemy)->origin);
	// if(depth <= 0.1) {
	if (depth <= 0.100000001f)
	{
		// Killed(self.enemy, self.owner);
		qc::Killed (self->enemy, self->owner);
		// remove(self.enemy);
		bi::remove (self->enemy);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// honey_misc2.qc:428
void deathpit_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_MissileTouch);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction (Ent (QI (E (G->self)->groundentity.bits ())), E (G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove (game::self ());
		// return;
		return;
	}
	// T_MissileTouch();
	qc::T_MissileTouch ();
	// }
}

// honey_misc2.qc:442
void deathpit_GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_GrenadeTouch);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction (Ent (QI (E (G->self)->groundentity.bits ())), E (G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove (game::self ());
		// return;
		return;
	}
	// GrenadeTouch();
	qc::GrenadeTouch ();
	// }
}

// honey_misc2.qc:458
void deathpit_ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_ZombieGrenadeTouch);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction (Ent (QI (E (G->self)->groundentity.bits ())), E (G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove (game::self ());
		// return;
		return;
	}
	// ZombieGrenadeTouch();
	qc::ZombieGrenadeTouch ();
	// };
}

// honey_misc2.qc:474
void deathpit_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_touch);
	float depth;
	int t0;
	// if(other.classname == "player"){
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// if(other.trigger_field) return;
		if (E (G->other)->trigger_field)
		{
			return;
		}
		// tmp = spawn();
		t0 = bi::spawn ().ofs ();
		// tmp.enemy = other;
		Ent (t0).set (&qfields::enemy, G->other);
		// tmp.owner = self;
		Ent (t0).set (&qfields::owner, G->self);
		// other.trigger_field = tmp;
		G->other.set (&qfields::trigger_field, Ent (t0));
		// tmp.think = deathpit_checkplayer_think;
		Ent (t0).set (&qfields::think, G->deathpit_checkplayer_think);
		// tmp.nextthink = time + 0.1;
		Ent (t0).set (&qfields::nextthink, G->time + 0.100000001f);
		// self = tmp;
		G->self = Ent (t0);
		// fog_setOverrideConditional(self.enemy,'0 0 0', 3, 0);
		qc::fog_setOverrideConditional (game::self (),
		                                Ent (QI (E (G->self)->enemy.bits ())),
		                                glm::vec3 (0.0f, 0.0f, 0.0f),
		                                3.0f,
		                                0.0f);
		// }
		return;
	}
	// }else if(other.classname == "missile"){
	if (QCPP_SEQ (E (G->other)->classname, qstr::missile))
	{
		// other.groundentity = self;
		G->other.set (&qfields::groundentity, G->self);
		// other.touch = deathpit_MissileTouch;
		G->other.set (&qfields::touch, G->deathpit_MissileTouch);
		// }
		return;
	}
	// }else if(other.classname == "grenade"){
	if (QCPP_SEQ (E (G->other)->classname, qstr::grenade))
	{
		// other.groundentity = self;
		G->other.set (&qfields::groundentity, G->self);
		// other.touch = deathpit_GrenadeTouch;
		G->other.set (&qfields::touch, G->deathpit_GrenadeTouch);
		// }
		return;
	}
	// }else if(other.classname == "zgrenade"){
	if (QCPP_SEQ (E (G->other)->classname, qstr::zgrenade))
	{
		// other.groundentity = self;
		G->other.set (&qfields::groundentity, G->self);
		// other.touch = deathpit_ZombieGrenadeTouch;
		G->other.set (&qfields::touch, G->deathpit_ZombieGrenadeTouch);
		// }
		return;
	}
	// }else if(other.flags & FL_MONSTER){
	if ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if(other.trigger_field) return;
		if (E (G->other)->trigger_field)
		{
			return;
		}
		// tmp = spawn();
		t0 = bi::spawn ().ofs ();
		// other.trigger_field = tmp;
		G->other.set (&qfields::trigger_field, Ent (t0));
		// tmp.enemy = other; //monster
		Ent (t0).set (&qfields::enemy, G->other);
		// tmp.owner = self;  //pit
		Ent (t0).set (&qfields::owner, G->self);
		// tmp.think = deathpit_checkmonster_think;
		Ent (t0).set (&qfields::think, G->deathpit_checkmonster_think);
		// tmp.nextthink = time + 0.1;
		Ent (t0).set (&qfields::nextthink, G->time + 0.100000001f);
		// }
		return;
	}
	// depth = deathpit_getDepthFraction(self, other.origin);
	depth = qc::deathpit_getDepthFraction (G->self, E (G->other)->origin);
	// if(depth < 0.1){
	if (depth < 0.100000001f)
	{
		// self = other;
		G->self = G->other;
		// SUB_DoLater(SUB_Remove, 0.1);
		qc::SUB_DoLater (G->SUB_Remove, 0.100000001f);
	}
	// }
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
	// precache_sound("ambience/windfly.wav");
	bi::precache_sound (qstr::ambience_windfly_wav);
	// InitTrigger ();
	qc::InitTrigger (self);
	// if(!self.height)
	if (!QI (self->height))
	{
		// self.height = self.absmax_z;
		self.set (&qfields::height, self->absmax.z);
	}
	// if(!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = self.absmin_z + 160;
		self.set (&qfields::lip, self->absmin.z + 160.0f);
	}
	// self.touch = deathpit_touch;
	self.set (&qfields::touch, G->deathpit_touch);
	// };
}

// honey_misc2.qc:572
void door_do (game::Fn action)
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_do);
	int starte;
	// starte = self;
	starte = G->self.ofs ();
	// action ();
	do
	{
		frame.loop ();
		QCALLD (action);
		// self = self.enemy;
		G->self = E (G->self)->enemy;
		// } while ((self != starte) && (self != world));
	} while ((G->self.ofs () != starte) && (G->self != G->world));
	// };
}

// honey_misc2.qc:589
void door_temp_trigger_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_temp_trigger_check);
	float player_inside;
	int oself;
	// oself = self;
	oself = G->self.ofs ();
	// if(self.state == DTT_STATE_CLOSED)
	if (E (G->self)->state == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// activator = self.enemy;
	G->activator = E (G->self)->enemy;
	// player_inside = trigger_touching(activator);
	player_inside = qc::trigger_touching (game::self (), G->activator);
	// if(activator.health <= 0) player_inside = FALSE;
	if (E (G->activator)->health <= 0.0f)
	{
		player_inside = G->cVR_OffHand;
	}
	// if(player_inside){
	if (player_inside != 0.0f)
	{
		// if(self.state == DTT_STATE_ENTERED){
		if (E (G->self)->state == G->TRUE_)
		{
			// self.state = DTT_STATE_OPENING;
			game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
			// self = self.owner;
			G->self = E (G->self)->owner;
			// if(self.message != "")
			if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
			{
				// centerprint(activator, self.message);
				qc::centerprint (G->activator, Str (QI (E (G->self)->message.bits ())));
				// sound(activator, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
				qc::sound (G->activator, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->TRUE_);
			}
			// door_do(door_go_up);
			qc::door_do (G->door_go_up);
			// }else if(self.state == DTT_STATE_OPENING){
		}
		else
		{
			if (E (G->self)->state == G->VR_ATT_DAGGER_)
			{
				// if(self.owner.state == STATE_TOP){ // Hit the top
				if (!(E (E (G->self)->owner)->state == G->cVR_OffHand))
					goto s396791;
				// SUB_Remove(); //Bye bye
				qc::SUB_Remove (game::self ());
				// return;
				return;
			}
			// }else if(self.state == DTT_STATE_CLOSING){
			if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.state = DTT_STATE_OPENING;
				game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
				// self = self.owner;
				G->self = E (G->self)->owner;
				// door_do(door_go_up);
				qc::door_do (G->door_go_up);
			}
			// }else{ // Player is NOT inside
			// if(self.state == DTT_STATE_ENTERED){
		}
	}
	else
	{
		if (E (G->self)->state == G->TRUE_)
		{
			// self.state = DTT_STATE_CLOSED;
			game::self ().set (&qfields::state, 0.0f);
			// return; //how did we even get here?
			return;
		}
		// }else if(self.state == DTT_STATE_OPENING){
		if (E (G->self)->state == G->VR_ATT_DAGGER_)
		{
			// self.state = DTT_STATE_CLOSING;
			game::self ().set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// self = self.owner;
			G->self = E (G->self)->owner;
			// door_do(door_go_down);
			qc::door_do (G->door_go_down);
			// }else if(self.state == DTT_STATE_CLOSING){
		}
		else if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(self.owner.state == STATE_BOTTOM){ // Hit the bottom
			if (E (E (G->self)->owner)->state == G->TRUE_)
			{
				// self.state = DTT_STATE_CLOSED;
				game::self ().set (&qfields::state, 0.0f);
				// return;
				return;
			}
			// self = oself;
		}
	}
s396791:
	G->self = Ent (oself);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// honey_misc2.qc:655
void door_temp_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_temp_trigger_touch);
	// if(self.state != DTT_STATE_CLOSED) //Already started opening it
	if (E (G->self)->state != G->cVR_OffHand)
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
	// self.state = DTT_STATE_ENTERED;
	game::self ().set (&qfields::state, G->TRUE_);
	// self.think = door_temp_trigger_check;
	game::self ().set (&qfields::think, G->door_temp_trigger_check);
	// self.enemy = other; // Activator
	game::self ().set (&qfields::enemy, G->other);
	// door_temp_trigger_check();
	qc::door_temp_trigger_check ();
	// };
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
	glm::vec3 v0, v1;
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// precache_sound("misc/null.wav");
		bi::precache_sound (qstr::misc_null_wav);
		// precache_sound("misc/null.wav");
		bi::precache_sound (qstr::misc_null_wav);
		// self.noise1 = "misc/null.wav";
		self.set (&qfields::noise1, qstr::misc_null_wav);
		// self.noise2 = "misc/null.wav";
		self.set (&qfields::noise2, qstr::misc_null_wav);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("doors/drclos4.wav");
		bi::precache_sound (qstr::doors_drclos4_wav);
		// precache_sound("doors/doormv1.wav");
		bi::precache_sound (qstr::doors_doormv1_wav);
		// self.noise1 = "doors/drclos4.wav";
		self.set (&qfields::noise1, qstr::doors_drclos4_wav);
		// self.noise2 = "doors/doormv1.wav";
		self.set (&qfields::noise2, qstr::doors_doormv1_wav);
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("doors/hydro1.wav");
		bi::precache_sound (qstr::doors_hydro1_wav);
		// precache_sound("doors/hydro2.wav");
		bi::precache_sound (qstr::doors_hydro2_wav);
		// self.noise2 = "doors/hydro1.wav";
		self.set (&qfields::noise2, qstr::doors_hydro1_wav);
		// self.noise1 = "doors/hydro2.wav";
		self.set (&qfields::noise1, qstr::doors_hydro2_wav);
	}
	// if(self.sounds == 3)
	if (self->sounds == 3.0f)
	{
		// precache_sound("doors/stndr1.wav");
		bi::precache_sound (qstr::doors_stndr1_wav);
		// precache_sound("doors/stndr2.wav");
		bi::precache_sound (qstr::doors_stndr2_wav);
		// self.noise2 = "doors/stndr1.wav";
		self.set (&qfields::noise2, qstr::doors_stndr1_wav);
		// self.noise1 = "doors/stndr2.wav";
		self.set (&qfields::noise1, qstr::doors_stndr2_wav);
	}
	// if(self.sounds == 4)
	if (self->sounds == 4.0f)
	{
		// precache_sound("doors/ddoor1.wav");
		bi::precache_sound (qstr::doors_ddoor1_wav);
		// precache_sound("doors/ddoor2.wav");
		bi::precache_sound (qstr::doors_ddoor2_wav);
		// self.noise1 = "doors/ddoor2.wav";
		self.set (&qfields::noise1, qstr::doors_ddoor2_wav);
		// self.noise2 = "doors/ddoor1.wav";
		self.set (&qfields::noise2, qstr::doors_ddoor1_wav);
	}
	// if(!self.movedir)
	if (qvnot (self->movedir))
	{
		// SetMovedir ();
		qc::SetMovedir (self);
	}
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.classname = "door_temp";
	self.set (&qfields::classname, qstr::door_temp);
	// self.spawnflags = self.spawnflags & DOOR_START_OPEN; //Clear all but this one
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags & (int)G->TRUE_));
	// self.spawnflags = self.spawnflags | DOOR_TRIGGER_ON_END; //Add this one
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// self.blocked = door_blocked;
	self.set (&qfields::blocked, G->door_blocked);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// if(!self.lip)
	if (!QI (self->lip))
	{
		// self.lip = 8;
		self.set (&qfields::lip, 8.0f);
	}
	// if(!self.cnt)
	if (!QI (self->cnt))
	{
		// self.cnt = 5; //How many times faster it closes than opens
		self.set (&qfields::cnt, 5.0f);
	}
	// if(!self.dmg)
	if (!QI (self->dmg))
	{
		// self.dmg = 2;
		self.set (&qfields::dmg, 2.0f);
	}
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// if(!self.pos2)
	if (qvnot (self->pos2))
	{
		// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
		v0 = self->pos1;
		v1 = self->movedir;
		v0 = v0 + (v1 * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip));
		self.set (&qfields::pos2, v0);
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
	// self.think = LinkDoors;
	self.set (&qfields::think, G->LinkDoors);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// };
}

// honey_misc2.qc:787
void hublevel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hublevel_touch);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float noexit;
	int t0;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// noexit = cvar_hget(cvarh_noexit);
	noexit = qbi::cvar_hget (G->cvarh_noexit);
	// if((noexit == 1) || ((noexit == 2) && (mapname != "start")))
	t0 = QI (noexit == 1.0f);
	if (!t0)
	{
		t1 = (noexit == 2.0f) && QCPP_SNE (G->mapname, qstr::start);
	}
	if (QF (t0) || t1)
	{
		// T_Damage(other, self, self, 50000);
		qc::T_Damage (G->other, G->self, G->self, 50000.0f);
		// return;
		return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// bprint(other.netname);
		bi::bprint (E (G->other)->netname);
		// bprint(" exited the level\n");
		bi::bprint (qstr::exited_the_level_nl);
	}
	// serverflags = serverflags | self.spawnflags;
	G->serverflags = (float)((int)G->serverflags | (int)E (G->self)->spawnflags);
	// if((serverflags & (LEVEL_1|LEVEL_2)) == (LEVEL_1|LEVEL_2)){
	if ((float)((int)G->serverflags & (int)6.0f) == 6.0f)
	{
		// nextmap = "h_end";
		G->nextmap = qstr::h_end;
		// }else if(serverflags & LEVEL_1){
	}
	else if ((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// nextmap = "h_hub1";
		G->nextmap = qstr::h_hub1;
		// }else if(serverflags & LEVEL_2){
	}
	else if ((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// nextmap = "h_hub2";
		G->nextmap = qstr::h_hub2;
	}
	// SUB_UseTargets ();
	qc::SUB_UseTargets ();
	// if((self.spawnflags & 1) && (deathmatch == 0))
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)1.0f));
	if (QF (t0) && (G->deathmatch == 0.0f))
	{
		// GotoNextMap();
		qc::GotoNextMap ();
		// return;
		return;
	}
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// self.think = execute_changelevel;
	game::self ().set (&qfields::think, G->execute_changelevel);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED trigger_backtohub (0.5 0.5 0.5) LEVEL_1 LEVEL_2
When the player touches this, he gets sent back to the hub.

*/
// honey_misc2.qc:837
void trigger_backtohub (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_backtohub);
	// precache_sound("misc/null.wav"); //Don't ask
	bi::precache_sound (qstr::misc_null_wav);
	// precache_sound("misc/runekey.wav"); //Don't ask
	bi::precache_sound (qstr::misc_runekey_wav);
	// if(!self.spawnflags)
	if (!QI (self->spawnflags))
	{
		// objerror ("backtohub without level flag set");
		bi::objerror (qstr::backtohub_without_level_flag_set);
	}
	// InitTrigger ();
	qc::InitTrigger (self);
	// self.touch = hublevel_touch;
	self.set (&qfields::touch, G->hublevel_touch);
	// };
}

// honey_misc2.qc:856
float ghost_func (float t, float d)
{
	const FnFrame frame (fnum::ghost_func);
	float at, min_, max_;
	// at = mod(t, d);
	at = qc::mod (t, d);
	// at = at / d;
	at = at / d;
	// min = 0;
	min_ = 0.0f;
	// max = 1;
	max_ = 1.0f;
	// if(at < 0.5){
	if (at < 0.5f)
	{
		// at = at * 2;
		at = at * 2.0f;
		// return tween_f(min, max, at);
		return qc::tween_f (min_, max_, at);
	}
	// at = (at - 0.5) * 2;
	at = (at - 0.5f) * 2.0f;
	// return tween_f_sq(max, min, at);
	return qc::tween_f_sq (max_, min_, at);
}

// honey_misc2.qc:877
void ghost_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_think);
	float value, value2;
	int starte, e;
	// starte = e = self.owner;
	e = self->owner.ofs ();
	starte = e;
	// value = sin_interpolate(((time+e.delay)* e.speed) * 10);
	do
	{
		frame.loop ();
		value = qc::sin_interpolate (((G->time + E (e)->delay) * E (e)->speed) * 10.0f);
		// value2 = sin_interpolate(((time+e.delay)* e.speed * 12));
		value2 = qc::sin_interpolate (((G->time + E (e)->delay) * E (e)->speed) * 12.0f);
		// e.alpha = ((value2 + 1) * 0.2) + 0.2;
		Ent (e).set (&qfields::alpha, ((value2 + 1.0f) * 0.200000003f) + 0.200000003f);
		// e.velocity_z = (value * 5);
		QSETF (e, fld::velocity_z, 397073, value * 5.0f);
		// e = e.oldenemy;
		e = E (e)->oldenemy.ofs ();
		// }while(e != world && e != starte);
	} while ((e != G->world.ofs ()) && (e != starte));
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// honey_misc2.qc:899
void ghost_think_OLD (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_think_OLD);
	float value, value2, dist, caunt, t0;
	int starte, e;
	// starte = e = self.owner;
	e = self->owner.ofs ();
	starte = e;
	// float caunt = 0;
	caunt = 0.0f;
	// value = ghost_func(time+e.delay, e.speed);
	do
	{
		frame.loop ();
		value = qc::ghost_func (G->time + E (e)->delay, E (e)->speed);
		// value2 = ghost_func(time+e.delay, e.speed * 0.5);
		value2 = qc::ghost_func (G->time + E (e)->delay, E (e)->speed * 0.5f);
		// e.alpha = (value2 * 0.5) + 0.3;
		Ent (e).set (&qfields::alpha, (value2 * 0.5f) + 0.300000012f);
		// dist = e.origin_z - e.oldorigin_z;
		dist = E (e)->origin.z - E (e)->oldorigin.z;
		// if(dist > 15){
		if (dist > 15.0f)
		{
			// e.dmg = -10;
			Ent (e).set (&qfields::dmg, -10.0f);
			// }else if(dist < -15){
		}
		else if (dist < -15.0f)
		{
			// e.dmg = 10;
			Ent (e).set (&qfields::dmg, 10.0f);
		}
		// e.velocity_z = ((value - 0.5) * 50) + e.dmg;
		t0 = ((value - 0.5f) * 50.0f) + E (e)->dmg;
		QSETF (e, fld::velocity_z, 397121, t0);
		// caunt = caunt + 1;
		caunt = caunt + 1.0f;
		// e = e.oldenemy;
		e = E (e)->oldenemy.ofs ();
		// } while(e != world && e != starte);
	} while ((e != G->world.ofs ()) && (e != starte));
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// honey_misc2.qc:930
void ghost_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_touch);
	int oself, t0;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(self.attack_finished > time)
	if (E (G->self)->attack_finished > G->time)
	{
		// return;
		return;
	}
	// if(self.message == "")
	if (QCPP_SEQ (E (G->self)->message, qstr::empty))
	{
		// return;
		return;
	}
	// oself = self;
	oself = G->self.ofs ();
	// self = other;
	G->self = G->other;
	// if(!infront_v(oself.dest)){
	t0 = QI (qc::infront_v (game::self (), E (oself)->dest));
	if (!t0)
	{
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// self = oself;
	G->self = Ent (oself);
	// self.attack_finished = time + 2;
	game::self ().set (&qfields::attack_finished, G->time + 2.0f);
	// centerprint(other, self.message);
	qc::centerprint (G->other, Str (QI (E (G->self)->message.bits ())));
	// sound(other, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
	qc::sound (G->other, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->TRUE_);
	// }
}

// honey_misc2.qc:956
void ghost (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost);
	int t0;
	// if(!ghost_boss.think){
	if (!E (G->ghost_boss)->think)
	{
		// ghost_boss = spawn();
		G->ghost_boss = Ent (bi::spawn ().ofs ());
		// ghost_boss.classname = "ghost_manager";
		G->ghost_boss.set (&qfields::classname, qstr::ghost_manager);
		// ghost_boss.think = ghost_think;
		G->ghost_boss.set (&qfields::think, G->ghost_think);
		// ghost_boss.nextthink = time + 1;
		G->ghost_boss.set (&qfields::nextthink, G->time + 1.0f);
		// ghost_boss.owner = self;
		G->ghost_boss.set (&qfields::owner, self);
		// ghost_boss.enemy = self;
		G->ghost_boss.set (&qfields::enemy, self);
		// self.oldenemy = ghost_boss;
		self.set (&qfields::oldenemy, G->ghost_boss);
		// }else{
		// self.oldenemy = ghost_boss.owner;
	}
	else
	{
		self.set (&qfields::oldenemy, E (G->ghost_boss)->owner);
		// ghost_boss.enemy.oldenemy = self;
		Ent (E (G->ghost_boss)->enemy).set (&qfields::oldenemy, self);
		// ghost_boss.enemy = self;
		G->ghost_boss.set (&qfields::enemy, self);
		// if(!self.speed) self.speed = 1 + random() * 3;
	}
	if (!QI (self->speed))
	{
		t0 = QI (qbi::random () * 3.0f);
		self.set (&qfields::speed, 1.0f + QF (t0));
	}
	// if(!self.delay) self.delay = 1 + random() * self.speed;
	if (!QI (self->delay))
	{
		F (OFS_RETURN) = qbi::random ();
		self.set (&qfields::delay, 1.0f + (F (OFS_RETURN) * self->speed));
	}
	// self.dmg = 8;
	self.set (&qfields::dmg, 8.0f);
	// self.angles = '0 0 0';
	QSETV3 (self, fld::angles_x, 397210, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_NOCLIP;
	self.set (&qfields::movetype, G->FL_CLIENT_);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.touch = ghost_touch;
	self.set (&qfields::touch, G->ghost_touch);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.th_die = SUB_Null;
	self.set (&qfields::th_die, G->SUB_Null);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.dest = (self.mins + self.maxs) * 0.5;
	self.set (&qfields::dest, (self->mins + self->maxs) * 0.5f);
	// self.dest_z = self.dest_z - 15;
	QSETF (self, fld::dest_z, 397241, self->dest.z - 15.0f);
	// setsize(self, self.mins - '60 60 30', self.maxs + '60 60 30');
	bi::setsize (self, self->mins - glm::vec3 (60.0f, 60.0f, 30.0f), self->maxs + glm::vec3 (60.0f, 60.0f, 30.0f));
	// }
}

// honey_misc2.qc:1006
void func_pump_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_use);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// sound(self, CHAN_VOICE, self.noise3, 0.8, 1.8);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, 0.800000012f, 1.79999995f);
	// sound(self, CHAN_WEAPON, "misc/null.wav", 0.8, 1.8);
	qc::sound (self, G->TRUE_, qstr::misc_null_wav, 0.800000012f, 1.79999995f);
	// }
}

// honey_misc2.qc:1015
void func_pump_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_blocked);
	// if(time < self.attack_finished) return;
	if (G->time < E (G->self)->attack_finished)
	{
		return;
	}
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
	// self.attack_finished = time + 0.5;
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// }
}

// honey_misc2.qc:1023
void func_pump_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_think);
	float sin, dir, t, t0;
	// if(!self.search_time){
	if (!QI (self->search_time))
	{
		// self.search_time = self.ltime;
		self.set (&qfields::search_time, self->ltime);
	}
	// t = ((self.ltime - self.search_time + self.delay) * self.speed) + 5.6; //Magyck numbre!!
	t0 = self->ltime - self->search_time;
	t0 = t0 + self->delay;
	t = (t0 * self->speed) + 5.5999999f;
	// sin = sin_interpolate(t);
	sin = qc::sin_interpolate (t);
	// self.velocity = self.pos2 * sin;
	self.set (&qfields::velocity, self->pos2 * sin);
	// dir = ceil(sin);
	dir = qbi::ceil (sin);
	// if(dir != self.state){
	if (dir != self->state)
	{
		// self.state = 1 - self.state;
		self.set (&qfields::state, 1.0f - self->state);
		// if(self.state){
		if (self->state != 0.0f)
		{
			// sound(self, CHAN_VOICE, self.noise1, 0.6, 1.8);
			qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, 0.600000024f, 1.79999995f);
			// }else{
			// sound(self, CHAN_WEAPON, self.noise2, 0.6 , 1.8);
		}
		else
		{
			qc::sound (self, G->TRUE_, self->noise2, 0.600000024f, 1.79999995f);
			// self.nextthink = self.ltime + 0.05;
		}
	}
	self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
	// }
}

// honey_misc2.qc:1053
void func_pump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump);
	// self.angles = '0 0 0';
	QSETV3 (self, fld::angles_x, 397335, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.think = func_pump_think;
	self.set (&qfields::think, G->func_pump_think);
	// self.blocked = func_pump_blocked;
	self.set (&qfields::blocked, G->func_pump_blocked);
	// self.use = func_pump_use;
	self.set (&qfields::use, G->func_pump_use);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// if(!self.pos2) self.pos2 = '0 0 20';
	if (qvnot (self->pos2))
	{
		self.set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 20.0f));
	}
	// if(!self.speed) self.speed = 12.75;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 12.75f);
	}
	// if(!self.dmg) self.dmg = 5;
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 5.0f);
	}
	// self.pos2 = self.pos2 * 1.2;
	self.set (&qfields::pos2, self->pos2 * 1.20000005f);
	// if(!self.noise1) self.noise1 = "honey/ting1.wav";
	if (QCPP_SNOT (self->noise1))
	{
		self.set (&qfields::noise1, qstr::honey_ting1_wav);
	}
	// if(!self.noise2) self.noise2 = "honey/ting4.wav";
	if (QCPP_SNOT (self->noise2))
	{
		self.set (&qfields::noise2, qstr::honey_ting4_wav);
	}
	// if(!self.noise3) self.noise3 = "misc/null.wav";
	if (QCPP_SNOT (self->noise3))
	{
		self.set (&qfields::noise3, qstr::misc_null_wav);
	}
	// precache_sound(self.noise1);
	bi::precache_sound (self->noise1);
	// precache_sound(self.noise2);
	bi::precache_sound (self->noise2);
	// precache_sound(self.noise3);
	bi::precache_sound (self->noise3);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void misc_tree ()
{
	float* const qg = qcvm->globals;
	qc::misc_tree (game::self ());
	QCPP_DONEG ();
}
void info_stuffcmd_do ()
{
	float* const qg = qcvm->globals;
	qc::info_stuffcmd_do (game::self ());
	QCPP_DONEG ();
}
void info_stuffcmd ()
{
	float* const qg = qcvm->globals;
	qc::info_stuffcmd (game::self ());
	QCPP_DONEG ();
}
void trigger_settarget_use ()
{
	float* const qg = qcvm->globals;
	qc::trigger_settarget_use (game::self ());
	QCPP_DONEG ();
}
void trigger_settarget ()
{
	float* const qg = qcvm->globals;
	qc::trigger_settarget (game::self ());
	QCPP_DONEG ();
}
void trigger_setmessage_use ()
{
	float* const qg = qcvm->globals;
	qc::trigger_setmessage_use (game::self ());
	QCPP_DONEG ();
}
void trigger_setmessage ()
{
	float* const qg = qcvm->globals;
	qc::trigger_setmessage (game::self ());
	QCPP_DONEG ();
}
void func_refwall ()
{
	float* const qg = qcvm->globals;
	qc::func_refwall (game::self ());
	QCPP_DONEG ();
}
void missile_check_aimhelp ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::missile_check_aimhelp (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void info_aimhelp_rocket ()
{
	float* const qg = qcvm->globals;
	qc::info_aimhelp_rocket (game::self ());
	QCPP_DONEG ();
}
void PlayerLingerInPit ()
{
	float* const qg = qcvm->globals;
	qc::PlayerLingerInPit (game::self ());
	QCPP_DONEG ();
}
void PlayerHitPitBottom ()
{
	float* const qg = qcvm->globals;
	qc::PlayerHitPitBottom (game::self ());
	QCPP_DONEG ();
}
void PlayerStartFallInPit ()
{
	float* const qg = qcvm->globals;
	qc::PlayerStartFallInPit (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void deathpit_getDepthFraction ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::deathpit_getDepthFraction (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void deathpit_checkplayer_think ()
{
	float* const qg = qcvm->globals;
	qc::deathpit_checkplayer_think ();
	QCPP_DONEG ();
}
void deathpit_checkmonster_think ()
{
	float* const qg = qcvm->globals;
	qc::deathpit_checkmonster_think ();
	QCPP_DONEG ();
}
void deathpit_MissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::deathpit_MissileTouch ();
	QCPP_DONEG ();
}
void deathpit_GrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::deathpit_GrenadeTouch ();
	QCPP_DONEG ();
}
void deathpit_ZombieGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::deathpit_ZombieGrenadeTouch ();
	QCPP_DONEG ();
}
void deathpit_touch ()
{
	float* const qg = qcvm->globals;
	qc::deathpit_touch ();
	QCPP_DONEG ();
}
void trigger_deathpit ()
{
	float* const qg = qcvm->globals;
	qc::trigger_deathpit (game::self ());
	QCPP_DONEG ();
}
void door_do ()
{
	float* const qg = qcvm->globals;
	qc::door_do (game::Fn (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void door_temp_trigger_check ()
{
	float* const qg = qcvm->globals;
	qc::door_temp_trigger_check ();
	QCPP_DONEG ();
}
void door_temp_trigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::door_temp_trigger_touch ();
	QCPP_DONEG ();
}
void func_door_temp ()
{
	float* const qg = qcvm->globals;
	qc::func_door_temp (game::self ());
	QCPP_DONEG ();
}
void hublevel_touch ()
{
	float* const qg = qcvm->globals;
	qc::hublevel_touch ();
	QCPP_DONEG ();
}
void trigger_backtohub ()
{
	float* const qg = qcvm->globals;
	qc::trigger_backtohub (game::self ());
	QCPP_DONEG ();
}
void ghost_func ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ghost_func (F (OFS_PARM0), F (OFS_PARM1));
}
void ghost_think ()
{
	float* const qg = qcvm->globals;
	qc::ghost_think (game::self ());
	QCPP_DONEG ();
}
void ghost_think_OLD ()
{
	float* const qg = qcvm->globals;
	qc::ghost_think_OLD (game::self ());
	QCPP_DONEG ();
}
void ghost_touch ()
{
	float* const qg = qcvm->globals;
	qc::ghost_touch ();
	QCPP_DONEG ();
}
void ghost ()
{
	float* const qg = qcvm->globals;
	qc::ghost (game::self ());
	QCPP_DONEG ();
}
void func_pump_use ()
{
	float* const qg = qcvm->globals;
	qc::func_pump_use (game::self ());
	QCPP_DONEG ();
}
void func_pump_blocked ()
{
	float* const qg = qcvm->globals;
	qc::func_pump_blocked ();
	QCPP_DONEG ();
}
void func_pump_think ()
{
	float* const qg = qcvm->globals;
	qc::func_pump_think (game::self ());
	QCPP_DONEG ();
}
void func_pump ()
{
	float* const qg = qcvm->globals;
	qc::func_pump (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
