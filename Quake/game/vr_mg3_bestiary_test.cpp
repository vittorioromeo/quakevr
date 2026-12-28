// vr_mg3_bestiary_test.cpp -- the game code of QuakeC's vr_mg3_bestiary_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_zombie.h"
#include "decls/rogue_lavaman.h"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_bestiary_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int flags = 76;
constexpr int angles_y = 20;
constexpr int pain_finished = 476;
constexpr int weapon2 = 125;
constexpr int weapon = 50;
constexpr int model = 29;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_BT_Total = 9294;
constexpr int MG3_BT_Spawn = 9295;
constexpr int MG3_BT_Count = 9296;
constexpr int MG3_BT_TargetUse = 9297;
constexpr int MG3_BT_Target = 9298;
constexpr int MG3_BT_KillSpawns = 9299;
constexpr int MG3_BT_Report = 9300;
constexpr int MG3_BT_Wake = 9301;
constexpr int MG3_BT_GhostSlimeStep = 9303;
constexpr int MG3_BT_MapSacrifices = 9304;
constexpr int MG3_BT_LavaBalls = 9305;
constexpr int MG3_BT_MapLavaStep = 9307;
constexpr int MG3_BT_SuperShamblerStep = 9308;
constexpr int MG3_BT_MapSuperShambler = 9309;
constexpr int MG3_BT_Backpacks = 9310;
constexpr int MG3_BT_Flinches = 9311;
constexpr int MG3_BT_StockStep = 9312;
constexpr int MG3_BestiaryTestFrame = 9313;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int zombie_missile = 6352;
constexpr int mg3_zombie_hang1 = 6424;
constexpr int lavaman_awake = 7539;
constexpr int orb_pain2 = 8693;
constexpr int orb_death4 = 8699;
constexpr int orb_death_touch = 8700;
constexpr int mg3_ghost_touch = 8775;
constexpr int sacrifice_counter_use = 8785;
constexpr int lavaman_force_death = 8797;
constexpr int supsham_smash1 = 8845;
constexpr int supsham_swingl1 = 8858;
constexpr int supsham_magic_b1 = 8893;
constexpr int supsham_die = 8922;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_bestiary_test.qc:31
void MG3_BT_Total ()
{
	QCPP_FN (MG3_BT_Total);
	bi::sprintf (QS ("mg3btest: total %g/%g\n"), G->vr_test_pass, G->vr_test_fail);
	bi::dprint (Str (QI (F (OFS_RETURN))));
	G->mg3bt_step = 0.0f;
}

// vr_mg3_bestiary_test.qc:38
Ent MG3_BT_Spawn (Ent p, float xChoice, float xDist, float xSide, float xUp)
{
	QCPP_FN (MG3_BT_Spawn);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	glm::vec3 v0 = E (p)->origin + (G->v_forward * xDist);
	v0 = v0 + (G->v_right * xSide);
	return qc::VR_Test_Spawn (p, xChoice, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp), -1.0f);
}

// vr_mg3_bestiary_test.qc:45
float MG3_BT_Count (Str xClass)
{
	QCPP_FN (MG3_BT_Count);
	float alive = 0.0f;
	G->mg3bt_n2 = 0.0f;
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->health > 0.0f) || E (e)->MG_deferred)
		{
			alive = alive + 1.0f;
		}
		else
		{
			G->mg3bt_n2 = G->mg3bt_n2 + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	return alive;
}

// vr_mg3_bestiary_test.qc:58
void MG3_BT_TargetUse ()
{
	QCPP_FN (MG3_BT_TargetUse);
	G->mg3bt_used = G->mg3bt_used + 1.0f;
}

// vr_mg3_bestiary_test.qc:60
Ent MG3_BT_Target ()
{
	QCPP_FN (MG3_BT_Target);
	int t = bi::find (G->world, fld::targetname, QS ("mg3bt_target")).ofs ();
	if (!t)
	{
		t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::targetname, QS ("mg3bt_target"));
		Ent (t).set (&qfields::use, game::Fn (fnum::MG3_BT_TargetUse));
	}
	return Ent (t);
}

// vr_mg3_bestiary_test.qc:68
float MG3_BT_KillSpawns (Ent p)
{
	QCPP_FN (MG3_BT_KillSpawns);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("monster_tarbaby")).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), p, p, 500.0f);
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("monster_tarbaby")).ofs ();
	}
	return n;
}

// vr_mg3_bestiary_test.qc:80
void MG3_BT_Report ()
{
	QCPP_FN (MG3_BT_Report);
	float t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	float t90 = qc::MG3_Orb_Available ();
	bi::dprint (bi::sprintf (QS ("mg3btest: report map %s campaign %g mg3 data: orb %g\n"), G->mapname, t0, t90));
	float n = qc::MG3_BT_Count (QS ("monster_orb"));
	bi::dprint (bi::sprintf (QS ("mg3btest: monster_orb %g alive %g dead; monsters %g/%g\n"),
	                         n,
	                         G->mg3bt_n2,
	                         G->killed_monsters,
	                         G->total_monsters));
	n = qc::MG3_BT_Count (QS ("monster_ghost"));
	float sac = qc::MG3_BT_Count (QS ("misc_sacrifice"));
	int ctr = bi::find (G->world, fld::classname, QS ("trigger_sacrifice_counter")).ofs ();
	float slimes = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("monster_tarbaby")).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->mg3_slime > 0.0f)
		{
			slimes = slimes + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("monster_tarbaby")).ofs ();
	}
	bi::dprint (bi::sprintf (QS ("mg3btest: monster_ghost %g; misc_sacrifice %g; counter %s count %g; slimes %g\n"),
	                         n,
	                         sac,
	                         E (ctr)->targetname.bits (),
	                         E (ctr)->count,
	                         slimes));
	float lava = 0.0f;
	float lavamg3 = 0.0f;
	float lavastep = 0.0f;
	e = bi::find (G->world, fld::classname, QS ("monster_lava_man")).ofs ();
	while (frame.turn () && e)
	{
		lava = lava + 1.0f;
		if (E (e)->mg3_lavaman != 0.0f)
		{
			lavamg3 = lavamg3 + 1.0f;
		}
		if (E (e)->movetype == qk::MOVETYPE_STEP)
		{
			lavastep = lavastep + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("monster_lava_man")).ofs ();
	}
	bi::dprint (bi::sprintf (QS ("mg3btest: monster_super_shambler %g alive\n"),
	                         qc::MG3_BT_Count (QS ("monster_super_shambler"))));
	bi::dprint (bi::sprintf (QS ("mg3btest: monster_lava_man %g (MG3's %g, walking %g)\n"), lava, lavamg3, lavastep));
}

// vr_mg3_bestiary_test.qc:100
void MG3_BT_Wake (Ent m, Ent p)
{
	QCPP_FN (MG3_BT_Wake);
	const SelfScope selfScope (m);
	game::self ().set (&qfields::enemy, p);
	qc::FoundTarget (game::self ());
}

