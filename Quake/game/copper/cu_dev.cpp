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
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_dev.qc:14
void cu_dev_test (Ent self)
{
	QCPP_FN (cu_dev_test);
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
		qc::cu_bprint4 (E (cu_head)->classname, QS (" @ "), game::Str (QI (F (OFS_RETURN))), QS ("\n"));
		cu_head = E (cu_head)->chain.ofs ();
	}
	bi::bprint (QS ("-----\n"));
}

// copper/cu_dev.qc:33
void cu_dev_tracetest (Ent self)
{
	QCPP_FN (cu_dev_tracetest);
	bi::makevectors (self->v_angle);
	glm::vec3 cu_org = self->origin + self->view_ofs;
	bi::traceline (cu_org, cu_org + (G->v_forward * 2048.0f), 0.0f, self);
	qc::cu_bprint3 (QS ("startpos: "), game::Str (QI (bi::vtos (cu_org).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("endpos: "), game::Str (QI (bi::vtos (G->trace_endpos).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("water: "), game::Str (QI (bi::ftos (G->trace_inwater).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("open: "), game::Str (QI (bi::ftos (G->trace_inopen).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("allsolid: "), game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), QS ("\n"));
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 2048.0f), self, 0.0f);
	qc::cu_bprint3 (QS ("startpos: "), game::Str (QI (bi::vtos (cu_org).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("endpos: "), game::Str (QI (bi::vtos (G->trace_endpos).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("water: "), game::Str (QI (bi::ftos (G->trace_inwater).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("open: "), game::Str (QI (bi::ftos (G->trace_inopen).bits ())), QS ("\n"));
	qc::cu_bprint3 (QS ("allsolid: "), game::Str (QI (bi::ftos (G->trace_allsolid).bits ())), QS ("\n"));
}

// copper/cu_dev.qc:56
void cu_dev_hitpoints ()
{
	QCPP_FN (cu_dev_hitpoints);
	if (!QI (bi::cvar (QS ("developer"))))
	{
		bi::bprint (QS ("start the map with developer 1 first\n"));
		return;
	}
	game::bprint (QS ("----------\nRockets: "), G->cu_num_rockets, QS (" Zombies: "), G->cu_num_zombies);
	float cu_zdif = G->cu_num_rockets - G->cu_num_zombies;
	cu_zdif = qc::cu_max (0.0f, G->cu_num_rockets);
	G->cu_ammo_total = G->cu_ammo_total + (cu_zdif * qk::cu_DEBUG_DMG_PER_ROCKET);
	game::bprint (QS ("\nMonster HP: "),
	              G->cu_monster_health,
	              QS ("\nAmmo DP: "),
	              G->cu_ammo_total,
	              QS ("\nRATIO: "),
	              G->cu_ammo_total / G->cu_monster_health,
	              QS ("\n"));
}

// copper/cu_dev.qc:83
void cu_dev_warp (Ent self)
{
	QCPP_FN (cu_dev_warp);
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
	QCPP_FN (cu_dev_serverflags);
	qc::cu_bprint3 (QS ("SERVER FLAGS:\n========\n  "), game::Str (QI (bi::ftos (G->serverflags).bits ())), QS ("  \n"));
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE1) != 0.0f)
	{
		bi::bprint (QS ("  episode 1 completed\n"));
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE2) != 0.0f)
	{
		bi::bprint (QS ("  episode 2 completed\n"));
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE3) != 0.0f)
	{
		bi::bprint (QS ("  episode 3 completed\n"));
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE4) != 0.0f)
	{
		bi::bprint (QS ("  episode 4 completed\n"));
	}
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_ALLEPISODES) == qk::cu_SVFL_ALLEPISODES)
	{
		bi::bprint (QS ("  all of quake completed\n"));
	}
}

// copper/cu_dev.qc:112
void cu_dev_invoke ()
{
	QCPP_FN (cu_dev_invoke);
	if ((G->deathmatch || G->coop) && !bi::cvar (QS ("developer")))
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
			qc::sound (G->trace_ent, qk::CHAN_VOICE, QS ("player/plyrjmp8.wav"), 1.0f, qk::ATTN_NORM);
			return;
		}
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			qc::cu_monster_kill (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, QS ("func_door")))
		{
			qc::cu_door_force (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, QS ("func_button")))
		{
			qc::cu_button_force (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, QS ("func_plat")))
		{
			qc::cu_plat_force (G->trace_ent);
			return;
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, QS ("monster_boss")))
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
	QCPP_FN (cu_dev_reveal);
	bi::makevectors (self->v_angle);
	glm::vec3 cu_org = self->origin + self->view_ofs;
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), 0.0f, self);
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		qc::cu_bprint3 (QS ("time: "), game::Str (QI (bi::ftos (G->time).bits ())), QS ("\n"));
		bi::eprint (G->trace_ent);
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			bi::bprint (QS ("  entity is ONGROUND\n"));
		}
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_PARTIALGROUND) != 0.0f)
		{
			bi::bprint (QS ("  entity is PARTIAL_GROUND\n"));
		}
		if (bi::checkbottom (G->trace_ent) != 0.0f)
		{
			bi::bprint (QS ("  checkbottom is true\n"));
			return;
		}
		bi::bprint (QS ("  checkbottom is FALSE\n"));
	}
}

// copper/cu_dev.qc:164
void cu_dev_trigger ()
{
	QCPP_FN (cu_dev_trigger);
	const Ent self = game::self ();
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::cu_dprint3 (QS ("dev trigger impulse firing '"), self->netname, QS ("'\n"));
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
		qc::cu_dprint3 (QS ("  fired a "), E (cu_t)->classname, QS ("\n"));
	}
}

