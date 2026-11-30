// vr_tutorial.cpp -- the game code of QuakeC's vr_tutorial.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_tutorial.h"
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
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int nextent = 41;
constexpr int traceline = 15;
constexpr int findradius = 20;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int fileexists = 301;
constexpr int particle2 = 67;
constexpr int setmodel = 4;
constexpr int vectoangles = 44;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int localcmd = 39;
constexpr int strcat = 9630;
constexpr int campaignmusic = 303;
constexpr int viewmessage = 271;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Tut_CornerOrigin = 2674;
constexpr int VR_Tut_Make = 2675;
constexpr int VR_Tut_Precache = 2676;
constexpr int trigger_vr_health_gate_touch = 2677;
constexpr int trigger_vr_health_gate = 2678;
constexpr int VR_Spawner_Alive = 2679;
constexpr int VR_Spawner_Rouse = 2680;
constexpr int VR_Spawner_Unstrand = 2681;
constexpr int VR_Spawner_Make = 2682;
constexpr int func_vr_spawner_think = 2683;
constexpr int func_vr_spawner_use = 2684;
constexpr int func_vr_spawner = 2685;
constexpr int func_vr_target_die = 2686;
constexpr int func_vr_target = 2687;
constexpr int trap_vr_shooter_use = 2688;
constexpr int trap_vr_shooter = 2689;
constexpr int VR_Restock_Near = 2690;
constexpr int VR_Restock_Put = 2691;
constexpr int func_vr_restock_think = 2692;
constexpr int func_vr_restock_use = 2693;
constexpr int func_vr_restock = 2694;
constexpr int VR_Checkpoint_SaveName = 2695;
constexpr int VR_Checkpoint_Take = 2696;
constexpr int info_vr_checkpoint_think = 2697;
constexpr int info_vr_checkpoint_use = 2698;
constexpr int info_vr_checkpoint = 2699;
constexpr int VR_Checkpoint_Latest = 2700;
constexpr int VR_Checkpoint_Respawn = 2701;
constexpr int target_vr_music_use = 2702;
constexpr int target_vr_music = 2703;
constexpr int target_vr_message_think = 2704;
constexpr int target_vr_message_use = 2705;
constexpr int target_vr_message = 2706;
constexpr int VR_Tutorial_Frame = 2707;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_tutorial.qc:24
float VR_Tut_CornerOrigin (int cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tut_CornerOrigin, 10);
	float t0;
	// return cls == "item_shells" || cls == "item_spikes" || cls == "item_rockets" || cls == "item_cells" ||
	t0 = QCPP_SEQ(cls_, QSTR(51081, "item_shells")) || QCPP_SEQ(cls_, QSTR(51082, "item_spikes"));
	t0 = t0 || QCPP_SEQ(cls_, QSTR(51083, "item_rockets"));
	t0 = t0 || QCPP_SEQ(cls_, QSTR(51087, "item_cells"));
	// cls == "item_health";
	return t0 || QCPP_SEQ(cls_, QSTR(54263, "item_health"));
}

