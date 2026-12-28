// ad_mon_dguard.cpp -- the game code of QuakeC's ad/ad_mon_dguard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dguard.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dguard.h"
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
constexpr int ad_dguard_standA1 = 13870;
constexpr int ad_dguard_standA2 = 13871;
constexpr int ad_dguard_standA3 = 13872;
constexpr int ad_dguard_standA4 = 13873;
constexpr int ad_dguard_standA5 = 13874;
constexpr int ad_dguard_standA6 = 13875;
constexpr int ad_dguard_standA7 = 13876;
constexpr int ad_dguard_standA8 = 13877;
constexpr int ad_dguard_standA9 = 13878;
constexpr int ad_dguard_standA10 = 13879;
constexpr int ad_dguard_standA11 = 13880;
constexpr int ad_dguard_standA12 = 13881;
constexpr int ad_dguard_standB1 = 13882;
constexpr int ad_dguard_standB2 = 13883;
constexpr int ad_dguard_standB3 = 13884;
constexpr int ad_dguard_standB4 = 13885;
constexpr int ad_dguard_standB5 = 13886;
constexpr int ad_dguard_standB6 = 13887;
constexpr int ad_dguard_standB7 = 13888;
constexpr int ad_dguard_standB8 = 13889;
constexpr int ad_dguard_standB9 = 13890;
constexpr int ad_dguard_standB10 = 13891;
constexpr int ad_dguard_standB11 = 13892;
constexpr int ad_dguard_standB12 = 13893;
constexpr int ad_dguard_standB13 = 13894;
constexpr int ad_dguard_standB14 = 13895;
constexpr int ad_dguard_standB15 = 13896;
constexpr int ad_dguard_standB16 = 13897;
constexpr int ad_dguard_standB17 = 13898;
constexpr int ad_dguard_standB18 = 13899;
constexpr int ad_dguard_standB19 = 13900;
constexpr int ad_dguard_standB20 = 13901;
constexpr int ad_dguard_standB21 = 13902;
constexpr int ad_dguard_standB22 = 13903;
constexpr int ad_dguard_standB23 = 13904;
constexpr int ad_dguard_standB24 = 13905;
constexpr int ad_dguard_standC1 = 13906;
constexpr int ad_dguard_standC2 = 13907;
constexpr int ad_dguard_standC3 = 13908;
constexpr int ad_dguard_standC4 = 13909;
constexpr int ad_dguard_standC5 = 13910;
constexpr int ad_dguard_standC6 = 13911;
constexpr int ad_dguard_standC7 = 13912;
constexpr int ad_dguard_standC8 = 13913;
constexpr int ad_dguard_standC9 = 13914;
constexpr int ad_dguard_standC10 = 13915;
constexpr int ad_dguard_standC11 = 13916;
constexpr int ad_dguard_standC12 = 13917;
constexpr int ad_dguard_standC13 = 13918;
constexpr int ad_dguard_standC14 = 13919;
constexpr int ad_dguard_standC15 = 13920;
constexpr int ad_dguard_standC16 = 13921;
constexpr int ad_dguard_standC17 = 13922;
constexpr int ad_dguard_standC18 = 13923;
constexpr int ad_dguard_standC19 = 13924;
constexpr int ad_dguard_standC20 = 13925;
constexpr int ad_dguard_standC21 = 13926;
constexpr int ad_dguard_standC22 = 13927;
constexpr int ad_dguard_standC23 = 13928;
constexpr int ad_dguard_standC24 = 13929;
constexpr int ad_dguard_standD1 = 13930;
constexpr int ad_dguard_standD2 = 13931;
constexpr int ad_dguard_standD3 = 13932;
constexpr int ad_dguard_standD4 = 13933;
constexpr int ad_dguard_standD5 = 13934;
constexpr int ad_dguard_standD6 = 13935;
constexpr int ad_dguard_standD7 = 13936;
constexpr int ad_dguard_standD8 = 13937;
constexpr int ad_dguard_standD9 = 13938;
constexpr int ad_dguard_standD10 = 13939;
constexpr int ad_dguard_standD11 = 13940;
constexpr int ad_dguard_standD12 = 13941;
constexpr int ad_dguard_standD13 = 13942;
constexpr int ad_dguard_standD14 = 13943;
constexpr int ad_dguard_standD15 = 13944;
constexpr int ad_dguard_standD16 = 13945;
constexpr int ad_dguard_standD17 = 13946;
constexpr int ad_dguard_standD18 = 13947;
constexpr int ad_dguard_standD19 = 13948;
constexpr int ad_dguard_standD20 = 13949;
constexpr int ad_dguard_standD21 = 13950;
constexpr int ad_dguard_standD22 = 13951;
constexpr int ad_dguard_standD23 = 13952;
constexpr int ad_dguard_stand1 = 13953;
constexpr int ad_dguard_stand2 = 13954;
constexpr int ad_dguard_stand3 = 13955;
constexpr int ad_dguard_stand4 = 13956;
constexpr int ad_dguard_stand5 = 13957;
constexpr int ad_dguard_stand6 = 13958;
constexpr int ad_dguard_stand7 = 13959;
constexpr int ad_dguard_stand8 = 13960;
constexpr int ad_dguard_stand9 = 13961;
constexpr int ad_dguard_stand10 = 13962;
constexpr int ad_dguard_stand11 = 13963;
constexpr int ad_dguard_stand12 = 13964;
constexpr int ad_dguard_walk1 = 13965;
constexpr int ad_dguard_walk2 = 13966;
constexpr int ad_dguard_walk3 = 13967;
constexpr int ad_dguard_walk4 = 13968;
constexpr int ad_dguard_walk5 = 13969;
constexpr int ad_dguard_walk6 = 13970;
constexpr int ad_dguard_walk7 = 13971;
constexpr int ad_dguard_walk8 = 13972;
constexpr int ad_dguard_walk9 = 13973;
constexpr int ad_dguard_walk10 = 13974;
constexpr int ad_dguard_walk11 = 13975;
constexpr int ad_dguard_walk12 = 13976;
constexpr int ad_dguard_walk13 = 13977;
constexpr int ad_dguard_walk14 = 13978;
constexpr int ad_dguard_run1 = 13979;
constexpr int ad_dguard_run2 = 13980;
constexpr int ad_dguard_run3 = 13981;
constexpr int ad_dguard_run4 = 13982;
constexpr int ad_dguard_run5 = 13983;
constexpr int ad_dguard_run6 = 13984;
constexpr int ad_dguard_runatk1 = 13985;
constexpr int ad_dguard_runatk2 = 13986;
constexpr int ad_dguard_runatk3 = 13987;
constexpr int ad_dguard_runatk4 = 13988;
constexpr int ad_dguard_runatk5 = 13989;
constexpr int ad_dguard_runatk6 = 13990;
constexpr int ad_dguard_runatk7 = 13991;
constexpr int ad_dguard_runatk8 = 13992;
constexpr int ad_dguard_runatk9 = 13993;
constexpr int ad_dguard_runatk10 = 13994;
constexpr int ad_dguard_runatk11 = 13995;
constexpr int ad_dguard_runatkB1 = 13996;
constexpr int ad_dguard_runatkB2 = 13997;
constexpr int ad_dguard_runatkB3 = 13998;
constexpr int ad_dguard_runatkB4 = 13999;
constexpr int ad_dguard_runatkB5 = 14000;
constexpr int ad_dguard_runatkB6 = 14001;
constexpr int ad_dguard_runatkB7 = 14002;
constexpr int ad_dguard_runatkB8 = 14003;
constexpr int ad_dguard_runatkB9 = 14004;
constexpr int ad_dguard_runatkB10 = 14005;
constexpr int ad_dguard_runatkB11 = 14006;
constexpr int ad_dguard_atk1 = 14007;
constexpr int ad_dguard_atk2 = 14008;
constexpr int ad_dguard_atk3 = 14009;
constexpr int ad_dguard_atk4 = 14010;
constexpr int ad_dguard_atk5 = 14011;
constexpr int ad_dguard_atk6 = 14012;
constexpr int ad_dguard_atk7 = 14013;
constexpr int ad_dguard_atk8 = 14014;
constexpr int ad_dguard_atk9 = 14015;
constexpr int ad_dguard_atk10 = 14016;
constexpr int ad_dguard_atk11 = 14017;
constexpr int ad_dguard_atkB1 = 14018;
constexpr int ad_dguard_atkB2 = 14019;
constexpr int ad_dguard_atkB3 = 14020;
constexpr int ad_dguard_atkB4 = 14021;
constexpr int ad_dguard_atkB5 = 14022;
constexpr int ad_dguard_atkB6 = 14023;
constexpr int ad_dguard_atkB7 = 14024;
constexpr int ad_dguard_atkB8 = 14025;
constexpr int ad_dguard_atkB9 = 14026;
constexpr int ad_dguard_atkB10 = 14027;
constexpr int ad_dguard_atkB11 = 14028;
constexpr int ad_dguard_atkB12 = 14029;
constexpr int ad_dguard_atkB13 = 14030;
constexpr int ad_dguard_atkB14 = 14031;
constexpr int ad_dguard_atkB15 = 14032;
constexpr int ad_dguard_atkB16 = 14033;
constexpr int ad_dguard_atkB17 = 14034;
constexpr int ad_dguard_atkB18 = 14035;
constexpr int ad_dguard_atkB19 = 14036;
constexpr int ad_dguard_atkB20 = 14037;
constexpr int ad_dguard_atkB21 = 14038;
constexpr int ad_dguard_melee = 14039;
constexpr int ad_dguard_painA1 = 14040;
constexpr int ad_dguard_painA2 = 14041;
constexpr int ad_dguard_painA3 = 14042;
constexpr int ad_dguard_painA4 = 14043;
constexpr int ad_dguard_painA5 = 14044;
constexpr int ad_dguard_painD1 = 14045;
constexpr int ad_dguard_painD2 = 14046;
constexpr int ad_dguard_painD3 = 14047;
constexpr int ad_dguard_painD4 = 14048;
constexpr int ad_dguard_painD5 = 14049;
constexpr int ad_dguard_painD6 = 14050;
constexpr int ad_dguard_painD7 = 14051;
constexpr int ad_dguard_painD8 = 14052;
constexpr int ad_dguard_painD9 = 14053;
constexpr int ad_dguard_painD10 = 14054;
constexpr int ad_dguard_painD11 = 14055;
constexpr int ad_dguard_pain = 14056;
constexpr int ad_dguard_dieA1 = 14057;
constexpr int ad_dguard_dieA2 = 14058;
constexpr int ad_dguard_dieA3 = 14059;
constexpr int ad_dguard_dieA4 = 14060;
constexpr int ad_dguard_dieA5 = 14061;
constexpr int ad_dguard_dieA6 = 14062;
constexpr int ad_dguard_dieA7 = 14063;
constexpr int ad_dguard_dieA8 = 14064;
constexpr int ad_dguard_dieA9 = 14065;
constexpr int ad_dguard_dieA10 = 14066;
constexpr int ad_dguard_dieA11 = 14067;
constexpr int ad_dguard_dieA12 = 14068;
constexpr int ad_dguard_dieB1 = 14069;
constexpr int ad_dguard_dieB2 = 14070;
constexpr int ad_dguard_dieB3 = 14071;
constexpr int ad_dguard_dieB4 = 14072;
constexpr int ad_dguard_dieB5 = 14073;
constexpr int ad_dguard_dieB6 = 14074;
constexpr int ad_dguard_dieB7 = 14075;
constexpr int ad_dguard_dieB8 = 14076;
constexpr int ad_dguard_dieB9 = 14077;
constexpr int ad_dguard_dieB10 = 14078;
constexpr int ad_dguard_dieB11 = 14079;
constexpr int ad_dguard_dieB12 = 14080;
constexpr int ad_dguard_dieB13 = 14081;
constexpr int ad_dguard_dieB14 = 14082;
constexpr int ad_dguard_dieB15 = 14083;
constexpr int ad_dguard_dieB16 = 14084;
constexpr int ad_dguard_dieB17 = 14085;
constexpr int ad_dguard_dieB18 = 14086;
constexpr int ad_dguard_dieB19 = 14087;
constexpr int ad_dguard_dieB20 = 14088;
constexpr int ad_dguard_dieC1 = 14089;
constexpr int ad_dguard_dieC2 = 14090;
constexpr int ad_dguard_dieC3 = 14091;
constexpr int ad_dguard_dieC4 = 14092;
constexpr int ad_dguard_dieC5 = 14093;
constexpr int ad_dguard_dieC6 = 14094;
constexpr int ad_dguard_dieC7 = 14095;
constexpr int ad_dguard_dieC8 = 14096;
constexpr int ad_dguard_dieC9 = 14097;
constexpr int ad_dguard_dieC10 = 14098;
constexpr int ad_dguard_dieC11 = 14099;
constexpr int ad_dguard_dieC12 = 14100;
constexpr int ad_dguard_dieC13 = 14101;
constexpr int ad_dguard_dieC14 = 14102;
constexpr int ad_dguard_dieD1 = 14103;
constexpr int ad_dguard_dieD2 = 14104;
constexpr int ad_dguard_dieD3 = 14105;
constexpr int ad_dguard_dieD4 = 14106;
constexpr int ad_dguard_dieD5 = 14107;
constexpr int ad_dguard_dieD6 = 14108;
constexpr int ad_dguard_dieD7 = 14109;
constexpr int ad_dguard_dieD8 = 14110;
constexpr int ad_dguard_dieD9 = 14111;
constexpr int ad_dguard_dieD10 = 14112;
constexpr int ad_dguard_dieD11 = 14113;
constexpr int ad_dguard_dieD12 = 14114;
constexpr int ad_dguard_dieD13 = 14115;
constexpr int ad_dguard_dieD14 = 14116;
constexpr int ad_dguard_dieD15 = 14117;
constexpr int ad_dguard_die = 14118;
constexpr int ad_dguard_sword_sound = 14119;
constexpr int ad_monster_dguard = 14120;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dguard_mdl {68952}; // "progs/h_dguard.mdl"
constexpr game::StrImm progs_mon_dguard_mdl {68951}; // "progs/mon_dguard.mdl"
constexpr game::StrImm progs_w_dguardsword_mdl {68953}; // "progs/w_dguardsword.mdl"
constexpr game::StrImm was_chopped_up_by_a_death {68954}; // " was chopped up by a Death Guard\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_dguard.qc:191
static void ad_dguard_stand12_act (Ent)
{
	QCPP_VM ();
	// void() ad_dguard_stand12 =[ $stand12, ad_dguard_stand1 ] {
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.2) self.think = ad_dguard_standD1;   // Poke the ground
		if (E (G->self)->lip < 0.200000003f)
		{
			game::self ().set (&qfields::think, G->ad_dguard_standD1);
			// else if (self.lip < 0.4) self.think = ad_dguard_standC1; // Look at weapon
		}
		else if (E (G->self)->lip < 0.400000006f)
		{
			game::self ().set (&qfields::think, G->ad_dguard_standC1);
			// else if (self.lip < 0.7) self.think = ad_dguard_standA1; // Shoulder hunch
		}
		else if (E (G->self)->lip < 0.699999988f)
		{
			game::self ().set (&qfields::think, G->ad_dguard_standA1);
			// else self.think = ad_dguard_standB1;           // Look around
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dguard_standB1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dguard.qc:203
static void ad_dguard_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dguard_walk1 =[ $walk1,  ad_dguard_walk2 ] { ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// self.ad_idlebusy = ad_FALSE; ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dguard.qc:251
static void ad_dguard_runatkB1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dguard_runatkB1 =[ $char_a2,  ad_dguard_runatkB2 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_dguard_sword_sound();};
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 20.0f);
	qc::ad_dguard_sword_sound (self);
}

