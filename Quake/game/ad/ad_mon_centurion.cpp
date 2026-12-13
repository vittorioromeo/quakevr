// ad_mon_centurion.cpp -- the game code of QuakeC's ad/ad_mon_centurion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_cent_hover_wav {68882}; // "enforcer/cent_hover.wav"
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_elim_pg_load_wav {68759}; // "enforcer/elim_pg_load.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm progs_h_centurion_mdl {68884}; // "progs/h_centurion.mdl"
constexpr game::StrImm progs_mon_centurion_mdl {68883}; // "progs/mon_centurion.mdl"
constexpr game::StrImm was_vaporized_by_a_centurion_nl {68888}; // " was vaporized by a Centurion\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_centurion.qc:35
void ad_centurionhover (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_centurionhover);
	float t0, t1;
	// if (self.waitmin < time) {
	if (self->waitmin < G->time)
	{
		// self.waitmin = time + 4 + random()*4;
		t0 = G->time + 4.0f;
		t1 = qbi::random () * 4.0f;
		t0 = t0 + t1;
		self.set (&qfields::waitmin, t0);
		// sound(self, ad_CHAN_ITEM, "enforcer/cent_hover.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::enforcer_cent_hover_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_centurion.qc:43
void ad_cent_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand1);
	// void() ad_cent_stand1 =[ $stand1, ad_cent_stand2 ] {
	game::self ().state (0.0f, G->ad_cent_stand2);
	// ad_centurionhover();ad_monster_idle_sound();ad_ai_stand();};
	qc::ad_centurionhover (game::self ());
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:45
void ad_cent_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand2);
	// void() ad_cent_stand2 =[ $stand2, ad_cent_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_cent_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:46
void ad_cent_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand3);
	// void() ad_cent_stand3 =[ $stand3, ad_cent_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_cent_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:47
void ad_cent_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand4);
	// void() ad_cent_stand4 =[ $stand4, ad_cent_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_cent_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:48
void ad_cent_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand5);
	// void() ad_cent_stand5 =[ $stand5, ad_cent_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_cent_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:49
void ad_cent_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand6);
	// void() ad_cent_stand6 =[ $stand6, ad_cent_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_cent_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:50
void ad_cent_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand7);
	// void() ad_cent_stand7 =[ $stand7, ad_cent_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_cent_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:51
void ad_cent_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_stand8);
	// void() ad_cent_stand8 =[ $stand8, ad_cent_stand1 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_cent_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_centurion.qc:54
void ad_cent_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk1);
	// void() ad_cent_walk1 =[ $stand1, ad_cent_walk2 ] {
	game::self ().state (0.0f, G->ad_cent_walk2);
	// ad_centurionhover();ad_monster_idle_sound();ad_ai_walk(4);};
	qc::ad_centurionhover (game::self ());
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:56
void ad_cent_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk2);
	// void() ad_cent_walk2 =[ $stand2, ad_cent_walk3 ] {ad_ai_walk(4);};
	game::self ().state (1.0f, G->ad_cent_walk3);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:57
void ad_cent_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk3);
	// void() ad_cent_walk3 =[ $stand3, ad_cent_walk4 ] {ad_ai_walk(4);};
	game::self ().state (2.0f, G->ad_cent_walk4);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:58
void ad_cent_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk4);
	// void() ad_cent_walk4 =[ $stand4, ad_cent_walk5 ] {ad_ai_walk(4);};
	game::self ().state (3.0f, G->ad_cent_walk5);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:59
void ad_cent_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk5);
	// void() ad_cent_walk5 =[ $stand5, ad_cent_walk6 ] {ad_ai_walk(4);};
	game::self ().state (4.0f, G->ad_cent_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:60
void ad_cent_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk6);
	// void() ad_cent_walk6 =[ $stand6, ad_cent_walk7 ] {ad_ai_walk(4);};
	game::self ().state (5.0f, G->ad_cent_walk7);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:61
void ad_cent_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk7);
	// void() ad_cent_walk7 =[ $stand7, ad_cent_walk8 ] {ad_ai_walk(4);};
	game::self ().state (6.0f, G->ad_cent_walk8);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:62
void ad_cent_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_walk8);
	// void() ad_cent_walk8 =[ $stand8, ad_cent_walk1 ] {ad_ai_walk(4);};
	game::self ().state (7.0f, G->ad_cent_walk1);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_centurion.qc:65
