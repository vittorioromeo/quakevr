// ad_mon_gaunt.cpp -- the game code of QuakeC's ad/ad_mon_gaunt.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_gaunt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_gaunt.h"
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
constexpr int ad_gauntwings = 15643;
constexpr int ad_gaunt_create_attachment = 15644;
constexpr int ad_gaunt_finish_attachment = 15645;
constexpr int ad_gaunt_remove_attachment = 15646;
constexpr int ad_gaunt_update_attachment = 15647;
constexpr int ad_gaunt_idle1 = 15648;
constexpr int ad_gaunt_idle2 = 15649;
constexpr int ad_gaunt_idle3 = 15650;
constexpr int ad_gaunt_idle4 = 15651;
constexpr int ad_gaunt_idle5 = 15652;
constexpr int ad_gaunt_idle6 = 15653;
constexpr int ad_gaunt_idle7 = 15654;
constexpr int ad_gaunt_idle8 = 15655;
constexpr int ad_gaunt_idle9 = 15656;
constexpr int ad_gaunt_idle10 = 15657;
constexpr int ad_gaunt_idle11 = 15658;
constexpr int ad_gaunt_idle12 = 15659;
constexpr int ad_gaunt_idle13 = 15660;
constexpr int ad_gaunt_idle14 = 15661;
constexpr int ad_gaunt_idle15 = 15662;
constexpr int ad_gaunt_idle16 = 15663;
constexpr int ad_gaunt_idle17 = 15664;
constexpr int ad_gaunt_idle18 = 15665;
constexpr int ad_gaunt_idle19 = 15666;
constexpr int ad_gaunt_idle20 = 15667;
constexpr int ad_gaunt_walk1 = 15668;
constexpr int ad_gaunt_walk2 = 15669;
constexpr int ad_gaunt_walk3 = 15670;
constexpr int ad_gaunt_walk4 = 15671;
constexpr int ad_gaunt_walk5 = 15672;
constexpr int ad_gaunt_walk6 = 15673;
constexpr int ad_gaunt_walk7 = 15674;
constexpr int ad_gaunt_walk8 = 15675;
constexpr int ad_gaunt_walk9 = 15676;
constexpr int ad_gaunt_walk10 = 15677;
constexpr int ad_gaunt_walk11 = 15678;
constexpr int ad_gaunt_walk12 = 15679;
constexpr int ad_gaunt_walk13 = 15680;
constexpr int ad_gaunt_walk14 = 15681;
constexpr int ad_gaunt_walk15 = 15682;
constexpr int ad_gaunt_walk16 = 15683;
constexpr int ad_gaunt_walk17 = 15684;
constexpr int ad_gaunt_walk18 = 15685;
constexpr int ad_gaunt_walk19 = 15686;
constexpr int ad_gaunt_walk20 = 15687;
constexpr int ad_gaunt_run1 = 15688;
constexpr int ad_gaunt_run2 = 15689;
constexpr int ad_gaunt_run3 = 15690;
constexpr int ad_gaunt_run4 = 15691;
constexpr int ad_gaunt_run5 = 15692;
constexpr int ad_gaunt_run6 = 15693;
constexpr int ad_gaunt_run7 = 15694;
constexpr int ad_gaunt_run8 = 15695;
constexpr int ad_gaunt_run9 = 15696;
constexpr int ad_gaunt_run10 = 15697;
constexpr int ad_gaunt_run11 = 15698;
constexpr int ad_gaunt_run12 = 15699;
constexpr int ad_gaunt_run13 = 15700;
constexpr int ad_gaunt_run14 = 15701;
constexpr int ad_gaunt_run15 = 15702;
constexpr int ad_gaunt_run16 = 15703;
constexpr int ad_gaunt_run17 = 15704;
constexpr int ad_gaunt_run18 = 15705;
constexpr int ad_gaunt_run19 = 15706;
constexpr int ad_gaunt_run20 = 15707;
constexpr int ad_gaunt_plasma = 15708;
constexpr int ad_gaunt_fire1 = 15709;
constexpr int ad_gaunt_fire2 = 15710;
constexpr int ad_gaunt_fire3 = 15711;
constexpr int ad_gaunt_fire4 = 15712;
constexpr int ad_gaunt_fire5 = 15713;
constexpr int ad_gaunt_fire6 = 15714;
constexpr int ad_gaunt_fire7 = 15715;
constexpr int ad_gaunt_fire8 = 15716;
constexpr int ad_gaunt_fire9 = 15717;
constexpr int ad_gaunt_fire10 = 15718;
constexpr int ad_gaunt_fire11 = 15719;
constexpr int ad_gaunt_fire12 = 15720;
constexpr int ad_gaunt_fire13 = 15721;
constexpr int ad_gaunt_fire14 = 15722;
constexpr int ad_gaunt_fire15 = 15723;
constexpr int ad_gaunt_fire16 = 15724;
constexpr int ad_gaunt_fire17 = 15725;
constexpr int ad_gaunt_fire18 = 15726;
constexpr int ad_gaunt_fire19 = 15727;
constexpr int ad_gaunt_fire20 = 15728;
constexpr int ad_gaunt_perch1 = 15729;
constexpr int ad_gaunt_perch2 = 15730;
constexpr int ad_gaunt_perch3 = 15731;
constexpr int ad_gaunt_perch4 = 15732;
constexpr int ad_gaunt_perch5 = 15733;
constexpr int ad_gaunt_perch6 = 15734;
constexpr int ad_gaunt_perch7 = 15735;
constexpr int ad_gaunt_perch8 = 15736;
constexpr int ad_gaunt_perch9 = 15737;
constexpr int ad_gaunt_perch10 = 15738;
constexpr int ad_gaunt_perch11 = 15739;
constexpr int ad_gaunt_perch12 = 15740;
constexpr int ad_gaunt_perch13 = 15741;
constexpr int ad_gaunt_perch14 = 15742;
constexpr int ad_gaunt_perch15 = 15743;
constexpr int ad_gaunt_perch16 = 15744;
constexpr int ad_gaunt_wakeup1 = 15745;
constexpr int ad_gaunt_wakeup2 = 15746;
constexpr int ad_gaunt_wakeup3 = 15747;
constexpr int ad_gaunt_wakeup4 = 15748;
constexpr int ad_gaunt_wakeup5 = 15749;
constexpr int ad_gaunt_wakeup6 = 15750;
constexpr int ad_gaunt_wakeup7 = 15751;
constexpr int ad_gaunt_wakeup8 = 15752;
constexpr int ad_gaunt_wakeup = 15753;
constexpr int ad_gaunt_minwake = 15754;
constexpr int ad_gaunt_painA1 = 15755;
constexpr int ad_gaunt_painA2 = 15756;
constexpr int ad_gaunt_painA3 = 15757;
constexpr int ad_gaunt_painA4 = 15758;
constexpr int ad_gaunt_painA5 = 15759;
constexpr int ad_gaunt_painA6 = 15760;
constexpr int ad_gaunt_painB1 = 15761;
constexpr int ad_gaunt_painB2 = 15762;
constexpr int ad_gaunt_painB3 = 15763;
constexpr int ad_gaunt_painB4 = 15764;
constexpr int ad_gaunt_painB5 = 15765;
constexpr int ad_gaunt_pain = 15766;
constexpr int ad_gaunt_deathA1 = 15767;
constexpr int ad_gaunt_deathA2 = 15768;
constexpr int ad_gaunt_deathA3 = 15769;
constexpr int ad_gaunt_deathA4 = 15770;
constexpr int ad_gaunt_deathA5 = 15771;
constexpr int ad_gaunt_deathA6 = 15772;
constexpr int ad_gaunt_deathA7 = 15773;
constexpr int ad_gaunt_deathA8 = 15774;
constexpr int ad_gaunt_deathB1 = 15775;
constexpr int ad_gaunt_deathB2 = 15776;
constexpr int ad_gaunt_deathB3 = 15777;
constexpr int ad_gaunt_deathB4 = 15778;
constexpr int ad_gaunt_deathB5 = 15779;
constexpr int ad_gaunt_deathB6 = 15780;
constexpr int ad_gaunt_deathB7 = 15781;
constexpr int ad_gaunt_deathB8 = 15782;
constexpr int ad_gaunt_die = 15783;
constexpr int ad_monster_gaunt = 15784;
constexpr int ad_monster_judgeminion = 15785;
constexpr int ad_setup_gaunt = 15786;
constexpr int ad_minion_gaunt = 15787;
constexpr int ad_monster_polyp = 15788;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gaunt_death_wav {69198}; // "gaunt/death.wav"
constexpr game::StrImm gaunt_idle1_wav {69194}; // "gaunt/idle1.wav"
constexpr game::StrImm gaunt_idle2_wav {69196}; // "gaunt/idle2.wav"
constexpr game::StrImm gaunt_idle3_wav {69195}; // "gaunt/idle3.wav"
constexpr game::StrImm gaunt_pain_wav {69197}; // "gaunt/pain.wav"
constexpr game::StrImm gaunt_plasma_fire_wav {69190}; // "gaunt/plasma_fire.wav"
constexpr game::StrImm gaunt_plasma_start_wav {69189}; // "gaunt/plasma_start.wav"
constexpr game::StrImm gaunt_sight_wav {69199}; // "gaunt/sight.wav"
constexpr game::StrImm gaunt_wings1_wav {69188}; // "gaunt/wings1.wav"
constexpr game::StrImm monster_gaunt {57097}; // "monster_gaunt"
constexpr game::StrImm progs_h_gaunt_mdl {69192}; // "progs/h_gaunt.mdl"
constexpr game::StrImm progs_mon_gaunt_elec_mdl {69193}; // "progs/mon_gaunt_elec.mdl"
constexpr game::StrImm progs_mon_gaunt_mdl {69191}; // "progs/mon_gaunt.mdl"
constexpr game::StrImm was_blasted_by_a_gaunt_nl {69200}; // " was blasted by a Gaunt\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_gaunt.qc:50
void ad_gauntwings (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gauntwings);
	// { sound(self, ad_CHAN_ITEM, "gaunt/wings1.wav", 1, ad_ATTN_IDLE); };
	qc::sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::gaunt_wings1_wav, 1.0f, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_gaunt.qc:56
