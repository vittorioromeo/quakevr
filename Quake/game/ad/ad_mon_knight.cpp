// ad_mon_knight.cpp -- the game code of QuakeC's ad/ad_mon_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_knight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_knight.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_knight_idlea1 = 11888;
constexpr int ad_knight_idlea2 = 11889;
constexpr int ad_knight_idlea3 = 11890;
constexpr int ad_knight_idlea4 = 11891;
constexpr int ad_knight_idlea5 = 11892;
constexpr int ad_knight_idlea6 = 11893;
constexpr int ad_knight_idlea7 = 11894;
constexpr int ad_knight_idlea8 = 11895;
constexpr int ad_knight_idlea9 = 11896;
constexpr int ad_knight_idlea10 = 11897;
constexpr int ad_knight_idlea11 = 11898;
constexpr int ad_knight_idlea12 = 11899;
constexpr int ad_knight_idlea13 = 11900;
constexpr int ad_knight_idlea14 = 11901;
constexpr int ad_knight_idlea15 = 11902;
constexpr int ad_knight_idlea16 = 11903;
constexpr int ad_knight_idleb1 = 11904;
constexpr int ad_knight_idleb2 = 11905;
constexpr int ad_knight_idleb3 = 11906;
constexpr int ad_knight_idleb4 = 11907;
constexpr int ad_knight_idleb5 = 11908;
constexpr int ad_knight_idleb6 = 11909;
constexpr int ad_knight_idleb7 = 11910;
constexpr int ad_knight_idleb8 = 11911;
constexpr int ad_knight_idleb9 = 11912;
constexpr int ad_knight_idleb10 = 11913;
constexpr int ad_knight_idleb11 = 11914;
constexpr int ad_knight_idleb12 = 11915;
constexpr int ad_knight_idleb13 = 11916;
constexpr int ad_knight_idleb14 = 11917;
constexpr int ad_knight_kneelup1 = 11918;
constexpr int ad_knight_kneelup2 = 11919;
constexpr int ad_knight_kneelup3 = 11920;
constexpr int ad_knight_kneelup4 = 11921;
constexpr int ad_knight_kneelup5 = 11922;
constexpr int ad_knight_kneelup6 = 11923;
constexpr int ad_knight_kneelup7 = 11924;
constexpr int ad_knight_kneelup8 = 11925;
constexpr int ad_knight_kneelup9 = 11926;
constexpr int ad_knight_kneelup10 = 11927;
constexpr int ad_knight_kneelup11 = 11928;
constexpr int ad_knight_runup1 = 11929;
constexpr int ad_knight_runup2 = 11930;
constexpr int ad_knight_runup3 = 11931;
constexpr int ad_knight_runup4 = 11932;
constexpr int ad_knight_runup5 = 11933;
constexpr int ad_knight_runup6 = 11934;
constexpr int ad_knight_runup7 = 11935;
constexpr int ad_knight_runup8 = 11936;
constexpr int ad_knight_kneel1 = 11937;
constexpr int ad_knight_kneel2 = 11938;
constexpr int ad_knight_kneel3 = 11939;
constexpr int ad_knight_kneel4 = 11940;
constexpr int ad_knight_kneel5 = 11941;
constexpr int ad_knight_kneel6 = 11942;
constexpr int ad_knight_kneeldn1 = 11943;
constexpr int ad_knight_kneeldn2 = 11944;
constexpr int ad_knight_kneeldn3 = 11945;
constexpr int ad_knight_kneeldn4 = 11946;
constexpr int ad_knight_kneeldn5 = 11947;
constexpr int ad_knight_kneeldn6 = 11948;
constexpr int ad_knight_kneeldn7 = 11949;
constexpr int ad_knight_kneeldn8 = 11950;
constexpr int ad_knight_kneeldn9 = 11951;
constexpr int ad_knight_attn1 = 11952;
constexpr int ad_knight_attn2 = 11953;
constexpr int ad_knight_attn3 = 11954;
constexpr int ad_knight_attn4 = 11955;
constexpr int ad_knight_stand1 = 11956;
constexpr int ad_knight_stand2 = 11957;
constexpr int ad_knight_stand3 = 11958;
constexpr int ad_knight_stand4 = 11959;
constexpr int ad_knight_stand5 = 11960;
constexpr int ad_knight_stand6 = 11961;
constexpr int ad_knight_stand7 = 11962;
constexpr int ad_knight_stand8 = 11963;
constexpr int ad_knight_stand9 = 11964;
constexpr int ad_knight_walk1 = 11965;
constexpr int ad_knight_walk2 = 11966;
constexpr int ad_knight_walk3 = 11967;
constexpr int ad_knight_walk4 = 11968;
constexpr int ad_knight_walk5 = 11969;
constexpr int ad_knight_walk6 = 11970;
constexpr int ad_knight_walk7 = 11971;
constexpr int ad_knight_walk8 = 11972;
constexpr int ad_knight_walk9 = 11973;
constexpr int ad_knight_walk10 = 11974;
constexpr int ad_knight_walk11 = 11975;
constexpr int ad_knight_walk12 = 11976;
constexpr int ad_knight_walk13 = 11977;
constexpr int ad_knight_walk14 = 11978;
constexpr int ad_knight_run1 = 11979;
constexpr int ad_knight_run2 = 11980;
constexpr int ad_knight_run3 = 11981;
constexpr int ad_knight_run4 = 11982;
constexpr int ad_knight_run5 = 11983;
constexpr int ad_knight_run6 = 11984;
constexpr int ad_knight_run7 = 11985;
constexpr int ad_knight_run8 = 11986;
constexpr int ad_knight_runatk1 = 11987;
constexpr int ad_knight_runatk2 = 11988;
constexpr int ad_knight_runatk3 = 11989;
constexpr int ad_knight_runatk4 = 11990;
constexpr int ad_knight_runatk5 = 11991;
constexpr int ad_knight_runatk6 = 11992;
constexpr int ad_knight_runatk7 = 11993;
constexpr int ad_knight_runatk8 = 11994;
constexpr int ad_knight_runatk9 = 11995;
constexpr int ad_knight_runatk10 = 11996;
constexpr int ad_knight_runatk11 = 11997;
constexpr int ad_knight_atk1 = 11998;
constexpr int ad_knight_atk2 = 11999;
constexpr int ad_knight_atk3 = 12000;
constexpr int ad_knight_atk4 = 12001;
constexpr int ad_knight_atk5 = 12002;
constexpr int ad_knight_atk6 = 12003;
constexpr int ad_knight_atk7 = 12004;
constexpr int ad_knight_atk8 = 12005;
constexpr int ad_knight_atk9 = 12006;
constexpr int ad_knight_atk10 = 12007;
constexpr int ad_knight_melee = 12008;
constexpr int ad_knight_pain1 = 12009;
constexpr int ad_knight_pain2 = 12010;
constexpr int ad_knight_pain3 = 12011;
constexpr int ad_knight_painb1 = 12012;
constexpr int ad_knight_painb2 = 12013;
constexpr int ad_knight_painb3 = 12014;
constexpr int ad_knight_painb4 = 12015;
constexpr int ad_knight_painb5 = 12016;
constexpr int ad_knight_painb6 = 12017;
constexpr int ad_knight_painb7 = 12018;
constexpr int ad_knight_painb8 = 12019;
constexpr int ad_knight_painb9 = 12020;
constexpr int ad_knight_painb10 = 12021;
constexpr int ad_knight_painb11 = 12022;
constexpr int ad_knight_pain = 12023;
constexpr int ad_knight_die1 = 12024;
constexpr int ad_knight_die2 = 12025;
constexpr int ad_knight_die3 = 12026;
constexpr int ad_knight_die4 = 12027;
constexpr int ad_knight_die5 = 12028;
constexpr int ad_knight_die6 = 12029;
constexpr int ad_knight_die7 = 12030;
constexpr int ad_knight_die8 = 12031;
constexpr int ad_knight_die9 = 12032;
constexpr int ad_knight_die10 = 12033;
constexpr int ad_knight_dieb1 = 12034;
constexpr int ad_knight_dieb2 = 12035;
constexpr int ad_knight_dieb3 = 12036;
constexpr int ad_knight_dieb4 = 12037;
constexpr int ad_knight_dieb5 = 12038;
constexpr int ad_knight_dieb6 = 12039;
constexpr int ad_knight_dieb7 = 12040;
constexpr int ad_knight_dieb8 = 12041;
constexpr int ad_knight_dieb9 = 12042;
constexpr int ad_knight_dieb10 = 12043;
constexpr int ad_knight_dieb11 = 12044;
constexpr int ad_knight_die = 12045;
constexpr int ad_knight_sword_sound = 12046;
constexpr int ad_knight_aistates = 12047;
constexpr int ad_knight_wakeup = 12048;
constexpr int ad_knight_statue = 12049;
constexpr int ad_monster_knight = 12050;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_mon_knight_mdl {68573}; // "progs/mon_knight.mdl"
constexpr game::StrImm progs_w_knightsword_mdl {68737}; // "progs/w_knightsword.mdl"
constexpr game::StrImm statue_comidle_wav {68721}; // "statue/comidle.wav"
constexpr game::StrImm statue_death_wav {61969}; // "statue/death.wav"
constexpr game::StrImm statue_hurt_wav {68723}; // "statue/hurt.wav"
constexpr game::StrImm statue_idle1_wav {68719}; // "statue/idle1.wav"
constexpr game::StrImm statue_idle2_wav {68720}; // "statue/idle2.wav"
constexpr game::StrImm statue_sight_wav {68722}; // "statue/sight.wav"
constexpr game::StrImm was_slashed_by_a_knight_nl {56600}; // " was slashed by a Knight\n"
constexpr game::StrImm was_smashed_by_a_stone_knight {68738}; // " was smashed by a Stone Knight\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_knight.qc:84
static void ad_knight_idlea1_act (Ent)
{
	QCPP_VM ();
	// void() ad_knight_idlea1 =[ $idlea1, ad_knight_idlea2 ] {
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_LOOKLEFT; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->VR_ATT_DAGGER_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:105
static void ad_knight_idleb1_act (Ent)
{
	QCPP_VM ();
	// void() ad_knight_idleb1 =[ $idleb1, ad_knight_idleb2 ] {
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_LOOKRIGHT; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:124
static void ad_knight_kneelup1_act (Ent)
{
	// void() ad_knight_kneelup1 =[ $kneelup1, ad_knight_kneelup2 ] {
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_STANDING; ad_ai_stand(); ad_monster_idle_sound();};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_stand ();
	qc::ad_monster_idle_sound (game::self ());
}

// ad/ad_mon_knight.qc:141
static void ad_knight_runup1_act (Ent self)
{
	// void() ad_knight_runup1 =[ $kneelrun1, ad_knight_runup2 ] {
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	self.set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_STANDING; ad_monster_idle_sound();};
	self.set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_monster_idle_sound (self);
}