void ad_cent_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run1);
	float t0, t1;
	// void() ad_cent_run1 =[ $stand1, ad_cent_run2 ] {
	game::self ().state (0.0f, G->ad_cent_run2);
	// ad_centurionhover();ad_monster_idle_sound();
	qc::ad_centurionhover (game::self ());
	qc::ad_monster_idle_sound (game::self ());
	// if (self.ad_meleeattack < time) {
	if (E (G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random () * 4.0f;
		t0 = t0 + t1;
		game::self ().set (&qfields::ad_meleeattack, t0);
		// self.lefty = rint(1 - self.lefty);
		game::self ().set (&qfields::lefty, qbi::rint (1.0f - E (G->self)->lefty));
	}
	// ad_ai_run(8);};
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:72
void ad_cent_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run2);
	// void() ad_cent_run2 =[ $stand2, ad_cent_run3 ] {ad_ai_run(8);};
	game::self ().state (1.0f, G->ad_cent_run3);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:73
void ad_cent_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run3);
	// void() ad_cent_run3 =[ $stand3, ad_cent_run4 ] {ad_ai_run(8);};
	game::self ().state (2.0f, G->ad_cent_run4);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:74
void ad_cent_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run4);
	// void() ad_cent_run4 =[ $stand4,  ad_cent_run5 ] {ad_ai_run(8);};
	game::self ().state (3.0f, G->ad_cent_run5);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:75
void ad_cent_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run5);
	// void() ad_cent_run5 =[ $stand5, ad_cent_run6 ] {ad_ai_run(8);};
	game::self ().state (4.0f, G->ad_cent_run6);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:76
void ad_cent_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run6);
	// void() ad_cent_run6 =[ $stand6, ad_cent_run7 ] {ad_ai_run(8);};
	game::self ().state (5.0f, G->ad_cent_run7);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:77
void ad_cent_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run7);
	// void() ad_cent_run7 =[ $stand7, ad_cent_run8 ] {ad_ai_run(8);};
	game::self ().state (6.0f, G->ad_cent_run8);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:78
void ad_cent_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_run8);
	// void() ad_cent_run8 =[ $stand8, ad_cent_run1 ] {ad_ai_run(8);};
	game::self ().state (7.0f, G->ad_cent_run1);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:82
void ad_cent_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_cent_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_cent_fire, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = ad_SUB_orgEnemyTarget() - '0 0 12';
	ad_vec = qc::ad_SUB_orgEnemyTarget (self) - glm::vec3 (0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_vec - self.origin);
	ad_vec = qbi::normalize (ad_vec - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONCENTURION, ad_SPEED_PLASMA);
	qc::ad_launch_plasma (self, ad_org, ad_vec, G->ad_CT_MONCENTURION, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_centurion.qc:100
void ad_cent_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk1);
	// void() ad_cent_atk1 =[ $attack1, ad_cent_atk2 ] {
	self.state (8.0f, G->ad_cent_atk2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::enforcer_elim_pg_load_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_centurion.qc:102
void ad_cent_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk2);
	// void() ad_cent_atk2 =[ $attack2, ad_cent_atk3 ] {ad_ai_face();};
	self.state (9.0f, G->ad_cent_atk3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_centurion.qc:103
void ad_cent_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk3);
	// void() ad_cent_atk3 =[ $attack3, ad_cent_atk4 ] {ad_ai_face();};
	self.state (10.0f, G->ad_cent_atk4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_centurion.qc:104
void ad_cent_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk4);
	// void() ad_cent_atk4 =[ $attack4, ad_cent_atk5 ] {ad_ai_face();};
	self.state (11.0f, G->ad_cent_atk5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_centurion.qc:105
void ad_cent_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk5);
	// void() ad_cent_atk5 =[ $attack5, ad_cent_atk6 ] {ad_ai_face();};
	self.state (12.0f, G->ad_cent_atk6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_centurion.qc:106
void ad_cent_atk6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk6);
	// void() ad_cent_atk6 =[ $attack6, ad_cent_atk7 ] {ad_ai_face();
	self.state (13.0f, G->ad_cent_atk7);
	qc::ad_ai_face (self);
	// if (self.health > 1) ad_cent_fire();};
	if (self->health > 1.0f)
	{
		qc::ad_cent_fire (self);
	}
}

