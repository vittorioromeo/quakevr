// ad_mon_xmas_santa.cpp -- the game code of QuakeC's ad/ad_mon_xmas_santa.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_xmas_santa.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_santa_seatA1 = 18288;
constexpr int ad_santa_seatA2 = 18289;
constexpr int ad_santa_seatA3 = 18290;
constexpr int ad_santa_seatA4 = 18291;
constexpr int ad_santa_seatA5 = 18292;
constexpr int ad_santa_seatA6 = 18293;
constexpr int ad_santa_seatA7 = 18294;
constexpr int ad_santa_seatB1 = 18295;
constexpr int ad_santa_seatB2 = 18296;
constexpr int ad_santa_seatB3 = 18297;
constexpr int ad_santa_seatB4 = 18298;
constexpr int ad_santa_seatB5 = 18299;
constexpr int ad_santa_seatB6 = 18300;
constexpr int ad_santa_trigger = 18301;
constexpr int ad_santa_seated = 18302;
constexpr int ad_santa_stand1 = 18303;
constexpr int ad_santa_stand2 = 18304;
constexpr int ad_santa_stand3 = 18305;
constexpr int ad_santa_stand4 = 18306;
constexpr int ad_santa_stand5 = 18307;
constexpr int ad_santa_stand6 = 18308;
constexpr int ad_santa_walk1 = 18309;
constexpr int ad_santa_walk2 = 18310;
constexpr int ad_santa_walk3 = 18311;
constexpr int ad_santa_walk4 = 18312;
constexpr int ad_santa_walk5 = 18313;
constexpr int ad_santa_walk6 = 18314;
constexpr int ad_santa_run1 = 18315;
constexpr int ad_santa_run2 = 18316;
constexpr int ad_santa_run3 = 18317;
constexpr int ad_santa_run4 = 18318;
constexpr int ad_santa_run5 = 18319;
constexpr int ad_santa_run6 = 18320;
constexpr int ad_SantaMelee = 18321;
constexpr int ad_santa_sack1 = 18322;
constexpr int ad_santa_sack2 = 18323;
constexpr int ad_santa_sack3 = 18324;
constexpr int ad_santa_sack4 = 18325;
constexpr int ad_santa_sack5 = 18326;
constexpr int ad_santa_sack6 = 18327;
constexpr int ad_santa_sack7 = 18328;
constexpr int ad_santa_sack8 = 18329;
constexpr int ad_santa_sack9 = 18330;
constexpr int ad_santa_sack10 = 18331;
constexpr int ad_Santa_FireSnow = 18332;
constexpr int ad_santa_snow1 = 18333;
constexpr int ad_santa_snow2 = 18334;
constexpr int ad_santa_snow3 = 18335;
constexpr int ad_santa_snow4 = 18336;
constexpr int ad_santa_snowstart = 18337;
constexpr int ad_santa_painA1 = 18338;
constexpr int ad_santa_painA2 = 18339;
constexpr int ad_santa_painA3 = 18340;
constexpr int ad_santa_painA4 = 18341;
constexpr int ad_santa_painA5 = 18342;
constexpr int ad_santa_painB1 = 18343;
constexpr int ad_santa_painB2 = 18344;
constexpr int ad_santa_painB3 = 18345;
constexpr int ad_santa_painB4 = 18346;
constexpr int ad_santa_painB5 = 18347;
constexpr int ad_santa_pain = 18348;
constexpr int ad_santa_die1 = 18349;
constexpr int ad_santa_die2 = 18350;
constexpr int ad_santa_die3 = 18351;
constexpr int ad_santa_die4 = 18352;
constexpr int ad_santa_die5 = 18353;
constexpr int ad_santa_die6 = 18354;
constexpr int ad_santa_die7 = 18355;
constexpr int ad_santa_die8 = 18356;
constexpr int ad_santa_die9 = 18357;
constexpr int ad_santa_die10 = 18358;
constexpr int ad_santa_dieb1 = 18359;
constexpr int ad_santa_dieb2 = 18360;
constexpr int ad_santa_dieb3 = 18361;
constexpr int ad_santa_dieb4 = 18362;
constexpr int ad_santa_dieb5 = 18363;
constexpr int ad_santa_dieb6 = 18364;
constexpr int ad_santa_dieb7 = 18365;
constexpr int ad_santa_dieb8 = 18366;
constexpr int ad_santa_dieb9 = 18367;
constexpr int ad_santa_die = 18368;
constexpr int ad_monster_xmas_santa = 18369;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_model_fade = 9780;
constexpr int ad_SantaCheckAttack = 10268;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm missing_targetname_name_nl {69772}; // "............ Missing targetname name!\n"
constexpr game::StrImm progs_xmas_gib_santagun_mdl {69757}; // "progs/xmas/gib_santagun.mdl"
constexpr game::StrImm progs_xmas_gib_santasack_mdl {69758}; // "progs/xmas/gib_santasack.mdl"
constexpr game::StrImm progs_xmas_gib_snowball_mdl {69744}; // "progs/xmas/gib_snowball.mdl"
constexpr game::StrImm progs_xmas_h_santa_mdl {58026}; // "progs/xmas/h_santa.mdl"
constexpr game::StrImm progs_xmas_mon_santa_mdl {69756}; // "progs/xmas/mon_santa.mdl"
constexpr game::StrImm was_wrapped_up_by_santa_nl {69771}; // " was wrapped up by Santa\n"
constexpr game::StrImm xmas_santa_death2_wav {69767}; // "xmas/santa/death2.wav"
constexpr game::StrImm xmas_santa_fire_wav {69755}; // "xmas/santa/fire.wav"
constexpr game::StrImm xmas_santa_good_hohoho_wav {69759}; // "xmas/santa/good_hohoho.wav"
constexpr game::StrImm xmas_santa_good_saved_wav {69760}; // "xmas/santa/good_saved.wav"
constexpr game::StrImm xmas_santa_hohoho_wav {69761}; // "xmas/santa/hohoho.wav"
constexpr game::StrImm xmas_santa_laugh1_wav {69762}; // "xmas/santa/laugh1.wav"
constexpr game::StrImm xmas_santa_laugh3_com_wav {69763}; // "xmas/santa/laugh3_com.wav"
constexpr game::StrImm xmas_santa_pain1_wav {69765}; // "xmas/santa/pain1.wav"
constexpr game::StrImm xmas_santa_pain2_wav {69766}; // "xmas/santa/pain2.wav"
constexpr game::StrImm xmas_santa_sack_hit_wav {69753}; // "xmas/santa/sack_hit.wav"
constexpr game::StrImm xmas_santa_sack_swing_wav {69754}; // "xmas/santa/sack_swing.wav"
constexpr game::StrImm xmas_santa_sight_wav {69764}; // "xmas/santa/sight.wav"
constexpr game::StrImm you_have_rescued_santa_nl_from {69773}; // "You have rescued Santa!\nfrom the claws of hell!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_xmas_santa.qc:85
void ad_santa_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_santa_trigger);
	const Ent self = game::self ();
	if (self->waitmin > G->time)
	{
		return;
	}
	self.set (&qfields::waitmin, qk::ad_LARGE_TIMER);
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	qc::sound (G->self, qk::CHAN_WEAPON, self->noise2, 1.0f, qk::ATTN_NORM);
	qc::ad_SUB_UseTargets ();
	self.set (&qfields::think, game::Fn (fnum::ad_model_fade));
	self.set (&qfields::nextthink, (G->time + 2.0f) + qbi::random ());
	self.set (&qfields::ltime, self->nextthink);
}

