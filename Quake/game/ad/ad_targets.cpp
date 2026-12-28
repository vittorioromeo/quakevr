// ad_targets.cpp -- the game code of QuakeC's ad/ad_targets.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_targets.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int ad_attack_finished = 3034;
constexpr int targetname = 91;
constexpr int style = 461;
constexpr int ad_pos3_x = 3075;
constexpr int ad_pos3_y = 3076;
constexpr int ad_pos3_z = 3077;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_trigger_relay_fire = 10928;
constexpr int ad_trigger_relay_use = 10929;
constexpr int ad_trigger_relay_off = 10930;
constexpr int ad_trigger_relay_reset = 10931;
constexpr int ad_trigger_relay = 10932;
constexpr int ad_trigger_counter_updateno = 10933;
constexpr int ad_trigger_counter_reset = 10934;
constexpr int ad_trigger_counter_use = 10935;
constexpr int ad_trigger_counter_delay = 10936;
constexpr int ad_trigger_counter_setup = 10937;
constexpr int ad_trigger_counter = 10938;
constexpr int ad_trigger_timer_updateno = 10939;
constexpr int ad_trigger_timer_think = 10940;
constexpr int ad_trigger_timer_use = 10941;
constexpr int ad_trigger_timer_delay = 10942;
constexpr int ad_trigger_timer_off = 10943;
constexpr int ad_trigger_timer_on = 10944;
constexpr int ad_trigger_timer_setup = 10945;
constexpr int ad_trigger_timer = 10946;
constexpr int ad_trigger_engine_fire = 10947;
constexpr int ad_trigger_engine_use = 10948;
constexpr int ad_trigger_engine = 10949;
constexpr int ad_trigger_playerparticles_use = 10950;
constexpr int ad_trigger_playerparticles_off = 10951;
constexpr int ad_trigger_playerparticles = 10952;
constexpr int ad_trigger_lightstyle_use = 10953;
constexpr int ad_trigger_lightstyle_setup = 10954;
constexpr int ad_trigger_lightstyle = 10955;
constexpr int ad_trigger_clientmsg_use = 10956;
constexpr int ad_trigger_clientmsg = 10957;
constexpr int ad_trigger_cdtrack_change = 10958;
constexpr int ad_trigger_cdtrack_use = 10959;
constexpr int ad_trigger_cdtrack = 10960;
constexpr int ad_trigger_skybox_change = 10961;
constexpr int ad_trigger_skybox_use = 10962;
constexpr int ad_trigger_skybox = 10963;
constexpr int ad_trigger_itemrespawnupd_use = 10964;
constexpr int ad_trigger_itemrespawnupd = 10965;
constexpr int ad_trigger_monstermovespeed_use = 10966;
constexpr int ad_trigger_monstermovespeed = 10967;
constexpr int ad_trigger_monsterkill_use = 10968;
constexpr int ad_trigger_monsterkill = 10969;
constexpr int ad_trigger_monsterattack_use = 10970;
constexpr int ad_trigger_monsterattack = 10971;
constexpr int ad_trig_explode_fire = 10972;
constexpr int ad_trig_explode_use = 10973;
constexpr int ad_trigger_explode = 10974;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm default_trigger_message_nl {68356}; // "Default Trigger Message!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm event_times_out_of_sync_nl {68342}; // "....... Event times out of sync!\n"
constexpr game::StrImm fte_sv_pointparticles {67286}; // "FTE_SV_POINTPARTICLES"
constexpr game::StrImm invalid_target_entity_nl {68351}; // "......... invalid target entity!\n"
constexpr game::StrImm light_style {68348}; // "......... light style ("
constexpr game::StrImm more_to_go {68338}; // " more to go..."
constexpr game::StrImm n1st_event_not_defined_nl {68341}; // "....... 1st event not defined!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm not_designed_to_work_on_bosses {68365}; // ".......... Not designed to work on bosses!\n"
constexpr game::StrImm only {68337}; // "Only "
constexpr game::StrImm only_1_more_to_go {56852}; // "Only 1 more to go..."
constexpr game::StrImm only_2_more_to_go {56851}; // "Only 2 more to go..."
constexpr game::StrImm only_3_more_to_go {56850}; // "Only 3 more to go..."
constexpr game::StrImm out_of_range_nl {68255}; // ") out of range!\n"
constexpr game::StrImm particle_name_missing_nl {68345}; // "............... particle name missing!\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm remap {68346}; // "......... remap ("
constexpr game::StrImm remap_and_style_are_the_same {68352}; // "......... remap and style are the same!\n"
constexpr game::StrImm remap_or_string_missing_nl {68354}; // "......... remap or string missing!\n"
constexpr game::StrImm remap_style {68349}; // "......... remap style ("
constexpr game::StrImm sequence_completed {56853}; // "Sequence completed!"
constexpr game::StrImm sky {68358}; // "sky "
constexpr game::StrImm sky_2 {68360}; // "Sky"
constexpr game::StrImm string {68253}; // ") string ("
constexpr game::StrImm style {68347}; // "......... style ("
constexpr game::StrImm target_missing_nl {68362}; // "............ target missing!\n"
constexpr game::StrImm target_missing_nl_2 {68364}; // "............. target missing!\n"
constexpr game::StrImm target_missing_nl_3 {68367}; // ".......... target missing!\n"
constexpr game::StrImm target_missing_nl_4 {68369}; // "............ target missing!\n"
constexpr game::StrImm target_not_valid_switch_light_nl {68350}; // "......... target not valid switch light!\n"
constexpr game::StrImm targetname_missing_nl {68336}; // "............ targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_10 {68361}; // "............ targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_11 {68363}; // "............. targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_12 {68366}; // ".......... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_13 {68368}; // "............ targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_14 {68370}; // ".......... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_2 {68339}; // "......... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_3 {68340}; // "....... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_4 {68343}; // ".......... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_5 {68344}; // "............... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_6 {68353}; // "......... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_7 {68355}; // ".......... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_8 {68357}; // "......... targetname missing!\n"
constexpr game::StrImm targetname_missing_nl_9 {68359}; // "............. targetname missing!\n"
constexpr game::StrImm there_are_more_to_go {56849}; // "There are more to go..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_targets.qc:74
void ad_trigger_relay_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_REPEATTARGET) != 0.0f)
	{
		if (!QI (self->lefty))
		{
			if ((self->ad_endstate > 0.0f) && (self->state != self->ad_endstate))
			{
				self.set (&qfields::state, self->ad_endstate);
				if (self->state == qk::ad_TRIG_RELAYSW1)
				{
					qc::sound (G->self, qk::CHAN_BODY, self->noise1, self->volume, qk::ATTN_NORM);
					self.set (&qfields::target, self->noise3);
				}
				else
				{
					qc::sound (G->self, qk::CHAN_BODY, self->noise2, self->volume, qk::ATTN_NORM);
					self.set (&qfields::target, self->noise4);
				}
				if (QI (QCPP_SNE (self->target, qstr::empty)))
				{
					qc::ad_trigger_strs (self->target, G->self);
				}
			}
			self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
			return;
		}
		if (self->state == qk::ad_TRIG_RELAYSW1)
		{
			self.set (&qfields::nextthink, (G->time + self->wait) + (qbi::random () * self->delay));
			qc::sound (G->self, qk::CHAN_BODY, self->noise1, self->volume, qk::ATTN_NORM);
		}
		else
		{
			self.set (&qfields::nextthink, (G->time + self->ad_wait2) + (qbi::random () * self->ad_delay2));
			qc::sound (G->self, qk::CHAN_BODY, self->noise2, self->volume, qk::ATTN_NORM);
		}
		self.set (&qfields::think, game::Fn (fnum::ad_trigger_relay_fire));
	}
	else
	{
		if (self->wait < 0.0f)
		{
			self.set (&qfields::ad_attack_finished, G->time + qk::ad_LARGE_TIMER);
		}
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::sound (G->self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_RANDOMTARGET) != 0.0f)
	{
		if (qbi::random () < self->waitmin)
		{
			self.set (&qfields::target, self->noise3);
		}
		else
		{
			self.set (&qfields::target, self->noise4);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TOGGLETARGET) != 0.0f)
	{
		if (self->state == qk::ad_TRIG_RELAYSW1)
		{
			self.set (&qfields::target, self->noise3);
			self.set (&qfields::state, qk::ad_TRIG_RELAYSW2);
		}
		else
		{
			self.set (&qfields::target, self->noise4);
			self.set (&qfields::state, qk::ad_TRIG_RELAYSW1);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_REPEATTARGET) != 0.0f)
	{
		if (!QI (QCPP_SNE (self->target, qstr::empty)))
		{
			return;
		}
		qc::ad_trigger_strs (self->target, G->self);
		return;
	}
	qc::ad_SUB_UseTargets ();
}

