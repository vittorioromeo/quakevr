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
constexpr int makevectors = 2;
constexpr int vtos = 24;
constexpr int bprint = 21;
constexpr int traceline = 15;
constexpr int ftos = 23;
constexpr int cvar = 38;
constexpr int setorigin = 3;
constexpr int eprint = 28;
constexpr int checkbottom = 35;
constexpr int find = 17;
constexpr int nextent = 41;
constexpr int lightstyle = 31;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_dev.qc:14
void cu_dev_test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_test, 2);
	const Ent self = game::self ();
	int cu_head;
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// cu_traceline2(cu_org, cu_org + v_forward * 8192, self, 0);
	qc::cu_traceline2(cu_org, cu_org + (G->v_forward * 8192.0f), G->self.ofs (), 0.0f);
	// if (trace_fraction == 1.0 || !trace_ent)
	if ((G->trace_fraction == 1.0f) || QCPP_ENOT(G->trace_ent))
	{
		// return;
		return;
	}
	// entity cu_head = cu_findalltargets(trace_ent);
	cu_head = qc::cu_findalltargets(G->trace_ent.ofs ());
	// while(cu_head)
	for (;;)
	{
		frame.loop (1);
		if (!cu_head) break;
		// cu_bprint4(cu_head.classname, " @ ", vtos(cu_head.origin), "\n");
		QBUILTIN(qb::vtos, E(cu_head)->origin);
		qc::cu_bprint4(QI(E(cu_head)->classname.bits ()), QSTR(75823, " @ "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// cu_head =  cu_head.chain;
		cu_head = E(cu_head)->chain.ofs ();
	}
	// }
	// bprint("-----\n");
	QBUILTIN(qb::bprint, QSTR(75824, "-----\n"));
	// }
}

// copper/cu_dev.qc:33
void cu_dev_tracetest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_tracetest, 2);
	const Ent self = game::self ();
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 2048, cu_FALSE, self);
	QBUILTIN(qb::traceline, cu_org, cu_org + (G->v_forward * 2048.0f), G->cVR_OffHand, G->self);
	// cu_bprint3("startpos: ", vtos(cu_org), "\n");
	QBUILTIN(qb::vtos, cu_org);
	qc::cu_bprint3(QSTR(75825, "startpos: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("endpos: ", vtos(trace_endpos), "\n");
	QBUILTIN(qb::vtos, G->trace_endpos);
	qc::cu_bprint3(QSTR(75826, "endpos: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("water: ", ftos(trace_inwater), "\n");
	QBUILTIN(qb::ftos, G->trace_inwater);
	qc::cu_bprint3(QSTR(75827, "water: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("open: ", ftos(trace_inopen), "\n");
	QBUILTIN(qb::ftos, G->trace_inopen);
	qc::cu_bprint3(QSTR(75828, "open: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("allsolid: ", ftos(trace_allsolid), "\n");
	QBUILTIN(qb::ftos, G->trace_allsolid);
	qc::cu_bprint3(QSTR(75829, "allsolid: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_traceline2 (cu_org, cu_org + v_forward * 2048, self, 0);
	qc::cu_traceline2(cu_org, cu_org + (G->v_forward * 2048.0f), G->self.ofs (), 0.0f);
	// cu_bprint3("startpos: ", vtos(cu_org), "\n");
	QBUILTIN(qb::vtos, cu_org);
	qc::cu_bprint3(QSTR(75825, "startpos: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("endpos: ", vtos(trace_endpos), "\n");
	QBUILTIN(qb::vtos, G->trace_endpos);
	qc::cu_bprint3(QSTR(75826, "endpos: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("water: ", ftos(trace_inwater), "\n");
	QBUILTIN(qb::ftos, G->trace_inwater);
	qc::cu_bprint3(QSTR(75827, "water: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("open: ", ftos(trace_inopen), "\n");
	QBUILTIN(qb::ftos, G->trace_inopen);
	qc::cu_bprint3(QSTR(75828, "open: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// cu_bprint3("allsolid: ", ftos(trace_allsolid), "\n");
	QBUILTIN(qb::ftos, G->trace_allsolid);
	qc::cu_bprint3(QSTR(75829, "allsolid: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
	// }
}

// copper/cu_dev.qc:56
void cu_dev_hitpoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_hitpoints, 2);
	float cu_zdif, t0;
	// if (!cvar("developer"))
	t0 = QBUILTINF(qb::cvar, QSTR(51092, "developer"));
	if (!QI(t0))
	{
		// bprint("start the map with developer 1 first\n");
		QBUILTIN(qb::bprint, QSTR(75830, "start the map with developer 1 first\n"));
		// return;
		return;
	}
	// bprint("----------\nRockets: ");
	QBUILTIN(qb::bprint, QSTR(75831, "----------\nRockets: "));
	// bprint(ftos(cu_num_rockets));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, G->cu_num_rockets));
	// bprint(" Zombies: ");
	QBUILTIN(qb::bprint, QSTR(75832, " Zombies: "));
	// bprint(ftos(cu_num_zombies));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, G->cu_num_zombies));
	// cu_zdif = cu_num_rockets - cu_num_zombies;
	cu_zdif = G->cu_num_rockets - G->cu_num_zombies;
	// cu_zdif = cu_max(0,cu_num_rockets);
	cu_zdif = qc::cu_max(0.0f, G->cu_num_rockets);
	// cu_ammo_total += cu_zdif * cu_DEBUG_DMG_PER_ROCKET;
	G->cu_ammo_total = G->cu_ammo_total + (cu_zdif * G->ad_CT_MISCCAM);
	// bprint("\nMonster HP: ");
	QBUILTIN(qb::bprint, QSTR(75833, "\nMonster HP: "));
	// bprint(ftos(cu_monster_health));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, G->cu_monster_health));
	// bprint("\nAmmo DP: ");
	QBUILTIN(qb::bprint, QSTR(75834, "\nAmmo DP: "));
	// bprint(ftos(cu_ammo_total));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, G->cu_ammo_total));
	// bprint("\nRATIO: ");
	QBUILTIN(qb::bprint, QSTR(75835, "\nRATIO: "));
	// bprint(ftos(cu_ammo_total / cu_monster_health));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, G->cu_ammo_total / G->cu_monster_health));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// }
}

// copper/cu_dev.qc:83
void cu_dev_warp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_warp, 3);
	const Ent self = game::self ();
	glm::vec3 cu_org;
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 8192, cu_FALSE, self);
	QBUILTIN(qb::traceline, cu_org, cu_org + (G->v_forward * 8192.0f), G->cVR_OffHand, G->self);
	// if (trace_fraction < 1.0)
	if (G->trace_fraction < 1.0f)
	{
		// cu_org = trace_endpos;
		cu_org = G->trace_endpos;
		// cu_org += trace_plane_normal * 40;
		cu_org = cu_org + (G->trace_plane_normal * 40.0f);
	}
	// setorigin(self,cu_org);
	QBUILTIN(qb::setorigin, G->self, cu_org);
	// }
}

// copper/cu_dev.qc:100
void cu_dev_serverflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_serverflags, 2);
	// cu_bprint3("SERVER FLAGS:\n========\n  ",ftos(serverflags),"  \n");
	QBUILTIN(qb::ftos, G->serverflags);
	qc::cu_bprint3(QSTR(75836, "SERVER FLAGS:\n========\n  "), QI(F(OFS_RETURN)), QSTR(75837, "  \n"));
	// if (serverflags & cu_SVFL_EPISODE1) bprint("  episode 1 completed\n");
	if ((float)((int)G->serverflags & (int)G->TRUE_) != 0.0f)
	{
		QBUILTIN(qb::bprint, QSTR(75838, "  episode 1 completed\n"));
	}
	// if (serverflags & cu_SVFL_EPISODE2) bprint("  episode 2 completed\n");
	if ((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QBUILTIN(qb::bprint, QSTR(75839, "  episode 2 completed\n"));
	}
	// if (serverflags & cu_SVFL_EPISODE3) bprint("  episode 3 completed\n");
	if ((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QBUILTIN(qb::bprint, QSTR(75840, "  episode 3 completed\n"));
	}
	// if (serverflags & cu_SVFL_EPISODE4) bprint("  episode 4 completed\n");
	if ((float)((int)G->serverflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QBUILTIN(qb::bprint, QSTR(75841, "  episode 4 completed\n"));
	}
	// if ((serverflags & cu_SVFL_ALLEPISODES) == cu_SVFL_ALLEPISODES) bprint("  all of quake completed\n");
	if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) == G->VR_GRAB_AMMO_POUCH_)
	{
		QBUILTIN(qb::bprint, QSTR(75842, "  all of quake completed\n"));
	}
	// }
}

// copper/cu_dev.qc:112
void cu_dev_invoke ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_invoke, 3);
	glm::vec3 cu_org;
	// if ((deathmatch || coop) && !cvar("developer"))
	if ((G->deathmatch || G->coop) && !QBUILTINF(qb::cvar, QSTR(51092, "developer")))
	{
		// return;
		return;
	}
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = E(G->self)->origin + E(G->self)->view_ofs;
	// cu_traceline2(cu_org, cu_org + v_forward * 8192, self, 0);
	qc::cu_traceline2(cu_org, cu_org + (G->v_forward * 8192.0f), G->self.ofs (), 0.0f);
	// if (trace_fraction < 1.0 && trace_ent)
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		// cu_activator = self;
		G->cu_activator = G->self;
		// if (trace_ent.flags & cu_FL_CLIENT)
		if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// sound (trace_ent, cu_CHAN_VOICE, "player/plyrjmp8.wav", 1, cu_ATTN_NORM);
			qc::sound(G->trace_ent.ofs (), G->VR_ATT_DAGGER_, QSTR(56561, "player/plyrjmp8.wav"), 1.0f, G->TRUE_);
			// }
			return;
		}
		// else if (trace_ent.flags & cu_FL_MONSTER)
		if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// cu_monster_kill(trace_ent);
			qc::cu_monster_kill(G->trace_ent.ofs ());
			// }
			return;
		}
		// else if (trace_ent.classname == "func_door")
		if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(56900, "func_door")))
		{
			// cu_door_force(trace_ent);
			qc::cu_door_force(G->trace_ent.ofs ());
			// }
			return;
		}
		// else if (trace_ent.classname == "func_button")
		if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(54047, "func_button")))
		{
			// cu_button_force(trace_ent);
			qc::cu_button_force(G->trace_ent.ofs ());
			// }
			return;
		}
		// else if (trace_ent.classname == "func_plat")
		if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(61014, "func_plat")))
		{
			// cu_plat_force(trace_ent);
			qc::cu_plat_force(G->trace_ent.ofs ());
			// }
			return;
		}
		// else if (trace_ent.classname == "monster_boss")
		if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53517, "monster_boss")))
		{
			// cu_SUB_CallAsSelf(cu_boss_death1, trace_ent);
			qc::cu_SUB_CallAsSelf(G->cu_boss_death1.num (), G->trace_ent.ofs ());
			// }
			return;
		}
		// else if (trace_ent.use)
		if (E(G->trace_ent)->use)
		{
			// cu_SUB_CallAsSelf(trace_ent.use, trace_ent);
			qc::cu_SUB_CallAsSelf(QI(E(G->trace_ent)->use.bits ()), G->trace_ent.ofs ());
		}
		// }
	}
}

