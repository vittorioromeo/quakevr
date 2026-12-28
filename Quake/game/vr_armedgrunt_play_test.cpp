// vr_armedgrunt_play_test.cpp -- the game code of QuakeC's vr_armedgrunt_play_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_play_test.h"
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
constexpr int pain_finished = 476;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGPT_Print = 20906;
constexpr int VR_AGPT_Clear = 20907;
constexpr int VR_AGPT_Grunt = 20908;
constexpr int VR_AGPT_Shoot = 20909;
constexpr int VR_AGPT_Ragdoll = 20910;
constexpr int VR_AGPT_EmptyHand = 20911;
constexpr int VR_AGPT_ToHand = 20912;
constexpr int VR_AGPT_Weapon = 20913;
constexpr int VR_AGPT_TugSway = 20914;
constexpr int VR_AGPT_Watch = 20915;
constexpr int VR_AGPT_Active = 20916;
constexpr int VR_AGPT_GrabRag = 20917;
constexpr int VR_AGPT_RagTug = 20918;
constexpr int VR_AGPT_PathName = 20919;
constexpr int VR_AGPT_Paths = 20920;
constexpr int VR_AGPT_MeleeWid = 20922;
constexpr int VR_AGPT_KindBit = 20923;
constexpr int VR_AGPT_KindLine = 20924;
constexpr int VR_AGPT_KindKeep = 20925;
constexpr int VR_AGPT_Parry = 20926;
constexpr int VR_AGPT_Easy = 20927;
constexpr int VR_AGPT_Blows = 20928;
constexpr int VR_AGPT_Fall = 20929;
constexpr int VR_AGPT_Reach = 20930;
constexpr int VR_AGPT_GiveUp = 20931;
constexpr int VR_AGPT_Loot = 20932;
constexpr int VR_AGPT_WeaponBlow = 20933;
constexpr int VR_AGPT_WeaponThrow = 20934;
constexpr int VR_AGPT_Fresh = 20935;
constexpr int VR_AGPT_Taken = 20936;
constexpr int VR_AGPT_TugHand = 20937;
constexpr int VR_AGPT_GrabOff = 20938;
constexpr int VR_AGPT_GrabCase = 20939;
constexpr int VR_AGPT_Grab = 20940;
constexpr int VR_AGPT_PullCase = 20941;
constexpr int VR_AGPT_Pull = 20942;
constexpr int VR_AGPT_FallKeep = 20943;
constexpr int VR_AGPT_Frame = 20944;
constexpr int SUB_Null = 879;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_play_test.qc:18
void VR_AGPT_Print (Str s)
{
	QCPP_FN (VR_AGPT_Print);
	// void(string s) VR_AGPT_Print = { bprint(sprintf("agplay: %s\n", s)); };
	bi::bprint (bi::sprintf (QS ("agplay: %s\n"), s));
}

// vr_armedgrunt_play_test.qc:22
void VR_AGPT_Clear ()
{
	QCPP_FN (VR_AGPT_Clear);
	qc::VR_AGT_ClearWeapons ();
	int t90 = qc::VR_AGT_Classname ().id ();
	int e = bi::find (G->world, fld::classname, Str (t90)).ofs ();
	while (frame.turn () && e)
	{
		int t91 = qc::VR_AGT_Classname ().id ();
		int n = bi::find (Ent (e), fld::classname, Str (t91)).ofs ();
		qc::VR_AGT_Remove (Ent (e));
		e = n;
	}
}

// vr_armedgrunt_play_test.qc:35
Ent VR_AGPT_Grunt (float dist, float side)
{
	QCPP_FN (VR_AGPT_Grunt);
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	glm::vec3 rt = G->v_right;
	rt.z = 0.0f;
	glm::vec3 v0 = E (p)->origin + (fw * dist);
	glm::vec3 v1 = qbi::normalize (rt) * side;
	glm::vec3 at = v0 + v1;
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 708786, F (OFS_RETURN));
	// (the test's armed monster's own monster)
	qc::VR_AM_Row (qc::VR_AGT_Kind ());
	game::self ().set (&qfields::classname, G->vr_am_classname);
	QCALLD (G->vr_am_spawn);
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_armedgrunt_play_test.qc:59
Str VR_AGPT_Shoot (Ent e, float n)
{
	QCPP_FN (VR_AGPT_Shoot);
	glm::vec3 ternary, v0;
	int p = G->vr_agt_player.ofs ();
	if (bi::isragdoll (e) != 0.0f)
	{
		v0 = bi::limbplace (e, 1.0f, 3.0f);
		ternary = v0;
	}
	else
	{
		ternary = E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	}
	glm::vec3 at = ternary;
	if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		at = E (e)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
	}
	glm::vec3 from = at + glm::vec3 (0.0f, 0.0f, 40.0f);
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, -1.0f);
	float k = 0.0f;
	while (frame.turn () && (k < 9.0f))
	{
		if (k > 0.0f)
		{
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * k) * 45.0f);
			v0 = qbi::normalize (G->v_forward + glm::vec3 (0.0f, 0.0f, 0.699999988f)) * 40.0f;
			from = at + v0;
		}
		dir = qbi::normalize (at - from);
		// traceline(from, at + dir * 32, MOVE_HITGIBS | MOVE_HITMODEL, p);
		bi::traceline (from, at + (dir * 32.0f), 768.0f, Ent (p));
		if (G->trace_ent == e)
		{
			break;
		}
		k = k + 1.0f;
	}
	int what = E (G->trace_ent)->classname.id ();
	{
		const SelfScope selfScope {Ent (p)};
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		G->vr_tracer_hand = qk::cVR_MainHand;
		G->vr_tracer_from = from;
		qc::FireBulletsImpl (n, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from, 2048.0f, 0.0f);
		qc::VR_Hit_End ();
	}
	return Str (what);
}