// vr_tutorial.qc:33
int VR_Tut_Make (int cls_, glm::vec3 at, float xFlags, int xModel, glm::vec3 xAngles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tut_Make, 2);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float ok, item;
	int oself, e, t0;
	// entity oself = self;
	oself = G->self.ofs ();
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// self = e;
	G->self = Ent (e);
	// e.classname = cls;
	Ent (e).set (&qfields::classname, game::Str (cls_));
	// e.spawnflags = xFlags;
	Ent (e).set (&qfields::spawnflags, xFlags);
	// e.angles = xAngles;
	Ent (e).set (&qfields::angles, xAngles);
	// if(VR_Tut_CornerOrigin(cls))
	t0 = QI(qc::VR_Tut_CornerOrigin(cls_) != 0.0f);
	if (t0)
	{
		// setorigin(e, at - '16 16 0');
		QBUILTIN(qb::setorigin, e, at - glm::vec3(16.0f, 16.0f, 0.0f));
		// else if(cls == "item_key1" || cls == "item_key2")
	}
	else
	{
		t1 = QCPP_SEQ(cls_, QSTR(56870, "item_key2"));
		if (QCPP_SEQ(cls_, QSTR(56869, "item_key1")) || t1)
		{
			// setorigin(e, at + '0 0 24'); // (a key's box: -24 .. 32 about its origin)
			QBUILTIN(qb::setorigin, e, at + glm::vec3(0.0f, 0.0f, 24.0f));
			// else
			// setorigin(e, at);
		}
		else
		{
			QBUILTIN(qb::setorigin, e, at);
			// float ok = TRUE;
		}
	}
	ok = G->TRUE_;
	// float item = TRUE;
	item = G->TRUE_;
	// if(cls == "item_shells")         { item_shells(); }
	if (QCPP_SEQ(cls_, QSTR(51081, "item_shells")))
	{
		qc::item_shells();
		// else if(cls == "item_spikes")         { item_spikes(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51082, "item_spikes")))
	{
		qc::item_spikes();
		// else if(cls == "item_rockets")        { item_rockets(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51083, "item_rockets")))
	{
		qc::item_rockets();
		// else if(cls == "item_cells")          { item_cells(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51087, "item_cells")))
	{
		qc::item_cells();
		// else if(cls == "item_health")         { item_health(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54263, "item_health")))
	{
		qc::item_health();
		// else if(cls == "item_key1")           { item_key1(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56869, "item_key1")))
	{
		qc::item_key1();
		// else if(cls == "item_key2")           { item_key2(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56870, "item_key2")))
	{
		qc::item_key2();
		// else if(cls == "weapon_shotgun")      { weapon_shotgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54093, "weapon_shotgun")))
	{
		qc::weapon_shotgun();
		// else if(cls == "weapon_supershotgun") { weapon_supershotgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54096, "weapon_supershotgun")))
	{
		qc::weapon_supershotgun();
		// else if(cls == "weapon_nailgun")      { weapon_nailgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54099, "weapon_nailgun")))
	{
		qc::weapon_nailgun();
		// else if(cls == "weapon_supernailgun") { weapon_supernailgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54103, "weapon_supernailgun")))
	{
		qc::weapon_supernailgun();
		// else if(cls == "weapon_axe")          { weapon_axe(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54086, "weapon_axe")))
	{
		qc::weapon_axe();
		// else if(cls == "weapon_knight_sword") { weapon_knight_sword(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54125, "weapon_knight_sword")))
	{
		qc::weapon_knight_sword();
		// else if(cls == "weapon_dagger")       { weapon_dagger(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56871, "weapon_dagger")))
	{
		qc::weapon_dagger();
		// else if(cls == "item_armor1")         { item_armor1(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51088, "item_armor1")))
	{
		qc::item_armor1();
		// else if(cls == "vr_debris_piece")     { e.model = xModel; item = FALSE; vr_debris_piece(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56872, "vr_debris_piece")))
	{
		Ent (e).set (&qfields::model, game::Str (xModel));
		item = G->cVR_OffHand;
		qc::vr_debris_piece();
		// else if(cls == "vr_crate")            { item = FALSE; vr_crate(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(55168, "vr_crate")))
	{
		item = G->cVR_OffHand;
		qc::vr_crate();
		// else                                  { ok = FALSE; }
	}
	else
	{
		ok = G->cVR_OffHand;
		// if(ok && item && e.nextthink >= 0 && !vr_tut_precaching)
	}
	t0 = QI(ok && item);
	if (t0)
	{
		t1 = E(e)->nextthink >= 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (QF(t0) && (!G->vr_tut_precaching))
	{
		// ok = VRPlaceItemNow();
		ok = qc::VRPlaceItemNow();
	}
	// self = oself;
	G->self = Ent (oself);
	// if(!ok)
	if (!QI(ok))
	{
		// if(e.nextthink >= 0)
		if (E(e)->nextthink >= 0.0f)
		{
			// remove(e);
			QBUILTIN(qb::remove, e);
		}
		// return world;
		return G->world.ofs ();
	}
	// if(e.nextthink < 0)
	if (E(e)->nextthink < 0.0f)
	{
		// return world; // (it removed itself: a freed entity's nextthink is -1)
		return G->world.ofs ();
	}
	// return e;
	return e;
}

// vr_tutorial.qc:95
void VR_Tut_Precache (int cls_, int xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tut_Precache, 8);
	float ternary, ternary_77502, t0;
	int e;
	// if(cls == NULLSTR || cls == "none" || cls == "vr_debris_piece" || cls == "vr_crate")
	t0 = QCPP_SEQ(cls_, I(616)) || QCPP_SEQ(cls_, QSTR(53498, "none"));
	t0 = t0 || QCPP_SEQ(cls_, QSTR(56872, "vr_debris_piece"));
	if (t0 || QCPP_SEQ(cls_, QSTR(55168, "vr_crate")))
	{
		// return; // (the rocks, the bricks and the crates are always precached)
		return;
	}
	// if(cls == "weapon_axe" || cls == "weapon_knight_sword" || cls == "weapon_dagger")
	t0 = QCPP_SEQ(cls_, QSTR(54086, "weapon_axe")) || QCPP_SEQ(cls_, QSTR(54125, "weapon_knight_sword"));
	if (t0 || QCPP_SEQ(cls_, QSTR(56871, "weapon_dagger")))
	{
		// precache_model(WeaponIdToModel(cls == "weapon_axe" ? WID_AXE : WID_SWORD,
		if (QCPP_SEQ(cls_, QSTR(54086, "weapon_axe")))
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 13.0f;
			// cls == "weapon_dagger" ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0));
		}
		if (QCPP_SEQ(cls_, QSTR(56871, "weapon_dagger")))
		{
			t0 = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
			ternary_77502 = t0;
		}
		else
		{
			ternary_77502 = 0.0f;
		}
		QBUILTIN(qb::precache_model, QF(qc::WeaponIdToModel(ternary, ternary_77502)));
		// return;
		return;
	}
	// vr_tut_precaching = TRUE;
	G->vr_tut_precaching = G->TRUE_;
	// entity e = VR_Tut_Make(cls, '0 0 0', 0, xModel, '0 0 0');
	e = qc::VR_Tut_Make(cls_, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, xModel, glm::vec3(0.0f, 0.0f, 0.0f));
	// vr_tut_precaching = FALSE;
	G->vr_tut_precaching = G->cVR_OffHand;
	// if(e != world)
	if (e != G->world.ofs ())
	{
		// remove(e);
		QBUILTIN(qb::remove, e);
	}
	// };
}

// vr_tutorial.qc:120
void trigger_vr_health_gate_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_vr_health_gate_touch, 3);
	const Ent self = game::self ();
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float need, ternary;
	int t0;
	// if(other.classname != "player" || other.health <= 0)
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	if (QF(t0) || t1)
	{
		// return;
		return;
	}
	// float need = self.health > 0 ? self.health : other.max_health;
	if (self->health > 0.0f)
	{
		ternary = self->health;
	}
	else
	{
		ternary = E(G->other)->max_health;
	}
	need = ternary;
	// if(other.health >= need)
	if (E(G->other)->health >= need)
	{
		// activator = other;
		G->activator = G->other;
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self.touch = SUB_Null;
		self.set (&qfields::touch, G->SUB_Null);
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// self.think = SUB_Remove;
		self.set (&qfields::think, G->SUB_Remove);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// if(time >= self.attack_finished && self.message != NULLSTR)
	t0 = QI(G->time >= self->attack_finished);
	if (t0)
	{
		t1 = QCPP_SNE(self->message, I(616));
	}
	if (QF(t0) && t1)
	{
		// centerprint(other, self.message);
		qc::centerprint(G->other.ofs (), QI(self->message.bits ()));
		// self.attack_finished = time + 2;
		self.set (&qfields::attack_finished, G->time + 2.0f);
	}
	// };
}

/*QUAKED trigger_vr_health_gate (.5 .5 .5) ?
Quake VR: fires its "target" once, when the player touches it at full health (his max_health, or "health" if set: a
door that opens only then, as vrtutorial's). Below it, "message" is centerprinted (every 2 seconds while he stays in it).
*/
// vr_tutorial.qc:148
void trigger_vr_health_gate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_vr_health_gate, 1);
	const Ent self = game::self ();
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_vr_health_gate_touch;
	self.set (&qfields::touch, G->trigger_vr_health_gate_touch);
	// };
}

// vr_tutorial.qc:158
float VR_Spawner_Alive (int xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Alive, 3);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float n;
	int e, t0;
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_spawner == xSpawner && (e.flags & FL_MONSTER) && e.health > 0 && e.deadflag == DEAD_NO)
		t0 = QI(E(e)->vr_spawner.ofs () == xSpawner);
		if (t0)
		{
			t1 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(e)->deadflag == G->cVR_OffHand;
		}
		if (QF(t0) && t1)
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// return n;
	return n;
}

// vr_tutorial.qc:172
void VR_Spawner_Rouse (int xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Rouse, 4);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	int p, e, oself, t0;
	// entity p = xSpawner.vr_spawn_by;
	p = E(xSpawner)->vr_spawn_by.ofs ();
	// if(p.classname != "player" || p.health <= 0 || (p.flags & FL_NOTARGET))
	t0 = QI(QCPP_SNE(E(p)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(p)->health <= 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	}
	if (QF(t0) || t1)
	{
		// return;
		return;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_spawner == xSpawner && (e.flags & FL_MONSTER) && e.health > 0 && e.enemy == world && e.th_run &&
		t0 = QI(E(e)->vr_spawner.ofs () == xSpawner);
		if (t0)
		{
			t1 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(e)->enemy == G->world;
		}
		t0 = QI(QF(t0) && t1);
		t1 = E(e)->th_run.bits ();
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// e.takedamage != DAMAGE_NO)
			t1 = E(e)->takedamage != G->cVR_OffHand;
		}
		if (QF(t0) && t1)
		{
			// entity oself = self;
			oself = G->self.ofs ();
			// self = e;
			G->self = Ent (e);
			// self.enemy = p;
			game::self ().set (&qfields::enemy, Ent (p));
			// FoundTarget();
			qc::FoundTarget();
			// self = oself;
			G->self = Ent (oself);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// };
}

// vr_tutorial.qc:200
void VR_Spawner_Unstrand (int xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Unstrand, 4);
	float t2 = F(80793); // (read before written on a path: the VM's slot)
	float seen, clear, t3;
	int p, e, o, t1;
	glm::vec3 org, v0;
	// entity p = xSpawner.vr_spawn_by;
	p = E(xSpawner)->vr_spawn_by.ofs ();
	// vector org = xSpawner.origin;
	org = E(xSpawner)->origin;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_spawner != xSpawner || !(e.flags & FL_MONSTER) || e.health <= 0 || e.deadflag != DEAD_NO)
		t1 = QI(E(e)->vr_spawner.ofs () != xSpawner);
		if (!t1)
		{
			t2 = !(float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		}
		t1 = QI(QF(t1) || t2);
		if (!t1)
		{
			t2 = E(e)->health <= 0.0f;
		}
		t1 = QI(QF(t1) || t2);
		if (!t1)
		{
			t2 = E(e)->deadflag != G->cVR_OffHand;
		}
		if (QF(t1) || t2)
		{
			// continue;
			// float seen = e.origin_z >= org_z - 64;
		}
		else
		{
			t2 = org.z - 64.0f;
			seen = E(e)->origin.z >= t2;
			// if(!seen && p.classname == "player" && p.health > 0)
			t1 = QI(!seen);
			if (t1)
			{
				t2 = QCPP_SEQ(E(p)->classname, QSTR(53483, "player"));
			}
			t1 = QI(QF(t1) && t2);
			if (t1)
			{
				t2 = E(p)->health > 0.0f;
			}
			if (QF(t1) && t2)
			{
				// traceline(e.origin + e.view_ofs, p.origin + p.view_ofs, TRUE, e);
				v0 = E(e)->origin + E(e)->view_ofs;
				QBUILTIN(qb::traceline, v0, E(p)->origin + E(p)->view_ofs, G->TRUE_, e);
				// seen = trace_fraction == 1;
				seen = G->trace_fraction == 1.0f;
			}
			// if(seen || !e.vr_spawn_seen)
			t1 = QI(seen != 0.0f);
			if (!t1)
			{
				t1 = QI(!E(e)->vr_spawn_seen);
			}
			if (seen || QF(t1))
			{
				// e.vr_spawn_seen = time;
				Ent (e).set (&qfields::vr_spawn_seen, G->time);
				// continue;
				// if(time - e.vr_spawn_seen < VR_SPAWNER_STRANDED)
			}
			else if ((G->time - E(e)->vr_spawn_seen) < G->MOVETYPE_BOUNCE_)
			{
				// continue;
				// float clear = TRUE;
			}
			else
			{
				clear = G->TRUE_;
				// for(entity o = findradius(org, 40); o; o = o.chain)
				o = QBUILTINI(qb::findradius, org, 40.0f);
				for (;;)
				{
					frame.loop (1);
					if (!o) break;
					// if(o != e && (((o.flags & FL_MONSTER) && o.health > 0) || o.classname == "player"))
					t1 = QI(o != e);
					if (t1)
					{
						t2 = (float)((int)E(o)->flags & (int)G->FL_MONSTER_);
						t3 = t2 != 0.0f;
						if (QI(t3))
						{
							t3 = E(o)->health > 0.0f;
						}
						t2 = t2 && t3;
						if (!QI(t2))
						{
							t3 = QCPP_SEQ(E(o)->classname, QSTR(53483, "player"));
						}
						t2 = t2 || t3;
					}
					if (QF(t1) && t2)
					{
						// clear = FALSE;
						clear = G->cVR_OffHand;
					}
					// }
					o = E(o)->chain.ofs ();
				}
				// if(!clear)
				if (!QI(clear))
				{
					// continue;
					// e.origin, org));
				}
				else
				{
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56873, "spawner %s: its %s stranded out of sight at %v: back at %v\n"), E(xSpawner)->targetname.bits (), E(e)->classname.bits (), E(e)->origin, org));
					// spawn_tfog(e.origin);
					qc::spawn_tfog(E(e)->origin);
					// setorigin(e, org);
					QBUILTIN(qb::setorigin, e, org);
					// e.velocity = '0 0 0';
					Ent (e).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
					// e.flags = e.flags - (e.flags & FL_ONGROUND);
					t1 = QI(E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_));
					t2 = QF(QCPP_ADDRESS(e, fld::flags, 191143));
					QCPP_STOREP(QI(t2), t1);
					// spawn_tfog(org);
					qc::spawn_tfog(org);
					// e.vr_spawn_seen = time;
					Ent (e).set (&qfields::vr_spawn_seen, G->time);
					// }
				}
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// };
}

// vr_tutorial.qc:249
void VR_Spawner_Make ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Make, 5);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float t0;
	int sp, e;
	glm::vec3 org;
	// entity sp = self;
	sp = G->self.ofs ();
	// vector org = sp.origin;
	org = E(sp)->origin;
	// for(entity e = findradius(org, 40); e; e = e.chain)
	e = QBUILTINI(qb::findradius, org, 40.0f);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(((e.flags & FL_MONSTER) && e.health > 0) || e.classname == "player")
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (!QI(t0))
		{
			t1 = QCPP_SEQ(E(e)->classname, QSTR(53483, "player"));
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// }
		e = E(e)->chain.ofs ();
	}
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// self.spawnflags = 0;
	game::self ().set (&qfields::spawnflags, 0.0f);
	// self.angles = sp.angles;
	game::self ().set (&qfields::angles, E(sp)->angles);
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// if(sp.weapon == 0 && sp.vr_spawn_arm != 0)
	if (E(sp)->weapon == 0.0f && E(sp)->vr_spawn_arm != 0.0f)
	{
		// self.classname = "monster_vr_grunt";
		game::self ().set (&qfields::classname, game::Str (QSTR(56874, "monster_vr_grunt")));
		// self.weapon = sp.vr_spawn_arm;
		game::self ().set (&qfields::weapon, E(sp)->vr_spawn_arm);
		// monster_vr_grunt();
		qc::monster_vr_grunt();
		// else
		// VR_EnemyDispenser_Spawn(sp.weapon);
	}
	else
	{
		qc::VR_EnemyDispenser_Spawn(E(sp)->weapon);
		// setorigin(self, org);
	}
	QBUILTIN(qb::setorigin, G->self, org);
	// self.vr_spawner = sp;
	game::self ().set (&qfields::vr_spawner, Ent (sp));
	// self = sp;
	G->self = Ent (sp);
	// spawn_tfog(org);
	qc::spawn_tfog(org);
	// sp.vr_spawn_left--;
	Ent (sp).set (&qfields::vr_spawn_left, E(sp)->vr_spawn_left + -1.0f);
	// dprint(sprintf("spawner %s: made a %s at %v, %g to come\n", sp.targetname, VR_EnemyDispenser_Model(sp.weapon), org,
	I(OFS_RETURN) = qc::VR_EnemyDispenser_Model(E(sp)->weapon);
	// sp.vr_spawn_left));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56875, "spawner %s: made a %s at %v, %g to come\n"), E(sp)->targetname.bits (), F(OFS_RETURN), org, E(sp)->vr_spawn_left));
	// };
}

// vr_tutorial.qc:285
void func_vr_spawner_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_spawner_think, 6);
	const Ent self = game::self ();
	float before, t0;
	int t1;
	// self.nextthink = time + 0.25;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 191226);
	QCPP_STOREP(t1, QI(G->time + 0.25f));
	// if(self.vr_spawn_left > 0 && time >= self.attack_finished)
	t0 = self->vr_spawn_left > 0.0f;
	if (QI(t0))
	{
		t1 = QI(G->time >= self->attack_finished);
	}
	if (t0 && QF(t1))
	{
		// float before = self.vr_spawn_left;
		before = self->vr_spawn_left;
		// VR_Spawner_Make();
		qc::VR_Spawner_Make();
		// if(self.vr_spawn_left < before)
		if (self->vr_spawn_left < before)
		{
			// self.attack_finished = time + self.wait;
			self.set (&qfields::attack_finished, G->time + self->wait);
		}
		// if(self.spawnflags & 2)
	}
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// VR_Spawner_Rouse(self);
		qc::VR_Spawner_Rouse(G->self.ofs ());
	}
	// VR_Spawner_Unstrand(self);
	qc::VR_Spawner_Unstrand(G->self.ofs ());
	// if(self.vr_spawn_left <= 0 && self.vr_spawn_armed && VR_Spawner_Alive(self) == 0)
	t1 = QI(self->vr_spawn_armed);
	t0 = (self->vr_spawn_left <= 0.0f) && QF(t1);
	if (QI(t0))
	{
		t1 = QI(qc::VR_Spawner_Alive(G->self.ofs ()) == 0.0f);
	}
	if (t0 && QF(t1))
	{
		// self.vr_spawn_armed = 0;
		self.set (&qfields::vr_spawn_armed, 0.0f);
		// self.nextthink = 0;
		self.set (&qfields::nextthink, 0.0f);
		// activator = self.vr_spawn_by;
		G->activator = self->vr_spawn_by;
		// dprint(sprintf("spawner %s: all dead, fires %s\n", self.targetname, self.target));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56876, "spawner %s: all dead, fires %s\n"), self->targetname.bits (), self->target.bits ()));
		// SUB_UseTargets();
		qc::SUB_UseTargets();
	}
	// };
}

// vr_tutorial.qc:312
void func_vr_spawner_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_spawner_use, 4);
	const Ent self = game::self ();
	float t0, t1;
	// if((self.spawnflags & 1) && (self.vr_spawn_left > 0 || VR_Spawner_Alive(self) > 0))
	t0 = (float)((int)self->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = self->vr_spawn_left > 0.0f || qc::VR_Spawner_Alive(G->self.ofs ()) > 0.0f;
	}
	if (t0 && t1)
	{
		// if(activator.classname == "player" && self.message != NULLSTR)
		if (QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player")) && QCPP_SNE(self->message, I(616)))
		{
			// centerprint(activator, self.message);
			qc::centerprint(G->activator.ofs (), QI(self->message.bits ()));
		}
		// return;
		return;
	}
	// if(activator.classname == "player")
	if (QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player")))
	{
		// self.vr_spawn_by = activator;
		self.set (&qfields::vr_spawn_by, G->activator);
		// else if(self.vr_spawn_by == world)
	}
	else if (self->vr_spawn_by == G->world)
	{
		// self.vr_spawn_by = VR_Player();
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		self.set (&qfields::vr_spawn_by, Ent (I(OFS_RETURN)));
	}
	// self.vr_spawn_left = self.vr_spawn_left + self.count;
	t0 = self->vr_spawn_left + self->count;
	self.set (&qfields::vr_spawn_left, t0);
	// self.vr_spawn_armed = 1;
	self.set (&qfields::vr_spawn_armed, 1.0f);
	// self.think = func_vr_spawner_think;
	self.set (&qfields::think, G->func_vr_spawner_think);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

/*QUAKED func_vr_spawner (1 0.4 0.2) (-16 -16 -24) (16 16 40) ONE_AT_A_TIME ANGRY
Quake VR: makes monsters here when used, with a teleporter's flash: "weapon" which kind (as func_enemy_dispenser's: 0
grunt, 1 ogre, 2 zombie, 7 dog, 8 enforcer...; with "weapon" 0, "vr_spawn_arm" makes armed grunts holding that weapon,
monster_vr_grunt's codes: 2 an axe, 13 a sword...), "count" how many a use makes (default 1), "wait" the seconds between
them (default 0.5; one waits while something stands on the spot), "angle" the way they face. "target" is fired (the
user the activator) once every monster of its latest use is dead: chain waves with trigger_counter and trigger_relay.
ONE_AT_A_TIME: a use while one of its monsters lives makes none ("message" centerprinted to the player who used it).
ANGRY: they go for the player who used it at once.
One stranded more than 64 units below the spot it came in at, out of the player's sight for 10 seconds (a pit it can't
climb out of), comes back to that spot.
*/
// vr_tutorial.qc:347
void func_vr_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_spawner, 3);
	const Ent self = game::self ();
	float t0;
	int mdl;
	// if(self.weapon < 5)
	if (self->weapon < 5.0f)
	{
		// monster_army_precache();
		qc::monster_army_precache();
		// monster_ogre_precache();
		qc::monster_ogre_precache();
		// monster_zombie_precache();
		qc::monster_zombie_precache();
		// monster_shambler_precache();
		qc::monster_shambler_precache();
		// monster_wizard_precache();
		qc::monster_wizard_precache();
		// else
		// string mdl = VR_EnemyDispenser_Model(self.weapon);
	}
	else
	{
		mdl = qc::VR_EnemyDispenser_Model(self->weapon);
		// if(mdl != NULLSTR && fileexists(mdl))
		t0 = QCPP_SNE(mdl, I(616));
		if (QI(t0))
		{
			QBUILTIN(qb::fileexists, mdl);
		}
		if (t0 && F(OFS_RETURN))
		{
			// precache_model(mdl); // (its other models and sounds: vr_probe.qc, as a dispenser's)
			QBUILTIN(qb::precache_model, mdl);
		}
		// if(self.count <= 0)
	}
	if (self->count <= 0.0f)
	{
		// self.count = 1;
		self.set (&qfields::count, 1.0f);
	}
	// if(!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 0.5;
		self.set (&qfields::wait, 0.5f);
	}
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.use = func_vr_spawner_use;
	self.set (&qfields::use, G->func_vr_spawner_use);
	// };
}