// ad/ad_mon_knight.qc:154
static void ad_knight_kneel1_act (Ent)
{
	QCPP_VM ();
	// void() ad_knight_kneel1 =[ $kneel1, ad_knight_kneel2 ] {
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_KNEELING; ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:165
static void ad_knight_kneeldn1_act (Ent)
{
	QCPP_VM ();
	// void() ad_knight_kneeldn1 =[ $kneeldn1, ad_knight_kneeldn2 ] {
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_KNEELING; ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->AID_LAVA_NAILS_);
	qc::ad_ai_stand ();
}

// ad/ad_mon_knight.qc:179
static void ad_knight_attn1_act (Ent)
{
	QCPP_VM ();
	// void() ad_knight_attn1 =[ $attn1,  ad_knight_attn2 ] {
	// self.ad_startingpose = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// self.ad_idlebusy = ad_KNIGHT_ATTENTION; ad_ai_stand(); ad_monster_idle_sound();};
	game::self ().set (&qfields::ad_idlebusy, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	qc::ad_ai_stand ();
	qc::ad_monster_idle_sound (game::self ());
}

// ad/ad_mon_knight.qc:187
static void ad_knight_stand1_act (Ent)
{
	QCPP_VM ();
	// void() ad_knight_stand1 =[ $stand1, ad_knight_stand2 ] {
	// if (self.ad_startingpose == ad_KNIGHT_KNEELING) ad_knight_kneel1();
	if (E (G->self)->ad_startingpose == G->AID_LAVA_NAILS_)
	{
		game::playFrame (G->ad_knight_kneel1);
		// };
		return;
	}
	// else if (self.ad_startingpose == ad_KNIGHT_ATTENTION) ad_knight_attn1();
	if (E (G->self)->ad_startingpose == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		game::playFrame (G->ad_knight_attn1);
		// };
		return;
	}
	// else if (self.ad_startingpose == ad_KNIGHT_LOOKLEFT) ad_knight_idlea1();
	if (E (G->self)->ad_startingpose == G->VR_ATT_DAGGER_)
	{
		game::playFrame (G->ad_knight_idlea1);
		// };
		return;
	}
	// else if (self.ad_startingpose == ad_KNIGHT_LOOKRIGHT) ad_knight_idleb1();
	if (E (G->self)->ad_startingpose == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		game::playFrame (G->ad_knight_idleb1);
		// };
		return;
	}
	// self.ad_startingpose = self.ad_idlebusy = ad_KNIGHT_STANDING;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	game::self ().set (&qfields::ad_startingpose, 0.0f);
	// ad_ai_stand(); ad_monster_idle_sound();
	qc::ad_ai_stand ();
	qc::ad_monster_idle_sound (game::self ());
	// };
}

// ad/ad_mon_knight.qc:205
static void ad_knight_stand9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_knight_stand9 =[ $stand9, ad_knight_stand1 ] {
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_idlebusy = ad_KNIGHT_STANDING;
	self.set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION && self.ad_weaponswitch < time) {
	F (OFS_RETURN) = qbi::random ();
	t0 = QI (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_);
	if (t0)
	{
		t1 = self->ad_weaponswitch < G->time;
	}
	if (QF (t0) && t1)
	{
		// self.ad_weaponswitch = time + 1 + random()*3;
		t0 = QI (G->time + 1.0f);
		t1 = qbi::random () * 3.0f;
		t0 = QI (QF (t0) + t1);
		self.set (&qfields::ad_weaponswitch, QF (t0));
		// self.ad_idlebusy = ad_TRUE;
		self.set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// if (self.lefty == 1) self.think = ad_knight_idlea1; // Look left
		if (self->lefty == 1.0f)
		{
			self.set (&qfields::think, G->ad_knight_idlea1);
			// };
			return;
		}
		// else self.think = ad_knight_idleb1;     // Look right
		self.set (&qfields::think, G->ad_knight_idleb1);
	}
	// };
}

// ad/ad_mon_knight.qc:220
static void ad_knight_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_knight_walk1 =[ $walk1,  ad_knight_walk2 ] {
	// ad_monster_footstep(ad_FALSE); ad_monster_idle_sound(); ad_ai_walk(3);};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_knight.qc:273
void ad_knight_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_melee);
	bool t0;
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) ad_knight_atk1 ();
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (t0)
	{
		game::playFrame (G->ad_knight_atk1, self);
		// };
		return;
	}
	// else ad_knight_runatk1 ();
	game::playFrame (G->ad_knight_runatk1, self);
	// };
}

