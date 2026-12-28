// ad_mon_zombiek.cpp -- the game code of QuakeC's ad/ad_mon_zombiek.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_zombiek.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_zombiek.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int lefty = 471;
constexpr int nextthink = 46;
constexpr int origin_z = 12;
constexpr int health = 48;
constexpr int angles_y = 20;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_zombiek_standB1 = 17805;
constexpr int ad_zombiek_standB2 = 17806;
constexpr int ad_zombiek_standB3 = 17807;
constexpr int ad_zombiek_standB4 = 17808;
constexpr int ad_zombiek_standB5 = 17809;
constexpr int ad_zombiek_standB6 = 17810;
constexpr int ad_zombiek_standB7 = 17811;
constexpr int ad_zombiek_standB8 = 17812;
constexpr int ad_zombiek_standB9 = 17813;
constexpr int ad_zombiek_standB10 = 17814;
constexpr int ad_zombiek_standB11 = 17815;
constexpr int ad_zombiek_standB12 = 17816;
constexpr int ad_zombiek_standB13 = 17817;
constexpr int ad_zombiek_standB14 = 17818;
constexpr int ad_zombiek_standB15 = 17819;
constexpr int ad_zombiek_standB16 = 17820;
constexpr int ad_zombiek_standB17 = 17821;
constexpr int ad_zombiek_standB18 = 17822;
constexpr int ad_zombiek_standB19 = 17823;
constexpr int ad_zombiek_standB20 = 17824;
constexpr int ad_zombiek_standC1 = 17825;
constexpr int ad_zombiek_standC2 = 17826;
constexpr int ad_zombiek_standC3 = 17827;
constexpr int ad_zombiek_standC4 = 17828;
constexpr int ad_zombiek_standC5 = 17829;
constexpr int ad_zombiek_standC6 = 17830;
constexpr int ad_zombiek_standC7 = 17831;
constexpr int ad_zombiek_standC8 = 17832;
constexpr int ad_zombiek_standC9 = 17833;
constexpr int ad_zombiek_standC10 = 17834;
constexpr int ad_zombiek_standC11 = 17835;
constexpr int ad_zombiek_standC12 = 17836;
constexpr int ad_zombiek_standC13 = 17837;
constexpr int ad_zombiek_standC14 = 17838;
constexpr int ad_zombiek_standC15 = 17839;
constexpr int ad_zombiek_standD1 = 17840;
constexpr int ad_zombiek_standD2 = 17841;
constexpr int ad_zombiek_standD3 = 17842;
constexpr int ad_zombiek_standD4 = 17843;
constexpr int ad_zombiek_standD5 = 17844;
constexpr int ad_zombiek_standD6 = 17845;
constexpr int ad_zombiek_standD7 = 17846;
constexpr int ad_zombiek_standD8 = 17847;
constexpr int ad_zombiek_standD9 = 17848;
constexpr int ad_zombiek_standD10 = 17849;
constexpr int ad_zombiek_standD11 = 17850;
constexpr int ad_zombiek_standD12 = 17851;
constexpr int ad_zombiek_standD13 = 17852;
constexpr int ad_zombiek_standD14 = 17853;
constexpr int ad_zombiek_standD15 = 17854;
constexpr int ad_zombiek_standE1 = 17855;
constexpr int ad_zombiek_standE2 = 17856;
constexpr int ad_zombiek_standE3 = 17857;
constexpr int ad_zombiek_standE4 = 17858;
constexpr int ad_zombiek_standE5 = 17859;
constexpr int ad_zombiek_standE6 = 17860;
constexpr int ad_zombiek_standE7 = 17861;
constexpr int ad_zombiek_standE8 = 17862;
constexpr int ad_zombiek_standE9 = 17863;
constexpr int ad_zombiek_standE10 = 17864;
constexpr int ad_zombiek_standE11 = 17865;
constexpr int ad_zombiek_standE12 = 17866;
constexpr int ad_zombiek_standE13 = 17867;
constexpr int ad_zombiek_standE14 = 17868;
constexpr int ad_zombiek_standE15 = 17869;
constexpr int ad_zombiek_standE16 = 17870;
constexpr int ad_zombiek_standE17 = 17871;
constexpr int ad_zombiek_standE18 = 17872;
constexpr int ad_zombiek_standE19 = 17873;
constexpr int ad_zombiek_standE20 = 17874;
constexpr int ad_zombiek_standE21 = 17875;
constexpr int ad_zombiek_standE22 = 17876;
constexpr int ad_zombiek_standE23 = 17877;
constexpr int ad_zombiek_standE24 = 17878;
constexpr int ad_zombiek_standE25 = 17879;
constexpr int ad_zombiek_standE26 = 17880;
constexpr int ad_zombiek_standE27 = 17881;
constexpr int ad_zombiek_standE28 = 17882;
constexpr int ad_zombiek_standE29 = 17883;
constexpr int ad_zombiek_standE30 = 17884;
constexpr int ad_zombiek_stand1 = 17885;
constexpr int ad_zombiek_stand2 = 17886;
constexpr int ad_zombiek_stand3 = 17887;
constexpr int ad_zombiek_stand4 = 17888;
constexpr int ad_zombiek_stand5 = 17889;
constexpr int ad_zombiek_stand6 = 17890;
constexpr int ad_zombiek_stand7 = 17891;
constexpr int ad_zombiek_stand8 = 17892;
constexpr int ad_zombiek_stand9 = 17893;
constexpr int ad_zombiek_stand10 = 17894;
constexpr int ad_zombiek_stand11 = 17895;
constexpr int ad_zombiek_stand12 = 17896;
constexpr int ad_zombiek_stand13 = 17897;
constexpr int ad_zombiek_stand14 = 17898;
constexpr int ad_zombiek_stand15 = 17899;
constexpr int ad_zombiek_walk1 = 17900;
constexpr int ad_zombiek_walk2 = 17901;
constexpr int ad_zombiek_walk3 = 17902;
constexpr int ad_zombiek_walk4 = 17903;
constexpr int ad_zombiek_walk5 = 17904;
constexpr int ad_zombiek_walk6 = 17905;
constexpr int ad_zombiek_walk7 = 17906;
constexpr int ad_zombiek_walk8 = 17907;
constexpr int ad_zombiek_walk9 = 17908;
constexpr int ad_zombiek_walk10 = 17909;
constexpr int ad_zombiek_walk11 = 17910;
constexpr int ad_zombiek_walk12 = 17911;
constexpr int ad_zombiek_walk13 = 17912;
constexpr int ad_zombiek_walk14 = 17913;
constexpr int ad_zombiek_run1 = 17914;
constexpr int ad_zombiek_run2 = 17915;
constexpr int ad_zombiek_run3 = 17916;
constexpr int ad_zombiek_run4 = 17917;
constexpr int ad_zombiek_run5 = 17918;
constexpr int ad_zombiek_run6 = 17919;
constexpr int ad_zombiek_run7 = 17920;
constexpr int ad_zombiek_run8 = 17921;
constexpr int ad_zombiek_run9 = 17922;
constexpr int ad_zombiek_run10 = 17923;
constexpr int ad_zombiek_run11 = 17924;
constexpr int ad_zombiek_attb1 = 17925;
constexpr int ad_zombiek_attb6 = 17926;
constexpr int ad_zombiek_attb8 = 17927;
constexpr int ad_zombiek_attb9 = 17928;
constexpr int ad_zombiek_attb10 = 17929;
constexpr int ad_zombiek_attb11 = 17930;
constexpr int ad_zombiek_attb12 = 17931;
constexpr int ad_zombiek_attb13 = 17932;
constexpr int ad_zombiek_attb14 = 17933;
constexpr int ad_zombiek_attb15 = 17934;
constexpr int ad_zombiek_attb16 = 17935;
constexpr int ad_zombiek_attb17 = 17936;
constexpr int ad_zombiek_attc1 = 17937;
constexpr int ad_zombiek_attc4 = 17938;
constexpr int ad_zombiek_attc5 = 17939;
constexpr int ad_zombiek_attc6 = 17940;
constexpr int ad_zombiek_attc7 = 17941;
constexpr int ad_zombiek_attc8 = 17942;
constexpr int ad_zombiek_attc9 = 17943;
constexpr int ad_zombiek_attc10 = 17944;
constexpr int ad_zombiek_attc11 = 17945;
constexpr int ad_zombiek_attc12 = 17946;
constexpr int ad_zombiek_attc13 = 17947;
constexpr int ad_zombiek_attc14 = 17948;
constexpr int ad_zombiek_melee = 17949;
constexpr int ad_zombiek_JumpTouch = 17950;
constexpr int ad_zombiek_jump1 = 17951;
constexpr int ad_zombiek_jump2 = 17952;
constexpr int ad_zombiek_jump3 = 17953;
constexpr int ad_zombiek_jump4 = 17954;
constexpr int ad_zombiek_jump5 = 17955;
constexpr int ad_zombiek_jump6 = 17956;
constexpr int ad_zombiek_jump7 = 17957;
constexpr int ad_zombiek_jump8 = 17958;
constexpr int ad_zombiek_jump9 = 17959;
constexpr int ad_zombiek_jump10 = 17960;
constexpr int ad_zombiek_jump11 = 17961;
constexpr int ad_zombiek_jump12 = 17962;
constexpr int ad_zombiek_jump13 = 17963;
constexpr int ad_zombiek_jump14 = 17964;
constexpr int ad_zombiek_jump15 = 17965;
constexpr int ad_zombiek_jump16 = 17966;
constexpr int ad_zombiek_jump18 = 17967;
constexpr int ad_zombiek_paina1 = 17968;
constexpr int ad_zombiek_paina2 = 17969;
constexpr int ad_zombiek_paina3 = 17970;
constexpr int ad_zombiek_paina4 = 17971;
constexpr int ad_zombiek_paina5 = 17972;
constexpr int ad_zombiek_paina6 = 17973;
constexpr int ad_zombiek_paina7 = 17974;
constexpr int ad_zombiek_paina8 = 17975;
constexpr int ad_zombiek_paina9 = 17976;
constexpr int ad_zombiek_paina10 = 17977;
constexpr int ad_zombiek_paina11 = 17978;
constexpr int ad_zombiek_paina12 = 17979;
constexpr int ad_zombiek_painb1 = 17980;
constexpr int ad_zombiek_painb2 = 17981;
constexpr int ad_zombiek_painb3 = 17982;
constexpr int ad_zombiek_painb4 = 17983;
constexpr int ad_zombiek_painb5 = 17984;
constexpr int ad_zombiek_painb6 = 17985;
constexpr int ad_zombiek_painb7 = 17986;
constexpr int ad_zombiek_painb8 = 17987;
constexpr int ad_zombiek_painb9 = 17988;
constexpr int ad_zombiek_painb10 = 17989;
constexpr int ad_zombiek_painb11 = 17990;
constexpr int ad_zombiek_painb12 = 17991;
constexpr int ad_zombiek_painb13 = 17992;
constexpr int ad_zombiek_painb14 = 17993;
constexpr int ad_zombiek_painb15 = 17994;
constexpr int ad_zombiek_painb16 = 17995;
constexpr int ad_zombiek_painb17 = 17996;
constexpr int ad_zombiek_painb18 = 17997;
constexpr int ad_zombiek_painb19 = 17998;
constexpr int ad_zombiek_painb20 = 17999;
constexpr int ad_zombiek_painb21 = 18000;
constexpr int ad_zombiek_painb22 = 18001;
constexpr int ad_zombiek_painb23 = 18002;
constexpr int ad_zombiek_painb24 = 18003;
constexpr int ad_zombiek_painb25 = 18004;
constexpr int ad_zombiek_painc1 = 18005;
constexpr int ad_zombiek_painc2 = 18006;
constexpr int ad_zombiek_painc3 = 18007;
constexpr int ad_zombiek_painc4 = 18008;
constexpr int ad_zombiek_painc5 = 18009;
constexpr int ad_zombiek_painc6 = 18010;
constexpr int ad_zombiek_painc7 = 18011;
constexpr int ad_zombiek_painc8 = 18012;
constexpr int ad_zombiek_painc9 = 18013;
constexpr int ad_zombiek_painc10 = 18014;
constexpr int ad_zombiek_painc11 = 18015;
constexpr int ad_zombiek_painc12 = 18016;
constexpr int ad_zombiek_painc13 = 18017;
constexpr int ad_zombiek_painc14 = 18018;
constexpr int ad_zombiek_painc15 = 18019;
constexpr int ad_zombiek_painc16 = 18020;
constexpr int ad_zombiek_painc17 = 18021;
constexpr int ad_zombiek_painc18 = 18022;
constexpr int ad_zombiek_painc19 = 18023;
constexpr int ad_zombiek_painc20 = 18024;
constexpr int ad_zombiek_painc21 = 18025;
constexpr int ad_zombiek_paind1 = 18026;
constexpr int ad_zombiek_paind2 = 18027;
constexpr int ad_zombiek_paind3 = 18028;
constexpr int ad_zombiek_paind4 = 18029;
constexpr int ad_zombiek_paind5 = 18030;
constexpr int ad_zombiek_paind6 = 18031;
constexpr int ad_zombiek_paind7 = 18032;
constexpr int ad_zombiek_paind8 = 18033;
constexpr int ad_zombiek_paind9 = 18034;
constexpr int ad_zombiek_paind10 = 18035;
constexpr int ad_zombiek_paind11 = 18036;
constexpr int ad_zombiek_paind12 = 18037;
constexpr int ad_zombiek_paind13 = 18038;
constexpr int ad_zombiek_paind14 = 18039;
constexpr int ad_zombiek_paind15 = 18040;
constexpr int ad_zombiek_paind16 = 18041;
constexpr int ad_zombiek_paind17 = 18042;
constexpr int ad_zombiek_paind18 = 18043;
constexpr int ad_zombiek_paind19 = 18044;
constexpr int ad_zombiek_paind20 = 18045;
constexpr int ad_zombiek_paind21 = 18046;
constexpr int ad_zombiek_paind22 = 18047;
constexpr int ad_zombiek_paind23 = 18048;
constexpr int ad_zombiek_painw10 = 18049;
constexpr int ad_zombiek_painw11 = 18050;
constexpr int ad_zombiek_painw12 = 18051;
constexpr int ad_zombiek_painw13 = 18052;
constexpr int ad_zombiek_painw14 = 18053;
constexpr int ad_zombiek_painw15 = 18054;
constexpr int ad_zombiek_painw16 = 18055;
constexpr int ad_zombiek_painw17 = 18056;
constexpr int ad_zombiek_painw18 = 18057;
constexpr int ad_zombiek_painw19 = 18058;
constexpr int ad_zombiek_painw20 = 18059;
constexpr int ad_zombiek_painw21 = 18060;
constexpr int ad_zombiek_paine1 = 18061;
constexpr int ad_zombiek_paine2 = 18062;
constexpr int ad_zombiek_paine3 = 18063;
constexpr int ad_zombiek_paine4 = 18064;
constexpr int ad_zombiek_paine5 = 18065;
constexpr int ad_zombiek_paine6 = 18066;
constexpr int ad_zombiek_paine7 = 18067;
constexpr int ad_zombiek_paine8 = 18068;
constexpr int ad_zombiek_paine9 = 18069;
constexpr int ad_zombiek_paine10 = 18070;
constexpr int ad_zombiek_paine11 = 18071;
constexpr int ad_zombiek_paine12 = 18072;
constexpr int ad_zombiek_paine13 = 18073;
constexpr int ad_zombiek_paine14 = 18074;
constexpr int ad_zombiek_paine15 = 18075;
constexpr int ad_zombiek_paine16 = 18076;
constexpr int ad_zombiek_paine17 = 18077;
constexpr int ad_zombiek_paine18 = 18078;
constexpr int ad_zombiek_paine19 = 18079;
constexpr int ad_zombiek_paine20 = 18080;
constexpr int ad_zombiek_paine21 = 18081;
constexpr int ad_zombiek_paine22 = 18082;
constexpr int ad_zombiek_paine23 = 18083;
constexpr int ad_zombiek_paine24 = 18084;
constexpr int ad_zombiek_paine25 = 18085;
constexpr int ad_zombiek_paine26 = 18086;
constexpr int ad_zombiek_paine27 = 18087;
constexpr int ad_zombiek_paine28 = 18088;
constexpr int ad_zombiek_paine29 = 18089;
constexpr int ad_zombiek_paine30 = 18090;
constexpr int ad_zombiek_paine31 = 18091;
constexpr int ad_zombiek_pain = 18092;
constexpr int ad_zombiek_wakeup = 18093;
constexpr int ad_zombiek_onground = 18094;
constexpr int ad_zombiek_knockdown = 18095;
constexpr int ad_zombiek_sound = 18096;
constexpr int ad_zombiek_die = 18097;
constexpr int ad_monster_zombiek = 18098;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_h_zombiek_mdl {58021}; // "progs/h_zombiek.mdl"
constexpr game::StrImm progs_mon_zombiek_mdl {69696}; // "progs/mon_zombiek.mdl"
constexpr game::StrImm progs_w_zombiesword_mdl {69697}; // "progs/w_zombiesword.mdl"
constexpr game::StrImm was_cornered_by_a_zombie_knight {69699}; // " was cornered by a Zombie Knight\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_zk_sight_wav {69698}; // "zombie/zk_sight.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_zombiek.qc:180
static void ad_zombiek_stand15_act (Ent)
{
	QCPP_VM ();
	// void() ad_zombiek_stand15 =[ $stand15,  ad_zombiek_stand1 ] {
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		game::self ().set (&qfields::lefty, E (G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			QCPP_LOOP ();
			if (!(E (G->self)->lefty == E (G->self)->lip))
				break;
			F (OFS_RETURN) = qbi::rint (qbi::random () * 4.0f);
			game::self ().set (&qfields::lefty, F (OFS_RETURN));
		}
		// self.lip = self.lefty;
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		// if (self.lip < 1) self.think = ad_zombiek_standB1;    // Pick brains!
		if (E (G->self)->lip < 1.0f)
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standB1);
			// else if (self.lip < 2) self.think = ad_zombiek_standE1; // Look BOTH
		}
		else if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standE1);
			// else if (self.lip < 3) self.think = ad_zombiek_standC1; // Look LEFT
		}
		else if (E (G->self)->lip < 3.0f)
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standC1);
			// else self.think = ad_zombiek_standD1;          // Look RIGHT
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_zombiek_standD1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_zombiek.qc:198
static void ad_zombiek_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_zombiek_walk1 =[ $walk1,  ad_zombiek_walk2 ] {
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_walk(1);};
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_zombiek.qc:215
static void ad_zombiek_run1_act (Ent)
{
	QCPP_VM ();
	// void() ad_zombiek_run1  =[ $run1,  ad_zombiek_run2 ] {
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_run(12);};
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_run (12.0f);
}

