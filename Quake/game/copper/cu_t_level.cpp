// cu_t_level.cpp -- the game code of QuakeC's copper/cu_t_level.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_t_level.h"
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_GotoNextMap = 22474;
constexpr int cu_ExitIntermission = 22475;
constexpr int cu_ClearItemEffects = 22476;
constexpr int cu_RestoreItemEffects = 22477;
constexpr int cu_LoopIntermissions = 22478;
constexpr int cu_FindIntermission = 22479;
constexpr int cu_FindNextIntermission = 22480;
constexpr int cu_FindPreviousIntermission = 22481;
constexpr int cu_move_player_to_intermission = 22482;
constexpr int cu_move_player_to_next_intermission = 22483;
constexpr int cu_move_player_to_previous_intermission = 22484;
constexpr int cu_move_players_to_intermission = 22485;
constexpr int cu_execute_changelevel = 22486;
constexpr int cu_changelevel_check_coop = 22487;
constexpr int cu_changelevel_do = 22488;
constexpr int cu_changelevel_touch = 22489;
constexpr int cu_trigger_changelevel = 22490;
constexpr int cu_target_changelevel = 22491;
constexpr int cu_info_intermission = 22492;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_t_level.qc:14
void cu_GotoNextMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GotoNextMap, 2);
	float t0;
	int cu_e;
	// entity cu_e = nextent(world);
	cu_e = QBUILTINI(qb::nextent, G->world);
	// while (cu_e.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop (4);
		if (!((float)((int)E(cu_e)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// cu_e.cu_clientdata = -1;
		Ent (cu_e).set (&qfields::cu_clientdata, -1.0f);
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
		return;
	}
	// changelevel (cu_nextmap); // global set to next level
	QBUILTIN(qb::changelevel, G->cu_nextmap);
	// }
}

// copper/cu_t_level.qc:32
void cu_ExitIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ExitIntermission, 2);
	float t0;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// cu_GotoNextMap ();
		qc::cu_GotoNextMap();
		// return;
		return;
	}
	// if (!cu_intermission) return;
	if (!QI(G->cu_intermission))
	{
		return;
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
			qc::WriteString(G->VR_ATT_DAGGER_, G->cu_inter_text.id ());
			// return;
			return;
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
				return;
			}
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56509, "As the corpse of the monstrous entity\nChthon sinks back into..."));
			// return;
			return;
		}
		// else if (world.model == "maps/e2m6.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56510, "maps/e2m6.bsp")))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hel
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56511, "The Rune of Black Magic throbs evilly in\nyour hand and whisp..."));
			// return;
			return;
		}
		// else if (world.model == "maps/e3m6.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56512, "maps/e3m6.bsp")))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its 
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56513, "The charred viscera of diabolic horrors\nbubble viscously as ..."));
			// return;
			return;
		}
		// else if (world.model == "maps/e4m7.bsp")
		if (QCPP_SEQ(E(G->world)->model, QSTR(56514, "maps/e4m7.bsp")))
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyo
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56515, "Despite the awful might of the Elder\nWorld, you have achieve..."));
			// return;
			return;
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
			return;
		}
		// if ( (serverflags & cu_SVFL_ALLEPISODES) == cu_SVFL_ALLEPISODES)
		if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_)
		{
			// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
			// WriteString (cu_MSG_ALL, "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal ancient barriers. Shub-Niggurath\nhad hoped to 
			qc::WriteString(G->VR_ATT_DAGGER_, QSTR(56525, "Now, you have all four Runes. You sense\ntremendous invisible..."));
			// return;
			return;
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
		return;
	}
	// dprint("fell off the end of exitintermission\n");
	QBUILTIN(qb::dprint, QSTR(75951, "fell off the end of exitintermission\n"));
	// return;
}

