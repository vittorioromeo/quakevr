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
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_mg_corpses.qc:80
void misc_corpse (Ent self)
{
	QCPP_FN (misc_corpse);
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
		bi::objerror (QS ("misc_corpse with invalid style."));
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
	QCPP_FN (VR_MG_PlacedBody);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_corpse_placed)))
	{
		return;
	}
	int m = self->model.id ();
	if (QCPP_SEQ (m, QS ("progs/soldier.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_army"));
		self.set (&qfields::th_die, game::Fn (fnum::army_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/ogre.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_ogre"));
		self.set (&qfields::th_die, game::Fn (fnum::ogre_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/knight.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_knight"));
		self.set (&qfields::th_die, game::Fn (fnum::knight_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/hknight.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_hell_knight"));
		self.set (&qfields::th_die, game::Fn (fnum::hknight_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/enforcer.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_enforcer"));
		self.set (&qfields::th_die, game::Fn (fnum::enf_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/dog.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_dog"));
		self.set (&qfields::th_die, game::Fn (fnum::dog_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/demon.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_demon1"));
		self.set (&qfields::th_die, game::Fn (fnum::demon_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/shambler.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_shambler"));
		self.set (&qfields::th_die, game::Fn (fnum::sham_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/shalrath.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_shalrath"));
		self.set (&qfields::th_die, game::Fn (fnum::shalrath_die));
	}
	else if (QCPP_SEQ (m, QS ("progs/wizard.mdl")))
	{
		self.set (&qfields::classname, QS ("monster_wizard"));
		self.set (&qfields::th_die, game::Fn (fnum::wiz_die));
		// (a player's body keeps misc_corpse: the global ragdoll settings)
	}
	else if (QI (QCPP_SNE (m, QS ("progs/player.mdl"))))
	{
		return;
	}
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::health, -1.0f);
	self.set (&qfields::vr_corpse_placed, 1.0f);
	self.set (&qfields::vr_corpse_since, G->time);
	// (lying still: its low box, its corpse health, not solid but touchable, takes damage)
	qc::VR_Corpse_Arm (self);
	if (QI (QCPP_SNE (G->vr_corpse_head, QS (""))))
	{
		bi::precache_model (G->vr_corpse_head);
	}
	bi::precache_model (G->vr_corpse_gib1);
	bi::precache_model (G->vr_corpse_gib2);
	bi::precache_model (G->vr_corpse_gib3);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