// vr_mg3_bestiary_test.qc:109
void MG3_BT_OrbStep ()
{
	QCPP_ENTERF (9302);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	if (G->mg3bt_step == 1.0f)
	{
		qc::VR_Test_Begin (QS ("mg3btest"));
		QSETF (p, fld::flags, 413708, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		float total = G->total_monsters;
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 40.0f, 160.0f, 0.0f, 48.0f);
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, QS ("monster_orb")) &&
		     QCPP_SEQ (E (G->mg3bt_a)->model, QS ("owned/mg3/progs/teleporter_eye_blink.mdl"));
		bi::sprintf (QS ("an orb ahead (%s, %s)"), E (G->mg3bt_a)->classname.bits (), E (G->mg3bt_a)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (G->mg3bt_a)->health == 300.0f) && (G->total_monsters == (total + 1.0f));
		bi::sprintf (QS ("300 health (%g), counted (%g)"), E (G->mg3bt_a)->health, G->total_monsters - total);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (qc::VR_Grapple_MonsterMass (G->mg3bt_a) == 120.0f), QS ("the grapple weighs it 120 kg"));
		qc::VR_Test_Check (qc::VR_Dummy_Available (30.0f), QS ("the training dummy can stand as one (type 30)"));
		G->mg3bt_step = 2.0f;
		G->mg3bt_next = G->time + 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3bt_step == 2.0f)
	{
		t0 = (float)((int)E (G->mg3bt_a)->flags & (int)qk::FL_FLY);
		int t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)E (G->mg3bt_a)->flags & (int)qk::FL_MONSTER));
		}
		qc::VR_Test_Check (float (t0 && QF (t1) && E (G->mg3bt_a)->takedamage), QS ("it flies, a monster, hurt by shots"));
		G->self = G->mg3bt_a;
		bi::vectoyaw (E (G->self)->origin - E (p)->origin);
		QSETF (G->self, fld::angles_y, 413776, F (OFS_RETURN));
		float behind = qc::infront (game::self (), Ent (p));
		bi::vectoyaw (E (p)->origin - E (G->self)->origin);
		QSETF (G->self, fld::angles_y, 413785, F (OFS_RETURN));
		float ahead = qc::infront (game::self (), Ent (p));
		t0 = 90.0f + bi::vectoyaw (E (p)->origin - E (G->self)->origin);
		QSETF (G->self, fld::angles_y, 413795, t0);
		float side = qc::infront (game::self (), Ent (p));
		G->self = Ent (oldself);
		t0 = (behind && ahead) && (!side);
		bi::sprintf (QS ("its eyes: ahead %g, behind %g, aside %g"), ahead, behind, side);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_n = G->mg3_orb_spheres;
		G->mg3bt_n2 = E (p)->health;
		qc::MG3_BT_Wake (G->mg3bt_a, Ent (p));
		G->mg3bt_step = 3.0f;
		G->mg3bt_next = G->time + 6.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3bt_step == 3.0f)
	{
		float fired = G->mg3_orb_spheres - G->mg3bt_n;
		bi::dprint (bi::sprintf (QS ("mg3btest: in 6 s: %g spheres, enemy %s, state %g, frame %g\n"),
		                         fired,
		                         E (E (G->mg3bt_a)->enemy)->classname.bits (),
		                         E (G->mg3bt_a)->attack_state,
		                         E (G->mg3bt_a)->frame));
		t0 = (fired >= 4.0f) && (E (G->mg3bt_a)->enemy.ofs () == p);
		bi::sprintf (QS ("awake, it bursts spheres at you (%g in 6 s)"), fired);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = G->mg3bt_a;
		QSETF (G->self, fld::pain_finished, 413845, 0.0f);
		qc::Orb_Pain (game::self (), Ent (p), 250.0f);
		G->self = Ent (oldself);
		qc::VR_Test_Check (float ((E (G->mg3bt_a)->pain_finished > G->time) &&
		                          (E (G->mg3bt_a)->think == game::Fn (fnum::orb_pain2))),
		                   QS ("a hard hit: its pain (lightning about it)"));
		G->mg3bt_step = 4.0f;
		G->mg3bt_next = G->time + 1.20000005f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3bt_step == 4.0f)
	{
		G->mg3bt_n = G->killed_monsters;
		G->mg3bt_n2 = G->mg3_orb_blowups;
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 1000.0f);
		qc::VR_Test_Check (float ((E (G->mg3bt_a)->health <= 0.0f) && (G->killed_monsters == (G->mg3bt_n + 1.0f))),
		                   QS ("killed, counted once"));
		t0 = !(float)((int)E (G->mg3bt_a)->flags & (int)qk::FL_FLY) && (qbi::vlen (E (G->mg3bt_a)->velocity) > 100.0f) &&
		     qveq (E (G->mg3bt_a)->size, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::sprintf (QS ("flung (%v), falling"), E (G->mg3bt_a)->velocity);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_step = 5.0f;
		G->mg3bt_next = G->time + 8.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3bt_step == 5.0f)
	{
		t0 = (G->mg3_orb_blowups == (G->mg3bt_n2 + 1.0f)) && (G->killed_monsters == (G->mg3bt_n + 1.0f));
		bi::sprintf (QS ("it blew up where it landed (%g), still counted once"), G->mg3_orb_blowups - G->mg3bt_n2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->mg3_orb_blowups == G->mg3bt_n2)
		{
			bi::dprint (bi::sprintf (QS ("mg3btest: the orb's body: model %s at %v velocity %v flags %g touch %g\n"),
			                         E (G->mg3bt_a)->model.bits (),
			                         E (G->mg3bt_a)->origin,
			                         E (G->mg3bt_a)->velocity,
			                         E (G->mg3bt_a)->flags,
			                         float (E (G->mg3bt_a)->touch == game::Fn (fnum::orb_death_touch))));
		}
		if (G->mg3_orb_blowups == G->mg3bt_n2)
		{
			bi::dprint (
			    bi::sprintf (QS ("mg3btest: its think orb_death4 %g, next %g (now %g), frame %g, solid %g, movetype %g\n"),
			                 float (E (G->mg3bt_a)->think == game::Fn (fnum::orb_death4)),
			                 E (G->mg3bt_a)->nextthink,
			                 G->time,
			                 E (G->mg3bt_a)->frame,
			                 E (G->mg3bt_a)->solid,
			                 E (G->mg3bt_a)->movetype));
		}
		if (G->mg3_orb_blowups == G->mg3bt_n2)
		{
			bi::traceline (E (G->mg3bt_a)->origin, E (G->mg3bt_a)->origin - glm::vec3 (0.0f, 0.0f, 8.0f), 0.0f, G->mg3bt_a);
			bi::dprint (bi::sprintf (QS ("mg3btest: below it: %s (solid %g, health %g, model %s) at %g\n"),
			                         E (G->trace_ent)->classname.bits (),
			                         E (G->trace_ent)->solid,
			                         E (G->trace_ent)->health,
			                         E (G->trace_ent)->model.bits (),
			                         G->trace_fraction));
		}
		QSETF (p, fld::flags, 413964, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_BT_Total ();
		QCPP_LEAVE ();
		return;
	}
	QCPP_LEAVE ();
	return;
}

