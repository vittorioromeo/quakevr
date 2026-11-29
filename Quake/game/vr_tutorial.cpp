// vr_tutorial.cpp -- the game code of QuakeC's vr_tutorial.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int spawnflags = 89;
constexpr int angles = 19;
constexpr int model = 29;
constexpr int touch = 42;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int attack_finished = 475;
constexpr int enemy = 75;
constexpr int vr_spawn_seen = 700;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int weapon = 50;
constexpr int vr_spawner = 694;
constexpr int vr_spawn_left = 696;
constexpr int vr_spawn_armed = 697;
constexpr int vr_spawn_by = 698;
constexpr int count = 527;
constexpr int wait = 511;
constexpr int movetype = 8;
constexpr int use = 43;
constexpr int takedamage = 59;
constexpr int th_die = 468;
constexpr int vr_cratekind = 659;
constexpr int skin = 31;
constexpr int modelindex = 0;
constexpr int health = 48;
constexpr int max_health = 79;
constexpr int th_pain = 467;
constexpr int owner = 95;
constexpr int avelocity = 22;
constexpr int vr_foeshot = 665;
constexpr int distance = 539;
constexpr int vr_cp_taken = 695;
constexpr int items = 58;
constexpr int targetname = 91;
constexpr int fixangle = 69;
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
} // namespace

