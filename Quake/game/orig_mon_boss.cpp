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
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int WriteVec3 = 273;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int objerror = 10;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_boss.qc:38
void boss_face ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_face, 4);
	const Ent self = game::self ();
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float selectedGate;
	int selectedTarget, t0;
	// if(self.enemy.health <= 0 || random() < 0.02)
	t0 = QI(E(self->enemy)->health <= 0.0f);
	if (!t0)
	{
		t1 = qbi::random() < 0.0199999996f;
	}
	if (QF(t0) || t1)
	{
		// self.enemy = VR_NextPlayer(self.enemy);
		QBUILTIN(qb::find, self->enemy, fld::classname, QSTR(53483, "player"));
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if(!self.enemy)
		if (!self->enemy)
		{
			// self.enemy = VR_NextPlayer(self.enemy);
			QBUILTIN(qb::find, self->enemy, fld::classname, QSTR(53483, "player"));
			self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		}
		// float selectedGate = self.vr_ai_gate;
	}
	selectedGate = self->vr_ai_gate;
	// entity selectedTarget = self.vr_ai_target;
	selectedTarget = self->vr_ai_target.ofs ();
	// if(!visible(self.enemy) && selectedGate > 0 && selectedTarget == self.enemy)
	t0 = QI(!qc::visible(QI(self->enemy.bits ())));
	t1 = selectedGate > 0.0f;
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = selectedTarget == self->enemy.ofs ();
	}
	if (QF(t0) && t1)
	{
		// self.vr_ai_gate = selectedGate; // Retain the route so the firing-frame check cancels a closed gate.
		self.set (&qfields::vr_ai_gate, selectedGate);
	}
	// ai_face();
	qc::ai_face();
	// };
}

// orig_mon_boss.qc:54
void boss_rise1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise1, 7);
	// void() boss_rise1    =[    $rise1, boss_rise2 ] {
	QCPP_STATE(0.0f, G->boss_rise2);
	// sound(self, CHAN_WEAPON, "boss1/out1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(61922, "boss1/out1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(354119, 5, qct::sound);
	// };
}

// orig_mon_boss.qc:57
void boss_rise2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise2, 7);
	// void() boss_rise2    =[    $rise2, boss_rise3 ] {
	QCPP_STATE(1.0f, G->boss_rise3);
	// sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(61923, "boss1/sight1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(354127, 5, qct::sound);
	// };
}

// orig_mon_boss.qc:60
void boss_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise3, 2);
	// void() boss_rise3    =[    $rise3, boss_rise4 ] {};
	QCPP_STATE(2.0f, G->boss_rise4);
}

// orig_mon_boss.qc:61
void boss_rise4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise4, 2);
	// void() boss_rise4    =[    $rise4, boss_rise5 ] {};
	QCPP_STATE(3.0f, G->boss_rise5);
}

// orig_mon_boss.qc:62
void boss_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise5, 2);
	// void() boss_rise5    =[    $rise5, boss_rise6 ] {};
	QCPP_STATE(4.0f, G->boss_rise6);
}

// orig_mon_boss.qc:63
void boss_rise6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise6, 2);
	// void() boss_rise6    =[    $rise6, boss_rise7 ] {};
	QCPP_STATE(5.0f, G->boss_rise7);
}

// orig_mon_boss.qc:64
void boss_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise7, 2);
	// void() boss_rise7    =[    $rise7, boss_rise8 ] {};
	QCPP_STATE(6.0f, G->boss_rise8);
}

// orig_mon_boss.qc:65
void boss_rise8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise8, 2);
	// void() boss_rise8    =[    $rise8, boss_rise9 ] {};
	QCPP_STATE(7.0f, G->boss_rise9);
}

// orig_mon_boss.qc:66
void boss_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise9, 2);
	// void() boss_rise9    =[    $rise9, boss_rise10 ] {};
	QCPP_STATE(8.0f, G->boss_rise10);
}

// orig_mon_boss.qc:67
void boss_rise10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise10, 2);
	// void() boss_rise10    =[    $rise10, boss_rise11 ] {};
	QCPP_STATE(9.0f, G->boss_rise11);
}

// orig_mon_boss.qc:68
void boss_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise11, 2);
	// void() boss_rise11    =[    $rise11, boss_rise12 ] {};
	QCPP_STATE(10.0f, G->boss_rise12);
}

// orig_mon_boss.qc:69
void boss_rise12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise12, 2);
	// void() boss_rise12    =[    $rise12, boss_rise13 ] {};
	QCPP_STATE(11.0f, G->boss_rise13);
}

// orig_mon_boss.qc:70
void boss_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise13, 2);
	// void() boss_rise13    =[    $rise13, boss_rise14 ] {};
	QCPP_STATE(12.0f, G->boss_rise14);
}

// orig_mon_boss.qc:71
void boss_rise14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise14, 2);
	// void() boss_rise14    =[    $rise14, boss_rise15 ] {};
	QCPP_STATE(13.0f, G->boss_rise15);
}

// orig_mon_boss.qc:72
void boss_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise15, 2);
	// void() boss_rise15    =[    $rise15, boss_rise16 ] {};
	QCPP_STATE(14.0f, G->boss_rise16);
}

// orig_mon_boss.qc:73
void boss_rise16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise16, 2);
	// void() boss_rise16    =[    $rise16, boss_rise17 ] {};
	QCPP_STATE(15.0f, G->boss_rise17);
}

// orig_mon_boss.qc:74
void boss_rise17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_rise17, 2);
	// void() boss_rise17    =[    $rise17, boss_missile1 ] {};
	QCPP_STATE(16.0f, G->boss_missile1);
}

// orig_mon_boss.qc:76
void boss_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle1, 2);
	// void() boss_idle1    =[    $walk1, boss_idle2 ]
	QCPP_STATE(17.0f, G->boss_idle2);
	// };
}

// orig_mon_boss.qc:80
void boss_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle2, 2);
	// void() boss_idle2    =[    $walk2, boss_idle3 ] {boss_face();};
	QCPP_STATE(18.0f, G->boss_idle3);
	QCPP_CALL(354162, 0, qct::boss_face);
}

// orig_mon_boss.qc:81
void boss_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle3, 2);
	// void() boss_idle3    =[    $walk3, boss_idle4 ] {boss_face();};
	QCPP_STATE(19.0f, G->boss_idle4);
	QCPP_CALL(354165, 0, qct::boss_face);
}