// vr_mg3_bestiary_test.qc:193
void MG3_BT_GhostSlimeStep ()
{
	QCPP_FN (MG3_BT_GhostSlimeStep);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	if (G->mg3bt_step == 10.0f)
	{
		qc::VR_Test_Begin (QS ("mg3btest"));
		QSETF (p, fld::flags, 413983, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		float total = G->total_monsters;
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 42.0f, 96.0f, 0.0f, 0.0f);
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, QS ("monster_ghost")) &&
		     QCPP_SEQ (E (G->mg3bt_a)->model, QS ("progs/player.mdl")) && (E (G->mg3bt_a)->health == 10.0f);
		bi::sprintf (QS ("a ghost ahead (%s, %s, %g)"),
		             E (G->mg3bt_a)->classname.bits (),
		             E (G->mg3bt_a)->model.bits (),
		             E (G->mg3bt_a)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float ((!(float)((int)E (G->mg3bt_a)->flags & (int)qk::FL_MONSTER)) &&
		                          (G->total_monsters == total) && (E (G->mg3bt_a)->movetype == qk::MOVETYPE_FLY)),
		                   QS ("not a monster, not counted, it flies"));
		qc::VR_Test_Check (float (E (G->mg3bt_a)->handtouch == game::Fn (fnum::mg3_ghost_touch)),
		                   QS ("a hand's touch lays it to rest too"));
		G->mg3bt_n = G->mg3_ghosts_gone;
		G->self = G->mg3bt_a;
		G->other = Ent (p);
		qc::mg3_ghost_touch ();
		G->self = Ent (oldself);
		G->other = Ent (oldother);
		qc::VR_Test_Check (float ((E (G->mg3bt_a)->health <= 0.0f) && (E (G->mg3bt_a)->takedamage == qk::DAMAGE_NO)),
		                   QS ("your touch: it dies"));
		G->mg3bt_b = qc::MG3_BT_Spawn (Ent (p), 42.0f, 96.0f, 48.0f, 0.0f);
		t0 = E (G->mg3bt_b)->alpha;
		t0 = t0 == (qbi::cvar_hget (G->cvarh_vr_mg3_ghost_alpha) >= 1.0f
		                ? 0.0f
		                : qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_mg3_ghost_alpha)));
		bi::sprintf (QS ("drawn see-through: alpha %.2f (vr_mg3_ghost_alpha)"), E (G->mg3bt_b)->alpha);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float gibs0 = G->vr_sgib_made;
		float cuts0 = G->vr_limb_cuts + G->vr_limb_pops;
		qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 200.0f);
		qc::VR_Test_Check (float (E (G->mg3bt_b)->health <= 0.0f), QS ("a blow: it dies"));
		t0 = (G->vr_sgib_made == gibs0) && ((G->vr_limb_cuts + G->vr_limb_pops) == cuts0) &&
		     !bi::isragdoll (G->mg3bt_b) && QCPP_SEQ (E (G->mg3bt_b)->model, QS ("progs/player.mdl"));
		bi::sprintf (QS ("a heavy blow (200): no gibs (%g), limbs (%g) or ragdoll; it plays its death"),
		             G->vr_sgib_made - gibs0,
		             (G->vr_limb_cuts + G->vr_limb_pops) - cuts0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_step = 11.0f;
		G->mg3bt_next = G->time + 2.5f;
		return;
	}
	if (G->mg3bt_step == 11.0f)
	{
		t0 = (G->mg3_ghosts_gone == (G->mg3bt_n + 2.0f)) && QCPP_SEQ (E (G->mg3bt_a)->model, QS ("")) &&
		     QCPP_SEQ (E (G->mg3bt_b)->model, QS (""));
		bi::sprintf (QS ("both faded away after their deaths (%g)"), QI (G->mg3_ghosts_gone - G->mg3bt_n));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 43.0f, 96.0f, 0.0f, 48.0f);
		qc::MG3_BT_Target ();
		G->mg3bt_a.set (&qfields::target, QS ("mg3bt_target"));
		G->mg3bt_used = 0.0f;
		G->mg3bt_n = G->mg3_sacrifices;
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, QS ("misc_sacrifice")) &&
		     (E (G->mg3bt_a)->takedamage == qk::DAMAGE_AIM) && (E (G->mg3bt_a)->health == 100.0f);
		bi::sprintf (QS ("a sacrifice ahead (%s, %s)"), E (G->mg3bt_a)->classname.bits (), E (G->mg3bt_a)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->activator = Ent (p);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 150.0f);
		qc::VR_Test_Check (float ((G->mg3_sacrifices == (G->mg3bt_n + 1.0f)) && (G->mg3bt_used == 1.0f) &&
		                          QCPP_SEQ (E (G->mg3bt_a)->model, QS (""))),
		                   QS ("struck down: gibbed, its target fired"));
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, QS ("trigger_sacrifice_counter"));
		game::self ().set (&qfields::count, 3.0f);
		game::self ().set (&qfields::target, QS ("mg3bt_target"));
		qc::trigger_sacrifice_counter (game::self ());
		G->mg3bt_ctr = G->self;
		G->self = Ent (oldself);
		G->mg3bt_used = 0.0f;
		G->activator = Ent (p);
		G->self = G->mg3bt_ctr;
		QCALLD (E (G->self)->use);
		QCALLD (E (G->self)->use);
		float after2 = E (G->self)->count;
		float used2 = G->mg3bt_used;
		G->activator = Ent (p);
		QCALLD (E (G->self)->use);
		G->self = Ent (oldself);
		t0 = (after2 == 1.0f) && (used2 == 0.0f) && (G->mg3bt_used == 1.0f) && (E (G->mg3bt_ctr)->count == 0.0f);
		bi::sprintf (QS ("a counter of 3: %g left after two, fired on the third (%g)"), after2, G->mg3bt_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = G->mg3bt_ctr;
		G->activator = Ent (p);
		QCALLD (E (G->self)->use);
		G->self = Ent (oldself);
		qc::VR_Test_Check (float (G->mg3bt_used == 1.0f), QS ("and never again"));
		G->activator = Ent (oldact);
		G->mg3bt_t = G->total_monsters;
		G->mg3bt_k = G->killed_monsters;
		G->mg3bt_n = G->mg3_slime_blobs;
		G->mg3bt_c0 = G->mg3_slime_children;
		G->mg3bt_c1 = G->mg3_slime_stuck + G->mg3_slime_hits;
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 41.0f, 220.0f, 0.0f, 0.0f);
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3bt_a)->classname, QS ("monster_tarbaby")) &&
		                          (E (G->mg3bt_a)->mg3_slime == 2.0f) && (E (G->mg3bt_a)->skin == 0.0f) &&
		                          (E (G->mg3bt_a)->health == 80.0f) &&
		                          (E (G->mg3bt_a)->th_pain == game::Fn (fnum::SUB_NullPain)) &&
		                          (G->total_monsters == (G->mg3bt_t + 1.0f))),
		                   QS ("a slime ahead: a plain spawn, two generations to come, counted"));
		G->mg3bt_step = 12.0f;
		G->mg3bt_next = G->time + 1.0f;
		return;
	}
	if (G->mg3bt_step == 12.0f)
	{
		// (its blobs thrown away from you, mostly)
		bi::vectoyaw (E (G->mg3bt_a)->origin - E (p)->origin);
		QSETF (G->mg3bt_a, fld::angles_y, 414263, F (OFS_RETURN));
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 500.0f);
		G->mg3bt_step = 13.0f;
		G->mg3bt_next = G->time + 4.0f;
		return;
	}
	if (G->mg3bt_step == 13.0f)
	{
		float blobs = G->mg3_slime_blobs - G->mg3bt_n;
		float kids = G->mg3_slime_children - G->mg3bt_c0;
		bi::dprint (
		    bi::sprintf (QS ("mg3btest: slime: %g blobs, %g children started, %g blew up in a wall; monsters %g (+%g), killed %g\n"),
		                 blobs,
		                 kids,
		                 G->mg3_slime_stuck - G->mg3bt_c1,
		                 G->total_monsters,
		                 G->total_monsters - G->mg3bt_t,
		                 G->killed_monsters - G->mg3bt_k));
		t0 = (blobs >= 2.0f) && float (blobs <= 3.0f);
		bi::sprintf (QS ("it blew up throwing %g blobs"), blobs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// (where they land: walls and you vary with the spot)
		float lost = (G->mg3_slime_stuck + G->mg3_slime_hits) - G->mg3bt_c1;
		t0 = ((kids + lost) == blobs) && (G->total_monsters == ((G->mg3bt_t + 1.0f) + kids));
		bi::sprintf (QS ("each blob a child or a blast (%g children, %g blasts), each child counted once"), kids, lost);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_n2 = kids;
		G->mg3bt_n = G->mg3_slime_blobs;
		G->mg3bt_c1 = G->mg3_slime_stuck + G->mg3_slime_hits;
		float n = qc::MG3_BT_KillSpawns (Ent (p));
		bi::dprint (bi::sprintf (QS ("mg3btest: the first generation killed: %g\n"), n));
		G->mg3bt_step = 14.0f;
		G->mg3bt_next = G->time + 4.0f;
		return;
	}
	if (G->mg3bt_step == 14.0f)
	{
		float kids2 = (G->mg3_slime_children - G->mg3bt_c0) - G->mg3bt_n2;
		float blobs2 = G->mg3_slime_blobs - G->mg3bt_n;
		float lost2 = (G->mg3_slime_stuck + G->mg3_slime_hits) - G->mg3bt_c1;
		bi::dprint (
		    bi::sprintf (QS ("mg3btest: second generation: %g blobs: %g started, %g blew up (a wall, something alive)\n"),
		                 blobs2,
		                 kids2,
		                 lost2));
		t0 = (blobs2 >= (2.0f * G->mg3bt_n2)) && (blobs2 <= (3.0f * G->mg3bt_n2)) && ((kids2 + lost2) == blobs2);
		bi::sprintf (QS ("the children split again: %g blobs from %g, each a spawn or a blast"), blobs2, G->mg3bt_n2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_BT_KillSpawns (Ent (p));
		G->mg3bt_n2 = G->mg3_slime_children;
		G->mg3bt_step = 15.0f;
		G->mg3bt_next = G->time + 4.0f;
		return;
	}
	if (G->mg3bt_step == 15.0f)
	{
		qc::VR_Test_Check (float (G->mg3_slime_children == G->mg3bt_n2), QS ("the grandchildren do not split"));
		qc::MG3_BT_KillSpawns (Ent (p));
		G->mg3bt_step = 16.0f;
		G->mg3bt_next = G->time + 1.0f;
		return;
	}
	if (G->mg3bt_step == 16.0f)
	{
		float alive = 0.0f;
		int e = bi::find (G->world, fld::classname, QS ("monster_tarbaby")).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->health > 0.0f)
			{
				alive = alive + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("monster_tarbaby")).ofs ();
		}
		t0 = !alive && ((G->killed_monsters - G->mg3bt_k) == (G->total_monsters - G->mg3bt_t));
		bi::sprintf (QS ("all dead: %g killed of %g counted"), G->killed_monsters - G->mg3bt_k, G->total_monsters - G->mg3bt_t);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_BT_Total ();
		return;
	}
}

