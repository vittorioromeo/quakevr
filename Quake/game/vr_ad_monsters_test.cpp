// vr_ad_monsters_test.cpp -- the game code of QuakeC's vr_ad_monsters_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_ad_monsters_test.h"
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
constexpr int AD_MT_Report = 19738;
constexpr int AD_MT_Find = 19739;
constexpr int AD_MonstersTestFrame = 19741;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ad_monsters_test.qc:15
void AD_MT_Report ()
{
	QCPP_FN (AD_MT_Report);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (!(float)((int)E (e)->flags & (int)qk::FL_MONSTER) || !(E (e)->ad_classtype || E (e)->dw_mon) ||
		    E (e)->vr_ad_tested)
		{
		}
		else
		{
			float count = 0.0f;
			float reg = 0.0f;
			float rig = 0.0f;
			float alive = 0.0f;
			int f = e;
			while (frame.turn () && f)
			{
				float t0 = (float)((int)E (f)->flags & (int)qk::FL_MONSTER);
				if (t0 && (t0 != 0.0f) && (E (f)->ad_classtype || E (f)->dw_mon) &&
				    QCPP_SEQ (E (f)->classname, E (e)->classname))
				{
					Ent (f).set (&qfields::vr_ad_tested, 1.0f);
					count = count + 1.0f;
					if (E (f)->vr_ad_mon != 0.0f)
					{
						reg = reg + 1.0f;
					}
					if (bi::canragdoll (Ent (f)) != 0.0f)
					{
						rig = rig + 1.0f;
					}
					if (E (f)->health > 0.0f)
					{
						alive = alive + 1.0f;
					}
				}
				f = bi::nextent (Ent (f)).ofs ();
			}
			n = n + 1.0f;
			bi::dprint (bi::sprintf (QS ("admtest: %s %g registered %g rigged %g alive %g model %s\n"),
			                         E (e)->classname.bits (),
			                         count,
			                         reg,
			                         rig,
			                         alive,
			                         E (e)->model.bits ()));
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		Ent (e).set (&qfields::vr_ad_tested, 0.0f);
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (bi::sprintf (QS ("admtest: %g AD monster classes\n"), n));
}

// vr_ad_monsters_test.qc:49
Ent AD_MT_Find ()
{
	QCPP_FN (AD_MT_Find);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int best = G->world.ofs ();
	float bestd = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->ad_classtype || E (e)->dw_mon) &&
		    E (e)->modelindex && (qbi::vlen (E (e)->origin - E (p)->origin) < bestd))
		{
			best = e;
			bestd = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (QS ("admtest: no AD monster\n"));
	}
	return Ent (best);
}

// vr_ad_monsters_test.qc:69
void AD_MT_Nearest ()
{
	QCPP_ENTERF (19740);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int m = qc::AD_MT_Find ().ofs ();
	if (m == G->world.ofs ())
	{
		QCPP_LEAVE ();
		return;
	}
	float head = qc::VR_AD_PositionalHead (Ent (m));
	bi::dprint (bi::sprintf (QS ("admtest: near %s model %s mon %g head %g"),
	                         E (m)->classname.bits (),
	                         E (m)->model.bits (),
	                         E (m)->vr_ad_mon,
	                         head));
	I (OFS_RETURN) = qc::VR_Decap_HeadModel (Ent (m)).id ();
	bi::dprint (bi::sprintf (QS (" (%g %g %g left %g) headmdl %s"),
	                         E (m)->vr_ad_headf,
	                         E (m)->vr_ad_headu,
	                         E (m)->vr_ad_headr,
	                         E (m)->vr_ad_headl,
	                         F (OFS_RETURN)));
	float t0 = E (m)->vr_ad_corpseh != 0.0f;
	float t1 = E (m)->vr_kd_chance_h != 0.0f;
	bi::dprint (bi::sprintf (QS (" corpse %g kd %g rig %g\n"), t0, t1, bi::canragdoll (Ent (m))));
	bi::isragdoll (Ent (m));
	bi::dprint (bi::sprintf (QS ("admtest: state health %g ragdoll %g knockdown %g headless %g limbcut %g"),
	                         E (m)->health,
	                         F (OFS_RETURN),
	                         E (m)->vr_knockdown,
	                         E (m)->vr_headless,
	                         E (m)->vr_limbcut));
	bi::dprint (bi::sprintf (QS (" corpse %g dying %g solid %g frame %g gibbed %g"),
	                         E (m)->vr_corpse,
	                         E (m)->vr_corpse_dying,
	                         E (m)->solid,
	                         E (m)->frame,
	                         E (m)->ad_gibbed));
	bi::dprint (bi::sprintf (QS (" flags %g away %.0f\n"), E (m)->flags, qbi::vlen (E (m)->origin - E (p)->origin)));
	bi::dprint (bi::sprintf (QS ("admtest: stealth enemy %s state %g meter %.2f class %g time %.1f\n"),
	                         E (E (m)->enemy)->classname.bits (),
	                         E (m)->stl_state,
	                         E (m)->stl_meter,
	                         E (m)->stl_class,
	                         G->time));
	QCPP_LEAVE ();
	return;
}

