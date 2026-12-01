// orig_mon_boss.cpp -- the game code of QuakeC's orig_mon_boss.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_boss.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/orig_mon_boss.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int target = 90;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int boss_face = 4820;
constexpr int boss_rise1 = 4821;
constexpr int boss_rise2 = 4822;
constexpr int boss_rise3 = 4823;
constexpr int boss_rise4 = 4824;
constexpr int boss_rise5 = 4825;
constexpr int boss_rise6 = 4826;
constexpr int boss_rise7 = 4827;
constexpr int boss_rise8 = 4828;
constexpr int boss_rise9 = 4829;
constexpr int boss_rise10 = 4830;
constexpr int boss_rise11 = 4831;
constexpr int boss_rise12 = 4832;
constexpr int boss_rise13 = 4833;
constexpr int boss_rise14 = 4834;
constexpr int boss_rise15 = 4835;
constexpr int boss_rise16 = 4836;
constexpr int boss_rise17 = 4837;
constexpr int boss_idle1 = 4838;
constexpr int boss_idle2 = 4839;
constexpr int boss_idle3 = 4840;
constexpr int boss_idle4 = 4841;
constexpr int boss_idle5 = 4842;
constexpr int boss_idle6 = 4843;
constexpr int boss_idle7 = 4844;
constexpr int boss_idle8 = 4845;
constexpr int boss_idle9 = 4846;
constexpr int boss_idle10 = 4847;
constexpr int boss_idle11 = 4848;
constexpr int boss_idle12 = 4849;
constexpr int boss_idle13 = 4850;
constexpr int boss_idle14 = 4851;
constexpr int boss_idle15 = 4852;
constexpr int boss_idle16 = 4853;
constexpr int boss_idle17 = 4854;
constexpr int boss_idle18 = 4855;
constexpr int boss_idle19 = 4856;
constexpr int boss_idle20 = 4857;
constexpr int boss_idle21 = 4858;
constexpr int boss_idle22 = 4859;
constexpr int boss_idle23 = 4860;
constexpr int boss_idle24 = 4861;
constexpr int boss_idle25 = 4862;
constexpr int boss_idle26 = 4863;
constexpr int boss_idle27 = 4864;
constexpr int boss_idle28 = 4865;
constexpr int boss_idle29 = 4866;
constexpr int boss_idle30 = 4867;
constexpr int boss_idle31 = 4868;
constexpr int boss_missile1 = 4869;
constexpr int boss_missile2 = 4870;
constexpr int boss_missile3 = 4871;
constexpr int boss_missile4 = 4872;
constexpr int boss_missile5 = 4873;
constexpr int boss_missile6 = 4874;
constexpr int boss_missile7 = 4875;
constexpr int boss_missile8 = 4876;
constexpr int boss_missile9 = 4877;
constexpr int boss_missile10 = 4878;
constexpr int boss_missile11 = 4879;
constexpr int boss_missile12 = 4880;
constexpr int boss_missile13 = 4881;
constexpr int boss_missile14 = 4882;
constexpr int boss_missile15 = 4883;
constexpr int boss_missile16 = 4884;
constexpr int boss_missile17 = 4885;
constexpr int boss_missile18 = 4886;
constexpr int boss_missile19 = 4887;
constexpr int boss_missile20 = 4888;
constexpr int boss_missile21 = 4889;
constexpr int boss_missile22 = 4890;
constexpr int boss_missile23 = 4891;
constexpr int boss_shocka1 = 4892;
constexpr int boss_shocka2 = 4893;
constexpr int boss_shocka3 = 4894;
constexpr int boss_shocka4 = 4895;
constexpr int boss_shocka5 = 4896;
constexpr int boss_shocka6 = 4897;
constexpr int boss_shocka7 = 4898;
constexpr int boss_shocka8 = 4899;
constexpr int boss_shocka9 = 4900;
constexpr int boss_shocka10 = 4901;
constexpr int boss_shockb1 = 4902;
constexpr int boss_shockb2 = 4903;
constexpr int boss_shockb3 = 4904;
constexpr int boss_shockb4 = 4905;
constexpr int boss_shockb5 = 4906;
constexpr int boss_shockb6 = 4907;
constexpr int boss_shockb7 = 4908;
constexpr int boss_shockb8 = 4909;
constexpr int boss_shockb9 = 4910;
constexpr int boss_shockb10 = 4911;
constexpr int boss_shockc1 = 4912;
constexpr int boss_shockc2 = 4913;
constexpr int boss_shockc3 = 4914;
constexpr int boss_shockc4 = 4915;
constexpr int boss_shockc5 = 4916;
constexpr int boss_shockc6 = 4917;
constexpr int boss_shockc7 = 4918;
constexpr int boss_shockc8 = 4919;
constexpr int boss_shockc9 = 4920;
constexpr int boss_shockc10 = 4921;
constexpr int boss_death1 = 4922;
constexpr int boss_death2 = 4923;
constexpr int boss_death3 = 4924;
constexpr int boss_death4 = 4925;
constexpr int boss_death5 = 4926;
constexpr int boss_death6 = 4927;
constexpr int boss_death7 = 4928;
constexpr int boss_death8 = 4929;
constexpr int boss_death9 = 4930;
constexpr int boss_death10 = 4931;
constexpr int boss_missile = 4932;
constexpr int boss_awake = 4933;
constexpr int monster_boss = 4934;
constexpr int lightning_fire = 4935;
constexpr int lightning_use = 4936;
constexpr int event_lightning = 4937;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss1_death_wav {61930}; // "boss1/death.wav"
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm boss1_pain_wav {61941}; // "boss1/pain.wav"
constexpr game::StrImm boss1_sight1_wav {61923}; // "boss1/sight1.wav"
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm missing_lightning_targets_nl {61942}; // "missing lightning targets\n"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_boss_mdl {56466}; // "progs/boss.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_boss.qc:38
void boss_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_face);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float selectedGate;
	int selectedTarget, t0;
	// if(self.enemy.health <= 0 || random() < 0.02)
	t0 = QI (E (self->enemy)->health <= 0.0f);
	if (!t0)
	{
		t1 = qbi::random () < 0.0199999996f;
	}
	if (QF (t0) || t1)
	{
		// self.enemy = VR_NextPlayer(self.enemy);
		self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		// if(!self.enemy)
		if (!self->enemy)
		{
			// self.enemy = VR_NextPlayer(self.enemy);
			self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		}
		// float selectedGate = self.vr_ai_gate;
	}
	selectedGate = self->vr_ai_gate;
	// entity selectedTarget = self.vr_ai_target;
	selectedTarget = self->vr_ai_target.ofs ();
	// if(!visible(self.enemy) && selectedGate > 0 && selectedTarget == self.enemy)
	t0 = QI (!qc::visible (self, self->enemy));
	t1 = selectedGate > 0.0f;
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = selectedTarget == self->enemy.ofs ();
	}
	if (QF (t0) && t1)
	{
		// self.vr_ai_gate = selectedGate; // Retain the route so the firing-frame check cancels a closed gate.
		self.set (&qfields::vr_ai_gate, selectedGate);
	}
	// ai_face();
	qc::ai_face (self);
	// };
}

