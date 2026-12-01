// cu_dev.cpp -- the game code of QuakeC's copper/cu_dev.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_dev.h"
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
} // namespace qb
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
	int cu_head;
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// cu_traceline2(cu_org, cu_org + v_forward * 8192, self, 0);
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 8192.0f), self, 0.0f);
	// if (trace_fraction == 1.0 || !trace_ent)
	if ((G->trace_fraction == 1.0f) || QCPP_ENOT (G->trace_ent))
	{
		// return;
		return;
	}
	// entity cu_head = cu_findalltargets(trace_ent);
	cu_head = qc::cu_findalltargets (G->trace_ent).ofs ();
	// while(cu_head)
	for (;;)
	{
		frame.loop ();
		if (!cu_head)
			break;
		// cu_bprint4(cu_head.classname, " @ ", vtos(cu_head.origin), "\n");
		bi::vtos (E (cu_head)->origin);
		qc::cu_bprint4 (E (cu_head)->classname, qstr::space_at_space, game::Str (QI (F (OFS_RETURN))), qstr::nl);
		// cu_head =  cu_head.chain;
		cu_head = E (cu_head)->chain.ofs ();
	}
	// }
	// bprint("-----\n");
	bi::bprint (qstr::nl_2);
	// }
}

// copper/cu_dev.qc:33
void cu_dev_tracetest (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_tracetest);
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 2048, cu_FALSE, self);
	bi::traceline (cu_org, cu_org + (G->v_forward * 2048.0f), G->cVR_OffHand, self);
	// cu_bprint3("startpos: ", vtos(cu_org), "\n");
	qc::cu_bprint3 (qstr::startpos, game::Str (QI (bi::vtos (cu_org).bits ())), qstr::nl);
	// cu_bprint3("endpos: ", vtos(trace_endpos), "\n");
	qc::cu_bprint3 (qstr::endpos, game::Str (QI (bi::vtos (G->trace_endpos).bits ())), qstr::nl);
	// cu_bprint3("water: ", ftos(trace_inwater), "\n");
	qc::cu_bprint3 (qstr::water, game::Str (QI (bi::ftos (G->trace_inwater).bits ())), qstr::nl);
	// cu_bprint3("open: ", ftos(trace_inopen), "\n");
	qc::cu_bprint3 (qstr::open, game::Str (QI (bi::ftos (G->trace_inopen).bits ())), qstr::nl);
	// cu_bprint3("allsolid: ", ftos(trace_allsolid), "\n");
	qc::cu_bprint3 (qstr::allsolid, game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), qstr::nl);
	// cu_traceline2 (cu_org, cu_org + v_forward * 2048, self, 0);
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 2048.0f), self, 0.0f);
	// cu_bprint3("startpos: ", vtos(cu_org), "\n");
	qc::cu_bprint3 (qstr::startpos, game::Str (QI (bi::vtos (cu_org).bits ())), qstr::nl);
	// cu_bprint3("endpos: ", vtos(trace_endpos), "\n");
	qc::cu_bprint3 (qstr::endpos, game::Str (QI (bi::vtos (G->trace_endpos).bits ())), qstr::nl);
	// cu_bprint3("water: ", ftos(trace_inwater), "\n");
	qc::cu_bprint3 (qstr::water, game::Str (QI (bi::ftos (G->trace_inwater).bits ())), qstr::nl);
	// cu_bprint3("open: ", ftos(trace_inopen), "\n");
	qc::cu_bprint3 (qstr::open, game::Str (QI (bi::ftos (G->trace_inopen).bits ())), qstr::nl);
	// cu_bprint3("allsolid: ", ftos(trace_allsolid), "\n");
	qc::cu_bprint3 (qstr::allsolid, game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), qstr::nl);
	// }
}

