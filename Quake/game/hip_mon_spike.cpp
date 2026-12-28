// hip_mon_spike.cpp -- the game code of QuakeC's hip_mon_spike.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "gview/hip_mon_spike.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int monster_spikemine = 7037;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_mon_spike.qc:33
void monster_spikemine (Ent self)
{
	QCPP_FN (monster_spikemine);
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/demon/ddeath.wav", "sound/demon/dhit2.wav", "sound/demon/djump.wav", "sound/demon/dpain1.wav") && VR_Has4("sound/demon/i
	float t0 = qc::VR_Has4 (QS ("sound/demon/ddeath.wav"),
	                        QS ("sound/demon/dhit2.wav"),
	                        QS ("sound/demon/djump.wav"),
	                        QS ("sound/demon/dpain1.wav"));
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (QS ("sound/demon/idle1.wav"), QS ("sound/demon/sight2.wav"), QS (""), QS (""));
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), QS ("Hipnotic"))))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (QS ("progs/demon.mdl"));
	bi::precache_model (QS ("progs/h_demon.mdl"));
	bi::precache_sound (QS ("demon/ddeath.wav"));
	bi::precache_sound (QS ("demon/dhit2.wav"));
	bi::precache_sound (QS ("demon/djump.wav"));
	bi::precache_sound (QS ("demon/dpain1.wav"));
	bi::precache_sound (QS ("demon/idle1.wav"));
	bi::precache_sound (QS ("demon/sight2.wav"));
	qc::monster_add_to_counter (self);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, QS ("progs/demon.mdl"));
	bi::setsize (self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