// orig_mon_boss.qc:54
void boss_rise1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise1);
	// void() boss_rise1    =[    $rise1, boss_rise2 ] {
	self.state (0.0f, G->boss_rise2);
	// sound(self, CHAN_WEAPON, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_boss.qc:57
void boss_rise2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise2);
	// void() boss_rise2    =[    $rise2, boss_rise3 ] {
	self.state (1.0f, G->boss_rise3);
	// sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_boss.qc:60
void boss_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise3);
	// void() boss_rise3    =[    $rise3, boss_rise4 ] {};
	game::self ().state (2.0f, G->boss_rise4);
}

// orig_mon_boss.qc:61
void boss_rise4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise4);
	// void() boss_rise4    =[    $rise4, boss_rise5 ] {};
	game::self ().state (3.0f, G->boss_rise5);
}

// orig_mon_boss.qc:62
void boss_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise5);
	// void() boss_rise5    =[    $rise5, boss_rise6 ] {};
	game::self ().state (4.0f, G->boss_rise6);
}

// orig_mon_boss.qc:63
void boss_rise6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise6);
	// void() boss_rise6    =[    $rise6, boss_rise7 ] {};
	game::self ().state (5.0f, G->boss_rise7);
}

// orig_mon_boss.qc:64
void boss_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise7);
	// void() boss_rise7    =[    $rise7, boss_rise8 ] {};
	game::self ().state (6.0f, G->boss_rise8);
}

// orig_mon_boss.qc:65
void boss_rise8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise8);
	// void() boss_rise8    =[    $rise8, boss_rise9 ] {};
	game::self ().state (7.0f, G->boss_rise9);
}

// orig_mon_boss.qc:66
void boss_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise9);
	// void() boss_rise9    =[    $rise9, boss_rise10 ] {};
	game::self ().state (8.0f, G->boss_rise10);
}

// orig_mon_boss.qc:67
void boss_rise10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise10);
	// void() boss_rise10    =[    $rise10, boss_rise11 ] {};
	game::self ().state (9.0f, G->boss_rise11);
}

// orig_mon_boss.qc:68
void boss_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise11);
	// void() boss_rise11    =[    $rise11, boss_rise12 ] {};
	game::self ().state (10.0f, G->boss_rise12);
}

// orig_mon_boss.qc:69
void boss_rise12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise12);
	// void() boss_rise12    =[    $rise12, boss_rise13 ] {};
	game::self ().state (11.0f, G->boss_rise13);
}

// orig_mon_boss.qc:70
void boss_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise13);
	// void() boss_rise13    =[    $rise13, boss_rise14 ] {};
	game::self ().state (12.0f, G->boss_rise14);
}

// orig_mon_boss.qc:71
void boss_rise14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise14);
	// void() boss_rise14    =[    $rise14, boss_rise15 ] {};
	game::self ().state (13.0f, G->boss_rise15);
}

// orig_mon_boss.qc:72
void boss_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise15);
	// void() boss_rise15    =[    $rise15, boss_rise16 ] {};
	game::self ().state (14.0f, G->boss_rise16);
}

// orig_mon_boss.qc:73
void boss_rise16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise16);
	// void() boss_rise16    =[    $rise16, boss_rise17 ] {};
	game::self ().state (15.0f, G->boss_rise17);
}

// orig_mon_boss.qc:74
void boss_rise17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise17);
	// void() boss_rise17    =[    $rise17, boss_missile1 ] {};
	game::self ().state (16.0f, G->boss_missile1);
}

// orig_mon_boss.qc:76
void boss_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle1);
	// void() boss_idle1    =[    $walk1, boss_idle2 ]
	game::self ().state (17.0f, G->boss_idle2);
	// };
}

// orig_mon_boss.qc:80
void boss_idle2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle2);
	// void() boss_idle2    =[    $walk2, boss_idle3 ] {boss_face();};
	self.state (18.0f, G->boss_idle3);
	qc::boss_face (self);
}

// orig_mon_boss.qc:81
void boss_idle3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle3);
	// void() boss_idle3    =[    $walk3, boss_idle4 ] {boss_face();};
	self.state (19.0f, G->boss_idle4);
	qc::boss_face (self);
}

// orig_mon_boss.qc:82
void boss_idle4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle4);
	// void() boss_idle4    =[    $walk4, boss_idle5 ] {boss_face();};
	self.state (20.0f, G->boss_idle5);
	qc::boss_face (self);
}

// orig_mon_boss.qc:83
void boss_idle5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle5);
	// void() boss_idle5    =[    $walk5, boss_idle6 ] {boss_face();};
	self.state (21.0f, G->boss_idle6);
	qc::boss_face (self);
}

// orig_mon_boss.qc:84
void boss_idle6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle6);
	// void() boss_idle6    =[    $walk6, boss_idle7 ] {boss_face();};
	self.state (22.0f, G->boss_idle7);
	qc::boss_face (self);
}

// orig_mon_boss.qc:85
void boss_idle7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle7);
	// void() boss_idle7    =[    $walk7, boss_idle8 ] {boss_face();};
	self.state (23.0f, G->boss_idle8);
	qc::boss_face (self);
}

// orig_mon_boss.qc:86
void boss_idle8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle8);
	// void() boss_idle8    =[    $walk8, boss_idle9 ] {boss_face();};
	self.state (24.0f, G->boss_idle9);
	qc::boss_face (self);
}

// orig_mon_boss.qc:87
void boss_idle9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle9);
	// void() boss_idle9    =[    $walk9, boss_idle10 ] {boss_face();};
	self.state (25.0f, G->boss_idle10);
	qc::boss_face (self);
}

// orig_mon_boss.qc:88
void boss_idle10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle10);
	// void() boss_idle10    =[    $walk10, boss_idle11 ] {boss_face();};
	self.state (26.0f, G->boss_idle11);
	qc::boss_face (self);
}

// orig_mon_boss.qc:89
void boss_idle11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle11);
	// void() boss_idle11    =[    $walk11, boss_idle12 ] {boss_face();};
	self.state (27.0f, G->boss_idle12);
	qc::boss_face (self);
}

