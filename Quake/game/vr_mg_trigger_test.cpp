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
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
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
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_NewSink);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::targetname, name);
	Ent (e).set (&qfields::use, game::Fn (fnum::MG_T_Sink));
	return Ent (e);
}

// vr_mg_trigger_test.qc:18
Ent MG_T_NewRelay (Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_NewRelay);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::target, name);
	Ent (e).set (&qfields::use, game::Fn (fnum::SUB_UseTargets));
	return Ent (e);
}

// vr_mg_trigger_test.qc:21
void MG_T_Fire (Str name, Ent actor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Fire);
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
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Finish);
	float t1;
	int manager = G->self.ofs ();
	int e = bi::find (G->world, fld::targetname, qstr::mgtt_explosion_sink).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt == 1.0f) && !E (e)->MG_T_bad), qstr::no_damage_delayed_explosion_fires_target);
	e = bi::find (G->world, fld::targetname, qstr::mgtt_repeat_sink).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt >= 3.0f) && (E (e)->cnt <= 6.0f)), qstr::repeater_fires_at_authored_cadence);
	qc::VR_Test_Check (float ((E (e)->MG_T_interval >= 0.074000001f) && (E (e)->MG_T_interval <= 0.119999997f)),
	                   qstr::repeater_interval_retains_wait_plus);
	qc::VR_Test_Check (float (!E (e)->MG_T_bad), qstr::repeater_retains_physical_player);
	e = bi::find (G->world, fld::targetname, qstr::mgtt_stopped_sink).ofs ();
	qc::VR_Test_Check (float (E (e)->cnt == 0.0f), qstr::toggled_off_repeater_never_fires);
	e = bi::find (G->world, fld::targetname, qstr::mgtt_delayed_sink).ofs ();
	qc::VR_Test_Check (float (E (e)->cnt == 0.0f), qstr::all_canceled_delayed_activations_stay);
	e = bi::find (G->world, fld::targetname, qstr::mgtt_other_sink).ofs ();
	float t0 = E (e)->cnt == 1.0f;
	if (QI (t0))
	{
		t1 = !E (e)->MG_T_bad;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::unrelated_delayed_target_fires_once_with);
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::mgtt_fade_dead).ofs ())),
	                   qstr::fade_removes_the_dead_target);
	e = bi::find (G->world, fld::targetname, qstr::mgtt_fade_alive).ofs ();
	if (e)
	{
		t0 = E (e)->health == 1.0f;
	}
	qc::VR_Test_Check (float (QF (e) && t0 && (E (e)->alpha == 1.0f)), qstr::fade_preserves_living_target);
	e = bi::find (G->world, fld::targetname, qstr::mgtt_light_sink).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt == 11.0f) && !E (e)->MG_T_bad), qstr::lightning_flags_and_delayed_double);
	int timed = bi::find (G->world, fld::targetname, qstr::mgtt_timed).ofs ();
	qc::VR_Test_Check (float (E (timed)->count == 2.0f), qstr::actual_timed_counter_timeout_restores);
	G->self = Ent (timed);
	G->activator = E (manager)->MG_T_actor;
	qc::MG_counter_timed_use ();
	qc::MG_counter_timed_use ();
	e = bi::find (G->world, fld::targetname, qstr::mgtt_timed_sink).ofs ();
	qc::VR_Test_Check (float ((E (e)->cnt == 1.0f) && !E (e)->MG_T_bad), qstr::timed_completion_fires_immediately_once);
	e = bi::find (G->world, fld::targetname, qstr::mgtt_repeat).ofs ();
	G->self = Ent (e);
	qc::MG_repeater_use (game::self ());
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
	bi::remove (Ent (manager));
}