// ad/ad_mon_centurion.qc:108
void ad_cent_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk7);
	// void() ad_cent_atk7 =[ $attack7, ad_cent_atk8 ] {};
	game::self ().state (14.0f, G->ad_cent_atk8);
}

// ad/ad_mon_centurion.qc:109
void ad_cent_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk8);
	// void() ad_cent_atk8 =[ $attack8, ad_cent_atk9 ] {};
	game::self ().state (15.0f, G->ad_cent_atk9);
}

// ad/ad_mon_centurion.qc:110
void ad_cent_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk9);
	// void() ad_cent_atk9 =[ $attack5, ad_cent_atk10 ] {ad_ai_face();};
	self.state (12.0f, G->ad_cent_atk10);
	qc::ad_ai_face (self);
}

// ad/ad_mon_centurion.qc:111
void ad_cent_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk10);
	// void() ad_cent_atk10 =[ $attack6, ad_cent_atk11 ] {ad_ai_face();
	self.state (13.0f, G->ad_cent_atk11);
	qc::ad_ai_face (self);
	// if (self.health > 1) ad_cent_fire();};
	if (self->health > 1.0f)
	{
		qc::ad_cent_fire (self);
	}
}

// ad/ad_mon_centurion.qc:113
void ad_cent_atk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk11);
	// void() ad_cent_atk11 =[ $attack7, ad_cent_atk12 ] {};
	game::self ().state (14.0f, G->ad_cent_atk12);
}

// ad/ad_mon_centurion.qc:114
void ad_cent_atk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk12);
	// void() ad_cent_atk12 =[ $attack8, ad_cent_atk13 ] {};
	game::self ().state (15.0f, G->ad_cent_atk13);
}

// ad/ad_mon_centurion.qc:115
void ad_cent_atk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk13);
	// void() ad_cent_atk13 =[ $attack9, ad_cent_atk14 ] {ad_ai_face();};
	self.state (16.0f, G->ad_cent_atk14);
	qc::ad_ai_face (self);
}

// ad/ad_mon_centurion.qc:116
void ad_cent_atk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_atk14);
	// void() ad_cent_atk14 =[ $attack10, ad_cent_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_cent_atk1);};
	self.state (17.0f, G->ad_cent_run1);
	qc::ad_ai_face (self);
	qc::ad_SUB_CheckRefire (self, G->ad_cent_atk1);
}

// ad/ad_mon_centurion.qc:119
void ad_cent_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina1);
	// void() ad_cent_paina1 =[ $paina1, ad_cent_paina2 ] {};
	game::self ().state (43.0f, G->ad_cent_paina2);
}

// ad/ad_mon_centurion.qc:120
void ad_cent_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina2);
	// void() ad_cent_paina2 =[ $paina2, ad_cent_paina3 ] {};
	game::self ().state (44.0f, G->ad_cent_paina3);
}

// ad/ad_mon_centurion.qc:121
void ad_cent_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina3);
	// void() ad_cent_paina3 =[ $paina3, ad_cent_paina4 ] {};
	game::self ().state (45.0f, G->ad_cent_paina4);
}

// ad/ad_mon_centurion.qc:122
void ad_cent_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paina4);
	// void() ad_cent_paina4 =[ $paina4, ad_cent_run1 ] {};
	game::self ().state (46.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:125
void ad_cent_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb1);
	// void() ad_cent_painb1 =[ $painb1, ad_cent_painb2 ] {};
	game::self ().state (47.0f, G->ad_cent_painb2);
}

// ad/ad_mon_centurion.qc:126
void ad_cent_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb2);
	// void() ad_cent_painb2 =[ $painb2, ad_cent_painb3 ] {};
	game::self ().state (48.0f, G->ad_cent_painb3);
}

// ad/ad_mon_centurion.qc:127
void ad_cent_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb3);
	// void() ad_cent_painb3 =[ $painb3, ad_cent_painb4 ] {};
	game::self ().state (49.0f, G->ad_cent_painb4);
}

// ad/ad_mon_centurion.qc:128
void ad_cent_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb4);
	// void() ad_cent_painb4 =[ $painb4, ad_cent_painb5 ] {};
	game::self ().state (50.0f, G->ad_cent_painb5);
}

// ad/ad_mon_centurion.qc:129
void ad_cent_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painb5);
	// void() ad_cent_painb5 =[ $painb5, ad_cent_run1 ] {};
	game::self ().state (51.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:132
void ad_cent_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc1);
	// void() ad_cent_painc1 =[ $painc1, ad_cent_painc2 ] {};
	game::self ().state (52.0f, G->ad_cent_painc2);
}

