// vr_mg_hub_test.cpp -- the game code of QuakeC's vr_mg_hub_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "gview/vr_mg_hub_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int nextent = 41;
constexpr int localcmd = 39;
constexpr int strlen = 60;
constexpr int tracebox = 208;
constexpr int setorigin = 3;
constexpr int findradius = 20;
constexpr int makevectors = 2;
constexpr int cvar_set = 49;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_hub_test.qc:5
void MG1_H_Sink ()
{
	const FnFrame frame (fnum::MG1_H_Sink, 5);
	const Ent self = game::self ();
	// void() MG1_H_Sink = { self.cnt++; };
	self.set (&qfields::cnt, self->cnt + 1.0f);
}

// vr_mg_hub_test.qc:6
void MG1_H_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_Report, 4);
	float count, ghosts, active, t0;
	int p, e;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// float count = 0, ghosts = 0, active = 0;
	count = 0.0f;
	ghosts = 0.0f;
	active = 0.0f;
	// entity e = find(world, classname, "misc_rune_indicator");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(61488, "misc_rune_indicator"));
	// while(e) { count++; if(e.alpha == 0.2) ghosts++; else active++; e = find(e, classname, "misc_rune_indicator"); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		count = count + 1.0f;
		if (E(e)->alpha == 0.200000003f)
		{
			ghosts = ghosts + 1.0f;
		}
		else
		{
			active = active + 1.0f;
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(61488, "misc_rune_indicator"));
	}
	// dprint(sprintf("mghubtest: report map %s flags %g indicators %g active %g ghosts %g finalgate %g\n",mapname,serverflags,count,active,ghosts,!!find(world,classna
	t0 = QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::classname, QSTR(61490, "hub_trigger_changelevel")));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61489, "mghubtest: report map %s flags %g indicators %g active %g gh..."), G->mapname, G->serverflags, count, active, ghosts, float(!t0)));
	// dprint(sprintf("mghubtest: player health %g max %g origin %v skill %g intermission %g armor %g items %g\n",p.health,p.max_health,p.origin,cvar_hget(cvarh_skill)
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_skill);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61491, "mghubtest: player health %g max %g origin %v skill %g interm..."), E(p)->health, E(p)->max_health, E(p)->origin, F(OFS_RETURN), G->intermission_running, E(p)->armorvalue, E(p)->items));
	// dprint(sprintf("mghubtest: hands shells %g weapons %g/%g clips %g/%g ids %g/%g\n",p.ammo_shells,p.weapon,p.weapon2,p.weaponinst.wi_clip,p.weaponinst2.wi_clip,p.
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61492, "mghubtest: hands shells %g weapons %g/%g clips %g/%g ids %g/..."), E(p)->ammo_shells, E(p)->weapon, E(p)->weapon2, E(E(p)->weaponinst)->wi_clip, E(E(p)->weaponinst2)->wi_clip, E(E(p)->weaponinst)->wi_uid, E(E(p)->weaponinst2)->wi_uid));
	// dprint(sprintf("mghubtest: holster0 weapon %g clip %g id %g\n",p.holsterweapon0,p.holsterweaponinst0.wi_clip,p.holsterweaponinst0.wi_uid));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61493, "mghubtest: holster0 weapon %g clip %g id %g\n"), E(p)->holsterweapon0, E(E(p)->holsterweaponinst0)->wi_clip, E(E(p)->holsterweaponinst0)->wi_uid));
	// dprint(sprintf("mghubtest: holster1 weapon %g clip %g id %g\n",p.holsterweapon1,p.holsterweaponinst1.wi_clip,p.holsterweaponinst1.wi_uid));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61494, "mghubtest: holster1 weapon %g clip %g id %g\n"), E(p)->holsterweapon1, E(E(p)->holsterweaponinst1)->wi_clip, E(E(p)->holsterweaponinst1)->wi_uid));
	// dprint(sprintf("mghubtest: holster2 weapon %g clip %g id %g\n",p.holsterweapon2,p.holsterweaponinst2.wi_clip,p.holsterweaponinst2.wi_uid));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61495, "mghubtest: holster2 weapon %g clip %g id %g\n"), E(p)->holsterweapon2, E(E(p)->holsterweaponinst2)->wi_clip, E(E(p)->holsterweaponinst2)->wi_uid));
	// dprint(sprintf("mghubtest: holster3 weapon %g clip %g id %g\n",p.holsterweapon3,p.holsterweaponinst3.wi_clip,p.holsterweaponinst3.wi_uid));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61496, "mghubtest: holster3 weapon %g clip %g id %g\n"), E(p)->holsterweapon3, E(E(p)->holsterweaponinst3)->wi_clip, E(E(p)->holsterweaponinst3)->wi_uid));
	// dprint(sprintf("mghubtest: holster4 weapon %g clip %g id %g\n",p.holsterweapon4,p.holsterweaponinst4.wi_clip,p.holsterweaponinst4.wi_uid));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61497, "mghubtest: holster4 weapon %g clip %g id %g\n"), E(p)->holsterweapon4, E(E(p)->holsterweaponinst4)->wi_clip, E(E(p)->holsterweaponinst4)->wi_uid));
	// dprint(sprintf("mghubtest: holster5 weapon %g clip %g id %g\n",p.holsterweapon5,p.holsterweaponinst5.wi_clip,p.holsterweaponinst5.wi_uid));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61498, "mghubtest: holster5 weapon %g clip %g id %g\n"), E(p)->holsterweapon5, E(E(p)->holsterweaponinst5)->wi_clip, E(E(p)->holsterweaponinst5)->wi_uid));
	// };
}