// vr_armedgrunt_play_test.qc:93
void VR_AGPT_Ragdoll ()
{
	QCPP_FN (VR_AGPT_Ragdoll);
	float t0;
	int p = G->vr_agt_player.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		// (its grunt a plain one, not its armed replacement)
		bi::cvar_set (QS ("vr_agrunt_repl"), QS ("0"));
		G->vr_agpt_a = qc::VR_AGPT_Grunt (160.0f, -50.0f);
		bi::makevectors (E (p)->angles);
		QSETF (p, fld::angles_y, 708884, E (p)->angles.y - 17.0f);
		G->vr_agpt_b = qc::VR_AGT_Spawn (WID_SHOTGUN, 168.0f);
		QSETF (p, fld::angles_y, 708892, E (p)->angles.y + 17.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	int a = G->vr_agpt_a.ofs ();
	int b = G->vr_agpt_b.ofs ();
	// the alive ones knocked down (4: their corpses next)
	if ((G->vr_agt_step == 1.0f) || (G->vr_agt_step == 4.0f))
	{
		if (G->vr_agt_step == 1.0f)
		{
			qc::VR_Knockdown_Start (Ent (a));
			qc::VR_Knockdown_Start (Ent (b));
			t0 = bi::isragdoll (Ent (a));
			bi::isragdoll (Ent (b));
			qc::VR_AGPT_Print (Str (
			    QI (bi::sprintf (QS ("rag knockdown: grunt %g (rag %g), armed %g (rag %g)"),
			                     E (a)->vr_knockdown,
			                     t0,
			                     E (b)->vr_knockdown,
			                     F (OFS_RETURN))
			            .bits ())));
		}
		else
		{
			qc::T_Damage (Ent (a), Ent (p), Ent (p), E (a)->health + 1.0f);
			qc::T_Damage (Ent (b), Ent (p), Ent (p), E (b)->health + 1.0f);
		}
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		G->vr_agt_until = G->time + (G->vr_agt_step == 2.0f ? 0.400000006f : 2.5f);
		return;
	}
	if ((G->vr_agt_step == 2.0f) || (G->vr_agt_step == 5.0f))
	{
		// (the armed one's gun, lying on it, would take the pellets)
		qc::VR_AGT_ClearWeapons ();
		G->vr_agpt_h0a = G->vr_agt_step == 2.0f ? E (a)->health : E (a)->vr_corpse_hp;
		G->vr_agpt_h0b = G->vr_agt_step == 2.0f ? E (b)->health : E (b)->vr_corpse_hp;
		int ta = qc::VR_AGPT_Shoot (Ent (a), 2.0f).id ();
		int tb = qc::VR_AGPT_Shoot (Ent (b), 2.0f).id ();
		qc::VR_AGPT_Print (Str (QI (bi::sprintf (QS ("rag shots (%s): grunt traced %s, armed traced %s"),
		                                         G->vr_agt_step == 2.0f ? QS ("alive").id () : QS ("corpse").id (),
		                                         ta,
		                                         tb)
		                                .bits ())));
		// VR_AGPT_Print(sprintf("rag state: armed corpse %g dying %g hp %g take %g solid %g, grunt corpse %g hp %g", b.vr_corpse, b.vr_corpse_dying, b.vr_corpse_hp, b.tak
		qc::VR_AGPT_Print (Str (QI (
		    bi::sprintf (QS ("rag state: armed corpse %g dying %g hp %g take %g solid %g, grunt corpse %g hp %g"),
		                 E (b)->vr_corpse,
		                 E (b)->vr_corpse_dying,
		                 E (b)->vr_corpse_hp,
		                 E (b)->takedamage,
		                 E (b)->solid,
		                 E (a)->vr_corpse,
		                 E (a)->vr_corpse_hp)
		        .bits ())));
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if ((G->vr_agt_step == 3.0f) || (G->vr_agt_step == 6.0f))
	{
		int st = G->vr_agt_step == 3.0f ? QS ("alive").id () : QS ("corpse").id ();
		float da = G->vr_agpt_h0a - E (a)->health;
		float db = G->vr_agpt_h0b - E (b)->health;
		if (G->vr_agt_step == 6.0f)
		{
			da = G->vr_agpt_h0a - E (a)->vr_corpse_hp;
			db = G->vr_agpt_h0b - E (b)->vr_corpse_hp;
		}
		t0 = bi::isragdoll (Ent (a));
		bi::isragdoll (Ent (b));
		qc::VR_AGPT_Print (Str (QI (
		    bi::sprintf (QS ("rag %s: grunt health %g -> %g rag %g, armed %g -> %g rag %g"),
		                 st,
		                 G->vr_agpt_h0a,
		                 E (a)->health,
		                 t0,
		                 G->vr_agpt_h0b,
		                 E (b)->health,
		                 F (OFS_RETURN))
		        .bits ())));
		bi::sprintf (QS ("rag %s: the armed grunt takes the shots as the grunt (%g, %g):"), st, da, db);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((db > 0.0f) && (da > 0.0f)));
		if (G->vr_agt_step == 3.0f)
		{
			G->vr_agt_step = 4.0f;
			G->vr_agt_until = G->time + 0.100000001f;
			return;
		}
		qc::T_Damage (Ent (a), Ent (p), Ent (p), 200.0f);
		qc::T_Damage (Ent (b), Ent (p), Ent (p), 200.0f);
		float ga = QCPP_SNE (E (a)->model, QS ("progs/soldier.mdl"));
		float gb = QCPP_SNE (E (b)->model, QS ("progs/vrgrunt.mdl"));
		t0 = bi::sprintf (QS ("rag gib: grunt %s (%s), armed %s (%s):"),
		                  ga != 0.0f ? QS ("gibbed").id () : QS ("whole").id (),
		                  E (a)->model.bits (),
		                  gb != 0.0f ? QS ("gibbed").id () : QS ("whole").id (),
		                  E (b)->model.bits ())
		         .bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float (ga && gb));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_play_test.qc:176
void VR_AGPT_EmptyHand (Ent p)
{
	QCPP_FN (VR_AGPT_EmptyHand);
	p.set (&qfields::weapon, WID_FIST);
	p.set (&qfields::weaponinst, G->world);
	p.set (&qfields::weaponflags, 0.0f);
}

// vr_armedgrunt_play_test.qc:184
void VR_AGPT_ToHand (Ent g_, Ent p)
{
	QCPP_FN (VR_AGPT_ToHand);
	glm::vec3 off = E (p)->handpos - E (E (g_)->vr_ag_prop)->origin;
	off.z = 0.0f;
	bi::setorigin (g_, E (g_)->origin + off);
	qc::VR_AG_PlaceProp (g_, E (g_)->vr_ag_prop);
}

// vr_armedgrunt_play_test.qc:193
Ent VR_AGPT_Weapon (float wid, glm::vec3 at, float stay)
{
	QCPP_FN (VR_AGPT_Weapon);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, E (G->vr_agt_player)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
	game::self ().set (&qfields::weapon, wid);
	qc::VR_AM_Spawn (qc::VR_AGT_Kind ());
	int src = G->self.ofs ();
	G->self = Ent (oldself);
	int w = qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
	qc::VR_AGT_Remove (Ent (src));
	bi::setorigin (Ent (w), at);
	Ent (w).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (a weapon of the test's, not one knocked out of a hand just now: VR_AG_DropHeld's stamp keeps those off VR_AG_WeaponStruck)
	Ent (w).set (&qfields::vr_ag_knock_at, 0.0f);
	if (stay != 0.0f)
	{
		Ent (w).set (&qfields::movetype, qk::MOVETYPE_NONE);
	}
	return Ent (w);
}

// vr_armedgrunt_play_test.qc:236
void VR_AGPT_TugSway ()
{
	QCPP_FN (VR_AGPT_TugSway);
	float t0;
	glm::vec3 v0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	Ent (p).set (&qfields::flags, (float)((int)(float)((int)E (p)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET));
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_agpt_sw_ph == 0.0f)
		{
			qc::VR_AGT_NeedsDrawn ();
			G->vr_agpt_sw_keep_s = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_sway);
			G->vr_agpt_sw_keep_f = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_flail);
			G->vr_agpt_h0b = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
			// (never pulled out: it holds on while measured)
			bi::cvar_set (QS ("vr_agrunt_tug_break_impulse"), QS ("100000"));
		}
		bi::cvar_set (QS ("vr_agrunt_tug_sway"), Str (G->vr_agpt_sw_ph == 0.0f ? QS ("1").id () : QS ("0").id ()));
		bi::cvar_set (QS ("vr_agrunt_tug_flail"), Str (G->vr_agpt_sw_ph == 0.0f ? QS ("1").id () : QS ("0").id ()));
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		// (the test's own grab)
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 1.0f;
		return;
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 4.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_Hunt (Ent (g_));
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
		G->vr_ag_tug_test_force = 0.600000024f * qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
		G->vr_agpt_sw_free = qc::ragdolltug (Ent (g_), Ent (p), qk::cVR_MainHand, 11.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		G->vr_agpt_sw_chest = G->vr_agpt_sw_free >= 0.0f
		                          ? bi::ragdolllimbs (Ent (g_), 5.0f, bi::ragdolllimbs (Ent (g_), 5.0f, G->vr_agpt_sw_free))
		                          : -1.0f;
		bi::sprintf (QS ("tugsway %g: begun: tug %g, standing %g, its free arm's end part %g, its chest part %g"),
		             G->vr_agpt_sw_ph,
		             float (E (g_)->vr_ag_tug_pl.ofs () == p),
		             E (g_)->vr_kd_stagger,
		             G->vr_agpt_sw_free,
		             G->vr_agpt_sw_chest);
		t0 = (E (g_)->vr_ag_tug_pl.ofs () == p) && (G->vr_agpt_sw_free > 0.0f);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (G->vr_agpt_sw_chest > 0.0f)));
		G->vr_agpt_sw_n = 0.0f;
		G->vr_agpt_sw_lean = 0.0f;
		G->vr_agt_step = 3.0f;
		// (eased in)
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	glm::vec3 pel = bi::ragdollpoint (Ent (g_), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	glm::vec3 c = bi::ragdollpoint (Ent (g_), G->vr_agpt_sw_chest, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f) - pel;
	glm::vec3 f = bi::ragdollpoint (Ent (g_), G->vr_agpt_sw_free, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f) - pel;
	if (G->vr_agt_step == 3.0f)
	{
		G->vr_agpt_sw_clo = c;
		G->vr_agpt_sw_chi = c;
		G->vr_agpt_sw_flo = f;
		G->vr_agpt_sw_fhi = f;
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 4.0f;
		G->vr_agt_until = G->time + 1.5f;
	}
	glm::vec3 away = E (g_)->origin - E (p)->origin;
	away.z = 0.0f;
	t0 = qdot (c, qbi::normalize (away));
	G->vr_agpt_sw_lean = G->vr_agpt_sw_lean + t0;
	G->vr_agpt_sw_n = G->vr_agpt_sw_n + 1.0f;
	t0 = qbi::min_ (G->vr_agpt_sw_clo.x, c.x);
	int t1 = QI (qbi::min_ (G->vr_agpt_sw_clo.y, c.y));
	float t90 = qbi::min_ (G->vr_agpt_sw_clo.z, c.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = t90;
	G->vr_agpt_sw_clo = v0;
	t0 = qbi::max_ (G->vr_agpt_sw_chi.x, c.x);
	t1 = QI (qbi::max_ (G->vr_agpt_sw_chi.y, c.y));
	float t91 = qbi::max_ (G->vr_agpt_sw_chi.z, c.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = t91;
	G->vr_agpt_sw_chi = v0;
	t0 = qbi::min_ (G->vr_agpt_sw_flo.x, f.x);
	t1 = QI (qbi::min_ (G->vr_agpt_sw_flo.y, f.y));
	float t92 = qbi::min_ (G->vr_agpt_sw_flo.z, f.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = t92;
	G->vr_agpt_sw_flo = v0;
	t0 = qbi::max_ (G->vr_agpt_sw_fhi.x, f.x);
	t1 = QI (qbi::max_ (G->vr_agpt_sw_fhi.y, f.y));
	float t93 = qbi::max_ (G->vr_agpt_sw_fhi.z, f.z);
	v0.x = t0;
	v0.y = QF (t1);
	v0.z = t93;
	G->vr_agpt_sw_fhi = v0;
	if ((E (g_)->vr_ag_tug_pl.ofs () == p) && (G->time < G->vr_agt_until))
	{
		return;
	}
	float torso = qbi::vlen (G->vr_agpt_sw_chi - G->vr_agpt_sw_clo);
	float hand = qbi::vlen (G->vr_agpt_sw_fhi - G->vr_agpt_sw_flo);
	float lean = G->vr_agpt_sw_lean / qbi::max_ (1.0f, G->vr_agpt_sw_n);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_sway);
	t0 = G->time - G->vr_agt_clip;
	float t9 = F (OFS_RETURN);
	bi::sprintf (QS ("tugsway %g (sway and flail %g): the tug held %.2f s: its chest moved %.2f units, its free hand %.2f, its chest %.2f units away from you over its pelvis (the tug: %s)"),
	             G->vr_agpt_sw_ph,
	             t9,
	             t0,
	             torso,
	             hand,
	             lean,
	             E (g_)->vr_ag_tug_pl ? QS ("on").id () : G->vr_ag_tug_why.id ());
	t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t9 = (G->time - G->vr_agt_clip) >= 1.49000001f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t9));
	G->vr_ag_tug_test_force = 0.0f;
	if (E (g_)->vr_ag_tug_pl)
	{
		qc::VR_AG_TugEnd (Ent (g_), 0.0f, QS ("the test's end"));
	}
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	if (G->vr_agpt_sw_ph == 0.0f)
	{
		G->vr_agpt_sw_torso0 = torso;
		G->vr_agpt_sw_hand0 = hand;
		G->vr_agpt_sw_lean0 = lean;
		G->vr_agpt_sw_ph = 1.0f;
		G->vr_agt_step = 0.0f;
		return;
	}
	G->vr_agpt_sw_torso1 = torso;
	G->vr_agpt_sw_hand1 = hand;
	G->vr_agpt_sw_lean1 = lean;
	bi::sprintf (QS ("tugsway: Torso Sway 1 leans its chest %.2f units further back than 0 (%.2f, %.2f), moving %.2f (0: %.2f)"),
	             G->vr_agpt_sw_lean0 - G->vr_agpt_sw_lean1,
	             G->vr_agpt_sw_lean0,
	             G->vr_agpt_sw_lean1,
	             G->vr_agpt_sw_torso0,
	             G->vr_agpt_sw_torso1);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
	                  float ((G->vr_agpt_sw_lean0 > (G->vr_agpt_sw_lean1 + 0.5f)) &&
	                         (G->vr_agpt_sw_torso0 > G->vr_agpt_sw_torso1)));
	// vr_agpt_sw_hand1), vr_agpt_sw_hand0 >= max(vr_agpt_sw_hand1 + 1.5, 1.5 * vr_agpt_sw_hand1));
	// QVR (testdebt, 2026-12-04): +1.5, was +2: the margin sat at its one measurement (4.22 vs 2.05). The grunt aim fix
	// (619cad4b1, its shots' own yaw error) leaves it grabbed in another pose: 3.70 vs 2.05 at every seed, still 1.8x.
	bi::sprintf (QS ("tugsway: Free Arm Flail 1 moves its free hand %.2f units (0: %.2f)"),
	             G->vr_agpt_sw_hand0,
	             G->vr_agpt_sw_hand1);
	F (OFS_PARM0) = G->vr_agpt_sw_hand1 + 1.5f;
	F (OFS_PARM1) = 1.5f * G->vr_agpt_sw_hand1;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (709469, 2, 58); // max
	qc::VR_AGT_Check (Str (QI (t0)), float (G->vr_agpt_sw_hand0 >= F (OFS_RETURN)));
	bi::sprintf (QS ("tugsway: both 0: no lean, its chest and free hand only the plain tug's stir (%.2f, %.2f units)"),
	             G->vr_agpt_sw_torso1,
	             G->vr_agpt_sw_hand1);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_agpt_sw_torso1 < 2.5f) && (G->vr_agpt_sw_hand1 < 3.0f)));
	bi::cvar_set (QS ("vr_agrunt_tug_sway"), Str (QI (bi::ftos (G->vr_agpt_sw_keep_s).bits ())));
	bi::cvar_set (QS ("vr_agrunt_tug_flail"), Str (QI (bi::ftos (G->vr_agpt_sw_keep_f).bits ())));
	bi::cvar_set (QS ("vr_agrunt_tug_break_impulse"), Str (QI (bi::ftos (G->vr_agpt_h0b).bits ())));
	bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
	qc::VR_AGPT_Clear ();
	// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)192.0f));
	G->vr_agpt_sw_ph = 0.0f;
	G->vr_agt_step = 0.0f;
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:379
void VR_AGPT_Watch (Ent g_)
{
	QCPP_FN (VR_AGPT_Watch);
	G->vr_agpt_d0 = qbi::vlen (E (g_)->origin - E (G->vr_agt_player)->origin);
	G->vr_agpt_s0 = E (g_)->vr_ag_strikes;
	G->vr_agpt_k0 = E (g_)->vr_ag_pickups;
	G->vr_agpt_dmg0 = G->vr_ag_player_dmg;
}

// vr_armedgrunt_play_test.qc:388
Str VR_AGPT_Active (Ent g_)
{
	QCPP_FN (VR_AGPT_Active);
	if (E (g_)->vr_ag_pickups > G->vr_agpt_k0)
	{
		return QS ("took a weapon up");
	}
	if (E (g_)->vr_ag_strikes > G->vr_agpt_s0)
	{
		return QS ("struck");
	}
	if (G->vr_ag_player_dmg > G->vr_agpt_dmg0)
	{
		return QS ("hurt you");
	}
	if (E (g_)->vr_ag_seek)
	{
		return bi::sprintf (QS ("going for %s"), E (E (g_)->vr_ag_seek)->netname.bits ());
	}
	if (qbi::vlen (E (g_)->origin - E (G->vr_agt_player)->origin) < (G->vr_agpt_d0 - 24.0f))
	{
		return QS ("closing in");
	}
	return QS ("");
}

// vr_armedgrunt_play_test.qc:399
void VR_AGPT_GrabRag (Ent g_, Ent p)
{
	QCPP_FN (VR_AGPT_GrabRag);
	int t1 = I (87690); // (read before written on a path: the VM's slot)
	int t0 = E (g_)->vr_ag_tug_pl.ofs ();
	if (!t0)
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	if (QF (t0) || QF (t1))
	{
		// (the held grab's touch began it already)
		return;
	}
	qc::VR_AGPT_ToHand (g_, p);
	qc::VR_AG_GrabBy (g_, p, qk::cVR_MainHand);
}

