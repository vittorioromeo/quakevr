// cu_dev.cpp -- the game code of QuakeC's copper/cu_dev.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_dev.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_dev_test = 22118;
constexpr int cu_dev_tracetest = 22119;
constexpr int cu_dev_hitpoints = 22120;
constexpr int cu_dev_warp = 22121;
constexpr int cu_dev_serverflags = 22122;
constexpr int cu_dev_invoke = 22123;
constexpr int cu_dev_reveal = 22124;
constexpr int cu_dev_trigger = 22125;
constexpr int cu_dev_impulse = 22126;
constexpr int cu_dev_impulse_list = 22127;
constexpr int cu_dev_enemychain = 22128;
constexpr int cu_dev_remaining_monsters = 22129;
constexpr int cu_dev_i_cant_see = 22130;
constexpr int cu_dev_whatami = 22131;
constexpr int cu_dev_add_meatball = 22132;
constexpr int cu_dev_remove_meatball = 22133;
constexpr int cu_misc_model_animate = 22608;
constexpr int cu_boss_death1 = 23844;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm all_of_quake_completed_nl {75842}; // "  all of quake completed\n"
constexpr game::StrImm allsolid {75829}; // "allsolid: "
constexpr game::StrImm at {75855}; // " at ~ "
constexpr game::StrImm at_2 {53810}; // " at "
constexpr game::StrImm checkbottom_is_false_nl {75847}; // "  checkbottom is FALSE\n"
constexpr game::StrImm checkbottom_is_true_nl {75846}; // "  checkbottom is true\n"
constexpr game::StrImm colon_space {73796}; // ": "
constexpr game::StrImm dev_impulse {75850}; // "dev impulse "
constexpr game::StrImm dev_impulses_nl {75852}; // "dev impulses:\n"
constexpr game::StrImm dev_trigger_impulse_firing {75848}; // "dev trigger impulse firing '"
constexpr game::StrImm developer {51092}; // "developer"
constexpr game::StrImm end_of_list_nl {75854}; // "end of list.\n"
constexpr game::StrImm end_of_list_nl_nl {75860}; // "end of list.\n----------\n"
constexpr game::StrImm endpos {75826}; // "endpos: "
constexpr game::StrImm entity_is_onground_nl {75844}; // "  entity is ONGROUND\n"
constexpr game::StrImm entity_is_partial_ground_nl {75845}; // "  entity is PARTIAL_GROUND\n"
constexpr game::StrImm episode_1_completed_nl {75838}; // "  episode 1 completed\n"
constexpr game::StrImm episode_2_completed_nl {75839}; // "  episode 2 completed\n"
constexpr game::StrImm episode_3_completed_nl {75840}; // "  episode 3 completed\n"
constexpr game::StrImm episode_4_completed_nl {75841}; // "  episode 4 completed\n"
constexpr game::StrImm fired_a {75849}; // "  fired a "
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm func_door {56900}; // "func_door"
constexpr game::StrImm func_plat {61014}; // "func_plat"
constexpr game::StrImm items_itembk2_wav {53877}; // "items/itembk2.wav"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm meatball {75861}; // "meatball"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {75824}; // "-----\n"
constexpr game::StrImm nl_3 {75837}; // "  \n"
constexpr game::StrImm nl_4 {54074}; // "'\n"
constexpr game::StrImm nl_5 {75859}; // "')\n"
constexpr game::StrImm nl_ammo_dp {75834}; // "\nAmmo DP: "
constexpr game::StrImm nl_monster_hp {75833}; // "\nMonster HP: "
constexpr game::StrImm nl_ratio {75835}; // "\nRATIO: "
constexpr game::StrImm nl_rockets {75831}; // "----------\nRockets: "
constexpr game::StrImm open {75828}; // "open: "
constexpr game::StrImm player_plyrjmp8_wav {56561}; // "player/plyrjmp8.wav"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm remaining_monsters_and_spawners_nl {75856}; // "Remaining monsters and spawners:\n"
constexpr game::StrImm remaining_named {75858}; // " remaining, named '"
constexpr game::StrImm server_flags_nl_nl {75836}; // "SERVER FLAGS:\n========\n  "
constexpr game::StrImm space_at_space {75823}; // " @ "
constexpr game::StrImm space_space {67955}; // "  "
constexpr game::StrImm spawner {75857}; // " (spawner: "
constexpr game::StrImm start_the_map_with_developer_1 {75830}; // "start the map with developer 1 first\n"
constexpr game::StrImm startpos {75825}; // "startpos: "
constexpr game::StrImm tg_imp {75658}; // "tg_imp"
constexpr game::StrImm time {75843}; // "time: "
constexpr game::StrImm tname {75853}; // ", tname: "
constexpr game::StrImm triggering_nl {75851}; // " triggering\n"
constexpr game::StrImm water {75827}; // "water: "
constexpr game::StrImm z {55421}; // "z"
constexpr game::StrImm zombie {55627}; // "zombie"
constexpr game::StrImm zombies {75832}; // " Zombies: "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_dev.qc:14
void cu_dev_test (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_test);
	bi::makevectors (self->v_angle);
	glm::vec3 cu_org = self->origin + self->view_ofs;
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 8192.0f), self, 0.0f);
	if ((G->trace_fraction == 1.0f) || QCPP_ENOT (G->trace_ent))
	{
		return;
	}
	int cu_head = qc::cu_findalltargets (G->trace_ent).ofs ();
	while (frame.turn () && cu_head)
	{
		bi::vtos (E (cu_head)->origin);
		qc::cu_bprint4 (E (cu_head)->classname, qstr::space_at_space, game::Str (QI (F (OFS_RETURN))), qstr::nl);
		cu_head = E (cu_head)->chain.ofs ();
	}
	bi::bprint (qstr::nl_2);
}

