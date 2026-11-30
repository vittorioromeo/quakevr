// vr_mg_trigger_test.cpp -- the game code of QuakeC's vr_mg_trigger_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "gview/vr_mg_trigger_test.h"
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
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int precache_sound = 18;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int dprint = 22;
constexpr int setorigin = 3;
constexpr int traceline = 15;
constexpr int setsize = 5;
constexpr int portal_handles = 250;
constexpr int sprintf = 65;
constexpr int localcmd = 39;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_T_Sink = 4715;
constexpr int MG_T_NewSink = 4716;
constexpr int MG_T_NewRelay = 4717;
constexpr int MG_T_Fire = 4718;
constexpr int MG_T_Finish = 4719;
constexpr int MG_T_Interactions = 4720;
constexpr int MG_T_Start = 4721;
constexpr int MG_T_MapFinish = 4722;
constexpr int MG_T_MapSecond = 4723;
constexpr int MG_T_MapStart = 4724;
constexpr int MG_T_LightningDamage = 4725;
constexpr int MG_T_RetargetGate = 4726;
constexpr int MG_TriggerTestFrame = 4727;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_trigger_test.qc:8
void MG_T_Sink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Sink, 7);
	const Ent self = game::self ();
	// self.cnt++;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(activator.classname != "player") self.MG_T_bad++;
	if (QI(QCPP_SNE(E(G->activator)->classname, QSTR(53483, "player"))))
	{
		self.set (&qfields::MG_T_bad, self->MG_T_bad + 1.0f);
	}
	// self.MG_T_actor = activator;
	self.set (&qfields::MG_T_actor, G->activator);
	// if(self.MG_T_last) self.MG_T_interval = time - self.MG_T_last;
	if (self->MG_T_last != 0.0f)
	{
		self.set (&qfields::MG_T_interval, G->time - self->MG_T_last);
	}
	// self.MG_T_last = time;
	self.set (&qfields::MG_T_last, G->time);
	// };
}

// vr_mg_trigger_test.qc:15
int MG_T_NewSink (int name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_NewSink, 1);
	int e;
	// entity e = spawn(); e.targetname = name; e.use = MG_T_Sink; return e;
	e = QBUILTINI(qb::spawn);
	Ent (e).set (&qfields::targetname, game::Str (name));
	Ent (e).set (&qfields::use, G->MG_T_Sink);
	return e;
}

// vr_mg_trigger_test.qc:18
int MG_T_NewRelay (int name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_NewRelay, 1);
	int e;
	// entity e = spawn(); e.target = name; e.use = SUB_UseTargets; return e;
	e = QBUILTINI(qb::spawn);
	Ent (e).set (&qfields::target, game::Str (name));
	Ent (e).set (&qfields::use, G->SUB_UseTargets);
	return e;
}

// vr_mg_trigger_test.qc:21
void MG_T_Fire (int name, int actor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Fire, 3);
	int oldself, r;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity r = MG_T_NewRelay(name); self = r; activator = actor; SUB_UseTargets(); remove(r); self = oldself;
	r = qc::MG_T_NewRelay(name);
	G->self = Ent (r);
	G->activator = Ent (actor);
	qc::SUB_UseTargets();
	QBUILTIN(qb::remove, r);
	G->self = Ent (oldself);
	// };
}

// vr_mg_trigger_test.qc:25
void MG_T_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Finish, 5);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	int manager, e, timed;
	// entity manager = self;
	manager = G->self.ofs ();
	// entity e = find(world,targetname,"mgtt_explosion_sink");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61376, "mgtt_explosion_sink"));
	// VR_Test_Check(e.cnt == 1 && !e.MG_T_bad,"no-damage delayed explosion fires target once with activating player");
	t0 = E(e)->cnt == 1.0f;
	if (QI(t0))
	{
		t1 = !E(e)->MG_T_bad;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61377, "no-damage delayed explosion fires target once with activatin..."));
	// e = find(world, targetname, "mgtt_repeat_sink");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61378, "mgtt_repeat_sink"));
	// VR_Test_Check(e.cnt >= 3 && e.cnt <= 6, "repeater fires at authored cadence");
	t0 = E(e)->cnt >= 3.0f;
	if (QI(t0))
	{
		t1 = E(e)->cnt <= 6.0f;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61379, "repeater fires at authored cadence"));
	// VR_Test_Check(e.MG_T_interval >= 0.074 && e.MG_T_interval <= 0.12, "repeater interval retains wait plus jitter");
	t0 = E(e)->MG_T_interval >= 0.074000001f;
	if (QI(t0))
	{
		t1 = E(e)->MG_T_interval <= 0.119999997f;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61381, "repeater interval retains wait plus jitter"));
	// VR_Test_Check(!e.MG_T_bad, "repeater retains physical player activator");
	qc::VR_Test_Check(float(!E(e)->MG_T_bad), QSTR(61382, "repeater retains physical player activator"));
	// e = find(world, targetname, "mgtt_stopped_sink");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61383, "mgtt_stopped_sink"));
	// VR_Test_Check(e.cnt == 0, "toggled-off repeater never fires");
	qc::VR_Test_Check(float(E(e)->cnt == 0.0f), QSTR(61384, "toggled-off repeater never fires"));
	// e = find(world, targetname, "mgtt_delayed_sink");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61385, "mgtt_delayed_sink"));
	// VR_Test_Check(e.cnt == 0, "all canceled delayed activations stay canceled");
	qc::VR_Test_Check(float(E(e)->cnt == 0.0f), QSTR(61386, "all canceled delayed activations stay canceled"));
	// e = find(world, targetname, "mgtt_other_sink");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61387, "mgtt_other_sink"));
	// VR_Test_Check(e.cnt == 1 && !e.MG_T_bad, "unrelated delayed target fires once with actor");
	t0 = E(e)->cnt == 1.0f;
	if (QI(t0))
	{
		t1 = !E(e)->MG_T_bad;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61388, "unrelated delayed target fires once with actor"));
	// VR_Test_Check(!find(world, targetname, "mgtt_fade_dead"), "fade removes the dead target");
	qc::VR_Test_Check(float(QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61389, "mgtt_fade_dead")))), QSTR(61390, "fade removes the dead target"));
	// e = find(world, targetname, "mgtt_fade_alive");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61391, "mgtt_fade_alive"));
	// VR_Test_Check(e && e.health == 1 && e.alpha == 1, "fade preserves living target");
	if (e)
	{
		t0 = E(e)->health == 1.0f;
	}
	t0 = QF(e) && t0;
	if (QI(t0))
	{
		t1 = E(e)->alpha == 1.0f;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61392, "fade preserves living target"));
	// e = find(world, targetname, "mgtt_light_sink");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61393, "mgtt_light_sink"));
	// VR_Test_Check(e.cnt == 11 && !e.MG_T_bad, "lightning flags and delayed double pulses preserve activator");
	t0 = E(e)->cnt == 11.0f;
	if (QI(t0))
	{
		t1 = !E(e)->MG_T_bad;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61394, "lightning flags and delayed double pulses preserve activator"));
	// entity timed = find(world, targetname, "mgtt_timed");
	timed = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61395, "mgtt_timed"));
	// VR_Test_Check(timed.count == 2, "actual timed-counter timeout restores original count");
	qc::VR_Test_Check(float(E(timed)->count == 2.0f), QSTR(61396, "actual timed-counter timeout restores original count"));
	// self = timed; activator = manager.MG_T_actor;
	G->self = Ent (timed);
	G->activator = E(manager)->MG_T_actor;
	// MG_counter_timed_use(); MG_counter_timed_use();
	qc::MG_counter_timed_use();
	qc::MG_counter_timed_use();
	// e = find(world, targetname, "mgtt_timed_sink");
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61397, "mgtt_timed_sink"));
	// VR_Test_Check(e.cnt == 1 && !e.MG_T_bad, "timed completion fires immediately once after reset");
	t0 = E(e)->cnt == 1.0f;
	if (QI(t0))
	{
		t1 = !E(e)->MG_T_bad;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61398, "timed completion fires immediately once after reset"));
	// e = find(world, targetname, "mgtt_repeat"); self = e; MG_repeater_use();
	e = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61399, "mgtt_repeat"));
	G->self = Ent (e);
	qc::MG_repeater_use();
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// remove(manager);
	QBUILTIN(qb::remove, manager);
	// };
}

