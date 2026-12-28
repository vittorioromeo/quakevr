// cu_t_level.cpp -- the game code of QuakeC's copper/cu_t_level.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_levelexit.h" // (VR_LevelExitFade)
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_t_level.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
constexpr int cu_SUB_Null = 21828;
constexpr int cu_player_run = 22185;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm as_the_corpse_of_the_monstrous {56508}; // "As the corpse of the monstrous entity\nChthon sinks back ..."
constexpr game::StrImm as_the_corpse_of_the_monstrous_2 {56509}; // "As the corpse of the monstrous entity\nChthon sinks back ..."
constexpr game::StrImm despite_the_awful_might_of_the {56515}; // "Despite the awful might of the Elder\nWorld, you have ach..."
constexpr game::StrImm exited_the_level_nl {56531}; // " exited the level\n"
constexpr game::StrImm fell_off_the_end_of_exitintermission {75951}; // "fell off the end of exitintermission\n"
constexpr game::StrImm findintermission_no_spot {56505}; // "FindIntermission: no spot"
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm level_will_end_in {75952}; // "Level will end in "
constexpr game::StrImm maps_e1m7_bsp {56507}; // "maps/e1m7.bsp"
constexpr game::StrImm maps_e2m6_bsp {56510}; // "maps/e2m6.bsp"
constexpr game::StrImm maps_e3m6_bsp {56512}; // "maps/e3m6.bsp"
constexpr game::StrImm maps_e4m7_bsp {56514}; // "maps/e4m7.bsp"
constexpr game::StrImm noexit {51095}; // "noexit"
constexpr game::StrImm now_you_have_all_four_runes {56525}; // "Now, you have all four Runes. You sense\ntremendous invis..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm registered {51097}; // "registered"
constexpr game::StrImm samelevel {51098}; // "samelevel"
constexpr game::StrImm seconds_nl {75953}; // " seconds\n"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm target_changelevel_doesn_t_have_map {75955}; // "target_changelevel doesn't have map"
constexpr game::StrImm testplayerstart {56504}; // "testplayerstart"
constexpr game::StrImm the_charred_viscera_of_diabolic_horrors {
    56513}; // "The charred viscera of diabolic horrors\nbubble viscously..."
constexpr game::StrImm the_rune_of_black_magic_throbs {56511}; // "The Rune of Black Magic throbs evilly in\nyour hand and w..."
constexpr game::StrImm timelimit {51116}; // "timelimit"
constexpr game::StrImm trigger_changelevel_doesn_t_have_map {75954}; // "trigger_changelevel doesn't have map"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_t_level.qc:14
void cu_GotoNextMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GotoNextMap);
	int cu_e = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_e)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		Ent (cu_e).set (&qfields::cu_clientdata, -1.0f);
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
	// if samelevel is set, stay on same level
	if (bi::cvar (qstr::samelevel) != 0.0f)
	{
		// name of current level
		bi::changelevel (G->mapname);
		return;
	}
	// global set to next level
	bi::changelevel (G->cu_nextmap);
}

// copper/cu_t_level.qc:32
void cu_ExitIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ExitIntermission);
	if (G->deathmatch != 0.0f)
	{
		qc::cu_GotoNextMap ();
		return;
	}
	if (!QI (G->cu_intermission))
	{
		return;
	}
	G->cu_intermission_exittime = G->time + 1.0f;
	G->cu_intermission = G->cu_intermission + 1.0f;
	if (G->cu_intermission == 2.0f)
	{
		qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
		qc::WriteByte (to::everyone (), 2.0f);
		qc::WriteByte (to::everyone (), 3.0f);
		if (QI (QCPP_SNE (G->cu_inter_text, G->cu_string_null)))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			qc::WriteString (to::everyone (), G->cu_inter_text);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e1m7_bsp))
		{
			if (!QI (bi::cvar (qstr::registered)))
			{
				qc::WriteByte (to::everyone (), qk::SVC_FINALE);
				// WriteString (cu_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
				qc::WriteString (to::everyone (), qstr::as_the_corpse_of_the_monstrous);
				return;
			}
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (cu_MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now
			qc::WriteString (to::everyone (), qstr::as_the_corpse_of_the_monstrous_2);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e2m6_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (cu_MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hel
			qc::WriteString (to::everyone (), qstr::the_rune_of_black_magic_throbs);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e3m6_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (cu_MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its
			qc::WriteString (to::everyone (), qstr::the_charred_viscera_of_diabolic_horrors);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e4m7_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (cu_MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyo
			qc::WriteString (to::everyone (), qstr::despite_the_awful_might_of_the);
			return;
		}
		qc::cu_GotoNextMap ();
	}
	if (G->cu_intermission == 3.0f)
	{
		if (!QI (bi::cvar (qstr::registered)))
		{
			qc::WriteByte (to::everyone (), qk::SVC_SELLSCREEN);
			return;
		}
		if ((float)((int)G->serverflags & (int)qk::cu_SVFL_ALLEPISODES) == qk::cu_SVFL_ALLEPISODES)
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString (cu_MSG_ALL, "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal ancient barriers. Shub-Niggurath\nhad hoped to
			qc::WriteString (to::everyone (), qstr::now_you_have_all_four_runes);
			return;
		}
		qc::cu_GotoNextMap ();
	}
	if (G->cu_intermission == 4.0f)
	{
		qc::cu_GotoNextMap ();
	}
	if (G->cu_intermission >= 5.0f)
	{
		qc::cu_GotoNextMap ();
		return;
	}
	bi::dprint (qstr::fell_off_the_end_of_exitintermission);
}

// copper/cu_t_level.qc:135
void cu_ClearItemEffects (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ClearItemEffects);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_RestoreItemEffects);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_LoopIntermissions);
	int cu_last = I (77394); // (read before written on a path: the VM's slot)
	int cu_spot = bi::find (G->world, fld::classname, qstr::info_intermission).ofs ();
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
		cu_spot = bi::find (Ent (cu_last), fld::classname, qstr::info_intermission).ofs ();
		Ent (cu_last).set (&qfields::enemy, Ent (cu_spot));
	}
	Ent (cu_last).set (&qfields::enemy, Ent (cu_first));
	Ent (cu_first).set (&qfields::cu_oldenemy, Ent (cu_last));
	return Ent (cu_first);
}

