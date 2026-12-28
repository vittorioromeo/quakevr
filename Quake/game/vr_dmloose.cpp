// vr_dmloose.cpp -- the game code of QuakeC's vr_dmloose.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bodyque {57280}; // "bodyque"
constexpr game::StrImm goretrim_s_removed_at_d_units {57282}; // "goretrim: %s removed at %d units (the most is %d)\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_limb {57281}; // "vr_limb"
constexpr game::StrImm vr_limb_gone {57283}; // "vr_limb_gone"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dmloose.qc:16
float VR_DMLoose_GibCounts (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_GibCounts);
	float t0;
	int t1 = I (81780); // (read before written on a path: the VM's slot)
	// return !(g.flags & FL_CLIENT) && g.classname != "bodyque" && !g.vr_sgib && g.classname != "vr_limb" &&
	t0 = !(float)((int)E (g_)->flags & (int)qk::FL_CLIENT);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (g_)->classname, qstr::bodyque));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!E (g_)->vr_sgib);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (g_)->classname, qstr::vr_limb));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// g.carry_player == world && g.vr_skewer_p == world && g.fg_state == 0;
		t1 = QI (E (g_)->carry_player == G->world);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (g_)->vr_skewer_p == G->world);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (g_)->fg_state == 0.0f);
	}
	return t0 && QF (t1);
}

// vr_dmloose.qc:23
float VR_DMLoose_WeaponCounts (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_WeaponCounts);
	float t1 = F (81780); // (read before written on a path: the VM's slot)
	int t0;
	// return w.carry_player == world && w.fg_state == 0 && time <= GetThrownWeaponTimeout(w);
	t0 = QI (E (w)->carry_player == G->world);
	if (t0)
	{
		t1 = E (w)->fg_state == 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		F (OFS_RETURN) = qc::GetThrownWeaponTimeout (w);
		t1 = G->time <= F (OFS_RETURN);
	}
	return QF (t0) && t1;
}

// vr_dmloose.qc:32
Ent VR_DMLoose_Chain (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Chain);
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
		t0 = bi::find (G->world, fld::classname, qstr::thrown_weapon).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	}
	e = ternary;
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(kind ? VR_DMLoose_WeaponCounts(e) : VR_DMLoose_GibCounts(e))
		if (kind != 0.0f)
		{
			t0 = qc::VR_DMLoose_WeaponCounts (Ent (e));
			ternary_77504 = t0;
		}
		else
		{
			ternary_77504 = qc::VR_DMLoose_GibCounts (Ent (e));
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
			t0 = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).bits ();
			ternary_77505 = QI (t0);
		}
		else
		{
			ternary_77505 = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
		}
		e = ternary_77505;
	}
	// }
	// return first;
	return Ent (first);
}

// vr_dmloose.qc:53
float VR_DMLoose_Age (Ent e, float kind)
{
	const FnFrame frame (fnum::VR_DMLoose_Age);
	float ternary, t0;
	// return kind ? GetThrownWeaponTimeout(e) : e.vr_gib_made;
	if (kind != 0.0f)
	{
		t0 = qc::GetThrownWeaponTimeout (e);
		ternary = t0;
		return ternary;
	}
	ternary = E (e)->vr_gib_made;
	return ternary;
}

