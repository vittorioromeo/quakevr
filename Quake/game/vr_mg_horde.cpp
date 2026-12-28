// vr_mg_horde.cpp -- the game code of QuakeC's vr_mg_horde.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_run.h"
#include "decls/weapons.h"
#include "gview/vr_mg_horde.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
constexpr int VR_WAVE_KINDS_ = 38256;
constexpr int MGH_SQUADS_ = 10743;
constexpr int MGH_WAVES_ = 10924;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int MGH_category = 1989;
constexpr int nextthink = 46;
constexpr int wave = 2001;
constexpr int targetname = 91;
constexpr int alpha = 662;
constexpr int MGH_expiring = 1996;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MGH_HordeGetPlayersAlive = 1837;
constexpr int MGH_HordeGetMonstersAlive = 1838;
constexpr int MGH_HordeFindTarget = 1839;
constexpr int MGH_monster_start_use = 1840;
constexpr int info_monster_start = 1841;
constexpr int info_monster_start_ranged = 1842;
constexpr int info_monster_start_flying = 1843;
constexpr int info_monster_start_boss = 1844;
constexpr int info_horde_ammo = 1845;
constexpr int info_horde_item = 1846;
constexpr int info_horde_key = 1847;
constexpr int MGH_PrecacheMonsters = 1848;
constexpr int MGH_SpawnMonster = 1850;
constexpr int MGH_MonsterStart = 1851;
constexpr int MGH_horde_ammo_touch = 1852;
constexpr int MGH_horde_health_touch = 1853;
constexpr int MGH_horde_armor_touch = 1854;
constexpr int MGH_horde_print_keys = 1855;
constexpr int MGH_horde_set_keys = 1856;
constexpr int MGH_horde_key_set_all = 1857;
constexpr int MGH_horde_key_give_all = 1858;
constexpr int MGH_horde_key_remove_all = 1859;
constexpr int MGH_horde_key_give = 1860;
constexpr int MGH_horde_key_spend = 1861;
constexpr int MGH_horde_key_touch = 1862;
constexpr int MGH_SpawnAmmo = 1863;
constexpr int MGH_SpawnItem = 1864;
constexpr int MGH_SpawnKey = 1865;
constexpr int MGH_SpawnGoldKey = 1866;
constexpr int MGH_SpawnSilverKey = 1867;
constexpr int MGH_GetKey = 1868;
constexpr int MGH_SpawnSquad2 = 1869;
constexpr int MGH_WaveRow = 1870;
constexpr int MGH_HordeFindSpawnpoint = 1871;
constexpr int MGH_SpawnWave2 = 1872;
constexpr int MGH_SpawnWavePrep = 1873;
constexpr int MGH_Countdown4 = 1874;
constexpr int MGH_Countdown3 = 1875;
constexpr int MGH_Countdown2 = 1876;
constexpr int MGH_Countdown = 1877;
constexpr int MGH_RespawnAllPlayers = 1878;
constexpr int MGH_Wavecheck = 1879;
constexpr int MGH_SetHorde = 1880;
constexpr int horde_manager = 1881;
constexpr int MGH_PowerupFade = 1882;
constexpr int MGH_horde_powerup_think = 1883;
constexpr int MGH_horde_spawn_powerup = 1884;
constexpr int MGH_remote_wavecheck = 1885;
constexpr int MGH_CheckBlockedSpawn = 1886;
constexpr int MGH_Active = 1887;
constexpr int MGH_CenterprintAll = 1888;
constexpr int MGH_SilentFog = 1889;
constexpr int MGH_PlacePickup = 1890;
constexpr int MGH_Revive = 1891;
constexpr int MGH_DeathThink = 1892;
constexpr int MGH_ResetHunger = 1893;
constexpr int MGH_RuneHunger = 1894;
constexpr int MGH_Kill = 1895;
constexpr int MGH_PowerupFrame = 1896;
constexpr int MGH_SelectSpawn = 1897;
constexpr int MGH_powerup_touch = 1898;
constexpr int MGH_MarkMonster = 1899;
constexpr int MGH_NextArena = 1900;
constexpr int FoundTarget = 629;
constexpr int SUB_Null = 879;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_mg_horde.qc:67
float MGH_HordeGetPlayersAlive ()
{
	QCPP_FN (MGH_HordeGetPlayersAlive);
	float playercount = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->health > 0.0f)
		{
			if ((float)((int)E (e)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				playercount = playercount + 1.0f;
			}
			else
			{
				bi::dprint (QS ("Player is no longer a client!\n"));
			}
		}
		e = bi::find (Ent (e), fld::classname, QS ("player")).ofs ();
	}
	game::dprint (QS ("there are "), playercount, QS (" players alive.\n"));
	return playercount;
}

// vr_mg_horde.qc:100
float MGH_HordeGetMonstersAlive ()
{
	QCPP_FN (MGH_HordeGetMonstersAlive);
	int t1 = I (80529); // (read before written on a path: the VM's slot)
	float monstercount = 0.0f;
	int e = bi::find (G->world, fld::MGH_category, QS ("monster")).ofs ();
	while (frame.turn () && e)
	{
		float t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->classname, QS ("monster_zombie")));
		}
		if (t0 && QF (t1))
		{
			monstercount = monstercount + 1.0f;
		}
		e = bi::find (Ent (e), fld::MGH_category, QS ("monster")).ofs ();
	}
	bi::dprint (QS ("verification count. There are "));
	bi::dprint (bi::ftos (monstercount));
	bi::dprint (QS (" monsters alive.\n"));
	return monstercount;
}

// vr_mg_horde.qc:128
Ent MGH_HordeFindTarget ()
{
	QCPP_FN (MGH_HordeFindTarget);
	float playercount = qc::MGH_HordeGetPlayersAlive ();
	if (playercount == 0.0f)
	{
		return G->world;
	}
	float rcount = qbi::random () * playercount;
	// reset for new count
	playercount = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->health > 0.0f)
		{
			playercount = playercount + 1.0f;
		}
		if (rcount <= playercount && !(float)((int)E (e)->flags & (int)qk::FL_NOTARGET))
		{
			return Ent (e);
		}
		e = bi::find (Ent (e), fld::classname, QS ("player")).ofs ();
	}
	return G->world;
}

// vr_mg_horde.qc:159
void MGH_monster_start_use (Ent self)
{
	QCPP_FN (MGH_monster_start_use);
	if ((float)((int)self->spawnflags & (int)qk::MGH_START_OFF) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::MGH_START_OFF);
		return;
	}
	self.set (&qfields::spawnflags, self->spawnflags + qk::MGH_START_OFF);
}

/*QUAKED info_monster_start (1 0 0) (-80 -80 0) (80 80 128) START_OFF SKIP_BLOCK_CHECK
if targeted, it will toggle between on or off, like lights
*/
// vr_mg_horde.qc:167
void info_monster_start (Ent self)
{
	QCPP_FN (info_monster_start);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	// used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::MGH_monster_start_use));
	bi::setorigin (self, self->origin);
	bi::setsize (self, glm::vec3 (-80.0f, -80.0f, 0.0f), glm::vec3 (80.0f, 80.0f, 128.0f));
}

// vr_mg_horde.qc:176
void info_monster_start_ranged (Ent self)
{
	QCPP_FN (info_monster_start_ranged);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	// used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::MGH_monster_start_use));
	bi::setorigin (self, self->origin);
	bi::setsize (self, glm::vec3 (-44.0f, -44.0f, 0.0f), glm::vec3 (44.0f, 44.0f, 128.0f));
}

// vr_mg_horde.qc:185
void info_monster_start_flying (Ent self)
{
	QCPP_FN (info_monster_start_flying);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	// used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::MGH_monster_start_use));
	bi::setorigin (self, self->origin);
	bi::setsize (self, glm::vec3 (-80.0f, -80.0f, 0.0f), glm::vec3 (80.0f, 80.0f, 128.0f));
}

// vr_mg_horde.qc:194
void info_monster_start_boss (Ent self)
{
	QCPP_FN (info_monster_start_boss);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	// used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::MGH_monster_start_use));
	bi::setorigin (self, self->origin);
	bi::setsize (self, glm::vec3 (-44.0f, -44.0f, 0.0f), glm::vec3 (44.0f, 44.0f, 128.0f));
}

// vr_mg_horde.qc:204
void info_horde_ammo (Ent self)
{
	QCPP_FN (info_horde_ammo);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::MGH_SpawnAmmo));
	self.set (&qfields::nextthink, (G->time + qk::MGH_HORDE_START_DELAY) + (qbi::random () * 3.0f));
}

// vr_mg_horde.qc:213
void info_horde_item (Ent self)
{
	QCPP_FN (info_horde_item);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::wait, 0.0f);
}

// vr_mg_horde.qc:225
void info_horde_key (Ent self)
{
	QCPP_FN (info_horde_key);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::wait, 0.0f);
}

