// cu_item_backpack.cpp -- the game code of QuakeC's copper/cu_item_backpack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_backpack.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_print_quant = 22041;
constexpr int cu_BackpackTouch = 22042;
constexpr int cu_BackpackAutoTouch = 22043;
constexpr int cu_item_backpack = 22044;
constexpr int cu_DropBackpack = 22045;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm armor {75768}; // " armor"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm cell {54737}; // "cell"
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm double_barrelled_shotgun {75773}; // "Double-Barrelled Shotgun"
constexpr game::StrImm grenade_launcher {54110}; // "Grenade Launcher"
constexpr game::StrImm item_backpack {68207}; // "item_backpack"
constexpr game::StrImm items_pack_wav {75769}; // "items/pack.wav"
constexpr game::StrImm items_patch_wav {75770}; // "items/patch.wav"
constexpr game::StrImm n1 {75766}; // "1 "
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm nailgun {54102}; // "Nailgun"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm perforator {75735}; // "Perforator"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm rocket_launcher {54116}; // "Rocket Launcher"
constexpr game::StrImm s {54571}; // "s"
constexpr game::StrImm shell {71136}; // "shell"
constexpr game::StrImm shotgun {54095}; // "Shotgun"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm the {75767}; // "the "
constexpr game::StrImm thunderbolt {54121}; // "Thunderbolt"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm you_found_a_backpack_nl {75772}; // "You found a backpack\n"
constexpr game::StrImm you_found_a_big_backpack_nl {75771}; // "You found a big backpack!\n"
constexpr game::StrImm you_got {53995}; // "You got "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_backpack.qc:20
void cu_print_quant (float cu_amt, game::Str cu_noun, Ent cu_to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_print_quant);
	int cu_s;
	// if (cu_amt == 1)
	if (cu_amt == 1.0f)
	{
		// sprint (cu_to, "1 ");
		qc::sprint (cu_to, qstr::n1);
		// sprint (cu_to, cu_noun);
		qc::sprint (cu_to, cu_noun);
		// return;
		return;
	}
	// cu_s = ftos(cu_amt);
	cu_s = bi::ftos (cu_amt).id ();
	// sprint (cu_to, cu_s);
	qc::sprint (cu_to, game::Str (cu_s));
	// sprint (cu_to, " ");
	qc::sprint (cu_to, qstr::space);
	// sprint (cu_to, cu_noun);
	qc::sprint (cu_to, cu_noun);
	// sprint (cu_to, "s");
	qc::sprint (cu_to, qstr::s);
	// }
}

