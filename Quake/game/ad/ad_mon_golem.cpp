// ad_mon_golem.cpp -- the game code of QuakeC's ad/ad_mon_golem.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_golem.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_golem.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int velocity_z = 18;
constexpr int pos1_y = 531;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_golem_stand1 = 15789;
constexpr int ad_golem_stand2 = 15790;
constexpr int ad_golem_stand3 = 15791;
constexpr int ad_golem_stand4 = 15792;
constexpr int ad_golem_stand5 = 15793;
constexpr int ad_golem_stand6 = 15794;
constexpr int ad_golem_stand7 = 15795;
constexpr int ad_golem_stand8 = 15796;
constexpr int ad_golem_stand9 = 15797;
constexpr int ad_golem_stand10 = 15798;
constexpr int ad_golem_stand11 = 15799;
constexpr int ad_golem_stand12 = 15800;
constexpr int ad_golem_stand13 = 15801;
constexpr int ad_golem_stand14 = 15802;
constexpr int ad_golem_stand15 = 15803;
constexpr int ad_golem_stand16 = 15804;
constexpr int ad_golem_stand17 = 15805;
constexpr int ad_golem_stand18 = 15806;
constexpr int ad_golem_stand19 = 15807;
constexpr int ad_golem_stand20 = 15808;
constexpr int ad_golem_stand21 = 15809;
constexpr int ad_golem_ai_walk = 15810;
constexpr int ad_golem_walk1 = 15811;
constexpr int ad_golem_walk2 = 15812;
constexpr int ad_golem_walk3 = 15813;
constexpr int ad_golem_walk4 = 15814;
constexpr int ad_golem_walk5 = 15815;
constexpr int ad_golem_walk6 = 15816;
constexpr int ad_golem_walk7 = 15817;
constexpr int ad_golem_walk8 = 15818;
constexpr int ad_golem_walk9 = 15819;
constexpr int ad_golem_walk10 = 15820;
constexpr int ad_golem_walk11 = 15821;
constexpr int ad_golem_walk12 = 15822;
constexpr int ad_golem_walk13 = 15823;
constexpr int ad_golem_walk14 = 15824;
constexpr int ad_golem_walk15 = 15825;
constexpr int ad_golem_walk16 = 15826;
constexpr int ad_golem_walk17 = 15827;
constexpr int ad_golem_walk18 = 15828;
constexpr int ad_golem_walk19 = 15829;
constexpr int ad_golem_walk20 = 15830;
constexpr int ad_golem_walk21 = 15831;
constexpr int ad_golem_walk22 = 15832;
constexpr int ad_golem_walk23 = 15833;
constexpr int ad_golem_walk24 = 15834;
constexpr int ad_golem_walk25 = 15835;
constexpr int ad_golem_walk26 = 15836;
constexpr int ad_golem_walk27 = 15837;
constexpr int ad_golem_walk28 = 15838;
constexpr int ad_golem_walk29 = 15839;
constexpr int ad_golem_walk30 = 15840;
constexpr int ad_golem_walk31 = 15841;
constexpr int ad_golem_walk32 = 15842;
constexpr int ad_golem_walk33 = 15843;
constexpr int ad_golem_walk34 = 15844;
constexpr int ad_golem_ai_run = 15845;
constexpr int ad_golem_run1 = 15846;
constexpr int ad_golem_run2 = 15847;
constexpr int ad_golem_run3 = 15848;
constexpr int ad_golem_run4 = 15849;
constexpr int ad_golem_run5 = 15850;
constexpr int ad_golem_run6 = 15851;
constexpr int ad_golem_run7 = 15852;
constexpr int ad_golem_run8 = 15853;
constexpr int ad_golem_run9 = 15854;
constexpr int ad_golem_run10 = 15855;
constexpr int ad_golem_run11 = 15856;
constexpr int ad_golem_run12 = 15857;
constexpr int ad_golem_run13 = 15858;
constexpr int ad_golem_run14 = 15859;
constexpr int ad_golem_run15 = 15860;
constexpr int ad_golem_run16 = 15861;
constexpr int ad_golem_run17 = 15862;
constexpr int ad_golem_run18 = 15863;
constexpr int ad_golem_run19 = 15864;
constexpr int ad_golem_run20 = 15865;
constexpr int ad_golem_run21 = 15866;
constexpr int ad_golem_run22 = 15867;
constexpr int ad_golem_run23 = 15868;
constexpr int ad_golem_mcharge = 15869;
constexpr int ad_golem_punch1 = 15870;
constexpr int ad_golem_punch2 = 15871;
constexpr int ad_golem_punch3 = 15872;
constexpr int ad_golem_punch4 = 15873;
constexpr int ad_golem_punch5 = 15874;
constexpr int ad_golem_punch6 = 15875;
constexpr int ad_golem_punch7 = 15876;
constexpr int ad_golem_punch8 = 15877;
constexpr int ad_golem_punch9 = 15878;
constexpr int ad_golem_punch10 = 15879;
constexpr int ad_golem_punch11 = 15880;
constexpr int ad_golem_punch12 = 15881;
constexpr int ad_golem_punch13 = 15882;
constexpr int ad_golem_punch14 = 15883;
constexpr int ad_golem_punch15 = 15884;
constexpr int ad_golem_punch16 = 15885;
constexpr int ad_golem_punch17 = 15886;
constexpr int ad_golem_punch18 = 15887;
constexpr int ad_golem_punch19 = 15888;
constexpr int ad_golem_punch20 = 15889;
constexpr int ad_golem_punch21 = 15890;
constexpr int ad_golem_punch22 = 15891;
constexpr int ad_golem_punch23 = 15892;
constexpr int ad_golem_punch24 = 15893;
constexpr int ad_golem_pound1 = 15894;
constexpr int ad_golem_pound2 = 15895;
constexpr int ad_golem_pound3 = 15896;
constexpr int ad_golem_pound4 = 15897;
constexpr int ad_golem_pound5 = 15898;
constexpr int ad_golem_pound6 = 15899;
constexpr int ad_golem_pound7 = 15900;
constexpr int ad_golem_pound8 = 15901;
constexpr int ad_golem_pound9 = 15902;
constexpr int ad_golem_pound10 = 15903;
constexpr int ad_golem_pound11 = 15904;
constexpr int ad_golem_pound12 = 15905;
constexpr int ad_golem_pound13 = 15906;
constexpr int ad_golem_pound14 = 15907;
constexpr int ad_golem_pound15 = 15908;
constexpr int ad_golem_pound16 = 15909;
constexpr int ad_golem_pound17 = 15910;
constexpr int ad_golem_pound18 = 15911;
constexpr int ad_golem_pound19 = 15912;
constexpr int ad_golem_pound20 = 15913;
constexpr int ad_golem_pound21 = 15914;
constexpr int ad_golem_pound22 = 15915;
constexpr int ad_golem_pound23 = 15916;
constexpr int ad_golem_pound24 = 15917;
constexpr int ad_golem_knock1 = 15918;
constexpr int ad_golem_knock2 = 15919;
constexpr int ad_golem_knock3 = 15920;
constexpr int ad_golem_knock4 = 15921;
constexpr int ad_golem_knock5 = 15922;
constexpr int ad_golem_knock6 = 15923;
constexpr int ad_golem_knock7 = 15924;
constexpr int ad_golem_knock8 = 15925;
constexpr int ad_golem_knock9 = 15926;
constexpr int ad_golem_knock10 = 15927;
constexpr int ad_golem_knock11 = 15928;
constexpr int ad_golem_knock12 = 15929;
constexpr int ad_golem_knock13 = 15930;
constexpr int ad_golem_knock14 = 15931;
constexpr int ad_golem_knock15 = 15932;
constexpr int ad_golem_knock16 = 15933;
constexpr int ad_golem_knock17 = 15934;
constexpr int ad_golem_knock18 = 15935;
constexpr int ad_golem_knock19 = 15936;
constexpr int ad_golem_knock20 = 15937;
constexpr int ad_golem_knock21 = 15938;
constexpr int ad_golem_knock22 = 15939;
constexpr int ad_golem_knock23 = 15940;
constexpr int ad_golem_knock24 = 15941;
constexpr int ad_golem_footstomp = 15942;
constexpr int ad_golem_stomp1 = 15943;
constexpr int ad_golem_stomp2 = 15944;
constexpr int ad_golem_stomp3 = 15945;
constexpr int ad_golem_stomp4 = 15946;
constexpr int ad_golem_stomp5 = 15947;
constexpr int ad_golem_stomp6 = 15948;
constexpr int ad_golem_stomp7 = 15949;
constexpr int ad_golem_stomp8 = 15950;
constexpr int ad_golem_stomp9 = 15951;
constexpr int ad_golem_stomp10 = 15952;
constexpr int ad_golem_stomp11 = 15953;
constexpr int ad_golem_stomp12 = 15954;
constexpr int ad_golem_stomp13 = 15955;
constexpr int ad_golem_stomp14 = 15956;
constexpr int ad_golem_stomp15 = 15957;
constexpr int ad_golem_stomp16 = 15958;
constexpr int ad_golem_stomp17 = 15959;
constexpr int ad_golem_stomp18 = 15960;
constexpr int ad_golem_stomp19 = 15961;
constexpr int ad_golem_stomp20 = 15962;
constexpr int ad_golem_stomp21 = 15963;
constexpr int ad_golem_stomp22 = 15964;
constexpr int ad_golem_stomp23 = 15965;
constexpr int ad_golem_stomp24 = 15966;
constexpr int ad_golem_melee = 15967;
constexpr int ad_golem_rockstorm = 15968;
constexpr int ad_golem_magtime = 15969;
constexpr int ad_golem_magic1 = 15970;
constexpr int ad_golem_magic2 = 15971;
constexpr int ad_golem_magic3 = 15972;
constexpr int ad_golem_magic4 = 15973;
constexpr int ad_golem_magic5 = 15974;
constexpr int ad_golem_magic6 = 15975;
constexpr int ad_golem_magic7 = 15976;
constexpr int ad_golem_magic8 = 15977;
constexpr int ad_golem_magic9 = 15978;
constexpr int ad_golem_magic10 = 15979;
constexpr int ad_golem_magic11 = 15980;
constexpr int ad_golem_magic12 = 15981;
constexpr int ad_golem_magic13 = 15982;
constexpr int ad_golem_magic14 = 15983;
constexpr int ad_golem_magic15 = 15984;
constexpr int ad_golem_magic16 = 15985;
constexpr int ad_golem_magic17 = 15986;
constexpr int ad_golem_magic18 = 15987;
constexpr int ad_golem_magic19 = 15988;
constexpr int ad_golem_magic20 = 15989;
constexpr int ad_golem_magic21 = 15990;
constexpr int ad_golem_magic22 = 15991;
constexpr int ad_golem_magic23 = 15992;
constexpr int ad_golem_magic24 = 15993;
constexpr int ad_golem_painA1 = 15994;
constexpr int ad_golem_painA2 = 15995;
constexpr int ad_golem_painA3 = 15996;
constexpr int ad_golem_painA4 = 15997;
constexpr int ad_golem_painA5 = 15998;
constexpr int ad_golem_painB1 = 15999;
constexpr int ad_golem_painB2 = 16000;
constexpr int ad_golem_painB3 = 16001;
constexpr int ad_golem_painB4 = 16002;
constexpr int ad_golem_painB5 = 16003;
constexpr int ad_golem_painB6 = 16004;
constexpr int ad_golem_painB7 = 16005;
constexpr int ad_golem_painB8 = 16006;
constexpr int ad_golem_painB9 = 16007;
constexpr int ad_golem_pain = 16008;
constexpr int ad_golem_death1 = 16009;
constexpr int ad_golem_death2 = 16010;
constexpr int ad_golem_death3 = 16011;
constexpr int ad_golem_death4 = 16012;
constexpr int ad_golem_death5 = 16013;
constexpr int ad_golem_death6 = 16014;
constexpr int ad_golem_death7 = 16015;
constexpr int ad_golem_death8 = 16016;
constexpr int ad_golem_death9 = 16017;
constexpr int ad_golem_death10 = 16018;
constexpr int ad_golem_death11 = 16019;
constexpr int ad_golem_death12 = 16020;
constexpr int ad_golem_death13 = 16021;
constexpr int ad_golem_death14 = 16022;
constexpr int ad_golem_death15 = 16023;
constexpr int ad_golem_death16 = 16024;
constexpr int ad_golem_death17 = 16025;
constexpr int ad_golem_death18 = 16026;
constexpr int ad_golem_death19 = 16027;
constexpr int ad_golem_death20 = 16028;
constexpr int ad_golem_death21 = 16029;
constexpr int ad_golem_death22 = 16030;
constexpr int ad_golem_die = 16031;
constexpr int ad_golem_birth = 16032;
constexpr int ad_golem_wakefinished = 16033;
constexpr int ad_golem_wake1 = 16034;
constexpr int ad_golem_wake2 = 16035;
constexpr int ad_golem_wake3 = 16036;
constexpr int ad_golem_wake4 = 16037;
constexpr int ad_golem_wake5 = 16038;
constexpr int ad_golem_wake6 = 16039;
constexpr int ad_golem_wake7 = 16040;
constexpr int ad_golem_wake8 = 16041;
constexpr int ad_golem_wake9 = 16042;
constexpr int ad_golem_wake10 = 16043;
constexpr int ad_golem_wake11 = 16044;
constexpr int ad_golem_wake12 = 16045;
constexpr int ad_golem_wake13 = 16046;
constexpr int ad_golem_wake14 = 16047;
constexpr int ad_golem_wake15 = 16048;
constexpr int ad_golem_wake16 = 16049;
constexpr int ad_golem_tranB1 = 16050;
constexpr int ad_golem_tranB2 = 16051;
constexpr int ad_golem_tranB3 = 16052;
constexpr int ad_golem_tranB4 = 16053;
constexpr int ad_golem_tranB5 = 16054;
constexpr int ad_golem_tranB6 = 16055;
constexpr int ad_golem_tranB7 = 16056;
constexpr int ad_golem_tranB8 = 16057;
constexpr int ad_golem_tranB9 = 16058;
constexpr int ad_golem_tranB10 = 16059;
constexpr int ad_golem_tranB11 = 16060;
constexpr int ad_golem_tranB12 = 16061;
constexpr int ad_golem_tranB13 = 16062;
constexpr int ad_golem_wakeup = 16063;
constexpr int ad_golem_statue = 16064;
constexpr int ad_monster_golem = 16065;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm golem_death_wav {69206}; // "golem/death.wav"
constexpr game::StrImm golem_groundslam_wav {69204}; // "golem/groundslam.wav"
constexpr game::StrImm golem_idle1a_wav {69209}; // "golem/idle1a.wav"
constexpr game::StrImm golem_idle1b_wav {69210}; // "golem/idle1b.wav"
constexpr game::StrImm golem_idle2a_wav {69211}; // "golem/idle2a.wav"
constexpr game::StrImm golem_idle2b_wav {69212}; // "golem/idle2b.wav"
constexpr game::StrImm golem_melee_pound_wav {69202}; // "golem/melee_pound.wav"
constexpr game::StrImm golem_melee_punch_wav {69203}; // "golem/melee_punch.wav"
constexpr game::StrImm golem_melee_swipe_wav {69201}; // "golem/melee_swipe.wav"
constexpr game::StrImm golem_pain1_wav {69213}; // "golem/pain1.wav"
constexpr game::StrImm golem_pain2_wav {69214}; // "golem/pain2.wav"
constexpr game::StrImm golem_rockstorm_wav {69205}; // "golem/rockstorm.wav"
constexpr game::StrImm golem_sight_wav {69215}; // "golem/sight.wav"
constexpr game::StrImm golem_wakestatue_wav {69207}; // "golem/wakestatue.wav"
constexpr game::StrImm progs_mon_golem_mdl {69208}; // "progs/mon_golem.mdl"
constexpr game::StrImm was_crushed_by_a_golem_nl {69219}; // " was crushed by a Golem\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_golem.qc:88
void ad_golem_ai_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_ai_walk);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	// if (self.frame == $walk1 || self.frame == $walk17)
	if (E (G->self)->frame == 51.0f || E (G->self)->frame == 67.0f)
	{
		// { ad_ai_walk(0); ad_monster_footstep(ad_FALSE); }
		qc::ad_ai_walk (0.0f);
		qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
		// else if (self.frame == $walk2 || self.frame == $walk18) ad_ai_walk(1);
	}
	else
	{
		if (E (G->self)->frame == 52.0f || E (G->self)->frame == 68.0f)
		{
			qc::ad_ai_walk (1.0f);
			// else ad_ai_walk(2);
		}
		else
		{
			qc::ad_ai_walk (2.0f);
			// self.nextthink = time + 0.05;
		}
	}
	t1 = QF (QCPP_ADDRESS (G->self, fld::nextthink, 569305));
	QCPP_STOREP (QI (t1), QI (G->time + 0.0500000007f));
	// if (self.frame == $walk8 || self.frame == $walk25) ad_monster_idle_sound();
	if (E (G->self)->frame == 58.0f || E (G->self)->frame == 75.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// };
}

