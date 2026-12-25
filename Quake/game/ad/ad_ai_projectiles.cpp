// ad_ai_projectiles.cpp -- the game code of QuakeC's ad/ad_ai_projectiles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/weapons.h"
#include "gview/ad/ad_ai_projectiles.h"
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
constexpr int dmg = 518;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int avelocity = 22;
constexpr int pos1 = 530;
constexpr int angles_y = 20;
constexpr int volume = 540;
constexpr int ad_pos3 = 3075;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_Particle_Bullet = 10230;
constexpr int ad_Touch_Bullet = 10231;
constexpr int ad_Launch_Bullet = 10232;
constexpr int ad_Launch_Shells = 10233;
constexpr int ad_Particle_Plasma = 10234;
constexpr int ad_Touch_PlasmaProjectile = 10235;
constexpr int ad_launch_plasma = 10236;
constexpr int ad_Think_Projectile = 10237;
constexpr int ad_Touch_Projectile = 10238;
constexpr int ad_launch_projectile = 10239;
constexpr int ad_Touch_HomingMissile = 10240;
constexpr int ad_ShalMissileTouch = 10241;
constexpr int ad_Steer_HomingMissile = 10242;
constexpr int ad_Launch_HomingMissile = 10243;
constexpr int ad_Touch_Missile = 10244;
constexpr int ad_Puff_Missile = 10245;
constexpr int ad_T_MissileTouch = 10246;
constexpr int ad_Steer_LimitedMissile = 10247;
constexpr int ad_Launch_Missile = 10248;
constexpr int ad_Explode_Grenade = 10249;
constexpr int ad_Touch_Grenade = 10250;
constexpr int ad_maphack_grenade = 10251;
constexpr int ad_GrenadeTouch = 10254;
constexpr int ad_Launch_Grenade = 10255;
constexpr int ad_MonsterGrenadeSound = 10256;
constexpr int ad_MonsterGrenadeSpeed = 10257;
constexpr int ad_MonsterFireGrenade = 10258;
constexpr int ad_Touch_ShellCasing = 10259;
constexpr int ad_Launch_ShellCasing = 10260;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boglord_slime_explode_wav {67649}; // "boglord/slime_explode.wav"
constexpr game::StrImm chthon_bounce_wav {67666}; // "chthon/bounce.wav"
constexpr game::StrImm deflector_rocket_hit_wav {67656}; // "deflector/rocket_hit.wav"
constexpr game::StrImm dguard_hit_wav {67646}; // "dguard/hit.wav"
constexpr game::StrImm drole_r_explode_wav {67647}; // "drole/r_explode.wav"
constexpr game::StrImm eidolon_rock_hit1_wav {67652}; // "eidolon/rock_hit1.wav"
constexpr game::StrImm eidolon_rock_hit2_wav {67653}; // "eidolon/rock_hit2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm golem_iceshard_impact_wav {67654}; // "golem/iceshard_impact.wav"
constexpr game::StrImm jim_rocket_hit_wav {67650}; // "jim/rocket_hit.wav"
constexpr game::StrImm judge_magic_hit_wav {67657}; // "judge/magic_hit.wav"
constexpr game::StrImm mammoth_rocket_hit_wav {67658}; // "mammoth/rocket_hit.wav"
constexpr game::StrImm nour_bounce_wav {67665}; // "nour/bounce.wav"
constexpr game::StrImm nour_explode2_wav {67661}; // "nour/explode2.wav"
constexpr game::StrImm proj_bullet {67631}; // "proj_bullet"
constexpr game::StrImm proj_grenade {67662}; // "proj_grenade"
constexpr game::StrImm proj_nail {67644}; // "proj_nail"
constexpr game::StrImm proj_plasma {67635}; // "proj_plasma"
constexpr game::StrImm proj_rocket {67645}; // "proj_rocket"
constexpr game::StrImm seeker_rocket_hit_wav {67651}; // "seeker/rocket_hit.wav"
constexpr game::StrImm shalrath_bounce_wav {67664}; // "shalrath/bounce.wav"
constexpr game::StrImm shub_bounce_wav {67667}; // "shub/bounce.wav"
constexpr game::StrImm soldier_rocket_hit_wav {67655}; // "soldier/rocket_hit.wav"
constexpr game::StrImm spider_miss_wav {67638}; // "spider/miss.wav"
constexpr game::StrImm swampling_miss_wav {67639}; // "swampling/miss.wav"
constexpr game::StrImm sweeper_mine_fire_wav {67660}; // "sweeper/mine_fire.wav"
constexpr game::StrImm sweeper_mine_hit_wav {67659}; // "sweeper/mine_hit.wav"
constexpr game::StrImm voreling_miss_wav {67640}; // "voreling/miss.wav"
constexpr game::StrImm weapons_bolt_hit1_wav {67636}; // "weapons/bolt_hit1.wav"
constexpr game::StrImm weapons_bolt_hit2_wav {67642}; // "weapons/bolt_hit2.wav"
constexpr game::StrImm weapons_bolt_hit3_wav {67643}; // "weapons/bolt_hit3.wav"
constexpr game::StrImm weapons_bolt_hit4_wav {67637}; // "weapons/bolt_hit4.wav"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_gl_loadshort_wav {67668}; // "weapons/gl_loadshort.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_ric2_wav {56972}; // "weapons/ric2.wav"
constexpr game::StrImm weapons_ric3_wav {56973}; // "weapons/ric3.wav"
constexpr game::StrImm weapons_shellc_wav {67669}; // "weapons/shellc.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm wraith_bounce_wav {67663}; // "wraith/bounce.wav"
constexpr game::StrImm xmas_elf_miss_wav {67641}; // "xmas/elf/miss.wav"
constexpr game::StrImm xmas_raindeer_hit_wav {67648}; // "xmas/raindeer/hit.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_ai_projectiles.qc:58
void ad_Particle_Bullet (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Particle_Bullet);
	float t0;
	glm::vec3 v0;
	// if (self.waitmin > time) return;
	if (self->waitmin > G->time)
	{
		return;
	}
	// if (self.delay < time) ad_entity_remove(self, 1);
	if (self->delay < G->time)
	{
		qc::ad_entity_remove (self, 1.0f);
		// };
		return;
	}
	// if (random() < 0.5) {
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// self.oldorigin = ad_crandom() * '1 1 1';
		v0 = qc::ad_crandom () * glm::vec3 (1.0f, 1.0f, 1.0f);
		self.set (&qfields::oldorigin, v0);
		// if (random() < 0.8) self.lip = rint(random()*4);
		t0 = qbi::random () < 0.800000012f;
		if (QI (t0))
		{
			self.set (&qfields::lip, qbi::rint (qbi::random () * 4.0f));
			// else self.lip = 112 + rint(random()*4);
		}
		else
		{
			t0 = 112.0f + qbi::rint (qbi::random () * 4.0f);
			self.set (&qfields::lip, t0);
			// particle (self.origin, self.oldorigin, self.lip, 1 + rint(random()*2));
		}
		t0 = 1.0f + qbi::rint (qbi::random () * 2.0f);
		bi::particle (self->origin, self->oldorigin, self->lip, t0);
	}
	// self.think = ad_Particle_Bullet;
	self.set (&qfields::think, G->ad_Particle_Bullet);
	// self.nextthink = time + self.speed;
	self.set (&qfields::nextthink, G->time + self->speed);
	// };
}

// ad/ad_ai_projectiles.qc:76
void ad_Touch_Bullet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Bullet);
	float t0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t0))
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (self.waitmin > time) return;   // bullet touch has been disabled
	if (E (G->self)->waitmin > G->time)
	{
		return;
	}
	// VR_AD_PelletPrepare(self);
	qc::VR_AD_PelletPrepare (G->self);
	// ad_entity_remove(self, 1);      // Setup bullet for removal
	qc::ad_entity_remove (G->self, 1.0f);
	if (qc::VR_AD_PelletOnWeapon (G->self, G->other))
	{
		return; // (a weapon in an armed one's hands on its way: stopped there)
	}
	// if (other.takedamage) {
	if (E (G->other)->takedamage != 0.0f)
	{
		// if (self.ad_classtype == ad_CT_PROJ_TRACEPART) self.dmg = 0;
		if (E (G->self)->ad_classtype == G->ad_CT_PROJ_TRACEPART)
		{
			game::self ().set (&qfields::dmg, 0.0f);
			// else if (self.ad_classtype == ad_CT_PROJ_TRACE) self.dmg = 0;
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_TRACE)
		{
			game::self ().set (&qfields::dmg, 0.0f);
			// else self.dmg = ad_DAMAGE_PSHELL * VR_AD_PelletDamage(self);
		}
		else
		{
			F (OFS_RETURN) = qc::VR_AD_PelletDamage (G->self);
			game::self ().set (&qfields::dmg, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ * F (OFS_RETURN));
			// if (ad_ai_immunebreakable(self.owner, other)) {
		}
		t0 = qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f;
		if (QI (t0))
		{
			// self.dmg = 0;
			game::self ().set (&qfields::dmg, 0.0f);
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
			qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			// else if (other.ad_resist_shells != 0) {
		}
		else if (E (G->other)->ad_resist_shells != 0.0f)
		{
			// self.dmg = ad_Resist_Damage(other, ad_IT_SHELLS, self.dmg);
			F (OFS_RETURN) = qc::ad_Resist_Damage (G->other, G->QVR_VRBITS0_MAINHAND_RELOADING_, E (G->self)->dmg);
			game::self ().set (&qfields::dmg, F (OFS_RETURN));
			// ad_Resist_Shells(other, self.origin, self.velocity, self.dmg);
			qc::ad_Resist_Shells (G->other, E (G->self)->origin, E (G->self)->velocity, E (G->self)->dmg);
			// else {
			// if (other.flags & ad_FL_MONSTER) ad_spawn_touchblood (self, other, self.dmg*2);
		}
		else if ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg * 2.0f);
			// else ad_spawn_touchblood (self, other, self.dmg);
		}
		else
		{
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg);
			// if (self.dmg > 0) VR_AD_PelletHit(other, self, self.dmg);
		}
		if (!(E (G->self)->dmg > 0.0f))
		{
			return;
		}
		qc::VR_AD_PelletHit (G->other, G->self, E (G->self)->dmg);
		// };
		return;
	}
	// if (self.ad_classtype == ad_CT_PROJ_TRACE) {
	if (E (G->self)->ad_classtype == G->ad_CT_PROJ_TRACE)
	{
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.5) sound(self, ad_CHAN_VOICE, "weapons/tink1.wav", random()*0.5, ad_ATTN_LOW);
		if (E (G->self)->lip < 0.5f)
		{
			t0 = qbi::random () * 0.5f;
			qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_tink1_wav, t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.lip < 0.7) sound(self, ad_CHAN_VOICE, "weapons/ric2.wav", random()*0.5, ad_ATTN_LOW);
			return;
		}
		if (E (G->self)->lip < 0.699999988f)
		{
			t0 = qbi::random () * 0.5f;
			qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_ric2_wav, t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else sound(self, ad_CHAN_VOICE, "weapons/ric3.wav", random()*0.5, ad_ATTN_LOW);
			return;
		}
		t0 = qbi::random () * 0.5f;
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_ric3_wav, t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
	qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// };
}

// ad/ad_ai_projectiles.qc:153
void ad_Launch_Bullet (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Bullet);
	float t1;
	int t0;
	// ad_proj_speed = VR_AD_PelletSpeed(self, ad_proj_speed);
	ad_proj_speed = qc::VR_AD_PelletSpeed (self, ad_proj_speed);
	// ad_newmis = spawn();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.owner = self;
	G->ad_newmis.set (&qfields::owner, self);
	// ad_newmis.classname = "proj_bullet"; // obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_bullet);
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJSHELLS; // Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, G->ad_PARTICLE_STYLE_PENT);
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG || self.super_damage_finished > 0)
	t0 = QI ((float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_));
	t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t1 = self->super_damage_finished > 0.0f;
	}
	if (QF (t0) || t1)
	{
		// ad_newmis.weapon = ad_TRUE;
		G->ad_newmis.set (&qfields::weapon, G->TRUE_);
	}
	// if (self.ad_classtype == ad_CT_PLAYER) {
	if (self->ad_classtype == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Default = large collision
		}
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// ad_newmis.solid = ad_SOLID_BBOX;
	}
	G->ad_newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// ad_newmis.touch = ad_Touch_Bullet;     // touch function
	G->ad_newmis.set (&qfields::touch, G->ad_Touch_Bullet);
	// ad_newmis.waitmin = 0;        // Touch function active
	G->ad_newmis.set (&qfields::waitmin, 0.0f);
	// if (ad_proj_type == ad_CT_PROJ_TRACE || ad_proj_type == ad_CT_PROJ_TRACEPART) {
	if ((ad_proj_type == G->ad_CT_PROJ_TRACE) || (ad_proj_type == G->ad_CT_PROJ_TRACEPART))
	{
		// ad_newmis.delay = time + ad_LIFE_SHELLS;   // Maximum life time
		G->ad_newmis.set (&qfields::delay, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// if (self.weapon & ad_IT_SUPER_SHOTGUN) ad_newmis.count = 1;
		if ((float)((int)self->weapon & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			G->ad_newmis.set (&qfields::count, 1.0f);
			// else ad_newmis.count = 1 + rint(random()*2); // Default particles for SG
		}
		else
		{
			t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
			G->ad_newmis.set (&qfields::count, QF (t0));
			// ad_newmis.speed = 0.02;      // Next function interval (very high tick)
		}
		G->ad_newmis.set (&qfields::speed, 0.0199999996f);
		// ad_newmis.think = ad_Particle_Bullet;    // Particle trail
		G->ad_newmis.set (&qfields::think, G->ad_Particle_Bullet);
		// ad_newmis.nextthink = time + ad_newmis.speed;
		G->ad_newmis.set (&qfields::nextthink, G->time + E (G->ad_newmis)->speed);
		// else {
		// ad_newmis.think = ad_SUB_Remove;
	}
	else
	{
		G->ad_newmis.set (&qfields::think, G->ad_SUB_Remove);
		// ad_newmis.nextthink = time + ad_LIFE_SHELLS; // Stop projectile going forever
		G->ad_newmis.set (&qfields::nextthink, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// ad_newmis.mdl = ad_MODEL_PROJ_DIAM2;
	}
	G->ad_newmis.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_DIAM2));
	// setmodel(ad_newmis, ad_newmis.mdl);    // Diamond model
	bi::setmodel (G->ad_newmis, E (G->ad_newmis)->mdl);
	// ad_newmis.frame = random()*15;     // Full range of sizes
	t0 = QI (qbi::random () * 15.0f);
	G->ad_newmis.set (&qfields::frame, QF (t0));
	// ad_newmis.skin = 16 + random()*7;    // Bright colours
	t0 = QI (qbi::random () * 7.0f);
	G->ad_newmis.set (&qfields::skin, 16.0f + QF (t0));
	// ad_newmis.velocity = ad_dir * ad_proj_speed;   // Constant speed multiplier
	G->ad_newmis.set (&qfields::velocity, ad_dir * ad_proj_speed);
	// ad_newmis.angles = vectoangles(ad_dir);   // Create direction angle
	bi::vectoangles (ad_dir);
	QSETV3 (G->ad_newmis, fld::angles, 474832, QV (OFS_RETURN));
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN); // Zero size
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);     // Move to starting position
	bi::setorigin (G->ad_newmis, ad_org);
	// ad_newmis.avelocity = ad_vecrand(100,200,ad_FALSE);
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand));
	QSETV3 (G->ad_newmis, fld::avelocity, 474845, QV (OFS_RETURN));
	// VR_AD_PelletLaunch(ad_newmis);
	qc::VR_AD_PelletLaunch (G->ad_newmis);
	// };
}

// ad/ad_ai_projectiles.qc:212
void ad_Launch_Shells (Ent self, float ad_bullet_count, glm::vec3 ad_bullet_spread, float ad_bullet_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Shells);
	float ad_bullet_speed, ad_var_speed, t0;
	glm::vec3 ad_src_origin, ad_bullet_dir, ad_spread_dir, v0;
	// if (self.flags & ad_FL_CLIENT) {
	if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// makevectors(self.v_angle);
		bi::makevectors (self->v_angle);
		// ad_src_origin = self.origin + ad_attack_vector('10 0 8');
		v0 = self->origin;
		ad_src_origin = v0 + qc::ad_attack_vector (glm::vec3 (10.0f, 0.0f, 8.0f));
		// if (ad_bullet_type == ad_CT_PROJ_SG) ad_bullet_speed = ad_SPEED_PLAYERSG;
		if (ad_bullet_type == G->ad_CT_PROJ_SG)
		{
			ad_bullet_speed = G->VR_LEAN_RANGE_;
			// else ad_bullet_speed = ad_SPEED_PLAYERSSG;
		}
		else
		{
			ad_bullet_speed = G->CHARMED_RADIUS_;
			// if (ad_autoaim_cvar < 1) ad_bullet_dir = aim(self, ad_SPEED_PLAYAIM);
		}
		if (G->ad_autoaim_cvar < 1.0f)
		{
			ad_bullet_dir = qc::aim (self, G->ad_SPEED_PLAYAIM);
			// else ad_bullet_dir = normalize(v_forward * ad_bullet_speed);
		}
		else
		{
			ad_bullet_dir = qbi::normalize (G->v_forward * ad_bullet_speed);
			// else {
			// makevectors(self.angles);
		}
	}
	else
	{
		bi::makevectors (self->angles);
		// ad_src_origin = self.origin + ad_attack_vector(self.ad_attack_offset);
		v0 = self->origin;
		ad_src_origin = v0 + qc::ad_attack_vector (self->ad_attack_offset);
		// ad_bullet_speed = ad_SPEED_MONSG + (ad_skill*ad_SPEED_MONSGMULT);
		ad_bullet_speed = G->ad_DEF_GRAVITY + (G->ad_skill * G->MIN_CHARMER_DISTANCE_);
		// ad_bullet_dir = self.enemy.origin - self.enemy.velocity*0.2;
		v0 = E (self->enemy)->origin;
		ad_bullet_dir = v0 - (E (self->enemy)->velocity * 0.200000003f);
		// ad_bullet_dir = normalize (ad_bullet_dir - self.origin);
		ad_bullet_dir = qbi::normalize (ad_bullet_dir - self->origin);
		// ad_bullet_dir = VR_AimCone_Bend(ad_bullet_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
		ad_bullet_dir = qc::VR_AimCone_Bend (self, ad_bullet_dir, G->TRUE_);
		// ad_Launch_Bullet(ad_src_origin, ad_bullet_dir, ad_CT_PROJ_TRACE, ad_bullet_speed);
	}
	qc::ad_Launch_Bullet (self, ad_src_origin, ad_bullet_dir, G->ad_CT_PROJ_TRACE, ad_bullet_speed);
	// while (ad_bullet_count > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_bullet_count > 0.0f))
			break;
		// ad_var_speed = ad_crandom()*10 + ad_bullet_speed;  // Slight speed variance
		t0 = qc::ad_crandom () * 10.0f;
		ad_var_speed = t0 + ad_bullet_speed;
		// ad_spread_dir = ad_bullet_dir + (ad_crandom()*ad_bullet_spread_x) * v_right + (ad_crandom()*ad_bullet_spread_y) * v_up;
		t0 = qc::ad_crandom () * ad_bullet_spread.x;
		v0 = ad_bullet_dir + (t0 * G->v_right);
		t0 = qc::ad_crandom () * ad_bullet_spread.y;
		ad_spread_dir = v0 + (t0 * G->v_up);
		// ad_Launch_Bullet(ad_src_origin, ad_spread_dir, ad_bullet_type, ad_var_speed);
		qc::ad_Launch_Bullet (self, ad_src_origin, ad_spread_dir, ad_bullet_type, ad_var_speed);
		// ad_bullet_count = ad_bullet_count - 1;
		ad_bullet_count = ad_bullet_count - 1.0f;
	}
	// }
	// };
}

