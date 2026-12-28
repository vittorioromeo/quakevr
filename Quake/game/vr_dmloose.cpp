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
namespace fld
{
constexpr int classname = 28;
constexpr int vr_gib = 554;
constexpr int vr_dml_next = 2124;
} // namespace fld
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
	return !(float)((int)E (g_)->flags & (int)qk::FL_CLIENT) && QCPP_SNE (E (g_)->classname, qstr::bodyque) &&
	       !E (g_)->vr_sgib && QCPP_SNE (E (g_)->classname, qstr::vr_limb) && (E (g_)->carry_player == G->world) &&
	       (E (g_)->vr_skewer_p == G->world) && (E (g_)->fg_state == 0.0f);
}

// vr_dmloose.qc:23
float VR_DMLoose_WeaponCounts (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_WeaponCounts);
	float t1 = F (81780); // (read before written on a path: the VM's slot)
	int t0 = QI (E (w)->carry_player == G->world);
	if (t0)
	{
		t1 = E (w)->fg_state == 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		float t90 = qc::GetThrownWeaponTimeout (w);
		t1 = G->time <= t90;
	}
	return QF (t0) && t1;
}

// vr_dmloose.qc:32
Ent VR_DMLoose_Chain (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Chain);
	float t0;
	int ternary, ternary_77505;
	int first = G->world.ofs ();
	int last = G->world.ofs ();
	G->vr_dml_count = 0.0f;
	if (kind != 0.0f)
	{
		t0 = bi::find (G->world, fld::classname, qstr::thrown_weapon).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	}
	int e = ternary;
	while (frame.turn () && e)
	{
		if ((kind != 0.0f ? qc::VR_DMLoose_WeaponCounts (Ent (e)) : qc::VR_DMLoose_GibCounts (Ent (e))) != 0.0f)
		{
			Ent (e).set (&qfields::vr_dml_next, G->world);
			if (last)
			{
				Ent (last).set (&qfields::vr_dml_next, Ent (e));
			}
			else
			{
				first = e;
			}
			last = e;
			G->vr_dml_count = G->vr_dml_count + 1.0f;
		}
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
	return Ent (first);
}

// vr_dmloose.qc:53
float VR_DMLoose_Age (Ent e, float kind)
{
	const FnFrame frame (fnum::VR_DMLoose_Age);
	if (kind != 0.0f)
	{
		return qc::GetThrownWeaponTimeout (e);
	}
	return E (e)->vr_gib_made;
}

// vr_dmloose.qc:59
void VR_DMLoose_Cap (float kind, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Cap);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	int first = qc::VR_DMLoose_Chain (kind).ofs ();
	while (frame.turn () && QF (first) && (G->vr_dml_count > most))
	{
		int oldest = G->world.ofs ();
		int before = G->world.ofs ();
		int prev = G->world.ofs ();
		int e = first;
		while (frame.turn () && e)
		{
			float t0 = oldest == G->world.ofs ();
			if (!QI (t0))
			{
				t1 = qc::VR_DMLoose_Age (Ent (e), kind);
				t1 = t1 < qc::VR_DMLoose_Age (Ent (oldest), kind);
			}
			if (t0 || t1)
			{
				oldest = e;
				before = prev;
			}
			prev = e;
			e = E (e)->vr_dml_next.ofs ();
		}
		if (before)
		{
			t1 = QF (QCPP_ADDRESS (before, fld::vr_dml_next, 209888));
			QCPP_STOREP (QI (t1), E (oldest)->vr_dml_next);
		}
		else
		{
			first = E (oldest)->vr_dml_next.ofs ();
		}
		G->vr_dml_count = G->vr_dml_count + -1.0f;
		if (kind != 0.0f)
		{
			// (as wpnthrow_think's deathmatch removal)
			qc::VR_Saw_PropStop (Ent (oldest));
			bi::remove (Ent (oldest));
			G->vr_dml_weapons_gone = G->vr_dml_weapons_gone + 1.0f;
			continue;
		}
		qc::VR_Head_StopFlies (Ent (oldest));
		Ent (oldest).set (&qfields::vr_gib, 0.0f);
		bi::remove (Ent (oldest));
		G->vr_dml_gibs_gone = G->vr_dml_gibs_gone + 1.0f;
	}
}

