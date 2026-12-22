// ad_mon_bossxxchthon.cpp -- the game code of QuakeC's ad/ad_mon_bossxxchthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossxxchthon.h"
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
constexpr int oldorigin_z = 15;
constexpr int ad_exactskin = 3383;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_xxchthon_FindTarget = 18721;
constexpr int ad_xxchthon_WaveSetupHP = 18722;
constexpr int ad_xxchthon_WaveCheck = 18723;
constexpr int ad_xxchthon_WaveTrigger = 18724;
constexpr int ad_xxchthon_idleframe = 18725;
constexpr int ad_xxchthon_idle = 18726;
constexpr int ad_xxchthon_missile = 18727;
constexpr int ad_xxchthon_attackframe = 18728;
constexpr int ad_xxchthon_attack = 18729;
constexpr int ad_xxchthon_shakeattack = 18730;
constexpr int ad_xxchthon_shakeframe = 18731;
constexpr int ad_xxchthon_shake = 18732;
constexpr int ad_xxchthon_pain = 18733;
constexpr int ad_xxchthon_lavasplash = 18734;
constexpr int ad_xxchthon_explode = 18735;
constexpr int ad_xxchthon_explosion = 18736;
constexpr int ad_xxchthon_death1 = 18737;
constexpr int ad_xxchthon_death2 = 18738;
constexpr int ad_xxchthon_death3 = 18739;
constexpr int ad_xxchthon_death4 = 18740;
constexpr int ad_xxchthon_death5 = 18741;
constexpr int ad_xxchthon_death6 = 18742;
constexpr int ad_xxchthon_death7 = 18743;
constexpr int ad_xxchthon_death8 = 18744;
constexpr int ad_xxchthon_death9 = 18745;
constexpr int ad_xxchthon_die = 18746;
constexpr int ad_xxchthon_rise1 = 18747;
constexpr int ad_xxchthon_rise2 = 18748;
constexpr int ad_xxchthon_rise3 = 18749;
constexpr int ad_xxchthon_rise4 = 18750;
constexpr int ad_xxchthon_rise5 = 18751;
constexpr int ad_xxchthon_rise6 = 18752;
constexpr int ad_xxchthon_rise7 = 18753;
constexpr int ad_xxchthon_rise8 = 18754;
constexpr int ad_xxchthon_rise9 = 18755;
constexpr int ad_xxchthon_rise10 = 18756;
constexpr int ad_xxchthon_rise11 = 18757;
constexpr int ad_xxchthon_rise12 = 18758;
constexpr int ad_xxchthon_rise13 = 18759;
constexpr int ad_xxchthon_rise14 = 18760;
constexpr int ad_xxchthon_rise15 = 18761;
constexpr int ad_xxchthon_rise16 = 18762;
constexpr int ad_xxchthon_rise17 = 18763;
constexpr int ad_xxchthon_awake = 18764;
constexpr int ad_monster_chthon = 18765;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chthon_attack1_wav {69985}; // "chthon/attack1.wav"
constexpr game::StrImm chthon_bounce_wav {67666}; // "chthon/bounce.wav"
constexpr game::StrImm chthon_death1_wav {69990}; // "chthon/death1.wav"
constexpr game::StrImm chthon_idle1_wav {70024}; // "chthon/idle1.wav"
constexpr game::StrImm chthon_lavasplash_wav {69986}; // "chthon/lavasplash.wav"
constexpr game::StrImm chthon_pain1_wav {69989}; // "chthon/pain1.wav"
constexpr game::StrImm chthon_sight1_wav {69991}; // "chthon/sight1.wav"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {70032}; // "........ ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm force_wave_hp {70020}; // "...... Force Wave HP ("
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm missing_trigger_name_nl {70031}; // "........ Missing trigger name!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm no_monster_count_nl {68090}; // ") - no monster count\n"
constexpr game::StrImm progs_mon_bosschthon_mdl {69988}; // "progs/mon_bosschthon.mdl"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm te_lavasplash {70022}; // "TE_LAVASPLASH"
constexpr game::StrImm te_slimesplash {70021}; // "TE_SLIMESPLASH"
constexpr game::StrImm tr_bosschthon {69998}; // "TR_BOSSCHTHON"
constexpr game::StrImm tr_bosschthongrn {70023}; // "TR_BOSSCHTHONGRN"
constexpr game::StrImm trig {67612}; // ") Trig ("
constexpr game::StrImm was_blown_apart_by_chthon_nl {69999}; // " was blown apart by Chthon\n"
constexpr game::StrImm wave {69817}; // "...... Wave ("
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossxxchthon.qc:42
float ad_xxchthon_FindTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_FindTarget);
	int ad_client;
	// if (self.health < 1) return ad_FALSE;
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	// if (ad_intermission_running > 0) return ad_FALSE;
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	// if (ad_cinematic_running > 0) return ad_FALSE;
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	// ad_client = checkclient ();
	ad_client = bi::checkclient ().ofs ();
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		return 0.0f;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return ad_FALSE;
	if (!QI ((float)((int)E (ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		return 0.0f;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return ad_FALSE;
	if ((float)((int)E (ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return ad_FALSE;
	if ((float)((int)E (ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return 0.0f;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible (self, Ent (ad_client));
	// if (!ad_enemy_vis) return ad_FALSE;
	if (!QI (G->ad_enemy_vis))
	{
		return 0.0f;
	}
	// if (self.ad_sight_nofront == ad_FALSE && !ad_infront(ad_client)) return ad_FALSE;
	if (self->ad_sight_nofront == G->cVR_OffHand && !qc::ad_infront (self, Ent (ad_client)))
	{
		return 0.0f;
	}
	// self.enemy = ad_client;
	self.set (&qfields::enemy, Ent (ad_client));
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossxxchthon.qc:79
void ad_xxchthon_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_WaveSetupHP);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		self.set (&qfields::health, self->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (self->ad_bosswavetotal - self->ad_bosswave) + 1.0f;
		t0 = t0 * self->ad_bosswaveqty;
		self.set (&qfields::health, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = self->health - self->ad_bosswaveqty;
		self.set (&qfields::ad_bosswavetrig, t0);
		// dprint("\b[BOSS]\b Wave ("); dprint(ftos(self.ad_bosswave));
	}
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	// dprint(")\n");
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
	// };
}

// ad/ad_mon_bossxxchthon.qc:105
float ad_xxchthon_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_WaveCheck);
	const Ent self = game::self ();
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (self->health > 1.0f && self->health < self->ad_bosswavetrig)
	{
		// self.noise = "";
		self.set (&qfields::noise, qstr::empty);
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case (self->ad_bosswave))
		{
			case 1:
				self.set (&qfields::noise, self->noise1);
				// else if(self.ad_bosswave == 2) self.noise = self.noise2;
				break;
			case 2:
				self.set (&qfields::noise, self->noise2);
				// else if(self.ad_bosswave == 3) self.noise = self.noise3;
				break;
			case 3:
				self.set (&qfields::noise, self->noise3);
				// else if(self.ad_bosswave == 4) self.noise = self.noise4;
				break;
			case 4:
				self.set (&qfields::noise, self->noise4);
				break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::ad_trigger_strs (self->noise, G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		// ad_xxchthon_WaveSetupHP();
		qc::ad_xxchthon_WaveSetupHP (self);
		// self.style = ad_CHTHON_PHASE3; // Frenzy mode
		self.set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bossxxchthon.qc:130
void ad_xxchthon_WaveTrigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_WaveTrigger);
	// ad_T_Damage (self, self, self, (self.health-self.ad_bosswavetrig)+1, ad_NOARMOR);
	qc::ad_T_Damage (G->self, G->self, G->self, (E (G->self)->health - E (G->self)->ad_bosswavetrig) + 1.0f, G->VR_ATT_DAGGER_);
	// dprint("\b[BOSS]\b Force Wave HP ("); dprint(ftos(self.health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	// dprint(")\n");
	game::dprint (qstr::force_wave_hp, E (G->self)->health, qstr::trig, E (G->self)->ad_bosswavetrig, qstr::nl);
	// };
}

// ad/ad_mon_bossxxchthon.qc:144
void ad_xxchthon_idleframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_idleframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 30) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 30.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_xxchthon_idleframe;
	game::self ().set (&qfields::think, G->ad_xxchthon_idleframe);
	// self.frame = $walk1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 17.0f + E (G->self)->ad_walkframe);
	// if (ad_xxchthon_WaveCheck() == ad_TRUE) self.ad_th_jump();
	F (OFS_RETURN) = qc::ad_xxchthon_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_jump);
		// else if (ad_xxchthon_FindTarget()) self.ad_th_missile();
	}
	else
	{
		t0 = qc::ad_xxchthon_FindTarget (game::self ()) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_missile);
		}
		// if (random() < 0.1) {
	}
	t0 = qbi::random () < 0.100000001f;
	if (QI (t0))
	{
		// self.ad_sight_nofront = ad_TRUE;
		game::self ().set (&qfields::ad_sight_nofront, G->TRUE_);
		// self.ideal_yaw = ad_anglemod(self.angles_y + 45 + (random()*90));
		t0 = E (G->self)->angles.y + 45.0f;
		t1 = QI (qbi::random () * 90.0f);
		F (OFS_RETURN) = qc::ad_anglemod (t0 + QF (t1));
		game::self ().set (&qfields::ideal_yaw, F (OFS_RETURN));
		// ChangeYaw ();
		bi::ChangeYaw ();
	}
	// };
}

// ad/ad_mon_bossxxchthon.qc:176
void ad_xxchthon_idle ()
{
	const FnFrame frame (fnum::ad_xxchthon_idle);
	// void() ad_xxchthon_idle ={ self.ad_walkframe = 0; ad_xxchthon_idleframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_xxchthon_idleframe ();
}

// ad/ad_mon_bossxxchthon.qc:182
void ad_xxchthon_missile (Ent self, glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_missile);
	float ad_projlen;
	int t1;
	glm::vec3 ad_offang, ad_org, ad_vec, ad_dir, ad_mdest, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "chthon/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::chthon_attack1_wav, 1.0f, G->TRUE_);
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// self.ad_attack_speed = self.pos1_x + (ad_skill*self.pos1_y);
	t1 = QI (self->pos1.x + (G->ad_skill * self->pos1.y));
	self.set (&qfields::ad_attack_speed, QF (t1));
	// if (ad_skill > ad_SKILL_HARD) {
	if (G->ad_skill > G->VR_ATT_DAGGER_)
	{
		// ad_projlen = vlen(self.enemy.origin - ad_org) / self.ad_attack_speed;
		ad_projlen = qbi::vlen (E (self->enemy)->origin - ad_org) / self->ad_attack_speed;
		// ad_vec = self.enemy.velocity;
		ad_vec = E (self->enemy)->velocity;
		// ad_vec_z = 0;
		ad_vec.z = 0.0f;
		// ad_mdest = self.enemy.origin + ad_projlen * ad_vec;
		ad_mdest = E (self->enemy)->origin + (ad_projlen * ad_vec);
		// else ad_mdest = self.enemy.origin;
	}
	else
	{
		ad_mdest = E (self->enemy)->origin;
		// ad_dir = normalize (ad_mdest - ad_org);
	}
	ad_dir = qbi::normalize (ad_mdest - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_CHTHON, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_CHTHON, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossxxchthon.qc:215
void ad_xxchthon_attackframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_attackframe);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 7) ad_xxchthon_missile('100 100 200');
			break;
		case 7:
			qc::ad_xxchthon_missile (game::self (), glm::vec3 (100.0f, 100.0f, 200.0f));
			// else if (self.ad_walkframe == 18) ad_xxchthon_missile('100 -100 200');
			break;
		case 18:
			qc::ad_xxchthon_missile (game::self (), glm::vec3 (100.0f, -100.0f, 200.0f));
			break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 22) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 22.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_xxchthon_attackframe;
	game::self ().set (&qfields::think, G->ad_xxchthon_attackframe);
	// self.ad_sight_nofront = ad_FALSE;
	game::self ().set (&qfields::ad_sight_nofront, 0.0f);
	// self.frame = $attack1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 57.0f + E (G->self)->ad_walkframe);
	// if (ad_xxchthon_WaveCheck() == ad_TRUE) self.ad_th_jump();
	F (OFS_RETURN) = qc::ad_xxchthon_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_jump);
		// };
		return;
	}
	// if (self.enemy.health < 1) self.enemy = world;
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	else if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E (E (G->self)->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	// if (!self.enemy) self.ad_th_stand();
	if (!E (G->self)->enemy)
	{
		QCALLD (E (G->self)->ad_th_stand);
		// };
		return;
	}
	// else ad_ai_face();
	qc::ad_ai_face (game::self ());
	// };
}