// vr_mg_trigger_test.qc:56
void MG_T_Interactions (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Interactions);
	int caller = G->self.ofs ();
	float oldItems = E (p)->items;
	int button = bi::spawn ().ofs ();
	G->self = Ent (button);
	Ent (button).set (&qfields::classname, qstr::func_button);
	Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
	Ent (button).set (&qfields::spawnflags, 16.0f);
	Ent (button).set (&qfields::speed, 100.0f);
	Ent (button).set (&qfields::origin, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (button).set (&qfields::pos2, E (button)->pos1 + glm::vec3 (0.0f, 0.0f, 1.0f));
	Ent (button).set (&qfields::noise, qstr::buttons_switch02_wav);
	bi::precache_sound (E (button)->noise);
	qc::MG_ButtonInit (game::self ());
	qc::VR_Test_Check (float (E (button)->items == qk::IT_KEY1), qstr::authored_silver_key_button_bit16_selects);
	p.set (&qfields::items, 0.0f);
	G->other = p;
	qc::button_handtouch ();
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM), qstr::hand_cannot_bypass_authored_key_button);
	qc::VR_Button_PressBy (p, qk::cVR_MainHand, Ent (button));
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM), qstr::held_prop_weapon_activation_cannot);
	int thrown = bi::spawn ().ofs ();
	Ent (thrown).set (&qfields::classname, qstr::thrown_weapon);
	Ent (thrown).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (thrown).set (&qfields::carry_letgo, p);
	Ent (thrown).set (&qfields::velocity, glm::vec3 (1000.0f, 0.0f, 0.0f));
	float oldThrow = qbi::cvar_hget (G->cvarh_vr_button_throw);
	bi::cvar_set (qstr::vr_button_throw, qstr::n1);
	G->other = Ent (thrown);
	qc::button_touch_any ();
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM), qstr::thrown_weapon_cannot_bypass_key_button);
	p.set (&qfields::items, qk::IT_KEY1);
	G->other = p;
	qc::button_handtouch ();
	// VR_Test_Check(button.state == STATE_UP && !button.items && !(p.items & IT_KEY1), "physical key press consumes the player's key and permanently unlocks ordinary
	qc::VR_Test_Check (float ((E (button)->state == qk::STATE_UP) && !E (button)->items &&
	                          !(float)((int)E (p)->items & (int)qk::IT_KEY1)),
	                   qstr::physical_key_press_consumes_the_player);
	Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
	Ent (button).set (&qfields::nextthink, -1.0f);
	Ent (button).set (&qfields::spawnflags, 40.0f);
	qc::MG_ButtonInit (game::self ());
	p.set (&qfields::items, qk::IT_KEY2);
	G->other = p;
	qc::button_handtouch ();
	qc::VR_Test_Check (float ((E (button)->items == qk::IT_KEY2) && !(float)((int)E (p)->items & (int)qk::IT_KEY2)),
	                   qstr::gold_key_plus_always_required_flag);
	Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
	Ent (button).set (&qfields::nextthink, -1.0f);
	qc::button_handtouch ();
	qc::VR_Test_Check (float (E (button)->state == qk::STATE_BOTTOM), qstr::always_required_button_needs_another_key);
	bi::cvar_set (qstr::vr_button_throw, Str (QI (bi::ftos (oldThrow).bits ())));
	p.set (&qfields::items, oldItems);
	bi::remove (Ent (button));
	bi::remove (Ent (thrown));
	int door = bi::spawn ().ofs ();
	G->self = Ent (door);
	Ent (door).set (&qfields::noise2, qstr::misc_null_wav);
	bi::precache_sound (E (door)->noise2);
	Ent (door).set (&qfields::origin, glm::vec3 (0.0f, 0.0f, 4000.0f));
	Ent (door).set (&qfields::pos1, E (door)->origin + glm::vec3 (100.0f, 0.0f, 0.0f));
	Ent (door).set (&qfields::speed, 50.0f);
	Ent (door).set (&qfields::speed2, 100.0f);
	Ent (door).set (&qfields::cnt, 5.0f);
	qc::door_go_down (game::self ());
	qc::VR_Test_Check (float (qbi::fabs (qbi::vlen (E (door)->velocity) + -100.0f) < 0.00100000005f),
	                   qstr::official_door_speed2_controls_closing);
	Ent (door).set (&qfields::speed2, 0.0f);
	qc::door_go_down (game::self ());
	qc::VR_Test_Check (float (qbi::fabs (qbi::vlen (E (door)->velocity) + -50.0f) < 0.00100000005f),
	                   qstr::official_door_without_speed2_ignores);
	bi::remove (Ent (door));
	int corpse = bi::spawn ().ofs ();
	Ent (corpse).set (&qfields::flags, qk::FL_MONSTER);
	Ent (corpse).set (&qfields::health, 0.0f);
	Ent (corpse).set (&qfields::targetname, qstr::mgtt_cleanup_dead);
	int live = bi::spawn ().ofs ();
	Ent (live).set (&qfields::flags, qk::FL_MONSTER);
	Ent (live).set (&qfields::health, 1.0f);
	Ent (live).set (&qfields::targetname, qstr::mgtt_cleanup_live);
	int cleanup = bi::spawn ().ofs ();
	G->self = Ent (cleanup);
	float oldCoop = G->coop;
	G->coop = 1.0f;
	qc::trigger_cleanup_corpses (game::self ());
	qc::MG_cleanup_corpses_use (game::self ());
	G->coop = oldCoop;
	// VR_Test_Check(!find(world,targetname,"mgtt_cleanup_dead") && find(world,targetname,"mgtt_cleanup_live") == live && p.health > 0,"cooperative corpse cleanup remo
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::mgtt_cleanup_dead).ofs ()) &&
	                          (bi::find (G->world, fld::targetname, qstr::mgtt_cleanup_live).ofs () == live) &&
	                          (E (p)->health > 0.0f)),
	                   qstr::cooperative_corpse_cleanup_removes_dead);
	bi::remove (Ent (live));
	int explosion = bi::spawn ().ofs ();
	G->self = Ent (explosion);
	Ent (explosion).set (&qfields::spawnflags, 1.0f);
	Ent (explosion).set (&qfields::delay, 0.0500000007f);
	Ent (explosion).set (&qfields::target, qstr::mgtt_explosion_sink);
	Ent (explosion).set (&qfields::targetname, qstr::mgtt_explosion);
	qc::MG_T_NewSink (E (explosion)->target);
	qc::trigger_explosion (game::self ());
	G->activator = p;
	qc::MG_trigger_explosion_use ();
	// VR_Test_Check(explosion.takedamage == DAMAGE_NO && explosion.nextthink > time,"official explosion is an activated delayed point effect without Rogue brush behav
	qc::VR_Test_Check (float ((E (explosion)->takedamage == qk::DAMAGE_NO) && (E (explosion)->nextthink > G->time)),
	                   qstr::official_explosion_is_an_activated);
	G->self = Ent (caller);
}