// ad/ad_ai_projectiles.qc:264
void ad_Particle_Plasma (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Particle_Plasma);
	float t0;
	glm::vec3 v0;
	// if (self.waitmin > time) return;
	if (self->waitmin > G->time)
	{
		return;
	}
	// if (self.ad_attack_finished < time) {ad_entity_remove(self, 0.1); return;}
	if (self->ad_attack_finished < G->time)
	{
		qc::ad_entity_remove (self, 0.100000001f);
		return;
	}
	// if (random() < 0.5 && !ad_ext_dppart) {
	t0 = qbi::random () < 0.5f;
	if (t0 && (!G->ad_ext_dppart))
	{
		// self.oldorigin = ad_crandom() * '1 1 1';
		v0 = qc::ad_crandom () * glm::vec3 (1.0f, 1.0f, 1.0f);
		self.set (&qfields::oldorigin, v0);
		// if (self.ad_poisonous) self.lip = 56 + rint(random()*8);
		if (self->ad_poisonous != 0.0f)
		{
			t0 = 56.0f + qbi::rint (qbi::random () * 8.0f);
			self.set (&qfields::lip, t0);
			// else self.lip = 40 + rint(random()*8);
		}
		else
		{
			t0 = 40.0f + qbi::rint (qbi::random () * 8.0f);
			self.set (&qfields::lip, t0);
			// particle (self.origin, self.oldorigin, self.lip, 4 + rint(random()*4));
		}
		t0 = 4.0f + qbi::rint (qbi::random () * 4.0f);
		bi::particle (self->origin, self->oldorigin, self->lip, t0);
		// if (self.ad_poisonous) self.lip = 182 + rint(random()*8);
		if (self->ad_poisonous != 0.0f)
		{
			t0 = 182.0f + qbi::rint (qbi::random () * 8.0f);
			self.set (&qfields::lip, t0);
			// else self.lip = 198 + rint(random()*4);
		}
		else
		{
			t0 = 198.0f + qbi::rint (qbi::random () * 4.0f);
			self.set (&qfields::lip, t0);
			// particle (self.origin, self.oldorigin, self.lip, 2 + rint(random()*2));
		}
		t0 = 2.0f + qbi::rint (qbi::random () * 2.0f);
		bi::particle (self->origin, self->oldorigin, self->lip, t0);
	}
	// if (self.ad_classproj == ad_CT_PLAYER) {
	if (self->ad_classproj == G->AID_PLASMA_)
	{
		// if (self.ad_pain_finished < time) {
		if (self->ad_pain_finished < G->time)
		{
			// self.frame = self.frame + 1;
			self.set (&qfields::frame, self->frame + 1.0f);
			// if (self.frame < 6) self.ad_pain_finished = time + 0.1;
			if (self->frame < 6.0f)
			{
				self.set (&qfields::ad_pain_finished, G->time + 0.100000001f);
				// else self.frame = 6;
			}
			else
			{
				self.set (&qfields::frame, 6.0f);
				// self.think = ad_Particle_Plasma;
			}
		}
	}
	self.set (&qfields::think, G->ad_Particle_Plasma);
	// self.nextthink = time + self.speed;
	self.set (&qfields::nextthink, G->time + self->speed);
	// };
}

// ad/ad_ai_projectiles.qc:298
void ad_Touch_PlasmaProjectile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_PlasmaProjectile);
	float t1;
	int ad_tself;
	glm::vec3 ad_org, ad_vec, ad_dir;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t1 = qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t1))
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (self.waitmin > time) return;   // plasma touch has been disabled
	if (E (G->self)->waitmin > G->time)
	{
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_LASER, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), G->VR_ATT_DAGGER_, 0.0f);
	// if (VR_ADGun_IsElectric(self)) VR_ADGun_BoltFx(self.origin, self.velocity, ad_TRUE);
	t1 = qc::VR_ADGun_IsElectric (G->self) != 0.0f;
	if (QI (t1))
	{
		qc::VR_ADGun_BoltFx (E (G->self)->origin, E (G->self)->velocity, G->TRUE_);
	}
	// if (self.ad_classproj == ad_CT_PLAYER) self.pos1 = ad_map_plasmagundmg;
	if (E (G->self)->ad_classproj == G->AID_PLASMA_)
	{
		game::self ().set (&qfields::pos1, G->ad_map_plasmagundmg);
		// else if (self.ad_classproj == ad_CT_REFLECTLIGHT) self.pos1 = ad_DAMAGE_PGREFLECT;
	}
	else if (E (G->self)->ad_classproj == G->ad_CT_REFLECTLIGHT)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGREFLECT);
		// else if (self.ad_classproj == ad_CT_REFLECTPLASMA) self.pos1 = ad_DAMAGE_PGREFLECT;
	}
	else if (E (G->self)->ad_classproj == G->ad_CT_REFLECTPLASMA)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGREFLECT);
		// else if (self.ad_classproj == ad_CT_SUMMONLIGHT) self.pos1 = ad_DAMAGE_PGSUMMON;
	}
	else if (E (G->self)->ad_classproj == G->ad_CT_SUMMONLIGHT)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGSUMMON);
		// else if (self.ad_classproj == ad_CT_MONMINOTAUR) self.pos1 = ad_DAMAGE_PGMINOTAUR;
	}
	else if (E (G->self)->ad_classproj == G->ad_CT_MONMINOTAUR)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGMINOTAUR);
		// else if (self.ad_classproj == ad_CT_MONGAUNT) self.pos1 = ad_DAMAGE_PGGAUNT;
	}
	else if (E (G->self)->ad_classproj == G->ad_CT_MONGAUNT)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGMINOTAUR);
		// else if (self.ad_classproj == ad_CT_MONTURRETB) self.pos1 = ad_DAMAGE_PGTURRETB;
	}
	else if (E (G->self)->ad_classproj == G->GH_BRAKE_)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGMINOTAUR);
		// else if (self.ad_classproj == ad_CT_MONFLOYD) self.pos1 = ad_DAMAGE_PGFLOYD;
	}
	else if (E (G->self)->ad_classproj == G->ad_CT_MONFLOYD)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGREFLECT);
		// else if (self.ad_classproj == ad_CT_MONDEFLECTOR) self.pos1 = ad_DAMAGE_PGDEFLECT;
	}
	else if (E (G->self)->ad_classproj == G->ad_CT_MONDEFLECTOR)
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PGREFLECT);
		// else self.pos1 = ad_DAMAGE_PLASMA;
	}
	else
	{
		game::self ().set (&qfields::pos1, G->ad_DAMAGE_PLASMA);
		// if (ad_ai_immunebreakable(self.owner, other)) self.pos1 = '0 0 0';
	}
	t1 = qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f;
	if (QI (t1))
	{
		game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.dmg = self.pos1_x + random()*self.pos1_y;
	t1 = E (G->self)->pos1.x;
	F (OFS_RETURN) = qbi::random ();
	t1 = t1 + (F (OFS_RETURN) * E (G->self)->pos1.y);
	game::self ().set (&qfields::dmg, t1);
	// if (self.pos1_z > 0)
	if (E (G->self)->pos1.z > 0.0f)
	{
		// ad_T_RadiusDamage (self, self.owner, self.pos1_z, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->pos1.z, G->world, G->FL_CLIENT_);
	}
	// if (other.takedamage) {
	if (E (G->other)->takedamage != 0.0f)
	{
		// if (ad_ai_immunebreakable(self.owner, other)) {
		t1 = qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f;
		if (QI (t1))
		{
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin, ad_SOUND_PLASMA_HIT);
			qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
			// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
			t1 = qbi::random () < 0.5f;
			if (QI (t1))
			{
				qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 250.0f);
			}
			// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
			t1 = qbi::random () < 0.5f;
			if (QI (t1))
			{
				qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 300.0f, 50.0f, 150.0f);
			}
			// else if (other.ad_resist_cells != 0) {
		}
		else if (E (G->other)->ad_resist_cells != 0.0f)
		{
			// self.dmg = ad_Resist_Damage(other, ad_IT_CELLS, self.dmg);
			F (OFS_RETURN) = qc::ad_Resist_Damage (G->other, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, E (G->self)->dmg);
			game::self ().set (&qfields::dmg, F (OFS_RETURN));
			// ad_Resist_Plasma(other, self.origin);
			qc::ad_Resist_Plasma (G->other, E (G->self)->origin);
			// else {
			// if (other.flags & ad_FL_MONSTER) ad_spawn_touchblood (self, other, self.dmg*2);
		}
		else
		{
			if ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg * 2.0f);
				// else ad_spawn_touchblood (self, other, self.dmg);
			}
			else
			{
				qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg);
				// if (self.ad_poisonous) self.lip = ad_EXPLODE_POISON_SMALL;
			}
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				game::self ().set (&qfields::lip, G->MGP_POISE_);
				// else {
				// if (random() < 0.3) self.lip = ad_EXPLODE_PLASMA_SMALL;
			}
			else
			{
				t1 = qbi::random () < 0.300000012f;
				if (QI (t1))
				{
					game::self ().set (&qfields::lip, G->IID_WETSUIT_);
					// else self.lip = ad_EXPLODE_ELECT_SMALL;
				}
				else
				{
					game::self ().set (&qfields::lip, G->IID_LAVA_SUPER_NAILGUN_);
					// ad_SpawnExplosion(self.lip, self.origin, ad_SOUND_PLASMA_HIT);
				}
			}
			qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
			// if (other.ad_classgroup == ad_CG_ZOMBIE) self.dmg = ad_DAMAGE_ZOMBIECLASS;
		}
		if (E (G->other)->ad_classgroup == G->ad_CG_ZOMBIE)
		{
			game::self ().set (&qfields::dmg, G->TOOCLOSE_CHARMER_DISTANCE_);
		}
		// ad_tself = other; ad_org = self.origin; ad_dir = normalize(self.velocity); ad_vec_x = other.health > 0;
		ad_tself = G->other.ofs ();
		ad_org = E (G->self)->origin;
		ad_dir = qbi::normalize (E (G->self)->velocity);
		ad_vec.x = E (G->other)->health > 0.0f;
		// if (self.dmg > 0) ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
		if (E (G->self)->dmg > 0.0f)
		{
			qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->TRUE_);
		}
		// if (VR_ADGun_IsElectric(self)) VR_ADGun_BoltShock(ad_tself, ad_vec_x, ad_org, ad_dir);
		t1 = qc::VR_ADGun_IsElectric (G->self) != 0.0f;
		if (QI (t1))
		{
			qc::VR_ADGun_BoltShock (Ent (ad_tself), ad_vec.x, ad_org, ad_dir);
		}
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
		qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// if (self.ad_poisonous) WriteByte (ad_MSG_BROADCAST, 51);
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			qc::WriteByte (to::everyoneLossy (), 51.0f);
			// else WriteByte (ad_MSG_BROADCAST, 35);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), 35.0f);
			// WriteByte (ad_MSG_BROADCAST, 8);
		}
		qc::WriteByte (to::everyoneLossy (), 8.0f);
		// if (self.ad_poisonous) self.lip = ad_EXPLODE_POISON_SMALL;
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			game::self ().set (&qfields::lip, G->MGP_POISE_);
			// else self.lip = ad_EXPLODE_ELECT_SMALL;
		}
		else
		{
			game::self ().set (&qfields::lip, G->IID_LAVA_SUPER_NAILGUN_);
			// ad_SpawnExplosion(self.lip, self.origin, ad_SOUND_PLASMA_HIT);
		}
		qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
		// if (self.ad_classproj == ad_CT_PLAYER && other.ad_reflectplasma) {
	}
	if ((E (G->self)->ad_classproj == G->AID_PLASMA_) && E (G->other)->ad_reflectplasma)
	{
		// ad_org = self.origin;
		ad_org = E (G->self)->origin;
		// if (random() < 0.2 && self.owner)
		t1 = qbi::random () < 0.200000003f;
		if (t1 && E (G->self)->owner.bits ())
		{
			// ad_dir = normalize(self.owner.origin - ad_org);
			ad_dir = qbi::normalize (E (E (G->self)->owner)->origin - ad_org);
			// else {
			// ad_vec = ad_org + ad_vecrand(0,1000,1);
		}
		else
		{
			ad_vec = ad_org + qc::ad_vecrand (0.0f, 1000.0f, 1.0f);
			// ad_dir = normalize(ad_vec - ad_org);
			ad_dir = qbi::normalize (ad_vec - ad_org);
			// ad_tself = self; self = other;
		}
		ad_tself = G->self.ofs ();
		G->self = G->other;
		// ad_launch_plasma(ad_org, ad_dir, ad_CT_REFLECTPLASMA, ad_SPEED_REFLECTION);
		qc::ad_launch_plasma (game::self (), ad_org, ad_dir, G->ad_CT_REFLECTPLASMA, G->VR_TRAILER_CLEAN_RADIUS_);
		// self = ad_tself;
		G->self = Ent (ad_tself);
	}
	// ad_entity_remove(self, 1);
	qc::ad_entity_remove (G->self, 1.0f);
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// };
}

// ad/ad_ai_projectiles.qc:419
void ad_launch_plasma (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_launch_plasma);
	int t0;
	glm::vec3 v0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, G->TRUE_);
	// ad_newmis = spawn ();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.owner = self;
	G->ad_newmis.set (&qfields::owner, self);
	// ad_newmis.classname = "proj_plasma"; // obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_plasma);
	// ad_newmis.ad_classtype = ad_CT_PROJ_PLASMA; // Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, G->ad_CT_PROJ_PLASMA);
	// ad_newmis.ad_classgroup = ad_CG_PROJCELLS; // Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, G->ad_PARTICLE_STYLE_QUAD);
	// ad_newmis.ad_classproj = ad_proj_type;  // Monster type number
	G->ad_newmis.set (&qfields::ad_classproj, ad_proj_type);
	// ad_newmis.ad_attack_speed = ad_proj_speed; // Save for later
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	// if (ad_proj_type == ad_CT_PLAYER) {
	if (ad_proj_type == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
			// else {
			// ad_newmis.movetype = ad_MOVETYPE_FLY;
		}
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// if (ad_proj_type != ad_CT_MONGAUNT && ad_proj_type != ad_CT_MONMINOTAUR && ad_proj_type != ad_CT_MONDPRINCE)
		t0 = QI ((ad_proj_type != G->ad_CT_MONGAUNT) && (ad_proj_type != G->ad_CT_MONMINOTAUR));
		if (QF (t0) && (ad_proj_type != G->ad_CT_MONDPRINCE))
		{
			// ad_newmis.effects = ad_EF_DIMLIGHT;
			G->ad_newmis.set (&qfields::effects, G->FL_CLIENT_);
		}
		// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	G->ad_newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark (G->ad_newmis);
	// ad_newmis.touch = ad_Touch_PlasmaProjectile;
	G->ad_newmis.set (&qfields::touch, G->ad_Touch_PlasmaProjectile);
	// ad_newmis.ad_attack_finished = time + ad_LIFE_PROJECTILE;
	G->ad_newmis.set (&qfields::ad_attack_finished, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_MONARMYPLASMA) {
	if (ad_proj_type == G->ad_CT_MONARMYPLASMA)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
			// else if (ad_proj_type == ad_CT_MONELIMATOR) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONELIMATOR)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
			// else if (ad_proj_type == ad_CT_MONCENTURION) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONCENTURION)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
			// else if (ad_proj_type == ad_CT_MONGAUNT) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONGAUNT)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_GAPLASMAGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GAPLASMAGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_GAPLASMA);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GAPLASMA));
			// else if (ad_proj_type == ad_CT_MONDEFLECTOR) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONDEFLECTOR)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
			// else if (ad_proj_type == ad_CT_MONEEL) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONEEL)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
			// else if (ad_proj_type == ad_CT_MONSEEKER) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
	}
	else if (ad_proj_type == G->ad_CT_MONSEEKER)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
		// else if (ad_proj_type == ad_CT_MONMAMMOTH) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
	}
	else if (ad_proj_type == G->ad_CT_MONMAMMOTH)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
		// else if (ad_proj_type == ad_CT_MONTURRETB) setmodel (ad_newmis, ad_MODEL_PROJ_LASERBLUE);
	}
	else if (ad_proj_type == G->GH_BRAKE_)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASERBLUE));
		// else if (ad_proj_type == ad_CT_MONFLOYD) setmodel (ad_newmis, ad_MODEL_PROJ_LASERBLUE);
	}
	else if (ad_proj_type == G->ad_CT_MONFLOYD)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASERBLUE));
		// else if (ad_proj_type == ad_CT_MONMINOTAUR) setmodel (ad_newmis, ad_MODEL_PROJ_MPLASMA);
	}
	else if (ad_proj_type == G->ad_CT_MONMINOTAUR)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_MPLASMA));
		// else if (ad_proj_type == ad_CT_SUMMONLIGHT) setmodel (ad_newmis, ad_MODEL_PROJ_LIGHTNING2);
	}
	else if (ad_proj_type == G->ad_CT_SUMMONLIGHT)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LIGHTNING2));
		// else if (ad_proj_type == ad_CT_REFLECTLIGHT) setmodel (ad_newmis, ad_MODEL_PROJ_LIGHTNING2);
	}
	else if (ad_proj_type == G->ad_CT_REFLECTLIGHT)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LIGHTNING2));
		// else if (ad_proj_type == ad_CT_REFLECTPLASMA) {
	}
	else if (ad_proj_type == G->ad_CT_REFLECTPLASMA)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_PGPLASMA);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PGPLASMA));
		// ad_newmis.avelocity = ad_vecrand(0,300,ad_TRUE); // randomize avel
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 300.0f, G->TRUE_));
		QSETV3 (G->ad_newmis, fld::avelocity, 475503, QV (OFS_RETURN));
		// ad_newmis.angles_y = rint(random()*360); // Random angle
		F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
		QSETF (G->ad_newmis, fld::angles_y, 475508, F (OFS_RETURN));
		// ad_newmis.frame = 3;      // Medium size
		G->ad_newmis.set (&qfields::frame, 3.0f);
		// else {
		// setmodel (ad_newmis, ad_MODEL_PROJ_PGPLASMA);
	}
	else
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PGPLASMA));
		// ad_newmis.ad_pain_finished = time + 0.1;  // Update model frame every 0.1s
		G->ad_newmis.set (&qfields::ad_pain_finished, G->time + 0.100000001f);
		// ad_newmis.avelocity = ad_vecrand(0,300,ad_TRUE); // randomize avel
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 300.0f, G->TRUE_));
		QSETV3 (G->ad_newmis, fld::avelocity, 475523, QV (OFS_RETURN));
		// ad_newmis.angles_y = rint(random()*360); // Random angle
		F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
		QSETF (G->ad_newmis, fld::angles_y, 475528, F (OFS_RETURN));
		// ad_newmis.frame = 0;      // Start really small
		G->ad_newmis.set (&qfields::frame, 0.0f);
		// if (VR_ADGun_IsElectric(ad_newmis)) {
	}
	t0 = QI (qc::VR_ADGun_IsElectric (G->ad_newmis) != 0.0f);
	if (t0)
	{
		// VR_ADGun_BoltFx(ad_org, ad_dir, ad_FALSE);
		qc::VR_ADGun_BoltFx (ad_org, ad_dir, G->cVR_OffHand);
		// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE;
		G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	}
	// if (ad_ext_dppart) {
	if (G->ad_ext_dppart != 0.0f)
	{
		// if (ad_newmis.ad_poisonous) ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRPOISON);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::particleeffectnum (Str (G->ad_DPP_TRPOISON));
			G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
			// else ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRPLASMA);
		}
		else
		{
			bi::particleeffectnum (Str (G->ad_DPP_TRPLASMA));
			G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
			// ad_newmis.effects = 0;
		}
		G->ad_newmis.set (&qfields::effects, 0.0f);
	}
	// ad_newmis.count = 1 + rint(random()*2); // Default particles
	t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
	G->ad_newmis.set (&qfields::count, QF (t0));
	// ad_newmis.speed = 0.02;     // Next function interval (very high tick)
	G->ad_newmis.set (&qfields::speed, 0.0199999996f);
	// ad_newmis.think = ad_Particle_Plasma;   // Particle trail
	G->ad_newmis.set (&qfields::think, G->ad_Particle_Plasma);
	// ad_newmis.nextthink = time + ad_newmis.speed;
	G->ad_newmis.set (&qfields::nextthink, G->time + E (G->ad_newmis)->speed);
	// ad_newmis.velocity = ad_dir * ad_newmis.ad_attack_speed;
	v0 = ad_dir * E (G->ad_newmis)->ad_attack_speed;
	G->ad_newmis.set (&qfields::velocity, v0);
	// if (ad_proj_type != ad_CT_PLAYER) ad_newmis.angles = vectoangles(ad_dir);
	if (ad_proj_type != G->AID_PLASMA_)
	{
		bi::vectoangles (ad_dir);
		QSETV3 (G->ad_newmis, fld::angles, 475580, QV (OFS_RETURN));
	}
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);
	bi::setorigin (G->ad_newmis, ad_org);
	// };
}

