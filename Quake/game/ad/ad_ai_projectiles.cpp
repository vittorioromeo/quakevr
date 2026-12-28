// ad_ai_projectiles.cpp -- the game code of QuakeC's ad/ad_ai_projectiles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_model_fade = 9780;
constexpr int ad_Custom_ParticleTrail = 10072;
constexpr int ad_Hatch_Egg = 10215;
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
	if (self->waitmin > G->time)
	{
		return;
	}
	if (self->delay < G->time)
	{
		qc::ad_entity_remove (self, 1.0f);
		return;
	}
	if (qbi::random () < 0.5f)
	{
		self.set (&qfields::oldorigin, qc::ad_crandom () * glm::vec3 (1.0f, 1.0f, 1.0f));
		if (qbi::random () < 0.800000012f)
		{
			self.set (&qfields::lip, qbi::rint (qbi::random () * 4.0f));
		}
		else
		{
			self.set (&qfields::lip, 112.0f + qbi::rint (qbi::random () * 4.0f));
		}
		bi::particle (self->origin, self->oldorigin, self->lip, 1.0f + qbi::rint (qbi::random () * 2.0f));
	}
	self.set (&qfields::think, game::Fn (fnum::ad_Particle_Bullet));
	self.set (&qfields::nextthink, G->time + self->speed);
}

// ad/ad_ai_projectiles.qc:76
void ad_Touch_Bullet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Bullet);
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// bullet touch has been disabled
	if (E (G->self)->waitmin > G->time)
	{
		return;
	}
	qc::VR_AD_PelletPrepare (G->self);
	// Setup bullet for removal
	qc::ad_entity_remove (G->self, 1.0f);
	if (qc::VR_AD_PelletOnWeapon (G->self, G->other))
	{
		return; // (a weapon in an armed one's hands on its way: stopped there)
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_TRACEPART)
		{
			game::self ().set (&qfields::dmg, 0.0f);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_TRACE)
		{
			game::self ().set (&qfields::dmg, 0.0f);
		}
		else
		{
			float t90 = qc::VR_AD_PelletDamage (G->self);
			game::self ().set (&qfields::dmg, qk::ad_DAMAGE_PSHELL * t90);
		}
		if (qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f)
		{
			game::self ().set (&qfields::dmg, 0.0f);
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		}
		else if (E (G->other)->ad_resist_shells != 0.0f)
		{
			float t91 = qc::ad_Resist_Damage (G->other, qk::IT_SHELLS, E (G->self)->dmg);
			game::self ().set (&qfields::dmg, t91);
			qc::ad_Resist_Shells (G->other, E (G->self)->origin, E (G->self)->velocity, E (G->self)->dmg);
		}
		else if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg * 2.0f);
		}
		else
		{
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg);
		}
		if (!(E (G->self)->dmg > 0.0f))
		{
			return;
		}
		qc::VR_AD_PelletHit (G->other, G->self, E (G->self)->dmg);
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_TRACE)
	{
		game::self ().set (&qfields::lip, qbi::random ());
		if (E (G->self)->lip < 0.5f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_tink1_wav, qbi::random () * 0.5f, qk::ad_ATTN_LOW);
			return;
		}
		if (E (G->self)->lip < 0.699999988f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_ric2_wav, qbi::random () * 0.5f, qk::ad_ATTN_LOW);
			return;
		}
		qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_ric3_wav, qbi::random () * 0.5f, qk::ad_ATTN_LOW);
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
}

// ad/ad_ai_projectiles.qc:153
void ad_Launch_Bullet (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Bullet);
	ad_proj_speed = qc::VR_AD_PelletSpeed (self, ad_proj_speed);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::owner, self);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_bullet);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJSHELLS);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) || (self->super_damage_finished > 0.0f))
	{
		G->ad_newmis.set (&qfields::weapon, 1.0f);
	}
	if (self->ad_classtype == qk::ad_CT_PLAYER)
	{
		if (G->ad_playerprojsize == 0.0f)
		{
			// Large collision
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
			// Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
			// Default = large collision
		}
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	}
	G->ad_newmis.set (&qfields::solid, qk::SOLID_BBOX);
	// touch function
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_Bullet));
	// Touch function active
	G->ad_newmis.set (&qfields::waitmin, 0.0f);
	if ((ad_proj_type == qk::ad_CT_PROJ_TRACE) || (ad_proj_type == qk::ad_CT_PROJ_TRACEPART))
	{
		// Maximum life time
		G->ad_newmis.set (&qfields::delay, G->time + qk::ad_LIFE_SHELLS);
		if ((float)((int)self->weapon & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
		{
			G->ad_newmis.set (&qfields::count, 1.0f);
			// Default particles for SG
		}
		else
		{
			G->ad_newmis.set (&qfields::count, 1.0f + qbi::rint (qbi::random () * 2.0f));
			// Next function interval (very high tick)
		}
		G->ad_newmis.set (&qfields::speed, 0.0199999996f);
		// Particle trail
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Particle_Bullet));
		G->ad_newmis.set (&qfields::nextthink, G->time + E (G->ad_newmis)->speed);
	}
	else
	{
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		// Stop projectile going forever
		G->ad_newmis.set (&qfields::nextthink, G->time + qk::ad_LIFE_SHELLS);
	}
	G->ad_newmis.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_DIAM2));
	// Diamond model
	bi::setmodel (G->ad_newmis, E (G->ad_newmis)->mdl);
	// Full range of sizes
	G->ad_newmis.set (&qfields::frame, qbi::random () * 15.0f);
	// Bright colours
	G->ad_newmis.set (&qfields::skin, 16.0f + (qbi::random () * 7.0f));
	// Constant speed multiplier
	G->ad_newmis.set (&qfields::velocity, ad_dir * ad_proj_speed);
	// Create direction angle
	bi::vectoangles (ad_dir);
	QSETV3 (G->ad_newmis, fld::angles, 474832, QV (OFS_RETURN));
	// Zero size
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// Move to starting position
	bi::setorigin (G->ad_newmis, ad_org);
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
	QSETV3 (G->ad_newmis, fld::avelocity, 474845, QV (OFS_RETURN));
	qc::VR_AD_PelletLaunch (G->ad_newmis);
}

// ad/ad_ai_projectiles.qc:212
void ad_Launch_Shells (Ent self, float ad_bullet_count, glm::vec3 ad_bullet_spread, float ad_bullet_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Shells);
	float ad_bullet_speed;
	glm::vec3 ad_src_origin, ad_bullet_dir, v0;
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		bi::makevectors (self->v_angle);
		v0 = self->origin;
		ad_src_origin = v0 + qc::ad_attack_vector (glm::vec3 (10.0f, 0.0f, 8.0f));
		if (ad_bullet_type == qk::ad_CT_PROJ_SG)
		{
			ad_bullet_speed = qk::ad_SPEED_PLAYERSG;
		}
		else
		{
			ad_bullet_speed = qk::ad_SPEED_PLAYERSSG;
		}
		if (G->ad_autoaim_cvar < 1.0f)
		{
			ad_bullet_dir = qc::aim (self, qk::ad_SPEED_PLAYAIM);
		}
		else
		{
			ad_bullet_dir = qbi::normalize (G->v_forward * ad_bullet_speed);
		}
	}
	else
	{
		bi::makevectors (self->angles);
		v0 = self->origin;
		ad_src_origin = v0 + qc::ad_attack_vector (self->ad_attack_offset);
		ad_bullet_speed = qk::ad_SPEED_MONSG + (G->ad_skill * qk::ad_SPEED_MONSGMULT);
		ad_bullet_dir = E (self->enemy)->origin - (E (self->enemy)->velocity * 0.200000003f);
		ad_bullet_dir = qbi::normalize (ad_bullet_dir - self->origin);
		// AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
		ad_bullet_dir = qc::VR_AimCone_Bend (self, ad_bullet_dir, qk::VR_AIM_NARROW);
	}
	qc::ad_Launch_Bullet (self, ad_src_origin, ad_bullet_dir, qk::ad_CT_PROJ_TRACE, ad_bullet_speed);
	while (frame.turn () && (ad_bullet_count > 0.0f))
	{
		// Slight speed variance
		float ad_var_speed = (qc::ad_crandom () * 10.0f) + ad_bullet_speed;
		float t0 = qc::ad_crandom () * ad_bullet_spread.x;
		v0 = ad_bullet_dir + (t0 * G->v_right);
		t0 = qc::ad_crandom () * ad_bullet_spread.y;
		glm::vec3 ad_spread_dir = v0 + (t0 * G->v_up);
		qc::ad_Launch_Bullet (self, ad_src_origin, ad_spread_dir, ad_bullet_type, ad_var_speed);
		ad_bullet_count = ad_bullet_count - 1.0f;
	}
}

// ad/ad_ai_projectiles.qc:264
void ad_Particle_Plasma (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Particle_Plasma);
	if (self->waitmin > G->time)
	{
		return;
	}
	if (self->ad_attack_finished < G->time)
	{
		qc::ad_entity_remove (self, 0.100000001f);
		return;
	}
	if ((qbi::random () < 0.5f) && (!G->ad_ext_dppart))
	{
		self.set (&qfields::oldorigin, qc::ad_crandom () * glm::vec3 (1.0f, 1.0f, 1.0f));
		if (self->ad_poisonous != 0.0f)
		{
			self.set (&qfields::lip, 56.0f + qbi::rint (qbi::random () * 8.0f));
		}
		else
		{
			self.set (&qfields::lip, 40.0f + qbi::rint (qbi::random () * 8.0f));
		}
		bi::particle (self->origin, self->oldorigin, self->lip, 4.0f + qbi::rint (qbi::random () * 4.0f));
		if (self->ad_poisonous != 0.0f)
		{
			self.set (&qfields::lip, 182.0f + qbi::rint (qbi::random () * 8.0f));
		}
		else
		{
			self.set (&qfields::lip, 198.0f + qbi::rint (qbi::random () * 4.0f));
		}
		bi::particle (self->origin, self->oldorigin, self->lip, 2.0f + qbi::rint (qbi::random () * 2.0f));
	}
	if (self->ad_classproj == qk::ad_CT_PLAYER)
	{
		if (self->ad_pain_finished < G->time)
		{
			self.set (&qfields::frame, self->frame + 1.0f);
			if (self->frame < 6.0f)
			{
				self.set (&qfields::ad_pain_finished, G->time + 0.100000001f);
			}
			else
			{
				self.set (&qfields::frame, 6.0f);
			}
		}
	}
	self.set (&qfields::think, game::Fn (fnum::ad_Particle_Plasma));
	self.set (&qfields::nextthink, G->time + self->speed);
}