// copper/cu_dev.qc:56
void cu_dev_hitpoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_hitpoints);
	float cu_zdif, t0;
	// if (!cvar("developer"))
	t0 = bi::cvar (qstr::developer);
	if (!QI (t0))
	{
		// bprint("start the map with developer 1 first\n");
		bi::bprint (qstr::start_the_map_with_developer_1);
		// return;
		return;
	}
	// bprint("----------\nRockets: ");
	// bprint(ftos(cu_num_rockets));
	// bprint(" Zombies: ");
	// bprint(ftos(cu_num_zombies));
	game::bprint (qstr::nl_rockets, G->cu_num_rockets, qstr::zombies, G->cu_num_zombies);
	// cu_zdif = cu_num_rockets - cu_num_zombies;
	cu_zdif = G->cu_num_rockets - G->cu_num_zombies;
	// cu_zdif = cu_max(0,cu_num_rockets);
	cu_zdif = qc::cu_max (0.0f, G->cu_num_rockets);
	// cu_ammo_total += cu_zdif * cu_DEBUG_DMG_PER_ROCKET;
	G->cu_ammo_total = G->cu_ammo_total + (cu_zdif * G->ad_CT_MISCCAM);
	// bprint("\nMonster HP: ");
	// bprint(ftos(cu_monster_health));
	// bprint("\nAmmo DP: ");
	// bprint(ftos(cu_ammo_total));
	// bprint("\nRATIO: ");
	// bprint(ftos(cu_ammo_total / cu_monster_health));
	// bprint("\n");
	game::bprint (qstr::nl_monster_hp,
	              G->cu_monster_health,
	              qstr::nl_ammo_dp,
	              G->cu_ammo_total,
	              qstr::nl_ratio,
	              G->cu_ammo_total / G->cu_monster_health,
	              qstr::nl);
	// }
}

// copper/cu_dev.qc:83
void cu_dev_warp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_warp);
	glm::vec3 cu_org;
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 8192, cu_FALSE, self);
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), G->cVR_OffHand, self);
	// if (trace_fraction < 1.0)
	if (G->trace_fraction < 1.0f)
	{
		// cu_org = trace_endpos;
		cu_org = G->trace_endpos;
		// cu_org += trace_plane_normal * 40;
		cu_org = cu_org + (G->trace_plane_normal * 40.0f);
	}
	// setorigin(self,cu_org);
	bi::setorigin (self, cu_org);
	// }
}

// copper/cu_dev.qc:100
void cu_dev_serverflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_serverflags);
	// cu_bprint3("SERVER FLAGS:\n========\n  ",ftos(serverflags),"  \n");
	qc::cu_bprint3 (qstr::server_flags_nl_nl, game::Str (QI (bi::ftos (G->serverflags).bits ())), qstr::nl_3);
	// if (serverflags & cu_SVFL_EPISODE1) bprint("  episode 1 completed\n");
	if ((float)((int)G->serverflags & (int)G->TRUE_) != 0.0f)
	{
		bi::bprint (qstr::episode_1_completed_nl);
	}
	// if (serverflags & cu_SVFL_EPISODE2) bprint("  episode 2 completed\n");
	if ((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		bi::bprint (qstr::episode_2_completed_nl);
	}
	// if (serverflags & cu_SVFL_EPISODE3) bprint("  episode 3 completed\n");
	if ((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		bi::bprint (qstr::episode_3_completed_nl);
	}
	// if (serverflags & cu_SVFL_EPISODE4) bprint("  episode 4 completed\n");
	if ((float)((int)G->serverflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		bi::bprint (qstr::episode_4_completed_nl);
	}
	// if ((serverflags & cu_SVFL_ALLEPISODES) == cu_SVFL_ALLEPISODES) bprint("  all of quake completed\n");
	if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_)
	{
		bi::bprint (qstr::all_of_quake_completed_nl);
	}
	// }
}

// copper/cu_dev.qc:112
void cu_dev_invoke ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_invoke);
	glm::vec3 cu_org;
	// if ((deathmatch || coop) && !cvar("developer"))
	if ((G->deathmatch || G->coop) && !bi::cvar (qstr::developer))
	{
		// return;
		return;
	}
	// makevectors(self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = E (G->self)->origin + E (G->self)->view_ofs;
	// cu_traceline2(cu_org, cu_org + v_forward * 8192, self, 0);
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 8192.0f), G->self, 0.0f);
	// if (trace_fraction < 1.0 && trace_ent)
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		// cu_activator = self;
		G->cu_activator = G->self;
		// if (trace_ent.flags & cu_FL_CLIENT)
		if ((float)((int)E (G->trace_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// sound (trace_ent, cu_CHAN_VOICE, "player/plyrjmp8.wav", 1, cu_ATTN_NORM);
			qc::sound (G->trace_ent, G->VR_ATT_DAGGER_, qstr::player_plyrjmp8_wav, 1.0f, G->TRUE_);
			// }
			return;
		}
		// else if (trace_ent.flags & cu_FL_MONSTER)
		if ((float)((int)E (G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// cu_monster_kill(trace_ent);
			qc::cu_monster_kill (G->trace_ent);
			// }
			return;
		}
		// else if (trace_ent.classname == "func_door")
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_door))
		{
			// cu_door_force(trace_ent);
			qc::cu_door_force (G->trace_ent);
			// }
			return;
		}
		// else if (trace_ent.classname == "func_button")
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_button))
		{
			// cu_button_force(trace_ent);
			qc::cu_button_force (G->trace_ent);
			// }
			return;
		}
		// else if (trace_ent.classname == "func_plat")
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_plat))
		{
			// cu_plat_force(trace_ent);
			qc::cu_plat_force (G->trace_ent);
			// }
			return;
		}
		// else if (trace_ent.classname == "monster_boss")
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_boss))
		{
			// cu_SUB_CallAsSelf(cu_boss_death1, trace_ent);
			qc::cu_SUB_CallAsSelf (G->cu_boss_death1, G->trace_ent);
			// }
			return;
		}
		// else if (trace_ent.use)
		if (E (G->trace_ent)->use)
		{
			// cu_SUB_CallAsSelf(trace_ent.use, trace_ent);
			qc::cu_SUB_CallAsSelf (game::Fn (QI (E (G->trace_ent)->use.bits ())), G->trace_ent);
		}
		// }
	}
}