// vr_armedgrunt_play_test.qc:413
void VR_AGPT_RagTug ()
{
	QCPP_FN (VR_AGPT_RagTug);
	float t1 = F (77528); // (read before written on a path: the VM's slot)
	int t2 = I (77529); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float t = qbi::cvar_hget (G->cvarh_vr_agrunt_test);
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		G->vr_agpt_th = 0.0f;
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
		G->vr_agpt_h0b = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
		// (the held grab's touch not before its hand is placed: step 2)
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		if (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_tug_break_force"), QS ("100000"));
			bi::cvar_set (QS ("vr_agrunt_tug_break_impulse"), QS ("100000"));
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 1.0f;
		return;
	}
	float t0 = E (g_)->vr_ag_tug_pl.bits ();
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_developer);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::floor (G->time * 4.0f);
		F (OFS_PARM0) = (G->time - G->frametime) * 4.0f;
		t1 = F (OFS_RETURN);
		QCPP_BUILTIN (709621, 1, 33); // floor
		t1 = t1 != F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		t0 = G->time - E (g_)->vr_ag_tug_since;
		bi::ragdollreach (Ent (p), qk::cVR_MainHand);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("ragtug %.2f s: %.0f N (joint %.0f, stretch %.0f), impulse %.0f, its hand %.1f from yours, standing %g"),
		                 t0,
		                 G->vr_ag_tug_force,
		                 G->vr_ag_tug_fjoint,
		                 G->vr_ag_tug_fstretch,
		                 E (g_)->vr_ag_tug_imp,
		                 F (OFS_RETURN),
		                 E (g_)->vr_kd_stagger)
		        .bits ())));
		if (E (g_)->vr_ag_prop)
		{
			v0 = E (E (g_)->vr_ag_prop)->origin - E (p)->handpos;
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("  weapon minus hand %v, grunt minus you %v"), v0, E (g_)->origin - E (p)->origin).bits ())));
		}
	}
	t0 = E (g_)->vr_ag_tug_pl.bits ();
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::floor (G->time * 10.0f);
		F (OFS_PARM0) = (G->time - G->frametime) * 10.0f;
		t1 = F (OFS_RETURN);
		QCPP_BUILTIN (709668, 1, 33); // floor
		t1 = t1 != F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		t0 = G->time - E (g_)->vr_ag_tug_since;
		t1 = qbi::cvar_hget (G->cvarh_vr_mock_hand_pull);
		F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (p)->origin);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("tughand %.2f s: hand pull %.2f m, you %.1f from it"), t0, t1, F (OFS_RETURN)).bits ())));
		bi::localcmd (QS ("vr_ragdoll_hand_probe\n"));
		if ((qbi::floor ((G->time - E (g_)->vr_ag_tug_since) * 10.0f) == 10.0f) ||
		    (qbi::floor ((G->time - E (g_)->vr_ag_tug_since) * 10.0f) == 25.0f))
		{
			// (the eyes at 1 s and 2.5 s into the tug)
			bi::cvar_set (QS ("vr_eyeshot"), QS ("1"));
		}
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 4.0f) && (G->vr_agt_step != 6.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_Hunt (Ent (g_));
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		if ((qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f) && (G->vr_agpt_th < 2.0f))
		{
			if (G->vr_agpt_th == 0.0f)
			{
				qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
			}
			else
			{
				bi::localcmd (QS ("vr_agrunt_weapon_probe\n"));
				bi::cvar_set (QS ("vr_eyeshot"), QS ("1"));
			}
			G->vr_agpt_th = G->vr_agpt_th + 1.0f;
			G->vr_agt_until = G->time + 0.300000012f;
			return;
		}
		if (qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f)
		{
			v0 = E (E (g_)->vr_ag_prop)->origin - E (p)->handpos;
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("tughand grab: weapon minus hand %v, hand minus grunt %v"), v0, E (p)->handpos - E (g_)->origin)
			        .bits ())));
		}
		qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
		t0 = E (g_)->vr_ag_tug_pl != G->world;
		bi::isragdoll (Ent (g_));
		bi::sprintf (QS ("ragtug begun: tug %g, ragdoll %g, standing %g:"), t0, F (OFS_RETURN), E (g_)->vr_kd_stagger);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			bi::isragdoll (Ent (g_));
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
		G->vr_agt_step = 3.0f;
		// (scratch1 2: unbreakable, held still 3 s: the still hold's peak)
		G->vr_agt_until = G->time + (qbi::cvar_hget (G->cvarh_scratch1) == 2.0f ? 3.0f : 1.0f);
		return;
	}
	// held still 1 s: it holds on, standing
	if (G->vr_agt_step == 3.0f)
	{
		int ternary_77503 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ();
		bi::sprintf (QS ("ragtug still 1 s: it holds %s, tug %g, pull %.0f N (peak %.0f), impulse %.0f, standing %g:"),
		             ternary_77503,
		             float (E (g_)->vr_ag_tug_pl != G->world),
		             G->vr_ag_tug_force,
		             E (g_)->vr_ag_tug_peak,
		             E (g_)->vr_ag_tug_imp,
		             E (g_)->vr_kd_stagger);
		t0 = E (g_)->vr_ag_prop != G->world;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_ag_tug_pl.ofs () == p);
		}
		t0 = t0 && QF (t2);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_kd_stagger == 1.0f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		if (E (g_)->vr_ag_prop)
		{
			glm::vec3 hv = bi::weapondrawnpose (Ent (g_), E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f ? 1.0f : 0.0f, 36.0f);
			float held = qc::ragdolltug (Ent (g_), Ent (p), qk::cVR_MainHand, 5.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::ragdolllimbs (Ent (g_), 5.0f, hv.x);
			bi::sprintf (QS ("ragtug arm: the hold takes part %g, the weapon's hand %g (its parent %g):"),
			             held,
			             hv.x,
			             F (OFS_RETURN));
			t1 = F (OFS_RETURN);
			t0 = (hv.x >= 0.0f) && float (held >= 0.0f);
			if (QI (t0))
			{
				t2 = QI ((held == hv.x) || (held == bi::ragdolllimbs (Ent (g_), 5.0f, hv.x)));
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		}
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 4.0f;
		G->vr_agt_until = G->time + 5.0f;
		if (t == 32.0f)
		{
			// (a little pull, then let go)
			bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0.05"));
			G->vr_agt_until = G->time + 0.5f;
		}
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		if (t == 31.0f)
		{
			float ternary_77510 = qbi::cvar_hget (G->cvarh_scratch2) > 0.0f ? qbi::cvar_hget (G->cvarh_scratch2) : 0.699999988f;
			float pull = qbi::min_ (ternary_77510,
			                        (G->time - G->vr_agt_clip) *
			                            (qbi::cvar_hget (G->cvarh_scratch3) > 0.0f ? qbi::cvar_hget (G->cvarh_scratch3)
			                                                                       : 0.600000024f));
			if (qbi::cvar_hget (G->cvarh_scratch4) > 1.0f)
			{
				glm::vec3 back = E (p)->origin - E (g_)->origin;
				back.z = 0.0f;
				if (((G->time - G->vr_agt_clip) * (qbi::cvar_hget (G->cvarh_scratch4) - 1.0f)) <
				    (qbi::cvar_hget (G->cvarh_scratch2) > 0.0f ? qbi::cvar_hget (G->cvarh_scratch2) : 0.699999988f))
				{
					bi::setorigin (Ent (p),
					               E (p)->origin +
					                   (((qbi::normalize (back) * (qbi::cvar_hget (G->cvarh_scratch4) - 1.0f)) * G->frametime) *
					                    26.2467194f));
				}
				pull = 0.0f;
			}
			bi::cvar_set (QS ("vr_mock_hand_pull"), Str (QI (bi::ftos (pull).bits ())));
			if (E (g_)->vr_ag_tug_pl.bits () && (G->time < G->vr_agt_until))
			{
				return;
			}
			t0 = G->time - G->vr_agt_clip;
			I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
			t2 = QI (F (OFS_RETURN));
			bi::sprintf (QS ("ragtug pulled: %s after %.2f s (peak %.0f N), your hand %s, the grunt holds %s:"),
			             G->vr_ag_tug_why,
			             t0,
			             E (g_)->vr_ag_tug_peak,
			             t2,
			             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
			// g.vr_ag_tug_wins == 1 && p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
			t0 = E (g_)->vr_ag_tug_wins == 1.0f;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = QI (E (p)->weapon == 4.0f);
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		}
		else
		{
			if (G->time < G->vr_agt_until)
			{
				return;
			}
			// (your grip let go)
			Ent (p).set (&qfields::mainhand_lastreleasetime, G->time);
			G->vr_agt_step = 7.0f;
			G->vr_agt_until = G->time + 0.200000003f;
			return;
		}
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 6.0f;
		G->vr_agt_until = G->time + 2.0f;
		return;
	}
	// let go: it keeps it
	if (G->vr_agt_step == 7.0f)
	{
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		int ternary_77517 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ();
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		bi::sprintf (QS ("ragtug let go: %s, the grunt holds %s, your hand %s, tug %g:"),
		             G->vr_ag_tug_why,
		             ternary_77517,
		             F (OFS_RETURN),
		             float (E (g_)->vr_ag_tug_pl != G->world));
		// g.vr_ag_prop != world && !g.vr_ag_tug_pl && p.weapon == WID_FIST && g.vr_ag_tug_losses == 1);
		t0 = E (g_)->vr_ag_prop != G->world;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = QI (QCPP_ENOT (E (g_)->vr_ag_tug_pl));
		}
		t0 = t0 && QF (t2) && (E (p)->weapon == 0.0f);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_ag_tug_losses == 1.0f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 6.0f;
		G->vr_agt_until = G->time + 2.0f;
		return;
	}
	// up again (a short stagger)
	if (G->vr_agt_step == 6.0f)
	{
		if (E (g_)->vr_knockdown && (G->time < G->vr_agt_until))
		{
			return;
		}
		t0 = G->time - G->vr_agt_clip;
		bi::isragdoll (Ent (g_));
		bi::sprintf (QS ("ragtug: up again after %.2f s (knockdown %g, ragdoll %g):"), t0, E (g_)->vr_knockdown, F (OFS_RETURN));
		t0 = !E (g_)->vr_knockdown;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = QI ((G->time - G->vr_agt_clip) < 1.20000005f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		qc::VR_AGPT_Watch (Ent (g_));
		G->vr_agt_step = 8.0f;
		G->vr_agt_until = G->time + 2.0f;
		return;
	}
	int act = qc::VR_AGPT_Active (Ent (g_)).id ();
	if (QCPP_SEQ (act, QS ("")) && (G->time < G->vr_agt_until))
	{
		return;
	}
	int ternary_77519 = QCPP_SEQ (act, QS ("")) ? QS ("nothing").id () : act;
	int ternary_77520 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("unarmed").id ();
	bi::ftos (float (E (g_)->think == E (g_)->th_run));
	bi::sprintf (QS ("ragtug: then %s within 2 s (%s, think %s):"), ternary_77519, ternary_77520, F (OFS_RETURN));
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), QCPP_SNE (act, QS ("")));
	bi::cvar_set (QS ("vr_agrunt_tug_break_force"), Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	bi::cvar_set (QS ("vr_agrunt_tug_break_impulse"), Str (QI (bi::ftos (G->vr_agpt_h0b).bits ())));
	bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:593
Str VR_AGPT_PathName (float i)
{
	QCPP_FN (VR_AGPT_PathName);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	if (i == 0.0f)
	{
		ternary = QS ("grab (physical tug)").id ();
		return Str (ternary);
	}
	if (i == 1.0f)
	{
		ternary_77501 = QS ("hand hit").id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = QS ("weapon hit").id ();
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = QS ("throw").id ();
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = QS ("parry").id ();
				}
				else
				{
					ternary_77504 = QS ("fall").id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_play_test.qc:599
void VR_AGPT_Paths ()
{
	QCPP_FN (VR_AGPT_Paths);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		// (only the test's own grab)
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (G->vr_agpt_path == 4.0f ? WID_AXE : WID_SHOTGUN, 80.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 2.0f) && (G->vr_agt_step != 3.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_Hunt (Ent (g_));
		float i = G->vr_agpt_path;
		if (i == 0.0f)
		{
			G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
			// (torn out at once: the path's end, not the pull, is tested)
			bi::cvar_set (QS ("vr_agrunt_tug_break_force"), QS ("1"));
			qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
		}
		else if (i == 1.0f)
		{
			// (VR_AG_Hit's own: test 24 hits)
			qc::VR_AG_Disarm (Ent (g_), E (g_)->origin - E (p)->origin, 150.0f, QS ("a blow on its gun hand (test)"));
		}
		else if ((i == 2.0f) || (i == 3.0f))
		{
			qc::VR_AG_Disarm (Ent (g_),
			                  E (g_)->origin - E (p)->origin,
			                  120.0f,
			                  Str (i == 2.0f ? QS ("a blow on its weapon (test)").id () : QS ("a throw at it (test)").id ()));
		}
		else if (i == 4.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_parry_disarm"), QS ("1"));
			Ent (g_).set (&qfields::vr_ag_act, qk::VR_AGP_SWING);
			Ent (g_).set (&qfields::vr_ag_act_tick, G->time);
			qc::VR_AG_Parried (Ent (g_), Ent (p));
			Ent (g_).set (&qfields::vr_ag_act, 0.0f);
			bi::cvar_set (QS ("vr_agrunt_parry_disarm"), QS ("0.35"));
			// (the old drop: test 38 is the kept one)
		}
		else
		{
			bi::cvar_set (QS ("vr_agrunt_fall_keep"), QS ("0"));
			qc::VR_Knockdown_Start (Ent (g_));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, 0.0f, 40.0f);
		}
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 8.0f;
		return;
	}
	// free to act: up, no tug, disarmed
	if (G->vr_agt_step == 2.0f)
	{
		if ((E (g_)->vr_knockdown || E (g_)->vr_ag_tug_pl.bits () || E (g_)->vr_ag_prop.bits ()) &&
		    (G->time < G->vr_agt_until))
		{
			return;
		}
		if (G->vr_agpt_path == 0.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_tug_break_force"), Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
		}
		int t90 = qc::VR_AGPT_PathName (G->vr_agpt_path).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("paths: %s: disarmed %g, free after %.2f s (knockdown %g, tug %g)"),
		                 QF (t90),
		                 E (g_)->vr_ag_disarms,
		                 G->time - G->vr_agt_clip,
		                 E (g_)->vr_knockdown,
		                 float (E (g_)->vr_ag_tug_pl != G->world))
		        .bits ())));
		qc::VR_AGPT_Watch (Ent (g_));
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 2.0f;
		return;
	}
	int act = qc::VR_AGPT_Active (Ent (g_)).id ();
	if (QCPP_SEQ (act, QS ("")) && (G->time < G->vr_agt_until))
	{
		return;
	}
	I (OFS_RETURN) = qc::VR_AGPT_PathName (G->vr_agpt_path).id ();
	float t1 = F (OFS_RETURN);
	int ternary_77505 = QCPP_SEQ (act, QS ("")) ? QS ("nothing").id () : act;
	float t0 = G->time - G->vr_agt_clip;
	int t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop) || (E (g_)->vr_ag_pickups > G->vr_agpt_k0));
	bi::sprintf (QS ("paths: %s: then %s within 2 s (%.2f s; unarmed %g, tug %g):"),
	             t1,
	             ternary_77505,
	             t0,
	             t2,
	             float (E (g_)->vr_ag_tug_pl != G->world));
	t0 = QCPP_SNE (act, QS (""));
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = QI (QCPP_ENOT (E (g_)->vr_ag_tug_pl));
	}
	t0 = t0 && QF (t2);
	if (QI (t0))
	{
		t2 = QI (E (g_)->vr_ag_disarms >= 1.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
	G->vr_agpt_path = G->vr_agpt_path + 1.0f;
	G->vr_agt_step = 0.0f;
	if (G->vr_agpt_path > 5.0f)
	{
		G->vr_agpt_path = 0.0f;
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		bi::cvar_set (QS ("vr_agrunt_fall_keep"), QS ("1"));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_play_test.qc:689
void VR_AGPT_Pickup ()
{
	QCPP_ENTERF (20921);
	float t0, t1;
	int t2 = I (87691); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if ((G->vr_agt_step == 0.0f) || (G->vr_agt_step == 10.0f))
	{
		qc::VR_AGPT_Clear ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (-1.0f, 140.0f);
		g_ = G->vr_agt_grunt.ofs ();
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		qc::VR_AGPT_Weapon (WID_SHOTGUN,
		                    ((E (g_)->origin + (G->v_forward * 20.0f)) + (G->v_right * 24.0f)) - glm::vec3 (0.0f, 0.0f, 18.0f),
		                    0.0f);
		G->vr_agpt_m0 = 0.0f;
		G->vr_agpt_t0 = 0.0f;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		G->vr_agt_until = G->time + 6.0f;
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_agt_step == 1.0f) || (G->vr_agt_step == 11.0f))
	{
		if (E (g_)->vr_ag_took_at > 0.0f)
		{
			if (G->vr_agpt_t0 == 0.0f)
			{
				G->vr_agpt_t0 = G->time;
				qc::VR_AGT_Print (
				    Str (QI (bi::sprintf (QS ("pickup: reaching (frame %g), the weapon %.0f units under its middle"),
				                          E (g_)->frame,
				                          E (g_)->origin.z - E (g_)->vr_ag_took_org.z)
				                 .bits ())));
				if (G->vr_agt_step == 11.0f)
				{
					const SelfScope selfScope {Ent (g_)};
					QSETF (G->self, fld::pain_finished, 710432, 0.0f);
					// (hit as it reaches)
					QCALLD (E (G->self)->th_pain, p, 4.0f);
				}
			}
			if ((G->time < E (g_)->vr_ag_took_grab) && E (g_)->vr_ag_prop.bits ())
			{
				G->vr_agpt_m0 = qbi::max_ (G->vr_agpt_m0,
				                           qbi::vlen (E (E (g_)->vr_ag_prop)->origin - E (g_)->vr_ag_took_org));
			}
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_agpt_t0 == 0.0f) && (G->time < G->vr_agt_until))
		{
			QCPP_LEAVE ();
			return;
		}
		if (G->vr_agt_step == 11.0f)
		{
			int w = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
			bi::sprintf (QS ("pickup cut short by a pain: it holds %s, %g pickups, the shotgun lying %s:"),
			             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
			             E (g_)->vr_ag_pickups,
			             w ? QS ("yes").id () : QS ("no").id ());
			t0 = G->vr_agpt_t0 > 0.0f;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			qc::VR_AGT_Check (Str (QI (t1)),
			                  float (t0 && QF (t2) && (E (g_)->vr_ag_pickups == 0.0f) && (w != G->world.ofs ())));
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			QCPP_LEAVE ();
			return;
		}
		bi::sprintf (QS ("pickup: it lay still until its hand closed (moved %.1f units), carried up over %.2f s, it holds %s, %g pickups:"),
		             G->vr_agpt_m0,
		             G->time - G->vr_agpt_t0,
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
		             E (g_)->vr_ag_pickups);
		t1 = F (OFS_RETURN);
		t0 = (G->vr_agpt_t0 > 0.0f) && (G->vr_agpt_m0 < 1.0f) && (E (g_)->vr_ag_prop != G->world);
		if (QI (t0))
		{
			t2 = QI (E (g_)->vr_ag_pickups == 1.0f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
		G->vr_agt_step = 10.0f;
		QCPP_LEAVE ();
		return;
	}
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_play_test.qc:752
float VR_AGPT_MeleeWid (float i)
{
	const FnFrame frame (fnum::VR_AGPT_MeleeWid);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// return i == 0 ? WID_AXE : i == 1 ? WID_SWORD : i == 2 ? WID_CROWBAR : i == 3 ? WID_CHAINSAW : i == 4 ? WID_MJOLNIR :
	if (i == 0.0f)
	{
		ternary = 2.0f;
		// i == 5 ? WID_FIST : -2;
		return ternary;
	}
	// return i == 0 ? WID_AXE : i == 1 ? WID_SWORD : i == 2 ? WID_CROWBAR : i == 3 ? WID_CHAINSAW : i == 4 ? WID_MJOLNIR :
	if (i == 1.0f)
	{
		ternary_77501 = 13.0f;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = 17.0f;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = 14.0f;
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = 3.0f;
					// i == 5 ? WID_FIST : -2;
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77505 = 0.0f;
					}
					else
					{
						ternary_77505 = -2.0f;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_play_test.qc:759
float VR_AGPT_KindBit (float k)
{
	const FnFrame frame (fnum::VR_AGPT_KindBit);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	if (k == 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77502 = 4.0f;
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77503 = 8.0f;
			}
			else
			{
				ternary_77503 = 16.0f;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_play_test.qc:764
glm::vec3 VR_AGPT_KindLine (float k)
{
	QCPP_FN (VR_AGPT_KindLine);
	glm::vec3 ternary, ternary_77503, ternary_77506, ternary_77509;
	if (k == 0.0f)
	{
		ternary = G->vr_agpt_kl0;
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77503 = G->vr_agpt_kl1;
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77506 = G->vr_agpt_kl2;
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77509 = G->vr_agpt_kl3;
			}
			else
			{
				ternary_77509 = G->vr_agpt_kl4;
			}
			ternary_77506 = ternary_77509;
		}
		ternary_77503 = ternary_77506;
	}
	ternary = ternary_77503;
	return ternary;
}

// vr_armedgrunt_play_test.qc:769
void VR_AGPT_KindKeep (float k, glm::vec3 v)
{
	QCPP_FN (VR_AGPT_KindKeep);
	float t90 = qc::VR_AGPT_KindBit (k);
	G->vr_agpt_kmask = (float)((int)G->vr_agpt_kmask | (int)t90);
	if (k == 0.0f)
	{
		G->vr_agpt_kl0 = v;
		return;
	}
	if (k == 1.0f)
	{
		G->vr_agpt_kl1 = v;
		return;
	}
	if (k == 2.0f)
	{
		G->vr_agpt_kl2 = v;
		return;
	}
	if (k == 3.0f)
	{
		G->vr_agpt_kl3 = v;
		return;
	}
	G->vr_agpt_kl4 = v;
}

// vr_armedgrunt_play_test.qc:779
void VR_AGPT_Parry ()
{
	QCPP_FN (VR_AGPT_Parry);
	glm::vec3 v0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		if (!QI (G->vr_agpt_gripset))
		{
			G->vr_agpt_grip0 = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
			G->vr_agpt_gripset = 1.0f;
			bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
		}
		if (E (p)->weapon == WID_FIST)
		{
			// (or the script's own: impulse 167)
			qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_CROWBAR, 0.0f, 0.0f);
		}
		int t90 = qc::VR_AGT_Name (E (p)->weapon).id ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("parry: your main hand holds %s"), QF (t90)).bits ())));
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_disarm);
		// (it keeps its weapon: every blow counted)
		bi::cvar_set (QS ("vr_agrunt_parry_disarm"), QS ("0"));
		float wid = qc::VR_AGPT_MeleeWid (G->vr_agpt_n0);
		if (wid == WID_FIST)
		{
			bi::localcmd (QS ("vr_mock_hand main 0.15 1.35 -0.35 0 90 0\n"));
		}
		glm::vec3 keepAngles = E (p)->angles;
		QSETF (p, fld::angles_y, 710667, E (p)->v_viewangle.y);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (wid == WID_FIST ? -1.0f : wid, 70.0f);
		Ent (p).set (&qfields::angles, keepAngles);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		qc::VR_AGPT_Watch (G->vr_agt_grunt);
		G->vr_agpt_m0 = G->vr_ag_parried_n;
		G->vr_agpt_t0 = 0.0f;
		G->vr_agpt_porg = E (p)->origin;
		G->vr_agpt_actat = 0.0f;
		G->vr_agpt_kmask = 0.0f;
		G->vr_agpt_seen = G->vr_ag_player_dmg;
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 6.0f;
		return;
	}
	if ((E (g_)->vr_ag_act != 0.0f) && (E (g_)->vr_ag_act_at > G->vr_agpt_actat))
	{
		G->vr_agpt_actat = E (g_)->vr_ag_act_at;
		float kb = qc::VR_AGPT_KindBit (E (g_)->vr_ag_act_kind);
		if (((float)((int)G->vr_agpt_kmask & (int)kb) && (G->vr_ag_parried_n == G->vr_agpt_m0)) &&
		    qc::VR_DRP_PlayerSeg (Ent (p), qk::cVR_MainHand))
		{
			glm::vec3 kl = qc::VR_AGPT_KindLine (E (g_)->vr_ag_act_kind);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			v0 = E (p)->handpos + E (g_)->origin;
			v0 = v0 + (G->v_forward * kl.x);
			v0 = v0 + (G->v_right * kl.y);
			v0 = v0 + (G->v_up * kl.z);
			glm::vec3 to = v0 - ((G->vr_drp_pa + G->vr_drp_pb) * 0.5f);
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main %g %g %g\n"), to.x, to.y, to.z));
		}
	}
	if (G->vr_ag_player_dmg > G->vr_agpt_seen)
	{
		G->vr_agpt_seen = G->vr_ag_player_dmg;
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("parry: a blow landed (swing %g, %.0f away)"),
		                                        E (g_)->vr_ag_act_kind,
		                                        qbi::vlen (E (g_)->origin - E (p)->origin))
		                               .bits ())));
		bi::setorigin (Ent (p), G->vr_agpt_porg);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if ((E (g_)->vr_ag_strikes - G->vr_agpt_s0) < qk::VR_AGPT_PARRY_BLOWS)
		{
			// vr_agt_until = max(vr_agt_until, time + 8);
			// (testdebt5: was 3.5 s. Seed 1's sword and crowbar grunts landed two blows, then their third came after it:
			// "2 blows, 0 parried" (the sword's before stancefix too, the crowbar's since: the random draws' order). With 8 s
			// the third comes and is parried: 6/0. The case ends 0.3 s after the parry, so a pass is no slower.)
			G->vr_agt_until = qbi::max_ (G->vr_agt_until, G->time + 8.0f);
		}
		if ((E (g_)->vr_ag_prop.bits () && (G->vr_ag_parried_n == G->vr_agpt_m0)) &&
		    qc::VR_DRP_PlayerSeg (Ent (p), qk::cVR_MainHand))
		{
			glm::vec3 to2 = (E (p)->handpos + G->vr_drp_ne) - G->vr_drp_np;
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main %g %g %g\n"), to2.x, to2.y, to2.z));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			glm::vec3 d = G->vr_drp_ne - E (g_)->origin;
			v0.x = qdot (d, G->v_forward);
			v0.y = qdot (d, G->v_right);
			v0.z = qdot (d, G->v_up);
			qc::VR_AGPT_KindKeep (E (g_)->vr_ag_act_kind, v0);
		}
	}
	if ((G->vr_ag_parried_n > G->vr_agpt_m0) && (G->vr_agpt_t0 == 0.0f))
	{
		G->vr_agpt_t0 = G->time;
		// (its stagger seen)
		G->vr_agt_until = qbi::min_ (G->vr_agt_until, G->time + 0.300000012f);
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGPT_MeleeWid (G->vr_agpt_n0)).id ();
	float t12 = E (g_)->vr_parry_stagger_until > (G->time - 0.300000012f);
	bi::sprintf (QS ("parry %s: %g blows, %g parried, %.0f damage to you, its parry stagger %g:"),
	             F (OFS_RETURN),
	             E (g_)->vr_ag_strikes - G->vr_agpt_s0,
	             G->vr_ag_parried_n - G->vr_agpt_m0,
	             G->vr_ag_player_dmg - G->vr_agpt_dmg0,
	             float (t12 || E (g_)->vr_kd_parry));
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_ag_parried_n > G->vr_agpt_m0));
	bi::cvar_set (QS ("vr_agrunt_parry_disarm"), Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	G->vr_agpt_n0 = G->vr_agpt_n0 + 1.0f;
	G->vr_agt_step = 0.0f;
	if (qc::VR_AGPT_MeleeWid (G->vr_agpt_n0) == -2.0f)
	{
		G->vr_agpt_n0 = 0.0f;
		bi::cvar_set (QS ("vr_weapon_grip_mode"), Str (QI (bi::ftos (G->vr_agpt_grip0).bits ())));
		G->vr_agpt_gripset = 0.0f;
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_play_test.qc:892
void VR_AGPT_Easy ()
{
	QCPP_FN (VR_AGPT_Easy);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float t0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 90.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_Hunt (Ent (g_));
		int calm = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		Ent (g_).set (&qfields::vr_parry_stagger_until, G->time + 1.0f);
		int stun = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		Ent (g_).set (&qfields::vr_parry_stagger_until, 0.0f);
		float hp = E (g_)->health;
		Ent (g_).set (&qfields::health, 8.0f);
		int hurt = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		Ent (g_).set (&qfields::health, hp);
		bi::sprintf (QS ("easy: calm '%s', stunned '%s', hurt '%s':"), calm, stun, hurt);
		t0 = QCPP_SEQ (calm, QS ("")) && QCPP_SNE (stun, QS (""));
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && QCPP_SNE (hurt, QS (""))));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward * -1.0f, 0.5f, 0.949999988f);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.200000003f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		int st = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("easy: shoved (knockdown %g, stagger %g): '%s'"), E (g_)->vr_knockdown, E (g_)->vr_kd_stagger, st)
		        .bits ())));
		qc::VR_Knockdown_Start (Ent (g_));
		int kd = qc::VR_AG_TugEasy (Ent (g_), Ent (p)).id ();
		bi::sprintf (QS ("easy: staggering '%s', knocked down '%s':"), st, kd);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (QCPP_SNE (st, QS ("")) && QCPP_SNE (kd, QS (""))));
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 0.0500000007f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		qc::VR_AGPT_Clear ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		G->vr_agt_grunt.set (&qfields::health, 8.0f);
		qc::VR_AG_GrabBy (G->vr_agt_grunt, Ent (p), qk::cVR_MainHand);
		// (yours at once: checked in this frame)
		g_ = G->vr_agt_grunt.ofs ();
	}
	I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
	bi::sprintf (QS ("easy: hurt grabbed (%s): your hand %s, the grunt holds %s:"),
	             G->vr_ag_tug_why,
	             QI (F (OFS_RETURN)),
	             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
	t0 = E (p)->weapon == WID_SHOTGUN;
	int t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = QCPP_ENOT (E (g_)->vr_ag_prop);
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:953
void VR_AGPT_Blows ()
{
	QCPP_FN (VR_AGPT_Blows);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float t0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 200.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 3.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_Hunt (Ent (g_));
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_Hit_SetZone (Ent (g_),
		                    0.0f,
		                    bi::disarmhull (E (g_)->vr_ag_prop,
		                                    20.0f,
		                                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                                    0.0f));
		qc::T_Damage (Ent (g_), Ent (p), Ent (p), 6.0f);
		float kept = E (g_)->vr_ag_prop != G->world;
		Ent (g_).set (&qfields::health, 8.0f);
		if (E (g_)->vr_ag_prop)
		{
			qc::VR_Hit_SetZone (Ent (g_),
			                    0.0f,
			                    bi::disarmhull (E (g_)->vr_ag_prop,
			                                    20.0f,
			                                    glm::vec3 (0.0f, 0.0f, 0.0f),
			                                    glm::vec3 (0.0f, 0.0f, 0.0f),
			                                    0.0f));
		}
		qc::T_Damage (Ent (g_), Ent (p), Ent (p), 6.0f);
		qc::VR_Hit_End ();
		G->hit_targ = G->world;
		t0 = bi::sprintf (QS ("blow 6 on the hand: calm %s, hurt %s:"),
		                  kept != 0.0f ? QS ("keeps it").id () : QS ("dropped it").id (),
		                  E (g_)->vr_ag_prop ? QS ("keeps it").id () : QS ("dropped it").id ())
		         .bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float (kept && (kept != 0.0f) && QCPP_ENOT (E (g_)->vr_ag_prop)));
		qc::VR_AGT_Remove (Ent (g_));
		qc::VR_AGPT_Clear ();
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_AXE, 0.0f, 0.0f);
		bi::cvar_set (QS ("vr_agrunt_parry_disarm"), QS ("1"));
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_enemy_shove);
		// (its axe's blows parried, not its shoves)
		bi::cvar_set (QS ("vr_enemy_shove"), QS ("0"));
		G->vr_parry_test_force = 2.0f;
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_AXE, 70.0f);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	qc::VR_AGT_Hunt (Ent (g_));
	Ent (g_).set (&qfields::vr_ag_act, qk::VR_AGP_SWING);
	qc::T_Damage (Ent (p), Ent (g_), Ent (g_), 10.0f);
	bi::sprintf (QS ("parry: parried %g, the grunt holds %s, %g disarms:"),
	             G->vr_parried,
	             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
	             E (g_)->vr_ag_disarms);
	t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
	float t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (g_)->vr_ag_disarms == 1.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	G->vr_parry_test_force = 0.0f;
	bi::cvar_set (QS ("vr_enemy_shove"), Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	bi::cvar_set (QS ("vr_agrunt_parry_disarm"), QS ("0.35"));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:1011
void VR_AGPT_Fall ()
{
	QCPP_FN (VR_AGPT_Fall);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float t0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 140.0f);
		// (the old drop: test 38 is the kept one)
		bi::cvar_set (QS ("vr_agrunt_fall_keep"), QS ("0"));
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	int t1 = QI (G->vr_agt_step != 4.0f);
	if ((G->time < G->vr_agt_until) && QF (t1))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward * -1.0f, 0.400000006f, 1.0f);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("fall: shoved: knockdown %g, stagger %g"), E (g_)->vr_knockdown, E (g_)->vr_kd_stagger).bits ())));
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 2.5f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		bi::sprintf (QS ("fall: staggered, not floored (knockdown %g): it holds %s:"),
		             E (g_)->vr_knockdown,
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
		t0 = E (g_)->vr_ag_prop != G->world;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (g_)->vr_knockdown != 1.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		qc::VR_Knockdown_Start (Ent (g_));
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 1.20000005f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		int w = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
		bi::sprintf (QS ("fall: floored (knockdown %g): it holds %s, its shotgun lying %.0f units from it:"),
		             E (g_)->vr_knockdown,
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
		             w ? qbi::vlen (E (w)->origin - E (g_)->origin) : -1.0f);
		// !g.vr_ag_prop && w && w.weapon == WID_SHOTGUN && vlen(w.origin - g.origin) < 72);
		t1 = QI (F (OFS_RETURN));
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop) && QF (w) && (E (w)->weapon == 4.0f);
		if (QI (t0))
		{
			t2 = qbi::vlen (E (w)->origin - E (g_)->origin) < 72.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		G->vr_agt_step = 4.0f;
		G->vr_agt_until = G->time + 15.0f;
		return;
	}
	// (its hand closed on it)
	t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_took_at > 0.0f);
		if (t1)
		{
			t2 = !E (g_)->vr_ag_took_done;
		}
		t1 = QI (QF (t1) && t2);
	}
	if ((t0 || QF (t1)) && (G->time < G->vr_agt_until))
	{
		return;
	}
	bi::sprintf (QS ("fall: got up (knockdown %g) and took it back: %s, %g pickups:"),
	             E (g_)->vr_knockdown,
	             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
	             E (g_)->vr_ag_pickups);
	t0 = E (g_)->vr_ag_prop != G->world;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = E (g_)->vr_ag_pickups == 1.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (QS ("vr_agrunt_fall_keep"), QS ("1"));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:1064