// ad/ad_targets.qc:162
void ad_trigger_relay_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_use);
	const Ent self = game::self ();
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_REPEATTARGET) != 0.0f)
	{
		if (self->lefty != 0.0f)
		{
			self.set (&qfields::lefty, 0.0f);
		}
		else
		{
			self.set (&qfields::lefty, 1.0f);
		}
	}
	qc::ad_trigger_relay_fire ();
}

// ad/ad_targets.qc:174
void ad_trigger_relay_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::lefty, 0.0f);
	qc::sound (self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
}

// ad/ad_targets.qc:184
void ad_trigger_relay_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_reset);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_TRIG_RELAYSW1);
	self.set (&qfields::ad_attack_finished, 0.0f);
	self.set (&qfields::lefty, 0.0f);
}

// ad/ad_targets.qc:193
void ad_trigger_relay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay);
	// Class type
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGRELAY);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (game::self ()) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (game::self ()) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (E (G->self)->targetname, qstr::empty) &&
	    !(float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_REPEATTARGET))
	{
		bi::dprint (qstr::targetname_missing_nl);
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	qc::ad_trigger_bmodel_sounds (game::self ());
	if (E (G->self)->state == qk::ad_TRIG_RELAYSW2)
	{
		game::self ().set (&qfields::state, qk::ad_TRIG_RELAYSW2);
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_TRIG_RELAYSW1);
	}
	if (E (G->self)->ad_endstate < qk::ad_TRIG_RELAYSW1)
	{
		game::self ().set (&qfields::ad_endstate, 0.0f);
	}
	if (E (G->self)->ad_endstate > qk::ad_TRIG_RELAYSW2)
	{
		game::self ().set (&qfields::ad_endstate, qk::ad_TRIG_RELAYSW2);
	}
	if (E (G->self)->delay <= 0.0f)
	{
		game::self ().set (&qfields::delay, 0.0f);
	}
	if (E (G->self)->cnt > 0.0f)
	{
		game::self ().set (&qfields::delay, E (G->self)->delay + (qbi::random () * E (G->self)->cnt));
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_REPEATTARGET) != 0.0f)
	{
		game::self ().set (&qfields::lefty, 0.0f);
		game::self ().set (&qfields::ad_nodebuginfo, 1.0f);
		if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
		{
			game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		if (QCPP_SEQ (E (G->self)->noise2, qstr::empty))
		{
			game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		}
		bi::precache_sound (E (G->self)->noise1);
		bi::precache_sound (E (G->self)->noise2);
		if (E (G->self)->wait < 0.0f)
		{
			game::self ().set (&qfields::wait, 0.0f);
		}
		if (E (G->self)->ad_wait2 <= 0.0f)
		{
			game::self ().set (&qfields::ad_wait2, E (G->self)->wait);
		}
		if (E (G->self)->ad_delay2 <= 0.0f)
		{
			game::self ().set (&qfields::ad_delay2, E (G->self)->delay);
		}
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_RANDOMTARGET));
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_TOGGLETARGET));
	}
	int t0 = QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_RANDOMTARGET));
	float t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TOGGLETARGET);
	}
	if (QF (t0) || t1)
	{
		if ((E (G->self)->waitmin <= 0.0f) || (E (G->self)->waitmin >= 1.0f))
		{
			game::self ().set (&qfields::waitmin, 0.5f);
		}
		game::self ().set (&qfields::noise4, qstr::empty);
		game::self ().set (&qfields::noise3, qstr::empty);
		if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
		{
			game::self ().set (&qfields::noise3, E (G->self)->target);
		}
		if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
		{
			game::self ().set (&qfields::noise4, E (G->self)->ad_target2);
		}
		else
		{
			game::self ().set (&qfields::noise4, E (G->self)->noise3);
		}
		game::self ().set (&qfields::ad_target2, qstr::empty);
		game::self ().set (&qfields::target, qstr::empty);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_relay_use));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_relay_off));
	game::self ().set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trigger_relay_reset));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_RELAYSTARTDIS) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_REPEATTARGET) &&
	    QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		QCALLD (E (G->self)->ad_estate_use);
		return;
	}
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:307
void ad_trigger_counter_updateno ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_updateno);
	if (QCPP_SEQ (E (G->self)->ad_counttarget, qstr::empty))
	{
		return;
	}
	if (E (G->self)->lip >= 0.0f)
	{
		game::self ().set (&qfields::ad_targetnumber, E (G->self)->height - E (G->self)->count);
	}
	else
	{
		game::self ().set (&qfields::ad_targetnumber, E (G->self)->count);
	}
	int ad_tdfind = bi::find (G->world, fld::targetname, E (G->self)->ad_counttarget).ofs ();
	if (E (ad_tdfind)->ad_classtype == qk::ad_CT_TARGETNUMBER)
	{
		int ad_tself = G->self.ofs ();
		int ad_tother = G->other.ofs ();
		G->self = Ent (ad_tdfind);
		G->other = Ent (ad_tself);
		QCALLD (E (G->self)->use);
		G->self = Ent (ad_tself);
		G->other = Ent (ad_tother);
	}
}