// ad/ad_mon_bossxxchthon.qc:254
void ad_xxchthon_attack ()
{
	const FnFrame frame (fnum::ad_xxchthon_attack);
	// void() ad_xxchthon_attack ={ self.ad_walkframe = 0; ad_xxchthon_attackframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_xxchthon_attackframe ();
}

// ad/ad_mon_bossxxchthon.qc:260
void ad_xxchthon_shakeattack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_shakeattack);
	glm::vec3 ad_org, ad_ang, ad_dir, ad_avel, v0;
	// self.ad_attack_speed = self.ad_pos3_x;
	self.set (&qfields::ad_attack_speed, self->ad_pos3.x);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.dest2);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->dest2);
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_ang_y = rint(random()*360);
	ad_ang.y = qbi::rint (qbi::random () * 360.0f);
	// makevectors(ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = v_forward * self.ad_attack_speed;
	ad_dir = G->v_forward * self->ad_attack_speed;
	// ad_dir_z = self.ad_pos3_y;
	ad_dir.z = self->ad_pos3.y;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_CHTHON2);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_CHTHON2);
	// };
}

// ad/ad_mon_bossxxchthon.qc:285
void ad_xxchthon_shakeframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_shakeframe);
	float t0;
	// if (random() < 0.75) ad_xxchthon_shakeattack();
	t0 = qbi::random () < 0.75f;
	if (QI (t0))
	{
		qc::ad_xxchthon_shakeattack (self);
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_xxchthon_shakeframe;
	self.set (&qfields::think, G->ad_xxchthon_shakeframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) {
	if (self->ad_walkframe > 9.0f)
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// self.ad_inpain = self.ad_inpain + 1;
		self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
		// if (self.count > 1) {
		if (self->count > 1.0f)
		{
			// ad_Resist_ChangeType(self, ad_FALSE);
			qc::ad_Resist_ChangeType (self, G->cVR_OffHand);
			// self.style = ad_CHTHON_PHASE2;
			self.set (&qfields::style, G->VR_ATT_DAGGER_);
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// if (self.ad_inpain == 0) self.frame = $shocka1 + self.ad_walkframe;
	}
	if (self->ad_inpain == 0.0f)
	{
		self.set (&qfields::frame, 80.0f + self->ad_walkframe);
		// };
		return;
	}
	// else self.frame = $shockc1 + self.ad_walkframe;
	self.set (&qfields::frame, 96.0f + self->ad_walkframe);
	// };
}

// ad/ad_mon_bossxxchthon.qc:316
void ad_xxchthon_shake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_shake);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->ad_sight_sound, 1.0f, G->TRUE_);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType (self, G->TRUE_);
	// self.ad_walkframe = self.count = self.ad_inpain = 0;
	self.set (&qfields::ad_inpain, 0.0f);
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_xxchthon_shakeframe();
	qc::ad_xxchthon_shakeframe (self);
	// };
}