// vr_mg_trigger_test.qc:99
void MG_T_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_Start);
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mgtriggertest);
	if (QCPP_ENOT (p) || !qc::MG_WorldCampaign ())
	{
		bi::dprint (qstr::mgtriggertest_native_campaign_with_a);
		return;
	}
	qc::MG_T_Interactions (Ent (p));
	int manager = bi::spawn ().ofs ();
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	Ent (manager).set (&qfields::think, game::Fn (fnum::MG_T_Finish));
	Ent (manager).set (&qfields::nextthink, G->time + 0.449999988f);
	qc::MG_T_NewSink (qstr::mgtt_repeat_sink);
	qc::MG_T_NewSink (qstr::mgtt_stopped_sink);
	int r = bi::spawn ().ofs ();
	G->self = Ent (r);
	Ent (r).set (&qfields::targetname, qstr::mgtt_repeat);
	Ent (r).set (&qfields::target, qstr::mgtt_repeat_sink);
	Ent (r).set (&qfields::wait, 0.075000003f);
	Ent (r).set (&qfields::pausetime, 0.0250000004f);
	qc::trigger_repeater (game::self ());
	G->activator = Ent (p);
	qc::MG_repeater_use (game::self ());
	qc::VR_Test_Check (float ((E (r)->nextthink >= (G->time + 0.074000001f)) &&
	                          (E (r)->nextthink <= (G->time + 0.101000004f))),
	                   qstr::repeater_schedules_first_interval_with);
	int stopped = bi::spawn ().ofs ();
	G->self = Ent (stopped);
	Ent (stopped).set (&qfields::target, qstr::mgtt_stopped_sink);
	Ent (stopped).set (&qfields::spawnflags, 1.0f);
	qc::trigger_repeater (game::self ());
	qc::MG_repeater_use (game::self ());
	qc::VR_Test_Check (float (!E (stopped)->nextthink && (E (stopped)->think == game::Fn (fnum::SUB_Null))),
	                   qstr::start_on_repeater_toggles_fully_off);
	qc::MG_T_NewSink (qstr::mgtt_delayed_sink);
	qc::MG_T_NewSink (qstr::mgtt_other_sink);
	int source = qc::MG_T_NewRelay (qstr::mgtt_delayed_sink).ofs ();
	G->self = Ent (source);
	Ent (source).set (&qfields::targetname, qstr::mgtt_cancel);
	Ent (source).set (&qfields::delay, 0.100000001f);
	G->activator = Ent (p);
	qc::SUB_UseTargets ();
	Ent (source).set (&qfields::delay, 0.200000003f);
	qc::SUB_UseTargets ();
	qc::VR_Test_Check (float (qc::MG_CountTargets (Ent (source)) == 1.0f), qstr::delayed_source_retains_its_independent);
	int killer = bi::spawn ().ofs ();
	G->self = Ent (killer);
	Ent (killer).set (&qfields::killtarget, qstr::mgtt_cancel);
	qc::SUB_UseTargets ();
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::mgtt_cancel).ofs ())),
	                   qstr::killtarget_cancels_source_plus_every);
	bi::remove (Ent (killer));
	source = qc::MG_T_NewRelay (qstr::mgtt_other_sink).ofs ();
	G->self = Ent (source);
	Ent (source).set (&qfields::delay, 0.100000001f);
	qc::SUB_UseTargets ();
	int counter = bi::spawn ().ofs ();
	G->self = Ent (counter);
	Ent (counter).set (&qfields::count, 2.0f);
	Ent (counter).set (&qfields::delay, 0.119999997f);
	Ent (counter).set (&qfields::spawnflags, 1.0f);
	Ent (counter).set (&qfields::target, qstr::mgtt_timed_sink);
	Ent (counter).set (&qfields::targetname, qstr::mgtt_timed);
	qc::MG_T_NewSink (qstr::mgtt_timed_sink);
	qc::trigger_counter_timed (game::self ());
	qc::MG_counter_timed_use ();
	qc::VR_Test_Check (float ((E (counter)->count == 1.0f) &&
	                          (qbi::fabs ((E (counter)->nextthink - G->time) - 0.119999997f) < 0.00100000005f)),
	                   qstr::timed_counter_schedules_authored);
	int loop = bi::spawn ().ofs ();
	G->self = Ent (loop);
	Ent (loop).set (&qfields::count, 2.0f);
	Ent (loop).set (&qfields::spawnflags, 3.0f);
	Ent (loop).set (&qfields::target, qstr::mgtt_loop_sink);
	int loopsink = qc::MG_T_NewSink (E (loop)->target).ofs ();
	qc::trigger_counter (game::self ());
	qc::MG_counter_use ();
	qc::MG_counter_use ();
	qc::VR_Test_Check (float ((E (loopsink)->cnt == 1.0f) && (E (loop)->count == 2.0f)),
	                   qstr::looping_counter_restores_authored_count);
	int change = bi::spawn ().ofs ();
	int changed = bi::spawn ().ofs ();
	Ent (changed).set (&qfields::targetname, qstr::mgtt_rewire);
	Ent (changed).set (&qfields::target, qstr::old);
	G->self = Ent (change);
	Ent (change).set (&qfields::target, qstr::mgtt_rewire);
	Ent (change).set (&qfields::killtarget, qstr::new_);
	qc::trigger_changetarget (game::self ());
	qc::MG_changetarget_use (game::self ());
	qc::VR_Test_Check (float (QCPP_SEQ (E (changed)->target, qstr::new_) &&
	                          (bi::find (G->world, fld::targetname, qstr::mgtt_rewire).ofs () == changed)),
	                   qstr::changetarget_rewrites_without_removing);
	int dead = bi::spawn ().ofs ();
	Ent (dead).set (&qfields::health, 0.0f);
	Ent (dead).set (&qfields::targetname, qstr::mgtt_fade_dead);
	int alive = bi::spawn ().ofs ();
	Ent (alive).set (&qfields::health, 1.0f);
	Ent (alive).set (&qfields::targetname, qstr::mgtt_fade_alive);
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
	Ent (frozenTarget).set (&qfields::targetname, qstr::mgtt_freeze);
	Ent (frozenTarget).set (&qfields::nextthink, G->time + 1.0f);
	Ent (frozenTarget).set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->self = Ent (freeze);
	Ent (freeze).set (&qfields::target, E (frozenTarget)->targetname);
	qc::trigger_freeze (game::self ());
	qc::MG_SUB_FreezeTargets (game::self ());
	float t0 = E (frozenTarget)->MG_is_frozen;
	float t1 = (t0 != 0.0f) && (E (frozenTarget)->MG_storednextthink == (G->time + 1.0f));
	qc::VR_Test_Check (float (t0 && t1), qstr::freeze_saves_pending_think_time);
	qc::MG_SUB_FreezeTargets (game::self ());
	qc::VR_Test_Check (float (!E (frozenTarget)->MG_is_frozen && (E (frozenTarget)->nextthink == (G->time + 1.0f))),
	                   qstr::freeze_toggle_restores_authored_pending);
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
	                   qstr::quake_feedback_never_forces_head_angles);
	int light_sink = qc::MG_T_NewSink (qstr::mgtt_light_sink).ofs ();
	int endpoint = bi::spawn ().ofs ();
	Ent (endpoint).set (&qfields::targetname, qstr::mgtt_light_end);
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
	qc::VR_Test_Check (float (E (light_sink)->cnt == 9.0f), qstr::lightning_immediate_endpoint_pulses);
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}

