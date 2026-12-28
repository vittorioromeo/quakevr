// vr_mg_trigger_test.cpp -- the game code of QuakeC's vr_mg_trigger_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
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
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int SUB_UseTargets = 893;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_trigger_test.qc:8
void MG_T_Sink (Ent self)
{
	QCPP_FN (MG_T_Sink);
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (QI (QCPP_SNE (E (G->activator)->classname, QS ("player"))))
	{
		self.set (&qfields::MG_T_bad, self->MG_T_bad + 1.0f);
	}
	self.set (&qfields::MG_T_actor, G->activator);
	if (self->MG_T_last != 0.0f)
	{
		self.set (&qfields::MG_T_interval, G->time - self->MG_T_last);
	}
	self.set (&qfields::MG_T_last, G->time);
}

// vr_mg_trigger_test.qc:15
Ent MG_T_NewSink (Str name)
{
	QCPP_FN (MG_T_NewSink);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::targetname, name);
	Ent (e).set (&qfields::use, game::Fn (fnum::MG_T_Sink));
	return Ent (e);
}

// vr_mg_trigger_test.qc:18
Ent MG_T_NewRelay (Str name)
{
	QCPP_FN (MG_T_NewRelay);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::target, name);
	Ent (e).set (&qfields::use, game::Fn (fnum::SUB_UseTargets));
	return Ent (e);
}

// vr_mg_trigger_test.qc:21
void MG_T_Fire (Str name, Ent actor)
{
	QCPP_FN (MG_T_Fire);
	int oldself = G->self.ofs ();
	int r = qc::MG_T_NewRelay (name).ofs ();
	G->self = Ent (r);
	G->activator = actor;
	qc::SUB_UseTargets ();
	bi::remove (Ent (r));
	G->self = Ent (oldself);
}

// vr_mg_trigger_test.qc:25
void MG_T_Finish ()
{
	QCPP_FN (MG_T_Finish);
	float t1;
	int manager = G->self.ofs ();
	int e = bi::find (G->world, fld::targetname, QS ("mgtt_explosion_sink")).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt == 1.0f) && !E (e)->MG_T_bad),
	                   QS ("no-damage delayed explosion fires target once with activating player"));
	e = bi::find (G->world, fld::targetname, QS ("mgtt_repeat_sink")).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt >= 3.0f) && (E (e)->cnt <= 6.0f)), QS ("repeater fires at authored cadence"));
	qc::VR_Test_Check (float ((E (e)->MG_T_interval >= 0.074000001f) && (E (e)->MG_T_interval <= 0.119999997f)),
	                   QS ("repeater interval retains wait plus jitter"));
	qc::VR_Test_Check (float (!E (e)->MG_T_bad), QS ("repeater retains physical player activator"));
	e = bi::find (G->world, fld::targetname, QS ("mgtt_stopped_sink")).ofs ();
	qc::VR_Test_Check (float (E (e)->cnt == 0.0f), QS ("toggled-off repeater never fires"));
	e = bi::find (G->world, fld::targetname, QS ("mgtt_delayed_sink")).ofs ();
	qc::VR_Test_Check (float (E (e)->cnt == 0.0f), QS ("all canceled delayed activations stay canceled"));
	e = bi::find (G->world, fld::targetname, QS ("mgtt_other_sink")).ofs ();
	float t0 = E (e)->cnt == 1.0f;
	if (QI (t0))
	{
		t1 = !E (e)->MG_T_bad;
	}
	qc::VR_Test_Check (float (t0 && t1), QS ("unrelated delayed target fires once with actor"));
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, QS ("mgtt_fade_dead")).ofs ())),
	                   QS ("fade removes the dead target"));
	e = bi::find (G->world, fld::targetname, QS ("mgtt_fade_alive")).ofs ();
	if (e)
	{
		t0 = E (e)->health == 1.0f;
	}
	qc::VR_Test_Check (float (QF (e) && t0 && (E (e)->alpha == 1.0f)), QS ("fade preserves living target"));
	e = bi::find (G->world, fld::targetname, QS ("mgtt_light_sink")).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt == 11.0f) && !E (e)->MG_T_bad),
	                   QS ("lightning flags and delayed double pulses preserve activator"));
	int timed = bi::find (G->world, fld::targetname, QS ("mgtt_timed")).ofs ();
	qc::VR_Test_Check (float (E (timed)->count == 2.0f), QS ("actual timed-counter timeout restores original count"));
	G->self = Ent (timed);
	G->activator = E (manager)->MG_T_actor;
	qc::MG_counter_timed_use ();
	qc::MG_counter_timed_use ();
	e = bi::find (G->world, fld::targetname, QS ("mgtt_timed_sink")).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt == 1.0f) && !E (e)->MG_T_bad),
	                   QS ("timed completion fires immediately once after reset"));
	e = bi::find (G->world, fld::targetname, QS ("mgtt_repeat")).ofs ();
	G->self = Ent (e);
	qc::MG_repeater_use (game::self ());
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
	bi::remove (Ent (manager));
}

