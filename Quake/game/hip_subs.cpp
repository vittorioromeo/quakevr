// hip_subs.cpp -- the game code of QuakeC's hip_subs.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int modelindex = 0;
constexpr int absmin = 1;
constexpr int absmax = 4;
constexpr int ltime = 7;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int origin = 10;
constexpr int oldorigin = 13;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int avelocity = 22;
constexpr int punchangle = 25;
constexpr int classname = 28;
constexpr int model = 29;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int effects = 32;
constexpr int mins = 33;
constexpr int maxs = 36;
constexpr int size = 39;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int think = 44;
constexpr int blocked = 45;
constexpr int nextthink = 46;
constexpr int groundentity = 47;
constexpr int health = 48;
constexpr int frags = 49;
constexpr int weapon = 50;
constexpr int weaponmodel = 51;
constexpr int weaponframe = 52;
constexpr int weaponflags = 124;
constexpr int weapon2 = 125;
constexpr int weaponmodel2 = 126;
constexpr int weaponframe2 = 127;
constexpr int weaponflags2 = 128;
constexpr int holsterweapon0 = 141;
constexpr int holsterweapon1 = 142;
constexpr int holsterweapon2 = 143;
constexpr int holsterweapon3 = 144;
constexpr int holsterweapon4 = 145;
constexpr int holsterweapon5 = 146;
constexpr int holsterweaponmodel0 = 147;
constexpr int holsterweaponmodel1 = 148;
constexpr int holsterweaponmodel2 = 149;
constexpr int holsterweaponmodel3 = 150;
constexpr int holsterweaponmodel4 = 151;
constexpr int holsterweaponmodel5 = 152;
constexpr int holsterweaponflags0 = 153;
constexpr int holsterweaponflags1 = 154;
constexpr int holsterweaponflags2 = 155;
constexpr int holsterweaponflags3 = 156;
constexpr int holsterweaponflags4 = 157;
constexpr int holsterweaponflags5 = 158;
constexpr int weaponclipsize = 139;
constexpr int weaponclipsize2 = 140;
constexpr int currentammo = 53;
constexpr int currentammo2 = 215;
constexpr int ammocounter = 105;
constexpr int ammocounter2 = 216;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int items = 58;
constexpr int takedamage = 59;
constexpr int chain = 60;
constexpr int deadflag = 61;
constexpr int view_ofs = 62;
constexpr int button0 = 65;
constexpr int button1 = 66;
constexpr int button2 = 67;
constexpr int impulse = 68;
constexpr int fixangle = 69;
constexpr int v_angle = 70;
constexpr int idealpitch = 73;
constexpr int netname = 74;
constexpr int enemy = 75;
constexpr int flags = 76;
constexpr int colormap = 77;
constexpr int team = 78;
constexpr int max_health = 79;
constexpr int teleport_time = 80;
constexpr int armortype = 81;
constexpr int armorvalue = 82;
constexpr int waterlevel = 83;
constexpr int watertype = 84;
constexpr int ideal_yaw = 85;
constexpr int yaw_speed = 86;
constexpr int aiment = 87;
constexpr int goalentity = 88;
constexpr int spawnflags = 89;
constexpr int target = 90;
constexpr int targetname = 91;
constexpr int dmg_take = 92;
constexpr int dmg_save = 93;
constexpr int dmg_inflictor = 94;
constexpr int owner = 95;
constexpr int movedir = 96;
constexpr int message = 99;
constexpr int sounds = 100;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int wad = 456;
constexpr int map = 457;
constexpr int worldtype = 458;
constexpr int killtarget = 459;
constexpr int light_lev = 460;
constexpr int style = 461;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_melee = 466;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int th_turn = 2738;
constexpr int oldenemy = 469;
constexpr int speed = 470;
constexpr int lefty = 471;
constexpr int search_time = 472;
constexpr int attack_state = 473;
constexpr int walkframe = 474;
constexpr int attack_finished = 475;
constexpr int pain_finished = 476;
constexpr int invincible_finished = 477;
constexpr int invisible_finished = 478;
constexpr int super_damage_finished = 479;
constexpr int radsuit_finished = 480;
constexpr int invincible_time = 481;
constexpr int invincible_sound = 482;
constexpr int invisible_time = 483;
constexpr int invisible_sound = 484;
constexpr int super_time = 485;
constexpr int super_sound = 486;
constexpr int rad_time = 487;
constexpr int fly_sound = 488;
constexpr int axhitme = 489;
constexpr int show_hostile = 490;
constexpr int jump_flag = 491;
constexpr int swim_flag = 492;
constexpr int air_finished = 493;
constexpr int bubble_count = 494;
constexpr int deathtype = 495;
constexpr int mdl = 496;
constexpr int mangle = 497;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int dest = 502;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int trigger_field = 513;
constexpr int noise4 = 514;
constexpr int pausetime = 515;
constexpr int movetarget = 516;
constexpr int aflag = 517;
constexpr int dmg = 518;
constexpr int cnt = 519;
constexpr int think1 = 520;
constexpr int finaldest = 521;
constexpr int finalangle = 524;
constexpr int count = 527;
constexpr int lip = 528;
constexpr int state = 529;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int height = 536;
constexpr int waitmin = 537;
constexpr int waitmax = 538;
constexpr int distance = 539;
constexpr int volume = 540;
constexpr int gorging = 2746;
constexpr int stoleweapon = 2747;
constexpr int spawnfunction = 2749;
constexpr int spawnthink = 2753;
constexpr int spawnmodel = 2752;
constexpr int spawnsolidtype = 2751;
constexpr int spawnmins = 2755;
constexpr int spawnmaxs = 2758;
constexpr int spawnclassname = 2750;
} // namespace fld
namespace qb
{
} // namespace qb
} // namespace