// copper/cu_dev.qc:141
void cu_dev_reveal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_reveal);
	float t0;
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 8192, cu_FALSE, self);
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), G->cVR_OffHand, self);
	// if (trace_fraction < 1.0 && trace_ent)
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		// cu_bprint3("time: ", ftos(time), "\n");
		qc::cu_bprint3 (qstr::time, game::Str (QI (bi::ftos (G->time).bits ())), qstr::nl);
		// eprint(trace_ent);
		bi::eprint (G->trace_ent);
		// if (trace_ent.flags & cu_FL_ONGROUND) bprint("  entity is ONGROUND\n");
		if ((float)((int)E (G->trace_ent)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			bi::bprint (qstr::entity_is_onground_nl);
		}
		// if (trace_ent.flags & cu_FL_PARTIALGROUND) bprint("  entity is PARTIAL_GROUND\n");
		if ((float)((int)E (G->trace_ent)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
		{
			bi::bprint (qstr::entity_is_partial_ground_nl);
		}
		// if (checkbottom(trace_ent)) bprint("  checkbottom is true\n");
		t0 = bi::checkbottom (G->trace_ent) != 0.0f;
		if (QI (t0))
		{
			bi::bprint (qstr::checkbottom_is_true_nl);
			// }
			return;
		}
		// else bprint("  checkbottom is FALSE\n");
		bi::bprint (qstr::checkbottom_is_false_nl);
	}
	// }
}

// copper/cu_dev.qc:164
void cu_dev_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_trigger);
	const Ent self = game::self ();
	int cu_t;
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// cu_dprint3("dev trigger impulse firing '", self.netname, "'\n");
	qc::cu_dprint3 (qstr::dev_trigger_impulse_firing, self->netname, qstr::nl_4);
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = cu_SUB_UseNextTarget( cu_t, self.netname );
	for (;;)
	{
		frame.loop ();
		cu_t = qc::cu_SUB_UseNextTarget (Ent (cu_t), self->netname).ofs ();
		// cu_activator = self;
		G->cu_activator = G->self;
		// if (!cu_t) break;
		if (!cu_t)
		{
			// }
			return;
		}
		// cu_dprint3("  fired a ", cu_t.classname, "\n");
		qc::cu_dprint3 (qstr::fired_a, E (cu_t)->classname, qstr::nl);
	}
	// } while ( 1 );
}

