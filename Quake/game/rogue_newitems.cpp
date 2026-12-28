// rogue_newitems.cpp -- the game code of QuakeC's rogue_newitems.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "gview/rogue_newitems.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int newitems_touch = 7929;
constexpr int item_powerup_shield = 7930;
constexpr int item_powerup_belt = 7931;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm anti_grav_belt {62439}; // "Anti-Grav Belt"
constexpr game::StrImm belt_fadeout_wav {56588}; // "belt/fadeout.wav"
constexpr game::StrImm belt_pickup_wav {62441}; // "belt/pickup.wav"
constexpr game::StrImm belt_use_wav {56576}; // "belt/use.wav"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm item_random_powerup {53996}; // "item_random_powerup"
constexpr game::StrImm item_sphere {62437}; // "item_sphere"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm power_shield {62438}; // "Power Shield"
constexpr game::StrImm progs_beltup_mdl {53444}; // "progs/beltup.mdl"
constexpr game::StrImm progs_p_shield_mdl {53440}; // "progs/p_shield.mdl"
constexpr game::StrImm progs_shield_mdl {53439}; // "progs/shield.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm shield_fadeout_wav {56585}; // "shield/fadeout.wav"
constexpr game::StrImm shield_hit_wav {61182}; // "shield/hit.wav"
constexpr game::StrImm shield_pickup_wav {62440}; // "shield/pickup.wav"
constexpr game::StrImm sound_belt_fadeout_wav {53447}; // "sound/belt/fadeout.wav"
constexpr game::StrImm sound_belt_pickup_wav {53446}; // "sound/belt/pickup.wav"
constexpr game::StrImm sound_belt_use_wav {53445}; // "sound/belt/use.wav"
constexpr game::StrImm sound_shield_fadeout_wav {53443}; // "sound/shield/fadeout.wav"
constexpr game::StrImm sound_shield_hit_wav {53441}; // "sound/shield/hit.wav"
constexpr game::StrImm sound_shield_pickup_wav {53442}; // "sound/shield/pickup.wav"
constexpr game::StrImm you_got_the {53930}; // "You got the "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_newitems.qc:6
void newitems_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::newitems_touch);
	int t0;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(self.classname == "item_sphere")
	if (QCPP_SEQ (self->classname, qstr::item_sphere))
	{
		// if(VR_ItemUtil_EntHasItem(other, IID_V_SPHERE))
		t0 = QI (qc::VR_ItemUtil_EntHasItem (G->other, qk::IID_V_SPHERE) != 0.0f);
		if (t0)
		{
			// return;
			return;
		}
		// item_taken = TRUE; // (itemTouch fires its targets: Rogue's own call here fired them a second time)
	}
	G->item_taken = 1.0f;
	// sprint(other, "You got the ");
	qc::sprint (G->other, qstr::you_got_the);
	// sprint(other, self.netname);
	qc::sprint (G->other, self->netname);
	// sprint(other,"\n");
	qc::sprint (G->other, qstr::nl);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// if(self.classname == "item_random_powerup")
		if (QCPP_SEQ (self->classname, qstr::item_random_powerup))
		{
			// self.nextthink = time + 60;
			self.set (&qfields::nextthink, G->time + 60.0f);
			// self.think = random_regen;
			self.set (&qfields::think, G->random_regen);
			// else if(self.classname == "item_sphere")
		}
		else if (QCPP_SEQ (self->classname, qstr::item_sphere))
		{
			// self.mdl = self.model;
			self.set (&qfields::mdl, self->model);
			// self.nextthink = time + 60*3;
			self.set (&qfields::nextthink, G->time + 180.0f);
			// self.think = SUB_regen;
			self.set (&qfields::think, G->SUB_regen);
			// else
			// self.mdl = self.model;
		}
		else
		{
			self.set (&qfields::mdl, self->model);
			// self.nextthink = time + 60;
			self.set (&qfields::nextthink, G->time + 60.0f);
			// self.think = SUB_regen;
			self.set (&qfields::think, G->SUB_regen);
			// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		}
	}
	qc::sound (G->other, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(self.classname != "item_sphere")
	if (QI (QCPP_SNE (self->classname, qstr::item_sphere)))
	{
		// VR_ItemUtil_EntAddItem(other, self.vr_itemId);
		qc::VR_ItemUtil_EntAddItem (G->other, self->vr_itemId);
	}
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// if(self.netname == "Power Shield")
	if (QCPP_SEQ (self->netname, qstr::power_shield))
	{
		// other.shield_time = 1;
		G->other.set (&qfields::shield_time, 1.0f);
		// other.shield_finished = time + 30;
		G->other.set (&qfields::shield_finished, G->time + 30.0f);
		// };
		return;
	}
	// else if(self.netname == "Anti-Grav Belt")
	if (QCPP_SEQ (self->netname, qstr::anti_grav_belt))
	{
		// other.antigrav_time = 1;
		G->other.set (&qfields::antigrav_time, 1.0f);
		// other.antigrav_finished = time + 45;
		G->other.set (&qfields::antigrav_finished, G->time + 45.0f);
		// other.gravity = 0.25;
		G->other.set (&qfields::gravity, 0.25f);
		// };
		return;
	}
	// else if(self.classname == "item_sphere")
	if (QCPP_SEQ (self->classname, qstr::item_sphere))
	{
		// VR_ItemUtil_EntAddItem(other, IID_V_SPHERE);
		qc::VR_ItemUtil_EntAddItem (G->other, qk::IID_V_SPHERE);
		// sphere_spawn();
		qc::sphere_spawn (self);
	}
	// };
}

