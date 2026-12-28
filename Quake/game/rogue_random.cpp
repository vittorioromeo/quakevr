// rogue_random.cpp -- the game code of QuakeC's rogue_random.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "gview/rogue_random.h"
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
constexpr int random_pick_type = 7994;
constexpr int item_random_powerup = 7995;
constexpr int random_regen = 7996;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm anti_grav_belt {62439}; // "Anti-Grav Belt"
constexpr game::StrImm belt_fadeout_wav {56588}; // "belt/fadeout.wav"
constexpr game::StrImm belt_pickup_wav {62441}; // "belt/pickup.wav"
constexpr game::StrImm belt_use_wav {56576}; // "belt/use.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm item_artifact_invisibility {53998}; // "item_artifact_invisibility"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm items_damage2_wav {54017}; // "items/damage2.wav"
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm items_damage_wav {54016}; // "items/damage.wav"
constexpr game::StrImm items_inv1_wav {54011}; // "items/inv1.wav"
constexpr game::StrImm items_inv2_wav {54012}; // "items/inv2.wav"
constexpr game::StrImm items_inv3_wav {54013}; // "items/inv3.wav"
constexpr game::StrImm items_protect2_wav {54004}; // "items/protect2.wav"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm items_protect_wav {54003}; // "items/protect.wav"
constexpr game::StrImm pentagram_of_protection {54005}; // "Pentagram of Protection"
constexpr game::StrImm power_shield {62438}; // "Power Shield"
constexpr game::StrImm progs_beltup_mdl {53444}; // "progs/beltup.mdl"
constexpr game::StrImm progs_invisibl_mdl {54010}; // "progs/invisibl.mdl"
constexpr game::StrImm progs_invulner_mdl {54002}; // "progs/invulner.mdl"
constexpr game::StrImm progs_p_shield_mdl {53440}; // "progs/p_shield.mdl"
constexpr game::StrImm progs_quaddama_mdl {54015}; // "progs/quaddama.mdl"
constexpr game::StrImm progs_shield_mdl {53439}; // "progs/shield.mdl"
constexpr game::StrImm quad_damage {54018}; // "Quad Damage"
constexpr game::StrImm ring_of_shadows {54014}; // "Ring of Shadows"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm shield_fadeout_wav {56585}; // "shield/fadeout.wav"
constexpr game::StrImm shield_hit_wav {61182}; // "shield/hit.wav"
constexpr game::StrImm shield_pickup_wav {62440}; // "shield/pickup.wav"
constexpr game::StrImm sound_belt_fadeout_wav {53447}; // "sound/belt/fadeout.wav"
constexpr game::StrImm sound_belt_pickup_wav {53446}; // "sound/belt/pickup.wav"
constexpr game::StrImm sound_belt_use_wav {53445}; // "sound/belt/use.wav"
constexpr game::StrImm sound_items_damage2_wav {62636}; // "sound/items/damage2.wav"
constexpr game::StrImm sound_items_damage3_wav {62637}; // "sound/items/damage3.wav"
constexpr game::StrImm sound_items_damage_wav {62635}; // "sound/items/damage.wav"
constexpr game::StrImm sound_items_inv1_wav {62638}; // "sound/items/inv1.wav"
constexpr game::StrImm sound_items_inv2_wav {62639}; // "sound/items/inv2.wav"
constexpr game::StrImm sound_items_inv3_wav {62640}; // "sound/items/inv3.wav"
constexpr game::StrImm sound_items_protect2_wav {62642}; // "sound/items/protect2.wav"
constexpr game::StrImm sound_items_protect3_wav {62643}; // "sound/items/protect3.wav"
constexpr game::StrImm sound_items_protect_wav {62641}; // "sound/items/protect.wav"
constexpr game::StrImm sound_shield_fadeout_wav {53443}; // "sound/shield/fadeout.wav"
constexpr game::StrImm sound_shield_hit_wav {53441}; // "sound/shield/hit.wav"
constexpr game::StrImm sound_shield_pickup_wav {53442}; // "sound/shield/pickup.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_random.qc:13
void random_pick_type (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::random_pick_type);
	float randItem;
	int pickup, ternary;
	// randItem = random();
	randItem = qbi::random ();
	// self.touch = powerup_touch;
	self.set (&qfields::touch, G->powerup_touch);
	// setsize(self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// void() pickup = randItem < 0.4 ? newitems_touch : powerup_touch;
	if (randItem < 0.400000006f)
	{
		ternary = G->newitems_touch.num ();
	}
	else
	{
		ternary = G->powerup_touch.num ();
	}
	pickup = ternary;
	// if(self.handtouch == itemTouch)
	if (self->handtouch == G->itemTouch)
	{
		// self.th_die = pickup;
		self.set (&qfields::th_die, game::Fn (pickup));
		// else
		// self.handtouch = pickup;
	}
	else
	{
		self.set (&qfields::handtouch, game::Fn (pickup));
		// if(randItem < 0.2)
	}
	if (randItem < 0.200000003f)
	{
		// self.noise = "shield/pickup.wav";
		self.set (&qfields::noise, qstr::shield_pickup_wav);
		// setmodel(self, "progs/shield.mdl");
		bi::setmodel (self, qstr::progs_shield_mdl);
		// self.netname = "Power Shield";
		self.set (&qfields::netname, qstr::power_shield);
		// self.vr_itemId = IID_SHIELD;
		self.set (&qfields::vr_itemId, qk::IID_SHIELD);
		// };
		return;
	}
	// else if(randItem < 0.4)
	if (randItem < 0.400000006f)
	{
		// self.noise = "belt/pickup.wav";
		self.set (&qfields::noise, qstr::belt_pickup_wav);
		// setmodel(self, "progs/beltup.mdl");
		bi::setmodel (self, qstr::progs_beltup_mdl);
		// self.netname = "Anti-Grav Belt";
		self.set (&qfields::netname, qstr::anti_grav_belt);
		// self.vr_itemId = IID_ANTIGRAV;
		self.set (&qfields::vr_itemId, qk::IID_ANTIGRAV);
		// };
		return;
	}
	// else if(randItem < 0.6)
	if (randItem < 0.600000024f)
	{
		// self.noise = "items/protect.wav";
		self.set (&qfields::noise, qstr::items_protect_wav);
		// setmodel(self, "progs/invulner.mdl");
		bi::setmodel (self, qstr::progs_invulner_mdl);
		// self.classname = "item_artifact_invulnerability";
		self.set (&qfields::classname, qstr::item_artifact_invulnerability);
		// self.netname = "Pentagram of Protection";
		self.set (&qfields::netname, qstr::pentagram_of_protection);
		// self.vr_itemId = IID_INVULNERABILITY;
		self.set (&qfields::vr_itemId, qk::IID_INVULNERABILITY);
		// };
		return;
	}
	// else if(randItem < 0.8)
	if (randItem < 0.800000012f)
	{
		// self.noise = "items/inv1.wav";
		self.set (&qfields::noise, qstr::items_inv1_wav);
		// setmodel(self, "progs/invisibl.mdl");
		bi::setmodel (self, qstr::progs_invisibl_mdl);
		// self.classname = "item_artifact_invisibility";
		self.set (&qfields::classname, qstr::item_artifact_invisibility);
		// self.netname = "Ring of Shadows";
		self.set (&qfields::netname, qstr::ring_of_shadows);
		// self.vr_itemId = IID_INVISIBILITY;
		self.set (&qfields::vr_itemId, qk::IID_INVISIBILITY);
		// };
		return;
	}
	// self.noise = "items/damage.wav";
	self.set (&qfields::noise, qstr::items_damage_wav);
	// setmodel(self, "progs/quaddama.mdl");
	bi::setmodel (self, qstr::progs_quaddama_mdl);
	// self.classname = "item_artifact_super_damage";
	self.set (&qfields::classname, qstr::item_artifact_super_damage);
	// self.netname = "Quad Damage";
	self.set (&qfields::netname, qstr::quad_damage);
	// self.vr_itemId = IID_QUAD;
	self.set (&qfields::vr_itemId, qk::IID_QUAD);
	// };
}