// orig_mon_boss.qc:90
void boss_idle12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle12);
	// void() boss_idle12    =[    $walk12, boss_idle13 ] {boss_face();};
	self.state (28.0f, G->boss_idle13);
	qc::boss_face (self);
}

// orig_mon_boss.qc:91
void boss_idle13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle13);
	// void() boss_idle13    =[    $walk13, boss_idle14 ] {boss_face();};
	self.state (29.0f, G->boss_idle14);
	qc::boss_face (self);
}

// orig_mon_boss.qc:92
void boss_idle14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle14);
	// void() boss_idle14    =[    $walk14, boss_idle15 ] {boss_face();};
	self.state (30.0f, G->boss_idle15);
	qc::boss_face (self);
}

// orig_mon_boss.qc:93
void boss_idle15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle15);
	// void() boss_idle15    =[    $walk15, boss_idle16 ] {boss_face();};
	self.state (31.0f, G->boss_idle16);
	qc::boss_face (self);
}

// orig_mon_boss.qc:94
void boss_idle16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle16);
	// void() boss_idle16    =[    $walk16, boss_idle17 ] {boss_face();};
	self.state (32.0f, G->boss_idle17);
	qc::boss_face (self);
}

// orig_mon_boss.qc:95
void boss_idle17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle17);
	// void() boss_idle17    =[    $walk17, boss_idle18 ] {boss_face();};
	self.state (33.0f, G->boss_idle18);
	qc::boss_face (self);
}

// orig_mon_boss.qc:96
void boss_idle18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle18);
	// void() boss_idle18    =[    $walk18, boss_idle19 ] {boss_face();};
	self.state (34.0f, G->boss_idle19);
	qc::boss_face (self);
}

// orig_mon_boss.qc:97
void boss_idle19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle19);
	// void() boss_idle19    =[    $walk19, boss_idle20 ] {boss_face();};
	self.state (35.0f, G->boss_idle20);
	qc::boss_face (self);
}

// orig_mon_boss.qc:98
void boss_idle20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle20);
	// void() boss_idle20    =[    $walk20, boss_idle21 ] {boss_face();};
	self.state (36.0f, G->boss_idle21);
	qc::boss_face (self);
}

// orig_mon_boss.qc:99
void boss_idle21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle21);
	// void() boss_idle21    =[    $walk21, boss_idle22 ] {boss_face();};
	self.state (37.0f, G->boss_idle22);
	qc::boss_face (self);
}

// orig_mon_boss.qc:100
void boss_idle22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle22);
	// void() boss_idle22    =[    $walk22, boss_idle23 ] {boss_face();};
	self.state (38.0f, G->boss_idle23);
	qc::boss_face (self);
}

// orig_mon_boss.qc:101
void boss_idle23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle23);
	// void() boss_idle23    =[    $walk23, boss_idle24 ] {boss_face();};
	self.state (39.0f, G->boss_idle24);
	qc::boss_face (self);
}

// orig_mon_boss.qc:102
void boss_idle24 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle24);
	// void() boss_idle24    =[    $walk24, boss_idle25 ] {boss_face();};
	self.state (40.0f, G->boss_idle25);
	qc::boss_face (self);
}

// orig_mon_boss.qc:103
void boss_idle25 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle25);
	// void() boss_idle25    =[    $walk25, boss_idle26 ] {boss_face();};
	self.state (41.0f, G->boss_idle26);
	qc::boss_face (self);
}

// orig_mon_boss.qc:104
void boss_idle26 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle26);
	// void() boss_idle26    =[    $walk26, boss_idle27 ] {boss_face();};
	self.state (42.0f, G->boss_idle27);
	qc::boss_face (self);
}

// orig_mon_boss.qc:105
void boss_idle27 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle27);
	// void() boss_idle27    =[    $walk27, boss_idle28 ] {boss_face();};
	self.state (43.0f, G->boss_idle28);
	qc::boss_face (self);
}

// orig_mon_boss.qc:106
void boss_idle28 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle28);
	// void() boss_idle28    =[    $walk28, boss_idle29 ] {boss_face();};
	self.state (44.0f, G->boss_idle29);
	qc::boss_face (self);
}

// orig_mon_boss.qc:107
void boss_idle29 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle29);
	// void() boss_idle29    =[    $walk29, boss_idle30 ] {boss_face();};
	self.state (45.0f, G->boss_idle30);
	qc::boss_face (self);
}

// orig_mon_boss.qc:108
void boss_idle30 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle30);
	// void() boss_idle30    =[    $walk30, boss_idle31 ] {boss_face();};
	self.state (46.0f, G->boss_idle31);
	qc::boss_face (self);
}

// orig_mon_boss.qc:109
void boss_idle31 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle31);
	// void() boss_idle31    =[    $walk31, boss_idle1 ] {boss_face();};
	self.state (47.0f, G->boss_idle1);
	qc::boss_face (self);
}

// orig_mon_boss.qc:111
void boss_missile1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile1);
	// void() boss_missile1    =[    $attack1, boss_missile2 ] {boss_face();};
	self.state (57.0f, G->boss_missile2);
	qc::boss_face (self);
}

// orig_mon_boss.qc:112
void boss_missile2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile2);
	// void() boss_missile2    =[    $attack2, boss_missile3 ] {boss_face();};
	self.state (58.0f, G->boss_missile3);
	qc::boss_face (self);
}

// orig_mon_boss.qc:113
void boss_missile3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile3);
	// void() boss_missile3    =[    $attack3, boss_missile4 ] {boss_face();};
	self.state (59.0f, G->boss_missile4);
	qc::boss_face (self);
}

// orig_mon_boss.qc:114
void boss_missile4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile4);
	// void() boss_missile4    =[    $attack4, boss_missile5 ] {boss_face();};
	self.state (60.0f, G->boss_missile5);
	qc::boss_face (self);
}

// orig_mon_boss.qc:115
void boss_missile5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile5);
	// void() boss_missile5    =[    $attack5, boss_missile6 ] {boss_face();};
	self.state (61.0f, G->boss_missile6);
	qc::boss_face (self);
}

// orig_mon_boss.qc:116
void boss_missile6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile6);
	// void() boss_missile6    =[    $attack6, boss_missile7 ] {boss_face();};
	self.state (62.0f, G->boss_missile7);
	qc::boss_face (self);
}

// orig_mon_boss.qc:117
void boss_missile7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile7);
	// void() boss_missile7    =[    $attack7, boss_missile8 ] {boss_face();};
	self.state (63.0f, G->boss_missile8);
	qc::boss_face (self);
}

