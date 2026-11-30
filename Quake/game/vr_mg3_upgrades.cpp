// vr_mg3_upgrades.cpp -- the game code of QuakeC's vr_mg3_upgrades.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int max_health = 79;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int model = 29;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int nextthink = 46;
constexpr int alpha = 662;
constexpr int handtouch = 120;
constexpr int upgrade_flag = 2014;
constexpr int MG3_upgrade_kind = 2015;
constexpr int netname = 74;
constexpr int noise = 101;
constexpr int origin_z = 12;
constexpr int think = 44;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int MG3_sprint_args = 1922;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_upgrades.qc:30
float MG3_UpgradeFlag ()
{
	QCPP_ENTERF(1921, 2);
	// if(mapname == "map1") return 1;
	if (QCPP_SEQ(G->mapname, QSTR(55736, "map1")))
	{
		return QRET(1.0f);
	}
	// if(mapname == "map2") return 2;
	if (QCPP_SEQ(G->mapname, QSTR(55737, "map2")))
	{
		return QRET(2.0f);
	}
	// if(mapname == "map2b") return 8192;
	if (QCPP_SEQ(G->mapname, QSTR(55738, "map2b")))
	{
		return QRET(8192.0f);
	}
	// if(mapname == "map3") return 4;
	if (QCPP_SEQ(G->mapname, QSTR(55739, "map3")))
	{
		return QRET(4.0f);
	}
	// if(mapname == "map4") return 8;
	if (QCPP_SEQ(G->mapname, QSTR(55740, "map4")))
	{
		return QRET(8.0f);
	}
	// if(mapname == "map5") return 16;
	if (QCPP_SEQ(G->mapname, QSTR(55741, "map5")))
	{
		return QRET(16.0f);
	}
	// if(mapname == "map6") return 32;
	if (QCPP_SEQ(G->mapname, QSTR(55742, "map6")))
	{
		return QRET(32.0f);
	}
	// if(mapname == "map7") return 64;
	if (QCPP_SEQ(G->mapname, QSTR(55743, "map7")))
	{
		return QRET(64.0f);
	}
	// if(mapname == "map8") return 128;
	if (QCPP_SEQ(G->mapname, QSTR(55744, "map8")))
	{
		return QRET(128.0f);
	}
	// if(mapname == "secret1") return 256;
	if (QCPP_SEQ(G->mapname, QSTR(55745, "secret1")))
	{
		return QRET(256.0f);
	}
	// if(mapname == "secret2") return 512;
	if (QCPP_SEQ(G->mapname, QSTR(55746, "secret2")))
	{
		return QRET(512.0f);
	}
	// if(mapname == "secret3") return 1024;
	if (QCPP_SEQ(G->mapname, QSTR(55747, "secret3")))
	{
		return QRET(1024.0f);
	}
	// if(mapname == "secret4") return 2048;
	if (QCPP_SEQ(G->mapname, QSTR(55748, "secret4")))
	{
		return QRET(2048.0f);
	}
	// if(mapname == "secret5") return 4096;
	if (QCPP_SEQ(G->mapname, QSTR(55749, "secret5")))
	{
		return QRET(4096.0f);
	}
	// if(mapname == "secret6") return 16384;
	if (QCPP_SEQ(G->mapname, QSTR(55750, "secret6")))
	{
		return QRET(16384.0f);
	}
	// dprint(sprintf("MG3: no upgrade flag for map %s\n", mapname));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55751, "MG3: no upgrade flag for map %s\n"), G->mapname));
	// return 0;
	return QRET(0.0f);
}

