// hip_rubbl.cpp -- the game code of QuakeC's hip_rubbl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int lip = 528;
constexpr int origin = 10;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int think = 44;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int flags = 76;
constexpr int dmg = 518;
constexpr int classname = 28;
constexpr int cnt = 519;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// hip_rubbl.qc:9
void hipRubbleTouch ()
{
	QCPP_ENTERF(7084, 3);
	float t0;
	bool t1;
	// if(self.lip || vlen(self.velocity) < 10.0)
	t0 = E(G->self)->lip;
	t1 = t0 != 0.0f;
	if (!t1)
	{
		t1 = qbi::vlen(E(G->self)->velocity) < 10.0f;
	}
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// T_Damage(other, self, self.owner, self.dmg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg);
		// sound(self, CHAN_WEAPON, "zombie/z_hit.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->TRUE_);
		// self.lip = TRUE;
		QSETF(G->self, fld::lip, 376791, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// hip_rubbl.qc:24
void hipThrowRubble (int rubblename)
{
	QCPP_ENTERF(7085, 1);
	int newent, t0, t1;
	// newent = spawn();
	newent = QBUILTINI(qb::spawn);
	// newent.origin = self.origin;
	QSETV3(newent, fld::origin, 376797, E(G->self)->origin);
	// setmodel(newent, rubblename);
	QBUILTIN(qb::setmodel, newent, rubblename);
	// setsize(newent, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, newent, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// newent.velocity_x = 70 * crandom();
	t0 = QI(70.0f * qc::crandom());
	QSETF(newent, fld::velocity_x, 376808, QF(t0));
	// newent.velocity_y = 70 * crandom();
	t0 = QI(70.0f * qc::crandom());
	QSETF(newent, fld::velocity_y, 376812, QF(t0));
	// newent.velocity_z = 140 + 70 * random();
	t0 = QI(70.0f * qbi::random());
	QSETF(newent, fld::velocity_z, 376817, 140.0f + QF(t0));
	// newent.movetype = MOVETYPE_BOUNCE;
	QSETF(newent, fld::movetype, 376819, G->MOVETYPE_BOUNCE_);
	// newent.solid = SOLID_BBOX;
	QSETF(newent, fld::solid, 376821, G->VR_ATT_DAGGER_);
	// newent.avelocity_x = random()*600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(newent, fld::avelocity_x, 376825, QF(t0));
	// newent.avelocity_y = random()*600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(newent, fld::avelocity_y, 376829, QF(t0));
	// newent.avelocity_z = random()*600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(newent, fld::avelocity_z, 376833, QF(t0));
	// newent.think = SUB_Remove;
	QSETI(newent, fld::think, 376835, G->SUB_Remove);
	// newent.touch = hipRubbleTouch;
	QSETI(newent, fld::touch, 376837, G->hipRubbleTouch);
	// newent.nextthink = time + 13 + random()*10;
	t0 = QI(G->time + 13.0f);
	t1 = QI(qbi::random() * 10.0f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(newent, fld::nextthink, 376843, QF(t0));
	// newent.frame = 0;
	QSETF(newent, fld::frame, 376845, 0.0f);
	// newent.flags = 0;
	QSETF(newent, fld::flags, 376847, 0.0f);
	// newent.lip = FALSE; // hit someone yet?
	QSETF(newent, fld::lip, 376849, 0.0f);
	// newent.dmg = self.dmg;
	QSETF(newent, fld::dmg, 376852, E(G->self)->dmg);
	// }
	QCPP_LEAVE(); return;
}

// hip_rubbl.qc:49
void hip_rubble_use ()
{
	QCPP_ENTERF(7086, 1);
	float index, which, t0;
	// float index = 0;
	index = 0.0f;
	// float which = self.cnt;
s376856:
	QCPP_LOOP(4);
	which = E(G->self)->cnt;
	// if(self.cnt == 0)
	if (E(G->self)->cnt == 0.0f)
	{
		// which = 1 + 3*random();
		t0 = 3.0f * qbi::random();
		which = 1.0f + t0;
		// which = floor(which);
		which = qbi::floor(which);
	}
	// if(which == 1)
	if (which == 1.0f)
	{
		// hipThrowRubble(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
		qc::hipThrowRubble(QI(QF(qc::VR_ModelOr(QSTR(62092, "progs/rubble1.mdl"), QSTR(53712, "progs/vr_rock1.mdl")))));
		// else if(which == 2)
	}
	else if (which == 2.0f)
	{
		// hipThrowRubble(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
		qc::hipThrowRubble(QI(QF(qc::VR_ModelOr(QSTR(62094, "progs/rubble3.mdl"), QSTR(53714, "progs/vr_rock3.mdl")))));
		// else
		// hipThrowRubble(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
	}
	else
	{
		qc::hipThrowRubble(QI(QF(qc::VR_ModelOr(QSTR(62093, "progs/rubble2.mdl"), QSTR(53713, "progs/vr_rock2.mdl")))));
		// index += 1;
	}
	index = index + 1.0f;
	// while(index < self.count);
	if (index < E(G->self)->count) goto s376856;
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED func_rubble (0.4 0.4 0.2) (0 0 0) (32 32 32)
  Spawns random sized rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:86
void func_rubble ()
{
	QCPP_ENTERF(7087, 3);
	// precache_model(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62092, "progs/rubble1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
	// precache_model(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62093, "progs/rubble2.mdl"), QSTR(53713, "progs/vr_rock2.mdl"))));
	// precache_model(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62094, "progs/rubble3.mdl"), QSTR(53714, "progs/vr_rock3.mdl"))));
	// precache_sound("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// self.classname = "rubble";
	QSETI(G->self, fld::classname, 376909, QSTR(62283, "rubble"));
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 376911, 0.0f);
	// self.use = hip_rubble_use;
	QSETI(G->self, fld::use, 376913, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 376917, 10.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED func_rubble1 (0.4 0.4 0.2) (0 0 0) (8 8 8)
  Spawns small rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:104
void func_rubble1 ()
{
	QCPP_ENTERF(7088, 3);
	// precache_model(VR_ModelOr("progs/rubble1.mdl", "progs/vr_rock1.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62092, "progs/rubble1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
	// precache_sound("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// self.classname = "rubble1";
	QSETI(G->self, fld::classname, 376927, QSTR(62284, "rubble1"));
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 376929, 1.0f);
	// self.use = hip_rubble_use;
	QSETI(G->self, fld::use, 376931, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 376935, 10.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED func_rubble2 (0.4 0.4 0.2) (0 0 0) (16 16 16)
  Spawns medium rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:120
void func_rubble2 ()
{
	QCPP_ENTERF(7089, 3);
	// precache_model(VR_ModelOr("progs/rubble3.mdl", "progs/vr_rock3.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62094, "progs/rubble3.mdl"), QSTR(53714, "progs/vr_rock3.mdl"))));
	// precache_sound("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// self.classname = "rubble2";
	QSETI(G->self, fld::classname, 376945, QSTR(62285, "rubble2"));
	// self.cnt = 2;
	QSETF(G->self, fld::cnt, 376947, 2.0f);
	// self.use = hip_rubble_use;
	QSETI(G->self, fld::use, 376949, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 376953, 10.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED func_rubble3 (0.4 0.4 0.2) (0 0 0) (32 32 32)
  Spawns large rubble when triggered.

  "count" is the number of pieces of rubble to spawn.  Default is 1.
*/
// hip_rubbl.qc:136
void func_rubble3 ()
{
	QCPP_ENTERF(7090, 3);
	// precache_model(VR_ModelOr("progs/rubble2.mdl", "progs/vr_rock2.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62093, "progs/rubble2.mdl"), QSTR(53713, "progs/vr_rock2.mdl"))));
	// precache_sound("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// self.classname = "rubble3";
	QSETI(G->self, fld::classname, 376963, QSTR(62286, "rubble3"));
	// self.cnt = 3;
	QSETF(G->self, fld::cnt, 376965, 3.0f);
	// self.use = hip_rubble_use;
	QSETI(G->self, fld::use, 376967, G->hip_rubble_use);
	// if(!self.dmg) { self.dmg = 10; }
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 376971, 10.0f);
	}
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void hipRubbleTouch ()
{
	float *const qg = qcvm->globals;
	qc::hipRubbleTouch ();
	QCPP_DONEG();
}
void hipThrowRubble ()
{
	float *const qg = qcvm->globals;
	qc::hipThrowRubble (I(OFS_PARM0));
	QCPP_DONEG();
}
void hip_rubble_use ()
{
	float *const qg = qcvm->globals;
	qc::hip_rubble_use ();
	QCPP_DONEG();
}
void func_rubble ()
{
	float *const qg = qcvm->globals;
	qc::func_rubble ();
	QCPP_DONEG();
}
void func_rubble1 ()
{
	float *const qg = qcvm->globals;
	qc::func_rubble1 ();
	QCPP_DONEG();
}
void func_rubble2 ()
{
	float *const qg = qcvm->globals;
	qc::func_rubble2 ();
	QCPP_DONEG();
}
void func_rubble3 ()
{
	float *const qg = qcvm->globals;
	qc::func_rubble3 ();
	QCPP_DONEG();
}
} // namespace qct
