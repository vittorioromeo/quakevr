// ad_sounds.cpp -- the game code of QuakeC's ad/ad_sounds.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_sounds.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int volume = 540;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ambient_sound_setup = 11430;
constexpr int ad_ambient_custom_loop = 11431;
constexpr int ad_ambient_comp_hum = 11432;
constexpr int ad_ambient_drip = 11433;
constexpr int ad_ambient_drone = 11434;
constexpr int ad_ambient_flouro_buzz = 11435;
constexpr int ad_ambient_light_buzz = 11436;
constexpr int ad_ambient_hum1 = 11437;
constexpr int ad_ambient_suck_wind = 11438;
constexpr int ad_ambient_swamp1 = 11439;
constexpr int ad_ambient_swamp2 = 11440;
constexpr int ad_ambient_thunder = 11441;
constexpr int ad_ambient_generalpurpose = 11442;
constexpr int ad_ambient_lavagurg = 11443;
constexpr int ad_ambient_hevifals = 11444;
constexpr int ad_ambient_bublfals = 11445;
constexpr int ad_ambient_custom_stop = 11446;
constexpr int ad_ambient_custom_play = 11447;
constexpr int ad_ambient_custom_use = 11448;
constexpr int ad_ambient_custom_on = 11449;
constexpr int ad_ambient_custom_off = 11450;
constexpr int ad_ambient_custom_disable = 11451;
constexpr int ad_ambient_custom_sound = 11452;
constexpr int ad_play_sound_triggered = 11453;
constexpr int ad_ambient_custom_water = 11454;
constexpr int ad_ambient_custom_rain = 11455;
constexpr int ad_ambient_custom_rumble = 11456;
constexpr int ad_ambient_custom_wind = 11457;
constexpr int ad_ambient_custom_wood = 11458;
constexpr int ad_ambient_custom_chime = 11459;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_sounds.qc:13
void ad_ambient_sound_setup (Ent self)
{
	QCPP_FN (ad_ambient_sound_setup);
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	else if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	if (self->speed < 0.0f)
	{
		self.set (&qfields::speed, qk::ATTN_NONE);
	}
	else if (self->speed == 0.0f)
	{
		self.set (&qfields::speed, qk::ATTN_NORM);
	}
	bi::ambientsound (self->origin, self->noise, self->volume, self->speed);
}

