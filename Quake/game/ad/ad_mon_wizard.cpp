// ad_mon_wizard.cpp -- the game code of QuakeC's ad/ad_mon_wizard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_wizard.h"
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
constexpr int ad_wiz_stand1 = 12737;
constexpr int ad_wiz_stand2 = 12738;
constexpr int ad_wiz_stand3 = 12739;
constexpr int ad_wiz_stand4 = 12740;
constexpr int ad_wiz_stand5 = 12741;
constexpr int ad_wiz_stand6 = 12742;
constexpr int ad_wiz_stand7 = 12743;
constexpr int ad_wiz_stand8 = 12744;
constexpr int ad_wiz_walk1 = 12745;
constexpr int ad_wiz_walk2 = 12746;
constexpr int ad_wiz_walk3 = 12747;
constexpr int ad_wiz_walk4 = 12748;
constexpr int ad_wiz_walk5 = 12749;
constexpr int ad_wiz_walk6 = 12750;
constexpr int ad_wiz_walk7 = 12751;
constexpr int ad_wiz_walk8 = 12752;
constexpr int ad_wiz_side1 = 12753;
constexpr int ad_wiz_side2 = 12754;
constexpr int ad_wiz_side3 = 12755;
constexpr int ad_wiz_side4 = 12756;
constexpr int ad_wiz_side5 = 12757;
constexpr int ad_wiz_side6 = 12758;
constexpr int ad_wiz_side7 = 12759;
constexpr int ad_wiz_side8 = 12760;
constexpr int ad_wiz_run1 = 12761;
constexpr int ad_wiz_run2 = 12762;
constexpr int ad_wiz_run3 = 12763;
constexpr int ad_wiz_run4 = 12764;
constexpr int ad_wiz_run5 = 12765;
constexpr int ad_wiz_run6 = 12766;
constexpr int ad_wiz_run7 = 12767;
constexpr int ad_wiz_run8 = 12768;
constexpr int ad_wiz_run9 = 12769;
constexpr int ad_wiz_run10 = 12770;
constexpr int ad_wiz_run11 = 12771;
constexpr int ad_wiz_run12 = 12772;
constexpr int ad_wiz_run13 = 12773;
constexpr int ad_wiz_run14 = 12774;
constexpr int ad_WizardAttackFinished = 12775;
constexpr int ad_Wiz_FastFire = 12776;
constexpr int ad_Wiz_StartFast = 12777;
constexpr int ad_wiz_fast1 = 12778;
constexpr int ad_wiz_fast2 = 12779;
constexpr int ad_wiz_fast3 = 12780;
constexpr int ad_wiz_fast4 = 12781;
constexpr int ad_wiz_fast5 = 12782;
constexpr int ad_wiz_fast6 = 12783;
constexpr int ad_wiz_fast7 = 12784;
constexpr int ad_wiz_fast8 = 12785;
constexpr int ad_wiz_fast9 = 12786;
constexpr int ad_wiz_fast10 = 12787;
constexpr int ad_wiz_wakeup = 12788;
constexpr int ad_wiz_pain1 = 12789;
constexpr int ad_wiz_pain2 = 12790;
constexpr int ad_wiz_pain3 = 12791;
constexpr int ad_wiz_pain4 = 12792;
constexpr int ad_wiz_pain = 12793;
constexpr int ad_wiz_death1 = 12794;
constexpr int ad_wiz_death2 = 12795;
constexpr int ad_wiz_death3 = 12796;
constexpr int ad_wiz_death4 = 12797;
constexpr int ad_wiz_death5 = 12798;
constexpr int ad_wiz_death6 = 12799;
constexpr int ad_wiz_death7 = 12800;
constexpr int ad_wiz_death8 = 12801;
constexpr int ad_wiz_die = 12802;
constexpr int ad_monster_wizard = 12803;
constexpr int ad_monster_nourminion = 12804;
constexpr int ad_setup_wizard = 12805;
constexpr int ad_minion_wizard = 12806;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm progs_gib_wzarm1_mdl {68852}; // "progs/gib_wzarm1.mdl"
constexpr game::StrImm progs_gib_wzarm2_mdl {68853}; // "progs/gib_wzarm2.mdl"
constexpr game::StrImm progs_gib_wztail_mdl {68854}; // "progs/gib_wztail.mdl"
constexpr game::StrImm progs_h_wizard_mdl {53717}; // "progs/h_wizard.mdl"
constexpr game::StrImm progs_mon_wizard_mdl {68578}; // "progs/mon_wizard.mdl"
constexpr game::StrImm was_wrecked_by_a_wizard_nl {68855}; // " was wrecked by a Wizard\n"
constexpr game::StrImm wizard_hit_wav {55610}; // "wizard/hit.wav"
constexpr game::StrImm wizard_wattack_wav {53532}; // "wizard/wattack.wav"
constexpr game::StrImm wizard_wdeath_wav {55611}; // "wizard/wdeath.wav"
constexpr game::StrImm wizard_widle1_wav {55612}; // "wizard/widle1.wav"
constexpr game::StrImm wizard_widle2_wav {55613}; // "wizard/widle2.wav"
constexpr game::StrImm wizard_wpain_wav {55614}; // "wizard/wpain.wav"
constexpr game::StrImm wizard_wsight_wav {53634}; // "wizard/wsight.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_wizard.qc:77
void ad_WizardAttackFinished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WizardAttackFinished);
	// ad_SUB_AttackFinished(2);
	qc::ad_SUB_AttackFinished (self, 2.0f);
	// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	if ((G->ad_enemy_range >= qk::RANGE_MID) || (!G->ad_enemy_vis))
	{
		// self.ad_attack_state = ad_AS_STRAIGHT;
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		// self.think = ad_wiz_run1;
		self.set (&qfields::think, G->ad_wiz_run1);
		// };
		return;
	}
	// self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, qk::AS_SLIDING);
	// self.think = ad_wiz_side1;
	self.set (&qfields::think, G->ad_wiz_side1);
	// };
}

