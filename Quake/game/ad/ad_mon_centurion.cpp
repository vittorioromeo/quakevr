// ad_mon_centurion.cpp -- the game code of QuakeC's ad/ad_mon_centurion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_centurion.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_centurion.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_centurionhover = 13099;
constexpr int ad_cent_stand1 = 13100;
constexpr int ad_cent_stand2 = 13101;
constexpr int ad_cent_stand3 = 13102;
constexpr int ad_cent_stand4 = 13103;
constexpr int ad_cent_stand5 = 13104;
constexpr int ad_cent_stand6 = 13105;
constexpr int ad_cent_stand7 = 13106;
constexpr int ad_cent_stand8 = 13107;
constexpr int ad_cent_walk1 = 13108;
constexpr int ad_cent_walk2 = 13109;
constexpr int ad_cent_walk3 = 13110;
constexpr int ad_cent_walk4 = 13111;
constexpr int ad_cent_walk5 = 13112;
constexpr int ad_cent_walk6 = 13113;
constexpr int ad_cent_walk7 = 13114;
constexpr int ad_cent_walk8 = 13115;
constexpr int ad_cent_run1 = 13116;
constexpr int ad_cent_run2 = 13117;
constexpr int ad_cent_run3 = 13118;
constexpr int ad_cent_run4 = 13119;
constexpr int ad_cent_run5 = 13120;
constexpr int ad_cent_run6 = 13121;
constexpr int ad_cent_run7 = 13122;
constexpr int ad_cent_run8 = 13123;
constexpr int ad_cent_fire = 13124;
constexpr int ad_cent_atk1 = 13125;
constexpr int ad_cent_atk2 = 13126;
constexpr int ad_cent_atk3 = 13127;
constexpr int ad_cent_atk4 = 13128;
constexpr int ad_cent_atk5 = 13129;
constexpr int ad_cent_atk6 = 13130;
constexpr int ad_cent_atk7 = 13131;
constexpr int ad_cent_atk8 = 13132;
constexpr int ad_cent_atk9 = 13133;
constexpr int ad_cent_atk10 = 13134;
constexpr int ad_cent_atk11 = 13135;
constexpr int ad_cent_atk12 = 13136;
constexpr int ad_cent_atk13 = 13137;
constexpr int ad_cent_atk14 = 13138;
constexpr int ad_cent_paina1 = 13139;
constexpr int ad_cent_paina2 = 13140;
constexpr int ad_cent_paina3 = 13141;
constexpr int ad_cent_paina4 = 13142;
constexpr int ad_cent_painb1 = 13143;
constexpr int ad_cent_painb2 = 13144;
constexpr int ad_cent_painb3 = 13145;
constexpr int ad_cent_painb4 = 13146;
constexpr int ad_cent_painb5 = 13147;
constexpr int ad_cent_painc1 = 13148;
constexpr int ad_cent_painc2 = 13149;
constexpr int ad_cent_painc3 = 13150;
constexpr int ad_cent_painc4 = 13151;
constexpr int ad_cent_painc5 = 13152;
constexpr int ad_cent_painc6 = 13153;
constexpr int ad_cent_painc7 = 13154;
constexpr int ad_cent_painc8 = 13155;
constexpr int ad_cent_paind1 = 13156;
constexpr int ad_cent_paind2 = 13157;
constexpr int ad_cent_paind3 = 13158;
constexpr int ad_cent_paind4 = 13159;
constexpr int ad_cent_paind5 = 13160;
constexpr int ad_cent_paind6 = 13161;
constexpr int ad_cent_paind7 = 13162;
constexpr int ad_cent_paind8 = 13163;
constexpr int ad_cent_paind9 = 13164;
constexpr int ad_cent_paind10 = 13165;
constexpr int ad_cent_paind11 = 13166;
constexpr int ad_cent_paind12 = 13167;
constexpr int ad_cent_paind13 = 13168;
constexpr int ad_cent_paind14 = 13169;
constexpr int ad_cent_paind15 = 13170;
constexpr int ad_cent_paind16 = 13171;
constexpr int ad_cent_paind17 = 13172;
constexpr int ad_cent_paind18 = 13173;
constexpr int ad_cent_paind19 = 13174;
constexpr int ad_cent_pain = 13175;
constexpr int ad_cent_crash = 13176;
constexpr int ad_cent_die1 = 13177;
constexpr int ad_cent_die2 = 13178;
constexpr int ad_cent_die3 = 13179;
constexpr int ad_cent_die4 = 13180;
constexpr int ad_cent_die5 = 13181;
constexpr int ad_cent_die6 = 13182;
constexpr int ad_cent_die7 = 13183;
constexpr int ad_cent_die8 = 13184;
constexpr int ad_cent_die9 = 13185;
constexpr int ad_cent_die10 = 13186;
constexpr int ad_cent_die11 = 13187;
constexpr int ad_cent_die12 = 13188;
constexpr int ad_cent_die13 = 13189;
constexpr int ad_cent_die14 = 13190;
constexpr int ad_cent_fdie1 = 13191;
constexpr int ad_cent_fdie2 = 13192;
constexpr int ad_cent_fdie3 = 13193;
constexpr int ad_cent_fdie4 = 13194;
constexpr int ad_cent_fdie5 = 13195;
constexpr int ad_cent_fdie6 = 13196;
constexpr int ad_cent_fdie7 = 13197;
constexpr int ad_cent_fdie8 = 13198;
constexpr int ad_cent_fdie9 = 13199;
constexpr int ad_cent_fdie10 = 13200;
constexpr int ad_cent_fdie11 = 13201;
constexpr int ad_cent_die = 13202;
constexpr int ad_monster_centurion = 13203;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_centurion.qc:35
void ad_centurionhover ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_centurionhover, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.waitmin < time) {
	if (self->waitmin < G->time)
	{
		// self.waitmin = time + 4 + random()*4;
		t0 = G->time + 4.0f;
		t1 = qbi::random() * 4.0f;
		t0 = t0 + t1;
		self.set (&qfields::waitmin, t0);
		// sound(self, ad_CHAN_ITEM, "enforcer/cent_hover.wav", 1, ad_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(68882, "enforcer/cent_hover.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_centurion.qc:43
void ad_cent_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand1, 2);
	// void() ad_cent_stand1 =[ $stand1, ad_cent_stand2 ] {
	QCPP_STATE(0.0f, G->ad_cent_stand2);
	// ad_centurionhover();ad_monster_idle_sound();ad_ai_stand();};
	QCPP_CALL(551100, 0, qct::ad_centurionhover);
	QCPP_CALL(551101, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(551102, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:45
void ad_cent_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand2, 2);
	// void() ad_cent_stand2 =[ $stand2, ad_cent_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_cent_stand3);
	QCPP_CALL(551105, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:46
void ad_cent_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand3, 2);
	// void() ad_cent_stand3 =[ $stand3, ad_cent_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_cent_stand4);
	QCPP_CALL(551108, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:47
void ad_cent_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand4, 2);
	// void() ad_cent_stand4 =[ $stand4, ad_cent_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_cent_stand5);
	QCPP_CALL(551111, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:48
void ad_cent_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand5, 2);
	// void() ad_cent_stand5 =[ $stand5, ad_cent_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_cent_stand6);
	QCPP_CALL(551114, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:49
void ad_cent_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand6, 2);
	// void() ad_cent_stand6 =[ $stand6, ad_cent_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_cent_stand7);
	QCPP_CALL(551117, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:50
void ad_cent_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand7, 2);
	// void() ad_cent_stand7 =[ $stand7, ad_cent_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_cent_stand8);
	QCPP_CALL(551120, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:51
void ad_cent_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand8, 2);
	// void() ad_cent_stand8 =[ $stand8, ad_cent_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_cent_stand1);
	QCPP_CALL(551123, 0, qct::ad_ai_stand);
}

// ad/ad_mon_centurion.qc:54
void ad_cent_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk1, 2);
	// void() ad_cent_walk1 =[ $stand1, ad_cent_walk2 ] {
	QCPP_STATE(0.0f, G->ad_cent_walk2);
	// ad_centurionhover();ad_monster_idle_sound();ad_ai_walk(4);};
	QCPP_CALL(551126, 0, qct::ad_centurionhover);
	QCPP_CALL(551127, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551129, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:56
void ad_cent_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk2, 3);
	// void() ad_cent_walk2 =[ $stand2, ad_cent_walk3 ] {ad_ai_walk(4);};
	QCPP_STATE(1.0f, G->ad_cent_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551133, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:57
void ad_cent_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk3, 3);
	// void() ad_cent_walk3 =[ $stand3, ad_cent_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(2.0f, G->ad_cent_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551137, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:58