// ad/ad_mon_golem.qc:133
void ad_golem_ai_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_ai_run);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	// if (self.frame == $run1 || self.frame == $run13)
	if (E (G->self)->frame == 85.0f || E (G->self)->frame == 97.0f)
	{
		// { ad_ai_run(0); ad_monster_footstep(ad_FALSE); }
		qc::ad_ai_run (0.0f);
		qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
		// else if (self.frame == $run2 || self.frame == $run14) ad_ai_run(3);
	}
	else
	{
		if (E (G->self)->frame == 86.0f || E (G->self)->frame == 98.0f)
		{
			qc::ad_ai_run (3.0f);
			// else ad_ai_run(5);
		}
		else
		{
			qc::ad_ai_run (5.0f);
			// self.nextthink = time + 0.05;
		}
	}
	t1 = QF (QCPP_ADDRESS (G->self, fld::nextthink, 569443));
	QCPP_STOREP (QI (t1), QI (G->time + 0.0500000007f));
	// if (self.frame == $run7 || self.frame == $run18) ad_monster_idle_sound();
	if (E (G->self)->frame == 91.0f || E (G->self)->frame == 102.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// };
}

// ad/ad_mon_golem.qc:169
void ad_golem_mcharge (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_mcharge);
	// void(float ad_dist) ad_golem_mcharge = { ad_ai_charge(ad_dist);self.nextthink = time + 0.05;};
	qc::ad_ai_charge (self, ad_dist);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_golem.qc:180