// orig_mon_boss.qc:118
void boss_missile8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile8);
	// void() boss_missile8    =[    $attack8, boss_missile9 ] {boss_face();};
	self.state (64.0f, G->boss_missile9);
	qc::boss_face (self);
}

// orig_mon_boss.qc:119
void boss_missile9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile9);
	// void() boss_missile9    =[    $attack9, boss_missile10 ] {boss_missile(0, '100 100 200');};
	game::self ().state (65.0f, G->boss_missile10);
	qc::boss_missile (0.0f, glm::vec3 (100.0f, 100.0f, 200.0f));
}

// orig_mon_boss.qc:120
void boss_missile10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile10);
	// void() boss_missile10    =[    $attack10, boss_missile11 ] {boss_face();};
	self.state (66.0f, G->boss_missile11);
	qc::boss_face (self);
}

// orig_mon_boss.qc:121
void boss_missile11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile11);
	// void() boss_missile11    =[    $attack11, boss_missile12 ] {boss_face();};
	self.state (67.0f, G->boss_missile12);
	qc::boss_face (self);
}

// orig_mon_boss.qc:122
void boss_missile12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile12);
	// void() boss_missile12    =[    $attack12, boss_missile13 ] {boss_face();};
	self.state (68.0f, G->boss_missile13);
	qc::boss_face (self);
}

// orig_mon_boss.qc:123
void boss_missile13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile13);
	// void() boss_missile13    =[    $attack13, boss_missile14 ] {boss_face();};
	self.state (69.0f, G->boss_missile14);
	qc::boss_face (self);
}

// orig_mon_boss.qc:124
void boss_missile14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile14);
	// void() boss_missile14    =[    $attack14, boss_missile15 ] {boss_face();};
	self.state (70.0f, G->boss_missile15);
	qc::boss_face (self);
}

// orig_mon_boss.qc:125
void boss_missile15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile15);
	// void() boss_missile15    =[    $attack15, boss_missile16 ] {boss_face();};
	self.state (71.0f, G->boss_missile16);
	qc::boss_face (self);
}

// orig_mon_boss.qc:126
void boss_missile16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile16);
	// void() boss_missile16    =[    $attack16, boss_missile17 ] {boss_face();};
	self.state (72.0f, G->boss_missile17);
	qc::boss_face (self);
}

// orig_mon_boss.qc:127
void boss_missile17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile17);
	// void() boss_missile17    =[    $attack17, boss_missile18 ] {boss_face();};
	self.state (73.0f, G->boss_missile18);
	qc::boss_face (self);
}

// orig_mon_boss.qc:128
void boss_missile18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile18);
	// void() boss_missile18    =[    $attack18, boss_missile19 ] {boss_face();};
	self.state (74.0f, G->boss_missile19);
	qc::boss_face (self);
}

// orig_mon_boss.qc:129
void boss_missile19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile19);
	// void() boss_missile19    =[    $attack19, boss_missile20 ] {boss_face();};
	self.state (75.0f, G->boss_missile20);
	qc::boss_face (self);
}

// orig_mon_boss.qc:130
void boss_missile20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile20);
	// void() boss_missile20    =[    $attack20, boss_missile21 ] {boss_missile(0, '100 -100 200');};
	game::self ().state (76.0f, G->boss_missile21);
	qc::boss_missile (0.0f, glm::vec3 (100.0f, -100.0f, 200.0f));
}

// orig_mon_boss.qc:131
void boss_missile21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile21);
	// void() boss_missile21    =[    $attack21, boss_missile22 ] {boss_face();};
	self.state (77.0f, G->boss_missile22);
	qc::boss_face (self);
}

// orig_mon_boss.qc:132
void boss_missile22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile22);
	// void() boss_missile22    =[    $attack22, boss_missile23 ] {boss_missile(1, '100 -100 200');};
	game::self ().state (78.0f, G->boss_missile23);
	qc::boss_missile (1.0f, glm::vec3 (100.0f, -100.0f, 200.0f));
}

// orig_mon_boss.qc:133
void boss_missile23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile23);
	// void() boss_missile23    =[    $attack23, boss_missile1 ] {boss_face();};
	self.state (79.0f, G->boss_missile1);
	qc::boss_face (self);
}

// orig_mon_boss.qc:135
void boss_shocka1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka1);
	// void() boss_shocka1 =[    $shocka1, boss_shocka2 ] {};
	game::self ().state (80.0f, G->boss_shocka2);
}

// orig_mon_boss.qc:136
void boss_shocka2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka2);
	// void() boss_shocka2 =[    $shocka2, boss_shocka3 ] {};
	game::self ().state (81.0f, G->boss_shocka3);
}

// orig_mon_boss.qc:137
void boss_shocka3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka3);
	// void() boss_shocka3 =[    $shocka3, boss_shocka4 ] {};
	game::self ().state (82.0f, G->boss_shocka4);
}

// orig_mon_boss.qc:138
void boss_shocka4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka4);
	// void() boss_shocka4 =[    $shocka4, boss_shocka5 ] {};
	game::self ().state (83.0f, G->boss_shocka5);
}

// orig_mon_boss.qc:139
void boss_shocka5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka5);
	// void() boss_shocka5 =[    $shocka5, boss_shocka6 ] {};
	game::self ().state (84.0f, G->boss_shocka6);
}

// orig_mon_boss.qc:140
void boss_shocka6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka6);
	// void() boss_shocka6 =[    $shocka6, boss_shocka7 ] {};
	game::self ().state (85.0f, G->boss_shocka7);
}

// orig_mon_boss.qc:141
void boss_shocka7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka7);
	// void() boss_shocka7 =[    $shocka7, boss_shocka8 ] {};
	game::self ().state (86.0f, G->boss_shocka8);
}

// orig_mon_boss.qc:142
void boss_shocka8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka8);
	// void() boss_shocka8 =[    $shocka8, boss_shocka9 ] {};
	game::self ().state (87.0f, G->boss_shocka9);
}

// orig_mon_boss.qc:143
void boss_shocka9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka9);
	// void() boss_shocka9 =[    $shocka9, boss_shocka10 ] {};
	game::self ().state (88.0f, G->boss_shocka10);
}

// orig_mon_boss.qc:144
void boss_shocka10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka10);
	// void() boss_shocka10 =[    $shocka10, boss_missile1 ] {};
	game::self ().state (89.0f, G->boss_missile1);
}

// orig_mon_boss.qc:146
void boss_shockb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb1);
	// void() boss_shockb1 =[    $shockb1, boss_shockb2 ] {};
	game::self ().state (90.0f, G->boss_shockb2);
}