// copper/cu_item_backpack.qc:43
void cu_BackpackTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BackpackTouch);
	const Ent self = game::self ();
	float cu_acount = F (77343); // (read before written on a path: the VM's slot)
	float t0, t1;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// other.ammo_shells = other.ammo_shells + self.ammo_shells;
	t0 = E (G->other)->ammo_shells + self->ammo_shells;
	G->other.set (&qfields::ammo_shells, t0);
	// other.ammo_nails = other.ammo_nails + self.ammo_nails;
	t0 = E (G->other)->ammo_nails + self->ammo_nails;
	G->other.set (&qfields::ammo_nails, t0);
	// other.ammo_rockets = other.ammo_rockets + self.ammo_rockets;
	t0 = E (G->other)->ammo_rockets + self->ammo_rockets;
	G->other.set (&qfields::ammo_rockets, t0);
	// other.ammo_cells = other.ammo_cells + self.ammo_cells;
	t0 = E (G->other)->ammo_cells + self->ammo_cells;
	G->other.set (&qfields::ammo_cells, t0);
	// cu_bound_ammo(other);
	qc::cu_bound_ammo (G->other);
	// cu_armor_give(other, self.armorvalue, 0, cu_FALSE);
	qc::cu_armor_give (G->other, self->armorvalue, 0.0f, G->cVR_OffHand);
	// sprint (other, "You got ");
	qc::sprint (G->other, qstr::you_got);
	// if (self.items && (other.items & self.items) == 0)
	t0 = self->items;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->other)->items & (int)self->items) == 0.0f;
	}
	if (t0 && t1)
	{
		// cu_acount = cu_TRUE;
		cu_acount = G->TRUE_;
		// other.items |= self.items;
		t0 = (float)((int)E (G->other)->items | (int)self->items);
		G->other.set (&qfields::items, t0);
		// sprint (other, "the ");
		qc::sprint (G->other, qstr::the);
		// sprint (other, self.netname);
		qc::sprint (G->other, self->netname);
		// cu_W_BetterWeapon(other, self.items);
		qc::cu_W_BetterWeapon (G->other, self->items);
	}
	// if (self.armorvalue)
	if (self->armorvalue != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, qstr::comma_space);
		}
		// cu_acount = 1;
		cu_acount = 1.0f;
		// sprint(other, ftos(self.armorvalue));
		qc::sprint (G->other, game::Str (QI (bi::ftos (self->armorvalue).bits ())));
		// sprint(other, " armor");
		qc::sprint (G->other, qstr::armor);
	}
	// if (self.ammo_shells)
	if (self->ammo_shells != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, qstr::comma_space);
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_shells, "shell", other);
		qc::cu_print_quant (self->ammo_shells, qstr::shell, G->other);
	}
	// if (self.ammo_nails)
	if (self->ammo_nails != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, qstr::comma_space);
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_nails, "nail", other);
		qc::cu_print_quant (self->ammo_nails, qstr::nail, G->other);
	}
	// if (self.ammo_rockets)
	if (self->ammo_rockets != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, qstr::comma_space);
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_rockets, "rocket", other);
		qc::cu_print_quant (self->ammo_rockets, qstr::rocket, G->other);
	}
	// if (self.ammo_cells)
	if (self->ammo_cells != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint (G->other, qstr::comma_space);
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_cells, "cell", other);
		qc::cu_print_quant (self->ammo_cells, qstr::cell, G->other);
	}
	// sprint (other, "\n");
	qc::sprint (G->other, qstr::nl);
	// if (self.healamount)
	if (self->healamount != 0.0f)
	{
		// cu_T_Heal(other, self.healamount, 0);
		qc::cu_T_Heal (G->other, self->healamount, 0.0f);
	}
	// if (self.classname == "item_backpack")
	if (QCPP_SEQ (self->classname, qstr::item_backpack))
	{
		// if (cu_acount == 2)
		if (cu_acount == 2.0f)
		{
			// sound(other, cu_CHAN_ITEM, "items/pack.wav", 1, cu_ATTN_NORM);
			qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_pack_wav, 1.0f, G->TRUE_);
			// else // only got armor, play armor sound instead
			// sound(other, cu_CHAN_ITEM, "items/patch.wav", 1, cu_ATTN_NORM);
		}
		else
		{
			qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_patch_wav, 1.0f, G->TRUE_);
			// else
			// sound (other, cu_CHAN_ITEM, "weapons/lock4.wav", 1, cu_ATTN_NORM);
		}
	}
	else
	{
		qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::weapons_lock4_wav, 1.0f, G->TRUE_);
		// stuffcmd (other, "bf\n");
	}
	qc::stuffcmd (G->other, qstr::bf_nl);
	// if ((coop == 1 && self.cu_buddy && self.cu_buddy == other)
	t1 = self->cu_buddy.bits ();
	t0 = (G->coop == 1.0f) && t1;
	if (QI (t0))
	{
		t1 = self->cu_buddy == G->other;
	}
	t0 = t0 && t1;
	// || (!other.weapon))
	if (!QI (t0))
	{
		t1 = !E (G->other)->weapon;
	}
	if (t0 || t1)
	{
		// cu_SUB_CallAsSelf(cu_W_SelectBestWeapon, other);
		qc::cu_SUB_CallAsSelf (G->cu_W_SelectBestWeapon, G->other);
		// else
		// cu_SUB_CallAsSelf(cu_W_SetCurrentAmmo, other);
	}
	else
	{
		qc::cu_SUB_CallAsSelf (G->cu_W_SetCurrentAmmo, G->other);
		// cu_ItemTouched();
	}
	qc::cu_ItemTouched ();
	// }
}