// vr_mg_trigger_test.qc:157
void MG_T_MapFinish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapFinish);
	float t1;
	int manager = self.ofs ();
	int counter = bi::find (G->world, fld::targetname, qstr::rune_puz_counter).ofs ();
	qc::VR_Test_Check (float (QCPP_ENOT (counter)), qstr::authored_rune_puzzle_counter_completes);
	float t0 = QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::rune_puz_1).ofs ());
	if (QI (t0))
	{
		t1 = QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::rune_puz_2).ofs ());
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::authored_completion_removes_buttons_and);
	int door = bi::find (G->world, fld::targetname, qstr::rune_puz_unlock).ofs ();
	while (frame.turn ())
	{
		if (door)
		{
			t0 = QCPP_SNE (E (door)->classname, qstr::door);
		}
		t0 = QF (door) && t0;
		if (!QI (t0))
			break;
		door = bi::find (Ent (door), fld::targetname, qstr::rune_puz_unlock).ofs ();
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
	qc::VR_Test_Check (float (t0 && t1), qstr::real_engine_movement_reaches_rune_door);
	int monster = bi::find (G->world, fld::targetname, qstr::rune_puz_unlock).ofs ();
	while (frame.turn ())
	{
		if (monster)
		{
			t0 = QCPP_SNE (E (monster)->classname, qstr::monster_shalrath);
		}
		t0 = QF (monster) && t0;
		if (!QI (t0))
			break;
		monster = bi::find (Ent (monster), fld::targetname, qstr::rune_puz_unlock).ofs ();
	}
	if (monster)
	{
		t0 = !E (monster)->MG_deferred;
	}
	qc::VR_Test_Check (float (QF (monster) && t0), qstr::authored_puzzle_completion_activates);
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::targetname, qstr::spookydoor_open_kill).ofs ())),
	                   qstr::authored_quake_sequence_removes_blocking);
	int rep = bi::find (G->world, fld::targetname, qstr::spookydoor_lightning_repeater).ofs ();
	qc::VR_Test_Check (float (QCPP_ENOT (rep)), qstr::authored_quake_sequence_stops_lightning);
	qc::VR_Test_VerdictPart (qstr::mge5m2);
	bi::remove (Ent (manager));
}

// vr_mg_trigger_test.qc:174
void MG_T_MapSecond ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapSecond);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	int manager = G->self.ofs ();
	int counter = bi::find (G->world, fld::targetname, qstr::rune_puz_counter).ofs ();
	if (counter)
	{
		t0 = E (counter)->count == E (counter)->cnt;
	}
	qc::VR_Test_Check (float (QF (counter) && t0), qstr::authored_rune_puzzle_resets_after_missed);
	int b = bi::find (G->world, fld::targetname, qstr::rune_puz_1).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, qstr::func_button);
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, qstr::rune_puz_1).ofs ();
	}
	G->self = Ent (b);
	G->other = E (manager)->MG_T_actor;
	qc::button_handtouch ();
	b = bi::find (G->world, fld::targetname, qstr::rune_puz_2).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, qstr::func_button);
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, qstr::rune_puz_2).ofs ();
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
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_MapStart);
	if (QI (QCPP_SNE (G->mapname, qstr::mge5m2)))
	{
		bi::dprint (qstr::mgtriggertest_authored_test_needs_mge5m2);
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mgtriggertest);
	G->MG_T_started = G->time;
	int manager = bi::spawn ().ofs ();
	Ent (manager).set (&qfields::MG_T_actor, Ent (p));
	Ent (manager).set (&qfields::think, game::Fn (fnum::MG_T_MapSecond));
	Ent (manager).set (&qfields::nextthink, G->time + 3.20000005f);
	int teleport = bi::find (G->world, fld::targetname, qstr::voidtele).ofs ();
	qc::MG_T_Fire (qstr::pickup_rune, Ent (p));
	qc::VR_Test_Check (float (QCPP_SEQ (E (teleport)->target, qstr::voidsave_2)), qstr::authored_rune_pickup_rewires_safety);
	qc::MG_T_Fire (qstr::trigger_1, Ent (p));
	float t0 = E (teleport)->target.bits ();
	qc::VR_Test_Check (float (QCPP_SEQ (QI (t0), qstr::voidsave_3)), qstr::authored_progression_advances_safety);
	int d = bi::find (G->world, fld::targetname, qstr::spookydoor_open).ofs ();
	if (d)
	{
		t0 = qbi::fabs (qbi::vlen (E (d)->pos2 - E (d)->pos1) + -60.0f) < 0.00999999978f;
	}
	qc::VR_Test_Check (float (QF (d) && t0), qstr::authored_movedir_is_exact_door_delta);
	int b = bi::find (G->world, fld::targetname, qstr::rune_puz_1).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QCPP_SNE (E (b)->classname, qstr::func_button);
		}
		t0 = QF (b) && t0;
		if (!QI (t0))
			break;
		b = bi::find (Ent (b), fld::targetname, qstr::rune_puz_1).ofs ();
	}
	G->self = Ent (b);
	G->other = Ent (p);
	qc::button_handtouch ();
	qc::MG_T_Fire (qstr::spookydoor, Ent (p));
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}

// vr_mg_trigger_test.qc:203
void MG_T_LightningDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_LightningDamage);
	int caller = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mgtriggertest);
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
		bi::dprint (qstr::mgtriggertest_damage_test_needs_a_clear);
		return;
	}
	int dummy = bi::spawn ().ofs ();
	Ent (dummy).set (&qfields::classname, qstr::mgtt_damage_dummy);
	Ent (dummy).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (dummy).set (&qfields::health, 100.0f);
	Ent (dummy).set (&qfields::takedamage, qk::DAMAGE_YES);
	Ent (dummy).set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	bi::setsize (Ent (dummy), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
	bi::setorigin (Ent (dummy), startpos + (raydir * 64.0f));
	int endpoint = bi::spawn ().ofs ();
	Ent (endpoint).set (&qfields::targetname, qstr::mgtt_damage_end);
	bi::setorigin (Ent (endpoint), startpos + (raydir * 128.0f));
	int bolt = bi::spawn ().ofs ();
	G->self = Ent (bolt);
	Ent (bolt).set (&qfields::target, E (endpoint)->targetname);
	bi::setorigin (Ent (bolt), startpos);
	qc::trigger_lightning (game::self ());
	Ent (bolt).set (&qfields::dmg, 10.0f);
	G->activator = Ent (p);
	qc::MG_play_lightning ();
	qc::VR_Test_Check (float (E (dummy)->health == 90.0f), qstr::lightning_applies_authored_damage);
	Ent (bolt).set (&qfields::spawnflags, 2.0f);
	qc::MG_play_lightning ();
	qc::VR_Test_Check (float (E (dummy)->health == 80.0f), qstr::backwards_lightning_trace_applies_the);
	Ent (dummy).set (&qfields::wetsuit_finished, G->time + 1.0f);
	qc::MG_play_lightning ();
	qc::VR_Test_Check (float (E (dummy)->health == 80.0f), qstr::lightning_respects_native_wetsuit);
	bi::remove (Ent (dummy));
	bi::remove (Ent (endpoint));
	bi::remove (Ent (bolt));
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	qc::VR_Test_VerdictPart (qstr::damage);
}

// vr_mg_trigger_test.qc:229
void MG_T_RetargetGate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_T_RetargetGate);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	int caller = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int gate = bi::find (G->world, fld::classname, qstr::trigger_teleport).ofs ();
	while (frame.turn ())
	{
		if (gate)
		{
			t0 = !bi::portal_handles (Ent (gate), Ent (p));
		}
		t0 = QF (gate) && t0;
		if (!QI (t0))
			break;
		gate = bi::find (Ent (gate), fld::classname, qstr::trigger_teleport).ofs ();
	}
	if (!gate)
	{
		bi::dprint (qstr::mgtriggertest_retarget_test_needs_a);
		return;
	}
	int olddest = bi::find (G->world, fld::targetname, E (gate)->target).ofs ();
	int dest = bi::spawn ().ofs ();
	G->self = Ent (dest);
	Ent (dest).set (&qfields::targetname, qstr::mgtt_gate_destination);
	Ent (dest).set (&qfields::origin, E (olddest)->origin + glm::vec3 (128.0f, 64.0f, -27.0f));
	Ent (dest).set (&qfields::angles, E (olddest)->mangle);
	qc::info_teleport_destination (game::self ());
	Ent (gate).set (&qfields::targetname, qstr::mgtt_cached_gate);
	Ent (gate).set (&qfields::spawnflags, (float)((int)E (gate)->spawnflags | (int)4.0f));
	int change = bi::spawn ().ofs ();
	G->self = Ent (change);
	Ent (change).set (&qfields::target, E (gate)->targetname);
	Ent (change).set (&qfields::killtarget, E (dest)->targetname);
	qc::trigger_changetarget (game::self ());
	qc::MG_changetarget_use (game::self ());
	float carries = bi::portal_handles (Ent (gate), Ent (p));
	bi::dprint (bi::sprintf (qstr::mgtriggertest_retarget_cached_gate,
	                         carries,
	                         E (dest)->origin.x,
	                         E (dest)->origin.y,
	                         E (dest)->origin.z));
	bi::remove (Ent (change));
	G->self = Ent (caller);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	bi::localcmd (qstr::vr_portals_info_nl);
}

// vr_mg_trigger_test.qc:247
void MG_TriggerTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TriggerTestFrame);
	float request = qbi::cvar_hget (G->cvarh_vr_mg_trigger_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_mg_trigger_test, qstr::n0);
	if (!QI (qc::MG_WorldCampaign ()))
	{
		bi::dprint (qstr::mgtriggertest_select_a_native_campaign);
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
