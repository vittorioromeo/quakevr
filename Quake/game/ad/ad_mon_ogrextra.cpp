// ad_mon_ogrextra.cpp -- the game code of QuakeC's ad/ad_mon_ogrextra.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_mon_ogre.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_ogrextra.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.frame = ad_OGREFISH_FISHY + self.ad_walkframe;
	self.set (&qfields::frame, self->ad_walkframe);
	// if (self.ad_walkframe == 0)
	if (self->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_flappy.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogrefish_flappy_wav, 1.0f, G->TRUE_);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > ad_ANIMATION_OGREFLAP) {
	if (self->ad_walkframe > G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// self.think = self.ad_th_altstand;
		self.set (&qfields::think, self->ad_th_altstand);
		// };
		return;
	}
	// else self.think = ad_ogre_flappyfish;
	self.set (&qfields::think, G->ad_ogre_flappyfish);
	// };
}

// ad/ad_mon_ogrextra.qc:43
void ad_ogre_catchfish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_catchfish);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.frame = ad_OGREFISH_CATCH + self.ad_walkframe;
	self.set (&qfields::frame, G->ad_OGREFISH_CATCH + self->ad_walkframe);
	// if (self.ad_walkframe == 6)
	if (self->ad_walkframe == 6.0f)
	{
		// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_out.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogrefish_out_wav, 1.0f, G->TRUE_);
	}
	// if (self.ad_walkframe == 24)
	if (self->ad_walkframe == 24.0f)
	{
		// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_in.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogrefish_in_wav, 1.0f, G->TRUE_);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > ad_ANIMATION_OGRECATCH) {
	if (self->ad_walkframe > G->IID_ROCKETS_)
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// self.think = self.ad_th_altstand;
		self.set (&qfields::think, self->ad_th_altstand);
		// };
		return;
	}
	// else self.think = ad_ogre_catchfish;
	self.set (&qfields::think, G->ad_ogre_catchfish);
	// };
}

// ad/ad_mon_ogrextra.qc:67
void ad_ogre_fishing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishing);
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_idlebusy = ad_FALSE;
	self.set (&qfields::ad_idlebusy, 0.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.frame = ad_OGREFISH_FISHING + self.ad_walkframe;
	self.set (&qfields::frame, G->ad_OGREFISH_FISHING + self->ad_walkframe);
	// if (self.ad_walkframe == 0) {
	if (self->ad_walkframe == 0.0f)
	{
		// self.lip = random();
		self.set (&qfields::lip, qbi::random ());
		// if (self.lip < 0.1) {
		if (self->lip < 0.100000001f)
		{
			// self.think = ad_ogre_catchfish;
			self.set (&qfields::think, G->ad_ogre_catchfish);
			// self.ad_idlebusy = ad_TRUE;
			self.set (&qfields::ad_idlebusy, G->TRUE_);
			// else if (self.lip < 0.2) {
		}
		else if (self->lip < 0.200000003f)
		{
			// self.think = ad_ogre_flappyfish;
			self.set (&qfields::think, G->ad_ogre_flappyfish);
			// self.ad_idlebusy = ad_TRUE;
			self.set (&qfields::ad_idlebusy, G->TRUE_);
			// else if (self.lip < 0.3)
		}
		else if (self->lip < 0.300000012f)
		{
			// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_idle.wav", 1, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogrefish_idle_wav, 1.0f, G->TRUE_);
		}
		// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if (self.alpha < 1) {
		if (self->alpha < 1.0f)
		{
			// if (self.ad_respawn_time < time) {
			if (self->ad_respawn_time < G->time)
			{
				// self.alpha = self.alpha + self.lefty;
				t0 = self->alpha + self->lefty;
				self.set (&qfields::alpha, t0);
				// self.lefty = self.lefty + self.lefty;
				t0 = self->lefty + self->lefty;
				self.set (&qfields::lefty, t0);
				// if (self.alpha >= 1) self.alpha = 1;
				if (self->alpha >= 1.0f)
				{
					self.set (&qfields::alpha, 1.0f);
				}
				// else {
				// self.pos1 = '0 0 0';
			}
		}
		else
		{
			self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.pos1_x = ad_crandom()*16;
			t0 = qc::ad_crandom () * 16.0f;
			QSETF (self, fld::pos1, 543380, t0);
			// self.pos1_y = ad_crandom()*16;
			t0 = qc::ad_crandom () * 16.0f;
			QSETF (self, fld::pos1_y, 543384, t0);
			// self.pos1_z = ad_crandom()*24;
			t0 = qc::ad_crandom () * 24.0f;
			QSETF (self, fld::pos1_z, 543388, t0);
			// if (random() < 0.5)
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// ad_particle_explode(self.origin+self.pos1, 2, 1, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_LOSTUP);
				qc::ad_particle_explode (self,
				                         self->origin + self->pos1,
				                         2.0f,
				                         1.0f,
				                         G->QVR_VRBITS0_OFFHAND_RELOADING_,
				                         G->QVR_VRBITS0_HANDSTRACKED_);
			}
			// if (self.ad_idlebusy == ad_FALSE) {
		}
	}
	if (self->ad_idlebusy == G->cVR_OffHand)
	{
		// self.ad_walkframe = self.ad_walkframe + 1;
		self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
		// if (self.ad_walkframe > ad_ANIMATION_OGREFISH) self.ad_walkframe = 0;
		if (self->ad_walkframe > G->IID_NAILPISTOL_)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.think = ad_ogre_fishing;
		self.set (&qfields::think, G->ad_ogre_fishing);
	}
	// };
}

