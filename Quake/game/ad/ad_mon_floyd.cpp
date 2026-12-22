// ad_mon_floyd.cpp -- the game code of QuakeC's ad/ad_mon_floyd.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_floyd.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_floyd.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int frame = 30;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_floyd_sleep = 15323;
constexpr int ad_floyd_standframe = 15324;
constexpr int ad_floyd_stand1 = 15325;
constexpr int ad_floyd_walkframe = 15326;
constexpr int ad_floyd_walk1 = 15327;
constexpr int ad_floyd_runframe = 15328;
constexpr int ad_floyd_run1 = 15329;
constexpr int ad_floyd_run5 = 15330;
constexpr int ad_floyd_fire = 15331;
constexpr int ad_floyd_ready1 = 15332;
constexpr int ad_floyd_ready2 = 15333;
constexpr int ad_floyd_ready3 = 15334;
constexpr int ad_floyd_ready4 = 15335;
constexpr int ad_floyd_attack1 = 15336;
constexpr int ad_floyd_attack2 = 15337;
constexpr int ad_floyd_attack3 = 15338;
constexpr int ad_floyd_attack4 = 15339;
constexpr int ad_floyd_attack5 = 15340;
constexpr int ad_floyd_attack6 = 15341;
constexpr int ad_floyd_attack7 = 15342;
constexpr int ad_floyd_attack8 = 15343;
constexpr int ad_floyd_attack9 = 15344;
constexpr int ad_floyd_paina1 = 15345;
constexpr int ad_floyd_paina2 = 15346;
constexpr int ad_floyd_paina3 = 15347;
constexpr int ad_floyd_paina4 = 15348;
constexpr int ad_floyd_paina5 = 15349;
constexpr int ad_floyd_paina6 = 15350;
constexpr int ad_floyd_painb1 = 15351;
constexpr int ad_floyd_painb2 = 15352;
constexpr int ad_floyd_painb3 = 15353;
constexpr int ad_floyd_painb4 = 15354;
constexpr int ad_floyd_painb5 = 15355;
constexpr int ad_floyd_painb6 = 15356;
constexpr int ad_floyd_painb7 = 15357;
constexpr int ad_floyd_painb8 = 15358;
constexpr int ad_floyd_painb9 = 15359;
constexpr int ad_floyd_painb10 = 15360;
constexpr int ad_floyd_painc1 = 15361;
constexpr int ad_floyd_painc2 = 15362;
constexpr int ad_floyd_painc3 = 15363;
constexpr int ad_floyd_painc4 = 15364;
constexpr int ad_floyd_painc5 = 15365;
constexpr int ad_floyd_painc6 = 15366;
constexpr int ad_floyd_painc7 = 15367;
constexpr int ad_floyd_painc8 = 15368;
constexpr int ad_floyd_painc9 = 15369;
constexpr int ad_floyd_painc10 = 15370;
constexpr int ad_floyd_painc11 = 15371;
constexpr int ad_floyd_painc12 = 15372;
constexpr int ad_floyd_painc13 = 15373;
constexpr int ad_floyd_painc14 = 15374;
constexpr int ad_floyd_pain = 15375;
constexpr int ad_floyd_explode = 15376;
constexpr int ad_floyd_death2 = 15377;
constexpr int ad_floyd_death3 = 15378;
constexpr int ad_floyd_death4 = 15379;
constexpr int ad_floyd_death5 = 15380;
constexpr int ad_floyd_death6 = 15381;
constexpr int ad_floyd_death7 = 15382;
constexpr int ad_floyd_death8 = 15383;
constexpr int ad_floyd_death9 = 15384;
constexpr int ad_floyd_death10 = 15385;
constexpr int ad_floyd_death11 = 15386;
constexpr int ad_floyd_death12 = 15387;
constexpr int ad_floyd_death13 = 15388;
constexpr int ad_floyd_death14 = 15389;
constexpr int ad_floyd_death15 = 15390;
constexpr int ad_floyd_die = 15391;
constexpr int ad_floyd_default_state = 15392;
constexpr int ad_floyd_awake = 15393;
constexpr int ad_floyd_painawake = 15394;
constexpr int ad_floyd_roll = 15395;
constexpr int ad_test_moos_angle = 15396;
constexpr int ad_get_floyd_mins = 15397;
constexpr int ad_get_floyd_maxs = 15398;
constexpr int ad_monster_floyd = 15399;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm floyd_death_wav {69040}; // "floyd/death.wav"
constexpr game::StrImm floyd_fire_wav {69030}; // "floyd/fire.wav"
constexpr game::StrImm floyd_idle_wav {69039}; // "floyd/idle.wav"
constexpr game::StrImm floyd_pain_wav {69042}; // "floyd/pain.wav"
constexpr game::StrImm floyd_sight_wav {69043}; // "floyd/sight.wav"
constexpr game::StrImm progs_gib_floyd1_mdl {69036}; // "progs/gib_floyd1.mdl"
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_metal3_mdl {69038}; // "progs/gib_metal3.mdl"
constexpr game::StrImm progs_h_floyd_mdl {69035}; // "progs/h_floyd.mdl"
constexpr game::StrImm progs_mon_floyd_mdl {69034}; // "progs/mon_floyd.mdl"
constexpr game::StrImm seeker_explode_major_wav {69041}; // "seeker/explode_major.wav"
constexpr game::StrImm was_made_obsolete_by_an_automaton {69044}; // " was made obsolete by an Automaton\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_floyd.qc:40
void ad_floyd_sleep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_sleep);
	// void () ad_floyd_sleep = [$idle1, ad_floyd_sleep] {};
	game::self ().state (1.0f, G->ad_floyd_sleep);
}

// ad/ad_mon_floyd.qc:44
void ad_floyd_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_standframe);
	// if (self.health < 0) return;
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	// self.frame = $idle1;
	game::self ().set (&qfields::frame, 1.0f);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 9.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_floyd_standframe;
	game::self ().set (&qfields::think, G->ad_floyd_standframe);
	// ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_floyd.qc:64