// vr_tutorial.qc:381
void func_vr_target_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_target_die, 9);
	const Ent self = game::self ();
	float k;
	int ternary, ternary_77507;
	glm::vec3 mid, dir;
	// vector mid = (self.absmin + self.absmax) * 0.5;
	mid = (self->absmin + self->absmax) * 0.5f;
	// vector dir = '0 0 0';
	dir = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(damage_inflictor != world && damage_inflictor != self)
	if ((G->damage_inflictor != G->world) && (G->damage_inflictor != G->self))
	{
		// dir = normalize(mid - (damage_inflictor.absmin + damage_inflictor.absmax) * 0.5);
		dir = qbi::normalize(mid - ((E(G->damage_inflictor)->absmin + E(G->damage_inflictor)->absmax) * 0.5f));
	}
	// activator = damage_attacker;
	G->activator = G->damage_attacker;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// float k = floor(random() * 3);
	k = qbi::floor(qbi::random() * 3.0f);
	// sound(self, CHAN_AUTO, k < 1 ? "vr/crate_break1.wav" : (k < 2 ? "vr/crate_break2.wav" : "vr/crate_break3.wav"),
	if (k < 1.0f)
	{
		ternary = QSTR(55097, "vr/crate_break1.wav");
	}
	else
	{
		if (k < 2.0f)
		{
			ternary_77507 = QSTR(55098, "vr/crate_break2.wav");
		}
		else
		{
			ternary_77507 = QSTR(55099, "vr/crate_break3.wav");
		}
		ternary = ternary_77507;
		// VR_Crate_Volume(1, cvar_hget(cvarh_vr_crate_break_volume)),
	}
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_crate_break_volume);
	F(OFS_RETURN) = qc::VR_Crate_Volume(1.0f, F(OFS_RETURN));
	// ATTN_NORM);
	qc::sound(G->self.ofs (), G->cVR_OffHand, ternary, F(OFS_RETURN), G->TRUE_);
	// particle2(mid, dir, QVR_PARTICLE_PRESET_WOODDUST, 24);
	QBUILTIN(qb::particle2, mid, dir, G->VR_GRAB_AMMO_POUCH_, 24.0f);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.th_die = SUB_Null;
	self.set (&qfields::th_die, G->SUB_Null);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.vr_cratekind = 1; // (a small crate's splinters: VR_Crate_Pieces reads its kind, box and skin)
	self.set (&qfields::vr_cratekind, 1.0f);
	// self.skin = 2;
	self.set (&qfields::skin, 2.0f);
	// VR_Crate_Pieces(self, mid, dir);
	qc::VR_Crate_Pieces(G->self.ofs (), mid, dir);
	// self.vr_cratekind = 0;
	self.set (&qfields::vr_cratekind, 0.0f);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED func_vr_target (0.8 0.5 0.2) ?
