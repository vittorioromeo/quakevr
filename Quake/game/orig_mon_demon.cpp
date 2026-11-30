// orig_mon_demon.cpp -- the game code of QuakeC's orig_mon_demon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_demon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/orig_mon_demon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int walkmove = 29;
constexpr int checkbottom = 35;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int demon1_stand1 = 4938;
constexpr int demon1_stand2 = 4939;
constexpr int demon1_stand3 = 4940;
constexpr int demon1_stand4 = 4941;
constexpr int demon1_stand5 = 4942;
constexpr int demon1_stand6 = 4943;
constexpr int demon1_stand7 = 4944;
constexpr int demon1_stand8 = 4945;
constexpr int demon1_stand9 = 4946;
constexpr int demon1_stand10 = 4947;
constexpr int demon1_stand11 = 4948;
constexpr int demon1_stand12 = 4949;
constexpr int demon1_stand13 = 4950;
constexpr int demon1_walk1 = 4951;
constexpr int demon1_walk2 = 4952;
constexpr int demon1_walk3 = 4953;
constexpr int demon1_walk4 = 4954;
constexpr int demon1_walk5 = 4955;
constexpr int demon1_walk6 = 4956;
constexpr int demon1_walk7 = 4957;
constexpr int demon1_walk8 = 4958;
constexpr int demon1_run1 = 4959;
constexpr int demon1_run2 = 4960;
constexpr int demon1_run3 = 4961;
constexpr int demon1_run4 = 4962;
constexpr int demon1_run5 = 4963;
constexpr int demon1_run6 = 4964;
constexpr int demon1_jump1 = 4965;
constexpr int demon1_jump2 = 4966;
constexpr int demon1_jump3 = 4967;
constexpr int demon1_jump4 = 4968;
constexpr int demon1_jump5 = 4969;
constexpr int demon1_jump6 = 4970;
constexpr int demon1_jump7 = 4971;
constexpr int demon1_jump8 = 4972;
constexpr int demon1_jump9 = 4973;
constexpr int demon1_jump10 = 4974;
constexpr int demon1_jump11 = 4975;
constexpr int demon1_jump12 = 4976;
constexpr int demon1_atta1 = 4977;
constexpr int demon1_atta2 = 4978;
constexpr int demon1_atta3 = 4979;
constexpr int demon1_atta4 = 4980;
constexpr int demon1_atta5 = 4981;
constexpr int demon1_atta6 = 4982;
constexpr int demon1_atta7 = 4983;
constexpr int demon1_atta8 = 4984;
constexpr int demon1_atta9 = 4985;
constexpr int demon1_atta10 = 4986;
constexpr int demon1_atta11 = 4987;
constexpr int demon1_atta12 = 4988;
constexpr int demon1_atta13 = 4989;
constexpr int demon1_atta14 = 4990;
constexpr int demon1_atta15 = 4991;
constexpr int demon1_pain1 = 4992;
constexpr int demon1_pain2 = 4993;
constexpr int demon1_pain3 = 4994;
constexpr int demon1_pain4 = 4995;
constexpr int demon1_pain5 = 4996;
constexpr int demon1_pain6 = 4997;
constexpr int demon1_pain = 4998;
constexpr int demon1_die1 = 4999;
constexpr int demon1_die2 = 5000;
constexpr int demon1_die3 = 5001;
constexpr int demon1_die4 = 5002;
constexpr int demon1_die5 = 5003;
constexpr int demon1_die6 = 5004;
constexpr int demon1_die7 = 5005;
constexpr int demon1_die8 = 5006;
constexpr int demon1_die9 = 5007;
constexpr int demon_die = 5008;
constexpr int Demon_MeleeAttack = 5009;
constexpr int monster_demon1 = 5010;
constexpr int CheckDemonMelee = 5011;
constexpr int CheckDemonJump = 5012;
constexpr int DemonCheckAttack = 5013;
constexpr int Demon_Melee = 5014;
constexpr int Demon_JumpTouch = 5015;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_demon.qc:34
void demon1_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand1, 2);
	// void()    demon1_stand1    =[    $stand1,    demon1_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->demon1_stand2);
	QCPP_CALL(354754, 0, qct::ai_stand);
}

// orig_mon_demon.qc:35
void demon1_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand2, 2);
	// void()    demon1_stand2    =[    $stand2,    demon1_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->demon1_stand3);
	QCPP_CALL(354757, 0, qct::ai_stand);
}

// orig_mon_demon.qc:36
void demon1_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand3, 2);
	// void()    demon1_stand3    =[    $stand3,    demon1_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->demon1_stand4);
	QCPP_CALL(354760, 0, qct::ai_stand);
}