// vr_dmloose.qc:59
void VR_DMLoose_Cap (float kind, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Cap);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float t0;
	int first, oldest, before, prev, e;
	// entity first = VR_DMLoose_Chain(kind);
	first = qc::VR_DMLoose_Chain (kind).ofs ();
	// while(first && vr_dml_count > most)
	for (;;)
	{
		frame.loop ();
		if (!(QF (first) && (G->vr_dml_count > most)))
			break;
		// entity oldest = world, before = world, prev = world;
		oldest = G->world.ofs ();
		before = G->world.ofs ();
		prev = G->world.ofs ();
		// for(entity e = first; e; e = e.vr_dml_next)
		e = first;
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(oldest == world || VR_DMLoose_Age(e, kind) < VR_DMLoose_Age(oldest, kind))
			t0 = oldest == G->world.ofs ();
			if (!QI (t0))
			{
				t1 = qc::VR_DMLoose_Age (Ent (e), kind);
				t1 = t1 < qc::VR_DMLoose_Age (Ent (oldest), kind);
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
			e = E (e)->vr_dml_next.ofs ();
		}
		// if(before) { before.vr_dml_next = oldest.vr_dml_next; } else { first = oldest.vr_dml_next; }
		if (before)
		{
			t1 = QF (QCPP_ADDRESS (before, fld::vr_dml_next, 209888));
			QCPP_STOREP (QI (t1), E (oldest)->vr_dml_next);
		}
		else
		{
			first = E (oldest)->vr_dml_next.ofs ();
			// vr_dml_count--;
		}
		G->vr_dml_count = G->vr_dml_count + -1.0f;
		// if(kind)
		if (kind != 0.0f)
		{
			// VR_Saw_PropStop(oldest); // (as wpnthrow_think's deathmatch removal)
			qc::VR_Saw_PropStop (Ent (oldest));
			// remove(oldest);
			bi::remove (Ent (oldest));
			// vr_dml_weapons_gone++;
			G->vr_dml_weapons_gone = G->vr_dml_weapons_gone + 1.0f;
			// else
			continue;
		}
		// VR_Head_StopFlies(oldest);
		qc::VR_Head_StopFlies (Ent (oldest));
		// oldest.vr_gib = FALSE;
		Ent (oldest).set (&qfields::vr_gib, 0.0f);
		// remove(oldest);
		bi::remove (Ent (oldest));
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
	const FnFrame frame (fnum::VR_DMLoose_Frame);
	float most;
	// if(!deathmatch || vr_dml_test_off)
	if ((!G->deathmatch) || G->vr_dml_test_off)
	{
		// return;
		return;
	}
	// float most = floor(cvar_hget(cvarh_vr_dm_gibs_max));
	most = qbi::floor (qbi::cvar_hget (G->cvarh_vr_dm_gibs_max));
	// if(most > 0)
	if (most > 0.0f)
	{
		// VR_DMLoose_Cap(0, most);
		qc::VR_DMLoose_Cap (0.0f, most);
	}
	// most = floor(cvar_hget(cvarh_vr_dm_weapons_max));
	most = qbi::floor (qbi::cvar_hget (G->cvarh_vr_dm_weapons_max));
	// if(most > 0)
	if (most > 0.0f)
	{
		// VR_DMLoose_Cap(1, most);
		qc::VR_DMLoose_Cap (1.0f, most);
	}
	// };
}

// vr_dmloose.qc:127
float VR_GoreTrim_Counts (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Counts);
	float t0;
	int t1 = I (81780); // (read before written on a path: the VM's slot)
	// return !(g.flags & FL_CLIENT) && g.classname != "bodyque" && !g.vr_sgib && g.carry_player == world &&
	t0 = !(float)((int)E (g_)->flags & (int)qk::FL_CLIENT);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (g_)->classname, qstr::bodyque));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!E (g_)->vr_sgib);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (g_)->carry_player == G->world);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// g.vr_skewer_p == world && g.fg_state == 0;
		t1 = QI (E (g_)->vr_skewer_p == G->world);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (g_)->fg_state == 0.0f);
	}
	return t0 && QF (t1);
}

// vr_dmloose.qc:134
float VR_GoreTrim_Dist (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Dist);
	float best;
	int p;
	// float best = 999999;
	best = 999999.0f;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// best = min(best, vlen(g.origin - p.origin));
		best = qbi::min_ (best, qbi::vlen (E (g_)->origin - E (p)->origin));
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// return best;
	return best;
}

