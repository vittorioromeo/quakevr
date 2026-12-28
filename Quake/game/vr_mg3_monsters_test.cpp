// vr_mg3_monsters_test.cpp -- the game code of QuakeC's vr_mg3_monsters_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_monsters_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int enemy = 75;
constexpr int velocity = 16;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_MT_Total = 8667;
constexpr int MG3_MT_Spawn = 8668;
constexpr int MG3_MT_Report = 8669;
constexpr int MG3_MT_Hurt = 8670;
constexpr int MG3_MT_CheckTurned = 8671;
constexpr int MG3_MT_Drops = 8672;
constexpr int MG3_MT_AllDrops = 8673;
constexpr int MG3_MT_CheckDrop = 8674;
constexpr int MG3_MT_KillInfected = 8676;
constexpr int MG3_MonstersTestFrame = 8677;
constexpr int wpnthrow_touch = 3017;
constexpr int demon_die = 5008;
constexpr int hknight_run1 = 5358;
constexpr int hknight_pain = 5497;
constexpr int ogre_nail1 = 5671;
constexpr int zombie_die = 6456;
constexpr int MG3_HKnight_Lie = 8514;
constexpr int rknight_magicc1 = 8654;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_monsters_test.qc:30
void MG3_MT_Total ()
{
	QCPP_FN (MG3_MT_Total);
	qc::VR_Test_VerdictPart (QS ("total"));
	qc::VR_Test_Begin (QS ("mg3mtest"));
}

// vr_mg3_monsters_test.qc:37
Ent MG3_MT_Spawn (Ent p, float xChoice, float xDist, float xSide)
{
	QCPP_FN (MG3_MT_Spawn);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	glm::vec3 v0 = E (p)->origin + (G->v_forward * xDist);
	int m = qc::VR_Test_Spawn (p, xChoice, v0 + (G->v_right * xSide), -1.0f).ofs ();
	if (!m)
	{
		return Ent (m);
	}
	QSETF (m, fld::angles_y, 402624, E (p)->v_angle.y + 180.0f);
	return Ent (m);
}

// vr_mg3_monsters_test.qc:49
void MG3_MT_Report ()
{
	QCPP_FN (MG3_MT_Report);
	float n1 = 0.0f;
	float n2 = 0.0f;
	float n3 = 0.0f;
	float n4 = 0.0f;
	float n5 = 0.0f;
	float n6 = 0.0f;
	float n7 = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->th_stand == game::Fn (fnum::MG3_HKnight_Lie)) && (E (e)->solid == qk::SOLID_NOT))
		{
			n4 = n4 + 1.0f;
		}
		if ((E (e)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE) && (E (e)->health > 0.0f))
		{
			n5 = n5 + 1.0f;
		}
		if ((E (e)->vr_mg3_mon == qk::MG3_MON_DEMODOG) && (E (e)->health > 0.0f))
		{
			n6 = n6 + 1.0f;
		}
		if ((E (e)->vr_mg3_mon == qk::MG3_MON_RANGED_KNIGHT) && (E (e)->health > 0.0f))
		{
			n7 = n7 + 1.0f;
		}
		if (E (e)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE)
		{
			n1 = n1 + 1.0f;
		}
		else if (E (e)->vr_mg3_infected == qk::MG3_INFECTED_FIEND)
		{
			n2 = n2 + 1.0f;
		}
		int t0 = QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER));
		if (QF (t0) && (QF (t0) != 0.0f) && (E (e)->health > 0.0f))
		{
			n3 = n3 + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (
	    bi::sprintf (QS ("mg3mtest: report map %s campaign %g: infected (to zombie %g, to fiend %g; lying %g), turned %g\n"),
	                 G->mapname,
	                 qbi::cvar_hget (G->cvarh_vr_campaign),
	                 n1,
	                 n2,
	                 n4,
	                 G->vr_mg3_infected_turned));
	bi::dprint (
	    bi::sprintf (QS ("mg3mtest: monsters alive %g, killed %g of %g\n"), n3, G->killed_monsters, G->total_monsters));
	bi::dprint (bi::sprintf (QS ("mg3mtest: the rising death knight's sound %s\n"), qc::MG3_Infected_RiseSound ().bits ()));
	bi::dprint (bi::sprintf (QS ("mg3mtest: rocket ogres %g, demo dogs %g, ranged knights %g (alive)\n"), n5, n6, n7));
}

