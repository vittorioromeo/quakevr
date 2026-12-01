// vr_mg3_shub_zombie.cpp -- the game code of QuakeC's vr_mg3_shub_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3_shub.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr.h"
#include "gview/vr_mg3_shub_zombie.h"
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
constexpr int info_szombie_spawn = 9269;
constexpr int MG3_SZombie_Precache = 9270;
constexpr int MG3_SZombie_Setup = 9271;
constexpr int MG3_SZombie_Raise = 9272;
constexpr int monster_szombie = 9273;
constexpr int breakable_stop = 9274;
constexpr int breakable_pain = 9275;
constexpr int func_breakable = 9276;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm info_szombie_spawn {63461}; // "info_szombie_spawn"
constexpr game::StrImm mg3_shub_every_info_szombie_spawn {63462}; // "MG3 Shub: every info_szombie_spawn resting\n"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

/*QUAKED info_szombie_spawn (1 0 0) (-16 -16 -24) (16 16 32)
A spot where Dawn of the Machine's Shub-Niggurath (monster_oldone_new) raises a shub zombie: it lies there, then gets up 7 s later. Used, it rests 8 s.
*/
// vr_mg3_shub_zombie.qc:41
void info_szombie_spawn (Ent self)
{
	const FnFrame frame (fnum::info_szombie_spawn);
	// MG3_SZombie_Precache();
	qc::MG3_SZombie_Precache ();
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// };
}

// vr_mg3_shub_zombie.qc:47
void MG3_SZombie_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Precache);
	// monster_zombie_precache();
	qc::monster_zombie_precache ();
	// };
}

// vr_mg3_shub_zombie.qc:53
void MG3_SZombie_Setup (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Setup);
	// self.classname = "monster_zombie";
	self.set (&qfields::classname, qstr::monster_zombie);
	// self.mg3_szombie = TRUE;
	self.set (&qfields::mg3_szombie, G->TRUE_);
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, MG3_ZOMBIE_PAINE12, zombie_paine13);
	qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_zombie, G->MG3_ZOMBIE_PAINE12_, G->zombie_paine13);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// self.max_health = 60;
	self.set (&qfields::max_health, 60.0f);
	// self.inpain = 2;
	self.set (&qfields::inpain, 2.0f);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	self.set (&qfields::th_walk, G->zombie_walk1);
	// self.th_run = zombie_run1;
	self.set (&qfields::th_run, G->zombie_run1);
	// self.th_pain = zombie_pain;
	self.set (&qfields::th_pain, G->zombie_pain);
	// self.th_die = zombie_die;
	self.set (&qfields::th_die, G->zombie_die);
	// self.th_missile = SUB_Null;
	self.set (&qfields::th_missile, G->SUB_Null);
	// self.th_melee = zombie_missile; // (upstream: "unlike normal zombie, get close range first!")
	self.set (&qfields::th_melee, G->zombie_missile);
	// self.use = monster_use;
	self.set (&qfields::use, G->monster_use);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/zombie.mdl");
	bi::setmodel (self, qstr::progs_zombie_mdl);
	// setsize(self, '-12 -12 -24', '12 12 24'); // (monster_zombie's; standing up gives it the hull's)
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	// setorigin(self, org);
	bi::setorigin (self, org);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ideal_yaw = self.angles_y;
	self.set (&qfields::ideal_yaw, self->angles.y);
	// self.view_ofs = '0 0 25';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// self.noise = "zombie/z_idle.wav";
	self.set (&qfields::noise, qstr::zombie_z_idle_wav);
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	// MG3_Shub_CountMonster();
	qc::MG3_Shub_CountMonster ();
	// self.enemy = VR_Player();
	self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	// self.frame = MG3_ZOMBIE_PAINE12 + 1; // ($paine13: lying)
	self.set (&qfields::frame, 174.0f);
	// self.think = zombie_paine11; // (5 s more, then up if there is room)
	self.set (&qfields::think, G->zombie_paine11);
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// };
}

