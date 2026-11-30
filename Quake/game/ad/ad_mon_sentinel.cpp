// ad_mon_sentinel.cpp -- the game code of QuakeC's ad/ad_mon_sentinel.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_sentinel.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_sent_update = 17055;
constexpr int ad_sent_stand = 17056;
constexpr int ad_sent_walk = 17057;
constexpr int ad_sent_run = 17058;
constexpr int ad_sent_attack = 17059;
constexpr int ad_sent_inpain = 17060;
constexpr int ad_sent_pain = 17061;
constexpr int ad_sent_die = 17062;
constexpr int ad_monster_sentinel = 17063;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_sentinel.qc:43
void ad_sent_update ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_update, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_idletimer < time) ad_monster_idle_sound();
	if (E(G->self)->ad_idletimer < G->time)
	{
		qc::ad_monster_idle_sound();
	}
	// self.frame = $idle1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, E(G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 9.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 581579);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// self.think = ad_sent_update;
	game::self ().set (&qfields::think, G->ad_sent_update);
	// if (self.ad_attack_timer == ad_SENT_STAND) {
	if (E(G->self)->ad_attack_timer == G->cVR_OffHand)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_FLY;
		game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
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
				game::self ().set (&qfields::ad_attack_finished, G->time + 2.0f);
				// if (self.lip < 1) self.lip = 1;
				if (E(G->self)->lip < 1.0f)
				{
					game::self ().set (&qfields::lip, 1.0f);
					// else self.lip = -1;
				}
				else
				{
					game::self ().set (&qfields::lip, -1.0f);
					// self.velocity_z = 2 * self.lip;
				}
				QSETF(G->self, fld::velocity_z, 581613, 2.0f * E(G->self)->lip);
			}
			// ad_ai_stand();
		}
		qc::ad_ai_stand();
		// };
		return;
	}
	// else if (self.ad_attack_timer == ad_SENT_WALK) {
	if (E(G->self)->ad_attack_timer == G->TRUE_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_ai_walk(8);
		qc::ad_ai_walk(8.0f);
		// };
		return;
	}
	// else if (self.ad_attack_timer == ad_SENT_RUN) {
	if (E(G->self)->ad_attack_timer == G->VR_ATT_DAGGER_)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_STEP;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (ad_visible(self.enemy)) {
		t0 = qc::ad_visible(QI(E(G->self)->enemy.bits ())) != 0.0f;
		if (QI(t0))
		{
			// self.ad_movespeed = -1;
			game::self ().set (&qfields::ad_movespeed, -1.0f);
			// ad_ai_run(0);
			qc::ad_ai_run(0.0f);
			// };
			return;
		}
		// self.ad_movespeed = 1;
		game::self ().set (&qfields::ad_movespeed, 1.0f);
		// ad_ai_run(8);
		qc::ad_ai_run(8.0f);
	}
	// };
}

// ad/ad_mon_sentinel.qc:102
void ad_sent_stand ()
{
	const FnFrame frame (fnum::ad_sent_stand, 3);
	// void() ad_sent_stand = { self.ad_attack_timer = ad_SENT_STAND; ad_sent_update(); };
	game::self ().set (&qfields::ad_attack_timer, 0.0f);
	qc::ad_sent_update();
}

// ad/ad_mon_sentinel.qc:103
void ad_sent_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_walk, 3);
	// void() ad_sent_walk = { self.ad_attack_timer = ad_SENT_WALK; ad_sent_update(); };
	game::self ().set (&qfields::ad_attack_timer, G->TRUE_);
	qc::ad_sent_update();
}

// ad/ad_mon_sentinel.qc:104
void ad_sent_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_run, 3);
	// void() ad_sent_run = { self.ad_attack_timer = ad_SENT_RUN; ad_sent_update(); };
	game::self ().set (&qfields::ad_attack_timer, G->VR_ATT_DAGGER_);
	qc::ad_sent_update();
}