// ad/ad_ai_projectiles.qc:543
void ad_Think_Projectile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Think_Projectile);
	float t0;
	glm::vec3 v0;
	// if (self.ad_attack_lifetime < time) {ad_entity_remove(self, 0.1); return;}
	if (self->ad_attack_lifetime < G->time)
	{
		qc::ad_entity_remove (self, 0.100000001f);
		return;
	}
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.velocity = self.finalangle * self.ad_attack_speed;
	v0 = self->finalangle * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// self.angles = vectoangles(self.finalangle);
	self.set (&qfields::angles, bi::vectoangles (self->finalangle));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_Think_Projectile;
	self.set (&qfields::think, G->ad_Think_Projectile);
	// };
}

// ad/ad_ai_projectiles.qc:557
void ad_Touch_Projectile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Projectile);
	float t2 = F (86474); // (read before written on a path: the VM's slot)
	float ad_proj_type, ad_proj_speed, ternary, t1;
	int ad_tself;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t1 = qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t1))
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// if (other == self.owner) return;   // no touching self
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// VR_Proj_Begin((self.ad_classtype == ad_CT_PROJ_LASER || self.ad_classtype == ad_CT_PROJ_RICLASER) ? QVR_PROJ_LASER : QVR_PROJ_BOLT, 0);
	t1 = E (G->self)->ad_classtype == G->ad_CT_PROJ_LASER;
	if (!QI (t1))
	{
		t2 = E (G->self)->ad_classtype == G->ad_CT_PROJ_RICLASER;
	}
	if (t1 || t2)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	qc::VR_Proj_Begin (game::self (), ternary, 0.0f);
	// self.touch = ad_SUB_Null;
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// if (self.ad_classtype == ad_CT_PROJ_LASER) {
	if (E (G->self)->ad_classtype == G->ad_CT_PROJ_LASER)
	{
		// if (self.ad_attack_ricochet > 0)
		if (E (G->self)->ad_attack_ricochet > 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_RIC, 1, ad_ATTN_STATIC);
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_LASER_RIC), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_HIT, 1, ad_ATTN_STATIC);
		}
		else
		{
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_LASER_HIT), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.ad_classtype == ad_CT_PROJ_GROCK) {
		}
	}
	else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_GROCK)
	{
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// self.volume = 0.5 + random()*0.5;
		t1 = qbi::random () * 0.5f;
		t2 = QF (QCPP_ADDRESS (G->self, fld::volume, 475686));
		QCPP_STOREP (QI (t2), QI (0.5f + t1));
		// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK1, self.volume, ad_ATTN_BREAK);
		if (E (G->self)->lip < 0.25f)
		{
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_IMP_ROCK1), E (G->self)->volume, G->VR_ATT_DAGGER_);
			// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK2, self.volume, ad_ATTN_BREAK);
		}
		else if (E (G->self)->lip < 0.5f)
		{
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_IMP_ROCK2), E (G->self)->volume, G->VR_ATT_DAGGER_);
			// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK3, self.volume, ad_ATTN_BREAK);
		}
		else if (E (G->self)->lip < 0.75f)
		{
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_IMP_ROCK3), E (G->self)->volume, G->VR_ATT_DAGGER_);
			// else sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK4, self.volume, ad_ATTN_BREAK);
		}
		else
		{
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_IMP_ROCK4), E (G->self)->volume, G->VR_ATT_DAGGER_);
			// if (other.takedamage) {
		}
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		// if (self.ad_classtype == ad_CT_PROJ_SNG) self.dmg = ad_DAMAGE_SNGSPIKE;
		if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SNG)
		{
			game::self ().set (&qfields::dmg, G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
			// else if (self.ad_classtype == ad_CT_PROJ_REFNG) self.dmg = ad_DAMAGE_NGREFSPIKE;
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_REFNG)
		{
			game::self ().set (&qfields::dmg, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (self.owner.ad_classtype == ad_CT_MONJIM)
		}
		else if (E (E (G->self)->owner)->ad_classtype == G->ad_CT_MONJIM)
		{
			// self.dmg = ad_DAMAGE_BOBLASER + (random() * ad_DAMAGE_BOBLASER);
			F (OFS_RETURN) = qbi::random ();
			t2 = QF (QCPP_ADDRESS (G->self, fld::dmg, 475746));
			QCPP_STOREP (QI (t2), QI (G->AID_LAVA_NAILS_ + (F (OFS_RETURN) * G->AID_LAVA_NAILS_)));
			// else if (self.ad_classtype == ad_CT_PROJ_LASER) self.dmg = ad_DAMAGE_LASER;
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_LASER)
		{
			game::self ().set (&qfields::dmg, G->VR_GRAB_AMMO_POUCH_);
			// else if (self.ad_classtype == ad_CT_PROJ_RICLASER) {
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_RICLASER)
		{
			// if (self.dmg < ad_DAMAGE_NGSPIKE) self.dmg = ad_DAMAGE_NGSPIKE;
			if (E (G->self)->dmg < G->QVR_HS_RIGHT_UPPER_HOLSTER_)
			{
				game::self ().set (&qfields::dmg, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			}
			// else if (self.ad_classtype == ad_CT_PROJ_BOLT1) {
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_BOLT1)
		{
			// if (random() < 0.3) sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit1.wav", 1, ad_ATTN_NORM);
			t1 = qbi::random () < 0.300000012f;
			if (QI (t1))
			{
				qc::sound (G->self, G->TRUE_, qstr::weapons_bolt_hit1_wav, 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit4.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound (G->self, G->TRUE_, qstr::weapons_bolt_hit4_wav, 1.0f, G->TRUE_);
				// if (other.ad_classtype == self.owner.ad_classtype) self.dmg = ad_DAMAGE_BOLT0;
			}
			t2 = E (E (G->self)->owner)->ad_classtype;
			if (E (G->other)->ad_classtype == t2)
			{
				game::self ().set (&qfields::dmg, G->AID_LAVA_NAILS_);
				// else self.dmg = ad_DAMAGE_BOLT1;
			}
			else
			{
				game::self ().set (&qfields::dmg, G->VR_GRAB_AMMO_POUCH_);
				// else if (self.ad_classtype == ad_CT_PROJ_BLBOLT || self.ad_classtype == ad_CT_PROJ_BLBOLT2)
			}
		}
		else
		{
			t1 = E (G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT;
			if (!QI (t1))
			{
				t2 = E (G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT2;
			}
			if (t1 || t2)
			{
				// self.dmg = ad_DAMAGE_BOGLORD;
				game::self ().set (&qfields::dmg, G->VR_MELEE_JUMP_);
				// else if (self.ad_classtype == ad_CT_PROJ_FLESH) {
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_FLESH)
			{
				// sound (self, ad_CHAN_WEAPON, "zombie/z_hit.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::zombie_z_hit_wav, 1.0f, G->TRUE_);
				// self.dmg = ad_DAMAGE_FLESH;
				game::self ().set (&qfields::dmg, G->MOVETYPE_BOUNCE_);
				// else if (self.ad_classtype == ad_CT_PROJ_SCORP) {
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SCORP)
			{
				// if (other.ad_classgroup == self.owner.ad_classgroup) self.dmg = 0;
				t2 = E (E (G->self)->owner)->ad_classgroup;
				if (E (G->other)->ad_classgroup == t2)
				{
					game::self ().set (&qfields::dmg, 0.0f);
					// else self.dmg = ad_DAMAGE_NGSPIKE;
				}
				else
				{
					game::self ().set (&qfields::dmg, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
					// else if (self.ad_classtype == ad_CT_PROJ_GROCK) {
				}
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_GROCK)
			{
				// if (other.ad_classgroup == self.owner.ad_classgroup) self.dmg = 0;
				t2 = E (E (G->self)->owner)->ad_classgroup;
				if (E (G->other)->ad_classgroup == t2)
				{
					game::self ().set (&qfields::dmg, 0.0f);
					// else self.dmg = ad_DAMAGE_NGSPIKE;
				}
				else
				{
					game::self ().set (&qfields::dmg, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
					// else self.dmg = ad_DAMAGE_NGSPIKE;
				}
			}
			else
			{
				game::self ().set (&qfields::dmg, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
				// if (ad_ai_immunebreakable(self.owner, other)) {
			}
		}
		t1 = qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f;
		if (QI (t1))
		{
			// self.dmg = self.ad_classgroup = 0;
			game::self ().set (&qfields::ad_classgroup, 0.0f);
			game::self ().set (&qfields::dmg, 0.0f);
			// self.ad_poisonous = ad_FALSE;
			game::self ().set (&qfields::ad_poisonous, 0.0f);
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
			qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			t1 = qbi::random () < 0.5f;
			if (QI (t1))
			{
				qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
			}
			// if (self.ad_poisonous == ad_TRUE) ad_PoisonDeBuff(other);
		}
		if (E (G->self)->ad_poisonous == G->TRUE_)
		{
			qc::ad_PoisonDeBuff (G->other);
		}
		// if (self.ad_classgroup == ad_CG_PROJNAILS && other.ad_resist_nails != 0) {
		t1 = E (G->self)->ad_classgroup == G->ad_CG_PROJNAILS;
		if (QI (t1))
		{
			t2 = E (G->other)->ad_resist_nails != 0.0f;
		}
		if (t1 && t2)
		{
			// self.dmg = ad_Resist_Damage(other, ad_IT_NAILS, self.dmg);
			F (OFS_RETURN) = qc::ad_Resist_Damage (G->other, G->FL_ONGROUND_, E (G->self)->dmg);
			game::self ().set (&qfields::dmg, F (OFS_RETURN));
			// ad_Resist_Nails(other, self.origin);
			qc::ad_Resist_Nails (G->other, E (G->self)->origin);
			// self.ad_projeffect = 0;
			game::self ().set (&qfields::ad_projeffect, 0.0f);
			// if (other.ad_reflectnails && random() < other.ad_resist_nails) {
			t1 = E (G->other)->ad_reflectnails;
			t2 = t1 != 0.0f;
			if (QI (t2))
			{
				F (OFS_RETURN) = qbi::random ();
				t2 = F (OFS_RETURN) < E (G->other)->ad_resist_nails;
			}
			if (t1 && t2)
			{
				// ad_org = self.origin;
				ad_org = E (G->self)->origin;
				// if (random() < 0.2 && self.owner)
				t1 = qbi::random () < 0.200000003f;
				if (t1 && E (G->self)->owner.bits ())
				{
					// ad_dir = normalize(self.owner.origin - ad_org);
					ad_dir = qbi::normalize (E (E (G->self)->owner)->origin - ad_org);
					// else {
					// ad_vec = ad_vecrand(0,100,1);
				}
				else
				{
					ad_vec = qc::ad_vecrand (0.0f, 100.0f, 1.0f);
					// ad_vec_z = random()*25;
					ad_vec.z = qbi::random () * 25.0f;
					// ad_vec = ad_vec + ad_org;
					ad_vec = ad_vec + ad_org;
					// ad_dir = normalize(ad_vec - ad_org);
					ad_dir = qbi::normalize (ad_vec - ad_org);
					// ad_tself = self; self = other;
				}
				ad_tself = G->self.ofs ();
				G->self = G->other;
				// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_REFNG, ad_SPEED_REFLECTION);
				qc::ad_launch_projectile (game::self (),
				                          ad_org,
				                          ad_dir,
				                          G->ad_CT_PROJ_REFNG,
				                          G->VR_TRAILER_CLEAN_RADIUS_ * projectile::nailScale);
				// self = ad_tself;
				G->self = Ent (ad_tself);
			}
			// if (self.dmg > 0) {
		}
		if (E (G->self)->dmg > 0.0f)
		{
			// ad_spawn_touchblood (self, other, self.dmg);
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg);
			// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->TRUE_);
		}
		// if (self.ad_projeffect & ad_IT_ARTPIERCE) {
		if ((float)((int)E (G->self)->ad_projeffect & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// if (random() < 0.2) ad_SpawnMeatSpray (self, other, ad_crandom() * 100);
			t1 = qbi::random () < 0.200000003f;
			if (QI (t1))
			{
				t1 = qc::ad_crandom () * 100.0f;
				qc::ad_SpawnMeatSpray (G->self, G->other, t1);
			}
			// self.movetype = ad_MOVETYPE_FLY;
			game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
			// self.solid = ad_SOLID_BBOX;
			game::self ().set (&qfields::solid, G->VR_ATT_DAGGER_);
			// self.oldorigin = self.origin;
			game::self ().set (&qfields::oldorigin, E (G->self)->origin);
			// self.count = 0;
			game::self ().set (&qfields::count, 0.0f);
			// while (self.count < 8) {
			for (;;)
			{
				frame.loop ();
				if (!(E (G->self)->count < 8.0f))
					break;
				// self.ad_finaldest = self.oldorigin + self.finalangle*512;
				game::self ().set (&qfields::ad_finaldest, E (G->self)->oldorigin + (E (G->self)->finalangle * 512.0f));
				// traceline(self.oldorigin, self.ad_finaldest,ad_FALSE,self);
				bi::traceline (E (G->self)->oldorigin, E (G->self)->ad_finaldest, G->cVR_OffHand, G->self);
				// if (trace_ent == other)
				if (G->trace_ent == G->other)
				{
					// self.oldorigin = self.oldorigin + self.finalangle*16;
					game::self ().set (&qfields::oldorigin, E (G->self)->oldorigin + (E (G->self)->finalangle * 16.0f));
					// else self.count = 8;
				}
				else
				{
					game::self ().set (&qfields::count, 8.0f);
					// self.count = self.count + 1;
				}
				game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
			}
			// }
			// if (pointcontents(self.oldorigin) == ad_CONTENT_EMPTY) {
			if (bi::pointcontents (E (G->self)->oldorigin) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				// ad_tself = self;
				ad_tself = G->self.ofs ();
				// ad_org = self.oldorigin;
				ad_org = E (G->self)->oldorigin;
				// ad_dir = self.finalangle;
				ad_dir = E (G->self)->finalangle;
				// ad_proj_type = self.ad_classtype;
				ad_proj_type = E (G->self)->ad_classtype;
				// ad_proj_speed = self.ad_attack_speed;
				ad_proj_speed = E (G->self)->ad_attack_speed;
				// self = self.owner;
				G->self = E (G->self)->owner;
				// ad_launch_projectile(ad_org, ad_dir, ad_proj_type, ad_proj_speed);
				qc::ad_launch_projectile (game::self (), ad_org, ad_dir, ad_proj_type, ad_proj_speed);
				// self = ad_tself;
				G->self = Ent (ad_tself);
			}
			// else {
			// if (self.ad_attack_ricochet > 0) {
		}
	}
	else
	{
		if (E (G->self)->ad_attack_ricochet > 0.0f)
		{
			// self.ad_attack_ricochet = self.ad_attack_ricochet - 1;
			game::self ().set (&qfields::ad_attack_ricochet, E (G->self)->ad_attack_ricochet - 1.0f);
			// self.dmg = self.dmg * 0.9;
			game::self ().set (&qfields::dmg, E (G->self)->dmg * 0.899999976f);
			// self.pos1 = self.angles;
			game::self ().set (&qfields::pos1, E (G->self)->angles);
			// self.pos1_x = -self.pos1_x;
			t2 = QF (QCPP_ADDRESS (G->self, fld::pos1, 476040));
			QCPP_STOREP (QI (t2), QI (0.0f - E (G->self)->pos1.x));
			// makevectors(self.pos1);
			bi::makevectors (E (G->self)->pos1);
			// self.pos2 = self.origin - (v_forward * 16);
			game::self ().set (&qfields::pos2, E (G->self)->origin - (G->v_forward * 16.0f));
			// self.ad_pos3 = self.origin + (v_forward * 16);
			game::self ().set (&qfields::ad_pos3, E (G->self)->origin + (G->v_forward * 16.0f));
			// traceline (self.pos2, self.ad_pos3, ad_FALSE, self);
			bi::traceline (E (G->self)->pos2, E (G->self)->ad_pos3, G->cVR_OffHand, G->self);
			// setorigin(self, trace_endpos);
			bi::setorigin (G->self, G->trace_endpos);
			// if (self.ad_attack_ricochet == 0 || random() < 0.25) {
			if (E (G->self)->ad_attack_ricochet == 0.0f || qbi::random () < 0.25f)
			{
				// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
				// WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
				qc::WriteByte (to::everyoneLossy (), G->FL_CLIENT_);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			}
			// self.ad_pos3 = normalize(self.finalangle);
			QSETV (OFS_RETURN, qbi::normalize (E (G->self)->finalangle));
			QSETV3 (G->self, fld::ad_pos3, 476086, QV (OFS_RETURN));
			// self.velocity = self.ad_pos3 + ( 2 * trace_plane_normal );
			game::self ().set (&qfields::velocity, E (G->self)->ad_pos3 + (2.0f * G->trace_plane_normal));
			// self.velocity = normalize(self.velocity);
			QSETV (OFS_RETURN, qbi::normalize (E (G->self)->velocity));
			QSETV3 (G->self, fld::velocity, 476095, QV (OFS_RETURN));
			// self.finalangle = self.velocity;
			game::self ().set (&qfields::finalangle, E (G->self)->velocity);
			// self.velocity = self.finalangle * self.ad_attack_speed;
			v0 = E (G->self)->finalangle * E (G->self)->ad_attack_speed;
			game::self ().set (&qfields::velocity, v0);
			// self.angles = vectoangles(self.finalangle);
			bi::vectoangles (E (G->self)->finalangle);
			QSETV3 (G->self, fld::angles, 476107, QV (OFS_RETURN));
			// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
			t1 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
			game::self ().set (&qfields::flags, t1);
			// self.movetype = ad_MOVETYPE_FLYMISSILE;
			game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// self.solid = ad_SOLID_BBOX;
			game::self ().set (&qfields::solid, G->VR_ATT_DAGGER_);
			// self.touch = ad_Touch_Projectile;
			game::self ().set (&qfields::touch, G->ad_Touch_Projectile);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			// self.think = ad_Think_Projectile;
			game::self ().set (&qfields::think, G->ad_Think_Projectile);
			// return;
			return;
		}
		// else if (self.ad_bodyfadeaway) {
		if (E (G->self)->ad_bodyfadeaway != 0.0f)
		{
			// if (self.ad_classtype == ad_CT_PROJ_FLESH)
			if (E (G->self)->ad_classtype == G->ad_CT_PROJ_FLESH)
			{
				// sound (self, ad_CHAN_WEAPON, "zombie/z_miss.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::zombie_z_miss_wav, 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_SPID)
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SPID)
			{
				// sound (self, ad_CHAN_WEAPON, "spider/miss.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::spider_miss_wav, 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_SWAMP)
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SWAMP)
			{
				// sound (self, ad_CHAN_WEAPON, "swampling/miss.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::swampling_miss_wav, 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_VORE)
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_VORE)
			{
				// sound (self, ad_CHAN_WEAPON, "voreling/miss.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::voreling_miss_wav, 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_ELF)
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_ELF)
			{
				// sound (self, ad_CHAN_WEAPON, "xmas/elf/miss.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::xmas_elf_miss_wav, 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_BOLT1) {
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_BOLT1)
			{
				// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit2.wav", 1, ad_ATTN_NORM);
				t1 = qbi::random () < 0.5f;
				if (QI (t1))
				{
					qc::sound (G->self, G->TRUE_, qstr::weapons_bolt_hit2_wav, 1.0f, G->TRUE_);
					// else sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit3.wav", 1, ad_ATTN_NORM);
				}
				else
				{
					qc::sound (G->self, G->TRUE_, qstr::weapons_bolt_hit3_wav, 1.0f, G->TRUE_);
					// self.velocity = self.avelocity = '0 0 0';
				}
			}
			game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.nextthink = time + 2 + random();
			t1 = G->time + 2.0f;
			t1 = t1 + qbi::random ();
			game::self ().set (&qfields::nextthink, t1);
			// self.ltime = self.nextthink;
			game::self ().set (&qfields::ltime, E (G->self)->nextthink);
			// self.think = ad_model_fade;
			game::self ().set (&qfields::think, G->ad_model_fade);
			// return;
			return;
		}
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// if (self.ad_classtype == ad_CT_PROJ_SNG) WriteByte (ad_MSG_BROADCAST, ad_TE_SUPERSPIKE);
		if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SNG)
		{
			qc::WriteByte (to::everyoneLossy (), G->TRUE_);
			// else if (self.ad_classtype == ad_CT_PROJ_LASER) WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_LASER)
		{
			qc::WriteByte (to::everyoneLossy (), G->FL_CLIENT_);
			// else if (self.ad_classtype == ad_CT_PROJ_GROCK) WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_GROCK)
		{
			qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
			// else if (self.ad_classtype == ad_CT_PROJ_WIZ) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_WIZ)
		{
			qc::WriteByte (to::everyoneLossy (), G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_SPID) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SPID)
		{
			qc::WriteByte (to::everyoneLossy (), G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_SWAMP) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SWAMP)
		{
			qc::WriteByte (to::everyoneLossy (), G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_VORE) WriteByte (ad_MSG_BROADCAST, ad_TE_SUPERSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_VORE)
		{
			qc::WriteByte (to::everyoneLossy (), G->TRUE_);
			// else if (self.ad_classtype == ad_CT_PROJ_ELF) WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_ELF)
		{
			qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
			// else if (self.ad_classtype == ad_CT_PROJ_FURY2) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_FURY2)
		{
			qc::WriteByte (to::everyoneLossy (), G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_NOUR1) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_NOUR1)
		{
			qc::WriteByte (to::everyoneLossy (), G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_BLBOLT) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT)
		{
			qc::WriteByte (to::everyoneLossy (), G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_BLBOLT2) WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT2)
		{
			qc::WriteByte (to::everyoneLossy (), G->FL_CLIENT_);
			// else if (self.ad_classtype == ad_CT_PROJ_HKN) WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
		}
		else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_HKN)
		{
			qc::WriteByte (to::everyoneLossy (), G->FL_CLIENT_);
			// else WriteByte (ad_MSG_BROADCAST, ad_TE_SPIKE);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), G->cVR_OffHand);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		}
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// ad_entity_remove(self,2);
	}
	qc::ad_entity_remove (G->self, 2.0f);
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// };
}

// ad/ad_ai_projectiles.qc:844
void ad_launch_projectile (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_launch_projectile);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, G->TRUE_);
	// ad_newmis = spawn ();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.owner = self;
	G->ad_newmis.set (&qfields::owner, self);
	// ad_newmis.classname = "proj_nail";  // obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_nail);
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// if (ad_newmis.ad_classtype == ad_CT_PROJ_NG || ad_newmis.ad_classtype == ad_CT_PROJ_SNG)
	t0 = QI (E (G->ad_newmis)->ad_classtype == G->ad_CT_PROJ_NG);
	if (!t0)
	{
		t1 = E (G->ad_newmis)->ad_classtype == G->ad_CT_PROJ_SNG;
	}
	if (QF (t0) || t1)
	{
		// ad_newmis.ad_classgroup = ad_CG_PROJNAILS; // Ammo type
		G->ad_newmis.set (&qfields::ad_classgroup, G->ad_CG_PROJNAILS);
		// else ad_newmis.ad_classgroup = ad_CG_PROJALL; // Ammo type (default)
	}
	else
	{
		G->ad_newmis.set (&qfields::ad_classgroup, G->ad_CG_PROJALL);
		// if (self.ad_classtype == ad_CT_PLAYER) {
	}
	if (self->ad_classtype == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
			// if (self.ad_moditems & ad_IT_ARTPIERCE && ad_newmis.ad_classgroup == ad_CG_PROJNAILS) {
		}
		t0 = QI ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->ad_newmis)->ad_classgroup == G->ad_CG_PROJNAILS;
		}
		if (QF (t0) && t1)
		{
			// ad_newmis.ad_projeffect = ad_IT_ARTPIERCE;
			G->ad_newmis.set (&qfields::ad_projeffect, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
		}
		// else if (ad_proj_type == ad_CT_PROJ_LASER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_LASER)
	{
		// ad_newmis.movetype = ad_MOVETYPE_FLY;
		G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// ad_newmis.effects = ad_EF_DIMLIGHT;
		G->ad_newmis.set (&qfields::effects, G->FL_CLIENT_);
		// else if (ad_proj_type == ad_CT_PROJ_BOLT1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BOLT1)
	{
		// ad_newmis.movetype = ad_MOVETYPE_FLY;
		G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// ad_newmis.ad_bodyfadeaway = ad_TRUE;
		G->ad_newmis.set (&qfields::ad_bodyfadeaway, G->TRUE_);
		// else ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE;
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	G->ad_newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark (G->ad_newmis);
	// ad_newmis.touch = ad_Touch_Projectile;
	G->ad_newmis.set (&qfields::touch, G->ad_Touch_Projectile);
	// ad_newmis.nextthink = time + ad_LIFE_PROJECTILE;
	G->ad_newmis.set (&qfields::nextthink, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_newmis.think = ad_SUB_Remove;
	G->ad_newmis.set (&qfields::think, G->ad_SUB_Remove);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_PROJ_NG) setmodel (ad_newmis, ad_MODEL_PROJ_NG);
	if (ad_proj_type == G->ad_CT_PROJ_NG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NG));
		// else if (ad_proj_type == ad_CT_PROJ_SNG) setmodel (ad_newmis, ad_MODEL_PROJ_SNG);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SNG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SNG));
		// else if (ad_proj_type == ad_CT_PROJ_REFNG) setmodel (ad_newmis, ad_MODEL_PROJ_NGRED);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_REFNG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NGRED));
		// else if (ad_proj_type == ad_CT_PROJ_SANTA) setmodel (ad_newmis, ad_MODEL_PROJ_SNOWBALL);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SANTA)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SNOWBALL));
		// else if (ad_proj_type == ad_CT_PROJ_BOLT1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BOLT1)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_BOLT2);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BOLT2));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_BOLT1);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BOLT1));
			// else if (ad_proj_type == ad_CT_PROJ_HKN) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_HKN)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_HKNGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_HKNGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_HKN);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_HKN));
			// else if (ad_proj_type == ad_CT_PROJ_DLORD) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DLORD)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_DLORD1);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DLORD1));
		// if (ad_visible(self.enemy)) {
		t0 = QI (qc::ad_visible (self, self->enemy) != 0.0f);
		if (t0)
		{
			// ad_newmis.enemy = self.enemy;
			G->ad_newmis.set (&qfields::enemy, self->enemy);
			// ad_newmis.nextthink = time + 0.1;
			G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
			// ad_newmis.think = self.ad_th_updmissile;
			G->ad_newmis.set (&qfields::think, self->ad_th_updmissile);
		}
		// else if (ad_proj_type == ad_CT_PROJ_LASER || ad_proj_type == ad_CT_PROJ_RICLASER) {
	}
	else if ((ad_proj_type == G->ad_CT_PROJ_LASER) || (ad_proj_type == G->ad_CT_PROJ_RICLASER))
	{
		// if (ad_proj_type == ad_CT_PROJ_RICLASER) {
		if (ad_proj_type == G->ad_CT_PROJ_RICLASER)
		{
			// ad_newmis.ad_attack_ricochet = 3;
			G->ad_newmis.set (&qfields::ad_attack_ricochet, 3.0f);
			// ad_newmis.dmg = ad_DAMAGE_LASER;
			G->ad_newmis.set (&qfields::dmg, G->VR_GRAB_AMMO_POUCH_);
			// ad_newmis.ad_attack_lifetime = time + ad_LIFE_PROJECTILE;
			G->ad_newmis.set (&qfields::ad_attack_lifetime, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// ad_newmis.nextthink = time + 0.1;
			G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
			// ad_newmis.think = ad_Think_Projectile;
			G->ad_newmis.set (&qfields::think, G->ad_Think_Projectile);
		}
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_LASERGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASERGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_LASER);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASER));
			// if (ad_ext_dppart) {
		}
		if (G->ad_ext_dppart != 0.0f)
		{
			// if (ad_newmis.ad_poisonous) ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRPOISON);
			if (E (G->ad_newmis)->ad_poisonous != 0.0f)
			{
				bi::particleeffectnum (Str (G->ad_DPP_TRPOISON));
				G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
				// else ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRLASER);
			}
			else
			{
				bi::particleeffectnum (Str (G->ad_DPP_TRLASER));
				G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
				// ad_newmis.effects = 0; // Remove any glows
			}
			G->ad_newmis.set (&qfields::effects, 0.0f);
		}
		// else if (ad_proj_type == ad_CT_PROJ_WBONE) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_WBONE)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_WPOISON);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WPOISON));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_WBONE);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WBONE));
			// else if (ad_proj_type == ad_CT_PROJ_WIZ) setmodel (ad_newmis, ad_MODEL_PROJ_WIZ);
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_WIZ)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WIZ));
		// else if (ad_proj_type == ad_CT_PROJ_MPOISON) setmodel (ad_newmis, ad_MODEL_PROJ_MPOISON);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MPOISON)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_MPOISON));
		// else if (ad_proj_type == ad_CT_PROJ_MBLOOD) setmodel (ad_newmis, ad_MODEL_PROJ_MBLOOD);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MBLOOD)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_MBLOOD));
		// else if (ad_proj_type == ad_CT_PROJ_MONNG) setmodel (ad_newmis, ad_MODEL_PROJ_NGRED);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MONNG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NGRED));
		// else if (ad_proj_type == ad_CT_PROJ_SCORP) setmodel (ad_newmis, ad_MODEL_PROJ_SCORP);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SCORP)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SCORP));
		// else if (ad_proj_type == ad_CT_PROJ_FURY2) setmodel (ad_newmis, ad_MODEL_PROJ_FURY2);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FURY2)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FURY2));
		// else if (ad_proj_type == ad_CT_PROJ_NOUR1) setmodel (ad_newmis, ad_MODEL_PROJ_NOUR1);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_NOUR1)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NOUR1));
		// else if (ad_proj_type == ad_CT_PROJ_BLBOLT) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BLBOLT)
	{
		// if (self.spawnflags & ad_MON_BOGL_STRONG) {
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_newmis.ad_classtype = ad_CT_PROJ_BLBOLT2;
			G->ad_newmis.set (&qfields::ad_classtype, G->ad_CT_PROJ_BLBOLT2);
			// setmodel (ad_newmis, ad_MODEL_PROJ_BLORDBOLT2);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORDBOLT2));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_BLORDBOLT1);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORDBOLT1));
			// else if (ad_proj_type == ad_CT_PROJ_GROCK) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_GROCK)
	{
		// if (random() < 0.5) setmodel (ad_newmis, ad_MODEL_PROJ_GROCK1);
		t0 = QI (qbi::random () < 0.5f);
		if (t0)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GROCK1));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_GROCK2);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GROCK2));
			// ad_newmis.frame = rint(random()*9);
		}
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// ad_newmis.avelocity = ad_vecrand(0,200,ad_TRUE);
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 200.0f, G->TRUE_));
		QSETV3 (G->ad_newmis, fld::avelocity, 476607, QV (OFS_RETURN));
	}
	// ad_newmis.ad_attack_speed = ad_proj_speed;
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	// ad_newmis.finalangle = ad_dir;
	G->ad_newmis.set (&qfields::finalangle, ad_dir);
	// ad_newmis.velocity = ad_newmis.finalangle * ad_newmis.ad_attack_speed;
	v0 = E (G->ad_newmis)->finalangle * E (G->ad_newmis)->ad_attack_speed;
	G->ad_newmis.set (&qfields::velocity, v0);
	// ad_newmis.angles = vectoangles(ad_newmis.finalangle);
	bi::vectoangles (E (G->ad_newmis)->finalangle);
	QSETV3 (G->ad_newmis, fld::angles, 476620, QV (OFS_RETURN));
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);
	bi::setorigin (G->ad_newmis, ad_org);
	// };
}

