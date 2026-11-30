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
constexpr int fileexists = 301;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int makestatic = 47;
constexpr int find = 17;
constexpr int objerror = 10;
constexpr int setorigin = 3;
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int precache_sound = 18;
constexpr int bprint = 21;
constexpr int setsize = 5;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_misc2.qc:36
void misc_tree ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_tree, 2);
	float t0;
	// if(!fileexists("progs/tree1.mdl")) { remove(self); return; }
	t0 = QBUILTINF(qb::fileexists, QSTR(62824, "progs/tree1.mdl"));
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// precache_model("progs/tree1.mdl");
	QBUILTIN(qb::precache_model, QSTR(62824, "progs/tree1.mdl"));
	// setmodel(self, "progs/tree1.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62824, "progs/tree1.mdl"));
	// if(vr_spawn_live) return; // QVR: the toolgun's stays an entity (made static, the edict went: nothing spawned)
	if (G->vr_spawn_live != 0.0f)
	{
		return;
	}
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// }
}

// honey_misc2.qc:50
void info_stuffcmd_do ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_stuffcmd_do, 4);
	int isc;
	// isc = find(world, classname, "info_stuffcmd");
	isc = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62825, "info_stuffcmd"));
	// while(isc){
	for (;;)
	{
		frame.loop (1);
		if (!isc) break;
		// stuffcmd(self, isc.message);
		qc::stuffcmd(G->self.ofs (), QI(E(isc)->message.bits ()));
		// stuffcmd(self, "\n");
		qc::stuffcmd(G->self.ofs (), QSTR(53510, "\n"));
		// isc = find(isc, classname, "info_stuffcmd");
		isc = QBUILTINI(qb::find, isc, fld::classname, QSTR(62825, "info_stuffcmd"));
	}
	// }
	// }
}

/*QUAKED info_stuffcmd (0 .5 .8) ?
    puts the specified message into the console when the client spawns.

*/
// honey_misc2.qc:65
void info_stuffcmd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_stuffcmd, 3);
	const Ent self = game::self ();
	// if(self.message == "") SUB_Remove();
	if (QCPP_SEQ(self->message, QSTR(53425, "")))
	{
		qc::SUB_Remove();
	}
	// }
}

// honey_misc2.qc:74
void trigger_settarget_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_settarget_use, 4);
	const Ent self = game::self ();
	int t;
	// t = find(world, targetname, self.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(t){
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// t.target = self.message;
		Ent (t).set (&qfields::target, self->message);
		// t = find(t, targetname, self.target);
		t = QBUILTINI(qb::find, t, fld::targetname, self->target.bits ());
	}
	// }
	// SUB_Remove();
	qc::SUB_Remove();
	// }
}

/*QUAKED trigger_settarget (0 .5 .8) ?
    When triggered this enetity changes the target field of the target entity to its
    own message field. Useful for path_corners or trigger_teleports

*/
// honey_misc2.qc:90
void trigger_settarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_settarget, 3);
	const Ent self = game::self ();
	// if(!self.target)
	if (QCPP_SNOT(self->target))
	{
		// objerror("setTarget with no Target!\n");
		QBUILTIN(qb::objerror, QSTR(62826, "setTarget with no Target!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		return;
	}
	// if(!self.message)
	if (QCPP_SNOT(self->message))
	{
		// objerror("setTarget with no Message!\n");
		QBUILTIN(qb::objerror, QSTR(62827, "setTarget with no Message!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		return;
	}
	// self.use = trigger_settarget_use;
	self.set (&qfields::use, G->trigger_settarget_use);
	// }
}

// honey_misc2.qc:113
void trigger_setmessage_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setmessage_use, 4);
	const Ent self = game::self ();
	int t;
	// t = find(world, targetname, self.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// while(t){
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// t.message = self.message;
		Ent (t).set (&qfields::message, self->message);
		// t = find(t, targetname, self.target);
		t = QBUILTINI(qb::find, t, fld::targetname, self->target.bits ());
	}
	// }
	// SUB_Remove();
	qc::SUB_Remove();
	// }
}