// ad/ad_targets.qc:325
void ad_trigger_counter_reset (Ent self)
{
	const FnFrame frame (fnum::ad_trigger_counter_reset);
	self.set (&qfields::count, self->height);
}

// ad/ad_targets.qc:332
void ad_trigger_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_use);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (self->ad_startmsg, qstr::empty)))
	{
		qc::ad_centerprint (G->ad_activator, self->ad_startmsg);
		self.set (&qfields::ad_startmsg, qstr::empty);
		self.set (&qfields::nextthink, G->time + self->wait);
		self.set (&qfields::think, self->ad_estate_use);
		return;
	}
	self.set (&qfields::count, self->count - 1.0f);
	if (self->count < 0.0f)
	{
		return;
	}
	qc::ad_trigger_counter_updateno ();
	if (self->count > 0.0f)
	{
		if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT) &&
		    !(float)((int)self->spawnflags & (int)qk::ad_TRIG_COUNTNOMESSAGE))
		{
			if (self->count >= 4.0f)
			{
				if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_COUNTEXACTNO) != 0.0f)
				{
					qc::ad_centerprint3 (G->ad_activator, qstr::only, Str (QI (bi::ftos (self->count).bits ())), qstr::more_to_go);
					return;
				}
				qc::ad_centerprint (G->ad_activator, qstr::there_are_more_to_go);
				return;
			}
			if (self->count == 3.0f)
			{
				qc::ad_centerprint (G->ad_activator, qstr::only_3_more_to_go);
				return;
			}
			if (self->count == 2.0f)
			{
				qc::ad_centerprint (G->ad_activator, qstr::only_2_more_to_go);
				return;
			}
			qc::ad_centerprint (G->ad_activator, qstr::only_1_more_to_go);
		}
		return;
	}
	if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
		{
			qc::ad_centerprint (G->ad_activator, self->ad_message2);
		}
		else if (!QI ((float)((int)self->spawnflags & (int)qk::ad_TRIG_COUNTNOMESSAGE)))
		{
			qc::ad_centerprint (G->ad_activator, qstr::sequence_completed);
		}
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::enemy, G->ad_activator);
	qc::ad_SUB_UseTargets ();
}

// ad/ad_targets.qc:386
void ad_trigger_counter_delay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_delay);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_ENT_STARTOFF);
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_counter_use));
}

// ad/ad_targets.qc:399
void ad_trigger_counter_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_setup);
	qc::ad_trigger_counter_updateno ();
}

// ad/ad_targets.qc:406
void ad_trigger_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGCOUNT);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_2);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (self);
	// default count
	if (!QI (self->count))
	{
		self.set (&qfields::count, 2.0f);
	}
	// Save for later, reset
	self.set (&qfields::height, self->count);
	// Default pre-message time
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 2.0f);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trigger_counter_reset));
	if (!QI (self->ad_estate))
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_COUNTSTARTDIS) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_counter_delay));
	}
	else
	{
		self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_counter_use));
	}
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_counter_setup));
	self.set (&qfields::nextthink, (G->time + 0.5f) + qbi::random ());
}