// vr_ad_monsters_test.qc:90
void AD_MonstersTestFrame ()
{
	QCPP_FN (AD_MonstersTestFrame);
	float t2 = F (77512); // (read before written on a path: the VM's slot)
	float r;
	float request = qbi::cvar_hget (G->cvarh_vr_ad_mtest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_ad_mtest"), QS ("0"));
	if (request == 1.0f)
	{
		qc::AD_MT_Report ();
		return;
	}
	if (request == 2.0f)
	{
		qc::AD_MT_Nearest ();
		return;
	}
	if ((request == 3.0f) || (request == 4.0f))
	{
		int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
		int m = qc::AD_MT_Find ().ofs ();
		if (!(m != G->world.ofs ()))
		{
			return;
		}
		{
			const SelfScope selfScope {Ent (p)};
			qc::T_Damage (Ent (m), Ent (p), Ent (p), request == 3.0f ? qbi::max_ (1.0f, E (m)->health) : 1000.0f);
		}
		bi::dprint (bi::sprintf (QS ("admtest: %s hit: health %g corpse %g gibbed %g drawn %g\n"),
		                         E (m)->classname.bits (),
		                         E (m)->health,
		                         E (m)->vr_corpse,
		                         E (m)->ad_gibbed,
		                         float (E (m)->modelindex != 0.0f)));
		return;
	}
	if (request == 5.0f)
	{
		int p5 = bi::find (G->world, fld::classname, QS ("player")).ofs ();
		int m5 = G->world.ofs ();
		int e5 = bi::nextent (G->world).ofs ();
		while (frame.turn () && e5)
		{
			float t0 = (float)((int)E (e5)->flags & (int)qk::FL_MONSTER);
			float t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e5)->ad_classtype;
				t2 = E (e5)->dw_mon;
				t1 = t1 || t2;
			}
			t0 = (t0 && t1) && E (e5)->health > 0.0f;
			t1 = E (e5)->takedamage;
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = m5 == G->world.ofs ();
				if (!QI (t1))
				{
					t2 = qbi::vlen (E (e5)->origin - E (p5)->origin);
					t2 = t2 < qbi::vlen (E (m5)->origin - E (p5)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				m5 = e5;
			}
			e5 = bi::nextent (Ent (e5)).ofs ();
		}
		if (m5 != G->world.ofs ())
		{
			float before = G->killed_monsters;
			{
				const SelfScope selfScope2 {Ent (p5)};
				r = qc::VR_FoeGrab_NeckSnap (Ent (m5), 1.0f, 0.0f);
			}
			bi::dprint (bi::sprintf (QS ("admtest: %s neck snapped: result %g health %g deadflag %g killed %g\n"),
			                         E (m5)->classname.bits (),
			                         r,
			                         E (m5)->health,
			                         E (m5)->deadflag,
			                         G->killed_monsters - before));
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
