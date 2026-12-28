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
constexpr int monster_spikemine = 7037;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm demon_ddeath_wav {55572}; // "demon/ddeath.wav"
constexpr game::StrImm demon_dhit2_wav {55573}; // "demon/dhit2.wav"
constexpr game::StrImm demon_djump_wav {55574}; // "demon/djump.wav"
constexpr game::StrImm demon_dpain1_wav {55575}; // "demon/dpain1.wav"
constexpr game::StrImm demon_idle1_wav {55576}; // "demon/idle1.wav"
constexpr game::StrImm demon_sight2_wav {53632}; // "demon/sight2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm sound_demon_ddeath_wav {62246}; // "sound/demon/ddeath.wav"
constexpr game::StrImm sound_demon_dhit2_wav {62205}; // "sound/demon/dhit2.wav"
constexpr game::StrImm sound_demon_djump_wav {62206}; // "sound/demon/djump.wav"
constexpr game::StrImm sound_demon_dpain1_wav {62247}; // "sound/demon/dpain1.wav"
constexpr game::StrImm sound_demon_idle1_wav {62248}; // "sound/demon/idle1.wav"
constexpr game::StrImm sound_demon_sight2_wav {62249}; // "sound/demon/sight2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_mon_spike.qc:33
void monster_spikemine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_spikemine);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/demon/ddeath.wav", "sound/demon/dhit2.wav", "sound/demon/djump.wav", "sound/demon/dpain1.wav") && VR_Has4("sound/demon/i
	t0 = qc::VR_Has4 (qstr::sound_demon_ddeath_wav,
	                  qstr::sound_demon_dhit2_wav,
	                  qstr::sound_demon_djump_wav,
	                  qstr::sound_demon_dpain1_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_demon_idle1_wav, qstr::sound_demon_sight2_wav, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/demon.mdl");
	bi::precache_model (qstr::progs_demon_mdl);
	// precache_model("progs/h_demon.mdl");
	bi::precache_model (qstr::progs_h_demon_mdl);
	// precache_sound("demon/ddeath.wav");
	bi::precache_sound (qstr::demon_ddeath_wav);
	// precache_sound("demon/dhit2.wav");
	bi::precache_sound (qstr::demon_dhit2_wav);
	// precache_sound("demon/djump.wav");
	bi::precache_sound (qstr::demon_djump_wav);
	// precache_sound("demon/dpain1.wav");
	bi::precache_sound (qstr::demon_dpain1_wav);
	// precache_sound("demon/idle1.wav");
	bi::precache_sound (qstr::demon_idle1_wav);
	// precache_sound("demon/sight2.wav");
	bi::precache_sound (qstr::demon_sight2_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/demon.mdl");
	bi::setmodel (self, qstr::progs_demon_mdl);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	bi::setsize (self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void monster_spikemine ()
{
	float* const qg = qcvm->globals;
	qc::monster_spikemine (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