// ad/ad_mon_bossxxchthon.qc:328
void ad_xxchthon_pain (Ent ad_inflictor, Ent, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_pain);
	float t0, t1;
	// if (ad_xxchthon_WaveCheck() == ad_TRUE) {self.ad_th_jump(); return;}
	F (OFS_RETURN) = qc::ad_xxchthon_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_jump);
		return;
	}
	// self.ad_pain_finished = time + 2 + random()*2;
	t0 = G->time + 2.0f;
	t1 = qbi::random () * 2.0f;
	t0 = t0 + t1;
	game::self ().set (&qfields::ad_pain_finished, t0);
	// ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 200.0f, 50.0f, 150.0f);
	// if (ad_damage > 30) ad_SpawnProjectileSmoke(ad_inflictor.origin, 200, 50, 250);
	if (ad_damage > 30.0f)
	{
		qc::ad_SpawnProjectileSmoke (E (ad_inflictor)->origin, 200.0f, 50.0f, 250.0f);
	}
	// if (random() < 0.2 && ad_damage > 30)
	t0 = qbi::random () < 0.200000003f;
	if (t0 && (ad_damage > 30.0f))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_bossxxchthon.qc:345
void ad_xxchthon_lavasplash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_lavasplash);
	// sound (self, ad_CHAN_BODY, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::chthon_lavasplash_wav, 1.0f, G->TRUE_);
	// if (ad_ext_dppart) {
	if (G->ad_ext_dppart != 0.0f)
	{
		// if (self.spawnflags & ad_MON_CHTHON_GREEN)
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// pointparticles(particleeffectnum("TE_SLIMESPLASH"), self.origin, '0 0 0', 1);
			bi::particleeffectnum (qstr::te_slimesplash);
			bi::pointparticles (F (OFS_RETURN), self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			// else
			return;
		}
		// pointparticles(particleeffectnum("TE_LAVASPLASH"), self.origin, '0 0 0', 1);
		bi::particleeffectnum (qstr::te_lavasplash);
		bi::pointparticles (F (OFS_RETURN), self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		// };
		return;
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// };
}

// ad/ad_mon_bossxxchthon.qc:366
void ad_xxchthon_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_explode);
	int t0;
	// ad_entity_hide(self);
	qc::ad_entity_hide (self);
	// self.max_health = ad_MON_GIBEXPLOSION;
	self.set (&qfields::max_health, G->CONTENT_SLIME_);
	// ad_ThrowGib(11, 15 + rint(random()*10)); // lava explosions
	t0 = QI (15.0f + qbi::rint (qbi::random () * 10.0f));
	qc::ad_ThrowGib (self, 11.0f, QF (t0));
	// };
}

