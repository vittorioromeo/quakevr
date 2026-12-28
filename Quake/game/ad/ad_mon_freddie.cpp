// ad_mon_freddie.cpp -- the game code of QuakeC's ad/ad_mon_freddie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_freddie.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_freddie.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_fred_stand1 = 15400;
constexpr int ad_fred_stand2 = 15401;
constexpr int ad_fred_stand3 = 15402;
constexpr int ad_fred_stand4 = 15403;
constexpr int ad_fred_stand5 = 15404;
constexpr int ad_fred_stand6 = 15405;
constexpr int ad_fred_stand7 = 15406;
constexpr int ad_fred_stand8 = 15407;
constexpr int ad_fred_walk1 = 15408;
constexpr int ad_fred_walk2 = 15409;
constexpr int ad_fred_walk3 = 15410;
constexpr int ad_fred_walk4 = 15411;
constexpr int ad_fred_walk5 = 15412;
constexpr int ad_fred_walk6 = 15413;
constexpr int ad_fred_walk7 = 15414;
constexpr int ad_fred_walk8 = 15415;
constexpr int ad_fred_walk9 = 15416;
constexpr int ad_fred_walk10 = 15417;
constexpr int ad_fred_walk11 = 15418;
constexpr int ad_fred_walk12 = 15419;
constexpr int ad_fred_walk13 = 15420;
constexpr int ad_fred_walk14 = 15421;
constexpr int ad_fred_walk15 = 15422;
constexpr int ad_fred_walk16 = 15423;
constexpr int ad_fred_fireweapon = 15424;
constexpr int ad_fred_sfire1 = 15425;
constexpr int ad_fred_sfire2 = 15426;
constexpr int ad_fred_sfire3 = 15427;
constexpr int ad_fred_sfire4 = 15428;
constexpr int ad_fred_sfire5 = 15429;
constexpr int ad_fred_sfire6 = 15430;
constexpr int ad_fred_sfire7 = 15431;
constexpr int ad_fred_sfire8 = 15432;
constexpr int ad_fred_standfire = 15433;
constexpr int ad_fred_sfire9 = 15434;
constexpr int ad_fred_sfire10 = 15435;
constexpr int ad_fred_sfire11 = 15436;
constexpr int ad_fred_sfire12 = 15437;
constexpr int ad_fred_sfire13 = 15438;
constexpr int ad_fred_sfire14 = 15439;
constexpr int ad_fred_sfire15 = 15440;
constexpr int ad_fred_sfire16 = 15441;
constexpr int ad_fred_sfire17 = 15442;
constexpr int ad_fred_sfire18 = 15443;
constexpr int ad_fred_sfire19 = 15444;
constexpr int ad_fred_sfire20 = 15445;
constexpr int ad_fred_sfire21 = 15446;
constexpr int ad_fred_sfire22 = 15447;
constexpr int ad_fred_sfire23 = 15448;
constexpr int ad_fred_sfire24 = 15449;
constexpr int ad_fred_sfire25 = 15450;
constexpr int ad_fred_sfire26 = 15451;
constexpr int ad_fred_sfire27 = 15452;
constexpr int ad_fred_runframe = 15453;
constexpr int ad_fred_run = 15454;
constexpr int ad_fred_blade = 15455;
constexpr int ad_fred_bswing1 = 15456;
constexpr int ad_fred_bswing2 = 15457;
constexpr int ad_fred_bswing3 = 15458;
constexpr int ad_fred_bswing4 = 15459;
constexpr int ad_fred_bswing5 = 15460;
constexpr int ad_fred_bswing6 = 15461;
constexpr int ad_fred_bswing7 = 15462;
constexpr int ad_fred_bswing8 = 15463;
constexpr int ad_fred_bswing9 = 15464;
constexpr int ad_fred_bswing10 = 15465;
constexpr int ad_fred_bswing11 = 15466;
constexpr int ad_fred_bswing12 = 15467;
constexpr int ad_fred_bswing13 = 15468;
constexpr int ad_fred_bswing14 = 15469;
constexpr int ad_fred_fswing1 = 15470;
constexpr int ad_fred_fswing2 = 15471;
constexpr int ad_fred_fswing3 = 15472;
constexpr int ad_fred_fswing4 = 15473;
constexpr int ad_fred_fswing5 = 15474;
constexpr int ad_fred_fswing6 = 15475;
constexpr int ad_fred_fswing7 = 15476;
constexpr int ad_fred_fswing8 = 15477;
constexpr int ad_fred_fswing9 = 15478;
constexpr int ad_fred_fswing10 = 15479;
constexpr int ad_fred_fswing11 = 15480;
constexpr int ad_fred_fswinge1 = 15481;
constexpr int ad_fred_fswinge2 = 15482;
constexpr int ad_fred_fswinge3 = 15483;
constexpr int ad_fred_fswinge4 = 15484;
constexpr int ad_fred_fswinge5 = 15485;
constexpr int ad_fred_fswinge6 = 15486;
constexpr int ad_fred_fswinge7 = 15487;
constexpr int ad_fred_fswinge8 = 15488;
constexpr int ad_fred_fswinge9 = 15489;
constexpr int ad_fred_fswinge10 = 15490;
constexpr int ad_fred_pain1 = 15491;
constexpr int ad_fred_pain2 = 15492;
constexpr int ad_fred_pain3 = 15493;
constexpr int ad_fred_pain4 = 15494;
constexpr int ad_fred_pain5 = 15495;
constexpr int ad_fred_pain6 = 15496;
constexpr int ad_fred_pain7 = 15497;
constexpr int ad_fred_pain8 = 15498;
constexpr int ad_fred_pain9 = 15499;
constexpr int ad_fred_pain10 = 15500;
constexpr int ad_fred_pain11 = 15501;
constexpr int ad_fred_pain12 = 15502;
constexpr int ad_fred_painb1 = 15503;
constexpr int ad_fred_painb2 = 15504;
constexpr int ad_fred_painb3 = 15505;
constexpr int ad_fred_painb4 = 15506;
constexpr int ad_fred_painb5 = 15507;
constexpr int ad_fred_pain = 15508;
constexpr int ad_fred_death1 = 15509;
constexpr int ad_fred_death2 = 15510;
constexpr int ad_fred_death3 = 15511;
constexpr int ad_fred_death4 = 15512;
constexpr int ad_fred_death5 = 15513;
constexpr int ad_fred_death6 = 15514;
constexpr int ad_fred_death7 = 15515;
constexpr int ad_fred_death8 = 15516;
constexpr int ad_fred_death9 = 15517;
constexpr int ad_fred_death10 = 15518;
constexpr int ad_fred_death11 = 15519;
constexpr int ad_fred_death12 = 15520;
constexpr int ad_fred_death13 = 15521;
constexpr int ad_fred_death14 = 15522;
constexpr int ad_fred_death15 = 15523;
constexpr int ad_fred_death16 = 15524;
constexpr int ad_fred_death17 = 15525;
constexpr int ad_fred_death18 = 15526;
constexpr int ad_fred_death19 = 15527;
constexpr int ad_fred_death20 = 15528;
constexpr int ad_fred_death21 = 15529;
constexpr int ad_fred_death22 = 15530;
constexpr int ad_fred_death23 = 15531;
constexpr int ad_fred_death24 = 15532;
constexpr int ad_fred_death25 = 15533;
constexpr int ad_fred_death26 = 15534;
constexpr int ad_fred_death27 = 15535;
constexpr int ad_fred_death28 = 15536;
constexpr int ad_fred_death29 = 15537;
constexpr int ad_fred_death30 = 15538;
constexpr int ad_fred_death31 = 15539;
constexpr int ad_fred_death32 = 15540;
constexpr int ad_fred_death33 = 15541;
constexpr int ad_fred_death34 = 15542;
constexpr int ad_fred_death35 = 15543;
constexpr int ad_fred_explode = 15544;
constexpr int ad_fred_die = 15545;
constexpr int ad_monster_freddie = 15546;
constexpr int ad_monster_edie = 15547;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm freddie_death_wav {69138}; // "freddie/death.wav"
constexpr game::StrImm freddie_explode_major_wav {69139}; // "freddie/explode_major.wav"
constexpr game::StrImm freddie_idle1_wav {69137}; // "freddie/idle1.wav"
constexpr game::StrImm freddie_mangle_wav {69133}; // "freddie/mangle.wav"
constexpr game::StrImm freddie_pain_wav {69140}; // "freddie/pain.wav"
constexpr game::StrImm freddie_painshrt_wav {69141}; // "freddie/painshrt.wav"
constexpr game::StrImm freddie_sawstart_wav {69134}; // "freddie/sawstart.wav"
constexpr game::StrImm freddie_sight_wav {69142}; // "freddie/sight.wav"
constexpr game::StrImm freddie_step2_wav {69145}; // "freddie/step2.wav"
constexpr game::StrImm freddie_step3_wav {69146}; // "freddie/step3.wav"
constexpr game::StrImm freddie_step_wav {69144}; // "freddie/step.wav"
constexpr game::StrImm freddie_stfire_wav {69048}; // "freddie/stfire.wav"
constexpr game::StrImm progs_gib_freddiejunk_mdl {69136}; // "progs/gib_freddiejunk.mdl"
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_metal3_mdl {69038}; // "progs/gib_metal3.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_mon_freddie_mdl {69135}; // "progs/mon_freddie.mdl"
constexpr game::StrImm was_exterminated_by_freddie_nl {69143}; // " was exterminated by Freddie\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_freddie.qc:86
void ad_fred_fireweapon (Ent self, glm::vec3 ad_weapofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fireweapon);
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_FREDDIEPROJ + (ad_skill * ad_SPEED_FREDDIESKILL);
	const bool laser = ((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0;
	const float baseSpeed = G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_);
	self.set (&qfields::ad_attack_speed, baseSpeed * (laser ? 1.0f : projectile::nailScale));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_weapofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_weapofs);
	// if (self.ad_attack_timer && ad_skill > ad_SKILL_NORMAL) {
	t0 = self->ad_attack_timer;
	if (t0 && (G->ad_skill > G->TRUE_))
	{
		// if (self.cnt == 1)
		if (self->cnt == 1.0f)
		{
			// self.ad_attack_track = ad_SUB_Tracking(self.enemy.origin, ad_weapofs, self.enemy, self.ad_attack_speed);
			self.set (&qfields::ad_attack_track,
			          qc::ad_SUB_Tracking (self, E (self->enemy)->origin, ad_weapofs, self->enemy, self->ad_attack_speed));
			// else self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, ad_weapofs, self.enemy, self.ad_attack_speed);
		}
		else
		{
			self.set (&qfields::ad_attack_track,
			          qc::ad_SUB_Tracking (self, self->ad_attack_track, ad_weapofs, self->enemy, self->ad_attack_speed));
			// ad_dir = normalize(self.ad_attack_track - ad_org);
		}
		ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
		// else {
		// ad_vec = v_right*(ad_crandom()*(20+random()*50));
	}
	else
	{
		t0 = qc::ad_crandom ();
		t1 = QI (qbi::random () * 50.0f);
		ad_vec = G->v_right * (t0 * (20.0f + QF (t1)));
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
		// if (self.spawnflags & ad_MON_FREDDIE_LASER) {
	}
	if (laser)
	{
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_LASER, self.ad_attack_speed);
		qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
		// };
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "weapons/rocket1i.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_rocket1i_wav, 1.0f, G->TRUE_);
	// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_MONNG, self->ad_attack_speed);
	// };
}