// orig_mon_boss.qc:82
void boss_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle4, 2);
	// void() boss_idle4    =[    $walk4, boss_idle5 ] {boss_face();};
	QCPP_STATE(20.0f, G->boss_idle5);
	QCPP_CALL(354168, 0, qct::boss_face);
}

// orig_mon_boss.qc:83
void boss_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle5, 2);
	// void() boss_idle5    =[    $walk5, boss_idle6 ] {boss_face();};
	QCPP_STATE(21.0f, G->boss_idle6);
	QCPP_CALL(354171, 0, qct::boss_face);
}

// orig_mon_boss.qc:84
void boss_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle6, 2);
	// void() boss_idle6    =[    $walk6, boss_idle7 ] {boss_face();};
	QCPP_STATE(22.0f, G->boss_idle7);
	QCPP_CALL(354174, 0, qct::boss_face);
}

// orig_mon_boss.qc:85
void boss_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle7, 2);
	// void() boss_idle7    =[    $walk7, boss_idle8 ] {boss_face();};
	QCPP_STATE(23.0f, G->boss_idle8);
	QCPP_CALL(354177, 0, qct::boss_face);
}

// orig_mon_boss.qc:86
void boss_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle8, 2);
	// void() boss_idle8    =[    $walk8, boss_idle9 ] {boss_face();};
	QCPP_STATE(24.0f, G->boss_idle9);
	QCPP_CALL(354180, 0, qct::boss_face);
}

// orig_mon_boss.qc:87
void boss_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle9, 2);
	// void() boss_idle9    =[    $walk9, boss_idle10 ] {boss_face();};
	QCPP_STATE(25.0f, G->boss_idle10);
	QCPP_CALL(354183, 0, qct::boss_face);
}

// orig_mon_boss.qc:88
void boss_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle10, 2);
	// void() boss_idle10    =[    $walk10, boss_idle11 ] {boss_face();};
	QCPP_STATE(26.0f, G->boss_idle11);
	QCPP_CALL(354186, 0, qct::boss_face);
}

// orig_mon_boss.qc:89
void boss_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle11, 2);
	// void() boss_idle11    =[    $walk11, boss_idle12 ] {boss_face();};
	QCPP_STATE(27.0f, G->boss_idle12);
	QCPP_CALL(354189, 0, qct::boss_face);
}

// orig_mon_boss.qc:90
void boss_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle12, 2);
	// void() boss_idle12    =[    $walk12, boss_idle13 ] {boss_face();};
	QCPP_STATE(28.0f, G->boss_idle13);
	QCPP_CALL(354192, 0, qct::boss_face);
}

// orig_mon_boss.qc:91
void boss_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle13, 2);
	// void() boss_idle13    =[    $walk13, boss_idle14 ] {boss_face();};
	QCPP_STATE(29.0f, G->boss_idle14);
	QCPP_CALL(354195, 0, qct::boss_face);
}

// orig_mon_boss.qc:92
void boss_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle14, 2);
	// void() boss_idle14    =[    $walk14, boss_idle15 ] {boss_face();};
	QCPP_STATE(30.0f, G->boss_idle15);
	QCPP_CALL(354198, 0, qct::boss_face);
}

// orig_mon_boss.qc:93
void boss_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle15, 2);
	// void() boss_idle15    =[    $walk15, boss_idle16 ] {boss_face();};
	QCPP_STATE(31.0f, G->boss_idle16);
	QCPP_CALL(354201, 0, qct::boss_face);
}

// orig_mon_boss.qc:94
void boss_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle16, 2);
	// void() boss_idle16    =[    $walk16, boss_idle17 ] {boss_face();};
	QCPP_STATE(32.0f, G->boss_idle17);
	QCPP_CALL(354204, 0, qct::boss_face);
}

// orig_mon_boss.qc:95
void boss_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle17, 2);
	// void() boss_idle17    =[    $walk17, boss_idle18 ] {boss_face();};
	QCPP_STATE(33.0f, G->boss_idle18);
	QCPP_CALL(354207, 0, qct::boss_face);
}

// orig_mon_boss.qc:96
void boss_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle18, 2);
	// void() boss_idle18    =[    $walk18, boss_idle19 ] {boss_face();};
	QCPP_STATE(34.0f, G->boss_idle19);
	QCPP_CALL(354210, 0, qct::boss_face);
}

// orig_mon_boss.qc:97
void boss_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle19, 2);
	// void() boss_idle19    =[    $walk19, boss_idle20 ] {boss_face();};
	QCPP_STATE(35.0f, G->boss_idle20);
	QCPP_CALL(354213, 0, qct::boss_face);
}

// orig_mon_boss.qc:98
void boss_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle20, 2);
	// void() boss_idle20    =[    $walk20, boss_idle21 ] {boss_face();};
	QCPP_STATE(36.0f, G->boss_idle21);
	QCPP_CALL(354216, 0, qct::boss_face);
}

// orig_mon_boss.qc:99
void boss_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle21, 2);
	// void() boss_idle21    =[    $walk21, boss_idle22 ] {boss_face();};
	QCPP_STATE(37.0f, G->boss_idle22);
	QCPP_CALL(354219, 0, qct::boss_face);
}

// orig_mon_boss.qc:100
void boss_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle22, 2);
	// void() boss_idle22    =[    $walk22, boss_idle23 ] {boss_face();};
	QCPP_STATE(38.0f, G->boss_idle23);
	QCPP_CALL(354222, 0, qct::boss_face);
}

// orig_mon_boss.qc:101
void boss_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle23, 2);
	// void() boss_idle23    =[    $walk23, boss_idle24 ] {boss_face();};
	QCPP_STATE(39.0f, G->boss_idle24);
	QCPP_CALL(354225, 0, qct::boss_face);
}

// orig_mon_boss.qc:102
void boss_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle24, 2);
	// void() boss_idle24    =[    $walk24, boss_idle25 ] {boss_face();};
	QCPP_STATE(40.0f, G->boss_idle25);
	QCPP_CALL(354228, 0, qct::boss_face);
}

// orig_mon_boss.qc:103
void boss_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle25, 2);
	// void() boss_idle25    =[    $walk25, boss_idle26 ] {boss_face();};
	QCPP_STATE(41.0f, G->boss_idle26);
	QCPP_CALL(354231, 0, qct::boss_face);
}

