// vr_mg_hub_test.cpp -- the game code of QuakeC's vr_mg_hub_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "gview/vr_mg_hub_test.h"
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
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int MG1_H_origin = 2726;
constexpr int holsterweapon0 = 141;
constexpr int holsterweaponflags0 = 153;
constexpr int holsterweaponinst0 = 131;
constexpr int holsterweapon1 = 142;
constexpr int holsterweaponflags1 = 154;
constexpr int holsterweaponinst1 = 132;
constexpr int holsterweapon2 = 143;
constexpr int holsterweaponflags2 = 155;
constexpr int holsterweaponinst2 = 133;
constexpr int holsterweapon3 = 144;
constexpr int holsterweaponflags3 = 156;
constexpr int holsterweaponinst3 = 134;
constexpr int holsterweapon4 = 145;
constexpr int holsterweaponflags4 = 157;
constexpr int holsterweaponinst4 = 135;
constexpr int holsterweapon5 = 146;
constexpr int holsterweaponflags5 = 158;
constexpr int holsterweaponinst5 = 136;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG1_H_Sink = 4728;
constexpr int MG1_H_Report = 4729;
constexpr int MG1_H_Unit = 4730;
constexpr int MG1_H_PuzzleDone = 4731;
constexpr int MG1_H_PuzzleOpen = 4732;
constexpr int MG1_H_Puzzle = 4733;
constexpr int MG1_H_NextExit = 4734;
constexpr int MG1_H_RouteAutorun = 4735;
constexpr int MG1_H_PresserThink = 4736;
constexpr int MG1_H_Presser = 4737;
constexpr int MG1_H_GridFrac = 4738;
constexpr int MG1_H_SpotIn = 4739;
constexpr int MG1_H_After = 4740;
constexpr int MG1_H_TestFrame = 4742;
constexpr int door_use = 2382;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_hub_test.qc:5
void MG1_H_Sink (Ent self)
{
	const FnFrame frame (fnum::MG1_H_Sink);
	self.set (&qfields::cnt, self->cnt + 1.0f);
}

// vr_mg_hub_test.qc:6
void MG1_H_Report ()
{
	QCPP_FN (MG1_H_Report);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	float count = 0.0f;
	float ghosts = 0.0f;
	float active = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("misc_rune_indicator")).ofs ();
	while (frame.turn () && e)
	{
		count = count + 1.0f;
		if (E (e)->alpha == 0.200000003f)
		{
			ghosts = ghosts + 1.0f;
		}
		else
		{
			active = active + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("misc_rune_indicator")).ofs ();
	}
	// dprint(sprintf("mghubtest: report map %s flags %g indicators %g active %g ghosts %g finalgate %g\n",mapname,serverflags,count,active,ghosts,!!find(world,classna
	float t0 = QCPP_ENOT (bi::find (G->world, fld::classname, QS ("hub_trigger_changelevel")).ofs ());
	bi::dprint (bi::sprintf (QS ("mghubtest: report map %s flags %g indicators %g active %g ghosts %g finalgate %g\n"),
	                         G->mapname,
	                         G->serverflags,
	                         count,
	                         active,
	                         ghosts,
	                         float (!t0)));
	// dprint(sprintf("mghubtest: player health %g max %g origin %v skill %g intermission %g armor %g items %g\n",p.health,p.max_health,p.origin,cvar_hget(cvarh_skill)
	bi::dprint (
	    bi::sprintf (QS ("mghubtest: player health %g max %g origin %v skill %g intermission %g armor %g items %g\n"),
	                 E (p)->health,
	                 E (p)->max_health,
	                 E (p)->origin,
	                 qbi::cvar_hget (G->cvarh_skill),
	                 G->intermission_running,
	                 E (p)->armorvalue,
	                 E (p)->items));
	// dprint(sprintf("mghubtest: hands shells %g weapons %g/%g clips %g/%g ids %g/%g\n",p.ammo_shells,p.weapon,p.weapon2,p.weaponinst.wi_clip,p.weaponinst2.wi_clip,p.
	bi::dprint (bi::sprintf (QS ("mghubtest: hands shells %g weapons %g/%g clips %g/%g ids %g/%g\n"),
	                         E (p)->ammo_shells,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (E (p)->weaponinst)->wi_clip,
	                         E (E (p)->weaponinst2)->wi_clip,
	                         E (E (p)->weaponinst)->wi_uid,
	                         E (E (p)->weaponinst2)->wi_uid));
	bi::dprint (bi::sprintf (QS ("mghubtest: holster0 weapon %g clip %g id %g\n"),
	                         E (p)->holsterweapon0,
	                         E (E (p)->holsterweaponinst0)->wi_clip,
	                         E (E (p)->holsterweaponinst0)->wi_uid));
	bi::dprint (bi::sprintf (QS ("mghubtest: holster1 weapon %g clip %g id %g\n"),
	                         E (p)->holsterweapon1,
	                         E (E (p)->holsterweaponinst1)->wi_clip,
	                         E (E (p)->holsterweaponinst1)->wi_uid));
	bi::dprint (bi::sprintf (QS ("mghubtest: holster2 weapon %g clip %g id %g\n"),
	                         E (p)->holsterweapon2,
	                         E (E (p)->holsterweaponinst2)->wi_clip,
	                         E (E (p)->holsterweaponinst2)->wi_uid));
	bi::dprint (bi::sprintf (QS ("mghubtest: holster3 weapon %g clip %g id %g\n"),
	                         E (p)->holsterweapon3,
	                         E (E (p)->holsterweaponinst3)->wi_clip,
	                         E (E (p)->holsterweaponinst3)->wi_uid));
	bi::dprint (bi::sprintf (QS ("mghubtest: holster4 weapon %g clip %g id %g\n"),
	                         E (p)->holsterweapon4,
	                         E (E (p)->holsterweaponinst4)->wi_clip,
	                         E (E (p)->holsterweaponinst4)->wi_uid));
	bi::dprint (bi::sprintf (QS ("mghubtest: holster5 weapon %g clip %g id %g\n"),
	                         E (p)->holsterweapon5,
	                         E (E (p)->holsterweaponinst5)->wi_clip,
	                         E (E (p)->holsterweaponinst5)->wi_uid));
}

