// vr_parry_test.cpp -- the game code of QuakeC's vr_parry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Parry_DragonObserve = 7240;
constexpr int VR_Parry_DragonTest = 7241;
constexpr int VR_Parry_DragonSwing = 7242;
constexpr int VR_Parry_SameCallbackTest = 7243;
constexpr int VR_Parry_Recover = 717;
constexpr int SUB_Null = 879;
constexpr int knight_atk7 = 5551;
constexpr int dragon_melee1 = 7177;
constexpr int dragon_melee11 = 7187;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dragon_parry_swing_needs_the_player {62354}; // "dragon parry swing: needs the player and Dissolution of E..."
constexpr game::StrImm dragon_parry_swing_the_tail_lands {62355}; // "dragon parry swing: the tail lands in 1 s\n"
constexpr game::StrImm dragon_parry_test_first_health_g {62353}; // "dragon parry test: first health %g, after follow-ups %g, ..."
constexpr game::StrImm dragon_parry_test_its_next_think {62347}; // "dragon parry test: its next think in %.3f s\n"
constexpr game::StrImm dragon_parry_test_needs_the_player {62348}; // "dragon parry test: needs the player and Dissolution of Et..."
constexpr game::StrImm dragon_parry_test_recovered_g_attacking {
    62346}; // "dragon parry test: recovered %g, attacking %g, route %g, ..."
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm parry_callback_test_first_health_g {62362}; // "parry callback test: first health %g, after follow-ups %g..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_dragon_mdl {56457}; // "progs/dragon.mdl"
constexpr game::StrImm vr_parry_dragon_route {62349}; // "vr_parry_dragon_route"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_parry_test.qc:5
void VR_Parry_DragonObserve (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_DragonObserve);
	int t4;
	int m = self->owner.ofs ();
	float t0 = E (m)->vr_parry_stagger_until == 0.0f;
	int t1 = QI (E (m)->movetarget == self);
	float t2 = qvne (E (m)->origin, self->pos1);
	float t3 = E (m)->nextthink > 0.0f;
	if (QI (t3))
	{
		t4 = QI (E (m)->think != game::Fn (fnum::SUB_Null));
	}
	bi::dprint (
	    bi::sprintf (qstr::dragon_parry_test_recovered_g_attacking, t0, E (m)->dragonAttacking, t1, t2, float (t3 && QF (t4))));
	bi::dprint (bi::sprintf (qstr::dragon_parry_test_its_next_think, E (m)->nextthink - G->time));
}

// vr_parry_test.qc:16
void VR_Parry_DragonTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_DragonTest);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (QCPP_ENOT (p) || !bi::fileexists (qstr::progs_dragon_mdl))
	{
		bi::dprint (qstr::dragon_parry_test_needs_the_player);
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	bi::setorigin (G->self, E (p)->origin + (G->v_forward * 120.0f));
	game::self ().set (&qfields::classname, qstr::monster_dragon);
	qc::monster_dragon (game::self ());
	game::self ().set (&qfields::flags,
	                   (float)((int)(float)((int)E (G->self)->flags | (int)qk::FL_MONSTER) | (int)qk::FL_FLY));
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	// the test may place the large dragon close to the player
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	QSETF (G->self, fld::angles_y, 380723, E (p)->v_viewangle.y + 180.0f);
	game::self ().set (&qfields::enemy, Ent (p));
	game::self ().set (&qfields::dragonAttacking, 1.0f);
	int route = bi::spawn ().ofs ();
	Ent (route).set (&qfields::classname, qstr::vr_parry_dragon_route);
	bi::setorigin (Ent (route), E (G->self)->origin + glm::vec3 (0.0f, 300.0f, 0.0f));
	Ent (route).set (&qfields::owner, G->self);
	Ent (route).set (&qfields::think, game::Fn (fnum::VR_Parry_DragonObserve));
	float t92 = qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_parry_stagger)));
	Ent (route).set (&qfields::nextthink, (G->time + t92) + 0.200000003f);
	game::self ().set (&qfields::movetarget, Ent (route));
	game::self ().set (&qfields::goalentity, Ent (route));
	game::self ().set (&qfields::think, game::Fn (fnum::dragon_melee11));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (p).set (&qfields::health, 500.0f);
	qc::dragon_tail ();
	Ent (route).set (&qfields::pos1, E (G->self)->origin);
	float first = E (p)->health;
	// another damaging callback in the very same frame
	qc::dragon_tail_touch ();
	qc::dragon_tail ();
	bi::dprint (bi::sprintf (qstr::dragon_parry_test_first_health_g,
	                         first,
	                         E (p)->health,
	                         float (E (G->self)->vr_parry_stagger_until > G->time),
	                         E (G->self)->dragonAttacking,
	                         float (E (G->self)->think == game::Fn (fnum::VR_Parry_Recover))));
}

