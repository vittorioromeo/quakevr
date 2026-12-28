// cu_item_backpack.cpp -- the game code of QuakeC's copper/cu_item_backpack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_backpack.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int velocity_z = 18;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_print_quant = 22041;
constexpr int cu_BackpackTouch = 22042;
constexpr int cu_BackpackAutoTouch = 22043;
constexpr int cu_item_backpack = 22044;
constexpr int cu_DropBackpack = 22045;
constexpr int cu_ItemDespawnBlink = 21960;
constexpr int cu_W_SelectBestWeapon = 22070;
constexpr int cu_W_SetCurrentAmmo = 22079;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_backpack.qc:20
void cu_print_quant (float cu_amt, game::Str cu_noun, Ent cu_to)
{
	QCPP_FN (cu_print_quant);
	if (cu_amt == 1.0f)
	{
		qc::sprint (cu_to, QS ("1 "));
		qc::sprint (cu_to, cu_noun);
		return;
	}
	int cu_s = bi::ftos (cu_amt).id ();
	qc::sprint (cu_to, game::Str (cu_s));
	qc::sprint (cu_to, QS (" "));
	qc::sprint (cu_to, cu_noun);
	qc::sprint (cu_to, QS ("s"));
}

// copper/cu_item_backpack.qc:43
void cu_BackpackTouch ()
{
	QCPP_FN (cu_BackpackTouch);
	const Ent self = game::self ();
	float cu_acount = F (77343); // (read before written on a path: the VM's slot)
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + self->ammo_shells);
	G->other.set (&qfields::ammo_nails, E (G->other)->ammo_nails + self->ammo_nails);
	G->other.set (&qfields::ammo_rockets, E (G->other)->ammo_rockets + self->ammo_rockets);
	G->other.set (&qfields::ammo_cells, E (G->other)->ammo_cells + self->ammo_cells);
	qc::cu_bound_ammo (G->other);
	qc::cu_armor_give (G->other, self->armorvalue, 0.0f, 0.0f);
	qc::sprint (G->other, QS ("You got "));
	if (self->items && ((float)((int)E (G->other)->items & (int)self->items) == 0.0f))
	{
		cu_acount = 1.0f;
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)self->items));
		qc::sprint (G->other, QS ("the "));
		qc::sprint (G->other, self->netname);
		qc::cu_W_BetterWeapon (G->other, self->items);
	}
	if (self->armorvalue != 0.0f)
	{
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		cu_acount = 1.0f;
		qc::sprint (G->other, game::Str (QI (bi::ftos (self->armorvalue).bits ())));
		qc::sprint (G->other, QS (" armor"));
	}
	if (self->ammo_shells != 0.0f)
	{
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		cu_acount = 2.0f;
		qc::cu_print_quant (self->ammo_shells, QS ("shell"), G->other);
	}
	if (self->ammo_nails != 0.0f)
	{
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		cu_acount = 2.0f;
		qc::cu_print_quant (self->ammo_nails, QS ("nail"), G->other);
	}
	if (self->ammo_rockets != 0.0f)
	{
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		cu_acount = 2.0f;
		qc::cu_print_quant (self->ammo_rockets, QS ("rocket"), G->other);
	}
	if (self->ammo_cells != 0.0f)
	{
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		cu_acount = 2.0f;
		qc::cu_print_quant (self->ammo_cells, QS ("cell"), G->other);
	}
	qc::sprint (G->other, QS ("\n"));
	if (self->healamount != 0.0f)
	{
		qc::cu_T_Heal (G->other, self->healamount, 0.0f);
	}
	if (QCPP_SEQ (self->classname, QS ("item_backpack")))
	{
		if (cu_acount == 2.0f)
		{
			qc::sound (G->other, qk::CHAN_ITEM, QS ("items/pack.wav"), 1.0f, qk::ATTN_NORM);
			// only got armor, play armor sound instead
		}
		else
		{
			qc::sound (G->other, qk::CHAN_ITEM, QS ("items/patch.wav"), 1.0f, qk::ATTN_NORM);
		}
	}
	else
	{
		qc::sound (G->other, qk::CHAN_ITEM, QS ("weapons/lock4.wav"), 1.0f, qk::ATTN_NORM);
	}
	qc::stuffcmd (G->other, QS ("bf\n"));
	if (((G->coop == 1.0f) && self->cu_buddy.bits () && (self->cu_buddy == G->other)) || !E (G->other)->weapon)
	{
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_W_SelectBestWeapon), G->other);
	}
	else
	{
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_W_SetCurrentAmmo), G->other);
	}
	qc::cu_ItemTouched ();
}

