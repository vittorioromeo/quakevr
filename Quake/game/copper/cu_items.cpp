// cu_items.cpp -- the game code of QuakeC's copper/cu_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_items.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int count = 527;
constexpr int angles_y = 20;
constexpr int origin_z = 12;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_ItemFall = 21955;
constexpr int cu_ItemUse = 21956;
constexpr int cu_ItemPiff = 21957;
constexpr int cu_ItemSpawn = 21958;
constexpr int cu_SUB_regen = 21959;
constexpr int cu_ItemDespawnBlink = 21960;
constexpr int cu_ItemPrespawnFlicker = 21961;
constexpr int cu_ItemPrespawn = 21962;
constexpr int cu_ItemTouched = 21963;
constexpr int cu_ItemRotateAndSize = 21964;
constexpr int cu_ItemDrop = 21965;
constexpr int cu_ItemPlace = 21966;
constexpr int cu_StartItem = 21968;
constexpr int cu_target_drop_do = 21969;
constexpr int cu_target_drop_use = 21970;
constexpr int cu_target_drop = 21971;
constexpr int cu_target_items_setweapon = 21972;
constexpr int cu_target_items_giveinv_min = 21973;
constexpr int cu_target_items_giveinv = 21974;
constexpr int cu_target_items_testinv = 21975;
constexpr int cu_target_items_takeinv = 21976;
constexpr int cu_target_items_setinv = 21977;
constexpr int cu_target_items_use = 21978;
constexpr int cu_target_items = 21979;
constexpr int cu_target_give = 21980;
constexpr int cu_trigger_inventory = 21981;
constexpr int cu_SUB_Remove = 21829;
constexpr int cu_W_ResetWeaponState = 22080;
constexpr int cu_trigger_multiple = 22421;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm fell_out_of_level_at {75720}; // " fell out of level at "
constexpr game::StrImm had_their_life_removed {75724}; // "had their life removed"
constexpr game::StrImm item {75721}; // "item"
constexpr game::StrImm item_key1 {56869}; // "item_key1"
constexpr game::StrImm item_key2 {56870}; // "item_key2"
constexpr game::StrImm item_sigil {53882}; // "item_sigil"
constexpr game::StrImm items_itembk2_wav {53877}; // "items/itembk2.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm trigger_inventory_is_deprecated_use_an {
    75726}; // "trigger_inventory is deprecated; use an ALL_CLIENTS trigg..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_items.qc:36
void cu_ItemFall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemFall);
	if (!QI ((float)((int)self->flags & (int)qk::FL_ITEM)))
	{
		return;
	}
	float t0 = self->flags;
	self.set (&qfields::flags, t0 - (float)((int)t0 & (int)qk::FL_ONGROUND));
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 1.0f));
	t0 = self->spawnflags;
	self.set (&qfields::spawnflags, t0 - (float)((int)t0 & (int)qk::cu_ITEM_SUSPENDED));
}

// copper/cu_items.qc:57
void cu_ItemUse (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemUse);
	if (self->wait > 0.0f)
	{
		self.set (&qfields::wait, 0.0f);
		// if nextthink is in the future, don't respawn again
		self.set (&qfields::think, game::Fn (fnum::cu_SUB_Remove));
		return;
	}
	self.set (&qfields::alpha, 1.0f);
	qc::cu_ItemSpawn (self);
}

// copper/cu_items.qc:76
void cu_ItemPiff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemPiff);
	glm::vec3 cu_org = qc::cu_BoundsCenter (self);
	cu_org.z = self->absmin.z + 12.0f;
	// if (self.items & (cu_IT_POWERUPS | cu_IT_WEAPONS | cu_IT_KEY1 | cu_IT_KEY2))
	if ((float)((int)self->items & (int)8261759.0f) != 0.0f)
	{
		cu_org.z = cu_org.z + 20.0f;
	}
	bi::particle (cu_org, glm::vec3 (8.0f, 8.0f, 0.0f), 8.0f, 16.0f);
	bi::particle (cu_org, glm::vec3 (8.0f, -8.0f, 0.0f), 8.0f, 16.0f);
	bi::particle (cu_org, glm::vec3 (-8.0f, 8.0f, 0.0f), 8.0f, 16.0f);
	bi::particle (cu_org, glm::vec3 (-8.0f, -8.0f, 0.0f), 8.0f, 16.0f);
	// play respawn sound
	qc::sound (self, qk::CHAN_VOICE, qstr::items_itembk2_wav, 1.0f, qk::ATTN_NORM);
}

