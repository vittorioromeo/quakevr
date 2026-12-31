// cu_t_level.cpp -- the game code of QuakeC's copper/cu_t_level.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_levelexit.h" // (VR_LevelExitFade)
#include "decls/base.h"
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_t_level.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_t_level.qc:14
void cu_GotoNextMap ()
{
	QCPP_FN (cu_GotoNextMap);
	int cu_e = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_e)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		Ent (cu_e).set (&qfields::cu_clientdata, -1.0f);
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
	// if samelevel is set, stay on same level
	if (bi::cvar (QS ("samelevel")) != 0.0f)
	{
		// name of current level
		bi::changelevel (G->mapname);
		return;
	}
	// global set to next level
	bi::changelevel (G->cu_nextmap);
}

// copper/cu_t_level.qc:135
void cu_ClearItemEffects (Ent cu_who)
{
	QCPP_FN (cu_ClearItemEffects);
	// cu_who.items = cu_not(cu_who.items, cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_SUIT | cu_IT_QUAD);
	cu_who.set (&qfields::items, qc::cu_not (E (cu_who)->items, 7864320.0f));
	cu_who.set (&qfields::effects, 0.0f);
	if (E (cu_who)->cu_radsuit_finished > G->time)
	{
		cu_who.set (&qfields::cu_radsuit_finished, E (cu_who)->cu_radsuit_finished - G->time);
	}
	if (E (cu_who)->cu_invincible_finished > G->time)
	{
		cu_who.set (&qfields::cu_invincible_finished, E (cu_who)->cu_invincible_finished - G->time);
	}
	if (E (cu_who)->cu_invisible_finished > G->time)
	{
		cu_who.set (&qfields::cu_invisible_finished, E (cu_who)->cu_invisible_finished - G->time);
	}
	if (E (cu_who)->cu_super_damage_finished > G->time)
	{
		cu_who.set (&qfields::cu_super_damage_finished, E (cu_who)->cu_super_damage_finished - G->time);
	}
}

// copper/cu_t_level.qc:163
void cu_RestoreItemEffects (Ent cu_who)
{
	QCPP_FN (cu_RestoreItemEffects);
	if (E (cu_who)->cu_radsuit_finished > 0.0f)
	{
		cu_who.set (&qfields::cu_radsuit_finished, E (cu_who)->cu_radsuit_finished + G->time);
		cu_who.set (&qfields::items, E (cu_who)->items + qk::IT_SUIT);
	}
	if (E (cu_who)->cu_invincible_finished > 0.0f)
	{
		cu_who.set (&qfields::cu_invincible_finished, E (cu_who)->cu_invincible_finished + G->time);
		cu_who.set (&qfields::items, E (cu_who)->items + qk::IT_INVULNERABILITY);
	}
	if (E (cu_who)->cu_invisible_finished > 0.0f)
	{
		cu_who.set (&qfields::cu_invisible_finished, E (cu_who)->cu_invisible_finished + G->time);
		cu_who.set (&qfields::items, E (cu_who)->items + qk::IT_INVISIBILITY);
	}
	if (E (cu_who)->cu_super_damage_finished > 0.0f)
	{
		cu_who.set (&qfields::cu_super_damage_finished, E (cu_who)->cu_super_damage_finished + G->time);
		cu_who.set (&qfields::items, E (cu_who)->items + qk::IT_QUAD);
	}
}

// copper/cu_t_level.qc:188
Ent cu_LoopIntermissions ()
{
	QCPP_FN (cu_LoopIntermissions);
	int cu_last = I (77394); // (read before written on a path: the VM's slot)
	int cu_spot = bi::find (G->world, fld::classname, QS ("info_intermission")).ofs ();
	if (!cu_spot)
	{
		return G->world;
	}
	if (E (cu_spot)->enemy)
	{
		return Ent (cu_spot);
	}
	int cu_first = cu_spot;
	while (frame.turn () && cu_spot)
	{
		Ent (cu_spot).set (&qfields::cu_oldenemy, Ent (cu_last));
		cu_last = cu_spot;
		cu_spot = bi::find (Ent (cu_last), fld::classname, QS ("info_intermission")).ofs ();
		Ent (cu_last).set (&qfields::enemy, Ent (cu_spot));
	}
	Ent (cu_last).set (&qfields::enemy, Ent (cu_first));
	Ent (cu_first).set (&qfields::cu_oldenemy, Ent (cu_last));
	return Ent (cu_first);
}

