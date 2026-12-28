// vr_mg3_upgrades.cpp -- the game code of QuakeC's vr_mg3_upgrades.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ammo_backpack_filled_to_s_nl {55753}; // "Ammo backpack: filled to %s\n"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm map1 {55736}; // "map1"
constexpr game::StrImm map2 {55737}; // "map2"
constexpr game::StrImm map2b {55738}; // "map2b"
constexpr game::StrImm map3 {55739}; // "map3"
constexpr game::StrImm map4 {55740}; // "map4"
constexpr game::StrImm map5 {55741}; // "map5"
constexpr game::StrImm map6 {55742}; // "map6"
constexpr game::StrImm map7 {55743}; // "map7"
constexpr game::StrImm map8 {55744}; // "map8"
constexpr game::StrImm mg3_no_upgrade_flag_for_map {55751}; // "MG3: no upgrade flag for map %s\n"
constexpr game::StrImm mg3_qc_upgrade_cell {55776}; // "$mg3_qc_upgrade_cell"
constexpr game::StrImm mg3_qc_upgrade_fail {55752}; // "$mg3_qc_upgrade_fail"
constexpr game::StrImm mg3_qc_upgrade_health {55764}; // "$mg3_qc_upgrade_health"
constexpr game::StrImm mg3_qc_upgrade_nail {55770}; // "$mg3_qc_upgrade_nail"
constexpr game::StrImm mg3_qc_upgrade_rocket {55773}; // "$mg3_qc_upgrade_rocket"
constexpr game::StrImm mg3_qc_upgrade_shell {55767}; // "$mg3_qc_upgrade_shell"
constexpr game::StrImm mg3_qc_upgrade_success {55754}; // "$mg3_qc_upgrade_success"
constexpr game::StrImm owned_mg3_progs_backpackcells_mdl {55775}; // "owned/mg3/progs/backpackcells.mdl"
constexpr game::StrImm owned_mg3_progs_backpacker_mdl {55772}; // "owned/mg3/progs/backpacker.mdl"
constexpr game::StrImm owned_mg3_progs_backpacknails_mdl {55769}; // "owned/mg3/progs/backpacknails.mdl"
constexpr game::StrImm owned_mg3_progs_backpackshells_mdl {55766}; // "owned/mg3/progs/backpackshells.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm progs_backpackcells_mdl {55774}; // "progs/backpackcells.mdl"
constexpr game::StrImm progs_backpacker_mdl {55771}; // "progs/backpacker.mdl"
constexpr game::StrImm progs_backpacknails_mdl {55768}; // "progs/backpacknails.mdl"
constexpr game::StrImm progs_backpackshells_mdl {55765}; // "progs/backpackshells.mdl"
constexpr game::StrImm progs_item_h_player_mdl {55762}; // "progs/item_h_player.mdl"
constexpr game::StrImm s_using_overridden_upgrade_flag_g {55755}; // "%s using overridden upgrade flag %g at %v\n"
constexpr game::StrImm secret1 {55745}; // "secret1"
constexpr game::StrImm secret2 {55746}; // "secret2"
constexpr game::StrImm secret3 {55747}; // "secret3"
constexpr game::StrImm secret4 {55748}; // "secret4"
constexpr game::StrImm secret5 {55749}; // "secret5"
constexpr game::StrImm secret6 {55750}; // "secret6"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_upgrades.qc:30
float MG3_UpgradeFlag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeFlag);
	// if(mapname == "map1") return 1;
	if (QCPP_SEQ (G->mapname, qstr::map1))
	{
		return 1.0f;
	}
	// if(mapname == "map2") return 2;
	if (QCPP_SEQ (G->mapname, qstr::map2))
	{
		return 2.0f;
	}
	// if(mapname == "map2b") return 8192;
	if (QCPP_SEQ (G->mapname, qstr::map2b))
	{
		return 8192.0f;
	}
	// if(mapname == "map3") return 4;
	if (QCPP_SEQ (G->mapname, qstr::map3))
	{
		return 4.0f;
	}
	// if(mapname == "map4") return 8;
	if (QCPP_SEQ (G->mapname, qstr::map4))
	{
		return 8.0f;
	}
	// if(mapname == "map5") return 16;
	if (QCPP_SEQ (G->mapname, qstr::map5))
	{
		return 16.0f;
	}
	// if(mapname == "map6") return 32;
	if (QCPP_SEQ (G->mapname, qstr::map6))
	{
		return 32.0f;
	}
	// if(mapname == "map7") return 64;
	if (QCPP_SEQ (G->mapname, qstr::map7))
	{
		return 64.0f;
	}
	// if(mapname == "map8") return 128;
	if (QCPP_SEQ (G->mapname, qstr::map8))
	{
		return 128.0f;
	}
	// if(mapname == "secret1") return 256;
	if (QCPP_SEQ (G->mapname, qstr::secret1))
	{
		return 256.0f;
	}
	// if(mapname == "secret2") return 512;
	if (QCPP_SEQ (G->mapname, qstr::secret2))
	{
		return 512.0f;
	}
	// if(mapname == "secret3") return 1024;
	if (QCPP_SEQ (G->mapname, qstr::secret3))
	{
		return 1024.0f;
	}
	// if(mapname == "secret4") return 2048;
	if (QCPP_SEQ (G->mapname, qstr::secret4))
	{
		return 2048.0f;
	}
	// if(mapname == "secret5") return 4096;
	if (QCPP_SEQ (G->mapname, qstr::secret5))
	{
		return 4096.0f;
	}
	// if(mapname == "secret6") return 16384;
	if (QCPP_SEQ (G->mapname, qstr::secret6))
	{
		return 16384.0f;
	}
	// dprint(sprintf("MG3: no upgrade flag for map %s\n", mapname));
	bi::dprint (bi::sprintf (qstr::mg3_no_upgrade_flag_for_map, G->mapname));
	// return 0;
	return 0.0f;
}

