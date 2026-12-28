// ad_mon_xmas_raindeer.cpp -- the game code of QuakeC's ad/ad_mon_xmas_raindeer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_misc.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_xmas_raindeer.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_raind_idlefeet1 = 18190;
constexpr int ad_raind_idlefeet2 = 18191;
constexpr int ad_raind_idlefeet3 = 18192;
constexpr int ad_raind_idlefeet4 = 18193;
constexpr int ad_raind_idlefeet5 = 18194;
constexpr int ad_raind_idlefeet6 = 18195;
constexpr int ad_raind_idlefeet7 = 18196;
constexpr int ad_raind_stand1 = 18197;
constexpr int ad_raind_stand2 = 18198;
constexpr int ad_raind_stand3 = 18199;
constexpr int ad_raind_stand4 = 18200;
constexpr int ad_raind_stand5 = 18201;
constexpr int ad_raind_stand6 = 18202;
constexpr int ad_raind_stand7 = 18203;
constexpr int ad_raind_stand8 = 18204;
constexpr int ad_raind_walk1 = 18205;
constexpr int ad_raind_walk2 = 18206;
constexpr int ad_raind_walk3 = 18207;
constexpr int ad_raind_walk4 = 18208;
constexpr int ad_raind_walk5 = 18209;
constexpr int ad_raind_walk6 = 18210;
constexpr int ad_raind_walk7 = 18211;
constexpr int ad_raind_walk8 = 18212;
constexpr int ad_raind_run1 = 18213;
constexpr int ad_raind_run2 = 18214;
constexpr int ad_raind_run3 = 18215;
constexpr int ad_raind_run4 = 18216;
constexpr int ad_raind_run5 = 18217;
constexpr int ad_raind_run6 = 18218;
constexpr int ad_raind_run7 = 18219;
constexpr int ad_raind_run8 = 18220;
constexpr int ad_raind_melee = 18221;
constexpr int ad_raind_ram1 = 18222;
constexpr int ad_raind_ram2 = 18223;
constexpr int ad_raind_ram3 = 18224;
constexpr int ad_raind_ram4 = 18225;
constexpr int ad_raind_attack = 18226;
constexpr int ad_raind_shoot1 = 18227;
constexpr int ad_raind_shoot2 = 18228;
constexpr int ad_raind_shoot3 = 18229;
constexpr int ad_raind_shoot4 = 18230;
constexpr int ad_raind_shoot5 = 18231;
constexpr int ad_raind_shoot6 = 18232;
constexpr int ad_raind_shoot7 = 18233;
constexpr int ad_raind_shoot8 = 18234;
constexpr int ad_raind_pain1 = 18235;
constexpr int ad_raind_pain2 = 18236;
constexpr int ad_raind_pain3 = 18237;
constexpr int ad_raind_pain4 = 18238;
constexpr int ad_raind_pain = 18239;
constexpr int ad_raind_explode = 18240;
constexpr int ad_raind_die = 18241;
constexpr int ad_raind_deadbody = 18242;
constexpr int ad_monster_xmas_raindeer = 18243;
constexpr int ad_RaindeerCheckAttack = 10269;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_xmas_gib_rdleg1_mdl {69732}; // "progs/xmas/gib_rdleg1.mdl"
constexpr game::StrImm progs_xmas_gib_rdrockpack_mdl {69733}; // "progs/xmas/gib_rdrockpack.mdl"
constexpr game::StrImm progs_xmas_h_raindeer_mdl {69731}; // "progs/xmas/h_raindeer.mdl"
constexpr game::StrImm progs_xmas_mon_raindeer_mdl {69730}; // "progs/xmas/mon_raindeer.mdl"
constexpr game::StrImm was_trampled_by_a_raindeer_nl {69737}; // " was trampled by a Raindeer\n"
constexpr game::StrImm xmas_raindeer_attack1_wav {69722}; // "xmas/raindeer/attack1.wav"
constexpr game::StrImm xmas_raindeer_attack2_wav {69723}; // "xmas/raindeer/attack2.wav"
constexpr game::StrImm xmas_raindeer_death_wav {69736}; // "xmas/raindeer/death.wav"
constexpr game::StrImm xmas_raindeer_hit_wav {67648}; // "xmas/raindeer/hit.wav"
constexpr game::StrImm xmas_raindeer_idle_wav {69734}; // "xmas/raindeer/idle.wav"
constexpr game::StrImm xmas_raindeer_sight_wav {69735}; // "xmas/raindeer/sight.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_xmas_raindeer.qc:44
static void ad_raind_stand8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_raind_stand8 = [ $stand4, ad_raind_stand1 ] {
	self.set (&qfields::ad_idlebusy, 0.0f);
	if (qbi::random () < qk::ad_MON_IDLE_ANIMATION)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_raind_idlefeet1));
	}
}