// ad/ad_ai_projectiles.qc:991
void ad_Touch_HomingMissile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_HomingMissile);
	float t0, t1;
	glm::vec3 v0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t0))
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if (ad_ai_immunebreakable(self.ad_oldenemy, other)) {
	t0 = qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->ad_oldenemy.bits ())), G->other) != 0.0f;
	if (QI (t0))
	{
		// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE,self.origin,ad_SOUND_RESIST_ROCKET);
		qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, E (G->self)->origin, Str (G->ad_SOUND_RESIST_ROCKET));
		// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
		// ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 250.0f);
		// ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 300.0f, 50.0f, 150.0f);
		// else {
		// if (ad_ai_foundbreakable(self.ad_oldenemy, other, ad_TRUE) && other.ad_brktrigmissile != 0) {
	}
	else
	{
		t0 = qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->ad_oldenemy.bits ())), G->other, G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->other)->ad_brktrigmissile != 0.0f;
		}
		if (t0 && t1)
		{
			// ad_trigger_ent(other, self.ad_oldenemy);
			qc::ad_trigger_ent (G->other, Ent (QI (E (G->self)->ad_oldenemy.bits ())));
			// else {
			// if (other.ad_classgroup == ad_CG_ZOMBIE)
		}
		else if (E (G->other)->ad_classgroup == G->ad_CG_ZOMBIE)
		{
			// ad_T_Damage (other, world, world, ad_DAMAGE_ZOMBIECLASS, ad_NOARMOR);
			qc::ad_T_Damage (G->other, G->world, G->world, G->TOOCLOSE_CHARMER_DISTANCE_, G->VR_ATT_DAGGER_);
			// else {
			// self.pos1 = '0 0 0';
		}
		else
		{
			game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
			// if (self.ad_classtype == ad_CT_PROJ_SHUB1) self.pos1 = self.ad_oldenemy.pos2;
			if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SHUB1)
			{
				v0 = E (E (G->self)->ad_oldenemy)->pos2;
				game::self ().set (&qfields::pos1, v0);
				// else if (self.ad_classtype == ad_CT_PROJ_SHAL) self.pos1 = ad_DAMAGE_HMSHAL;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SHAL)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_HMSHAL);
				// else if (self.ad_classtype == ad_CT_PROJ_SERG) self.pos1 = ad_DAMAGE_HMSERG;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SERG)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_HMSHAL);
				// else self.pos1_z = ad_DAMAGE_MONROCKET;
			}
			else
			{
				QSETF (G->self, fld::pos1_z, 476721, G->IID_ANTIGRAV_);
				// self.dmg = self.pos1_x + (random() * self.pos1_y);
			}
			t0 = E (G->self)->pos1.x;
			F (OFS_RETURN) = qbi::random ();
			t0 = t0 + (F (OFS_RETURN) * E (G->self)->pos1.y);
			game::self ().set (&qfields::dmg, t0);
			// if (other.ad_resist_rockets != 0) {
			if (E (G->other)->ad_resist_rockets != 0.0f)
			{
				// self.dmg = ad_Resist_Damage(other, ad_IT_ROCKETS, self.dmg);
				F (OFS_RETURN) = qc::ad_Resist_Damage (G->other, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, E (G->self)->dmg);
				game::self ().set (&qfields::dmg, F (OFS_RETURN));
			}
			// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTBLASTBELT) {
			t0 = (float)((int)E (G->other)->flags & (int)G->FL_CLIENT_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)E (G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
			}
			if (t0 && t1)
			{
				// ad_PlayBlastBeltSound(other); // Play impact sound
				qc::ad_PlayBlastBeltSound (G->other);
				// if (other.health > 0) {
				if (E (G->other)->health > 0.0f)
				{
					// if (self.dmg <= 0 && self.pos1_z > 0)
					if (E (G->self)->dmg <= 0.0f && E (G->self)->pos1.z > 0.0f)
					{
						// ad_T_Damage (other, self, self.ad_oldenemy, self.pos1_z*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->ad_oldenemy.bits ())),
						                 E (G->self)->pos1.z * G->cVR_Forcegrab_AfterFoe,
						                 G->TRUE_);
						// else if (self.dmg > 0)
					}
					else if (E (G->self)->dmg > 0.0f)
					{
						// ad_T_Damage (other, self, self.ad_oldenemy, self.dmg*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->ad_oldenemy.bits ())),
						                 E (G->self)->dmg * G->cVR_Forcegrab_AfterFoe,
						                 G->TRUE_);
					}
					// if (self.pos1_z > 0)
				}
				if (E (G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.ad_oldenemy, self.pos1_z, self.ad_oldenemy, ad_IGNORECLASS);
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       E (G->self)->pos1.z,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				}
				// else {
				// if (self.dmg > 0 && other.health > 0)
			}
			else
			{
				if (E (G->self)->dmg > 0.0f && E (G->other)->health > 0.0f)
				{
					// ad_T_Damage (other, self, self.ad_oldenemy, self.dmg, ad_DAMARMOR);
					qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->ad_oldenemy.bits ())), E (G->self)->dmg, G->TRUE_);
				}
				// if (self.pos1_z > 0) {
				if (E (G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.ad_oldenemy, self.pos1_z, self.ad_oldenemy, ad_IGNORECLASS);
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       E (G->self)->pos1.z,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
					// else {
					// if (self.ad_poisonous == ad_TRUE) ad_PoisonDeBuff(other);
				}
				else if (E (G->self)->ad_poisonous == G->TRUE_)
				{
					qc::ad_PoisonDeBuff (G->other);
				}
				// if (other.ad_resist_rockets > 0) ad_Resist_Rockets(other, self.origin);
			}
		}
		if (E (G->other)->ad_resist_rockets > 0.0f)
		{
			qc::ad_Resist_Rockets (G->other, E (G->self)->origin);
			// else {
			// if (ad_ext_dppart) {
		}
		else if (G->ad_ext_dppart != 0.0f)
		{
			// if (self.ad_poisonous == ad_TRUE) self.ad_dpp_name = ad_DPP_TEPOISON;
			if (E (G->self)->ad_poisonous == G->TRUE_)
			{
				game::self ().set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEPOISON));
			}
			// pointparticles(particleeffectnum(self.ad_dpp_name), self.origin, '0 0 0', 1);
			bi::particleeffectnum (E (G->self)->ad_dpp_name);
			bi::pointparticles (F (OFS_RETURN), E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			// sound(self, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_REXP3), 1.0f, G->TRUE_);
			// else {
			// if (self.ad_poisonous) {
		}
		else if (E (G->self)->ad_poisonous != 0.0f)
		{
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
			qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			// WriteByte (ad_MSG_BROADCAST, 51);
			qc::WriteByte (to::everyoneLossy (), 51.0f);
			// WriteByte (ad_MSG_BROADCAST, 8);
			qc::WriteByte (to::everyoneLossy (), 8.0f);
			// ad_SpawnExplosion(ad_EXPLODE_POISON_SMALL, self.origin, ad_SOUND_REXP3);
			qc::ad_SpawnExplosion (G->MGP_POISE_, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
			// else {
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
			qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
			qc::ad_SpawnExplosion (G->TRUE_, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
			// ad_entity_remove(self, 4);
		}
	}
	qc::ad_entity_remove (G->self, 4.0f);
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// };
}