// copper/cu_items.qc:96
void cu_ItemSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemSpawn);
	if (self->solid == qk::SOLID_TRIGGER)
	{
		// already spawned
		return;
	}
	// restore original model
	self.set (&qfields::model, self->wad);
	// allow it to be touched again
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setorigin (self, self->origin);
	qc::cu_ItemPiff (self);
	if (self->wait != 0.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_ItemUse));
	}
}

// copper/cu_items.qc:116
void cu_SUB_regen (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_regen);
	qc::cu_ItemSpawn (self);
}

// copper/cu_items.qc:124
void cu_ItemDespawnBlink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemDespawnBlink);
	self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
	if (self->cu_cnt == 10.0f)
	{
		qc::cu_SUB_Remove (self);
		return;
	}
	if (self->alpha == 1.0f)
	{
		self.set (&qfields::alpha, 0.25f);
	}
	else
	{
		self.set (&qfields::alpha, 1.0f);
	}
	self.set (&qfields::nextthink, G->time + 0.25f);
}

// copper/cu_items.qc:144
void cu_ItemPrespawnFlicker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemPrespawnFlicker);
	if (G->time >= self->cu_attack_finished)
	{
		self.set (&qfields::alpha, 1.0f);
		qc::cu_ItemSpawn (self);
		return;
	}
	self.set (&qfields::alpha, 0.5f - qc::cu_mod (self->cu_attack_finished - G->time, 0.5f));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// copper/cu_items.qc:165
void cu_ItemPrespawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemPrespawn);
	// restore original model
	self.set (&qfields::model, self->wad);
	bi::setorigin (self, self->origin);
	self.set (&qfields::think, game::Fn (fnum::cu_ItemPrespawnFlicker));
	qc::cu_ItemPrespawnFlicker (self);
}

// copper/cu_items.qc:179
void cu_ItemTouched ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemTouched);
	const Ent self = game::self ();
	if (self->wait > 0.0f)
	{
		self.set (&qfields::alpha, 0.200000003f);
		self.set (&qfields::solid, qk::SOLID_NOT);
		self.set (&qfields::think, game::Fn (fnum::cu_ItemPrespawn));
		self.set (&qfields::cu_attack_finished, G->time + self->wait);
		self.set (&qfields::nextthink, self->cu_attack_finished - 2.45000005f);
		// maintain old respawn hacks
	}
	else
	{
		if ((self->wait < 0.0f) || (self->use == game::Fn (fnum::cu_ItemSpawn)) ||
		    (self->use == game::Fn (fnum::cu_SUB_regen)))
		{
			self.set (&qfields::model, G->cu_string_null);
			self.set (&qfields::solid, qk::SOLID_NOT);
			if (self->use != game::Fn (fnum::cu_SUB_regen))
			{
				self.set (&qfields::use, game::Fn (fnum::cu_ItemUse));
			}
		}
		else
		{
			qc::cu_SUB_RemoveSoon (self);
		}
	}
	qc::cu_playercount_convert (self, fld::count);
	// only respawn 'count' more times
	if (self->count > 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
		if (self->count == 0.0f)
		{
			// can't remove during c touch/movement code
			qc::cu_SUB_RemoveSoon (self);
		}
	}
	G->cu_activator = G->other;
	qc::cu_SUB_UseTargets ();
}

// copper/cu_items.qc:226
void cu_ItemRotateAndSize (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemRotateAndSize);
	glm::vec3 cu_expand = QV (77337); // (read before written on a path: the VM's slot)
	if (qvne (self->mins, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// not a silly corner-bbox item
		return;
	}
	if (self->ideal_yaw != 0.0f)
	{
		QSETF (self, fld::angles_y, 788386, qc::cu_crandom () * 90.0f);
	}
	glm::vec3 cu_offset = glm::vec3 (16.0f, 16.0f, 0.0f);
	bi::setorigin (self, self->origin + cu_offset);
	bi::setsize (self, (self->mins - cu_offset) - cu_expand, (self->maxs - cu_offset) + cu_expand);
}

// copper/cu_items.qc:291
void cu_ItemDrop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemDrop);
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (self, fld::origin_z, 788411, self->origin.z + 6.0f);
	float cu_oldz = self->origin.z;
	if (!QI (bi::droptofloor ()))
	{
		qc::cu_dprint4 (self->classname, qstr::fell_out_of_level_at, Str (QI (bi::vtos (self->origin).bits ())), qstr::nl);
		if (QCPP_SEQ (self->classname, qstr::item_sigil) || QCPP_SEQ (self->classname, qstr::item_key1) ||
		    QCPP_SEQ (self->classname, qstr::item_key2))
		{
			QSETF (self, fld::origin_z, 788435, cu_oldz);
			// relink
			bi::setorigin (self, self->origin);
			return;
		}
		bi::remove (self);
	}
}

