// orig_mon_tarbaby.cpp -- the game code of QuakeC's orig_mon_tarbaby.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_tarbaby.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int origin_z = 12;
constexpr int velocity_z = 18;
constexpr int ideal_yaw = 85;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int tbaby_stand1 = 6113;
constexpr int tbaby_hang1 = 6114;
constexpr int tbaby_walk1 = 6115;
constexpr int tbaby_walk2 = 6116;
constexpr int tbaby_walk3 = 6117;
constexpr int tbaby_walk4 = 6118;
constexpr int tbaby_walk5 = 6119;
constexpr int tbaby_walk6 = 6120;
constexpr int tbaby_walk7 = 6121;
constexpr int tbaby_walk8 = 6122;
constexpr int tbaby_walk9 = 6123;
constexpr int tbaby_walk10 = 6124;
constexpr int tbaby_walk11 = 6125;
constexpr int tbaby_walk12 = 6126;
constexpr int tbaby_walk13 = 6127;
constexpr int tbaby_walk14 = 6128;
constexpr int tbaby_walk15 = 6129;
constexpr int tbaby_walk16 = 6130;
constexpr int tbaby_walk17 = 6131;
constexpr int tbaby_walk18 = 6132;
constexpr int tbaby_walk19 = 6133;
constexpr int tbaby_walk20 = 6134;
constexpr int tbaby_walk21 = 6135;
constexpr int tbaby_walk22 = 6136;
constexpr int tbaby_walk23 = 6137;
constexpr int tbaby_walk24 = 6138;
constexpr int tbaby_walk25 = 6139;
constexpr int tbaby_run1 = 6140;
constexpr int tbaby_run2 = 6141;
constexpr int tbaby_run3 = 6142;
constexpr int tbaby_run4 = 6143;
constexpr int tbaby_run5 = 6144;
constexpr int tbaby_run6 = 6145;
constexpr int tbaby_run7 = 6146;
constexpr int tbaby_run8 = 6147;
constexpr int tbaby_run9 = 6148;
constexpr int tbaby_run10 = 6149;
constexpr int tbaby_run11 = 6150;
constexpr int tbaby_run12 = 6151;
constexpr int tbaby_run13 = 6152;
constexpr int tbaby_run14 = 6153;
constexpr int tbaby_run15 = 6154;
constexpr int tbaby_run16 = 6155;
constexpr int tbaby_run17 = 6156;
constexpr int tbaby_run18 = 6157;
constexpr int tbaby_run19 = 6158;
constexpr int tbaby_run20 = 6159;
constexpr int tbaby_run21 = 6160;
constexpr int tbaby_run22 = 6161;
constexpr int tbaby_run23 = 6162;
constexpr int tbaby_run24 = 6163;
constexpr int tbaby_run25 = 6164;
constexpr int Tar_JumpTouch = 6165;
constexpr int tbaby_fly1 = 6166;
constexpr int tbaby_fly2 = 6167;
constexpr int tbaby_fly3 = 6168;
constexpr int tbaby_fly4 = 6169;
constexpr int tbaby_jump1 = 6170;
constexpr int tbaby_jump2 = 6171;
constexpr int tbaby_jump3 = 6172;
constexpr int tbaby_jump4 = 6173;
constexpr int tbaby_jump5 = 6174;
constexpr int tbaby_jump6 = 6175;
constexpr int tbaby_die1 = 6176;
constexpr int tbaby_die2 = 6177;
constexpr int tbaby_checknew = 6178;
constexpr int tbaby_mitosis = 6179;
constexpr int monster_tarbaby = 6180;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int monster_use = 2451;
constexpr int tarbaby_start = 8399;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blob_death1_wav {62050}; // "blob/death1.wav"
constexpr game::StrImm blob_hit1_wav {62045}; // "blob/hit1.wav"
constexpr game::StrImm blob_land1_wav {62046}; // "blob/land1.wav"
constexpr game::StrImm blob_mytosis_wav {62051}; // "blob/mytosis.wav"
constexpr game::StrImm blob_sight1_wav {53641}; // "blob/sight1.wav"
constexpr game::StrImm progs_tarbaby_mdl {56450}; // "progs/tarbaby.mdl"
constexpr game::StrImm sound_blob_mytosis_wav {62052}; // "sound/blob/mytosis.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// orig_mon_tarbaby.qc:92
void Tar_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Tar_JumpTouch);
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
			float ldmg = 10.0f + (10.0f * qbi::random ());
			// QVR: (printed: vr_enemy_melee_arc_debug)
			qc::VR_MeleeBlow_Leap (game::self ());
			qc::T_Damage (G->other, G->self, G->self, ldmg);
			if (qc::VR_Leap_BlowEnded (game::self ()) != 0.0f)
			{
				// a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				return;
			}
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::blob_hit1_wav, 1.0f, qk::ATTN_NORM);
		}
	}
	else
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::blob_land1_wav, 1.0f, qk::ATTN_NORM);
	}
	if (!QI (bi::checkbottom (G->self)))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
			game::self ().set (&qfields::think, game::Fn (fnum::tbaby_run1));
			game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// not on ground yet
		return;
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
	game::self ().set (&qfields::think, game::Fn (fnum::tbaby_jump1));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// orig_mon_tarbaby.qc:139