// vr_mg_trigger_test.qc:56
void MG_T_Interactions (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Interactions, 3);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float oldItems, oldThrow, oldCoop;
	int caller, button, thrown, door, corpse, live, cleanup, explosion, t0;
	// entity caller = self;
	caller = G->self.ofs ();
	// float oldItems = p.items;
	oldItems = E(p)->items;
	// entity button = spawn(); self = button;
	button = QBUILTINI(qb::spawn);
	G->self = Ent (button);
	// button.classname = "func_button"; button.state = STATE_BOTTOM; button.spawnflags = 16; button.speed = 100;
	Ent (button).set (&qfields::classname, game::Str (QSTR(54047, "func_button")));
	Ent (button).set (&qfields::state, G->TRUE_);
	Ent (button).set (&qfields::spawnflags, 16.0f);
	Ent (button).set (&qfields::speed, 100.0f);
	// button.pos1 = button.origin = '0 0 4000'; button.pos2 = button.pos1 + '0 0 1';
	Ent (button).set (&qfields::origin, glm::vec3(0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos1, glm::vec3(0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos2, E(button)->pos1 + glm::vec3(0.0f, 0.0f, 1.0f));
	// button.noise = "buttons/switch02.wav"; precache_sound(button.noise);
	Ent (button).set (&qfields::noise, game::Str (QSTR(56436, "buttons/switch02.wav")));
	QBUILTIN(qb::precache_sound, E(button)->noise.bits ());
	// MG_ButtonInit();
	qc::MG_ButtonInit();
	// VR_Test_Check(button.items == IT_KEY1, "authored silver key button bit16 selects silver key");
	qc::VR_Test_Check(float(E(button)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_), QSTR(61400, "authored silver key button bit16 selects silver key"));
	// p.items = 0; other = p; button_handtouch();
	Ent (p).set (&qfields::items, 0.0f);
	G->other = Ent (p);
	qc::button_handtouch();
	// VR_Test_Check(button.state == STATE_BOTTOM, "hand cannot bypass authored key button");
	qc::VR_Test_Check(float(E(button)->state == G->TRUE_), QSTR(61401, "hand cannot bypass authored key button"));
	// VR_Button_PressBy(p,cVR_MainHand,button);
	qc::VR_Button_PressBy(p, G->TRUE_, button);
	// VR_Test_Check(button.state == STATE_BOTTOM, "held prop/weapon activation cannot bypass key button");
	qc::VR_Test_Check(float(E(button)->state == G->TRUE_), QSTR(61402, "held prop/weapon activation cannot bypass key button"));
	// entity thrown = spawn(); thrown.classname = "thrown_weapon"; thrown.movetype = MOVETYPE_TOSS;
	thrown = QBUILTINI(qb::spawn);
	Ent (thrown).set (&qfields::classname, game::Str (QSTR(53762, "thrown_weapon")));
	Ent (thrown).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// thrown.carry_letgo = p; thrown.velocity = '1000 0 0';
	Ent (thrown).set (&qfields::carry_letgo, Ent (p));
	Ent (thrown).set (&qfields::velocity, glm::vec3(1000.0f, 0.0f, 0.0f));
	// float oldThrow = cvar_hget(cvarh_vr_button_throw); cvar_set("vr_button_throw","1");
	oldThrow = qbi::cvar_hget(G->cvarh_vr_button_throw);
	QBUILTIN(qb::cvar_set, QSTR(51687, "vr_button_throw"), QSTR(54853, "1"));
	// other = thrown; button_touch_any();
	G->other = Ent (thrown);
	qc::button_touch_any();
	// VR_Test_Check(button.state == STATE_BOTTOM, "thrown weapon cannot bypass key button");
	qc::VR_Test_Check(float(E(button)->state == G->TRUE_), QSTR(61406, "thrown weapon cannot bypass key button"));
	// p.items = IT_KEY1; other = p; button_handtouch();
	Ent (p).set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	G->other = Ent (p);
	qc::button_handtouch();
	// VR_Test_Check(button.state == STATE_UP && !button.items && !(p.items & IT_KEY1), "physical key press consumes the player's key and permanently unlocks ordinary 
	t0 = QI(E(button)->state == G->VR_ATT_DAGGER_);
	if (t0)
	{
		t1 = !E(button)->items;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !(float)((int)E(p)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61407, "physical key press consumes the player's key and permanently..."));
	// button.state = STATE_BOTTOM; button.nextthink = -1;
	Ent (button).set (&qfields::state, G->TRUE_);
	Ent (button).set (&qfields::nextthink, -1.0f);
	// button.spawnflags = 40; MG_ButtonInit(); p.items = IT_KEY2; other = p; button_handtouch();
	Ent (button).set (&qfields::spawnflags, 40.0f);
	qc::MG_ButtonInit();
	Ent (p).set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
	G->other = Ent (p);
	qc::button_handtouch();
	// VR_Test_Check(button.items == IT_KEY2 && !(p.items & IT_KEY2), "gold key plus always-required flag keeps button locked after spending key");
	t0 = QI(E(button)->items == G->QVR_VRBITS0_MAINHAND_BUSY_);
	if (t0)
	{
		t1 = !(float)((int)E(p)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_);
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61408, "gold key plus always-required flag keeps button locked after..."));
	// button.state = STATE_BOTTOM; button.nextthink = -1; button_handtouch();
	Ent (button).set (&qfields::state, G->TRUE_);
	Ent (button).set (&qfields::nextthink, -1.0f);
	qc::button_handtouch();
	// VR_Test_Check(button.state == STATE_BOTTOM, "always-required button needs another key for another physical press");
	qc::VR_Test_Check(float(E(button)->state == G->TRUE_), QSTR(61409, "always-required button needs another key for another physica..."));
	// cvar_set("vr_button_throw",ftos(oldThrow)); p.items = oldItems;
	QBUILTIN(qb::ftos, oldThrow);
	QBUILTIN(qb::cvar_set, QSTR(51687, "vr_button_throw"), F(OFS_RETURN));
	Ent (p).set (&qfields::items, oldItems);
	// remove(button); remove(thrown);
	QBUILTIN(qb::remove, button);
	QBUILTIN(qb::remove, thrown);
	// entity door = spawn(); self = door; door.noise2 = "misc/null.wav"; precache_sound(door.noise2);
	door = QBUILTINI(qb::spawn);
	G->self = Ent (door);
	Ent (door).set (&qfields::noise2, game::Str (QSTR(54326, "misc/null.wav")));
	QBUILTIN(qb::precache_sound, E(door)->noise2.bits ());
	// door.origin = '0 0 4000'; door.pos1 = door.origin + '100 0 0'; door.speed = 50; door.speed2 = 100; door.cnt = 5;
	Ent (door).set (&qfields::origin, glm::vec3(0.0f, 0.0f, 4000.0f));
	Ent (door).set (&qfields::pos1, E(door)->origin + glm::vec3(100.0f, 0.0f, 0.0f));
	Ent (door).set (&qfields::speed, 50.0f);
	Ent (door).set (&qfields::speed2, 100.0f);
	Ent (door).set (&qfields::cnt, 5.0f);
	// door_go_down(); VR_Test_Check(fabs(vlen(door.velocity)-100)<0.001,"official door speed2 controls closing velocity");
	qc::door_go_down();
	qc::VR_Test_Check(float(qbi::fabs(qbi::vlen(E(door)->velocity) + -100.0f) < 0.00100000005f), QSTR(61410, "official door speed2 controls closing velocity"));
	// door.speed2 = 0; door_go_down(); VR_Test_Check(fabs(vlen(door.velocity)-50)<0.001,"official door without speed2 ignores Honey cnt multiplier");
	Ent (door).set (&qfields::speed2, 0.0f);
	qc::door_go_down();
	qc::VR_Test_Check(float(qbi::fabs(qbi::vlen(E(door)->velocity) + -50.0f) < 0.00100000005f), QSTR(61411, "official door without speed2 ignores Honey cnt multiplier"));
	// remove(door);
	QBUILTIN(qb::remove, door);
	// entity corpse = spawn(); corpse.flags = FL_MONSTER; corpse.health = 0; corpse.targetname = "mgtt_cleanup_dead";
	corpse = QBUILTINI(qb::spawn);
	Ent (corpse).set (&qfields::flags, G->FL_MONSTER_);
	Ent (corpse).set (&qfields::health, 0.0f);
	Ent (corpse).set (&qfields::targetname, game::Str (QSTR(61412, "mgtt_cleanup_dead")));
	// entity live = spawn(); live.flags = FL_MONSTER; live.health = 1; live.targetname = "mgtt_cleanup_live";
	live = QBUILTINI(qb::spawn);
	Ent (live).set (&qfields::flags, G->FL_MONSTER_);
	Ent (live).set (&qfields::health, 1.0f);
	Ent (live).set (&qfields::targetname, game::Str (QSTR(61413, "mgtt_cleanup_live")));
	// entity cleanup = spawn(); self = cleanup; float oldCoop = coop; coop = 1; trigger_cleanup_corpses(); MG_cleanup_corpses_use(); coop = oldCoop;
	cleanup = QBUILTINI(qb::spawn);
	G->self = Ent (cleanup);
	oldCoop = G->coop;
	G->coop = 1.0f;
	qc::trigger_cleanup_corpses();
	qc::MG_cleanup_corpses_use();
	G->coop = oldCoop;
	// VR_Test_Check(!find(world,targetname,"mgtt_cleanup_dead") && find(world,targetname,"mgtt_cleanup_live") == live && p.health > 0,"cooperative corpse cleanup remo
	t0 = QI(QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61412, "mgtt_cleanup_dead"))));
	if (t0)
	{
		t1 = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61413, "mgtt_cleanup_live")) == live;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(p)->health > 0.0f;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61414, "cooperative corpse cleanup removes dead monsters and preserv..."));
	// remove(live);
	QBUILTIN(qb::remove, live);
	// entity explosion = spawn(); self = explosion; explosion.spawnflags = 1; explosion.delay = 0.05;
	explosion = QBUILTINI(qb::spawn);
	G->self = Ent (explosion);
	Ent (explosion).set (&qfields::spawnflags, 1.0f);
	Ent (explosion).set (&qfields::delay, 0.0500000007f);
	// explosion.target = "mgtt_explosion_sink"; explosion.targetname = "mgtt_explosion";
	Ent (explosion).set (&qfields::target, game::Str (QSTR(61376, "mgtt_explosion_sink")));
	Ent (explosion).set (&qfields::targetname, game::Str (QSTR(61415, "mgtt_explosion")));
	// MG_T_NewSink(explosion.target); trigger_explosion(); activator = p; MG_trigger_explosion_use();
	qc::MG_T_NewSink(QI(E(explosion)->target.bits ()));
	qc::trigger_explosion();
	G->activator = Ent (p);
	qc::MG_trigger_explosion_use();
	// VR_Test_Check(explosion.takedamage == DAMAGE_NO && explosion.nextthink > time,"official explosion is an activated delayed point effect without Rogue brush behav
	t0 = QI(E(explosion)->takedamage == G->cVR_OffHand);
	if (t0)
	{
		t1 = E(explosion)->nextthink > G->time;
	}
	qc::VR_Test_Check(float(QF(t0) && t1), QSTR(61416, "official explosion is an activated delayed point effect with..."));
	// self = caller;
	G->self = Ent (caller);
	// };
}