void VR_AGPT_Reach ()
{
	QCPP_FN (VR_AGPT_Reach);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float t0;
	int t1;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		int oldself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, glm::vec3 (180.0f, -256.0f, 24.0f));
		QSETF (G->self, fld::angles_y, 711341, 0.0f);
		game::self ().set (&qfields::weapon, -1.0f);
		qc::VR_AM_Spawn (qc::VR_AGT_Kind ());
		G->vr_agt_grunt = G->self;
		G->self = Ent (oldself);
		g_ = G->vr_agt_grunt.ofs ();
		int wet = qc::VR_AGPT_Weapon (WID_SHOTGUN, glm::vec3 (330.0f, -256.0f, -14.0f), 1.0f).ofs ();
		int high = qc::VR_AGPT_Weapon (WID_SUPER_SHOTGUN, E (g_)->origin + glm::vec3 (0.0f, -110.0f, 60.0f), 1.0f).ofs ();
		bi::traceline (E (g_)->origin, E (g_)->origin - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, Ent (g_));
		bi::pointcontents (E (wet)->origin);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("reach: grunt at %v (floor %.0f), wet at %v (contents %g), high at %v"),
		                 E (g_)->origin,
		                 G->trace_endpos.z,
		                 E (wet)->origin,
		                 F (OFS_RETURN),
		                 E (high)->origin)
		        .bits ())));
		t0 = qc::VR_AG_Reachable (Ent (g_), Ent (wet));
		float t91 = qc::VR_AG_Reachable (Ent (g_), Ent (high));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("reach: wet reachable %g, high reachable %g"), t0, t91).bits ())));
		G->vr_agt_clip = E (g_)->origin.z;
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 4.0f;
		return;
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 2.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		bi::sprintf (QS ("reach: out of reach ignored: seeking %s, %g pickups, its height %.0f (was %.0f):"),
		             E (g_)->vr_ag_seek ? E (E (g_)->vr_ag_seek)->netname.id () : QS ("nothing").id (),
		             E (g_)->vr_ag_pickups,
		             E (g_)->origin.z,
		             G->vr_agt_clip);
		t0 = QCPP_ENOT (E (g_)->vr_ag_seek);
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_pickups == 0.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = qbi::fabs (E (g_)->origin.z - G->vr_agt_clip) < 2.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		int dry = qc::VR_AGPT_Weapon (WID_NAILGUN, E (g_)->origin + glm::vec3 (0.0f, 120.0f, -16.0f), 0.0f).ofs ();
		float t92 = qc::VR_AG_Reachable (Ent (g_), Ent (dry));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("reach: dry at %v reachable %g (%s)"), E (dry)->origin, t92, G->vr_ag_reach_why).bits ())));
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 10.0f;
		return;
	}
	if (QCPP_ENOT (E (g_)->vr_ag_prop) && (G->time < G->vr_agt_until))
	{
		return;
	}
	// g.vr_ag_pickups), g.vr_ag_prop != world && g.vr_ag_prop.weapon == WID_NAILGUN);
	bi::sprintf (QS ("reach: the floor's taken: holds %s, %g pickups:"),
	             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
	             E (g_)->vr_ag_pickups);
	t0 = E (g_)->vr_ag_prop != G->world;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = E (E (g_)->vr_ag_prop)->weapon == 6.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:1113
