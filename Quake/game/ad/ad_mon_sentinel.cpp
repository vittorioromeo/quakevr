// ad_mon_sentinel.cpp -- the game code of QuakeC's ad/ad_mon_sentinel.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_attack_finished = 3034;
constexpr int lip = 528;
constexpr int velocity_z = 18;
constexpr int ad_movespeed = 3089;
constexpr int ad_attack_timer = 3424;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_inpain = 3065;
constexpr int velocity = 16;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_gibtype = 3819;
constexpr int mdl = 496;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_exactskin = 3383;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int ad_poisonous = 3098;
constexpr int height = 536;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_attack_offset = 3428;
constexpr int ad_sight_nofront = 3517;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_sentinel.qc:43
void ad_sent_update ()
{
	QCPP_ENTERF(17055, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_idletimer < time) ad_monster_idle_sound();
	if (E(G->self)->ad_idletimer < G->time)
	{
		qc::ad_monster_idle_sound();
	}
	// self.frame = $idle1 + self.ad_walkframe;
	QSETF(G->self, fld::frame, 581567, E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 581571, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 9.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 581576, 0.0f);
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 581579);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_sent_update;
	QSETI(G->self, fld::think, 581581, G->ad_sent_update);
	// if (self.ad_attack_timer == ad_SENT_STAND) {
	if (E(G->self)->ad_attack_timer == G->cVR_OffHand)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 581586, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_FLY;
		QSETF(G->self, fld::movetype, 581588, G->AID_LAVA_NAILS_);
		// if (self.velocity_x == 0 && self.velocity_y == 0) {
		t0 = E(G->self)->velocity.x == 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->velocity.y == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// if (self.ad_attack_finished < time) {
			if (E(G->self)->ad_attack_finished < G->time)
			{
				// self.ad_attack_finished = time + 2;
				QSETF(G->self, fld::ad_attack_finished, 581601, G->time + 2.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E(G->self)->lip < 1.0f)
				{
					QSETF(G->self, fld::lip, 581606, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					QSETF(G->self, fld::lip, 581609, -1.0f);
					// self.velocity_z = 2 * self.lip;
				}
				QSETF(G->self, fld::velocity_z, 581613, 2.0f * E(G->self)->lip);
			}
			// ad_ai_stand();
		}
		qc::ad_ai_stand();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_attack_timer == ad_SENT_WALK) {
	if (E(G->self)->ad_attack_timer == G->TRUE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 581620, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 581622, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_ai_walk(8);
		qc::ad_ai_walk(8.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_attack_timer == ad_SENT_RUN) {
	if (E(G->self)->ad_attack_timer == G->VR_ATT_DAGGER_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 581630, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 581632, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (ad_visible(self.enemy)) {
		t0 = qc::ad_visible(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t0))
		{
			// self.ad_movespeed = -1;
			QSETF(G->self, fld::ad_movespeed, 581638, -1.0f);
			// ad_ai_run(0);
			qc::ad_ai_run(0.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// self.ad_movespeed = 1;
		QSETF(G->self, fld::ad_movespeed, 581643, 1.0f);
		// ad_ai_run(8);
		qc::ad_ai_run(8.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:102
void ad_sent_stand ()
{
	QCPP_ENTERF(17056, 3);
	// void() ad_sent_stand = { self.ad_attack_timer = ad_SENT_STAND; ad_sent_update(); };
	QSETF(G->self, fld::ad_attack_timer, 581648, 0.0f);
	qc::ad_sent_update();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:103
void ad_sent_walk ()
{
	QCPP_ENTERF(17057, 3);
	// void() ad_sent_walk = { self.ad_attack_timer = ad_SENT_WALK; ad_sent_update(); };
	QSETF(G->self, fld::ad_attack_timer, 581652, G->TRUE_);
	qc::ad_sent_update();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:104
void ad_sent_run ()
{
	QCPP_ENTERF(17058, 3);
	// void() ad_sent_run = { self.ad_attack_timer = ad_SENT_RUN; ad_sent_update(); };
	QSETF(G->self, fld::ad_attack_timer, 581656, G->VR_ATT_DAGGER_);
	qc::ad_sent_update();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:110
void ad_sent_attack ()
{
	QCPP_ENTERF(17059, 7);
	int t0, t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// self.think = ad_sent_run;
	QSETI(G->self, fld::think, 581660, G->ad_sent_run);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 581663);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if (self.enemy && self.health > 0) {
	t0 = E(G->self)->enemy;
	if (t0)
	{
		t1 = QI(E(G->self)->health > 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 12', ad_FALSE) ) return;
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = QI(qc::ad_visxray(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 12.0f), G->cVR_OffHand));
		if (!t0)
		{
			QCPP_LEAVE(); return;
		}
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		QSETF(G->self, fld::effects, 581682, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
		v0 = E(G->self)->origin;
		ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
		// ad_dir = ad_SUB_orgEnemyTarget() + '0 0 12';
		ad_dir = qc::ad_SUB_orgEnemyTarget() + glm::vec3(0.0f, 0.0f, 12.0f);
		// ad_vec = normalize(ad_dir - ad_org);
		ad_vec = qbi::normalize(ad_dir - ad_org);
		// self.ad_attack_speed = ad_SPEED_SENTPROJ + (ad_skill * ad_SPEED_SENTPROJSKILL);
		QSETF(G->self, fld::ad_attack_speed, 581697, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
		// if (self.spawnflags & ad_MON_SENTINEL_NAIL) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// if (random() < 0.2) sound (self, ad_CHAN_WEAPON, "sentinel/nail.wav", 1, ad_ATTN_NORM);
			t0 = QI(qbi::random() < 0.200000003f);
			if (t0)
			{
				qc::sound(G->self, G->TRUE_, QSTR(69477, "sentinel/nail.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_WEAPON, "weapons/rocket1i.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->TRUE_, QSTR(56741, "weapons/rocket1i.wav"), 1.0f, G->TRUE_);
				// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_MONNG, self.ad_attack_speed);
			}
			qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_MONNG, E(G->self)->ad_attack_speed);
			// };
			QCPP_LEAVE(); return;
		}
		// if (random() < 0.2) sound (self, ad_CHAN_WEAPON, "sentinel/laser.wav", 1, ad_ATTN_NORM);
		t0 = QI(qbi::random() < 0.200000003f);
		if (t0)
		{
			qc::sound(G->self, G->TRUE_, QSTR(69478, "sentinel/laser.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
			// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
		}
		qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:152
void ad_sent_inpain ()
{
	QCPP_ENTERF(17060, 7);
	float t0;
	// self.frame = $pain1 + self.ad_inpain;
	QSETF(G->self, fld::frame, 581749, 10.0f + E(G->self)->ad_inpain);
	// ad_ai_backface(5-self.ad_inpain);
	qc::ad_ai_backface(5.0f - E(G->self)->ad_inpain);
	// self.think = ad_sent_inpain;
	QSETI(G->self, fld::think, 581754, G->ad_sent_inpain);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 581757, G->time + 0.100000001f);
	// if (self.ad_inpain ==  0) {
	if (E(G->self)->ad_inpain == 0.0f)
	{
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(E(G->self)->origin, 10.0f + t0, 16.0f, G->TRUE_);
		// else if (self.ad_inpain >= 5) {
	}
	else if (E(G->self)->ad_inpain >= 5.0f)
	{
		// self.think = self.ad_th_run;
		QSETI(G->self, fld::think, 581775, E(G->self)->ad_th_run);
	}
	// self.ad_inpain = self.ad_inpain + 1;
	QSETF(G->self, fld::ad_inpain, 581779, E(G->self)->ad_inpain + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:178
void ad_sent_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(17061, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 581785, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 581787, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 581789, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
	// self.ad_inpain = 0;
	QSETF(G->self, fld::ad_inpain, 581797, 0.0f);
	// ad_sent_inpain();
	qc::ad_sent_inpain();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:194
void ad_sent_die ()
{
	QCPP_ENTERF(17062, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = qbi::random() * 10.0f;
	qc::ad_particle_dust(E(G->self)->origin, 10.0f + t0, 16.0f, G->TRUE_);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 50.0f, 150.0f);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(QF(E(G->self)->ad_death_sound)));
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 581826, G->CONTENT_WATER_);
	// self.health = -100;
	QSETF(G->self, fld::health, 581828, -100.0f);
	// ad_ThrowGib(4, 2 + rint(random()*4));
	t0 = 2.0f + qbi::rint(qbi::random() * 4.0f);
	qc::ad_ThrowGib(4.0f, t0);
	// ad_ThrowGib(5, 1);
	qc::ad_ThrowGib(5.0f, 1.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	QSETF(G->self, fld::ad_gibtype, 581840, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 2 + rint(random()*2));
	t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(11.0f, t0);
	// ad_ThrowGib(12, 2 + rint(random()*2));
	t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(12.0f, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_sentinel.qc:223
void ad_monster_sentinel ()
{
	QCPP_ENTERF(17063, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_sentinel.mdl";  // AD naming
	QSETI(G->self, fld::mdl, 581861, QSTR(69479, "progs/mon_sentinel.mdl"));
	// self.ad_gib1mdl = "progs/gib_metal1.mdl";  // Breakable metal
	QSETI(G->self, fld::ad_gib1mdl, 581863, QSTR(69037, "progs/gib_metal1.mdl"));
	// self.ad_gib2mdl = "progs/gib_metal3.mdl";  // Breakable metal
	QSETI(G->self, fld::ad_gib2mdl, 581865, QSTR(69038, "progs/gib_metal3.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_gib1mdl);    // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);    // Generic metal1_2
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// self.ad_idle_sound = "sentinel/widle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 581873, QSTR(69480, "sentinel/widle1.wav"));
	// self.ad_idle_sound2 = "sentinel/widle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 581875, QSTR(69481, "sentinel/widle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_model (ad_MODEL_PROJ_LASER);   // Copy of enforcer laser
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
	// precache_sound("sentinel/laser.wav");  // Unique laser fire
	QBUILTIN(qb::precache_sound, QSTR(69478, "sentinel/laser.wav"));
	// precache_sound (ad_SOUND_LASER_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
	// precache_sound (ad_SOUND_LASER_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	// if (self.spawnflags & ad_MON_SENTINEL_NAIL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_exactskin = 1;      // Nail version
		QSETF(G->self, fld::ad_exactskin, 581893, 1.0f);
		// precache_model (ad_MODEL_PROJ_NGRED);  // Copy of freddie nails
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NGRED);
		// precache_sound("weapons/rocket1i.wav");
		QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
		// precache_sound("sentinel/nail.wav"); // Unique nail fire
		QBUILTIN(qb::precache_sound, QSTR(69477, "sentinel/nail.wav"));
	}
	// self.ad_pain_sound = "sentinel/wpain.wav";
	QSETI(G->self, fld::ad_pain_sound, 581901, QSTR(69482, "sentinel/wpain.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "jim/explode_major.wav";
	QSETI(G->self, fld::ad_death_sound, 581905, QSTR(69240, "jim/explode_major.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.ad_sight_sound = "sentinel/wsight.wav";
	QSETI(G->self, fld::ad_sight_sound, 581909, QSTR(69483, "sentinel/wsight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 581913, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 581915, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 581920, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 75;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 581925, 75.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	QSETF(G->self, fld::ad_gibhealth, 581927, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 581929, 0.0f);
	// self.ad_pain_flinch = 30;    // Sometimes flinch
	QSETF(G->self, fld::ad_pain_flinch, 581931, 30.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	QSETF(G->self, fld::ad_steptype, 581933, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 581935, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 581937, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 581939, 0.0f);
	// if (self.height == 0) self.height = 32; // Custom height
	if (E(G->self)->height == 0.0f)
	{
		QSETF(G->self, fld::height, 581944, 32.0f);
	}
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 581946, G->TRUE_);
	// self.ad_walkframe = 0;     // Reset frame counter
	QSETF(G->self, fld::ad_walkframe, 581948, 0.0f);
	// self.ad_attack_offset = '0 0 14';  // front/middle of body
	QSETV3(G->self, fld::ad_attack_offset, 581950, glm::vec3(0.0f, 0.0f, 14.0f));
	// self.ad_sight_nofront = ad_TRUE;   // Has no front facing
	QSETF(G->self, fld::ad_sight_nofront, 581952, G->TRUE_);
	// self.ad_deathstring = " was scorched by a Sentinel\n";
	QSETI(G->self, fld::ad_deathstring, 581954, QSTR(69484, " was scorched by a Sentinel\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 581956, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 581958, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 581960, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 581962, 0.0f);
	// self.ad_th_checkattack = ad_SentinelCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 581964, G->ad_SentinelCheckAttack);
	// self.ad_th_stand = ad_sent_stand;
	QSETI(G->self, fld::ad_th_stand, 581966, G->ad_sent_stand);
	// self.ad_th_walk = ad_sent_walk;
	QSETI(G->self, fld::ad_th_walk, 581968, G->ad_sent_walk);
	// self.ad_th_run = ad_sent_run;
	QSETI(G->self, fld::ad_th_run, 581970, G->ad_sent_run);
	// self.ad_th_missile = ad_sent_attack;
	QSETI(G->self, fld::ad_th_missile, 581972, G->ad_sent_attack);
	// self.ad_th_pain = ad_sent_pain;
	QSETI(G->self, fld::ad_th_pain, 581974, G->ad_sent_pain);
	// self.ad_th_die = ad_sent_die;
	QSETI(G->self, fld::ad_th_die, 581976, G->ad_sent_die);
	// self.ad_classtype = ad_CT_MONSENTINEL;
	QSETF(G->self, fld::ad_classtype, 581978, G->ad_CT_MONSENTINEL);
	// self.ad_classgroup = ad_CG_ROBOT;
	QSETF(G->self, fld::ad_classgroup, 581980, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	QSETF(G->self, fld::ad_classmove, 581982, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_sent_update ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_update ();
	QCPP_DONEG();
}
void ad_sent_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_stand ();
	QCPP_DONEG();
}
void ad_sent_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_walk ();
	QCPP_DONEG();
}
void ad_sent_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_run ();
	QCPP_DONEG();
}
void ad_sent_attack ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_attack ();
	QCPP_DONEG();
}
void ad_sent_inpain ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_inpain ();
	QCPP_DONEG();
}
void ad_sent_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_sent_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_sent_die ();
	QCPP_DONEG();
}
void ad_monster_sentinel ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_sentinel ();
	QCPP_DONEG();
}
} // namespace qct