// vr_mg_trigger_test.qc:56
void MG_T_Interactions (Ent p)
{
	QCPP_FN (MG_T_Interactions);
	int caller = G->self.ofs ();
	float oldItems = E (p)->items;
	int button = bi::spawn ().ofs ();
	G->self = Ent (button);
	Ent (button).set (&qfields::classname, QS ("func_button"));
	Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
	Ent (button).set (&qfields::spawnflags, 16.0f);
	Ent (button).set (&qfields::speed, 100.0f);
	Ent (button).set (&qfields::origin, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos2, E (button)->pos1 + glm::vec3 (0.0f, 0.0f, 1.0f));
	Ent (button).set (&qfields::noise, QS ("buttons/switch02.wav"));
	bi::precache_sound (E (button)->noise);
	qc::MG_ButtonInit (game::self ());
	qc::VR_Test_Check (float (E (button)->items == qk::IT_KEY1), QS ("authored silver key button bit16 selects silver key"));
	p.set (&qfields::items, 0.0f);
	G->other = p;
	qc::button_handtouch ();
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM), QS ("hand cannot bypass authored key button"));
	qc::VR_Button_PressBy (p, qk::cVR_MainHand, Ent (button));
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM),
	                   QS ("held prop/weapon activation cannot bypass key button"));
	int thrown = bi::spawn ().ofs ();
	Ent (thrown).set (&qfields::classname, QS ("thrown_weapon"));
	Ent (thrown).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (thrown).set (&qfields::carry_letgo, p);
	Ent (thrown).set (&qfields::velocity, glm::vec3 (1000.0f, 0.0f, 0.0f));
	float oldThrow = qbi::cvar_hget (G->cvarh_vr_button_throw);
	bi::cvar_set (QS ("vr_button_throw"), QS ("1"));
	G->other = Ent (thrown);
	qc::button_touch_any ();
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM), QS ("thrown weapon cannot bypass key button"));
	p.set (&qfields::items, qk::IT_KEY1);
	G->other = p;
	qc::button_handtouch ();
	// VR_Test_Check(button.state == STATE_UP && !button.items && !(p.items & IT_KEY1), "physical key press consumes the player's key and permanently unlocks ordinary
	qc::VR_Test_Check (float ((E (button)->state == qk::STATE_UP) && !E (button)->items &&
	                          !(float)((int)E (p)->items & (int)qk::IT_KEY1)),
	                   QS ("physical key press consumes the player's key and permanently unlocks ordinary button"));
	Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
	Ent (button).set (&qfields::nextthink, -1.0f);
	Ent (button).set (&qfields::spawnflags, 40.0f);
	qc::MG_ButtonInit (game::self ());
	p.set (&qfields::items, qk::IT_KEY2);
	G->other = p;
	qc::button_handtouch ();
	qc::VR_Test_Check (float ((E (button)->items == qk::IT_KEY2) && !(float)((int)E (p)->items & (int)qk::IT_KEY2)),
	                   QS ("gold key plus always-required flag keeps button locked after spending key"));
	Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
	Ent (button).set (&qfields::nextthink, -1.0f);
	qc::button_handtouch ();
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM),
	                   QS ("always-required button needs another key for another physical press"));
	bi::cvar_set (QS ("vr_button_throw"), Str (QI (bi::ftos (oldThrow).bits ())));
	p.set (&qfields::items, oldItems);
	bi::remove (Ent (button));
	bi::remove (Ent (thrown));
	int door = bi::spawn ().ofs ();
	G->self = Ent (door);
	Ent (door).set (&qfields::noise2, QS ("misc/null.wav"));
	bi::precache_sound (E (door)->noise2);
	Ent (door).set (&qfields::origin, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (door).set (&qfields::pos1, E (door)->origin + glm::vec3 (100.0f, 0.0f, 0.0f));
	Ent (door).set (&qfields::speed, 50.0f);
	Ent (door).set (&qfields::speed2, 100.0f);
	Ent (door).set (&qfields::cnt, 5.0f);
	qc::door_go_down (game::self ());
	qc::VR_Test_Check (float (qbi::fabs (qbi::vlen (E (door)->velocity) + -100.0f) < 0.00100000005f),
	                   QS ("official door speed2 controls closing velocity"));
	Ent (door).set (&qfields::speed2, 0.0f);
	qc::door_go_down (game::self ());
	qc::VR_Test_Check (float (qbi::fabs (qbi::vlen (E (door)->velocity) + -50.0f) < 0.00100000005f),
	                   QS ("official door without speed2 ignores Honey cnt multiplier"));
	bi::remove (Ent (door));
	int corpse = bi::spawn ().ofs ();
	Ent (corpse).set (&qfields::flags, qk::FL_MONSTER);
	Ent (corpse).set (&qfields::health, 0.0f);
	Ent (corpse).set (&qfields::targetname, QS ("mgtt_cleanup_dead"));
	int live = bi::spawn ().ofs ();
	Ent (live).set (&qfields::flags, qk::FL_MONSTER);
	Ent (live).set (&qfields::health, 1.0f);
	Ent (live).set (&qfields::targetname, QS ("mgtt_cleanup_live"));
	int cleanup = bi::spawn ().ofs ();
	G->self = Ent (cleanup);
	float oldCoop = G->coop;
	G->coop = 1.0f;
	qc::trigger_cleanup_corpses (game::self ());
	qc::MG_cleanup_corpses_use (game::self ());
	G->coop = oldCoop;
	// VR_Test_Check(!find(world,targetname,"mgtt_cleanup_dead") && find(world,targetname,"mgtt_cleanup_live") == live && p.health > 0,"cooperative corpse cleanup remo
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, QS ("mgtt_cleanup_dead")).ofs ()) &&
	                          (bi::find (G->world, fld::targetname, QS ("mgtt_cleanup_live")).ofs () == live) &&
	                          (E (p)->health > 0.0f)),
	                   QS ("cooperative corpse cleanup removes dead monsters and preserves living monsters/players"));
	bi::remove (Ent (live));
	int explosion = bi::spawn ().ofs ();
	G->self = Ent (explosion);
	Ent (explosion).set (&qfields::spawnflags, 1.0f);
	Ent (explosion).set (&qfields::delay, 0.0500000007f);
	Ent (explosion).set (&qfields::target, QS ("mgtt_explosion_sink"));
	Ent (explosion).set (&qfields::targetname, QS ("mgtt_explosion"));
	qc::MG_T_NewSink (E (explosion)->target);
	qc::trigger_explosion (game::self ());
	G->activator = p;
	qc::MG_trigger_explosion_use ();
	// VR_Test_Check(explosion.takedamage == DAMAGE_NO && explosion.nextthink > time,"official explosion is an activated delayed point effect without Rogue brush behav
	qc::VR_Test_Check (float ((E (explosion)->takedamage == qk::DAMAGE_NO) && (E (explosion)->nextthink > G->time)),
	                   QS ("official explosion is an activated delayed point effect without Rogue brush behavior"));
	G->self = Ent (caller);
}