// orig_mon_boss.qc:147
void boss_shockb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb2);
	// void() boss_shockb2 =[    $shockb2, boss_shockb3 ] {};
	game::self ().state (91.0f, G->boss_shockb3);
}

// orig_mon_boss.qc:148
void boss_shockb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb3);
	// void() boss_shockb3 =[    $shockb3, boss_shockb4 ] {};
	game::self ().state (92.0f, G->boss_shockb4);
}

// orig_mon_boss.qc:149
void boss_shockb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb4);
	// void() boss_shockb4 =[    $shockb4, boss_shockb5 ] {};
	game::self ().state (93.0f, G->boss_shockb5);
}

// orig_mon_boss.qc:150
void boss_shockb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb5);
	// void() boss_shockb5 =[    $shockb5, boss_shockb6 ] {};
	game::self ().state (94.0f, G->boss_shockb6);
}

// orig_mon_boss.qc:151
void boss_shockb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb6);
	// void() boss_shockb6 =[    $shockb6, boss_shockb7 ] {};
	game::self ().state (95.0f, G->boss_shockb7);
}

// orig_mon_boss.qc:152
void boss_shockb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb7);
	// void() boss_shockb7 =[    $shockb1, boss_shockb8 ] {};
	game::self ().state (90.0f, G->boss_shockb8);
}

// orig_mon_boss.qc:153
void boss_shockb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb8);
	// void() boss_shockb8 =[    $shockb2, boss_shockb9 ] {};
	game::self ().state (91.0f, G->boss_shockb9);
}

// orig_mon_boss.qc:154
void boss_shockb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb9);
	// void() boss_shockb9 =[    $shockb3, boss_shockb10 ] {};
	game::self ().state (92.0f, G->boss_shockb10);
}

// orig_mon_boss.qc:155
void boss_shockb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb10);
	// void() boss_shockb10 =[    $shockb4, boss_missile1 ] {};
	game::self ().state (93.0f, G->boss_missile1);
}

// orig_mon_boss.qc:157
void boss_shockc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc1);
	// void() boss_shockc1 =[    $shockc1, boss_shockc2 ] {};
	game::self ().state (96.0f, G->boss_shockc2);
}

// orig_mon_boss.qc:158
void boss_shockc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc2);
	// void() boss_shockc2 =[    $shockc2, boss_shockc3 ] {};
	game::self ().state (97.0f, G->boss_shockc3);
}

// orig_mon_boss.qc:159
void boss_shockc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc3);
	// void() boss_shockc3 =[    $shockc3, boss_shockc4 ] {};
	game::self ().state (98.0f, G->boss_shockc4);
}

// orig_mon_boss.qc:160
void boss_shockc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc4);
	// void() boss_shockc4 =[    $shockc4, boss_shockc5 ] {};
	game::self ().state (99.0f, G->boss_shockc5);
}

// orig_mon_boss.qc:161
void boss_shockc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc5);
	// void() boss_shockc5 =[    $shockc5, boss_shockc6 ] {};
	game::self ().state (100.0f, G->boss_shockc6);
}

// orig_mon_boss.qc:162
void boss_shockc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc6);
	// void() boss_shockc6 =[    $shockc6, boss_shockc7 ] {};
	game::self ().state (101.0f, G->boss_shockc7);
}

// orig_mon_boss.qc:163
void boss_shockc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc7);
	// void() boss_shockc7 =[    $shockc7, boss_shockc8 ] {};
	game::self ().state (102.0f, G->boss_shockc8);
}

// orig_mon_boss.qc:164
void boss_shockc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc8);
	// void() boss_shockc8 =[    $shockc8, boss_shockc9 ] {};
	game::self ().state (103.0f, G->boss_shockc9);
}

// orig_mon_boss.qc:165
void boss_shockc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc9);
	// void() boss_shockc9 =[    $shockc9, boss_shockc10 ] {};
	game::self ().state (104.0f, G->boss_shockc10);
}

// orig_mon_boss.qc:166
void boss_shockc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc10);
	// void() boss_shockc10 =[    $shockc10, boss_death1 ] {};
	game::self ().state (105.0f, G->boss_death1);
}

// orig_mon_boss.qc:168
void boss_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death1);
	// void() boss_death1 = [$death1, boss_death2] {
	self.state (48.0f, G->boss_death2);
	// sound(self, CHAN_VOICE, "boss1/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_death_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_boss.qc:171
void boss_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death2);
	// void() boss_death2 = [$death2, boss_death3] {};
	game::self ().state (49.0f, G->boss_death3);
}

// orig_mon_boss.qc:172
void boss_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death3);
	// void() boss_death3 = [$death3, boss_death4] {};
	game::self ().state (50.0f, G->boss_death4);
}

// orig_mon_boss.qc:173
void boss_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death4);
	// void() boss_death4 = [$death4, boss_death5] {};
	game::self ().state (51.0f, G->boss_death5);
}

// orig_mon_boss.qc:174
void boss_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death5);
	// void() boss_death5 = [$death5, boss_death6] {};
	game::self ().state (52.0f, G->boss_death6);
}

// orig_mon_boss.qc:175
void boss_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death6);
	// void() boss_death6 = [$death6, boss_death7] {};
	game::self ().state (53.0f, G->boss_death7);
}

// orig_mon_boss.qc:176
void boss_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death7);
	// void() boss_death7 = [$death7, boss_death8] {};
	game::self ().state (54.0f, G->boss_death8);
}

// orig_mon_boss.qc:177
void boss_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death8);
	// void() boss_death8 = [$death8, boss_death9] {};
	game::self ().state (55.0f, G->boss_death9);
}

// orig_mon_boss.qc:178
void boss_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death9);
	// void() boss_death9 = [$death9, boss_death10]
	self.state (56.0f, G->boss_death10);
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QSETV (OFS_PARM1, self->origin);
	F (OFS_PARM0) = G->cVR_OffHand;
	QCPP_BUILTIN (354423, 2, 273); // WriteVec3
	// };
}