// ad/ad_targets.qc:470
void ad_trigger_timer_updateno (float ad_tvalue, Str ad_tdstr)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_updateno);
	if (QCPP_SEQ (ad_tdstr, qstr::empty))
	{
		return;
	}
	game::self ().set (&qfields::ad_targetnumber, ad_tvalue);
	int ad_tdfind = bi::find (G->world, fld::targetname, ad_tdstr).ofs ();
	if (E (ad_tdfind)->ad_classtype == qk::ad_CT_TARGETNUMBER)
	{
		int ad_tself = G->self.ofs ();
		int ad_tother = G->other.ofs ();
		G->self = Ent (ad_tdfind);
		G->other = Ent (ad_tself);
		QCALLD (E (G->self)->use);
		G->self = Ent (ad_tself);
		G->other = Ent (ad_tother);
	}
}

// ad/ad_targets.qc:486
void ad_trigger_timer_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_think);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time - self->count);
	qc::ad_trigger_timer_updateno (self->ad_attack_finished, self->ad_timertarget);
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_timer_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_targets.qc:499
void ad_trigger_timer_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_use);
	const Ent self = game::self ();
	if (self->ad_meleetimer > G->time)
	{
		self.set (&qfields::ad_meleeattack, 1.0f);
		return;
	}
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		self.set (&qfields::state, qk::ad_STATE_ON);
		self.set (&qfields::count, G->time);
		self.set (&qfields::ad_attack_finished, 0.0f);
		if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			self.set (&qfields::owner, G->ad_activator);
		}
		else
		{
			self.set (&qfields::owner, G->ad_client_ent);
		}
		if (QI (QCPP_SNE (self->ad_startmsg, qstr::empty)))
		{
			qc::ad_centerprint (self->owner, self->ad_startmsg);
		}
		if (!QI (QCPP_SNE (self->ad_timertarget, qstr::empty)))
		{
			return;
		}
		qc::ad_trigger_timer_think ();
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_OFF);
	QSETF (G->self, fld::ad_attack_finished, 516419, G->time - self->count);
	qc::ad_trigger_timer_updateno (self->ad_attack_finished, self->ad_timertarget);
	if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::owner, G->ad_activator);
	}
	else
	{
		self.set (&qfields::owner, G->ad_client_ent);
	}
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		qc::ad_centerprint (self->owner, self->message);
	}
	if ((self->waitmin > 0.0f) && (self->ad_attack_finished <= self->waitmin))
	{
		qc::ad_trigger_strs (self->target, self->owner);
		return;
	}
	if ((self->ad_waitmin2 > 0.0f) && (self->ad_attack_finished <= self->ad_waitmin2))
	{
		qc::ad_trigger_strs (self->ad_target2, self->owner);
		return;
	}
	if ((self->ad_waitmin3 > 0.0f) && (self->ad_attack_finished <= self->ad_waitmin3))
	{
		qc::ad_trigger_strs (self->ad_target3, self->owner);
	}
}

// ad/ad_targets.qc:542
void ad_trigger_timer_delay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_delay);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_ENT_STARTOFF);
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_timer_use));
}

// ad/ad_targets.qc:555
void ad_trigger_timer_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_off);
	const Ent self = game::self ();
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	qc::ad_trigger_timer_updateno (0.0f, self->ad_timertarget);
}

// ad/ad_targets.qc:564
void ad_trigger_timer_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_on);
	const Ent self = game::self ();
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	qc::ad_trigger_timer_updateno (0.0f, self->ad_timertarget);
}

// ad/ad_targets.qc:573
void ad_trigger_timer_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_setup);
	const Ent self = game::self ();
	self.set (&qfields::ad_meleetimer, 0.0f);
	qc::ad_trigger_timer_updateno (self->waitmin, self->noise);
	qc::ad_trigger_timer_updateno (self->ad_waitmin2, self->noise2);
	qc::ad_trigger_timer_updateno (self->ad_waitmin3, self->noise3);
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_trigger_timer_use ();
	}
}

// ad/ad_targets.qc:586
void ad_trigger_timer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGTIMER);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_3);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::n1st_event_not_defined_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	if (((self->ad_waitmin2 > 0.0f) && (self->ad_waitmin2 <= self->waitmin)) ||
	    (self->ad_waitmin3 > 0.0f && self->ad_waitmin3 <= self->waitmin) ||
	    (self->ad_waitmin3 > 0.0f && self->ad_waitmin3 <= self->ad_waitmin2))
	{
		bi::dprint (qstr::event_times_out_of_sync_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_OFF);
	self.set (&qfields::ad_nodebuginfo, 1.0f);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_COUNTSTARTDIS) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	}
	else
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_timer_delay));
	}
	else
	{
		self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_timer_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_trigger_timer_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_timer_off));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trigger_timer_on));
	if (self->ad_spawndelay < 0.100000001f)
	{
		self.set (&qfields::ad_spawndelay, 0.5f);
	}
	self.set (&qfields::ad_meleetimer, G->time + self->ad_spawndelay);
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_timer_setup));
	self.set (&qfields::nextthink, self->ad_meleetimer);
}

