// vr_mg3_upgrades.cpp -- the game code of QuakeC's vr_mg3_upgrades.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_upgrades.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int origin_z = 12;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_UpgradeFlag = 1921;
constexpr int MG3_ApplyUpgrade = 1923;
constexpr int MG3_UpgradeTouch = 1924;
constexpr int MG3_UpgradeStart = 1925;
constexpr int MG3_UpgradeSpawn = 1926;
constexpr int item_upgrade_health = 1927;
constexpr int item_upgrade_shells = 1928;
constexpr int item_upgrade_nails = 1929;
constexpr int item_upgrade_rockets = 1930;
constexpr int item_upgrade_cells = 1931;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_upgrades.qc:30
float MG3_UpgradeFlag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeFlag, 2);
	// if(mapname == "map1") return 1;
	if (QCPP_SEQ(G->mapname, QSTR(55736, "map1")))
	{
		return 1.0f;
	}
	// if(mapname == "map2") return 2;
	if (QCPP_SEQ(G->mapname, QSTR(55737, "map2")))
	{
		return 2.0f;
	}
	// if(mapname == "map2b") return 8192;
	if (QCPP_SEQ(G->mapname, QSTR(55738, "map2b")))
	{
		return 8192.0f;
	}
	// if(mapname == "map3") return 4;
	if (QCPP_SEQ(G->mapname, QSTR(55739, "map3")))
	{
		return 4.0f;
	}
	// if(mapname == "map4") return 8;
	if (QCPP_SEQ(G->mapname, QSTR(55740, "map4")))
	{
		return 8.0f;
	}
	// if(mapname == "map5") return 16;
	if (QCPP_SEQ(G->mapname, QSTR(55741, "map5")))
	{
		return 16.0f;
	}
	// if(mapname == "map6") return 32;
	if (QCPP_SEQ(G->mapname, QSTR(55742, "map6")))
	{
		return 32.0f;
	}
	// if(mapname == "map7") return 64;
	if (QCPP_SEQ(G->mapname, QSTR(55743, "map7")))
	{
		return 64.0f;
	}
	// if(mapname == "map8") return 128;
	if (QCPP_SEQ(G->mapname, QSTR(55744, "map8")))
	{
		return 128.0f;
	}
	// if(mapname == "secret1") return 256;
	if (QCPP_SEQ(G->mapname, QSTR(55745, "secret1")))
	{
		return 256.0f;
	}
	// if(mapname == "secret2") return 512;
	if (QCPP_SEQ(G->mapname, QSTR(55746, "secret2")))
	{
		return 512.0f;
	}
	// if(mapname == "secret3") return 1024;
	if (QCPP_SEQ(G->mapname, QSTR(55747, "secret3")))
	{
		return 1024.0f;
	}
	// if(mapname == "secret4") return 2048;
	if (QCPP_SEQ(G->mapname, QSTR(55748, "secret4")))
	{
		return 2048.0f;
	}
	// if(mapname == "secret5") return 4096;
	if (QCPP_SEQ(G->mapname, QSTR(55749, "secret5")))
	{
		return 4096.0f;
	}
	// if(mapname == "secret6") return 16384;
	if (QCPP_SEQ(G->mapname, QSTR(55750, "secret6")))
	{
		return 16384.0f;
	}
	// dprint(sprintf("MG3: no upgrade flag for map %s\n", mapname));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55751, "MG3: no upgrade flag for map %s\n"), G->mapname));
	// return 0;
	return 0.0f;
}

// vr_mg3_upgrades.qc:54
float MG3_ApplyUpgrade (float kind, int client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ApplyUpgrade, 2);
	float cap;
	int oo;
	// if(kind == MG3_UPGRADE_HEALTH) {
	if (kind == G->cVR_OffHand)
	{
		// client.max_health = VR_MaxHealth(client);
		F(OFS_RETURN) = qc::VR_MaxHealth(client);
		Ent (client).set (&qfields::max_health, F(OFS_RETURN));
		// entity oo = other; other = client; T_Heal(client, client.max_health, FALSE); other = oo;
		oo = G->other.ofs ();
		G->other = Ent (client);
		qc::T_Heal(client, E(client)->max_health, G->cVR_OffHand);
		G->other = Ent (oo);
		// return client.max_health;
		return E(client)->max_health;
	}
	// float cap = VR_MaxAmmo(client, kind);
	cap = qc::VR_MaxAmmo(client, kind);
	// if(kind == AID_SHELLS) client.ammo_shells = cap;
	if (kind == G->TRUE_)
	{
		Ent (client).set (&qfields::ammo_shells, cap);
		// return cap;
		return cap;
	}
	// else if(kind == AID_NAILS) client.ammo_nails = cap;
	if (kind == G->VR_ATT_DAGGER_)
	{
		Ent (client).set (&qfields::ammo_nails, cap);
		// return cap;
		return cap;
	}
	// else if(kind == AID_ROCKETS) client.ammo_rockets = cap;
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		Ent (client).set (&qfields::ammo_rockets, cap);
		// return cap;
		return cap;
	}
	// else if(kind == AID_CELLS) client.ammo_cells = cap;
	if (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		Ent (client).set (&qfields::ammo_cells, cap);
	}
	// return cap;
	return cap;
}