// vr_mg_trigger_test.qc:99
void MG_T_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Start, 7);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	int oldself, oldother, oldact, p, manager, r, stopped, source, killer, counter, loop, loopsink, change, changed, dead, alive, fade, freeze, frozenTarget, quake, light_sink, endpoint, endpoint2, bolt;
	glm::vec3 punch, view, oldOrigin;
	// entity oldself = self; entity oldother = other; entity oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// VR_Test_Begin("mgtriggertest");
	qc::VR_Test_Begin(QSTR(61417, "mgtriggertest"));
	// if(!p || !MG_WorldCampaign()) { dprint("mgtriggertest: native campaign with a player required\n"); return; }
	if (QCPP_ENOT(p) || !qc::MG_WorldCampaign())
	{
		QBUILTIN(qb::dprint, QSTR(61418, "mgtriggertest: native campaign with a player required\n"));
		return;
	}
	// MG_T_Interactions(p);
	qc::MG_T_Interactions(p);
	// entity manager = spawn(); manager.MG_T_actor = p;
	manager = QBUILTINI(qb::spawn);
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	// manager.think = MG_T_Finish; manager.nextthink = time + 0.45;
	Ent (manager).set (&qfields::think, G->MG_T_Finish);
	Ent (manager).set (&qfields::nextthink, G->time + 0.449999988f);
	// MG_T_NewSink("mgtt_repeat_sink"); MG_T_NewSink("mgtt_stopped_sink");
	qc::MG_T_NewSink(QSTR(61378, "mgtt_repeat_sink"));
	qc::MG_T_NewSink(QSTR(61383, "mgtt_stopped_sink"));
	// entity r = spawn(); self = r; r.targetname = "mgtt_repeat"; r.target = "mgtt_repeat_sink";
	r = QBUILTINI(qb::spawn);
	G->self = Ent (r);
	Ent (r).set (&qfields::targetname, game::Str (QSTR(61399, "mgtt_repeat")));
	Ent (r).set (&qfields::target, game::Str (QSTR(61378, "mgtt_repeat_sink")));
	// r.wait = 0.075; r.pausetime = 0.025; trigger_repeater(); activator = p;
	Ent (r).set (&qfields::wait, 0.075000003f);
	Ent (r).set (&qfields::pausetime, 0.0250000004f);
	qc::trigger_repeater();
	G->activator = Ent (p);
	// MG_repeater_use(); VR_Test_Check(r.nextthink >= time + 0.074 && r.nextthink <= time + 0.101, "repeater schedules first interval with random jitter");
	qc::MG_repeater_use();
	t1 = G->time + 0.074000001f;
	t0 = E(r)->nextthink >= t1;
	if (QI(t0))
	{
		t1 = E(r)->nextthink <= (G->time + 0.101000004f);
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61421, "repeater schedules first interval with random jitter"));
	// entity stopped = spawn(); self = stopped; stopped.target = "mgtt_stopped_sink"; stopped.spawnflags = 1;
	stopped = QBUILTINI(qb::spawn);
	G->self = Ent (stopped);
	Ent (stopped).set (&qfields::target, game::Str (QSTR(61383, "mgtt_stopped_sink")));
	Ent (stopped).set (&qfields::spawnflags, 1.0f);
	// trigger_repeater(); MG_repeater_use(); VR_Test_Check(!stopped.nextthink && stopped.think == SUB_Null, "start-on repeater toggles fully off");
	qc::trigger_repeater();
	qc::MG_repeater_use();
	t0 = !E(stopped)->nextthink;
	if (QI(t0))
	{
		t1 = E(stopped)->think == G->SUB_Null;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61422, "start-on repeater toggles fully off"));
	// MG_T_NewSink("mgtt_delayed_sink"); MG_T_NewSink("mgtt_other_sink");
	qc::MG_T_NewSink(QSTR(61385, "mgtt_delayed_sink"));
	qc::MG_T_NewSink(QSTR(61387, "mgtt_other_sink"));
	// entity source = MG_T_NewRelay("mgtt_delayed_sink"); self = source;
	source = qc::MG_T_NewRelay(QSTR(61385, "mgtt_delayed_sink"));
	G->self = Ent (source);
	// source.targetname = "mgtt_cancel"; source.delay = 0.1; activator = p;
	Ent (source).set (&qfields::targetname, game::Str (QSTR(61423, "mgtt_cancel")));
	Ent (source).set (&qfields::delay, 0.100000001f);
	G->activator = Ent (p);
	// SUB_UseTargets(); source.delay = 0.2; SUB_UseTargets();
	qc::SUB_UseTargets();
	Ent (source).set (&qfields::delay, 0.200000003f);
	qc::SUB_UseTargets();
	// VR_Test_Check(MG_CountTargets(source) == 1, "delayed source retains its independent target");
	qc::VR_Test_Check(float(qc::MG_CountTargets(source) == 1.0f), QSTR(61424, "delayed source retains its independent target"));
	// entity killer = spawn(); self = killer; killer.killtarget = "mgtt_cancel"; SUB_UseTargets();
	killer = QBUILTINI(qb::spawn);
	G->self = Ent (killer);
	Ent (killer).set (&qfields::killtarget, game::Str (QSTR(61423, "mgtt_cancel")));
	qc::SUB_UseTargets();
	// VR_Test_Check(!find(world, targetname, "mgtt_cancel"), "killtarget cancels source plus every pending use"); remove(killer);
	qc::VR_Test_Check(float(QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61423, "mgtt_cancel")))), QSTR(61425, "killtarget cancels source plus every pending use"));
	QBUILTIN(qb::remove, killer);
	// source = MG_T_NewRelay("mgtt_other_sink"); self = source; source.delay = 0.1; SUB_UseTargets();
	source = qc::MG_T_NewRelay(QSTR(61387, "mgtt_other_sink"));
	G->self = Ent (source);
	Ent (source).set (&qfields::delay, 0.100000001f);
	qc::SUB_UseTargets();
	// entity counter = spawn(); self = counter; counter.count = 2; counter.delay = 0.12; counter.spawnflags = 1;
	counter = QBUILTINI(qb::spawn);
	G->self = Ent (counter);
	Ent (counter).set (&qfields::count, 2.0f);
	Ent (counter).set (&qfields::delay, 0.119999997f);
	Ent (counter).set (&qfields::spawnflags, 1.0f);
	// counter.target = "mgtt_timed_sink"; counter.targetname = "mgtt_timed";
	Ent (counter).set (&qfields::target, game::Str (QSTR(61397, "mgtt_timed_sink")));
	Ent (counter).set (&qfields::targetname, game::Str (QSTR(61395, "mgtt_timed")));
	// MG_T_NewSink("mgtt_timed_sink"); trigger_counter_timed(); MG_counter_timed_use();
	qc::MG_T_NewSink(QSTR(61397, "mgtt_timed_sink"));
	qc::trigger_counter_timed();
	qc::MG_counter_timed_use();
	// VR_Test_Check(counter.count == 1 && fabs(counter.nextthink - time - 0.12) < 0.001, "timed counter schedules authored inactivity window");
	t0 = E(counter)->count == 1.0f;
	if (QI(t0))
	{
		t1 = qbi::fabs((E(counter)->nextthink - G->time) - 0.119999997f) < 0.00100000005f;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61426, "timed counter schedules authored inactivity window"));
	// entity loop = spawn(); self = loop; loop.count = 2; loop.spawnflags = 3; loop.target = "mgtt_loop_sink";
	loop = QBUILTINI(qb::spawn);
	G->self = Ent (loop);
	Ent (loop).set (&qfields::count, 2.0f);
	Ent (loop).set (&qfields::spawnflags, 3.0f);
	Ent (loop).set (&qfields::target, game::Str (QSTR(61427, "mgtt_loop_sink")));
	// entity loopsink = MG_T_NewSink(loop.target); trigger_counter(); MG_counter_use(); MG_counter_use();
	loopsink = qc::MG_T_NewSink(QI(E(loop)->target.bits ()));
	qc::trigger_counter();
	qc::MG_counter_use();
	qc::MG_counter_use();
	// VR_Test_Check(loopsink.cnt == 1 && loop.count == 2, "looping counter restores authored count on completion");
	t0 = E(loopsink)->cnt == 1.0f;
	if (QI(t0))
	{
		t1 = E(loop)->count == 2.0f;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61428, "looping counter restores authored count on completion"));
	// entity change = spawn(); entity changed = spawn(); changed.targetname = "mgtt_rewire"; changed.target = "old";
	change = QBUILTINI(qb::spawn);
	changed = QBUILTINI(qb::spawn);
	Ent (changed).set (&qfields::targetname, game::Str (QSTR(61429, "mgtt_rewire")));
	Ent (changed).set (&qfields::target, game::Str (QSTR(61430, "old")));
	// self = change; change.target = "mgtt_rewire"; change.killtarget = "new"; trigger_changetarget(); MG_changetarget_use();
	G->self = Ent (change);
	Ent (change).set (&qfields::target, game::Str (QSTR(61429, "mgtt_rewire")));
	Ent (change).set (&qfields::killtarget, game::Str (QSTR(61431, "new")));
	qc::trigger_changetarget();
	qc::MG_changetarget_use();
	// VR_Test_Check(changed.target == "new" && find(world,targetname,"mgtt_rewire") == changed, "changetarget rewrites without removing endpoint");
	t0 = QCPP_SEQ(E(changed)->target, QSTR(61431, "new"));
	if (QI(t0))
	{
		t1 = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61429, "mgtt_rewire")) == changed;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61432, "changetarget rewrites without removing endpoint"));
	// entity dead = spawn(); dead.health = 0; dead.targetname = "mgtt_fade_dead";
	dead = QBUILTINI(qb::spawn);
	Ent (dead).set (&qfields::health, 0.0f);
	Ent (dead).set (&qfields::targetname, game::Str (QSTR(61389, "mgtt_fade_dead")));
	// entity alive = spawn(); alive.health = 1; alive.targetname = "mgtt_fade_alive";
	alive = QBUILTINI(qb::spawn);
	Ent (alive).set (&qfields::health, 1.0f);
	Ent (alive).set (&qfields::targetname, game::Str (QSTR(61391, "mgtt_fade_alive")));
	// entity fade = spawn(); self = fade; fade.target = dead.targetname; fade.delay = 0.1; trigger_fade(); MG_spawn_fade_manager();
	fade = QBUILTINI(qb::spawn);
	G->self = Ent (fade);
	Ent (fade).set (&qfields::target, E(dead)->targetname);
	Ent (fade).set (&qfields::delay, 0.100000001f);
	qc::trigger_fade();
	qc::MG_spawn_fade_manager();
	// fade.target = alive.targetname; MG_spawn_fade_manager();
	Ent (fade).set (&qfields::target, E(alive)->targetname);
	qc::MG_spawn_fade_manager();
	// entity freeze = spawn(); entity frozenTarget = spawn(); frozenTarget.targetname = "mgtt_freeze"; frozenTarget.nextthink = time + 1; frozenTarget.think = SUB_Nul
	freeze = QBUILTINI(qb::spawn);
	frozenTarget = QBUILTINI(qb::spawn);
	Ent (frozenTarget).set (&qfields::targetname, game::Str (QSTR(61433, "mgtt_freeze")));
	Ent (frozenTarget).set (&qfields::nextthink, G->time + 1.0f);
	Ent (frozenTarget).set (&qfields::think, G->SUB_Null);
	// self = freeze; freeze.target = frozenTarget.targetname; trigger_freeze(); MG_SUB_FreezeTargets();
	G->self = Ent (freeze);
	Ent (freeze).set (&qfields::target, E(frozenTarget)->targetname);
	qc::trigger_freeze();
	qc::MG_SUB_FreezeTargets();
	// VR_Test_Check(frozenTarget.MG_is_frozen && frozenTarget.MG_storednextthink == time + 1, "freeze saves pending think time");
	t0 = E(frozenTarget)->MG_is_frozen;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(frozenTarget)->MG_storednextthink == (G->time + 1.0f);
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61434, "freeze saves pending think time"));
	// MG_SUB_FreezeTargets(); VR_Test_Check(!frozenTarget.MG_is_frozen && frozenTarget.nextthink == time + 1, "freeze toggle restores authored pending time");
	qc::MG_SUB_FreezeTargets();
	t0 = !E(frozenTarget)->MG_is_frozen;
	if (QI(t0))
	{
		t1 = E(frozenTarget)->nextthink == (G->time + 1.0f);
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61435, "freeze toggle restores authored pending time"));
	// entity quake = spawn(); self = quake; quake.spawnflags = 1; quake.wait = 0.2; trigger_screenshake(); MG_screenshake_use();
	quake = QBUILTINI(qb::spawn);
	G->self = Ent (quake);
	Ent (quake).set (&qfields::spawnflags, 1.0f);
	Ent (quake).set (&qfields::wait, 0.200000003f);
	qc::trigger_screenshake();
	qc::MG_screenshake_use();
	// vector punch = p.punchangle; vector view = p.v_angle; vector oldOrigin = p.origin;
	punch = E(p)->punchangle;
	view = E(p)->v_angle;
	oldOrigin = E(p)->origin;
	// MG_T_Shake(); VR_Test_Check(p.punchangle == punch && p.v_angle == view && p.origin == oldOrigin, "quake feedback never forces head angles or tracked position");
	qc::MG_T_Shake();
	t0 = qveq(E(p)->punchangle, punch);
	if (QI(t0))
	{
		t1 = qveq(E(p)->v_angle, view);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qveq(E(p)->origin, oldOrigin);
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61436, "quake feedback never forces head angles or tracked position"));
	// entity light_sink = MG_T_NewSink("mgtt_light_sink");
	light_sink = qc::MG_T_NewSink(QSTR(61393, "mgtt_light_sink"));
	// entity endpoint = spawn(); endpoint.targetname = "mgtt_light_end"; endpoint.target = light_sink.targetname;
	endpoint = QBUILTINI(qb::spawn);
	Ent (endpoint).set (&qfields::targetname, game::Str (QSTR(61437, "mgtt_light_end")));
	Ent (endpoint).set (&qfields::target, E(light_sink)->targetname);
	// setorigin(endpoint,p.origin + '0 0 48');
	QBUILTIN(qb::setorigin, endpoint, E(p)->origin + glm::vec3(0.0f, 0.0f, 48.0f));
	// entity endpoint2 = spawn(); endpoint2.targetname = endpoint.targetname; endpoint2.target = light_sink.targetname;
	endpoint2 = QBUILTINI(qb::spawn);
	Ent (endpoint2).set (&qfields::targetname, E(endpoint)->targetname);
	Ent (endpoint2).set (&qfields::target, E(light_sink)->targetname);
	// setorigin(endpoint2,p.origin + '8 0 48');
	QBUILTIN(qb::setorigin, endpoint2, E(p)->origin + glm::vec3(8.0f, 0.0f, 48.0f));
	// entity bolt = spawn(); self = bolt; bolt.target = endpoint.targetname; setorigin(bolt,p.origin + '0 0 48'); trigger_lightning();
	bolt = QBUILTINI(qb::spawn);
	G->self = Ent (bolt);
	Ent (bolt).set (&qfields::target, E(endpoint)->targetname);
	QBUILTIN(qb::setorigin, bolt, E(p)->origin + glm::vec3(0.0f, 0.0f, 48.0f));
	qc::trigger_lightning();
	// MG_play_lightning(); // two endpoints, each immediate plus delayed (4)
	qc::MG_play_lightning();
	// bolt.spawnflags = 8; MG_play_lightning(); // once each (2)
	Ent (bolt).set (&qfields::spawnflags, 8.0f);
	qc::MG_play_lightning();
	// bolt.spawnflags = 4; MG_play_lightning(); // no endpoint targets (0)
	Ent (bolt).set (&qfields::spawnflags, 4.0f);
	qc::MG_play_lightning();
	// bolt.spawnflags = 9; MG_play_lightning(); // one random endpoint once (1)
	Ent (bolt).set (&qfields::spawnflags, 9.0f);
	qc::MG_play_lightning();
	// bolt.spawnflags = 10; MG_play_lightning(); // backwards trace once each (2)
	Ent (bolt).set (&qfields::spawnflags, 10.0f);
	qc::MG_play_lightning();
	// bolt.spawnflags = 24; MG_play_lightning(); // silent MG3 once each (2)
	Ent (bolt).set (&qfields::spawnflags, 24.0f);
	qc::MG_play_lightning();
	// VR_Test_Check(light_sink.cnt == 9, "lightning immediate endpoint pulses honor all flags");
	qc::VR_Test_Check(float(E(light_sink)->cnt == 9.0f), QSTR(61444, "lightning immediate endpoint pulses honor all flags"));
	// self = oldself; other = oldother; activator = oldact;
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}