// vr_mg_horde.qc:231
void MGH_PrecacheMonsters ()
{
	QCPP_FN (MGH_PrecacheMonsters);
	bi::precache_model (QS ("progs/knight.mdl"));
	bi::precache_model (QS ("progs/h_knight.mdl"));
	bi::precache_sound (QS ("knight/kdeath.wav"));
	bi::precache_sound (QS ("knight/khurt.wav"));
	bi::precache_sound (QS ("knight/ksight.wav"));
	bi::precache_sound (QS ("knight/sword1.wav"));
	bi::precache_sound (QS ("knight/sword2.wav"));
	bi::precache_sound (QS ("knight/idle.wav"));
	bi::precache_model (QS ("progs/hknight.mdl"));
	bi::precache_model (QS ("progs/k_spike.mdl"));
	bi::precache_model (QS ("progs/h_hellkn.mdl"));
	bi::precache_sound (QS ("hknight/attack1.wav"));
	bi::precache_sound (QS ("hknight/death1.wav"));
	bi::precache_sound (QS ("hknight/pain1.wav"));
	bi::precache_sound (QS ("hknight/sight1.wav"));
	// used by C code, so don't sound2
	bi::precache_sound (QS ("hknight/hit.wav"));
	bi::precache_sound (QS ("hknight/slash1.wav"));
	bi::precache_sound (QS ("hknight/idle.wav"));
	bi::precache_sound (QS ("hknight/grunt.wav"));
	bi::precache_sound (QS ("knight/sword1.wav"));
	bi::precache_sound (QS ("knight/sword2.wav"));
	bi::precache_model (QS ("progs/h_dog.mdl"));
	bi::precache_model (QS ("progs/dog.mdl"));
	bi::precache_sound (QS ("dog/dattack1.wav"));
	bi::precache_sound (QS ("dog/ddeath.wav"));
	bi::precache_sound (QS ("dog/dpain1.wav"));
	bi::precache_sound (QS ("dog/dsight.wav"));
	bi::precache_sound (QS ("dog/idle.wav"));
	bi::precache_model (QS ("progs/demon.mdl"));
	bi::precache_model (QS ("progs/h_demon.mdl"));
	bi::precache_sound (QS ("demon/ddeath.wav"));
	bi::precache_sound (QS ("demon/dhit2.wav"));
	bi::precache_sound (QS ("demon/djump.wav"));
	bi::precache_sound (QS ("demon/dpain1.wav"));
	bi::precache_sound (QS ("demon/idle1.wav"));
	bi::precache_sound (QS ("demon/sight2.wav"));
	bi::precache_model (QS ("progs/ogre.mdl"));
	bi::precache_model (QS ("progs/h_ogre.mdl"));
	bi::precache_model (QS ("progs/grenade.mdl"));
	bi::precache_sound (QS ("ogre/ogdrag.wav"));
	bi::precache_sound (QS ("ogre/ogdth.wav"));
	bi::precache_sound (QS ("ogre/ogidle.wav"));
	bi::precache_sound (QS ("ogre/ogidle2.wav"));
	bi::precache_sound (QS ("ogre/ogpain1.wav"));
	bi::precache_sound (QS ("ogre/ogsawatk.wav"));
	bi::precache_sound (QS ("ogre/ogwake.wav"));
	bi::precache_model (QS ("progs/soldier.mdl"));
	bi::precache_model (QS ("progs/h_guard.mdl"));
	bi::precache_model (QS ("progs/gib1.mdl"));
	bi::precache_model (QS ("progs/gib2.mdl"));
	bi::precache_model (QS ("progs/gib3.mdl"));
	bi::precache_sound (QS ("soldier/death1.wav"));
	bi::precache_sound (QS ("soldier/idle.wav"));
	bi::precache_sound (QS ("soldier/pain1.wav"));
	bi::precache_sound (QS ("soldier/pain2.wav"));
	bi::precache_sound (QS ("soldier/sattck1.wav"));
	bi::precache_sound (QS ("soldier/sight1.wav"));
	// gib death
	bi::precache_sound (QS ("player/udeath.wav"));
	bi::precache_model (QS ("progs/enforcer.mdl"));
	bi::precache_model (QS ("progs/h_mega.mdl"));
	bi::precache_model (QS ("progs/laser.mdl"));
	bi::precache_sound (QS ("enforcer/death1.wav"));
	bi::precache_sound (QS ("enforcer/enfire.wav"));
	bi::precache_sound (QS ("enforcer/enfstop.wav"));
	bi::precache_sound (QS ("enforcer/idle1.wav"));
	bi::precache_sound (QS ("enforcer/pain1.wav"));
	bi::precache_sound (QS ("enforcer/pain2.wav"));
	bi::precache_sound (QS ("enforcer/sight1.wav"));
	bi::precache_sound (QS ("enforcer/sight2.wav"));
	bi::precache_sound (QS ("enforcer/sight3.wav"));
	bi::precache_sound (QS ("enforcer/sight4.wav"));
	bi::precache_model (QS ("progs/shambler.mdl"));
	bi::precache_model (QS ("progs/s_light.mdl"));
	bi::precache_model (QS ("progs/h_shams.mdl"));
	bi::precache_model (QS ("progs/bolt.mdl"));
	bi::precache_sound (QS ("shambler/sattck1.wav"));
	bi::precache_sound (QS ("shambler/sboom.wav"));
	bi::precache_sound (QS ("shambler/sdeath.wav"));
	bi::precache_sound (QS ("shambler/shurt2.wav"));
	bi::precache_sound (QS ("shambler/sidle.wav"));
	bi::precache_sound (QS ("shambler/ssight.wav"));
	bi::precache_sound (QS ("shambler/melee1.wav"));
	bi::precache_sound (QS ("shambler/melee2.wav"));
	bi::precache_sound (QS ("shambler/smack.wav"));
	bi::precache_model (QS ("progs/shalrath.mdl"));
	bi::precache_model (QS ("progs/h_shal.mdl"));
	bi::precache_model (QS ("progs/v_spike.mdl"));
	bi::precache_sound (QS ("shalrath/attack.wav"));
	bi::precache_sound (QS ("shalrath/attack2.wav"));
	bi::precache_sound (QS ("shalrath/death.wav"));
	bi::precache_sound (QS ("shalrath/idle.wav"));
	bi::precache_sound (QS ("shalrath/pain.wav"));
	bi::precache_sound (QS ("shalrath/sight.wav"));
	bi::precache_model (QS ("progs/wizard.mdl"));
	bi::precache_model (QS ("progs/h_wizard.mdl"));
	bi::precache_model (QS ("progs/w_spike.mdl"));
	// used by c code
	bi::precache_sound (QS ("wizard/hit.wav"));
	bi::precache_sound (QS ("wizard/wattack.wav"));
	bi::precache_sound (QS ("wizard/wdeath.wav"));
	bi::precache_sound (QS ("wizard/widle1.wav"));
	bi::precache_sound (QS ("wizard/widle2.wav"));
	bi::precache_sound (QS ("wizard/wpain.wav"));
	bi::precache_sound (QS ("wizard/wsight.wav"));
	bi::precache_model (QS ("progs/zombie.mdl"));
	bi::precache_model (QS ("progs/h_zombie.mdl"));
	bi::precache_model (QS ("progs/zom_gib.mdl"));
	bi::precache_sound (QS ("zombie/z_idle.wav"));
	bi::precache_sound (QS ("zombie/z_idle1.wav"));
	bi::precache_sound (QS ("zombie/z_shot1.wav"));
	bi::precache_sound (QS ("zombie/z_gib.wav"));
	bi::precache_sound (QS ("zombie/z_pain.wav"));
	bi::precache_sound (QS ("zombie/z_pain1.wav"));
	bi::precache_sound (QS ("zombie/z_fall.wav"));
	bi::precache_sound (QS ("zombie/z_miss.wav"));
	bi::precache_sound (QS ("zombie/z_hit.wav"));
	bi::precache_sound (QS ("zombie/idle_w2.wav"));
	bi::precache_model (QS ("maps/b_shell1.bsp"));
	bi::precache_model (QS ("maps/b_shell0.bsp"));
	bi::precache_model (QS ("maps/b_nail1.bsp"));
	bi::precache_model (QS ("maps/b_nail0.bsp"));
	bi::precache_model (QS ("maps/b_rock1.bsp"));
	bi::precache_model (QS ("maps/b_rock0.bsp"));
	bi::precache_model (QS ("maps/b_batt1.bsp"));
	bi::precache_model (QS ("maps/b_batt0.bsp"));
	// rotten health
	bi::precache_model (QS ("maps/b_bh10.bsp"));
	bi::precache_sound (QS ("items/r_item1.wav"));
	// regular health
	bi::precache_model (QS ("maps/b_bh25.bsp"));
	bi::precache_sound (QS ("items/health1.wav"));
	// regular armor
	bi::precache_model (QS ("progs/armor.mdl"));
	bi::precache_model (QS ("progs/quaddama.mdl"));
	bi::precache_sound (QS ("items/damage.wav"));
	bi::precache_sound (QS ("items/damage2.wav"));
	bi::precache_sound (QS ("items/damage3.wav"));
	bi::precache_model (QS ("progs/invulner.mdl"));
	bi::precache_sound (QS ("items/protect.wav"));
	bi::precache_sound (QS ("items/protect2.wav"));
	bi::precache_sound (QS ("items/protect3.wav"));
	bi::precache_sound (QS ("horde/nyom.wav"));
	if (E (G->world)->worldtype == 0.0f || E (G->world)->worldtype == 3.0f)
	{
		bi::precache_sound (QS ("misc/medkey.wav"));
		// gold key
		bi::precache_model (QS ("progs/w_g_key.mdl"));
		// silver key
		bi::precache_model (QS ("progs/w_s_key.mdl"));
	}
	if (E (G->world)->worldtype == 1.0f)
	{
		bi::precache_sound (QS ("misc/runekey.wav"));
		bi::precache_model (QS ("progs/m_g_key.mdl"));
		bi::precache_model (QS ("progs/m_s_key.mdl"));
	}
	if (E (G->world)->worldtype == 2.0f)
	{
		bi::precache_sound (QS ("misc/basekey.wav"));
		bi::precache_model (QS ("progs/b_g_key.mdl"));
		bi::precache_model (QS ("progs/b_s_key.mdl"));
	}
}

// vr_mg_horde.qc:448
Ent MGH_SpawnMonster (Str class_, glm::vec3 org, glm::vec3 v0)
{
	QCPP_FN (MGH_SpawnMonster);
	int manager = G->self.ofs ();
	int monster = bi::spawn ().ofs ();
	G->self = Ent (monster);
	Ent (monster).set (&qfields::angles, v0);
	bi::setorigin (Ent (monster), org + glm::vec3 (0.0f, 0.0f, 32.0f));
	// (the wave kinds' table, vr_arena.qc: id's monsters' spawns)
	float k = qc::VR_WaveKind_ByName (class_);
	if (k < 0.0f)
	{
		bi::remove (Ent (monster));
		G->self = Ent (manager);
		return G->world;
	}
	// monster.classname = VR_WAVE_KINDS[k].classname;
	Ent (monster).set (&qfields::classname, game::Str (I (g::VR_WAVE_KINDS_ + game::arrayIndex ((k * 4.0f) + 1.0f, 60))));
	// void() kindSpawn = VR_WAVE_KINDS[k].spawn;
	int kindSpawn = I (g::VR_WAVE_KINDS_ + game::arrayIndex ((k * 4.0f) + 2.0f, 60));
	QCALLD (kindSpawn);
	// monster.MGH_category = MGH_CATEGORY_MONSTER;
	Ent (monster).set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
	Ent (monster).set (&qfields::MGH_start, E (monster)->think);
	Ent (monster).set (&qfields::think, game::Fn (fnum::MGH_MonsterStart));
	Ent (monster).set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (monster).set (&qfields::owner, Ent (manager));
	if (QCPP_SEQ (class_, QS ("zombie")))
	{
		G->total_monsters = G->total_monsters + -1.0f;
	}
	G->self = Ent (manager);
	return Ent (monster);
}

