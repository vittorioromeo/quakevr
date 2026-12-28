// vr_playerdisarm_grab.cpp -- the game code of QuakeC's vr_playerdisarm_grab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_playerdisarm_grab.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PDG_Log = 20361;
constexpr int VR_PDG_Gap = 20362;
constexpr int VR_PDG_End = 20363;
constexpr int VR_PDG_Try = 20364;
constexpr int VR_PDG_Hold = 20365;
constexpr int VR_PDG_Frame = 20366;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm in_his_hand {72012}; // "in his hand"
constexpr game::StrImm it_falls {72011}; // "it falls"
constexpr game::StrImm let_go {53514}; // "let go"
constexpr game::StrImm pdisarm_s_nl {72005}; // "pdisarm: %s\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pulled_at_2f_m_s {72009}; // "pulled at %.2f m/s"
constexpr game::StrImm s_lets_go_of_s_s {72006}; // "%s lets go of %s's weapon (%s; fastest pull %.2f m/s, %g ..."
constexpr game::StrImm s_s_hand_g_takes_hold {72008}; // "%s's hand %g takes hold of %s's weapon (hand %g), %.1f un..."
constexpr game::StrImm s_s_hand_g_through_s {72007}; // "%s's hand %g through %s's weapon at %.2f m/s: too fast to..."
constexpr game::StrImm s_s_s_hand_g_taken {72010}; // "%s's %s (hand %g) taken by %s (hand %g): %s; %s"
constexpr game::StrImm slipped_off_1f_units_from_it {72013}; // "slipped off, %.1f units from it"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_playerdisarm_grab.qc:17
void VR_PDG_Log (game::Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Log);
	// void(string s) VR_PDG_Log = { dprint(sprintf("pdisarm: %s\n", s)); };
	bi::dprint (bi::sprintf (qstr::pdisarm_s_nl, s));
}

// vr_playerdisarm_grab.qc:22
float VR_PDG_Gap (Ent v, float vh, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Gap);
	float ok;
	// (VR_Melee_Line's helpers read self)
	{
		const SelfScope selfScope (v);
		ok = qc::VR_Parry_WeaponLine (v, vh);
	}
	if (!QI (ok))
	{
		return 1000000.0f;
	}
	float d = qc::VR_SegmentDistanceEps (at, at, G->vr_parry_butt, G->vr_parry_end, 9.99999975e-05f, 9.99999975e-05f);
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		glm::vec3 hs = bi::weaponhotspot (v, vh, i);
		if (qvne (hs, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			d = qbi::min_ (d, qbi::vlen (at - hs));
		}
		i = i + 1.0f;
	}
	return d;
}

// vr_playerdisarm_grab.qc:44
void VR_PDG_End (Ent pl, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_End);
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		float t0 = E (pl)->vr_pdg_of.bits ();
		float t90 = qbi::cvar_hget (G->cvarh_vr_player_disarm_pull);
		qc::VR_PDG_Log (game::Str (QI (
		    bi::sprintf (qstr::s_lets_go_of_s_s, E (pl)->netname.bits (), E (QI (t0))->netname.bits (), why, E (pl)->vr_pdg_peak, t90)
		        .bits ())));
		G->vr_pdg_slips = G->vr_pdg_slips + 1.0f;
	}
	pl.set (&qfields::vr_pdg_of, G->world);
}

// vr_playerdisarm_grab.qc:57
float VR_PDG_Try (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Try);
	float t2 = F (87451); // (read before written on a path: the VM's slot)
	float m2u = qc::VRMetersToUnits ();
	float reach = (qbi::cvar_hget (G->cvarh_vr_player_disarm_reach) * 0.00999999978f) * m2u;
	float lc = bi::lagcompbegin (pl);
	glm::vec3 at = (E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
	int best = G->world.ofs ();
	float bestHand = 0.0f;
	float bestGap = reach;
	int v = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && v)
	{
		float t1 = v != pl.ofs ();
		if (QI (t1))
		{
			t2 = (float)((int)E (v)->flags & (int)qk::FL_CLIENT);
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (v)->health > 0.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (v)->deadflag == qk::DEAD_NO;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = qbi::vlen (E (v)->origin - E (pl)->origin) < 200.0f;
		}
		if (t1 && t2)
		{
			float vh = 0.0f;
			while (frame.turn () && (vh < 2.0f))
			{
				float g_ = qc::VR_PDG_Gap (Ent (v), vh, at);
				if (g_ <= bestGap)
				{
					best = v;
					bestHand = vh;
					bestGap = g_;
				}
				vh = vh + 1.0f;
			}
		}
		v = bi::find (Ent (v), fld::classname, qstr::player).ofs ();
	}
	glm::vec3 rel = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (best)
	{
		QSETV (OFS_RETURN, qc::VRGetEntHandVelU (pl, h));
		glm::vec3 v3 = QV (OFS_RETURN) + E (pl)->velocity;
		QSETV (OFS_RETURN, qc::VRGetEntHandVelU (Ent (best), bestHand));
		rel = v3 - (QV (OFS_RETURN) + E (best)->velocity);
	}
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
	if (!best)
	{
		return 0.0f;
	}
	// (the armed humanoids' rule: a deliberate grab, not a swipe)
	float most = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_speed);
	float sp = (qbi::vlen (rel) * (G->vr_hand_time_scale > 0.0f ? G->vr_hand_time_scale : 1.0f)) / m2u;
	if ((most > 0.0f) && (sp > most))
	{
		qc::VR_PDG_Log (game::Str (QI (
		    bi::sprintf (qstr::s_s_hand_g_through_s, E (pl)->netname.bits (), h, E (best)->netname.bits (), sp).bits ())));
		return 0.0f;
	}
	pl.set (&qfields::vr_pdg_of, Ent (best));
	pl.set (&qfields::vr_pdg_hand, h);
	pl.set (&qfields::vr_pdg_vhand, bestHand);
	pl.set (&qfields::vr_pdg_since, G->time);
	pl.set (&qfields::vr_pdg_peak, 0.0f);
	qc::VR_PDG_Log (game::Str (QI (
	    bi::sprintf (qstr::s_s_hand_g_takes_hold, E (pl)->netname.bits (), h, E (best)->netname.bits (), bestHand, bestGap, sp)
	        .bits ())));
	return 1.0f;
}