// vr_mg_hub_test.qc:21
void MG1_H_Unit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_Unit, 2);
	float flags, i, bit, t0;
	int caller, p, sink, rune, spot, t1;
	// if(mapname != "hub") { dprint("mghubtest: unit needs Machine hub\n"); return; }
	if (QI(QCPP_SNE(G->mapname, QSTR(56534, "hub"))))
	{
		QBUILTIN(qb::dprint, QSTR(61499, "mghubtest: unit needs Machine hub\n"));
		return;
	}
	// entity caller = self, p = VR_Player();
	caller = G->self.ofs ();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// float flags = serverflags;
	flags = G->serverflags;
	// VR_Test_Begin("mghubtest");
	qc::VR_Test_Begin(QSTR(61500, "mghubtest"));
	// float i = 1, bit = 1;
	i = 1.0f;
	bit = 1.0f;
	// entity sink = spawn(); sink.targetname = "mghub_test_sink"; sink.use = MG1_H_Sink;
	sink = QBUILTINI(qb::spawn);
	Ent (sink).set (&qfields::targetname, game::Str (QSTR(61501, "mghub_test_sink")));
	Ent (sink).set (&qfields::use, G->MG1_H_Sink);
	// while(i <= 5) {
	for (;;)
	{
		frame.loop (2);
		if (!(i <= 5.0f)) break;
		// entity rune = spawn(); self = rune; rune.classname = "item_sigil"; rune.spawnflags = bit; rune.target = sink.targetname;
		rune = QBUILTINI(qb::spawn);
		G->self = Ent (rune);
		Ent (rune).set (&qfields::classname, game::Str (QSTR(53882, "item_sigil")));
		Ent (rune).set (&qfields::spawnflags, bit);
		t1 = QCPP_ADDRESS(rune, fld::target, 345693);
		QCPP_STOREP(t1, E(sink)->targetname);
		// MG1_item_sigil(); other = p; serverflags = 0;
		qc::MG1_item_sigil();
		G->other = Ent (p);
		G->serverflags = 0.0f;
		// rune.MG1_rune_locked = TRUE; MG1_sigil_touch();
		Ent (rune).set (&qfields::MG1_rune_locked, G->TRUE_);
		qc::MG1_sigil_touch();
		// VR_Test_Check(serverflags == 0 && rune.model != "","locked rune refuses collection");
		t0 = G->serverflags == 0.0f;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(rune)->model, QSTR(53425, "")));
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61502, "locked rune refuses collection"));
		// rune.MG1_rune_locked = FALSE; itemTouch();
		Ent (rune).set (&qfields::MG1_rune_locked, 0.0f);
		qc::itemTouch();
		// VR_Test_Check((serverflags & 31) == bit && MG1_LastRune() == bit,"rune records owned bit plus last pickup");
		t0 = (float)((int)G->serverflags & (int)31.0f) == bit;
		if (QI(t0))
		{
			t1 = QI(qc::MG1_LastRune() == bit);
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61503, "rune records owned bit plus last pickup"));
		// itemTouch(); VR_Test_Check(sink.cnt == i,"rune target fires exactly once");
		qc::itemTouch();
		qc::VR_Test_Check(float(E(sink)->cnt == i), QSTR(61504, "rune target fires exactly once"));
		// entity spot = MG1_ReturnSpawn();
		spot = qc::MG1_ReturnSpawn();
		// VR_Test_Check(spot.netname == sprintf("start_%g", i) && MG1_LastRune() == 0 && (serverflags & 31) == bit,"return chooses authored spot and clears only last-pick
		t0 = E(spot)->netname.bits ();
		t0 = QCPP_SEQ(QI(t0), QBUILTINI(qb::sprintf, QSTR(61505, "start_%g"), i));
		if (QI(t0))
		{
			t1 = QI(qc::MG1_LastRune() == 0.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI((float)((int)G->serverflags & (int)31.0f) == bit);
		}
		qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(61506, "return chooses authored spot and clears only last-pickup bit..."));
		// remove(rune); bit *= 2; i++;
		QBUILTIN(qb::remove, rune);
		bit = bit * 2.0f;
		i = i + 1.0f;
	}
	// }
	// serverflags = flags; remove(sink); self = caller;
	G->serverflags = flags;
	QBUILTIN(qb::remove, sink);
	G->self = Ent (caller);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_mg_hub_test.qc:43
void MG1_H_PuzzleDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_PuzzleDone, 6);
	float opened;
	int t1 = I(86274); // (read before written on a path: the VM's slot)
	int manager, p, door, rune, t0;
	glm::vec3 v0;
	// entity manager = self, p = self.MG1_H_player;
	manager = G->self.ofs ();
	p = E(G->self)->MG1_H_player.ofs ();
	// entity door = find(world,targetname,"rune_shell"); float opened = 0;
	door = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61507, "rune_shell"));
	opened = 0.0f;
	// while(door) {
	for (;;)
	{
		frame.loop (1);
		if (!door) break;
		// if(door.classname == "door" && door.use == door_use) {
		t0 = QI(QCPP_SEQ(E(door)->classname, QSTR(55536, "door")));
		if (t0)
		{
			t1 = QI(E(door)->use == G->door_use);
		}
		if (QF(t0) && QF(t1))
		{
			// if(vlen(door.origin - door.MG1_H_origin - door.dest2) < 0.1 && door.speed == 500) opened++;
			v0 = E(door)->origin - E(door)->MG1_H_origin;
			t0 = QI(qbi::vlen(v0 - E(door)->dest2) < 0.100000001f);
			if (t0)
			{
				t1 = QI(E(door)->speed == 500.0f);
			}
			if (QF(t0) && QF(t1))
			{
				opened = opened + 1.0f;
			}
			// door = find(door,targetname,"rune_shell");
		}
		door = QBUILTINI(qb::find, door, fld::targetname, QSTR(61507, "rune_shell"));
	}
	// }
	// VR_Test_Check(opened == 8,"all eight authored shell panels move by dest2 at speed500");
	qc::VR_Test_Check(float(opened == 8.0f), QSTR(61508, "all eight authored shell panels move by dest2 at speed500"));
	// entity rune = find(world,classname,"item_sigil");
	rune = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53882, "item_sigil"));
	// VR_Test_Check(!rune.MG1_rune_locked,"authored shell button unlocks physical rune pickup");
	qc::VR_Test_Check(float(!E(rune)->MG1_rune_locked), QSTR(61509, "authored shell button unlocks physical rune pickup"));
	// self = rune; other = p; MG1_sigil_touch();
	G->self = Ent (rune);
	G->other = Ent (p);
	qc::MG1_sigil_touch();
	// VR_Test_Check((serverflags & 2) && MG1_LastRune() == 2 && rune.model == "","unlocked physical rune awards second episode and runs targets");
	t0 = QI((float)((int)G->serverflags & (int)2.0f));
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI(qc::MG1_LastRune() == 2.0f);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(rune)->model, QSTR(53425, "")));
	}
	qc::VR_Test_Check(float(QF(t0) && QF(t1)), QSTR(61510, "unlocked physical rune awards second episode and runs target..."));
	// VR_Test_VerdictPart("puzzle");
	qc::VR_Test_VerdictPart(QSTR(61511, "puzzle"));
	// remove(manager);
	QBUILTIN(qb::remove, manager);
	// };
}