// ad/ad_mon_freddie.qc:128
static void ad_fred_sfire1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_sfire1 = [ $sfire1, ad_fred_sfire2 ] {ad_ai_face();
	float t0;
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 0.5 + (ad_skill*0.5);
	t0 = (G->time + 0.5f) + (G->ad_skill * 0.5f);
	self.set (&qfields::ad_pain_finished, t0);
	// sound (self, ad_CHAN_WEAPON, "freddie/stfire.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::freddie_stfire_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_freddie.qc:137
static void ad_fred_sfire8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_sfire8 = [ $sfire8, ad_fred_sfire9 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// self.ad_attack_chance = 4 + ad_skill*2;
	self.set (&qfields::ad_attack_chance, 4.0f + (G->ad_skill * 2.0f));
	// };
}

// ad/ad_mon_freddie.qc:146
void ad_fred_standfire (Ent self, glm::vec3 ad_weapofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_standfire);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// if (!self.enemy || self.enemy.health < 1) self.cnt = 10;
	t0 = QCPP_ENOT (self->enemy);
	if (!QI (t0))
	{
		t1 = QI (E (self->enemy)->health < 1.0f);
	}
	if (t0 || QF (t1))
	{
		self.set (&qfields::cnt, 10.0f);
		// else if (ad_visxray(self.enemy, ad_weapofs, '0 0 0', ad_FALSE))
	}
	else
	{
		t0 = qc::ad_visxray (self, self->enemy, ad_weapofs, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			// self.cnt = self.cnt + 1;
			self.set (&qfields::cnt, self->cnt + 1.0f);
			// else self.cnt = 0;
		}
		else
		{
			self.set (&qfields::cnt, 0.0f);
			// if (self.cnt > self.ad_attack_chance) self.think = self.ad_th_charge;
		}
	}
	if (self->cnt > self->ad_attack_chance)
	{
		self.set (&qfields::think, self->ad_th_charge);
		// };
		return;
	}
	// else ad_fred_fireweapon(ad_weapofs);
	qc::ad_fred_fireweapon (self, ad_weapofs);
	// };
}