// ad/ad_mon_knight.qc:297
void ad_knight_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_pain);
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
			// if (random() < 0.85) ad_knight_pain1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				game::playFrame (G->ad_knight_pain1);
				// else {
				return;
			}
			// self.ad_pain_finished = time + 2;  // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_knight_painb1 ();     // Cool stumble, hand over mouth
			game::playFrame (G->ad_knight_painb1, self);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// ad_knight_painb1 ();
			game::playFrame (G->ad_knight_painb1, self);
		}
		// };
	}
}

// ad/ad_mon_knight.qc:350
void ad_knight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_knight_die1 ();  // Forward
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_knight_die1);
			// };
			return;
		}
		// else ad_knight_dieb1 ();     // Backward
		game::playFrame (G->ad_knight_dieb1);
	}
	// };
}

// ad/ad_mon_knight.qc:364
void ad_knight_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_sword_sound);
	bool t0;
	// if (random() > 0.5) sound (self, ad_CHAN_WEAPON, "knight/sword2.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		qc::sound (self, G->TRUE_, qstr::knight_sword2_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "knight/sword1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::knight_sword1_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_knight.qc:371
void ad_knight_aistates (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_aistates);
	// self.ad_th_stand = ad_knight_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_knight_stand1);
	// self.ad_th_walk = ad_knight_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_knight_walk1);
	// self.ad_th_run = ad_knight_run1;   // Running
	self.set (&qfields::ad_th_run, G->ad_knight_run1);
	// self.ad_th_melee = ad_knight_melee;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_knight_melee);
	// self.ad_th_pain = ad_knight_pain;   // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_knight_pain);
	// self.ad_th_die = ad_knight_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_knight_die);
	// };
}