// copper/cu_t_level.qc:215
Ent cu_FindIntermission ()
{
	QCPP_FN (cu_FindIntermission);
	float cu_cyc = F (77397); // (read before written on a path: the VM's slot)
	float t0 = F (87861); // (read before written on a path: the VM's slot)
	int cu_spot, cu_spot2;
	cu_spot = qc::cu_LoopIntermissions ().ofs ();
	if (cu_spot)
	{
		cu_spot2 = cu_spot;
	s804609:
		frame.loop ();
		if (cu_cyc < 100.0f)
		{
			// SPAWN_FIRST
			if ((float)((int)E (cu_spot2)->spawnflags & (int)1.0f) != 0.0f)
			{
				return Ent (cu_spot2);
			}
			cu_cyc = cu_cyc + 1.0f;
			cu_spot2 = E (cu_spot2)->enemy.ofs ();
			if (!(cu_spot2 == cu_spot))
				goto s804609;
		}
		cu_cyc = qbi::ceil (qbi::random () * cu_cyc);
		cu_spot2 = cu_spot;
		for (;;)
		{
			frame.loop ();
			if (!(cu_cyc != 0.0f))
				break;
			cu_spot2 = E (cu_spot2)->enemy.ofs ();
			cu_cyc = cu_cyc - 1.0f;
		}
		return Ent (cu_spot2);
	}
	cu_spot = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
	if (cu_spot)
	{
		return Ent (cu_spot);
	}
	cu_spot = bi::find (G->world, fld::classname, QS ("testplayerstart")).ofs ();
	if (cu_spot)
	{
		t0 = (float)((int)E (cu_spot)->spawnflags & (int)1.0f);
	}
	if (QF (cu_spot) && t0)
	{
		return Ent (cu_spot);
	}
	bi::objerror (QS ("FindIntermission: no spot"));
	return G->world;
}

// copper/cu_t_level.qc:274
void cu_move_player_to_intermission (Ent cu_client, Ent cu_spot)
{
	QCPP_FN (cu_move_player_to_intermission);
	// remove powerups to clear glows/tints
	qc::cu_ClearItemEffects (cu_client);
	cu_client.set (&qfields::flags, (float)((int)E (cu_client)->flags | (int)qk::FL_NOTARGET));
	cu_client.set (&qfields::flags, qc::cu_not (E (cu_client)->flags, qk::FL_ONGROUND));
	cu_client.set (&qfields::view_ofs, qk::VEC_ORIGIN);
	cu_client.set (&qfields::velocity, qk::VEC_ORIGIN);
	glm::vec3 v0 = E (cu_spot)->mangle;
	cu_client.set (&qfields::mangle, v0);
	cu_client.set (&qfields::v_angle, v0);
	cu_client.set (&qfields::angles, v0);
	// turn this way immediately
	cu_client.set (&qfields::fixangle, 1.0f);
	cu_client.set (&qfields::nextthink, G->time + 0.5f);
	cu_client.set (&qfields::takedamage, qk::DAMAGE_NO);
	cu_client.set (&qfields::solid, qk::SOLID_NOT);
	cu_client.set (&qfields::movetype, qk::MOVETYPE_NONE);
	cu_client.set (&qfields::goalentity, cu_spot);
	bi::setorigin (cu_client, E (cu_spot)->origin);
	cu_client.set (&qfields::model, game::Str {});
	cu_client.set (&qfields::modelindex, 0.0f); // QVR: (as our intermissions)
	cu_client.set (&qfields::weaponmodel, game::Str {});
	// need to get fog from any camera we jump to
	qc::cu_fog_setFromEnt (cu_client, cu_spot);
}

// copper/cu_t_level.qc:317
void cu_move_players_to_intermission ()
{
	QCPP_FN (cu_move_players_to_intermission);
	int cu_spot = qc::cu_FindIntermission ().ofs ();
	G->other = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
	while (frame.turn () && (G->other != G->world))
	{
		// QVR: (our player, our weapons: none of Copper's firing states to end)
		qc::cu_move_player_to_intermission (G->other, Ent (cu_spot));
		G->other.set (&qfields::cu_lifetime_finished, G->time + 6.0f);
		G->other = Ent (bi::find (G->other, fld::classname, QS ("player")).ofs ());
	}
}

