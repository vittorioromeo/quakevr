// cu_m_oldone.cpp -- the game code of QuakeC's copper/cu_m_oldone.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_m_oldone.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_t.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_oldone.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "../vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int angles_y = 20;
constexpr int model = 29;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_old_idle1 = 24402;
constexpr int cu_old_idle2 = 24403;
constexpr int cu_old_idle3 = 24404;
constexpr int cu_old_idle4 = 24405;
constexpr int cu_old_idle5 = 24406;
constexpr int cu_old_idle6 = 24407;
constexpr int cu_old_idle7 = 24408;
constexpr int cu_old_idle8 = 24409;
constexpr int cu_old_idle9 = 24410;
constexpr int cu_old_idle10 = 24411;
constexpr int cu_old_idle11 = 24412;
constexpr int cu_old_idle12 = 24413;
constexpr int cu_old_idle13 = 24414;
constexpr int cu_old_idle14 = 24415;
constexpr int cu_old_idle15 = 24416;
constexpr int cu_old_idle16 = 24417;
constexpr int cu_old_idle17 = 24418;
constexpr int cu_old_idle18 = 24419;
constexpr int cu_old_idle19 = 24420;
constexpr int cu_old_idle20 = 24421;
constexpr int cu_old_idle21 = 24422;
constexpr int cu_old_idle22 = 24423;
constexpr int cu_old_idle23 = 24424;
constexpr int cu_old_idle24 = 24425;
constexpr int cu_old_idle25 = 24426;
constexpr int cu_old_idle26 = 24427;
constexpr int cu_old_idle27 = 24428;
constexpr int cu_old_idle28 = 24429;
constexpr int cu_old_idle29 = 24430;
constexpr int cu_old_idle30 = 24431;
constexpr int cu_old_idle31 = 24432;
constexpr int cu_old_idle32 = 24433;
constexpr int cu_old_idle33 = 24434;
constexpr int cu_old_idle34 = 24435;
constexpr int cu_old_idle35 = 24436;
constexpr int cu_old_idle36 = 24437;
constexpr int cu_old_idle37 = 24438;
constexpr int cu_old_idle38 = 24439;
constexpr int cu_old_idle39 = 24440;
constexpr int cu_old_idle40 = 24441;
constexpr int cu_old_idle41 = 24442;
constexpr int cu_old_idle42 = 24443;
constexpr int cu_old_idle43 = 24444;
constexpr int cu_old_idle44 = 24445;
constexpr int cu_old_idle45 = 24446;
constexpr int cu_old_idle46 = 24447;
constexpr int cu_old_thrash1 = 24448;
constexpr int cu_old_thrash2 = 24449;
constexpr int cu_old_thrash3 = 24450;
constexpr int cu_old_thrash4 = 24451;
constexpr int cu_old_thrash5 = 24452;
constexpr int cu_old_thrash6 = 24453;
constexpr int cu_old_thrash7 = 24454;
constexpr int cu_old_thrash8 = 24455;
constexpr int cu_old_thrash9 = 24456;
constexpr int cu_old_thrash10 = 24457;
constexpr int cu_old_thrash11 = 24458;
constexpr int cu_old_thrash12 = 24459;
constexpr int cu_old_thrash13 = 24460;
constexpr int cu_old_thrash14 = 24461;
constexpr int cu_old_thrash15 = 24462;
constexpr int cu_old_thrash16 = 24463;
constexpr int cu_old_thrash17 = 24464;
constexpr int cu_old_thrash18 = 24465;
constexpr int cu_old_thrash19 = 24466;
constexpr int cu_old_thrash20 = 24467;
constexpr int cu_shub_set_viewpoints = 24468;
constexpr int cu_shub_dudecycle = 24469;
constexpr int cu_shub_finale_1 = 24470;
constexpr int cu_shub_finale_2 = 24471;
constexpr int cu_shub_finale_3 = 24472;
constexpr int cu_shub_finale_4 = 24473;
constexpr int cu_shub_axefinale_1 = 24474;
constexpr int cu_shub_gibnearby = 24475;
constexpr int cu_shub_die = 24476;
constexpr int cu_shub_use = 24477;
constexpr int cu_shub_pain = 24478;
constexpr int cu_monster_oldone = 24479;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm became_one_with_shub_niggurath {76139}; // "became one with Shub-Niggurath"
constexpr game::StrImm boss {61606}; // "boss"
constexpr game::StrImm boss2_death_wav {62008}; // "boss2/death.wav"
constexpr game::StrImm boss2_idle_wav {62021}; // "boss2/idle.wav"
constexpr game::StrImm boss2_pop2_wav {62010}; // "boss2/pop2.wav"
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm congratulations_and_well_done_you_have {
    76140}; // "Congratulations, and well done! You have\nbeaten the hide..."