// ad/ad_mon_xmas_raindeer.qc:73
void ad_raind_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_melee);
	if (!E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	qc::ad_ai_charge (game::self (), 10.0f);
	qc::ad_ai_damagebreakable (20.0f);
	// AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEERAINDEER, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (592308, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, 1.0f);
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ad_ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
}

// ad/ad_mon_xmas_raindeer.qc:101
static void ad_raind_ram4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_raind_ram4 = [ $rattack4, ad_raind_run1 ] {
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEERAINDEER, 0.0f) && (E (self->enemy)->health > 0.0f))
	{
		if (self->health > 0.0f)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_raind_ram1));
		}
	}
}

// ad/ad_mon_xmas_raindeer.qc:112
void ad_raind_attack (Ent self, glm::vec3 ad_sideofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_attack);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_RAINDROCK + (G->ad_skill * qk::ad_SPEED_RAINDROCKSKILL));
	if (self->lefty == 0.0f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::xmas_raindeer_attack1_wav, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::xmas_raindeer_attack2_wav, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::lefty, 1.0f - self->lefty);
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_sideofs);
	glm::vec3 ad_vec = G->v_right * (ad_sideofs.x + (qbi::random () * 10.0f));
	glm::vec3 ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_RAINDEER, self->ad_attack_speed);
}

// ad/ad_mon_xmas_raindeer.qc:143
static void ad_raind_shoot4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_raind_shoot4 = [ $rattack4, ad_raind_shoot5 ] {
	if (G->ad_skill < qk::ad_SKILL_HARD)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_raind_run1));
		if (qbi::random () < 0.5f)
		{
			qc::ad_raind_attack (self, glm::vec3 (-2.0f, -12.0f, 12.0f));
			return;
		}
		qc::ad_raind_attack (self, glm::vec3 (-2.0f, 12.0f, 12.0f));
		return;
	}
	qc::ad_raind_attack (self, glm::vec3 (-2.0f, -12.0f, 12.0f));
}

// ad/ad_mon_xmas_raindeer.qc:170
void ad_raind_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->ad_pain_check > 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (game::Fn (fnum::ad_raind_pain1));
			return;
		}
		if (self->ad_pain_check == 2.0f)
		{
			self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
			self.set (&qfields::ad_axhitme, 0.0f);
			game::playFrame (game::Fn (fnum::ad_raind_pain1));
		}
	}
}

// ad/ad_mon_xmas_raindeer.qc:191
void ad_raind_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_explode);
	qc::ad_entity_hide (G->self);
	game::self ().set (&qfields::max_health, qk::ad_MON_GIBFOUNTAIN);
	game::self ().set (&qfields::health, -100.0f);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	if (E (G->self)->ad_death_dmg > 0.0f)
	{
		qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, qk::ad_DAMAGEALL);
	}
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_BIG, E (G->self)->origin, Str (QI (E (G->self)->ad_death_sound.bits ())));
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	qc::ad_ThrowGib (game::self (), 4.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 5.0f, 2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	qc::ad_ThrowGib (game::self (), 11.0f, 2.0f + qbi::rint (qbi::random () * 2.0f));
	game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_METAL);
	qc::ad_ThrowGib (game::self (), 12.0f, qbi::rint (qbi::random () * 2.0f));
}

// ad/ad_mon_xmas_raindeer.qc:224
void ad_raind_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_die);
	qc::ad_monster_death_precheck ();
	F (OFS_PARM2) = E (G->self)->ad_death_sound.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = qk::CHAN_BODY;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (592589, 5, game::entry<qc::sound>);
	qc::ad_raind_explode ();
}

// ad/ad_mon_xmas_raindeer.qc:235
void ad_raind_deadbody ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_raind_deadbody);
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	qc::ad_monster_bbox (game::self ());
	// self.frame = $altar1;
	game::self ().set (&qfields::frame, 23.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_exactskin, 1.0f);
	game::self ().set (&qfields::ad_gib2mdl, E (G->self)->ad_gib1mdl);
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib3mdl, E (G->self)->ad_gib1mdl);
	}
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib4mdl, E (G->self)->ad_gib1mdl);
	}
	qc::ad_misc_deadbody_setup ();
}