// vr_mg_trigger_test.qc:99
void MG_T_Start ()
{
	QCPP_FN (MG_T_Start);
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_Test_Begin (QS ("mgtriggertest"));
	if (QCPP_ENOT (p) || !qc::MG_WorldCampaign ())
	{
		bi::dprint (QS ("mgtriggertest: native campaign with a player required\n"));
		return;
	}
	qc::MG_T_Interactions (Ent (p));
	int manager = bi::spawn ().ofs ();
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	Ent (manager).set (&qfields::think, game::Fn (fnum::MG_T_Finish));
	Ent (manager).set (&qfields::nextthink, G->time + 0.449999988f);
	qc::MG_T_NewSink (QS ("mgtt_repeat_sink"));
	qc::MG_T_NewSink (QS ("mgtt_stopped_sink"));
	int r = bi::spawn ().ofs ();
	G->self = Ent (r);
	Ent (r).set (&qfields::targetname, QS ("mgtt_repeat"));
	Ent (r).set (&qfields::target, QS ("mgtt_repeat_sink"));
	Ent (r).set (&qfields::wait, 0.075000003f);
	Ent (r).set (&qfields::pausetime, 0.0250000004f);
	qc::trigger_repeater (game::self ());
	G->activator = Ent (p);
	qc::MG_repeater_use (game::self ());
	qc::VR_Test_Check (float ((E (r)->nextthink >= (G->time + 0.074000001f)) &&
	                          (E (r)->nextthink <= (G->time + 0.101000004f))),
	                   QS ("repeater schedules first interval with random jitter"));
	int stopped = bi::spawn ().ofs ();
	G->self = Ent (stopped);
	Ent (stopped).set (&qfields::target, QS ("mgtt_stopped_sink"));
	Ent (stopped).set (&qfields::spawnflags, 1.0f);
	qc::trigger_repeater (game::self ());
	qc::MG_repeater_use (game::self ());
	qc::VR_Test_Check (float (!E (stopped)->nextthink && (E (stopped)->think == game::Fn (fnum::SUB_Null))),
	                   QS ("start-on repeater toggles fully off"));
	qc::MG_T_NewSink (QS ("mgtt_delayed_sink"));
	qc::MG_T_NewSink (QS ("mgtt_other_sink"));
	int source = qc::MG_T_NewRelay (QS ("mgtt_delayed_sink")).ofs ();
	G->self = Ent (source);
	Ent (source).set (&qfields::targetname, QS ("mgtt_cancel"));
	Ent (source).set (&qfields::delay, 0.100000001f);
	G->activator = Ent (p);
	qc::SUB_UseTargets ();
	Ent (source).set (&qfields::delay, 0.200000003f);
	qc::SUB_UseTargets ();
	qc::VR_Test_Check (float (qc::MG_CountTargets (Ent (source)) == 1.0f),
	                   QS ("delayed source retains its independent target"));
	int killer = bi::spawn ().ofs ();
	G->self = Ent (killer);
	Ent (killer).set (&qfields::killtarget, QS ("mgtt_cancel"));
	qc::SUB_UseTargets ();
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, QS ("mgtt_cancel")).ofs ())),
	                   QS ("killtarget cancels source plus every pending use"));
	bi::remove (Ent (killer));
	source = qc::MG_T_NewRelay (QS ("mgtt_other_sink")).ofs ();
	G->self = Ent (source);
	Ent (source).set (&qfields::delay, 0.100000001f);
	qc::SUB_UseTargets ();
	int counter = bi::spawn ().ofs ();
	G->self = Ent (counter);
	Ent (counter).set (&qfields::count, 2.0f);
	Ent (counter).set (&qfields::delay, 0.119999997f);
	Ent (counter).set (&qfields::spawnflags, 1.0f);
	Ent (counter).set (&qfields::target, QS ("mgtt_timed_sink"));
	Ent (counter).set (&qfields::targetname, QS ("mgtt_timed"));
	qc::MG_T_NewSink (QS ("mgtt_timed_sink"));
	qc::trigger_counter_timed (game::self ());
	qc::MG_counter_timed_use ();
	qc::VR_Test_Check (float ((E (counter)->count == 1.0f) &&
	                          (qbi::fabs ((E (counter)->nextthink - G->time) - 0.119999997f) < 0.00100000005f)),
	                   QS ("timed counter schedules authored inactivity window"));
	int loop = bi::spawn ().ofs ();
	G->self = Ent (loop);
	Ent (loop).set (&qfields::count, 2.0f);
	Ent (loop).set (&qfields::spawnflags, 3.0f);
	Ent (loop).set (&qfields::target, QS ("mgtt_loop_sink"));
	int loopsink = qc::MG_T_NewSink (E (loop)->target).ofs ();
	qc::trigger_counter (game::self ());
	qc::MG_counter_use ();
	qc::MG_counter_use ();
	qc::VR_Test_Check (float ((E (loopsink)->cnt == 1.0f) && (E (loop)->count == 2.0f)),
	                   QS ("looping counter restores authored count on completion"));
	int change = bi::spawn ().ofs ();
	int changed = bi::spawn ().ofs ();
	Ent (changed).set (&qfields::targetname, QS ("mgtt_rewire"));
	Ent (changed).set (&qfields::target, QS ("old"));
	G->self = Ent (change);
	Ent (change).set (&qfields::target, QS ("mgtt_rewire"));
	Ent (change).set (&qfields::killtarget, QS ("new"));
	qc::trigger_changetarget (game::self ());
	qc::MG_changetarget_use (game::self ());
	qc::VR_Test_Check (float (QCPP_SEQ (E (changed)->target, QS ("new")) &&
	                          (bi::find (G->world, fld::targetname, QS ("mgtt_rewire")).ofs () == changed)),
	                   QS ("changetarget rewrites without removing endpoint"));
	int dead = bi::spawn ().ofs ();
	Ent (dead).set (&qfields::health, 0.0f);
	Ent (dead).set (&qfields::targetname, QS ("mgtt_fade_dead"));
	int alive = bi::spawn ().ofs ();
	Ent (alive).set (&qfields::health, 1.0f);
	Ent (alive).set (&qfields::targetname, QS ("mgtt_fade_alive"));
	int fade = bi::spawn ().ofs ();
	G->self = Ent (fade);
	Ent (fade).set (&qfields::target, E (dead)->targetname);
	Ent (fade).set (&qfields::delay, 0.100000001f);
	qc::trigger_fade (game::self ());
	qc::MG_spawn_fade_manager (game::self ());
	Ent (fade).set (&qfields::target, E (alive)->targetname);
	qc::MG_spawn_fade_manager (game::self ());
	// entity freeze = spawn(); entity frozenTarget = spawn(); frozenTarget.targetname = "mgtt_freeze"; frozenTarget.nextthink = time + 1; frozenTarget.think = SUB_Nul
	int freeze = bi::spawn ().ofs ();
	int frozenTarget = bi::spawn ().ofs ();
	Ent (frozenTarget).set (&qfields::targetname, QS ("mgtt_freeze"));
	Ent (frozenTarget).set (&qfields::nextthink, G->time + 1.0f);
	Ent (frozenTarget).set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->self = Ent (freeze);
	Ent (freeze).set (&qfields::target, E (frozenTarget)->targetname);
	qc::trigger_freeze (game::self ());
	qc::MG_SUB_FreezeTargets (game::self ());
	float t0 = E (frozenTarget)->MG_is_frozen;
	float t1 = (t0 != 0.0f) && (E (frozenTarget)->MG_storednextthink == (G->time + 1.0f));
	qc::VR_Test_Check (float (t0 && t1), QS ("freeze saves pending think time"));
	qc::MG_SUB_FreezeTargets (game::self ());
	qc::VR_Test_Check (float (!E (frozenTarget)->MG_is_frozen && (E (frozenTarget)->nextthink == (G->time + 1.0f))),
	                   QS ("freeze toggle restores authored pending time"));
	int quake = bi::spawn ().ofs ();
	G->self = Ent (quake);
	Ent (quake).set (&qfields::spawnflags, 1.0f);
	Ent (quake).set (&qfields::wait, 0.200000003f);
	qc::trigger_screenshake (game::self ());
	qc::MG_screenshake_use (game::self ());
	glm::vec3 punch = E (p)->punchangle;
	glm::vec3 view = E (p)->v_angle;
	glm::vec3 oldOrigin = E (p)->origin;
	qc::MG_T_Shake ();
	qc::VR_Test_Check (float (qveq (E (p)->punchangle, punch) && qveq (E (p)->v_angle, view) &&
	                          qveq (E (p)->origin, oldOrigin)),
	                   QS ("quake feedback never forces head angles or tracked position"));
	int light_sink = qc::MG_T_NewSink (QS ("mgtt_light_sink")).ofs ();
	int endpoint = bi::spawn ().ofs ();
	Ent (endpoint).set (&qfields::targetname, QS ("mgtt_light_end"));
	Ent (endpoint).set (&qfields::target, E (light_sink)->targetname);
	bi::setorigin (Ent (endpoint), E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
	int endpoint2 = bi::spawn ().ofs ();
	Ent (endpoint2).set (&qfields::targetname, E (endpoint)->targetname);
	Ent (endpoint2).set (&qfields::target, E (light_sink)->targetname);
	bi::setorigin (Ent (endpoint2), E (p)->origin + glm::vec3 (8.0f, 0.0f, 48.0f));
	int bolt = bi::spawn ().ofs ();
	G->self = Ent (bolt);
	Ent (bolt).set (&qfields::target, E (endpoint)->targetname);
	bi::setorigin (Ent (bolt), E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
	qc::trigger_lightning (game::self ());
	// two endpoints, each immediate plus delayed (4)
	qc::MG_play_lightning ();
	// once each (2)
	Ent (bolt).set (&qfields::spawnflags, 8.0f);
	qc::MG_play_lightning ();
	// no endpoint targets (0)
	Ent (bolt).set (&qfields::spawnflags, 4.0f);
	qc::MG_play_lightning ();
	// one random endpoint once (1)
	Ent (bolt).set (&qfields::spawnflags, 9.0f);
	qc::MG_play_lightning ();
	// backwards trace once each (2)
	Ent (bolt).set (&qfields::spawnflags, 10.0f);
	qc::MG_play_lightning ();
	// silent MG3 once each (2)
	Ent (bolt).set (&qfields::spawnflags, 24.0f);
	qc::MG_play_lightning ();
	qc::VR_Test_Check (float (E (light_sink)->cnt == 9.0f), QS ("lightning immediate endpoint pulses honor all flags"));
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}

// vr_mg_trigger_test.qc:157
void MG_T_MapFinish (Ent self)
{
	QCPP_FN (MG_T_MapFinish);
	float t1;
	int manager = self.ofs ();
	int counter = bi::find (G->world, fld::targetname, QS ("rune_puz_counter")).ofs ();
	qc::VR_Test_Check (float (QCPP_ENOT (counter)), QS ("authored rune puzzle counter completes exactly once"));
	float t0 = QCPP_ENOT (bi::find (G->world, fld::targetname, QS ("rune_puz_1")).ofs ());
	if (QI (t0))
	{
		t1 = QCPP_ENOT (bi::find (G->world, fld::targetname, QS ("rune_puz_2")).ofs ());
	}
	qc::VR_Test_Check (float (t0 && t1), QS ("authored completion removes buttons and pending flashes"));
	int door = bi::find (G->world, fld::targetname, QS ("rune_puz_unlock")).ofs ();
	while (frame.turn ())
	{
		if (door)
		{
			t0 = QCPP_SNE (E (door)->classname, QS ("door"));
		}
		t0 = QF (door) && t0;
		if (!QI (t0))
			break;
		door = bi::find (Ent (door), fld::targetname, QS ("rune_puz_unlock")).ofs ();
	}
	if (door)
	{
		t0 = E (door)->state == qk::STATE_TOP;
	}
	t0 = QF (door) && t0;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (door)->origin - E (door)->pos2) < 0.00999999978f;
	}
	qc::VR_Test_Check (float (t0 && t1), QS ("real engine movement reaches rune door authored 120-unit endpoint"));
	int monster = bi::find (G->world, fld::targetname, QS ("rune_puz_unlock")).ofs ();
	while (frame.turn ())
	{
		if (monster)
		{
			t0 = QCPP_SNE (E (monster)->classname, QS ("monster_shalrath"));
		}
		t0 = QF (monster) && t0;
		if (!QI (t0))
			break;
		monster = bi::find (Ent (monster), fld::targetname, QS ("rune_puz_unlock")).ofs ();
	}
	if (monster)
	{
		t0 = !E (monster)->MG_deferred;
	}
	qc::VR_Test_Check (float (QF (monster) && t0),
	                   QS ("authored puzzle completion activates deferred monster after 1.5 seconds"));
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, QS ("spookydoor_open_kill")).ofs ())),
	                   QS ("authored quake sequence removes blocking geometry after nine seconds"));
	int rep = bi::find (G->world, fld::targetname, QS ("spookydoor_lightning_repeater")).ofs ();
	qc::VR_Test_Check (float (QCPP_ENOT (rep)), QS ("authored quake sequence stops lightning repeater"));
	qc::VR_Test_VerdictPart (QS ("mge5m2"));
	bi::remove (Ent (manager));
}