// ad/ad_mon_xmas_santa.qc:105
void ad_santa_seated (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_santa_seated);
	self.set (&qfields::health, self->max_health);
	self.set (&qfields::use, game::Fn (fnum::ad_santa_trigger));
	if (qbi::random () < 0.5f)
	{
		game::playFrame (game::Fn (fnum::ad_santa_seatA1));
		return;
	}
	game::playFrame (game::Fn (fnum::ad_santa_seatB1));
}

// ad/ad_mon_xmas_santa.qc:141
void ad_SantaMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SantaMelee);
	if (!E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// + ai_face()
	qc::ad_ai_charge (game::self (), 10.0f);
	qc::ad_ai_damagebreakable (50.0f);
	// AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESANTA, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (593407, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::xmas_santa_sack_hit_wav, 1.0f, qk::ATTN_NORM);
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ad_ldmg = (QF (t0) + qbi::random ()) * 20.0f;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	t0 = QI (qc::ad_crandom () * 100.0f);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), QF (t0));
	t0 = QI (qc::ad_crandom () * 100.0f);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), QF (t0));
}

// ad/ad_mon_xmas_santa.qc:172
static void ad_santa_sack4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_santa_sack4 = [ $sack4, ad_santa_sack5 ] {ad_ai_face();
	qc::ad_ai_face (self);
	qc::sound (self, qk::CHAN_WEAPON, qstr::xmas_santa_sack_swing_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_xmas_santa.qc:181
static void ad_santa_sack10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_santa_sack10 = [ $sack10, ad_santa_run1 ] {
	if (qc::ad_ai_checkmelee (self, qk::ad_MONAI_MELEESANTA, 0.0f) && (E (self->enemy)->health > 0.0f))
	{
		if (self->health > 0.0f)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_santa_sack3));
		}
	}
}

