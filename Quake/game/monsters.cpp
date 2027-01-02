// monsters.cpp -- the game code of QuakeC's monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_mg.h"
#include "decls/vr_stealth.h"
#include "gview/monsters.h"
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

// monsters.qc:22
void monster_use (Ent self)
{
	QCPP_FN (monster_use);
	// AD support: used by AD's triggers, whose activator is AD's (vr_ad_bridge.qc)
	qc::AD_SyncActivator ();
	if (self->enemy)
	{
		return;
	}
	if (self->health <= 0.0f)
	{
		return;
	}
	if (qc::VR_ItemUtil_EntHasItem (G->activator, qk::IID_INVISIBILITY) != 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->activator)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->activator)->classname, QS ("player"))))
	{
		return;
	}
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::FoundTarget));
}

// monsters.qc:55
void monster_death_use ()
{
	QCPP_FN (monster_death_use);
	const Ent self = game::self ();
	if ((float)((int)self->flags & (int)qk::FL_FLY) != 0.0f)
	{
		QSETF (G->self, fld::flags, 186673, self->flags - qk::FL_FLY);
	}
	if ((float)((int)self->flags & (int)qk::FL_SWIM) != 0.0f)
	{
		QSETF (G->self, fld::flags, 186681, self->flags - qk::FL_SWIM);
	}
	// if(!self.target && /* HONEY ./ !self.killtarget)
	if (QCPP_SNOT (self->target) && QCPP_SNOT (self->killtarget) && !qc::VR_CU_MoreTargets (self))
	{
		return;
	}
	G->activator = qc::CU_Rules () ? qc::VR_CU_PlayerBehind (self) : Ent (self->enemy);
	qc::SUB_UseTargets ();
}

// Copper maps place live monsters in hazards (cu_monster_start_go). Sample
// after floor placement, including deferred spawns. Dwell also places guards
// fully underwater, where Quake VR would otherwise drown them before a fight.
static void copperSpawnLiquid (Ent monster)
{
	if (!qc::CU_Rules ())
		return;

	const float kind = qc::VR_Liquid_AtFeet (monster);
	if (kind == qk::CONTENT_SLIME || kind == qk::CONTENT_LAVA ||
	    (kind == qk::CONTENT_WATER && qc::VR_Liquid_Level (monster) == 3.0f))
	{
		monster.set (&qfields::cu_customflags, (float)((int)monster->cu_customflags | (int)qk::cu_CFL_LIQUID_IMMUNE));
		monster.set (&qfields::vr_liquid_in, kind);
	}
}

static void walkMonsterCombat (Ent m)
{
	m.set (&qfields::takedamage, qk::DAMAGE_AIM);
	if (!m->yaw_speed)
		m.set (&qfields::yaw_speed, 20.0f);
	m.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	m.set (&qfields::use, game::Fn (fnum::monster_use));
}

// Older saves can have a walker already hunting a player despite never
// running walkmonster_start_go (vr_foeai_hunt). Require the missing startup
// fields together. Don't replay the floor drop, targets or animation.
void VR_RepairHuntedMonsters ()
{
	QCPP_VM ();
	for (Ent m = bi::nextent (G->world); m; m = bi::nextent (m))
	{
		if (!((int)m->flags & (int)qk::FL_MONSTER) || m->movetype != qk::MOVETYPE_STEP || m->solid != qk::SOLID_SLIDEBOX ||
		    m->health <= 0.0f || m->deadflag || m->takedamage != qk::DAMAGE_NO || m->max_health || m->use ||
		    m->yaw_speed || m->view_ofs != glm::vec3 (0.0f) || !m->th_run || !m->think ||
		    m->think == game::Fn (fnum::walkmonster_start_go) || !m->show_hostile || !m->enemy ||
		    !((int)m->enemy->flags & (int)qk::FL_CLIENT))
			continue;
		m.set (&qfields::max_health, m->health);
		walkMonsterCombat (m);
	}
}