namespace qc
{

// vr_tutorial.qc:24
float VR_Tut_CornerOrigin (int cls_)
{
	QCPP_ENTERF(2674, 10);
	float t0;
	// return cls == "item_shells" || cls == "item_spikes" || cls == "item_rockets" || cls == "item_cells" ||
	t0 = QCPP_SEQ(cls_, QSTR(51074, "item_shells")) || QCPP_SEQ(cls_, QSTR(51075, "item_spikes"));
	t0 = t0 || QCPP_SEQ(cls_, QSTR(51076, "item_rockets"));
	t0 = t0 || QCPP_SEQ(cls_, QSTR(51080, "item_cells"));
	// cls == "item_health";
	return QRET(t0 || QCPP_SEQ(cls_, QSTR(54256, "item_health")));
}

// vr_tutorial.qc:33
int VR_Tut_Make (int cls_, glm::vec3 at, float xFlags, int xModel, glm::vec3 xAngles)
{
	QCPP_ENTERF(2675, 2);
	float t1 = F(80776); // (read before written on a path: the VM's slot)
	float ok, item;
	int oself, e, t0;
	// entity oself = self;
	oself = G->self;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// self = e;
	G->self = e;
	// e.classname = cls;
	QSETI(e, fld::classname, 190730, cls_);
	// e.spawnflags = xFlags;
	QSETF(e, fld::spawnflags, 190732, xFlags);
	// e.angles = xAngles;
	QSETV3(e, fld::angles, 190734, xAngles);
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
		t1 = QCPP_SEQ(cls_, QSTR(56863, "item_key2"));
		if (QCPP_SEQ(cls_, QSTR(56862, "item_key1")) || t1)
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
	if (QCPP_SEQ(cls_, QSTR(51074, "item_shells")))
	{
		qc::item_shells();
		// else if(cls == "item_spikes")         { item_spikes(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51075, "item_spikes")))
	{
		qc::item_spikes();
		// else if(cls == "item_rockets")        { item_rockets(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51076, "item_rockets")))
	{
		qc::item_rockets();
		// else if(cls == "item_cells")          { item_cells(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51080, "item_cells")))
	{
		qc::item_cells();
		// else if(cls == "item_health")         { item_health(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54256, "item_health")))
	{
		qc::item_health();
		// else if(cls == "item_key1")           { item_key1(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56862, "item_key1")))
	{
		qc::item_key1();
		// else if(cls == "item_key2")           { item_key2(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56863, "item_key2")))
	{
		qc::item_key2();
		// else if(cls == "weapon_shotgun")      { weapon_shotgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54086, "weapon_shotgun")))
	{
		qc::weapon_shotgun();
		// else if(cls == "weapon_supershotgun") { weapon_supershotgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54089, "weapon_supershotgun")))
	{
		qc::weapon_supershotgun();
		// else if(cls == "weapon_nailgun")      { weapon_nailgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54092, "weapon_nailgun")))
	{
		qc::weapon_nailgun();
		// else if(cls == "weapon_supernailgun") { weapon_supernailgun(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54096, "weapon_supernailgun")))
	{
		qc::weapon_supernailgun();
		// else if(cls == "weapon_axe")          { weapon_axe(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54079, "weapon_axe")))
	{
		qc::weapon_axe();
		// else if(cls == "weapon_knight_sword") { weapon_knight_sword(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(54118, "weapon_knight_sword")))
	{
		qc::weapon_knight_sword();
		// else if(cls == "weapon_dagger")       { weapon_dagger(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56864, "weapon_dagger")))
	{
		qc::weapon_dagger();
		// else if(cls == "item_armor1")         { item_armor1(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(51081, "item_armor1")))
	{
		qc::item_armor1();
		// else if(cls == "vr_debris_piece")     { e.model = xModel; item = FALSE; vr_debris_piece(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(56865, "vr_debris_piece")))
	{
		QSETI(e, fld::model, 190821, xModel);
		item = G->cVR_OffHand;
		qc::vr_debris_piece();
		// else if(cls == "vr_crate")            { item = FALSE; vr_crate(); }
	}
	else if (QCPP_SEQ(cls_, QSTR(55161, "vr_crate")))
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
	G->self = oself;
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
		return QRET(G->world);
	}
	// if(e.nextthink < 0)
	if (E(e)->nextthink < 0.0f)
	{
		// return world; // (it removed itself: a freed entity's nextthink is -1)
		return QRET(G->world);
	}
	// return e;
	return QRET(e);
}

// vr_tutorial.qc:95
void VR_Tut_Precache (int cls_, int xModel)
{
	QCPP_ENTERF(2676, 8);
	float ternary, ternary_77485, t0;
	int e;
	// if(cls == NULLSTR || cls == "none" || cls == "vr_debris_piece" || cls == "vr_crate")
	t0 = QCPP_SEQ(cls_, I(616)) || QCPP_SEQ(cls_, QSTR(53491, "none"));
	t0 = t0 || QCPP_SEQ(cls_, QSTR(56865, "vr_debris_piece"));
	if (t0 || QCPP_SEQ(cls_, QSTR(55161, "vr_crate")))
	{
		// return; // (the rocks, the bricks and the crates are always precached)
		QCPP_LEAVE(); return;
	}
	// if(cls == "weapon_axe" || cls == "weapon_knight_sword" || cls == "weapon_dagger")
	t0 = QCPP_SEQ(cls_, QSTR(54079, "weapon_axe")) || QCPP_SEQ(cls_, QSTR(54118, "weapon_knight_sword"));
	if (t0 || QCPP_SEQ(cls_, QSTR(56864, "weapon_dagger")))
	{
		// precache_model(WeaponIdToModel(cls == "weapon_axe" ? WID_AXE : WID_SWORD,
		if (QCPP_SEQ(cls_, QSTR(54079, "weapon_axe")))
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 13.0f;
			// cls == "weapon_dagger" ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0));
		}
		if (QCPP_SEQ(cls_, QSTR(56864, "weapon_dagger")))
		{
			t0 = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
			ternary_77485 = t0;
		}
		else
		{
			ternary_77485 = 0.0f;
		}
		QBUILTIN(qb::precache_model, QF(qc::WeaponIdToModel(ternary, ternary_77485)));
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_tut_precaching = TRUE;
	G->vr_tut_precaching = G->TRUE_;
	// entity e = VR_Tut_Make(cls, '0 0 0', 0, xModel, '0 0 0');
	e = qc::VR_Tut_Make(cls_, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, xModel, glm::vec3(0.0f, 0.0f, 0.0f));
	// vr_tut_precaching = FALSE;
	G->vr_tut_precaching = G->cVR_OffHand;
	// if(e != world)
	if (e != G->world)
	{
		// remove(e);
		QBUILTIN(qb::remove, e);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:120
void trigger_vr_health_gate_touch ()
{
	QCPP_ENTERF(2677, 3);
	float t1 = F(80776); // (read before written on a path: the VM's slot)
	float need, ternary;
	int t0;
	// if(other.classname != "player" || other.health <= 0)
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53476, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	if (QF(t0) || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float need = self.health > 0 ? self.health : other.max_health;
	if (E(G->self)->health > 0.0f)
	{
		ternary = E(G->self)->health;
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
		QSETI(G->self, fld::touch, 190924, G->SUB_Null);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 190926, 0.0f);
		// self.think = SUB_Remove;
		QSETI(G->self, fld::think, 190928, G->SUB_Remove);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 190931, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time >= self.attack_finished && self.message != NULLSTR)
	t0 = QI(G->time >= E(G->self)->attack_finished);
	if (t0)
	{
		t1 = QCPP_SNE(E(G->self)->message, I(616));
	}
	if (QF(t0) && t1)
	{
		// centerprint(other, self.message);
		qc::centerprint(G->other, QI(QF(E(G->self)->message)));
		// self.attack_finished = time + 2;
		QSETF(G->self, fld::attack_finished, 190945, G->time + 2.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_vr_health_gate (.5 .5 .5) ?
Quake VR: fires its "target" once, when the player touches it at full health (his max_health, or "health" if set: a
door that opens only then, as vrtutorial's). Below it, "message" is centerprinted (every 2 seconds while he stays in it).
*/
// vr_tutorial.qc:148
void trigger_vr_health_gate ()
{
	QCPP_ENTERF(2678, 1);
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = trigger_vr_health_gate_touch;
	QSETI(G->self, fld::touch, 190949, G->trigger_vr_health_gate_touch);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:158
float VR_Spawner_Alive (int xSpawner)
{
	QCPP_ENTERF(2679, 3);
	float t1 = F(80776); // (read before written on a path: the VM's slot)
	float n;
	int e, t0;
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.vr_spawner == xSpawner && (e.flags & FL_MONSTER) && e.health > 0 && e.deadflag == DEAD_NO)
		t0 = QI(E(e)->vr_spawner == xSpawner);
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
	return QRET(n);
}

// vr_tutorial.qc:172
void VR_Spawner_Rouse (int xSpawner)
{
	QCPP_ENTERF(2680, 4);
	float t1 = F(80776); // (read before written on a path: the VM's slot)
	int p, e, oself, t0;
	// entity p = xSpawner.vr_spawn_by;
	p = E(xSpawner)->vr_spawn_by;
	// if(p.classname != "player" || p.health <= 0 || (p.flags & FL_NOTARGET))
	t0 = QI(QCPP_SNE(E(p)->classname, QSTR(53476, "player")));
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
		QCPP_LEAVE(); return;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.vr_spawner == xSpawner && (e.flags & FL_MONSTER) && e.health > 0 && e.enemy == world && e.th_run &&
		t0 = QI(E(e)->vr_spawner == xSpawner);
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
		t1 = QF(E(e)->th_run);
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// e.takedamage != DAMAGE_NO)
			t1 = E(e)->takedamage != G->cVR_OffHand;
		}
		if (QF(t0) && t1)
		{
			// entity oself = self;
			oself = G->self;
			// self = e;
			G->self = e;
			// self.enemy = p;
			QSETI(G->self, fld::enemy, 191018, p);
			// FoundTarget();
			qc::FoundTarget();
			// self = oself;
			G->self = oself;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:200
void VR_Spawner_Unstrand (int xSpawner)
{
	QCPP_ENTERF(2681, 4);
	float t2 = F(80776); // (read before written on a path: the VM's slot)
	float seen, clear, t3;
	int p, e, o, t1;
	glm::vec3 org, v0;
	// entity p = xSpawner.vr_spawn_by;
	p = E(xSpawner)->vr_spawn_by;
	// vector org = xSpawner.origin;
	org = E(xSpawner)->origin;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.vr_spawner != xSpawner || !(e.flags & FL_MONSTER) || e.health <= 0 || e.deadflag != DEAD_NO)
		t1 = QI(E(e)->vr_spawner != xSpawner);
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
				t2 = QCPP_SEQ(E(p)->classname, QSTR(53476, "player"));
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
				QSETF(e, fld::vr_spawn_seen, 191081, G->time);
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
					QCPP_LOOP(1);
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
							t3 = QCPP_SEQ(E(o)->classname, QSTR(53476, "player"));
						}
						t2 = t2 || t3;
					}
					if (QF(t1) && t2)
					{
						// clear = FALSE;
						clear = G->cVR_OffHand;
					}
					// }
					o = E(o)->chain;
				}
				// if(!clear)
				if (!QI(clear))
				{
					// continue;
					// e.origin, org));
				}
				else
				{
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56866, "spawner %s: its %s stranded out of sight at %v: back at %v\n"), QF(E(xSpawner)->targetname), QF(E(e)->classname), E(e)->origin, org));
					// spawn_tfog(e.origin);
					qc::spawn_tfog(E(e)->origin);
					// setorigin(e, org);
					QBUILTIN(qb::setorigin, e, org);
					// e.velocity = '0 0 0';
					QSETV3(e, fld::velocity, 191128, glm::vec3(0.0f, 0.0f, 0.0f));
					// e.flags = e.flags - (e.flags & FL_ONGROUND);
					t1 = QI(E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_));
					t2 = QF(QCPP_ADDRESS(e, fld::flags, 191134));
					QCPP_STOREP(QI(t2), t1);
					// spawn_tfog(org);
					qc::spawn_tfog(org);
					// e.vr_spawn_seen = time;
					QSETF(e, fld::vr_spawn_seen, 191138, G->time);
					// }
				}
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:249
void VR_Spawner_Make ()
{
	QCPP_ENTERF(2682, 5);
	float t1 = F(80776); // (read before written on a path: the VM's slot)
	float t0;
	int sp, e;
	glm::vec3 org;
	// entity sp = self;
	sp = G->self;
	// vector org = sp.origin;
	org = E(sp)->origin;
	// for(entity e = findradius(org, 40); e; e = e.chain)
	e = QBUILTINI(qb::findradius, org, 40.0f);
	for (;;)
	{
		QCPP_LOOP(1);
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
			t1 = QCPP_SEQ(E(e)->classname, QSTR(53476, "player"));
		}
		if (t0 || t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// }
		e = E(e)->chain;
	}
	// self = spawn();
	G->self = QBUILTINI(qb::spawn);
	// self.spawnflags = 0;
	QSETF(G->self, fld::spawnflags, 191169, 0.0f);
	// self.angles = sp.angles;
	QSETV3(G->self, fld::angles, 191172, E(sp)->angles);
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// if(sp.weapon == 0 && sp.vr_spawn_arm != 0)
	if (E(sp)->weapon == 0.0f && E(sp)->vr_spawn_arm != 0.0f)
	{
		// self.classname = "monster_vr_grunt";
		QSETI(G->self, fld::classname, 191184, QSTR(56867, "monster_vr_grunt"));
		// self.weapon = sp.vr_spawn_arm;
		QSETF(G->self, fld::weapon, 191187, E(sp)->vr_spawn_arm);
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
	QSETI(G->self, fld::vr_spawner, 191196, sp);
	// self = sp;
	G->self = sp;
	// spawn_tfog(org);
	qc::spawn_tfog(org);
	// sp.vr_spawn_left--;
	QSETF(sp, fld::vr_spawn_left, 191203, E(sp)->vr_spawn_left + -1.0f);
	// dprint(sprintf("spawner %s: made a %s at %v, %g to come\n", sp.targetname, VR_EnemyDispenser_Model(sp.weapon), org,
	I(OFS_RETURN) = qc::VR_EnemyDispenser_Model(E(sp)->weapon);
	// sp.vr_spawn_left));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56868, "spawner %s: made a %s at %v, %g to come\n"), QF(E(sp)->targetname), F(OFS_RETURN), org, E(sp)->vr_spawn_left));
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:285
void func_vr_spawner_think ()
{
	QCPP_ENTERF(2683, 6);
	float before, t0;
	int t1;
	// self.nextthink = time + 0.25;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 191217);
	QCPP_STOREP(t1, QI(G->time + 0.25f));
	// if(self.vr_spawn_left > 0 && time >= self.attack_finished)
	t0 = E(G->self)->vr_spawn_left > 0.0f;
	if (QI(t0))
	{
		t1 = QI(G->time >= E(G->self)->attack_finished);
	}
	if (t0 && QF(t1))
	{
		// float before = self.vr_spawn_left;
		before = E(G->self)->vr_spawn_left;
		// VR_Spawner_Make();
		qc::VR_Spawner_Make();
		// if(self.vr_spawn_left < before)
		if (E(G->self)->vr_spawn_left < before)
		{
			// self.attack_finished = time + self.wait;
			QSETF(G->self, fld::attack_finished, 191233, G->time + E(G->self)->wait);
		}
		// if(self.spawnflags & 2)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// VR_Spawner_Rouse(self);
		qc::VR_Spawner_Rouse(G->self);
	}
	// VR_Spawner_Unstrand(self);
	qc::VR_Spawner_Unstrand(G->self);
	// if(self.vr_spawn_left <= 0 && self.vr_spawn_armed && VR_Spawner_Alive(self) == 0)
	t1 = QI(E(G->self)->vr_spawn_armed);
	t0 = (E(G->self)->vr_spawn_left <= 0.0f) && QF(t1);
	if (QI(t0))
	{
		t1 = QI(qc::VR_Spawner_Alive(G->self) == 0.0f);
	}
	if (t0 && QF(t1))
	{
		// self.vr_spawn_armed = 0;
		QSETF(G->self, fld::vr_spawn_armed, 191253, 0.0f);
		// self.nextthink = 0;
		QSETF(G->self, fld::nextthink, 191255, 0.0f);
		// activator = self.vr_spawn_by;
		G->activator = E(G->self)->vr_spawn_by;
		// dprint(sprintf("spawner %s: all dead, fires %s\n", self.targetname, self.target));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56869, "spawner %s: all dead, fires %s\n"), QF(E(G->self)->targetname), QF(E(G->self)->target)));
		// SUB_UseTargets();
		qc::SUB_UseTargets();
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:312
void func_vr_spawner_use ()
{
	QCPP_ENTERF(2684, 4);
	float t0, t1;
	// if((self.spawnflags & 1) && (self.vr_spawn_left > 0 || VR_Spawner_Alive(self) > 0))
	t0 = (float)((int)E(G->self)->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->vr_spawn_left > 0.0f || qc::VR_Spawner_Alive(G->self) > 0.0f;
	}
	if (t0 && t1)
	{
		// if(activator.classname == "player" && self.message != NULLSTR)
		if (QCPP_SEQ(E(G->activator)->classname, QSTR(53476, "player")) && QCPP_SNE(E(G->self)->message, I(616)))
		{
			// centerprint(activator, self.message);
			qc::centerprint(G->activator, QI(QF(E(G->self)->message)));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(activator.classname == "player")
	if (QCPP_SEQ(E(G->activator)->classname, QSTR(53476, "player")))
	{
		// self.vr_spawn_by = activator;
		QSETI(G->self, fld::vr_spawn_by, 191293, G->activator);
		// else if(self.vr_spawn_by == world)
	}
	else if (E(G->self)->vr_spawn_by == G->world)
	{
		// self.vr_spawn_by = VR_Player();
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53476, "player"));
		QSETI(G->self, fld::vr_spawn_by, 191303, I(OFS_RETURN));
	}
	// self.vr_spawn_left = self.vr_spawn_left + self.count;
	t0 = E(G->self)->vr_spawn_left + E(G->self)->count;
	QSETF(G->self, fld::vr_spawn_left, 191308, t0);
	// self.vr_spawn_armed = 1;
	QSETF(G->self, fld::vr_spawn_armed, 191310, 1.0f);
	// self.think = func_vr_spawner_think;
	QSETI(G->self, fld::think, 191312, G->func_vr_spawner_think);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 191315, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(2685, 3);
	float t0;
	int mdl;
	// if(self.weapon < 5)
	if (E(G->self)->weapon < 5.0f)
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
		mdl = qc::VR_EnemyDispenser_Model(E(G->self)->weapon);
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
	if (E(G->self)->count <= 0.0f)
	{
		// self.count = 1;
		QSETF(G->self, fld::count, 191341, 1.0f);
	}
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0.5;
		QSETF(G->self, fld::wait, 191345, 0.5f);
	}
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 191347, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 191349, 0.0f);
	// self.use = func_vr_spawner_use;
	QSETI(G->self, fld::use, 191351, G->func_vr_spawner_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:381
void func_vr_target_die ()
{
	QCPP_ENTERF(2686, 9);
	float k;
	int ternary, ternary_77490;
	glm::vec3 mid, dir;
	// vector mid = (self.absmin + self.absmax) * 0.5;
	mid = (E(G->self)->absmin + E(G->self)->absmax) * 0.5f;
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
		ternary = QSTR(55090, "vr/crate_break1.wav");
	}
	else
	{
		if (k < 2.0f)
		{
			ternary_77490 = QSTR(55091, "vr/crate_break2.wav");
		}
		else
		{
			ternary_77490 = QSTR(55092, "vr/crate_break3.wav");
		}
		ternary = ternary_77490;
		// VR_Crate_Volume(1, cvar_hget(cvarh_vr_crate_break_volume)),
	}
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_crate_break_volume);
	F(OFS_RETURN) = qc::VR_Crate_Volume(1.0f, F(OFS_RETURN));
	// ATTN_NORM);
	qc::sound(G->self, G->cVR_OffHand, ternary, F(OFS_RETURN), G->TRUE_);
	// particle2(mid, dir, QVR_PARTICLE_PRESET_WOODDUST, 24);
	QBUILTIN(qb::particle2, mid, dir, G->VR_GRAB_AMMO_POUCH_, 24.0f);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 191402, 0.0f);
	// self.th_die = SUB_Null;
	QSETI(G->self, fld::th_die, 191404, G->SUB_Null);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 191406, 0.0f);
	// self.vr_cratekind = 1; // (a small crate's splinters: VR_Crate_Pieces reads its kind, box and skin)
	QSETF(G->self, fld::vr_cratekind, 191408, 1.0f);
	// self.skin = 2;
	QSETF(G->self, fld::skin, 191410, 2.0f);
	// VR_Crate_Pieces(self, mid, dir);
	qc::VR_Crate_Pieces(G->self, mid, dir);
	// self.vr_cratekind = 0;
	QSETF(G->self, fld::vr_cratekind, 191416, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 191418, G->string_null);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 191420, 0.0f);
	// self.think = SUB_Remove;
	QSETI(G->self, fld::think, 191422, G->SUB_Remove);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 191425, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_vr_target (0.8 0.5 0.2) ?
Quake VR: a target board (a brush) that breaks into splinters when it is shot, struck or blown up ("health", default
10), firing its "target" (the activator: what broke it). vrtutorial's firing range: a trigger_counter opens the way on.
*/
// vr_tutorial.qc:413
void func_vr_target ()
{
	QCPP_ENTERF(2687, 7);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 191428, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 191430, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// self.health = 10;
		QSETF(G->self, fld::health, 191441, 10.0f);
	}
	// self.max_health = self.health;
	QSETF(G->self, fld::max_health, 191444, E(G->self)->health);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 191446, G->TRUE_);
	// self.th_pain = SUB_NullPain;
	QSETI(G->self, fld::th_pain, 191448, G->SUB_NullPain);
	// self.th_die = func_vr_target_die;
	QSETI(G->self, fld::th_die, 191450, G->func_vr_target_die);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:436
void trap_vr_shooter_use ()
{
	QCPP_ENTERF(2688, 3);
	float flight;
	int p, ternary, ternary_77487, g_, s, t0;
	glm::vec3 at, dir, v0;
	// entity p = activator.classname == "player" ? activator : VR_Player();
	if (QCPP_SEQ(E(G->activator)->classname, QSTR(53476, "player")))
	{
		ternary = G->activator;
	}
	else
	{
		ternary = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53476, "player"));
	}
	p = ternary;
	// if(p == world)
	if (p == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector at = p.origin + '0 0 16'; // (his chest)
	at = E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	// dprint(sprintf("trap_vr_shooter %s: a %s at %v\n", self.targetname, self.style == 1 ? "grenade" : "spike", at));
	if (E(G->self)->style == 1.0f)
	{
		ternary_77487 = QSTR(53552, "grenade");
	}
	else
	{
		ternary_77487 = QSTR(55211, "spike");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56870, "trap_vr_shooter %s: a %s at %v\n"), QF(E(G->self)->targetname), ternary_77487, at));
	// if(self.style == 1)
	if (E(G->self)->style == 1.0f)
	{
		// sound(self, CHAN_WEAPON, "weapons/grenade.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(56871, "weapons/grenade.wav"), 1.0f, G->TRUE_);
		// entity g = spawn();
		g_ = QBUILTINI(qb::spawn);
		// g.owner = self;
		QSETI(g_, fld::owner, 191493, G->self);
		// g.movetype = MOVETYPE_BOUNCE;
		QSETF(g_, fld::movetype, 191495, G->MOVETYPE_BOUNCE_);
		// g.solid = SOLID_BBOX;
		QSETF(g_, fld::solid, 191497, G->VR_ATT_DAGGER_);
		// g.classname = "ogre_grenade";
		QSETI(g_, fld::classname, 191499, QSTR(56872, "ogre_grenade"));
		// float flight = 1;
		flight = 1.0f;
		// g.velocity = (at - self.origin) * (1 / flight) + '0 0 1' * (0.5 * cvar_hget(cvarh_sv_gravity) * flight);
		v0 = (at - E(G->self)->origin) * (1.0f / flight);
		t0 = QI(0.5f * qbi::cvar_hget(G->cvarh_sv_gravity));
		v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * (QF(t0) * flight));
		QSETV3(g_, fld::velocity, 191512, v0);
		// g.avelocity = '300 300 300';
		QSETV3(g_, fld::avelocity, 191514, glm::vec3(300.0f, 300.0f, 300.0f));
		// g.angles = vectoangles(g.velocity);
		QBUILTIN(qb::vectoangles, E(g_)->velocity);
		QSETV3(g_, fld::angles, 191518, QV(OFS_RETURN));
		// g.touch = OgreGrenadeTouch;
		QSETI(g_, fld::touch, 191520, G->OgreGrenadeTouch);
		// g.nextthink = time + VR_Grenade_Fuse();
		F(OFS_RETURN) = qc::VR_Grenade_Fuse();
		QSETF(g_, fld::nextthink, 191524, G->time + F(OFS_RETURN));
		// g.think = OgreGrenadeExplode;
		QSETI(g_, fld::think, 191526, G->OgreGrenadeExplode);
		// setmodel(g, "progs/grenade.mdl");
		QBUILTIN(qb::setmodel, g_, QSTR(54207, "progs/grenade.mdl"));
		// setsize(g, '0 0 0', '0 0 0');
		QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(g, self.origin);
		QBUILTIN(qb::setorigin, g_, E(G->self)->origin);
		// VR_Grenade_Make(g, OgreGrenadeExplode, g.nextthink - time, FALSE);
		qc::VR_Grenade_Make(g_, G->OgreGrenadeExplode, E(g_)->nextthink - G->time, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// vector dir = normalize(at - self.origin);
	dir = qbi::normalize(at - E(G->self)->origin);
	// sound(self, CHAN_VOICE, "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56724, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	// entity s = launch_spike(self.origin, dir);
	s = qc::launch_spike(E(G->self)->origin, dir);
	// s.velocity = dir * 500;
	QSETV3(s, fld::velocity, 191561, dir * 500.0f);
	// s.vr_foeshot = TRUE; // (an enemy's shot though no monster fired it: a swing bats it back, VR_Deflect_IsProjectile)
	QSETF(s, fld::vr_foeshot, 191563, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_vr_shooter (0 .5 .8) (-8 -8 -8) (8 8 8)
Quake VR: when used, fires at the player who used it (single player: the player): "style" 0 a spike straight at him,
1 a grenade lobbed to come down at him a second later (the ogre's: catch it and throw it back). For batting and
catching practice (vrtutorial's lesson 13).
*/
// vr_tutorial.qc:482
void trap_vr_shooter ()
{
	QCPP_ENTERF(2689, 2);
	// precache_model("progs/grenade.mdl");
	QBUILTIN(qb::precache_model, QSTR(54207, "progs/grenade.mdl"));
	// precache_sound("weapons/grenade.wav");
	QBUILTIN(qb::precache_sound, QSTR(56871, "weapons/grenade.wav"));
	// precache_sound("weapons/spike2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56724, "weapons/spike2.wav"));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 191572, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 191574, 0.0f);
	// self.use = trap_vr_shooter_use;
	QSETI(G->self, fld::use, 191576, G->trap_vr_shooter_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:496
float VR_Restock_Near (int xRestock)
{
	QCPP_ENTERF(2690, 5);
	float t2 = F(80777); // (read before written on a path: the VM's slot)
	float n, wid, wkind, wflags, t0;
	int t1 = I(80776); // (read before written on a path: the VM's slot)
	int cls_, cls2, e;
	glm::vec3 v0;
	// float n = 0;
	n = 0.0f;
	// string cls = xRestock.contents;
	cls_ = E(xRestock)->contents;
	// string cls2 = cls;
	cls2 = cls_;
	// if(cls == "vr_debris_piece")
	if (QCPP_SEQ(cls_, QSTR(56865, "vr_debris_piece")))
	{
		// cls = "vr_rock";
		cls_ = QSTR(55064, "vr_rock");
		// cls2 = "vr_brick";
		cls2 = QSTR(55063, "vr_brick");
	}
	// float wid = 0;
	wid = 0.0f;
	// float wkind = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); // (the sword's kind bits: a dagger's, a knight's sword's none)
	wkind = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
	// float wflags = 0;
	wflags = 0.0f;
	// if(cls == "weapon_axe") { wid = WID_AXE; }
	if (QCPP_SEQ(cls_, QSTR(54079, "weapon_axe")))
	{
		wid = 2.0f;
		// else if(cls == "weapon_knight_sword") { wid = WID_SWORD; }
	}
	else if (QCPP_SEQ(cls_, QSTR(54118, "weapon_knight_sword")))
	{
		wid = 13.0f;
		// else if(cls == "weapon_dagger") { wid = WID_SWORD; wflags = wkind; }
	}
	else if (QCPP_SEQ(cls_, QSTR(56864, "weapon_dagger")))
	{
		wid = 13.0f;
		wflags = wkind;
	}
	// if(wid)
	if (wid != 0.0f)
	{
		// cls = "thrown_weapon";
		cls_ = QSTR(53755, "thrown_weapon");
		// cls2 = cls;
		cls2 = cls_;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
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
	return QRET(n);
}

// vr_tutorial.qc:530
void VR_Restock_Put ()
{
	QCPP_ENTERF(2691, 2);
	float near_, t0;
	int e;
	// float near = VR_Restock_Near(self);
	near_ = qc::VR_Restock_Near(G->self);
	// if(cvar_hget(cvarh_developer) >= 2)
	t0 = qbi::cvar_hget(G->cvarh_developer) >= 2.0f;
	if (QI(t0))
	{
		// dprint(sprintf("restock: %g %s near %v (of %g)\n", near, self.contents, self.origin, self.count));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56876, "restock: %g %s near %v (of %g)\n"), near_, QF(E(G->self)->contents), E(G->self)->origin, E(G->self)->count));
	}
	// if(near >= self.count)
	if (near_ >= E(G->self)->count)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity e = VR_Tut_Make(self.contents, self.origin, self.contentsflags, self.model, self.angles);
	e = qc::VR_Tut_Make(QI(QF(E(G->self)->contents)), E(G->self)->origin, E(G->self)->contentsflags, QI(QF(E(G->self)->model)), E(G->self)->angles);
	// if(e != world)
	if (e != G->world)
	{
		// sound(self, CHAN_VOICE, "items/itembk2.wav", 0.6, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53870, "items/itembk2.wav"), 0.600000024f, G->TRUE_);
		// dprint(sprintf("restock: a new %s at %v (%g were near)\n", self.contents, self.origin, near));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56877, "restock: a new %s at %v (%g were near)\n"), QF(E(G->self)->contents), E(G->self)->origin, near_));
		// };
		QCPP_LEAVE(); return;
	}
	// dprint(sprintf("restock: a new %s at %v could not be made\n", self.contents, self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56878, "restock: a new %s at %v could not be made\n"), QF(E(G->self)->contents), E(G->self)->origin));
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:553
void func_vr_restock_think ()
{
	QCPP_ENTERF(2692, 1);
	// VR_Restock_Put();
	qc::VR_Restock_Put();
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 191709, G->time + E(G->self)->wait);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:559
void func_vr_restock_use ()
{
	QCPP_ENTERF(2693, 1);
	// VR_Restock_Put();
	QCPP_CALL(191712, 0, qct::VR_Restock_Put);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(2694, 3);
	float t0;
	int t1 = I(80776); // (read before written on a path: the VM's slot)
	// if(deathmatch || coop || self.contents == NULLSTR)
	t0 = G->deathmatch || G->coop;
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->self)->contents, I(616)));
	}
	if (t0 || QF(t1))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_sound("items/itembk2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53870, "items/itembk2.wav"));
	// VR_Tut_Precache(self.contents, self.model);
	qc::VR_Tut_Precache(QI(QF(E(G->self)->contents)), QI(QF(E(G->self)->model)));
	// if(self.count <= 0)
	if (E(G->self)->count <= 0.0f)
	{
		// self.count = 1;
		QSETF(G->self, fld::count, 191732, 1.0f);
	}
	// if(self.distance <= 0)
	if (E(G->self)->distance <= 0.0f)
	{
		// self.distance = 96;
		QSETF(G->self, fld::distance, 191737, 96.0f);
	}
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 5;
		QSETF(G->self, fld::wait, 191741, 5.0f);
	}
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 191743, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 191745, 0.0f);
	// self.use = func_vr_restock_use;
	QSETI(G->self, fld::use, 191747, G->func_vr_restock_use);
	// if(self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// self.think = func_vr_restock_think;
		QSETI(G->self, fld::think, 191752, G->func_vr_restock_think);
		// self.nextthink = time + self.wait + random();
		t0 = G->time + E(G->self)->wait;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 191758, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:610
int VR_Checkpoint_SaveName ()
{
	QCPP_ENTERF(2695, 3);
	// return strcat(mapname, "_checkpoint");
	I(OFS_PARM0) = G->mapname;
	I(OFS_PARM1) = QSTR(56879, "_checkpoint");
	QCPP_BUILTIN(191763, 2, 9630); // strcat
	return QRET(I(OFS_RETURN));
}

// vr_tutorial.qc:615
void VR_Checkpoint_Take ()
{
	QCPP_ENTERF(2696, 3);
	float t0;
	int p;
	// if(self.vr_cp_taken)
	if (E(G->self)->vr_cp_taken != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.vr_cp_taken = time + 0.001;
	QSETF(G->self, fld::vr_cp_taken, 191770, G->time + 0.00100000005f);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 191772, 0.0f);
	// dprint(sprintf("checkpoint %s taken at %g\n", self.targetname, time));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56880, "checkpoint %s taken at %g\n"), QF(E(G->self)->targetname), G->time));
	// if((self.spawnflags & VR_CP_SAVE) && !coop && !deathmatch)
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t0 = t0 && (!G->coop);
	if (t0 && (!G->deathmatch))
	{
		// localcmd(sprintf("save %s\n", VR_Checkpoint_SaveName()));
		I(OFS_RETURN) = qc::VR_Checkpoint_SaveName();
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(56881, "save %s\n"), F(OFS_RETURN)));
		// entity p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53476, "player"));
		// if(self.message != NULLSTR && p != world)
		if (QCPP_SNE(E(G->self)->message, I(616)) && (p != G->world))
		{
			// centerprint(p, self.message);
			qc::centerprint(p, QI(QF(E(G->self)->message)));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:636
void info_vr_checkpoint_think ()
{
	QCPP_ENTERF(2697, 6);
	float t0;
	int e, t1;
	// self.nextthink = time + 0.25;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 191809);
	QCPP_STOREP(t1, QI(G->time + 0.25f));
	// for(entity e = findradius(self.origin, self.distance); e; e = e.chain)
	e = QBUILTINI(qb::findradius, E(G->self)->origin, E(G->self)->distance);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.classname == "player" && e.health > 0)
		t0 = QCPP_SEQ(E(e)->classname, QSTR(53476, "player"));
		if (QI(t0))
		{
			t1 = QI(E(e)->health > 0.0f);
		}
		if (t0 && QF(t1))
		{
			// VR_Checkpoint_Take();
			qc::VR_Checkpoint_Take();
			// return;
			QCPP_LEAVE(); return;
		}
		// }
		e = E(e)->chain;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:649
void info_vr_checkpoint_use ()
{
	QCPP_ENTERF(2698, 1);
	// VR_Checkpoint_Take();
	QCPP_CALL(191828, 0, qct::VR_Checkpoint_Take);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(2699, 3);
	float t0, t1;
	// if(self.distance <= 0)
	if (E(G->self)->distance <= 0.0f)
	{
		// self.distance = 96;
		QSETF(G->self, fld::distance, 191833, 96.0f);
	}
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 191835, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 191837, 0.0f);
	// self.use = info_vr_checkpoint_use;
	QSETI(G->self, fld::use, 191839, G->info_vr_checkpoint_use);
	// self.think = info_vr_checkpoint_think;
	QSETI(G->self, fld::think, 191841, G->info_vr_checkpoint_think);
	// self.nextthink = time + 0.5 + random() * 0.25;
	t0 = G->time + 0.5f;
	t1 = qbi::random() * 0.25f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 191847, t0);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:676
int VR_Checkpoint_Latest ()
{
	QCPP_ENTERF(2700, 5);
	float t0;
	int best, e;
	bool t1;
	// entity best = world;
	best = G->world;
	// for(entity e = find(world, classname, "info_vr_checkpoint"); e; e = find(e, classname, "info_vr_checkpoint"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56882, "info_vr_checkpoint"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.vr_cp_taken && (best == world || e.vr_cp_taken > best.vr_cp_taken))
		t0 = E(e)->vr_cp_taken;
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = best == G->world || E(e)->vr_cp_taken > E(best)->vr_cp_taken;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(56882, "info_vr_checkpoint"));
	}
	// return best;
	return QRET(best);
}

// vr_tutorial.qc:690
float VR_Checkpoint_Respawn ()
{
	QCPP_ENTERF(2701, 1);
	float keys, t0;
	int cp, save;
	// entity cp = VR_Checkpoint_Latest();
	cp = qc::VR_Checkpoint_Latest();
	// if(coop || deathmatch || cp == world)
	if ((G->coop || G->deathmatch) || (cp == G->world))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// string save = strcat(VR_Checkpoint_SaveName(), ".sav");
	save = QBUILTINI(qb::strcat, QF(qc::VR_Checkpoint_SaveName()), QSTR(56883, ".sav"));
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
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56884, "checkpoint: %s, loading %s\n"), QF(E(cp)->targetname), save));
			// localcmd(sprintf("load %s\n", VR_Checkpoint_SaveName()));
			I(OFS_RETURN) = qc::VR_Checkpoint_SaveName();
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(56885, "load %s\n"), F(OFS_RETURN)));
		}
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// float keys = self.items & (IT_KEY1 | IT_KEY2);
	keys = (float)((int)E(G->self)->items & (int)393216.0f);
	// SetNewParms();
	qc::SetNewParms();
	// PutClientInServer();
	qc::PutClientInServer();
	// self.items = self.items | keys;
	QSETF(G->self, fld::items, 191918, (float)((int)E(G->self)->items | (int)keys));
	// dprint(sprintf("checkpoint: back at %v\n", self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56887, "checkpoint: back at %v\n"), E(G->self)->origin));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_tutorial.qc:724
void target_vr_music_use ()
{
	QCPP_ENTERF(2702, 5);
	float want, track, ternary;
	// float want = self.sounds;
	want = E(G->self)->sounds;
	// if(self.music_folder != "" && want)
	if (QCPP_SNE(E(G->self)->music_folder, QSTR(53418, "")) && want)
	{
		// want = campaignmusic(self.music_folder, self.sounds);
		want = QBUILTINF(qb::campaignmusic, QF(E(G->self)->music_folder), E(G->self)->sounds);
		// if(!want)
		if (!QI(want))
		{
			// dprint(sprintf("music: no %s track %g, unchanged at %g\n", self.music_folder, self.sounds, time));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56888, "music: no %s track %g, unchanged at %g\n"), QF(E(G->self)->music_folder), E(G->self)->sounds, G->time));
			// return;
			QCPP_LEAVE(); return;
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
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56889, "music: track %g at %g\n"), track, G->time));
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(2703, 3);
	// self.use = target_vr_music_use;
	QSETI(G->self, fld::use, 191967, G->target_vr_music_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:761
void target_vr_message_think ()
{
	QCPP_ENTERF(2704, 5);
	float sent;
	int p;
	// float sent = FALSE;
	sent = 0.0f;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53476, "player"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!p) break;
		// if(p.flags & FL_CLIENT)
		if ((float)((int)E(p)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// viewmessage(p, self.message, self.wait);
			QBUILTIN(qb::viewmessage, p, QF(E(G->self)->message), E(G->self)->wait);
			// sound(p, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
			qc::sound(p, G->VR_ATT_DAGGER_, QSTR(54043, "misc/talk.wav"), 1.0f, G->TRUE_);
			// sent = TRUE;
			sent = G->TRUE_;
		}
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53476, "player"));
	}
	// if(sent)
	if (sent != 0.0f)
	{
		// dprint(sprintf("message: sent at %g, for %g s\n", time, self.wait));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56890, "message: sent at %g, for %g s\n"), G->time, E(G->self)->wait));
		// self.nextthink = 0; // (kept, not removed: the edicts the game spawns later stay where they were)
		QSETF(G->self, fld::nextthink, 192006, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1; // no player yet
	QSETF(G->self, fld::nextthink, 192010, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:783
void target_vr_message_use ()
{
	QCPP_ENTERF(2705, 6);
	// self.think = target_vr_message_think;
	QSETI(G->self, fld::think, 192013, G->target_vr_message_think);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 192016, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(2706, 3);
	float ternary;
	// if(self.wait <= 0)
	if (E(G->self)->wait <= 0.0f)
	{
		// self.wait = 8;
		QSETF(G->self, fld::wait, 192022, 8.0f);
	}
	// self.use = target_vr_message_use;
	QSETI(G->self, fld::use, 192024, G->target_vr_message_use);
	// if(self.targetname == "")
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53418, "")))
	{
		// self.think = target_vr_message_think;
		QSETI(G->self, fld::think, 192029, G->target_vr_message_think);
		// self.nextthink = time + (self.delay > 0 ? self.delay : 1);
		if (E(G->self)->delay > 0.0f)
		{
			ternary = E(G->self)->delay;
		}
		else
		{
			ternary = 1.0f;
		}
		QSETF(G->self, fld::nextthink, 192038, G->time + ternary);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_tutorial.qc:816
void VR_Tutorial_Frame ()
{
	QCPP_ENTERF(2707, 2);
	float n, t0;
	int cp, p, oself;
	// if(mapname != "vrtutorial")
	if (QI(QCPP_SNE(G->mapname, QSTR(54057, "vrtutorial"))))
	{
		// return;
		QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
	}
	// if(n == vr_tut_goto_seen)
	if (n == G->vr_tut_goto_seen)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_tut_goto_seen = n;
	G->vr_tut_goto_seen = n;
	// entity cp = find(world, targetname, sprintf("cp%g", n));
	QBUILTIN(qb::sprintf, QSTR(56891, "cp%g"), n);
	cp = QBUILTINI(qb::find, G->world, fld::targetname, F(OFS_RETURN));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53476, "player"));
	// if(cp == world || p == world)
	if ((cp == G->world) || (p == G->world))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity oself = self;
	oself = G->self;
	// self = cp;
	G->self = cp;
	// VR_Checkpoint_Take();
	qc::VR_Checkpoint_Take();
	// self = oself;
	G->self = oself;
	// setorigin(p, cp.origin);
	QBUILTIN(qb::setorigin, p, E(cp)->origin);
	// p.velocity = '0 0 0';
	QSETV3(p, fld::velocity, 192080, glm::vec3(0.0f, 0.0f, 0.0f));
	// p.angles = cp.angles;
	QSETV3(p, fld::angles, 192083, E(cp)->angles);
	// p.fixangle = TRUE;
	QSETF(p, fld::fixangle, 192085, G->TRUE_);
	// p.flags = p.flags - (p.flags & FL_ONGROUND);
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
	QSETF(p, fld::flags, 192091, t0);
	// dprint(sprintf("tutorial: to lesson %g at %v\n", n, cp.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56892, "tutorial: to lesson %g at %v\n"), n, E(cp)->origin));
	// };
	QCPP_LEAVE(); return;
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