// orig_mon_demon.qc:37
void demon1_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand4, 2);
	// void()    demon1_stand4    =[    $stand4,    demon1_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->demon1_stand5);
	QCPP_CALL(354763, 0, qct::ai_stand);
}

// orig_mon_demon.qc:38
void demon1_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand5, 2);
	// void()    demon1_stand5    =[    $stand5,    demon1_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->demon1_stand6);
	QCPP_CALL(354766, 0, qct::ai_stand);
}

// orig_mon_demon.qc:39
void demon1_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand6, 2);
	// void()    demon1_stand6    =[    $stand6,    demon1_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->demon1_stand7);
	QCPP_CALL(354769, 0, qct::ai_stand);
}

// orig_mon_demon.qc:40
void demon1_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand7, 2);
	// void()    demon1_stand7    =[    $stand7,    demon1_stand8    ] {ai_stand();};
	QCPP_STATE(6.0f, G->demon1_stand8);
	QCPP_CALL(354772, 0, qct::ai_stand);
}

// orig_mon_demon.qc:41
void demon1_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand8, 2);
	// void()    demon1_stand8    =[    $stand8,    demon1_stand9    ] {ai_stand();};
	QCPP_STATE(7.0f, G->demon1_stand9);
	QCPP_CALL(354775, 0, qct::ai_stand);
}

// orig_mon_demon.qc:42
void demon1_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand9, 2);
	// void()    demon1_stand9    =[    $stand9,    demon1_stand10    ] {ai_stand();};
	QCPP_STATE(8.0f, G->demon1_stand10);
	QCPP_CALL(354778, 0, qct::ai_stand);
}

// orig_mon_demon.qc:43
void demon1_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand10, 2);
	// void()    demon1_stand10    =[    $stand10,    demon1_stand11    ] {ai_stand();};
	QCPP_STATE(9.0f, G->demon1_stand11);
	QCPP_CALL(354781, 0, qct::ai_stand);
}

// orig_mon_demon.qc:44
void demon1_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand11, 2);
	// void()    demon1_stand11    =[    $stand11,    demon1_stand12    ] {ai_stand();};
	QCPP_STATE(10.0f, G->demon1_stand12);
	QCPP_CALL(354784, 0, qct::ai_stand);
}

// orig_mon_demon.qc:45
void demon1_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand12, 2);
	// void()    demon1_stand12    =[    $stand12,    demon1_stand13    ] {ai_stand();};
	QCPP_STATE(11.0f, G->demon1_stand13);
	QCPP_CALL(354787, 0, qct::ai_stand);
}

// orig_mon_demon.qc:46
void demon1_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_stand13, 2);
	// void()    demon1_stand13    =[    $stand13,    demon1_stand1    ] {ai_stand();};
	QCPP_STATE(12.0f, G->demon1_stand1);
	QCPP_CALL(354790, 0, qct::ai_stand);
}

// orig_mon_demon.qc:48
void demon1_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk1, 2);
	bool t0;
	// void()    demon1_walk1    =[    $walk1,        demon1_walk2    ] {
	QCPP_STATE(13.0f, G->demon1_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "demon/idle1.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55576, "demon/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(8);
	qc::ai_walk(8.0f);
	// };
}

// orig_mon_demon.qc:53
void demon1_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk2, 3);
	// void()    demon1_walk2    =[    $walk2,        demon1_walk3    ] {ai_walk(6);};
	QCPP_STATE(14.0f, G->demon1_walk3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(354807, 1, qct::ai_walk);
}

// orig_mon_demon.qc:54
void demon1_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk3, 3);
	// void()    demon1_walk3    =[    $walk3,        demon1_walk4    ] {ai_walk(6);};
	QCPP_STATE(15.0f, G->demon1_walk4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(354811, 1, qct::ai_walk);
}

// orig_mon_demon.qc:55
void demon1_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk4, 3);
	// void()    demon1_walk4    =[    $walk4,        demon1_walk5    ] {ai_walk(7);};
	QCPP_STATE(16.0f, G->demon1_walk5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(354815, 1, qct::ai_walk);
}

// orig_mon_demon.qc:56
void demon1_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk5, 3);
	// void()    demon1_walk5    =[    $walk5,        demon1_walk6    ] {ai_walk(4);};
	QCPP_STATE(17.0f, G->demon1_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(354819, 1, qct::ai_walk);
}

// orig_mon_demon.qc:57
void demon1_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk6, 3);
	// void()    demon1_walk6    =[    $walk6,        demon1_walk7    ] {ai_walk(6);};
	QCPP_STATE(18.0f, G->demon1_walk7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(354823, 1, qct::ai_walk);
}