// vr_mg_trigger_test.qc:174
void MG_T_MapSecond ()
{
	QCPP_FN (MG_T_MapSecond);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	int manager = G->self.ofs ();
	int counter = bi::find (G->world, fld::targetname, QS ("rune_puz_counter")).ofs ();
	if (counter)
	{
		t0 = E (counter)->count == E (counter)->cnt;
	}
	qc::VR_Test_Check (float (QF (counter) && t0), QS ("authored rune puzzle resets after missed two-second window"));
	int b = bi::find (G->world, fld::targetname, QS ("rune_puz_1")).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, QS ("func_button"));
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, QS ("rune_puz_1")).ofs ();
	}
	G->self = Ent (b);
	G->other = E (manager)->MG_T_actor;
	qc::button_handtouch ();
	b = bi::find (G->world, fld::targetname, QS ("rune_puz_2")).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, QS ("func_button"));
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, QS ("rune_puz_2")).ofs ();
	}
	G->self = Ent (b);
	G->other = E (manager)->MG_T_actor;
	qc::button_handtouch ();
	G->self = Ent (manager);
	Ent (manager).set (&qfields::think, game::Fn (fnum::MG_T_MapFinish));
	Ent (manager).set (&qfields::nextthink, G->MG_T_started + 10.1999998f);
}