// copper/cu_items.qc:320
void cu_ItemPlace (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ItemPlace);
	// make extra wide
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_ITEM));
	if (qc::cu_SUB_VerifyTriggerable (self) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
		self.set (&qfields::model, G->cu_string_null);
		self.set (&qfields::use, game::Fn (fnum::cu_ItemSpawn));
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
		qc::cu_SUB_ChangeModel (self, self->wad);
		// map hack back compat
		if (self->use != game::Fn (fnum::cu_SUB_regen))
		{
			self.set (&qfields::use, game::Fn (fnum::cu_ItemUse));
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_SUSPENDED) != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	}
	else
	{
		qc::cu_ItemDrop (self);
		// must do this after item_drop, droptofloor is picky about the weird things we do
	}
	qc::cu_ItemRotateAndSize (self);
}

// copper/cu_items.qc:360
void cu_StartItem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_StartItem);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SNOT (self->cu_type))
	{
		self.set (&qfields::cu_type, qstr::item);
	}
	// so it can be restored on respawn
	self.set (&qfields::wad, self->model);
	self.set (&qfields::model, G->cu_string_null);
	// spread thinks to not ram quake to death with sub_verifytriggerable checks
	self.set (&qfields::nextthink, (G->time + 0.200000003f) + (qbi::random () * 0.100000001f));
	self.set (&qfields::think, game::Fn (fnum::cu_ItemPlace));
	float t0 = (self->ammo_shells * qk::cu_DEBUG_DMG_PER_SHELL) + (self->ammo_cells * qk::cu_DEBUG_DMG_PER_CELL);
	G->cu_ammo_total = G->cu_ammo_total + (t0 + (self->ammo_nails * qk::cu_DEBUG_DMG_PER_NAIL));
	G->cu_num_rockets = G->cu_num_rockets + self->ammo_rockets;
}

// copper/cu_items.qc:392
void cu_target_drop_do (Str cu_tname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_drop_do);
	int cu_t;
	if (QCPP_SEQ (cu_tname, G->cu_string_null))
	{
		return;
	}
	cu_t = G->world.ofs ();
	do
	{
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::targetname, cu_tname).ofs ();
		if (!cu_t)
		{
			return;
		}
		if (!QI ((float)((int)E (cu_t)->flags & (int)qk::FL_ITEM)))
		{
		}
		else
		{
			qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_ItemFall), Ent (cu_t));
		}
	} while (cu_t);
}

// copper/cu_items.qc:409
void cu_target_drop_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_drop_use);
	const Ent self = game::self ();
	qc::cu_target_drop_do (Str (QI (self->target.bits ())));
	qc::cu_target_drop_do (Str (QI (self->cu_target2.bits ())));
	qc::cu_target_drop_do (Str (QI (self->cu_target3.bits ())));
	qc::cu_target_drop_do (Str (QI (self->cu_target4.bits ())));
}

/*cu:QUAKED target_drop (0.75 0.25 0) (-16 -16 -16) (16 16 16) ?
Causes all targeted items which are SUSPENDED to drop when triggered.
*/
// copper/cu_items.qc:430
void cu_target_drop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_drop);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::cu_target_drop_use));
}

// copper/cu_items.qc:496
void cu_target_items_setweapon (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items_setweapon);
	int cu_tgi = G->self.ofs ();
	G->self = cu_e;
	if (E (cu_tgi)->weapon != 0.0f)
	{
		qc::cu_W_Select (game::self (), E (cu_tgi)->weapon);
	}
	if (!QI ((float)((int)E (G->self)->weapon & (int)E (G->self)->items)))
	{
		qc::cu_W_SelectBestWeapon (game::self ());
	}
	G->self = Ent (cu_tgi);
}

// copper/cu_items.qc:509
void cu_target_items_giveinv_min (Ent self, Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items_giveinv_min);
	if (self->health && (self->health > E (cu_e)->health))
	{
		qc::cu_T_Heal (cu_e, self->health - E (cu_e)->health, 1.0f);
	}
	float cu_arm = qc::cu_zeroconvert (self->armorvalue);
	if (cu_arm > E (cu_e)->armorvalue)
	{
		qc::cu_armor_give (cu_e, cu_arm, self->armortype, 1.0f);
	}
	if (self->ammo_shells != 0.0f)
	{
		float t90 = qc::cu_zeroconvert (self->ammo_shells);
		cu_e.set (&qfields::ammo_shells, qc::cu_max (E (cu_e)->ammo_shells, t90));
	}
	if (self->ammo_nails != 0.0f)
	{
		float t92 = qc::cu_zeroconvert (self->ammo_nails);
		cu_e.set (&qfields::ammo_nails, qc::cu_max (E (cu_e)->ammo_nails, t92));
	}
	if (self->ammo_rockets != 0.0f)
	{
		float t94 = qc::cu_zeroconvert (self->ammo_rockets);
		cu_e.set (&qfields::ammo_rockets, qc::cu_max (E (cu_e)->ammo_rockets, t94));
	}
	if (self->ammo_cells != 0.0f)
	{
		float t96 = qc::cu_zeroconvert (self->ammo_cells);
		cu_e.set (&qfields::ammo_cells, qc::cu_max (E (cu_e)->ammo_cells, t96));
	}
}

