// vr_grapple_test.cpp -- the game code of QuakeC's vr_grapple_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_grapple.h"
#include "decls/vr_util.h"
#include "gview/vr_grapple_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Grapple_TestTake = 2028;
constexpr int VR_Grapple_TestTouch = 2029;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm grapple_test_hand_g_takes_the {55913}; // "grapple test: hand %g takes the gun at %v (tag %g)\n"
constexpr game::StrImm grapple_test_no_empty_hand_to {55911}; // "grapple test: no empty hand to take a gun with\n"
constexpr game::StrImm grapple_test_no_grappling_gun_lying {55912}; // "grapple test: no grappling gun lying about\n"
constexpr game::StrImm grapple_test_you_touch_s_hook {55914}; // "grapple test: you touch %s (hook %g)\n"
constexpr game::StrImm hook {54432}; // "hook"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_grapple_test.qc:8
void VR_Grapple_TestTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TestTake);
	float hand, bestD, oldCatching, t0;
	int t1 = I (80710); // (read before written on a path: the VM's slot)
	int best, e, oldSelf, oldOther;
	// float hand = cVR_MainHand;
	hand = qk::cVR_MainHand;
	// if(!VRIsHandEmpty(self, cVR_MainHand))
	t0 = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand);
	if (!QI (t0))
	{
		// hand = cVR_OffHand;
		hand = qk::cVR_OffHand;
		// if(!VRIsHandEmpty(self, cVR_OffHand))
		t0 = qc::VRIsHandEmpty (G->self, qk::cVR_OffHand);
		if (!QI (t0))
		{
			// dprint("grapple test: no empty hand to take a gun with\n");
			bi::dprint (qstr::grapple_test_no_empty_hand_to);
			// return;
			return;
		}
		// entity best = world;
	}
	best = G->world.ofs ();
	// float bestD = 100000;
	bestD = 100000.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weapon == WID_GRAPPLE && e.model != string_null && e.handtouch && vlen(e.origin - self.origin) < bestD)
		t0 = E (e)->weapon == 1.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->model, G->string_null));
		}
		t0 = t0 && QF (t1);
		t1 = E (e)->handtouch.num ();
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestD);
		}
		if (t0 && QF (t1))
		{
			// best = e;
			best = e;
			// bestD = vlen(e.origin - self.origin);
			bestD = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("grapple test: no grappling gun lying about\n");
		bi::dprint (qstr::grapple_test_no_grappling_gun_lying);
		// return;
		return;
	}
	// dprint(sprintf("grapple test: hand %g takes the gun at %v (tag %g)\n", hand, best.origin, VR_Grapple_TagOf(best.weaponflags)));
	F (OFS_RETURN) = qc::VR_Grapple_TagOf (E (best)->weaponflags);
	bi::dprint (bi::sprintf (qstr::grapple_test_hand_g_takes_the, hand, E (best)->origin, F (OFS_RETURN)));
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = hand;
	game::self ().set (&qfields::touchinghand, hand);
	// best.handtouch_hand = hand;
	Ent (best).set (&qfields::handtouch_hand, hand);
	// best.handtouch_ent = self;
	Ent (best).set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = best;
	G->self = Ent (best);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = 1.0f;
	// best.handtouch();
	QCALLD (E (best)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// };
}

// vr_grapple_test.qc:54
void VR_Grapple_TestTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TestTouch);
	float hand, oldCatching, t0, t1;
	int h, t, ternary, oldSelf, oldOther;
	// entity h = find(world, classname, "hook");
	h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	// while(h)
	for (;;)
	{
		frame.loop ();
		if (!h)
			break;
		// entity t = h.enemy;
		t = E (h)->enemy.ofs ();
		// if(h.gh_state == GS_BITTEN && t != world && (t.carry_use || t.handtouch))
		t1 = t != G->world.ofs ();
		t0 = (E (h)->gh_state == qk::GS_BITTEN) && t1;
		if (QI (t0))
		{
			t1 = E (t)->carry_use.bits () || E (t)->handtouch.bits ();
		}
		if (t0 && t1)
		{
			// dprint(sprintf("grapple test: you touch %s (hook %g)\n", t.classname != string_null ? t.classname : t.model, h.gh_tag));
			if (QI (QCPP_SNE (E (t)->classname, G->string_null)))
			{
				ternary = E (t)->classname.id ();
			}
			else
			{
				ternary = E (t)->model.id ();
			}
			bi::dprint (bi::sprintf (qstr::grapple_test_you_touch_s_hook, ternary, E (h)->gh_tag));
			// entity oldSelf = self;
			oldSelf = G->self.ofs ();
			// entity oldOther = other;
			oldOther = G->other.ofs ();
			// float hand = cVR_FakeHand;
			hand = qk::cVR_FakeHand;
			// if(t.classname == "thrown_weapon")
			if (QCPP_SEQ (E (t)->classname, qstr::thrown_weapon))
			{
				// if(VRIsHandEmpty(self, cVR_MainHand))     { hand = cVR_MainHand; }
				t0 = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) != 0.0f;
				if (QI (t0))
				{
					hand = qk::cVR_MainHand;
					// else if(VRIsHandEmpty(self, cVR_OffHand)) { hand = cVR_OffHand; }
				}
				else
				{
					t0 = qc::VRIsHandEmpty (G->self, 0.0f) != 0.0f;
					if (QI (t0))
					{
						hand = 0.0f;
					}
					// self.touchinghand = hand;
				}
			}
			game::self ().set (&qfields::touchinghand, hand);
			// t.handtouch_hand = hand;
			Ent (t).set (&qfields::handtouch_hand, hand);
			// t.handtouch_ent = self;
			Ent (t).set (&qfields::handtouch_ent, G->self);
			// other = self;
			G->other = G->self;
			// self = t;
			G->self = Ent (t);
			// float oldCatching = forcegrabCatching;
			oldCatching = G->forcegrabCatching;
			// forcegrabCatching = TRUE;
			G->forcegrabCatching = 1.0f;
			// if(t.carry_use)
			if (E (t)->carry_use)
			{
				// t.carry_use();
				QCALLD (E (t)->carry_use);
				// else
				// t.handtouch();
			}
			else
			{
				QCALLD (E (t)->handtouch);
				// forcegrabCatching = oldCatching;
			}
			G->forcegrabCatching = oldCatching;
			// self = oldSelf;
			G->self = Ent (oldSelf);
			// other = oldOther;
			G->other = Ent (oldOther);
		}
		// h = find(h, classname, "hook");
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Grapple_TestTake ()
{
	float* const qg = qcvm->globals;
	qc::VR_Grapple_TestTake ();
	QCPP_DONEG ();
}
void VR_Grapple_TestTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Grapple_TestTouch ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