// copper/cu_t_level.qc:338
void cu_execute_changelevel ()
{
	QCPP_FN (cu_execute_changelevel);
	G->cu_intermission = 1.0f;
	if (G->deathmatch != 0.0f)
	{
		G->cu_intermission_exittime = G->time + 5.0f;
	}
	else
	{
		G->cu_intermission_exittime = G->time + 2.0f;
	}
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	qc::WriteByte (to::everyone (), 3.0f);
	qc::WriteByte (to::everyone (), 3.0f);
	qc::cu_move_players_to_intermission ();
	qc::WriteByte (to::everyone (), qk::SVC_INTERMISSION);
}

// copper/cu_t_level.qc:360
float cu_changelevel_check_coop ()
{
	QCPP_FN (cu_changelevel_check_coop);
	if (!QI (G->coop))
	{
		return 1.0f;
	}
	float cu_timelimit = bi::cvar (QS ("timelimit"));
	if (cu_timelimit <= 0.0f)
	{
		return 1.0f;
	}
	if (!QI (G->cu_gameover))
	{
		G->cu_gameover = 1.0f;
		G->cu_coop_time = G->time + cu_timelimit;
		bi::bprint (QS ("Level will end in "));
		qc::cu_bprint_int (cu_timelimit);
		bi::bprint (QS (" seconds\n"));
	}
	// player1
	int cu_pl = bi::nextent (G->world).ofs ();
	float cu_exited = 0.0f;
	while (frame.turn () && ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if ((cu_pl == G->cu_activator.ofs ()) || E (cu_pl)->deadflag)
		{
			cu_exited = cu_exited + 1.0f;
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	if (cu_exited == G->cu_clients)
	{
		return 1.0f;
	}
	// never coming back
	G->cu_activator.set (&qfields::deadflag, qk::cu_DEAD_SPECTATING);
	int t90 = qc::cu_FindIntermission ().ofs ();
	qc::cu_move_player_to_intermission (G->cu_activator, Ent (t90));
	return 0.0f;
}

// copper/cu_t_level.qc:393
// QVR: our player's level change (client.cpp), as our trigger_changelevel's: Copper's own left our player, who knows
// nothing of its intermission, in it for good.
void cu_changelevel_do (Ent self)
{
	QCPP_FN (cu_changelevel_do);
	if (G->coop || G->deathmatch)
	{
		game::bprint (E (G->cu_activator)->netname, QS (" exited the level\n"));
	}
	G->nextmap = self->map;
	G->MG_intermissiontext = self->message;
	if ((float)((int)self->spawnflags & (int)1.0f) && (G->deathmatch == 0.0f))
	{
		qc::GotoNextMap ();
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::execute_changelevel));
	self.set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
	self.set (&qfields::nextthink, G->time + VR_LevelExitFade ()); // (the view covered first)
}

// copper/cu_t_level.qc:424
void cu_changelevel_touch ()
{
	QCPP_FN (cu_changelevel_touch);
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if ((float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LOCKED) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		if ((bi::cvar (QS ("noexit")) == 1.0f) ||
		    ((bi::cvar (QS ("noexit")) == 2.0f) && QCPP_SNE (G->mapname, QS ("start"))))
		{
			qc::cu_T_Damage (G->other, G->self, G->self, 50000.0f, 0.0f);
			return;
		}
	}
	G->cu_activator = G->other;
	qc::cu_SUB_UseTargetsSilent ();
	qc::cu_changelevel_do (game::self ());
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
void cu_trigger_changelevel (Ent self)
{
	QCPP_FN (cu_trigger_changelevel);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->map))
	{
		bi::objerror (QS ("trigger_changelevel doesn't have map"));
	}
	qc::cu_InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_changelevel_touch));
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
void cu_target_changelevel (Ent self)
{
	QCPP_FN (cu_target_changelevel);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->map))
	{
		bi::objerror (QS ("target_changelevel doesn't have map"));
	}
	self.set (&qfields::use, game::Fn (fnum::cu_changelevel_do));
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
void cu_info_intermission (Ent self)
{
	QCPP_FN (cu_info_intermission);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (qveq (self->mangle, qk::VEC_ORIGIN))
	{
		self.set (&qfields::mangle, self->angles);
	}
	qc::cu_fog_fixKeys (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