// ad/ad_mon_xmas_raindeer.qc:253
void ad_monster_xmas_raindeer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_xmas_raindeer);
	if (qc::ad_monster_checkspawn (game::self ()) == 1.0f)
	{
		return;
	}
	// Brown meat
	game::self ().set (&qfields::mdl, qstr::progs_xmas_mon_raindeer_mdl);
	// Bloody meat
	game::self ().set (&qfields::ad_headmdl, qstr::progs_xmas_h_raindeer_mdl);
	// Bloody stump
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_xmas_gib_rdleg1_mdl);
	// Rocket backpack
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_xmas_gib_rdrockpack_mdl);
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// Snowy Rockets
	bi::precache_model (Str (G->ad_MODEL_PROJ_RAIND));
	// Legs
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// Rocket Packs
	bi::precache_model (E (G->self)->ad_gib2mdl);
	game::self ().set (&qfields::ad_idle_sound, qstr::xmas_raindeer_idle_wav);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	game::self ().set (&qfields::ad_sight_sound, qstr::xmas_raindeer_sight_wav);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	bi::precache_sound (qstr::xmas_raindeer_attack1_wav);
	bi::precache_sound (qstr::xmas_raindeer_attack2_wav);
	game::self ().set (&qfields::ad_pain_sound, qstr::xmas_raindeer_hit_wav);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	game::self ().set (&qfields::ad_death_sound, qstr::xmas_raindeer_death_wav);
	bi::precache_sound (E (G->self)->ad_death_sound);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_RAINDEER_DEAD) != 0.0f)
	{
		qc::ad_raind_deadbody ();
		return;
	}
	// No interaction with world
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 200.0f);
	}
	if (E (G->self)->ad_death_dmg < 1.0f)
	{
		game::self ().set (&qfields::ad_death_dmg, qk::ad_DAMAGE_RAINDEER);
	}
	// Cannot be gibbed by weapons
	game::self ().set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	// no humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, 1.0f);
	// Still in one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// Light pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 30.0f);
	// No long pain animation
	game::self ().set (&qfields::ad_pain_longanim, 0.0f);
	// Small sounding feet
	game::self ().set (&qfields::ad_steptype, qk::ad_FS_TYPESLOW);
	// Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, 1.0f);
	// Not Supported
	game::self ().set (&qfields::ad_poisonous, 0.0f);
	// Antler attack offset
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// Cycle attack sounds
	game::self ().set (&qfields::lefty, 0.0f);
	game::self ().set (&qfields::ad_deathstring, qstr::was_trampled_by_a_raindeer_nl);
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	game::self ().set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_RaindeerCheckAttack));
	game::self ().set (&qfields::ad_th_stand, game::Fn (fnum::ad_raind_stand1));
	game::self ().set (&qfields::ad_th_walk, game::Fn (fnum::ad_raind_walk1));
	game::self ().set (&qfields::ad_th_run, game::Fn (fnum::ad_raind_run1));
	game::self ().set (&qfields::ad_th_melee, game::Fn (fnum::ad_raind_ram1));
	game::self ().set (&qfields::ad_th_missile, game::Fn (fnum::ad_raind_shoot1));
	game::self ().set (&qfields::ad_th_pain, game::Fn (fnum::ad_raind_pain));
	game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_raind_die));
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MONRAINDEER);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_XMAS);
	game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_xmas_raindeer[] = {
	// ad/ad_mon_xmas_raindeer.qc:28
	{fnum::ad_raind_idlefeet1, 4, fnum::ad_raind_idlefeet2, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_stand (); }}, // $idlefeet1
	{fnum::ad_raind_idlefeet2, 5, fnum::ad_raind_idlefeet3, [] (Ent) { qc::ad_ai_stand (); }}, // $idlefeet2
	{fnum::ad_raind_idlefeet3, 6, fnum::ad_raind_idlefeet4, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_stand (); }}, // $idlefeet3
	{fnum::ad_raind_idlefeet4, 7, fnum::ad_raind_idlefeet5, [] (Ent) { qc::ad_ai_stand (); }}, // $idlefeet4
	{fnum::ad_raind_idlefeet5, 8, fnum::ad_raind_idlefeet6, [] (Ent) { qc::ad_ai_stand (); }}, // $idlefeet5
	{fnum::ad_raind_idlefeet6, 9, fnum::ad_raind_idlefeet7, [] (Ent) { qc::ad_ai_stand (); }}, // $idlefeet6
	{fnum::ad_raind_idlefeet7, 10, fnum::ad_raind_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idlefeet7

	// ad/ad_mon_xmas_raindeer.qc:37
	{fnum::ad_raind_stand1, 11, fnum::ad_raind_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_raind_stand2, 11, fnum::ad_raind_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_raind_stand3, 12, fnum::ad_raind_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_raind_stand4, 12, fnum::ad_raind_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_raind_stand5, 13, fnum::ad_raind_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_raind_stand6, 13, fnum::ad_raind_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_raind_stand7, 14, fnum::ad_raind_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_raind_stand8, 14, fnum::ad_raind_stand1, ad_raind_stand8_act}, // $stand4

	// ad/ad_mon_xmas_raindeer.qc:50
	{fnum::ad_raind_walk1, 19, fnum::ad_raind_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (8.0f); }}, // $run5
	{fnum::ad_raind_walk2, 20, fnum::ad_raind_walk3, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $run6
	{fnum::ad_raind_walk3, 21, fnum::ad_raind_walk4, [] (Ent) { qc::ad_ai_walk (10.0f); }}, // $run7
	{fnum::ad_raind_walk4, 22, fnum::ad_raind_walk5, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (5.0f); }}, // $run8
	{fnum::ad_raind_walk5, 15, fnum::ad_raind_walk6, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $run1
	{fnum::ad_raind_walk6, 16, fnum::ad_raind_walk7, [] (Ent) { qc::ad_ai_walk (13.0f); }}, // $run2
	{fnum::ad_raind_walk7, 17, fnum::ad_raind_walk8, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $run3
	{fnum::ad_raind_walk8, 18, fnum::ad_raind_walk1, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (8.0f); }}, // $run4

	// ad/ad_mon_xmas_raindeer.qc:60
	{fnum::ad_raind_run1, 19, fnum::ad_raind_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (15.0f); }}, // $run5
	{fnum::ad_raind_run2, 20, fnum::ad_raind_run3, [] (Ent) { qc::ad_ai_run (10.0f); }}, // $run6
	{fnum::ad_raind_run3, 21, fnum::ad_raind_run4, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run7
	{fnum::ad_raind_run4, 22, fnum::ad_raind_run5, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (10.0f); }}, // $run8
	{fnum::ad_raind_run5, 15, fnum::ad_raind_run6, [] (Ent) { qc::ad_ai_run (15.0f); }}, // $run1
	{fnum::ad_raind_run6, 16, fnum::ad_raind_run7, [] (Ent) { qc::ad_ai_run (25.0f); }}, // $run2
	{fnum::ad_raind_run7, 17, fnum::ad_raind_run8, [] (Ent) { qc::ad_ai_run (10.0f); }}, // $run3
	{fnum::ad_raind_run8, 18, fnum::ad_raind_run1, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (15.0f); }}, // $run4

	// ad/ad_mon_xmas_raindeer.qc:98
	{fnum::ad_raind_ram1, 0, fnum::ad_raind_ram2, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $rattack1
	{fnum::ad_raind_ram2, 1, fnum::ad_raind_ram3, [] (Ent) { qc::ad_raind_melee (); }}, // $rattack2
	{fnum::ad_raind_ram3, 2, fnum::ad_raind_ram4, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $rattack3
	{fnum::ad_raind_ram4, 3, fnum::ad_raind_run1, ad_raind_ram4_act}, // $rattack4

	// ad/ad_mon_xmas_raindeer.qc:140
	{fnum::ad_raind_shoot1, 0, fnum::ad_raind_shoot2, [] (Ent self) { qc::ad_ai_face (self); }}, // $rattack1
	{fnum::ad_raind_shoot2, 1, fnum::ad_raind_shoot3}, // $rattack2
	{fnum::ad_raind_shoot3, 2, fnum::ad_raind_shoot4, [] (Ent self) { qc::ad_ai_face (self); }}, // $rattack3
	{fnum::ad_raind_shoot4, 3, fnum::ad_raind_shoot5, ad_raind_shoot4_act}, // $rattack4
	{fnum::ad_raind_shoot5, 0, fnum::ad_raind_shoot6, [] (Ent self) { qc::ad_ai_face (self); }}, // $rattack1
	{fnum::ad_raind_shoot6, 1, fnum::ad_raind_shoot7}, // $rattack2
	{fnum::ad_raind_shoot7, 2, fnum::ad_raind_shoot8, [] (Ent self) { qc::ad_ai_face (self); }}, // $rattack3
	{fnum::ad_raind_shoot8, 3, fnum::ad_raind_run1, [] (Ent self) { qc::ad_raind_attack (self, glm::vec3 (-2.0f, 12.0f, 12.0f)); }}, // $rattack4

	// ad/ad_mon_xmas_raindeer.qc:163
	{fnum::ad_raind_pain1, 0, fnum::ad_raind_pain2}, // $rattack1
	{fnum::ad_raind_pain2, 1, fnum::ad_raind_pain3, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $rattack2
	{fnum::ad_raind_pain3, 2, fnum::ad_raind_pain4}, // $rattack3
	{fnum::ad_raind_pain4, 3, fnum::ad_raind_run1}, // $rattack4
};
// clang-format on
extern const game::FrameTable ad_mon_xmas_raindeer_frames {frames_ad_mon_xmas_raindeer,
                                                           (int)Q_COUNTOF (frames_ad_mon_xmas_raindeer)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