Quake VR: a target board (a brush) that breaks into splinters when it is shot, struck or blown up ("health", default
10), firing its "target" (the activator: what broke it). vrtutorial's firing range: a trigger_counter opens the way on.
*/
// vr_tutorial.qc:413
void func_vr_target ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_target, 7);
	const Ent self = game::self ();
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// self.health = 10;
		self.set (&qfields::health, 10.0f);
	}
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// self.th_die = func_vr_target_die;
	self.set (&qfields::th_die, G->func_vr_target_die);
	// };
}

// vr_tutorial.qc:436
void trap_vr_shooter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_vr_shooter_use, 3);
	const Ent self = game::self ();
	float flight;
	int p, ternary, ternary_77504, g_, s, t0;
	glm::vec3 at, dir, v0;
	// entity p = activator.classname == "player" ? activator : VR_Player();
	if (QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player")))
	{
		ternary = G->activator.ofs ();
	}
	else
	{
		ternary = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	}
	p = ternary;
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// vector at = p.origin + '0 0 16'; // (his chest)
	at = E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	// dprint(sprintf("trap_vr_shooter %s: a %s at %v\n", self.targetname, self.style == 1 ? "grenade" : "spike", at));
	if (self->style == 1.0f)
	{
		ternary_77504 = QSTR(53559, "grenade");
	}
	else
	{
		ternary_77504 = QSTR(55218, "spike");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56877, "trap_vr_shooter %s: a %s at %v\n"), self->targetname.bits (), ternary_77504, at));
	// if(self.style == 1)
	if (self->style == 1.0f)
	{
		// sound(self, CHAN_WEAPON, "weapons/grenade.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(56878, "weapons/grenade.wav"), 1.0f, G->TRUE_);
		// entity g = spawn();
		g_ = QBUILTINI(qb::spawn);
		// g.owner = self;
		Ent (g_).set (&qfields::owner, G->self);
		// g.movetype = MOVETYPE_BOUNCE;
		Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// g.solid = SOLID_BBOX;
		Ent (g_).set (&qfields::solid, G->VR_ATT_DAGGER_);
		// g.classname = "ogre_grenade";
		Ent (g_).set (&qfields::classname, game::Str (QSTR(56879, "ogre_grenade")));
		// float flight = 1;
		flight = 1.0f;
		// g.velocity = (at - self.origin) * (1 / flight) + '0 0 1' * (0.5 * cvar_hget(cvarh_sv_gravity) * flight);
		v0 = (at - self->origin) * (1.0f / flight);
		t0 = QI(0.5f * qbi::cvar_hget(G->cvarh_sv_gravity));
		v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * (QF(t0) * flight));
		Ent (g_).set (&qfields::velocity, v0);
		// g.avelocity = '300 300 300';
		Ent (g_).set (&qfields::avelocity, glm::vec3(300.0f, 300.0f, 300.0f));
		// g.angles = vectoangles(g.velocity);
		QBUILTIN(qb::vectoangles, E(g_)->velocity);
		Ent (g_).set (&qfields::angles, QV(OFS_RETURN));
		// g.touch = OgreGrenadeTouch;
		Ent (g_).set (&qfields::touch, G->OgreGrenadeTouch);
		// g.nextthink = time + VR_Grenade_Fuse();
		F(OFS_RETURN) = qc::VR_Grenade_Fuse();
		Ent (g_).set (&qfields::nextthink, G->time + F(OFS_RETURN));
		// g.think = OgreGrenadeExplode;
		Ent (g_).set (&qfields::think, G->OgreGrenadeExplode);
		// setmodel(g, "progs/grenade.mdl");
		QBUILTIN(qb::setmodel, g_, QSTR(54214, "progs/grenade.mdl"));
		// setsize(g, '0 0 0', '0 0 0');
		QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(g, self.origin);
		QBUILTIN(qb::setorigin, g_, self->origin);
		// VR_Grenade_Make(g, OgreGrenadeExplode, g.nextthink - time, FALSE);
		qc::VR_Grenade_Make(g_, G->OgreGrenadeExplode.num (), E(g_)->nextthink - G->time, G->cVR_OffHand);
		// };
		return;
	}
	// vector dir = normalize(at - self.origin);
	dir = qbi::normalize(at - self->origin);
	// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	// entity s = launch_spike(self.origin, dir);
	s = qc::launch_spike(self->origin, dir);
	// s.velocity = dir * 500;
	Ent (s).set (&qfields::velocity, dir * 500.0f);
	// s.vr_foeshot = TRUE; // (an enemy's shot though no monster fired it: a swing bats it back, VR_Deflect_IsProjectile)
	Ent (s).set (&qfields::vr_foeshot, G->TRUE_);
	// };
}