// orig_mon_demon.qc:58
void demon1_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk7, 3);
	// void()    demon1_walk7    =[    $walk7,        demon1_walk8    ] {ai_walk(10);};
	QCPP_STATE(19.0f, G->demon1_walk8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(354827, 1, qct::ai_walk);
}

// orig_mon_demon.qc:59
void demon1_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_walk8, 3);
	// void()    demon1_walk8    =[    $walk8,        demon1_walk1    ] {ai_walk(10);};
	QCPP_STATE(20.0f, G->demon1_walk1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(354831, 1, qct::ai_walk);
}

// orig_mon_demon.qc:61
void demon1_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_run1, 2);
	bool t0;
	// void()    demon1_run1    =[    $run1,        demon1_run2    ] {
	QCPP_STATE(21.0f, G->demon1_run2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "demon/idle1.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55576, "demon/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(20);};
	qc::ai_run(20.0f);
}

// orig_mon_demon.qc:65
void demon1_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_run2, 3);
	// void()    demon1_run2    =[    $run2,        demon1_run3    ] {ai_run(15);};
	QCPP_STATE(22.0f, G->demon1_run3);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(354848, 1, qct::ai_run);
}

// orig_mon_demon.qc:66
void demon1_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_run3, 3);
	// void()    demon1_run3    =[    $run3,        demon1_run4    ] {ai_run(36);};
	QCPP_STATE(23.0f, G->demon1_run4);
	F(OFS_PARM0) = 36.0f;
	QCPP_CALL(354852, 1, qct::ai_run);
}

// orig_mon_demon.qc:67
void demon1_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_run4, 3);
	// void()    demon1_run4    =[    $run4,        demon1_run5    ] {ai_run(20);};
	QCPP_STATE(24.0f, G->demon1_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(354856, 1, qct::ai_run);
}

// orig_mon_demon.qc:68
void demon1_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_run5, 3);
	// void()    demon1_run5    =[    $run5,        demon1_run6    ] {ai_run(15);};
	QCPP_STATE(25.0f, G->demon1_run6);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(354860, 1, qct::ai_run);
}

// orig_mon_demon.qc:69
void demon1_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_run6, 3);
	// void()    demon1_run6    =[    $run6,        demon1_run1    ] {ai_run(36);};
	QCPP_STATE(26.0f, G->demon1_run1);
	F(OFS_PARM0) = 36.0f;
	QCPP_CALL(354864, 1, qct::ai_run);
}

// orig_mon_demon.qc:71
void demon1_jump1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump1, 2);
	// void()    demon1_jump1    =[    $leap1,        demon1_jump2    ] {ai_face();};
	QCPP_STATE(27.0f, G->demon1_jump2);
	QCPP_CALL(354867, 0, qct::ai_face);
}

// orig_mon_demon.qc:72
void demon1_jump2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump2, 2);
	// void()    demon1_jump2    =[    $leap2,        demon1_jump3    ] {ai_face();};
	QCPP_STATE(28.0f, G->demon1_jump3);
	QCPP_CALL(354870, 0, qct::ai_face);
}

// orig_mon_demon.qc:73
void demon1_jump3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump3, 2);
	// void()    demon1_jump3    =[    $leap3,        demon1_jump4    ] {ai_face();};
	QCPP_STATE(29.0f, G->demon1_jump4);
	QCPP_CALL(354873, 0, qct::ai_face);
}

// orig_mon_demon.qc:74
void demon1_jump4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump4, 2);
	const Ent self = game::self ();
	// void()    demon1_jump4    =[    $leap4,        demon1_jump5    ]
	QCPP_STATE(30.0f, G->demon1_jump5);
	// ai_face();
	qc::ai_face();
	// self.touch = Demon_JumpTouch;
	self.set (&qfields::touch, G->Demon_JumpTouch);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.origin_z = self.origin_z + 1;
	QSETF(G->self, fld::origin_z, 354883, self->origin.z + 1.0f);
	// self.velocity = v_forward * 600 + '0 0 250';
	self.set (&qfields::velocity, (G->v_forward * 600.0f) + glm::vec3(0.0f, 0.0f, 250.0f));
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// };
}

// orig_mon_demon.qc:85
void demon1_jump5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump5, 2);
	// void()    demon1_jump5    =[    $leap5,        demon1_jump6    ] {};
	QCPP_STATE(31.0f, G->demon1_jump6);
}

// orig_mon_demon.qc:86
void demon1_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump6, 2);
	// void()    demon1_jump6    =[    $leap6,        demon1_jump7    ] {};
	QCPP_STATE(32.0f, G->demon1_jump7);
}

// orig_mon_demon.qc:87
void demon1_jump7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump7, 2);
	// void()    demon1_jump7    =[    $leap7,        demon1_jump8    ] {};
	QCPP_STATE(33.0f, G->demon1_jump8);
}

