// vr_armedknight_test.cpp -- the game code of QuakeC's vr_armedknight_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_mg3.h"
#include "gview/vr_armedknight_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AKNT_Dk = 21222;
constexpr int VR_AKNT_Flag = 21223;
constexpr int VR_AKNT_Name = 21224;
constexpr int VR_AKNT_Spells = 21225;
constexpr int VR_AKNT_Spawn = 21226;
constexpr int VR_AKNT_Lying = 21227;
constexpr int VR_AKNT_Disarm = 21228;
constexpr int VR_AKNT_Frame = 21229;
constexpr int VR_KMT_TargetUse = 21230;
constexpr int VR_KMT_IsKnight = 21231;
constexpr int VR_KMT_Armed = 21232;
constexpr int VR_KMT_ExpectArmed = 21233;
constexpr int VR_KMT_Census = 21234;
constexpr int VR_KMT_SpawnArmed = 21235;
constexpr int VR_KMT_TargetKnight = 21236;
constexpr int VR_KMT_Deferred = 21237;
constexpr int VR_KMT_Nearest = 21238;
constexpr int VR_KMT_Lying = 21239;
constexpr int VR_KMT_OnlyGuns = 21240;
constexpr int VR_KMT_Rest = 21241;
constexpr int VR_KMT_Infight = 21242;
constexpr int VR_KMT_DisarmGun = 21243;
constexpr int VR_KMT_Frame = 21244;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedknight_test.qc:28
float VR_AKNT_Dk ()
{
	QCPP_FN (VR_AKNT_Dk);
	// float() VR_AKNT_Dk = { return rint(cvar_hget(cvarh_vr_agrunt_test_kind)) == VR_AM_DKNIGHT; };
	return qbi::rint (qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind)) == qk::VR_AM_DKNIGHT;
}

// vr_armedknight_test.qc:29
Str VR_AKNT_Flag ()
{
	QCPP_FN (VR_AKNT_Flag);
	int ternary;
	// string() VR_AKNT_Flag = { return VR_AKNT_Dk() ? "vr_agdknight" : "vr_agknight"; };
	if (qc::VR_AKNT_Dk () != 0.0f)
	{
		ternary = QS ("vr_agdknight").id ();
		return Str (ternary);
	}
	ternary = QS ("vr_agknight").id ();
	return Str (ternary);
}

// vr_armedknight_test.qc:30
Str VR_AKNT_Name ()
{
	QCPP_FN (VR_AKNT_Name);
	int ternary;
	// string() VR_AKNT_Name = { return VR_AKNT_Dk() ? "death knight" : "knight"; };
	if (qc::VR_AKNT_Dk () != 0.0f)
	{
		ternary = QS ("death knight").id ();
		return Str (ternary);
	}
	ternary = QS ("knight").id ();
	return Str (ternary);
}

// vr_armedknight_test.qc:34
float VR_AKNT_Spells (Ent g_)
{
	QCPP_FN (VR_AKNT_Spells);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("knightspike")).ofs ();
	while (frame.turn () && e)
	{
		n = n + (E (e)->owner == g_);
		e = bi::find (Ent (e), fld::classname, QS ("knightspike")).ofs ();
	}
	return n;
}

// vr_armedknight_test.qc:47
Ent VR_AKNT_Spawn (float dist)
{
	QCPP_FN (VR_AKNT_Spawn);
	int ternary;
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * dist), 1.0f, Ent (p));
	glm::vec3 at = G->trace_endpos - (fw * 24.0f);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	if (qc::VR_AKNT_Dk () != 0.0f)
	{
		ternary = QS ("monster_hell_knight").id ();
	}
	else
	{
		ternary = QS ("monster_knight").id ();
	}
	game::self ().set (&qfields::classname, game::Str (ternary));
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 740045, F (OFS_RETURN));
	if (qc::VR_AKNT_Dk () != 0.0f)
	{
		qc::monster_hell_knight ();
	}
	else
	{
		qc::monster_knight ();
	}
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_armedknight_test.qc:75
float VR_AKNT_Lying (glm::vec3 at)
{
	QCPP_FN (VR_AKNT_Lying);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		// (a dying one throws it 150 away)
		if (qbi::vlen (E (e)->origin - at) < 200.0f)
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return n;
}

// vr_armedknight_test.qc:91
void VR_AKNT_Disarm (Ent g_)
{
	QCPP_FN (VR_AKNT_Disarm);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	Ent (p).set (&qfields::health, 100.0f);
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
	g_.set (&qfields::enemy, G->world);
	bi::makevectors (E (g_)->angles);
	qc::VR_AG_Disarm (g_, G->v_right, 120.0f, QS ("test 95"));
	F (OFS_RETURN) = qc::VR_AKNT_Lying (E (g_)->origin);
	bi::sprintf (QS ("knight disarm: empty-handed (%g), its sword lying by it (%g)"), E (g_)->vr_ag_wid, F (OFS_RETURN));
	int t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	int t1 = QI (F (OFS_RETURN));
	if (t0)
	{
		t2 = qc::VR_AKNT_Lying (E (g_)->origin) == 1.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (QF (t0) && t2));
	G->vr_aknt_case = 3.0f;
	G->vr_aknt_t0 = G->time;
}