void ad_floyd_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_stand1);
	// void() ad_floyd_stand1 =[ $idle1, ad_floyd_stand1 ] {
	game::self ().state (1.0f, G->ad_floyd_stand1);
	// self.ad_walkframe = 0; ad_floyd_standframe();
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_floyd_standframe ();
	// };
}

// ad/ad_mon_floyd.qc:70
void ad_floyd_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_walkframe);
	// if (self.health < 0) return;
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	// self.frame = $walk1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 2.0f + E (G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 3) ad_monster_footstep(ad_FALSE);
			break;
		case 3:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			// else if (self.ad_walkframe == 11) ad_monster_footstep(ad_FALSE);
			break;
		case 11:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 15) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 15.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_floyd_walkframe;
	game::self ().set (&qfields::think, G->ad_floyd_walkframe);
	// ad_ai_walk(1.875);
	qc::ad_ai_walk (1.875f);
	// };
}

// ad/ad_mon_floyd.qc:92
void ad_floyd_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_walk1);
	// void() ad_floyd_walk1 =[ $walk1, ad_floyd_walk1 ] {
	game::self ().state (2.0f, G->ad_floyd_walk1);
	// self.ad_walkframe = 0; ad_floyd_walkframe();
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_floyd_walkframe ();
	// };
}

// ad/ad_mon_floyd.qc:98
void ad_floyd_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_runframe);
	// if (self.health < 0) return;
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 18.0f + E (G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 1) ad_monster_footstep(ad_FALSE);
			break;
		case 1:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			// else if (self.ad_walkframe == 5) ad_monster_footstep(ad_FALSE);
			break;
		case 5:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 7) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 7.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_floyd_runframe;
	game::self ().set (&qfields::think, G->ad_floyd_runframe);
	// ad_ai_run(3.75);
	qc::ad_ai_run (3.75f);
	// };
}

// ad/ad_mon_floyd.qc:120
void ad_floyd_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_run1);
	// void() ad_floyd_run1 =[ $run1, ad_floyd_run1 ] {
	game::self ().state (18.0f, G->ad_floyd_run1);
	// self.ad_walkframe = 0; ad_floyd_runframe();
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_floyd_runframe ();
	// };
}

// ad/ad_mon_floyd.qc:123
void ad_floyd_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_run5);
	// void() ad_floyd_run5 =[ $run5, ad_floyd_run5 ] {
	game::self ().state (22.0f, G->ad_floyd_run5);
	// self.ad_walkframe = 4; ad_floyd_runframe();
	game::self ().set (&qfields::ad_walkframe, 4.0f);
	qc::ad_floyd_runframe ();
	// };
}

// ad/ad_mon_floyd.qc:129
void ad_floyd_fire (Ent self, float ad_muzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_fire);
	glm::vec3 ad_org, ad_targ_org, ad_dir, ad_muzoff, v0;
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
	// self.ad_attack_speed = ad_SPEED_FLOYDBOLT + (ad_skill * ad_SPEED_FLOYDSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// sound (self, ad_CHAN_WEAPON, "floyd/fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::floyd_fire_wav, 1.0f, G->TRUE_);
	// ad_muzoff = '0 0 0'; ad_muzoff_y = ad_muzzle;
	ad_muzoff = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_muzoff.y = ad_muzzle;
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset + ad_muzoff);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset + ad_muzoff);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_targ_org = self.enemy.origin - '0 0 20';
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ad_targ_org = E (self->enemy)->origin - glm::vec3 (0.0f, 0.0f, 20.0f);
		// else ad_targ_org = self.enemy.origin - self.enemy.view_ofs;
	}
	else
	{
		v0 = E (self->enemy)->origin;
		ad_targ_org = v0 - E (self->enemy)->view_ofs;
		// ad_dir = normalize(ad_targ_org - self.origin);
	}
	ad_dir = qbi::normalize (ad_targ_org - self->origin);
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONFLOYD, self.ad_attack_speed);
	qc::ad_launch_plasma (self, ad_org, ad_dir, G->ad_CT_MONFLOYD, self->ad_attack_speed);
	// };
}

// ad/ad_mon_floyd.qc:154
void ad_floyd_ready1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_ready1);
	// void() ad_floyd_ready1 =[$run1, ad_floyd_ready2] {ad_ai_face();};
	self.state (18.0f, G->ad_floyd_ready2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:155
void ad_floyd_ready2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_ready2);
	// void() ad_floyd_ready2 =[$run2, ad_floyd_ready3] {ad_ai_face();};
	self.state (19.0f, G->ad_floyd_ready3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:156
void ad_floyd_ready3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_ready3);
	// void() ad_floyd_ready3 =[$run3, ad_floyd_ready4] {ad_ai_face();};
	self.state (20.0f, G->ad_floyd_ready4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:157
void ad_floyd_ready4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_ready4);
	float t0;
	// void() ad_floyd_ready4 =[$run4, ad_floyd_attack1] {
	self.state (21.0f, G->ad_floyd_attack1);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// if (ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0'))
	t0 = qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f;
	if (QI (t0))
	{
		// self.think = ad_floyd_run5;
		self.set (&qfields::think, G->ad_floyd_run5);
	}
	// };
}

// ad/ad_mon_floyd.qc:163
void ad_floyd_attack1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack1);
	// void() ad_floyd_attack1 =[$attack1, ad_floyd_attack2] {ad_floyd_fire(6);};
	self.state (26.0f, G->ad_floyd_attack2);
	qc::ad_floyd_fire (self, 6.0f);
}