/*QUAKED trigger_setmessage (0 .5 .8) ?
    When triggered this enetity changes the target field of the target entity to its
    own message field. Useful for path_corners or trigger_teleports

*/
// honey_misc2.qc:129
void trigger_setmessage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setmessage, 3);
	const Ent self = game::self ();
	// if(!self.target)
	if (QCPP_SNOT(self->target))
	{
		// objerror("setMessage with no Target!\n");
		QBUILTIN(qb::objerror, QSTR(62828, "setMessage with no Target!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		return;
	}
	// if(!self.message)
	if (QCPP_SNOT(self->message))
	{
		// objerror("setMessage with no Message!\n");
		QBUILTIN(qb::objerror, QSTR(62829, "setMessage with no Message!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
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
void func_refwall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_refwall, 3);
	const Ent self = game::self ();
	int ref, myModel;
	glm::vec3 refOrigin;
	// if(self.target != NULLSTR)
	if (QI(QCPP_SNE(self->target, I(616))))
	{
		// ref = find(world, targetname, self.target);
		ref = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
		// if(!ref)
		if (!ref)
		{
			// {    objerror("Warning: RefWall without valid reference! (target = ");
			QBUILTIN(qb::objerror, QSTR(62830, "Warning: RefWall without valid reference! (target = "));
			// objerror(self.target);
			QBUILTIN(qb::objerror, self->target.bits ());
			// objerror(")\n");
			QBUILTIN(qb::objerror, QSTR(62831, ")\n"));
			// SUB_Remove();
			qc::SUB_Remove();
			// return;
			return;
		}
		// refOrigin = ref.pos1;
		refOrigin = E(ref)->pos1;
		// myModel = ref.model;
		myModel = E(ref)->model.id ();
		// }else if(self.model != NULLSTR){
	}
	else if (QI(QCPP_SNE(self->model, I(616))))
	{
		// refOrigin = '0 0 0';
		refOrigin = glm::vec3(0.0f, 0.0f, 0.0f);
		// myModel = self.model;
		myModel = self->model.id ();
		// precache_model(self.model);
		QBUILTIN(qb::precache_model, self->model.bits ());
		// }else{
		// SUB_Remove();
	}
	else
	{
		qc::SUB_Remove();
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
	QBUILTIN(qb::setmodel, G->self, myModel);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// }
}

// honey_misc2.qc:213
glm::vec3 missile_check_aimhelp (int client, glm::vec3 morg, glm::vec3 defaultvec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::missile_check_aimhelp, 2);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float dist, t0;
	int aimhelp;
	glm::vec3 aimPoint;
	// if(cvar_hget(cvarh_sv_aim) >= 3)
	t0 = qbi::cvar_hget(G->cvarh_sv_aim) >= 3.0f;
	if (QI(t0))
	{
		// return defaultvec;
		return defaultvec;
	}
	// aimhelp = find(world, classname, "info_aimhelp_rocket");
	aimhelp = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62832, "info_aimhelp_rocket"));
	// while(aimhelp)
	for (;;)
	{
		frame.loop (1);
		if (!aimhelp) break;
		// dist = vlen(morg - aimhelp.origin);
		dist = qbi::vlen(morg - E(aimhelp)->origin);
		// if(dist < aimhelp.distance && dist > aimhelp.volume) //160 = radiusdamage done by rockets
		t0 = dist < E(aimhelp)->distance;
		if (QI(t0))
		{
			t1 = dist > E(aimhelp)->volume;
		}
		if (t0 && t1)
		{
			// traceline (morg, aimhelp.origin, FALSE, client);
			QBUILTIN(qb::traceline, morg, E(aimhelp)->origin, G->cVR_OffHand, client);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// aimPoint = morg + (defaultvec * dist);
				aimPoint = morg + (defaultvec * dist);
				// dist = vlen(aimPoint - aimhelp.origin);
				dist = qbi::vlen(aimPoint - E(aimhelp)->origin);
				// if(dist < aimhelp.lip){
				if (dist < E(aimhelp)->lip)
				{
					// return normalize(aimhelp.origin - morg);
					return qbi::normalize(E(aimhelp)->origin - morg);
				}
				// aimhelp = find(aimhelp, classname, "info_aimhelp_rocket");
			}
		}
		aimhelp = QBUILTINI(qb::find, aimhelp, fld::classname, QSTR(62832, "info_aimhelp_rocket"));
	}
	// }
	// return defaultvec;
	return defaultvec;
}

/*QUAKED info_aimhelp_rocket (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a helpful aim target for rockets.
*/
// honey_misc2.qc:263
void info_aimhelp_rocket ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_aimhelp_rocket, 2);
	const Ent self = game::self ();
	// if(!self.distance)
	if (!QI(self->distance))
	{
		// self.distance = 768; //Max distance
		self.set (&qfields::distance, 768.0f);
	}
	// if(!self.volume)
	if (!QI(self->volume))
	{
		// self.volume = 160; //Min distance
		self.set (&qfields::volume, 160.0f);
	}
	// if(!self.lip)
	if (!QI(self->lip))
	{
		// self.lip = 32; //Maximum path correction in distance aimed away from self, not degrees
		self.set (&qfields::lip, 32.0f);
	}
	// };
}

// honey_misc2.qc:286
void PlayerLingerInPit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerLingerInPit, 6);
	// fog_setOverride(self, '0 0 0', 16, 0.0 , 10);
	I(OFS_PARM0) = G->self.ofs ();
	QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 16.0f;
	F(OFS_PARM3) = 0.0f;
	F(OFS_PARM4) = 10.0f;
	QCPP_CALL(396379, 5, qct::fog_setOverride);
	// }
}

// honey_misc2.qc:292
void PlayerHitPitBottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerHitPitBottom, 6);
	const Ent self = game::self ();
	float t0;
	// sound(self, CHAN_VOICE, "player/land2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56591, "player/land2.wav"), 1.0f, G->TRUE_);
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
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, -8.0f));
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// self.angles_x = 0;
	QSETF(G->self, fld::angles_x, 396409, 0.0f);
	// self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 396411, 0.0f);
	// fog_releaseOverride(self);
	qc::fog_releaseOverride(G->self.ofs ());
	// fog_setOverride(self, '1 0 0', 16, 1.0, 0.1);
	qc::fog_setOverride(G->self.ofs (), glm::vec3(1.0f, 0.0f, 0.0f), 16.0f, 1.0f, 0.100000001f);
	// ClientObituary(self, self.enemy);
	qc::ClientObituary(G->self.ofs (), QI(self->enemy.bits ()));
	// self.deadflag = DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.health = -45 - (30*random());
	t0 = 30.0f * qbi::random();
	self.set (&qfields::health, -45.0f - t0);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// self.think = PlayerLingerInPit;
	self.set (&qfields::think, G->PlayerLingerInPit);
	// }
}

