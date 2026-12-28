// ad_mon_xmas_snowman.cpp -- the game code of QuakeC's ad/ad_mon_xmas_snowman.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_xmas_snowman.h"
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
constexpr int ad_snowm_stand1 = 18244;
constexpr int ad_snowm_stand2 = 18245;
constexpr int ad_snowm_stand3 = 18246;
constexpr int ad_snowm_stand4 = 18247;
constexpr int ad_snowm_stand5 = 18248;
constexpr int ad_snowm_stand6 = 18249;
constexpr int ad_snowm_stand7 = 18250;
constexpr int ad_snowm_stand8 = 18251;
constexpr int ad_snowm_walk1 = 18252;
constexpr int ad_snowm_walk2 = 18253;
constexpr int ad_snowm_walk3 = 18254;
constexpr int ad_snowm_walk4 = 18255;
constexpr int ad_snowm_walk5 = 18256;
constexpr int ad_snowm_walk6 = 18257;
constexpr int ad_snowm_walk7 = 18258;
constexpr int ad_snowm_walk8 = 18259;
constexpr int ad_snowm_run1 = 18260;
constexpr int ad_snowm_run2 = 18261;
constexpr int ad_snowm_run3 = 18262;
constexpr int ad_snowm_run4 = 18263;
constexpr int ad_snowm_run5 = 18264;
constexpr int ad_snowm_run6 = 18265;
constexpr int ad_snowm_run7 = 18266;
constexpr int ad_snowm_run8 = 18267;
constexpr int ad_SnowmMelee = 18268;
constexpr int ad_snowm_claw1 = 18269;
constexpr int ad_snowm_claw2 = 18270;
constexpr int ad_snowm_claw3 = 18271;
constexpr int ad_snowm_claw4 = 18272;
constexpr int ad_snowm_claw5 = 18273;
constexpr int ad_SnowmFireNails = 18274;
constexpr int ad_snowm_nail1 = 18275;
constexpr int ad_snowm_nail2 = 18276;
constexpr int ad_snowm_nail3 = 18277;
constexpr int ad_snowm_nail4 = 18278;
constexpr int ad_snowm_nail5 = 18279;
constexpr int ad_snowm_pain1 = 18280;
constexpr int ad_snowm_pain2 = 18281;
constexpr int ad_snowm_pain3 = 18282;
constexpr int ad_snowm_pain4 = 18283;
constexpr int ad_snowm_pain = 18284;
constexpr int ad_snowm_explode = 18285;
constexpr int ad_snowm_die = 18286;
constexpr int ad_monster_xmas_snowman = 18287;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_xmas_gib_snowball_mdl {69744}; // "progs/xmas/gib_snowball.mdl"
constexpr game::StrImm progs_xmas_gib_snowclaw_mdl {69742}; // "progs/xmas/gib_snowclaw.mdl"
constexpr game::StrImm progs_xmas_gib_snowgun_mdl {69743}; // "progs/xmas/gib_snowgun.mdl"
constexpr game::StrImm progs_xmas_h_snowman_mdl {69741}; // "progs/xmas/h_snowman.mdl"
constexpr game::StrImm progs_xmas_mon_snowman_mdl {69740}; // "progs/xmas/mon_snowman.mdl"
constexpr game::StrImm was_smashed_on_a_snowman_nl {69752}; // " was smashed on a Snowman\n"
constexpr game::StrImm xmas_snowman_claw_wav {69738}; // "xmas/snowman/claw.wav"
constexpr game::StrImm xmas_snowman_death1_wav {69750}; // "xmas/snowman/death1.wav"
constexpr game::StrImm xmas_snowman_death2_wav {69751}; // "xmas/snowman/death2.wav"
constexpr game::StrImm xmas_snowman_idle_wav {69745}; // "xmas/snowman/idle.wav"
constexpr game::StrImm xmas_snowman_nail_fire_wav {69739}; // "xmas/snowman/nail_fire.wav"
constexpr game::StrImm xmas_snowman_pain1_wav {69748}; // "xmas/snowman/pain1.wav"
constexpr game::StrImm xmas_snowman_pain2_wav {69749}; // "xmas/snowman/pain2.wav"
constexpr game::StrImm xmas_snowman_sight1_wav {69746}; // "xmas/snowman/sight1.wav"
constexpr game::StrImm xmas_snowman_sight2_wav {69747}; // "xmas/snowman/sight2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_xmas_snowman.qc:55
void ad_SnowmMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SnowmMelee);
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
	// ad_ai_damagebreakable(10);       // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESNOWMAN,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESNOWMAN, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (592848, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// sound(self, ad_CHAN_WEAPON, "xmas/snowman/claw.wav", ad_TRUE, ad_TRUE);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::xmas_snowman_claw_wav, 1.0f, 1.0f);
	// ad_ldmg = (random() + random() + random()) * 5;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 5.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_xmas_snowman.qc:83
