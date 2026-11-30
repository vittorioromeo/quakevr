// ad_mon_boil.cpp -- the game code of QuakeC's ad/ad_mon_boil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_boil.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int use = 43;
constexpr int goalentity = 88;
constexpr int enemy = 75;
constexpr int ad_enemydist = 3518;
constexpr int waitmin = 537;
constexpr int nextthink = 46;
constexpr int ad_enemytarget = 3376;
constexpr int dmg = 518;
constexpr int pos1 = 530;
constexpr int max_health = 79;
constexpr int think = 44;
constexpr int mdl = 496;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_gibtype = 3819;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_gibondeath = 3777;
constexpr int ad_blockudeath = 3820;
constexpr int ad_death_dmg = 3499;
constexpr int ad_infightextra = 3529;
constexpr int ad_attack_instant = 3445;
constexpr int ad_deathstring = 3500;
constexpr int wait = 511;
constexpr int ad_randomskin = 3382;
constexpr int ad_brkvelbase = 3356;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_th_run = 3025;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_melee = 3027;
constexpr int ad_movespeed = 3089;
constexpr int spawnflags = 89;
constexpr int ad_angrytarget = 3523;
constexpr int ad_think1 = 3067;
constexpr int t_width = 501;
constexpr int angles_y = 20;
constexpr int movedir = 96;
constexpr int movedir_y = 97;
constexpr int angles = 19;
constexpr int origin = 10;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int checkclient = 16;
constexpr int findradius = 20;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_boil.qc:25
void ad_boil_stand1 ()
{
	QCPP_ENTERF(13017, 2);
	// void() ad_boil_stand1 = [ $stand1, ad_boil_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();}
	QCPP_STATE(0.0f, G->ad_boil_stand2);
	QCPP_CALL(550244, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(550245, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:26
void ad_boil_stand2 ()
{
	QCPP_ENTERF(13018, 2);
	// void() ad_boil_stand2 = [ $stand2, ad_boil_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_boil_stand3);
	QCPP_CALL(550248, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:27
void ad_boil_stand3 ()
{
	QCPP_ENTERF(13019, 2);
	// void() ad_boil_stand3 = [ $stand3, ad_boil_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_boil_stand4);
	QCPP_CALL(550251, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:28
void ad_boil_stand4 ()
{
	QCPP_ENTERF(13020, 2);
	// void() ad_boil_stand4 = [ $stand4, ad_boil_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_boil_stand5);
	QCPP_CALL(550254, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:29
void ad_boil_stand5 ()
{
	QCPP_ENTERF(13021, 2);
	// void() ad_boil_stand5 = [ $stand5, ad_boil_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_boil_stand6);
	QCPP_CALL(550257, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:30
void ad_boil_stand6 ()
{
	QCPP_ENTERF(13022, 2);
	// void() ad_boil_stand6 = [ $stand6, ad_boil_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_boil_stand7);
	QCPP_CALL(550260, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:31
void ad_boil_stand7 ()
{
	QCPP_ENTERF(13023, 2);
	// void() ad_boil_stand7 = [ $stand7, ad_boil_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_boil_stand8);
	QCPP_CALL(550263, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:32
void ad_boil_stand8 ()
{
	QCPP_ENTERF(13024, 2);
	// void() ad_boil_stand8 = [ $stand8, ad_boil_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_boil_stand9);
	QCPP_CALL(550266, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:33
void ad_boil_stand9 ()
{
	QCPP_ENTERF(13025, 2);
	// void() ad_boil_stand9 = [ $stand9, ad_boil_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_boil_stand10);
	QCPP_CALL(550269, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:34
void ad_boil_stand10 ()
{
	QCPP_ENTERF(13026, 2);
	// void() ad_boil_stand10 = [ $stand10, ad_boil_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_boil_stand11);
	QCPP_CALL(550272, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:35
void ad_boil_stand11 ()
{
	QCPP_ENTERF(13027, 2);
	// void() ad_boil_stand11 = [ $stand11, ad_boil_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_boil_stand12);
	QCPP_CALL(550275, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:36
void ad_boil_stand12 ()
{
	QCPP_ENTERF(13028, 2);
	// void() ad_boil_stand12 = [ $stand12, ad_boil_stand13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_boil_stand13);
	QCPP_CALL(550278, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:37
void ad_boil_stand13 ()
{
	QCPP_ENTERF(13029, 2);
	// void() ad_boil_stand13 = [ $stand13, ad_boil_stand14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_boil_stand14);
	QCPP_CALL(550281, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:38
void ad_boil_stand14 ()
{
	QCPP_ENTERF(13030, 2);
	// void() ad_boil_stand14 = [ $stand14, ad_boil_stand15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_boil_stand15);
	QCPP_CALL(550284, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:39
void ad_boil_stand15 ()
{
	QCPP_ENTERF(13031, 2);
	// void() ad_boil_stand15 = [ $stand15, ad_boil_stand16 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_boil_stand16);
	QCPP_CALL(550287, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:40
void ad_boil_stand16 ()
{
	QCPP_ENTERF(13032, 2);
	// void() ad_boil_stand16 = [ $stand16, ad_boil_stand1 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_boil_stand1);
	QCPP_CALL(550290, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:43
void ad_boil_walk1 ()
{
	QCPP_ENTERF(13033, 2);
	// void() ad_boil_walk1 = [ $walk1, ad_boil_walk2 ] {
	QCPP_STATE(16.0f, G->ad_boil_walk2);
	// ad_monster_idle_sound(); ad_ai_walk(0);};
	QCPP_CALL(550293, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(550295, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:45
void ad_boil_walk2 ()
{
	QCPP_ENTERF(13034, 3);
	// void() ad_boil_walk2 = [ $walk2, ad_boil_walk3 ] {ad_monster_footstep(ad_TRUE);ad_ai_walk(3);};
	QCPP_STATE(17.0f, G->ad_boil_walk3);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(550299, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(550301, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:46
void ad_boil_walk3 ()
{
	QCPP_ENTERF(13035, 3);
	// void() ad_boil_walk3 = [ $walk3, ad_boil_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(18.0f, G->ad_boil_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(550305, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:47
void ad_boil_walk4 ()
{
	QCPP_ENTERF(13036, 3);
	// void() ad_boil_walk4 = [ $walk4, ad_boil_walk5 ] {ad_ai_walk(3);};
	QCPP_STATE(19.0f, G->ad_boil_walk5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(550309, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:48
void ad_boil_walk5 ()
{
	QCPP_ENTERF(13037, 3);
	// void() ad_boil_walk5 = [ $walk5, ad_boil_walk6 ] {ad_ai_walk(3);};
	QCPP_STATE(20.0f, G->ad_boil_walk6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(550313, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:49
void ad_boil_walk6 ()
{
	QCPP_ENTERF(13038, 3);
	// void() ad_boil_walk6 = [ $walk6, ad_boil_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(21.0f, G->ad_boil_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(550317, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:50
void ad_boil_walk7 ()
{
	QCPP_ENTERF(13039, 3);
	// void() ad_boil_walk7 = [ $walk7, ad_boil_walk8 ] {ad_ai_walk(1);};
	QCPP_STATE(22.0f, G->ad_boil_walk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(550321, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:51
void ad_boil_walk8 ()
{
	QCPP_ENTERF(13040, 3);
	// void() ad_boil_walk8 = [ $walk8, ad_boil_walk9 ] {ad_ai_walk(2);};
	QCPP_STATE(23.0f, G->ad_boil_walk9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(550325, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:53
void ad_boil_walk9 ()
{
	QCPP_ENTERF(13041, 3);
	// void() ad_boil_walk9 = [ $walk9, ad_boil_walk10 ] {ad_ai_walk(0);};
	QCPP_STATE(24.0f, G->ad_boil_walk10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(550329, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:54
void ad_boil_walk10 ()
{
	QCPP_ENTERF(13042, 3);
	// void() ad_boil_walk10 = [ $walk10, ad_boil_walk11 ] {ad_monster_footstep(ad_TRUE);ad_ai_walk(3);};
	QCPP_STATE(25.0f, G->ad_boil_walk11);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(550333, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(550335, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:55
void ad_boil_walk11 ()
{
	QCPP_ENTERF(13043, 3);
	// void() ad_boil_walk11 = [ $walk11, ad_boil_walk12 ] {ad_ai_walk(1);};
	QCPP_STATE(26.0f, G->ad_boil_walk12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(550339, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:56
void ad_boil_walk12 ()
{
	QCPP_ENTERF(13044, 3);
	// void() ad_boil_walk12 = [ $walk12, ad_boil_walk13 ] {ad_ai_walk(2);};
	QCPP_STATE(27.0f, G->ad_boil_walk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(550343, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:57
void ad_boil_walk13 ()
{
	QCPP_ENTERF(13045, 3);
	// void() ad_boil_walk13 = [ $walk13, ad_boil_walk14 ] {ad_ai_walk(3);};
	QCPP_STATE(28.0f, G->ad_boil_walk14);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(550347, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:58
void ad_boil_walk14 ()
{
	QCPP_ENTERF(13046, 3);
	// void() ad_boil_walk14 = [ $walk14, ad_boil_walk15 ] {ad_ai_walk(3);};
	QCPP_STATE(29.0f, G->ad_boil_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(550351, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:59
void ad_boil_walk15 ()
{
	QCPP_ENTERF(13047, 3);
	// void() ad_boil_walk15 = [ $walk15, ad_boil_walk16 ] {ad_ai_walk(2);};
	QCPP_STATE(30.0f, G->ad_boil_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(550355, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:60
void ad_boil_walk16 ()
{
	QCPP_ENTERF(13048, 3);
	// void() ad_boil_walk16 = [ $walk16, ad_boil_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(31.0f, G->ad_boil_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(550359, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:75
void ad_boil_run1 ()
{
	QCPP_ENTERF(13049, 3);
	// void() ad_boil_run1 = [ $run1, ad_boil_run2 ] {ad_monster_footstep(ad_TRUE);ad_ai_run(4);};
	QCPP_STATE(32.0f, G->ad_boil_run2);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(550363, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(550365, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:76
void ad_boil_run2 ()
{
	QCPP_ENTERF(13050, 2);
	// void() ad_boil_run2 = [ $run2, ad_boil_run3 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	QCPP_STATE(33.0f, G->ad_boil_run3);
	QCPP_CALL(550368, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(550370, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:77
void ad_boil_run3 ()
{
	QCPP_ENTERF(13051, 3);
	// void() ad_boil_run3 = [ $run3, ad_boil_run4 ] {ad_ai_run(8);};
	QCPP_STATE(34.0f, G->ad_boil_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(550374, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:78
void ad_boil_run4 ()
{
	QCPP_ENTERF(13052, 3);
	// void() ad_boil_run4 = [ $run4, ad_boil_run5 ] {ad_ai_run(4);};
	QCPP_STATE(35.0f, G->ad_boil_run5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(550378, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:79
void ad_boil_run5 ()
{
	QCPP_ENTERF(13053, 3);
	// void() ad_boil_run5 = [ $run5, ad_boil_run6 ] {ad_monster_footstep(ad_TRUE);ad_ai_run(4);};
	QCPP_STATE(36.0f, G->ad_boil_run6);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(550382, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(550384, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:80
void ad_boil_run6 ()
{
	QCPP_ENTERF(13054, 3);
	// void() ad_boil_run6 = [ $run6, ad_boil_run7 ] {ad_ai_run(16);};
	QCPP_STATE(37.0f, G->ad_boil_run7);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(550388, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:81
void ad_boil_run7 ()
{
	QCPP_ENTERF(13055, 3);
	// void() ad_boil_run7 = [ $run7, ad_boil_run8 ] {ad_ai_run(8);};
	QCPP_STATE(38.0f, G->ad_boil_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(550392, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:82
void ad_boil_run8 ()
{
	QCPP_ENTERF(13056, 3);
	// void() ad_boil_run8 = [ $run8, ad_boil_run1 ] {ad_ai_run(4);};
	QCPP_STATE(39.0f, G->ad_boil_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(550396, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:87
void ad_boil_expl1 ()
{
	QCPP_ENTERF(13057, 2);
	// void() ad_boil_expl1 = [ $explode1, ad_boil_expl2 ] {ad_ai_face();
	QCPP_STATE(40.0f, G->ad_boil_expl2);
	QCPP_CALL(550399, 0, qct::ad_ai_face);
	// sound (self, ad_CHAN_VOICE, "zombie/boil_windup.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(68865, "zombie/boil_windup.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(550405, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:89
void ad_boil_expl2 ()
{
	QCPP_ENTERF(13058, 2);
	// void() ad_boil_expl2 = [ $explode2, ad_boil_expl3 ] {ad_ai_face();};
	QCPP_STATE(41.0f, G->ad_boil_expl3);
	QCPP_CALL(550408, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:90
void ad_boil_expl3 ()
{
	QCPP_ENTERF(13059, 2);
	// void() ad_boil_expl3 = [ $explode3, ad_boil_expl4 ] {ad_ai_face();};
	QCPP_STATE(42.0f, G->ad_boil_expl4);
	QCPP_CALL(550411, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:91
void ad_boil_expl4 ()
{
	QCPP_ENTERF(13060, 2);
	// void() ad_boil_expl4 = [ $explode4, ad_boil_expl5 ] {ad_ai_face();};
	QCPP_STATE(43.0f, G->ad_boil_expl5);
	QCPP_CALL(550414, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:92
void ad_boil_expl5 ()
{
	QCPP_ENTERF(13061, 2);
	// void() ad_boil_expl5 = [ $explode5, ad_boil_expl6 ] {ad_ai_face();};
	QCPP_STATE(44.0f, G->ad_boil_expl6);
	QCPP_CALL(550417, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:93
void ad_boil_expl6 ()
{
	QCPP_ENTERF(13062, 2);
	// void() ad_boil_expl6 = [ $explode6, ad_boil_expl7 ] {ad_ai_face();};
	QCPP_STATE(45.0f, G->ad_boil_expl7);
	QCPP_CALL(550420, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:94
void ad_boil_expl7 ()
{
	QCPP_ENTERF(13063, 2);
	// void() ad_boil_expl7 = [ $explode7, ad_boil_expl8 ] {ad_ai_face();};
	QCPP_STATE(46.0f, G->ad_boil_expl8);
	QCPP_CALL(550423, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:95
void ad_boil_expl8 ()
{
	QCPP_ENTERF(13064, 2);
	// void() ad_boil_expl8 = [ $explode8, ad_boil_expl9 ] {ad_ai_face();};
	QCPP_STATE(47.0f, G->ad_boil_expl9);
	QCPP_CALL(550426, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:96
void ad_boil_expl9 ()
{
	QCPP_ENTERF(13065, 9);
	// void() ad_boil_expl9 = [ $explode9, ad_boil_expl9 ] {
	QCPP_STATE(48.0f, G->ad_boil_expl9);
	// ad_T_Damage (self, self, self, self.health+1, ad_NOARMOR);
	qc::ad_T_Damage(G->self, G->self, G->self, E(G->self)->health + 1.0f, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:104
void ad_boil_suicide ()
{
	QCPP_ENTERF(13066, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;
	QSETI(G->self, fld::use, 550442, G->ad_SUB_Null);
	// ad_T_Damage (self, self, self.enemy, self.health+1, ad_NOARMOR);
	qc::ad_T_Damage(G->self, G->self, QI(QF(E(G->self)->enemy)), E(G->self)->health + 1.0f, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:113
void ad_boil_checktarget ()
{
	QCPP_ENTERF(13067, 7);
	int ad_client;
	// self.enemy = self.goalentity = world;
	QSETI(G->self, fld::goalentity, 550453, G->world);
	QSETI(G->self, fld::enemy, 550455, G->world);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_DONE(); return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		QCPP_DONE(); return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		QCPP_DONE(); return;
	}
	// ad_client = checkclient ();
	ad_client = QBUILTINI(qb::checkclient);
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		I(OFS_RETURN) = I(616); QCPP_LEAVE(); return;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_DONE(); return;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E(ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QCPP_DONE(); return;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E(ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		QCPP_DONE(); return;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible(ad_client);
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		QCPP_DONE(); return;
	}
	// self.enemy = ad_client;
	QSETI(G->self, fld::enemy, 550490, ad_client);
	// self.ad_enemydist = ad_range_distance(ad_client, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(ad_client, G->cVR_OffHand);
	QSETF(G->self, fld::ad_enemydist, 550495, F(OFS_RETURN));
	// if (self.ad_enemydist < self.t_width) self.ad_th_melee();
	if (E(G->self)->ad_enemydist < E(G->self)->t_width)
	{
		QCALLD(E(G->self)->ad_th_melee);
	}
	// };
	QCPP_DONE(); return;
}

// ad/ad_mon_boil.qc:147
void ad_boil_squirtblood ()
{
	QCPP_ENTERF(13068, 3);
	float t0;
	// if (self.waitmin < time) {
	if (E(G->self)->waitmin < G->time)
	{
		// self.waitmin = time + self.wait + random() * self.wait;
		t0 = G->time + E(G->self)->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
		QSETF(G->self, fld::waitmin, 550513, t0);
		// sound (self, ad_CHAN_WEAPON, "zombie/boil_squirt.wav", 1, ad_ATTN_IDLE);
		qc::sound(G->self, G->TRUE_, QSTR(68866, "zombie/boil_squirt.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// ad_SpawnProjectileMeat(self,self.origin,self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileMeat(G->self, E(G->self)->origin, E(G->self)->ad_brkvelbase.x, E(G->self)->ad_brkvelbase.y, E(G->self)->ad_brkvelbase.z);
		// if (random() < 0.25) ad_SpawnProjectileMeat(self,self.origin,self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		t0 = qbi::random() < 0.25f;
		if (QI(t0))
		{
			qc::ad_SpawnProjectileMeat(G->self, E(G->self)->origin, E(G->self)->ad_brkvelbase.x, E(G->self)->ad_brkvelbase.y, E(G->self)->ad_brkvelbase.z);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:159
void ad_boil_hoba1 ()
{
	QCPP_ENTERF(13069, 3);
	float t0, t1;
	// void() ad_boil_hoba1 = [ $hobA1, ad_boil_hoba2 ] {
	QCPP_STATE(49.0f, G->ad_boil_hoba2);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 550542, t0);
	// ad_monster_idle_sound();ad_boil_squirtblood();ad_boil_checktarget();
	qc::ad_monster_idle_sound();
	qc::ad_boil_squirtblood();
	qc::ad_boil_checktarget();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:163
void ad_boil_hoba2 ()
{
	QCPP_ENTERF(13070, 2);
	// void() ad_boil_hoba2 = [ $hobA2, ad_boil_hoba3 ] {ad_boil_checktarget();};
	QCPP_STATE(50.0f, G->ad_boil_hoba3);
	QCPP_CALL(550549, 0, qct::ad_boil_checktarget);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:164
void ad_boil_hoba3 ()
{
	QCPP_ENTERF(13071, 3);
	float t0, t1;
	// void() ad_boil_hoba3 = [ $hobA3, ad_boil_hoba4 ] {
	QCPP_STATE(51.0f, G->ad_boil_hoba4);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 550556, t0);
	// ad_boil_checktarget();};
	qc::ad_boil_checktarget();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:167
void ad_boil_hoba4 ()
{
	QCPP_ENTERF(13072, 2);
	// void() ad_boil_hoba4 = [ $hobA2, ad_boil_hoba1 ] {ad_boil_checktarget();};
	QCPP_STATE(50.0f, G->ad_boil_hoba1);
	QCPP_CALL(550561, 0, qct::ad_boil_checktarget);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:170
void ad_boil_HexpA1 ()
{
	QCPP_ENTERF(13073, 7);
	// void() ad_boil_HexpA1 = [ $hobA2, ad_boil_HexpA2 ] {
	QCPP_STATE(50.0f, G->ad_boil_HexpA2);
	// sound (self, ad_CHAN_VOICE, "zombie/boil_windup.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(68865, "zombie/boil_windup.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(550569, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:172
void ad_boil_HexpA2 ()
{
	QCPP_ENTERF(13074, 2);
	// void() ad_boil_HexpA2 = [ $hobA3, ad_boil_HexpA3 ] {};
	QCPP_STATE(51.0f, G->ad_boil_HexpA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:173
void ad_boil_HexpA3 ()
{
	QCPP_ENTERF(13075, 2);
	// void() ad_boil_HexpA3 = [ $hobA4, ad_boil_HexpA4 ] {};
	QCPP_STATE(52.0f, G->ad_boil_HexpA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:174
void ad_boil_HexpA4 ()
{
	QCPP_ENTERF(13076, 2);
	// void() ad_boil_HexpA4 = [ $hobA5, ad_boil_HexpA5 ] {};
	QCPP_STATE(53.0f, G->ad_boil_HexpA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:175
void ad_boil_HexpA5 ()
{
	QCPP_ENTERF(13077, 2);
	// void() ad_boil_HexpA5 = [ $hobA6, ad_boil_HexpA6 ] {};
	QCPP_STATE(54.0f, G->ad_boil_HexpA6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:176
void ad_boil_HexpA6 ()
{
	QCPP_ENTERF(13078, 2);
	// void() ad_boil_HexpA6 = [ $hobA7, ad_boil_HexpA7 ] {};
	QCPP_STATE(55.0f, G->ad_boil_HexpA7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:177
void ad_boil_HexpA7 ()
{
	QCPP_ENTERF(13079, 2);
	// void() ad_boil_HexpA7 = [ $hobA8, ad_boil_HexpA8 ] {};
	QCPP_STATE(56.0f, G->ad_boil_HexpA8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:178
void ad_boil_HexpA8 ()
{
	QCPP_ENTERF(13080, 2);
	// void() ad_boil_HexpA8 = [ $hobA9, ad_boil_HexpA9 ] {};
	QCPP_STATE(57.0f, G->ad_boil_HexpA9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:179
void ad_boil_HexpA9 ()
{
	QCPP_ENTERF(13081, 2);
	// void() ad_boil_HexpA9 = [ $hobA10, ad_boil_HexpA9 ] {ad_boil_suicide();};
	QCPP_STATE(58.0f, G->ad_boil_HexpA9);
	QCPP_CALL(550586, 0, qct::ad_boil_suicide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:182
void ad_boil_hobb1 ()
{
	QCPP_ENTERF(13082, 3);
	float t0, t1;
	// void() ad_boil_hobb1 = [ $hobB1, ad_boil_hobb2 ] {
	QCPP_STATE(59.0f, G->ad_boil_hobb2);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 550593, t0);
	// ad_monster_idle_sound();ad_boil_squirtblood();ad_boil_checktarget();
	qc::ad_monster_idle_sound();
	qc::ad_boil_squirtblood();
	qc::ad_boil_checktarget();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:186
void ad_boil_hobb2 ()
{
	QCPP_ENTERF(13083, 2);
	// void() ad_boil_hobb2 = [ $hobB2, ad_boil_hobb3 ] {ad_boil_checktarget();};
	QCPP_STATE(60.0f, G->ad_boil_hobb3);
	QCPP_CALL(550600, 0, qct::ad_boil_checktarget);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:187
void ad_boil_hobb3 ()
{
	QCPP_ENTERF(13084, 3);
	float t0, t1;
	// void() ad_boil_hobb3 = [ $hobB3, ad_boil_hobb4 ] {
	QCPP_STATE(61.0f, G->ad_boil_hobb4);
	// self.nextthink = self.nextthink + random()*0.2;
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 550607, t0);
	// ad_boil_checktarget();};
	qc::ad_boil_checktarget();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:190
void ad_boil_hobb4 ()
{
	QCPP_ENTERF(13085, 2);
	// void() ad_boil_hobb4 = [ $hobB2, ad_boil_hobb1 ] {ad_boil_checktarget();};
	QCPP_STATE(60.0f, G->ad_boil_hobb1);
	QCPP_CALL(550612, 0, qct::ad_boil_checktarget);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:193
void ad_boil_HexpB1 ()
{
	QCPP_ENTERF(13086, 7);
	// void() ad_boil_HexpB1 = [ $hobB2, ad_boil_HexpB2 ] {
	QCPP_STATE(60.0f, G->ad_boil_HexpB2);
	// sound (self, ad_CHAN_VOICE, "zombie/boil_windup.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(68865, "zombie/boil_windup.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(550620, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:195
void ad_boil_HexpB2 ()
{
	QCPP_ENTERF(13087, 2);
	// void() ad_boil_HexpB2 = [ $hobB3, ad_boil_HexpB3 ] {};
	QCPP_STATE(61.0f, G->ad_boil_HexpB3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:196
void ad_boil_HexpB3 ()
{
	QCPP_ENTERF(13088, 2);
	// void() ad_boil_HexpB3 = [ $hobB4, ad_boil_HexpB4 ] {};
	QCPP_STATE(62.0f, G->ad_boil_HexpB4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:197
void ad_boil_HexpB4 ()
{
	QCPP_ENTERF(13089, 2);
	// void() ad_boil_HexpB4 = [ $hobB5, ad_boil_HexpB5 ] {};
	QCPP_STATE(63.0f, G->ad_boil_HexpB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:198
void ad_boil_HexpB5 ()
{
	QCPP_ENTERF(13090, 2);
	// void() ad_boil_HexpB5 = [ $hobB6, ad_boil_HexpB6 ] {};
	QCPP_STATE(64.0f, G->ad_boil_HexpB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:199
void ad_boil_HexpB6 ()
{
	QCPP_ENTERF(13091, 2);
	// void() ad_boil_HexpB6 = [ $hobB7, ad_boil_HexpB7 ] {};
	QCPP_STATE(65.0f, G->ad_boil_HexpB7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:200
void ad_boil_HexpB7 ()
{
	QCPP_ENTERF(13092, 2);
	// void() ad_boil_HexpB7 = [ $hobB8, ad_boil_HexpB8 ] {};
	QCPP_STATE(66.0f, G->ad_boil_HexpB8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:201
void ad_boil_HexpB8 ()
{
	QCPP_ENTERF(13093, 2);
	// void() ad_boil_HexpB8 = [ $hobB9, ad_boil_HexpB9 ] {};
	QCPP_STATE(67.0f, G->ad_boil_HexpB9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:202
void ad_boil_HexpB9 ()
{
	QCPP_ENTERF(13094, 2);
	// void() ad_boil_HexpB9 = [ $hobB10, ad_boil_HexpB9 ] {ad_boil_suicide();};
	QCPP_STATE(68.0f, G->ad_boil_HexpB9);
	QCPP_CALL(550637, 0, qct::ad_boil_suicide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:208
void ad_boil_pain (int, int, float)
{
	QCPP_ENTERF(13095, 5);
	bool t0;
	// ad_SpawnProjectileSmoke(self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, E(G->self)->ad_brkvelbase.x, E(G->self)->ad_brkvelbase.y, E(G->self)->ad_brkvelbase.z);
	// ad_SpawnProjectileMeat(self,self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
	qc::ad_SpawnProjectileMeat(G->self, E(G->self)->origin, E(G->self)->ad_brkvelbase.x, E(G->self)->ad_brkvelbase.y, E(G->self)->ad_brkvelbase.z);
	// if (random() < 0.5) {
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		// ad_SpawnProjectileSmoke(self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, E(G->self)->ad_brkvelbase.x, E(G->self)->ad_brkvelbase.y, E(G->self)->ad_brkvelbase.z);
		// ad_SpawnProjectileMeat(self,self.origin, self.ad_brkvelbase_x, self.ad_brkvelbase_y, self.ad_brkvelbase_z);
		qc::ad_SpawnProjectileMeat(G->self, E(G->self)->origin, E(G->self)->ad_brkvelbase.x, E(G->self)->ad_brkvelbase.y, E(G->self)->ad_brkvelbase.z);
	}
	// return;
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:223
void ad_boil_explode ()
{
	QCPP_ENTERF(13096, 5);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1;
	// self.ad_enemytarget = findradius(self.origin, self.ad_death_dmg+40);
	QBUILTIN(qb::findradius, E(G->self)->origin, E(G->self)->ad_death_dmg + 40.0f);
	QSETI(G->self, fld::ad_enemytarget, 550670, I(OFS_RETURN));
	// while(self.ad_enemytarget) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->ad_enemytarget) break;
		// if (self.ad_enemytarget != world && self.ad_enemytarget != self && self.ad_enemytarget.ad_bossflag == 0) {
		t0 = E(G->self)->ad_enemytarget != G->world;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_enemytarget != G->self);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(E(G->self)->ad_enemytarget)->ad_bossflag == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// if (ad_ai_foundbreakable(self.enemy, self.ad_enemytarget,ad_TRUE) &&
			t0 = qc::ad_ai_foundbreakable(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->ad_enemytarget)), G->TRUE_);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				// self.ad_enemytarget.ad_brktrigmissile != 0) {
				t1 = QI(E(E(G->self)->ad_enemytarget)->ad_brktrigmissile != 0.0f);
			}
			if (t0 && QF(t1))
			{
				// ad_trigger_ent(self.ad_enemytarget, self.enemy);
				qc::ad_trigger_ent(QI(QF(E(G->self)->ad_enemytarget)), QI(QF(E(G->self)->enemy)));
				// else {
				// if (self.ad_enemytarget.takedamage > 0 && self.ad_enemytarget.ad_noradiusdmg == 0) {
			}
			else
			{
				t0 = E(E(G->self)->ad_enemytarget)->takedamage > 0.0f;
				if (QI(t0))
				{
					t1 = QI(E(E(G->self)->ad_enemytarget)->ad_noradiusdmg == 0.0f);
				}
				if (t0 && QF(t1))
				{
					// if (self.ad_enemytarget.flags & ad_FL_MONSTER)
					if ((float)((int)E(E(G->self)->ad_enemytarget)->flags & (int)G->FL_MONSTER_) != 0.0f)
					{
						// self.dmg = self.ad_death_dmg * self.ad_infightextra;
						t0 = E(G->self)->ad_death_dmg * E(G->self)->ad_infightextra;
						t1 = QCPP_ADDRESS(G->self, fld::dmg, 550719);
						QCPP_STOREP(t1, QI(t0));
						// else {
						// self.pos1 = self.ad_enemytarget.origin + (self.ad_enemytarget.mins + self.ad_enemytarget.maxs)*0.5;
					}
					else
					{
						v0 = E(E(G->self)->ad_enemytarget)->origin;
						v1 = E(E(G->self)->ad_enemytarget)->mins;
						v0 = v0 + ((v1 + E(E(G->self)->ad_enemytarget)->maxs) * 0.5f);
						QSETV3(G->self, fld::pos1, 550731, v0);
						// self.dmg = 0.5*vlen (self.origin - self.pos1);
						t0 = 0.5f * qbi::vlen(E(G->self)->origin - E(G->self)->pos1);
						QSETF(G->self, fld::dmg, 550738, t0);
						// if (self.dmg < 0) self.dmg = 0;
						if (E(G->self)->dmg < 0.0f)
						{
							QSETF(G->self, fld::dmg, 550743, 0.0f);
						}
						// self.dmg = self.ad_death_dmg - self.dmg;
						t0 = E(G->self)->ad_death_dmg - E(G->self)->dmg;
						t1 = QCPP_ADDRESS(G->self, fld::dmg, 550748);
						QCPP_STOREP(t1, QI(t0));
						// if (self.dmg > 0 && self.ad_enemytarget.health > 0) {
					}
					t0 = E(G->self)->dmg > 0.0f;
					if (QI(t0))
					{
						t1 = QI(E(E(G->self)->ad_enemytarget)->health > 0.0f);
					}
					if (t0 && QF(t1))
					{
						// if (ad_CanDamage (self.ad_enemytarget, self))
						t0 = qc::ad_CanDamage(QI(QF(E(G->self)->ad_enemytarget)), G->self) != 0.0f;
						if (QI(t0))
						{
							// ad_T_Damage (self.ad_enemytarget, self, self.enemy, self.dmg, ad_DAMARMOR);
							qc::ad_T_Damage(QI(QF(E(G->self)->ad_enemytarget)), G->self, QI(QF(E(G->self)->enemy)), E(G->self)->dmg, G->TRUE_);
						}
						// if (self.dmg > 0 && self.ad_poisonous == ad_TRUE) ad_PoisonDeBuff(self.ad_enemytarget);
						t0 = E(G->self)->dmg > 0.0f;
						if (QI(t0))
						{
							t1 = QI(E(G->self)->ad_poisonous == G->TRUE_);
						}
						if (t0 && QF(t1))
						{
							qc::ad_PoisonDeBuff(QI(QF(E(G->self)->ad_enemytarget)));
						}
						// self.ad_enemytarget = self.ad_enemytarget.chain;
					}
				}
			}
		}
		t1 = QCPP_ADDRESS(G->self, fld::ad_enemytarget, 550780);
		QCPP_STOREP(t1, E(E(G->self)->ad_enemytarget)->chain);
	}
	// }
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
		qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// WriteByte (ad_MSG_BROADCAST, 51);
		qc::WriteByte(G->cVR_OffHand, 51.0f);
		// WriteByte (ad_MSG_BROADCAST, 8);
		qc::WriteByte(G->cVR_OffHand, 8.0f);
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// if (self.healamount > 0) ad_DropHealthpack();
	}
	if (E(G->self)->healamount > 0.0f)
	{
		qc::ad_DropHealthpack();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:327
void ad_boil_die ()
{
	QCPP_ENTERF(13097, 3);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 550828, G->CONTENT_WATER_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound (self, ad_CHAN_AUTO, "zombie/boil_explode.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->cVR_OffHand, QSTR(68867, "zombie/boil_explode.wav"), 1.0f, G->TRUE_);
	// self.think = ad_boil_explode;
	QSETI(G->self, fld::think, 550837, G->ad_boil_explode);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 550840, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_boil.qc:345
void ad_monster_boil ()
{
	QCPP_ENTERF(13098, 1);
	float t0, t1;
	glm::vec3 v0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_boil.mdl";
	QSETI(G->self, fld::mdl, 550847, QSTR(68868, "progs/mon_boil.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_idle_sound = "zombie/boil_idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 550851, QSTR(68869, "zombie/boil_idle1.wav"));
	// self.ad_idle_sound2 = "zombie/boil_idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 550853, QSTR(68870, "zombie/boil_idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// self.ad_sight_sound = "zombie/boil_sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 550859, QSTR(68871, "zombie/boil_sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.ad_pain_sound = ad_SOUND_EMPTY;
	QSETI(G->self, fld::ad_pain_sound, 550863, G->ad_SOUND_EMPTY);
	// precache_sound ("zombie/boil_squirt.wav");
	QBUILTIN(qb::precache_sound, QSTR(68866, "zombie/boil_squirt.wav"));
	// precache_sound ("zombie/boil_windup.wav");
	QBUILTIN(qb::precache_sound, QSTR(68865, "zombie/boil_windup.wav"));
	// precache_sound ("zombie/boil_explode.wav");
	QBUILTIN(qb::precache_sound, QSTR(68867, "zombie/boil_explode.wav"));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 550875, G->MOVETYPE_BOUNCE_);
	}
	// if (self.healamount > 0) ad_CacheHealthpacks();
	if (E(G->self)->healamount > 0.0f)
	{
		qc::ad_CacheHealthpacks();
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 550881, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 550883, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 550888, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 40;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 550893, 40.0f);
	}
	// self.ad_gibhealth = -60;    // Never used
	QSETF(G->self, fld::ad_gibhealth, 550895, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one piece
	QSETF(G->self, fld::ad_gibbed, 550897, 0.0f);
	// self.ad_pain_flinch = 10;    // Has gib splash
	QSETF(G->self, fld::ad_pain_flinch, 550899, 10.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet
	QSETF(G->self, fld::ad_steptype, 550901, G->TRUE_);
	// self.ad_gibondeath = ad_TRUE;    // Always blow up!
	QSETF(G->self, fld::ad_gibondeath, 550903, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 550905, G->TRUE_);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_BOIL;
	if (E(G->self)->ad_death_dmg < 1.0f)
	{
		QSETF(G->self, fld::ad_death_dmg, 550910, G->VR_PROP_BREAK_HEALTH_);
	}
	// if (self.ad_infightextra < 1) self.ad_infightextra = 16;
	if (E(G->self)->ad_infightextra < 1.0f)
	{
		QSETF(G->self, fld::ad_infightextra, 550915, 16.0f);
	}
	// self.ad_attack_instant = 1;   // Start moving right away
	QSETF(G->self, fld::ad_attack_instant, 550917, 1.0f);
	// self.ad_deathstring = " was blown away by a Boil\n";
	QSETI(G->self, fld::ad_deathstring, 550919, QSTR(68872, " was blown away by a Boil\n"));
	// if (self.wait < 1) self.wait = 4;
	if (E(G->self)->wait < 1.0f)
	{
		QSETF(G->self, fld::wait, 550924, 4.0f);
	}
	// self.waitmin = time + self.wait + random() * self.wait;
	t0 = G->time + E(G->self)->wait;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
	QSETF(G->self, fld::waitmin, 550932, t0);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI(E(G->self)->ad_exactskin))
	{
		QSETF(G->self, fld::ad_randomskin, 550936, 4.0f);
	}
	// self.ad_brkvelbase = '200 50 150';
	QSETV3(G->self, fld::ad_brkvelbase, 550938, glm::vec3(200.0f, 50.0f, 150.0f));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 550940, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 550942, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 550944, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 550946, 0.0f);
	// self.ad_th_checkattack = ad_BoilCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 550948, G->ad_BoilCheckAttack);
	// self.ad_th_pain = ad_boil_pain;
	QSETI(G->self, fld::ad_th_pain, 550950, G->ad_boil_pain);
	// self.ad_th_die = ad_boil_die;
	QSETI(G->self, fld::ad_th_die, 550952, G->ad_boil_die);
	// self.ad_classtype = ad_CT_MONBOIL;
	QSETF(G->self, fld::ad_classtype, 550954, G->ad_CT_MONBOIL);
	// self.ad_classgroup = ad_CG_SPAWN;
	QSETF(G->self, fld::ad_classgroup, 550956, G->ad_CG_SPAWN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 550958, G->TRUE_);
	// if (self.spawnflags & ( ad_MON_BOIL_HOBBLED | ad_MON_BOIL_HANGING)) {
	if ((float)((int)E(G->self)->spawnflags & (int)6.0f) != 0.0f)
	{
		// if (random() < 0.5) {
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_boil_hoba1;
			QSETI(G->self, fld::ad_th_run, 550967, G->ad_boil_hoba1);
			QSETI(G->self, fld::ad_th_walk, 550969, G->ad_boil_hoba1);
			QSETI(G->self, fld::ad_th_stand, 550971, G->ad_boil_hoba1);
			// self.ad_th_melee = ad_boil_HexpA1;
			QSETI(G->self, fld::ad_th_melee, 550973, G->ad_boil_HexpA1);
			// else {
			// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_boil_hobb1;
		}
		else
		{
			QSETI(G->self, fld::ad_th_run, 550976, G->ad_boil_hobb1);
			QSETI(G->self, fld::ad_th_walk, 550978, G->ad_boil_hobb1);
			QSETI(G->self, fld::ad_th_stand, 550980, G->ad_boil_hobb1);
			// self.ad_th_melee = ad_boil_HexpB1;
			QSETI(G->self, fld::ad_th_melee, 550982, G->ad_boil_HexpB1);
			// self.ad_movespeed = -1;
		}
		QSETF(G->self, fld::ad_movespeed, 550984, -1.0f);
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPAWN_ANGRY);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
		QSETF(G->self, fld::spawnflags, 550990, t0);
		// self.ad_angrytarget = "";
		QSETI(G->self, fld::ad_angrytarget, 550992, QSTR(53425, ""));
		// self.ad_think1 = ad_boil_suicide;
		QSETI(G->self, fld::ad_think1, 550994, G->ad_boil_suicide);
		// self.ad_sight_sound = ad_SOUND_EMPTY;
		QSETI(G->self, fld::ad_sight_sound, 550996, G->ad_SOUND_EMPTY);
		// if (self.t_width < 1) self.t_width = ad_MONAI_HOBBLEBOIL;
		if (E(G->self)->t_width < 1.0f)
		{
			QSETF(G->self, fld::t_width, 551001, G->TOOCLOSE_CHARMER_DISTANCE_);
		}
		// if (self.spawnflags & ad_MON_BOIL_HANGING) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = 360;
		if (E(G->self)->angles.y < 0.0f)
		{
			QSETF(G->self, fld::angles_y, 551010, 360.0f);
		}
		// self.movedir = '0 0 0';
		QSETV3(G->self, fld::movedir, 551012, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.movedir_y = ad_anglemod(self.angles_y + 180);
		F(OFS_RETURN) = qc::ad_anglemod(E(G->self)->angles.y + 180.0f);
		QSETF(G->self, fld::movedir_y, 551017, F(OFS_RETURN));
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.angles = self.movedir + vectoangles(v_up);
		v0 = E(G->self)->movedir;
		v0 = v0 + QBUILTINV(qb::vectoangles, G->v_up);
		QSETV3(G->self, fld::angles, 551025, v0);
		// self.origin = self.origin + v_forward*10;
		QSETV3(G->self, fld::origin, 551030, E(G->self)->origin + (G->v_forward * 10.0f));
		// self.ad_classmove = ad_MON_MOVEFLY;
		QSETF(G->self, fld::ad_classmove, 551032, G->VR_ATT_DAGGER_);
		// self.flags = self.flags | ad_FL_FLY;
		QSETF(G->self, fld::flags, 551036, (float)((int)E(G->self)->flags | (int)G->TRUE_));
		// self.ad_brkvelbase = '100 50 150';
		QSETV3(G->self, fld::ad_brkvelbase, 551038, glm::vec3(100.0f, 50.0f, 150.0f));
		// else if (self.spawnflags & ad_MON_BOIL_HOBBLED) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = rint(random()*360);
		if (E(G->self)->angles.y < 0.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
			QSETF(G->self, fld::angles_y, 551051, F(OFS_RETURN));
		}
		// self.ad_brkvelbase = '100 300 100';
		QSETV3(G->self, fld::ad_brkvelbase, 551053, glm::vec3(100.0f, 300.0f, 100.0f));
		// else {
		// if (self.t_width < 1) self.t_width = ad_MONAI_MELEEBOIL;
	}
	else
	{
		if (E(G->self)->t_width < 1.0f)
		{
			QSETF(G->self, fld::t_width, 551059, G->VR_TD_FROM_);
		}
		// self.ad_th_stand = ad_boil_stand1;
		QSETI(G->self, fld::ad_th_stand, 551061, G->ad_boil_stand1);
		// self.ad_th_walk = ad_boil_walk1;
		QSETI(G->self, fld::ad_th_walk, 551063, G->ad_boil_walk1);
		// self.ad_th_run = ad_boil_run1;
		QSETI(G->self, fld::ad_th_run, 551065, G->ad_boil_run1);
		// self.ad_th_melee = ad_boil_expl1;
		QSETI(G->self, fld::ad_th_melee, 551067, G->ad_boil_expl1);
		// if (self.ad_randomized > 0) {
	}
	if (E(G->self)->ad_randomized > 0.0f)
	{
		// self.nextthink = time + 0.1 + (random()*0.2);
		t0 = G->time + 0.100000001f;
		t1 = qbi::random() * 0.200000003f;
		t0 = t0 + t1;
		QSETF(G->self, fld::nextthink, 551076, t0);
		// self.think = ad_monster_start;
		QSETI(G->self, fld::think, 551078, G->ad_monster_start);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_boil_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand1 ();
	QCPP_DONEG();
}
void ad_boil_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand2 ();
	QCPP_DONEG();
}
void ad_boil_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand3 ();
	QCPP_DONEG();
}
void ad_boil_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand4 ();
	QCPP_DONEG();
}
void ad_boil_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand5 ();
	QCPP_DONEG();
}
void ad_boil_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand6 ();
	QCPP_DONEG();
}
void ad_boil_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand7 ();
	QCPP_DONEG();
}
void ad_boil_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand8 ();
	QCPP_DONEG();
}
void ad_boil_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand9 ();
	QCPP_DONEG();
}
void ad_boil_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand10 ();
	QCPP_DONEG();
}
void ad_boil_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand11 ();
	QCPP_DONEG();
}
void ad_boil_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand12 ();
	QCPP_DONEG();
}
void ad_boil_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand13 ();
	QCPP_DONEG();
}
void ad_boil_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand14 ();
	QCPP_DONEG();
}
void ad_boil_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand15 ();
	QCPP_DONEG();
}
void ad_boil_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_stand16 ();
	QCPP_DONEG();
}
void ad_boil_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk1 ();
	QCPP_DONEG();
}
void ad_boil_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk2 ();
	QCPP_DONEG();
}
void ad_boil_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk3 ();
	QCPP_DONEG();
}
void ad_boil_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk4 ();
	QCPP_DONEG();
}
void ad_boil_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk5 ();
	QCPP_DONEG();
}
void ad_boil_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk6 ();
	QCPP_DONEG();
}
void ad_boil_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk7 ();
	QCPP_DONEG();
}
void ad_boil_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk8 ();
	QCPP_DONEG();
}
void ad_boil_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk9 ();
	QCPP_DONEG();
}
void ad_boil_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk10 ();
	QCPP_DONEG();
}
void ad_boil_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk11 ();
	QCPP_DONEG();
}
void ad_boil_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk12 ();
	QCPP_DONEG();
}
void ad_boil_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk13 ();
	QCPP_DONEG();
}
void ad_boil_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk14 ();
	QCPP_DONEG();
}
void ad_boil_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk15 ();
	QCPP_DONEG();
}
void ad_boil_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_walk16 ();
	QCPP_DONEG();
}
void ad_boil_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run1 ();
	QCPP_DONEG();
}
void ad_boil_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run2 ();
	QCPP_DONEG();
}
void ad_boil_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run3 ();
	QCPP_DONEG();
}
void ad_boil_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run4 ();
	QCPP_DONEG();
}
void ad_boil_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run5 ();
	QCPP_DONEG();
}
void ad_boil_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run6 ();
	QCPP_DONEG();
}
void ad_boil_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run7 ();
	QCPP_DONEG();
}
void ad_boil_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_run8 ();
	QCPP_DONEG();
}
void ad_boil_expl1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl1 ();
	QCPP_DONEG();
}
void ad_boil_expl2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl2 ();
	QCPP_DONEG();
}
void ad_boil_expl3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl3 ();
	QCPP_DONEG();
}
void ad_boil_expl4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl4 ();
	QCPP_DONEG();
}
void ad_boil_expl5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl5 ();
	QCPP_DONEG();
}
void ad_boil_expl6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl6 ();
	QCPP_DONEG();
}
void ad_boil_expl7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl7 ();
	QCPP_DONEG();
}
void ad_boil_expl8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl8 ();
	QCPP_DONEG();
}
void ad_boil_expl9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_expl9 ();
	QCPP_DONEG();
}
void ad_boil_suicide ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_suicide ();
	QCPP_DONEG();
}
void ad_boil_checktarget ()
{
	qc::ad_boil_checktarget ();
}
void ad_boil_squirtblood ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_squirtblood ();
	QCPP_DONEG();
}
void ad_boil_hoba1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hoba1 ();
	QCPP_DONEG();
}
void ad_boil_hoba2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hoba2 ();
	QCPP_DONEG();
}
void ad_boil_hoba3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hoba3 ();
	QCPP_DONEG();
}
void ad_boil_hoba4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hoba4 ();
	QCPP_DONEG();
}
void ad_boil_HexpA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA1 ();
	QCPP_DONEG();
}
void ad_boil_HexpA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA2 ();
	QCPP_DONEG();
}
void ad_boil_HexpA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA3 ();
	QCPP_DONEG();
}
void ad_boil_HexpA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA4 ();
	QCPP_DONEG();
}
void ad_boil_HexpA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA5 ();
	QCPP_DONEG();
}
void ad_boil_HexpA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA6 ();
	QCPP_DONEG();
}
void ad_boil_HexpA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA7 ();
	QCPP_DONEG();
}
void ad_boil_HexpA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA8 ();
	QCPP_DONEG();
}
void ad_boil_HexpA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpA9 ();
	QCPP_DONEG();
}
void ad_boil_hobb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hobb1 ();
	QCPP_DONEG();
}
void ad_boil_hobb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hobb2 ();
	QCPP_DONEG();
}
void ad_boil_hobb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hobb3 ();
	QCPP_DONEG();
}
void ad_boil_hobb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_hobb4 ();
	QCPP_DONEG();
}
void ad_boil_HexpB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB1 ();
	QCPP_DONEG();
}
void ad_boil_HexpB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB2 ();
	QCPP_DONEG();
}
void ad_boil_HexpB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB3 ();
	QCPP_DONEG();
}
void ad_boil_HexpB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB4 ();
	QCPP_DONEG();
}
void ad_boil_HexpB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB5 ();
	QCPP_DONEG();
}
void ad_boil_HexpB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB6 ();
	QCPP_DONEG();
}
void ad_boil_HexpB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB7 ();
	QCPP_DONEG();
}
void ad_boil_HexpB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB8 ();
	QCPP_DONEG();
}
void ad_boil_HexpB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_HexpB9 ();
	QCPP_DONEG();
}
void ad_boil_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_boil_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_explode ();
	QCPP_DONEG();
}
void ad_boil_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_boil_die ();
	QCPP_DONEG();
}
void ad_monster_boil ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_boil ();
	QCPP_DONEG();
}
} // namespace qct