// ad/ad_mon_wizard.qc:94
void ad_Wiz_FastFire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Wiz_FastFire);
	float t0;
	int ad_twizard, ad_tmissile;
	glm::vec3 ad_vec, ad_dst;
	// if (VR_AimCone_Wait(ad_Wiz_FastFire, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->ad_Wiz_FastFire, qk::VR_AIM_WIDE) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.owner.health > 0) {
	if (E (E (G->self)->owner)->health > 0.0f)
	{
		// ad_tmissile = self;
		ad_tmissile = G->self.ofs ();
		// ad_twizard = self.owner;
		ad_twizard = E (G->self)->owner.ofs ();
		// self = ad_twizard;
		G->self = Ent (ad_twizard);
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
		// makevectors (ad_SUB_angEnemyTarget());
		bi::makevectors (qc::ad_SUB_angEnemyTarget (game::self ()));
		// ad_dst = ad_SUB_orgEnemyTarget() - 13 * ad_tmissile.movedir;
		QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (game::self ()));
		ad_dst = QV (OFS_RETURN) - (13.0f * E (ad_tmissile)->movedir);
		// ad_vec = normalize(ad_dst - ad_tmissile.origin);
		ad_vec = qbi::normalize (ad_dst - E (ad_tmissile)->origin);
		// self.ad_attack_speed = ad_SPEED_WIZSPIKE + (ad_skill * ad_SPEED_WIZSKILL);
		game::self ().set (&qfields::ad_attack_speed, qk::ad_SPEED_WIZSPIKE + (G->ad_skill * qk::ad_SPEED_WIZSKILL));
		// sound (self, ad_CHAN_WEAPON, "wizard/wattack.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::wizard_wattack_wav, 1.0f, qk::ATTN_NORM);
		// ad_launch_projectile (ad_tmissile.origin, ad_vec, ad_CT_PROJ_WIZ, self.ad_attack_speed);
		qc::ad_launch_projectile (game::self (), E (ad_tmissile)->origin, ad_vec, qk::ad_CT_PROJ_WIZ, E (G->self)->ad_attack_speed);
		// self = ad_tmissile;
		G->self = Ent (ad_tmissile);
	}
	// remove (self);
	bi::remove (G->self);
	// };
}

