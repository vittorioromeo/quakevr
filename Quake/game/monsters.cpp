// monsters.cpp -- the game code of QuakeC's monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int origin_z = 12;
constexpr int ideal_yaw = 85;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int monster_use = 2451;
constexpr int monster_death_use = 2452;
constexpr int walkmonster_start_go = 2453;
constexpr int walkmonster_start = 2454;
constexpr int flymonster_start_go = 2455;
constexpr int flymonster_start = 2456;
constexpr int swimmonster_start_go = 2457;
constexpr int swimmonster_start = 2458;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm flymonster_in_wall_nl {56752}; // "flymonster in wall!\n"
constexpr game::StrImm monster_can_t_find_target_at {56751}; // "Monster can't find target at "
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// monsters.qc:22
void monster_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_use);
	int t0;
	// AD_SyncActivator(); // AD support: used by AD's triggers, whose activator is AD's (vr_ad_bridge.qc)
	qc::AD_SyncActivator ();
	// if(self.enemy)
	if (self->enemy)
	{
		// return;
		return;
	}
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(VR_ItemUtil_EntHasItem(activator, IID_INVISIBILITY))
	t0 = QI (qc::VR_ItemUtil_EntHasItem (G->activator, G->AID_PLASMA_) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if(activator.flags & FL_NOTARGET)
	if ((float)((int)E (G->activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// return;
		return;
	}
	// if(activator.classname != "player")
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = FoundTarget;
	self.set (&qfields::think, G->FoundTarget);
	// };
}

// monsters.qc:55
void monster_death_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_death_use);
	const Ent self = game::self ();
	float t0;
	int t1 = I (80749); // (read before written on a path: the VM's slot)
	// if(self.flags & FL_FLY)
	if ((float)((int)self->flags & (int)G->TRUE_) != 0.0f)
	{
		// self.flags = self.flags - FL_FLY;
		t1 = QCPP_ADDRESS (G->self, fld::flags, 186673);
		QCPP_STOREP (t1, QI (self->flags - G->TRUE_));
	}
	// if(self.flags & FL_SWIM)
	if ((float)((int)self->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.flags = self.flags - FL_SWIM;
		t1 = QCPP_ADDRESS (G->self, fld::flags, 186681);
		QCPP_STOREP (t1, QI (self->flags - G->VR_ATT_DAGGER_));
	}
	// if(!self.target && /* HONEY ./ !self.killtarget)
	t0 = QCPP_SNOT (self->target);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNOT (self->killtarget));
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// };
}

