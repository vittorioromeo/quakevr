// ad_mon_xmas_elf.cpp -- the game code of QuakeC's ad/ad_mon_xmas_elf.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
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
constexpr int effects = 32;
constexpr int ad_attack_elev = 3400;
constexpr int think = 44;
constexpr int touch = 42;
constexpr int count = 527;
constexpr int ad_jumptouch = 3533;
constexpr int nextthink = 46;
constexpr int jump_flag = 491;
constexpr int velocity = 16;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int oldorigin = 13;
constexpr int ideal_yaw = 85;
constexpr int ad_axhitme = 3046;
constexpr int ad_pain_finished = 3035;
constexpr int solid = 9;
constexpr int ad_gib1skin = 3786;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_sight_sound2 = 3513;
constexpr int ad_sight_sound3 = 3514;
constexpr int ad_sight_sound4 = 3515;
constexpr int ad_sight_count = 3516;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_death_sound2 = 3498;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_th_missile = 3026;
constexpr int ad_exactskin = 3383;
constexpr int ad_th_jump = 3390;
constexpr int ad_th_jumpexit = 3391;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibbed = 3232;
constexpr int ad_blockudeath = 3820;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_attack_offset = 3428;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_jumpdist = 3537;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_slide = 3386;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int checkbottom = 35;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_xmas_elf.qc:52
void ad_elf_stand1 ()
{
	QCPP_ENTERF(18099, 2);
	// void() ad_elf_stand1 = [ $stand1, ad_elf_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_elf_stand2);
	QCPP_CALL(591323, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(591324, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:53
void ad_elf_stand2 ()
{
	QCPP_ENTERF(18100, 2);
	// void() ad_elf_stand2 = [ $stand2, ad_elf_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_elf_stand3);
	QCPP_CALL(591327, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:54
void ad_elf_stand3 ()
{
	QCPP_ENTERF(18101, 2);
	// void() ad_elf_stand3 = [ $stand3, ad_elf_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_elf_stand4);
	QCPP_CALL(591330, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:55
void ad_elf_stand4 ()
{
	QCPP_ENTERF(18102, 2);
	// void() ad_elf_stand4 = [ $stand4, ad_elf_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_elf_stand5);
	QCPP_CALL(591333, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:56
void ad_elf_stand5 ()
{
	QCPP_ENTERF(18103, 2);
	// void() ad_elf_stand5 = [ $stand5, ad_elf_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_elf_stand6);
	QCPP_CALL(591336, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:57
void ad_elf_stand6 ()
{
	QCPP_ENTERF(18104, 2);
	// void() ad_elf_stand6 = [ $stand6, ad_elf_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_elf_stand7);
	QCPP_CALL(591339, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:58
void ad_elf_stand7 ()
{
	QCPP_ENTERF(18105, 2);
	// void() ad_elf_stand7 = [ $stand7, ad_elf_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_elf_stand8);
	QCPP_CALL(591342, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:59
void ad_elf_stand8 ()
{
	QCPP_ENTERF(18106, 2);
	// void() ad_elf_stand8 = [ $stand8, ad_elf_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_elf_stand1);
	QCPP_CALL(591345, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:62
void ad_elf_walk1 ()
{
	QCPP_ENTERF(18107, 2);
	// void() ad_elf_walk1 = [ $walk1, ad_elf_walk2 ] {ad_monster_idle_sound();ad_ai_walk(10);};
	QCPP_STATE(18.0f, G->ad_elf_walk2);
	QCPP_CALL(591348, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(591350, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:63
void ad_elf_walk2 ()
{
	QCPP_ENTERF(18108, 3);
	// void() ad_elf_walk2 = [ $walk2, ad_elf_walk3 ] {ad_ai_walk(6);};
	QCPP_STATE(19.0f, G->ad_elf_walk3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(591354, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:64
void ad_elf_walk3 ()
{
	QCPP_ENTERF(18109, 3);
	// void() ad_elf_walk3 = [ $walk3, ad_elf_walk4 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(4);};
	QCPP_STATE(20.0f, G->ad_elf_walk4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(591358, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(591360, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:65
void ad_elf_walk4 ()
{
	QCPP_ENTERF(18110, 3);
	// void() ad_elf_walk4 = [ $walk4, ad_elf_walk5 ] {ad_ai_walk(0);};
	QCPP_STATE(21.0f, G->ad_elf_walk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(591364, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:66
void ad_elf_walk5 ()
{
	QCPP_ENTERF(18111, 3);
	// void() ad_elf_walk5 = [ $walk5, ad_elf_walk6 ] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_elf_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(591368, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:67
void ad_elf_walk6 ()
{
	QCPP_ENTERF(18112, 3);
	// void() ad_elf_walk6 = [ $walk6, ad_elf_walk7 ] {ad_ai_walk(3);};
	QCPP_STATE(23.0f, G->ad_elf_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(591372, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:69
void ad_elf_walk7 ()
{
	QCPP_ENTERF(18113, 3);
	// void() ad_elf_walk7 = [ $walk7, ad_elf_walk8 ] {ad_ai_walk(10);};
	QCPP_STATE(24.0f, G->ad_elf_walk8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(591376, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:70
void ad_elf_walk8 ()
{
	QCPP_ENTERF(18114, 3);
	// void() ad_elf_walk8 = [ $walk8, ad_elf_walk9 ] {ad_ai_walk(6);};
	QCPP_STATE(25.0f, G->ad_elf_walk9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(591380, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:71
void ad_elf_walk9 ()
{
	QCPP_ENTERF(18115, 3);
	// void() ad_elf_walk9 = [ $walk9, ad_elf_walk10 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(4);};
	QCPP_STATE(26.0f, G->ad_elf_walk10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(591384, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(591386, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:72
void ad_elf_walk10 ()
{
	QCPP_ENTERF(18116, 3);
	// void() ad_elf_walk10 = [ $walk10, ad_elf_walk11 ] {ad_ai_walk(0);};
	QCPP_STATE(27.0f, G->ad_elf_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(591390, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:73
void ad_elf_walk11 ()
{
	QCPP_ENTERF(18117, 3);
	// void() ad_elf_walk11 = [ $walk11, ad_elf_walk12 ] {ad_ai_walk(2);};
	QCPP_STATE(28.0f, G->ad_elf_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(591394, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:74
void ad_elf_walk12 ()
{
	QCPP_ENTERF(18118, 3);
	// void() ad_elf_walk12 = [ $walk12, ad_elf_walk1 ] {ad_ai_walk(3);};
	QCPP_STATE(29.0f, G->ad_elf_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(591398, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:77
void ad_elf_run1 ()
{
	QCPP_ENTERF(18119, 2);
	// void() ad_elf_run1 = [ $skip1, ad_elf_run2 ] {ad_monster_idle_sound();ad_ai_run(1);};
	QCPP_STATE(8.0f, G->ad_elf_run2);
	QCPP_CALL(591401, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(591403, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:78
void ad_elf_run2 ()
{
	QCPP_ENTERF(18120, 3);
	// void() ad_elf_run2 = [ $skip2, ad_elf_run3 ] {ad_ai_run(6);};
	QCPP_STATE(9.0f, G->ad_elf_run3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(591407, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:79
void ad_elf_run3 ()
{
	QCPP_ENTERF(18121, 3);
	// void() ad_elf_run3 = [ $skip3, ad_elf_run4 ] {ad_ai_run(20);};
	QCPP_STATE(10.0f, G->ad_elf_run4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(591411, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:80
void ad_elf_run4 ()
{
	QCPP_ENTERF(18122, 3);
	// void() ad_elf_run4 = [ $skip4, ad_elf_run5 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(12);};
	QCPP_STATE(11.0f, G->ad_elf_run5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(591415, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(591417, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:81
void ad_elf_run5 ()
{
	QCPP_ENTERF(18123, 3);
	// void() ad_elf_run5 = [ $skip5, ad_elf_run6 ] {ad_ai_run(8);};
	QCPP_STATE(12.0f, G->ad_elf_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(591421, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:83
void ad_elf_run6 ()
{
	QCPP_ENTERF(18124, 3);
	// void() ad_elf_run6 = [ $skip6, ad_elf_run7 ] {ad_ai_run(1);};
	QCPP_STATE(13.0f, G->ad_elf_run7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(591425, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:84
void ad_elf_run7 ()
{
	QCPP_ENTERF(18125, 3);
	// void() ad_elf_run7 = [ $skip7, ad_elf_run8 ] {ad_ai_run(6);};
	QCPP_STATE(14.0f, G->ad_elf_run8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(591429, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:85
void ad_elf_run8 ()
{
	QCPP_ENTERF(18126, 3);
	// void() ad_elf_run8 = [ $skip8, ad_elf_run9 ] {ad_ai_run(20);};
	QCPP_STATE(15.0f, G->ad_elf_run9);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(591433, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:86
void ad_elf_run9 ()
{
	QCPP_ENTERF(18127, 3);
	// void() ad_elf_run9 = [ $skip9, ad_elf_run10 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(12);};
	QCPP_STATE(16.0f, G->ad_elf_run10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(591437, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(591439, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:87
void ad_elf_run10 ()
{
	QCPP_ENTERF(18128, 3);
	// void() ad_elf_run10 = [ $skip10, ad_elf_run1 ] {ad_ai_run(8);};
	QCPP_STATE(17.0f, G->ad_elf_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(591443, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:90
void ad_elf_slide1 ()
{
	QCPP_ENTERF(18129, 3);
	// void() ad_elf_slide1 = [ $surprise1, ad_elf_slide2 ] {ad_ai_run_slide(2);ad_monster_idle_sound();};
	QCPP_STATE(30.0f, G->ad_elf_slide2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(591447, 1, qct::ad_ai_run_slide);
	QCPP_CALL(591448, 0, qct::ad_monster_idle_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:91
void ad_elf_slide2 ()
{
	QCPP_ENTERF(18130, 3);
	// void() ad_elf_slide2 = [ $surprise2, ad_elf_slide3 ] {ad_ai_run_slide(4);};
	QCPP_STATE(31.0f, G->ad_elf_slide3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(591452, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:92
void ad_elf_slide3 ()
{
	QCPP_ENTERF(18131, 3);
	// void() ad_elf_slide3 = [ $surprise3, ad_elf_slide4 ] {ad_ai_run_slide(6);};
	QCPP_STATE(32.0f, G->ad_elf_slide4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(591456, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:93
void ad_elf_slide4 ()
{
	QCPP_ENTERF(18132, 3);
	// void() ad_elf_slide4 = [ $surprise4, ad_elf_slide5 ] {ad_ai_run_slide(6);};
	QCPP_STATE(33.0f, G->ad_elf_slide5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(591460, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:94
void ad_elf_slide5 ()
{
	QCPP_ENTERF(18133, 3);
	// void() ad_elf_slide5 = [ $surprise5, ad_elf_slide6 ] {ad_ai_run_slide(4);};
	QCPP_STATE(34.0f, G->ad_elf_slide6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(591464, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:95
void ad_elf_slide6 ()
{
	QCPP_ENTERF(18134, 3);
	// void() ad_elf_slide6 = [ $surprise6, ad_elf_slide7 ] {ad_ai_run_slide(3);};
	QCPP_STATE(35.0f, G->ad_elf_slide7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(591468, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:96
void ad_elf_slide7 ()
{
	QCPP_ENTERF(18135, 3);
	// void() ad_elf_slide7 = [ $surprise7, ad_elf_run1 ] {ad_ai_run(2);};
	QCPP_STATE(36.0f, G->ad_elf_run1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(591472, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:102
void ad_elf_shot (float ad_sideang)
{
	QCPP_ENTERF(18136, 2);
	glm::vec3 ad_org, ad_ang, ad_dir, ad_avel, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 591483, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, "xmas/elf/attack1.wav", 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(69700, "xmas/elf/attack1.wav"), 1.0f, G->TRUE_);
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_ang = vectoangles(self.enemy.origin - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, E(E(G->self)->enemy)->origin - ad_org);
	// ad_ang_x = -self.ad_attack_elev; // Negative = upwards angle
	ad_ang.x = 0.0f - E(G->self)->ad_attack_elev;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = (v_forward + v_right * ad_sideang) * ad_SPEED_ELF;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_ELF);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_ELF);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:127
void ad_elf_magic1 ()
{
	QCPP_ENTERF(18137, 7);
	// void() ad_elf_magic1 = [ $magic12, ad_elf_magic2 ] {
	QCPP_STATE(48.0f, G->ad_elf_magic2);
	// sound(self, ad_CHAN_WEAPON, "xmas/elf/magic.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(69701, "xmas/elf/magic.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(591528, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:129
void ad_elf_magic2 ()
{
	QCPP_ENTERF(18138, 2);
	// void() ad_elf_magic2 = [ $magic11, ad_elf_magic3 ] {ad_ai_face();};
	QCPP_STATE(47.0f, G->ad_elf_magic3);
	QCPP_CALL(591531, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:130
void ad_elf_magic3 ()
{
	QCPP_ENTERF(18139, 2);
	// void() ad_elf_magic3 = [ $magic10, ad_elf_magic4 ] {ad_ai_face();};
	QCPP_STATE(46.0f, G->ad_elf_magic4);
	QCPP_CALL(591534, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:131
void ad_elf_magic4 ()
{
	QCPP_ENTERF(18140, 2);
	// void() ad_elf_magic4 = [ $magic9, ad_elf_magic5 ] {ad_ai_face();};
	QCPP_STATE(45.0f, G->ad_elf_magic5);
	QCPP_CALL(591537, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:132
void ad_elf_magic5 ()
{
	QCPP_ENTERF(18141, 2);
	// void() ad_elf_magic5 = [ $magic8, ad_elf_magic6 ] {ad_ai_face();
	QCPP_STATE(44.0f, G->ad_elf_magic6);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ELF); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 591547, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:134
void ad_elf_magic6 ()
{
	QCPP_ENTERF(18142, 2);
	// void() ad_elf_magic6 = [ $magic7, ad_elf_magic7 ] {ad_ai_face();
	QCPP_STATE(43.0f, G->ad_elf_magic7);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ELF); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 591558, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:136
void ad_elf_magic7 ()
{
	QCPP_ENTERF(18143, 2);
	// void() ad_elf_magic7 = [ $magic6, ad_elf_magic8 ] {ad_ai_face();
	QCPP_STATE(42.0f, G->ad_elf_magic8);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ELF); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 591569, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:138
void ad_elf_magic8 ()
{
	QCPP_ENTERF(18144, 3);
	// void() ad_elf_magic8 = [ $magic5, ad_elf_magic9 ] {ad_elf_shot(-0.1);};
	QCPP_STATE(41.0f, G->ad_elf_magic9);
	F(OFS_PARM0) = -0.100000001f;
	QCPP_CALL(591574, 1, qct::ad_elf_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:139
void ad_elf_magic9 ()
{
	QCPP_ENTERF(18145, 3);
	// void() ad_elf_magic9 = [ $magic4, ad_elf_magic10 ] {ad_elf_shot(0);};
	QCPP_STATE(40.0f, G->ad_elf_magic10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(591578, 1, qct::ad_elf_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:140
void ad_elf_magic10 ()
{
	QCPP_ENTERF(18146, 3);
	// void() ad_elf_magic10 = [ $magic3, ad_elf_magic11 ] {ad_elf_shot(0.1);};
	QCPP_STATE(39.0f, G->ad_elf_magic11);
	F(OFS_PARM0) = 0.100000001f;
	QCPP_CALL(591582, 1, qct::ad_elf_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:141
void ad_elf_magic11 ()
{
	QCPP_ENTERF(18147, 2);
	// void() ad_elf_magic11 = [ $magic2, ad_elf_magic12 ] {};
	QCPP_STATE(38.0f, G->ad_elf_magic12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:142
void ad_elf_magic12 ()
{
	QCPP_ENTERF(18148, 2);
	// void() ad_elf_magic12 = [ $magic1, ad_elf_run1 ] {};
	QCPP_STATE(37.0f, G->ad_elf_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:148
void ad_elf_melee ()
{
	QCPP_ENTERF(18149, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_charge(10);
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEELF,ad_FALSE), ad_FALSE, ad_FALSE)) return; // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(591605, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_VOICE, "xmas/elf/cane_hit1.wav", 1, ad_ATTN_NORM);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69702, "xmas/elf/cane_hit1.wav"), 1.0f, G->TRUE_);
		// else sound(self, ad_CHAN_VOICE, "xmas/elf/cane_hit2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69703, "xmas/elf/cane_hit2.wav"), 1.0f, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 3;
	}
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:174
void ad_elf_cane1 ()
{
	QCPP_ENTERF(18150, 3);
	bool t0;
	// void() ad_elf_cane1 = [ $attack1, ad_elf_cane2 ] {ad_ai_charge(5);
	QCPP_STATE(57.0f, G->ad_elf_cane2);
	qc::ad_ai_charge(5.0f);
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "xmas/elf/cane_swipe1.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		qc::sound(G->self, G->TRUE_, QSTR(69704, "xmas/elf/cane_swipe1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound(self, ad_CHAN_WEAPON, "xmas/elf/cane_swipe2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69705, "xmas/elf/cane_swipe2.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:178
void ad_elf_cane2 ()
{
	QCPP_ENTERF(18151, 3);
	// void() ad_elf_cane2 = [ $attack2, ad_elf_cane3 ] {ad_ai_charge(5);};
	QCPP_STATE(58.0f, G->ad_elf_cane3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(591673, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:179
void ad_elf_cane3 ()
{
	QCPP_ENTERF(18152, 2);
	// void() ad_elf_cane3 = [ $attack3, ad_elf_cane4 ] {ad_elf_melee();};
	QCPP_STATE(59.0f, G->ad_elf_cane4);
	QCPP_CALL(591676, 0, qct::ad_elf_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:180
void ad_elf_cane4 ()
{
	QCPP_ENTERF(18153, 2);
	// void() ad_elf_cane4 = [ $attack4, ad_elf_cane5 ] {};
	QCPP_STATE(60.0f, G->ad_elf_cane5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:181
void ad_elf_cane5 ()
{
	QCPP_ENTERF(18154, 4);
	float t0, t1;
	// void() ad_elf_cane5 = [ $attack5, ad_elf_run1 ] {
	QCPP_STATE(61.0f, G->ad_elf_run1);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEELF,ad_FALSE) && self.enemy.health > 0) {
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health > 0) self.think = ad_elf_cane1;
		if (E(G->self)->health > 0.0f)
		{
			QSETI(G->self, fld::think, 591695, G->ad_elf_cane1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:191
void ad_Elf_JumpTouch ()
{
	QCPP_ENTERF(18155, 3);
	float ad_ldmg, t0;
	// if (self.health <= 0) return;
	if (E(G->self)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	QSETI(G->self, fld::touch, 591704, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	QSETF(G->self, fld::count, 591708, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	QSETI(G->self, fld::think, 591711, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	QSETI(G->self, fld::ad_jumptouch, 591713, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E(G->self)->ad_classtype != E(G->other)->ad_classtype;
	if (t0 && E(G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 5 + 5*random();
			t0 = 5.0f * qbi::random();
			ad_ldmg = 5.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E(G->self)->count < 2.0f)
			{
				QSETI(G->self, fld::think, 591755, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	QSETF(G->self, fld::nextthink, 591758, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:227
void ad_elf_leap1 ()
{
	QCPP_ENTERF(18156, 2);
	float t0;
	// void() ad_elf_leap1 =[ $jump1, ad_elf_leap2 ] {ad_ai_face();
	QCPP_STATE(49.0f, G->ad_elf_leap2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 591764, G->time + G->VR_ATT_DAGGER_);
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "xmas/elf/jump1.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::sound(G->self, G->TRUE_, QSTR(69706, "xmas/elf/jump1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound(self, ad_CHAN_WEAPON, "xmas/elf/jump2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69707, "xmas/elf/jump2.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:232
void ad_elf_leap2 ()
{
	QCPP_ENTERF(18157, 2);
	// void() ad_elf_leap2 =[ $jump2, ad_elf_leap3 ] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_elf_leap3);
	QCPP_CALL(591784, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:233
void ad_elf_leap3 ()
{
	QCPP_ENTERF(18158, 2);
	float t0;
	glm::vec3 v0;
	// void() ad_elf_leap3 =[ $jump3, ad_elf_leap4 ] {
	QCPP_STATE(51.0f, G->ad_elf_leap4);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 591789, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_Elf_JumpTouch;
	QSETI(G->self, fld::touch, 591791, G->ad_Elf_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * E(G->self)->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->ad_jumpdist.z);
	QSETV3(G->self, fld::velocity, 591800, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 591804, E(G->self)->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 591810, t0);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 591813, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:243
void ad_elf_leap4 ()
{
	QCPP_ENTERF(18159, 2);
	// void() ad_elf_leap4 =[ $jump4, ad_elf_leap5 ] {};
	QCPP_STATE(52.0f, G->ad_elf_leap5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:244
void ad_elf_leap5 ()
{
	QCPP_ENTERF(18160, 2);
	// void() ad_elf_leap5 =[ $jump5, ad_elf_leap6 ] {};
	QCPP_STATE(53.0f, G->ad_elf_leap6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:245
void ad_elf_leap6 ()
{
	QCPP_ENTERF(18161, 3);
	float t0, t1;
	// void() ad_elf_leap6 =[ $jump6, ad_elf_leap7 ] {
	QCPP_STATE(54.0f, G->ad_elf_leap7);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(E(G->self)->oldorigin, E(G->self)->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random() * 360.0f;
		QSETF(G->self, fld::ideal_yaw, 591833, t0);
		// self.think = ad_elf_leap3;
		QSETI(G->self, fld::think, 591835, G->ad_elf_leap3);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 591838, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:255
void ad_elf_leap7 ()
{
	QCPP_ENTERF(18162, 3);
	// void() ad_elf_leap7 =[ $jump7, ad_elf_leap8] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(55.0f, G->ad_elf_leap8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(591843, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:256
void ad_elf_leap8 ()
{
	QCPP_ENTERF(18163, 2);
	// void() ad_elf_leap8 =[ $jump8, ad_elf_run1] {ad_ai_resetangles();};
	QCPP_STATE(56.0f, G->ad_elf_run1);
	QCPP_CALL(591846, 0, qct::ad_ai_resetangles);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:261
void ad_elf_pain1 ()
{
	QCPP_ENTERF(18164, 2);
	// void() ad_elf_pain1 = [ $pain1, ad_elf_pain2 ] {};
	QCPP_STATE(62.0f, G->ad_elf_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:262
void ad_elf_pain2 ()
{
	QCPP_ENTERF(18165, 2);
	// void() ad_elf_pain2 = [ $pain2, ad_elf_pain3 ] {};
	QCPP_STATE(63.0f, G->ad_elf_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:263
void ad_elf_pain3 ()
{
	QCPP_ENTERF(18166, 2);
	// void() ad_elf_pain3 = [ $pain3, ad_elf_pain4 ] {};
	QCPP_STATE(64.0f, G->ad_elf_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:264
void ad_elf_pain4 ()
{
	QCPP_ENTERF(18167, 2);
	// void() ad_elf_pain4 = [ $pain4, ad_elf_pain5 ] {};
	QCPP_STATE(65.0f, G->ad_elf_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:265
void ad_elf_pain5 ()
{
	QCPP_ENTERF(18168, 2);
	// void() ad_elf_pain5 = [ $pain5, ad_elf_run1 ] {};
	QCPP_STATE(66.0f, G->ad_elf_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:269
void ad_elf_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18169, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_elf_pain1 ();
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_elf_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 591878, 0.0f);
			// self.ad_pain_finished = time + 1;
			QSETF(G->self, fld::ad_pain_finished, 591881, G->time + 1.0f);
			// ad_elf_pain1 ();
			qc::ad_elf_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:289
void ad_elf_die1 ()
{
	QCPP_ENTERF(18170, 2);
	// void() ad_elf_die1 =[ $death1, ad_elf_die2] {};
	QCPP_STATE(94.0f, G->ad_elf_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:290
void ad_elf_die2 ()
{
	QCPP_ENTERF(18171, 2);
	// void() ad_elf_die2 =[ $death2, ad_elf_die3] {ad_monster_check_gib();};
	QCPP_STATE(95.0f, G->ad_elf_die3);
	QCPP_CALL(591888, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:291
void ad_elf_die3 ()
{
	QCPP_ENTERF(18172, 2);
	// void() ad_elf_die3 =[ $death3, ad_elf_die4] {ad_monster_check_gib();
	QCPP_STATE(96.0f, G->ad_elf_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 591892, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:293
void ad_elf_die4 ()
{
	QCPP_ENTERF(18173, 2);
	// void() ad_elf_die4 =[ $death4, ad_elf_die5] {};
	QCPP_STATE(97.0f, G->ad_elf_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:294
void ad_elf_die5 ()
{
	QCPP_ENTERF(18174, 2);
	// void() ad_elf_die5 =[ $death5, ad_elf_die6] {};
	QCPP_STATE(98.0f, G->ad_elf_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:295
void ad_elf_die6 ()
{
	QCPP_ENTERF(18175, 7);
	// void() ad_elf_die6 =[ $death6, ad_elf_die7] {
	QCPP_STATE(99.0f, G->ad_elf_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(591905, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:299
void ad_elf_die7 ()
{
	QCPP_ENTERF(18176, 2);
	// void() ad_elf_die7 =[ $death7, ad_elf_die8] {};
	QCPP_STATE(100.0f, G->ad_elf_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:300
void ad_elf_die8 ()
{
	QCPP_ENTERF(18177, 2);
	// void() ad_elf_die8 =[ $death8, ad_elf_die9] {ad_monster_death_postcheck();};
	QCPP_STATE(101.0f, G->ad_elf_die9);
	QCPP_CALL(591910, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:301
void ad_elf_die9 ()
{
	QCPP_ENTERF(18178, 2);
	// void() ad_elf_die9 =[ $death9, ad_elf_die9] {ad_monster_deadbody_check();};
	QCPP_STATE(102.0f, G->ad_elf_die9);
	QCPP_CALL(591913, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:304
void ad_elf_dieb1 ()
{
	QCPP_ENTERF(18179, 2);
	// void() ad_elf_dieb1 =[ $bdeath1, ad_elf_dieb2] {};
	QCPP_STATE(79.0f, G->ad_elf_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:305
void ad_elf_dieb2 ()
{
	QCPP_ENTERF(18180, 2);
	// void() ad_elf_dieb2 =[ $bdeath2, ad_elf_dieb3] {ad_monster_check_gib();};
	QCPP_STATE(80.0f, G->ad_elf_dieb3);
	QCPP_CALL(591918, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:306
void ad_elf_dieb3 ()
{
	QCPP_ENTERF(18181, 2);
	// void() ad_elf_dieb3 =[ $bdeath3, ad_elf_dieb4] {ad_monster_check_gib();
	QCPP_STATE(81.0f, G->ad_elf_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 591922, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:308
void ad_elf_dieb4 ()
{
	QCPP_ENTERF(18182, 2);
	// void() ad_elf_dieb4 =[ $bdeath4, ad_elf_dieb5] {};
	QCPP_STATE(82.0f, G->ad_elf_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:309
void ad_elf_dieb5 ()
{
	QCPP_ENTERF(18183, 2);
	// void() ad_elf_dieb5 =[ $bdeath5, ad_elf_dieb6] {};
	QCPP_STATE(83.0f, G->ad_elf_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:310
void ad_elf_dieb6 ()
{
	QCPP_ENTERF(18184, 2);
	// void() ad_elf_dieb6 =[ $bdeath6, ad_elf_dieb7] {};
	QCPP_STATE(84.0f, G->ad_elf_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:311
void ad_elf_dieb7 ()
{
	QCPP_ENTERF(18185, 2);
	// void() ad_elf_dieb7 =[ $bdeath7, ad_elf_dieb8] {};
	QCPP_STATE(85.0f, G->ad_elf_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:312
void ad_elf_dieb8 ()
{
	QCPP_ENTERF(18186, 3);
	// void() ad_elf_dieb8 =[ $bdeath8, ad_elf_dieb9] {ad_ai_back(4);ad_monster_death_postcheck();};
	QCPP_STATE(86.0f, G->ad_elf_dieb9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(591935, 1, qct::ad_ai_back);
	QCPP_CALL(591936, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:313
void ad_elf_dieb9 ()
{
	QCPP_ENTERF(18187, 2);
	// void() ad_elf_dieb9 =[ $bdeath9, ad_elf_dieb9] {ad_monster_deadbody_check();};
	QCPP_STATE(87.0f, G->ad_elf_dieb9);
	QCPP_CALL(591939, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:317
void ad_elf_die ()
{
	QCPP_ENTERF(18188, 4);
	float t0;
	// self.ad_gib1skin = self.ad_exactskin;
	QSETF(G->self, fld::ad_gib1skin, 591942, E(G->self)->ad_exactskin);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// if (random() > 0.5)
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
			// else
			// sound (self, ad_CHAN_VOICE, self.ad_death_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound2)), 1.0f, G->TRUE_);
			// if (random() > 0.5) ad_elf_die1 ();
		}
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_elf_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_elf_dieb1 ();
		qc::ad_elf_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_elf.qc:342
void ad_monster_xmas_elf ()
{
	QCPP_ENTERF(18189, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/xmas/mon_elf.mdl";  // Crazy Grinning Fool
	QSETI(G->self, fld::mdl, 591974, QSTR(69708, "progs/xmas/mon_elf.mdl"));
	// self.ad_headmdl = "progs/xmas/h_elf.mdl";  // Shrunken Head
	QSETI(G->self, fld::ad_headmdl, 591976, QSTR(58027, "progs/xmas/h_elf.mdl"));
	// self.ad_gib1mdl = "progs/xmas/gib_elfcane.mdl";// Candy Cane
	QSETI(G->self, fld::ad_gib1mdl, 591978, QSTR(69709, "progs/xmas/gib_elfcane.mdl"));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 591980, G->IID_ANTIGRAV_);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);    // Grinning Pointy Hat
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);    // Sugar Cane
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (ad_MODEL_PROJ_ELF);   // Magic ice
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ELF);
	// self.ad_idle_sound = "xmas/elf/idle.wav";  // Lots of giggling
	QSETI(G->self, fld::ad_idle_sound, 591990, QSTR(69710, "xmas/elf/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = "xmas/elf/sight1.wav"; // Snarling sound
	QSETI(G->self, fld::ad_sight_sound, 591994, QSTR(69711, "xmas/elf/sight1.wav"));
	// self.ad_sight_sound2 = "xmas/elf/sight2.wav"; // DIE HUMAN!?!
	QSETI(G->self, fld::ad_sight_sound2, 591996, QSTR(69712, "xmas/elf/sight2.wav"));
	// self.ad_sight_sound3 = "xmas/elf/sight3.wav"; // Screams
	QSETI(G->self, fld::ad_sight_sound3, 591998, QSTR(69713, "xmas/elf/sight3.wav"));
	// self.ad_sight_sound4 = "xmas/elf/sight4.wav"; // Screams
	QSETI(G->self, fld::ad_sight_sound4, 592000, QSTR(69714, "xmas/elf/sight4.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound (self.ad_sight_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound2));
	// precache_sound (self.ad_sight_sound3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound3));
	// precache_sound (self.ad_sight_sound4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound4));
	// self.ad_sight_count = 4;
	QSETF(G->self, fld::ad_sight_count, 592010, 4.0f);
	// precache_sound ("xmas/elf/cane_swipe1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69704, "xmas/elf/cane_swipe1.wav"));
	// precache_sound ("xmas/elf/cane_swipe2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69705, "xmas/elf/cane_swipe2.wav"));
	// precache_sound ("xmas/elf/cane_hit1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69702, "xmas/elf/cane_hit1.wav"));
	// precache_sound ("xmas/elf/cane_hit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69703, "xmas/elf/cane_hit2.wav"));
	// precache_sound ("xmas/elf/jump1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69706, "xmas/elf/jump1.wav"));
	// precache_sound ("xmas/elf/jump2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69707, "xmas/elf/jump2.wav"));
	// precache_sound ("xmas/elf/magic.wav");
	QBUILTIN(qb::precache_sound, QSTR(69701, "xmas/elf/magic.wav"));
	// precache_sound ("xmas/elf/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69700, "xmas/elf/attack1.wav"));
	// precache_sound ("xmas/elf/miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(67641, "xmas/elf/miss.wav"));
	// self.ad_pain_sound = "xmas/elf/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 592030, QSTR(69715, "xmas/elf/pain.wav"));
	// self.ad_death_sound = "xmas/elf/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 592032, QSTR(69716, "xmas/elf/death1.wav"));
	// self.ad_death_sound2 = "xmas/elf/death2.wav";
	QSETI(G->self, fld::ad_death_sound2, 592034, QSTR(69717, "xmas/elf/death2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound (self.ad_death_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound2));
	// if (self.spawnflags & ad_MON_ELF_MAGIC) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 75;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 592049, 75.0f);
		}
		// self.ad_gibhealth = -25;
		QSETF(G->self, fld::ad_gibhealth, 592051, -25.0f);
		// self.ad_th_missile = ad_elf_magic1;
		QSETI(G->self, fld::ad_th_missile, 592053, G->ad_elf_magic1);
		// self.ad_exactskin = 2;
		QSETF(G->self, fld::ad_exactskin, 592055, 2.0f);
		// else {
		// if (self.health < 1) self.health = 30;
	}
	else
	{
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 592061, 30.0f);
		}
		// self.ad_gibhealth = -20;
		QSETF(G->self, fld::ad_gibhealth, 592063, -20.0f);
		// self.ad_th_jump = ad_elf_leap1;
		QSETI(G->self, fld::ad_th_jump, 592065, G->ad_elf_leap1);
		// self.ad_th_jumpexit = ad_elf_leap7;
		QSETI(G->self, fld::ad_th_jumpexit, 592067, G->ad_elf_leap7);
		// if (self.ad_exactskin < 0 || self.ad_exactskin > 1) self.ad_exactskin = 0;
		if (E(G->self)->ad_exactskin < 0.0f || E(G->self)->ad_exactskin > 1.0f)
		{
			QSETF(G->self, fld::ad_exactskin, 592076, 0.0f);
		}
		// if (self.ad_exactskin == 0 && random() < 0.5) self.ad_exactskin = 1;
		if (E(G->self)->ad_exactskin == 0.0f && qbi::random() < 0.5f)
		{
			QSETF(G->self, fld::ad_exactskin, 592085, 1.0f);
		}
		// self.solid = ad_SOLID_NOT;    // No interaction with world
	}
	QSETF(G->self, fld::solid, 592087, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 592089, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 592094, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	QSETF(G->self, fld::ad_gibbed, 592096, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 592098, G->TRUE_);
	// self.ad_pain_flinch = 10;    // Light pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 592100, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;  // Very light feet
	QSETF(G->self, fld::ad_steptype, 592102, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_meleeoffset = '20 0 20';  // Cane attack offset
	QSETV3(G->self, fld::ad_meleeoffset, 592104, glm::vec3(20.0f, 0.0f, 20.0f));
	// self.ad_attack_offset = '10 0 4';  // Magic attack offset
	QSETV3(G->self, fld::ad_attack_offset, 592106, glm::vec3(10.0f, 0.0f, 4.0f));
	// self.ad_poisonous = ad_FALSE;    // Not Supported
	QSETF(G->self, fld::ad_poisonous, 592108, 0.0f);
	// self.ad_deathstring = " was torn to pieces by a Elf\n";
	QSETI(G->self, fld::ad_deathstring, 592110, QSTR(69721, " was torn to pieces by a Elf\n"));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '400 0 200';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_jumpdist, 592116, glm::vec3(400.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPELFNEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 592121, G->VR_TD_FROM_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPELFFAR;
	if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 592127, G->MAX_CHARMER_DISTANCE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 592129, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 592131, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 592133, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 592135, 0.0f);
	// self.ad_th_checkattack = ad_ElfCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 592137, G->ad_ElfCheckAttack);
	// self.ad_th_stand = ad_elf_stand1;
	QSETI(G->self, fld::ad_th_stand, 592139, G->ad_elf_stand1);
	// self.ad_th_walk = ad_elf_walk1;
	QSETI(G->self, fld::ad_th_walk, 592141, G->ad_elf_walk1);
	// self.ad_th_run = ad_elf_run1;
	QSETI(G->self, fld::ad_th_run, 592143, G->ad_elf_run1);
	// self.ad_th_melee = ad_elf_cane1;
	QSETI(G->self, fld::ad_th_melee, 592145, G->ad_elf_cane1);
	// self.ad_th_slide = ad_elf_slide1;
	QSETI(G->self, fld::ad_th_slide, 592147, G->ad_elf_slide1);
	// self.ad_th_pain = ad_elf_pain;
	QSETI(G->self, fld::ad_th_pain, 592149, G->ad_elf_pain);
	// self.ad_th_die = ad_elf_die;
	QSETI(G->self, fld::ad_th_die, 592151, G->ad_elf_die);
	// self.ad_classtype = ad_CT_MONELF;
	QSETF(G->self, fld::ad_classtype, 592153, G->ad_CT_MONELF);
	// self.ad_classgroup = ad_CG_XMAS;
	QSETF(G->self, fld::ad_classgroup, 592155, G->ad_CG_XMAS);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 592157, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_elf_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand1 ();
	QCPP_DONEG();
}
void ad_elf_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand2 ();
	QCPP_DONEG();
}
void ad_elf_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand3 ();
	QCPP_DONEG();
}
void ad_elf_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand4 ();
	QCPP_DONEG();
}
void ad_elf_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand5 ();
	QCPP_DONEG();
}
void ad_elf_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand6 ();
	QCPP_DONEG();
}
void ad_elf_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand7 ();
	QCPP_DONEG();
}
void ad_elf_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_stand8 ();
	QCPP_DONEG();
}
void ad_elf_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk1 ();
	QCPP_DONEG();
}
void ad_elf_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk2 ();
	QCPP_DONEG();
}
void ad_elf_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk3 ();
	QCPP_DONEG();
}
void ad_elf_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk4 ();
	QCPP_DONEG();
}
void ad_elf_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk5 ();
	QCPP_DONEG();
}
void ad_elf_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk6 ();
	QCPP_DONEG();
}
void ad_elf_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk7 ();
	QCPP_DONEG();
}
void ad_elf_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk8 ();
	QCPP_DONEG();
}
void ad_elf_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk9 ();
	QCPP_DONEG();
}
void ad_elf_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk10 ();
	QCPP_DONEG();
}
void ad_elf_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk11 ();
	QCPP_DONEG();
}
void ad_elf_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_walk12 ();
	QCPP_DONEG();
}
void ad_elf_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run1 ();
	QCPP_DONEG();
}
void ad_elf_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run2 ();
	QCPP_DONEG();
}
void ad_elf_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run3 ();
	QCPP_DONEG();
}
void ad_elf_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run4 ();
	QCPP_DONEG();
}
void ad_elf_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run5 ();
	QCPP_DONEG();
}
void ad_elf_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run6 ();
	QCPP_DONEG();
}
void ad_elf_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run7 ();
	QCPP_DONEG();
}
void ad_elf_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run8 ();
	QCPP_DONEG();
}
void ad_elf_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run9 ();
	QCPP_DONEG();
}
void ad_elf_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_run10 ();
	QCPP_DONEG();
}
void ad_elf_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_slide1 ();
	QCPP_DONEG();
}
void ad_elf_slide2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_slide2 ();
	QCPP_DONEG();
}
void ad_elf_slide3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_slide3 ();
	QCPP_DONEG();
}
void ad_elf_slide4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_slide4 ();
	QCPP_DONEG();
}
void ad_elf_slide5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_slide5 ();
	QCPP_DONEG();
}
void ad_elf_slide6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_slide6 ();
	QCPP_DONEG();
}
void ad_elf_slide7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_slide7 ();
	QCPP_DONEG();
}
void ad_elf_shot ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_shot (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_elf_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic1 ();
	QCPP_DONEG();
}
void ad_elf_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic2 ();
	QCPP_DONEG();
}
void ad_elf_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic3 ();
	QCPP_DONEG();
}
void ad_elf_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic4 ();
	QCPP_DONEG();
}
void ad_elf_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic5 ();
	QCPP_DONEG();
}
void ad_elf_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic6 ();
	QCPP_DONEG();
}
void ad_elf_magic7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic7 ();
	QCPP_DONEG();
}
void ad_elf_magic8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic8 ();
	QCPP_DONEG();
}
void ad_elf_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic9 ();
	QCPP_DONEG();
}
void ad_elf_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic10 ();
	QCPP_DONEG();
}
void ad_elf_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic11 ();
	QCPP_DONEG();
}
void ad_elf_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_magic12 ();
	QCPP_DONEG();
}
void ad_elf_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_melee ();
	QCPP_DONEG();
}
void ad_elf_cane1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_cane1 ();
	QCPP_DONEG();
}
void ad_elf_cane2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_cane2 ();
	QCPP_DONEG();
}
void ad_elf_cane3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_cane3 ();
	QCPP_DONEG();
}
void ad_elf_cane4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_cane4 ();
	QCPP_DONEG();
}
void ad_elf_cane5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_cane5 ();
	QCPP_DONEG();
}
void ad_Elf_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Elf_JumpTouch ();
	QCPP_DONEG();
}
void ad_elf_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap1 ();
	QCPP_DONEG();
}
void ad_elf_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap2 ();
	QCPP_DONEG();
}
void ad_elf_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap3 ();
	QCPP_DONEG();
}
void ad_elf_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap4 ();
	QCPP_DONEG();
}
void ad_elf_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap5 ();
	QCPP_DONEG();
}
void ad_elf_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap6 ();
	QCPP_DONEG();
}
void ad_elf_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap7 ();
	QCPP_DONEG();
}
void ad_elf_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_leap8 ();
	QCPP_DONEG();
}
void ad_elf_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_pain1 ();
	QCPP_DONEG();
}
void ad_elf_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_pain2 ();
	QCPP_DONEG();
}
void ad_elf_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_pain3 ();
	QCPP_DONEG();
}
void ad_elf_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_pain4 ();
	QCPP_DONEG();
}
void ad_elf_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_pain5 ();
	QCPP_DONEG();
}
void ad_elf_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_elf_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die1 ();
	QCPP_DONEG();
}
void ad_elf_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die2 ();
	QCPP_DONEG();
}
void ad_elf_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die3 ();
	QCPP_DONEG();
}
void ad_elf_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die4 ();
	QCPP_DONEG();
}
void ad_elf_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die5 ();
	QCPP_DONEG();
}
void ad_elf_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die6 ();
	QCPP_DONEG();
}
void ad_elf_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die7 ();
	QCPP_DONEG();
}
void ad_elf_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die8 ();
	QCPP_DONEG();
}
void ad_elf_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die9 ();
	QCPP_DONEG();
}
void ad_elf_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb1 ();
	QCPP_DONEG();
}
void ad_elf_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb2 ();
	QCPP_DONEG();
}
void ad_elf_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb3 ();
	QCPP_DONEG();
}
void ad_elf_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb4 ();
	QCPP_DONEG();
}
void ad_elf_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb5 ();
	QCPP_DONEG();
}
void ad_elf_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb6 ();
	QCPP_DONEG();
}
void ad_elf_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb7 ();
	QCPP_DONEG();
}
void ad_elf_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb8 ();
	QCPP_DONEG();
}
void ad_elf_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_dieb9 ();
	QCPP_DONEG();
}
void ad_elf_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_elf_die ();
	QCPP_DONEG();
}
void ad_monster_xmas_elf ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_xmas_elf ();
	QCPP_DONEG();
}
} // namespace qct