// ad/ad_mon_freddie.qc:175
static void ad_fred_sfire15_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_sfire15 = [ $sfire15, ad_fred_sfire16 ] {ad_fred_standfire('42 -14 23');
	qc::ad_fred_standfire (self, glm::vec3 (42.0f, -14.0f, 23.0f));
	// if (self.health > 0 && ad_skill == ad_SKILL_EASY) self.think = self.ad_th_charge;};
	if ((self->health > 0.0f) && (G->ad_skill == G->cVR_OffHand))
	{
		self.set (&qfields::think, self->ad_th_charge);
	}
}

// ad/ad_mon_freddie.qc:181
static void ad_fred_sfire19_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_sfire19 = [ $sfire19, ad_fred_sfire20 ] {ad_fred_standfire('36 -17 26');
	qc::ad_fred_standfire (self, glm::vec3 (36.0f, -17.0f, 26.0f));
	// if (self.health > 0 && ad_skill == ad_SKILL_NORMAL) self.think = self.ad_th_charge;};
	if ((self->health > 0.0f) && (G->ad_skill == G->TRUE_))
	{
		self.set (&qfields::think, self->ad_th_charge);
	}
}

// ad/ad_mon_freddie.qc:200
void ad_fred_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_runframe);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!self.enemy || self.enemy.health < 1) self.ad_attack_timer = ad_FALSE;
	t0 = QCPP_ENOT (E (G->self)->enemy);
	if (!QI (t0))
	{
		t1 = QI (E (E (G->self)->enemy)->health < 1.0f);
	}
	if (t0 || QF (t1))
	{
		game::self ().set (&qfields::ad_attack_timer, 0.0f);
	}
	// if (self.ad_attack_timer) self.frame = $rfire1 + self.ad_walkframe;
	if (E (G->self)->ad_attack_timer != 0.0f)
	{
		game::self ().set (&qfields::frame, 16.0f + E (G->self)->ad_walkframe);
		// else self.frame = $run1 + self.ad_walkframe;
	}
	else
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	}
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 1) ad_monster_footstep(ad_FALSE);
			break;
		case 1:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			// else if (self.ad_walkframe == 10) ad_monster_footstep(ad_FALSE);
			break;
		case 10:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			break;
	}
	// if (self.ad_walkframe == 0) {self.distance = 24;self.ad_attack_offset = '50 -20 32';}
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			game::self ().set (&qfields::distance, 24.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (50.0f, -20.0f, 32.0f));
			// else if (self.ad_walkframe == 1) {self.distance = 19;self.ad_attack_offset = '43 -18 33';}
			break;
		case 1:
			game::self ().set (&qfields::distance, 19.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (43.0f, -18.0f, 33.0f));
			// else if (self.ad_walkframe == 2) {self.distance = 1;self.ad_attack_offset = '53 -20 27';}
			break;
		case 2:
			game::self ().set (&qfields::distance, 1.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (53.0f, -20.0f, 27.0f));
			// else if (self.ad_walkframe == 3) {self.distance = 2;self.ad_attack_offset = '47 -19 31';}
			break;
		case 3:
			game::self ().set (&qfields::distance, 2.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -19.0f, 31.0f));
			// else if (self.ad_walkframe == 4) {self.distance = 5;self.ad_attack_offset = '54 -17 29';}
			break;
		case 4:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (54.0f, -17.0f, 29.0f));
			// else if (self.ad_walkframe == 5) {self.distance = 10;self.ad_attack_offset = '47 -17 35';}
			break;
		case 5:
			game::self ().set (&qfields::distance, 10.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -17.0f, 35.0f));
			// else if (self.ad_walkframe == 6) {self.distance = 5;self.ad_attack_offset = '53 -15 32';}
			break;
		case 6:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (53.0f, -15.0f, 32.0f));
			// else if (self.ad_walkframe == 7) {self.distance = 5;self.ad_attack_offset = '47 -15 36';}
			break;
		case 7:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -15.0f, 36.0f));
			// else if (self.ad_walkframe == 8) {self.distance = 24;self.ad_attack_offset = '50 -13 32';}
			break;
		case 8:
			game::self ().set (&qfields::distance, 24.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (50.0f, -13.0f, 32.0f));
			// else if (self.ad_walkframe == 9) {self.distance = 19;self.ad_attack_offset = '46 -15 33';}
			break;
		case 9:
			game::self ().set (&qfields::distance, 19.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (46.0f, -15.0f, 33.0f));
			// else if (self.ad_walkframe == 10) {self.distance = 1;self.ad_attack_offset = '51 -14 33';}
			break;
		case 10:
			game::self ().set (&qfields::distance, 1.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (51.0f, -14.0f, 33.0f));
			// else if (self.ad_walkframe == 11) {self.distance = 2;self.ad_attack_offset = '47 -14 32';}
			break;
		case 11:
			game::self ().set (&qfields::distance, 2.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -14.0f, 32.0f));
			// else if (self.ad_walkframe == 12) {self.distance = 5;self.ad_attack_offset = '52 -14 33';}
			break;
		case 12:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (52.0f, -14.0f, 33.0f));
			// else if (self.ad_walkframe == 13) {self.distance = 10;self.ad_attack_offset = '47 -14 36';}
			break;
		case 13:
			game::self ().set (&qfields::distance, 10.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -14.0f, 36.0f));
			// else if (self.ad_walkframe == 14) {self.distance = 5;self.ad_attack_offset = '49 -14 35';}
			break;
		case 14:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (49.0f, -14.0f, 35.0f));
			// else if (self.ad_walkframe == 15) {self.distance = 5;self.ad_attack_offset = '45 -15 34';}
			break;
		case 15:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (45.0f, -15.0f, 34.0f));
			break;
	}
	// if (self.ad_attack_timer) {
	if (E (G->self)->ad_attack_timer != 0.0f)
	{
		// ad_ai_face();
		qc::ad_ai_face (game::self ());
		// self.cnt = self.cnt + 1;
		game::self ().set (&qfields::cnt, E (G->self)->cnt + 1.0f);
		// if (self.cnt > 2) self.ad_attack_timer = ad_FALSE;
		if (E (G->self)->cnt > 2.0f)
		{
			game::self ().set (&qfields::ad_attack_timer, 0.0f);
			// else ad_fred_fireweapon(self.ad_attack_offset);
		}
		else
		{
			qc::ad_fred_fireweapon (game::self (), E (G->self)->ad_attack_offset);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 15) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 15.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_fred_runframe;
	game::self ().set (&qfields::think, G->ad_fred_runframe);
	// ad_ai_run(self.distance);
	qc::ad_ai_run (E (G->self)->distance);
	// };
}