constexpr game::StrImm e {55411}; // "e"
constexpr game::StrImm f {55412}; // "f"
constexpr game::StrImm g {55413}; // "g"
constexpr game::StrImm h {55414}; // "h"
constexpr game::StrImm i {55415}; // "i"
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm j {55416}; // "j"
constexpr game::StrImm k {55417}; // "k"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_teleporttrain {62003}; // "misc_teleporttrain"
constexpr game::StrImm no_info_intermission {62002}; // "no info_intermission"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_oldone_mdl {62020}; // "progs/oldone.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm start {54065}; // "start"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_oldone.qc:75
static void cu_old_thrash1_act (Ent)
{
	QCPP_VM ();
	// void() cu_old_thrash1 =[ $shake1,  cu_old_thrash2 ] {lightstyle(0, "m");
	bi::lightstyle (0.0f, qstr::m);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::boss2_death_wav, 1.0f, qk::ATTN_NONE);
	qc::cu_screenshake_oneshot (0.200000003f, 0.800000012f, 0.800000012f, 1.5f);
}

// copper/cu_m_oldone.qc:96
static void cu_old_thrash18_act (Ent self)
{
	QCPP_VM ();
	// void() cu_old_thrash18 =[ $shake18, cu_old_thrash19 ] {lightstyle(0, "j");
	bi::lightstyle (0.0f, qstr::j);
	qc::sound (self, qk::CHAN_VOICE, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
	if (!(float)((int)self->spawnflags & (int)1.0f) && (self->health <= 0.0f))
	{
		if (self->cu_strength > 0.0f)
		{
			self.set (&qfields::cu_strength, self->cu_strength - 1.0f);
			self.set (&qfields::think, game::Fn (fnum::cu_old_thrash1));
		}
		return;
	}
	if (self->cu_strength > 0.0f)
	{
		bi::lightstyle (0.0f, qstr::m);
		self.set (&qfields::think, game::Fn (fnum::cu_old_idle1));
		return;
	}
}

// copper/cu_m_oldone.qc:126
void cu_shub_set_viewpoints (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_set_viewpoints);
	// no exit yet
	G->cu_intermission_exittime = G->time + qk::cu_A_SHITLOAD;
	G->cu_intermission = 1.0f;
	int cu_pos = bi::find (G->world, fld::classname, qstr::info_intermission).ofs ();
	if (!cu_pos)
	{
		cu_pos = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	}
	if (!cu_pos)
	{
		bi::error (qstr::no_info_intermission);
	}
	self.set (&qfields::cu_buddy, Ent (cu_pos));
	int cu_pl = bi::find (G->world, fld::classname, qstr::misc_teleporttrain).ofs ();
	if (cu_pl)
	{
		bi::remove (Ent (cu_pl));
	}
	qc::WriteByte (to::everyone (), qk::SVC_FINALE);
	qc::WriteString (to::everyone (), G->cu_string_null);
	qc::cu_move_players_to_intermission ();
}

// copper/cu_m_oldone.qc:149
void cu_shub_dudecycle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_dudecycle);
	self.set (&qfields::frame, self->frame + 1.0f);
	if (G->cu_skill > 2.0f)
	{
		if (self->frame > 28.0f)
		{
			self.set (&qfields::frame, 17.0f);
		}
	}
	else if (self->frame > 16.0f)
	{
		self.set (&qfields::frame, 12.0f);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// copper/cu_m_oldone.qc:163
void cu_shub_finale_1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_1);
	qc::cu_shub_set_viewpoints (self);
	int cu_timer = bi::spawn ().ofs ();
	Ent (cu_timer).set (&qfields::nextthink, G->time + 1.0f);
	Ent (cu_timer).set (&qfields::think, game::Fn (fnum::cu_shub_finale_2));
	Ent (cu_timer).set (&qfields::enemy, self);
}