// orig_mon_boss.qc:104
void boss_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle26, 2);
	// void() boss_idle26    =[    $walk26, boss_idle27 ] {boss_face();};
	QCPP_STATE(42.0f, G->boss_idle27);
	QCPP_CALL(354234, 0, qct::boss_face);
}

// orig_mon_boss.qc:105
void boss_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle27, 2);
	// void() boss_idle27    =[    $walk27, boss_idle28 ] {boss_face();};
	QCPP_STATE(43.0f, G->boss_idle28);
	QCPP_CALL(354237, 0, qct::boss_face);
}

// orig_mon_boss.qc:106
void boss_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle28, 2);
	// void() boss_idle28    =[    $walk28, boss_idle29 ] {boss_face();};
	QCPP_STATE(44.0f, G->boss_idle29);
	QCPP_CALL(354240, 0, qct::boss_face);
}

// orig_mon_boss.qc:107
void boss_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle29, 2);
	// void() boss_idle29    =[    $walk29, boss_idle30 ] {boss_face();};
	QCPP_STATE(45.0f, G->boss_idle30);
	QCPP_CALL(354243, 0, qct::boss_face);
}

// orig_mon_boss.qc:108
void boss_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle30, 2);
	// void() boss_idle30    =[    $walk30, boss_idle31 ] {boss_face();};
	QCPP_STATE(46.0f, G->boss_idle31);
	QCPP_CALL(354246, 0, qct::boss_face);
}

// orig_mon_boss.qc:109
void boss_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_idle31, 2);
	// void() boss_idle31    =[    $walk31, boss_idle1 ] {boss_face();};
	QCPP_STATE(47.0f, G->boss_idle1);
	QCPP_CALL(354249, 0, qct::boss_face);
}

// orig_mon_boss.qc:111
void boss_missile1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile1, 2);
	// void() boss_missile1    =[    $attack1, boss_missile2 ] {boss_face();};
	QCPP_STATE(57.0f, G->boss_missile2);
	QCPP_CALL(354252, 0, qct::boss_face);
}

// orig_mon_boss.qc:112
void boss_missile2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile2, 2);
	// void() boss_missile2    =[    $attack2, boss_missile3 ] {boss_face();};
	QCPP_STATE(58.0f, G->boss_missile3);
	QCPP_CALL(354255, 0, qct::boss_face);
}

// orig_mon_boss.qc:113
void boss_missile3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile3, 2);
	// void() boss_missile3    =[    $attack3, boss_missile4 ] {boss_face();};
	QCPP_STATE(59.0f, G->boss_missile4);
	QCPP_CALL(354258, 0, qct::boss_face);
}

// orig_mon_boss.qc:114
void boss_missile4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile4, 2);
	// void() boss_missile4    =[    $attack4, boss_missile5 ] {boss_face();};
	QCPP_STATE(60.0f, G->boss_missile5);
	QCPP_CALL(354261, 0, qct::boss_face);
}

// orig_mon_boss.qc:115
void boss_missile5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile5, 2);
	// void() boss_missile5    =[    $attack5, boss_missile6 ] {boss_face();};
	QCPP_STATE(61.0f, G->boss_missile6);
	QCPP_CALL(354264, 0, qct::boss_face);
}

// orig_mon_boss.qc:116
void boss_missile6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile6, 2);
	// void() boss_missile6    =[    $attack6, boss_missile7 ] {boss_face();};
	QCPP_STATE(62.0f, G->boss_missile7);
	QCPP_CALL(354267, 0, qct::boss_face);
}

// orig_mon_boss.qc:117
void boss_missile7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile7, 2);
	// void() boss_missile7    =[    $attack7, boss_missile8 ] {boss_face();};
	QCPP_STATE(63.0f, G->boss_missile8);
	QCPP_CALL(354270, 0, qct::boss_face);
}

// orig_mon_boss.qc:118
void boss_missile8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile8, 2);
	// void() boss_missile8    =[    $attack8, boss_missile9 ] {boss_face();};
	QCPP_STATE(64.0f, G->boss_missile9);
	QCPP_CALL(354273, 0, qct::boss_face);
}

// orig_mon_boss.qc:119
void boss_missile9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile9, 4);
	// void() boss_missile9    =[    $attack9, boss_missile10 ] {boss_missile(0, '100 100 200');};
	QCPP_STATE(65.0f, G->boss_missile10);
	F(OFS_PARM0) = 0.0f;
	QSETV(OFS_PARM1, glm::vec3(100.0f, 100.0f, 200.0f));
	QCPP_CALL(354278, 2, qct::boss_missile);
}

// orig_mon_boss.qc:120
void boss_missile10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile10, 2);
	// void() boss_missile10    =[    $attack10, boss_missile11 ] {boss_face();};
	QCPP_STATE(66.0f, G->boss_missile11);
	QCPP_CALL(354281, 0, qct::boss_face);
}

// orig_mon_boss.qc:121
void boss_missile11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile11, 2);
	// void() boss_missile11    =[    $attack11, boss_missile12 ] {boss_face();};
	QCPP_STATE(67.0f, G->boss_missile12);
	QCPP_CALL(354284, 0, qct::boss_face);
}

// orig_mon_boss.qc:122
void boss_missile12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile12, 2);
	// void() boss_missile12    =[    $attack12, boss_missile13 ] {boss_face();};
	QCPP_STATE(68.0f, G->boss_missile13);
	QCPP_CALL(354287, 0, qct::boss_face);
}

// orig_mon_boss.qc:123
void boss_missile13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile13, 2);
	// void() boss_missile13    =[    $attack13, boss_missile14 ] {boss_face();};
	QCPP_STATE(69.0f, G->boss_missile14);
	QCPP_CALL(354290, 0, qct::boss_face);
}

// orig_mon_boss.qc:124
void boss_missile14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile14, 2);
	// void() boss_missile14    =[    $attack14, boss_missile15 ] {boss_face();};
	QCPP_STATE(70.0f, G->boss_missile15);
	QCPP_CALL(354293, 0, qct::boss_face);
}

// orig_mon_boss.qc:125
void boss_missile15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile15, 2);
	// void() boss_missile15    =[    $attack15, boss_missile16 ] {boss_face();};
	QCPP_STATE(71.0f, G->boss_missile16);
	QCPP_CALL(354296, 0, qct::boss_face);
}