// orig_mon_demon.qc:88
void demon1_jump8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump8, 2);
	// void()    demon1_jump8    =[     $leap8,        demon1_jump9    ] {};
	QCPP_STATE(34.0f, G->demon1_jump9);
}

// orig_mon_demon.qc:89
void demon1_jump9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump9, 2);
	// void()    demon1_jump9    =[     $leap9,        demon1_jump10    ] {};
	QCPP_STATE(35.0f, G->demon1_jump10);
}

// orig_mon_demon.qc:90
void demon1_jump10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump10, 5);
	const Ent self = game::self ();
	// void()    demon1_jump10    =[     $leap10,    demon1_jump1    ] {
	QCPP_STATE(36.0f, G->demon1_jump1);
	// self.nextthink = time + 3;
	self.set (&qfields::nextthink, G->time + 3.0f);
	// };
}

// orig_mon_demon.qc:95
void demon1_jump11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump11, 2);
	// void()    demon1_jump11    =[     $leap11,    demon1_jump12    ] {};
	QCPP_STATE(37.0f, G->demon1_jump12);
}

// orig_mon_demon.qc:96
void demon1_jump12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_jump12, 2);
	// void()    demon1_jump12    =[     $leap12,    demon1_run1    ] {};
	QCPP_STATE(38.0f, G->demon1_run1);
}

// orig_mon_demon.qc:99
void demon1_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta1, 3);
	// void()    demon1_atta1    =[    $attacka1,        demon1_atta2    ] {ai_charge(4);};
	QCPP_STATE(54.0f, G->demon1_atta2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(354919, 1, qct::ai_charge);
}

// orig_mon_demon.qc:100
void demon1_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta2, 3);
	// void()    demon1_atta2    =[    $attacka2,        demon1_atta3    ] {ai_charge(0);};
	QCPP_STATE(55.0f, G->demon1_atta3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(354923, 1, qct::ai_charge);
}

// orig_mon_demon.qc:101
void demon1_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta3, 3);
	// void()    demon1_atta3    =[    $attacka3,        demon1_atta4    ] {ai_charge(0);};
	QCPP_STATE(56.0f, G->demon1_atta4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(354927, 1, qct::ai_charge);
}

// orig_mon_demon.qc:102
void demon1_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta4, 3);
	// void()    demon1_atta4    =[    $attacka4,        demon1_atta5    ] {ai_charge(1);};
	QCPP_STATE(57.0f, G->demon1_atta5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(354931, 1, qct::ai_charge);
}

// orig_mon_demon.qc:103
void demon1_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta5, 3);
	// void()    demon1_atta5    =[    $attacka5,        demon1_atta6    ] {ai_charge(2); Demon_Melee(200);};
	QCPP_STATE(58.0f, G->demon1_atta6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(354935, 1, qct::ai_charge);
	F(OFS_PARM0) = 200.0f;
	QCPP_CALL(354937, 1, qct::Demon_Melee);
}

// orig_mon_demon.qc:104
void demon1_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta6, 3);
	// void()    demon1_atta6    =[    $attacka6,        demon1_atta7    ] {ai_charge(1);};
	QCPP_STATE(59.0f, G->demon1_atta7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(354941, 1, qct::ai_charge);
}

// orig_mon_demon.qc:105
void demon1_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta7, 3);
	// void()    demon1_atta7    =[    $attacka7,        demon1_atta8    ] {ai_charge(6);};
	QCPP_STATE(60.0f, G->demon1_atta8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(354945, 1, qct::ai_charge);
}

// orig_mon_demon.qc:106
void demon1_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta8, 3);
	// void()    demon1_atta8    =[    $attacka8,        demon1_atta9    ] {ai_charge(8);};
	QCPP_STATE(61.0f, G->demon1_atta9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(354949, 1, qct::ai_charge);
}

// orig_mon_demon.qc:107
void demon1_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta9, 3);
	// void()    demon1_atta9    =[    $attacka9,        demon1_atta10] {ai_charge(4);};
	QCPP_STATE(62.0f, G->demon1_atta10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(354953, 1, qct::ai_charge);
}

// orig_mon_demon.qc:108
void demon1_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta10, 3);
	// void()    demon1_atta10    =[    $attacka10,        demon1_atta11] {ai_charge(2);};
	QCPP_STATE(63.0f, G->demon1_atta11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(354957, 1, qct::ai_charge);
}

// orig_mon_demon.qc:109
void demon1_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta11, 3);
	// void()    demon1_atta11    =[    $attacka11,        demon1_atta12] {Demon_Melee(-200);};
	QCPP_STATE(64.0f, G->demon1_atta12);
	F(OFS_PARM0) = -200.0f;
	QCPP_CALL(354961, 1, qct::Demon_Melee);
}