static void ad_golem_punch9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_punch9 = [ $punch9, ad_golem_punch10 ] {ad_golem_mcharge(5);
	qc::ad_golem_mcharge (self, 5.0f);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::golem_melee_swipe_wav, 1.0f, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_golem.qc:184
static void ad_golem_punch12_act (Ent)
{
	QCPP_VM ();
	// void() ad_golem_punch12 = [ $punch12, ad_golem_punch13 ] {ad_golem_mcharge(2);
	qc::ad_golem_mcharge (game::self (), 2.0f);
	// self.ad_meleehitsound = "golem/melee_pound.wav";
	game::self ().set (&qfields::ad_meleehitsound, qstr::golem_melee_pound_wav);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_golem.qc:211
static void ad_golem_pound9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_pound9 = [ $pound9, ad_golem_pound10 ] {ad_golem_mcharge(5);
	qc::ad_golem_mcharge (self, 5.0f);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::golem_melee_swipe_wav, 1.0f, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_golem.qc:215
static void ad_golem_pound12_act (Ent)
{
	QCPP_VM ();
	// void() ad_golem_pound12 = [ $pound12, ad_golem_pound13 ] {ad_golem_mcharge(2);
	qc::ad_golem_mcharge (game::self (), 2.0f);
	// self.ad_meleehitsound = "golem/melee_pound.wav";
	game::self ().set (&qfields::ad_meleehitsound, qstr::golem_melee_pound_wav);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(40);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (40.0f);
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_golem.qc:245
static void ad_golem_knock12_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_knock12 = [ $knock12, ad_golem_knock13 ] {ad_golem_mcharge(5);
	qc::ad_golem_mcharge (self, 5.0f);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::golem_melee_swipe_wav, 1.0f, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_golem.qc:250
static void ad_golem_knock16_act (Ent)
{
	QCPP_VM ();
	// void() ad_golem_knock16 = [ $knock16, ad_golem_knock17 ] {ad_golem_mcharge(1);
	int t1;
	glm::vec3 v0;
	qc::ad_golem_mcharge (game::self (), 1.0f);
	// self.ad_meleehitsound = "golem/melee_punch.wav";
	game::self ().set (&qfields::ad_meleehitsound, qstr::golem_melee_punch_wav);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
	// if (self.ad_meleecontact == ad_FALSE) {
	if (E (G->self)->ad_meleecontact == G->cVR_OffHand)
	{
		// self.pos1 = self.enemy.origin - self.origin;
		v0 = E (E (G->self)->enemy)->origin - E (G->self)->origin;
		game::self ().set (&qfields::pos1, v0);
		// self.pos1_z = 0;
		QSETF (G->self, fld::pos1_z, 569843, 0.0f);
		// self.pos1 = normalize(self.pos1);
		QSETV (OFS_RETURN, qbi::normalize (E (G->self)->pos1));
		QSETV3 (G->self, fld::pos1, 569847, QV (OFS_RETURN));
		// self.enemy.velocity = self.enemy.velocity + self.pos1 * 400;
		v0 = E (E (G->self)->enemy)->velocity + (E (G->self)->pos1 * 400.0f);
		Ent (E (G->self)->enemy).set (&qfields::velocity, v0);
		// self.enemy.velocity_z = self.enemy.velocity_z + 250;
		QSETF (E (G->self)->enemy, fld::velocity_z, 569861, E (E (G->self)->enemy)->velocity.z + 250.0f);
		// self.enemy.flags = self.enemy.flags - (self.enemy.flags & ad_FL_ONGROUND);
		t1 = QI (E (E (G->self)->enemy)->flags - (float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_ONGROUND_));
		Ent (E (G->self)->enemy).set (&qfields::flags, QF (t1));
	}
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_golem.qc:271
static void ad_golem_knock24_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_knock24 = [ $knock24, ad_golem_run1 ] {
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// ad_golem_mcharge(5);
	qc::ad_golem_mcharge (self, 5.0f);
	// if (self.enemy.health > 1 && !(self.spawnflags & ad_MON_GOLEM_MELEEONLY)) {
	t0 = QI (E (self->enemy)->health > 1.0f);
	if (t0)
	{
		t1 = !(float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF (t0) && t1)
	{
		// if (!ad_visblocked_wide(self.enemy, '0 0 34', '0 0 24')) {
		t0 = QI (qc::ad_visblocked_wide (self, self->enemy, glm::vec3 (0.0f, 0.0f, 34.0f), glm::vec3 (0.0f, 0.0f, 24.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished (2 + 2*random());
			t0 = QI (2.0f * qbi::random ());
			qc::ad_SUB_AttackFinished (self, 2.0f + QF (t0));
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// };
	}
}

// ad/ad_mon_golem.qc:284
void ad_golem_footstomp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_footstomp);
	// void() ad_golem_footstomp = {self.nextthink = time + 0.05;};
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_golem.qc:286
static void ad_golem_stomp1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_stomp1 = [ $stomp1, ad_golem_stomp2 ] {ad_golem_footstomp();
	qc::ad_golem_footstomp (self);
	// self.ad_pain_finished = time + self.ad_pain_timeout;};
	self.set (&qfields::ad_pain_finished, G->time + self->ad_pain_timeout);
}

// ad/ad_mon_golem.qc:288
static void ad_golem_stomp2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_stomp2 = [ $stomp2, ad_golem_stomp3 ] {ad_golem_footstomp();
	qc::ad_golem_footstomp (self);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);};
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL (569947, 5, qct::sound);
}

// ad/ad_mon_golem.qc:300
static void ad_golem_stomp13_act (Ent)
{
	QCPP_VM ();
	// void() ad_golem_stomp13 = [ $stomp13, ad_golem_stomp14 ] {
	// ad_golem_footstomp(); self.ad_meleehitsound = "golem/groundslam.wav";
	qc::ad_golem_footstomp (game::self ());
	game::self ().set (&qfields::ad_meleehitsound, qstr::golem_groundslam_wav);
	// ad_ai_shockwave(ad_MONAI_STOMPIMPACT, ad_MONAI_STOMPDAMAGE, ad_MONAI_STOMPRADIUS, ad_MONAI_STOMPFORWARD, ad_MONAI_STOMPUP);
	qc::ad_ai_shockwave (G->ad_MONAI_STOMPIMPACT,
	                     G->IID_LAVA_NAILGUN_,
	                     G->FL_ONGROUND_,
	                     G->VR_GRENSHOT_KNOCK_MIN_,
	                     G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_golem.qc:314
static void ad_golem_stomp24_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_stomp24 = [ $stomp24, ad_golem_run1 ] {
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// ad_golem_footstomp(); ad_monster_footstep(ad_FALSE);
	qc::ad_golem_footstomp (self);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// if (self.enemy.health > 1 && !(self.spawnflags & ad_MON_GOLEM_MELEEONLY)) {
	t0 = QI (E (self->enemy)->health > 1.0f);
	if (t0)
	{
		t1 = !(float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF (t0) && t1)
	{
		// if (!ad_visblocked_wide(self.enemy, '0 0 34', '0 0 24')) {
		t0 = QI (qc::ad_visblocked_wide (self, self->enemy, glm::vec3 (0.0f, 0.0f, 34.0f), glm::vec3 (0.0f, 0.0f, 24.0f)));
		if (!t0)
		{
			// ad_SUB_AttackFinished (2 + 2*random());
			t0 = QI (2.0f * qbi::random ());
			qc::ad_SUB_AttackFinished (self, 2.0f + QF (t0));
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// };
	}
}

// ad/ad_mon_golem.qc:330
void ad_golem_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_melee);
	// if (self.enemy.flags & ad_FL_MONSTER) ad_golem_knock1();
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::playFrame (G->ad_golem_knock1, self);
		// }
		return;
	}
	// self.ad_meleeattack = random();
	self.set (&qfields::ad_meleeattack, qbi::random ());
	// if (self.ad_meleeattack < 0.2) ad_golem_knock1();
	if (self->ad_meleeattack < 0.200000003f)
	{
		game::playFrame (G->ad_golem_knock1, self);
		// }
		return;
	}
	// else if (self.ad_meleeattack < 0.6) ad_golem_punch1();
	if (self->ad_meleeattack < 0.600000024f)
	{
		game::playFrame (G->ad_golem_punch1, self);
		// }
		return;
	}
	// else ad_golem_pound1();
	game::playFrame (G->ad_golem_pound1, self);
	// }
}

// ad/ad_mon_golem.qc:344
void ad_golem_rockstorm (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_rockstorm);
	float ad_shotcount, ad_zpart, t1;
	int t0;
	glm::vec3 ad_org, ad_dir, ad_yrand, ad_zrand, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + v_forward*20;
	ad_org = self->origin + (G->v_forward * 20.0f);
	// ad_zpart = 25 + rint(random()*25);
	ad_zpart = 25.0f + qbi::rint (qbi::random () * 25.0f);
	// ad_particle_explode(ad_org, ad_zpart, 2, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode (self, ad_org, ad_zpart, 2.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// if (random() < 0.5) ad_shotcount = 2;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		ad_shotcount = 2.0f;
		// else ad_shotcount = 3;
	}
	else
	{
		ad_shotcount = 3.0f;
		// while (ad_shotcount > 0) {
	}
	for (;;)
	{
		frame.loop ();
		if (!(ad_shotcount > 0.0f))
			break;
		// ad_yrand = (ad_crandom()*30)*v_right;
		t0 = QI (qc::ad_crandom () * 30.0f);
		ad_yrand = QF (t0) * G->v_right;
		// ad_zrand = (ad_crandom()*30)*v_up;
		t0 = QI (qc::ad_crandom () * 30.0f);
		ad_zrand = QF (t0) * G->v_up;
		// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset) + ad_yrand + ad_zrand;
		v0 = self->origin;
		v0 = v0 + qc::ad_attack_vector (self->ad_attack_offset);
		ad_org = (v0 + ad_yrand) + ad_zrand;
		// ad_dir = (self.enemy.origin - ad_org) + (v_right*(ad_crandom()*50));
		v0 = E (self->enemy)->origin - ad_org;
		t0 = QI (qc::ad_crandom () * 50.0f);
		ad_dir = v0 + (G->v_right * QF (t0));
		// ad_dir = normalize (ad_dir);
		ad_dir = qbi::normalize (ad_dir);
		// self.ad_attack_speed = ad_SPEED_GOLEMSPIKE + (ad_skill * ad_SPEED_GOLEMSKILL) + random()*10;
		t0 = QI (G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
		t1 = qbi::random () * 10.0f;
		t0 = QI (QF (t0) + t1);
		self.set (&qfields::ad_attack_speed, QF (t0));
		// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_GROCK, self.ad_attack_speed);
		qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_GROCK, self->ad_attack_speed);
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_golem.qc:382
void ad_golem_magtime (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_magtime);
	// void() ad_golem_magtime = {self.nextthink = time + 0.05;};
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_golem.qc:384
static void ad_golem_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_magic1 = [ $magic1, ad_golem_magic2 ] {ad_golem_magtime();ad_ai_face();
	qc::ad_golem_magtime (self);
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1.5;
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// sound (self, ad_CHAN_WEAPON, "golem/rockstorm.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::golem_rockstorm_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_golem.qc:399
static void ad_golem_magic13_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_magic13 = [ $magic13, ad_golem_magic14 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_golem_magic13, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_golem_magic13, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_golem_magtime();ad_golem_rockstorm();};
	qc::ad_golem_magtime (self);
	qc::ad_golem_rockstorm (self);
}

// ad/ad_mon_golem.qc:437
void ad_golem_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.lip < 0.4) ad_golem_painB1(); // Long
			if (self->lip < 0.400000006f)
			{
				game::playFrame (G->ad_golem_painB1);
				// else ad_golem_painA1();    // Short
				return;
			}
			game::playFrame (G->ad_golem_painA1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// self.ad_pain_finished = time + 0.9;
			self.set (&qfields::ad_pain_finished, G->time + 0.899999976f);
			// ad_golem_painB1 ();
			game::playFrame (G->ad_golem_painB1);
		}
		// };
	}
}

// ad/ad_mon_golem.qc:484
void ad_golem_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 300.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 250.0f);
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "golem/death.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::golem_death_wav, 1.0f, G->TRUE_);
		// ad_golem_death1 ();
		game::playFrame (G->ad_golem_death1);
	}
	// };
}

// ad/ad_mon_golem.qc:503
void ad_golem_birth (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_birth);
	float t0;
	// if (random() < 0.8) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	t0 = qbi::random () < 0.800000012f;
	if (QI (t0))
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 50.0f, 250.0f);
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_mon_golem.qc:510
void ad_golem_wakefinished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wakefinished);
	// if (self.spawnflags & ad_MON_STATUE)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_STATUE;
		self.set (&qfields::spawnflags, self->spawnflags - G->VR_ATT_DAGGER_);
	}
	// self.ad_spawnstatue = ad_FALSE;  // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// self.ad_th_stand = ad_golem_stand1; // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_golem_stand1);
	// self.ad_th_walk = ad_golem_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_golem_walk1);
	// self.ad_th_run = ad_golem_run1;  // Running
	self.set (&qfields::ad_th_run, G->ad_golem_run1);
	// self.ad_th_melee = ad_golem_melee; // Fist attack
	self.set (&qfields::ad_th_melee, G->ad_golem_melee);
	// if (!(self.spawnflags & ad_MON_GOLEM_MELEEONLY))
	if (!QI ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
	{
		// self.ad_th_missile = ad_golem_magic1;
		self.set (&qfields::ad_th_missile, G->ad_golem_magic1);
	}
	// self.ad_th_slide = ad_golem_stomp1; // Floor stomp
	self.set (&qfields::ad_th_slide, G->ad_golem_stomp1);
	// self.ad_th_pain = ad_golem_pain;  // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_golem_pain);
	// self.ad_th_die = ad_golem_die;  // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_golem_die);
	// self.takedamage = ad_DAMAGE_AIM; // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// ad_monster_targets();    // Check for targets
	qc::ad_monster_targets (self);
	// ad_golem_birth();     // more rubble
	qc::ad_golem_birth (self);
	// };
}

