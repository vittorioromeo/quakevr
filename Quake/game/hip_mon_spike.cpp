// hip_mon_spike.cpp -- the game code of QuakeC's hip_mon_spike.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "gview/hip_mon_spike.h"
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
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int monster_spikemine = 7037;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// hip_mon_spike.qc:33
void monster_spikemine ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_spikemine, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/demon/ddeath.wav", "sound/demon/dhit2.wav", "sound/demon/djump.wav", "sound/demon/dpain1.wav") && VR_Has4("sound/demon/i
	t0 = qc::VR_Has4(QSTR(62246, "sound/demon/ddeath.wav"), QSTR(62205, "sound/demon/dhit2.wav"), QSTR(62206, "sound/demon/djump.wav"), QSTR(62247, "sound/demon/dpain1.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62248, "sound/demon/idle1.wav"), QSTR(62249, "sound/demon/sight2.wav"), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model("progs/demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(55468, "progs/demon.mdl"));
	// precache_model("progs/h_demon.mdl");
	QBUILTIN(qb::precache_model, QSTR(53708, "progs/h_demon.mdl"));
	// precache_sound("demon/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55572, "demon/ddeath.wav"));
	// precache_sound("demon/dhit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55573, "demon/dhit2.wav"));
	// precache_sound("demon/djump.wav");
	QBUILTIN(qb::precache_sound, QSTR(55574, "demon/djump.wav"));
	// precache_sound("demon/dpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55575, "demon/dpain1.wav"));
	// precache_sound("demon/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55576, "demon/idle1.wav"));
	// precache_sound("demon/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53632, "demon/sight2.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/demon.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55468, "progs/demon.mdl"));
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void monster_spikemine ()
{
	float *const qg = qcvm->globals;
	qc::monster_spikemine ();
	QCPP_DONEG();
}
} // namespace qct