// vr_mg3_bestiary_test.qc:332
void MG3_BT_MapSacrifices ()
{
	QCPP_FN (MG3_BT_MapSacrifices);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	qc::VR_Test_Begin (QS ("mg3btest"));
	G->mg3bt_ctr = Ent (bi::find (G->world, fld::classname, QS ("trigger_sacrifice_counter")).ofs ());
	if (!G->mg3bt_ctr)
	{
		bi::dprint (QS ("mg3btest: no trigger_sacrifice_counter here (Dawn of the Machine's map8 has one)\n"));
		return;
	}
	float t0 = (E (G->mg3bt_ctr)->count == 8.0f) && (E (G->mg3bt_ctr)->use == game::Fn (fnum::sacrifice_counter_use));
	bi::sprintf (QS ("the counter %s needs %g"), E (G->mg3bt_ctr)->targetname.bits (), E (G->mg3bt_ctr)->count);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	G->mg3bt_n = G->mg3_sacrifices;
	float used = 0.0f;
	int s = bi::find (G->world, fld::classname, QS ("misc_sacrifice")).ofs ();
	while (frame.turn () && s)
	{
		int nxt = bi::find (Ent (s), fld::classname, QS ("misc_sacrifice")).ofs ();
		if (QCPP_SEQ (bi::substring (E (s)->target, 0.0f, 10.0f).id (), QS ("sacrifice_")))
		{
			G->activator = Ent (p);
			G->self = Ent (s);
			QCALLD (E (G->self)->use);
			G->self = Ent (oldself);
			used = used + 1.0f;
		}
		s = nxt;
	}
	bi::dprint (bi::sprintf (QS ("mg3btest: %g victims used, %g gibbed; the counter at %g, next think %g (now %g)\n"),
	                         used,
	                         G->mg3_sacrifices - G->mg3bt_n,
	                         E (G->mg3bt_ctr)->count,
	                         E (G->mg3bt_ctr)->nextthink,
	                         G->time));
	qc::VR_Test_Check (float ((used == 8.0f) && (G->mg3_sacrifices == (G->mg3bt_n + 8.0f))), QS ("the 8 victims gibbed"));
	qc::VR_Test_Check (float ((E (G->mg3bt_ctr)->count == 0.0f) && (E (G->mg3bt_ctr)->nextthink > G->time)),
	                   QS ("the counter reached 0 and fired its target"));
	qc::MG3_BT_Total ();
}

// vr_mg3_bestiary_test.qc:364
float MG3_BT_LavaBalls (Ent m)
{
	QCPP_FN (MG3_BT_LavaBalls);
	float n = 0.0f;
	int b = bi::find (G->world, fld::classname, QS ("lavaman_ball")).ofs ();
	while (frame.turn () && b)
	{
		if (E (b)->owner == m)
		{
			n = n + 1.0f;
		}
		b = bi::find (Ent (b), fld::classname, QS ("lavaman_ball")).ofs ();
	}
	return n;
}

// vr_mg3_bestiary_test.qc:372
void MG3_BT_LavaStep ()
{
	QCPP_ENTERF (9306);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	int oldact = G->activator.ofs ();
	if (G->mg3bt_step == 30.0f)
	{
		qc::VR_Test_Begin (QS ("mg3btest"));
		QSETF (p, fld::flags, 414534, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		G->mg3bt_t = G->total_monsters;
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 44.0f, 260.0f, -60.0f, 0.0f);
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, QS ("monster_lava_man")) && E (G->mg3bt_a)->mg3_lavaman &&
		     QCPP_SEQ (E (G->mg3bt_a)->model, QS ("owned/mg3/progs/lavaman.mdl"));
		bi::sprintf (QS ("an MG3 lava man ahead (%s, %s)"), E (G->mg3bt_a)->classname.bits (), E (G->mg3bt_a)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (G->mg3bt_a)->movetype == qk::MOVETYPE_FLY) &&
		     (E (G->mg3bt_a)->health == (1250.0f + (250.0f * G->skill))) && (G->total_monsters == (G->mg3bt_t + 1.0f));
		bi::sprintf (QS ("it flies (stays at the lava's surface), %g health, counted"), E (G->mg3bt_a)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (G->mg3bt_a)->use == game::Fn (fnum::lavaman_force_death);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::PositionalHead (G->mg3bt_a);
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN) && (G->xHeadUp == 70.0f)), QS ("a use kills it; its head zone"));
		G->mg3bt_b = G->world;
		if (qc::VR_Pack_Rogue () != 0.0f)
		{
			G->self = Ent (bi::spawn ().ofs ());
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
			bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 260.0f)) + (G->v_right * 80.0f));
			QSETI (G->self, fld::classname, 414604, QS ("monster_lava_man").id ());
			qc::monster_lava_man (game::self ());
			G->mg3bt_b = G->self;
			G->self = Ent (oldself);
			qc::VR_Test_Check (float (!E (G->mg3bt_b)->mg3_lavaman && (E (G->mg3bt_b)->movetype == qk::MOVETYPE_STEP) &&
			                          QCPP_SEQ (E (G->mg3bt_b)->model, QS ("progs/lavaman.mdl")) &&
			                          (E (G->mg3bt_b)->use != game::Fn (fnum::lavaman_force_death)) &&
			                          !qc::PositionalHead (G->mg3bt_b)),
			                   QS ("Rogue's lava man beside it: its own (walks, its model, no head zone)"));
		}
		else
		{
			bi::dprint (QS ("mg3btest: no Dissolution of Eternity here: Rogue's lava man not checked\n"));
			// (risen)
		}
		G->mg3bt_step = 31.0f;
		G->mg3bt_next = G->time + 2.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3bt_step == 31.0f)
	{
		float h = E (G->mg3bt_a)->health;
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 100.0f);
		float d1 = h - E (G->mg3bt_a)->health;
		t0 = d1 == 80.0f;
		bi::sprintf (QS ("a blow: 0.8 of it (%g of 100)"), d1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (G->mg3bt_a)->count == 1.0f) && (E (G->mg3bt_a)->frame == 80.0f);
		bi::sprintf (QS ("its first hit staggers it (frame %g)"), E (G->mg3bt_a)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int bolt = bi::spawn ().ofs ();
		QSETI (bolt, fld::classname, 414667, QS ("hiplaser").id ());
		h = E (G->mg3bt_a)->health;
		qc::T_Damage (G->mg3bt_a, Ent (bolt), Ent (p), 100.0f);
		bi::remove (Ent (bolt));
		float d2 = h - E (G->mg3bt_a)->health;
		float w1 = E (p)->weapon;
		float w2 = E (p)->weapon2;
		// p.weapon = p.weapon2 = WID_LIGHTNING;
		QSETF (p, fld::weapon2, 414681, 11.0f);
		QSETF (p, fld::weapon, 414683, 11.0f);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		h = E (G->mg3bt_a)->health;
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 100.0f);
		float d3 = h - E (G->mg3bt_a)->health;
		qc::VR_Hit_End ();
		QSETF (p, fld::weapon, 414699, w1);
		QSETF (p, fld::weapon2, 414701, w2);
		t0 = (d2 == 100.0f) && (d3 == 100.0f);
		bi::sprintf (QS ("the laser cannon's bolt %g, the lightning gun's %g: whole"), d2, d3);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int chthon = bi::spawn ().ofs ();
		QSETI (chthon, fld::classname, 414715, QS ("monster_boss").id ());
		h = E (G->mg3bt_a)->health;
		qc::T_Damage (G->mg3bt_a, Ent (chthon), Ent (chthon), 100.0f);
		bi::remove (Ent (chthon));
		qc::VR_Test_Check (float (E (G->mg3bt_a)->health == h), QS ("nothing from Chthon"));
		if (G->mg3bt_b)
		{
			h = E (G->mg3bt_b)->health;
			qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 100.0f);
			t0 = (h - E (G->mg3bt_b)->health) == 100.0f;
			bi::sprintf (QS ("Rogue's takes the whole blow (%g)"), h - E (G->mg3bt_b)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		qc::MG3_BT_Wake (G->mg3bt_a, Ent (p));
		G->self = G->mg3bt_a;
		// (its throws, whatever stands between: e1m1's start has walls)
		QCALLD (E (G->self)->th_missile);
		G->self = Ent (oldself);
		G->mg3bt_n = 0.0f;
		G->mg3bt_n2 = E (G->mg3bt_a)->origin.z;
		G->mg3bt_step = 32.0f;
		G->mg3bt_next = G->time + 0.5f;
		QCPP_LEAVE ();
		return;
	}
	if ((G->mg3bt_step >= 32.0f) && (G->mg3bt_step < 40.0f))
	{
		F (OFS_RETURN) = qc::MG3_BT_LavaBalls (G->mg3bt_a);
		G->mg3bt_n = qbi::max_ (G->mg3bt_n, F (OFS_RETURN));
		if (G->mg3bt_step < 39.0f)
		{
			G->mg3bt_step = G->mg3bt_step + 1.0f;
			G->mg3bt_next = G->time + 0.699999988f;
			QCPP_LEAVE ();
			return;
		}
		bi::traceline (E (G->mg3bt_a)->origin + glm::vec3 (0.0f, 0.0f, 64.0f), E (p)->origin, 0.0f, G->mg3bt_a);
		bi::dprint (
		    bi::sprintf (QS ("mg3btest: lava man frame %g enemy %s attack_finished %g (now %g) sight %s; origin %v\n"),
		                 E (G->mg3bt_a)->frame,
		                 E (E (G->mg3bt_a)->enemy)->classname.bits (),
		                 E (G->mg3bt_a)->attack_finished,
		                 G->time,
		                 E (G->trace_ent)->classname.bits (),
		                 E (G->mg3bt_a)->origin));
		t0 = G->mg3bt_n >= 1.0f;
		bi::sprintf (QS ("awake, it throws lava balls (%g in flight at once)"), G->mg3bt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (G->mg3bt_a)->origin.z - G->mg3bt_n2) > -1.0f;
		bi::sprintf (QS ("it never fell (%g)"), QI (E (G->mg3bt_a)->origin.z - G->mg3bt_n2));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_k = G->killed_monsters;
		G->activator = Ent (p);
		G->self = G->mg3bt_a;
		QCALLD (E (G->self)->use);
		G->self = Ent (oldself);
		G->activator = Ent (oldact);
		qc::VR_Test_Check (float ((E (G->mg3bt_a)->health <= 0.0f) && (G->killed_monsters == (G->mg3bt_k + 1.0f))),
		                   QS ("used again: it dies, counted"));
		if (G->mg3bt_b)
		{
			qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 5000.0f);
		}
		G->mg3bt_step = 40.0f;
		G->mg3bt_next = G->time + 2.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3bt_step == 40.0f)
	{
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3bt_a)->model, QS ("")) &&
		                          (G->killed_monsters == ((G->mg3bt_k + 1.0f) + (G->mg3bt_b != G->world)))),
		                   QS ("it sank and is gone, counted once"));
		QSETF (p, fld::flags, 414850, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_BT_Total ();
		QCPP_LEAVE ();
		return;
	}
	QCPP_LEAVE ();
	return;
}