// vr_parry_test.qc:59
void VR_Parry_DragonSwing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_DragonSwing);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (QCPP_ENOT (p) || !bi::fileexists (qstr::progs_dragon_mdl))
	{
		bi::dprint (qstr::dragon_parry_swing_needs_the_player);
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	bi::setorigin (self, E (p)->origin + (G->v_forward * 120.0f));
	self.set (&qfields::classname, qstr::monster_dragon);
	qc::monster_dragon (self);
	self.set (&qfields::flags, (float)((int)(float)((int)self->flags | (int)qk::FL_MONSTER) | (int)qk::FL_FLY));
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// (placed close to the player, as VR_Parry_DragonTest)
	self.set (&qfields::solid, qk::SOLID_NOT);
	QSETF (self, fld::angles_y, 380824, E (p)->v_viewangle.y + 180.0f);
	self.set (&qfields::enemy, Ent (p));
	self.set (&qfields::dragonAttacking, 1.0f);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::movetarget, G->world);
	self.set (&qfields::think, game::Fn (fnum::dragon_melee1));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (p).set (&qfields::health, 500.0f);
	bi::dprint (qstr::dragon_parry_swing_the_tail_lands);
}

// vr_parry_test.qc:84
void VR_Parry_SameCallbackTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_SameCallbackTest);
	int t1;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	bi::setorigin (G->self, E (p)->origin + (G->v_forward * 48.0f));
	game::self ().set (&qfields::classname, qstr::monster_knight);
	// (the stock knight's attack frames below)
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::monster_knight ();
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_MONSTER));
	game::self ().set (&qfields::enemy, Ent (p));
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::think, game::Fn (fnum::knight_atk7));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (p).set (&qfields::health, 500.0f);
	int beforeSelf = G->self.ofs ();
	G->v_forward = glm::vec3 (1.0f, 2.0f, 3.0f);
	G->v_right = glm::vec3 (4.0f, 5.0f, 6.0f);
	G->v_up = glm::vec3 (7.0f, 8.0f, 9.0f);
	qc::T_Damage (Ent (p), G->self, G->self, 10.0f);
	float first = E (p)->health;
	float restored = (G->self.ofs () == beforeSelf) && qveq (G->v_forward, glm::vec3 (1.0f, 2.0f, 3.0f)) &&
	                 qveq (G->v_right, glm::vec3 (4.0f, 5.0f, 6.0f)) &&
	                 float (qveq (G->v_up, glm::vec3 (7.0f, 8.0f, 9.0f)));
	qc::T_Damage (Ent (p), G->self, G->self, 10.0f);
	qc::T_Damage (Ent (p), G->self, G->self, 10.0f);
	float t0 = E (G->self)->think == game::Fn (fnum::VR_Parry_Recover);
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->vr_knockdown != 0.0f);
	}
	bi::dprint (
	    bi::sprintf (qstr::parry_callback_test_first_health_g, first, E (p)->health, restored, float (t0 || QF (t1))));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