// vr_playerdisarm_grab.qc:120
void VR_PDG_Hold (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Hold);
	float t5 = F (77534); // (read before written on a path: the VM's slot)
	int v = E (pl)->vr_pdg_of.ofs ();
	float h = E (pl)->vr_pdg_hand;
	float vh = E (pl)->vr_pdg_vhand;
	float t0 = E (pl)->health <= 0.0f || !qc::VRIsHandEmpty (pl, h);
	if (!QI (t0))
	{
		float t7 = (E (pl)->mainhand_lastreleasetime * (h != qk::cVR_OffHand)) +
		           (E (pl)->offhand_lastreleasetime * (h == qk::cVR_OffHand));
		t5 = t7 > E (pl)->vr_pdg_since;
	}
	if (t0 || t5)
	{
		qc::VR_PDG_End (pl, qstr::let_go);
		return;
	}
	if ((((E (v)->health <= 0.0f) || (E (v)->deadflag != qk::DEAD_NO)) || !(float)((int)E (v)->flags & (int)qk::FL_CLIENT)) ||
	    ((E (v)->weapon * (vh != 0.0f)) + (E (v)->weapon2 * (vh == 0.0f))) == 0.0f)
	{
		// (dead, gone -- a leaver's body is DEAD_DEAD --, or it left his hand some other way)
		qc::VR_PDG_End (pl, qstr::empty);
		return;
	}
	float m2u = qc::VRMetersToUnits ();
	float lc = bi::lagcompbegin (pl);
	glm::vec3 at = (E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
	float gap = qc::VR_PDG_Gap (Ent (v), vh, at);
	QSETV (OFS_RETURN, qc::VRGetEntHandVelU (pl, h));
	glm::vec3 v3 = QV (OFS_RETURN) + E (pl)->velocity;
	QSETV (OFS_RETURN, qc::VRGetEntHandVelU (Ent (v), vh));
	glm::vec3 rel = v3 - (QV (OFS_RETURN) + E (v)->velocity);
	glm::vec3 chest = E (v)->origin + (E (v)->view_ofs * 0.600000024f);
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
	float t9 = qdot (rel, qbi::normalize (at - chest));
	float pull = (t9 * (G->vr_hand_time_scale > 0.0f ? G->vr_hand_time_scale : 1.0f)) / m2u;
	pull = pull * qc::VR_PD_HoldFactor (Ent (v), vh); // (sysweap, B Dual 6: two hands and heft hold it firmer)
	F (OFS_RETURN) = qbi::max_ (E (pl)->vr_pdg_peak, pull);
	pl.set (&qfields::vr_pdg_peak, F (OFS_RETURN));
	if (G->time > E (pl)->vr_pdg_since && pull >= qbi::cvar_hget (G->cvarh_vr_player_disarm_pull))
	{
		pl.set (&qfields::vr_pdg_of, G->world);
		G->vr_pdg_takes = G->vr_pdg_takes + 1.0f;
		float t16 = (E (v)->weapon * (vh != 0.0f)) + (E (v)->weapon2 * (vh == 0.0f));
		int name = qc::WeaponNameOf (t16, (E (v)->weaponflags * (vh != 0.0f)) + (E (v)->weaponflags2 * (vh == 0.0f))).id ();
		int why = bi::sprintf (qstr::pulled_at_2f_m_s, pull).id ();
		qc::VR_Player_Disarm (Ent (v), vh, pl, h, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, game::Str (why));
		int ternary_77519 = (((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) ==
		                     0.0f) != 0.0f
		                        ? qstr::it_falls.id ()
		                        : qstr::in_his_hand.id ();
		qc::VR_PDG_Log (game::Str (QI (
		    bi::sprintf (qstr::s_s_s_hand_g_taken, E (v)->netname.bits (), name, vh, E (pl)->netname.bits (), h, why, ternary_77519)
		        .bits ())));
		return;
	}
	if (gap > ((qbi::cvar_hget (G->cvarh_vr_player_disarm_slip) * 0.00999999978f) * m2u))
	{
		bi::sprintf (qstr::slipped_off_1f_units_from_it, gap);
		qc::VR_PDG_End (pl, game::Str (QI (F (OFS_RETURN))));
	}
}

// vr_playerdisarm_grab.qc:166
void VR_PDG_Frame (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Frame);
	if (!qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp) || !qbi::cvar_hget (G->cvarh_vr_player_disarm_grab) ||
	    !(float)((int)E (pl)->flags & (int)qk::FL_CLIENT))
	{
		pl.set (&qfields::vr_pdg_of, G->world);
		return;
	}
	if (E (pl)->vr_pdg_of)
	{
		qc::VR_PDG_Hold (pl);
		return;
	}
	if (E (pl)->health <= 0.0f)
	{
		return;
	}
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float t0 = qc::VR_Hand_Free (pl, h, qk::VR_HANDFREE_LOCKED);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing (pl, h);
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_PDG_Try (pl, h);
		}
		if (t0 && F (OFS_RETURN))
		{
			return;
		}
		h = h + 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