static void tbaby_fly4_act (Ent self)
{
	QCPP_VM ();
	// void()    tbaby_fly4        =[    $fly4,    tbaby_fly1    ] {
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (self->cnt == 4.0f)
	{
		game::playFrame (game::Fn (fnum::tbaby_jump5), self);
	}
}

// orig_mon_tarbaby.qc:152
static void tbaby_jump5_act (Ent self)
{
	QCPP_VM ();
	// void()    tbaby_jump5        =[    $jump5,    tbaby_jump6        ]
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TBABY_LIVID))
	{
		// Reset
		self.set (&qfields::th_missile, game::Fn (fnum::tbaby_jump1));
		self.set (&qfields::spawnflags, self->spawnflags - qk::SPAWNFLAG_TBABY_LIVID);
	}
	self.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	self.set (&qfields::touch, game::Fn (fnum::Tar_JumpTouch));
	bi::makevectors (self->angles);
	QSETF (self, fld::origin_z, 363628, self->origin.z + 1.0f);
	// Makes it start off by jumping really high the first time
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TBABY_HIPHOP))
	{
		self.set (&qfields::velocity, (G->v_forward * 150.0f) + glm::vec3 (0.0f, 0.0f, 700.0f));
		self.set (&qfields::spawnflags, self->spawnflags - qk::SPAWNFLAG_TBABY_HIPHOP);
	}
	else
	{
		glm::vec3 power = glm::vec3 (0.0f, 0.0f, 0.0f);
		power.z = self->distance;
		self.set (&qfields::velocity, (G->v_forward * 600.0f) + power);
		QSETF (self, fld::velocity_z, 363656, self->velocity.z + (qbi::random () * 150.0f));
		self.set (&qfields::distance, 200.0f);
	}
	QSETF (self, fld::velocity_z, 363664, self->velocity.z + (qbi::random () * 150.0f));
	if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
	}
	self.set (&qfields::cnt, 0.0f);
}

// orig_mon_tarbaby.qc:192
static void tbaby_die2_act (Ent)
{
	QCPP_VM ();
	// void()    tbaby_die2    =[    $exp,        tbaby_run1    ]
	qc::T_RadiusDamage (G->self, G->self, 120.0f, G->world);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::blob_death1_wav, 1.0f, qk::ATTN_NORM);
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TAREXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// QVR: Dawn of the Machine's slime throws its next generation (vr_mg3_slime.qc)
	qc::MG3_Slime_Split (game::self ());
	qc::BecomeExplosion (game::self ());
}

