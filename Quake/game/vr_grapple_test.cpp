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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
	float hand = qk::cVR_MainHand;
	if (!QI (qc::VRIsHandEmpty (G->self, qk::cVR_MainHand)))
	{
		hand = qk::cVR_OffHand;
		if (!QI (qc::VRIsHandEmpty (G->self, qk::cVR_OffHand)))
		{
			bi::dprint (qstr::grapple_test_no_empty_hand_to);
			return;
		}
	}
	int best = G->world.ofs ();
	float bestD = 100000.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (E (e)->weapon == WID_GRAPPLE) && QCPP_SNE (E (e)->model, G->string_null);
		int t1 = E (e)->handtouch.num ();
		if (t0 && QF (t1) && (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestD))
		{
			best = e;
			bestD = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (qstr::grapple_test_no_grappling_gun_lying);
		return;
	}
	float t90 = qc::VR_Grapple_TagOf (E (best)->weaponflags);
	bi::dprint (bi::sprintf (qstr::grapple_test_hand_g_takes_the, hand, E (best)->origin, t90));
	int oldSelf = G->self.ofs ();
	int oldOther = G->other.ofs ();
	game::self ().set (&qfields::touchinghand, hand);
	Ent (best).set (&qfields::handtouch_hand, hand);
	Ent (best).set (&qfields::handtouch_ent, G->self);
	G->other = G->self;
	G->self = Ent (best);
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (best)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
}

// vr_grapple_test.qc:54
void VR_Grapple_TestTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TestTouch);
	int h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	while (frame.turn () && h)
	{
		int t = E (h)->enemy.ofs ();
		if ((E (h)->gh_state == qk::GS_BITTEN) && (t != G->world.ofs ()) &&
		    (E (t)->carry_use.bits () || E (t)->handtouch.bits ()))
		{
			bi::dprint (
			    bi::sprintf (qstr::grapple_test_you_touch_s_hook,
			                 QI (QCPP_SNE (E (t)->classname, G->string_null)) ? E (t)->classname.id () : E (t)->model.id (),
			                 E (h)->gh_tag));
			int oldSelf = G->self.ofs ();
			int oldOther = G->other.ofs ();
			float hand = qk::cVR_FakeHand;
			if (QCPP_SEQ (E (t)->classname, qstr::thrown_weapon))
			{
				if (qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) != 0.0f)
				{
					hand = qk::cVR_MainHand;
					// else if(VRIsHandEmpty(self, cVR_OffHand)) { hand = cVR_OffHand; }
				}
				else
				{
					if (qc::VRIsHandEmpty (G->self, 0.0f) != 0.0f)
					{
						hand = 0.0f;
					}
				}
			}
			game::self ().set (&qfields::touchinghand, hand);
			Ent (t).set (&qfields::handtouch_hand, hand);
			Ent (t).set (&qfields::handtouch_ent, G->self);
			G->other = G->self;
			G->self = Ent (t);
			float oldCatching = G->forcegrabCatching;
			G->forcegrabCatching = 1.0f;
			if (E (t)->carry_use)
			{
				QCALLD (E (t)->carry_use);
			}
			else
			{
				QCALLD (E (t)->handtouch);
			}
			G->forcegrabCatching = oldCatching;
			G->self = Ent (oldSelf);
			G->other = Ent (oldOther);
		}
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
