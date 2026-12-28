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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int random_pick_type = 7994;
constexpr int item_random_powerup = 7995;
constexpr int random_regen = 7996;
constexpr int powerup_touch = 869;
constexpr int newitems_touch = 7929;
constexpr int itemTouch = 8334;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_random.qc:13
void random_pick_type (Ent self)
{
	QCPP_FN (random_pick_type);
	int ternary;
	float randItem = qbi::random ();
	self.set (&qfields::touch, game::Fn (fnum::powerup_touch));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	if (randItem < 0.400000006f)
	{
		ternary = game::Fn (fnum::newitems_touch).num ();
	}
	else
	{
		ternary = game::Fn (fnum::powerup_touch).num ();
	}
	int pickup = ternary;
	if (self->handtouch == game::Fn (fnum::itemTouch))
	{
		self.set (&qfields::th_die, game::Fn (pickup));
	}
	else
	{
		self.set (&qfields::handtouch, game::Fn (pickup));
	}
	if (randItem < 0.200000003f)
	{
		self.set (&qfields::noise, QS ("shield/pickup.wav"));
		bi::setmodel (self, QS ("progs/shield.mdl"));
		self.set (&qfields::netname, QS ("Power Shield"));
		self.set (&qfields::vr_itemId, qk::IID_SHIELD);
		return;
	}
	if (randItem < 0.400000006f)
	{
		self.set (&qfields::noise, QS ("belt/pickup.wav"));
		bi::setmodel (self, QS ("progs/beltup.mdl"));
		self.set (&qfields::netname, QS ("Anti-Grav Belt"));
		self.set (&qfields::vr_itemId, qk::IID_ANTIGRAV);
		return;
	}
	if (randItem < 0.600000024f)
	{
		self.set (&qfields::noise, QS ("items/protect.wav"));
		bi::setmodel (self, QS ("progs/invulner.mdl"));
		self.set (&qfields::classname, QS ("item_artifact_invulnerability"));
		self.set (&qfields::netname, QS ("Pentagram of Protection"));
		self.set (&qfields::vr_itemId, qk::IID_INVULNERABILITY);
		return;
	}
	if (randItem < 0.800000012f)
	{
		self.set (&qfields::noise, QS ("items/inv1.wav"));
		bi::setmodel (self, QS ("progs/invisibl.mdl"));
		self.set (&qfields::classname, QS ("item_artifact_invisibility"));
		self.set (&qfields::netname, QS ("Ring of Shadows"));
		self.set (&qfields::vr_itemId, qk::IID_INVISIBILITY);
		return;
	}
	self.set (&qfields::noise, QS ("items/damage.wav"));
	bi::setmodel (self, QS ("progs/quaddama.mdl"));
	self.set (&qfields::classname, QS ("item_artifact_super_damage"));
	self.set (&qfields::netname, QS ("Quad Damage"));
	self.set (&qfields::vr_itemId, qk::IID_QUAD);
}

/*QUAKED item_random_powerup (0 .5 .8) (-16 -16 -24) (16 16 32)
The Random Box!

Contains a random powerup.
*/
// rogue_random.qc:80
void item_random_powerup (Ent self)
{
	QCPP_FN (item_random_powerup);
	float t90;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/beltup.mdl", "progs/p_shield.mdl", "progs/shield.mdl", "sound/belt/fadeout.wav") && VR_Has4("sound/belt/pickup.wav", "so
	float t0 = qc::VR_Has4 (QS ("progs/beltup.mdl"),
	                        QS ("progs/p_shield.mdl"),
	                        QS ("progs/shield.mdl"),
	                        QS ("sound/belt/fadeout.wav"));
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (QS ("sound/belt/pickup.wav"),
		                              QS ("sound/belt/use.wav"),
		                              QS ("sound/items/damage.wav"),
		                              QS ("sound/items/damage2.wav"));
	}
	t0 = ((t0 && F (OFS_RETURN)) &&
	      qc::VR_Has4 (QS ("sound/items/damage3.wav"),
	                   QS ("sound/items/inv1.wav"),
	                   QS ("sound/items/inv2.wav"),
	                   QS ("sound/items/inv3.wav"))) &&
	     qc::VR_Has4 (QS ("sound/items/protect.wav"),
	                  QS ("sound/items/protect2.wav"),
	                  QS ("sound/items/protect3.wav"),
	                  QS ("sound/shield/fadeout.wav"));
	if (QI (t0))
	{
		t90 = qc::VR_Has4 (QS ("sound/shield/hit.wav"), QS ("sound/shield/pickup.wav"), QS (""), QS (""));
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && t90), QS ("Rogue"))))
	{
		return;
	}
	// VR: a map's in deathmatch only; the toolgun's anywhere
	if ((!G->deathmatch) && (!G->vr_spawn_live))
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (QS ("progs/shield.mdl"));
	bi::precache_model (QS ("progs/p_shield.mdl"));
	bi::precache_model (QS ("progs/beltup.mdl"));
	bi::precache_model (QS ("progs/invulner.mdl"));
	bi::precache_model (QS ("progs/invisibl.mdl"));
	bi::precache_model (QS ("progs/quaddama.mdl"));
	bi::precache_sound (QS ("items/inv1.wav"));
	bi::precache_sound (QS ("items/inv2.wav"));
	bi::precache_sound (QS ("items/inv3.wav"));
	bi::precache_sound (QS ("items/protect.wav"));
	bi::precache_sound (QS ("items/protect2.wav"));
	bi::precache_sound (QS ("items/protect3.wav"));
	bi::precache_sound (QS ("items/damage.wav"));
	bi::precache_sound (QS ("items/damage2.wav"));
	bi::precache_sound (QS ("items/damage3.wav"));
	bi::precache_sound (QS ("belt/pickup.wav"));
	bi::precache_sound (QS ("belt/use.wav"));
	bi::precache_sound (QS ("belt/fadeout.wav"));
	bi::precache_sound (QS ("shield/pickup.wav"));
	bi::precache_sound (QS ("shield/hit.wav"));
	bi::precache_sound (QS ("shield/fadeout.wav"));
	qc::random_pick_type (self);
	qc::StartItem (self);
}

// rogue_random.qc:120
void random_regen (Ent self)
{
	QCPP_FN (random_regen);
	qc::random_pick_type (self);
	qc::SUB_regen (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
