// ad_mon_ogrextra.cpp -- the game code of QuakeC's ad/ad_mon_ogrextra.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_mon_ogre.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_ogrextra.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ogre_flappyfish = 12225;
constexpr int ad_ogre_catchfish = 12226;
constexpr int ad_ogre_fishing = 12227;
constexpr int ad_ogre_fishpain = 12228;
constexpr int ad_ogre_fishdie = 12229;
constexpr int ad_ogre_fishsetup = 12230;
constexpr int ad_monster_ogre_fishing = 12231;
constexpr int ad_monster_ogre_fishing_ghost = 12232;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Null_pain = 9732;
constexpr int ad_OgreCheckAttack = 10277;
constexpr int ad_ogre_fishwakeup = 12220;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_ogrefish_flappy_wav {68748}; // "ogre/ogrefish_flappy.wav"
constexpr game::StrImm ogre_ogrefish_idle_wav {68751}; // "ogre/ogrefish_idle.wav"
constexpr game::StrImm ogre_ogrefish_in_wav {68750}; // "ogre/ogrefish_in.wav"
constexpr game::StrImm ogre_ogrefish_out_wav {68749}; // "ogre/ogrefish_out.wav"
constexpr game::StrImm progs_mon_ogrefish_mdl {68755}; // "progs/mon_ogrefish.mdl"
constexpr game::StrImm was_reeled_in_by_a_fishing {68756}; // " was reeled in by a Fishing Ogre\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_ogrextra.qc:19
void ad_ogre_flappyfish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_flappyfish);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.frame = ad_OGREFISH_FISHY + self.ad_walkframe;
	self.set (&qfields::frame, self->ad_walkframe);
	if (self->ad_walkframe == 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::ogre_ogrefish_flappy_wav, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > qk::ad_ANIMATION_OGREFLAP)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
		self.set (&qfields::think, self->ad_th_altstand);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_ogre_flappyfish));
}

// ad/ad_mon_ogrextra.qc:43
void ad_ogre_catchfish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_catchfish);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::frame, qk::ad_OGREFISH_CATCH + self->ad_walkframe);
	if (self->ad_walkframe == 6.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::ogre_ogrefish_out_wav, 1.0f, qk::ATTN_NORM);
	}
	if (self->ad_walkframe == 24.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::ogre_ogrefish_in_wav, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > qk::ad_ANIMATION_OGRECATCH)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
		self.set (&qfields::think, self->ad_th_altstand);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_ogre_catchfish));
}

// ad/ad_mon_ogrextra.qc:67
void ad_ogre_fishing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishing);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_idlebusy, 0.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::frame, qk::ad_OGREFISH_FISHING + self->ad_walkframe);
	if (self->ad_walkframe == 0.0f)
	{
		self.set (&qfields::lip, qbi::random ());
		if (self->lip < 0.100000001f)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_ogre_catchfish));
			self.set (&qfields::ad_idlebusy, 1.0f);
		}
		else if (self->lip < 0.200000003f)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_ogre_flappyfish));
			self.set (&qfields::ad_idlebusy, 1.0f);
		}
		else if (self->lip < 0.300000012f)
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::ogre_ogrefish_idle_wav, 1.0f, qk::ATTN_NORM);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_GHOST_ONLY) != 0.0f)
	{
		if (self->alpha < 1.0f)
		{
			if (self->ad_respawn_time < G->time)
			{
				self.set (&qfields::alpha, self->alpha + self->lefty);
				self.set (&qfields::lefty, self->lefty + self->lefty);
				if (self->alpha >= 1.0f)
				{
					self.set (&qfields::alpha, 1.0f);
				}
			}
		}
		else
		{
			self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (self, fld::pos1, 543380, qc::ad_crandom () * 16.0f);
			QSETF (self, fld::pos1_y, 543384, qc::ad_crandom () * 16.0f);
			QSETF (self, fld::pos1_z, 543388, qc::ad_crandom () * 24.0f);
			if (qbi::random () < 0.5f)
			{
				qc::ad_particle_explode (self,
				                         self->origin + self->pos1,
				                         2.0f,
				                         1.0f,
				                         qk::ad_PARTICLE_BURST_WHITE,
				                         qk::ad_PARTICLE_BURST_LOSTUP);
			}
		}
	}
	if (self->ad_idlebusy == 0.0f)
	{
		self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
		if (self->ad_walkframe > qk::ad_ANIMATION_OGREFISH)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		self.set (&qfields::think, game::Fn (fnum::ad_ogre_fishing));
	}
}

// ad/ad_mon_ogrextra.qc:127
void ad_ogre_fishpain (Ent, Ent, float)
{
	const FnFrame frame (fnum::ad_ogre_fishpain);
	qc::ad_ogre_fishwakeup ();
}

// ad/ad_mon_ogrextra.qc:128
void ad_ogre_fishdie ()
{
	const FnFrame frame (fnum::ad_ogre_fishdie);
}