/*QUAKED trap_vr_shooter (0 .5 .8) (-8 -8 -8) (8 8 8)
Quake VR: when used, fires at the player who used it (single player: the player): "style" 0 a spike straight at him,
1 a grenade lobbed to come down at him a second later (the ogre's: catch it and throw it back). For batting and
catching practice (vrtutorial's lesson 13).
*/
// vr_tutorial.qc:482
void trap_vr_shooter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_vr_shooter, 2);
	const Ent self = game::self ();
	// precache_model("progs/grenade.mdl");
	QBUILTIN(qb::precache_model, QSTR(54214, "progs/grenade.mdl"));
	// precache_sound("weapons/grenade.wav");
	QBUILTIN(qb::precache_sound, QSTR(56878, "weapons/grenade.wav"));
	// precache_sound("weapons/spike2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56731, "weapons/spike2.wav"));
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.use = trap_vr_shooter_use;
	self.set (&qfields::use, G->trap_vr_shooter_use);
	// };
}

// vr_tutorial.qc:496
float VR_Restock_Near (int xRestock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Restock_Near, 5);
	float t2 = F(80794); // (read before written on a path: the VM's slot)
	float n, wid, wkind, wflags, t0;
	int t1 = I(80793); // (read before written on a path: the VM's slot)
	int cls_, cls2, e;
	glm::vec3 v0;
	// float n = 0;
	n = 0.0f;
	// string cls = xRestock.contents;
	cls_ = E(xRestock)->contents.id ();
	// string cls2 = cls;
	cls2 = cls_;
	// if(cls == "vr_debris_piece")
	if (QCPP_SEQ(cls_, QSTR(56872, "vr_debris_piece")))
	{
		// cls = "vr_rock";
		cls_ = QSTR(55071, "vr_rock");
		// cls2 = "vr_brick";
		cls2 = QSTR(55070, "vr_brick");
	}
	// float wid = 0;
	wid = 0.0f;
	// float wkind = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); // (the sword's kind bits: a dagger's, a knight's sword's none)
	wkind = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
	// float wflags = 0;
	wflags = 0.0f;
	// if(cls == "weapon_axe") { wid = WID_AXE; }
	if (QCPP_SEQ(cls_, QSTR(54086, "weapon_axe")))
	{
		wid = 2.0f;
		// else if(cls == "weapon_knight_sword") { wid = WID_SWORD; }
	}
	else if (QCPP_SEQ(cls_, QSTR(54125, "weapon_knight_sword")))
	{
		wid = 13.0f;
		// else if(cls == "weapon_dagger") { wid = WID_SWORD; wflags = wkind; }
	}
	else if (QCPP_SEQ(cls_, QSTR(56871, "weapon_dagger")))
	{
		wid = 13.0f;
		wflags = wkind;
	}
	// if(wid)
	if (wid != 0.0f)
	{
		// cls = "thrown_weapon";
		cls_ = QSTR(53762, "thrown_weapon");
		// cls2 = cls;
		cls2 = cls_;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if((e.classname == cls || e.classname == cls2) && e.modelindex && e.model != NULLSTR && e.solid != SOLID_NOT &&
		t0 = QCPP_SEQ(E(e)->classname, cls_);
		if (!QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(e)->classname, cls2));
		}
		t0 = t0 || QF(t1);
		t1 = QI(E(e)->modelindex);
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(e)->model, I(616)));
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(e)->solid != G->cVR_OffHand);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			// (!wid || (e.weapon == wid && (e.weaponflags & wkind) == wflags)) &&
			t1 = QI(!wid);
			if (!t1)
			{
				t2 = E(e)->weapon == wid && (float)((int)E(e)->weaponflags & (int)wkind) == wflags;
			}
			t1 = QI(QF(t1) || t2);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			// vlen((e.absmin + e.absmax) * 0.5 - xRestock.origin) <= xRestock.distance)
			v0 = (E(e)->absmin + E(e)->absmax) * 0.5f;
			t1 = QI(qbi::vlen(v0 - E(xRestock)->origin) <= E(xRestock)->distance);
		}
		if (t0 && QF(t1))
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// return n;
	return n;
}