// orig_mon_boss.qc:126
void boss_missile16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile16, 2);
	// void() boss_missile16    =[    $attack16, boss_missile17 ] {boss_face();};
	QCPP_STATE(72.0f, G->boss_missile17);
	QCPP_CALL(354299, 0, qct::boss_face);
}

// orig_mon_boss.qc:127
void boss_missile17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile17, 2);
	// void() boss_missile17    =[    $attack17, boss_missile18 ] {boss_face();};
	QCPP_STATE(73.0f, G->boss_missile18);
	QCPP_CALL(354302, 0, qct::boss_face);
}

// orig_mon_boss.qc:128
void boss_missile18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile18, 2);
	// void() boss_missile18    =[    $attack18, boss_missile19 ] {boss_face();};
	QCPP_STATE(74.0f, G->boss_missile19);
	QCPP_CALL(354305, 0, qct::boss_face);
}

// orig_mon_boss.qc:129
void boss_missile19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile19, 2);
	// void() boss_missile19    =[    $attack19, boss_missile20 ] {boss_face();};
	QCPP_STATE(75.0f, G->boss_missile20);
	QCPP_CALL(354308, 0, qct::boss_face);
}

// orig_mon_boss.qc:130
void boss_missile20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile20, 4);
	// void() boss_missile20    =[    $attack20, boss_missile21 ] {boss_missile(0, '100 -100 200');};
	QCPP_STATE(76.0f, G->boss_missile21);
	F(OFS_PARM0) = 0.0f;
	QSETV(OFS_PARM1, glm::vec3(100.0f, -100.0f, 200.0f));
	QCPP_CALL(354313, 2, qct::boss_missile);
}

// orig_mon_boss.qc:131
void boss_missile21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile21, 2);
	// void() boss_missile21    =[    $attack21, boss_missile22 ] {boss_face();};
	QCPP_STATE(77.0f, G->boss_missile22);
	QCPP_CALL(354316, 0, qct::boss_face);
}

// orig_mon_boss.qc:132
void boss_missile22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile22, 4);
	// void() boss_missile22    =[    $attack22, boss_missile23 ] {boss_missile(1, '100 -100 200');};
	QCPP_STATE(78.0f, G->boss_missile23);
	F(OFS_PARM0) = 1.0f;
	QSETV(OFS_PARM1, glm::vec3(100.0f, -100.0f, 200.0f));
	QCPP_CALL(354321, 2, qct::boss_missile);
}

// orig_mon_boss.qc:133
void boss_missile23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile23, 2);
	// void() boss_missile23    =[    $attack23, boss_missile1 ] {boss_face();};
	QCPP_STATE(79.0f, G->boss_missile1);
	QCPP_CALL(354324, 0, qct::boss_face);
}

// orig_mon_boss.qc:135
void boss_shocka1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka1, 2);
	// void() boss_shocka1 =[    $shocka1, boss_shocka2 ] {};
	QCPP_STATE(80.0f, G->boss_shocka2);
}

// orig_mon_boss.qc:136
void boss_shocka2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka2, 2);
	// void() boss_shocka2 =[    $shocka2, boss_shocka3 ] {};
	QCPP_STATE(81.0f, G->boss_shocka3);
}

// orig_mon_boss.qc:137
void boss_shocka3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka3, 2);
	// void() boss_shocka3 =[    $shocka3, boss_shocka4 ] {};
	QCPP_STATE(82.0f, G->boss_shocka4);
}

// orig_mon_boss.qc:138
void boss_shocka4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka4, 2);
	// void() boss_shocka4 =[    $shocka4, boss_shocka5 ] {};
	QCPP_STATE(83.0f, G->boss_shocka5);
}

// orig_mon_boss.qc:139
void boss_shocka5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka5, 2);
	// void() boss_shocka5 =[    $shocka5, boss_shocka6 ] {};
	QCPP_STATE(84.0f, G->boss_shocka6);
}

// orig_mon_boss.qc:140
void boss_shocka6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka6, 2);
	// void() boss_shocka6 =[    $shocka6, boss_shocka7 ] {};
	QCPP_STATE(85.0f, G->boss_shocka7);
}

// orig_mon_boss.qc:141
void boss_shocka7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka7, 2);
	// void() boss_shocka7 =[    $shocka7, boss_shocka8 ] {};
	QCPP_STATE(86.0f, G->boss_shocka8);
}

// orig_mon_boss.qc:142
void boss_shocka8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka8, 2);
	// void() boss_shocka8 =[    $shocka8, boss_shocka9 ] {};
	QCPP_STATE(87.0f, G->boss_shocka9);
}

// orig_mon_boss.qc:143
void boss_shocka9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka9, 2);
	// void() boss_shocka9 =[    $shocka9, boss_shocka10 ] {};
	QCPP_STATE(88.0f, G->boss_shocka10);
}

// orig_mon_boss.qc:144
void boss_shocka10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shocka10, 2);
	// void() boss_shocka10 =[    $shocka10, boss_missile1 ] {};
	QCPP_STATE(89.0f, G->boss_missile1);
}

// orig_mon_boss.qc:146
void boss_shockb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb1, 2);
	// void() boss_shockb1 =[    $shockb1, boss_shockb2 ] {};
	QCPP_STATE(90.0f, G->boss_shockb2);
}

// orig_mon_boss.qc:147
void boss_shockb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb2, 2);
	// void() boss_shockb2 =[    $shockb2, boss_shockb3 ] {};
	QCPP_STATE(91.0f, G->boss_shockb3);
}

// orig_mon_boss.qc:148
void boss_shockb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb3, 2);
	// void() boss_shockb3 =[    $shockb3, boss_shockb4 ] {};
	QCPP_STATE(92.0f, G->boss_shockb4);
}

// orig_mon_boss.qc:149
void boss_shockb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb4, 2);
	// void() boss_shockb4 =[    $shockb4, boss_shockb5 ] {};
	QCPP_STATE(93.0f, G->boss_shockb5);
}

// orig_mon_boss.qc:150
void boss_shockb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb5, 2);
	// void() boss_shockb5 =[    $shockb5, boss_shockb6 ] {};
	QCPP_STATE(94.0f, G->boss_shockb6);
}

// orig_mon_boss.qc:151
void boss_shockb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb6, 2);
	// void() boss_shockb6 =[    $shockb6, boss_shockb7 ] {};
	QCPP_STATE(95.0f, G->boss_shockb7);
}

