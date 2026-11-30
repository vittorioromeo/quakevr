// cu_item_backpack.cpp -- the game code of QuakeC's copper/cu_item_backpack.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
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
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int items = 58;
constexpr int armorvalue = 82;
constexpr int skin = 31;
constexpr int touch = 42;
constexpr int origin = 10;
constexpr int netname = 74;
constexpr int velocity_z = 18;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int colormap = 77;
constexpr int cu_buddy = 4340;
constexpr int nextthink = 46;
constexpr int think = 44;
} // namespace fld
namespace qb
{
constexpr int ftos = 23;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_item_backpack.qc:20
void cu_print_quant (float cu_amt, int cu_noun, int cu_to)
{
	QCPP_ENTERF(22041, 2);
	int cu_s;
	// if (cu_amt == 1)
	if (cu_amt == 1.0f)
	{
		// sprint (cu_to, "1 ");
		qc::sprint(cu_to, QSTR(75766, "1 "));
		// sprint (cu_to, cu_noun);
		qc::sprint(cu_to, cu_noun);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_s = ftos(cu_amt);
	cu_s = QBUILTINI(qb::ftos, cu_amt);
	// sprint (cu_to, cu_s);
	qc::sprint(cu_to, cu_s);
	// sprint (cu_to, " ");
	qc::sprint(cu_to, QSTR(53739, " "));
	// sprint (cu_to, cu_noun);
	qc::sprint(cu_to, cu_noun);
	// sprint (cu_to, "s");
	qc::sprint(cu_to, QSTR(54571, "s"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_backpack.qc:43
void cu_BackpackTouch ()
{
	QCPP_ENTERF(22042, 1);
	float cu_acount = F(77343); // (read before written on a path: the VM's slot)
	float t0, t1;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// other.ammo_shells = other.ammo_shells + self.ammo_shells;
	t0 = E(G->other)->ammo_shells + E(G->self)->ammo_shells;
	QSETF(G->other, fld::ammo_shells, 791152, t0);
	// other.ammo_nails = other.ammo_nails + self.ammo_nails;
	t0 = E(G->other)->ammo_nails + E(G->self)->ammo_nails;
	QSETF(G->other, fld::ammo_nails, 791157, t0);
	// other.ammo_rockets = other.ammo_rockets + self.ammo_rockets;
	t0 = E(G->other)->ammo_rockets + E(G->self)->ammo_rockets;
	QSETF(G->other, fld::ammo_rockets, 791162, t0);
	// other.ammo_cells = other.ammo_cells + self.ammo_cells;
	t0 = E(G->other)->ammo_cells + E(G->self)->ammo_cells;
	QSETF(G->other, fld::ammo_cells, 791167, t0);
	// cu_bound_ammo(other);
	qc::cu_bound_ammo(G->other);
	// cu_armor_give(other, self.armorvalue, 0, cu_FALSE);
	qc::cu_armor_give(G->other, E(G->self)->armorvalue, 0.0f, G->cVR_OffHand);
	// sprint (other, "You got ");
	qc::sprint(G->other, QSTR(53995, "You got "));
	// if (self.items && (other.items & self.items) == 0)
	t0 = E(G->self)->items;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->other)->items & (int)E(G->self)->items) == 0.0f;
	}
	if (t0 && t1)
	{
		// cu_acount = cu_TRUE;
		cu_acount = G->TRUE_;
		// other.items |= self.items;
		t0 = (float)((int)E(G->other)->items | (int)E(G->self)->items);
		QSETF(G->other, fld::items, 791192, t0);
		// sprint (other, "the ");
		qc::sprint(G->other, QSTR(75767, "the "));
		// sprint (other, self.netname);
		qc::sprint(G->other, QI(QF(E(G->self)->netname)));
		// cu_W_BetterWeapon(other, self.items);
		qc::cu_W_BetterWeapon(G->other, E(G->self)->items);
	}
	// if (self.armorvalue)
	if (E(G->self)->armorvalue != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// cu_acount = 1;
		cu_acount = 1.0f;
		// sprint(other, ftos(self.armorvalue));
		QBUILTIN(qb::ftos, E(G->self)->armorvalue);
		qc::sprint(G->other, QI(F(OFS_RETURN)));
		// sprint(other, " armor");
		qc::sprint(G->other, QSTR(75768, " armor"));
	}
	// if (self.ammo_shells)
	if (E(G->self)->ammo_shells != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_shells, "shell", other);
		qc::cu_print_quant(E(G->self)->ammo_shells, QSTR(71136, "shell"), G->other);
	}
	// if (self.ammo_nails)
	if (E(G->self)->ammo_nails != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_nails, "nail", other);
		qc::cu_print_quant(E(G->self)->ammo_nails, QSTR(57641, "nail"), G->other);
	}
	// if (self.ammo_rockets)
	if (E(G->self)->ammo_rockets != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_rockets, "rocket", other);
		qc::cu_print_quant(E(G->self)->ammo_rockets, QSTR(53558, "rocket"), G->other);
	}
	// if (self.ammo_cells)
	if (E(G->self)->ammo_cells != 0.0f)
	{
		// if (cu_acount) sprint(other, ", ");
		if (cu_acount != 0.0f)
		{
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// cu_acount = 2;
		cu_acount = 2.0f;
		// cu_print_quant(self.ammo_cells, "cell", other);
		qc::cu_print_quant(E(G->self)->ammo_cells, QSTR(54737, "cell"), G->other);
	}
	// sprint (other, "\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if (self.healamount)
	if (E(G->self)->healamount != 0.0f)
	{
		// cu_T_Heal(other, self.healamount, 0);
		qc::cu_T_Heal(G->other, E(G->self)->healamount, 0.0f);
	}
	// if (self.classname == "item_backpack")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(68207, "item_backpack")))
	{
		// if (cu_acount == 2)
		if (cu_acount == 2.0f)
		{
			// sound(other, cu_CHAN_ITEM, "items/pack.wav", 1, cu_ATTN_NORM);
			qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(75769, "items/pack.wav"), 1.0f, G->TRUE_);
			// else // only got armor, play armor sound instead
			// sound(other, cu_CHAN_ITEM, "items/patch.wav", 1, cu_ATTN_NORM);
		}
		else
		{
			qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(75770, "items/patch.wav"), 1.0f, G->TRUE_);
			// else
			// sound (other, cu_CHAN_ITEM, "weapons/lock4.wav", 1, cu_ATTN_NORM);
		}
	}
	else
	{
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53947, "weapons/lock4.wav"), 1.0f, G->TRUE_);
		// stuffcmd (other, "bf\n");
	}
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// if ((coop == 1 && self.cu_buddy && self.cu_buddy == other)
	t1 = QF(E(G->self)->cu_buddy);
	t0 = (G->coop == 1.0f) && t1;
	if (QI(t0))
	{
		t1 = E(G->self)->cu_buddy == G->other;
	}
	t0 = t0 && t1;
	// || (!other.weapon))
	if (!QI(t0))
	{
		t1 = !E(G->other)->weapon;
	}
	if (t0 || t1)
	{
		// cu_SUB_CallAsSelf(cu_W_SelectBestWeapon, other);
		qc::cu_SUB_CallAsSelf(G->cu_W_SelectBestWeapon, G->other);
		// else
		// cu_SUB_CallAsSelf(cu_W_SetCurrentAmmo, other);
	}
	else
	{
		qc::cu_SUB_CallAsSelf(G->cu_W_SetCurrentAmmo, G->other);
		// cu_ItemTouched();
	}
	qc::cu_ItemTouched();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_backpack.qc:146