// vr_dmloose.qc:144
void VR_GoreTrim_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Frame);
	float most, age, near_, n, d, t0, t1, t2;
	int first, last, e, far_, before, prev, c;
	// float most = floor(cvar_hget(cvarh_vr_gore_trim_max));
	most = qbi::floor (qbi::cvar_hget (G->cvarh_vr_gore_trim_max));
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
	age = qbi::cvar_hget (G->cvarh_vr_gore_trim_age);
	// float near = cvar_hget(cvarh_vr_gore_trim_near);
	near_ = qbi::cvar_hget (G->cvarh_vr_gore_trim_near);
	// entity first = world, last = world;
	first = G->world.ofs ();
	last = G->world.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(entity e = findflags(world, vr_gib, 1); e; e = findflags(e, vr_gib, 1))
	e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!VR_GoreTrim_Counts(e))
		t0 = qc::VR_GoreTrim_Counts (Ent (e));
		if (!QI (t0))
		{
			// continue;
			// n++;
		}
		else
		{
			n = n + 1.0f;
			// if(time - e.vr_gib_made < age)
			if ((G->time - E (e)->vr_gib_made) < age)
			{
				// continue;
				// float d = VR_GoreTrim_Dist(e);
			}
			else
			{
				d = qc::VR_GoreTrim_Dist (Ent (e));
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
		e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
	}
	// while(first && n > most)
	for (;;)
	{
		frame.loop ();
		if (!(QF (first) && (n > most)))
			break;
		// entity far = world, before = world, prev = world;
		far_ = G->world.ofs ();
		before = G->world.ofs ();
		prev = G->world.ofs ();
		// for(entity c = first; c; c = c.vr_dml_next)
		c = first;
		for (;;)
		{
			frame.loop ();
			if (!c)
				break;
			// if(far == world || c.vr_gtrim_dist > far.vr_gtrim_dist ||
			t0 = far_ == G->world.ofs ();
			if (!QI (t0))
			{
				t1 = E (c)->vr_gtrim_dist > E (far_)->vr_gtrim_dist;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				// (c.vr_gtrim_dist == far.vr_gtrim_dist && c.vr_gib_made < far.vr_gib_made))
				t2 = E (far_)->vr_gtrim_dist;
				t1 = E (c)->vr_gtrim_dist == t2;
				if (QI (t1))
				{
					t2 = E (c)->vr_gib_made < E (far_)->vr_gib_made;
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
			c = E (c)->vr_dml_next.ofs ();
		}
		// if(before) { before.vr_dml_next = far.vr_dml_next; } else { first = far.vr_dml_next; }
		if (before)
		{
			t1 = QF (QCPP_ADDRESS (before, fld::vr_dml_next, 210074));
			QCPP_STOREP (QI (t1), E (far_)->vr_dml_next);
		}
		else
		{
			first = E (far_)->vr_dml_next.ofs ();
			// n--;
		}
		n = n + -1.0f;
		// vr_gtrim_gone++;
		G->vr_gtrim_gone = G->vr_gtrim_gone + 1.0f;
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("goretrim: %s removed at %d units (the most is %d)\n", far.model, far.vr_gtrim_dist, most));
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (
			    bi::sprintf (qstr::goretrim_s_removed_at_d_units, E (far_)->model.bits (), E (far_)->vr_gtrim_dist, most));
		}
		// if(far.classname == "vr_limb")
		if (QCPP_SEQ (E (far_)->classname, qstr::vr_limb))
		{
			// far.classname = "vr_limb_gone"; // (as VR_Limb_MakeRoom)
			Ent (far_).set (&qfields::classname, qstr::vr_limb_gone);
			// far.nextthink2 = 0;
			Ent (far_).set (&qfields::nextthink2, 0.0f);
			// else
			// VR_Head_StopFlies(far);
		}
		else
		{
			qc::VR_Head_StopFlies (Ent (far_));
			// far.vr_gib = FALSE;
		}
		Ent (far_).set (&qfields::vr_gib, 0.0f);
		// remove(far);
		bi::remove (Ent (far_));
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
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DMLoose_GibCounts (Ent (I (OFS_PARM0)));
}
void VR_DMLoose_WeaponCounts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DMLoose_WeaponCounts (Ent (I (OFS_PARM0)));
}
void VR_DMLoose_Chain ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DMLoose_Chain (F (OFS_PARM0)).ofs ();
}
void VR_DMLoose_Age ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DMLoose_Age (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_DMLoose_Cap ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMLoose_Cap (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DMLoose_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DMLoose_Frame ();
	QCPP_DONEG ();
}
void VR_GoreTrim_Counts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GoreTrim_Counts (Ent (I (OFS_PARM0)));
}
void VR_GoreTrim_Dist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GoreTrim_Dist (Ent (I (OFS_PARM0)));
}
void VR_GoreTrim_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_GoreTrim_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