// vr_mg3_bestiary_test.qc:478
void MG3_BT_MapLavaStep ()
{
	QCPP_FN (MG3_BT_MapLavaStep);
	[[maybe_unused]] float dead;
	float t0;
	int e;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	int oldact = G->activator.ofs ();
	float n = 0.0f;
	float waiting = 0.0f;
	float risen = 0.0f;
	dead = 0.0f;
	if (G->mg3bt_step == 50.0f)
	{
		qc::VR_Test_Begin (QS ("mg3btest"));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		e = bi::find (G->world, fld::classname, QS ("monster_lava_man")).ofs ();
		while (frame.turn () && e)
		{
			n = n + 1.0f;
			if (E (e)->mg3_lavaman && (E (e)->use == game::Fn (fnum::lavaman_awake)) && !E (e)->takedamage &&
			    QCPP_SNE (E (e)->targetname, QS ("")))
			{
				waiting = waiting + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("monster_lava_man")).ofs ();
		}
		t0 = (n >= 1.0f) && (waiting == n);
		bi::sprintf (QS ("%g lava men of MG3's, %g waiting for their trigger"), n, waiting);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_t = G->total_monsters;
		G->mg3bt_k = G->killed_monsters;
		e = bi::find (G->world, fld::classname, QS ("monster_lava_man")).ofs ();
		while (frame.turn () && e)
		{
			int nxt = bi::find (Ent (e), fld::classname, QS ("monster_lava_man")).ofs ();
			G->activator = Ent (p);
			G->self = Ent (e);
			QCALLD (E (G->self)->use);
			G->self = Ent (oldself);
			e = nxt;
		}
		G->activator = Ent (oldact);
		G->mg3bt_step = 51.0f;
		G->mg3bt_next = G->time + 2.5f;
		return;
	}
	if (G->mg3bt_step == 51.0f)
	{
		e = bi::find (G->world, fld::classname, QS ("monster_lava_man")).ofs ();
		while (frame.turn () && e)
		{
			n = n + 1.0f;
			t0 = E (e)->takedamage;
			int t1 = QI ((t0 != 0.0f) && (E (e)->movetype == qk::MOVETYPE_FLY));
			if (t0 && QF (t1) && QCPP_SEQ (E (e)->model, QS ("owned/mg3/progs/lavaman.mdl")) &&
			    (E (e)->use == game::Fn (fnum::lavaman_force_death)) && (E (e)->enemy.ofs () == p))
			{
				risen = risen + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("monster_lava_man")).ofs ();
		}
		t0 = (n >= 1.0f) && (risen == n);
		bi::sprintf (QS ("its trigger fired: %g of %g risen, flying, after you"), risen, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		e = bi::find (G->world, fld::classname, QS ("monster_lava_man")).ofs ();
		while (frame.turn () && e)
		{
			G->activator = Ent (p);
			G->self = Ent (e);
			QCALLD (E (G->self)->use);
			G->self = Ent (oldself);
			e = bi::find (Ent (e), fld::classname, QS ("monster_lava_man")).ofs ();
		}
		G->activator = Ent (oldact);
		t0 = (G->killed_monsters == (G->mg3bt_k + n)) && (G->total_monsters == G->mg3bt_t);
		bi::sprintf (QS ("used again: all dead, counted (%g)"), G->killed_monsters - G->mg3bt_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_n = n;
		G->mg3bt_step = 52.0f;
		G->mg3bt_next = G->time + 2.0f;
		return;
	}
	if (G->mg3bt_step == 52.0f)
	{
		qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::classname, QS ("monster_lava_man")).ofs ()) &&
		                          (G->killed_monsters == (G->mg3bt_k + G->mg3bt_n))),
		                   QS ("sunk, gone, counted once"));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_BT_Total ();
		return;
	}
}

