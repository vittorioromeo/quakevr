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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int newitems_touch = 7929;
constexpr int item_powerup_shield = 7930;
constexpr int item_powerup_belt = 7931;
constexpr int SUB_regen = 792;
constexpr int random_regen = 7996;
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
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::item_sphere))
	{
		if (qc::VR_ItemUtil_EntHasItem (G->other, qk::IID_V_SPHERE) != 0.0f)
		{
			return;
		}
		// (itemTouch fires its targets: Rogue's own call here fired them a second time)
	}
	G->item_taken = 1.0f;
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, self->netname);
	qc::sprint (G->other, qstr::nl);
	if (G->deathmatch != 0.0f)
	{
		if (QCPP_SEQ (self->classname, qstr::item_random_powerup))
		{
			self.set (&qfields::nextthink, G->time + 60.0f);
			self.set (&qfields::think, game::Fn (fnum::random_regen));
		}
		else if (QCPP_SEQ (self->classname, qstr::item_sphere))
		{
			self.set (&qfields::mdl, self->model);
			self.set (&qfields::nextthink, G->time + 180.0f);
			self.set (&qfields::think, game::Fn (fnum::SUB_regen));
		}
		else
		{
			self.set (&qfields::mdl, self->model);
			self.set (&qfields::nextthink, G->time + 60.0f);
			self.set (&qfields::think, game::Fn (fnum::SUB_regen));
		}
	}
	qc::sound (G->other, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, qstr::bf_nl);
	self.set (&qfields::solid, qk::SOLID_NOT);
	if (QI (QCPP_SNE (self->classname, qstr::item_sphere)))
	{
		qc::VR_ItemUtil_EntAddItem (G->other, self->vr_itemId);
	}
	self.set (&qfields::model, G->string_null);
	if (QCPP_SEQ (self->netname, qstr::power_shield))
	{
		G->other.set (&qfields::shield_time, 1.0f);
		G->other.set (&qfields::shield_finished, G->time + 30.0f);
		return;
	}
	if (QCPP_SEQ (self->netname, qstr::anti_grav_belt))
	{
		G->other.set (&qfields::antigrav_time, 1.0f);
		G->other.set (&qfields::antigrav_finished, G->time + 45.0f);
		G->other.set (&qfields::gravity, 0.25f);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::item_sphere))
	{
		qc::VR_ItemUtil_EntAddItem (G->other, qk::IID_V_SPHERE);
		qc::sphere_spawn (self);
	}
}

/*QUAKED item_powerup_shield (0 .5 .8) (-16 -16 -24) (16 16 32)
The shield upgrade
*/
// rogue_newitems.qc:83
void item_powerup_shield (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_powerup_shield);
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/p_shield.mdl", "progs/shield.mdl", "sound/shield/fadeout.wav", "sound/shield/hit.wav") && VR_Has4("sound/shield/pickup.w
	float t0 = qc::VR_Has4 (qstr::progs_p_shield_mdl,
	                        qstr::progs_shield_mdl,
	                        qstr::sound_shield_fadeout_wav,
	                        qstr::sound_shield_hit_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_shield_pickup_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue)))
	{
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::newitems_touch));
	bi::precache_model (qstr::progs_shield_mdl);
	bi::precache_model (qstr::progs_p_shield_mdl);
	bi::precache_sound (qstr::shield_pickup_wav);
	bi::precache_sound (qstr::shield_hit_wav);
	bi::precache_sound (qstr::shield_fadeout_wav);
	self.set (&qfields::noise, qstr::shield_pickup_wav);
	bi::setmodel (self, qstr::progs_shield_mdl);
	self.set (&qfields::netname, qstr::power_shield);
	self.set (&qfields::vr_itemId, qk::IID_SHIELD);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
}

/*QUAKED item_powerup_belt (0 .5 .8) (-16 -16 -24) (16 16 32)
The anti-grav belt
*/
// rogue_newitems.qc:105
void item_powerup_belt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_powerup_belt);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_beltup_mdl,
	                                                qstr::sound_belt_fadeout_wav,
	                                                qstr::sound_belt_pickup_wav,
	                                                qstr::sound_belt_use_wav),
	                                   qstr::rogue)))
	{
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::newitems_touch));
	bi::precache_model (qstr::progs_beltup_mdl);
	bi::precache_sound (qstr::belt_pickup_wav);
	bi::precache_sound (qstr::belt_use_wav);
	bi::precache_sound (qstr::belt_fadeout_wav);
	self.set (&qfields::noise, qstr::belt_pickup_wav);
	bi::setmodel (self, qstr::progs_beltup_mdl);
	self.set (&qfields::netname, qstr::anti_grav_belt);
	self.set (&qfields::vr_itemId, qk::IID_ANTIGRAV);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