// copper/cu_dev.qc:141
void cu_dev_reveal ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_reveal, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 8192, cu_FALSE, self);
	QBUILTIN(qb::traceline, cu_org, cu_org + (G->v_forward * 8192.0f), G->cVR_OffHand, G->self);
	// if (trace_fraction < 1.0 && trace_ent)
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		// cu_bprint3("time: ", ftos(time), "\n");
		QBUILTIN(qb::ftos, G->time);
		qc::cu_bprint3(QSTR(75843, "time: "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// eprint(trace_ent);
		QBUILTIN(qb::eprint, G->trace_ent);
		// if (trace_ent.flags & cu_FL_ONGROUND) bprint("  entity is ONGROUND\n");
		if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			QBUILTIN(qb::bprint, QSTR(75844, "  entity is ONGROUND\n"));
		}
		// if (trace_ent.flags & cu_FL_PARTIALGROUND) bprint("  entity is PARTIAL_GROUND\n");
		if ((float)((int)E(G->trace_ent)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
		{
			QBUILTIN(qb::bprint, QSTR(75845, "  entity is PARTIAL_GROUND\n"));
		}
		// if (checkbottom(trace_ent)) bprint("  checkbottom is true\n");
		t0 = QBUILTINF(qb::checkbottom, G->trace_ent) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::bprint, QSTR(75846, "  checkbottom is true\n"));
			// }
			return;
		}
		// else bprint("  checkbottom is FALSE\n");
		QBUILTIN(qb::bprint, QSTR(75847, "  checkbottom is FALSE\n"));
	}
	// }
}