// ad/ad_mon_wizard.qc:134
void ad_Wiz_StartFast (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Wiz_StartFast);
	int ad_missile;
	glm::vec3 v0;
	// sound (self, ad_CHAN_WEAPON, "wizard/wattack.wav", 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::wizard_wattack_wav, 1.0f, qk::ATTN_NORM);
	// self.v_angle = self.angles;
	self.set (&qfields::v_angle, self->angles);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_missile = spawn ();
	ad_missile = bi::spawn ().ofs ();
	// ad_missile.owner = self;
	Ent (ad_missile).set (&qfields::owner, self);
	// ad_missile.nextthink = time + 0.6;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 0.600000024f);
	// setsize (ad_missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (ad_missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin (ad_missile, self.origin + self.ad_attack_offset + v_forward*14 + v_right*14);
	v0 = self->origin + self->ad_attack_offset;
	v0 = v0 + (G->v_forward * 14.0f);
	bi::setorigin (Ent (ad_missile), v0 + (G->v_right * 14.0f));
	// ad_missile.enemy = ad_SUB_entEnemyTarget();
	Ent (ad_missile).set (&qfields::enemy, qc::ad_SUB_entEnemyTarget (self));
	// ad_missile.nextthink = time + 0.8;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 0.800000012f);
	// ad_missile.think = ad_Wiz_FastFire;
	Ent (ad_missile).set (&qfields::think, G->ad_Wiz_FastFire);
	// ad_missile.movedir = v_right;
	Ent (ad_missile).set (&qfields::movedir, G->v_right);
	// ad_missile = spawn ();
	ad_missile = bi::spawn ().ofs ();
	// ad_missile.owner = self;
	Ent (ad_missile).set (&qfields::owner, self);
	// ad_missile.nextthink = time + 1;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 1.0f);
	// setsize (ad_missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (ad_missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin (ad_missile, self.origin + self.ad_attack_offset + v_forward*14 + v_right* -14);
	v0 = self->origin + self->ad_attack_offset;
	v0 = v0 + (G->v_forward * 14.0f);
	bi::setorigin (Ent (ad_missile), v0 + (G->v_right * -14.0f));
	// ad_missile.enemy = ad_SUB_entEnemyTarget();
	Ent (ad_missile).set (&qfields::enemy, qc::ad_SUB_entEnemyTarget (self));
	// ad_missile.nextthink = time + 0.3;
	Ent (ad_missile).set (&qfields::nextthink, G->time + 0.300000012f);
	// ad_missile.think = ad_Wiz_FastFire;
	Ent (ad_missile).set (&qfields::think, G->ad_Wiz_FastFire);
	// ad_missile.movedir = ad_VEC_ORIGIN - v_right;
	Ent (ad_missile).set (&qfields::movedir, qk::VEC_ORIGIN - G->v_right);
	// };
}

// ad/ad_mon_wizard.qc:175
static void ad_wiz_wakeup_act (Ent self)
{
	QCPP_VM ();
	// void() ad_wiz_wakeup =[ $hover1, ad_wiz_run1 ] {
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	if (bi::pointcontents (self->origin) == qk::CONTENT_SOLID)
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
	qc::ad_FoundHuntTarget (self, 1.0f);
	// self.ad_th_stand = ad_wiz_stand1;
	self.set (&qfields::ad_th_stand, G->ad_wiz_stand1);
	// self.ad_th_walk = ad_wiz_walk1;
	self.set (&qfields::ad_th_walk, G->ad_wiz_walk1);
	// self.ad_th_run = ad_wiz_run1;
	self.set (&qfields::ad_th_run, G->ad_wiz_run1);
	// self.ad_th_missile = ad_wiz_fast1;
	self.set (&qfields::ad_th_missile, G->ad_wiz_fast1);
	// self.ad_th_slide = ad_wiz_side1;
	self.set (&qfields::ad_th_slide, G->ad_wiz_side1);
	// };
}