// ad/ad_mon_centurion.qc:133
void ad_cent_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc2);
	// void() ad_cent_painc2 =[ $painc2, ad_cent_painc3 ] {};
	game::self ().state (53.0f, G->ad_cent_painc3);
}

// ad/ad_mon_centurion.qc:134
void ad_cent_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc3);
	// void() ad_cent_painc3 =[ $painc3, ad_cent_painc4 ] {};
	game::self ().state (54.0f, G->ad_cent_painc4);
}

// ad/ad_mon_centurion.qc:135
void ad_cent_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc4);
	// void() ad_cent_painc4 =[ $painc4, ad_cent_painc5 ] {};
	game::self ().state (55.0f, G->ad_cent_painc5);
}

// ad/ad_mon_centurion.qc:136
void ad_cent_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc5);
	// void() ad_cent_painc5 =[ $painc5, ad_cent_painc6 ] {};
	game::self ().state (56.0f, G->ad_cent_painc6);
}

// ad/ad_mon_centurion.qc:137
void ad_cent_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc6);
	// void() ad_cent_painc6 =[ $painc6, ad_cent_painc7 ] {};
	game::self ().state (57.0f, G->ad_cent_painc7);
}

// ad/ad_mon_centurion.qc:138
void ad_cent_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc7);
	// void() ad_cent_painc7 =[ $painc7, ad_cent_painc8 ] {};
	game::self ().state (58.0f, G->ad_cent_painc8);
}

// ad/ad_mon_centurion.qc:139
void ad_cent_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_painc8);
	// void() ad_cent_painc8 =[ $painc8, ad_cent_run1 ] {};
	game::self ().state (59.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:142
void ad_cent_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind1);
	// void() ad_cent_paind1 =[ $paind1, ad_cent_paind2 ] {};
	game::self ().state (60.0f, G->ad_cent_paind2);
}

// ad/ad_mon_centurion.qc:143
void ad_cent_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind2);
	// void() ad_cent_paind2 =[ $paind2, ad_cent_paind3 ] {};
	game::self ().state (61.0f, G->ad_cent_paind3);
}

// ad/ad_mon_centurion.qc:144
void ad_cent_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind3);
	// void() ad_cent_paind3 =[ $paind3, ad_cent_paind4 ] {};
	game::self ().state (62.0f, G->ad_cent_paind4);
}

// ad/ad_mon_centurion.qc:145
void ad_cent_paind4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind4);
	// void() ad_cent_paind4 =[ $paind4, ad_cent_paind5 ] {ad_ai_painforward(2);};
	self.state (63.0f, G->ad_cent_paind5);
	qc::ad_ai_painforward (self, 2.0f);
}

// ad/ad_mon_centurion.qc:146
void ad_cent_paind5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind5);
	// void() ad_cent_paind5 =[ $paind5, ad_cent_paind6 ] {ad_ai_painforward(1);};
	self.state (64.0f, G->ad_cent_paind6);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_centurion.qc:147
void ad_cent_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind6);
	// void() ad_cent_paind6 =[ $paind6, ad_cent_paind7 ] {};
	game::self ().state (65.0f, G->ad_cent_paind7);
}

// ad/ad_mon_centurion.qc:148
void ad_cent_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind7);
	// void() ad_cent_paind7 =[ $paind7, ad_cent_paind8 ] {};
	game::self ().state (66.0f, G->ad_cent_paind8);
}

// ad/ad_mon_centurion.qc:149
void ad_cent_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind8);
	// void() ad_cent_paind8 =[ $paind8, ad_cent_paind9 ] {};
	game::self ().state (67.0f, G->ad_cent_paind9);
}

// ad/ad_mon_centurion.qc:150
void ad_cent_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind9);
	// void() ad_cent_paind9 =[ $paind9, ad_cent_paind10 ] {};
	game::self ().state (68.0f, G->ad_cent_paind10);
}

// ad/ad_mon_centurion.qc:151
void ad_cent_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind10);
	// void() ad_cent_paind10=[ $paind10, ad_cent_paind11 ] {};
	game::self ().state (69.0f, G->ad_cent_paind11);
}