// ad/ad_targets.qc:669
void ad_trigger_engine_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_engine_fire);
	const Ent self = game::self ();
	self.set (&qfields::aflag, 0.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_ENGFITZ) && (G->ad_engine == qk::ad_ENG_FITZ))
	{
		self.set (&qfields::aflag, 1.0f);
	}
	else
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_ENGDP) && (G->ad_engine == qk::ad_ENG_DPEXT))
		{
			self.set (&qfields::aflag, 1.0f);
		}
		else
		{
			if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_ENGFTE) && (G->ad_engine == qk::ad_ENG_DPEXT))
			{
				if (bi::ad_checkextension (qstr::fte_sv_pointparticles.id ()) != 0.0f)
				{
					self.set (&qfields::aflag, 1.0f);
				}
			}
		}
	}
	if (self->aflag == 1.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_ENGRAIN) && (!G->ad_ext_dprain))
		{
			self.set (&qfields::aflag, 0.0f);
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_ENGSNOW) && (!G->ad_ext_dpsnow))
		{
			self.set (&qfields::aflag, 0.0f);
		}
		// if (self.spawnflags & (ad_TRIG_ENGRAIN | ad_TRIG_ENGSNOW)) {
		if ((float)((int)self->spawnflags & (int)48.0f) != 0.0f)
		{
			if (qc::ad_query_weathersystem () == 0.0f)
			{
				self.set (&qfields::aflag, 0.0f);
			}
		}
		if (self->aflag == 1.0f)
		{
			if (self->wait < 0.0f)
			{
				self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
				self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
			}
			else
			{
				self.set (&qfields::ad_attack_finished, G->time + self->waitmin);
			}
			if (QI (QCPP_SNE (self->target, qstr::empty)))
			{
				qc::ad_trigger_strs (self->target, self->ad_bmodel_act);
			}
		}
	}
}

// ad/ad_targets.qc:711
void ad_trigger_engine_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_engine_use);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (self->delay > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_trigger_engine_fire));
		self.set (&qfields::nextthink, G->time + self->delay);
		return;
	}
	qc::ad_trigger_engine_fire ();
}

// ad/ad_targets.qc:725
void ad_trigger_engine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_engine);
	self.set (&qfields::ad_classtype, qk::ad_CR_TRIGENG);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_4);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_engine_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:765
void ad_trigger_playerparticles_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_playerparticles_use);
	const Ent self = game::self ();
	float t0;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI (G->ad_ext_ftepart))
	{
		return;
	}
	self.set (&qfields::enemy, G->other);
	if (!E (self->enemy)->ad_entattachment)
	{
		t0 = self->enemy.bits ();
		bi::spawn ();
		Ent (QI (t0)).set (&qfields::ad_entattachment, Ent (I (OFS_RETURN)));
		Ent (E (self->enemy)->ad_entattachment).set (&qfields::owner, G->self);
		Ent (E (self->enemy)->ad_entattachment).set (&qfields::solid, qk::SOLID_NOT);
		Ent (E (self->enemy)->ad_entattachment).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		Ent (E (self->enemy)->ad_entattachment).set (&qfields::mdl, game::Str (G->ad_MODEL_EMPTY));
		bi::setmodel (E (self->enemy)->ad_entattachment, E (E (self->enemy)->ad_entattachment)->mdl);
		bi::setorigin (E (self->enemy)->ad_entattachment, E (self->enemy)->origin);
		bi::setsize (E (self->enemy)->ad_entattachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	if ((self->state == 1.0f) || (E (self->enemy)->ad_entactive == 0.0f))
	{
		self->enemy.set (&qfields::ad_entactive, 1.0f);
		Ent (E (self->enemy)->ad_entattachment).set (&qfields::angles, self->mangle);
		Ent (E (self->enemy)->ad_entattachment).set (&qfields::noise, self->noise);
		t0 = E (self->enemy)->ad_entattachment.bits ();
		bi::particleeffectnum (self->noise);
		Ent (QI (t0)).set (&qfields::ad_emiteffectnum, F (OFS_RETURN));
	}
	else
	{
		self->enemy.set (&qfields::ad_entactive, 0.0f);
		t0 = self->ad_entattachment.bits ();
		bi::particleeffectnum (qstr::empty);
		Ent (QI (t0)).set (&qfields::ad_emiteffectnum, F (OFS_RETURN));
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		qc::ad_trigger_strs (self->target, self->enemy);
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_targets.qc:818
void ad_trigger_playerparticles_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_playerparticles_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (!QI (G->ad_ext_ftepart))
	{
		return;
	}
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self->enemy.set (&qfields::ad_entactive, 0.0f);
		if (E (self->enemy)->ad_entattachment)
		{
			int t0 = E (self->enemy)->ad_entattachment.ofs ();
			Ent (t0).set (&qfields::ad_emiteffectnum, bi::particleeffectnum (qstr::empty));
		}
	}
}

// ad/ad_targets.qc:833
void ad_trigger_playerparticles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_playerparticles);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGPLAYPART);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (!QI (G->ad_ext_ftepart))
	{
		return;
	}
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_5);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::dprint (qstr::particle_name_missing_nl);
		bi::remove (self);
		return;
	}
	if (bi::ad_checkextension (qstr::fte_sv_pointparticles.id ()) != 0.0f)
	{
		bi::particleeffectnum (self->noise);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_playerparticles_use));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_playerparticles_off));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:889