// ad/ad_mon_floyd.qc:164
void ad_floyd_attack2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack2);
	// void() ad_floyd_attack2 =[$attack2, ad_floyd_attack3] {ad_ai_face();};
	self.state (27.0f, G->ad_floyd_attack3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:165
void ad_floyd_attack3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack3);
	// void() ad_floyd_attack3 =[$attack3, ad_floyd_attack4] {ad_ai_face();};
	self.state (28.0f, G->ad_floyd_attack4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:166
void ad_floyd_attack4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack4);
	// void() ad_floyd_attack4 =[$attack4, ad_floyd_attack5] {ad_floyd_fire(0);};
	self.state (29.0f, G->ad_floyd_attack5);
	qc::ad_floyd_fire (self, 0.0f);
}

// ad/ad_mon_floyd.qc:167
void ad_floyd_attack5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack5);
	// void() ad_floyd_attack5 =[$attack5, ad_floyd_attack6] {ad_ai_face();};
	self.state (30.0f, G->ad_floyd_attack6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:168
void ad_floyd_attack6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack6);
	// void() ad_floyd_attack6 =[$attack6, ad_floyd_attack7] {ad_ai_face();};
	self.state (31.0f, G->ad_floyd_attack7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:169
void ad_floyd_attack7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack7);
	// void() ad_floyd_attack7 =[$attack7, ad_floyd_attack8] {ad_floyd_fire(-6);};
	self.state (32.0f, G->ad_floyd_attack8);
	qc::ad_floyd_fire (self, -6.0f);
}

// ad/ad_mon_floyd.qc:170
void ad_floyd_attack8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack8);
	// void() ad_floyd_attack8 =[$attack8, ad_floyd_attack9] {ad_ai_face();};
	self.state (33.0f, G->ad_floyd_attack9);
	qc::ad_ai_face (self);
}

// ad/ad_mon_floyd.qc:171
void ad_floyd_attack9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_attack9);
	// void() ad_floyd_attack9 =[$attack9, ad_floyd_run1] {ad_ai_face();
	self.state (34.0f, G->ad_floyd_run1);
	qc::ad_ai_face (self);
	// ad_SUB_CheckRefire (ad_floyd_attack1);
	qc::ad_SUB_CheckRefire (self, G->ad_floyd_attack1);
	// };
}

// ad/ad_mon_floyd.qc:178
void ad_floyd_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_paina1);
	// void () ad_floyd_paina1 = [$paina1, ad_floyd_paina2] {};
	game::self ().state (35.0f, G->ad_floyd_paina2);
}

// ad/ad_mon_floyd.qc:179
void ad_floyd_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_paina2);
	// void () ad_floyd_paina2 = [$paina2, ad_floyd_paina3] {};
	game::self ().state (36.0f, G->ad_floyd_paina3);
}

// ad/ad_mon_floyd.qc:180
void ad_floyd_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_paina3);
	// void () ad_floyd_paina3 = [$paina3, ad_floyd_paina4] {};
	game::self ().state (37.0f, G->ad_floyd_paina4);
}

// ad/ad_mon_floyd.qc:181
void ad_floyd_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_paina4);
	// void () ad_floyd_paina4 = [$paina4, ad_floyd_paina5] {};
	game::self ().state (38.0f, G->ad_floyd_paina5);
}

// ad/ad_mon_floyd.qc:182
void ad_floyd_paina5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_paina5);
	// void () ad_floyd_paina5 = [$paina5, ad_floyd_paina6] {};
	game::self ().state (39.0f, G->ad_floyd_paina6);
}

// ad/ad_mon_floyd.qc:183
void ad_floyd_paina6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_paina6);
	// void () ad_floyd_paina6 = [$paina6, ad_floyd_run1]   {};
	game::self ().state (40.0f, G->ad_floyd_run1);
}

// ad/ad_mon_floyd.qc:187
void ad_floyd_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb1);
	// void () ad_floyd_painb1 =  [$painb1,  ad_floyd_painb2]  {};
	game::self ().state (41.0f, G->ad_floyd_painb2);
}

// ad/ad_mon_floyd.qc:188
void ad_floyd_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb2);
	// void () ad_floyd_painb2 =  [$painb2,  ad_floyd_painb3]  {};
	game::self ().state (42.0f, G->ad_floyd_painb3);
}

// ad/ad_mon_floyd.qc:189
void ad_floyd_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb3);
	// void () ad_floyd_painb3 =  [$painb3,  ad_floyd_painb4]  {};
	game::self ().state (43.0f, G->ad_floyd_painb4);
}

// ad/ad_mon_floyd.qc:190
void ad_floyd_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb4);
	// void () ad_floyd_painb4 =  [$painb4,  ad_floyd_painb5]  {};
	game::self ().state (44.0f, G->ad_floyd_painb5);
}

// ad/ad_mon_floyd.qc:191
void ad_floyd_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb5);
	// void () ad_floyd_painb5 =  [$painb5,  ad_floyd_painb6]  {};
	game::self ().state (45.0f, G->ad_floyd_painb6);
}

// ad/ad_mon_floyd.qc:192
void ad_floyd_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb6);
	// void () ad_floyd_painb6 =  [$painb6,  ad_floyd_painb7]  {};
	game::self ().state (46.0f, G->ad_floyd_painb7);
}

// ad/ad_mon_floyd.qc:193
void ad_floyd_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb7);
	// void () ad_floyd_painb7 =  [$painb7,  ad_floyd_painb8]  {};
	game::self ().state (47.0f, G->ad_floyd_painb8);
}

// ad/ad_mon_floyd.qc:194
void ad_floyd_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb8);
	// void () ad_floyd_painb8 =  [$painb8,  ad_floyd_painb9]  {};
	game::self ().state (48.0f, G->ad_floyd_painb9);
}

// ad/ad_mon_floyd.qc:195
void ad_floyd_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb9);
	// void () ad_floyd_painb9 =  [$painb9,  ad_floyd_painb10] {};
	game::self ().state (49.0f, G->ad_floyd_painb10);
}

// ad/ad_mon_floyd.qc:196
void ad_floyd_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painb10);
	// void () ad_floyd_painb10 = [$painb10,  ad_floyd_run1]   {};
	game::self ().state (50.0f, G->ad_floyd_run1);
}