// vr_armedknight_test.qc:105
void VR_AKNT_Frame ()
{
	QCPP_FN (VR_AKNT_Frame);
	float ternary_77506, t0, t1;
	int t2 = I (77536); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float t = G->time - G->vr_aknt_t0;
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_aknt_case == 0.0f)
		{
			G->vr_aknt_home = E (p)->origin;
			G->vr_aknt_flag0 = bi::cvar (Str (QI (qc::VR_AKNT_Flag ().bits ())));
			qc::VR_AGT_ClearWeapons ();
			bi::cvar_set (Str (QI (qc::VR_AKNT_Flag ().bits ())), QS ("0"));
			g_ = qc::VR_AKNT_Spawn (90.0f).ofs ();
			I (OFS_RETURN) = qc::VR_AKNT_Name ().id ();
			bi::sprintf (QS ("%s off: a plain one (armed %g, model %s)"), F (OFS_RETURN), E (g_)->vr_ag, E (g_)->model.bits ());
			t0 = !E (g_)->vr_ag;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = E (g_)->model.id ();
				int ternary = qc::VR_AKNT_Dk () != 0.0f ? QS ("progs/hknight.mdl").id () : QS ("progs/knight.mdl").id ();
				t2 = QI (QCPP_SEQ (t2, ternary));
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			bi::remove (Ent (g_));
			bi::cvar_set (Str (QI (qc::VR_AKNT_Flag ().bits ())), QS ("1"));
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
			int t90 = qc::VR_AKNT_Spawn (90.0f).ofs ();
			g_ = t90;
			G->vr_agt_grunt = Ent (t90);
			I (OFS_RETURN) = qc::VR_AKNT_Name ().id ();
			bi::sprintf (QS ("%s on: armed (%g), kind %g, model %s, a sword (%g)"),
			             F (OFS_RETURN),
			             E (g_)->vr_ag,
			             E (g_)->vr_ag_kind,
			             E (g_)->model.bits (),
			             E (g_)->vr_ag_wid);
			t0 = E (g_)->vr_ag;
			t1 = F (OFS_RETURN);
			t2 = QI (t0 != 0.0f);
			if (t2)
			{
				t2 = QI (E (g_)->vr_ag_kind);
				float ternary_77503 = qc::VR_AKNT_Dk () != 0.0f ? qk::VR_AM_DKNIGHT : qk::VR_AM_KNIGHT;
				t2 = QI (QF (t2) == ternary_77503);
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				t2 = E (g_)->model.id ();
				int ternary_77504 = qc::VR_AKNT_Dk () != 0.0f ? QS ("progs/vrhknight.mdl").id ()
				                                              : QS ("progs/vrknight.mdl").id ();
				t2 = QI (QCPP_SEQ (t2, ternary_77504));
			}
			// g.vr_ag_wid == WID_SWORD && g.vr_ag_prop != world);
			t0 = t0 && QF (t2) && (E (g_)->vr_ag_wid == 13.0f);
			if (QI (t0))
			{
				t2 = QI (E (g_)->vr_ag_prop != G->world);
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			G->vr_aknt_case = 1.0f;
			G->vr_aknt_t0 = G->time;
			G->vr_agt_step = 1.0f;
		}
		return;
	}
	if (G->vr_aknt_case == 1.0f)
	{
		if (t < 0.5f)
		{
			// (its pose sent, its sword placed)
			return;
		}
		if (E (g_)->vr_ag_prop)
		{
			glm::vec3 v0 = E (E (g_)->vr_ag_prop)->origin;
			ternary_77506 = qbi::vlen (v0 - qc::VR_AM_Hand (Ent (g_)));
		}
		else
		{
			ternary_77506 = 999.0f;
		}
		float d = ternary_77506;
		bi::sprintf (QS ("knight spawn: its sword %.1f from its hand"), d);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (d < 16.0f));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		Ent (p).set (&qfields::health, 1000.0f);
		G->vr_aknt_hp = E (p)->health;
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_aknt_case = 2.0f;
		G->vr_aknt_t0 = G->time;
		return;
	}
	if (G->vr_aknt_case == 2.0f)
	{
		if ((E (p)->health < G->vr_aknt_hp) || (t > 15.0f))
		{
			// t > 15 ? " (timed out)" : "", g.vr_ag_wid), p.health < vr_aknt_hp && g.vr_ag_wid == WID_SWORD);
			bi::sprintf (QS ("knight swing: hurt you %g in %.1f s%s, holding %g"),
			             G->vr_aknt_hp - E (p)->health,
			             t,
			             t > 15.0f ? QS (" (timed out)").id () : QS ("").id (),
			             E (g_)->vr_ag_wid);
			t0 = E (p)->health < G->vr_aknt_hp;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = QI (E (g_)->vr_ag_wid == 13.0f);
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			if (qc::VR_AKNT_Dk () != 0.0f)
			{
				glm::vec3 dir = qbi::normalize (E (g_)->origin - E (p)->origin);
				dir.z = 0.0f;
				bi::traceline (E (g_)->origin, E (g_)->origin + (dir * 360.0f), 1.0f, Ent (g_));
				bi::setorigin (Ent (g_), G->trace_endpos - (dir * 32.0f));
				bi::vectoyaw (E (p)->origin - E (g_)->origin);
				QSETF (g_, fld::angles_y, 740309, F (OFS_RETURN));
				Ent (p).set (&qfields::health, 1000.0f);
				G->vr_aknt_case = 6.0f;
				G->vr_aknt_t0 = G->time;
				return;
			}
			qc::VR_AKNT_Disarm (Ent (g_));
		}
		return;
	}
	if (G->vr_aknt_case == 6.0f)
	{
		if ((qc::VR_AKNT_Spells (Ent (g_)) > 0.0f) || (t > 15.0f))
		{
			F (OFS_RETURN) = qc::VR_AKNT_Spells (Ent (g_));
			t0 = F (OFS_RETURN);
			t2 = QI (qbi::vlen (E (g_)->origin - E (p)->origin));
			bi::sprintf (QS ("death knight spell: cast %g fireballs at %.0f in %.1f s%s, holding %g"),
			             t0,
			             t2,
			             t,
			             t > 15.0f ? QS (" (timed out)").id () : QS ("").id (),
			             E (g_)->vr_ag_wid);
			t0 = F (OFS_RETURN);
			t1 = (qc::VR_AKNT_Spells (Ent (g_)) > 0.0f) && (E (g_)->vr_ag_wid == WID_SWORD);
			if (QI (t1))
			{
				t2 = QI (E (g_)->vr_ag_prop != G->world);
			}
			qc::VR_AGT_Check (Str (QI (t0)), float (t1 && QF (t2)));
			glm::vec3 mid = E (g_)->origin + ((E (g_)->mins + E (g_)->maxs) * 0.5f);
			glm::vec3 tw = E (p)->origin - E (g_)->origin;
			tw.z = 0.0f;
			float ahead = qdot (G->vr_am_cast_org - mid, qbi::normalize (tw));
			float out = qvne (G->vr_am_cast_grip, glm::vec3 (0.0f, 0.0f, 0.0f))
			                ? qbi::vlen (G->vr_am_cast_org - G->vr_am_cast_grip)
			                : 0.0f;
			bi::sprintf (QS ("death knight spell from his off hand's palm: by %g, %.1f from his shoulder, %.1f ahead of his middle, %g fireballs"),
			             G->vr_am_cast_by,
			             out,
			             ahead,
			             G->vr_am_cast_shots);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
			                  float ((G->vr_am_casts > 0.0f) && (G->vr_am_cast_by == 4.0f) && (out > 8.0f) &&
			                         (ahead > 8.0f)));
			qc::VR_AKNT_Disarm (Ent (g_));
		}
		return;
	}
	if (G->vr_aknt_case == 3.0f)
	{
		if (E (g_)->vr_ag_prop.bits () || (t > 15.0f))
		{
			bi::sprintf (QS ("knight re-arm: took up %g in %.1f s%s"),
			             E (g_)->vr_ag_wid,
			             t,
			             t > 15.0f ? QS (" (timed out)").id () : QS ("").id ());
			// g.vr_ag_wid == WID_SWORD);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_wid == 13.0f));
			// (dies, not gibbed)
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 10.0f);
			G->vr_aknt_case = 4.0f;
			G->vr_aknt_t0 = G->time;
		}
		return;
	}
	if (G->vr_aknt_case == 4.0f)
	{
		if ((E (g_)->health > 0.0f) && (t < 5.0f))
		{
			// (its armour, rolled by the skill, took some of the blow)
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 10.0f);
			G->vr_aknt_t0 = G->time;
			return;
		}
		if (t < 0.300000012f)
		{
			if (E (g_)->health > 0.0f)
			{
				qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 10.0f);
			}
			return;
		}
		F (OFS_RETURN) = qc::VR_AKNT_Lying (E (g_)->origin);
		bi::sprintf (QS ("knight death: its sword fell once (%g lying), dead (%g)"), F (OFS_RETURN), E (g_)->health);
		t0 = F (OFS_RETURN);
		t1 = qc::VR_AKNT_Lying (E (g_)->origin) == 1.0f;
		if (QI (t1))
		{
			t2 = QI (E (g_)->health <= 0.0f);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && QF (t2)));
		if (qc::VR_AKNT_Lying (E (g_)->origin) != 1.0f)
		{
			RadiusList inRange (E (g_)->origin, 300.0f);
			int e = inRange.next ();
			while (frame.turn () && e)
			{
				F (OFS_RETURN) = qbi::vlen (E (e)->origin - E (g_)->origin);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (QS ("  near: %s %s %.0f"), E (e)->classname.bits (), E (e)->model.bits (), F (OFS_RETURN))
				        .bits ())));
				e = inRange.next ();
			}
		}
		if (qc::VR_AKNT_Dk () != 0.0f)
		{
			float er = G->enemy_range;
			G->enemy_range = qk::RANGE_MID;
			float cd = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agdknight_cast_cooldown));
			float least = 999999.0f;
			float most = -1.0f;
			float early = 0.0f;
			float k = 0.0f;
			while (frame.turn () && (k < 500.0f))
			{
				Ent (g_).set (&qfields::vr_ag_cast_ready, 0.0f);
				early = early + qc::VR_AM_GunCasts (Ent (g_));
				least = qbi::min_ (least, E (g_)->vr_ag_cast_ready - G->time);
				most = qbi::max_ (most, E (g_)->vr_ag_cast_ready - G->time);
				k = k + 1.0f;
			}
			bi::sprintf (QS ("death knight with a gun: a fresh one's first cast %.2f..%.2f s off (cooldown %g), cast at once %g of 500"),
			             least,
			             most,
			             cd,
			             early);
			t1 = F (OFS_RETURN);
			t0 = (least >= 0.0f) && (most <= cd) && (least < (0.100000001f * cd)) && (most > (0.899999976f * cd));
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && (early <= 5.0f)));
			Ent (g_).set (&qfields::vr_ag_cast_ready, G->time);
			float now = qc::VR_AM_GunCasts (Ent (g_));
			float again = qc::VR_AM_GunCasts (Ent (g_));
			t0 = bi::sprintf (QS ("death knight with a gun: ready he casts (%g), then fires the gun (%g), %.2f s to his next"),
			                  now,
			                  again,
			                  E (g_)->vr_ag_cast_ready - G->time)
			         .bits ();
			t1 = now && (!again);
			if (QI (t1))
			{
				t2 = QI (qbi::fabs ((E (g_)->vr_ag_cast_ready - G->time) - cd) < 0.00999999978f);
			}
			qc::VR_AGT_Check (Str (QI (t0)), float (t1 && QF (t2)));
			G->enemy_range = er;
		}
		qc::VR_AGT_ClearWeapons ();
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::setorigin (Ent (p), G->vr_aknt_home);
		t0 = qc::VR_AKNT_Flag ().bits ();
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos (G->vr_aknt_flag0).bits ())));
		G->vr_aknt_case = 0.0f;
		G->vr_agt_step = 0.0f;
		G->vr_agt_grunt = G->world;
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedknight_test.qc:302
void VR_KMT_TargetUse ()
{
	QCPP_FN (VR_KMT_TargetUse);
	G->vr_kmt_fired = G->vr_kmt_fired + 1.0f;
	game::self ().set (&qfields::use, E (G->vr_kmt_keep)->use);
	QCALLD (E (G->self)->use);
}