// copper/cu_item_backpack.qc:146
void cu_BackpackAutoTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BackpackAutoTouch);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// sprint (other, "You found a big backpack!\n");
		qc::sprint (G->other, qstr::you_found_a_big_backpack_nl);
		// else
		// sprint (other, "You found a backpack\n");
	}
	else
	{
		qc::sprint (G->other, qstr::you_found_a_backpack_nl);
		// if (other.ammo_shells + self.ammo_shells > cu_MAX_AMMO_SHELLS)
	}
	if ((E (G->other)->ammo_shells + self->ammo_shells) > G->VR_SHOVE_MINSPEED_)
	{
		// self.armorvalue += other.ammo_shells + self.ammo_shells - cu_MAX_AMMO_SHELLS;
		t0 = (E (G->other)->ammo_shells + self->ammo_shells) - G->VR_SHOVE_MINSPEED_;
		t0 = self->armorvalue + t0;
		self.set (&qfields::armorvalue, t0);
		// self.ammo_shells = cu_MAX_AMMO_SHELLS - other.ammo_shells;
		self.set (&qfields::ammo_shells, G->VR_SHOVE_MINSPEED_ - E (G->other)->ammo_shells);
	}
	// if (other.ammo_nails + self.ammo_nails > cu_MAX_AMMO_NAILS)
	if ((E (G->other)->ammo_nails + self->ammo_nails) > G->MAX_CHARMER_DISTANCE_)
	{
		// self.armorvalue += ceil((other.ammo_nails + self.ammo_nails - cu_MAX_AMMO_NAILS) / 2);
		self.set (&qfields::armorvalue,
		          self->armorvalue +
		              qbi::ceil (((E (G->other)->ammo_nails + self->ammo_nails) - G->MAX_CHARMER_DISTANCE_) / 2.0f));
		// self.ammo_nails = cu_MAX_AMMO_NAILS - other.ammo_nails;
		self.set (&qfields::ammo_nails, G->MAX_CHARMER_DISTANCE_ - E (G->other)->ammo_nails);
	}
	// if (other.ammo_rockets + self.ammo_rockets > cu_MAX_AMMO_ROCKETS)
	if ((E (G->other)->ammo_rockets + self->ammo_rockets) > G->VR_SHOVE_MINSPEED_)
	{
		// self.armorvalue += (other.ammo_rockets + self.ammo_rockets - cu_MAX_AMMO_ROCKETS) * 3;
		t0 = ((E (G->other)->ammo_rockets + self->ammo_rockets) - G->VR_SHOVE_MINSPEED_) * 3.0f;
		t0 = self->armorvalue + t0;
		self.set (&qfields::armorvalue, t0);
		// self.ammo_rockets = cu_MAX_AMMO_ROCKETS - other.ammo_rockets;
		self.set (&qfields::ammo_rockets, G->VR_SHOVE_MINSPEED_ - E (G->other)->ammo_rockets);
	}
	// if (other.ammo_cells + self.ammo_cells > cu_MAX_AMMO_CELLS)
	if ((E (G->other)->ammo_cells + self->ammo_cells) > G->VR_SHOVE_MINSPEED_)
	{
		// self.armorvalue += (other.ammo_cells + self.ammo_cells - cu_MAX_AMMO_CELLS) * 3;
		t0 = ((E (G->other)->ammo_cells + self->ammo_cells) - G->VR_SHOVE_MINSPEED_) * 3.0f;
		t0 = self->armorvalue + t0;
		self.set (&qfields::armorvalue, t0);
		// self.ammo_cells = cu_MAX_AMMO_CELLS - other.ammo_cells;
		self.set (&qfields::ammo_cells, G->VR_SHOVE_MINSPEED_ - E (G->other)->ammo_cells);
	}
	// self.armorvalue = floor(self.armorvalue / 2);
	self.set (&qfields::armorvalue, qbi::floor (self->armorvalue / 2.0f));
	// cu_BackpackTouch();
	qc::cu_BackpackTouch ();
	// if (self.wait > 0)
	if (self->wait > 0.0f)
	{
		// self.ammo_shells = floor(3 * random() + 6);
		t0 = 3.0f * qbi::random ();
		self.set (&qfields::ammo_shells, qbi::floor (t0 + 6.0f));
		// self.ammo_nails = floor(5 * random() + 12);
		t0 = 5.0f * qbi::random ();
		self.set (&qfields::ammo_nails, qbi::floor (t0 + 12.0f));
		// if (self.spawnflags & 1)
		if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
		{
			// self.ammo_shells *= 2;
			self.set (&qfields::ammo_shells, self->ammo_shells * 2.0f);
			// self.ammo_nails *= 2;
			self.set (&qfields::ammo_nails, self->ammo_nails * 2.0f);
			// self.ammo_rockets = 2;
			self.set (&qfields::ammo_rockets, 2.0f);
			// self.ammo_cells = 3;
			self.set (&qfields::ammo_cells, 3.0f);
			// self.skin = 2;
			self.set (&qfields::skin, 2.0f);
		}
		// self.armorvalue = 0;
		self.set (&qfields::armorvalue, 0.0f);
	}
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_backpack);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// cu_precache_model_safe("progs/backpack.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_backpack_mdl);
	// cu_precache_sound3("items/pack.wav"); // backpacks can play either of these
	qc::cu_precache_sound3 (qstr::items_pack_wav);
	// cu_precache_sound3("items/patch.wav");
	qc::cu_precache_sound3 (qstr::items_patch_wav);
	// setmodel (self, "progs/backpack.mdl");
	bi::setmodel (self, qstr::progs_backpack_mdl);
	// setsize (self, '-16 -16 0', '16 16 56');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// self.skin = 1;
	self.set (&qfields::skin, 1.0f);
	// self.ammo_shells = floor(3 * random() + 6);
	t0 = 3.0f * qbi::random ();
	self.set (&qfields::ammo_shells, qbi::floor (t0 + 6.0f));
	// self.ammo_nails = floor(5 * random() + 12);
	t0 = 5.0f * qbi::random ();
	self.set (&qfields::ammo_nails, qbi::floor (t0 + 12.0f));
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.ammo_shells *= 2;
		self.set (&qfields::ammo_shells, self->ammo_shells * 2.0f);
		// self.ammo_nails *= 2;
		self.set (&qfields::ammo_nails, self->ammo_nails * 2.0f);
		// self.ammo_rockets = 2;
		self.set (&qfields::ammo_rockets, 2.0f);
		// self.ammo_cells = 3;
		self.set (&qfields::ammo_cells, 3.0f);
		// self.skin = 2;
		self.set (&qfields::skin, 2.0f);
	}
	// self.touch = cu_BackpackAutoTouch;
	self.set (&qfields::touch, G->cu_BackpackAutoTouch);
	// cu_StartItem ();
	qc::cu_StartItem (self);
	// }
}