// copper/cu_items.qc:524
void cu_target_items_giveinv (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items_giveinv);
	const Ent self = game::self ();
	if ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_TGTITEMS_MIN) != 0.0f)
	{
		qc::cu_target_items_giveinv_min (self, cu_e);
	}
	else
	{
		if (self->health != 0.0f)
		{
			qc::cu_T_Heal (cu_e, self->health, 1.0f);
		}
		if (self->armorvalue != 0.0f)
		{
			float t90 = qc::cu_zeroconvert (self->armorvalue);
			qc::cu_armor_give (cu_e, t90, self->armortype, 0.0f);
		}
		if (self->ammo_shells != 0.0f)
		{
			float t91 = qc::cu_zeroconvert (self->ammo_shells);
			cu_e.set (&qfields::ammo_shells, E (cu_e)->ammo_shells + t91);
		}
		if (self->ammo_nails != 0.0f)
		{
			float t92 = qc::cu_zeroconvert (self->ammo_nails);
			cu_e.set (&qfields::ammo_nails, E (cu_e)->ammo_nails + t92);
		}
		if (self->ammo_rockets != 0.0f)
		{
			float t93 = qc::cu_zeroconvert (self->ammo_rockets);
			cu_e.set (&qfields::ammo_rockets, E (cu_e)->ammo_rockets + t93);
		}
		if (self->ammo_cells != 0.0f)
		{
			float t94 = qc::cu_zeroconvert (self->ammo_cells);
			cu_e.set (&qfields::ammo_cells, E (cu_e)->ammo_cells + t94);
		}
	}
	qc::cu_bound_ammo (cu_e);
	if (self->cu_jump_flag != 0.0f)
	{
		float t95 = qc::cu_zeroconvert (self->cu_jump_flag);
		G->serverflags = (float)((int)G->serverflags | (int)t95);
	}
	if (self->items != 0.0f)
	{
		float cu_it = qc::cu_zeroconvert (self->items);
		if ((float)((int)cu_it & (int)qk::cu_IT_WEAPONS) != 0.0f)
		{
			cu_e.set (&qfields::items, (float)((int)E (cu_e)->items | (int)(float)((int)cu_it & (int)qk::cu_IT_WEAPONS)));
		}
		if ((float)((int)cu_it & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			qc::cu_powerup_invisibility (cu_e, self->cu_length);
		}
		if ((float)((int)cu_it & (int)qk::IT_INVULNERABILITY) != 0.0f)
		{
			qc::cu_powerup_invulnerability (cu_e, self->cu_length);
		}
		if ((float)((int)cu_it & (int)qk::IT_SUIT) != 0.0f)
		{
			qc::cu_powerup_envirosuit (cu_e, self->cu_length);
		}
		if ((float)((int)cu_it & (int)qk::IT_QUAD) != 0.0f)
		{
			qc::cu_powerup_super_damage (cu_e, self->cu_length);
		}
		if ((float)((int)cu_it & (int)qk::IT_KEY1) != 0.0f)
		{
			qc::cu_key_give_silver (cu_e);
		}
		if ((float)((int)cu_it & (int)qk::IT_KEY2) != 0.0f)
		{
			qc::cu_key_give_gold (cu_e);
		}
		qc::cu_target_items_setweapon (cu_e);
	}
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_W_ResetWeaponState), cu_e);
}