// orig_mon_boss.qc:152
void boss_shockb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb7, 2);
	// void() boss_shockb7 =[    $shockb1, boss_shockb8 ] {};
	QCPP_STATE(90.0f, G->boss_shockb8);
}

// orig_mon_boss.qc:153
void boss_shockb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb8, 2);
	// void() boss_shockb8 =[    $shockb2, boss_shockb9 ] {};
	QCPP_STATE(91.0f, G->boss_shockb9);
}

// orig_mon_boss.qc:154
void boss_shockb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb9, 2);
	// void() boss_shockb9 =[    $shockb3, boss_shockb10 ] {};
	QCPP_STATE(92.0f, G->boss_shockb10);
}

// orig_mon_boss.qc:155
void boss_shockb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockb10, 2);
	// void() boss_shockb10 =[    $shockb4, boss_missile1 ] {};
	QCPP_STATE(93.0f, G->boss_missile1);
}

// orig_mon_boss.qc:157
void boss_shockc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc1, 2);
	// void() boss_shockc1 =[    $shockc1, boss_shockc2 ] {};
	QCPP_STATE(96.0f, G->boss_shockc2);
}

// orig_mon_boss.qc:158
void boss_shockc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc2, 2);
	// void() boss_shockc2 =[    $shockc2, boss_shockc3 ] {};
	QCPP_STATE(97.0f, G->boss_shockc3);
}

// orig_mon_boss.qc:159
void boss_shockc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc3, 2);
	// void() boss_shockc3 =[    $shockc3, boss_shockc4 ] {};
	QCPP_STATE(98.0f, G->boss_shockc4);
}

// orig_mon_boss.qc:160
void boss_shockc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc4, 2);
	// void() boss_shockc4 =[    $shockc4, boss_shockc5 ] {};
	QCPP_STATE(99.0f, G->boss_shockc5);
}

// orig_mon_boss.qc:161
void boss_shockc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc5, 2);
	// void() boss_shockc5 =[    $shockc5, boss_shockc6 ] {};
	QCPP_STATE(100.0f, G->boss_shockc6);
}

// orig_mon_boss.qc:162
void boss_shockc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc6, 2);
	// void() boss_shockc6 =[    $shockc6, boss_shockc7 ] {};
	QCPP_STATE(101.0f, G->boss_shockc7);
}

// orig_mon_boss.qc:163
void boss_shockc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc7, 2);
	// void() boss_shockc7 =[    $shockc7, boss_shockc8 ] {};
	QCPP_STATE(102.0f, G->boss_shockc8);
}

// orig_mon_boss.qc:164
void boss_shockc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc8, 2);
	// void() boss_shockc8 =[    $shockc8, boss_shockc9 ] {};
	QCPP_STATE(103.0f, G->boss_shockc9);
}

// orig_mon_boss.qc:165
void boss_shockc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc9, 2);
	// void() boss_shockc9 =[    $shockc9, boss_shockc10 ] {};
	QCPP_STATE(104.0f, G->boss_shockc10);
}

// orig_mon_boss.qc:166
void boss_shockc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_shockc10, 2);
	// void() boss_shockc10 =[    $shockc10, boss_death1 ] {};
	QCPP_STATE(105.0f, G->boss_death1);
}

// orig_mon_boss.qc:168
void boss_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death1, 7);
	// void() boss_death1 = [$death1, boss_death2] {
	QCPP_STATE(48.0f, G->boss_death2);
	// sound(self, CHAN_VOICE, "boss1/death.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(61930, "boss1/death.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(354392, 5, qct::sound);
	// };
}

// orig_mon_boss.qc:171
void boss_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death2, 2);
	// void() boss_death2 = [$death2, boss_death3] {};
	QCPP_STATE(49.0f, G->boss_death3);
}

// orig_mon_boss.qc:172
void boss_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death3, 2);
	// void() boss_death3 = [$death3, boss_death4] {};
	QCPP_STATE(50.0f, G->boss_death4);
}

// orig_mon_boss.qc:173
void boss_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death4, 2);
	// void() boss_death4 = [$death4, boss_death5] {};
	QCPP_STATE(51.0f, G->boss_death5);
}

// orig_mon_boss.qc:174
void boss_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death5, 2);
	// void() boss_death5 = [$death5, boss_death6] {};
	QCPP_STATE(52.0f, G->boss_death6);
}

// orig_mon_boss.qc:175
void boss_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death6, 2);
	// void() boss_death6 = [$death6, boss_death7] {};
	QCPP_STATE(53.0f, G->boss_death7);
}

// orig_mon_boss.qc:176
void boss_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death7, 2);
	// void() boss_death7 = [$death7, boss_death8] {};
	QCPP_STATE(54.0f, G->boss_death8);
}

// orig_mon_boss.qc:177
void boss_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death8, 2);
	// void() boss_death8 = [$death8, boss_death9] {};
	QCPP_STATE(55.0f, G->boss_death9);
}

// orig_mon_boss.qc:178
void boss_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death9, 7);
	const Ent self = game::self ();
	// void() boss_death9 = [$death9, boss_death10]
	QCPP_STATE(56.0f, G->boss_death10);
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(61922, "boss1/out1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(354414, 5, qct::sound);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->SVC_TEMPENTITY_;
	QCPP_CALL(354417, 2, qct::WriteByte);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->MOVETYPE_BOUNCE_;
	QCPP_CALL(354420, 2, qct::WriteByte);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QSETV(OFS_PARM1, self->origin);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_BUILTIN(354423, 2, 273); // WriteVec3
	// };
}

// orig_mon_boss.qc:186
void boss_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_death10, 5);
	// void() boss_death10 = [$death9, boss_death10]
	QCPP_STATE(56.0f, G->boss_death10);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);    // FIXME: reliable broadcast
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->SVC_KILLEDMONSTER_;
	QCPP_CALL(354429, 2, qct::WriteByte);
	// SUB_UseTargets();
	QCPP_CALL(354430, 0, qct::SUB_UseTargets);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(354432, 1, 14); // remove
	// };
}