// vr_mg_trigger_test.qc:186
void MG_T_MapStart ()
{
	QCPP_FN (MG_T_MapStart);
	if (QI (QCPP_SNE (G->mapname, QS ("mge5m2"))))
	{
		bi::dprint (QS ("mgtriggertest: authored test needs mge5m2\n"));
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_Test_Begin (QS ("mgtriggertest"));
	G->MG_T_started = G->time;
	int manager = bi::spawn ().ofs ();
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	Ent (manager).set (&qfields::think, game::Fn (fnum::MG_T_MapSecond));
	Ent (manager).set (&qfields::nextthink, G->time + 3.20000005f);
	int teleport = bi::find (G->world, fld::targetname, QS ("voidtele")).ofs ();
	qc::MG_T_Fire (QS ("pickup_rune"), Ent (p));
	qc::VR_Test_Check (float (QCPP_SEQ (E (teleport)->target, QS ("voidsave_2"))),
	                   QS ("authored rune pickup rewires safety teleport"));
	qc::MG_T_Fire (QS ("trigger_1"), Ent (p));
	float t0 = E (teleport)->target.bits ();
	qc::VR_Test_Check (float (QCPP_SEQ (QI (t0), QS ("voidsave_3"))), QS ("authored progression advances safety teleport"));
	int d = bi::find (G->world, fld::targetname, QS ("spookydoor_open")).ofs ();
	if (d)
	{
		t0 = qbi::fabs (qbi::vlen (E (d)->pos2 - E (d)->pos1) + -60.0f) < 0.00999999978f;
	}
	qc::VR_Test_Check (float (QF (d) && t0), QS ("authored movedir is exact door delta, independent of brush size"));
	int b = bi::find (G->world, fld::targetname, QS ("rune_puz_1")).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, QS ("func_button"));
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, QS ("rune_puz_1")).ofs ();
	}
	G->self = Ent (b);
	G->other = Ent (p);
	qc::button_handtouch ();
	qc::MG_T_Fire (QS ("spookydoor"), Ent (p));
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}