// orig_mon_boss.qc:186
void boss_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death10);
	// void() boss_death10 = [$death9, boss_death10]
	game::self ().state (56.0f, G->boss_death10);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);    // FIXME: reliable broadcast
	qc::WriteByte (G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// orig_mon_boss.qc:195
void boss_missile (float r, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile);
	const Ent self = game::self ();
	float t, vel, t0, t2;
	int newmis;
	glm::vec3 offang, org, vec, d, v0;
	// if(r == 0)
	if (r == 0.0f)
	{
		// vel = 450 + random() * 150;
		t0 = qbi::random () * 150.0f;
		vel = 450.0f + t0;
		// else
		// vel = 100 + random() * 150;
	}
	else
	{
		t0 = qbi::random () * 150.0f;
		vel = 100.0f + t0;
		// offang = vectoangles (VR_AI_Origin(self.enemy) - self.origin);
	}
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	offang = bi::vectoangles (QV (OFS_RETURN) - self->origin);
	// makevectors(offang);
	bi::makevectors (offang);
	// org = self.origin + p_x*v_forward + p_y*v_right + p_z*'0 0 1';
	v0 = self->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		return;
	}
	// if(skill > 1)
	if (G->skill > 1.0f)
	{
		// if(r == 0)
		if (r == 0.0f)
		{
			// t = vlen(VR_AI_Origin(self.enemy) - org) / vel;
			t = qbi::vlen (qc::VR_AI_Origin (self, self->enemy) - org) / vel;
			// vec = VR_AI_Vector(self.enemy.velocity);
			vec = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
			// vec_z = 0;
			vec.z = 0.0f;
			// d = VR_AI_Origin(self.enemy) + t * vec;
			d = qc::VR_AI_Origin (self, self->enemy) + (t * vec);
			// else
			// d = VR_AI_Origin(self.enemy);
		}
		else
		{
			d = qc::VR_AI_Origin (self, self->enemy);
			// else
			// d = VR_AI_Origin(self.enemy);
		}
	}
	else
	{
		d = qc::VR_AI_Origin (self, self->enemy);
		// vec = normalize(d - org);
	}
	vec = qbi::normalize (d - org);
	// newmis = launch_spike(org, vec);
	newmis = qc::launch_spike (org, vec).ofs ();
	// setmodel(newmis, "progs/lavaball.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_lavaball_mdl);
	// newmis.avelocity = '200 100 300';
	Ent (newmis).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// newmis.velocity = vec * vel;
	Ent (newmis).set (&qfields::velocity, vec * vel);
	// if(r == 1)
	if (r == 1.0f)
	{
		// newmis.velocity_x = newmis.velocity_x + crandom() * 100;
		t0 = E (newmis)->velocity.x;
		t2 = qc::crandom () * 100.0f;
		t0 = t0 + t2;
		QSETF (newmis, fld::velocity, 354514, t0);
		// newmis.velocity_y = newmis.velocity_y + crandom() * 100;
		t0 = E (newmis)->velocity.y;
		t2 = qc::crandom () * 100.0f;
		t0 = t0 + t2;
		QSETF (newmis, fld::velocity_y, 354520, t0);
		// newmis.velocity_z = newmis.velocity_z + crandom() * 100;
		t0 = E (newmis)->velocity.z;
		t2 = qc::crandom () * 100.0f;
		t0 = t0 + t2;
		QSETF (newmis, fld::velocity_z, 354526, t0);
	}
	// newmis.touch = T_MissileTouch; // rocket explosion
	Ent (newmis).set (&qfields::touch, G->T_MissileTouch);
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::boss1_throw_wav, 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E (self->enemy)->health <= 0.0f)
	{
		// boss_idle1();
		qc::boss_idle1 ();
	}
	// };
}

// orig_mon_boss.qc:265
void boss_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_awake);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// setmodel(self, "progs/boss.mdl");
	bi::setmodel (self, qstr::progs_boss_mdl);
	// setsize(self, '-128 -128 -24', '128 128 256');
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	// if(skill == 0)
	if (G->skill == 0.0f)
	{
		// self.health = 1;
		self.set (&qfields::health, 1.0f);
		// else
		// self.health = 3;
	}
	else
	{
		self.set (&qfields::health, 3.0f);
		// self.enemy = activator;
	}
	self.set (&qfields::enemy, G->activator);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	bi::WriteVec3 (G->cVR_OffHand, self->origin);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// boss_rise1();
	qc::boss_rise1 (self);
	// };
}

/*QUAKED monster_boss (1 0 0) (-128 -128 -24) (128 128 256)
*/
// orig_mon_boss.qc:292
void monster_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_boss);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/boss.mdl");
	bi::precache_model (qstr::progs_boss_mdl);
	// precache_model("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_sound("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound("boss1/out1.wav");
	bi::precache_sound (qstr::boss1_out1_wav);
	// precache_sound("boss1/sight1.wav");
	bi::precache_sound (qstr::boss1_sight1_wav);
	// precache_sound("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound("boss1/throw.wav");
	bi::precache_sound (qstr::boss1_throw_wav);
	// precache_sound("boss1/pain.wav");
	bi::precache_sound (qstr::boss1_pain_wav);
	// precache_sound("boss1/death.wav");
	bi::precache_sound (qstr::boss1_death_wav);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = boss_awake;
	self.set (&qfields::use, G->boss_awake);
	// };
}

// orig_mon_boss.qc:321
void lightning_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_fire);
	glm::vec3 p1, p2, v0;
	// if(time >= lightning_end)
	if (G->time >= G->lightning_end)
	{
		// self = le1;
		G->self = G->le1;
		// door_go_down();
		qc::door_go_down (game::self ());
		// self = le2;
		G->self = G->le2;
		// door_go_down();
		qc::door_go_down (game::self ());
		// return;
		return;
	}
	// p1 = (le1.mins + le1.maxs) * 0.5;
	p1 = (E (G->le1)->mins + E (G->le1)->maxs) * 0.5f;
	// p1_z = le1.absmin_z - 16;
	p1.z = E (G->le1)->absmin.z - 16.0f;
	// p2 = (le2.mins + le2.maxs) * 0.5;
	p2 = (E (G->le2)->mins + E (G->le2)->maxs) * 0.5f;
	// p2_z = le2.absmin_z - 16;
	p2.z = E (G->le2)->absmin.z - 16.0f;
	// p2 = p2 - normalize(p2-p1)*100;
	v0 = qbi::normalize (p2 - p1) * 100.0f;
	p2 = p2 - v0;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = lightning_fire;
	game::self ().set (&qfields::think, G->lightning_fire);
	// WriteByte(MSG_ALL, SVC_TEMPENTITY);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_ALL, TE_LIGHTNING3);
	qc::WriteByte (G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity(MSG_ALL, world);
	qc::WriteEntity (G->VR_ATT_DAGGER_, G->world);
	// WriteByte(MSG_ALL, 0); /* disambiguator ./
	qc::WriteByte (G->VR_ATT_DAGGER_, 0.0f);
	// WriteVec3(MSG_ALL, p1);
	bi::WriteVec3 (G->VR_ATT_DAGGER_, p1);
	// WriteVec3(MSG_ALL, p2);
	bi::WriteVec3 (G->VR_ATT_DAGGER_, p2);
	// };
}