// honey_misc2.qc:325
void PlayerStartFallInPit (int client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerStartFallInPit, 3);
	float t0;
	int oself;
	// if(client.state == STATE_FALLING) return;
	if (E(client)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// client.state = STATE_FALLING;
	Ent (client).set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// sound(other, CHAN_VOICE, "ambience/windfly.wav", 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QSTR(56865, "ambience/windfly.wav"), 1.0f, G->TRUE_);
	// centerprint(client, "\nOh no!\n");
	qc::centerprint(client, QSTR(62833, "\nOh no!\n"));
	// client.weaponmodel="";
	Ent (client).set (&qfields::weaponmodel, game::Str (QSTR(53425, "")));
	// client.nextthink = -1;
	Ent (client).set (&qfields::nextthink, -1.0f);
	// client.deadflag = DEAD_DYING;
	Ent (client).set (&qfields::deadflag, G->TRUE_);
	// client.flags = client.flags - (client.flags & FL_ONGROUND);
	t0 = E(client)->flags - (float)((int)E(client)->flags & (int)G->FL_ONGROUND_);
	Ent (client).set (&qfields::flags, t0);
	// client.movetype = MOVETYPE_TOSS;
	Ent (client).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// client.enemy = self.owner;
	Ent (client).set (&qfields::enemy, E(G->self)->owner);
	// oself = self;
	oself = G->self.ofs ();
	// self = client;
	G->self = Ent (client);
	// SUB_DoLater(PlayerHitPitBottom, 1.5 + (random() * 2.5));
	t0 = qbi::random() * 2.5f;
	qc::SUB_DoLater(G->PlayerHitPitBottom.num (), 1.5f + t0);
	// self = oself;
	G->self = Ent (oself);
	// };
}

// honey_misc2.qc:352
float deathpit_getDepthFraction (int pit, glm::vec3 point)
{
	const FnFrame frame (fnum::deathpit_getDepthFraction, 4);
	float depth, min_z, max_z;
	// max_z = pit.height;
	max_z = E(pit)->height;
	// min_z = pit.lip;
	min_z = E(pit)->lip;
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
	const FnFrame frame (fnum::deathpit_checkplayer_think, 4);
	const Ent self = game::self ();
	float depth;
	glm::vec3 o;
	// depth = deathpit_getDepthFraction(self.owner, self.enemy.origin);
	depth = qc::deathpit_getDepthFraction(QI(self->owner.bits ()), E(self->enemy)->origin);
	// if(depth <= 1){ //FUCK YOU FUUUUUUCK
	if (depth <= 1.0f)
	{
		// depth = 1 - depth;
		depth = 1.0f - depth;
		// depth = 1 - (depth * depth);
		depth = 1.0f - (depth * depth);
	}
	// fog_setOverrideFraction(self.enemy, 1 - depth);
	qc::fog_setOverrideFraction(QI(self->enemy.bits ()), 1.0f - depth);
	// if(depth <= 0){
	if (depth <= 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// }else if(depth <= 0.65){
	if (depth <= 0.649999976f)
	{
		// if(self.enemy.flags & FL_GODMODE) {
		if ((float)((int)E(self->enemy)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// o = self.enemy.origin;
			o = E(self->enemy)->origin;
			// o_z = 0;
			o.z = 0.0f;
			// setorigin(self.enemy, o);
			QBUILTIN(qb::setorigin, self->enemy.bits (), o);
			// stuffcmd(self.enemy, "\nnoclip\n");
			qc::stuffcmd(QI(self->enemy.bits ()), QSTR(62834, "\nnoclip\n"));
			// centerprint(self.enemy,"Saved by the godmode!\n");
			qc::centerprint(QI(self->enemy.bits ()), QSTR(62835, "Saved by the godmode!\n"));
			// self.enemy.trigger_field = world;
			Ent (self->enemy).set (&qfields::trigger_field, G->world);
			// fog_releaseOverride(self.enemy);
			qc::fog_releaseOverride(QI(self->enemy.bits ()));
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			return;
		}
		// PlayerStartFallInPit(self.enemy);
		qc::PlayerStartFallInPit(QI(self->enemy.bits ()));
		// }else if(depth >= 1){
	}
	else if (depth >= 1.0f)
	{
		// fog_releaseOverride(self.enemy);
		qc::fog_releaseOverride(QI(self->enemy.bits ()));
		// self.enemy.trigger_field = world;
		Ent (self->enemy).set (&qfields::trigger_field, G->world);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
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
	const FnFrame frame (fnum::deathpit_checkmonster_think, 4);
	const Ent self = game::self ();
	float depth;
	// depth = deathpit_getDepthFraction(self.owner, self.enemy.origin);
	depth = qc::deathpit_getDepthFraction(QI(self->owner.bits ()), E(self->enemy)->origin);
	// if(depth <= 0.1) {
	if (depth <= 0.100000001f)
	{
		// Killed(self.enemy, self.owner);
		qc::Killed(QI(self->enemy.bits ()), QI(self->owner.bits ()));
		// remove(self.enemy);
		QBUILTIN(qb::remove, self->enemy.bits ());
		// remove(self);
		QBUILTIN(qb::remove, G->self);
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
	const FnFrame frame (fnum::deathpit_MissileTouch, 3);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction(QI(E(G->self)->groundentity.bits ()), E(G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		return;
	}
	// T_MissileTouch();
	qc::T_MissileTouch();
	// }
}

// honey_misc2.qc:442
void deathpit_GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_GrenadeTouch, 3);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction(QI(E(G->self)->groundentity.bits ()), E(G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		return;
	}
	// GrenadeTouch();
	qc::GrenadeTouch();
	// }
}

// honey_misc2.qc:458
void deathpit_ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_ZombieGrenadeTouch, 3);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction(QI(E(G->self)->groundentity.bits ()), E(G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		return;
	}
	// ZombieGrenadeTouch();
	qc::ZombieGrenadeTouch();
	// };
}

// honey_misc2.qc:474
void deathpit_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::deathpit_touch, 3);
	float depth;
	int t0;
	// if(other.classname == "player"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// if(other.trigger_field) return;
		if (E(G->other)->trigger_field)
		{
			return;
		}
		// tmp = spawn();
		t0 = QBUILTINI(qb::spawn);
		// tmp.enemy = other;
		Ent (t0).set (&qfields::enemy, G->other);
		// tmp.owner = self;
		Ent (t0).set (&qfields::owner, G->self);
		// other.trigger_field = tmp;
		Ent (G->other).set (&qfields::trigger_field, Ent (t0));
		// tmp.think = deathpit_checkplayer_think;
		Ent (t0).set (&qfields::think, G->deathpit_checkplayer_think);
		// tmp.nextthink = time + 0.1;
		Ent (t0).set (&qfields::nextthink, G->time + 0.100000001f);
		// self = tmp;
		G->self = Ent (t0);
		// fog_setOverrideConditional(self.enemy,'0 0 0', 3, 0);
		qc::fog_setOverrideConditional(QI(E(G->self)->enemy.bits ()), glm::vec3(0.0f, 0.0f, 0.0f), 3.0f, 0.0f);
		// }
		return;
	}
	// }else if(other.classname == "missile"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(55215, "missile")))
	{
		// other.groundentity = self;
		Ent (G->other).set (&qfields::groundentity, G->self);
		// other.touch = deathpit_MissileTouch;
		Ent (G->other).set (&qfields::touch, G->deathpit_MissileTouch);
		// }
		return;
	}
	// }else if(other.classname == "grenade"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53559, "grenade")))
	{
		// other.groundentity = self;
		Ent (G->other).set (&qfields::groundentity, G->self);
		// other.touch = deathpit_GrenadeTouch;
		Ent (G->other).set (&qfields::touch, G->deathpit_GrenadeTouch);
		// }
		return;
	}
	// }else if(other.classname == "zgrenade"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(62060, "zgrenade")))
	{
		// other.groundentity = self;
		Ent (G->other).set (&qfields::groundentity, G->self);
		// other.touch = deathpit_ZombieGrenadeTouch;
		Ent (G->other).set (&qfields::touch, G->deathpit_ZombieGrenadeTouch);
		// }
		return;
	}
	// }else if(other.flags & FL_MONSTER){
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if(other.trigger_field) return;
		if (E(G->other)->trigger_field)
		{
			return;
		}
		// tmp = spawn();
		t0 = QBUILTINI(qb::spawn);
		// other.trigger_field = tmp;
		Ent (G->other).set (&qfields::trigger_field, Ent (t0));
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
	depth = qc::deathpit_getDepthFraction(G->self.ofs (), E(G->other)->origin);
	// if(depth < 0.1){
	if (depth < 0.100000001f)
	{
		// self = other;
		G->self = G->other;
		// SUB_DoLater(SUB_Remove, 0.1);
		qc::SUB_DoLater(G->SUB_Remove.num (), 0.100000001f);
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
void trigger_deathpit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_deathpit, 2);
	const Ent self = game::self ();
	// precache_sound("ambience/windfly.wav");
	QBUILTIN(qb::precache_sound, QSTR(56865, "ambience/windfly.wav"));
	// InitTrigger ();
	qc::InitTrigger();
	// if(!self.height)
	if (!QI(self->height))
	{
		// self.height = self.absmax_z;
		self.set (&qfields::height, self->absmax.z);
	}
	// if(!self.lip)
	if (!QI(self->lip))
	{
		// self.lip = self.absmin_z + 160;
		self.set (&qfields::lip, self->absmin.z + 160.0f);
	}
	// self.touch = deathpit_touch;
	self.set (&qfields::touch, G->deathpit_touch);
	// };
}