// monsters.qc:73
void walkmonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::walkmonster_start_go);
	float t2 = F (80750); // (read before written on a path: the VM's slot)
	float t0;
	int t1;
	// if(!self.max_health)
	if (!QI (E (G->self)->max_health))
	{
		// self.max_health = self.health; // VR: its full health (vr_knockdown.qc: the damage it has taken)
		game::self ().set (&qfields::max_health, E (G->self)->health);
	}
	// self.origin_z = self.origin_z + 1;    // raise off floor a bit
	t1 = QCPP_ADDRESS (G->self, fld::origin_z, 186701);
	QCPP_STOREP (t1, QI (E (G->self)->origin.z + 1.0f));
	// if(self.classname == "monster_tarbaby" &&
	t0 = QCPP_SEQ (E (G->self)->classname, qstr::monster_tarbaby);
	if (QI (t0))
	{
		// (!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_HIPHOP)))
		t1 = QI (!qc::VR_OtherFlags ());
		if (t1)
		{
			t2 = (float)((int)E (G->self)->spawnflags & (int)G->FL_ONGROUND_);
		}
		t1 = QI (QF (t1) && t2);
	}
	if (t0 && QF (t1))
	{
		// else
		// droptofloor();
	}
	else
	{
		bi::droptofloor ();
		// self.takedamage = DAMAGE_AIM;
	}
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF (G->self, fld::ideal_yaw, 186720, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI (E (G->self)->yaw_speed))
	{
		// self.yaw_speed = 20;
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	// self.view_ofs = '0 0 25';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// self.use = monster_use;
	game::self ().set (&qfields::use, G->monster_use);
	// self.flags = self.flags | FL_MONSTER;
	t1 = QCPP_ADDRESS (G->self, fld::flags, 186732);
	QCPP_STOREP (t1, QI ((float)((int)E (G->self)->flags | (int)G->FL_MONSTER_)));
	// if(self.target != NULLSTR)
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		// self.goalentity = self.movetarget = find(world, targetname, self.target);
		game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
		// if(!self.movetarget)
		if (!E (G->self)->movetarget)
		{
			// dprint("Monster can't find target at ");
			bi::dprint (qstr::monster_can_t_find_target_at);
			// dprint(vtos(self.origin));
			bi::dprint (bi::vtos (E (G->self)->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
		}
		// if(self.movetarget.classname == "path_corner") {
		if (QCPP_SEQ (E (E (G->self)->movetarget)->classname, qstr::path_corner))
		{
			// if(!MG_MonsterStartPaused()) self.th_walk();
			t0 = qc::MG_MonsterStartPaused ();
			if (!QI (t0))
			{
				QCALLD (E (G->self)->th_walk);
			}
			// } else {
			// self.pausetime = 99999999;
		}
		else
		{
			game::self ().set (&qfields::pausetime, 100000000.0f);
			// self.th_stand();
			QCALLD (E (G->self)->th_stand);
			// else
			// self.pausetime = 99999999;
		}
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		// self.th_stand();
		QCALLD (E (G->self)->th_stand);
		// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_ANGRY))){
	}
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	}
	if (t0 && QF (t1))
	{
		// if(activator.items & IT_INVISIBILITY)
		if ((float)((int)E (G->activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// return;
			return;
		}
		// if(activator.flags & FL_NOTARGET)
		if ((float)((int)E (G->activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// return;
			return;
		}
		// self.enemy = activator;
		game::self ().set (&qfields::enemy, G->activator);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = FoundTarget;
		game::self ().set (&qfields::think, G->FoundTarget);
		// }else if(self.think != self.th_run){
	}
	else if (E (G->self)->think != E (G->self)->th_run && E (G->self)->think != G->FoundTarget &&
	         !qc::VR_Stealth_Waking (game::self ()))
	{
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
	}
	// self.nextthink = self.nextthink + random()*0.5;
	t0 = E (G->self)->nextthink;
	t1 = QI (qbi::random () * 0.5f);
	t0 = t0 + QF (t1);
	game::self ().set (&qfields::nextthink, t0);
	// };
}

// monsters.qc:149
void walkmonster_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::walkmonster_start);
	float t0, t1;
	// if(MG_MonsterPrepare(walkmonster_start_go)) return;
	t0 = qc::MG_MonsterPrepare (self, G->walkmonster_start_go) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(VR_SF_MonsterPrepare(walkmonster_start_go)) return; // AD's, Copper's delayed spawns and keys (vr_rules_monsters.qc)
	t0 = qc::VR_SF_MonsterPrepare (self, G->walkmonster_start_go) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_BeastArmour_Spawn(self); // VR: a beast's armour roll (rottweilers, ogres, fiends)
	qc::VR_BeastArmour_Spawn (self);
	// self.nextthink = self.nextthink + random()*0.5;
	t0 = self->nextthink;
	t1 = qbi::random () * 0.5f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// self.flags = self.flags | FL_MONSTER;
	t1 = QF (QCPP_ADDRESS (self, fld::flags, 186839));
	QCPP_STOREP (QI (t1), QI ((float)((int)self->flags | (int)G->FL_MONSTER_)));
	// self.think = walkmonster_start_go;
	self.set (&qfields::think, G->walkmonster_start_go);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)) && !intermission_running)
	t0 = !qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	if (t0 && (!G->intermission_running))
	{
		// WriteByte(MSG_ALL, SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_ALL, 12);
		qc::WriteByte (to::everyone (), 12.0f);
		// WriteLong(MSG_ALL, total_monsters);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
	// };
}