// ad/ad_ai_projectiles.qc:1120
void ad_ShalMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ShalMissileTouch);
	// void() ad_ShalMissileTouch = { ad_Touch_HomingMissile(); };
	qc::ad_Touch_HomingMissile ();
}

// ad/ad_ai_projectiles.qc:1124
void ad_Steer_HomingMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Steer_HomingMissile);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// if (self.enemy.health < 1) { remove(self); return; }
	if (E (self->enemy)->health < 1.0f)
	{
		bi::remove (self);
		return;
	}
	// if (ad_intermission_running > 0) { remove(self); return; }
	if (G->ad_intermission_running > 0.0f)
	{
		bi::remove (self);
		return;
	}
	// if (ad_cinematic_running > 0) { remove(self); return; }
	if (G->ad_cinematic_running > 0.0f)
	{
		bi::remove (self);
		return;
	}
	// if (self.waitmin < time) self.owner = self;
	if (self->waitmin < G->time)
	{
		self.set (&qfields::owner, self);
	}
	// if (self.owner.health < 1 && self.ad_no_trackondeath == ad_TRUE)
	t0 = QI (E (self->owner)->health < 1.0f);
	if (t0)
	{
		t1 = self->ad_no_trackondeath == G->TRUE_;
	}
	if (QF (t0) && t1)
	{
		// self.ad_no_trackondeath = ad_NEGATIVE;
		self.set (&qfields::ad_no_trackondeath, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.ad_no_trackondeath == ad_NEGATIVE) return;
	if (self->ad_no_trackondeath == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return;
	}
	// self.ad_finaldest = self.enemy.origin + self.v_angle;
	v0 = E (self->enemy)->origin + self->v_angle;
	self.set (&qfields::ad_finaldest, v0);
	// self.ad_attack_track = normalize(self.ad_finaldest - self.origin);
	self.set (&qfields::ad_attack_track, qbi::normalize (self->ad_finaldest - self->origin));
	// self.velocity = self.ad_attack_track * self.ad_attack_speed;
	v0 = self->ad_attack_track * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// self.angles = vectoangles(self.velocity);
	self.set (&qfields::angles, bi::vectoangles (self->velocity));
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.think = ad_Steer_HomingMissile;
	self.set (&qfields::think, G->ad_Steer_HomingMissile);
	// };
}

// ad/ad_ai_projectiles.qc:1156
void ad_Launch_HomingMissile (Ent self, glm::vec3 ad_orgofs, glm::vec3 ad_targofs, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_HomingMissile);
	float ad_dist, ad_flytime, t0;
	glm::vec3 ad_org, ad_dir, v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// if (ad_entity_pcontent(ad_org)) return;
	t0 = qc::ad_entity_pcontent (self, ad_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.owner = ad_newmis.ad_oldenemy = self;
	G->ad_newmis.set (&qfields::ad_oldenemy, self);
	G->ad_newmis.set (&qfields::owner, self);
	// ad_newmis.classname = "proj_rocket";  // obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_rocket);
	// ad_newmis.ad_classtype = ad_proj_type;   // Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJROCKETS;  // Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, G->ad_PARTICLE_STYLE_SRING);
	// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Default = large collision
	G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// ad_newmis.enemy = self.enemy;    // Used for homing target
	G->ad_newmis.set (&qfields::enemy, self->enemy);
	// ad_newmis.v_angle = ad_targofs;    // Store for later
	G->ad_newmis.set (&qfields::v_angle, ad_targofs);
	// ad_dir = normalize((self.enemy.origin + ad_newmis.v_angle) - ad_org);
	ad_dir = qbi::normalize ((E (self->enemy)->origin + E (G->ad_newmis)->v_angle) - ad_org);
	// ad_dist = vlen (self.enemy.origin - ad_org);
	ad_dist = qbi::vlen (E (self->enemy)->origin - ad_org);
	// ad_flytime = ad_dist * 0.002;
	ad_flytime = ad_dist * 0.00200000009f;
	// if (ad_flytime < 0.1) ad_flytime = 0.1;
	if (ad_flytime < 0.100000001f)
	{
		ad_flytime = 0.100000001f;
	}
	// ad_newmis.solid = ad_SOLID_BBOX;
	G->ad_newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// ad_newmis.touch = ad_Touch_HomingMissile;
	G->ad_newmis.set (&qfields::touch, G->ad_Touch_HomingMissile);
	// ad_newmis.nextthink = ad_flytime + time;
	G->ad_newmis.set (&qfields::nextthink, ad_flytime + G->time);
	// ad_newmis.think = ad_Steer_HomingMissile;
	G->ad_newmis.set (&qfields::think, G->ad_Steer_HomingMissile);
	// ad_newmis.ad_attack_speed = ad_proj_speed;
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	// if (self.ad_no_trackondeath == ad_NEGATIVE) ad_newmis.ad_no_trackondeath = ad_FALSE;
	if (self->ad_no_trackondeath == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, 0.0f);
		// else if (self.ad_no_trackondeath == ad_TRUE) ad_newmis.ad_no_trackondeath = ad_TRUE;
	}
	else if (self->ad_no_trackondeath == G->TRUE_)
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, G->TRUE_);
		// else if (ad_map_notrackondeath == ad_TRUE) ad_newmis.ad_no_trackondeath = ad_TRUE;
	}
	else if (G->ad_map_notrackondeath == G->TRUE_)
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, G->TRUE_);
		// else ad_newmis.ad_no_trackondeath = ad_FALSE;
	}
	else
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, 0.0f);
		// ad_newmis.waitmin = time + 3;
	}
	G->ad_newmis.set (&qfields::waitmin, G->time + 3.0f);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_PROJ_SHAL) {
	if (ad_proj_type == G->ad_CT_PROJ_SHAL)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_SHALGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHALGRN));
			// else setmodel(ad_newmis, ad_MODEL_PROJ_SHAL);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHAL));
			// ad_newmis.ad_dpp_name = ad_DPP_TEVORESPIKE;
		}
		G->ad_newmis.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEVORESPIKE));
		// else if (ad_proj_type == ad_CT_PROJ_SERG) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SERG)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_SHALGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHALGRN));
			// else setmodel(ad_newmis, ad_MODEL_PROJ_SERG);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SERG));
			// ad_newmis.ad_dpp_name = ad_DPP_TEEXPLODE;
		}
		G->ad_newmis.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEEXPLODE));
		// else if (ad_proj_type == ad_CT_PROJ_SHUB1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SHUB1)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_SHUB1);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHUB1));
		// ad_newmis.ad_dpp_name = ad_DPP_TEEXPLODE;
		G->ad_newmis.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEEXPLODE));
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// ad_dir = v_up*0.5;
		ad_dir = G->v_up * 0.5f;
	}
	// ad_newmis.ad_attack_track = ad_dir;
	G->ad_newmis.set (&qfields::ad_attack_track, ad_dir);
	// ad_newmis.velocity = ad_newmis.ad_attack_track * ad_newmis.ad_attack_speed;
	v0 = E (G->ad_newmis)->ad_attack_track * E (G->ad_newmis)->ad_attack_speed;
	G->ad_newmis.set (&qfields::velocity, v0);
	// ad_newmis.angles = vectoangles(self.velocity);
	bi::vectoangles (self->velocity);
	QSETV3 (G->ad_newmis, fld::angles, 477095, QV (OFS_RETURN));
	// ad_newmis.avelocity = ad_vecrand(100,200,ad_FALSE);
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand));
	QSETV3 (G->ad_newmis, fld::avelocity, 477101, QV (OFS_RETURN));
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);
	bi::setorigin (G->ad_newmis, ad_org);
	// };
}

// ad/ad_ai_projectiles.qc:1241
void ad_Touch_Missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Missile);
	float ad_lavadmg = F (77220); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t0))
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (self.ad_oldenemy) {  // stop packs of owners killing each other
	if (E (G->self)->ad_oldenemy)
	{
		// if (other.ad_classtype == self.ad_oldenemy.ad_classtype) return; }
		t1 = QI (E (E (G->self)->ad_oldenemy)->ad_classtype);
		if (E (G->other)->ad_classtype == QF (t1))
		{
			return;
		}
		// if (self.ad_classtype == ad_CT_PROJ_SKULLW && self.ad_th_updmissile != ad_SUB_Null) {
	}
	t0 = E (G->self)->ad_classtype == G->ad_CT_PROJ_SKULLW;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->ad_th_updmissile != G->ad_SUB_Null);
	}
	if (t0 && QF (t1))
	{
		// self.ad_th_updmissile(); return; }
		QCALLD (E (G->self)->ad_th_updmissile);
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if (ad_ai_immunebreakable(self.owner, other)) {
	t0 = qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f;
	if (QI (t0))
	{
		// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE,self.origin,ad_SOUND_RESIST_ROCKET);
		qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, E (G->self)->origin, Str (G->ad_SOUND_RESIST_ROCKET));
		// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 250.0f);
		}
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 300.0f, 50.0f, 150.0f);
		}
		// else {
		// if (ad_ai_foundbreakable(self.owner, other, ad_TRUE) && other.ad_brktrigmissile != 0) {
	}
	else
	{
		t0 = qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->owner.bits ())), G->other, G->TRUE_);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (G->other)->ad_brktrigmissile != 0.0f);
		}
		if (t0 && QF (t1))
		{
			// ad_trigger_ent(other, self.owner);
			qc::ad_trigger_ent (G->other, Ent (QI (E (G->self)->owner.bits ())));
			// else {
			// if (self.ad_classtype == ad_CT_PROJ_ROCKET) self.pos1 = ad_DAMAGE_RLPLAYER;
		}
		else
		{
			if (E (G->self)->ad_classtype == G->ad_CT_PROJ_ROCKET)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLPLAYER);
				// else if (self.ad_classtype == ad_CT_PROJ_LAVA) {self.pos1 = ad_DAMAGE_RLPLAYER; ad_lavadmg=ad_TRUE;}
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_LAVA)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLPLAYER);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_CHTHON) {self.pos1 = self.owner.pos2; ad_lavadmg=ad_TRUE;}
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_CHTHON)
			{
				v0 = E (E (G->self)->owner)->pos2;
				game::self ().set (&qfields::pos1, v0);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_FIRETOP) {self.pos1 = ad_DAMAGE_RLFIRETOP; ad_lavadmg=ad_TRUE;}
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_FIRETOP)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLFIRETOP);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_EIDO1) self.pos1 = ad_DAMAGE_RLEIDO;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_EIDO1)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLEIDO);
				// else if (self.ad_classtype == ad_CT_PROJ_ICEG1) self.pos1 = ad_DAMAGE_RLICEG;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_ICEG1)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLICEG);
				// else if (self.ad_classtype == ad_CT_PROJ_BLORD2) self.pos1 = ad_DAMAGE_RLBLORD;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_BLORD2)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLBLORD);
				// else if (self.ad_classtype == ad_CT_PROJ_BLORD) {
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_BLORD)
			{
				// self.pos1 = ad_DAMAGE_RLBLORD;
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLBLORD);
				// self.oldorigin = self.origin;
				game::self ().set (&qfields::oldorigin, E (G->self)->origin);
				// self.origin = self.origin - 8*normalize(self.velocity);
				v0 = E (G->self)->origin;
				v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
				game::self ().set (&qfields::origin, v0 - v1);
				// self.ad_gib1mdl = ad_MODEL_PROJ_BLORD1S;
				game::self ().set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_BLORD1S));
				// self.ad_gib1frame = 9;
				game::self ().set (&qfields::ad_gib1frame, 9.0f);
				// ad_ThrowGib(11, rint(0.5 + random()*3) );
				t0 = qbi::random () * 3.0f;
				qc::ad_ThrowGib (game::self (), 11.0f, qbi::rint (0.5f + t0));
				// self.origin = self.oldorigin;
				game::self ().set (&qfields::origin, E (G->self)->oldorigin);
				// else if (self.ad_classtype == ad_CT_PROJ_ARMY) self.pos1 = ad_DAMAGE_RLARMY;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_ARMY)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLARMY);
				// else if (self.ad_classtype == ad_CT_PROJ_SWEEP1) self.pos1 = ad_DAMAGE_RLSWEEPER;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SWEEP1)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_DGUARDQ) {self.pos1 = ad_DAMAGE_RLDGUARDQ; ad_lavadmg=ad_TRUE;}
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_DGUARDQ)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLDGUARDQ);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_DROLE) {self.pos1 = ad_DAMAGE_RLDROLE; ad_lavadmg=ad_TRUE;}
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_DROLE)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLDROLE);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_FURY1) self.pos1 = ad_DAMAGE_RLFURY;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_FURY1)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLICEG);
				// else if (self.ad_classtype == ad_CT_PROJ_DPRINCE1) self.pos1 = ad_DAMAGE_RLDPRINCE;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_DPRINCE1)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLICEG);
				// else if (self.ad_classtype == ad_CT_PROJ_GARG) {self.pos1 = ad_DAMAGE_RLGARG; ad_lavadmg=ad_TRUE;}
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_GARG)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLBLORD);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_JIM2) self.pos1 = ad_DAMAGE_RLJIM2;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_JIM2)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLEIDO);
				// else if (self.ad_classtype == ad_CT_PROJ_SKULLW) self.pos1 = ad_DAMAGE_RLSKULLW;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SKULLW)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLSKULLW);
				// else if (self.ad_classtype == ad_CT_PROJ_DEFLECT1) self.pos1 = ad_DAMAGE_RLDEFLECT;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_DEFLECT1)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLSKULLW);
				// else if (self.ad_classtype == ad_CT_PROJ_SEEKER) self.pos1 = ad_DAMAGE_RLSEEKER;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_SEEKER)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLEIDO);
				// else if (self.ad_classtype == ad_CT_PROJ_MAMMOTH) self.pos1 = ad_DAMAGE_RLMAMMOTH;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_MAMMOTH)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_JUDGER) self.pos1 = ad_DAMAGE_RLJUDGE;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_JUDGER)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_JUSTICER) self.pos1 = ad_DAMAGE_RLJUDGE;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_JUSTICER)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_RAINDEER) self.pos1 = ad_DAMAGE_RLRAINDEER;
			}
			else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_RAINDEER)
			{
				game::self ().set (&qfields::pos1, G->ad_DAMAGE_RLICEG);
			}
			// if (other.ad_classgroup == ad_CG_ZOMBIE) {
			if (E (G->other)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				// if (self.pos1_x < ad_DAMAGE_RLKILLZOM) self.pos1_x = ad_DAMAGE_RLKILLZOM;
				if (E (G->self)->pos1.x < G->VR_MELEE_TIPJUMP_)
				{
					QSETF (G->self, fld::pos1, 477373, G->VR_MELEE_TIPJUMP_);
				}
				// self.dmg = self.pos1_x + (random() * self.pos1_y);
			}
			t0 = E (G->self)->pos1.x;
			F (OFS_RETURN) = qbi::random ();
			t0 = t0 + (F (OFS_RETURN) * E (G->self)->pos1.y);
			game::self ().set (&qfields::dmg, t0);
			// if (other.ad_resist_rockets != 0)
			if (E (G->other)->ad_resist_rockets != 0.0f)
			{
				// self.dmg = ad_Resist_Damage(other, ad_IT_ROCKETS, self.dmg);
				F (OFS_RETURN) = qc::ad_Resist_Damage (G->other, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, E (G->self)->dmg);
				game::self ().set (&qfields::dmg, F (OFS_RETURN));
			}
			// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTLAVASHIELD && ad_lavadmg == ad_TRUE) {
			t0 = (float)((int)E (G->other)->flags & (int)G->FL_CLIENT_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)E (G->other)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
			}
			t0 = t0 && QF (t1);
			if (t0 && (ad_lavadmg == G->TRUE_))
			{
				// ad_PlayLavaShieldSound(other);
				qc::ad_PlayLavaShieldSound (G->other);
				// self.dmg = floor(self.dmg * 0.5);
				game::self ().set (&qfields::dmg, qbi::floor (E (G->self)->dmg * 0.5f));
				// if (self.dmg <= 0) self.dmg = 0;
				if (E (G->self)->dmg <= 0.0f)
				{
					game::self ().set (&qfields::dmg, 0.0f);
				}
				// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTBLASTBELT) {
			}
			t0 = (float)((int)E (G->other)->flags & (int)G->FL_CLIENT_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)E (G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			}
			if (t0 && QF (t1))
			{
				// ad_PlayBlastBeltSound(other); // Play impact sound
				qc::ad_PlayBlastBeltSound (G->other);
				// if (other.health > 0) {
				if (E (G->other)->health > 0.0f)
				{
					// if (self.dmg <= 0 && self.pos1_z > 0)
					t0 = E (G->self)->dmg <= 0.0f;
					if (QI (t0))
					{
						t1 = QI (E (G->self)->pos1.z > 0.0f);
					}
					if (t0 && QF (t1))
					{
						// ad_T_Damage (other, self, self.owner, self.pos1_z*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->owner.bits ())),
						                 E (G->self)->pos1.z * G->cVR_Forcegrab_AfterFoe,
						                 G->TRUE_);
						// else if (self.dmg > 0)
					}
					else if (E (G->self)->dmg > 0.0f)
					{
						// ad_T_Damage (other, self, self.owner, self.dmg*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->owner.bits ())),
						                 E (G->self)->dmg * G->cVR_Forcegrab_AfterFoe,
						                 G->TRUE_);
					}
					// if (self.pos1_z > 0)
				}
				if (E (G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.owner, self.pos1_z, other, ad_DAMAGEALL);
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->owner.bits ())),
					                       E (G->self)->pos1.z,
					                       G->other,
					                       G->FL_CLIENT_);
				}
				// else {
				// if (self.dmg > 0 && other.health > 0)
			}
			else
			{
				t0 = E (G->self)->dmg > 0.0f;
				if (QI (t0))
				{
					t1 = QI (E (G->other)->health > 0.0f);
				}
				if (t0 && QF (t1))
				{
					// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
					qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->TRUE_);
				}
				// if (self.pos1_z > 0)
				if (E (G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.owner, self.pos1_z, other, ad_DAMAGEALL);
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->owner.bits ())),
					                       E (G->self)->pos1.z,
					                       G->other,
					                       G->FL_CLIENT_);
				}
				// if (other.ad_resist_rockets > 0) ad_Resist_Rockets(other, self.origin);
			}
		}
		if (E (G->other)->ad_resist_rockets > 0.0f)
		{
			qc::ad_Resist_Rockets (G->other, E (G->self)->origin);
			// else {
			// if (self.ad_poisonous == ad_TRUE) {
		}
		else
		{
			if (E (G->self)->ad_poisonous == G->TRUE_)
			{
				// self.height = ad_EXPLODE_POISON_MED;
				game::self ().set (&qfields::height, G->VR_GUARD_NEAR_);
				// ad_PoisonDeBuff(other);
				qc::ad_PoisonDeBuff (G->other);
			}
			// self.origin = self.origin - 8*normalize(self.velocity);
			v0 = E (G->self)->origin;
			v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
			game::self ().set (&qfields::origin, v0 - v1);
			// if (self.height < ad_EXPLODE_PLASMA_SMALL) {
			if (E (G->self)->height < G->IID_WETSUIT_)
			{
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
			}
			// if (self.noise == "") self.noise = ad_SOUND_REXP3;
			if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
			}
			// ad_SpawnExplosion(self.height, self.origin, self.noise);
			qc::ad_SpawnExplosion (E (G->self)->height, E (G->self)->origin, Str (QI (E (G->self)->noise.bits ())));
			// ad_entity_remove(self, 1);
		}
	}
	qc::ad_entity_remove (G->self, 1.0f);
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// };
}

