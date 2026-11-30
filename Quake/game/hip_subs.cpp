// hip_subs.cpp -- the game code of QuakeC's hip_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "game_globals.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int SUB_CopyEntity = 7095;
constexpr int SUB_NormalizeAngles = 7096;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// hip_subs.qc:15
void SUB_CopyEntity (int srcent, int destent)
{
	const FnFrame frame (fnum::SUB_CopyEntity, 556);
	// destent.modelindex=srcent.modelindex;
	Ent (destent).set (&qfields::modelindex, E(srcent)->modelindex);
	// destent.absmin=srcent.absmin;
	Ent (destent).set (&qfields::absmin, E(srcent)->absmin);
	// destent.absmax=srcent.absmax;
	Ent (destent).set (&qfields::absmax, E(srcent)->absmax);
	// destent.ltime=srcent.ltime;
	Ent (destent).set (&qfields::ltime, E(srcent)->ltime);
	// destent.movetype=srcent.movetype;
	Ent (destent).set (&qfields::movetype, E(srcent)->movetype);
	// destent.solid=srcent.solid;
	Ent (destent).set (&qfields::solid, E(srcent)->solid);
	// destent.origin=srcent.origin;
	Ent (destent).set (&qfields::origin, E(srcent)->origin);
	// destent.oldorigin=srcent.oldorigin;
	Ent (destent).set (&qfields::oldorigin, E(srcent)->oldorigin);
	// destent.velocity=srcent.velocity;
	Ent (destent).set (&qfields::velocity, E(srcent)->velocity);
	// destent.angles=srcent.angles;
	Ent (destent).set (&qfields::angles, E(srcent)->angles);
	// destent.avelocity=srcent.avelocity;
	Ent (destent).set (&qfields::avelocity, E(srcent)->avelocity);
	// destent.punchangle=srcent.punchangle;
	Ent (destent).set (&qfields::punchangle, E(srcent)->punchangle);
	// destent.classname=srcent.classname;
	Ent (destent).set (&qfields::classname, E(srcent)->classname);
	// destent.model=srcent.model;
	Ent (destent).set (&qfields::model, E(srcent)->model);
	// destent.frame=srcent.frame;
	Ent (destent).set (&qfields::frame, E(srcent)->frame);
	// destent.skin=srcent.skin;
	Ent (destent).set (&qfields::skin, E(srcent)->skin);
	// destent.effects=srcent.effects;
	Ent (destent).set (&qfields::effects, E(srcent)->effects);
	// destent.mins=srcent.mins;
	Ent (destent).set (&qfields::mins, E(srcent)->mins);
	// destent.maxs=srcent.maxs;
	Ent (destent).set (&qfields::maxs, E(srcent)->maxs);
	// destent.size=srcent.size;
	Ent (destent).set (&qfields::size, E(srcent)->size);
	// destent.touch=srcent.touch;
	Ent (destent).set (&qfields::touch, E(srcent)->touch);
	// destent.use=srcent.use;
	Ent (destent).set (&qfields::use, E(srcent)->use);
	// destent.think=srcent.think;
	Ent (destent).set (&qfields::think, E(srcent)->think);
	// destent.blocked=srcent.blocked;
	Ent (destent).set (&qfields::blocked, E(srcent)->blocked);
	// destent.nextthink=srcent.nextthink;
	Ent (destent).set (&qfields::nextthink, E(srcent)->nextthink);
	// destent.groundentity=srcent.groundentity;
	Ent (destent).set (&qfields::groundentity, E(srcent)->groundentity);
	// destent.health=srcent.health;
	Ent (destent).set (&qfields::health, E(srcent)->health);
	// destent.frags=srcent.frags;
	Ent (destent).set (&qfields::frags, E(srcent)->frags);
	// destent.weapon=srcent.weapon;
	Ent (destent).set (&qfields::weapon, E(srcent)->weapon);
	// destent.weaponmodel=srcent.weaponmodel;
	Ent (destent).set (&qfields::weaponmodel, E(srcent)->weaponmodel);
	// destent.weaponframe=srcent.weaponframe;
	Ent (destent).set (&qfields::weaponframe, E(srcent)->weaponframe);
	// destent.weaponflags=srcent.weaponflags;
	Ent (destent).set (&qfields::weaponflags, E(srcent)->weaponflags);
	// destent.weapon2=srcent.weapon2;
	Ent (destent).set (&qfields::weapon2, E(srcent)->weapon2);
	// destent.weaponmodel2=srcent.weaponmodel2;
	Ent (destent).set (&qfields::weaponmodel2, E(srcent)->weaponmodel2);
	// destent.weaponframe2=srcent.weaponframe2;
	Ent (destent).set (&qfields::weaponframe2, E(srcent)->weaponframe2);
	// destent.weaponflags2=srcent.weaponflags2;
	Ent (destent).set (&qfields::weaponflags2, E(srcent)->weaponflags2);
	// destent.holsterweapon0=srcent.holsterweapon0;
	Ent (destent).set (&qfields::holsterweapon0, E(srcent)->holsterweapon0);
	// destent.holsterweapon1=srcent.holsterweapon1;
	Ent (destent).set (&qfields::holsterweapon1, E(srcent)->holsterweapon1);
	// destent.holsterweapon2=srcent.holsterweapon2;
	Ent (destent).set (&qfields::holsterweapon2, E(srcent)->holsterweapon2);
	// destent.holsterweapon3=srcent.holsterweapon3;
	Ent (destent).set (&qfields::holsterweapon3, E(srcent)->holsterweapon3);
	// destent.holsterweapon4=srcent.holsterweapon4;
	Ent (destent).set (&qfields::holsterweapon4, E(srcent)->holsterweapon4);
	// destent.holsterweapon5=srcent.holsterweapon5;
	Ent (destent).set (&qfields::holsterweapon5, E(srcent)->holsterweapon5);
	// destent.holsterweaponmodel0=srcent.holsterweaponmodel0;
	Ent (destent).set (&qfields::holsterweaponmodel0, E(srcent)->holsterweaponmodel0);
	// destent.holsterweaponmodel1=srcent.holsterweaponmodel1;
	Ent (destent).set (&qfields::holsterweaponmodel1, E(srcent)->holsterweaponmodel1);
	// destent.holsterweaponmodel2=srcent.holsterweaponmodel2;
	Ent (destent).set (&qfields::holsterweaponmodel2, E(srcent)->holsterweaponmodel2);
	// destent.holsterweaponmodel3=srcent.holsterweaponmodel3;
	Ent (destent).set (&qfields::holsterweaponmodel3, E(srcent)->holsterweaponmodel3);
	// destent.holsterweaponmodel4=srcent.holsterweaponmodel4;
	Ent (destent).set (&qfields::holsterweaponmodel4, E(srcent)->holsterweaponmodel4);
	// destent.holsterweaponmodel5=srcent.holsterweaponmodel5;
	Ent (destent).set (&qfields::holsterweaponmodel5, E(srcent)->holsterweaponmodel5);
	// destent.holsterweaponflags0=srcent.holsterweaponflags0;
	Ent (destent).set (&qfields::holsterweaponflags0, E(srcent)->holsterweaponflags0);
	// destent.holsterweaponflags1=srcent.holsterweaponflags1;
	Ent (destent).set (&qfields::holsterweaponflags1, E(srcent)->holsterweaponflags1);
	// destent.holsterweaponflags2=srcent.holsterweaponflags2;
	Ent (destent).set (&qfields::holsterweaponflags2, E(srcent)->holsterweaponflags2);
	// destent.holsterweaponflags3=srcent.holsterweaponflags3;
	Ent (destent).set (&qfields::holsterweaponflags3, E(srcent)->holsterweaponflags3);
	// destent.holsterweaponflags4=srcent.holsterweaponflags4;
	Ent (destent).set (&qfields::holsterweaponflags4, E(srcent)->holsterweaponflags4);
	// destent.holsterweaponflags5=srcent.holsterweaponflags5;
	Ent (destent).set (&qfields::holsterweaponflags5, E(srcent)->holsterweaponflags5);
	// destent.weaponclipsize=srcent.weaponclipsize;
	Ent (destent).set (&qfields::weaponclipsize, E(srcent)->weaponclipsize);
	// destent.weaponclipsize2=srcent.weaponclipsize2;
	Ent (destent).set (&qfields::weaponclipsize2, E(srcent)->weaponclipsize2);
	// destent.currentammo=srcent.currentammo;
	Ent (destent).set (&qfields::currentammo, E(srcent)->currentammo);
	// destent.currentammo2=srcent.currentammo2;
	Ent (destent).set (&qfields::currentammo2, E(srcent)->currentammo2);
	// destent.ammocounter=srcent.ammocounter;
	Ent (destent).set (&qfields::ammocounter, E(srcent)->ammocounter);
	// destent.ammocounter2=srcent.ammocounter2;
	Ent (destent).set (&qfields::ammocounter2, E(srcent)->ammocounter2);
	// destent.ammo_shells=srcent.ammo_shells;
	Ent (destent).set (&qfields::ammo_shells, E(srcent)->ammo_shells);
	// destent.ammo_nails=srcent.ammo_nails;
	Ent (destent).set (&qfields::ammo_nails, E(srcent)->ammo_nails);
	// destent.ammo_rockets=srcent.ammo_rockets;
	Ent (destent).set (&qfields::ammo_rockets, E(srcent)->ammo_rockets);
	// destent.ammo_cells=srcent.ammo_cells;
	Ent (destent).set (&qfields::ammo_cells, E(srcent)->ammo_cells);
	// destent.items=srcent.items;
	Ent (destent).set (&qfields::items, E(srcent)->items);
	// destent.takedamage=srcent.takedamage;
	Ent (destent).set (&qfields::takedamage, E(srcent)->takedamage);
	// destent.chain=srcent.chain;
	Ent (destent).set (&qfields::chain, E(srcent)->chain);
	// destent.deadflag=srcent.deadflag;
	Ent (destent).set (&qfields::deadflag, E(srcent)->deadflag);
	// destent.view_ofs=srcent.view_ofs;
	Ent (destent).set (&qfields::view_ofs, E(srcent)->view_ofs);
	// destent.button0=srcent.button0;
	Ent (destent).set (&qfields::button0, E(srcent)->button0);
	// destent.button1=srcent.button1;
	Ent (destent).set (&qfields::button1, E(srcent)->button1);
	// destent.button2=srcent.button2;
	Ent (destent).set (&qfields::button2, E(srcent)->button2);
	// destent.impulse=srcent.impulse;
	Ent (destent).set (&qfields::impulse, E(srcent)->impulse);
	// destent.fixangle=srcent.fixangle;
	Ent (destent).set (&qfields::fixangle, E(srcent)->fixangle);
	// destent.v_angle=srcent.v_angle;
	Ent (destent).set (&qfields::v_angle, E(srcent)->v_angle);
	// destent.idealpitch=srcent.idealpitch;
	Ent (destent).set (&qfields::idealpitch, E(srcent)->idealpitch);
	// destent.netname=srcent.netname;
	Ent (destent).set (&qfields::netname, E(srcent)->netname);
	// destent.enemy=srcent.enemy;
	Ent (destent).set (&qfields::enemy, E(srcent)->enemy);
	// destent.flags=srcent.flags;
	Ent (destent).set (&qfields::flags, E(srcent)->flags);
	// destent.colormap=srcent.colormap;
	Ent (destent).set (&qfields::colormap, E(srcent)->colormap);
	// destent.team=srcent.team;
	Ent (destent).set (&qfields::team, E(srcent)->team);
	// destent.max_health=srcent.max_health;
	Ent (destent).set (&qfields::max_health, E(srcent)->max_health);
	// destent.teleport_time=srcent.teleport_time;
	Ent (destent).set (&qfields::teleport_time, E(srcent)->teleport_time);
	// destent.armortype=srcent.armortype;
	Ent (destent).set (&qfields::armortype, E(srcent)->armortype);
	// destent.armorvalue=srcent.armorvalue;
	Ent (destent).set (&qfields::armorvalue, E(srcent)->armorvalue);
	// destent.waterlevel=srcent.waterlevel;
	Ent (destent).set (&qfields::waterlevel, E(srcent)->waterlevel);
	// destent.watertype=srcent.watertype;
	Ent (destent).set (&qfields::watertype, E(srcent)->watertype);
	// destent.ideal_yaw=srcent.ideal_yaw;
	Ent (destent).set (&qfields::ideal_yaw, E(srcent)->ideal_yaw);
	// destent.yaw_speed=srcent.yaw_speed;
	Ent (destent).set (&qfields::yaw_speed, E(srcent)->yaw_speed);
	// destent.aiment=srcent.aiment;
	Ent (destent).set (&qfields::aiment, E(srcent)->aiment);
	// destent.goalentity=srcent.goalentity;
	Ent (destent).set (&qfields::goalentity, E(srcent)->goalentity);
	// destent.spawnflags=srcent.spawnflags;
	Ent (destent).set (&qfields::spawnflags, E(srcent)->spawnflags);
	// destent.target=srcent.target;
	Ent (destent).set (&qfields::target, E(srcent)->target);
	// destent.targetname=srcent.targetname;
	Ent (destent).set (&qfields::targetname, E(srcent)->targetname);
	// destent.dmg_take=srcent.dmg_take;
	Ent (destent).set (&qfields::dmg_take, E(srcent)->dmg_take);
	// destent.dmg_save=srcent.dmg_save;
	Ent (destent).set (&qfields::dmg_save, E(srcent)->dmg_save);
	// destent.dmg_inflictor=srcent.dmg_inflictor;
	Ent (destent).set (&qfields::dmg_inflictor, E(srcent)->dmg_inflictor);
	// destent.owner=srcent.owner;
	Ent (destent).set (&qfields::owner, E(srcent)->owner);
	// destent.movedir=srcent.movedir;
	Ent (destent).set (&qfields::movedir, E(srcent)->movedir);
	// destent.message=srcent.message;
	Ent (destent).set (&qfields::message, E(srcent)->message);
	// destent.sounds=srcent.sounds;
	Ent (destent).set (&qfields::sounds, E(srcent)->sounds);
	// destent.noise=srcent.noise;
	Ent (destent).set (&qfields::noise, E(srcent)->noise);
	// destent.noise1=srcent.noise1;
	Ent (destent).set (&qfields::noise1, E(srcent)->noise1);
	// destent.noise2=srcent.noise2;
	Ent (destent).set (&qfields::noise2, E(srcent)->noise2);
	// destent.noise3=srcent.noise3;
	Ent (destent).set (&qfields::noise3, E(srcent)->noise3);
	// destent.wad=srcent.wad;
	Ent (destent).set (&qfields::wad, E(srcent)->wad);
	// destent.map=srcent.map;
	Ent (destent).set (&qfields::map, E(srcent)->map);
	// destent.worldtype=srcent.worldtype;
	Ent (destent).set (&qfields::worldtype, E(srcent)->worldtype);
	// destent.killtarget=srcent.killtarget;
	Ent (destent).set (&qfields::killtarget, E(srcent)->killtarget);
	// destent.light_lev=srcent.light_lev;
	Ent (destent).set (&qfields::light_lev, E(srcent)->light_lev);
	// destent.style=srcent.style;
	Ent (destent).set (&qfields::style, E(srcent)->style);
	// destent.th_stand=srcent.th_stand;
	Ent (destent).set (&qfields::th_stand, E(srcent)->th_stand);
	// destent.th_walk=srcent.th_walk;
	Ent (destent).set (&qfields::th_walk, E(srcent)->th_walk);
	// destent.th_run=srcent.th_run;
	Ent (destent).set (&qfields::th_run, E(srcent)->th_run);
	// destent.th_missile=srcent.th_missile;
	Ent (destent).set (&qfields::th_missile, E(srcent)->th_missile);
	// destent.th_melee=srcent.th_melee;
	Ent (destent).set (&qfields::th_melee, E(srcent)->th_melee);
	// destent.th_pain=srcent.th_pain;
	Ent (destent).set (&qfields::th_pain, E(srcent)->th_pain);
	// destent.th_die=srcent.th_die;
	Ent (destent).set (&qfields::th_die, E(srcent)->th_die);
	// destent.th_turn=srcent.th_turn;
	Ent (destent).set (&qfields::th_turn, E(srcent)->th_turn);
	// destent.oldenemy=srcent.oldenemy;
	Ent (destent).set (&qfields::oldenemy, E(srcent)->oldenemy);
	// destent.speed=srcent.speed;
	Ent (destent).set (&qfields::speed, E(srcent)->speed);
	// destent.lefty=srcent.lefty;
	Ent (destent).set (&qfields::lefty, E(srcent)->lefty);
	// destent.search_time=srcent.search_time;
	Ent (destent).set (&qfields::search_time, E(srcent)->search_time);
	// destent.attack_state=srcent.attack_state;
	Ent (destent).set (&qfields::attack_state, E(srcent)->attack_state);
	// destent.walkframe=srcent.walkframe;
	Ent (destent).set (&qfields::walkframe, E(srcent)->walkframe);
	// destent.attack_finished=srcent.attack_finished;
	Ent (destent).set (&qfields::attack_finished, E(srcent)->attack_finished);
	// destent.pain_finished=srcent.pain_finished;
	Ent (destent).set (&qfields::pain_finished, E(srcent)->pain_finished);
	// destent.invincible_finished=srcent.invincible_finished;
	Ent (destent).set (&qfields::invincible_finished, E(srcent)->invincible_finished);
	// destent.invisible_finished=srcent.invisible_finished;
	Ent (destent).set (&qfields::invisible_finished, E(srcent)->invisible_finished);
	// destent.super_damage_finished=srcent.super_damage_finished;
	Ent (destent).set (&qfields::super_damage_finished, E(srcent)->super_damage_finished);
	// destent.radsuit_finished=srcent.radsuit_finished;
	Ent (destent).set (&qfields::radsuit_finished, E(srcent)->radsuit_finished);
	// destent.invincible_time=srcent.invincible_time;
	Ent (destent).set (&qfields::invincible_time, E(srcent)->invincible_time);
	// destent.invincible_sound=srcent.invincible_sound;
	Ent (destent).set (&qfields::invincible_sound, E(srcent)->invincible_sound);
	// destent.invisible_time=srcent.invisible_time;
	Ent (destent).set (&qfields::invisible_time, E(srcent)->invisible_time);
	// destent.invisible_sound=srcent.invisible_sound;
	Ent (destent).set (&qfields::invisible_sound, E(srcent)->invisible_sound);
	// destent.super_time=srcent.super_time;
	Ent (destent).set (&qfields::super_time, E(srcent)->super_time);
	// destent.super_sound=srcent.super_sound;
	Ent (destent).set (&qfields::super_sound, E(srcent)->super_sound);
	// destent.rad_time=srcent.rad_time;
	Ent (destent).set (&qfields::rad_time, E(srcent)->rad_time);
	// destent.fly_sound=srcent.fly_sound;
	Ent (destent).set (&qfields::fly_sound, E(srcent)->fly_sound);
	// destent.axhitme=srcent.axhitme;
	Ent (destent).set (&qfields::axhitme, E(srcent)->axhitme);
	// destent.show_hostile=srcent.show_hostile;
	Ent (destent).set (&qfields::show_hostile, E(srcent)->show_hostile);
	// destent.jump_flag=srcent.jump_flag;
	Ent (destent).set (&qfields::jump_flag, E(srcent)->jump_flag);
	// destent.swim_flag=srcent.swim_flag;
	Ent (destent).set (&qfields::swim_flag, E(srcent)->swim_flag);
	// destent.air_finished=srcent.air_finished;
	Ent (destent).set (&qfields::air_finished, E(srcent)->air_finished);
	// destent.bubble_count=srcent.bubble_count;
	Ent (destent).set (&qfields::bubble_count, E(srcent)->bubble_count);
	// destent.deathtype=srcent.deathtype;
	Ent (destent).set (&qfields::deathtype, E(srcent)->deathtype);
	// destent.mdl=srcent.mdl;
	Ent (destent).set (&qfields::mdl, E(srcent)->mdl);
	// destent.mangle=srcent.mangle;
	Ent (destent).set (&qfields::mangle, E(srcent)->mangle);
	// destent.oldorigin=srcent.oldorigin;
	Ent (destent).set (&qfields::oldorigin, E(srcent)->oldorigin);
	// destent.t_length=srcent.t_length;
	Ent (destent).set (&qfields::t_length, E(srcent)->t_length);
	// destent.t_width=srcent.t_width;
	Ent (destent).set (&qfields::t_width, E(srcent)->t_width);
	// destent.dest=srcent.dest;
	Ent (destent).set (&qfields::dest, E(srcent)->dest);
	// destent.dest1=srcent.dest1;
	Ent (destent).set (&qfields::dest1, E(srcent)->dest1);
	// destent.dest2=srcent.dest2;
	Ent (destent).set (&qfields::dest2, E(srcent)->dest2);
	// destent.wait=srcent.wait;
	Ent (destent).set (&qfields::wait, E(srcent)->wait);
	// destent.delay=srcent.delay;
	Ent (destent).set (&qfields::delay, E(srcent)->delay);
	// destent.trigger_field=srcent.trigger_field;
	Ent (destent).set (&qfields::trigger_field, E(srcent)->trigger_field);
	// destent.noise4=srcent.noise4;
	Ent (destent).set (&qfields::noise4, E(srcent)->noise4);
	// destent.pausetime=srcent.pausetime;
	Ent (destent).set (&qfields::pausetime, E(srcent)->pausetime);
	// destent.movetarget=srcent.movetarget;
	Ent (destent).set (&qfields::movetarget, E(srcent)->movetarget);
	// destent.aflag=srcent.aflag;
	Ent (destent).set (&qfields::aflag, E(srcent)->aflag);
	// destent.dmg=srcent.dmg;
	Ent (destent).set (&qfields::dmg, E(srcent)->dmg);
	// destent.cnt=srcent.cnt;
	Ent (destent).set (&qfields::cnt, E(srcent)->cnt);
	// destent.think1=srcent.think1;
	Ent (destent).set (&qfields::think1, E(srcent)->think1);
	// destent.finaldest=srcent.finaldest;
	Ent (destent).set (&qfields::finaldest, E(srcent)->finaldest);
	// destent.finalangle=srcent.finalangle;
	Ent (destent).set (&qfields::finalangle, E(srcent)->finalangle);
	// destent.count=srcent.count;
	Ent (destent).set (&qfields::count, E(srcent)->count);
	// destent.lip=srcent.lip;
	Ent (destent).set (&qfields::lip, E(srcent)->lip);
	// destent.state=srcent.state;
	Ent (destent).set (&qfields::state, E(srcent)->state);
	// destent.pos1=srcent.pos1;
	Ent (destent).set (&qfields::pos1, E(srcent)->pos1);
	// destent.pos2=srcent.pos2;
	Ent (destent).set (&qfields::pos2, E(srcent)->pos2);
	// destent.height=srcent.height;
	Ent (destent).set (&qfields::height, E(srcent)->height);
	// destent.waitmin=srcent.waitmin;
	Ent (destent).set (&qfields::waitmin, E(srcent)->waitmin);
	// destent.waitmax=srcent.waitmax;
	Ent (destent).set (&qfields::waitmax, E(srcent)->waitmax);
	// destent.distance=srcent.distance;
	Ent (destent).set (&qfields::distance, E(srcent)->distance);
	// destent.volume=srcent.volume;
	Ent (destent).set (&qfields::volume, E(srcent)->volume);
	// destent.gorging=srcent.gorging;
	Ent (destent).set (&qfields::gorging, E(srcent)->gorging);
	// destent.stoleweapon=srcent.stoleweapon;
	Ent (destent).set (&qfields::stoleweapon, E(srcent)->stoleweapon);
	// destent.spawnfunction=srcent.spawnfunction;
	Ent (destent).set (&qfields::spawnfunction, E(srcent)->spawnfunction);
	// destent.spawnthink=srcent.spawnthink;
	Ent (destent).set (&qfields::spawnthink, E(srcent)->spawnthink);
	// destent.spawnmodel=srcent.spawnmodel;
	Ent (destent).set (&qfields::spawnmodel, E(srcent)->spawnmodel);
	// destent.spawnsolidtype=srcent.spawnsolidtype;
	Ent (destent).set (&qfields::spawnsolidtype, E(srcent)->spawnsolidtype);
	// destent.spawnmins=srcent.spawnmins;
	Ent (destent).set (&qfields::spawnmins, E(srcent)->spawnmins);
	// destent.spawnmaxs=srcent.spawnmaxs;
	Ent (destent).set (&qfields::spawnmaxs, E(srcent)->spawnmaxs);
	// destent.spawnclassname=srcent.spawnclassname;
	Ent (destent).set (&qfields::spawnclassname, E(srcent)->spawnclassname);
	// };
}

