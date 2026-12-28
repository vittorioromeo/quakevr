// ad_mon_dsergeant.cpp -- the game code of QuakeC's ad/ad_mon_dsergeant.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dsergeant.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_hknight.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dsergeant.h"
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
constexpr int ad_dsergeant_standA1 = 15033;
constexpr int ad_dsergeant_standA2 = 15034;
constexpr int ad_dsergeant_standA3 = 15035;
constexpr int ad_dsergeant_standA4 = 15036;
constexpr int ad_dsergeant_standA5 = 15037;
constexpr int ad_dsergeant_standA6 = 15038;
constexpr int ad_dsergeant_standA7 = 15039;
constexpr int ad_dsergeant_standA8 = 15040;
constexpr int ad_dsergeant_standA9 = 15041;
constexpr int ad_dsergeant_standA10 = 15042;
constexpr int ad_dsergeant_standA11 = 15043;
constexpr int ad_dsergeant_standA12 = 15044;
constexpr int ad_dsergeant_standB1 = 15045;
constexpr int ad_dsergeant_standB2 = 15046;
constexpr int ad_dsergeant_standB3 = 15047;
constexpr int ad_dsergeant_standB4 = 15048;
constexpr int ad_dsergeant_standB5 = 15049;
constexpr int ad_dsergeant_standB6 = 15050;
constexpr int ad_dsergeant_standB7 = 15051;
constexpr int ad_dsergeant_standB8 = 15052;
constexpr int ad_dsergeant_standB9 = 15053;
constexpr int ad_dsergeant_standB10 = 15054;
constexpr int ad_dsergeant_standB11 = 15055;
constexpr int ad_dsergeant_standB12 = 15056;
constexpr int ad_dsergeant_standB13 = 15057;
constexpr int ad_dsergeant_standB14 = 15058;
constexpr int ad_dsergeant_standB15 = 15059;
constexpr int ad_dsergeant_standB16 = 15060;
constexpr int ad_dsergeant_standB17 = 15061;
constexpr int ad_dsergeant_standB18 = 15062;
constexpr int ad_dsergeant_standB19 = 15063;
constexpr int ad_dsergeant_standB20 = 15064;
constexpr int ad_dsergeant_standB21 = 15065;
constexpr int ad_dsergeant_standB22 = 15066;
constexpr int ad_dsergeant_standB23 = 15067;
constexpr int ad_dsergeant_standB24 = 15068;
constexpr int ad_dsergeant_standC1 = 15069;
constexpr int ad_dsergeant_standC2 = 15070;
constexpr int ad_dsergeant_standC3 = 15071;
constexpr int ad_dsergeant_standC4 = 15072;
constexpr int ad_dsergeant_standC5 = 15073;
constexpr int ad_dsergeant_standC6 = 15074;
constexpr int ad_dsergeant_standC7 = 15075;
constexpr int ad_dsergeant_standC8 = 15076;
constexpr int ad_dsergeant_standC9 = 15077;
constexpr int ad_dsergeant_standC10 = 15078;
constexpr int ad_dsergeant_standC11 = 15079;
constexpr int ad_dsergeant_standC12 = 15080;
constexpr int ad_dsergeant_standC13 = 15081;
constexpr int ad_dsergeant_standC14 = 15082;
constexpr int ad_dsergeant_standC15 = 15083;
constexpr int ad_dsergeant_standC16 = 15084;
constexpr int ad_dsergeant_standC17 = 15085;
constexpr int ad_dsergeant_standC18 = 15086;
constexpr int ad_dsergeant_standC19 = 15087;
constexpr int ad_dsergeant_standC20 = 15088;
constexpr int ad_dsergeant_standC21 = 15089;
constexpr int ad_dsergeant_standC22 = 15090;
constexpr int ad_dsergeant_standC23 = 15091;
constexpr int ad_dsergeant_standC24 = 15092;
constexpr int ad_dsergeant_standD1 = 15093;
constexpr int ad_dsergeant_standD2 = 15094;
constexpr int ad_dsergeant_standD3 = 15095;
constexpr int ad_dsergeant_standD4 = 15096;
constexpr int ad_dsergeant_standD5 = 15097;
constexpr int ad_dsergeant_standD6 = 15098;
constexpr int ad_dsergeant_standD7 = 15099;
constexpr int ad_dsergeant_standD8 = 15100;
constexpr int ad_dsergeant_standD9 = 15101;
constexpr int ad_dsergeant_standD10 = 15102;
constexpr int ad_dsergeant_standD11 = 15103;
constexpr int ad_dsergeant_standD12 = 15104;
constexpr int ad_dsergeant_standD13 = 15105;
constexpr int ad_dsergeant_standD14 = 15106;
constexpr int ad_dsergeant_standD15 = 15107;
constexpr int ad_dsergeant_standD16 = 15108;
constexpr int ad_dsergeant_standD17 = 15109;
constexpr int ad_dsergeant_standD18 = 15110;
constexpr int ad_dsergeant_standD19 = 15111;
constexpr int ad_dsergeant_standD20 = 15112;
constexpr int ad_dsergeant_standD21 = 15113;
constexpr int ad_dsergeant_standD22 = 15114;
constexpr int ad_dsergeant_standD23 = 15115;
constexpr int ad_dsergeant_standD24 = 15116;
constexpr int ad_dsergeant_stand1 = 15117;
constexpr int ad_dsergeant_stand2 = 15118;
constexpr int ad_dsergeant_stand3 = 15119;
constexpr int ad_dsergeant_stand4 = 15120;
constexpr int ad_dsergeant_stand5 = 15121;
constexpr int ad_dsergeant_stand6 = 15122;
constexpr int ad_dsergeant_stand7 = 15123;
constexpr int ad_dsergeant_stand8 = 15124;
constexpr int ad_dsergeant_stand9 = 15125;
constexpr int ad_dsergeant_stand10 = 15126;
constexpr int ad_dsergeant_stand11 = 15127;
constexpr int ad_dsergeant_stand12 = 15128;
constexpr int ad_dsergeant_walk1 = 15129;
constexpr int ad_dsergeant_walk2 = 15130;
constexpr int ad_dsergeant_walk3 = 15131;
constexpr int ad_dsergeant_walk4 = 15132;
constexpr int ad_dsergeant_walk5 = 15133;
constexpr int ad_dsergeant_walk6 = 15134;
constexpr int ad_dsergeant_walk7 = 15135;
constexpr int ad_dsergeant_walk8 = 15136;
constexpr int ad_dsergeant_walk9 = 15137;
constexpr int ad_dsergeant_walk10 = 15138;
constexpr int ad_dsergeant_walk11 = 15139;
constexpr int ad_dsergeant_walk12 = 15140;
constexpr int ad_dsergeant_walk13 = 15141;
constexpr int ad_dsergeant_walk14 = 15142;
constexpr int ad_dsergeant_run1 = 15143;
constexpr int ad_dsergeant_run2 = 15144;
constexpr int ad_dsergeant_run3 = 15145;
constexpr int ad_dsergeant_run4 = 15146;
constexpr int ad_dsergeant_run5 = 15147;
constexpr int ad_dsergeant_run6 = 15148;
constexpr int ad_CheckForSergeantCharge = 15149;
constexpr int ad_dsergeant_char_b1 = 15150;
constexpr int ad_dsergeant_char_b2 = 15151;
constexpr int ad_dsergeant_char_b3 = 15152;
constexpr int ad_dsergeant_char_b4 = 15153;
constexpr int ad_dsergeant_char_b5 = 15154;
constexpr int ad_dsergeant_char_b6 = 15155;
constexpr int ad_dsergeant_char_a1 = 15156;
constexpr int ad_dsergeant_char_a2 = 15157;
constexpr int ad_dsergeant_char_a3 = 15158;
constexpr int ad_dsergeant_char_a4 = 15159;
constexpr int ad_dsergeant_char_a5 = 15160;
constexpr int ad_dsergeant_char_a6 = 15161;
constexpr int ad_dsergeant_char_a7 = 15162;
constexpr int ad_dsergeant_char_a8 = 15163;
constexpr int ad_dsergeant_char_a9 = 15164;
constexpr int ad_dsergeant_char_a10 = 15165;
constexpr int ad_dsergeant_char_a11 = 15166;
constexpr int ad_dsergeant_char_a12 = 15167;
constexpr int ad_dsergeant_charging = 15168;
constexpr int ad_dsergeant_slice1 = 15169;
constexpr int ad_dsergeant_slice2 = 15170;
constexpr int ad_dsergeant_slice3 = 15171;
constexpr int ad_dsergeant_slice4 = 15172;
constexpr int ad_dsergeant_slice5 = 15173;
constexpr int ad_dsergeant_slice6 = 15174;
constexpr int ad_dsergeant_slice7 = 15175;
constexpr int ad_dsergeant_slice8 = 15176;
constexpr int ad_dsergeant_slice9 = 15177;
constexpr int ad_dsergeant_slice10 = 15178;
constexpr int ad_dsergeant_slice11 = 15179;
constexpr int ad_dsergeant_smash1 = 15180;
constexpr int ad_dsergeant_smash3 = 15181;
constexpr int ad_dsergeant_smash4 = 15182;
constexpr int ad_dsergeant_smash5 = 15183;
constexpr int ad_dsergeant_smash6 = 15184;
constexpr int ad_dsergeant_smash7 = 15185;
constexpr int ad_dsergeant_smash8 = 15186;
constexpr int ad_dsergeant_smash9 = 15187;
constexpr int ad_dsergeant_smash10 = 15188;
constexpr int ad_dsergeant_smash11 = 15189;
constexpr int ad_dsergeant_smash12 = 15190;
constexpr int ad_dsergeant_smash13 = 15191;
constexpr int ad_dsergeant_smash14 = 15192;
constexpr int ad_dsergeant_watk1 = 15193;
constexpr int ad_dsergeant_watk2 = 15194;
constexpr int ad_dsergeant_watk3 = 15195;
constexpr int ad_dsergeant_watk4 = 15196;
constexpr int ad_dsergeant_watk5 = 15197;
constexpr int ad_dsergeant_watk6 = 15198;
constexpr int ad_dsergeant_watk7 = 15199;
constexpr int ad_dsergeant_watk8 = 15200;
constexpr int ad_dsergeant_watk9 = 15201;
constexpr int ad_dsergeant_watk10 = 15202;
constexpr int ad_dsergeant_watk11 = 15203;
constexpr int ad_dsergeant_watk12 = 15204;
constexpr int ad_dsergeant_watk13 = 15205;
constexpr int ad_dsergeant_watk14 = 15206;
constexpr int ad_dsergeant_watk15 = 15207;
constexpr int ad_dsergeant_watk16 = 15208;
constexpr int ad_dsergeant_watk17 = 15209;
constexpr int ad_dsergeant_watk18 = 15210;
constexpr int ad_dsergeant_watk19 = 15211;
constexpr int ad_dsergeant_watk20 = 15212;
constexpr int ad_dsergeant_watk21 = 15213;
constexpr int ad_dsergeant_watk22 = 15214;
constexpr int ad_dsergeant_melee = 15215;
constexpr int ad_SergMissile = 15216;
constexpr int ad_dsergeant_magicc1 = 15217;
constexpr int ad_dsergeant_magicc2 = 15218;
constexpr int ad_dsergeant_magicc3 = 15219;
constexpr int ad_dsergeant_magicc4 = 15220;
constexpr int ad_dsergeant_magicc5 = 15221;
constexpr int ad_dsergeant_magicc6 = 15222;
constexpr int ad_dsergeant_magicc7 = 15223;
constexpr int ad_dsergeant_magicc8 = 15224;
constexpr int ad_dsergeant_magicc9 = 15225;
constexpr int ad_dsergeant_magicc10 = 15226;
constexpr int ad_dsergeant_magicc11 = 15227;
constexpr int ad_dsergeant_painA1 = 15228;
constexpr int ad_dsergeant_painA2 = 15229;
constexpr int ad_dsergeant_painA3 = 15230;
constexpr int ad_dsergeant_painA4 = 15231;
constexpr int ad_dsergeant_painA5 = 15232;
constexpr int ad_dsergeant_painD1 = 15233;
constexpr int ad_dsergeant_painD2 = 15234;
constexpr int ad_dsergeant_painD3 = 15235;
constexpr int ad_dsergeant_painD4 = 15236;
constexpr int ad_dsergeant_painD5 = 15237;
constexpr int ad_dsergeant_painD6 = 15238;
constexpr int ad_dsergeant_painD7 = 15239;
constexpr int ad_dsergeant_painD8 = 15240;
constexpr int ad_dsergeant_painD9 = 15241;
constexpr int ad_dsergeant_painD10 = 15242;
constexpr int ad_dsergeant_painD11 = 15243;
constexpr int ad_dsergeant_pain = 15244;
constexpr int ad_dsergeant_die1 = 15245;
constexpr int ad_dsergeant_die2 = 15246;
constexpr int ad_dsergeant_die3 = 15247;
constexpr int ad_dsergeant_die4 = 15248;
constexpr int ad_dsergeant_die5 = 15249;
constexpr int ad_dsergeant_die6 = 15250;
constexpr int ad_dsergeant_die7 = 15251;
constexpr int ad_dsergeant_die8 = 15252;
constexpr int ad_dsergeant_die9 = 15253;
constexpr int ad_dsergeant_die10 = 15254;
constexpr int ad_dsergeant_die11 = 15255;
constexpr int ad_dsergeant_die12 = 15256;
constexpr int ad_dsergeant_dieb1 = 15257;
constexpr int ad_dsergeant_dieb2 = 15258;
constexpr int ad_dsergeant_dieb3 = 15259;
constexpr int ad_dsergeant_dieb4 = 15260;
constexpr int ad_dsergeant_dieb5 = 15261;
constexpr int ad_dsergeant_dieb6 = 15262;
constexpr int ad_dsergeant_dieb7 = 15263;
constexpr int ad_dsergeant_dieb8 = 15264;
constexpr int ad_dsergeant_dieb9 = 15265;
constexpr int ad_dsergeant_dieb10 = 15266;
constexpr int ad_dsergeant_dieb11 = 15267;
constexpr int ad_dsergeant_dieb12 = 15268;
constexpr int ad_dsergeant_dieb13 = 15269;
constexpr int ad_dsergeant_dieb14 = 15270;
constexpr int ad_dsergeant_dieb15 = 15271;
constexpr int ad_dsergeant_dieb16 = 15272;
constexpr int ad_dsergeant_dieb17 = 15273;
constexpr int ad_dsergeant_dieb18 = 15274;
constexpr int ad_dsergeant_dieb19 = 15275;
constexpr int ad_dsergeant_dieb20 = 15276;
constexpr int ad_dsergeant_die = 15277;
constexpr int ad_dsergeant_sword_sound = 15278;
constexpr int ad_dsergeant_grunt_sound = 15279;
constexpr int ad_monster_dsergeant = 15280;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_dfury_grunt2_wav {68934}; // "dknight/dfury_grunt2.wav"
constexpr game::StrImm dknight_dfury_grunt3_wav {68930}; // "dknight/dfury_grunt3.wav"
constexpr game::StrImm dknight_dfury_grunt4_wav {68931}; // "dknight/dfury_grunt4.wav"
constexpr game::StrImm dknight_dfury_leap_wav {68932}; // "dknight/dfury_leap.wav"
constexpr game::StrImm dknight_dserg_hbreath_wav {69009}; // "dknight/dserg_hbreath.wav"
constexpr game::StrImm dknight_dserg_magic_wav {69010}; // "dknight/dserg_magic.wav"
constexpr game::StrImm dknight_dserg_sight_wav {69013}; // "dknight/dserg_sight.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dknight_mdl {58022}; // "progs/h_dknight.mdl"
constexpr game::StrImm progs_mon_dsergeant_mdl {69011}; // "progs/mon_dsergeant.mdl"
constexpr game::StrImm progs_w_blueflail_mdl {69012}; // "progs/w_blueflail.mdl"
constexpr game::StrImm was_crushed_by_a_blue_flail {69014}; // " was crushed by a Blue Flail Knight\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_dsergeant.qc:158
static void ad_dsergeant_standD1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_standD1 =[ $standD1, ad_dsergeant_standD2 ] {ad_ai_stand();
	qc::ad_ai_stand ();
	// sound (self, ad_CHAN_VOICE, "dknight/dserg_hbreath.wav", 1,  ad_ATTN_IDLE);};
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dknight_dserg_hbreath_wav, 1.0f, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_dsergeant.qc:196
static void ad_dsergeant_stand12_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_stand12 =[ $stand12, ad_dsergeant_stand1 ] {
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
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
		// if (self.lip < 1) self.think = ad_dsergeant_standD1;    // Big Sigh
		if (E (G->self)->lip < 1.0f)
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standD1);
			// else if (self.lip < 2) self.think = ad_dsergeant_standC1; // Look at weapon
		}
		else if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standC1);
			// else if (self.lip < 3) self.think = ad_dsergeant_standA1; // Shoulder hunch
		}
		else if (E (G->self)->lip < 3.0f)
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standA1);
			// else self.think = ad_dsergeant_standB1;           // Look around
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dsergeant_standB1);
			// ad_ai_stand();};
		}
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_dsergeant.qc:212
static void ad_dsergeant_walk1_act (Ent)
{
	// void() ad_dsergeant_walk1 =[ $walk1,  ad_dsergeant_walk2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dsergeant.qc:229
static void ad_dsergeant_run1_act (Ent)
{
	// void() ad_dsergeant_run1 =[ $run1, ad_dsergeant_run2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (20.0f);
	qc::ad_CheckForCharge ();
}

// ad/ad_mon_dsergeant.qc:239
void ad_CheckForSergeantCharge (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckForSergeantCharge);
	float t0;
	int t1;
	// self.ad_attack_timer = time + 0.3;
	self.set (&qfields::ad_attack_timer, G->time + 0.300000012f);
	// self.height = fabs(self.origin_z - self.enemy.origin_z);
	self.set (&qfields::height, qbi::fabs (self->origin.z - E (self->enemy)->origin.z));
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (self, G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.think = self.ad_th_melee;
		self.set (&qfields::think, self->ad_th_melee);
		// };
		return;
	}
	// else if (ad_visblocked(self.enemy) || self.height > ad_MONAI_CHARGEZAXIS) {
	t0 = qc::ad_visblocked (self, self->enemy);
	t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI (self->height > G->VR_MELEE_JUMP_);
	}
	if (t0 || QF (t1))
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// self.think = ad_dsergeant_run1;
		self.set (&qfields::think, G->ad_dsergeant_run1);
	}
	// };
}