// ad/ad_mon_zombiek.qc:226
static void ad_zombiek_run11_act (Ent)
{
	QCPP_VM ();
	// void() ad_zombiek_run11 =[ $run11,  ad_zombiek_run1 ] {ad_ai_run(11);
	qc::ad_ai_run (11.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy clubfoot
	game::self ().set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Normal zombie foot
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// };
}

// ad/ad_mon_zombiek.qc:266
void ad_zombiek_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_melee);
	int t0;
	glm::vec3 ad_before;
	// ad_ai_face ();  // Turn towards enemy target
	qc::ad_ai_face (self);
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = self->origin;
	// ad_walkmove (self.ideal_yaw, 20);
	qc::ad_walkmove (self, self->ideal_yaw, 20.0f);
	// VR_MeleeSpace_Step(ad_before);
	qc::VR_MeleeSpace_Step (self, ad_before);
	// if (random() < 0.5) ad_zombiek_attb1(); // Stationary over arm swing
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		game::playFrame (G->ad_zombiek_attb1, self);
		// };
		return;
	}
	// else ad_zombiek_attc1();     // Stationary sideways swing
	game::playFrame (G->ad_zombiek_attc1, self);
	// };
}

// ad/ad_mon_zombiek.qc:283
void ad_zombiek_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if ( ad_CanDamage(other, self) ) {
	t0 = qc::ad_CanDamage (G->other, G->self) != 0.0f;
	if (QI (t0))
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 10.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_zombiek.qc:318
static void ad_zombiek_jump1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombiek_jump1 =[ $atta1,  ad_zombiek_jump2 ] {ad_ai_charge(12);
	qc::ad_ai_charge (self, 12.0f);
	// self.jump_flag = time + ad_MONAI_JUMPZOMBTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_zombiek_sound(3); // Moan about jumping forward
	qc::ad_zombiek_sound (self, 3.0f);
	// };
}

// ad/ad_mon_zombiek.qc:323
static void ad_zombiek_jump3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombiek_jump3 =[ $atta3,  ad_zombiek_jump4 ] {
	float t0;
	int t1;
	glm::vec3 v0;
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPZOMBTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_zombiek_JumpTouch;
	self.set (&qfields::touch, G->ad_zombiek_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*(self.ad_jumpdist_x + random()*50)) + ('0 0 1'*self.ad_jumpdist_z);
	t0 = self->ad_jumpdist.x;
	t1 = QI (qbi::random () * 50.0f);
	v0 = G->v_forward * (t0 + QF (t1));
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF (self, fld::origin_z, 590210, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_zombiek.qc:339
static void ad_zombiek_jump8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombiek_jump8 =[ $atta8,  ad_zombiek_jump9 ] {ad_ai_face();
	float t0, t1;
	qc::ad_ai_face (self);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// if (!checkbottom(self)) {
		t0 = bi::checkbottom (self);
		if (!QI (t0))
		{
			// self.ideal_yaw = random() * 360;  //random jump angle
			t0 = qbi::random () * 360.0f;
			self.set (&qfields::ideal_yaw, t0);
			// self.think = ad_zombiek_jump3;
			self.set (&qfields::think, G->ad_zombiek_jump3);
		}
		// self.oldorigin = self.origin;
	}
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_zombiek.qc:355
static void ad_zombiek_jump12_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombiek_jump12=[ $atta12, ad_zombiek_jump13] {
	float t0;
	// if (random() < 0.5) self.think = ad_zombiek_jump15;}; // quick recovery
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::think, G->ad_zombiek_jump15);
	}
}

// ad/ad_mon_zombiek.qc:432
static void ad_zombiek_paind1_act (Ent self)
{
	// void() ad_zombiek_paind1 =[ $paind1,  ad_zombiek_paind2 ] {
	// self.ad_inpain = 2;
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombiek_sound(4);
	qc::ad_zombiek_sound (self, 4.0f);
	// ad_ai_painforward(8);
	qc::ad_ai_painforward (self, 8.0f);
	// };
}

// ad/ad_mon_zombiek.qc:474
static void ad_zombiek_painw21_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombiek_painw21 =[ $painc21,  ad_zombiek_run1 ] {
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets (self);
	}
	// };
}

