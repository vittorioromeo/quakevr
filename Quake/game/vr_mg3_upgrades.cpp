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
namespace fld
{
constexpr int classname = 28;
constexpr int origin_z = 12;
} // namespace fld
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
	if (QCPP_SEQ (G->mapname, qstr::map1))
	{
		return 1.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map2))
	{
		return 2.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map2b))
	{
		return 8192.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map3))
	{
		return 4.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map4))
	{
		return 8.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map5))
	{
		return 16.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map6))
	{
		return 32.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map7))
	{
		return 64.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::map8))
	{
		return 128.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::secret1))
	{
		return 256.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::secret2))
	{
		return 512.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::secret3))
	{
		return 1024.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::secret4))
	{
		return 2048.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::secret5))
	{
		return 4096.0f;
	}
	if (QCPP_SEQ (G->mapname, qstr::secret6))
	{
		return 16384.0f;
	}
	bi::dprint (bi::sprintf (qstr::mg3_no_upgrade_flag_for_map, G->mapname));
	return 0.0f;
}

// vr_mg3_upgrades.qc:54
float MG3_ApplyUpgrade (float kind, Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ApplyUpgrade);
	if (kind == qk::MG3_UPGRADE_HEALTH)
	{
		client.set (&qfields::max_health, qc::VR_MaxHealth (client));
		int oo = G->other.ofs ();
		G->other = client;
		qc::T_Heal (client, E (client)->max_health, 0.0f);
		G->other = Ent (oo);
		return E (client)->max_health;
	}
	float cap = qc::VR_MaxAmmo (client, kind);
	if (kind == qk::AID_SHELLS)
	{
		client.set (&qfields::ammo_shells, cap);
		return cap;
	}
	if (kind == qk::AID_NAILS)
	{
		client.set (&qfields::ammo_nails, cap);
		return cap;
	}
	if (kind == qk::AID_ROCKETS)
	{
		client.set (&qfields::ammo_rockets, cap);
		return cap;
	}
	if (kind == qk::AID_CELLS)
	{
		client.set (&qfields::ammo_cells, cap);
	}
	return cap;
}

// vr_mg3_upgrades.qc:69
void MG3_UpgradeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeTouch);
	if (QCPP_SNE (E (G->other)->classname, qstr::player) || (E (G->other)->health <= 0.0f) ||
	    QCPP_SEQ (E (G->self)->model, G->string_null))
	{
		return;
	}
	// (itemTouch: its targets fire; one already had is used up too)
	G->item_taken = 1.0f;
	float mask = qc::MG3_UpgradeMask (E (G->self)->MG3_upgrade_kind);
	if ((float)((int)mask & (int)E (G->self)->upgrade_flag) != 0.0f)
	{
		if (E (G->other)->ishuman != 0.0f)
		{
			bi::MG3_sprint_args (G->other, qstr::mg3_qc_upgrade_fail.id (), E (G->self)->netname.bits ());
		}
	}
	else
	{
		qc::MG3_SetUpgradeMask (E (G->self)->MG3_upgrade_kind, (float)((int)mask | (int)E (G->self)->upgrade_flag));
		float newmax = qc::MG3_ApplyUpgrade (E (G->self)->MG3_upgrade_kind, G->other);
		if (!QI (qc::MG3_Campaign ()))
		{
			if (E (G->other)->ishuman != 0.0f)
			{
				bi::sprintf (qstr::ammo_backpack_filled_to_s_nl, bi::ftos (newmax).bits ());
				qc::sprint (G->other, Str (QI (F (OFS_RETURN))));
			}
		}
		else if (E (G->other)->ishuman != 0.0f)
		{
			bi::MG3_sprint_args (G->other,
			                     qstr::mg3_qc_upgrade_success.id (),
			                     E (G->self)->netname.bits (),
			                     bi::ftos (newmax).bits ());
		}
	}
	qc::VRItemPickupHaptic (G->other);
	qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, qstr::bf_nl);
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	qc::bound_other_ammo ();
	G->self = G->other;
	qc::W_SetCurrentAmmo (game::self ());
	G->self = Ent (os);
	G->other = Ent (oo);
	game::self ().set (&qfields::model, G->string_null);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
}

// vr_mg3_upgrades.qc:96
void MG3_UpgradeStart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeStart);
	if (!QI (bi::find (G->world, fld::classname, qstr::player).bits ()))
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	float t90 = qc::MG3_UpgradeMask (self->MG3_upgrade_kind);
	if ((float)((int)t90 & (int)self->upgrade_flag) != 0.0f)
	{
		self.set (&qfields::alpha, 0.600000024f);
	}
	self.set (&qfields::handtouch, game::Fn (fnum::MG3_UpgradeTouch));
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

// vr_mg3_upgrades.qc:107
void MG3_UpgradeSpawn (Ent self, float kind, Str mdl, Str owned, Str snd, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_UpgradeSpawn);
	if (!QI (qc::MG3_Campaign ()))
	{
		float t1 = QCPP_SEQ (owned, qstr::empty);
		if (((!G->vr_spawn_live) || t1) || !qc::VR_Has (owned))
		{
			bi::remove (self);
			return;
		}
		mdl = owned;
	}
	bi::precache_model (mdl);
	bi::precache_sound (snd);
	if (!QI (self->upgrade_flag))
	{
		self.set (&qfields::upgrade_flag, qc::MG3_UpgradeFlag ());
	}
	else
	{
		bi::dprint (
		    bi::sprintf (qstr::s_using_overridden_upgrade_flag_g, self->classname.bits (), self->upgrade_flag, self->origin));
	}
	self.set (&qfields::MG3_upgrade_kind, kind);
	self.set (&qfields::netname, name);
	self.set (&qfields::noise, snd);
	bi::setmodel (self, mdl);
	if (kind == qk::MG3_UPGRADE_HEALTH)
	{
		QSETF (self, fld::origin_z, 155473, self->origin.z + 8.0f);
		bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -8.0f), glm::vec3 (16.0f, 16.0f, 48.0f));
	}
	else
	{
		bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	}
	self.set (&qfields::think, game::Fn (fnum::MG3_UpgradeStart));
	self.set (&qfields::nextthink, G->time + 0.5f);
}

/*QUAKED item_upgrade_health (0 .5 .8) (0 0 0) (32 32 32)
Dawn of the Machine: health capacity upgrade (+10 health capacity, once per map; heals to the new capacity).
*/
// vr_mg3_upgrades.qc:130
void item_upgrade_health (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_upgrade_health);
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
	                      qk::AID_ROCKETS,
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