// copper/cu_m_oldone.qc:176
void cu_shub_finale_2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_2);
	bi::makevectors (self->angles);
	glm::vec3 cu_o = self->origin + (100.0f * G->v_forward);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteCoord (to::everyoneLossy (), cu_o.x);
	qc::WriteCoord (to::everyoneLossy (), cu_o.y);
	qc::WriteCoord (to::everyoneLossy (), cu_o.z);
	qc::sound (self->enemy, qk::CHAN_VOICE, qstr::misc_r_tele1_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::nextthink, G->time + 2.0f);
	self.set (&qfields::think, game::Fn (fnum::cu_shub_finale_3));
}

// copper/cu_m_oldone.qc:196
void cu_shub_finale_3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_3);
	self->enemy.set (&qfields::cu_strength, 2.0f);
	self->enemy.set (&qfields::think, game::Fn (fnum::cu_old_thrash1));
}

// copper/cu_m_oldone.qc:203
void cu_shub_finale_4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_4);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::boss2_pop2_wav, 1.0f, qk::ATTN_NONE);
	glm::vec3 cu_org = E (G->self)->origin;
	float z = 16.0f;
	while (frame.turn () && (z <= 144.0f))
	{
		float x = -64.0f;
		while (frame.turn () && (x <= 64.0f))
		{
			float y = -64.0f;
			while (frame.turn () && (y <= 64.0f))
			{
				QSETF (G->self, fld::origin_x, 826880, cu_org.x + x);
				QSETF (G->self, fld::origin_y, 826883, cu_org.y + y);
				QSETF (G->self, fld::origin_z, 826886, cu_org.z + z);
				float cu_r = qbi::random ();
				if (cu_r < 0.300000012f)
				{
					qc::cu_ThrowGib (game::self (),
					                 qstr::progs_gib1_mdl,
					                 qc::cu_GibVelocityForHealth (-150.0f - (qbi::random () * 180.0f)));
				}
				else if (cu_r < 0.600000024f)
				{
					qc::cu_ThrowGib (game::self (),
					                 qstr::progs_gib2_mdl,
					                 qc::cu_GibVelocityForHealth (-150.0f - (qbi::random () * 180.0f)));
				}
				else
				{
					qc::cu_ThrowGib (game::self (),
					                 qstr::progs_gib3_mdl,
					                 qc::cu_GibVelocityForHealth (-150.0f - (qbi::random () * 180.0f)));
				}
				y = y + 32.0f;
			}
			x = x + 32.0f;
		}
		z = z + 96.0f;
	}
	bi::lightstyle (0.0f, qstr::m);
	QSETV3 (G->self, fld::origin_x, 826926, cu_org);
	qc::cu_killed_monster ();
	G->cu_activator = E (G->self)->enemy;
	qc::cu_monster_death_use ();
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)1.0f)))
	{
		if (E (G->self)->health >= 0.0f)
		{
			qc::cu_shub_set_viewpoints (game::self ());
		}
		bi::makevectors (E (G->self)->angles);
		int cu_n = bi::spawn ().ofs ();
		bi::setmodel (Ent (cu_n), qstr::progs_player_mdl);
		Ent (cu_n).set (&qfields::angles, E (G->self)->angles);
		bi::setorigin (Ent (cu_n), E (G->self)->origin + (G->v_forward * 128.0f));
		// axe on nightmare because you are very badass
		if (G->cu_skill > 2.0f)
		{
			QSETF (cu_n, fld::angles_y, 826958, E (cu_n)->angles.y - 35.0f);
			Ent (cu_n).set (&qfields::frame, 17.0f + qbi::floor (qbi::random () * 9.89999962f));
		}
		else
		{
			QSETF (cu_n, fld::angles_y, 826969, E (cu_n)->angles.y + 25.0f);
			Ent (cu_n).set (&qfields::frame, 12.0f + qbi::floor (qbi::random () * 2.9000001f));
		}
		Ent (cu_n).set (&qfields::think, game::Fn (fnum::cu_shub_dudecycle));
		Ent (cu_n).set (&qfields::nextthink, G->time + 0.100000001f);
		qc::cu_shub_gibnearby ();
		qc::cu_Cheat_Genocide ();
		G->cu_nextmap = E (G->self)->map;
		G->cu_intermission_exittime = G->time + 3.0f;
		G->cu_intermission = 2.0f;
		// clear all the runes and stuff
		G->serverflags = 0.0f;
		qc::WriteByte (to::everyone (), qk::SVC_FINALE);
		qc::WriteString (to::everyone (), game::Str (QI (E (G->self)->noise4.bits ())));
		qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
		qc::WriteByte (to::everyone (), 2.0f);
		qc::WriteByte (to::everyone (), 2.0f);
	}
	bi::remove (G->self);
}