// vr_mg_hub_test.qc:21
void MG1_H_Unit ()
{
	QCPP_FN (MG1_H_Unit);
	if (QI (QCPP_SNE (G->mapname, QS ("hub"))))
	{
		bi::dprint (QS ("mghubtest: unit needs Machine hub\n"));
		return;
	}
	int caller = G->self.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	float flags = G->serverflags;
	qc::VR_Test_Begin (QS ("mghubtest"));
	float i = 1.0f;
	float bit = 1.0f;
	int sink = bi::spawn ().ofs ();
	Ent (sink).set (&qfields::targetname, QS ("mghub_test_sink"));
	Ent (sink).set (&qfields::use, game::Fn (fnum::MG1_H_Sink));
	while (frame.turn () && (i <= 5.0f))
	{
		int rune = bi::spawn ().ofs ();
		G->self = Ent (rune);
		Ent (rune).set (&qfields::classname, QS ("item_sigil"));
		Ent (rune).set (&qfields::spawnflags, bit);
		int t1 = QCPP_ADDRESS (rune, fld::target, 345693);
		QCPP_STOREP (t1, E (sink)->targetname);
		qc::MG1_item_sigil (game::self ());
		G->other = Ent (p);
		G->serverflags = 0.0f;
		Ent (rune).set (&qfields::MG1_rune_locked, 1.0f);
		qc::MG1_sigil_touch ();
		qc::VR_Test_Check (float ((G->serverflags == 0.0f) && QCPP_SNE (E (rune)->model, QS (""))),
		                   QS ("locked rune refuses collection"));
		Ent (rune).set (&qfields::MG1_rune_locked, 0.0f);
		qc::itemTouch ();
		qc::VR_Test_Check (float (((float)((int)G->serverflags & (int)31.0f) == bit) && (qc::MG1_LastRune () == bit)),
		                   QS ("rune records owned bit plus last pickup"));
		qc::itemTouch ();
		qc::VR_Test_Check (float (E (sink)->cnt == i), QS ("rune target fires exactly once"));
		int spot = qc::MG1_ReturnSpawn ().ofs ();
		// VR_Test_Check(spot.netname == sprintf("start_%g", i) && MG1_LastRune() == 0 && (serverflags & 31) == bit,"return chooses authored spot and clears only last-pick
		float t0 = E (spot)->netname.bits ();
		qc::VR_Test_Check (float (QCPP_SEQ (QI (t0), bi::sprintf (QS ("start_%g"), i).id ()) &&
		                          (qc::MG1_LastRune () == 0.0f) && ((float)((int)G->serverflags & (int)31.0f) == bit)),
		                   QS ("return chooses authored spot and clears only last-pickup bits"));
		bi::remove (Ent (rune));
		bit = bit * 2.0f;
		i = i + 1.0f;
	}
	G->serverflags = flags;
	bi::remove (Ent (sink));
	G->self = Ent (caller);
	qc::VR_Test_Verdict ();
}