// vr_mg_trigger_test.qc:157
void MG_T_MapFinish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapFinish, 5);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	int manager, counter, door, monster, rep;
	// entity manager = self;
	manager = G->self.ofs ();
	// entity counter = find(world,targetname,"rune_puz_counter");
	counter = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61445, "rune_puz_counter"));
	// VR_Test_Check(!counter, "authored rune puzzle counter completes exactly once");
	qc::VR_Test_Check(float(QCPP_ENOT(counter)), QSTR(61446, "authored rune puzzle counter completes exactly once"));
	// VR_Test_Check(!find(world,targetname,"rune_puz_1") && !find(world,targetname,"rune_puz_2"), "authored completion removes buttons and pending flashes");
	t0 = QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61447, "rune_puz_1")));
	if (QI(t0))
	{
		t1 = QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61448, "rune_puz_2")));
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61449, "authored completion removes buttons and pending flashes"));
	// entity door = find(world,targetname,"rune_puz_unlock");
	door = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61450, "rune_puz_unlock"));
	// while(door && door.classname != "door") door = find(door,targetname,"rune_puz_unlock");
	for (;;)
	{
		frame.loop (1);
		if (door)
		{
			t0 = QCPP_SNE(E(door)->classname, QSTR(55536, "door"));
		}
		t0 = QF(door) && t0;
		if (!QI(t0)) break;
		door = QBUILTINI(qb::find, door, fld::targetname, QSTR(61450, "rune_puz_unlock"));
	}
	// VR_Test_Check(door && door.state == STATE_TOP && vlen(door.origin - door.pos2) < 0.01, "real engine movement reaches rune door authored 120-unit endpoint");
	if (door)
	{
		t0 = E(door)->state == G->cVR_OffHand;
	}
	t0 = QF(door) && t0;
	if (QI(t0))
	{
		t1 = qbi::vlen(E(door)->origin - E(door)->pos2) < 0.00999999978f;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(61451, "real engine movement reaches rune door authored 120-unit end..."));
	// entity monster = find(world,targetname,"rune_puz_unlock");
	monster = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61450, "rune_puz_unlock"));
	// while(monster && monster.classname != "monster_shalrath") monster = find(monster,targetname,"rune_puz_unlock");
	for (;;)
	{
		frame.loop (1);
		if (monster)
		{
			t0 = QCPP_SNE(E(monster)->classname, QSTR(53653, "monster_shalrath"));
		}
		t0 = QF(monster) && t0;
		if (!QI(t0)) break;
		monster = QBUILTINI(qb::find, monster, fld::targetname, QSTR(61450, "rune_puz_unlock"));
	}
	// VR_Test_Check(monster && !monster.MG_deferred, "authored puzzle completion activates deferred monster after 1.5 seconds");
	if (monster)
	{
		t0 = !E(monster)->MG_deferred;
	}
	qc::VR_Test_Check(float(QF(monster) && t0), QSTR(61452, "authored puzzle completion activates deferred monster after ..."));
	// VR_Test_Check(!find(world,targetname,"spookydoor_open_kill"), "authored quake sequence removes blocking geometry after nine seconds");
	qc::VR_Test_Check(float(QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61453, "spookydoor_open_kill")))), QSTR(61454, "authored quake sequence removes blocking geometry after nine..."));
	// entity rep = find(world,targetname,"spookydoor_lightning_repeater");
	rep = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61455, "spookydoor_lightning_repeater"));
	// VR_Test_Check(!rep, "authored quake sequence stops lightning repeater");
	qc::VR_Test_Check(float(QCPP_ENOT(rep)), QSTR(61456, "authored quake sequence stops lightning repeater"));
	// VR_Test_VerdictPart("mge5m2");
	qc::VR_Test_VerdictPart(QSTR(61457, "mge5m2"));
	// remove(manager);
	QBUILTIN(qb::remove, manager);
	// };
}