// ad/ad_mon_floyd.qc:200
void ad_floyd_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc1);
	// void () ad_floyd_painc1 =  [$painc1,  ad_floyd_painc2]  {};
	game::self ().state (51.0f, G->ad_floyd_painc2);
}

// ad/ad_mon_floyd.qc:201
void ad_floyd_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc2);
	// void () ad_floyd_painc2 =  [$painc2,  ad_floyd_painc3]  {};
	game::self ().state (52.0f, G->ad_floyd_painc3);
}

// ad/ad_mon_floyd.qc:202
void ad_floyd_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc3);
	// void () ad_floyd_painc3 =  [$painc3,  ad_floyd_painc4]  {};
	game::self ().state (53.0f, G->ad_floyd_painc4);
}

// ad/ad_mon_floyd.qc:203
void ad_floyd_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc4);
	// void () ad_floyd_painc4 =  [$painc4,  ad_floyd_painc5]  {};
	game::self ().state (54.0f, G->ad_floyd_painc5);
}

// ad/ad_mon_floyd.qc:204
void ad_floyd_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc5);
	// void () ad_floyd_painc5 =  [$painc5,  ad_floyd_painc6]  {};
	game::self ().state (55.0f, G->ad_floyd_painc6);
}

// ad/ad_mon_floyd.qc:205
void ad_floyd_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc6);
	// void () ad_floyd_painc6 =  [$painc6,  ad_floyd_painc7]  {};
	game::self ().state (56.0f, G->ad_floyd_painc7);
}

// ad/ad_mon_floyd.qc:206
void ad_floyd_painc7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc7);
	// void () ad_floyd_painc7 =  [$painc7,  ad_floyd_painc8]  {ad_ai_painforward(1.25);};
	self.state (57.0f, G->ad_floyd_painc8);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:207
void ad_floyd_painc8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc8);
	// void () ad_floyd_painc8 =  [$painc8,  ad_floyd_painc9]  {ad_ai_painforward(1.25);};
	self.state (58.0f, G->ad_floyd_painc9);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:208
void ad_floyd_painc9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc9);
	// void () ad_floyd_painc9 =  [$painc9,  ad_floyd_painc10] {ad_ai_painforward(1.25);};
	self.state (59.0f, G->ad_floyd_painc10);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:209
void ad_floyd_painc10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc10);
	// void () ad_floyd_painc10 = [$painc10, ad_floyd_painc11] {ad_ai_painforward(1.25);};
	self.state (60.0f, G->ad_floyd_painc11);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:210
void ad_floyd_painc11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc11);
	// void () ad_floyd_painc11 = [$painc11, ad_floyd_painc12] {ad_ai_painforward(1.25);};
	self.state (61.0f, G->ad_floyd_painc12);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:211
void ad_floyd_painc12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc12);
	// void () ad_floyd_painc12 = [$painc12, ad_floyd_painc13] {ad_ai_painforward(1.25);};
	self.state (62.0f, G->ad_floyd_painc13);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:212
void ad_floyd_painc13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc13);
	// void () ad_floyd_painc13 = [$painc13, ad_floyd_painc14] {ad_ai_painforward(1.25);};
	self.state (63.0f, G->ad_floyd_painc14);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:213
void ad_floyd_painc14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painc14);
	// void () ad_floyd_painc14 = [$painc14, ad_floyd_run1]    {ad_ai_painforward(1.25);};
	self.state (64.0f, G->ad_floyd_run1);
	qc::ad_ai_painforward (self, 1.25f);
}

// ad/ad_mon_floyd.qc:217
void ad_floyd_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_pain);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.spawnflags & ad_MON_FLOYDROLL) return;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			return;
		}
		// if (self.ad_meleeattack) {
		if (self->ad_meleeattack != 0.0f)
		{
			// self.ad_meleeattack = ad_FALSE;
			self.set (&qfields::ad_meleeattack, 0.0f);
			// self.ad_pain_finished = time + 1;
			self.set (&qfields::ad_pain_finished, G->time + 1.0f);
			// };
			return;
		}
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->ad_pain_check == 2.0f);
		}
		if (t0 || QF (t1))
		{
			// self.lip = ad_anglemod(self.angles_y - self.ideal_yaw);
			t1 = QI (self->ideal_yaw);
			self.set (&qfields::lip, qc::ad_anglemod (self->angles.y - QF (t1)));
			// if (self.lip > 90 && self.lip < 270) {
			t0 = self->lip > 90.0f;
			if (QI (t0))
			{
				t1 = QI (self->lip < 270.0f);
			}
			if (t0 && QF (t1))
			{
				// ad_floyd_painc1 ();
				qc::ad_floyd_painc1 ();
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// };
				return;
			}
			// else if (random() < 0.4) {
			t0 = qbi::random () < 0.400000006f;
			if (QI (t0))
			{
				// ad_floyd_paina1 ();
				qc::ad_floyd_paina1 ();
				// self.ad_pain_finished = time + 1;
				self.set (&qfields::ad_pain_finished, G->time + 1.0f);
				// };
				return;
			}
			// ad_floyd_painb1 ();
			qc::ad_floyd_painb1 ();
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_floyd.qc:258
void ad_floyd_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_explode);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide (G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound2);
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
	                       E (G->self)->origin,
	                       Str (QI (E (G->self)->ad_death_sound2.bits ())));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// if (self.ad_gibbed) ad_ThrowGib(25, 1);
	if (E (G->self)->ad_gibbed != 0.0f)
	{
		qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	}
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 2 + rint(random()*2));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 11.0f, QF (t0));
	// ad_ThrowGib(12, 4 + rint(random()*2));
	t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 12.0f, QF (t0));
	// ad_ThrowGib(13, 4 + rint(random()*2));
	t0 = QI (4.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 13.0f, QF (t0));
	// };
}