// monsters.qc:173
void flymonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::flymonster_start_go);
	float t0;
	int t1;
	// if(!self.max_health)
	if (!QI (E (G->self)->max_health))
	{
		// self.max_health = self.health; // VR: its full health (vr_knockdown.qc: the damage it has taken)
		game::self ().set (&qfields::max_health, E (G->self)->health);
	}
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF (G->self, fld::ideal_yaw, 186871, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI (E (G->self)->yaw_speed))
	{
		// self.yaw_speed = 10;
		game::self ().set (&qfields::yaw_speed, 10.0f);
	}
	// self.view_ofs = '0 0 25';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// self.use = monster_use;
	game::self ().set (&qfields::use, G->monster_use);
	// self.flags = self.flags | FL_FLY;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->TRUE_));
	// self.flags = self.flags | FL_MONSTER;
	t1 = QCPP_ADDRESS (G->self, fld::flags, 186887);
	QCPP_STOREP (t1, QI ((float)((int)E (G->self)->flags | (int)G->FL_MONSTER_)));
	// if(!walkmove(0,0))
	t0 = bi::walkmove (0.0f, 0.0f);
	if (!QI (t0))
	{
		// dprint("flymonster in wall!\n");
		bi::dprint (qstr::flymonster_in_wall_nl);
		// dprint(self.classname);
		bi::dprint (E (G->self)->classname);
		// dprint(" at ");
		bi::dprint (qstr::at);
		// dprint(vtos(self.origin));
		bi::dprint (bi::vtos (E (G->self)->origin));
		// dprint("\n");
		bi::dprint (qstr::nl);
	}
	// if(self.target != NULLSTR)
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		// self.goalentity = self.movetarget = find(world, targetname, self.target);
		game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		// if(!self.movetarget)
		if (!E (G->self)->movetarget)
		{
			// dprint("Monster can't find target at ");
			bi::dprint (qstr::monster_can_t_find_target_at);
			// dprint(vtos(self.origin));
			bi::dprint (bi::vtos (E (G->self)->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
		}
		// if(self.movetarget.classname == "path_corner") {
		if (QCPP_SEQ (E (E (G->self)->movetarget)->classname, qstr::path_corner))
		{
			// if(!MG_MonsterStartPaused()) self.th_walk();
			t0 = qc::MG_MonsterStartPaused ();
			if (!QI (t0))
			{
				QCALLD (E (G->self)->th_walk);
			}
			// } else {
			// self.pausetime = 99999999;
		}
		else
		{
			game::self ().set (&qfields::pausetime, 100000000.0f);
			// self.th_stand();
			QCALLD (E (G->self)->th_stand);
			// else
			// self.pausetime = 99999999;
		}
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		// self.th_stand();
		QCALLD (E (G->self)->th_stand);
		// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_ANGRY))){
	}
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	}
	if (t0 && QF (t1))
	{
		// if(activator.items & IT_INVISIBILITY)
		if ((float)((int)E (G->activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// return;
			return;
		}
		// if(activator.flags & FL_NOTARGET)
		if ((float)((int)E (G->activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// return;
			return;
		}
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = FoundTarget;
		game::self ().set (&qfields::think, G->FoundTarget);
		// };
		return;
	}
	// }else if(self.think != self.th_run){
	if (E (G->self)->think != E (G->self)->th_run && E (G->self)->think != G->FoundTarget &&
	    !qc::VR_Stealth_Waking (game::self ()))
	{
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
	}
	// };
}

// monsters.qc:239
void flymonster_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::flymonster_start);
	float t0, t1;
	// if(MG_MonsterPrepare(flymonster_start_go)) return;
	t0 = qc::MG_MonsterPrepare (self, G->flymonster_start_go) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(VR_SF_MonsterPrepare(flymonster_start_go)) return; // AD's, Copper's delayed spawns and keys (vr_rules_monsters.qc)
	t0 = qc::VR_SF_MonsterPrepare (self, G->flymonster_start_go) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_BeastArmour_Spawn(self); // VR: a beast's armour roll (scrags)
	qc::VR_BeastArmour_Spawn (self);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.nextthink = self.nextthink + random()*0.5;
	t0 = self->nextthink;
	t1 = qbi::random () * 0.5f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// self.flags = self.flags | FL_MONSTER;
	t1 = QF (QCPP_ADDRESS (self, fld::flags, 186998));
	QCPP_STOREP (QI (t1), QI ((float)((int)self->flags | (int)G->FL_MONSTER_)));
	// self.think = flymonster_start_go;
	self.set (&qfields::think, G->flymonster_start_go);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)) && !intermission_running)
	t0 = !qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	if (t0 && (!G->intermission_running))
	{
		// WriteByte(MSG_ALL, SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_ALL, 12);
		qc::WriteByte (to::everyone (), 12.0f);
		// WriteLong (MSG_ALL, total_monsters);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
	// };
}

