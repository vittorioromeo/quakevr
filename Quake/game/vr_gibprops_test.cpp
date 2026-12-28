// vr_gibprops_test.cpp -- the game code of QuakeC's vr_gibprops_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_gibprops_test.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int VR_GPT_Nearest = 19783;
constexpr int VR_GPT_Count = 19784;
constexpr int VR_GibProps_TestFrame = 19785;
constexpr int VR_Gib_Die = 1100;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_gibprops_test.qc:23
Ent VR_GPT_Nearest (float xLive)
{
	QCPP_FN (VR_GPT_Nearest);
	int ternary, ternary_77505;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int best = G->world.ofs ();
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_gib || !E (e)->modelindex || (e == p))
		{
		}
		else
		{
			if (xLive != 0.0f)
			{
				ternary = QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f) &&
				              E (e)->takedamage);
			}
			else
			{
				ternary = QI (E (e)->vr_corpse || ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) &&
				                                   (E (e)->health <= 0.0f) && E (e)->takedamage));
			}
			float ok = QF (ternary);
			// (the newest: the one the spawner just made, not a map's own nearer)
			if (ok != 0.0f)
			{
				best = e;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		if (xLive != 0.0f)
		{
			ternary_77505 = QS ("live").id ();
		}
		else
		{
			ternary_77505 = QS ("dead").id ();
		}
		bi::bprint (bi::sprintf (QS ("gibprops: no %s monster\n"), ternary_77505));
	}
	return Ent (best);
}