// copper/cu_dev.qc:181
void cu_dev_impulse (float cu_i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_impulse);
	int cu_t;
	// cu_bprint3("dev impulse ", ftos(cu_i), " triggering\n");
	qc::cu_bprint3 (qstr::dev_impulse, game::Str (QI (bi::ftos (cu_i).bits ())), qstr::triggering_nl);
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = find(cu_t, classname, "tg_imp");
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::classname, qstr::tg_imp).ofs ();
		// if (cu_t.impulse == cu_i)
		if (E (cu_t)->impulse == cu_i)
		{
			// cu_SUB_CallAsSelf(cu_t.owner.use, cu_t.owner);
			qc::cu_SUB_CallAsSelf (game::Fn (QI (E (E (cu_t)->owner)->use.bits ())), E (cu_t)->owner);
		}
		// } while ( cu_t != world );
	} while (cu_t != G->world.ofs ());
	// }
}

// copper/cu_dev.qc:194
void cu_dev_impulse_list ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_impulse_list);
	int cu_t;
	// bprint("dev impulses:\n");
	bi::bprint (qstr::dev_impulses_nl);
	// cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = find(cu_t, classname, "tg_imp");
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::classname, qstr::tg_imp).ofs ();
		// if (cu_t)
		if (cu_t)
		{
			// cu_bprint4("  ", ftos(cu_t.impulse), ": ", cu_t.owner.classname);
			qc::cu_bprint4 (qstr::space_space,
			                game::Str (QI (bi::ftos (E (cu_t)->impulse).bits ())),
			                qstr::colon_space,
			                game::Str (QI (E (E (cu_t)->owner)->classname.bits ())));
			// if (cu_t.owner.targetname != cu_string_null)
			if (QI (QCPP_SNE (E (E (cu_t)->owner)->targetname, G->cu_string_null)))
			{
				// cu_bprint3(", tname: ", cu_t.owner.targetname, "\n");
				qc::cu_bprint3 (qstr::tname, game::Str (QI (E (E (cu_t)->owner)->targetname.bits ())), qstr::nl);
				// else
				// bprint("\n");
			}
			else
			{
				bi::bprint (qstr::nl);
				// } while ( cu_t != world );
			}
		}
	} while (cu_t != G->world.ofs ());
	// bprint("end of list.\n");
	bi::bprint (qstr::end_of_list_nl);
	// }
}

// copper/cu_dev.qc:213
void cu_dev_enemychain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_enemychain);
	float cu_i, t0;
	int cu_e;
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 8192, cu_FALSE, self);
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), G->cVR_OffHand, self);
	// cu_i = 0;
	cu_i = 0.0f;
	// if (trace_fraction < 1.0 && trace_ent)
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		// cu_e = trace_ent;
		cu_e = G->trace_ent.ofs ();
		// cu_bprint5(ftos(cu_i),": ",cu_e.classname," at ~ ",vtos((cu_e.absmin + cu_e.absmax)* 0.5));
		do
		{
			frame.loop ();
			t0 = bi::ftos (cu_i).bits ();
			qc::cu_bprint5 (game::Str (QI (t0)),
			                qstr::colon_space,
			                E (cu_e)->classname,
			                qstr::at,
			                game::Str (QI (bi::vtos ((E (cu_e)->absmin + E (cu_e)->absmax) * 0.5f).bits ())));
			// bprint("\n");
			bi::bprint (qstr::nl);
			// cu_e = cu_e.enemy;
			cu_e = E (cu_e)->enemy.ofs ();
			// cu_i += 1;
			cu_i = cu_i + 1.0f;
			// while (cu_e != trace_ent);
		} while (cu_e != G->trace_ent.ofs ());
	}
	// }
}