// vr_armedknight_test.qc:308
float VR_KMT_IsKnight (Ent e)
{
	QCPP_FN (VR_KMT_IsKnight);
	// float(entity e) VR_KMT_IsKnight = { return e.classname == "monster_knight" || e.classname == "monster_hell_knight"; };
	return QCPP_SEQ (E (e)->classname, QS ("monster_knight")) || QCPP_SEQ (E (e)->classname, QS ("monster_hell_knight"));
}

// vr_armedknight_test.qc:309
float VR_KMT_Armed (Ent e)
{
	QCPP_FN (VR_KMT_Armed);
	float ternary;
	// float(entity e) VR_KMT_Armed = { return e.vr_ag ? TRUE : FALSE; };
	if (E (e)->vr_ag != 0.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_armedknight_test.qc:312
float VR_KMT_ExpectArmed (Ent e)
{
	QCPP_FN (VR_KMT_ExpectArmed);
	int t0 = QI (!qbi::cvar_hget (
	    QCPP_SEQ (E (e)->classname, QS ("monster_knight")) ? G->cvarh_vr_agknight : G->cvarh_vr_agdknight));
	float t1 = E (e)->vr_mg3_infected;
	if (QF (t0) || t1 || !qc::VR_AGR_InScope () || qc::VR_AGR_ADVariant (e))
	{
		return 0.0f;
	}
	// return VR_OtherFlags() || !(e.spawnflags & (2 | SPAWNFLAG_TRIGGER_SPAWN | SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE));
	return qc::VR_OtherFlags () || !(float)((int)E (e)->spawnflags & (int)49154.0f);
}

// vr_armedknight_test.qc:322
void VR_KMT_Census (float t)
{
	QCPP_FN (VR_KMT_Census);
	float kn = 0.0f;
	float dk = 0.0f;
	float armed = 0.0f;
	float kept = 0.0f;
	float deferred = 0.0f;
	float wrong = 0.0f;
	float notsword = 0.0f;
	float packs = 0.0f;
	float guns = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		// (MG's authored bodies wear the names too: vr_mg_corpses.qc)
		if (qc::VR_KMT_IsKnight (Ent (e)) && !E (e)->vr_corpse_placed)
		{
			if (QCPP_SEQ (E (e)->classname, QS ("monster_knight")))
			{
				kn = kn + 1.0f;
			}
			else
			{
				dk = dk + 1.0f;
			}
			if (E (e)->vr_ag != 0.0f)
			{
				armed = armed + 1.0f;
			}
			else
			{
				kept = kept + 1.0f;
			}
			if (E (e)->MG_deferred != 0.0f)
			{
				deferred = deferred + 1.0f;
			}
			float t0 = qc::VR_KMT_Armed (Ent (e));
			if (t0 != (t == 208.0f ? 0.0f : qc::VR_KMT_ExpectArmed (Ent (e))))
			{
				wrong = wrong + 1.0f;
				bi::bprint (bi::sprintf (QS ("knightmap: wrong: %s at %v health %g dead %g flags %g model %s\n"),
				                         E (e)->classname.bits (),
				                         E (e)->origin,
				                         E (e)->health,
				                         E (e)->deadflag,
				                         E (e)->spawnflags,
				                         E (e)->model.bits ()));
			}
			if (E (e)->vr_ag != 0.0f)
			{
				if ((E (e)->vr_ag_wid != WID_SWORD) || QCPP_ENOT (E (e)->vr_ag_prop) || E (e)->vr_ag_prop2.bits ())
				{
					notsword = notsword + 1.0f;
				}
				if (E (e)->vr_wp_pack)
				{
					packs = packs + 1.0f;
				}
				// if(VR_AM_Takes(e, WID_SHOTGUN)) { guns = guns + 1; }
				if (qc::VR_AM_Takes (Ent (e), 4.0f) != 0.0f)
				{
					guns = guns + 1.0f;
				}
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	F (OFS_RETURN) = qc::VR_OtherFlags ();
	bi::bprint (bi::sprintf (QS ("knightmap: %s otherflags %g"), G->mapname, F (OFS_RETURN)));
	bi::bprint (bi::sprintf (QS (" monsters %g knights %g dknights %g"), G->total_monsters, kn, dk));
	bi::bprint (bi::sprintf (QS (" armed %g plain %g deferred %g wrong %g\n"), armed, kept, deferred, wrong));
	bi::sprintf (QS ("%s: armed by the rule (%g armed, %g plain, %g wrong), swords alone (%g not), no pack (%g), no gun taken (%g)"),
	             G->mapname,
	             armed,
	             kept,
	             wrong,
	             notsword,
	             packs,
	             guns);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
	                  float ((wrong == 0.0f) && (notsword == 0.0f) && (packs == 0.0f) && (guns == 0.0f)));
}

// vr_armedknight_test.qc:364
Ent VR_KMT_SpawnArmed (float dk, float w, glm::vec3 at)
{
	QCPP_FN (VR_KMT_SpawnArmed);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	game::self ().set (&qfields::weapon, w);
	if (dk != 0.0f)
	{
		qc::monster_vr_hknight ();
	}
	else
	{
		qc::monster_vr_knight ();
	}
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_armedknight_test.qc:377
Ent VR_KMT_TargetKnight (float armed)
{
	QCPP_FN (VR_KMT_TargetKnight);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = qc::VR_KMT_IsKnight (Ent (e));
		float t1 = (t0 != 0.0f) && (qc::VR_KMT_Armed (Ent (e)) == armed);
		if (t0 && t1 && (E (e)->health > 0.0f) && !E (e)->MG_deferred && QCPP_SNE (E (e)->target, QS ("")))
		{
			int t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			if (QF (t) && E (t)->use.bits () && QCPP_SNE (E (t)->classname, QS ("path_corner")))
			{
				return Ent (e);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return G->world;
}

// vr_armedknight_test.qc:396
Ent VR_KMT_Deferred ()
{
	QCPP_FN (VR_KMT_Deferred);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (qc::VR_KMT_IsKnight (Ent (e)) && E (e)->vr_ag && E (e)->MG_deferred && (E (e)->health > 0.0f))
		{
			return Ent (e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return G->world;
}

// vr_armedknight_test.qc:411
Ent VR_KMT_Nearest ()
{
	QCPP_FN (VR_KMT_Nearest);
	int best = G->world.ofs ();
	float d = 99999.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((qc::VR_KMT_IsKnight (Ent (e)) && E (e)->vr_ag && (E (e)->health > 0.0f)) && !E (e)->MG_deferred &&
		    E (e)->vr_ag_prop.bits () && (qbi::vlen (E (e)->origin - E (G->vr_agt_player)->origin) < d))
		{
			best = e;
			d = qbi::vlen (E (e)->origin - E (G->vr_agt_player)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return Ent (best);
}

// vr_armedknight_test.qc:429
Ent VR_KMT_Lying (float w, glm::vec3 at)
{
	QCPP_FN (VR_KMT_Lying);
	int best = G->world.ofs ();
	float d = 99999.0f;
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->weapon == w && qbi::vlen (E (e)->origin - at) < d)
		{
			best = e;
			d = qbi::vlen (E (e)->origin - at);
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return Ent (best);
}

// vr_armedknight_test.qc:448
void VR_KMT_OnlyGuns ()
{
	QCPP_FN (VR_KMT_OnlyGuns);
	int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		int n = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
		if (E (e)->weapon != WID_SHOTGUN)
		{
			bi::remove (Ent (e));
		}
		e = n;
	}
}

// vr_armedknight_test.qc:463
void VR_KMT_Rest ()
{
	QCPP_FN (VR_KMT_Rest);
	float t91, t93;
	int t2 = I (77507); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * 220.0f), 1.0f, Ent (p));
	glm::vec3 at = G->trace_endpos - (G->v_forward * 48.0f);
	int g_ = qc::VR_KMT_SpawnArmed (0.0f, WID_SHOTGUN, at + (G->v_right * 40.0f)).ofs ();
	float t0 = E (g_)->vr_wp_pack != G->world;
	float t1 = qc::VR_AM_Takes (Ent (g_), WID_SHOTGUN);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup);
	bi::sprintf (QS ("a knight spawned with a shotgun holds it (%g), wears the pack (%g), takes guns up (%g) with the setting %g"),
	             E (g_)->vr_ag_wid,
	             t0,
	             t1,
	             F (OFS_RETURN));
	// g.vr_ag_wid == WID_SHOTGUN && (g.vr_wp_pack != world || MG3_Campaign()) && VR_AM_Takes(g, WID_SHOTGUN));
	t0 = E (g_)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = QI ((E (g_)->vr_wp_pack != G->world) || qc::MG3_Campaign ());
	}
	t0 = t0 && QF (t2);
	if (QI (t0))
	{
		t91 = qc::VR_AM_Takes (Ent (g_), 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t91));
	G->vr_kmt_gun1 = Ent (g_);
	// (the map's own may fight them meanwhile: an Arcane Dimensions room's did)
	Ent (g_).set (&qfields::health, 2000.0f);
	g_ = qc::VR_KMT_SpawnArmed (1.0f, WID_SHOTGUN, at - (G->v_right * 40.0f)).ofs ();
	t0 = E (g_)->vr_wp_pack != G->world;
	t1 = qc::VR_AM_Takes (Ent (g_), WID_SHOTGUN);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup);
	bi::sprintf (QS ("a death knight spawned with a shotgun holds it (%g), wears the pack (%g), takes guns up (%g) with the setting %g"),
	             E (g_)->vr_ag_wid,
	             t0,
	             t1,
	             F (OFS_RETURN));
	// g.vr_ag_wid == WID_SHOTGUN && (g.vr_wp_pack != world || MG3_Campaign()) && VR_AM_Takes(g, WID_SHOTGUN));
	t0 = E (g_)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = QI ((E (g_)->vr_wp_pack != G->world) || qc::MG3_Campaign ());
	}
	t0 = t0 && QF (t2);
	if (QI (t0))
	{
		t93 = qc::VR_AM_Takes (Ent (g_), 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t93));
	G->vr_kmt_gun2 = Ent (g_);
	Ent (g_).set (&qfields::health, 2000.0f);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 0.0f, 512.0f));
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (qk::AR_SP_KNIGHT).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	G->vr_ar_hold_roll = 1.0f;
	qc::VR_ARENA_CallSpawn (qk::AR_SP_KNIGHT);
	G->vr_ar_hold_roll = 0.0f;
	bi::sprintf (QS ("an arena wave's knight: armed %g, holds %g (the sword)"), E (G->self)->vr_ag, E (G->self)->vr_ag_wid);
	// self.vr_ag && self.vr_ag_wid == WID_SWORD);
	t0 = E (G->self)->vr_ag;
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (t0 != 0.0f) && (E (G->self)->vr_ag_wid == 13.0f)));
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 96.0f, 512.0f));
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (qk::AR_SP_HKNIGHT).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	G->vr_ar_hold_roll = 1.0f;
	qc::VR_ARENA_CallSpawn (qk::AR_SP_HKNIGHT);
	G->vr_ar_hold_roll = 0.0f;
	bi::sprintf (QS ("an arena wave's death knight: armed %g, holds %g (the sword)"),
	             E (G->self)->vr_ag,
	             E (G->self)->vr_ag_wid);
	// self.vr_ag && self.vr_ag_wid == WID_SWORD);
	t0 = E (G->self)->vr_ag;
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (t0 != 0.0f) && (E (G->self)->vr_ag_wid == 13.0f)));
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 192.0f, 512.0f));
	int t94 = qc::VR_ARENA_ClassName (qk::AR_SP_AKNIGHT).id ();
	game::self ().set (&qfields::classname, game::Str (t94));
	game::self ().set (&qfields::weapon, WID_SHOTGUN);
	G->vr_ar_hold_roll = 1.0f;
	qc::VR_ARENA_CallSpawn (qk::AR_SP_AKNIGHT);
	G->vr_ar_hold_roll = 0.0f;
	F (OFS_RETURN) = qc::VR_AM_Takes (G->self, WID_SHOTGUN);
	bi::sprintf (QS ("a wave's armed knight given a shotgun: holds %g, takes guns up (%g)"),
	             E (G->self)->vr_ag_wid,
	             F (OFS_RETURN));
	// self.vr_ag_wid == WID_SHOTGUN && VR_AM_Takes(self, WID_SHOTGUN));
	t0 = E (G->self)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AM_Takes (G->self, 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 288.0f, 512.0f));
	int t95 = qc::VR_ARENA_ClassName (qk::AR_SP_ADKNIGHT).id ();
	game::self ().set (&qfields::classname, game::Str (t95));
	game::self ().set (&qfields::weapon, WID_SHOTGUN);
	G->vr_ar_hold_roll = 1.0f;
	qc::VR_ARENA_CallSpawn (qk::AR_SP_ADKNIGHT);
	G->vr_ar_hold_roll = 0.0f;
	F (OFS_RETURN) = qc::VR_AM_Takes (G->self, WID_SHOTGUN);
	bi::sprintf (QS ("a wave's armed death knight given a shotgun: holds %g, takes guns up (%g)"),
	             E (G->self)->vr_ag_wid,
	             F (OFS_RETURN));
	// self.vr_ag_wid == WID_SHOTGUN && VR_AM_Takes(self, WID_SHOTGUN));
	t0 = E (G->self)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AM_Takes (G->self, 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	G->self = Ent (oldself);
	G->vr_kmt_k = qc::VR_KMT_SpawnArmed (0.0f, 0.0f, at);
	G->vr_kmt_h = qc::VR_KMT_SpawnArmed (0.0f, 0.0f, at + (G->v_forward * 40.0f));
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at + (G->v_right * 80.0f));
	game::self ().set (&qfields::classname, QS ("monster_ogre"));
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::monster_ogre (game::self ());
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->vr_kmt_t = G->self;
	G->self = Ent (oldself);
}