void ad_cent_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk4, 3);
	// void() ad_cent_walk4 =[ $stand4, ad_cent_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(3.0f, G->ad_cent_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551141, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:59
void ad_cent_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk5, 3);
	// void() ad_cent_walk5 =[ $stand5, ad_cent_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(4.0f, G->ad_cent_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551145, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:60
void ad_cent_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk6, 3);
	// void() ad_cent_walk6 =[ $stand6, ad_cent_walk7 ] {ad_ai_walk(4);};
	QCPP_STATE(5.0f, G->ad_cent_walk7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551149, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:61
void ad_cent_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk7, 3);
	// void() ad_cent_walk7 =[ $stand7, ad_cent_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(6.0f, G->ad_cent_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551153, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:62
void ad_cent_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk8, 3);
	// void() ad_cent_walk8 =[ $stand8, ad_cent_walk1 ] {ad_ai_walk(4);};
	QCPP_STATE(7.0f, G->ad_cent_walk1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(551157, 1, qct::ad_ai_walk);
}

// ad/ad_mon_centurion.qc:65
void ad_cent_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run1, 2);
	float t0, t1;
	// void() ad_cent_run1 =[ $stand1, ad_cent_run2 ] {
	QCPP_STATE(0.0f, G->ad_cent_run2);
	// ad_centurionhover();ad_monster_idle_sound();
	qc::ad_centurionhover();
	qc::ad_monster_idle_sound();
	// if (self.ad_meleeattack < time) {
	if (E(G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random() * 4.0f;
		t0 = t0 + t1;
		game::self ().set (&qfields::ad_meleeattack, t0);
		// self.lefty = rint(1 - self.lefty);
		F(OFS_RETURN) = qbi::rint(1.0f - E(G->self)->lefty);
		game::self ().set (&qfields::lefty, F(OFS_RETURN));
	}
	// ad_ai_run(8);};
	qc::ad_ai_run(8.0f);
}

// ad/ad_mon_centurion.qc:72
void ad_cent_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run2, 3);
	// void() ad_cent_run2 =[ $stand2, ad_cent_run3 ] {ad_ai_run(8);};
	QCPP_STATE(1.0f, G->ad_cent_run3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551181, 1, qct::ad_ai_run);
}

// ad/ad_mon_centurion.qc:73
void ad_cent_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run3, 3);
	// void() ad_cent_run3 =[ $stand3, ad_cent_run4 ] {ad_ai_run(8);};
	QCPP_STATE(2.0f, G->ad_cent_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551185, 1, qct::ad_ai_run);
}

// ad/ad_mon_centurion.qc:74
void ad_cent_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run4, 3);
	// void() ad_cent_run4 =[ $stand4,  ad_cent_run5 ] {ad_ai_run(8);};
	QCPP_STATE(3.0f, G->ad_cent_run5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551189, 1, qct::ad_ai_run);
}

// ad/ad_mon_centurion.qc:75
void ad_cent_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run5, 3);
	// void() ad_cent_run5 =[ $stand5, ad_cent_run6 ] {ad_ai_run(8);};
	QCPP_STATE(4.0f, G->ad_cent_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551193, 1, qct::ad_ai_run);
}