// ad/ad_mon_dguard.qc:273
static void ad_dguard_atk7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dguard_atk7 =[ $smash8,  ad_dguard_atk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:287
static void ad_dguard_atkB6_act (Ent)
{
	QCPP_VM ();
	// void() ad_dguard_atkB6 =[ $w_attack7,  ad_dguard_atkB7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:297
static void ad_dguard_atkB16_act (Ent)
{
	QCPP_VM ();
	// void() ad_dguard_atkB16 =[ $w_attack17, ad_dguard_atkB17 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguard.qc:312
void ad_dguard_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_melee);
	float ad_len;
	int t0;
	glm::vec3 v0;
	// ad_len = vlen(self.enemy.origin + self.enemy.view_ofs - (self.origin + self.view_ofs));
	v0 = E (self->enemy)->origin;
	v0 = v0 + E (self->enemy)->view_ofs;
	ad_len = qbi::vlen (v0 - (self->origin + self->view_ofs));
	// if ( ad_len < ad_MONAI_MELEEKNIGHT ) {
	if (ad_len < G->VR_TD_FROM_)
	{
		// if (random() > 0.5) ad_dguard_atk1();
		t0 = QI (qbi::random () > 0.5f);
		if (t0)
		{
			game::playFrame (G->ad_dguard_atk1, self);
			// else ad_dguard_atkB1();
			return;
		}
		game::playFrame (G->ad_dguard_atkB1, self);
		// };
		return;
	}
	// if (random() > 0.5) ad_dguard_runatk1();
	t0 = QI (qbi::random () > 0.5f);
	if (t0)
	{
		game::playFrame (G->ad_dguard_runatk1, self);
		// };
		return;
	}
	// else ad_dguard_runatkB1();
	game::playFrame (G->ad_dguard_runatkB1, self);
	// };
}

// ad/ad_mon_dguard.qc:351
void ad_dguard_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_pain);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.85) ad_dguard_painA1 ();  // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				game::playFrame (G->ad_dguard_painA1);
				// };
				return;
			}
			// ad_dguard_painD1 ();           // Cool stumble, hand over mouth
			game::playFrame (G->ad_dguard_painD1);
			// self.ad_pain_finished = time + 2;    // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_dguard.qc:372