// vr_mg_trigger_test.qc:174
void MG_T_MapSecond ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapSecond, 5);
	float t0 = F(86271); // (read before written on a path: the VM's slot)
	int manager, counter, b;
	// entity manager = self;
	manager = G->self.ofs ();
	// entity counter = find(world,targetname,"rune_puz_counter");
	counter = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61445, "rune_puz_counter"));
	// VR_Test_Check(counter && counter.count == counter.cnt, "authored rune puzzle resets after missed two-second window");
	if (counter)
	{
		t0 = E(counter)->count == E(counter)->cnt;
	}
	qc::VR_Test_Check(float(QF(counter) && t0), QSTR(61458, "authored rune puzzle resets after missed two-second window"));
	// entity b = find(world,targetname,"rune_puz_1");
	b = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61447, "rune_puz_1"));
	// while(b && b.classname != "func_button") b = find(b,targetname,"rune_puz_1");
	for (;;)
	{
		frame.loop (1);
		if (b)
		{
			t0 = QCPP_SNE(E(b)->classname, QSTR(54047, "func_button"));
		}
		t0 = QF(b) && t0;
		if (!QI(t0)) break;
		b = QBUILTINI(qb::find, b, fld::targetname, QSTR(61447, "rune_puz_1"));
	}
	// self = b; other = manager.MG_T_actor; button_handtouch();
	G->self = Ent (b);
	G->other = E(manager)->MG_T_actor;
	qc::button_handtouch();
	// b = find(world,targetname,"rune_puz_2");
	b = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61448, "rune_puz_2"));
	// while(b && b.classname != "func_button") b = find(b,targetname,"rune_puz_2");
	for (;;)
	{
		frame.loop (1);
		if (b)
		{
			t0 = QCPP_SNE(E(b)->classname, QSTR(54047, "func_button"));
		}
		t0 = QF(b) && t0;
		if (!QI(t0)) break;
		b = QBUILTINI(qb::find, b, fld::targetname, QSTR(61448, "rune_puz_2"));
	}
	// self = b; other = manager.MG_T_actor; button_handtouch();
	G->self = Ent (b);
	G->other = E(manager)->MG_T_actor;
	qc::button_handtouch();
	// self = manager; manager.think = MG_T_MapFinish; manager.nextthink = MG_T_started + 10.2;
	G->self = Ent (manager);
	Ent (manager).set (&qfields::think, G->MG_T_MapFinish);
	Ent (manager).set (&qfields::nextthink, G->MG_T_started + 10.1999998f);
	// };
}