// ad/ad_mon_centurion.qc:76
void ad_cent_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run6, 3);
	// void() ad_cent_run6 =[ $stand6, ad_cent_run7 ] {ad_ai_run(8);};
	QCPP_STATE(5.0f, G->ad_cent_run7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551197, 1, qct::ad_ai_run);
}

// ad/ad_mon_centurion.qc:77
void ad_cent_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run7, 3);
	// void() ad_cent_run7 =[ $stand7, ad_cent_run8 ] {ad_ai_run(8);};
	QCPP_STATE(6.0f, G->ad_cent_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551201, 1, qct::ad_ai_run);
}

// ad/ad_mon_centurion.qc:78
void ad_cent_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run8, 3);
	// void() ad_cent_run8 =[ $stand8, ad_cent_run1 ] {ad_ai_run(8);};
	QCPP_STATE(7.0f, G->ad_cent_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(551205, 1, qct::ad_ai_run);
}

// ad/ad_mon_centurion.qc:82
void ad_cent_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fire, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_cent_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_cent_fire.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_vec = ad_SUB_orgEnemyTarget() - '0 0 12';
	ad_vec = qc::ad_SUB_orgEnemyTarget() - glm::vec3(0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_vec - self.origin);
	ad_vec = qbi::normalize(ad_vec - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONCENTURION, ad_SPEED_PLASMA);
	qc::ad_launch_plasma(ad_org, ad_vec, G->ad_CT_MONCENTURION, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_centurion.qc:100
void ad_cent_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk1, 7);
	// void() ad_cent_atk1 =[ $attack1, ad_cent_atk2 ] {
	QCPP_STATE(8.0f, G->ad_cent_atk2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68759, "enforcer/elim_pg_load.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(551247, 5, qct::sound);
}

// ad/ad_mon_centurion.qc:102
void ad_cent_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk2, 2);
	// void() ad_cent_atk2 =[ $attack2, ad_cent_atk3 ] {ad_ai_face();};
	QCPP_STATE(9.0f, G->ad_cent_atk3);
	QCPP_CALL(551250, 0, qct::ad_ai_face);
}

// ad/ad_mon_centurion.qc:103
void ad_cent_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk3, 2);
	// void() ad_cent_atk3 =[ $attack3, ad_cent_atk4 ] {ad_ai_face();};
	QCPP_STATE(10.0f, G->ad_cent_atk4);
	QCPP_CALL(551253, 0, qct::ad_ai_face);
}

// ad/ad_mon_centurion.qc:104
void ad_cent_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk4, 2);
	// void() ad_cent_atk4 =[ $attack4, ad_cent_atk5 ] {ad_ai_face();};
	QCPP_STATE(11.0f, G->ad_cent_atk5);
	QCPP_CALL(551256, 0, qct::ad_ai_face);
}

// ad/ad_mon_centurion.qc:105
void ad_cent_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk5, 2);
	// void() ad_cent_atk5 =[ $attack5, ad_cent_atk6 ] {ad_ai_face();};
	QCPP_STATE(12.0f, G->ad_cent_atk6);
	QCPP_CALL(551259, 0, qct::ad_ai_face);
}

// ad/ad_mon_centurion.qc:106
void ad_cent_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk6, 2);
	const Ent self = game::self ();
	// void() ad_cent_atk6 =[ $attack6, ad_cent_atk7 ] {ad_ai_face();
	QCPP_STATE(13.0f, G->ad_cent_atk7);
	qc::ad_ai_face();
	// if (self.health > 1) ad_cent_fire();};
	if (self->health > 1.0f)
	{
		qc::ad_cent_fire();
	}
}

// ad/ad_mon_centurion.qc:108
void ad_cent_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk7, 2);
	// void() ad_cent_atk7 =[ $attack7, ad_cent_atk8 ] {};
	QCPP_STATE(14.0f, G->ad_cent_atk8);
}

// ad/ad_mon_centurion.qc:109
void ad_cent_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk8, 2);
	// void() ad_cent_atk8 =[ $attack8, ad_cent_atk9 ] {};
	QCPP_STATE(15.0f, G->ad_cent_atk9);
}

// ad/ad_mon_centurion.qc:110
void ad_cent_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk9, 2);
	// void() ad_cent_atk9 =[ $attack5, ad_cent_atk10 ] {ad_ai_face();};
	QCPP_STATE(12.0f, G->ad_cent_atk10);
	QCPP_CALL(551273, 0, qct::ad_ai_face);
}

// ad/ad_mon_centurion.qc:111
void ad_cent_atk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk10, 2);
	const Ent self = game::self ();
	// void() ad_cent_atk10 =[ $attack6, ad_cent_atk11 ] {ad_ai_face();
	QCPP_STATE(13.0f, G->ad_cent_atk11);
	qc::ad_ai_face();
	// if (self.health > 1) ad_cent_fire();};
	if (self->health > 1.0f)
	{
		qc::ad_cent_fire();
	}
}

// ad/ad_mon_centurion.qc:113
void ad_cent_atk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk11, 2);
	// void() ad_cent_atk11 =[ $attack7, ad_cent_atk12 ] {};
	QCPP_STATE(14.0f, G->ad_cent_atk12);
}

// ad/ad_mon_centurion.qc:114
void ad_cent_atk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk12, 2);
	// void() ad_cent_atk12 =[ $attack8, ad_cent_atk13 ] {};
	QCPP_STATE(15.0f, G->ad_cent_atk13);
}

// ad/ad_mon_centurion.qc:115
void ad_cent_atk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk13, 2);
	// void() ad_cent_atk13 =[ $attack9, ad_cent_atk14 ] {ad_ai_face();};
	QCPP_STATE(16.0f, G->ad_cent_atk14);
	QCPP_CALL(551287, 0, qct::ad_ai_face);
}