/*QUAKED item_random_powerup (0 .5 .8) (-16 -16 -24) (16 16 32)
The Random Box!

Contains a random powerup.
*/
// rogue_random.qc:80
void item_random_powerup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_random_powerup);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/beltup.mdl", "progs/p_shield.mdl", "progs/shield.mdl", "sound/belt/fadeout.wav") && VR_Has4("sound/belt/pickup.wav", "so
	t0 = qc::VR_Has4 (qstr::progs_beltup_mdl, qstr::progs_p_shield_mdl, qstr::progs_shield_mdl, qstr::sound_belt_fadeout_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_belt_pickup_wav,
		                              qstr::sound_belt_use_wav,
		                              qstr::sound_items_damage_wav,
		                              qstr::sound_items_damage2_wav);
	}
	t0 = ((t0 && F (OFS_RETURN)) &&
	      qc::VR_Has4 (qstr::sound_items_damage3_wav,
	                   qstr::sound_items_inv1_wav,
	                   qstr::sound_items_inv2_wav,
	                   qstr::sound_items_inv3_wav)) &&
	     qc::VR_Has4 (qstr::sound_items_protect_wav,
	                  qstr::sound_items_protect2_wav,
	                  qstr::sound_items_protect3_wav,
	                  qstr::sound_shield_fadeout_wav);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_shield_hit_wav, qstr::sound_shield_pickup_wav, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(!deathmatch && !vr_spawn_live) // VR: a map's in deathmatch only; the toolgun's anywhere
	if ((!G->deathmatch) && (!G->vr_spawn_live))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/shield.mdl");
	bi::precache_model (qstr::progs_shield_mdl);
	// precache_model("progs/p_shield.mdl");
	bi::precache_model (qstr::progs_p_shield_mdl);
	// precache_model("progs/beltup.mdl");
	bi::precache_model (qstr::progs_beltup_mdl);
	// precache_model("progs/invulner.mdl");
	bi::precache_model (qstr::progs_invulner_mdl);
	// precache_model("progs/invisibl.mdl");
	bi::precache_model (qstr::progs_invisibl_mdl);
	// precache_model("progs/quaddama.mdl");
	bi::precache_model (qstr::progs_quaddama_mdl);
	// precache_sound("items/inv1.wav");
	bi::precache_sound (qstr::items_inv1_wav);
	// precache_sound("items/inv2.wav");
	bi::precache_sound (qstr::items_inv2_wav);
	// precache_sound("items/inv3.wav");
	bi::precache_sound (qstr::items_inv3_wav);
	// precache_sound("items/protect.wav");
	bi::precache_sound (qstr::items_protect_wav);
	// precache_sound("items/protect2.wav");
	bi::precache_sound (qstr::items_protect2_wav);
	// precache_sound("items/protect3.wav");
	bi::precache_sound (qstr::items_protect3_wav);
	// precache_sound("items/damage.wav");
	bi::precache_sound (qstr::items_damage_wav);
	// precache_sound("items/damage2.wav");
	bi::precache_sound (qstr::items_damage2_wav);
	// precache_sound("items/damage3.wav");
	bi::precache_sound (qstr::items_damage3_wav);
	// precache_sound("belt/pickup.wav");
	bi::precache_sound (qstr::belt_pickup_wav);
	// precache_sound("belt/use.wav");
	bi::precache_sound (qstr::belt_use_wav);
	// precache_sound("belt/fadeout.wav");
	bi::precache_sound (qstr::belt_fadeout_wav);
	// precache_sound("shield/pickup.wav");
	bi::precache_sound (qstr::shield_pickup_wav);
	// precache_sound("shield/hit.wav");
	bi::precache_sound (qstr::shield_hit_wav);
	// precache_sound("shield/fadeout.wav");
	bi::precache_sound (qstr::shield_fadeout_wav);
	// random_pick_type();
	qc::random_pick_type (self);
	// StartItem();
	qc::StartItem (self);
	// };
}

// rogue_random.qc:120
void random_regen (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::random_regen);
	// random_pick_type();
	qc::random_pick_type (self);
	// SUB_regen();
	qc::SUB_regen (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void random_pick_type ()
{
	float* const qg = qcvm->globals;
	qc::random_pick_type (game::self ());
	QCPP_DONEG ();
}
void item_random_powerup ()
{
	float* const qg = qcvm->globals;
	qc::item_random_powerup (game::self ());
	QCPP_DONEG ();
}
void random_regen ()
{
	float* const qg = qcvm->globals;
	qc::random_regen (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
