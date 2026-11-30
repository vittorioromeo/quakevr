// cu_t_tele.cpp -- the game code of QuakeC's copper/cu_t_tele.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int cu_customflags = 4335;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int goalentity = 88;
constexpr int dest = 502;
constexpr int velocity = 16;
constexpr int model = 29;
constexpr int cu_attack_finished = 4290;
constexpr int cu_search_time = 4292;
constexpr int modelindex = 0;
constexpr int dest_z = 504;
constexpr int classname = 28;
constexpr int angles = 19;
constexpr int ideal_yaw = 85;
constexpr int fixangle = 69;
constexpr int teleport_time = 80;
constexpr int cu_dmgtime = 4336;
constexpr int mangle = 497;
constexpr int touch = 42;
constexpr int owner = 95;
constexpr int count = 527;
constexpr int origin = 10;
constexpr int targetname = 91;
constexpr int cu_jump_flag = 4308;
constexpr int spawnflags = 89;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int objerror = 10;
constexpr int dprint = 22;
constexpr int ambientsound = 50;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_t_tele.qc:28
void cu_teleport_flash ()
{
	QCPP_ENTERF(22450, 1);
	float cu_v;
	int cu_snd;
	// cu_v = random() * 5;
	cu_v = qbi::random() * 5.0f;
	// if (cu_v < 1)
	if (cu_v < 1.0f)
	{
		// cu_snd = "misc/r_tele1.wav";
		cu_snd = QSTR(56854, "misc/r_tele1.wav");
		// else if (cu_v < 2)
	}
	else if (cu_v < 2.0f)
	{
		// cu_snd = "misc/r_tele2.wav";
		cu_snd = QSTR(56855, "misc/r_tele2.wav");
		// else if (cu_v < 3)
	}
	else if (cu_v < 3.0f)
	{
		// cu_snd = "misc/r_tele3.wav";
		cu_snd = QSTR(56856, "misc/r_tele3.wav");
		// else if (cu_v < 4)
	}
	else if (cu_v < 4.0f)
	{
		// cu_snd = "misc/r_tele4.wav";
		cu_snd = QSTR(53948, "misc/r_tele4.wav");
		// else
		// cu_snd = "misc/r_tele5.wav";
	}
	else
	{
		cu_snd = QSTR(56857, "misc/r_tele5.wav");
		// sound (self, cu_CHAN_VOICE, cu_snd, 1, cu_ATTN_NORM);
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, cu_snd, 1.0f, G->TRUE_);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:58
void cu_teleport_flasher ()
{
	QCPP_ENTERF(22451, 1);
	// cu_teleport_flash();
	QCPP_CALL(803440, 0, qct::cu_teleport_flash);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(803442, 1, 14); // remove
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:64
void cu_teleport_flash_delay (float cu_d)
{
	QCPP_ENTERF(22452, 2);
	int cu_flash;
	// if (cu_d)
	if (cu_d != 0.0f)
	{
		// cu_flash = spawn();
		cu_flash = QBUILTINI(qb::spawn);
		// setorigin(cu_flash, self.origin);
		QBUILTIN(qb::setorigin, cu_flash, E(G->self)->origin);
		// cu_flash.think = cu_teleport_flasher;
		QSETI(cu_flash, fld::think, 803451, G->cu_teleport_flasher);
		// cu_flash.nextthink = time + cu_d;
		QSETF(cu_flash, fld::nextthink, 803454, G->time + cu_d);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_teleport_flash();
	qc::cu_teleport_flash();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:95
void cu_teleport_enter_limbo (int cu_client, int cu_dst, float cu_tfog, float cu_nofwd)
{
	QCPP_ENTERF(22453, 2);
	// cu_ClearItemEffects(cu_client); // remove powerups to clear glows/tints
	qc::cu_ClearItemEffects(cu_client);
	// cu_TintScreen(cu_client, 255);
	qc::cu_TintScreen(cu_client, 255.0f);
	// cu_client.flags |= cu_FL_NOTARGET;
	QSETF(cu_client, fld::flags, 803466, (float)((int)E(cu_client)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// cu_client.cu_customflags |= cu_CFL_LIMBO;
	QSETF(cu_client, fld::cu_customflags, 803470, (float)((int)E(cu_client)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
	// cu_client.takedamage = cu_DAMAGE_NO;
	QSETF(cu_client, fld::takedamage, 803472, 0.0f);
	// cu_client.solid = cu_SOLID_NOT;
	QSETF(cu_client, fld::solid, 803474, 0.0f);
	// cu_client.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_client, fld::movetype, 803476, 0.0f);
	// cu_client.goalentity = cu_dst;
	QSETI(cu_client, fld::goalentity, 803478, cu_dst);
	// cu_client.dest = cu_Vector(cu_tfog, cu_nofwd, 0); // z is for the 'force' flag
	QSETV(OFS_RETURN, qc::cu_Vector(cu_tfog, cu_nofwd, 0.0f));
	QSETV3(cu_client, fld::dest, 803484, QV(OFS_RETURN));
	// cu_client.velocity = cu_VEC_ORIGIN;
	QSETV3(cu_client, fld::velocity, 803486, G->VEC_ORIGIN_);
	// cu_client.model = cu_string_null;
	QSETI(cu_client, fld::model, 803488, G->cu_string_null);
	// cu_client.cu_attack_finished = time + 1; // allow forcing a telefrag after 1000ms
	QSETF(cu_client, fld::cu_attack_finished, 803491, G->time + 1.0f);
	// cu_client.cu_search_time = time + 0.1;
	QSETF(cu_client, fld::cu_search_time, 803494, G->time + 0.100000001f);
	// cu_spawn_tpush(cu_dst, cu_client); // gust of wind at the spot to hasten the process
	qc::cu_spawn_tpush(cu_dst, cu_client);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:117
void cu_teleport_exit_limbo (int cu_client)
{
	QCPP_ENTERF(22454, 3);
	int t0;
	// cu_TintScreen(cu_client, 0);
	qc::cu_TintScreen(cu_client, 0.0f);
	// cu_RestoreItemEffects(cu_client);
	qc::cu_RestoreItemEffects(cu_client);
	// cu_client.flags = cu_not(cu_client.flags, cu_FL_NOTARGET);
	F(OFS_RETURN) = qc::cu_not(E(cu_client)->flags, G->VR_HANDGUARD_MAIN_);
	QSETF(cu_client, fld::flags, 803508, F(OFS_RETURN));
	// cu_client.cu_customflags = cu_not(cu_client.cu_customflags, cu_CFL_LIMBO);
	F(OFS_RETURN) = qc::cu_not(E(cu_client)->cu_customflags, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
	QSETF(cu_client, fld::cu_customflags, 803513, F(OFS_RETURN));
	// cu_client.takedamage = cu_DAMAGE_AIM;
	QSETF(cu_client, fld::takedamage, 803515, G->VR_ATT_DAGGER_);
	// cu_client.solid = cu_SOLID_SLIDEBOX;
	QSETF(cu_client, fld::solid, 803517, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_client.movetype = cu_MOVETYPE_WALK;
	QSETF(cu_client, fld::movetype, 803519, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.cu_attack_finished = time + 0.1; // don't shoot on the first frame
	QSETF(G->self, fld::cu_attack_finished, 803522, G->time + 0.100000001f);
	// cu_client.dest = cu_VEC_ORIGIN;
	QSETV3(cu_client, fld::dest, 803524, G->VEC_ORIGIN_);
	// if (cu_has_invis(cu_client))
	t0 = QI(qc::cu_has_invis(cu_client) != 0.0f);
	if (t0)
	{
		// cu_client.modelindex = cu_modelindex_eyes;
		QSETF(cu_client, fld::modelindex, 803530, G->cu_modelindex_eyes);
		// cu_client.model = "progs/eyes.mdl";
		QSETI(cu_client, fld::model, 803532, QSTR(56552, "progs/eyes.mdl"));
		// }
		QCPP_LEAVE(); return;
	}
	// cu_client.modelindex = cu_modelindex_player;
	QSETF(cu_client, fld::modelindex, 803535, G->cu_modelindex_player);
	// cu_client.model = "progs/player.mdl";
	QSETI(cu_client, fld::model, 803537, QSTR(55482, "progs/player.mdl"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:143
void cu_teleport_limbo_think ()
{
	QCPP_ENTERF(22455, 3);
	float t0, t1;
	// if (time >= self.cu_attack_finished)
	if (G->time >= E(G->self)->cu_attack_finished)
	{
		// if (self.button1 || self.button2 || self.button0 ||
		t0 = E(G->self)->button1;
		t0 = t0 || E(G->self)->button2;
		t1 = E(G->self)->button0;
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// time >= self.cu_attack_finished + 4) // autoforce after 5 seconds
			t1 = G->time >= (E(G->self)->cu_attack_finished + 4.0f);
		}
		if (t0 || t1)
		{
			// self.dest_z = cu_TRUE;
			QSETF(G->self, fld::dest_z, 803555, G->TRUE_);
		}
		// if (time >= self.cu_search_time)
	}
	if (G->time >= E(G->self)->cu_search_time)
	{
		// self.cu_search_time = time + 0.1;
		QSETF(G->self, fld::cu_search_time, 803561, G->time + 0.100000001f);
		// cu_teleport(self, self.goalentity, self.dest_x, self.dest_y);
		qc::cu_teleport(G->self, QI(QF(E(G->self)->goalentity)), E(G->self)->dest.x, E(G->self)->dest.y);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:165
float cu_teleport_check_for_client (int cu_spot)
{
	QCPP_ENTERF(22456, 2);
	float cu_cl, t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_pl;
	// float cu_cl = 0;
	cu_cl = 0.0f;
	// entity cu_pl = world;
	cu_pl = G->world;
	// while (cu_cl < cu_clients)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_cl < G->cu_clients)) break;
		// cu_pl = find(cu_pl, classname, "player");
		cu_pl = QBUILTINI(qb::find, cu_pl, fld::classname, QSTR(53483, "player"));
		// if (!cu_pl) break;
		if (!cu_pl)
		{
			break;
		}
		// if (cu_pl.health <= 0 || cu_pl.cu_type == "head") continue;
		t0 = E(cu_pl)->health <= 0.0f;
		if (!QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(cu_pl)->cu_type, QSTR(57789, "head")));
		}
		if (t0 || QF(t1))
		{
			continue;
		}
		// if (cu_pl != self) // players can't block themselves
		if (cu_pl != G->self)
		{
			// if (cu_BoundsTouching(cu_spot.absmin, cu_spot.absmax, cu_pl.absmin, cu_pl.absmax, 2))
			t0 = qc::cu_BoundsTouching(E(cu_spot)->absmin, E(cu_spot)->absmax, E(cu_pl)->absmin, E(cu_pl)->absmax, 2.0f) != 0.0f;
			if (QI(t0))
			{
				// return cu_TRUE;
				return QRET(G->TRUE_);
			}
			// cu_cl++;
		}
		cu_cl = cu_cl + 1.0f;
	}
	// }
	// cu_pl = world;
	cu_pl = G->world;
	// cu_pl = find(cu_pl, classname, "teledeath");
s803602:
	QCPP_LOOP(4);
	cu_pl = QBUILTINI(qb::find, cu_pl, fld::classname, QSTR(56628, "teledeath"));
	// if (cu_pl)
	if (cu_pl)
	{
		// if (cu_pl.owner.classname == "player")
		if (QCPP_SEQ(E(E(cu_pl)->owner)->classname, QSTR(53483, "player")))
		{
			// if (cu_BoundsTouching(cu_spot.absmin, cu_spot.absmax, cu_pl.absmin, cu_pl.absmax, 2))
			t0 = qc::cu_BoundsTouching(E(cu_spot)->absmin, E(cu_spot)->absmax, E(cu_pl)->absmin, E(cu_pl)->absmax, 2.0f) != 0.0f;
			if (QI(t0))
			{
				// return cu_TRUE;
				return QRET(G->TRUE_);
			}
			// } while (cu_pl);
		}
	}
	if (cu_pl) goto s803602;
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_t_tele.qc:204
void cu_teleport (int cu_traveler, int cu_dst, float cu_tfog, float cu_nofwd)
{
	QCPP_ENTERF(22457, 3);
	float t2 = F(87872); // (read before written on a path: the VM's slot)
	float cu_flash, t1;
	int cu_t;
	glm::vec3 cu_vdir;
	// float cu_flash = 3; // 1 = @org, 2 = @dest, 3 = both
	cu_flash = 3.0f;
	// if (coop && cu_traveler.classname == "player")
	t1 = G->coop != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(cu_traveler)->classname, QSTR(53483, "player"));
	}
	if (G->coop && t1)
	{
		// if (cu_teleport_check_for_client(cu_dst))
		t1 = qc::cu_teleport_check_for_client(cu_dst) != 0.0f;
		if (QI(t1))
		{
			// if (!(cu_traveler.cu_customflags & cu_CFL_LIMBO))
			if (!QI((float)((int)E(cu_traveler)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_)))
			{
				// cu_teleport_enter_limbo(cu_traveler, cu_dst, cu_tfog, cu_nofwd);
				qc::cu_teleport_enter_limbo(cu_traveler, cu_dst, cu_tfog, cu_nofwd);
				// cu_flash = 1;
				cu_flash = 1.0f;
				// else if (cu_traveler.dest_z != 0)
				goto s803660;
			}
			if (E(cu_traveler)->dest.z != 0.0f)
			{
				// cu_teleport_exit_limbo(cu_traveler);
				qc::cu_teleport_exit_limbo(cu_traveler);
				// cu_flash = 2;
				cu_flash = 2.0f;
				// else return; // stay in limbo
				goto s803660;
			}
			QCPP_LEAVE(); return;
		}
		// else if (cu_traveler.cu_customflags & cu_CFL_LIMBO)
		if ((float)((int)E(cu_traveler)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// cu_teleport_exit_limbo(cu_traveler);
			qc::cu_teleport_exit_limbo(cu_traveler);
			// cu_flash = 2;
			cu_flash = 2.0f;
		}
		// if (cu_dst.classname == "misc_teleporttrain")
	}
s803660:
	if (QCPP_SEQ(E(cu_dst)->classname, QSTR(62003, "misc_teleporttrain")))
	{
		// if ((cu_traveler.flags & cu_FL_MONSTER) && cu_traveler.enemy)
		t1 = (float)((int)E(cu_traveler)->flags & (int)G->FL_MONSTER_);
		t2 = QF(E(cu_traveler)->enemy);
		if (t1 && t2)
		{
			// cu_vdir = vectoangles(cu_traveler.enemy.origin - cu_dst.origin);
			cu_vdir = QBUILTINV(qb::vectoangles, E(E(cu_traveler)->enemy)->origin - E(cu_dst)->origin);
			// else if (cu_dst.cu_buddy && cu_dst.cu_buddy.velocity == cu_VEC_ORIGIN)
		}
		else
		{
			t1 = QF(E(cu_dst)->cu_buddy);
			if (QI(t1))
			{
				t2 = qveq(E(E(cu_dst)->cu_buddy)->velocity, G->VEC_ORIGIN_);
			}
			if (t1 && t2)
			{
				// cu_vdir = vectoangles(cu_dst.origin - cu_traveler.origin);
				cu_vdir = QBUILTINV(qb::vectoangles, E(cu_dst)->origin - E(cu_traveler)->origin);
				// cu_nofwd = cu_TRUE;
				cu_nofwd = G->TRUE_;
				// else
				// cu_vdir = vectoangles(cu_dst.velocity);
			}
			else
			{
				cu_vdir = QBUILTINV(qb::vectoangles, E(cu_dst)->velocity);
				// cu_vdir_x = 0; // null pitch
			}
		}
		cu_vdir.x = 0.0f;
		// else
		// cu_vdir = cu_dst.mangle;
	}
	else
	{
		cu_vdir = E(cu_dst)->mangle;
		// if (cu_tfog)
	}
	if (cu_tfog != 0.0f)
	{
		// if (cu_flash & 1)
		if ((float)((int)cu_flash & (int)1.0f) != 0.0f)
		{
			// cu_SUB_CallAsSelf(cu_teleport_flash, cu_traveler); // flash at departure point
			qc::cu_SUB_CallAsSelf(G->cu_teleport_flash, cu_traveler);
		}
		// if (cu_flash & 2)
		if ((float)((int)cu_flash & (int)2.0f) != 0.0f)
		{
			// cu_t = spawn();
			cu_t = QBUILTINI(qb::spawn);
			// if (cu_traveler.classname == "player")
			if (QCPP_SEQ(E(cu_traveler)->classname, QSTR(53483, "player")))
			{
				// makevectors (cu_vdir);
				QBUILTIN(qb::makevectors, cu_vdir);
				// setorigin(cu_t, cu_dst.origin + v_forward * 16);
				QBUILTIN(qb::setorigin, cu_t, E(cu_dst)->origin + (G->v_forward * 16.0f));
				// else
				// setorigin(cu_t, cu_dst.origin);
			}
			else
			{
				QBUILTIN(qb::setorigin, cu_t, E(cu_dst)->origin);
				// cu_t.think = cu_teleport_flasher;
			}
			QSETI(cu_t, fld::think, 803724, G->cu_teleport_flasher);
			// cu_t.nextthink = time + 0.05;
			t2 = QF(QCPP_ADDRESS(cu_t, fld::nextthink, 803727));
			QCPP_STOREP(QI(t2), QI(G->time + 0.0500000007f));
		}
		// if (cu_traveler.cu_customflags & cu_CFL_LIMBO)
	}
	if ((float)((int)E(cu_traveler)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_spawn_tdeath(cu_dst.origin, cu_traveler);
	qc::cu_spawn_tdeath(E(cu_dst)->origin, cu_traveler);
	// setorigin(cu_traveler, cu_dst.origin);
	QBUILTIN(qb::setorigin, cu_traveler, E(cu_dst)->origin);
	// cu_traveler.angles = cu_vdir;
	QSETV3(cu_traveler, fld::angles, 803740, cu_vdir);
	// if (cu_traveler.flags & cu_FL_MONSTER)
	if ((float)((int)E(cu_traveler)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// cu_traveler.ideal_yaw = cu_traveler.angles_y;
		t2 = QF(QCPP_ADDRESS(cu_traveler, fld::ideal_yaw, 803747));
		QCPP_STOREP(QI(t2), QI(E(cu_traveler)->angles.y));
	}
	// if (cu_traveler.classname == "player")
	if (QCPP_SEQ(E(cu_traveler)->classname, QSTR(53483, "player")))
	{
		// cu_fog_setFromEnt(cu_traveler, cu_dst);
		qc::cu_fog_setFromEnt(cu_traveler, cu_dst);
		// cu_traveler.fixangle = 1;  // turn this way immediately
		QSETF(cu_traveler, fld::fixangle, 803755, 1.0f);
		// makevectors (cu_vdir);
		QBUILTIN(qb::makevectors, cu_vdir);
		// if (cu_dst.classname == "info_teleport_destination" ||
		t1 = QCPP_SEQ(E(cu_dst)->classname, QSTR(59625, "info_teleport_destination"));
		if (!QI(t1))
		{
			// cu_dst.classname == "info_teleport_target" ||
			t2 = QCPP_SEQ(E(cu_dst)->classname, QSTR(75946, "info_teleport_target"));
		}
		t1 = t1 || t2;
		if (!QI(t1))
		{
			// cu_dst.classname == "misc_teleporttrain" ||
			t2 = QCPP_SEQ(E(cu_dst)->classname, QSTR(62003, "misc_teleporttrain"));
		}
		t1 = t1 || t2;
		if (!QI(t1))
		{
			// cu_dst.classname == "info_notnull")
			t2 = QCPP_SEQ(E(cu_dst)->classname, QSTR(75682, "info_notnull"));
		}
		if (t1 || t2)
		{
			// cu_t = self;
			cu_t = G->self;
			// self = cu_dst;
			G->self = cu_dst;
			// cu_activator = cu_traveler;
			G->cu_activator = cu_traveler;
			// cu_SUB_UseTargets();
			qc::cu_SUB_UseTargets();
			// self = cu_t;
			G->self = cu_t;
		}
		// if (cu_nofwd)
		if (cu_nofwd != 0.0f)
		{
			// cu_traveler.velocity = cu_VEC_ORIGIN;
			QSETV3(cu_traveler, fld::velocity, 803781, G->VEC_ORIGIN_);
			// else
			// cu_traveler.teleport_time = time + 0.7;
		}
		else
		{
			QSETF(cu_traveler, fld::teleport_time, 803785, G->time + 0.699999988f);
			// cu_traveler.velocity = v_forward * 300;
			QSETV3(cu_traveler, fld::velocity, 803788, G->v_forward * 300.0f);
			// else
			// cu_traveler.velocity = cu_VEC_ORIGIN;
		}
	}
	else
	{
		QSETV3(cu_traveler, fld::velocity, 803791, G->VEC_ORIGIN_);
		// cu_traveler.flags = cu_not(cu_traveler.flags, cu_FL_ONGROUND);
	}
	F(OFS_RETURN) = qc::cu_not(E(cu_traveler)->flags, G->FL_ONGROUND_);
	QSETF(cu_traveler, fld::flags, 803796, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:333
void cu_tpush_touch ()
{
	QCPP_ENTERF(22458, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return; // don't telepush monsters
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time != self.cu_dmgtime)
	if (G->time != E(G->self)->cu_dmgtime)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < E(G->self)->cu_attack_finished)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// other.velocity = self.mangle;
	}
	QSETV3(G->other, fld::velocity, 803816, E(G->self)->mangle);
	// self.cu_dmgtime = time;
	QSETF(G->self, fld::cu_dmgtime, 803818, G->time);
	// self.cu_attack_finished = time + 0.1;
	QSETF(G->self, fld::cu_attack_finished, 803821, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:355
void cu_spawn_tpush (int cu_spot, int cu_pusher)
{
	QCPP_ENTERF(22459, 1);
	int cu_p;
	glm::vec3 cu_dir;
	// cu_p = spawn();
	cu_p = QBUILTINI(qb::spawn);
	// cu_p.classname = "telepush";
	QSETI(cu_p, fld::classname, 803826, QSTR(75947, "telepush"));
	// cu_p.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_p, fld::movetype, 803828, 0.0f);
	// cu_p.solid = cu_SOLID_TRIGGER;
	QSETF(cu_p, fld::solid, 803830, G->TRUE_);
	// setsize (cu_p, cu_pusher.mins - '1 1 1', cu_pusher.maxs + '1 1 1');
	QBUILTIN(qb::setsize, cu_p, E(cu_pusher)->mins - glm::vec3(1.0f, 1.0f, 1.0f), E(cu_pusher)->maxs + glm::vec3(1.0f, 1.0f, 1.0f));
	// setorigin (cu_p, cu_spot.origin);
	QBUILTIN(qb::setorigin, cu_p, E(cu_spot)->origin);
	// if (cu_spot.mangle != cu_VEC_ORIGIN)
	if (qvne(E(cu_spot)->mangle, G->VEC_ORIGIN_))
	{
		// cu_dir = cu_spot.mangle;
		cu_dir = E(cu_spot)->mangle;
		// else
		// cu_dir = cu_spot.angles;
	}
	else
	{
		cu_dir = E(cu_spot)->angles;
		// makevectors(cu_dir);
	}
	QBUILTIN(qb::makevectors, cu_dir);
	// cu_p.mangle = v_forward * 300 + '0 0 50';
	QSETV3(cu_p, fld::mangle, 803853, (G->v_forward * 300.0f) + glm::vec3(0.0f, 0.0f, 50.0f));
	// cu_p.touch = cu_tpush_touch;
	QSETI(cu_p, fld::touch, 803855, G->cu_tpush_touch);
	// cu_p.nextthink = time + 1;
	QSETF(cu_p, fld::nextthink, 803858, G->time + 1.0f);
	// cu_p.think = cu_SUB_Remove;
	QSETI(cu_p, fld::think, 803860, G->cu_SUB_Remove);
	// cu_p.owner = cu_pusher;
	QSETI(cu_p, fld::owner, 803862, cu_pusher);
	// force_retouch = 2;  // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:383
void cu_tdeath_touch ()
{
	QCPP_ENTERF(22460, 3);
	int t0;
	// if (other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_BoundsTouching(self.absmin, self.absmax, self.owner.absmin, self.owner.absmax, 2))
	t0 = QI(qc::cu_BoundsTouching(E(G->self)->absmin, E(G->self)->absmax, E(E(G->self)->owner)->absmin, E(E(G->self)->owner)->absmax, 2.0f));
	if (!t0)
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// if (cu_has_invuln(other))
		t0 = QI(qc::cu_has_invuln(G->other) != 0.0f);
		if (t0)
		{
			// self.classname = "teledeath2";
			QSETI(G->self, fld::classname, 803889, QSTR(56630, "teledeath2"));
		}
		// if (self.owner.classname != "player")
		if (QI(QCPP_SNE(E(E(G->self)->owner)->classname, QSTR(53483, "player"))))
		{
			// cu_T_Damage (self.owner, self, self, 50000, cu_DMGTYPE_TELEFRAG);
			qc::cu_T_Damage(QI(QF(E(G->self)->owner)), G->self, G->self, 50000.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// remove(self); // our purpose is served
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (other.health)
	}
	if (E(G->other)->health != 0.0f)
	{
		// cu_T_Damage (other, self, self, 50000, cu_DMGTYPE_TELEFRAG);
		qc::cu_T_Damage(G->other, G->self, G->self, 50000.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:413
int cu_spawn_tdeath (glm::vec3 cu_org, int cu_death_owner)
{
	QCPP_ENTERF(22461, 1);
	int cu_death;
	// cu_death = spawn();
	cu_death = QBUILTINI(qb::spawn);
	// cu_death.classname = "teledeath";
	QSETI(cu_death, fld::classname, 803916, QSTR(56628, "teledeath"));
	// cu_death.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_death, fld::movetype, 803918, 0.0f);
	// cu_death.solid = cu_SOLID_TRIGGER;
	QSETF(cu_death, fld::solid, 803920, G->TRUE_);
	// setsize (cu_death, cu_death_owner.mins - '0.1 0.1 0.1', cu_death_owner.maxs + '0.1 0.1 0.1');
	QBUILTIN(qb::setsize, cu_death, E(cu_death_owner)->mins - glm::vec3(0.100000001f, 0.100000001f, 0.100000001f), E(cu_death_owner)->maxs + glm::vec3(0.100000001f, 0.100000001f, 0.100000001f));
	// setorigin (cu_death, cu_org);
	QBUILTIN(qb::setorigin, cu_death, cu_org);
	// cu_death.angles = '0 0 0';
	QSETV3(cu_death, fld::angles, 803933, glm::vec3(0.0f, 0.0f, 0.0f));
	// cu_death.touch = cu_tdeath_touch;
	QSETI(cu_death, fld::touch, 803935, G->cu_tdeath_touch);
	// cu_death.nextthink = time + 0.2;
	QSETF(cu_death, fld::nextthink, 803938, G->time + 0.200000003f);
	// cu_death.think = cu_SUB_Remove;
	QSETI(cu_death, fld::think, 803940, G->cu_SUB_Remove);
	// cu_death.owner = cu_death_owner;
	QSETI(cu_death, fld::owner, 803942, cu_death_owner);
	// force_retouch = 2;  // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// return cu_death;
	return QRET(cu_death);
}

// copper/cu_t_tele.qc:436
void cu_teleport_touch ()
{
	QCPP_ENTERF(22462, 4);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	int cu_t;
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health <= 0 || other.solid != cu_SOLID_SLIDEBOX) return; // only teleport living creatures
	if (E(G->other)->health <= 0.0f || E(G->other)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.movetype == cu_MOVETYPE_NOCLIP) return;
	if (E(G->other)->movetype == G->FL_CLIENT_)
	{
		QCPP_LEAVE(); return;
	}
	// if ((self.spawnflags & cu_TELEPORT_PLAYER_ONLY) && (other.classname != "player")) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"));
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if ((self.spawnflags & cu_TELEPORT_MONSTER_ONLY) && !(other.flags & cu_FL_MONSTER)) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if ((self.spawnflags & cu_TELEPORT_NOTRIGGER) == 0)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) == 0.0f)
	{
		// if (self.targetname != cu_string_null)
		if (QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null)))
		{
			// if ((self.spawnflags & cu_TELEPORT_TRIGGER_FIRST) == 0) // not trigger first
			if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) == 0.0f)
			{
				// if (self.nextthink < time)
				if (E(G->self)->nextthink < G->time)
				{
					// return;
					QCPP_LEAVE(); return;
				}
				// cu_t = cu_findunlockedtarget(self, world);//find (world, targetname, self.target);
			}
		}
	}
	cu_t = qc::cu_findunlockedtarget(G->self, G->world);
	// if (!cu_t)
	if (!cu_t)
	{
		// objerror ("teleporter couldn't find target");
		QBUILTIN(qb::objerror, QSTR(75948, "teleporter couldn't find target"));
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (!self.count)
	if (!QI(E(G->self)->count))
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (self.count > 0)
	if (E(G->self)->count > 0.0f)
	{
		// self.count -= 1;
		QSETF(G->self, fld::count, 804016, E(G->self)->count - 1.0f);
	}
	// cu_teleport( other, cu_t, ((self.spawnflags & cu_TELEPORT_NOFLASH) == 0), 0 );
	qc::cu_teleport(G->other, cu_t, float((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) == 0.0f), 0.0f);
	// if (cu_t.classname == "misc_teleporttrain")
	if (QCPP_SEQ(E(cu_t)->classname, QSTR(62003, "misc_teleporttrain")))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_teleport_destination (.8 0 .9) (-16 -16 0) (16 16 48)
This is the destination marker for a teleporter.

Keys:
"angle" new view angle after teleporting
"targetname" value used by teleporter
"fog_color"/"fog_density" set the fog for anyone teleporting here
*/
// copper/cu_t_tele.qc:492
void cu_info_teleport_destination ()
{
	QCPP_ENTERF(22463, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.targetname)
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		// objerror ("no targetname");
		QBUILTIN(qb::objerror, QSTR(56862, "no targetname"));
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 804043, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 804045, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 804047, G->cu_string_null);
	// self.origin = self.origin + '0 0 27';
	QSETV3(G->self, fld::origin, 804051, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 27.0f));
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:513
float cu_teleport_target_acton (int cu_fld)
{
	QCPP_ENTERF(22464, 3);
	float cu_did;
	int cu_t, t0;
	// if (self.cu_fld == cu_string_null)
	if (QCPP_SEQ(QCPP_LOAD(G->self, cu_fld), G->cu_string_null))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// float cu_did = cu_FALSE;
	cu_did = 0.0f;
	// cu_t = find(world, targetname, self.cu_fld);
	cu_t = QBUILTINI(qb::find, G->world, fld::targetname, QCPP_LOADF(G->self, cu_fld));
	// while (cu_t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_t) break;
		// if (cu_teleport_target_check(cu_t))
		t0 = QI(qc::cu_teleport_target_check(cu_t) != 0.0f);
		if (t0)
		{
			// cu_teleport( cu_t, self, !(self.spawnflags & cu_TELEPORT_NOFLASH), !(self.spawnflags & cu_TELEPORT_PUSH) );
			qc::cu_teleport(cu_t, G->self, float(!(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)), float(!(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)));
			// cu_t.cu_jump_flag = 0;
			QSETF(cu_t, fld::cu_jump_flag, 804085, 0.0f);
			// cu_did = cu_TRUE;
			cu_did = G->TRUE_;
		}
		// cu_t = find(cu_t, targetname, self.cu_fld);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QCPP_LOADF(G->self, cu_fld));
	}
	// }
	// return cu_did;
	return QRET(cu_did);
}

// copper/cu_t_tele.qc:534
float cu_teleport_target_check (int cu_e)
{
	QCPP_ENTERF(22465, 4);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t2 = F(87873); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.spawnflags & cu_TELEPORT_PLAYER_ONLY)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (cu_e.classname != "player")
		if (QI(QCPP_SNE(E(cu_e)->classname, QSTR(53483, "player"))))
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// if (self.spawnflags & cu_TELEPORT_MONSTER_ONLY)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (!(cu_e.flags & cu_FL_MONSTER))
		if (!QI((float)((int)E(cu_e)->flags & (int)G->FL_MONSTER_)))
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// if (cu_e.movetype == cu_MOVETYPE_NOCLIP &&
	}
	t0 = E(cu_e)->movetype == G->FL_CLIENT_;
	if (QI(t0))
	{
		// !(cu_e.impulse == 100 || (cu_e.impulse >= 20 && cu_e.impulse <= 40))) // force if using dev cheats
		t1 = E(cu_e)->impulse == 100.0f;
		if (!QI(t1))
		{
			t2 = E(cu_e)->impulse >= 20.0f && E(cu_e)->impulse <= 40.0f;
		}
		t1 = !(t1 || t2);
	}
	if (t0 && t1)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (cu_e.health <= 0 || cu_e.solid != cu_SOLID_SLIDEBOX)
	if (E(cu_e)->health <= 0.0f || E(cu_e)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_t_tele.qc:552
void cu_teleport_target_use ()
{
	QCPP_ENTERF(22466, 4);
	float t0;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// dprint("  teleport_target is locked: not teleporting\n");
		QBUILTIN(qb::dprint, QSTR(75949, "  teleport_target is locked: not teleporting\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & 4)
	if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.spawnflags -= 4;
		QSETF(G->self, fld::spawnflags, 804150, E(G->self)->spawnflags - 4.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (!self.count)
	if (!QI(E(G->self)->count))
	{
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & 8)
	if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		// if (cu_teleport_target_acton(target) ||
		t0 = qc::cu_teleport_target_acton(fld::target);
		if (!(t0 != 0.0f))
		{
			// cu_teleport_target_acton(cu_target2) ||
			F(OFS_RETURN) = qc::cu_teleport_target_acton(fld::cu_target2);
		}
		t0 = t0 || F(OFS_RETURN);
		if (!QI(t0))
		{
			// cu_teleport_target_acton(cu_target3) ||
			F(OFS_RETURN) = qc::cu_teleport_target_acton(fld::cu_target3);
		}
		t0 = t0 || F(OFS_RETURN);
		if (!QI(t0))
		{
			// cu_teleport_target_acton(cu_target4))
			F(OFS_RETURN) = qc::cu_teleport_target_acton(fld::cu_target4);
		}
		if (t0 || F(OFS_RETURN))
		{
			// if (self.count > 0)
			if (E(G->self)->count > 0.0f)
			{
				// self.count -= 1;
				QSETF(G->self, fld::count, 804185, E(G->self)->count - 1.0f);
			}
			// else
			// if (!cu_teleport_target_check(cu_activator))
		}
	}
	else
	{
		t0 = qc::cu_teleport_target_check(G->cu_activator);
		if (!QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.count > 0)
		if (E(G->self)->count > 0.0f)
		{
			// self.count -= 1;
			QSETF(G->self, fld::count, 804198, E(G->self)->count - 1.0f);
		}
		// cu_teleport( cu_activator, self, !(self.spawnflags & cu_TELEPORT_NOFLASH), !(self.spawnflags & cu_TELEPORT_PUSH) );
		qc::cu_teleport(G->cu_activator, G->self, float(!(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)), float(!(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)));
		// cu_activator.cu_jump_flag = 0;
		QSETF(G->cu_activator, fld::cu_jump_flag, 804211, 0.0f);
		// if (!self.count)
	}
	if (!QI(E(G->self)->count))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// }
	QCPP_LEAVE(); return;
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
void cu_info_teleport_target ()
{
	QCPP_ENTERF(22467, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I(87873); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.targetname == cu_string_null && !self.impulse)
	if (QCPP_SEQ(E(G->self)->targetname, G->cu_string_null) && !E(G->self)->impulse)
	{
		// objerror ("no targetname");
		QBUILTIN(qb::objerror, QSTR(56862, "no targetname"));
	}
	// if ((self.spawnflags & 8) &&
	t0 = (float)((int)E(G->self)->spawnflags & (int)8.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		// (self.target == cu_string_null && self.cu_target2 == cu_string_null &&
		t1 = QCPP_SEQ(E(G->self)->target, G->cu_string_null);
		if (QI(t1))
		{
			t2 = QI(QCPP_SEQ(E(G->self)->cu_target2, G->cu_string_null));
		}
		t1 = t1 && QF(t2);
		if (QI(t1))
		{
			// self.cu_target3 == cu_string_null && self.cu_target4 == cu_string_null))
			t2 = QI(QCPP_SEQ(E(G->self)->cu_target3, G->cu_string_null));
		}
		t1 = t1 && QF(t2);
		if (QI(t1))
		{
			t2 = QI(QCPP_SEQ(E(G->self)->cu_target4, G->cu_string_null));
		}
		t1 = t1 && QF(t2);
	}
	if (t0 && t1)
	{
		// objerror ("act_on_targets with no target set");
		QBUILTIN(qb::objerror, QSTR(75950, "act_on_targets with no target set"));
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 804254, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 804256, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(self, self.origin + '0 0 16'); //
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f));
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.count = cu_zeroconvertdefault(self.count, -1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->count, -1.0f);
	QSETF(G->self, fld::count, 804270, F(OFS_RETURN));
	// self.use = cu_teleport_target_use;
	QSETI(G->self, fld::use, 804272, G->cu_teleport_target_use);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:666
void cu_teleport_hum ()
{
	QCPP_ENTERF(22468, 3);
	glm::vec3 cu_o;
	// if (self.origin != '0 0 0')
	if (qvne(E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// cu_o = self.origin;
		cu_o = E(G->self)->origin;
		// else
		// cu_o = (self.absmin + self.absmax)*0.5;
	}
	else
	{
		cu_o = (E(G->self)->absmin + E(G->self)->absmax) * 0.5f;
		// ambientsound (cu_o, "ambience/hum1.wav",0.5 , cu_ATTN_STATIC);
	}
	QBUILTIN(qb::ambientsound, cu_o, QSTR(56864, "ambience/hum1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:676
void cu_teleport_use ()
{
	QCPP_ENTERF(22469, 7);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 804292, G->time + 0.200000003f);
	// force_retouch = 2;  // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// self.think = cu_SUB_Null;
	QSETI(G->self, fld::think, 804295, G->cu_SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:683
void cu_teleport_reactivate ()
{
	QCPP_ENTERF(22470, 1);
	float t0, t1;
	// cu_trigger_reactivate();
	qc::cu_trigger_reactivate();
	// if ( self.spawnflags & cu_TELEPORT_TRIGGER_FIRST && !(self.spawnflags & cu_TELEPORT_SILENT) )
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (t0 && t1)
	{
		// cu_teleport_hum();
		qc::cu_teleport_hum();
	}
	// self.use = cu_teleport_use;
	QSETI(G->self, fld::use, 804309, G->cu_teleport_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_tele.qc:693
void cu_trigger_teleport_setup ()
{
	QCPP_ENTERF(22471, 5);
	// self.touch = cu_teleport_touch;
	QSETI(G->self, fld::touch, 804312, G->cu_teleport_touch);
	// if (!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("no target");
		QBUILTIN(qb::objerror, QSTR(56863, "no target"));
	}
	// self.use = cu_teleport_use;
	QSETI(G->self, fld::use, 804319, G->cu_teleport_use);
	// self.count = cu_zeroconvertdefault(self.count, -1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->count, -1.0f);
	QSETF(G->self, fld::count, 804324, F(OFS_RETURN));
	// if (!(self.spawnflags & cu_TELEPORT_SILENT))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// cu_precache_sound_safe ("ambience/hum1.wav");
		qc::cu_precache_sound_safe(QSTR(56864, "ambience/hum1.wav"));
		// if (!(self.spawnflags & cu_TELEPORT_TRIGGER_FIRST))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
		{
			// cu_teleport_hum();
			qc::cu_teleport_hum();
		}
		// }
	}
	QCPP_LEAVE(); return;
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
void cu_trigger_teleport ()
{
	QCPP_ENTERF(22472, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// cu_trigger_teleport_setup(); // after inittrigger, so that size/model is set, so the telehum hums in the right place
	qc::cu_trigger_teleport_setup();
	// if (self.spawnflags & cu_TELEPORT_TRIGGER_FIRST)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.use = cu_teleport_reactivate;
		QSETI(G->self, fld::use, 804346, G->cu_teleport_reactivate);
	}
	// }
	QCPP_LEAVE(); return;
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
void cu_trigger_teleport_box ()
{
	QCPP_ENTERF(22473, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_InitTriggerBounds();
	qc::cu_InitTriggerBounds();
	// cu_trigger_teleport_setup();
	qc::cu_trigger_teleport_setup();
	// if (self.spawnflags & cu_TELEPORT_TRIGGER_FIRST)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.use = cu_teleport_reactivate;
		QSETI(G->self, fld::use, 804359, G->cu_teleport_reactivate);
	}
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_teleport_flash ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_flash ();
	QCPP_DONEG();
}
void cu_teleport_flasher ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_flasher ();
	QCPP_DONEG();
}
void cu_teleport_flash_delay ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_flash_delay (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_teleport_enter_limbo ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_enter_limbo (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void cu_teleport_exit_limbo ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_exit_limbo (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_teleport_limbo_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_limbo_think ();
	QCPP_DONEG();
}
void cu_teleport_check_for_client ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_teleport_check_for_client (I(OFS_PARM0));
}
void cu_teleport ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void cu_tpush_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_tpush_touch ();
	QCPP_DONEG();
}
void cu_spawn_tpush ()
{
	float *const qg = qcvm->globals;
	qc::cu_spawn_tpush (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_tdeath_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_tdeath_touch ();
	QCPP_DONEG();
}
void cu_spawn_tdeath ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_spawn_tdeath (QV(OFS_PARM0), I(OFS_PARM1));
}
void cu_teleport_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_touch ();
	QCPP_DONEG();
}
void cu_info_teleport_destination ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_teleport_destination ();
	QCPP_DONEG();
}
void cu_teleport_target_acton ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_teleport_target_acton (I(OFS_PARM0));
}
void cu_teleport_target_check ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_teleport_target_check (I(OFS_PARM0));
}
void cu_teleport_target_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_target_use ();
	QCPP_DONEG();
}
void cu_info_teleport_target ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_teleport_target ();
	QCPP_DONEG();
}
void cu_teleport_hum ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_hum ();
	QCPP_DONEG();
}
void cu_teleport_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_use ();
	QCPP_DONEG();
}
void cu_teleport_reactivate ()
{
	float *const qg = qcvm->globals;
	qc::cu_teleport_reactivate ();
	QCPP_DONEG();
}
void cu_trigger_teleport_setup ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_teleport_setup ();
	QCPP_DONEG();
}
void cu_trigger_teleport ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_teleport ();
	QCPP_DONEG();
}
void cu_trigger_teleport_box ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_teleport_box ();
	QCPP_DONEG();
}
} // namespace qct