// copper/cu_dev.qc:238
void cu_dev_remaining_monsters ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_remaining_monsters);
	float t0, t1;
	int cu_mon;
	// entity cu_mon = world;
	cu_mon = G->world.ofs ();
	// bprint("Remaining monsters and spawners:\n");
	bi::bprint (qstr::remaining_monsters_and_spawners_nl);
	// cu_mon = nextent(cu_mon);
	do
	{
		frame.loop ();
		cu_mon = bi::nextent (Ent (cu_mon)).ofs ();
		// if (cu_mon.flags & cu_FL_MONSTER)
		if ((float)((int)E (cu_mon)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (cu_mon.health <= 0 || cu_mon.deadflag ||
			t1 = E (cu_mon)->deadflag;
			t0 = (E (cu_mon)->health <= 0.0f) || t1;
			if (!QI (t0))
			{
				// (cu_mon.cu_type == "zombie" && cu_mon.cu_customflags & cu_CFL_RETURNED)) // no returned zombies on nightmare
				t1 = QCPP_SEQ (E (cu_mon)->cu_type, qstr::zombie) &&
				     (float)((int)E (cu_mon)->cu_customflags & (int)G->TRUE_);
			}
			if (t0 || t1)
			{
				// continue;
				// cu_bprint4(cu_mon.classname, " at ", vtos(cu_mon.origin), "\n");
			}
			else
			{
				qc::cu_bprint4 (E (cu_mon)->classname,
				                qstr::at_2,
				                game::Str (QI (bi::vtos (E (cu_mon)->origin).bits ())),
				                qstr::nl);
				// else if (cu_mon.cu_customflags & cu_CFL_SPAWNER)
			}
		}
		else if ((float)((int)E (cu_mon)->cu_customflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// if (cu_mon.count <= 0) continue;
			if (E (cu_mon)->count <= 0.0f)
			{
				// cu_bprint4(cu_mon.classname, " at ", vtos(cu_mon.origin), " (spawner: ");
			}
			else
			{
				qc::cu_bprint4 (E (cu_mon)->classname,
				                qstr::at_2,
				                game::Str (QI (bi::vtos (E (cu_mon)->origin).bits ())),
				                qstr::spawner);
				// cu_bprint_int(cu_mon.count);
				qc::cu_bprint_int (E (cu_mon)->count);
				// cu_bprint3(" remaining, named '", cu_mon.targetname ,"')\n");
				qc::cu_bprint3 (qstr::remaining_named, E (cu_mon)->targetname, qstr::nl_5);
				// } while (cu_mon != world);
			}
		}
	} while (cu_mon != G->world.ofs ());
	// bprint("end of list.\n----------\n");
	bi::bprint (qstr::end_of_list_nl_nl);
	// }
}

// copper/cu_dev.qc:264
void cu_dev_i_cant_see ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_i_cant_see);
	// if (cu_icantsee)
	if (G->cu_icantsee != 0.0f)
	{
		// lightstyle(0, "m");
		bi::lightstyle (0.0f, qstr::m);
		// else
		// lightstyle(0, "z");
	}
	else
	{
		bi::lightstyle (0.0f, qstr::z);
		// cu_icantsee = !cu_icantsee;
	}
	G->cu_icantsee = !G->cu_icantsee;
	// cu_initCleanup = 2;
	G->cu_initCleanup = 2.0f;
	// }
}

// copper/cu_dev.qc:275
void cu_dev_whatami (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_whatami);
	// eprint(self);
	bi::eprint (self);
	// }
}