// ad/ad_mon_centurion.qc:116
void ad_cent_atk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk14, 2);
	// void() ad_cent_atk14 =[ $attack10, ad_cent_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_cent_atk1);};
	QCPP_STATE(17.0f, G->ad_cent_run1);
	QCPP_CALL(551290, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_cent_atk1.num ();
	QCPP_CALL(551292, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_centurion.qc:119
void ad_cent_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina1, 2);
	// void() ad_cent_paina1 =[ $paina1, ad_cent_paina2 ] {};
	QCPP_STATE(43.0f, G->ad_cent_paina2);
}

// ad/ad_mon_centurion.qc:120
void ad_cent_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina2, 2);
	// void() ad_cent_paina2 =[ $paina2, ad_cent_paina3 ] {};
	QCPP_STATE(44.0f, G->ad_cent_paina3);
}

// ad/ad_mon_centurion.qc:121
void ad_cent_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina3, 2);
	// void() ad_cent_paina3 =[ $paina3, ad_cent_paina4 ] {};
	QCPP_STATE(45.0f, G->ad_cent_paina4);
}

// ad/ad_mon_centurion.qc:122
void ad_cent_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina4, 2);
	// void() ad_cent_paina4 =[ $paina4, ad_cent_run1 ] {};
	QCPP_STATE(46.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:125
void ad_cent_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb1, 2);
	// void() ad_cent_painb1 =[ $painb1, ad_cent_painb2 ] {};
	QCPP_STATE(47.0f, G->ad_cent_painb2);
}

// ad/ad_mon_centurion.qc:126
void ad_cent_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb2, 2);
	// void() ad_cent_painb2 =[ $painb2, ad_cent_painb3 ] {};
	QCPP_STATE(48.0f, G->ad_cent_painb3);
}

// ad/ad_mon_centurion.qc:127
void ad_cent_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb3, 2);
	// void() ad_cent_painb3 =[ $painb3, ad_cent_painb4 ] {};
	QCPP_STATE(49.0f, G->ad_cent_painb4);
}

// ad/ad_mon_centurion.qc:128
void ad_cent_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb4, 2);
	// void() ad_cent_painb4 =[ $painb4, ad_cent_painb5 ] {};
	QCPP_STATE(50.0f, G->ad_cent_painb5);
}

// ad/ad_mon_centurion.qc:129
void ad_cent_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb5, 2);
	// void() ad_cent_painb5 =[ $painb5, ad_cent_run1 ] {};
	QCPP_STATE(51.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:132
void ad_cent_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc1, 2);
	// void() ad_cent_painc1 =[ $painc1, ad_cent_painc2 ] {};
	QCPP_STATE(52.0f, G->ad_cent_painc2);
}

// ad/ad_mon_centurion.qc:133
void ad_cent_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc2, 2);
	// void() ad_cent_painc2 =[ $painc2, ad_cent_painc3 ] {};
	QCPP_STATE(53.0f, G->ad_cent_painc3);
}

// ad/ad_mon_centurion.qc:134
void ad_cent_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc3, 2);
	// void() ad_cent_painc3 =[ $painc3, ad_cent_painc4 ] {};
	QCPP_STATE(54.0f, G->ad_cent_painc4);
}

// ad/ad_mon_centurion.qc:135
void ad_cent_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc4, 2);
	// void() ad_cent_painc4 =[ $painc4, ad_cent_painc5 ] {};
	QCPP_STATE(55.0f, G->ad_cent_painc5);
}

// ad/ad_mon_centurion.qc:136
void ad_cent_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc5, 2);
	// void() ad_cent_painc5 =[ $painc5, ad_cent_painc6 ] {};
	QCPP_STATE(56.0f, G->ad_cent_painc6);
}

// ad/ad_mon_centurion.qc:137
void ad_cent_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc6, 2);
	// void() ad_cent_painc6 =[ $painc6, ad_cent_painc7 ] {};
	QCPP_STATE(57.0f, G->ad_cent_painc7);
}

// ad/ad_mon_centurion.qc:138
void ad_cent_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc7, 2);
	// void() ad_cent_painc7 =[ $painc7, ad_cent_painc8 ] {};
	QCPP_STATE(58.0f, G->ad_cent_painc8);
}

// ad/ad_mon_centurion.qc:139
void ad_cent_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc8, 2);
	// void() ad_cent_painc8 =[ $painc8, ad_cent_run1 ] {};
	QCPP_STATE(59.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:142
void ad_cent_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind1, 2);
	// void() ad_cent_paind1 =[ $paind1, ad_cent_paind2 ] {};
	QCPP_STATE(60.0f, G->ad_cent_paind2);
}

// ad/ad_mon_centurion.qc:143
void ad_cent_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind2, 2);
	// void() ad_cent_paind2 =[ $paind2, ad_cent_paind3 ] {};
	QCPP_STATE(61.0f, G->ad_cent_paind3);
}

// ad/ad_mon_centurion.qc:144
void ad_cent_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind3, 2);
	// void() ad_cent_paind3 =[ $paind3, ad_cent_paind4 ] {};
	QCPP_STATE(62.0f, G->ad_cent_paind4);
}

// ad/ad_mon_centurion.qc:145
void ad_cent_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind4, 3);
	// void() ad_cent_paind4 =[ $paind4, ad_cent_paind5 ] {ad_ai_painforward(2);};
	QCPP_STATE(63.0f, G->ad_cent_paind5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(551336, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_centurion.qc:146
void ad_cent_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind5, 3);
	// void() ad_cent_paind5 =[ $paind5, ad_cent_paind6 ] {ad_ai_painforward(1);};
	QCPP_STATE(64.0f, G->ad_cent_paind6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551340, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_centurion.qc:147
void ad_cent_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind6, 2);
	// void() ad_cent_paind6 =[ $paind6, ad_cent_paind7 ] {};
	QCPP_STATE(65.0f, G->ad_cent_paind7);
}