// ad/ad_mon_centurion.qc:152
void ad_cent_paind11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind11);
	// void() ad_cent_paind11=[ $paind11, ad_cent_paind12 ] {ad_ai_painforward(1);};
	self.state (70.0f, G->ad_cent_paind12);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_centurion.qc:153
void ad_cent_paind12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind12);
	// void() ad_cent_paind12=[ $paind12, ad_cent_paind13 ] {ad_ai_painforward(1);};
	self.state (71.0f, G->ad_cent_paind13);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_centurion.qc:154
void ad_cent_paind13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind13);
	// void() ad_cent_paind13=[ $paind13, ad_cent_paind14 ] {ad_ai_painforward(1);};
	self.state (72.0f, G->ad_cent_paind14);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_centurion.qc:155
void ad_cent_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind14);
	// void() ad_cent_paind14=[ $paind14, ad_cent_paind15 ] {};
	game::self ().state (73.0f, G->ad_cent_paind15);
}

// ad/ad_mon_centurion.qc:156
void ad_cent_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind15);
	// void() ad_cent_paind15=[ $paind15, ad_cent_paind16 ] {};
	game::self ().state (74.0f, G->ad_cent_paind16);
}

// ad/ad_mon_centurion.qc:157
void ad_cent_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind16);
	// void() ad_cent_paind16=[ $paind16, ad_cent_paind17 ] {ad_ai_pain(1);};
	game::self ().state (75.0f, G->ad_cent_paind17);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_centurion.qc:158
void ad_cent_paind17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind17);
	// void() ad_cent_paind17=[ $paind17, ad_cent_paind18 ] {ad_ai_pain(1);};
	game::self ().state (76.0f, G->ad_cent_paind18);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_centurion.qc:159
void ad_cent_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind18);
	// void() ad_cent_paind18=[ $paind18, ad_cent_paind19 ] {};
	game::self ().state (77.0f, G->ad_cent_paind19);
}

// ad/ad_mon_centurion.qc:160
void ad_cent_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_paind19);
	// void() ad_cent_paind19=[ $paind19, ad_cent_run1  ] {};
	game::self ().state (78.0f, G->ad_cent_run1);
}

// ad/ad_mon_centurion.qc:164
void ad_cent_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		self.set (&qfields::lip, qbi::random ());
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// if (self.lip < 0.3) ad_cent_paina1 ();
			if (self->lip < 0.300000012f)
			{
				qc::ad_cent_paina1 ();
				// };
				return;
			}
			// else if (self.lip < 0.6) ad_cent_painb1 ();
			if (self->lip < 0.600000024f)
			{
				qc::ad_cent_painb1 ();
				// };
				return;
			}
			// else ad_cent_painc1 ();
			qc::ad_cent_painc1 ();
		}
		// };
	}
}

// ad/ad_mon_centurion.qc:187
void ad_cent_crash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_crash);
	float t0;
	glm::vec3 v0;
	// if (self.state) {
	if (self->state != 0.0f)
	{
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
			// else {
			// self.oldorigin = self.origin + ad_vecrand(0,32,ad_TRUE);
		}
		else
		{
			v0 = self->origin;
			v0 = v0 + qc::ad_vecrand (0.0f, 32.0f, G->TRUE_);
			self.set (&qfields::oldorigin, v0);
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.oldorigin, "");
			qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, self->oldorigin, qstr::empty);
			// if (self.flags & ad_FL_ONGROUND) {
		}
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
			qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
			// self.state = ad_FALSE;
			self.set (&qfields::state, 0.0f);
		}
		// };
	}
}

// ad/ad_mon_centurion.qc:204
void ad_cent_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die1);
	// void() ad_cent_die1 =[ $death1, ad_cent_die2 ] {ad_cent_crash();};
	self.state (18.0f, G->ad_cent_die2);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:205
void ad_cent_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die2);
	// void() ad_cent_die2 =[ $death2, ad_cent_die3 ] {ad_monster_check_gib();ad_cent_crash();};
	game::self ().state (19.0f, G->ad_cent_die3);
	qc::ad_monster_check_gib ();
	qc::ad_cent_crash (game::self ());
}

// ad/ad_mon_centurion.qc:206
void ad_cent_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die3);
	// void() ad_cent_die3 =[ $death3, ad_cent_die4 ] {ad_monster_check_gib();
	game::self ().state (20.0f, G->ad_cent_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
	qc::ad_cent_crash (game::self ());
}

