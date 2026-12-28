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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm carry_g_hp_g_at_v {71088}; // " carry %g hp %g at %v\n"
constexpr game::StrImm corpse_gibbed_corpse_g {71079}; // "corpse gibbed (corpse %g)"
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gibbed_alive {71077}; // "gibbed alive"
constexpr game::StrImm gibprops_gib_s_s_flags_g {71073}; // "gibprops:   gib %s %s flags %g solid %g\n"
constexpr game::StrImm gibprops_gibs_g_grabbable_g_destroyable {
    71076}; // "gibprops: gibs %g grabbable %g destroyable %g; AD's left ..."
constexpr game::StrImm gibprops_heads_g_head_s_grabbable {71075}; // "gibprops: heads %g head %s grabbable %g destroyable %g;\n"
constexpr game::StrImm gibprops_no_head_nl {71081}; // "gibprops: no head\n"
constexpr game::StrImm gibprops_no_s_monster_nl {71072}; // "gibprops: no %s monster\n"
constexpr game::StrImm gibprops_s_head_s_carried_g {71083}; // "gibprops: %s head %s: carried %g in hand %g held body %g ..."
constexpr game::StrImm gibprops_s_head_s_gib_g {71087}; // "gibprops: %s head %s gib %g rigid %g solid %g"
constexpr game::StrImm gibprops_s_head_s_rigid_g {71082}; // "gibprops: %s head %s: rigid %g box3d %g taken %g\n"
constexpr game::StrImm gibprops_s_head_shot_armed_g {71086}; // "gibprops: %s head shot: armed %g burst %g small gibs %g\n"
constexpr game::StrImm gibprops_s_killed_whole_health_g {71078}; // "gibprops: %s killed whole: health %g corpse %g drawn %g\n"
constexpr game::StrImm gibprops_s_s_nl {71074}; // "gibprops: %s %s\n"
constexpr game::StrImm gibprops_since_gibs_g_grabbable_g {71080}; // "gibprops: since: gibs %g grabbable %g destroyable %g; AD'..."
constexpr game::StrImm gripped {71084}; // "gripped"
constexpr game::StrImm hand_0f_from_it_nl {71085}; // " (hand %.0f from it)\n"
constexpr game::StrImm item_gib {67576}; // "item_gib"
constexpr game::StrImm let_go {53514}; // "let go"
constexpr game::StrImm live {57501}; // "live"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_gibprops_test {52347}; // "vr_gibprops_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_gibprops_test.qc:23
Ent VR_GPT_Nearest (float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GPT_Nearest);
	int ternary, ternary_77505;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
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
			ternary_77505 = qstr::live.id ();
		}
		else
		{
			ternary_77505 = qstr::dead.id ();
		}
		bi::bprint (bi::sprintf (qstr::gibprops_no_s_monster_nl, ternary_77505));
	}
	return Ent (best);
}

// vr_gibprops_test.qc:48
void VR_GPT_Count (game::Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GPT_Count);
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
					bi::bprint (bi::sprintf (qstr::gibprops_gib_s_s_flags_g,
					                         E (e)->classname.bits (),
					                         E (e)->model.bits (),
					                         E (e)->flags,
					                         E (e)->solid));
				}
			}
		}
		else
		{
			if (QCPP_SEQ (E (e)->classname, qstr::item_gib) && !E (e)->vr_gib && QCPP_SNE (E (e)->model, qstr::empty) &&
			    (E (e)->ad_pain_finished > (G->time + 9.0f)))
			{
				// (AD's own, just thrown: not ours)
				adLeft = adLeft + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	int h = G->vr_gpt_head.ofs ();
	bi::bprint (bi::sprintf (qstr::gibprops_s_s_nl, G->vr_gpt_class, xHow));
	int ternary = h != G->world.ofs () ? E (h)->model.id () : qstr::dash.id ();
	t0 = h != G->world.ofs () && (float)((int)E (h)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f;
	t1 = h != G->world.ofs ();
	if (QI (t1))
	{
		t2 = E (h)->th_die == game::Fn (fnum::VR_Gib_Die);
	}
	bi::bprint (bi::sprintf (qstr::gibprops_heads_g_head_s_grabbable, heads, ternary, t0, float (t1 && t2)));
	bi::bprint (bi::sprintf (qstr::gibprops_gibs_g_grabbable_g_destroyable, gibs, grab, destroy, adLeft));
}

// vr_gibprops_test.qc:90
void VR_GibProps_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GibProps_TestFrame);
	float t0, t1;
	int m;
	float request = qbi::cvar_hget (G->cvarh_vr_gibprops_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_gibprops_test, qstr::n0);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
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
			qc::VR_GPT_Count (qstr::gibbed_alive);
			return;
		}
		bi::bprint (bi::sprintf (qstr::gibprops_s_killed_whole_health_g,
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
		qc::VR_GPT_Count (game::Str (QI (bi::sprintf (qstr::corpse_gibbed_corpse_g, E (m)->vr_corpse).bits ())));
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
			t0 = QCPP_SEQ (E (e8)->classname, qstr::item_gib) && !E (e8)->vr_gib;
			if (QI (t0))
			{
				t1 = QCPP_SNE (E (e8)->model, qstr::empty);
			}
			ad = ad + (t0 && t1);
			e8 = bi::nextent (Ent (e8)).ofs ();
		}
		bi::bprint (bi::sprintf (qstr::gibprops_since_gibs_g_grabbable_g, n, g_, d, ad));
		return;
	}
	if ((h == G->world.ofs ()) || !E (h)->modelindex || ((request == 4.0f) && (!E (h)->vr_gib || !(E (h)->handtouch))))
	{
		bi::bprint (qstr::gibprops_no_head_nl);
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
		bi::bprint (bi::sprintf (qstr::gibprops_s_head_s_rigid_g,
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
		int ternary_77515 = request == 5.0f ? qstr::gripped.id () : qstr::let_go.id ();
		t0 = E (h)->carry_player.ofs () == p;
		t1 = qc::VR_Carry_Held (Ent (p), qk::cVR_MainHand).ofs () == h;
		float t2 = held != -1.0f;
		bi::physicsdamp (Ent (h), glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f, 1.0f, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::bprint (
		    bi::sprintf (qstr::gibprops_s_head_s_carried_g, G->vr_gpt_class, ternary_77515, t0, t1, t2, F (OFS_RETURN)));
		// bprint(sprintf(" (hand %.0f from it)\n", vlen(VRGetEntHandPos(p, cVR_MainHand) - (h.absmin + h.absmax) * 0.5)));
		glm::vec3 v4 = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
		bi::bprint (bi::sprintf (qstr::hand_0f_from_it_nl, qbi::vlen (v4 - ((E (h)->absmin + E (h)->absmax) * 0.5f))));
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
		bi::bprint (bi::sprintf (qstr::gibprops_s_head_shot_armed_g, G->vr_gpt_class, armed, float (t0 && t1), made));
		return;
	}
	if (request == 9.0f)
	{
		bi::bprint (bi::sprintf (qstr::gibprops_s_head_s_gib_g,
		                         G->vr_gpt_class,
		                         E (h)->model.bits (),
		                         E (h)->vr_gib,
		                         E (h)->vr_rigid,
		                         E (h)->solid));
		bi::bprint (
		    bi::sprintf (qstr::carry_g_hp_g_at_v, float (E (h)->carry_player != G->world), E (h)->vr_gib_hp, E (h)->origin));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