// ad/ad_ai_projectiles.qc:298
void ad_Touch_PlasmaProjectile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_PlasmaProjectile);
	int ad_tself;
	glm::vec3 ad_org, ad_vec, ad_dir;
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// plasma touch has been disabled
	if (E (G->self)->waitmin > G->time)
	{
		return;
	}
	// Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_LASER, 0.0f);
	if (qc::VR_ADGun_IsElectric (G->self) != 0.0f)
	{
		qc::VR_ADGun_BoltFx (E (G->self)->origin, E (G->self)->velocity, 1.0f);
	}
	if (E (G->self)->ad_classproj == qk::ad_CT_PLAYER)
	{
		game::self ().set (&qfields::pos1, G->ad_map_plasmagundmg);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_REFLECTLIGHT)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGREFLECT);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_REFLECTPLASMA)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGREFLECT);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_SUMMONLIGHT)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGSUMMON);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_MONMINOTAUR)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGMINOTAUR);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_MONGAUNT)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGGAUNT);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_MONTURRETB)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGTURRETB);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_MONFLOYD)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGFLOYD);
	}
	else if (E (G->self)->ad_classproj == qk::ad_CT_MONDEFLECTOR)
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PGDEFLECT);
	}
	else
	{
		game::self ().set (&qfields::pos1, qk::ad_DAMAGE_PLASMA);
	}
	if (qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f)
	{
		game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	game::self ().set (&qfields::dmg, E (G->self)->pos1.x + (qbi::random () * E (G->self)->pos1.y));
	if (E (G->self)->pos1.z > 0.0f)
	{
		qc::ad_T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->pos1.z, G->world, qk::ad_DAMAGEALL);
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		if (qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f)
		{
			qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
			if (qbi::random () < 0.5f)
			{
				qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 250.0f);
			}
			if (qbi::random () < 0.5f)
			{
				qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 300.0f, 50.0f, 150.0f);
			}
		}
		else if (E (G->other)->ad_resist_cells != 0.0f)
		{
			float t91 = qc::ad_Resist_Damage (G->other, qk::IT_CELLS, E (G->self)->dmg);
			game::self ().set (&qfields::dmg, t91);
			qc::ad_Resist_Plasma (G->other, E (G->self)->origin);
		}
		else
		{
			if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
			{
				qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg * 2.0f);
			}
			else
			{
				qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg);
			}
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				game::self ().set (&qfields::lip, qk::ad_EXPLODE_POISON_SMALL);
			}
			else
			{
				if (qbi::random () < 0.300000012f)
				{
					game::self ().set (&qfields::lip, qk::ad_EXPLODE_PLASMA_SMALL);
				}
				else
				{
					game::self ().set (&qfields::lip, qk::ad_EXPLODE_ELECT_SMALL);
				}
			}
			qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_ZOMBIE)
		{
			game::self ().set (&qfields::dmg, qk::ad_DAMAGE_ZOMBIECLASS);
		}
		ad_tself = G->other.ofs ();
		ad_org = E (G->self)->origin;
		ad_dir = qbi::normalize (E (G->self)->velocity);
		ad_vec.x = E (G->other)->health > 0.0f;
		if (E (G->self)->dmg > 0.0f)
		{
			qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
		}
		if (qc::VR_ADGun_IsElectric (G->self) != 0.0f)
		{
			qc::VR_ADGun_BoltShock (Ent (ad_tself), ad_vec.x, ad_org, ad_dir);
		}
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			qc::WriteByte (to::everyoneLossy (), 51.0f);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), 35.0f);
		}
		qc::WriteByte (to::everyoneLossy (), 8.0f);
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			game::self ().set (&qfields::lip, qk::ad_EXPLODE_POISON_SMALL);
		}
		else
		{
			game::self ().set (&qfields::lip, qk::ad_EXPLODE_ELECT_SMALL);
		}
		qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
	}
	if ((E (G->self)->ad_classproj == qk::ad_CT_PLAYER) && E (G->other)->ad_reflectplasma)
	{
		ad_org = E (G->self)->origin;
		if ((qbi::random () < 0.200000003f) && E (G->self)->owner.bits ())
		{
			ad_dir = qbi::normalize (E (E (G->self)->owner)->origin - ad_org);
		}
		else
		{
			ad_vec = ad_org + qc::ad_vecrand (0.0f, 1000.0f, 1.0f);
			ad_dir = qbi::normalize (ad_vec - ad_org);
		}
		ad_tself = G->self.ofs ();
		G->self = G->other;
		qc::ad_launch_plasma (game::self (), ad_org, ad_dir, qk::ad_CT_REFLECTPLASMA, qk::ad_SPEED_REFLECTION);
		G->self = Ent (ad_tself);
	}
	qc::ad_entity_remove (G->self, 1.0f);
	qc::VR_Proj_End ();
}

// ad/ad_ai_projectiles.qc:419
void ad_launch_plasma (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_launch_plasma);
	// AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, qk::VR_AIM_NARROW);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::owner, self);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_plasma);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_PROJ_PLASMA);
	// Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJCELLS);
	// Monster type number
	G->ad_newmis.set (&qfields::ad_classproj, ad_proj_type);
	// Save for later
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	if (ad_proj_type == qk::ad_CT_PLAYER)
	{
		if (G->ad_playerprojsize == 0.0f)
		{
			// Large collision
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
			// Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		}
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		if ((ad_proj_type != qk::ad_CT_MONGAUNT) && (ad_proj_type != qk::ad_CT_MONMINOTAUR) &&
		    (ad_proj_type != qk::ad_CT_MONDPRINCE))
		{
			G->ad_newmis.set (&qfields::effects, qk::EF_DIMLIGHT);
		}
		// Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	G->ad_newmis.set (&qfields::solid, qk::SOLID_BBOX);
	qc::VR_Proj_Mark (G->ad_newmis);
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_PlasmaProjectile));
	G->ad_newmis.set (&qfields::ad_attack_finished, G->time + qk::ad_LIFE_PROJECTILE);
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	if (ad_proj_type == qk::ad_CT_MONARMYPLASMA)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
		}
	}
	else if (ad_proj_type == qk::ad_CT_MONELIMATOR)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
		}
	}
	else if (ad_proj_type == qk::ad_CT_MONCENTURION)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
		}
	}
	else if (ad_proj_type == qk::ad_CT_MONGAUNT)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GAPLASMAGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GAPLASMA));
		}
	}
	else if (ad_proj_type == qk::ad_CT_MONDEFLECTOR)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
		}
	}
	else if (ad_proj_type == qk::ad_CT_MONEEL)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMAGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
		}
	}
	else if (ad_proj_type == qk::ad_CT_MONSEEKER)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
	}
	else if (ad_proj_type == qk::ad_CT_MONMAMMOTH)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PLASMA));
	}
	else if (ad_proj_type == qk::ad_CT_MONTURRETB)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASERBLUE));
	}
	else if (ad_proj_type == qk::ad_CT_MONFLOYD)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASERBLUE));
	}
	else if (ad_proj_type == qk::ad_CT_MONMINOTAUR)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_MPLASMA));
	}
	else if (ad_proj_type == qk::ad_CT_SUMMONLIGHT)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LIGHTNING2));
	}
	else if (ad_proj_type == qk::ad_CT_REFLECTLIGHT)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LIGHTNING2));
	}
	else if (ad_proj_type == qk::ad_CT_REFLECTPLASMA)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PGPLASMA));
		// randomize avel
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 300.0f, 1.0f));
		QSETV3 (G->ad_newmis, fld::avelocity, 475503, QV (OFS_RETURN));
		// Random angle
		F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
		QSETF (G->ad_newmis, fld::angles_y, 475508, F (OFS_RETURN));
		// Medium size
		G->ad_newmis.set (&qfields::frame, 3.0f);
	}
	else
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_PGPLASMA));
		// Update model frame every 0.1s
		G->ad_newmis.set (&qfields::ad_pain_finished, G->time + 0.100000001f);
		// randomize avel
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 300.0f, 1.0f));
		QSETV3 (G->ad_newmis, fld::avelocity, 475523, QV (OFS_RETURN));
		// Random angle
		F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
		QSETF (G->ad_newmis, fld::angles_y, 475528, F (OFS_RETURN));
		// Start really small
		G->ad_newmis.set (&qfields::frame, 0.0f);
	}
	if (qc::VR_ADGun_IsElectric (G->ad_newmis) != 0.0f)
	{
		qc::VR_ADGun_BoltFx (ad_org, ad_dir, 0.0f);
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	}
	if (G->ad_ext_dppart != 0.0f)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::particleeffectnum (Str (G->ad_DPP_TRPOISON));
			G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
		}
		else
		{
			bi::particleeffectnum (Str (G->ad_DPP_TRPLASMA));
			G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
		}
		G->ad_newmis.set (&qfields::effects, 0.0f);
	}
	// Default particles
	G->ad_newmis.set (&qfields::count, 1.0f + qbi::rint (qbi::random () * 2.0f));
	// Next function interval (very high tick)
	G->ad_newmis.set (&qfields::speed, 0.0199999996f);
	// Particle trail
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Particle_Plasma));
	G->ad_newmis.set (&qfields::nextthink, G->time + E (G->ad_newmis)->speed);
	G->ad_newmis.set (&qfields::velocity, ad_dir * E (G->ad_newmis)->ad_attack_speed);
	if (ad_proj_type != qk::ad_CT_PLAYER)
	{
		bi::vectoangles (ad_dir);
		QSETV3 (G->ad_newmis, fld::angles, 475580, QV (OFS_RETURN));
	}
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (G->ad_newmis, ad_org);
}