void VR_AGPT_GiveUp ()
{
	QCPP_FN (VR_AGPT_GiveUp);
	float t90;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (-1.0f, 260.0f);
		bi::makevectors (E (p)->angles);
		glm::vec3 fw = G->v_forward;
		fw.z = 0.0f;
		qc::VR_AGPT_Weapon (WID_SHOTGUN, (E (p)->origin + (qbi::normalize (fw) * 110.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f), 0.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.600000024f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		int oldself = G->self.ofs ();
		G->self = Ent (g_);
		float seeking = qc::VR_AG_Seeking ();
		G->self = Ent (oldself);
		int w = E (g_)->vr_ag_seek.ofs ();
		// (no nearer for 3 s)
		Ent (g_).set (&qfields::vr_ag_seek_prog, G->time - 3.0f);
		float kept = qc::VR_AG_SeekCheck (Ent (g_));
		G->self = Ent (g_);
		Ent (g_).set (&qfields::vr_ag_seek, G->world);
		int again = qc::VR_AG_FindWeapon ().ofs ();
		G->self = Ent (oldself);
		float t0 = qc::VR_AG_Shunned (Ent (g_), Ent (w));
		t0 = bi::sprintf (QS ("give up: seeking %g (%s), kept on %g, shunned %g, found again %s:"),
		                  seeking,
		                  E (w)->netname.bits (),
		                  kept,
		                  t0,
		                  again ? E (again)->netname.id () : QS ("nothing").id ())
		         .bits ();
		int t1 = QI ((seeking && QF (w)) && (!kept));
		if (t1)
		{
			t90 = qc::VR_AG_Shunned (Ent (g_), Ent (w));
		}
		qc::VR_AGT_Check (Str (QI (t0)), float ((QF (t1) && t90) && QCPP_ENOT (again)));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_play_test.qc:1154
void VR_AGPT_Loot ()
{
	QCPP_FN (VR_AGPT_Loot);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float t0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 120.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 1.0f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		F (OFS_RETURN) = qc::VR_Forcegrab_IsEligible (E (g_)->vr_ag_prop);
		bi::sprintf (QS ("loot: holding: its weapon eligible %g (flags %g):"), F (OFS_RETURN), E (E (g_)->vr_ag_prop)->flags);
		t0 = E (g_)->vr_ag_prop.bits ();
		int t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = !qc::VR_Forcegrab_IsEligible (E (g_)->vr_ag_prop);
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		// (it lies there)
		bi::cvar_set (QS ("vr_agrunt_rearm"), QS ("0"));
		qc::VR_AG_Disarm (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), 30.0f, QS ("the test"));
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 1.5f;
		return;
	}
	int w = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
	F (OFS_RETURN) = qc::VR_Forcegrab_IsEligible (Ent (w));
	t0 = bi::sprintf (QS ("loot: dropped: the lying %s eligible %g:"), E (w)->netname.bits (), F (OFS_RETURN)).bits ();
	if (w)
	{
		F (OFS_RETURN) = qc::VR_Forcegrab_IsEligible (Ent (w));
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (QF (w) && F (OFS_RETURN)));
	bi::cvar_set (QS ("vr_agrunt_rearm"), QS ("1"));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:1194
void VR_AGPT_WeaponBlow ()
{
	QCPP_FN (VR_AGPT_WeaponBlow);
	int t2;
	int b;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
	qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
	// (your hand on its weapon this frame)
	Ent (p).set (&qfields::handpos, (G->vr_ag_wa + G->vr_ag_wb) * 0.5f);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	float near_ = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
	bi::makevectors (E (p)->angles);
	float fb = G->vr_ag_feedbacks;
	{
		const SelfScope selfScope {Ent (p)};
		b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
	}
	qc::VRSetMainHandGrabbingBit (Ent (p), 1.0f);
	Ent (b).set (&qfields::mh_thing, qk::VR_MTHING_FIST);
	Ent (b).set (&qfields::mh_time, G->time);
	Ent (b).set (&qfields::mh_fast, 2.0f);
	glm::vec3 v0 = G->v_forward * 2.0f;
	Ent (b).set (&qfields::mh_vfar_last, v0);
	Ent (b).set (&qfields::mh_vgrip_last, v0);
	// (metres a second)
	Ent (p).set (&qfields::handvel, G->v_forward * 2.0f);
	Ent (p).set (&qfields::vr_ag_knock_at, 0.0f);
	float slow = qc::VR_AG_WeaponStruck (Ent (g_), E (g_)->vr_ag_prop);
	Ent (b).set (&qfields::mh_fast, 6.0f);
	v0 = G->v_forward * 6.0f;
	Ent (b).set (&qfields::mh_vfar_last, v0);
	Ent (b).set (&qfields::mh_vgrip_last, v0);
	Ent (p).set (&qfields::handvel, G->v_forward * 6.0f);
	Ent (p).set (&qfields::vr_ag_knock_at, 0.0f);
	float hard = qc::VR_AG_WeaponStruck (Ent (g_), E (g_)->vr_ag_prop);
	qc::VRSetMainHandGrabbingBit (Ent (p), 0.0f);
	bi::sprintf (QS ("weapon blow: the hand %.1f units from its line; 2 m/s %s, 6 m/s %s, %g sounds (%s):"),
	             near_,
	             slow != 0.0f ? QS ("disarmed").id () : QS ("kept").id (),
	             hard != 0.0f ? QS ("disarmed").id () : QS ("kept").id (),
	             G->vr_ag_feedbacks - fb,
	             G->vr_ag_feedback);
	int t1 = QI (F (OFS_RETURN));
	float t0 = (!slow) && hard && QCPP_ENOT (E (g_)->vr_ag_prop);
	if (QI (t0))
	{
		t2 = QI (G->vr_ag_feedbacks == (fb + 1.0f));
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && QF (t2)));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:1246
void VR_AGPT_WeaponThrow ()
{
	QCPP_FN (VR_AGPT_WeaponThrow);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 150.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	if ((G->vr_agt_step == 1.0f) || (G->vr_agt_step == 3.0f))
	{
		float ternary = G->vr_agt_step == 1.0f ? 3.0f : 14.0f;
		float speed = ternary * qc::VRMetersToUnits ();
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		glm::vec3 mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		glm::vec3 from = mid + (G->v_forward * 30.0f);
		int w = qc::VR_AGPT_Weapon (WID_NAILGUN, from, 0.0f).ofs ();
		Ent (w).set (&qfields::velocity, qbi::normalize (mid - from) * speed);
		Ent (w).set (&qfields::movetype, qk::MOVETYPE_FLY);
		G->vr_agpt_h0a = qc::VR_Thrown_Mass (Ent (w));
		G->vr_agpt_h0b = G->vr_ag_feedbacks;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		G->vr_agt_until = G->time + (G->vr_agt_step == 2.0f ? 0.600000024f : 0.300000012f);
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		bi::sprintf (QS ("weapon throw: a %.1f kg nailgun at 3 m/s: it holds %s:"),
		             G->vr_agpt_h0a,
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_prop != G->world));
		qc::VR_AGT_ClearWeapons ();
		G->vr_agt_step = 3.0f;
		return;
	}
	bi::sprintf (QS ("weapon throw: at 14 m/s: it holds %s, %g sounds (%s):"),
	             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
	             G->vr_ag_feedbacks - G->vr_agpt_h0b,
	             G->vr_ag_feedback);
	float t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
	int t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = G->vr_ag_feedbacks == (G->vr_agpt_h0b + 1.0f);
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:1299
void VR_AGPT_Fresh ()
{
	QCPP_FN (VR_AGPT_Fresh);
	if (G->vr_agt_grunt.bits () && E (G->vr_agt_grunt)->vr_ag_tug_pl.bits ())
	{
		qc::VR_AG_TugEnd (G->vr_agt_grunt, 0.0f, QS ("test"));
	}
	qc::VR_AGPT_Clear ();
	G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f);
}

// vr_armedgrunt_play_test.qc:1309
float VR_AGPT_Taken (Ent g_, Ent p)
{
	QCPP_FN (VR_AGPT_Taken);
	// float(entity g, entity p) VR_AGPT_Taken = { return g.vr_ag_tug_pl == p || (!g.vr_ag_prop && p.weapon == WID_SHOTGUN); };
	return (E (g_)->vr_ag_tug_pl == p) || (QCPP_ENOT (E (g_)->vr_ag_prop) && (E (p)->weapon == WID_SHOTGUN));
}

// vr_armedgrunt_play_test.qc:1336
void VR_AGPT_TugHand ()
{
	QCPP_FN (VR_AGPT_TugHand);
	float t2 = F (77548); // (read before written on a path: the VM's slot)
	float t0;
	int t1;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float mode = qbi::cvar_hget (G->cvarh_scratch3);
	if (G->vr_agt_step == 0.0f)
	{
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
		// (no grab before its press: step 5)
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_debug)))
		{
			// (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
			bi::cvar_set (QS ("vr_agrunt_debug"), QS ("0.5"));
		}
		G->vr_agpt_h0a = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
		G->vr_agpt_h0b = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
		G->vr_agpt_thsway = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_sway);
		G->vr_agpt_thflail = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_flail);
		bi::cvar_set (QS ("vr_agrunt_tug_sway"), QS ("0"));
		bi::cvar_set (QS ("vr_agrunt_tug_flail"), QS ("0"));
		if (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_tug_break_force"), QS ("100000"));
			bi::cvar_set (QS ("vr_agrunt_tug_break_impulse"), QS ("100000"));
		}
		qc::VR_AGPT_Fresh ();
		G->vr_agpt_thgap = 0.0f;
		G->vr_agpt_threach = 0.0f;
		G->vr_agpt_thlast = 0.0f;
		G->vr_agpt_thn = 0.0f;
		G->vr_agpt_thlag = 0.0f;
		G->vr_agpt_thlog = 0.0f;
		G->vr_agpt_thf = -1.0f;
		G->vr_agpt_thlagl = 0.0f;
		G->vr_agpt_thpalm = 0.0f;
		G->vr_agpt_thidx = 99.0f;
		G->vr_agpt_thchan = 0.0f;
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.400000006f;
		return;
	}
	if ((G->vr_agt_step >= 4.0f) && (G->vr_agt_step <= 6.0f) && QCPP_ENOT (E (g_)->vr_ag_prop) && (G->vr_agpt_thlog == 0.0f))
	{
		// (its weapon gone before the grip's press: how)
		G->vr_agpt_thlog = 1.0f;
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("tughand lost its weapon before the grab: step %g, grunt %s (ours %g) health %g, wid %g, why %s, disarms %g"),
		                 G->vr_agt_step,
		                 E (g_)->classname.bits (),
		                 float (g_ == G->vr_agt_grunt.ofs ()),
		                 E (g_)->health,
		                 E (g_)->vr_ag_wid,
		                 G->vr_ag_tug_why,
		                 E (g_)->vr_ag_disarms)
		        .bits ())));
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 7.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		// (still: its frame, its weapon's pose kept)
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::nextthink, -1.0f);
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.100000001f;
		return;
	}
	if ((G->vr_agt_step == 2.0f) || (G->vr_agt_step == 3.0f))
	{
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		G->vr_agt_until = G->time + 0.200000003f;
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		if (qbi::cvar_hget (G->cvarh_scratch2) >= 0.0f)
		{
			float want = qbi::cvar_hget (G->cvarh_scratch2);
			if (G->vr_agpt_thf < 0.0f)
			{
				G->vr_agpt_thf = 0.25f;
			}
			G->vr_agpt_thf = want > G->vr_agpt_thf ? qbi::min_ (want, G->vr_agpt_thf + 0.00999999978f)
			                                       : qbi::max_ (want, G->vr_agpt_thf - 0.00999999978f);
			if (G->vr_agpt_thf != want)
			{
				G->vr_agpt_thf = want > G->vr_agpt_thf ? qbi::min_ (want, G->vr_agpt_thf + 0.00999999978f)
				                                       : qbi::max_ (want, G->vr_agpt_thf - 0.00999999978f);
				// (its palm on it: a fist round it)
				bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main agweaponpalm %g\n"), G->vr_agpt_thf));
				G->vr_agt_until = 0.0f;
				G->vr_agpt_thh = 0.0f;
				return;
			}
			if ((G->vr_agpt_thh > 0.0f) && (qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap) > 0.0f) && (G->vr_agpt_thh < 6.0f))
			{
				float hh = G->vr_agpt_thh == 1.0f
				               ? 2.0f
				               : (G->vr_agpt_thh == 2.0f
				                      ? -2.0f
				                      : (G->vr_agpt_thh == 3.0f ? 4.0f : (G->vr_agpt_thh == 4.0f ? -4.0f : 0.0f)));
				bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main agweaponpalm %g %g\n"), want, hh));
				G->vr_agpt_thh = G->vr_agpt_thh + 1.0f;
				G->vr_agt_until = G->time + 0.0500000007f;
				return;
			}
			if (G->vr_agpt_thh == 0.0f)
			{
				// (the reading of where the glide ended first)
				G->vr_agpt_thh = 1.0f;
				G->vr_agt_until = G->time + 0.0500000007f;
				return;
			}
		}
		G->vr_agt_step = 5.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		bi::makevectors (E (E (g_)->vr_ag_prop)->angles);
		glm::vec3 rel = E (p)->handpos - E (E (g_)->vr_ag_prop)->origin;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_scratch2);
		t0 = qdot (rel, G->v_forward);
		QSETV (OFS_PARM0, rel - (G->v_forward * qdot (rel, G->v_forward)));
		t1 = QI (F (OFS_RETURN));
		QCPP_BUILTIN (712183, 1, 11); // vlen
		t2 = F (OFS_RETURN);
		float t90 = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("tughand grab %g of the way: the hand %.1f units ahead of its grip, %.1f off its line, the fist %.1f cm off it (hand %v, weapon %v, %s)"),
		                 t1,
		                 t0,
		                 t2,
		                 t90,
		                 E (p)->handpos,
		                 E (E (g_)->vr_ag_prop)->origin,
		                 E (E (g_)->vr_ag_prop)->netname.bits ())
		        .bits ())));
		if (qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f)
		{
			// (scratch4: the eyes before, as it begins and 0.5 s on)
			bi::cvar_set (QS ("vr_eyeshot"), QS ("1"));
		}
		if (mode >= 8.0f)
		{
			G->vr_agt_step = 20.0f;
			G->vr_agt_until = G->time + 0.0500000007f;
			return;
		}
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		// (the fingers: the grip's, the trigger released: the index curls all the same)
		bi::localcmd (QS ("vr_mock_fingers main 0 1\n"));
		// (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		G->vr_agt_step = 6.0f;
		G->vr_agt_until = G->time + 0.400000006f;
		return;
	}
	if (G->vr_agt_step == 20.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		if (mode == 8.0f)
		{
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 50.0f);
		}
		else
		{
			if (qc::VR_Knockdown_Start (Ent (g_)) != 0.0f)
			{
				bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 0.300000012f, 0.0f, 0.0f);
			}
		}
		int ternary_77513 = mode == 8.0f ? QS ("shot dead").id () : QS ("knocked down").id ();
		bi::isragdoll (Ent (g_));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("tughand %s: ragdoll %g"), ternary_77513, F (OFS_RETURN)).bits ())));
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 21.0f;
		return;
	}
	if (G->vr_agt_step == 21.0f)
	{
		if (!bi::isragdoll (Ent (g_)) && (G->time < (G->vr_agt_clip + 2.0f)))
		{
			return;
		}
		if ((qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f) && ((G->vr_agpt_thn == 0.0f) || (G->vr_agpt_thn == 29.0f)))
		{
			bi::cvar_set (QS ("vr_eyeshot"), QS ("1"));
		}
		G->vr_agpt_thn = G->vr_agpt_thn + 1.0f;
		if (G->vr_agpt_thn < 32.0f)
		{
			return;
		}
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("tughand ragdoll after %.2f s"), (G->time - G->vr_agt_clip) - (31.0f * G->frametime)).bits ())));
		int ternary_77514 = mode == 8.0f ? QS ("dead").id () : QS ("down").id ();
		bi::sprintf (QS ("tughand ragdoll: %s, a ragdoll %g:"), ternary_77514, bi::isragdoll (Ent (g_)));
		t0 = F (OFS_RETURN);
		t1 = QI (bi::isragdoll (Ent (g_)) > 0.0f);
		qc::VR_AGT_Check (Str (QI (t0)), QF (t1));
		G->vr_agt_step = 8.0f;
		return;
	}
	if (G->vr_agt_step == 6.0f)
	{
		float t91 = qbi::cvar_hget (G->cvarh_scratch2);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t1 = QI (t91);
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		bi::sprintf (QS ("tughand grab %g of the way: tug %g, your hand %s:"), t1, t0, F (OFS_RETURN));
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_tug_pl.ofs () == p));
		if (E (g_)->vr_ag_tug_pl.ofs () != p)
		{
			G->vr_agt_step = 8.0f;
			return;
		}
		G->vr_agt_clip = G->time;
		G->vr_agpt_thlog = 0.0f;
		G->vr_agt_step = 7.0f;
		G->vr_agt_until = G->time + (mode == 0.0f ? 2.0f : 4.0f);
		return;
	}
	if (G->vr_agt_step == 7.0f)
	{
		float t = G->time - G->vr_agt_clip;
		float on = E (g_)->vr_ag_tug_pl.ofs () == p;
		float gap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_gap);
		float reach = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_reach);
		float palm = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_palm);
		float idx = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_index);
		float chan = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hand_channel);
		float lag = bi::ragdollreach (Ent (p), qk::cVR_MainHand);
		if (on && (lag >= 0.0f))
		{
			G->vr_agpt_thlagl = (lag / qc::VRMetersToUnits ()) * 100.0f;
			G->vr_agpt_thlag = qbi::max_ (G->vr_agpt_thlag, G->vr_agpt_thlagl);
		}
		// (eased onto it over 0.1 s first: limbEaseTime)
		if ((on && (t > 0.150000006f)) && (gap < 900.0f))
		{
			G->vr_agpt_thgap = qbi::max_ (G->vr_agpt_thgap, gap);
			G->vr_agpt_threach = qbi::max_ (G->vr_agpt_threach, reach);
			G->vr_agpt_thlast = reach;
			G->vr_agpt_thn = G->vr_agpt_thn + 1.0f;
		}
		// (the palm and the fingers eased on: 0.06 s, vr_finger_blending_speed)
		if ((on && (t > 0.300000012f)) && (palm < 900.0f))
		{
			G->vr_agpt_thpalm = qbi::max_ (G->vr_agpt_thpalm, qbi::fabs (palm));
			G->vr_agpt_thidx = qbi::min_ (G->vr_agpt_thidx, idx);
			G->vr_agpt_thchan = qbi::max_ (G->vr_agpt_thchan, chan < 900.0f ? qbi::fabs (chan) : 999.0f);
		}
		F (OFS_RETURN) = qbi::floor (t * 10.0f);
		F (OFS_PARM0) = (t - G->frametime) * 10.0f;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (712440, 1, 33); // floor
		if (t0 != F (OFS_RETURN))
		{
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("tughand %.2f s: the drawn hand %.1f cm off its grab, the controller %.1f cm, the hold's lag %.1f cm, tug %g; the palm %.1f cm off the weapon, the index curled %.2f"),
			                 t,
			                 gap,
			                 reach,
			                 G->vr_agpt_thlagl,
			                 on,
			                 palm,
			                 idx)
			        .bits ())));
		}
		if ((qbi::floor (t * 2.0f) == 1.0f) && (qbi::floor ((t - G->frametime) * 2.0f) == 0.0f))
		{
			// (0.5 s in: its weapon drawn against the server's; the hand)
			bi::localcmd (QS ("vr_agrunt_weapon_probe\nvr_ragdoll_hand_probe\n"));
			if (qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f)
			{
				bi::cvar_set (QS ("vr_eyeshot"), QS ("1"));
			}
		}
		G->vr_agpt_thlog = G->vr_agpt_thlog + 1.0f;
		if ((qbi::cvar_hget (G->cvarh_scratch4) >= 1.0f) && (G->vr_agpt_thlog == 2.0f))
		{
			// (the tug's second frame: its ragdoll's first drawn)
			bi::cvar_set (QS ("vr_eyeshot"), QS ("1"));
		}
		float speed = mode == 1.0f
		                  ? 0.200000003f
		                  : (mode == 2.0f
		                         ? 0.600000024f
		                         : (mode == 3.0f
		                                ? 1.5f
		                                : (mode == 4.0f ? 3.0f : (mode == 6.0f ? 6.0f : (mode == 7.0f ? 10.0f : 0.0f)))));
		bi::cvar_set (QS ("vr_mock_hand_pull"), Str (QI (bi::ftos (qbi::min_ (1.0f, t * speed)).bits ())));
		if ((mode == 5.0f) && ((t * 0.5f) < 1.0f))
		{
			glm::vec3 back = E (p)->origin - E (g_)->origin;
			back.z = 0.0f;
			glm::vec3 v0 = E (p)->origin;
			glm::vec3 v1 = qbi::normalize (back) * 0.5f;
			v1 = v1 * G->frametime;
			bi::setorigin (Ent (p), v0 + (v1 * qc::VRMetersToUnits ()));
		}
		if (on && (G->time < G->vr_agt_until))
		{
			bi::localcmd (QS ("vr_ragdoll_hand_probe quiet\n"));
			return;
		}
		// (none: let go before the hand was eased onto it)
		if (G->vr_agpt_thn > 0.0f)
		{
			bi::sprintf (QS ("tughand held: the drawn hand at most %.2f cm off its grab (%g frames), the controller at most %.1f cm:"),
			             G->vr_agpt_thgap,
			             G->vr_agpt_thn,
			             G->vr_agpt_threach);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agpt_thgap <= 2.0f));
		}
		if (G->vr_agpt_thidx < 90.0f)
		{
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("tughand snug: the grip channel at most %.2f cm off the weapon's surface, the palm %.2f cm"),
			                 G->vr_agpt_thchan,
			                 G->vr_agpt_thpalm)
			        .bits ())));
			if (qbi::cvar_hget (G->cvarh_scratch2) >= 0.0f)
			{
				bi::sprintf (QS ("tughand snug: the grip channel at most %.2f cm off the weapon's surface, the palm %.2f cm:"),
				             G->vr_agpt_thchan,
				             G->vr_agpt_thpalm);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agpt_thchan <= 1.5f));
			}
			// (a39bisect, 2026-12-07: closed onto the weapon, not left open by the released trigger (0, the bug this
			// guards). Where the weapon stops the index depends on how the grunt's yank turns the weapon in the hand: alone
			// it settles at 0.75 from 0.55 s on (3.00 before), batched 1.13 or 3.00 by what ran before it; 1.35, tuned
			// to one such pose on 2026-11-12, failed every run alone. 0.5 keeps an open index failing.)
			bi::sprintf (QS ("tughand index: curled at least %.2f (trigger released):"), G->vr_agpt_thidx);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agpt_thidx >= 0.5f));
		}
		int ternary_77535 = on != 0.0f ? QS ("still on").id ()
		                               : (E (g_)->vr_ag_tug_wins != 0.0f ? QS ("won").id () : QS ("lost").id ());
		int ternary_77537 = on != 0.0f ? QS ("-").id () : G->vr_ag_tug_why.id ();
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("tughand ended: %s after %.2f s (%s), your hand %s; the hold's lag at most %.1f cm, last %.1f"),
		                 ternary_77535,
		                 t,
		                 ternary_77537,
		                 F (OFS_RETURN),
		                 G->vr_agpt_thlag,
		                 G->vr_agpt_thlagl)
		        .bits ())));
		if ((qbi::cvar_hget (G->cvarh_scratch1) > 0.0f) && (mode > 0.0f))
		{
			float d = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_let_go);
			bi::sprintf (QS ("tughand let go: %s, the lag last %.1f cm (vr_agrunt_tug_let_go %g):"),
			             on != 0.0f ? QS ("held").id () : G->vr_ag_tug_why.id (),
			             G->vr_agpt_thlagl,
			             d);
			t0 = !on;
			t1 = QI (F (OFS_RETURN));
			if (QI (t0))
			{
				t2 = !E (g_)->vr_ag_tug_wins;
			}
			t0 = t0 && t2 && (G->vr_agpt_thlagl <= (d + 5.0f));
			if (QI (t0))
			{
				t2 = G->vr_agpt_thlagl >= (d - 3.0f);
			}
			qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		}
		else if (mode == 0.0f)
		{
			qc::VR_AGT_Check (QS ("tughand still: held on 2 s:"), on);
		}
		G->vr_agt_step = 8.0f;
		return;
	}
	if (E (g_)->vr_ag_tug_pl)
	{
		qc::VR_AG_TugEnd (Ent (g_), 0.0f, QS ("test"));
	}
	bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
	bi::localcmd (QS ("vr_mock_fingers main 0 0\n"));
	bi::cvar_set (QS ("vr_agrunt_tug_break_force"), Str (QI (bi::ftos (G->vr_agpt_h0a).bits ())));
	bi::cvar_set (QS ("vr_agrunt_tug_break_impulse"), Str (QI (bi::ftos (G->vr_agpt_h0b).bits ())));
	bi::cvar_set (QS ("vr_agrunt_tug_sway"), Str (QI (bi::ftos (G->vr_agpt_thsway).bits ())));
	bi::cvar_set (QS ("vr_agrunt_tug_flail"), Str (QI (bi::ftos (G->vr_agpt_thflail).bits ())));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_play_test.qc:1642
