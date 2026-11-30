// vr_parry_test.cpp -- the game code of QuakeC's vr_parry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_knight.h"
#include "decls/rogue_dragon.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int angles_y = 20;
constexpr int enemy = 75;
constexpr int dragonAttacking = 2810;
constexpr int owner = 95;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int health = 48;
constexpr int pos1 = 530;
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
} // namespace

namespace qc
{

// vr_parry_test.qc:5
void VR_Parry_DragonObserve ()
{
	QCPP_ENTERF(7240, 11);
	float t0, t2, t3;
	int t4 = I(86282); // (read before written on a path: the VM's slot)
	int m, t1;
	// entity m = self.owner;
	m = E(G->self)->owner;
	// m.vr_parry_stagger_until == 0, m.dragonAttacking, m.movetarget == self,
	t0 = E(m)->vr_parry_stagger_until == 0.0f;
	t1 = QI(E(m)->movetarget == G->self);
	// m.origin != self.pos1, m.nextthink > 0 && m.think != SUB_Null));
	t2 = qvne(E(m)->origin, E(G->self)->pos1);
	t3 = E(m)->nextthink > 0.0f;
	if (QI(t3))
	{
		t4 = QI(E(m)->think != G->SUB_Null);
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62346, "dragon parry test: recovered %g, attacking %g, route %g, mov..."), t0, E(m)->dragonAttacking, t1, t2, float(t3 && QF(t4))));
	// dprint(sprintf("dragon parry test: its next think in %.3f s\n", m.nextthink - time));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62347, "dragon parry test: its next think in %.3f s\n"), E(m)->nextthink - G->time));
	// };
	QCPP_LEAVE(); return;
}

// vr_parry_test.qc:16
void VR_Parry_DragonTest ()
{
	QCPP_ENTERF(7241, 4);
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
		QCPP_LEAVE(); return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// setorigin(self, p.origin + v_forward * 120);
	QBUILTIN(qb::setorigin, G->self, E(p)->origin + (G->v_forward * 120.0f));
	// self.classname = "monster_dragon";
	QSETI(G->self, fld::classname, 380709, QSTR(53660, "monster_dragon"));
	// monster_dragon();
	qc::monster_dragon();
	// self.flags = self.flags | FL_MONSTER | FL_FLY;
	QSETF(G->self, fld::flags, 380715, (float)((int)(float)((int)E(G->self)->flags | (int)G->FL_MONSTER_) | (int)G->TRUE_));
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 380717, G->VR_ATT_DAGGER_);
	// self.solid = SOLID_NOT; // the test may place the large dragon close to the player
	QSETF(G->self, fld::solid, 380719, 0.0f);
	// self.angles_y = p.v_viewangle_y + 180;
	QSETF(G->self, fld::angles_y, 380723, E(p)->v_viewangle.y + 180.0f);
	// self.enemy = p;
	QSETI(G->self, fld::enemy, 380725, p);
	// self.dragonAttacking = TRUE;
	QSETF(G->self, fld::dragonAttacking, 380727, G->TRUE_);
	// entity route = spawn();
	route = QBUILTINI(qb::spawn);
	// route.classname = "vr_parry_dragon_route";
	QSETI(route, fld::classname, 380731, QSTR(62349, "vr_parry_dragon_route"));
	// setorigin(route, self.origin + '0 300 0');
	QBUILTIN(qb::setorigin, route, E(G->self)->origin + glm::vec3(0.0f, 300.0f, 0.0f));
	// route.owner = self;
	QSETI(route, fld::owner, 380738, G->self);
	// route.think = VR_Parry_DragonObserve;
	QSETI(route, fld::think, 380740, G->VR_Parry_DragonObserve);
	// route.nextthink = time + min(3, max(0.1, cvar_hget(cvarh_vr_parry_stagger))) + 0.2;
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_parry_stagger);
	F(OFS_RETURN) = qbi::max_(0.100000001f, F(OFS_RETURN));
	F(OFS_RETURN) = qbi::min_(3.0f, F(OFS_RETURN));
	QSETF(route, fld::nextthink, 380752, (G->time + F(OFS_RETURN)) + 0.200000003f);
	// self.movetarget = route;
	QSETI(G->self, fld::movetarget, 380754, route);
	// self.goalentity = route;
	QSETI(G->self, fld::goalentity, 380756, route);
	// self.think = dragon_melee11;
	QSETI(G->self, fld::think, 380758, G->dragon_melee11);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 380761, G->time + 0.100000001f);
	// p.health = 500;
	QSETF(p, fld::health, 380763, 500.0f);
	// dragon_tail();
	qc::dragon_tail();
	// route.pos1 = self.origin;
	QSETV3(route, fld::pos1, 380767, E(G->self)->origin);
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
	QCPP_LEAVE(); return;
}