// ad/ad_mon_floyd.qc:290
void ad_floyd_death2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death2);
	// void() ad_floyd_death2 = [ $death2, ad_floyd_death3 ] {ad_ai_painforward(-3.33);};
	self.state (66.0f, G->ad_floyd_death3);
	qc::ad_ai_painforward (self, -3.32999992f);
}

// ad/ad_mon_floyd.qc:291
void ad_floyd_death3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death3);
	// void() ad_floyd_death3 = [ $death3, ad_floyd_death4 ] {ad_ai_painforward(-3.34);};
	self.state (67.0f, G->ad_floyd_death4);
	qc::ad_ai_painforward (self, -3.33999991f);
}

// ad/ad_mon_floyd.qc:292
void ad_floyd_death4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death4);
	// void() ad_floyd_death4 = [ $death4, ad_floyd_death5 ] {ad_ai_painforward(-3.33);};
	self.state (68.0f, G->ad_floyd_death5);
	qc::ad_ai_painforward (self, -3.32999992f);
}

// ad/ad_mon_floyd.qc:293
void ad_floyd_death5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death5);
	// void() ad_floyd_death5 = [ $death5, ad_floyd_death6 ] {ad_ai_painforward(-5);};
	self.state (69.0f, G->ad_floyd_death6);
	qc::ad_ai_painforward (self, -5.0f);
}

// ad/ad_mon_floyd.qc:294
void ad_floyd_death6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death6);
	// void() ad_floyd_death6 = [ $death6, ad_floyd_death7 ] {ad_ai_painforward(-5);};
	self.state (70.0f, G->ad_floyd_death7);
	qc::ad_ai_painforward (self, -5.0f);
}

// ad/ad_mon_floyd.qc:295
void ad_floyd_death7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death7);
	// void() ad_floyd_death7 = [ $death7, ad_floyd_death8 ] {ad_ai_painforward(-8);};
	self.state (71.0f, G->ad_floyd_death8);
	qc::ad_ai_painforward (self, -8.0f);
}

// ad/ad_mon_floyd.qc:296
void ad_floyd_death8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death8);
	// void() ad_floyd_death8 = [ $death8, ad_floyd_death9 ] {ad_ai_painforward(-8);};
	self.state (72.0f, G->ad_floyd_death9);
	qc::ad_ai_painforward (self, -8.0f);
}

// ad/ad_mon_floyd.qc:297
void ad_floyd_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death9);
	// void() ad_floyd_death9 = [ $death9, ad_floyd_death10 ] {ad_ai_painforward(-8);};
	self.state (73.0f, G->ad_floyd_death10);
	qc::ad_ai_painforward (self, -8.0f);
}

// ad/ad_mon_floyd.qc:298
void ad_floyd_death10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death10);
	// void() ad_floyd_death10 = [ $death10, ad_floyd_death11 ] {ad_ai_painforward(-8);};
	self.state (74.0f, G->ad_floyd_death11);
	qc::ad_ai_painforward (self, -8.0f);
}

// ad/ad_mon_floyd.qc:299
void ad_floyd_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death11);
	// void() ad_floyd_death11 = [ $death11, ad_floyd_death12 ] {};
	game::self ().state (75.0f, G->ad_floyd_death12);
}

// ad/ad_mon_floyd.qc:300
void ad_floyd_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death12);
	// void() ad_floyd_death12 = [ $death12, ad_floyd_death13 ] {};
	game::self ().state (76.0f, G->ad_floyd_death13);
}

// ad/ad_mon_floyd.qc:301
void ad_floyd_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death13);
	// void() ad_floyd_death13 = [ $death13, ad_floyd_death14 ] {};
	game::self ().state (77.0f, G->ad_floyd_death14);
}

// ad/ad_mon_floyd.qc:302
void ad_floyd_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death14);
	// void() ad_floyd_death14 = [ $death14, ad_floyd_death15 ] {};
	game::self ().state (78.0f, G->ad_floyd_death15);
}

// ad/ad_mon_floyd.qc:303
void ad_floyd_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_death15);
	// void() ad_floyd_death15 = [ $death15, ad_floyd_explode ] {};
	game::self ().state (79.0f, G->ad_floyd_explode);
}

// ad/ad_mon_floyd.qc:307
void ad_floyd_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (self.spawnflags & ad_MON_FLOYDROLL) ad_floyd_explode();
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_floyd_explode ();
		// };
		return;
	}
	// if ( self.health < -35 || self.ad_gibondeath) self.ad_gibbed = ad_TRUE;
	if ((E (G->self)->health < -35.0f) || E (G->self)->ad_gibondeath)
	{
		game::self ().set (&qfields::ad_gibbed, G->TRUE_);
	}
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// ad_floyd_death2 ();
		qc::ad_floyd_death2 (game::self ());
		// };
		return;
	}
	// else ad_floyd_explode();
	qc::ad_floyd_explode ();
	// };
}

// ad/ad_mon_floyd.qc:331
void ad_floyd_default_state (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_default_state);
	// self.ad_pain_timeout = 1.5;
	self.set (&qfields::ad_pain_timeout, 1.5f);
	// self.ad_pain_flinch = 150;
	self.set (&qfields::ad_pain_flinch, 150.0f);
	// self.ad_th_stand = ad_floyd_stand1;
	self.set (&qfields::ad_th_stand, G->ad_floyd_stand1);
	// self.ad_th_walk = ad_floyd_walk1;
	self.set (&qfields::ad_th_walk, G->ad_floyd_walk1);
	// self.ad_th_run = ad_floyd_run1;
	self.set (&qfields::ad_th_run, G->ad_floyd_run1);
	// self.ad_th_missile = ad_floyd_ready1;
	self.set (&qfields::ad_th_missile, G->ad_floyd_ready1);
	// self.ad_th_pain = ad_floyd_pain;
	self.set (&qfields::ad_th_pain, G->ad_floyd_pain);
	// };
}