// vr_mg3_upgrades.qc:54
float MG3_ApplyUpgrade (float kind, Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ApplyUpgrade);
	float cap;
	int oo;
	// if(kind == MG3_UPGRADE_HEALTH) {
	if (kind == qk::MG3_UPGRADE_HEALTH)
	{
		// client.max_health = VR_MaxHealth(client);
		client.set (&qfields::max_health, qc::VR_MaxHealth (client));
		// entity oo = other; other = client; T_Heal(client, client.max_health, FALSE); other = oo;
		oo = G->other.ofs ();
		G->other = client;
		qc::T_Heal (client, E (client)->max_health, 0.0f);
		G->other = Ent (oo);
		// return client.max_health;
		return E (client)->max_health;
	}
	// float cap = VR_MaxAmmo(client, kind);
	cap = qc::VR_MaxAmmo (client, kind);
	// if(kind == AID_SHELLS) client.ammo_shells = cap;
	if (kind == qk::AID_SHELLS)
	{
		client.set (&qfields::ammo_shells, cap);
		// return cap;
		return cap;
	}
	// else if(kind == AID_NAILS) client.ammo_nails = cap;
	if (kind == qk::AID_NAILS)
	{
		client.set (&qfields::ammo_nails, cap);
		// return cap;
		return cap;
	}
	// else if(kind == AID_ROCKETS) client.ammo_rockets = cap;
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		client.set (&qfields::ammo_rockets, cap);
		// return cap;
		return cap;
	}
	// else if(kind == AID_CELLS) client.ammo_cells = cap;
	if (kind == qk::AID_CELLS)
	{
		client.set (&qfields::ammo_cells, cap);
	}
	// return cap;
	return cap;
}

// vr_mg3_upgrades.qc:69
void MG3_UpgradeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeTouch);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float mask, newmax;
	int os, oo, t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ (E (G->self)->model, G->string_null);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire; one already had is used up too)
	G->item_taken = 1.0f;
	// float mask = MG3_UpgradeMask(self.MG3_upgrade_kind);
	mask = qc::MG3_UpgradeMask (E (G->self)->MG3_upgrade_kind);
	// if(mask & self.upgrade_flag) {
	if ((float)((int)mask & (int)E (G->self)->upgrade_flag) != 0.0f)
	{
		// if(other.ishuman) MG3_sprint_args(other, "$mg3_qc_upgrade_fail", self.netname);
		if (E (G->other)->ishuman != 0.0f)
		{
			bi::MG3_sprint_args (G->other, qstr::mg3_qc_upgrade_fail.id (), E (G->self)->netname.bits ());
		}
		// } else {
		// MG3_SetUpgradeMask(self.MG3_upgrade_kind, mask | self.upgrade_flag);
	}
	else
	{
		qc::MG3_SetUpgradeMask (E (G->self)->MG3_upgrade_kind, (float)((int)mask | (int)E (G->self)->upgrade_flag));
		// float newmax = MG3_ApplyUpgrade(self.MG3_upgrade_kind, other);
		newmax = qc::MG3_ApplyUpgrade (E (G->self)->MG3_upgrade_kind, G->other);
		// if(!MG3_Campaign()) { if(other.ishuman) sprint(other, sprintf("Ammo backpack: filled to %s\n", ftos(newmax))); }
		t0 = QI (qc::MG3_Campaign ());
		if (!t0)
		{
			if (E (G->other)->ishuman != 0.0f)
			{
				bi::sprintf (qstr::ammo_backpack_filled_to_s_nl, bi::ftos (newmax).bits ());
				qc::sprint (G->other, Str (QI (F (OFS_RETURN))));
			}
			// else if(other.ishuman) MG3_sprint_args(other, "$mg3_qc_upgrade_success", self.netname, ftos(newmax));
		}
		else if (E (G->other)->ishuman != 0.0f)
		{
			bi::MG3_sprint_args (G->other,
			                     qstr::mg3_qc_upgrade_success.id (),
			                     E (G->self)->netname.bits (),
			                     bi::ftos (newmax).bits ());
		}
		// VRItemPickupHaptic(other);
	}
	qc::VRItemPickupHaptic (G->other);
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// bound_other_ammo();
	qc::bound_other_ammo ();
	// self = other; W_SetCurrentAmmo(); self = os; other = oo;
	G->self = G->other;
	qc::W_SetCurrentAmmo (game::self ());
	G->self = Ent (os);
	G->other = Ent (oo);
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// };
}