// copper/cu_items.qc:575
float cu_target_items_testinv (Ent self, Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items_testinv);
	if (self->health > 0.0f && self->health > E (cu_e)->health)
	{
		return 0.0f;
	}
	if (self->armorvalue && (self->armorvalue > E (cu_e)->armorvalue))
	{
		return 0.0f;
	}
	if (self->armortype && (self->armortype > E (cu_e)->armortype))
	{
		return 0.0f;
	}
	if (self->cu_jump_flag != 0.0f)
	{
		float cu_sf = qc::cu_zeroconvert (self->cu_jump_flag);
		if ((float)((int)cu_sf & (int)G->serverflags) != cu_sf)
		{
			return 0.0f;
		}
	}
	if (self->ammo_shells && (self->ammo_shells > E (cu_e)->ammo_shells))
	{
		return 0.0f;
	}
	if (self->ammo_nails && (self->ammo_nails > E (cu_e)->ammo_nails))
	{
		return 0.0f;
	}
	if (self->ammo_rockets && (self->ammo_rockets > E (cu_e)->ammo_rockets))
	{
		return 0.0f;
	}
	if (self->ammo_cells && (self->ammo_cells > E (cu_e)->ammo_cells))
	{
		return 0.0f;
	}
	if (self->items != 0.0f)
	{
		float cu_it = qc::cu_zeroconvert (self->items);
		if ((float)((int)cu_it & (int)E (cu_e)->items) != cu_it)
		{
			return 0.0f;
		}
	}
	return 1.0f;
}

// copper/cu_items.qc:602
float cu_target_items_takeinv (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items_takeinv);
	float t0;
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWN_TGTITEMS_MIN)))
	{
		if (!QI (qc::cu_target_items_testinv (game::self (), cu_e)))
		{
			return 0.0f;
		}
	}
	if (E (G->self)->armorvalue != 0.0f)
	{
		cu_e.set (&qfields::armorvalue, qc::cu_max (0.0f, E (cu_e)->armorvalue - E (G->self)->armorvalue));
		qc::cu_armor_set_type (cu_e);
	}
	if (E (G->self)->health > 0.0f)
	{
		// cu_T_Damage(cu_e, self, cu_activator, cu_min(cu_e.health, self.health), cu_DMGTYPE_SCRIPT | cu_DMGTYPE_NOARMOR);
		float t90 = qc::cu_min (E (cu_e)->health, E (G->self)->health);
		qc::cu_T_Damage (cu_e, G->self, G->cu_activator, t90, 2052.0f);
		if (E (cu_e)->health <= 0.0f)
		{
			return 0.0f;
		}
	}
	if (E (G->self)->cu_jump_flag != 0.0f)
	{
		float cu_sf = qc::cu_zeroconvert (E (G->self)->cu_jump_flag);
		G->serverflags = qc::cu_not (G->serverflags, cu_sf);
	}
	if (E (G->self)->ammo_shells != 0.0f)
	{
		t0 = E (cu_e)->ammo_shells;
		cu_e.set (&qfields::ammo_shells, qc::cu_max (0.0f, t0 - qc::cu_zeroconvert (E (G->self)->ammo_shells)));
	}
	if (E (G->self)->ammo_nails != 0.0f)
	{
		t0 = E (cu_e)->ammo_nails;
		cu_e.set (&qfields::ammo_nails, qc::cu_max (0.0f, t0 - qc::cu_zeroconvert (E (G->self)->ammo_nails)));
	}
	if (E (G->self)->ammo_rockets != 0.0f)
	{
		t0 = E (cu_e)->ammo_rockets;
		cu_e.set (&qfields::ammo_rockets, qc::cu_max (0.0f, t0 - qc::cu_zeroconvert (E (G->self)->ammo_rockets)));
	}
	if (E (G->self)->ammo_cells != 0.0f)
	{
		t0 = E (cu_e)->ammo_cells;
		cu_e.set (&qfields::ammo_cells, qc::cu_max (0.0f, t0 - qc::cu_zeroconvert (E (G->self)->ammo_cells)));
	}
	if (E (G->self)->items != 0.0f)
	{
		float cu_it = qc::cu_zeroconvert (E (G->self)->items);
		if ((float)((int)cu_it & (int)qk::cu_IT_WEAPONS) != 0.0f)
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, (float)((int)cu_it & (int)qk::cu_IT_WEAPONS)));
		}
		if ((float)((int)cu_it & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, (float)((int)cu_it & (int)qk::IT_INVISIBILITY)));
			cu_e.set (&qfields::cu_invisible_finished, 0.0f);
			cu_e.set (&qfields::cu_invisible_time, 0.0f);
		}
		if ((float)((int)cu_it & (int)qk::IT_INVULNERABILITY) != 0.0f)
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, (float)((int)cu_it & (int)qk::IT_INVULNERABILITY)));
			cu_e.set (&qfields::cu_invincible_finished, 0.0f);
			cu_e.set (&qfields::cu_invincible_time, 0.0f);
		}
		if ((float)((int)cu_it & (int)qk::IT_SUIT) != 0.0f)
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, (float)((int)cu_it & (int)qk::IT_SUIT)));
			cu_e.set (&qfields::cu_radsuit_finished, 0.0f);
			cu_e.set (&qfields::cu_rad_time, 0.0f);
		}
		if ((float)((int)cu_it & (int)qk::IT_QUAD) != 0.0f)
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, (float)((int)cu_it & (int)qk::IT_QUAD)));
			cu_e.set (&qfields::cu_super_damage_finished, 0.0f);
			cu_e.set (&qfields::cu_super_time, 0.0f);
		}
		// if (!(cu_e.items & (cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_QUAD)))
		if (!QI ((float)((int)E (cu_e)->items & (int)5767168.0f)))
		{
			cu_e.set (&qfields::effects, qc::cu_not (E (cu_e)->effects, qk::EF_DIMLIGHT));
		}
		if ((float)((int)cu_it & (int)qk::IT_KEY1) != 0.0f)
		{
			qc::cu_key_take_silver (cu_e);
		}
		if ((float)((int)cu_it & (int)qk::IT_KEY2) != 0.0f)
		{
			qc::cu_key_take_gold (cu_e);
		}
	}
	qc::cu_target_items_setweapon (cu_e);
	return 1.0f;
}