// vr_mg_hub_test.qc:60
void MG1_H_PuzzleOpen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_PuzzleOpen, 6);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float panels, t0;
	int manager, p, counter, enemy, next, door, button;
	// entity manager = self, p = self.MG1_H_player;
	manager = G->self.ofs ();
	p = E(G->self)->MG1_H_player.ofs ();
	// VR_Test_Check(!find(world,classname,"mge2m2_electrode_target"),"all four matched electrode endpoints removed after physical presses");
	qc::VR_Test_Check(float(QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::classname, QSTR(55535, "mge2m2_electrode_target")))), QSTR(61512, "all four matched electrode endpoints removed after physical ..."));
	// entity counter = find(world,targetname,"electrode_counter");
	counter = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61513, "electrode_counter"));
	// VR_Test_Check(!counter || counter.count == 0,"authored delayed relays complete four-input counter");
	t0 = QCPP_ENOT(counter);
	if (!QI(t0))
	{
		t1 = E(counter)->count == 0.0f;
	}
	qc::VR_Test_Check(float(t0 || t1), QSTR(61514, "authored delayed relays complete four-input counter"));
	// VR_Test_Check(!find(world,targetname,"electrode_fx_repeater"),"counter cancels authored repeating electrode lightning");
	qc::VR_Test_Check(float(QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61515, "electrode_fx_repeater")))), QSTR(61516, "counter cancels authored repeating electrode lightning"));
	// entity enemy = nextent(world);
	enemy = QBUILTINI(qb::nextent, G->world);
	// while(enemy) {
	for (;;)
	{
		frame.loop (1);
		if (!enemy) break;
		// entity next = nextent(enemy);
		next = QBUILTINI(qb::nextent, enemy);
		// if((enemy.flags & FL_MONSTER) && enemy.health > 0) { self = enemy; T_Damage(enemy,p,p,100000); }
		t0 = (float)((int)E(enemy)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(enemy)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			G->self = Ent (enemy);
			qc::T_Damage(enemy, p, p, 100000.0f);
		}
		// enemy = next;
		enemy = next;
	}
	// }
	// entity door = find(world,targetname,"rune_shell"); float panels = 0;
	door = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61507, "rune_shell"));
	panels = 0.0f;
	// while(door) { if(door.classname == "door" && door.use == door_use) { door.MG1_H_origin = door.origin; panels++; } door = find(door,targetname,"rune_shell"); }
	for (;;)
	{
		frame.loop (1);
		if (!door) break;
		t0 = QCPP_SEQ(E(door)->classname, QSTR(55536, "door"));
		if (QI(t0))
		{
			t1 = E(door)->use == G->door_use;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t0 = QF(QCPP_ADDRESS(door, fld::MG1_H_origin, 345885));
			QCPP_STOREPV3(QI(t0), E(door)->origin);
			panels = panels + 1.0f;
		}
		door = QBUILTINI(qb::find, door, fld::targetname, QSTR(61507, "rune_shell"));
	}
	// VR_Test_Check(panels == 8,"eight authored rune egg panels retained");
	qc::VR_Test_Check(float(panels == 8.0f), QSTR(61517, "eight authored rune egg panels retained"));
	// entity button = find(world,classname,"func_button");
	button = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54047, "func_button"));
	// while(button && button.target != "open_rune_shell") button = find(button,classname,"func_button");
	for (;;)
	{
		frame.loop (1);
		if (button)
		{
			t0 = QCPP_SNE(E(button)->target, QSTR(61518, "open_rune_shell"));
		}
		t0 = QF(button) && t0;
		if (!QI(t0)) break;
		button = QBUILTINI(qb::find, button, fld::classname, QSTR(54047, "func_button"));
	}
	// self = button; other = p; button.handtouch();
	G->self = Ent (button);
	G->other = Ent (p);
	QCALLD(E(button)->handtouch);
	// self = manager; self.think = MG1_H_PuzzleDone; self.nextthink = time + 2.5;
	G->self = Ent (manager);
	game::self ().set (&qfields::think, G->MG1_H_PuzzleDone);
	game::self ().set (&qfields::nextthink, G->time + 2.5f);
	// };
}

// vr_mg_hub_test.qc:82
void MG1_H_Puzzle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_Puzzle, 2);
	float flags, buttons, t0, t1;
	int caller, p, rune, b, manager;
	// if(mapname != "mge2m2") { dprint("mghubtest: puzzle needs mge2m2\n"); return; }
	if (QI(QCPP_SNE(G->mapname, QSTR(61519, "mge2m2"))))
	{
		QBUILTIN(qb::dprint, QSTR(61520, "mghubtest: puzzle needs mge2m2\n"));
		return;
	}
	// entity caller = self, p = VR_Player();
	caller = G->self.ofs ();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// VR_Test_Begin("mghubtest");
	qc::VR_Test_Begin(QSTR(61500, "mghubtest"));
	// entity rune = find(world,classname,"item_sigil");
	rune = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53882, "item_sigil"));
	// VR_Test_Check(rune.MG1_rune_locked,"rune starts locked after authored fixer delay");
	qc::VR_Test_Check(E(rune)->MG1_rune_locked, QSTR(61521, "rune starts locked after authored fixer delay"));
	// float flags = serverflags; self = rune; other = p;
	flags = G->serverflags;
	G->self = Ent (rune);
	G->other = Ent (p);
	// rune.handtouch(); VR_Test_Check(!rune.carry_player && serverflags == flags,"locked physical object cannot be grabbed or collected");
	QCALLD(E(rune)->handtouch);
	t1 = G->serverflags == flags;
	qc::VR_Test_Check(float(float(QCPP_ENOT(E(rune)->carry_player)) && t1), QSTR(61522, "locked physical object cannot be grabbed or collected"));
	// MG1_sigil_touch(); VR_Test_Check(serverflags == flags && rune.model != "","locked carry callback cannot bypass puzzle");
	qc::MG1_sigil_touch();
	t0 = G->serverflags == flags;
	if (QI(t0))
	{
		t1 = QCPP_SNE(E(rune)->model, QSTR(53425, ""));
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61523, "locked carry callback cannot bypass puzzle"));
	// entity b = find(world,classname,"mge2m2_electrode_button"); float buttons = 0;
	b = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56415, "mge2m2_electrode_button"));
	buttons = 0.0f;
	// while(b) {
	for (;;)
	{
		frame.loop (1);
		if (!b) break;
		// self = b; other = p; buttons++;
		G->self = Ent (b);
		G->other = Ent (p);
		buttons = buttons + 1.0f;
		// if(buttons == 2) b.vr_wpntouch(); else if(buttons == 3) VR_Button_PressBy(p,cVR_OffHand,b); else b.handtouch();
		if (buttons == 2.0f)
		{
			QCALLD(E(b)->vr_wpntouch);
		}
		else if (buttons == 3.0f)
		{
			qc::VR_Button_PressBy(p, G->cVR_OffHand, b);
		}
		else
		{
			QCALLD(E(b)->handtouch);
			// VR_Test_Check(b.MG1_electrode_pressed && b.state == STATE_UP,"physical electrode button invokes native once-only effect");
		}
		t0 = E(b)->MG1_electrode_pressed;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(b)->state == G->VR_ATT_DAGGER_;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(61524, "physical electrode button invokes native once-only effect"));
		// b = find(b,classname,"mge2m2_electrode_button");
		b = QBUILTINI(qb::find, b, fld::classname, QSTR(56415, "mge2m2_electrode_button"));
	}
	// }
	// VR_Test_Check(buttons == 4,"all four authored electrodes retained");
	qc::VR_Test_Check(float(buttons == 4.0f), QSTR(61525, "all four authored electrodes retained"));
	// b = find(world,classname,"func_button");
	b = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54047, "func_button"));
	// while(b && b.target != "rune_shell_plinth_unlock") b = find(b,classname,"func_button");
	for (;;)
	{
		frame.loop (1);
		if (b)
		{
			t0 = QCPP_SNE(E(b)->target, QSTR(61526, "rune_shell_plinth_unlock"));
		}
		t0 = QF(b) && t0;
		if (!QI(t0)) break;
		b = QBUILTINI(qb::find, b, fld::classname, QSTR(54047, "func_button"));
	}
	// self = b; other = p; b.handtouch();
	G->self = Ent (b);
	G->other = Ent (p);
	QCALLD(E(b)->handtouch);
	// entity manager = spawn(); manager.MG1_H_player = p; manager.think = MG1_H_PuzzleOpen; manager.nextthink = time + 17;
	manager = QBUILTINI(qb::spawn);
	Ent (manager).set (&qfields::MG1_H_player, Ent (p));
	Ent (manager).set (&qfields::think, G->MG1_H_PuzzleOpen);
	Ent (manager).set (&qfields::nextthink, G->time + 17.0f);
	// self = caller;
	G->self = Ent (caller);
	// };
}

