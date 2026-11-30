// vr_dmloose.cpp -- the game code of QuakeC's vr_dmloose.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_dmloose.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int vr_gib = 554;
constexpr int vr_dml_next = 2124;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int findflags = 304;
constexpr int remove = 14;
constexpr int sprintf = 65;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DMLoose_GibCounts = 3090;
constexpr int VR_DMLoose_WeaponCounts = 3091;
constexpr int VR_DMLoose_Chain = 3092;
constexpr int VR_DMLoose_Age = 3093;
constexpr int VR_DMLoose_Cap = 3094;
constexpr int VR_DMLoose_Frame = 3095;
constexpr int VR_GoreTrim_Counts = 3096;
constexpr int VR_GoreTrim_Dist = 3097;
constexpr int VR_GoreTrim_Frame = 3098;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_dmloose.qc:16
float VR_DMLoose_GibCounts (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_GibCounts, 4);
	float t0;
	int t1 = I(81780); // (read before written on a path: the VM's slot)
	// return !(g.flags & FL_CLIENT) && g.classname != "bodyque" && !g.vr_sgib && g.classname != "vr_limb" &&
	t0 = !(float)((int)E(g_)->flags & (int)G->FL_CLIENT_);
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(g_)->classname, QSTR(57280, "bodyque")));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!E(g_)->vr_sgib);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(g_)->classname, QSTR(57281, "vr_limb")));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// g.carry_player == world && g.vr_skewer_p == world && g.fg_state == 0;
		t1 = QI(E(g_)->carry_player == G->world);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(g_)->vr_skewer_p == G->world);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(g_)->fg_state == 0.0f);
	}
	return t0 && QF(t1);
}

// vr_dmloose.qc:23
float VR_DMLoose_WeaponCounts (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_WeaponCounts, 3);
	float t1 = F(81780); // (read before written on a path: the VM's slot)
	int t0;
	// return w.carry_player == world && w.fg_state == 0 && time <= GetThrownWeaponTimeout(w);
	t0 = QI(E(w)->carry_player == G->world);
	if (t0)
	{
		t1 = E(w)->fg_state == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		F(OFS_RETURN) = qc::GetThrownWeaponTimeout(w);
		t1 = G->time <= F(OFS_RETURN);
	}
	return QF(t0) && t1;
}

// vr_dmloose.qc:32
int VR_DMLoose_Chain (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Chain, 5);
	float ternary_77504, t0;
	int first, last, e, ternary, ternary_77505;
	// entity first = world, last = world;
	first = G->world.ofs ();
	last = G->world.ofs ();
	// vr_dml_count = 0;
	G->vr_dml_count = 0.0f;
	// entity e = kind ? find(world, classname, "thrown_weapon") : findflags(world, vr_gib, 1);
	if (kind != 0.0f)
	{
		t0 = QBUILTINF(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		ternary = QI(t0);
	}
	else
	{
		ternary = QBUILTINI(qb::findflags, G->world, fld::vr_gib, 1.0f);
	}
	e = ternary;
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(kind ? VR_DMLoose_WeaponCounts(e) : VR_DMLoose_GibCounts(e))
		if (kind != 0.0f)
		{
			t0 = qc::VR_DMLoose_WeaponCounts(e);
			ternary_77504 = t0;
		}
		else
		{
			ternary_77504 = qc::VR_DMLoose_GibCounts(e);
		}
		if (ternary_77504 != 0.0f)
		{
			// e.vr_dml_next = world;
			Ent (e).set (&qfields::vr_dml_next, G->world);
			// if(last) { last.vr_dml_next = e; } else { first = e; }
			if (last)
			{
				Ent (last).set (&qfields::vr_dml_next, Ent (e));
			}
			else
			{
				first = e;
				// last = e;
			}
			last = e;
			// vr_dml_count++;
			G->vr_dml_count = G->vr_dml_count + 1.0f;
		}
		// e = kind ? find(e, classname, "thrown_weapon") : findflags(e, vr_gib, 1);
		if (kind != 0.0f)
		{
			t0 = QBUILTINF(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
			ternary_77505 = QI(t0);
		}
		else
		{
			ternary_77505 = QBUILTINI(qb::findflags, e, fld::vr_gib, 1.0f);
		}
		e = ternary_77505;
	}
	// }
	// return first;
	return first;
}