// ad/ad_mon_bossxxchthon.qc:377
void ad_xxchthon_explosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_explosion);
	float t1;
	int t0;
	glm::vec3 v0;
	// self.oldorigin = self.origin + ad_vecrand(0,100,ad_TRUE);
	v0 = self->origin;
	v0 = v0 + qc::ad_vecrand (0.0f, 100.0f, G->TRUE_);
	self.set (&qfields::oldorigin, v0);
	// self.oldorigin_z = self.origin_z + 50 + random()*100;
	t0 = QI (self->origin.z + 50.0f);
	t1 = qbi::random () * 100.0f;
	t0 = QI (QF (t0) + t1);
	QSETF (self, fld::oldorigin_z, 602569, QF (t0));
	// ad_SpawnProjectileSmoke(self.oldorigin, 100, 400, 100);
	qc::ad_SpawnProjectileSmoke (self->oldorigin, 100.0f, 400.0f, 100.0f);
	// if (random() < 0.5) self.lip = ad_EXPLODE_MED;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		self.set (&qfields::lip, G->VR_ATT_DAGGER_);
		// else self.lip = ad_EXPLODE_BIG;
	}
	else
	{
		self.set (&qfields::lip, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_SpawnExplosion(self.lip, self.oldorigin, "");
	}
	qc::ad_SpawnExplosion (self->lip, self->oldorigin, qstr::empty);
	// ad_ThrowGib(11, 1);
	qc::ad_ThrowGib (self, 11.0f, 1.0f);
	// };
}

// ad/ad_mon_bossxxchthon.qc:391
void ad_xxchthon_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death1);
	// void() ad_xxchthon_death1 = [$death1, ad_xxchthon_death2] {};
	game::self ().state (48.0f, G->ad_xxchthon_death2);
}

