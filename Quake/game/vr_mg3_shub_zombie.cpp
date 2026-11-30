// vr_mg3_shub_zombie.cpp -- the game code of QuakeC's vr_mg3_shub_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3_shub.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int wait = 511;
constexpr int classname = 28;
constexpr int mg3_szombie = 2900;
constexpr int health = 48;
constexpr int max_health = 79;
constexpr int inpain = 2735;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int th_missile = 465;
constexpr int th_melee = 466;
constexpr int use = 43;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int takedamage = 59;
constexpr int ideal_yaw = 85;
constexpr int view_ofs = 62;
constexpr int flags = 76;
constexpr int yaw_speed = 86;
constexpr int noise = 101;
constexpr int wad = 456;
constexpr int enemy = 75;
constexpr int frame = 30;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int velocity = 16;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int spawn = 13;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

/*QUAKED info_szombie_spawn (1 0 0) (-16 -16 -24) (16 16 32)
A spot where Dawn of the Machine's Shub-Niggurath (monster_oldone_new) raises a shub zombie: it lies there, then gets up 7 s later. Used, it rests 8 s.
*/
// vr_mg3_shub_zombie.qc:41
void info_szombie_spawn ()
{
	QCPP_ENTERF(9269, 1);
	// MG3_SZombie_Precache();
	qc::MG3_SZombie_Precache();
	// self.wait = -1;
	QSETF(G->self, fld::wait, 411537, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_shub_zombie.qc:47
void MG3_SZombie_Precache ()
{
	QCPP_ENTERF(9270, 1);
	// monster_zombie_precache();
	QCPP_CALL(411540, 0, qct::monster_zombie_precache);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_shub_zombie.qc:53
void MG3_SZombie_Setup (glm::vec3 org)
{
	QCPP_ENTERF(9271, 8);
	// self.classname = "monster_zombie";
	QSETI(G->self, fld::classname, 411542, QSTR(53635, "monster_zombie"));
	// self.mg3_szombie = TRUE;
	QSETF(G->self, fld::mg3_szombie, 411544, G->TRUE_);
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, MG3_ZOMBIE_PAINE12, zombie_paine13);
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_zombie, G->MG3_ZOMBIE_PAINE12_, G->zombie_paine13);
	// self.health = 60;
	QSETF(G->self, fld::health, 411550, 60.0f);
	// self.max_health = 60;
	QSETF(G->self, fld::max_health, 411552, 60.0f);
	// self.inpain = 2;
	QSETF(G->self, fld::inpain, 411554, 2.0f);
	// self.th_stand = zombie_stand1;
	QSETI(G->self, fld::th_stand, 411556, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	QSETI(G->self, fld::th_walk, 411558, G->zombie_walk1);
	// self.th_run = zombie_run1;
	QSETI(G->self, fld::th_run, 411560, G->zombie_run1);
	// self.th_pain = zombie_pain;
	QSETI(G->self, fld::th_pain, 411562, G->zombie_pain);
	// self.th_die = zombie_die;
	QSETI(G->self, fld::th_die, 411564, G->zombie_die);
	// self.th_missile = SUB_Null;
	QSETI(G->self, fld::th_missile, 411566, G->SUB_Null);
	// self.th_melee = zombie_missile; // (upstream: "unlike normal zombie, get close range first!")
	QSETI(G->self, fld::th_melee, 411568, G->zombie_missile);
	// self.use = monster_use;
	QSETI(G->self, fld::use, 411570, G->monster_use);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 411572, 0.0f);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 411574, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/zombie.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55615, "progs/zombie.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 24'); // (monster_zombie's; standing up gives it the hull's)
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 24.0f));
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 411586, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles_y;
	QSETF(G->self, fld::ideal_yaw, 411589, E(G->self)->angles.y);
	// self.view_ofs = '0 0 25';
	QSETV3(G->self, fld::view_ofs, 411591, glm::vec3(0.0f, 0.0f, 25.0f));
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 411595, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.yaw_speed = 20;
	QSETF(G->self, fld::yaw_speed, 411597, 20.0f);
	// self.noise = "zombie/z_idle.wav";
	QSETI(G->self, fld::noise, 411599, QSTR(53636, "zombie/z_idle.wav"));
	// self.wad = ZOMBIE_ONGROUND;
	QSETI(G->self, fld::wad, 411601, G->ZOMBIE_ONGROUND_);
	// MG3_Shub_CountMonster();
	qc::MG3_Shub_CountMonster();
	// self.enemy = VR_Player();
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	QSETI(G->self, fld::enemy, 411608, I(OFS_RETURN));
	// self.frame = MG3_ZOMBIE_PAINE12 + 1; // ($paine13: lying)
	QSETF(G->self, fld::frame, 411610, 174.0f);
	// self.think = zombie_paine11; // (5 s more, then up if there is room)
	QSETI(G->self, fld::think, 411612, G->zombie_paine11);
	// self.nextthink = time + 2;
	QSETF(G->self, fld::nextthink, 411615, G->time + 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_shub_zombie.qc:89
void MG3_SZombie_Raise ()
{
	QCPP_ENTERF(9272, 5);
	float count, pick, t0, t1;
	int e, oldself;
	// float count = 0;
	count = 0.0f;
	// entity e = find(world, classname, "monster_zombie");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(MG3_SZombie_Is(e)) count++;
		t0 = qc::MG3_SZombie_Is(e) != 0.0f;
		if (QI(t0))
		{
			count = count + 1.0f;
		}
		// e = find(e, classname, "monster_zombie");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53635, "monster_zombie"));
	}
	// }
	// if(count > 32)
	if (count > 32.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// count = 0;
	count = 0.0f;
	// e = find(world, classname, "info_szombie_spawn");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63461, "info_szombie_spawn"));
	// if(!e)
	if (!e)
	{
		// return; // (no spawn points: none raised)
		QCPP_LEAVE(); return;
	}
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.wait && (e.wait < time)) count++;
		t0 = E(e)->wait;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->wait < G->time;
		}
		if (t0 && t1)
		{
			count = count + 1.0f;
		}
		// e = find(e, classname, "info_szombie_spawn");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(63461, "info_szombie_spawn"));
	}
	// }
	// if(count == 0)
	if (count == 0.0f)
	{
		// dprint("MG3 Shub: every info_szombie_spawn resting\n");
		QBUILTIN(qb::dprint, QSTR(63462, "MG3 Shub: every info_szombie_spawn resting\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// float pick = floor(random() * (count - 1) + 0.5);
	F(OFS_RETURN) = qbi::random();
	pick = qbi::floor((F(OFS_RETURN) * (count - 1.0f)) + 0.5f);
	// e = find(world, classname, "info_szombie_spawn");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63461, "info_szombie_spawn"));
	// count = 0;
	count = 0.0f;
	// while(count != pick)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(count != pick)) break;
		// count++;
		count = count + 1.0f;
		// e = find(e, classname, "info_szombie_spawn");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(63461, "info_szombie_spawn"));
	}
	// }
	// if(!e)
	if (!e)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// e.wait = time + 8;
	QSETF(e, fld::wait, 411691, G->time + 8.0f);
	// entity oldself = self;
	oldself = G->self;
	// self = spawn();
	G->self = QBUILTINI(qb::spawn);
	// MG3_SZombie_Setup(e.origin);
	qc::MG3_SZombie_Setup(E(e)->origin);
	// self = oldself;
	G->self = oldself;
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_szombie (1 0 0) (-16 -16 -24) (16 16 32)
Dawn of the Machine's shub zombie: Quake's zombie lying here, getting up 7 s later and hunting you; it throws its flesh only up close. Counted.
*/
// vr_mg3_shub_zombie.qc:138
void monster_szombie ()
{
	QCPP_ENTERF(9273, 1);
	bool t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// MG3_SZombie_Precache();
	qc::MG3_SZombie_Precache();
	// MG3_SZombie_Setup(self.origin);
	qc::MG3_SZombie_Setup(E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_shub_zombie.qc:153
void breakable_stop ()
{
	QCPP_ENTERF(9274, 3);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 411713, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_shub_zombie.qc:158
void breakable_pain (int, float)
{
	QCPP_ENTERF(9275, 11);
	// self.health = 10000;
	QSETF(G->self, fld::health, 411716, 10000.0f);
	// self.velocity = '0 0 -20';
	QSETV3(G->self, fld::velocity, 411718, glm::vec3(0.0f, 0.0f, -20.0f));
	// self.think = breakable_stop;
	QSETI(G->self, fld::think, 411720, G->breakable_stop);
	// self.nextthink = self.ltime + 1;
	QSETF(G->self, fld::nextthink, 411724, E(G->self)->ltime + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_breakable (0 .5 .8) ?
Dawn of the Machine's sinking pillar (boss2): any damage sinks it 20 units (20 a second for a second from its last hit). 10000 health, restored each hit: only a blow of 10000 removes it.
*/
// vr_mg3_shub_zombie.qc:169
void func_breakable ()
{
	QCPP_ENTERF(9276, 17);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 411727, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 411729, G->AID_PLASMA_);
	// self.health = 10000;
	QSETF(G->self, fld::health, 411731, 10000.0f);
	// self.max_health = 10000;
	QSETF(G->self, fld::max_health, 411733, 10000.0f);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 411735, G->TRUE_);
	// self.th_pain = breakable_pain;
	QSETI(G->self, fld::th_pain, 411737, G->breakable_pain);
	// self.th_die = SUB_Remove;
	QSETI(G->self, fld::th_die, 411739, G->SUB_Remove);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void info_szombie_spawn ()
{
	float *const qg = qcvm->globals;
	qc::info_szombie_spawn ();
	QCPP_DONEG();
}
void MG3_SZombie_Precache ()
{
	float *const qg = qcvm->globals;
	qc::MG3_SZombie_Precache ();
	QCPP_DONEG();
}
void MG3_SZombie_Setup ()
{
	float *const qg = qcvm->globals;
	qc::MG3_SZombie_Setup (QV(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_SZombie_Raise ()
{
	float *const qg = qcvm->globals;
	qc::MG3_SZombie_Raise ();
	QCPP_DONEG();
}
void monster_szombie ()
{
	float *const qg = qcvm->globals;
	qc::monster_szombie ();
	QCPP_DONEG();
}
void breakable_stop ()
{
	float *const qg = qcvm->globals;
	qc::breakable_stop ();
	QCPP_DONEG();
}
void breakable_pain ()
{
	float *const qg = qcvm->globals;
	qc::breakable_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void func_breakable ()
{
	float *const qg = qcvm->globals;
	qc::func_breakable ();
	QCPP_DONEG();
}
} // namespace qct