// copper/cu_m_oldone.qc:334
void cu_shub_axefinale_1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_axefinale_1);
	qc::cu_shub_set_viewpoints (game::self ());
	qc::cu_shub_finale_4 ();
}

// copper/cu_m_oldone.qc:344
void cu_shub_gibnearby ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_gibnearby);
	// (Copper's own walk of the shared chain: one that blows up in it cuts the rest off, as in Copper)
	SharedChain inRange (E (G->self)->origin, 272.0f);
	int cu_head = inRange.next ();
	while (frame.turn () && cu_head)
	{
		if ((float)((int)E (cu_head)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			qc::cu_monster_kill (Ent (cu_head));
		}
		cu_head = inRange.next ();
	}
	SharedChain packs (qc::cu_findradiusplus (E (G->self)->origin, 272.0f, fld::model, qstr::progs_backpack_mdl));
	cu_head = packs.next ();
	while (frame.turn () && cu_head)
	{
		bi::remove (Ent (cu_head));
		cu_head = packs.next ();
	}
}

// copper/cu_m_oldone.qc:366
void cu_shub_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_die);
	game::self ().set (&qfields::deadflag, qk::DEAD_DYING);
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		qc::cu_shub_finale_4 ();
		return;
	}
	qc::cu_shub_finale_1 (game::self ());
}

// copper/cu_m_oldone.qc:377
void cu_shub_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_use);
	const Ent self = game::self ();
	self.set (&qfields::cu_strength, self->cu_strength - 1.0f);
	self.set (&qfields::enemy, G->cu_activator);
	game::playFrame (game::Fn (fnum::cu_old_thrash1));
}

// copper/cu_m_oldone.qc:384
void cu_shub_pain (Ent, float cu_damage)
{
	const FnFrame frame (fnum::cu_shub_pain);
	const Ent self = game::self ();
	if (self->deadflag != 0.0f)
	{
		return;
	}
	if (cu_damage >= 10000.0f)
	{
		qc::cu_shub_use ();
	}
	if (self->health > 0.0f)
	{
		// stay dead
		self.set (&qfields::health, 49999.0f);
	}
}

