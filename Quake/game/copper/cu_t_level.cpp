// cu_t_level.cpp -- the game code of QuakeC's copper/cu_t_level.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int cu_clientdata = 4312;
constexpr int items = 58;
constexpr int effects = 32;
constexpr int cu_radsuit_finished = 4305;
constexpr int cu_invincible_finished = 4297;
constexpr int cu_invisible_finished = 4300;
constexpr int cu_super_damage_finished = 4303;
constexpr int classname = 28;
constexpr int cu_oldenemy = 4289;
constexpr int enemy = 75;
constexpr int flags = 76;
constexpr int view_ofs = 62;
constexpr int velocity = 16;
constexpr int mangle = 497;
constexpr int v_angle = 70;
constexpr int angles = 19;
constexpr int fixangle = 69;
constexpr int nextthink = 46;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int goalentity = 88;
constexpr int model = 29;
constexpr int weaponmodel = 51;
constexpr int think = 44;
constexpr int cu_lifetime_finished = 4342;
constexpr int deadflag = 61;
constexpr int touch = 42;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int nextent = 41;
constexpr int cvar = 38;
constexpr int changelevel = 48;
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int objerror = 10;
constexpr int setorigin = 3;
constexpr int bprint = 21;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_t_level.qc:14
void cu_GotoNextMap ()
{
	QCPP_ENTERF(22474, 2);
	float t0;
	int cu_e;
	// entity cu_e = nextent(world);
	cu_e = QBUILTINI(qb::nextent, G->world);
	// while (cu_e.flags & cu_FL_CLIENT)
	for (;;)
	{
		QCPP_LOOP(4);
		if (!((float)((int)E(cu_e)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// cu_e.cu_clientdata = -1;
		QSETF(cu_e, fld::cu_clientdata, 804369, -1.0f);
		// cu_e = nextent(cu_e);
		cu_e = QBUILTINI(qb::nextent, cu_e);
	}
	// }
	// if (cvar("samelevel")) // if samelevel is set, stay on same level
	t0 = QBUILTINF(qb::cvar, QSTR(51098, "samelevel")) != 0.0f;
	if (QI(t0))
	{
		// changelevel (mapname); // name of current level
		QBUILTIN(qb::changelevel, G->mapname);
		// }
		QCPP_LEAVE(); return;
	}
	// changelevel (cu_nextmap); // global set to next level
	QBUILTIN(qb::changelevel, G->cu_nextmap);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:32
void cu_ExitIntermission ()
{
	QCPP_ENTERF(22475, 2);
	float t0;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// cu_GotoNextMap ();
		qc::cu_GotoNextMap();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_intermission) return;
	if (!QI(G->cu_intermission))
	{
		QCPP_LEAVE(); return;
	}
	// cu_intermission_exittime = time + 1;
	G->cu_intermission_exittime = G->time + 1.0f;
	// cu_intermission = cu_intermission + 1;
	G->cu_intermission = G->cu_intermission + 1.0f;
	// if (cu_intermission == 2)
	if (G->cu_intermission == 2.0f)
	{
		// WriteByte (cu_MSG_ALL, cu_SVC_CDTRACK);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
		// WriteByte (cu_MSG_ALL, 2);
		qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
		// WriteByte (cu_MSG_ALL, 3);
		qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
		// if (cu_inter_text != cu_string_null)
		if (QI(QCPP_SNE(G->cu_inter_text, G->cu_string_null)))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, cu_inter_text);
			qc::WriteString(G->VR_ATT_DAGGER_, G->cu_inter_text);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (world.model == "maps/e1m7.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56507, "maps/e1m7.bsp")))
		{
			// if (!cvar("registered"))
			t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered"));
			if (!QI(t0))
			{
				// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
				qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
				// WriteString (cu_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
				qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56508, "As the corpse of the monstrous entity\nChthon sinks back into..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56509, "As the corpse of the monstrous entity\nChthon sinks back into..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (world.model == "maps/e2m6.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56510, "maps/e2m6.bsp")))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hel
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56511, "The Rune of Black Magic throbs evilly in\nyour hand and whisp..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (world.model == "maps/e3m6.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56512, "maps/e3m6.bsp")))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its 
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56513, "The charred viscera of diabolic horrors\nbubble viscously as ..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (world.model == "maps/e4m7.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56514, "maps/e4m7.bsp")))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyo
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56515, "Despite the awful might of the Elder\nWorld, you have achieve..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_GotoNextMap();
		qc::cu_GotoNextMap();
	}
	// if (cu_intermission == 3)
	if (G->cu_intermission == 3.0f)
	{
		// if (!cvar("registered"))
		t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered"));
		if (!QI(t0))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_SELLSCREEN);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_MULTI_ROCKET_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if ( (serverflags & cu_SVFL_ALLEPISODES) == cu_SVFL_ALLEPISODES)
		if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_)
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal ancient barriers. Shub-Niggurath\nhad hoped to 
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56525, "Now, you have all four Runes. You sense\ntremendous invisible..."));
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_GotoNextMap();
		qc::cu_GotoNextMap();
	}
	// if (cu_intermission == 4)
	if (G->cu_intermission == 4.0f)
	{
		// cu_GotoNextMap();
		qc::cu_GotoNextMap();
	}
	// if (cu_intermission >= 5)
	if (G->cu_intermission >= 5.0f)
	{
		// cu_GotoNextMap();
		qc::cu_GotoNextMap();
		// return;
		QCPP_LEAVE(); return;
	}
	// dprint("fell off the end of exitintermission\n");
	QBUILTIN(qb::dprint, QSTR(75951, "fell off the end of exitintermission\n"));
	// return;
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:135
void cu_ClearItemEffects (int cu_who)
{
	QCPP_ENTERF(22476, 3);
	// cu_who.items = cu_not(cu_who.items, cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_SUIT | cu_IT_QUAD);
	F(OFS_RETURN) = qc::cu_not(E(cu_who)->items, 7864320.0f);
	QSETF(cu_who, fld::items, 804499, F(OFS_RETURN));
	// cu_who.effects = 0;
	QSETF(cu_who, fld::effects, 804501, 0.0f);
	// if (cu_who.cu_radsuit_finished > time)
	if (E(cu_who)->cu_radsuit_finished > G->time)
	{
		// cu_who.cu_radsuit_finished -= time;
		QSETF(cu_who, fld::cu_radsuit_finished, 804508, E(cu_who)->cu_radsuit_finished - G->time);
	}
	// if (cu_who.cu_invincible_finished > time)
	if (E(cu_who)->cu_invincible_finished > G->time)
	{
		// cu_who.cu_invincible_finished -= time;
		QSETF(cu_who, fld::cu_invincible_finished, 804515, E(cu_who)->cu_invincible_finished - G->time);
	}
	// if (cu_who.cu_invisible_finished > time)
	if (E(cu_who)->cu_invisible_finished > G->time)
	{
		// cu_who.cu_invisible_finished -= time;
		QSETF(cu_who, fld::cu_invisible_finished, 804522, E(cu_who)->cu_invisible_finished - G->time);
	}
	// if (cu_who.cu_super_damage_finished > time)
	if (E(cu_who)->cu_super_damage_finished > G->time)
	{
		// cu_who.cu_super_damage_finished -= time;
		QSETF(cu_who, fld::cu_super_damage_finished, 804529, E(cu_who)->cu_super_damage_finished - G->time);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:163
void cu_RestoreItemEffects (int cu_who)
{
	QCPP_ENTERF(22477, 3);
	// if ( cu_who.cu_radsuit_finished > 0 )
	if (E(cu_who)->cu_radsuit_finished > 0.0f)
	{
		// cu_who.cu_radsuit_finished += time;
		QSETF(cu_who, fld::cu_radsuit_finished, 804537, E(cu_who)->cu_radsuit_finished + G->time);
		// cu_who.items += cu_IT_SUIT;
		QSETF(cu_who, fld::items, 804541, E(cu_who)->items + G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	}
	// if ( cu_who.cu_invincible_finished > 0 )
	if (E(cu_who)->cu_invincible_finished > 0.0f)
	{
		// cu_who.cu_invincible_finished += time;
		QSETF(cu_who, fld::cu_invincible_finished, 804548, E(cu_who)->cu_invincible_finished + G->time);
		// cu_who.items += cu_IT_INVULNERABILITY;
		QSETF(cu_who, fld::items, 804552, E(cu_who)->items + G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	}
	// if ( cu_who.cu_invisible_finished > 0 )
	if (E(cu_who)->cu_invisible_finished > 0.0f)
	{
		// cu_who.cu_invisible_finished += time;
		QSETF(cu_who, fld::cu_invisible_finished, 804559, E(cu_who)->cu_invisible_finished + G->time);
		// cu_who.items += cu_IT_INVISIBILITY;
		QSETF(cu_who, fld::items, 804563, E(cu_who)->items + G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	// if ( cu_who.cu_super_damage_finished > 0 )
	if (E(cu_who)->cu_super_damage_finished > 0.0f)
	{
		// cu_who.cu_super_damage_finished += time;
		QSETF(cu_who, fld::cu_super_damage_finished, 804570, E(cu_who)->cu_super_damage_finished + G->time);
		// cu_who.items += cu_IT_QUAD;
		QSETF(cu_who, fld::items, 804574, E(cu_who)->items + G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:188
int cu_LoopIntermissions ()
{
	QCPP_ENTERF(22478, 4);
	int cu_last = I(77394); // (read before written on a path: the VM's slot)
	int cu_spot, cu_first;
	// cu_spot = find (world, classname, "info_intermission");
	cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56502, "info_intermission"));
	// if (!cu_spot) return world;
	if (!cu_spot)
	{
		return QRET(G->world);
	}
	// if (cu_spot.enemy) return cu_spot;
	if (E(cu_spot)->enemy)
	{
		return QRET(cu_spot);
	}
	// cu_first = cu_spot;
	cu_first = cu_spot;
	// while(cu_spot)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_spot) break;
		// cu_spot.cu_oldenemy = cu_last;
		QSETI(cu_spot, fld::cu_oldenemy, 804589, cu_last);
		// cu_last = cu_spot;
		cu_last = cu_spot;
		// cu_spot = find (cu_last, classname, "info_intermission");
		cu_spot = QBUILTINI(qb::find, cu_last, fld::classname, QSTR(56502, "info_intermission"));
		// cu_last.enemy = cu_spot;
		QSETI(cu_last, fld::enemy, 804597, cu_spot);
	}
	// }
	// cu_last.enemy = cu_first;
	QSETI(cu_last, fld::enemy, 804600, cu_first);
	// cu_first.cu_oldenemy = cu_last;
	QSETI(cu_first, fld::cu_oldenemy, 804602, cu_last);
	// return cu_first;
	return QRET(cu_first);
}

// copper/cu_t_level.qc:215
int cu_FindIntermission ()
{
	QCPP_ENTERF(22479, 1);
	float cu_cyc = F(77397); // (read before written on a path: the VM's slot)
	float t0 = F(87861); // (read before written on a path: the VM's slot)
	int cu_spot, cu_spot2;
	// cu_spot = cu_LoopIntermissions();
	cu_spot = qc::cu_LoopIntermissions();
	// if (cu_spot)
	if (cu_spot)
	{
		// cu_spot2 = cu_spot;
		cu_spot2 = cu_spot;
		// while (cu_cyc < 100)
s804609:
		QCPP_LOOP(2);
		if (cu_cyc < 100.0f)
		{
			// if (cu_spot2.spawnflags & 1) return cu_spot2; // SPAWN_FIRST
			if ((float)((int)E(cu_spot2)->spawnflags & (int)1.0f) != 0.0f)
			{
				return QRET(cu_spot2);
			}
			// cu_cyc += 1;
			cu_cyc = cu_cyc + 1.0f;
			// cu_spot2 = cu_spot2.enemy;
			cu_spot2 = E(cu_spot2)->enemy;
			// if (cu_spot2 == cu_spot) break;
			if (!(cu_spot2 == cu_spot)) goto s804609;
		}
		// cu_cyc = ceil(random() * cu_cyc);
		cu_cyc = qbi::ceil(qbi::random() * cu_cyc);
		// cu_spot2 = cu_spot;
		cu_spot2 = cu_spot;
		// while (cu_cyc)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_cyc != 0.0f)) break;
			// cu_spot2 = cu_spot2.enemy;
			cu_spot2 = E(cu_spot2)->enemy;
			// cu_cyc -= 1;
			cu_cyc = cu_cyc - 1.0f;
		}
		// }
		// return cu_spot2;
		return QRET(cu_spot2);
	}
	// cu_spot = find (world, classname, "info_player_start");
	cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	// if (cu_spot)
	if (cu_spot)
	{
		// return cu_spot;
		return QRET(cu_spot);
	}
	// cu_spot = find (world, classname, "testplayerstart");
	cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56504, "testplayerstart"));
	// if ( cu_spot && ( cu_spot.spawnflags & 1 ) )
	if (cu_spot)
	{
		t0 = (float)((int)E(cu_spot)->spawnflags & (int)1.0f);
	}
	if (QF(cu_spot) && t0)
	{
		// return cu_spot;
		return QRET(cu_spot);
	}
	// objerror ("FindIntermission: no spot");
	QBUILTIN(qb::objerror, QSTR(56505, "FindIntermission: no spot"));
	// return world;
	return QRET(G->world);
}

// copper/cu_t_level.qc:256
int cu_FindNextIntermission (int cu_start)
{
	QCPP_ENTERF(22480, 1);
	// if (!cu_start) return world;
	if (!cu_start)
	{
		return QRET(G->world);
	}
	// if (cu_start.classname != "info_intermission") return cu_start;
	if (QI(QCPP_SNE(E(cu_start)->classname, QSTR(56502, "info_intermission"))))
	{
		return QRET(cu_start);
	}
	// return cu_start.enemy;
	return QRET(E(cu_start)->enemy);
}

// copper/cu_t_level.qc:264
int cu_FindPreviousIntermission (int cu_start)
{
	QCPP_ENTERF(22481, 1);
	// if (!cu_start) return world;
	if (!cu_start)
	{
		return QRET(G->world);
	}
	// if (cu_start.classname != "info_intermission") return cu_start;
	if (QI(QCPP_SNE(E(cu_start)->classname, QSTR(56502, "info_intermission"))))
	{
		return QRET(cu_start);
	}
	// return cu_start.cu_oldenemy;
	return QRET(E(cu_start)->cu_oldenemy);
}

// copper/cu_t_level.qc:274
void cu_move_player_to_intermission (int cu_client, int cu_spot)
{
	QCPP_ENTERF(22482, 2);
	glm::vec3 v0;
	// cu_ClearItemEffects(cu_client); // remove powerups to clear glows/tints
	qc::cu_ClearItemEffects(cu_client);
	// cu_client.flags |= cu_FL_NOTARGET;
	QSETF(cu_client, fld::flags, 804674, (float)((int)E(cu_client)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// cu_client.flags = cu_not(cu_client.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(E(cu_client)->flags, G->FL_ONGROUND_);
	QSETF(cu_client, fld::flags, 804679, F(OFS_RETURN));
	// cu_client.view_ofs = cu_VEC_ORIGIN;
	QSETV3(cu_client, fld::view_ofs, 804681, G->VEC_ORIGIN_);
	// cu_client.velocity = cu_VEC_ORIGIN;
	QSETV3(cu_client, fld::velocity, 804683, G->VEC_ORIGIN_);
	// cu_client.angles = cu_client.v_angle = cu_client.mangle = cu_spot.mangle;
	v0 = E(cu_spot)->mangle;
	QSETV3(cu_client, fld::mangle, 804686, v0);
	QSETV3(cu_client, fld::v_angle, 804688, v0);
	QSETV3(cu_client, fld::angles, 804690, v0);
	// cu_client.fixangle = cu_TRUE;  // turn this way immediately
	QSETF(cu_client, fld::fixangle, 804692, G->TRUE_);
	// cu_client.nextthink = time + 0.5;
	QSETF(cu_client, fld::nextthink, 804695, G->time + 0.5f);
	// cu_client.takedamage = cu_DAMAGE_NO;
	QSETF(cu_client, fld::takedamage, 804697, 0.0f);
	// cu_client.solid = cu_SOLID_NOT;
	QSETF(cu_client, fld::solid, 804699, 0.0f);
	// cu_client.movetype = cu_MOVETYPE_NONE;
	QSETF(cu_client, fld::movetype, 804701, 0.0f);
	// cu_client.goalentity = cu_spot;
	QSETI(cu_client, fld::goalentity, 804703, cu_spot);
	// setorigin (cu_client, cu_spot.origin);
	QBUILTIN(qb::setorigin, cu_client, E(cu_spot)->origin);
	// cu_client.model = cu_string_null;
	QSETI(cu_client, fld::model, 804708, G->cu_string_null);
	// cu_client.weaponmodel = cu_string_null;
	QSETI(cu_client, fld::weaponmodel, 804710, G->cu_string_null);
	// cu_fog_setFromEnt(cu_client, cu_spot); // need to get fog from any camera we jump to
	qc::cu_fog_setFromEnt(cu_client, cu_spot);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:303
void cu_move_player_to_next_intermission ()
{
	QCPP_ENTERF(22483, 2);
	int cu_spot;
	// cu_spot = cu_FindNextIntermission(self.goalentity);
	cu_spot = qc::cu_FindNextIntermission(QI(QF(E(G->self)->goalentity)));
	// cu_move_player_to_intermission(self,cu_spot);
	qc::cu_move_player_to_intermission(G->self, cu_spot);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:310
void cu_move_player_to_previous_intermission ()
{
	QCPP_ENTERF(22484, 2);
	int cu_spot;
	// cu_spot = cu_FindPreviousIntermission(self.goalentity);
	cu_spot = qc::cu_FindPreviousIntermission(QI(QF(E(G->self)->goalentity)));
	// cu_move_player_to_intermission(self,cu_spot);
	qc::cu_move_player_to_intermission(G->self, cu_spot);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:317
void cu_move_players_to_intermission ()
{
	QCPP_ENTERF(22485, 1);
	int cu_spot;
	// cu_spot = cu_FindIntermission();
	cu_spot = qc::cu_FindIntermission();
	// other = find (world, classname, "player");
	G->other = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (other != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(G->other != G->world)) break;
		// other.think = cu_player_run; // properly end all weapon firing states
		QSETI(G->other, fld::think, 804739, G->cu_player_run);
		// other.nextthink = time;
		QSETF(G->other, fld::nextthink, 804741, G->time);
		// cu_move_player_to_intermission(other,cu_spot);
		qc::cu_move_player_to_intermission(G->other, cu_spot);
		// other.cu_lifetime_finished = time + 6;
		QSETF(G->other, fld::cu_lifetime_finished, 804747, G->time + 6.0f);
		// other = find (other, classname, "player");
		G->other = QBUILTINI(qb::find, G->other, fld::classname, QSTR(53483, "player"));
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:338
void cu_execute_changelevel ()
{
	QCPP_ENTERF(22486, 3);
	// cu_intermission = 1;
	G->cu_intermission = 1.0f;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// cu_intermission_exittime = time + 5;
		G->cu_intermission_exittime = G->time + 5.0f;
		// else
		// cu_intermission_exittime = time + 2;
	}
	else
	{
		G->cu_intermission_exittime = G->time + 2.0f;
		// WriteByte (cu_MSG_ALL, cu_SVC_CDTRACK);
	}
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte (cu_MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// WriteByte (cu_MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// cu_move_players_to_intermission();
	qc::cu_move_players_to_intermission();
	// WriteByte (cu_MSG_ALL, cu_SVC_INTERMISSION);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_NAILGUN_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:360
float cu_changelevel_check_coop ()
{
	QCPP_ENTERF(22487, 1);
	float cu_timelimit, cu_exited;
	int cu_pl;
	// if (!coop) return cu_TRUE;
	if (!QI(G->coop))
	{
		return QRET(G->TRUE_);
	}
	// float cu_timelimit = cvar("timelimit");
	cu_timelimit = QBUILTINF(qb::cvar, QSTR(51116, "timelimit"));
	// if (cu_timelimit <= 0) return cu_TRUE;
	if (cu_timelimit <= 0.0f)
	{
		return QRET(G->TRUE_);
	}
	// if (!cu_gameover)
	if (!QI(G->cu_gameover))
	{
		// cu_gameover = cu_TRUE;
		G->cu_gameover = G->TRUE_;
		// cu_coop_time = time + cu_timelimit;
		G->cu_coop_time = G->time + cu_timelimit;
		// bprint("Level will end in ");
		QBUILTIN(qb::bprint, QSTR(75952, "Level will end in "));
		// cu_bprint_int(cu_timelimit);
		qc::cu_bprint_int(cu_timelimit);
		// bprint(" seconds\n");
		QBUILTIN(qb::bprint, QSTR(75953, " seconds\n"));
	}
	// entity cu_pl = nextent(world); //player1
	cu_pl = QBUILTINI(qb::nextent, G->world);
	// float cu_exited = 0;
	cu_exited = 0.0f;
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		QCPP_LOOP(4);
		if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_pl == cu_activator || cu_pl.deadflag)
		if ((cu_pl == G->cu_activator) || E(cu_pl)->deadflag)
		{
			// cu_exited++;
			cu_exited = cu_exited + 1.0f;
		}
		// cu_pl = nextent(cu_pl);
		cu_pl = QBUILTINI(qb::nextent, cu_pl);
	}
	// }
	// if (cu_exited == cu_clients)
	if (cu_exited == G->cu_clients)
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_activator.deadflag = cu_DEAD_SPECTATING; // never coming back
	QSETF(G->cu_activator, fld::deadflag, 804813, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_move_player_to_intermission(cu_activator, cu_FindIntermission());
	I(OFS_RETURN) = qc::cu_FindIntermission();
	qc::cu_move_player_to_intermission(G->cu_activator, QI(F(OFS_RETURN)));
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_t_level.qc:393
void cu_changelevel_do ()
{
	QCPP_ENTERF(22488, 3);
	float t0;
	// if (coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// bprint (other.netname);
		QBUILTIN(qb::bprint, QF(E(G->other)->netname));
		// bprint (" exited the level\n");
		QBUILTIN(qb::bprint, QSTR(56531, " exited the level\n"));
	}
	// cu_nextmap = self.map;
	G->cu_nextmap = E(G->self)->map;
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
	{
		// cu_inter_text = self.message;
		G->cu_inter_text = E(G->self)->message;
	}
	// if ( (self.spawnflags & 1) && (deathmatch == 0) )
	t0 = (float)((int)E(G->self)->spawnflags & (int)1.0f);
	if (t0 && (G->deathmatch == 0.0f))
	{
		// cu_GotoNextMap();
		qc::cu_GotoNextMap();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_changelevel_check_coop())
	t0 = qc::cu_changelevel_check_coop() != 0.0f;
	if (QI(t0))
	{
		// self.think = cu_execute_changelevel;
		QSETI(G->self, fld::think, 804843, G->cu_execute_changelevel);
		// self.touch = cu_SUB_Null;
		QSETI(G->self, fld::touch, 804845, G->cu_SUB_Null);
		// self.nextthink = time;
		QSETF(G->self, fld::nextthink, 804847, G->time);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_level.qc:424
void cu_changelevel_touch ()
{
	QCPP_ENTERF(22489, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// if ((cvar("noexit") == 1) || ((cvar("noexit") == 2) && (mapname != "start")))
		t0 = QBUILTINF(qb::cvar, QSTR(51095, "noexit")) == 1.0f;
		if (!QI(t0))
		{
			t1 = QBUILTINF(qb::cvar, QSTR(51095, "noexit")) == 2.0f;
			t1 = t1 && QCPP_SNE(G->mapname, QSTR(54065, "start"));
		}
		if (t0 || t1)
		{
			// cu_T_Damage (other, self, self, 50000);
			qc::cu_T_Damage(G->other, G->self, G->self, 50000.0f, 0.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_activator = other;
	}
	G->cu_activator = G->other;
	// cu_SUB_UseTargetsSilent();
	qc::cu_SUB_UseTargetsSilent();
	// cu_changelevel_do();
	qc::cu_changelevel_do();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED trigger_changelevel (.5 0 .5) ? no_intermission ? TRIGGER_FIRST
When the player touches this, he gets sent to the map listed in the 'map' variable. The view will go to the info_intermission spot and display stats.

Flags:
"no_intermission" bypasses intermission screen
"trigger_first" won't be touchable until triggered once by something else
   
Keys:
"map" set to name of next map (e.g. e1m1) if no map is set, the current map will restart
"message" ONE page of intermission text to display
*/
// copper/cu_t_level.qc:470
void cu_trigger_changelevel ()
{
	QCPP_ENTERF(22490, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.map)
	if (QCPP_SNOT(E(G->self)->map))
	{
		// objerror ("trigger_changelevel doesn't have map");
		QBUILTIN(qb::objerror, QSTR(75954, "trigger_changelevel doesn't have map"));
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_changelevel_touch;
	QSETI(G->self, fld::touch, 804893, G->cu_changelevel_touch);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_changelevel (0.65 0 0.65) (-16 -16 -16) (16 16 16) NO_INTERMISSION
When the player triggers this by any means, he gets sent to the map listed in the "map" variable.  
Spawnflags:
NO_INTERMISSION: the view will not go to the info_intermission spot and display stats
Keys:
"map" set to name of next map (e.g. e1m1) if no map is set, the current map will restart
"message" ONE page of intermission text to display
*/
// copper/cu_t_level.qc:493
void cu_target_changelevel ()
{
	QCPP_ENTERF(22491, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.map)
	if (QCPP_SNOT(E(G->self)->map))
	{
		// objerror ("target_changelevel doesn't have map");
		QBUILTIN(qb::objerror, QSTR(75955, "target_changelevel doesn't have map"));
	}
	// self.use = cu_changelevel_do;
	QSETI(G->self, fld::use, 804905, G->cu_changelevel_do);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_intermission (.75 .25 .25) (-8 -8 -8) (8 8 8) FIRST
This is the camera point for the intermission. Use 'angles' instead of angle, so you can set pitch or roll as well as yaw.
Quake does a random pick if more than one exists.
If no info_intermission entity is set, Quake uses the player start.

Keys:
"angles" or "mangle" set pitch yaw roll, positive pitch is down
"fog_color"/"fog_density" set the fog for the view from this camera

*/
// copper/cu_t_level.qc:523
void cu_info_intermission ()
{
	QCPP_ENTERF(22492, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.mangle == cu_VEC_ORIGIN)
	if (qveq(E(G->self)->mangle, G->VEC_ORIGIN_))
	{
		// self.mangle = self.angles;
		QSETV3(G->self, fld::mangle, 804916, E(G->self)->angles);
	}
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_GotoNextMap ()
{
	float *const qg = qcvm->globals;
	qc::cu_GotoNextMap ();
	QCPP_DONEG();
}
void cu_ExitIntermission ()
{
	float *const qg = qcvm->globals;
	qc::cu_ExitIntermission ();
	QCPP_DONEG();
}
void cu_ClearItemEffects ()
{
	float *const qg = qcvm->globals;
	qc::cu_ClearItemEffects (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_RestoreItemEffects ()
{
	float *const qg = qcvm->globals;
	qc::cu_RestoreItemEffects (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_LoopIntermissions ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_LoopIntermissions ();
}
void cu_FindIntermission ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_FindIntermission ();
}
void cu_FindNextIntermission ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_FindNextIntermission (I(OFS_PARM0));
}
void cu_FindPreviousIntermission ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_FindPreviousIntermission (I(OFS_PARM0));
}
void cu_move_player_to_intermission ()
{
	float *const qg = qcvm->globals;
	qc::cu_move_player_to_intermission (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_move_player_to_next_intermission ()
{
	float *const qg = qcvm->globals;
	qc::cu_move_player_to_next_intermission ();
	QCPP_DONEG();
}
void cu_move_player_to_previous_intermission ()
{
	float *const qg = qcvm->globals;
	qc::cu_move_player_to_previous_intermission ();
	QCPP_DONEG();
}
void cu_move_players_to_intermission ()
{
	float *const qg = qcvm->globals;
	qc::cu_move_players_to_intermission ();
	QCPP_DONEG();
}
void cu_execute_changelevel ()
{
	float *const qg = qcvm->globals;
	qc::cu_execute_changelevel ();
	QCPP_DONEG();
}
void cu_changelevel_check_coop ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_changelevel_check_coop ();
}
void cu_changelevel_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_changelevel_do ();
	QCPP_DONEG();
}
void cu_changelevel_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_changelevel_touch ();
	QCPP_DONEG();
}
void cu_trigger_changelevel ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_changelevel ();
	QCPP_DONEG();
}
void cu_target_changelevel ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_changelevel ();
	QCPP_DONEG();
}
void cu_info_intermission ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_intermission ();
	QCPP_DONEG();
}
} // namespace qct