// copper/cu_t_level.qc:135
void cu_ClearItemEffects (int cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ClearItemEffects, 3);
	// cu_who.items = cu_not(cu_who.items, cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_SUIT | cu_IT_QUAD);
	F(OFS_RETURN) = qc::cu_not(E(cu_who)->items, 7864320.0f);
	Ent (cu_who).set (&qfields::items, F(OFS_RETURN));
	// cu_who.effects = 0;
	Ent (cu_who).set (&qfields::effects, 0.0f);
	// if (cu_who.cu_radsuit_finished > time)
	if (E(cu_who)->cu_radsuit_finished > G->time)
	{
		// cu_who.cu_radsuit_finished -= time;
		Ent (cu_who).set (&qfields::cu_radsuit_finished, E(cu_who)->cu_radsuit_finished - G->time);
	}
	// if (cu_who.cu_invincible_finished > time)
	if (E(cu_who)->cu_invincible_finished > G->time)
	{
		// cu_who.cu_invincible_finished -= time;
		Ent (cu_who).set (&qfields::cu_invincible_finished, E(cu_who)->cu_invincible_finished - G->time);
	}
	// if (cu_who.cu_invisible_finished > time)
	if (E(cu_who)->cu_invisible_finished > G->time)
	{
		// cu_who.cu_invisible_finished -= time;
		Ent (cu_who).set (&qfields::cu_invisible_finished, E(cu_who)->cu_invisible_finished - G->time);
	}
	// if (cu_who.cu_super_damage_finished > time)
	if (E(cu_who)->cu_super_damage_finished > G->time)
	{
		// cu_who.cu_super_damage_finished -= time;
		Ent (cu_who).set (&qfields::cu_super_damage_finished, E(cu_who)->cu_super_damage_finished - G->time);
	}
	// }
}

// copper/cu_t_level.qc:163
void cu_RestoreItemEffects (int cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_RestoreItemEffects, 3);
	// if ( cu_who.cu_radsuit_finished > 0 )
	if (E(cu_who)->cu_radsuit_finished > 0.0f)
	{
		// cu_who.cu_radsuit_finished += time;
		Ent (cu_who).set (&qfields::cu_radsuit_finished, E(cu_who)->cu_radsuit_finished + G->time);
		// cu_who.items += cu_IT_SUIT;
		Ent (cu_who).set (&qfields::items, E(cu_who)->items + G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	}
	// if ( cu_who.cu_invincible_finished > 0 )
	if (E(cu_who)->cu_invincible_finished > 0.0f)
	{
		// cu_who.cu_invincible_finished += time;
		Ent (cu_who).set (&qfields::cu_invincible_finished, E(cu_who)->cu_invincible_finished + G->time);
		// cu_who.items += cu_IT_INVULNERABILITY;
		Ent (cu_who).set (&qfields::items, E(cu_who)->items + G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	}
	// if ( cu_who.cu_invisible_finished > 0 )
	if (E(cu_who)->cu_invisible_finished > 0.0f)
	{
		// cu_who.cu_invisible_finished += time;
		Ent (cu_who).set (&qfields::cu_invisible_finished, E(cu_who)->cu_invisible_finished + G->time);
		// cu_who.items += cu_IT_INVISIBILITY;
		Ent (cu_who).set (&qfields::items, E(cu_who)->items + G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	// if ( cu_who.cu_super_damage_finished > 0 )
	if (E(cu_who)->cu_super_damage_finished > 0.0f)
	{
		// cu_who.cu_super_damage_finished += time;
		Ent (cu_who).set (&qfields::cu_super_damage_finished, E(cu_who)->cu_super_damage_finished + G->time);
		// cu_who.items += cu_IT_QUAD;
		Ent (cu_who).set (&qfields::items, E(cu_who)->items + G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	}
	// }
}

// copper/cu_t_level.qc:188
int cu_LoopIntermissions ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_LoopIntermissions, 4);
	int cu_last = I(77394); // (read before written on a path: the VM's slot)
	int cu_spot, cu_first;
	// cu_spot = find (world, classname, "info_intermission");
	cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56502, "info_intermission"));
	// if (!cu_spot) return world;
	if (!cu_spot)
	{
		return G->world.ofs ();
	}
	// if (cu_spot.enemy) return cu_spot;
	if (E(cu_spot)->enemy)
	{
		return cu_spot;
	}
	// cu_first = cu_spot;
	cu_first = cu_spot;
	// while(cu_spot)
	for (;;)
	{
		frame.loop (1);
		if (!cu_spot) break;
		// cu_spot.cu_oldenemy = cu_last;
		Ent (cu_spot).set (&qfields::cu_oldenemy, Ent (cu_last));
		// cu_last = cu_spot;
		cu_last = cu_spot;
		// cu_spot = find (cu_last, classname, "info_intermission");
		cu_spot = QBUILTINI(qb::find, cu_last, fld::classname, QSTR(56502, "info_intermission"));
		// cu_last.enemy = cu_spot;
		Ent (cu_last).set (&qfields::enemy, Ent (cu_spot));
	}
	// }
	// cu_last.enemy = cu_first;
	Ent (cu_last).set (&qfields::enemy, Ent (cu_first));
	// cu_first.cu_oldenemy = cu_last;
	Ent (cu_first).set (&qfields::cu_oldenemy, Ent (cu_last));
	// return cu_first;
	return cu_first;
}