// vr_mg_trigger_test.qc:186
void MG_T_MapStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapStart, 2);
	float t0;
	int oldself, oldother, oldact, p, manager, teleport, d, b;
	// if(mapname != "mge5m2") { dprint("mgtriggertest: authored test needs mge5m2\n"); return; }
	if (QI(QCPP_SNE(G->mapname, QSTR(61457, "mge5m2"))))
	{
		QBUILTIN(qb::dprint, QSTR(61460, "mgtriggertest: authored test needs mge5m2\n"));
		return;
	}
	// entity oldself = self; entity oldother = other; entity oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player(); VR_Test_Begin("mgtriggertest"); MG_T_started = time;
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	qc::VR_Test_Begin(QSTR(61417, "mgtriggertest"));
	G->MG_T_started = G->time;
	// entity manager = spawn(); manager.MG_T_actor = p; manager.think = MG_T_MapSecond; manager.nextthink = time + 3.2;
	manager = QBUILTINI(qb::spawn);
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	Ent (manager).set (&qfields::think, G->MG_T_MapSecond);
	Ent (manager).set (&qfields::nextthink, G->time + 3.20000005f);
	// entity teleport = find(world,targetname,"voidtele"); MG_T_Fire("pickup_rune",p);
	teleport = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61462, "voidtele"));
	qc::MG_T_Fire(QSTR(61463, "pickup_rune"), p);
	// VR_Test_Check(teleport.target == "voidsave_2", "authored rune pickup rewires safety teleport");
	qc::VR_Test_Check(float(QCPP_SEQ(E(teleport)->target, QSTR(61464, "voidsave_2"))), QSTR(61465, "authored rune pickup rewires safety teleport"));
	// MG_T_Fire("trigger_1",p); VR_Test_Check(teleport.target == "voidsave_3", "authored progression advances safety teleport");
	qc::MG_T_Fire(QSTR(61466, "trigger_1"), p);
	t0 = E(teleport)->target.bits ();
	qc::VR_Test_Check(float(QCPP_SEQ(QI(t0), QSTR(61467, "voidsave_3"))), QSTR(61468, "authored progression advances safety teleport"));
	// entity d = find(world,targetname,"spookydoor_open");
	d = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61469, "spookydoor_open"));
	// VR_Test_Check(d && fabs(vlen(d.pos2-d.pos1)-60)<0.01, "authored movedir is exact door delta, independent of brush size");
	if (d)
	{
		t0 = qbi::fabs(qbi::vlen(E(d)->pos2 - E(d)->pos1) + -60.0f) < 0.00999999978f;
	}
	qc::VR_Test_Check(float(QF(d) && t0), QSTR(61470, "authored movedir is exact door delta, independent of brush s..."));
	// entity b = find(world,targetname,"rune_puz_1");
	b = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(61447, "rune_puz_1"));
	// while(b && b.classname != "func_button") b = find(b,targetname,"rune_puz_1");
	for (;;)
	{
		frame.loop (1);
		if (b)
		{
			t0 = QCPP_SNE(E(b)->classname, QSTR(54047, "func_button"));
		}
		t0 = QF(b) && t0;
		if (!QI(t0)) break;
		b = QBUILTINI(qb::find, b, fld::targetname, QSTR(61447, "rune_puz_1"));
	}
	// self = b; other = p; button_handtouch();
	G->self = Ent (b);
	G->other = Ent (p);
	qc::button_handtouch();
	// MG_T_Fire("spookydoor",p);
	qc::MG_T_Fire(QSTR(61471, "spookydoor"), p);
	// self = oldself; other = oldother; activator = oldact;
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}