// ad/ad_mon_floyd.qc:346
void ad_floyd_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_awake);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_floyd_default_state(); // Restore default monster states
	qc::ad_floyd_default_state (self);
	// self.skin = 0;   // Default (light on) skin
	self.set (&qfields::skin, 0.0f);
	// self.think = self.ad_th_stand;  // Default is idle/stand
	self.set (&qfields::think, self->ad_th_stand);
	// self.nextthink = time + 0.1; // Next frame
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// ad_monster_targets();  // Find target (angry/path_corner)
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_floyd.qc:359
void ad_floyd_painawake (Ent self, Ent, Ent ad_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_painawake);
	// if (ad_attacker.ad_classgroup == ad_CG_ROBOT) return;
	if (E (ad_attacker)->ad_classgroup == G->ad_CG_ROBOT)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_floyd_default_state(); // Restore default monster states
	qc::ad_floyd_default_state (self);
	// self.skin = 0;   // Default (light on) skin
	self.set (&qfields::skin, 0.0f);
	// self.enemy = ad_attacker; // Attack the inflictor of pain
	self.set (&qfields::enemy, ad_attacker);
	// self.think = ad_FoundTarget;  // Find the pain attacker
	self.set (&qfields::think, G->ad_FoundTarget);
	// self.nextthink = time + 0.1; // Next frame
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_pain_finished = time + 2; // no more pain for a while
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// };
}

// ad/ad_mon_floyd.qc:375
void ad_floyd_roll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_floyd_roll);
	float t0;
	int t1;
	// self.frame = self.frame + 1;
	t1 = QCPP_ADDRESS (self, fld::frame, 565565);
	QCPP_STOREP (t1, QI (self->frame + 1.0f));
	// if (self.frame > $death15 || self.frame < $death10) {
	t0 = self->frame > 79.0f;
	if (!QI (t0))
	{
		t1 = QI (self->frame < 74.0f);
	}
	if (t0 || QF (t1))
	{
		// self.frame = $death10;
		self.set (&qfields::frame, 74.0f);
		// ad_monster_idle_sound();
		qc::ad_monster_idle_sound (self);
	}
	// self.think = ad_floyd_roll;
	self.set (&qfields::think, G->ad_floyd_roll);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_floyd.qc:393
glm::vec3 ad_test_moos_angle (glm::vec3 ad_testmoos, float ad_testang, float ad_testradius, float ad_minmax)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_test_moos_angle);
	glm::vec3 ad_testangs, ad_floyd_moos;
	// ad_floyd_moos = ad_testmoos;
	ad_floyd_moos = ad_testmoos;
	// ad_testangs = '0 0 0';
	ad_testangs = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_testangs_y = ad_testang;
	ad_testangs.y = ad_testang;
	// makevectors(ad_testangs);
	bi::makevectors (ad_testangs);
	// v_forward_y = v_forward_y * ad_testradius;
	G->v_forward.y = G->v_forward.y * ad_testradius;
	// v_forward_x = v_forward_x * ad_testradius;
	G->v_forward.x = G->v_forward.x * ad_testradius;
	// if (ad_minmax == 1) //1 for maxes, 0 for mins
	if (ad_minmax == 1.0f)
	{
		// if (v_forward_y > ad_floyd_moos_y) ad_floyd_moos_y = v_forward_y;
		if (G->v_forward.y > ad_floyd_moos.y)
		{
			ad_floyd_moos.y = G->v_forward.y;
		}
		// if (v_forward_x > ad_floyd_moos_x) ad_floyd_moos_x = v_forward_x;
		if (!(G->v_forward.x > ad_floyd_moos.x))
		{
			return ad_floyd_moos;
		}
		ad_floyd_moos.x = G->v_forward.x;
		// return ad_floyd_moos;
		return ad_floyd_moos;
	}
	// if (v_forward_y < ad_floyd_moos_y) ad_floyd_moos_y = v_forward_y;
	if (G->v_forward.y < ad_floyd_moos.y)
	{
		ad_floyd_moos.y = G->v_forward.y;
	}
	// if (v_forward_x < ad_floyd_moos_x) ad_floyd_moos_x = v_forward_x;
	if (G->v_forward.x < ad_floyd_moos.x)
	{
		ad_floyd_moos.x = G->v_forward.x;
	}
	// return ad_floyd_moos;
	return ad_floyd_moos;
}

// ad/ad_mon_floyd.qc:414
glm::vec3 ad_get_floyd_mins (Ent ad_floyd)
{
	const FnFrame frame (fnum::ad_get_floyd_mins);
	float ad_feetyaw;
	glm::vec3 ad_floyd_mins;
	// ad_floyd_mins = '0 0 -24';
	ad_floyd_mins = glm::vec3 (0.0f, 0.0f, -24.0f);
	// ad_feetyaw = ad_anglemod(ad_floyd.angles_y);
	ad_feetyaw = qc::ad_anglemod (E (ad_floyd)->angles.y);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 17.4, 38, 0);  //foot
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, ad_feetyaw + 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180 - 17.4, 38, 0); //shoulder
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, (ad_feetyaw + 180.0f) - 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180, 40, 0);   //head
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, ad_feetyaw + 180.0f, 40.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 180 + 17.4, 38, 0); //shoulder
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, (ad_feetyaw + 180.0f) + 17.3999996f, 38.0f, 0.0f);
	// ad_floyd_mins = ad_test_moos_angle(ad_floyd_mins, ad_feetyaw + 360 - 17.4, 38, 0); //foot
	ad_floyd_mins = qc::ad_test_moos_angle (ad_floyd_mins, (ad_feetyaw + 360.0f) - 17.3999996f, 38.0f, 0.0f);
	// return ad_floyd_mins;
	return ad_floyd_mins;
}