// vr_mg_trigger_test.qc:203
void MG_T_LightningDamage ()
{
	QCPP_FN (MG_T_LightningDamage);
	int caller = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_Test_Begin (QS ("mgtriggertest"));
	glm::vec3 startpos = E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	glm::vec3 raydir = glm::vec3 (1.0f, 0.0f, 0.0f);
	bi::traceline (startpos, startpos + (raydir * 128.0f), 1.0f, Ent (p));
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3 (0.0f, 1.0f, 0.0f);
		bi::traceline (startpos, startpos + (raydir * 128.0f), 1.0f, Ent (p));
	}
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3 (-1.0f, 0.0f, 0.0f);
		bi::traceline (startpos, startpos + (raydir * 128.0f), 1.0f, Ent (p));
	}
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3 (0.0f, -1.0f, 0.0f);
		bi::traceline (startpos, startpos + (raydir * 128.0f), 1.0f, Ent (p));
	}
	if (G->trace_fraction != 1.0f)
	{
		bi::dprint (QS ("mgtriggertest: damage test needs a clear 128-unit corridor\n"));
		return;
	}
	int dummy = bi::spawn ().ofs ();
	Ent (dummy).set (&qfields::classname, QS ("mgtt_damage_dummy"));
	Ent (dummy).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (dummy).set (&qfields::health, 100.0f);
	Ent (dummy).set (&qfields::takedamage, qk::DAMAGE_YES);
	Ent (dummy).set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	bi::setsize (Ent (dummy), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
	bi::setorigin (Ent (dummy), startpos + (raydir * 64.0f));
	int endpoint = bi::spawn ().ofs ();
	Ent (endpoint).set (&qfields::targetname, QS ("mgtt_damage_end"));
	bi::setorigin (Ent (endpoint), startpos + (raydir * 128.0f));
	int bolt = bi::spawn ().ofs ();
	G->self = Ent (bolt);
	Ent (bolt).set (&qfields::target, E (endpoint)->targetname);
	bi::setorigin (Ent (bolt), startpos);
	qc::trigger_lightning (game::self ());
	Ent (bolt).set (&qfields::dmg, 10.0f);
	G->activator = Ent (p);
	qc::MG_play_lightning ();
	qc::VR_Test_Check (float (E (dummy)->health == 90.0f),
	                   QS ("lightning applies authored damage through native positional hit code"));
	Ent (bolt).set (&qfields::spawnflags, 2.0f);
	qc::MG_play_lightning ();
	qc::VR_Test_Check (float (E (dummy)->health == 80.0f),
	                   QS ("backwards lightning trace applies the same authored damage"));
	Ent (dummy).set (&qfields::wetsuit_finished, G->time + 1.0f);
	qc::MG_play_lightning ();
	qc::VR_Test_Check (float (E (dummy)->health == 80.0f), QS ("lightning respects native wetsuit protection"));
	bi::remove (Ent (dummy));
	bi::remove (Ent (endpoint));
	bi::remove (Ent (bolt));
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	qc::VR_Test_VerdictPart (QS ("damage"));
}