// ad/ad_mon_zombiek.qc:483
static void ad_zombiek_paine1_act (Ent self)
{
	// void() ad_zombiek_paine1 =[ $paine1,  ad_zombiek_paine2 ] {
	// self.ad_inpain = 2;
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombiek_sound(4);
	qc::ad_zombiek_sound (self, 4.0f);
	// ad_ai_pain(8);
	qc::ad_ai_pain (self, 8.0f);
	// };
}

// ad/ad_mon_zombiek.qc:509
static void ad_zombiek_paine19_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombiek_paine19 =[ $paine19,  ad_zombiek_paine20 ] {
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy clubfoot
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Normal zombie foot
	self.set (&qfields::ad_steptype, G->TRUE_);
	// };
}

// ad/ad_mon_zombiek.qc:525
static void ad_zombiek_paine31_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombiek_paine31 =[ $paine31,  ad_zombiek_run1 ] {ad_ai_painforward(3);
	qc::ad_ai_painforward (self, 3.0f);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets (self);
	}
	// };
}

// ad/ad_mon_zombiek.qc:540
void ad_zombiek_pain (Ent, Ent ad_attacker, float ad_take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_pain);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.deadflag > ad_DEAD_NO) return;
	if (self->deadflag > G->cVR_OffHand)
	{
		return;
	}
	// self.health = self.max_health;
	t1 = QCPP_ADDRESS (G->self, fld::health, 590739);
	QCPP_STOREP (t1, QI (self->max_health));
	// self.ad_attack_elev = ad_targzone(self, ad_attacker);
	self.set (&qfields::ad_attack_elev, qc::ad_targzone (G->self, ad_attacker));
	// if (self.ad_inpain > 0 && self.ad_axhitme == 2) {
	t0 = self->ad_inpain > 0.0f;
	if (QI (t0))
	{
		t1 = QI (self->ad_axhitme == 2.0f);
	}
	if (t0 && QF (t1))
	{
		// self.ad_axhitme = 0;    // Reset axe
		self.set (&qfields::ad_axhitme, 0.0f);
		// self.health = self.ad_gibhealth; // Reset Health
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed (self, ad_attacker);  // Gib time
		qc::ad_Killed (G->self, ad_attacker);
		// return;
		return;
	}
	// else self.ad_axhitme = 0; // Reset axe
	self.set (&qfields::ad_axhitme, 0.0f);
	// if (ad_take < ad_MONAI_ZOMBIELOW_DAM || self.ad_inpain == 2) return;
	t0 = ad_take < G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (!QI (t0))
	{
		t1 = QI (self->ad_inpain == 2.0f);
	}
	if (t0 || QF (t1))
	{
		return;
	}
	// if (ad_take > ad_MONAI_ZOMBIEHGH_DAM) {
	if (ad_take > G->SVC_FOUNDSECRET_)
	{
		// ad_zombiek_knockdown();
		qc::ad_zombiek_knockdown (self);
		// return;
		return;
	}
	// if (self.lefty < time && self.ad_inpain == 1) {
	t0 = self->lefty < G->time;
	if (QI (t0))
	{
		t1 = QI (self->ad_inpain == 1.0f);
	}
	if (t0 && QF (t1))
	{
		// ad_zombiek_knockdown();
		qc::ad_zombiek_knockdown (self);
		// return;
		return;
	}
	// if (self.ad_inpain) return; // Already in minor pain
	if (self->ad_inpain != 0.0f)
	{
		return;
	}
	// self.ad_inpain = 1;   // Minor pain active
	self.set (&qfields::ad_inpain, 1.0f);
	// self.lefty = time + 0.5; // Wait for second hit
	t1 = QCPP_ADDRESS (G->self, fld::lefty, 590791);
	QCPP_STOREP (t1, QI (G->time + 0.5f));
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) ad_zombiek_paina1 ();   // 12 frames (drag foot)
	if (self->lip < 0.25f)
	{
		game::playFrame (G->ad_zombiek_paina1, self);
		// };
		return;
	}
	// else if (self.lip < 0.5) ad_zombiek_knockdown(); // ON THE GROUND
	if (self->lip < 0.5f)
	{
		qc::ad_zombiek_knockdown (self);
		// };
		return;
	}
	// else if (self.lip <  0.75 && self.ad_attack_elev == ad_TARGET_FRONT)
	t0 = self->lip < 0.75f;
	if (QI (t0))
	{
		t1 = QI (self->ad_attack_elev == G->VR_ATT_DAGGER_);
	}
	if (t0 && QF (t1))
	{
		// ad_zombiek_painb1 ();     // 25 frames (flail arms backwards)
		game::playFrame (G->ad_zombiek_painb1, self);
		// };
		return;
	}
	// else ad_zombiek_painc1 ();     // 21 frames (fall to knees)
	game::playFrame (G->ad_zombiek_painc1, self);
	// };
}

// ad/ad_mon_zombiek.qc:600
void ad_zombiek_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_wakeup);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_gibbed || self.deadflag) return; // Do nothing dead (QVR: or killed whole, beheaded)
	t0 = self->ad_gibbed;
	if (t0 || self->deadflag)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // No more using at this point
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (!self.enemy) ad_FindTarget();  // If no enemy, look around?
	if (!self->enemy)
	{
		qc::ad_FindTarget ();
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (!ad_walkmove (0, 0))
	t0 = qc::ad_walkmove (self, 0.0f, 0.0f);
	if (!QI (t0))
	{
		// self.ad_inpain = 2;    // On ground
		self.set (&qfields::ad_inpain, 2.0f);
		// self.nextthink = time + 0.1; // Keep checking
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = self.ad_th_wakeup; // Same function
		self.set (&qfields::think, self->ad_th_wakeup);
		// self.solid = ad_SOLID_NOT;   // No world interaction yet
		self.set (&qfields::solid, 0.0f);
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// if (self.count > ad_MONAI_ZOMBGRDBLOCK) {
		if (!(self->count > G->VR_GRENSHOT_KNOCK_MIN_))
		{
			return;
		}
		// self.health = self.ad_gibhealth; // Gib time
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);    // Register death
		qc::ad_Killed (G->self, G->self);
		// return;
		return;
	}
	// self.ad_bodyonflr = ad_string_null; // Body is chop proof!
	self.set (&qfields::ad_bodyonflr, G->ad_string_null);
	// self.ad_inpain = 2;    // Animation not finished
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombiek_sound(6);    // Wake up sound
	qc::ad_zombiek_sound (self, 6.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.use = ad_monster_use;   // Just in case interruption
	self.set (&qfields::use, G->ad_monster_use);
	// if (self.ad_zombieflr == ad_MONAI_ZOMBIEUPD) self.think = ad_zombiek_paind13;
	if (self->ad_zombieflr == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::think, G->ad_zombiek_paind13);
		// };
		return;
	}
	// else self.think = ad_zombiek_paine13;
	self.set (&qfields::think, G->ad_zombiek_paine13);
	// };
}