// vr_mg3_bestiary_test.qc:541
void MG3_BT_SuperShamblerStep ()
{
	QCPP_FN (MG3_BT_SuperShamblerStep);
	float t0;
	int t1;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	if (G->mg3bt_step == 60.0f)
	{
		qc::VR_Test_Begin (QS ("mg3btest"));
		QSETF (p, fld::flags, 415049, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		G->mg3bt_t = G->total_monsters;
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 45.0f, 200.0f, 0.0f, 0.0f);
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, QS ("monster_super_shambler")) &&
		     QCPP_SEQ (E (G->mg3bt_a)->model, QS ("owned/mg3/progs/shambler_blood.mdl")) &&
		     (E (G->mg3bt_a)->health == 2000.0f) && (G->total_monsters == (G->mg3bt_t + 1.0f));
		bi::sprintf (QS ("a super shambler ahead (%s, %g health), counted"),
		             E (G->mg3bt_a)->model.bits (),
		             E (G->mg3bt_a)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::PositionalHead (G->mg3bt_a);
		t1 = QI (G->xHeadUp == 53.0f);
		qc::VR_Test_Check (float (t0 && QF (t1) && QCPP_SEQ (qc::VR_Decap_HeadModel (G->mg3bt_a), QS ("progs/h_shams.mdl"))),
		                   QS ("its head zone and head gib"));
		qc::VR_Test_Check (float (qc::VR_Parry_MeleeMonster (G->mg3bt_a) &&
		                          (qc::VR_Grapple_MonsterMass (G->mg3bt_a) == 800.0f) && qc::VR_Dummy_Available (33.0f)),
		                   QS ("its blows parried, 800 kg to the grapple, the dummy's enemy 33"));
		// (started: hurt by shots)
		G->mg3bt_step = 61.0f;
		G->mg3bt_next = G->time + 1.0f;
		return;
	}
	if (G->mg3bt_step == 61.0f)
	{
		t0 = E (G->mg3bt_a)->takedamage;
		if (t0 != 0.0f)
		{
			bi::canragdoll (G->mg3bt_a);
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN) &&
		                          (E (G->mg3bt_a)->vr_kd_chance_h == G->cvarh_vr_knockdown_chance_shambler)),
		                   QS ("started; a rig, knocked down as a shambler"));
		int boom = bi::spawn ().ofs ();
		bi::setorigin (Ent (boom), E (G->mg3bt_a)->origin);
		float h = E (G->mg3bt_a)->health;
		qc::T_RadiusDamage (Ent (boom), Ent (p), 100.0f, G->world);
		bi::remove (Ent (boom));
		float lost = h - E (G->mg3bt_a)->health;
		t0 = (lost > 0.0f) && (lost <= 50.0f);
		bi::sprintf (QS ("a blast at it: half (%g of 100 at most)"), lost);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_a.set (&qfields::enemy, Ent (p));
		G->mg3bt_n = G->mg3_supsham_plasma;
		G->self = G->mg3bt_a;
		game::playFrame (game::Fn (fnum::supsham_smash1));
		G->self = Ent (oldself);
		G->mg3bt_step = 62.0f;
		G->mg3bt_next = G->time + 1.5f;
		return;
	}
	if (G->mg3bt_step == 62.0f)
	{
		t0 = (G->mg3_supsham_plasma - G->mg3bt_n) == 11.0f;
		bi::sprintf (QS ("its smash sprays 11 plasma balls (%g)"), G->mg3_supsham_plasma - G->mg3bt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_n = G->mg3_supsham_plasma;
		G->self = G->mg3bt_a;
		game::playFrame (game::Fn (fnum::supsham_swingl1));
		G->self = Ent (oldself);
		G->mg3bt_step = 63.0f;
		G->mg3bt_next = G->time + 1.20000005f;
		return;
	}
	if (G->mg3bt_step == 63.0f)
	{
		t0 = (G->mg3_supsham_plasma - G->mg3bt_n) == 9.0f;
		bi::sprintf (QS ("a claw sprays 9 (%g)"), G->mg3_supsham_plasma - G->mg3bt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_n = G->mg3_supsham_bolts;
		G->self = G->mg3bt_a;
		game::playFrame (game::Fn (fnum::supsham_magic_b1));
		G->self = Ent (oldself);
		G->mg3bt_step = 64.0f;
		G->mg3bt_next = G->time + 1.60000002f;
		return;
	}
	if (G->mg3bt_step == 64.0f)
	{
		t0 = ((G->mg3_supsham_bolts - G->mg3bt_n) == 3.0f) && QCPP_ENOT (E (G->mg3bt_a)->supsham_child);
		bi::sprintf (QS ("its fast cast: 3 bolts (%g), its glow gone"), QI (G->mg3_supsham_bolts - G->mg3bt_n));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_k = G->killed_monsters;
		G->mg3bt_a.set (&qfields::health, 10.0f);
		// (dies whole: not below -60)
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 20.0f);
		qc::VR_Test_Check (float ((E (G->mg3bt_a)->health <= 0.0f) && (G->killed_monsters == (G->mg3bt_k + 1.0f))),
		                   QS ("killed, counted"));
		G->mg3bt_step = 65.0f;
		G->mg3bt_next = G->time + 2.0f;
		return;
	}
	if (G->mg3bt_step == 65.0f)
	{
		// VR_Test_Check(isragdoll(mg3bt_a) && ragdolllimbs(mg3bt_a, 0) > 0, sprintf("he lies as a ragdoll (vr_ragdoll %g), his limb bits %g", cvar_hget(cvarh_vr_ragdoll),
		t0 = bi::isragdoll (G->mg3bt_a) && (bi::ragdolllimbs (G->mg3bt_a, 0.0f) > 0.0f);
		t1 = QI (qbi::cvar_hget (G->cvarh_vr_ragdoll));
		bi::ragdolllimbs (G->mg3bt_a, 0.0f);
		bi::sprintf (QS ("he lies as a ragdoll (vr_ragdoll %g), his limb bits %g"), t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_BT_Total ();
		return;
	}
}

// vr_mg3_bestiary_test.qc:613
void MG3_BT_MapSuperShambler (float xPart)
{
	QCPP_FN (MG3_BT_MapSuperShambler);
	float t0 = F (77505); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_Test_Begin (QS ("mg3btest"));
	int s = bi::find (G->world, fld::classname, QS ("monster_super_shambler")).ofs ();
	while (frame.turn ())
	{
		if (s)
		{
			t0 = E (s)->health <= 0.0f;
		}
		t0 = QF (s) && t0;
		if (!QI (t0))
			break;
		s = bi::find (Ent (s), fld::classname, QS ("monster_super_shambler")).ofs ();
	}
	if (!s)
	{
		bi::dprint (QS ("mg3btest: no living monster_super_shambler here (Dawn of the Machine's map8 has one)\n"));
		return;
	}
	if (xPart == 1.0f)
	{
		float relays = 0.0f;
		int r = bi::find (G->world, fld::targetname, E (s)->health_target).ofs ();
		while (frame.turn () && r)
		{
			if (QCPP_SEQ (E (r)->classname, QS ("trigger_health_relay")))
			{
				relays = relays + 1.0f;
			}
			r = bi::find (Ent (r), fld::targetname, E (s)->health_target).ofs ();
		}
		t0 = QCPP_SEQ (E (s)->model, QS ("owned/mg3/progs/shambler_blood.mdl")) && (E (s)->health == 2000.0f) &&
		     (E (s)->max_health == 2000.0f) && (relays >= 1.0f);
		bi::sprintf (QS ("map8's super shambler (%g health, health_target %s: %g relays)"),
		             E (s)->health,
		             E (s)->health_target.bits (),
		             relays);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (s).set (&qfields::enemy, Ent (p));
		qc::T_Damage (Ent (s), Ent (p), Ent (p), 1100.0f);
		// (its relays read its health before a blow, as upstream: the next blow fires them)
		qc::T_Damage (Ent (s), Ent (p), Ent (p), 1.0f);
		float left = 0.0f;
		r = bi::find (G->world, fld::targetname, E (s)->health_target).ofs ();
		while (frame.turn () && r)
		{
			if (QCPP_SEQ (E (r)->classname, QS ("trigger_health_relay")))
			{
				left = left + 1.0f;
			}
			r = bi::find (Ent (r), fld::targetname, E (s)->health_target).ofs ();
		}
		t0 = (E (s)->health == 899.0f) && (left < relays);
		bi::sprintf (QS ("hurt to %g: %g of its %g relays fired"), E (s)->health, relays - left, relays);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		t0 = (E (s)->health == 899.0f) && E (s)->takedamage &&
		     QCPP_SEQ (E (s)->model, QS ("owned/mg3/progs/shambler_blood.mdl")) &&
		     (E (s)->th_die == game::Fn (fnum::supsham_die));
		bi::sprintf (QS ("after the load: %g health, its model and death"), E (s)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3bt_k = G->killed_monsters;
		qc::T_Damage (Ent (s), Ent (p), Ent (p), 950.0f);
		qc::VR_Test_Check (float ((E (s)->health <= 0.0f) && (G->killed_monsters == (G->mg3bt_k + 1.0f))),
		                   QS ("killed, counted once"));
	}
	qc::MG3_BT_Total ();
}

// vr_mg3_bestiary_test.qc:647
float MG3_BT_Backpacks ()
{
	QCPP_FN (MG3_BT_Backpacks);
	float n = 0.0f;
	int e = bi::find (G->world, fld::model, QS ("progs/backpack.mdl")).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::model, QS ("progs/backpack.mdl")).ofs ();
	}
	return n;
}

