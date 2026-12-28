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
constexpr int AD_MT_Report = 19738;
constexpr int AD_MT_Find = 19739;
constexpr int AD_MonstersTestFrame = 19741;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm admtest_g_ad_monster_classes_nl {70891}; // "admtest: %g AD monster classes\n"
constexpr game::StrImm admtest_near_s_model_s_mon {70893}; // "admtest: near %s model %s mon %g head %g"
constexpr game::StrImm admtest_no_ad_monster_nl {70892}; // "admtest: no AD monster\n"
constexpr game::StrImm admtest_s_g_registered_g_rigged {70890}; // "admtest: %s %g registered %g rigged %g alive %g model %s\n"
constexpr game::StrImm admtest_s_hit_health_g_corpse {70900}; // "admtest: %s hit: health %g corpse %g gibbed %g drawn %g\n"
constexpr game::StrImm admtest_s_neck_snapped_result_g {70901}; // "admtest: %s neck snapped: result %g health %g deadflag %g..."
constexpr game::StrImm admtest_state_health_g_ragdoll_g {70896}; // "admtest: state health %g ragdoll %g knockdown %g headless..."
constexpr game::StrImm admtest_stealth_enemy_s_state_g {70899}; // "admtest: stealth enemy %s state %g meter %.2f class %g ti..."
constexpr game::StrImm corpse_g_dying_g_solid_g {70897}; // " corpse %g dying %g solid %g frame %g gibbed %g"
constexpr game::StrImm corpse_g_kd_g_rig_g {70895}; // " corpse %g kd %g rig %g\n"
constexpr game::StrImm flags_g_away_0f_nl {70898}; // " flags %g away %.0f\n"
constexpr game::StrImm g_g_g_left_g_headmdl {70894}; // " (%g %g %g left %g) headmdl %s"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_ad_mtest {51129}; // "vr_ad_mtest"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ad_monsters_test.qc:15
void AD_MT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MT_Report);
	float t1 = F (86936); // (read before written on a path: the VM's slot)
	float n, count, reg, rig, alive, t0;
	int e, f;
	// float n = 0;
	n = 0.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!(e.flags & FL_MONSTER) || !(e.ad_classtype || e.dw_mon) || e.vr_ad_tested)
		t0 = !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (!QI (t0))
		{
			t1 = E (e)->ad_classtype;
			t1 = !(t1 || E (e)->dw_mon);
		}
		t0 = t0 || t1;
		t1 = E (e)->vr_ad_tested;
		if (t0 || t1)
		{
			// continue;
			// float count = 0, reg = 0, rig = 0, alive = 0;
		}
		else
		{
			count = 0.0f;
			reg = 0.0f;
			rig = 0.0f;
			alive = 0.0f;
			// for(f = e; f; f = nextent(f))
			f = e;
			for (;;)
			{
				frame.loop ();
				if (!f)
					break;
				// if((f.flags & FL_MONSTER) && (f.ad_classtype || f.dw_mon) && f.classname == e.classname)
				t0 = (float)((int)E (f)->flags & (int)qk::FL_MONSTER);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (f)->ad_classtype;
					t1 = t1 || E (f)->dw_mon;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (f)->classname, E (e)->classname);
				}
				if (t0 && t1)
				{
					// f.vr_ad_tested = 1;
					Ent (f).set (&qfields::vr_ad_tested, 1.0f);
					// count++;
					count = count + 1.0f;
					// if(f.vr_ad_mon) { reg++; }
					if (E (f)->vr_ad_mon != 0.0f)
					{
						reg = reg + 1.0f;
					}
					// if(canragdoll(f)) { rig++; }
					t0 = bi::canragdoll (Ent (f)) != 0.0f;
					if (QI (t0))
					{
						rig = rig + 1.0f;
					}
					// if(f.health > 0) { alive++; }
					if (E (f)->health > 0.0f)
					{
						alive = alive + 1.0f;
					}
					// }
				}
				f = bi::nextent (Ent (f)).ofs ();
			}
			// n++;
			n = n + 1.0f;
			// e.model));
			bi::dprint (bi::sprintf (qstr::admtest_s_g_registered_g_rigged,
			                         E (e)->classname.bits (),
			                         count,
			                         reg,
			                         rig,
			                         alive,
			                         E (e)->model.bits ()));
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// e.vr_ad_tested = 0;
		Ent (e).set (&qfields::vr_ad_tested, 0.0f);
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// dprint(sprintf("admtest: %g AD monster classes\n", n));
	bi::dprint (bi::sprintf (qstr::admtest_g_ad_monster_classes_nl, n));
	// };
}