// ad/ad_ai_projectiles.qc:543
void ad_Think_Projectile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Think_Projectile);
	if (self->ad_attack_lifetime < G->time)
	{
		qc::ad_entity_remove (self, 0.100000001f);
		return;
	}
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::velocity, self->finalangle * self->ad_attack_speed);
	self.set (&qfields::angles, bi::vectoangles (self->finalangle));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_Think_Projectile));
}

// ad/ad_ai_projectiles.qc:557
void ad_Touch_Projectile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Projectile);
	int ad_tself;
	glm::vec3 ad_org, ad_dir;
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// no touching self
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	qc::VR_Proj_Begin (game::self (),
	                   (E (G->self)->ad_classtype == qk::ad_CT_PROJ_LASER) ||
	                           (E (G->self)->ad_classtype == qk::ad_CT_PROJ_RICLASER)
	                       ? qk::QVR_PROJ_LASER
	                       : qk::QVR_PROJ_BOLT,
	                   0.0f);
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_LASER)
	{
		if (E (G->self)->ad_attack_ricochet > 0.0f)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_RIC), 1.0f, qk::ATTN_STATIC);
		}
		else
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_LASER_HIT), 1.0f, qk::ATTN_STATIC);
		}
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_GROCK)
	{
		game::self ().set (&qfields::lip, qbi::random ());
		QSETF (G->self, fld::volume, 475686, 0.5f + (qbi::random () * 0.5f));
		if (E (G->self)->lip < 0.25f)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_IMP_ROCK1), E (G->self)->volume, qk::ad_ATTN_BREAK);
		}
		else if (E (G->self)->lip < 0.5f)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_IMP_ROCK2), E (G->self)->volume, qk::ad_ATTN_BREAK);
		}
		else if (E (G->self)->lip < 0.75f)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_IMP_ROCK3), E (G->self)->volume, qk::ad_ATTN_BREAK);
		}
		else
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_IMP_ROCK4), E (G->self)->volume, qk::ad_ATTN_BREAK);
		}
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SNG)
		{
			game::self ().set (&qfields::dmg, qk::ad_DAMAGE_SNGSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_REFNG)
		{
			game::self ().set (&qfields::dmg, qk::ad_DAMAGE_NGREFSPIKE);
		}
		else if (E (E (G->self)->owner)->ad_classtype == qk::ad_CT_MONJIM)
		{
			F (OFS_RETURN) = qbi::random ();
			QSETF (G->self, fld::dmg, 475746, qk::ad_DAMAGE_BOBLASER + (F (OFS_RETURN) * qk::ad_DAMAGE_BOBLASER));
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_LASER)
		{
			game::self ().set (&qfields::dmg, qk::ad_DAMAGE_LASER);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_RICLASER)
		{
			if (E (G->self)->dmg < qk::ad_DAMAGE_NGSPIKE)
			{
				game::self ().set (&qfields::dmg, qk::ad_DAMAGE_NGSPIKE);
			}
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_BOLT1)
		{
			if (qbi::random () < 0.300000012f)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bolt_hit1_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bolt_hit4_wav, 1.0f, qk::ATTN_NORM);
			}
			if (E (G->other)->ad_classtype == E (E (G->self)->owner)->ad_classtype)
			{
				game::self ().set (&qfields::dmg, qk::ad_DAMAGE_BOLT0);
			}
			else
			{
				game::self ().set (&qfields::dmg, qk::ad_DAMAGE_BOLT1);
			}
		}
		else
		{
			if ((E (G->self)->ad_classtype == qk::ad_CT_PROJ_BLBOLT) ||
			    (E (G->self)->ad_classtype == qk::ad_CT_PROJ_BLBOLT2))
			{
				game::self ().set (&qfields::dmg, qk::ad_DAMAGE_BOGLORD);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_FLESH)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_hit_wav, 1.0f, qk::ATTN_NORM);
				game::self ().set (&qfields::dmg, qk::ad_DAMAGE_FLESH);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SCORP)
			{
				if (E (G->other)->ad_classgroup == E (E (G->self)->owner)->ad_classgroup)
				{
					game::self ().set (&qfields::dmg, 0.0f);
				}
				else
				{
					game::self ().set (&qfields::dmg, qk::ad_DAMAGE_NGSPIKE);
				}
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_GROCK)
			{
				if (E (G->other)->ad_classgroup == E (E (G->self)->owner)->ad_classgroup)
				{
					game::self ().set (&qfields::dmg, 0.0f);
				}
				else
				{
					game::self ().set (&qfields::dmg, qk::ad_DAMAGE_NGSPIKE);
				}
			}
			else
			{
				game::self ().set (&qfields::dmg, qk::ad_DAMAGE_NGSPIKE);
			}
		}
		if (qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f)
		{
			game::self ().set (&qfields::ad_classgroup, 0.0f);
			game::self ().set (&qfields::dmg, 0.0f);
			game::self ().set (&qfields::ad_poisonous, 0.0f);
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			if (qbi::random () < 0.5f)
			{
				qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
			}
		}
		if (E (G->self)->ad_poisonous == 1.0f)
		{
			qc::ad_PoisonDeBuff (G->other);
		}
		if ((E (G->self)->ad_classgroup == qk::ad_CG_PROJNAILS) && (E (G->other)->ad_resist_nails != 0.0f))
		{
			float t91 = qc::ad_Resist_Damage (G->other, qk::IT_NAILS, E (G->self)->dmg);
			game::self ().set (&qfields::dmg, t91);
			qc::ad_Resist_Nails (G->other, E (G->self)->origin);
			game::self ().set (&qfields::ad_projeffect, 0.0f);
			if (E (G->other)->ad_reflectnails && (qbi::random () < E (G->other)->ad_resist_nails))
			{
				ad_org = E (G->self)->origin;
				if ((qbi::random () < 0.200000003f) && E (G->self)->owner.bits ())
				{
					ad_dir = qbi::normalize (E (E (G->self)->owner)->origin - ad_org);
				}
				else
				{
					glm::vec3 ad_vec = qc::ad_vecrand (0.0f, 100.0f, 1.0f);
					ad_vec.z = qbi::random () * 25.0f;
					ad_vec = ad_vec + ad_org;
					ad_dir = qbi::normalize (ad_vec - ad_org);
				}
				ad_tself = G->self.ofs ();
				G->self = G->other;
				qc::ad_launch_projectile (game::self (),
				                          ad_org,
				                          ad_dir,
				                          qk::ad_CT_PROJ_REFNG,
				                          qk::ad_SPEED_REFLECTION * projectile::nailScale);
				G->self = Ent (ad_tself);
			}
		}
		if (E (G->self)->dmg > 0.0f)
		{
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg);
			qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
		}
		if ((float)((int)E (G->self)->ad_projeffect & (int)qk::ad_IT_ARTPIERCE) != 0.0f)
		{
			if (qbi::random () < 0.200000003f)
			{
				float t1 = qc::ad_crandom () * 100.0f;
				qc::ad_SpawnMeatSpray (G->self, G->other, t1);
			}
			game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
			game::self ().set (&qfields::solid, qk::SOLID_BBOX);
			game::self ().set (&qfields::oldorigin, E (G->self)->origin);
			game::self ().set (&qfields::count, 0.0f);
			while (frame.turn () && (E (G->self)->count < 8.0f))
			{
				game::self ().set (&qfields::ad_finaldest, E (G->self)->oldorigin + (E (G->self)->finalangle * 512.0f));
				bi::traceline (E (G->self)->oldorigin, E (G->self)->ad_finaldest, 0.0f, G->self);
				if (G->trace_ent == G->other)
				{
					game::self ().set (&qfields::oldorigin, E (G->self)->oldorigin + (E (G->self)->finalangle * 16.0f));
				}
				else
				{
					game::self ().set (&qfields::count, 8.0f);
				}
				game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
			}
			if (bi::pointcontents (E (G->self)->oldorigin) == qk::CONTENT_EMPTY)
			{
				ad_tself = G->self.ofs ();
				ad_org = E (G->self)->oldorigin;
				ad_dir = E (G->self)->finalangle;
				float ad_proj_type = E (G->self)->ad_classtype;
				float ad_proj_speed = E (G->self)->ad_attack_speed;
				G->self = E (G->self)->owner;
				qc::ad_launch_projectile (game::self (), ad_org, ad_dir, ad_proj_type, ad_proj_speed);
				G->self = Ent (ad_tself);
			}
		}
	}
	else
	{
		if (E (G->self)->ad_attack_ricochet > 0.0f)
		{
			game::self ().set (&qfields::ad_attack_ricochet, E (G->self)->ad_attack_ricochet - 1.0f);
			game::self ().set (&qfields::dmg, E (G->self)->dmg * 0.899999976f);
			game::self ().set (&qfields::pos1, E (G->self)->angles);
			QSETF (G->self, fld::pos1, 476040, 0.0f - E (G->self)->pos1.x);
			bi::makevectors (E (G->self)->pos1);
			game::self ().set (&qfields::pos2, E (G->self)->origin - (G->v_forward * 16.0f));
			game::self ().set (&qfields::ad_pos3, E (G->self)->origin + (G->v_forward * 16.0f));
			bi::traceline (E (G->self)->pos2, E (G->self)->ad_pos3, 0.0f, G->self);
			bi::setorigin (G->self, G->trace_endpos);
			if (E (G->self)->ad_attack_ricochet == 0.0f || qbi::random () < 0.25f)
			{
				qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			}
			QSETV (OFS_RETURN, qbi::normalize (E (G->self)->finalangle));
			QSETV3 (G->self, fld::ad_pos3, 476086, QV (OFS_RETURN));
			game::self ().set (&qfields::velocity, E (G->self)->ad_pos3 + (2.0f * G->trace_plane_normal));
			QSETV (OFS_RETURN, qbi::normalize (E (G->self)->velocity));
			QSETV3 (G->self, fld::velocity, 476095, QV (OFS_RETURN));
			game::self ().set (&qfields::finalangle, E (G->self)->velocity);
			game::self ().set (&qfields::velocity, E (G->self)->finalangle * E (G->self)->ad_attack_speed);
			bi::vectoangles (E (G->self)->finalangle);
			QSETV3 (G->self, fld::angles, 476107, QV (OFS_RETURN));
			game::self ().set (&qfields::flags,
			                   E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
			game::self ().set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
			game::self ().set (&qfields::solid, qk::SOLID_BBOX);
			game::self ().set (&qfields::touch, game::Fn (fnum::ad_Touch_Projectile));
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			game::self ().set (&qfields::think, game::Fn (fnum::ad_Think_Projectile));
			return;
		}
		if (E (G->self)->ad_bodyfadeaway != 0.0f)
		{
			if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_FLESH)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_miss_wav, 1.0f, qk::ATTN_NORM);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SPID)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::spider_miss_wav, 1.0f, qk::ATTN_NORM);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SWAMP)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::swampling_miss_wav, 1.0f, qk::ATTN_NORM);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_VORE)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::voreling_miss_wav, 1.0f, qk::ATTN_NORM);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_ELF)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, qstr::xmas_elf_miss_wav, 1.0f, qk::ATTN_NORM);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_BOLT1)
			{
				if (qbi::random () < 0.5f)
				{
					qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bolt_hit2_wav, 1.0f, qk::ATTN_NORM);
				}
				else
				{
					qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bolt_hit3_wav, 1.0f, qk::ATTN_NORM);
				}
			}
			game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			game::self ().set (&qfields::nextthink, (G->time + 2.0f) + qbi::random ());
			game::self ().set (&qfields::ltime, E (G->self)->nextthink);
			game::self ().set (&qfields::think, game::Fn (fnum::ad_model_fade));
			return;
		}
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SNG)
		{
			qc::WriteByte (to::everyoneLossy (), TE_SUPERSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_LASER)
		{
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_GROCK)
		{
			qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_WIZ)
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SPID)
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SWAMP)
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_VORE)
		{
			qc::WriteByte (to::everyoneLossy (), TE_SUPERSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_ELF)
		{
			qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_FURY2)
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_NOUR1)
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_BLBOLT)
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_BLBOLT2)
		{
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		}
		else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_HKN)
		{
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), TE_SPIKE);
		}
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	}
	qc::ad_entity_remove (G->self, 2.0f);
	qc::VR_Proj_End ();
}