// vr_mg3_upgrades.qc:96
void MG3_UpgradeStart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeStart);
	float t0;
	// if(!VR_Player()) { self.nextthink = time + 0.1; return; }
	t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
	if (!QI (t0))
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	// if(MG3_UpgradeMask(self.MG3_upgrade_kind) & self.upgrade_flag) self.alpha = 0.6;
	F (OFS_RETURN) = qc::MG3_UpgradeMask (self->MG3_upgrade_kind);
	if ((float)((int)F (OFS_RETURN) & (int)self->upgrade_flag) != 0.0f)
	{
		self.set (&qfields::alpha, 0.600000024f);
	}
	// self.handtouch = MG3_UpgradeTouch;
	self.set (&qfields::handtouch, G->MG3_UpgradeTouch);
	// StartItem();
	qc::StartItem (self);
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_mg3_upgrades.qc:107
void MG3_UpgradeSpawn (Ent self, float kind, Str mdl, Str owned, Str snd, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeSpawn);
	float t0, t1;
	// if(!MG3_Campaign())
	t0 = qc::MG3_Campaign ();
	if (!QI (t0))
	{
		// if(!vr_spawn_live || owned == "" || !VR_Has(owned)) { remove(self); return; }
		t1 = QCPP_SEQ (owned, qstr::empty);
		if (((!G->vr_spawn_live) || t1) || !qc::VR_Has (owned))
		{
			bi::remove (self);
			return;
		}
		// mdl = owned;
		mdl = owned;
	}
	// precache_model(mdl);
	bi::precache_model (mdl);
	// precache_sound(snd);
	bi::precache_sound (snd);
	// if(!self.upgrade_flag) self.upgrade_flag = MG3_UpgradeFlag();
	if (!QI (self->upgrade_flag))
	{
		self.set (&qfields::upgrade_flag, qc::MG3_UpgradeFlag ());
		// else dprint(sprintf("%s using overridden upgrade flag %g at %v\n", self.classname, self.upgrade_flag, self.origin));
	}
	else
	{
		bi::dprint (
		    bi::sprintf (qstr::s_using_overridden_upgrade_flag_g, self->classname.bits (), self->upgrade_flag, self->origin));
		// self.MG3_upgrade_kind = kind;
	}
	self.set (&qfields::MG3_upgrade_kind, kind);
	// self.netname = name;
	self.set (&qfields::netname, name);
	// self.noise = snd;
	self.set (&qfields::noise, snd);
	// setmodel(self, mdl);
	bi::setmodel (self, mdl);
	// if(kind == MG3_UPGRADE_HEALTH) { self.origin_z += 8; setsize(self, '-16 -16 -8', '16 16 48'); }
	if (kind == qk::MG3_UPGRADE_HEALTH)
	{
		QSETF (self, fld::origin_z, 155473, self->origin.z + 8.0f);
		bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -8.0f), glm::vec3 (16.0f, 16.0f, 48.0f));
		// else setsize(self, '-16 -16 0', '16 16 56');
	}
	else
	{
		bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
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
void item_upgrade_health (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_health);
	// void() item_upgrade_health = { MG3_UpgradeSpawn(MG3_UPGRADE_HEALTH, "progs/item_h_player.mdl", "", "player/tornoff2.wav", "$mg3_qc_upgrade_health"); };
	qc::MG3_UpgradeSpawn (self,
	                      qk::MG3_UPGRADE_HEALTH,
	                      qstr::progs_item_h_player_mdl,
	                      qstr::empty,
	                      qstr::player_tornoff2_wav,
	                      qstr::mg3_qc_upgrade_health);
}