// orig_mon_demon.qc:110
void demon1_atta12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta12, 3);
	// void()    demon1_atta12    =[    $attacka12,        demon1_atta13] {ai_charge(5);};
	QCPP_STATE(65.0f, G->demon1_atta13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(354965, 1, qct::ai_charge);
}

// orig_mon_demon.qc:111
void demon1_atta13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta13, 3);
	// void()    demon1_atta13    =[    $attacka13,        demon1_atta14] {ai_charge(8);};
	QCPP_STATE(66.0f, G->demon1_atta14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(354969, 1, qct::ai_charge);
}

// orig_mon_demon.qc:112
void demon1_atta14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta14, 3);
	// void()    demon1_atta14    =[    $attacka14,        demon1_atta15] {ai_charge(4);};
	QCPP_STATE(67.0f, G->demon1_atta15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(354973, 1, qct::ai_charge);
}

// orig_mon_demon.qc:113
void demon1_atta15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_atta15, 3);
	// void()    demon1_atta15    =[    $attacka15,        demon1_run1] {ai_charge(4);};
	QCPP_STATE(68.0f, G->demon1_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(354977, 1, qct::ai_charge);
}

// orig_mon_demon.qc:115
void demon1_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain1, 2);
	// void()    demon1_pain1    =[    $pain1,        demon1_pain2    ] {};
	QCPP_STATE(39.0f, G->demon1_pain2);
}

// orig_mon_demon.qc:116
void demon1_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain2, 2);
	// void()    demon1_pain2    =[    $pain2,        demon1_pain3    ] {};
	QCPP_STATE(40.0f, G->demon1_pain3);
}

// orig_mon_demon.qc:117
void demon1_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain3, 2);
	// void()    demon1_pain3    =[    $pain3,        demon1_pain4    ] {};
	QCPP_STATE(41.0f, G->demon1_pain4);
}

// orig_mon_demon.qc:118
void demon1_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain4, 2);
	// void()    demon1_pain4    =[    $pain4,        demon1_pain5    ] {};
	QCPP_STATE(42.0f, G->demon1_pain5);
}

// orig_mon_demon.qc:119
void demon1_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain5, 2);
	// void()    demon1_pain5    =[    $pain5,        demon1_pain6    ] {};
	QCPP_STATE(43.0f, G->demon1_pain6);
}

// orig_mon_demon.qc:120
void demon1_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain6, 2);
	// void()    demon1_pain6    =[    $pain6,        demon1_run1    ] {};
	QCPP_STATE(44.0f, G->demon1_run1);
}

// orig_mon_demon.qc:123
void demon1_pain (int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_pain, 3);
	const Ent self = game::self ();
	int t0;
	// if(self.touch == Demon_JumpTouch)
	if (self->touch == G->Demon_JumpTouch)
	{
		// return;
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "demon/dpain1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55575, "demon/dpain1.wav"), 1.0f, G->TRUE_);
	// if(random()*200 > damage)
	t0 = QI(qbi::random() * 200.0f);
	if (QF(t0) > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// demon1_pain1();
	qc::demon1_pain1();
	// };
}

// orig_mon_demon.qc:139
void demon1_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die1, 7);
	// void()    demon1_die1        =[    $death1,        demon1_die2    ] {
	QCPP_STATE(45.0f, G->demon1_die2);
	// sound(self, CHAN_VOICE, "demon/ddeath.wav", 1, ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55572, "demon/ddeath.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(355021, 5, qct::sound);
}

// orig_mon_demon.qc:141
void demon1_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die2, 2);
	// void()    demon1_die2        =[    $death2,        demon1_die3    ] {};
	QCPP_STATE(46.0f, G->demon1_die3);
}

// orig_mon_demon.qc:142
void demon1_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die3, 2);
	// void()    demon1_die3        =[    $death3,        demon1_die4    ] {};
	QCPP_STATE(47.0f, G->demon1_die4);
}

// orig_mon_demon.qc:143
void demon1_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die4, 2);
	// void()    demon1_die4        =[    $death4,        demon1_die5    ] {};
	QCPP_STATE(48.0f, G->demon1_die5);
}

// orig_mon_demon.qc:144
void demon1_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die5, 2);
	// void()    demon1_die5        =[    $death5,        demon1_die6    ] {};
	QCPP_STATE(49.0f, G->demon1_die6);
}

// orig_mon_demon.qc:145
void demon1_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die6, 4);
	const Ent self = game::self ();
	// void()    demon1_die6        =[    $death6,        demon1_die7    ]
	QCPP_STATE(50.0f, G->demon1_die7);
	// {self.solid = SOLID_NOT;};
	self.set (&qfields::solid, 0.0f);
}