void ad_trigger_lightstyle_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_lightstyle_use);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if ((self->ad_customstyle_remap > 0.0f) && (self->style > 0.0f))
	{
		self.set (&qfields::ad_customstyle_string,
		          game::Str (game::at (G->ad_light_style_str, self->ad_customstyle_remap)));
		bi::dprint (qstr::remap);
		bi::dprint (bi::ftos (self->ad_customstyle_remap));
		bi::dprint (qstr::string);
		bi::dprint (self->ad_customstyle_string);
		bi::dprint (qstr::nl);
	}
	if (QI (QCPP_SNE (self->ad_customstyle_string, qstr::empty)))
	{
		float t0 = self->ad_customstyle_string.bits ();
		game::ref (G->ad_light_style_str, self->style) = QI (t0);
		if ((self->ad_customstyle_update == 0.0f) ||
		    ((self->ad_customstyle_update == 2.0f) && (E (self->enemy)->ad_estate == qk::ad_ESTATE_ON)))
		{
			bi::lightstyle (self->style, self->ad_customstyle_string);
		}
		bi::dprint (qstr::style);
		bi::dprint (bi::ftos (self->style));
		bi::dprint (qstr::string);
		bi::dprint (self->ad_customstyle_string);
		bi::dprint (qstr::nl);
	}
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->other);
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_targets.qc:929
void ad_trigger_lightstyle_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_lightstyle_setup);
	if ((self->style < 0.0f) || (self->style >= qk::ad_LIGHT_MAXLIGHTSTYLE))
	{
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::dprint (qstr::light_style);
		bi::dprint (bi::ftos (self->style));
		bi::dprint (qstr::out_of_range_nl);
		bi::remove (self);
		return;
	}
	if ((self->ad_customstyle_remap < 0.0f) || (self->ad_customstyle_remap >= qk::ad_LIGHT_MAXLIGHTSTYLE))
	{
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::dprint (qstr::remap_style);
		bi::dprint (bi::ftos (self->ad_customstyle_remap));
		bi::dprint (qstr::out_of_range_nl);
		bi::remove (self);
		return;
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
		if (self->enemy)
		{
			if (QCPP_SNE (E (self->enemy)->targetname, qstr::empty) && (E (self->enemy)->style >= 0.0f) &&
			    (E (self->enemy)->style < qk::ad_LIGHT_MAXLIGHTSTYLE))
			{
				QSETF (self, fld::style, 517124, E (self->enemy)->style);
			}
			else
			{
				bi::dprint (qstr::target_not_valid_switch_light_nl);
				self.set (&qfields::enemy, G->world);
			}
		}
		else
		{
			bi::dprint (qstr::invalid_target_entity_nl);
		}
	}
	else
	{
		self.set (&qfields::enemy, G->world);
	}
	if (self->ad_customstyle_remap > 0.0f && self->ad_customstyle_remap == self->style)
	{
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::dprint (qstr::remap_and_style_are_the_same);
		bi::remove (self);
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_lightstyle_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:984
void ad_trigger_lightstyle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_lightstyle);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGLIGHTSTYLE);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_6);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if ((self->ad_customstyle_remap < 1.0f) && QCPP_SEQ (self->ad_customstyle_string, qstr::empty))
	{
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::dprint (qstr::remap_or_string_missing_nl);
		bi::remove (self);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_lightstyle_setup));
	self.set (&qfields::nextthink, G->time + 0.5f);
}

// ad/ad_targets.qc:1026
void ad_trigger_clientmsg_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_clientmsg_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// msg_entity = self; (the message is everyone's)
	qc::WriteByte (to::everyone (), qk::ad_SVC_CENTERPRINT);
	qc::WriteString (to::everyone (), self->message);
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_targets.qc:1040
void ad_trigger_clientmsg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_clientmsg);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGCLMSG);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_7);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 4.0f);
	}
	qc::ad_trigger_bmodel_sounds (self);
	if (QCPP_SEQ (self->message, qstr::empty))
	{
		self.set (&qfields::message, qstr::default_trigger_message_nl);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_clientmsg_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:1080
void ad_trigger_cdtrack_change (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_cdtrack_change);
	// msg_entity = self; (the message is everyone's)
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	qc::WriteByte (to::everyone (), G->ad_trig_cdtrack);
	qc::WriteByte (to::everyone (), G->ad_trig_cdtrack);
}

// ad/ad_targets.qc:1090
void ad_trigger_cdtrack_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_cdtrack_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	G->ad_trig_cdtrack = self->count;
	qc::ad_trigger_cdtrack_change (self);
}

// ad/ad_targets.qc:1103
void ad_trigger_cdtrack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_cdtrack);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGCDTRACK);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_8);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	self.set (&qfields::count, qbi::fabs (qbi::rint (self->count)));
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_cdtrack_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:1139
void ad_trigger_skybox_change (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skybox_change);
	if (qc::VR_AD_Skybox (ad_targ) != 0.0f)
	{
		return;
	}
	qc::stuffcmd (ad_targ, qstr::sky);
	qc::stuffcmd (ad_targ, G->ad_trig_skybox);
	qc::stuffcmd (ad_targ, qstr::nl_2);
}

// ad/ad_targets.qc:1150
void ad_trigger_skybox_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skybox_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->ad_activator)->ad_classtype == qk::ad_CT_PLAYER)
	{
		self.set (&qfields::enemy, G->ad_activator);
	}
	if (!self->enemy)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, qstr::player));
		if (E (self->enemy)->ad_classtype != qk::ad_CT_PLAYER)
		{
			return;
		}
	}
	G->ad_trig_skybox = self->message;
	qc::ad_trigger_skybox_change (self->enemy);
}

// ad/ad_targets.qc:1170
void ad_trigger_skybox (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skybox);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGSKYBOX);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_9);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QCPP_SEQ (self->message, qstr::empty))
	{
		self.set (&qfields::message, qstr::sky_2);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_skybox_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:1206
void ad_trigger_itemrespawnupd_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_itemrespawnupd_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
	while (frame.turn () && self->enemy)
	{
		if ((float)((int)E (self->enemy)->flags & (int)qk::FL_ITEM) != 0.0f)
		{
			if ((float)((int)self->spawnflags & (int)qk::ad_ITEM_RESPAWN) != 0.0f)
			{
				self->enemy.set (&qfields::spawnflags, (float)((int)E (self->enemy)->spawnflags | (int)qk::ad_ITEM_RESPAWN));
			}
			else
			{
				self->enemy.set (&qfields::spawnflags,
				                 E (self->enemy)->spawnflags -
				                     (float)((int)E (self->enemy)->spawnflags & (int)qk::ad_ITEM_RESPAWN));
			}
		}
		self.set (&qfields::enemy, bi::find (self->enemy, fld::targetname, self->target));
	}
}

