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
constexpr int remove = 14;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_spawn = 9832;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_hipspawn.qc:54
void ad_func_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_spawn, 2);
	const Ent self = game::self ();
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[FUNC_SPAWN]\b ("); dprint(self.ad_spawnclassname);
		QBUILTIN(qb::dprint, QSTR(66947, "............ ("));
		QBUILTIN(qb::dprint, self->ad_spawnclassname.bits ());
		// dprint(") - Missing targetname!\n");
		QBUILTIN(qb::dprint, QSTR(66948, ") - Missing targetname!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (!self.ad_spawnfunction) {
	if (!self->ad_spawnfunction)
	{
		// dprint("\b[FUNC_SPAWN]\b ("); dprint(self.ad_spawnclassname);
		QBUILTIN(qb::dprint, QSTR(66947, "............ ("));
		QBUILTIN(qb::dprint, self->ad_spawnclassname.bits ());
		// dprint(") - Random monster not supported!\n");
		QBUILTIN(qb::dprint, QSTR(66949, ") - Random monster not supported!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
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