// copper/cu_dev.qc:33
void cu_dev_tracetest (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_tracetest);
	bi::makevectors (self->v_angle);
	glm::vec3 cu_org = self->origin + self->view_ofs;
	bi::traceline (cu_org, cu_org + (G->v_forward * 2048.0f), 0.0f, self);
	qc::cu_bprint3 (qstr::startpos, game::Str (QI (bi::vtos (cu_org).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::endpos, game::Str (QI (bi::vtos (G->trace_endpos).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::water, game::Str (QI (bi::ftos (G->trace_inwater).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::open, game::Str (QI (bi::ftos (G->trace_inopen).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::allsolid, game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), qstr::nl);
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 2048.0f), self, 0.0f);
	qc::cu_bprint3 (qstr::startpos, game::Str (QI (bi::vtos (cu_org).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::endpos, game::Str (QI (bi::vtos (G->trace_endpos).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::water, game::Str (QI (bi::ftos (G->trace_inwater).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::open, game::Str (QI (bi::ftos (G->trace_inopen).bits ())), qstr::nl);
	qc::cu_bprint3 (qstr::allsolid, game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), qstr::nl);
}

// copper/cu_dev.qc:56
void cu_dev_hitpoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_hitpoints);
	if (!QI (bi::cvar (qstr::developer)))
	{
		bi::bprint (qstr::start_the_map_with_developer_1);
		return;
	}
	game::bprint (qstr::nl_rockets, G->cu_num_rockets, qstr::zombies, G->cu_num_zombies);
	float cu_zdif = G->cu_num_rockets - G->cu_num_zombies;
	cu_zdif = qc::cu_max (0.0f, G->cu_num_rockets);
	G->cu_ammo_total = G->cu_ammo_total + (cu_zdif * qk::cu_DEBUG_DMG_PER_ROCKET);
	game::bprint (qstr::nl_monster_hp,
	              G->cu_monster_health,
	              qstr::nl_ammo_dp,
	              G->cu_ammo_total,
	              qstr::nl_ratio,
	              G->cu_ammo_total / G->cu_monster_health,
	              qstr::nl);
}

// copper/cu_dev.qc:83
void cu_dev_warp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_warp);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	bi::makevectors (self->v_angle);
	glm::vec3 cu_org = self->origin + self->view_ofs;
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), 0.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		cu_org = G->trace_endpos;
		cu_org = cu_org + (G->trace_plane_normal * 40.0f);
	}
	bi::setorigin (self, cu_org);
}

// copper/cu_dev.qc:100
void cu_dev_serverflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_serverflags);
	qc::cu_bprint3 (qstr::server_flags_nl_nl, game::Str (QI (bi::ftos (G->serverflags).bits ())), qstr::nl_3);
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE1) != 0.0f)
	{
		bi::bprint (qstr::episode_1_completed_nl);
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE2) != 0.0f)
	{
		bi::bprint (qstr::episode_2_completed_nl);
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE3) != 0.0f)
	{
		bi::bprint (qstr::episode_3_completed_nl);
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE4) != 0.0f)
	{
		bi::bprint (qstr::episode_4_completed_nl);
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_ALLEPISODES) == qk::cu_SVFL_ALLEPISODES)
	{
		bi::bprint (qstr::all_of_quake_completed_nl);
	}
}