// vr_mg3_shub_zombie.qc:89
void MG3_SZombie_Raise ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Raise);
	float count, pick, t0, t1;
	int e, oldself;
	// float count = 0;
	count = 0.0f;
	// entity e = find(world, classname, "monster_zombie");
	e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(MG3_SZombie_Is(e)) count++;
		t0 = qc::MG3_SZombie_Is (Ent (e)) != 0.0f;
		if (QI (t0))
		{
			count = count + 1.0f;
		}
		// e = find(e, classname, "monster_zombie");
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	// }
	// if(count > 32)
	if (count > 32.0f)
	{
		// return;
		return;
	}
	// count = 0;
	count = 0.0f;
	// e = find(world, classname, "info_szombie_spawn");
	e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
	// if(!e)
	if (!e)
	{
		// return; // (no spawn points: none raised)
		return;
	}
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.wait && (e.wait < time)) count++;
		t0 = E (e)->wait;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->wait < G->time;
		}
		if (t0 && t1)
		{
			count = count + 1.0f;
		}
		// e = find(e, classname, "info_szombie_spawn");
		e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
	}
	// }
	// if(count == 0)
	if (count == 0.0f)
	{
		// dprint("MG3 Shub: every info_szombie_spawn resting\n");
		bi::dprint (qstr::mg3_shub_every_info_szombie_spawn);
		// return;
		return;
	}
	// float pick = floor(random() * (count - 1) + 0.5);
	pick = qbi::floor ((qbi::random () * (count - 1.0f)) + 0.5f);
	// e = find(world, classname, "info_szombie_spawn");
	e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
	// count = 0;
	count = 0.0f;
	// while(count != pick)
	for (;;)
	{
		frame.loop ();
		if (!(count != pick))
			break;
		// count++;
		count = count + 1.0f;
		// e = find(e, classname, "info_szombie_spawn");
		e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
	}
	// }
	// if(!e)
	if (!e)
	{
		// return;
		return;
	}
	// e.wait = time + 8;
	Ent (e).set (&qfields::wait, G->time + 8.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// MG3_SZombie_Setup(e.origin);
	qc::MG3_SZombie_Setup (game::self (), E (e)->origin);
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

/*QUAKED monster_szombie (1 0 0) (-16 -16 -24) (16 16 32)
Dawn of the Machine's shub zombie: Quake's zombie lying here, getting up 7 s later and hunting you; it throws its flesh only up close. Counted.
*/
// vr_mg3_shub_zombie.qc:138
void monster_szombie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_szombie);
	bool t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (t0)
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// MG3_SZombie_Precache();
	qc::MG3_SZombie_Precache ();
	// MG3_SZombie_Setup(self.origin);
	qc::MG3_SZombie_Setup (self, self->origin);
	// };
}

// vr_mg3_shub_zombie.qc:153
void breakable_stop (Ent self)
{
	const FnFrame frame (fnum::breakable_stop);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_mg3_shub_zombie.qc:158
void breakable_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::breakable_pain);
	// self.health = 10000;
	self.set (&qfields::health, 10000.0f);
	// self.velocity = '0 0 -20';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -20.0f));
	// self.think = breakable_stop;
	self.set (&qfields::think, G->breakable_stop);
	// self.nextthink = self.ltime + 1;
	self.set (&qfields::nextthink, self->ltime + 1.0f);
	// };
}

/*QUAKED func_breakable (0 .5 .8) ?
Dawn of the Machine's sinking pillar (boss2): any damage sinks it 20 units (20 a second for a second from its last hit). 10000 health, restored each hit: only a blow of 10000 removes it.
*/
// vr_mg3_shub_zombie.qc:169
void func_breakable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_breakable);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.health = 10000;
	self.set (&qfields::health, 10000.0f);
	// self.max_health = 10000;
	self.set (&qfields::max_health, 10000.0f);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.th_pain = breakable_pain;
	self.set (&qfields::th_pain, G->breakable_pain);
	// self.th_die = SUB_Remove;
	self.set (&qfields::th_die, G->SUB_Remove);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void info_szombie_spawn ()
{
	float* const qg = qcvm->globals;
	qc::info_szombie_spawn (game::self ());
	QCPP_DONEG ();
}
void MG3_SZombie_Precache ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SZombie_Precache ();
	QCPP_DONEG ();
}
void MG3_SZombie_Setup ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SZombie_Setup (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_SZombie_Raise ()
{
	float* const qg = qcvm->globals;
	qc::MG3_SZombie_Raise ();
	QCPP_DONEG ();
}
void monster_szombie ()
{
	float* const qg = qcvm->globals;
	qc::monster_szombie (game::self ());
	QCPP_DONEG ();
}
void breakable_stop ()
{
	float* const qg = qcvm->globals;
	qc::breakable_stop (game::self ());
	QCPP_DONEG ();
}
void breakable_pain ()
{
	float* const qg = qcvm->globals;
	qc::breakable_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void func_breakable ()
{
	float* const qg = qcvm->globals;
	qc::func_breakable (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