void ad_gaunt_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = self.ad_weaponglow;
		self->ad_attachment.set (&qfields::mdl, self->ad_weaponglow);
		// if (self.ad_poisonous) self.ad_attachment.skin = 1;
		if (self->ad_poisonous != 0.0f)
		{
			self->ad_attachment.set (&qfields::skin, 1.0f);
		}
		// };
	}
}

// ad/ad_mon_gaunt.qc:69
void ad_gaunt_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_gaunt.qc:78
void ad_gaunt_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_gaunt.qc:87
void ad_gaunt_update_attachment (Ent self, float ad_elecframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_update_attachment);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_gaunt_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_gaunt_create_attachment (self);
	}
	// if (ad_elecframe == 0) {
	if (ad_elecframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		self->ad_attachment.set (&qfields::state, G->TRUE_);
		// self.ad_pain_finished = time + 1.2;  //don't go into pain whilst firing
		self.set (&qfields::ad_pain_finished, G->time + 1.20000005f);
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// sound (self, ad_CHAN_WEAPON, "gaunt/plasma_start.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::gaunt_plasma_start_wav, 1.0f, G->TRUE_);
	}
	// ad_ai_face();     // Turn towards enemy
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// setorigin(self.ad_attachment, self.origin);
	bi::setorigin (self->ad_attachment, self->origin);
	// self.ad_attachment.angles = self.angles;
	self->ad_attachment.set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_elecframe;
	self->ad_attachment.set (&qfields::frame, ad_elecframe);
	// };
}