// honey_misc2.qc:572
void door_do (int action)
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_do, 1);
	int starte;
	// starte = self;
	starte = G->self.ofs ();
	// action ();
s396704:
	frame.loop (1);
	QCALLD(action);
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// } while ((self != starte) && (self != world));
	if ((G->self.ofs () != starte) && (G->self != G->world)) goto s396704;
	// };
}

// honey_misc2.qc:589
void door_temp_trigger_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::door_temp_trigger_check, 4);
	float player_inside;
	int oself;
	// oself = self;
	oself = G->self.ofs ();
	// if(self.state == DTT_STATE_CLOSED)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// player_inside = trigger_touching(activator);
	player_inside = qc::trigger_touching(G->activator.ofs ());
	// if(activator.health <= 0) player_inside = FALSE;
	if (E(G->activator)->health <= 0.0f)
	{
		player_inside = G->cVR_OffHand;
	}
	// if(player_inside){
	if (player_inside != 0.0f)
	{
		// if(self.state == DTT_STATE_ENTERED){
		if (E(G->self)->state == G->TRUE_)
		{
			// self.state = DTT_STATE_OPENING;
			game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
			// self = self.owner;
			G->self = E(G->self)->owner;
			// if(self.message != "")
			if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
			{
				// centerprint(activator, self.message);
				qc::centerprint(G->activator.ofs (), QI(E(G->self)->message.bits ()));
				// sound(activator, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
				qc::sound(G->activator.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
			}
			// door_do(door_go_up);
			qc::door_do(G->door_go_up.num ());
			// }else if(self.state == DTT_STATE_OPENING){
		}
		else
		{
			if (E(G->self)->state == G->VR_ATT_DAGGER_)
			{
				// if(self.owner.state == STATE_TOP){ // Hit the top
				if (!(E(E(G->self)->owner)->state == G->cVR_OffHand)) goto s396791;
				// SUB_Remove(); //Bye bye
				qc::SUB_Remove();
				// return;
				return;
			}
			// }else if(self.state == DTT_STATE_CLOSING){
			if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.state = DTT_STATE_OPENING;
				game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
				// self = self.owner;
				G->self = E(G->self)->owner;
				// door_do(door_go_up);
				qc::door_do(G->door_go_up.num ());
			}
			// }else{ // Player is NOT inside
			// if(self.state == DTT_STATE_ENTERED){
		}
	}
	else
	{
		if (E(G->self)->state == G->TRUE_)
		{
			// self.state = DTT_STATE_CLOSED;
			game::self ().set (&qfields::state, 0.0f);
			// return; //how did we even get here?
			return;
		}
		// }else if(self.state == DTT_STATE_OPENING){
		if (E(G->self)->state == G->VR_ATT_DAGGER_)
		{
			// self.state = DTT_STATE_CLOSING;
			game::self ().set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// self = self.owner;
			G->self = E(G->self)->owner;
			// door_do(door_go_down);
			qc::door_do(G->door_go_down.num ());
			// }else if(self.state == DTT_STATE_CLOSING){
		}
		else if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(self.owner.state == STATE_BOTTOM){ // Hit the bottom
			if (E(E(G->self)->owner)->state == G->TRUE_)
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
	const FnFrame frame (fnum::door_temp_trigger_touch, 3);
	// if(self.state != DTT_STATE_CLOSED) //Already started opening it
	if (E(G->self)->state != G->cVR_OffHand)
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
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
	qc::door_temp_trigger_check();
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
void func_door_temp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_door_temp, 3);
	const Ent self = game::self ();
	glm::vec3 v0, v1;
	// if(self.sounds == 0)
	if (self->sounds == 0.0f)
	{
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
		// self.noise1 = "misc/null.wav";
		self.set (&qfields::noise1, game::Str (QSTR(54326, "misc/null.wav")));
		// self.noise2 = "misc/null.wav";
		self.set (&qfields::noise2, game::Str (QSTR(54326, "misc/null.wav")));
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("doors/drclos4.wav");
		QBUILTIN(qb::precache_sound, QSTR(55537, "doors/drclos4.wav"));
		// precache_sound("doors/doormv1.wav");
		QBUILTIN(qb::precache_sound, QSTR(55538, "doors/doormv1.wav"));
		// self.noise1 = "doors/drclos4.wav";
		self.set (&qfields::noise1, game::Str (QSTR(55537, "doors/drclos4.wav")));
		// self.noise2 = "doors/doormv1.wav";
		self.set (&qfields::noise2, game::Str (QSTR(55538, "doors/doormv1.wav")));
	}
	// if(self.sounds == 2)
	if (self->sounds == 2.0f)
	{
		// precache_sound("doors/hydro1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56702, "doors/hydro1.wav"));
		// precache_sound("doors/hydro2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56703, "doors/hydro2.wav"));
		// self.noise2 = "doors/hydro1.wav";
		self.set (&qfields::noise2, game::Str (QSTR(56702, "doors/hydro1.wav")));
		// self.noise1 = "doors/hydro2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56703, "doors/hydro2.wav")));
	}
	// if(self.sounds == 3)
	if (self->sounds == 3.0f)
	{
		// precache_sound("doors/stndr1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56704, "doors/stndr1.wav"));
		// precache_sound("doors/stndr2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56705, "doors/stndr2.wav"));
		// self.noise2 = "doors/stndr1.wav";
		self.set (&qfields::noise2, game::Str (QSTR(56704, "doors/stndr1.wav")));
		// self.noise1 = "doors/stndr2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56705, "doors/stndr2.wav")));
	}
	// if(self.sounds == 4)
	if (self->sounds == 4.0f)
	{
		// precache_sound("doors/ddoor1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56706, "doors/ddoor1.wav"));
		// precache_sound("doors/ddoor2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56707, "doors/ddoor2.wav"));
		// self.noise1 = "doors/ddoor2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(56707, "doors/ddoor2.wav")));
		// self.noise2 = "doors/ddoor1.wav";
		self.set (&qfields::noise2, game::Str (QSTR(56706, "doors/ddoor1.wav")));
	}
	// if(!self.movedir)
	if (qvnot(self->movedir))
	{
		// SetMovedir ();
		qc::SetMovedir();
	}
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.classname = "door_temp";
	self.set (&qfields::classname, game::Str (QSTR(62836, "door_temp")));
	// self.spawnflags = self.spawnflags & DOOR_START_OPEN; //Clear all but this one
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags & (int)G->TRUE_));
	// self.spawnflags = self.spawnflags | DOOR_TRIGGER_ON_END; //Add this one
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// self.blocked = door_blocked;
	self.set (&qfields::blocked, G->door_blocked);
	// if(!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 100;
		self.set (&qfields::speed, 100.0f);
	}
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// if(!self.lip)
	if (!QI(self->lip))
	{
		// self.lip = 8;
		self.set (&qfields::lip, 8.0f);
	}
	// if(!self.cnt)
	if (!QI(self->cnt))
	{
		// self.cnt = 5; //How many times faster it closes than opens
		self.set (&qfields::cnt, 5.0f);
	}
	// if(!self.dmg)
	if (!QI(self->dmg))
	{
		// self.dmg = 2;
		self.set (&qfields::dmg, 2.0f);
	}
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// if(!self.pos2)
	if (qvnot(self->pos2))
	{
		// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
		v0 = self->pos1;
		v1 = self->movedir;
		v0 = v0 + (v1 * (qbi::fabs(qdot(self->movedir, self->size)) - self->lip));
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
		QBUILTIN(qb::setorigin, G->self, self->pos2);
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
	const FnFrame frame (fnum::hublevel_touch, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float noexit;
	int t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// noexit = cvar_hget(cvarh_noexit);
	noexit = qbi::cvar_hget(G->cvarh_noexit);
	// if((noexit == 1) || ((noexit == 2) && (mapname != "start")))
	t0 = QI(noexit == 1.0f);
	if (!t0)
	{
		t1 = (noexit == 2.0f) && QCPP_SNE(G->mapname, QSTR(54065, "start"));
	}
	if (QF(t0) || t1)
	{
		// T_Damage(other, self, self, 50000);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 50000.0f);
		// return;
		return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// bprint(other.netname);
		QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
		// bprint(" exited the level\n");
		QBUILTIN(qb::bprint, QSTR(56531, " exited the level\n"));
	}
	// serverflags = serverflags | self.spawnflags;
	G->serverflags = (float)((int)G->serverflags | (int)E(G->self)->spawnflags);
	// if((serverflags & (LEVEL_1|LEVEL_2)) == (LEVEL_1|LEVEL_2)){
	if ((float)((int)G->serverflags & (int)6.0f) == 6.0f)
	{
		// nextmap = "h_end";
		G->nextmap = game::Str (QSTR(54070, "h_end"));
		// }else if(serverflags & LEVEL_1){
	}
	else if ((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// nextmap = "h_hub1";
		G->nextmap = game::Str (QSTR(54068, "h_hub1"));
		// }else if(serverflags & LEVEL_2){
	}
	else if ((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// nextmap = "h_hub2";
		G->nextmap = game::Str (QSTR(54069, "h_hub2"));
	}
	// SUB_UseTargets ();
	qc::SUB_UseTargets();
	// if((self.spawnflags & 1) && (deathmatch == 0))
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)1.0f));
	if (QF(t0) && (G->deathmatch == 0.0f))
	{
		// GotoNextMap();
		qc::GotoNextMap();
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
void trigger_backtohub ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_backtohub, 2);
	const Ent self = game::self ();
	// precache_sound("misc/null.wav"); //Don't ask
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// precache_sound("misc/runekey.wav"); //Don't ask
	QBUILTIN(qb::precache_sound, QSTR(53968, "misc/runekey.wav"));
	// if(!self.spawnflags)
	if (!QI(self->spawnflags))
	{
		// objerror ("backtohub without level flag set");
		QBUILTIN(qb::objerror, QSTR(62837, "backtohub without level flag set"));
	}
	// InitTrigger ();
	qc::InitTrigger();
	// self.touch = hublevel_touch;
	self.set (&qfields::touch, G->hublevel_touch);
	// };
}