// vr_mg_hub_test.qc:108
int MG1_H_NextExit (float alt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_NextExit, 6);
	float i, bit, t0;
	int e, first;
	// entity e = world, first = world;
	e = G->world.ofs ();
	first = G->world.ofs ();
	// float i = 1, bit = 1;
	i = 1.0f;
	bit = 1.0f;
	// if(mapname == "hub") {
	t0 = QCPP_SEQ(G->mapname, QSTR(56534, "hub"));
	if (QI(t0))
	{
		// e = find(world, classname, "hub_trigger_changelevel");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(61490, "hub_trigger_changelevel"));
		// while(!e && i <= 5) {
		for (;;)
		{
			frame.loop (4);
			if (!(QCPP_ENOT(e) && (i <= 5.0f))) break;
			// if(!(serverflags & bit)) {
			t0 = (float)((int)G->serverflags & (int)bit);
			if (!QI(t0))
			{
				// e = find(world, classname, "trigger_changelevel");
				e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
				// while(e && e.map != sprintf("mge%gm1", i)) e = find(e, classname, "trigger_changelevel");
				for (;;)
				{
					frame.loop (1);
					if (e)
					{
						t0 = E(e)->map.bits ();
						t0 = QCPP_SNE(QI(t0), QBUILTINI(qb::sprintf, QSTR(61527, "mge%gm1"), i));
					}
					t0 = QF(e) && t0;
					if (!QI(t0)) break;
					e = QBUILTINI(qb::find, e, fld::classname, QSTR(55380, "trigger_changelevel"));
				}
			}
			// bit *= 2; i++;
			bit = bit * 2.0f;
			i = i + 1.0f;
		}
		// }
		// return e;
		return e;
	}
	// first = find(world, classname, "trigger_changelevel");
	first = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
	// if(!alt) return first;
	if (!QI(alt))
	{
		return first;
	}
	// e = first;
	e = first;
	// while(e && e.map == first.map) e = find(e, classname, "trigger_changelevel");
	for (;;)
	{
		frame.loop (1);
		if (e)
		{
			t0 = QCPP_SEQ(E(e)->map, E(first)->map);
		}
		t0 = QF(e) && t0;
		if (!QI(t0)) break;
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(55380, "trigger_changelevel"));
	}
	// return e;
	return e;
}

// vr_mg_hub_test.qc:133
void MG1_H_RouteAutorun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_RouteAutorun, 2);
	float stage;
	int ternary;
	bool t0, t1;
	// float stage = cvar_hget(cvarh_vr_mg_route_stage);
	stage = qbi::cvar_hget(G->cvarh_vr_mg_route_stage);
	// if(!stage || MG1_H_autoran || time < 1 || !VR_Player()) return;
	t1 = G->time < 1.0f;
	if ((((!stage) || G->MG1_H_autoran) || t1) || QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"))))
	{
		return;
	}
	// MG1_H_autoran = TRUE;
	G->MG1_H_autoran = G->TRUE_;
	// localcmd(sprintf("exec %s%g.cfg\n", MG3_Campaign() ? "mg3route" : "mg1route", stage)); // (MG3: M3-29's sweep)
	t0 = qc::MG3_Campaign() != 0.0f;
	if (t0)
	{
		ternary = QSTR(61529, "mg3route");
	}
	else
	{
		ternary = QSTR(61530, "mg1route");
	}
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(61528, "exec %s%g.cfg\n"), ternary, stage));
	// };
}