// vr_gibprops_test.qc:48
void VR_GPT_Count (game::Str xHow)
{
	QCPP_FN (VR_GPT_Count);
	float t1;
	float t2;
	float t0;
	float gibs = 0.0f;
	float destroy = 0.0f;
	float grab = 0.0f;
	float adLeft = 0.0f;
	float heads = 0.0f;
	G->vr_gpt_head = G->world;
	G->vr_gpt_time = G->time;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->vr_gib;
		t1 = (t0 != 0.0f) && (E (e)->vr_gib_made == G->time);
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (e)->vr_sgib;
		}
		if (t0 && t1)
		{
			if (E (e)->gorging != 0.0f)
			{
				heads = heads + 1.0f;
				t0 = G->vr_gpt_head == G->world;
				if (!QI (t0))
				{
					t1 = qbi::vlen (E (e)->origin - G->vr_gpt_at);
					t1 = t1 < qbi::vlen (E (G->vr_gpt_head)->origin - G->vr_gpt_at);
				}
				if (t0 || t1)
				{
					G->vr_gpt_head = Ent (e);
				}
				// (its own limbs: vr_limbs.qc, counted apart)
			}
			else if (E (e)->vr_limb_bone != 0.0f)
			{
			}
			else
			{
				gibs = gibs + 1.0f;
				grab = grab + ((float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f);
				destroy = destroy + (E (e)->th_die == game::Fn (fnum::VR_Gib_Die));
				if (qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
				{
					bi::bprint (bi::sprintf (QS ("gibprops:   gib %s %s flags %g solid %g\n"),
					                         E (e)->classname.bits (),
					                         E (e)->model.bits (),
					                         E (e)->flags,
					                         E (e)->solid));
				}
			}
		}
		else
		{
			if (QCPP_SEQ (E (e)->classname, QS ("item_gib")) && !E (e)->vr_gib && QCPP_SNE (E (e)->model, QS ("")) &&
			    (E (e)->ad_pain_finished > (G->time + 9.0f)))
			{
				// (AD's own, just thrown: not ours)
				adLeft = adLeft + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	int h = G->vr_gpt_head.ofs ();
	bi::bprint (bi::sprintf (QS ("gibprops: %s %s\n"), G->vr_gpt_class, xHow));
	int ternary = h != G->world.ofs () ? E (h)->model.id () : QS ("-").id ();
	t0 = h != G->world.ofs () && (float)((int)E (h)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f;
	t1 = h != G->world.ofs ();
	if (QI (t1))
	{
		t2 = E (h)->th_die == game::Fn (fnum::VR_Gib_Die);
	}
	bi::bprint (
	    bi::sprintf (QS ("gibprops: heads %g head %s grabbable %g destroyable %g;\n"), heads, ternary, t0, float (t1 && t2)));
	bi::bprint (
	    bi::sprintf (QS ("gibprops: gibs %g grabbable %g destroyable %g; AD's left %g\n"), gibs, grab, destroy, adLeft));
}

// vr_gibprops_test.qc:90
void VR_GibProps_TestFrame ()
{
	QCPP_FN (VR_GibProps_TestFrame);
	float t0, t1;
	int m;
	float request = qbi::cvar_hget (G->cvarh_vr_gibprops_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_gibprops_test"), QS ("0"));
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int os = G->self.ofs ();
	int h = G->vr_gpt_head.ofs ();
	if (request <= 3.0f)
	{
		// (an old one's, burst and gone: its entity another's now)
		G->vr_gpt_head = G->world;
	}
	if ((request == 1.0f) || (request == 2.0f))
	{
		m = qc::VR_GPT_Nearest (1.0f).ofs ();
		if (!(m != G->world.ofs ()))
		{
			return;
		}
		G->vr_gpt_class = E (m)->classname;
		G->vr_gpt_at = E (m)->origin;
		float dmg = E (m)->health;
		if (request == 1.0f)
		{
			dmg = E (m)->ad_classtype != 0.0f ? (E (m)->health - qbi::min_ (E (m)->ad_gibhealth, -40.0f)) + 40.0f
			                                  : E (m)->health + 100.0f;
		}
		G->self = Ent (p);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), dmg);
		G->self = Ent (os);
		if (request == 1.0f)
		{
			qc::VR_GPT_Count (QS ("gibbed alive"));
			return;
		}
		bi::bprint (bi::sprintf (QS ("gibprops: %s killed whole: health %g corpse %g drawn %g\n"),
		                         G->vr_gpt_class,
		                         E (m)->health,
		                         E (m)->vr_corpse,
		                         float (E (m)->modelindex != 0.0f)));
		return;
	}
	if (request == 3.0f)
	{
		m = qc::VR_GPT_Nearest (0.0f).ofs ();
		if (!(m != G->world.ofs ()))
		{
			return;
		}
		G->vr_gpt_class = E (m)->classname;
		G->vr_gpt_at = E (m)->origin;
		G->self = Ent (p);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 1000.0f);
		G->self = Ent (os);
		qc::VR_GPT_Count (game::Str (QI (bi::sprintf (QS ("corpse gibbed (corpse %g)"), E (m)->vr_corpse).bits ())));
		return;
	}
	if (request == 8.0f)
	{
		float n = 0.0f;
		float g_ = 0.0f;
		float d = 0.0f;
		float ad = 0.0f;
		int e8 = bi::nextent (G->world).ofs ();
		while (frame.turn () && e8)
		{
			if (E (e8)->vr_gib && !E (e8)->vr_sgib && !E (e8)->gorging && !E (e8)->vr_limb_bone &&
			    (E (e8)->vr_gib_made >= G->vr_gpt_time))
			{
				n = n + 1.0f;
				g_ = g_ + ((float)((int)E (e8)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f);
				d = d + (E (e8)->th_die == game::Fn (fnum::VR_Gib_Die));
			}
			t0 = QCPP_SEQ (E (e8)->classname, QS ("item_gib")) && !E (e8)->vr_gib;
			if (QI (t0))
			{
				t1 = QCPP_SNE (E (e8)->model, QS (""));
			}
			ad = ad + (t0 && t1);
			e8 = bi::nextent (Ent (e8)).ofs ();
		}
		bi::bprint (bi::sprintf (QS ("gibprops: since: gibs %g grabbable %g destroyable %g; AD's %g\n"), n, g_, d, ad));
		return;
	}
	if ((h == G->world.ofs ()) || !E (h)->modelindex || ((request == 4.0f) && (!E (h)->vr_gib || !(E (h)->handtouch))))
	{
		bi::bprint (QS ("gibprops: no head\n"));
		return;
	}
	if (request == 4.0f)
	{
		float box3d = bi::physicsdamp (Ent (h), glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (p).set (&qfields::touchinghand, qk::cVR_MainHand);
		qc::VRSetMainHandGrabbingBit (Ent (p), 1.0f);
		qc::VRSetMainHandPrevGrabbingBit (Ent (p), 0.0f);
		int os2 = G->self.ofs ();
		int oo2 = G->other.ofs ();
		G->self = Ent (h);
		G->other = Ent (p);
		QCALLD (E (h)->handtouch);
		G->self = Ent (os2);
		G->other = Ent (oo2);
		bi::bprint (bi::sprintf (QS ("gibprops: %s head %s: rigid %g box3d %g taken %g\n"),
		                         G->vr_gpt_class,
		                         E (h)->model.bits (),
		                         E (h)->vr_rigid,
		                         box3d,
		                         float (E (h)->carry_player.ofs () == p)));
		return;
	}
	if ((request == 5.0f) || (request == 7.0f))
	{
		float held = bi::heldbox (Ent (h), E (h)->absmin, E (h)->absmax, 4.0f);
		int ternary_77515 = request == 5.0f ? QS ("gripped").id () : QS ("let go").id ();
		t0 = E (h)->carry_player.ofs () == p;
		t1 = qc::VR_Carry_Held (Ent (p), qk::cVR_MainHand).ofs () == h;
		float t2 = held != -1.0f;
		bi::physicsdamp (Ent (h), glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::bprint (bi::sprintf (QS ("gibprops: %s head %s: carried %g in hand %g held body %g box3d %g"),
		                         G->vr_gpt_class,
		                         ternary_77515,
		                         t0,
		                         t1,
		                         t2,
		                         F (OFS_RETURN)));
		// bprint(sprintf(" (hand %.0f from it)\n", vlen(VRGetEntHandPos(p, cVR_MainHand) - (h.absmin + h.absmax) * 0.5)));
		glm::vec3 v4 = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
		bi::bprint (bi::sprintf (QS (" (hand %.0f from it)\n"), qbi::vlen (v4 - ((E (h)->absmin + E (h)->absmax) * 0.5f))));
		return;
	}
	if (request == 6.0f)
	{
		float armed = E (h)->takedamage != qk::DAMAGE_NO;
		G->self = Ent (p);
		qc::T_Damage (Ent (h), Ent (p), Ent (p), 1000.0f);
		G->self = Ent (os);
		float made = 0.0f;
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			made = made + (E (e)->vr_sgib == G->time);
			e = bi::nextent (Ent (e)).ofs ();
		}
		t0 = !E (h)->vr_gib;
		if (QI (t0))
		{
			t1 = E (h)->th_die != game::Fn (fnum::VR_Gib_Die);
		}
		bi::bprint (bi::sprintf (QS ("gibprops: %s head shot: armed %g burst %g small gibs %g\n"),
		                         G->vr_gpt_class,
		                         armed,
		                         float (t0 && t1),
		                         made));
		return;
	}
	if (request == 9.0f)
	{
		bi::bprint (bi::sprintf (QS ("gibprops: %s head %s gib %g rigid %g solid %g"),
		                         G->vr_gpt_class,
		                         E (h)->model.bits (),
		                         E (h)->vr_gib,
		                         E (h)->vr_rigid,
		                         E (h)->solid));
		bi::bprint (bi::sprintf (QS (" carry %g hp %g at %v\n"),
		                         float (E (h)->carry_player != G->world),
		                         E (h)->vr_gib_hp,
		                         E (h)->origin));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