// honey_misc2.qc:856
float ghost_func (float t, float d)
{
	const FnFrame frame (fnum::ghost_func, 3);
	float at, min_, max_;
	// at = mod(t, d);
	at = qc::mod(t, d);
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
		return qc::tween_f(min_, max_, at);
	}
	// at = (at - 0.5) * 2;
	at = (at - 0.5f) * 2.0f;
	// return tween_f_sq(max, min, at);
	return qc::tween_f_sq(max_, min_, at);
}

// honey_misc2.qc:877
void ghost_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_think, 2);
	const Ent self = game::self ();
	float value, value2;
	int starte, e;
	// starte = e = self.owner;
	e = self->owner.ofs ();
	starte = e;
	// value = sin_interpolate(((time+e.delay)* e.speed) * 10);
s397053:
	frame.loop (6);
	value = qc::sin_interpolate(((G->time + E(e)->delay) * E(e)->speed) * 10.0f);
	// value2 = sin_interpolate(((time+e.delay)* e.speed * 12));
	value2 = qc::sin_interpolate(((G->time + E(e)->delay) * E(e)->speed) * 12.0f);
	// e.alpha = ((value2 + 1) * 0.2) + 0.2;
	Ent (e).set (&qfields::alpha, ((value2 + 1.0f) * 0.200000003f) + 0.200000003f);
	// e.velocity_z = (value * 5);
	QSETF(e, fld::velocity_z, 397073, value * 5.0f);
	// e = e.oldenemy;
	e = E(e)->oldenemy.ofs ();
	// }while(e != world && e != starte);
	if ((e != G->world.ofs ()) && (e != starte)) goto s397053;
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// honey_misc2.qc:899
void ghost_think_OLD ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_think_OLD, 3);
	const Ent self = game::self ();
	float value, value2, dist, caunt, t0;
	int starte, e;
	// starte = e = self.owner;
	e = self->owner.ofs ();
	starte = e;
	// float caunt = 0;
	caunt = 0.0f;
	// value = ghost_func(time+e.delay, e.speed);