// copper/cu_dev.qc:181
void cu_dev_impulse (float cu_i)
{
	QCPP_FN (cu_dev_impulse);
	int cu_t;
	qc::cu_bprint3 (QS ("dev impulse "), game::Str (QI (bi::ftos (cu_i).bits ())), QS (" triggering\n"));
	G->cu_activator = G->self;
	cu_t = G->world.ofs ();
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::classname, QS ("tg_imp")).ofs ();
		if (E (cu_t)->impulse == cu_i)
		{
			qc::cu_SUB_CallAsSelf (game::Fn (QI (E (E (cu_t)->owner)->use.bits ())), E (cu_t)->owner);
		}
	} while (cu_t != G->world.ofs ());
}

// copper/cu_dev.qc:194
void cu_dev_impulse_list ()
{
	QCPP_FN (cu_dev_impulse_list);
	int cu_t;
	bi::bprint (QS ("dev impulses:\n"));
	cu_t = G->world.ofs ();
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::classname, QS ("tg_imp")).ofs ();
		if (cu_t)
		{
			qc::cu_bprint4 (QS ("  "),
			                game::Str (QI (bi::ftos (E (cu_t)->impulse).bits ())),
			                QS (": "),
			                game::Str (QI (E (E (cu_t)->owner)->classname.bits ())));
			if (QI (QCPP_SNE (E (E (cu_t)->owner)->targetname, G->cu_string_null)))
			{
				qc::cu_bprint3 (QS (", tname: "), game::Str (QI (E (E (cu_t)->owner)->targetname.bits ())), QS ("\n"));
			}
			else
			{
				bi::bprint (QS ("\n"));
			}
		}
	} while (cu_t != G->world.ofs ());
	bi::bprint (QS ("end of list.\n"));
}

// copper/cu_dev.qc:213
void cu_dev_enemychain (Ent self)
{
	QCPP_FN (cu_dev_enemychain);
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
			                QS (": "),
			                E (cu_e)->classname,
			                QS (" at ~ "),
			                game::Str (QI (bi::vtos ((E (cu_e)->absmin + E (cu_e)->absmax) * 0.5f).bits ())));
			bi::bprint (QS ("\n"));
			cu_e = E (cu_e)->enemy.ofs ();
			cu_i = cu_i + 1.0f;
		} while (cu_e != G->trace_ent.ofs ());
	}
}

// copper/cu_dev.qc:238
void cu_dev_remaining_monsters ()
{
	QCPP_FN (cu_dev_remaining_monsters);
	float t0, t1;
	int cu_mon;
	cu_mon = G->world.ofs ();
	bi::bprint (QS ("Remaining monsters and spawners:\n"));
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
				t1 = QCPP_SEQ (E (cu_mon)->cu_type, QS ("zombie")) &&
				     (float)((int)E (cu_mon)->cu_customflags & (int)qk::cu_CFL_RETURNED);
			}
			if (t0 || t1)
			{
			}
			else
			{
				qc::cu_bprint4 (E (cu_mon)->classname,
				                QS (" at "),
				                game::Str (QI (bi::vtos (E (cu_mon)->origin).bits ())),
				                QS ("\n"));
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
				                QS (" at "),
				                game::Str (QI (bi::vtos (E (cu_mon)->origin).bits ())),
				                QS (" (spawner: "));
				qc::cu_bprint_int (E (cu_mon)->count);
				qc::cu_bprint3 (QS (" remaining, named '"), E (cu_mon)->targetname, QS ("')\n"));
			}
		}
	} while (cu_mon != G->world.ofs ());
	bi::bprint (QS ("end of list.\n----------\n"));
}

// copper/cu_dev.qc:264
void cu_dev_i_cant_see ()
{
	QCPP_FN (cu_dev_i_cant_see);
	if (G->cu_icantsee != 0.0f)
	{
		bi::lightstyle (0.0f, QS ("m"));
	}
	else
	{
		bi::lightstyle (0.0f, QS ("z"));
	}
	G->cu_icantsee = !G->cu_icantsee;
	G->cu_initCleanup = 2.0f;
}

// copper/cu_dev.qc:275
void cu_dev_whatami (Ent self)
{
	QCPP_FN (cu_dev_whatami);
	bi::eprint (self);
}

// copper/cu_dev.qc:284
void cu_dev_add_meatball ()
{
	QCPP_FN (cu_dev_add_meatball);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_meatball = bi::spawn ().ofs ();
	int cu_spot = qc::cu_SelectSpawnPoint (game::self ()).ofs ();
	Ent (cu_meatball).set (&qfields::classname, QS ("meatball"));
	bi::setmodel (Ent (cu_meatball), QS ("progs/player.mdl"));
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
	qc::sound (Ent (cu_meatball), qk::CHAN_VOICE, QS ("items/itembk2.wav"), 1.0f, qk::ATTN_NONE);
	G->cu_clients = G->cu_clients + 1.0f;
	G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
}

// copper/cu_dev.qc:310
void cu_dev_remove_meatball ()
{
	QCPP_FN (cu_dev_remove_meatball);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_meatball = bi::find (G->world, fld::classname, QS ("meatball")).ofs ();
	if (cu_meatball)
	{
		qc::sound (Ent (cu_meatball), qk::CHAN_BODY, QS ("player/tornoff2.wav"), 1.0f, qk::ATTN_NONE);
		bi::remove (Ent (cu_meatball));
		G->cu_clients = G->cu_clients - 1.0f;
		G->cu_clientsAlive = G->cu_clientsAlive - 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