// ad/ad_mon_xmas_santa.qc:192
void ad_Santa_FireSnow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Santa_FireSnow);
	[[maybe_unused]] glm::vec3 ad_dir;
	self.set (&qfields::ad_attack_chance, self->ad_attack_chance + 1.0f);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_SANTAPROJ + (G->ad_skill * qk::ad_SPEED_SANTASKILL));
	qc::sound (self, qk::CHAN_WEAPON, qstr::xmas_santa_fire_wav, 1.0f, qk::ATTN_NORM);
	qc::ad_ai_trackenemy (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
	glm::vec3 ad_spot1 = ad_org + (G->v_right * 6.0f);
	glm::vec3 ad_spot2 = qbi::normalize ((self->ad_attack_track + (G->v_right * 6.0f)) - ad_spot1);
	qc::ad_launch_projectile (self, ad_spot1, ad_spot2, qk::ad_CT_PROJ_SANTA, self->ad_attack_speed);
	ad_spot1 = ad_org - (G->v_right * 6.0f);
	ad_spot2 = qbi::normalize ((self->ad_attack_track - (G->v_right * 6.0f)) - ad_spot1);
	qc::ad_launch_projectile (self, ad_spot1, ad_spot2, qk::ad_CT_PROJ_SANTA, self->ad_attack_speed);
}

// ad/ad_mon_xmas_santa.qc:224
static void ad_santa_snow1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_santa_snow1 = [ $attack1, ad_santa_snow2 ] {ad_ai_trackenemy();
	qc::ad_ai_trackenemy (self);
	qc::sound (self, qk::CHAN_WEAPON, qstr::xmas_santa_fire_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_xmas_santa.qc:230
static void ad_santa_snow4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_santa_snow4 = [ $attack4, ad_santa_run1 ] {ad_ai_trackenemy();
	qc::ad_ai_trackenemy (self);
	if (self->ad_attack_chance < qk::ad_MONAI_SANTAMAX)
	{
		if (qc::ad_visxray (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f) != 0.0f)
		{
			self.set (&qfields::ad_attack_timer, G->time + 0.800000012f);
		}
		if (self->ad_attack_timer > G->time)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_santa_snow1));
		}
	}
}