// orig_mon_boss.qc:354
void lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_use);
	float t0, t1;
	// if(lightning_end >= time + 1)
	if (G->lightning_end >= (G->time + 1.0f))
	{
		// return;
		return;
	}
	// le1 = find(world, target, "lightning");
	G->le1 = Ent (bi::find (G->world, fld::target, qstr::lightning).ofs ());
	// le2 = find(le1, target, "lightning");
	G->le2 = Ent (bi::find (G->le1, fld::target, qstr::lightning).ofs ());
	// if(!le1 || !le2)
	t1 = QCPP_ENOT (G->le2);
	if (QCPP_ENOT (G->le1) || t1)
	{
		// objerror("missing lightning targets\n");
		bi::objerror (qstr::missing_lightning_targets_nl);
		// return;
		return;
	}
	// (le1.state != STATE_TOP && le1.state != STATE_BOTTOM)
	t0 = E (G->le1)->state != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = E (G->le1)->state != G->TRUE_;
	}
	t0 = t0 && t1;
	// || (le2.state != STATE_TOP && le2.state != STATE_BOTTOM)
	if (!QI (t0))
	{
		t1 = E (G->le2)->state != G->cVR_OffHand && E (G->le2)->state != G->TRUE_;
	}
	t0 = t0 || t1;
	// || (le1.state != le2.state))
	if (!QI (t0))
	{
		t1 = E (G->le1)->state != E (G->le2)->state;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// le1.nextthink = -1;
	G->le1.set (&qfields::nextthink, -1.0f);
	// le2.nextthink = -1;
	G->le2.set (&qfields::nextthink, -1.0f);
	// lightning_end = time + 2;
	G->lightning_end = G->time + 2.0f;
	// sound(self, CHAN_VOICE, "misc/power.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_power_wav, 1.0f, G->TRUE_);
	// lightning_fire();
	qc::lightning_fire ();
	// self = find(world, classname, "monster_boss");
	G->self = Ent (bi::find (G->world, fld::classname, qstr::monster_boss).ofs ());
	// if(!self)
	if (!G->self)
	{
		// return;
		return;
	}
	// self.enemy = activator;
	game::self ().set (&qfields::enemy, G->activator);
	// if(le1.state == STATE_TOP && self.health > 0)
	if (E (G->le1)->state == G->cVR_OffHand && E (G->self)->health > 0.0f)
	{
		// sound(self, CHAN_VOICE, "boss1/pain.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::boss1_pain_wav, 1.0f, G->TRUE_);
		// self.health = self.health - 1;
		game::self ().set (&qfields::health, E (G->self)->health - 1.0f);
		// if(self.health >= 2)
		if (E (G->self)->health >= 2.0f)
		{
			// boss_shocka1();
			qc::boss_shocka1 ();
			// };
			return;
		}
		// else if(self.health == 1)
		if (E (G->self)->health == 1.0f)
		{
			// boss_shockb1();
			qc::boss_shockb1 ();
			// };
			return;
		}
		// else if(self.health == 0)
		if (E (G->self)->health == 0.0f)
		{
			// boss_shockc1();
			qc::boss_shockc1 ();
		}
		// };
	}
}