// ad/ad_ai_projectiles.qc:844
void ad_launch_projectile (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_launch_projectile);
	// AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, qk::VR_AIM_NARROW);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::owner, self);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_nail);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	if ((E (G->ad_newmis)->ad_classtype == qk::ad_CT_PROJ_NG) || (E (G->ad_newmis)->ad_classtype == qk::ad_CT_PROJ_SNG))
	{
		// Ammo type
		G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJNAILS);
		// Ammo type (default)
	}
	else
	{
		G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJALL);
	}
	if (self->ad_classtype == qk::ad_CT_PLAYER)
	{
		if (G->ad_playerprojsize == 0.0f)
		{
			// Large collision
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
			// Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		}
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTPIERCE) &&
		    (E (G->ad_newmis)->ad_classgroup == qk::ad_CG_PROJNAILS))
		{
			G->ad_newmis.set (&qfields::ad_projeffect, qk::ad_IT_ARTPIERCE);
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_LASER)
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		G->ad_newmis.set (&qfields::effects, qk::EF_DIMLIGHT);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_BOLT1)
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		G->ad_newmis.set (&qfields::ad_bodyfadeaway, 1.0f);
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		// Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	G->ad_newmis.set (&qfields::solid, qk::SOLID_BBOX);
	qc::VR_Proj_Mark (G->ad_newmis);
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_Projectile));
	G->ad_newmis.set (&qfields::nextthink, G->time + qk::ad_LIFE_PROJECTILE);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	if (ad_proj_type == qk::ad_CT_PROJ_NG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NG));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SNG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SNG));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_REFNG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NGRED));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SANTA)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SNOWBALL));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_BOLT1)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BOLT2));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BOLT1));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_HKN)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_HKNGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_HKN));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_DLORD)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DLORD1));
		if (qc::ad_visible (self, self->enemy) != 0.0f)
		{
			G->ad_newmis.set (&qfields::enemy, self->enemy);
			G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
			G->ad_newmis.set (&qfields::think, self->ad_th_updmissile);
		}
	}
	else if ((ad_proj_type == qk::ad_CT_PROJ_LASER) || (ad_proj_type == qk::ad_CT_PROJ_RICLASER))
	{
		if (ad_proj_type == qk::ad_CT_PROJ_RICLASER)
		{
			G->ad_newmis.set (&qfields::ad_attack_ricochet, 3.0f);
			G->ad_newmis.set (&qfields::dmg, qk::ad_DAMAGE_LASER);
			G->ad_newmis.set (&qfields::ad_attack_lifetime, G->time + qk::ad_LIFE_PROJECTILE);
			G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
			G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Think_Projectile));
		}
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASERGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LASER));
		}
		if (G->ad_ext_dppart != 0.0f)
		{
			if (E (G->ad_newmis)->ad_poisonous != 0.0f)
			{
				bi::particleeffectnum (Str (G->ad_DPP_TRPOISON));
				G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
			}
			else
			{
				bi::particleeffectnum (Str (G->ad_DPP_TRLASER));
				G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
				// Remove any glows
			}
			G->ad_newmis.set (&qfields::effects, 0.0f);
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_WBONE)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WPOISON));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WBONE));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_WIZ)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WIZ));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_MPOISON)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_MPOISON));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_MBLOOD)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_MBLOOD));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_MONNG)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NGRED));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SCORP)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SCORP));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_FURY2)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FURY2));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_NOUR1)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NOUR1));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_BLBOLT)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_PROJ_BLBOLT2);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORDBOLT2));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORDBOLT1));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_GROCK)
	{
		if (qbi::random () < 0.5f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GROCK1));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GROCK2));
		}
		G->ad_newmis.set (&qfields::frame, qbi::rint (qbi::random () * 9.0f));
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 200.0f, 1.0f));
		QSETV3 (G->ad_newmis, fld::avelocity, 476607, QV (OFS_RETURN));
	}
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	G->ad_newmis.set (&qfields::finalangle, ad_dir);
	G->ad_newmis.set (&qfields::velocity, E (G->ad_newmis)->finalangle * E (G->ad_newmis)->ad_attack_speed);
	bi::vectoangles (E (G->ad_newmis)->finalangle);
	QSETV3 (G->ad_newmis, fld::angles, 476620, QV (OFS_RETURN));
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (G->ad_newmis, ad_org);
}

// ad/ad_ai_projectiles.qc:991
void ad_Touch_HomingMissile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_HomingMissile);
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	if (qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->ad_oldenemy.bits ())), G->other) != 0.0f)
	{
		qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, E (G->self)->origin, Str (G->ad_SOUND_RESIST_ROCKET));
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 250.0f);
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 300.0f, 50.0f, 150.0f);
	}
	else
	{
		if (qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->ad_oldenemy.bits ())), G->other, 1.0f) &&
		    (E (G->other)->ad_brktrigmissile != 0.0f))
		{
			qc::ad_trigger_ent (G->other, Ent (QI (E (G->self)->ad_oldenemy.bits ())));
		}
		else if (E (G->other)->ad_classgroup == qk::ad_CG_ZOMBIE)
		{
			qc::ad_T_Damage (G->other, G->world, G->world, qk::ad_DAMAGE_ZOMBIECLASS, qk::ad_NOARMOR);
		}
		else
		{
			game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SHUB1)
			{
				game::self ().set (&qfields::pos1, E (E (G->self)->ad_oldenemy)->pos2);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SHAL)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_HMSHAL);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SERG)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_HMSERG);
			}
			else
			{
				QSETF (G->self, fld::pos1_z, 476721, qk::ad_DAMAGE_MONROCKET);
			}
			float t0 = E (G->self)->pos1.x;
			F (OFS_RETURN) = qbi::random ();
			game::self ().set (&qfields::dmg, t0 + (F (OFS_RETURN) * E (G->self)->pos1.y));
			if (E (G->other)->ad_resist_rockets != 0.0f)
			{
				F (OFS_RETURN) = qc::ad_Resist_Damage (G->other, qk::IT_ROCKETS, E (G->self)->dmg);
				game::self ().set (&qfields::dmg, F (OFS_RETURN));
			}
			t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
			float t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT);
			}
			if (t0 && t1)
			{
				// Play impact sound
				qc::ad_PlayBlastBeltSound (G->other);
				if (E (G->other)->health > 0.0f)
				{
					if (E (G->self)->dmg <= 0.0f && E (G->self)->pos1.z > 0.0f)
					{
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->ad_oldenemy.bits ())),
						                 E (G->self)->pos1.z * qk::ad_ART_BLASTBELT_DD,
						                 qk::ad_DAMARMOR);
					}
					else if (E (G->self)->dmg > 0.0f)
					{
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->ad_oldenemy.bits ())),
						                 E (G->self)->dmg * qk::ad_ART_BLASTBELT_DD,
						                 qk::ad_DAMARMOR);
					}
				}
				if (E (G->self)->pos1.z > 0.0f)
				{
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       E (G->self)->pos1.z,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       qk::ad_IGNORECLASS);
				}
			}
			else
			{
				if (E (G->self)->dmg > 0.0f && E (G->other)->health > 0.0f)
				{
					qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->ad_oldenemy.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
				}
				if (E (G->self)->pos1.z > 0.0f)
				{
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       E (G->self)->pos1.z,
					                       Ent (QI (E (G->self)->ad_oldenemy.bits ())),
					                       qk::ad_IGNORECLASS);
				}
				else if (E (G->self)->ad_poisonous == 1.0f)
				{
					qc::ad_PoisonDeBuff (G->other);
				}
			}
		}
		if (E (G->other)->ad_resist_rockets > 0.0f)
		{
			qc::ad_Resist_Rockets (G->other, E (G->self)->origin);
		}
		else if (G->ad_ext_dppart != 0.0f)
		{
			if (E (G->self)->ad_poisonous == 1.0f)
			{
				game::self ().set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEPOISON));
			}
			bi::particleeffectnum (E (G->self)->ad_dpp_name);
			bi::pointparticles (F (OFS_RETURN), E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_REXP3), 1.0f, qk::ATTN_NORM);
		}
		else if (E (G->self)->ad_poisonous != 0.0f)
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			qc::WriteByte (to::everyoneLossy (), 51.0f);
			qc::WriteByte (to::everyoneLossy (), 8.0f);
			qc::ad_SpawnExplosion (qk::ad_EXPLODE_POISON_SMALL, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			qc::ad_SpawnExplosion (qk::ad_EXPLODE_SMALL, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		}
	}
	qc::ad_entity_remove (G->self, 4.0f);
	qc::VR_Proj_End ();
}