// ad/ad_ai_projectiles.qc:1407
void ad_Puff_Missile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Puff_Missile);
	// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin, "");
	QSETV (OFS_PARM1, self->origin);
	F (OFS_PARM0) = G->IID_EARTHQUAKE_;
	I (OFS_PARM2) = qstr::empty.id ();
	QCPP_CALL (477541, 3, qct::ad_SpawnExplosion);
	// ad_entity_remove(self, 0.1);
	qc::ad_entity_remove (self, 0.100000001f);
	// };
}

// ad/ad_ai_projectiles.qc:1414
void ad_T_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_T_MissileTouch);
	// void() ad_T_MissileTouch = { ad_Touch_Missile(); };
	qc::ad_Touch_Missile ();
}

// ad/ad_ai_projectiles.qc:1418
void ad_Steer_LimitedMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Steer_LimitedMissile);
	float ad_veclen, ad_vecdist, t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (ad_intermission_running > 0) { ad_Puff_Missile(); return; }
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_Puff_Missile (self);
		return;
	}
	// if (ad_cinematic_running > 0) { ad_Puff_Missile(); return; }
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::ad_Puff_Missile (self);
		return;
	}
	// if (self.ad_attack_finished < time) {
	if (self->ad_attack_finished < G->time)
	{
		// if (self.ad_part_qctrail == 0) ad_Puff_Missile();
		if (self->ad_part_qctrail == 0.0f)
		{
			qc::ad_Puff_Missile (self);
		}
		// return;
		return;
	}
	// if (self.ad_attack_instant == ad_TRUE && self.noise1 != "")
	t0 = self->ad_attack_instant == G->TRUE_;
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (self->noise1, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// sound (self, ad_CHAN_WEAPON, self.noise1, 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, self->noise1, 1.0f, G->TRUE_);
	}
	// self.ad_attack_instant = ad_FALSE;
	self.set (&qfields::ad_attack_instant, 0.0f);
	// if (self.owner.health < 1) self.ad_attack_disabled = ad_TRUE;
	if (E (self->owner)->health < 1.0f)
	{
		self.set (&qfields::ad_attack_disabled, G->TRUE_);
		// else if (self.enemy.health < 1) self.ad_attack_disabled = ad_TRUE;
	}
	else if (E (self->enemy)->health < 1.0f)
	{
		self.set (&qfields::ad_attack_disabled, G->TRUE_);
	}
	// self.think = ad_Steer_LimitedMissile;
	self.set (&qfields::think, G->ad_Steer_LimitedMissile);
	// self.nextthink =  time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if ( self.count > (5 + (ad_skill*5)) ) self.ad_attack_disabled = ad_TRUE;
	if (self->count > (5.0f + (G->ad_skill * 5.0f)))
	{
		self.set (&qfields::ad_attack_disabled, G->TRUE_);
	}
	// if (!self.ad_attack_disabled) {
	if (!QI (self->ad_attack_disabled))
	{
		// ad_veclen = vlen(self.enemy.origin - self.origin);
		ad_veclen = qbi::vlen (E (self->enemy)->origin - self->origin);
		// ad_vecdist = ad_SPEED_ROCSTEERDIS - (ad_skill * ad_SPEED_ROCSTEERDISSKILL);
		ad_vecdist = G->ad_SPEED_ROCSTEERDIS - (G->ad_skill * G->VR_MELEE_JUMP_);
		// if (ad_veclen < ad_vecdist) self.ad_attack_disabled = ad_TRUE;
		if (ad_veclen < ad_vecdist)
		{
			self.set (&qfields::ad_attack_disabled, G->TRUE_);
			// else {
			// traceline(self.owner.origin + self.ad_attack_offset, self.ad_attack_origin, ad_TRUE, self.owner);
		}
		else
		{
			bi::traceline (E (self->owner)->origin + self->ad_attack_offset, self->ad_attack_origin, G->TRUE_, self->owner);
			// if (trace_fraction == 1) {
			if (G->trace_fraction == 1.0f)
			{
				// self.ad_attack_origin = self.enemy.origin;
				v0 = E (self->enemy)->origin;
				self.set (&qfields::ad_attack_origin, v0);
				// self.ad_attack_track = self.ad_attack_origin - self.origin;
				self.set (&qfields::ad_attack_track, self->ad_attack_origin - self->origin);
				// if (self.ad_attack_steering < 1) {
				if (self->ad_attack_steering < 1.0f)
				{
					// self.ad_attack_track = self.ad_attack_track * self.ad_attack_steering;
					v0 = self->ad_attack_track * self->ad_attack_steering;
					self.set (&qfields::ad_attack_track, v0);
					// self.ad_attack_steering = self.ad_attack_steering + ad_SPEED_ROCSTEERINCACC;
					self.set (&qfields::ad_attack_steering, self->ad_attack_steering + G->VR_MELEE_RELOAD_FROM_);
				}
				// self.ad_attack_track = normalize(self.ad_attack_track);
				self.set (&qfields::ad_attack_track, qbi::normalize (self->ad_attack_track));
				// else self.ad_attack_disabled = ad_TRUE;
			}
			else
			{
				self.set (&qfields::ad_attack_disabled, G->TRUE_);
				// if (self.ad_attack_speed < self.ad_attack_maxspeed) {
			}
		}
	}
	if (self->ad_attack_speed < self->ad_attack_maxspeed)
	{
		// self.ad_attack_speed = self.ad_attack_speed + ad_SPEED_ROCSTEERINC + (ad_skill * ad_SPEED_ROCSTEERINCSKILL);
		t0 = (self->ad_attack_speed + G->ad_PARTICLE_STYLE_FLAMES) + (G->ad_skill * G->MOVETYPE_BOUNCE_);
		self.set (&qfields::ad_attack_speed, t0);
		// if (self.ad_attack_speed > self.ad_attack_maxspeed) self.ad_attack_speed = self.ad_attack_maxspeed;
		if (self->ad_attack_speed > self->ad_attack_maxspeed)
		{
			self.set (&qfields::ad_attack_speed, self->ad_attack_maxspeed);
		}
		// self.velocity = self.ad_attack_track * self.ad_attack_speed;
	}
	v0 = self->ad_attack_track * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// if (self.ad_attack_angle) self.angles = vectoangles(self.velocity);
	if (self->ad_attack_angle != 0.0f)
	{
		self.set (&qfields::angles, bi::vectoangles (self->velocity));
	}
	// };
}