// copper/cu_dev.qc:164
void cu_dev_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_trigger, 3);
	const Ent self = game::self ();
	int cu_t;
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// cu_dprint3("dev trigger impulse firing '", self.netname, "'\n");
	qc::cu_dprint3(QSTR(75848, "dev trigger impulse firing '"), QI(self->netname.bits ()), QSTR(54074, "'\n"));
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = cu_SUB_UseNextTarget( cu_t, self.netname );
	for (;;)
	{
		frame.loop (3);
		cu_t = qc::cu_SUB_UseNextTarget(cu_t, QI(self->netname.bits ()));
		// cu_activator = self;
		G->cu_activator = G->self;
		// if (!cu_t) break;
		if (!cu_t)
		{
			// }
			return;
		}
		// cu_dprint3("  fired a ", cu_t.classname, "\n");
		qc::cu_dprint3(QSTR(75849, "  fired a "), QI(E(cu_t)->classname.bits ()), QSTR(53510, "\n"));
	}
	// } while ( 1 );
}

// copper/cu_dev.qc:181
void cu_dev_impulse (float cu_i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_impulse, 2);
	int cu_t;
	// cu_bprint3("dev impulse ", ftos(cu_i), " triggering\n");
	QBUILTIN(qb::ftos, cu_i);
	qc::cu_bprint3(QSTR(75850, "dev impulse "), QI(F(OFS_RETURN)), QSTR(75851, " triggering\n"));
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = find(cu_t, classname, "tg_imp");
s794549:
	frame.loop (4);
	cu_t = QBUILTINI(qb::find, cu_t, fld::classname, QSTR(75658, "tg_imp"));
	// if (cu_t.impulse == cu_i)
	if (E(cu_t)->impulse == cu_i)
	{
		// cu_SUB_CallAsSelf(cu_t.owner.use, cu_t.owner);
		qc::cu_SUB_CallAsSelf(QI(E(E(cu_t)->owner)->use.bits ()), QI(E(cu_t)->owner.bits ()));
	}
	// } while ( cu_t != world );
	if (cu_t != G->world.ofs ()) goto s794549;
	// }
}