// vr_armedknight_test.qc:532
void VR_KMT_Infight ()
{
	QCPP_FN (VR_KMT_Infight);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	int k1 = G->vr_kmt_k.ofs ();
	int k2 = G->vr_kmt_h.ofs ();
	int ogre = G->vr_kmt_t.ofs ();
	qc::T_Damage (Ent (k1), Ent (k2), Ent (k2), 1.0f);
	bi::sprintf (QS ("infighting: hurt by a knight, a knight stays off it (%g, enemy %s)"),
	             E (k1)->health,
	             E (E (k1)->enemy)->classname.bits ());
	int t0 = QI (E (k1)->enemy.ofs () != k2);
	float t1 = F (OFS_RETURN);
	if (t0)
	{
		t2 = E (k1)->health < 75.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (QF (t0) && t2));
	qc::T_Damage (Ent (k1), Ent (ogre), Ent (ogre), 1.0f);
	bi::sprintf (QS ("infighting: hurt by an ogre, a knight turns on it (enemy %s)"), E (E (k1)->enemy)->classname.bits ());
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (k1)->enemy.ofs () == ogre));
	F (OFS_RETURN) = qc::VR_AM_Takes (Ent (k2), WID_SHOTGUN);
	bi::sprintf (QS ("a knight spawned with its sword takes no gun up (%g)"), F (OFS_RETURN));
	t0 = QI (F (OFS_RETURN));
	qc::VR_AGT_Check (Str (t0), !qc::VR_AM_Takes (Ent (k2), WID_SHOTGUN));
	// (gone, with what they hold: nothing else to take up below)
	qc::VR_AGT_Remove (Ent (k1));
	qc::VR_AGT_Remove (Ent (k2));
	bi::remove (Ent (ogre));
}