// copper/cu_items.qc:698
void cu_target_items_setinv (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items_setinv);
	if (E (G->self)->health > 0.0f)
	{
		cu_e.set (&qfields::health, E (G->self)->health);
	}
	if (E (G->self)->armorvalue != 0.0f)
	{
		cu_e.set (&qfields::armorvalue, qc::cu_zeroconvert (E (G->self)->armorvalue));
		if (E (G->self)->armortype != 0.0f)
		{
			cu_e.set (&qfields::armortype, E (G->self)->armortype);
			// value but no type: assume a color from amount given
		}
		else if (E (G->self)->armorvalue > 150.0f)
		{
			cu_e.set (&qfields::armortype, qk::cu_ARMORTYPE_RED);
		}
		else if (E (G->self)->armorvalue > 100.0f)
		{
			cu_e.set (&qfields::armortype, qk::cu_ARMORTYPE_YELLOW);
		}
		else
		{
			cu_e.set (&qfields::armortype, qk::cu_ARMORTYPE_GREEN);
		}
		qc::cu_armor_set_type (cu_e);
		// type but not value: override color on player
	}
	else
	{
		if (E (G->self)->armortype && E (cu_e)->armorvalue)
		{
			cu_e.set (&qfields::armortype, E (G->self)->armortype);
			qc::cu_armor_set_type (cu_e);
		}
	}
	if (E (G->self)->cu_jump_flag != 0.0f)
	{
		G->serverflags = qc::cu_zeroconvert (E (G->self)->cu_jump_flag);
	}
	if (E (G->self)->ammo_shells != 0.0f)
	{
		cu_e.set (&qfields::ammo_shells, qc::cu_zeroconvert (E (G->self)->ammo_shells));
	}
	if (E (G->self)->ammo_nails != 0.0f)
	{
		cu_e.set (&qfields::ammo_nails, qc::cu_zeroconvert (E (G->self)->ammo_nails));
	}
	if (E (G->self)->ammo_rockets != 0.0f)
	{
		cu_e.set (&qfields::ammo_rockets, qc::cu_zeroconvert (E (G->self)->ammo_rockets));
	}
	if (E (G->self)->ammo_cells != 0.0f)
	{
		cu_e.set (&qfields::ammo_cells, qc::cu_zeroconvert (E (G->self)->ammo_cells));
	}
	qc::cu_bound_ammo (cu_e);
	if (E (G->self)->items != 0.0f)
	{
		float cu_it = qc::cu_zeroconvert (E (G->self)->items);
		if ((float)((int)cu_it & (int)qk::cu_IT_WEAPONS) || (E (G->self)->items == -1.0f))
		{
			float t90 = qc::cu_not (E (cu_e)->items, qk::cu_IT_WEAPONS);
			cu_e.set (&qfields::items, t90 + (float)((int)cu_it & (int)qk::cu_IT_WEAPONS));
		}
		if ((float)((int)cu_it & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			qc::cu_powerup_invisibility (cu_e, E (G->self)->cu_length);
		}
		else
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, qk::IT_INVISIBILITY));
			cu_e.set (&qfields::cu_invisible_finished, 0.0f);
			cu_e.set (&qfields::cu_invisible_time, 0.0f);
		}
		if ((float)((int)cu_it & (int)qk::IT_INVULNERABILITY) != 0.0f)
		{
			qc::cu_powerup_invulnerability (cu_e, E (G->self)->cu_length);
		}
		else
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, qk::IT_INVULNERABILITY));
			cu_e.set (&qfields::cu_invincible_finished, 0.0f);
			cu_e.set (&qfields::cu_invincible_time, 0.0f);
		}
		if ((float)((int)cu_it & (int)qk::IT_SUIT) != 0.0f)
		{
			qc::cu_powerup_envirosuit (cu_e, E (G->self)->cu_length);
		}
		else
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, qk::IT_SUIT));
			cu_e.set (&qfields::cu_radsuit_finished, 0.0f);
			cu_e.set (&qfields::cu_rad_time, 0.0f);
		}
		if ((float)((int)cu_it & (int)qk::IT_QUAD) != 0.0f)
		{
			qc::cu_powerup_super_damage (cu_e, E (G->self)->cu_length);
		}
		else
		{
			cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, qk::IT_QUAD));
			cu_e.set (&qfields::cu_super_damage_finished, 0.0f);
			cu_e.set (&qfields::cu_super_time, 0.0f);
			// if (!(cu_e.items & (cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_QUAD)))
		}
		if (!QI ((float)((int)E (cu_e)->items & (int)5767168.0f)))
		{
			cu_e.set (&qfields::effects, qc::cu_not (E (cu_e)->effects, qk::EF_DIMLIGHT));
		}
		// cu_e.items = cu_not(cu_e.items, cu_IT_KEY1 | cu_IT_KEY2);
		cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, 393216.0f));
		cu_e.set (&qfields::worldtype, 0.0f);
		if ((float)((int)cu_it & (int)qk::IT_KEY1) != 0.0f)
		{
			qc::cu_key_give_silver (cu_e);
		}
		if ((float)((int)cu_it & (int)qk::IT_KEY2) != 0.0f)
		{
			qc::cu_key_give_gold (cu_e);
		}
		qc::cu_target_items_setweapon (cu_e);
	}
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_W_ResetWeaponState), cu_e);
	if (E (G->self)->health < 0.0f)
	{
		// cu_T_Damage(cu_e, self, cu_activator, cu_e.health, cu_DMGTYPE_SCRIPT | cu_DMGTYPE_NOARMOR);
		qc::cu_T_Damage (cu_e, G->self, G->cu_activator, E (cu_e)->health, 2052.0f);
	}
}

