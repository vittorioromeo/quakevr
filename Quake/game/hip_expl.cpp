// hip_expl.cpp -- the game code of QuakeC's hip_expl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/weapons.h"
#include "gview/hip_expl.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int exploder_fire = 6509;
constexpr int exploder_use = 6510;
constexpr int func_exploder = 6511;
constexpr int multi_exploder_fire = 6512;
constexpr int multi_explosion = 6513;
constexpr int multi_exploder_use = 6514;
constexpr int func_multi_exploder = 6515;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exploder {62098}; // "exploder"
constexpr game::StrImm misc_longexpl_wav {61175}; // "misc/longexpl.wav"
constexpr game::StrImm misc_shortexp_wav {61174}; // "misc/shortexp.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_expl.qc:11
void exploder_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::exploder_fire);
	int t0 = G->self.ofs ();
	G->activator = G->other;
	qc::SUB_UseTargets ();
	G->self = Ent (t0);
	G->other = G->self;
	if (E (G->self)->dmg < 120.0f)
	{
		qc::sound (G->self, qk::CHAN_AUTO, qstr::misc_shortexp_wav, E (G->self)->volume, E (G->self)->speed);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_AUTO, qstr::misc_longexpl_wav, E (G->self)->volume, E (G->self)->speed);
	}
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->other);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::USE_PARTICLES) != 0.0f)
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	qc::BecomeExplosion (game::self ());
}

// hip_expl.qc:38
void exploder_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::exploder_use);
	if (E (G->self)->delay != 0.0f)
	{
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		game::self ().set (&qfields::delay, 0.0f);
		game::self ().set (&qfields::think, game::Fn (fnum::exploder_fire));
		return;
	}
	qc::exploder_fire ();
}

/*QUAKED func_exploder (0.4 0 0) (0 0 0) (8 8 8) particles
  Spawns an explosion when triggered.  Triggers any targets.

  "dmg" specifies how much damage to cause.  Negative values
  indicate no damage.  Default or 0 indicates 120.
  "volume" volume at which to play explosions (default 1.0)
  "speed" attenuation for explosions (default normal)
*/
// hip_expl.qc:60
void func_exploder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_exploder);
	bi::precache_sound (qstr::misc_shortexp_wav);
	bi::precache_sound (qstr::misc_longexpl_wav);
	self.set (&qfields::classname, qstr::exploder);
	self.set (&qfields::use, game::Fn (fnum::exploder_use));
	if (self->dmg == 0.0f)
	{
		self.set (&qfields::dmg, 120.0f);
	}
	if (self->dmg < 0.0f)
	{
		self.set (&qfields::dmg, 0.0f);
	}
	if (self->speed == 0.0f)
	{
		self.set (&qfields::speed, 1.0f);
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
}

// hip_expl.qc:85
void multi_exploder_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_exploder_fire);
	int t0;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->wait);
	if (E (G->self)->state == 0.0f)
	{
		game::self ().set (&qfields::state, 1.0f);
		game::self ().set (&qfields::duration, G->time + E (G->self)->duration);
		t0 = G->self.ofs ();
		G->activator = G->other;
		qc::SUB_UseTargets ();
		G->self = Ent (t0);
		G->other = G->self;
	}
	if (G->time > E (G->self)->duration)
	{
		bi::remove (G->self);
		return;
	}
	int expl = bi::spawn ().ofs ();
	Ent (expl).set (&qfields::owner, E (G->self)->owner);
	Ent (expl).set (&qfields::dmg, E (G->self)->dmg);
	QSETF (expl,
	       fld::origin_x,
	       366950,
	       E (G->self)->absmin.x + (qbi::random () * (E (G->self)->absmax.x - E (G->self)->absmin.x)));
	QSETF (expl,
	       fld::origin_y,
	       366959,
	       E (G->self)->absmin.y + (qbi::random () * (E (G->self)->absmax.y - E (G->self)->absmin.y)));
	QSETF (expl,
	       fld::origin_z,
	       366968,
	       E (G->self)->absmin.z + (qbi::random () * (E (G->self)->absmax.z - E (G->self)->absmin.z)));
	qc::sound (Ent (expl), qk::CHAN_VOICE, qstr::misc_shortexp_wav, E (G->self)->volume, E (G->self)->speed);
	qc::T_RadiusDamage (Ent (expl), Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->other);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::USE_PARTICLES) != 0.0f)
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
		qc::WriteVec3 (to::everyoneLossy (), E (expl)->origin);
	}
	t0 = G->self.ofs ();
	G->self = Ent (expl);
	qc::BecomeExplosion (game::self ());
	G->self = Ent (t0);
}

// hip_expl.qc:126
void multi_explosion (glm::vec3 loc, float rad, float damage, float dur, float pause, float vol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_explosion);
	int t0 = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	QSETV3 (G->self, fld::origin_x, 367002, loc);
	game::self ().set (&qfields::dmg, damage);
	game::self ().set (&qfields::duration, dur);
	game::self ().set (&qfields::wait, pause);
	game::self ().set (&qfields::owner, G->world);
	game::self ().set (&qfields::absmin, E (G->self)->origin - (rad * glm::vec3 (1.0f, 1.0f, 1.0f)));
	game::self ().set (&qfields::absmax, E (G->self)->origin + (rad * glm::vec3 (1.0f, 1.0f, 1.0f)));
	game::self ().set (&qfields::think, game::Fn (fnum::multi_exploder_fire));
	game::self ().set (&qfields::volume, vol);
	qc::multi_exploder_fire ();
	G->self = Ent (t0);
}

// hip_expl.qc:145
void multi_exploder_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_exploder_use);
	if (E (G->self)->delay != 0.0f)
	{
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		game::self ().set (&qfields::delay, 0.0f);
		game::self ().set (&qfields::think, game::Fn (fnum::multi_exploder_fire));
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::multi_exploder_fire));
	qc::multi_exploder_fire ();
}

/*QUAKED func_multi_exploder (0.4 0 0) ?
  Spawns an explosion when triggered.  Triggers any targets.
  size of brush determines where explosions will occur.

  "dmg" specifies how much damage to cause from each explosion
  Negative values indicate no damage.  Default or 0 indicates 120.
  "delay" delay before exploding (Default 0 seconds)
  "duration" how long to explode for(Default 1 second)
  "wait" time between each explosion (default 0.25 seconds)
  "volume" volume to play explosion sound at (default 0.5)
  "speed" attenuation for explosions (default normal)

*/
// hip_expl.qc:173
void func_multi_exploder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_multi_exploder);
	bi::precache_sound (qstr::misc_shortexp_wav);
	bi::precache_sound (qstr::misc_longexpl_wav);
	self.set (&qfields::classname, qstr::exploder);
	self.set (&qfields::use, game::Fn (fnum::multi_exploder_use));
	bi::setmodel (self, self->model);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::modelindex, 0.0f);
	self.set (&qfields::model, qstr::empty);
	if (self->dmg == 0.0f)
	{
		self.set (&qfields::dmg, 120.0f);
	}
	if (self->dmg < 0.0f)
	{
		self.set (&qfields::dmg, 0.0f);
	}
	if (self->duration == 0.0f)
	{
		self.set (&qfields::duration, 1.0f);
	}
	if (self->speed == 0.0f)
	{
		self.set (&qfields::speed, 1.0f);
	}
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, 0.5f);
	}
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 0.25f);
	}
	self.set (&qfields::state, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