// ad/ad_mon_knight.qc:382
void ad_knight_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_wakeup);
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_spawnstatue = ad_FALSE;   // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// ad_knight_aistates();     // Restore AI state functions
	qc::ad_knight_aistates (self);
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_knight.qc:396
void ad_knight_statue (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_knight_statue);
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
		// self.think = ad_knight_statue;
	}
	self.set (&qfields::think, G->ad_knight_statue);
	// self.nextthink = time + 5 + random()*5;
	t0 = G->time + 5.0f;
	t1 = qbi::random () * 5.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_mon_knight.qc:424
void ad_monster_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_knight);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_knight.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_knight_mdl);
	// self.ad_headmdl = "progs/h_knight.mdl";  // Large head
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_knight_mdl);
	// self.ad_gib1mdl = "progs/w_knightsword.mdl"; // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_knightsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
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
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_idle_sound = "statue/idle1.wav";
		game::self ().set (&qfields::ad_idle_sound, qstr::statue_idle1_wav);
		// self.ad_idle_sound2 = "statue/idle2.wav";
		game::self ().set (&qfields::ad_idle_sound2, qstr::statue_idle2_wav);
		// self.ad_idle_soundcom = "statue/comidle.wav";
		game::self ().set (&qfields::ad_idle_soundcom, qstr::statue_comidle_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		// precache_sound (self.ad_idle_sound2);
		bi::precache_sound (E (G->self)->ad_idle_sound2);
		// precache_sound (self.ad_idle_soundcom);
		bi::precache_sound (E (G->self)->ad_idle_soundcom);
		// self.ad_sight_sound = "statue/sight.wav";
		game::self ().set (&qfields::ad_sight_sound, qstr::statue_sight_wav);
		// self.ad_pain_sound = "statue/hurt.wav";
		game::self ().set (&qfields::ad_pain_sound, qstr::statue_hurt_wav);
		// self.ad_death_sound = "statue/death.wav";
		game::self ().set (&qfields::ad_death_sound, qstr::statue_death_wav);
		// self.ad_gib1skin = 1;     // Stoney sword
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
		// ad_precache_stonegibs();    // Cache gib models
		qc::ad_precache_stonegibs ();
		// self.ad_gibtype = ad_GIBTYPE_STONE;  // Stoney gibs!
		game::self ().set (&qfields::ad_gibtype, G->TRUE_);
		// self.ad_gib2mdl = self.ad_gib3mdl = ad_string_null;
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
		// else {
		// self.ad_idle_sound = "knight/idle.wav";
	}
	else
	{
		game::self ().set (&qfields::ad_idle_sound, qstr::knight_idle_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		// self.ad_sight_sound = "knight/ksight.wav";
		game::self ().set (&qfields::ad_sight_sound, qstr::knight_ksight_wav);
		// self.ad_pain_sound = "knight/khurt.wav";
		game::self ().set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
		// self.ad_death_sound = "knight/kdeath.wav";
		game::self ().set (&qfields::ad_death_sound, qstr::knight_kdeath_wav);
		// if (self.ad_poisonous) {
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			// ad_precache_poisongibs();   // precache gibs
			qc::ad_precache_poisongibs ();
			// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
			game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
			// if (!self.ad_exactskin) self.ad_exactskin = 3; // Swampy skin
			if (!QI (E (G->self)->ad_exactskin))
			{
				game::self ().set (&qfields::ad_exactskin, 3.0f);
			}
			// precache_sound (self.ad_sight_sound);
		}
	}
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	// precache_sound ("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound ("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = ad_HP_MONKNIGHT;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_PROP_BREAK_HEALTH_);
	}
	// self.ad_gibhealth = -40;    // Not easy to gib
	game::self ().set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;    // Light pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Can do long stagger animation
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;  // Light soldier feet
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.skin = 0;      // Always reset (use exactskin)
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_th_die = ad_knight_die;   // Face meets floor
	game::self ().set (&qfields::ad_th_die, G->ad_knight_die);
	// self.ad_deathstring = " was slashed by a Knight\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_slashed_by_a_knight_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
		// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous and stone!
		game::self ().set (&qfields::ad_poisonous, 0.0f);
		// self.ad_resist_nails = 0.5;  // Tough skin for nails
		game::self ().set (&qfields::ad_resist_nails, 0.5f);
		// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
		game::self ().set (&qfields::ad_reflectnails, G->TRUE_);
		// if (!self.ad_exactskin) self.ad_exactskin = 4; // Stone skin
		if (!QI (E (G->self)->ad_exactskin))
		{
			game::self ().set (&qfields::ad_exactskin, 4.0f);
		}
		// self.ad_pain_flinch = 40;   // Doubled
		game::self ().set (&qfields::ad_pain_flinch, 40.0f);
		// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
		game::self ().set (&qfields::ad_pain_longanim, 0.0f);
		// self.ad_pain_timeout = 2;   // HK pain threshold
		game::self ().set (&qfields::ad_pain_timeout, 2.0f);
		// self.ad_steptype = ad_FS_TYPEHEAVY; // heavy stone feet!
		game::self ().set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
		// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
		game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		// self.ad_deathstring = " was smashed by a Stone Knight\n";
		game::self ().set (&qfields::ad_deathstring, qstr::was_smashed_by_a_stone_knight);
		// if (self.spawnflags & ad_MON_NOTFROZEN) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.spawnflags = self.spawnflags - ad_MON_STATUE;
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->VR_ATT_DAGGER_);
			// ad_knight_aistates();   // setup AI state functions
			qc::ad_knight_aistates (game::self ());
			// else {
			// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		}
		else
		{
			game::self ().set (&qfields::ad_spawnstatue, G->TRUE_);
			// self.ad_th_stand = ad_knight_statue; // Stone idle sound
			game::self ().set (&qfields::ad_th_stand, G->ad_knight_statue);
			// self.ad_think1 = ad_knight_wakeup; // Wakeup function when triggered
			game::self ().set (&qfields::ad_think1, G->ad_knight_wakeup);
			// if (!self.pos1_x) {
			if (!QI (E (G->self)->pos1.x))
			{
				// self.pos1_x = $attackb1; // Default pose (attacking)
				QSETF (G->self, fld::pos1_x, 542001, 42.0f);
				// self.pos1_y = $attackb10;
				QSETF (G->self, fld::pos1_y, 542003, 51.0f);
			}
			// if (self.frame > 0) {
			if (E (G->self)->frame > 0.0f)
			{
				// self.pos1_x = self.pos1_y = self.frame;
				t0 = E (G->self)->frame;
				QSETF (G->self, fld::pos1_y, 542009, t0);
				QSETF (G->self, fld::pos1_x, 542011, t0);
			}
			// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
			F (OFS_RETURN) = qbi::fabs (E (G->self)->pos1.y - E (G->self)->pos1.x);
			QSETF (G->self, fld::pos1_z, 542017, F (OFS_RETURN));
			// self.frame = self.pos1_x;  // Setup frame / pose
			game::self ().set (&qfields::frame, E (G->self)->pos1.x);
			// else {
			// if (self.ad_exactskin < 0) self.ad_randomskin = 4;
		}
	}
	else
	{
		if (E (G->self)->ad_exactskin < 0.0f)
		{
			game::self ().set (&qfields::ad_randomskin, 4.0f);
		}
		// if (!self.ad_exactskin && world.ad_knight_defskin > 0)
		t0 = !E (G->self)->ad_exactskin;
		if (QI (t0))
		{
			t1 = QI (E (G->world)->ad_knight_defskin > 0.0f);
		}
		if (t0 && QF (t1))
		{
			// self.ad_exactskin = world.ad_knight_defskin;
			game::self ().set (&qfields::ad_exactskin, E (G->world)->ad_knight_defskin);
		}
		// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
		game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
		// self.ad_classgroup = ad_CG_KNIGHT; // Classic tincan!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_KNIGHT);
		// ad_knight_aistates();    // setup AI state functions
		qc::ad_knight_aistates (game::self ());
		// self.ad_classtype = ad_CT_MONKNIGHT;
	}
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_knight[] = {
	// ad/ad_mon_knight.qc:84
	{fnum::ad_knight_idlea1, 87, fnum::ad_knight_idlea2, ad_knight_idlea1_act}, // $idlea1
	{fnum::ad_knight_idlea2, 88, fnum::ad_knight_idlea3, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea2
	{fnum::ad_knight_idlea3, 89, fnum::ad_knight_idlea4, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea3
	{fnum::ad_knight_idlea4, 90, fnum::ad_knight_idlea5, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea4
	{fnum::ad_knight_idlea5, 91, fnum::ad_knight_idlea6, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea5
	{fnum::ad_knight_idlea6, 92, fnum::ad_knight_idlea7, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea6
	{fnum::ad_knight_idlea7, 93, fnum::ad_knight_idlea8, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea7
	{fnum::ad_knight_idlea8, 94, fnum::ad_knight_idlea9, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea8
	{fnum::ad_knight_idlea9, 95, fnum::ad_knight_idlea10, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea9
	{fnum::ad_knight_idlea10, 96, fnum::ad_knight_idlea11, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea10
	{fnum::ad_knight_idlea11, 97, fnum::ad_knight_idlea12, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea11
	{fnum::ad_knight_idlea12, 98, fnum::ad_knight_idlea13, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea12
	{fnum::ad_knight_idlea13, 99, fnum::ad_knight_idlea14, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea13
	{fnum::ad_knight_idlea14, 100, fnum::ad_knight_idlea15, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea14
	{fnum::ad_knight_idlea15, 101, fnum::ad_knight_idlea16, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea15
	{fnum::ad_knight_idlea16, 102, fnum::ad_knight_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea16

	// ad/ad_mon_knight.qc:105
	{fnum::ad_knight_idleb1, 103, fnum::ad_knight_idleb2, ad_knight_idleb1_act}, // $idleb1
	{fnum::ad_knight_idleb2, 104, fnum::ad_knight_idleb3, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb2
	{fnum::ad_knight_idleb3, 105, fnum::ad_knight_idleb4, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb3
	{fnum::ad_knight_idleb4, 106, fnum::ad_knight_idleb5, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb4
	{fnum::ad_knight_idleb5, 107, fnum::ad_knight_idleb6, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb5
	{fnum::ad_knight_idleb6, 108, fnum::ad_knight_idleb7, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb6
	{fnum::ad_knight_idleb7, 109, fnum::ad_knight_idleb8, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb7
	{fnum::ad_knight_idleb8, 110, fnum::ad_knight_idleb9, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb8
	{fnum::ad_knight_idleb9, 111, fnum::ad_knight_idleb10, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb9
	{fnum::ad_knight_idleb10, 112, fnum::ad_knight_idleb11, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb10
	{fnum::ad_knight_idleb11, 113, fnum::ad_knight_idleb12, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb11
	{fnum::ad_knight_idleb12, 114, fnum::ad_knight_idleb13, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb12
	{fnum::ad_knight_idleb13, 115, fnum::ad_knight_idleb14, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb13
	{fnum::ad_knight_idleb14, 116, fnum::ad_knight_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb14

	// ad/ad_mon_knight.qc:124
	{fnum::ad_knight_kneelup1, 144, fnum::ad_knight_kneelup2, ad_knight_kneelup1_act}, // $kneelup1
	{fnum::ad_knight_kneelup2, 145, fnum::ad_knight_kneelup3, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup2
	{fnum::ad_knight_kneelup3, 146, fnum::ad_knight_kneelup4, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup3
	{fnum::ad_knight_kneelup4, 147, fnum::ad_knight_kneelup5, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup4
	{fnum::ad_knight_kneelup5, 148, fnum::ad_knight_kneelup6, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup5
	{fnum::ad_knight_kneelup6, 149, fnum::ad_knight_kneelup7, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup6
	{fnum::ad_knight_kneelup7, 150, fnum::ad_knight_kneelup8, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup7
	{fnum::ad_knight_kneelup8, 151, fnum::ad_knight_kneelup9, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup8
	{fnum::ad_knight_kneelup9, 152, fnum::ad_knight_kneelup10, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup9
	{fnum::ad_knight_kneelup10, 153, fnum::ad_knight_kneelup11, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup10
	{fnum::ad_knight_kneelup11, 154, fnum::ad_knight_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $kneelup11

	// ad/ad_mon_knight.qc:141
	{fnum::ad_knight_runup1, 155, fnum::ad_knight_runup2, ad_knight_runup1_act}, // $kneelrun1
	{fnum::ad_knight_runup2, 156, fnum::ad_knight_runup3}, // $kneelrun2
	{fnum::ad_knight_runup3, 157, fnum::ad_knight_runup4}, // $kneelrun3
	{fnum::ad_knight_runup4, 158, fnum::ad_knight_runup5}, // $kneelrun4
	{fnum::ad_knight_runup5, 159, fnum::ad_knight_runup6, [] (Ent self) { qc::ad_ai_face (self); }}, // $kneelrun5
	{fnum::ad_knight_runup6, 160, fnum::ad_knight_runup7, [] (Ent self) { qc::ad_ai_face (self); }}, // $kneelrun6
	{fnum::ad_knight_runup7, 161, fnum::ad_knight_runup8, [] (Ent self) { qc::ad_ai_face (self); }}, // $kneelrun7
	{fnum::ad_knight_runup8, 162, fnum::ad_knight_run1, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $kneelrun8

	// ad/ad_mon_knight.qc:154
	{fnum::ad_knight_kneel1, 138, fnum::ad_knight_kneel2, ad_knight_kneel1_act}, // $kneel1
	{fnum::ad_knight_kneel2, 139, fnum::ad_knight_kneel3, [] (Ent) { qc::ad_ai_stand (); }}, // $kneel2
	{fnum::ad_knight_kneel3, 140, fnum::ad_knight_kneel4, [] (Ent) { qc::ad_ai_stand (); }}, // $kneel3
	{fnum::ad_knight_kneel4, 141, fnum::ad_knight_kneel5, [] (Ent) { qc::ad_ai_stand (); }}, // $kneel4
	{fnum::ad_knight_kneel5, 142, fnum::ad_knight_kneel6, [] (Ent) { qc::ad_ai_stand (); }}, // $kneel5
	{fnum::ad_knight_kneel6, 143, fnum::ad_knight_kneel1, [] (Ent) { qc::ad_ai_stand (); }}, // $kneel6

	// ad/ad_mon_knight.qc:165
	{fnum::ad_knight_kneeldn1, 129, fnum::ad_knight_kneeldn2, ad_knight_kneeldn1_act}, // $kneeldn1
	{fnum::ad_knight_kneeldn2, 130, fnum::ad_knight_kneeldn3, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn2
	{fnum::ad_knight_kneeldn3, 131, fnum::ad_knight_kneeldn4, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn3
	{fnum::ad_knight_kneeldn4, 132, fnum::ad_knight_kneeldn5, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn4
	{fnum::ad_knight_kneeldn5, 133, fnum::ad_knight_kneeldn6, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn5
	{fnum::ad_knight_kneeldn6, 134, fnum::ad_knight_kneeldn7, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn6
	{fnum::ad_knight_kneeldn7, 135, fnum::ad_knight_kneeldn8, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn7
	{fnum::ad_knight_kneeldn8, 136, fnum::ad_knight_kneeldn9, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn8
	{fnum::ad_knight_kneeldn9, 137, fnum::ad_knight_kneel1, [] (Ent) { qc::ad_ai_stand (); }}, // $kneeldn9

	// ad/ad_mon_knight.qc:179
	{fnum::ad_knight_attn1, 121, fnum::ad_knight_attn2, ad_knight_attn1_act}, // $attn1
	{fnum::ad_knight_attn2, 122, fnum::ad_knight_attn3, [] (Ent) { qc::ad_ai_stand (); }}, // $attn2
	{fnum::ad_knight_attn3, 123, fnum::ad_knight_attn4, [] (Ent) { qc::ad_ai_stand (); }}, // $attn3
	{fnum::ad_knight_attn4, 124, fnum::ad_knight_attn1, [] (Ent) { qc::ad_ai_stand (); }}, // $attn4

	// ad/ad_mon_knight.qc:187
	{fnum::ad_knight_stand1, 0, fnum::ad_knight_stand2, ad_knight_stand1_act}, // $stand1
	{fnum::ad_knight_stand2, 1, fnum::ad_knight_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_knight_stand3, 2, fnum::ad_knight_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_knight_stand4, 3, fnum::ad_knight_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_knight_stand5, 4, fnum::ad_knight_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_knight_stand6, 5, fnum::ad_knight_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_knight_stand7, 6, fnum::ad_knight_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_knight_stand8, 7, fnum::ad_knight_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_knight_stand9, 8, fnum::ad_knight_stand1, ad_knight_stand9_act}, // $stand9

	// ad/ad_mon_knight.qc:220
	{fnum::ad_knight_walk1, 52, fnum::ad_knight_walk2, ad_knight_walk1_act}, // $walk1
	{fnum::ad_knight_walk2, 53, fnum::ad_knight_walk3, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk2
	{fnum::ad_knight_walk3, 54, fnum::ad_knight_walk4, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk3
	{fnum::ad_knight_walk4, 55, fnum::ad_knight_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_knight_walk5, 56, fnum::ad_knight_walk6, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk5
	{fnum::ad_knight_walk6, 57, fnum::ad_knight_walk7, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk6
	{fnum::ad_knight_walk7, 58, fnum::ad_knight_walk8, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk7
	{fnum::ad_knight_walk8, 59, fnum::ad_knight_walk9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (4.0f); }}, // $walk8
	{fnum::ad_knight_walk9, 60, fnum::ad_knight_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_knight_walk10, 61, fnum::ad_knight_walk11, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk10
	{fnum::ad_knight_walk11, 62, fnum::ad_knight_walk12, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk11
	{fnum::ad_knight_walk12, 63, fnum::ad_knight_walk13, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk12
	{fnum::ad_knight_walk13, 64, fnum::ad_knight_walk14, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk13
	{fnum::ad_knight_walk14, 65, fnum::ad_knight_walk1, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk14

	// ad/ad_mon_knight.qc:237
	{fnum::ad_knight_run1, 9, fnum::ad_knight_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (16.0f); }}, // $runb1
	{fnum::ad_knight_run2, 10, fnum::ad_knight_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (20.0f); }}, // $runb2
	{fnum::ad_knight_run3, 11, fnum::ad_knight_run4, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $runb3
	{fnum::ad_knight_run4, 12, fnum::ad_knight_run5, [] (Ent) { qc::ad_ai_run (7.0f); }}, // $runb4
	{fnum::ad_knight_run5, 13, fnum::ad_knight_run6, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $runb5
	{fnum::ad_knight_run6, 14, fnum::ad_knight_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (20.0f); }}, // $runb6
	{fnum::ad_knight_run7, 15, fnum::ad_knight_run8, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $runb7
	{fnum::ad_knight_run8, 16, fnum::ad_knight_run1, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $runb8

	// ad/ad_mon_knight.qc:247
	{fnum::ad_knight_runatk1, 17, fnum::ad_knight_runatk2, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); }}, // $runattack1
	{fnum::ad_knight_runatk2, 18, fnum::ad_knight_runatk3, [] (Ent self) { qc::ad_ai_charge_side (self); }}, // $runattack2
	{fnum::ad_knight_runatk3, 19, fnum::ad_knight_runatk4, [] (Ent self) { qc::ad_ai_charge_side (self); }}, // $runattack3
	{fnum::ad_knight_runatk4, 20, fnum::ad_knight_runatk5, [] (Ent self) { qc::ad_knight_sword_sound (self); qc::ad_ai_charge_side (self); }}, // $runattack4
	{fnum::ad_knight_runatk5, 21, fnum::ad_knight_runatk6, [] (Ent) { qc::ad_ai_melee_side (); }}, // $runattack5
	{fnum::ad_knight_runatk6, 22, fnum::ad_knight_runatk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_melee_side (); }}, // $runattack6
	{fnum::ad_knight_runatk7, 23, fnum::ad_knight_runatk8, [] (Ent) { qc::ad_ai_melee_side (); }}, // $runattack7
	{fnum::ad_knight_runatk8, 24, fnum::ad_knight_runatk9, [] (Ent) { qc::ad_ai_melee_side (); }}, // $runattack8
	{fnum::ad_knight_runatk9, 25, fnum::ad_knight_runatk10, [] (Ent) { qc::ad_ai_melee_side (); }}, // $runattack9
	{fnum::ad_knight_runatk10, 26, fnum::ad_knight_runatk11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge_side (self); }}, // $runattack10
	{fnum::ad_knight_runatk11, 27, fnum::ad_knight_run1, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $runattack11

	// ad/ad_mon_knight.qc:260
	{fnum::ad_knight_atk1, 42, fnum::ad_knight_atk2, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $attackb1
	{fnum::ad_knight_atk2, 43, fnum::ad_knight_atk3, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $attackb2
	{fnum::ad_knight_atk3, 44, fnum::ad_knight_atk4, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attackb3
	{fnum::ad_knight_atk4, 45, fnum::ad_knight_atk5, [] (Ent self) { qc::ad_knight_sword_sound (self); qc::ad_ai_charge (self, 0.0f); }}, // $attackb4
	{fnum::ad_knight_atk5, 46, fnum::ad_knight_atk6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 3.0f); }}, // $attackb5
	{fnum::ad_knight_atk6, 47, fnum::ad_knight_atk7, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); }}, // $attackb6
	{fnum::ad_knight_atk7, 48, fnum::ad_knight_atk8, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); qc::ad_ai_melee (); }}, // $attackb7
	{fnum::ad_knight_atk8, 49, fnum::ad_knight_atk9, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $attackb8
	{fnum::ad_knight_atk9, 50, fnum::ad_knight_atk10, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $attackb9
	{fnum::ad_knight_atk10, 51, fnum::ad_knight_run1, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $attackb10

	// ad/ad_mon_knight.qc:279
	{fnum::ad_knight_pain1, 28, fnum::ad_knight_pain2}, // $pain1
	{fnum::ad_knight_pain2, 29, fnum::ad_knight_pain3}, // $pain2
	{fnum::ad_knight_pain3, 30, fnum::ad_knight_run1}, // $pain3

	// ad/ad_mon_knight.qc:283
	{fnum::ad_knight_painb1, 31, fnum::ad_knight_painb2, [] (Ent self) { qc::ad_ai_painforward (self, 0.0f); }}, // $painb1
	{fnum::ad_knight_painb2, 32, fnum::ad_knight_painb3, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painb2
	{fnum::ad_knight_painb3, 33, fnum::ad_knight_painb4}, // $painb3
	{fnum::ad_knight_painb4, 34, fnum::ad_knight_painb5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painb4
	{fnum::ad_knight_painb5, 35, fnum::ad_knight_painb6, [] (Ent self) { qc::ad_ai_painforward (self, 2.0f); }}, // $painb5
	{fnum::ad_knight_painb6, 36, fnum::ad_knight_painb7, [] (Ent self) { qc::ad_ai_painforward (self, 4.0f); }}, // $painb6
	{fnum::ad_knight_painb7, 37, fnum::ad_knight_painb8, [] (Ent self) { qc::ad_ai_painforward (self, 2.0f); }}, // $painb7
	{fnum::ad_knight_painb8, 38, fnum::ad_knight_painb9, [] (Ent self) { QCPP_VM (); qc::ad_ai_painforward (self, 5.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painb8
	{fnum::ad_knight_painb9, 39, fnum::ad_knight_painb10, [] (Ent self) { qc::ad_ai_painforward (self, 5.0f); }}, // $painb9
	{fnum::ad_knight_painb10, 40, fnum::ad_knight_painb11, [] (Ent self) { qc::ad_ai_painforward (self, 0.0f); }}, // $painb10
	{fnum::ad_knight_painb11, 41, fnum::ad_knight_run1}, // $painb11

	// ad/ad_mon_knight.qc:322
	{fnum::ad_knight_die1, 66, fnum::ad_knight_die2}, // $death1
	{fnum::ad_knight_die2, 67, fnum::ad_knight_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_knight_die3, 68, fnum::ad_knight_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_knight_die4, 69, fnum::ad_knight_die5}, // $death4
	{fnum::ad_knight_die5, 70, fnum::ad_knight_die6}, // $death5
	{fnum::ad_knight_die6, 71, fnum::ad_knight_die7}, // $death6
	{fnum::ad_knight_die7, 72, fnum::ad_knight_die8}, // $death7
	{fnum::ad_knight_die8, 73, fnum::ad_knight_die9}, // $death8
	{fnum::ad_knight_die9, 74, fnum::ad_knight_die10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death9
	{fnum::ad_knight_die10, 75, fnum::ad_knight_die10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death10

	// ad/ad_mon_knight.qc:335
	{fnum::ad_knight_dieb1, 76, fnum::ad_knight_dieb2}, // $deathb1
	{fnum::ad_knight_dieb2, 77, fnum::ad_knight_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_knight_dieb3, 78, fnum::ad_knight_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_knight_dieb4, 79, fnum::ad_knight_dieb5}, // $deathb4
	{fnum::ad_knight_dieb5, 80, fnum::ad_knight_dieb6}, // $deathb5
	{fnum::ad_knight_dieb6, 81, fnum::ad_knight_dieb7}, // $deathb6
	{fnum::ad_knight_dieb7, 82, fnum::ad_knight_dieb8}, // $deathb7
	{fnum::ad_knight_dieb8, 83, fnum::ad_knight_dieb9}, // $deathb8
	{fnum::ad_knight_dieb9, 84, fnum::ad_knight_dieb10}, // $deathb9
	{fnum::ad_knight_dieb10, 85, fnum::ad_knight_dieb11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb10
	{fnum::ad_knight_dieb11, 86, fnum::ad_knight_dieb11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb11
};
// clang-format on
extern const game::FrameTable ad_mon_knight_frames {frames_ad_mon_knight, (int)Q_COUNTOF (frames_ad_mon_knight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_knight_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_melee (game::self ());
	QCPP_DONEG ();
}
void ad_knight_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_knight_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_die ();
	QCPP_DONEG ();
}
void ad_knight_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_knight_aistates ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_aistates (game::self ());
	QCPP_DONEG ();
}
void ad_knight_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_knight_statue ()
{
	float* const qg = qcvm->globals;
	qc::ad_knight_statue (game::self ());
	QCPP_DONEG ();
}
void ad_monster_knight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_knight ();
	QCPP_DONEG ();
}
} // namespace qct
