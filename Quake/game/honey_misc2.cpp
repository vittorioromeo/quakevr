// honey_misc2.cpp -- the game code of QuakeC's honey_misc2.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_zombie.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int use = 43;
constexpr int message = 99;
constexpr int origin = 10;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int distance = 539;
constexpr int volume = 540;
constexpr int lip = 528;
constexpr int items = 58;
constexpr int invisible_finished = 478;
constexpr int invincible_finished = 477;
constexpr int super_damage_finished = 479;
constexpr int radsuit_finished = 480;
constexpr int modelindex = 0;
constexpr int view_ofs = 62;
constexpr int state = 529;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
constexpr int deadflag = 61;
constexpr int health = 48;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int weaponmodel = 51;
constexpr int flags = 76;
constexpr int enemy = 75;
constexpr int trigger_field = 513;
constexpr int owner = 95;
constexpr int groundentity = 47;
constexpr int touch = 42;
constexpr int height = 536;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int spawnflags = 89;
constexpr int blocked = 45;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int cnt = 519;
constexpr int dmg = 518;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int alpha = 662;
constexpr int velocity_z = 18;
constexpr int attack_finished = 475;
constexpr int oldenemy = 469;
constexpr int delay = 512;
constexpr int takedamage = 59;
constexpr int th_die = 468;
constexpr int th_pain = 467;
constexpr int oldorigin = 13;
constexpr int dest = 502;
constexpr int dest_z = 504;
constexpr int velocity = 16;
constexpr int search_time = 472;
constexpr int noise3 = 104;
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
} // namespace

