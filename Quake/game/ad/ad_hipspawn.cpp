// ad_hipspawn.cpp -- the game code of QuakeC's ad/ad_hipspawn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "gview/ad/ad_hipspawn.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_spawn = 9832;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dot_dot_dot_dot_dot_dot {66947}; // "............ ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm missing_targetname_nl {66948}; // ") - Missing targetname!\n"
constexpr game::StrImm random_monster_not_supported_nl {66949}; // ") - Random monster not supported!\n"
} // namespace qstr
using game::FnFrame;
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_hipspawn.qc:54
void ad_func_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_spawn);
	const Ent self = game::self ();
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, qstr::empty))
	{
		// dprint("\b[FUNC_SPAWN]\b ("); dprint(self.ad_spawnclassname);
		bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
		bi::dprint (self->ad_spawnclassname);
		// dprint(") - Missing targetname!\n");
		bi::dprint (qstr::missing_targetname_nl);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if (!self.ad_spawnfunction) {
	if (!self->ad_spawnfunction)
	{
		// dprint("\b[FUNC_SPAWN]\b ("); dprint(self.ad_spawnclassname);
		bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
		bi::dprint (self->ad_spawnclassname);
		// dprint(") - Random monster not supported!\n");
		bi::dprint (qstr::random_monster_not_supported_nl);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.spawnflags = self.spawnflags | ad_MON_SPAWN_DELAY;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// if (self.ad_spawnsilent)
	if (self->ad_spawnsilent != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_MON_SPAWN_NOIDLE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// self.classname = self.ad_spawnclassname;
	self.set (&qfields::classname, self->ad_spawnclassname);
	// self.ad_spawnfunction();
	QCALLD(self->ad_spawnfunction);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_spawn ();
	QCPP_DONEG();
}
} // namespace qct