// vr_mg_hub_test.qc:43
void MG1_H_PuzzleDone ()
{
	QCPP_FN (MG1_H_PuzzleDone);
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int manager = G->self.ofs ();
	int p = E (G->self)->MG1_H_player.ofs ();
	int door = bi::find (G->world, fld::targetname, QS ("rune_shell")).ofs ();
	float opened = 0.0f;
	while (frame.turn () && door)
	{
		int t0 = QI (QCPP_SEQ (E (door)->classname, QS ("door")));
		if (t0)
		{
			t1 = QI (E (door)->use == game::Fn (fnum::door_use));
		}
		if (QF (t0) && QF (t1))
		{
			t0 = QI (qbi::vlen ((E (door)->origin - E (door)->MG1_H_origin) - E (door)->dest2) < 0.100000001f);
			if (t0)
			{
				t1 = QI (E (door)->speed == 500.0f);
			}
			if (QF (t0) && QF (t1))
			{
				opened = opened + 1.0f;
			}
		}
		door = bi::find (Ent (door), fld::targetname, QS ("rune_shell")).ofs ();
	}
	qc::VR_Test_Check (float (opened == 8.0f), QS ("all eight authored shell panels move by dest2 at speed500"));
	int rune = bi::find (G->world, fld::classname, QS ("item_sigil")).ofs ();
	qc::VR_Test_Check (float (!E (rune)->MG1_rune_locked), QS ("authored shell button unlocks physical rune pickup"));
	G->self = Ent (rune);
	G->other = Ent (p);
	qc::MG1_sigil_touch ();
	qc::VR_Test_Check (float ((float)((int)G->serverflags & (int)2.0f) && (qc::MG1_LastRune () == 2.0f) &&
	                          QCPP_SEQ (E (rune)->model, QS (""))),
	                   QS ("unlocked physical rune awards second episode and runs targets"));
	qc::VR_Test_VerdictPart (QS ("puzzle"));
	bi::remove (Ent (manager));
}

// vr_mg_hub_test.qc:60
void MG1_H_PuzzleOpen ()
{
	QCPP_FN (MG1_H_PuzzleOpen);
	float t1;
	int manager = G->self.ofs ();
	int p = E (G->self)->MG1_H_player.ofs ();
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::classname, QS ("mge2m2_electrode_target")).ofs ())),
	                   QS ("all four matched electrode endpoints removed after physical presses"));
	int counter = bi::find (G->world, fld::targetname, QS ("electrode_counter")).ofs ();
	float t0 = QCPP_ENOT (counter);
	if (!QI (t0))
	{
		t1 = E (counter)->count == 0.0f;
	}
	qc::VR_Test_Check (float (t0 || t1), QS ("authored delayed relays complete four-input counter"));
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, QS ("electrode_fx_repeater")).ofs ())),
	                   QS ("counter cancels authored repeating electrode lightning"));
	int enemy = bi::nextent (G->world).ofs ();
	while (frame.turn () && enemy)
	{
		int next = bi::nextent (Ent (enemy)).ofs ();
		t0 = (float)((int)E (enemy)->flags & (int)qk::FL_MONSTER) && (E (enemy)->health > 0.0f);
		if (QI (t0))
		{
			G->self = Ent (enemy);
			qc::T_Damage (Ent (enemy), Ent (p), Ent (p), 100000.0f);
		}
		enemy = next;
	}
	int door = bi::find (G->world, fld::targetname, QS ("rune_shell")).ofs ();
	float panels = 0.0f;
	while (frame.turn () && door)
	{
		t0 = QCPP_SEQ (E (door)->classname, QS ("door")) && (E (door)->use == game::Fn (fnum::door_use));
		if (QI (t0))
		{
			t0 = QF (QCPP_ADDRESS (door, fld::MG1_H_origin, 345885));
			QCPP_STOREPV3 (QI (t0), E (door)->origin);
			panels = panels + 1.0f;
		}
		door = bi::find (Ent (door), fld::targetname, QS ("rune_shell")).ofs ();
	}
	qc::VR_Test_Check (float (panels == 8.0f), QS ("eight authored rune egg panels retained"));
	int button = bi::find (G->world, fld::classname, QS ("func_button")).ofs ();
	while (frame.turn ())
	{
		if (button)
		{
			t0 = QCPP_SNE (E (button)->target, QS ("open_rune_shell"));
		}
		t0 = QF (button) && t0;
		if (!QI (t0))
			break;
		button = bi::find (Ent (button), fld::classname, QS ("func_button")).ofs ();
	}
	G->self = Ent (button);
	G->other = Ent (p);
	QCALLD (E (button)->handtouch);
	G->self = Ent (manager);
	game::self ().set (&qfields::think, game::Fn (fnum::MG1_H_PuzzleDone));
	game::self ().set (&qfields::nextthink, G->time + 2.5f);
}