// copper/cu_item_backpack.qc:255
void cu_DropBackpack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DropBackpack);
	float t0;
	int cu_item;
	// if (!(self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells))
	t0 = self->ammo_shells + self->ammo_nails;
	t0 = t0 + self->ammo_rockets;
	if (!QI (t0 + self->ammo_cells))
	{
		// return; // nothing in it
		return;
	}
	// cu_item = spawn();
	cu_item = bi::spawn ().ofs ();
	// cu_item.origin = self.origin - '0 0 24';
	Ent (cu_item).set (&qfields::origin, self->origin - glm::vec3 (0.0f, 0.0f, 24.0f));
	// if (coop != 1)
	if (G->coop != 1.0f)
	{
		// cu_item.items = self.weapon;
		Ent (cu_item).set (&qfields::items, self->weapon);
		// if (cu_item.items == cu_IT_AXE)
		if (E (cu_item)->items == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// cu_item.netname = cu_string_null;
			Ent (cu_item).set (&qfields::netname, G->cu_string_null);
			// else if (cu_item.items == cu_IT_SHOTGUN)
		}
		else if (E (cu_item)->items == G->TRUE_)
		{
			// cu_item.netname = "Shotgun";
			Ent (cu_item).set (&qfields::netname, qstr::shotgun);
			// else if (cu_item.items == cu_IT_SUPER_SHOTGUN)
		}
		else if (E (cu_item)->items == G->VR_ATT_DAGGER_)
		{
			// cu_item.netname = "Double-Barrelled Shotgun";
			Ent (cu_item).set (&qfields::netname, qstr::double_barrelled_shotgun);
			// else if (cu_item.items == cu_IT_NAILGUN)
		}
		else if (E (cu_item)->items == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// cu_item.netname = "Nailgun";
			Ent (cu_item).set (&qfields::netname, qstr::nailgun);
			// else if (cu_item.items == cu_IT_SUPER_NAILGUN)
		}
		else if (E (cu_item)->items == G->FL_CLIENT_)
		{
			// cu_item.netname = "Perforator";
			Ent (cu_item).set (&qfields::netname, qstr::perforator);
			// else if (cu_item.items == cu_IT_GRENADE_LAUNCHER)
		}
		else if (E (cu_item)->items == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// cu_item.netname = "Grenade Launcher";
			Ent (cu_item).set (&qfields::netname, qstr::grenade_launcher);
			// else if (cu_item.items == cu_IT_ROCKET_LAUNCHER)
		}
		else if (E (cu_item)->items == G->FL_MONSTER_)
		{
			// cu_item.netname = "Rocket Launcher";
			Ent (cu_item).set (&qfields::netname, qstr::rocket_launcher);
			// else if (cu_item.items == cu_IT_LIGHTNING)
		}
		else if (E (cu_item)->items == G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// cu_item.netname = "Thunderbolt";
			Ent (cu_item).set (&qfields::netname, qstr::thunderbolt);
			// else
			// cu_item.netname = cu_string_null;
		}
		else
		{
			Ent (cu_item).set (&qfields::netname, G->cu_string_null);
			// if (coop == 1)
		}
	}
	if (G->coop == 1.0f)
	{
		// self.ammo_shells = floor(self.ammo_shells / 2);
		self.set (&qfields::ammo_shells, qbi::floor (self->ammo_shells / 2.0f));
		// self.ammo_nails = floor(self.ammo_nails / 2);
		self.set (&qfields::ammo_nails, qbi::floor (self->ammo_nails / 2.0f));
	}
	// cu_item.ammo_shells = self.ammo_shells;
	Ent (cu_item).set (&qfields::ammo_shells, self->ammo_shells);
	// cu_item.ammo_nails = self.ammo_nails;
	Ent (cu_item).set (&qfields::ammo_nails, self->ammo_nails);
	// cu_item.ammo_rockets = self.ammo_rockets;
	Ent (cu_item).set (&qfields::ammo_rockets, self->ammo_rockets);
	// cu_item.ammo_cells = self.ammo_cells;
	Ent (cu_item).set (&qfields::ammo_cells, self->ammo_cells);
	// cu_item.velocity_z = 300;
	QSETF (cu_item, fld::velocity_z, 791607, 300.0f);
	// cu_item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random () * 200.0f;
	QSETF (cu_item, fld::velocity_x, 791612, -100.0f + t0);
	// cu_item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random () * 200.0f;
	QSETF (cu_item, fld::velocity_y, 791617, -100.0f + t0);
	// cu_item.flags = cu_FL_ITEM;
	Ent (cu_item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// cu_item.solid = cu_SOLID_TRIGGER;
	Ent (cu_item).set (&qfields::solid, G->TRUE_);
	// cu_item.movetype = cu_MOVETYPE_TOSS;
	Ent (cu_item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (cu_item, "progs/backpack.mdl");
	bi::setmodel (Ent (cu_item), qstr::progs_backpack_mdl);
	// setsize (cu_item, '-16 -16 0', '16 16 56');
	bi::setsize (Ent (cu_item), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// cu_item.touch = cu_BackpackTouch;
	Ent (cu_item).set (&qfields::touch, G->cu_BackpackTouch);
	// if (self.flags & cu_FL_CLIENT)
	if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// cu_item.colormap = self.colormap;
		Ent (cu_item).set (&qfields::colormap, self->colormap);
		// cu_item.skin = 3;
		Ent (cu_item).set (&qfields::skin, 3.0f);
		// if (coop == 1)
		if (G->coop == 1.0f)
		{
			// cu_item.cu_buddy = self;
			Ent (cu_item).set (&qfields::cu_buddy, self);
			// return;
			return;
		}
		// cu_item.nextthink = time + 116; // remove after 2 minutes
	}
	Ent (cu_item).set (&qfields::nextthink, G->time + 116.0f);
	// cu_item.think = cu_ItemDespawnBlink; // blink 4 times
	Ent (cu_item).set (&qfields::think, G->cu_ItemDespawnBlink);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_print_quant ()
{
	float* const qg = qcvm->globals;
	qc::cu_print_quant (F (OFS_PARM0), game::Str (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void cu_BackpackTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_BackpackTouch ();
	QCPP_DONEG ();
}
void cu_BackpackAutoTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_BackpackAutoTouch ();
	QCPP_DONEG ();
}
void cu_item_backpack ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_backpack (game::self ());
	QCPP_DONEG ();
}
void cu_DropBackpack ()
{
	float* const qg = qcvm->globals;
	qc::cu_DropBackpack (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
