// hip_rubbl.cpp -- the game code of QuakeC's hip_rubbl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/hip_rubbl.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int hipRubbleTouch = 7084;
constexpr int hipThrowRubble = 7085;
constexpr int hip_rubble_use = 7086;
constexpr int func_rubble = 7087;
constexpr int func_rubble1 = 7088;
constexpr int func_rubble2 = 7089;
constexpr int func_rubble3 = 7090;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_rubble1_mdl {62092}; // "progs/rubble1.mdl"
constexpr game::StrImm progs_rubble2_mdl {62093}; // "progs/rubble2.mdl"
constexpr game::StrImm progs_rubble3_mdl {62094}; // "progs/rubble3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm rubble {62283}; // "rubble"
constexpr game::StrImm rubble1 {62284}; // "rubble1"
constexpr game::StrImm rubble2 {62285}; // "rubble2"
constexpr game::StrImm rubble3 {62286}; // "rubble3"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// hip_rubbl.qc:9
void hipRubbleTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hipRubbleTouch);
	if (E (G->self)->lip || (qbi::vlen (E (G->self)->velocity) < 10.0f))
	{
		return;
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_hit_wav, 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::lip, 1.0f);
	}
}

// hip_rubbl.qc:24
void hipThrowRubble (Ent self, Str rubblename)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hipThrowRubble);
	int newent = bi::spawn ().ofs ();
	Ent (newent).set (&qfields::origin, self->origin);
	bi::setmodel (Ent (newent), rubblename);
	bi::setsize (Ent (newent), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (newent, fld::velocity_x, 376808, 70.0f * qc::crandom ());
	QSETF (newent, fld::velocity_y, 376812, 70.0f * qc::crandom ());
	QSETF (newent, fld::velocity_z, 376817, 140.0f + (70.0f * qbi::random ()));
	Ent (newent).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (newent).set (&qfields::solid, qk::SOLID_BBOX);
	QSETF (newent, fld::avelocity_x, 376825, qbi::random () * 600.0f);
	QSETF (newent, fld::avelocity_y, 376829, qbi::random () * 600.0f);
	QSETF (newent, fld::avelocity_z, 376833, qbi::random () * 600.0f);
	Ent (newent).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (newent).set (&qfields::touch, game::Fn (fnum::hipRubbleTouch));
	Ent (newent).set (&qfields::nextthink, (G->time + 13.0f) + (qbi::random () * 10.0f));
	Ent (newent).set (&qfields::frame, 0.0f);
	Ent (newent).set (&qfields::flags, 0.0f);
	// hit someone yet?
	Ent (newent).set (&qfields::lip, 0.0f);
	Ent (newent).set (&qfields::dmg, self->dmg);
}

// hip_rubbl.qc:49
void hip_rubble_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hip_rubble_use);
	float index, which, t0;
	index = 0.0f;
	do
	{
		frame.loop ();
		which = self->cnt;
		if (self->cnt == 0.0f)
		{
			t0 = 3.0f * qbi::random ();
			which = 1.0f + t0;
			which = qbi::floor (which);
		}
		if (which == 1.0f)
		{
			qc::hipThrowRubble (self, Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
		}
		else if (which == 2.0f)
		{
			qc::hipThrowRubble (self, Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
		}
		else
		{
			qc::hipThrowRubble (self, Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
		}
		index = index + 1.0f;
	} while (index < self->count);
}

/*QUAKED func_rubble (0.4 0.4 0.2) (0 0 0) (32 32 32)
  Spawns random sized rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:86
void func_rubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rubble);
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
	bi::precache_sound (qstr::zombie_z_hit_wav);
	self.set (&qfields::classname, qstr::rubble);
	self.set (&qfields::cnt, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::hip_rubble_use));
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
}

/*QUAKED func_rubble1 (0.4 0.4 0.2) (0 0 0) (8 8 8)
  Spawns small rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:104
void func_rubble1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rubble1);
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	bi::precache_sound (qstr::zombie_z_hit_wav);
	self.set (&qfields::classname, qstr::rubble1);
	self.set (&qfields::cnt, 1.0f);
	self.set (&qfields::use, game::Fn (fnum::hip_rubble_use));
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
}

/*QUAKED func_rubble2 (0.4 0.4 0.2) (0 0 0) (16 16 16)
  Spawns medium rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:120
void func_rubble2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rubble2);
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
	bi::precache_sound (qstr::zombie_z_hit_wav);
	self.set (&qfields::classname, qstr::rubble2);
	self.set (&qfields::cnt, 2.0f);
	self.set (&qfields::use, game::Fn (fnum::hip_rubble_use));
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
}

/*QUAKED func_rubble3 (0.4 0.4 0.2) (0 0 0) (32 32 32)
  Spawns large rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:136
void func_rubble3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_rubble3);
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
	bi::precache_sound (qstr::zombie_z_hit_wav);
	self.set (&qfields::classname, qstr::rubble3);
	self.set (&qfields::cnt, 3.0f);
	self.set (&qfields::use, game::Fn (fnum::hip_rubble_use));
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