// ad/ad_mon_centurion.qc:208
void ad_cent_die4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die4);
	// void() ad_cent_die4 =[ $death4, ad_cent_die5 ] {ad_cent_crash();};
	self.state (21.0f, G->ad_cent_die5);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:209
void ad_cent_die5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die5);
	// void() ad_cent_die5 =[ $death5, ad_cent_die6 ] {ad_cent_crash();};
	self.state (22.0f, G->ad_cent_die6);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:210
void ad_cent_die6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die6);
	// void() ad_cent_die6 =[ $death6, ad_cent_die7 ] {ad_cent_crash();};
	self.state (23.0f, G->ad_cent_die7);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:211
void ad_cent_die7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die7);
	// void() ad_cent_die7 =[ $death7, ad_cent_die8 ] {ad_cent_crash();};
	self.state (24.0f, G->ad_cent_die8);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:212
void ad_cent_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die8);
	// void() ad_cent_die8 =[ $death8, ad_cent_die9 ] {ad_cent_crash();};
	self.state (25.0f, G->ad_cent_die9);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:213
void ad_cent_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die9);
	// void() ad_cent_die9 =[ $death9, ad_cent_die10 ] {ad_cent_crash();};
	self.state (26.0f, G->ad_cent_die10);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:214
void ad_cent_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die10);
	// void() ad_cent_die10 =[ $death10, ad_cent_die11 ] {ad_cent_crash();};
	self.state (27.0f, G->ad_cent_die11);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:215
void ad_cent_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die11);
	// void() ad_cent_die11 =[ $death11, ad_cent_die12 ] {ad_cent_crash();};
	self.state (28.0f, G->ad_cent_die12);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:216
void ad_cent_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die12);
	// void() ad_cent_die12 =[ $death12, ad_cent_die13 ] {ad_cent_crash();};
	self.state (29.0f, G->ad_cent_die13);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:217
void ad_cent_die13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die13);
	// void() ad_cent_die13 =[ $death13, ad_cent_die14 ] {ad_monster_death_postcheck();ad_cent_crash();};
	self.state (30.0f, G->ad_cent_die14);
	qc::ad_monster_death_postcheck (self);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:218
void ad_cent_die14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die14);
	// void() ad_cent_die14 =[ $death14, ad_cent_die14 ] {ad_monster_deadbody_check();};
	self.state (31.0f, G->ad_cent_die14);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_centurion.qc:221
void ad_cent_fdie1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie1);
	// void() ad_cent_fdie1 =[ $fdeath1, ad_cent_fdie2 ] {ad_cent_crash();};
	self.state (32.0f, G->ad_cent_fdie2);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:222
void ad_cent_fdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie2);
	// void() ad_cent_fdie2 =[ $fdeath2, ad_cent_fdie3 ] {ad_monster_check_gib();ad_cent_crash();};
	game::self ().state (33.0f, G->ad_cent_fdie3);
	qc::ad_monster_check_gib ();
	qc::ad_cent_crash (game::self ());
}

// ad/ad_mon_centurion.qc:223
void ad_cent_fdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie3);
	// void() ad_cent_fdie3 =[ $fdeath3, ad_cent_fdie4 ] {ad_monster_check_gib();
	game::self ().state (34.0f, G->ad_cent_fdie4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
	qc::ad_cent_crash (game::self ());
}

// ad/ad_mon_centurion.qc:225
void ad_cent_fdie4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie4);
	// void() ad_cent_fdie4 =[ $fdeath4, ad_cent_fdie5 ] {ad_cent_crash();};
	self.state (35.0f, G->ad_cent_fdie5);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:226
void ad_cent_fdie5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie5);
	// void() ad_cent_fdie5 =[ $fdeath5, ad_cent_fdie6 ] {ad_cent_crash();};
	self.state (36.0f, G->ad_cent_fdie6);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:227
void ad_cent_fdie6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie6);
	// void() ad_cent_fdie6 =[ $fdeath6, ad_cent_fdie7 ] {ad_cent_crash();};
	self.state (37.0f, G->ad_cent_fdie7);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:228
void ad_cent_fdie7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie7);
	// void() ad_cent_fdie7 =[ $fdeath7, ad_cent_fdie8 ] {ad_cent_crash();};
	self.state (38.0f, G->ad_cent_fdie8);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:229