// ad/ad_mon_centurion.qc:148
void ad_cent_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind7, 2);
	// void() ad_cent_paind7 =[ $paind7, ad_cent_paind8 ] {};
	QCPP_STATE(66.0f, G->ad_cent_paind8);
}

// ad/ad_mon_centurion.qc:149
void ad_cent_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind8, 2);
	// void() ad_cent_paind8 =[ $paind8, ad_cent_paind9 ] {};
	QCPP_STATE(67.0f, G->ad_cent_paind9);
}

// ad/ad_mon_centurion.qc:150
void ad_cent_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind9, 2);
	// void() ad_cent_paind9 =[ $paind9, ad_cent_paind10 ] {};
	QCPP_STATE(68.0f, G->ad_cent_paind10);
}

// ad/ad_mon_centurion.qc:151
void ad_cent_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind10, 2);
	// void() ad_cent_paind10=[ $paind10, ad_cent_paind11 ] {};
	QCPP_STATE(69.0f, G->ad_cent_paind11);
}

// ad/ad_mon_centurion.qc:152
void ad_cent_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind11, 3);
	// void() ad_cent_paind11=[ $paind11, ad_cent_paind12 ] {ad_ai_painforward(1);};
	QCPP_STATE(70.0f, G->ad_cent_paind12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551354, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_centurion.qc:153
void ad_cent_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind12, 3);
	// void() ad_cent_paind12=[ $paind12, ad_cent_paind13 ] {ad_ai_painforward(1);};
	QCPP_STATE(71.0f, G->ad_cent_paind13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551358, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_centurion.qc:154
void ad_cent_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind13, 3);
	// void() ad_cent_paind13=[ $paind13, ad_cent_paind14 ] {ad_ai_painforward(1);};
	QCPP_STATE(72.0f, G->ad_cent_paind14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551362, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_centurion.qc:155
void ad_cent_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind14, 2);
	// void() ad_cent_paind14=[ $paind14, ad_cent_paind15 ] {};
	QCPP_STATE(73.0f, G->ad_cent_paind15);
}

// ad/ad_mon_centurion.qc:156
void ad_cent_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind15, 2);
	// void() ad_cent_paind15=[ $paind15, ad_cent_paind16 ] {};
	QCPP_STATE(74.0f, G->ad_cent_paind16);
}

// ad/ad_mon_centurion.qc:157
void ad_cent_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind16, 3);
	// void() ad_cent_paind16=[ $paind16, ad_cent_paind17 ] {ad_ai_pain(1);};
	QCPP_STATE(75.0f, G->ad_cent_paind17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551370, 1, qct::ad_ai_pain);
}

// ad/ad_mon_centurion.qc:158
void ad_cent_paind17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind17, 3);
	// void() ad_cent_paind17=[ $paind17, ad_cent_paind18 ] {ad_ai_pain(1);};
	QCPP_STATE(76.0f, G->ad_cent_paind18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(551374, 1, qct::ad_ai_pain);
}

// ad/ad_mon_centurion.qc:159
void ad_cent_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind18, 2);
	// void() ad_cent_paind18=[ $paind18, ad_cent_paind19 ] {};
	QCPP_STATE(77.0f, G->ad_cent_paind19);
}

// ad/ad_mon_centurion.qc:160
void ad_cent_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind19, 2);
	// void() ad_cent_paind19=[ $paind19, ad_cent_run1  ] {};
	QCPP_STATE(78.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:164
void ad_cent_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::lip, F(OFS_RETURN));
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// if (self.lip < 0.3) ad_cent_paina1 ();
			if (self->lip < 0.300000012f)
			{
				qc::ad_cent_paina1();
				// };
				return;
			}
			// else if (self.lip < 0.6) ad_cent_painb1 ();
			if (self->lip < 0.600000024f)
			{
				qc::ad_cent_painb1();
				// };
				return;
			}
			// else ad_cent_painc1 ();
			qc::ad_cent_painc1();
		}
		// };
	}
}

// ad/ad_mon_centurion.qc:187
void ad_cent_crash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_crash, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// if (self.state) {
	if (self->state != 0.0f)
	{
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_SpawnProjectileSmoke(self->origin, 150.0f, 50.0f, 150.0f);
			// else {
			// self.oldorigin = self.origin + ad_vecrand(0,32,ad_TRUE);
		}
		else
		{
			v0 = self->origin;
			v0 = v0 + qc::ad_vecrand(0.0f, 32.0f, G->TRUE_);
			self.set (&qfields::oldorigin, v0);
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.oldorigin, "");
			qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, self->oldorigin, QSTR(53425, ""));
			// if (self.flags & ad_FL_ONGROUND) {
		}
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->TRUE_, G->ad_GIB_SOUND_WOOD, 1.0f, G->TRUE_);
			// self.state = ad_FALSE;
			self.set (&qfields::state, 0.0f);
		}
		// };
	}
}

// ad/ad_mon_centurion.qc:204
void ad_cent_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die1, 2);
	// void() ad_cent_die1 =[ $death1, ad_cent_die2 ] {ad_cent_crash();};
	QCPP_STATE(18.0f, G->ad_cent_die2);
	QCPP_CALL(551462, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:205
void ad_cent_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die2, 2);
	// void() ad_cent_die2 =[ $death2, ad_cent_die3 ] {ad_monster_check_gib();ad_cent_crash();};
	QCPP_STATE(19.0f, G->ad_cent_die3);
	QCPP_CALL(551465, 0, qct::ad_monster_check_gib);
	QCPP_CALL(551466, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:206
void ad_cent_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die3, 2);
	// void() ad_cent_die3 =[ $death3, ad_cent_die4 ] {ad_monster_check_gib();
	QCPP_STATE(20.0f, G->ad_cent_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	qc::ad_cent_crash();
}