static void ad_dguard_dieA3_act (Ent)
{
	// void() ad_dguard_dieA3 =[ $deathA3, ad_dguard_dieA4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dguard.qc:410
static void ad_dguard_dieC3_act (Ent)
{
	// void() ad_dguard_dieC3 =[ $deathC3, ad_dguard_dieC4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dguard.qc:446
void ad_dguard_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "knight/kdeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::knight_kdeath_wav, 1.0f, G->TRUE_);
		// if (random() > 0.75) ad_dguard_dieC1 ();    // Forward - platoon like
		t0 = qbi::random () > 0.75f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dguard_dieC1);
			// };
			return;
		}
		// else if (random() > 0.5) ad_dguard_dieA1 ();  // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dguard_dieA1);
			// };
			return;
		}
		// else ad_dguard_dieB1 ();            // Backward - standard
		game::playFrame (G->ad_dguard_dieB1);
	}
	// };
}

// ad/ad_mon_dguard.qc:461
void ad_dguard_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguard_sword_sound);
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

// ad/ad_mon_dguard.qc:473
void ad_monster_dguard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dguard);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_DGUARD)) return; // AD support: an armed death guard with its sword (vr_humrepl.qc; vr_agrunt_repl_dguard)
	t0 = qc::VR_HUM_Replace (G->QVR_HS_RIGHT_UPPER_HOLSTER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.mdl = "progs/mon_dguard.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_dguard_mdl);
	// self.ad_headmdl = "progs/h_dguard.mdl";    // Large head
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_dguard_mdl);
	// self.ad_gib1mdl = "progs/w_dguardsword.mdl";  // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_dguardsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	game::self ().set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, qstr::empty);
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, qstr::empty);
	}
	// self.ad_idle_sound = "knight/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::knight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("knight/kdeath.wav");
	bi::precache_sound (qstr::knight_kdeath_wav);
	// self.ad_pain_sound = "knight/khurt.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.ad_sight_sound = "knight/ksight.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::knight_ksight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 30;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 30.0f);
	}
	// self.ad_gibhealth = -35;
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_deathstring = " was chopped up by a Death Guard\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_chopped_up_by_a_death);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_stand = ad_dguard_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_dguard_stand1);
	// self.ad_th_walk = ad_dguard_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_dguard_walk1);
	// self.ad_th_run = ad_dguard_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_dguard_run1);
	// self.ad_th_melee = ad_dguard_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_dguard_melee);
	// self.ad_th_pain = ad_dguard_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_dguard_pain);
	// self.ad_th_die = ad_dguard_die;
	game::self ().set (&qfields::ad_th_die, G->ad_dguard_die);
	// self.ad_classtype = ad_CT_MONDGUARD;
	game::self ().set (&qfields::ad_classtype, G->VR_LEAN_RANGE_);
	// self.ad_classgroup = ad_CG_KNIGHT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_KNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dguard[] = {
	// ad/ad_mon_dguard.qc:84
	{fnum::ad_dguard_standA1, 12, fnum::ad_dguard_standA2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_idlebusy, G->TRUE_); qc::ad_ai_stand (); }}, // $standA1
	{fnum::ad_dguard_standA2, 13, fnum::ad_dguard_standA3, [] (Ent) { qc::ad_ai_stand (); }}, // $standA2
	{fnum::ad_dguard_standA3, 14, fnum::ad_dguard_standA4, [] (Ent) { qc::ad_ai_stand (); }}, // $standA3
	{fnum::ad_dguard_standA4, 15, fnum::ad_dguard_standA5, [] (Ent) { qc::ad_ai_stand (); }}, // $standA4
	{fnum::ad_dguard_standA5, 16, fnum::ad_dguard_standA6, [] (Ent) { qc::ad_ai_stand (); }}, // $standA5
	{fnum::ad_dguard_standA6, 17, fnum::ad_dguard_standA7, [] (Ent) { qc::ad_ai_stand (); }}, // $standA6
	{fnum::ad_dguard_standA7, 18, fnum::ad_dguard_standA8, [] (Ent) { qc::ad_ai_stand (); }}, // $standA7
	{fnum::ad_dguard_standA8, 19, fnum::ad_dguard_standA9, [] (Ent) { qc::ad_ai_stand (); }}, // $standA8
	{fnum::ad_dguard_standA9, 20, fnum::ad_dguard_standA10, [] (Ent) { qc::ad_ai_stand (); }}, // $standA9
	{fnum::ad_dguard_standA10, 21, fnum::ad_dguard_standA11, [] (Ent) { qc::ad_ai_stand (); }}, // $standA10
	{fnum::ad_dguard_standA11, 22, fnum::ad_dguard_standA12, [] (Ent) { qc::ad_ai_stand (); }}, // $standA11
	{fnum::ad_dguard_standA12, 23, fnum::ad_dguard_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standA12

	// ad/ad_mon_dguard.qc:99
	{fnum::ad_dguard_standB1, 24, fnum::ad_dguard_standB2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_idlebusy, G->TRUE_); qc::ad_ai_stand (); }}, // $standB1
	{fnum::ad_dguard_standB2, 25, fnum::ad_dguard_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $standB2
	{fnum::ad_dguard_standB3, 26, fnum::ad_dguard_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $standB3
	{fnum::ad_dguard_standB4, 27, fnum::ad_dguard_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $standB4
	{fnum::ad_dguard_standB5, 28, fnum::ad_dguard_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $standB5
	{fnum::ad_dguard_standB6, 29, fnum::ad_dguard_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $standB6
	{fnum::ad_dguard_standB7, 30, fnum::ad_dguard_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $standB7
	{fnum::ad_dguard_standB8, 31, fnum::ad_dguard_standB9, [] (Ent) { qc::ad_ai_stand (); }}, // $standB8
	{fnum::ad_dguard_standB9, 32, fnum::ad_dguard_standB10, [] (Ent) { qc::ad_ai_stand (); }}, // $standB9
	{fnum::ad_dguard_standB10, 33, fnum::ad_dguard_standB11, [] (Ent) { qc::ad_ai_stand (); }}, // $standB10
	{fnum::ad_dguard_standB11, 34, fnum::ad_dguard_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $standB11
	{fnum::ad_dguard_standB12, 35, fnum::ad_dguard_standB13, [] (Ent) { qc::ad_ai_stand (); }}, // $standB12
	{fnum::ad_dguard_standB13, 36, fnum::ad_dguard_standB14, [] (Ent) { qc::ad_ai_stand (); }}, // $standB13
	{fnum::ad_dguard_standB14, 37, fnum::ad_dguard_standB15, [] (Ent) { qc::ad_ai_stand (); }}, // $standB14
	{fnum::ad_dguard_standB15, 38, fnum::ad_dguard_standB16, [] (Ent) { qc::ad_ai_stand (); }}, // $standB15
	{fnum::ad_dguard_standB16, 39, fnum::ad_dguard_standB17, [] (Ent) { qc::ad_ai_stand (); }}, // $standB16
	{fnum::ad_dguard_standB17, 40, fnum::ad_dguard_standB18, [] (Ent) { qc::ad_ai_stand (); }}, // $standB17
	{fnum::ad_dguard_standB18, 41, fnum::ad_dguard_standB19, [] (Ent) { qc::ad_ai_stand (); }}, // $standB18
	{fnum::ad_dguard_standB19, 42, fnum::ad_dguard_standB20, [] (Ent) { qc::ad_ai_stand (); }}, // $standB19
	{fnum::ad_dguard_standB20, 43, fnum::ad_dguard_standB21, [] (Ent) { qc::ad_ai_stand (); }}, // $standB20
	{fnum::ad_dguard_standB21, 44, fnum::ad_dguard_standB22, [] (Ent) { qc::ad_ai_stand (); }}, // $standB21
	{fnum::ad_dguard_standB22, 45, fnum::ad_dguard_standB23, [] (Ent) { qc::ad_ai_stand (); }}, // $standB22
	{fnum::ad_dguard_standB23, 46, fnum::ad_dguard_standB24, [] (Ent) { qc::ad_ai_stand (); }}, // $standB23
	{fnum::ad_dguard_standB24, 47, fnum::ad_dguard_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standB24

	// ad/ad_mon_dguard.qc:126
	{fnum::ad_dguard_standC1, 48, fnum::ad_dguard_standC2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_idlebusy, G->TRUE_); qc::ad_ai_stand (); }}, // $standC1
	{fnum::ad_dguard_standC2, 49, fnum::ad_dguard_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $standC2
	{fnum::ad_dguard_standC3, 50, fnum::ad_dguard_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $standC3
	{fnum::ad_dguard_standC4, 51, fnum::ad_dguard_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $standC4
	{fnum::ad_dguard_standC5, 52, fnum::ad_dguard_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $standC5
	{fnum::ad_dguard_standC6, 53, fnum::ad_dguard_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $standC6
	{fnum::ad_dguard_standC7, 54, fnum::ad_dguard_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $standC7
	{fnum::ad_dguard_standC8, 55, fnum::ad_dguard_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $standC8
	{fnum::ad_dguard_standC9, 56, fnum::ad_dguard_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $standC9
	{fnum::ad_dguard_standC10, 57, fnum::ad_dguard_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $standC10
	{fnum::ad_dguard_standC11, 58, fnum::ad_dguard_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $standC11
	{fnum::ad_dguard_standC12, 59, fnum::ad_dguard_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $standC12
	{fnum::ad_dguard_standC13, 60, fnum::ad_dguard_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $standC13
	{fnum::ad_dguard_standC14, 61, fnum::ad_dguard_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $standC14
	{fnum::ad_dguard_standC15, 62, fnum::ad_dguard_standC16, [] (Ent) { qc::ad_ai_stand (); }}, // $standC15
	{fnum::ad_dguard_standC16, 63, fnum::ad_dguard_standC17, [] (Ent) { qc::ad_ai_stand (); }}, // $standC16
	{fnum::ad_dguard_standC17, 64, fnum::ad_dguard_standC18, [] (Ent) { qc::ad_ai_stand (); }}, // $standC17
	{fnum::ad_dguard_standC18, 65, fnum::ad_dguard_standC19, [] (Ent) { qc::ad_ai_stand (); }}, // $standC18
	{fnum::ad_dguard_standC19, 66, fnum::ad_dguard_standC20, [] (Ent) { qc::ad_ai_stand (); }}, // $standC19
	{fnum::ad_dguard_standC20, 67, fnum::ad_dguard_standC21, [] (Ent) { qc::ad_ai_stand (); }}, // $standC20
	{fnum::ad_dguard_standC21, 68, fnum::ad_dguard_standC22, [] (Ent) { qc::ad_ai_stand (); }}, // $standC21
	{fnum::ad_dguard_standC22, 69, fnum::ad_dguard_standC23, [] (Ent) { qc::ad_ai_stand (); }}, // $standC22
	{fnum::ad_dguard_standC23, 70, fnum::ad_dguard_standC24, [] (Ent) { qc::ad_ai_stand (); }}, // $standC23
	{fnum::ad_dguard_standC24, 71, fnum::ad_dguard_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standC24

	// ad/ad_mon_dguard.qc:153
	{fnum::ad_dguard_standD1, 72, fnum::ad_dguard_standD2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_idlebusy, G->TRUE_); qc::ad_ai_stand (); }}, // $standD1
	{fnum::ad_dguard_standD2, 73, fnum::ad_dguard_standD3, [] (Ent) { qc::ad_ai_stand (); }}, // $standD2
	{fnum::ad_dguard_standD3, 74, fnum::ad_dguard_standD4, [] (Ent) { qc::ad_ai_stand (); }}, // $standD3
	{fnum::ad_dguard_standD4, 75, fnum::ad_dguard_standD5, [] (Ent) { qc::ad_ai_stand (); }}, // $standD4
	{fnum::ad_dguard_standD5, 76, fnum::ad_dguard_standD6, [] (Ent) { qc::ad_ai_stand (); }}, // $standD5
	{fnum::ad_dguard_standD6, 77, fnum::ad_dguard_standD7, [] (Ent) { qc::ad_ai_stand (); }}, // $standD6
	{fnum::ad_dguard_standD7, 78, fnum::ad_dguard_standD8, [] (Ent) { qc::ad_ai_stand (); }}, // $standD7
	{fnum::ad_dguard_standD8, 79, fnum::ad_dguard_standD9, [] (Ent) { qc::ad_ai_stand (); }}, // $standD8
	{fnum::ad_dguard_standD9, 80, fnum::ad_dguard_standD10, [] (Ent) { qc::ad_ai_stand (); }}, // $standD9
	{fnum::ad_dguard_standD10, 81, fnum::ad_dguard_standD11, [] (Ent) { qc::ad_ai_stand (); }}, // $standD10
	{fnum::ad_dguard_standD11, 82, fnum::ad_dguard_standD12, [] (Ent) { qc::ad_ai_stand (); }}, // $standD11
	{fnum::ad_dguard_standD12, 83, fnum::ad_dguard_standD13, [] (Ent) { qc::ad_ai_stand (); }}, // $standD12
	{fnum::ad_dguard_standD13, 84, fnum::ad_dguard_standD14, [] (Ent) { qc::ad_ai_stand (); }}, // $standD13
	{fnum::ad_dguard_standD14, 85, fnum::ad_dguard_standD15, [] (Ent) { qc::ad_ai_stand (); }}, // $standD14
	{fnum::ad_dguard_standD15, 86, fnum::ad_dguard_standD16, [] (Ent) { qc::ad_ai_stand (); }}, // $standD15
	{fnum::ad_dguard_standD16, 87, fnum::ad_dguard_standD17, [] (Ent) { qc::ad_ai_stand (); }}, // $standD16
	{fnum::ad_dguard_standD17, 88, fnum::ad_dguard_standD18, [] (Ent) { qc::ad_ai_stand (); }}, // $standD17
	{fnum::ad_dguard_standD18, 89, fnum::ad_dguard_standD19, [] (Ent) { qc::ad_ai_stand (); }}, // $standD18
	{fnum::ad_dguard_standD19, 90, fnum::ad_dguard_standD20, [] (Ent) { qc::ad_ai_stand (); }}, // $standD19
	{fnum::ad_dguard_standD20, 91, fnum::ad_dguard_standD21, [] (Ent) { qc::ad_ai_stand (); }}, // $standD20
	{fnum::ad_dguard_standD21, 92, fnum::ad_dguard_standD22, [] (Ent) { qc::ad_ai_stand (); }}, // $standD21
	{fnum::ad_dguard_standD22, 93, fnum::ad_dguard_standD23, [] (Ent) { qc::ad_ai_stand (); }}, // $standD22
	{fnum::ad_dguard_standD23, 94, fnum::ad_dguard_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standD23

	// ad/ad_mon_dguard.qc:179
	{fnum::ad_dguard_stand1, 0, fnum::ad_dguard_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); game::self ().set (&qfields::ad_idlebusy, 0.0f); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dguard_stand2, 1, fnum::ad_dguard_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dguard_stand3, 2, fnum::ad_dguard_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dguard_stand4, 3, fnum::ad_dguard_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dguard_stand5, 4, fnum::ad_dguard_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dguard_stand6, 5, fnum::ad_dguard_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dguard_stand7, 6, fnum::ad_dguard_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dguard_stand8, 7, fnum::ad_dguard_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dguard_stand9, 8, fnum::ad_dguard_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_dguard_stand10, 9, fnum::ad_dguard_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_dguard_stand11, 10, fnum::ad_dguard_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_dguard_stand12, 11, fnum::ad_dguard_stand1, ad_dguard_stand12_act}, // $stand12

	// ad/ad_mon_dguard.qc:203
	{fnum::ad_dguard_walk1, 95, fnum::ad_dguard_walk2, ad_dguard_walk1_act}, // $walk1
	{fnum::ad_dguard_walk2, 96, fnum::ad_dguard_walk3, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dguard_walk3, 97, fnum::ad_dguard_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dguard_walk4, 98, fnum::ad_dguard_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dguard_walk5, 99, fnum::ad_dguard_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dguard_walk6, 100, fnum::ad_dguard_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dguard_walk7, 101, fnum::ad_dguard_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dguard_walk8, 102, fnum::ad_dguard_walk9, [] (Ent) { QCPP_VM (); qc::ad_ai_walk (3.0f); qc::ad_monster_footstep (game::self (), G->cVR_OffHand); }}, // $walk8
	{fnum::ad_dguard_walk9, 103, fnum::ad_dguard_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dguard_walk10, 104, fnum::ad_dguard_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dguard_walk11, 105, fnum::ad_dguard_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dguard_walk12, 106, fnum::ad_dguard_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dguard_walk13, 107, fnum::ad_dguard_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dguard_walk14, 108, fnum::ad_dguard_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14

	// ad/ad_mon_dguard.qc:223
	{fnum::ad_dguard_run1, 109, fnum::ad_dguard_run2, [] (Ent self) { self.set (&qfields::ad_idlebusy, 0.0f); qc::ad_monster_idle_sound (game::self ()); qc::ad_ai_run (20.0f); }}, // $run1
	{fnum::ad_dguard_run2, 110, fnum::ad_dguard_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (24.0f); }}, // $run2
	{fnum::ad_dguard_run3, 111, fnum::ad_dguard_run4, [] (Ent) { qc::ad_ai_run (12.0f); }}, // $run3
	{fnum::ad_dguard_run4, 112, fnum::ad_dguard_run5, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run4
	{fnum::ad_dguard_run5, 113, fnum::ad_dguard_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (24.0f); }}, // $run5
	{fnum::ad_dguard_run6, 114, fnum::ad_dguard_run1, [] (Ent) { qc::ad_ai_run (12.0f); }}, // $run6

	// ad/ad_mon_dguard.qc:235
	{fnum::ad_dguard_runatk1, 116, fnum::ad_dguard_runatk2, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); }}, // $slice2
	{fnum::ad_dguard_runatk2, 117, fnum::ad_dguard_runatk3, [] (Ent self) { qc::ad_ai_charge_side (self); }}, // $slice3
	{fnum::ad_dguard_runatk3, 118, fnum::ad_dguard_runatk4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge_side (self); }}, // $slice4
	{fnum::ad_dguard_runatk4, 119, fnum::ad_dguard_runatk5, [] (Ent self) { qc::ad_ai_charge_side (self); qc::ad_dguard_sword_sound (self); }}, // $slice5
	{fnum::ad_dguard_runatk5, 121, fnum::ad_dguard_runatk6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_melee_side (); }}, // $slice7
	{fnum::ad_dguard_runatk6, 122, fnum::ad_dguard_runatk7, [] (Ent) { qc::ad_ai_melee_side (); }}, // $slice8
	{fnum::ad_dguard_runatk7, 123, fnum::ad_dguard_runatk8, [] (Ent) { qc::ad_ai_melee_side (); }}, // $slice9
	{fnum::ad_dguard_runatk8, 124, fnum::ad_dguard_runatk9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_melee_side (); }}, // $slice10
	{fnum::ad_dguard_runatk9, 125, fnum::ad_dguard_runatk10, [] (Ent) { qc::ad_ai_melee_side (); }}, // $slice11
	{fnum::ad_dguard_runatk10, 127, fnum::ad_dguard_runatk11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge_side (self); }}, // $slice13
	{fnum::ad_dguard_runatk11, 128, fnum::ad_dguard_run1, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $slice14

	// ad/ad_mon_dguard.qc:251
	{fnum::ad_dguard_runatkB1, 184, fnum::ad_dguard_runatkB2, ad_dguard_runatkB1_act}, // $char_a2
	{fnum::ad_dguard_runatkB2, 185, fnum::ad_dguard_runatkB3, [] (Ent self) { qc::ad_ai_charge_side (self); }}, // $char_a3
	{fnum::ad_dguard_runatkB3, 186, fnum::ad_dguard_runatkB4, [] (Ent self) { qc::ad_ai_charge_side (self); }}, // $char_a4
	{fnum::ad_dguard_runatkB4, 187, fnum::ad_dguard_runatkB5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge_side (self); }}, // $char_a5
	{fnum::ad_dguard_runatkB5, 188, fnum::ad_dguard_runatkB6, [] (Ent) { qc::ad_ai_melee_side (); }}, // $char_a6
	{fnum::ad_dguard_runatkB6, 189, fnum::ad_dguard_runatkB7, [] (Ent) { qc::ad_ai_melee_side (); qc::ad_dguard_sword_sound (game::self ()); }}, // $char_a7
	{fnum::ad_dguard_runatkB7, 190, fnum::ad_dguard_runatkB8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_melee_side (); }}, // $char_a8
	{fnum::ad_dguard_runatkB8, 191, fnum::ad_dguard_runatkB9, [] (Ent) { qc::ad_ai_melee_side (); }}, // $char_a9
	{fnum::ad_dguard_runatkB9, 192, fnum::ad_dguard_runatkB10, [] (Ent) { qc::ad_ai_melee_side (); }}, // $char_a10
	{fnum::ad_dguard_runatkB10, 193, fnum::ad_dguard_runatkB11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_melee_side (); }}, // $char_a11
	{fnum::ad_dguard_runatkB11, 194, fnum::ad_dguard_run1, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $char_a12

	// ad/ad_mon_dguard.qc:267
	{fnum::ad_dguard_atk1, 131, fnum::ad_dguard_atk2, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash2
	{fnum::ad_dguard_atk2, 132, fnum::ad_dguard_atk3, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $smash3
	{fnum::ad_dguard_atk3, 133, fnum::ad_dguard_atk4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 4.0f); }}, // $smash4
	{fnum::ad_dguard_atk4, 134, fnum::ad_dguard_atk5, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash5
	{fnum::ad_dguard_atk5, 135, fnum::ad_dguard_atk6, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $smash6
	{fnum::ad_dguard_atk6, 136, fnum::ad_dguard_atk7, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); qc::ad_dguard_sword_sound (game::self ()); }}, // $smash7
	{fnum::ad_dguard_atk7, 137, fnum::ad_dguard_atk8, ad_dguard_atk7_act}, // $smash8
	{fnum::ad_dguard_atk8, 138, fnum::ad_dguard_atk9, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $smash9
	{fnum::ad_dguard_atk9, 139, fnum::ad_dguard_atk10, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash10
	{fnum::ad_dguard_atk10, 141, fnum::ad_dguard_atk11, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash12
	{fnum::ad_dguard_atk11, 142, fnum::ad_dguard_run1, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $smash13

	// ad/ad_mon_dguard.qc:282
	{fnum::ad_dguard_atkB1, 146, fnum::ad_dguard_atkB2, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 0.0f); }}, // $w_attack2
	{fnum::ad_dguard_atkB2, 147, fnum::ad_dguard_atkB3, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $w_attack3
	{fnum::ad_dguard_atkB3, 148, fnum::ad_dguard_atkB4, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $w_attack4
	{fnum::ad_dguard_atkB4, 149, fnum::ad_dguard_atkB5, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack5
	{fnum::ad_dguard_atkB5, 150, fnum::ad_dguard_atkB6, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_dguard_sword_sound (self); }}, // $w_attack6
	{fnum::ad_dguard_atkB6, 151, fnum::ad_dguard_atkB7, ad_dguard_atkB6_act}, // $w_attack7
	{fnum::ad_dguard_atkB7, 152, fnum::ad_dguard_atkB8, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); qc::ad_ai_melee (); }}, // $w_attack8
	{fnum::ad_dguard_atkB8, 153, fnum::ad_dguard_atkB9, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack9
	{fnum::ad_dguard_atkB9, 154, fnum::ad_dguard_atkB10, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack10
	{fnum::ad_dguard_atkB10, 155, fnum::ad_dguard_atkB11, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack11
	{fnum::ad_dguard_atkB11, 156, fnum::ad_dguard_atkB12, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack12
	{fnum::ad_dguard_atkB12, 157, fnum::ad_dguard_atkB13, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $w_attack13
	{fnum::ad_dguard_atkB13, 158, fnum::ad_dguard_atkB14, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $w_attack14
	{fnum::ad_dguard_atkB14, 159, fnum::ad_dguard_atkB15, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_dguard_sword_sound (self); }}, // $w_attack15
	{fnum::ad_dguard_atkB15, 160, fnum::ad_dguard_atkB16, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $w_attack16
	{fnum::ad_dguard_atkB16, 161, fnum::ad_dguard_atkB17, ad_dguard_atkB16_act}, // $w_attack17
	{fnum::ad_dguard_atkB17, 162, fnum::ad_dguard_atkB18, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); qc::ad_ai_melee (); }}, // $w_attack18
	{fnum::ad_dguard_atkB18, 163, fnum::ad_dguard_atkB19, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack19
	{fnum::ad_dguard_atkB19, 164, fnum::ad_dguard_atkB20, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack20
	{fnum::ad_dguard_atkB20, 165, fnum::ad_dguard_atkB21, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack21
	{fnum::ad_dguard_atkB21, 166, fnum::ad_dguard_run1, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $w_attack22

	// ad/ad_mon_dguard.qc:332
	{fnum::ad_dguard_painA1, 167, fnum::ad_dguard_painA2}, // $painA1
	{fnum::ad_dguard_painA2, 168, fnum::ad_dguard_painA3}, // $painA2
	{fnum::ad_dguard_painA3, 169, fnum::ad_dguard_painA4}, // $painA3
	{fnum::ad_dguard_painA4, 170, fnum::ad_dguard_painA5}, // $painA4
	{fnum::ad_dguard_painA5, 171, fnum::ad_dguard_run1}, // $painA5

	// ad/ad_mon_dguard.qc:338
	{fnum::ad_dguard_painD1, 172, fnum::ad_dguard_painD2}, // $painD1
	{fnum::ad_dguard_painD2, 173, fnum::ad_dguard_painD3}, // $painD2
	{fnum::ad_dguard_painD3, 174, fnum::ad_dguard_painD4}, // $painD3
	{fnum::ad_dguard_painD4, 175, fnum::ad_dguard_painD5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD4
	{fnum::ad_dguard_painD5, 176, fnum::ad_dguard_painD6}, // $painD5
	{fnum::ad_dguard_painD6, 177, fnum::ad_dguard_painD7}, // $painD6
	{fnum::ad_dguard_painD7, 178, fnum::ad_dguard_painD8}, // $painD7
	{fnum::ad_dguard_painD8, 179, fnum::ad_dguard_painD9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD8
	{fnum::ad_dguard_painD9, 180, fnum::ad_dguard_painD10}, // $painD9
	{fnum::ad_dguard_painD10, 181, fnum::ad_dguard_painD11}, // $painD10
	{fnum::ad_dguard_painD11, 182, fnum::ad_dguard_run1}, // $painD11

	// ad/ad_mon_dguard.qc:370
	{fnum::ad_dguard_dieA1, 195, fnum::ad_dguard_dieA2, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $deathA1
	{fnum::ad_dguard_dieA2, 196, fnum::ad_dguard_dieA3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $deathA2
	{fnum::ad_dguard_dieA3, 197, fnum::ad_dguard_dieA4, ad_dguard_dieA3_act}, // $deathA3
	{fnum::ad_dguard_dieA4, 198, fnum::ad_dguard_dieA5}, // $deathA4
	{fnum::ad_dguard_dieA5, 199, fnum::ad_dguard_dieA6}, // $deathA5
	{fnum::ad_dguard_dieA6, 200, fnum::ad_dguard_dieA7, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_); }}, // $deathA6
	{fnum::ad_dguard_dieA7, 201, fnum::ad_dguard_dieA8}, // $deathA7
	{fnum::ad_dguard_dieA8, 202, fnum::ad_dguard_dieA9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $deathA8
	{fnum::ad_dguard_dieA9, 203, fnum::ad_dguard_dieA10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $deathA9
	{fnum::ad_dguard_dieA10, 204, fnum::ad_dguard_dieA11}, // $deathA10
	{fnum::ad_dguard_dieA11, 205, fnum::ad_dguard_dieA12, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathA11
	{fnum::ad_dguard_dieA12, 206, fnum::ad_dguard_dieA12, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathA12

	// ad/ad_mon_dguard.qc:385
	{fnum::ad_dguard_dieB1, 207, fnum::ad_dguard_dieB2}, // $deathB1
	{fnum::ad_dguard_dieB2, 208, fnum::ad_dguard_dieB3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathB2
	{fnum::ad_dguard_dieB3, 209, fnum::ad_dguard_dieB4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathB3
	{fnum::ad_dguard_dieB4, 210, fnum::ad_dguard_dieB5}, // $deathB4
	{fnum::ad_dguard_dieB5, 211, fnum::ad_dguard_dieB6}, // $deathB5
	{fnum::ad_dguard_dieB6, 212, fnum::ad_dguard_dieB7}, // $deathB6
	{fnum::ad_dguard_dieB7, 213, fnum::ad_dguard_dieB8}, // $deathB7
	{fnum::ad_dguard_dieB8, 214, fnum::ad_dguard_dieB9}, // $deathB8
	{fnum::ad_dguard_dieB9, 215, fnum::ad_dguard_dieB10, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_); }}, // $deathB9
	{fnum::ad_dguard_dieB10, 216, fnum::ad_dguard_dieB11}, // $deathB10
	{fnum::ad_dguard_dieB11, 217, fnum::ad_dguard_dieB12}, // $deathB11
	{fnum::ad_dguard_dieB12, 218, fnum::ad_dguard_dieB13}, // $deathB12
	{fnum::ad_dguard_dieB13, 219, fnum::ad_dguard_dieB14}, // $deathB13
	{fnum::ad_dguard_dieB14, 220, fnum::ad_dguard_dieB15}, // $deathB14
	{fnum::ad_dguard_dieB15, 221, fnum::ad_dguard_dieB16}, // $deathB15
	{fnum::ad_dguard_dieB16, 222, fnum::ad_dguard_dieB17}, // $deathB16
	{fnum::ad_dguard_dieB17, 223, fnum::ad_dguard_dieB18}, // $deathB17
	{fnum::ad_dguard_dieB18, 224, fnum::ad_dguard_dieB19}, // $deathB18
	{fnum::ad_dguard_dieB19, 225, fnum::ad_dguard_dieB20, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathB19
	{fnum::ad_dguard_dieB20, 226, fnum::ad_dguard_dieB20, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathB20

	// ad/ad_mon_dguard.qc:408
	{fnum::ad_dguard_dieC1, 227, fnum::ad_dguard_dieC2, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $deathC1
	{fnum::ad_dguard_dieC2, 228, fnum::ad_dguard_dieC3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $deathC2
	{fnum::ad_dguard_dieC3, 229, fnum::ad_dguard_dieC4, ad_dguard_dieC3_act}, // $deathC3
	{fnum::ad_dguard_dieC4, 230, fnum::ad_dguard_dieC5}, // $deathC4
	{fnum::ad_dguard_dieC5, 231, fnum::ad_dguard_dieC6, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_); }}, // $deathC5
	{fnum::ad_dguard_dieC6, 232, fnum::ad_dguard_dieC7}, // $deathC6
	{fnum::ad_dguard_dieC7, 233, fnum::ad_dguard_dieC8}, // $deathC7
	{fnum::ad_dguard_dieC8, 234, fnum::ad_dguard_dieC9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $deathC8
	{fnum::ad_dguard_dieC9, 235, fnum::ad_dguard_dieC10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $deathC9
	{fnum::ad_dguard_dieC10, 236, fnum::ad_dguard_dieC11}, // $deathC10
	{fnum::ad_dguard_dieC11, 237, fnum::ad_dguard_dieC12}, // $deathC11
	{fnum::ad_dguard_dieC12, 238, fnum::ad_dguard_dieC13}, // $deathC12
	{fnum::ad_dguard_dieC13, 239, fnum::ad_dguard_dieC14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathC13
	{fnum::ad_dguard_dieC14, 240, fnum::ad_dguard_dieC14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathC14

	// ad/ad_mon_dguard.qc:427
	{fnum::ad_dguard_dieD1, 241, fnum::ad_dguard_dieD2}, // $deathD1
	{fnum::ad_dguard_dieD2, 242, fnum::ad_dguard_dieD3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathD2
	{fnum::ad_dguard_dieD3, 243, fnum::ad_dguard_dieD4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathD3
	{fnum::ad_dguard_dieD4, 244, fnum::ad_dguard_dieD5}, // $deathD4
	{fnum::ad_dguard_dieD5, 245, fnum::ad_dguard_dieD6}, // $deathD5
	{fnum::ad_dguard_dieD6, 246, fnum::ad_dguard_dieD7}, // $deathD6
	{fnum::ad_dguard_dieD7, 247, fnum::ad_dguard_dieD8}, // $deathD7
	{fnum::ad_dguard_dieD8, 248, fnum::ad_dguard_dieD9, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_); }}, // $deathD8
	{fnum::ad_dguard_dieD9, 249, fnum::ad_dguard_dieD10}, // $deathD9
	{fnum::ad_dguard_dieD10, 250, fnum::ad_dguard_dieD11}, // $deathD10
	{fnum::ad_dguard_dieD11, 251, fnum::ad_dguard_dieD12}, // $deathD11
	{fnum::ad_dguard_dieD12, 252, fnum::ad_dguard_dieD13}, // $deathD12
	{fnum::ad_dguard_dieD13, 253, fnum::ad_dguard_dieD14}, // $deathD13
	{fnum::ad_dguard_dieD14, 254, fnum::ad_dguard_dieD15, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathD14
	{fnum::ad_dguard_dieD15, 255, fnum::ad_dguard_dieD15, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathD15
};
// clang-format on
extern const game::FrameTable ad_mon_dguard_frames {frames_ad_mon_dguard, (int)Q_COUNTOF (frames_ad_mon_dguard)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dguard_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dguard_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dguard_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_die ();
	QCPP_DONEG ();
}
void ad_dguard_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguard_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_dguard ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dguard ();
	QCPP_DONEG ();
}
} // namespace qct