/*QUAKED event_lightning (0 1 1) (-16 -16 -16) (16 16 16)
Just for boss level.
*/
// orig_mon_boss.qc:406
void event_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::event_lightning);
	// self.use = lightning_use;
	self.set (&qfields::use, G->lightning_use);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void boss_face ()
{
	float* const qg = qcvm->globals;
	qc::boss_face (game::self ());
	QCPP_DONEG ();
}
void boss_rise1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise1 (game::self ());
	QCPP_DONEG ();
}
void boss_rise2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise2 (game::self ());
	QCPP_DONEG ();
}
void boss_rise3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise3 ();
	QCPP_DONEG ();
}
void boss_rise4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise4 ();
	QCPP_DONEG ();
}
void boss_rise5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise5 ();
	QCPP_DONEG ();
}
void boss_rise6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise6 ();
	QCPP_DONEG ();
}
void boss_rise7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise7 ();
	QCPP_DONEG ();
}
void boss_rise8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise8 ();
	QCPP_DONEG ();
}
void boss_rise9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise9 ();
	QCPP_DONEG ();
}
void boss_rise10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise10 ();
	QCPP_DONEG ();
}
void boss_rise11 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise11 ();
	QCPP_DONEG ();
}
void boss_rise12 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise12 ();
	QCPP_DONEG ();
}
void boss_rise13 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise13 ();
	QCPP_DONEG ();
}
void boss_rise14 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise14 ();
	QCPP_DONEG ();
}
void boss_rise15 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise15 ();
	QCPP_DONEG ();
}
void boss_rise16 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise16 ();
	QCPP_DONEG ();
}
void boss_rise17 ()
{
	float* const qg = qcvm->globals;
	qc::boss_rise17 ();
	QCPP_DONEG ();
}
void boss_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle1 ();
	QCPP_DONEG ();
}
void boss_idle2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle2 (game::self ());
	QCPP_DONEG ();
}
void boss_idle3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle3 (game::self ());
	QCPP_DONEG ();
}
void boss_idle4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle4 (game::self ());
	QCPP_DONEG ();
}
void boss_idle5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle5 (game::self ());
	QCPP_DONEG ();
}
void boss_idle6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle6 (game::self ());
	QCPP_DONEG ();
}
void boss_idle7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle7 (game::self ());
	QCPP_DONEG ();
}
void boss_idle8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle8 (game::self ());
	QCPP_DONEG ();
}
void boss_idle9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle9 (game::self ());
	QCPP_DONEG ();
}
void boss_idle10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle10 (game::self ());
	QCPP_DONEG ();
}
void boss_idle11 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle11 (game::self ());
	QCPP_DONEG ();
}
void boss_idle12 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle12 (game::self ());
	QCPP_DONEG ();
}
void boss_idle13 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle13 (game::self ());
	QCPP_DONEG ();
}
void boss_idle14 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle14 (game::self ());
	QCPP_DONEG ();
}
void boss_idle15 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle15 (game::self ());
	QCPP_DONEG ();
}
void boss_idle16 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle16 (game::self ());
	QCPP_DONEG ();
}
void boss_idle17 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle17 (game::self ());
	QCPP_DONEG ();
}
void boss_idle18 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle18 (game::self ());
	QCPP_DONEG ();
}
void boss_idle19 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle19 (game::self ());
	QCPP_DONEG ();
}
void boss_idle20 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle20 (game::self ());
	QCPP_DONEG ();
}
void boss_idle21 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle21 (game::self ());
	QCPP_DONEG ();
}
void boss_idle22 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle22 (game::self ());
	QCPP_DONEG ();
}
void boss_idle23 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle23 (game::self ());
	QCPP_DONEG ();
}
void boss_idle24 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle24 (game::self ());
	QCPP_DONEG ();
}
void boss_idle25 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle25 (game::self ());
	QCPP_DONEG ();
}
void boss_idle26 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle26 (game::self ());
	QCPP_DONEG ();
}
void boss_idle27 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle27 (game::self ());
	QCPP_DONEG ();
}
void boss_idle28 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle28 (game::self ());
	QCPP_DONEG ();
}
void boss_idle29 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle29 (game::self ());
	QCPP_DONEG ();
}
void boss_idle30 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle30 (game::self ());
	QCPP_DONEG ();
}
void boss_idle31 ()
{
	float* const qg = qcvm->globals;
	qc::boss_idle31 (game::self ());
	QCPP_DONEG ();
}
void boss_missile1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile1 (game::self ());
	QCPP_DONEG ();
}
void boss_missile2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile2 (game::self ());
	QCPP_DONEG ();
}
void boss_missile3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile3 (game::self ());
	QCPP_DONEG ();
}
void boss_missile4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile4 (game::self ());
	QCPP_DONEG ();
}
void boss_missile5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile5 (game::self ());
	QCPP_DONEG ();
}
void boss_missile6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile6 (game::self ());
	QCPP_DONEG ();
}
void boss_missile7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile7 (game::self ());
	QCPP_DONEG ();
}
void boss_missile8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile8 (game::self ());
	QCPP_DONEG ();
}
void boss_missile9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile9 ();
	QCPP_DONEG ();
}
void boss_missile10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile10 (game::self ());
	QCPP_DONEG ();
}
void boss_missile11 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile11 (game::self ());
	QCPP_DONEG ();
}
void boss_missile12 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile12 (game::self ());
	QCPP_DONEG ();
}
void boss_missile13 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile13 (game::self ());
	QCPP_DONEG ();
}
void boss_missile14 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile14 (game::self ());
	QCPP_DONEG ();
}
void boss_missile15 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile15 (game::self ());
	QCPP_DONEG ();
}
void boss_missile16 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile16 (game::self ());
	QCPP_DONEG ();
}
void boss_missile17 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile17 (game::self ());
	QCPP_DONEG ();
}
void boss_missile18 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile18 (game::self ());
	QCPP_DONEG ();
}
void boss_missile19 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile19 (game::self ());
	QCPP_DONEG ();
}
void boss_missile20 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile20 ();
	QCPP_DONEG ();
}
void boss_missile21 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile21 (game::self ());
	QCPP_DONEG ();
}
void boss_missile22 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile22 ();
	QCPP_DONEG ();
}
void boss_missile23 ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile23 (game::self ());
	QCPP_DONEG ();
}
void boss_shocka1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka1 ();
	QCPP_DONEG ();
}
void boss_shocka2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka2 ();
	QCPP_DONEG ();
}
void boss_shocka3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka3 ();
	QCPP_DONEG ();
}
void boss_shocka4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka4 ();
	QCPP_DONEG ();
}
void boss_shocka5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka5 ();
	QCPP_DONEG ();
}
void boss_shocka6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka6 ();
	QCPP_DONEG ();
}
void boss_shocka7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka7 ();
	QCPP_DONEG ();
}
void boss_shocka8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka8 ();
	QCPP_DONEG ();
}
void boss_shocka9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka9 ();
	QCPP_DONEG ();
}
void boss_shocka10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shocka10 ();
	QCPP_DONEG ();
}
void boss_shockb1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb1 ();
	QCPP_DONEG ();
}
void boss_shockb2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb2 ();
	QCPP_DONEG ();
}
void boss_shockb3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb3 ();
	QCPP_DONEG ();
}
void boss_shockb4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb4 ();
	QCPP_DONEG ();
}
void boss_shockb5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb5 ();
	QCPP_DONEG ();
}
void boss_shockb6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb6 ();
	QCPP_DONEG ();
}
void boss_shockb7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb7 ();
	QCPP_DONEG ();
}
void boss_shockb8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb8 ();
	QCPP_DONEG ();
}
void boss_shockb9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb9 ();
	QCPP_DONEG ();
}
void boss_shockb10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockb10 ();
	QCPP_DONEG ();
}
void boss_shockc1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc1 ();
	QCPP_DONEG ();
}
void boss_shockc2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc2 ();
	QCPP_DONEG ();
}
void boss_shockc3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc3 ();
	QCPP_DONEG ();
}
void boss_shockc4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc4 ();
	QCPP_DONEG ();
}
void boss_shockc5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc5 ();
	QCPP_DONEG ();
}
void boss_shockc6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc6 ();
	QCPP_DONEG ();
}
void boss_shockc7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc7 ();
	QCPP_DONEG ();
}
void boss_shockc8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc8 ();
	QCPP_DONEG ();
}
void boss_shockc9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc9 ();
	QCPP_DONEG ();
}
void boss_shockc10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_shockc10 ();
	QCPP_DONEG ();
}
void boss_death1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death1 (game::self ());
	QCPP_DONEG ();
}
void boss_death2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death2 ();
	QCPP_DONEG ();
}
void boss_death3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death3 ();
	QCPP_DONEG ();
}
void boss_death4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death4 ();
	QCPP_DONEG ();
}
void boss_death5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death5 ();
	QCPP_DONEG ();
}
void boss_death6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death6 ();
	QCPP_DONEG ();
}
void boss_death7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death7 ();
	QCPP_DONEG ();
}
void boss_death8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death8 ();
	QCPP_DONEG ();
}
void boss_death9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death9 (game::self ());
	QCPP_DONEG ();
}
void boss_death10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_death10 ();
	QCPP_DONEG ();
}
void boss_missile ()
{
	float* const qg = qcvm->globals;
	qc::boss_missile (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void boss_awake ()
{
	float* const qg = qcvm->globals;
	qc::boss_awake (game::self ());
	QCPP_DONEG ();
}
void monster_boss ()
{
	float* const qg = qcvm->globals;
	qc::monster_boss (game::self ());
	QCPP_DONEG ();
}
void lightning_fire ()
{
	float* const qg = qcvm->globals;
	qc::lightning_fire ();
	QCPP_DONEG ();
}
void lightning_use ()
{
	float* const qg = qcvm->globals;
	qc::lightning_use ();
	QCPP_DONEG ();
}
void event_lightning ()
{
	float* const qg = qcvm->globals;
	qc::event_lightning (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