// vr_parry_test.qc:59
void VR_Parry_DragonSwing ()
{
	QCPP_ENTERF(7242, 4);
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p || !fileexists("progs/dragon.mdl"))
	if (QCPP_ENOT(p) || !QBUILTINF(qb::fileexists, QSTR(56457, "progs/dragon.mdl")))
	{
		// dprint("dragon parry swing: needs the player and Dissolution of Eternity\n");
		QBUILTIN(qb::dprint, QSTR(62354, "dragon parry swing: needs the player and Dissolution of Eter..."));
		// return;
		QCPP_LEAVE(); return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// setorigin(self, p.origin + v_forward * 120);
	QBUILTIN(qb::setorigin, G->self, E(p)->origin + (G->v_forward * 120.0f));
	// self.classname = "monster_dragon";
	QSETI(G->self, fld::classname, 380810, QSTR(53660, "monster_dragon"));
	// monster_dragon();
	qc::monster_dragon();
	// self.flags = self.flags | FL_MONSTER | FL_FLY;
	QSETF(G->self, fld::flags, 380816, (float)((int)(float)((int)E(G->self)->flags | (int)G->FL_MONSTER_) | (int)G->TRUE_));
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 380818, G->VR_ATT_DAGGER_);
	// self.solid = SOLID_NOT; // (placed close to the player, as VR_Parry_DragonTest)
	QSETF(G->self, fld::solid, 380820, 0.0f);
	// self.angles_y = p.v_viewangle_y + 180;
	QSETF(G->self, fld::angles_y, 380824, E(p)->v_viewangle.y + 180.0f);
	// self.enemy = p;
	QSETI(G->self, fld::enemy, 380826, p);
	// self.dragonAttacking = TRUE;
	QSETF(G->self, fld::dragonAttacking, 380828, G->TRUE_);
	// self.movetarget = self.goalentity = world;
	QSETI(G->self, fld::goalentity, 380830, G->world);
	QSETI(G->self, fld::movetarget, 380832, G->world);
	// self.think = dragon_melee1;
	QSETI(G->self, fld::think, 380834, G->dragon_melee1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 380837, G->time + 0.100000001f);
	// p.health = 500;
	QSETF(p, fld::health, 380839, 500.0f);
	// dprint("dragon parry swing: the tail lands in 1 s\n");
	QBUILTIN(qb::dprint, QSTR(62355, "dragon parry swing: the tail lands in 1 s\n"));
	// };
	QCPP_LEAVE(); return;
}

// vr_parry_test.qc:84
void VR_Parry_SameCallbackTest ()
{
	QCPP_ENTERF(7243, 4);
	float first, restored, t0;
	int p, beforeSelf, t1;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!p)
	if (!p)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
	// setorigin(self, p.origin + v_forward * 48);
	QBUILTIN(qb::setorigin, G->self, E(p)->origin + (G->v_forward * 48.0f));
	// self.classname = "monster_knight";
	QSETI(G->self, fld::classname, 380860, QSTR(53524, "monster_knight"));
	// vr_agr_hold = vr_agr_hold + 1; // (the stock knight's attack frames below)
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// monster_knight();
	qc::monster_knight();
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 380867, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.enemy = p;
	QSETI(G->self, fld::enemy, 380869, p);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 380871, 0.0f);
	// self.think = knight_atk7;
	QSETI(G->self, fld::think, 380873, G->knight_atk7);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 380876, G->time + 0.100000001f);
	// p.health = 500;
	QSETF(p, fld::health, 380878, 500.0f);
	// entity beforeSelf = self;
	beforeSelf = G->self;
	// v_forward = '1 2 3';
	G->v_forward = glm::vec3(1.0f, 2.0f, 3.0f);
	// v_right = '4 5 6';
	G->v_right = glm::vec3(4.0f, 5.0f, 6.0f);
	// v_up = '7 8 9';
	G->v_up = glm::vec3(7.0f, 8.0f, 9.0f);
	// T_Damage(p, self, self, 10);
	qc::T_Damage(p, G->self, G->self, 10.0f);
	// float first = p.health;
	first = E(p)->health;
	// float restored = self == beforeSelf && v_forward == '1 2 3' && v_right == '4 5 6' && v_up == '7 8 9';
	t0 = (G->self == beforeSelf) && qveq(G->v_forward, glm::vec3(1.0f, 2.0f, 3.0f));
	t0 = t0 && qveq(G->v_right, glm::vec3(4.0f, 5.0f, 6.0f));
	t1 = QI(qveq(G->v_up, glm::vec3(7.0f, 8.0f, 9.0f)));
	restored = t0 && QF(t1);
	// T_Damage(p, self, self, 10);
	qc::T_Damage(p, G->self, G->self, 10.0f);
	// T_Damage(p, self, self, 10);
	qc::T_Damage(p, G->self, G->self, 10.0f);
	// first, p.health, restored, self.think == VR_Parry_Recover || self.vr_knockdown != 0));
	t0 = E(G->self)->think == G->VR_Parry_Recover;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->vr_knockdown != 0.0f);
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62362, "parry callback test: first health %g, after follow-ups %g, s..."), first, E(p)->health, restored, float(t0 || QF(t1))));
	// };
	QCPP_LEAVE(); return;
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