// monsters.qc:73
void walkmonster_start_go ()
{
	QCPP_FN (walkmonster_start_go);
	if (!QI (E (G->self)->max_health))
	{
		// VR: its full health (vr_knockdown.qc: the damage it has taken)
		game::self ().set (&qfields::max_health, E (G->self)->health);
	}
	// raise off floor a bit
	QSETF (G->self, fld::origin_z, 186701, E (G->self)->origin.z + 1.0f);
	if (QCPP_SEQ (E (G->self)->classname, QS ("monster_tarbaby")) && !qc::VR_OtherFlags () &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TBABY_HIPHOP))
	{
	}
	else
	{
		bi::droptofloor ();
	}
	walkMonsterCombat (game::self ());
	QSETF (G->self, fld::ideal_yaw, 186720, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	QSETF (G->self, fld::flags, 186732, (float)((int)E (G->self)->flags | (int)qk::FL_MONSTER));
	copperSpawnLiquid (game::self ());
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
		if (!E (G->self)->movetarget)
		{
			bi::dprint (QS ("Monster can't find target at "));
			bi::dprint (bi::vtos (E (G->self)->origin));
			bi::dprint (QS ("\n"));
		}
		if (QCPP_SEQ (E (E (G->self)->movetarget)->classname, QS ("path_corner")))
		{
			if (!QI (qc::MG_MonsterStartPaused ()))
			{
				QCALLD (E (G->self)->th_walk);
			}
		}
		else
		{
			game::self ().set (&qfields::pausetime, 100000000.0f);
			QCALLD (E (G->self)->th_stand);
		}
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		QCALLD (E (G->self)->th_stand);
	}
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_ANGRY))
	{
		if ((float)((int)E (G->activator)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			return;
		}
		if ((float)((int)E (G->activator)->flags & (int)qk::FL_NOTARGET) != 0.0f)
		{
			return;
		}
		game::self ().set (&qfields::enemy, G->activator);
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		game::self ().set (&qfields::think, game::Fn (fnum::FoundTarget));
	}
	else if (E (G->self)->think != E (G->self)->th_run && E (G->self)->think != game::Fn (fnum::FoundTarget) &&
	         !qc::VR_Stealth_Waking (game::self ()))
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	game::self ().set (&qfields::nextthink, E (G->self)->nextthink + (qbi::random () * 0.5f));
}

// monsters.qc:149
void walkmonster_start (Ent self)
{
	QCPP_FN (walkmonster_start);
	if (qc::MG_MonsterPrepare (self, game::Fn (fnum::walkmonster_start_go)) != 0.0f)
	{
		return;
	}
	// AD's, Copper's delayed spawns and keys (vr_rules_monsters.qc)
	if (qc::VR_SF_MonsterPrepare (self, game::Fn (fnum::walkmonster_start_go)) != 0.0f)
	{
		return;
	}
	// VR: a beast's armour roll (rottweilers, ogres, fiends)
	qc::VR_BeastArmour_Spawn (self);
	if (!self->vr_ag)
		qc::VR_Attr_Spawned (self);
	self.set (&qfields::nextthink, self->nextthink + (qbi::random () * 0.5f));
	QSETF (self, fld::flags, 186839, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::think, game::Fn (fnum::walkmonster_start_go));
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN) &&
	    (!G->intermission_running))
	{
		qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), 12.0f);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
}

// monsters.qc:173
void flymonster_start_go ()
{
	QCPP_FN (flymonster_start_go);
	if (!QI (E (G->self)->max_health))
	{
		// VR: its full health (vr_knockdown.qc: the damage it has taken)
		game::self ().set (&qfields::max_health, E (G->self)->health);
	}
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	QSETF (G->self, fld::ideal_yaw, 186871, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	if (!QI (E (G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, 10.0f);
	}
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	game::self ().set (&qfields::use, game::Fn (fnum::monster_use));
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
	QSETF (G->self, fld::flags, 186887, (float)((int)E (G->self)->flags | (int)qk::FL_MONSTER));
	copperSpawnLiquid (game::self ());
	if (!QI (bi::walkmove (0.0f, 0.0f)))
	{
		bi::dprint (QS ("flymonster in wall!\n"));
		bi::dprint (E (G->self)->classname);
		bi::dprint (QS (" at "));
		bi::dprint (bi::vtos (E (G->self)->origin));
		bi::dprint (QS ("\n"));
	}
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		if (!E (G->self)->movetarget)
		{
			bi::dprint (QS ("Monster can't find target at "));
			bi::dprint (bi::vtos (E (G->self)->origin));
			bi::dprint (QS ("\n"));
		}
		if (QCPP_SEQ (E (E (G->self)->movetarget)->classname, QS ("path_corner")))
		{
			if (!QI (qc::MG_MonsterStartPaused ()))
			{
				QCALLD (E (G->self)->th_walk);
			}
		}
		else
		{
			game::self ().set (&qfields::pausetime, 100000000.0f);
			QCALLD (E (G->self)->th_stand);
		}
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		QCALLD (E (G->self)->th_stand);
	}
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_ANGRY))
	{
		if ((float)((int)E (G->activator)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			return;
		}
		if ((float)((int)E (G->activator)->flags & (int)qk::FL_NOTARGET) != 0.0f)
		{
			return;
		}
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		game::self ().set (&qfields::think, game::Fn (fnum::FoundTarget));
		return;
	}
	if (E (G->self)->think != E (G->self)->th_run && E (G->self)->think != game::Fn (fnum::FoundTarget) &&
	    !qc::VR_Stealth_Waking (game::self ()))
	{
		game::self ().set (&qfields::enemy, G->world);
	}
}

