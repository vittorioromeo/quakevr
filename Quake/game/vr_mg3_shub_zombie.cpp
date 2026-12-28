// vr_mg3_shub_zombie.cpp -- the game code of QuakeC's vr_mg3_shub_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3_shub.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr.h"
#include "gview/vr_mg3_shub_zombie.h"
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
constexpr int info_szombie_spawn = 9269;
constexpr int MG3_SZombie_Precache = 9270;
constexpr int MG3_SZombie_Setup = 9271;
constexpr int MG3_SZombie_Raise = 9272;
constexpr int monster_szombie = 9273;
constexpr int breakable_stop = 9274;
constexpr int breakable_pain = 9275;
constexpr int func_breakable = 9276;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int monster_use = 2451;
constexpr int zombie_stand1 = 6252;
constexpr int zombie_walk1 = 6274;
constexpr int zombie_run1 = 6293;
constexpr int zombie_missile = 6352;
constexpr int zombie_paine11 = 6436;
constexpr int zombie_die = 6456;
constexpr int zombie_pain = 6458;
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
	qc::MG3_SZombie_Precache ();
	self.set (&qfields::wait, -1.0f);
}

// vr_mg3_shub_zombie.qc:47
void MG3_SZombie_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Precache);
	qc::monster_zombie_precache ();
}

// vr_mg3_shub_zombie.qc:53
void MG3_SZombie_Setup (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Setup);
	self.set (&qfields::classname, qstr::monster_zombie);
	self.set (&qfields::mg3_szombie, 1.0f);
	qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_zombie, qk::MG3_ZOMBIE_PAINE12, G->zombie_paine13);
	self.set (&qfields::health, 60.0f);
	self.set (&qfields::max_health, 60.0f);
	self.set (&qfields::inpain, 2.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::zombie_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::zombie_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::zombie_run1));
	self.set (&qfields::th_pain, game::Fn (fnum::zombie_pain));
	self.set (&qfields::th_die, game::Fn (fnum::zombie_die));
	self.set (&qfields::th_missile, game::Fn (fnum::SUB_Null));
	// (upstream: "unlike normal zombie, get close range first!")
	self.set (&qfields::th_melee, game::Fn (fnum::zombie_missile));
	self.set (&qfields::use, game::Fn (fnum::monster_use));
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, qstr::progs_zombie_mdl);
	// (monster_zombie's; standing up gives it the hull's)
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	bi::setorigin (self, org);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::ideal_yaw, self->angles.y);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::yaw_speed, 20.0f);
	self.set (&qfields::noise, qstr::zombie_z_idle_wav);
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	qc::MG3_Shub_CountMonster ();
	self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	// self.frame = MG3_ZOMBIE_PAINE12 + 1; // ($paine13: lying)
	self.set (&qfields::frame, 174.0f);
	// (5 s more, then up if there is room)
	self.set (&qfields::think, game::Fn (fnum::zombie_paine11));
	self.set (&qfields::nextthink, G->time + 2.0f);
}

// vr_mg3_shub_zombie.qc:89
void MG3_SZombie_Raise ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Raise);
	float count = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	while (frame.turn () && e)
	{
		if (qc::MG3_SZombie_Is (Ent (e)) != 0.0f)
		{
			count = count + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	if (count > 32.0f)
	{
		return;
	}
	count = 0.0f;
	e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
	if (!e)
	{
		// (no spawn points: none raised)
		return;
	}
	while (frame.turn () && e)
	{
		if (E (e)->wait && (E (e)->wait < G->time))
		{
			count = count + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
	}
	if (count == 0.0f)
	{
		bi::dprint (qstr::mg3_shub_every_info_szombie_spawn);
		return;
	}
	float pick = qbi::floor ((qbi::random () * (count - 1.0f)) + 0.5f);
	e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
	count = 0.0f;
	while (frame.turn () && (count != pick))
	{
		count = count + 1.0f;
		e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
	}
	if (!e)
	{
		return;
	}
	Ent (e).set (&qfields::wait, G->time + 8.0f);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	qc::MG3_SZombie_Setup (game::self (), E (e)->origin);
	G->self = Ent (oldself);
}

/*QUAKED monster_szombie (1 0 0) (-16 -16 -24) (16 16 32)
Dawn of the Machine's shub zombie: Quake's zombie lying here, getting up 7 s later and hunting you; it throws its flesh only up close. Counted.
*/
// vr_mg3_shub_zombie.qc:138
void monster_szombie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_szombie);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	qc::MG3_SZombie_Precache ();
	qc::MG3_SZombie_Setup (self, self->origin);
}

// vr_mg3_shub_zombie.qc:153
void breakable_stop (Ent self)
{
	const FnFrame frame (fnum::breakable_stop);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_mg3_shub_zombie.qc:158
void breakable_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::breakable_pain);
	self.set (&qfields::health, 10000.0f);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -20.0f));
	self.set (&qfields::think, game::Fn (fnum::breakable_stop));
	self.set (&qfields::nextthink, self->ltime + 1.0f);
}

/*QUAKED func_breakable (0 .5 .8) ?
Dawn of the Machine's sinking pillar (boss2): any damage sinks it 20 units (20 a second for a second from its last hit). 10000 health, restored each hit: only a blow of 10000 removes it.
*/
// vr_mg3_shub_zombie.qc:169
void func_breakable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_breakable);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::health, 10000.0f);
	self.set (&qfields::max_health, 10000.0f);
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::th_pain, game::Fn (fnum::breakable_pain));
	self.set (&qfields::th_die, game::Fn (fnum::SUB_Remove));
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