// vr_mg3_monsters_test.qc:72
void MG3_MT_Hurt (Ent p, Ent m, float xDamage)
{
	const FnFrame frame (fnum::MG3_MT_Hurt);
	qc::T_Damage (m, p, p, xDamage);
}

// vr_mg3_monsters_test.qc:77
void MG3_MT_CheckTurned (Ent m, Str xFrom, Str xClass, Str xModel, float xHealth)
{
	QCPP_FN (MG3_MT_CheckTurned);
	int t0 = QI (QCPP_SEQ (E (m)->classname, xClass) && QCPP_SEQ (E (m)->model, xModel) && (E (m)->health == xHealth) &&
	             !E (m)->vr_mg3_infected && (E (m)->solid == qk::SOLID_SLIDEBOX) &&
	             (E (m)->takedamage == qk::DAMAGE_AIM) && !E (m)->vr_headless);
	bi::sprintf (QS ("%s burst into a %s (%s %s health %g solid %g)"),
	             xFrom,
	             xClass,
	             E (m)->classname.bits (),
	             E (m)->model.bits (),
	             E (m)->health,
	             E (m)->solid);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
}

// vr_mg3_monsters_test.qc:86
float MG3_MT_Drops (Ent m)
{
	QCPP_FN (MG3_MT_Drops);
	float n = 0.0f;
	G->mg3mt_drop = G->world;
	int t = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->owner == m)
		{
			n = n + 1.0f;
			G->mg3mt_drop = game::Ent (t);
		}
		t = bi::find (Ent (t), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return n;
}