// vr_mg3_upgrades.qc:54
float MG3_ApplyUpgrade (float kind, int client)
{
	QCPP_ENTERF(1923, 2);
	float cap;
	int oo;
	// if(kind == MG3_UPGRADE_HEALTH) {
	if (kind == G->cVR_OffHand)
	{
		// client.max_health = VR_MaxHealth(client);
		F(OFS_RETURN) = qc::VR_MaxHealth(client);
		QSETF(client, fld::max_health, 155283, F(OFS_RETURN));
		// entity oo = other; other = client; T_Heal(client, client.max_health, FALSE); other = oo;
		oo = G->other;
		G->other = client;
		qc::T_Heal(client, E(client)->max_health, G->cVR_OffHand);
		G->other = oo;
		// return client.max_health;
		return QRET(E(client)->max_health);
	}
	// float cap = VR_MaxAmmo(client, kind);
	cap = qc::VR_MaxAmmo(client, kind);
	// if(kind == AID_SHELLS) client.ammo_shells = cap;
	if (kind == G->TRUE_)
	{
		QSETF(client, fld::ammo_shells, 155300, cap);
		// return cap;
		return QRET(cap);
	}
	// else if(kind == AID_NAILS) client.ammo_nails = cap;
	if (kind == G->VR_ATT_DAGGER_)
	{
		QSETF(client, fld::ammo_nails, 155305, cap);
		// return cap;
		return QRET(cap);
	}
	// else if(kind == AID_ROCKETS) client.ammo_rockets = cap;
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QSETF(client, fld::ammo_rockets, 155310, cap);
		// return cap;
		return QRET(cap);
	}
	// else if(kind == AID_CELLS) client.ammo_cells = cap;
	if (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETF(client, fld::ammo_cells, 155315, cap);
	}
	// return cap;
	return QRET(cap);
}

// vr_mg3_upgrades.qc:69
void MG3_UpgradeTouch ()
{
	QCPP_ENTERF(1924, 3);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float mask, newmax;
	int os, oo, t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ(E(G->self)->model, G->string_null);
	}
	if (QF(t0) || t1)
	{
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire; one already had is used up too)
	G->item_taken = G->TRUE_;
	// float mask = MG3_UpgradeMask(self.MG3_upgrade_kind);
	mask = qc::MG3_UpgradeMask(E(G->self)->MG3_upgrade_kind);
	// if(mask & self.upgrade_flag) {
	if ((float)((int)mask & (int)E(G->self)->upgrade_flag) != 0.0f)
	{
		// if(other.ishuman) MG3_sprint_args(other, "$mg3_qc_upgrade_fail", self.netname);
		if (E(G->other)->ishuman != 0.0f)
		{
			QBUILTIN(qb::MG3_sprint_args, G->other, QSTR(55752, "$mg3_qc_upgrade_fail"), QF(E(G->self)->netname));
		}
		// } else {
		// MG3_SetUpgradeMask(self.MG3_upgrade_kind, mask | self.upgrade_flag);
	}
	else
	{
		qc::MG3_SetUpgradeMask(E(G->self)->MG3_upgrade_kind, (float)((int)mask | (int)E(G->self)->upgrade_flag));
		// float newmax = MG3_ApplyUpgrade(self.MG3_upgrade_kind, other);
		newmax = qc::MG3_ApplyUpgrade(E(G->self)->MG3_upgrade_kind, G->other);
		// if(!MG3_Campaign()) { if(other.ishuman) sprint(other, sprintf("Ammo backpack: filled to %s\n", ftos(newmax))); }
		t0 = QI(qc::MG3_Campaign());
		if (!t0)
		{
			if (E(G->other)->ishuman != 0.0f)
			{
				QBUILTIN(qb::ftos, newmax);
				QBUILTIN(qb::sprintf, QSTR(55753, "Ammo backpack: filled to %s\n"), F(OFS_RETURN));
				qc::sprint(G->other, QI(F(OFS_RETURN)));
			}
			// else if(other.ishuman) MG3_sprint_args(other, "$mg3_qc_upgrade_success", self.netname, ftos(newmax));
		}
		else if (E(G->other)->ishuman != 0.0f)
		{
			QBUILTIN(qb::ftos, newmax);
			QBUILTIN(qb::MG3_sprint_args, G->other, QSTR(55754, "$mg3_qc_upgrade_success"), QF(E(G->self)->netname), F(OFS_RETURN));
		}
		// VRItemPickupHaptic(other);
	}
	qc::VRItemPickupHaptic(G->other);
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// entity os = self, oo = other;
	os = G->self;
	oo = G->other;
	// bound_other_ammo();
	qc::bound_other_ammo();
	// self = other; W_SetCurrentAmmo(); self = os; other = oo;
	G->self = G->other;
	qc::W_SetCurrentAmmo();
	G->self = os;
	G->other = oo;
	// self.model = string_null;
	QSETI(G->self, fld::model, 155398, G->string_null);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 155400, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_upgrades.qc:96