void ad_cent_fdie8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie8);
	// void() ad_cent_fdie8 =[ $fdeath8, ad_cent_fdie9 ] {ad_cent_crash();};
	self.state (39.0f, G->ad_cent_fdie9);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:230
void ad_cent_fdie9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie9);
	// void() ad_cent_fdie9 =[ $fdeath9, ad_cent_fdie10 ] {ad_cent_crash();};
	self.state (40.0f, G->ad_cent_fdie10);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:231
void ad_cent_fdie10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie10);
	// void() ad_cent_fdie10 =[ $fdeath10, ad_cent_fdie11 ] {ad_monster_death_postcheck();ad_cent_crash();};
	self.state (41.0f, G->ad_cent_fdie11);
	qc::ad_monster_death_postcheck (self);
	qc::ad_cent_crash (self);
}

// ad/ad_mon_centurion.qc:232
void ad_cent_fdie11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fdie11);
	// void() ad_cent_fdie11 =[ $fdeath11, ad_cent_fdie11 ] {ad_monster_deadbody_check();};
	self.state (42.0f, G->ad_cent_fdie11);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_centurion.qc:236
void ad_cent_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound(self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_IDLE);
	qc::sound (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->VR_ATT_DAGGER_);
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// self.state = ad_TRUE;
		game::self ().set (&qfields::state, G->TRUE_);
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_death1_wav, 1.0f, G->TRUE_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_x, 551572, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_y, 551577, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random ();
		QSETF (G->self, fld::velocity_z, 551582, 100.0f + t0);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, t0);
		// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		// if (random() > 0.5) ad_cent_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_cent_die1 (game::self ());
			// };
			return;
		}
		// else ad_cent_fdie1 ();
		qc::ad_cent_fdie1 (game::self ());
	}
	// };
}