// vr_mg_hub_test.qc:145
void MG1_H_PresserThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_PresserThink, 4);
	const Ent self = game::self ();
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	float t2 = F(86275); // (read before written on a path: the VM's slot)
	int p, ternary, t0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// if(intermission_running != self.MG1_H_inter) {
	if (G->intermission_running != self->MG1_H_inter)
	{
		// dprint(sprintf("mghubtest: intermission %g next %s map %s\n", intermission_running, nextmap, mapname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61531, "mghubtest: intermission %g next %s map %s\n"), G->intermission_running, G->nextmap, G->mapname));
		// if(intermission_running >= 2 && nextmap == "start" && (MG1_Campaign() || MG3_Campaign()) && !coop &&
		t1 = QCPP_SEQ(G->nextmap, QSTR(54065, "start"));
		t0 = QI((G->intermission_running >= 2.0f) && t1);
		if (t0)
		{
			t1 = qc::MG1_Campaign();
			t2 = t1 != 0.0f;
			if (!QI(t2))
			{
				F(OFS_RETURN) = qc::MG3_Campaign();
			}
			t1 = t1 || F(OFS_RETURN);
		}
		t0 = QI(QF(t0) && t1);
		t1 = !G->coop;
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// (intermission_running >= 3 || !self.MG1_H_text))
			t1 = G->intermission_running >= 3.0f || !self->MG1_H_text;
		}
		if (QF(t0) && t1)
		{
			// localcmd(MG3_Campaign() ? "exec mg3route_end.cfg\n" : "exec mg1route_end.cfg\n");
			t0 = QI(qc::MG3_Campaign() != 0.0f);
			if (t0)
			{
				ternary = QSTR(61532, "exec mg3route_end.cfg\n");
			}
			else
			{
				ternary = QSTR(61533, "exec mg1route_end.cfg\n");
			}
			QBUILTIN(qb::localcmd, ternary);
		}
		// self.MG1_H_inter = intermission_running;
		self.set (&qfields::MG1_H_inter, G->intermission_running);
	}
	// self.MG1_H_text = ((strlen(MG_intermissiontext) > 0) || (strlen(world.endtext) > 0));
	t0 = QI(QBUILTINF(qb::strlen, G->MG_intermissiontext) > 0.0f);
	if (!t0)
	{
		t1 = QBUILTINF(qb::strlen, E(G->world)->endtext.bits ()) > 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	self.set (&qfields::MG1_H_text, QF(t0));
	// if(time < self.ltime || self.cnt) return; // (cnt: a watcher only, a test pressing for itself: MG3 route request 38)
	t1 = self->cnt;
	if ((G->time < self->ltime) || t1)
	{
		return;
	}
	// if((intermission_running && time >= intermission_exittime) || (p && p.deadflag >= DEAD_DEAD)) {
	t0 = QI(G->intermission_running && (G->time >= G->intermission_exittime));
	if (!t0)
	{
		if (p)
		{
			t1 = E(p)->deadflag >= G->VR_ATT_DAGGER_;
		}
		t1 = QF(p) && t1;
	}
	if (QF(t0) || t1)
	{
		// dprint(sprintf("mghubtest: press (intermission %g dead %g)\n", intermission_running, p.deadflag));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61534, "mghubtest: press (intermission %g dead %g)\n"), G->intermission_running, E(p)->deadflag));
		// localcmd("+jump\nwait\n-jump\n");
		QBUILTIN(qb::localcmd, QSTR(61535, "+jump\nwait\n-jump\n"));
		// self.ltime = time + 1.5;
		self.set (&qfields::ltime, G->time + 1.5f);
	}
	// };
}

// vr_mg_hub_test.qc:163
void MG1_H_Presser ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_Presser, 4);
	float t0;
	int e;
	// if(find(world, classname, "mghub_presser")) return;
	t0 = QBUILTINF(qb::find, G->world, fld::classname, QSTR(61536, "mghub_presser"));
	if (QI(t0))
	{
		return;
	}
	// entity e = spawn(); e.classname = "mghub_presser"; e.think = MG1_H_PresserThink; e.nextthink = time;
	e = QBUILTINI(qb::spawn);
	Ent (e).set (&qfields::classname, game::Str (QSTR(61536, "mghub_presser")));
	Ent (e).set (&qfields::think, G->MG1_H_PresserThink);
	Ent (e).set (&qfields::nextthink, G->time);
	// };
}

// vr_mg_hub_test.qc:168
float MG1_H_GridFrac (float i)
{
	const FnFrame frame (fnum::MG1_H_GridFrac, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float i) MG1_H_GridFrac = { return i == 0 ? 0.5 : i == 1 ? 0.25 : i == 2 ? 0.75 : i == 3 ? 0 : 1; };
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
glm::vec3 MG1_H_SpotIn (int t, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_SpotIn, 10);
	float fx, fy, fz, t0;
	glm::vec3 lo, hi, at, v0;
	// vector lo = t.absmin - p.maxs + '2 2 2', hi = t.absmax - p.mins - '2 2 2', at;
	lo = (E(t)->absmin - E(p)->maxs) + glm::vec3(2.0f, 2.0f, 2.0f);
	hi = (E(t)->absmax - E(p)->mins) - glm::vec3(2.0f, 2.0f, 2.0f);
	// MG1_H_spotfound = FALSE;
	G->MG1_H_spotfound = G->cVR_OffHand;
	// float fx = 0, fy, fz;
	fx = 0.0f;
	// while(fx <= 4) {
	for (;;)
	{
		frame.loop (2);
		if (!(fx <= 4.0f)) break;
		// fy = 0;
		fy = 0.0f;
		// while(fy <= 4) {
		for (;;)
		{
			frame.loop (2);
			if (!(fy <= 4.0f)) break;
			// fz = 0;
			fz = 0.0f;
			// while(fz <= 4) {
			for (;;)
			{
				frame.loop (2);
				if (!(fz <= 4.0f)) break;
				// at_x = lo_x + (hi_x - lo_x) * MG1_H_GridFrac(fx);
				t0 = hi.x - lo.x;
				t0 = t0 * qc::MG1_H_GridFrac(fx);
				at.x = lo.x + t0;
				// at_y = lo_y + (hi_y - lo_y) * MG1_H_GridFrac(fy);
				t0 = hi.y - lo.y;
				t0 = t0 * qc::MG1_H_GridFrac(fy);
				at.y = lo.y + t0;
				// at_z = lo_z + (hi_z - lo_z) * MG1_H_GridFrac(fz);
				t0 = hi.z - lo.z;
				t0 = t0 * qc::MG1_H_GridFrac(fz);
				at.z = lo.z + t0;
				// tracebox(at, p.mins, p.maxs, at, FALSE, p);
				QBUILTIN(qb::tracebox, at, E(p)->mins, E(p)->maxs, at, G->cVR_OffHand, p);
				// if(!trace_startsolid && !trace_allsolid) { MG1_H_spotfound = TRUE; return at; }
				if ((!G->trace_startsolid) && (!G->trace_allsolid))
				{
					G->MG1_H_spotfound = G->TRUE_;
					return at;
				}
				// fz++;
				fz = fz + 1.0f;
			}
			// }
			// fy++;
			fy = fy + 1.0f;
		}
		// }
		// fx++;
		fx = fx + 1.0f;
	}
	// }
	// return (t.absmin + t.absmax) * 0.5 - (p.mins + p.maxs) * 0.5;
	v0 = (E(t)->absmin + E(t)->absmax) * 0.5f;
	return v0 - ((E(p)->mins + E(p)->maxs) * 0.5f);
}