// monsters.qc:239
void flymonster_start (Ent self)
{
	QCPP_FN (flymonster_start);
	if (qc::MG_MonsterPrepare (self, game::Fn (fnum::flymonster_start_go)) != 0.0f)
	{
		return;
	}
	// AD's, Copper's delayed spawns and keys (vr_rules_monsters.qc)
	if (qc::VR_SF_MonsterPrepare (self, game::Fn (fnum::flymonster_start_go)) != 0.0f)
	{
		return;
	}
	// VR: a beast's armour roll (scrags)
	qc::VR_BeastArmour_Spawn (self);
	if (!self->vr_ag)
		qc::VR_Attr_Spawned (self);
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::nextthink, self->nextthink + (qbi::random () * 0.5f));
	QSETF (self, fld::flags, 186998, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::think, game::Fn (fnum::flymonster_start_go));
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN) &&
	    (!G->intermission_running))
	{
		qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), 12.0f);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
}

// monsters.qc:263
void swimmonster_start_go ()
{
	QCPP_FN (swimmonster_start_go);
	if (!QI (E (G->self)->max_health))
	{
		// VR: its full health (vr_knockdown.qc: the damage it has taken)
		game::self ().set (&qfields::max_health, E (G->self)->health);
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	QSETF (G->self, fld::ideal_yaw, 187035, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	if (!QI (E (G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, 10.0f);
	}
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 10.0f));
	game::self ().set (&qfields::use, game::Fn (fnum::monster_use));
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_SWIM));
	QSETF (G->self, fld::flags, 187051, (float)((int)E (G->self)->flags | (int)qk::FL_MONSTER));
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		if (!E (G->self)->movetarget)
		{
			bi::dprint (QS ("Monster can't find target at "));
			bi::dprint (bi::vtos (E (G->self)->origin));
			bi::dprint (QS ("\n"));
		}
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
		if (!QI (qc::MG_MonsterStartPaused ()))
		{
			QCALLD (E (G->self)->th_walk);
		}
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		QCALLD (E (G->self)->th_stand);
	}
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_ANGRY))
	{
		if ((float)((int)E (G->activator)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			return;
		}
		if ((float)((int)E (G->activator)->flags & (int)qk::FL_NOTARGET) != 0.0f)
		{
			return;
		}
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		game::self ().set (&qfields::think, game::Fn (fnum::FoundTarget));
	}
	else if (E (G->self)->think != E (G->self)->th_run && E (G->self)->think != game::Fn (fnum::FoundTarget) &&
	         !qc::VR_Stealth_Waking (game::self ()))
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	game::self ().set (&qfields::nextthink, E (G->self)->nextthink + (qbi::random () * 0.5f));
}

// monsters.qc:325
void swimmonster_start (Ent self)
{
	QCPP_FN (swimmonster_start);
	if (qc::MG_MonsterPrepare (self, game::Fn (fnum::swimmonster_start_go)) != 0.0f)
	{
		return;
	}
	// AD's, Copper's delayed spawns and keys (vr_rules_monsters.qc)
	if (qc::VR_SF_MonsterPrepare (self, game::Fn (fnum::swimmonster_start_go)) != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	QSETF (self, fld::nextthink, 187147, self->nextthink + (qbi::random () * 0.5f));
	self.set (&qfields::think, game::Fn (fnum::swimmonster_start_go));
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN) &&
	    (!G->intermission_running))
	{
		qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), 12.0f);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