// vr_mg_horde.qc:463
void MGH_MonsterStart ()
{
	QCPP_FN (MGH_MonsterStart);
	QCALLD (E (G->self)->MGH_start);
	int t90 = qc::MGH_HordeFindTarget ().ofs ();
	game::self ().set (&qfields::enemy, Ent (t90));
	if (E (G->self)->enemy)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::FoundTarget));
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// vr_mg_horde.qc:470
void MGH_horde_ammo_touch ()
{
	QCPP_FN (MGH_horde_ammo_touch);
	float t2 = F (77502); // (read before written on a path: the VM's slot)
	float t3 = F (77503); // (read before written on a path: the VM's slot)
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	// QVR: Melee Only, no rounds (vr_run_meleeonly.qc)
	if (qc::VR_Run_RefusesEnt (G->self) != 0.0f)
	{
		return;
	}
	// shotgun
	int t1 = QI (E (G->self)->weapon == 1.0f);
	if (t1)
	{
		t2 = E (G->other)->ammo_shells;
		t2 = t2 >= qc::VR_MaxAmmo (G->other, qk::AID_SHELLS);
	}
	t1 = QI (QF (t1) && t2);
	if (!t1)
	{
		// nailgun
		t2 = E (G->self)->weapon == 2.0f;
		if (QI (t2))
		{
			t3 = E (G->other)->ammo_nails;
			t3 = t3 >= qc::VR_MaxAmmo (G->other, qk::AID_NAILS);
		}
		t2 = t2 && t3;
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		// rockets
		t2 = E (G->self)->weapon == 3.0f;
		if (QI (t2))
		{
			t3 = E (G->other)->ammo_rockets;
			t3 = t3 >= qc::VR_MaxAmmo (G->other, qk::AID_ROCKETS);
		}
		t2 = t2 && t3;
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		// cells
		t2 = E (G->self)->weapon == 4.0f;
		if (QI (t2))
		{
			t3 = E (G->other)->ammo_cells;
			t3 = t3 >= qc::VR_MaxAmmo (G->other, qk::AID_CELLS);
		}
		t2 = t2 && t3;
	}
	if (QF (t1) || t2)
	{
		return;
	}
	qc::sprint (G->other, QS ("You got "));
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, QS ("\n"));
	qc::sound (G->other, qk::CHAN_ITEM, QS ("weapons/lock4.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	int t0 = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && t0)
	{
		// only give ammo to living players
		if (E (t0)->health > 0.0f)
		{
			// shotgun
			switch (qcpp_case (E (G->self)->weapon))
			{
				case 1:
					Ent (t0).set (&qfields::ammo_shells, E (t0)->ammo_shells + E (G->self)->aflag);
					// spikes
					break;
				case 2:
					Ent (t0).set (&qfields::ammo_nails, E (t0)->ammo_nails + E (G->self)->aflag);
					// rockets
					break;
				case 3:
					Ent (t0).set (&qfields::ammo_rockets, E (t0)->ammo_rockets + E (G->self)->aflag);
					// cells
					break;
				case 4:
					Ent (t0).set (&qfields::ammo_cells, E (t0)->ammo_cells + E (G->self)->aflag);
					break;
			}
			int t = G->other.ofs ();
			G->other = Ent (t0);
			qc::bound_other_ammo ();
			G->other = Ent (t);
			t = G->self.ofs ();
			G->self = Ent (t0);
			qc::W_SetCurrentAmmo (game::self ());
			G->self = Ent (t);
		}
		t0 = bi::find (Ent (t0), fld::classname, QS ("player")).ofs ();
	}
	game::self ().set (&qfields::model, G->string_null);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	Ent (E (G->self)->MGH_pickup_spawn).set (&qfields::think, game::Fn (fnum::MGH_SpawnAmmo));
	Ent (E (G->self)->MGH_pickup_spawn).set (&qfields::nextthink, G->time + qk::MGH_HORDE_AMMO_RESPAWN_DELAY);
	qc::VR_Carry_Forget (G->self);
	bi::remove (G->self);
}

// vr_mg_horde.qc:537
void MGH_horde_health_touch (Ent self)
{
	QCPP_FN (MGH_horde_health_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	if (!QI (qc::T_Heal (G->other, self->healamount, 0.0f)))
	{
		return;
	}
	bi::sprintf (QS ("You got %g health\n"), self->healamount);
	qc::sprint (G->other, Str (QI (F (OFS_RETURN))));
	qc::sound (G->other, qk::CHAN_ITEM, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	self.set (&qfields::model, G->string_null);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self->MGH_pickup_spawn.set (&qfields::wait, 0.0f);
	qc::VR_Carry_Forget (self);
	bi::remove (self);
}

// vr_mg_horde.qc:557
void MGH_horde_armor_touch (Ent self)
{
	QCPP_FN (MGH_horde_armor_touch);
	float type = 0.0f;
	float value = 0.0f;
	float bit = 0.0f;
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	if (QCPP_SEQ (self->classname, QS ("item_armor1")))
	{
		type = 0.300000012f;
		value = 100.0f;
		bit = qk::IT_ARMOR1;
	}
	if (QCPP_SEQ (self->classname, QS ("item_armor2")))
	{
		type = 0.600000024f;
		value = 150.0f;
		bit = qk::IT_ARMOR2;
	}
	if (QCPP_SEQ (self->classname, QS ("item_armorInv")))
	{
		type = 0.800000012f;
		value = 200.0f;
		bit = qk::IT_ARMOR3;
	}
	if ((E (G->other)->armortype * E (G->other)->armorvalue) >= (type * value))
	{
		return;
	}
	G->other.set (&qfields::armortype, type);
	G->other.set (&qfields::armorvalue, value);
	// VR_ItemUtil_EntDelItem(other, IID_ARMOR1); VR_ItemUtil_EntDelItem(other, IID_ARMOR2); VR_ItemUtil_EntDelItem(other, IID_ARMOR3); VR_ItemUtil_EntAddItem(other, b
	qc::VR_ItemUtil_EntDelItem (G->other, qk::IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem (G->other, qk::IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem (G->other, qk::IID_ARMOR3);
	qc::VR_ItemUtil_EntAddItem (G->other, bit == 8192.0f ? 1.0f : (bit == 16384.0f ? qk::IID_ARMOR2 : qk::IID_ARMOR3));
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::model, G->string_null);
	qc::sprint (G->other, QS ("You got armor\n"));
	qc::sound (G->other, qk::CHAN_ITEM, QS ("items/armor1.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	self->MGH_pickup_spawn.set (&qfields::wait, 0.0f);
	qc::VR_Carry_Forget (self);
	bi::remove (self);
}

// vr_mg_horde.qc:601
void MGH_horde_print_keys ()
{
	QCPP_FN (MGH_horde_print_keys);
	game::dprint (G->MGH_keys_silver, QS (" silver keys : "), G->MGH_keys_gold, QS (" gold keys\n"));
}

// vr_mg_horde.qc:609
void MGH_horde_set_keys (Ent p0)
{
	QCPP_FN (MGH_horde_set_keys);
	float t0 = p0.bits ();
	qc::VR_ItemUtil_EntDelItem (Ent (QI (t0)), qk::IID_KEY1);
	qc::VR_ItemUtil_EntDelItem (Ent (QI (t0)), qk::IID_KEY2);
	if (G->MGH_keys_silver > 0.0f)
	{
		qc::VR_ItemUtil_EntAddItem (Ent (QI (t0)), qk::IID_KEY1);
	}
	if (G->MGH_keys_gold > 0.0f)
	{
		qc::VR_ItemUtil_EntAddItem (Ent (QI (t0)), qk::IID_KEY2);
	}
}

// vr_mg_horde.qc:623
void MGH_horde_key_set_all (float key_item, float xGive)
{
	QCPP_FN (MGH_horde_key_set_all);
	int t0 = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && t0)
	{
		if (xGive != 0.0f)
		{
			qc::VR_ItemUtil_EntAddItem (Ent (t0), key_item == qk::IT_KEY1 ? qk::IID_KEY1 : qk::IID_KEY2);
		}
		else
		{
			qc::VR_ItemUtil_EntDelItem (Ent (t0), key_item == qk::IT_KEY1 ? qk::IID_KEY1 : qk::IID_KEY2);
		}
		t0 = bi::find (Ent (t0), fld::classname, QS ("player")).ofs ();
	}
	qc::MGH_horde_print_keys ();
}

// vr_mg_horde.qc:639
void MGH_horde_key_give_all (float key_item)
{
	QCPP_FN (MGH_horde_key_give_all);
	qc::MGH_horde_key_set_all (key_item, 1.0f);
}

// vr_mg_horde.qc:640
void MGH_horde_key_remove_all (float key_item)
{
	QCPP_FN (MGH_horde_key_remove_all);
	qc::MGH_horde_key_set_all (key_item, 0.0f);
}

// vr_mg_horde.qc:643
void MGH_horde_key_give (float key_item)
{
	QCPP_FN (MGH_horde_key_give);
	if ((float)((int)key_item & (int)qk::IT_KEY1) != 0.0f)
	{
		G->MGH_keys_silver = G->MGH_keys_silver + 1.0f;
		if (G->MGH_keys_silver == 1.0f)
		{
			qc::MGH_horde_key_give_all (qk::IT_KEY1);
		}
	}
	else if ((float)((int)key_item & (int)qk::IT_KEY2) != 0.0f)
	{
		G->MGH_keys_gold = G->MGH_keys_gold + 1.0f;
		if (G->MGH_keys_gold == 1.0f)
		{
			qc::MGH_horde_key_give_all (qk::IT_KEY2);
		}
	}
	qc::MGH_horde_print_keys ();
}

// vr_mg_horde.qc:660
void MGH_horde_key_spend (float key_item)
{
	QCPP_FN (MGH_horde_key_spend);
	if ((float)((int)key_item & (int)qk::IT_KEY1) != 0.0f)
	{
		if (G->MGH_keys_silver <= 0.0f)
		{
			return;
		}
		G->MGH_keys_silver = G->MGH_keys_silver + -1.0f;
		if (G->MGH_keys_silver == 0.0f)
		{
			qc::MGH_horde_key_remove_all (qk::IT_KEY1);
		}
	}
	else if ((float)((int)key_item & (int)qk::IT_KEY2) != 0.0f)
	{
		if (G->MGH_keys_gold <= 0.0f)
		{
			return;
		}
		G->MGH_keys_gold = G->MGH_keys_gold + -1.0f;
		if (G->MGH_keys_gold == 0.0f)
		{
			qc::MGH_horde_key_remove_all (qk::IT_KEY2);
		}
	}
	qc::MGH_horde_print_keys ();
}

// vr_mg_horde.qc:677
void MGH_horde_key_touch (Ent self)
{
	QCPP_FN (MGH_horde_key_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	qc::sprint (G->other, QS ("You got "));
	qc::sprint (G->other, self->netname);
	qc::sprint (G->other, QS ("\n"));
	qc::sound (G->other, qk::CHAN_ITEM, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	qc::MGH_horde_key_give (self->items);
	if (G->MGH_key_spawned != 0.0f)
	{
		bi::dprint (QS ("key triggers next wave\n"));
		G->MGH_horde_ent.set (&qfields::wait, 1.0f);
		G->MGH_horde_ent.set (&qfields::think, game::Fn (fnum::MGH_Countdown));
		G->MGH_horde_ent.set (&qfields::nextthink, G->time);
	}
	else
	{
		bi::dprint (QS ("key shouldn't trigger next wave!\n"));
	}
	qc::VR_Carry_Forget (self);
	bi::remove (self);
}

// vr_mg_horde.qc:716
void MGH_SpawnAmmo ()
{
	QCPP_FN (MGH_SpawnAmmo);
	const Ent self = game::self ();
	glm::vec3 pos = self->origin;
	int item = bi::spawn ().ofs ();
	float is_big = (qbi::random () * 4.0f) <= 1.0f;
	if (is_big != 0.0f)
	{
		pos = pos - glm::vec3 (16.0f, 16.0f, 0.0f);
	}
	else
	{
		pos = pos - glm::vec3 (12.0f, 12.0f, 0.0f);
	}
	float r = qbi::random () * 20.0f;
	// shells
	if (r <= 7.0f)
	{
		Ent (item).set (&qfields::classname, QS ("item_shells"));
		if (is_big != 0.0f)
		{
			bi::setmodel (Ent (item), QS ("maps/b_shell1.bsp"));
			Ent (item).set (&qfields::aflag, 40.0f);
		}
		else
		{
			bi::setmodel (Ent (item), QS ("maps/b_shell0.bsp"));
			Ent (item).set (&qfields::aflag, 20.0f);
		}
		Ent (item).set (&qfields::weapon, 1.0f);
		Ent (item).set (&qfields::netname, QS ("$qc_shells"));
		// spikes
	}
	else if (r <= 14.0f)
	{
		Ent (item).set (&qfields::classname, QS ("item_spikes"));
		if (is_big != 0.0f)
		{
			bi::setmodel (Ent (item), QS ("maps/b_nail1.bsp"));
			Ent (item).set (&qfields::aflag, 50.0f);
		}
		else
		{
			bi::setmodel (Ent (item), QS ("maps/b_nail0.bsp"));
			Ent (item).set (&qfields::aflag, 25.0f);
		}
		Ent (item).set (&qfields::weapon, 2.0f);
		Ent (item).set (&qfields::netname, QS ("$qc_nails"));
		// rockets
	}
	else if (r <= 17.0f)
	{
		Ent (item).set (&qfields::classname, QS ("item_rockets"));
		if (is_big != 0.0f)
		{
			bi::setmodel (Ent (item), QS ("maps/b_rock1.bsp"));
			Ent (item).set (&qfields::aflag, 10.0f);
		}
		else
		{
			bi::setmodel (Ent (item), QS ("maps/b_rock0.bsp"));
			Ent (item).set (&qfields::aflag, 5.0f);
		}
		Ent (item).set (&qfields::weapon, 3.0f);
		Ent (item).set (&qfields::netname, QS ("$qc_rockets"));
		// cells
	}
	else
	{
		Ent (item).set (&qfields::classname, QS ("item_cells"));
		if (is_big != 0.0f)
		{
			bi::setmodel (Ent (item), QS ("maps/b_batt1.bsp"));
			Ent (item).set (&qfields::aflag, 12.0f);
		}
		else
		{
			bi::setmodel (Ent (item), QS ("maps/b_batt0.bsp"));
			Ent (item).set (&qfields::aflag, 6.0f);
		}
		Ent (item).set (&qfields::weapon, 4.0f);
		Ent (item).set (&qfields::netname, QS ("$qc_cells"));
	}
	bi::setorigin (Ent (item), pos + glm::vec3 (0.0f, 0.0f, 1.0f));
	bi::setsize (Ent (item), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
	Ent (item).set (&qfields::MGH_pickup_spawn, G->self);
	self.set (&qfields::wait, 1.0f);
	Ent (item).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (item).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (item).set (&qfields::flags, qk::FL_ITEM);
	Ent (item).set (&qfields::touch, game::Fn (fnum::MGH_horde_ammo_touch));
	qc::MGH_PlacePickup (Ent (item), 1.0f);
	// added aug30
	qc::MGH_SilentFog (pos + glm::vec3 (0.0f, 0.0f, 8.0f));
}

// vr_mg_horde.qc:820
void MGH_SpawnItem ()
{
	QCPP_FN (MGH_SpawnItem);
	const Ent self = game::self ();
	float ternary;
	int item = bi::spawn ().ofs ();
	// set to origin, then offset as needed
	glm::vec3 pos = self->origin;
	float r = qbi::random () * 6.0f;
	// rotten health
	if (r < 3.0f)
	{
		Ent (item).set (&qfields::classname, QS ("item_health"));
		Ent (item).set (&qfields::touch, game::Fn (fnum::MGH_horde_health_touch));
		bi::setmodel (Ent (item), QS ("maps/b_bh10.bsp"));
		Ent (item).set (&qfields::noise, QS ("items/r_item1.wav"));
		Ent (item).set (&qfields::healamount, 15.0f);
		Ent (item).set (&qfields::healtype, 0.0f);
		bi::setsize (Ent (item), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
	}
	// regular health
	if (r < 5.0f)
	{
		Ent (item).set (&qfields::classname, QS ("item_health"));
		Ent (item).set (&qfields::touch, game::Fn (fnum::MGH_horde_health_touch));
		bi::setmodel (Ent (item), QS ("maps/b_bh25.bsp"));
		Ent (item).set (&qfields::noise, QS ("items/health1.wav"));
		Ent (item).set (&qfields::healamount, 25.0f);
		Ent (item).set (&qfields::healtype, 1.0f);
		bi::setsize (Ent (item), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
		pos = pos - glm::vec3 (16.0f, 16.0f, 0.0f);
		// armor
	}
	else
	{
		Ent (item).set (&qfields::classname, QS ("item_armor1"));
		Ent (item).set (&qfields::touch, game::Fn (fnum::MGH_horde_armor_touch));
		Ent (item).set (&qfields::armortype, 0.300000012f);
		Ent (item).set (&qfields::armorvalue, 100.0f);
		bi::setmodel (Ent (item), QS ("progs/armor.mdl"));
		Ent (item).set (&qfields::skin, 0.0f);
		bi::setsize (Ent (item), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	}
	bi::setorigin (Ent (item), pos + glm::vec3 (0.0f, 0.0f, 1.0f));
	Ent (item).set (&qfields::MGH_pickup_spawn, G->self);
	self.set (&qfields::wait, 1.0f);
	Ent (item).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (item).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (item).set (&qfields::flags, qk::FL_ITEM);
	qc::MGH_SilentFog (pos + glm::vec3 (0.0f, 0.0f, 8.0f));
	if (QCPP_SEQ (E (item)->classname, QS ("item_health")))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 3.0f;
	}
	qc::MGH_PlacePickup (Ent (item), ternary);
}

// vr_mg_horde.qc:878
void MGH_SpawnKey (float is_gold)
{
	QCPP_FN (MGH_SpawnKey);
	const Ent self = game::self ();
	float ternary;
	int item = bi::spawn ().ofs ();
	if (is_gold != 0.0f)
	{
		Ent (item).set (&qfields::items, qk::IT_KEY2);
		if (E (G->world)->worldtype == 1.0f)
		{
			Ent (item).set (&qfields::netname, QS ("$qc_gold_runekey"));
			Ent (item).set (&qfields::noise, QS ("misc/runekey.wav"));
			bi::setmodel (Ent (item), QS ("progs/m_g_key.mdl"));
			qc::MGH_CenterprintAll (QS ("$qc_horde_gold_runekey_appears"));
		}
		else if (E (G->world)->worldtype == 2.0f)
		{
			Ent (item).set (&qfields::netname, QS ("$qc_gold_keycard"));
			Ent (item).set (&qfields::noise, QS ("misc/basekey.wav"));
			bi::setmodel (Ent (item), QS ("progs/b_g_key.mdl"));
			qc::MGH_CenterprintAll (QS ("$qc_horde_gold_keycard_appears"));
			// assume medieval
		}
		else
		{
			Ent (item).set (&qfields::netname, QS ("$qc_gold_key"));
			Ent (item).set (&qfields::noise, QS ("misc/medkey.wav"));
			bi::setmodel (Ent (item), QS ("progs/w_g_key.mdl"));
			qc::MGH_CenterprintAll (QS ("$qc_horde_gold_key_appears"));
		}
	}
	else
	{
		Ent (item).set (&qfields::items, qk::IT_KEY1);
		if (E (G->world)->worldtype == 1.0f)
		{
			Ent (item).set (&qfields::netname, QS ("$qc_silver_runekey"));
			Ent (item).set (&qfields::noise, QS ("misc/runekey.wav"));
			bi::setmodel (Ent (item), QS ("progs/m_s_key.mdl"));
			qc::MGH_CenterprintAll (QS ("$qc_horde_silver_runekey_appears"));
		}
		else if (E (G->world)->worldtype == 2.0f)
		{
			Ent (item).set (&qfields::netname, QS ("$qc_silver_keycard"));
			Ent (item).set (&qfields::noise, QS ("misc/basekey.wav"));
			bi::setmodel (Ent (item), QS ("progs/b_s_key.mdl"));
			qc::MGH_CenterprintAll (QS ("$qc_horde_silver_keycard_appears"));
			// assume medieval
		}
		else
		{
			Ent (item).set (&qfields::netname, QS ("$qc_silver_key"));
			Ent (item).set (&qfields::noise, QS ("misc/medkey.wav"));
			bi::setmodel (Ent (item), QS ("progs/w_s_key.mdl"));
			qc::MGH_CenterprintAll (QS ("$qc_horde_silver_key_appears"));
		}
	}
	bi::setsize (Ent (item), glm::vec3 (-16.0f, -16.0f, -25.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	Ent (item).set (&qfields::touch, game::Fn (fnum::MGH_horde_key_touch));
	if (is_gold != 0.0f)
	{
		ternary = qk::IID_KEY2;
	}
	else
	{
		ternary = qk::IID_KEY1;
	}
	Ent (item).set (&qfields::vr_itemId, ternary);
	// when used, retrigger the horde manager
	Ent (item).set (&qfields::target, QS ("horde_manager"));
	// make extra wide
	Ent (item).set (&qfields::flags, qk::FL_ITEM);
	Ent (item).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (item).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::setorigin (Ent (item), self->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
	Ent (item).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 255.0f));
	if (E (G->world)->worldtype != 1.0f)
	{
		Ent (item).set (&qfields::effects, qk::EF_BRIGHTLIGHT);
	}
	qc::spawn_tfog (E (item)->origin);
	G->MGH_key_spawned = 1.0f;
	qc::MGH_PlacePickup (Ent (item), 4.0f);
}

// vr_mg_horde.qc:960
void MGH_SpawnGoldKey ()
{
	QCPP_FN (MGH_SpawnGoldKey);
	qc::MGH_SpawnKey (1.0f);
}

// vr_mg_horde.qc:965
void MGH_SpawnSilverKey ()
{
	QCPP_FN (MGH_SpawnSilverKey);
	qc::MGH_SpawnKey (0.0f);
}

// vr_mg_horde.qc:976
void MGH_GetKey (Ent self)
{
	QCPP_FN (MGH_GetKey);
	int t, l;
	t = bi::find (G->world, fld::classname, QS ("info_horde_key")).ofs ();
	// save ref for later
	l = t;
	if (t == G->world.ofs ())
	{
		bi::dprint (QS ("ERROR: No info_horde_key!\n"));
		self.set (&qfields::think, game::Fn (fnum::MGH_Countdown));
		self.set (&qfields::nextthink, G->time + 4.0f);
		return;
	}
	for (;;)
	{
		frame.loop ();
		if (!(t != G->world.ofs ()))
			break;
		// looking for MGH_KEY_FIRST
		if (self->wave <= 3.0f)
		{
			if (!((float)((int)E (t)->spawnflags & (int)qk::MGH_KEY_FIRST) != 0.0f))
				goto s153306;
			Ent (t).set (&qfields::think, game::Fn (fnum::MGH_SpawnSilverKey));
			Ent (t).set (&qfields::nextthink, G->time);
			return;
		}
		// looking for MGH_KEY_SECOND
		if (self->wave <= 6.0f)
		{
			if (!((float)((int)E (t)->spawnflags & (int)qk::MGH_KEY_SECOND) != 0.0f))
				goto s153306;
			Ent (t).set (&qfields::think, game::Fn (fnum::MGH_SpawnSilverKey));
			Ent (t).set (&qfields::nextthink, G->time);
			return;
		}
		// looking for MGH_KEY_THIRD
		if (self->wave <= 9.0f)
		{
			if (!((float)((int)E (t)->spawnflags & (int)qk::MGH_KEY_THIRD) != 0.0f))
				goto s153306;
			Ent (t).set (&qfields::think, game::Fn (fnum::MGH_SpawnGoldKey));
			Ent (t).set (&qfields::nextthink, G->time);
			return;
		}
		if ((float)((int)E (t)->spawnflags & (int)qk::MGH_KEY_FOURTH_PLUS) != 0.0f)
		{
			Ent (t).set (&qfields::think, game::Fn (fnum::MGH_SpawnSilverKey));
			Ent (t).set (&qfields::nextthink, G->time);
			return;
		}
	s153306:
		t = bi::find (Ent (t), fld::classname, QS ("info_horde_key")).ofs ();
	}
	game::dprint (QS ("didn't find key with matching spawnflag. Return last: "), E (l)->classname);
	if (self->wave == 9.0f)
	{
		Ent (l).set (&qfields::think, game::Fn (fnum::MGH_SpawnGoldKey));
	}
	else
	{
		Ent (l).set (&qfields::think, game::Fn (fnum::MGH_SpawnSilverKey));
	}
	Ent (l).set (&qfields::nextthink, G->time);
}

// vr_mg_horde.qc:1098
void MGH_SpawnSquad2 (Str name, glm::vec3 org, glm::vec3 v0)
{
	QCPP_FN (MGH_SpawnSquad2);
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	glm::vec3 v1;
	if (QCPP_SEQ (name, QS ("double demon")))
	{
		if ((G->skill >= 3.0f) && (qbi::random () > 0.800000012f))
		{
			qc::MGH_SpawnMonster (QS ("shambler"), org + glm::vec3 (40.0f, 40.0f, 0.0f), v0);
			qc::MGH_SpawnMonster (QS ("shambler"), org + glm::vec3 (-40.0f, -40.0f, 0.0f), v0);
		}
		else if (G->skill >= 1.0f)
		{
			qc::MGH_SpawnMonster (QS ("demon"), org + glm::vec3 (40.0f, 40.0f, 0.0f), v0);
			qc::MGH_SpawnMonster (QS ("demon"), org + glm::vec3 (-40.0f, -40.0f, 0.0f), v0);
		}
		else
		{
			qc::MGH_SpawnMonster (QS ("demon"), org, v0);
		}
	}
	else
	{
		float found = 0.0f;
		// for (float i = 0; i < MGH_SQUADS_N; i++)
		float i = 0.0f;
		while (frame.turn () && (i < 30.0f))
		{
			// if (MGH_SQUADS[i].squad == name)
			if (QCPP_SEQ (I (g::MGH_SQUADS_ + game::arrayIndex (i * 6.0f, 180)), name))
			{
				found = 1.0f;
				// float skills = MGH_SQUADS[i].skills;
				float skills = F (g::MGH_SQUADS_ + game::arrayIndex ((i * 6.0f) + 1.0f, 180));
				float t0 = !skills;
				if (!QI (t0))
				{
					t1 = (skills > 0.0f) == (G->skill > 0.0f);
				}
				if (t0 || t1)
				{
					// MGH_SpawnMonster(MGH_SQUADS[i].monster, org + MGH_SQUADS[i].at, temp_angles);
					int t90 = I (g::MGH_SQUADS_ + game::arrayIndex ((i * 6.0f) + 2.0f, 180));
					t0 = (i * 6.0f) + 3.0f;
					t1 = QF (t90);
					v1.x = F (g::MGH_SQUADS_ + game::arrayIndex (t0, 180));
					v1.y = F (g::MGH_SQUADS_ + game::arrayIndex (t0 + 1.0f, 180));
					v1.z = F (g::MGH_SQUADS_ + game::arrayIndex (t0 + 2.0f, 180));
					qc::MGH_SpawnMonster (Str (QI (t1)), org + v1, v0);
				}
			}
			i = i + 1.0f;
		}
		if (!QI (found))
		{
			bi::dprint (QS ("ERROR: unrecognized squad name!\n"));
		}
	}
	qc::spawn_tfog (org);
}

// vr_mg_horde.qc:1183
float MGH_WaveRow (float xArmy, float xCat, float xRoll)
{
	QCPP_FN (MGH_WaveRow);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float first = -1.0f;
	float last = -1.0f;
	// for (i = 0; i < MGH_WAVES_N; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 16.0f))
	{
		// if (MGH_WAVES[i].army == xArmy && MGH_WAVES[i].cat == xCat)
		float t0 = F (g::MGH_WAVES_ + game::arrayIndex (i * 5.0f, 80)) == xArmy;
		if (QI (t0))
		{
			t1 = F (g::MGH_WAVES_ + game::arrayIndex ((i * 5.0f) + 1.0f, 80)) == xCat;
		}
		if (t0 && t1)
		{
			if (first < 0.0f)
			{
				first = i;
			}
			last = i;
		}
		i = i + 1.0f;
	}
	// float r = xRoll * MGH_WAVES[last].below;
	float r = xRoll * F (g::MGH_WAVES_ + game::arrayIndex ((last * 5.0f) + 2.0f, 80));
	i = first;
	while (frame.turn () && (i < last))
	{
		// if (r < MGH_WAVES[i].below)
		if (r < F (g::MGH_WAVES_ + game::arrayIndex ((i * 5.0f) + 2.0f, 80)))
		{
			return i;
		}
		i = i + 1.0f;
	}
	return last;
}

// vr_mg_horde.qc:1204
Ent MGH_HordeFindSpawnpoint (float squad_type)
{
	QCPP_FN (MGH_HordeFindSpawnpoint);
	float t3 = F (80529); // (read before written on a path: the VM's slot)
	float t2;
	int squad_class;
	float spawnpoint = 0.0f;
	float loopcount = 0.0f;
	if (squad_type == qk::MGH_HORDE_SQUAD_TYPE_BOSS)
	{
		squad_class = QS ("info_monster_start_boss").id ();
	}
	else if (squad_type == qk::MGH_HORDE_SQUAD_TYPE_FLYING)
	{
		squad_class = QS ("info_monster_start_flying").id ();
	}
	else if (squad_type == qk::MGH_HORDE_SQUAD_TYPE_RANGED)
	{
		squad_class = QS ("info_monster_start_ranged").id ();
	}
	else
	{
		squad_class = QS ("info_monster_start").id ();
	}
	float t0 = 0.0f;
	float t1 = 0.0f;
	int t = bi::find (G->world, fld::classname, Str (squad_class)).ofs ();
	while (frame.turn () && t)
	{
		t0 = t0 + 1.0f;
		t2 = G->time > E (t)->wait;
		if (QI (t2))
		{
			t3 = !(float)((int)E (t)->spawnflags & (int)qk::MGH_START_OFF);
		}
		t2 = t2 && t3;
		if (QI (t2))
		{
			t3 = !qc::MGH_CheckBlockedSpawn (Ent (t));
		}
		if (t2 && t3)
		{
			t1 = t1 + 1.0f;
		}
		t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
	}
	if (t1 <= 0.0f)
	{
		if (squad_type == qk::MGH_HORDE_SQUAD_TYPE_NORMAL)
		{
			bi::dprint (QS ("HordeFindSpawnPoint: FOUND 0 Valid spawns\n"));
			// already on fallback option, oops
			return G->world;
		}
		squad_type = qk::MGH_HORDE_SQUAD_TYPE_NORMAL;
		squad_class = QS ("info_monster_start").id ();
		t = G->world.ofs ();
		loopcount = 1.0f;
	}
	if (loopcount != 0.0f)
	{
		t0 = 0.0f;
		t1 = 0.0f;
		t = bi::find (G->world, fld::classname, Str (squad_class)).ofs ();
		while (frame.turn () && t)
		{
			t0 = t0 + 1.0f;
			t2 = G->time > E (t)->wait;
			if (QI (t2))
			{
				t3 = !(float)((int)E (t)->spawnflags & (int)qk::MGH_START_OFF);
			}
			t2 = t2 && t3;
			if (QI (t2))
			{
				t3 = !qc::MGH_CheckBlockedSpawn (Ent (t));
			}
			if (t2 && t3)
			{
				t1 = t1 + 1.0f;
			}
			t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
		}
	}
	if (t1 <= 0.0f)
	{
		bi::dprint (QS ("HordeFindSpawnPoint: FOUND 0 Valid spawns after recheck\n"));
		// already on fallback option, oops
		return G->world;
	}
	loopcount = 0.0f;
	float randomspawn = t0 * qbi::random ();
	bi::dprint (QS ("randomspawn: "));
	bi::dprint (bi::ftos (randomspawn));
	bi::dprint (QS (" | whole count: "));
	bi::dprint (bi::ftos (t0));
	bi::dprint (QS (" | valid count: "));
	bi::dprint (bi::ftos (t1));
	bi::dprint (QS ("\n"));
	t = bi::find (G->world, fld::classname, Str (squad_class)).ofs ();
	while (frame.turn () && t)
	{
		spawnpoint = spawnpoint + 1.0f;
		if (spawnpoint >= randomspawn)
		{
			t2 = !(float)((int)E (t)->spawnflags & (int)qk::MGH_START_OFF);
			if (QI (t2))
			{
				t3 = G->time > E (t)->wait;
			}
			t2 = t2 && t3;
			if (QI (t2))
			{
				t3 = !qc::MGH_CheckBlockedSpawn (Ent (t));
			}
			if (t2 && t3)
			{
				bi::dprint (QS ("picked spawnpoint: "));
				bi::dprint (bi::ftos (spawnpoint));
				bi::dprint (QS ("\n"));
				return Ent (t);
			}
		}
		t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
		if (t)
			continue;
		if (loopcount != 0.0f)
		{
			bi::dprint (QS ("something has gone horribly wrong!\n"));
			continue;
		}
		loopcount = 1.0f;
		t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
		spawnpoint = 0.0f;
		// allow any valid spawn
		randomspawn = 0.0f;
	}
	return G->world;
}

// vr_mg_horde.qc:1323
void MGH_SpawnWave2 ()
{
	QCPP_FN (MGH_SpawnWave2);
	float squad_type = 0.0f;
	// specific squad name
	int squad_name = QS ("").id ();
	float squad_cat = 0.0f;
	if (E (G->self)->fodder > 0.0f)
	{
		squad_cat = qk::MGH_HORDE_SQUAD_CAT_FODDER;
	}
	else if (E (G->self)->elites > 0.0f)
	{
		squad_cat = qk::MGH_HORDE_SQUAD_CAT_ELITE;
	}
	else if (E (G->self)->bosses > 0.0f)
	{
		squad_cat = qk::MGH_HORDE_SQUAD_CAT_BOSS;
	}
	if (E (G->self)->army && (squad_cat == qk::MGH_HORDE_SQUAD_CAT_BOSS))
	{
		bi::dprint (QS ("ERROR: should not spawn boss squad in army wave\n"));
		game::self ().set (&qfields::bosses, 0.0f);
		squad_cat = qk::MGH_HORDE_SQUAD_CAT_ERROR;
	}
	else
	{
		if ((E (G->self)->fodder > 0.0f) || (E (G->self)->elites > 0.0f) || (E (G->self)->bosses > 0.0f))
		{
			float row = qc::MGH_WaveRow (E (G->self)->army != 0.0f ? 1.0f : 0.0f, squad_cat, qbi::random ());
			// squad_name = MGH_WAVES[row].squad;
			squad_name = I (g::MGH_WAVES_ + game::arrayIndex ((row * 5.0f) + 3.0f, 80));
			// squad_type = MGH_WAVES[row].type;
			squad_type = F (g::MGH_WAVES_ + game::arrayIndex ((row * 5.0f) + 4.0f, 80));
		}
	}
	int t = qc::MGH_HordeFindSpawnpoint (squad_type).ofs ();
	game::dprint (QS ("spawnpoint found was: "), E (t)->classname, QS ("\n"));
	if (QF (t) && (squad_cat != qk::MGH_HORDE_SQUAD_CAT_ERROR))
	{
		// block spawnpoint from reuse for a duration
		Ent (t).set (&qfields::wait, G->time + qk::MGH_SPAWN_RESET_TIME);
		{
			const SelfScope selfScope {Ent (t)};
			qc::SUB_UseTargets ();
		}
		if (qvnot (E (t)->angles))
		{
			Ent (t).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		qc::MGH_SpawnSquad2 (Str (squad_name), E (t)->origin, E (t)->angles);
		qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
		// 12 = STAT_TOTALMONSTERS
		qc::WriteByte (to::everyone (), 12.0f);
		qc::WriteLong (to::everyone (), G->total_monsters);
		if (squad_cat == qk::MGH_HORDE_SQUAD_CAT_FODDER)
		{
			game::self ().set (&qfields::fodder, E (G->self)->fodder + -1.0f);
		}
		else if (squad_cat == qk::MGH_HORDE_SQUAD_CAT_ELITE)
		{
			game::self ().set (&qfields::elites, E (G->self)->elites + -1.0f);
		}
		else if (squad_cat == qk::MGH_HORDE_SQUAD_CAT_BOSS)
		{
			game::self ().set (&qfields::bosses, E (G->self)->bosses + -1.0f);
		}
		// max spawns hit
		if (((E (G->self)->fodder + E (G->self)->elites) + E (G->self)->bosses) <= 0.0f)
		{
			bi::dprint (QS ("wave spawn completed!\n"));
			game::self ().set (&qfields::wait, 0.0f);
			game::self ().set (&qfields::think, game::Fn (fnum::MGH_Wavecheck));
			game::self ().set (&qfields::nextthink, G->time + 30.0f);
			return;
		}
		game::self ().set (&qfields::think, game::Fn (fnum::MGH_SpawnWave2));
		game::self ().set (&qfields::nextthink, ((G->time + 1.0f) + qbi::random ()) + 1.0f);
		return;
	}
	bi::dprint (QS ("no valid spawns, wait a moment\n"));
	game::self ().set (&qfields::think, game::Fn (fnum::MGH_SpawnWave2));
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
}

// vr_mg_horde.qc:1407
float MGH_SpawnWavePrep ()
{
	QCPP_FN (MGH_SpawnWavePrep);
	float playerscalar;
	G->MGH_key_spawned = 0.0f;
	if (qc::MGH_HordeGetPlayersAlive () < 1.0f)
	{
		bi::dprint (QS ("WARNING: Last player died at round end, don't start new round!\n"));
		return 0.0f;
	}
	int p = bi::find (G->world, fld::classname, QS ("info_horde_item")).ofs ();
	while (frame.turn () && p)
	{
		if (!QI (E (p)->wait))
		{
			Ent (p).set (&qfields::think, game::Fn (fnum::MGH_SpawnItem));
			Ent (p).set (&qfields::nextthink, G->time + (qbi::random () * 2.0f));
		}
		p = bi::find (Ent (p), fld::classname, QS ("info_horde_item")).ofs ();
	}
	QSETF (G->self, fld::wave, 153795, E (G->self)->wave + 1.0f);
	game::dprint (QS ("wave "), E (G->self)->wave, QS ("\n"));
	float t0 = G->skill >= 3.0f ? E (G->self)->wave + 6.0f
	                            : (G->skill >= 2.0f ? E (G->self)->wave + 3.0f : E (G->self)->wave);
	if (qc::mod (t0 + 2.0f, 3.0f) == 0.0f)
	{
		game::self ().set (&qfields::army, 1.0f);
	}
	else
	{
		game::self ().set (&qfields::army, 0.0f);
	}
	float playercount = qc::MGH_HordeGetPlayersAlive ();
	if (playercount >= 4.0f)
	{
		playerscalar = 2.0f;
	}
	else if (playercount >= 3.0f)
	{
		playerscalar = 1.5f;
	}
	else if (playercount >= 2.0f)
	{
		playerscalar = 1.25f;
	}
	else
	{
		playerscalar = 1.0f;
	}
	if (qc::mod (t0, 3.0f) == 0.0f)
	{
		game::self ().set (&qfields::bosses, qbi::floor ((t0 + 1.0f) / 4.0f));
	}
	else
	{
		if ((G->skill > 1.0f) && !E (G->self)->army && (t0 > 9.0f))
		{
			game::self ().set (&qfields::bosses, qbi::floor ((t0 + 1.0f) / 8.0f));
		}
	}
	F (OFS_RETURN) = qbi::ceil ((t0 - 1.0f) / 3.0f);
	F (OFS_PARM0) = E (G->self)->bosses / 2.0f;
	float t1 = F (OFS_RETURN);
	QCPP_BUILTIN (153871, 1, 33); // floor
	game::self ().set (&qfields::elites, t1 - F (OFS_RETURN));
	game::self ().set (&qfields::elites, qbi::floor (E (G->self)->elites * playerscalar));
	game::self ().set (&qfields::fodder, (t0 + 2.0f) - ((E (G->self)->bosses * 2.0f) + E (G->self)->elites));
	game::self ().set (&qfields::fodder, qbi::floor (E (G->self)->fodder * playerscalar));
	p = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
	while (frame.turn () && p)
	{
		{
			const SelfScope selfScope {Ent (p)};
			if (E (G->self)->use != game::Fn (fnum::SUB_Null))
			{
				if (E (G->self)->use)
				{
					QCALLD (E (G->self)->use);
				}
			}
		}
		p = bi::find (Ent (p), fld::targetname, E (G->self)->target).ofs ();
	}
	game::self ().set (&qfields::wait, 1.0f);
	return 1.0f;
}

// vr_mg_horde.qc:1505
void MGH_Countdown4 ()
{
	QCPP_FN (MGH_Countdown4);
	const Ent self = game::self ();
	if (qc::mod (self->wave, 3.0f) == 0.0f)
	{
		qc::MGH_CenterprintAll (QS ("$qc_horde_boss_wave"));
	}
	else
	{
		qc::MGH_CenterprintAll (QS ("$qc_horde_fight"));
	}
	qc::MGH_SpawnWave2 ();
	qc::sound (G->self, qk::CHAN_VOICE, QS ("misc/talk.wav"), 1.0f, qk::ATTN_NONE);
}

// vr_mg_horde.qc:1514
void MGH_Countdown3 (Ent self)
{
	QCPP_FN (MGH_Countdown3);
	qc::MGH_CenterprintAll (QS ("1"));
	self.set (&qfields::think, game::Fn (fnum::MGH_Countdown4));
	self.set (&qfields::nextthink, G->time + 1.0f);
	qc::sound (self, qk::CHAN_VOICE, QS ("misc/talk.wav"), 1.0f, qk::ATTN_NONE);
}

// vr_mg_horde.qc:1521
void MGH_Countdown2 (Ent self)
{
	QCPP_FN (MGH_Countdown2);
	qc::MGH_CenterprintAll (QS ("2"));
	self.set (&qfields::think, game::Fn (fnum::MGH_Countdown3));
	self.set (&qfields::nextthink, G->time + 1.0f);
	qc::sound (self, qk::CHAN_VOICE, QS ("misc/talk.wav"), 1.0f, qk::ATTN_NONE);
}

// vr_mg_horde.qc:1528
void MGH_Countdown ()
{
	QCPP_FN (MGH_Countdown);
	const Ent self = game::self ();
	if (!QI (qc::MGH_SpawnWavePrep ()))
	{
		return;
	}
	qc::MGH_CenterprintAll (QS ("3"));
	self.set (&qfields::think, game::Fn (fnum::MGH_Countdown2));
	self.set (&qfields::nextthink, G->time + 1.0f);
	qc::sound (G->self, qk::CHAN_VOICE, QS ("misc/talk.wav"), 1.0f, qk::ATTN_NONE);
}

// vr_mg_horde.qc:1540
void MGH_RespawnAllPlayers ()
{
	QCPP_FN (MGH_RespawnAllPlayers);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && p)
	{
		if (E (p)->deadflag > 0.0f)
		{
			const SelfScope selfScope {Ent (p)};
			qc::MGH_Revive ();
		}
		p = bi::find (Ent (p), fld::classname, QS ("player")).ofs ();
	}
}

// vr_mg_horde.qc:1563
void MGH_Wavecheck ()
{
	QCPP_FN (MGH_Wavecheck);
	const Ent self = game::self ();
	float t0;
	int t, t1;
	// still in the process of spawning monsters, don't wavecheck
	if (self->wait != 0.0f)
	{
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::MGH_Wavecheck));
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 154009);
	QCPP_STOREP (t1, QI (G->time + 10.0f));
	game::dprint (QS ("\n===============\n"),
	              QS ("checking kills: "),
	              G->killed_monsters,
	              QS (" of "),
	              G->total_monsters,
	              QS ("\n"));
	if ((G->killed_monsters + 3.0f) >= G->total_monsters)
	{
		// t = find(world, MGH_category, MGH_CATEGORY_MONSTER);
		t = bi::find (G->world, fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			if (E (t)->health > 0.0f)
			{
				game::dprint (QS ("Position of monster: "), E (t)->classname, QS (" : "), E (t)->origin, QS ("\n"));
			}
			else
			{
				Ent (t).set (&qfields::MGH_category, G->string_null);
				// t = find(t, MGH_category, MGH_CATEGORY_MONSTER);
			}
			t = bi::find (Ent (t), fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
		}
	}
	// Be exact?
	t0 = qc::mod (self->wave, 3.0f) == 0.0f;
	if (!QI (t0))
	{
		t1 = QI (self->wave < 3.0f);
	}
	if (t0 || QF (t1))
	{
		bi::dprint (QS ("check monsters killed as boss wave\n"));
		// testing the new way
		t0 = qc::MGH_HordeGetMonstersAlive () > 0.0f;
		if (!QI (t0))
			goto s154082;
		return;
	}
	bi::dprint (QS ("check monsters killed as any other wave\n"));
	t0 = qc::MGH_HordeGetMonstersAlive () > 5.0f;
	if (QI (t0))
	{
		return;
	}
s154082:
	bi::dprint (QS ("wavecheck looks good! Respawning players\n"));
	// Revival telefrags cannot re-enter this completed wave.
	self.set (&qfields::wait, 1.0f);
	qc::MGH_RespawnAllPlayers ();
	self.set (&qfields::think, game::Fn (fnum::MGH_Countdown));
	// it was a boss wave
	t0 = qc::mod (self->wave, 3.0f) == 0.0f;
	if (QI (t0))
	{
		// key was already spawned, don't spawn another yet!
		if (!QI (G->MGH_key_spawned))
		{
			qc::MGH_GetKey (self);
		}
		// in case the players are slow to find the key
		self.set (&qfields::nextthink, G->time + 20.0f);
	}
	else
	{
		self.set (&qfields::nextthink, G->time);
	}
	bi::dprint (QS ("wavecheck now completed.\n"));
}

// vr_mg_horde.qc:1638
void MGH_SetHorde (Ent self)
{
	QCPP_FN (MGH_SetHorde);
	// yoder sanity test
	bi::dprint (QS ("TEST: It is September 23, 2021!\n"));
	// entity m = nextent(world); while(m) { if((m.flags & FL_MONSTER) && m.health > 0 && !m.MG_deferred) m.MGH_category=MGH_CATEGORY_MONSTER; m=nextent(m); }
	int m = bi::nextent (G->world).ofs ();
	while (frame.turn () && m)
	{
		float t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && (E (m)->health > 0.0f) && !E (m)->MG_deferred)
		{
			Ent (m).set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	self.set (&qfields::think, game::Fn (fnum::MGH_Countdown));
	self.set (&qfields::nextthink, G->time + 1.0f);
}

/*QUAKED horde_manager (1 0 0) (-8 -8 -8) (8 8 8)
Machine Horde manager with source waves, rewards, and spawn selection.
*/
// vr_mg_horde.qc:1650
void horde_manager (Ent self)
{
	QCPP_FN (horde_manager);
	if (!qc::MG1_Campaign () || G->deathmatch)
	{
		bi::remove (self);
		return;
	}
	qc::MGH_PrecacheMonsters ();
	// set global reference to the horde manager
	G->MGH_horde_ent = self;
	G->MGH_initial_serverflags = G->serverflags;
	if (QCPP_SNOT (self->target))
	{
		// default name
		self.set (&qfields::target, QS ("horde_event"));
	}
	self.set (&qfields::targetname, QS ("horde_manager"));
	self.set (&qfields::think, game::Fn (fnum::MGH_SetHorde));
	self.set (&qfields::nextthink, G->time + qk::MGH_HORDE_START_DELAY);
	self.set (&qfields::use, game::Fn (fnum::MGH_Wavecheck));
	// waiting before next wave?
	self.set (&qfields::wait, 1.0f);
	// max number of  squads to spawn in a wave
	self.set (&qfields::delay, 9.0f);
	self.set (&qfields::wave, 0.0f);
}

// vr_mg_horde.qc:1675
void MGH_PowerupFade (Ent self)
{
	QCPP_FN (MGH_PowerupFade);
	if (self->alpha > 0.0f)
	{
		self.set (&qfields::alpha, self->alpha - (0.25f * G->frametime));
		// think next frame
		self.set (&qfields::nextthink, G->time);
		return;
	}
	qc::VR_Carry_Forget (self);
	bi::remove (self);
}

// vr_mg_horde.qc:1688
void MGH_horde_powerup_think (Ent self)
{
	QCPP_FN (MGH_horde_powerup_think);
	if (self->velocity.z < 0.0f)
	{
		bi::dprint (QS ("WARNING: Powerup fell out of world. Remove\n"));
		qc::VR_Carry_Forget (self);
		bi::remove (self);
		return;
	}
	self.set (&qfields::alpha, 1.0f);
	self.set (&qfields::think, game::Fn (fnum::MGH_PowerupFade));
	self.set (&qfields::nextthink, G->time);
}

// vr_mg_horde.qc:1703
void MGH_horde_spawn_powerup ()
{
	QCPP_FN (MGH_horde_spawn_powerup);
	if (!QI (G->MGH_powerup_chance))
	{
		G->MGH_powerup_chance = qk::MGH_DEFAULT_POWERUP_CHANCE;
	}
	// "if(1)" to guarantee powerup drop
	if (qbi::random () < G->MGH_powerup_chance)
	{
		game::dprint (QS ("powerup chance was: "), G->MGH_powerup_chance, QS ("\n"));
		G->MGH_powerup_chance = qk::MGH_DEFAULT_POWERUP_CHANCE;
		int powerup = bi::spawn ().ofs ();
		bi::setorigin (Ent (powerup), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (powerup).set (&qfields::flags, qk::FL_ITEM);
		Ent (powerup).set (&qfields::solid, qk::SOLID_TRIGGER);
		Ent (powerup).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		Ent (powerup).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 300.0f));
		// powerup.touch = MGH_powerup_touch; powerup.handtouch=MGH_powerup_touch; powerup.carry_use=MGH_powerup_touch; powerup.MGH_powerup_expire=time+14; powerup.MGH_exp
		Ent (powerup).set (&qfields::touch, game::Fn (fnum::MGH_powerup_touch));
		Ent (powerup).set (&qfields::handtouch, game::Fn (fnum::MGH_powerup_touch));
		Ent (powerup).set (&qfields::carry_use, game::Fn (fnum::MGH_powerup_touch));
		Ent (powerup).set (&qfields::MGH_powerup_expire, G->time + 14.0f);
		Ent (powerup).set (&qfields::MGH_expiring, 1.0f);
		Ent (powerup).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (powerup).set (&qfields::nextthink, 0.0f);
		// spawn pentagram (invulnerability)
		if (qbi::random () < 0.25f)
		{
			Ent (powerup).set (&qfields::noise, QS ("items/protect.wav"));
			bi::setmodel (Ent (powerup), QS ("progs/invulner.mdl"));
			Ent (powerup).set (&qfields::netname, QS ("$qc_pentagram_of_protection"));
			Ent (powerup).set (&qfields::items, qk::IT_INVULNERABILITY);
			Ent (powerup).set (&qfields::vr_itemId, qk::IID_INVULNERABILITY);
			Ent (powerup).set (&qfields::classname, QS ("item_artifact_invulnerability"));
			// spawn quad damage
		}
		else
		{
			Ent (powerup).set (&qfields::noise, QS ("items/damage.wav"));
			bi::setmodel (Ent (powerup), QS ("progs/quaddama.mdl"));
			Ent (powerup).set (&qfields::netname, QS ("$qc_quad_damage"));
			Ent (powerup).set (&qfields::items, qk::IT_QUAD);
			Ent (powerup).set (&qfields::vr_itemId, qk::IID_QUAD);
			Ent (powerup).set (&qfields::classname, QS ("item_artifact_super_damage"));
		}
		bi::setsize (Ent (powerup), glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (12.0f, 12.0f, 12.0f));
		const SelfScope selfScope {Ent (powerup)};
		qc::VR_PickupObj_Mark (game::self (), qk::QVR_PICKUPOBJ_HOLSTER);
		return;
	}
	// MGH_powerup_chance = MGH_powerup_chance + MGH_POWERUP_CHANCE_GAIN;
	G->MGH_powerup_chance = G->MGH_powerup_chance + qk::MGH_DEFAULT_POWERUP_CHANCE;
}

// vr_mg_horde.qc:1757
void MGH_remote_wavecheck ()
{
	QCPP_FN (MGH_remote_wavecheck);
	if (QCPP_ENOT (G->MGH_horde_ent) || G->intermission_running)
	{
		bi::dprint (QS ("no wavecheck."));
		if (!G->MGH_horde_ent)
		{
			bi::dprint (QS (" no horde ent found."));
		}
		if (G->intermission_running != 0.0f)
		{
			bi::dprint (QS (" intermission running."));
		}
		bi::dprint (QS ("\n\n"));
		return;
	}
	game::dprint (QS ("remote wavecheck from: "), E (G->self)->classname, QS ("\n"));
	// the entity that is triggering the remote wavecheck
	const SelfScope selfScope (G->MGH_horde_ent);
	QCALLD (E (G->self)->use);
	// set self back to whatever it was
}

// vr_mg_horde.qc:1784
float MGH_CheckBlockedSpawn (Ent spawnpoint)
{
	QCPP_FN (MGH_CheckBlockedSpawn);
	float t13 = F (80529); // (read before written on a path: the VM's slot)
	float blocked = 0.0f;
	if ((float)((int)E (spawnpoint)->spawnflags & (int)qk::MGH_SKIP_BLOCK_CHECK) != 0.0f)
	{
		return 0.0f;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && QF (p) && (!blocked))
	{
		float t12 = E (p)->health > 0.0f;
		if (QI (t12))
		{
			t13 = E (p)->deadflag <= 0.0f;
		}
		if (t12 && t13)
		{
			glm::vec3 p_mins = E (p)->origin + E (p)->mins;
			glm::vec3 p_maxs = E (p)->origin + E (p)->maxs;
			glm::vec3 s_mins = E (spawnpoint)->origin + E (spawnpoint)->mins;
			glm::vec3 s_maxs = E (spawnpoint)->origin + E (spawnpoint)->maxs;
			t13 = p_mins.x < s_maxs.x;
			t12 = (p_maxs.x > s_mins.x) && t13;
			if (QI (t12))
			{
				t13 = (p_maxs.y > s_mins.y) && (p_mins.y < s_maxs.y);
			}
			t12 = t12 && t13;
			if (QI (t12))
			{
				t13 = (p_maxs.z > s_mins.z) && (p_mins.z < s_maxs.z);
			}
			if (t12 && t13)
			{
				bi::dprint (QS ("player blocking spawn\n"));
				blocked = 1.0f;
			}
		}
		p = bi::find (Ent (p), fld::classname, QS ("player")).ofs ();
	}
	return blocked;
}

// vr_mg_horde.qc:1814
float MGH_Active ()
{
	QCPP_FN (MGH_Active);
	return qc::MG1_Campaign () && (G->MGH_horde_ent != G->world);
}

// vr_mg_horde.qc:1815
void MGH_CenterprintAll (Str text)
{
	QCPP_FN (MGH_CenterprintAll);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && p)
	{
		qc::centerprint (Ent (p), text);
		p = bi::find (Ent (p), fld::classname, QS ("player")).ofs ();
	}
}

// vr_mg_horde.qc:1818
void MGH_SilentFog (glm::vec3 org)
{
	QCPP_FN (MGH_SilentFog);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteCoord (to::everyoneLossy (), org.x);
	qc::WriteCoord (to::everyoneLossy (), org.y);
	qc::WriteCoord (to::everyoneLossy (), org.z);
}

// vr_mg_horde.qc:1822
void MGH_PlacePickup (Ent item, float kind)
{
	QCPP_FN (MGH_PlacePickup);
	const SelfScope selfScope (item);
	item.set (&qfields::handtouch, E (item)->touch);
	if ((kind == 1.0f) || (kind == 2.0f))
	{
		if ((kind == 1.0f ? qbi::cvar_hget (G->cvarh_vr_forcegrabbable_ammo_boxes)
		                  : qbi::cvar_hget (G->cvarh_vr_forcegrabbable_health_boxes)) != 0.0f)
		{
			qc::MakeItemGrabbable (game::self ());
		}
		else
		{
			qc::VRScalePickup (game::self ());
		}
	}
	else
	{
		item.set (&qfields::carry_use, E (item)->handtouch);
		qc::VR_PickupObj_Mark (game::self (), kind == 3.0f ? qk::QVR_PICKUPOBJ_ARMOUR : qk::QVR_PICKUPOBJ_HOLSTER);
	}
}

// vr_mg_horde.qc:1834
void MGH_Revive ()
{
	QCPP_FN (MGH_Revive);
	int mainrecord = E (G->self)->weaponinst.ofs ();
	int offrecord = E (G->self)->weaponinst2.ofs ();
	int record0 = E (G->self)->holsterweaponinst0.ofs ();
	int record1 = E (G->self)->holsterweaponinst1.ofs ();
	int record2 = E (G->self)->holsterweaponinst2.ofs ();
	int record3 = E (G->self)->holsterweaponinst3.ofs ();
	int record4 = E (G->self)->holsterweaponinst4.ofs ();
	int record5 = E (G->self)->holsterweaponinst5.ofs ();
	game::self ().set (&qfields::health, E (G->self)->max_health);
	qc::SetChangeParms ();
	game::self ().set (&qfields::MGH_reviving, 1.0f);
	qc::PutClientInServer ();
	game::self ().set (&qfields::MGH_reviving, 0.0f);
	game::self ().set (&qfields::weaponinst, Ent (mainrecord));
	game::self ().set (&qfields::weaponinst2, Ent (offrecord));
	game::self ().set (&qfields::holsterweaponinst0, Ent (record0));
	game::self ().set (&qfields::holsterweaponinst1, Ent (record1));
	game::self ().set (&qfields::holsterweaponinst2, Ent (record2));
	game::self ().set (&qfields::holsterweaponinst3, Ent (record3));
	game::self ().set (&qfields::holsterweaponinst4, Ent (record4));
	game::self ().set (&qfields::holsterweaponinst5, Ent (record5));
	game::self ().set (&qfields::health, E (G->self)->max_health);
	qc::MGH_horde_set_keys (G->self);
	qc::MGH_ResetHunger (G->self);
}

// vr_mg_horde.qc:1854
void MGH_DeathThink ()
{
	QCPP_FN (MGH_DeathThink);
	bool t0 = (G->coop != 0.0f) && (qc::MGH_HordeGetPlayersAlive () > 0.0f);
	if (G->coop && t0)
	{
		return;
	}
	if (G->MGH_restart_queued != 0.0f)
	{
		return;
	}
	G->MGH_restart_queued = 1.0f;
	G->serverflags = G->MGH_initial_serverflags;
	bi::localcmd (QS ("restart fresh\n"));
}

// vr_mg_horde.qc:1866
void MGH_ResetHunger (Ent p)
{
	QCPP_FN (MGH_ResetHunger);
	if (qc::MGH_Active () && (float)((int)G->serverflags & (int)2.0f))
	{
		p.set (&qfields::MGH_hunger_time, G->time + 10.0f);
	}
}

// vr_mg_horde.qc:1867
void MGH_RuneHunger (Ent self)
{
	QCPP_FN (MGH_RuneHunger);
	if (!qc::MGH_Active () || !(float)((int)self->spawnflags & (int)2.0f))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && p)
	{
		Ent (p).set (&qfields::MGH_hunger_time, G->time + 10.0f);
		p = bi::find (Ent (p), fld::classname, QS ("player")).ofs ();
	}
}

// vr_mg_horde.qc:1871
void MGH_Kill (Ent attacker)
{
	QCPP_FN (MGH_Kill);
	const Ent self = game::self ();
	if (!QI (qc::MGH_Active ()))
	{
		return;
	}
	if (QCPP_SEQ (self->classname, QS ("player")))
	{
		self.set (&qfields::MGH_killspree, 0.0f);
		if (QCPP_SEQ (E (attacker)->classname, QS ("player")) && (attacker != G->self))
		{
			attacker.set (&qfields::MGH_killspree, 0.0f);
			attacker.set (&qfields::MGH_killtime, 0.0f);
			attacker.set (&qfields::frags, E (attacker)->frags - 2.0f);
		}
		return;
	}
	if (!QI ((float)((int)self->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	if (QCPP_SEQ (E (attacker)->classname, QS ("player")))
	{
		attacker.set (&qfields::frags, E (attacker)->frags + 1.0f);
		if (G->time > E (attacker)->MGH_killtime)
		{
			attacker.set (&qfields::MGH_killspree, 0.0f);
		}
		attacker.set (&qfields::MGH_killspree, E (attacker)->MGH_killspree + 1.0f);
		attacker.set (&qfields::MGH_killtime, G->time + 2.0f);
		if (E (attacker)->MGH_killspree >= 2.0f)
		{
			bi::sprintf (QS ("Horde kill streak: %g\n"), E (attacker)->MGH_killspree);
			qc::sprint (attacker, Str (QI (F (OFS_RETURN))));
		}
	}
	self.set (&qfields::MGH_corpse_expire, (G->time + 11.0f) + (qbi::random () * 5.0f));
	self.set (&qfields::MGH_expiring, 1.0f);
	qc::MGH_horde_spawn_powerup ();
	qc::MGH_remote_wavecheck ();
}

// vr_mg_horde.qc:1890
void MGH_PowerupFrame ()
{
	QCPP_FN (MGH_PowerupFrame);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	if (!QI (qc::MGH_Active ()))
	{
		return;
	}
	int e = bi::findflags (G->world, fld::MGH_expiring, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::MGH_expiring, 1.0f).ofs ();
		float t0 = E (e)->MGH_corpse_expire > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 && t1)
		{
			if (G->time >= E (e)->MGH_corpse_expire)
			{
				qc::VR_Carry_Forget (Ent (e));
				qc::VR_Head_StopFlies (Ent (e));
				bi::remove (Ent (e));
				e = next;
				continue;
			}
			if (G->time > (E (e)->MGH_corpse_expire + -1.0f))
			{
				t1 = QF (QCPP_ADDRESS (e, fld::alpha, 154640));
				QCPP_STOREP (QI (t1), QI (E (e)->MGH_corpse_expire - G->time));
			}
		}
		if (E (e)->MGH_powerup_expire > 0.0f)
		{
			if (G->time >= E (e)->MGH_powerup_expire)
			{
				qc::VR_Carry_Forget (Ent (e));
				bi::remove (Ent (e));
			}
			else if (G->time > (E (e)->MGH_powerup_expire + -4.0f))
			{
				t1 = QF (QCPP_ADDRESS (e, fld::alpha, 154660));
				QCPP_STOREP (QI (t1), QI ((E (e)->MGH_powerup_expire - G->time) * 0.25f));
			}
		}
		e = next;
	}
}

// vr_mg_horde.qc:1906
Ent MGH_SelectSpawn (Ent self)
{
	QCPP_FN (MGH_SelectSpawn);
	if (!QI (qc::MGH_Active ()))
	{
		return G->world;
	}
	int spot = bi::find (G->world, fld::classname, QS ("info_player_coop")).ofs ();
	while (frame.turn () && spot)
	{
		RadiusList inRange (E (spot)->origin, 64.0f);
		int thing = inRange.next ();
		float blocked = 0.0f;
		while (frame.turn () && thing)
		{
			if (QCPP_SEQ (E (thing)->classname, QS ("player")) && E (thing)->health > 0.0f && (thing != self.ofs ()))
			{
				blocked = 1.0f;
			}
			thing = inRange.next ();
		}
		if (!QI (blocked))
		{
			return Ent (spot);
		}
		spot = bi::find (Ent (spot), fld::classname, QS ("info_player_coop")).ofs ();
	}
	return G->world;
}

// vr_mg_horde.qc:1918
void MGH_powerup_touch ()
{
	QCPP_FN (MGH_powerup_touch);
	if (QCPP_SNE (E (G->other)->classname, QS ("player")) || (E (G->other)->health <= 0.0f) ||
	    QCPP_SEQ (E (G->self)->model, G->string_null))
	{
		return;
	}
	qc::powerup_touch ();
	qc::VR_Carry_Forget (G->self);
	bi::remove (G->self);
}

// vr_mg_horde.qc:1923
void MGH_MarkMonster (Ent self)
{
	QCPP_FN (MGH_MarkMonster);
	// void() MGH_MarkMonster = { if((self.flags & FL_MONSTER) && self.health > 0) self.MGH_category=MGH_CATEGORY_MONSTER; };
	if ((float)((int)self->flags & (int)qk::FL_MONSTER) && (self->health > 0.0f))
	{
		self.set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
	}
}

// vr_mg_horde.qc:1925
Str MGH_NextArena ()
{
	QCPP_FN (MGH_NextArena);
	float current = 0.0f;
	float i = 1.0f;
	while (frame.turn () && (i <= 7.0f))
	{
		bi::sprintf (QS ("horde%g"), i);
		if (QCPP_SEQ (G->mapname, I (OFS_RETURN)))
		{
			current = i;
		}
		i = i + 1.0f;
	}
	i = current + 1.0f;
	float tries = 0.0f;
	while (frame.turn () && (tries < 7.0f))
	{
		if (i > 7.0f)
		{
			i = 1.0f;
		}
		int name = bi::sprintf (QS ("horde%g"), i).id ();
		if (bi::fileexists (bi::sprintf (QS ("maps/%s.bsp"), name)) != 0.0f)
		{
			return Str (name);
		}
		i = i + 1.0f;
		tries = tries + 1.0f;
	}
	return G->mapname;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