// vr_mg3_upgrades.qc:69
void MG3_UpgradeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeTouch, 3);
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
		return;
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
			QBUILTIN(qb::MG3_sprint_args, G->other, QSTR(55752, "$mg3_qc_upgrade_fail"), E(G->self)->netname.bits ());
		}
		// } else {
		// MG3_SetUpgradeMask(self.MG3_upgrade_kind, mask | self.upgrade_flag);
	}
	else
	{
		qc::MG3_SetUpgradeMask(E(G->self)->MG3_upgrade_kind, (float)((int)mask | (int)E(G->self)->upgrade_flag));
		// float newmax = MG3_ApplyUpgrade(self.MG3_upgrade_kind, other);
		newmax = qc::MG3_ApplyUpgrade(E(G->self)->MG3_upgrade_kind, G->other.ofs ());
		// if(!MG3_Campaign()) { if(other.ishuman) sprint(other, sprintf("Ammo backpack: filled to %s\n", ftos(newmax))); }
		t0 = QI(qc::MG3_Campaign());
		if (!t0)
		{
			if (E(G->other)->ishuman != 0.0f)
			{
				QBUILTIN(qb::ftos, newmax);
				QBUILTIN(qb::sprintf, QSTR(55753, "Ammo backpack: filled to %s\n"), F(OFS_RETURN));
				qc::sprint(G->other.ofs (), QI(F(OFS_RETURN)));
			}
			// else if(other.ishuman) MG3_sprint_args(other, "$mg3_qc_upgrade_success", self.netname, ftos(newmax));
		}
		else if (E(G->other)->ishuman != 0.0f)
		{
			QBUILTIN(qb::ftos, newmax);
			QBUILTIN(qb::MG3_sprint_args, G->other, QSTR(55754, "$mg3_qc_upgrade_success"), E(G->self)->netname.bits (), F(OFS_RETURN));
		}
		// VRItemPickupHaptic(other);
	}
	qc::VRItemPickupHaptic(G->other.ofs ());
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// bound_other_ammo();
	qc::bound_other_ammo();
	// self = other; W_SetCurrentAmmo(); self = os; other = oo;
	G->self = G->other;
	qc::W_SetCurrentAmmo();
	G->self = Ent (os);
	G->other = Ent (oo);
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// };
}

// vr_mg3_upgrades.qc:96
void MG3_UpgradeStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeStart, 4);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Player()) { self.nextthink = time + 0.1; return; }
	t0 = QBUILTINF(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	if (!QI(t0))
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	// if(MG3_UpgradeMask(self.MG3_upgrade_kind) & self.upgrade_flag) self.alpha = 0.6;
	F(OFS_RETURN) = qc::MG3_UpgradeMask(self->MG3_upgrade_kind);
	if ((float)((int)F(OFS_RETURN) & (int)self->upgrade_flag) != 0.0f)
	{
		self.set (&qfields::alpha, 0.600000024f);
	}
	// self.handtouch = MG3_UpgradeTouch;
	self.set (&qfields::handtouch, G->MG3_UpgradeTouch);
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_mg3_upgrades.qc:107
void MG3_UpgradeSpawn (float kind, int mdl, int owned, int snd, int name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeSpawn, 1);
	const Ent self = game::self ();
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
			return;
		}
		// mdl = owned;
		mdl = owned;
	}
	// precache_model(mdl);
	QBUILTIN(qb::precache_model, mdl);
	// precache_sound(snd);
	QBUILTIN(qb::precache_sound, snd);
	// if(!self.upgrade_flag) self.upgrade_flag = MG3_UpgradeFlag();
	if (!QI(self->upgrade_flag))
	{
		F(OFS_RETURN) = qc::MG3_UpgradeFlag();
		self.set (&qfields::upgrade_flag, F(OFS_RETURN));
		// else dprint(sprintf("%s using overridden upgrade flag %g at %v\n", self.classname, self.upgrade_flag, self.origin));
	}
	else
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55755, "%s using overridden upgrade flag %g at %v\n"), self->classname.bits (), self->upgrade_flag, self->origin));
		// self.MG3_upgrade_kind = kind;
	}
	self.set (&qfields::MG3_upgrade_kind, kind);
	// self.netname = name;
	self.set (&qfields::netname, game::Str (name));
	// self.noise = snd;
	self.set (&qfields::noise, game::Str (snd));
	// setmodel(self, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
	// if(kind == MG3_UPGRADE_HEALTH) { self.origin_z += 8; setsize(self, '-16 -16 -8', '16 16 48'); }
	if (kind == G->cVR_OffHand)
	{
		QSETF(G->self, fld::origin_z, 155473, self->origin.z + 8.0f);
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -8.0f), glm::vec3(16.0f, 16.0f, 48.0f));
		// else setsize(self, '-16 -16 0', '16 16 56');
	}
	else
	{
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
		// self.think = MG3_UpgradeStart;
	}
	self.set (&qfields::think, G->MG3_UpgradeStart);
	// self.nextthink = time + 0.5;
	self.set (&qfields::nextthink, G->time + 0.5f);
	// };
}