// vr_armedknight_test.qc:549
void VR_KMT_DisarmGun (Ent g_)
{
	QCPP_FN (VR_KMT_DisarmGun);
	qc::VR_AGT_Hunt (g_);
	G->vr_agt_player.set (&qfields::flags, (float)((int)E (G->vr_agt_player)->flags | (int)qk::FL_NOTARGET));
	g_.set (&qfields::enemy, G->world);
	bi::makevectors (E (g_)->angles);
	qc::VR_AG_Disarm (g_, G->v_right, 120.0f, QS ("test 206"));
	qc::VR_KMT_OnlyGuns ();
}

// vr_armedknight_test.qc:559
void VR_KMT_Frame (float t)
{
	QCPP_FN (VR_KMT_Frame);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I (77515); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	float dt = G->time - G->vr_kmt_t0;
	if (G->vr_kmt_step == 0.0f)
	{
		qc::VR_KMT_Census (t);
		if (t == 207.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		G->vr_kmt_k = qc::VR_KMT_TargetKnight (float (t == 206.0f));
		if (!G->vr_kmt_k)
		{
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (QS ("%s: none with a target that is no path: the kill not run"), G->mapname).bits ())));
			G->vr_kmt_step = 2.0f;
			G->vr_kmt_t0 = G->time;
			return;
		}
		G->vr_kmt_t = Ent (bi::find (G->world, fld::targetname, E (G->vr_kmt_k)->target).ofs ());
		G->vr_kmt_keep = Ent (bi::spawn ().ofs ());
		G->vr_kmt_keep.set (&qfields::use, E (G->vr_kmt_t)->use);
		G->vr_kmt_t.set (&qfields::use, game::Fn (fnum::VR_KMT_TargetUse));
		G->vr_kmt_fired = 0.0f;
		G->vr_kmt_state0 = E (G->vr_kmt_t)->state;
		G->vr_kmt_killed = G->killed_monsters;
		G->vr_kmt_k.set (&qfields::health, 1.0f);
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_step = 1.0f;
		return;
	}
	if (G->vr_kmt_step == 1.0f)
	{
		if ((E (G->vr_kmt_k)->health > 0.0f) && (dt < 5.0f))
		{
			// (its armour may take some)
			qc::T_Damage (G->vr_kmt_k, Ent (p), Ent (p), 30.0f);
			return;
		}
		if ((!G->vr_kmt_fired) && (dt < 5.0f))
		{
			// (its target's use, a delay on it)
			return;
		}
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("%s (armed %g) with target %s killed; its %s, state %g -> %g"),
		                 E (G->vr_kmt_k)->classname.bits (),
		                 E (G->vr_kmt_k)->vr_ag,
		                 E (G->vr_kmt_t)->targetname.bits (),
		                 E (G->vr_kmt_t)->classname.bits (),
		                 G->vr_kmt_state0,
		                 E (G->vr_kmt_t)->state)
		        .bits ())));
		bi::sprintf (QS ("the kill: counted (%g -> %g), its target used (%g times), a door moved"),
		             G->vr_kmt_killed,
		             G->killed_monsters,
		             G->vr_kmt_fired);
		t1 = QI (F (OFS_RETURN));
		t0 = (G->killed_monsters == (G->vr_kmt_killed + 1.0f)) && float (G->vr_kmt_fired >= 1.0f);
		if (QI (t0))
		{
			t2 = QCPP_SNE (E (G->vr_kmt_t)->classname, QS ("func_door")) || (E (G->vr_kmt_t)->state != G->vr_kmt_state0);
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		if (t == 208.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		G->vr_kmt_step = 2.0f;
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_k = G->world;
		return;
	}
	// (and 8: a deferred one woken first)
	if (G->vr_kmt_step == 2.0f)
	{
		if (t == 208.0f)
		{
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		G->vr_kmt_k = qc::VR_KMT_Deferred ();
		if (G->vr_kmt_k)
		{
			{
				const SelfScope selfScope (G->vr_kmt_k);
				G->activator = Ent (p);
				QCALLD (E (G->self)->use);
			}
			G->vr_kmt_t0 = G->time;
			G->vr_kmt_step = 8.0f;
			return;
		}
		G->vr_kmt_step = 9.0f;
		return;
	}
	if (G->vr_kmt_step == 8.0f)
	{
		t0 = dt < 1.0f;
		if (QI (t0))
		{
			t1 = QI ((float)((int)E (G->vr_kmt_k)->flags & (int)qk::FL_MONSTER));
			t2 = (QF (t1) != 0.0f) && (E (G->vr_kmt_k)->takedamage != qk::DAMAGE_NO);
			t1 = QI (!(QF (t1) && t2));
		}
		if (t0 && QF (t1))
		{
			return;
		}
		int ternary = E (G->vr_kmt_k)->vr_ag_prop ? E (E (G->vr_kmt_k)->vr_ag_prop)->model.id () : QS ("none").id ();
		bi::sprintf (QS ("woken by its trigger: %s, model %s, its sword's model %s, takes damage %g"),
		             E (G->vr_kmt_k)->classname.bits (),
		             E (G->vr_kmt_k)->model.bits (),
		             ternary,
		             E (G->vr_kmt_k)->takedamage);
		t0 = !E (G->vr_kmt_k)->MG_deferred;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_SEQ (bi::substring (E (G->vr_kmt_k)->model, 0.0f, 8.0f).id (), QS ("progs/vr"));
		}
		t0 = t0 && t2 && E (G->vr_kmt_k)->vr_ag_prop.bits () && QCPP_SNE (E (E (G->vr_kmt_k)->vr_ag_prop)->model, QS (""));
		if (QI (t0))
		{
			t2 = E (G->vr_kmt_k)->takedamage != qk::DAMAGE_NO;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		G->vr_kmt_step = 9.0f;
		return;
	}
	if (G->vr_kmt_step == 9.0f)
	{
		G->vr_kmt_k = qc::VR_KMT_Nearest ();
		if (!G->vr_kmt_k)
		{
			qc::VR_AGT_Check (QS ("a knight to try: none armed on this map"), 0.0f);
			G->vr_kmt_step = 6.0f;
			return;
		}
		bi::makevectors (E (G->vr_kmt_k)->angles);
		bi::traceline (E (G->vr_kmt_k)->origin, E (G->vr_kmt_k)->origin + (G->v_forward * 64.0f), 1.0f, G->vr_kmt_k);
		G->vr_kmt_h = qc::VR_KMT_SpawnArmed (0.0f, WID_SHOTGUN, G->trace_endpos - (G->v_forward * 24.0f));
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_step = 3.0f;
		return;
	}
	if (G->vr_kmt_step == 3.0f)
	{
		if (dt < 0.300000012f)
		{
			// (its prop placed)
			return;
		}
		if (E (G->vr_kmt_h)->health > 0.0f)
		{
			qc::T_Damage (G->vr_kmt_h, Ent (p), Ent (p), 5000.0f);
		}
		if (QCPP_ENOT (qc::VR_KMT_Lying (WID_SHOTGUN, E (G->vr_kmt_k)->origin)) && (dt < 5.0f))
		{
			return;
		}
		qc::VR_AGT_Hunt (G->vr_kmt_k);
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_kmt_k.set (&qfields::enemy, G->world);
		bi::makevectors (E (G->vr_kmt_k)->angles);
		qc::VR_AG_Disarm (G->vr_kmt_k, G->v_right, 120.0f, QS ("test 206"));
		qc::VR_KMT_OnlyGuns ();
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_step = 4.0f;
		return;
	}
	if (G->vr_kmt_step == 4.0f)
	{
		if ((dt < 8.0f) && QCPP_ENOT (E (G->vr_kmt_k)->vr_ag_prop))
		{
			return;
		}
		int lies = qc::VR_KMT_Lying (WID_SHOTGUN, E (G->vr_kmt_k)->origin).ofs ();
		float ternary_77505 = lies ? qbi::vlen (E (lies)->origin - E (G->vr_kmt_k)->origin) : -1.0f;
		bi::sprintf (QS ("a map's knight, disarmed, leaves the gun %.0f away for %.1f s (%g pickups, holds %s)"),
		             ternary_77505,
		             dt,
		             E (G->vr_kmt_k)->vr_ag_pickups,
		             E (G->vr_kmt_k)->vr_ag_prop ? E (E (G->vr_kmt_k)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
		t0 = lies != G->world.ofs ();
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (G->vr_kmt_k)->vr_ag_prop);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (G->vr_kmt_k)->vr_ag_pickups == 0.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		bi::cvar_set (QS ("vr_agknight_ranged_pickup"), QS ("1"));
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_step = 5.0f;
		return;
	}
	if (G->vr_kmt_step == 5.0f)
	{
		if ((QCPP_ENOT (E (G->vr_kmt_k)->vr_ag_prop) || (E (G->vr_kmt_k)->vr_ag_pickups < 1.0f)) && (dt < 20.0f))
		{
			return;
		}
		bi::sprintf (QS ("control: with vr_agknight_ranged_pickup 1 it takes it in %.1f s (%g pickups, holds %s)"),
		             dt,
		             E (G->vr_kmt_k)->vr_ag_pickups,
		             E (G->vr_kmt_k)->vr_ag_prop ? E (E (G->vr_kmt_k)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
		// vr_kmt_k.vr_ag_pickups >= 1 && vr_kmt_k.vr_ag_wid == WID_SHOTGUN);
		t0 = E (G->vr_kmt_k)->vr_ag_pickups >= 1.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (G->vr_kmt_k)->vr_ag_wid == 4.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		bi::cvar_set (QS ("vr_agknight_ranged_pickup"), QS ("0"));
		G->vr_kmt_step = 6.0f;
		return;
	}
	if (G->vr_kmt_step == 6.0f)
	{
		qc::VR_KMT_Rest ();
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_step = 7.0f;
		return;
	}
	t1 = QI (dt < 3.0f);
	t0 = (G->vr_kmt_step == 7.0f) && QF (t1);
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (G->vr_kmt_k)->flags & (int)qk::FL_MONSTER));
		t2 = (QF (t1) != 0.0f) && (E (G->vr_kmt_k)->takedamage != qk::DAMAGE_NO);
		t1 = QI (QF (t1) && t2);
		if (t1)
		{
			t2 = (float)((int)E (G->vr_kmt_t)->flags & (int)qk::FL_MONSTER);
		}
		t1 = QI (QF (t1) && t2);
		if (t1)
		{
			t2 = (float)((int)E (G->vr_kmt_gun1)->flags & (int)qk::FL_MONSTER);
		}
		t1 = QI (QF (t1) && t2);
		if (t1)
		{
			t2 = (float)((int)E (G->vr_kmt_gun2)->flags & (int)qk::FL_MONSTER);
		}
		t1 = QI (!(QF (t1) && t2));
	}
	if (t0 && QF (t1))
	{
		return;
	}
	if (G->vr_kmt_step == 7.0f)
	{
		qc::VR_KMT_Infight ();
		qc::VR_KMT_DisarmGun (G->vr_kmt_gun1);
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_step = 10.0f;
		return;
	}
	if (G->vr_kmt_step == 10.0f)
	{
		if ((QCPP_ENOT (E (G->vr_kmt_gun1)->vr_ag_prop) || (E (G->vr_kmt_gun1)->vr_ag_pickups < 1.0f)) && (dt < 20.0f))
		{
			return;
		}
		t1 = QI (qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup));
		bi::sprintf (QS ("the setting %g: a knight spawned with a shotgun, disarmed, takes it up in %.1f s (%g pickups, holds %s)"),
		             t1,
		             dt,
		             E (G->vr_kmt_gun1)->vr_ag_pickups,
		             E (G->vr_kmt_gun1)->vr_ag_prop ? E (E (G->vr_kmt_gun1)->vr_ag_prop)->netname.id ()
		                                            : QS ("nothing").id ());
		// vr_kmt_gun1.vr_ag_pickups >= 1 && vr_kmt_gun1.vr_ag_wid == WID_SHOTGUN);
		t0 = E (G->vr_kmt_gun1)->vr_ag_pickups >= 1.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (G->vr_kmt_gun1)->vr_ag_wid == 4.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		qc::T_Damage (G->vr_kmt_gun1, Ent (p), Ent (p), 9000.0f);
		qc::VR_KMT_DisarmGun (G->vr_kmt_gun2);
		G->vr_kmt_t0 = G->time;
		G->vr_kmt_step = 11.0f;
		return;
	}
	if ((QCPP_ENOT (E (G->vr_kmt_gun2)->vr_ag_prop) || (E (G->vr_kmt_gun2)->vr_ag_pickups < 1.0f)) && (dt < 20.0f))
	{
		return;
	}
	int lying = qc::VR_KMT_Lying (WID_SHOTGUN, E (G->vr_kmt_gun2)->origin).ofs ();
	// VR_AGT_Print(sprintf("death knight: a shotgun %.0f away (%.0f up), it reaches it %g, seek %s, health %g, frame %g", lying ? vlen(lying.origin - vr_kmt_gun2.orig
	// lying ? lying.origin_z - vr_kmt_gun2.origin_z : 0, lying ? VR_AG_Reachable(vr_kmt_gun2, lying) : 0, vr_kmt_gun2.vr_ag_seek.classname, vr_kmt_gun2.health, vr_kmt
	float ternary_77510 = lying ? qbi::vlen (E (lying)->origin - E (G->vr_kmt_gun2)->origin) : -1.0f;
	float ternary_77511 = lying ? E (lying)->origin.z - E (G->vr_kmt_gun2)->origin.z : 0.0f;
	float ternary_77512 = lying ? qc::VR_AG_Reachable (G->vr_kmt_gun2, Ent (lying)) : 0.0f;
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (QS ("death knight: a shotgun %.0f away (%.0f up), it reaches it %g, seek %s, health %g, frame %g"),
	                 ternary_77510,
	                 ternary_77511,
	                 ternary_77512,
	                 E (E (G->vr_kmt_gun2)->vr_ag_seek)->classname.bits (),
	                 E (G->vr_kmt_gun2)->health,
	                 E (G->vr_kmt_gun2)->frame)
	        .bits ())));
	t1 = QI (qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup));
	bi::sprintf (QS ("the setting %g: a death knight spawned with a shotgun, disarmed, takes a gun up in %.1f s (%g pickups, holds %s)"),
	             t1,
	             dt,
	             E (G->vr_kmt_gun2)->vr_ag_pickups,
	             E (G->vr_kmt_gun2)->vr_ag_prop ? E (E (G->vr_kmt_gun2)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
	// vr_kmt_gun2.vr_ag_pickups >= 1 && vr_kmt_gun2.vr_ag_wid == WID_SHOTGUN);
	t0 = E (G->vr_kmt_gun2)->vr_ag_pickups >= 1.0f;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = E (G->vr_kmt_gun2)->vr_ag_wid == 4.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