// ad/ad_mon_gaunt.qc:154
static void ad_gaunt_run1_act (Ent)
{
	QCPP_VM ();
	// void() ad_gaunt_run1 = [ $hover1, ad_gaunt_run2 ] {ad_monster_idle_sound();
	float t0, t1, t2;
	qc::ad_monster_idle_sound (game::self ());
	// ad_gaunt_finish_attachment();
	qc::ad_gaunt_finish_attachment (game::self ());
	// if (self.ad_meleeattack < time) {
	if (E (G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random ();
		t1 = t1 + qbi::random ();
		t2 = qbi::random () * 4.0f;
		t0 = t0 + (t1 + t2);
		game::self ().set (&qfields::ad_meleeattack, t0);
		// self.lefty = rint(1 - self.lefty);
		game::self ().set (&qfields::lefty, qbi::rint (1.0f - E (G->self)->lefty));
	}
	// ad_ai_run(8);
	qc::ad_ai_run (8.0f);
	// };
}

// ad/ad_mon_gaunt.qc:188
void ad_gaunt_plasma (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_plasma);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_gaunt_plasma, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_gaunt_plasma, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "gaunt/plasma_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::gaunt_plasma_fire_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// self.ad_attack_speed = ad_SPEED_GAUNTBOLT + (ad_skill * ad_SPEED_GAUNTSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONGAUNT, self.ad_attack_speed);
	qc::ad_launch_plasma (self, ad_org, ad_dir, G->ad_CT_MONGAUNT, self->ad_attack_speed);
	// };
}

// ad/ad_mon_gaunt.qc:214
static void ad_gaunt_fire10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_gaunt_fire10 = [ $attack10, ad_gaunt_fire11 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// if (ad_skill > ad_SKILL_NORMAL) ad_gaunt_plasma();
	if (G->ad_skill > G->TRUE_)
	{
		qc::ad_gaunt_plasma (self);
	}
	// ad_gaunt_finish_attachment();};
	qc::ad_gaunt_finish_attachment (self);
}

// ad/ad_mon_gaunt.qc:263
void ad_gaunt_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_wakeup);
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_GAUNT_PERCH);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_spawnstatue = ad_FALSE;  // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.ad_th_stand = ad_gaunt_idle1;
	self.set (&qfields::ad_th_stand, G->ad_gaunt_idle1);
	// self.ad_th_walk = ad_gaunt_walk1;
	self.set (&qfields::ad_th_walk, G->ad_gaunt_walk1);
	// self.ad_th_run = ad_gaunt_run1;
	self.set (&qfields::ad_th_run, G->ad_gaunt_run1);
	// self.ad_th_missile = ad_gaunt_fire1;
	self.set (&qfields::ad_th_missile, G->ad_gaunt_fire1);
	// self.flags = self.flags | ad_FL_FLY;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_pain_finished = time + 1.5;  // No pain
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// self.ad_attack_finished = 1.5 + random(); // No skill adjustment
	t0 = 1.5f + qbi::random ();
	self.set (&qfields::ad_attack_finished, t0);
	// ad_gaunt_wakeup1();
	game::playFrame (G->ad_gaunt_wakeup1, self);
	// };
}

// ad/ad_mon_gaunt.qc:291
static void ad_gaunt_minwake_act (Ent self)
{
	QCPP_VM ();
	// void() ad_gaunt_minwake =[ $hover1, ad_gaunt_run1 ] {
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	if (bi::pointcontents (self->origin) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed (G->self, G->self);
		// };
		return;
	}
	// ad_monster_sightsound();
	qc::ad_monster_sightsound (self);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget (self, G->TRUE_);
	// self.ad_th_stand = ad_gaunt_idle1;
	self.set (&qfields::ad_th_stand, G->ad_gaunt_idle1);
	// self.ad_th_walk = ad_gaunt_walk1;
	self.set (&qfields::ad_th_walk, G->ad_gaunt_walk1);
	// self.ad_th_run = ad_gaunt_run1;
	self.set (&qfields::ad_th_run, G->ad_gaunt_run1);
	// self.ad_th_missile = ad_gaunt_fire1;
	self.set (&qfields::ad_th_missile, G->ad_gaunt_fire1);
	// };
}

// ad/ad_mon_gaunt.qc:330
void ad_gaunt_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_pain);
	// if (self.spawnflags & ad_MON_GARGOYLE_PERCH) ad_gaunt_wakeup();
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_gaunt_wakeup (self);
		// };
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_attachment) ad_gaunt_finish_attachment();
	if (self->ad_attachment)
	{
		qc::ad_gaunt_finish_attachment (self);
	}
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// if (self.lip < 0.4) ad_gaunt_painB1(); // Long
			if (self->lip < 0.400000006f)
			{
				game::playFrame (G->ad_gaunt_painB1);
				// };
				return;
			}
			// else ad_gaunt_painA1();    // Short
			game::playFrame (G->ad_gaunt_painA1);
		}
		// };
	}
}