// copper/cu_items.qc:802
void cu_target_items_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items_use);
	int cu_act, t0;
	cu_act = qc::cu_SUB_PlayerizeActivator ().ofs ();
	if (QI (QCPP_SNE (E (cu_act)->classname, qstr::player)))
	{
		return;
	}
	if (E (cu_act)->health <= 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWN_TGTITEMS_OVERRIDE) != 0.0f)
	{
		qc::cu_target_items_setinv (Ent (cu_act));
	}
	else
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWN_TGTITEMS_TEST) != 0.0f)
		{
			F (OFS_RETURN) = qc::cu_target_items_testinv (game::self (), Ent (cu_act));
			if (F (OFS_RETURN) != (!(!(float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWN_TGTITEMS_TAKE))))
			{
				G->cu_activator = Ent (cu_act);
				qc::cu_SUB_UseTargetsSilent ();
				goto s789279;
			}
			qc::cu_SUB_PrintMessage (game::self ());
			return;
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWN_TGTITEMS_TAKE) != 0.0f)
		{
			t0 = QI (qc::cu_target_items_takeinv (Ent (cu_act)) != 0.0f);
			if (t0)
			{
				G->cu_activator = Ent (cu_act);
				qc::cu_SUB_UseTargetsSilent ();
				goto s789279;
			}
			qc::cu_SUB_PrintMessage (game::self ());
			return;
		}
		qc::cu_target_items_giveinv (Ent (cu_act));
	}
s789279:
	if ((float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWN_TGTITEMS_FLASH) != 0.0f)
	{
		qc::stuffcmd (Ent (cu_act), qstr::bf_nl);
	}
	if (QI (QCPP_SNE (E (G->self)->noise, G->cu_string_null)))
	{
		qc::sound (Ent (cu_act), qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	}
	G->cu_activator = Ent (cu_act);
}