// vr_mg_trigger_test.qc:229
void MG_T_RetargetGate ()
{
	QCPP_FN (MG_T_RetargetGate);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	int caller = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int gate = bi::find (G->world, fld::classname, QS ("trigger_teleport")).ofs ();
	while (frame.turn ())
	{
		if (gate)
		{
			t0 = !bi::portal_handles (Ent (gate), Ent (p));
		}
		t0 = QF (gate) && t0;
		if (!QI (t0))
			break;
		gate = bi::find (Ent (gate), fld::classname, QS ("trigger_teleport")).ofs ();
	}
	if (!gate)
	{
		bi::dprint (QS ("mgtriggertest: retarget test needs a native visible teleporter\n"));
		return;
	}
	int olddest = bi::find (G->world, fld::targetname, E (gate)->target).ofs ();
	int dest = bi::spawn ().ofs ();
	G->self = Ent (dest);
	Ent (dest).set (&qfields::targetname, QS ("mgtt_gate_destination"));
	Ent (dest).set (&qfields::origin, E (olddest)->origin + glm::vec3 (128.0f, 64.0f, -27.0f));
	Ent (dest).set (&qfields::angles, E (olddest)->mangle);
	qc::info_teleport_destination (game::self ());
	Ent (gate).set (&qfields::targetname, QS ("mgtt_cached_gate"));
	Ent (gate).set (&qfields::spawnflags, (float)((int)E (gate)->spawnflags | (int)4.0f));
	int change = bi::spawn ().ofs ();
	G->self = Ent (change);
	Ent (change).set (&qfields::target, E (gate)->targetname);
	Ent (change).set (&qfields::killtarget, E (dest)->targetname);
	qc::trigger_changetarget (game::self ());
	qc::MG_changetarget_use (game::self ());
	float carries = bi::portal_handles (Ent (gate), Ent (p));
	bi::dprint (bi::sprintf (QS ("mgtriggertest: retarget cached gate carries %g expected destination (%.0f %.0f %.0f)\n"),
	                         carries,
	                         E (dest)->origin.x,
	                         E (dest)->origin.y,
	                         E (dest)->origin.z));
	bi::remove (Ent (change));
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	bi::localcmd (QS ("vr_portals_info\n"));
}

// vr_mg_trigger_test.qc:247
void MG_TriggerTestFrame ()
{
	QCPP_FN (MG_TriggerTestFrame);
	float request = qbi::cvar_hget (G->cvarh_vr_mg_trigger_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_mg_trigger_test"), QS ("0"));
	if (!QI (qc::MG_WorldCampaign ()))
	{
		bi::dprint (QS ("mgtriggertest: select a native campaign first\n"));
		return;
	}
	if (request == 2.0f)
	{
		qc::MG_T_MapStart ();
		return;
	}
	if (request == 3.0f)
	{
		qc::MG_T_LightningDamage ();
		return;
	}
	if (request == 4.0f)
	{
		qc::MG_T_RetargetGate ();
		return;
	}
	qc::MG_T_Start ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