// orig_mon_demon.qc:147
void demon1_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die7, 2);
	// void()    demon1_die7        =[    $death7,        demon1_die8    ] {};
	QCPP_STATE(51.0f, G->demon1_die8);
}

// orig_mon_demon.qc:148
void demon1_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die8, 2);
	// void()    demon1_die8        =[    $death8,        demon1_die9    ] {};
	QCPP_STATE(52.0f, G->demon1_die9);
}

// orig_mon_demon.qc:149
void demon1_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon1_die9, 2);
	// void()    demon1_die9        =[    $death9,        demon1_die9 ] { monster_check_remove_corpse(); };
	QCPP_STATE(53.0f, G->demon1_die9);
	QCPP_CALL(355040, 0, qct::monster_check_remove_corpse);
}

// orig_mon_demon.qc:152
void demon_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::demon_die, 3);
	const Ent self = game::self ();
	// if(self.health < -80)
	if (self->health < -80.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_demon.mdl", self.health);
		qc::ThrowHead(QSTR(53708, "progs/h_demon.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// return;
		return;
	}
	// demon1_die1();
	qc::demon1_die1();
	// };
}

// orig_mon_demon.qc:170
void Demon_MeleeAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Demon_MeleeAttack, 1);
	// demon1_atta1();
	QCPP_CALL(355066, 0, qct::demon1_atta1);
	// };
}

/*QUAKED monster_demon1 (1 0 0) (-32 -32 -24) (32 32 64) Ambush

*/
// orig_mon_demon.qc:179
void monster_demon1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_demon1, 6);
	const Ent self = game::self ();
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_demon, $death9, $death1, -1, -1); // VR: knocked down (vr_knockdown.qc): its death backwards
	qc::VR_Knockdown_SetupReverse(G->cvarh_vr_knockdown_chance_demon, 53.0f, 45.0f, -1.0f, -1.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(VR_SF_SpawnInhibited()) return; // (the ruleset's coop bits, as every other monster's: it had none)
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// precache_model("progs/demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(55468, "progs/demon.mdl"));
	// precache_model("progs/h_demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(53708, "progs/h_demon.mdl"));
	// precache_sound("demon/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55572, "demon/ddeath.wav"));
	// precache_sound("demon/dhit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55573, "demon/dhit2.wav"));
	// precache_sound("demon/djump.wav");
	QBUILTIN(qb::precache_sound, QSTR(55574, "demon/djump.wav"));
	// precache_sound("demon/dpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55575, "demon/dpain1.wav"));
	// precache_sound("demon/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55576, "demon/idle1.wav"));
	// precache_sound("demon/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53632, "demon/sight2.wav"));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 300;
	self.set (&qfields::health, 300.0f);
	// self.th_stand = demon1_stand1;
	self.set (&qfields::th_stand, G->demon1_stand1);
	// self.th_walk = demon1_walk1;
	self.set (&qfields::th_walk, G->demon1_walk1);
	// self.th_run = demon1_run1;
	self.set (&qfields::th_run, G->demon1_run1);
	// self.th_die = demon_die;
	self.set (&qfields::th_die, G->demon_die);
	// self.th_melee = Demon_MeleeAttack;        // one of two attacks
	self.set (&qfields::th_melee, G->Demon_MeleeAttack);
	// self.th_missile = demon1_jump1;            // jump attack
	self.set (&qfields::th_missile, G->demon1_jump1);
	// self.th_pain = demon1_pain;
	self.set (&qfields::th_pain, G->demon1_pain);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = demon1_start;
		self.set (&qfields::use, G->demon1_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/demon.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55468, "progs/demon.mdl"));
	// setsize(self, '-16 -16 -24', '16 16 24');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 24.0f));
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}

