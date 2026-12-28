// ad_mon_tarbaby.cpp -- the game code of QuakeC's ad/ad_mon_tarbaby.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_tarbaby.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int origin_z = 12;
constexpr int velocity_z = 18;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_tbaby_standframe = 12712;
constexpr int ad_tbaby_stand1 = 12713;
constexpr int ad_tbaby_hang1 = 12714;
constexpr int ad_tbaby_walkframe = 12715;
constexpr int ad_tbaby_walk1 = 12716;
constexpr int ad_tbaby_runframe = 12717;
constexpr int ad_tbaby_run1 = 12718;
constexpr int ad_Tar_JumpTouch = 12719;
constexpr int ad_tbaby_fly1 = 12720;
constexpr int ad_tbaby_fly2 = 12721;
constexpr int ad_tbaby_fly3 = 12722;
constexpr int ad_tbaby_fly4 = 12723;
constexpr int ad_tbaby_jump1 = 12724;
constexpr int ad_tbaby_jump2 = 12725;
constexpr int ad_tbaby_jump3 = 12726;
constexpr int ad_tbaby_jump4 = 12727;
constexpr int ad_tbaby_jump5 = 12728;
constexpr int ad_tbaby_jump6 = 12729;
constexpr int ad_tbaby_pain = 12730;
constexpr int ad_tbaby_finished = 12731;
constexpr int ad_tbaby_explode = 12732;
constexpr int ad_tbaby_die1 = 12733;
constexpr int ad_tbaby_finaldeath = 12734;
constexpr int ad_tbaby_die = 12735;
constexpr int ad_monster_tarbaby = 12736;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SpawnCheckAttack = 10305;
constexpr int ad_monster_start = 10490;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blob_death1_wav {62050}; // "blob/death1.wav"
constexpr game::StrImm blob_hit1_wav {62045}; // "blob/hit1.wav"
constexpr game::StrImm blob_land1_wav {62046}; // "blob/land1.wav"
constexpr game::StrImm blob_sight1_wav {53641}; // "blob/sight1.wav"
constexpr game::StrImm progs_mon_tarbaby_mdl {68851}; // "progs/mon_tarbaby.mdl"
constexpr game::StrImm was_slimed_by_a_spawn_nl {56665}; // " was slimed by a Spawn\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_tarbaby.qc:30
void ad_tbaby_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_standframe);
	if (E (G->self)->deadflag > qk::DEAD_NO)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	if ((E (G->self)->ad_walkframe == 4.0f) || (E (G->self)->ad_walkframe == 7.0f))
	{
		game::self ().set (&qfields::nextthink, 0.100000001f + (qbi::random () * 0.300000012f));
	}
	else
	{
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_tbaby_standframe));
	// if (self.ad_walkframe < 5) self.frame = $walk1 + self.ad_walkframe;
	if (E (G->self)->ad_walkframe < 5.0f)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
		// else self.frame = $walk1 + (7-self.ad_walkframe);
	}
	else
	{
		game::self ().set (&qfields::frame, 7.0f - E (G->self)->ad_walkframe);
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe >= 8.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_tarbaby.qc:50
void ad_tbaby_stand1 ()
{
	const FnFrame frame (fnum::ad_tbaby_stand1);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_tbaby_standframe ();
}

// ad/ad_mon_tarbaby.qc:58
void ad_tbaby_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_walkframe);
	if (E (G->self)->deadflag > qk::DEAD_NO)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_tbaby_walkframe));
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.frame = $walk1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe < 11.0f)
	{
		qc::ad_ai_turn ();
	}
	else
	{
		qc::ad_ai_walk (2.0f);
	}
	if (E (G->self)->ad_walkframe >= 25.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
}

// ad/ad_mon_tarbaby.qc:77
void ad_tbaby_walk1 ()
{
	const FnFrame frame (fnum::ad_tbaby_walk1);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_tbaby_walkframe ();
}

// ad/ad_mon_tarbaby.qc:83
void ad_tbaby_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_runframe);
	if (E (G->self)->deadflag > qk::DEAD_NO)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_tbaby_runframe));
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 25.0f + E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe < 11.0f)
	{
		qc::ad_ai_face (game::self ());
	}
	else
	{
		qc::ad_ai_run (2.0f);
	}
	if (E (G->self)->ad_walkframe >= 25.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
}

// ad/ad_mon_tarbaby.qc:100
void ad_tbaby_run1 ()
{
	const FnFrame frame (fnum::ad_tbaby_run1);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_tbaby_runframe ();
}