// vr_mg_trigger_test.qc:203
void MG_T_LightningDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_LightningDamage, 7);
	int caller, oldother, oldact, p, dummy, endpoint, bolt;
	glm::vec3 startpos, raydir;
	// entity caller = self; entity oldother = other; entity oldact = activator;
	caller = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player(); VR_Test_Begin("mgtriggertest");
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	qc::VR_Test_Begin(QSTR(61417, "mgtriggertest"));
	// vector startpos = p.origin + '0 0 16';
	startpos = E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	// vector raydir = '1 0 0';
	raydir = glm::vec3(1.0f, 0.0f, 0.0f);
	// traceline(startpos,startpos+raydir*128,TRUE,p);
	QBUILTIN(qb::traceline, startpos, startpos + (raydir * 128.0f), G->TRUE_, p);
	// if(trace_fraction != 1) { raydir = '0 1 0'; traceline(startpos,startpos+raydir*128,TRUE,p); }
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3(0.0f, 1.0f, 0.0f);
		QBUILTIN(qb::traceline, startpos, startpos + (raydir * 128.0f), G->TRUE_, p);
	}
	// if(trace_fraction != 1) { raydir = '-1 0 0'; traceline(startpos,startpos+raydir*128,TRUE,p); }
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3(-1.0f, 0.0f, 0.0f);
		QBUILTIN(qb::traceline, startpos, startpos + (raydir * 128.0f), G->TRUE_, p);
	}
	// if(trace_fraction != 1) { raydir = '0 -1 0'; traceline(startpos,startpos+raydir*128,TRUE,p); }
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3(0.0f, -1.0f, 0.0f);
		QBUILTIN(qb::traceline, startpos, startpos + (raydir * 128.0f), G->TRUE_, p);
	}
	// if(trace_fraction != 1) { dprint("mgtriggertest: damage test needs a clear 128-unit corridor\n"); return; }
	if (G->trace_fraction != 1.0f)
	{
		QBUILTIN(qb::dprint, QSTR(61472, "mgtriggertest: damage test needs a clear 128-unit corridor\n"));
		return;
	}
	// entity dummy = spawn(); dummy.classname = "mgtt_damage_dummy"; dummy.solid = SOLID_BBOX;
	dummy = QBUILTINI(qb::spawn);
	Ent (dummy).set (&qfields::classname, game::Str (QSTR(61473, "mgtt_damage_dummy")));
	Ent (dummy).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// dummy.health = 100; dummy.takedamage = DAMAGE_YES; dummy.th_pain = SUB_NullPain;
	Ent (dummy).set (&qfields::health, 100.0f);
	Ent (dummy).set (&qfields::takedamage, G->TRUE_);
	Ent (dummy).set (&qfields::th_pain, G->SUB_NullPain);
	// setsize(dummy,'-4 -4 -4','4 4 4'); setorigin(dummy,startpos+raydir*64);
	QBUILTIN(qb::setsize, dummy, glm::vec3(-4.0f, -4.0f, -4.0f), glm::vec3(4.0f, 4.0f, 4.0f));
	QBUILTIN(qb::setorigin, dummy, startpos + (raydir * 64.0f));
	// entity endpoint = spawn(); endpoint.targetname = "mgtt_damage_end"; setorigin(endpoint,startpos+raydir*128);
	endpoint = QBUILTINI(qb::spawn);
	Ent (endpoint).set (&qfields::targetname, game::Str (QSTR(61474, "mgtt_damage_end")));
	QBUILTIN(qb::setorigin, endpoint, startpos + (raydir * 128.0f));
	// entity bolt = spawn(); self = bolt; bolt.target = endpoint.targetname; setorigin(bolt,startpos);
	bolt = QBUILTINI(qb::spawn);
	G->self = Ent (bolt);
	Ent (bolt).set (&qfields::target, E(endpoint)->targetname);
	QBUILTIN(qb::setorigin, bolt, startpos);
	// trigger_lightning(); bolt.dmg = 10; activator = p; MG_play_lightning();
	qc::trigger_lightning();
	Ent (bolt).set (&qfields::dmg, 10.0f);
	G->activator = Ent (p);
	qc::MG_play_lightning();
	// VR_Test_Check(dummy.health == 90,"lightning applies authored damage through native positional hit code");
	qc::VR_Test_Check(float(E(dummy)->health == 90.0f), QSTR(61475, "lightning applies authored damage through native positional ..."));
	// bolt.spawnflags = 2; MG_play_lightning();
	Ent (bolt).set (&qfields::spawnflags, 2.0f);
	qc::MG_play_lightning();
	// VR_Test_Check(dummy.health == 80,"backwards lightning trace applies the same authored damage");
	qc::VR_Test_Check(float(E(dummy)->health == 80.0f), QSTR(61476, "backwards lightning trace applies the same authored damage"));
	// dummy.wetsuit_finished = time+1; MG_play_lightning();
	Ent (dummy).set (&qfields::wetsuit_finished, G->time + 1.0f);
	qc::MG_play_lightning();
	// VR_Test_Check(dummy.health == 80,"lightning respects native wetsuit protection");
	qc::VR_Test_Check(float(E(dummy)->health == 80.0f), QSTR(61477, "lightning respects native wetsuit protection"));
	// remove(dummy); remove(endpoint); remove(bolt);
	QBUILTIN(qb::remove, dummy);
	QBUILTIN(qb::remove, endpoint);
	QBUILTIN(qb::remove, bolt);
	// self = caller; other = oldother; activator = oldact;
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// VR_Test_VerdictPart("damage");
	qc::VR_Test_VerdictPart(QSTR(61478, "damage"));
	// };
}