// ad/ad_sounds.qc:33
void ad_ambient_custom_loop (Ent self)
{
	QCPP_FN (ad_ambient_custom_loop);
	if (QCPP_SEQ (self->noise, QS ("")))
	{
		bi::dprint (QS ("\333\301\315\302\337\303\325\323\324\317\315\337\314\317\317\320\335 Missing sound file\n"));
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	bi::precache_sound (self->noise);
	if (self->volume <= 0.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:52
void ad_ambient_comp_hum (Ent self)
{
	QCPP_FN (ad_ambient_comp_hum);
	self.set (&qfields::noise, QS ("ambience/comp1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 1.0f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:61
void ad_ambient_drip (Ent self)
{
	QCPP_FN (ad_ambient_drip);
	self.set (&qfields::noise, QS ("ambience/drip1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:70
void ad_ambient_drone (Ent self)
{
	QCPP_FN (ad_ambient_drone);
	self.set (&qfields::noise, QS ("ambience/drone6.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:79
void ad_ambient_flouro_buzz (Ent self)
{
	QCPP_FN (ad_ambient_flouro_buzz);
	self.set (&qfields::noise, QS ("ambience/buzz1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 1.0f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:88
void ad_ambient_light_buzz (Ent self)
{
	QCPP_FN (ad_ambient_light_buzz);
	self.set (&qfields::noise, QS ("ambience/fl_hum1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:97
void ad_ambient_hum1 (Ent self)
{
	QCPP_FN (ad_ambient_hum1);
	self.set (&qfields::noise, QS ("ambience/hum1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:106
void ad_ambient_suck_wind (Ent self)
{
	QCPP_FN (ad_ambient_suck_wind);
	self.set (&qfields::noise, QS ("ambience/suck1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 1.0f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:115
void ad_ambient_swamp1 (Ent self)
{
	QCPP_FN (ad_ambient_swamp1);
	self.set (&qfields::noise, QS ("ambience/swamp1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:124
void ad_ambient_swamp2 (Ent self)
{
	QCPP_FN (ad_ambient_swamp2);
	self.set (&qfields::noise, QS ("ambience/swamp2.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:133
void ad_ambient_thunder (Ent self)
{
	QCPP_FN (ad_ambient_thunder);
	self.set (&qfields::noise, QS ("ambience/thunder1.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	self.set (&qfields::speed, qk::ATTN_STATIC);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:145
void ad_ambient_generalpurpose (Ent self)
{
	QCPP_FN (ad_ambient_generalpurpose);
	if (QCPP_SEQ (self->noise, QS ("")))
	{
		game::dprint (QS ("\333\301\315\302\311\305\316\324\337\323\317\325\316\304\335 Missing sound file at "),
		              self->origin,
		              QS ("\n"));
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	bi::precache_sound (self->noise);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:162
void ad_ambient_lavagurg (Ent self)
{
	QCPP_FN (ad_ambient_lavagurg);
	self.set (&qfields::noise, QS ("ambience/lavagurg.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:169
void ad_ambient_hevifals (Ent self)
{
	QCPP_FN (ad_ambient_hevifals);
	self.set (&qfields::noise, QS ("ambience/hevifals.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:176
void ad_ambient_bublfals (Ent self)
{
	QCPP_FN (ad_ambient_bublfals);
	self.set (&qfields::noise, QS ("ambience/bublfals.wav"));
	bi::precache_sound (self->noise);
	self.set (&qfields::volume, 0.5f);
	qc::ad_ambient_sound_setup (self);
}

// ad/ad_sounds.qc:208
void ad_ambient_custom_stop (Ent self)
{
	QCPP_FN (ad_ambient_custom_stop);
	if (self->state == qk::ad_STATE_OFF)
	{
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_OFF);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_DISABLE) != 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (self->noise1, QS (""))))
	{
		qc::sound (self, self->impulse, self->noise1, self->volume, self->speed);
		return;
	}
	if (!QI (self->ad_waitmin2))
	{
		qc::sound (self, self->impulse, game::Str (G->ad_SOUND_EMPTY), self->volume, self->speed);
	}
}

// ad/ad_sounds.qc:232
void ad_ambient_custom_play ()
{
	QCPP_FN (ad_ambient_custom_play);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_ON);
	if (self->t_width > 0.0f)
	{
		QSETF (G->self, fld::volume, 536779, self->t_width + (qbi::random () * self->t_length));
		if (self->volume > 1.0f)
		{
			self.set (&qfields::volume, 1.0f);
		}
	}
	if (self->ad_check_weather == 1.0f)
	{
		if (qc::ad_query_weathersystem () == 1.0f)
		{
			qc::sound (G->self, self->impulse, self->noise, self->volume, self->speed);
		}
	}
	else
	{
		if (QCPP_SNE (self->noise2, QS ("")) && (qbi::random () < 0.5f))
		{
			qc::sound (G->self, self->impulse, self->noise2, self->volume, self->speed);
		}
		else
		{
			qc::sound (G->self, self->impulse, self->noise, self->volume, self->speed);
		}
		if (QI (QCPP_SNE (self->target, QS (""))))
		{
			qc::ad_trigger_strs (self->target, G->self);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_SOUND_PLAYONCE) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_SOUND_TRIGGER) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		return;
	}
	if (self->wait == 0.0f)
	{
		self.set (&qfields::nextthink, G->time + self->delay);
	}
	else
	{
		self.set (&qfields::nextthink, (G->time + self->delay) + (qbi::random () * self->wait));
	}
	self.set (&qfields::think, game::Fn (fnum::ad_ambient_custom_play));
}

// ad/ad_sounds.qc:278
void ad_ambient_custom_use ()
{
	QCPP_FN (ad_ambient_custom_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - qk::ad_ENT_STARTOFF);
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_SOUND_TRIGGER) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	QCALLD (E (G->self)->ad_estate_off);
}

// ad/ad_sounds.qc:301
void ad_ambient_custom_on ()
{
	QCPP_FN (ad_ambient_custom_on);
	const Ent self = game::self ();
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	qc::ad_ambient_custom_play ();
}

// ad/ad_sounds.qc:308
void ad_ambient_custom_off (Ent self)
{
	QCPP_FN (ad_ambient_custom_off);
	qc::ad_ambient_custom_stop (self);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
}

// ad/ad_sounds.qc:315
void ad_ambient_custom_disable (Ent self)
{
	QCPP_FN (ad_ambient_custom_disable);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	qc::sound (self, self->impulse, game::Str (G->ad_SOUND_EMPTY), self->volume, self->speed);
}

// ad/ad_sounds.qc:322
void ad_ambient_custom_sound ()
{
	QCPP_FN (ad_ambient_custom_sound);
	if (QCPP_SEQ (E (G->self)->noise, QS ("")))
	{
		bi::dprint (QS ("\333\301\315\302\311\305\316\324\337\323\317\325\316\304\335 Missing sound file at "));
		bi::dprint (bi::vtos (E (G->self)->origin));
		bi::dprint (QS ("\n"));
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	bi::precache_sound (E (G->self)->noise);
	if (QI (QCPP_SNE (E (G->self)->noise1, QS (""))))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	if (QI (QCPP_SNE (E (G->self)->noise2, QS (""))))
	{
		bi::precache_sound (E (G->self)->noise2);
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_SOUNDEMITTER);
	game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	if ((E (G->self)->volume <= 0.0f) || (E (G->self)->volume > 1.0f))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	if (E (G->self)->wait == 0.0f)
	{
		game::self ().set (&qfields::wait, 20.0f);
	}
	if (E (G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::wait, 0.0f);
	}
	if (E (G->self)->delay <= 0.0f)
	{
		game::self ().set (&qfields::delay, 2.0f);
	}
	if (E (G->self)->waitmin == 0.0f)
	{
		game::self ().set (&qfields::waitmin, 4.0f);
	}
	if (E (G->self)->impulse <= 0.0f)
	{
		game::self ().set (&qfields::impulse, 1.0f);
	}
	if (E (G->self)->speed < 0.0f)
	{
		game::self ().set (&qfields::speed, qk::ATTN_NONE);
	}
	else
	{
		switch (qcpp_case (E (G->self)->speed))
		{
			case 2:
				game::self ().set (&qfields::speed, qk::ATTN_IDLE);
				break;
			case 3:
				game::self ().set (&qfields::speed, 3.0f);
				break;
			case 4:
				game::self ().set (&qfields::speed, qk::ad_ATTN_QUIET);
				break;
			default:
				game::self ().set (&qfields::speed, qk::ATTN_NORM);
				break;
		}
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, QS (""))))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_ambient_custom_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_ambient_custom_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_ambient_custom_use));
	game::self ().set (&qfields::ad_estate_disable, game::Fn (fnum::ad_ambient_custom_disable));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_SOUND_TRIGGER) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	if (E (G->self)->waitmin > 0.0f)
	{
		game::self ().set (&qfields::nextthink, (G->time + E (G->self)->waitmin) + (qbi::random () * E (G->self)->waitmin));
		game::self ().set (&qfields::think, E (G->self)->ad_estate_on);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_sounds.qc:379
void ad_play_sound_triggered ()
{
	QCPP_FN (ad_play_sound_triggered);
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_ENT_STARTOFF));
	qc::ad_ambient_custom_sound ();
}

// ad/ad_sounds.qc:386
void ad_ambient_custom_water (Ent self)
{
	QCPP_FN (ad_ambient_custom_water);
	if (QCPP_SEQ (self->noise, QS ("")))
	{
		self.set (&qfields::noise, QS ("ambience/water1.wav"));
	}
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 0.75f);
	}
	qc::ad_ambient_custom_loop (self);
}

// ad/ad_sounds.qc:394
void ad_ambient_custom_rain ()
{
	QCPP_FN (ad_ambient_custom_rain);
	if (E (G->self)->count == 1.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/rain1_nl.wav"));
		if (!QI (E (G->self)->speed))
		{
			game::self ().set (&qfields::speed, 2.0f);
		}
		if (!QI (E (G->self)->volume))
		{
			game::self ().set (&qfields::volume, 0.400000006f);
		}
		game::self ().set (&qfields::delay, 6.9000001f);
	}
	else
	{
		game::self ().set (&qfields::noise, QS ("ambience/rain2_nl.wav"));
		if (!QI (E (G->self)->speed))
		{
			game::self ().set (&qfields::speed, 1.0f);
		}
		if (!QI (E (G->self)->volume))
		{
			game::self ().set (&qfields::volume, 0.5f);
		}
		game::self ().set (&qfields::delay, 2.9000001f);
		// pretend loop, no pause
	}
	game::self ().set (&qfields::wait, -1.0f);
	// No start delay
	game::self ().set (&qfields::waitmin, -1.0f);
	// Keep checking weather system
	game::self ().set (&qfields::ad_check_weather, 1.0f);
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_ENT_STARTOFF));
	qc::ad_ambient_custom_sound ();
}

// ad/ad_sounds.qc:425
void ad_ambient_custom_rumble ()
{
	QCPP_FN (ad_ambient_custom_rumble);
	bi::precache_sound (QS ("ambience/rumble1.wav"));
	bi::precache_sound (QS ("ambience/rumble2.wav"));
	bi::precache_sound (QS ("ambience/rumble3.wav"));
	if (E (G->self)->count < 0.0f)
	{
		game::self ().set (&qfields::count, qbi::random () * 3.0f);
	}
	if (E (G->self)->count <= 1.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/rumble1.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/rumble2.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/rumble3.wav"));
			}
		}
	}
	else if (E (G->self)->count <= 2.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/rumble2.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/rumble1.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/rumble3.wav"));
			}
		}
	}
	else
	{
		game::self ().set (&qfields::noise, QS ("ambience/rumble3.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/rumble1.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/rumble2.wav"));
			}
		}
	}
	if (!QI (E (G->self)->volume))
	{
		game::self ().set (&qfields::t_width, 0.5f);
		game::self ().set (&qfields::t_length, 0.5f);
	}
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 1.0f);
	}
	if (!QI (E (G->self)->delay))
	{
		game::self ().set (&qfields::delay, 20.0f);
	}
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 20.0f);
	}
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 6.0f + (qbi::random () * 6.0f));
	}
	qc::ad_ambient_custom_sound ();
}

// ad/ad_sounds.qc:473
void ad_ambient_custom_wind ()
{
	QCPP_FN (ad_ambient_custom_wind);
	bi::precache_sound (QS ("ambience/windgust1.wav"));
	bi::precache_sound (QS ("ambience/windgust2.wav"));
	bi::precache_sound (QS ("ambience/windgust3.wav"));
	bi::precache_sound (QS ("ambience/windgust4.wav"));
	bi::precache_sound (QS ("ambience/windgust5.wav"));
	bi::precache_sound (QS ("ambience/windgust6.wav"));
	if (E (G->self)->count < 0.0f)
	{
		game::self ().set (&qfields::count, qbi::random () * 6.0f);
	}
	if (E (G->self)->count <= 1.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/windgust1.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust2.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust3.wav"));
			}
		}
	}
	else if (E (G->self)->count <= 2.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/windgust2.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust1.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust3.wav"));
			}
		}
	}
	else if (E (G->self)->count <= 3.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/windgust3.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust1.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust2.wav"));
			}
		}
	}
	else if (E (G->self)->count <= 4.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/windgust4.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust5.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust6.wav"));
			}
		}
	}
	else if (E (G->self)->count <= 5.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/windgust5.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust4.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust6.wav"));
			}
		}
	}
	else
	{
		game::self ().set (&qfields::noise, QS ("ambience/windgust6.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust4.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/windgust5.wav"));
			}
		}
	}
	if (!QI (E (G->self)->volume))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 1.0f);
	}
	if (!QI (E (G->self)->delay))
	{
		game::self ().set (&qfields::delay, 10.0f);
	}
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 10.0f);
	}
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 4.0f + (qbi::random () * 4.0f));
	}
	qc::ad_ambient_custom_sound ();
}