// vr_mg_hub_test.qc:82
void MG1_H_Puzzle ()
{
	QCPP_FN (MG1_H_Puzzle);
	float t1;
	if (QI (QCPP_SNE (G->mapname, QS ("mge2m2"))))
	{
		bi::dprint (QS ("mghubtest: puzzle needs mge2m2\n"));
		return;
	}
	int caller = G->self.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_Test_Begin (QS ("mghubtest"));
	int rune = bi::find (G->world, fld::classname, QS ("item_sigil")).ofs ();
	qc::VR_Test_Check (E (rune)->MG1_rune_locked, QS ("rune starts locked after authored fixer delay"));
	float flags = G->serverflags;
	G->self = Ent (rune);
	G->other = Ent (p);
	QCALLD (E (rune)->handtouch);
	qc::VR_Test_Check (float (QCPP_ENOT (E (rune)->carry_player) && (G->serverflags == flags)),
	                   QS ("locked physical object cannot be grabbed or collected"));
	qc::MG1_sigil_touch ();
	float t0 = G->serverflags == flags;
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (rune)->model, QS (""));
	}
	qc::VR_Test_Check (float (t0 && t1), QS ("locked carry callback cannot bypass puzzle"));
	int b = bi::find (G->world, fld::classname, QS ("mge2m2_electrode_button")).ofs ();
	float buttons = 0.0f;
	while (frame.turn () && b)
	{
		G->self = Ent (b);
		G->other = Ent (p);
		buttons = buttons + 1.0f;
		if (buttons == 2.0f)
		{
			QCALLD (E (b)->vr_wpntouch);
		}
		else if (buttons == 3.0f)
		{
			qc::VR_Button_PressBy (Ent (p), qk::cVR_OffHand, Ent (b));
		}
		else
		{
			QCALLD (E (b)->handtouch);
		}
		t0 = E (b)->MG1_electrode_pressed;
		qc::VR_Test_Check (float (t0 && (E (b)->state == qk::STATE_UP)),
		                   QS ("physical electrode button invokes native once-only effect"));
		b = bi::find (Ent (b), fld::classname, QS ("mge2m2_electrode_button")).ofs ();
	}
	qc::VR_Test_Check (float (buttons == 4.0f), QS ("all four authored electrodes retained"));
	b = bi::find (G->world, fld::classname, QS ("func_button")).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QCPP_SNE (E (b)->target, QS ("rune_shell_plinth_unlock"));
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::classname, QS ("func_button")).ofs ();
	}
	G->self = Ent (b);
	G->other = Ent (p);
	QCALLD (E (b)->handtouch);
	int manager = bi::spawn ().ofs ();
	Ent (manager).set (&qfields::MG1_H_player, Ent (p));
	Ent (manager).set (&qfields::think, game::Fn (fnum::MG1_H_PuzzleOpen));
	Ent (manager).set (&qfields::nextthink, G->time + 17.0f);
	G->self = Ent (caller);
}

// vr_mg_hub_test.qc:108
Ent MG1_H_NextExit (float alt)
{
	QCPP_FN (MG1_H_NextExit);
	int e = G->world.ofs ();
	int first = G->world.ofs ();
	float i = 1.0f;
	float bit = 1.0f;
	float t0 = QCPP_SEQ (G->mapname, QS ("hub"));
	if (QI (t0))
	{
		e = bi::find (G->world, fld::classname, QS ("hub_trigger_changelevel")).ofs ();
		while (frame.turn () && QCPP_ENOT (e) && (i <= 5.0f))
		{
			t0 = (float)((int)G->serverflags & (int)bit);
			if (!QI (t0))
			{
				e = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
				while (frame.turn ())
				{
					if (e)
					{
						t0 = E (e)->map.bits ();
						t0 = QCPP_SNE (QI (t0), bi::sprintf (QS ("mge%gm1"), i).id ());
					}
					t0 = QF (e) && t0;
					if (!QI (t0))
						break;
					e = bi::find (Ent (e), fld::classname, QS ("trigger_changelevel")).ofs ();
				}
			}
			bit = bit * 2.0f;
			i = i + 1.0f;
		}
		return Ent (e);
	}
	first = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
	if (!QI (alt))
	{
		return Ent (first);
	}
	e = first;
	while (frame.turn ())
	{
		if (e)
		{
			t0 = QCPP_SEQ (E (e)->map, E (first)->map);
		}
		t0 = QF (e) && t0;
		if (!QI (t0))
			break;
		e = bi::find (Ent (e), fld::classname, QS ("trigger_changelevel")).ofs ();
	}
	return Ent (e);
}