// vr_mg_hub_test.qc:193
void MG1_H_After ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_After, 2);
	// void() MG1_H_After = { localcmd(sprintf("exec mghub_after%g.cfg\n", cvar_hget(cvarh_vr_mg_hub_stage))); };
	F(OFS_PARM0) = G->cvarh_vr_mg_hub_stage;
	QCPP_BUILTIN(346313, 1, 241); // cvar_hget
	I(OFS_PARM0) = QSTR(61537, "exec mghub_after%g.cfg\n");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(346316, 2, 65); // sprintf
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(346318, 1, 39); // localcmd
}

// vr_mg_hub_test.qc:194
void MG1_H_Route (float request)
{
	QCPP_ENTERF(4741, 5);
	float hadtext, t0, t1;
	int caller, p, rune, exit, gate, dest, ternary, ternary_77507, gate_77508, walk, m, mk, dest_77513, ternary_77514, ternary_77515, ternary_77516, ternary_77517, gate_77518;
	glm::vec3 v0;
	// entity caller = self, p = VR_Player(); other = activator = p;
	caller = G->self.ofs ();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	G->activator = Ent (p);
	G->other = Ent (p);
	// if(request == 4) {
	if (request == 4.0f)
	{
		// entity rune = find(world,classname,"item_sigil");
		rune = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53882, "item_sigil"));
		// if(rune) { self = rune; MG1_sigil_touch(); dprint(sprintf("mghubtest: actual rune %g map %s flags %g locked %g\n",rune.spawnflags,mapname,serverflags,rune.MG1_r
		if (rune)
		{
			G->self = Ent (rune);
			qc::MG1_sigil_touch();
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61538, "mghubtest: actual rune %g map %s flags %g locked %g\n"), E(rune)->spawnflags, G->mapname, G->serverflags, E(rune)->MG1_rune_locked));
		}
		// } else if(request == 20) {
	}
	else if (request == 20.0f)
	{
		// MG_ProgressTest(8);
		qc::MG_ProgressTest(8.0f);
		// p.holsterweapon0 = WID_SHOTGUN; p.holsterweaponflags0 = 0; p.holsterweaponinst0 = WeaponInst_Carried(WID_SHOTGUN, 1, 0);
		QSETF(p, fld::holsterweapon0, 346351, 4.0f);
		QSETF(p, fld::holsterweaponflags0, 346353, 0.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(4.0f, 1.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst0, 346359, I(OFS_RETURN));
		// p.holsterweapon1 = WID_SHOTGUN; p.holsterweaponflags1 = 0; p.holsterweaponinst1 = WeaponInst_Carried(WID_SHOTGUN, 2, 0);
		QSETF(p, fld::holsterweapon1, 346361, 4.0f);
		QSETF(p, fld::holsterweaponflags1, 346363, 0.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(4.0f, 2.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst1, 346369, I(OFS_RETURN));
		// p.holsterweapon2 = WID_SHOTGUN; p.holsterweaponflags2 = 0; p.holsterweaponinst2 = WeaponInst_Carried(WID_SHOTGUN, 3, 0);
		QSETF(p, fld::holsterweapon2, 346371, 4.0f);
		QSETF(p, fld::holsterweaponflags2, 346373, 0.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(4.0f, 3.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst2, 346379, I(OFS_RETURN));
		// p.holsterweapon3 = WID_SHOTGUN; p.holsterweaponflags3 = 0; p.holsterweaponinst3 = WeaponInst_Carried(WID_SHOTGUN, 4, 0);
		QSETF(p, fld::holsterweapon3, 346381, 4.0f);
		QSETF(p, fld::holsterweaponflags3, 346383, 0.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(4.0f, 4.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst3, 346389, I(OFS_RETURN));
		// p.holsterweapon4 = WID_SHOTGUN; p.holsterweaponflags4 = 0; p.holsterweaponinst4 = WeaponInst_Carried(WID_SHOTGUN, 5, 0);
		QSETF(p, fld::holsterweapon4, 346391, 4.0f);
		QSETF(p, fld::holsterweaponflags4, 346393, 0.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(4.0f, 5.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst4, 346399, I(OFS_RETURN));
		// p.holsterweapon5 = WID_SHOTGUN; p.holsterweaponflags5 = 0; p.holsterweaponinst5 = WeaponInst_Carried(WID_SHOTGUN, 6, 0);
		QSETF(p, fld::holsterweapon5, 346401, 4.0f);
		QSETF(p, fld::holsterweaponflags5, 346403, 0.0f);
		I(OFS_RETURN) = qc::WeaponInst_Carried(4.0f, 6.0f, 0.0f);
		QSETI(p, fld::holsterweaponinst5, 346409, I(OFS_RETURN));
		// dprint("mghubtest: seeded all six independent holster clips/ids; hold both grips for hand carry\n");
		QBUILTIN(qb::dprint, QSTR(61539, "mghubtest: seeded all six independent holster clips/ids; hol..."));
		// } else if(request == 5) {
	}
	else
	{
		t0 = request == 5.0f;
		if (QI(t0))
		{
			// entity exit = find(world,classname,"trigger_changelevel");
			exit = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
			// while(exit && exit.map != "hub") exit = find(exit,classname,"trigger_changelevel");
			for (;;)
			{
				QCPP_LOOP(1);
				if (exit)
				{
					t0 = QCPP_SNE(E(exit)->map, QSTR(56534, "hub"));
				}
				t0 = QF(exit) && t0;
				if (!QI(t0)) break;
				exit = QBUILTINI(qb::find, exit, fld::classname, QSTR(55380, "trigger_changelevel"));
			}
			// if(exit) { self = exit; changelevel_touch(); dprint(sprintf("mghubtest: actual return exit next %s\n",nextmap)); }
			if (exit)
			{
				G->self = Ent (exit);
				qc::changelevel_touch();
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61540, "mghubtest: actual return exit next %s\n"), G->nextmap));
			}
			// } else if(request == 6) {
		}
		else if (request == 6.0f)
		{
			// entity gate = find(world,classname,"hub_trigger_changelevel");
			gate = QBUILTINI(qb::find, G->world, fld::classname, QSTR(61490, "hub_trigger_changelevel"));
			// if(gate) { self = gate; changelevel_touch(); dprint(sprintf("mghubtest: actual final gate next %s\n",nextmap)); MG1_H_After(); }
			if (gate)
			{
				G->self = Ent (gate);
				qc::changelevel_touch();
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61541, "mghubtest: actual final gate next %s\n"), G->nextmap));
				qc::MG1_H_After();
			}
			// } else if(request == 16 || request == 17 || request == 18) {
		}
		else
		{
			t0 = (request == 16.0f) || (request == 17.0f);
			if (t0 || (request == 18.0f))
			{
				// string dest = request == 16 ? "mge1m3" : request == 17 ? "mge1m2" : "start";
				t0 = request == 16.0f;
				if (QI(t0))
				{
					ternary = QSTR(61542, "mge1m3");
				}
				else
				{
					t0 = request == 17.0f;
					if (QI(t0))
					{
						ternary_77507 = QSTR(61543, "mge1m2");
					}
					else
					{
						ternary_77507 = QSTR(54065, "start");
					}
					ternary = ternary_77507;
				}
				dest = ternary;
				// entity gate = find(world,classname,"trigger_changelevel");
				gate_77508 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
				// while(gate && gate.map != dest) gate = find(gate,classname,"trigger_changelevel");
				for (;;)
				{
					QCPP_LOOP(1);
					if (gate_77508)
					{
						t0 = QCPP_SNE(E(gate_77508)->map, dest);
					}
					t0 = QF(gate_77508) && t0;
					if (!QI(t0)) break;
					gate_77508 = QBUILTINI(qb::find, gate_77508, fld::classname, QSTR(55380, "trigger_changelevel"));
				}
				// if(gate) { self = gate; changelevel_touch(); dprint(sprintf("mghubtest: actual route exit next %s\n",nextmap)); }
				if (gate_77508)
				{
					G->self = Ent (gate_77508);
					qc::changelevel_touch();
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61544, "mghubtest: actual route exit next %s\n"), G->nextmap));
				}
				// } else if(request == 30 || request == 32) {
			}
			else
			{
				t1 = request == 32.0f;
				if ((request == 30.0f) || t1)
				{
					// entity walk = MG1_H_NextExit(request == 32);
					walk = qc::MG1_H_NextExit(float(request == 32.0f));
					// if(walk) {
					if (walk)
					{
						// setorigin(p, MG1_H_SpotIn(walk, p));
						QSETV(OFS_RETURN, qc::MG1_H_SpotIn(walk, p));
						QBUILTIN(qb::setorigin, p, QV(OFS_RETURN));
						// if(!MG1_H_spotfound) p.movetype = MOVETYPE_NOCLIP;
						if (!QI(G->MG1_H_spotfound))
						{
							QSETF(p, fld::movetype, 346515, G->FL_CLIENT_);
						}
						// dprint(sprintf("mghubtest: walk spot %v fits %g exit box %v %v player %v %v\n",p.origin,MG1_H_spotfound,walk.absmin,walk.absmax,p.mins,p.maxs));
						QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61545, "mghubtest: walk spot %v fits %g exit box %v %v player %v %v\n"), E(p)->origin, G->MG1_H_spotfound, E(walk)->absmin, E(walk)->absmax, E(p)->mins, E(p)->maxs));
						// p.velocity = '0 0 0';
						QSETV3(p, fld::velocity, 346527, glm::vec3(0.0f, 0.0f, 0.0f));
						// dprint(sprintf("mghubtest: walk %s %s -> %s skill %g flags %g\n",mapname,walk.classname,walk.map,cvar_hget(cvarh_skill),serverflags));
						F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_skill);
						QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61546, "mghubtest: walk %s %s -> %s skill %g flags %g\n"), G->mapname, E(walk)->classname.bits (), E(walk)->map.bits (), F(OFS_RETURN), G->serverflags));
						// MG1_H_Presser();
						qc::MG1_H_Presser();
						// } else dprint(sprintf("mghubtest: walk %s no open exit\n",mapname));
					}
					else
					{
						QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61547, "mghubtest: walk %s no open exit\n"), G->mapname));
						// } else if(request == 35) {
					}
				}
				else if (request == 35.0f)
				{
					// MG1_H_Presser();
					qc::MG1_H_Presser();
					// } else if(request == 36) {
				}
				else if (request == 36.0f)
				{
					// p.flags = p.flags - (p.flags & FL_GODMODE);
					t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
					QSETF(p, fld::flags, 346558, t0);
					// T_Damage(p, world, world, p.health + 1000);
					qc::T_Damage(p, G->world.ofs (), G->world.ofs (), E(p)->health + 1000.0f);
					// dprint(sprintf("mghubtest: died health %g deadflag %g\n", p.health, p.deadflag));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61548, "mghubtest: died health %g deadflag %g\n"), E(p)->health, E(p)->deadflag));
					// MG1_H_Presser();
					qc::MG1_H_Presser();
					// } else if(request == 37) {
				}
				else
				{
					if (request == 37.0f)
					{
						// entity m = findradius(p.origin, 500);
						m = QBUILTINI(qb::findradius, E(p)->origin, 500.0f);
						// while(m) {
						for (;;)
						{
							QCPP_LOOP(1);
							if (!m) goto s346715;
							// if(m.flags & FL_MONSTER)
							if ((float)((int)E(m)->flags & (int)G->FL_MONSTER_) != 0.0f)
							{
								// vlen(m.origin - p.origin), m.enemy.classname, m.frame));
								F(OFS_RETURN) = qbi::vlen(E(m)->origin - E(p)->origin);
								QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61549, "mghubtest: monster %s health %g dist %g enemy %s frame %g\n"), E(m)->classname.bits (), E(m)->health, F(OFS_RETURN), E(E(m)->enemy)->classname.bits (), E(m)->frame));
							}
							// m = m.chain;
							m = E(m)->chain.ofs ();
						}
						// }
					}
					// } else if(request == 38) {
					if (request == 38.0f)
					{
						// makevectors(p.v_angle);
						QBUILTIN(qb::makevectors, E(p)->v_angle);
						// entity mk = spawn();
						mk = QBUILTINI(qb::spawn);
						// setorigin(mk, p.origin + v_forward * cvar_hget(cvarh_vr_test_spawn_dist) + '0 0 24');
						v0 = E(p)->origin;
						F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_test_spawn_dist);
						QBUILTIN(qb::setorigin, mk, (v0 + (G->v_forward * F(OFS_RETURN))) + glm::vec3(0.0f, 0.0f, 24.0f));
						// mk.angles_y = p.v_angle_y + 180;
						QSETF(mk, fld::angles_y, 346620, E(p)->v_angle.y + 180.0f);
						// mk.classname = "monster_ogre_marksman";
						QSETI(mk, fld::classname, 346622, QSTR(53665, "monster_ogre_marksman"));
						// self = mk; monster_ogre_marksman();
						G->self = Ent (mk);
						qc::monster_ogre_marksman();
						// dprint(sprintf("mghubtest: spawned %s model %s health %g\n", mk.classname, mk.model, mk.health));
						QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61550, "mghubtest: spawned %s model %s health %g\n"), E(mk)->classname.bits (), E(mk)->model.bits (), E(mk)->health));
						// } else if(request == 7) {
					}
					else if (request == 7.0f)
					{
						// self = p;
						G->self = Ent (p);
						// if(intermission_running) {
						if (G->intermission_running != 0.0f)
						{
							// float hadtext = strlen(MG_intermissiontext) + strlen(world.endtext);
							QBUILTIN(qb::strlen, G->MG_intermissiontext);
							t0 = F(OFS_RETURN);
							hadtext = t0 + QBUILTINF(qb::strlen, E(G->world)->endtext.bits ());
							// ExitIntermission();
							qc::ExitIntermission();
							// if(hadtext && intermission_running == 2) {
							if (hadtext && (G->intermission_running == 2.0f))
							{
								// ExitIntermission();
								qc::ExitIntermission();
								// if(intermission_running == 3 && (serverflags & 31) == 31 && nextmap != "start") ExitIntermission();
								t0 = G->intermission_running == 3.0f;
								if (QI(t0))
								{
									t1 = (float)((int)G->serverflags & (int)31.0f) == 31.0f;
								}
								t0 = t0 && t1;
								if (t0 && QCPP_SNE(G->nextmap, QSTR(54065, "start")))
								{
									qc::ExitIntermission();
								}
								// MG1_H_After();
							}
						}
						qc::MG1_H_After();
						// } else if(request >= 11 && request <= 15) {
					}
					else if ((request >= 11.0f) && (request <= 15.0f))
					{
						// string dest = request == 11 ? "mge1m1" : request == 12 ? "mge2m1" : request == 13 ? "mge3m1" : request == 14 ? "mge4m1" : "mge5m1";
						t0 = request == 11.0f;
						if (QI(t0))
						{
							ternary_77514 = QSTR(61551, "mge1m1");
						}
						else
						{
							t0 = request == 12.0f;
							if (QI(t0))
							{
								ternary_77515 = QSTR(61552, "mge2m1");
							}
							else
							{
								t0 = request == 13.0f;
								if (QI(t0))
								{
									ternary_77516 = QSTR(61553, "mge3m1");
								}
								else
								{
									t0 = request == 14.0f;
									if (QI(t0))
									{
										ternary_77517 = QSTR(61554, "mge4m1");
									}
									else
									{
										ternary_77517 = QSTR(61555, "mge5m1");
									}
									ternary_77516 = ternary_77517;
								}
								ternary_77515 = ternary_77516;
							}
							ternary_77514 = ternary_77515;
						}
						dest_77513 = ternary_77514;
						// entity gate = find(world,classname,"trigger_changelevel");
						gate_77518 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
						// while(gate && gate.map != dest) gate = find(gate,classname,"trigger_changelevel");
						for (;;)
						{
							QCPP_LOOP(1);
							if (gate_77518)
							{
								t0 = QCPP_SNE(E(gate_77518)->map, dest_77513);
							}
							t0 = QF(gate_77518) && t0;
							if (!QI(t0)) break;
							gate_77518 = QBUILTINI(qb::find, gate_77518, fld::classname, QSTR(55380, "trigger_changelevel"));
						}
						// if(gate) { self = gate; changelevel_touch(); dprint(sprintf("mghubtest: actual episode gate next %s\n",nextmap)); MG1_H_After(); }
						if (gate_77518)
						{
							G->self = Ent (gate_77518);
							qc::changelevel_touch();
							QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61556, "mghubtest: actual episode gate next %s\n"), G->nextmap));
							qc::MG1_H_After();
							// else dprint("mghubtest: missing or sealed episode gate\n");
						}
						else
						{
							QBUILTIN(qb::dprint, QSTR(61557, "mghubtest: missing or sealed episode gate\n"));
							// self = caller;
						}
					}
				}
			}
		}
	}