// vr_mg_trigger_test.qc:229
void MG_T_RetargetGate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_RetargetGate, 7);
	float t0 = F(86271); // (read before written on a path: the VM's slot)
	float carries;
	int caller, oldother, oldact, p, gate, olddest, dest, change;
	// entity caller = self; entity oldother = other; entity oldact = activator;
	caller = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// entity gate = find(world,classname,"trigger_teleport");
	gate = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53551, "trigger_teleport"));
	// while(gate && !portal_handles(gate,p)) gate = find(gate,classname,"trigger_teleport");
	for (;;)
	{
		frame.loop (1);
		if (gate)
		{
			t0 = !QBUILTINF(qb::portal_handles, gate, p);
		}
		t0 = QF(gate) && t0;
		if (!QI(t0)) break;
		gate = QBUILTINI(qb::find, gate, fld::classname, QSTR(53551, "trigger_teleport"));
	}
	// if(!gate) { dprint("mgtriggertest: retarget test needs a native visible teleporter\n"); return; }
	if (!gate)
	{
		QBUILTIN(qb::dprint, QSTR(61479, "mgtriggertest: retarget test needs a native visible teleport..."));
		return;
	}
	// entity olddest = find(world,targetname,gate.target);
	olddest = QBUILTINI(qb::find, G->world, fld::targetname, E(gate)->target.bits ());
	// entity dest = spawn(); self = dest; dest.targetname = "mgtt_gate_destination";
	dest = QBUILTINI(qb::spawn);
	G->self = Ent (dest);
	Ent (dest).set (&qfields::targetname, game::Str (QSTR(61480, "mgtt_gate_destination")));
	// dest.origin = olddest.origin + '128 64 -27'; dest.angles = olddest.mangle;
	Ent (dest).set (&qfields::origin, E(olddest)->origin + glm::vec3(128.0f, 64.0f, -27.0f));
	Ent (dest).set (&qfields::angles, E(olddest)->mangle);
	// info_teleport_destination();
	qc::info_teleport_destination();
	// gate.targetname = "mgtt_cached_gate"; gate.spawnflags = gate.spawnflags | 4;
	Ent (gate).set (&qfields::targetname, game::Str (QSTR(61484, "mgtt_cached_gate")));
	Ent (gate).set (&qfields::spawnflags, (float)((int)E(gate)->spawnflags | (int)4.0f));
	// entity change = spawn(); self = change; change.target = gate.targetname; change.killtarget = dest.targetname;
	change = QBUILTINI(qb::spawn);
	G->self = Ent (change);
	Ent (change).set (&qfields::target, E(gate)->targetname);
	Ent (change).set (&qfields::killtarget, E(dest)->targetname);
	// trigger_changetarget(); MG_changetarget_use();
	qc::trigger_changetarget();
	qc::MG_changetarget_use();
	// float carries = portal_handles(gate,p);
	carries = QBUILTINF(qb::portal_handles, gate, p);
	// dprint(sprintf("mgtriggertest: retarget cached gate carries %g expected destination (%.0f %.0f %.0f)\n",carries,dest.origin_x,dest.origin_y,dest.origin_z));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61485, "mgtriggertest: retarget cached gate carries %g expected dest..."), carries, E(dest)->origin.x, E(dest)->origin.y, E(dest)->origin.z));
	// remove(change); self = caller; other = oldother; activator = oldact;
	QBUILTIN(qb::remove, change);
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// localcmd("vr_portals_info\n");
	QBUILTIN(qb::localcmd, QSTR(61486, "vr_portals_info\n"));
	// };
}

// vr_mg_trigger_test.qc:247
void MG_TriggerTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TriggerTestFrame, 2);
	float request, t0;
	// float request = cvar_hget(cvarh_vr_mg_trigger_test); if(!request) return;
	request = qbi::cvar_hget(G->cvarh_vr_mg_trigger_test);
	if (!QI(request))
	{
		return;
	}
	// cvar_set("vr_mg_trigger_test","0");
	QBUILTIN(qb::cvar_set, QSTR(52683, "vr_mg_trigger_test"), QSTR(53525, "0"));
	// if(!MG_WorldCampaign()) { dprint("mgtriggertest: select a native campaign first\n"); return; }
	t0 = qc::MG_WorldCampaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(61487, "mgtriggertest: select a native campaign first\n"));
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	if (request == 2.0f)
	{
		qc::MG_T_MapStart();
		// };
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	if (request == 3.0f)
	{
		qc::MG_T_LightningDamage();
		// };
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	if (request == 4.0f)
	{
		qc::MG_T_RetargetGate();
		// };
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	qc::MG_T_Start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_T_Sink ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_Sink ();
	QCPP_DONEG();
}
void MG_T_NewSink ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG_T_NewSink (I(OFS_PARM0));
}
void MG_T_NewRelay ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG_T_NewRelay (I(OFS_PARM0));
}
void MG_T_Fire ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_Fire (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void MG_T_Finish ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_Finish ();
	QCPP_DONEG();
}
void MG_T_Interactions ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_Interactions (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG_T_Start ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_Start ();
	QCPP_DONEG();
}
void MG_T_MapFinish ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_MapFinish ();
	QCPP_DONEG();
}
void MG_T_MapSecond ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_MapSecond ();
	QCPP_DONEG();
}
void MG_T_MapStart ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_MapStart ();
	QCPP_DONEG();
}
void MG_T_LightningDamage ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_LightningDamage ();
	QCPP_DONEG();
}
void MG_T_RetargetGate ()
{
	float *const qg = qcvm->globals;
	qc::MG_T_RetargetGate ();
	QCPP_DONEG();
}
void MG_TriggerTestFrame ()
{
	float *const qg = qcvm->globals;
	qc::MG_TriggerTestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