// ad/ad_mon_centurion.qc:208
void ad_cent_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die4, 2);
	// void() ad_cent_die4 =[ $death4, ad_cent_die5 ] {ad_cent_crash();};
	QCPP_STATE(21.0f, G->ad_cent_die5);
	QCPP_CALL(551478, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:209
void ad_cent_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die5, 2);
	// void() ad_cent_die5 =[ $death5, ad_cent_die6 ] {ad_cent_crash();};
	QCPP_STATE(22.0f, G->ad_cent_die6);
	QCPP_CALL(551481, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:210
void ad_cent_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die6, 2);
	// void() ad_cent_die6 =[ $death6, ad_cent_die7 ] {ad_cent_crash();};
	QCPP_STATE(23.0f, G->ad_cent_die7);
	QCPP_CALL(551484, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:211
void ad_cent_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die7, 2);
	// void() ad_cent_die7 =[ $death7, ad_cent_die8 ] {ad_cent_crash();};
	QCPP_STATE(24.0f, G->ad_cent_die8);
	QCPP_CALL(551487, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:212
void ad_cent_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die8, 2);
	// void() ad_cent_die8 =[ $death8, ad_cent_die9 ] {ad_cent_crash();};
	QCPP_STATE(25.0f, G->ad_cent_die9);
	QCPP_CALL(551490, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:213
void ad_cent_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die9, 2);
	// void() ad_cent_die9 =[ $death9, ad_cent_die10 ] {ad_cent_crash();};
	QCPP_STATE(26.0f, G->ad_cent_die10);
	QCPP_CALL(551493, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:214
void ad_cent_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die10, 2);
	// void() ad_cent_die10 =[ $death10, ad_cent_die11 ] {ad_cent_crash();};
	QCPP_STATE(27.0f, G->ad_cent_die11);
	QCPP_CALL(551496, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:215
void ad_cent_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die11, 2);
	// void() ad_cent_die11 =[ $death11, ad_cent_die12 ] {ad_cent_crash();};
	QCPP_STATE(28.0f, G->ad_cent_die12);
	QCPP_CALL(551499, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:216
void ad_cent_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die12, 2);
	// void() ad_cent_die12 =[ $death12, ad_cent_die13 ] {ad_cent_crash();};
	QCPP_STATE(29.0f, G->ad_cent_die13);
	QCPP_CALL(551502, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:217
void ad_cent_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die13, 2);
	// void() ad_cent_die13 =[ $death13, ad_cent_die14 ] {ad_monster_death_postcheck();ad_cent_crash();};
	QCPP_STATE(30.0f, G->ad_cent_die14);
	QCPP_CALL(551505, 0, qct::ad_monster_death_postcheck);
	QCPP_CALL(551506, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:218
void ad_cent_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die14, 2);
	// void() ad_cent_die14 =[ $death14, ad_cent_die14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(31.0f, G->ad_cent_die14);
	QCPP_CALL(551509, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_centurion.qc:221
void ad_cent_fdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie1, 2);
	// void() ad_cent_fdie1 =[ $fdeath1, ad_cent_fdie2 ] {ad_cent_crash();};
	QCPP_STATE(32.0f, G->ad_cent_fdie2);
	QCPP_CALL(551512, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:222
void ad_cent_fdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie2, 2);
	// void() ad_cent_fdie2 =[ $fdeath2, ad_cent_fdie3 ] {ad_monster_check_gib();ad_cent_crash();};
	QCPP_STATE(33.0f, G->ad_cent_fdie3);
	QCPP_CALL(551515, 0, qct::ad_monster_check_gib);
	QCPP_CALL(551516, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:223
void ad_cent_fdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie3, 2);
	// void() ad_cent_fdie3 =[ $fdeath3, ad_cent_fdie4 ] {ad_monster_check_gib();
	QCPP_STATE(34.0f, G->ad_cent_fdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	qc::ad_cent_crash();
}

// ad/ad_mon_centurion.qc:225
void ad_cent_fdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie4, 2);
	// void() ad_cent_fdie4 =[ $fdeath4, ad_cent_fdie5 ] {ad_cent_crash();};
	QCPP_STATE(35.0f, G->ad_cent_fdie5);
	QCPP_CALL(551528, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:226
void ad_cent_fdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie5, 2);
	// void() ad_cent_fdie5 =[ $fdeath5, ad_cent_fdie6 ] {ad_cent_crash();};
	QCPP_STATE(36.0f, G->ad_cent_fdie6);
	QCPP_CALL(551531, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:227
void ad_cent_fdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie6, 2);
	// void() ad_cent_fdie6 =[ $fdeath6, ad_cent_fdie7 ] {ad_cent_crash();};
	QCPP_STATE(37.0f, G->ad_cent_fdie7);
	QCPP_CALL(551534, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:228
void ad_cent_fdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie7, 2);
	// void() ad_cent_fdie7 =[ $fdeath7, ad_cent_fdie8 ] {ad_cent_crash();};
	QCPP_STATE(38.0f, G->ad_cent_fdie8);
	QCPP_CALL(551537, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:229
void ad_cent_fdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie8, 2);
	// void() ad_cent_fdie8 =[ $fdeath8, ad_cent_fdie9 ] {ad_cent_crash();};
	QCPP_STATE(39.0f, G->ad_cent_fdie9);
	QCPP_CALL(551540, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:230
void ad_cent_fdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie9, 2);
	// void() ad_cent_fdie9 =[ $fdeath9, ad_cent_fdie10 ] {ad_cent_crash();};
	QCPP_STATE(40.0f, G->ad_cent_fdie10);
	QCPP_CALL(551543, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:231
void ad_cent_fdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie10, 2);
	// void() ad_cent_fdie10 =[ $fdeath10, ad_cent_fdie11 ] {ad_monster_death_postcheck();ad_cent_crash();};
	QCPP_STATE(41.0f, G->ad_cent_fdie11);
	QCPP_CALL(551546, 0, qct::ad_monster_death_postcheck);
	QCPP_CALL(551547, 0, qct::ad_cent_crash);
}