// vr_tutorial.qc:530
void VR_Restock_Put ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Restock_Put, 2);
	const Ent self = game::self ();
	float near_, t0;
	int e;
	// float near = VR_Restock_Near(self);
	near_ = qc::VR_Restock_Near(G->self.ofs ());
	// if(cvar_hget(cvarh_developer) >= 2)
	t0 = qbi::cvar_hget(G->cvarh_developer) >= 2.0f;
	if (QI(t0))
	{
		// dprint(sprintf("restock: %g %s near %v (of %g)\n", near, self.contents, self.origin, self.count));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56883, "restock: %g %s near %v (of %g)\n"), near_, self->contents.bits (), self->origin, self->count));
	}
	// if(near >= self.count)
	if (near_ >= self->count)
	{
		// return;
		return;
	}
	// entity e = VR_Tut_Make(self.contents, self.origin, self.contentsflags, self.model, self.angles);
	e = qc::VR_Tut_Make(QI(self->contents.bits ()), self->origin, self->contentsflags, QI(self->model.bits ()), self->angles);
	// if(e != world)
	if (e != G->world.ofs ())
	{
		// sound(self, CHAN_VOICE, "items/itembk2.wav", 0.6, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53877, "items/itembk2.wav"), 0.600000024f, G->TRUE_);
		// dprint(sprintf("restock: a new %s at %v (%g were near)\n", self.contents, self.origin, near));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56884, "restock: a new %s at %v (%g were near)\n"), self->contents.bits (), self->origin, near_));
		// };
		return;
	}
	// dprint(sprintf("restock: a new %s at %v could not be made\n", self.contents, self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56885, "restock: a new %s at %v could not be made\n"), self->contents.bits (), self->origin));
	// };
}

// vr_tutorial.qc:553
void func_vr_restock_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_restock_think, 1);
	const Ent self = game::self ();
	// VR_Restock_Put();
	qc::VR_Restock_Put();
	// self.nextthink = time + self.wait;
	self.set (&qfields::nextthink, G->time + self->wait);
	// };
}

// vr_tutorial.qc:559
void func_vr_restock_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_restock_use, 1);
	// VR_Restock_Put();
	QCPP_CALL(191721, 0, qct::VR_Restock_Put);
	// };
}

/*QUAKED func_vr_restock (0.3 0.8 1) (-8 -8 -8) (8 8 8)
Quake VR: keeps a supply going (single player). Every "wait" seconds (default 5; -1: only when used), when fewer than
"count" (default 1) of "contents" lie within "distance" (default 96) of it, it puts a new one here: item_shells,
item_spikes, item_rockets, item_cells, item_health, item_key1, item_key2, weapon_shotgun, weapon_supershotgun,
weapon_nailgun, weapon_supernailgun, vr_debris_piece (a rock or a brick: "model", e.g. progs/vr_rock3.mdl) or
vr_crate. "contentsflags": its spawnflags (item_health 1: the small kit). Its origin is the middle of the new one's
floor. Place one of them in the map as well (what it makes is precached by it).
*/
// vr_tutorial.qc:572
void func_vr_restock ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_restock, 3);
	const Ent self = game::self ();
	float t0;
	int t1 = I(80793); // (read before written on a path: the VM's slot)
	// if(deathmatch || coop || self.contents == NULLSTR)
	t0 = G->deathmatch || G->coop;
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(self->contents, I(616)));
	}
	if (t0 || QF(t1))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_sound("items/itembk2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53877, "items/itembk2.wav"));
	// VR_Tut_Precache(self.contents, self.model);
	qc::VR_Tut_Precache(QI(self->contents.bits ()), QI(self->model.bits ()));
	// if(self.count <= 0)
	if (self->count <= 0.0f)
	{
		// self.count = 1;
		self.set (&qfields::count, 1.0f);
	}
	// if(self.distance <= 0)
	if (self->distance <= 0.0f)
	{
		// self.distance = 96;
		self.set (&qfields::distance, 96.0f);
	}
	// if(!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 5;
		self.set (&qfields::wait, 5.0f);
	}
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.use = func_vr_restock_use;
	self.set (&qfields::use, G->func_vr_restock_use);
	// if(self.wait > 0)
	if (self->wait > 0.0f)
	{
		// self.think = func_vr_restock_think;
		self.set (&qfields::think, G->func_vr_restock_think);
		// self.nextthink = time + self.wait + random();
		t0 = G->time + self->wait;
		t0 = t0 + qbi::random();
		self.set (&qfields::nextthink, t0);
	}
	// };
}

// vr_tutorial.qc:610
int VR_Checkpoint_SaveName ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_SaveName, 3);
	// return strcat(mapname, "_checkpoint");
	I(OFS_PARM0) = G->mapname.id ();
	I(OFS_PARM1) = QSTR(56886, "_checkpoint");
	QCPP_BUILTIN(191772, 2, 9630); // strcat
	return I(OFS_RETURN);
}

// vr_tutorial.qc:615
void VR_Checkpoint_Take ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_Take, 3);
	const Ent self = game::self ();
	float t0;
	int p;
	// if(self.vr_cp_taken)
	if (self->vr_cp_taken != 0.0f)
	{
		// return;
		return;
	}
	// self.vr_cp_taken = time + 0.001;
	self.set (&qfields::vr_cp_taken, G->time + 0.00100000005f);
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// dprint(sprintf("checkpoint %s taken at %g\n", self.targetname, time));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56887, "checkpoint %s taken at %g\n"), self->targetname.bits (), G->time));
	// if((self.spawnflags & VR_CP_SAVE) && !coop && !deathmatch)
	t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	t0 = t0 && (!G->coop);
	if (t0 && (!G->deathmatch))
	{
		// localcmd(sprintf("save %s\n", VR_Checkpoint_SaveName()));
		I(OFS_RETURN) = qc::VR_Checkpoint_SaveName();
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(56888, "save %s\n"), F(OFS_RETURN)));
		// entity p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(self.message != NULLSTR && p != world)
		if (QCPP_SNE(self->message, I(616)) && (p != G->world.ofs ()))
		{
			// centerprint(p, self.message);
			qc::centerprint(p, QI(self->message.bits ()));
		}
		// };
	}
}

// vr_tutorial.qc:636
void info_vr_checkpoint_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_vr_checkpoint_think, 6);
	const Ent self = game::self ();
	float t0;
	int e, t1;
	// self.nextthink = time + 0.25;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 191818);
	QCPP_STOREP(t1, QI(G->time + 0.25f));
	// for(entity e = findradius(self.origin, self.distance); e; e = e.chain)
	e = QBUILTINI(qb::findradius, self->origin, self->distance);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.classname == "player" && e.health > 0)
		t0 = QCPP_SEQ(E(e)->classname, QSTR(53483, "player"));
		if (QI(t0))
		{
			t1 = QI(E(e)->health > 0.0f);
		}
		if (t0 && QF(t1))
		{
			// VR_Checkpoint_Take();
			qc::VR_Checkpoint_Take();
			// return;
			return;
		}
		// }
		e = E(e)->chain.ofs ();
	}
	// };
}