// orig_mon_tarbaby.qc:211
void tbaby_checknew ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_checknew);
	if (!QI (bi::walkmove (0.0f, 0.0f)))
	{
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::enemy, E (G->self)->enemy);
	game::self ().set (&qfields::th_stand, G->tbaby_stand1);
	game::self ().set (&qfields::th_walk, game::Fn (fnum::tbaby_walk1));
	game::self ().set (&qfields::th_run, game::Fn (fnum::tbaby_run1));
	game::self ().set (&qfields::th_missile, game::Fn (fnum::tbaby_jump1));
	game::self ().set (&qfields::th_melee, game::Fn (fnum::tbaby_jump1));
	game::self ().set (&qfields::th_die, game::Fn (fnum::tbaby_die1));
	// raise off floor a bit
	QSETF (G->self, fld::origin_z, 363739, E (G->self)->origin.z + 1.0f);
	bi::droptofloor ();
	if (!QI (bi::walkmove (0.0f, 0.0f)))
	{
		Ent (E (G->self)->owner).set (&qfields::th_pain, game::Fn (fnum::tbaby_mitosis));
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	QSETF (G->self, fld::ideal_yaw, 363757, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	if (!QI (E (G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	game::self ().set (&qfields::use, game::Fn (fnum::monster_use));
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_MONSTER));
	game::self ().set (&qfields::pausetime, 100000000.0f);
	QCALLD (E (G->self)->th_stand);
	game::self ().set (&qfields::nextthink, E (G->self)->nextthink + (qbi::random () * 0.5f));
	G->total_monsters = G->total_monsters + 1.0f;
	qc::WriteByte (to::everyoneLossy (), qk::SVC_UPDATESTAT);
	qc::WriteByte (to::everyoneLossy (), qk::STAT_TOTALMONSTERS);
	qc::WriteLong (to::everyoneLossy (), G->total_monsters);
}

// orig_mon_tarbaby.qc:254
void tbaby_mitosis (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::tbaby_mitosis);
	if (qbi::random () < 0.349999994f)
	{
		int newSpawn = bi::spawn ().ofs ();
		Ent (newSpawn).set (&qfields::classname, self->classname);
		Ent (newSpawn).set (&qfields::movetype, qk::MOVETYPE_STEP);
		bi::setsize (Ent (newSpawn), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
		Ent (newSpawn).set (&qfields::health, 80.0f);
		if (self->skin == 1.0f)
		{
			Ent (newSpawn).set (&qfields::health, 60.0f);
		}
		else if (self->skin == 2.0f)
		{
			Ent (newSpawn).set (&qfields::health, 100.0f);
		}
		Ent (newSpawn).set (&qfields::owner, self);
		self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
		bi::setmodel (Ent (newSpawn), qstr::progs_tarbaby_mdl);
		Ent (newSpawn).set (&qfields::solid, qk::SOLID_SLIDEBOX);
		Ent (newSpawn).set (&qfields::skin, self->skin);
		bi::setorigin (Ent (newSpawn), self->origin);
		Ent (newSpawn).set (&qfields::think, game::Fn (fnum::tbaby_checknew));
		Ent (newSpawn).set (&qfields::nextthink, G->time + 0.5f);
		int t90 = qc::VR_SoundOr (qstr::blob_mytosis_wav, qstr::blob_sight1_wav, qstr::sound_blob_mytosis_wav).id ();
		qc::sound (Ent (newSpawn), qk::CHAN_VOICE, Str (t90), 1.0f, qk::ATTN_NORM);
	}
}

/*QUAKED monster_tarbaby (1 0 0) (-16 -16 -24) (16 16 24) Ambush Blue Green Spots
The Spawn (and hellspawn)

The spawn type is random by default.
If you want a specific type, select "Blue", "Green", or "Spots".
*/
// orig_mon_tarbaby.qc:291
void monster_tarbaby (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_tarbaby);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model2 (qstr::progs_tarbaby_mdl);
	bi::precache_sound2 (qstr::blob_death1_wav);
	bi::precache_sound2 (qstr::blob_hit1_wav);
	bi::precache_sound2 (qstr::blob_land1_wav);
	bi::precache_sound2 (qstr::blob_sight1_wav);
	// (Rogue's, else the spawn's own)
	bi::precache_sound2 (
	    Str (QI (qc::VR_SoundOr (qstr::blob_mytosis_wav, qstr::blob_sight1_wav, qstr::sound_blob_mytosis_wav).bits ())));
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE) && !self->cnt)
	{
		self.set (&qfields::cnt, -1.0f);
	}
	self.set (&qfields::health, 80.0f);
	self.set (&qfields::th_stand, G->tbaby_stand1);
	self.set (&qfields::th_walk, game::Fn (fnum::tbaby_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::tbaby_run1));
	// Really go flying
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TBABY_LIVID))
	{
		self.set (&qfields::th_missile, game::Fn (fnum::tbaby_jump5));
	}
	else
	{
		self.set (&qfields::th_missile, game::Fn (fnum::tbaby_jump1));
	}
	self.set (&qfields::th_melee, game::Fn (fnum::tbaby_jump1));
	self.set (&qfields::th_die, game::Fn (fnum::tbaby_die1));
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		self.set (&qfields::skin, 0.0f);
	}
	else
	{
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)8.0f))
		{
			self.set (&qfields::th_pain, game::Fn (fnum::tbaby_mitosis));
			self.set (&qfields::skin, 2.0f);
			self.set (&qfields::health, 100.0f);
		}
		else
		{
			if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)4.0f))
			{
				self.set (&qfields::th_pain, game::Fn (fnum::tbaby_mitosis));
				self.set (&qfields::skin, 1.0f);
				self.set (&qfields::health, 60.0f);
			}
			else
			{
				if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
				{
					self.set (&qfields::skin, 0.0f);
				}
				else
				{
					float skillLevel = qbi::cvar_hget (G->cvarh_skill);
					float myRand = skillLevel * 0.200000003f;
					myRand = myRand + qbi::random ();
					if ((myRand > 0.800000012f) && (skillLevel > 1.0f))
					{
						self.set (&qfields::th_pain, game::Fn (fnum::tbaby_mitosis));
						self.set (&qfields::skin, 2.0f);
						self.set (&qfields::health, 100.0f);
					}
					else if (myRand > 0.5f)
					{
						self.set (&qfields::th_pain, game::Fn (fnum::tbaby_mitosis));
						self.set (&qfields::skin, 1.0f);
						self.set (&qfields::health, 60.0f);
					}
					else
					{
						self.set (&qfields::skin, 0.0f);
					}
				}
			}
		}
	}
	qc::monster_add_to_counter (self);
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		self.set (&qfields::use, game::Fn (fnum::tarbaby_start));
		return;
	}
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, qstr::progs_tarbaby_mdl);
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	qc::walkmonster_start (self);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_tarbaby[] = {
	// orig_mon_tarbaby.qc:32
	{fnum::tbaby_stand1, 0, fnum::tbaby_stand1, [] (Ent) { qc::ai_stand (); }}, // $walk1

	// orig_mon_tarbaby.qc:34
	{fnum::tbaby_hang1, 0, fnum::tbaby_hang1, [] (Ent) { qc::ai_stand (); }}, // $walk1

	// orig_mon_tarbaby.qc:36
	{fnum::tbaby_walk1, 0, fnum::tbaby_walk2, [] (Ent) { qc::ai_turn (); }}, // $walk1
	{fnum::tbaby_walk2, 1, fnum::tbaby_walk3, [] (Ent) { qc::ai_turn (); }}, // $walk2
	{fnum::tbaby_walk3, 2, fnum::tbaby_walk4, [] (Ent) { qc::ai_turn (); }}, // $walk3
	{fnum::tbaby_walk4, 3, fnum::tbaby_walk5, [] (Ent) { qc::ai_turn (); }}, // $walk4
	{fnum::tbaby_walk5, 4, fnum::tbaby_walk6, [] (Ent) { qc::ai_turn (); }}, // $walk5
	{fnum::tbaby_walk6, 5, fnum::tbaby_walk7, [] (Ent) { qc::ai_turn (); }}, // $walk6
	{fnum::tbaby_walk7, 6, fnum::tbaby_walk8, [] (Ent) { qc::ai_turn (); }}, // $walk7
	{fnum::tbaby_walk8, 7, fnum::tbaby_walk9, [] (Ent) { qc::ai_turn (); }}, // $walk8
	{fnum::tbaby_walk9, 8, fnum::tbaby_walk10, [] (Ent) { qc::ai_turn (); }}, // $walk9
	{fnum::tbaby_walk10, 9, fnum::tbaby_walk11, [] (Ent) { qc::ai_turn (); }}, // $walk10
	{fnum::tbaby_walk11, 10, fnum::tbaby_walk12, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk11
	{fnum::tbaby_walk12, 11, fnum::tbaby_walk13, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk12
	{fnum::tbaby_walk13, 12, fnum::tbaby_walk14, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk13
	{fnum::tbaby_walk14, 13, fnum::tbaby_walk15, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk14
	{fnum::tbaby_walk15, 14, fnum::tbaby_walk16, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk15
	{fnum::tbaby_walk16, 15, fnum::tbaby_walk17, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk16
	{fnum::tbaby_walk17, 16, fnum::tbaby_walk18, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk17
	{fnum::tbaby_walk18, 17, fnum::tbaby_walk19, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk18
	{fnum::tbaby_walk19, 18, fnum::tbaby_walk20, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk19
	{fnum::tbaby_walk20, 19, fnum::tbaby_walk21, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk20
	{fnum::tbaby_walk21, 20, fnum::tbaby_walk22, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk21
	{fnum::tbaby_walk22, 21, fnum::tbaby_walk23, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk22
	{fnum::tbaby_walk23, 22, fnum::tbaby_walk24, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk23
	{fnum::tbaby_walk24, 23, fnum::tbaby_walk25, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk24
	{fnum::tbaby_walk25, 24, fnum::tbaby_walk1, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk25

	// orig_mon_tarbaby.qc:62
	{fnum::tbaby_run1, 25, fnum::tbaby_run2, [] (Ent self) { qc::ai_face (self); }}, // $run1
	{fnum::tbaby_run2, 26, fnum::tbaby_run3, [] (Ent self) { qc::ai_face (self); }}, // $run2
	{fnum::tbaby_run3, 27, fnum::tbaby_run4, [] (Ent self) { qc::ai_face (self); }}, // $run3
	{fnum::tbaby_run4, 28, fnum::tbaby_run5, [] (Ent self) { qc::ai_face (self); }}, // $run4
	{fnum::tbaby_run5, 29, fnum::tbaby_run6, [] (Ent self) { qc::ai_face (self); }}, // $run5
	{fnum::tbaby_run6, 30, fnum::tbaby_run7, [] (Ent self) { qc::ai_face (self); }}, // $run6
	{fnum::tbaby_run7, 31, fnum::tbaby_run8, [] (Ent self) { qc::ai_face (self); }}, // $run7
	{fnum::tbaby_run8, 32, fnum::tbaby_run9, [] (Ent self) { qc::ai_face (self); }}, // $run8
	{fnum::tbaby_run9, 33, fnum::tbaby_run10, [] (Ent self) { qc::ai_face (self); }}, // $run9
	{fnum::tbaby_run10, 34, fnum::tbaby_run11, [] (Ent self) { qc::ai_face (self); }}, // $run10
	{fnum::tbaby_run11, 35, fnum::tbaby_run12, [] (Ent) { qc::ai_run (2.0f); }}, // $run11
	{fnum::tbaby_run12, 36, fnum::tbaby_run13, [] (Ent) { qc::ai_run (2.0f); }}, // $run12
	{fnum::tbaby_run13, 37, fnum::tbaby_run14, [] (Ent) { qc::ai_run (2.0f); }}, // $run13
	{fnum::tbaby_run14, 38, fnum::tbaby_run15, [] (Ent) { qc::ai_run (2.0f); }}, // $run14
	{fnum::tbaby_run15, 39, fnum::tbaby_run16, [] (Ent) { qc::ai_run (2.0f); }}, // $run15
	{fnum::tbaby_run16, 40, fnum::tbaby_run17, [] (Ent) { qc::ai_run (2.0f); }}, // $run16
	{fnum::tbaby_run17, 41, fnum::tbaby_run18, [] (Ent) { qc::ai_run (2.0f); }}, // $run17
	{fnum::tbaby_run18, 42, fnum::tbaby_run19, [] (Ent) { qc::ai_run (2.0f); }}, // $run18
	{fnum::tbaby_run19, 43, fnum::tbaby_run20, [] (Ent) { qc::ai_run (2.0f); }}, // $run19
	{fnum::tbaby_run20, 44, fnum::tbaby_run21, [] (Ent) { qc::ai_run (2.0f); }}, // $run20
	{fnum::tbaby_run21, 45, fnum::tbaby_run22, [] (Ent) { qc::ai_run (2.0f); }}, // $run21
	{fnum::tbaby_run22, 46, fnum::tbaby_run23, [] (Ent) { qc::ai_run (2.0f); }}, // $run22
	{fnum::tbaby_run23, 47, fnum::tbaby_run24, [] (Ent) { qc::ai_run (2.0f); }}, // $run23
	{fnum::tbaby_run24, 48, fnum::tbaby_run25, [] (Ent) { qc::ai_run (2.0f); }}, // $run24
	{fnum::tbaby_run25, 49, fnum::tbaby_run1, [] (Ent) { qc::ai_run (2.0f); }}, // $run25

	// orig_mon_tarbaby.qc:136
	{fnum::tbaby_fly1, 56, fnum::tbaby_fly2}, // $fly1
	{fnum::tbaby_fly2, 57, fnum::tbaby_fly3}, // $fly2
	{fnum::tbaby_fly3, 58, fnum::tbaby_fly4}, // $fly3
	{fnum::tbaby_fly4, 59, fnum::tbaby_fly1, tbaby_fly4_act}, // $fly4

	// orig_mon_tarbaby.qc:148
	{fnum::tbaby_jump1, 50, fnum::tbaby_jump2, [] (Ent self) { qc::ai_face (self); }}, // $jump1
	{fnum::tbaby_jump2, 51, fnum::tbaby_jump3, [] (Ent self) { qc::ai_face (self); }}, // $jump2
	{fnum::tbaby_jump3, 52, fnum::tbaby_jump4, [] (Ent self) { qc::ai_face (self); }}, // $jump3
	{fnum::tbaby_jump4, 53, fnum::tbaby_jump5, [] (Ent self) { qc::ai_face (self); }}, // $jump4
	{fnum::tbaby_jump5, 54, fnum::tbaby_jump6, tbaby_jump5_act}, // $jump5
	{fnum::tbaby_jump6, 55, fnum::tbaby_fly1}, // $jump6

	// orig_mon_tarbaby.qc:189
	{fnum::tbaby_die1, 60, fnum::tbaby_die2, [] (Ent self) { self.set (&qfields::takedamage, 0.0f); }}, // $exp
	{fnum::tbaby_die2, 60, fnum::tbaby_run1, tbaby_die2_act}, // $exp
};
// clang-format on
extern const game::FrameTable orig_mon_tarbaby_frames {frames_orig_mon_tarbaby, (int)Q_COUNTOF (frames_orig_mon_tarbaby)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