// vr_ad_monsters_test.qc:49
Ent AD_MT_Find ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MT_Find);
	float bestd, t0, t1;
	int p, best, e;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 100000;
	bestd = 100000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && (e.ad_classtype || e.dw_mon) && e.modelindex && vlen(e.origin - p.origin) < bestd)
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->ad_classtype;
			t1 = t1 || E (e)->dw_mon;
		}
		t0 = t0 && t1;
		t1 = E (e)->modelindex;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < bestd;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestd = vlen(e.origin - p.origin);
			bestd = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("admtest: no AD monster\n");
		bi::dprint (qstr::admtest_no_ad_monster_nl);
	}
	// return best;
	return Ent (best);
}

// vr_ad_monsters_test.qc:69
void AD_MT_Nearest ()
{
	QCPP_ENTERF (19740);
	float head, t0, t1;
	int p, m;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity m = AD_MT_Find();
	m = qc::AD_MT_Find ().ofs ();
	// if(m == world)
	if (m == G->world.ofs ())
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float head = VR_AD_PositionalHead(m);
	head = qc::VR_AD_PositionalHead (Ent (m));
	// dprint(sprintf("admtest: near %s model %s mon %g head %g", m.classname, m.model, m.vr_ad_mon, head));
	bi::dprint (
	    bi::sprintf (qstr::admtest_near_s_model_s_mon, E (m)->classname.bits (), E (m)->model.bits (), E (m)->vr_ad_mon, head));
	// dprint(sprintf(" (%g %g %g left %g) headmdl %s", m.vr_ad_headf, m.vr_ad_headu, m.vr_ad_headr, m.vr_ad_headl, VR_Decap_HeadModel(m)));
	I (OFS_RETURN) = qc::VR_Decap_HeadModel (Ent (m)).id ();
	bi::dprint (bi::sprintf (qstr::g_g_g_left_g_headmdl,
	                         E (m)->vr_ad_headf,
	                         E (m)->vr_ad_headu,
	                         E (m)->vr_ad_headr,
	                         E (m)->vr_ad_headl,
	                         F (OFS_RETURN)));
	// dprint(sprintf(" corpse %g kd %g rig %g\n", m.vr_ad_corpseh != 0, m.vr_kd_chance_h != 0, canragdoll(m)));
	t0 = E (m)->vr_ad_corpseh != 0.0f;
	t1 = E (m)->vr_kd_chance_h != 0.0f;
	bi::dprint (bi::sprintf (qstr::corpse_g_kd_g_rig_g, t0, t1, bi::canragdoll (Ent (m))));
	// dprint(sprintf("admtest: state health %g ragdoll %g knockdown %g headless %g limbcut %g", m.health, isragdoll(m),
	bi::isragdoll (Ent (m));
	// m.vr_knockdown, m.vr_headless, m.vr_limbcut));
	bi::dprint (bi::sprintf (qstr::admtest_state_health_g_ragdoll_g,
	                         E (m)->health,
	                         F (OFS_RETURN),
	                         E (m)->vr_knockdown,
	                         E (m)->vr_headless,
	                         E (m)->vr_limbcut));
	// m.ad_gibbed));
	bi::dprint (bi::sprintf (qstr::corpse_g_dying_g_solid_g,
	                         E (m)->vr_corpse,
	                         E (m)->vr_corpse_dying,
	                         E (m)->solid,
	                         E (m)->frame,
	                         E (m)->ad_gibbed));
	// dprint(sprintf(" flags %g away %.0f\n", m.flags, vlen(m.origin - p.origin)));
	bi::dprint (bi::sprintf (qstr::flags_g_away_0f_nl, E (m)->flags, qbi::vlen (E (m)->origin - E (p)->origin)));
	// dprint(sprintf("admtest: stealth enemy %s state %g meter %.2f class %g time %.1f\n", m.enemy.classname, m.stl_state,
	// m.stl_meter, m.stl_class, time));
	bi::dprint (bi::sprintf (qstr::admtest_stealth_enemy_s_state_g,
	                         E (E (m)->enemy)->classname.bits (),
	                         E (m)->stl_state,
	                         E (m)->stl_meter,
	                         E (m)->stl_class,
	                         G->time));
	// };
	QCPP_LEAVE ();
	return;
}