// vr_dmloose.qc:53
float VR_DMLoose_Age (int e, float kind)
{
	const FnFrame frame (fnum::VR_DMLoose_Age, 2);
	float ternary, t0;
	// return kind ? GetThrownWeaponTimeout(e) : e.vr_gib_made;
	if (kind != 0.0f)
	{
		t0 = qc::GetThrownWeaponTimeout(e);
		ternary = t0;
		return ternary;
	}
	ternary = E(e)->vr_gib_made;
	return ternary;
}

// vr_dmloose.qc:59
void VR_DMLoose_Cap (float kind, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Cap, 2);
	float t1 = F(77507); // (read before written on a path: the VM's slot)
	float t0;
	int first, oldest, before, prev, e;
	// entity first = VR_DMLoose_Chain(kind);
	first = qc::VR_DMLoose_Chain(kind);
	// while(first && vr_dml_count > most)
	for (;;)
	{
		frame.loop (3);
		if (!(QF(first) && (G->vr_dml_count > most))) break;
		// entity oldest = world, before = world, prev = world;
		oldest = G->world.ofs ();
		before = G->world.ofs ();
		prev = G->world.ofs ();
		// for(entity e = first; e; e = e.vr_dml_next)
		e = first;
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(oldest == world || VR_DMLoose_Age(e, kind) < VR_DMLoose_Age(oldest, kind))
			t0 = oldest == G->world.ofs ();
			if (!QI(t0))
			{
				F(OFS_RETURN) = qc::VR_DMLoose_Age(e, kind);
				t1 = F(OFS_RETURN);
				t1 = t1 < qc::VR_DMLoose_Age(oldest, kind);
			}
			if (t0 || t1)
			{
				// oldest = e;
				oldest = e;
				// before = prev;
				before = prev;
			}
			// prev = e;
			prev = e;
			// }
			e = E(e)->vr_dml_next.ofs ();
		}
		// if(before) { before.vr_dml_next = oldest.vr_dml_next; } else { first = oldest.vr_dml_next; }
		if (before)
		{
			t1 = QF(QCPP_ADDRESS(before, fld::vr_dml_next, 209888));
			QCPP_STOREP(QI(t1), E(oldest)->vr_dml_next);
		}
		else
		{
			first = E(oldest)->vr_dml_next.ofs ();
			// vr_dml_count--;
		}
		G->vr_dml_count = G->vr_dml_count + -1.0f;
		// if(kind)
		if (kind != 0.0f)
		{
			// VR_Saw_PropStop(oldest); // (as wpnthrow_think's deathmatch removal)
			qc::VR_Saw_PropStop(oldest);
			// remove(oldest);
			QBUILTIN(qb::remove, oldest);
			// vr_dml_weapons_gone++;
			G->vr_dml_weapons_gone = G->vr_dml_weapons_gone + 1.0f;
			// else
			continue;
		}
		// VR_Head_StopFlies(oldest);
		qc::VR_Head_StopFlies(oldest);
		// oldest.vr_gib = FALSE;
		Ent (oldest).set (&qfields::vr_gib, 0.0f);
		// remove(oldest);
		QBUILTIN(qb::remove, oldest);
		// vr_dml_gibs_gone++;
		G->vr_dml_gibs_gone = G->vr_dml_gibs_gone + 1.0f;
	}
	// }
	// };
}