// ad/ad_mon_zombiek.qc:642
void ad_zombiek_onground (Ent self, float ad_frameno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_onground);
	float t0;
	int t1;
	// self.health = self.max_health; // reset health
	self.set (&qfields::health, self->max_health);
	// self.ad_inpain = 2;    // Lying on floor, no pain
	self.set (&qfields::ad_inpain, 2.0f);
	// self.count = 0;     // Reset get up tries
	self.set (&qfields::count, 0.0f);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.ad_bodyonflr = ad_MON_ONFLR;  // mark body for the chop
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	// if (ad_frameno == ad_MONAI_ZOMBIEFLR) {
	if (ad_frameno == G->TRUE_)
	{
		// self.nextthink = self.ad_pausetime;
		t1 = QCPP_ADDRESS (self, fld::nextthink, 590898);
		QCPP_STOREP (t1, QI (self->ad_pausetime));
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
		// if (self.aflag < 1 || self.aflag > 2) {
		t0 = self->aflag < 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->aflag > 2.0f);
		}
		if (t0 || QF (t1))
		{
			// if (random() < 0.5) self.aflag = 1;
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				self.set (&qfields::aflag, 1.0f);
				// else self.aflag = 2;
			}
			else
			{
				self.set (&qfields::aflag, 2.0f);
				// if (self.aflag == 1) {
			}
		}
		if (self->aflag == 1.0f)
		{
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPD;
			self.set (&qfields::ad_zombieflr, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.frame = $paind12;
			self.set (&qfields::frame, 109.0f);
			// else {
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPE;
		}
		else
		{
			self.set (&qfields::ad_zombieflr, G->FL_CLIENT_);
			// self.frame = $paine12;
			self.set (&qfields::frame, 132.0f);
			// if (self.angles_y < 1) self.angles_y = rint(random()*359);
		}
		if (self->angles.y < 1.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
			QSETF (self, fld::angles_y, 590935, F (OFS_RETURN));
		}
		// self.use = self.ad_th_wakeup;
		self.set (&qfields::use, self->ad_th_wakeup);
		// self.fixangle = ad_TRUE;
		self.set (&qfields::fixangle, G->TRUE_);
		// self.aflag = 0;
		self.set (&qfields::aflag, 0.0f);
		// };
		return;
	}
	// self.ad_zombieflr = ad_frameno;
	self.set (&qfields::ad_zombieflr, ad_frameno);
	// self.nextthink = self.nextthink + ad_MONAI_ZOMBGRDTIMER;
	self.set (&qfields::nextthink, self->nextthink + G->VR_ATT_DAGGER_);
	// self.think = self.ad_th_wakeup;
	self.set (&qfields::think, self->ad_th_wakeup);
	// };
}

// ad/ad_mon_zombiek.qc:694
void ad_zombiek_knockdown (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_knockdown);
	float ad_enemy_ang, ad_comp_ang;
	// ad_enemy_ang = ad_targangle(self, self.enemy, 0, ad_FALSE);
	ad_enemy_ang = qc::ad_targangle (self, self->enemy, 0.0f, G->cVR_OffHand);
	// ad_comp_ang = ad_anglemod(ad_enemy_ang + 45); // Shift clockwise (front cone)
	ad_comp_ang = qc::ad_anglemod (ad_enemy_ang + 45.0f);
	// if (ad_comp_ang > 315) {
	if (ad_comp_ang > 315.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang + 180);
		self.set (&qfields::ideal_yaw, qc::ad_anglemod (ad_enemy_ang + 180.0f));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paine1();
		game::playFrame (G->ad_zombiek_paine1, self);
		// };
		return;
	}
	// else if (ad_comp_ang > 270) {
	if (ad_comp_ang > 270.0f)
	{
		// self.ideal_yaw = ad_comp_ang;
		self.set (&qfields::ideal_yaw, ad_comp_ang);
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paind1();
		game::playFrame (G->ad_zombiek_paind1, self);
		// };
		return;
	}
	// else if (ad_comp_ang > 180) {
	if (ad_comp_ang > 180.0f)
	{
		// self.ideal_yaw = self.angles_y; // Fix for ai_painforward
		self.set (&qfields::ideal_yaw, self->angles.y);
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paind1();
		game::playFrame (G->ad_zombiek_paind1, self);
		// };
		return;
	}
	// else if (ad_comp_ang > 135) {
	if (ad_comp_ang > 135.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang+315);
		self.set (&qfields::ideal_yaw, qc::ad_anglemod (ad_enemy_ang + 315.0f));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paind1();
		game::playFrame (G->ad_zombiek_paind1, self);
		// };
		return;
	}
	// else if (ad_comp_ang > 90) {
	if (ad_comp_ang > 90.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang + 180);
		self.set (&qfields::ideal_yaw, qc::ad_anglemod (ad_enemy_ang + 180.0f));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// ad_zombiek_paine1();
		game::playFrame (G->ad_zombiek_paine1, self);
		// };
		return;
	}
	// ad_zombiek_paine1();
	game::playFrame (G->ad_zombiek_paine1, self);
	// };
}