/*QUAKED item_powerup_shield (0 .5 .8) (-16 -16 -24) (16 16 32)
The shield upgrade
*/
// rogue_newitems.qc:83
void item_powerup_shield (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_powerup_shield);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/p_shield.mdl", "progs/shield.mdl", "sound/shield/fadeout.wav", "sound/shield/hit.wav") && VR_Has4("sound/shield/pickup.w
	t0 = qc::VR_Has4 (qstr::progs_p_shield_mdl, qstr::progs_shield_mdl, qstr::sound_shield_fadeout_wav, qstr::sound_shield_hit_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_shield_pickup_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// self.handtouch = newitems_touch;
	self.set (&qfields::handtouch, G->newitems_touch);
	// precache_model("progs/shield.mdl");
	bi::precache_model (qstr::progs_shield_mdl);
	// precache_model("progs/p_shield.mdl");
	bi::precache_model (qstr::progs_p_shield_mdl);
	// precache_sound("shield/pickup.wav");
	bi::precache_sound (qstr::shield_pickup_wav);
	// precache_sound("shield/hit.wav");
	bi::precache_sound (qstr::shield_hit_wav);
	// precache_sound("shield/fadeout.wav");
	bi::precache_sound (qstr::shield_fadeout_wav);
	// self.noise = "shield/pickup.wav";
	self.set (&qfields::noise, qstr::shield_pickup_wav);
	// setmodel(self, "progs/shield.mdl");
	bi::setmodel (self, qstr::progs_shield_mdl);
	// self.netname = "Power Shield";
	self.set (&qfields::netname, qstr::power_shield);
	// self.vr_itemId = IID_SHIELD;
	self.set (&qfields::vr_itemId, qk::IID_SHIELD);
	// setsize(self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem (self);
	// };
}

/*QUAKED item_powerup_belt (0 .5 .8) (-16 -16 -24) (16 16 32)
The anti-grav belt
*/
// rogue_newitems.qc:105
void item_powerup_belt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_powerup_belt);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/beltup.mdl", "sound/belt/fadeout.wav", "sound/belt/pickup.wav", "sound/belt/use.wav"), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::progs_beltup_mdl,
	                                            qstr::sound_belt_fadeout_wav,
	                                            qstr::sound_belt_pickup_wav,
	                                            qstr::sound_belt_use_wav),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// self.handtouch = newitems_touch;
	self.set (&qfields::handtouch, G->newitems_touch);
	// precache_model("progs/beltup.mdl");
	bi::precache_model (qstr::progs_beltup_mdl);
	// precache_sound("belt/pickup.wav");
	bi::precache_sound (qstr::belt_pickup_wav);
	// precache_sound("belt/use.wav");
	bi::precache_sound (qstr::belt_use_wav);
	// precache_sound("belt/fadeout.wav");
	bi::precache_sound (qstr::belt_fadeout_wav);
	// self.noise = "belt/pickup.wav";
	self.set (&qfields::noise, qstr::belt_pickup_wav);
	// setmodel(self, "progs/beltup.mdl");
	bi::setmodel (self, qstr::progs_beltup_mdl);
	// self.netname = "Anti-Grav Belt";
	self.set (&qfields::netname, qstr::anti_grav_belt);
	// self.vr_itemId = IID_ANTIGRAV;
	self.set (&qfields::vr_itemId, qk::IID_ANTIGRAV);
	// setsize(self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void newitems_touch ()
{
	float* const qg = qcvm->globals;
	qc::newitems_touch (game::self ());
	QCPP_DONEG ();
}
void item_powerup_shield ()
{
	float* const qg = qcvm->globals;
	qc::item_powerup_shield (game::self ());
	QCPP_DONEG ();
}
void item_powerup_belt ()
{
	float* const qg = qcvm->globals;
	qc::item_powerup_belt (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