// ad/ad_targets.qc:1229
void ad_trigger_itemrespawnupd (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_itemrespawnupd);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGITEMFLAG);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_10);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::target_missing_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_itemrespawnupd_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:1271
void ad_trigger_monstermovespeed_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monstermovespeed_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
	while (frame.turn () && self->enemy)
	{
		if ((float)((int)E (self->enemy)->flags & (int)qk::FL_MONSTER) && (E (self->enemy)->health > 0.0f))
		{
			if (self->state == 0.0f)
			{
				if (E (self->enemy)->ad_movespeed < 1.0f)
				{
					self->enemy.set (&qfields::ad_movespeed, 1.0f);
				}
				else
				{
					self->enemy.set (&qfields::ad_movespeed, -1.0f);
				}
			}
			else
			{
				self->enemy.set (&qfields::ad_movespeed, self->state);
			}
		}
		self.set (&qfields::enemy, bi::find (self->enemy, fld::targetname, self->target));
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	}
}

// ad/ad_targets.qc:1297
void ad_trigger_monstermovespeed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monstermovespeed);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGMONMOVE);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_11);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::target_missing_nl_2);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if ((self->state < -1.0f) || (self->state > 1.0f))
	{
		self.set (&qfields::state, 0.0f);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_monstermovespeed_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:1342
void ad_trigger_monsterkill_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterkill_use);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	game::self ().set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->self)->target));
	while (frame.turn () && E (G->self)->enemy)
	{
		if ((float)((int)E (E (G->self)->enemy)->spawnflags & (int)qk::ad_MON_POINT_KNIGHT) &&
		    (E (E (G->self)->enemy)->health > 0.0f))
		{
			Ent (E (G->self)->enemy).set (&qfields::flags, (float)((int)E (E (G->self)->enemy)->flags | (int)qk::FL_MONSTER));
		}
		if (E (E (G->self)->enemy)->ad_bossflag != 0.0f)
		{
			bi::dprint (qstr::not_designed_to_work_on_bosses);
			qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		}
		float t0 = (float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && (E (E (G->self)->enemy)->health > 0.0f) && !E (E (G->self)->enemy)->deadflag)
		{
			t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONKILLDFUNC);
			float t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (E (G->self)->enemy)->ad_th_die.bits ();
			}
			if (t0 && t1)
			{
				if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONKILLGIB) != 0.0f)
				{
					Ent (E (G->self)->enemy).set (&qfields::ad_gibondeath, 1.0f);
				}
				Ent (E (G->self)->enemy).set (&qfields::takedamage, qk::DAMAGE_YES);
				qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())),
				                 G->self,
				                 G->self,
				                 E (E (G->self)->enemy)->health + 1.0f,
				                 qk::ad_NOARMOR);
			}
			else
			{
				Ent (E (G->self)->enemy).set (&qfields::deadflag, qk::DEAD_DEAD);
				Ent (E (G->self)->enemy).set (&qfields::enemy, G->world);
				Ent (E (G->self)->enemy).set (&qfields::health, E (E (G->self)->enemy)->ad_gibhealth);
				if (E (E (G->self)->enemy)->ad_nomonstercount != 0.0f)
				{
					G->total_monsters = G->total_monsters + 1.0f;
					qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
				}
				G->killed_monsters = G->killed_monsters + 1.0f;
				qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
				Ent (E (G->self)->enemy).set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
				Ent (E (G->self)->enemy).set (&qfields::nextthink, G->time + qk::ad_LARGE_TIMER);
				qc::ad_entity_hide (Ent (QI (E (G->self)->enemy.bits ())));
				qc::ad_entity_remove (Ent (QI (E (E (G->self)->enemy)->ad_attachment.bits ())), 0.100000001f);
				qc::ad_entity_remove (Ent (QI (E (E (G->self)->enemy)->ad_attachment2.bits ())), 0.100000001f);
				qc::ad_entity_remove (Ent (QI (E (E (G->self)->enemy)->ad_attachment3.bits ())), 0.100000001f);
			}
		}
		game::self ().set (&qfields::enemy, bi::find (E (G->self)->enemy, fld::targetname, E (G->self)->target));
	}
}

// ad/ad_targets.qc:1406
void ad_trigger_monsterkill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterkill);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGMONKILL);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_12);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::target_missing_nl_3);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_MONKILLGIB) != 0.0f)
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_TRIG_MONKILLDFUNC));
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_monsterkill_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:1451
void ad_trigger_monsterattack_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterattack_use);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->self)->target));
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) && (E (E (G->self)->enemy)->health > 0.0f))
	{
		game::self ().set (&qfields::ad_oldenemy, bi::find (G->world, fld::targetname, E (G->self)->ad_target2));
		if (E (E (G->self)->ad_oldenemy)->health > 0.0f && E (E (G->self)->ad_oldenemy)->takedamage != qk::DAMAGE_NO)
		{
			qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())),
			                 Ent (QI (E (G->self)->ad_oldenemy.bits ())),
			                 Ent (QI (E (G->self)->ad_oldenemy.bits ())),
			                 1.0f,
			                 qk::ad_NOARMOR);
		}
	}
}