// ad/ad_mon_golem.qc:532
static void ad_golem_wake1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_golem_wake1 =[ $birth1, ad_golem_wake2 ] {ad_golem_birth();
	qc::ad_golem_birth (self);
	// sound (self, ad_CHAN_BODY, "golem/wakestatue.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::golem_wakestatue_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_golem.qc:566
void ad_golem_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_wakeup);
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// self.skin = 0; // Glowing eyes!
	self.set (&qfields::skin, 0.0f);
	// ad_golem_wake1();
	game::playFrame (G->ad_golem_wake1, self);
	// };
}

// ad/ad_mon_golem.qc:579
void ad_golem_statue (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_golem_statue);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_targ_angle, ad_new_frame, t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// if (random() < ad_MON_IDLE_SOUND && self.pos1_z > 1) {
	F (OFS_RETURN) = qbi::random ();
	t0 = F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_;
	if (QI (t0))
	{
		t1 = self->pos1.z > 1.0f;
	}
	if (t0 && t1)
	{
		// ad_new_frame = ad_TRUE;
		ad_new_frame = G->TRUE_;
		// self.ad_oldenemy = checkclient();
		self.set (&qfields::ad_oldenemy, bi::checkclient ());
		// if (self.ad_oldenemy.flags & ad_FL_CLIENT) {
		if ((float)((int)E (self->ad_oldenemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_targ_angle  = ad_viewangle(self.origin, self.ad_oldenemy.origin, 0, ad_TRUE, self.ad_oldenemy.v_angle_y);
			ad_targ_angle = qc::ad_viewangle (self->origin,
			                                  E (self->ad_oldenemy)->origin,
			                                  0.0f,
			                                  G->TRUE_,
			                                  E (self->ad_oldenemy)->v_angle.y);
			// if (ad_targ_angle < 135 || ad_targ_angle > 225) ad_new_frame = ad_FALSE;
			if ((ad_targ_angle < 135.0f) || (ad_targ_angle > 225.0f))
			{
				ad_new_frame = G->cVR_OffHand;
			}
			// self.lip = self.pos1_x + rint(random()*self.pos1_z);
		}
		t0 = self->pos1.x;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + qbi::rint (F (OFS_RETURN) * self->pos1.z);
		self.set (&qfields::lip, t0);
		// if (ad_new_frame) {
		if (ad_new_frame != 0.0f)
		{
			// sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_idle_sound, 1.0f, G->TRUE_);
			// self.frame = self.lip;
			self.set (&qfields::frame, self->lip);
		}
		// self.think = ad_golem_statue;
	}
	self.set (&qfields::think, G->ad_golem_statue);
	// self.nextthink = time + 5 + random()*5;
	t0 = G->time + 5.0f;
	t1 = qbi::random () * 5.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_mon_golem.qc:607
void ad_monster_golem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_golem);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_golem.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_golem_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	bi::precache_model (Str (G->ad_MODEL_PROJ_RINGSHOCK));
	// precache_model (ad_MODEL_PROJ_GROCK1);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GROCK1));
	// precache_model (ad_MODEL_PROJ_GROCK2);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GROCK2));
	// self.ad_gibtype = ad_GIBTYPE_STONE;  // Stoney gibs!
	self.set (&qfields::ad_gibtype, G->TRUE_);
	// self.ad_gib1mdl = ad_MODEL_PROJ_GROCK1; // small golem rock
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_GROCK1));
	// self.ad_gib2mdl = ad_MODEL_PROJ_GROCK2; // medium golem rock
	self.set (&qfields::ad_gib2mdl, game::Str (G->ad_MODEL_PROJ_GROCK2));
	// self.ad_gib1frame = self.ad_gib2frame = 9;
	self.set (&qfields::ad_gib2frame, 9.0f);
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "golem/idle1a.wav";
	self.set (&qfields::ad_idle_sound, qstr::golem_idle1a_wav);
	// self.ad_idle_sound2 = "golem/idle1b.wav";
	self.set (&qfields::ad_idle_sound2, qstr::golem_idle1b_wav);
	// self.ad_idle_soundcom = "golem/idle2a.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::golem_idle2a_wav);
	// self.ad_idle_soundcom2 = "golem/idle2b.wav";
	self.set (&qfields::ad_idle_soundcom2, qstr::golem_idle2b_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound (self.ad_idle_soundcom2);
	bi::precache_sound (self->ad_idle_soundcom2);
	// precache_sound ("golem/wakestatue.wav");
	bi::precache_sound (qstr::golem_wakestatue_wav);
	// precache_sound ("golem/melee_swipe.wav");
	bi::precache_sound (qstr::golem_melee_swipe_wav);
	// precache_sound ("golem/melee_punch.wav");
	bi::precache_sound (qstr::golem_melee_punch_wav);
	// precache_sound ("golem/melee_pound.wav");
	bi::precache_sound (qstr::golem_melee_pound_wav);
	// precache_sound ("golem/groundslam.wav");
	bi::precache_sound (qstr::golem_groundslam_wav);
	// precache_sound ("golem/rockstorm.wav");
	bi::precache_sound (qstr::golem_rockstorm_wav);
	// precache_sound (ad_SOUND_IMP_ROCK1);
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK1));
	// precache_sound (ad_SOUND_IMP_ROCK2);
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK2));
	// precache_sound (ad_SOUND_IMP_ROCK3);
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK3));
	// precache_sound (ad_SOUND_IMP_ROCK4);
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK4));
	// self.ad_pain_sound = "golem/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::golem_pain1_wav);
	// self.ad_pain_sound2 = "golem/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::golem_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("golem/death.wav");
	bi::precache_sound (qstr::golem_death_wav);
	// self.ad_sight_sound = "golem/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::golem_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GOLEM;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->MG3_BASE_HEALTH_);
	}
	// if (self.health < 1) self.health = 500;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 500.0f);
	}
	// self.ad_gibhealth = -60;   // Same as shambler
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;   // Demon level
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_pain_timeout = 2;   // Does not repeat pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_infightextra = 3;   // Triple damage to other monsters
	self.set (&qfields::ad_infightextra, 3.0f);
	// self.ad_steptype = ad_FS_TYPEGIANT; // Giant sound
	self.set (&qfields::ad_steptype, G->AID_PLASMA_);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_bleedcolour = 16;   // Brown dust/dirt
	self.set (&qfields::ad_bleedcolour, 16.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEGOLEM;
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_attack_offset = '10 0 30';  // Rock storm
	self.set (&qfields::ad_attack_offset, glm::vec3 (10.0f, 0.0f, 30.0f));
	// self.ad_poisonous = ad_FALSE;    // Stone is not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was crushed by a Golem\n";
	self.set (&qfields::ad_deathstring, qstr::was_crushed_by_a_golem_nl);
	// self.ad_th_checkattack = ad_GolemCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_GolemCheckAttack);
	// self.ad_th_die = ad_golem_die;
	self.set (&qfields::ad_th_die, G->ad_golem_die);
	// self.ad_resist_shells = 0; self.ad_resist_nails = 0.5;
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_nails, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!self.pos1_x) {
		if (!QI (self->pos1.x))
		{
			// self.pos1_x = $magic1;  // Default pose (wakeup)
			QSETF (G->self, fld::pos1, 570809, 179.0f);
			// self.pos1_y = $magic24;
			QSETF (G->self, fld::pos1_y, 570811, 202.0f);
		}
		// if (self.frame > 0) {
		if (self->frame > 0.0f)
		{
			// self.pos1_x = self.pos1_y = self.frame;
			t0 = self->frame;
			QSETF (G->self, fld::pos1_y, 570817, t0);
			QSETF (G->self, fld::pos1, 570819, t0);
		}
		// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
		F (OFS_RETURN) = qbi::fabs (self->pos1.y - self->pos1.x);
		QSETF (G->self, fld::pos1_z, 570825, F (OFS_RETURN));
		// self.frame = self.pos1_x;  // Setup frame / pose
		self.set (&qfields::frame, self->pos1.x);
		// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		self.set (&qfields::ad_spawnstatue, G->TRUE_);
		// self.ad_th_stand = ad_golem_statue; // Stone idle sound
		self.set (&qfields::ad_th_stand, G->ad_golem_statue);
		// self.ad_think1 = ad_golem_wakeup;  // Wakeup statue angry at player
		self.set (&qfields::ad_think1, G->ad_golem_wakeup);
		// self.skin = 1;     // Statue skin (+grey, no eyes)
		self.set (&qfields::skin, 1.0f);
		// else {
		// self.ad_th_stand = ad_golem_stand1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_golem_stand1);
		// self.ad_th_walk = ad_golem_walk1;
		self.set (&qfields::ad_th_walk, G->ad_golem_walk1);
		// self.ad_th_run = ad_golem_run1;
		self.set (&qfields::ad_th_run, G->ad_golem_run1);
		// self.ad_th_melee = ad_golem_melee;
		self.set (&qfields::ad_th_melee, G->ad_golem_melee);
		// if (!(self.spawnflags & ad_MON_GOLEM_MELEEONLY))
		if (!QI ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
		{
			// self.ad_th_missile = ad_golem_magic1;
			self.set (&qfields::ad_th_missile, G->ad_golem_magic1);
		}
		// self.ad_th_slide = ad_golem_stomp1;
		self.set (&qfields::ad_th_slide, G->ad_golem_stomp1);
		// self.ad_th_pain = ad_golem_pain;
		self.set (&qfields::ad_th_pain, G->ad_golem_pain);
		// self.ad_classtype = ad_CT_MONGOLEM;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONGOLEM);
	// self.ad_classgroup = ad_CG_STONE;
	self.set (&qfields::ad_classgroup, G->ad_CG_STONE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_golem[] = {
	// ad/ad_mon_golem.qc:65
	{fnum::ad_golem_stand1, 0, fnum::ad_golem_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $wait1
	{fnum::ad_golem_stand2, 1, fnum::ad_golem_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $wait2
	{fnum::ad_golem_stand3, 2, fnum::ad_golem_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $wait3
	{fnum::ad_golem_stand4, 3, fnum::ad_golem_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $wait4
	{fnum::ad_golem_stand5, 4, fnum::ad_golem_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $wait5
	{fnum::ad_golem_stand6, 5, fnum::ad_golem_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $wait6
	{fnum::ad_golem_stand7, 6, fnum::ad_golem_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $wait7
	{fnum::ad_golem_stand8, 7, fnum::ad_golem_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $wait8
	{fnum::ad_golem_stand9, 8, fnum::ad_golem_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $wait9
	{fnum::ad_golem_stand10, 9, fnum::ad_golem_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $wait10
	{fnum::ad_golem_stand11, 10, fnum::ad_golem_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $wait11
	{fnum::ad_golem_stand12, 11, fnum::ad_golem_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $wait12
	{fnum::ad_golem_stand13, 12, fnum::ad_golem_stand14, [] (Ent) { qc::ad_ai_stand (); }}, // $wait13
	{fnum::ad_golem_stand14, 13, fnum::ad_golem_stand15, [] (Ent) { qc::ad_ai_stand (); }}, // $wait14
	{fnum::ad_golem_stand15, 14, fnum::ad_golem_stand16, [] (Ent) { qc::ad_ai_stand (); }}, // $wait15
	{fnum::ad_golem_stand16, 15, fnum::ad_golem_stand17, [] (Ent) { qc::ad_ai_stand (); }}, // $wait16
	{fnum::ad_golem_stand17, 16, fnum::ad_golem_stand18, [] (Ent) { qc::ad_ai_stand (); }}, // $wait17
	{fnum::ad_golem_stand18, 17, fnum::ad_golem_stand19, [] (Ent) { qc::ad_ai_stand (); }}, // $wait18
	{fnum::ad_golem_stand19, 18, fnum::ad_golem_stand20, [] (Ent) { qc::ad_ai_stand (); }}, // $wait19
	{fnum::ad_golem_stand20, 19, fnum::ad_golem_stand21, [] (Ent) { qc::ad_ai_stand (); }}, // $wait20
	{fnum::ad_golem_stand21, 20, fnum::ad_golem_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $wait21

	// ad/ad_mon_golem.qc:97
	{fnum::ad_golem_walk1, 51, fnum::ad_golem_walk2, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk1
	{fnum::ad_golem_walk2, 52, fnum::ad_golem_walk3, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk2
	{fnum::ad_golem_walk3, 53, fnum::ad_golem_walk4, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk3
	{fnum::ad_golem_walk4, 54, fnum::ad_golem_walk5, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk4
	{fnum::ad_golem_walk5, 55, fnum::ad_golem_walk6, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk5
	{fnum::ad_golem_walk6, 56, fnum::ad_golem_walk7, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk6
	{fnum::ad_golem_walk7, 57, fnum::ad_golem_walk8, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk7
	{fnum::ad_golem_walk8, 58, fnum::ad_golem_walk9, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk8
	{fnum::ad_golem_walk9, 59, fnum::ad_golem_walk10, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk9
	{fnum::ad_golem_walk10, 60, fnum::ad_golem_walk11, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk10
	{fnum::ad_golem_walk11, 61, fnum::ad_golem_walk12, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk11
	{fnum::ad_golem_walk12, 62, fnum::ad_golem_walk13, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk12
	{fnum::ad_golem_walk13, 63, fnum::ad_golem_walk14, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk13
	{fnum::ad_golem_walk14, 64, fnum::ad_golem_walk15, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk14
	{fnum::ad_golem_walk15, 65, fnum::ad_golem_walk16, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk15
	{fnum::ad_golem_walk16, 66, fnum::ad_golem_walk17, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk16
	{fnum::ad_golem_walk17, 67, fnum::ad_golem_walk18, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk17
	{fnum::ad_golem_walk18, 68, fnum::ad_golem_walk19, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk18
	{fnum::ad_golem_walk19, 69, fnum::ad_golem_walk20, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk19
	{fnum::ad_golem_walk20, 70, fnum::ad_golem_walk21, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk20
	{fnum::ad_golem_walk21, 71, fnum::ad_golem_walk22, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk21
	{fnum::ad_golem_walk22, 72, fnum::ad_golem_walk23, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk22
	{fnum::ad_golem_walk23, 73, fnum::ad_golem_walk24, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk23
	{fnum::ad_golem_walk24, 74, fnum::ad_golem_walk25, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk24
	{fnum::ad_golem_walk25, 75, fnum::ad_golem_walk26, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk25
	{fnum::ad_golem_walk26, 76, fnum::ad_golem_walk27, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk26
	{fnum::ad_golem_walk27, 77, fnum::ad_golem_walk28, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk27
	{fnum::ad_golem_walk28, 78, fnum::ad_golem_walk29, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk28
	{fnum::ad_golem_walk29, 79, fnum::ad_golem_walk30, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk29
	{fnum::ad_golem_walk30, 80, fnum::ad_golem_walk31, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk30
	{fnum::ad_golem_walk31, 81, fnum::ad_golem_walk32, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk31
	{fnum::ad_golem_walk32, 82, fnum::ad_golem_walk33, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk32
	{fnum::ad_golem_walk33, 83, fnum::ad_golem_walk34, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk33
	{fnum::ad_golem_walk34, 84, fnum::ad_golem_walk1, [] (Ent) { qc::ad_golem_ai_walk (); }}, // $walk34

	// ad/ad_mon_golem.qc:142
	{fnum::ad_golem_run1, 85, fnum::ad_golem_run2, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run1
	{fnum::ad_golem_run2, 86, fnum::ad_golem_run3, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run2
	{fnum::ad_golem_run3, 87, fnum::ad_golem_run4, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run3
	{fnum::ad_golem_run4, 88, fnum::ad_golem_run5, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run4
	{fnum::ad_golem_run5, 89, fnum::ad_golem_run6, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run5
	{fnum::ad_golem_run6, 90, fnum::ad_golem_run7, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run6
	{fnum::ad_golem_run7, 91, fnum::ad_golem_run8, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run7
	{fnum::ad_golem_run8, 92, fnum::ad_golem_run9, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run8
	{fnum::ad_golem_run9, 93, fnum::ad_golem_run10, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run9
	{fnum::ad_golem_run10, 94, fnum::ad_golem_run11, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run10
	{fnum::ad_golem_run11, 95, fnum::ad_golem_run12, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run11
	{fnum::ad_golem_run12, 96, fnum::ad_golem_run13, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run12
	{fnum::ad_golem_run13, 97, fnum::ad_golem_run14, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run13
	{fnum::ad_golem_run14, 98, fnum::ad_golem_run15, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run14
	{fnum::ad_golem_run15, 99, fnum::ad_golem_run16, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run15
	{fnum::ad_golem_run16, 100, fnum::ad_golem_run17, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run16
	{fnum::ad_golem_run17, 101, fnum::ad_golem_run18, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run17
	{fnum::ad_golem_run18, 102, fnum::ad_golem_run19, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run18
	{fnum::ad_golem_run19, 103, fnum::ad_golem_run20, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run19
	{fnum::ad_golem_run20, 104, fnum::ad_golem_run21, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run20
	{fnum::ad_golem_run21, 105, fnum::ad_golem_run22, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run21
	{fnum::ad_golem_run22, 106, fnum::ad_golem_run23, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run22
	{fnum::ad_golem_run23, 107, fnum::ad_golem_run1, [] (Ent) { qc::ad_golem_ai_run (); }}, // $run23

	// ad/ad_mon_golem.qc:172
	{fnum::ad_golem_punch1, 109, fnum::ad_golem_punch2, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch1
	{fnum::ad_golem_punch2, 110, fnum::ad_golem_punch3, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch2
	{fnum::ad_golem_punch3, 111, fnum::ad_golem_punch4, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch3
	{fnum::ad_golem_punch4, 112, fnum::ad_golem_punch5, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch4
	{fnum::ad_golem_punch5, 113, fnum::ad_golem_punch6, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch5
	{fnum::ad_golem_punch6, 114, fnum::ad_golem_punch7, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch6
	{fnum::ad_golem_punch7, 115, fnum::ad_golem_punch8, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch7
	{fnum::ad_golem_punch8, 116, fnum::ad_golem_punch9, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch8
	{fnum::ad_golem_punch9, 117, fnum::ad_golem_punch10, ad_golem_punch9_act}, // $punch9
	{fnum::ad_golem_punch10, 118, fnum::ad_golem_punch11, [] (Ent self) { qc::ad_golem_mcharge (self, 4.0f); }}, // $punch10
	{fnum::ad_golem_punch11, 119, fnum::ad_golem_punch12, [] (Ent self) { QCPP_VM (); qc::ad_golem_mcharge (self, 3.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $punch11
	{fnum::ad_golem_punch12, 120, fnum::ad_golem_punch13, ad_golem_punch12_act}, // $punch12
	{fnum::ad_golem_punch13, 121, fnum::ad_golem_punch14, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $punch13
	{fnum::ad_golem_punch14, 122, fnum::ad_golem_punch15, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $punch14
	{fnum::ad_golem_punch15, 123, fnum::ad_golem_punch16, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $punch15
	{fnum::ad_golem_punch16, 124, fnum::ad_golem_punch17, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $punch16
	{fnum::ad_golem_punch17, 125, fnum::ad_golem_punch18, [] (Ent self) { qc::ad_golem_mcharge (self, 2.0f); }}, // $punch17
	{fnum::ad_golem_punch18, 126, fnum::ad_golem_punch19, [] (Ent self) { qc::ad_golem_mcharge (self, 3.0f); }}, // $punch18
	{fnum::ad_golem_punch19, 127, fnum::ad_golem_punch20, [] (Ent self) { qc::ad_golem_mcharge (self, 4.0f); }}, // $punch19
	{fnum::ad_golem_punch20, 128, fnum::ad_golem_punch21, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch20
	{fnum::ad_golem_punch21, 129, fnum::ad_golem_punch22, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch21
	{fnum::ad_golem_punch22, 130, fnum::ad_golem_punch23, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch22
	{fnum::ad_golem_punch23, 131, fnum::ad_golem_punch24, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $punch23
	{fnum::ad_golem_punch24, 132, fnum::ad_golem_run1, [] (Ent self) { QCPP_VM (); qc::ad_golem_mcharge (self, 5.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $punch24

	// ad/ad_mon_golem.qc:203
	{fnum::ad_golem_pound1, 133, fnum::ad_golem_pound2, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound1
	{fnum::ad_golem_pound2, 134, fnum::ad_golem_pound3, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound2
	{fnum::ad_golem_pound3, 135, fnum::ad_golem_pound4, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound3
	{fnum::ad_golem_pound4, 136, fnum::ad_golem_pound5, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound4
	{fnum::ad_golem_pound5, 137, fnum::ad_golem_pound6, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound5
	{fnum::ad_golem_pound6, 138, fnum::ad_golem_pound7, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound6
	{fnum::ad_golem_pound7, 139, fnum::ad_golem_pound8, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound7
	{fnum::ad_golem_pound8, 140, fnum::ad_golem_pound9, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound8
	{fnum::ad_golem_pound9, 141, fnum::ad_golem_pound10, ad_golem_pound9_act}, // $pound9
	{fnum::ad_golem_pound10, 142, fnum::ad_golem_pound11, [] (Ent self) { qc::ad_golem_mcharge (self, 4.0f); }}, // $pound10
	{fnum::ad_golem_pound11, 143, fnum::ad_golem_pound12, [] (Ent self) { QCPP_VM (); qc::ad_golem_mcharge (self, 3.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $pound11
	{fnum::ad_golem_pound12, 144, fnum::ad_golem_pound13, ad_golem_pound12_act}, // $pound12
	{fnum::ad_golem_pound13, 145, fnum::ad_golem_pound14, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $pound13
	{fnum::ad_golem_pound14, 146, fnum::ad_golem_pound15, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $pound14
	{fnum::ad_golem_pound15, 147, fnum::ad_golem_pound16, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $pound15
	{fnum::ad_golem_pound16, 148, fnum::ad_golem_pound17, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $pound16
	{fnum::ad_golem_pound17, 149, fnum::ad_golem_pound18, [] (Ent self) { qc::ad_golem_mcharge (self, 2.0f); }}, // $pound17
	{fnum::ad_golem_pound18, 150, fnum::ad_golem_pound19, [] (Ent self) { qc::ad_golem_mcharge (self, 3.0f); }}, // $pound18
	{fnum::ad_golem_pound19, 151, fnum::ad_golem_pound20, [] (Ent self) { qc::ad_golem_mcharge (self, 4.0f); }}, // $pound19
	{fnum::ad_golem_pound20, 152, fnum::ad_golem_pound21, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound20
	{fnum::ad_golem_pound21, 153, fnum::ad_golem_pound22, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound21
	{fnum::ad_golem_pound22, 154, fnum::ad_golem_pound23, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound22
	{fnum::ad_golem_pound23, 155, fnum::ad_golem_pound24, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $pound23
	{fnum::ad_golem_pound24, 156, fnum::ad_golem_run1, [] (Ent self) { QCPP_VM (); qc::ad_golem_mcharge (self, 5.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $pound24

	// ad/ad_mon_golem.qc:234
	{fnum::ad_golem_knock1, 227, fnum::ad_golem_knock2, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $knock1
	{fnum::ad_golem_knock2, 228, fnum::ad_golem_knock3, [] (Ent self) { qc::ad_golem_mcharge (self, 6.0f); }}, // $knock2
	{fnum::ad_golem_knock3, 229, fnum::ad_golem_knock4, [] (Ent self) { qc::ad_golem_mcharge (self, 7.0f); }}, // $knock3
	{fnum::ad_golem_knock4, 230, fnum::ad_golem_knock5, [] (Ent self) { qc::ad_golem_mcharge (self, 8.0f); }}, // $knock4
	{fnum::ad_golem_knock5, 231, fnum::ad_golem_knock6, [] (Ent self) { qc::ad_golem_mcharge (self, 9.0f); }}, // $knock5
	{fnum::ad_golem_knock6, 233, fnum::ad_golem_knock7, [] (Ent self) { qc::ad_golem_mcharge (self, 10.0f); }}, // $knock7
	{fnum::ad_golem_knock7, 232, fnum::ad_golem_knock8, [] (Ent self) { qc::ad_golem_mcharge (self, 9.0f); }}, // $knock6
	{fnum::ad_golem_knock8, 234, fnum::ad_golem_knock9, [] (Ent self) { qc::ad_golem_mcharge (self, 8.0f); }}, // $knock8
	{fnum::ad_golem_knock9, 235, fnum::ad_golem_knock10, [] (Ent self) { qc::ad_golem_mcharge (self, 7.0f); }}, // $knock9
	{fnum::ad_golem_knock10, 236, fnum::ad_golem_knock11, [] (Ent self) { qc::ad_golem_mcharge (self, 6.0f); }}, // $knock10
	{fnum::ad_golem_knock11, 237, fnum::ad_golem_knock12, [] (Ent self) { QCPP_VM (); qc::ad_golem_mcharge (self, 5.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $knock11
	{fnum::ad_golem_knock12, 238, fnum::ad_golem_knock13, ad_golem_knock12_act}, // $knock12
	{fnum::ad_golem_knock13, 239, fnum::ad_golem_knock14, [] (Ent self) { qc::ad_golem_mcharge (self, 4.0f); }}, // $knock13
	{fnum::ad_golem_knock14, 240, fnum::ad_golem_knock15, [] (Ent self) { qc::ad_golem_mcharge (self, 3.0f); }}, // $knock14
	{fnum::ad_golem_knock15, 241, fnum::ad_golem_knock16, [] (Ent self) { qc::ad_golem_mcharge (self, 2.0f); }}, // $knock15
	{fnum::ad_golem_knock16, 242, fnum::ad_golem_knock17, ad_golem_knock16_act}, // $knock16
	{fnum::ad_golem_knock17, 243, fnum::ad_golem_knock18, [] (Ent self) { qc::ad_golem_mcharge (self, 1.0f); }}, // $knock17
	{fnum::ad_golem_knock18, 244, fnum::ad_golem_knock19, [] (Ent self) { qc::ad_golem_mcharge (self, 2.0f); }}, // $knock18
	{fnum::ad_golem_knock19, 245, fnum::ad_golem_knock20, [] (Ent self) { qc::ad_golem_mcharge (self, 3.0f); }}, // $knock19
	{fnum::ad_golem_knock20, 246, fnum::ad_golem_knock21, [] (Ent self) { qc::ad_golem_mcharge (self, 4.0f); }}, // $knock20
	{fnum::ad_golem_knock21, 247, fnum::ad_golem_knock22, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $knock21
	{fnum::ad_golem_knock22, 248, fnum::ad_golem_knock23, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $knock22
	{fnum::ad_golem_knock23, 249, fnum::ad_golem_knock24, [] (Ent self) { qc::ad_golem_mcharge (self, 5.0f); }}, // $knock23
	{fnum::ad_golem_knock24, 250, fnum::ad_golem_run1, ad_golem_knock24_act}, // $knock24

	// ad/ad_mon_golem.qc:286
	{fnum::ad_golem_stomp1, 203, fnum::ad_golem_stomp2, ad_golem_stomp1_act}, // $stomp1
	{fnum::ad_golem_stomp2, 204, fnum::ad_golem_stomp3, ad_golem_stomp2_act}, // $stomp2
	{fnum::ad_golem_stomp3, 205, fnum::ad_golem_stomp4, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp3
	{fnum::ad_golem_stomp4, 206, fnum::ad_golem_stomp5, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp4
	{fnum::ad_golem_stomp5, 207, fnum::ad_golem_stomp6, [] (Ent self) { qc::ad_golem_footstomp (self); qc::ad_monster_idle_sound (self); }}, // $stomp5
	{fnum::ad_golem_stomp6, 208, fnum::ad_golem_stomp7, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp6
	{fnum::ad_golem_stomp7, 209, fnum::ad_golem_stomp8, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp7
	{fnum::ad_golem_stomp8, 210, fnum::ad_golem_stomp9, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp8
	{fnum::ad_golem_stomp9, 211, fnum::ad_golem_stomp10, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp9
	{fnum::ad_golem_stomp10, 212, fnum::ad_golem_stomp11, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp10
	{fnum::ad_golem_stomp11, 213, fnum::ad_golem_stomp12, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp11
	{fnum::ad_golem_stomp12, 214, fnum::ad_golem_stomp13, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp12
	{fnum::ad_golem_stomp13, 215, fnum::ad_golem_stomp14, ad_golem_stomp13_act}, // $stomp13
	{fnum::ad_golem_stomp14, 216, fnum::ad_golem_stomp15, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp14
	{fnum::ad_golem_stomp15, 217, fnum::ad_golem_stomp16, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp15
	{fnum::ad_golem_stomp16, 218, fnum::ad_golem_stomp17, [] (Ent self) { qc::ad_golem_footstomp (self); qc::ad_monster_idle_sound (self); }}, // $stomp16
	{fnum::ad_golem_stomp17, 219, fnum::ad_golem_stomp18, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp17
	{fnum::ad_golem_stomp18, 220, fnum::ad_golem_stomp19, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp18
	{fnum::ad_golem_stomp19, 221, fnum::ad_golem_stomp20, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp19
	{fnum::ad_golem_stomp20, 222, fnum::ad_golem_stomp21, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp20
	{fnum::ad_golem_stomp21, 223, fnum::ad_golem_stomp22, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp21
	{fnum::ad_golem_stomp22, 224, fnum::ad_golem_stomp23, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp22
	{fnum::ad_golem_stomp23, 225, fnum::ad_golem_stomp24, [] (Ent self) { qc::ad_golem_footstomp (self); }}, // $stomp23
	{fnum::ad_golem_stomp24, 226, fnum::ad_golem_run1, ad_golem_stomp24_act}, // $stomp24

	// ad/ad_mon_golem.qc:384
	{fnum::ad_golem_magic1, 179, fnum::ad_golem_magic2, ad_golem_magic1_act}, // $magic1
	{fnum::ad_golem_magic2, 180, fnum::ad_golem_magic3, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic2
	{fnum::ad_golem_magic3, 181, fnum::ad_golem_magic4, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_ai_face (self); }}, // $magic3
	{fnum::ad_golem_magic4, 182, fnum::ad_golem_magic5, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic4
	{fnum::ad_golem_magic5, 183, fnum::ad_golem_magic6, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_ai_face (self); }}, // $magic5
	{fnum::ad_golem_magic6, 184, fnum::ad_golem_magic7, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic6
	{fnum::ad_golem_magic7, 185, fnum::ad_golem_magic8, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_ai_face (self); }}, // $magic7
	{fnum::ad_golem_magic8, 186, fnum::ad_golem_magic9, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic8
	{fnum::ad_golem_magic9, 187, fnum::ad_golem_magic10, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_ai_face (self); }}, // $magic9
	{fnum::ad_golem_magic10, 188, fnum::ad_golem_magic11, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic10
	{fnum::ad_golem_magic11, 189, fnum::ad_golem_magic12, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_ai_face (self); }}, // $magic11
	{fnum::ad_golem_magic12, 190, fnum::ad_golem_magic13, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic12
	{fnum::ad_golem_magic13, 191, fnum::ad_golem_magic14, ad_golem_magic13_act}, // $magic13
	{fnum::ad_golem_magic14, 192, fnum::ad_golem_magic15, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic14
	{fnum::ad_golem_magic15, 193, fnum::ad_golem_magic16, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_golem_rockstorm (self); }}, // $magic15
	{fnum::ad_golem_magic16, 194, fnum::ad_golem_magic17, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic16
	{fnum::ad_golem_magic17, 195, fnum::ad_golem_magic18, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_golem_rockstorm (self); }}, // $magic17
	{fnum::ad_golem_magic18, 196, fnum::ad_golem_magic19, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic18
	{fnum::ad_golem_magic19, 197, fnum::ad_golem_magic20, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_golem_rockstorm (self); }}, // $magic19
	{fnum::ad_golem_magic20, 198, fnum::ad_golem_magic21, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic20
	{fnum::ad_golem_magic21, 199, fnum::ad_golem_magic22, [] (Ent self) { qc::ad_golem_magtime (self); qc::ad_golem_rockstorm (self); }}, // $magic21
	{fnum::ad_golem_magic22, 200, fnum::ad_golem_magic23, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic22
	{fnum::ad_golem_magic23, 201, fnum::ad_golem_magic24, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic23
	{fnum::ad_golem_magic24, 202, fnum::ad_golem_run1, [] (Ent self) { qc::ad_golem_magtime (self); }}, // $magic24

	// ad/ad_mon_golem.qc:418
	{fnum::ad_golem_painA1, 42, fnum::ad_golem_painA2}, // $birth8
	{fnum::ad_golem_painA2, 44, fnum::ad_golem_painA3}, // $birth10
	{fnum::ad_golem_painA3, 46, fnum::ad_golem_painA4}, // $birth12
	{fnum::ad_golem_painA4, 48, fnum::ad_golem_painA5}, // $birth14
	{fnum::ad_golem_painA5, 50, fnum::ad_golem_run1}, // $birth16

	// ad/ad_mon_golem.qc:425
	{fnum::ad_golem_painB1, 42, fnum::ad_golem_painB2}, // $birth8
	{fnum::ad_golem_painB2, 43, fnum::ad_golem_painB3}, // $birth9
	{fnum::ad_golem_painB3, 44, fnum::ad_golem_painB4}, // $birth10
	{fnum::ad_golem_painB4, 45, fnum::ad_golem_painB5}, // $birth11
	{fnum::ad_golem_painB5, 46, fnum::ad_golem_painB6}, // $birth12
	{fnum::ad_golem_painB6, 47, fnum::ad_golem_painB7}, // $birth13
	{fnum::ad_golem_painB7, 48, fnum::ad_golem_painB8}, // $birth14
	{fnum::ad_golem_painB8, 49, fnum::ad_golem_painB9}, // $birth15
	{fnum::ad_golem_painB9, 50, fnum::ad_golem_run1}, // $birth16

	// ad/ad_mon_golem.qc:459
	{fnum::ad_golem_death1, 157, fnum::ad_golem_death2}, // $death1
	{fnum::ad_golem_death2, 158, fnum::ad_golem_death3}, // $death2
	{fnum::ad_golem_death3, 159, fnum::ad_golem_death4, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); self.set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_golem_death4, 160, fnum::ad_golem_death5, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $death4
	{fnum::ad_golem_death5, 161, fnum::ad_golem_death6, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $death5
	{fnum::ad_golem_death6, 162, fnum::ad_golem_death7, [] (Ent self) { qc::ad_ai_forward (self, 6.0f); }}, // $death6
	{fnum::ad_golem_death7, 163, fnum::ad_golem_death8, [] (Ent self) { QCPP_VM (); qc::ad_ai_forward (self, 8.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $death7
	{fnum::ad_golem_death8, 164, fnum::ad_golem_death9, [] (Ent self) { qc::ad_ai_forward (self, 6.0f); }}, // $death8
	{fnum::ad_golem_death9, 165, fnum::ad_golem_death10}, // $death9
	{fnum::ad_golem_death10, 166, fnum::ad_golem_death11}, // $death10
	{fnum::ad_golem_death11, 167, fnum::ad_golem_death12}, // $death11
	{fnum::ad_golem_death12, 168, fnum::ad_golem_death13}, // $death12
	{fnum::ad_golem_death13, 169, fnum::ad_golem_death14}, // $death13
	{fnum::ad_golem_death14, 170, fnum::ad_golem_death15}, // $death14
	{fnum::ad_golem_death15, 171, fnum::ad_golem_death16, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death15
	{fnum::ad_golem_death16, 172, fnum::ad_golem_death17, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death16
	{fnum::ad_golem_death17, 173, fnum::ad_golem_death18, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death17
	{fnum::ad_golem_death18, 174, fnum::ad_golem_death19, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death18
	{fnum::ad_golem_death19, 175, fnum::ad_golem_death20, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death19
	{fnum::ad_golem_death20, 176, fnum::ad_golem_death21, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death20
	{fnum::ad_golem_death21, 177, fnum::ad_golem_death22, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); qc::ad_monster_death_postcheck (self); }}, // $death21
	{fnum::ad_golem_death22, 178, fnum::ad_golem_death22, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death22

	// ad/ad_mon_golem.qc:532
	{fnum::ad_golem_wake1, 35, fnum::ad_golem_wake2, ad_golem_wake1_act}, // $birth1
	{fnum::ad_golem_wake2, 36, fnum::ad_golem_wake3, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 2.0f); }}, // $birth2
	{fnum::ad_golem_wake3, 37, fnum::ad_golem_wake4, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 3.0f); }}, // $birth3
	{fnum::ad_golem_wake4, 38, fnum::ad_golem_wake5, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 4.0f); }}, // $birth4
	{fnum::ad_golem_wake5, 39, fnum::ad_golem_wake6, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 3.0f); }}, // $birth5
	{fnum::ad_golem_wake6, 40, fnum::ad_golem_wake7, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 3.0f); }}, // $birth6
	{fnum::ad_golem_wake7, 41, fnum::ad_golem_wake8, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 1.0f); }}, // $birth7
	{fnum::ad_golem_wake8, 42, fnum::ad_golem_wake9, [] (Ent self) { QCPP_VM (); qc::ad_golem_birth (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $birth8
	{fnum::ad_golem_wake9, 43, fnum::ad_golem_wake10, [] (Ent self) { qc::ad_golem_birth (self); }}, // $birth9
	{fnum::ad_golem_wake10, 44, fnum::ad_golem_wake11, [] (Ent self) { qc::ad_golem_birth (self); }}, // $birth10
	{fnum::ad_golem_wake11, 45, fnum::ad_golem_wake12, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_monster_idle_sound (self); }}, // $birth11
	{fnum::ad_golem_wake12, 46, fnum::ad_golem_wake13, [] (Ent self) { qc::ad_golem_birth (self); }}, // $birth12
	{fnum::ad_golem_wake13, 47, fnum::ad_golem_wake14, [] (Ent self) { qc::ad_golem_birth (self); }}, // $birth13
	{fnum::ad_golem_wake14, 48, fnum::ad_golem_wake15, [] (Ent self) { qc::ad_golem_birth (self); }}, // $birth14
	{fnum::ad_golem_wake15, 49, fnum::ad_golem_wake16, [] (Ent self) { qc::ad_golem_birth (self); }}, // $birth15
	{fnum::ad_golem_wake16, 50, fnum::ad_golem_tranB1, [] (Ent self) { qc::ad_golem_birth (self); }}, // $birth16

	// ad/ad_mon_golem.qc:550
	{fnum::ad_golem_tranB1, 22, fnum::ad_golem_tranB2, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB1
	{fnum::ad_golem_tranB2, 23, fnum::ad_golem_tranB3, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB2
	{fnum::ad_golem_tranB3, 24, fnum::ad_golem_tranB4, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); qc::ad_monster_idle_sound (self); }}, // $tranB3
	{fnum::ad_golem_tranB4, 25, fnum::ad_golem_tranB5, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB4
	{fnum::ad_golem_tranB5, 26, fnum::ad_golem_tranB6, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB5
	{fnum::ad_golem_tranB6, 27, fnum::ad_golem_tranB7, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB6
	{fnum::ad_golem_tranB7, 28, fnum::ad_golem_tranB8, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); qc::ad_monster_idle_sound (self); }}, // $tranB7
	{fnum::ad_golem_tranB8, 29, fnum::ad_golem_tranB9, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB8
	{fnum::ad_golem_tranB9, 30, fnum::ad_golem_tranB10, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB9
	{fnum::ad_golem_tranB10, 31, fnum::ad_golem_tranB11, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB10
	{fnum::ad_golem_tranB11, 32, fnum::ad_golem_tranB12, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB11
	{fnum::ad_golem_tranB12, 33, fnum::ad_golem_tranB13, [] (Ent self) { qc::ad_golem_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB12
	{fnum::ad_golem_tranB13, 34, fnum::ad_golem_run14, [] (Ent self) { QCPP_VM (); qc::ad_golem_wakefinished (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $tranB13
};
// clang-format on
extern const game::FrameTable ad_mon_golem_frames {frames_ad_mon_golem, (int)Q_COUNTOF (frames_ad_mon_golem)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_golem_ai_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_ai_walk ();
	QCPP_DONEG ();
}
void ad_golem_ai_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_ai_run ();
	QCPP_DONEG ();
}
void ad_golem_mcharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_mcharge (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_golem_footstomp ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_footstomp (game::self ());
	QCPP_DONEG ();
}
void ad_golem_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_melee (game::self ());
	QCPP_DONEG ();
}
void ad_golem_rockstorm ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_rockstorm (game::self ());
	QCPP_DONEG ();
}
void ad_golem_magtime ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_magtime (game::self ());
	QCPP_DONEG ();
}
void ad_golem_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_golem_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_die ();
	QCPP_DONEG ();
}
void ad_golem_birth ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_birth (game::self ());
	QCPP_DONEG ();
}
void ad_golem_wakefinished ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_wakefinished (game::self ());
	QCPP_DONEG ();
}
void ad_golem_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_golem_statue ()
{
	float* const qg = qcvm->globals;
	qc::ad_golem_statue (game::self ());
	QCPP_DONEG ();
}
void ad_monster_golem ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_golem ();
	QCPP_DONEG ();
}
} // namespace qct