// orig_mon_boss.qc:195
void boss_missile (float r, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_missile, 2);
	const Ent self = game::self ();
	float t, vel, t0, t2;
	int newmis;
	glm::vec3 offang, org, vec, d, v0;
	// if(r == 0)
	if (r == 0.0f)
	{
		// vel = 450 + random() * 150;
		t0 = qbi::random() * 150.0f;
		vel = 450.0f + t0;
		// else
		// vel = 100 + random() * 150;
	}
	else
	{
		t0 = qbi::random() * 150.0f;
		vel = 100.0f + t0;
		// offang = vectoangles (VR_AI_Origin(self.enemy) - self.origin);
	}
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	offang = QBUILTINV(qb::vectoangles, QV(OFS_RETURN) - self->origin);
	// makevectors(offang);
	QBUILTIN(qb::makevectors, offang);
	// org = self.origin + p_x*v_forward + p_y*v_right + p_z*'0 0 1';
	v0 = self->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3(0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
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
			t = qbi::vlen(qc::VR_AI_Origin(QI(self->enemy.bits ())) - org) / vel;
			// vec = VR_AI_Vector(self.enemy.velocity);
			vec = qc::VR_AI_Vector(E(self->enemy)->velocity);
			// vec_z = 0;
			vec.z = 0.0f;
			// d = VR_AI_Origin(self.enemy) + t * vec;
			QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
			d = QV(OFS_RETURN) + (t * vec);
			// else
			// d = VR_AI_Origin(self.enemy);
		}
		else
		{
			d = qc::VR_AI_Origin(QI(self->enemy.bits ()));
			// else
			// d = VR_AI_Origin(self.enemy);
		}
	}
	else
	{
		d = qc::VR_AI_Origin(QI(self->enemy.bits ()));
		// vec = normalize(d - org);
	}
	vec = qbi::normalize(d - org);
	// newmis = launch_spike(org, vec);
	newmis = qc::launch_spike(org, vec);
	// setmodel(newmis, "progs/lavaball.mdl");
	QBUILTIN(qb::setmodel, newmis, QSTR(56721, "progs/lavaball.mdl"));
	// newmis.avelocity = '200 100 300';
	Ent (newmis).set (&qfields::avelocity, glm::vec3(200.0f, 100.0f, 300.0f));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	QBUILTIN(qb::setsize, newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// newmis.velocity = vec * vel;
	Ent (newmis).set (&qfields::velocity, vec * vel);
	// if(r == 1)
	if (r == 1.0f)
	{
		// newmis.velocity_x = newmis.velocity_x + crandom() * 100;
		t0 = E(newmis)->velocity.x;
		t2 = qc::crandom() * 100.0f;
		t0 = t0 + t2;
		QSETF(newmis, fld::velocity, 354514, t0);
		// newmis.velocity_y = newmis.velocity_y + crandom() * 100;
		t0 = E(newmis)->velocity.y;
		t2 = qc::crandom() * 100.0f;
		t0 = t0 + t2;
		QSETF(newmis, fld::velocity_y, 354520, t0);
		// newmis.velocity_z = newmis.velocity_z + crandom() * 100;
		t0 = E(newmis)->velocity.z;
		t2 = qc::crandom() * 100.0f;
		t0 = t0 + t2;
		QSETF(newmis, fld::velocity_z, 354526, t0);
	}
	// newmis.touch = T_MissileTouch; // rocket explosion
	Ent (newmis).set (&qfields::touch, G->T_MissileTouch);
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(61934, "boss1/throw.wav"), 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E(self->enemy)->health <= 0.0f)
	{
		// boss_idle1();
		qc::boss_idle1();
	}
	// };
}

// orig_mon_boss.qc:265
void boss_awake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_awake, 9);
	const Ent self = game::self ();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// setmodel(self, "progs/boss.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56466, "progs/boss.mdl"));
	// setsize(self, '-128 -128 -24', '128 128 256');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-128.0f, -128.0f, -24.0f), glm::vec3(128.0f, 128.0f, 256.0f));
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
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, self->origin);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// boss_rise1();
	qc::boss_rise1();
	// };
}

/*QUAKED monster_boss (1 0 0) (-128 -128 -24) (128 128 256)
*/
// orig_mon_boss.qc:292
void monster_boss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_boss, 1);
	const Ent self = game::self ();
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model("progs/boss.mdl");
	QBUILTIN(qb::precache_model, QSTR(56466, "progs/boss.mdl"));
	// precache_model("progs/lavaball.mdl");
	QBUILTIN(qb::precache_model, QSTR(56721, "progs/lavaball.mdl"));
	// precache_sound("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound("boss1/out1.wav");
	QBUILTIN(qb::precache_sound, QSTR(61922, "boss1/out1.wav"));
	// precache_sound("boss1/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(61923, "boss1/sight1.wav"));
	// precache_sound("misc/power.wav");
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// precache_sound("boss1/throw.wav");
	QBUILTIN(qb::precache_sound, QSTR(61934, "boss1/throw.wav"));
	// precache_sound("boss1/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(61941, "boss1/pain.wav"));
	// precache_sound("boss1/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(61930, "boss1/death.wav"));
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
	const FnFrame frame (fnum::lightning_fire, 2);
	glm::vec3 p1, p2, v0;
	// if(time >= lightning_end)
	if (G->time >= G->lightning_end)
	{
		// self = le1;
		G->self = G->le1;
		// door_go_down();
		qc::door_go_down();
		// self = le2;
		G->self = G->le2;
		// door_go_down();
		qc::door_go_down();
		// return;
		return;
	}
	// p1 = (le1.mins + le1.maxs) * 0.5;
	p1 = (E(G->le1)->mins + E(G->le1)->maxs) * 0.5f;
	// p1_z = le1.absmin_z - 16;
	p1.z = E(G->le1)->absmin.z - 16.0f;
	// p2 = (le2.mins + le2.maxs) * 0.5;
	p2 = (E(G->le2)->mins + E(G->le2)->maxs) * 0.5f;
	// p2_z = le2.absmin_z - 16;
	p2.z = E(G->le2)->absmin.z - 16.0f;
	// p2 = p2 - normalize(p2-p1)*100;
	v0 = qbi::normalize(p2 - p1) * 100.0f;
	p2 = p2 - v0;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = lightning_fire;
	game::self ().set (&qfields::think, G->lightning_fire);
	// WriteByte(MSG_ALL, SVC_TEMPENTITY);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_ALL, TE_LIGHTNING3);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity(MSG_ALL, world);
	qc::WriteEntity(G->VR_ATT_DAGGER_, G->world.ofs ());
	// WriteByte(MSG_ALL, 0); /* disambiguator ./
	qc::WriteByte(G->VR_ATT_DAGGER_, 0.0f);
	// WriteVec3(MSG_ALL, p1);
	QBUILTIN(qb::WriteVec3, G->VR_ATT_DAGGER_, p1);
	// WriteVec3(MSG_ALL, p2);
	QBUILTIN(qb::WriteVec3, G->VR_ATT_DAGGER_, p2);
	// };
}