// ad/ad_mon_freddie.qc:251
void ad_fred_run ()
{
	const FnFrame frame (fnum::ad_fred_run);
	// void() ad_fred_run = { self.ad_walkframe = 0; ad_fred_runframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_fred_runframe ();
}

// ad/ad_mon_freddie.qc:257
void ad_fred_blade (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_blade);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_damagebreakable(20);       // Damage any breakables
	qc::ad_ai_damagebreakable (20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE)) return; // Too far away // AD support: reach and melee arc
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), E (G->self)->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI (qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		return;
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// sound (self, ad_CHAN_WEAPON, "freddie/mangle.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::freddie_mangle_wav, 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 15;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 15.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// };
}

// ad/ad_mon_freddie.qc:283
static void ad_fred_bswing1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_bswing1 = [ $bswing1, ad_fred_bswing2 ] {ad_ai_faceforward(20);
	qc::ad_ai_faceforward (self, 20.0f);
	// sound (self, ad_CHAN_WEAPON, "freddie/sawstart.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::freddie_sawstart_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_freddie.qc:301
static void ad_fred_fswing1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_fswing1 = [ $fswing1, ad_fred_fswing2 ] {ad_ai_faceforward(8);
	qc::ad_ai_faceforward (self, 8.0f);
	// sound (self, ad_CHAN_WEAPON, "freddie/sawstart.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::freddie_sawstart_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_freddie.qc:306
static void ad_fred_fswing4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_fswing4 = [ $fswing4, ad_fred_fswing5 ] {ad_ai_faceforward(4);
	qc::ad_ai_faceforward (self, 4.0f);
	// self.nextthink = time + 0.08; ad_monster_footstep(ad_FALSE);};
	self.set (&qfields::nextthink, G->time + 0.0799999982f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_freddie.qc:314
static void ad_fred_fswing8_act (Ent)
{
	QCPP_VM ();
	// void() ad_fred_fswing8 = [ $fswing8, ad_fred_fswing9 ] {ad_ai_faceforward(2);ad_fred_blade(-200);
	qc::ad_ai_faceforward (game::self (), 2.0f);
	qc::ad_fred_blade (-200.0f);
	// self.nextthink = time + 0.05;};
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_freddie.qc:318
static void ad_fred_fswing11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_fred_fswing11 = [ $fswing11, ad_fred_fswinge1 ] {
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy && self.enemy.health > 1 && self.health > 0) {
	t0 = self->enemy.ofs ();
	if (t0)
	{
		t1 = QI (E (self->enemy)->health > 1.0f);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (self->health > 0.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// if (ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL)) self.think = ad_fred_bswing1;
		t0 = QI (qc::ad_ai_checkmelee (self, self->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_fred_bswing1);
		}
		// };
	}
}

// ad/ad_mon_freddie.qc:363
void ad_fred_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain);
	float t0, t1;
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
			// self.ad_pain_finished = time + 2 + random()*2;
			t0 = G->time + 2.0f;
			t1 = qbi::random () * 2.0f;
			t0 = t0 + t1;
			self.set (&qfields::ad_pain_finished, t0);
			// ad_fred_painb1();
			game::playFrame (G->ad_fred_painb1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 3 + random()*2;
			t0 = G->time + 3.0f;
			t1 = qbi::random () * 2.0f;
			t0 = t0 + t1;
			self.set (&qfields::ad_pain_finished, t0);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_fred_pain1();
			game::playFrame (G->ad_fred_pain1);
		}
		// };
	}
}

// ad/ad_mon_freddie.qc:426
void ad_fred_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_explode);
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
	// ad_ThrowGib(4, 2 + rint(random()*4));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
	// ad_ThrowGib(5, 2 + rint(random()*4));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
	// ad_ThrowGib(25, 1);
	qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 1 + rint(random()*2));
	t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 11.0f, QF (t0));
	// ad_ThrowGib(12, 2 + rint(random()*2));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 12.0f, QF (t0));
	// ad_ThrowGib(13, 2 + rint(random()*2));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 13.0f, QF (t0));
	// };
}

// ad/ad_mon_freddie.qc:459
void ad_fred_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// ad_fred_death1 ();
		game::playFrame (G->ad_fred_death1);
	}
	// };
}