// ad/ad_mon_tarbaby.qc:106
void ad_Tar_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Tar_JumpTouch);
	if (E (G->self)->deadflag > qk::DEAD_NO)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	// Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	float t0 = E (G->other)->takedamage;
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SNE (E (G->other)->classname, E (G->self)->classname);
	}
	if (t0 && t1)
	{
		if (qbi::vlen (E (G->self)->velocity) > 400.0f)
		{
			float ad_ldmg = 10.0f + (10.0f * qbi::random ());
			if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) && E (G->self)->ad_poisonous)
			{
				if (E (G->other)->ad_poisoned != 0.0f)
				{
					qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg * 0.25f, qk::ad_DAMARMOR);
				}
				else
				{
					qc::ad_PoisonDeBuff (G->other);
				}
			}
			else
			{
				qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
			}
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::blob_hit1_wav, 1.0f, qk::ATTN_NORM);
		}
	}
	else
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::blob_land1_wav, 1.0f, qk::ATTN_NORM);
		// QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (!QI (bi::checkbottom (G->self)))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
			game::self ().set (&qfields::think, E (G->self)->ad_th_run);
			game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// not on ground yet
		return;
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_TARBYLESSJUMP) != 0.0f)
	{
		if (qbi::random () > (G->ad_skill / 5.0f))
		{
			game::self ().set (&qfields::think, E (G->self)->ad_th_run);
		}
		else
		{
			game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
		}
	}
	else
	{
		game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_tarbaby.qc:158
static void ad_tbaby_fly4_act (Ent)
{
	QCPP_VM ();
	// void() ad_tbaby_fly4 =[$fly4, ad_tbaby_fly1] {
	game::self ().set (&qfields::cnt, E (G->self)->cnt + 1.0f);
	if (E (G->self)->cnt == 4.0f)
	{
		QCALLD (E (G->self)->ad_th_jumpexit);
	}
}

// ad/ad_mon_tarbaby.qc:168
static void ad_tbaby_jump5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_tbaby_jump5 =[$jump5, ad_tbaby_jump6]
	self.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	self.set (&qfields::touch, game::Fn (fnum::ad_Tar_JumpTouch));
	bi::makevectors (self->angles);
	QSETF (self, fld::origin_z, 547797, self->origin.z + 1.0f);
	self.set (&qfields::velocity, (G->v_forward * 600.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
	QSETF (self, fld::velocity_z, 547807, self->velocity.z + (qbi::random () * 150.0f));
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::cnt, 0.0f);
}

// ad/ad_mon_tarbaby.qc:185
void ad_tbaby_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_pain);
	if (E (G->self)->deadflag > qk::DEAD_NO)
	{
		qc::ad_tbaby_finaldeath ();
		return;
	}
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_mon_tarbaby.qc:200
void ad_tbaby_finished (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_finished);
	if (self->healamount > 0.0f)
	{
		qc::ad_DropHealthpack (self);
	}
	qc::ad_entity_hide (self);
}

// ad/ad_mon_tarbaby.qc:210
void ad_tbaby_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_explode);
	game::self ().set (&qfields::deadflag, qk::ad_DEAD_FINISHED);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, qk::ad_DAMAGEALL);
	qc::sound (G->self, qk::CHAN_BODY, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// Hard coded explosion
	qc::WriteByte (to::everyoneLossy (), TE_TAREXPLOSION);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	if (!QI (G->ad_ext_dppart))
	{
		qc::ad_SpawnExplosion (qk::ad_EXPLODE_SMALL, E (G->self)->origin, game::Str (G->ad_SOUND_REXP3));
	}
	else
	{
		qc::sound (G->self, qk::CHAN_WEAPON, game::Str (G->ad_SOUND_REXP3), 1.0f, qk::ATTN_NORM);
	}
	qc::ad_tbaby_finished (game::self ());
}

// ad/ad_mon_tarbaby.qc:236
void ad_tbaby_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_die1);
	self.set (&qfields::deadflag, qk::ad_DEAD_EXPLODE);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// self.frame = $exp;
	self.set (&qfields::frame, 60.0f);
	self.set (&qfields::think, game::Fn (fnum::ad_tbaby_explode));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_tarbaby.qc:250
void ad_tbaby_finaldeath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_finaldeath);
	if (E (G->self)->deadflag == qk::DEAD_DEAD)
	{
		qc::ad_tbaby_die1 (game::self ());
		return;
	}
	if (E (G->self)->deadflag == qk::ad_DEAD_EXPLODE)
	{
		qc::ad_tbaby_explode ();
		return;
	}
	qc::ad_tbaby_finished (game::self ());
}

// ad/ad_mon_tarbaby.qc:262
void ad_tbaby_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_tbaby_die);
	qc::ad_monster_death_precheck ();
	qc::ad_tbaby_finaldeath ();
}