void MG3_UpgradeStart ()
{
	QCPP_ENTERF(1925, 4);
	float t0;
	// if(!VR_Player()) { self.nextthink = time + 0.1; return; }
	t0 = QBUILTINF(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		QSETF(G->self, fld::nextthink, 155410, G->time + 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if(MG3_UpgradeMask(self.MG3_upgrade_kind) & self.upgrade_flag) self.alpha = 0.6;
	F(OFS_RETURN) = qc::MG3_UpgradeMask(E(G->self)->MG3_upgrade_kind);
	if ((float)((int)F(OFS_RETURN) & (int)E(G->self)->upgrade_flag) != 0.0f)
	{
		QSETF(G->self, fld::alpha, 155419, 0.600000024f);
	}
	// self.handtouch = MG3_UpgradeTouch;
	QSETI(G->self, fld::handtouch, 155421, G->MG3_UpgradeTouch);
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_upgrades.qc:107
void MG3_UpgradeSpawn (float kind, int mdl, int owned, int snd, int name)
{
	QCPP_ENTERF(1926, 1);
	float t0, t1;
	// if(!MG3_Campaign())
	t0 = qc::MG3_Campaign();
	if (!QI(t0))
	{
		// if(!vr_spawn_live || owned == "" || !VR_Has(owned)) { remove(self); return; }
		t1 = QCPP_SEQ(owned, QSTR(53425, ""));
		if (((!G->vr_spawn_live) || t1) || !qc::VR_Has(owned))
		{
			QBUILTIN(qb::remove, G->self);
			QCPP_LEAVE(); return;
		}
		// mdl = owned;
		mdl = owned;
	}
	// precache_model(mdl);
	QBUILTIN(qb::precache_model, mdl);
	// precache_sound(snd);
	QBUILTIN(qb::precache_sound, snd);
	// if(!self.upgrade_flag) self.upgrade_flag = MG3_UpgradeFlag();
	if (!QI(E(G->self)->upgrade_flag))
	{
		F(OFS_RETURN) = qc::MG3_UpgradeFlag();
		QSETF(G->self, fld::upgrade_flag, 155450, F(OFS_RETURN));
		// else dprint(sprintf("%s using overridden upgrade flag %g at %v\n", self.classname, self.upgrade_flag, self.origin));
	}
	else
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55755, "%s using overridden upgrade flag %g at %v\n"), QF(E(G->self)->classname), E(G->self)->upgrade_flag, E(G->self)->origin));
		// self.MG3_upgrade_kind = kind;
	}
	QSETF(G->self, fld::MG3_upgrade_kind, 155460, kind);
	// self.netname = name;
	QSETI(G->self, fld::netname, 155462, name);
	// self.noise = snd;
	QSETI(G->self, fld::noise, 155464, snd);
	// setmodel(self, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
	// if(kind == MG3_UPGRADE_HEALTH) { self.origin_z += 8; setsize(self, '-16 -16 -8', '16 16 48'); }
	if (kind == G->cVR_OffHand)
	{
		QSETF(G->self, fld::origin_z, 155473, E(G->self)->origin.z + 8.0f);
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -8.0f), glm::vec3(16.0f, 16.0f, 48.0f));
		// else setsize(self, '-16 -16 0', '16 16 56');
	}
	else
	{
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
		// self.think = MG3_UpgradeStart;
	}
	QSETI(G->self, fld::think, 155484, G->MG3_UpgradeStart);
	// self.nextthink = time + 0.5;
	QSETF(G->self, fld::nextthink, 155487, G->time + 0.5f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_upgrade_health (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: health capacity upgrade (+10 health capacity, once per map; heals to the new capacity).
*/
// vr_mg3_upgrades.qc:130
void item_upgrade_health ()
{
	QCPP_ENTERF(1927, 6);
	// void() item_upgrade_health = { MG3_UpgradeSpawn(MG3_UPGRADE_HEALTH, "progs/item_h_player.mdl", "", "player/tornoff2.wav", "$mg3_qc_upgrade_health"); };
	F(OFS_PARM0) = G->cVR_OffHand;
	I(OFS_PARM1) = QSTR(55762, "progs/item_h_player.mdl");
	I(OFS_PARM2) = QSTR(53425, "");
	I(OFS_PARM3) = QSTR(55763, "player/tornoff2.wav");
	I(OFS_PARM4) = QSTR(55764, "$mg3_qc_upgrade_health");
	QCPP_CALL(155495, 5, qct::MG3_UpgradeSpawn);
	QCPP_LEAVE(); return;
}

/*QUAKED item_upgrade_shells (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: shell capacity upgrade (+10 shells capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:135
void item_upgrade_shells ()
{
	QCPP_ENTERF(1928, 6);
	// void() item_upgrade_shells = { MG3_UpgradeSpawn(AID_SHELLS, "progs/backpackshells.mdl", "owned/mg3/progs/backpackshells.mdl", "weapons/lock4.wav", "$mg3_qc_upgr
	F(OFS_PARM0) = G->TRUE_;
	I(OFS_PARM1) = QSTR(55765, "progs/backpackshells.mdl");
	I(OFS_PARM2) = QSTR(55766, "owned/mg3/progs/backpackshells.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55767, "$mg3_qc_upgrade_shell");
	QCPP_CALL(155502, 5, qct::MG3_UpgradeSpawn);
	QCPP_LEAVE(); return;
}

/*QUAKED item_upgrade_nails (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: nail capacity upgrade (+10 nails capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:140
void item_upgrade_nails ()
{
	QCPP_ENTERF(1929, 6);
	// void() item_upgrade_nails = { MG3_UpgradeSpawn(AID_NAILS, "progs/backpacknails.mdl", "owned/mg3/progs/backpacknails.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	I(OFS_PARM1) = QSTR(55768, "progs/backpacknails.mdl");
	I(OFS_PARM2) = QSTR(55769, "owned/mg3/progs/backpacknails.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55770, "$mg3_qc_upgrade_nail");
	QCPP_CALL(155509, 5, qct::MG3_UpgradeSpawn);
	QCPP_LEAVE(); return;
}

/*QUAKED item_upgrade_rockets (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: rocket capacity upgrade (+10 rockets capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:145
void item_upgrade_rockets ()
{
	QCPP_ENTERF(1930, 6);
	// void() item_upgrade_rockets = { MG3_UpgradeSpawn(AID_ROCKETS, "progs/backpacker.mdl", "owned/mg3/progs/backpacker.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_ro
	F(OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	I(OFS_PARM1) = QSTR(55771, "progs/backpacker.mdl");
	I(OFS_PARM2) = QSTR(55772, "owned/mg3/progs/backpacker.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55773, "$mg3_qc_upgrade_rocket");
	QCPP_CALL(155516, 5, qct::MG3_UpgradeSpawn);
	QCPP_LEAVE(); return;
}

/*QUAKED item_upgrade_cells (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: cell capacity upgrade (+10 cells capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:150
void item_upgrade_cells ()
{
	QCPP_ENTERF(1931, 6);
	// void() item_upgrade_cells = { MG3_UpgradeSpawn(AID_CELLS, "progs/backpackcells.mdl", "owned/mg3/progs/backpackcells.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM1) = QSTR(55774, "progs/backpackcells.mdl");
	I(OFS_PARM2) = QSTR(55775, "owned/mg3/progs/backpackcells.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55776, "$mg3_qc_upgrade_cell");
	QCPP_CALL(155523, 5, qct::MG3_UpgradeSpawn);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_UpgradeFlag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_UpgradeFlag ();
}
void MG3_ApplyUpgrade ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_ApplyUpgrade (F(OFS_PARM0), I(OFS_PARM1));
}
void MG3_UpgradeTouch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_UpgradeTouch ();
	QCPP_DONEG();
}
void MG3_UpgradeStart ()
{
	float *const qg = qcvm->globals;
	qc::MG3_UpgradeStart ();
	QCPP_DONEG();
}
void MG3_UpgradeSpawn ()
{
	float *const qg = qcvm->globals;
	qc::MG3_UpgradeSpawn (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void item_upgrade_health ()
{
	float *const qg = qcvm->globals;
	qc::item_upgrade_health ();
	QCPP_DONEG();
}
void item_upgrade_shells ()
{
	float *const qg = qcvm->globals;
	qc::item_upgrade_shells ();
	QCPP_DONEG();
}
void item_upgrade_nails ()
{
	float *const qg = qcvm->globals;
	qc::item_upgrade_nails ();
	QCPP_DONEG();
}
void item_upgrade_rockets ()
{
	float *const qg = qcvm->globals;
	qc::item_upgrade_rockets ();
	QCPP_DONEG();
}
void item_upgrade_cells ()
{
	float *const qg = qcvm->globals;
	qc::item_upgrade_cells ();
	QCPP_DONEG();
}
} // namespace qct