static void ad_snowm_claw5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_snowm_claw5 = [ $claw5, ad_snowm_run1 ] {
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESNOWMAN,ad_FALSE) && self.enemy.health > 0) {
	t0 = qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEESNOWMAN, 0.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health > 0) self.think = ad_snowm_claw1;
		if (self->health > 0.0f)
		{
			self.set (&qfields::think, G->ad_snowm_claw1);
		}
		// };
	}
}

// ad/ad_mon_xmas_snowman.qc:94
void ad_SnowmFireNails (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SnowmFireNails);
	float ad_loopvar, t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_loopvar = 0;
	ad_loopvar = 0.0f;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// self.ad_attack_speed = ad_SPEED_NAILSNOWMPROJ + (ad_skill * ad_SPEED_NAILSNOWMSKILL);
	const float baseSpeed = qk::ad_SPEED_NAILSNOWMPROJ + (G->ad_skill * qk::ad_SPEED_NAILSNOWMSKILL);
	self.set (&qfields::ad_attack_speed, baseSpeed * projectile::nailScale);
	// sound(self, ad_CHAN_WEAPON, "xmas/snowman/nail_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::xmas_snowman_nail_fire_wav, 1.0f, qk::ATTN_NORM);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// while (ad_loopvar < self.ad_attack_count) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopvar < self->ad_attack_count))
			break;
		// ad_vec = (ad_crandom()*20)*v_right + (ad_crandom()*20)*v_up;
		t0 = qc::ad_crandom () * 20.0f;
		v0 = t0 * G->v_right;
		t0 = qc::ad_crandom () * 20.0f;
		ad_vec = v0 + (t0 * G->v_up);
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
		qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_MONNG, self->ad_attack_speed);
		// ad_loopvar = ad_loopvar + 1;
		ad_loopvar = ad_loopvar + 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_xmas_snowman.qc:139
void ad_snowm_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
			// if (self.ad_pain_check == 1) ad_snowm_pain1 ();
		}
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_snowm_pain1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.6;
			self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_snowm_pain1 ();
			game::playFrame (G->ad_snowm_pain1);
		}
		// };
	}
}

// ad/ad_mon_xmas_snowman.qc:161
void ad_snowm_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_explode);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide (G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, qk::ad_MON_GIBFOUNTAIN);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// if (self.ad_death_dmg > 0)
	if (E (G->self)->ad_death_dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, qk::ad_DAMAGEALL);
	}
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
	                       E (G->self)->origin,
	                       Str (QI (E (G->self)->ad_death_sound.bits ())));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_ThrowGib(25, 1);
	qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	// ad_ThrowGib(11, 1);
	qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
	// ad_ThrowGib(12, 1);
	qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
	// ad_ThrowGib(13, 8 + rint(random()*8));
	t0 = QI (8.0f + qbi::rint (qbi::random () * 8.0f));
	qc::ad_ThrowGib (game::self (), 13.0f, QF (t0));
	// };
}

// ad/ad_mon_xmas_snowman.qc:203
void ad_snowm_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snowm_die);
	bool t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// sound (self, ad_CHAN_BODY, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_BODY, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
		// else sound (self, ad_CHAN_BODY, self.ad_death_sound2, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_BODY, Str (QI (E (G->self)->ad_death_sound2.bits ())), 1.0f, qk::ATTN_NORM);
		// ad_snowm_explode();
	}
	qc::ad_snowm_explode ();
	// };
}