// ad/ad_mon_tarbaby.qc:273
void ad_monster_tarbaby ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_tarbaby);
	if (qc::ad_monster_checkrandomizer () == 1.0f)
	{
		return;
	}
	if (qc::ad_monster_checkspawn (game::self ()) == 1.0f)
	{
		return;
	}
	game::self ().set (&qfields::mdl, qstr::progs_mon_tarbaby_mdl);
	game::self ().set (&qfields::ad_headmdl, G->ad_string_null);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_idle_sound, qstr::blob_sight1_wav);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	game::self ().set (&qfields::ad_sight_sound, E (G->self)->ad_idle_sound);
	game::self ().set (&qfields::ad_pain_sound, E (G->self)->ad_idle_sound);
	game::self ().set (&qfields::ad_death_sound, qstr::blob_death1_wav);
	bi::precache_sound (E (G->self)->ad_death_sound);
	bi::precache_sound (qstr::blob_hit1_wav);
	bi::precache_sound (qstr::blob_land1_wav);
	if (E (G->self)->healamount > 0.0f)
	{
		qc::ad_CacheHealthpacks ();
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
		game::self ().set (&qfields::health, qk::ad_HP_MONTARBABY);
	}
	// Cannot be gibbed by weapons
	game::self ().set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	game::self ().set (&qfields::ad_deathstring, qstr::was_slimed_by_a_spawn_nl);
	if (E (G->self)->ad_death_dmg < 1.0f)
	{
		game::self ().set (&qfields::ad_death_dmg, qk::ad_DAMAGE_TARBABY);
	}
	if (E (G->self)->ad_poisonous < 1.0f)
	{
		game::self ().set (&qfields::ad_poisonous, 0.0f);
	}
	else
	{
		game::self ().set (&qfields::ad_poisonous, 1.0f);
		game::self ().set (&qfields::ad_exactskin, 2.0f);
	}
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	game::self ().set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_SpawnCheckAttack));
	game::self ().set (&qfields::ad_th_stand, game::Fn (fnum::ad_tbaby_stand1));
	game::self ().set (&qfields::ad_th_walk, game::Fn (fnum::ad_tbaby_walk1));
	game::self ().set (&qfields::ad_th_run, game::Fn (fnum::ad_tbaby_run1));
	game::self ().set (&qfields::ad_th_jump, game::Fn (fnum::ad_tbaby_jump1));
	game::self ().set (&qfields::ad_th_jumpexit, game::Fn (fnum::ad_tbaby_jump5));
	game::self ().set (&qfields::ad_th_melee, game::Fn (fnum::ad_tbaby_jump1));
	game::self ().set (&qfields::ad_th_pain, game::Fn (fnum::ad_tbaby_pain));
	game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_tbaby_die));
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MONSPAWN);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_SPAWN);
	game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	if (E (G->self)->ad_randomized > 0.0f)
	{
		game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.200000003f));
		game::self ().set (&qfields::think, game::Fn (fnum::ad_monster_start));
		return;
	}
	qc::ad_monster_start ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_tarbaby[] = {
	// ad/ad_mon_tarbaby.qc:52
	{fnum::ad_tbaby_hang1, 0, fnum::ad_tbaby_hang1, [] (Ent) { qc::ad_ai_stand (); }}, // $walk1

	// ad/ad_mon_tarbaby.qc:155
	{fnum::ad_tbaby_fly1, 56, fnum::ad_tbaby_fly2}, // $fly1
	{fnum::ad_tbaby_fly2, 57, fnum::ad_tbaby_fly3}, // $fly2
	{fnum::ad_tbaby_fly3, 58, fnum::ad_tbaby_fly4}, // $fly3
	{fnum::ad_tbaby_fly4, 59, fnum::ad_tbaby_fly1, ad_tbaby_fly4_act}, // $fly4

	// ad/ad_mon_tarbaby.qc:164
	{fnum::ad_tbaby_jump1, 50, fnum::ad_tbaby_jump2, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump1
	{fnum::ad_tbaby_jump2, 51, fnum::ad_tbaby_jump3, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump2
	{fnum::ad_tbaby_jump3, 52, fnum::ad_tbaby_jump4, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump3
	{fnum::ad_tbaby_jump4, 53, fnum::ad_tbaby_jump5, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump4
	{fnum::ad_tbaby_jump5, 54, fnum::ad_tbaby_jump6, ad_tbaby_jump5_act}, // $jump5
	{fnum::ad_tbaby_jump6, 55, fnum::ad_tbaby_fly1}, // $jump6
};
// clang-format on
extern const game::FrameTable ad_mon_tarbaby_frames {frames_ad_mon_tarbaby, (int)Q_COUNTOF (frames_ad_mon_tarbaby)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