/*QUAKED item_upgrade_shells (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: shell capacity upgrade (+10 shells capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:135
void item_upgrade_shells (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_shells);
	// void() item_upgrade_shells = { MG3_UpgradeSpawn(AID_SHELLS, "progs/backpackshells.mdl", "owned/mg3/progs/backpackshells.mdl", "weapons/lock4.wav", "$mg3_qc_upgr
	qc::MG3_UpgradeSpawn (self,
	                      qk::AID_SHELLS,
	                      qstr::progs_backpackshells_mdl,
	                      qstr::owned_mg3_progs_backpackshells_mdl,
	                      qstr::weapons_lock4_wav,
	                      qstr::mg3_qc_upgrade_shell);
}

/*QUAKED item_upgrade_nails (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: nail capacity upgrade (+10 nails capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:140
void item_upgrade_nails (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_nails);
	// void() item_upgrade_nails = { MG3_UpgradeSpawn(AID_NAILS, "progs/backpacknails.mdl", "owned/mg3/progs/backpacknails.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_
	qc::MG3_UpgradeSpawn (self,
	                      qk::AID_NAILS,
	                      qstr::progs_backpacknails_mdl,
	                      qstr::owned_mg3_progs_backpacknails_mdl,
	                      qstr::weapons_lock4_wav,
	                      qstr::mg3_qc_upgrade_nail);
}

/*QUAKED item_upgrade_rockets (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: rocket capacity upgrade (+10 rockets capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:145
void item_upgrade_rockets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_rockets);
	// void() item_upgrade_rockets = { MG3_UpgradeSpawn(AID_ROCKETS, "progs/backpacker.mdl", "owned/mg3/progs/backpacker.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_ro
	qc::MG3_UpgradeSpawn (self,
	                      G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
	                      qstr::progs_backpacker_mdl,
	                      qstr::owned_mg3_progs_backpacker_mdl,
	                      qstr::weapons_lock4_wav,
	                      qstr::mg3_qc_upgrade_rocket);
}

/*QUAKED item_upgrade_cells (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: cell capacity upgrade (+10 cells capacity, once per map; fills it).
*/
// vr_mg3_upgrades.qc:150
void item_upgrade_cells (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_cells);
	// void() item_upgrade_cells = { MG3_UpgradeSpawn(AID_CELLS, "progs/backpackcells.mdl", "owned/mg3/progs/backpackcells.mdl", "weapons/lock4.wav", "$mg3_qc_upgrade_
	qc::MG3_UpgradeSpawn (self,
	                      qk::AID_CELLS,
	                      qstr::progs_backpackcells_mdl,
	                      qstr::owned_mg3_progs_backpackcells_mdl,
	                      qstr::weapons_lock4_wav,
	                      qstr::mg3_qc_upgrade_cell);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_UpgradeFlag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_UpgradeFlag ();
}
void MG3_ApplyUpgrade ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ApplyUpgrade (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void MG3_UpgradeTouch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_UpgradeTouch ();
	QCPP_DONEG ();
}
void MG3_UpgradeStart ()
{
	float* const qg = qcvm->globals;
	qc::MG3_UpgradeStart (game::self ());
	QCPP_DONEG ();
}
void MG3_UpgradeSpawn ()
{
	float* const qg = qcvm->globals;
	qc::MG3_UpgradeSpawn (game::self (),
	                      F (OFS_PARM0),
	                      Str (I (OFS_PARM1)),
	                      Str (I (OFS_PARM2)),
	                      Str (I (OFS_PARM3)),
	                      Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void item_upgrade_health ()
{
	float* const qg = qcvm->globals;
	qc::item_upgrade_health (game::self ());
	QCPP_DONEG ();
}
void item_upgrade_shells ()
{
	float* const qg = qcvm->globals;
	qc::item_upgrade_shells (game::self ());
	QCPP_DONEG ();
}
void item_upgrade_nails ()
{
	float* const qg = qcvm->globals;
	qc::item_upgrade_nails (game::self ());
	QCPP_DONEG ();
}
void item_upgrade_rockets ()
{
	float* const qg = qcvm->globals;
	qc::item_upgrade_rockets (game::self ());
	QCPP_DONEG ();
}
void item_upgrade_cells ()
{
	float* const qg = qcvm->globals;
	qc::item_upgrade_cells (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