// ad/ad_ai_projectiles.qc:1517
void ad_Launch_Missile (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Missile);
	float t0;
	glm::vec3 v0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, G->TRUE_);
	// if (ad_entity_pcontent(ad_org)) return;
	t0 = qc::ad_entity_pcontent (self, ad_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.owner = self;
	G->ad_newmis.set (&qfields::owner, self);
	// ad_newmis.classname = "proj_rocket"; // obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_rocket);
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJROCKETS; // Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, G->ad_PARTICLE_STYLE_SRING);
	// if (self.ad_classtype == ad_CT_PLAYER) {
	if (self->ad_classtype == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			G->ad_newmis.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
			// else {
			// ad_newmis.movetype = ad_MOVETYPE_FLY;
		}
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// if (self.ad_classtype == ad_CT_MONGARGOYLE) ad_newmis.ad_oldenemy = self;
		if (self->ad_classtype == G->ad_CT_MONGARGOYLE)
		{
			G->ad_newmis.set (&qfields::ad_oldenemy, self);
		}
		// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	G->ad_newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark (G->ad_newmis);
	// ad_newmis.touch = ad_Touch_Missile;    // Default touch/impact
	G->ad_newmis.set (&qfields::touch, G->ad_Touch_Missile);
	// ad_newmis.height = ad_EXPLODE_SMALL;    // Default impact sound
	G->ad_newmis.set (&qfields::height, G->TRUE_);
	// ad_newmis.ad_attack_speed = ad_newmis.ad_attack_maxspeed = ad_proj_speed; // current/max speed
	G->ad_newmis.set (&qfields::ad_attack_maxspeed, ad_proj_speed);
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous; // Take poison from owner (firing)
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	// ad_newmis.ad_attack_finished = time + ad_LIFE_ROCKET;// Used later for steering
	G->ad_newmis.set (&qfields::ad_attack_finished, G->time + G->AID_LAVA_NAILS_);
	// ad_newmis.nextthink = ad_newmis.ad_attack_finished; // End of projectile life
	G->ad_newmis.set (&qfields::nextthink, E (G->ad_newmis)->ad_attack_finished);
	// ad_newmis.think = ad_SUB_Remove;
	G->ad_newmis.set (&qfields::think, G->ad_SUB_Remove);
	// if (ad_proj_type == ad_CT_PROJ_ROCKET) setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
	if (ad_proj_type == G->ad_CT_PROJ_ROCKET)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		// else if (ad_proj_type == ad_CT_PROJ_GARG) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_GARG)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_GARGOYLEGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GARGOYLEGRN));
			// else setmodel(ad_newmis, ad_MODEL_PROJ_GARGOYLE);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GARGOYLE));
			// else if (ad_proj_type == ad_CT_PROJ_FURY1) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FURY1)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_SHALGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHALGRN));
			// else setmodel(ad_newmis, ad_MODEL_PROJ_FURY1);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FURY1));
			// else if (ad_proj_type == ad_CT_PROJ_SKULLW) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SKULLW)
	{
		// if (ad_newmis.ad_poisonous) {
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			// setmodel (ad_newmis, ad_MODEL_PROJ_SWSKULLP);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWSKULLP));
			// ad_newmis.ad_th_updmissile = self.ad_th_updmissile;
			G->ad_newmis.set (&qfields::ad_th_updmissile, self->ad_th_updmissile);
			// else {
			// setmodel(ad_newmis, ad_MODEL_PROJ_SWSKULL);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWSKULL));
			// ad_newmis.ad_th_updmissile = ad_SUB_Null;
			G->ad_newmis.set (&qfields::ad_th_updmissile, G->ad_SUB_Null);
			// else if (ad_proj_type == ad_CT_PROJ_DGUARDQ) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DGUARDQ)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_DGUARDQ);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DGUARDQ));
		// ad_newmis.noise = "dguard/hit.wav";
		G->ad_newmis.set (&qfields::noise, qstr::dguard_hit_wav);
		// else if (ad_proj_type == ad_CT_PROJ_DROLE) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DROLE)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_DROLEGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DROLEGRN));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_DROLE);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DROLE));
			// ad_newmis.noise = "drole/r_explode.wav";
		}
		G->ad_newmis.set (&qfields::noise, qstr::drole_r_explode_wav);
		// ad_newmis.nextthink = time + 0.025;
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.0250000004f);
		// ad_newmis.think = self.ad_th_updmissile;
		G->ad_newmis.set (&qfields::think, self->ad_th_updmissile);
		// else if (ad_proj_type == ad_CT_PROJ_RAINDEER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_RAINDEER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_RAIND);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_RAIND));
		// ad_newmis.noise = "xmas/raindeer/hit.wav";
		G->ad_newmis.set (&qfields::noise, qstr::xmas_raindeer_hit_wav);
		// else if (ad_proj_type == ad_CT_PROJ_BLORD) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BLORD)
	{
		// if (self.spawnflags & ad_MON_BOGL_STRONG) {
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_newmis.ad_classtype = ad_CT_PROJ_BLORD2;
			G->ad_newmis.set (&qfields::ad_classtype, G->ad_CT_PROJ_BLORD2);
			// setmodel (ad_newmis, ad_MODEL_PROJ_BLORD2B);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORD2B));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORD1B));
			// ad_newmis.frame = 7; // Large size
		}
		G->ad_newmis.set (&qfields::frame, 7.0f);
		// ad_newmis.noise = "boglord/slime_explode.wav";
		G->ad_newmis.set (&qfields::noise, qstr::boglord_slime_explode_wav);
		// else if (ad_proj_type == ad_CT_PROJ_JIM2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_JIM2)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		// ad_newmis.noise = "jim/rocket_hit.wav";
		G->ad_newmis.set (&qfields::noise, qstr::jim_rocket_hit_wav);
		// else if (ad_proj_type == ad_CT_PROJ_SEEKER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SEEKER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		// ad_newmis.noise = "seeker/rocket_hit.wav";
		G->ad_newmis.set (&qfields::noise, qstr::seeker_rocket_hit_wav);
		// else if (ad_proj_type == ad_CT_PROJ_LAVA) setmodel (ad_newmis, ad_MODEL_PROJ_LAVA);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_LAVA)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LAVA));
		// else if (ad_proj_type == ad_CT_PROJ_FIRETOP) setmodel (ad_newmis, ad_MODEL_PROJ_LAVA);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FIRETOP)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LAVA));
		// else if (ad_proj_type == ad_CT_PROJ_CHTHON) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_CHTHON)
	{
		// if (self.spawnflags & ad_MON_CHTHON_GREEN) setmodel (ad_newmis, ad_MODEL_PROJ_SLIME);
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SLIME));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_LAVA);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LAVA));
			// else if (ad_proj_type == ad_CT_PROJ_EIDO1) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_EIDO1)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_EIDO1);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_EIDO1));
		// ad_newmis.frame = 7;
		G->ad_newmis.set (&qfields::frame, 7.0f);
		// if (random() < 0.5) ad_newmis.noise = "eidolon/rock_hit1.wav";
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			G->ad_newmis.set (&qfields::noise, qstr::eidolon_rock_hit1_wav);
			// else ad_newmis.noise = "eidolon/rock_hit2.wav";
		}
		else
		{
			G->ad_newmis.set (&qfields::noise, qstr::eidolon_rock_hit2_wav);
			// if (random() < 0.5) ad_newmis.height = ad_EXPLODE_MED;
		}
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			G->ad_newmis.set (&qfields::height, G->VR_ATT_DAGGER_);
		}
		// else if (ad_proj_type == ad_CT_PROJ_ICEG1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_ICEG1)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_GSHARD);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GSHARD));
		// ad_newmis.noise = "golem/iceshard_impact.wav";
		G->ad_newmis.set (&qfields::noise, qstr::golem_iceshard_impact_wav);
		// ad_newmis.height = ad_EXPLODE_ICE_BIG;
		G->ad_newmis.set (&qfields::height, G->IID_MULTI_ROCKETS_);
		// ad_newmis.nextthink = time + 0.1;
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
		// ad_newmis.think = self.ad_th_updmissile;
		G->ad_newmis.set (&qfields::think, self->ad_th_updmissile);
		// ad_newmis.pos1 = self.enemy.origin;
		v0 = E (self->enemy)->origin;
		G->ad_newmis.set (&qfields::pos1, v0);
		// else if (ad_proj_type == ad_CT_PROJ_ARMY) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_ARMY)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_ROCKETGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKETGRN));
			// else setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
			// ad_newmis.noise = "soldier/rocket_hit.wav";
		}
		G->ad_newmis.set (&qfields::noise, qstr::soldier_rocket_hit_wav);
		// ad_newmis.ad_attack_speed = 200;
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE;
		G->ad_newmis.set (&qfields::ad_attack_rage, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE;
		G->ad_newmis.set (&qfields::ad_attack_angle, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_DEFLECT1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DEFLECT1)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_ROCKETGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKETGRN));
			// else setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
			// ad_newmis.noise = "deflector/rocket_hit.wav";
		}
		G->ad_newmis.set (&qfields::noise, qstr::deflector_rocket_hit_wav);
		// ad_newmis.ad_attack_speed = 200;
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_DPRINCE1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DPRINCE1)
	{
		// setmodel(ad_newmis, self.ad_attack_proj1);
		bi::setmodel (G->ad_newmis, self->ad_attack_proj1);
		// ad_newmis.ad_part_qctrail = ad_TRUE; // Custom trail
		G->ad_newmis.set (&qfields::ad_part_qctrail, G->TRUE_);
		// ad_newmis.ad_part_style = self.ad_part_style;
		G->ad_newmis.set (&qfields::ad_part_style, self->ad_part_style);
		// ad_newmis.ad_part_trstyle = self.ad_part_trstyle;
		G->ad_newmis.set (&qfields::ad_part_trstyle, self->ad_part_trstyle);
		// ad_newmis.ad_dpp_name = self.ad_dpp_name;
		G->ad_newmis.set (&qfields::ad_dpp_name, self->ad_dpp_name);
		// ad_newmis.ad_attack_speed = 100;
		G->ad_newmis.set (&qfields::ad_attack_speed, 100.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_JUDGER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_JUDGER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_JUDGER);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_JUDGER));
		// ad_newmis.noise = "judge/magic_hit.wav";
		G->ad_newmis.set (&qfields::noise, qstr::judge_magic_hit_wav);
		// ad_newmis.ad_attack_speed = 100;
		G->ad_newmis.set (&qfields::ad_attack_speed, 100.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, G->TRUE_);
		// ad_newmis.ad_attack_offset = '0 0 32'; // Really tall
		G->ad_newmis.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 32.0f));
		// ad_newmis.ad_attack_steering = 0.5;
		G->ad_newmis.set (&qfields::ad_attack_steering, 0.5f);
		// else if (ad_proj_type == ad_CT_PROJ_JUSTICER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_JUSTICER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_JUDGER);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_JUDGER));
		// else if (ad_proj_type == ad_CT_PROJ_MAMMOTH) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MAMMOTH)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		// ad_newmis.noise = "mammoth/rocket_hit.wav";
		G->ad_newmis.set (&qfields::noise, qstr::mammoth_rocket_hit_wav);
		// ad_newmis.ad_attack_speed = 200;
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_SWEEP1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SWEEP1)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_SWEEPER1);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWEEPER1));
		// ad_newmis.noise = "sweeper/mine_hit.wav";
		G->ad_newmis.set (&qfields::noise, qstr::sweeper_mine_hit_wav);
		// ad_newmis.ad_attack_instant = ad_TRUE;
		G->ad_newmis.set (&qfields::ad_attack_instant, G->TRUE_);
		// ad_newmis.noise1 = "sweeper/mine_fire.wav";
		G->ad_newmis.set (&qfields::noise1, qstr::sweeper_mine_fire_wav);
		// ad_newmis.ad_attack_speed = 200;
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, G->TRUE_);
	}
	// if (ad_newmis.ad_attack_rage == ad_TRUE) {
	if (E (G->ad_newmis)->ad_attack_rage == G->TRUE_)
	{
		// ad_newmis.ad_attack_track = ad_dir;
		G->ad_newmis.set (&qfields::ad_attack_track, ad_dir);
		// if (ad_newmis.ad_attack_steering == 0)
		if (E (G->ad_newmis)->ad_attack_steering == 0.0f)
		{
			// ad_newmis.ad_attack_steering = ad_SPEED_ROCSTEERBASE;
			G->ad_newmis.set (&qfields::ad_attack_steering, G->VR_SLAP_RADIAL_);
		}
		// ad_newmis.enemy = ad_SUB_entEnemyTarget();
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		G->ad_newmis.set (&qfields::enemy, Ent (I (OFS_RETURN)));
		// ad_newmis.ad_attack_origin = ad_newmis.enemy.origin;
		v0 = E (E (G->ad_newmis)->enemy)->origin;
		G->ad_newmis.set (&qfields::ad_attack_origin, v0);
		// ad_newmis.ad_attack_disabled = ad_FALSE;
		G->ad_newmis.set (&qfields::ad_attack_disabled, 0.0f);
		// ad_newmis.ad_part_exitpuff = ad_TRUE;
		G->ad_newmis.set (&qfields::ad_part_exitpuff, G->TRUE_);
		// if (ad_newmis.ad_part_qctrail == ad_TRUE ) {
		if (E (G->ad_newmis)->ad_part_qctrail == G->TRUE_)
		{
			// ad_newmis.ad_part_secfunc = ad_Steer_LimitedMissile;
			G->ad_newmis.set (&qfields::ad_part_secfunc, G->ad_Steer_LimitedMissile);
			// ad_newmis.ad_part_sectimer = time + 0.1;
			G->ad_newmis.set (&qfields::ad_part_sectimer, G->time + 0.100000001f);
			// else {
			// ad_newmis.think = ad_Steer_LimitedMissile;
		}
		else
		{
			G->ad_newmis.set (&qfields::think, G->ad_Steer_LimitedMissile);
			// ad_newmis.nextthink = time + 0.1;
			G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
			// ad_newmis.velocity = ad_dir * ad_newmis.ad_attack_maxspeed;
		}
	}
	v0 = ad_dir * E (G->ad_newmis)->ad_attack_maxspeed;
	G->ad_newmis.set (&qfields::velocity, v0);
	// ad_newmis.avelocity = ad_avel;
	G->ad_newmis.set (&qfields::avelocity, ad_avel);
	// ad_newmis.angles = vectoangles(ad_newmis.velocity);
	bi::vectoangles (E (G->ad_newmis)->velocity);
	QSETV3 (G->ad_newmis, fld::angles, 478104, QV (OFS_RETURN));
	// ad_newmis.oldorigin = ad_newmis.origin = ad_org; // Save starting origin
	G->ad_newmis.set (&qfields::origin, ad_org);
	G->ad_newmis.set (&qfields::oldorigin, ad_org);
	// setorigin (ad_newmis, ad_newmis.origin);  // Move to start point
	bi::setorigin (G->ad_newmis, E (G->ad_newmis)->origin);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_newmis.ad_part_qctrail == ad_TRUE ) {
	if (E (G->ad_newmis)->ad_part_qctrail == G->TRUE_)
	{
		// if (ad_ext_dppart && ad_newmis.ad_dpp_name != "") {
		t0 = G->ad_ext_dppart != 0.0f;
		if (QI (t0))
		{
			t0 = QCPP_SNE (E (G->ad_newmis)->ad_dpp_name, qstr::empty);
		}
		if (G->ad_ext_dppart && t0)
		{
			// ad_newmis.ad_traileffectnum = particleeffectnum(ad_newmis.ad_dpp_name);
			bi::particleeffectnum (E (G->ad_newmis)->ad_dpp_name);
			G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
			// ad_newmis.effects = 0;
			G->ad_newmis.set (&qfields::effects, 0.0f);
		}
		// ad_Default_ParticleTrail(ad_newmis);
		qc::ad_Default_ParticleTrail (G->ad_newmis);
		// ad_newmis.think = ad_Custom_ParticleTrail;
		G->ad_newmis.set (&qfields::think, G->ad_Custom_ParticleTrail);
		// ad_newmis.nextthink = time + 0.02;
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.0199999996f);
	}
	// VR_AD_Ordnance(ad_newmis);
	qc::VR_AD_Ordnance (G->ad_newmis);
	// };
}

// ad/ad_ai_projectiles.qc:1759
void ad_Explode_Grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Explode_Grenade);
	float t0, t1;
	glm::vec3 v0, v1;
	// if (self.state == ad_STATE_DISABLED) return;
	if (E (G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// self.touch = ad_SUB_Null;
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.state = ad_STATE_DISABLED;
	game::self ().set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.ad_classtype == ad_CT_PROJ_GLMON) self.dmg = ad_DAMAGE_MONGRENADE;
	if (E (G->self)->ad_classtype == G->ad_CT_PROJ_GLMON)
	{
		game::self ().set (&qfields::dmg, G->IID_ANTIGRAV_);
		// else if (self.ad_classtype == ad_CT_PROJ_MEGG) self.dmg = 0;
	}
	else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_MEGG)
	{
		game::self ().set (&qfields::dmg, 0.0f);
		// else if (self.ad_classtype == ad_CT_PROJ_NOUR2) {
	}
	else if (E (G->self)->ad_classtype == G->ad_CT_PROJ_NOUR2)
	{
		// self.dmg = ad_DAMAGE_MONGRENADE;
		game::self ().set (&qfields::dmg, G->IID_ANTIGRAV_);
		// self.oldorigin = self.origin;
		game::self ().set (&qfields::oldorigin, E (G->self)->origin);
		// self.origin = self.origin - 8*normalize(self.velocity);
		v0 = E (G->self)->origin;
		v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
		game::self ().set (&qfields::origin, v0 - v1);
		// self.ad_gib1mdl = ad_MODEL_PROJ_NOUR2S;
		game::self ().set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_NOUR2S));
		// self.ad_gib1sound = ad_GIB_IMPACT_ACID;
		game::self ().set (&qfields::ad_gib1sound, G->AID_LAVA_NAILS_);
		// self.max_health = ad_MON_GIBFOUNTAIN;
		game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
		// self.ad_gib1frame = 9;
		game::self ().set (&qfields::ad_gib1frame, 9.0f);
		// self.ad_gibtype = ad_GIBTYPE_POISON;
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_gibpartstyle = ad_PARTICLE_BURST_YELLOW;
		game::self ().set (&qfields::ad_gibpartstyle, G->TRUE_);
		// self.ad_gib1dmg = rint( 2 + (random() * ad_skill) );
		F (OFS_RETURN) = qbi::random ();
		F (OFS_RETURN) = qbi::rint (2.0f + (F (OFS_RETURN) * G->ad_skill));
		game::self ().set (&qfields::ad_gib1dmg, F (OFS_RETURN));
		// self.ad_gib1exp = ad_EXPLODE_BURST_POISON;
		game::self ().set (&qfields::ad_gib1exp, G->QVR_DECAL_MELEEMARK_);
		// ad_ThrowGib(11, rint( 1 + random() * (1 + ad_skill) ));
		F (OFS_RETURN) = qbi::random ();
		F (OFS_RETURN) = qbi::rint (1.0f + (F (OFS_RETURN) * (1.0f + G->ad_skill)));
		qc::ad_ThrowGib (game::self (), 11.0f, F (OFS_RETURN));
		// self.origin = self.oldorigin;
		game::self ().set (&qfields::origin, E (G->self)->oldorigin);
		// self.noise = "nour/explode2.wav";
		game::self ().set (&qfields::noise, qstr::nour_explode2_wav);
		// else if (!self.dmg) self.dmg = ad_DAMAGE_PLAYGRENADE;
	}
	else if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, G->TOOCLOSE_CHARMER_DISTANCE_);
	}
	// if (self.dmg > 0)
	if (E (G->self)->dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self.owner, self.dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->world, G->FL_CLIENT_);
	}
	// if (self.ad_activate.flags & ad_FL_CLIENT && self.ad_activate.takedamage == ad_DAMAGE_AIM
	t0 = (float)((int)E (E (G->self)->ad_activate)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (E (G->self)->ad_activate)->takedamage == G->VR_ATT_DAGGER_;
	}
	t0 = t0 && t1;
	// && self.ad_activate.ad_moditems & ad_IT_ARTBLASTBELT ) {
	if (QI (t0))
	{
		t1 = (float)((int)E (E (G->self)->ad_activate)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (t0 && t1)
	{
		// ad_PlayBlastBeltSound(other); // Play impact sound
		qc::ad_PlayBlastBeltSound (G->other);
		// if (self.dmg > 0 && self.ad_activate.health > 0)
		if (E (G->self)->dmg > 0.0f && E (E (G->self)->ad_activate)->health > 0.0f)
		{
			// ad_T_Damage (self.ad_activate, self, self.owner, self.dmg*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
			qc::ad_T_Damage (Ent (QI (E (G->self)->ad_activate.bits ())),
			                 G->self,
			                 Ent (QI (E (G->self)->owner.bits ())),
			                 E (G->self)->dmg * G->cVR_Forcegrab_AfterFoe,
			                 G->TRUE_);
		}
		// if (self.ad_activate.ad_resist_rockets > 0)
	}
	if (E (E (G->self)->ad_activate)->ad_resist_rockets > 0.0f)
	{
		// ad_Resist_Rockets(self.ad_activate, self.origin);
		qc::ad_Resist_Rockets (Ent (QI (E (G->self)->ad_activate.bits ())), E (G->self)->origin);
		// else {
		// if (self.ad_poisonous == ad_TRUE) {
	}
	else
	{
		if (E (G->self)->ad_poisonous == G->TRUE_)
		{
			// self.height = ad_EXPLODE_POISON_MED;
			game::self ().set (&qfields::height, G->VR_GUARD_NEAR_);
			// ad_PoisonDeBuff(other);
			qc::ad_PoisonDeBuff (G->other);
		}
		// if (self.height < ad_EXPLODE_PLASMA_SMALL) {
		if (E (G->self)->height < G->IID_WETSUIT_)
		{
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
		}
		// ad_SpawnExplosion(self.height, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion (E (G->self)->height, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		// ad_entity_remove(self, 1);
	}
	qc::ad_entity_remove (G->self, 1.0f);
	// };
}

// ad/ad_ai_projectiles.qc:1840
void ad_Touch_Grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Grenade);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_entity_pcontent(self.origin)) {remove(self); return;}
	t0 = qc::ad_entity_pcontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t0))
	{
		bi::remove (G->self);
		return;
	}
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (other == self.owner) return;   // Touching attacker, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// self.ad_activate = other;  // Always keep track of what to damage
	game::self ().set (&qfields::ad_activate, G->other);
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if (self.ad_classtype == ad_CT_PROJ_MEGG && other.takedamage == ad_DAMAGE_AIM) {
	t0 = E (G->self)->ad_classtype == G->ad_CT_PROJ_MEGG;
	if (QI (t0))
	{
		t1 = E (G->other)->takedamage == G->VR_ATT_DAGGER_;
	}
	if (t0 && t1)
	{
		// if (ad_CheckZeroVector(self.velocity) == ad_FALSE) {
		F (OFS_RETURN) = qc::ad_CheckZeroVector (E (G->self)->velocity);
		if (F (OFS_RETURN) == G->cVR_OffHand)
		{
			// self.angles = vectoangles(self.mangle);
			bi::vectoangles (E (G->self)->mangle);
			QSETV3 (G->self, fld::angles, 478335, QV (OFS_RETURN));
			// self.angles_y = ad_anglemod(self.angles_y + 180);
			F (OFS_RETURN) = qc::ad_anglemod (E (G->self)->angles.y + 180.0f);
			QSETF (G->self, fld::angles_y, 478340, F (OFS_RETURN));
			// self.velocity = -self.mangle; // Reverse direction
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f) - E (G->self)->mangle);
			// self.mangle = self.velocity; // Update new direction
			game::self ().set (&qfields::mangle, E (G->self)->velocity);
			// sound (self, ad_CHAN_WEAPON, self.noise, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
			// if ( vlen(self.velocity) > 100 ) self.nextthink = time + ad_LIFE_EGG;
			t0 = qbi::vlen (E (G->self)->velocity) > 100.0f;
			if (QI (t0))
			{
				game::self ().set (&qfields::nextthink, G->time + G->VR_MELEE_GUN_LAND_);
			}
			// else {
			// if (ad_ai_foundbreakable(self.owner, self.ad_activate, ad_TRUE)
		}
	}
	else
	{
		// && (self.owner.flags & ad_FL_MONSTER)) {
		t0 = qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->owner.bits ())),
		                               Ent (QI (E (G->self)->ad_activate.bits ())),
		                               G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (E (G->self)->owner)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// ad_trigger_ent(self.ad_activate, self.owner);
			qc::ad_trigger_ent (Ent (QI (E (G->self)->ad_activate.bits ())), Ent (QI (E (G->self)->owner.bits ())));
			// ad_Explode_Grenade();
			qc::ad_Explode_Grenade ();
			// else if (self.ad_activate.takedamage == ad_DAMAGE_AIM) {
		}
		else if (E (E (G->self)->ad_activate)->takedamage == G->VR_ATT_DAGGER_)
		{
			// ad_Explode_Grenade();
			qc::ad_Explode_Grenade ();
			// else {
			// sound (self, ad_CHAN_WEAPON, self.noise, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, G->TRUE_, Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
			// if (ad_CheckZeroVector(self.velocity)) self.avelocity = '0 0 0';
			t0 = qc::ad_CheckZeroVector (E (G->self)->velocity) != 0.0f;
			if (QI (t0))
			{
				game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			// VR_Proj_End();
		}
	}
	qc::VR_Proj_End ();
	// };
}