// ad/ad_ai_projectiles.qc:1120
void ad_ShalMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ShalMissileTouch);
	qc::ad_Touch_HomingMissile ();
}

// ad/ad_ai_projectiles.qc:1124
void ad_Steer_HomingMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Steer_HomingMissile);
	if (E (self->enemy)->health < 1.0f)
	{
		bi::remove (self);
		return;
	}
	if (G->ad_intermission_running > 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (self->waitmin < G->time)
	{
		self.set (&qfields::owner, self);
	}
	if ((E (self->owner)->health < 1.0f) && (self->ad_no_trackondeath == 1.0f))
	{
		self.set (&qfields::ad_no_trackondeath, qk::ad_NEGATIVE);
	}
	if (self->ad_no_trackondeath == qk::ad_NEGATIVE)
	{
		return;
	}
	glm::vec3 v0 = E (self->enemy)->origin + self->v_angle;
	self.set (&qfields::ad_finaldest, v0);
	self.set (&qfields::ad_attack_track, qbi::normalize (self->ad_finaldest - self->origin));
	v0 = self->ad_attack_track * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	self.set (&qfields::angles, bi::vectoangles (self->velocity));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	self.set (&qfields::think, game::Fn (fnum::ad_Steer_HomingMissile));
}

// ad/ad_ai_projectiles.qc:1156
void ad_Launch_HomingMissile (Ent self, glm::vec3 ad_orgofs, glm::vec3 ad_targofs, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_HomingMissile);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	if (qc::ad_entity_pcontent (self, ad_org) != 0.0f)
	{
		return;
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_oldenemy, self);
	G->ad_newmis.set (&qfields::owner, self);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_rocket);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJROCKETS);
	// Default = large collision
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// Used for homing target
	G->ad_newmis.set (&qfields::enemy, self->enemy);
	// Store for later
	G->ad_newmis.set (&qfields::v_angle, ad_targofs);
	glm::vec3 ad_dir = qbi::normalize ((E (self->enemy)->origin + E (G->ad_newmis)->v_angle) - ad_org);
	float ad_dist = qbi::vlen (E (self->enemy)->origin - ad_org);
	float ad_flytime = ad_dist * 0.00200000009f;
	if (ad_flytime < 0.100000001f)
	{
		ad_flytime = 0.100000001f;
	}
	G->ad_newmis.set (&qfields::solid, qk::SOLID_BBOX);
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_HomingMissile));
	G->ad_newmis.set (&qfields::nextthink, ad_flytime + G->time);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Steer_HomingMissile));
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	if (self->ad_no_trackondeath == qk::ad_NEGATIVE)
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, 0.0f);
	}
	else if (self->ad_no_trackondeath == 1.0f)
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, 1.0f);
	}
	else if (G->ad_map_notrackondeath == 1.0f)
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, 1.0f);
	}
	else
	{
		G->ad_newmis.set (&qfields::ad_no_trackondeath, 0.0f);
	}
	G->ad_newmis.set (&qfields::waitmin, G->time + 3.0f);
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	if (ad_proj_type == qk::ad_CT_PROJ_SHAL)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHALGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHAL));
		}
		G->ad_newmis.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEVORESPIKE));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SERG)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHALGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SERG));
		}
		G->ad_newmis.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEEXPLODE));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SHUB1)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHUB1));
		G->ad_newmis.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TEEXPLODE));
		bi::makevectors (self->angles);
		ad_dir = G->v_up * 0.5f;
	}
	G->ad_newmis.set (&qfields::ad_attack_track, ad_dir);
	v0 = E (G->ad_newmis)->ad_attack_track * E (G->ad_newmis)->ad_attack_speed;
	G->ad_newmis.set (&qfields::velocity, v0);
	bi::vectoangles (self->velocity);
	QSETV3 (G->ad_newmis, fld::angles, 477095, QV (OFS_RETURN));
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
	QSETV3 (G->ad_newmis, fld::avelocity, 477101, QV (OFS_RETURN));
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (G->ad_newmis, ad_org);
}

// ad/ad_ai_projectiles.qc:1241
void ad_Touch_Missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Missile);
	float ad_lavadmg = F (77220); // (read before written on a path: the VM's slot)
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		qc::ad_entity_remove (G->self, 0.100000001f);
		return;
	}
	// Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// stop packs of owners killing each other
	if (E (G->self)->ad_oldenemy)
	{
		if (E (G->other)->ad_classtype == E (E (G->self)->ad_oldenemy)->ad_classtype)
		{
			return;
		}
	}
	if ((E (G->self)->ad_classtype == qk::ad_CT_PROJ_SKULLW) &&
	    (E (G->self)->ad_th_updmissile != game::Fn (fnum::ad_SUB_Null)))
	{
		QCALLD (E (G->self)->ad_th_updmissile);
		return;
	}
	// Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	if (qc::ad_ai_immunebreakable (Ent (QI (E (G->self)->owner.bits ())), G->other) != 0.0f)
	{
		qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, E (G->self)->origin, Str (G->ad_SOUND_RESIST_ROCKET));
		qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 150.0f);
		if (qbi::random () < 0.5f)
		{
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 50.0f, 250.0f);
		}
		if (qbi::random () < 0.5f)
		{
			qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 300.0f, 50.0f, 150.0f);
		}
	}
	else
	{
		if (qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->owner.bits ())), G->other, 1.0f) &&
		    (E (G->other)->ad_brktrigmissile != 0.0f))
		{
			qc::ad_trigger_ent (G->other, Ent (QI (E (G->self)->owner.bits ())));
		}
		else
		{
			if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_ROCKET)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLPLAYER);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_LAVA)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLPLAYER);
				ad_lavadmg = 1.0f;
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_CHTHON)
			{
				game::self ().set (&qfields::pos1, E (E (G->self)->owner)->pos2);
				ad_lavadmg = 1.0f;
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_FIRETOP)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLFIRETOP);
				ad_lavadmg = 1.0f;
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_EIDO1)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLEIDO);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_ICEG1)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLICEG);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_BLORD2)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLBLORD);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_BLORD)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLBLORD);
				game::self ().set (&qfields::oldorigin, E (G->self)->origin);
				game::self ().set (&qfields::origin, E (G->self)->origin - (8.0f * qbi::normalize (E (G->self)->velocity)));
				game::self ().set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_BLORD1S));
				game::self ().set (&qfields::ad_gib1frame, 9.0f);
				qc::ad_ThrowGib (game::self (), 11.0f, qbi::rint (0.5f + (qbi::random () * 3.0f)));
				game::self ().set (&qfields::origin, E (G->self)->oldorigin);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_ARMY)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLARMY);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SWEEP1)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLSWEEPER);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_DGUARDQ)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLDGUARDQ);
				ad_lavadmg = 1.0f;
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_DROLE)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLDROLE);
				ad_lavadmg = 1.0f;
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_FURY1)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLFURY);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_DPRINCE1)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLDPRINCE);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_GARG)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLGARG);
				ad_lavadmg = 1.0f;
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_JIM2)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLJIM2);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SKULLW)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLSKULLW);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_DEFLECT1)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLDEFLECT);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_SEEKER)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLSEEKER);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_MAMMOTH)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLMAMMOTH);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_JUDGER)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLJUDGE);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_JUSTICER)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLJUDGE);
			}
			else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_RAINDEER)
			{
				game::self ().set (&qfields::pos1, qk::ad_DAMAGE_RLRAINDEER);
			}
			if (E (G->other)->ad_classgroup == qk::ad_CG_ZOMBIE)
			{
				if (E (G->self)->pos1.x < qk::ad_DAMAGE_RLKILLZOM)
				{
					QSETF (G->self, fld::pos1, 477373, qk::ad_DAMAGE_RLKILLZOM);
				}
			}
			game::self ().set (&qfields::dmg, E (G->self)->pos1.x + (qbi::random () * E (G->self)->pos1.y));
			if (E (G->other)->ad_resist_rockets != 0.0f)
			{
				float t91 = qc::ad_Resist_Damage (G->other, qk::IT_ROCKETS, E (G->self)->dmg);
				game::self ().set (&qfields::dmg, t91);
			}
			float t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
			int t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD));
			}
			if (t0 && QF (t1) && (ad_lavadmg == 1.0f))
			{
				qc::ad_PlayLavaShieldSound (G->other);
				game::self ().set (&qfields::dmg, qbi::floor (E (G->self)->dmg * 0.5f));
				if (E (G->self)->dmg <= 0.0f)
				{
					game::self ().set (&qfields::dmg, 0.0f);
				}
			}
			t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT));
			}
			if (t0 && QF (t1))
			{
				// Play impact sound
				qc::ad_PlayBlastBeltSound (G->other);
				if (E (G->other)->health > 0.0f)
				{
					if ((E (G->self)->dmg <= 0.0f) && (E (G->self)->pos1.z > 0.0f))
					{
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->owner.bits ())),
						                 E (G->self)->pos1.z * qk::ad_ART_BLASTBELT_DD,
						                 qk::ad_DAMARMOR);
					}
					else if (E (G->self)->dmg > 0.0f)
					{
						qc::ad_T_Damage (G->other,
						                 G->self,
						                 Ent (QI (E (G->self)->owner.bits ())),
						                 E (G->self)->dmg * qk::ad_ART_BLASTBELT_DD,
						                 qk::ad_DAMARMOR);
					}
				}
				if (E (G->self)->pos1.z > 0.0f)
				{
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->owner.bits ())),
					                       E (G->self)->pos1.z,
					                       G->other,
					                       qk::ad_DAMAGEALL);
				}
			}
			else
			{
				if ((E (G->self)->dmg > 0.0f) && (E (G->other)->health > 0.0f))
				{
					qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
				}
				if (E (G->self)->pos1.z > 0.0f)
				{
					qc::ad_T_RadiusDamage (G->self,
					                       Ent (QI (E (G->self)->owner.bits ())),
					                       E (G->self)->pos1.z,
					                       G->other,
					                       qk::ad_DAMAGEALL);
				}
			}
		}
		if (E (G->other)->ad_resist_rockets > 0.0f)
		{
			qc::ad_Resist_Rockets (G->other, E (G->self)->origin);
		}
		else
		{
			if (E (G->self)->ad_poisonous == 1.0f)
			{
				game::self ().set (&qfields::height, qk::ad_EXPLODE_POISON_MED);
				qc::ad_PoisonDeBuff (G->other);
			}
			game::self ().set (&qfields::origin, E (G->self)->origin - (8.0f * qbi::normalize (E (G->self)->velocity)));
			if (E (G->self)->height < qk::ad_EXPLODE_PLASMA_SMALL)
			{
				qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
			}
			if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
			}
			qc::ad_SpawnExplosion (E (G->self)->height, E (G->self)->origin, Str (QI (E (G->self)->noise.bits ())));
		}
	}
	qc::ad_entity_remove (G->self, 1.0f);
	qc::VR_Proj_End ();
}