// vr_mg_hub_test.qc:133
void MG1_H_RouteAutorun ()
{
	QCPP_FN (MG1_H_RouteAutorun);
	float stage = qbi::cvar_hget (G->cvarh_vr_mg_route_stage);
	bool t1 = G->time < 1.0f;
	if ((((!stage) || G->MG1_H_autoran) || t1) || QCPP_ENOT (bi::find (G->world, fld::classname, QS ("player")).ofs ()))
	{
		return;
	}
	G->MG1_H_autoran = 1.0f;
	// (MG3: M3-29's sweep)
	bi::localcmd (bi::sprintf (QS ("exec %s%g.cfg\n"),
	                           qc::MG3_Campaign () != 0.0f ? QS ("mg3route").id () : QS ("mg1route").id (),
	                           stage));
}

// vr_mg_hub_test.qc:145
void MG1_H_PresserThink (Ent self)
{
	QCPP_FN (MG1_H_PresserThink);
	float t1;
	int t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	self.set (&qfields::nextthink, G->time);
	if (G->intermission_running != self->MG1_H_inter)
	{
		bi::dprint (
		    bi::sprintf (QS ("mghubtest: intermission %g next %s map %s\n"), G->intermission_running, G->nextmap, G->mapname));
		t1 = QCPP_SEQ (G->nextmap, QS ("start"));
		t0 = QI ((G->intermission_running >= 2.0f) && t1);
		if (t0)
		{
			t1 = qc::MG1_Campaign ();
			if (!(t1 != 0.0f))
			{
				F (OFS_RETURN) = qc::MG3_Campaign ();
			}
			t1 = t1 || F (OFS_RETURN);
		}
		if (QF (t0) && t1 && !G->coop && (G->intermission_running >= 3.0f || !self->MG1_H_text))
		{
			bi::localcmd (Str (qc::MG3_Campaign () != 0.0f ? QS ("exec mg3route_end.cfg\n").id ()
			                                               : QS ("exec mg1route_end.cfg\n").id ()));
		}
		self.set (&qfields::MG1_H_inter, G->intermission_running);
	}
	t0 = QI ((bi::strlen (G->MG_intermissiontext) > 0.0f) || (bi::strlen (E (G->world)->endtext) > 0.0f));
	self.set (&qfields::MG1_H_text, QF (t0));
	// (cnt: a watcher only, a test pressing for itself: MG3 route request 38)
	t1 = self->cnt;
	if ((G->time < self->ltime) || t1)
	{
		return;
	}
	t0 = QI (G->intermission_running && (G->time >= G->intermission_exittime));
	if (!t0)
	{
		if (p)
		{
			t1 = E (p)->deadflag >= qk::DEAD_DEAD;
		}
		t1 = QF (p) && t1;
	}
	if (QF (t0) || t1)
	{
		bi::dprint (
		    bi::sprintf (QS ("mghubtest: press (intermission %g dead %g)\n"), G->intermission_running, E (p)->deadflag));
		bi::localcmd (QS ("+jump\nwait\n-jump\n"));
		self.set (&qfields::ltime, G->time + 1.5f);
	}
}

// vr_mg_hub_test.qc:163
void MG1_H_Presser ()
{
	QCPP_FN (MG1_H_Presser);
	if (QI (bi::find (G->world, fld::classname, QS ("mghub_presser")).bits ()))
	{
		return;
	}
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, QS ("mghub_presser"));
	Ent (e).set (&qfields::think, game::Fn (fnum::MG1_H_PresserThink));
	Ent (e).set (&qfields::nextthink, G->time);
}

