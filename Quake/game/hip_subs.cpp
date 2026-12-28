// hip_subs.cpp -- the game code of QuakeC's hip_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int SUB_CopyEntity = 7095;
constexpr int SUB_NormalizeAngles = 7096;
} // namespace fnum
using game::Ent;
using game::FnFrame;
} // namespace

namespace qc
{

// hip_subs.qc:15
void SUB_CopyEntity (Ent srcent, Ent destent)
{
	const FnFrame frame (fnum::SUB_CopyEntity);
	destent.set (&qfields::modelindex, E (srcent)->modelindex);
	destent.set (&qfields::absmin, E (srcent)->absmin);
	destent.set (&qfields::absmax, E (srcent)->absmax);
	destent.set (&qfields::ltime, E (srcent)->ltime);
	destent.set (&qfields::movetype, E (srcent)->movetype);
	destent.set (&qfields::solid, E (srcent)->solid);
	destent.set (&qfields::origin, E (srcent)->origin);
	destent.set (&qfields::oldorigin, E (srcent)->oldorigin);
	destent.set (&qfields::velocity, E (srcent)->velocity);
	destent.set (&qfields::angles, E (srcent)->angles);
	destent.set (&qfields::avelocity, E (srcent)->avelocity);
	destent.set (&qfields::punchangle, E (srcent)->punchangle);
	destent.set (&qfields::classname, E (srcent)->classname);
	destent.set (&qfields::model, E (srcent)->model);
	destent.set (&qfields::frame, E (srcent)->frame);
	destent.set (&qfields::skin, E (srcent)->skin);
	destent.set (&qfields::effects, E (srcent)->effects);
	destent.set (&qfields::mins, E (srcent)->mins);
	destent.set (&qfields::maxs, E (srcent)->maxs);
	destent.set (&qfields::size, E (srcent)->size);
	destent.set (&qfields::touch, E (srcent)->touch);
	destent.set (&qfields::use, E (srcent)->use);
	destent.set (&qfields::think, E (srcent)->think);
	destent.set (&qfields::blocked, E (srcent)->blocked);
	destent.set (&qfields::nextthink, E (srcent)->nextthink);
	destent.set (&qfields::groundentity, E (srcent)->groundentity);
	destent.set (&qfields::health, E (srcent)->health);
	destent.set (&qfields::frags, E (srcent)->frags);
	destent.set (&qfields::weapon, E (srcent)->weapon);
	destent.set (&qfields::weaponmodel, E (srcent)->weaponmodel);
	destent.set (&qfields::weaponframe, E (srcent)->weaponframe);
	destent.set (&qfields::weaponflags, E (srcent)->weaponflags);
	destent.set (&qfields::weapon2, E (srcent)->weapon2);
	destent.set (&qfields::weaponmodel2, E (srcent)->weaponmodel2);
	destent.set (&qfields::weaponframe2, E (srcent)->weaponframe2);
	destent.set (&qfields::weaponflags2, E (srcent)->weaponflags2);
	destent.set (&qfields::holsterweapon0, E (srcent)->holsterweapon0);
	destent.set (&qfields::holsterweapon1, E (srcent)->holsterweapon1);
	destent.set (&qfields::holsterweapon2, E (srcent)->holsterweapon2);
	destent.set (&qfields::holsterweapon3, E (srcent)->holsterweapon3);
	destent.set (&qfields::holsterweapon4, E (srcent)->holsterweapon4);
	destent.set (&qfields::holsterweapon5, E (srcent)->holsterweapon5);
	destent.set (&qfields::holsterweaponmodel0, E (srcent)->holsterweaponmodel0);
	destent.set (&qfields::holsterweaponmodel1, E (srcent)->holsterweaponmodel1);
	destent.set (&qfields::holsterweaponmodel2, E (srcent)->holsterweaponmodel2);
	destent.set (&qfields::holsterweaponmodel3, E (srcent)->holsterweaponmodel3);
	destent.set (&qfields::holsterweaponmodel4, E (srcent)->holsterweaponmodel4);
	destent.set (&qfields::holsterweaponmodel5, E (srcent)->holsterweaponmodel5);
	destent.set (&qfields::holsterweaponflags0, E (srcent)->holsterweaponflags0);
	destent.set (&qfields::holsterweaponflags1, E (srcent)->holsterweaponflags1);
	destent.set (&qfields::holsterweaponflags2, E (srcent)->holsterweaponflags2);
	destent.set (&qfields::holsterweaponflags3, E (srcent)->holsterweaponflags3);
	destent.set (&qfields::holsterweaponflags4, E (srcent)->holsterweaponflags4);
	destent.set (&qfields::holsterweaponflags5, E (srcent)->holsterweaponflags5);
	destent.set (&qfields::weaponclipsize, E (srcent)->weaponclipsize);
	destent.set (&qfields::weaponclipsize2, E (srcent)->weaponclipsize2);
	destent.set (&qfields::currentammo, E (srcent)->currentammo);
	destent.set (&qfields::currentammo2, E (srcent)->currentammo2);
	destent.set (&qfields::ammocounter, E (srcent)->ammocounter);
	destent.set (&qfields::ammocounter2, E (srcent)->ammocounter2);
	destent.set (&qfields::ammo_shells, E (srcent)->ammo_shells);
	destent.set (&qfields::ammo_nails, E (srcent)->ammo_nails);
	destent.set (&qfields::ammo_rockets, E (srcent)->ammo_rockets);
	destent.set (&qfields::ammo_cells, E (srcent)->ammo_cells);
	destent.set (&qfields::items, E (srcent)->items);
	destent.set (&qfields::takedamage, E (srcent)->takedamage);
	destent.set (&qfields::chain, E (srcent)->chain);
	destent.set (&qfields::deadflag, E (srcent)->deadflag);
	destent.set (&qfields::view_ofs, E (srcent)->view_ofs);
	destent.set (&qfields::button0, E (srcent)->button0);
	destent.set (&qfields::button1, E (srcent)->button1);
	destent.set (&qfields::button2, E (srcent)->button2);
	destent.set (&qfields::impulse, E (srcent)->impulse);
	destent.set (&qfields::fixangle, E (srcent)->fixangle);
	destent.set (&qfields::v_angle, E (srcent)->v_angle);
	destent.set (&qfields::idealpitch, E (srcent)->idealpitch);
	destent.set (&qfields::netname, E (srcent)->netname);
	destent.set (&qfields::enemy, E (srcent)->enemy);
	destent.set (&qfields::flags, E (srcent)->flags);
	destent.set (&qfields::colormap, E (srcent)->colormap);
	destent.set (&qfields::team, E (srcent)->team);
	destent.set (&qfields::max_health, E (srcent)->max_health);
	destent.set (&qfields::teleport_time, E (srcent)->teleport_time);
	destent.set (&qfields::armortype, E (srcent)->armortype);
	destent.set (&qfields::armorvalue, E (srcent)->armorvalue);
	destent.set (&qfields::waterlevel, E (srcent)->waterlevel);
	destent.set (&qfields::watertype, E (srcent)->watertype);
	destent.set (&qfields::ideal_yaw, E (srcent)->ideal_yaw);
	destent.set (&qfields::yaw_speed, E (srcent)->yaw_speed);
	destent.set (&qfields::aiment, E (srcent)->aiment);
	destent.set (&qfields::goalentity, E (srcent)->goalentity);
	destent.set (&qfields::spawnflags, E (srcent)->spawnflags);
	destent.set (&qfields::target, E (srcent)->target);
	destent.set (&qfields::targetname, E (srcent)->targetname);
	destent.set (&qfields::dmg_take, E (srcent)->dmg_take);
	destent.set (&qfields::dmg_save, E (srcent)->dmg_save);
	destent.set (&qfields::dmg_inflictor, E (srcent)->dmg_inflictor);
	destent.set (&qfields::owner, E (srcent)->owner);
	destent.set (&qfields::movedir, E (srcent)->movedir);
	destent.set (&qfields::message, E (srcent)->message);
	destent.set (&qfields::sounds, E (srcent)->sounds);
	destent.set (&qfields::noise, E (srcent)->noise);
	destent.set (&qfields::noise1, E (srcent)->noise1);
	destent.set (&qfields::noise2, E (srcent)->noise2);
	destent.set (&qfields::noise3, E (srcent)->noise3);
	destent.set (&qfields::wad, E (srcent)->wad);
	destent.set (&qfields::map, E (srcent)->map);
	destent.set (&qfields::worldtype, E (srcent)->worldtype);
	destent.set (&qfields::killtarget, E (srcent)->killtarget);
	destent.set (&qfields::light_lev, E (srcent)->light_lev);
	destent.set (&qfields::style, E (srcent)->style);
	destent.set (&qfields::th_stand, E (srcent)->th_stand);
	destent.set (&qfields::th_walk, E (srcent)->th_walk);
	destent.set (&qfields::th_run, E (srcent)->th_run);
	destent.set (&qfields::th_missile, E (srcent)->th_missile);
	destent.set (&qfields::th_melee, E (srcent)->th_melee);
	destent.set (&qfields::th_pain, E (srcent)->th_pain);
	destent.set (&qfields::th_die, E (srcent)->th_die);
	destent.set (&qfields::th_turn, E (srcent)->th_turn);
	destent.set (&qfields::oldenemy, E (srcent)->oldenemy);
	destent.set (&qfields::speed, E (srcent)->speed);
	destent.set (&qfields::lefty, E (srcent)->lefty);
	destent.set (&qfields::search_time, E (srcent)->search_time);
	destent.set (&qfields::attack_state, E (srcent)->attack_state);
	destent.set (&qfields::walkframe, E (srcent)->walkframe);
	destent.set (&qfields::attack_finished, E (srcent)->attack_finished);
	destent.set (&qfields::pain_finished, E (srcent)->pain_finished);
	destent.set (&qfields::invincible_finished, E (srcent)->invincible_finished);
	destent.set (&qfields::invisible_finished, E (srcent)->invisible_finished);
	destent.set (&qfields::super_damage_finished, E (srcent)->super_damage_finished);
	destent.set (&qfields::radsuit_finished, E (srcent)->radsuit_finished);
	destent.set (&qfields::invincible_time, E (srcent)->invincible_time);
	destent.set (&qfields::invincible_sound, E (srcent)->invincible_sound);
	destent.set (&qfields::invisible_time, E (srcent)->invisible_time);
	destent.set (&qfields::invisible_sound, E (srcent)->invisible_sound);
	destent.set (&qfields::super_time, E (srcent)->super_time);
	destent.set (&qfields::super_sound, E (srcent)->super_sound);
	destent.set (&qfields::rad_time, E (srcent)->rad_time);
	destent.set (&qfields::fly_sound, E (srcent)->fly_sound);
	destent.set (&qfields::axhitme, E (srcent)->axhitme);
	destent.set (&qfields::show_hostile, E (srcent)->show_hostile);
	destent.set (&qfields::jump_flag, E (srcent)->jump_flag);
	destent.set (&qfields::swim_flag, E (srcent)->swim_flag);
	destent.set (&qfields::air_finished, E (srcent)->air_finished);
	destent.set (&qfields::bubble_count, E (srcent)->bubble_count);
	destent.set (&qfields::deathtype, E (srcent)->deathtype);
	destent.set (&qfields::mdl, E (srcent)->mdl);
	destent.set (&qfields::mangle, E (srcent)->mangle);
	destent.set (&qfields::oldorigin, E (srcent)->oldorigin);
	destent.set (&qfields::t_length, E (srcent)->t_length);
	destent.set (&qfields::t_width, E (srcent)->t_width);
	destent.set (&qfields::dest, E (srcent)->dest);
	destent.set (&qfields::dest1, E (srcent)->dest1);
	destent.set (&qfields::dest2, E (srcent)->dest2);
	destent.set (&qfields::wait, E (srcent)->wait);
	destent.set (&qfields::delay, E (srcent)->delay);
	destent.set (&qfields::trigger_field, E (srcent)->trigger_field);
	destent.set (&qfields::noise4, E (srcent)->noise4);
	destent.set (&qfields::pausetime, E (srcent)->pausetime);
	destent.set (&qfields::movetarget, E (srcent)->movetarget);
	destent.set (&qfields::aflag, E (srcent)->aflag);
	destent.set (&qfields::dmg, E (srcent)->dmg);
	destent.set (&qfields::cnt, E (srcent)->cnt);
	destent.set (&qfields::think1, E (srcent)->think1);
	destent.set (&qfields::finaldest, E (srcent)->finaldest);
	destent.set (&qfields::finalangle, E (srcent)->finalangle);
	destent.set (&qfields::count, E (srcent)->count);
	destent.set (&qfields::lip, E (srcent)->lip);
	destent.set (&qfields::state, E (srcent)->state);
	destent.set (&qfields::pos1, E (srcent)->pos1);
	destent.set (&qfields::pos2, E (srcent)->pos2);
	destent.set (&qfields::height, E (srcent)->height);
	destent.set (&qfields::waitmin, E (srcent)->waitmin);
	destent.set (&qfields::waitmax, E (srcent)->waitmax);
	destent.set (&qfields::distance, E (srcent)->distance);
	destent.set (&qfields::volume, E (srcent)->volume);
	destent.set (&qfields::gorging, E (srcent)->gorging);
	destent.set (&qfields::stoleweapon, E (srcent)->stoleweapon);
	destent.set (&qfields::spawnfunction, E (srcent)->spawnfunction);
	destent.set (&qfields::spawnthink, E (srcent)->spawnthink);
	destent.set (&qfields::spawnmodel, E (srcent)->spawnmodel);
	destent.set (&qfields::spawnsolidtype, E (srcent)->spawnsolidtype);
	destent.set (&qfields::spawnmins, E (srcent)->spawnmins);
	destent.set (&qfields::spawnmaxs, E (srcent)->spawnmaxs);
	destent.set (&qfields::spawnclassname, E (srcent)->spawnclassname);
}

// hip_subs.qc:211
glm::vec3 SUB_NormalizeAngles (glm::vec3 ang)
{
	const FnFrame frame (fnum::SUB_NormalizeAngles);
	while (frame.turn () && (ang.x > 360.0f))
	{
		ang.x = ang.x - 360.0f;
	}
	while (frame.turn () && (ang.x < 0.0f))
	{
		ang.x = ang.x + 360.0f;
	}
	while (frame.turn () && (ang.y > 360.0f))
	{
		ang.y = ang.y - 360.0f;
	}
	while (frame.turn () && (ang.y < 0.0f))
	{
		ang.y = ang.y + 360.0f;
	}
	while (frame.turn () && (ang.z > 360.0f))
	{
		ang.z = ang.z - 360.0f;
	}
	while (frame.turn () && (ang.z < 0.0f))
	{
		ang.z = ang.z + 360.0f;
	}
	return ang;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