// copper/cu_t_level.qc:215
int cu_FindIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FindIntermission, 1);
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
		frame.loop (2);
		if (cu_cyc < 100.0f)
		{
			// if (cu_spot2.spawnflags & 1) return cu_spot2; // SPAWN_FIRST
			if ((float)((int)E(cu_spot2)->spawnflags & (int)1.0f) != 0.0f)
			{
				return cu_spot2;
			}
			// cu_cyc += 1;
			cu_cyc = cu_cyc + 1.0f;
			// cu_spot2 = cu_spot2.enemy;
			cu_spot2 = E(cu_spot2)->enemy.ofs ();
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
			frame.loop (2);
			if (!(cu_cyc != 0.0f)) break;
			// cu_spot2 = cu_spot2.enemy;
			cu_spot2 = E(cu_spot2)->enemy.ofs ();
			// cu_cyc -= 1;
			cu_cyc = cu_cyc - 1.0f;
		}
		// }
		// return cu_spot2;
		return cu_spot2;
	}
	// cu_spot = find (world, classname, "info_player_start");
	cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	// if (cu_spot)
	if (cu_spot)
	{
		// return cu_spot;
		return cu_spot;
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
		return cu_spot;
	}
	// objerror ("FindIntermission: no spot");
	QBUILTIN(qb::objerror, QSTR(56505, "FindIntermission: no spot"));
	// return world;
	return G->world.ofs ();
}

// copper/cu_t_level.qc:256
int cu_FindNextIntermission (int cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FindNextIntermission, 1);
	// if (!cu_start) return world;
	if (!cu_start)
	{
		return G->world.ofs ();
	}
	// if (cu_start.classname != "info_intermission") return cu_start;
	if (QI(QCPP_SNE(E(cu_start)->classname, QSTR(56502, "info_intermission"))))
	{
		return cu_start;
	}
	// return cu_start.enemy;
	return E(cu_start)->enemy.ofs ();
}

// copper/cu_t_level.qc:264
int cu_FindPreviousIntermission (int cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FindPreviousIntermission, 1);
	// if (!cu_start) return world;
	if (!cu_start)
	{
		return G->world.ofs ();
	}
	// if (cu_start.classname != "info_intermission") return cu_start;
	if (QI(QCPP_SNE(E(cu_start)->classname, QSTR(56502, "info_intermission"))))
	{
		return cu_start;
	}
	// return cu_start.cu_oldenemy;
	return E(cu_start)->cu_oldenemy.ofs ();
}

