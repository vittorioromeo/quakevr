// vr_parry_test.cpp -- the game code of QuakeC's vr_parry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_knight.h"
#include "decls/rogue_dragon.h"
#include "gview/vr_parry_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int fileexists = 301;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int spawn = 13;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Parry_DragonObserve = 7240;
constexpr int VR_Parry_DragonTest = 7241;
constexpr int VR_Parry_DragonSwing = 7242;
constexpr int VR_Parry_SameCallbackTest = 7243;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_parry_test.qc:5
void VR_Parry_DragonObserve ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_DragonObserve, 11);
	const Ent self = game::self ();
	float t0, t2, t3;
	int t4 = I(86282); // (read before written on a path: the VM's slot)
	int m, t1;
	// entity m = self.owner;
	m = self->owner.ofs ();
	// m.vr_parry_stagger_until == 0, m.dragonAttacking, m.movetarget == self,
	t0 = E(m)->vr_parry_stagger_until == 0.0f;
	t1 = QI(E(m)->movetarget == G->self);
	// m.origin != self.pos1, m.nextthink > 0 && m.think != SUB_Null));
	t2 = qvne(E(m)->origin, self->pos1);
	t3 = E(m)->nextthink > 0.0f;
	if (QI(t3))
	{
		t4 = QI(E(m)->think != G->SUB_Null);
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62346, "dragon parry test: recovered %g, attacking %g, route %g, mov..."), t0, E(m)->dragonAttacking, t1, t2, float(t3 && QF(t4))));
	// dprint(sprintf("dragon parry test: its next think in %.3f s\n", m.nextthink - time));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62347, "dragon parry test: its next think in %.3f s\n"), E(m)->nextthink - G->time));
	// };
}

// vr_parry_test.qc:16
void VR_Parry_DragonTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_DragonTest, 4);
	float first;
	int p, route;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p || !fileexists("progs/dragon.mdl"))
	if (QCPP_ENOT(p) || !QBUILTINF(qb::fileexists, QSTR(56457, "progs/dragon.mdl")))
	{
		// dprint("dragon parry test: needs the player and Dissolution of Eternity\n");
		QBUILTIN(qb::dprint, QSTR(62348, "dragon parry test: needs the player and Dissolution of Etern..."));
		// return;
		return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// setorigin(self, p.origin + v_forward * 120);
	QBUILTIN(qb::setorigin, G->self, E(p)->origin + (G->v_forward * 120.0f));
	// self.classname = "monster_dragon";
	game::self ().set (&qfields::classname, game::Str (QSTR(53660, "monster_dragon")));
	// monster_dragon();
	qc::monster_dragon();
	// self.flags = self.flags | FL_MONSTER | FL_FLY;
	game::self ().set (&qfields::flags, (float)((int)(float)((int)E(G->self)->flags | (int)G->FL_MONSTER_) | (int)G->TRUE_));
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.solid = SOLID_NOT; // the test may place the large dragon close to the player
	game::self ().set (&qfields::solid, 0.0f);
	// self.angles_y = p.v_viewangle_y + 180;
	QSETF(G->self, fld::angles_y, 380723, E(p)->v_viewangle.y + 180.0f);
	// self.enemy = p;
	game::self ().set (&qfields::enemy, Ent (p));
	// self.dragonAttacking = TRUE;
	game::self ().set (&qfields::dragonAttacking, G->TRUE_);
	// entity route = spawn();
	route = QBUILTINI(qb::spawn);
	// route.classname = "vr_parry_dragon_route";
	Ent (route).set (&qfields::classname, game::Str (QSTR(62349, "vr_parry_dragon_route")));
	// setorigin(route, self.origin + '0 300 0');
	QBUILTIN(qb::setorigin, route, E(G->self)->origin + glm::vec3(0.0f, 300.0f, 0.0f));
	// route.owner = self;
	Ent (route).set (&qfields::owner, G->self);
	// route.think = VR_Parry_DragonObserve;
	Ent (route).set (&qfields::think, G->VR_Parry_DragonObserve);
	// route.nextthink = time + min(3, max(0.1, cvar_hget(cvarh_vr_parry_stagger))) + 0.2;
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_parry_stagger);
	F(OFS_RETURN) = qbi::max_(0.100000001f, F(OFS_RETURN));
	F(OFS_RETURN) = qbi::min_(3.0f, F(OFS_RETURN));
	Ent (route).set (&qfields::nextthink, (G->time + F(OFS_RETURN)) + 0.200000003f);
	// self.movetarget = route;
	game::self ().set (&qfields::movetarget, Ent (route));
	// self.goalentity = route;
	game::self ().set (&qfields::goalentity, Ent (route));
	// self.think = dragon_melee11;
	game::self ().set (&qfields::think, G->dragon_melee11);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// p.health = 500;
	Ent (p).set (&qfields::health, 500.0f);
	// dragon_tail();
	qc::dragon_tail();
	// route.pos1 = self.origin;
	Ent (route).set (&qfields::pos1, E(G->self)->origin);
	// float first = p.health;
	first = E(p)->health;
	// dragon_tail_touch(); // another damaging callback in the very same frame
	qc::dragon_tail_touch();
	// dragon_tail();
	qc::dragon_tail();
	// first, p.health, self.vr_parry_stagger_until > time, self.dragonAttacking,
	// self.think == VR_Parry_Recover));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62353, "dragon parry test: first health %g, after follow-ups %g, int..."), first, E(p)->health, float(E(G->self)->vr_parry_stagger_until > G->time), E(G->self)->dragonAttacking, float(E(G->self)->think == G->VR_Parry_Recover)));
	// };
}