// vr_mg3_monsters_test.qc:101
float MG3_MT_AllDrops ()
{
	QCPP_FN (MG3_MT_AllDrops);
	float n = 0.0f;
	int t = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && t)
	{
		n = n + 1.0f;
		t = bi::find (Ent (t), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return n;
}

// vr_mg3_monsters_test.qc:113
void MG3_MT_CheckDrop (Ent m, Str xFrom, float xWid, float xFlags)
{
	QCPP_FN (MG3_MT_CheckDrop);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float n = qc::MG3_MT_Drops (m);
	int w = G->mg3mt_drop.ofs ();
	float t0 = n == 1.0f;
	if (QI (t0))
	{
		t1 = E (w)->weapon == xWid;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (w)->weaponflags == xFlags;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (w)->modelindex > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (w)->touch == game::Fn (fnum::wpnthrow_touch);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (E (w)->weaponinst)->wi_clip;
		t1 = t1 == qc::WeaponIdToBaseClipSize (xWid);
	}
	t0 = t0 && t1 && (qbi::vlen (E (w)->origin - E (m)->origin) < 96.0f) &&
	     (QCPP_SEQ (E (m)->model, QS ("progs/zombie.mdl")) || QCPP_SEQ (E (m)->model, QS ("progs/demon.mdl")));
	bi::sprintf (QS ("%s dropped his weapon as he turned (%g dropped: %s flags %g clip %g, %.0f away; he is %s)"),
	             xFrom,
	             n,
	             w ? E (w)->model.id () : QS ("none").id (),
	             E (w)->weaponflags,
	             E (QI (E (w)->weaponinst.bits ()))->wi_clip,
	             w ? qbi::vlen (E (w)->origin - E (m)->origin) : -1.0f,
	             E (m)->model.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_mg3_monsters_test.qc:124
void MG3_MT_Step ()
{
	QCPP_ENTERF (8675);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		G->mg3mt_step = 0.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 1.0f)
	{
		G->mg3mt_total = G->total_monsters;
		// (in a line ahead: e1m1's start corridor, MG3's map rooms)
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 30.0f, 96.0f, 0.0f);
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 31.0f, 176.0f, 0.0f);
		G->mg3mt_m3 = qc::MG3_MT_Spawn (Ent (p), 32.0f, 256.0f, 0.0f);
		G->mg3mt_m4 = qc::MG3_MT_Spawn (Ent (p), 33.0f, 336.0f, 0.0f);
		t0 = G->total_monsters == (G->mg3mt_total + 4.0f);
		bi::sprintf (QS ("four infected counted among the monsters (%g -> %g)"), G->mg3mt_total, G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3mt_m1)->classname, QS ("monster_army")) &&
		                          (E (G->mg3mt_m1)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE) &&
		                          QCPP_SEQ (E (G->mg3mt_m2)->classname, QS ("monster_knight")) &&
		                          QCPP_SEQ (E (G->mg3mt_m3)->classname, QS ("monster_enforcer")) &&
		                          QCPP_SEQ (E (G->mg3mt_m4)->classname, QS ("monster_hell_knight")) &&
		                          (E (G->mg3mt_m4)->vr_mg3_infected == qk::MG3_INFECTED_FIEND)),
		                   QS ("they are a grunt, a knight, an enforcer and a death knight, infected"));
		// (they start: walkmonster_start_go)
		G->mg3mt_step = 5.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 5.0f)
	{
		// (vr_ragdoll 1: the grunt down as a ragdoll, killed down there)
		G->mg3mt_kd = qc::VR_Knockdown_Start (G->mg3mt_m1);
		bi::dprint (bi::sprintf (QS ("mg3mtest: the infected grunt knocked down %g\n"), G->mg3mt_kd));
		G->mg3mt_step = 2.0f;
		G->mg3mt_next = G->time + 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 2.0f)
	{
		G->mg3mt_killed = G->killed_monsters;
		float turned = G->vr_mg3_infected_turned;
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		float armed = qc::VR_Decap_Arm (G->mg3mt_m2,
		                                Ent (p),
		                                E (G->mg3mt_m2)->origin + glm::vec3 (0.0f, 0.0f, 20.0f),
		                                G->v_right * 400.0f,
		                                qk::QVR_DECAP_SWING);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 5.0f);
		qc::VR_Decap_After (G->mg3mt_m2);
		t0 = armed && (E (G->mg3mt_m2)->health > 0.0f) && !E (G->mg3mt_m2)->vr_headless &&
		     QCPP_SEQ (E (G->mg3mt_m2)->classname, QS ("monster_zombie"));
		bi::sprintf (QS ("a beheading cut bursts the knight; his zombie keeps its head (armed %g health %g headless %g)"),
		             armed,
		             E (G->mg3mt_m2)->health,
		             E (G->mg3mt_m2)->vr_headless);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = ((E (G->mg3mt_m1)->vr_knockdown == 0.0f) && (E (G->mg3mt_m1)->solid == qk::SOLID_SLIDEBOX)) &&
		     E (G->mg3mt_m1)->movetype == qk::MOVETYPE_STEP;
		bi::sprintf (QS ("the grunt killed down (knocked down %g) gets up as a zombie (knockdown %g solid %g)"),
		             G->mg3mt_kd,
		             E (G->mg3mt_m1)->vr_knockdown,
		             E (G->mg3mt_m1)->solid);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m3, E (G->mg3mt_m3)->health + 5.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m4, E (G->mg3mt_m4)->health + 5.0f);
		t0 = G->vr_mg3_infected_turned == (turned + 4.0f);
		bi::sprintf (QS ("four turned (%g)"), G->vr_mg3_infected_turned - turned);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->killed_monsters == G->mg3mt_killed;
		bi::sprintf (QS ("no kill counted for the bursts (%g -> %g)"), G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_CheckTurned (G->mg3mt_m1, QS ("the grunt"), QS ("monster_zombie"), QS ("progs/zombie.mdl"), 60.0f);
		qc::MG3_MT_CheckTurned (G->mg3mt_m2, QS ("the knight"), QS ("monster_zombie"), QS ("progs/zombie.mdl"), 60.0f);
		qc::MG3_MT_CheckTurned (G->mg3mt_m3, QS ("the enforcer"), QS ("monster_demon1"), QS ("progs/demon.mdl"), 300.0f);
		qc::MG3_MT_CheckTurned (G->mg3mt_m4, QS ("the death knight"), QS ("monster_demon1"), QS ("progs/demon.mdl"), 300.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m1, QS ("the grunt"), WID_GRUNTGUN, 0.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m2, QS ("the knight"), WID_SWORD, 0.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m3, QS ("the enforcer"), WID_ENFRIFLE, 0.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m4, QS ("the death knight"), WID_SWORD, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
		t0 = (E (G->mg3mt_m3)->maxs.x == 16.0f) && (E (G->mg3mt_m1)->maxs.x == 12.0f || E (G->mg3mt_m1)->maxs.x == 16.0f);
		bi::sprintf (QS ("their boxes the fiend's and the zombie's, or (crowded) the old ones (%v %v)"),
		             E (G->mg3mt_m3)->maxs,
		             E (G->mg3mt_m1)->maxs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 3.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 3.0f)
	{
		t0 = (E (G->mg3mt_m1)->health > 0.0f) && (E (G->mg3mt_m3)->health > 0.0f) &&
		     (E (G->mg3mt_m1)->th_die == game::Fn (fnum::zombie_die)) &&
		     (E (G->mg3mt_m3)->th_die == game::Fn (fnum::demon_die));
		bi::sprintf (QS ("alive a second later, a zombie's and a fiend's death (%g %g)"),
		             E (G->mg3mt_m1)->health,
		             E (G->mg3mt_m3)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float drops = qc::MG3_MT_AllDrops ();
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 200.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, 200.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m3, 500.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m4, 500.0f);
		t0 = qc::MG3_MT_AllDrops () == drops;
		F (OFS_RETURN) = qc::MG3_MT_AllDrops ();
		bi::sprintf (QS ("the zombies and fiends killed drop no weapon (%g -> %g lying)"), drops, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->killed_monsters == (G->mg3mt_killed + 4.0f);
		bi::sprintf (QS ("killed again: four kills counted (%g -> %g)"), G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->mg3mt_total + 4.0f) == G->total_monsters;
		bi::sprintf (QS ("the monster total unchanged by the bursts (%g)"), G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 20.0f)
	{
		if (!QI (qc::MG3_RocketOgre_Available ()))
		{
			bi::dprint (QS ("mg3mtest: the Dawn of the Machine data is not there (no rocket ogre)\n"));
			G->mg3mt_step = 0.0f;
			QCPP_LEAVE ();
			return;
		}
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 34.0f, 256.0f, 0.0f);
		// mg3mt_m1.model == MG3_OGRE_ROCKET_MDL && mg3mt_m1.health == 200, sprintf("a rocket ogre (%s %s health %g)",
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, QS ("monster_ogre")) &&
		     (E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE) &&
		     QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_OGRE_ROCKET_MDL_) && (E (G->mg3mt_m1)->health == 200.0f);
		bi::sprintf (QS ("a rocket ogre (%s %s health %g)"),
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::PositionalHead (G->mg3mt_m1) && (G->xHeadUp == 33.0f) && (G->xHeadForward == 10.0f);
		bi::sprintf (QS ("its own head zone (%g up, %g forward, %g wide)"), G->xHeadUp, G->xHeadForward, G->xHeadRadius);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 21.0f;
		G->mg3mt_next = G->time + 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 21.0f)
	{
		QSETF (p, fld::health, 403250, 500.0f);
		G->mg3mt_h = E (p)->health;
		G->mg3mt_n = G->vr_mg3_rockets;
		QSETI (G->mg3mt_m1, fld::enemy, 403254, p);
		int os2 = G->self.ofs ();
		G->self = G->mg3mt_m1;
		qc::ai_face (game::self ());
		game::playFrame (game::Fn (fnum::ogre_nail1));
		G->self = game::Ent (os2);
		G->mg3mt_step = 22.0f;
		G->mg3mt_next = G->time + 0.449999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 22.0f)
	{
		int r = bi::find (G->world, fld::classname, QS ("ogre_missile")).ofs ();
		t0 = r != G->world.ofs () && qc::VR_Deflect_IsProjectile (Ent (r)) && (E (r)->owner == G->mg3mt_m1);
		bi::sprintf (QS ("its rocket in flight, a monster's missile to bat (%g)"), float (r != G->world.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 23.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 23.0f)
	{
		// (one volley made, more of its own may follow: it has an enemy now)
		float fired = G->vr_mg3_rockets - G->mg3mt_n;
		t0 = fired >= 2.0f;
		if (QI (t0))
		{
			t1 = qbi::floor (fired / 2.0f) * 2.0f;
			t1 = fired == t1;
		}
		t0 = t0 && t1;
		bi::sprintf (QS ("volleys of two rockets (%g)"), fired);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (p)->health < G->mg3mt_h;
		bi::sprintf (QS ("the player hurt (%g -> %g)"), G->mg3mt_h, E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		G->mg3mt_step = 24.0f;
		G->mg3mt_next = G->time + 2.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 24.0f)
	{
		// VR_Test_Check(mg3mt_m1.health <= 0 && mg3mt_m1.model == MG3_OGRE_ROCKET_MDL && mg3mt_m1.frame >= 112 &&
		t0 = (E (G->mg3mt_m1)->health <= 0.0f) && QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_OGRE_ROCKET_MDL_) &&
		     (E (G->mg3mt_m1)->frame >= 112.0f) && (E (G->mg3mt_m1)->frame <= 135.0f);
		bi::sprintf (QS ("killed: a corpse in its death frames (frame %g)"), E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float saws = 0.0f;
		int w = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		for (;;)
		{
			QCPP_LOOP ();
			if (!w)
				break;
			if (E (w)->weapon == WID_CHAINSAW)
			{
				saws = saws + 1.0f;
			}
			w = bi::find (Ent (w), fld::classname, QS ("thrown_weapon")).ofs ();
		}
		t0 = saws == 1.0f;
		bi::sprintf (QS ("its chainsaw dropped (%g)"), saws);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 30.0f)
	{
		if (!QI (qc::MG3_DemoDog_Available ()))
		{
			bi::dprint (QS ("mg3mtest: the Dawn of the Machine data is not there (no demo dog)\n"));
			G->mg3mt_step = 0.0f;
			QCPP_LEAVE ();
			return;
		}
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 192.0f, 0.0f);
		// (a grunt beside it)
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 0.0f, 192.0f, 40.0f);
		// (survives a grenade or two: hurt, not gone)
		QSETF (G->mg3mt_m2, fld::health, 403394, 300.0f);
		// mg3mt_m1.model == MG3_DEMODOG_MDL && mg3mt_m1.health == 25, sprintf("a demo dog (%s %s health %g)",
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, QS ("monster_dog")) &&
		     (E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_DEMODOG) &&
		     QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_DEMODOG_MDL_) && (E (G->mg3mt_m1)->health == 25.0f);
		bi::sprintf (QS ("a demo dog (%s %s health %g)"),
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 31.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 31.0f)
	{
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		G->mg3mt_killed = G->killed_monsters;
		G->mg3mt_h = E (G->mg3mt_m2)->health;
		G->mg3mt_total = G->vr_mg3_demo_blasts;
		G->vr_mg3_demo_watch = G->mg3mt_m2;
		G->vr_mg3_demo_nearest = 100000.0f;
		// (a shotgun blast's worth: not a gib for a rottweiler)
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 30.0f);
		t0 = (G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f;
		bi::sprintf (QS ("shot dead: its grenades spill (%g)"), G->vr_mg3_demo_grenades - G->mg3mt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->model, QS ("progs/h_dog.mdl")) && (G->killed_monsters == (G->mg3mt_killed + 1.0f));
		bi::sprintf (QS ("it burst (%s), counted (%g -> %g)"), E (G->mg3mt_m1)->model.bits (), G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 32.0f;
		G->mg3mt_next = G->time + 3.20000005f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 32.0f)
	{
		t0 = (G->vr_mg3_demo_blasts - G->mg3mt_total) == (G->vr_mg3_demo_grenades - G->mg3mt_n);
		bi::sprintf (QS ("its grenades went off (%g)"), G->vr_mg3_demo_blasts - G->mg3mt_total);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (G->mg3mt_m2)->health < G->mg3mt_h) || (G->vr_mg3_demo_nearest > 100.0f);
		bi::sprintf (QS ("the grunt beside it hurt by the nearest (%g units off): %g -> %g"),
		             G->vr_mg3_demo_nearest,
		             G->mg3mt_h,
		             E (G->mg3mt_m2)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_mg3_demo_watch = G->world;
		if (E (G->mg3mt_m2)->health > 0.0f)
		{
			qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 50.0f);
		}
		QSETF (p, fld::health, 403493, 500.0f);
		G->mg3mt_h = E (p)->health;
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 128.0f, 0.0f);
		G->mg3mt_step = 33.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 33.0f)
	{
		int os3 = G->self.ofs ();
		int oo3 = G->other.ofs ();
		G->self = G->mg3mt_m1;
		QSETI (G->self, fld::enemy, 403511, p);
		QSETV3 (G->self, fld::velocity, 403518, qbi::normalize (E (p)->origin - E (G->self)->origin) * 400.0f);
		QSETF (G->self, fld::flags, 403524, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		G->other = game::Ent (p);
		qc::Dog_JumpTouch ();
		G->self = game::Ent (os3);
		G->other = game::Ent (oo3);
		G->mg3mt_step = 34.0f;
		G->mg3mt_next = G->time + 0.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 34.0f)
	{
		t0 = (E (G->mg3mt_m1)->health <= 0.0f) && ((G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f) &&
		     (E (p)->health < G->mg3mt_h);
		bi::sprintf (QS ("its leap onto the player killed it: health %g, grenades %g, the player %g -> %g"),
		             E (G->mg3mt_m1)->health,
		             G->vr_mg3_demo_grenades - G->mg3mt_n,
		             G->mg3mt_h,
		             E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_h = E (p)->health;
		G->vr_mg3_demo_watch = game::Ent (p);
		G->vr_mg3_demo_nearest = 100000.0f;
		G->mg3mt_step = 37.0f;
		G->mg3mt_next = G->time + 3.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 37.0f)
	{
		bi::dprint (
		    bi::sprintf (QS ("mg3mtest: its grenades at the player's feet: the nearest %g units off, the player %g -> %g\n"),
		                 G->vr_mg3_demo_nearest,
		                 G->mg3mt_h,
		                 E (p)->health));
		G->vr_mg3_demo_watch = G->world;
		G->mg3mt_step = 35.0f;
		G->mg3mt_next = G->time;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 35.0f)
	{
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 96.0f, 0.0f);
		G->mg3mt_step = 36.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 36.0f)
	{
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		qc::PositionalHead (G->mg3mt_m1);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->mg3mt_m1)->angles.y);
		glm::vec3 head = (E (G->mg3mt_m1)->origin + (G->v_forward * G->xHeadForward)) +
		                 (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		float armed_77513 = qc::VR_Decap_Arm (G->mg3mt_m1, Ent (p), head, G->v_right * 400.0f, qk::QVR_DECAP_SWING);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 30.0f);
		qc::VR_Decap_After (G->mg3mt_m1);
		// VR_Test_Check(armed && mg3mt_m1.vr_headless && mg3mt_m1.model == MG3_DEMODOG_MDL && vr_mg3_demo_grenades - mg3mt_n >= 3,
		t0 = armed_77513 && E (G->mg3mt_m1)->vr_headless && QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_DEMODOG_MDL_) &&
		     ((G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f);
		bi::sprintf (QS ("beheaded: grenades %g, it lies headless (%s headless %g)"),
		             G->vr_mg3_demo_grenades - G->mg3mt_n,
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->vr_headless);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 40.0f)
	{
		if (!QI (qc::MG3_RKnight_Available ()))
		{
			bi::dprint (QS ("mg3mtest: the Dawn of the Machine data is not there (no ranged knight)\n"));
			G->mg3mt_step = 0.0f;
			QCPP_LEAVE ();
			return;
		}
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 36.0f, 256.0f, 0.0f);
		// mg3mt_m1.model == MG3_RKNIGHT_MDL && mg3mt_m1.health == 250 && !mg3mt_m1.th_melee, sprintf("a ranged knight "
		t0 = (QCPP_SEQ (E (G->mg3mt_m1)->classname, QS ("monster_ranged_knight")) &&
		      (E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_RANGED_KNIGHT) &&
		      QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_RKNIGHT_MDL_) && (E (G->mg3mt_m1)->health == 250.0f)) &&
		     !(E (G->mg3mt_m1)->th_melee);
		bi::sprintf (QS ("a ranged knight (%s %s health %g, no melee)"),
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::PositionalHead (G->mg3mt_m1) && (G->xHeadUp == 33.0f);
		t1 = G->xHeadForward == 7.0f;
		t0 = t0 && t1 && QCPP_SEQ (qc::VR_Decap_HeadModel (G->mg3mt_m1), QS ("progs/h_hellkn.mdl"));
		bi::sprintf (QS ("its own head zone (%g up, %g forward, %g wide), the death knight's head"),
		             G->xHeadUp,
		             G->xHeadForward,
		             G->xHeadRadius);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 41.0f;
		G->mg3mt_next = G->time + 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 41.0f)
	{
		QSETF (p, fld::health, 403708, 500.0f);
		G->mg3mt_h = E (p)->health;
		G->mg3mt_n = G->vr_mg3_diamonds;
		QSETI (G->mg3mt_m1, fld::enemy, 403712, p);
		int os4 = G->self.ofs ();
		G->self = G->mg3mt_m1;
		qc::ai_face (game::self ());
		game::playFrame (game::Fn (fnum::rknight_magicc1));
		G->self = game::Ent (os4);
		G->mg3mt_step = 42.0f;
		G->mg3mt_next = G->time + 0.800000012f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 42.0f)
	{
		int d = bi::find (G->world, fld::classname, QS ("knightspike")).ofs ();
		// VR_Test_Check(d != world && d.model == MG3_DIAMOND_MDL && d.owner == mg3mt_m1 && VR_Deflect_IsProjectile(d),
		t0 = ((d != G->world.ofs ()) && QCPP_SEQ (E (d)->model, G->MG3_DIAMOND_MDL_) && (E (d)->owner == G->mg3mt_m1)) &&
		     qc::VR_Deflect_IsProjectile (Ent (d));
		bi::sprintf (QS ("a diamond in flight, a monster's missile to bat (%s)"), E (d)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 43.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 43.0f)
	{
		float fan = G->vr_mg3_diamonds - G->mg3mt_n;
		t0 = fan >= 6.0f;
		bi::sprintf (QS ("a fan of six diamonds (%g so far)"), fan);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (p)->health < G->mg3mt_h;
		bi::sprintf (QS ("the player hurt (%g -> %g)"), G->mg3mt_h, E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 36.0f, 160.0f, 48.0f);
		G->mg3mt_step = 44.0f;
		G->mg3mt_next = G->time + 2.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 44.0f)
	{
		// VR_Test_Check(mg3mt_m1.health <= 0 && mg3mt_m1.model == MG3_RKNIGHT_MDL && mg3mt_m1.frame >= 42 && mg3mt_m1.frame <= 62,
		t0 = (E (G->mg3mt_m1)->health <= 0.0f) && QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_RKNIGHT_MDL_) &&
		     (E (G->mg3mt_m1)->frame >= 42.0f) && (E (G->mg3mt_m1)->frame <= 62.0f);
		bi::sprintf (QS ("killed: a corpse in its death frames (frame %g)"), E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 100.0f);
		t0 = QCPP_SEQ (E (G->mg3mt_m2)->model, QS ("progs/h_hellkn.mdl"));
		bi::sprintf (QS ("another gibbed: the death knight's head (%s)"), E (G->mg3mt_m2)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 10.0f)
	{
		bi::cvar_set (QS ("vr_test_spawn_flags"), Str (QI (bi::ftos (qk::MG3_CORPSE_A).bits ())));
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 33.0f, 128.0f, 0.0f);
		bi::cvar_set (QS ("vr_test_spawn_flags"), QS ("0"));
		G->mg3mt_step = 11.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 11.0f)
	{
		// VR_Test_Check(mg3mt_m1.solid == SOLID_NOT && mg3mt_m1.frame == MG3_HKNIGHT_DEATH1 + 11 && mg3mt_m1.health > 0,
		t0 = (E (G->mg3mt_m1)->solid == qk::SOLID_NOT) && (E (G->mg3mt_m1)->frame == 53.0f) &&
		     (E (G->mg3mt_m1)->health > 0.0f);
		bi::sprintf (QS ("the death knight lies as a corpse (solid %g frame %g health %g)"),
		             E (G->mg3mt_m1)->solid,
		             E (G->mg3mt_m1)->frame,
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int os = G->self.ofs ();
		G->self = G->mg3mt_m1;
		G->activator = game::Ent (p);
		qc::monster_use (game::self ());
		G->self = game::Ent (os);
		G->mg3mt_step = 12.0f;
		G->mg3mt_next = G->time + 2.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 12.0f)
	{
		// (mg3mt_m1.frame < MG3_HKNIGHT_DEATH1 || mg3mt_m1.frame > MG3_HKNIGHT_DEATHB1 + 8),
		t0 = (E (G->mg3mt_m1)->solid == qk::SOLID_SLIDEBOX) &&
		     (E (G->mg3mt_m1)->th_pain == game::Fn (fnum::hknight_pain)) &&
		     (E (G->mg3mt_m1)->th_run == game::Fn (fnum::hknight_run1)) &&
		     (E (G->mg3mt_m1)->frame < qk::MG3_HKNIGHT_DEATH1 || E (G->mg3mt_m1)->frame > 62.0f);
		bi::sprintf (QS ("woken, he rose and fights (solid %g frame %g)"), E (G->mg3mt_m1)->solid, E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3mt_m1)->classname, QS ("monster_demon1"))),
		                   QS ("killed, he bursts into a fiend"));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	G->mg3mt_step = 0.0f;
	QCPP_LEAVE ();
	return;
}