// ad/ad_mon_floyd.qc:433
glm::vec3 ad_get_floyd_maxs (Ent ad_floyd)
{
	const FnFrame frame (fnum::ad_get_floyd_maxs);
	float ad_feetyaw;
	glm::vec3 ad_floyd_maxs;
	// ad_floyd_maxs = '0 0 12';
	ad_floyd_maxs = glm::vec3 (0.0f, 0.0f, 12.0f);
	// ad_feetyaw = ad_anglemod(ad_floyd.angles_y);
	ad_feetyaw = qc::ad_anglemod (E (ad_floyd)->angles.y);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 17.4, 38, 1);   //foot
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, ad_feetyaw + 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180 - 17.4, 38, 1); //shoulder
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, (ad_feetyaw + 180.0f) - 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180, 40, 1);   //head
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, ad_feetyaw + 180.0f, 40.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 180 + 17.4, 38, 1); //shoulder
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, (ad_feetyaw + 180.0f) + 17.3999996f, 38.0f, 1.0f);
	// ad_floyd_maxs = ad_test_moos_angle(ad_floyd_maxs, ad_feetyaw + 360 - 17.4, 38, 1); //foot
	ad_floyd_maxs = qc::ad_test_moos_angle (ad_floyd_maxs, (ad_feetyaw + 360.0f) - 17.3999996f, 38.0f, 1.0f);
	// return ad_floyd_maxs;
	return ad_floyd_maxs;
}

