// vr_mg_corpses.cpp -- the game code of QuakeC's vr_mg_corpses.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/combat.h"
#include "decls/vr_mg3.h"
#include "gview/vr_mg_corpses.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int MG_poses = 10556;
} // namespace g
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int misc_corpse = 1774;
constexpr int VR_MG_PlacedBody = 1775;
constexpr int demon_die = 5008;
constexpr int dog_die = 5105;
constexpr int enf_die = 5227;
constexpr int hknight_die = 5392;
constexpr int knight_die = 5601;
constexpr int ogre_die = 5749;
constexpr int shalrath_die = 5882;
constexpr int sham_die = 5985;
constexpr int army_die = 6102;
constexpr int wiz_die = 6247;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_corpse_with_invalid_style {55484}; // "misc_corpse with invalid style."
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_enforcer_mdl {55470}; // "progs/enforcer.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm progs_soldier_mdl {55480}; // "progs/soldier.mdl"
constexpr game::StrImm progs_wizard_mdl {55481}; // "progs/wizard.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_mg_corpses.qc:80
void misc_corpse (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_corpse);
	if (!G->vr_spawn_live && !qc::MG_WorldGuard (self))
	{
		return;
	}
	// Dawn of the Machine: not with this many runes
	if (qc::MG3_RuneRemoved (self) != 0.0f)
	{
		return;
	}
	if (self->style < 0.0f || self->style >= 38.0f)
	{
		bi::objerror (qstr::misc_corpse_with_invalid_style);
		return;
	}
	float t0 = self->style * 2.0f;
	float t1 = F (g::MG_poses + game::arrayIndex (t0, 76));
	float t2 = F (g::MG_poses + game::arrayIndex (t0 + 1.0f, 76));
	int pose = QI (t1);
	float pose_frame = t2;
	bi::precache_model (Str (pose));
	self.set (&qfields::frame, pose_frame);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self, Str (pose));
	qc::VR_MG_PlacedBody (self);
}

// vr_mg_corpses.qc:105
void VR_MG_PlacedBody (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MG_PlacedBody);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_corpse_placed)))
	{
		return;
	}
	int m = self->model.id ();
	if (QCPP_SEQ (m, qstr::progs_soldier_mdl))
	{
		self.set (&qfields::classname, qstr::monster_army);
		self.set (&qfields::th_die, game::Fn (fnum::army_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_ogre_mdl))
	{
		self.set (&qfields::classname, qstr::monster_ogre);
		self.set (&qfields::th_die, game::Fn (fnum::ogre_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_knight_mdl))
	{
		self.set (&qfields::classname, qstr::monster_knight);
		self.set (&qfields::th_die, game::Fn (fnum::knight_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_hknight_mdl))
	{
		self.set (&qfields::classname, qstr::monster_hell_knight);
		self.set (&qfields::th_die, game::Fn (fnum::hknight_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_enforcer_mdl))
	{
		self.set (&qfields::classname, qstr::monster_enforcer);
		self.set (&qfields::th_die, game::Fn (fnum::enf_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_dog_mdl))
	{
		self.set (&qfields::classname, qstr::monster_dog);
		self.set (&qfields::th_die, game::Fn (fnum::dog_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_demon_mdl))
	{
		self.set (&qfields::classname, qstr::monster_demon1);
		self.set (&qfields::th_die, game::Fn (fnum::demon_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_shambler_mdl))
	{
		self.set (&qfields::classname, qstr::monster_shambler);
		self.set (&qfields::th_die, game::Fn (fnum::sham_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_shalrath_mdl))
	{
		self.set (&qfields::classname, qstr::monster_shalrath);
		self.set (&qfields::th_die, game::Fn (fnum::shalrath_die));
	}
	else if (QCPP_SEQ (m, qstr::progs_wizard_mdl))
	{
		self.set (&qfields::classname, qstr::monster_wizard);
		self.set (&qfields::th_die, game::Fn (fnum::wiz_die));
		// (a player's body keeps misc_corpse: the global ragdoll settings)
	}
	else if (QI (QCPP_SNE (m, qstr::progs_player_mdl)))
	{
		return;
	}
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::health, -1.0f);
	self.set (&qfields::vr_corpse_placed, 1.0f);
	self.set (&qfields::vr_corpse_since, G->time);
	// (lying still: its low box, its corpse health, not solid but touchable, takes damage)
	qc::VR_Corpse_Arm (self);
	if (QI (QCPP_SNE (G->vr_corpse_head, qstr::empty)))
	{
		bi::precache_model (G->vr_corpse_head);
	}
	bi::precache_model (G->vr_corpse_gib1);
	bi::precache_model (G->vr_corpse_gib2);
	bi::precache_model (G->vr_corpse_gib3);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