// ad/ad_ai_projectiles.qc:1407
void ad_Puff_Missile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Puff_Missile);
	QSETV (OFS_PARM1, self->origin);
	F (OFS_PARM0) = qk::ad_EXPLODE_BURST_SMOKE;
	I (OFS_PARM2) = qstr::empty.id ();
	QCPP_CALL (477541, 3, game::entry<qc::ad_SpawnExplosion>);
	qc::ad_entity_remove (self, 0.100000001f);
}

// ad/ad_ai_projectiles.qc:1414
void ad_T_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_T_MissileTouch);
	qc::ad_Touch_Missile ();
}

// ad/ad_ai_projectiles.qc:1418
void ad_Steer_LimitedMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Steer_LimitedMissile);
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_Puff_Missile (self);
		return;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::ad_Puff_Missile (self);
		return;
	}
	if (self->ad_attack_finished < G->time)
	{
		if (self->ad_part_qctrail == 0.0f)
		{
			qc::ad_Puff_Missile (self);
		}
		return;
	}
	if ((self->ad_attack_instant == 1.0f) && QCPP_SNE (self->noise1, qstr::empty))
	{
		qc::sound (self, qk::CHAN_WEAPON, self->noise1, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::ad_attack_instant, 0.0f);
	if (E (self->owner)->health < 1.0f)
	{
		self.set (&qfields::ad_attack_disabled, 1.0f);
	}
	else if (E (self->enemy)->health < 1.0f)
	{
		self.set (&qfields::ad_attack_disabled, 1.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_Steer_LimitedMissile));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	self.set (&qfields::count, self->count + 1.0f);
	if (self->count > (5.0f + (G->ad_skill * 5.0f)))
	{
		self.set (&qfields::ad_attack_disabled, 1.0f);
	}
	if (!QI (self->ad_attack_disabled))
	{
		float ad_veclen = qbi::vlen (E (self->enemy)->origin - self->origin);
		float ad_vecdist = qk::ad_SPEED_ROCSTEERDIS - (G->ad_skill * qk::ad_SPEED_ROCSTEERDISSKILL);
		if (ad_veclen < ad_vecdist)
		{
			self.set (&qfields::ad_attack_disabled, 1.0f);
		}
		else
		{
			bi::traceline (E (self->owner)->origin + self->ad_attack_offset, self->ad_attack_origin, 1.0f, self->owner);
			if (G->trace_fraction == 1.0f)
			{
				self.set (&qfields::ad_attack_origin, E (self->enemy)->origin);
				self.set (&qfields::ad_attack_track, self->ad_attack_origin - self->origin);
				if (self->ad_attack_steering < 1.0f)
				{
					self.set (&qfields::ad_attack_track, self->ad_attack_track * self->ad_attack_steering);
					self.set (&qfields::ad_attack_steering, self->ad_attack_steering + qk::ad_SPEED_ROCSTEERINCACC);
				}
				self.set (&qfields::ad_attack_track, qbi::normalize (self->ad_attack_track));
			}
			else
			{
				self.set (&qfields::ad_attack_disabled, 1.0f);
			}
		}
	}
	if (self->ad_attack_speed < self->ad_attack_maxspeed)
	{
		self.set (&qfields::ad_attack_speed,
		          (self->ad_attack_speed + qk::ad_SPEED_ROCSTEERINC) + (G->ad_skill * qk::ad_SPEED_ROCSTEERINCSKILL));
		if (self->ad_attack_speed > self->ad_attack_maxspeed)
		{
			self.set (&qfields::ad_attack_speed, self->ad_attack_maxspeed);
		}
	}
	self.set (&qfields::velocity, self->ad_attack_track * self->ad_attack_speed);
	if (self->ad_attack_angle != 0.0f)
	{
		self.set (&qfields::angles, bi::vectoangles (self->velocity));
	}
}