// copper/cu_t_level.qc:274
void cu_move_player_to_intermission (int cu_client, int cu_spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_player_to_intermission, 2);
	glm::vec3 v0;
	// cu_ClearItemEffects(cu_client); // remove powerups to clear glows/tints
	qc::cu_ClearItemEffects(cu_client);
	// cu_client.flags |= cu_FL_NOTARGET;
	Ent (cu_client).set (&qfields::flags, (float)((int)E(cu_client)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// cu_client.flags = cu_not(cu_client.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(E(cu_client)->flags, G->FL_ONGROUND_);
	Ent (cu_client).set (&qfields::flags, F(OFS_RETURN));
	// cu_client.view_ofs = cu_VEC_ORIGIN;
	Ent (cu_client).set (&qfields::view_ofs, G->VEC_ORIGIN_);
	// cu_client.velocity = cu_VEC_ORIGIN;
	Ent (cu_client).set (&qfields::velocity, G->VEC_ORIGIN_);
	// cu_client.angles = cu_client.v_angle = cu_client.mangle = cu_spot.mangle;
	v0 = E(cu_spot)->mangle;
	Ent (cu_client).set (&qfields::mangle, v0);
	Ent (cu_client).set (&qfields::v_angle, v0);
	Ent (cu_client).set (&qfields::angles, v0);
	// cu_client.fixangle = cu_TRUE;  // turn this way immediately
	Ent (cu_client).set (&qfields::fixangle, G->TRUE_);
	// cu_client.nextthink = time + 0.5;
	Ent (cu_client).set (&qfields::nextthink, G->time + 0.5f);
	// cu_client.takedamage = cu_DAMAGE_NO;
	Ent (cu_client).set (&qfields::takedamage, 0.0f);
	// cu_client.solid = cu_SOLID_NOT;
	Ent (cu_client).set (&qfields::solid, 0.0f);
	// cu_client.movetype = cu_MOVETYPE_NONE;
	Ent (cu_client).set (&qfields::movetype, 0.0f);
	// cu_client.goalentity = cu_spot;
	Ent (cu_client).set (&qfields::goalentity, Ent (cu_spot));
	// setorigin (cu_client, cu_spot.origin);
	QBUILTIN(qb::setorigin, cu_client, E(cu_spot)->origin);
	// cu_client.model = cu_string_null;
	Ent (cu_client).set (&qfields::model, G->cu_string_null);
	// cu_client.weaponmodel = cu_string_null;
	Ent (cu_client).set (&qfields::weaponmodel, G->cu_string_null);
	// cu_fog_setFromEnt(cu_client, cu_spot); // need to get fog from any camera we jump to
	qc::cu_fog_setFromEnt(cu_client, cu_spot);
	// }
}

// copper/cu_t_level.qc:303
void cu_move_player_to_next_intermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_player_to_next_intermission, 2);
	const Ent self = game::self ();
	int cu_spot;
	// cu_spot = cu_FindNextIntermission(self.goalentity);
	cu_spot = qc::cu_FindNextIntermission(QI(self->goalentity.bits ()));
	// cu_move_player_to_intermission(self,cu_spot);
	qc::cu_move_player_to_intermission(G->self.ofs (), cu_spot);
	// }
}

// copper/cu_t_level.qc:310
void cu_move_player_to_previous_intermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_player_to_previous_intermission, 2);
	const Ent self = game::self ();
	int cu_spot;
	// cu_spot = cu_FindPreviousIntermission(self.goalentity);
	cu_spot = qc::cu_FindPreviousIntermission(QI(self->goalentity.bits ()));
	// cu_move_player_to_intermission(self,cu_spot);
	qc::cu_move_player_to_intermission(G->self.ofs (), cu_spot);
	// }
}

// copper/cu_t_level.qc:317
void cu_move_players_to_intermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_players_to_intermission, 1);
	int cu_spot;
	// cu_spot = cu_FindIntermission();
	cu_spot = qc::cu_FindIntermission();
	// other = find (world, classname, "player");
	G->other = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
	// while (other != world)
	for (;;)
	{
		frame.loop (2);
		if (!(G->other != G->world)) break;
		// other.think = cu_player_run; // properly end all weapon firing states
		Ent (G->other).set (&qfields::think, G->cu_player_run);
		// other.nextthink = time;
		Ent (G->other).set (&qfields::nextthink, G->time);
		// cu_move_player_to_intermission(other,cu_spot);
		qc::cu_move_player_to_intermission(G->other.ofs (), cu_spot);
		// other.cu_lifetime_finished = time + 6;
		Ent (G->other).set (&qfields::cu_lifetime_finished, G->time + 6.0f);
		// other = find (other, classname, "player");
		G->other = Ent (QBUILTINI(qb::find, G->other, fld::classname, QSTR(53483, "player")));
	}
	// }
	// }
}