s397087:
	frame.loop (5);
	value = qc::ghost_func(G->time + E(e)->delay, E(e)->speed);
	// value2 = ghost_func(time+e.delay, e.speed * 0.5);
	value2 = qc::ghost_func(G->time + E(e)->delay, E(e)->speed * 0.5f);
	// e.alpha = (value2 * 0.5) + 0.3;
	Ent (e).set (&qfields::alpha, (value2 * 0.5f) + 0.300000012f);
	// dist = e.origin_z - e.oldorigin_z;
	dist = E(e)->origin.z - E(e)->oldorigin.z;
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
	t0 = ((value - 0.5f) * 50.0f) + E(e)->dmg;
	QSETF(e, fld::velocity_z, 397121, t0);
	// caunt = caunt + 1;
	caunt = caunt + 1.0f;
	// e = e.oldenemy;
	e = E(e)->oldenemy.ofs ();
	// } while(e != world && e != starte);
	if ((e != G->world.ofs ()) && (e != starte)) goto s397087;
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// honey_misc2.qc:930
void ghost_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_touch, 3);
	int oself, t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(self.attack_finished > time)
	if (E(G->self)->attack_finished > G->time)
	{
		// return;
		return;
	}
	// if(self.message == "")
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		// return;
		return;
	}
	// oself = self;
	oself = G->self.ofs ();
	// self = other;
	G->self = G->other;
	// if(!infront_v(oself.dest)){
	t0 = QI(qc::infront_v(E(oself)->dest));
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
	qc::centerprint(G->other.ofs (), QI(E(G->self)->message.bits ()));
	// sound(other, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	// }
}