// copper/cu_dev.qc:112
void cu_dev_invoke ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_invoke);
	if ((G->deathmatch || G->coop) && !bi::cvar (qstr::developer))
	{
		return;
	}
	bi::makevectors (E (G->self)->v_angle);
	glm::vec3 cu_org = E (G->self)->origin + E (G->self)->view_ofs;
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 8192.0f), G->self, 0.0f);
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		G->cu_activator = G->self;
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			qc::sound (G->trace_ent, qk::CHAN_VOICE, qstr::player_plyrjmp8_wav, 1.0f, qk::ATTN_NORM);
			return;
		}
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			qc::cu_monster_kill (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_door))
		{
			qc::cu_door_force (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_button))
		{
			qc::cu_button_force (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_plat))
		{
			qc::cu_plat_force (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_boss))
		{
			qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_boss_death1), G->trace_ent);
			return;
		}
		if (E (G->trace_ent)->use)
		{
			qc::cu_SUB_CallAsSelf (game::Fn (QI (E (G->trace_ent)->use.bits ())), G->trace_ent);
		}
	}
}

// copper/cu_dev.qc:141
void cu_dev_reveal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_reveal);
	bi::makevectors (self->v_angle);
	glm::vec3 cu_org = self->origin + self->view_ofs;
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), 0.0f, self);
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		qc::cu_bprint3 (qstr::time, game::Str (QI (bi::ftos (G->time).bits ())), qstr::nl);
		bi::eprint (G->trace_ent);
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			bi::bprint (qstr::entity_is_onground_nl);
		}
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_PARTIALGROUND) != 0.0f)
		{
			bi::bprint (qstr::entity_is_partial_ground_nl);
		}
		if (bi::checkbottom (G->trace_ent) != 0.0f)
		{
			bi::bprint (qstr::checkbottom_is_true_nl);
			return;
		}
		bi::bprint (qstr::checkbottom_is_false_nl);
	}
}

// copper/cu_dev.qc:164
void cu_dev_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_trigger);
	const Ent self = game::self ();
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::cu_dprint3 (qstr::dev_trigger_impulse_firing, self->netname, qstr::nl_4);
	G->cu_activator = G->self;
	int cu_t = G->world.ofs ();
	while (frame.turn ())
	{
		cu_t = qc::cu_SUB_UseNextTarget (Ent (cu_t), self->netname).ofs ();
		G->cu_activator = G->self;
		if (!cu_t)
		{
			return;
		}
		qc::cu_dprint3 (qstr::fired_a, E (cu_t)->classname, qstr::nl);
	}
}

// copper/cu_dev.qc:181
void cu_dev_impulse (float cu_i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_impulse);
	int cu_t;
	qc::cu_bprint3 (qstr::dev_impulse, game::Str (QI (bi::ftos (cu_i).bits ())), qstr::triggering_nl);
	G->cu_activator = G->self;
	cu_t = G->world.ofs ();
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::classname, qstr::tg_imp).ofs ();
		if (E (cu_t)->impulse == cu_i)
		{
			qc::cu_SUB_CallAsSelf (game::Fn (QI (E (E (cu_t)->owner)->use.bits ())), E (cu_t)->owner);
		}
	} while (cu_t != G->world.ofs ());
}

// copper/cu_dev.qc:194
void cu_dev_impulse_list ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_impulse_list);
	int cu_t;
	bi::bprint (qstr::dev_impulses_nl);
	cu_t = G->world.ofs ();
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::classname, qstr::tg_imp).ofs ();
		if (cu_t)
		{
			qc::cu_bprint4 (qstr::space_space,
			                game::Str (QI (bi::ftos (E (cu_t)->impulse).bits ())),
			                qstr::colon_space,
			                game::Str (QI (E (E (cu_t)->owner)->classname.bits ())));
			if (QI (QCPP_SNE (E (E (cu_t)->owner)->targetname, G->cu_string_null)))
			{
				qc::cu_bprint3 (qstr::tname, game::Str (QI (E (E (cu_t)->owner)->targetname.bits ())), qstr::nl);
			}
			else
			{
				bi::bprint (qstr::nl);
			}
		}
	} while (cu_t != G->world.ofs ());
	bi::bprint (qstr::end_of_list_nl);
}

// copper/cu_dev.qc:213
void cu_dev_enemychain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_enemychain);
	float cu_i, t0;
	int cu_e;
	glm::vec3 cu_org;
	bi::makevectors (self->v_angle);
	cu_org = self->origin + self->view_ofs;
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), 0.0f, self);
	cu_i = 0.0f;
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		cu_e = G->trace_ent.ofs ();
		do
		{
			frame.loop ();
			t0 = bi::ftos (cu_i).bits ();
			qc::cu_bprint5 (game::Str (QI (t0)),
			                qstr::colon_space,
			                E (cu_e)->classname,
			                qstr::at,
			                game::Str (QI (bi::vtos ((E (cu_e)->absmin + E (cu_e)->absmax) * 0.5f).bits ())));
			bi::bprint (qstr::nl);
			cu_e = E (cu_e)->enemy.ofs ();
			cu_i = cu_i + 1.0f;
		} while (cu_e != G->trace_ent.ofs ());
	}
}