// vr_mg3_monsters_test.qc:473
void MG3_MT_KillInfected ()
{
	QCPP_FN (MG3_MT_KillInfected);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	float killed = G->killed_monsters;
	float n = 0.0f;
	float turned = G->vr_mg3_infected_turned;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::nextent (Ent (e)).ofs ();
		if (E (e)->vr_mg3_infected && (E (e)->health > 0.0f) && E (e)->takedamage)
		{
			n = n + 1.0f;
			qc::MG3_MT_Hurt (Ent (p), Ent (e), E (e)->health + 5.0f);
		}
		e = nx;
	}
	float t0 = ((G->vr_mg3_infected_turned - turned) == n) && (G->killed_monsters == killed);
	bi::sprintf (QS ("the map's %g infected killed: %g turned, kills %g -> %g"),
	             n,
	             G->vr_mg3_infected_turned - turned,
	             killed,
	             G->killed_monsters);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::MG3_MT_Total ();
}

// vr_mg3_monsters_test.qc:493
void MG3_MonstersTestFrame ()
{
	QCPP_FN (MG3_MonstersTestFrame);
	if (G->mg3mt_step && (G->time >= G->mg3mt_next))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		int oa = G->activator.ofs ();
		qc::MG3_MT_Step ();
		G->self = game::Ent (os);
		G->other = game::Ent (oo);
		G->activator = game::Ent (oa);
	}
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_mtest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_mg3_mtest"), QS ("0"));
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
			qc::MG3_MT_Report ();
			break;
		case 2:
			G->mg3mt_step = 1.0f;
			G->mg3mt_next = G->time;
			break;
		case 3:
			G->mg3mt_step = 10.0f;
			G->mg3mt_next = G->time;
			break;
		case 4:
			qc::MG3_MT_KillInfected ();
			break;
		case 5:
			G->mg3mt_step = 20.0f;
			G->mg3mt_next = G->time;
			break;
		case 6:
			G->mg3mt_step = 30.0f;
			G->mg3mt_next = G->time;
			break;
		case 7:
			G->mg3mt_step = 40.0f;
			G->mg3mt_next = G->time;
			break;
	}
	G->self = game::Ent (oldself);
	G->other = game::Ent (oldother);
	G->activator = game::Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