// vr_dmloose.qc:97
void VR_DMLoose_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMLoose_Frame);
	if ((!G->deathmatch) || G->vr_dml_test_off)
	{
		return;
	}
	float most = qbi::floor (qbi::cvar_hget (G->cvarh_vr_dm_gibs_max));
	if (most > 0.0f)
	{
		qc::VR_DMLoose_Cap (0.0f, most);
	}
	most = qbi::floor (qbi::cvar_hget (G->cvarh_vr_dm_weapons_max));
	if (most > 0.0f)
	{
		qc::VR_DMLoose_Cap (1.0f, most);
	}
}

// vr_dmloose.qc:127
float VR_GoreTrim_Counts (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Counts);
	return !(float)((int)E (g_)->flags & (int)qk::FL_CLIENT) && QCPP_SNE (E (g_)->classname, qstr::bodyque) &&
	       !E (g_)->vr_sgib && (E (g_)->carry_player == G->world) && (E (g_)->vr_skewer_p == G->world) &&
	       (E (g_)->fg_state == 0.0f);
}

// vr_dmloose.qc:134
float VR_GoreTrim_Dist (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Dist);
	float best = 999999.0f;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		best = qbi::min_ (best, qbi::vlen (E (g_)->origin - E (p)->origin));
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	return best;
}

// vr_dmloose.qc:144
void VR_GoreTrim_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreTrim_Frame);
	float most = qbi::floor (qbi::cvar_hget (G->cvarh_vr_gore_trim_max));
	float t1 = G->time < G->vr_gtrim_next;
	if ((G->deathmatch || (most <= 0.0f)) || t1)
	{
		return;
	}
	G->vr_gtrim_next = G->time + 0.5f;
	float age = qbi::cvar_hget (G->cvarh_vr_gore_trim_age);
	float near_ = qbi::cvar_hget (G->cvarh_vr_gore_trim_near);
	int first = G->world.ofs ();
	int last = G->world.ofs ();
	float n = 0.0f;
	int e = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		if (!QI (qc::VR_GoreTrim_Counts (Ent (e))))
		{
		}
		else
		{
			n = n + 1.0f;
			if ((G->time - E (e)->vr_gib_made) < age)
			{
			}
			else
			{
				float d = qc::VR_GoreTrim_Dist (Ent (e));
				if (d <= near_)
				{
				}
				else
				{
					Ent (e).set (&qfields::vr_dml_next, G->world);
					Ent (e).set (&qfields::vr_gtrim_dist, d);
					if (last)
					{
						Ent (last).set (&qfields::vr_dml_next, Ent (e));
					}
					else
					{
						first = e;
					}
					last = e;
				}
			}
		}
		e = bi::findflags (Ent (e), fld::vr_gib, 1.0f).ofs ();
	}
	while (frame.turn () && QF (first) && (n > most))
	{
		int far_ = G->world.ofs ();
		int before = G->world.ofs ();
		int prev = G->world.ofs ();
		int c = first;
		while (frame.turn () && c)
		{
			float t0 = far_ == G->world.ofs ();
			if (!QI (t0))
			{
				t1 = E (c)->vr_gtrim_dist > E (far_)->vr_gtrim_dist;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = (E (c)->vr_gtrim_dist == E (far_)->vr_gtrim_dist) && (E (c)->vr_gib_made < E (far_)->vr_gib_made);
			}
			if (t0 || t1)
			{
				far_ = c;
				before = prev;
			}
			prev = c;
			c = E (c)->vr_dml_next.ofs ();
		}
		if (before)
		{
			t1 = QF (QCPP_ADDRESS (before, fld::vr_dml_next, 210074));
			QCPP_STOREP (QI (t1), E (far_)->vr_dml_next);
		}
		else
		{
			first = E (far_)->vr_dml_next.ofs ();
		}
		n = n + -1.0f;
		G->vr_gtrim_gone = G->vr_gtrim_gone + 1.0f;
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::goretrim_s_removed_at_d_units, E (far_)->model.bits (), E (far_)->vr_gtrim_dist, most));
		}
		if (QCPP_SEQ (E (far_)->classname, qstr::vr_limb))
		{
			// (as VR_Limb_MakeRoom)
			Ent (far_).set (&qfields::classname, qstr::vr_limb_gone);
			Ent (far_).set (&qfields::nextthink2, 0.0f);
		}
		else
		{
			qc::VR_Head_StopFlies (Ent (far_));
		}
		Ent (far_).set (&qfields::vr_gib, 0.0f);
		bi::remove (Ent (far_));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