// honey_misc2.qc:956
void ghost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost, 2);
	const Ent self = game::self ();
	int t0;
	// if(!ghost_boss.think){
	if (!E(G->ghost_boss)->think)
	{
		// ghost_boss = spawn();
		G->ghost_boss = Ent (QBUILTINI(qb::spawn));
		// ghost_boss.classname = "ghost_manager";
		Ent (G->ghost_boss).set (&qfields::classname, game::Str (QSTR(62838, "ghost_manager")));
		// ghost_boss.think = ghost_think;
		Ent (G->ghost_boss).set (&qfields::think, G->ghost_think);
		// ghost_boss.nextthink = time + 1;
		Ent (G->ghost_boss).set (&qfields::nextthink, G->time + 1.0f);
		// ghost_boss.owner = self;
		Ent (G->ghost_boss).set (&qfields::owner, G->self);
		// ghost_boss.enemy = self;
		Ent (G->ghost_boss).set (&qfields::enemy, G->self);
		// self.oldenemy = ghost_boss;
		self.set (&qfields::oldenemy, G->ghost_boss);
		// }else{
		// self.oldenemy = ghost_boss.owner;
	}
	else
	{
		self.set (&qfields::oldenemy, E(G->ghost_boss)->owner);
		// ghost_boss.enemy.oldenemy = self;
		Ent (E(G->ghost_boss)->enemy).set (&qfields::oldenemy, G->self);
		// ghost_boss.enemy = self;
		Ent (G->ghost_boss).set (&qfields::enemy, G->self);
		// if(!self.speed) self.speed = 1 + random() * 3;
	}
	if (!QI(self->speed))
	{
		t0 = QI(qbi::random() * 3.0f);
		self.set (&qfields::speed, 1.0f + QF(t0));
	}
	// if(!self.delay) self.delay = 1 + random() * self.speed;
	if (!QI(self->delay))
	{
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::delay, 1.0f + (F(OFS_RETURN) * self->speed));
	}
	// self.dmg = 8;
	self.set (&qfields::dmg, 8.0f);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles_x, 397210, glm::vec3(0.0f, 0.0f, 0.0f));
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
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.dest = (self.mins + self.maxs) * 0.5;
	self.set (&qfields::dest, (self->mins + self->maxs) * 0.5f);
	// self.dest_z = self.dest_z - 15;
	QSETF(G->self, fld::dest_z, 397241, self->dest.z - 15.0f);
	// setsize(self, self.mins - '60 60 30', self.maxs + '60 60 30');
	QBUILTIN(qb::setsize, G->self, self->mins - glm::vec3(60.0f, 60.0f, 30.0f), self->maxs + glm::vec3(60.0f, 60.0f, 30.0f));
	// }
}

// honey_misc2.qc:1006
void func_pump_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_use, 12);
	const Ent self = game::self ();
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// sound(self, CHAN_VOICE, self.noise3, 0.8, 1.8);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), 0.800000012f, 1.79999995f);
	// sound(self, CHAN_WEAPON, "misc/null.wav", 0.8, 1.8);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(54326, "misc/null.wav"), 0.800000012f, 1.79999995f);
	// }
}

// honey_misc2.qc:1015
void func_pump_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_blocked, 3);
	// if(time < self.attack_finished) return;
	if (G->time < E(G->self)->attack_finished)
	{
		return;
	}
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg);
	// self.attack_finished = time + 0.5;
	game::self ().set (&qfields::attack_finished, G->time + 0.5f);
	// }
}

// honey_misc2.qc:1023
void func_pump_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump_think, 2);
	const Ent self = game::self ();
	float sin, dir, t, t0;
	// if(!self.search_time){
	if (!QI(self->search_time))
	{
		// self.search_time = self.ltime;
		self.set (&qfields::search_time, self->ltime);
	}
	// t = ((self.ltime - self.search_time + self.delay) * self.speed) + 5.6; //Magyck numbre!!
	t0 = self->ltime - self->search_time;
	t0 = t0 + self->delay;
	t = (t0 * self->speed) + 5.5999999f;
	// sin = sin_interpolate(t);
	sin = qc::sin_interpolate(t);
	// self.velocity = self.pos2 * sin;
	self.set (&qfields::velocity, self->pos2 * sin);
	// dir = ceil(sin);
	dir = qbi::ceil(sin);
	// if(dir != self.state){
	if (dir != self->state)
	{
		// self.state = 1 - self.state;
		self.set (&qfields::state, 1.0f - self->state);
		// if(self.state){
		if (self->state != 0.0f)
		{
			// sound(self, CHAN_VOICE, self.noise1, 0.6, 1.8);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 0.600000024f, 1.79999995f);
			// }else{
			// sound(self, CHAN_WEAPON, self.noise2, 0.6 , 1.8);
		}
		else
		{
			qc::sound(G->self.ofs (), G->TRUE_, QI(self->noise2.bits ()), 0.600000024f, 1.79999995f);
			// self.nextthink = self.ltime + 0.05;
		}
	}
	self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
	// }
}