// copper/cu_dev.qc:194
void cu_dev_impulse_list ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_impulse_list, 2);
	int cu_t;
	// bprint("dev impulses:\n");
	QBUILTIN(qb::bprint, QSTR(75852, "dev impulses:\n"));
	// cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = find(cu_t, classname, "tg_imp");
s794567:
	frame.loop (4);
	cu_t = QBUILTINI(qb::find, cu_t, fld::classname, QSTR(75658, "tg_imp"));
	// if (cu_t)
	if (cu_t)
	{
		// cu_bprint4("  ", ftos(cu_t.impulse), ": ", cu_t.owner.classname);
		QBUILTIN(qb::ftos, E(cu_t)->impulse);
		qc::cu_bprint4(QSTR(67955, "  "), QI(F(OFS_RETURN)), QSTR(73796, ": "), QI(E(E(cu_t)->owner)->classname.bits ()));
		// if (cu_t.owner.targetname != cu_string_null)
		if (QI(QCPP_SNE(E(E(cu_t)->owner)->targetname, G->cu_string_null)))
		{
			// cu_bprint3(", tname: ", cu_t.owner.targetname, "\n");
			qc::cu_bprint3(QSTR(75853, ", tname: "), QI(E(E(cu_t)->owner)->targetname.bits ()), QSTR(53510, "\n"));
			// else
			// bprint("\n");
		}
		else
		{
			QBUILTIN(qb::bprint, QSTR(53510, "\n"));
			// } while ( cu_t != world );
		}
	}
	if (cu_t != G->world.ofs ()) goto s794567;
	// bprint("end of list.\n");
	QBUILTIN(qb::bprint, QSTR(75854, "end of list.\n"));
	// }
}

// copper/cu_dev.qc:213
void cu_dev_enemychain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_enemychain, 2);
	const Ent self = game::self ();
	float cu_i, t0;
	int cu_e;
	glm::vec3 cu_org;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, self->v_angle);
	// cu_org = self.origin + self.view_ofs;
	cu_org = self->origin + self->view_ofs;
	// traceline (cu_org, cu_org + v_forward * 8192, cu_FALSE, self);
	QBUILTIN(qb::traceline, cu_org, cu_org + (G->v_forward * 8192.0f), G->cVR_OffHand, G->self);
	// cu_i = 0;
	cu_i = 0.0f;
	// if (trace_fraction < 1.0 && trace_ent)
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		// cu_e = trace_ent;
		cu_e = G->trace_ent.ofs ();
		// cu_bprint5(ftos(cu_i),": ",cu_e.classname," at ~ ",vtos((cu_e.absmin + cu_e.absmax)* 0.5));