// vr_ad_monsters_test.qc:90
void AD_MonstersTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MonstersTestFrame);
	float t2 = F (77512); // (read before written on a path: the VM's slot)
	float request, ternary, before, r, t0, t1;
	int p, m, p5, m5, e5;
	// float request = cvar_hget(cvarh_vr_ad_mtest);
	request = qbi::cvar_hget (G->cvarh_vr_ad_mtest);
	// if(!request)
	if (!QI (request))
	{
		// return;
		return;
	}
	// cvar_set("vr_ad_mtest", "0");
	bi::cvar_set (qstr::vr_ad_mtest, qstr::n0);
	// if(request == 1)
	if (request == 1.0f)
	{
		// AD_MT_Report();
		qc::AD_MT_Report ();
		// };
		return;
	}
	// else if(request == 2)
	if (request == 2.0f)
	{
		// AD_MT_Nearest();
		qc::AD_MT_Nearest ();
		// };
		return;
	}
	// else if(request == 3 || request == 4)
	if ((request == 3.0f) || (request == 4.0f))
	{
		// entity p = VR_Player();
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// entity m = AD_MT_Find();
		m = qc::AD_MT_Find ().ofs ();
		// if(m != world)
		if (!(m != G->world.ofs ()))
		{
			return;
		}
		// entity oldSelf = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// T_Damage(m, p, p, request == 3 ? max(1, m.health) : 1000);
			if (request == 3.0f)
			{
				t0 = qbi::max_ (1.0f, E (m)->health);
				ternary = t0;
			}
			else
			{
				ternary = 1000.0f;
			}
			qc::T_Damage (Ent (m), Ent (p), Ent (p), ternary);
			// self = oldSelf;
		}
		// m.ad_gibbed, m.modelindex != 0));
		bi::dprint (bi::sprintf (qstr::admtest_s_hit_health_g_corpse,
		                         E (m)->classname.bits (),
		                         E (m)->health,
		                         E (m)->vr_corpse,
		                         E (m)->ad_gibbed,
		                         float (E (m)->modelindex != 0.0f)));
		// };
		return;
	}
	// else if(request == 5)
	if (request == 5.0f)
	{
		// entity p5 = VR_Player();
		p5 = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// entity m5 = world;
		m5 = G->world.ofs ();
		// for(entity e5 = nextent(world); e5; e5 = nextent(e5))
		e5 = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e5)
				break;
			// if((e5.flags & FL_MONSTER) && (e5.ad_classtype || e5.dw_mon) && e5.health > 0 && e5.takedamage &&
			t0 = (float)((int)E (e5)->flags & (int)qk::FL_MONSTER);
			t1 = t0 != 0.0f;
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
				// (m5 == world || vlen(e5.origin - p5.origin) < vlen(m5.origin - p5.origin)))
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
				// m5 = e5;
				m5 = e5;
			}
			// }
			e5 = bi::nextent (Ent (e5)).ofs ();
		}
		// if(m5 != world)
		if (m5 != G->world.ofs ())
		{
			// float before = killed_monsters;
			before = G->killed_monsters;
			// entity oldSelf5 = self;
			// self = p5;
			{
				const SelfScope selfScope2 {Ent (p5)};
				// float r = VR_FoeGrab_NeckSnap(m5, 1, 0);
				r = qc::VR_FoeGrab_NeckSnap (Ent (m5), 1.0f, 0.0f);
				// self = oldSelf5;
			}
			// m5.health, m5.deadflag, killed_monsters - before));
			bi::dprint (bi::sprintf (qstr::admtest_s_neck_snapped_result_g,
			                         E (m5)->classname.bits (),
			                         r,
			                         E (m5)->health,
			                         E (m5)->deadflag,
			                         G->killed_monsters - before));
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_MT_Report ()
{
	float* const qg = qcvm->globals;
	qc::AD_MT_Report ();
	QCPP_DONEG ();
}
void AD_MT_Find ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_MT_Find ().ofs ();
}
void AD_MT_Nearest ()
{
	float* const qg = qcvm->globals;
	qc::AD_MT_Nearest ();
	QCPP_DONEG ();
}
void AD_MonstersTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::AD_MonstersTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
