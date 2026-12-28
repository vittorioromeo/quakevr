// vr_embed_1108b_test.cpp -- the game code of QuakeC's vr_embed_1108b_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_embed.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_embed_1108b_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_E9_Begin = 4233;
constexpr int VR_E9_Next = 4234;
constexpr int VR_E9_Step = 4235;
constexpr int VR_EP_Begin = 4236;
constexpr int VR_EP_Next = 4237;
constexpr int VR_EP_Crate = 4238;
constexpr int VR_EP_Step = 4239;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embed_1108b_test.qc:37
void VR_E9_Begin ()
{
	QCPP_FN (VR_E9_Begin);
	qc::VR_Test_BeginFlags (QS ("embed1108b"), qk::VR_TEST_LOUD);
	F (OFS_PARM0) = G->cvarh_vr_snap_turn;
	QCPP_BUILTIN (302244, 1, 241); // cvar_hget
	G->vr_e9_snap = F (OFS_RETURN);
	F (OFS_PARM0) = G->cvarh_vr_flatplay;
	QCPP_BUILTIN (302247, 1, 241); // cvar_hget
	G->vr_e9_flat = F (OFS_RETURN) != 0.0f;
	G->vr_e9_face = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->angles;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
	bi::cvar_set (QS ("vr_embed_probe"), QS ("on"));
	G->vr_et_on = 29.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_embed_1108b_test.qc:51
void VR_E9_Next (Ent self)
{
	QCPP_FN (VR_E9_Next);
	bi::localcmd (QS ("vr_mock_stick main 0 0\nvr_mock_stick off 0 0\n"));
	if (G->vr_e9_flat != 0.0f)
	{
		bi::localcmd (QS ("-right\n-forward\n-speed\n"));
	}
	bi::cvar_set (QS ("vr_carry_local"), QS ("1"));
	bi::cvar_set (QS ("vr_snap_turn"), Str (QI (bi::ftos (G->vr_e9_snap).bits ())));
	qc::VR_EH_NextCase (self);
}

// vr_embed_1108b_test.qc:63
void VR_E9_Step ()
{
	QCPP_FN (VR_E9_Step);
	float t10 = F (85074); // (read before written on a path: the VM's slot)
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	if (G->vr_et_case > 4.0f)
	{
		bi::cvar_set (QS ("vr_embed_probe"), QS (""));
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (G->vr_et_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (G->vr_e9_flat != 0.0f)
		{
			Ent (p).set (&qfields::angles, G->vr_e9_face);
			Ent (p).set (&qfields::fixangle, 1.0f);
		}
		bi::localcmd (QS ("+grabmain\n"));
		qc::VR_ET_To (1.0f);
		return;
	}
	// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand) && t > 0.1)
	float t0 = G->vr_et_s == 1.0f;
	if (QI (t0))
	{
		float t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
		t10 = t4 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	}
	if ((t0 && t10) && (t > 0.100000001f))
	{
		qc::VR_EH_Give (game::self (), WID_SWORD, 0.0f);
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && (t > 0.300000012f))
	{
		QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
		G->vr_e9_g = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN));
		qc::VR_ETS_PutOn (G->vr_e9_g, 0.0f);
		qc::VR_ETS_Blow (Ent (p), G->vr_e9_g, qk::VR_MKIND_STAB, 6.0f);
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
	{
		t0 = E (G->vr_e9_g)->vr_skewer_p.ofs () == p;
		bi::sprintf (QS ("case %g: a gib on the blade in the hand"), G->vr_et_case);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (E (G->vr_e9_g)->vr_skewer_p.ofs () != p)
		{
			qc::VR_E9_Next (game::self ());
			return;
		}
		if (G->vr_et_case == 1.0f)
		{
			if (G->vr_e9_flat != 0.0f)
			{
				bi::localcmd (QS ("+speed\n"));
			}
			else
			{
				bi::cvar_set (QS ("vr_snap_turn"), QS ("45"));
			}
		}
		if (G->vr_et_case == 4.0f)
		{
			bi::cvar_set (QS ("vr_carry_local"), QS ("0"));
		}
		float turn = G->vr_et_case != 2.0f;
		float walk = G->vr_et_case >= 2.0f;
		if (G->vr_e9_flat != 0.0f)
		{
			bi::localcmd (bi::strcat (Str (turn != 0.0f ? QS ("+right\n").id () : QS ("").id ()),
			                          Str (walk != 0.0f ? QS ("+forward\n").id () : QS ("").id ())));
		}
		else
		{
			bi::localcmd (bi::sprintf (QS ("vr_mock_stick main %g 0\nvr_mock_stick off 0 %g\n"), turn, walk));
		}
		bi::cvar_set (QS ("vr_embed_probe_skew"), QS ("-1"));
		bi::cvar_set (QS ("vr_embed_probe_skewn"), QS ("0"));
		bi::cvar_set (QS ("vr_embed_probe_skewj"), QS ("0"));
		G->vr_e9_yaw = E (p)->angles.y;
		G->vr_e9_at = E (p)->origin;
		G->vr_e9_shots = 0.0f;
		qc::VR_ET_To (4.0f);
		return;
	}
	if (G->vr_et_s == 4.0f && E (G->vr_e9_g)->vr_skewer_p.ofs () == p && (t <= qk::VR_E9_HOLD))
	{
		if (!(G->vr_et_case == 3.0f && qbi::cvar_hget (G->cvarh_scratch1) == 29.0f &&
		      (G->vr_e9_shots < qk::VR_E9_SHOTS) && (t >= ((G->vr_e9_shots + 1.0f) * qk::VR_E9_SHOT_EVERY))))
		{
			return;
		}
		bi::localcmd (QS ("screenshot\n"));
		G->vr_e9_shots = G->vr_e9_shots + 1.0f;
		return;
	}
	if (G->vr_et_s == 4.0f && E (G->vr_e9_g)->vr_skewer_p.ofs () == p && (t > qk::VR_E9_HOLD))
	{
		float off = qbi::cvar_hget (G->cvarh_vr_embed_probe_skew);
		float n = qbi::cvar_hget (G->cvarh_vr_embed_probe_skewn);
		float turned = qbi::fabs (bi::anglemod ((E (p)->angles.y - G->vr_e9_yaw) + 180.0f) - 180.0f);
		float moved = qbi::vlen (E (p)->origin - G->vr_e9_at);
		float jit = qbi::cvar_hget (G->cvarh_vr_embed_probe_skewj);
		int what = bi::sprintf (QS ("(%s: turned %.0f deg, moved %.0f units; %g frames; at most %.2f cm off; jitter %.3f cm)"),
		                        G->vr_e9_flat != 0.0f ? QS ("flat").id () : QS ("headset").id (),
		                        turned,
		                        moved,
		                        n,
		                        off,
		                        jit)
		               .id ();
		if (G->vr_et_case == 4.0f)
		{
			t0 = (n > 10.0f) && (off > qk::VR_E9_MOST);
			bi::sprintf (QS ("vr_carry_local 0: the gib lags the drawn blade %s"), what);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			int ternary_77513 = G->vr_et_case == 2.0f ? QI (moved > 32.0f) : QI (turned > 30.0f);
			float did = QF (ternary_77513);
			float most = G->vr_e9_flat != 0.0f ? qk::VR_E9_JITTER
			                                   : (G->vr_et_case == 1.0f ? qk::VR_E9_JITTER_SNAP : qk::VR_E9_JITTER_TURN);
			t0 = (did && (n > 10.0f)) && (off >= 0.0f) && (off <= qk::VR_E9_MOST) && (jit <= most);
			int ternary_77517 = G->vr_et_case == 0.0f
			                        ? QS ("smooth turn").id ()
			                        : (G->vr_et_case == 1.0f
			                               ? QS ("snap turns").id ()
			                               : (G->vr_et_case == 2.0f ? QS ("a move").id () : QS ("a turn and a move").id ()));
			bi::sprintf (QS ("case %g (%s): the drawn gib stays on the drawn blade %s"), G->vr_et_case, ternary_77517, what);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_E9_Next (game::self ());
		return;
	}
	if ((G->vr_et_s == 4.0f) && (E (G->vr_e9_g)->vr_skewer_p.ofs () != p))
	{
		bi::sprintf (QS ("case %g: the gib came off the blade while turning or moving"), G->vr_et_case);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_E9_Next (game::self ());
	}
}

// vr_embed_1108b_test.qc:194
void VR_EP_Begin ()
{
	QCPP_FN (VR_EP_Begin);
	qc::VR_Test_BeginFlags (QS ("embedprops"), qk::VR_TEST_LOUD);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	F (OFS_PARM0) = G->cvarh_vr_embed_props;
	QCPP_BUILTIN (302582, 1, 241); // cvar_hget
	G->vr_ep_props = F (OFS_RETURN);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
	G->vr_et_on = 30.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_embed_1108b_test.qc:206
void VR_EP_Next (Ent self)
{
	QCPP_FN (VR_EP_Next);
	bi::sprintf (QS ("tune vr_embed_props %g\n"), G->vr_ep_props);
	bi::localcmd (Str (QI (F (OFS_RETURN))));
	// (VR_ET_Clean removes it: it is vr_et_m)
	G->vr_ee_target = G->world;
	qc::VR_EH_NextCase (self);
}

// vr_embed_1108b_test.qc:214
Ent VR_EP_Crate (float xKind, float xAhead)
{
	QCPP_FN (VR_EP_Crate);
	float ternary;
	int p = G->self.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	int c = bi::spawn ().ofs ();
	bi::setorigin (Ent (c), E (p)->origin + (G->v_forward * xAhead));
	QSETF (c, fld::angles_y, 302617, E (p)->angles.y);
	if (xKind == 2.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (c).set (&qfields::spawnflags, ternary);
	G->self = Ent (c);
	if (xKind == 3.0f)
	{
		qc::vr_barrel (game::self ());
	}
	else
	{
		qc::vr_crate ();
	}
	G->self = Ent (p);
	return Ent (c);
}

// vr_embed_1108b_test.qc:235
void VR_EP_Step ()
{
	QCPP_FN (VR_EP_Step);
	float t0;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	if (G->vr_et_case > 4.0f)
	{
		bi::cvar_set (QS ("vr_embed_probe"), QS (""));
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	float wid = G->vr_et_case == 3.0f ? WID_AXE : WID_SWORD;
	if (G->vr_et_s < 10.0f)
	{
		if ((G->vr_et_s == 0.0f) && (G->vr_ee_target == G->world))
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->vr_ee_target = qc::VR_EP_Crate (G->vr_et_case == 3.0f ? 3.0f : 1.0f, G->vr_et_case == 3.0f ? 42.0f : 50.0f);
			if (G->vr_et_case == 0.0f)
			{
				// (the hand on the handle against the hand that held the sword: below)
				bi::cvar_set (QS ("vr_embed_probe"), QS ("reset"));
			}
			if (G->vr_et_case == 4.0f)
			{
				bi::localcmd (QS ("tune vr_embed_props 0\n"));
			}
		}
		if (qc::VR_EH_Blow (wid, 6.0f, 0.0f, float (G->vr_et_case == 3.0f), t) != 0.0f)
		{
			qc::VR_ET_To (10.0f);
		}
		return;
	}
	int c = G->vr_et_m.ofs ();
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int what = G->vr_et_case == 3.0f ? QS ("an axe's swing into a barrel").id () : QS ("a sword's stab into a crate").id ();
	if (G->vr_et_s == 10.0f)
	{
		if (G->vr_et_case == 4.0f)
		{
			t0 = w == G->world.ofs ();
			bi::sprintf (QS ("case 4: Crates: Blades Stick off: %s doesn't stay in (blade %g)"),
			             what,
			             float (w != G->world.ofs ()));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EP_Next (game::self ());
			return;
		}
		t0 = ((w != G->world.ofs ()) && (E (w)->vr_stick_kind == qk::AXESTICK_PROP)) && E (w)->vr_stick_ent.ofs () == c;
		bi::sprintf (QS ("case %g: %s stays in, held (kind %g, in %s)"),
		             G->vr_et_case,
		             what,
		             E (w)->vr_stick_kind,
		             E (E (w)->vr_stick_ent)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if ((w == G->world.ofs ()) || (G->vr_et_case == 3.0f))
		{
			qc::VR_EP_Next (game::self ());
			return;
		}
		G->vr_et_w = Ent (w);
		G->vr_ep_at = E (c)->origin;
		// vr_ep_from = VRGetHandPos(cVR_MainHand);
		G->vr_ep_from = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		if (G->vr_et_case == 0.0f)
		{
			// (aside, slowly)
			glm::vec3 v3 = qc::VR_AxeStick_Turn (G->vr_eh_fw, glm::vec3 (0.0f, 0.0f, 1.0f), 90.0f) * 30.0f;
			qc::VR_EH_HandTo (G->vr_ep_from + v3, 0.600000024f);
			qc::VR_ET_To (11.0f);
			return;
		}
		if (G->vr_et_case == 1.0f)
		{
			// (back along it)
			qc::VR_EH_HandTo (G->vr_ep_from - (G->vr_eh_fw * 40.0f), 0.349999994f);
			qc::VR_ET_To (20.0f);
			return;
		}
		qc::T_Damage (Ent (c), Ent (p), Ent (p), 1000.0f);
		qc::VR_ET_To (30.0f);
		return;
	}
	if ((G->vr_et_s == 11.0f) && (t > 1.0f))
	{
		t0 = ((qbi::cvar_hget (G->cvarh_vr_embed_probe_hoff) >= 0.0f) &&
		      (qbi::cvar_hget (G->cvarh_vr_embed_probe_hoff) < 0.200000003f)) &&
		     qbi::cvar_hget (G->cvarh_vr_embed_probe_hturn) < 1.0f;
		// sprintf("in a crate: the hand on the handle is drawn as it held the sword (%.2f cm, %.2f degrees off; under 0.2, 1)", cvar_hget(cvarh_vr_embed_probe_hoff), cvar
		float t1 = qbi::cvar_hget (G->cvarh_vr_embed_probe_hoff);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_probe_hturn);
		bi::sprintf (QS ("in a crate: the hand on the handle is drawn as it held the sword (%.2f cm, %.2f degrees off; under 0.2, 1)"),
		             t1,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	if ((G->vr_et_s == 11.0f) && (t > 1.0f))
	{
		glm::vec3 across = qc::VR_AxeStick_Turn (G->vr_eh_fw, glm::vec3 (0.0f, 0.0f, 1.0f), 90.0f);
		float moved = qdot (E (c)->origin - G->vr_ep_at, across);
		// VR_Test_Check(w == vr_et_w && moved > 8, sprintf("the hand moved 30 units aside: the crate dragged %.1f units (held %g, pull %.0f N)", moved, w == vr_et_w, vr_e
		t0 = (w == G->vr_et_w.ofs ()) && (moved > 8.0f);
		bi::sprintf (QS ("the hand moved 30 units aside: the crate dragged %.1f units (held %g, pull %.0f N)"),
		             moved,
		             float (w == G->vr_et_w.ofs ()),
		             E (G->vr_et_w)->vr_hold_proppull);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_ep_at = E (c)->origin;
		// vr_ep_from = VRGetHandPos(cVR_MainHand);
		G->vr_ep_from = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		qc::VR_EH_HandTo (G->vr_ep_from + glm::vec3 (0.0f, 0.0f, 30.0f), 0.600000024f);
		qc::VR_ET_To (12.0f);
		return;
	}
	if ((G->vr_et_s == 12.0f) && (t > 1.0f))
	{
		float rose = E (c)->origin.z - G->vr_ep_at.z;
		// VR_Test_Check(rose < 6, sprintf("the hand moved 30 units up: one hand can't lift it (it rose %.1f units; %.0f kg; held %g, pull %.0f N)", rose, propvalue(c, "ma
		t0 = rose < 6.0f;
		bi::propvalue (Ent (c), QS ("mass"));
		bi::sprintf (QS ("the hand moved 30 units up: one hand can't lift it (it rose %.1f units; %.0f kg; held %g, pull %.0f N)"),
		             rose,
		             F (OFS_RETURN),
		             float (w == G->vr_et_w.ofs ()),
		             E (G->vr_et_w)->vr_hold_proppull);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (QS ("-grabmain\n"));
		qc::VR_ET_To (13.0f);
		return;
	}
	if ((G->vr_et_s == 13.0f) && (t > 0.400000006f))
	{
		I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
		t0 = ((I (OFS_RETURN) == G->world.ofs ()) && (E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_PROP) &&
		      (E (G->vr_et_w)->vr_stick_ent.ofs () == c)) &&
		     !qc::VR_Embed_Held (G->vr_et_w);
		bi::sprintf (QS ("let go of: it stays in the crate (kind %g)"), E (G->vr_et_w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_ep_off = E (G->vr_et_w)->origin - E (c)->origin;
		G->vr_ep_at = E (c)->origin;
		bi::physicspush (Ent (c), (E (c)->absmin + E (c)->absmax) * 0.5f, G->vr_eh_fw * 250.0f);
		qc::VR_ET_To (14.0f);
		return;
	}
	if ((G->vr_et_s == 14.0f) && (t > 0.600000024f))
	{
		float went = qbi::vlen (E (c)->origin - G->vr_ep_at);
		float off = qbi::vlen ((E (G->vr_et_w)->origin - E (c)->origin) - G->vr_ep_off);
		t0 = (went > 4.0f) && (E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_PROP) && (off < 12.0f);
		bi::sprintf (QS ("the crate pushed away %.1f units: the blade rides it (%.1f units off its place, turned with it)"),
		             went,
		             off);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_EP_Next (game::self ());
		return;
	}
	if ((G->vr_et_s == 20.0f) && ((w == G->world.ofs ()) || (t > 1.20000005f)))
	{
		// VR_Test_Check(w == world && VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && vlen(c.origin - vr_ep_at) < 16,
		t0 = ((w == G->world.ofs ()) && ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_SWORD)) &&
		     qbi::vlen (E (c)->origin - G->vr_ep_at) < 16.0f;
		// sprintf("pulled back along the blade: out, in the hand (weapon %g; the crate moved %.1f units)", VRGetEntWeapon(p, cVR_MainHand), vlen(c.origin - vr_ep_at)));
		float t6 = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		F (OFS_RETURN) = qbi::vlen (E (c)->origin - G->vr_ep_at);
		bi::sprintf (QS ("pulled back along the blade: out, in the hand (weapon %g; the crate moved %.1f units)"),
		             t6,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_EP_Next (game::self ());
		return;
	}
	if ((G->vr_et_s == 30.0f) && (t > 0.200000003f))
	{
		// VR_Test_Check(!VR_Crate_Is(c) && w == world && VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD,
		t0 = !qc::VR_Crate_Is (Ent (c)) && (w == G->world.ofs ()) &&
		     ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_SWORD);
		// sprintf("the crate broken: the blade back in the hand (a crate %g, weapon %g)", VR_Crate_Is(c), VRGetEntWeapon(p, cVR_MainHand)));
		float t9 = qc::VR_Crate_Is (Ent (c));
		bi::sprintf (QS ("the crate broken: the blade back in the hand (a crate %g, weapon %g)"),
		             t9,
		             E (p)->weapon + (E (p)->weapon2 * 0.0f));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// (gone)
		G->vr_et_m = G->world;
		qc::VR_EP_Next (game::self ());
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