void cu_BackpackAutoTouch ()
{
	QCPP_ENTERF(22043, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// sprint (other, "You found a big backpack!\n");
		qc::sprint(G->other, QSTR(75771, "You found a big backpack!\n"));
		// else
		// sprint (other, "You found a backpack\n");
	}
	else
	{
		qc::sprint(G->other, QSTR(75772, "You found a backpack\n"));
		// if (other.ammo_shells + self.ammo_shells > cu_MAX_AMMO_SHELLS)
	}
	if ((E(G->other)->ammo_shells + E(G->self)->ammo_shells) > G->VR_SHOVE_MINSPEED_)
	{
		// self.armorvalue += other.ammo_shells + self.ammo_shells - cu_MAX_AMMO_SHELLS;
		t0 = (E(G->other)->ammo_shells + E(G->self)->ammo_shells) - G->VR_SHOVE_MINSPEED_;
		t0 = E(G->self)->armorvalue + t0;
		QSETF(G->self, fld::armorvalue, 791357, t0);
		// self.ammo_shells = cu_MAX_AMMO_SHELLS - other.ammo_shells;
		QSETF(G->self, fld::ammo_shells, 791361, G->VR_SHOVE_MINSPEED_ - E(G->other)->ammo_shells);
	}
	// if (other.ammo_nails + self.ammo_nails > cu_MAX_AMMO_NAILS)
	if ((E(G->other)->ammo_nails + E(G->self)->ammo_nails) > G->MAX_CHARMER_DISTANCE_)
	{
		// self.armorvalue += ceil((other.ammo_nails + self.ammo_nails - cu_MAX_AMMO_NAILS) / 2);
		F(OFS_RETURN) = qbi::ceil(((E(G->other)->ammo_nails + E(G->self)->ammo_nails) - G->MAX_CHARMER_DISTANCE_) / 2.0f);
		QSETF(G->self, fld::armorvalue, 791376, E(G->self)->armorvalue + F(OFS_RETURN));
		// self.ammo_nails = cu_MAX_AMMO_NAILS - other.ammo_nails;
		QSETF(G->self, fld::ammo_nails, 791380, G->MAX_CHARMER_DISTANCE_ - E(G->other)->ammo_nails);
	}
	// if (other.ammo_rockets + self.ammo_rockets > cu_MAX_AMMO_ROCKETS)
	if ((E(G->other)->ammo_rockets + E(G->self)->ammo_rockets) > G->VR_SHOVE_MINSPEED_)
	{
		// self.armorvalue += (other.ammo_rockets + self.ammo_rockets - cu_MAX_AMMO_ROCKETS) * 3;
		t0 = ((E(G->other)->ammo_rockets + E(G->self)->ammo_rockets) - G->VR_SHOVE_MINSPEED_) * 3.0f;
		t0 = E(G->self)->armorvalue + t0;
		QSETF(G->self, fld::armorvalue, 791394, t0);
		// self.ammo_rockets = cu_MAX_AMMO_ROCKETS - other.ammo_rockets;
		QSETF(G->self, fld::ammo_rockets, 791398, G->VR_SHOVE_MINSPEED_ - E(G->other)->ammo_rockets);
	}
	// if (other.ammo_cells + self.ammo_cells > cu_MAX_AMMO_CELLS)
	if ((E(G->other)->ammo_cells + E(G->self)->ammo_cells) > G->VR_SHOVE_MINSPEED_)
	{
		// self.armorvalue += (other.ammo_cells + self.ammo_cells - cu_MAX_AMMO_CELLS) * 3;
		t0 = ((E(G->other)->ammo_cells + E(G->self)->ammo_cells) - G->VR_SHOVE_MINSPEED_) * 3.0f;
		t0 = E(G->self)->armorvalue + t0;
		QSETF(G->self, fld::armorvalue, 791412, t0);
		// self.ammo_cells = cu_MAX_AMMO_CELLS - other.ammo_cells;
		QSETF(G->self, fld::ammo_cells, 791416, G->VR_SHOVE_MINSPEED_ - E(G->other)->ammo_cells);
	}
	// self.armorvalue = floor(self.armorvalue / 2);
	F(OFS_RETURN) = qbi::floor(E(G->self)->armorvalue / 2.0f);
	QSETF(G->self, fld::armorvalue, 791421, F(OFS_RETURN));
	// cu_BackpackTouch();
	qc::cu_BackpackTouch();
	// if (self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// self.ammo_shells = floor(3 * random() + 6);
		t0 = 3.0f * qbi::random();
		F(OFS_RETURN) = qbi::floor(t0 + 6.0f);
		QSETF(G->self, fld::ammo_shells, 791431, F(OFS_RETURN));
		// self.ammo_nails = floor(5 * random() + 12);
		t0 = 5.0f * qbi::random();
		F(OFS_RETURN) = qbi::floor(t0 + 12.0f);
		QSETF(G->self, fld::ammo_nails, 791437, F(OFS_RETURN));
		// if (self.spawnflags & 1)
		if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
		{
			// self.ammo_shells *= 2;
			QSETF(G->self, fld::ammo_shells, 791445, E(G->self)->ammo_shells * 2.0f);
			// self.ammo_nails *= 2;
			QSETF(G->self, fld::ammo_nails, 791449, E(G->self)->ammo_nails * 2.0f);
			// self.ammo_rockets = 2;
			QSETF(G->self, fld::ammo_rockets, 791451, 2.0f);
			// self.ammo_cells = 3;
			QSETF(G->self, fld::ammo_cells, 791453, 3.0f);
			// self.skin = 2;
			QSETF(G->self, fld::skin, 791455, 2.0f);
		}
		// self.armorvalue = 0;
		QSETF(G->self, fld::armorvalue, 791457, 0.0f);
	}
	// }
	QCPP_LEAVE(); return;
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
void cu_item_backpack ()
{
	QCPP_ENTERF(22044, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe("progs/backpack.mdl");
	qc::cu_precache_model_safe(QSTR(54033, "progs/backpack.mdl"));
	// cu_precache_sound3("items/pack.wav"); // backpacks can play either of these
	qc::cu_precache_sound3(QSTR(75769, "items/pack.wav"));
	// cu_precache_sound3("items/patch.wav");
	qc::cu_precache_sound3(QSTR(75770, "items/patch.wav"));
	// setmodel (self, "progs/backpack.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54033, "progs/backpack.mdl"));
	// setsize (self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// self.skin = 1;
	QSETF(G->self, fld::skin, 791477, 1.0f);
	// self.ammo_shells = floor(3 * random() + 6);
	t0 = 3.0f * qbi::random();
	F(OFS_RETURN) = qbi::floor(t0 + 6.0f);
	QSETF(G->self, fld::ammo_shells, 791483, F(OFS_RETURN));
	// self.ammo_nails = floor(5 * random() + 12);
	t0 = 5.0f * qbi::random();
	F(OFS_RETURN) = qbi::floor(t0 + 12.0f);
	QSETF(G->self, fld::ammo_nails, 791489, F(OFS_RETURN));
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.ammo_shells *= 2;
		QSETF(G->self, fld::ammo_shells, 791497, E(G->self)->ammo_shells * 2.0f);
		// self.ammo_nails *= 2;
		QSETF(G->self, fld::ammo_nails, 791501, E(G->self)->ammo_nails * 2.0f);
		// self.ammo_rockets = 2;
		QSETF(G->self, fld::ammo_rockets, 791503, 2.0f);
		// self.ammo_cells = 3;
		QSETF(G->self, fld::ammo_cells, 791505, 3.0f);
		// self.skin = 2;
		QSETF(G->self, fld::skin, 791507, 2.0f);
	}
	// self.touch = cu_BackpackAutoTouch;
	QSETI(G->self, fld::touch, 791509, G->cu_BackpackAutoTouch);
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_backpack.qc:255
void cu_DropBackpack ()
{
	QCPP_ENTERF(22045, 8);
	float t0;
	int cu_item;
	// if (!(self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells))
	t0 = E(G->self)->ammo_shells + E(G->self)->ammo_nails;
	t0 = t0 + E(G->self)->ammo_rockets;
	if (!QI(t0 + E(G->self)->ammo_cells))
	{
		// return; // nothing in it
		QCPP_LEAVE(); return;
	}
	// cu_item = spawn();
	cu_item = QBUILTINI(qb::spawn);
	// cu_item.origin = self.origin - '0 0 24';
	QSETV3(cu_item, fld::origin, 791526, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 24.0f));
	// if (coop != 1)
	if (G->coop != 1.0f)
	{
		// cu_item.items = self.weapon;
		QSETF(cu_item, fld::items, 791531, E(G->self)->weapon);
		// if (cu_item.items == cu_IT_AXE)
		if (E(cu_item)->items == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// cu_item.netname = cu_string_null;
			QSETI(cu_item, fld::netname, 791536, G->cu_string_null);
			// else if (cu_item.items == cu_IT_SHOTGUN)
		}
		else if (E(cu_item)->items == G->TRUE_)
		{
			// cu_item.netname = "Shotgun";
			QSETI(cu_item, fld::netname, 791542, QSTR(54095, "Shotgun"));
			// else if (cu_item.items == cu_IT_SUPER_SHOTGUN)
		}
		else if (E(cu_item)->items == G->VR_ATT_DAGGER_)
		{
			// cu_item.netname = "Double-Barrelled Shotgun";
			QSETI(cu_item, fld::netname, 791548, QSTR(75773, "Double-Barrelled Shotgun"));
			// else if (cu_item.items == cu_IT_NAILGUN)
		}
		else if (E(cu_item)->items == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// cu_item.netname = "Nailgun";
			QSETI(cu_item, fld::netname, 791554, QSTR(54102, "Nailgun"));
			// else if (cu_item.items == cu_IT_SUPER_NAILGUN)
		}
		else if (E(cu_item)->items == G->FL_CLIENT_)
		{
			// cu_item.netname = "Perforator";
			QSETI(cu_item, fld::netname, 791560, QSTR(75735, "Perforator"));
			// else if (cu_item.items == cu_IT_GRENADE_LAUNCHER)
		}
		else if (E(cu_item)->items == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// cu_item.netname = "Grenade Launcher";
			QSETI(cu_item, fld::netname, 791566, QSTR(54110, "Grenade Launcher"));
			// else if (cu_item.items == cu_IT_ROCKET_LAUNCHER)
		}
		else if (E(cu_item)->items == G->FL_MONSTER_)
		{
			// cu_item.netname = "Rocket Launcher";
			QSETI(cu_item, fld::netname, 791572, QSTR(54116, "Rocket Launcher"));
			// else if (cu_item.items == cu_IT_LIGHTNING)
		}
		else if (E(cu_item)->items == G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// cu_item.netname = "Thunderbolt";
			QSETI(cu_item, fld::netname, 791578, QSTR(54121, "Thunderbolt"));
			// else
			// cu_item.netname = cu_string_null;
		}
		else
		{
			QSETI(cu_item, fld::netname, 791581, G->cu_string_null);
			// if (coop == 1)
		}
	}
	if (G->coop == 1.0f)
	{
		// self.ammo_shells = floor(self.ammo_shells / 2);
		F(OFS_RETURN) = qbi::floor(E(G->self)->ammo_shells / 2.0f);
		QSETF(G->self, fld::ammo_shells, 791588, F(OFS_RETURN));
		// self.ammo_nails = floor(self.ammo_nails / 2);
		F(OFS_RETURN) = qbi::floor(E(G->self)->ammo_nails / 2.0f);
		QSETF(G->self, fld::ammo_nails, 791593, F(OFS_RETURN));
	}
	// cu_item.ammo_shells = self.ammo_shells;
	QSETF(cu_item, fld::ammo_shells, 791596, E(G->self)->ammo_shells);
	// cu_item.ammo_nails = self.ammo_nails;
	QSETF(cu_item, fld::ammo_nails, 791599, E(G->self)->ammo_nails);
	// cu_item.ammo_rockets = self.ammo_rockets;
	QSETF(cu_item, fld::ammo_rockets, 791602, E(G->self)->ammo_rockets);
	// cu_item.ammo_cells = self.ammo_cells;
	QSETF(cu_item, fld::ammo_cells, 791605, E(G->self)->ammo_cells);
	// cu_item.velocity_z = 300;
	QSETF(cu_item, fld::velocity_z, 791607, 300.0f);
	// cu_item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(cu_item, fld::velocity_x, 791612, -100.0f + t0);
	// cu_item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(cu_item, fld::velocity_y, 791617, -100.0f + t0);
	// cu_item.flags = cu_FL_ITEM;
	QSETF(cu_item, fld::flags, 791619, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// cu_item.solid = cu_SOLID_TRIGGER;
	QSETF(cu_item, fld::solid, 791621, G->TRUE_);
	// cu_item.movetype = cu_MOVETYPE_TOSS;
	QSETF(cu_item, fld::movetype, 791623, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel (cu_item, "progs/backpack.mdl");
	QBUILTIN(qb::setmodel, cu_item, QSTR(54033, "progs/backpack.mdl"));
	// setsize (cu_item, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, cu_item, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// cu_item.touch = cu_BackpackTouch;
	QSETI(cu_item, fld::touch, 791632, G->cu_BackpackTouch);
	// if (self.flags & cu_FL_CLIENT)
	if ((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// cu_item.colormap = self.colormap;
		QSETF(cu_item, fld::colormap, 791639, E(G->self)->colormap);
		// cu_item.skin = 3;
		QSETF(cu_item, fld::skin, 791641, 3.0f);
		// if (coop == 1)
		if (G->coop == 1.0f)
		{
			// cu_item.cu_buddy = self;
			QSETI(cu_item, fld::cu_buddy, 791645, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_item.nextthink = time + 116; // remove after 2 minutes
	}
	QSETF(cu_item, fld::nextthink, 791649, G->time + 116.0f);
	// cu_item.think = cu_ItemDespawnBlink; // blink 4 times
	QSETI(cu_item, fld::think, 791651, G->cu_ItemDespawnBlink);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_print_quant ()
{
	float *const qg = qcvm->globals;
	qc::cu_print_quant (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void cu_BackpackTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_BackpackTouch ();
	QCPP_DONEG();
}
void cu_BackpackAutoTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_BackpackAutoTouch ();
	QCPP_DONEG();
}
void cu_item_backpack ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_backpack ();
	QCPP_DONEG();
}
void cu_DropBackpack ()
{
	float *const qg = qcvm->globals;
	qc::cu_DropBackpack ();
	QCPP_DONEG();
}
} // namespace qct