// ad/ad_mon_bossxxchthon.qc:392
void ad_xxchthon_death2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death2);
	// void() ad_xxchthon_death2 = [$death2, ad_xxchthon_death3] {ad_xxchthon_explosion();};
	self.state (49.0f, G->ad_xxchthon_death3);
	qc::ad_xxchthon_explosion (self);
}

// ad/ad_mon_bossxxchthon.qc:393
void ad_xxchthon_death3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death3);
	// void() ad_xxchthon_death3 = [$death3, ad_xxchthon_death4] {ad_xxchthon_explosion();};
	self.state (50.0f, G->ad_xxchthon_death4);
	qc::ad_xxchthon_explosion (self);
}

// ad/ad_mon_bossxxchthon.qc:394
void ad_xxchthon_death4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death4);
	// void() ad_xxchthon_death4 = [$death4, ad_xxchthon_death5] {ad_xxchthon_explosion();};
	self.state (51.0f, G->ad_xxchthon_death5);
	qc::ad_xxchthon_explosion (self);
}

// ad/ad_mon_bossxxchthon.qc:395
void ad_xxchthon_death5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death5);
	// void() ad_xxchthon_death5 = [$death5, ad_xxchthon_death6] {ad_xxchthon_explosion();};
	self.state (52.0f, G->ad_xxchthon_death6);
	qc::ad_xxchthon_explosion (self);
}

// ad/ad_mon_bossxxchthon.qc:396
void ad_xxchthon_death6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death6);
	// void() ad_xxchthon_death6 = [$death6, ad_xxchthon_death7] {ad_xxchthon_explosion();};
	self.state (53.0f, G->ad_xxchthon_death7);
	qc::ad_xxchthon_explosion (self);
}

// ad/ad_mon_bossxxchthon.qc:397
void ad_xxchthon_death7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death7);
	// void() ad_xxchthon_death7 = [$death7, ad_xxchthon_death8] {ad_xxchthon_explosion();};
	self.state (54.0f, G->ad_xxchthon_death8);
	qc::ad_xxchthon_explosion (self);
}

// ad/ad_mon_bossxxchthon.qc:398
void ad_xxchthon_death8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death8);
	// void() ad_xxchthon_death8 = [$death8, ad_xxchthon_death9] {ad_xxchthon_explosion();};
	self.state (55.0f, G->ad_xxchthon_death9);
	qc::ad_xxchthon_explosion (self);
}

// ad/ad_mon_bossxxchthon.qc:399
void ad_xxchthon_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_death9);
	// void() ad_xxchthon_death9 = [$death9, ad_xxchthon_explode] {ad_xxchthon_lavasplash();};
	self.state (56.0f, G->ad_xxchthon_explode);
	qc::ad_xxchthon_lavasplash (self);
}

// ad/ad_mon_bossxxchthon.qc:403
void ad_xxchthon_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_die);
	// self.style = ad_CHTHON_PHASE4;  // Game Over for Chthon!
	self.set (&qfields::style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.deadflag = ad_DEAD_DEAD;  // the rock finally crashed
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;    // Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// self.solid = ad_SOLID_NOT;   // no longer need to block
	self.set (&qfields::solid, 0.0f);
	// self.max_health = ad_MON_GIBEXPLOSION;
	self.set (&qfields::max_health, G->CONTENT_SLIME_);
	// sound (self, ad_CHAN_VOICE, "chthon/death1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::chthon_death1_wav, 1.0f, G->TRUE_);
	// ad_xxchthon_death1 ();
	qc::ad_xxchthon_death1 ();
	// };
}

// ad/ad_mon_bossxxchthon.qc:417
void ad_xxchthon_rise1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise1);
	// void() ad_xxchthon_rise1 =[ $rise1, ad_xxchthon_rise2 ] {ad_xxchthon_lavasplash();};
	self.state (0.0f, G->ad_xxchthon_rise2);
	qc::ad_xxchthon_lavasplash (self);
}

// ad/ad_mon_bossxxchthon.qc:418
void ad_xxchthon_rise2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise2);
	// void() ad_xxchthon_rise2 =[ $rise2, ad_xxchthon_rise3 ] {
	self.state (1.0f, G->ad_xxchthon_rise3);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (602645, 5, qct::sound);
}

// ad/ad_mon_bossxxchthon.qc:420
void ad_xxchthon_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise3);
	// void() ad_xxchthon_rise3 =[ $rise3, ad_xxchthon_rise4 ] {};
	game::self ().state (2.0f, G->ad_xxchthon_rise4);
}

// ad/ad_mon_bossxxchthon.qc:421
void ad_xxchthon_rise4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise4);
	// void() ad_xxchthon_rise4 =[ $rise4, ad_xxchthon_rise5 ] {ad_ai_face();};
	self.state (3.0f, G->ad_xxchthon_rise5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossxxchthon.qc:422
void ad_xxchthon_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise5);
	// void() ad_xxchthon_rise5 =[ $rise5, ad_xxchthon_rise6 ] {};
	game::self ().state (4.0f, G->ad_xxchthon_rise6);
}