// copper/cu_dev.qc:284
void cu_dev_add_meatball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_add_meatball);
	int cu_meatball, cu_spot;
	// if (!coop) return;
	if (!QI (G->coop))
	{
		return;
	}
	// entity cu_meatball = spawn();
	cu_meatball = bi::spawn ().ofs ();
	// entity cu_spot = cu_SelectSpawnPoint();
	cu_spot = qc::cu_SelectSpawnPoint (game::self ()).ofs ();
	// cu_meatball.classname = "meatball";
	Ent (cu_meatball).set (&qfields::classname, qstr::meatball);
	// setmodel(cu_meatball, "progs/player.mdl");
	bi::setmodel (Ent (cu_meatball), qstr::progs_player_mdl);
	// setsize(cu_meatball,cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	bi::setsize (Ent (cu_meatball), G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// setorigin(cu_meatball,cu_spot.origin);
	bi::setorigin (Ent (cu_meatball), E (cu_spot)->origin);
	// cu_meatball.angles = cu_spot.mangle;
	Ent (cu_meatball).set (&qfields::angles, E (cu_spot)->mangle);
	// cu_meatball.solid = cu_SOLID_NOT;
	Ent (cu_meatball).set (&qfields::solid, 0.0f);
	// cu_meatball.movetype = cu_MOVETYPE_NONE;
	Ent (cu_meatball).set (&qfields::movetype, 0.0f);
	// cu_meatball.pos1 = '12 12 16';
	Ent (cu_meatball).set (&qfields::pos1, glm::vec3 (12.0f, 12.0f, 16.0f));
	// cu_meatball.frame = 12;
	Ent (cu_meatball).set (&qfields::frame, 12.0f);
	// cu_meatball.think = cu_misc_model_animate;
	Ent (cu_meatball).set (&qfields::think, G->cu_misc_model_animate);
	// cu_meatball.speed = 0.1;
	Ent (cu_meatball).set (&qfields::speed, 0.100000001f);
	// cu_meatball.nextthink = time + 0.1;
	Ent (cu_meatball).set (&qfields::nextthink, G->time + 0.100000001f);
	// sound (cu_meatball, cu_CHAN_VOICE, "items/itembk2.wav", 1, cu_ATTN_NONE);
	qc::sound (Ent (cu_meatball), G->VR_ATT_DAGGER_, qstr::items_itembk2_wav, 1.0f, G->cVR_OffHand);
	// cu_clients += 1;
	G->cu_clients = G->cu_clients + 1.0f;
	// cu_clientsAlive += 1;
	G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
	// }
}

// copper/cu_dev.qc:310
void cu_dev_remove_meatball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_remove_meatball);
	int cu_meatball;
	// if (!coop) return;
	if (!QI (G->coop))
	{
		return;
	}
	// entity cu_meatball = find(world,classname,"meatball");
	cu_meatball = bi::find (G->world, fld::classname, qstr::meatball).ofs ();
	// if (cu_meatball)
	if (cu_meatball)
	{
		// sound (cu_meatball, cu_CHAN_BODY, "player/tornoff2.wav", 1, cu_ATTN_NONE);
		qc::sound (Ent (cu_meatball), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_tornoff2_wav, 1.0f, G->cVR_OffHand);
		// remove(cu_meatball);
		bi::remove (Ent (cu_meatball));
		// cu_clients -= 1;
		G->cu_clients = G->cu_clients - 1.0f;
		// cu_clientsAlive -= 1;
		G->cu_clientsAlive = G->cu_clientsAlive - 1.0f;
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_dev_test ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_test (game::self ());
	QCPP_DONEG ();
}
void cu_dev_tracetest ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_tracetest (game::self ());
	QCPP_DONEG ();
}
void cu_dev_hitpoints ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_hitpoints ();
	QCPP_DONEG ();
}
void cu_dev_warp ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_warp (game::self ());
	QCPP_DONEG ();
}
void cu_dev_serverflags ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_serverflags ();
	QCPP_DONEG ();
}
void cu_dev_invoke ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_invoke ();
	QCPP_DONEG ();
}
void cu_dev_reveal ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_reveal (game::self ());
	QCPP_DONEG ();
}
void cu_dev_trigger ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_trigger ();
	QCPP_DONEG ();
}
void cu_dev_impulse ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_impulse (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_dev_impulse_list ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_impulse_list ();
	QCPP_DONEG ();
}
void cu_dev_enemychain ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_enemychain (game::self ());
	QCPP_DONEG ();
}
void cu_dev_remaining_monsters ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_remaining_monsters ();
	QCPP_DONEG ();
}
void cu_dev_i_cant_see ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_i_cant_see ();
	QCPP_DONEG ();
}
void cu_dev_whatami ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_whatami (game::self ());
	QCPP_DONEG ();
}
void cu_dev_add_meatball ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_add_meatball ();
	QCPP_DONEG ();
}
void cu_dev_remove_meatball ()
{
	float* const qg = qcvm->globals;
	qc::cu_dev_remove_meatball ();
	QCPP_DONEG ();
}
} // namespace qct