// vr_tutorial.qc:649
void info_vr_checkpoint_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_vr_checkpoint_use, 1);
	// VR_Checkpoint_Take();
	QCPP_CALL(191837, 0, qct::VR_Checkpoint_Take);
	// };
}

/*QUAKED info_vr_checkpoint (0.3 1 0.3) (-16 -16 -24) (16 16 32)
Quake VR: where a player who dies comes back (single player), instead of the level restarting: taken when he comes
within "distance" (default 96) of it, or when it is used. He comes back at the latest one taken, facing its "angle",
with a new life (the level's starting items and health; the keys he holds kept), the level as he left it. No
checkpoint taken: the level restarts, as Quake's.
SAVE: taken, the game is saved ("<map>_checkpoint", written over each time) and "message" centerprinted; while it is the
latest one taken, a death loads that save (the level as it was then: a fight after it starts again) instead.
*/
// vr_tutorial.qc:662
void info_vr_checkpoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_vr_checkpoint, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if(self.distance <= 0)
	if (self->distance <= 0.0f)
	{
		// self.distance = 96;
		self.set (&qfields::distance, 96.0f);
	}
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.use = info_vr_checkpoint_use;
	self.set (&qfields::use, G->info_vr_checkpoint_use);
	// self.think = info_vr_checkpoint_think;
	self.set (&qfields::think, G->info_vr_checkpoint_think);
	// self.nextthink = time + 0.5 + random() * 0.25;
	t0 = G->time + 0.5f;
	t1 = qbi::random() * 0.25f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// vr_tutorial.qc:676
int VR_Checkpoint_Latest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_Latest, 5);
	float t0;
	int best, e;
	bool t1;
	// entity best = world;
	best = G->world.ofs ();
	// for(entity e = find(world, classname, "info_vr_checkpoint"); e; e = find(e, classname, "info_vr_checkpoint"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56889, "info_vr_checkpoint"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_cp_taken && (best == world || e.vr_cp_taken > best.vr_cp_taken))
		t0 = E(e)->vr_cp_taken;
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = best == G->world.ofs () || E(e)->vr_cp_taken > E(best)->vr_cp_taken;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(56889, "info_vr_checkpoint"));
	}
	// return best;
	return best;
}

// vr_tutorial.qc:690
float VR_Checkpoint_Respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_Respawn, 1);
	float keys, t0;
	int cp, save;
	// entity cp = VR_Checkpoint_Latest();
	cp = qc::VR_Checkpoint_Latest();
	// if(coop || deathmatch || cp == world)
	if ((G->coop || G->deathmatch) || (cp == G->world.ofs ()))
	{
		// return FALSE;
		return 0.0f;
	}
	// string save = strcat(VR_Checkpoint_SaveName(), ".sav");
	save = QBUILTINI(qb::strcat, QF(qc::VR_Checkpoint_SaveName()), QSTR(56890, ".sav"));
	// if((cp.spawnflags & VR_CP_SAVE) && fileexists(save))
	t0 = (float)((int)E(cp)->spawnflags & (int)G->TRUE_);
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, save);
	}
	if (t0 && F(OFS_RETURN))
	{
		// if(!vr_cp_loading) // (asked once: the load comes on the next frame's commands)
		if (!QI(G->vr_cp_loading))
		{
			// vr_cp_loading = TRUE;
			G->vr_cp_loading = G->TRUE_;
			// dprint(sprintf("checkpoint: %s, loading %s\n", cp.targetname, save));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56891, "checkpoint: %s, loading %s\n"), E(cp)->targetname.bits (), save));
			// localcmd(sprintf("load %s\n", VR_Checkpoint_SaveName()));
			I(OFS_RETURN) = qc::VR_Checkpoint_SaveName();
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(56892, "load %s\n"), F(OFS_RETURN)));
		}
		// return TRUE;
		return G->TRUE_;
	}
	// float keys = self.items & (IT_KEY1 | IT_KEY2);
	keys = (float)((int)E(G->self)->items & (int)393216.0f);
	// SetNewParms();
	qc::SetNewParms();
	// PutClientInServer();
	qc::PutClientInServer();
	// self.items = self.items | keys;
	game::self ().set (&qfields::items, (float)((int)E(G->self)->items | (int)keys));
	// dprint(sprintf("checkpoint: back at %v\n", self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56894, "checkpoint: back at %v\n"), E(G->self)->origin));
	// return TRUE;
	return G->TRUE_;
}

// vr_tutorial.qc:724
void target_vr_music_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_music_use, 5);
	const Ent self = game::self ();
	float want, track, ternary;
	// float want = self.sounds;
	want = self->sounds;
	// if(self.music_folder != "" && want)
	if (QCPP_SNE(self->music_folder, QSTR(53425, "")) && want)
	{
		// want = campaignmusic(self.music_folder, self.sounds);
		want = QBUILTINF(qb::campaignmusic, self->music_folder.bits (), self->sounds);
		// if(!want)
		if (!QI(want))
		{
			// dprint(sprintf("music: no %s track %g, unchanged at %g\n", self.music_folder, self.sounds, time));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56895, "music: no %s track %g, unchanged at %g\n"), self->music_folder.bits (), self->sounds, G->time));
			// return;
			return;
		}
		// vr_music_track = want;
	}
	G->vr_music_track = want;
	// float track = want ? want : world.sounds;
	if (want != 0.0f)
	{
		ternary = want;
	}
	else
	{
		ternary = E(G->world)->sounds;
	}
	track = ternary;
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(MSG_ALL, track);
	qc::WriteByte(G->VR_ATT_DAGGER_, track);
	// WriteByte(MSG_ALL, track);
	qc::WriteByte(G->VR_ATT_DAGGER_, track);
	// dprint(sprintf("music: track %g at %g\n", track, time));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56896, "music: track %g at %g\n"), track, G->time));
	// };
}

/*QUAKED target_vr_music (0.6 0.3 1) (-8 -8 -8) (8 8 8)
Quake VR: when used, the music changes to CD track "sounds" (as worldspawn's "sounds": 2 to 11 are Quake's own), or
back to the map's own track with "sounds" 0. The tracks play from the player's own Quake (its music folders), at his
music volume; none there: silence, as the map's own. A saved game keeps the track. With "music_folder" (a campaign's
folder: "hipnotic", "rogue", "dopa", "mg1", "mg3", "id1") "sounds" is that campaign's own track (2 to 15), whatever
the game; when the player's Quake has no such track the music is left as it is.
*/
// vr_tutorial.qc:753
void target_vr_music ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_music, 3);
	const Ent self = game::self ();
	// self.use = target_vr_music_use;
	self.set (&qfields::use, G->target_vr_music_use);
	// };
}

