// hip_subs.cpp -- the game code of QuakeC's hip_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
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
using game::Ent;
using game::FnFrame;
} // namespace

namespace qc
{

// hip_subs.qc:15
void SUB_CopyEntity (Ent srcent, Ent destent)
{
	const FnFrame frame (fnum::SUB_CopyEntity);
	// destent.modelindex=srcent.modelindex;
	destent.set (&qfields::modelindex, E (srcent)->modelindex);
	// destent.absmin=srcent.absmin;
	destent.set (&qfields::absmin, E (srcent)->absmin);
	// destent.absmax=srcent.absmax;
	destent.set (&qfields::absmax, E (srcent)->absmax);
	// destent.ltime=srcent.ltime;
	destent.set (&qfields::ltime, E (srcent)->ltime);
	// destent.movetype=srcent.movetype;
	destent.set (&qfields::movetype, E (srcent)->movetype);
	// destent.solid=srcent.solid;
	destent.set (&qfields::solid, E (srcent)->solid);
	// destent.origin=srcent.origin;
	destent.set (&qfields::origin, E (srcent)->origin);
	// destent.oldorigin=srcent.oldorigin;
	destent.set (&qfields::oldorigin, E (srcent)->oldorigin);
	// destent.velocity=srcent.velocity;
	destent.set (&qfields::velocity, E (srcent)->velocity);
	// destent.angles=srcent.angles;
	destent.set (&qfields::angles, E (srcent)->angles);
	// destent.avelocity=srcent.avelocity;
	destent.set (&qfields::avelocity, E (srcent)->avelocity);
	// destent.punchangle=srcent.punchangle;
	destent.set (&qfields::punchangle, E (srcent)->punchangle);
	// destent.classname=srcent.classname;
	destent.set (&qfields::classname, E (srcent)->classname);
	// destent.model=srcent.model;
	destent.set (&qfields::model, E (srcent)->model);
	// destent.frame=srcent.frame;
	destent.set (&qfields::frame, E (srcent)->frame);
	// destent.skin=srcent.skin;
	destent.set (&qfields::skin, E (srcent)->skin);
	// destent.effects=srcent.effects;
	destent.set (&qfields::effects, E (srcent)->effects);
	// destent.mins=srcent.mins;
	destent.set (&qfields::mins, E (srcent)->mins);
	// destent.maxs=srcent.maxs;
	destent.set (&qfields::maxs, E (srcent)->maxs);
	// destent.size=srcent.size;
	destent.set (&qfields::size, E (srcent)->size);
	// destent.touch=srcent.touch;
	destent.set (&qfields::touch, E (srcent)->touch);
	// destent.use=srcent.use;
	destent.set (&qfields::use, E (srcent)->use);
	// destent.think=srcent.think;
	destent.set (&qfields::think, E (srcent)->think);
	// destent.blocked=srcent.blocked;
	destent.set (&qfields::blocked, E (srcent)->blocked);
	// destent.nextthink=srcent.nextthink;
	destent.set (&qfields::nextthink, E (srcent)->nextthink);
	// destent.groundentity=srcent.groundentity;
	destent.set (&qfields::groundentity, E (srcent)->groundentity);
	// destent.health=srcent.health;
	destent.set (&qfields::health, E (srcent)->health);
	// destent.frags=srcent.frags;
	destent.set (&qfields::frags, E (srcent)->frags);
	// destent.weapon=srcent.weapon;
	destent.set (&qfields::weapon, E (srcent)->weapon);
	// destent.weaponmodel=srcent.weaponmodel;
	destent.set (&qfields::weaponmodel, E (srcent)->weaponmodel);
	// destent.weaponframe=srcent.weaponframe;
	destent.set (&qfields::weaponframe, E (srcent)->weaponframe);
	// destent.weaponflags=srcent.weaponflags;
	destent.set (&qfields::weaponflags, E (srcent)->weaponflags);
	// destent.weapon2=srcent.weapon2;
	destent.set (&qfields::weapon2, E (srcent)->weapon2);
	// destent.weaponmodel2=srcent.weaponmodel2;
	destent.set (&qfields::weaponmodel2, E (srcent)->weaponmodel2);
	// destent.weaponframe2=srcent.weaponframe2;
	destent.set (&qfields::weaponframe2, E (srcent)->weaponframe2);
	// destent.weaponflags2=srcent.weaponflags2;
	destent.set (&qfields::weaponflags2, E (srcent)->weaponflags2);
	// destent.holsterweapon0=srcent.holsterweapon0;
	destent.set (&qfields::holsterweapon0, E (srcent)->holsterweapon0);
	// destent.holsterweapon1=srcent.holsterweapon1;
	destent.set (&qfields::holsterweapon1, E (srcent)->holsterweapon1);
	// destent.holsterweapon2=srcent.holsterweapon2;
	destent.set (&qfields::holsterweapon2, E (srcent)->holsterweapon2);
	// destent.holsterweapon3=srcent.holsterweapon3;
	destent.set (&qfields::holsterweapon3, E (srcent)->holsterweapon3);
	// destent.holsterweapon4=srcent.holsterweapon4;
	destent.set (&qfields::holsterweapon4, E (srcent)->holsterweapon4);
	// destent.holsterweapon5=srcent.holsterweapon5;
	destent.set (&qfields::holsterweapon5, E (srcent)->holsterweapon5);
	// destent.holsterweaponmodel0=srcent.holsterweaponmodel0;
	destent.set (&qfields::holsterweaponmodel0, E (srcent)->holsterweaponmodel0);
	// destent.holsterweaponmodel1=srcent.holsterweaponmodel1;
	destent.set (&qfields::holsterweaponmodel1, E (srcent)->holsterweaponmodel1);
	// destent.holsterweaponmodel2=srcent.holsterweaponmodel2;
	destent.set (&qfields::holsterweaponmodel2, E (srcent)->holsterweaponmodel2);
	// destent.holsterweaponmodel3=srcent.holsterweaponmodel3;
	destent.set (&qfields::holsterweaponmodel3, E (srcent)->holsterweaponmodel3);
	// destent.holsterweaponmodel4=srcent.holsterweaponmodel4;
	destent.set (&qfields::holsterweaponmodel4, E (srcent)->holsterweaponmodel4);
	// destent.holsterweaponmodel5=srcent.holsterweaponmodel5;
	destent.set (&qfields::holsterweaponmodel5, E (srcent)->holsterweaponmodel5);
	// destent.holsterweaponflags0=srcent.holsterweaponflags0;
	destent.set (&qfields::holsterweaponflags0, E (srcent)->holsterweaponflags0);
	// destent.holsterweaponflags1=srcent.holsterweaponflags1;
	destent.set (&qfields::holsterweaponflags1, E (srcent)->holsterweaponflags1);
	// destent.holsterweaponflags2=srcent.holsterweaponflags2;
	destent.set (&qfields::holsterweaponflags2, E (srcent)->holsterweaponflags2);
	// destent.holsterweaponflags3=srcent.holsterweaponflags3;
	destent.set (&qfields::holsterweaponflags3, E (srcent)->holsterweaponflags3);
	// destent.holsterweaponflags4=srcent.holsterweaponflags4;
	destent.set (&qfields::holsterweaponflags4, E (srcent)->holsterweaponflags4);
	// destent.holsterweaponflags5=srcent.holsterweaponflags5;
	destent.set (&qfields::holsterweaponflags5, E (srcent)->holsterweaponflags5);
	// destent.weaponclipsize=srcent.weaponclipsize;
	destent.set (&qfields::weaponclipsize, E (srcent)->weaponclipsize);
	// destent.weaponclipsize2=srcent.weaponclipsize2;
	destent.set (&qfields::weaponclipsize2, E (srcent)->weaponclipsize2);
	// destent.currentammo=srcent.currentammo;
	destent.set (&qfields::currentammo, E (srcent)->currentammo);
	// destent.currentammo2=srcent.currentammo2;
	destent.set (&qfields::currentammo2, E (srcent)->currentammo2);
	// destent.ammocounter=srcent.ammocounter;
	destent.set (&qfields::ammocounter, E (srcent)->ammocounter);
	// destent.ammocounter2=srcent.ammocounter2;
	destent.set (&qfields::ammocounter2, E (srcent)->ammocounter2);
	// destent.ammo_shells=srcent.ammo_shells;
	destent.set (&qfields::ammo_shells, E (srcent)->ammo_shells);
	// destent.ammo_nails=srcent.ammo_nails;
	destent.set (&qfields::ammo_nails, E (srcent)->ammo_nails);
	// destent.ammo_rockets=srcent.ammo_rockets;
	destent.set (&qfields::ammo_rockets, E (srcent)->ammo_rockets);
	// destent.ammo_cells=srcent.ammo_cells;
	destent.set (&qfields::ammo_cells, E (srcent)->ammo_cells);
	// destent.items=srcent.items;
	destent.set (&qfields::items, E (srcent)->items);
	// destent.takedamage=srcent.takedamage;
	destent.set (&qfields::takedamage, E (srcent)->takedamage);
	// destent.chain=srcent.chain;
	destent.set (&qfields::chain, E (srcent)->chain);
	// destent.deadflag=srcent.deadflag;
	destent.set (&qfields::deadflag, E (srcent)->deadflag);
	// destent.view_ofs=srcent.view_ofs;
	destent.set (&qfields::view_ofs, E (srcent)->view_ofs);
	// destent.button0=srcent.button0;
	destent.set (&qfields::button0, E (srcent)->button0);
	// destent.button1=srcent.button1;
	destent.set (&qfields::button1, E (srcent)->button1);
	// destent.button2=srcent.button2;
	destent.set (&qfields::button2, E (srcent)->button2);
	// destent.impulse=srcent.impulse;
	destent.set (&qfields::impulse, E (srcent)->impulse);
	// destent.fixangle=srcent.fixangle;
	destent.set (&qfields::fixangle, E (srcent)->fixangle);
	// destent.v_angle=srcent.v_angle;
	destent.set (&qfields::v_angle, E (srcent)->v_angle);
	// destent.idealpitch=srcent.idealpitch;
	destent.set (&qfields::idealpitch, E (srcent)->idealpitch);
	// destent.netname=srcent.netname;
	destent.set (&qfields::netname, E (srcent)->netname);
	// destent.enemy=srcent.enemy;
	destent.set (&qfields::enemy, E (srcent)->enemy);
	// destent.flags=srcent.flags;
	destent.set (&qfields::flags, E (srcent)->flags);
	// destent.colormap=srcent.colormap;
	destent.set (&qfields::colormap, E (srcent)->colormap);
	// destent.team=srcent.team;
	destent.set (&qfields::team, E (srcent)->team);
	// destent.max_health=srcent.max_health;
	destent.set (&qfields::max_health, E (srcent)->max_health);
	// destent.teleport_time=srcent.teleport_time;
	destent.set (&qfields::teleport_time, E (srcent)->teleport_time);
	// destent.armortype=srcent.armortype;
	destent.set (&qfields::armortype, E (srcent)->armortype);
	// destent.armorvalue=srcent.armorvalue;
	destent.set (&qfields::armorvalue, E (srcent)->armorvalue);
	// destent.waterlevel=srcent.waterlevel;
	destent.set (&qfields::waterlevel, E (srcent)->waterlevel);
	// destent.watertype=srcent.watertype;
	destent.set (&qfields::watertype, E (srcent)->watertype);
	// destent.ideal_yaw=srcent.ideal_yaw;
	destent.set (&qfields::ideal_yaw, E (srcent)->ideal_yaw);
	// destent.yaw_speed=srcent.yaw_speed;
	destent.set (&qfields::yaw_speed, E (srcent)->yaw_speed);
	// destent.aiment=srcent.aiment;
	destent.set (&qfields::aiment, E (srcent)->aiment);
	// destent.goalentity=srcent.goalentity;
	destent.set (&qfields::goalentity, E (srcent)->goalentity);
	// destent.spawnflags=srcent.spawnflags;
	destent.set (&qfields::spawnflags, E (srcent)->spawnflags);
	// destent.target=srcent.target;
	destent.set (&qfields::target, E (srcent)->target);
	// destent.targetname=srcent.targetname;
	destent.set (&qfields::targetname, E (srcent)->targetname);
	// destent.dmg_take=srcent.dmg_take;
	destent.set (&qfields::dmg_take, E (srcent)->dmg_take);
	// destent.dmg_save=srcent.dmg_save;
	destent.set (&qfields::dmg_save, E (srcent)->dmg_save);
	// destent.dmg_inflictor=srcent.dmg_inflictor;
	destent.set (&qfields::dmg_inflictor, E (srcent)->dmg_inflictor);
	// destent.owner=srcent.owner;
	destent.set (&qfields::owner, E (srcent)->owner);
	// destent.movedir=srcent.movedir;
	destent.set (&qfields::movedir, E (srcent)->movedir);
	// destent.message=srcent.message;
	destent.set (&qfields::message, E (srcent)->message);
	// destent.sounds=srcent.sounds;
	destent.set (&qfields::sounds, E (srcent)->sounds);
	// destent.noise=srcent.noise;
	destent.set (&qfields::noise, E (srcent)->noise);
	// destent.noise1=srcent.noise1;
	destent.set (&qfields::noise1, E (srcent)->noise1);
	// destent.noise2=srcent.noise2;
	destent.set (&qfields::noise2, E (srcent)->noise2);
	// destent.noise3=srcent.noise3;
	destent.set (&qfields::noise3, E (srcent)->noise3);
	// destent.wad=srcent.wad;
	destent.set (&qfields::wad, E (srcent)->wad);
	// destent.map=srcent.map;
	destent.set (&qfields::map, E (srcent)->map);
	// destent.worldtype=srcent.worldtype;
	destent.set (&qfields::worldtype, E (srcent)->worldtype);
	// destent.killtarget=srcent.killtarget;
	destent.set (&qfields::killtarget, E (srcent)->killtarget);
	// destent.light_lev=srcent.light_lev;
	destent.set (&qfields::light_lev, E (srcent)->light_lev);
	// destent.style=srcent.style;
	destent.set (&qfields::style, E (srcent)->style);
	// destent.th_stand=srcent.th_stand;
	destent.set (&qfields::th_stand, E (srcent)->th_stand);
	// destent.th_walk=srcent.th_walk;
	destent.set (&qfields::th_walk, E (srcent)->th_walk);
	// destent.th_run=srcent.th_run;
	destent.set (&qfields::th_run, E (srcent)->th_run);
	// destent.th_missile=srcent.th_missile;
	destent.set (&qfields::th_missile, E (srcent)->th_missile);
	// destent.th_melee=srcent.th_melee;
	destent.set (&qfields::th_melee, E (srcent)->th_melee);
	// destent.th_pain=srcent.th_pain;
	destent.set (&qfields::th_pain, E (srcent)->th_pain);
	// destent.th_die=srcent.th_die;
	destent.set (&qfields::th_die, E (srcent)->th_die);
	// destent.th_turn=srcent.th_turn;
	destent.set (&qfields::th_turn, E (srcent)->th_turn);
	// destent.oldenemy=srcent.oldenemy;
	destent.set (&qfields::oldenemy, E (srcent)->oldenemy);
	// destent.speed=srcent.speed;
	destent.set (&qfields::speed, E (srcent)->speed);
	// destent.lefty=srcent.lefty;
	destent.set (&qfields::lefty, E (srcent)->lefty);
	// destent.search_time=srcent.search_time;
	destent.set (&qfields::search_time, E (srcent)->search_time);
	// destent.attack_state=srcent.attack_state;
	destent.set (&qfields::attack_state, E (srcent)->attack_state);
	// destent.walkframe=srcent.walkframe;
	destent.set (&qfields::walkframe, E (srcent)->walkframe);
	// destent.attack_finished=srcent.attack_finished;
	destent.set (&qfields::attack_finished, E (srcent)->attack_finished);
	// destent.pain_finished=srcent.pain_finished;
	destent.set (&qfields::pain_finished, E (srcent)->pain_finished);
	// destent.invincible_finished=srcent.invincible_finished;
	destent.set (&qfields::invincible_finished, E (srcent)->invincible_finished);
	// destent.invisible_finished=srcent.invisible_finished;
	destent.set (&qfields::invisible_finished, E (srcent)->invisible_finished);
	// destent.super_damage_finished=srcent.super_damage_finished;
	destent.set (&qfields::super_damage_finished, E (srcent)->super_damage_finished);
	// destent.radsuit_finished=srcent.radsuit_finished;
	destent.set (&qfields::radsuit_finished, E (srcent)->radsuit_finished);
	// destent.invincible_time=srcent.invincible_time;
	destent.set (&qfields::invincible_time, E (srcent)->invincible_time);
	// destent.invincible_sound=srcent.invincible_sound;
	destent.set (&qfields::invincible_sound, E (srcent)->invincible_sound);
	// destent.invisible_time=srcent.invisible_time;
	destent.set (&qfields::invisible_time, E (srcent)->invisible_time);
	// destent.invisible_sound=srcent.invisible_sound;
	destent.set (&qfields::invisible_sound, E (srcent)->invisible_sound);
	// destent.super_time=srcent.super_time;
	destent.set (&qfields::super_time, E (srcent)->super_time);
	// destent.super_sound=srcent.super_sound;
	destent.set (&qfields::super_sound, E (srcent)->super_sound);
	// destent.rad_time=srcent.rad_time;
	destent.set (&qfields::rad_time, E (srcent)->rad_time);
	// destent.fly_sound=srcent.fly_sound;
	destent.set (&qfields::fly_sound, E (srcent)->fly_sound);
	// destent.axhitme=srcent.axhitme;
	destent.set (&qfields::axhitme, E (srcent)->axhitme);
	// destent.show_hostile=srcent.show_hostile;
	destent.set (&qfields::show_hostile, E (srcent)->show_hostile);
	// destent.jump_flag=srcent.jump_flag;
	destent.set (&qfields::jump_flag, E (srcent)->jump_flag);
	// destent.swim_flag=srcent.swim_flag;
	destent.set (&qfields::swim_flag, E (srcent)->swim_flag);
	// destent.air_finished=srcent.air_finished;
	destent.set (&qfields::air_finished, E (srcent)->air_finished);
	// destent.bubble_count=srcent.bubble_count;
	destent.set (&qfields::bubble_count, E (srcent)->bubble_count);
	// destent.deathtype=srcent.deathtype;
	destent.set (&qfields::deathtype, E (srcent)->deathtype);
	// destent.mdl=srcent.mdl;
	destent.set (&qfields::mdl, E (srcent)->mdl);
	// destent.mangle=srcent.mangle;
	destent.set (&qfields::mangle, E (srcent)->mangle);
	// destent.oldorigin=srcent.oldorigin;
	destent.set (&qfields::oldorigin, E (srcent)->oldorigin);
	// destent.t_length=srcent.t_length;
	destent.set (&qfields::t_length, E (srcent)->t_length);
	// destent.t_width=srcent.t_width;
	destent.set (&qfields::t_width, E (srcent)->t_width);
	// destent.dest=srcent.dest;
	destent.set (&qfields::dest, E (srcent)->dest);
	// destent.dest1=srcent.dest1;
	destent.set (&qfields::dest1, E (srcent)->dest1);
	// destent.dest2=srcent.dest2;
	destent.set (&qfields::dest2, E (srcent)->dest2);
	// destent.wait=srcent.wait;
	destent.set (&qfields::wait, E (srcent)->wait);
	// destent.delay=srcent.delay;
	destent.set (&qfields::delay, E (srcent)->delay);
	// destent.trigger_field=srcent.trigger_field;
	destent.set (&qfields::trigger_field, E (srcent)->trigger_field);
	// destent.noise4=srcent.noise4;
	destent.set (&qfields::noise4, E (srcent)->noise4);
	// destent.pausetime=srcent.pausetime;
	destent.set (&qfields::pausetime, E (srcent)->pausetime);
	// destent.movetarget=srcent.movetarget;
	destent.set (&qfields::movetarget, E (srcent)->movetarget);
	// destent.aflag=srcent.aflag;
	destent.set (&qfields::aflag, E (srcent)->aflag);
	// destent.dmg=srcent.dmg;
	destent.set (&qfields::dmg, E (srcent)->dmg);
	// destent.cnt=srcent.cnt;
	destent.set (&qfields::cnt, E (srcent)->cnt);
	// destent.think1=srcent.think1;
	destent.set (&qfields::think1, E (srcent)->think1);
	// destent.finaldest=srcent.finaldest;
	destent.set (&qfields::finaldest, E (srcent)->finaldest);
	// destent.finalangle=srcent.finalangle;
	destent.set (&qfields::finalangle, E (srcent)->finalangle);
	// destent.count=srcent.count;
	destent.set (&qfields::count, E (srcent)->count);
	// destent.lip=srcent.lip;
	destent.set (&qfields::lip, E (srcent)->lip);
	// destent.state=srcent.state;
	destent.set (&qfields::state, E (srcent)->state);
	// destent.pos1=srcent.pos1;
	destent.set (&qfields::pos1, E (srcent)->pos1);
	// destent.pos2=srcent.pos2;
	destent.set (&qfields::pos2, E (srcent)->pos2);
	// destent.height=srcent.height;
	destent.set (&qfields::height, E (srcent)->height);
	// destent.waitmin=srcent.waitmin;
	destent.set (&qfields::waitmin, E (srcent)->waitmin);
	// destent.waitmax=srcent.waitmax;
	destent.set (&qfields::waitmax, E (srcent)->waitmax);
	// destent.distance=srcent.distance;
	destent.set (&qfields::distance, E (srcent)->distance);
	// destent.volume=srcent.volume;
	destent.set (&qfields::volume, E (srcent)->volume);
	// destent.gorging=srcent.gorging;
	destent.set (&qfields::gorging, E (srcent)->gorging);
	// destent.stoleweapon=srcent.stoleweapon;
	destent.set (&qfields::stoleweapon, E (srcent)->stoleweapon);
	// destent.spawnfunction=srcent.spawnfunction;
	destent.set (&qfields::spawnfunction, E (srcent)->spawnfunction);
	// destent.spawnthink=srcent.spawnthink;
	destent.set (&qfields::spawnthink, E (srcent)->spawnthink);
	// destent.spawnmodel=srcent.spawnmodel;
	destent.set (&qfields::spawnmodel, E (srcent)->spawnmodel);
	// destent.spawnsolidtype=srcent.spawnsolidtype;
	destent.set (&qfields::spawnsolidtype, E (srcent)->spawnsolidtype);
	// destent.spawnmins=srcent.spawnmins;
	destent.set (&qfields::spawnmins, E (srcent)->spawnmins);
	// destent.spawnmaxs=srcent.spawnmaxs;
	destent.set (&qfields::spawnmaxs, E (srcent)->spawnmaxs);
	// destent.spawnclassname=srcent.spawnclassname;
	destent.set (&qfields::spawnclassname, E (srcent)->spawnclassname);
	// };
}

// hip_subs.qc:211
glm::vec3 SUB_NormalizeAngles (glm::vec3 ang)
{
	const FnFrame frame (fnum::SUB_NormalizeAngles);
	// while(ang_x > 360)
	for (;;)
	{
		frame.loop ();
		if (!(ang.x > 360.0f))
			break;
		// ang_x = ang_x - 360;
		ang.x = ang.x - 360.0f;
	}
	// }
	// while(ang_x < 0)
	for (;;)
	{
		frame.loop ();
		if (!(ang.x < 0.0f))
			break;
		// ang_x = ang_x + 360;
		ang.x = ang.x + 360.0f;
	}
	// }
	// while(ang_y > 360)
	for (;;)
	{
		frame.loop ();
		if (!(ang.y > 360.0f))
			break;
		// ang_y = ang_y - 360;
		ang.y = ang.y - 360.0f;
	}
	// }
	// while(ang_y < 0)
	for (;;)
	{
		frame.loop ();
		if (!(ang.y < 0.0f))
			break;
		// ang_y = ang_y + 360;
		ang.y = ang.y + 360.0f;
	}
	// }
	// while(ang_z > 360)
	for (;;)
	{
		frame.loop ();
		if (!(ang.z > 360.0f))
			break;
		// ang_z = ang_z - 360;
		ang.z = ang.z - 360.0f;
	}
	// }
	// while(ang_z < 0)
	for (;;)
	{
		frame.loop ();
		if (!(ang.z < 0.0f))
			break;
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
	float* const qg = qcvm->globals;
	qc::SUB_CopyEntity (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void SUB_NormalizeAngles ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::SUB_NormalizeAngles (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
} // namespace qct