// ad/ad_sounds.qc:545
void ad_ambient_custom_wood ()
{
	QCPP_FN (ad_ambient_custom_wood);
	bi::precache_sound (QS ("ambience/woodcreak2a.wav"));
	bi::precache_sound (QS ("ambience/woodcreak2b.wav"));
	bi::precache_sound (QS ("ambience/woodcreak2c.wav"));
	bi::precache_sound (QS ("ambience/woodcreak2d.wav"));
	if (E (G->self)->count < 0.0f)
	{
		game::self ().set (&qfields::count, qbi::random () * 4.0f);
	}
	if (E (G->self)->count <= 1.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/woodcreak2a.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2b.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2c.wav"));
			}
		}
	}
	else if (E (G->self)->count <= 2.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/woodcreak2b.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2c.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2d.wav"));
			}
		}
	}
	else if (E (G->self)->count <= 3.0f)
	{
		game::self ().set (&qfields::noise, QS ("ambience/woodcreak2c.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2a.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2d.wav"));
			}
		}
	}
	else
	{
		game::self ().set (&qfields::noise, QS ("ambience/woodcreak2d.wav"));
		if (E (G->self)->lefty != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2a.wav"));
			}
			else
			{
				game::self ().set (&qfields::noise2, QS ("ambience/woodcreak2b.wav"));
			}
		}
	}
	if (!QI (E (G->self)->volume))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 2.0f);
	}
	if (!QI (E (G->self)->delay))
	{
		game::self ().set (&qfields::delay, 15.0f);
	}
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 30.0f);
	}
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 8.0f + (qbi::random () * 8.0f));
	}
	qc::ad_ambient_custom_sound ();
}

// ad/ad_sounds.qc:600
void ad_ambient_custom_chime ()
{
	QCPP_FN (ad_ambient_custom_chime);
	if (QCPP_SEQ (E (G->self)->noise, QS ("")))
	{
		game::self ().set (&qfields::noise, QS ("ambience/chimes.wav"));
	}
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 2.0f);
	}
	if (!QI (E (G->self)->volume))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 10.0f);
	}
	if (!QI (E (G->self)->delay))
	{
		game::self ().set (&qfields::delay, 10.0f);
	}
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 10.0f + (qbi::random () * 10.0f));
	}
	if (!QI (E (G->self)->ad_waitmin2))
	{
		game::self ().set (&qfields::ad_waitmin2, -1.0f);
	}
	qc::ad_ambient_custom_sound ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
