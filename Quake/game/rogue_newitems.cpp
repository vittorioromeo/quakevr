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
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_newitems.qc:6
void newitems_touch (Ent self)
{
	QCPP_FN (newitems_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->classname, QS ("item_sphere")))
	{
		if (qc::VR_ItemUtil_EntHasItem (G->other, qk::IID_V_SPHERE) != 0.0f)
		{
			return;
		}
		// (itemTouch fires its targets: Rogue's own call here fired them a second time)
	}
	G->item_taken = 1.0f;
	qc::sprint (G->other, QS ("You got the "));
	qc::sprint (G->other, self->netname);
	qc::sprint (G->other, QS ("\n"));
	if (G->deathmatch != 0.0f)
	{
		if (QCPP_SEQ (self->classname, QS ("item_random_powerup")))
		{
			self.set (&qfields::nextthink, G->time + 60.0f);
			self.set (&qfields::think, game::Fn (fnum::random_regen));
		}
		else if (QCPP_SEQ (self->classname, QS ("item_sphere")))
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
	qc::stuffcmd (G->other, QS ("bf\n"));
	self.set (&qfields::solid, qk::SOLID_NOT);
	if (QI (QCPP_SNE (self->classname, QS ("item_sphere"))))
	{
		qc::VR_ItemUtil_EntAddItem (G->other, self->vr_itemId);
	}
	self.set (&qfields::model, G->string_null);
	if (QCPP_SEQ (self->netname, QS ("Power Shield")))
	{
		G->other.set (&qfields::shield_time, 1.0f);
		G->other.set (&qfields::shield_finished, G->time + 30.0f);
		return;
	}
	if (QCPP_SEQ (self->netname, QS ("Anti-Grav Belt")))
	{
		G->other.set (&qfields::antigrav_time, 1.0f);
		G->other.set (&qfields::antigrav_finished, G->time + 45.0f);
		G->other.set (&qfields::gravity, 0.25f);
		return;
	}
	if (QCPP_SEQ (self->classname, QS ("item_sphere")))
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
	QCPP_FN (item_powerup_shield);
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/p_shield.mdl", "progs/shield.mdl", "sound/shield/fadeout.wav", "sound/shield/hit.wav") && VR_Has4("sound/shield/pickup.w
	float t0 = qc::VR_Has4 (QS ("progs/p_shield.mdl"),
	                        QS ("progs/shield.mdl"),
	                        QS ("sound/shield/fadeout.wav"),
	                        QS ("sound/shield/hit.wav"));
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (QS ("sound/shield/pickup.wav"), QS (""), QS (""), QS (""));
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), QS ("Rogue"))))
	{
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::newitems_touch));
	bi::precache_model (QS ("progs/shield.mdl"));
	bi::precache_model (QS ("progs/p_shield.mdl"));
	bi::precache_sound (QS ("shield/pickup.wav"));
	bi::precache_sound (QS ("shield/hit.wav"));
	bi::precache_sound (QS ("shield/fadeout.wav"));
	self.set (&qfields::noise, QS ("shield/pickup.wav"));
	bi::setmodel (self, QS ("progs/shield.mdl"));
	self.set (&qfields::netname, QS ("Power Shield"));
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
	QCPP_FN (item_powerup_belt);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (QS ("progs/beltup.mdl"),
	                                                QS ("sound/belt/fadeout.wav"),
	                                                QS ("sound/belt/pickup.wav"),
	                                                QS ("sound/belt/use.wav")),
	                                   QS ("Rogue"))))
	{
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::newitems_touch));
	bi::precache_model (QS ("progs/beltup.mdl"));
	bi::precache_sound (QS ("belt/pickup.wav"));
	bi::precache_sound (QS ("belt/use.wav"));
	bi::precache_sound (QS ("belt/fadeout.wav"));
	self.set (&qfields::noise, QS ("belt/pickup.wav"));
	bi::setmodel (self, QS ("progs/beltup.mdl"));
	self.set (&qfields::netname, QS ("Anti-Grav Belt"));
	self.set (&qfields::vr_itemId, qk::IID_ANTIGRAV);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