/*QUAKED item_upgrade_health (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: health capacity upgrade (+10 health capacity, once per map; heals to the new capacity).
*/
// vr_mg3_upgrades.qc:130
void item_upgrade_health ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_health, 6);
	// void() item_upgrade_health = { MG3_UpgradeSpawn(MG3_UPGRADE_HEALTH, "progs/item_h_player.mdl", "", "player/tornoff2.wav", "$mg3_qc_upgrade_health"); };
	F(OFS_PARM0) = G->cVR_OffHand;
	I(OFS_PARM1) = QSTR(55762, "progs/item_h_player.mdl");
	I(OFS_PARM2) = QSTR(53425, "");
	I(OFS_PARM3) = QSTR(55763, "player/tornoff2.wav");
	I(OFS_PARM4) = QSTR(55764, "$mg3_qc_upgrade_health");
	QCPP_CALL(155495, 5, qct::MG3_UpgradeSpawn);
}

/*QUAKED item_upgrade_shells (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: shell capacity upgrade (+10 shells capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:135
void item_upgrade_shells ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_shells, 6);
	// void() item_upgrade_shells = { MG3_UpgradeSpawn(AID_SHELLS, "progs/backpackshells.mdl", "owned/mg3/progs/backpackshells.mdl", "weapons/lock4.wav", "$mg3_qc_upgr
	F(OFS_PARM0) = G->TRUE_;
	I(OFS_PARM1) = QSTR(55765, "progs/backpackshells.mdl");
	I(OFS_PARM2) = QSTR(55766, "owned/mg3/progs/backpackshells.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55767, "$mg3_qc_upgrade_shell");
	QCPP_CALL(155502, 5, qct::MG3_UpgradeSpawn);
}

/*QUAKED item_upgrade_nails (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: nail capacity upgrade (+10 nails capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:140
void item_upgrade_nails ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_nails, 6);
	// void() item_upgrade_nails = { MG3_UpgradeSpawn(AID_NAILS, "progs/backpacknails.mdl", "owned/mg3/progs/backpacknails.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	I(OFS_PARM1) = QSTR(55768, "progs/backpacknails.mdl");
	I(OFS_PARM2) = QSTR(55769, "owned/mg3/progs/backpacknails.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55770, "$mg3_qc_upgrade_nail");
	QCPP_CALL(155509, 5, qct::MG3_UpgradeSpawn);
}

/*QUAKED item_upgrade_rockets (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: rocket capacity upgrade (+10 rockets capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:145
void item_upgrade_rockets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_rockets, 6);
	// void() item_upgrade_rockets = { MG3_UpgradeSpawn(AID_ROCKETS, "progs/backpacker.mdl", "owned/mg3/progs/backpacker.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_ro
	F(OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	I(OFS_PARM1) = QSTR(55771, "progs/backpacker.mdl");
	I(OFS_PARM2) = QSTR(55772, "owned/mg3/progs/backpacker.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55773, "$mg3_qc_upgrade_rocket");
	QCPP_CALL(155516, 5, qct::MG3_UpgradeSpawn);
}

/*QUAKED item_upgrade_cells (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: cell capacity upgrade (+10 cells capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:150
void item_upgrade_cells ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_cells, 6);
	// void() item_upgrade_cells = { MG3_UpgradeSpawn(AID_CELLS, "progs/backpackcells.mdl", "owned/mg3/progs/backpackcells.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM1) = QSTR(55774, "progs/backpackcells.mdl");
	I(OFS_PARM2) = QSTR(55775, "owned/mg3/progs/backpackcells.mdl");
	I(OFS_PARM3) = QSTR(53947, "weapons/lock4.wav");
	I(OFS_PARM4) = QSTR(55776, "$mg3_qc_upgrade_cell");
	QCPP_CALL(155523, 5, qct::MG3_UpgradeSpawn);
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