// ad/ad_mon_freddie.qc:474
void ad_monster_freddie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_freddie);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_freddie.mdl";   // was edie.mdl
	self.set (&qfields::mdl, qstr::progs_mon_freddie_mdl);
	// self.ad_headmdl = "progs/h_ogre.mdl";   // ID ogre
	self.set (&qfields::ad_headmdl, qstr::progs_h_ogre_mdl);
	// self.ad_gib1mdl = "progs/gib_freddiejunk.mdl"; // wreckage.mdl
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_freddiejunk_mdl);
	// self.ad_gib2mdl = "progs/gib_metal1.mdl";  // Breakable metal
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_metal1_mdl);
	// self.ad_gib3mdl = "progs/gib_metal3.mdl";  // Breakable metal
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_metal3_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);  // ID Ogre head
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);  // Multiple chunks of junk
	bi::precache_model (self->ad_gib1mdl);
	// self.ad_gib1frame = 3;     // 4 frames choose from
	self.set (&qfields::ad_gib1frame, 3.0f);
	// precache_model (self.ad_gib2mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_idle_sound = "freddie/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::freddie_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound("freddie/sawstart.wav");
	bi::precache_sound (qstr::freddie_sawstart_wav);
	// precache_sound("freddie/mangle.wav");
	bi::precache_sound (qstr::freddie_mangle_wav);
	// precache_model (ad_MODEL_PROJ_NGRED);
	bi::precache_model (Str (G->ad_MODEL_PROJ_NGRED));
	// precache_sound("freddie/stfire.wav");
	bi::precache_sound (qstr::freddie_stfire_wav);
	// if (self.spawnflags & ad_MON_FREDDIE_LASER) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model (ad_MODEL_PROJ_LASER);
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
		// precache_sound (ad_SOUND_LASER_FIRE);
		bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
		// precache_sound (ad_SOUND_LASER_HIT);
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	}
	// self.ad_death_sound = "freddie/death.wav";
	self.set (&qfields::ad_death_sound, qstr::freddie_death_wav);
	// self.ad_death_sound2 = "freddie/explode_major.wav";
	self.set (&qfields::ad_death_sound2, qstr::freddie_explode_major_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// self.ad_pain_sound = "freddie/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::freddie_pain_wav);
	// self.ad_pain_sound2 = "freddie/painshrt.wav";
	self.set (&qfields::ad_pain_sound2, qstr::freddie_painshrt_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_sight_sound = "freddie/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::freddie_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->FL_CLIENT_);
	}
	// if (self.health < 1) self.health = 500;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 500.0f);
	}
	// self.ad_gibhealth = -80;    // Hard to gib
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;    // takes alot to pain
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// if (!self.ad_infightextra) self.ad_infightextra = 2; // 2x infighting dmg
	if (!QI (self->ad_infightextra))
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_meleerange = ad_MONAI_MELEEFREDDIE; // Blade range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_FREDDIE;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->IID_ANTIGRAV_);
	}
	// self.ad_pain_timeout = 2;    // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_offset = '0 0 0';  // Run + Gun vector
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was exterminated by Freddie\n";
	self.set (&qfields::ad_deathstring, qstr::was_exterminated_by_freddie_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_stepc1 = "freddie/step.wav";
	self.set (&qfields::ad_stepc1, qstr::freddie_step_wav);
	// self.ad_stepc2 = "freddie/step2.wav";
	self.set (&qfields::ad_stepc2, qstr::freddie_step2_wav);
	// self.ad_stepc3 = "freddie/step.wav";
	self.set (&qfields::ad_stepc3, qstr::freddie_step_wav);
	// self.ad_stepc4 = "freddie/step2.wav";
	self.set (&qfields::ad_stepc4, qstr::freddie_step2_wav);
	// self.ad_stepc5 = "freddie/step3.wav";
	self.set (&qfields::ad_stepc5, qstr::freddie_step3_wav);
	// precache_sound (self.ad_stepc1);
	bi::precache_sound (self->ad_stepc1);
	// precache_sound (self.ad_stepc2);
	bi::precache_sound (self->ad_stepc2);
	// precache_sound (self.ad_stepc5);
	bi::precache_sound (self->ad_stepc5);
	// self.ad_steptype = ad_FS_TYPECUSTOM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_th_checkattack = ad_FreddieCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_FreddieCheckAttack);
	// self.ad_th_stand = ad_fred_stand1;
	self.set (&qfields::ad_th_stand, G->ad_fred_stand1);
	// self.ad_th_walk = ad_fred_walk1;
	self.set (&qfields::ad_th_walk, G->ad_fred_walk1);
	// self.ad_th_run = ad_fred_run;
	self.set (&qfields::ad_th_run, G->ad_fred_run);
	// self.ad_th_melee = ad_fred_fswing1;  // Blade arm
	self.set (&qfields::ad_th_melee, G->ad_fred_fswing1);
	// self.ad_th_missile = ad_fred_sfire1;  // Spike/Laser bolts
	self.set (&qfields::ad_th_missile, G->ad_fred_sfire1);
	// self.ad_th_charge = ad_fred_sfire24;  // End of barrel weapon
	self.set (&qfields::ad_th_charge, G->ad_fred_sfire24);
	// self.ad_th_pain = ad_fred_pain;
	self.set (&qfields::ad_th_pain, G->ad_fred_pain);
	// self.ad_th_die = ad_fred_die;
	self.set (&qfields::ad_th_die, G->ad_fred_die);
	// self.ad_th_gibdie = ad_fred_explode;
	self.set (&qfields::ad_th_gibdie, G->ad_fred_explode);
	// self.ad_classtype = ad_CT_MONFREDDIE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONFREDDIE);
	// self.ad_classgroup = ad_CG_OGRE;
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_freddie.qc:573
void ad_monster_edie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_edie);
	// void() ad_monster_edie = { ad_monster_freddie(); }
	qc::ad_monster_freddie ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_freddie[] = {
	// ad/ad_mon_freddie.qc:55
	{fnum::ad_fred_stand1, 149, fnum::ad_fred_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_fred_stand2, 150, fnum::ad_fred_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_fred_stand3, 151, fnum::ad_fred_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_fred_stand4, 152, fnum::ad_fred_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_fred_stand5, 153, fnum::ad_fred_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_fred_stand6, 154, fnum::ad_fred_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_fred_stand7, 155, fnum::ad_fred_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_fred_stand8, 156, fnum::ad_fred_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8

	// ad/ad_mon_freddie.qc:65
	{fnum::ad_fred_walk1, 0, fnum::ad_fred_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (20.0f); }}, // $run1
	{fnum::ad_fred_walk2, 1, fnum::ad_fred_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (16.0f); }}, // $run2
	{fnum::ad_fred_walk3, 2, fnum::ad_fred_walk4, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $run3
	{fnum::ad_fred_walk4, 3, fnum::ad_fred_walk5, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $run4
	{fnum::ad_fred_walk5, 4, fnum::ad_fred_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $run5
	{fnum::ad_fred_walk6, 5, fnum::ad_fred_walk7, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $run6
	{fnum::ad_fred_walk7, 6, fnum::ad_fred_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $run7
	{fnum::ad_fred_walk8, 7, fnum::ad_fred_walk9, [] (Ent) { qc::ad_ai_walk (16.0f); }}, // $run8
	{fnum::ad_fred_walk9, 8, fnum::ad_fred_walk10, [] (Ent) { qc::ad_ai_walk (20.0f); }}, // $run9
	{fnum::ad_fred_walk10, 9, fnum::ad_fred_walk11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (16.0f); }}, // $run10
	{fnum::ad_fred_walk11, 10, fnum::ad_fred_walk12, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $run11
	{fnum::ad_fred_walk12, 11, fnum::ad_fred_walk13, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $run12
	{fnum::ad_fred_walk13, 12, fnum::ad_fred_walk14, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $run13
	{fnum::ad_fred_walk14, 13, fnum::ad_fred_walk15, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $run14
	{fnum::ad_fred_walk15, 14, fnum::ad_fred_walk16, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $run15
	{fnum::ad_fred_walk16, 15, fnum::ad_fred_walk1, [] (Ent) { qc::ad_ai_walk (16.0f); }}, // $run16

	// ad/ad_mon_freddie.qc:128
	{fnum::ad_fred_sfire1, 32, fnum::ad_fred_sfire2, ad_fred_sfire1_act}, // $sfire1
	{fnum::ad_fred_sfire2, 33, fnum::ad_fred_sfire3, [] (Ent self) { qc::ad_ai_face (self); }}, // $sfire2
	{fnum::ad_fred_sfire3, 34, fnum::ad_fred_sfire4, [] (Ent self) { qc::ad_ai_face (self); }}, // $sfire3
	{fnum::ad_fred_sfire4, 35, fnum::ad_fred_sfire5, [] (Ent self) { qc::ad_ai_face (self); }}, // $sfire4
	{fnum::ad_fred_sfire5, 36, fnum::ad_fred_sfire6, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $sfire5
	{fnum::ad_fred_sfire6, 37, fnum::ad_fred_sfire7, [] (Ent self) { qc::ad_ai_face (self); }}, // $sfire6
	{fnum::ad_fred_sfire7, 38, fnum::ad_fred_sfire8, [] (Ent self) { qc::ad_ai_face (self); }}, // $sfire7
	{fnum::ad_fred_sfire8, 39, fnum::ad_fred_sfire9, ad_fred_sfire8_act}, // $sfire8
	{fnum::ad_fred_sfire9, 40, fnum::ad_fred_sfire10, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 20.0f)); }}, // $sfire9
	{fnum::ad_fred_sfire10, 41, fnum::ad_fred_sfire11, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 20.0f)); }}, // $sfire10
	{fnum::ad_fred_sfire11, 42, fnum::ad_fred_sfire12, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 22.0f)); }}, // $sfire11
	{fnum::ad_fred_sfire12, 43, fnum::ad_fred_sfire13, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 22.0f)); }}, // $sfire12
	{fnum::ad_fred_sfire13, 44, fnum::ad_fred_sfire14, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (45.0f, -12.0f, 23.0f)); }}, // $sfire13
	{fnum::ad_fred_sfire14, 45, fnum::ad_fred_sfire15, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (42.0f, -12.0f, 25.0f)); }}, // $sfire14
	{fnum::ad_fred_sfire15, 46, fnum::ad_fred_sfire16, ad_fred_sfire15_act}, // $sfire15
	{fnum::ad_fred_sfire16, 47, fnum::ad_fred_sfire17, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (38.0f, -14.0f, 27.0f)); }}, // $sfire16
	{fnum::ad_fred_sfire17, 48, fnum::ad_fred_sfire18, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (38.0f, -17.0f, 26.0f)); }}, // $sfire17
	{fnum::ad_fred_sfire18, 49, fnum::ad_fred_sfire19, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (36.0f, -17.0f, 28.0f)); }}, // $sfire18
	{fnum::ad_fred_sfire19, 50, fnum::ad_fred_sfire20, ad_fred_sfire19_act}, // $sfire19
	{fnum::ad_fred_sfire20, 51, fnum::ad_fred_sfire21, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (30.0f, -17.0f, 28.0f)); }}, // $sfire20
	{fnum::ad_fred_sfire21, 52, fnum::ad_fred_sfire22, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (30.0f, -18.0f, 25.0f)); }}, // $sfire21
	{fnum::ad_fred_sfire22, 53, fnum::ad_fred_sfire23, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (25.0f, -18.0f, 27.0f)); }}, // $sfire22
	{fnum::ad_fred_sfire23, 54, fnum::ad_fred_sfire24, [] (Ent self) { qc::ad_fred_standfire (self, glm::vec3 (25.0f, -18.0f, 27.0f)); }}, // $sfire23
	{fnum::ad_fred_sfire24, 55, fnum::ad_fred_sfire25}, // $sfire24
	{fnum::ad_fred_sfire25, 56, fnum::ad_fred_sfire26}, // $sfire25
	{fnum::ad_fred_sfire26, 57, fnum::ad_fred_sfire27}, // $sfire26
	{fnum::ad_fred_sfire27, 58, fnum::ad_fred_run}, // $sfire27

	// ad/ad_mon_freddie.qc:283
	{fnum::ad_fred_bswing1, 98, fnum::ad_fred_bswing2, ad_fred_bswing1_act}, // $bswing1
	{fnum::ad_fred_bswing2, 99, fnum::ad_fred_bswing3, [] (Ent self) { qc::ad_ai_faceforward (self, 12.0f); }}, // $bswing2
	{fnum::ad_fred_bswing3, 100, fnum::ad_fred_bswing4, [] (Ent self) { qc::ad_ai_faceforward (self, 4.0f); }}, // $bswing3
	{fnum::ad_fred_bswing4, 101, fnum::ad_fred_bswing5, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 2.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $bswing4
	{fnum::ad_fred_bswing5, 102, fnum::ad_fred_bswing6, [] (Ent self) { qc::ad_ai_faceforward (self, 6.0f); qc::ad_fred_blade (200.0f); }}, // $bswing5
	{fnum::ad_fred_bswing6, 103, fnum::ad_fred_bswing7, [] (Ent self) { qc::ad_ai_faceforward (self, 4.0f); }}, // $bswing6
	{fnum::ad_fred_bswing7, 104, fnum::ad_fred_bswing8, [] (Ent self) { qc::ad_ai_faceforward (self, 4.0f); }}, // $bswing7
	{fnum::ad_fred_bswing8, 105, fnum::ad_fred_bswing9, [] (Ent self) { qc::ad_ai_faceforward (self, 8.0f); }}, // $bswing8
	{fnum::ad_fred_bswing9, 106, fnum::ad_fred_bswing10, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 8.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $bswing9
	{fnum::ad_fred_bswing10, 107, fnum::ad_fred_bswing11, [] (Ent self) { qc::ad_ai_faceforward (self, 8.0f); }}, // $bswing10
	{fnum::ad_fred_bswing11, 108, fnum::ad_fred_bswing12, [] (Ent self) { qc::ad_ai_faceforward (self, 8.0f); }}, // $bswing11
	{fnum::ad_fred_bswing12, 109, fnum::ad_fred_bswing13, [] (Ent self) { qc::ad_ai_faceforward (self, 12.0f); }}, // $bswing12
	{fnum::ad_fred_bswing13, 110, fnum::ad_fred_bswing14, [] (Ent self) { qc::ad_ai_faceforward (self, 10.0f); }}, // $bswing13
	{fnum::ad_fred_bswing14, 111, fnum::ad_fred_run, [] (Ent self) { qc::ad_ai_faceforward (self, 10.0f); }}, // $bswing14

	// ad/ad_mon_freddie.qc:301
	{fnum::ad_fred_fswing1, 77, fnum::ad_fred_fswing2, ad_fred_fswing1_act}, // $fswing1
	{fnum::ad_fred_fswing2, 78, fnum::ad_fred_fswing3, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 16.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $fswing2
	{fnum::ad_fred_fswing3, 79, fnum::ad_fred_fswing4, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 10.0f); self.set (&qfields::nextthink, G->time + 0.0900000036f); }}, // $fswing3
	{fnum::ad_fred_fswing4, 80, fnum::ad_fred_fswing5, ad_fred_fswing4_act}, // $fswing4
	{fnum::ad_fred_fswing5, 81, fnum::ad_fred_fswing6, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 2.0f); self.set (&qfields::nextthink, G->time + 0.0700000003f); }}, // $fswing5
	{fnum::ad_fred_fswing6, 82, fnum::ad_fred_fswing7, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 1.0f); self.set (&qfields::nextthink, G->time + 0.0700000003f); }}, // $fswing6
	{fnum::ad_fred_fswing7, 83, fnum::ad_fred_fswing8, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 1.0f); self.set (&qfields::nextthink, G->time + 0.0599999987f); }}, // $fswing7
	{fnum::ad_fred_fswing8, 84, fnum::ad_fred_fswing9, ad_fred_fswing8_act}, // $fswing8
	{fnum::ad_fred_fswing9, 85, fnum::ad_fred_fswing10, [] (Ent self) { qc::ad_ai_faceforward (self, 2.0f); }}, // $fswing9
	{fnum::ad_fred_fswing10, 86, fnum::ad_fred_fswing11, [] (Ent self) { qc::ad_ai_faceforward (self, 2.0f); }}, // $fswing10
	{fnum::ad_fred_fswing11, 87, fnum::ad_fred_fswinge1, ad_fred_fswing11_act}, // $fswing11

	// ad/ad_mon_freddie.qc:328
	{fnum::ad_fred_fswinge1, 88, fnum::ad_fred_fswinge2, [] (Ent self) { qc::ad_ai_faceforward (self, 2.0f); }}, // $fswinge1
	{fnum::ad_fred_fswinge2, 89, fnum::ad_fred_fswinge3, [] (Ent self) { qc::ad_ai_faceforward (self, 2.0f); }}, // $fswinge2
	{fnum::ad_fred_fswinge3, 90, fnum::ad_fred_fswinge4, [] (Ent self) { qc::ad_ai_faceforward (self, 3.0f); }}, // $fswinge3
	{fnum::ad_fred_fswinge4, 91, fnum::ad_fred_fswinge5, [] (Ent self) { qc::ad_ai_faceforward (self, 4.0f); }}, // $fswinge4
	{fnum::ad_fred_fswinge5, 92, fnum::ad_fred_fswinge6, [] (Ent self) { qc::ad_ai_faceforward (self, 8.0f); }}, // $fswinge5
	{fnum::ad_fred_fswinge6, 93, fnum::ad_fred_fswinge7, [] (Ent self) { qc::ad_ai_faceforward (self, 12.0f); }}, // $fswinge6
	{fnum::ad_fred_fswinge7, 94, fnum::ad_fred_fswinge8, [] (Ent self) { qc::ad_ai_faceforward (self, 16.0f); }}, // $fswinge7
	{fnum::ad_fred_fswinge8, 95, fnum::ad_fred_fswinge9, [] (Ent self) { qc::ad_ai_faceforward (self, 12.0f); }}, // $fswinge8
	{fnum::ad_fred_fswinge9, 96, fnum::ad_fred_fswinge10, [] (Ent self) { qc::ad_ai_faceforward (self, 16.0f); }}, // $fswinge9
	{fnum::ad_fred_fswinge10, 97, fnum::ad_fred_run, [] (Ent self) { QCPP_VM (); qc::ad_ai_faceforward (self, 16.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $fswinge10

	// ad/ad_mon_freddie.qc:341
	{fnum::ad_fred_pain1, 60, fnum::ad_fred_pain2}, // $pain1
	{fnum::ad_fred_pain2, 61, fnum::ad_fred_pain3, [] (Ent self) { qc::ad_ai_pain (self, 10.0f); }}, // $pain2
	{fnum::ad_fred_pain3, 62, fnum::ad_fred_pain4, [] (Ent self) { qc::ad_ai_pain (self, 9.0f); }}, // $pain3
	{fnum::ad_fred_pain4, 63, fnum::ad_fred_pain5, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $pain4
	{fnum::ad_fred_pain5, 64, fnum::ad_fred_pain6}, // $pain5
	{fnum::ad_fred_pain6, 65, fnum::ad_fred_pain7}, // $pain6
	{fnum::ad_fred_pain7, 66, fnum::ad_fred_pain8}, // $pain7
	{fnum::ad_fred_pain8, 67, fnum::ad_fred_pain9}, // $pain8
	{fnum::ad_fred_pain9, 68, fnum::ad_fred_pain10}, // $pain9
	{fnum::ad_fred_pain10, 69, fnum::ad_fred_pain11}, // $pain10
	{fnum::ad_fred_pain11, 70, fnum::ad_fred_pain12}, // $pain11
	{fnum::ad_fred_pain12, 71, fnum::ad_fred_run}, // $pain12

	// ad/ad_mon_freddie.qc:355
	{fnum::ad_fred_painb1, 72, fnum::ad_fred_painb2}, // $painb1
	{fnum::ad_fred_painb2, 73, fnum::ad_fred_painb3}, // $painb2
	{fnum::ad_fred_painb3, 74, fnum::ad_fred_painb4}, // $painb3
	{fnum::ad_fred_painb4, 75, fnum::ad_fred_painb5}, // $painb4
	{fnum::ad_fred_painb5, 76, fnum::ad_fred_run}, // $painb5

	// ad/ad_mon_freddie.qc:387
	{fnum::ad_fred_death1, 112, fnum::ad_fred_death2}, // $death1
	{fnum::ad_fred_death2, 113, fnum::ad_fred_death3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_fred_death3, 114, fnum::ad_fred_death4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_fred_death4, 115, fnum::ad_fred_death5}, // $death4
	{fnum::ad_fred_death5, 116, fnum::ad_fred_death6}, // $death5
	{fnum::ad_fred_death6, 117, fnum::ad_fred_death7}, // $death6
	{fnum::ad_fred_death7, 118, fnum::ad_fred_death8}, // $death7
	{fnum::ad_fred_death8, 119, fnum::ad_fred_death9}, // $death8
	{fnum::ad_fred_death9, 120, fnum::ad_fred_death10}, // $death9
	{fnum::ad_fred_death10, 121, fnum::ad_fred_death11}, // $death10
	{fnum::ad_fred_death11, 122, fnum::ad_fred_death12}, // $death11
	{fnum::ad_fred_death12, 123, fnum::ad_fred_death13}, // $death12
	{fnum::ad_fred_death13, 124, fnum::ad_fred_death14}, // $death13
	{fnum::ad_fred_death14, 125, fnum::ad_fred_death15}, // $death14
	{fnum::ad_fred_death15, 126, fnum::ad_fred_death16}, // $death15
	{fnum::ad_fred_death16, 127, fnum::ad_fred_death17}, // $death16
	{fnum::ad_fred_death17, 128, fnum::ad_fred_death18}, // $death17
	{fnum::ad_fred_death18, 129, fnum::ad_fred_death19}, // $death18
	{fnum::ad_fred_death19, 130, fnum::ad_fred_death20}, // $death19
	{fnum::ad_fred_death20, 131, fnum::ad_fred_death21}, // $death20
	{fnum::ad_fred_death21, 132, fnum::ad_fred_death22}, // $death21
	{fnum::ad_fred_death22, 133, fnum::ad_fred_death23}, // $death22
	{fnum::ad_fred_death23, 134, fnum::ad_fred_death24}, // $death23
	{fnum::ad_fred_death24, 135, fnum::ad_fred_death25}, // $death24
	{fnum::ad_fred_death25, 136, fnum::ad_fred_death26}, // $death25
	{fnum::ad_fred_death26, 137, fnum::ad_fred_death27}, // $death26
	{fnum::ad_fred_death27, 138, fnum::ad_fred_death28}, // $death27
	{fnum::ad_fred_death28, 139, fnum::ad_fred_death29}, // $death28
	{fnum::ad_fred_death29, 140, fnum::ad_fred_death30}, // $death29
	{fnum::ad_fred_death30, 141, fnum::ad_fred_death31}, // $death30
	{fnum::ad_fred_death31, 142, fnum::ad_fred_death32}, // $death31
	{fnum::ad_fred_death32, 143, fnum::ad_fred_death33}, // $death32
	{fnum::ad_fred_death33, 144, fnum::ad_fred_death34}, // $death33
	{fnum::ad_fred_death34, 145, fnum::ad_fred_death35, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death34
	{fnum::ad_fred_death35, 146, fnum::ad_fred_death35, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death35
};
// clang-format on
extern const game::FrameTable ad_mon_freddie_frames {frames_ad_mon_freddie, (int)Q_COUNTOF (frames_ad_mon_freddie)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_fred_fireweapon ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fireweapon (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_fred_standfire ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_standfire (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_fred_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_runframe ();
	QCPP_DONEG ();
}
void ad_fred_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_run ();
	QCPP_DONEG ();
}
void ad_fred_blade ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_blade (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_fred_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_fred_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_explode ();
	QCPP_DONEG ();
}
void ad_fred_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_die ();
	QCPP_DONEG ();
}
void ad_monster_freddie ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_freddie ();
	QCPP_DONEG ();
}
void ad_monster_edie ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_edie ();
	QCPP_DONEG ();
}
} // namespace qct