// ad/ad_mon_dsergeant.qc:257
static void ad_dsergeant_char_b1_act (Ent self)
{
	// void() ad_dsergeant_char_b1 =[ $char_b1, ad_dsergeant_char_b2 ] {ad_ai_charge(23);
	qc::ad_ai_charge (self, 23.0f);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	qc::ad_dsergeant_sword_sound (self);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:259
static void ad_dsergeant_char_b2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_b2 =[ $char_b2, ad_dsergeant_char_b3 ] {ad_ai_charge(17);
	qc::ad_ai_charge (self, 17.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:263
static void ad_dsergeant_char_b4_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_b4 =[ $char_b4, ad_dsergeant_char_b5 ] {ad_ai_charge(22);
	qc::ad_ai_charge (game::self (), 22.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_CheckForSergeantCharge (game::self ());
}

// ad/ad_mon_dsergeant.qc:265
static void ad_dsergeant_char_b5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_b5 =[ $char_b5, ad_dsergeant_char_b6 ] {ad_ai_charge(18);
	qc::ad_ai_charge (self, 18.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:272
static void ad_dsergeant_char_a1_act (Ent self)
{
	// void() ad_dsergeant_char_a1 =[ $char_a1, ad_dsergeant_char_a2 ] {ad_ai_charge(20);
	qc::ad_ai_charge (self, 20.0f);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	qc::ad_dsergeant_sword_sound (self);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:274
static void ad_dsergeant_char_a2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_a2 =[ $char_a2, ad_dsergeant_char_a3 ] {ad_ai_charge(25);
	qc::ad_ai_charge (self, 25.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:276
static void ad_dsergeant_char_a3_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_a3 =[ $char_a3, ad_dsergeant_char_a4 ] {ad_ai_charge(18);
	qc::ad_ai_charge (game::self (), 18.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_CheckForSergeantCharge (game::self ());
}

// ad/ad_mon_dsergeant.qc:280
static void ad_dsergeant_char_a5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_a5 =[ $char_a5, ad_dsergeant_char_a6 ] {ad_ai_charge(14);
	qc::ad_ai_charge (self, 14.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:284
static void ad_dsergeant_char_a7_act (Ent self)
{
	// void() ad_dsergeant_char_a7 =[ $char_a7, ad_dsergeant_char_a8 ] {ad_ai_charge(21);
	qc::ad_ai_charge (self, 21.0f);
	// ad_dsergeant_sword_sound();ad_CheckForSergeantCharge();};
	qc::ad_dsergeant_sword_sound (self);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:286
static void ad_dsergeant_char_a8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_a8 =[ $char_a8, ad_dsergeant_char_a9 ] {ad_ai_charge(13);
	qc::ad_ai_charge (self, 13.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:288
static void ad_dsergeant_char_a9_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_a9 =[ $char_a9, ad_dsergeant_char_a10] { ad_ai_charge(20);
	qc::ad_ai_charge (game::self (), 20.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_CheckForSergeantCharge();};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_CheckForSergeantCharge (game::self ());
}

// ad/ad_mon_dsergeant.qc:292
static void ad_dsergeant_char_a11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_char_a11=[ $char_a11,ad_dsergeant_char_a12] {ad_ai_charge(18);
	qc::ad_ai_charge (self, 18.0f);
	// ad_monster_footstep(ad_FALSE);ad_CheckForSergeantCharge();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_CheckForSergeantCharge (self);
}

// ad/ad_mon_dsergeant.qc:299
void ad_dsergeant_charging ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_charging);
	bool t0;
	// if (random() < 0.35) ad_dsergeant_char_a1 (); // Slow left+right swing
	t0 = qbi::random () < 0.349999994f;
	if (t0)
	{
		game::playFrame (G->ad_dsergeant_char_a1);
		// };
		return;
	}
	// else ad_dsergeant_char_b1 ();         // fast spin around head
	game::playFrame (G->ad_dsergeant_char_b1);
	// };
}

// ad/ad_mon_dsergeant.qc:313
static void ad_dsergeant_slice7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_slice7 =[ $slice9, ad_dsergeant_slice8 ] {ad_ai_charge(8);
	qc::ad_ai_charge (game::self (), 8.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
}

// ad/ad_mon_dsergeant.qc:325
static void ad_dsergeant_smash5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_smash5 =[ $smash5, ad_dsergeant_smash6 ] {ad_ai_charge(11);
	qc::ad_ai_charge (self, 11.0f);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_OVERSMASH);};
	qc::ad_dsergeant_grunt_sound (self, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_dsergeant.qc:329
static void ad_dsergeant_smash8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_smash8 =[ $smash8, ad_dsergeant_smash9 ] {ad_ai_charge(12);
	qc::ad_ai_charge (game::self (), 12.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);ad_monster_footstep(ad_FALSE);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:344
static void ad_dsergeant_watk5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_watk5 =[ $w_attack5, ad_dsergeant_watk6 ] {ad_ai_charge(0);
	qc::ad_ai_charge (self, 0.0f);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_RUNSWING);};
	qc::ad_dsergeant_grunt_sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// ad/ad_mon_dsergeant.qc:347
static void ad_dsergeant_watk7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_watk7 =[ $w_attack7, ad_dsergeant_watk8 ] {ad_ai_charge(1);
	qc::ad_ai_charge (game::self (), 1.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);ad_monster_footstep(ad_FALSE);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dsergeant.qc:355
static void ad_dsergeant_watk14_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_watk14=[ $w_attack14,ad_dsergeant_watk15] {ad_ai_charge(0);
	qc::ad_ai_charge (self, 0.0f);
	// ad_dsergeant_grunt_sound(ad_DSERG_SOUND_RUNSWING);};
	qc::ad_dsergeant_grunt_sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// ad/ad_mon_dsergeant.qc:359
static void ad_dsergeant_watk17_act (Ent)
{
	QCPP_VM ();
	// void() ad_dsergeant_watk17=[ $w_attack17,ad_dsergeant_watk18] {ad_ai_charge(1);
	qc::ad_ai_charge (game::self (), 1.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
}

// ad/ad_mon_dsergeant.qc:369
void ad_dsergeant_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_melee);
	// self.ad_meleeattack = random();
	self.set (&qfields::ad_meleeattack, qbi::random ());
	// if (self.ad_meleeattack < 0.4) ad_dsergeant_slice1 ();
	if (self->ad_meleeattack < 0.400000006f)
	{
		game::playFrame (G->ad_dsergeant_slice1, self);
		// };
		return;
	}
	// else if (self.ad_meleeattack < 0.9) ad_dsergeant_smash1 ();
	if (self->ad_meleeattack < 0.899999976f)
	{
		game::playFrame (G->ad_dsergeant_smash1, self);
		// };
		return;
	}
	// else ad_dsergeant_watk1 ();
	game::playFrame (G->ad_dsergeant_watk1, self);
	// };
}

// ad/ad_mon_dsergeant.qc:380
void ad_SergMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SergMissile);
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "dknight/dserg_magic.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::dknight_dserg_magic_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_SERGMISSILE + (ad_skill * ad_SPEED_SERGSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_PARTICLE_STYLE_SRING + (G->ad_skill * G->VR_MELEE_JUMP_));
	// ad_Launch_HomingMissile (self.ad_attack_offset, '0 0 10', ad_CT_PROJ_SERG, self.ad_attack_speed);
	qc::ad_Launch_HomingMissile (self, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 10.0f), G->ad_CT_PROJ_SERG, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dsergeant.qc:396
static void ad_dsergeant_magicc1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dsergeant_magicc1 =[ $magicc2, ad_dsergeant_magicc2 ] {ad_ai_face();
	float t0;
	qc::ad_ai_face (self);
	// ad_SUB_AttackFinished (2 + random()*2);
	t0 = qbi::random () * 2.0f;
	qc::ad_SUB_AttackFinished (self, 2.0f + t0);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// };
}

// ad/ad_mon_dsergeant.qc:433
void ad_dsergeant_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// if (random() < 0.85) ad_dsergeant_painA1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				game::playFrame (G->ad_dsergeant_painA1);
				// else {
				return;
			}
			// ad_dsergeant_painD1 ();     // Cool stumble
			game::playFrame (G->ad_dsergeant_painD1);
			// self.ad_pain_finished = time + 2;   // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_dsergeant_painD1 ();
			game::playFrame (G->ad_dsergeant_painD1);
		}
		// };
	}
}

// ad/ad_mon_dsergeant.qc:461
static void ad_dsergeant_die3_act (Ent)
{
	// void() ad_dsergeant_die3 =[ $death3, ad_dsergeant_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dsergeant.qc:498
void ad_dsergeant_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "hknight/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::hknight_death1_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dsergeant_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dsergeant_die1);
			// };
			return;
		}
		// else ad_dsergeant_dieb1 ();
		game::playFrame (G->ad_dsergeant_dieb1);
	}
	// };
}

// ad/ad_mon_dsergeant.qc:512
void ad_dsergeant_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_sword_sound);
	// self.ad_meleecontact = ad_TRUE;
	self.set (&qfields::ad_meleecontact, G->TRUE_);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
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
	// };
}

// ad/ad_mon_dsergeant.qc:523
void ad_dsergeant_grunt_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dsergeant_grunt_sound);
	float t0;
	// if (ad_soundtype == ad_DSERG_SOUND_SIDESWING)
	if (ad_soundtype == G->TRUE_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt2.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt2_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == ad_DSERG_SOUND_OVERSMASH)
	if (ad_soundtype == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_leap.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_leap_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// self.ad_weaponswitch = 0.6 + random()*0.4;
	t0 = qbi::random () * 0.400000006f;
	self.set (&qfields::ad_weaponswitch, 0.600000024f + t0);
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt3.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt3_wav, self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt4.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt4_wav, self->ad_weaponswitch, G->TRUE_);
	// };
}

// ad/ad_mon_dsergeant.qc:539
void ad_monster_dsergeant ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dsergeant);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dsergeant.mdl";   // Blue badass!
	self.set (&qfields::mdl, qstr::progs_mon_dsergeant_mdl);
	// self.ad_headmdl = "progs/h_dknight.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_dknight_mdl);
	// self.ad_gib1mdl = "progs/w_blueflail.mdl";   // Unique weapon
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_blueflail_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_SERG);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SERG));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_gib2skin = self.ad_gib3skin = 3;    // Sergeant skin
	self.set (&qfields::ad_gib3skin, 3.0f);
	self.set (&qfields::ad_gib2skin, 3.0f);
	// self.ad_gib1sound = ad_GIB_IMPACT_CHAIN;
	self.set (&qfields::ad_gib1sound, G->IID_V_SPHERE_);
	// self.ad_idle_sound = "hknight/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("dknight/dserg_hbreath.wav"); // Special long sigh (idle animation)
	bi::precache_sound (qstr::dknight_dserg_hbreath_wav);
	// precache_sound ("dknight/dserg_magic.wav");  // New Spike ball launch sound
	bi::precache_sound (qstr::dknight_dserg_magic_wav);
	// precache_sound ("hknight/death1.wav");
	bi::precache_sound (qstr::hknight_death1_wav);
	// self.ad_pain_sound = "hknight/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_sight_sound = "dknight/dserg_sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::dknight_dserg_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY2;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY2));
	// precache_sound (self.ad_meleehitsound);
	bi::precache_sound (self->ad_meleehitsound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// precache_sound ("dknight/dfury_grunt2.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt2_wav);
	// precache_sound ("dknight/dfury_grunt3.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt3_wav);
	// precache_sound ("dknight/dfury_grunt4.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt4_wav);
	// precache_sound ("dknight/dfury_leap.wav");
	bi::precache_sound (qstr::dknight_dfury_leap_wav);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_SHALGRN); // Green voreball
		bi::precache_model (Str (G->ad_MODEL_PROJ_SHALGRN));
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 400;  // Shalrath level
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 400.0f);
	}
	// self.ad_gibhealth = -60;
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 80;    // Take a lot to go into pain
	self.set (&qfields::ad_pain_flinch, 80.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // Shambler like pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 2; // Double damage to other monsters
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy Player feet
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	self.set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '0 0 10';
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was crushed by a Blue Flail Knight\n";
	self.set (&qfields::ad_deathstring, qstr::was_crushed_by_a_blue_flail);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DSergeantCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DSergeantCheckAttack);
	// self.ad_th_stand = ad_dsergeant_stand1;
	self.set (&qfields::ad_th_stand, G->ad_dsergeant_stand1);
	// self.ad_th_walk = ad_dsergeant_walk1;
	self.set (&qfields::ad_th_walk, G->ad_dsergeant_walk1);
	// self.ad_th_run = ad_dsergeant_run1;
	self.set (&qfields::ad_th_run, G->ad_dsergeant_run1);
	// self.ad_th_melee = ad_dsergeant_melee;
	self.set (&qfields::ad_th_melee, G->ad_dsergeant_melee);
	// self.ad_th_missile = ad_dsergeant_magicc1;
	self.set (&qfields::ad_th_missile, G->ad_dsergeant_magicc1);
	// self.ad_th_pain = ad_dsergeant_pain;
	self.set (&qfields::ad_th_pain, G->ad_dsergeant_pain);
	// self.ad_th_die = ad_dsergeant_die;
	self.set (&qfields::ad_th_die, G->ad_dsergeant_die);
	// self.ad_th_charge = ad_dsergeant_charging;
	self.set (&qfields::ad_th_charge, G->ad_dsergeant_charging);
	// self.ad_meleeattack = rint(random()*3); // randomize last melee attack
	self.set (&qfields::ad_meleeattack, qbi::rint (qbi::random () * 3.0f));
	// self.ad_classtype = ad_CT_MONDSERG;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDSERG);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dsergeant[] = {
	// ad/ad_mon_dsergeant.qc:91
	{fnum::ad_dsergeant_standA1, 12, fnum::ad_dsergeant_standA2, [] (Ent) { qc::ad_ai_stand (); }}, // $standA1
	{fnum::ad_dsergeant_standA2, 13, fnum::ad_dsergeant_standA3, [] (Ent) { qc::ad_ai_stand (); }}, // $standA2
	{fnum::ad_dsergeant_standA3, 14, fnum::ad_dsergeant_standA4, [] (Ent) { qc::ad_ai_stand (); }}, // $standA3
	{fnum::ad_dsergeant_standA4, 15, fnum::ad_dsergeant_standA5, [] (Ent) { qc::ad_ai_stand (); }}, // $standA4
	{fnum::ad_dsergeant_standA5, 16, fnum::ad_dsergeant_standA6, [] (Ent) { qc::ad_ai_stand (); }}, // $standA5
	{fnum::ad_dsergeant_standA6, 17, fnum::ad_dsergeant_standA7, [] (Ent) { qc::ad_ai_stand (); }}, // $standA6
	{fnum::ad_dsergeant_standA7, 18, fnum::ad_dsergeant_standA8, [] (Ent) { qc::ad_ai_stand (); }}, // $standA7
	{fnum::ad_dsergeant_standA8, 19, fnum::ad_dsergeant_standA9, [] (Ent) { qc::ad_ai_stand (); }}, // $standA8
	{fnum::ad_dsergeant_standA9, 20, fnum::ad_dsergeant_standA10, [] (Ent) { qc::ad_ai_stand (); }}, // $standA9
	{fnum::ad_dsergeant_standA10, 21, fnum::ad_dsergeant_standA11, [] (Ent) { qc::ad_ai_stand (); }}, // $standA10
	{fnum::ad_dsergeant_standA11, 22, fnum::ad_dsergeant_standA12, [] (Ent) { qc::ad_ai_stand (); }}, // $standA11
	{fnum::ad_dsergeant_standA12, 23, fnum::ad_dsergeant_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standA12

	// ad/ad_mon_dsergeant.qc:105
	{fnum::ad_dsergeant_standB1, 24, fnum::ad_dsergeant_standB2, [] (Ent) { qc::ad_ai_stand (); }}, // $standB1
	{fnum::ad_dsergeant_standB2, 25, fnum::ad_dsergeant_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $standB2
	{fnum::ad_dsergeant_standB3, 26, fnum::ad_dsergeant_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $standB3
	{fnum::ad_dsergeant_standB4, 27, fnum::ad_dsergeant_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $standB4
	{fnum::ad_dsergeant_standB5, 28, fnum::ad_dsergeant_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $standB5
	{fnum::ad_dsergeant_standB6, 29, fnum::ad_dsergeant_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $standB6
	{fnum::ad_dsergeant_standB7, 30, fnum::ad_dsergeant_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $standB7
	{fnum::ad_dsergeant_standB8, 31, fnum::ad_dsergeant_standB9, [] (Ent) { qc::ad_ai_stand (); }}, // $standB8
	{fnum::ad_dsergeant_standB9, 32, fnum::ad_dsergeant_standB10, [] (Ent) { qc::ad_ai_stand (); }}, // $standB9
	{fnum::ad_dsergeant_standB10, 33, fnum::ad_dsergeant_standB11, [] (Ent) { qc::ad_ai_stand (); }}, // $standB10
	{fnum::ad_dsergeant_standB11, 34, fnum::ad_dsergeant_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $standB11
	{fnum::ad_dsergeant_standB12, 35, fnum::ad_dsergeant_standB13, [] (Ent) { qc::ad_ai_stand (); }}, // $standB12
	{fnum::ad_dsergeant_standB13, 36, fnum::ad_dsergeant_standB14, [] (Ent) { qc::ad_ai_stand (); }}, // $standB13
	{fnum::ad_dsergeant_standB14, 37, fnum::ad_dsergeant_standB15, [] (Ent) { qc::ad_ai_stand (); }}, // $standB14
	{fnum::ad_dsergeant_standB15, 38, fnum::ad_dsergeant_standB16, [] (Ent) { qc::ad_ai_stand (); }}, // $standB15
	{fnum::ad_dsergeant_standB16, 39, fnum::ad_dsergeant_standB17, [] (Ent) { qc::ad_ai_stand (); }}, // $standB16
	{fnum::ad_dsergeant_standB17, 40, fnum::ad_dsergeant_standB18, [] (Ent) { qc::ad_ai_stand (); }}, // $standB17
	{fnum::ad_dsergeant_standB18, 41, fnum::ad_dsergeant_standB19, [] (Ent) { qc::ad_ai_stand (); }}, // $standB18
	{fnum::ad_dsergeant_standB19, 42, fnum::ad_dsergeant_standB20, [] (Ent) { qc::ad_ai_stand (); }}, // $standB19
	{fnum::ad_dsergeant_standB20, 43, fnum::ad_dsergeant_standB21, [] (Ent) { qc::ad_ai_stand (); }}, // $standB20
	{fnum::ad_dsergeant_standB21, 44, fnum::ad_dsergeant_standB22, [] (Ent) { qc::ad_ai_stand (); }}, // $standB21
	{fnum::ad_dsergeant_standB22, 45, fnum::ad_dsergeant_standB23, [] (Ent) { qc::ad_ai_stand (); }}, // $standB22
	{fnum::ad_dsergeant_standB23, 46, fnum::ad_dsergeant_standB24, [] (Ent) { qc::ad_ai_stand (); }}, // $standB23
	{fnum::ad_dsergeant_standB24, 47, fnum::ad_dsergeant_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standB24

	// ad/ad_mon_dsergeant.qc:131
	{fnum::ad_dsergeant_standC1, 48, fnum::ad_dsergeant_standC2, [] (Ent) { qc::ad_ai_stand (); }}, // $standC1
	{fnum::ad_dsergeant_standC2, 49, fnum::ad_dsergeant_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $standC2
	{fnum::ad_dsergeant_standC3, 50, fnum::ad_dsergeant_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $standC3
	{fnum::ad_dsergeant_standC4, 51, fnum::ad_dsergeant_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $standC4
	{fnum::ad_dsergeant_standC5, 52, fnum::ad_dsergeant_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $standC5
	{fnum::ad_dsergeant_standC6, 53, fnum::ad_dsergeant_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $standC6
	{fnum::ad_dsergeant_standC7, 54, fnum::ad_dsergeant_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $standC7
	{fnum::ad_dsergeant_standC8, 55, fnum::ad_dsergeant_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $standC8
	{fnum::ad_dsergeant_standC9, 56, fnum::ad_dsergeant_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $standC9
	{fnum::ad_dsergeant_standC10, 57, fnum::ad_dsergeant_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $standC10
	{fnum::ad_dsergeant_standC11, 58, fnum::ad_dsergeant_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $standC11
	{fnum::ad_dsergeant_standC12, 59, fnum::ad_dsergeant_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $standC12
	{fnum::ad_dsergeant_standC13, 60, fnum::ad_dsergeant_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $standC13
	{fnum::ad_dsergeant_standC14, 61, fnum::ad_dsergeant_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $standC14
	{fnum::ad_dsergeant_standC15, 62, fnum::ad_dsergeant_standC16, [] (Ent) { qc::ad_ai_stand (); }}, // $standC15
	{fnum::ad_dsergeant_standC16, 63, fnum::ad_dsergeant_standC17, [] (Ent) { qc::ad_ai_stand (); }}, // $standC16
	{fnum::ad_dsergeant_standC17, 64, fnum::ad_dsergeant_standC18, [] (Ent) { qc::ad_ai_stand (); }}, // $standC17
	{fnum::ad_dsergeant_standC18, 65, fnum::ad_dsergeant_standC19, [] (Ent) { qc::ad_ai_stand (); }}, // $standC18
	{fnum::ad_dsergeant_standC19, 66, fnum::ad_dsergeant_standC20, [] (Ent) { qc::ad_ai_stand (); }}, // $standC19
	{fnum::ad_dsergeant_standC20, 67, fnum::ad_dsergeant_standC21, [] (Ent) { qc::ad_ai_stand (); }}, // $standC20
	{fnum::ad_dsergeant_standC21, 68, fnum::ad_dsergeant_standC22, [] (Ent) { qc::ad_ai_stand (); }}, // $standC21
	{fnum::ad_dsergeant_standC22, 69, fnum::ad_dsergeant_standC23, [] (Ent) { qc::ad_ai_stand (); }}, // $standC22
	{fnum::ad_dsergeant_standC23, 70, fnum::ad_dsergeant_standC24, [] (Ent) { qc::ad_ai_stand (); }}, // $standC23
	{fnum::ad_dsergeant_standC24, 71, fnum::ad_dsergeant_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standC24

	// ad/ad_mon_dsergeant.qc:158
	{fnum::ad_dsergeant_standD1, 72, fnum::ad_dsergeant_standD2, ad_dsergeant_standD1_act}, // $standD1
	{fnum::ad_dsergeant_standD2, 73, fnum::ad_dsergeant_standD3, [] (Ent) { qc::ad_ai_stand (); }}, // $standD2
	{fnum::ad_dsergeant_standD3, 75, fnum::ad_dsergeant_standD4, [] (Ent) { qc::ad_ai_stand (); }}, // $standD4
	{fnum::ad_dsergeant_standD4, 77, fnum::ad_dsergeant_standD5, [] (Ent) { qc::ad_ai_stand (); }}, // $standD6
	{fnum::ad_dsergeant_standD5, 79, fnum::ad_dsergeant_standD6, [] (Ent) { qc::ad_ai_stand (); }}, // $standD8
	{fnum::ad_dsergeant_standD6, 80, fnum::ad_dsergeant_standD7, [] (Ent) { qc::ad_ai_stand (); }}, // $standD9
	{fnum::ad_dsergeant_standD7, 81, fnum::ad_dsergeant_standD8, [] (Ent) { qc::ad_ai_stand (); }}, // $standD10
	{fnum::ad_dsergeant_standD8, 82, fnum::ad_dsergeant_standD9, [] (Ent) { qc::ad_ai_stand (); }}, // $standD11
	{fnum::ad_dsergeant_standD9, 83, fnum::ad_dsergeant_standD10, [] (Ent) { qc::ad_ai_stand (); }}, // $standD12
	{fnum::ad_dsergeant_standD10, 84, fnum::ad_dsergeant_standD11, [] (Ent) { qc::ad_ai_stand (); }}, // $standD13
	{fnum::ad_dsergeant_standD11, 85, fnum::ad_dsergeant_standD12, [] (Ent) { qc::ad_ai_stand (); }}, // $standD14
	{fnum::ad_dsergeant_standD12, 86, fnum::ad_dsergeant_standD13, [] (Ent) { qc::ad_ai_stand (); }}, // $standD15
	{fnum::ad_dsergeant_standD13, 87, fnum::ad_dsergeant_standD14, [] (Ent) { qc::ad_ai_stand (); }}, // $standD16
	{fnum::ad_dsergeant_standD14, 88, fnum::ad_dsergeant_standD15, [] (Ent) { qc::ad_ai_stand (); }}, // $standD17
	{fnum::ad_dsergeant_standD15, 90, fnum::ad_dsergeant_standD16, [] (Ent) { qc::ad_ai_stand (); }}, // $standD19
	{fnum::ad_dsergeant_standD16, 92, fnum::ad_dsergeant_standD17, [] (Ent) { qc::ad_ai_stand (); }}, // $standD21
	{fnum::ad_dsergeant_standD17, 94, fnum::ad_dsergeant_standD18, [] (Ent) { qc::ad_ai_stand (); }}, // $standD23
	{fnum::ad_dsergeant_standD18, 95, fnum::ad_dsergeant_standD19, [] (Ent) { qc::ad_ai_stand (); }}, // $standD24
	{fnum::ad_dsergeant_standD19, 96, fnum::ad_dsergeant_standD20, [] (Ent) { qc::ad_ai_stand (); }}, // $standD25
	{fnum::ad_dsergeant_standD20, 97, fnum::ad_dsergeant_standD21, [] (Ent) { qc::ad_ai_stand (); }}, // $standD26
	{fnum::ad_dsergeant_standD21, 98, fnum::ad_dsergeant_standD22, [] (Ent) { qc::ad_ai_stand (); }}, // $standD27
	{fnum::ad_dsergeant_standD22, 99, fnum::ad_dsergeant_standD23, [] (Ent) { qc::ad_ai_stand (); }}, // $standD28
	{fnum::ad_dsergeant_standD23, 100, fnum::ad_dsergeant_standD24, [] (Ent) { qc::ad_ai_stand (); }}, // $standD29
	{fnum::ad_dsergeant_standD24, 101, fnum::ad_dsergeant_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standD30

	// ad/ad_mon_dsergeant.qc:185
	{fnum::ad_dsergeant_stand1, 0, fnum::ad_dsergeant_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dsergeant_stand2, 1, fnum::ad_dsergeant_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dsergeant_stand3, 2, fnum::ad_dsergeant_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dsergeant_stand4, 3, fnum::ad_dsergeant_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dsergeant_stand5, 4, fnum::ad_dsergeant_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dsergeant_stand6, 5, fnum::ad_dsergeant_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dsergeant_stand7, 6, fnum::ad_dsergeant_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dsergeant_stand8, 7, fnum::ad_dsergeant_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dsergeant_stand9, 8, fnum::ad_dsergeant_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_dsergeant_stand10, 9, fnum::ad_dsergeant_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_dsergeant_stand11, 10, fnum::ad_dsergeant_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_dsergeant_stand12, 11, fnum::ad_dsergeant_stand1, ad_dsergeant_stand12_act}, // $stand12

	// ad/ad_mon_dsergeant.qc:212
	{fnum::ad_dsergeant_walk1, 103, fnum::ad_dsergeant_walk2, ad_dsergeant_walk1_act}, // $walk1
	{fnum::ad_dsergeant_walk2, 104, fnum::ad_dsergeant_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dsergeant_walk3, 105, fnum::ad_dsergeant_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dsergeant_walk4, 106, fnum::ad_dsergeant_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dsergeant_walk5, 107, fnum::ad_dsergeant_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dsergeant_walk6, 108, fnum::ad_dsergeant_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dsergeant_walk7, 109, fnum::ad_dsergeant_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dsergeant_walk8, 110, fnum::ad_dsergeant_walk9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_dsergeant_walk9, 111, fnum::ad_dsergeant_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dsergeant_walk10, 112, fnum::ad_dsergeant_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dsergeant_walk11, 113, fnum::ad_dsergeant_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dsergeant_walk12, 114, fnum::ad_dsergeant_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dsergeant_walk13, 115, fnum::ad_dsergeant_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dsergeant_walk14, 116, fnum::ad_dsergeant_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14

	// ad/ad_mon_dsergeant.qc:229
	{fnum::ad_dsergeant_run1, 117, fnum::ad_dsergeant_run2, ad_dsergeant_run1_act}, // $run1
	{fnum::ad_dsergeant_run2, 118, fnum::ad_dsergeant_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run2
	{fnum::ad_dsergeant_run3, 119, fnum::ad_dsergeant_run4, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run3
	{fnum::ad_dsergeant_run4, 120, fnum::ad_dsergeant_run5, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run4
	{fnum::ad_dsergeant_run5, 121, fnum::ad_dsergeant_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run5
	{fnum::ad_dsergeant_run6, 122, fnum::ad_dsergeant_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run6

	// ad/ad_mon_dsergeant.qc:257
	{fnum::ad_dsergeant_char_b1, 217, fnum::ad_dsergeant_char_b2, ad_dsergeant_char_b1_act}, // $char_b1
	{fnum::ad_dsergeant_char_b2, 218, fnum::ad_dsergeant_char_b3, ad_dsergeant_char_b2_act}, // $char_b2
	{fnum::ad_dsergeant_char_b3, 219, fnum::ad_dsergeant_char_b4, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); qc::ad_CheckForSergeantCharge (self); }}, // $char_b3
	{fnum::ad_dsergeant_char_b4, 220, fnum::ad_dsergeant_char_b5, ad_dsergeant_char_b4_act}, // $char_b4
	{fnum::ad_dsergeant_char_b5, 221, fnum::ad_dsergeant_char_b6, ad_dsergeant_char_b5_act}, // $char_b5
	{fnum::ad_dsergeant_char_b6, 222, fnum::ad_dsergeant_char_b1, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); qc::ad_CheckForSergeantCharge (self); }}, // $char_b6

	// ad/ad_mon_dsergeant.qc:272
	{fnum::ad_dsergeant_char_a1, 205, fnum::ad_dsergeant_char_a2, ad_dsergeant_char_a1_act}, // $char_a1
	{fnum::ad_dsergeant_char_a2, 206, fnum::ad_dsergeant_char_a3, ad_dsergeant_char_a2_act}, // $char_a2
	{fnum::ad_dsergeant_char_a3, 207, fnum::ad_dsergeant_char_a4, ad_dsergeant_char_a3_act}, // $char_a3
	{fnum::ad_dsergeant_char_a4, 208, fnum::ad_dsergeant_char_a5, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); qc::ad_CheckForSergeantCharge (self); }}, // $char_a4
	{fnum::ad_dsergeant_char_a5, 209, fnum::ad_dsergeant_char_a6, ad_dsergeant_char_a5_act}, // $char_a5
	{fnum::ad_dsergeant_char_a6, 210, fnum::ad_dsergeant_char_a7, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_CheckForSergeantCharge (self); }}, // $char_a6
	{fnum::ad_dsergeant_char_a7, 211, fnum::ad_dsergeant_char_a8, ad_dsergeant_char_a7_act}, // $char_a7
	{fnum::ad_dsergeant_char_a8, 212, fnum::ad_dsergeant_char_a9, ad_dsergeant_char_a8_act}, // $char_a8
	{fnum::ad_dsergeant_char_a9, 213, fnum::ad_dsergeant_char_a10, ad_dsergeant_char_a9_act}, // $char_a9
	{fnum::ad_dsergeant_char_a10, 214, fnum::ad_dsergeant_char_a11, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_CheckForSergeantCharge (self); }}, // $char_a10
	{fnum::ad_dsergeant_char_a11, 215, fnum::ad_dsergeant_char_a12, ad_dsergeant_char_a11_act}, // $char_a11
	{fnum::ad_dsergeant_char_a12, 216, fnum::ad_dsergeant_char_b1, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); qc::ad_CheckForSergeantCharge (self); }}, // $char_a12

	// ad/ad_mon_dsergeant.qc:306
	{fnum::ad_dsergeant_slice1, 124, fnum::ad_dsergeant_slice2, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $slice2
	{fnum::ad_dsergeant_slice2, 126, fnum::ad_dsergeant_slice3, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 6.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $slice4
	{fnum::ad_dsergeant_slice3, 127, fnum::ad_dsergeant_slice4, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $slice5
	{fnum::ad_dsergeant_slice4, 128, fnum::ad_dsergeant_slice5, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 4.0f); qc::ad_dsergeant_grunt_sound (self, G->TRUE_); }}, // $slice6
	{fnum::ad_dsergeant_slice5, 129, fnum::ad_dsergeant_slice6, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 7.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $slice7
	{fnum::ad_dsergeant_slice6, 130, fnum::ad_dsergeant_slice7, [] (Ent self) { qc::ad_ai_charge (self, 15.0f); qc::ad_dsergeant_sword_sound (self); }}, // $slice8
	{fnum::ad_dsergeant_slice7, 131, fnum::ad_dsergeant_slice8, ad_dsergeant_slice7_act}, // $slice9
	{fnum::ad_dsergeant_slice8, 132, fnum::ad_dsergeant_slice9, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 2.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $slice10
	{fnum::ad_dsergeant_slice9, 133, fnum::ad_dsergeant_slice10, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $slice11
	{fnum::ad_dsergeant_slice10, 135, fnum::ad_dsergeant_slice11, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 0.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $slice13
	{fnum::ad_dsergeant_slice11, 136, fnum::ad_dsergeant_run1, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $slice14

	// ad/ad_mon_dsergeant.qc:322
	{fnum::ad_dsergeant_smash1, 139, fnum::ad_dsergeant_smash3, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash2
	{fnum::ad_dsergeant_smash3, 140, fnum::ad_dsergeant_smash4, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $smash3
	{fnum::ad_dsergeant_smash4, 141, fnum::ad_dsergeant_smash5, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 9.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $smash4
	{fnum::ad_dsergeant_smash5, 142, fnum::ad_dsergeant_smash6, ad_dsergeant_smash5_act}, // $smash5
	{fnum::ad_dsergeant_smash6, 143, fnum::ad_dsergeant_smash7, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); qc::ad_dsergeant_sword_sound (self); }}, // $smash6
	{fnum::ad_dsergeant_smash7, 144, fnum::ad_dsergeant_smash8, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $smash7
	{fnum::ad_dsergeant_smash8, 145, fnum::ad_dsergeant_smash9, ad_dsergeant_smash8_act}, // $smash8
	{fnum::ad_dsergeant_smash9, 146, fnum::ad_dsergeant_smash10, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $smash9
	{fnum::ad_dsergeant_smash10, 147, fnum::ad_dsergeant_smash11, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $smash10
	{fnum::ad_dsergeant_smash11, 148, fnum::ad_dsergeant_smash12, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash11
	{fnum::ad_dsergeant_smash12, 149, fnum::ad_dsergeant_smash13, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash12
	{fnum::ad_dsergeant_smash13, 150, fnum::ad_dsergeant_smash14, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash13
	{fnum::ad_dsergeant_smash14, 151, fnum::ad_dsergeant_run1, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash14

	// ad/ad_mon_dsergeant.qc:340
	{fnum::ad_dsergeant_watk1, 153, fnum::ad_dsergeant_watk2, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $w_attack1
	{fnum::ad_dsergeant_watk2, 154, fnum::ad_dsergeant_watk3, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 0.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $w_attack2
	{fnum::ad_dsergeant_watk3, 155, fnum::ad_dsergeant_watk4, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack3
	{fnum::ad_dsergeant_watk4, 156, fnum::ad_dsergeant_watk5, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_dsergeant_sword_sound (self); }}, // $w_attack4
	{fnum::ad_dsergeant_watk5, 157, fnum::ad_dsergeant_watk6, ad_dsergeant_watk5_act}, // $w_attack5
	{fnum::ad_dsergeant_watk6, 158, fnum::ad_dsergeant_watk7, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack6
	{fnum::ad_dsergeant_watk7, 159, fnum::ad_dsergeant_watk8, ad_dsergeant_watk7_act}, // $w_attack7
	{fnum::ad_dsergeant_watk8, 160, fnum::ad_dsergeant_watk9, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $w_attack8
	{fnum::ad_dsergeant_watk9, 161, fnum::ad_dsergeant_watk10, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $w_attack9
	{fnum::ad_dsergeant_watk10, 162, fnum::ad_dsergeant_watk11, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $w_attack10
	{fnum::ad_dsergeant_watk11, 163, fnum::ad_dsergeant_watk12, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $w_attack11
	{fnum::ad_dsergeant_watk12, 164, fnum::ad_dsergeant_watk13, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $w_attack12
	{fnum::ad_dsergeant_watk13, 165, fnum::ad_dsergeant_watk14, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack13
	{fnum::ad_dsergeant_watk14, 166, fnum::ad_dsergeant_watk15, ad_dsergeant_watk14_act}, // $w_attack14
	{fnum::ad_dsergeant_watk15, 167, fnum::ad_dsergeant_watk16, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_dsergeant_sword_sound (self); }}, // $w_attack15
	{fnum::ad_dsergeant_watk16, 168, fnum::ad_dsergeant_watk17, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 1.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $w_attack16
	{fnum::ad_dsergeant_watk17, 169, fnum::ad_dsergeant_watk18, ad_dsergeant_watk17_act}, // $w_attack17
	{fnum::ad_dsergeant_watk18, 170, fnum::ad_dsergeant_watk19, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $w_attack18
	{fnum::ad_dsergeant_watk19, 171, fnum::ad_dsergeant_watk20, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $w_attack19
	{fnum::ad_dsergeant_watk20, 172, fnum::ad_dsergeant_watk21, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $w_attack20
	{fnum::ad_dsergeant_watk21, 173, fnum::ad_dsergeant_watk22, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $w_attack21
	{fnum::ad_dsergeant_watk22, 174, fnum::ad_dsergeant_run1, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $w_attack22

	// ad/ad_mon_dsergeant.qc:396
	{fnum::ad_dsergeant_magicc1, 176, fnum::ad_dsergeant_magicc2, ad_dsergeant_magicc1_act}, // $magicc2
	{fnum::ad_dsergeant_magicc2, 177, fnum::ad_dsergeant_magicc3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc3
	{fnum::ad_dsergeant_magicc3, 178, fnum::ad_dsergeant_magicc4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc4
	{fnum::ad_dsergeant_magicc4, 179, fnum::ad_dsergeant_magicc5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc5
	{fnum::ad_dsergeant_magicc5, 180, fnum::ad_dsergeant_magicc6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc6
	{fnum::ad_dsergeant_magicc6, 181, fnum::ad_dsergeant_magicc7, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc7
	{fnum::ad_dsergeant_magicc7, 182, fnum::ad_dsergeant_magicc8, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc8
	{fnum::ad_dsergeant_magicc8, 183, fnum::ad_dsergeant_magicc9, [] (Ent self) { qc::ad_SergMissile (self); }}, // $magicc9
	{fnum::ad_dsergeant_magicc9, 185, fnum::ad_dsergeant_magicc10, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc11
	{fnum::ad_dsergeant_magicc10, 186, fnum::ad_dsergeant_magicc11, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc12
	{fnum::ad_dsergeant_magicc11, 187, fnum::ad_dsergeant_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc13

	// ad/ad_mon_dsergeant.qc:413
	{fnum::ad_dsergeant_painA1, 189, fnum::ad_dsergeant_painA2}, // $painA1
	{fnum::ad_dsergeant_painA2, 190, fnum::ad_dsergeant_painA3}, // $painA2
	{fnum::ad_dsergeant_painA3, 191, fnum::ad_dsergeant_painA4}, // $painA3
	{fnum::ad_dsergeant_painA4, 192, fnum::ad_dsergeant_painA5}, // $painA4
	{fnum::ad_dsergeant_painA5, 193, fnum::ad_dsergeant_run1}, // $painA5

	// ad/ad_mon_dsergeant.qc:420
	{fnum::ad_dsergeant_painD1, 194, fnum::ad_dsergeant_painD2}, // $painD1
	{fnum::ad_dsergeant_painD2, 195, fnum::ad_dsergeant_painD3}, // $painD2
	{fnum::ad_dsergeant_painD3, 196, fnum::ad_dsergeant_painD4}, // $painD3
	{fnum::ad_dsergeant_painD4, 197, fnum::ad_dsergeant_painD5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD4
	{fnum::ad_dsergeant_painD5, 198, fnum::ad_dsergeant_painD6}, // $painD5
	{fnum::ad_dsergeant_painD6, 199, fnum::ad_dsergeant_painD7}, // $painD6
	{fnum::ad_dsergeant_painD7, 200, fnum::ad_dsergeant_painD8}, // $painD7
	{fnum::ad_dsergeant_painD8, 201, fnum::ad_dsergeant_painD9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD8
	{fnum::ad_dsergeant_painD9, 202, fnum::ad_dsergeant_painD10}, // $painD9
	{fnum::ad_dsergeant_painD10, 203, fnum::ad_dsergeant_painD11}, // $painD10
	{fnum::ad_dsergeant_painD11, 204, fnum::ad_dsergeant_run1}, // $painD11

	// ad/ad_mon_dsergeant.qc:459
	{fnum::ad_dsergeant_die1, 223, fnum::ad_dsergeant_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_dsergeant_die2, 224, fnum::ad_dsergeant_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_dsergeant_die3, 225, fnum::ad_dsergeant_die4, ad_dsergeant_die3_act}, // $death3
	{fnum::ad_dsergeant_die4, 226, fnum::ad_dsergeant_die5}, // $death4
	{fnum::ad_dsergeant_die5, 227, fnum::ad_dsergeant_die6}, // $death5
	{fnum::ad_dsergeant_die6, 228, fnum::ad_dsergeant_die7, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_CHAIN), 1.0f, G->TRUE_); }}, // $death6
	{fnum::ad_dsergeant_die7, 229, fnum::ad_dsergeant_die8}, // $death7
	{fnum::ad_dsergeant_die8, 230, fnum::ad_dsergeant_die9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death8
	{fnum::ad_dsergeant_die9, 231, fnum::ad_dsergeant_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_dsergeant_die10, 232, fnum::ad_dsergeant_die11}, // $death10
	{fnum::ad_dsergeant_die11, 233, fnum::ad_dsergeant_die12, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death11
	{fnum::ad_dsergeant_die12, 234, fnum::ad_dsergeant_die12, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death12

	// ad/ad_mon_dsergeant.qc:474
	{fnum::ad_dsergeant_dieb1, 235, fnum::ad_dsergeant_dieb2}, // $deathb1
	{fnum::ad_dsergeant_dieb2, 236, fnum::ad_dsergeant_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dsergeant_dieb3, 237, fnum::ad_dsergeant_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dsergeant_dieb4, 238, fnum::ad_dsergeant_dieb5}, // $deathb4
	{fnum::ad_dsergeant_dieb5, 239, fnum::ad_dsergeant_dieb6}, // $deathb5
	{fnum::ad_dsergeant_dieb6, 240, fnum::ad_dsergeant_dieb7}, // $deathb6
	{fnum::ad_dsergeant_dieb7, 241, fnum::ad_dsergeant_dieb8}, // $deathb7
	{fnum::ad_dsergeant_dieb8, 242, fnum::ad_dsergeant_dieb9}, // $deathb8
	{fnum::ad_dsergeant_dieb9, 243, fnum::ad_dsergeant_dieb10, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_CHAIN), 1.0f, G->TRUE_); }}, // $deathb9
	{fnum::ad_dsergeant_dieb10, 244, fnum::ad_dsergeant_dieb11}, // $deathb10
	{fnum::ad_dsergeant_dieb11, 245, fnum::ad_dsergeant_dieb12}, // $deathb11
	{fnum::ad_dsergeant_dieb12, 246, fnum::ad_dsergeant_dieb13}, // $deathb12
	{fnum::ad_dsergeant_dieb13, 247, fnum::ad_dsergeant_dieb14}, // $deathb13
	{fnum::ad_dsergeant_dieb14, 248, fnum::ad_dsergeant_dieb15}, // $deathb14
	{fnum::ad_dsergeant_dieb15, 249, fnum::ad_dsergeant_dieb16}, // $deathb15
	{fnum::ad_dsergeant_dieb16, 250, fnum::ad_dsergeant_dieb17}, // $deathb16
	{fnum::ad_dsergeant_dieb17, 251, fnum::ad_dsergeant_dieb18}, // $deathb17
	{fnum::ad_dsergeant_dieb18, 252, fnum::ad_dsergeant_dieb19}, // $deathb18
	{fnum::ad_dsergeant_dieb19, 253, fnum::ad_dsergeant_dieb20, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb19
	{fnum::ad_dsergeant_dieb20, 254, fnum::ad_dsergeant_dieb20, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb20
};
// clang-format on
extern const game::FrameTable ad_mon_dsergeant_frames {frames_ad_mon_dsergeant, (int)Q_COUNTOF (frames_ad_mon_dsergeant)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_CheckForSergeantCharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckForSergeantCharge (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_charging ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_charging ();
	QCPP_DONEG ();
}
void ad_dsergeant_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_melee (game::self ());
	QCPP_DONEG ();
}
void ad_SergMissile ()
{
	float* const qg = qcvm->globals;
	qc::ad_SergMissile (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dsergeant_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_die ();
	QCPP_DONEG ();
}
void ad_dsergeant_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_dsergeant_grunt_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dsergeant_grunt_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_monster_dsergeant ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dsergeant ();
	QCPP_DONEG ();
}
} // namespace qct