// ad/ad_mon_sentinel.qc:110
void ad_sent_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_attack, 7);
	const Ent self = game::self ();
	int t0, t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// self.think = ad_sent_run;
	self.set (&qfields::think, G->ad_sent_run);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 581663);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if (self.enemy && self.health > 0) {
	t0 = self->enemy.ofs ();
	if (t0)
	{
		t1 = QI(self->health > 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 12', ad_FALSE) ) return;
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		t0 = QI(qc::ad_visxray(QI(F(OFS_RETURN)), self->ad_attack_offset, glm::vec3(0.0f, 0.0f, 12.0f), G->cVR_OffHand));
		if (!t0)
		{
			return;
		}
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, self->angles);
		// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
		v0 = self->origin;
		ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
		// ad_dir = ad_SUB_orgEnemyTarget() + '0 0 12';
		ad_dir = qc::ad_SUB_orgEnemyTarget() + glm::vec3(0.0f, 0.0f, 12.0f);
		// ad_vec = normalize(ad_dir - ad_org);
		ad_vec = qbi::normalize(ad_dir - ad_org);
		// self.ad_attack_speed = ad_SPEED_SENTPROJ + (ad_skill * ad_SPEED_SENTPROJSKILL);
		self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
		// if (self.spawnflags & ad_MON_SENTINEL_NAIL) {
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// if (random() < 0.2) sound (self, ad_CHAN_WEAPON, "sentinel/nail.wav", 1, ad_ATTN_NORM);
			t0 = QI(qbi::random() < 0.200000003f);
			if (t0)
			{
				qc::sound(G->self.ofs (), G->TRUE_, QSTR(69477, "sentinel/nail.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_WEAPON, "weapons/rocket1i.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self.ofs (), G->TRUE_, QSTR(56741, "weapons/rocket1i.wav"), 1.0f, G->TRUE_);
				// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_MONNG, self.ad_attack_speed);
			}
			qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_MONNG, self->ad_attack_speed);
			// };
			return;
		}
		// if (random() < 0.2) sound (self, ad_CHAN_WEAPON, "sentinel/laser.wav", 1, ad_ATTN_NORM);
		t0 = QI(qbi::random() < 0.200000003f);
		if (t0)
		{
			qc::sound(G->self.ofs (), G->TRUE_, QSTR(69478, "sentinel/laser.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
			// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
		}
		qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
	}
	// };
}

// ad/ad_mon_sentinel.qc:152
void ad_sent_inpain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_inpain, 7);
	const Ent self = game::self ();
	float t0;
	// self.frame = $pain1 + self.ad_inpain;
	self.set (&qfields::frame, 10.0f + self->ad_inpain);
	// ad_ai_backface(5-self.ad_inpain);
	qc::ad_ai_backface(5.0f - self->ad_inpain);
	// self.think = ad_sent_inpain;
	self.set (&qfields::think, G->ad_sent_inpain);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_inpain ==  0) {
	if (self->ad_inpain == 0.0f)
	{
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(self->origin, 10.0f + t0, 16.0f, G->TRUE_);
		// else if (self.ad_inpain >= 5) {
	}
	else if (self->ad_inpain >= 5.0f)
	{
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.ad_inpain = self.ad_inpain + 1;
	self.set (&qfields::ad_inpain, self->ad_inpain + 1.0f);
	// };
}

// ad/ad_mon_sentinel.qc:178
void ad_sent_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
	// self.ad_inpain = 0;
	self.set (&qfields::ad_inpain, 0.0f);
	// ad_sent_inpain();
	qc::ad_sent_inpain();
	// };
}

// ad/ad_mon_sentinel.qc:194
void ad_sent_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sent_die, 1);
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
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(E(G->self)->ad_death_sound.bits ()));
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self.ofs ());
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// ad_ThrowGib(4, 2 + rint(random()*4));
	t0 = 2.0f + qbi::rint(qbi::random() * 4.0f);
	qc::ad_ThrowGib(4.0f, t0);
	// ad_ThrowGib(5, 1);
	qc::ad_ThrowGib(5.0f, 1.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 2 + rint(random()*2));
	t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(11.0f, t0);
	// ad_ThrowGib(12, 2 + rint(random()*2));
	t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(12.0f, t0);
	// };
}