// orig_mon_demon.qc:247
float CheckDemonMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckDemonMelee, 2);
	const Ent self = game::self ();
	// if(enemy_range == RANGE_MELEE && !VR_NAV_MeleeOff()) // QVR: not at a foe on another level it can walk to
	if (G->enemy_range == G->cVR_OffHand && !qc::VR_NAV_MeleeOff())
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// orig_mon_demon.qc:263
float CheckDemonJump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckDemonJump, 14);
	const Ent self = game::self ();
	float d, t1, t2;
	glm::vec3 dist;
	// if(self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->mins.z;
	t2 = E(self->enemy)->origin.z + E(self->enemy)->mins.z;
	// + 0.75 * self.enemy.size_z)
	if (t1 > (t2 + (0.75f * E(self->enemy)->size.z)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->maxs.z;
	t2 = E(self->enemy)->origin.z + E(self->enemy)->mins.z;
	// + 0.25 * self.enemy.size_z)
	if (t1 < (t2 + (0.25f * E(self->enemy)->size.z)))
	{
		// return FALSE;
		return 0.0f;
	}
	// dist = self.enemy.origin - self.origin;
	dist = E(self->enemy)->origin - self->origin;
	// dist_z = 0;
	dist.z = 0.0f;
	// d = vlen(dist);
	d = qbi::vlen(dist);
	// if(d < 100)
	if (d < 100.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(d > 200)
	if (d > 200.0f)
	{
		// if(random() < 0.9)
		t1 = qbi::random() < 0.899999976f;
		if (QI(t1))
		{
			// return FALSE;
			return 0.0f;
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// orig_mon_demon.qc:293
float DemonCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DemonCheckAttack, 1);
	const Ent self = game::self ();
	float t0;
	// if(CheckDemonMelee ())
	t0 = qc::CheckDemonMelee() != 0.0f;
	if (QI(t0))
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// if(CheckDemonJump ())
	t0 = qc::CheckDemonJump() != 0.0f;
	if (QI(t0))
	{
		// self.attack_state = AS_MISSILE;
		self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// sound(self, CHAN_VOICE, "demon/djump.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55574, "demon/djump.wav"), 1.0f, G->TRUE_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// orig_mon_demon.qc:315
void Demon_Melee (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Demon_Melee, 1);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// VR_MeleeArc_Face(); // QVR: (melee arc: fight.qc)
	qc::VR_MeleeArc_Face();
	// walkmove(self.ideal_yaw, 12);    // allow a little closing
	QBUILTIN(qb::walkmove, E(G->self)->ideal_yaw, 12.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI(qc::VR_MeleeBlow_Near(100.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// sound(self, CHAN_WEAPON, "demon/dhit2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55573, "demon/dhit2.wav"), 1.0f, G->TRUE_);
	// ldmg = 10 + 5*random();
	t0 = QI(5.0f * qbi::random());
	ldmg = 10.0f + QF(t0);
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ldmg);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// SpawnMeatSpray (self.origin + v_forward*16, side * v_right);
	v0 = E(G->self)->origin + (G->v_forward * 16.0f);
	qc::SpawnMeatSpray(v0, side * G->v_right);
	// };
}

// orig_mon_demon.qc:337
void Demon_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Demon_JumpTouch, 3);
	float ldmg, t0;
	// if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// if(vlen(self.velocity) > 400)
		t0 = qbi::vlen(E(G->self)->velocity) > 400.0f;
		if (QI(t0))
		{
			// ldmg = 40 + 10*random();
			t0 = 10.0f * qbi::random();
			ldmg = 40.0f + t0;
			// VR_MeleeBlow_Leap(); // QVR: (printed: vr_enemy_melee_arc_debug)
			qc::VR_MeleeBlow_Leap();
			// T_Damage(other, self, self, ldmg);
			qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), ldmg);
			// if(VR_Leap_BlowEnded())
			t0 = qc::VR_Leap_BlowEnded() != 0.0f;
			if (QI(t0))
			{
				// return; // a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				return;
			}
			// if(!checkbottom(self))
		}
	}
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			game::self ().set (&qfields::touch, G->SUB_Null);
			// self.think = demon1_jump1;
			game::self ().set (&qfields::think, G->demon1_jump1);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return;    // not on ground yet
		return;
	}
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// self.think = demon1_jump11;
	game::self ().set (&qfields::think, G->demon1_jump11);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void demon1_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand1 ();
	QCPP_DONEG();
}
void demon1_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand2 ();
	QCPP_DONEG();
}
void demon1_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand3 ();
	QCPP_DONEG();
}
void demon1_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand4 ();
	QCPP_DONEG();
}
void demon1_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand5 ();
	QCPP_DONEG();
}
void demon1_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand6 ();
	QCPP_DONEG();
}
void demon1_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand7 ();
	QCPP_DONEG();
}
void demon1_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand8 ();
	QCPP_DONEG();
}
void demon1_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand9 ();
	QCPP_DONEG();
}
void demon1_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand10 ();
	QCPP_DONEG();
}
void demon1_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand11 ();
	QCPP_DONEG();
}
void demon1_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand12 ();
	QCPP_DONEG();
}
void demon1_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_stand13 ();
	QCPP_DONEG();
}
void demon1_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk1 ();
	QCPP_DONEG();
}
void demon1_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk2 ();
	QCPP_DONEG();
}
void demon1_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk3 ();
	QCPP_DONEG();
}
void demon1_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk4 ();
	QCPP_DONEG();
}
void demon1_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk5 ();
	QCPP_DONEG();
}
void demon1_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk6 ();
	QCPP_DONEG();
}
void demon1_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk7 ();
	QCPP_DONEG();
}
void demon1_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_walk8 ();
	QCPP_DONEG();
}
void demon1_run1 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_run1 ();
	QCPP_DONEG();
}
void demon1_run2 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_run2 ();
	QCPP_DONEG();
}
void demon1_run3 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_run3 ();
	QCPP_DONEG();
}
void demon1_run4 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_run4 ();
	QCPP_DONEG();
}
void demon1_run5 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_run5 ();
	QCPP_DONEG();
}
void demon1_run6 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_run6 ();
	QCPP_DONEG();
}
void demon1_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump1 ();
	QCPP_DONEG();
}
void demon1_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump2 ();
	QCPP_DONEG();
}
void demon1_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump3 ();
	QCPP_DONEG();
}
void demon1_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump4 ();
	QCPP_DONEG();
}
void demon1_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump5 ();
	QCPP_DONEG();
}
void demon1_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump6 ();
	QCPP_DONEG();
}
void demon1_jump7 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump7 ();
	QCPP_DONEG();
}
void demon1_jump8 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump8 ();
	QCPP_DONEG();
}
void demon1_jump9 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump9 ();
	QCPP_DONEG();
}
void demon1_jump10 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump10 ();
	QCPP_DONEG();
}
void demon1_jump11 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump11 ();
	QCPP_DONEG();
}
void demon1_jump12 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_jump12 ();
	QCPP_DONEG();
}
void demon1_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta1 ();
	QCPP_DONEG();
}
void demon1_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta2 ();
	QCPP_DONEG();
}
void demon1_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta3 ();
	QCPP_DONEG();
}
void demon1_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta4 ();
	QCPP_DONEG();
}
void demon1_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta5 ();
	QCPP_DONEG();
}
void demon1_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta6 ();
	QCPP_DONEG();
}
void demon1_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta7 ();
	QCPP_DONEG();
}
void demon1_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta8 ();
	QCPP_DONEG();
}
void demon1_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta9 ();
	QCPP_DONEG();
}
void demon1_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta10 ();
	QCPP_DONEG();
}
void demon1_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta11 ();
	QCPP_DONEG();
}
void demon1_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta12 ();
	QCPP_DONEG();
}
void demon1_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta13 ();
	QCPP_DONEG();
}
void demon1_atta14 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta14 ();
	QCPP_DONEG();
}
void demon1_atta15 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_atta15 ();
	QCPP_DONEG();
}
void demon1_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_pain1 ();
	QCPP_DONEG();
}
void demon1_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_pain2 ();
	QCPP_DONEG();
}
void demon1_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_pain3 ();
	QCPP_DONEG();
}
void demon1_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_pain4 ();
	QCPP_DONEG();
}
void demon1_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_pain5 ();
	QCPP_DONEG();
}
void demon1_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_pain6 ();
	QCPP_DONEG();
}
void demon1_pain ()
{
	float *const qg = qcvm->globals;
	qc::demon1_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void demon1_die1 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die1 ();
	QCPP_DONEG();
}
void demon1_die2 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die2 ();
	QCPP_DONEG();
}
void demon1_die3 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die3 ();
	QCPP_DONEG();
}
void demon1_die4 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die4 ();
	QCPP_DONEG();
}
void demon1_die5 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die5 ();
	QCPP_DONEG();
}
void demon1_die6 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die6 ();
	QCPP_DONEG();
}
void demon1_die7 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die7 ();
	QCPP_DONEG();
}
void demon1_die8 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die8 ();
	QCPP_DONEG();
}
void demon1_die9 ()
{
	float *const qg = qcvm->globals;
	qc::demon1_die9 ();
	QCPP_DONEG();
}
void demon_die ()
{
	float *const qg = qcvm->globals;
	qc::demon_die ();
	QCPP_DONEG();
}
void Demon_MeleeAttack ()
{
	float *const qg = qcvm->globals;
	qc::Demon_MeleeAttack ();
	QCPP_DONEG();
}
void monster_demon1 ()
{
	float *const qg = qcvm->globals;
	qc::monster_demon1 ();
	QCPP_DONEG();
}
void CheckDemonMelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CheckDemonMelee ();
}
void CheckDemonJump ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CheckDemonJump ();
}
void DemonCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DemonCheckAttack ();
}
void Demon_Melee ()
{
	float *const qg = qcvm->globals;
	qc::Demon_Melee (F(OFS_PARM0));
	QCPP_DONEG();
}
void Demon_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::Demon_JumpTouch ();
	QCPP_DONEG();
}
} // namespace qct