// ad/ad_mon_gaunt.qc:375
void ad_gaunt_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gaunt_die);
	float t0;
	glm::vec3 v0;
	// if (self.spawnflags & ad_MON_GAUNT_PERCH) self.ad_gibondeath = ad_TRUE;
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
	}
	// sound (self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// if (self.ad_attachment) {
	if (E (G->self)->ad_attachment)
	{
		// if (self.ad_attachment.state == ad_STATE_ON) {
		if (E (E (G->self)->ad_attachment)->state == G->TRUE_)
		{
			// self.ad_gibondeath = ad_TRUE;
			game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
			// if (self.ad_poisonous) self.lip = ad_PARTICLE_BURST_GREEN;
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				game::self ().set (&qfields::lip, G->VR_ATT_DAGGER_);
				// else self.lip = ad_PARTICLE_BURST_BLUE;
			}
			else
			{
				game::self ().set (&qfields::lip, G->FL_CLIENT_);
				// ad_particle_explode(self.origin-'0 0 16', 50+random()*50, 2, self.lip, ad_PARTICLE_BURST_UPWARD);
			}
			v0 = E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 16.0f);
			t0 = qbi::random () * 50.0f;
			qc::ad_particle_explode (game::self (), v0, 50.0f + t0, 2.0f, E (G->self)->lip, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// self.oldorigin = self.origin + v_forward*8;
			game::self ().set (&qfields::oldorigin, E (G->self)->origin + (G->v_forward * 8.0f));
			// if (self.ad_poisonous) self.lip = ad_EXPLODE_POISON_BIG;
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				game::self ().set (&qfields::lip, G->SVC_TEMPENTITY_);
				// else self.lip = ad_EXPLODE_PLASMA_BIG;
			}
			else
			{
				game::self ().set (&qfields::lip, G->IID_HORN_OF_CONJURING_);
				// ad_SpawnExplosion(self.lip, self.oldorigin, ad_SOUND_REXP3);
			}
			qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->oldorigin, Str (G->ad_SOUND_REXP3));
		}
		// ad_gaunt_remove_attachment();
		qc::ad_gaunt_remove_attachment (game::self ());
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// self.flags = ad_FL_MONSTER;    // reset all flag conditions
		game::self ().set (&qfields::flags, G->FL_MONSTER_);
		// self.movetype = ad_MOVETYPE_TOSS;   // Affected by gravity
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_x, 568959, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_y, 568964, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random ();
		QSETF (G->self, fld::velocity_z, 568969, 100.0f + t0);
		// if (random() < 0.5) ad_gaunt_deathA1();
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_gaunt_deathA1);
			// };
			return;
		}
		// else ad_gaunt_deathB1();
		game::playFrame (G->ad_gaunt_deathB1);
	}
	// };
}

// ad/ad_mon_gaunt.qc:423
void ad_monster_gaunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gaunt);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_gaunt.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_gaunt_mdl);
	// self.ad_headmdl = "progs/h_gaunt.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_gaunt_mdl);
	// self.ad_weaponglow = "progs/mon_gaunt_elec.mdl";
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_gaunt_elec_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_weaponglow);  // Lightning effect (2 colour)
	bi::precache_model (self->ad_weaponglow);
	// precache_model (ad_MODEL_PROJ_GAPLASMA); // Plasma spike/bolt
	bi::precache_model (Str (G->ad_MODEL_PROJ_GAPLASMA));
	// self.ad_idle_sound = "gaunt/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::gaunt_idle1_wav);
	// self.ad_idle_sound2 = "gaunt/idle3.wav";
	self.set (&qfields::ad_idle_sound2, qstr::gaunt_idle3_wav);
	// self.ad_idle_soundcom = "gaunt/idle2.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::gaunt_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound ("gaunt/wings1.wav");
	bi::precache_sound (qstr::gaunt_wings1_wav);
	// precache_sound ("gaunt/plasma_start.wav");
	bi::precache_sound (qstr::gaunt_plasma_start_wav);
	// precache_sound ("gaunt/plasma_fire.wav");
	bi::precache_sound (qstr::gaunt_plasma_fire_wav);
	// self.ad_pain_sound = "gaunt/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::gaunt_pain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "gaunt/death.wav";
	self.set (&qfields::ad_death_sound, qstr::gaunt_death_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// self.ad_sight_sound = "gaunt/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::gaunt_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GAPLASMAGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GAPLASMAGRN));
	}
	// if (self.ad_classtype != ad_CT_CACHEGAUNT) ad_setup_gaunt();
	if (self->ad_classtype != G->ad_CT_CACHEGAUNT)
	{
		qc::ad_setup_gaunt ();
	}
	// };
}

// ad/ad_mon_gaunt.qc:467
void ad_monster_judgeminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_judgeminion);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHEGAUNT;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHEGAUNT);
	// self.ad_poisonous = ad_TRUE; // Cache poison stuff (just in case)
	self.set (&qfields::ad_poisonous, G->TRUE_);
	// ad_monster_gaunt();
	qc::ad_monster_gaunt ();
	// };
}