// hip_subs.qc:211
glm::vec3 SUB_NormalizeAngles (glm::vec3 ang)
{
	const FnFrame frame (fnum::SUB_NormalizeAngles, 2);
	// while(ang_x > 360)
	for (;;)
	{
		frame.loop (2);
		if (!(ang.x > 360.0f)) break;
		// ang_x = ang_x - 360;
		ang.x = ang.x - 360.0f;
	}
	// }
	// while(ang_x < 0)
	for (;;)
	{
		frame.loop (2);
		if (!(ang.x < 0.0f)) break;
		// ang_x = ang_x + 360;
		ang.x = ang.x + 360.0f;
	}
	// }
	// while(ang_y > 360)
	for (;;)
	{
		frame.loop (2);
		if (!(ang.y > 360.0f)) break;
		// ang_y = ang_y - 360;
		ang.y = ang.y - 360.0f;
	}
	// }
	// while(ang_y < 0)
	for (;;)
	{
		frame.loop (2);
		if (!(ang.y < 0.0f)) break;
		// ang_y = ang_y + 360;
		ang.y = ang.y + 360.0f;
	}
	// }
	// while(ang_z > 360)
	for (;;)
	{
		frame.loop (2);
		if (!(ang.z > 360.0f)) break;
		// ang_z = ang_z - 360;
		ang.z = ang.z - 360.0f;
	}
	// }
	// while(ang_z < 0)
	for (;;)
	{
		frame.loop (2);
		if (!(ang.z < 0.0f)) break;
		// ang_z = ang_z + 360;
		ang.z = ang.z + 360.0f;
	}
	// }
	// return ang;
	return ang;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void SUB_CopyEntity ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CopyEntity (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void SUB_NormalizeAngles ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::SUB_NormalizeAngles (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
} // namespace qct