// ad/ad_mon_xmas_snowman.qc:218
void ad_monster_xmas_snowman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_xmas_snowman);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// self.mdl = "progs/xmas/mon_snowman.mdl";  // Top Hat Snow
	self.set (&qfields::mdl, qstr::progs_xmas_mon_snowman_mdl);
	// self.ad_headmdl = "progs/xmas/h_snowman.mdl";  // Top Hat
	self.set (&qfields::ad_headmdl, qstr::progs_xmas_h_snowman_mdl);
	// self.ad_gib1mdl = "progs/xmas/gib_snowclaw.mdl"; // Claw
	self.set (&qfields::ad_gib1mdl, qstr::progs_xmas_gib_snowclaw_mdl);
	// self.ad_gib2mdl = "progs/xmas/gib_snowgun.mdl"; // Nail Gun
	self.set (&qfields::ad_gib2mdl, qstr::progs_xmas_gib_snowgun_mdl);
	// self.ad_gib3mdl = "progs/xmas/gib_snowball.mdl"; // Snowballs
	self.set (&qfields::ad_gib3mdl, qstr::progs_xmas_gib_snowball_mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_WOOD);
	// self.ad_gib2sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib2sound, qk::ad_GIB_IMPACT_METALA);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);    // Top Hat
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);    // Claw
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);    // Gun
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);    // Snow-BALLS!
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (ad_MODEL_PROJ_NGRED);   // Red Nails (easier to see)
	bi::precache_model (Str (G->ad_MODEL_PROJ_NGRED));
	// self.ad_idle_sound = "xmas/snowman/idle.wav"; // Rustling sound
	self.set (&qfields::ad_idle_sound, qstr::xmas_snowman_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_sound = "xmas/snowman/sight1.wav"; // Deep voice
	self.set (&qfields::ad_sight_sound, qstr::xmas_snowman_sight1_wav);
	// self.ad_sight_sound2 = "xmas/snowman/sight2.wav"; // Growling
	self.set (&qfields::ad_sight_sound2, qstr::xmas_snowman_sight2_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound (self.ad_sight_sound2);
	bi::precache_sound (self->ad_sight_sound2);
	// self.ad_sight_count = 2;
	self.set (&qfields::ad_sight_count, 2.0f);
	// precache_sound ("xmas/snowman/claw.wav");
	bi::precache_sound (qstr::xmas_snowman_claw_wav);
	// precache_sound ("xmas/snowman/nail_fire.wav");
	bi::precache_sound (qstr::xmas_snowman_nail_fire_wav);
	// self.ad_pain_sound = "xmas/snowman/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::xmas_snowman_pain1_wav);
	// self.ad_pain_sound2 = "xmas/snowman/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::xmas_snowman_pain2_wav);
	// self.ad_death_sound = "xmas/snowman/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::xmas_snowman_death1_wav);
	// self.ad_death_sound2 = "xmas/snowman/death2.wav";
	self.set (&qfields::ad_death_sound2, qstr::xmas_snowman_death2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
	}
	// if (self.health < 1) self.health = 125;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 125.0f);
	}
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_SNOWMAN;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, qk::ad_DAMAGE_SNOWMAN);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// self.ad_gibbed = ad_FALSE;    // Still in one peice
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Light pain threshold
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small sounding feet
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPESLOW);
	// self.ad_poisonous = ad_FALSE;    // Not Supported
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_meleeoffset = '24 0 20';  // Claw attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// self.ad_attack_offset = '24 0 20';  // Run + Gun vector
	self.set (&qfields::ad_attack_offset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// self.ad_bleedcolour = ad_MON_BCOLOR_SILVER;// Red is odd for snow
	self.set (&qfields::ad_bleedcolour, qk::ad_MON_BCOLOR_SILVER);
	// self.ad_deathstring = " was smashed on a Snowman\n";
	self.set (&qfields::ad_deathstring, qstr::was_smashed_on_a_snowman_nl);
	// if (self.ad_attack_count < 1) self.ad_attack_count = 5;
	if (self->ad_attack_count < 1.0f)
	{
		self.set (&qfields::ad_attack_count, 5.0f);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SnowmanCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_SnowmanCheckAttack);
	// self.ad_th_stand = ad_snowm_stand1;
	self.set (&qfields::ad_th_stand, G->ad_snowm_stand1);
	// self.ad_th_walk = ad_snowm_walk1;
	self.set (&qfields::ad_th_walk, G->ad_snowm_walk1);
	// self.ad_th_run = ad_snowm_run1;
	self.set (&qfields::ad_th_run, G->ad_snowm_run1);
	// self.ad_th_melee = ad_snowm_claw1;
	self.set (&qfields::ad_th_melee, G->ad_snowm_claw1);
	// self.ad_th_missile = ad_snowm_nail1;
	self.set (&qfields::ad_th_missile, G->ad_snowm_nail1);
	// self.ad_th_pain = ad_snowm_pain;
	self.set (&qfields::ad_th_pain, G->ad_snowm_pain);
	// self.ad_th_die = ad_snowm_die;
	self.set (&qfields::ad_th_die, G->ad_snowm_die);
	// self.ad_classtype = ad_CT_MONSNOWMAN;
	self.set (&qfields::ad_classtype, qk::ad_CT_MONSNOWMAN);
	// self.ad_classgroup = ad_CG_XMAS;
	self.set (&qfields::ad_classgroup, qk::ad_CG_XMAS);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_xmas_snowman[] = {
	// ad/ad_mon_xmas_snowman.qc:22
	{fnum::ad_snowm_stand1, 0, fnum::ad_snowm_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_snowm_stand2, 0, fnum::ad_snowm_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_snowm_stand3, 0, fnum::ad_snowm_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_snowm_stand4, 0, fnum::ad_snowm_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_snowm_stand5, 0, fnum::ad_snowm_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_snowm_stand6, 0, fnum::ad_snowm_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_snowm_stand7, 0, fnum::ad_snowm_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_snowm_stand8, 0, fnum::ad_snowm_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1

	// ad/ad_mon_xmas_snowman.qc:32
	{fnum::ad_snowm_walk1, 0, fnum::ad_snowm_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (0.0f); }}, // $stand1
	{fnum::ad_snowm_walk2, 0, fnum::ad_snowm_walk3, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $stand1
	{fnum::ad_snowm_walk3, 0, fnum::ad_snowm_walk4, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $stand1
	{fnum::ad_snowm_walk4, 0, fnum::ad_snowm_walk5, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $stand1
	{fnum::ad_snowm_walk5, 0, fnum::ad_snowm_walk6, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $stand1
	{fnum::ad_snowm_walk6, 0, fnum::ad_snowm_walk7, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $stand1
	{fnum::ad_snowm_walk7, 0, fnum::ad_snowm_walk8, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $stand1
	{fnum::ad_snowm_walk8, 0, fnum::ad_snowm_walk1, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $stand1

	// ad/ad_mon_xmas_snowman.qc:42
	{fnum::ad_snowm_run1, 0, fnum::ad_snowm_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_snowm_run2, 0, fnum::ad_snowm_run3, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_snowm_run3, 0, fnum::ad_snowm_run4, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_snowm_run4, 0, fnum::ad_snowm_run5, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_snowm_run5, 0, fnum::ad_snowm_run6, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_snowm_run6, 0, fnum::ad_snowm_run7, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_snowm_run7, 0, fnum::ad_snowm_run8, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_snowm_run8, 0, fnum::ad_snowm_run1, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand1

	// ad/ad_mon_xmas_snowman.qc:79
	{fnum::ad_snowm_claw1, 1, fnum::ad_snowm_claw2, [] (Ent self) { qc::ad_ai_face (self); }}, // $claw1
	{fnum::ad_snowm_claw2, 2, fnum::ad_snowm_claw3, [] (Ent self) { qc::ad_ai_face (self); }}, // $claw2
	{fnum::ad_snowm_claw3, 3, fnum::ad_snowm_claw4, [] (Ent self) { qc::ad_ai_face (self); qc::ad_SnowmMelee (); }}, // $claw3
	{fnum::ad_snowm_claw4, 4, fnum::ad_snowm_claw5}, // $claw4
	{fnum::ad_snowm_claw5, 5, fnum::ad_snowm_run1, ad_snowm_claw5_act}, // $claw5

	// ad/ad_mon_xmas_snowman.qc:123
	{fnum::ad_snowm_nail1, 6, fnum::ad_snowm_nail2, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack1
	{fnum::ad_snowm_nail2, 7, fnum::ad_snowm_nail3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_snowm_nail3, 8, fnum::ad_snowm_nail4, [] (Ent self) { qc::ad_ai_face (self); qc::ad_SnowmFireNails (self); }}, // $attack3
	{fnum::ad_snowm_nail4, 7, fnum::ad_snowm_nail5}, // $attack2
	{fnum::ad_snowm_nail5, 6, fnum::ad_snowm_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack1

	// ad/ad_mon_xmas_snowman.qc:132
	{fnum::ad_snowm_pain1, 4, fnum::ad_snowm_pain2}, // $claw4
	{fnum::ad_snowm_pain2, 3, fnum::ad_snowm_pain3}, // $claw3
	{fnum::ad_snowm_pain3, 2, fnum::ad_snowm_pain4}, // $claw2
	{fnum::ad_snowm_pain4, 1, fnum::ad_snowm_run1}, // $claw1
};
// clang-format on
extern const game::FrameTable ad_mon_xmas_snowman_frames {frames_ad_mon_xmas_snowman,
                                                          (int)Q_COUNTOF (frames_ad_mon_xmas_snowman)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SnowmMelee ()
{
	float* const qg = qcvm->globals;
	qc::ad_SnowmMelee ();
	QCPP_DONEG ();
}
void ad_SnowmFireNails ()
{
	float* const qg = qcvm->globals;
	qc::ad_SnowmFireNails (game::self ());
	QCPP_DONEG ();
}
void ad_snowm_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_snowm_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_snowm_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_snowm_explode ();
	QCPP_DONEG ();
}
void ad_snowm_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_snowm_die ();
	QCPP_DONEG ();
}
void ad_monster_xmas_snowman ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_xmas_snowman ();
	QCPP_DONEG ();
}
} // namespace qct