// orig_mon_boss.qc:354
void lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_use, 3);
	float t0, t1;
	// if(lightning_end >= time + 1)
	if (G->lightning_end >= (G->time + 1.0f))
	{
		// return;
		return;
	}
	// le1 = find(world, target, "lightning");
	G->le1 = Ent (QBUILTINI(qb::find, G->world, fld::target, QSTR(55236, "lightning")));
	// le2 = find(le1, target, "lightning");
	G->le2 = Ent (QBUILTINI(qb::find, G->le1, fld::target, QSTR(55236, "lightning")));
	// if(!le1 || !le2)
	t1 = QCPP_ENOT(G->le2);
	if (QCPP_ENOT(G->le1) || t1)
	{
		// objerror("missing lightning targets\n");
		QBUILTIN(qb::objerror, QSTR(61942, "missing lightning targets\n"));
		// return;
		return;
	}
	// (le1.state != STATE_TOP && le1.state != STATE_BOTTOM)
	t0 = E(G->le1)->state != G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = E(G->le1)->state != G->TRUE_;
	}
	t0 = t0 && t1;
	// || (le2.state != STATE_TOP && le2.state != STATE_BOTTOM)
	if (!QI(t0))
	{
		t1 = E(G->le2)->state != G->cVR_OffHand && E(G->le2)->state != G->TRUE_;
	}
	t0 = t0 || t1;
	// || (le1.state != le2.state))
	if (!QI(t0))
	{
		t1 = E(G->le1)->state != E(G->le2)->state;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// le1.nextthink = -1;
	Ent (G->le1).set (&qfields::nextthink, -1.0f);
	// le2.nextthink = -1;
	Ent (G->le2).set (&qfields::nextthink, -1.0f);
	// lightning_end = time + 2;
	G->lightning_end = G->time + 2.0f;
	// sound(self, CHAN_VOICE, "misc/power.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55499, "misc/power.wav"), 1.0f, G->TRUE_);
	// lightning_fire();
	qc::lightning_fire();
	// self = find(world, classname, "monster_boss");
	G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53517, "monster_boss")));
	// if(!self)
	if (!G->self)
	{
		// return;
		return;
	}
	// self.enemy = activator;
	game::self ().set (&qfields::enemy, G->activator);
	// if(le1.state == STATE_TOP && self.health > 0)
	if (E(G->le1)->state == G->cVR_OffHand && E(G->self)->health > 0.0f)
	{
		// sound(self, CHAN_VOICE, "boss1/pain.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(61941, "boss1/pain.wav"), 1.0f, G->TRUE_);
		// self.health = self.health - 1;
		game::self ().set (&qfields::health, E(G->self)->health - 1.0f);
		// if(self.health >= 2)
		if (E(G->self)->health >= 2.0f)
		{
			// boss_shocka1();
			qc::boss_shocka1();
			// };
			return;
		}
		// else if(self.health == 1)
		if (E(G->self)->health == 1.0f)
		{
			// boss_shockb1();
			qc::boss_shockb1();
			// };
			return;
		}
		// else if(self.health == 0)
		if (E(G->self)->health == 0.0f)
		{
			// boss_shockc1();
			qc::boss_shockc1();
		}
		// };
	}
}