// ad/ad_mon_gaunt.qc:475
void ad_setup_gaunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_gaunt);
	const Ent self = game::self ();
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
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
	// self.ad_gibhealth = -70;    // Need a powerful weapon to GIB
	self.set (&qfields::ad_gibhealth, -70.0f);
	// self.ad_gibbed = ad_FALSE;    // no falling apart
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 70;    // High pain threshold
	self.set (&qfields::ad_pain_flinch, 70.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_attack_offset = '8 0 -4';  // Plasma start location
	self.set (&qfields::ad_attack_offset, glm::vec3 (8.0f, 0.0f, -4.0f));
	// self.ad_deathstring = " was blasted by a Gaunt\n";
	self.set (&qfields::ad_deathstring, qstr::was_blasted_by_a_gaunt_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_GauntCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_GauntCheckAttack);
	// self.ad_th_pain = ad_gaunt_pain;
	self.set (&qfields::ad_th_pain, G->ad_gaunt_pain);
	// self.ad_th_die = ad_gaunt_die;
	self.set (&qfields::ad_th_die, G->ad_gaunt_die);
	// if (self.spawnflags & ad_MON_GAUNT_PERCH) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_gaunt_perch1;
		self.set (&qfields::ad_th_walk, G->ad_gaunt_perch1);
		self.set (&qfields::ad_th_stand, G->ad_gaunt_perch1);
		// self.ad_th_run = self.ad_th_missile = ad_gaunt_wakeup;
		self.set (&qfields::ad_th_missile, G->ad_gaunt_wakeup);
		self.set (&qfields::ad_th_run, G->ad_gaunt_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONGAUNT) {
	}
	else if (self->ad_classtype == G->ad_CT_MINIONGAUNT)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_gaunt_minwake;
		self.set (&qfields::ad_th_walk, G->ad_gaunt_minwake);
		self.set (&qfields::ad_th_stand, G->ad_gaunt_minwake);
		// self.ad_th_run = self.ad_th_missile = ad_gaunt_minwake;
		self.set (&qfields::ad_th_missile, G->ad_gaunt_minwake);
		self.set (&qfields::ad_th_run, G->ad_gaunt_minwake);
		// else {
		// self.ad_th_stand = ad_gaunt_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_gaunt_idle1);
		// self.ad_th_walk = ad_gaunt_walk1;
		self.set (&qfields::ad_th_walk, G->ad_gaunt_walk1);
		// self.ad_th_run = ad_gaunt_run1;
		self.set (&qfields::ad_th_run, G->ad_gaunt_run1);
		// self.ad_th_missile = ad_gaunt_fire1;
		self.set (&qfields::ad_th_missile, G->ad_gaunt_fire1);
		// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONGAUNT;
	}
	if (!QI (self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONGAUNT);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_WIZARD;
	if (!QI (self->ad_classgroup))
	{
		self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	}
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_gaunt.qc:527
void ad_minion_gaunt (glm::vec3 ad_minion_org, Ent ad_minion_targ, float ad_minion_sflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_gaunt);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent (self, ad_minion_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_update_minioncount(self, 1);   // Update spawn counters
	qc::ad_update_minioncount (G->self, 1.0f);
	// ad_minion = spawn();
	ad_minion = bi::spawn ().ofs ();
	// ad_minion.classname = "monster_gaunt";  // For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_gaunt);
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONGAUNT;  // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONGAUNT);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	// ad_minion.spawnflags = ad_minion_sflag;  // Spawnflags
	Ent (ad_minion).set (&qfields::spawnflags, ad_minion_sflag);
	// ad_minion.ad_classgroup = ad_CG_DCAPTAIN;  // Don't turn on master
	Ent (ad_minion).set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// if (ad_gibpoison && self.ad_poisonous == ad_TRUE) {
	t0 = G->ad_gibpoison != 0.0f;
	if (QI (t0))
	{
		t0 = self->ad_poisonous == G->TRUE_;
	}
	if (G->ad_gibpoison && t0)
	{
		// ad_minion.ad_poisonous = self.ad_poisonous; // carry over from host spawner
		Ent (ad_minion).set (&qfields::ad_poisonous, self->ad_poisonous);
		// ad_minion.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		Ent (ad_minion).set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// ad_minion.mdl = "progs/mon_gaunt.mdl";
	Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_gaunt_mdl);
	// ad_minion.ad_headmdl = "progs/h_gaunt.mdl";
	Ent (ad_minion).set (&qfields::ad_headmdl, qstr::progs_h_gaunt_mdl);
	// ad_minion.ad_weaponglow = "progs/mon_gaunt_elec.mdl";
	Ent (ad_minion).set (&qfields::ad_weaponglow, qstr::progs_mon_gaunt_elec_mdl);
	// ad_minion.ad_idle_sound = "gaunt/idle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::gaunt_idle1_wav);
	// ad_minion.ad_idle_sound2 = "gaunt/idle2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, qstr::gaunt_idle2_wav);
	// ad_minion.ad_idle_soundcom = "gaunt/idle2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_soundcom, qstr::gaunt_idle2_wav);
	// ad_minion.ad_sight_sound = "gaunt/sight.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, qstr::gaunt_sight_wav);
	// ad_minion.ad_pain_sound = "gaunt/pain.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::gaunt_pain_wav);
	// ad_minion.ad_death_sound = "gaunt/death.wav";
	Ent (ad_minion).set (&qfields::ad_death_sound, qstr::gaunt_death_wav);
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_gaunt;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_gaunt);
	// };
}