// copper/cu_item_backpack.qc:146
void cu_BackpackAutoTouch ()
{
	QCPP_FN (cu_BackpackAutoTouch);
	const Ent self = game::self ();
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		qc::sprint (G->other, QS ("You found a big backpack!\n"));
	}
	else
	{
		qc::sprint (G->other, QS ("You found a backpack\n"));
	}
	if ((E (G->other)->ammo_shells + self->ammo_shells) > qk::cu_MAX_AMMO_SHELLS)
	{
		self.set (&qfields::armorvalue,
		          self->armorvalue + ((E (G->other)->ammo_shells + self->ammo_shells) - qk::cu_MAX_AMMO_SHELLS));
		self.set (&qfields::ammo_shells, qk::cu_MAX_AMMO_SHELLS - E (G->other)->ammo_shells);
	}
	if ((E (G->other)->ammo_nails + self->ammo_nails) > qk::cu_MAX_AMMO_NAILS)
	{
		self.set (&qfields::armorvalue,
		          self->armorvalue +
		              qbi::ceil (((E (G->other)->ammo_nails + self->ammo_nails) - qk::cu_MAX_AMMO_NAILS) / 2.0f));
		self.set (&qfields::ammo_nails, qk::cu_MAX_AMMO_NAILS - E (G->other)->ammo_nails);
	}
	if ((E (G->other)->ammo_rockets + self->ammo_rockets) > qk::cu_MAX_AMMO_ROCKETS)
	{
		self.set (&qfields::armorvalue,
		          self->armorvalue + (((E (G->other)->ammo_rockets + self->ammo_rockets) - qk::cu_MAX_AMMO_ROCKETS) * 3.0f));
		self.set (&qfields::ammo_rockets, qk::cu_MAX_AMMO_ROCKETS - E (G->other)->ammo_rockets);
	}
	if ((E (G->other)->ammo_cells + self->ammo_cells) > qk::cu_MAX_AMMO_CELLS)
	{
		self.set (&qfields::armorvalue,
		          self->armorvalue + (((E (G->other)->ammo_cells + self->ammo_cells) - qk::cu_MAX_AMMO_CELLS) * 3.0f));
		self.set (&qfields::ammo_cells, qk::cu_MAX_AMMO_CELLS - E (G->other)->ammo_cells);
	}
	self.set (&qfields::armorvalue, qbi::floor (self->armorvalue / 2.0f));
	qc::cu_BackpackTouch ();
	if (self->wait > 0.0f)
	{
		self.set (&qfields::ammo_shells, qbi::floor ((3.0f * qbi::random ()) + 6.0f));
		self.set (&qfields::ammo_nails, qbi::floor ((5.0f * qbi::random ()) + 12.0f));
		if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
		{
			self.set (&qfields::ammo_shells, self->ammo_shells * 2.0f);
			self.set (&qfields::ammo_nails, self->ammo_nails * 2.0f);
			self.set (&qfields::ammo_rockets, 2.0f);
			self.set (&qfields::ammo_cells, 3.0f);
			self.set (&qfields::skin, 2.0f);
		}
		self.set (&qfields::armorvalue, 0.0f);
	}
}

