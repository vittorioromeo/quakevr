// ad_mon_ogrextra.cpp -- the game code of QuakeC's ad/ad_mon_ogrextra.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_mon_ogre.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int think = 44;
constexpr int ad_idlebusy = 3502;
constexpr int lip = 528;
constexpr int alpha = 662;
constexpr int lefty = 471;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int ad_respawn_time = 3296;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int takedamage = 59;
constexpr int ad_noradiusdmg = 3255;
constexpr int ad_gibhealth = 3231;
constexpr int health = 48;
constexpr int use = 43;
constexpr int ad_attachment = 3257;
constexpr int skin = 31;
constexpr int pos2 = 533;
constexpr int ad_weaponglow = 3464;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_no_zaware = 3111;
constexpr int ad_bouncegrenade = 3406;
constexpr int ad_meleerange = 3454;
constexpr int ad_exactskin = 3383;
constexpr int ad_noinfighting = 3530;
constexpr int ad_pain_ignore = 3494;
constexpr int ad_movespeed = 3089;
constexpr int ad_deathstring = 3500;
constexpr int spawnflags = 89;
constexpr int ammo_rockets = 56;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_resist_cells = 3624;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_run = 3025;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_altstand = 3388;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_headmdl = 3242;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_nomonstercount = 3531;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_ogrextra.qc:19
void ad_ogre_flappyfish ()
{
	QCPP_ENTERF(12225, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 543231, G->time + 0.100000001f);
	// self.frame = ad_OGREFISH_FISHY + self.ad_walkframe;
	QSETF(G->self, fld::frame, 543234, E(G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0)
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_flappy.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(68748, "ogre/ogrefish_flappy.wav"), 1.0f, G->TRUE_);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 543247, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > ad_ANIMATION_OGREFLAP) {
	if (E(G->self)->ad_walkframe > G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 543252, 0.0f);
		// self.think = self.ad_th_altstand;
		QSETI(G->self, fld::think, 543255, E(G->self)->ad_th_altstand);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = ad_ogre_flappyfish;
	QSETI(G->self, fld::think, 543258, G->ad_ogre_flappyfish);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogrextra.qc:43
void ad_ogre_catchfish ()
{
	QCPP_ENTERF(12226, 3);
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 543266, G->time + 0.100000001f);
	// self.frame = ad_OGREFISH_CATCH + self.ad_walkframe;
	QSETF(G->self, fld::frame, 543270, G->ad_OGREFISH_CATCH + E(G->self)->ad_walkframe);
	// if (self.ad_walkframe == 6)
	if (E(G->self)->ad_walkframe == 6.0f)
	{
		// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_out.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(68749, "ogre/ogrefish_out.wav"), 1.0f, G->TRUE_);
	}
	// if (self.ad_walkframe == 24)
	if (E(G->self)->ad_walkframe == 24.0f)
	{
		// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_in.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(68750, "ogre/ogrefish_in.wav"), 1.0f, G->TRUE_);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 543292, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > ad_ANIMATION_OGRECATCH) {
	if (E(G->self)->ad_walkframe > G->IID_ROCKETS_)
	{
		// self.ad_walkframe = 0;
		QSETF(G->self, fld::ad_walkframe, 543297, 0.0f);
		// self.think = self.ad_th_altstand;
		QSETI(G->self, fld::think, 543300, E(G->self)->ad_th_altstand);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = ad_ogre_catchfish;
	QSETI(G->self, fld::think, 543303, G->ad_ogre_catchfish);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogrextra.qc:67
void ad_ogre_fishing ()
{
	QCPP_ENTERF(12227, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_idlebusy = ad_FALSE;
	QSETF(G->self, fld::ad_idlebusy, 543310, 0.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 543313, G->time + 0.100000001f);
	// self.frame = ad_OGREFISH_FISHING + self.ad_walkframe;
	QSETF(G->self, fld::frame, 543317, G->ad_OGREFISH_FISHING + E(G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) {
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 543323, F(OFS_RETURN));
		// if (self.lip < 0.1) {
		if (E(G->self)->lip < 0.100000001f)
		{
			// self.think = ad_ogre_catchfish;
			QSETI(G->self, fld::think, 543328, G->ad_ogre_catchfish);
			// self.ad_idlebusy = ad_TRUE;
			QSETF(G->self, fld::ad_idlebusy, 543330, G->TRUE_);
			// else if (self.lip < 0.2) {
		}
		else if (E(G->self)->lip < 0.200000003f)
		{
			// self.think = ad_ogre_flappyfish;
			QSETI(G->self, fld::think, 543336, G->ad_ogre_flappyfish);
			// self.ad_idlebusy = ad_TRUE;
			QSETF(G->self, fld::ad_idlebusy, 543338, G->TRUE_);
			// else if (self.lip < 0.3)
		}
		else if (E(G->self)->lip < 0.300000012f)
		{
			// sound (self, ad_CHAN_VOICE, "ogre/ogrefish_idle.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(68751, "ogre/ogrefish_idle.wav"), 1.0f, G->TRUE_);
		}
		// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if (self.alpha < 1) {
		if (E(G->self)->alpha < 1.0f)
		{
			// if (self.ad_respawn_time < time) {
			if (E(G->self)->ad_respawn_time < G->time)
			{
				// self.alpha = self.alpha + self.lefty;
				t0 = E(G->self)->alpha + E(G->self)->lefty;
				QSETF(G->self, fld::alpha, 543363, t0);
				// self.lefty = self.lefty + self.lefty;
				t0 = E(G->self)->lefty + E(G->self)->lefty;
				QSETF(G->self, fld::lefty, 543368, t0);
				// if (self.alpha >= 1) self.alpha = 1;
				if (E(G->self)->alpha >= 1.0f)
				{
					QSETF(G->self, fld::alpha, 543373, 1.0f);
				}
				// else {
				// self.pos1 = '0 0 0';
			}
		}
		else
		{
			QSETV3(G->self, fld::pos1, 543376, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.pos1_x = ad_crandom()*16;
			t0 = qc::ad_crandom() * 16.0f;
			QSETF(G->self, fld::pos1, 543380, t0);
			// self.pos1_y = ad_crandom()*16;
			t0 = qc::ad_crandom() * 16.0f;
			QSETF(G->self, fld::pos1_y, 543384, t0);
			// self.pos1_z = ad_crandom()*24;
			t0 = qc::ad_crandom() * 24.0f;
			QSETF(G->self, fld::pos1_z, 543388, t0);
			// if (random() < 0.5)
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// ad_particle_explode(self.origin+self.pos1, 2, 1, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_LOSTUP);
				qc::ad_particle_explode(E(G->self)->origin + E(G->self)->pos1, 2.0f, 1.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_HANDSTRACKED_);
			}
			// if (self.ad_idlebusy == ad_FALSE) {
		}
	}
	if (E(G->self)->ad_idlebusy == G->cVR_OffHand)
	{
		// self.ad_walkframe = self.ad_walkframe + 1;
		QSETF(G->self, fld::ad_walkframe, 543406, E(G->self)->ad_walkframe + 1.0f);
		// if (self.ad_walkframe > ad_ANIMATION_OGREFISH) self.ad_walkframe = 0;
		if (E(G->self)->ad_walkframe > G->IID_NAILPISTOL_)
		{
			QSETF(G->self, fld::ad_walkframe, 543411, 0.0f);
		}
		// self.think = ad_ogre_fishing;
		QSETI(G->self, fld::think, 543413, G->ad_ogre_fishing);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogrextra.qc:127
void ad_ogre_fishpain (int, int, float)
{
	QCPP_ENTERF(12228, 1);
	// void(entity ad_inf, entity ad_att, float ad_dam) ad_ogre_fishpain = {ad_ogre_fishwakeup();};
	qc::ad_ogre_fishwakeup();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogrextra.qc:128
void ad_ogre_fishdie ()
{
	QCPP_ENTERF(12229, 1);
	// void() ad_ogre_fishdie = {};
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogrextra.qc:132
void ad_ogre_fishsetup ()
{
	QCPP_ENTERF(12230, 4);
	glm::vec3 v0;
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.ad_respawn_time = time + 0.3; // Wait to get into position
		QSETF(G->self, fld::ad_respawn_time, 543424, G->time + 0.300000012f);
		// self.lefty = 0.01;    // Exponential increase
		QSETF(G->self, fld::lefty, 543426, 0.00999999978f);
		// self.solid = ad_SOLID_NOT;   // No interaction with world
		QSETF(G->self, fld::solid, 543428, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		QSETF(G->self, fld::movetype, 543430, 0.0f);
		// self.takedamage = ad_DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 543432, 0.0f);
		// self.ad_noradiusdmg = ad_TRUE;
		QSETF(G->self, fld::ad_noradiusdmg, 543434, G->TRUE_);
		// self.ad_gibhealth = ad_MON_NEVERGIB;
		QSETF(G->self, fld::ad_gibhealth, 543436, G->ad_MON_NEVERGIB);
		// self.health = ad_LARGE_TIMER;
		QSETF(G->self, fld::health, 543438, G->ad_LARGE_TIMER);
		// self.use = ad_SUB_Null;
		QSETI(G->self, fld::use, 543440, G->ad_SUB_Null);
		// else {
		// self.takedamage = ad_DAMAGE_YES;
	}
	else
	{
		QSETF(G->self, fld::takedamage, 543443, G->TRUE_);
		// self.ad_noradiusdmg = ad_TRUE;
		QSETF(G->self, fld::ad_noradiusdmg, 543445, G->TRUE_);
		// self.health = ad_MEGADEATH;
		QSETF(G->self, fld::health, 543447, G->ad_MEGADEATH);
		// self.use = ad_ogre_fishwakeup;
		QSETI(G->self, fld::use, 543449, G->ad_ogre_fishwakeup);
		// if (!self.ad_attachment) {
		if (!E(G->self)->ad_attachment)
		{
			// self.ad_attachment = spawn();
			QBUILTIN(qb::spawn);
			QSETI(G->self, fld::ad_attachment, 543454, I(OFS_RETURN));
			// setmodel(self.ad_attachment, ad_MODEL_EMPTY);
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), G->ad_MODEL_EMPTY);
			// setorigin(self.ad_attachment, self.origin);
			QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
			// setsize (self.ad_attachment, self.ad_bbmins, self.ad_bbmaxs);
			QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
			// self.ad_attachment.solid = ad_SOLID_BBOX;
			QSETF(E(G->self)->ad_attachment, fld::solid, 543467, G->VR_ATT_DAGGER_);
			// self.ad_attachment.movetype = ad_MOVETYPE_STEP;
			QSETF(E(G->self)->ad_attachment, fld::movetype, 543470, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// setmodel(self, self.ad_weaponglow); // Setup fishing model pose
	}
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->ad_weaponglow));
	// self.pos1 = self.origin;   // Save current origin for later
	QSETV3(G->self, fld::pos1, 543476, E(G->self)->origin);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) self.skin = 2;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		QSETF(G->self, fld::skin, 543482, 2.0f);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos2 = self.origin + ad_attack_vector('36 0 -24');
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(glm::vec3(36.0f, 0.0f, -24.0f));
	QSETV3(G->self, fld::pos2, 543490, v0);
	// setorigin(self, self.pos2);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.ad_walkframe = 0;
	QSETF(G->self, fld::ad_walkframe, 543499, 0.0f);
	// ad_ogre_fishing();
	qc::ad_ogre_fishing();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogrextra.qc:180
void ad_monster_ogre_fishing ()
{
	QCPP_ENTERF(12231, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_ogre_precache();
	qc::ad_monster_ogre_precache();
	// self.ad_weaponglow = "progs/mon_ogrefish.mdl";
	QSETI(G->self, fld::ad_weaponglow, 543508, QSTR(68755, "progs/mon_ogrefish.mdl"));
	// precache_model (self.ad_weaponglow);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_weaponglow));
	// precache_sound ("ogre/ogrefish_out.wav");
	QBUILTIN(qb::precache_sound, QSTR(68749, "ogre/ogrefish_out.wav"));
	// precache_sound ("ogre/ogrefish_in.wav");
	QBUILTIN(qb::precache_sound, QSTR(68750, "ogre/ogrefish_in.wav"));
	// precache_sound ("ogre/ogrefish_idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(68751, "ogre/ogrefish_idle.wav"));
	// precache_sound ("ogre/ogrefish_flappy.wav");
	QBUILTIN(qb::precache_sound, QSTR(68748, "ogre/ogrefish_flappy.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 543520, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 543522, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 543527, G->AID_PLASMA_);
	}
	// self.ad_gibhealth = -80;
	QSETF(G->self, fld::ad_gibhealth, 543529, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 543531, 0.0f);
	// self.ad_pain_flinch = 1;   // Pain is the wakeup trigger
	QSETF(G->self, fld::ad_pain_flinch, 543533, 1.0f);
	// self.ad_pain_longanim = ad_FALSE;  // Cannot be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 543535, 0.0f);
	// self.ad_steptype = ad_FS_TYPESLOW; // Small sounding feet
	QSETF(G->self, fld::ad_steptype, 543537, G->TRUE_);
	// self.ad_no_zaware = ad_FALSE;   // Fishing ogre has perfect aim!
	QSETF(G->self, fld::ad_no_zaware, 543539, 0.0f);
	// self.ad_bouncegrenade = ad_TRUE;  // Grenades bounce off!
	QSETF(G->self, fld::ad_bouncegrenade, 543541, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	QSETF(G->self, fld::ad_meleerange, 543543, G->VR_SHOVE_MINSPEED_);
	// self.ad_exactskin = 0;    // Skin defined by spawnflag
	QSETF(G->self, fld::ad_exactskin, 543545, 0.0f);
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	QSETF(G->self, fld::ad_noinfighting, 543547, G->TRUE_);
	// self.ad_pain_ignore = ad_TRUE;  // Will not wake up from monsters
	QSETF(G->self, fld::ad_pain_ignore, 543549, G->TRUE_);
	// self.ad_movespeed = 0;    // This is not a turret
	QSETF(G->self, fld::ad_movespeed, 543551, 0.0f);
	// self.frame = ad_OGREFISH_FISHING; // Start in fishing frame
	QSETF(G->self, fld::frame, 543553, G->ad_OGREFISH_FISHING);
	// self.ad_deathstring = " was reeled in by a Fishing Ogre\n";
	QSETI(G->self, fld::ad_deathstring, 543555, QSTR(68756, " was reeled in by a Fishing Ogre\n"));
	// self.lip = 0;
	QSETF(G->self, fld::lip, 543557, 0.0f);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) self.lip = self.lip | ad_MON_GHOST_ONLY;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		QSETF(G->self, fld::lip, 543565, (float)((int)E(G->self)->lip | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// else if (self.spawnflags & ad_MON_OGRE_GREEN) self.lip = self.lip | ad_MON_OGRE_GREEN;
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::lip, 543574, (float)((int)E(G->self)->lip | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOGFX) self.lip = self.lip | ad_MON_SPAWN_NOGFX;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::lip, 543582, (float)((int)E(G->self)->lip | (int)G->FL_MONSTER_));
	}
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.lip = self.lip | ad_MON_SPAWN_DELAY;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETF(G->self, fld::lip, 543590, (float)((int)E(G->self)->lip | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	// self.spawnflags = self.lip;
	QSETF(G->self, fld::spawnflags, 543593, E(G->self)->lip);
	// if (self.spawnflags & ad_MON_OGRE_GREEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
		if (E(G->self)->ammo_rockets < 0.0f)
		{
			QSETF(G->self, fld::ammo_rockets, 543602, 0.0f);
			// else if (self.ammo_rockets == 0) self.ammo_rockets = 6;
		}
		else if (E(G->self)->ammo_rockets == 0.0f)
		{
			QSETF(G->self, fld::ammo_rockets, 543608, 6.0f);
		}
		// self.health = 350;  // Much stronger
		QSETF(G->self, fld::health, 543610, 350.0f);
		// self.skin = 1;   // Green (Rogue) skin
		QSETF(G->self, fld::skin, 543612, 1.0f);
		// else {
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	else
	{
		if (E(G->self)->ammo_rockets < 0.0f)
		{
			QSETF(G->self, fld::ammo_rockets, 543618, 0.0f);
			// else if (self.ammo_rockets == 0) self.ammo_rockets = 4;
		}
		else if (E(G->self)->ammo_rockets == 0.0f)
		{
			QSETF(G->self, fld::ammo_rockets, 543624, 4.0f);
		}
		// self.health = 150;  // Lower HP than regular
		QSETF(G->self, fld::health, 543626, 150.0f);
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_OGRE_NAIL);
	}
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 543632, t0);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 543634, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 543636, 0.0f);
	// self.ad_resist_rockets = 1; // Rocket resistance
	QSETF(G->self, fld::ad_resist_rockets, 543638, 1.0f);
	// self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 543640, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 543642, G->ad_OgreCheckAttack);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_ogre_fishsetup;
	QSETI(G->self, fld::ad_th_run, 543644, G->ad_ogre_fishsetup);
	QSETI(G->self, fld::ad_th_walk, 543646, G->ad_ogre_fishsetup);
	QSETI(G->self, fld::ad_th_stand, 543648, G->ad_ogre_fishsetup);
	// self.ad_th_altstand = ad_ogre_fishing;
	QSETI(G->self, fld::ad_th_altstand, 543650, G->ad_ogre_fishing);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.ad_th_pain = ad_SUB_Null_pain;
		QSETI(G->self, fld::ad_th_pain, 543656, G->ad_SUB_Null_pain);
		// self.ad_th_die = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_die, 543658, G->ad_SUB_Null);
		// self.ad_headmdl = "";
		QSETI(G->self, fld::ad_headmdl, 543660, QSTR(53425, ""));
		// else {
		// self.ad_th_pain = ad_ogre_fishpain;
	}
	else
	{
		QSETI(G->self, fld::ad_th_pain, 543663, G->ad_ogre_fishpain);
		// self.ad_th_die = ad_ogre_fishdie;
		QSETI(G->self, fld::ad_th_die, 543665, G->ad_ogre_fishdie);
		// self.ad_classtype = ad_CT_MONOGREFISH;
	}
	QSETF(G->self, fld::ad_classtype, 543667, G->ad_CT_MONOGREFISH);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	QSETF(G->self, fld::ad_classgroup, 543669, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 543671, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_mon_ogrextra.qc:269
void ad_monster_ogre_fishing_ghost ()
{
	QCPP_ENTERF(12232, 9);
	// self.spawnflags = self.spawnflags | ad_MON_GHOST_ONLY;
	QSETF(G->self, fld::spawnflags, 543677, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	// self.ad_nomonstercount = ad_TRUE;
	QSETF(G->self, fld::ad_nomonstercount, 543679, G->TRUE_);
	// self.alpha = 0.01;
	QSETF(G->self, fld::alpha, 543681, 0.00999999978f);
	// ad_monster_ogre_fishing();
	qc::ad_monster_ogre_fishing();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ogre_flappyfish ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_flappyfish ();
	QCPP_DONEG();
}
void ad_ogre_catchfish ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_catchfish ();
	QCPP_DONEG();
}
void ad_ogre_fishing ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishing ();
	QCPP_DONEG();
}
void ad_ogre_fishpain ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishpain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_ogre_fishdie ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishdie ();
	QCPP_DONEG();
}
void ad_ogre_fishsetup ()
{
	float *const qg = qcvm->globals;
	qc::ad_ogre_fishsetup ();
	QCPP_DONEG();
}
void ad_monster_ogre_fishing ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_ogre_fishing ();
	QCPP_DONEG();
}
void ad_monster_ogre_fishing_ghost ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_ogre_fishing_ghost ();
	QCPP_DONEG();
}
} // namespace qct