// ad/ad_mon_ogrextra.qc:127
void ad_ogre_fishpain (Ent, Ent, float)
{
	const FnFrame frame (fnum::ad_ogre_fishpain);
	// void(entity ad_inf, entity ad_att, float ad_dam) ad_ogre_fishpain = {ad_ogre_fishwakeup();};
	qc::ad_ogre_fishwakeup ();
}

// ad/ad_mon_ogrextra.qc:128
void ad_ogre_fishdie ()
{
	const FnFrame frame (fnum::ad_ogre_fishdie);
	// void() ad_ogre_fishdie = {};
}

// ad/ad_mon_ogrextra.qc:132
void ad_ogre_fishsetup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishsetup);
	glm::vec3 v0;
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.ad_respawn_time = time + 0.3; // Wait to get into position
		self.set (&qfields::ad_respawn_time, G->time + 0.300000012f);
		// self.lefty = 0.01;    // Exponential increase
		self.set (&qfields::lefty, 0.00999999978f);
		// self.solid = ad_SOLID_NOT;   // No interaction with world
		self.set (&qfields::solid, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		self.set (&qfields::movetype, 0.0f);
		// self.takedamage = ad_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
		// self.ad_noradiusdmg = ad_TRUE;
		self.set (&qfields::ad_noradiusdmg, G->TRUE_);
		// self.ad_gibhealth = ad_MON_NEVERGIB;
		self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
		// self.health = ad_LARGE_TIMER;
		self.set (&qfields::health, G->ad_LARGE_TIMER);
		// self.use = ad_SUB_Null;
		self.set (&qfields::use, G->ad_SUB_Null);
		// else {
		// self.takedamage = ad_DAMAGE_YES;
	}
	else
	{
		self.set (&qfields::takedamage, G->TRUE_);
		// self.ad_noradiusdmg = ad_TRUE;
		self.set (&qfields::ad_noradiusdmg, G->TRUE_);
		// self.health = ad_MEGADEATH;
		self.set (&qfields::health, G->ad_MEGADEATH);
		// self.use = ad_ogre_fishwakeup;
		self.set (&qfields::use, G->ad_ogre_fishwakeup);
		// if (!self.ad_attachment) {
		if (!self->ad_attachment)
		{
			// self.ad_attachment = spawn();
			self.set (&qfields::ad_attachment, bi::spawn ());
			// setmodel(self.ad_attachment, ad_MODEL_EMPTY);
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_EMPTY));
			// setorigin(self.ad_attachment, self.origin);
			bi::setorigin (self->ad_attachment, self->origin);
			// setsize (self.ad_attachment, self.ad_bbmins, self.ad_bbmaxs);
			bi::setsize (self->ad_attachment, self->ad_bbmins, self->ad_bbmaxs);
			// self.ad_attachment.solid = ad_SOLID_BBOX;
			self->ad_attachment.set (&qfields::solid, G->VR_ATT_DAGGER_);
			// self.ad_attachment.movetype = ad_MOVETYPE_STEP;
			self->ad_attachment.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// setmodel(self, self.ad_weaponglow); // Setup fishing model pose
	}
	bi::setmodel (self, self->ad_weaponglow);
	// self.pos1 = self.origin;   // Save current origin for later
	self.set (&qfields::pos1, self->origin);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) self.skin = 2;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		self.set (&qfields::skin, 2.0f);
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos2 = self.origin + ad_attack_vector('36 0 -24');
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (glm::vec3 (36.0f, 0.0f, -24.0f));
	self.set (&qfields::pos2, v0);
	// setorigin(self, self.pos2);
	bi::setorigin (self, self->pos2);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_ogre_fishing();
	qc::ad_ogre_fishing (self);
	// };
}