// ad/ad_ai_projectiles.qc:1888
void ad_maphack_grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_maphack_grenade);
	// self.ad_classtype = ad_CT_PROJ_GLMON;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_PROJ_GLMON);
	// self.ad_classgroup = ad_CG_PROJGRENADES;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_PROJGRENADES);
	// if (!self.height) self.height = ad_EXPLODE_SMALL;
	if (!QI (E (G->self)->height))
	{
		game::self ().set (&qfields::height, G->TRUE_);
	}
	// ad_Explode_Grenade();
	qc::ad_Explode_Grenade ();
	// };
}

// ad/ad_ai_projectiles.qc:1898
void ad_GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrenadeTouch);
	// void() ad_GrenadeTouch = { ad_maphack_grenade(); };
	qc::ad_maphack_grenade ();
}

// ad/ad_ai_projectiles.qc:1905
void ad_Launch_Grenade (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Grenade);
	float t0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_WIDE); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, G->VR_ATT_DAGGER_);
	// if (ad_entity_pcontent(ad_org)) return;
	t0 = qc::ad_entity_pcontent (self, ad_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.owner = self;
	G->ad_newmis.set (&qfields::owner, self);
	// ad_newmis.classname = "proj_grenade"; // obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_grenade);
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJGRENADES;// Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, G->ad_CG_PROJGRENADES);
	// ad_newmis.movetype = ad_MOVETYPE_BOUNCE;
	G->ad_newmis.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	G->ad_newmis.set (&qfields::solid, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark (G->ad_newmis);
	// ad_newmis.touch = ad_Touch_Grenade;
	G->ad_newmis.set (&qfields::touch, G->ad_Touch_Grenade);
	// ad_newmis.nextthink = time + ad_LIFE_GRENADE;
	G->ad_newmis.set (&qfields::nextthink, G->time + G->VR_MELEE_WRIST_POMMEL_);
	// ad_newmis.think = ad_Explode_Grenade;
	G->ad_newmis.set (&qfields::think, G->ad_Explode_Grenade);
	// ad_newmis.noise = "weapons/bounce.wav";
	G->ad_newmis.set (&qfields::noise, qstr::weapons_bounce_wav);
	// ad_newmis.ad_bbmins = ad_newmis.ad_bbmaxs = ad_VEC_ORIGIN;
	G->ad_newmis.set (&qfields::ad_bbmaxs, G->VEC_ORIGIN_);
	G->ad_newmis.set (&qfields::ad_bbmins, G->VEC_ORIGIN_);
	// ad_newmis.height = ad_EXPLODE_SMALL;
	G->ad_newmis.set (&qfields::height, G->TRUE_);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_PROJ_GL) setmodel(ad_newmis, ad_MODEL_PROJ_GRENADE);
	if (ad_proj_type == G->VR_EF_HEALTH_)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GRENADE));
		// else if (ad_proj_type == ad_CT_PROJ_GLMON) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_GLMON)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_GRENADEGRN);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GRENADEGRN));
			// else setmodel(ad_newmis, ad_MODEL_PROJ_GRENADE);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GRENADE));
			// else if (ad_proj_type == ad_CT_PROJ_FLESH) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FLESH)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_FLESHP);
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FLESHP));
			// else setmodel (ad_newmis, ad_MODEL_PROJ_FLESH);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FLESH));
			// else if (ad_proj_type == ad_CT_PROJ_MEGG) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MEGG)
	{
		// if (self.ad_classtype == ad_CT_MONWRAITH) {
		if (self->ad_classtype == G->ad_CT_MONWRAITH)
		{
			// setmodel( ad_newmis, ad_MODEL_PROJ_WEGG);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WEGG));
			// ad_newmis.noise = "wraith/bounce.wav";
			G->ad_newmis.set (&qfields::noise, qstr::wraith_bounce_wav);
			// else if (self.ad_classtype == ad_CT_MONSHAL) {
		}
		else if (self->ad_classtype == G->ad_CT_MONSHAL)
		{
			// setmodel( ad_newmis, ad_MODEL_PROJ_SEGG);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SEGG));
			// ad_newmis.noise = "shalrath/bounce.wav";
			G->ad_newmis.set (&qfields::noise, qstr::shalrath_bounce_wav);
		}
		// ad_newmis.ad_classgroup = ad_CG_MINIONEGG;  // Proper group type
		G->ad_newmis.set (&qfields::ad_classgroup, G->ad_CG_MINIONEGG);
		// ad_newmis.enemy = ad_SUB_entEnemyTarget(); // Make sure got right enemy
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		G->ad_newmis.set (&qfields::enemy, Ent (I (OFS_RETURN)));
		// ad_newmis.ad_bbmins = ad_VEC_HULLE_MIN;   // Small egg size
		G->ad_newmis.set (&qfields::ad_bbmins, G->ad_VEC_HULLE_MIN);
		// ad_newmis.ad_bbmaxs = ad_VEC_HULLE_MAX;
		G->ad_newmis.set (&qfields::ad_bbmaxs, G->ad_VEC_HULLE_MAX);
		// ad_newmis.frame = self.ad_attachment.frame; // Current ball size (frame)
		G->ad_newmis.set (&qfields::frame, E (self->ad_attachment)->frame);
		// ad_newmis.think = ad_Hatch_Egg;    // Eventually hatch
		G->ad_newmis.set (&qfields::think, G->ad_Hatch_Egg);
		// ad_newmis.nextthink = time + ad_LIFE_EGG;  // Short timer
		G->ad_newmis.set (&qfields::nextthink, G->time + G->VR_MELEE_GUN_LAND_);
		// else if (ad_proj_type == ad_CT_PROJ_SPID) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SPID)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_SPID);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SPID));
		// ad_newmis.frame = rint((random() * 9));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_ELF) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_ELF)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_ELF);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ELF));
		// ad_newmis.frame = rint((random() * 9));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_SWAMP) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SWAMP)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_SWAMP);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWAMP));
		// ad_newmis.frame = rint((random() * 9));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_VORE) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_VORE)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_VORE);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_VORE));
		// ad_newmis.frame = rint((4 + random() * 4));
		t0 = qbi::random () * 4.0f;
		F (OFS_RETURN) = qbi::rint (4.0f + t0);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_NOUR2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_NOUR2)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_NOUR2B);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NOUR2B));
		// ad_newmis.skin = self.skin;
		G->ad_newmis.set (&qfields::skin, self->skin);
		// ad_newmis.frame = 7; // Large size
		G->ad_newmis.set (&qfields::frame, 7.0f);
		// ad_newmis.noise = "nour/bounce.wav";
		G->ad_newmis.set (&qfields::noise, qstr::nour_bounce_wav);
		// else if (ad_proj_type == ad_CT_PROJ_CHTHON2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_CHTHON2)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_CHTHON1);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_CHTHON1));
		// ad_newmis.skin = self.skin;
		G->ad_newmis.set (&qfields::skin, self->skin);
		// ad_newmis.frame = rint((random() * 9));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// ad_newmis.noise = "chthon/bounce.wav";
		G->ad_newmis.set (&qfields::noise, qstr::chthon_bounce_wav);
		// ad_newmis.dmg = self.ad_pos3_z;
		G->ad_newmis.set (&qfields::dmg, self->ad_pos3.z);
		// else if (ad_proj_type == ad_CT_PROJ_SHUB2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SHUB2)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_SHUB2);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHUB2));
		// ad_newmis.frame = rint((random() * 9));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// ad_newmis.noise = "shub/bounce.wav";
		G->ad_newmis.set (&qfields::noise, qstr::shub_bounce_wav);
		// ad_newmis.dmg = self.ad_pos3_z;
		G->ad_newmis.set (&qfields::dmg, self->ad_pos3.z);
		// else if (ad_proj_type == ad_CT_PROJ_SHELLC) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SHELLC)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_SHELLC);
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHELLC));
		// ad_newmis.touch = ad_Touch_ShellCasing;
		G->ad_newmis.set (&qfields::touch, G->ad_Touch_ShellCasing);
		// ad_newmis.think = ad_model_fade;
		G->ad_newmis.set (&qfields::think, G->ad_model_fade);
		// ad_newmis.nextthink = time + random() + ad_LIFE_SHELLS;
		F (OFS_RETURN) = qbi::random ();
		G->ad_newmis.set (&qfields::nextthink, (G->time + F (OFS_RETURN)) + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// ad_newmis.ltime = ad_newmis.nextthink;
		G->ad_newmis.set (&qfields::ltime, E (G->ad_newmis)->nextthink);
	}
	// if (ad_proj_type == ad_CT_PROJ_SPID || ad_proj_type == ad_CT_PROJ_VORE ||
	t0 = (ad_proj_type == G->ad_CT_PROJ_SPID) || (ad_proj_type == G->ad_CT_PROJ_VORE);
	// ad_proj_type == ad_CT_PROJ_SWAMP || ad_proj_type == ad_CT_PROJ_ELF ||
	t0 = t0 || (ad_proj_type == G->ad_CT_PROJ_SWAMP);
	t0 = t0 || (ad_proj_type == G->ad_CT_PROJ_ELF);
	// ad_proj_type == ad_CT_PROJ_FLESH) {
	if (t0 || (ad_proj_type == G->ad_CT_PROJ_FLESH))
	{
		// ad_newmis.touch = ad_Touch_Projectile;
		G->ad_newmis.set (&qfields::touch, G->ad_Touch_Projectile);
		// ad_newmis.nextthink = time + ad_LIFE_PROJECTILE;
		G->ad_newmis.set (&qfields::nextthink, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// ad_newmis.think = ad_SUB_Remove;
		G->ad_newmis.set (&qfields::think, G->ad_SUB_Remove);
		// ad_newmis.ad_bodyfadeaway = ad_TRUE;
		G->ad_newmis.set (&qfields::ad_bodyfadeaway, G->TRUE_);
	}
	// ad_newmis.mangle = ad_dir; // Save for later
	G->ad_newmis.set (&qfields::mangle, ad_dir);
	// ad_newmis.velocity = ad_newmis.mangle;
	G->ad_newmis.set (&qfields::velocity, E (G->ad_newmis)->mangle);
	// ad_newmis.avelocity = ad_avel;
	G->ad_newmis.set (&qfields::avelocity, ad_avel);
	// ad_newmis.angles = vectoangles(ad_newmis.velocity);
	bi::vectoangles (E (G->ad_newmis)->velocity);
	QSETV3 (G->ad_newmis, fld::angles, 478668, QV (OFS_RETURN));
	// setsize (ad_newmis, ad_newmis.ad_bbmins, ad_newmis.ad_bbmaxs);
	bi::setsize (G->ad_newmis, E (G->ad_newmis)->ad_bbmins, E (G->ad_newmis)->ad_bbmaxs);
	// setorigin (ad_newmis, ad_org);
	bi::setorigin (G->ad_newmis, ad_org);
	// VR_AD_Ordnance(ad_newmis);
	qc::VR_AD_Ordnance (G->ad_newmis);
	// };
}

// ad/ad_ai_projectiles.qc:2030
void ad_MonsterGrenadeSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MonsterGrenadeSound);
	float t0;
	// { sound (self, ad_CHAN_WEAPON, "weapons/gl_loadshort.wav", 0.1+random()*0.5, ad_ATTN_LOW); };
	t0 = qbi::random () * 0.5f;
	qc::sound (self, G->TRUE_, qstr::weapons_gl_loadshort_wav, 0.100000001f + t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// ad/ad_ai_projectiles.qc:2032
float ad_MonsterGrenadeSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MonsterGrenadeSpeed);
	// { return ad_SPEED_MONGRENADE + (ad_skill * ad_SPEED_MONGLSKILL); };
	return G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MG3_BASE_HEALTH_);
}

// ad/ad_ai_projectiles.qc:2036
void ad_MonsterFireGrenade (Ent self, glm::vec3 ad_grenade_org, glm::vec3 ad_grenade_enemyorg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MonsterFireGrenade);
	float t2;
	glm::vec3 ad_ang, ad_dir, ad_avel;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/grenade.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
	// if ( ad_query_configflag(ad_SVR_ZAWARE) || self.ad_no_zaware ) {
	t2 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	if (t2 || self->ad_no_zaware)
	{
		// makevectors (self.angles);
		bi::makevectors (self->angles);
		// ad_dir = normalize(ad_grenade_enemyorg - ad_grenade_org);
		ad_dir = qbi::normalize (ad_grenade_enemyorg - ad_grenade_org);
		// ad_dir = ad_dir * ad_SPEED_PLAYGRENADE;
		ad_dir = ad_dir * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_dir_z = ad_ELEV_ZAXIS;
		ad_dir.z = G->MAX_CHARMER_DISTANCE_;
		// else {
		// self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	}
	else
	{
		self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
		// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, ad_grenade_org, ad_grenade_enemyorg, self.ad_attack_speed);
		self.set (&qfields::ad_attack_elev,
		          qc::ad_SUB_Elevation (self, self->ad_attack_elev, ad_grenade_org, ad_grenade_enemyorg, self->ad_attack_speed));
		// ad_ang = vectoangles(ad_grenade_enemyorg - ad_grenade_org);
		ad_ang = bi::vectoangles (ad_grenade_enemyorg - ad_grenade_org);
		// ad_ang_x = -self.ad_attack_elev;
		ad_ang.x = 0.0f - self->ad_attack_elev;
		// makevectors (ad_ang);
		bi::makevectors (ad_ang);
		// ad_dir = v_forward * self.ad_attack_speed;
		ad_dir = G->v_forward * self->ad_attack_speed;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
	}
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_grenade_org, ad_dir, ad_avel, ad_CT_PROJ_GLMON);
	qc::ad_Launch_Grenade (self, ad_grenade_org, ad_dir, ad_avel, G->ad_CT_PROJ_GLMON);
	// };
}

// ad/ad_ai_projectiles.qc:2069
void ad_Touch_ShellCasing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_ShellCasing);
	float t0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (self->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent (self, self->origin) != 0.0f;
	if (QI (t0))
	{
		qc::ad_entity_remove (self, 0.100000001f);
		return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == self->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// self.touch = ad_SUB_Null;
	self.set (&qfields::touch, G->ad_SUB_Null);
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// sound(self, ad_CHAN_VOICE, "weapons/shellc.wav", random()*0.25, ad_ATTN_LOW);
		t0 = qbi::random () * 0.25f;
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::weapons_shellc_wav, t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_ai_projectiles.qc:2082
void ad_Launch_ShellCasing (Ent self, float ad_shell_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_ShellCasing);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_avel, v0;
	// if ( self.health < 1 ) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_query_configflag(ad_SVR_SHOTGCASE)) return;
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.flags & ad_FL_CLIENT) makevectors (self.v_angle);
	if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		bi::makevectors (self->v_angle);
		// else makevectors (self.angles);
	}
	else
	{
		bi::makevectors (self->angles);
		// ad_org = self.origin + v_up*10;
	}
	ad_org = self->origin + (G->v_up * 10.0f);
	// while (ad_shell_qty > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_shell_qty > 0.0f))
			break;
		// ad_dir = -v_right*75 + v_forward*(random()*50) + v_up*(100 + random()*100);
		v0 = (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right) * 75.0f;
		t0 = qbi::random () * 50.0f;
		v0 = v0 + (G->v_forward * t0);
		t0 = qbi::random () * 100.0f;
		ad_dir = v0 + (G->v_up * (100.0f + t0));
		// ad_avel = ad_vecrand(0,300,ad_TRUE);
		ad_avel = qc::ad_vecrand (0.0f, 300.0f, G->TRUE_);
		// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SHELLC);
		qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SHELLC);
		// ad_shell_qty = ad_shell_qty - 1;
		ad_shell_qty = ad_shell_qty - 1.0f;
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_Particle_Bullet ()
{
	float* const qg = qcvm->globals;
	qc::ad_Particle_Bullet (game::self ());
	QCPP_DONEG ();
}
void ad_Touch_Bullet ()
{
	float* const qg = qcvm->globals;
	qc::ad_Touch_Bullet ();
	QCPP_DONEG ();
}
void ad_Launch_Bullet ()
{
	float* const qg = qcvm->globals;
	qc::ad_Launch_Bullet (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_Launch_Shells ()
{
	float* const qg = qcvm->globals;
	qc::ad_Launch_Shells (game::self (), F (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_Particle_Plasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_Particle_Plasma (game::self ());
	QCPP_DONEG ();
}
void ad_Touch_PlasmaProjectile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Touch_PlasmaProjectile ();
	QCPP_DONEG ();
}
void ad_launch_plasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_launch_plasma (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_Think_Projectile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Think_Projectile (game::self ());
	QCPP_DONEG ();
}
void ad_Touch_Projectile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Touch_Projectile ();
	QCPP_DONEG ();
}
void ad_launch_projectile ()
{
	float* const qg = qcvm->globals;
	qc::ad_launch_projectile (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_Touch_HomingMissile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Touch_HomingMissile ();
	QCPP_DONEG ();
}
void ad_ShalMissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_ShalMissileTouch ();
	QCPP_DONEG ();
}
void ad_Steer_HomingMissile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Steer_HomingMissile (game::self ());
	QCPP_DONEG ();
}
void ad_Launch_HomingMissile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Launch_HomingMissile (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_Touch_Missile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Touch_Missile ();
	QCPP_DONEG ();
}
void ad_Puff_Missile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Puff_Missile (game::self ());
	QCPP_DONEG ();
}
void ad_T_MissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_T_MissileTouch ();
	QCPP_DONEG ();
}
void ad_Steer_LimitedMissile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Steer_LimitedMissile (game::self ());
	QCPP_DONEG ();
}
void ad_Launch_Missile ()
{
	float* const qg = qcvm->globals;
	qc::ad_Launch_Missile (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void ad_Explode_Grenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_Explode_Grenade ();
	QCPP_DONEG ();
}
void ad_Touch_Grenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_Touch_Grenade ();
	QCPP_DONEG ();
}
void ad_maphack_grenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_maphack_grenade ();
	QCPP_DONEG ();
}
void ad_GrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrenadeTouch ();
	QCPP_DONEG ();
}
void ad_Launch_Grenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_Launch_Grenade (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_MonsterGrenadeSound ()
{
	float* const qg = qcvm->globals;
	qc::ad_MonsterGrenadeSound (game::self ());
	QCPP_DONEG ();
}
void ad_MonsterGrenadeSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_MonsterGrenadeSpeed ();
}
void ad_MonsterFireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_MonsterFireGrenade (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_Touch_ShellCasing ()
{
	float* const qg = qcvm->globals;
	qc::ad_Touch_ShellCasing (game::self ());
	QCPP_DONEG ();
}
void ad_Launch_ShellCasing ()
{
	float* const qg = qcvm->globals;
	qc::ad_Launch_ShellCasing (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