// ad/ad_mon_wizard.qc:203
void ad_wiz_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		// if (self.ad_pain_check == 1) ad_wiz_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_wiz_pain1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.4;
			self.set (&qfields::ad_pain_finished, G->time + 0.400000006f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_wiz_pain1 ();
			game::playFrame (G->ad_wiz_pain1);
		}
		// };
	}
}

// ad/ad_mon_wizard.qc:233
void ad_wiz_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wiz_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_x, 548454, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_y, 548459, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random ();
		QSETF (G->self, fld::velocity_z, 548464, 100.0f + t0);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND);
		game::self ().set (&qfields::flags, t0);
		// ad_wiz_death1 ();
		game::playFrame (G->ad_wiz_death1);
	}
	// };
}

// ad/ad_mon_wizard.qc:252
void ad_monster_wizard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wizard);
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// self.mdl = "progs/mon_wizard.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_wizard_mdl);
	// self.ad_headmdl = "progs/h_wizard.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_wizard_mdl);
	// self.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_gib_wzarm1_mdl);
	// self.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_wzarm2_mdl);
	// self.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_wztail_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_WIZ);  // Originally progs/w_spike.mdl
	bi::precache_model (Str (G->ad_MODEL_PROJ_WIZ));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_idle_sound = "wizard/widle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::wizard_widle1_wav);
	// self.ad_idle_sound2 = "wizard/widle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, qstr::wizard_widle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (E (G->self)->ad_idle_sound2);
	// precache_sound ("wizard/hit.wav");  // used by c code
	bi::precache_sound (qstr::wizard_hit_wav);
	// precache_sound ("wizard/wattack.wav");
	bi::precache_sound (qstr::wizard_wattack_wav);
	// self.ad_pain_sound = "wizard/wpain.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::wizard_wpain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// self.ad_death_sound = "wizard/wdeath.wav";
	game::self ().set (&qfields::ad_death_sound, qstr::wizard_wdeath_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	// self.ad_sight_sound = "wizard/wsight.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::wizard_wsight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
		// self.ad_exactskin = 1;    // Greener version
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = 1;
		game::self ().set (&qfields::ad_gib3skin, 1.0f);
		game::self ().set (&qfields::ad_gib2skin, 1.0f);
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
	}
	// if (self.ad_classtype != ad_CT_CACHEWIZARD) ad_setup_wizard();
	if (E (G->self)->ad_classtype != qk::ad_CT_CACHEWIZARD)
	{
		qc::ad_setup_wizard ();
	}
	// };
}

// ad/ad_mon_wizard.qc:301
void ad_monster_nourminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_nourminion);
	// self.ad_classtype = ad_CT_CACHEWIZARD;
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_CACHEWIZARD);
	// self.ad_poisonous = ad_TRUE; // Cache poison stuff (just in case)
	game::self ().set (&qfields::ad_poisonous, 1.0f);
	// ad_monster_wizard();
	qc::ad_monster_wizard ();
	// };
}