// ad/ad_mon_centurion.qc:263
void ad_monster_centurion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_centurion);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_centurion.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_centurion_mdl);
	// self.ad_headmdl = "progs/h_centurion.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_centurion_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// precache_sound ("enforcer/death1.wav");
	bi::precache_sound (qstr::enforcer_death1_wav);
	// self.ad_pain_sound = "enforcer/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::enforcer_pain1_wav);
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::enforcer_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::enforcer_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::enforcer_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound ("enforcer/sight2.wav");
	bi::precache_sound (qstr::enforcer_sight2_wav);
	// precache_sound ("enforcer/sight3.wav");
	bi::precache_sound (qstr::enforcer_sight3_wav);
	// precache_sound ("enforcer/sight4.wav");
	bi::precache_sound (qstr::enforcer_sight4_wav);
	// precache_sound ("enforcer/elim_pg_load.wav");
	bi::precache_sound (qstr::enforcer_elim_pg_load_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// precache_sound ("enforcer/cent_hover.wav");
	bi::precache_sound (qstr::enforcer_cent_hover_wav);
	// precache_sound (ad_GIB_SOUND_WOOD);
	bi::precache_sound (Str (G->ad_GIB_SOUND_WOOD));
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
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
	if (!QI (self->ad_exactskin))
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
	self.set (&qfields::ad_attack_offset, glm::vec3 (28.0f, 8.5f, 24.0f));
	// self.ad_deathstring = " was vaporized by a Centurion\n";
	self.set (&qfields::ad_deathstring, qstr::was_vaporized_by_a_centurion_nl);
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
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_centurionhover ()
{
	float* const qg = qcvm->globals;
	qc::ad_centurionhover (game::self ());
	QCPP_DONEG ();
}
void ad_cent_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand1 ();
	QCPP_DONEG ();
}
void ad_cent_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand2 ();
	QCPP_DONEG ();
}
void ad_cent_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand3 ();
	QCPP_DONEG ();
}
void ad_cent_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand4 ();
	QCPP_DONEG ();
}
void ad_cent_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand5 ();
	QCPP_DONEG ();
}
void ad_cent_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand6 ();
	QCPP_DONEG ();
}
void ad_cent_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand7 ();
	QCPP_DONEG ();
}
void ad_cent_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_stand8 ();
	QCPP_DONEG ();
}
void ad_cent_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk1 ();
	QCPP_DONEG ();
}
void ad_cent_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk2 ();
	QCPP_DONEG ();
}
void ad_cent_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk3 ();
	QCPP_DONEG ();
}
void ad_cent_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk4 ();
	QCPP_DONEG ();
}
void ad_cent_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk5 ();
	QCPP_DONEG ();
}
void ad_cent_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk6 ();
	QCPP_DONEG ();
}
void ad_cent_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk7 ();
	QCPP_DONEG ();
}
void ad_cent_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_walk8 ();
	QCPP_DONEG ();
}
void ad_cent_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run1 ();
	QCPP_DONEG ();
}
void ad_cent_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run2 ();
	QCPP_DONEG ();
}
void ad_cent_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run3 ();
	QCPP_DONEG ();
}
void ad_cent_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run4 ();
	QCPP_DONEG ();
}
void ad_cent_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run5 ();
	QCPP_DONEG ();
}
void ad_cent_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run6 ();
	QCPP_DONEG ();
}
void ad_cent_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run7 ();
	QCPP_DONEG ();
}
void ad_cent_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_run8 ();
	QCPP_DONEG ();
}
void ad_cent_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fire (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk6 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk7 ();
	QCPP_DONEG ();
}
void ad_cent_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk8 ();
	QCPP_DONEG ();
}
void ad_cent_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk10 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk11 ();
	QCPP_DONEG ();
}
void ad_cent_atk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk12 ();
	QCPP_DONEG ();
}
void ad_cent_atk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk13 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_atk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_atk14 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_paina1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paina1 ();
	QCPP_DONEG ();
}
void ad_cent_paina2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paina2 ();
	QCPP_DONEG ();
}
void ad_cent_paina3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paina3 ();
	QCPP_DONEG ();
}
void ad_cent_paina4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paina4 ();
	QCPP_DONEG ();
}
void ad_cent_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painb1 ();
	QCPP_DONEG ();
}
void ad_cent_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painb2 ();
	QCPP_DONEG ();
}
void ad_cent_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painb3 ();
	QCPP_DONEG ();
}
void ad_cent_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painb4 ();
	QCPP_DONEG ();
}
void ad_cent_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painb5 ();
	QCPP_DONEG ();
}
void ad_cent_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc1 ();
	QCPP_DONEG ();
}
void ad_cent_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc2 ();
	QCPP_DONEG ();
}
void ad_cent_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc3 ();
	QCPP_DONEG ();
}
void ad_cent_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc4 ();
	QCPP_DONEG ();
}
void ad_cent_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc5 ();
	QCPP_DONEG ();
}
void ad_cent_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc6 ();
	QCPP_DONEG ();
}
void ad_cent_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc7 ();
	QCPP_DONEG ();
}
void ad_cent_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_painc8 ();
	QCPP_DONEG ();
}
void ad_cent_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind1 ();
	QCPP_DONEG ();
}
void ad_cent_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind2 ();
	QCPP_DONEG ();
}
void ad_cent_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind3 ();
	QCPP_DONEG ();
}
void ad_cent_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind4 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind5 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind6 ();
	QCPP_DONEG ();
}
void ad_cent_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind7 ();
	QCPP_DONEG ();
}
void ad_cent_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind8 ();
	QCPP_DONEG ();
}
void ad_cent_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind9 ();
	QCPP_DONEG ();
}
void ad_cent_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind10 ();
	QCPP_DONEG ();
}
void ad_cent_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind11 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind12 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind13 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind14 ();
	QCPP_DONEG ();
}
void ad_cent_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind15 ();
	QCPP_DONEG ();
}
void ad_cent_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind16 ();
	QCPP_DONEG ();
}
void ad_cent_paind17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind17 ();
	QCPP_DONEG ();
}
void ad_cent_paind18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind18 ();
	QCPP_DONEG ();
}
void ad_cent_paind19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_paind19 ();
	QCPP_DONEG ();
}
void ad_cent_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_cent_crash ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_crash (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die2 ();
	QCPP_DONEG ();
}
void ad_cent_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die3 ();
	QCPP_DONEG ();
}
void ad_cent_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die4 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die5 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die6 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die7 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die10 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die13 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die14 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie1 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie2 ();
	QCPP_DONEG ();
}
void ad_cent_fdie3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie3 ();
	QCPP_DONEG ();
}
void ad_cent_fdie4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie4 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie5 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie6 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie7 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie8 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie9 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie10 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fdie11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fdie11 (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die ();
	QCPP_DONEG ();
}
void ad_monster_centurion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_centurion ();
	QCPP_DONEG ();
}
} // namespace qct