// ad/ad_mon_zombiek.qc:760
void ad_zombiek_sound (Ent self, float ad_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_sound);
	float t0, t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOIDLE && ad_type < 3) return;
	t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = ad_type < 3.0f;
	if (t0 && t1)
	{
		return;
	}
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (ad_type == 2 && self.ad_idletimer < time) {
	t0 = ad_type == 2.0f;
	if (QI (t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2)
		if (!(self->lip < 0.200000003f))
		{
			return;
		}
		// sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 3 && self.ad_idletimer < time) {
	t0 = ad_type == 3.0f;
	if (QI (t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.200000003f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (self.lip > 0.8) sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
		if (!(self->lip > 0.800000012f))
		{
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 4) {
	if (ad_type == 4.0f)
	{
		// if (self.lip < 0.25) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.25f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			return;
		}
		if (!(self->lip < 0.5f))
		{
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 5) {
	if (ad_type == 5.0f)
	{
		// sound (self, ad_CHAN_BODY, "zombie/z_fall.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 6) {
	if (ad_type == 6.0f)
	{
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
			// else sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 7) {
	if (ad_type == 7.0f)
	{
		// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
		if (self->lip < 0.25f)
		{
			qc::sound (self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
			// };
			return;
		}
		// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->TRUE_, qstr::weapons_sword2a_wav, 1.0f, G->TRUE_);
			// };
			return;
		}
		// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
		if (self->lip < 0.75f)
		{
			qc::sound (self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
			// };
			return;
		}
		// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::weapons_sword2b_wav, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_zombiek.qc:798
void ad_zombiek_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombiek_die);
	// self.health = self.ad_gibhealth; // Force gib
	game::self ().set (&qfields::health, E (G->self)->ad_gibhealth);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// };
}

// ad/ad_mon_zombiek.qc:807
void ad_monster_zombiek ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_zombiek);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_zombiek.mdl";  // Zombie Knight
	self.set (&qfields::mdl, qstr::progs_mon_zombiek_mdl);
	// self.ad_headmdl = "progs/h_zombiek.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_zombiek_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// self.ad_gib1mdl = "progs/w_zombiesword.mdl"; // Unique sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_zombiesword_mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_sound ("zombie/z_idle.wav"); // Idle A
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound ("zombie/z_idle1.wav"); // Idle B
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// self.ad_pain_sound = "zombie/z_pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::zombie_z_pain_wav);
	// self.ad_pain_sound2 = "zombie/z_pain1.wav";
	self.set (&qfields::ad_pain_sound2, qstr::zombie_z_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("zombie/z_fall.wav"); // Impact - floor
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound ("zombie/z_gib.wav"); // Death sound
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.ad_sight_sound = "zombie/zk_sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::zombie_zk_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.skin = self.ad_exactskin = self.ad_gib1skin = 1;
		self.set (&qfields::ad_gib1skin, 1.0f);
		self.set (&qfields::ad_exactskin, 1.0f);
		self.set (&qfields::skin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// self.health = 60;     // Basic health (cannot override)
	self.set (&qfields::health, 60.0f);
	// self.ad_gibhealth = -60;    // Gib value, not used
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = ad_MONAI_ZOMBIEHGH_DAM;
	self.set (&qfields::ad_pain_flinch, G->SVC_FOUNDSECRET_);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small leg
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_altsteptype = ad_FS_TYPEDRAG;  // Clubfoot
	self.set (&qfields::ad_altsteptype, G->VR_ATT_DAGGER_);
	// self.ad_pain_timeout = -5;    // Always go into pain (health reset)
	self.set (&qfields::ad_pain_timeout, -5.0f);
	// self.ad_inpain = 0;     // Zombie starts with no pain lock
	self.set (&qfields::ad_inpain, 0.0f);
	// self.count = 0;      // Reset get up timer
	self.set (&qfields::count, 0.0f);
	// self.ad_deathstring = " was cornered by a Zombie Knight\n";
	self.set (&qfields::ad_deathstring, qstr::was_cornered_by_a_zombie_knight);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '150 0 200';
	t0 = qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (150.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPZKNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 591265, G->VR_SHOVE_MINSPEED_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPZKFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 591271, G->ad_SPEED_ROCSTEERDIS);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_ZombiekCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_ZombiekCheckAttack);
	// self.ad_th_stand = ad_zombiek_stand1;
	self.set (&qfields::ad_th_stand, G->ad_zombiek_stand1);
	// self.ad_th_walk = ad_zombiek_walk1;
	self.set (&qfields::ad_th_walk, G->ad_zombiek_walk1);
	// self.ad_th_run = ad_zombiek_run1;
	self.set (&qfields::ad_th_run, G->ad_zombiek_run1);
	// self.ad_th_melee = ad_zombiek_melee;  // two melee attacks (stationary)
	self.set (&qfields::ad_th_melee, G->ad_zombiek_melee);
	// self.ad_th_jump = ad_zombiek_jump1;  // Leap attack
	self.set (&qfields::ad_th_jump, G->ad_zombiek_jump1);
	// self.ad_th_jumpexit = ad_zombiek_jump9; // Exit animation for jump
	self.set (&qfields::ad_th_jumpexit, G->ad_zombiek_jump9);
	// self.ad_th_pain = ad_zombiek_pain;
	self.set (&qfields::ad_th_pain, G->ad_zombiek_pain);
	// self.ad_th_die = ad_zombiek_die;
	self.set (&qfields::ad_th_die, G->ad_zombiek_die);
	// self.ad_th_wakeup = ad_zombiek_wakeup; // Get off floor
	self.set (&qfields::ad_th_wakeup, G->ad_zombiek_wakeup);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (self->angles.y < 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (G->self, fld::angles_y, 591307, F (OFS_RETURN));
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (self->angles.y > 360.0f)
	{
		QSETF (G->self, fld::angles_y, 591312, 360.0f);
	}
	// self.ad_classtype = ad_CT_MONZOMBIEK;
	self.set (&qfields::ad_classtype, G->ad_CT_MONZOMBIEK);
	// self.ad_classgroup = ad_CG_ZOMBIE;  // One big happy zombie family!
	self.set (&qfields::ad_classgroup, G->ad_CG_ZOMBIE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_zombiek[] = {
	// ad/ad_mon_zombiek.qc:78
	{fnum::ad_zombiek_standB1, 203, fnum::ad_zombiek_standB2, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb1
	{fnum::ad_zombiek_standB2, 204, fnum::ad_zombiek_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb2
	{fnum::ad_zombiek_standB3, 205, fnum::ad_zombiek_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb3
	{fnum::ad_zombiek_standB4, 206, fnum::ad_zombiek_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb4
	{fnum::ad_zombiek_standB5, 207, fnum::ad_zombiek_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb5
	{fnum::ad_zombiek_standB6, 208, fnum::ad_zombiek_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb6
	{fnum::ad_zombiek_standB7, 209, fnum::ad_zombiek_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb7
	{fnum::ad_zombiek_standB8, 210, fnum::ad_zombiek_standB9, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb8
	{fnum::ad_zombiek_standB9, 211, fnum::ad_zombiek_standB10, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb9
	{fnum::ad_zombiek_standB10, 212, fnum::ad_zombiek_standB11, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb10
	{fnum::ad_zombiek_standB11, 213, fnum::ad_zombiek_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb11
	{fnum::ad_zombiek_standB12, 214, fnum::ad_zombiek_standB13, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb12
	{fnum::ad_zombiek_standB13, 215, fnum::ad_zombiek_standB14, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb13
	{fnum::ad_zombiek_standB14, 216, fnum::ad_zombiek_standB15, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb14
	{fnum::ad_zombiek_standB15, 217, fnum::ad_zombiek_standB16, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb15
	{fnum::ad_zombiek_standB16, 218, fnum::ad_zombiek_standB17, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb16
	{fnum::ad_zombiek_standB17, 219, fnum::ad_zombiek_standB18, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb17
	{fnum::ad_zombiek_standB18, 220, fnum::ad_zombiek_standB19, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb18
	{fnum::ad_zombiek_standB19, 221, fnum::ad_zombiek_standB20, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb19
	{fnum::ad_zombiek_standB20, 222, fnum::ad_zombiek_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb20

	// ad/ad_mon_zombiek.qc:100
	{fnum::ad_zombiek_standC1, 223, fnum::ad_zombiek_standC2, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec1
	{fnum::ad_zombiek_standC2, 224, fnum::ad_zombiek_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec2
	{fnum::ad_zombiek_standC3, 225, fnum::ad_zombiek_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec3
	{fnum::ad_zombiek_standC4, 226, fnum::ad_zombiek_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec4
	{fnum::ad_zombiek_standC5, 227, fnum::ad_zombiek_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec5
	{fnum::ad_zombiek_standC6, 228, fnum::ad_zombiek_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec6
	{fnum::ad_zombiek_standC7, 229, fnum::ad_zombiek_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec7
	{fnum::ad_zombiek_standC8, 230, fnum::ad_zombiek_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec8
	{fnum::ad_zombiek_standC9, 231, fnum::ad_zombiek_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec9
	{fnum::ad_zombiek_standC10, 232, fnum::ad_zombiek_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec10
	{fnum::ad_zombiek_standC11, 233, fnum::ad_zombiek_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec11
	{fnum::ad_zombiek_standC12, 234, fnum::ad_zombiek_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec12
	{fnum::ad_zombiek_standC13, 235, fnum::ad_zombiek_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec13
	{fnum::ad_zombiek_standC14, 236, fnum::ad_zombiek_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec14
	{fnum::ad_zombiek_standC15, 237, fnum::ad_zombiek_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec15

	// ad/ad_mon_zombiek.qc:117
	{fnum::ad_zombiek_standD1, 238, fnum::ad_zombiek_standD2, [] (Ent) { qc::ad_ai_stand (); }}, // $idled1
	{fnum::ad_zombiek_standD2, 239, fnum::ad_zombiek_standD3, [] (Ent) { qc::ad_ai_stand (); }}, // $idled2
	{fnum::ad_zombiek_standD3, 240, fnum::ad_zombiek_standD4, [] (Ent) { qc::ad_ai_stand (); }}, // $idled3
	{fnum::ad_zombiek_standD4, 241, fnum::ad_zombiek_standD5, [] (Ent) { qc::ad_ai_stand (); }}, // $idled4
	{fnum::ad_zombiek_standD5, 242, fnum::ad_zombiek_standD6, [] (Ent) { qc::ad_ai_stand (); }}, // $idled5
	{fnum::ad_zombiek_standD6, 243, fnum::ad_zombiek_standD7, [] (Ent) { qc::ad_ai_stand (); }}, // $idled6
	{fnum::ad_zombiek_standD7, 244, fnum::ad_zombiek_standD8, [] (Ent) { qc::ad_ai_stand (); }}, // $idled7
	{fnum::ad_zombiek_standD8, 245, fnum::ad_zombiek_standD9, [] (Ent) { qc::ad_ai_stand (); }}, // $idled8
	{fnum::ad_zombiek_standD9, 246, fnum::ad_zombiek_standD10, [] (Ent) { qc::ad_ai_stand (); }}, // $idled9
	{fnum::ad_zombiek_standD10, 247, fnum::ad_zombiek_standD11, [] (Ent) { qc::ad_ai_stand (); }}, // $idled10
	{fnum::ad_zombiek_standD11, 248, fnum::ad_zombiek_standD12, [] (Ent) { qc::ad_ai_stand (); }}, // $idled11
	{fnum::ad_zombiek_standD12, 249, fnum::ad_zombiek_standD13, [] (Ent) { qc::ad_ai_stand (); }}, // $idled12
	{fnum::ad_zombiek_standD13, 250, fnum::ad_zombiek_standD14, [] (Ent) { qc::ad_ai_stand (); }}, // $idled13
	{fnum::ad_zombiek_standD14, 251, fnum::ad_zombiek_standD15, [] (Ent) { qc::ad_ai_stand (); }}, // $idled14
	{fnum::ad_zombiek_standD15, 252, fnum::ad_zombiek_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idled15

	// ad/ad_mon_zombiek.qc:134
	{fnum::ad_zombiek_standE1, 223, fnum::ad_zombiek_standE2, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec1
	{fnum::ad_zombiek_standE2, 224, fnum::ad_zombiek_standE3, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec2
	{fnum::ad_zombiek_standE3, 225, fnum::ad_zombiek_standE4, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec3
	{fnum::ad_zombiek_standE4, 226, fnum::ad_zombiek_standE5, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec4
	{fnum::ad_zombiek_standE5, 227, fnum::ad_zombiek_standE6, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec5
	{fnum::ad_zombiek_standE6, 228, fnum::ad_zombiek_standE7, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec6
	{fnum::ad_zombiek_standE7, 229, fnum::ad_zombiek_standE8, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec7
	{fnum::ad_zombiek_standE8, 230, fnum::ad_zombiek_standE9, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec8
	{fnum::ad_zombiek_standE9, 231, fnum::ad_zombiek_standE10, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec9
	{fnum::ad_zombiek_standE10, 232, fnum::ad_zombiek_standE11, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec10
	{fnum::ad_zombiek_standE11, 233, fnum::ad_zombiek_standE12, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec11
	{fnum::ad_zombiek_standE12, 234, fnum::ad_zombiek_standE13, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec12
	{fnum::ad_zombiek_standE13, 235, fnum::ad_zombiek_standE14, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec13
	{fnum::ad_zombiek_standE14, 236, fnum::ad_zombiek_standE15, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec14
	{fnum::ad_zombiek_standE15, 237, fnum::ad_zombiek_standE16, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec15
	{fnum::ad_zombiek_standE16, 238, fnum::ad_zombiek_standE17, [] (Ent) { qc::ad_ai_stand (); }}, // $idled1
	{fnum::ad_zombiek_standE17, 239, fnum::ad_zombiek_standE18, [] (Ent) { qc::ad_ai_stand (); }}, // $idled2
	{fnum::ad_zombiek_standE18, 240, fnum::ad_zombiek_standE19, [] (Ent) { qc::ad_ai_stand (); }}, // $idled3
	{fnum::ad_zombiek_standE19, 241, fnum::ad_zombiek_standE20, [] (Ent) { qc::ad_ai_stand (); }}, // $idled4
	{fnum::ad_zombiek_standE20, 242, fnum::ad_zombiek_standE21, [] (Ent) { qc::ad_ai_stand (); }}, // $idled5
	{fnum::ad_zombiek_standE21, 243, fnum::ad_zombiek_standE22, [] (Ent) { qc::ad_ai_stand (); }}, // $idled6
	{fnum::ad_zombiek_standE22, 244, fnum::ad_zombiek_standE23, [] (Ent) { qc::ad_ai_stand (); }}, // $idled7
	{fnum::ad_zombiek_standE23, 245, fnum::ad_zombiek_standE24, [] (Ent) { qc::ad_ai_stand (); }}, // $idled8
	{fnum::ad_zombiek_standE24, 246, fnum::ad_zombiek_standE25, [] (Ent) { qc::ad_ai_stand (); }}, // $idled9
	{fnum::ad_zombiek_standE25, 247, fnum::ad_zombiek_standE26, [] (Ent) { qc::ad_ai_stand (); }}, // $idled10
	{fnum::ad_zombiek_standE26, 248, fnum::ad_zombiek_standE27, [] (Ent) { qc::ad_ai_stand (); }}, // $idled11
	{fnum::ad_zombiek_standE27, 249, fnum::ad_zombiek_standE28, [] (Ent) { qc::ad_ai_stand (); }}, // $idled12
	{fnum::ad_zombiek_standE28, 250, fnum::ad_zombiek_standE29, [] (Ent) { qc::ad_ai_stand (); }}, // $idled13
	{fnum::ad_zombiek_standE29, 251, fnum::ad_zombiek_standE30, [] (Ent) { qc::ad_ai_stand (); }}, // $idled14
	{fnum::ad_zombiek_standE30, 252, fnum::ad_zombiek_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idled15

	// ad/ad_mon_zombiek.qc:166
	{fnum::ad_zombiek_stand1, 0, fnum::ad_zombiek_stand2, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_zombiek_stand2, 1, fnum::ad_zombiek_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_zombiek_stand3, 2, fnum::ad_zombiek_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_zombiek_stand4, 3, fnum::ad_zombiek_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_zombiek_stand5, 4, fnum::ad_zombiek_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_zombiek_stand6, 5, fnum::ad_zombiek_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_zombiek_stand7, 6, fnum::ad_zombiek_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_zombiek_stand8, 7, fnum::ad_zombiek_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_zombiek_stand9, 8, fnum::ad_zombiek_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_zombiek_stand10, 9, fnum::ad_zombiek_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_zombiek_stand11, 10, fnum::ad_zombiek_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_zombiek_stand12, 11, fnum::ad_zombiek_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $stand12
	{fnum::ad_zombiek_stand13, 12, fnum::ad_zombiek_stand14, [] (Ent) { qc::ad_ai_stand (); }}, // $stand13
	{fnum::ad_zombiek_stand14, 13, fnum::ad_zombiek_stand15, [] (Ent) { qc::ad_ai_stand (); }}, // $stand14
	{fnum::ad_zombiek_stand15, 14, fnum::ad_zombiek_stand1, ad_zombiek_stand15_act}, // $stand15

	// ad/ad_mon_zombiek.qc:198
	{fnum::ad_zombiek_walk1, 15, fnum::ad_zombiek_walk2, ad_zombiek_walk1_act}, // $walk1
	{fnum::ad_zombiek_walk2, 16, fnum::ad_zombiek_walk3, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk2
	{fnum::ad_zombiek_walk3, 17, fnum::ad_zombiek_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_zombiek_walk4, 18, fnum::ad_zombiek_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_zombiek_walk5, 19, fnum::ad_zombiek_walk6, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk5
	{fnum::ad_zombiek_walk6, 20, fnum::ad_zombiek_walk7, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk6
	{fnum::ad_zombiek_walk7, 21, fnum::ad_zombiek_walk8, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk7
	{fnum::ad_zombiek_walk8, 22, fnum::ad_zombiek_walk9, [] (Ent) { QCPP_VM (); qc::ad_ai_walk (1.0f); qc::ad_monster_footstep (game::self (), G->cVR_OffHand); }}, // $walk8
	{fnum::ad_zombiek_walk9, 23, fnum::ad_zombiek_walk10, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk9
	{fnum::ad_zombiek_walk10, 24, fnum::ad_zombiek_walk11, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk10
	{fnum::ad_zombiek_walk11, 25, fnum::ad_zombiek_walk12, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk11
	// Scrapping Clubfoot
	{fnum::ad_zombiek_walk12, 26, fnum::ad_zombiek_walk13, [] (Ent) { QCPP_VM (); qc::ad_ai_walk (1.0f); qc::ad_monster_footstep (game::self (), G->TRUE_); }}, // $walk12
	{fnum::ad_zombiek_walk13, 27, fnum::ad_zombiek_walk14, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk13
	{fnum::ad_zombiek_walk14, 28, fnum::ad_zombiek_walk1, [] (Ent self) { qc::ad_zombiek_sound (self, 2.0f); qc::ad_ai_walk (1.0f); }}, // $walk14

	// ad/ad_mon_zombiek.qc:215
	{fnum::ad_zombiek_run1, 29, fnum::ad_zombiek_run2, ad_zombiek_run1_act}, // $run1
	{fnum::ad_zombiek_run2, 30, fnum::ad_zombiek_run3, [] (Ent) { qc::ad_ai_run (12.0f); }}, // $run2
	{fnum::ad_zombiek_run3, 31, fnum::ad_zombiek_run4, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run3
	{fnum::ad_zombiek_run4, 32, fnum::ad_zombiek_run5, [] (Ent) { qc::ad_ai_run (12.0f); }}, // $run4
	{fnum::ad_zombiek_run5, 33, fnum::ad_zombiek_run6, [] (Ent) { QCPP_VM (); qc::ad_ai_run (12.0f); qc::ad_monster_footstep (game::self (), G->cVR_OffHand); }}, // $run5
	{fnum::ad_zombiek_run6, 34, fnum::ad_zombiek_run7, [] (Ent) { qc::ad_ai_run (12.0f); }}, // $run6
	{fnum::ad_zombiek_run7, 35, fnum::ad_zombiek_run8, [] (Ent) { qc::ad_ai_run (12.0f); }}, // $run7
	{fnum::ad_zombiek_run8, 36, fnum::ad_zombiek_run9, [] (Ent) { qc::ad_ai_run (11.0f); }}, // $run8
	{fnum::ad_zombiek_run9, 37, fnum::ad_zombiek_run10, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run9
	{fnum::ad_zombiek_run10, 38, fnum::ad_zombiek_run11, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run10
	{fnum::ad_zombiek_run11, 39, fnum::ad_zombiek_run1, ad_zombiek_run11_act}, // $run11

	// ad/ad_mon_zombiek.qc:235
	{fnum::ad_zombiek_attb1, 172, fnum::ad_zombiek_attb6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb2
	{fnum::ad_zombiek_attb6, 176, fnum::ad_zombiek_attb8, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb6
	{fnum::ad_zombiek_attb8, 178, fnum::ad_zombiek_attb9, [] (Ent self) { qc::ad_ai_face (self); qc::ad_zombiek_sound (self, 7.0f); }}, // $attb8
	{fnum::ad_zombiek_attb9, 179, fnum::ad_zombiek_attb10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb9
	{fnum::ad_zombiek_attb10, 180, fnum::ad_zombiek_attb11, [] (Ent self) { qc::ad_ai_face (self); qc::ad_ai_melee (); }}, // $attb10
	{fnum::ad_zombiek_attb11, 181, fnum::ad_zombiek_attb12, [] (Ent) { qc::ad_ai_melee (); }}, // $attb11
	{fnum::ad_zombiek_attb12, 182, fnum::ad_zombiek_attb13, [] (Ent) { qc::ad_ai_melee (); }}, // $attb12
	{fnum::ad_zombiek_attb13, 183, fnum::ad_zombiek_attb14}, // $attb13
	{fnum::ad_zombiek_attb14, 184, fnum::ad_zombiek_attb15}, // $attb14
	{fnum::ad_zombiek_attb15, 185, fnum::ad_zombiek_attb16}, // $attb15
	{fnum::ad_zombiek_attb16, 186, fnum::ad_zombiek_attb17}, // $attb16
	{fnum::ad_zombiek_attb17, 187, fnum::ad_zombiek_run1}, // $attb17

	// ad/ad_mon_zombiek.qc:251
	{fnum::ad_zombiek_attc1, 189, fnum::ad_zombiek_attc4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc2
	{fnum::ad_zombiek_attc4, 191, fnum::ad_zombiek_attc5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc4
	{fnum::ad_zombiek_attc5, 192, fnum::ad_zombiek_attc6, [] (Ent self) { qc::ad_zombiek_sound (self, 7.0f); qc::ad_ai_face (self); }}, // $attc5
	{fnum::ad_zombiek_attc6, 193, fnum::ad_zombiek_attc7, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc6
	{fnum::ad_zombiek_attc7, 194, fnum::ad_zombiek_attc8, [] (Ent self) { qc::ad_ai_face (self); qc::ad_ai_melee (); }}, // $attc7
	{fnum::ad_zombiek_attc8, 195, fnum::ad_zombiek_attc9, [] (Ent) { qc::ad_ai_melee (); }}, // $attc8
	{fnum::ad_zombiek_attc9, 196, fnum::ad_zombiek_attc10, [] (Ent) { qc::ad_ai_melee (); }}, // $attc9
	{fnum::ad_zombiek_attc10, 197, fnum::ad_zombiek_attc11}, // $attc10
	{fnum::ad_zombiek_attc11, 198, fnum::ad_zombiek_attc12}, // $attc11
	{fnum::ad_zombiek_attc12, 199, fnum::ad_zombiek_attc13}, // $attc12
	{fnum::ad_zombiek_attc13, 200, fnum::ad_zombiek_attc14}, // $attc13
	{fnum::ad_zombiek_attc14, 201, fnum::ad_zombiek_run1}, // $attc14

	// ad/ad_mon_zombiek.qc:318
	{fnum::ad_zombiek_jump1, 152, fnum::ad_zombiek_jump2, ad_zombiek_jump1_act}, // $atta1
	{fnum::ad_zombiek_jump2, 153, fnum::ad_zombiek_jump3, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); }}, // $atta2
	{fnum::ad_zombiek_jump3, 154, fnum::ad_zombiek_jump4, ad_zombiek_jump3_act}, // $atta3
	{fnum::ad_zombiek_jump4, 155, fnum::ad_zombiek_jump5, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta4
	{fnum::ad_zombiek_jump5, 156, fnum::ad_zombiek_jump6, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta5
	{fnum::ad_zombiek_jump6, 157, fnum::ad_zombiek_jump6, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta6
	{fnum::ad_zombiek_jump7, 158, fnum::ad_zombiek_jump7, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta7
	{fnum::ad_zombiek_jump8, 159, fnum::ad_zombiek_jump9, ad_zombiek_jump8_act}, // $atta8
	{fnum::ad_zombiek_jump9, 160, fnum::ad_zombiek_jump10, [] (Ent) { qc::ad_ai_melee (); }}, // $atta9
	{fnum::ad_zombiek_jump10, 161, fnum::ad_zombiek_jump11, [] (Ent) { qc::ad_ai_melee (); }}, // $atta10
	{fnum::ad_zombiek_jump11, 162, fnum::ad_zombiek_jump12}, // $atta11
	{fnum::ad_zombiek_jump12, 163, fnum::ad_zombiek_jump13, ad_zombiek_jump12_act}, // $atta12
	{fnum::ad_zombiek_jump13, 164, fnum::ad_zombiek_jump14}, // $atta13
	{fnum::ad_zombiek_jump14, 165, fnum::ad_zombiek_jump16}, // $atta14
	{fnum::ad_zombiek_jump15, 166, fnum::ad_zombiek_jump16}, // $atta15
	{fnum::ad_zombiek_jump16, 167, fnum::ad_zombiek_jump18}, // $atta16
	{fnum::ad_zombiek_jump18, 169, fnum::ad_zombiek_run1, [] (Ent self) { qc::ad_ai_resetangles (self); }}, // $atta18

	// ad/ad_mon_zombiek.qc:366
	{fnum::ad_zombiek_paina1, 40, fnum::ad_zombiek_paina2, [] (Ent self) { qc::ad_zombiek_sound (self, 4.0f); qc::ad_ai_painforward (self, 8.0f); }}, // $paina1
	{fnum::ad_zombiek_paina2, 41, fnum::ad_zombiek_paina3, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paina2
	{fnum::ad_zombiek_paina3, 42, fnum::ad_zombiek_paina4, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paina3
	{fnum::ad_zombiek_paina4, 43, fnum::ad_zombiek_paina5, [] (Ent self) { QCPP_VM (); qc::ad_ai_painforward (self, 3.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paina4
	{fnum::ad_zombiek_paina5, 44, fnum::ad_zombiek_paina6, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paina5
	{fnum::ad_zombiek_paina6, 45, fnum::ad_zombiek_paina7, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paina6
	{fnum::ad_zombiek_paina7, 46, fnum::ad_zombiek_paina8, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paina7
	{fnum::ad_zombiek_paina8, 47, fnum::ad_zombiek_paina9, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paina8
	{fnum::ad_zombiek_paina9, 48, fnum::ad_zombiek_paina10, [] (Ent self) { QCPP_VM (); qc::ad_ai_painforward (self, 2.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paina9
	{fnum::ad_zombiek_paina10, 49, fnum::ad_zombiek_paina11, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paina10
	{fnum::ad_zombiek_paina11, 50, fnum::ad_zombiek_paina12, [] (Ent self) { qc::ad_ai_painforward (self, 2.0f); }}, // $paina11
	{fnum::ad_zombiek_paina12, 51, fnum::ad_zombiek_run1, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); self.set (&qfields::ad_inpain, 0.0f); }}, // $paina12

	// ad/ad_mon_zombiek.qc:380
	{fnum::ad_zombiek_painb1, 52, fnum::ad_zombiek_painb2, [] (Ent self) { qc::ad_zombiek_sound (self, 4.0f); qc::ad_ai_painforward (self, 8.0f); }}, // $painb1
	{fnum::ad_zombiek_painb2, 53, fnum::ad_zombiek_painb3, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $painb2
	{fnum::ad_zombiek_painb3, 54, fnum::ad_zombiek_painb4, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $painb3
	{fnum::ad_zombiek_painb4, 55, fnum::ad_zombiek_painb5, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $painb4
	{fnum::ad_zombiek_painb5, 56, fnum::ad_zombiek_painb6, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $painb5
	{fnum::ad_zombiek_painb6, 57, fnum::ad_zombiek_painb7, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painb6
	{fnum::ad_zombiek_painb7, 58, fnum::ad_zombiek_painb8, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painb7
	{fnum::ad_zombiek_painb8, 59, fnum::ad_zombiek_painb9, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $painb8
	{fnum::ad_zombiek_painb9, 60, fnum::ad_zombiek_painb10, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $painb9
	{fnum::ad_zombiek_painb10, 61, fnum::ad_zombiek_painb11, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $painb10
	{fnum::ad_zombiek_painb11, 62, fnum::ad_zombiek_painb12, [] (Ent self) { QCPP_VM (); qc::ad_ai_pain (self, 2.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painb11
	{fnum::ad_zombiek_painb12, 63, fnum::ad_zombiek_painb13, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painb12
	{fnum::ad_zombiek_painb13, 64, fnum::ad_zombiek_painb14, [] (Ent self) { qc::ad_ai_pain (self, 3.0f); }}, // $painb13
	{fnum::ad_zombiek_painb14, 65, fnum::ad_zombiek_painb15}, // $painb14
	{fnum::ad_zombiek_painb15, 66, fnum::ad_zombiek_painb16}, // $painb15
	{fnum::ad_zombiek_painb16, 67, fnum::ad_zombiek_painb17}, // $painb16
	{fnum::ad_zombiek_painb17, 68, fnum::ad_zombiek_painb18}, // $painb17
	{fnum::ad_zombiek_painb18, 69, fnum::ad_zombiek_painb19, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb18
	{fnum::ad_zombiek_painb19, 70, fnum::ad_zombiek_painb20, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb19
	{fnum::ad_zombiek_painb20, 71, fnum::ad_zombiek_painb21, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb20
	{fnum::ad_zombiek_painb21, 72, fnum::ad_zombiek_painb22, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb21
	{fnum::ad_zombiek_painb22, 73, fnum::ad_zombiek_painb23, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb22
	{fnum::ad_zombiek_painb23, 74, fnum::ad_zombiek_painb24, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb23
	{fnum::ad_zombiek_painb24, 75, fnum::ad_zombiek_painb25, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb24
	{fnum::ad_zombiek_painb25, 76, fnum::ad_zombiek_run1, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb25

	// ad/ad_mon_zombiek.qc:407
	{fnum::ad_zombiek_painc1, 77, fnum::ad_zombiek_painc2, [] (Ent self) { qc::ad_zombiek_sound (self, 4.0f); qc::ad_ai_painforward (self, 8.0f); }}, // $painc1
	{fnum::ad_zombiek_painc2, 78, fnum::ad_zombiek_painc3, [] (Ent self) { qc::ad_ai_painforward (self, 6.0f); }}, // $painc2
	{fnum::ad_zombiek_painc3, 79, fnum::ad_zombiek_painc4, [] (Ent self) { qc::ad_ai_painforward (self, 5.0f); }}, // $painc3
	{fnum::ad_zombiek_painc4, 80, fnum::ad_zombiek_painc5, [] (Ent self) { qc::ad_ai_painforward (self, 7.0f); qc::ad_zombiek_sound (self, 5.0f); }}, // $painc4
	{fnum::ad_zombiek_painc5, 81, fnum::ad_zombiek_painc6, [] (Ent self) { qc::ad_ai_painforward (self, 6.0f); }}, // $painc5
	{fnum::ad_zombiek_painc6, 82, fnum::ad_zombiek_painc7, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painc6
	{fnum::ad_zombiek_painc7, 83, fnum::ad_zombiek_painc8, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painc7
	{fnum::ad_zombiek_painc8, 84, fnum::ad_zombiek_painc9}, // $painc8
	{fnum::ad_zombiek_painc9, 85, fnum::ad_zombiek_painc10}, // $painc9
	{fnum::ad_zombiek_painc10, 86, fnum::ad_zombiek_painc11}, // $painc10
	{fnum::ad_zombiek_painc11, 87, fnum::ad_zombiek_painc12}, // $painc11
	{fnum::ad_zombiek_painc12, 88, fnum::ad_zombiek_painc13}, // $painc12
	{fnum::ad_zombiek_painc13, 89, fnum::ad_zombiek_painc14}, // $painc13
	{fnum::ad_zombiek_painc14, 90, fnum::ad_zombiek_painc15}, // $painc14
	{fnum::ad_zombiek_painc15, 91, fnum::ad_zombiek_painc16}, // $painc15
	{fnum::ad_zombiek_painc16, 92, fnum::ad_zombiek_painc17}, // $painc16
	{fnum::ad_zombiek_painc17, 93, fnum::ad_zombiek_painc18}, // $painc17
	{fnum::ad_zombiek_painc18, 94, fnum::ad_zombiek_painc19}, // $painc18
	{fnum::ad_zombiek_painc19, 95, fnum::ad_zombiek_painc20, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painc19
	{fnum::ad_zombiek_painc20, 96, fnum::ad_zombiek_painc21}, // $painc20
	{fnum::ad_zombiek_painc21, 97, fnum::ad_zombiek_run1}, // $painc21

	// ad/ad_mon_zombiek.qc:432
	{fnum::ad_zombiek_paind1, 98, fnum::ad_zombiek_paind2, ad_zombiek_paind1_act}, // $paind1
	{fnum::ad_zombiek_paind2, 99, fnum::ad_zombiek_paind3, [] (Ent self) { qc::ad_ai_painforward (self, 4.0f); }}, // $paind2
	{fnum::ad_zombiek_paind3, 100, fnum::ad_zombiek_paind4, [] (Ent self) { qc::ad_ai_painforward (self, 4.0f); }}, // $paind3
	{fnum::ad_zombiek_paind4, 101, fnum::ad_zombiek_paind5, [] (Ent self) { qc::ad_ai_painforward (self, 4.0f); }}, // $paind4
	{fnum::ad_zombiek_paind5, 102, fnum::ad_zombiek_paind6, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paind5
	{fnum::ad_zombiek_paind6, 103, fnum::ad_zombiek_paind7, [] (Ent self) { qc::ad_ai_painforward (self, 2.0f); }}, // $paind6
	{fnum::ad_zombiek_paind7, 104, fnum::ad_zombiek_paind8, [] (Ent self) { qc::ad_ai_painforward (self, 2.0f); }}, // $paind7
	{fnum::ad_zombiek_paind8, 105, fnum::ad_zombiek_paind9}, // $paind8
	{fnum::ad_zombiek_paind9, 106, fnum::ad_zombiek_paind10}, // $paind9
	{fnum::ad_zombiek_paind10, 107, fnum::ad_zombiek_paind11, [] (Ent self) { qc::ad_zombiek_sound (self, 5.0f); }}, // $paind10
	{fnum::ad_zombiek_paind11, 108, fnum::ad_zombiek_paind12, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $paind11
	{fnum::ad_zombiek_paind12, 109, fnum::ad_zombiek_paind12, [] (Ent self) { QCPP_VM (); qc::ad_zombiek_onground (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_); }}, // $paind12
	{fnum::ad_zombiek_paind13, 110, fnum::ad_zombiek_paind14}, // $paind13
	{fnum::ad_zombiek_paind14, 111, fnum::ad_zombiek_paind15}, // $paind14
	{fnum::ad_zombiek_paind15, 112, fnum::ad_zombiek_paind16}, // $paind15
	{fnum::ad_zombiek_paind16, 113, fnum::ad_zombiek_paind17}, // $paind16
	// Scrapping feet sound while standing up
	{fnum::ad_zombiek_paind17, 114, fnum::ad_zombiek_paind18, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->TRUE_); qc::ad_ai_pain (self, 1.0f); }}, // $paind17
	{fnum::ad_zombiek_paind18, 115, fnum::ad_zombiek_paind19, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind18
	{fnum::ad_zombiek_paind19, 116, fnum::ad_zombiek_paind20, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind19
	{fnum::ad_zombiek_paind20, 117, fnum::ad_zombiek_paind21, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind20
	{fnum::ad_zombiek_paind21, 118, fnum::ad_zombiek_paind22, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind21
	{fnum::ad_zombiek_paind22, 119, fnum::ad_zombiek_paind23, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $paind22
	{fnum::ad_zombiek_paind23, 120, fnum::ad_zombiek_painw10, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $paind23

	// ad/ad_mon_zombiek.qc:463
	{fnum::ad_zombiek_painw10, 86, fnum::ad_zombiek_painw11}, // $painc10
	{fnum::ad_zombiek_painw11, 87, fnum::ad_zombiek_painw12}, // $painc11
	{fnum::ad_zombiek_painw12, 88, fnum::ad_zombiek_painw13}, // $painc12
	{fnum::ad_zombiek_painw13, 89, fnum::ad_zombiek_painw14}, // $painc13
	{fnum::ad_zombiek_painw14, 90, fnum::ad_zombiek_painw15}, // $painc14
	{fnum::ad_zombiek_painw15, 91, fnum::ad_zombiek_painw16}, // $painc15
	{fnum::ad_zombiek_painw16, 92, fnum::ad_zombiek_painw17}, // $painc16
	{fnum::ad_zombiek_painw17, 93, fnum::ad_zombiek_painw18}, // $painc17
	{fnum::ad_zombiek_painw18, 94, fnum::ad_zombiek_painw19}, // $painc18
	{fnum::ad_zombiek_painw19, 95, fnum::ad_zombiek_painw20, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painc19
	{fnum::ad_zombiek_painw20, 96, fnum::ad_zombiek_painw21}, // $painc20
	{fnum::ad_zombiek_painw21, 97, fnum::ad_zombiek_run1, ad_zombiek_painw21_act}, // $painc21

	// ad/ad_mon_zombiek.qc:483
	{fnum::ad_zombiek_paine1, 121, fnum::ad_zombiek_paine2, ad_zombiek_paine1_act}, // $paine1
	{fnum::ad_zombiek_paine2, 122, fnum::ad_zombiek_paine3, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $paine2
	{fnum::ad_zombiek_paine3, 123, fnum::ad_zombiek_paine4, [] (Ent self) { qc::ad_ai_pain (self, 3.0f); }}, // $paine3
	{fnum::ad_zombiek_paine4, 124, fnum::ad_zombiek_paine5, [] (Ent self) { qc::ad_ai_pain (self, 3.0f); }}, // $paine4
	{fnum::ad_zombiek_paine5, 125, fnum::ad_zombiek_paine6, [] (Ent self) { qc::ad_ai_pain (self, 3.0f); }}, // $paine5
	{fnum::ad_zombiek_paine6, 126, fnum::ad_zombiek_paine7, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $paine6
	{fnum::ad_zombiek_paine7, 127, fnum::ad_zombiek_paine8, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $paine7
	{fnum::ad_zombiek_paine8, 128, fnum::ad_zombiek_paine9}, // $paine8
	{fnum::ad_zombiek_paine9, 129, fnum::ad_zombiek_paine10}, // $paine9
	{fnum::ad_zombiek_paine10, 130, fnum::ad_zombiek_paine11, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $paine10
	{fnum::ad_zombiek_paine11, 131, fnum::ad_zombiek_paine12, [] (Ent self) { qc::ad_zombiek_sound (self, 5.0f); }}, // $paine11
	{fnum::ad_zombiek_paine12, 132, fnum::ad_zombiek_paine12, [] (Ent self) { QCPP_VM (); qc::ad_zombiek_onground (self, G->FL_CLIENT_); }}, // $paine12
	// Scrapping feet sound while standing up
	{fnum::ad_zombiek_paine13, 133, fnum::ad_zombiek_paine14, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->TRUE_); }}, // $paine13
	{fnum::ad_zombiek_paine14, 134, fnum::ad_zombiek_paine15}, // $paine14
	{fnum::ad_zombiek_paine15, 135, fnum::ad_zombiek_paine16}, // $paine15
	{fnum::ad_zombiek_paine16, 136, fnum::ad_zombiek_paine17}, // $paine16
	{fnum::ad_zombiek_paine17, 138, fnum::ad_zombiek_paine18}, // $paine18
	{fnum::ad_zombiek_paine18, 137, fnum::ad_zombiek_paine19}, // $paine17
	{fnum::ad_zombiek_paine19, 139, fnum::ad_zombiek_paine20, ad_zombiek_paine19_act}, // $paine19
	{fnum::ad_zombiek_paine20, 140, fnum::ad_zombiek_paine21}, // $paine20
	{fnum::ad_zombiek_paine21, 141, fnum::ad_zombiek_paine22}, // $paine21
	{fnum::ad_zombiek_paine22, 142, fnum::ad_zombiek_paine23}, // $paine22
	{fnum::ad_zombiek_paine23, 143, fnum::ad_zombiek_paine24}, // $paine23
	{fnum::ad_zombiek_paine24, 144, fnum::ad_zombiek_paine25}, // $paine24
	{fnum::ad_zombiek_paine25, 145, fnum::ad_zombiek_paine26}, // $paine25
	{fnum::ad_zombiek_paine26, 146, fnum::ad_zombiek_paine27}, // $paine26
	{fnum::ad_zombiek_paine27, 147, fnum::ad_zombiek_paine28, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paine27
	{fnum::ad_zombiek_paine28, 148, fnum::ad_zombiek_paine29, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paine28
	{fnum::ad_zombiek_paine29, 149, fnum::ad_zombiek_paine30, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paine29
	{fnum::ad_zombiek_paine30, 150, fnum::ad_zombiek_paine31, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paine30
	{fnum::ad_zombiek_paine31, 151, fnum::ad_zombiek_run1, ad_zombiek_paine31_act}, // $paine31
};
// clang-format on
extern const game::FrameTable ad_mon_zombiek_frames {frames_ad_mon_zombiek, (int)Q_COUNTOF (frames_ad_mon_zombiek)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_zombiek_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_melee (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_JumpTouch ();
	QCPP_DONEG ();
}
void ad_zombiek_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_zombiek_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_wakeup ();
	QCPP_DONEG ();
}
void ad_zombiek_onground ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_onground (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_zombiek_knockdown ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_knockdown (game::self ());
	QCPP_DONEG ();
}
void ad_zombiek_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_zombiek_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombiek_die ();
	QCPP_DONEG ();
}
void ad_monster_zombiek ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_zombiek ();
	QCPP_DONEG ();
}
} // namespace qct