// ad/ad_mon_xmas_santa.qc:243
void ad_santa_snowstart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_santa_snowstart);
	glm::vec3 v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_chance, 0.0f);
	game::playFrame (game::Fn (fnum::ad_santa_snow1), self);
}

// ad/ad_mon_xmas_santa.qc:267
void ad_santa_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_santa_pain);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SANTA_GOOD) != 0.0f)
	{
		return;
	}
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->ad_pain_check > 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
		}
		if ((self->ad_pain_check == 1.0f) || (self->ad_pain_check == 2.0f))
		{
			if (qbi::random () < 0.800000012f)
			{
				game::playFrame (game::Fn (fnum::ad_santa_painA1));
				return;
			}
			game::playFrame (game::Fn (fnum::ad_santa_painB1));
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
	}
}

// ad/ad_mon_xmas_santa.qc:318
void ad_santa_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_santa_die);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SANTA_GOOD) != 0.0f)
	{
		return;
	}
	qc::ad_monster_death_precheck ();
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
		if (qbi::random () > 0.5f)
		{
			game::playFrame (game::Fn (fnum::ad_santa_die1));
			return;
		}
		game::playFrame (game::Fn (fnum::ad_santa_dieb1));
	}
}

// ad/ad_mon_xmas_santa.qc:339
void ad_monster_xmas_santa ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_xmas_santa);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	// Big Sack Man!
	self.set (&qfields::mdl, qstr::progs_xmas_mon_santa_mdl);
	// Pointy Face
	self.set (&qfields::ad_headmdl, qstr::progs_xmas_h_santa_mdl);
	self.set (&qfields::ad_gib1mdl, qstr::progs_xmas_gib_santagun_mdl);
	self.set (&qfields::ad_gib2mdl, qstr::progs_xmas_gib_santasack_mdl);
	// Snowballs
	self.set (&qfields::ad_gib3mdl, qstr::progs_xmas_gib_snowball_mdl);
	self.set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_WOOD);
	self.set (&qfields::ad_gib2sound, qk::ad_GIB_IMPACT_WOOD);
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	bi::precache_model (self->ad_gib1mdl);
	bi::precache_model (self->ad_gib2mdl);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SNOWBALL));
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SANTA_GOOD) != 0.0f)
	{
		self.set (&qfields::ad_idle_sound, qstr::xmas_santa_good_hohoho_wav);
		bi::precache_sound (self->ad_idle_sound);
		self.set (&qfields::ad_sight_sound, qstr::xmas_santa_good_hohoho_wav);
		bi::precache_sound (self->ad_sight_sound);
		self.set (&qfields::noise2, qstr::xmas_santa_good_saved_wav);
		bi::precache_sound (self->noise2);
		// Slow ho-ho-ho
	}
	else
	{
		self.set (&qfields::ad_idle_sound, qstr::xmas_santa_hohoho_wav);
		// long laugh
		self.set (&qfields::ad_idle_sound2, qstr::xmas_santa_laugh1_wav);
		bi::precache_sound (self->ad_idle_sound);
		bi::precache_sound (self->ad_idle_sound2);
		self.set (&qfields::ad_idle_soundcom, qstr::xmas_santa_laugh3_com_wav);
		self.set (&qfields::ad_idle_soundcom2, qstr::xmas_santa_hohoho_wav);
		bi::precache_sound (self->ad_idle_soundcom);
		bi::precache_sound (self->ad_idle_soundcom2);
		self.set (&qfields::ad_sight_sound, qstr::xmas_santa_sight_wav);
		bi::precache_sound (self->ad_sight_sound);
	}
	bi::precache_sound (qstr::xmas_santa_sack_swing_wav);
	bi::precache_sound (qstr::xmas_santa_sack_hit_wav);
	bi::precache_sound (qstr::xmas_santa_fire_wav);
	self.set (&qfields::ad_pain_sound, qstr::xmas_santa_pain1_wav);
	self.set (&qfields::ad_pain_sound2, qstr::xmas_santa_pain2_wav);
	self.set (&qfields::ad_death_sound, qstr::xmas_santa_death2_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound2);
	bi::precache_sound (self->ad_death_sound);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, 1.0f);
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 1200.0f);
	}
	// Difficult to gib
	self.set (&qfields::ad_gibhealth, -60.0f);
	// no humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Still in one peice
	self.set (&qfields::ad_gibbed, 0.0f);
	// Strong pain threshold
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// Stop constant pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// Does not like infighting
	self.set (&qfields::ad_infightextra, 8.0f);
	// No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, 1.0f);
	// Giant boots!
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPEHEAVY);
	// Not Supported
	self.set (&qfields::ad_poisonous, 0.0f);
	// End of gun
	self.set (&qfields::ad_attack_offset, glm::vec3 (28.0f, 22.0f, 26.0f));
	// Not in combat yet
	self.set (&qfields::ad_attack_rage, 1.0f);
	self.set (&qfields::ad_deathstring, qstr::was_wrapped_up_by_santa_nl);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.5f);
	self.set (&qfields::ad_resist_rockets, 0.5f);
	// Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, 1.0f);
	// Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, 1.0f);
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_santa_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_santa_die));
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SANTA_GOOD) != 0.0f)
	{
		if (QCPP_SEQ (self->targetname, qstr::empty))
		{
			bi::dprint (qstr::missing_targetname_name_nl);
			qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
			return;
		}
		self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
		if (QCPP_SEQ (self->message, qstr::empty))
		{
			self.set (&qfields::message, qstr::you_have_rescued_santa_nl_from);
		}
		self.set (&qfields::ad_resist_nails, 1.0f);
		self.set (&qfields::ad_resist_shells, 1.0f);
		self.set (&qfields::ad_resist_cells, 1.0f);
		self.set (&qfields::ad_resist_rockets, 1.0f);
		self.set (&qfields::ad_nomonstercount, 1.0f);
		self.set (&qfields::max_health, qk::ad_MEGADEATH);
		self.set (&qfields::health, qk::ad_MEGADEATH);
		self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
		self.set (&qfields::ad_exactskin, 1.0f);
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_santa_seated));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_santa_seated));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_santa_seated));
		self.set (&qfields::waitmin, 0.0f);
	}
	else
	{
		self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_SantaCheckAttack));
		self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_santa_stand1));
		self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_santa_walk1));
		self.set (&qfields::ad_th_run, game::Fn (fnum::ad_santa_run1));
		self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_santa_sack1));
		self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_santa_snowstart));
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MONSANTA);
	self.set (&qfields::ad_classgroup, qk::ad_CG_XMAS);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_xmas_santa[] = {
	// ad/ad_mon_xmas_santa.qc:67
	{fnum::ad_santa_seatA1, 72, fnum::ad_santa_seatA2}, // $sitA1
	{fnum::ad_santa_seatA2, 73, fnum::ad_santa_seatA3}, // $sitA2
	{fnum::ad_santa_seatA3, 74, fnum::ad_santa_seatA4}, // $sitA3
	{fnum::ad_santa_seatA4, 75, fnum::ad_santa_seatA5}, // $sitA4
	{fnum::ad_santa_seatA5, 76, fnum::ad_santa_seatA6}, // $sitA5
	{fnum::ad_santa_seatA6, 77, fnum::ad_santa_seatA7}, // $sitA6
	{fnum::ad_santa_seatA7, 78, fnum::ad_santa_seatA1, [] (Ent) { QCPP_VM (); QCALLD (E (G->self)->ad_th_stand); }}, // $sitA7

	// ad/ad_mon_xmas_santa.qc:76
	{fnum::ad_santa_seatB1, 79, fnum::ad_santa_seatB2}, // $sitB1
	{fnum::ad_santa_seatB2, 80, fnum::ad_santa_seatB3}, // $sitB2
	{fnum::ad_santa_seatB3, 81, fnum::ad_santa_seatB4}, // $sitB3
	{fnum::ad_santa_seatB4, 82, fnum::ad_santa_seatB5}, // $sitB4
	{fnum::ad_santa_seatB5, 83, fnum::ad_santa_seatB6}, // $sitB5
	{fnum::ad_santa_seatB6, 84, fnum::ad_santa_seatB1, [] (Ent) { QCPP_VM (); QCALLD (E (G->self)->ad_th_stand); }}, // $sitB6

	// ad/ad_mon_xmas_santa.qc:114
	{fnum::ad_santa_stand1, 0, fnum::ad_santa_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_santa_stand2, 1, fnum::ad_santa_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_santa_stand3, 2, fnum::ad_santa_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_santa_stand4, 3, fnum::ad_santa_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_santa_stand5, 4, fnum::ad_santa_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_santa_stand6, 5, fnum::ad_santa_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6

	// ad/ad_mon_xmas_santa.qc:122
	{fnum::ad_santa_walk1, 6, fnum::ad_santa_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (15.0f); }}, // $run1
	{fnum::ad_santa_walk2, 7, fnum::ad_santa_walk3, [] (Ent) { qc::ad_ai_walk (17.0f); }}, // $run2
	{fnum::ad_santa_walk3, 8, fnum::ad_santa_walk4, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (15.0f); }}, // $run3
	{fnum::ad_santa_walk4, 9, fnum::ad_santa_walk5, [] (Ent) { qc::ad_ai_walk (15.0f); }}, // $run4
	{fnum::ad_santa_walk5, 10, fnum::ad_santa_walk6, [] (Ent) { qc::ad_ai_walk (17.0f); }}, // $run5
	{fnum::ad_santa_walk6, 11, fnum::ad_santa_walk1, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (15.0f); }}, // $run6

	// ad/ad_mon_xmas_santa.qc:130
	{fnum::ad_santa_run1, 6, fnum::ad_santa_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (20.0f); }}, // $run1
	{fnum::ad_santa_run2, 7, fnum::ad_santa_run3, [] (Ent) { qc::ad_ai_run (24.0f); }}, // $run2
	{fnum::ad_santa_run3, 8, fnum::ad_santa_run4, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (20.0f); }}, // $run3
	{fnum::ad_santa_run4, 9, fnum::ad_santa_run5, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run4
	{fnum::ad_santa_run5, 10, fnum::ad_santa_run6, [] (Ent) { qc::ad_ai_run (24.0f); }}, // $run5
	{fnum::ad_santa_run6, 11, fnum::ad_santa_run1, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (20.0f); }}, // $run6

	// ad/ad_mon_xmas_santa.qc:169
	{fnum::ad_santa_sack1, 32, fnum::ad_santa_sack2, [] (Ent self) { qc::ad_ai_face (self); }}, // $sack1
	{fnum::ad_santa_sack2, 33, fnum::ad_santa_sack3}, // $sack2
	{fnum::ad_santa_sack3, 34, fnum::ad_santa_sack4, [] (Ent self) { qc::ad_ai_face (self); }}, // $sack3
	{fnum::ad_santa_sack4, 35, fnum::ad_santa_sack5, ad_santa_sack4_act}, // $sack4
	{fnum::ad_santa_sack5, 36, fnum::ad_santa_sack6, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $sack5
	{fnum::ad_santa_sack6, 37, fnum::ad_santa_sack7, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $sack6
	{fnum::ad_santa_sack7, 38, fnum::ad_santa_sack8, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $sack7
	{fnum::ad_santa_sack8, 39, fnum::ad_santa_sack9, [] (Ent) { qc::ad_SantaMelee (); }}, // $sack8
	{fnum::ad_santa_sack9, 40, fnum::ad_santa_sack10}, // $sack9
	{fnum::ad_santa_sack10, 41, fnum::ad_santa_run1, ad_santa_sack10_act}, // $sack10

	// ad/ad_mon_xmas_santa.qc:224
	{fnum::ad_santa_snow1, 28, fnum::ad_santa_snow2, ad_santa_snow1_act}, // $attack1
	{fnum::ad_santa_snow2, 29, fnum::ad_santa_snow3, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $attack2
	{fnum::ad_santa_snow3, 30, fnum::ad_santa_snow4, [] (Ent self) { qc::ad_Santa_FireSnow (self); }}, // $attack3
	{fnum::ad_santa_snow4, 31, fnum::ad_santa_run1, ad_santa_snow4_act}, // $attack4

	// ad/ad_mon_xmas_santa.qc:252
	{fnum::ad_santa_painA1, 42, fnum::ad_santa_painA2}, // $painA1
	{fnum::ad_santa_painA2, 43, fnum::ad_santa_painA3}, // $painA2
	{fnum::ad_santa_painA3, 44, fnum::ad_santa_painA4}, // $painA3
	{fnum::ad_santa_painA4, 45, fnum::ad_santa_painA5}, // $painA4
	{fnum::ad_santa_painA5, 46, fnum::ad_santa_run1}, // $painA5

	// ad/ad_mon_xmas_santa.qc:259
	{fnum::ad_santa_painB1, 47, fnum::ad_santa_painB2}, // $painB1
	{fnum::ad_santa_painB2, 48, fnum::ad_santa_painB3}, // $painB2
	{fnum::ad_santa_painB3, 49, fnum::ad_santa_painB4}, // $painB3
	{fnum::ad_santa_painB4, 50, fnum::ad_santa_painB5}, // $painB4
	{fnum::ad_santa_painB5, 51, fnum::ad_santa_run1}, // $painB5

	// ad/ad_mon_xmas_santa.qc:292
	{fnum::ad_santa_die1, 52, fnum::ad_santa_die2}, // $death1
	{fnum::ad_santa_die2, 53, fnum::ad_santa_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_santa_die3, 54, fnum::ad_santa_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_santa_die4, 55, fnum::ad_santa_die5}, // $death4
	{fnum::ad_santa_die5, 56, fnum::ad_santa_die6}, // $death5
	{fnum::ad_santa_die6, 57, fnum::ad_santa_die7}, // $death6
	{fnum::ad_santa_die7, 58, fnum::ad_santa_die8}, // $death7
	{fnum::ad_santa_die8, 59, fnum::ad_santa_die9}, // $death8
	{fnum::ad_santa_die9, 60, fnum::ad_santa_die10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death9
	{fnum::ad_santa_die10, 61, fnum::ad_santa_die10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death10

	// ad/ad_mon_xmas_santa.qc:305
	{fnum::ad_santa_dieb1, 62, fnum::ad_santa_dieb2}, // $bdeath1
	{fnum::ad_santa_dieb2, 63, fnum::ad_santa_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $bdeath2
	{fnum::ad_santa_dieb3, 64, fnum::ad_santa_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $bdeath3
	{fnum::ad_santa_dieb4, 65, fnum::ad_santa_dieb5}, // $bdeath4
	{fnum::ad_santa_dieb5, 66, fnum::ad_santa_dieb6}, // $bdeath5
	{fnum::ad_santa_dieb6, 67, fnum::ad_santa_dieb7}, // $bdeath6
	{fnum::ad_santa_dieb7, 68, fnum::ad_santa_dieb8}, // $bdeath7
	{fnum::ad_santa_dieb8, 69, fnum::ad_santa_dieb9, [] (Ent self) { qc::ad_ai_back (self, 4.0f); qc::ad_monster_death_postcheck (self); }}, // $bdeath8
	{fnum::ad_santa_dieb9, 70, fnum::ad_santa_dieb9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $bdeath9
};
// clang-format on
extern const game::FrameTable ad_mon_xmas_santa_frames {frames_ad_mon_xmas_santa, (int)Q_COUNTOF (frames_ad_mon_xmas_santa)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