/*QUAKED event_lightning (0 1 1) (-16 -16 -16) (16 16 16)
Just for boss level.
*/
// orig_mon_boss.qc:406
void event_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::event_lightning, 3);
	const Ent self = game::self ();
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
	float *const qg = qcvm->globals;
	qc::boss_face ();
	QCPP_DONEG();
}
void boss_rise1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise1 ();
	QCPP_DONEG();
}
void boss_rise2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise2 ();
	QCPP_DONEG();
}
void boss_rise3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise3 ();
	QCPP_DONEG();
}
void boss_rise4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise4 ();
	QCPP_DONEG();
}
void boss_rise5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise5 ();
	QCPP_DONEG();
}
void boss_rise6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise6 ();
	QCPP_DONEG();
}
void boss_rise7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise7 ();
	QCPP_DONEG();
}
void boss_rise8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise8 ();
	QCPP_DONEG();
}
void boss_rise9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise9 ();
	QCPP_DONEG();
}
void boss_rise10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise10 ();
	QCPP_DONEG();
}
void boss_rise11 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise11 ();
	QCPP_DONEG();
}
void boss_rise12 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise12 ();
	QCPP_DONEG();
}
void boss_rise13 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise13 ();
	QCPP_DONEG();
}
void boss_rise14 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise14 ();
	QCPP_DONEG();
}
void boss_rise15 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise15 ();
	QCPP_DONEG();
}
void boss_rise16 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise16 ();
	QCPP_DONEG();
}
void boss_rise17 ()
{
	float *const qg = qcvm->globals;
	qc::boss_rise17 ();
	QCPP_DONEG();
}
void boss_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle1 ();
	QCPP_DONEG();
}
void boss_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle2 ();
	QCPP_DONEG();
}
void boss_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle3 ();
	QCPP_DONEG();
}
void boss_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle4 ();
	QCPP_DONEG();
}
void boss_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle5 ();
	QCPP_DONEG();
}
void boss_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle6 ();
	QCPP_DONEG();
}
void boss_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle7 ();
	QCPP_DONEG();
}
void boss_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle8 ();
	QCPP_DONEG();
}
void boss_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle9 ();
	QCPP_DONEG();
}
void boss_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle10 ();
	QCPP_DONEG();
}
void boss_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle11 ();
	QCPP_DONEG();
}
void boss_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle12 ();
	QCPP_DONEG();
}
void boss_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle13 ();
	QCPP_DONEG();
}
void boss_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle14 ();
	QCPP_DONEG();
}
void boss_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle15 ();
	QCPP_DONEG();
}
void boss_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle16 ();
	QCPP_DONEG();
}
void boss_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle17 ();
	QCPP_DONEG();
}
void boss_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle18 ();
	QCPP_DONEG();
}
void boss_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle19 ();
	QCPP_DONEG();
}
void boss_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle20 ();
	QCPP_DONEG();
}
void boss_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle21 ();
	QCPP_DONEG();
}
void boss_idle22 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle22 ();
	QCPP_DONEG();
}
void boss_idle23 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle23 ();
	QCPP_DONEG();
}
void boss_idle24 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle24 ();
	QCPP_DONEG();
}
void boss_idle25 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle25 ();
	QCPP_DONEG();
}
void boss_idle26 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle26 ();
	QCPP_DONEG();
}
void boss_idle27 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle27 ();
	QCPP_DONEG();
}
void boss_idle28 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle28 ();
	QCPP_DONEG();
}
void boss_idle29 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle29 ();
	QCPP_DONEG();
}
void boss_idle30 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle30 ();
	QCPP_DONEG();
}
void boss_idle31 ()
{
	float *const qg = qcvm->globals;
	qc::boss_idle31 ();
	QCPP_DONEG();
}
void boss_missile1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile1 ();
	QCPP_DONEG();
}
void boss_missile2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile2 ();
	QCPP_DONEG();
}
void boss_missile3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile3 ();
	QCPP_DONEG();
}
void boss_missile4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile4 ();
	QCPP_DONEG();
}
void boss_missile5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile5 ();
	QCPP_DONEG();
}
void boss_missile6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile6 ();
	QCPP_DONEG();
}
void boss_missile7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile7 ();
	QCPP_DONEG();
}
void boss_missile8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile8 ();
	QCPP_DONEG();
}
void boss_missile9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile9 ();
	QCPP_DONEG();
}
void boss_missile10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile10 ();
	QCPP_DONEG();
}
void boss_missile11 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile11 ();
	QCPP_DONEG();
}
void boss_missile12 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile12 ();
	QCPP_DONEG();
}
void boss_missile13 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile13 ();
	QCPP_DONEG();
}
void boss_missile14 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile14 ();
	QCPP_DONEG();
}
void boss_missile15 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile15 ();
	QCPP_DONEG();
}
void boss_missile16 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile16 ();
	QCPP_DONEG();
}
void boss_missile17 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile17 ();
	QCPP_DONEG();
}
void boss_missile18 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile18 ();
	QCPP_DONEG();
}
void boss_missile19 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile19 ();
	QCPP_DONEG();
}
void boss_missile20 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile20 ();
	QCPP_DONEG();
}
void boss_missile21 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile21 ();
	QCPP_DONEG();
}
void boss_missile22 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile22 ();
	QCPP_DONEG();
}
void boss_missile23 ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile23 ();
	QCPP_DONEG();
}
void boss_shocka1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka1 ();
	QCPP_DONEG();
}
void boss_shocka2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka2 ();
	QCPP_DONEG();
}
void boss_shocka3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka3 ();
	QCPP_DONEG();
}
void boss_shocka4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka4 ();
	QCPP_DONEG();
}
void boss_shocka5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka5 ();
	QCPP_DONEG();
}
void boss_shocka6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka6 ();
	QCPP_DONEG();
}
void boss_shocka7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka7 ();
	QCPP_DONEG();
}
void boss_shocka8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka8 ();
	QCPP_DONEG();
}
void boss_shocka9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka9 ();
	QCPP_DONEG();
}
void boss_shocka10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shocka10 ();
	QCPP_DONEG();
}
void boss_shockb1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb1 ();
	QCPP_DONEG();
}
void boss_shockb2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb2 ();
	QCPP_DONEG();
}
void boss_shockb3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb3 ();
	QCPP_DONEG();
}
void boss_shockb4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb4 ();
	QCPP_DONEG();
}
void boss_shockb5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb5 ();
	QCPP_DONEG();
}
void boss_shockb6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb6 ();
	QCPP_DONEG();
}
void boss_shockb7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb7 ();
	QCPP_DONEG();
}
void boss_shockb8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb8 ();
	QCPP_DONEG();
}
void boss_shockb9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb9 ();
	QCPP_DONEG();
}
void boss_shockb10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockb10 ();
	QCPP_DONEG();
}
void boss_shockc1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc1 ();
	QCPP_DONEG();
}
void boss_shockc2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc2 ();
	QCPP_DONEG();
}
void boss_shockc3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc3 ();
	QCPP_DONEG();
}
void boss_shockc4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc4 ();
	QCPP_DONEG();
}
void boss_shockc5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc5 ();
	QCPP_DONEG();
}
void boss_shockc6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc6 ();
	QCPP_DONEG();
}
void boss_shockc7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc7 ();
	QCPP_DONEG();
}
void boss_shockc8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc8 ();
	QCPP_DONEG();
}
void boss_shockc9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc9 ();
	QCPP_DONEG();
}
void boss_shockc10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_shockc10 ();
	QCPP_DONEG();
}
void boss_death1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death1 ();
	QCPP_DONEG();
}
void boss_death2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death2 ();
	QCPP_DONEG();
}
void boss_death3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death3 ();
	QCPP_DONEG();
}
void boss_death4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death4 ();
	QCPP_DONEG();
}
void boss_death5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death5 ();
	QCPP_DONEG();
}
void boss_death6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death6 ();
	QCPP_DONEG();
}
void boss_death7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death7 ();
	QCPP_DONEG();
}
void boss_death8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death8 ();
	QCPP_DONEG();
}
void boss_death9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death9 ();
	QCPP_DONEG();
}
void boss_death10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_death10 ();
	QCPP_DONEG();
}
void boss_missile ()
{
	float *const qg = qcvm->globals;
	qc::boss_missile (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void boss_awake ()
{
	float *const qg = qcvm->globals;
	qc::boss_awake ();
	QCPP_DONEG();
}
void monster_boss ()
{
	float *const qg = qcvm->globals;
	qc::monster_boss ();
	QCPP_DONEG();
}
void lightning_fire ()
{
	float *const qg = qcvm->globals;
	qc::lightning_fire ();
	QCPP_DONEG();
}
void lightning_use ()
{
	float *const qg = qcvm->globals;
	qc::lightning_use ();
	QCPP_DONEG();
}
void event_lightning ()
{
	float *const qg = qcvm->globals;
	qc::event_lightning ();
	QCPP_DONEG();
}
} // namespace qct