namespace qc
{

// hip_subs.qc:15
void SUB_CopyEntity (int srcent, int destent)
{
	QCPP_ENTERF(7095, 556);
	// destent.modelindex=srcent.modelindex;
	QSETF(destent, fld::modelindex, 377373, E(srcent)->modelindex);
	// destent.absmin=srcent.absmin;
	QSETV3(destent, fld::absmin, 377376, E(srcent)->absmin);
	// destent.absmax=srcent.absmax;
	QSETV3(destent, fld::absmax, 377379, E(srcent)->absmax);
	// destent.ltime=srcent.ltime;
	QSETF(destent, fld::ltime, 377382, E(srcent)->ltime);
	// destent.movetype=srcent.movetype;
	QSETF(destent, fld::movetype, 377385, E(srcent)->movetype);
	// destent.solid=srcent.solid;
	QSETF(destent, fld::solid, 377388, E(srcent)->solid);
	// destent.origin=srcent.origin;
	QSETV3(destent, fld::origin, 377391, E(srcent)->origin);
	// destent.oldorigin=srcent.oldorigin;
	QSETV3(destent, fld::oldorigin, 377394, E(srcent)->oldorigin);
	// destent.velocity=srcent.velocity;
	QSETV3(destent, fld::velocity, 377397, E(srcent)->velocity);
	// destent.angles=srcent.angles;
	QSETV3(destent, fld::angles, 377400, E(srcent)->angles);
	// destent.avelocity=srcent.avelocity;
	QSETV3(destent, fld::avelocity, 377403, E(srcent)->avelocity);
	// destent.punchangle=srcent.punchangle;
	QSETV3(destent, fld::punchangle, 377406, E(srcent)->punchangle);
	// destent.classname=srcent.classname;
	QSETI(destent, fld::classname, 377409, E(srcent)->classname);
	// destent.model=srcent.model;
	QSETI(destent, fld::model, 377412, E(srcent)->model);
	// destent.frame=srcent.frame;
	QSETF(destent, fld::frame, 377415, E(srcent)->frame);
	// destent.skin=srcent.skin;
	QSETF(destent, fld::skin, 377418, E(srcent)->skin);
	// destent.effects=srcent.effects;
	QSETF(destent, fld::effects, 377421, E(srcent)->effects);
	// destent.mins=srcent.mins;
	QSETV3(destent, fld::mins, 377424, E(srcent)->mins);
	// destent.maxs=srcent.maxs;
	QSETV3(destent, fld::maxs, 377427, E(srcent)->maxs);
	// destent.size=srcent.size;
	QSETV3(destent, fld::size, 377430, E(srcent)->size);
	// destent.touch=srcent.touch;
	QSETI(destent, fld::touch, 377433, E(srcent)->touch);
	// destent.use=srcent.use;
	QSETI(destent, fld::use, 377436, E(srcent)->use);
	// destent.think=srcent.think;
	QSETI(destent, fld::think, 377439, E(srcent)->think);
	// destent.blocked=srcent.blocked;
	QSETI(destent, fld::blocked, 377442, E(srcent)->blocked);
	// destent.nextthink=srcent.nextthink;
	QSETF(destent, fld::nextthink, 377445, E(srcent)->nextthink);
	// destent.groundentity=srcent.groundentity;
	QSETI(destent, fld::groundentity, 377448, E(srcent)->groundentity);
	// destent.health=srcent.health;
	QSETF(destent, fld::health, 377451, E(srcent)->health);
	// destent.frags=srcent.frags;
	QSETF(destent, fld::frags, 377454, E(srcent)->frags);
	// destent.weapon=srcent.weapon;
	QSETF(destent, fld::weapon, 377457, E(srcent)->weapon);
	// destent.weaponmodel=srcent.weaponmodel;
	QSETI(destent, fld::weaponmodel, 377460, E(srcent)->weaponmodel);
	// destent.weaponframe=srcent.weaponframe;
	QSETF(destent, fld::weaponframe, 377463, E(srcent)->weaponframe);
	// destent.weaponflags=srcent.weaponflags;
	QSETF(destent, fld::weaponflags, 377466, E(srcent)->weaponflags);
	// destent.weapon2=srcent.weapon2;
	QSETF(destent, fld::weapon2, 377469, E(srcent)->weapon2);
	// destent.weaponmodel2=srcent.weaponmodel2;
	QSETI(destent, fld::weaponmodel2, 377472, E(srcent)->weaponmodel2);
	// destent.weaponframe2=srcent.weaponframe2;
	QSETF(destent, fld::weaponframe2, 377475, E(srcent)->weaponframe2);
	// destent.weaponflags2=srcent.weaponflags2;
	QSETF(destent, fld::weaponflags2, 377478, E(srcent)->weaponflags2);
	// destent.holsterweapon0=srcent.holsterweapon0;
	QSETF(destent, fld::holsterweapon0, 377481, E(srcent)->holsterweapon0);
	// destent.holsterweapon1=srcent.holsterweapon1;
	QSETF(destent, fld::holsterweapon1, 377484, E(srcent)->holsterweapon1);
	// destent.holsterweapon2=srcent.holsterweapon2;
	QSETF(destent, fld::holsterweapon2, 377487, E(srcent)->holsterweapon2);
	// destent.holsterweapon3=srcent.holsterweapon3;
	QSETF(destent, fld::holsterweapon3, 377490, E(srcent)->holsterweapon3);
	// destent.holsterweapon4=srcent.holsterweapon4;
	QSETF(destent, fld::holsterweapon4, 377493, E(srcent)->holsterweapon4);
	// destent.holsterweapon5=srcent.holsterweapon5;
	QSETF(destent, fld::holsterweapon5, 377496, E(srcent)->holsterweapon5);
	// destent.holsterweaponmodel0=srcent.holsterweaponmodel0;
	QSETI(destent, fld::holsterweaponmodel0, 377499, E(srcent)->holsterweaponmodel0);
	// destent.holsterweaponmodel1=srcent.holsterweaponmodel1;
	QSETI(destent, fld::holsterweaponmodel1, 377502, E(srcent)->holsterweaponmodel1);
	// destent.holsterweaponmodel2=srcent.holsterweaponmodel2;
	QSETI(destent, fld::holsterweaponmodel2, 377505, E(srcent)->holsterweaponmodel2);
	// destent.holsterweaponmodel3=srcent.holsterweaponmodel3;
	QSETI(destent, fld::holsterweaponmodel3, 377508, E(srcent)->holsterweaponmodel3);
	// destent.holsterweaponmodel4=srcent.holsterweaponmodel4;
	QSETI(destent, fld::holsterweaponmodel4, 377511, E(srcent)->holsterweaponmodel4);
	// destent.holsterweaponmodel5=srcent.holsterweaponmodel5;
	QSETI(destent, fld::holsterweaponmodel5, 377514, E(srcent)->holsterweaponmodel5);
	// destent.holsterweaponflags0=srcent.holsterweaponflags0;
	QSETF(destent, fld::holsterweaponflags0, 377517, E(srcent)->holsterweaponflags0);
	// destent.holsterweaponflags1=srcent.holsterweaponflags1;
	QSETF(destent, fld::holsterweaponflags1, 377520, E(srcent)->holsterweaponflags1);
	// destent.holsterweaponflags2=srcent.holsterweaponflags2;
	QSETF(destent, fld::holsterweaponflags2, 377523, E(srcent)->holsterweaponflags2);
	// destent.holsterweaponflags3=srcent.holsterweaponflags3;
	QSETF(destent, fld::holsterweaponflags3, 377526, E(srcent)->holsterweaponflags3);
	// destent.holsterweaponflags4=srcent.holsterweaponflags4;
	QSETF(destent, fld::holsterweaponflags4, 377529, E(srcent)->holsterweaponflags4);
	// destent.holsterweaponflags5=srcent.holsterweaponflags5;
	QSETF(destent, fld::holsterweaponflags5, 377532, E(srcent)->holsterweaponflags5);
	// destent.weaponclipsize=srcent.weaponclipsize;
	QSETF(destent, fld::weaponclipsize, 377535, E(srcent)->weaponclipsize);
	// destent.weaponclipsize2=srcent.weaponclipsize2;
	QSETF(destent, fld::weaponclipsize2, 377538, E(srcent)->weaponclipsize2);
	// destent.currentammo=srcent.currentammo;
	QSETF(destent, fld::currentammo, 377541, E(srcent)->currentammo);
	// destent.currentammo2=srcent.currentammo2;
	QSETF(destent, fld::currentammo2, 377544, E(srcent)->currentammo2);
	// destent.ammocounter=srcent.ammocounter;
	QSETF(destent, fld::ammocounter, 377547, E(srcent)->ammocounter);
	// destent.ammocounter2=srcent.ammocounter2;
	QSETF(destent, fld::ammocounter2, 377550, E(srcent)->ammocounter2);
	// destent.ammo_shells=srcent.ammo_shells;
	QSETF(destent, fld::ammo_shells, 377553, E(srcent)->ammo_shells);
	// destent.ammo_nails=srcent.ammo_nails;
	QSETF(destent, fld::ammo_nails, 377556, E(srcent)->ammo_nails);
	// destent.ammo_rockets=srcent.ammo_rockets;
	QSETF(destent, fld::ammo_rockets, 377559, E(srcent)->ammo_rockets);
	// destent.ammo_cells=srcent.ammo_cells;
	QSETF(destent, fld::ammo_cells, 377562, E(srcent)->ammo_cells);
	// destent.items=srcent.items;
	QSETF(destent, fld::items, 377565, E(srcent)->items);
	// destent.takedamage=srcent.takedamage;
	QSETF(destent, fld::takedamage, 377568, E(srcent)->takedamage);
	// destent.chain=srcent.chain;
	QSETI(destent, fld::chain, 377571, E(srcent)->chain);
	// destent.deadflag=srcent.deadflag;
	QSETF(destent, fld::deadflag, 377574, E(srcent)->deadflag);
	// destent.view_ofs=srcent.view_ofs;
	QSETV3(destent, fld::view_ofs, 377577, E(srcent)->view_ofs);
	// destent.button0=srcent.button0;
	QSETF(destent, fld::button0, 377580, E(srcent)->button0);
	// destent.button1=srcent.button1;
	QSETF(destent, fld::button1, 377583, E(srcent)->button1);
	// destent.button2=srcent.button2;
	QSETF(destent, fld::button2, 377586, E(srcent)->button2);
	// destent.impulse=srcent.impulse;
	QSETF(destent, fld::impulse, 377589, E(srcent)->impulse);
	// destent.fixangle=srcent.fixangle;
	QSETF(destent, fld::fixangle, 377592, E(srcent)->fixangle);
	// destent.v_angle=srcent.v_angle;
	QSETV3(destent, fld::v_angle, 377595, E(srcent)->v_angle);
	// destent.idealpitch=srcent.idealpitch;
	QSETF(destent, fld::idealpitch, 377598, E(srcent)->idealpitch);
	// destent.netname=srcent.netname;
	QSETI(destent, fld::netname, 377601, E(srcent)->netname);
	// destent.enemy=srcent.enemy;
	QSETI(destent, fld::enemy, 377604, E(srcent)->enemy);
	// destent.flags=srcent.flags;
	QSETF(destent, fld::flags, 377607, E(srcent)->flags);
	// destent.colormap=srcent.colormap;
	QSETF(destent, fld::colormap, 377610, E(srcent)->colormap);
	// destent.team=srcent.team;
	QSETF(destent, fld::team, 377613, E(srcent)->team);
	// destent.max_health=srcent.max_health;
	QSETF(destent, fld::max_health, 377616, E(srcent)->max_health);
	// destent.teleport_time=srcent.teleport_time;
	QSETF(destent, fld::teleport_time, 377619, E(srcent)->teleport_time);
	// destent.armortype=srcent.armortype;
	QSETF(destent, fld::armortype, 377622, E(srcent)->armortype);
	// destent.armorvalue=srcent.armorvalue;
	QSETF(destent, fld::armorvalue, 377625, E(srcent)->armorvalue);
	// destent.waterlevel=srcent.waterlevel;
	QSETF(destent, fld::waterlevel, 377628, E(srcent)->waterlevel);
	// destent.watertype=srcent.watertype;
	QSETF(destent, fld::watertype, 377631, E(srcent)->watertype);
	// destent.ideal_yaw=srcent.ideal_yaw;
	QSETF(destent, fld::ideal_yaw, 377634, E(srcent)->ideal_yaw);
	// destent.yaw_speed=srcent.yaw_speed;
	QSETF(destent, fld::yaw_speed, 377637, E(srcent)->yaw_speed);
	// destent.aiment=srcent.aiment;
	QSETI(destent, fld::aiment, 377640, E(srcent)->aiment);
	// destent.goalentity=srcent.goalentity;
	QSETI(destent, fld::goalentity, 377643, E(srcent)->goalentity);
	// destent.spawnflags=srcent.spawnflags;
	QSETF(destent, fld::spawnflags, 377646, E(srcent)->spawnflags);
	// destent.target=srcent.target;
	QSETI(destent, fld::target, 377649, E(srcent)->target);
	// destent.targetname=srcent.targetname;
	QSETI(destent, fld::targetname, 377652, E(srcent)->targetname);
	// destent.dmg_take=srcent.dmg_take;
	QSETF(destent, fld::dmg_take, 377655, E(srcent)->dmg_take);
	// destent.dmg_save=srcent.dmg_save;
	QSETF(destent, fld::dmg_save, 377658, E(srcent)->dmg_save);
	// destent.dmg_inflictor=srcent.dmg_inflictor;
	QSETI(destent, fld::dmg_inflictor, 377661, E(srcent)->dmg_inflictor);
	// destent.owner=srcent.owner;
	QSETI(destent, fld::owner, 377664, E(srcent)->owner);
	// destent.movedir=srcent.movedir;
	QSETV3(destent, fld::movedir, 377667, E(srcent)->movedir);
	// destent.message=srcent.message;
	QSETI(destent, fld::message, 377670, E(srcent)->message);
	// destent.sounds=srcent.sounds;
	QSETF(destent, fld::sounds, 377673, E(srcent)->sounds);
	// destent.noise=srcent.noise;
	QSETI(destent, fld::noise, 377676, E(srcent)->noise);
	// destent.noise1=srcent.noise1;
	QSETI(destent, fld::noise1, 377679, E(srcent)->noise1);
	// destent.noise2=srcent.noise2;
	QSETI(destent, fld::noise2, 377682, E(srcent)->noise2);
	// destent.noise3=srcent.noise3;
	QSETI(destent, fld::noise3, 377685, E(srcent)->noise3);
	// destent.wad=srcent.wad;
	QSETI(destent, fld::wad, 377688, E(srcent)->wad);
	// destent.map=srcent.map;
	QSETI(destent, fld::map, 377691, E(srcent)->map);
	// destent.worldtype=srcent.worldtype;
	QSETF(destent, fld::worldtype, 377694, E(srcent)->worldtype);
	// destent.killtarget=srcent.killtarget;
	QSETI(destent, fld::killtarget, 377697, E(srcent)->killtarget);
	// destent.light_lev=srcent.light_lev;
	QSETF(destent, fld::light_lev, 377700, E(srcent)->light_lev);
	// destent.style=srcent.style;
	QSETF(destent, fld::style, 377703, E(srcent)->style);
	// destent.th_stand=srcent.th_stand;
	QSETI(destent, fld::th_stand, 377706, E(srcent)->th_stand);
	// destent.th_walk=srcent.th_walk;
	QSETI(destent, fld::th_walk, 377709, E(srcent)->th_walk);
	// destent.th_run=srcent.th_run;
	QSETI(destent, fld::th_run, 377712, E(srcent)->th_run);
	// destent.th_missile=srcent.th_missile;
	QSETI(destent, fld::th_missile, 377715, E(srcent)->th_missile);
	// destent.th_melee=srcent.th_melee;
	QSETI(destent, fld::th_melee, 377718, E(srcent)->th_melee);
	// destent.th_pain=srcent.th_pain;
	QSETI(destent, fld::th_pain, 377721, E(srcent)->th_pain);
	// destent.th_die=srcent.th_die;
	QSETI(destent, fld::th_die, 377724, E(srcent)->th_die);
	// destent.th_turn=srcent.th_turn;
	QSETI(destent, fld::th_turn, 377727, E(srcent)->th_turn);
	// destent.oldenemy=srcent.oldenemy;
	QSETI(destent, fld::oldenemy, 377730, E(srcent)->oldenemy);
	// destent.speed=srcent.speed;
	QSETF(destent, fld::speed, 377733, E(srcent)->speed);
	// destent.lefty=srcent.lefty;
	QSETF(destent, fld::lefty, 377736, E(srcent)->lefty);
	// destent.search_time=srcent.search_time;
	QSETF(destent, fld::search_time, 377739, E(srcent)->search_time);
	// destent.attack_state=srcent.attack_state;
	QSETF(destent, fld::attack_state, 377742, E(srcent)->attack_state);
	// destent.walkframe=srcent.walkframe;
	QSETF(destent, fld::walkframe, 377745, E(srcent)->walkframe);
	// destent.attack_finished=srcent.attack_finished;
	QSETF(destent, fld::attack_finished, 377748, E(srcent)->attack_finished);
	// destent.pain_finished=srcent.pain_finished;
	QSETF(destent, fld::pain_finished, 377751, E(srcent)->pain_finished);
	// destent.invincible_finished=srcent.invincible_finished;
	QSETF(destent, fld::invincible_finished, 377754, E(srcent)->invincible_finished);
	// destent.invisible_finished=srcent.invisible_finished;
	QSETF(destent, fld::invisible_finished, 377757, E(srcent)->invisible_finished);
	// destent.super_damage_finished=srcent.super_damage_finished;
	QSETF(destent, fld::super_damage_finished, 377760, E(srcent)->super_damage_finished);
	// destent.radsuit_finished=srcent.radsuit_finished;
	QSETF(destent, fld::radsuit_finished, 377763, E(srcent)->radsuit_finished);
	// destent.invincible_time=srcent.invincible_time;
	QSETF(destent, fld::invincible_time, 377766, E(srcent)->invincible_time);
	// destent.invincible_sound=srcent.invincible_sound;
	QSETF(destent, fld::invincible_sound, 377769, E(srcent)->invincible_sound);
	// destent.invisible_time=srcent.invisible_time;
	QSETF(destent, fld::invisible_time, 377772, E(srcent)->invisible_time);
	// destent.invisible_sound=srcent.invisible_sound;
	QSETF(destent, fld::invisible_sound, 377775, E(srcent)->invisible_sound);
	// destent.super_time=srcent.super_time;
	QSETF(destent, fld::super_time, 377778, E(srcent)->super_time);
	// destent.super_sound=srcent.super_sound;
	QSETF(destent, fld::super_sound, 377781, E(srcent)->super_sound);
	// destent.rad_time=srcent.rad_time;
	QSETF(destent, fld::rad_time, 377784, E(srcent)->rad_time);
	// destent.fly_sound=srcent.fly_sound;
	QSETF(destent, fld::fly_sound, 377787, E(srcent)->fly_sound);
	// destent.axhitme=srcent.axhitme;
	QSETF(destent, fld::axhitme, 377790, E(srcent)->axhitme);
	// destent.show_hostile=srcent.show_hostile;
	QSETF(destent, fld::show_hostile, 377793, E(srcent)->show_hostile);
	// destent.jump_flag=srcent.jump_flag;
	QSETF(destent, fld::jump_flag, 377796, E(srcent)->jump_flag);
	// destent.swim_flag=srcent.swim_flag;
	QSETF(destent, fld::swim_flag, 377799, E(srcent)->swim_flag);
	// destent.air_finished=srcent.air_finished;
	QSETF(destent, fld::air_finished, 377802, E(srcent)->air_finished);
	// destent.bubble_count=srcent.bubble_count;
	QSETF(destent, fld::bubble_count, 377805, E(srcent)->bubble_count);
	// destent.deathtype=srcent.deathtype;
	QSETI(destent, fld::deathtype, 377808, E(srcent)->deathtype);
	// destent.mdl=srcent.mdl;
	QSETI(destent, fld::mdl, 377811, E(srcent)->mdl);
	// destent.mangle=srcent.mangle;
	QSETV3(destent, fld::mangle, 377814, E(srcent)->mangle);
	// destent.oldorigin=srcent.oldorigin;
	QSETV3(destent, fld::oldorigin, 377817, E(srcent)->oldorigin);
	// destent.t_length=srcent.t_length;
	QSETF(destent, fld::t_length, 377820, E(srcent)->t_length);
	// destent.t_width=srcent.t_width;
	QSETF(destent, fld::t_width, 377823, E(srcent)->t_width);
	// destent.dest=srcent.dest;
	QSETV3(destent, fld::dest, 377826, E(srcent)->dest);
	// destent.dest1=srcent.dest1;
	QSETV3(destent, fld::dest1, 377829, E(srcent)->dest1);
	// destent.dest2=srcent.dest2;
	QSETV3(destent, fld::dest2, 377832, E(srcent)->dest2);
	// destent.wait=srcent.wait;
	QSETF(destent, fld::wait, 377835, E(srcent)->wait);
	// destent.delay=srcent.delay;
	QSETF(destent, fld::delay, 377838, E(srcent)->delay);
	// destent.trigger_field=srcent.trigger_field;
	QSETI(destent, fld::trigger_field, 377841, E(srcent)->trigger_field);
	// destent.noise4=srcent.noise4;
	QSETI(destent, fld::noise4, 377844, E(srcent)->noise4);
	// destent.pausetime=srcent.pausetime;
	QSETF(destent, fld::pausetime, 377847, E(srcent)->pausetime);
	// destent.movetarget=srcent.movetarget;
	QSETI(destent, fld::movetarget, 377850, E(srcent)->movetarget);
	// destent.aflag=srcent.aflag;
	QSETF(destent, fld::aflag, 377853, E(srcent)->aflag);
	// destent.dmg=srcent.dmg;
	QSETF(destent, fld::dmg, 377856, E(srcent)->dmg);
	// destent.cnt=srcent.cnt;
	QSETF(destent, fld::cnt, 377859, E(srcent)->cnt);
	// destent.think1=srcent.think1;
	QSETI(destent, fld::think1, 377862, E(srcent)->think1);
	// destent.finaldest=srcent.finaldest;
	QSETV3(destent, fld::finaldest, 377865, E(srcent)->finaldest);
	// destent.finalangle=srcent.finalangle;
	QSETV3(destent, fld::finalangle, 377868, E(srcent)->finalangle);
	// destent.count=srcent.count;
	QSETF(destent, fld::count, 377871, E(srcent)->count);
	// destent.lip=srcent.lip;
	QSETF(destent, fld::lip, 377874, E(srcent)->lip);
	// destent.state=srcent.state;
	QSETF(destent, fld::state, 377877, E(srcent)->state);
	// destent.pos1=srcent.pos1;
	QSETV3(destent, fld::pos1, 377880, E(srcent)->pos1);
	// destent.pos2=srcent.pos2;
	QSETV3(destent, fld::pos2, 377883, E(srcent)->pos2);
	// destent.height=srcent.height;
	QSETF(destent, fld::height, 377886, E(srcent)->height);
	// destent.waitmin=srcent.waitmin;
	QSETF(destent, fld::waitmin, 377889, E(srcent)->waitmin);
	// destent.waitmax=srcent.waitmax;
	QSETF(destent, fld::waitmax, 377892, E(srcent)->waitmax);
	// destent.distance=srcent.distance;
	QSETF(destent, fld::distance, 377895, E(srcent)->distance);
	// destent.volume=srcent.volume;
	QSETF(destent, fld::volume, 377898, E(srcent)->volume);
	// destent.gorging=srcent.gorging;
	QSETF(destent, fld::gorging, 377901, E(srcent)->gorging);
	// destent.stoleweapon=srcent.stoleweapon;
	QSETF(destent, fld::stoleweapon, 377904, E(srcent)->stoleweapon);
	// destent.spawnfunction=srcent.spawnfunction;
	QSETI(destent, fld::spawnfunction, 377907, E(srcent)->spawnfunction);
	// destent.spawnthink=srcent.spawnthink;
	QSETI(destent, fld::spawnthink, 377910, E(srcent)->spawnthink);
	// destent.spawnmodel=srcent.spawnmodel;
	QSETI(destent, fld::spawnmodel, 377913, E(srcent)->spawnmodel);
	// destent.spawnsolidtype=srcent.spawnsolidtype;
	QSETF(destent, fld::spawnsolidtype, 377916, E(srcent)->spawnsolidtype);
	// destent.spawnmins=srcent.spawnmins;
	QSETV3(destent, fld::spawnmins, 377919, E(srcent)->spawnmins);
	// destent.spawnmaxs=srcent.spawnmaxs;
	QSETV3(destent, fld::spawnmaxs, 377922, E(srcent)->spawnmaxs);
	// destent.spawnclassname=srcent.spawnclassname;
	QSETI(destent, fld::spawnclassname, 377925, E(srcent)->spawnclassname);
	// };
	QCPP_LEAVE(); return;
}

// hip_subs.qc:211
glm::vec3 SUB_NormalizeAngles (glm::vec3 ang)
{
	QCPP_ENTERF(7096, 2);
	// while(ang_x > 360)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ang.x > 360.0f)) break;
		// ang_x = ang_x - 360;
		ang.x = ang.x - 360.0f;
	}
	// }
	// while(ang_x < 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ang.x < 0.0f)) break;
		// ang_x = ang_x + 360;
		ang.x = ang.x + 360.0f;
	}
	// }
	// while(ang_y > 360)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ang.y > 360.0f)) break;
		// ang_y = ang_y - 360;
		ang.y = ang.y - 360.0f;
	}
	// }
	// while(ang_y < 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ang.y < 0.0f)) break;
		// ang_y = ang_y + 360;
		ang.y = ang.y + 360.0f;
	}
	// }
	// while(ang_z > 360)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ang.z > 360.0f)) break;
		// ang_z = ang_z - 360;
		ang.z = ang.z - 360.0f;
	}
	// }
	// while(ang_z < 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ang.z < 0.0f)) break;
		// ang_z = ang_z + 360;
		ang.z = ang.z + 360.0f;
	}
	// }
	// return ang;
	return QRET(ang);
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