// vr_mg3_bestiary_test.qc:657
float MG3_BT_Flinches (Ent m, float n, float xDamage)
{
	QCPP_FN (MG3_BT_Flinches);
	int oldself = G->self.ofs ();
	float flinched = 0.0f;
	G->self = m;
	while (frame.turn () && (n > 0.0f))
	{
		game::self ().set (&qfields::pain_finished, 0.0f);
		game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
		float t0 = E (G->self)->th_pain.bits ();
		QCALLD (QI (t0), bi::find (G->world, fld::classname, QS ("player")).bits (), xDamage);
		if (E (G->self)->think != game::Fn (fnum::SUB_Null))
		{
			flinched = flinched + 1.0f;
		}
		n = n + -1.0f;
	}
	game::self ().set (&qfields::think, E (G->self)->th_run);
	G->self = Ent (oldself);
	return flinched;
}

// vr_mg3_bestiary_test.qc:677
void MG3_BT_StockStep ()
{
	QCPP_FN (MG3_BT_StockStep);
	float t0;
	int ternary_77514;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int ternary_77515, ternary_77537;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	float mg3 = qc::MG3_Campaign ();
	float bn = qc::MG3_BloodyNightmare ();
	float sk3 = G->skill > 2.0f;
	if (G->mg3bt_step == 70.0f)
	{
		qc::VR_Test_Begin (QS ("mg3btest"));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		bi::dprint (
		    bi::sprintf (QS ("mg3btest: stock monsters: campaign 5 %g, skill %g, Bloody Nightmare %g\n"), mg3, G->skill, bn));
		float packs = qc::MG3_BT_Backpacks ();
		int g_ = qc::MG3_BT_Spawn (Ent (p), 0.0f, 120.0f, -60.0f, 0.0f).ofs ();
		// (as its death code gives it)
		Ent (g_).set (&qfields::ammo_shells, 5.0f);
		G->self = Ent (g_);
		qc::DropBackpack (game::self ());
		G->self = Ent (oldself);
		F (OFS_RETURN) = qc::MG3_BT_Backpacks ();
		t0 = F (OFS_RETURN) == (packs + (!mg3));
		bi::sprintf (QS ("a grunt's backpack: %g (campaign 5: none)"), QI (qc::MG3_BT_Backpacks () - packs));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float f1 = qc::MG3_BT_Flinches (Ent (g_), 20.0f, 1.0f);
		int en = qc::MG3_BT_Spawn (Ent (p), 8.0f, 120.0f, 60.0f, 0.0f).ofs ();
		float f2 = qc::MG3_BT_Flinches (Ent (en), 20.0f, 1.0f);
		int ternary = mg3 && sk3 ? QI ((f1 <= 2.0f) && (f2 <= 2.0f)) : QI ((f1 >= 15.0f) && (f2 >= 15.0f));
		bi::sprintf (QS ("light blows: the grunt flinched %g of 20, the enforcer %g"), f1, f2);
		qc::VR_Test_Check (QF (ternary), Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (g_));
		bi::remove (Ent (en));
		int z = qc::MG3_BT_Spawn (Ent (p), 2.0f, 120.0f, 0.0f, 0.0f).ofs ();
		int d = qc::MG3_BT_Spawn (Ent (p), 9.0f, 160.0f, 0.0f, 0.0f).ofs ();
		G->mg3bt_a = Ent (z);
		G->mg3bt_b = Ent (d);
		G->mg3bt_step = 71.0f;
		G->mg3bt_next = G->time + 1.0f;
		return;
	}
	if (G->mg3bt_step == 71.0f)
	{
		G->mg3bt_a.set (&qfields::pain_finished, 0.0f);
		G->mg3bt_b.set (&qfields::pain_finished, 0.0f);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 30.0f);
		qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 100.0f);
		float zr = E (G->mg3bt_a)->pain_finished - G->time;
		float dr = E (G->mg3bt_b)->pain_finished - G->time;
		if (sk3 != 0.0f)
		{
			t0 = dr > 4.9000001f;
			if (QI (t0))
			{
				ternary_77514 = mg3 != 0.0f ? QI (zr < 4.9000001f) : QI (zr > 4.9000001f);
			}
			ternary_77515 = QI (t0 && QF (ternary_77514));
		}
		else
		{
			ternary_77515 = QI (1.0f);
		}
		bi::sprintf (QS ("the nightmare pain rest: the fiend's %g s, the zombie's %g s"), dr, zr);
		qc::VR_Test_Check (QF (ternary_77515), Str (QI (F (OFS_RETURN))));
		bi::remove (G->mg3bt_a);
		bi::remove (G->mg3bt_b);
		int s = qc::MG3_BT_Spawn (Ent (p), 3.0f, 200.0f, 0.0f, 0.0f).ofs ();
		G->self = Ent (s);
		game::self ().set (&qfields::count, 0.0f);
		float calls = 0.0f;
		float cast = 0.0f;
		while (frame.turn ())
		{
			t1 = QI (!cast);
			if (!((calls < 6.0f) && QF (t1)))
				break;
			calls = calls + 1.0f;
			cast = qc::MG3_ShamblerCasts (game::self ());
		}
		G->self = Ent (oldself);
		int ternary_77521 = mg3 && sk3 ? QI (cast && (calls <= (bn != 0.0f ? 4.0f : 5.0f)) &&
		                                     (calls >= (bn != 0.0f ? 3.0f : 4.0f)))
		                               : QI (!cast);
		bi::sprintf (QS ("the shambler's lightning after %g blows (cast %g)"), calls, cast);
		qc::VR_Test_Check (QF (ternary_77521), Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (s));
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 10.0f, 300.0f, 0.0f, 0.0f);
		G->mg3bt_a.set (&qfields::enemy, Ent (p));
		G->self = G->mg3bt_a;
		qc::ShalMissile (game::self ());
		G->self = Ent (oldself);
		G->mg3bt_n = G->mg3_bn_extra;
		int e2 = qc::MG3_BT_Spawn (Ent (p), 8.0f, 200.0f, -80.0f, 0.0f).ofs ();
		Ent (e2).set (&qfields::enemy, Ent (p));
		G->self = Ent (e2);
		qc::enforcer_fire (game::self ());
		G->self = Ent (oldself);
		t0 = (G->mg3_bn_extra - G->mg3bt_n) == bn;
		bi::sprintf (QS ("the enforcer's shot: %g more lasers"), QI (G->mg3_bn_extra - G->mg3bt_n));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (e2));
		int h = qc::MG3_BT_Spawn (Ent (p), 6.0f, 200.0f, 80.0f, 0.0f).ofs ();
		Ent (h).set (&qfields::enemy, Ent (p));
		G->self = Ent (h);
		qc::hknight_shot (0.0f);
		G->self = Ent (oldself);
		int k = bi::find (G->world, fld::classname, QS ("knightspike")).ofs ();
		int newest = G->world.ofs ();
		while (frame.turn () && k)
		{
			if (E (k)->owner.ofs () == h)
			{
				newest = k;
			}
			k = bi::find (Ent (k), fld::classname, QS ("knightspike")).ofs ();
		}
		t0 = (newest != G->world.ofs ()) &&
		     (qbi::fabs (qbi::vlen (E (newest)->velocity) - (bn != 0.0f ? 500.0f : 300.0f)) < 1.0f);
		F (OFS_RETURN) = qbi::vlen (E (newest)->velocity);
		bi::sprintf (QS ("the death knight's spike: %g a second"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (h));
		G->mg3bt_b = qc::MG3_BT_Spawn (Ent (p), 4.0f, 200.0f, 0.0f, 64.0f);
		G->mg3bt_b.set (&qfields::enemy, Ent (p));
		G->self = G->mg3bt_b;
		qc::Wiz_StartFast (game::self ());
		qc::Wiz_StartFast (game::self ());
		qc::Wiz_StartFast (game::self ());
		G->self = Ent (oldself);
		G->mg3bt_n = G->mg3_bn_extra;
		G->mg3bt_step = 72.0f;
		G->mg3bt_next = G->time + 0.600000024f;
		return;
	}
	if (G->mg3bt_step == 72.0f)
	{
		int ball = bi::find (G->world, fld::classname, QS ("shal_missile")).ofs ();
		if (mg3 != 0.0f)
		{
			float steered = 0.0f;
			if (ball)
			{
				G->self = Ent (ball);
				qc::ShalHome (game::self ());
				G->self = Ent (oldself);
				float want = 250.0f;
				if (G->skill == 3.0f)
				{
					want = 285.0f;
				}
				float late = E (ball)->nextthink - G->time;
				float speed = qbi::vlen (E (ball)->velocity);
				if ((qbi::fabs (late - 0.100000001f) < 0.00999999978f) && (qbi::fabs (speed - want) < 1.0f))
				{
					steered = 1.0f;
				}
			}
			F (OFS_RETURN) = qbi::vlen (E (ball)->velocity);
			bi::sprintf (QS ("the vore's ball steers every 0.1 s at %g (%s)"), F (OFS_RETURN), E (ball)->classname.bits ());
			qc::VR_Test_Check (steered, Str (QI (F (OFS_RETURN))));
		}
		bi::remove (G->mg3bt_a);
		G->mg3bt_step = 73.0f;
		G->mg3bt_next = G->time + 1.20000005f;
		return;
	}
	if (G->mg3bt_step == 73.0f)
	{
		float wiz = G->mg3_bn_extra - G->mg3bt_n;
		int ternary_77533 = bn != 0.0f ? QI (wiz >= 1.0f) : QI (wiz == 0.0f);
		bi::sprintf (QS ("the scrag's six spikes brought %g more"), wiz);
		qc::VR_Test_Check (QF (ternary_77533), Str (QI (F (OFS_RETURN))));
		bi::remove (G->mg3bt_b);
		// (an ogre: started, then its volleys)
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 1.0f, 250.0f, 0.0f, 0.0f);
		G->mg3bt_step = 74.0f;
		G->mg3bt_next = G->time + 1.0f;
		return;
	}
	if (G->mg3bt_step == 74.0f)
	{
		G->mg3bt_a.set (&qfields::enemy, Ent (p));
		G->mg3bt_n = G->mg3_bn_extra;
		float tries = 0.0f;
		G->self = G->mg3bt_a;
		while (frame.turn ())
		{
			t0 = tries < 10.0f;
			if (QI (t0))
			{
				t1 = QI (!E (G->self)->mg3_burst);
			}
			if (!(t0 && QF (t1)))
				break;
			tries = tries + 1.0f;
			qc::OgreFireGrenade (game::self ());
			qc::MG3_OgreBurst (game::self ());
		}
		G->self = Ent (oldself);
		G->mg3bt_step = 75.0f;
		G->mg3bt_next = G->time + 1.0f;
		return;
	}
	if (G->mg3bt_step == 75.0f)
	{
		t0 = G->mg3_bn_extra - G->mg3bt_n;
		t0 = t0 == (bn != 0.0f ? 2.0f : 0.0f);
		bi::sprintf (QS ("the ogre's burst: %g more grenades"), QI (G->mg3_bn_extra - G->mg3bt_n));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::remove (G->mg3bt_a);
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, E (p)->origin + glm::vec3 (96.0f, 0.0f, 32.0f));
		game::self ().set (&qfields::classname, QS ("monster_zombie"));
		game::self ().set (&qfields::spawnflags, qk::MG3_ZOMBIE_HANGING);
		qc::monster_zombie ();
		G->mg3bt_a = G->self;
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, E (p)->origin + glm::vec3 (96.0f, 64.0f, 0.0f));
		game::self ().set (&qfields::classname, QS ("monster_zombie"));
		game::self ().set (&qfields::spawnflags, qk::MG3_ZOMBIE_CLOSE_THROW);
		qc::monster_zombie ();
		G->mg3bt_b = G->self;
		G->self = Ent (oldself);
		int ternary_77536 = mg3 != 0.0f ? QI ((E (G->mg3bt_a)->movetype == qk::MOVETYPE_NONE) &&
		                                      (E (G->mg3bt_a)->think == game::Fn (fnum::mg3_zombie_hang1)))
		                                : QI (E (G->mg3bt_a)->think != game::Fn (fnum::mg3_zombie_hang1));
		qc::VR_Test_Check (QF (ternary_77536), QS ("a zombie with spawnflag 8388608 hangs (campaign 5)"));
		if (mg3 != 0.0f)
		{
			ternary_77537 = QI ((E (G->mg3bt_b)->th_melee == game::Fn (fnum::zombie_missile)) &&
			                    (E (G->mg3bt_b)->th_missile == game::Fn (fnum::SUB_Null)));
		}
		else
		{
			ternary_77537 = QI (E (G->mg3bt_b)->th_missile == game::Fn (fnum::zombie_missile));
		}
		qc::VR_Test_Check (QF (ternary_77537), QS ("spawnflag 128: its flesh thrown only up close (campaign 5)"));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_BT_Total ();
		return;
	}
}