// vr_tutorial.qc:761
void target_vr_message_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_message_think, 5);
	const Ent self = game::self ();
	float sent;
	int p;
	// float sent = FALSE;
	sent = 0.0f;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// if(p.flags & FL_CLIENT)
		if ((float)((int)E(p)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// viewmessage(p, self.message, self.wait);
			QBUILTIN(qb::viewmessage, p, self->message.bits (), self->wait);
			// sound(p, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
			qc::sound(p, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
			// sent = TRUE;
			sent = G->TRUE_;
		}
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// if(sent)
	if (sent != 0.0f)
	{
		// dprint(sprintf("message: sent at %g, for %g s\n", time, self.wait));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56897, "message: sent at %g, for %g s\n"), G->time, self->wait));
		// self.nextthink = 0; // (kept, not removed: the edicts the game spawns later stay where they were)
		self.set (&qfields::nextthink, 0.0f);
		// return;
		return;
	}
	// self.nextthink = time + 0.1; // no player yet
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_tutorial.qc:783
void target_vr_message_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_message_use, 6);
	const Ent self = game::self ();
	// self.think = target_vr_message_think;
	self.set (&qfields::think, G->target_vr_message_think);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

/*QUAKED target_vr_message (0.6 0.3 1) (-8 -8 -8) (8 8 8)
Quake VR: a message ("message") floating in the middle of every player's view (at eye level, as VR Calibration's text;
not in the wrist's hologram) for "wait" seconds (default 8), not a centre print's 2; on a flat screen a centre print held
that long. No new tip shows until it is gone. Shown when used, or with no "targetname" by itself
"delay" seconds (default 1) after the map starts.
*/
// vr_tutorial.qc:795
void target_vr_message ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_message, 3);
	const Ent self = game::self ();
	float ternary;
	// if(self.wait <= 0)
	if (self->wait <= 0.0f)
	{
		// self.wait = 8;
		self.set (&qfields::wait, 8.0f);
	}
	// self.use = target_vr_message_use;
	self.set (&qfields::use, G->target_vr_message_use);
	// if(self.targetname == "")
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// self.think = target_vr_message_think;
		self.set (&qfields::think, G->target_vr_message_think);
		// self.nextthink = time + (self.delay > 0 ? self.delay : 1);
		if (self->delay > 0.0f)
		{
			ternary = self->delay;
		}
		else
		{
			ternary = 1.0f;
		}
		self.set (&qfields::nextthink, G->time + ternary);
	}
	// };
}

// vr_tutorial.qc:816
void VR_Tutorial_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tutorial_Frame, 2);
	float n, t0;
	int cp, p, oself;
	// if(mapname != "vrtutorial")
	if (QI(QCPP_SNE(G->mapname, QSTR(54064, "vrtutorial"))))
	{
		// return;
		return;
	}
	// float n = cvar_hget(cvarh_vr_tutorial_goto);
	n = qbi::cvar_hget(G->cvarh_vr_tutorial_goto);
	// if(!vr_tut_goto_ready)
	if (!QI(G->vr_tut_goto_ready))
	{
		// vr_tut_goto_ready = TRUE;
		G->vr_tut_goto_ready = G->TRUE_;
		// vr_tut_goto_seen = n;
		G->vr_tut_goto_seen = n;
		// return;
		return;
	}
	// if(n == vr_tut_goto_seen)
	if (n == G->vr_tut_goto_seen)
	{
		// return;
		return;
	}
	// vr_tut_goto_seen = n;
	G->vr_tut_goto_seen = n;
	// entity cp = find(world, targetname, sprintf("cp%g", n));
	QBUILTIN(qb::sprintf, QSTR(56898, "cp%g"), n);
	cp = QBUILTINI(qb::find, G->world, fld::targetname, F(OFS_RETURN));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(cp == world || p == world)
	if ((cp == G->world.ofs ()) || (p == G->world.ofs ()))
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = cp;
	G->self = Ent (cp);
	// VR_Checkpoint_Take();
	qc::VR_Checkpoint_Take();
	// self = oself;
	G->self = Ent (oself);
	// setorigin(p, cp.origin);
	QBUILTIN(qb::setorigin, p, E(cp)->origin);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.angles = cp.angles;
	Ent (p).set (&qfields::angles, E(cp)->angles);
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// p.flags = p.flags - (p.flags & FL_ONGROUND);
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
	Ent (p).set (&qfields::flags, t0);
	// dprint(sprintf("tutorial: to lesson %g at %v\n", n, cp.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56899, "tutorial: to lesson %g at %v\n"), n, E(cp)->origin));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Tut_CornerOrigin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Tut_CornerOrigin (I(OFS_PARM0));
}
void VR_Tut_Make ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Tut_Make (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), QV(OFS_PARM4));
}
void VR_Tut_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Tut_Precache (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void trigger_vr_health_gate_touch ()
{
	float *const qg = qcvm->globals;
	qc::trigger_vr_health_gate_touch ();
	QCPP_DONEG();
}
void trigger_vr_health_gate ()
{
	float *const qg = qcvm->globals;
	qc::trigger_vr_health_gate ();
	QCPP_DONEG();
}
void VR_Spawner_Alive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Spawner_Alive (I(OFS_PARM0));
}
void VR_Spawner_Rouse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Spawner_Rouse (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Spawner_Unstrand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Spawner_Unstrand (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Spawner_Make ()
{
	float *const qg = qcvm->globals;
	qc::VR_Spawner_Make ();
	QCPP_DONEG();
}
void func_vr_spawner_think ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_spawner_think ();
	QCPP_DONEG();
}
void func_vr_spawner_use ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_spawner_use ();
	QCPP_DONEG();
}
void func_vr_spawner ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_spawner ();
	QCPP_DONEG();
}
void func_vr_target_die ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_target_die ();
	QCPP_DONEG();
}
void func_vr_target ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_target ();
	QCPP_DONEG();
}
void trap_vr_shooter_use ()
{
	float *const qg = qcvm->globals;
	qc::trap_vr_shooter_use ();
	QCPP_DONEG();
}
void trap_vr_shooter ()
{
	float *const qg = qcvm->globals;
	qc::trap_vr_shooter ();
	QCPP_DONEG();
}
void VR_Restock_Near ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Restock_Near (I(OFS_PARM0));
}
void VR_Restock_Put ()
{
	float *const qg = qcvm->globals;
	qc::VR_Restock_Put ();
	QCPP_DONEG();
}
void func_vr_restock_think ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_restock_think ();
	QCPP_DONEG();
}
void func_vr_restock_use ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_restock_use ();
	QCPP_DONEG();
}
void func_vr_restock ()
{
	float *const qg = qcvm->globals;
	qc::func_vr_restock ();
	QCPP_DONEG();
}
void VR_Checkpoint_SaveName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Checkpoint_SaveName ();
}
void VR_Checkpoint_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_Checkpoint_Take ();
	QCPP_DONEG();
}
void info_vr_checkpoint_think ()
{
	float *const qg = qcvm->globals;
	qc::info_vr_checkpoint_think ();
	QCPP_DONEG();
}
void info_vr_checkpoint_use ()
{
	float *const qg = qcvm->globals;
	qc::info_vr_checkpoint_use ();
	QCPP_DONEG();
}
void info_vr_checkpoint ()
{
	float *const qg = qcvm->globals;
	qc::info_vr_checkpoint ();
	QCPP_DONEG();
}
void VR_Checkpoint_Latest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Checkpoint_Latest ();
}
void VR_Checkpoint_Respawn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Checkpoint_Respawn ();
}
void target_vr_music_use ()
{
	float *const qg = qcvm->globals;
	qc::target_vr_music_use ();
	QCPP_DONEG();
}
void target_vr_music ()
{
	float *const qg = qcvm->globals;
	qc::target_vr_music ();
	QCPP_DONEG();
}
void target_vr_message_think ()
{
	float *const qg = qcvm->globals;
	qc::target_vr_message_think ();
	QCPP_DONEG();
}
void target_vr_message_use ()
{
	float *const qg = qcvm->globals;
	qc::target_vr_message_use ();
	QCPP_DONEG();
}
void target_vr_message ()
{
	float *const qg = qcvm->globals;
	qc::target_vr_message ();
	QCPP_DONEG();
}
void VR_Tutorial_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Tutorial_Frame ();
	QCPP_DONEG();
}
} // namespace qct