/*cu:QUAKED monster_oldone (1 0 0) (-128 -128 -24) (128 128 256) NO_EXIT
shubby

explodes in gibs on death. can be killed by traditional telefrag or in several new ways:
- being triggered "strength" times
- being damaged for more than 10000 hp "strength" times
both of the above cause one thrashy roary anim that flickers the lights and causes a screenshake.

death will trigger the finale cutscene, unless NO_EXIT is checked, in which case Shub will just die like any other monster.

Keyvalues:
"strength" number of hits to take before exploding, defaults to 3
"map" level to exit to, defaults to the start map
"message" intermission text to show
*/
// copper/cu_m_oldone.qc:433
void cu_monster_oldone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_oldone);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	qc::cu_precache_model2_safe (self, qstr::progs_oldone_mdl);
	qc::cu_precache_sound2_safe (qstr::boss2_death_wav);
	qc::cu_precache_sound2_safe (qstr::boss2_idle_wav);
	qc::cu_precache_sound2_safe (qstr::boss2_sight_wav);
	qc::cu_precache_sound2_safe (qstr::boss2_pop2_wav);
	qc::cu_precache_sound_safe (qstr::misc_null_wav);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::cu_type, qstr::boss);
	bi::setmodel (self, qstr::progs_oldone_mdl);
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	if (!QI (self->cu_strength))
	{
		self.set (&qfields::cu_strength, 3.0f);
	}
	if (QCPP_SNOT (self->map))
	{
		self.set (&qfields::map, qstr::start);
	}
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		self.set (&qfields::deathtype, qstr::became_one_with_shub_niggurath);
	}
	// kill by telefrag
	self.set (&qfields::health, 49999.0f);
	self.set (&qfields::think, game::Fn (fnum::cu_old_idle1));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::cu_th_pain, game::Fn (fnum::cu_shub_pain));
	self.set (&qfields::cu_th_die, game::Fn (fnum::cu_shub_die));
	self.set (&qfields::use, game::Fn (fnum::cu_shub_use));
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		self.set (&qfields::noise4, self->message);
		self.set (&qfields::message, G->cu_string_null);
		// self.noise4 = "Congratulations, and well done! You have\nbeaten the hideous Shub-Niggurath and\nher hundreds of ugly changelings and\nmonsters. You have proven
	}
	else
	{
		self.set (&qfields::noise4, qstr::congratulations_and_well_done_you_have);
	}
	G->total_monsters = G->total_monsters + 1.0f;
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_oldone[] = {
	// copper/cu_m_oldone.qc:28
	{fnum::cu_old_idle1, 0, fnum::cu_old_idle2}, // $old1
	{fnum::cu_old_idle2, 1, fnum::cu_old_idle3}, // $old2
	{fnum::cu_old_idle3, 2, fnum::cu_old_idle4}, // $old3
	{fnum::cu_old_idle4, 3, fnum::cu_old_idle5}, // $old4
	{fnum::cu_old_idle5, 4, fnum::cu_old_idle6}, // $old5
	{fnum::cu_old_idle6, 5, fnum::cu_old_idle7}, // $old6
	{fnum::cu_old_idle7, 6, fnum::cu_old_idle8}, // $old7
	{fnum::cu_old_idle8, 7, fnum::cu_old_idle9}, // $old8
	{fnum::cu_old_idle9, 8, fnum::cu_old_idle10}, // $old9
	{fnum::cu_old_idle10, 9, fnum::cu_old_idle11}, // $old10
	{fnum::cu_old_idle11, 10, fnum::cu_old_idle12}, // $old11
	{fnum::cu_old_idle12, 11, fnum::cu_old_idle13}, // $old12
	{fnum::cu_old_idle13, 12, fnum::cu_old_idle14}, // $old13
	{fnum::cu_old_idle14, 13, fnum::cu_old_idle15}, // $old14
	{fnum::cu_old_idle15, 14, fnum::cu_old_idle16}, // $old15
	{fnum::cu_old_idle16, 15, fnum::cu_old_idle17}, // $old16
	{fnum::cu_old_idle17, 16, fnum::cu_old_idle18}, // $old17
	{fnum::cu_old_idle18, 17, fnum::cu_old_idle19}, // $old18
	{fnum::cu_old_idle19, 18, fnum::cu_old_idle20}, // $old19
	{fnum::cu_old_idle20, 19, fnum::cu_old_idle21}, // $old20
	{fnum::cu_old_idle21, 20, fnum::cu_old_idle22}, // $old21
	{fnum::cu_old_idle22, 21, fnum::cu_old_idle23}, // $old22
	{fnum::cu_old_idle23, 22, fnum::cu_old_idle24}, // $old23
	{fnum::cu_old_idle24, 23, fnum::cu_old_idle25}, // $old24
	{fnum::cu_old_idle25, 24, fnum::cu_old_idle26}, // $old25
	{fnum::cu_old_idle26, 25, fnum::cu_old_idle27}, // $old26
	{fnum::cu_old_idle27, 26, fnum::cu_old_idle28}, // $old27
	{fnum::cu_old_idle28, 27, fnum::cu_old_idle29}, // $old28
	{fnum::cu_old_idle29, 28, fnum::cu_old_idle30}, // $old29
	{fnum::cu_old_idle30, 29, fnum::cu_old_idle31}, // $old30
	{fnum::cu_old_idle31, 30, fnum::cu_old_idle32}, // $old31
	{fnum::cu_old_idle32, 31, fnum::cu_old_idle33}, // $old32
	{fnum::cu_old_idle33, 32, fnum::cu_old_idle34}, // $old33
	{fnum::cu_old_idle34, 33, fnum::cu_old_idle35}, // $old34
	{fnum::cu_old_idle35, 34, fnum::cu_old_idle36}, // $old35
	{fnum::cu_old_idle36, 35, fnum::cu_old_idle37}, // $old36
	{fnum::cu_old_idle37, 36, fnum::cu_old_idle38}, // $old37
	{fnum::cu_old_idle38, 37, fnum::cu_old_idle39}, // $old38
	{fnum::cu_old_idle39, 38, fnum::cu_old_idle40}, // $old39
	{fnum::cu_old_idle40, 39, fnum::cu_old_idle41}, // $old40
	{fnum::cu_old_idle41, 40, fnum::cu_old_idle42}, // $old41
	{fnum::cu_old_idle42, 41, fnum::cu_old_idle43}, // $old42
	{fnum::cu_old_idle43, 42, fnum::cu_old_idle44}, // $old43
	{fnum::cu_old_idle44, 43, fnum::cu_old_idle45}, // $old44
	{fnum::cu_old_idle45, 44, fnum::cu_old_idle46}, // $old45
	{fnum::cu_old_idle46, 45, fnum::cu_old_idle1}, // $old46

	// copper/cu_m_oldone.qc:75
	{fnum::cu_old_thrash1, 46, fnum::cu_old_thrash2, cu_old_thrash1_act}, // $shake1
	{fnum::cu_old_thrash2, 47, fnum::cu_old_thrash3, [] (Ent) { bi::lightstyle (0.0f, qstr::k); }}, // $shake2
	{fnum::cu_old_thrash3, 48, fnum::cu_old_thrash4, [] (Ent) { bi::lightstyle (0.0f, qstr::j); }}, // $shake3
	{fnum::cu_old_thrash4, 49, fnum::cu_old_thrash5, [] (Ent) { bi::lightstyle (0.0f, qstr::h); }}, // $shake4
	{fnum::cu_old_thrash5, 50, fnum::cu_old_thrash6, [] (Ent) { bi::lightstyle (0.0f, qstr::g); }}, // $shake5
	{fnum::cu_old_thrash6, 51, fnum::cu_old_thrash7, [] (Ent) { bi::lightstyle (0.0f, qstr::e); }}, // $shake6
	{fnum::cu_old_thrash7, 52, fnum::cu_old_thrash8, [] (Ent) { bi::lightstyle (0.0f, qstr::c); }}, // $shake7
	{fnum::cu_old_thrash8, 53, fnum::cu_old_thrash9, [] (Ent) { bi::lightstyle (0.0f, qstr::a); }}, // $shake8
	{fnum::cu_old_thrash9, 54, fnum::cu_old_thrash10, [] (Ent) { bi::lightstyle (0.0f, qstr::b); }}, // $shake9
	{fnum::cu_old_thrash10, 55, fnum::cu_old_thrash11, [] (Ent) { bi::lightstyle (0.0f, qstr::e); }}, // $shake10
	{fnum::cu_old_thrash11, 56, fnum::cu_old_thrash12, [] (Ent) { bi::lightstyle (0.0f, qstr::f); }}, // $shake11
	{fnum::cu_old_thrash12, 57, fnum::cu_old_thrash13, [] (Ent) { bi::lightstyle (0.0f, qstr::g); }}, // $shake12
	{fnum::cu_old_thrash13, 58, fnum::cu_old_thrash14, [] (Ent) { bi::lightstyle (0.0f, qstr::i); }}, // $shake13
	{fnum::cu_old_thrash14, 59, fnum::cu_old_thrash15, [] (Ent) { bi::lightstyle (0.0f, qstr::j); }}, // $shake14
	{fnum::cu_old_thrash15, 60, fnum::cu_old_thrash16, [] (Ent) { bi::lightstyle (0.0f, qstr::h); }}, // $shake15
	{fnum::cu_old_thrash16, 61, fnum::cu_old_thrash17, [] (Ent) { bi::lightstyle (0.0f, qstr::e); }}, // $shake16
	{fnum::cu_old_thrash17, 62, fnum::cu_old_thrash18, [] (Ent) { bi::lightstyle (0.0f, qstr::g); }}, // $shake17
	{fnum::cu_old_thrash18, 63, fnum::cu_old_thrash19, cu_old_thrash18_act}, // $shake18
	{fnum::cu_old_thrash19, 64, fnum::cu_old_thrash20, [] (Ent) { bi::lightstyle (0.0f, qstr::k); }}, // $shake19
	{fnum::cu_old_thrash20, 65, fnum::cu_shub_finale_4, [] (Ent) { bi::lightstyle (0.0f, qstr::m); }}, // $shake20
};
// clang-format on
extern const game::FrameTable cu_m_oldone_frames {frames_cu_m_oldone, (int)Q_COUNTOF (frames_cu_m_oldone)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