namespace qc
{

// honey_misc2.qc:36
void misc_tree ()
{
	QCPP_ENTERF(8348, 2);
	float t0;
	// if(!fileexists("progs/tree1.mdl")) { remove(self); return; }
	t0 = QBUILTINF(qb::fileexists, QSTR(62824, "progs/tree1.mdl"));
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/tree1.mdl");
	QBUILTIN(qb::precache_model, QSTR(62824, "progs/tree1.mdl"));
	// setmodel(self, "progs/tree1.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62824, "progs/tree1.mdl"));
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:50
void info_stuffcmd_do ()
{
	QCPP_ENTERF(8349, 4);
	int isc;
	// isc = find(world, classname, "info_stuffcmd");
	isc = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62825, "info_stuffcmd"));
	// while(isc){
	for (;;)
	{
		QCPP_LOOP(1);
		if (!isc) break;
		// stuffcmd(self, isc.message);
		qc::stuffcmd(G->self, QI(QF(E(isc)->message)));
		// stuffcmd(self, "\n");
		qc::stuffcmd(G->self, QSTR(53510, "\n"));
		// isc = find(isc, classname, "info_stuffcmd");
		isc = QBUILTINI(qb::find, isc, fld::classname, QSTR(62825, "info_stuffcmd"));
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED info_stuffcmd (0 .5 .8) ?
    puts the specified message into the console when the client spawns.

*/
// honey_misc2.qc:65
void info_stuffcmd ()
{
	QCPP_ENTERF(8350, 3);
	// if(self.message == "") SUB_Remove();
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		qc::SUB_Remove();
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:74
void trigger_settarget_use ()
{
	QCPP_ENTERF(8351, 4);
	int t;
	// t = find(world, targetname, self.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(t){
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// t.target = self.message;
		QSETI(t, fld::target, 396195, E(G->self)->message);
		// t = find(t, targetname, self.target);
		t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// SUB_Remove();
	qc::SUB_Remove();
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_settarget (0 .5 .8) ?
    When triggered this enetity changes the target field of the target entity to its
    own message field. Useful for path_corners or trigger_teleports

*/
// honey_misc2.qc:90
void trigger_settarget ()
{
	QCPP_ENTERF(8352, 3);
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror("setTarget with no Target!\n");
		QBUILTIN(qb::objerror, QSTR(62826, "setTarget with no Target!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.message)
	if (QCPP_SNOT(E(G->self)->message))
	{
		// objerror("setTarget with no Message!\n");
		QBUILTIN(qb::objerror, QSTR(62827, "setTarget with no Message!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.use = trigger_settarget_use;
	QSETI(G->self, fld::use, 396219, G->trigger_settarget_use);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:113
void trigger_setmessage_use ()
{
	QCPP_ENTERF(8353, 4);
	int t;
	// t = find(world, targetname, self.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// while(t){
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// t.message = self.message;
		QSETI(t, fld::message, 396229, E(G->self)->message);
		// t = find(t, targetname, self.target);
		t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
	}
	// }
	// SUB_Remove();
	qc::SUB_Remove();
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_setmessage (0 .5 .8) ?
    When triggered this enetity changes the target field of the target entity to its
    own message field. Useful for path_corners or trigger_teleports

*/
// honey_misc2.qc:129
void trigger_setmessage ()
{
	QCPP_ENTERF(8354, 3);
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror("setMessage with no Target!\n");
		QBUILTIN(qb::objerror, QSTR(62828, "setMessage with no Target!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.message)
	if (QCPP_SNOT(E(G->self)->message))
	{
		// objerror("setMessage with no Message!\n");
		QBUILTIN(qb::objerror, QSTR(62829, "setMessage with no Message!\n"));
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.use = trigger_setmessage_use;
	QSETI(G->self, fld::use, 396253, G->trigger_setmessage_use);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED func_refwall (0 .5 .8) ?
This is just a solid wall that grabs model from a pre-existing func_wall or external bmodel

Doesn't work very well.

Fuck this dumb shit forever!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
*/
// honey_misc2.qc:161
void func_refwall ()
{
	QCPP_ENTERF(8355, 3);
	int ref, myModel;
	glm::vec3 refOrigin;
	// if(self.target != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->target, I(616))))
	{
		// ref = find(world, targetname, self.target);
		ref = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// if(!ref)
		if (!ref)
		{
			// {    objerror("Warning: RefWall without valid reference! (target = ");
			QBUILTIN(qb::objerror, QSTR(62830, "Warning: RefWall without valid reference! (target = "));
			// objerror(self.target);
			QBUILTIN(qb::objerror, QF(E(G->self)->target));
			// objerror(")\n");
			QBUILTIN(qb::objerror, QSTR(62831, ")\n"));
			// SUB_Remove();
			qc::SUB_Remove();
			// return;
			QCPP_LEAVE(); return;
		}
		// refOrigin = ref.pos1;
		refOrigin = E(ref)->pos1;
		// myModel = ref.model;
		myModel = E(ref)->model;
		// }else if(self.model != NULLSTR){
	}
	else if (QI(QCPP_SNE(E(G->self)->model, I(616))))
	{
		// refOrigin = '0 0 0';
		refOrigin = glm::vec3(0.0f, 0.0f, 0.0f);
		// myModel = self.model;
		myModel = E(G->self)->model;
		// precache_model(self.model);
		QBUILTIN(qb::precache_model, QF(E(G->self)->model));
		// }else{
		// SUB_Remove();
	}
	else
	{
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
		// self.origin = self.origin - refOrigin;
	}
	QSETV3(G->self, fld::origin, 396288, E(G->self)->origin - refOrigin);
	// if(self.spawnflags & REFWALL_NOSOLID)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 396294, 0.0f);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 396296, 0.0f);
		// }else{
		// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	}
	else
	{
		QSETF(G->self, fld::movetype, 396299, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		QSETF(G->self, fld::solid, 396301, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.use = func_wall_use;
	}
	QSETI(G->self, fld::use, 396303, G->func_wall_use);
	// setmodel(self, myModel);
	QBUILTIN(qb::setmodel, G->self, myModel);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:213
glm::vec3 missile_check_aimhelp (int client, glm::vec3 morg, glm::vec3 defaultvec)
{
	QCPP_ENTERF(8356, 2);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float dist, t0;
	int aimhelp;
	glm::vec3 aimPoint;
	// if(cvar_hget(cvarh_sv_aim) >= 3)
	t0 = qbi::cvar_hget(G->cvarh_sv_aim) >= 3.0f;
	if (QI(t0))
	{
		// return defaultvec;
		return QRET(defaultvec);
	}
	// aimhelp = find(world, classname, "info_aimhelp_rocket");
	aimhelp = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62832, "info_aimhelp_rocket"));
	// while(aimhelp)
	for (;;)
	{
		QCPP_LOOP(1);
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
					return QRET(qbi::normalize(E(aimhelp)->origin - morg));
				}
				// aimhelp = find(aimhelp, classname, "info_aimhelp_rocket");
			}
		}
		aimhelp = QBUILTINI(qb::find, aimhelp, fld::classname, QSTR(62832, "info_aimhelp_rocket"));
	}
	// }
	// return defaultvec;
	return QRET(defaultvec);
}

/*QUAKED info_aimhelp_rocket (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a helpful aim target for rockets.
*/
// honey_misc2.qc:263
void info_aimhelp_rocket ()
{
	QCPP_ENTERF(8357, 2);
	// if(!self.distance)
	if (!QI(E(G->self)->distance))
	{
		// self.distance = 768; //Max distance
		QSETF(G->self, fld::distance, 396363, 768.0f);
	}
	// if(!self.volume)
	if (!QI(E(G->self)->volume))
	{
		// self.volume = 160; //Min distance
		QSETF(G->self, fld::volume, 396367, 160.0f);
	}
	// if(!self.lip)
	if (!QI(E(G->self)->lip))
	{
		// self.lip = 32; //Maximum path correction in distance aimed away from self, not degrees
		QSETF(G->self, fld::lip, 396371, 32.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:286
void PlayerLingerInPit ()
{
	QCPP_ENTERF(8358, 6);
	// fog_setOverride(self, '0 0 0', 16, 0.0 , 10);
	I(OFS_PARM0) = G->self;
	QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = 16.0f;
	F(OFS_PARM3) = 0.0f;
	F(OFS_PARM4) = 10.0f;
	QCPP_CALL(396379, 5, qct::fog_setOverride);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:292
void PlayerHitPitBottom ()
{
	QCPP_ENTERF(8359, 6);
	float t0;
	// sound(self, CHAN_VOICE, "player/land2.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56591, "player/land2.wav"), 1.0f, G->TRUE_);
	// self.items = self.items - (self.items & IT_INVISIBILITY);
	t0 = E(G->self)->items - (float)((int)E(G->self)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	QSETF(G->self, fld::items, 396391, t0);
	// self.invisible_finished = 0;    // don't die as eyes
	QSETF(G->self, fld::invisible_finished, 396393, 0.0f);
	// self.invincible_finished = 0;
	QSETF(G->self, fld::invincible_finished, 396395, 0.0f);
	// self.super_damage_finished = 0;
	QSETF(G->self, fld::super_damage_finished, 396397, 0.0f);
	// self.radsuit_finished = 0;
	QSETF(G->self, fld::radsuit_finished, 396399, 0.0f);
	// self.modelindex = modelindex_player;    // don't use eyes
	QSETF(G->self, fld::modelindex, 396401, G->modelindex_player);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 396403, 0.0f);
	// self.view_ofs = '0 0 -8';
	QSETV3(G->self, fld::view_ofs, 396405, glm::vec3(0.0f, 0.0f, -8.0f));
	// self.state = 0;
	QSETF(G->self, fld::state, 396407, 0.0f);
	// self.angles_x = 0;
	QSETF(G->self, fld::angles_x, 396409, 0.0f);
	// self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 396411, 0.0f);
	// fog_releaseOverride(self);
	qc::fog_releaseOverride(G->self);
	// fog_setOverride(self, '1 0 0', 16, 1.0, 0.1);
	qc::fog_setOverride(G->self, glm::vec3(1.0f, 0.0f, 0.0f), 16.0f, 1.0f, 0.100000001f);
	// ClientObituary(self, self.enemy);
	qc::ClientObituary(G->self, QI(QF(E(G->self)->enemy)));
	// self.deadflag = DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 396424, G->VR_ATT_DAGGER_);
	// self.health = -45 - (30*random());
	t0 = 30.0f * qbi::random();
	QSETF(G->self, fld::health, 396429, -45.0f - t0);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 396432, G->time + 1.0f);
	// self.think = PlayerLingerInPit;
	QSETI(G->self, fld::think, 396434, G->PlayerLingerInPit);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:325
void PlayerStartFallInPit (int client)
{
	QCPP_ENTERF(8360, 3);
	float t0;
	int oself;
	// if(client.state == STATE_FALLING) return;
	if (E(client)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// client.state = STATE_FALLING;
	QSETF(client, fld::state, 396441, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// sound(other, CHAN_VOICE, "ambience/windfly.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(56865, "ambience/windfly.wav"), 1.0f, G->TRUE_);
	// centerprint(client, "\nOh no!\n");
	qc::centerprint(client, QSTR(62833, "\nOh no!\n"));
	// client.weaponmodel="";
	QSETI(client, fld::weaponmodel, 396452, QSTR(53425, ""));
	// client.nextthink = -1;
	QSETF(client, fld::nextthink, 396454, -1.0f);
	// client.deadflag = DEAD_DYING;
	QSETF(client, fld::deadflag, 396456, G->TRUE_);
	// client.flags = client.flags - (client.flags & FL_ONGROUND);
	t0 = E(client)->flags - (float)((int)E(client)->flags & (int)G->FL_ONGROUND_);
	QSETF(client, fld::flags, 396462, t0);
	// client.movetype = MOVETYPE_TOSS;
	QSETF(client, fld::movetype, 396464, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// client.enemy = self.owner;
	QSETI(client, fld::enemy, 396467, E(G->self)->owner);
	// oself = self;
	oself = G->self;
	// self = client;
	G->self = client;
	// SUB_DoLater(PlayerHitPitBottom, 1.5 + (random() * 2.5));
	t0 = qbi::random() * 2.5f;
	qc::SUB_DoLater(G->PlayerHitPitBottom, 1.5f + t0);
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:352
float deathpit_getDepthFraction (int pit, glm::vec3 point)
{
	QCPP_ENTERF(8361, 4);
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
		return QRET(depth);
	}
	// else depth =  (point_z - min_z) / (max_z - min_z);
	depth = (point.z - min_z) / (max_z - min_z);
	// return depth;
	return QRET(depth);
}

// honey_misc2.qc:368
void deathpit_checkplayer_think ()
{
	QCPP_ENTERF(8362, 4);
	float depth;
	glm::vec3 o;
	// depth = deathpit_getDepthFraction(self.owner, self.enemy.origin);
	depth = qc::deathpit_getDepthFraction(QI(QF(E(G->self)->owner)), E(E(G->self)->enemy)->origin);
	// if(depth <= 1){ //FUCK YOU FUUUUUUCK
	if (depth <= 1.0f)
	{
		// depth = 1 - depth;
		depth = 1.0f - depth;
		// depth = 1 - (depth * depth);
		depth = 1.0f - (depth * depth);
	}
	// fog_setOverrideFraction(self.enemy, 1 - depth);
	qc::fog_setOverrideFraction(QI(QF(E(G->self)->enemy)), 1.0f - depth);
	// if(depth <= 0){
	if (depth <= 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// }else if(depth <= 0.65){
	if (depth <= 0.649999976f)
	{
		// if(self.enemy.flags & FL_GODMODE) {
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// o = self.enemy.origin;
			o = E(E(G->self)->enemy)->origin;
			// o_z = 0;
			o.z = 0.0f;
			// setorigin(self.enemy, o);
			QBUILTIN(qb::setorigin, QF(E(G->self)->enemy), o);
			// stuffcmd(self.enemy, "\nnoclip\n");
			qc::stuffcmd(QI(QF(E(G->self)->enemy)), QSTR(62834, "\nnoclip\n"));
			// centerprint(self.enemy,"Saved by the godmode!\n");
			qc::centerprint(QI(QF(E(G->self)->enemy)), QSTR(62835, "Saved by the godmode!\n"));
			// self.enemy.trigger_field = world;
			QSETI(E(G->self)->enemy, fld::trigger_field, 396531, G->world);
			// fog_releaseOverride(self.enemy);
			qc::fog_releaseOverride(QI(QF(E(G->self)->enemy)));
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// PlayerStartFallInPit(self.enemy);
		qc::PlayerStartFallInPit(QI(QF(E(G->self)->enemy)));
		// }else if(depth >= 1){
	}
	else if (depth >= 1.0f)
	{
		// fog_releaseOverride(self.enemy);
		qc::fog_releaseOverride(QI(QF(E(G->self)->enemy)));
		// self.enemy.trigger_field = world;
		QSETI(E(G->self)->enemy, fld::trigger_field, 396546, G->world);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 396552, G->time + 0.0199999996f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:412
void deathpit_checkmonster_think ()
{
	QCPP_ENTERF(8363, 4);
	float depth;
	// depth = deathpit_getDepthFraction(self.owner, self.enemy.origin);
	depth = qc::deathpit_getDepthFraction(QI(QF(E(G->self)->owner)), E(E(G->self)->enemy)->origin);
	// if(depth <= 0.1) {
	if (depth <= 0.100000001f)
	{
		// Killed(self.enemy, self.owner);
		qc::Killed(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->owner)));
		// remove(self.enemy);
		QBUILTIN(qb::remove, QF(E(G->self)->enemy));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 396571, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:428
void deathpit_MissileTouch ()
{
	QCPP_ENTERF(8364, 3);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction(QI(QF(E(G->self)->groundentity)), E(G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// T_MissileTouch();
	qc::T_MissileTouch();
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:442
void deathpit_GrenadeTouch ()
{
	QCPP_ENTERF(8365, 3);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction(QI(QF(E(G->self)->groundentity)), E(G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// GrenadeTouch();
	qc::GrenadeTouch();
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:458
void deathpit_ZombieGrenadeTouch ()
{
	QCPP_ENTERF(8366, 3);
	float depth;
	// depth = deathpit_getDepthFraction(self.groundentity, self.origin);
	depth = qc::deathpit_getDepthFraction(QI(QF(E(G->self)->groundentity)), E(G->self)->origin);
	// if(depth < 0.1){ //Pretty deep, so we won't explode
	if (depth < 0.100000001f)
	{
		// SUB_Remove();
		qc::SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// ZombieGrenadeTouch();
	qc::ZombieGrenadeTouch();
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:474
void deathpit_touch ()
{
	QCPP_ENTERF(8367, 3);
	float depth;
	int t0;
	// if(other.classname == "player"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// if(other.trigger_field) return;
		if (E(G->other)->trigger_field)
		{
			QCPP_LEAVE(); return;
		}
		// tmp = spawn();
		t0 = QBUILTINI(qb::spawn);
		// tmp.enemy = other;
		QSETI(t0, fld::enemy, 396612, G->other);
		// tmp.owner = self;
		QSETI(t0, fld::owner, 396614, G->self);
		// other.trigger_field = tmp;
		QSETI(G->other, fld::trigger_field, 396616, t0);
		// tmp.think = deathpit_checkplayer_think;
		QSETI(t0, fld::think, 396618, G->deathpit_checkplayer_think);
		// tmp.nextthink = time + 0.1;
		QSETF(t0, fld::nextthink, 396621, G->time + 0.100000001f);
		// self = tmp;
		G->self = t0;
		// fog_setOverrideConditional(self.enemy,'0 0 0', 3, 0);
		qc::fog_setOverrideConditional(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), 3.0f, 0.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// }else if(other.classname == "missile"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(55215, "missile")))
	{
		// other.groundentity = self;
		QSETI(G->other, fld::groundentity, 396633, G->self);
		// other.touch = deathpit_MissileTouch;
		QSETI(G->other, fld::touch, 396635, G->deathpit_MissileTouch);
		// }
		QCPP_LEAVE(); return;
	}
	// }else if(other.classname == "grenade"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53559, "grenade")))
	{
		// other.groundentity = self;
		QSETI(G->other, fld::groundentity, 396641, G->self);
		// other.touch = deathpit_GrenadeTouch;
		QSETI(G->other, fld::touch, 396643, G->deathpit_GrenadeTouch);
		// }
		QCPP_LEAVE(); return;
	}
	// }else if(other.classname == "zgrenade"){
	if (QCPP_SEQ(E(G->other)->classname, QSTR(62060, "zgrenade")))
	{
		// other.groundentity = self;
		QSETI(G->other, fld::groundentity, 396649, G->self);
		// other.touch = deathpit_ZombieGrenadeTouch;
		QSETI(G->other, fld::touch, 396651, G->deathpit_ZombieGrenadeTouch);
		// }
		QCPP_LEAVE(); return;
	}
	// }else if(other.flags & FL_MONSTER){
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if(other.trigger_field) return;
		if (E(G->other)->trigger_field)
		{
			QCPP_LEAVE(); return;
		}
		// tmp = spawn();
		t0 = QBUILTINI(qb::spawn);
		// other.trigger_field = tmp;
		QSETI(G->other, fld::trigger_field, 396663, t0);
		// tmp.enemy = other; //monster
		QSETI(t0, fld::enemy, 396665, G->other);
		// tmp.owner = self;  //pit
		QSETI(t0, fld::owner, 396667, G->self);
		// tmp.think = deathpit_checkmonster_think;
		QSETI(t0, fld::think, 396669, G->deathpit_checkmonster_think);
		// tmp.nextthink = time + 0.1;
		QSETF(t0, fld::nextthink, 396672, G->time + 0.100000001f);
		// }
		QCPP_LEAVE(); return;
	}
	// depth = deathpit_getDepthFraction(self, other.origin);
	depth = qc::deathpit_getDepthFraction(G->self, E(G->other)->origin);
	// if(depth < 0.1){
	if (depth < 0.100000001f)
	{
		// self = other;
		G->self = G->other;
		// SUB_DoLater(SUB_Remove, 0.1);
		qc::SUB_DoLater(G->SUB_Remove, 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(8368, 2);
	// precache_sound("ambience/windfly.wav");
	QBUILTIN(qb::precache_sound, QSTR(56865, "ambience/windfly.wav"));
	// InitTrigger ();
	qc::InitTrigger();
	// if(!self.height)
	if (!QI(E(G->self)->height))
	{
		// self.height = self.absmax_z;
		QSETF(G->self, fld::height, 396692, E(G->self)->absmax.z);
	}
	// if(!self.lip)
	if (!QI(E(G->self)->lip))
	{
		// self.lip = self.absmin_z + 160;
		QSETF(G->self, fld::lip, 396698, E(G->self)->absmin.z + 160.0f);
	}
	// self.touch = deathpit_touch;
	QSETI(G->self, fld::touch, 396700, G->deathpit_touch);
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:572
void door_do (int action)
{
	QCPP_ENTERF(8369, 1);
	int starte;
	// starte = self;
	starte = G->self;
	// action ();
s396704:
	QCPP_LOOP(1);
	QCALLD(action);
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// } while ((self != starte) && (self != world));
	if ((G->self != starte) && (G->self != G->world)) goto s396704;
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:589
void door_temp_trigger_check ()
{
	QCPP_ENTERF(8370, 4);
	float player_inside;
	int oself;
	// oself = self;
	oself = G->self;
	// if(self.state == DTT_STATE_CLOSED)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// player_inside = trigger_touching(activator);
	player_inside = qc::trigger_touching(G->activator);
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
			QSETF(G->self, fld::state, 396729, G->VR_ATT_DAGGER_);
			// self = self.owner;
			G->self = E(G->self)->owner;
			// if(self.message != "")
			if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
			{
				// centerprint(activator, self.message);
				qc::centerprint(G->activator, QI(QF(E(G->self)->message)));
				// sound(activator, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
				qc::sound(G->activator, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
			}
			// door_do(door_go_up);
			qc::door_do(G->door_go_up);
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
				QCPP_LEAVE(); return;
			}
			// }else if(self.state == DTT_STATE_CLOSING){
			if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.state = DTT_STATE_OPENING;
				QSETF(G->self, fld::state, 396760, G->VR_ATT_DAGGER_);
				// self = self.owner;
				G->self = E(G->self)->owner;
				// door_do(door_go_up);
				qc::door_do(G->door_go_up);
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
			QSETF(G->self, fld::state, 396769, 0.0f);
			// return; //how did we even get here?
			QCPP_LEAVE(); return;
		}
		// }else if(self.state == DTT_STATE_OPENING){
		if (E(G->self)->state == G->VR_ATT_DAGGER_)
		{
			// self.state = DTT_STATE_CLOSING;
			QSETF(G->self, fld::state, 396775, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// self = self.owner;
			G->self = E(G->self)->owner;
			// door_do(door_go_down);
			qc::door_do(G->door_go_down);
			// }else if(self.state == DTT_STATE_CLOSING){
		}
		else if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(self.owner.state == STATE_BOTTOM){ // Hit the bottom
			if (E(E(G->self)->owner)->state == G->TRUE_)
			{
				// self.state = DTT_STATE_CLOSED;
				QSETF(G->self, fld::state, 396788, 0.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// self = oself;
		}
	}
s396791:
	G->self = oself;
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 396793, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:655
void door_temp_trigger_touch ()
{
	QCPP_ENTERF(8371, 3);
	// if(self.state != DTT_STATE_CLOSED) //Already started opening it
	if (E(G->self)->state != G->cVR_OffHand)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = DTT_STATE_ENTERED;
	QSETF(G->self, fld::state, 396804, G->TRUE_);
	// self.think = door_temp_trigger_check;
	QSETI(G->self, fld::think, 396806, G->door_temp_trigger_check);
	// self.enemy = other; // Activator
	QSETI(G->self, fld::enemy, 396808, G->other);
	// door_temp_trigger_check();
	qc::door_temp_trigger_check();
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(8372, 3);
	glm::vec3 v0, v1;
	// if(self.sounds == 0)
	if (E(G->self)->sounds == 0.0f)
	{
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
		// precache_sound("misc/null.wav");
		QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
		// self.noise1 = "misc/null.wav";
		QSETI(G->self, fld::noise1, 396819, QSTR(54326, "misc/null.wav"));
		// self.noise2 = "misc/null.wav";
		QSETI(G->self, fld::noise2, 396821, QSTR(54326, "misc/null.wav"));
	}
	// if(self.sounds == 1)
	if (E(G->self)->sounds == 1.0f)
	{
		// precache_sound("doors/drclos4.wav");
		QBUILTIN(qb::precache_sound, QSTR(55537, "doors/drclos4.wav"));
		// precache_sound("doors/doormv1.wav");
		QBUILTIN(qb::precache_sound, QSTR(55538, "doors/doormv1.wav"));
		// self.noise1 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise1, 396830, QSTR(55537, "doors/drclos4.wav"));
		// self.noise2 = "doors/doormv1.wav";
		QSETI(G->self, fld::noise2, 396832, QSTR(55538, "doors/doormv1.wav"));
	}
	// if(self.sounds == 2)
	if (E(G->self)->sounds == 2.0f)
	{
		// precache_sound("doors/hydro1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56702, "doors/hydro1.wav"));
		// precache_sound("doors/hydro2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56703, "doors/hydro2.wav"));
		// self.noise2 = "doors/hydro1.wav";
		QSETI(G->self, fld::noise2, 396841, QSTR(56702, "doors/hydro1.wav"));
		// self.noise1 = "doors/hydro2.wav";
		QSETI(G->self, fld::noise1, 396843, QSTR(56703, "doors/hydro2.wav"));
	}
	// if(self.sounds == 3)
	if (E(G->self)->sounds == 3.0f)
	{
		// precache_sound("doors/stndr1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56704, "doors/stndr1.wav"));
		// precache_sound("doors/stndr2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56705, "doors/stndr2.wav"));
		// self.noise2 = "doors/stndr1.wav";
		QSETI(G->self, fld::noise2, 396852, QSTR(56704, "doors/stndr1.wav"));
		// self.noise1 = "doors/stndr2.wav";
		QSETI(G->self, fld::noise1, 396854, QSTR(56705, "doors/stndr2.wav"));
	}
	// if(self.sounds == 4)
	if (E(G->self)->sounds == 4.0f)
	{
		// precache_sound("doors/ddoor1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56706, "doors/ddoor1.wav"));
		// precache_sound("doors/ddoor2.wav");
		QBUILTIN(qb::precache_sound, QSTR(56707, "doors/ddoor2.wav"));
		// self.noise1 = "doors/ddoor2.wav";
		QSETI(G->self, fld::noise1, 396863, QSTR(56707, "doors/ddoor2.wav"));
		// self.noise2 = "doors/ddoor1.wav";
		QSETI(G->self, fld::noise2, 396865, QSTR(56706, "doors/ddoor1.wav"));
	}
	// if(!self.movedir)
	if (qvnot(E(G->self)->movedir))
	{
		// SetMovedir ();
		qc::SetMovedir();
	}
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 396871, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 396873, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.classname = "door_temp";
	QSETI(G->self, fld::classname, 396881, QSTR(62836, "door_temp"));
	// self.spawnflags = self.spawnflags & DOOR_START_OPEN; //Clear all but this one
	QSETF(G->self, fld::spawnflags, 396885, (float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	// self.spawnflags = self.spawnflags | DOOR_TRIGGER_ON_END; //Add this one
	QSETF(G->self, fld::spawnflags, 396889, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// self.blocked = door_blocked;
	QSETI(G->self, fld::blocked, 396891, G->door_blocked);
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 100;
		QSETF(G->self, fld::speed, 396895, 100.0f);
	}
	// self.wait = -1;
	QSETF(G->self, fld::wait, 396897, -1.0f);
	// if(!self.lip)
	if (!QI(E(G->self)->lip))
	{
		// self.lip = 8;
		QSETF(G->self, fld::lip, 396901, 8.0f);
	}
	// if(!self.cnt)
	if (!QI(E(G->self)->cnt))
	{
		// self.cnt = 5; //How many times faster it closes than opens
		QSETF(G->self, fld::cnt, 396905, 5.0f);
	}
	// if(!self.dmg)
	if (!QI(E(G->self)->dmg))
	{
		// self.dmg = 2;
		QSETF(G->self, fld::dmg, 396909, 2.0f);
	}
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 396912, E(G->self)->origin);
	// if(!self.pos2)
	if (qvnot(E(G->self)->pos2))
	{
		// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
		v0 = E(G->self)->pos1;
		v1 = E(G->self)->movedir;
		v0 = v0 + (v1 * (qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size)) - E(G->self)->lip));
		QSETV3(G->self, fld::pos2, 396927, v0);
		// else
		// self.pos2 = self.pos1 + self.pos2;
	}
	else
	{
		QSETV3(G->self, fld::pos2, 396933, E(G->self)->pos1 + E(G->self)->pos2);
		// if(self.spawnflags & DOOR_START_OPEN)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin(self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// self.pos2 = self.pos1;
		QSETV3(G->self, fld::pos2, 396943, E(G->self)->pos1);
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 396946, E(G->self)->origin);
	}
	// self.state = STATE_BOTTOM;
	QSETF(G->self, fld::state, 396948, G->TRUE_);
	// self.think = LinkDoors;
	QSETI(G->self, fld::think, 396950, G->LinkDoors);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 396954, E(G->self)->ltime + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:787
void hublevel_touch ()
{
	QCPP_ENTERF(8373, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float noexit;
	int t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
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
		qc::T_Damage(G->other, G->self, G->self, 50000.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// bprint(other.netname);
		QBUILTIN(qb::bprint, QF(E(G->other)->netname));
		// bprint(" exited the level\n");
		QBUILTIN(qb::bprint, QSTR(56531, " exited the level\n"));
	}
	// serverflags = serverflags | self.spawnflags;
	G->serverflags = (float)((int)G->serverflags | (int)E(G->self)->spawnflags);
	// if((serverflags & (LEVEL_1|LEVEL_2)) == (LEVEL_1|LEVEL_2)){
	if ((float)((int)G->serverflags & (int)6.0f) == 6.0f)
	{
		// nextmap = "h_end";
		G->nextmap = QSTR(54070, "h_end");
		// }else if(serverflags & LEVEL_1){
	}
	else if ((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// nextmap = "h_hub1";
		G->nextmap = QSTR(54068, "h_hub1");
		// }else if(serverflags & LEVEL_2){
	}
	else if ((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// nextmap = "h_hub2";
		G->nextmap = QSTR(54069, "h_hub2");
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
		QCPP_LEAVE(); return;
	}
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 397009, G->SUB_Null);
	// self.think = execute_changelevel;
	QSETI(G->self, fld::think, 397011, G->execute_changelevel);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 397014, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_backtohub (0.5 0.5 0.5) LEVEL_1 LEVEL_2
When the player touches this, he gets sent back to the hub.

*/
// honey_misc2.qc:837
void trigger_backtohub ()
{
	QCPP_ENTERF(8374, 2);
	// precache_sound("misc/null.wav"); //Don't ask
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// precache_sound("misc/runekey.wav"); //Don't ask
	QBUILTIN(qb::precache_sound, QSTR(53968, "misc/runekey.wav"));
	// if(!self.spawnflags)
	if (!QI(E(G->self)->spawnflags))
	{
		// objerror ("backtohub without level flag set");
		QBUILTIN(qb::objerror, QSTR(62837, "backtohub without level flag set"));
	}
	// InitTrigger ();
	qc::InitTrigger();
	// self.touch = hublevel_touch;
	QSETI(G->self, fld::touch, 397026, G->hublevel_touch);
	// };
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:856
float ghost_func (float t, float d)
{
	QCPP_ENTERF(8375, 3);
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
		return QRET(qc::tween_f(min_, max_, at));
	}
	// at = (at - 0.5) * 2;
	at = (at - 0.5f) * 2.0f;
	// return tween_f_sq(max, min, at);
	return QRET(qc::tween_f_sq(max_, min_, at));
}

// honey_misc2.qc:877
void ghost_think ()
{
	QCPP_ENTERF(8376, 2);
	float value, value2;
	int starte, e;
	// starte = e = self.owner;
	e = E(G->self)->owner;
	starte = e;
	// value = sin_interpolate(((time+e.delay)* e.speed) * 10);
s397053:
	QCPP_LOOP(6);
	value = qc::sin_interpolate(((G->time + E(e)->delay) * E(e)->speed) * 10.0f);
	// value2 = sin_interpolate(((time+e.delay)* e.speed * 12));
	value2 = qc::sin_interpolate(((G->time + E(e)->delay) * E(e)->speed) * 12.0f);
	// e.alpha = ((value2 + 1) * 0.2) + 0.2;
	QSETF(e, fld::alpha, 397070, ((value2 + 1.0f) * 0.200000003f) + 0.200000003f);
	// e.velocity_z = (value * 5);
	QSETF(e, fld::velocity_z, 397073, value * 5.0f);
	// e = e.oldenemy;
	e = E(e)->oldenemy;
	// }while(e != world && e != starte);
	if ((e != G->world) && (e != starte)) goto s397053;
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 397081, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:899
void ghost_think_OLD ()
{
	QCPP_ENTERF(8377, 3);
	float value, value2, dist, caunt, t0;
	int starte, e;
	// starte = e = self.owner;
	e = E(G->self)->owner;
	starte = e;
	// float caunt = 0;
	caunt = 0.0f;
	// value = ghost_func(time+e.delay, e.speed);
s397087:
	QCPP_LOOP(5);
	value = qc::ghost_func(G->time + E(e)->delay, E(e)->speed);
	// value2 = ghost_func(time+e.delay, e.speed * 0.5);
	value2 = qc::ghost_func(G->time + E(e)->delay, E(e)->speed * 0.5f);
	// e.alpha = (value2 * 0.5) + 0.3;
	QSETF(e, fld::alpha, 397103, (value2 * 0.5f) + 0.300000012f);
	// dist = e.origin_z - e.oldorigin_z;
	dist = E(e)->origin.z - E(e)->oldorigin.z;
	// if(dist > 15){
	if (dist > 15.0f)
	{
		// e.dmg = -10;
		QSETF(e, fld::dmg, 397110, -10.0f);
		// }else if(dist < -15){
	}
	else if (dist < -15.0f)
	{
		// e.dmg = 10;
		QSETF(e, fld::dmg, 397115, 10.0f);
	}
	// e.velocity_z = ((value - 0.5) * 50) + e.dmg;
	t0 = ((value - 0.5f) * 50.0f) + E(e)->dmg;
	QSETF(e, fld::velocity_z, 397121, t0);
	// caunt = caunt + 1;
	caunt = caunt + 1.0f;
	// e = e.oldenemy;
	e = E(e)->oldenemy;
	// } while(e != world && e != starte);
	if ((e != G->world) && (e != starte)) goto s397087;
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 397130, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:930
void ghost_touch ()
{
	QCPP_ENTERF(8378, 3);
	int oself, t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.attack_finished > time)
	if (E(G->self)->attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.message == "")
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// oself = self;
	oself = G->self;
	// self = other;
	G->self = G->other;
	// if(!infront_v(oself.dest)){
	t0 = QI(qc::infront_v(E(oself)->dest));
	if (!t0)
	{
		// self = oself;
		G->self = oself;
		// return;
		QCPP_LEAVE(); return;
	}
	// self = oself;
	G->self = oself;
	// self.attack_finished = time + 2;
	QSETF(G->self, fld::attack_finished, 397155, G->time + 2.0f);
	// centerprint(other, self.message);
	qc::centerprint(G->other, QI(QF(E(G->self)->message)));
	// sound(other, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:956
void ghost ()
{
	QCPP_ENTERF(8379, 2);
	int t0;
	// if(!ghost_boss.think){
	if (!E(G->ghost_boss)->think)
	{
		// ghost_boss = spawn();
		G->ghost_boss = QBUILTINI(qb::spawn);
		// ghost_boss.classname = "ghost_manager";
		QSETI(G->ghost_boss, fld::classname, 397171, QSTR(62838, "ghost_manager"));
		// ghost_boss.think = ghost_think;
		QSETI(G->ghost_boss, fld::think, 397173, G->ghost_think);
		// ghost_boss.nextthink = time + 1;
		QSETF(G->ghost_boss, fld::nextthink, 397176, G->time + 1.0f);
		// ghost_boss.owner = self;
		QSETI(G->ghost_boss, fld::owner, 397178, G->self);
		// ghost_boss.enemy = self;
		QSETI(G->ghost_boss, fld::enemy, 397180, G->self);
		// self.oldenemy = ghost_boss;
		QSETI(G->self, fld::oldenemy, 397182, G->ghost_boss);
		// }else{
		// self.oldenemy = ghost_boss.owner;
	}
	else
	{
		QSETI(G->self, fld::oldenemy, 397186, E(G->ghost_boss)->owner);
		// ghost_boss.enemy.oldenemy = self;
		QSETI(E(G->ghost_boss)->enemy, fld::oldenemy, 397189, G->self);
		// ghost_boss.enemy = self;
		QSETI(G->ghost_boss, fld::enemy, 397191, G->self);
		// if(!self.speed) self.speed = 1 + random() * 3;
	}
	if (!QI(E(G->self)->speed))
	{
		t0 = QI(qbi::random() * 3.0f);
		QSETF(G->self, fld::speed, 397198, 1.0f + QF(t0));
	}
	// if(!self.delay) self.delay = 1 + random() * self.speed;
	if (!QI(E(G->self)->delay))
	{
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::delay, 397206, 1.0f + (F(OFS_RETURN) * E(G->self)->speed));
	}
	// self.dmg = 8;
	QSETF(G->self, fld::dmg, 397208, 8.0f);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles_x, 397210, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_NOCLIP;
	QSETF(G->self, fld::movetype, 397212, G->FL_CLIENT_);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 397214, G->TRUE_);
	// self.touch = ghost_touch;
	QSETI(G->self, fld::touch, 397216, G->ghost_touch);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 397218, 0.0f);
	// self.th_die = SUB_Null;
	QSETI(G->self, fld::th_die, 397220, G->SUB_Null);
	// self.th_pain = SUB_NullPain;
	QSETI(G->self, fld::th_pain, 397222, G->SUB_NullPain);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 397228, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.dest = (self.mins + self.maxs) * 0.5;
	QSETV3(G->self, fld::dest, 397237, (E(G->self)->mins + E(G->self)->maxs) * 0.5f);
	// self.dest_z = self.dest_z - 15;
	QSETF(G->self, fld::dest_z, 397241, E(G->self)->dest.z - 15.0f);
	// setsize(self, self.mins - '60 60 30', self.maxs + '60 60 30');
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins - glm::vec3(60.0f, 60.0f, 30.0f), E(G->self)->maxs + glm::vec3(60.0f, 60.0f, 30.0f));
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:1006
void func_pump_use ()
{
	QCPP_ENTERF(8380, 12);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 397252, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 397254, G->SUB_Null);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 397256, -1.0f);
	// sound(self, CHAN_VOICE, self.noise3, 0.8, 1.8);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), 0.800000012f, 1.79999995f);
	// sound(self, CHAN_WEAPON, "misc/null.wav", 0.8, 1.8);
	qc::sound(G->self, G->TRUE_, QSTR(54326, "misc/null.wav"), 0.800000012f, 1.79999995f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:1015
void func_pump_blocked ()
{
	QCPP_ENTERF(8381, 3);
	// if(time < self.attack_finished) return;
	if (G->time < E(G->self)->attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// T_Damage(other, self, self, self.dmg);
	qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
	// self.attack_finished = time + 0.5;
	QSETF(G->self, fld::attack_finished, 397281, G->time + 0.5f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:1023
void func_pump_think ()
{
	QCPP_ENTERF(8382, 2);
	float sin, dir, t, t0;
	// if(!self.search_time){
	if (!QI(E(G->self)->search_time))
	{
		// self.search_time = self.ltime;
		QSETF(G->self, fld::search_time, 397287, E(G->self)->ltime);
	}
	// t = ((self.ltime - self.search_time + self.delay) * self.speed) + 5.6; //Magyck numbre!!
	t0 = E(G->self)->ltime - E(G->self)->search_time;
	t0 = t0 + E(G->self)->delay;
	t = (t0 * E(G->self)->speed) + 5.5999999f;
	// sin = sin_interpolate(t);
	sin = qc::sin_interpolate(t);
	// self.velocity = self.pos2 * sin;
	QSETV3(G->self, fld::velocity, 397302, E(G->self)->pos2 * sin);
	// dir = ceil(sin);
	dir = qbi::ceil(sin);
	// if(dir != self.state){
	if (dir != E(G->self)->state)
	{
		// self.state = 1 - self.state;
		QSETF(G->self, fld::state, 397312, 1.0f - E(G->self)->state);
		// if(self.state){
		if (E(G->self)->state != 0.0f)
		{
			// sound(self, CHAN_VOICE, self.noise1, 0.6, 1.8);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 0.600000024f, 1.79999995f);
			// }else{
			// sound(self, CHAN_WEAPON, self.noise2, 0.6 , 1.8);
		}
		else
		{
			qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise2)), 0.600000024f, 1.79999995f);
			// self.nextthink = self.ltime + 0.05;
		}
	}
	QSETF(G->self, fld::nextthink, 397332, E(G->self)->ltime + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// honey_misc2.qc:1053
void func_pump ()
{
	QCPP_ENTERF(8383, 15);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles_x, 397335, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
	QSETF(G->self, fld::movetype, 397337, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 397339, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.think = func_pump_think;
	QSETI(G->self, fld::think, 397341, G->func_pump_think);
	// self.blocked = func_pump_blocked;
	QSETI(G->self, fld::blocked, 397343, G->func_pump_blocked);
	// self.use = func_pump_use;
	QSETI(G->self, fld::use, 397345, G->func_pump_use);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if(!self.pos2) self.pos2 = '0 0 20';
	if (qvnot(E(G->self)->pos2))
	{
		QSETV3(G->self, fld::pos2, 397353, glm::vec3(0.0f, 0.0f, 20.0f));
	}
	// if(!self.speed) self.speed = 12.75;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 397357, 12.75f);
	}
	// if(!self.dmg) self.dmg = 5;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 397361, 5.0f);
	}
	// self.pos2 = self.pos2 * 1.2;
	QSETV3(G->self, fld::pos2, 397365, E(G->self)->pos2 * 1.20000005f);
	// if(!self.noise1) self.noise1 = "honey/ting1.wav";
	if (QCPP_SNOT(E(G->self)->noise1))
	{
		QSETI(G->self, fld::noise1, 397370, QSTR(61169, "honey/ting1.wav"));
	}
	// if(!self.noise2) self.noise2 = "honey/ting4.wav";
	if (QCPP_SNOT(E(G->self)->noise2))
	{
		QSETI(G->self, fld::noise2, 397375, QSTR(61172, "honey/ting4.wav"));
	}
	// if(!self.noise3) self.noise3 = "misc/null.wav";
	if (QCPP_SNOT(E(G->self)->noise3))
	{
		QSETI(G->self, fld::noise3, 397380, QSTR(54326, "misc/null.wav"));
	}
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound(self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound(self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 397389, G->time + 0.200000003f);
	// }
	QCPP_LEAVE(); return;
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