// ad/ad_mon_centurion.qc:232
void ad_cent_fdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie11, 2);
	// void() ad_cent_fdie11 =[ $fdeath11, ad_cent_fdie11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(42.0f, G->ad_cent_fdie11);
	QCPP_CALL(551550, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_centurion.qc:236
void ad_cent_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound(self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_IDLE);
	qc::sound(G->self.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->VR_ATT_DAGGER_);
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// self.state = ad_TRUE;
		game::self ().set (&qfields::state, G->TRUE_);
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55588, "enforcer/death1.wav"), 1.0f, G->TRUE_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_x, 551572, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_y, 551577, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random();
		QSETF(G->self, fld::velocity_z, 551582, 100.0f + t0);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, t0);
		// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, G->ad_SOUND_REXP3);
		// if (random() > 0.5) ad_cent_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_cent_die1();
			// };
			return;
		}
		// else ad_cent_fdie1 ();
		qc::ad_cent_fdie1();
	}
	// };
}

// ad/ad_mon_centurion.qc:263
void ad_monster_centurion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_centurion, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_centurion.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(68883, "progs/mon_centurion.mdl")));
	// self.ad_headmdl = "progs/h_centurion.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(68884, "progs/h_centurion.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// precache_sound ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55588, "enforcer/death1.wav"));
	// self.ad_pain_sound = "enforcer/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(55592, "enforcer/pain1.wav")));
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(55593, "enforcer/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// self.ad_idle_sound = "enforcer/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(55591, "enforcer/idle1.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// self.ad_sight_sound = "enforcer/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(53647, "enforcer/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// precache_sound ("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound ("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound ("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53650, "enforcer/sight4.wav"));
	// precache_sound ("enforcer/elim_pg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68759, "enforcer/elim_pg_load.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// precache_sound ("enforcer/cent_hover.wav");
	QBUILTIN(qb::precache_sound, QSTR(68882, "enforcer/cent_hover.wav"));
	// precache_sound (ad_GIB_SOUND_WOOD);
	QBUILTIN(qb::precache_sound, G->ad_GIB_SOUND_WOOD);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 120;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 120.0f);
	}
	// self.ad_gibhealth = -35;
	self.set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.yaw_speed = 35;    // Can turn really fast
	self.set (&qfields::yaw_speed, 35.0f);
	// self.ad_pain_flinch = 60;    // high pain tolerance
	self.set (&qfields::ad_pain_flinch, 60.0f);
	// self.ad_pain_longanim = ad_FALSE;   // Not using D pain, too slow
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// if (!self.ad_exactskin) self.ad_randomskin = 6;
	if (!QI(self->ad_exactskin))
	{
		self.set (&qfields::ad_randomskin, 6.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (self->ammo_cells < 0.0f)
	{
		self.set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 3;
	}
	else if (self->ammo_cells == 0.0f)
	{
		self.set (&qfields::ammo_cells, 3.0f);
	}
	// self.ad_attack_offset = '28 8.5 24';
	self.set (&qfields::ad_attack_offset, glm::vec3(28.0f, 8.5f, 24.0f));
	// self.ad_deathstring = " was vaporized by a Centurion\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(68888, " was vaporized by a Centurion\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_CenturionCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_CenturionCheckAttack);
	// self.ad_th_stand = ad_cent_stand1;
	self.set (&qfields::ad_th_stand, G->ad_cent_stand1);
	// self.ad_th_walk = ad_cent_walk1;
	self.set (&qfields::ad_th_walk, G->ad_cent_walk1);
	// self.ad_th_run = ad_cent_run1;
	self.set (&qfields::ad_th_run, G->ad_cent_run1);
	// self.ad_th_pain = ad_cent_pain;
	self.set (&qfields::ad_th_pain, G->ad_cent_pain);
	// self.ad_th_die = ad_cent_die;
	self.set (&qfields::ad_th_die, G->ad_cent_die);
	// self.ad_th_missile = ad_cent_atk1;
	self.set (&qfields::ad_th_missile, G->ad_cent_atk1);
	// self.ad_classtype = ad_CT_MONCENTURION;
	self.set (&qfields::ad_classtype, G->ad_CT_MONCENTURION);
	// self.ad_classgroup = ad_CG_ENFORCER;
	self.set (&qfields::ad_classgroup, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_centurionhover ()
{
	float *const qg = qcvm->globals;
	qc::ad_centurionhover ();
	QCPP_DONEG();
}
void ad_cent_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand1 ();
	QCPP_DONEG();
}
void ad_cent_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand2 ();
	QCPP_DONEG();
}
void ad_cent_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand3 ();
	QCPP_DONEG();
}
void ad_cent_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand4 ();
	QCPP_DONEG();
}
void ad_cent_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand5 ();
	QCPP_DONEG();
}
void ad_cent_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand6 ();
	QCPP_DONEG();
}
void ad_cent_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand7 ();
	QCPP_DONEG();
}
void ad_cent_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_stand8 ();
	QCPP_DONEG();
}
void ad_cent_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk1 ();
	QCPP_DONEG();
}
void ad_cent_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk2 ();
	QCPP_DONEG();
}
void ad_cent_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk3 ();
	QCPP_DONEG();
}
void ad_cent_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk4 ();
	QCPP_DONEG();
}
void ad_cent_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk5 ();
	QCPP_DONEG();
}
void ad_cent_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk6 ();
	QCPP_DONEG();
}
void ad_cent_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk7 ();
	QCPP_DONEG();
}
void ad_cent_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_walk8 ();
	QCPP_DONEG();
}
void ad_cent_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run1 ();
	QCPP_DONEG();
}
void ad_cent_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run2 ();
	QCPP_DONEG();
}
void ad_cent_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run3 ();
	QCPP_DONEG();
}
void ad_cent_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run4 ();
	QCPP_DONEG();
}
void ad_cent_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run5 ();
	QCPP_DONEG();
}
void ad_cent_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run6 ();
	QCPP_DONEG();
}
void ad_cent_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run7 ();
	QCPP_DONEG();
}
void ad_cent_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_run8 ();
	QCPP_DONEG();
}
void ad_cent_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fire ();
	QCPP_DONEG();
}
void ad_cent_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk1 ();
	QCPP_DONEG();
}
void ad_cent_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk2 ();
	QCPP_DONEG();
}
void ad_cent_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk3 ();
	QCPP_DONEG();
}
void ad_cent_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk4 ();
	QCPP_DONEG();
}
void ad_cent_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk5 ();
	QCPP_DONEG();
}
void ad_cent_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk6 ();
	QCPP_DONEG();
}
void ad_cent_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk7 ();
	QCPP_DONEG();
}
void ad_cent_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk8 ();
	QCPP_DONEG();
}
void ad_cent_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk9 ();
	QCPP_DONEG();
}
void ad_cent_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk10 ();
	QCPP_DONEG();
}
void ad_cent_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk11 ();
	QCPP_DONEG();
}
void ad_cent_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk12 ();
	QCPP_DONEG();
}
void ad_cent_atk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk13 ();
	QCPP_DONEG();
}
void ad_cent_atk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_atk14 ();
	QCPP_DONEG();
}
void ad_cent_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina1 ();
	QCPP_DONEG();
}
void ad_cent_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina2 ();
	QCPP_DONEG();
}
void ad_cent_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina3 ();
	QCPP_DONEG();
}
void ad_cent_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paina4 ();
	QCPP_DONEG();
}
void ad_cent_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb1 ();
	QCPP_DONEG();
}
void ad_cent_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb2 ();
	QCPP_DONEG();
}
void ad_cent_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb3 ();
	QCPP_DONEG();
}
void ad_cent_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb4 ();
	QCPP_DONEG();
}
void ad_cent_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painb5 ();
	QCPP_DONEG();
}
void ad_cent_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc1 ();
	QCPP_DONEG();
}
void ad_cent_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc2 ();
	QCPP_DONEG();
}
void ad_cent_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc3 ();
	QCPP_DONEG();
}
void ad_cent_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc4 ();
	QCPP_DONEG();
}
void ad_cent_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc5 ();
	QCPP_DONEG();
}
void ad_cent_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc6 ();
	QCPP_DONEG();
}
void ad_cent_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc7 ();
	QCPP_DONEG();
}
void ad_cent_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_painc8 ();
	QCPP_DONEG();
}
void ad_cent_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind1 ();
	QCPP_DONEG();
}
void ad_cent_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind2 ();
	QCPP_DONEG();
}
void ad_cent_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind3 ();
	QCPP_DONEG();
}
void ad_cent_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind4 ();
	QCPP_DONEG();
}
void ad_cent_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind5 ();
	QCPP_DONEG();
}
void ad_cent_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind6 ();
	QCPP_DONEG();
}
void ad_cent_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind7 ();
	QCPP_DONEG();
}
void ad_cent_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind8 ();
	QCPP_DONEG();
}
void ad_cent_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind9 ();
	QCPP_DONEG();
}
void ad_cent_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind10 ();
	QCPP_DONEG();
}
void ad_cent_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind11 ();
	QCPP_DONEG();
}
void ad_cent_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind12 ();
	QCPP_DONEG();
}
void ad_cent_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind13 ();
	QCPP_DONEG();
}
void ad_cent_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind14 ();
	QCPP_DONEG();
}
void ad_cent_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind15 ();
	QCPP_DONEG();
}
void ad_cent_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind16 ();
	QCPP_DONEG();
}
void ad_cent_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind17 ();
	QCPP_DONEG();
}
void ad_cent_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind18 ();
	QCPP_DONEG();
}
void ad_cent_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_paind19 ();
	QCPP_DONEG();
}
void ad_cent_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_cent_crash ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_crash ();
	QCPP_DONEG();
}
void ad_cent_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die1 ();
	QCPP_DONEG();
}
void ad_cent_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die2 ();
	QCPP_DONEG();
}
void ad_cent_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die3 ();
	QCPP_DONEG();
}
void ad_cent_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die4 ();
	QCPP_DONEG();
}
void ad_cent_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die5 ();
	QCPP_DONEG();
}
void ad_cent_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die6 ();
	QCPP_DONEG();
}
void ad_cent_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die7 ();
	QCPP_DONEG();
}
void ad_cent_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die8 ();
	QCPP_DONEG();
}
void ad_cent_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die9 ();
	QCPP_DONEG();
}
void ad_cent_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die10 ();
	QCPP_DONEG();
}
void ad_cent_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die11 ();
	QCPP_DONEG();
}
void ad_cent_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die12 ();
	QCPP_DONEG();
}
void ad_cent_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die13 ();
	QCPP_DONEG();
}
void ad_cent_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die14 ();
	QCPP_DONEG();
}
void ad_cent_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie1 ();
	QCPP_DONEG();
}
void ad_cent_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie2 ();
	QCPP_DONEG();
}
void ad_cent_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie3 ();
	QCPP_DONEG();
}
void ad_cent_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie4 ();
	QCPP_DONEG();
}
void ad_cent_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie5 ();
	QCPP_DONEG();
}
void ad_cent_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie6 ();
	QCPP_DONEG();
}
void ad_cent_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie7 ();
	QCPP_DONEG();
}
void ad_cent_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie8 ();
	QCPP_DONEG();
}
void ad_cent_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie9 ();
	QCPP_DONEG();
}
void ad_cent_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie10 ();
	QCPP_DONEG();
}
void ad_cent_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_fdie11 ();
	QCPP_DONEG();
}
void ad_cent_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_cent_die ();
	QCPP_DONEG();
}
void ad_monster_centurion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_centurion ();
	QCPP_DONEG();
}
} // namespace qct