// monsters.qc:263
void swimmonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::swimmonster_start_go);
	float t0;
	int t1;
	// if(!self.max_health)
	if (!QI (E (G->self)->max_health))
	{
		// self.max_health = self.health; // VR: its full health (vr_knockdown.qc: the damage it has taken)
		game::self ().set (&qfields::max_health, E (G->self)->health);
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF (G->self, fld::ideal_yaw, 187035, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI (E (G->self)->yaw_speed))
	{
		// self.yaw_speed = 10;
		game::self ().set (&qfields::yaw_speed, 10.0f);
	}
	// self.view_ofs = '0 0 10';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 10.0f));
	// self.use = monster_use;
	game::self ().set (&qfields::use, G->monster_use);
	// self.flags = self.flags | FL_SWIM;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->VR_ATT_DAGGER_));
	// self.flags = self.flags | FL_MONSTER;
	t1 = QCPP_ADDRESS (G->self, fld::flags, 187051);
	QCPP_STOREP (t1, QI ((float)((int)E (G->self)->flags | (int)G->FL_MONSTER_)));
	// if(self.target != NULLSTR)
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		// self.goalentity = self.movetarget = find(world, targetname, self.target);
		game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		// if(!self.movetarget)
		if (!E (G->self)->movetarget)
		{
			// dprint("Monster can't find target at ");
			bi::dprint (qstr::monster_can_t_find_target_at);
			// dprint(vtos(self.origin));
			bi::dprint (bi::vtos (E (G->self)->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
		}
		// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
		// if(!MG_MonsterStartPaused()) self.th_walk();
		t0 = qc::MG_MonsterStartPaused ();
		if (!QI (t0))
		{
			QCALLD (E (G->self)->th_walk);
		}
		// else
		// self.pausetime = 99999999;
	}
	else
	{
		game::self ().set (&qfields::pausetime, 100000000.0f);
		// self.th_stand();
		QCALLD (E (G->self)->th_stand);
		// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_ANGRY))){
	}
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	}
	if (t0 && QF (t1))
	{
		// if(activator.items & IT_INVISIBILITY)
		if ((float)((int)E (G->activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// return;
			return;
		}
		// if(activator.flags & FL_NOTARGET)
		if ((float)((int)E (G->activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// return;
			return;
		}
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = FoundTarget;
		game::self ().set (&qfields::think, G->FoundTarget);
		// }else if(self.think != self.th_run){
	}
	else if (E (G->self)->think != E (G->self)->th_run && E (G->self)->think != G->FoundTarget &&
	         !qc::VR_Stealth_Waking (game::self ()))
	{
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
	}
	// self.nextthink = self.nextthink + random()*0.5;
	t0 = E (G->self)->nextthink;
	t1 = QI (qbi::random () * 0.5f);
	t0 = t0 + QF (t1);
	game::self ().set (&qfields::nextthink, t0);
	// };
}

// monsters.qc:325
void swimmonster_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::swimmonster_start);
	float t0;
	int t1;
	// if(MG_MonsterPrepare(swimmonster_start_go)) return;
	t0 = qc::MG_MonsterPrepare (self, G->swimmonster_start_go) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(VR_SF_MonsterPrepare(swimmonster_start_go)) return; // AD's, Copper's delayed spawns and keys (vr_rules_monsters.qc)
	t0 = qc::VR_SF_MonsterPrepare (self, G->swimmonster_start_go) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.nextthink = self.nextthink + random()*0.5;
	t0 = self->nextthink;
	t1 = QI (qbi::random () * 0.5f);
	t0 = t0 + QF (t1);
	t1 = QCPP_ADDRESS (self, fld::nextthink, 187147);
	QCPP_STOREP (t1, QI (t0));
	// self.think = swimmonster_start_go;
	self.set (&qfields::think, G->swimmonster_start_go);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)) && !intermission_running)
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	}
	t0 = t0 && QF (t1);
	if (t0 && (!G->intermission_running))
	{
		// WriteByte(MSG_ALL, SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_ALL, 12);
		qc::WriteByte (to::everyone (), 12.0f);
		// WriteLong (MSG_ALL, total_monsters);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void monster_use ()
{
	float* const qg = qcvm->globals;
	qc::monster_use (game::self ());
	QCPP_DONEG ();
}
void monster_death_use ()
{
	float* const qg = qcvm->globals;
	qc::monster_death_use ();
	QCPP_DONEG ();
}
void walkmonster_start_go ()
{
	float* const qg = qcvm->globals;
	qc::walkmonster_start_go ();
	QCPP_DONEG ();
}
void walkmonster_start ()
{
	float* const qg = qcvm->globals;
	qc::walkmonster_start (game::self ());
	QCPP_DONEG ();
}
void flymonster_start_go ()
{
	float* const qg = qcvm->globals;
	qc::flymonster_start_go ();
	QCPP_DONEG ();
}
void flymonster_start ()
{
	float* const qg = qcvm->globals;
	qc::flymonster_start (game::self ());
	QCPP_DONEG ();
}
void swimmonster_start_go ()
{
	float* const qg = qcvm->globals;
	qc::swimmonster_start_go ();
	QCPP_DONEG ();
}
void swimmonster_start ()
{
	float* const qg = qcvm->globals;
	qc::swimmonster_start (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