// ad/ad_mon_sentinel.qc:223
void ad_monster_sentinel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sentinel, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_sentinel.mdl";  // AD naming
	self.set (&qfields::mdl, game::Str (QSTR(69479, "progs/mon_sentinel.mdl")));
	// self.ad_gib1mdl = "progs/gib_metal1.mdl";  // Breakable metal
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69037, "progs/gib_metal1.mdl")));
	// self.ad_gib2mdl = "progs/gib_metal3.mdl";  // Breakable metal
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69038, "progs/gib_metal3.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_gib1mdl);    // Generic metal1_2
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);    // Generic metal1_2
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// self.ad_idle_sound = "sentinel/widle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69480, "sentinel/widle1.wav")));
	// self.ad_idle_sound2 = "sentinel/widle2.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69481, "sentinel/widle2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_model (ad_MODEL_PROJ_LASER);   // Copy of enforcer laser
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
	// precache_sound("sentinel/laser.wav");  // Unique laser fire
	QBUILTIN(qb::precache_sound, QSTR(69478, "sentinel/laser.wav"));
	// precache_sound (ad_SOUND_LASER_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
	// precache_sound (ad_SOUND_LASER_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	// if (self.spawnflags & ad_MON_SENTINEL_NAIL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_exactskin = 1;      // Nail version
		self.set (&qfields::ad_exactskin, 1.0f);
		// precache_model (ad_MODEL_PROJ_NGRED);  // Copy of freddie nails
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NGRED);
		// precache_sound("weapons/rocket1i.wav");
		QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
		// precache_sound("sentinel/nail.wav"); // Unique nail fire
		QBUILTIN(qb::precache_sound, QSTR(69477, "sentinel/nail.wav"));
	}
	// self.ad_pain_sound = "sentinel/wpain.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69482, "sentinel/wpain.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// self.ad_death_sound = "jim/explode_major.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(69240, "jim/explode_major.wav")));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// self.ad_sight_sound = "sentinel/wsight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69483, "sentinel/wsight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 75;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 75.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Sometimes flinch
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// if (self.height == 0) self.height = 32; // Custom height
	if (self->height == 0.0f)
	{
		self.set (&qfields::height, 32.0f);
	}
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_walkframe = 0;     // Reset frame counter
	self.set (&qfields::ad_walkframe, 0.0f);
	// self.ad_attack_offset = '0 0 14';  // front/middle of body
	self.set (&qfields::ad_attack_offset, glm::vec3(0.0f, 0.0f, 14.0f));
	// self.ad_sight_nofront = ad_TRUE;   // Has no front facing
	self.set (&qfields::ad_sight_nofront, G->TRUE_);
	// self.ad_deathstring = " was scorched by a Sentinel\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69484, " was scorched by a Sentinel\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SentinelCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_SentinelCheckAttack);
	// self.ad_th_stand = ad_sent_stand;
	self.set (&qfields::ad_th_stand, G->ad_sent_stand);
	// self.ad_th_walk = ad_sent_walk;
	self.set (&qfields::ad_th_walk, G->ad_sent_walk);
	// self.ad_th_run = ad_sent_run;
	self.set (&qfields::ad_th_run, G->ad_sent_run);
	// self.ad_th_missile = ad_sent_attack;
	self.set (&qfields::ad_th_missile, G->ad_sent_attack);
	// self.ad_th_pain = ad_sent_pain;
	self.set (&qfields::ad_th_pain, G->ad_sent_pain);
	// self.ad_th_die = ad_sent_die;
	self.set (&qfields::ad_th_die, G->ad_sent_die);
	// self.ad_classtype = ad_CT_MONSENTINEL;
	self.set (&qfields::ad_classtype, G->ad_CT_MONSENTINEL);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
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