// vr_mg3_bestiary_test.qc:824
void MG3_BestiaryTestFrame ()
{
	QCPP_FN (MG3_BestiaryTestFrame);
	if (G->mg3bt_step && (G->time >= G->mg3bt_next))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		int oa = G->activator.ofs ();
		if (G->mg3bt_step < 10.0f)
		{
			qc::MG3_BT_OrbStep ();
		}
		else if (G->mg3bt_step < 20.0f)
		{
			qc::MG3_BT_GhostSlimeStep ();
		}
		else if ((G->mg3bt_step >= 30.0f) && (G->mg3bt_step < 50.0f))
		{
			qc::MG3_BT_LavaStep ();
		}
		else if ((G->mg3bt_step >= 50.0f) && (G->mg3bt_step < 60.0f))
		{
			qc::MG3_BT_MapLavaStep ();
		}
		else if ((G->mg3bt_step >= 60.0f) && (G->mg3bt_step < 70.0f))
		{
			qc::MG3_BT_SuperShamblerStep ();
		}
		else if ((G->mg3bt_step >= 70.0f) && (G->mg3bt_step < 80.0f))
		{
			qc::MG3_BT_StockStep ();
		}
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_btest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_mg3_btest"), QS ("0"));
	if (!QI (bi::find (G->world, fld::classname, QS ("player")).bits ()))
	{
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	switch (qcpp_case (request))
	{
		case 1:
			qc::MG3_BT_Report ();
			break;
		case 2:
			if (!QI (qc::MG3_Orb_Available ()))
			{
				bi::dprint (QS ("mg3btest: the Dawn of the Machine data is not there (no orb)\n"));
			}
			else
			{
				G->mg3bt_step = 1.0f;
				G->mg3bt_next = G->time;
			}
			break;
		case 3:
			G->mg3bt_step = 10.0f;
			G->mg3bt_next = G->time;
			break;
		case 4:
			qc::MG3_BT_MapSacrifices ();
			break;
		case 6:
			G->mg3bt_step = 50.0f;
			G->mg3bt_next = G->time;
			break;
		case 8:
			qc::MG3_BT_MapSuperShambler (1.0f);
			break;
		case 10:
			G->mg3bt_step = 70.0f;
			G->mg3bt_next = G->time;
			break;
		case 11:
			G->serverflags = (float)((int)G->serverflags | (int)qk::MG3_SF_BN_ACTIVE);
			bi::dprint (QS ("mg3btest: Bloody Nightmare on (serverflags 64)\n"));
			break;
		case 9:
			qc::MG3_BT_MapSuperShambler (2.0f);
			break;
		case 7:
			if (qc::MG3_SuperShambler_Available () != 0.0f)
			{
				G->mg3bt_step = 60.0f;
				G->mg3bt_next = G->time;
			}
			break;
		case 5:
			if (!QI (qc::MG3_LavaMan_Available ()))
			{
				bi::dprint (QS ("mg3btest: the Dawn of the Machine data is not there (no lava man)\n"));
			}
			else
			{
				G->mg3bt_step = 30.0f;
				G->mg3bt_next = G->time;
			}
			break;
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