/*cu:QUAKED item_backpack (0 .5 .5) (-16 -16 0) (16 16 40) BIG ? SUSPENDED -
A forgotten explorer's backpack. Grants a paltry sum of shells and nails (about half a small pack of each). Grants armor instead of any ammo the player already has maxed.

Flags:
"big" doubles shells and nails, adds 2 rockets and 4 cells, appears red
    
Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_backpack.qc:220
void cu_item_backpack (Ent self)
{
	QCPP_FN (cu_item_backpack);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/backpack.mdl"));
	// backpacks can play either of these
	qc::cu_precache_sound3 (QS ("items/pack.wav"));
	qc::cu_precache_sound3 (QS ("items/patch.wav"));
	bi::setmodel (self, QS ("progs/backpack.mdl"));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	self.set (&qfields::skin, 1.0f);
	self.set (&qfields::ammo_shells, qbi::floor ((3.0f * qbi::random ()) + 6.0f));
	self.set (&qfields::ammo_nails, qbi::floor ((5.0f * qbi::random ()) + 12.0f));
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::ammo_shells, self->ammo_shells * 2.0f);
		self.set (&qfields::ammo_nails, self->ammo_nails * 2.0f);
		self.set (&qfields::ammo_rockets, 2.0f);
		self.set (&qfields::ammo_cells, 3.0f);
		self.set (&qfields::skin, 2.0f);
	}
	self.set (&qfields::touch, game::Fn (fnum::cu_BackpackAutoTouch));
	qc::cu_StartItem (self);
}

// copper/cu_item_backpack.qc:255
void cu_DropBackpack (Ent self)
{
	QCPP_FN (cu_DropBackpack);
	if (!QI (((self->ammo_shells + self->ammo_nails) + self->ammo_rockets) + self->ammo_cells))
	{
		// nothing in it
		return;
	}
	int cu_item = bi::spawn ().ofs ();
	Ent (cu_item).set (&qfields::origin, self->origin - glm::vec3 (0.0f, 0.0f, 24.0f));
	if (G->coop != 1.0f)
	{
		Ent (cu_item).set (&qfields::items, self->weapon);
		if (E (cu_item)->items == qk::IT_AXE)
		{
			Ent (cu_item).set (&qfields::netname, G->cu_string_null);
		}
		else if (E (cu_item)->items == qk::IT_SHOTGUN)
		{
			Ent (cu_item).set (&qfields::netname, QS ("Shotgun"));
		}
		else if (E (cu_item)->items == qk::IT_SUPER_SHOTGUN)
		{
			Ent (cu_item).set (&qfields::netname, QS ("Double-Barrelled Shotgun"));
		}
		else if (E (cu_item)->items == qk::IT_NAILGUN)
		{
			Ent (cu_item).set (&qfields::netname, QS ("Nailgun"));
		}
		else if (E (cu_item)->items == qk::IT_SUPER_NAILGUN)
		{
			Ent (cu_item).set (&qfields::netname, QS ("Perforator"));
		}
		else if (E (cu_item)->items == qk::IT_GRENADE_LAUNCHER)
		{
			Ent (cu_item).set (&qfields::netname, QS ("Grenade Launcher"));
		}
		else if (E (cu_item)->items == qk::IT_ROCKET_LAUNCHER)
		{
			Ent (cu_item).set (&qfields::netname, QS ("Rocket Launcher"));
		}
		else if (E (cu_item)->items == qk::IT_LIGHTNING)
		{
			Ent (cu_item).set (&qfields::netname, QS ("Thunderbolt"));
		}
		else
		{
			Ent (cu_item).set (&qfields::netname, G->cu_string_null);
		}
	}
	if (G->coop == 1.0f)
	{
		self.set (&qfields::ammo_shells, qbi::floor (self->ammo_shells / 2.0f));
		self.set (&qfields::ammo_nails, qbi::floor (self->ammo_nails / 2.0f));
	}
	Ent (cu_item).set (&qfields::ammo_shells, self->ammo_shells);
	Ent (cu_item).set (&qfields::ammo_nails, self->ammo_nails);
	Ent (cu_item).set (&qfields::ammo_rockets, self->ammo_rockets);
	Ent (cu_item).set (&qfields::ammo_cells, self->ammo_cells);
	QSETF (cu_item, fld::velocity_z, 791607, 300.0f);
	QSETF (cu_item, fld::velocity_x, 791612, -100.0f + (qbi::random () * 200.0f));
	QSETF (cu_item, fld::velocity_y, 791617, -100.0f + (qbi::random () * 200.0f));
	Ent (cu_item).set (&qfields::flags, qk::FL_ITEM);
	Ent (cu_item).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (cu_item).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::setmodel (Ent (cu_item), QS ("progs/backpack.mdl"));
	bi::setsize (Ent (cu_item), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	Ent (cu_item).set (&qfields::touch, game::Fn (fnum::cu_BackpackTouch));
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		Ent (cu_item).set (&qfields::colormap, self->colormap);
		Ent (cu_item).set (&qfields::skin, 3.0f);
		if (G->coop == 1.0f)
		{
			Ent (cu_item).set (&qfields::cu_buddy, self);
			return;
		}
		// remove after 2 minutes
	}
	Ent (cu_item).set (&qfields::nextthink, G->time + 116.0f);
	// blink 4 times
	Ent (cu_item).set (&qfields::think, game::Fn (fnum::cu_ItemDespawnBlink));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