// ad/ad_mon_wizard.qc:309
void ad_setup_wizard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_wizard);
	const Ent self = game::self ();
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	// if (self.health < 1) self.health = ad_HP_MONWIZARD;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, qk::ad_HP_MONWIZARD);
	}
	// self.ad_gibhealth = -30;
	self.set (&qfields::ad_gibhealth, -30.0f);
	// self.ad_gibbed = ad_FALSE;    // Not falling apart
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 70;    // high pain threshold
	self.set (&qfields::ad_pain_flinch, 70.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Has long pain animation for Shadow Axe
	self.set (&qfields::ad_pain_longanim, 1.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Wandering around!
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, qk::ad_MONAI_ABOVEDIST);
	}
	// self.ad_enemymaxdist = ad_TRUE;   // Really high distance checks
	self.set (&qfields::ad_enemymaxdist, 1.0f);
	// self.ad_attack_offset = '0 0 30';  // Acid spit start location
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 30.0f));
	// self.ad_deathstring = " was wrecked by a Wizard\n";
	self.set (&qfields::ad_deathstring, qstr::was_wrecked_by_a_wizard_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_WizardCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_WizardCheckAttack);
	// self.ad_th_pain = ad_wiz_pain;
	self.set (&qfields::ad_th_pain, G->ad_wiz_pain);
	// self.ad_th_die = ad_wiz_die;
	self.set (&qfields::ad_th_die, G->ad_wiz_die);
	// if (self.ad_classtype == ad_CT_MINIONWIZARD) {
	if (self->ad_classtype == qk::ad_CT_MINIONWIZARD)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_wiz_wakeup;
		self.set (&qfields::ad_th_run, G->ad_wiz_wakeup);
		self.set (&qfields::ad_th_walk, G->ad_wiz_wakeup);
		self.set (&qfields::ad_th_stand, G->ad_wiz_wakeup);
		// self.ad_th_missile = self.ad_th_slide = ad_wiz_wakeup;
		self.set (&qfields::ad_th_slide, G->ad_wiz_wakeup);
		self.set (&qfields::ad_th_missile, G->ad_wiz_wakeup);
		// else {
		// self.ad_th_stand = ad_wiz_stand1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_wiz_stand1);
		// self.ad_th_walk = ad_wiz_walk1;
		self.set (&qfields::ad_th_walk, G->ad_wiz_walk1);
		// self.ad_th_run = ad_wiz_run1;
		self.set (&qfields::ad_th_run, G->ad_wiz_run1);
		// self.ad_th_missile = ad_wiz_fast1;
		self.set (&qfields::ad_th_missile, G->ad_wiz_fast1);
		// self.ad_th_slide = ad_wiz_side1;
		self.set (&qfields::ad_th_slide, G->ad_wiz_side1);
		// if (!self.ad_classtype) self.ad_classtype = ad_CT_MONWIZARD;
	}
	if (!QI (self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, qk::ad_CT_MONWIZARD);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_WIZARD;
	if (!QI (self->ad_classgroup))
	{
		self.set (&qfields::ad_classgroup, qk::ad_CG_WIZARD);
	}
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_wizard.qc:359
void ad_minion_wizard (glm::vec3 ad_minion_org, Ent ad_minion_targ, float ad_minion_sflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_wizard);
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
	// ad_minion.classname = "monster_wizard"; // For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_wizard);
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONWIZARD;  // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, qk::ad_CT_MINIONWIZARD);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	// ad_minion.spawnflags = ad_minion_sflag;  // Spawnflags
	Ent (ad_minion).set (&qfields::spawnflags, ad_minion_sflag);
	// ad_minion.ad_classgroup = ad_CG_WIZARD;   // Don't turn on master
	Ent (ad_minion).set (&qfields::ad_classgroup, qk::ad_CG_WIZARD);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, 1.0f);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, 1.0f);
	// if (ad_gibpoison && self.ad_poisonous == ad_TRUE) {
	t0 = G->ad_gibpoison != 0.0f;
	if (QI (t0))
	{
		t0 = self->ad_poisonous == 1.0f;
	}
	if (G->ad_gibpoison && t0)
	{
		// ad_minion.ad_poisonous = self.ad_poisonous; // carry over from host spawner
		Ent (ad_minion).set (&qfields::ad_poisonous, self->ad_poisonous);
		// ad_minion.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		Ent (ad_minion).set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
	}
	// ad_minion.mdl = "progs/mon_wizard.mdl";
	Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_wizard_mdl);
	// ad_minion.ad_headmdl = "progs/h_wizard.mdl";
	Ent (ad_minion).set (&qfields::ad_headmdl, qstr::progs_h_wizard_mdl);
	// ad_minion.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_wzarm1_mdl);
	// ad_minion.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	Ent (ad_minion).set (&qfields::ad_gib2mdl, qstr::progs_gib_wzarm2_mdl);
	// ad_minion.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	Ent (ad_minion).set (&qfields::ad_gib3mdl, qstr::progs_gib_wztail_mdl);
	// ad_minion.ad_idle_sound = "wizard/widle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::wizard_widle1_wav);
	// ad_minion.ad_idle_sound2 = "wizard/widle2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, qstr::wizard_widle2_wav);
	// ad_minion.ad_sight_sound = "wizard/wsight.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, qstr::wizard_wsight_wav);
	// ad_minion.ad_pain_sound = "wizard/wpain.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::wizard_wpain_wav);
	// ad_minion.ad_death_sound = "wizard/wdeath.wav";
	Ent (ad_minion).set (&qfields::ad_death_sound, qstr::wizard_wdeath_wav);
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_wizard;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_wizard);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_wizard[] = {
	// ad/ad_mon_wizard.qc:28
	{fnum::ad_wiz_stand1, 0, fnum::ad_wiz_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $hover1
	{fnum::ad_wiz_stand2, 1, fnum::ad_wiz_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $hover2
	{fnum::ad_wiz_stand3, 2, fnum::ad_wiz_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $hover3
	{fnum::ad_wiz_stand4, 3, fnum::ad_wiz_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $hover4
	{fnum::ad_wiz_stand5, 4, fnum::ad_wiz_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $hover5
	{fnum::ad_wiz_stand6, 5, fnum::ad_wiz_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $hover6
	{fnum::ad_wiz_stand7, 6, fnum::ad_wiz_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $hover7
	{fnum::ad_wiz_stand8, 7, fnum::ad_wiz_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $hover8

	// ad/ad_mon_wizard.qc:38
	{fnum::ad_wiz_walk1, 0, fnum::ad_wiz_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (8.0f); }}, // $hover1
	{fnum::ad_wiz_walk2, 1, fnum::ad_wiz_walk3, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover2
	{fnum::ad_wiz_walk3, 2, fnum::ad_wiz_walk4, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover3
	{fnum::ad_wiz_walk4, 3, fnum::ad_wiz_walk5, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover4
	{fnum::ad_wiz_walk5, 4, fnum::ad_wiz_walk6, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover5
	{fnum::ad_wiz_walk6, 5, fnum::ad_wiz_walk7, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover6
	{fnum::ad_wiz_walk7, 6, fnum::ad_wiz_walk8, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover7
	{fnum::ad_wiz_walk8, 7, fnum::ad_wiz_walk1, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $hover8

	// ad/ad_mon_wizard.qc:48
	{fnum::ad_wiz_side1, 0, fnum::ad_wiz_side2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (8.0f); }}, // $hover1
	{fnum::ad_wiz_side2, 1, fnum::ad_wiz_side3, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover2
	{fnum::ad_wiz_side3, 2, fnum::ad_wiz_side4, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover3
	{fnum::ad_wiz_side4, 3, fnum::ad_wiz_side5, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover4
	{fnum::ad_wiz_side5, 4, fnum::ad_wiz_side6, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover5
	{fnum::ad_wiz_side6, 5, fnum::ad_wiz_side7, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover6
	{fnum::ad_wiz_side7, 6, fnum::ad_wiz_side8, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover7
	{fnum::ad_wiz_side8, 7, fnum::ad_wiz_side1, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $hover8

	// ad/ad_mon_wizard.qc:58
	{fnum::ad_wiz_run1, 15, fnum::ad_wiz_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (16.0f); }}, // $fly1
	{fnum::ad_wiz_run2, 16, fnum::ad_wiz_run3, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly2
	{fnum::ad_wiz_run3, 17, fnum::ad_wiz_run4, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly3
	{fnum::ad_wiz_run4, 18, fnum::ad_wiz_run5, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly4
	{fnum::ad_wiz_run5, 19, fnum::ad_wiz_run6, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly5
	{fnum::ad_wiz_run6, 20, fnum::ad_wiz_run7, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly6
	{fnum::ad_wiz_run7, 21, fnum::ad_wiz_run8, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly7
	{fnum::ad_wiz_run8, 22, fnum::ad_wiz_run9, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly8
	{fnum::ad_wiz_run9, 23, fnum::ad_wiz_run10, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly9
	{fnum::ad_wiz_run10, 24, fnum::ad_wiz_run11, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly10
	{fnum::ad_wiz_run11, 25, fnum::ad_wiz_run12, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly11
	{fnum::ad_wiz_run12, 26, fnum::ad_wiz_run13, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly12
	{fnum::ad_wiz_run13, 27, fnum::ad_wiz_run14, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly13
	{fnum::ad_wiz_run14, 28, fnum::ad_wiz_run1, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $fly14

	// ad/ad_mon_wizard.qc:163
	{fnum::ad_wiz_fast1, 29, fnum::ad_wiz_fast2, [] (Ent self) { qc::ad_ai_face (self); qc::ad_Wiz_StartFast (self); }}, // $magatt1
	{fnum::ad_wiz_fast2, 30, fnum::ad_wiz_fast3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt2
	{fnum::ad_wiz_fast3, 31, fnum::ad_wiz_fast4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt3
	{fnum::ad_wiz_fast4, 32, fnum::ad_wiz_fast5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt4
	{fnum::ad_wiz_fast5, 33, fnum::ad_wiz_fast6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt5
	{fnum::ad_wiz_fast6, 34, fnum::ad_wiz_fast7, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt6
	{fnum::ad_wiz_fast7, 33, fnum::ad_wiz_fast8, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt5
	{fnum::ad_wiz_fast8, 32, fnum::ad_wiz_fast9, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt4
	{fnum::ad_wiz_fast9, 31, fnum::ad_wiz_fast10, [] (Ent self) { qc::ad_ai_face (self); }}, // $magatt3
	{fnum::ad_wiz_fast10, 30, fnum::ad_wiz_run1, [] (Ent self) { qc::ad_WizardAttackFinished (self); qc::ad_ai_face (self); }}, // $magatt2

	// ad/ad_mon_wizard.qc:175
	{fnum::ad_wiz_wakeup, 0, fnum::ad_wiz_run1, ad_wiz_wakeup_act}, // $hover1

	// ad/ad_mon_wizard.qc:196
	{fnum::ad_wiz_pain1, 42, fnum::ad_wiz_pain2}, // $pain1
	{fnum::ad_wiz_pain2, 43, fnum::ad_wiz_pain3}, // $pain2
	{fnum::ad_wiz_pain3, 44, fnum::ad_wiz_pain4}, // $pain3
	{fnum::ad_wiz_pain4, 45, fnum::ad_wiz_run1}, // $pain4

	// ad/ad_mon_wizard.qc:221
	{fnum::ad_wiz_death1, 46, fnum::ad_wiz_death2}, // $death1
	{fnum::ad_wiz_death2, 47, fnum::ad_wiz_death3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_wiz_death3, 48, fnum::ad_wiz_death4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_wiz_death4, 49, fnum::ad_wiz_death5}, // $death4
	{fnum::ad_wiz_death5, 50, fnum::ad_wiz_death6}, // $death5
	{fnum::ad_wiz_death6, 51, fnum::ad_wiz_death7}, // $death6
	{fnum::ad_wiz_death7, 52, fnum::ad_wiz_death8, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death7
	{fnum::ad_wiz_death8, 53, fnum::ad_wiz_death8, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death8
};
// clang-format on
extern const game::FrameTable ad_mon_wizard_frames {frames_ad_mon_wizard, (int)Q_COUNTOF (frames_ad_mon_wizard)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_WizardAttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::ad_WizardAttackFinished (game::self ());
	QCPP_DONEG ();
}
void ad_Wiz_FastFire ()
{
	float* const qg = qcvm->globals;
	qc::ad_Wiz_FastFire ();
	QCPP_DONEG ();
}
void ad_Wiz_StartFast ()
{
	float* const qg = qcvm->globals;
	qc::ad_Wiz_StartFast (game::self ());
	QCPP_DONEG ();
}
void ad_wiz_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_wiz_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_wiz_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_wiz_die ();
	QCPP_DONEG ();
}
void ad_monster_wizard ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_wizard ();
	QCPP_DONEG ();
}
void ad_monster_nourminion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_nourminion ();
	QCPP_DONEG ();
}
void ad_setup_wizard ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_wizard ();
	QCPP_DONEG ();
}
void ad_minion_wizard ()
{
	float* const qg = qcvm->globals;
	qc::ad_minion_wizard (QV (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct
