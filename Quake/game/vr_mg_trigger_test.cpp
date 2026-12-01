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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm actual_timed_counter_timeout_restores {61396}; // "actual timed-counter timeout restores original count"
constexpr game::StrImm all_canceled_delayed_activations_stay {61386}; // "all canceled delayed activations stay canceled"
constexpr game::StrImm always_required_button_needs_another_key {
    61409}; // "always-required button needs another key for another phys..."
constexpr game::StrImm authored_completion_removes_buttons_and {61449}; // "authored completion removes buttons and pending flashes"
constexpr game::StrImm authored_movedir_is_exact_door_delta {61470}; // "authored movedir is exact door delta, independent of brus..."
constexpr game::StrImm authored_progression_advances_safety {61468}; // "authored progression advances safety teleport"
constexpr game::StrImm authored_puzzle_completion_activates {61452}; // "authored puzzle completion activates deferred monster aft..."
constexpr game::StrImm authored_quake_sequence_removes_blocking {
    61454}; // "authored quake sequence removes blocking geometry after n..."
constexpr game::StrImm authored_quake_sequence_stops_lightning {61456}; // "authored quake sequence stops lightning repeater"
constexpr game::StrImm authored_rune_pickup_rewires_safety {61465}; // "authored rune pickup rewires safety teleport"
constexpr game::StrImm authored_rune_puzzle_counter_completes {61446}; // "authored rune puzzle counter completes exactly once"
constexpr game::StrImm authored_rune_puzzle_resets_after_missed {
    61458}; // "authored rune puzzle resets after missed two-second window"
constexpr game::StrImm authored_silver_key_button_bit16_selects {61400}; // "authored silver key button bit16 selects silver key"
constexpr game::StrImm backwards_lightning_trace_applies_the {61476}; // "backwards lightning trace applies the same authored damage"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm changetarget_rewrites_without_removing {61432}; // "changetarget rewrites without removing endpoint"
constexpr game::StrImm cooperative_corpse_cleanup_removes_dead {
    61414}; // "cooperative corpse cleanup removes dead monsters and pres..."
constexpr game::StrImm damage {61478}; // "damage"
constexpr game::StrImm delayed_source_retains_its_independent {61424}; // "delayed source retains its independent target"
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm fade_preserves_living_target {61392}; // "fade preserves living target"
constexpr game::StrImm fade_removes_the_dead_target {61390}; // "fade removes the dead target"
constexpr game::StrImm freeze_saves_pending_think_time {61434}; // "freeze saves pending think time"
constexpr game::StrImm freeze_toggle_restores_authored_pending {61435}; // "freeze toggle restores authored pending time"
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm gold_key_plus_always_required_flag {61408}; // "gold key plus always-required flag keeps button locked af..."
constexpr game::StrImm hand_cannot_bypass_authored_key_button {61401}; // "hand cannot bypass authored key button"
constexpr game::StrImm held_prop_weapon_activation_cannot {61402}; // "held prop/weapon activation cannot bypass key button"
constexpr game::StrImm killtarget_cancels_source_plus_every {61425}; // "killtarget cancels source plus every pending use"
constexpr game::StrImm lightning_applies_authored_damage {61475}; // "lightning applies authored damage through native position..."
constexpr game::StrImm lightning_flags_and_delayed_double {61394}; // "lightning flags and delayed double pulses preserve activator"
constexpr game::StrImm lightning_immediate_endpoint_pulses {61444}; // "lightning immediate endpoint pulses honor all flags"
constexpr game::StrImm lightning_respects_native_wetsuit {61477}; // "lightning respects native wetsuit protection"
constexpr game::StrImm looping_counter_restores_authored_count {61428}; // "looping counter restores authored count on completion"
constexpr game::StrImm mge5m2 {61457}; // "mge5m2"
constexpr game::StrImm mgtriggertest {61417}; // "mgtriggertest"
constexpr game::StrImm mgtriggertest_authored_test_needs_mge5m2 {61460}; // "mgtriggertest: authored test needs mge5m2\n"
constexpr game::StrImm mgtriggertest_damage_test_needs_a_clear {
    61472}; // "mgtriggertest: damage test needs a clear 128-unit corridor\n"
constexpr game::StrImm mgtriggertest_native_campaign_with_a {61418}; // "mgtriggertest: native campaign with a player required\n"
constexpr game::StrImm mgtriggertest_retarget_cached_gate {61485}; // "mgtriggertest: retarget cached gate carries %g expected d..."
constexpr game::StrImm mgtriggertest_retarget_test_needs_a {61479}; // "mgtriggertest: retarget test needs a native visible telep..."
constexpr game::StrImm mgtriggertest_select_a_native_campaign {61487}; // "mgtriggertest: select a native campaign first\n"
constexpr game::StrImm mgtt_cached_gate {61484}; // "mgtt_cached_gate"
constexpr game::StrImm mgtt_cancel {61423}; // "mgtt_cancel"
constexpr game::StrImm mgtt_cleanup_dead {61412}; // "mgtt_cleanup_dead"
constexpr game::StrImm mgtt_cleanup_live {61413}; // "mgtt_cleanup_live"
constexpr game::StrImm mgtt_damage_dummy {61473}; // "mgtt_damage_dummy"
constexpr game::StrImm mgtt_damage_end {61474}; // "mgtt_damage_end"
constexpr game::StrImm mgtt_delayed_sink {61385}; // "mgtt_delayed_sink"
constexpr game::StrImm mgtt_explosion {61415}; // "mgtt_explosion"
constexpr game::StrImm mgtt_explosion_sink {61376}; // "mgtt_explosion_sink"
constexpr game::StrImm mgtt_fade_alive {61391}; // "mgtt_fade_alive"
constexpr game::StrImm mgtt_fade_dead {61389}; // "mgtt_fade_dead"
constexpr game::StrImm mgtt_freeze {61433}; // "mgtt_freeze"
constexpr game::StrImm mgtt_gate_destination {61480}; // "mgtt_gate_destination"
constexpr game::StrImm mgtt_light_end {61437}; // "mgtt_light_end"
constexpr game::StrImm mgtt_light_sink {61393}; // "mgtt_light_sink"
constexpr game::StrImm mgtt_loop_sink {61427}; // "mgtt_loop_sink"
constexpr game::StrImm mgtt_other_sink {61387}; // "mgtt_other_sink"
constexpr game::StrImm mgtt_repeat {61399}; // "mgtt_repeat"
constexpr game::StrImm mgtt_repeat_sink {61378}; // "mgtt_repeat_sink"
constexpr game::StrImm mgtt_rewire {61429}; // "mgtt_rewire"
constexpr game::StrImm mgtt_stopped_sink {61383}; // "mgtt_stopped_sink"
constexpr game::StrImm mgtt_timed {61395}; // "mgtt_timed"
constexpr game::StrImm mgtt_timed_sink {61397}; // "mgtt_timed_sink"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm new_ {61431}; // "new"
constexpr game::StrImm no_damage_delayed_explosion_fires_target {
    61377}; // "no-damage delayed explosion fires target once with activa..."
constexpr game::StrImm official_door_speed2_controls_closing {61410}; // "official door speed2 controls closing velocity"
constexpr game::StrImm official_door_without_speed2_ignores {61411}; // "official door without speed2 ignores Honey cnt multiplier"
constexpr game::StrImm official_explosion_is_an_activated {61416}; // "official explosion is an activated delayed point effect w..."
constexpr game::StrImm old {61430}; // "old"
constexpr game::StrImm physical_key_press_consumes_the_player {
    61407}; // "physical key press consumes the player's key and permanen..."
constexpr game::StrImm pickup_rune {61463}; // "pickup_rune"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm quake_feedback_never_forces_head_angles {
    61436}; // "quake feedback never forces head angles or tracked position"
constexpr game::StrImm real_engine_movement_reaches_rune_door {
    61451}; // "real engine movement reaches rune door authored 120-unit ..."
constexpr game::StrImm repeater_fires_at_authored_cadence {61379}; // "repeater fires at authored cadence"
constexpr game::StrImm repeater_interval_retains_wait_plus {61381}; // "repeater interval retains wait plus jitter"
constexpr game::StrImm repeater_retains_physical_player {61382}; // "repeater retains physical player activator"
constexpr game::StrImm repeater_schedules_first_interval_with {61421}; // "repeater schedules first interval with random jitter"
constexpr game::StrImm rune_puz_1 {61447}; // "rune_puz_1"
constexpr game::StrImm rune_puz_2 {61448}; // "rune_puz_2"
constexpr game::StrImm rune_puz_counter {61445}; // "rune_puz_counter"
constexpr game::StrImm rune_puz_unlock {61450}; // "rune_puz_unlock"
constexpr game::StrImm spookydoor {61471}; // "spookydoor"
constexpr game::StrImm spookydoor_lightning_repeater {61455}; // "spookydoor_lightning_repeater"
constexpr game::StrImm spookydoor_open {61469}; // "spookydoor_open"
constexpr game::StrImm spookydoor_open_kill {61453}; // "spookydoor_open_kill"
constexpr game::StrImm start_on_repeater_toggles_fully_off {61422}; // "start-on repeater toggles fully off"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm thrown_weapon_cannot_bypass_key_button {61406}; // "thrown weapon cannot bypass key button"
constexpr game::StrImm timed_completion_fires_immediately_once {61398}; // "timed completion fires immediately once after reset"
constexpr game::StrImm timed_counter_schedules_authored {61426}; // "timed counter schedules authored inactivity window"
constexpr game::StrImm toggled_off_repeater_never_fires {61384}; // "toggled-off repeater never fires"
constexpr game::StrImm trigger_1 {61466}; // "trigger_1"
constexpr game::StrImm trigger_teleport {53551}; // "trigger_teleport"
constexpr game::StrImm unrelated_delayed_target_fires_once_with {61388}; // "unrelated delayed target fires once with actor"
constexpr game::StrImm voidsave_2 {61464}; // "voidsave_2"
constexpr game::StrImm voidsave_3 {61467}; // "voidsave_3"
constexpr game::StrImm voidtele {61462}; // "voidtele"
constexpr game::StrImm vr_button_throw {51687}; // "vr_button_throw"
constexpr game::StrImm vr_mg_trigger_test {52683}; // "vr_mg_trigger_test"
constexpr game::StrImm vr_portals_info_nl {61486}; // "vr_portals_info\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_trigger_test.qc:8
void MG_T_Sink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Sink);
	// self.cnt++;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(activator.classname != "player") self.MG_T_bad++;
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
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
Ent MG_T_NewSink (Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_NewSink);
	int e;
	// entity e = spawn(); e.targetname = name; e.use = MG_T_Sink; return e;
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::targetname, name);
	Ent (e).set (&qfields::use, G->MG_T_Sink);
	return Ent (e);
}

// vr_mg_trigger_test.qc:18
Ent MG_T_NewRelay (Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_NewRelay);
	int e;
	// entity e = spawn(); e.target = name; e.use = SUB_UseTargets; return e;
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::target, name);
	Ent (e).set (&qfields::use, G->SUB_UseTargets);
	return Ent (e);
}

// vr_mg_trigger_test.qc:21
void MG_T_Fire (Str name, Ent actor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Fire);
	int oldself, r;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity r = MG_T_NewRelay(name); self = r; activator = actor; SUB_UseTargets(); remove(r); self = oldself;
	r = qc::MG_T_NewRelay (name).ofs ();
	G->self = Ent (r);
	G->activator = actor;
	qc::SUB_UseTargets ();
	bi::remove (Ent (r));
	G->self = Ent (oldself);
	// };
}

// vr_mg_trigger_test.qc:25
void MG_T_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Finish);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	int manager, e, timed;
	// entity manager = self;
	manager = G->self.ofs ();
	// entity e = find(world,targetname,"mgtt_explosion_sink");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_explosion_sink).ofs ();
	// VR_Test_Check(e.cnt == 1 && !e.MG_T_bad,"no-damage delayed explosion fires target once with activating player");
	t0 = E (e)->cnt == 1.0f;
	if (QI (t0))
	{
		t1 = !E (e)->MG_T_bad;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::no_damage_delayed_explosion_fires_target);
	// e = find(world, targetname, "mgtt_repeat_sink");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_repeat_sink).ofs ();
	// VR_Test_Check(e.cnt >= 3 && e.cnt <= 6, "repeater fires at authored cadence");
	t0 = E (e)->cnt >= 3.0f;
	if (QI (t0))
	{
		t1 = E (e)->cnt <= 6.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::repeater_fires_at_authored_cadence);
	// VR_Test_Check(e.MG_T_interval >= 0.074 && e.MG_T_interval <= 0.12, "repeater interval retains wait plus jitter");
	t0 = E (e)->MG_T_interval >= 0.074000001f;
	if (QI (t0))
	{
		t1 = E (e)->MG_T_interval <= 0.119999997f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::repeater_interval_retains_wait_plus);
	// VR_Test_Check(!e.MG_T_bad, "repeater retains physical player activator");
	qc::VR_Test_Check (float (!E (e)->MG_T_bad), qstr::repeater_retains_physical_player);
	// e = find(world, targetname, "mgtt_stopped_sink");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_stopped_sink).ofs ();
	// VR_Test_Check(e.cnt == 0, "toggled-off repeater never fires");
	qc::VR_Test_Check (float (E (e)->cnt == 0.0f), qstr::toggled_off_repeater_never_fires);
	// e = find(world, targetname, "mgtt_delayed_sink");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_delayed_sink).ofs ();
	// VR_Test_Check(e.cnt == 0, "all canceled delayed activations stay canceled");
	qc::VR_Test_Check (float (E (e)->cnt == 0.0f), qstr::all_canceled_delayed_activations_stay);
	// e = find(world, targetname, "mgtt_other_sink");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_other_sink).ofs ();
	// VR_Test_Check(e.cnt == 1 && !e.MG_T_bad, "unrelated delayed target fires once with actor");
	t0 = E (e)->cnt == 1.0f;
	if (QI (t0))
	{
		t1 = !E (e)->MG_T_bad;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::unrelated_delayed_target_fires_once_with);
	// VR_Test_Check(!find(world, targetname, "mgtt_fade_dead"), "fade removes the dead target");
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::mgtt_fade_dead).ofs ())),
	                   qstr::fade_removes_the_dead_target);
	// e = find(world, targetname, "mgtt_fade_alive");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_fade_alive).ofs ();
	// VR_Test_Check(e && e.health == 1 && e.alpha == 1, "fade preserves living target");
	if (e)
	{
		t0 = E (e)->health == 1.0f;
	}
	t0 = QF (e) && t0;
	if (QI (t0))
	{
		t1 = E (e)->alpha == 1.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::fade_preserves_living_target);
	// e = find(world, targetname, "mgtt_light_sink");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_light_sink).ofs ();
	// VR_Test_Check(e.cnt == 11 && !e.MG_T_bad, "lightning flags and delayed double pulses preserve activator");
	t0 = E (e)->cnt == 11.0f;
	if (QI (t0))
	{
		t1 = !E (e)->MG_T_bad;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::lightning_flags_and_delayed_double);
	// entity timed = find(world, targetname, "mgtt_timed");
	timed = bi::find (G->world, fld::targetname, qstr::mgtt_timed).ofs ();
	// VR_Test_Check(timed.count == 2, "actual timed-counter timeout restores original count");
	qc::VR_Test_Check (float (E (timed)->count == 2.0f), qstr::actual_timed_counter_timeout_restores);
	// self = timed; activator = manager.MG_T_actor;
	G->self = Ent (timed);
	G->activator = E (manager)->MG_T_actor;
	// MG_counter_timed_use(); MG_counter_timed_use();
	qc::MG_counter_timed_use ();
	qc::MG_counter_timed_use ();
	// e = find(world, targetname, "mgtt_timed_sink");
	e = bi::find (G->world, fld::targetname, qstr::mgtt_timed_sink).ofs ();
	// VR_Test_Check(e.cnt == 1 && !e.MG_T_bad, "timed completion fires immediately once after reset");
	t0 = E (e)->cnt == 1.0f;
	if (QI (t0))
	{
		t1 = !E (e)->MG_T_bad;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::timed_completion_fires_immediately_once);
	// e = find(world, targetname, "mgtt_repeat"); self = e; MG_repeater_use();
	e = bi::find (G->world, fld::targetname, qstr::mgtt_repeat).ofs ();
	G->self = Ent (e);
	qc::MG_repeater_use (game::self ());
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (G->self);
	// remove(manager);
	bi::remove (Ent (manager));
	// };
}

// vr_mg_trigger_test.qc:56
void MG_T_Interactions (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Interactions);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float oldItems, oldThrow, oldCoop;
	int caller, button, thrown, door, corpse, live, cleanup, explosion, t0;
	// entity caller = self;
	caller = G->self.ofs ();
	// float oldItems = p.items;
	oldItems = E (p)->items;
	// entity button = spawn(); self = button;
	button = bi::spawn ().ofs ();
	G->self = Ent (button);
	// button.classname = "func_button"; button.state = STATE_BOTTOM; button.spawnflags = 16; button.speed = 100;
	Ent (button).set (&qfields::classname, qstr::func_button);
	Ent (button).set (&qfields::state, G->TRUE_);
	Ent (button).set (&qfields::spawnflags, 16.0f);
	Ent (button).set (&qfields::speed, 100.0f);
	// button.pos1 = button.origin = '0 0 4000'; button.pos2 = button.pos1 + '0 0 1';
	Ent (button).set (&qfields::origin, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos2, E (button)->pos1 + glm::vec3 (0.0f, 0.0f, 1.0f));
	// button.noise = "buttons/switch02.wav"; precache_sound(button.noise);
	Ent (button).set (&qfields::noise, qstr::buttons_switch02_wav);
	bi::precache_sound (E (button)->noise);
	// MG_ButtonInit();
	qc::MG_ButtonInit (game::self ());
	// VR_Test_Check(button.items == IT_KEY1, "authored silver key button bit16 selects silver key");
	qc::VR_Test_Check (float (E (button)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_),
	                   qstr::authored_silver_key_button_bit16_selects);
	// p.items = 0; other = p; button_handtouch();
	p.set (&qfields::items, 0.0f);
	G->other = p;
	qc::button_handtouch ();
	// VR_Test_Check(button.state == STATE_BOTTOM, "hand cannot bypass authored key button");
	qc::VR_Test_Check (float (E (button)->state == G->TRUE_), qstr::hand_cannot_bypass_authored_key_button);
	// VR_Button_PressBy(p,cVR_MainHand,button);
	qc::VR_Button_PressBy (p, G->TRUE_, Ent (button));
	// VR_Test_Check(button.state == STATE_BOTTOM, "held prop/weapon activation cannot bypass key button");
	qc::VR_Test_Check (float (E (button)->state == G->TRUE_), qstr::held_prop_weapon_activation_cannot);
	// entity thrown = spawn(); thrown.classname = "thrown_weapon"; thrown.movetype = MOVETYPE_TOSS;
	thrown = bi::spawn ().ofs ();
	Ent (thrown).set (&qfields::classname, qstr::thrown_weapon);
	Ent (thrown).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// thrown.carry_letgo = p; thrown.velocity = '1000 0 0';
	Ent (thrown).set (&qfields::carry_letgo, p);
	Ent (thrown).set (&qfields::velocity, glm::vec3 (1000.0f, 0.0f, 0.0f));
	// float oldThrow = cvar_hget(cvarh_vr_button_throw); cvar_set("vr_button_throw","1");
	oldThrow = qbi::cvar_hget (G->cvarh_vr_button_throw);
	bi::cvar_set (qstr::vr_button_throw, qstr::n1);
	// other = thrown; button_touch_any();
	G->other = Ent (thrown);
	qc::button_touch_any ();
	// VR_Test_Check(button.state == STATE_BOTTOM, "thrown weapon cannot bypass key button");
	qc::VR_Test_Check (float (E (button)->state == G->TRUE_), qstr::thrown_weapon_cannot_bypass_key_button);
	// p.items = IT_KEY1; other = p; button_handtouch();
	p.set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	G->other = p;
	qc::button_handtouch ();
	// VR_Test_Check(button.state == STATE_UP && !button.items && !(p.items & IT_KEY1), "physical key press consumes the player's key and permanently unlocks ordinary
	t0 = QI (E (button)->state == G->VR_ATT_DAGGER_);
	if (t0)
	{
		t1 = !E (button)->items;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !(float)((int)E (p)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::physical_key_press_consumes_the_player);
	// button.state = STATE_BOTTOM; button.nextthink = -1;
	Ent (button).set (&qfields::state, G->TRUE_);
	Ent (button).set (&qfields::nextthink, -1.0f);
	// button.spawnflags = 40; MG_ButtonInit(); p.items = IT_KEY2; other = p; button_handtouch();
	Ent (button).set (&qfields::spawnflags, 40.0f);
	qc::MG_ButtonInit (game::self ());
	p.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
	G->other = p;
	qc::button_handtouch ();
	// VR_Test_Check(button.items == IT_KEY2 && !(p.items & IT_KEY2), "gold key plus always-required flag keeps button locked after spending key");
	t0 = QI (E (button)->items == G->QVR_VRBITS0_MAINHAND_BUSY_);
	if (t0)
	{
		t1 = !(float)((int)E (p)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_);
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::gold_key_plus_always_required_flag);
	// button.state = STATE_BOTTOM; button.nextthink = -1; button_handtouch();
	Ent (button).set (&qfields::state, G->TRUE_);
	Ent (button).set (&qfields::nextthink, -1.0f);
	qc::button_handtouch ();
	// VR_Test_Check(button.state == STATE_BOTTOM, "always-required button needs another key for another physical press");
	qc::VR_Test_Check (float (E (button)->state == G->TRUE_), qstr::always_required_button_needs_another_key);
	// cvar_set("vr_button_throw",ftos(oldThrow)); p.items = oldItems;
	bi::cvar_set (qstr::vr_button_throw, Str (QI (bi::ftos (oldThrow).bits ())));
	p.set (&qfields::items, oldItems);
	// remove(button); remove(thrown);
	bi::remove (Ent (button));
	bi::remove (Ent (thrown));
	// entity door = spawn(); self = door; door.noise2 = "misc/null.wav"; precache_sound(door.noise2);
	door = bi::spawn ().ofs ();
	G->self = Ent (door);
	Ent (door).set (&qfields::noise2, qstr::misc_null_wav);
	bi::precache_sound (E (door)->noise2);
	// door.origin = '0 0 4000'; door.pos1 = door.origin + '100 0 0'; door.speed = 50; door.speed2 = 100; door.cnt = 5;
	Ent (door).set (&qfields::origin, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (door).set (&qfields::pos1, E (door)->origin + glm::vec3 (100.0f, 0.0f, 0.0f));
	Ent (door).set (&qfields::speed, 50.0f);
	Ent (door).set (&qfields::speed2, 100.0f);
	Ent (door).set (&qfields::cnt, 5.0f);
	// door_go_down(); VR_Test_Check(fabs(vlen(door.velocity)-100)<0.001,"official door speed2 controls closing velocity");
	qc::door_go_down (game::self ());
	qc::VR_Test_Check (float (qbi::fabs (qbi::vlen (E (door)->velocity) + -100.0f) < 0.00100000005f),
	                   qstr::official_door_speed2_controls_closing);
	// door.speed2 = 0; door_go_down(); VR_Test_Check(fabs(vlen(door.velocity)-50)<0.001,"official door without speed2 ignores Honey cnt multiplier");
	Ent (door).set (&qfields::speed2, 0.0f);
	qc::door_go_down (game::self ());
	qc::VR_Test_Check (float (qbi::fabs (qbi::vlen (E (door)->velocity) + -50.0f) < 0.00100000005f),
	                   qstr::official_door_without_speed2_ignores);
	// remove(door);
	bi::remove (Ent (door));
	// entity corpse = spawn(); corpse.flags = FL_MONSTER; corpse.health = 0; corpse.targetname = "mgtt_cleanup_dead";
	corpse = bi::spawn ().ofs ();
	Ent (corpse).set (&qfields::flags, G->FL_MONSTER_);
	Ent (corpse).set (&qfields::health, 0.0f);
	Ent (corpse).set (&qfields::targetname, qstr::mgtt_cleanup_dead);
	// entity live = spawn(); live.flags = FL_MONSTER; live.health = 1; live.targetname = "mgtt_cleanup_live";
	live = bi::spawn ().ofs ();
	Ent (live).set (&qfields::flags, G->FL_MONSTER_);
	Ent (live).set (&qfields::health, 1.0f);
	Ent (live).set (&qfields::targetname, qstr::mgtt_cleanup_live);
	// entity cleanup = spawn(); self = cleanup; float oldCoop = coop; coop = 1; trigger_cleanup_corpses(); MG_cleanup_corpses_use(); coop = oldCoop;
	cleanup = bi::spawn ().ofs ();
	G->self = Ent (cleanup);
	oldCoop = G->coop;
	G->coop = 1.0f;
	qc::trigger_cleanup_corpses (game::self ());
	qc::MG_cleanup_corpses_use (game::self ());
	G->coop = oldCoop;
	// VR_Test_Check(!find(world,targetname,"mgtt_cleanup_dead") && find(world,targetname,"mgtt_cleanup_live") == live && p.health > 0,"cooperative corpse cleanup remo
	t0 = QI (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::mgtt_cleanup_dead).ofs ()));
	if (t0)
	{
		t1 = bi::find (G->world, fld::targetname, qstr::mgtt_cleanup_live).ofs () == live;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (p)->health > 0.0f;
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::cooperative_corpse_cleanup_removes_dead);
	// remove(live);
	bi::remove (Ent (live));
	// entity explosion = spawn(); self = explosion; explosion.spawnflags = 1; explosion.delay = 0.05;
	explosion = bi::spawn ().ofs ();
	G->self = Ent (explosion);
	Ent (explosion).set (&qfields::spawnflags, 1.0f);
	Ent (explosion).set (&qfields::delay, 0.0500000007f);
	// explosion.target = "mgtt_explosion_sink"; explosion.targetname = "mgtt_explosion";
	Ent (explosion).set (&qfields::target, qstr::mgtt_explosion_sink);
	Ent (explosion).set (&qfields::targetname, qstr::mgtt_explosion);
	// MG_T_NewSink(explosion.target); trigger_explosion(); activator = p; MG_trigger_explosion_use();
	qc::MG_T_NewSink (E (explosion)->target);
	qc::trigger_explosion (game::self ());
	G->activator = p;
	qc::MG_trigger_explosion_use ();
	// VR_Test_Check(explosion.takedamage == DAMAGE_NO && explosion.nextthink > time,"official explosion is an activated delayed point effect without Rogue brush behav
	t0 = QI (E (explosion)->takedamage == G->cVR_OffHand);
	if (t0)
	{
		t1 = E (explosion)->nextthink > G->time;
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::official_explosion_is_an_activated);
	// self = caller;
	G->self = Ent (caller);
	// };
}

// vr_mg_trigger_test.qc:99
void MG_T_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Start);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	int oldself, oldother, oldact, p, manager, r, stopped, source, killer, counter, loop, loopsink, change, changed,
	    dead, alive, fade, freeze, frozenTarget, quake, light_sink, endpoint, endpoint2, bolt;
	glm::vec3 punch, view, oldOrigin;
	// entity oldself = self; entity oldother = other; entity oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mgtriggertest");
	qc::VR_Test_Begin (qstr::mgtriggertest);
	// if(!p || !MG_WorldCampaign()) { dprint("mgtriggertest: native campaign with a player required\n"); return; }
	if (QCPP_ENOT (p) || !qc::MG_WorldCampaign ())
	{
		bi::dprint (qstr::mgtriggertest_native_campaign_with_a);
		return;
	}
	// MG_T_Interactions(p);
	qc::MG_T_Interactions (Ent (p));
	// entity manager = spawn(); manager.MG_T_actor = p;
	manager = bi::spawn ().ofs ();
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	// manager.think = MG_T_Finish; manager.nextthink = time + 0.45;
	Ent (manager).set (&qfields::think, G->MG_T_Finish);
	Ent (manager).set (&qfields::nextthink, G->time + 0.449999988f);
	// MG_T_NewSink("mgtt_repeat_sink"); MG_T_NewSink("mgtt_stopped_sink");
	qc::MG_T_NewSink (qstr::mgtt_repeat_sink);
	qc::MG_T_NewSink (qstr::mgtt_stopped_sink);
	// entity r = spawn(); self = r; r.targetname = "mgtt_repeat"; r.target = "mgtt_repeat_sink";
	r = bi::spawn ().ofs ();
	G->self = Ent (r);
	Ent (r).set (&qfields::targetname, qstr::mgtt_repeat);
	Ent (r).set (&qfields::target, qstr::mgtt_repeat_sink);
	// r.wait = 0.075; r.pausetime = 0.025; trigger_repeater(); activator = p;
	Ent (r).set (&qfields::wait, 0.075000003f);
	Ent (r).set (&qfields::pausetime, 0.0250000004f);
	qc::trigger_repeater (game::self ());
	G->activator = Ent (p);
	// MG_repeater_use(); VR_Test_Check(r.nextthink >= time + 0.074 && r.nextthink <= time + 0.101, "repeater schedules first interval with random jitter");
	qc::MG_repeater_use (game::self ());
	t1 = G->time + 0.074000001f;
	t0 = E (r)->nextthink >= t1;
	if (QI (t0))
	{
		t1 = E (r)->nextthink <= (G->time + 0.101000004f);
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::repeater_schedules_first_interval_with);
	// entity stopped = spawn(); self = stopped; stopped.target = "mgtt_stopped_sink"; stopped.spawnflags = 1;
	stopped = bi::spawn ().ofs ();
	G->self = Ent (stopped);
	Ent (stopped).set (&qfields::target, qstr::mgtt_stopped_sink);
	Ent (stopped).set (&qfields::spawnflags, 1.0f);
	// trigger_repeater(); MG_repeater_use(); VR_Test_Check(!stopped.nextthink && stopped.think == SUB_Null, "start-on repeater toggles fully off");
	qc::trigger_repeater (game::self ());
	qc::MG_repeater_use (game::self ());
	t0 = !E (stopped)->nextthink;
	if (QI (t0))
	{
		t1 = E (stopped)->think == G->SUB_Null;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::start_on_repeater_toggles_fully_off);
	// MG_T_NewSink("mgtt_delayed_sink"); MG_T_NewSink("mgtt_other_sink");
	qc::MG_T_NewSink (qstr::mgtt_delayed_sink);
	qc::MG_T_NewSink (qstr::mgtt_other_sink);
	// entity source = MG_T_NewRelay("mgtt_delayed_sink"); self = source;
	source = qc::MG_T_NewRelay (qstr::mgtt_delayed_sink).ofs ();
	G->self = Ent (source);
	// source.targetname = "mgtt_cancel"; source.delay = 0.1; activator = p;
	Ent (source).set (&qfields::targetname, qstr::mgtt_cancel);
	Ent (source).set (&qfields::delay, 0.100000001f);
	G->activator = Ent (p);
	// SUB_UseTargets(); source.delay = 0.2; SUB_UseTargets();
	qc::SUB_UseTargets ();
	Ent (source).set (&qfields::delay, 0.200000003f);
	qc::SUB_UseTargets ();
	// VR_Test_Check(MG_CountTargets(source) == 1, "delayed source retains its independent target");
	qc::VR_Test_Check (float (qc::MG_CountTargets (Ent (source)) == 1.0f), qstr::delayed_source_retains_its_independent);
	// entity killer = spawn(); self = killer; killer.killtarget = "mgtt_cancel"; SUB_UseTargets();
	killer = bi::spawn ().ofs ();
	G->self = Ent (killer);
	Ent (killer).set (&qfields::killtarget, qstr::mgtt_cancel);
	qc::SUB_UseTargets ();
	// VR_Test_Check(!find(world, targetname, "mgtt_cancel"), "killtarget cancels source plus every pending use"); remove(killer);
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::mgtt_cancel).ofs ())),
	                   qstr::killtarget_cancels_source_plus_every);
	bi::remove (Ent (killer));
	// source = MG_T_NewRelay("mgtt_other_sink"); self = source; source.delay = 0.1; SUB_UseTargets();
	source = qc::MG_T_NewRelay (qstr::mgtt_other_sink).ofs ();
	G->self = Ent (source);
	Ent (source).set (&qfields::delay, 0.100000001f);
	qc::SUB_UseTargets ();
	// entity counter = spawn(); self = counter; counter.count = 2; counter.delay = 0.12; counter.spawnflags = 1;
	counter = bi::spawn ().ofs ();
	G->self = Ent (counter);
	Ent (counter).set (&qfields::count, 2.0f);
	Ent (counter).set (&qfields::delay, 0.119999997f);
	Ent (counter).set (&qfields::spawnflags, 1.0f);
	// counter.target = "mgtt_timed_sink"; counter.targetname = "mgtt_timed";
	Ent (counter).set (&qfields::target, qstr::mgtt_timed_sink);
	Ent (counter).set (&qfields::targetname, qstr::mgtt_timed);
	// MG_T_NewSink("mgtt_timed_sink"); trigger_counter_timed(); MG_counter_timed_use();
	qc::MG_T_NewSink (qstr::mgtt_timed_sink);
	qc::trigger_counter_timed (game::self ());
	qc::MG_counter_timed_use ();
	// VR_Test_Check(counter.count == 1 && fabs(counter.nextthink - time - 0.12) < 0.001, "timed counter schedules authored inactivity window");
	t0 = E (counter)->count == 1.0f;
	if (QI (t0))
	{
		t1 = qbi::fabs ((E (counter)->nextthink - G->time) - 0.119999997f) < 0.00100000005f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::timed_counter_schedules_authored);
	// entity loop = spawn(); self = loop; loop.count = 2; loop.spawnflags = 3; loop.target = "mgtt_loop_sink";
	loop = bi::spawn ().ofs ();
	G->self = Ent (loop);
	Ent (loop).set (&qfields::count, 2.0f);
	Ent (loop).set (&qfields::spawnflags, 3.0f);
	Ent (loop).set (&qfields::target, qstr::mgtt_loop_sink);
	// entity loopsink = MG_T_NewSink(loop.target); trigger_counter(); MG_counter_use(); MG_counter_use();
	loopsink = qc::MG_T_NewSink (E (loop)->target).ofs ();
	qc::trigger_counter (game::self ());
	qc::MG_counter_use ();
	qc::MG_counter_use ();
	// VR_Test_Check(loopsink.cnt == 1 && loop.count == 2, "looping counter restores authored count on completion");
	t0 = E (loopsink)->cnt == 1.0f;
	if (QI (t0))
	{
		t1 = E (loop)->count == 2.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::looping_counter_restores_authored_count);
	// entity change = spawn(); entity changed = spawn(); changed.targetname = "mgtt_rewire"; changed.target = "old";
	change = bi::spawn ().ofs ();
	changed = bi::spawn ().ofs ();
	Ent (changed).set (&qfields::targetname, qstr::mgtt_rewire);
	Ent (changed).set (&qfields::target, qstr::old);
	// self = change; change.target = "mgtt_rewire"; change.killtarget = "new"; trigger_changetarget(); MG_changetarget_use();
	G->self = Ent (change);
	Ent (change).set (&qfields::target, qstr::mgtt_rewire);
	Ent (change).set (&qfields::killtarget, qstr::new_);
	qc::trigger_changetarget (game::self ());
	qc::MG_changetarget_use (game::self ());
	// VR_Test_Check(changed.target == "new" && find(world,targetname,"mgtt_rewire") == changed, "changetarget rewrites without removing endpoint");
	t0 = QCPP_SEQ (E (changed)->target, qstr::new_);
	if (QI (t0))
	{
		t1 = bi::find (G->world, fld::targetname, qstr::mgtt_rewire).ofs () == changed;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::changetarget_rewrites_without_removing);
	// entity dead = spawn(); dead.health = 0; dead.targetname = "mgtt_fade_dead";
	dead = bi::spawn ().ofs ();
	Ent (dead).set (&qfields::health, 0.0f);
	Ent (dead).set (&qfields::targetname, qstr::mgtt_fade_dead);
	// entity alive = spawn(); alive.health = 1; alive.targetname = "mgtt_fade_alive";
	alive = bi::spawn ().ofs ();
	Ent (alive).set (&qfields::health, 1.0f);
	Ent (alive).set (&qfields::targetname, qstr::mgtt_fade_alive);
	// entity fade = spawn(); self = fade; fade.target = dead.targetname; fade.delay = 0.1; trigger_fade(); MG_spawn_fade_manager();
	fade = bi::spawn ().ofs ();
	G->self = Ent (fade);
	Ent (fade).set (&qfields::target, E (dead)->targetname);
	Ent (fade).set (&qfields::delay, 0.100000001f);
	qc::trigger_fade (game::self ());
	qc::MG_spawn_fade_manager (game::self ());
	// fade.target = alive.targetname; MG_spawn_fade_manager();
	Ent (fade).set (&qfields::target, E (alive)->targetname);
	qc::MG_spawn_fade_manager (game::self ());
	// entity freeze = spawn(); entity frozenTarget = spawn(); frozenTarget.targetname = "mgtt_freeze"; frozenTarget.nextthink = time + 1; frozenTarget.think = SUB_Nul
	freeze = bi::spawn ().ofs ();
	frozenTarget = bi::spawn ().ofs ();
	Ent (frozenTarget).set (&qfields::targetname, qstr::mgtt_freeze);
	Ent (frozenTarget).set (&qfields::nextthink, G->time + 1.0f);
	Ent (frozenTarget).set (&qfields::think, G->SUB_Null);
	// self = freeze; freeze.target = frozenTarget.targetname; trigger_freeze(); MG_SUB_FreezeTargets();
	G->self = Ent (freeze);
	Ent (freeze).set (&qfields::target, E (frozenTarget)->targetname);
	qc::trigger_freeze (game::self ());
	qc::MG_SUB_FreezeTargets (game::self ());
	// VR_Test_Check(frozenTarget.MG_is_frozen && frozenTarget.MG_storednextthink == time + 1, "freeze saves pending think time");
	t0 = E (frozenTarget)->MG_is_frozen;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (frozenTarget)->MG_storednextthink == (G->time + 1.0f);
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::freeze_saves_pending_think_time);
	// MG_SUB_FreezeTargets(); VR_Test_Check(!frozenTarget.MG_is_frozen && frozenTarget.nextthink == time + 1, "freeze toggle restores authored pending time");
	qc::MG_SUB_FreezeTargets (game::self ());
	t0 = !E (frozenTarget)->MG_is_frozen;
	if (QI (t0))
	{
		t1 = E (frozenTarget)->nextthink == (G->time + 1.0f);
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::freeze_toggle_restores_authored_pending);
	// entity quake = spawn(); self = quake; quake.spawnflags = 1; quake.wait = 0.2; trigger_screenshake(); MG_screenshake_use();
	quake = bi::spawn ().ofs ();
	G->self = Ent (quake);
	Ent (quake).set (&qfields::spawnflags, 1.0f);
	Ent (quake).set (&qfields::wait, 0.200000003f);
	qc::trigger_screenshake (game::self ());
	qc::MG_screenshake_use (game::self ());
	// vector punch = p.punchangle; vector view = p.v_angle; vector oldOrigin = p.origin;
	punch = E (p)->punchangle;
	view = E (p)->v_angle;
	oldOrigin = E (p)->origin;
	// MG_T_Shake(); VR_Test_Check(p.punchangle == punch && p.v_angle == view && p.origin == oldOrigin, "quake feedback never forces head angles or tracked position");
	qc::MG_T_Shake ();
	t0 = qveq (E (p)->punchangle, punch);
	if (QI (t0))
	{
		t1 = qveq (E (p)->v_angle, view);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qveq (E (p)->origin, oldOrigin);
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::quake_feedback_never_forces_head_angles);
	// entity light_sink = MG_T_NewSink("mgtt_light_sink");
	light_sink = qc::MG_T_NewSink (qstr::mgtt_light_sink).ofs ();
	// entity endpoint = spawn(); endpoint.targetname = "mgtt_light_end"; endpoint.target = light_sink.targetname;
	endpoint = bi::spawn ().ofs ();
	Ent (endpoint).set (&qfields::targetname, qstr::mgtt_light_end);
	Ent (endpoint).set (&qfields::target, E (light_sink)->targetname);
	// setorigin(endpoint,p.origin + '0 0 48');
	bi::setorigin (Ent (endpoint), E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
	// entity endpoint2 = spawn(); endpoint2.targetname = endpoint.targetname; endpoint2.target = light_sink.targetname;
	endpoint2 = bi::spawn ().ofs ();
	Ent (endpoint2).set (&qfields::targetname, E (endpoint)->targetname);
	Ent (endpoint2).set (&qfields::target, E (light_sink)->targetname);
	// setorigin(endpoint2,p.origin + '8 0 48');
	bi::setorigin (Ent (endpoint2), E (p)->origin + glm::vec3 (8.0f, 0.0f, 48.0f));
	// entity bolt = spawn(); self = bolt; bolt.target = endpoint.targetname; setorigin(bolt,p.origin + '0 0 48'); trigger_lightning();
	bolt = bi::spawn ().ofs ();
	G->self = Ent (bolt);
	Ent (bolt).set (&qfields::target, E (endpoint)->targetname);
	bi::setorigin (Ent (bolt), E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f));
	qc::trigger_lightning (game::self ());
	// MG_play_lightning(); // two endpoints, each immediate plus delayed (4)
	qc::MG_play_lightning ();
	// bolt.spawnflags = 8; MG_play_lightning(); // once each (2)
	Ent (bolt).set (&qfields::spawnflags, 8.0f);
	qc::MG_play_lightning ();
	// bolt.spawnflags = 4; MG_play_lightning(); // no endpoint targets (0)
	Ent (bolt).set (&qfields::spawnflags, 4.0f);
	qc::MG_play_lightning ();
	// bolt.spawnflags = 9; MG_play_lightning(); // one random endpoint once (1)
	Ent (bolt).set (&qfields::spawnflags, 9.0f);
	qc::MG_play_lightning ();
	// bolt.spawnflags = 10; MG_play_lightning(); // backwards trace once each (2)
	Ent (bolt).set (&qfields::spawnflags, 10.0f);
	qc::MG_play_lightning ();
	// bolt.spawnflags = 24; MG_play_lightning(); // silent MG3 once each (2)
	Ent (bolt).set (&qfields::spawnflags, 24.0f);
	qc::MG_play_lightning ();
	// VR_Test_Check(light_sink.cnt == 9, "lightning immediate endpoint pulses honor all flags");
	qc::VR_Test_Check (float (E (light_sink)->cnt == 9.0f), qstr::lightning_immediate_endpoint_pulses);
	// self = oldself; other = oldother; activator = oldact;
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}

// vr_mg_trigger_test.qc:157
void MG_T_MapFinish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapFinish);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	int manager, counter, door, monster, rep;
	// entity manager = self;
	manager = self.ofs ();
	// entity counter = find(world,targetname,"rune_puz_counter");
	counter = bi::find (G->world, fld::targetname, qstr::rune_puz_counter).ofs ();
	// VR_Test_Check(!counter, "authored rune puzzle counter completes exactly once");
	qc::VR_Test_Check (float (QCPP_ENOT (counter)), qstr::authored_rune_puzzle_counter_completes);
	// VR_Test_Check(!find(world,targetname,"rune_puz_1") && !find(world,targetname,"rune_puz_2"), "authored completion removes buttons and pending flashes");
	t0 = QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::rune_puz_1).ofs ());
	if (QI (t0))
	{
		t1 = QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::rune_puz_2).ofs ());
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::authored_completion_removes_buttons_and);
	// entity door = find(world,targetname,"rune_puz_unlock");
	door = bi::find (G->world, fld::targetname, qstr::rune_puz_unlock).ofs ();
	// while(door && door.classname != "door") door = find(door,targetname,"rune_puz_unlock");
	for (;;)
	{
		frame.loop ();
		if (door)
		{
			t0 = QCPP_SNE (E (door)->classname, qstr::door);
		}
		t0 = QF (door) && t0;
		if (!QI (t0))
			break;
		door = bi::find (Ent (door), fld::targetname, qstr::rune_puz_unlock).ofs ();
	}
	// VR_Test_Check(door && door.state == STATE_TOP && vlen(door.origin - door.pos2) < 0.01, "real engine movement reaches rune door authored 120-unit endpoint");
	if (door)
	{
		t0 = E (door)->state == G->cVR_OffHand;
	}
	t0 = QF (door) && t0;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (door)->origin - E (door)->pos2) < 0.00999999978f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::real_engine_movement_reaches_rune_door);
	// entity monster = find(world,targetname,"rune_puz_unlock");
	monster = bi::find (G->world, fld::targetname, qstr::rune_puz_unlock).ofs ();
	// while(monster && monster.classname != "monster_shalrath") monster = find(monster,targetname,"rune_puz_unlock");
	for (;;)
	{
		frame.loop ();
		if (monster)
		{
			t0 = QCPP_SNE (E (monster)->classname, qstr::monster_shalrath);
		}
		t0 = QF (monster) && t0;
		if (!QI (t0))
			break;
		monster = bi::find (Ent (monster), fld::targetname, qstr::rune_puz_unlock).ofs ();
	}
	// VR_Test_Check(monster && !monster.MG_deferred, "authored puzzle completion activates deferred monster after 1.5 seconds");
	if (monster)
	{
		t0 = !E (monster)->MG_deferred;
	}
	qc::VR_Test_Check (float (QF (monster) && t0), qstr::authored_puzzle_completion_activates);
	// VR_Test_Check(!find(world,targetname,"spookydoor_open_kill"), "authored quake sequence removes blocking geometry after nine seconds");
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::spookydoor_open_kill).ofs ())),
	                   qstr::authored_quake_sequence_removes_blocking);
	// entity rep = find(world,targetname,"spookydoor_lightning_repeater");
	rep = bi::find (G->world, fld::targetname, qstr::spookydoor_lightning_repeater).ofs ();
	// VR_Test_Check(!rep, "authored quake sequence stops lightning repeater");
	qc::VR_Test_Check (float (QCPP_ENOT (rep)), qstr::authored_quake_sequence_stops_lightning);
	// VR_Test_VerdictPart("mge5m2");
	qc::VR_Test_VerdictPart (qstr::mge5m2);
	// remove(manager);
	bi::remove (Ent (manager));
	// };
}

// vr_mg_trigger_test.qc:174
void MG_T_MapSecond ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapSecond);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	int manager, counter, b;
	// entity manager = self;
	manager = G->self.ofs ();
	// entity counter = find(world,targetname,"rune_puz_counter");
	counter = bi::find (G->world, fld::targetname, qstr::rune_puz_counter).ofs ();
	// VR_Test_Check(counter && counter.count == counter.cnt, "authored rune puzzle resets after missed two-second window");
	if (counter)
	{
		t0 = E (counter)->count == E (counter)->cnt;
	}
	qc::VR_Test_Check (float (QF (counter) && t0), qstr::authored_rune_puzzle_resets_after_missed);
	// entity b = find(world,targetname,"rune_puz_1");
	b = bi::find (G->world, fld::targetname, qstr::rune_puz_1).ofs ();
	// while(b && b.classname != "func_button") b = find(b,targetname,"rune_puz_1");
	for (;;)
	{
		frame.loop ();
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, qstr::func_button);
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, qstr::rune_puz_1).ofs ();
	}
	// self = b; other = manager.MG_T_actor; button_handtouch();
	G->self = Ent (b);
	G->other = E (manager)->MG_T_actor;
	qc::button_handtouch ();
	// b = find(world,targetname,"rune_puz_2");
	b = bi::find (G->world, fld::targetname, qstr::rune_puz_2).ofs ();
	// while(b && b.classname != "func_button") b = find(b,targetname,"rune_puz_2");
	for (;;)
	{
		frame.loop ();
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, qstr::func_button);
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, qstr::rune_puz_2).ofs ();
	}
	// self = b; other = manager.MG_T_actor; button_handtouch();
	G->self = Ent (b);
	G->other = E (manager)->MG_T_actor;
	qc::button_handtouch ();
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
	const FnFrame frame (fnum::MG_T_MapStart);
	float t0;
	int oldself, oldother, oldact, p, manager, teleport, d, b;
	// if(mapname != "mge5m2") { dprint("mgtriggertest: authored test needs mge5m2\n"); return; }
	if (QI (QCPP_SNE (G->mapname, qstr::mge5m2)))
	{
		bi::dprint (qstr::mgtriggertest_authored_test_needs_mge5m2);
		return;
	}
	// entity oldself = self; entity oldother = other; entity oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player(); VR_Test_Begin("mgtriggertest"); MG_T_started = time;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mgtriggertest);
	G->MG_T_started = G->time;
	// entity manager = spawn(); manager.MG_T_actor = p; manager.think = MG_T_MapSecond; manager.nextthink = time + 3.2;
	manager = bi::spawn ().ofs ();
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	Ent (manager).set (&qfields::think, G->MG_T_MapSecond);
	Ent (manager).set (&qfields::nextthink, G->time + 3.20000005f);
	// entity teleport = find(world,targetname,"voidtele"); MG_T_Fire("pickup_rune",p);
	teleport = bi::find (G->world, fld::targetname, qstr::voidtele).ofs ();
	qc::MG_T_Fire (qstr::pickup_rune, Ent (p));
	// VR_Test_Check(teleport.target == "voidsave_2", "authored rune pickup rewires safety teleport");
	qc::VR_Test_Check (float (QCPP_SEQ (E (teleport)->target, qstr::voidsave_2)), qstr::authored_rune_pickup_rewires_safety);
	// MG_T_Fire("trigger_1",p); VR_Test_Check(teleport.target == "voidsave_3", "authored progression advances safety teleport");
	qc::MG_T_Fire (qstr::trigger_1, Ent (p));
	t0 = E (teleport)->target.bits ();
	qc::VR_Test_Check (float (QCPP_SEQ (QI (t0), qstr::voidsave_3)), qstr::authored_progression_advances_safety);
	// entity d = find(world,targetname,"spookydoor_open");
	d = bi::find (G->world, fld::targetname, qstr::spookydoor_open).ofs ();
	// VR_Test_Check(d && fabs(vlen(d.pos2-d.pos1)-60)<0.01, "authored movedir is exact door delta, independent of brush size");
	if (d)
	{
		t0 = qbi::fabs (qbi::vlen (E (d)->pos2 - E (d)->pos1) + -60.0f) < 0.00999999978f;
	}
	qc::VR_Test_Check (float (QF (d) && t0), qstr::authored_movedir_is_exact_door_delta);
	// entity b = find(world,targetname,"rune_puz_1");
	b = bi::find (G->world, fld::targetname, qstr::rune_puz_1).ofs ();
	// while(b && b.classname != "func_button") b = find(b,targetname,"rune_puz_1");
	for (;;)
	{
		frame.loop ();
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, qstr::func_button);
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, qstr::rune_puz_1).ofs ();
	}
	// self = b; other = p; button_handtouch();
	G->self = Ent (b);
	G->other = Ent (p);
	qc::button_handtouch ();
	// MG_T_Fire("spookydoor",p);
	qc::MG_T_Fire (qstr::spookydoor, Ent (p));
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
	const FnFrame frame (fnum::MG_T_LightningDamage);
	int caller, oldother, oldact, p, dummy, endpoint, bolt;
	glm::vec3 startpos, raydir;
	// entity caller = self; entity oldother = other; entity oldact = activator;
	caller = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player(); VR_Test_Begin("mgtriggertest");
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mgtriggertest);
	// vector startpos = p.origin + '0 0 16';
	startpos = E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// vector raydir = '1 0 0';
	raydir = glm::vec3 (1.0f, 0.0f, 0.0f);
	// traceline(startpos,startpos+raydir*128,TRUE,p);
	bi::traceline (startpos, startpos + (raydir * 128.0f), G->TRUE_, Ent (p));
	// if(trace_fraction != 1) { raydir = '0 1 0'; traceline(startpos,startpos+raydir*128,TRUE,p); }
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3 (0.0f, 1.0f, 0.0f);
		bi::traceline (startpos, startpos + (raydir * 128.0f), G->TRUE_, Ent (p));
	}
	// if(trace_fraction != 1) { raydir = '-1 0 0'; traceline(startpos,startpos+raydir*128,TRUE,p); }
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3 (-1.0f, 0.0f, 0.0f);
		bi::traceline (startpos, startpos + (raydir * 128.0f), G->TRUE_, Ent (p));
	}
	// if(trace_fraction != 1) { raydir = '0 -1 0'; traceline(startpos,startpos+raydir*128,TRUE,p); }
	if (G->trace_fraction != 1.0f)
	{
		raydir = glm::vec3 (0.0f, -1.0f, 0.0f);
		bi::traceline (startpos, startpos + (raydir * 128.0f), G->TRUE_, Ent (p));
	}
	// if(trace_fraction != 1) { dprint("mgtriggertest: damage test needs a clear 128-unit corridor\n"); return; }
	if (G->trace_fraction != 1.0f)
	{
		bi::dprint (qstr::mgtriggertest_damage_test_needs_a_clear);
		return;
	}
	// entity dummy = spawn(); dummy.classname = "mgtt_damage_dummy"; dummy.solid = SOLID_BBOX;
	dummy = bi::spawn ().ofs ();
	Ent (dummy).set (&qfields::classname, qstr::mgtt_damage_dummy);
	Ent (dummy).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// dummy.health = 100; dummy.takedamage = DAMAGE_YES; dummy.th_pain = SUB_NullPain;
	Ent (dummy).set (&qfields::health, 100.0f);
	Ent (dummy).set (&qfields::takedamage, G->TRUE_);
	Ent (dummy).set (&qfields::th_pain, G->SUB_NullPain);
	// setsize(dummy,'-4 -4 -4','4 4 4'); setorigin(dummy,startpos+raydir*64);
	bi::setsize (Ent (dummy), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
	bi::setorigin (Ent (dummy), startpos + (raydir * 64.0f));
	// entity endpoint = spawn(); endpoint.targetname = "mgtt_damage_end"; setorigin(endpoint,startpos+raydir*128);
	endpoint = bi::spawn ().ofs ();
	Ent (endpoint).set (&qfields::targetname, qstr::mgtt_damage_end);
	bi::setorigin (Ent (endpoint), startpos + (raydir * 128.0f));
	// entity bolt = spawn(); self = bolt; bolt.target = endpoint.targetname; setorigin(bolt,startpos);
	bolt = bi::spawn ().ofs ();
	G->self = Ent (bolt);
	Ent (bolt).set (&qfields::target, E (endpoint)->targetname);
	bi::setorigin (Ent (bolt), startpos);
	// trigger_lightning(); bolt.dmg = 10; activator = p; MG_play_lightning();
	qc::trigger_lightning (game::self ());
	Ent (bolt).set (&qfields::dmg, 10.0f);
	G->activator = Ent (p);
	qc::MG_play_lightning ();
	// VR_Test_Check(dummy.health == 90,"lightning applies authored damage through native positional hit code");
	qc::VR_Test_Check (float (E (dummy)->health == 90.0f), qstr::lightning_applies_authored_damage);
	// bolt.spawnflags = 2; MG_play_lightning();
	Ent (bolt).set (&qfields::spawnflags, 2.0f);
	qc::MG_play_lightning ();
	// VR_Test_Check(dummy.health == 80,"backwards lightning trace applies the same authored damage");
	qc::VR_Test_Check (float (E (dummy)->health == 80.0f), qstr::backwards_lightning_trace_applies_the);
	// dummy.wetsuit_finished = time+1; MG_play_lightning();
	Ent (dummy).set (&qfields::wetsuit_finished, G->time + 1.0f);
	qc::MG_play_lightning ();
	// VR_Test_Check(dummy.health == 80,"lightning respects native wetsuit protection");
	qc::VR_Test_Check (float (E (dummy)->health == 80.0f), qstr::lightning_respects_native_wetsuit);
	// remove(dummy); remove(endpoint); remove(bolt);
	bi::remove (Ent (dummy));
	bi::remove (Ent (endpoint));
	bi::remove (Ent (bolt));
	// self = caller; other = oldother; activator = oldact;
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// VR_Test_VerdictPart("damage");
	qc::VR_Test_VerdictPart (qstr::damage);
	// };
}

// vr_mg_trigger_test.qc:229
void MG_T_RetargetGate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_RetargetGate);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	float carries;
	int caller, oldother, oldact, p, gate, olddest, dest, change;
	// entity caller = self; entity oldother = other; entity oldact = activator;
	caller = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity gate = find(world,classname,"trigger_teleport");
	gate = bi::find (G->world, fld::classname, qstr::trigger_teleport).ofs ();
	// while(gate && !portal_handles(gate,p)) gate = find(gate,classname,"trigger_teleport");
	for (;;)
	{
		frame.loop ();
		if (gate)
		{
			t0 = !bi::portal_handles (Ent (gate), Ent (p));
		}
		t0 = QF (gate) && t0;
		if (!QI (t0))
			break;
		gate = bi::find (Ent (gate), fld::classname, qstr::trigger_teleport).ofs ();
	}
	// if(!gate) { dprint("mgtriggertest: retarget test needs a native visible teleporter\n"); return; }
	if (!gate)
	{
		bi::dprint (qstr::mgtriggertest_retarget_test_needs_a);
		return;
	}
	// entity olddest = find(world,targetname,gate.target);
	olddest = bi::find (G->world, fld::targetname, E (gate)->target).ofs ();
	// entity dest = spawn(); self = dest; dest.targetname = "mgtt_gate_destination";
	dest = bi::spawn ().ofs ();
	G->self = Ent (dest);
	Ent (dest).set (&qfields::targetname, qstr::mgtt_gate_destination);
	// dest.origin = olddest.origin + '128 64 -27'; dest.angles = olddest.mangle;
	Ent (dest).set (&qfields::origin, E (olddest)->origin + glm::vec3 (128.0f, 64.0f, -27.0f));
	Ent (dest).set (&qfields::angles, E (olddest)->mangle);
	// info_teleport_destination();
	qc::info_teleport_destination (game::self ());
	// gate.targetname = "mgtt_cached_gate"; gate.spawnflags = gate.spawnflags | 4;
	Ent (gate).set (&qfields::targetname, qstr::mgtt_cached_gate);
	Ent (gate).set (&qfields::spawnflags, (float)((int)E (gate)->spawnflags | (int)4.0f));
	// entity change = spawn(); self = change; change.target = gate.targetname; change.killtarget = dest.targetname;
	change = bi::spawn ().ofs ();
	G->self = Ent (change);
	Ent (change).set (&qfields::target, E (gate)->targetname);
	Ent (change).set (&qfields::killtarget, E (dest)->targetname);
	// trigger_changetarget(); MG_changetarget_use();
	qc::trigger_changetarget (game::self ());
	qc::MG_changetarget_use (game::self ());
	// float carries = portal_handles(gate,p);
	carries = bi::portal_handles (Ent (gate), Ent (p));
	// dprint(sprintf("mgtriggertest: retarget cached gate carries %g expected destination (%.0f %.0f %.0f)\n",carries,dest.origin_x,dest.origin_y,dest.origin_z));
	bi::dprint (bi::sprintf (qstr::mgtriggertest_retarget_cached_gate,
	                         carries,
	                         E (dest)->origin.x,
	                         E (dest)->origin.y,
	                         E (dest)->origin.z));
	// remove(change); self = caller; other = oldother; activator = oldact;
	bi::remove (Ent (change));
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// localcmd("vr_portals_info\n");
	bi::localcmd (qstr::vr_portals_info_nl);
	// };
}

// vr_mg_trigger_test.qc:247
void MG_TriggerTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TriggerTestFrame);
	float request, t0;
	// float request = cvar_hget(cvarh_vr_mg_trigger_test); if(!request) return;
	request = qbi::cvar_hget (G->cvarh_vr_mg_trigger_test);
	if (!QI (request))
	{
		return;
	}
	// cvar_set("vr_mg_trigger_test","0");
	bi::cvar_set (qstr::vr_mg_trigger_test, qstr::n0);
	// if(!MG_WorldCampaign()) { dprint("mgtriggertest: select a native campaign first\n"); return; }
	t0 = qc::MG_WorldCampaign ();
	if (!QI (t0))
	{
		bi::dprint (qstr::mgtriggertest_select_a_native_campaign);
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	if (request == 2.0f)
	{
		qc::MG_T_MapStart ();
		// };
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	if (request == 3.0f)
	{
		qc::MG_T_LightningDamage ();
		// };
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	if (request == 4.0f)
	{
		qc::MG_T_RetargetGate ();
		// };
		return;
	}
	// if(request == 2) MG_T_MapStart(); else if(request == 3) MG_T_LightningDamage(); else if(request == 4) MG_T_RetargetGate(); else MG_T_Start();
	qc::MG_T_Start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_T_Sink ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_Sink (game::self ());
	QCPP_DONEG ();
}
void MG_T_NewSink ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG_T_NewSink (Str (I (OFS_PARM0))).ofs ();
}
void MG_T_NewRelay ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG_T_NewRelay (Str (I (OFS_PARM0))).ofs ();
}
void MG_T_Fire ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_Fire (Str (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void MG_T_Finish ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_Finish ();
	QCPP_DONEG ();
}
void MG_T_Interactions ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_Interactions (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG_T_Start ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_Start ();
	QCPP_DONEG ();
}
void MG_T_MapFinish ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_MapFinish (game::self ());
	QCPP_DONEG ();
}
void MG_T_MapSecond ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_MapSecond ();
	QCPP_DONEG ();
}
void MG_T_MapStart ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_MapStart ();
	QCPP_DONEG ();
}
void MG_T_LightningDamage ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_LightningDamage ();
	QCPP_DONEG ();
}
void MG_T_RetargetGate ()
{
	float* const qg = qcvm->globals;
	qc::MG_T_RetargetGate ();
	QCPP_DONEG ();
}
void MG_TriggerTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG_TriggerTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