// vr_dmloose.qc:97
void VR_DMLoose_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Frame, 3);
	float most;
	// if(!deathmatch || vr_dml_test_off)
	if ((!G->deathmatch) || G->vr_dml_test_off)
	{
		// return;
		return;
	}
	// float most = floor(cvar_hget(cvarh_vr_dm_gibs_max));
	most = qbi::floor(qbi::cvar_hget(G->cvarh_vr_dm_gibs_max));
	// if(most > 0)
	if (most > 0.0f)
	{
		// VR_DMLoose_Cap(0, most);
		qc::VR_DMLoose_Cap(0.0f, most);
	}
	// most = floor(cvar_hget(cvarh_vr_dm_weapons_max));
	most = qbi::floor(qbi::cvar_hget(G->cvarh_vr_dm_weapons_max));
	// if(most > 0)
	if (most > 0.0f)
	{
		// VR_DMLoose_Cap(1, most);
		qc::VR_DMLoose_Cap(1.0f, most);
	}
	// };
}

// vr_dmloose.qc:127
float VR_GoreTrim_Counts (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Counts, 4);
	float t0;
	int t1 = I(81780); // (read before written on a path: the VM's slot)
	// return !(g.flags & FL_CLIENT) && g.classname != "bodyque" && !g.vr_sgib && g.carry_player == world &&
	t0 = !(float)((int)E(g_)->flags & (int)G->FL_CLIENT_);
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(g_)->classname, QSTR(57280, "bodyque")));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!E(g_)->vr_sgib);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(g_)->carry_player == G->world);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// g.vr_skewer_p == world && g.fg_state == 0;
		t1 = QI(E(g_)->vr_skewer_p == G->world);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(g_)->fg_state == 0.0f);
	}
	return t0 && QF(t1);
}

// vr_dmloose.qc:134
float VR_GoreTrim_Dist (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Dist, 5);
	float best;
	int p;
	// float best = 999999;
	best = 999999.0f;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// best = min(best, vlen(g.origin - p.origin));
		best = qbi::min_(best, qbi::vlen(E(g_)->origin - E(p)->origin));
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// return best;
	return best;
}