s346715:
	G->self = Ent (caller);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_hub_test.qc:282
void MG1_H_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_H_TestFrame, 1);
	float request, t0;
	int oldself, oldother, oldact;
	// MG1_H_RouteAutorun();
	qc::MG1_H_RouteAutorun();
	// float request = cvar_hget(cvarh_vr_mg_hub_test); if(!request) return;
	request = qbi::cvar_hget(G->cvarh_vr_mg_hub_test);
	if (!QI(request))
	{
		return;
	}
	// cvar_set("vr_mg_hub_test","0");
	QBUILTIN(qb::cvar_set, QSTR(52681, "vr_mg_hub_test"), QSTR(53525, "0"));
	// if(!MG1_Campaign()) { dprint("mghubtest: Machine developer campaign required\n"); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(61558, "mghubtest: Machine developer campaign required\n"));
		return;
	}
	// entity oldself = self, oldother = other, oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// if(request == 1) MG1_H_Unit(); else if(request == 2) MG1_H_Puzzle(); else if(request == 3) MG1_H_Report(); else MG1_H_Route(request);
	switch (qcpp_case(request))
	{
	case 1:
		qc::MG1_H_Unit();
		break;
	case 2:
		qc::MG1_H_Puzzle();
		break;
	case 3:
		qc::MG1_H_Report();
		break;
	default:
		qc::MG1_H_Route(request);
		// self = oldself; other = oldother; activator = oldact;
		break;
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG1_H_Sink ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_Sink ();
	QCPP_DONEG();
}
void MG1_H_Report ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_Report ();
	QCPP_DONEG();
}
void MG1_H_Unit ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_Unit ();
	QCPP_DONEG();
}
void MG1_H_PuzzleDone ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_PuzzleDone ();
	QCPP_DONEG();
}
void MG1_H_PuzzleOpen ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_PuzzleOpen ();
	QCPP_DONEG();
}
void MG1_H_Puzzle ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_Puzzle ();
	QCPP_DONEG();
}
void MG1_H_NextExit ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG1_H_NextExit (F(OFS_PARM0));
}
void MG1_H_RouteAutorun ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_RouteAutorun ();
	QCPP_DONEG();
}
void MG1_H_PresserThink ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_PresserThink ();
	QCPP_DONEG();
}
void MG1_H_Presser ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_Presser ();
	QCPP_DONEG();
}
void MG1_H_GridFrac ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG1_H_GridFrac (F(OFS_PARM0));
}
void MG1_H_SpotIn ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::MG1_H_SpotIn (I(OFS_PARM0), I(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void MG1_H_After ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_After ();
	QCPP_DONEG();
}
void MG1_H_Route ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_Route (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG1_H_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::MG1_H_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