// copper/cu_dev.qc:238
void cu_dev_remaining_monsters ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_remaining_monsters);
	float t0, t1;
	int cu_mon;
	cu_mon = G->world.ofs ();
	bi::bprint (qstr::remaining_monsters_and_spawners_nl);
	do
	{
		frame.loop ();
		cu_mon = bi::nextent (Ent (cu_mon)).ofs ();
		if ((float)((int)E (cu_mon)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			t1 = E (cu_mon)->deadflag;
			t0 = (E (cu_mon)->health <= 0.0f) || t1;
			if (!QI (t0))
			{
				// no returned zombies on nightmare
				t1 = QCPP_SEQ (E (cu_mon)->cu_type, qstr::zombie) &&
				     (float)((int)E (cu_mon)->cu_customflags & (int)qk::cu_CFL_RETURNED);
			}
			if (t0 || t1)
			{
			}
			else
			{
				qc::cu_bprint4 (E (cu_mon)->classname,
				                qstr::at_2,
				                game::Str (QI (bi::vtos (E (cu_mon)->origin).bits ())),
				                qstr::nl);
			}
		}
		else if ((float)((int)E (cu_mon)->cu_customflags & (int)qk::cu_CFL_SPAWNER) != 0.0f)
		{
			if (E (cu_mon)->count <= 0.0f)
			{
			}
			else
			{
				qc::cu_bprint4 (E (cu_mon)->classname,
				                qstr::at_2,
				                game::Str (QI (bi::vtos (E (cu_mon)->origin).bits ())),
				                qstr::spawner);
				qc::cu_bprint_int (E (cu_mon)->count);
				qc::cu_bprint3 (qstr::remaining_named, E (cu_mon)->targetname, qstr::nl_5);
			}
		}
	} while (cu_mon != G->world.ofs ());
	bi::bprint (qstr::end_of_list_nl_nl);
}

// copper/cu_dev.qc:264
void cu_dev_i_cant_see ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_i_cant_see);
	if (G->cu_icantsee != 0.0f)
	{
		bi::lightstyle (0.0f, qstr::m);
	}
	else
	{
		bi::lightstyle (0.0f, qstr::z);
	}
	G->cu_icantsee = !G->cu_icantsee;
	G->cu_initCleanup = 2.0f;
}

// copper/cu_dev.qc:275
void cu_dev_whatami (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_whatami);
	bi::eprint (self);
}

// copper/cu_dev.qc:284
void cu_dev_add_meatball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_add_meatball);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_meatball = bi::spawn ().ofs ();
	int cu_spot = qc::cu_SelectSpawnPoint (game::self ()).ofs ();
	Ent (cu_meatball).set (&qfields::classname, qstr::meatball);
	bi::setmodel (Ent (cu_meatball), qstr::progs_player_mdl);
	bi::setsize (Ent (cu_meatball), qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	bi::setorigin (Ent (cu_meatball), E (cu_spot)->origin);
	Ent (cu_meatball).set (&qfields::angles, E (cu_spot)->mangle);
	Ent (cu_meatball).set (&qfields::solid, qk::SOLID_NOT);
	Ent (cu_meatball).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (cu_meatball).set (&qfields::pos1, glm::vec3 (12.0f, 12.0f, 16.0f));
	Ent (cu_meatball).set (&qfields::frame, 12.0f);
	Ent (cu_meatball).set (&qfields::think, game::Fn (fnum::cu_misc_model_animate));
	Ent (cu_meatball).set (&qfields::speed, 0.100000001f);
	Ent (cu_meatball).set (&qfields::nextthink, G->time + 0.100000001f);
	qc::sound (Ent (cu_meatball), qk::CHAN_VOICE, qstr::items_itembk2_wav, 1.0f, qk::ATTN_NONE);
	G->cu_clients = G->cu_clients + 1.0f;
	G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
}

// copper/cu_dev.qc:310
void cu_dev_remove_meatball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_remove_meatball);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_meatball = bi::find (G->world, fld::classname, qstr::meatball).ofs ();
	if (cu_meatball)
	{
		qc::sound (Ent (cu_meatball), qk::CHAN_BODY, qstr::player_tornoff2_wav, 1.0f, qk::ATTN_NONE);
		bi::remove (Ent (cu_meatball));
		G->cu_clients = G->cu_clients - 1.0f;
		G->cu_clientsAlive = G->cu_clientsAlive - 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