// vr_dmloose.qc:144
void VR_GoreTrim_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Frame, 2);
	float most, age, near_, n, d, t0, t1, t2;
	int first, last, e, far_, before, prev, c;
	// float most = floor(cvar_hget(cvarh_vr_gore_trim_max));
	most = qbi::floor(qbi::cvar_hget(G->cvarh_vr_gore_trim_max));
	// if(deathmatch || most <= 0 || time < vr_gtrim_next)
	t1 = G->time < G->vr_gtrim_next;
	if ((G->deathmatch || (most <= 0.0f)) || t1)
	{
		// return;
		return;
	}
	// vr_gtrim_next = time + 0.5;
	G->vr_gtrim_next = G->time + 0.5f;
	// float age = cvar_hget(cvarh_vr_gore_trim_age);
	age = qbi::cvar_hget(G->cvarh_vr_gore_trim_age);
	// float near = cvar_hget(cvarh_vr_gore_trim_near);
	near_ = qbi::cvar_hget(G->cvarh_vr_gore_trim_near);
	// entity first = world, last = world;
	first = G->world.ofs ();
	last = G->world.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(entity e = findflags(world, vr_gib, 1); e; e = findflags(e, vr_gib, 1))
	e = QBUILTINI(qb::findflags, G->world, fld::vr_gib, 1.0f);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(!VR_GoreTrim_Counts(e))
		t0 = qc::VR_GoreTrim_Counts(e);
		if (!QI(t0))
		{
			// continue;
			// n++;
		}
		else
		{
			n = n + 1.0f;
			// if(time - e.vr_gib_made < age)
			if ((G->time - E(e)->vr_gib_made) < age)
			{
				// continue;
				// float d = VR_GoreTrim_Dist(e);
			}
			else
			{
				d = qc::VR_GoreTrim_Dist(e);
				// if(d <= near)
				if (d <= near_)
				{
					// continue;
					// e.vr_dml_next = world;
				}
				else
				{
					Ent (e).set (&qfields::vr_dml_next, G->world);
					// e.vr_gtrim_dist = d;
					Ent (e).set (&qfields::vr_gtrim_dist, d);
					// if(last) { last.vr_dml_next = e; } else { first = e; }
					if (last)
					{
						Ent (last).set (&qfields::vr_dml_next, Ent (e));
					}
					else
					{
						first = e;
						// last = e;
					}
					last = e;
					// }
				}
			}
		}
		e = QBUILTINI(qb::findflags, e, fld::vr_gib, 1.0f);
	}
	// while(first && n > most)
	for (;;)
	{
		frame.loop (3);
		if (!(QF(first) && (n > most))) break;
		// entity far = world, before = world, prev = world;
		far_ = G->world.ofs ();
		before = G->world.ofs ();
		prev = G->world.ofs ();
		// for(entity c = first; c; c = c.vr_dml_next)
		c = first;
		for (;;)
		{
			frame.loop (1);
			if (!c) break;
			// if(far == world || c.vr_gtrim_dist > far.vr_gtrim_dist ||
			t0 = far_ == G->world.ofs ();
			if (!QI(t0))
			{
				t1 = E(c)->vr_gtrim_dist > E(far_)->vr_gtrim_dist;
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				// (c.vr_gtrim_dist == far.vr_gtrim_dist && c.vr_gib_made < far.vr_gib_made))
				t2 = E(far_)->vr_gtrim_dist;
				t1 = E(c)->vr_gtrim_dist == t2;
				if (QI(t1))
				{
					t2 = E(c)->vr_gib_made < E(far_)->vr_gib_made;
				}
				t1 = t1 && t2;
			}
			if (t0 || t1)
			{
				// far = c;
				far_ = c;
				// before = prev;
				before = prev;
			}
			// prev = c;
			prev = c;
			// }
			c = E(c)->vr_dml_next.ofs ();
		}
		// if(before) { before.vr_dml_next = far.vr_dml_next; } else { first = far.vr_dml_next; }
		if (before)
		{
			t1 = QF(QCPP_ADDRESS(before, fld::vr_dml_next, 210074));
			QCPP_STOREP(QI(t1), E(far_)->vr_dml_next);
		}
		else
		{
			first = E(far_)->vr_dml_next.ofs ();
			// n--;
		}
		n = n + -1.0f;
		// vr_gtrim_gone++;
		G->vr_gtrim_gone = G->vr_gtrim_gone + 1.0f;
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("goretrim: %s removed at %d units (the most is %d)\n", far.model, far.vr_gtrim_dist, most));
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(57282, "goretrim: %s removed at %d units (the most is %d)\n"), E(far_)->model.bits (), E(far_)->vr_gtrim_dist, most));
		}
		// if(far.classname == "vr_limb")
		if (QCPP_SEQ(E(far_)->classname, QSTR(57281, "vr_limb")))
		{
			// far.classname = "vr_limb_gone"; // (as VR_Limb_MakeRoom)
			Ent (far_).set (&qfields::classname, game::Str (QSTR(57283, "vr_limb_gone")));
			// far.nextthink2 = 0;
			Ent (far_).set (&qfields::nextthink2, 0.0f);
			// else
			// VR_Head_StopFlies(far);
		}
		else
		{
			qc::VR_Head_StopFlies(far_);
			// far.vr_gib = FALSE;
		}
		Ent (far_).set (&qfields::vr_gib, 0.0f);
		// remove(far);
		QBUILTIN(qb::remove, far_);
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DMLoose_GibCounts ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DMLoose_GibCounts (I(OFS_PARM0));
}
void VR_DMLoose_WeaponCounts ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DMLoose_WeaponCounts (I(OFS_PARM0));
}
void VR_DMLoose_Chain ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DMLoose_Chain (F(OFS_PARM0));
}
void VR_DMLoose_Age ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DMLoose_Age (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_DMLoose_Cap ()
{
	float *const qg = qcvm->globals;
	qc::VR_DMLoose_Cap (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_DMLoose_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DMLoose_Frame ();
	QCPP_DONEG();
}
void VR_GoreTrim_Counts ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GoreTrim_Counts (I(OFS_PARM0));
}
void VR_GoreTrim_Dist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GoreTrim_Dist (I(OFS_PARM0));
}
void VR_GoreTrim_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_GoreTrim_Frame ();
	QCPP_DONEG();
}
} // namespace qct