// vr_parry_test.qc:59
void VR_Parry_DragonSwing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_DragonSwing, 4);
	const Ent self = game::self ();
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p || !fileexists("progs/dragon.mdl"))
	if (QCPP_ENOT(p) || !QBUILTINF(qb::fileexists, QSTR(56457, "progs/dragon.mdl")))
	{
		// dprint("dragon parry swing: needs the player and Dissolution of Eternity\n");
		QBUILTIN(qb::dprint, QSTR(62354, "dragon parry swing: needs the player and Dissolution of Eter..."));
		// return;
		return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// setorigin(self, p.origin + v_forward * 120);
	QBUILTIN(qb::setorigin, G->self, E(p)->origin + (G->v_forward * 120.0f));
	// self.classname = "monster_dragon";
	self.set (&qfields::classname, game::Str (QSTR(53660, "monster_dragon")));
	// monster_dragon();
	qc::monster_dragon();
	// self.flags = self.flags | FL_MONSTER | FL_FLY;
	self.set (&qfields::flags, (float)((int)(float)((int)self->flags | (int)G->FL_MONSTER_) | (int)G->TRUE_));
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.solid = SOLID_NOT; // (placed close to the player, as VR_Parry_DragonTest)
	self.set (&qfields::solid, 0.0f);
	// self.angles_y = p.v_viewangle_y + 180;
	QSETF(G->self, fld::angles_y, 380824, E(p)->v_viewangle.y + 180.0f);
	// self.enemy = p;
	self.set (&qfields::enemy, Ent (p));
	// self.dragonAttacking = TRUE;
	self.set (&qfields::dragonAttacking, G->TRUE_);
	// self.movetarget = self.goalentity = world;
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::movetarget, G->world);
	// self.think = dragon_melee1;
	self.set (&qfields::think, G->dragon_melee1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// p.health = 500;
	Ent (p).set (&qfields::health, 500.0f);
	// dprint("dragon parry swing: the tail lands in 1 s\n");
	QBUILTIN(qb::dprint, QSTR(62355, "dragon parry swing: the tail lands in 1 s\n"));
	// };
}

// vr_parry_test.qc:84
void VR_Parry_SameCallbackTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_SameCallbackTest, 4);
	float first, restored, t0;
	int p, beforeSelf, t1;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p)
	if (!p)
	{
		// return;
		return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// setorigin(self, p.origin + v_forward * 48);
	QBUILTIN(qb::setorigin, G->self, E(p)->origin + (G->v_forward * 48.0f));
	// self.classname = "monster_knight";
	game::self ().set (&qfields::classname, game::Str (QSTR(53524, "monster_knight")));
	// vr_agr_hold = vr_agr_hold + 1; // (the stock knight's attack frames below)
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// monster_knight();
	qc::monster_knight();
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// self.flags = self.flags | FL_MONSTER;
	game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.enemy = p;
	game::self ().set (&qfields::enemy, Ent (p));
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.think = knight_atk7;
	game::self ().set (&qfields::think, G->knight_atk7);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// p.health = 500;
	Ent (p).set (&qfields::health, 500.0f);
	// entity beforeSelf = self;
	beforeSelf = G->self.ofs ();
	// v_forward = '1 2 3';
	G->v_forward = glm::vec3(1.0f, 2.0f, 3.0f);
	// v_right = '4 5 6';
	G->v_right = glm::vec3(4.0f, 5.0f, 6.0f);
	// v_up = '7 8 9';
	G->v_up = glm::vec3(7.0f, 8.0f, 9.0f);
	// T_Damage(p, self, self, 10);
	qc::T_Damage(p, G->self.ofs (), G->self.ofs (), 10.0f);
	// float first = p.health;
	first = E(p)->health;
	// float restored = self == beforeSelf && v_forward == '1 2 3' && v_right == '4 5 6' && v_up == '7 8 9';
	t0 = (G->self.ofs () == beforeSelf) && qveq(G->v_forward, glm::vec3(1.0f, 2.0f, 3.0f));
	t0 = t0 && qveq(G->v_right, glm::vec3(4.0f, 5.0f, 6.0f));
	t1 = QI(qveq(G->v_up, glm::vec3(7.0f, 8.0f, 9.0f)));
	restored = t0 && QF(t1);
	// T_Damage(p, self, self, 10);
	qc::T_Damage(p, G->self.ofs (), G->self.ofs (), 10.0f);
	// T_Damage(p, self, self, 10);
	qc::T_Damage(p, G->self.ofs (), G->self.ofs (), 10.0f);
	// first, p.health, restored, self.think == VR_Parry_Recover || self.vr_knockdown != 0));
	t0 = E(G->self)->think == G->VR_Parry_Recover;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->vr_knockdown != 0.0f);
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62362, "parry callback test: first health %g, after follow-ups %g, s..."), first, E(p)->health, restored, float(t0 || QF(t1))));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Parry_DragonObserve ()
{
	float *const qg = qcvm->globals;
	qc::VR_Parry_DragonObserve ();
	QCPP_DONEG();
}
void VR_Parry_DragonTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Parry_DragonTest ();
	QCPP_DONEG();
}
void VR_Parry_DragonSwing ()
{
	float *const qg = qcvm->globals;
	qc::VR_Parry_DragonSwing ();
	QCPP_DONEG();
}
void VR_Parry_SameCallbackTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Parry_SameCallbackTest ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