// ad/ad_ai_projectiles.qc:1517
void ad_Launch_Missile (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type, float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Missile);
	// AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, qk::VR_AIM_NARROW);
	if (qc::ad_entity_pcontent (self, ad_org) != 0.0f)
	{
		return;
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::owner, self);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_rocket);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJROCKETS);
	if (self->ad_classtype == qk::ad_CT_PLAYER)
	{
		if (G->ad_playerprojsize == 0.0f)
		{
			// Large collision
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
			// Small collision
		}
		else
		{
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		}
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		if (self->ad_classtype == qk::ad_CT_MONGARGOYLE)
		{
			G->ad_newmis.set (&qfields::ad_oldenemy, self);
		}
		// Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	G->ad_newmis.set (&qfields::solid, qk::SOLID_BBOX);
	qc::VR_Proj_Mark (G->ad_newmis);
	// Default touch/impact
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_Missile));
	// Default impact sound
	G->ad_newmis.set (&qfields::height, qk::ad_EXPLODE_SMALL);
	// current/max speed
	G->ad_newmis.set (&qfields::ad_attack_maxspeed, ad_proj_speed);
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	// Take poison from owner (firing)
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	// Used later for steering
	G->ad_newmis.set (&qfields::ad_attack_finished, G->time + qk::ad_LIFE_ROCKET);
	// End of projectile life
	G->ad_newmis.set (&qfields::nextthink, E (G->ad_newmis)->ad_attack_finished);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	if (ad_proj_type == qk::ad_CT_PROJ_ROCKET)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_GARG)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GARGOYLEGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GARGOYLE));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_FURY1)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHALGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FURY1));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SKULLW)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWSKULLP));
			G->ad_newmis.set (&qfields::ad_th_updmissile, self->ad_th_updmissile);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWSKULL));
			G->ad_newmis.set (&qfields::ad_th_updmissile, game::Fn (fnum::ad_SUB_Null));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_DGUARDQ)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DGUARDQ));
		G->ad_newmis.set (&qfields::noise, qstr::dguard_hit_wav);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_DROLE)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DROLEGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_DROLE));
		}
		G->ad_newmis.set (&qfields::noise, qstr::drole_r_explode_wav);
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.0250000004f);
		G->ad_newmis.set (&qfields::think, self->ad_th_updmissile);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_RAINDEER)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_RAIND));
		G->ad_newmis.set (&qfields::noise, qstr::xmas_raindeer_hit_wav);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_BLORD)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_PROJ_BLORD2);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORD2B));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BLORD1B));
			// Large size
		}
		G->ad_newmis.set (&qfields::frame, 7.0f);
		G->ad_newmis.set (&qfields::noise, qstr::boglord_slime_explode_wav);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_JIM2)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		G->ad_newmis.set (&qfields::noise, qstr::jim_rocket_hit_wav);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SEEKER)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		G->ad_newmis.set (&qfields::noise, qstr::seeker_rocket_hit_wav);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_LAVA)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LAVA));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_FIRETOP)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LAVA));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_CHTHON)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_CHTHON_GREEN) != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SLIME));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_LAVA));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_EIDO1)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_EIDO1));
		G->ad_newmis.set (&qfields::frame, 7.0f);
		if (qbi::random () < 0.5f)
		{
			G->ad_newmis.set (&qfields::noise, qstr::eidolon_rock_hit1_wav);
		}
		else
		{
			G->ad_newmis.set (&qfields::noise, qstr::eidolon_rock_hit2_wav);
		}
		if (qbi::random () < 0.5f)
		{
			G->ad_newmis.set (&qfields::height, qk::ad_EXPLODE_MED);
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_ICEG1)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GSHARD));
		G->ad_newmis.set (&qfields::noise, qstr::golem_iceshard_impact_wav);
		G->ad_newmis.set (&qfields::height, qk::ad_EXPLODE_ICE_BIG);
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
		G->ad_newmis.set (&qfields::think, self->ad_th_updmissile);
		G->ad_newmis.set (&qfields::pos1, E (self->enemy)->origin);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_ARMY)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKETGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		}
		G->ad_newmis.set (&qfields::noise, qstr::soldier_rocket_hit_wav);
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		G->ad_newmis.set (&qfields::ad_attack_rage, 1.0f);
		G->ad_newmis.set (&qfields::ad_attack_angle, 1.0f);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_DEFLECT1)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKETGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		}
		G->ad_newmis.set (&qfields::noise, qstr::deflector_rocket_hit_wav);
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		// Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, 1.0f);
		// Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, 1.0f);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_DPRINCE1)
	{
		bi::setmodel (G->ad_newmis, self->ad_attack_proj1);
		// Custom trail
		G->ad_newmis.set (&qfields::ad_part_qctrail, 1.0f);
		G->ad_newmis.set (&qfields::ad_part_style, self->ad_part_style);
		G->ad_newmis.set (&qfields::ad_part_trstyle, self->ad_part_trstyle);
		G->ad_newmis.set (&qfields::ad_dpp_name, self->ad_dpp_name);
		G->ad_newmis.set (&qfields::ad_attack_speed, 100.0f);
		// Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, 1.0f);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_JUDGER)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_JUDGER));
		G->ad_newmis.set (&qfields::noise, qstr::judge_magic_hit_wav);
		G->ad_newmis.set (&qfields::ad_attack_speed, 100.0f);
		// Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, 1.0f);
		// Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, 1.0f);
		// Really tall
		G->ad_newmis.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 32.0f));
		G->ad_newmis.set (&qfields::ad_attack_steering, 0.5f);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_JUSTICER)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_JUDGER));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_MAMMOTH)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ROCKET));
		G->ad_newmis.set (&qfields::noise, qstr::mammoth_rocket_hit_wav);
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		// Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, 1.0f);
		// Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, 1.0f);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SWEEP1)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWEEPER1));
		G->ad_newmis.set (&qfields::noise, qstr::sweeper_mine_hit_wav);
		G->ad_newmis.set (&qfields::ad_attack_instant, 1.0f);
		G->ad_newmis.set (&qfields::noise1, qstr::sweeper_mine_fire_wav);
		G->ad_newmis.set (&qfields::ad_attack_speed, 200.0f);
		// Steering missile
		G->ad_newmis.set (&qfields::ad_attack_rage, 1.0f);
		// Rotate towards direction
		G->ad_newmis.set (&qfields::ad_attack_angle, 1.0f);
	}
	if (E (G->ad_newmis)->ad_attack_rage == 1.0f)
	{
		G->ad_newmis.set (&qfields::ad_attack_track, ad_dir);
		if (E (G->ad_newmis)->ad_attack_steering == 0.0f)
		{
			G->ad_newmis.set (&qfields::ad_attack_steering, qk::ad_SPEED_ROCSTEERBASE);
		}
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		G->ad_newmis.set (&qfields::enemy, Ent (I (OFS_RETURN)));
		G->ad_newmis.set (&qfields::ad_attack_origin, E (E (G->ad_newmis)->enemy)->origin);
		G->ad_newmis.set (&qfields::ad_attack_disabled, 0.0f);
		G->ad_newmis.set (&qfields::ad_part_exitpuff, 1.0f);
		if (E (G->ad_newmis)->ad_part_qctrail == 1.0f)
		{
			G->ad_newmis.set (&qfields::ad_part_secfunc, game::Fn (fnum::ad_Steer_LimitedMissile));
			G->ad_newmis.set (&qfields::ad_part_sectimer, G->time + 0.100000001f);
		}
		else
		{
			G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Steer_LimitedMissile));
			G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
		}
	}
	G->ad_newmis.set (&qfields::velocity, ad_dir * E (G->ad_newmis)->ad_attack_maxspeed);
	G->ad_newmis.set (&qfields::avelocity, ad_avel);
	bi::vectoangles (E (G->ad_newmis)->velocity);
	QSETV3 (G->ad_newmis, fld::angles, 478104, QV (OFS_RETURN));
	// Save starting origin
	G->ad_newmis.set (&qfields::origin, ad_org);
	G->ad_newmis.set (&qfields::oldorigin, ad_org);
	// Move to start point
	bi::setorigin (G->ad_newmis, E (G->ad_newmis)->origin);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (E (G->ad_newmis)->ad_part_qctrail == 1.0f)
	{
		float t0 = G->ad_ext_dppart != 0.0f;
		if (QI (t0))
		{
			t0 = QCPP_SNE (E (G->ad_newmis)->ad_dpp_name, qstr::empty);
		}
		if (G->ad_ext_dppart && t0)
		{
			bi::particleeffectnum (E (G->ad_newmis)->ad_dpp_name);
			G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
			G->ad_newmis.set (&qfields::effects, 0.0f);
		}
		qc::ad_Default_ParticleTrail (G->ad_newmis);
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Custom_ParticleTrail));
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.0199999996f);
	}
	qc::VR_AD_Ordnance (G->ad_newmis);
}

// ad/ad_ai_projectiles.qc:1759
void ad_Explode_Grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Explode_Grenade);
	if (E (G->self)->state == qk::ad_STATE_DISABLED)
	{
		return;
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	game::self ().set (&qfields::state, qk::ad_STATE_DISABLED);
	if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_GLMON)
	{
		game::self ().set (&qfields::dmg, qk::ad_DAMAGE_MONGRENADE);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_MEGG)
	{
		game::self ().set (&qfields::dmg, 0.0f);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_PROJ_NOUR2)
	{
		game::self ().set (&qfields::dmg, qk::ad_DAMAGE_MONGRENADE);
		game::self ().set (&qfields::oldorigin, E (G->self)->origin);
		game::self ().set (&qfields::origin, E (G->self)->origin - (8.0f * qbi::normalize (E (G->self)->velocity)));
		game::self ().set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_NOUR2S));
		game::self ().set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_ACID);
		game::self ().set (&qfields::max_health, qk::ad_MON_GIBFOUNTAIN);
		game::self ().set (&qfields::ad_gib1frame, 9.0f);
		game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
		game::self ().set (&qfields::ad_gibpartstyle, qk::ad_PARTICLE_BURST_YELLOW);
		game::self ().set (&qfields::ad_gib1dmg, qbi::rint (2.0f + (qbi::random () * G->ad_skill)));
		game::self ().set (&qfields::ad_gib1exp, qk::ad_EXPLODE_BURST_POISON);
		qc::ad_ThrowGib (game::self (), 11.0f, qbi::rint (1.0f + (qbi::random () * (1.0f + G->ad_skill))));
		game::self ().set (&qfields::origin, E (G->self)->oldorigin);
		game::self ().set (&qfields::noise, qstr::nour_explode2_wav);
	}
	else if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, qk::ad_DAMAGE_PLAYGRENADE);
	}
	if (E (G->self)->dmg > 0.0f)
	{
		qc::ad_T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->world, qk::ad_DAMAGEALL);
	}
	float t0 = (float)((int)E (E (G->self)->ad_activate)->flags & (int)qk::FL_CLIENT);
	float t1 = (t0 != 0.0f) && (E (E (G->self)->ad_activate)->takedamage == qk::DAMAGE_AIM);
	if (t0 && t1 && (float)((int)E (E (G->self)->ad_activate)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT))
	{
		// Play impact sound
		qc::ad_PlayBlastBeltSound (G->other);
		if (E (G->self)->dmg > 0.0f && E (E (G->self)->ad_activate)->health > 0.0f)
		{
			qc::ad_T_Damage (Ent (QI (E (G->self)->ad_activate.bits ())),
			                 G->self,
			                 Ent (QI (E (G->self)->owner.bits ())),
			                 E (G->self)->dmg * qk::ad_ART_BLASTBELT_DD,
			                 qk::ad_DAMARMOR);
		}
	}
	if (E (E (G->self)->ad_activate)->ad_resist_rockets > 0.0f)
	{
		qc::ad_Resist_Rockets (Ent (QI (E (G->self)->ad_activate.bits ())), E (G->self)->origin);
	}
	else
	{
		if (E (G->self)->ad_poisonous == 1.0f)
		{
			game::self ().set (&qfields::height, qk::ad_EXPLODE_POISON_MED);
			qc::ad_PoisonDeBuff (G->other);
		}
		if (E (G->self)->height < qk::ad_EXPLODE_PLASMA_SMALL)
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
			qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		}
		qc::ad_SpawnExplosion (E (G->self)->height, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
	}
	qc::ad_entity_remove (G->self, 1.0f);
}

// ad/ad_ai_projectiles.qc:1840
void ad_Touch_Grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_Grenade);
	if (qc::ad_entity_pcontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	// Touching attacker, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// Always keep track of what to damage
	game::self ().set (&qfields::ad_activate, G->other);
	// Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	if ((E (G->self)->ad_classtype == qk::ad_CT_PROJ_MEGG) && (E (G->other)->takedamage == qk::DAMAGE_AIM))
	{
		F (OFS_RETURN) = qc::ad_CheckZeroVector (E (G->self)->velocity);
		if (F (OFS_RETURN) == 0.0f)
		{
			bi::vectoangles (E (G->self)->mangle);
			QSETV3 (G->self, fld::angles, 478335, QV (OFS_RETURN));
			float t90 = qc::ad_anglemod (E (G->self)->angles.y + 180.0f);
			QSETF (G->self, fld::angles_y, 478340, t90);
			// Reverse direction
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f) - E (G->self)->mangle);
			// Update new direction
			game::self ().set (&qfields::mangle, E (G->self)->velocity);
			qc::sound (G->self, qk::CHAN_WEAPON, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
			if (qbi::vlen (E (G->self)->velocity) > 100.0f)
			{
				game::self ().set (&qfields::nextthink, G->time + qk::ad_LIFE_EGG);
			}
		}
	}
	else
	{
		float t0 = qc::ad_ai_foundbreakable (Ent (QI (E (G->self)->owner.bits ())),
		                                     Ent (QI (E (G->self)->ad_activate.bits ())),
		                                     1.0f);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (E (G->self)->owner)->flags & (int)qk::FL_MONSTER);
		}
		if (t0 && t1)
		{
			qc::ad_trigger_ent (Ent (QI (E (G->self)->ad_activate.bits ())), Ent (QI (E (G->self)->owner.bits ())));
			qc::ad_Explode_Grenade ();
		}
		else if (E (E (G->self)->ad_activate)->takedamage == qk::DAMAGE_AIM)
		{
			qc::ad_Explode_Grenade ();
		}
		else
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
			if (qc::ad_CheckZeroVector (E (G->self)->velocity) != 0.0f)
			{
				game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
		}
	}
	qc::VR_Proj_End ();
}