// ad/ad_mon_ogrextra.qc:132
void ad_ogre_fishsetup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishsetup);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_GHOST_ONLY) != 0.0f)
	{
		// Wait to get into position
		self.set (&qfields::ad_respawn_time, G->time + 0.300000012f);
		// Exponential increase
		self.set (&qfields::lefty, 0.00999999978f);
		// No interaction with world
		self.set (&qfields::solid, qk::SOLID_NOT);
		// Static item, no movement
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
		self.set (&qfields::ad_noradiusdmg, 1.0f);
		self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
		self.set (&qfields::health, qk::ad_LARGE_TIMER);
		self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	}
	else
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::ad_noradiusdmg, 1.0f);
		self.set (&qfields::health, qk::ad_MEGADEATH);
		self.set (&qfields::use, game::Fn (fnum::ad_ogre_fishwakeup));
		if (!self->ad_attachment)
		{
			self.set (&qfields::ad_attachment, bi::spawn ());
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_EMPTY));
			bi::setorigin (self->ad_attachment, self->origin);
			bi::setsize (self->ad_attachment, self->ad_bbmins, self->ad_bbmaxs);
			self->ad_attachment.set (&qfields::solid, qk::SOLID_BBOX);
			self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_STEP);
		}
		// Setup fishing model pose
	}
	bi::setmodel (self, self->ad_weaponglow);
	// Save current origin for later
	self.set (&qfields::pos1, self->origin);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_GHOST_ONLY) != 0.0f)
	{
		self.set (&qfields::skin, 2.0f);
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (glm::vec3 (36.0f, 0.0f, -24.0f));
	self.set (&qfields::pos2, v0);
	bi::setorigin (self, self->pos2);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_ogre_fishing (self);
}

// ad/ad_mon_ogrextra.qc:180
void ad_monster_ogre_fishing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_fishing);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	qc::ad_monster_ogre_precache (self);
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_ogrefish_mdl);
	bi::precache_model (self->ad_weaponglow);
	bi::precache_sound (qstr::ogre_ogrefish_out_wav);
	bi::precache_sound (qstr::ogre_ogrefish_in_wav);
	bi::precache_sound (qstr::ogre_ogrefish_idle_wav);
	bi::precache_sound (qstr::ogre_ogrefish_flappy_wav);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
	}
	self.set (&qfields::ad_gibhealth, -80.0f);
	self.set (&qfields::ad_gibbed, 0.0f);
	// Pain is the wakeup trigger
	self.set (&qfields::ad_pain_flinch, 1.0f);
	// Cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// Small sounding feet
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPESLOW);
	// Fishing ogre has perfect aim!
	self.set (&qfields::ad_no_zaware, 0.0f);
	// Grenades bounce off!
	self.set (&qfields::ad_bouncegrenade, 1.0f);
	// Chainsaw range
	self.set (&qfields::ad_meleerange, qk::ad_MONAI_MELEEOGRE);
	// Skin defined by spawnflag
	self.set (&qfields::ad_exactskin, 0.0f);
	// No infighting
	self.set (&qfields::ad_noinfighting, 1.0f);
	// Will not wake up from monsters
	self.set (&qfields::ad_pain_ignore, 1.0f);
	// This is not a turret
	self.set (&qfields::ad_movespeed, 0.0f);
	// Start in fishing frame
	self.set (&qfields::frame, qk::ad_OGREFISH_FISHING);
	self.set (&qfields::ad_deathstring, qstr::was_reeled_in_by_a_fishing);
	self.set (&qfields::lip, 0.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_GHOST_ONLY) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)qk::ad_MON_GHOST_ONLY));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MON_OGRE_GREEN) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)qk::ad_MON_OGRE_GREEN));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_NOGFX) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)qk::ad_MON_SPAWN_NOGFX));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_DELAY) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)qk::ad_MON_SPAWN_DELAY));
	}
	self.set (&qfields::spawnflags, self->lip);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_OGRE_GREEN) != 0.0f)
	{
		if (self->ammo_rockets < 0.0f)
		{
			self.set (&qfields::ammo_rockets, 0.0f);
		}
		else if (self->ammo_rockets == 0.0f)
		{
			self.set (&qfields::ammo_rockets, 6.0f);
		}
		// Much stronger
		self.set (&qfields::health, 350.0f);
		// Green (Rogue) skin
		self.set (&qfields::skin, 1.0f);
	}
	else
	{
		if (self->ammo_rockets < 0.0f)
		{
			self.set (&qfields::ammo_rockets, 0.0f);
		}
		else if (self->ammo_rockets == 0.0f)
		{
			self.set (&qfields::ammo_rockets, 4.0f);
		}
		// Lower HP than regular
		self.set (&qfields::health, 150.0f);
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_MON_OGRE_NAIL));
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// Rocket resistance
	self.set (&qfields::ad_resist_rockets, 1.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_OgreCheckAttack));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_ogre_fishsetup));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_ogre_fishsetup));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_ogre_fishsetup));
	self.set (&qfields::ad_th_altstand, game::Fn (fnum::ad_ogre_fishing));
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_GHOST_ONLY) != 0.0f)
	{
		self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_SUB_Null_pain));
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_SUB_Null));
		self.set (&qfields::ad_headmdl, qstr::empty);
	}
	else
	{
		self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_ogre_fishpain));
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_ogre_fishdie));
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MONOGREFISH);
	// One big happy ogre family!
	self.set (&qfields::ad_classgroup, qk::ad_CG_OGRE);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// ad/ad_mon_ogrextra.qc:269
void ad_monster_ogre_fishing_ghost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_fishing_ghost);
	const Ent self = game::self ();
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_GHOST_ONLY));
	self.set (&qfields::ad_nomonstercount, 1.0f);
	self.set (&qfields::alpha, 0.00999999978f);
	qc::ad_monster_ogre_fishing ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