// copper/cu_t_level.qc:215
Ent cu_FindIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FindIntermission);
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
	cu_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	if (cu_spot)
	{
		return Ent (cu_spot);
	}
	cu_spot = bi::find (G->world, fld::classname, qstr::testplayerstart).ofs ();
	if (cu_spot)
	{
		t0 = (float)((int)E (cu_spot)->spawnflags & (int)1.0f);
	}
	if (QF (cu_spot) && t0)
	{
		return Ent (cu_spot);
	}
	bi::objerror (qstr::findintermission_no_spot);
	return G->world;
}

// copper/cu_t_level.qc:256
Ent cu_FindNextIntermission (Ent cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FindNextIntermission);
	if (!cu_start)
	{
		return G->world;
	}
	if (QI (QCPP_SNE (E (cu_start)->classname, qstr::info_intermission)))
	{
		return cu_start;
	}
	return E (cu_start)->enemy;
}

// copper/cu_t_level.qc:264
Ent cu_FindPreviousIntermission (Ent cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FindPreviousIntermission);
	if (!cu_start)
	{
		return G->world;
	}
	if (QI (QCPP_SNE (E (cu_start)->classname, qstr::info_intermission)))
	{
		return cu_start;
	}
	return E (cu_start)->cu_oldenemy;
}

// copper/cu_t_level.qc:274
void cu_move_player_to_intermission (Ent cu_client, Ent cu_spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_player_to_intermission);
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
	cu_client.set (&qfields::model, G->cu_string_null);
	cu_client.set (&qfields::weaponmodel, G->cu_string_null);
	// need to get fog from any camera we jump to
	qc::cu_fog_setFromEnt (cu_client, cu_spot);
}

// copper/cu_t_level.qc:303
void cu_move_player_to_next_intermission (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_player_to_next_intermission);
	int cu_spot = qc::cu_FindNextIntermission (self->goalentity).ofs ();
	qc::cu_move_player_to_intermission (self, Ent (cu_spot));
}

// copper/cu_t_level.qc:310
void cu_move_player_to_previous_intermission (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_player_to_previous_intermission);
	int cu_spot = qc::cu_FindPreviousIntermission (self->goalentity).ofs ();
	qc::cu_move_player_to_intermission (self, Ent (cu_spot));
}

// copper/cu_t_level.qc:317
void cu_move_players_to_intermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_move_players_to_intermission);
	int cu_spot = qc::cu_FindIntermission ().ofs ();
	G->other = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	while (frame.turn () && (G->other != G->world))
	{
		// properly end all weapon firing states
		G->other.set (&qfields::think, game::Fn (fnum::cu_player_run));
		G->other.set (&qfields::nextthink, G->time);
		qc::cu_move_player_to_intermission (G->other, Ent (cu_spot));
		G->other.set (&qfields::cu_lifetime_finished, G->time + 6.0f);
		G->other = Ent (bi::find (G->other, fld::classname, qstr::player).ofs ());
	}
}

// copper/cu_t_level.qc:338
void cu_execute_changelevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_execute_changelevel);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_changelevel_check_coop);
	if (!QI (G->coop))
	{
		return 1.0f;
	}
	float cu_timelimit = bi::cvar (qstr::timelimit);
	if (cu_timelimit <= 0.0f)
	{
		return 1.0f;
	}
	if (!QI (G->cu_gameover))
	{
		G->cu_gameover = 1.0f;
		G->cu_coop_time = G->time + cu_timelimit;
		bi::bprint (qstr::level_will_end_in);
		qc::cu_bprint_int (cu_timelimit);
		bi::bprint (qstr::seconds_nl);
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
void cu_changelevel_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_changelevel_do);
	if (G->coop || G->deathmatch)
	{
		game::bprint (E (G->other)->netname, qstr::exited_the_level_nl);
	}
	G->cu_nextmap = self->map;
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		G->cu_inter_text = self->message;
	}
	if ((float)((int)self->spawnflags & (int)1.0f) && (G->deathmatch == 0.0f))
	{
		qc::cu_GotoNextMap ();
		return;
	}
	if (qc::cu_changelevel_check_coop () != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::cu_execute_changelevel));
		self.set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
		self.set (&qfields::nextthink, G->time + VR_LevelExitFade ()); // (the view covered first)
	}
}

// copper/cu_t_level.qc:424
void cu_changelevel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_changelevel_touch);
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
		if ((bi::cvar (qstr::noexit) == 1.0f) || ((bi::cvar (qstr::noexit) == 2.0f) && QCPP_SNE (G->mapname, qstr::start)))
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_changelevel);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->map))
	{
		bi::objerror (qstr::trigger_changelevel_doesn_t_have_map);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_changelevel);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->map))
	{
		bi::objerror (qstr::target_changelevel_doesn_t_have_map);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_intermission);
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