// ad/ad_ai_projectiles.qc:1888
void ad_maphack_grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_maphack_grenade);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_PROJ_GLMON);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_PROJGRENADES);
	if (!QI (E (G->self)->height))
	{
		game::self ().set (&qfields::height, qk::ad_EXPLODE_SMALL);
	}
	qc::ad_Explode_Grenade ();
}

// ad/ad_ai_projectiles.qc:1898
void ad_GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrenadeTouch);
	qc::ad_maphack_grenade ();
}

// ad/ad_ai_projectiles.qc:1905
void ad_Launch_Grenade (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Grenade);
	// AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend (self, ad_dir, qk::VR_AIM_WIDE);
	if (qc::ad_entity_pcontent (self, ad_org) != 0.0f)
	{
		return;
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::owner, self);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_grenade);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// Ammo type
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJGRENADES);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	// Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	G->ad_newmis.set (&qfields::solid, qk::SOLID_BBOX);
	qc::VR_Proj_Mark (G->ad_newmis);
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_Grenade));
	G->ad_newmis.set (&qfields::nextthink, G->time + qk::ad_LIFE_GRENADE);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Explode_Grenade));
	G->ad_newmis.set (&qfields::noise, qstr::weapons_bounce_wav);
	G->ad_newmis.set (&qfields::ad_bbmaxs, qk::VEC_ORIGIN);
	G->ad_newmis.set (&qfields::ad_bbmins, qk::VEC_ORIGIN);
	G->ad_newmis.set (&qfields::height, qk::ad_EXPLODE_SMALL);
	G->ad_newmis.set (&qfields::ad_poisonous, E (E (G->ad_newmis)->owner)->ad_poisonous);
	if (ad_proj_type == qk::ad_CT_PROJ_GL)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GRENADE));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_GLMON)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GRENADEGRN));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_GRENADE));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_FLESH)
	{
		if (E (G->ad_newmis)->ad_poisonous != 0.0f)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FLESHP));
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FLESH));
		}
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_MEGG)
	{
		if (self->ad_classtype == qk::ad_CT_MONWRAITH)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_WEGG));
			G->ad_newmis.set (&qfields::noise, qstr::wraith_bounce_wav);
		}
		else if (self->ad_classtype == qk::ad_CT_MONSHAL)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SEGG));
			G->ad_newmis.set (&qfields::noise, qstr::shalrath_bounce_wav);
		}
		// Proper group type
		G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_MINIONEGG);
		// Make sure got right enemy
		I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
		G->ad_newmis.set (&qfields::enemy, Ent (I (OFS_RETURN)));
		// Small egg size
		G->ad_newmis.set (&qfields::ad_bbmins, qk::ad_VEC_HULLE_MIN);
		G->ad_newmis.set (&qfields::ad_bbmaxs, qk::ad_VEC_HULLE_MAX);
		// Current ball size (frame)
		G->ad_newmis.set (&qfields::frame, E (self->ad_attachment)->frame);
		// Eventually hatch
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Hatch_Egg));
		// Short timer
		G->ad_newmis.set (&qfields::nextthink, G->time + qk::ad_LIFE_EGG);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SPID)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SPID));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_ELF)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_ELF));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SWAMP)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SWAMP));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_VORE)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_VORE));
		F (OFS_RETURN) = qbi::rint (4.0f + (qbi::random () * 4.0f));
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_NOUR2)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_NOUR2B));
		G->ad_newmis.set (&qfields::skin, self->skin);
		// Large size
		G->ad_newmis.set (&qfields::frame, 7.0f);
		G->ad_newmis.set (&qfields::noise, qstr::nour_bounce_wav);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_CHTHON2)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_CHTHON1));
		G->ad_newmis.set (&qfields::skin, self->skin);
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		G->ad_newmis.set (&qfields::noise, qstr::chthon_bounce_wav);
		G->ad_newmis.set (&qfields::dmg, self->ad_pos3.z);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SHUB2)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHUB2));
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		G->ad_newmis.set (&qfields::noise, qstr::shub_bounce_wav);
		G->ad_newmis.set (&qfields::dmg, self->ad_pos3.z);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SHELLC)
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SHELLC));
		G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_ShellCasing));
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_model_fade));
		F (OFS_RETURN) = qbi::random ();
		G->ad_newmis.set (&qfields::nextthink, (G->time + F (OFS_RETURN)) + qk::ad_LIFE_SHELLS);
		G->ad_newmis.set (&qfields::ltime, E (G->ad_newmis)->nextthink);
	}
	if ((ad_proj_type == qk::ad_CT_PROJ_SPID) || (ad_proj_type == qk::ad_CT_PROJ_VORE) ||
	    (ad_proj_type == qk::ad_CT_PROJ_SWAMP) || (ad_proj_type == qk::ad_CT_PROJ_ELF) ||
	    (ad_proj_type == qk::ad_CT_PROJ_FLESH))
	{
		G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_Projectile));
		G->ad_newmis.set (&qfields::nextthink, G->time + qk::ad_LIFE_PROJECTILE);
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		G->ad_newmis.set (&qfields::ad_bodyfadeaway, 1.0f);
	}
	// Save for later
	G->ad_newmis.set (&qfields::mangle, ad_dir);
	G->ad_newmis.set (&qfields::velocity, E (G->ad_newmis)->mangle);
	G->ad_newmis.set (&qfields::avelocity, ad_avel);
	bi::vectoangles (E (G->ad_newmis)->velocity);
	QSETV3 (G->ad_newmis, fld::angles, 478668, QV (OFS_RETURN));
	bi::setsize (G->ad_newmis, E (G->ad_newmis)->ad_bbmins, E (G->ad_newmis)->ad_bbmaxs);
	bi::setorigin (G->ad_newmis, ad_org);
	qc::VR_AD_Ordnance (G->ad_newmis);
}

// ad/ad_ai_projectiles.qc:2030
void ad_MonsterGrenadeSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MonsterGrenadeSound);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_gl_loadshort_wav, 0.100000001f + (qbi::random () * 0.5f), qk::ad_ATTN_LOW);
}

// ad/ad_ai_projectiles.qc:2032
float ad_MonsterGrenadeSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MonsterGrenadeSpeed);
	return qk::ad_SPEED_MONGRENADE + (G->ad_skill * qk::ad_SPEED_MONGLSKILL);
}

// ad/ad_ai_projectiles.qc:2036
void ad_MonsterFireGrenade (Ent self, glm::vec3 ad_grenade_org, glm::vec3 ad_grenade_enemyorg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MonsterFireGrenade);
	glm::vec3 ad_dir;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
	if (qc::ad_query_configflag (qk::ad_SVR_ZAWARE) || self->ad_no_zaware)
	{
		bi::makevectors (self->angles);
		ad_dir = qbi::normalize (ad_grenade_enemyorg - ad_grenade_org);
		ad_dir = ad_dir * qk::ad_SPEED_PLAYGRENADE;
		ad_dir.z = qk::ad_ELEV_ZAXIS;
	}
	else
	{
		self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
		self.set (&qfields::ad_attack_elev,
		          qc::ad_SUB_Elevation (self, self->ad_attack_elev, ad_grenade_org, ad_grenade_enemyorg, self->ad_attack_speed));
		glm::vec3 ad_ang = bi::vectoangles (ad_grenade_enemyorg - ad_grenade_org);
		ad_ang.x = 0.0f - self->ad_attack_elev;
		bi::makevectors (ad_ang);
		ad_dir = G->v_forward * self->ad_attack_speed;
	}
	glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Grenade (self, ad_grenade_org, ad_dir, ad_avel, qk::ad_CT_PROJ_GLMON);
}

// ad/ad_ai_projectiles.qc:2069
void ad_Touch_ShellCasing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_ShellCasing);
	// Marked for removal
	if (self->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (qc::ad_check_skycontent (self, self->origin) != 0.0f)
	{
		qc::ad_entity_remove (self, 0.100000001f);
		return;
	}
	// Touching self, do nothing
	if (G->other == self->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	if (qbi::random () < 0.5f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::weapons_shellc_wav, qbi::random () * 0.25f, qk::ad_ATTN_LOW);
	}
}

// ad/ad_ai_projectiles.qc:2082
void ad_Launch_ShellCasing (Ent self, float ad_shell_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_ShellCasing);
	if (self->health < 1.0f)
	{
		return;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_SHOTGCASE) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		bi::makevectors (self->v_angle);
	}
	else
	{
		bi::makevectors (self->angles);
	}
	glm::vec3 ad_org = self->origin + (G->v_up * 10.0f);
	while (frame.turn () && (ad_shell_qty > 0.0f))
	{
		glm::vec3 v0 = (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right) * 75.0f;
		v0 = v0 + (G->v_forward * (qbi::random () * 50.0f));
		glm::vec3 ad_dir = v0 + (G->v_up * (100.0f + (qbi::random () * 100.0f)));
		glm::vec3 ad_avel = qc::ad_vecrand (0.0f, 300.0f, 1.0f);
		qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_SHELLC);
		ad_shell_qty = ad_shell_qty - 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