// ad/ad_mon_gaunt.qc:572
void ad_monster_polyp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_polyp);
	const Ent self = game::self ();
	// if (self.health <= 0) self.health = 200;
	if (self->health <= 0.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// self.ad_poisonous = ad_TRUE;   // Green elec/projectile
	self.set (&qfields::ad_poisonous, G->TRUE_);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// ad_monster_gaunt();
	qc::ad_monster_gaunt ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_gaunt[] = {
	// ad/ad_mon_gaunt.qc:110
	{fnum::ad_gaunt_idle1, 24, fnum::ad_gaunt_idle2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $hover1
	{fnum::ad_gaunt_idle2, 25, fnum::ad_gaunt_idle3, [] (Ent) { qc::ad_ai_stand (); }}, // $hover2
	{fnum::ad_gaunt_idle3, 26, fnum::ad_gaunt_idle4, [] (Ent) { qc::ad_ai_stand (); }}, // $hover3
	{fnum::ad_gaunt_idle4, 27, fnum::ad_gaunt_idle5, [] (Ent) { qc::ad_ai_stand (); }}, // $hover4
	{fnum::ad_gaunt_idle5, 28, fnum::ad_gaunt_idle6, [] (Ent self) { qc::ad_gauntwings (self); qc::ad_ai_stand (); }}, // $hover5
	{fnum::ad_gaunt_idle6, 29, fnum::ad_gaunt_idle7, [] (Ent) { qc::ad_ai_stand (); }}, // $hover6
	{fnum::ad_gaunt_idle7, 30, fnum::ad_gaunt_idle8, [] (Ent) { qc::ad_ai_stand (); }}, // $hover7
	{fnum::ad_gaunt_idle8, 31, fnum::ad_gaunt_idle9, [] (Ent) { qc::ad_ai_stand (); }}, // $hover8
	{fnum::ad_gaunt_idle9, 32, fnum::ad_gaunt_idle10, [] (Ent) { qc::ad_ai_stand (); }}, // $hover9
	{fnum::ad_gaunt_idle10, 33, fnum::ad_gaunt_idle11, [] (Ent) { qc::ad_ai_stand (); }}, // $hover10
	{fnum::ad_gaunt_idle11, 34, fnum::ad_gaunt_idle12, [] (Ent) { qc::ad_ai_stand (); }}, // $hover11
	{fnum::ad_gaunt_idle12, 35, fnum::ad_gaunt_idle13, [] (Ent) { qc::ad_ai_stand (); }}, // $hover12
	{fnum::ad_gaunt_idle13, 36, fnum::ad_gaunt_idle14, [] (Ent) { qc::ad_ai_stand (); }}, // $hover13
	{fnum::ad_gaunt_idle14, 37, fnum::ad_gaunt_idle15, [] (Ent) { qc::ad_ai_stand (); }}, // $hover14
	{fnum::ad_gaunt_idle15, 38, fnum::ad_gaunt_idle16, [] (Ent self) { qc::ad_gauntwings (self); qc::ad_ai_stand (); }}, // $hover15
	{fnum::ad_gaunt_idle16, 39, fnum::ad_gaunt_idle17, [] (Ent) { qc::ad_ai_stand (); }}, // $hover16
	{fnum::ad_gaunt_idle17, 40, fnum::ad_gaunt_idle18, [] (Ent) { qc::ad_ai_stand (); }}, // $hover17
	{fnum::ad_gaunt_idle18, 41, fnum::ad_gaunt_idle19, [] (Ent) { qc::ad_ai_stand (); }}, // $hover18
	{fnum::ad_gaunt_idle19, 42, fnum::ad_gaunt_idle20, [] (Ent) { qc::ad_ai_stand (); }}, // $hover19
	{fnum::ad_gaunt_idle20, 43, fnum::ad_gaunt_idle1, [] (Ent) { qc::ad_ai_stand (); }}, // $hover20

	// ad/ad_mon_gaunt.qc:132
	{fnum::ad_gaunt_walk1, 24, fnum::ad_gaunt_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (8.0f); }}, // $hover1
	{fnum::ad_gaunt_walk2, 25, fnum::ad_gaunt_walk3, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover2
	{fnum::ad_gaunt_walk3, 26, fnum::ad_gaunt_walk4, [] (Ent self) { qc::ad_gauntwings (self); qc::ad_ai_walk (8.0f); }}, // $hover3
	{fnum::ad_gaunt_walk4, 27, fnum::ad_gaunt_walk5, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover4
	{fnum::ad_gaunt_walk5, 28, fnum::ad_gaunt_walk6, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover5
	{fnum::ad_gaunt_walk6, 29, fnum::ad_gaunt_walk7, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover6
	{fnum::ad_gaunt_walk7, 30, fnum::ad_gaunt_walk8, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover7
	{fnum::ad_gaunt_walk8, 31, fnum::ad_gaunt_walk9, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover8
	{fnum::ad_gaunt_walk9, 32, fnum::ad_gaunt_walk10, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover9
	{fnum::ad_gaunt_walk10, 33, fnum::ad_gaunt_walk11, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover10
	{fnum::ad_gaunt_walk11, 34, fnum::ad_gaunt_walk12, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover11
	{fnum::ad_gaunt_walk12, 35, fnum::ad_gaunt_walk13, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover12
	{fnum::ad_gaunt_walk13, 36, fnum::ad_gaunt_walk14, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover13
	{fnum::ad_gaunt_walk14, 37, fnum::ad_gaunt_walk15, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover14
	{fnum::ad_gaunt_walk15, 38, fnum::ad_gaunt_walk16, [] (Ent self) { qc::ad_gauntwings (self); qc::ad_ai_walk (8.0f); }}, // $hover15
	{fnum::ad_gaunt_walk16, 39, fnum::ad_gaunt_walk17, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover16
	{fnum::ad_gaunt_walk17, 40, fnum::ad_gaunt_walk18, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover17
	{fnum::ad_gaunt_walk18, 41, fnum::ad_gaunt_walk19, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover18
	{fnum::ad_gaunt_walk19, 42, fnum::ad_gaunt_walk20, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover19
	{fnum::ad_gaunt_walk20, 43, fnum::ad_gaunt_walk1, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover20

	// ad/ad_mon_gaunt.qc:154
	{fnum::ad_gaunt_run1, 24, fnum::ad_gaunt_run2, ad_gaunt_run1_act}, // $hover1
	{fnum::ad_gaunt_run2, 25, fnum::ad_gaunt_run3, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover2
	{fnum::ad_gaunt_run3, 26, fnum::ad_gaunt_run4, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover3
	{fnum::ad_gaunt_run4, 27, fnum::ad_gaunt_run5, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover4
	{fnum::ad_gaunt_run5, 28, fnum::ad_gaunt_run6, [] (Ent self) { qc::ad_gauntwings (self); qc::ad_ai_run (8.0f); }}, // $hover5
	{fnum::ad_gaunt_run6, 29, fnum::ad_gaunt_run7, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover6
	{fnum::ad_gaunt_run7, 30, fnum::ad_gaunt_run8, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover7
	{fnum::ad_gaunt_run8, 31, fnum::ad_gaunt_run9, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover8
	{fnum::ad_gaunt_run9, 32, fnum::ad_gaunt_run10, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover9
	{fnum::ad_gaunt_run10, 33, fnum::ad_gaunt_run11, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover10
	{fnum::ad_gaunt_run11, 34, fnum::ad_gaunt_run12, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover11
	{fnum::ad_gaunt_run12, 35, fnum::ad_gaunt_run13, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover12
	{fnum::ad_gaunt_run13, 36, fnum::ad_gaunt_run14, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover13
	{fnum::ad_gaunt_run14, 37, fnum::ad_gaunt_run15, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover14
	{fnum::ad_gaunt_run15, 38, fnum::ad_gaunt_run16, [] (Ent self) { qc::ad_gauntwings (self); qc::ad_ai_run (8.0f); }}, // $hover15
	{fnum::ad_gaunt_run16, 39, fnum::ad_gaunt_run17, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover16
	{fnum::ad_gaunt_run17, 40, fnum::ad_gaunt_run18, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover17
	{fnum::ad_gaunt_run18, 41, fnum::ad_gaunt_run19, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover18
	{fnum::ad_gaunt_run19, 42, fnum::ad_gaunt_run20, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover19
	{fnum::ad_gaunt_run20, 43, fnum::ad_gaunt_run1, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover20

	// ad/ad_mon_gaunt.qc:205
	{fnum::ad_gaunt_fire1, 44, fnum::ad_gaunt_fire2, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 0.0f); }}, // $attack1
	{fnum::ad_gaunt_fire2, 45, fnum::ad_gaunt_fire3, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 1.0f); }}, // $attack2
	{fnum::ad_gaunt_fire3, 46, fnum::ad_gaunt_fire4, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 2.0f); }}, // $attack3
	{fnum::ad_gaunt_fire4, 47, fnum::ad_gaunt_fire5, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 3.0f); }}, // $attack4
	{fnum::ad_gaunt_fire5, 48, fnum::ad_gaunt_fire6, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 4.0f); qc::ad_gauntwings (self); }}, // $attack5
	{fnum::ad_gaunt_fire6, 49, fnum::ad_gaunt_fire7, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 5.0f); qc::ad_gaunt_plasma (self); }}, // $attack6
	{fnum::ad_gaunt_fire7, 50, fnum::ad_gaunt_fire8, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 6.0f); }}, // $attack7
	{fnum::ad_gaunt_fire8, 51, fnum::ad_gaunt_fire9, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 7.0f); qc::ad_gaunt_plasma (self); }}, // $attack8
	{fnum::ad_gaunt_fire9, 52, fnum::ad_gaunt_fire10, [] (Ent self) { qc::ad_gaunt_update_attachment (self, 8.0f); }}, // $attack9
	{fnum::ad_gaunt_fire10, 53, fnum::ad_gaunt_fire11, ad_gaunt_fire10_act}, // $attack10
	{fnum::ad_gaunt_fire11, 54, fnum::ad_gaunt_fire12}, // $attack11
	{fnum::ad_gaunt_fire12, 55, fnum::ad_gaunt_fire13}, // $attack12
	{fnum::ad_gaunt_fire13, 56, fnum::ad_gaunt_fire14}, // $attack13
	{fnum::ad_gaunt_fire14, 57, fnum::ad_gaunt_fire15}, // $attack14
	{fnum::ad_gaunt_fire15, 58, fnum::ad_gaunt_fire16, [] (Ent self) { qc::ad_gauntwings (self); }}, // $attack15
	{fnum::ad_gaunt_fire16, 59, fnum::ad_gaunt_fire17}, // $attack16
	{fnum::ad_gaunt_fire17, 60, fnum::ad_gaunt_fire18}, // $attack17
	{fnum::ad_gaunt_fire18, 61, fnum::ad_gaunt_fire19, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack18
	{fnum::ad_gaunt_fire19, 62, fnum::ad_gaunt_fire20, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack19
	{fnum::ad_gaunt_fire20, 63, fnum::ad_gaunt_run1}, // $attack20

	// ad/ad_mon_gaunt.qc:231
	{fnum::ad_gaunt_perch1, 0, fnum::ad_gaunt_perch2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $perch1
	{fnum::ad_gaunt_perch2, 1, fnum::ad_gaunt_perch3, [] (Ent) { qc::ad_ai_stand (); }}, // $perch2
	{fnum::ad_gaunt_perch3, 2, fnum::ad_gaunt_perch4, [] (Ent) { qc::ad_ai_stand (); }}, // $perch3
	{fnum::ad_gaunt_perch4, 3, fnum::ad_gaunt_perch5, [] (Ent) { qc::ad_ai_stand (); }}, // $perch4
	{fnum::ad_gaunt_perch5, 4, fnum::ad_gaunt_perch6, [] (Ent) { qc::ad_ai_stand (); }}, // $perch5
	{fnum::ad_gaunt_perch6, 5, fnum::ad_gaunt_perch7, [] (Ent) { qc::ad_ai_stand (); }}, // $perch6
	{fnum::ad_gaunt_perch7, 6, fnum::ad_gaunt_perch8, [] (Ent) { qc::ad_ai_stand (); }}, // $perch7
	{fnum::ad_gaunt_perch8, 7, fnum::ad_gaunt_perch9, [] (Ent) { qc::ad_ai_stand (); }}, // $perch8
	{fnum::ad_gaunt_perch9, 8, fnum::ad_gaunt_perch10, [] (Ent) { qc::ad_ai_stand (); }}, // $perch9
	{fnum::ad_gaunt_perch10, 9, fnum::ad_gaunt_perch11, [] (Ent) { qc::ad_ai_stand (); }}, // $perch10
	{fnum::ad_gaunt_perch11, 10, fnum::ad_gaunt_perch12, [] (Ent) { qc::ad_ai_stand (); }}, // $perch11
	{fnum::ad_gaunt_perch12, 11, fnum::ad_gaunt_perch13, [] (Ent) { qc::ad_ai_stand (); }}, // $perch12
	{fnum::ad_gaunt_perch13, 12, fnum::ad_gaunt_perch14, [] (Ent) { qc::ad_ai_stand (); }}, // $perch13
	{fnum::ad_gaunt_perch14, 13, fnum::ad_gaunt_perch15, [] (Ent) { qc::ad_ai_stand (); }}, // $perch14
	{fnum::ad_gaunt_perch15, 14, fnum::ad_gaunt_perch16, [] (Ent) { qc::ad_ai_stand (); }}, // $perch15
	{fnum::ad_gaunt_perch16, 15, fnum::ad_gaunt_perch1, [] (Ent) { qc::ad_ai_stand (); }}, // $perch16

	// ad/ad_mon_gaunt.qc:250
	{fnum::ad_gaunt_wakeup1, 16, fnum::ad_gaunt_wakeup2, [] (Ent self) { qc::ad_monster_sightsound (self); }}, // $launch1
	{fnum::ad_gaunt_wakeup2, 17, fnum::ad_gaunt_wakeup3, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $launch2
	{fnum::ad_gaunt_wakeup3, 18, fnum::ad_gaunt_wakeup4, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $launch3
	{fnum::ad_gaunt_wakeup4, 19, fnum::ad_gaunt_wakeup5, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $launch4
	{fnum::ad_gaunt_wakeup5, 20, fnum::ad_gaunt_wakeup6, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $launch5
	{fnum::ad_gaunt_wakeup6, 21, fnum::ad_gaunt_wakeup7, [] (Ent self) { qc::ad_gauntwings (self); qc::ad_ai_forward (self, 4.0f); }}, // $launch6
	{fnum::ad_gaunt_wakeup7, 22, fnum::ad_gaunt_wakeup8, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $launch7
	// Setup goals and warn other monsters
	{fnum::ad_gaunt_wakeup8, 23, fnum::ad_gaunt_run1, [] (Ent self) { QCPP_VM (); qc::ad_FoundHuntTarget (self, G->TRUE_); }}, // $launch8

	// ad/ad_mon_gaunt.qc:291
	{fnum::ad_gaunt_minwake, 24, fnum::ad_gaunt_run1, ad_gaunt_minwake_act}, // $hover1

	// ad/ad_mon_gaunt.qc:314
	{fnum::ad_gaunt_painA1, 82, fnum::ad_gaunt_painA2}, // $painA1
	{fnum::ad_gaunt_painA2, 83, fnum::ad_gaunt_painA3}, // $painA2
	{fnum::ad_gaunt_painA3, 84, fnum::ad_gaunt_painA4}, // $painA3
	{fnum::ad_gaunt_painA4, 85, fnum::ad_gaunt_painA5}, // $painA4
	{fnum::ad_gaunt_painA5, 86, fnum::ad_gaunt_painA6}, // $painA5
	{fnum::ad_gaunt_painA6, 87, fnum::ad_gaunt_run1}, // $painA6

	// ad/ad_mon_gaunt.qc:322
	{fnum::ad_gaunt_painB1, 88, fnum::ad_gaunt_painB2}, // $painB1
	{fnum::ad_gaunt_painB2, 89, fnum::ad_gaunt_painB3}, // $painB2
	{fnum::ad_gaunt_painB3, 90, fnum::ad_gaunt_painB4}, // $painB3
	{fnum::ad_gaunt_painB4, 91, fnum::ad_gaunt_painB5}, // $painB4
	{fnum::ad_gaunt_painB5, 92, fnum::ad_gaunt_run1}, // $painB5

	// ad/ad_mon_gaunt.qc:352
	{fnum::ad_gaunt_deathA1, 93, fnum::ad_gaunt_deathA2}, // $deathA1
	{fnum::ad_gaunt_deathA2, 94, fnum::ad_gaunt_deathA3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathA2
	{fnum::ad_gaunt_deathA3, 95, fnum::ad_gaunt_deathA4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathA3
	{fnum::ad_gaunt_deathA4, 96, fnum::ad_gaunt_deathA5}, // $deathA4
	{fnum::ad_gaunt_deathA5, 97, fnum::ad_gaunt_deathA6}, // $deathA5
	{fnum::ad_gaunt_deathA6, 98, fnum::ad_gaunt_deathA7}, // $deathA6
	{fnum::ad_gaunt_deathA7, 99, fnum::ad_gaunt_deathA8, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathA7
	{fnum::ad_gaunt_deathA8, 100, fnum::ad_gaunt_deathA8, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathA8

	// ad/ad_mon_gaunt.qc:363
	{fnum::ad_gaunt_deathB1, 101, fnum::ad_gaunt_deathB2}, // $deathB1
	{fnum::ad_gaunt_deathB2, 102, fnum::ad_gaunt_deathB3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathB2
	{fnum::ad_gaunt_deathB3, 103, fnum::ad_gaunt_deathB4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathB3
	{fnum::ad_gaunt_deathB4, 104, fnum::ad_gaunt_deathB5}, // $deathB4
	{fnum::ad_gaunt_deathB5, 105, fnum::ad_gaunt_deathB6}, // $deathB5
	{fnum::ad_gaunt_deathB6, 106, fnum::ad_gaunt_deathB7}, // $deathB6
	{fnum::ad_gaunt_deathB7, 107, fnum::ad_gaunt_deathB8, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathB7
	{fnum::ad_gaunt_deathB8, 108, fnum::ad_gaunt_deathB8, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathB8
};
// clang-format on
extern const game::FrameTable ad_mon_gaunt_frames {frames_ad_mon_gaunt, (int)Q_COUNTOF (frames_ad_mon_gaunt)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_gauntwings ()
{
	float* const qg = qcvm->globals;
	qc::ad_gauntwings (game::self ());
	QCPP_DONEG ();
}
void ad_gaunt_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_gaunt_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_gaunt_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_gaunt_update_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_update_attachment (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_gaunt_plasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_plasma (game::self ());
	QCPP_DONEG ();
}
void ad_gaunt_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_gaunt_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_gaunt_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_gaunt_die ();
	QCPP_DONEG ();
}
void ad_monster_gaunt ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_gaunt ();
	QCPP_DONEG ();
}
void ad_monster_judgeminion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_judgeminion ();
	QCPP_DONEG ();
}
void ad_setup_gaunt ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_gaunt ();
	QCPP_DONEG ();
}
void ad_minion_gaunt ()
{
	float* const qg = qcvm->globals;
	qc::ad_minion_gaunt (QV (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_monster_polyp ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_polyp ();
	QCPP_DONEG ();
}
} // namespace qct