// copper/cu_t_level.qc:338
void cu_execute_changelevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_execute_changelevel, 3);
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
}

// copper/cu_t_level.qc:360
float cu_changelevel_check_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_changelevel_check_coop, 1);
	float cu_timelimit, cu_exited;
	int cu_pl;
	// if (!coop) return cu_TRUE;
	if (!QI(G->coop))
	{
		return G->TRUE_;
	}
	// float cu_timelimit = cvar("timelimit");
	cu_timelimit = QBUILTINF(qb::cvar, QSTR(51116, "timelimit"));
	// if (cu_timelimit <= 0) return cu_TRUE;
	if (cu_timelimit <= 0.0f)
	{
		return G->TRUE_;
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
		frame.loop (4);
		if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_pl == cu_activator || cu_pl.deadflag)
		if ((cu_pl == G->cu_activator.ofs ()) || E(cu_pl)->deadflag)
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
		return G->TRUE_;
	}
	// cu_activator.deadflag = cu_DEAD_SPECTATING; // never coming back
	Ent (G->cu_activator).set (&qfields::deadflag, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_move_player_to_intermission(cu_activator, cu_FindIntermission());
	I(OFS_RETURN) = qc::cu_FindIntermission();
	qc::cu_move_player_to_intermission(G->cu_activator.ofs (), QI(F(OFS_RETURN)));
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_t_level.qc:393
void cu_changelevel_do ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_changelevel_do, 3);
	const Ent self = game::self ();
	float t0;
	// if (coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// bprint (other.netname);
		QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
		// bprint (" exited the level\n");
		QBUILTIN(qb::bprint, QSTR(56531, " exited the level\n"));
	}
	// cu_nextmap = self.map;
	G->cu_nextmap = self->map;
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(self->message, G->cu_string_null)))
	{
		// cu_inter_text = self.message;
		G->cu_inter_text = self->message;
	}
	// if ( (self.spawnflags & 1) && (deathmatch == 0) )
	t0 = (float)((int)self->spawnflags & (int)1.0f);
	if (t0 && (G->deathmatch == 0.0f))
	{
		// cu_GotoNextMap();
		qc::cu_GotoNextMap();
		// return;
		return;
	}
	// if (cu_changelevel_check_coop())
	t0 = qc::cu_changelevel_check_coop() != 0.0f;
	if (QI(t0))
	{
		// self.think = cu_execute_changelevel;
		self.set (&qfields::think, G->cu_execute_changelevel);
		// self.touch = cu_SUB_Null;
		self.set (&qfields::touch, G->cu_SUB_Null);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
	}
	// }
}

// copper/cu_t_level.qc:424
void cu_changelevel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_changelevel_touch, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		return;
	}
	// if (self.cu_customflags & cu_CFL_LOCKED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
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
			qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 50000.0f, 0.0f);
			// return;
			return;
		}
		// cu_activator = other;
	}
	G->cu_activator = G->other;
	// cu_SUB_UseTargetsSilent();
	qc::cu_SUB_UseTargetsSilent();
	// cu_changelevel_do();
	qc::cu_changelevel_do();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_changelevel, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (!self.map)
	if (QCPP_SNOT(self->map))
	{
		// objerror ("trigger_changelevel doesn't have map");
		QBUILTIN(qb::objerror, QSTR(75954, "trigger_changelevel doesn't have map"));
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_changelevel_touch;
	self.set (&qfields::touch, G->cu_changelevel_touch);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_changelevel, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (!self.map)
	if (QCPP_SNOT(self->map))
	{
		// objerror ("target_changelevel doesn't have map");
		QBUILTIN(qb::objerror, QSTR(75955, "target_changelevel doesn't have map"));
	}
	// self.use = cu_changelevel_do;
	self.set (&qfields::use, G->cu_changelevel_do);
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_intermission, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.mangle == cu_VEC_ORIGIN)
	if (qveq(self->mangle, G->VEC_ORIGIN_))
	{
		// self.mangle = self.angles;
		self.set (&qfields::mangle, self->angles);
	}
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// }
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