// ad/ad_mon_floyd.qc:454
void ad_monster_floyd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_floyd);
	const Ent self = game::self ();
	glm::vec3 v0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.mdl == "") self.mdl = "progs/mon_floyd.mdl";   // Dusty the bin
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_mon_floyd_mdl);
	}
	// if (self.ad_headmdl == "") self.ad_headmdl = "progs/h_floyd.mdl";  // Top part
	if (QCPP_SEQ (self->ad_headmdl, qstr::empty))
	{
		self.set (&qfields::ad_headmdl, qstr::progs_h_floyd_mdl);
	}
	// if (self.ad_gib1mdl == "") self.ad_gib1mdl = "progs/gib_floyd1.mdl"; // wreckage.mdl
	if (QCPP_SEQ (self->ad_gib1mdl, qstr::empty))
	{
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_floyd1_mdl);
	}
	// if (self.ad_gib2mdl == "") self.ad_gib2mdl = "progs/gib_metal1.mdl"; // Breakable metal
	if (QCPP_SEQ (self->ad_gib2mdl, qstr::empty))
	{
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_metal1_mdl);
	}
	// if (self.ad_gib3mdl == "") self.ad_gib3mdl = "progs/gib_metal3.mdl"; // Breakable metal
	if (QCPP_SEQ (self->ad_gib3mdl, qstr::empty))
	{
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_metal3_mdl);
	}
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);  // Large chunk of floyd metal
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_idle_sound = "floyd/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::floyd_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_model (ad_MODEL_PROJ_LASERBLUE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASERBLUE));
	// precache_sound("floyd/fire.wav");
	bi::precache_sound (qstr::floyd_fire_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// self.ad_death_sound = "floyd/death.wav";
	self.set (&qfields::ad_death_sound, qstr::floyd_death_wav);
	// self.ad_death_sound2 = "seeker/explode_major.wav";
	self.set (&qfields::ad_death_sound2, qstr::seeker_explode_major_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// self.ad_pain_sound = "floyd/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::floyd_pain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_sight_sound = "floyd/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::floyd_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_XTALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if (self.health < 1) {
	if (self->health < 1.0f)
	{
		// if (self.spawnflags & ad_MON_FLOYDROLL) self.health = 75;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			self.set (&qfields::health, 75.0f);
			// else self.health = 175;
		}
		else
		{
			self.set (&qfields::health, 175.0f);
			// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
		}
	}
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_steptype = ad_FS_TYPELARGE;  // Heavy robot feet
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_FLOYD;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->MG3_BASE_HEALTH_);
	}
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was made obsolete by an Automaton\n";
	self.set (&qfields::ad_deathstring, qstr::was_made_obsolete_by_an_automaton);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleeattack = ad_TRUE;   // Always short pain first
	self.set (&qfields::ad_meleeattack, G->TRUE_);
	// self.ad_attack_offset = '24 0 30';  // Laser offset
	self.set (&qfields::ad_attack_offset, glm::vec3 (24.0f, 0.0f, 30.0f));
	// self.frame = 1;      // Frame 0 is special skin version
	self.set (&qfields::frame, 1.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_FloydCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_FloydCheckAttack);
	// self.ad_th_die = ad_floyd_die;
	self.set (&qfields::ad_th_die, G->ad_floyd_die);
	// self.ad_classtype = ad_CT_MONFLOYD;
	self.set (&qfields::ad_classtype, G->ad_CT_MONFLOYD);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_FLOYDROLL) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.angles_y < 0) self.angles_y = rint(random()*359);
		if (self->angles.y < 0.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
			QSETF (G->self, fld::angles_y, 565835, F (OFS_RETURN));
		}
		// setsize(self, ad_get_floyd_mins(self), ad_get_floyd_maxs(self));
		v0 = qc::ad_get_floyd_mins (G->self);
		QSETV (OFS_RETURN, qc::ad_get_floyd_maxs (G->self));
		bi::setsize (G->self, v0, QV (OFS_RETURN));
		// self.ad_bbmins = self.mins; self.ad_bbmaxs = self.maxs;
		self.set (&qfields::ad_bbmins, self->mins);
		self.set (&qfields::ad_bbmaxs, self->maxs);
		// self.ad_bboxtype = ad_BBOX_CUSTOM; // bbox override
		self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
		// self.ad_classmove = ad_MON_MOVEFLY; // No drop to floor
		self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
		// self.ad_th_stand = ad_floyd_roll;
		self.set (&qfields::ad_th_stand, G->ad_floyd_roll);
		// self.ad_th_walk = ad_floyd_roll;
		self.set (&qfields::ad_th_walk, G->ad_floyd_roll);
		// self.ad_th_run = ad_floyd_roll;
		self.set (&qfields::ad_th_run, G->ad_floyd_roll);
		// self.ad_th_pain = ad_floyd_pain;
		self.set (&qfields::ad_th_pain, G->ad_floyd_pain);
		// self.ad_think1 = ad_floyd_roll;
		self.set (&qfields::ad_think1, G->ad_floyd_roll);
		// else if (self.spawnflags & ad_MON_FLOYDASLEEP) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = ad_floyd_sleep;
		self.set (&qfields::ad_th_stand, G->ad_floyd_sleep);
		// self.ad_th_walk = ad_floyd_sleep;
		self.set (&qfields::ad_th_walk, G->ad_floyd_sleep);
		// self.ad_th_run = ad_floyd_sleep;
		self.set (&qfields::ad_th_run, G->ad_floyd_sleep);
		// self.ad_th_missile = ad_floyd_sleep;
		self.set (&qfields::ad_th_missile, G->ad_floyd_sleep);
		// self.ad_th_pain = ad_floyd_painawake;
		self.set (&qfields::ad_th_pain, G->ad_floyd_painawake);
		// self.ad_think1 = ad_floyd_awake;
		self.set (&qfields::ad_think1, G->ad_floyd_awake);
		// self.ad_pain_finished = 0;  // Always wakeup on any pain
		self.set (&qfields::ad_pain_finished, 0.0f);
		// self.ad_pain_timeout = -1;  // Pain finished is never set
		self.set (&qfields::ad_pain_timeout, -1.0f);
		// self.ad_pain_flinch = -100; // Projectile shotguns are tricky
		self.set (&qfields::ad_pain_flinch, -100.0f);
		// self.ad_exactskin = 1;   // Lights off Skin
		self.set (&qfields::ad_exactskin, 1.0f);
		// else ad_floyd_default_state();
	}
	else
	{
		qc::ad_floyd_default_state (self);
		// ad_monster_start();
	}
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_floyd_sleep ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_sleep ();
	QCPP_DONEG ();
}
void ad_floyd_standframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_standframe ();
	QCPP_DONEG ();
}
void ad_floyd_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_stand1 ();
	QCPP_DONEG ();
}
void ad_floyd_walkframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_walkframe ();
	QCPP_DONEG ();
}
void ad_floyd_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_walk1 ();
	QCPP_DONEG ();
}
void ad_floyd_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_runframe ();
	QCPP_DONEG ();
}
void ad_floyd_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_run1 ();
	QCPP_DONEG ();
}
void ad_floyd_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_run5 ();
	QCPP_DONEG ();
}
void ad_floyd_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_fire (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_floyd_ready1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_ready1 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_ready2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_ready2 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_ready3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_ready3 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_ready4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_ready4 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack1 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack2 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack3 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack4 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack5 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack6 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack7 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack8 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_attack9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_attack9 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_paina1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_paina1 ();
	QCPP_DONEG ();
}
void ad_floyd_paina2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_paina2 ();
	QCPP_DONEG ();
}
void ad_floyd_paina3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_paina3 ();
	QCPP_DONEG ();
}
void ad_floyd_paina4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_paina4 ();
	QCPP_DONEG ();
}
void ad_floyd_paina5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_paina5 ();
	QCPP_DONEG ();
}
void ad_floyd_paina6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_paina6 ();
	QCPP_DONEG ();
}
void ad_floyd_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb1 ();
	QCPP_DONEG ();
}
void ad_floyd_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb2 ();
	QCPP_DONEG ();
}
void ad_floyd_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb3 ();
	QCPP_DONEG ();
}
void ad_floyd_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb4 ();
	QCPP_DONEG ();
}
void ad_floyd_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb5 ();
	QCPP_DONEG ();
}
void ad_floyd_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb6 ();
	QCPP_DONEG ();
}
void ad_floyd_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb7 ();
	QCPP_DONEG ();
}
void ad_floyd_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb8 ();
	QCPP_DONEG ();
}
void ad_floyd_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb9 ();
	QCPP_DONEG ();
}
void ad_floyd_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painb10 ();
	QCPP_DONEG ();
}
void ad_floyd_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc1 ();
	QCPP_DONEG ();
}
void ad_floyd_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc2 ();
	QCPP_DONEG ();
}
void ad_floyd_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc3 ();
	QCPP_DONEG ();
}
void ad_floyd_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc4 ();
	QCPP_DONEG ();
}
void ad_floyd_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc5 ();
	QCPP_DONEG ();
}
void ad_floyd_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc6 ();
	QCPP_DONEG ();
}
void ad_floyd_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc7 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc8 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc9 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc10 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painc11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc11 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painc12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc12 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painc13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc13 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painc14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painc14 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_floyd_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_explode ();
	QCPP_DONEG ();
}
void ad_floyd_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death2 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death3 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death4 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death5 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death6 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death7 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death8 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death9 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death10 (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_death11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death11 ();
	QCPP_DONEG ();
}
void ad_floyd_death12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death12 ();
	QCPP_DONEG ();
}
void ad_floyd_death13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death13 ();
	QCPP_DONEG ();
}
void ad_floyd_death14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death14 ();
	QCPP_DONEG ();
}
void ad_floyd_death15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_death15 ();
	QCPP_DONEG ();
}
void ad_floyd_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_die ();
	QCPP_DONEG ();
}
void ad_floyd_default_state ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_default_state (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_awake ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_awake (game::self ());
	QCPP_DONEG ();
}
void ad_floyd_painawake ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_painawake (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_floyd_roll ()
{
	float* const qg = qcvm->globals;
	qc::ad_floyd_roll (game::self ());
	QCPP_DONEG ();
}
void ad_test_moos_angle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_test_moos_angle (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void ad_get_floyd_mins ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_get_floyd_mins (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void ad_get_floyd_maxs ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_get_floyd_maxs (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void ad_monster_floyd ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_floyd ();
	QCPP_DONEG ();
}
} // namespace qct