s794615:
		frame.loop (2);
		QBUILTIN(qb::ftos, cu_i);
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::vtos, (E(cu_e)->absmin + E(cu_e)->absmax) * 0.5f);
		qc::cu_bprint5(QI(t0), QSTR(73796, ": "), QI(E(cu_e)->classname.bits ()), QSTR(75855, " at ~ "), QI(F(OFS_RETURN)));
		// bprint("\n");
		QBUILTIN(qb::bprint, QSTR(53510, "\n"));
		// cu_e = cu_e.enemy;
		cu_e = E(cu_e)->enemy.ofs ();
		// cu_i += 1;
		cu_i = cu_i + 1.0f;
		// while (cu_e != trace_ent);
		if (cu_e != G->trace_ent.ofs ()) goto s794615;
	}
	// }
}

// copper/cu_dev.qc:238
void cu_dev_remaining_monsters ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_remaining_monsters, 3);
	float t0, t1;
	int cu_mon;
	// entity cu_mon = world;
	cu_mon = G->world.ofs ();
	// bprint("Remaining monsters and spawners:\n");
	QBUILTIN(qb::bprint, QSTR(75856, "Remaining monsters and spawners:\n"));
	// cu_mon = nextent(cu_mon);
s794639:
	frame.loop (2);
	cu_mon = QBUILTINI(qb::nextent, cu_mon);
	// if (cu_mon.flags & cu_FL_MONSTER)
	if ((float)((int)E(cu_mon)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (cu_mon.health <= 0 || cu_mon.deadflag ||
		t1 = E(cu_mon)->deadflag;
		t0 = (E(cu_mon)->health <= 0.0f) || t1;
		if (!QI(t0))
		{
			// (cu_mon.cu_type == "zombie" && cu_mon.cu_customflags & cu_CFL_RETURNED)) // no returned zombies on nightmare
			t1 = QCPP_SEQ(E(cu_mon)->cu_type, QSTR(55627, "zombie")) && (float)((int)E(cu_mon)->cu_customflags & (int)G->TRUE_);
		}
		if (t0 || t1)
		{
			// continue;
			// cu_bprint4(cu_mon.classname, " at ", vtos(cu_mon.origin), "\n");
		}
		else
		{
			QBUILTIN(qb::vtos, E(cu_mon)->origin);
			qc::cu_bprint4(QI(E(cu_mon)->classname.bits ()), QSTR(53810, " at "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
			// else if (cu_mon.cu_customflags & cu_CFL_SPAWNER)
		}
	}
	else if ((float)((int)E(cu_mon)->cu_customflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// if (cu_mon.count <= 0) continue;
		if (E(cu_mon)->count <= 0.0f)
		{
			// cu_bprint4(cu_mon.classname, " at ", vtos(cu_mon.origin), " (spawner: ");
		}
		else
		{
			QBUILTIN(qb::vtos, E(cu_mon)->origin);
			qc::cu_bprint4(QI(E(cu_mon)->classname.bits ()), QSTR(53810, " at "), QI(F(OFS_RETURN)), QSTR(75857, " (spawner: "));
			// cu_bprint_int(cu_mon.count);
			qc::cu_bprint_int(E(cu_mon)->count);
			// cu_bprint3(" remaining, named '", cu_mon.targetname ,"')\n");
			qc::cu_bprint3(QSTR(75858, " remaining, named '"), QI(E(cu_mon)->targetname.bits ()), QSTR(75859, "')\n"));
			// } while (cu_mon != world);
		}
	}
	if (cu_mon != G->world.ofs ()) goto s794639;
	// bprint("end of list.\n----------\n");
	QBUILTIN(qb::bprint, QSTR(75860, "end of list.\n----------\n"));
	// }
}

// copper/cu_dev.qc:264
void cu_dev_i_cant_see ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_i_cant_see, 2);
	// if (cu_icantsee)
	if (G->cu_icantsee != 0.0f)
	{
		// lightstyle(0, "m");
		QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
		// else
		// lightstyle(0, "z");
	}
	else
	{
		QBUILTIN(qb::lightstyle, 0.0f, QSTR(55421, "z"));
		// cu_icantsee = !cu_icantsee;
	}
	G->cu_icantsee = !G->cu_icantsee;
	// cu_initCleanup = 2;
	G->cu_initCleanup = 2.0f;
	// }
}

// copper/cu_dev.qc:275
void cu_dev_whatami ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_whatami, 2);
	// eprint(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(794707, 1, 28); // eprint
	// }
}