// honey_misc2.qc:1053
void func_pump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_pump, 15);
	const Ent self = game::self ();
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles_x, 397335, glm::vec3(0.0f, 0.0f, 0.0f));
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
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if(!self.pos2) self.pos2 = '0 0 20';
	if (qvnot(self->pos2))
	{
		self.set (&qfields::pos2, glm::vec3(0.0f, 0.0f, 20.0f));
	}
	// if(!self.speed) self.speed = 12.75;
	if (!QI(self->speed))
	{
		self.set (&qfields::speed, 12.75f);
	}
	// if(!self.dmg) self.dmg = 5;
	if (!QI(self->dmg))
	{
		self.set (&qfields::dmg, 5.0f);
	}
	// self.pos2 = self.pos2 * 1.2;
	self.set (&qfields::pos2, self->pos2 * 1.20000005f);
	// if(!self.noise1) self.noise1 = "honey/ting1.wav";
	if (QCPP_SNOT(self->noise1))
	{
		self.set (&qfields::noise1, game::Str (QSTR(61169, "honey/ting1.wav")));
	}
	// if(!self.noise2) self.noise2 = "honey/ting4.wav";
	if (QCPP_SNOT(self->noise2))
	{
		self.set (&qfields::noise2, game::Str (QSTR(61172, "honey/ting4.wav")));
	}
	// if(!self.noise3) self.noise3 = "misc/null.wav";
	if (QCPP_SNOT(self->noise3))
	{
		self.set (&qfields::noise3, game::Str (QSTR(54326, "misc/null.wav")));
	}
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, self->noise1.bits ());
	// precache_sound(self.noise2);
	QBUILTIN(qb::precache_sound, self->noise2.bits ());
	// precache_sound(self.noise3);
	QBUILTIN(qb::precache_sound, self->noise3.bits ());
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
	float *const qg = qcvm->globals;
	qc::misc_tree ();
	QCPP_DONEG();
}
void info_stuffcmd_do ()
{
	float *const qg = qcvm->globals;
	qc::info_stuffcmd_do ();
	QCPP_DONEG();
}
void info_stuffcmd ()
{
	float *const qg = qcvm->globals;
	qc::info_stuffcmd ();
	QCPP_DONEG();
}
void trigger_settarget_use ()
{
	float *const qg = qcvm->globals;
	qc::trigger_settarget_use ();
	QCPP_DONEG();
}
void trigger_settarget ()
{
	float *const qg = qcvm->globals;
	qc::trigger_settarget ();
	QCPP_DONEG();
}
void trigger_setmessage_use ()
{
	float *const qg = qcvm->globals;
	qc::trigger_setmessage_use ();
	QCPP_DONEG();
}
void trigger_setmessage ()
{
	float *const qg = qcvm->globals;
	qc::trigger_setmessage ();
	QCPP_DONEG();
}
void func_refwall ()
{
	float *const qg = qcvm->globals;
	qc::func_refwall ();
	QCPP_DONEG();
}
void missile_check_aimhelp ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::missile_check_aimhelp (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void info_aimhelp_rocket ()
{
	float *const qg = qcvm->globals;
	qc::info_aimhelp_rocket ();
	QCPP_DONEG();
}
void PlayerLingerInPit ()
{
	float *const qg = qcvm->globals;
	qc::PlayerLingerInPit ();
	QCPP_DONEG();
}
void PlayerHitPitBottom ()
{
	float *const qg = qcvm->globals;
	qc::PlayerHitPitBottom ();
	QCPP_DONEG();
}
void PlayerStartFallInPit ()
{
	float *const qg = qcvm->globals;
	qc::PlayerStartFallInPit (I(OFS_PARM0));
	QCPP_DONEG();
}
void deathpit_getDepthFraction ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::deathpit_getDepthFraction (I(OFS_PARM0), QV(OFS_PARM1));
}
void deathpit_checkplayer_think ()
{
	float *const qg = qcvm->globals;
	qc::deathpit_checkplayer_think ();
	QCPP_DONEG();
}
void deathpit_checkmonster_think ()
{
	float *const qg = qcvm->globals;
	qc::deathpit_checkmonster_think ();
	QCPP_DONEG();
}
void deathpit_MissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::deathpit_MissileTouch ();
	QCPP_DONEG();
}
void deathpit_GrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::deathpit_GrenadeTouch ();
	QCPP_DONEG();
}
void deathpit_ZombieGrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::deathpit_ZombieGrenadeTouch ();
	QCPP_DONEG();
}
void deathpit_touch ()
{
	float *const qg = qcvm->globals;
	qc::deathpit_touch ();
	QCPP_DONEG();
}
void trigger_deathpit ()
{
	float *const qg = qcvm->globals;
	qc::trigger_deathpit ();
	QCPP_DONEG();
}
void door_do ()
{
	float *const qg = qcvm->globals;
	qc::door_do (I(OFS_PARM0));
	QCPP_DONEG();
}
void door_temp_trigger_check ()
{
	float *const qg = qcvm->globals;
	qc::door_temp_trigger_check ();
	QCPP_DONEG();
}
void door_temp_trigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::door_temp_trigger_touch ();
	QCPP_DONEG();
}
void func_door_temp ()
{
	float *const qg = qcvm->globals;
	qc::func_door_temp ();
	QCPP_DONEG();
}
void hublevel_touch ()
{
	float *const qg = qcvm->globals;
	qc::hublevel_touch ();
	QCPP_DONEG();
}
void trigger_backtohub ()
{
	float *const qg = qcvm->globals;
	qc::trigger_backtohub ();
	QCPP_DONEG();
}
void ghost_func ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ghost_func (F(OFS_PARM0), F(OFS_PARM1));
}
void ghost_think ()
{
	float *const qg = qcvm->globals;
	qc::ghost_think ();
	QCPP_DONEG();
}
void ghost_think_OLD ()
{
	float *const qg = qcvm->globals;
	qc::ghost_think_OLD ();
	QCPP_DONEG();
}
void ghost_touch ()
{
	float *const qg = qcvm->globals;
	qc::ghost_touch ();
	QCPP_DONEG();
}
void ghost ()
{
	float *const qg = qcvm->globals;
	qc::ghost ();
	QCPP_DONEG();
}
void func_pump_use ()
{
	float *const qg = qcvm->globals;
	qc::func_pump_use ();
	QCPP_DONEG();
}
void func_pump_blocked ()
{
	float *const qg = qcvm->globals;
	qc::func_pump_blocked ();
	QCPP_DONEG();
}
void func_pump_think ()
{
	float *const qg = qcvm->globals;
	qc::func_pump_think ();
	QCPP_DONEG();
}
void func_pump ()
{
	float *const qg = qcvm->globals;
	qc::func_pump ();
	QCPP_DONEG();
}
} // namespace qct