// ad/ad_mon_ogrextra.qc:180
void ad_monster_ogre_fishing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_fishing);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_monster_ogre_precache();
	qc::ad_monster_ogre_precache (self);
	// self.ad_weaponglow = "progs/mon_ogrefish.mdl";
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_ogrefish_mdl);
	// precache_model (self.ad_weaponglow);
	bi::precache_model (self->ad_weaponglow);
	// precache_sound ("ogre/ogrefish_out.wav");
	bi::precache_sound (qstr::ogre_ogrefish_out_wav);
	// precache_sound ("ogre/ogrefish_in.wav");
	bi::precache_sound (qstr::ogre_ogrefish_in_wav);
	// precache_sound ("ogre/ogrefish_idle.wav");
	bi::precache_sound (qstr::ogre_ogrefish_idle_wav);
	// precache_sound ("ogre/ogrefish_flappy.wav");
	bi::precache_sound (qstr::ogre_ogrefish_flappy_wav);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 1;   // Pain is the wakeup trigger
	self.set (&qfields::ad_pain_flinch, 1.0f);
	// self.ad_pain_longanim = ad_FALSE;  // Cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_TYPESLOW; // Small sounding feet
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_no_zaware = ad_FALSE;   // Fishing ogre has perfect aim!
	self.set (&qfields::ad_no_zaware, 0.0f);
	// self.ad_bouncegrenade = ad_TRUE;  // Grenades bounce off!
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_exactskin = 0;    // Skin defined by spawnflag
	self.set (&qfields::ad_exactskin, 0.0f);
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	self.set (&qfields::ad_noinfighting, G->TRUE_);
	// self.ad_pain_ignore = ad_TRUE;  // Will not wake up from monsters
	self.set (&qfields::ad_pain_ignore, G->TRUE_);
	// self.ad_movespeed = 0;    // This is not a turret
	self.set (&qfields::ad_movespeed, 0.0f);
	// self.frame = ad_OGREFISH_FISHING; // Start in fishing frame
	self.set (&qfields::frame, G->ad_OGREFISH_FISHING);
	// self.ad_deathstring = " was reeled in by a Fishing Ogre\n";
	self.set (&qfields::ad_deathstring, qstr::was_reeled_in_by_a_fishing);
	// self.lip = 0;
	self.set (&qfields::lip, 0.0f);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) self.lip = self.lip | ad_MON_GHOST_ONLY;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// else if (self.spawnflags & ad_MON_OGRE_GREEN) self.lip = self.lip | ad_MON_OGRE_GREEN;
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOGFX) self.lip = self.lip | ad_MON_SPAWN_NOGFX;
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)G->FL_MONSTER_));
	}
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.lip = self.lip | ad_MON_SPAWN_DELAY;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::lip, (float)((int)self->lip | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	// self.spawnflags = self.lip;
	self.set (&qfields::spawnflags, self->lip);
	// if (self.spawnflags & ad_MON_OGRE_GREEN) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
		if (self->ammo_rockets < 0.0f)
		{
			self.set (&qfields::ammo_rockets, 0.0f);
			// else if (self.ammo_rockets == 0) self.ammo_rockets = 6;
		}
		else if (self->ammo_rockets == 0.0f)
		{
			self.set (&qfields::ammo_rockets, 6.0f);
		}
		// self.health = 350;  // Much stronger
		self.set (&qfields::health, 350.0f);
		// self.skin = 1;   // Green (Rogue) skin
		self.set (&qfields::skin, 1.0f);
		// else {
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	else
	{
		if (self->ammo_rockets < 0.0f)
		{
			self.set (&qfields::ammo_rockets, 0.0f);
			// else if (self.ammo_rockets == 0) self.ammo_rockets = 4;
		}
		else if (self->ammo_rockets == 0.0f)
		{
			self.set (&qfields::ammo_rockets, 4.0f);
		}
		// self.health = 150;  // Lower HP than regular
		self.set (&qfields::health, 150.0f);
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_OGRE_NAIL);
	}
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = 1; // Rocket resistance
	self.set (&qfields::ad_resist_rockets, 1.0f);
	// self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_ogre_fishsetup;
	self.set (&qfields::ad_th_run, G->ad_ogre_fishsetup);
	self.set (&qfields::ad_th_walk, G->ad_ogre_fishsetup);
	self.set (&qfields::ad_th_stand, G->ad_ogre_fishsetup);
	// self.ad_th_altstand = ad_ogre_fishing;
	self.set (&qfields::ad_th_altstand, G->ad_ogre_fishing);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.ad_th_pain = ad_SUB_Null_pain;
		self.set (&qfields::ad_th_pain, G->ad_SUB_Null_pain);
		// self.ad_th_die = ad_SUB_Null;
		self.set (&qfields::ad_th_die, G->ad_SUB_Null);
		// self.ad_headmdl = "";
		self.set (&qfields::ad_headmdl, qstr::empty);
		// else {
		// self.ad_th_pain = ad_ogre_fishpain;
	}
	else
	{
		self.set (&qfields::ad_th_pain, G->ad_ogre_fishpain);
		// self.ad_th_die = ad_ogre_fishdie;
		self.set (&qfields::ad_th_die, G->ad_ogre_fishdie);
		// self.ad_classtype = ad_CT_MONOGREFISH;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONOGREFISH);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// }
}

// ad/ad_mon_ogrextra.qc:269
void ad_monster_ogre_fishing_ghost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_fishing_ghost);
	const Ent self = game::self ();
	// self.spawnflags = self.spawnflags | ad_MON_GHOST_ONLY;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	// self.ad_nomonstercount = ad_TRUE;
	self.set (&qfields::ad_nomonstercount, G->TRUE_);
	// self.alpha = 0.01;
	self.set (&qfields::alpha, 0.00999999978f);
	// ad_monster_ogre_fishing();
	qc::ad_monster_ogre_fishing ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ogre_flappyfish ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_flappyfish (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_catchfish ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_catchfish (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_fishing ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishing (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_fishpain ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishpain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_ogre_fishdie ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishdie ();
	QCPP_DONEG ();
}
void ad_ogre_fishsetup ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishsetup (game::self ());
	QCPP_DONEG ();
}
void ad_monster_ogre_fishing ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_fishing ();
	QCPP_DONEG ();
}
void ad_monster_ogre_fishing_ghost ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_fishing_ghost ();
	QCPP_DONEG ();
}
} // namespace qct