/*cu:QUAKED target_items (0.75 0.25 0) (-8 -8 -8) (8 8 8) TAKE OVERRIDE FLASH TEST MINIMUM
Gives weapons, ammo, items, health, armor, and/or runes to the activating player when triggered. 

Keyvalues:
"ammo_shells" number of shells player should receive - same for _cells, _rockets, and _nails
"health" health (will overheal beyond 100)
"armorvalue" armor (protection color scales automatically)
"armortype" armor strength (0.3+ green, 0.5+ yellow, 0.7+ red)
"weapon" item bitflag (not impulse number!) of the weapon the player should swap to (if he has it)
"items" bitmask of what items the player should get (see below for reference)
"svflags" bitmask of serverflags to alter (1/2/4/8 are the episode runes, 16+ are invisible)
"length" length of powerup time in seconds if any are given (default 30)
"noise" wav file to play on activator

Spawnflags:
FLASH: flash the recipient's screen when triggered, defaults to being stealthy
MINIMUM: for numeric amounts, give the player enough to have a minimum of the amount specified
TAKE: subtract specified inventory amounts instead of adding
  - subtracting enough health WILL kill the player
  - will fire its targets if all items can be successfully taken
  - will print "message" and take nothing instead
  - TAKE with MINIMUM will skip the test and take whatever it can, firing no targets either way
OVERRIDE: force the player's inventory to all specified amounts (mainly useful triggered from spawnpoints), specify -1 for any keyvalue to force a 0 (-1 does not work for health)
TEST: behaves like TAKE, but doesn't take anything 
  - fires targets if activator has the matching inventory
  - prints "message" if not
  - TEST with TAKE will reverse the test (fire if player doesn't have)
  - beware of how this interacts with triggers: it will only test the first client to touch a trigger in coop unless it has ALL_CLIENTS set

Item Bitmask Reference:
	SG	= 1		SSG	= 2
	NG	= 4		SNG	= 8
	GL	= 16	RL	= 32
	LG	= 64	Axe	= 4096
	
	Silver	= 131072
	Gold	= 262144
	Ring	= 524288
	Pent	= 1048576
	Biosuit	= 2097152
	Quad	= 4194304
*/
// copper/cu_items.qc:937
void cu_target_items (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_items);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::cu_target_items_use));
	if (self->cu_length <= 0.0f)
	{
		self.set (&qfields::cu_length, 30.0f);
	}
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		self.set (&qfields::deathtype, qstr::had_their_life_removed);
	}
	if (self->items > 0.0f)
	{
		// cu_IT_ARMOR1 | cu_IT_ARMOR2 | cu_IT_ARMOR3 );
		self.set (&qfields::items, qc::cu_not (self->items, 61184.0f));
	}
	if (self->armortype >= qk::cu_ARMORTYPE_RED)
	{
		self.set (&qfields::armortype, qk::cu_ARMORTYPE_RED);
	}
	else if (self->armortype >= qk::cu_ARMORTYPE_YELLOW)
	{
		self.set (&qfields::armortype, qk::cu_ARMORTYPE_YELLOW);
	}
	else if (self->armortype >= qk::cu_ARMORTYPE_GREEN)
	{
		self.set (&qfields::armortype, qk::cu_ARMORTYPE_GREEN);
	}
	else
	{
		self.set (&qfields::armortype, 0.0f);
	}
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		qc::cu_precache_sound_safe (self->noise);
	}
}

// copper/cu_items.qc:977
void cu_target_give ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_give);
	QCPP_CALL (789347, 0, game::entrySelf<qc::cu_target_items>);
}

// copper/cu_items.qc:983
void cu_trigger_inventory ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_inventory);
	const Ent self = game::self ();
	bi::dprint (qstr::trigger_inventory_is_deprecated_use_an);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	int cu_trig = bi::spawn ().ofs ();
	Ent (cu_trig).set (&qfields::model, self->model);
	Ent (cu_trig).set (&qfields::wait, self->wait);
	Ent (cu_trig).set (&qfields::delay, self->delay);
	Ent (cu_trig).set (&qfields::spawnflags,
	                   (float)((int)(float)((int)self->spawnflags & (int)qk::cu_SPAWNFLAG_TRIGGER_FIRST) |
	                           (int)qk::cu_SPAWNFLAG_ALL_CLIENTS));
	qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_trigger_multiple), Ent (cu_trig));
	Ent (cu_trig).set (&qfields::targetname, self->targetname);
	glm::vec3 cu_bb = qc::cu_BoundsCenter (Ent (cu_trig));
	// we need a unique-ish targetname ...
	bi::ftos (qbi::fabs ((cu_bb.x + cu_bb.y) + cu_bb.z));
	Ent (cu_trig).set (&qfields::target, game::Str (I (OFS_RETURN)));
	self.set (&qfields::targetname, E (cu_trig)->target);
	bi::setorigin (G->self, cu_bb);
	float cu_inv = !(float)((int)self->spawnflags & (int)1.0f);
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWN_NOTEASY - 1);
	self.set (&qfields::spawnflags, qc::cu_not (self->spawnflags, 255.0f));
	// self.spawnflags |= cu_SPAWN_TGTITEMS_TEST + (cu_SPAWN_TGTITEMS_TAKE * cu_inv);
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)(qk::cu_SPAWN_TGTITEMS_TEST + cu_inv)));
	qc::cu_target_items (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