// ad/ad_mon_bossxxchthon.qc:423
void ad_xxchthon_rise6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise6);
	// void() ad_xxchthon_rise6 =[ $rise6, ad_xxchthon_rise7 ] {ad_ai_face();};
	self.state (5.0f, G->ad_xxchthon_rise7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossxxchthon.qc:424
void ad_xxchthon_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise7);
	// void() ad_xxchthon_rise7 =[ $rise7, ad_xxchthon_rise8 ] {};
	game::self ().state (6.0f, G->ad_xxchthon_rise8);
}

// ad/ad_mon_bossxxchthon.qc:425
void ad_xxchthon_rise8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise8);
	// void() ad_xxchthon_rise8 =[ $rise8, ad_xxchthon_rise9 ] {ad_ai_face();};
	self.state (7.0f, G->ad_xxchthon_rise9);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossxxchthon.qc:426
void ad_xxchthon_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise9);
	// void() ad_xxchthon_rise9 =[ $rise9, ad_xxchthon_rise10 ] {};
	game::self ().state (8.0f, G->ad_xxchthon_rise10);
}

// ad/ad_mon_bossxxchthon.qc:427
void ad_xxchthon_rise10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise10);
	// void() ad_xxchthon_rise10 =[ $rise10, ad_xxchthon_rise11 ] {ad_ai_face();};
	self.state (9.0f, G->ad_xxchthon_rise11);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossxxchthon.qc:428
void ad_xxchthon_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise11);
	// void() ad_xxchthon_rise11 =[ $rise11, ad_xxchthon_rise12 ] {};
	game::self ().state (10.0f, G->ad_xxchthon_rise12);
}

// ad/ad_mon_bossxxchthon.qc:429
void ad_xxchthon_rise12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise12);
	// void() ad_xxchthon_rise12 =[ $rise12, ad_xxchthon_rise13 ] {ad_ai_face();};
	self.state (11.0f, G->ad_xxchthon_rise13);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossxxchthon.qc:430
void ad_xxchthon_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise13);
	// void() ad_xxchthon_rise13 =[ $rise13, ad_xxchthon_rise14 ] {};
	game::self ().state (12.0f, G->ad_xxchthon_rise14);
}

// ad/ad_mon_bossxxchthon.qc:431
void ad_xxchthon_rise14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise14);
	// void() ad_xxchthon_rise14 =[ $rise14, ad_xxchthon_rise15 ] {ad_ai_face();};
	self.state (13.0f, G->ad_xxchthon_rise15);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossxxchthon.qc:432
void ad_xxchthon_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise15);
	// void() ad_xxchthon_rise15 =[ $rise15, ad_xxchthon_rise16 ] {};
	game::self ().state (14.0f, G->ad_xxchthon_rise16);
}

// ad/ad_mon_bossxxchthon.qc:433
void ad_xxchthon_rise16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise16);
	// void() ad_xxchthon_rise16 =[ $rise16, ad_xxchthon_rise17 ] {ad_ai_face();};
	self.state (15.0f, G->ad_xxchthon_rise17);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossxxchthon.qc:434