// copper/cu_dev.qc:284
void cu_dev_add_meatball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dev_add_meatball, 1);
	int cu_meatball, cu_spot;
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// entity cu_meatball = spawn();
	cu_meatball = QBUILTINI(qb::spawn);
	// entity cu_spot = cu_SelectSpawnPoint();
	cu_spot = qc::cu_SelectSpawnPoint();
	// cu_meatball.classname = "meatball";
	Ent (cu_meatball).set (&qfields::classname, game::Str (QSTR(75861, "meatball")));
	// setmodel(cu_meatball, "progs/player.mdl");
	QBUILTIN(qb::setmodel, cu_meatball, QSTR(55482, "progs/player.mdl"));
	// setsize(cu_meatball,cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	QBUILTIN(qb::setsize, cu_meatball, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// setorigin(cu_meatball,cu_spot.origin);
	QBUILTIN(qb::setorigin, cu_meatball, E(cu_spot)->origin);
	// cu_meatball.angles = cu_spot.mangle;
	Ent (cu_meatball).set (&qfields::angles, E(cu_spot)->mangle);
	// cu_meatball.solid = cu_SOLID_NOT;
	Ent (cu_meatball).set (&qfields::solid, 0.0f);
	// cu_meatball.movetype = cu_MOVETYPE_NONE;
	Ent (cu_meatball).set (&qfields::movetype, 0.0f);
	// cu_meatball.pos1 = '12 12 16';
	Ent (cu_meatball).set (&qfields::pos1, glm::vec3(12.0f, 12.0f, 16.0f));
	// cu_meatball.frame = 12;
	Ent (cu_meatball).set (&qfields::frame, 12.0f);
	// cu_meatball.think = cu_misc_model_animate;
	Ent (cu_meatball).set (&qfields::think, G->cu_misc_model_animate);
	// cu_meatball.speed = 0.1;
	Ent (cu_meatball).set (&qfields::speed, 0.100000001f);
	// cu_meatball.nextthink = time + 0.1;
	Ent (cu_meatball).set (&qfields::nextthink, G->time + 0.100000001f);
	// sound (cu_meatball, cu_CHAN_VOICE, "items/itembk2.wav", 1, cu_ATTN_NONE);
	qc::sound(cu_meatball, G->VR_ATT_DAGGER_, QSTR(53877, "items/itembk2.wav"), 1.0f, G->cVR_OffHand);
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
	const FnFrame frame (fnum::cu_dev_remove_meatball, 1);
	int cu_meatball;
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// entity cu_meatball = find(world,classname,"meatball");
	cu_meatball = QBUILTINI(qb::find, G->world, fld::classname, QSTR(75861, "meatball"));
	// if (cu_meatball)
	if (cu_meatball)
	{
		// sound (cu_meatball, cu_CHAN_BODY, "player/tornoff2.wav", 1, cu_ATTN_NONE);
		qc::sound(cu_meatball, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55763, "player/tornoff2.wav"), 1.0f, G->cVR_OffHand);
		// remove(cu_meatball);
		QBUILTIN(qb::remove, cu_meatball);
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
	float *const qg = qcvm->globals;
	qc::cu_dev_test ();
	QCPP_DONEG();
}
void cu_dev_tracetest ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_tracetest ();
	QCPP_DONEG();
}
void cu_dev_hitpoints ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_hitpoints ();
	QCPP_DONEG();
}
void cu_dev_warp ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_warp ();
	QCPP_DONEG();
}
void cu_dev_serverflags ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_serverflags ();
	QCPP_DONEG();
}
void cu_dev_invoke ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_invoke ();
	QCPP_DONEG();
}
void cu_dev_reveal ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_reveal ();
	QCPP_DONEG();
}
void cu_dev_trigger ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_trigger ();
	QCPP_DONEG();
}
void cu_dev_impulse ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_impulse (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_dev_impulse_list ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_impulse_list ();
	QCPP_DONEG();
}
void cu_dev_enemychain ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_enemychain ();
	QCPP_DONEG();
}
void cu_dev_remaining_monsters ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_remaining_monsters ();
	QCPP_DONEG();
}
void cu_dev_i_cant_see ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_i_cant_see ();
	QCPP_DONEG();
}
void cu_dev_whatami ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_whatami ();
	QCPP_DONEG();
}
void cu_dev_add_meatball ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_add_meatball ();
	QCPP_DONEG();
}
void cu_dev_remove_meatball ()
{
	float *const qg = qcvm->globals;
	qc::cu_dev_remove_meatball ();
	QCPP_DONEG();
}
} // namespace qct
