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
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0;
	bool t1;
	// if(self.lip || vlen(self.velocity) < 10.0)
	t0 = E (G->self)->lip;
	t1 = t0 != 0.0f;
	if (!t1)
	{
		t1 = qbi::vlen (E (G->self)->velocity) < 10.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg);
		// sound(self, CHAN_WEAPON, "zombie/z_hit.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::zombie_z_hit_wav, 1.0f, qk::ATTN_NORM);
		// self.lip = TRUE;
		game::self ().set (&qfields::lip, 1.0f);
	}
	// }
}

// hip_rubbl.qc:24
void hipThrowRubble (Ent self, Str rubblename)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hipThrowRubble);
	int newent, t0, t1;
	// newent = spawn();
	newent = bi::spawn ().ofs ();
	// newent.origin = self.origin;
	Ent (newent).set (&qfields::origin, self->origin);
	// setmodel(newent, rubblename);
	bi::setmodel (Ent (newent), rubblename);
	// setsize(newent, '0 0 0', '0 0 0');
	bi::setsize (Ent (newent), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// newent.velocity_x = 70 * crandom();
	t0 = QI (70.0f * qc::crandom ());
	QSETF (newent, fld::velocity_x, 376808, QF (t0));
	// newent.velocity_y = 70 * crandom();
	t0 = QI (70.0f * qc::crandom ());
	QSETF (newent, fld::velocity_y, 376812, QF (t0));
	// newent.velocity_z = 140 + 70 * random();
	t0 = QI (70.0f * qbi::random ());
	QSETF (newent, fld::velocity_z, 376817, 140.0f + QF (t0));
	// newent.movetype = MOVETYPE_BOUNCE;
	Ent (newent).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	// newent.solid = SOLID_BBOX;
	Ent (newent).set (&qfields::solid, qk::SOLID_BBOX);
	// newent.avelocity_x = random()*600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (newent, fld::avelocity_x, 376825, QF (t0));
	// newent.avelocity_y = random()*600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (newent, fld::avelocity_y, 376829, QF (t0));
	// newent.avelocity_z = random()*600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (newent, fld::avelocity_z, 376833, QF (t0));
	// newent.think = SUB_Remove;
	Ent (newent).set (&qfields::think, G->SUB_Remove);
	// newent.touch = hipRubbleTouch;
	Ent (newent).set (&qfields::touch, G->hipRubbleTouch);
	// newent.nextthink = time + 13 + random()*10;
	t0 = QI (G->time + 13.0f);
	t1 = QI (qbi::random () * 10.0f);
	t0 = QI (QF (t0) + QF (t1));
	Ent (newent).set (&qfields::nextthink, QF (t0));
	// newent.frame = 0;
	Ent (newent).set (&qfields::frame, 0.0f);
	// newent.flags = 0;
	Ent (newent).set (&qfields::flags, 0.0f);
	// newent.lip = FALSE; // hit someone yet?
	Ent (newent).set (&qfields::lip, 0.0f);
	// newent.dmg = self.dmg;
	Ent (newent).set (&qfields::dmg, self->dmg);
	// }
}

// hip_rubbl.qc:49
void hip_rubble_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hip_rubble_use);
	float index, which, t0;
	// float index = 0;
	index = 0.0f;
	// float which = self.cnt;
	do
	{
		frame.loop ();
		which = self->cnt;
		// if(self.cnt == 0)
		if (self->cnt == 0.0f)
		{
			// which = 1 + 3*random();
			t0 = 3.0f * qbi::random ();
			which = 1.0f + t0;
			// which = floor(which);
			which = qbi::floor (which);
		}
		// if(which == 1)
		if (which == 1.0f)
		{
			// hipThrowRubble(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
			qc::hipThrowRubble (self, Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
			// else if(which == 2)
		}
		else if (which == 2.0f)
		{
			// hipThrowRubble(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
			qc::hipThrowRubble (self, Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
			// else
			// hipThrowRubble(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
		}
		else
		{
			qc::hipThrowRubble (self, Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
			// index += 1;
		}
		index = index + 1.0f;
		// while(index < self.count);
	} while (index < self->count);
	// }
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
	// precache_model(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	// precache_model(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
	// precache_model(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// self.classname = "rubble";
	self.set (&qfields::classname, qstr::rubble);
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// self.use = hip_rubble_use;
	self.set (&qfields::use, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
	// }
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
	// precache_model(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// self.classname = "rubble1";
	self.set (&qfields::classname, qstr::rubble1);
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.use = hip_rubble_use;
	self.set (&qfields::use, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
	// }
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
	// precache_model(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// self.classname = "rubble2";
	self.set (&qfields::classname, qstr::rubble2);
	// self.cnt = 2;
	self.set (&qfields::cnt, 2.0f);
	// self.use = hip_rubble_use;
	self.set (&qfields::use, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
	// }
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
	// precache_model(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// self.classname = "rubble3";
	self.set (&qfields::classname, qstr::rubble3);
	// self.cnt = 3;
	self.set (&qfields::cnt, 3.0f);
	// self.use = hip_rubble_use;
	self.set (&qfields::use, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void hipRubbleTouch ()
{
	float* const qg = qcvm->globals;
	qc::hipRubbleTouch ();
	QCPP_DONEG ();
}
void hipThrowRubble ()
{
	float* const qg = qcvm->globals;
	qc::hipThrowRubble (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void hip_rubble_use ()
{
	float* const qg = qcvm->globals;
	qc::hip_rubble_use (game::self ());
	QCPP_DONEG ();
}
void func_rubble ()
{
	float* const qg = qcvm->globals;
	qc::func_rubble (game::self ());
	QCPP_DONEG ();
}
void func_rubble1 ()
{
	float* const qg = qcvm->globals;
	qc::func_rubble1 (game::self ());
	QCPP_DONEG ();
}
void func_rubble2 ()
{
	float* const qg = qcvm->globals;
	qc::func_rubble2 (game::self ());
	QCPP_DONEG ();
}
void func_rubble3 ()
{
	float* const qg = qcvm->globals;
	qc::func_rubble3 (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