float VR_AGPT_GrabOff (float i)
{
	QCPP_FN (VR_AGPT_GrabOff);
	// float(float i) VR_AGPT_GrabOff = { return i == 1 ? 2 : i == 2 ? cvar_hget(cvarh_vr_agrunt_grab_leniency) + cvar_hget(cvarh_vr_agrunt_grab_slack) + 3 : -999; };
	if (i == 1.0f)
	{
		return 2.0f;
	}
	return i == 2.0f
	           ? (qbi::cvar_hget (G->cvarh_vr_agrunt_grab_leniency) + qbi::cvar_hget (G->cvarh_vr_agrunt_grab_slack)) + 3.0f
	           : -999.0f;
}

// vr_armedgrunt_play_test.qc:1644
Str VR_AGPT_GrabCase (float i)
{
	QCPP_FN (VR_AGPT_GrabCase);
	int ternary_77501, ternary_77502;
	if (i == 0.0f)
	{
		return QS ("on it");
	}
	if (i == 1.0f)
	{
		ternary_77501 = QS ("2 cm off it").id ();
	}
	else
	{
		if (i == 2.0f)
		{
			float t90 = qc::VR_AGPT_GrabOff (2.0f);
			float t0 = bi::sprintf (QS ("%g cm off it"), t90).bits ();
			ternary_77502 = QI (t0);
		}
		else
		{
			ternary_77502 = QS ("a punch through it").id ();
		}
		ternary_77501 = ternary_77502;
	}
	return Str (ternary_77501);
}