// ad/ad_targets.qc:1469
void ad_trigger_monsterattack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterattack);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGMONATT);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_13);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::target_missing_nl_4);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_monsterattack_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_targets.qc:1522
void ad_trig_explode_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trig_explode_fire);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_EXPLODEDUST) != 0.0f)
	{
		bi::makevectors (E (G->self)->angles);
		game::self ().set (&qfields::lip, 1.0f + qbi::rint (qbi::random () * E (G->self)->count));
		while (frame.turn () && (E (G->self)->lip > 0.0f))
		{
			G->ad_newmis = Ent (bi::spawn ().ofs ());
			G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_TOSS);
			G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SMOKE));
			glm::vec3 v0 = E (G->self)->origin;
			float t91 = qc::ad_crandom ();
			game::self ().set (&qfields::oldorigin, v0 + (G->v_right * (t91 * E (G->self)->pos1.y)));
			bi::setorigin (G->ad_newmis, E (G->self)->oldorigin);
			bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			QSETF (G->self, fld::ad_pos3_x, 517929, E (G->self)->pos1.x + (qbi::random () * E (G->self)->pos2.x));
			float t93 = qc::ad_crandom ();
			QSETF (G->self, fld::ad_pos3_y, 517939, t93 * (E (G->self)->pos1.y + (qbi::random () * E (G->self)->pos2.y)));
			QSETF (G->self, fld::ad_pos3_z, 517946, E (G->self)->pos1.z + (qbi::random () * E (G->self)->pos2.z));
			G->ad_newmis.set (&qfields::velocity,
			                  ((G->v_forward * E (G->self)->ad_pos3.x) + (G->v_right * E (G->self)->ad_pos3.y)) +
			                      (G->v_up * E (G->self)->ad_pos3.z));
			G->ad_newmis.set (&qfields::nextthink, (G->time + 1.0f) + (qbi::random () * 3.0f));
			G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
			game::self ().set (&qfields::lip, E (G->self)->lip - 1.0f);
		}
		return;
	}
	if (E (G->self)->dmg > 0.0f)
	{
		qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->dmg, G->self, qk::ad_DAMAGEALL);
	}
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_EXPLODENOEFF)))
	{
		switch (qcpp_case (E (G->self)->style))
		{
			case 0:
				qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
				break;
			case 1:
				qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
				// Blue 32 + 7
				qc::WriteByte (to::everyoneLossy (), 39.0f);
				// Colour range
				qc::WriteByte (to::everyoneLossy (), 8.0f);
				break;
			case 2:
				qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
				qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
				// Green 48 + 7
				qc::WriteByte (to::everyoneLossy (), 55.0f);
				// Colour range
				qc::WriteByte (to::everyoneLossy (), 8.0f);
				break;
		}
	}
	if (E (G->self)->height == -1.0f)
	{
		game::self ().set (&qfields::lip, qbi::rint (0.5f + (qbi::random () * 2.5f)));
	}
	else
	{
		game::self ().set (&qfields::lip, qbi::rint (E (G->self)->height));
	}
	game::self ().set (&qfields::lip, E (G->self)->lip + (qbi::rint (E (G->self)->style) * 10.0f));
	qc::ad_SpawnExplosion (E (G->self)->lip, E (G->self)->origin, Str (QI (E (G->self)->noise.bits ())));
}

// ad/ad_targets.qc:1604
void ad_trig_explode_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trig_explode_use);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	}
	if (E (G->self)->delay > 0.0f)
	{
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		game::self ().set (&qfields::think, game::Fn (fnum::ad_trig_explode_fire));
		return;
	}
	qc::ad_trig_explode_fire ();
}

// ad/ad_targets.qc:1621
void ad_trigger_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_explode);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGEXPLODE);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_missing_nl_14);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (self->dmg >= 0.0f)
	{
		self.set (&qfields::dmg, qk::ad_DAMAGE_MONROCKET);
	}
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, -1.0f);
	}
	if ((self->height == 0.0f) || (self->height > 3.0f))
	{
		self.set (&qfields::height, 1.0f);
	}
	if ((self->style < 0.0f) || (self->style > 4.0f))
	{
		self.set (&qfields::style, 0.0f);
	}
	self.set (&qfields::ad_attack_finished, 0.0f);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		if (self->style == 3.0f)
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_PLASMA_HIT));
		}
		else if (self->style == 4.0f)
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_RESIST_ROCKET));
			// Default
		}
		else
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
		}
	}
	bi::precache_sound (self->noise);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_EXPLODEDUST) != 0.0f)
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
		if (qc::ad_CheckZeroVector (self->angles) != 0.0f)
		{
			QSETF (self, fld::angles_y, 518186, 360.0f);
		}
		if (qc::ad_CheckZeroVector (self->pos1) != 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (100.0f, 25.0f, 100.0f));
		}
		if (qc::ad_CheckZeroVector (self->pos2) != 0.0f)
		{
			self.set (&qfields::pos2, glm::vec3 (100.0f, 25.0f, 100.0f));
		}
	}
	if (self->style == 4.0f)
	{
		switch (qcpp_case (self->height))
		{
			case -1:
				bi::precache_model (Str (G->ad_SBURST_SMOKE));
				bi::precache_model (Str (G->ad_SBURST_FLAME));
				bi::precache_model (Str (G->ad_SBURST_POISON));
				break;
			case 1:
				bi::precache_model (Str (G->ad_SBURST_SMOKE));
				break;
			case 2:
				bi::precache_model (Str (G->ad_SBURST_FLAME));
				break;
			default:
				bi::precache_model (Str (G->ad_SBURST_POISON));
				break;
		}
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trig_explode_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