void ad_xxchthon_rise17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_rise17);
	// void() ad_xxchthon_rise17 =[ $rise17, ad_xxchthon_attack ] {
	self.state (16.0f, G->ad_xxchthon_attack);
	// if (self.ad_bosswaveuse > 0) self.use = ad_xxchthon_WaveTrigger;
	if (self->ad_bosswaveuse > 0.0f)
	{
		self.set (&qfields::use, G->ad_xxchthon_WaveTrigger);
	}
	// self.style = ad_CHTHON_PHASE2;  // Start fighting
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_bossxxchthon.qc:445
void ad_xxchthon_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_xxchthon_awake);
	int t0;
	// self.use = ad_SUB_Null;   // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_CHTHON_PHASE1;  // Rising from Lava
	self.set (&qfields::style, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.frame = 0; self.skin = self.ad_exactskin;
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::skin, self->ad_exactskin);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.takedamage = ad_DAMAGE_NO; // Still immune to damage
	self.set (&qfields::takedamage, 0.0f);
	// self.yaw_speed = 20;   // Average Speed
	self.set (&qfields::yaw_speed, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	self.set (&qfields::ad_noinfighting, G->TRUE_);
	// if (self.ad_delaymonstercount) {
	if (self->ad_delaymonstercount != 0.0f)
	{
		// self.ad_nomonstercount = self.ad_delaymonstercount = 0;
		self.set (&qfields::ad_delaymonstercount, 0.0f);
		self.set (&qfields::ad_nomonstercount, 0.0f);
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_update_hud_totals(ad_HUD_MONSTERS);
		qc::ad_update_hud_totals (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_Resist_CheckRange(self);  // Double check values
	qc::ad_Resist_CheckRange (self);
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save (self);
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 5;
	if (self->ad_bosswave < 1.0f)
	{
		self.set (&qfields::ad_bosswavetotal, 5.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		self.set (&qfields::ad_bosswavetotal, self->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	self.set (&qfields::ad_bosswave, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (self->ad_bosswaveqty < 1.0f)
	{
		self.set (&qfields::ad_bosswaveqty, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI (self->ad_bosswavetotal * self->ad_bosswaveqty);
	self.set (&qfields::max_health, QF (t0));
	// ad_xxchthon_WaveSetupHP();
	qc::ad_xxchthon_WaveSetupHP (self);
	// self.ad_th_stand = ad_xxchthon_idle;
	self.set (&qfields::ad_th_stand, G->ad_xxchthon_idle);
	// self.ad_th_walk = ad_xxchthon_idle;
	self.set (&qfields::ad_th_walk, G->ad_xxchthon_idle);
	// self.ad_th_run = ad_xxchthon_idle;
	self.set (&qfields::ad_th_run, G->ad_xxchthon_idle);
	// self.ad_th_missile = ad_xxchthon_attack;
	self.set (&qfields::ad_th_missile, G->ad_xxchthon_attack);
	// self.ad_th_jump = ad_xxchthon_shake;
	self.set (&qfields::ad_th_jump, G->ad_xxchthon_shake);
	// self.ad_th_pain = ad_xxchthon_pain;
	self.set (&qfields::ad_th_pain, G->ad_xxchthon_pain);
	// self.ad_th_die = ad_xxchthon_die;
	self.set (&qfields::ad_th_die, G->ad_xxchthon_die);
	// self.ad_pain_finished = time + 3;  // Make pain go away
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// self.ad_gibhealth = -1000;    // Special death sequence
	self.set (&qfields::ad_gibhealth, -1000.0f);
	// self.enemy = ad_activator;
	self.set (&qfields::enemy, G->ad_activator);
	// if (ad_ext_dppart) self.ad_traileffectnum = particleeffectnum(self.ad_dpp_name);
	if (G->ad_ext_dppart != 0.0f)
	{
		self.set (&qfields::ad_traileffectnum, bi::particleeffectnum (self->ad_dpp_name));
	}
	// ad_xxchthon_rise1 ();
	qc::ad_xxchthon_rise1 (self);
	// };
}

// ad/ad_mon_bossxxchthon.qc:510
void ad_monster_chthon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_chthon);
	float t0;
	int t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bosschthon.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_bosschthon_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model(ad_MODEL_PROJ_CHTHON1);
	bi::precache_model (Str (G->ad_MODEL_PROJ_CHTHON1));
	// self.ad_gib1mdl = ad_MODEL_PROJ_CHTHON1;
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_CHTHON1));
	// self.ad_gib1frame = 9;
	self.set (&qfields::ad_gib1frame, 9.0f);
	// if (self.spawnflags & ad_MON_CHTHON_GREEN) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.skin = self.ad_gib1skin = 2;
		self.set (&qfields::ad_gib1skin, 2.0f);
		self.set (&qfields::skin, 2.0f);
		// precache_model (ad_MODEL_PROJ_SLIME);
		bi::precache_model (Str (G->ad_MODEL_PROJ_SLIME));
		// self.ad_dpp_name = "TR_BOSSCHTHONGRN";
		self.set (&qfields::ad_dpp_name, qstr::tr_bosschthongrn);
		// self.ad_gibtype = ad_GIBTYPE_POISON;
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_poisonous = ad_TRUE;
		self.set (&qfields::ad_poisonous, G->TRUE_);
		// else {
		// if (self.spawnflags & ad_MON_CHTHON_RED) {
	}
	else
	{
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.skin = self.ad_gib1skin = 1;
			self.set (&qfields::ad_gib1skin, 1.0f);
			self.set (&qfields::skin, 1.0f);
		}
		// precache_model (ad_MODEL_PROJ_LAVA);
		bi::precache_model (Str (G->ad_MODEL_PROJ_LAVA));
		// self.ad_dpp_name = "TR_BOSSCHTHON";
		self.set (&qfields::ad_dpp_name, qstr::tr_bosschthon);
		// self.ad_poisonous = ad_FALSE;
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_idle_sound = "chthon/idle1.wav";
	}
	self.set (&qfields::ad_idle_sound, qstr::chthon_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("chthon/attack1.wav");
	bi::precache_sound (qstr::chthon_attack1_wav);
	// precache_sound ("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound ("chthon/bounce.wav");
	bi::precache_sound (qstr::chthon_bounce_wav);
	// self.ad_pain_sound = "chthon/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::chthon_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("chthon/death1.wav");
	bi::precache_sound (qstr::chthon_death1_wav);
	// self.ad_sight_sound = "chthon/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::chthon_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound ("chthon/lavasplash.wav");
	bi::precache_sound (qstr::chthon_lavasplash_wav);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-80 -80 -24'; // has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3 (-80.0f, -80.0f, -24.0f));
	// self.ad_bbmaxs = '80 80 256';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (80.0f, 80.0f, 256.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.health = self.max_health = ad_MEGADEATH;
	self.set (&qfields::max_health, G->ad_MEGADEATH);
	self.set (&qfields::health, G->ad_MEGADEATH);
	// self.ad_pain_finished = ad_LARGE_TIMER;
	self.set (&qfields::ad_pain_finished, G->ad_LARGE_TIMER);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_deathstring = " was blown apart by Chthon\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_apart_by_chthon_nl);
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// self.frame = 0; self.ad_exactskin = self.skin;
	self.set (&qfields::frame, 0.0f);
	t1 = QCPP_ADDRESS (self, fld::ad_exactskin, 602892);
	QCPP_STOREP (t1, QI (self->skin));
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// self.ad_pain_flinch = 400;   // Shambler level
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_sight_nofront = ad_TRUE;  // 360 degree wakeup
	self.set (&qfields::ad_sight_nofront, G->TRUE_);
	// self.deadflag = ad_DEAD_NO;     // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '250 50 0';
	t0 = qc::ad_CheckZeroVector (self->pos1) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::pos1, glm::vec3 (250.0f, 50.0f, 0.0f));
	}
	// if (ad_CheckZeroVector(self.pos2)) self.pos2 = ad_DAMAGE_RLPLAYER;
	t0 = qc::ad_CheckZeroVector (self->pos2) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::pos2, G->ad_DAMAGE_RLPLAYER);
	}
	// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '300 500 40';
	t0 = qc::ad_CheckZeroVector (self->ad_pos3) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_pos3, glm::vec3 (300.0f, 500.0f, 40.0f));
	}
	// if (ad_CheckZeroVector(self.dest2)) self.dest2 = '0 0 96';
	t0 = qc::ad_CheckZeroVector (self->dest2) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 96.0f));
	}
	// self.ad_classtype = ad_CT_MONXXCHTHON;
	self.set (&qfields::ad_classtype, G->ad_CT_MONXXCHTHON);
	// self.ad_classgroup = ad_CG_BOSS;
	self.set (&qfields::ad_classgroup, G->ad_CG_BOSS);
	// self.style = 0;
	self.set (&qfields::style, 0.0f);
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[CHTHON]\b Missing trigger name!\n");
		bi::dprint (qstr::missing_trigger_name_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// if (self.ad_nomonstercount > 0 || self.ad_delaymonstercount > 0) {
	t0 = self->ad_nomonstercount > 0.0f;
	if (!QI (t0))
	{
		t1 = QI (self->ad_delaymonstercount > 0.0f);
	}
	if (t0 || QF (t1))
	{
		// if (world.ad_no_moncountdevmsg <= 0) {
		if (E (G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			// dprint("\b[CHTHON]\b ("); dprint(self.targetname);
			// dprint(") - no monster count\n");
			game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->targetname, qstr::no_monster_count_nl);
		}
		// else total_monsters = total_monsters + 1;
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_monster_devmarker(self);
	}
	qc::ad_monster_devmarker (self);
	// self.use = ad_xxchthon_awake;
	self.set (&qfields::use, G->ad_xxchthon_awake);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_xxchthon_FindTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_xxchthon_FindTarget (game::self ());
}
void ad_xxchthon_WaveSetupHP ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_WaveSetupHP (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_WaveCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_xxchthon_WaveCheck ();
}
void ad_xxchthon_WaveTrigger ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_WaveTrigger ();
	QCPP_DONEG ();
}
void ad_xxchthon_idleframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_idleframe ();
	QCPP_DONEG ();
}
void ad_xxchthon_idle ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_idle ();
	QCPP_DONEG ();
}
void ad_xxchthon_missile ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_missile (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_xxchthon_attackframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_attackframe ();
	QCPP_DONEG ();
}
void ad_xxchthon_attack ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_attack ();
	QCPP_DONEG ();
}
void ad_xxchthon_shakeattack ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_shakeattack (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_shakeframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_shakeframe (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_shake ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_shake (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_xxchthon_lavasplash ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_lavasplash (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_explode (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_explosion ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_explosion (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death1 ();
	QCPP_DONEG ();
}
void ad_xxchthon_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death2 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death3 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death4 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death5 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death6 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death7 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death8 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_death9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_death9 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_die (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise1 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise2 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise3 ();
	QCPP_DONEG ();
}
void ad_xxchthon_rise4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise4 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise5 ();
	QCPP_DONEG ();
}
void ad_xxchthon_rise6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise6 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise7 ();
	QCPP_DONEG ();
}
void ad_xxchthon_rise8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise8 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise9 ();
	QCPP_DONEG ();
}
void ad_xxchthon_rise10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise10 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise11 ();
	QCPP_DONEG ();
}
void ad_xxchthon_rise12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise12 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise13 ();
	QCPP_DONEG ();
}
void ad_xxchthon_rise14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise14 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise15 ();
	QCPP_DONEG ();
}
void ad_xxchthon_rise16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise16 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_rise17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_rise17 (game::self ());
	QCPP_DONEG ();
}
void ad_xxchthon_awake ()
{
	float* const qg = qcvm->globals;
	qc::ad_xxchthon_awake (game::self ());
	QCPP_DONEG ();
}
void ad_monster_chthon ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_chthon (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