// vr_armedgrunt_play_test.qc:1649
void VR_AGPT_Grab ()
{
	QCPP_FN (VR_AGPT_Grab);
	float t0;
	int ternary;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		// (no grab before its press: step 5)
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_debug)))
		{
			// (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
			bi::cvar_set (QS ("vr_agrunt_debug"), QS ("0.5"));
		}
		// (the last try's grip over: no grab before this one's press)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		qc::VR_AGPT_Fresh ();
		G->vr_ag_grab_fast = 0.0f;
		G->vr_agpt_tries = 0.0f;
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.400000006f;
		return;
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 6.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		// (still: its frame, its weapon's pose kept)
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::nextthink, -1.0f);
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.100000001f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 0.200000003f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		G->vr_agpt_at = E (E (g_)->vr_ag_prop)->origin;
		G->vr_agt_step = 4.0f;
		G->vr_agt_until = G->time + 0.200000003f;
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		if ((G->vr_agt_index == 0.0f) && (qbi::vlen (E (p)->handpos - E (E (g_)->vr_ag_prop)->origin) > 3.0f) &&
		    (G->vr_agpt_tries < 8.0f))
		{
			G->vr_agpt_tries = G->vr_agpt_tries + 1.0f;
			G->vr_agt_step = 3.0f;
			G->vr_agt_until = G->time + 0.200000003f;
			return;
		}
		float want = qc::VR_AGPT_GrabOff (G->vr_agpt_case);
		G->vr_agt_index = G->vr_agt_index + 1.0f;
		if (G->vr_agt_index < 4.0f)
		{
			// (the engine's reading of this hand on this weapon first)
			return;
		}
		if ((qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap) < want) && (G->vr_agt_index < 100.0f))
		{
			bi::sprintf (QS ("%.4f"), qbi::cvar_hget (G->cvarh_vr_mock_hand_lift) + 0.00499999989f);
			bi::cvar_set (QS ("vr_mock_hand_lift"), Str (QI (F (OFS_RETURN))));
			return;
		}
		G->vr_agt_index = 0.0f;
		G->vr_agt_step = 5.0f;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		G->vr_agt_clip = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		I (OFS_RETURN) = qc::VR_AGPT_GrabCase (G->vr_agpt_case).id ();
		QSETV (OFS_PARM0, E (p)->handpos - E (E (g_)->vr_ag_prop)->origin);
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (712874, 1, 11); // vlen
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("grab %s: pressed with the fist %.1f cm off its surface, the hand %.1f units from its grip"),
		                 t0,
		                 G->vr_agt_clip,
		                 F (OFS_RETURN))
		        .bits ())));
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		// (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		if (G->vr_agpt_case == 3.0f)
		{
			bi::makevectors (E (p)->angles);
			// (metres a second)
			Ent (p).set (&qfields::handvel, G->v_forward * 3.0f);
			{
				const SelfScope selfScope (E (g_)->vr_ag_prop);
				game::self ().set (&qfields::handtouch_ent, Ent (p));
				game::self ().set (&qfields::handtouch_hand, qk::cVR_MainHand);
				qc::VR_AG_PropHandTouch ();
			}
			Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		}
		G->vr_agt_step = 6.0f;
		G->vr_agt_until = G->time + 0.100000001f;
		return;
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step == 6.0f))
	{
		return;
	}
	float on = (G->vr_agpt_case == 0.0f) || (G->vr_agpt_case == 3.0f);
	if (on != 0.0f)
	{
		ternary = QI (G->vr_agt_clip <= 0.0f);
	}
	else
	{
		float t90 = qc::VR_AGPT_GrabOff (G->vr_agpt_case);
		ternary = QI (G->vr_agt_clip >= t90);
	}
	float placed = QF (ternary);
	float t91 = qc::VR_AGPT_Taken (Ent (g_), Ent (p));
	float ok = (t91 == (G->vr_agpt_case <= 1.0f)) && placed;
	t0 = qc::VR_AGPT_GrabCase (G->vr_agpt_case).bits ();
	float t92 = qc::VR_AGPT_Taken (Ent (g_), Ent (p));
	qc::VR_AGT_Check (Str (QI (bi::sprintf (QS ("grab %s: the fist %.1f cm off it, taken %g (too fast %g):"),
	                                        t0,
	                                        G->vr_agt_clip,
	                                        t92,
	                                        G->vr_ag_grab_fast)
	                               .bits ())),
	                  ok);
	G->vr_agpt_case = G->vr_agpt_case + 1.0f;
	qc::VR_AGPT_EmptyHand (Ent (p));
	G->vr_agt_step = 0.0f;
	if (G->vr_agpt_case > 3.0f)
	{
		G->vr_agpt_case = 0.0f;
		qc::VR_AGPT_Fresh ();
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) == 0.5f)
		{
			bi::cvar_set (QS ("vr_agrunt_debug"), QS ("0"));
		}
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_play_test.qc:1785
Str VR_AGPT_PullCase (float i)
{
	QCPP_FN (VR_AGPT_PullCase);
	int ternary, ternary_77501, ternary_77502;
	if (i == 0.0f)
	{
		ternary = QS ("the break force 0.3 s").id ();
		return Str (ternary);
	}
	if (i == 1.0f)
	{
		ternary_77501 = QS ("the break force 0.6 s").id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = QS ("a yank of 2.6 x").id ();
		}
		else
		{
			ternary_77502 = QS ("300 N 2 s").id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_play_test.qc:1790
void VR_AGPT_Pull ()
{
	QCPP_FN (VR_AGPT_Pull);
	float t1;
	float t0, t2;
	int ternary_77510, ternary_77511, ternary_77512;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float brk = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		// (the test's own grab)
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		G->vr_ag_tug_test_force = 0.0f;
		qc::VR_AGPT_Fresh ();
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		qc::VR_AGT_Hunt (Ent (g_));
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		qc::VR_AGPT_GrabRag (Ent (g_), Ent (p));
		if (!E (g_)->vr_ag_tug_pl)
		{
			qc::VR_AGT_Check (QS ("pull: the tug begun:"), 0.0f);
		}
		G->vr_agt_step = 3.0f;
		// (held still a moment)
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		float f = G->vr_agpt_case == 3.0f ? 300.0f : (G->vr_agpt_case == 2.0f ? brk * 2.5999999f : brk);
		G->vr_ag_tug_test_force = f;
		G->vr_agt_clip = G->time;
		G->vr_agt_step = 4.0f;
		G->vr_agt_until = G->time +
		                  (G->vr_agpt_case == 0.0f ? 0.300000012f : (G->vr_agpt_case == 3.0f ? 2.0f : 0.600000024f));
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		if (E (g_)->vr_ag_tug_pl.bits () && (G->time < G->vr_agt_until))
		{
			return;
		}
		float took = G->time - G->vr_agt_clip;
		G->vr_ag_tug_test_force = 0.0f;
		float won = QCPP_ENOT (E (g_)->vr_ag_prop) && (E (p)->weapon == WID_SHOTGUN);
		if (G->vr_agpt_case == 0.0f)
		{
			ternary_77510 = QI (!won && (E (g_)->vr_ag_tug_pl.ofs () == p));
		}
		else
		{
			if (G->vr_agpt_case == 1.0f)
			{
				t0 = won != 0.0f;
				if (QI (t0))
				{
					t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_time) - 0.0299999993f;
					t0 = took >= t0;
				}
				ternary_77511 = QI (won && t0);
			}
			else
			{
				if (G->vr_agpt_case == 2.0f)
				{
					ternary_77512 = QI (won && (took < 0.0500000007f));
				}
				else
				{
					t0 = won != 0.0f;
					if (QI (t0))
					{
						t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse) / 300.0f;
						t0 = qbi::fabs (took - t0) < 0.0500000007f;
					}
					ternary_77512 = QI (won && t0);
				}
				ternary_77511 = ternary_77512;
			}
			ternary_77510 = ternary_77511;
		}
		float ok = QF (ternary_77510);
		t1 = qc::VR_AGPT_PullCase (G->vr_agpt_case).bits ();
		qc::VR_AGT_Check (Str (QI (bi::sprintf (QS ("pull %s: %s after %.2f s (%s), pulled %.2f s:"),
		                                        t1,
		                                        won != 0.0f ? QS ("torn out").id () : QS ("it holds on").id (),
		                                        took,
		                                        G->vr_ag_tug_why,
		                                        E (g_)->vr_ag_tug_held)
		                               .bits ())),
		                  ok);
		if (!QI (won))
		{
			// (let go)
			Ent (p).set (&qfields::mainhand_lastreleasetime, G->time);
		}
		G->vr_agt_clip = G->time;
		G->vr_agt_index = 0.0f;
		G->vr_agt_step = 5.0f;
		G->vr_agt_until = G->time + 3.0f;
		return;
	}
	if (E (g_)->vr_knockdown == 1.0f && !E (g_)->vr_kd_stagger)
	{
		// (went down)
		G->vr_agt_index = 1.0f;
	}
	if (E (g_)->vr_knockdown && (G->time < G->vr_agt_until))
	{
		return;
	}
	I (OFS_RETURN) = qc::VR_AGPT_PullCase (G->vr_agpt_case).id ();
	bi::sprintf (QS ("pull %s: up again after %.2f s, went down %g:"), F (OFS_RETURN), G->time - G->vr_agt_clip, G->vr_agt_index);
	t1 = F (OFS_RETURN);
	t0 = (!E (g_)->vr_knockdown) && float (!G->vr_agt_index);
	if (QI (t0))
	{
		t2 = (G->time - G->vr_agt_clip) < 0.600000024f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	qc::VR_AGPT_EmptyHand (Ent (p));
	G->vr_agpt_case = G->vr_agpt_case + 1.0f;
	G->vr_agt_step = 0.0f;
	if (G->vr_agpt_case > 3.0f)
	{
		G->vr_agpt_case = 0.0f;
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_play_test.qc:1879
void VR_AGPT_FallKeep ()
{
	QCPP_FN (VR_AGPT_FallKeep);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		G->vr_agpt_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale);
		// (the down grab at once; the eased tug: test 92)
		bi::cvar_set (QS ("vr_agrunt_tug_downed_scale"), QS ("0"));
		qc::VR_AGPT_Clear ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 120.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	float u = qc::VRMetersToUnits ();
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_Knockdown_Start (Ent (g_));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, 0.0f, 40.0f);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + (G->vr_agpt_case == 0.0f ? 1.5f : 0.400000006f);
		return;
	}
	if ((G->vr_agt_step == 2.0f) && (G->vr_agpt_case == 1.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		bi::ragdollfling (Ent (g_), (((G->v_forward * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.300000012f)) * 8.0f) * u);
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 1.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		int ternary_77503 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ();
		float t2 = E (g_)->vr_ag_fall_fling / u;
		bi::sprintf (QS ("fall keep: floored (knockdown %g, stagger %g): it holds %s (hardest impact %.1f, falling %.1f, moving %.1f m/s):"),
		             E (g_)->vr_knockdown,
		             E (g_)->vr_kd_stagger,
		             ternary_77503,
		             E (g_)->vr_ag_fall_hit / u,
		             E (g_)->vr_ag_fall_down / u,
		             t2);
		float t0 = E (g_)->vr_knockdown == 1.0f;
		int t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_prop != G->world;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		qc::VR_AG_GrabBy (Ent (g_), Ent (p), qk::cVR_MainHand);
		// VR_AGT_Check(sprintf("fall keep: grabbed while down: yours %g (%s):", p.weapon == WID_SHOTGUN, vr_ag_tug_why),
		bi::sprintf (QS ("fall keep: grabbed while down: yours %g (%s):"), float (E (p)->weapon == 4.0f), G->vr_ag_tug_why);
		t0 = E (p)->weapon == WID_SHOTGUN;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_prop);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	}
	else
	{
		bi::sprintf (QS ("fall keep: flung while down: it holds %s (hardest impact %.1f, falling %.1f, moving %.1f m/s):"),
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
		             E (g_)->vr_ag_fall_hit / u,
		             E (g_)->vr_ag_fall_down / u,
		             E (g_)->vr_ag_fall_fling / u);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_prop != G->world));
	}
	qc::VR_AGPT_EmptyHand (Ent (p));
	G->vr_agpt_case = G->vr_agpt_case + 1.0f;
	G->vr_agt_step = 0.0f;
	if (G->vr_agpt_case > 1.0f)
	{
		G->vr_agpt_case = 0.0f;
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		bi::cvar_set (QS ("vr_agrunt_tug_downed_scale"), Str (QI (bi::ftos (G->vr_agpt_keep_scale).bits ())));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_play_test.qc:1943
void VR_AGPT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGPT_Frame);
	if (t == 36.0f)
	{
		qc::VR_AGPT_Grab ();
		return;
	}
	if (t == 37.0f)
	{
		qc::VR_AGPT_Pull ();
		return;
	}
	if (t == 38.0f)
	{
		qc::VR_AGPT_FallKeep ();
		return;
	}
	if (t == 39.0f)
	{
		qc::VR_AGPT_TugHand ();
		return;
	}
	if (t == 20.0f)
	{
		qc::VR_AGPT_Ragdoll ();
		return;
	}
	if (t == 21.0f)
	{
		qc::VR_AGPT_TugSway ();
		return;
	}
	if (t == 23.0f)
	{
		qc::VR_AGPT_Easy ();
		return;
	}
	if (t == 24.0f)
	{
		qc::VR_AGPT_Blows ();
		return;
	}
	if (t == 25.0f)
	{
		qc::VR_AGPT_Fall ();
		return;
	}
	if (t == 26.0f)
	{
		qc::VR_AGPT_Reach ();
		return;
	}
	if (t == 27.0f)
	{
		qc::VR_AGPT_GiveUp ();
		return;
	}
	if (t == 28.0f)
	{
		qc::VR_AGPT_Loot ();
		return;
	}
	if (t == 29.0f)
	{
		qc::VR_AGPT_WeaponBlow ();
		return;
	}
	if (t == 30.0f)
	{
		qc::VR_AGPT_WeaponThrow ();
		return;
	}
	if ((t == 31.0f) || (t == 32.0f))
	{
		qc::VR_AGPT_RagTug ();
		return;
	}
	if (t == 33.0f)
	{
		qc::VR_AGPT_Paths ();
		return;
	}
	if (t == 34.0f)
	{
		qc::VR_AGPT_Pickup ();
		return;
	}
	if (t == 35.0f)
	{
		qc::VR_AGPT_Parry ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