// vr_mg_hub_test.qc:168
float MG1_H_GridFrac (float i)
{
	const FnFrame frame (fnum::MG1_H_GridFrac);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	if (i == 0.0f)
	{
		ternary = 0.5f;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = 0.25f;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = 0.75f;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = 0.0f;
			}
			else
			{
				ternary_77503 = 1.0f;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_mg_hub_test.qc:171
glm::vec3 MG1_H_SpotIn (Ent t, Ent p)
{
	QCPP_FN (MG1_H_SpotIn);
	glm::vec3 at;
	glm::vec3 lo = (E (t)->absmin - E (p)->maxs) + glm::vec3 (2.0f, 2.0f, 2.0f);
	glm::vec3 hi = (E (t)->absmax - E (p)->mins) - glm::vec3 (2.0f, 2.0f, 2.0f);
	G->MG1_H_spotfound = 0.0f;
	float fx = 0.0f;
	while (frame.turn () && (fx <= 4.0f))
	{
		float fy = 0.0f;
		while (frame.turn () && (fy <= 4.0f))
		{
			float fz = 0.0f;
			while (frame.turn () && (fz <= 4.0f))
			{
				float t0 = hi.x - lo.x;
				at.x = lo.x + (t0 * qc::MG1_H_GridFrac (fx));
				t0 = hi.y - lo.y;
				at.y = lo.y + (t0 * qc::MG1_H_GridFrac (fy));
				t0 = hi.z - lo.z;
				at.z = lo.z + (t0 * qc::MG1_H_GridFrac (fz));
				bi::tracebox (at, E (p)->mins, E (p)->maxs, at, 0.0f, p);
				if ((!G->trace_startsolid) && (!G->trace_allsolid))
				{
					G->MG1_H_spotfound = 1.0f;
					return at;
				}
				fz = fz + 1.0f;
			}
			fy = fy + 1.0f;
		}
		fx = fx + 1.0f;
	}
	return ((E (t)->absmin + E (t)->absmax) * 0.5f) - ((E (p)->mins + E (p)->maxs) * 0.5f);
}

// vr_mg_hub_test.qc:193
void MG1_H_After ()
{
	QCPP_FN (MG1_H_After);
	F (OFS_PARM0) = G->cvarh_vr_mg_hub_stage;
	QCPP_BUILTIN (346313, 1, 241); // cvar_hget
	bi::sprintf (QS ("exec mghub_after%g.cfg\n"), F (OFS_RETURN));
	bi::localcmd (Str (QI (F (OFS_RETURN))));
}

// vr_mg_hub_test.qc:194
void MG1_H_Route (float request)
{
	QCPP_ENTERF (4741);
	float hadtext, t0, t1;
	int caller, p, rune, exit, gate, dest, ternary, ternary_77507, gate_77508, walk, m, mk, dest_77513, ternary_77514,
	    ternary_77515, ternary_77516, ternary_77517, gate_77518;
	glm::vec3 v0;
	caller = G->self.ofs ();
	p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	G->activator = Ent (p);
	G->other = Ent (p);
	if (request == 4.0f)
	{
		rune = bi::find (G->world, fld::classname, QS ("item_sigil")).ofs ();
		// if(rune) { self = rune; MG1_sigil_touch(); dprint(sprintf("mghubtest: actual rune %g map %s flags %g locked %g\n",rune.spawnflags,mapname,serverflags,rune.MG1_r
		if (rune)
		{
			G->self = Ent (rune);
			qc::MG1_sigil_touch ();
			bi::dprint (bi::sprintf (QS ("mghubtest: actual rune %g map %s flags %g locked %g\n"),
			                         E (rune)->spawnflags,
			                         G->mapname,
			                         G->serverflags,
			                         E (rune)->MG1_rune_locked));
		}
	}
	else if (request == 20.0f)
	{
		qc::MG_ProgressTest (8.0f);
		QSETF (p, fld::holsterweapon0, 346351, WID_SHOTGUN);
		QSETF (p, fld::holsterweaponflags0, 346353, 0.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (WID_SHOTGUN, 1.0f, 0.0f).ofs ();
		QSETI (p, fld::holsterweaponinst0, 346359, I (OFS_RETURN));
		QSETF (p, fld::holsterweapon1, 346361, WID_SHOTGUN);
		QSETF (p, fld::holsterweaponflags1, 346363, 0.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (WID_SHOTGUN, 2.0f, 0.0f).ofs ();
		QSETI (p, fld::holsterweaponinst1, 346369, I (OFS_RETURN));
		QSETF (p, fld::holsterweapon2, 346371, WID_SHOTGUN);
		QSETF (p, fld::holsterweaponflags2, 346373, 0.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (WID_SHOTGUN, 3.0f, 0.0f).ofs ();
		QSETI (p, fld::holsterweaponinst2, 346379, I (OFS_RETURN));
		// p.holsterweapon3 = WID_SHOTGUN; p.holsterweaponflags3 = 0; p.holsterweaponinst3 = WeaponInst_Carried(WID_SHOTGUN, 4, 0);
		QSETF (p, fld::holsterweapon3, 346381, 4.0f);
		QSETF (p, fld::holsterweaponflags3, 346383, 0.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (4.0f, 4.0f, 0.0f).ofs ();
		QSETI (p, fld::holsterweaponinst3, 346389, I (OFS_RETURN));
		QSETF (p, fld::holsterweapon4, 346391, WID_SHOTGUN);
		QSETF (p, fld::holsterweaponflags4, 346393, 0.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (WID_SHOTGUN, 5.0f, 0.0f).ofs ();
		QSETI (p, fld::holsterweaponinst4, 346399, I (OFS_RETURN));
		QSETF (p, fld::holsterweapon5, 346401, WID_SHOTGUN);
		QSETF (p, fld::holsterweaponflags5, 346403, 0.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (WID_SHOTGUN, 6.0f, 0.0f).ofs ();
		QSETI (p, fld::holsterweaponinst5, 346409, I (OFS_RETURN));
		bi::dprint (QS ("mghubtest: seeded all six independent holster clips/ids; hold both grips for hand carry\n"));
	}
	else
	{
		t0 = request == 5.0f;
		if (QI (t0))
		{
			exit = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
			for (;;)
			{
				QCPP_LOOP ();
				if (exit)
				{
					t0 = QCPP_SNE (E (exit)->map, QS ("hub"));
				}
				t0 = QF (exit) && t0;
				if (!QI (t0))
					break;
				exit = bi::find (Ent (exit), fld::classname, QS ("trigger_changelevel")).ofs ();
			}
			if (exit)
			{
				G->self = Ent (exit);
				qc::changelevel_touch ();
				bi::dprint (bi::sprintf (QS ("mghubtest: actual return exit next %s\n"), G->nextmap));
			}
		}
		else if (request == 6.0f)
		{
			gate = bi::find (G->world, fld::classname, QS ("hub_trigger_changelevel")).ofs ();
			if (gate)
			{
				G->self = Ent (gate);
				qc::changelevel_touch ();
				bi::dprint (bi::sprintf (QS ("mghubtest: actual final gate next %s\n"), G->nextmap));
				qc::MG1_H_After ();
			}
		}
		else
		{
			t0 = (request == 16.0f) || (request == 17.0f);
			if (t0 || (request == 18.0f))
			{
				t0 = request == 16.0f;
				if (QI (t0))
				{
					ternary = QS ("mge1m3").id ();
				}
				else
				{
					t0 = request == 17.0f;
					if (QI (t0))
					{
						ternary_77507 = QS ("mge1m2").id ();
					}
					else
					{
						ternary_77507 = QS ("start").id ();
					}
					ternary = ternary_77507;
				}
				dest = ternary;
				gate_77508 = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
				for (;;)
				{
					QCPP_LOOP ();
					if (gate_77508)
					{
						t0 = QCPP_SNE (E (gate_77508)->map, dest);
					}
					t0 = QF (gate_77508) && t0;
					if (!QI (t0))
						break;
					gate_77508 = bi::find (Ent (gate_77508), fld::classname, QS ("trigger_changelevel")).ofs ();
				}
				if (gate_77508)
				{
					G->self = Ent (gate_77508);
					qc::changelevel_touch ();
					bi::dprint (bi::sprintf (QS ("mghubtest: actual route exit next %s\n"), G->nextmap));
				}
			}
			else
			{
				t1 = request == 32.0f;
				if ((request == 30.0f) || t1)
				{
					walk = qc::MG1_H_NextExit (float (request == 32.0f)).ofs ();
					if (walk)
					{
						bi::setorigin (Ent (p), qc::MG1_H_SpotIn (Ent (walk), Ent (p)));
						if (!QI (G->MG1_H_spotfound))
						{
							QSETF (p, fld::movetype, 346515, qk::MOVETYPE_NOCLIP);
						}
						bi::dprint (bi::sprintf (QS ("mghubtest: walk spot %v fits %g exit box %v %v player %v %v\n"),
						                         E (p)->origin,
						                         G->MG1_H_spotfound,
						                         E (walk)->absmin,
						                         E (walk)->absmax,
						                         E (p)->mins,
						                         E (p)->maxs));
						QSETV3 (p, fld::velocity, 346527, glm::vec3 (0.0f, 0.0f, 0.0f));
						bi::dprint (bi::sprintf (QS ("mghubtest: walk %s %s -> %s skill %g flags %g\n"),
						                         G->mapname,
						                         E (walk)->classname.bits (),
						                         E (walk)->map.bits (),
						                         qbi::cvar_hget (G->cvarh_skill),
						                         G->serverflags));
						qc::MG1_H_Presser ();
					}
					else
					{
						bi::dprint (bi::sprintf (QS ("mghubtest: walk %s no open exit\n"), G->mapname));
					}
				}
				else if (request == 35.0f)
				{
					qc::MG1_H_Presser ();
				}
				else if (request == 36.0f)
				{
					t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE);
					QSETF (p, fld::flags, 346558, t0);
					qc::T_Damage (Ent (p), G->world, G->world, E (p)->health + 1000.0f);
					bi::dprint (
					    bi::sprintf (QS ("mghubtest: died health %g deadflag %g\n"), E (p)->health, E (p)->deadflag));
					qc::MG1_H_Presser ();
				}
				else
				{
					if (request == 37.0f)
					{
						RadiusList inRange (E (p)->origin, 500.0f);
						m = inRange.next ();
						for (;;)
						{
							QCPP_LOOP ();
							if (!m)
								goto s346715;
							if ((float)((int)E (m)->flags & (int)qk::FL_MONSTER) != 0.0f)
							{
								bi::dprint (
								    bi::sprintf (QS ("mghubtest: monster %s health %g dist %g enemy %s frame %g\n"),
								                 E (m)->classname.bits (),
								                 E (m)->health,
								                 qbi::vlen (E (m)->origin - E (p)->origin),
								                 E (E (m)->enemy)->classname.bits (),
								                 E (m)->frame));
							}
							m = inRange.next ();
						}
					}
					if (request == 38.0f)
					{
						bi::makevectors (E (p)->v_angle);
						mk = bi::spawn ().ofs ();
						v0 = E (p)->origin;
						bi::setorigin (Ent (mk),
						               (v0 + (G->v_forward * qbi::cvar_hget (G->cvarh_vr_test_spawn_dist))) +
						                   glm::vec3 (0.0f, 0.0f, 24.0f));
						QSETF (mk, fld::angles_y, 346620, E (p)->v_angle.y + 180.0f);
						QSETI (mk, fld::classname, 346622, QS ("monster_ogre_marksman").id ());
						G->self = Ent (mk);
						qc::monster_ogre_marksman (game::self ());
						bi::dprint (bi::sprintf (QS ("mghubtest: spawned %s model %s health %g\n"),
						                         E (mk)->classname.bits (),
						                         E (mk)->model.bits (),
						                         E (mk)->health));
					}
					else if (request == 7.0f)
					{
						G->self = Ent (p);
						if (G->intermission_running != 0.0f)
						{
							t0 = bi::strlen (G->MG_intermissiontext);
							hadtext = t0 + bi::strlen (E (G->world)->endtext);
							qc::ExitIntermission ();
							if (hadtext && (G->intermission_running == 2.0f))
							{
								qc::ExitIntermission ();
								t0 = G->intermission_running == 3.0f;
								if (QI (t0))
								{
									t1 = (float)((int)G->serverflags & (int)31.0f) == 31.0f;
								}
								t0 = t0 && t1;
								if (t0 && QCPP_SNE (G->nextmap, QS ("start")))
								{
									qc::ExitIntermission ();
								}
							}
						}
						qc::MG1_H_After ();
					}
					else if ((request >= 11.0f) && (request <= 15.0f))
					{
						t0 = request == 11.0f;
						if (QI (t0))
						{
							ternary_77514 = QS ("mge1m1").id ();
						}
						else
						{
							t0 = request == 12.0f;
							if (QI (t0))
							{
								ternary_77515 = QS ("mge2m1").id ();
							}
							else
							{
								t0 = request == 13.0f;
								if (QI (t0))
								{
									ternary_77516 = QS ("mge3m1").id ();
								}
								else
								{
									t0 = request == 14.0f;
									if (QI (t0))
									{
										ternary_77517 = QS ("mge4m1").id ();
									}
									else
									{
										ternary_77517 = QS ("mge5m1").id ();
									}
									ternary_77516 = ternary_77517;
								}
								ternary_77515 = ternary_77516;
							}
							ternary_77514 = ternary_77515;
						}
						dest_77513 = ternary_77514;
						gate_77518 = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
						for (;;)
						{
							QCPP_LOOP ();
							if (gate_77518)
							{
								t0 = QCPP_SNE (E (gate_77518)->map, dest_77513);
							}
							t0 = QF (gate_77518) && t0;
							if (!QI (t0))
								break;
							gate_77518 = bi::find (Ent (gate_77518), fld::classname, QS ("trigger_changelevel")).ofs ();
						}
						if (gate_77518)
						{
							G->self = Ent (gate_77518);
							qc::changelevel_touch ();
							bi::dprint (bi::sprintf (QS ("mghubtest: actual episode gate next %s\n"), G->nextmap));
							qc::MG1_H_After ();
						}
						else
						{
							bi::dprint (QS ("mghubtest: missing or sealed episode gate\n"));
						}
					}
				}
			}
		}
	}
s346715:
	G->self = Ent (caller);
	QCPP_LEAVE ();
	return;
}

// vr_mg_hub_test.qc:282
void MG1_H_TestFrame ()
{
	QCPP_FN (MG1_H_TestFrame);
	qc::MG1_H_RouteAutorun ();
	float request = qbi::cvar_hget (G->cvarh_vr_mg_hub_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_mg_hub_test"), QS ("0"));
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::dprint (QS ("mghubtest: Machine developer campaign required\n"));
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	switch (qcpp_case (request))
	{
		case 1:
			qc::MG1_H_Unit ();
			break;
		case 2:
			qc::MG1_H_Puzzle ();
			break;
		case 3:
			qc::MG1_H_Report ();
			break;
		default:
			qc::MG1_H_Route (request);
			break;
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
