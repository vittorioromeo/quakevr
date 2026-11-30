// ad_sounds.cpp -- the game code of QuakeC's ad/ad_sounds.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_sounds.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int volume = 540;
} // namespace fld
namespace qb
{
constexpr int ambientsound = 50;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int precache_sound = 18;
constexpr int vtos = 24;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_sounds.qc:13
void ad_ambient_sound_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_sound_setup, 3);
	const Ent self = game::self ();
	// if (self.volume > 1) self.volume = 1;
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
		// else if (self.volume < 0) self.volume = 0;
	}
	else if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
	}
	// if (self.speed < 0) self.speed = ad_ATTN_NONE;
	if (self->speed < 0.0f)
	{
		self.set (&qfields::speed, 0.0f);
		// else if (self.speed == 0) self.speed = ad_ATTN_NORM;
	}
	else if (self->speed == 0.0f)
	{
		self.set (&qfields::speed, G->TRUE_);
	}
	// ambientsound (self.origin, self.noise, self.volume, self.speed);
	QBUILTIN(qb::ambientsound, self->origin, self->noise.bits (), self->volume, self->speed);
	// };
}

// ad/ad_sounds.qc:33
void ad_ambient_custom_loop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_loop, 3);
	const Ent self = game::self ();
	// if (self.noise == "") {
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		// dprint("\b[AMB_CUSTOM_LOOP]\b Missing sound file\n");
		QBUILTIN(qb::dprint, QSTR(68672, "................. Missing sound file\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// if (self.volume <= 0) self.volume = 1;
	if (self->volume <= 0.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// if (self.volume > 1) self.volume = 1;
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:52
void ad_ambient_comp_hum ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_comp_hum, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/comp1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56747, "ambience/comp1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 1;
	self.set (&qfields::volume, 1.0f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:61
void ad_ambient_drip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_drip, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/drip1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56746, "ambience/drip1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:70
void ad_ambient_drone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_drone, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/drone6.wav";
	self.set (&qfields::noise, game::Str (QSTR(56745, "ambience/drone6.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:79
void ad_ambient_flouro_buzz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_flouro_buzz, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/buzz1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56717, "ambience/buzz1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 1;
	self.set (&qfields::volume, 1.0f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:88
void ad_ambient_light_buzz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_light_buzz, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/fl_hum1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56716, "ambience/fl_hum1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:97
void ad_ambient_hum1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_hum1, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/hum1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56864, "ambience/hum1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:106
void ad_ambient_suck_wind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_suck_wind, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/suck1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56744, "ambience/suck1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 1;
	self.set (&qfields::volume, 1.0f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:115
void ad_ambient_swamp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_swamp1, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/swamp1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56749, "ambience/swamp1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:124
void ad_ambient_swamp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_swamp2, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/swamp2.wav";
	self.set (&qfields::noise, game::Str (QSTR(56750, "ambience/swamp2.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:133
void ad_ambient_thunder ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_thunder, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/thunder1.wav";
	self.set (&qfields::noise, game::Str (QSTR(56748, "ambience/thunder1.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	self.set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:145
void ad_ambient_generalpurpose ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_generalpurpose, 3);
	const Ent self = game::self ();
	// if (self.noise == "") {
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		// dprint("\b[AMBIENT_SOUND]\b Missing sound file at ");
		QBUILTIN(qb::dprint, QSTR(68673, "............... Missing sound file at "));
		// dprint(vtos(self.origin)); dprint("\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, self->origin));
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:162
void ad_ambient_lavagurg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_lavagurg, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/lavagurg.wav";
	self.set (&qfields::noise, game::Str (QSTR(68674, "ambience/lavagurg.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:169
void ad_ambient_hevifals ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_hevifals, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/hevifals.wav";
	self.set (&qfields::noise, game::Str (QSTR(68675, "ambience/hevifals.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:176
void ad_ambient_bublfals ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_bublfals, 4);
	const Ent self = game::self ();
	// self.noise = "ambience/bublfals.wav";
	self.set (&qfields::noise, game::Str (QSTR(68676, "ambience/bublfals.wav")));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// self.volume = 0.5;
	self.set (&qfields::volume, 0.5f);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
}

// ad/ad_sounds.qc:208
void ad_ambient_custom_stop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_stop, 3);
	const Ent self = game::self ();
	// if (self.state == ad_STATE_OFF) return;
	if (self->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_estate & ad_ESTATE_DISABLE) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.noise1 != "")
	if (QI(QCPP_SNE(self->noise1, QSTR(53425, ""))))
	{
		// sound (self, self.impulse, self.noise1, self.volume, self.speed);
		qc::sound(G->self.ofs (), self->impulse, QI(self->noise1.bits ()), self->volume, self->speed);
		// };
		return;
	}
	// if (!self.ad_waitmin2) sound (self, self.impulse, ad_SOUND_EMPTY, self.volume, self.speed);
	if (!QI(self->ad_waitmin2))
	{
		qc::sound(G->self.ofs (), self->impulse, G->ad_SOUND_EMPTY, self->volume, self->speed);
	}
	// };
}

// ad/ad_sounds.qc:232
void ad_ambient_custom_play ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_play, 4);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.state = ad_STATE_ON;
	self.set (&qfields::state, G->TRUE_);
	// if (self.t_width > 0) {
	if (self->t_width > 0.0f)
	{
		// self.volume = self.t_width + (random() * self.t_length);
		t0 = self->t_width;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->t_length);
		t1 = QF(QCPP_ADDRESS(G->self, fld::volume, 536779));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (self.volume > 1) self.volume = 1;
		if (self->volume > 1.0f)
		{
			self.set (&qfields::volume, 1.0f);
		}
		// if (self.ad_check_weather == ad_TRUE) {
	}
	if (self->ad_check_weather == G->TRUE_)
	{
		// if (ad_query_weathersystem() == ad_TRUE) {
		F(OFS_RETURN) = qc::ad_query_weathersystem();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// sound (self, self.impulse, self.noise, self.volume, self.speed);
			qc::sound(G->self.ofs (), self->impulse, QI(self->noise.bits ()), self->volume, self->speed);
		}
		// else {
		// if (self.noise2 != "" && random() < 0.5)
	}
	else
	{
		t0 = QCPP_SNE(self->noise2, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = qbi::random() < 0.5f;
		}
		if (t0 && t1)
		{
			// sound (self, self.impulse, self.noise2, self.volume, self.speed);
			qc::sound(G->self.ofs (), self->impulse, QI(self->noise2.bits ()), self->volume, self->speed);
			// else sound (self, self.impulse, self.noise, self.volume, self.speed);
		}
		else
		{
			qc::sound(G->self.ofs (), self->impulse, QI(self->noise.bits ()), self->volume, self->speed);
			// if (self.target != "") ad_trigger_strs(self.target, self);
		}
		if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(self->target.bits ()), G->self.ofs ());
		}
		// if (self.spawnflags & ad_SOUND_PLAYONCE) self.ad_estate = ad_ESTATE_DISABLE;
	}
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// else if (self.spawnflags & ad_SOUND_TRIGGER) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// if (self.wait == 0) self.nextthink = time + self.delay;
	if (self->wait == 0.0f)
	{
		self.set (&qfields::nextthink, G->time + self->delay);
		// else self.nextthink = time + self.delay + random()*self.wait;
	}
	else
	{
		t0 = G->time + self->delay;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->wait);
		self.set (&qfields::nextthink, t0);
		// self.think = ad_ambient_custom_play;
	}
	self.set (&qfields::think, G->ad_ambient_custom_play);
	// };
}

// ad/ad_sounds.qc:278
void ad_ambient_custom_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_use, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		game::self ().set (&qfields::spawnflags, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.spawnflags & ad_SOUND_TRIGGER) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) self.ad_estate_on();
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// else self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
}

// ad/ad_sounds.qc:301
void ad_ambient_custom_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_on, 3);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// ad_ambient_custom_play();
	qc::ad_ambient_custom_play();
	// };
}

// ad/ad_sounds.qc:308
void ad_ambient_custom_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_off, 1);
	const Ent self = game::self ();
	// ad_ambient_custom_stop();
	qc::ad_ambient_custom_stop();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_sounds.qc:315
void ad_ambient_custom_disable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_disable, 8);
	const Ent self = game::self ();
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// sound (self, self.impulse, ad_SOUND_EMPTY, self.volume, self.speed);
	qc::sound(G->self.ofs (), self->impulse, G->ad_SOUND_EMPTY, self->volume, self->speed);
	// };
}

// ad/ad_sounds.qc:322
void ad_ambient_custom_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_sound, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.noise == "") {
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		// dprint("\b[AMBIENT_SOUND]\b Missing sound file at ");
		QBUILTIN(qb::dprint, QSTR(68673, "............... Missing sound file at "));
		// dprint(vtos(self.origin)); dprint("\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	// if (self.noise1 != "") precache_sound (self.noise1);
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, E(G->self)->noise1.bits ());
	}
	// if (self.noise2 != "") precache_sound (self.noise2);
	if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
	}
	// self.ad_classtype = ad_CT_SOUNDEMITTER;
	game::self ().set (&qfields::ad_classtype, G->VR_THROW_MISSILE_SPEED_);
	// self.state = ad_STATE_OFF;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// if (self.volume <= 0 || self.volume > 1) self.volume = 1;
	t0 = QI(E(G->self)->volume <= 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->volume > 1.0f;
	}
	if (QF(t0) || t1)
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	// if (self.wait == 0) self.wait = 20;
	if (E(G->self)->wait == 0.0f)
	{
		game::self ().set (&qfields::wait, 20.0f);
	}
	// if (self.wait < 0) self.wait = 0;
	if (E(G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::wait, 0.0f);
	}
	// if (self.delay <= 0) self.delay = 2;
	if (E(G->self)->delay <= 0.0f)
	{
		game::self ().set (&qfields::delay, 2.0f);
	}
	// if (self.waitmin == 0) self.waitmin = 4;
	if (E(G->self)->waitmin == 0.0f)
	{
		game::self ().set (&qfields::waitmin, 4.0f);
	}
	// if (self.impulse <= 0) self.impulse = 1;
	if (E(G->self)->impulse <= 0.0f)
	{
		game::self ().set (&qfields::impulse, 1.0f);
	}
	// if (self.speed < 0) self.speed = ad_ATTN_NONE;
	if (E(G->self)->speed < 0.0f)
	{
		game::self ().set (&qfields::speed, 0.0f);
		// else if (self.speed == 2) self.speed = ad_ATTN_IDLE;
	}
	else if (E(G->self)->speed == 2.0f)
	{
		game::self ().set (&qfields::speed, G->VR_ATT_DAGGER_);
		// else if (self.speed == 3) self.speed = ad_ATTN_STATIC;
	}
	else if (E(G->self)->speed == 3.0f)
	{
		game::self ().set (&qfields::speed, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.speed == 4) self.speed = ad_ATTN_QUIET;
	}
	else if (E(G->self)->speed == 4.0f)
	{
		game::self ().set (&qfields::speed, G->ad_ATTN_QUIET);
		// else self.speed = ad_ATTN_NORM;
	}
	else
	{
		game::self ().set (&qfields::speed, G->TRUE_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_ambient_custom_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_ambient_custom_on);
	// self.ad_estate_off = ad_ambient_custom_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_ambient_custom_off);
	// self.ad_estate_use = ad_ambient_custom_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_ambient_custom_use);
	// self.ad_estate_disable = ad_ambient_custom_disable;
	game::self ().set (&qfields::ad_estate_disable, G->ad_ambient_custom_disable);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else if (self.spawnflags & ad_SOUND_TRIGGER) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// if (self.waitmin > 0) {
	if (E(G->self)->waitmin > 0.0f)
	{
		// self.nextthink = time + self.waitmin + random()*self.waitmin;
		t0 = QI(G->time + E(G->self)->waitmin);
		F(OFS_RETURN) = qbi::random();
		t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->waitmin));
		game::self ().set (&qfields::nextthink, QF(t0));
		// self.think = self.ad_estate_on;
		game::self ().set (&qfields::think, E(G->self)->ad_estate_on);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_sounds.qc:379
void ad_play_sound_triggered ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_play_sound_triggered, 5);
	// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
	game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
}

// ad/ad_sounds.qc:386
void ad_ambient_custom_water ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_water, 3);
	const Ent self = game::self ();
	// if (self.noise == "") self.noise = "ambience/water1.wav";
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (QSTR(61128, "ambience/water1.wav")));
	}
	// if (!self.volume) self.volume = 0.75;
	if (!QI(self->volume))
	{
		self.set (&qfields::volume, 0.75f);
	}
	// ad_ambient_custom_loop();
	qc::ad_ambient_custom_loop();
	// };
}

// ad/ad_sounds.qc:394
void ad_ambient_custom_rain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_rain, 3);
	// if (self.count == 1) {
	if (E(G->self)->count == 1.0f)
	{
		// self.noise = "ambience/rain1_nl.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68677, "ambience/rain1_nl.wav")));
		// if (!self.speed) self.speed = 2;
		if (!QI(E(G->self)->speed))
		{
			game::self ().set (&qfields::speed, 2.0f);
		}
		// if (!self.volume) self.volume = 0.4;
		if (!QI(E(G->self)->volume))
		{
			game::self ().set (&qfields::volume, 0.400000006f);
		}
		// self.delay = 6.9;
		game::self ().set (&qfields::delay, 6.9000001f);
		// else {
		// self.noise = "ambience/rain2_nl.wav";
	}
	else
	{
		game::self ().set (&qfields::noise, game::Str (QSTR(68678, "ambience/rain2_nl.wav")));
		// if (!self.speed) self.speed = 1;
		if (!QI(E(G->self)->speed))
		{
			game::self ().set (&qfields::speed, 1.0f);
		}
		// if (!self.volume) self.volume = 0.5;
		if (!QI(E(G->self)->volume))
		{
			game::self ().set (&qfields::volume, 0.5f);
		}
		// self.delay = 2.9;
		game::self ().set (&qfields::delay, 2.9000001f);
		// self.wait = -1;   // pretend loop, no pause
	}
	game::self ().set (&qfields::wait, -1.0f);
	// self.waitmin = -1;  // No start delay
	game::self ().set (&qfields::waitmin, -1.0f);
	// self.ad_check_weather = ad_TRUE; // Keep checking weather system
	game::self ().set (&qfields::ad_check_weather, G->TRUE_);
	// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
	game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
}

// ad/ad_sounds.qc:425
void ad_ambient_custom_rumble ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_rumble, 2);
	float t0;
	// precache_sound ("ambience/rumble1.wav");
	QBUILTIN(qb::precache_sound, QSTR(68679, "ambience/rumble1.wav"));
	// precache_sound ("ambience/rumble2.wav");
	QBUILTIN(qb::precache_sound, QSTR(68680, "ambience/rumble2.wav"));
	// precache_sound ("ambience/rumble3.wav");
	QBUILTIN(qb::precache_sound, QSTR(68681, "ambience/rumble3.wav"));
	// if (self.count < 0) self.count = random()*3;
	if (E(G->self)->count < 0.0f)
	{
		t0 = qbi::random() * 3.0f;
		game::self ().set (&qfields::count, t0);
	}
	// if (self.count <= 1) {
	if (E(G->self)->count <= 1.0f)
	{
		// self.noise = "ambience/rumble1.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68679, "ambience/rumble1.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/rumble2.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68680, "ambience/rumble2.wav")));
				// else self.noise2 = "ambience/rumble3.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68681, "ambience/rumble3.wav")));
				// else if (self.count <= 2) {
			}
		}
	}
	else if (E(G->self)->count <= 2.0f)
	{
		// self.noise = "ambience/rumble2.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68680, "ambience/rumble2.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/rumble1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68679, "ambience/rumble1.wav")));
				// else self.noise2 = "ambience/rumble3.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68681, "ambience/rumble3.wav")));
				// else {
				// self.noise = "ambience/rumble3.wav";
			}
		}
	}
	else
	{
		game::self ().set (&qfields::noise, game::Str (QSTR(68681, "ambience/rumble3.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/rumble1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68679, "ambience/rumble1.wav")));
				// else self.noise2 = "ambience/rumble2.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68680, "ambience/rumble2.wav")));
				// if (!self.volume) { self.t_width = 0.5; self.t_length = 0.5; }
			}
		}
	}
	if (!QI(E(G->self)->volume))
	{
		game::self ().set (&qfields::t_width, 0.5f);
		game::self ().set (&qfields::t_length, 0.5f);
	}
	// if (!self.speed) self.speed = 1;
	if (!QI(E(G->self)->speed))
	{
		game::self ().set (&qfields::speed, 1.0f);
	}
	// if (!self.delay) self.delay = 20;
	if (!QI(E(G->self)->delay))
	{
		game::self ().set (&qfields::delay, 20.0f);
	}
	// if (!self.wait) self.wait = 20;
	if (!QI(E(G->self)->wait))
	{
		game::self ().set (&qfields::wait, 20.0f);
	}
	// if (!self.waitmin) self.waitmin = 6 + random()*6;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = qbi::random() * 6.0f;
		game::self ().set (&qfields::waitmin, 6.0f + t0);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
}

// ad/ad_sounds.qc:473
void ad_ambient_custom_wind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_wind, 2);
	float t0;
	// precache_sound ("ambience/windgust1.wav");
	QBUILTIN(qb::precache_sound, QSTR(68682, "ambience/windgust1.wav"));
	// precache_sound ("ambience/windgust2.wav");
	QBUILTIN(qb::precache_sound, QSTR(68683, "ambience/windgust2.wav"));
	// precache_sound ("ambience/windgust3.wav");
	QBUILTIN(qb::precache_sound, QSTR(68684, "ambience/windgust3.wav"));
	// precache_sound ("ambience/windgust4.wav");
	QBUILTIN(qb::precache_sound, QSTR(68685, "ambience/windgust4.wav"));
	// precache_sound ("ambience/windgust5.wav");
	QBUILTIN(qb::precache_sound, QSTR(68686, "ambience/windgust5.wav"));
	// precache_sound ("ambience/windgust6.wav");
	QBUILTIN(qb::precache_sound, QSTR(68687, "ambience/windgust6.wav"));
	// if (self.count < 0) self.count = random()*6;
	if (E(G->self)->count < 0.0f)
	{
		t0 = qbi::random() * 6.0f;
		game::self ().set (&qfields::count, t0);
	}
	// if (self.count <= 1) {
	if (E(G->self)->count <= 1.0f)
	{
		// self.noise = "ambience/windgust1.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68682, "ambience/windgust1.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust2.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68683, "ambience/windgust2.wav")));
				// else self.noise2 = "ambience/windgust3.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68684, "ambience/windgust3.wav")));
				// else if (self.count <= 2) {
			}
		}
	}
	else if (E(G->self)->count <= 2.0f)
	{
		// self.noise = "ambience/windgust2.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68683, "ambience/windgust2.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68682, "ambience/windgust1.wav")));
				// else self.noise2 = "ambience/windgust3.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68684, "ambience/windgust3.wav")));
				// else if (self.count <= 3) {
			}
		}
	}
	else if (E(G->self)->count <= 3.0f)
	{
		// self.noise = "ambience/windgust3.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68684, "ambience/windgust3.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68682, "ambience/windgust1.wav")));
				// else self.noise2 = "ambience/windgust2.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68683, "ambience/windgust2.wav")));
				// else if (self.count <= 4) {
			}
		}
	}
	else if (E(G->self)->count <= 4.0f)
	{
		// self.noise = "ambience/windgust4.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68685, "ambience/windgust4.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust5.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68686, "ambience/windgust5.wav")));
				// else self.noise2 = "ambience/windgust6.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68687, "ambience/windgust6.wav")));
				// else if (self.count <= 5) {
			}
		}
	}
	else if (E(G->self)->count <= 5.0f)
	{
		// self.noise = "ambience/windgust5.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68686, "ambience/windgust5.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust4.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68685, "ambience/windgust4.wav")));
				// else self.noise2 = "ambience/windgust6.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68687, "ambience/windgust6.wav")));
				// else {
				// self.noise = "ambience/windgust6.wav";
			}
		}
	}
	else
	{
		game::self ().set (&qfields::noise, game::Str (QSTR(68687, "ambience/windgust6.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust4.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68685, "ambience/windgust4.wav")));
				// else self.noise2 = "ambience/windgust5.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68686, "ambience/windgust5.wav")));
				// if (!self.volume) self.volume = 1;
			}
		}
	}
	if (!QI(E(G->self)->volume))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	// if (!self.speed) self.speed = 1;
	if (!QI(E(G->self)->speed))
	{
		game::self ().set (&qfields::speed, 1.0f);
	}
	// if (!self.delay) self.delay = 10;
	if (!QI(E(G->self)->delay))
	{
		game::self ().set (&qfields::delay, 10.0f);
	}
	// if (!self.wait) self.wait = 10;
	if (!QI(E(G->self)->wait))
	{
		game::self ().set (&qfields::wait, 10.0f);
	}
	// if (!self.waitmin) self.waitmin = 4 + random()*4;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = qbi::random() * 4.0f;
		game::self ().set (&qfields::waitmin, 4.0f + t0);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
}

// ad/ad_sounds.qc:545
void ad_ambient_custom_wood ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_wood, 2);
	float t0;
	// precache_sound ("ambience/woodcreak2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68688, "ambience/woodcreak2a.wav"));
	// precache_sound ("ambience/woodcreak2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68689, "ambience/woodcreak2b.wav"));
	// precache_sound ("ambience/woodcreak2c.wav");
	QBUILTIN(qb::precache_sound, QSTR(68690, "ambience/woodcreak2c.wav"));
	// precache_sound ("ambience/woodcreak2d.wav");
	QBUILTIN(qb::precache_sound, QSTR(68691, "ambience/woodcreak2d.wav"));
	// if (self.count < 0) self.count = random()*4;
	if (E(G->self)->count < 0.0f)
	{
		t0 = qbi::random() * 4.0f;
		game::self ().set (&qfields::count, t0);
	}
	// if (self.count <= 1) {
	if (E(G->self)->count <= 1.0f)
	{
		// self.noise = "ambience/woodcreak2a.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68688, "ambience/woodcreak2a.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2b.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68689, "ambience/woodcreak2b.wav")));
				// else self.noise2 = "ambience/woodcreak2c.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68690, "ambience/woodcreak2c.wav")));
				// else if (self.count <= 2) {
			}
		}
	}
	else if (E(G->self)->count <= 2.0f)
	{
		// self.noise = "ambience/woodcreak2b.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68689, "ambience/woodcreak2b.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2c.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68690, "ambience/woodcreak2c.wav")));
				// else self.noise2 = "ambience/woodcreak2d.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68691, "ambience/woodcreak2d.wav")));
				// else if (self.count <= 3) {
			}
		}
	}
	else if (E(G->self)->count <= 3.0f)
	{
		// self.noise = "ambience/woodcreak2c.wav";
		game::self ().set (&qfields::noise, game::Str (QSTR(68690, "ambience/woodcreak2c.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2a.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68688, "ambience/woodcreak2a.wav")));
				// else self.noise2 = "ambience/woodcreak2d.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68691, "ambience/woodcreak2d.wav")));
				// else {
				// self.noise = "ambience/woodcreak2d.wav";
			}
		}
	}
	else
	{
		game::self ().set (&qfields::noise, game::Str (QSTR(68691, "ambience/woodcreak2d.wav")));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2a.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68688, "ambience/woodcreak2a.wav")));
				// else self.noise2 = "ambience/woodcreak2b.wav";
			}
			else
			{
				game::self ().set (&qfields::noise2, game::Str (QSTR(68689, "ambience/woodcreak2b.wav")));
				// if (!self.volume) self.volume = 1;
			}
		}
	}
	if (!QI(E(G->self)->volume))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	// if (!self.speed) self.speed = 2;
	if (!QI(E(G->self)->speed))
	{
		game::self ().set (&qfields::speed, 2.0f);
	}
	// if (!self.delay) self.delay = 15;
	if (!QI(E(G->self)->delay))
	{
		game::self ().set (&qfields::delay, 15.0f);
	}
	// if (!self.wait) self.wait = 30;
	if (!QI(E(G->self)->wait))
	{
		game::self ().set (&qfields::wait, 30.0f);
	}
	// if (!self.waitmin) self.waitmin = 8 + random()*8;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = qbi::random() * 8.0f;
		game::self ().set (&qfields::waitmin, 8.0f + t0);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
}

// ad/ad_sounds.qc:600
void ad_ambient_custom_chime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_custom_chime, 3);
	int t0;
	// if (self.noise == "") self.noise = "ambience/chimes.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise, game::Str (QSTR(68692, "ambience/chimes.wav")));
	}
	// if (!self.speed) self.speed = 2;
	if (!QI(E(G->self)->speed))
	{
		game::self ().set (&qfields::speed, 2.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI(E(G->self)->volume))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	// if (!self.wait) self.wait = 10;
	if (!QI(E(G->self)->wait))
	{
		game::self ().set (&qfields::wait, 10.0f);
	}
	// if (!self.delay) self.delay = 10;
	if (!QI(E(G->self)->delay))
	{
		game::self ().set (&qfields::delay, 10.0f);
	}
	// if (!self.waitmin) self.waitmin = 10 + random()*10;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = QI(qbi::random() * 10.0f);
		game::self ().set (&qfields::waitmin, 10.0f + QF(t0));
	}
	// if (!self.ad_waitmin2) self.ad_waitmin2 = -1;
	if (!QI(E(G->self)->ad_waitmin2))
	{
		game::self ().set (&qfields::ad_waitmin2, -1.0f);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ambient_sound_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_sound_setup ();
	QCPP_DONEG();
}
void ad_ambient_custom_loop ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_loop ();
	QCPP_DONEG();
}
void ad_ambient_comp_hum ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_comp_hum ();
	QCPP_DONEG();
}
void ad_ambient_drip ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_drip ();
	QCPP_DONEG();
}
void ad_ambient_drone ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_drone ();
	QCPP_DONEG();
}
void ad_ambient_flouro_buzz ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_flouro_buzz ();
	QCPP_DONEG();
}
void ad_ambient_light_buzz ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_light_buzz ();
	QCPP_DONEG();
}
void ad_ambient_hum1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_hum1 ();
	QCPP_DONEG();
}
void ad_ambient_suck_wind ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_suck_wind ();
	QCPP_DONEG();
}
void ad_ambient_swamp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_swamp1 ();
	QCPP_DONEG();
}
void ad_ambient_swamp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_swamp2 ();
	QCPP_DONEG();
}
void ad_ambient_thunder ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_thunder ();
	QCPP_DONEG();
}
void ad_ambient_generalpurpose ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_generalpurpose ();
	QCPP_DONEG();
}
void ad_ambient_lavagurg ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_lavagurg ();
	QCPP_DONEG();
}
void ad_ambient_hevifals ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_hevifals ();
	QCPP_DONEG();
}
void ad_ambient_bublfals ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_bublfals ();
	QCPP_DONEG();
}
void ad_ambient_custom_stop ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_stop ();
	QCPP_DONEG();
}
void ad_ambient_custom_play ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_play ();
	QCPP_DONEG();
}
void ad_ambient_custom_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_use ();
	QCPP_DONEG();
}
void ad_ambient_custom_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_on ();
	QCPP_DONEG();
}
void ad_ambient_custom_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_off ();
	QCPP_DONEG();
}
void ad_ambient_custom_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_disable ();
	QCPP_DONEG();
}
void ad_ambient_custom_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_sound ();
	QCPP_DONEG();
}
void ad_play_sound_triggered ()
{
	float *const qg = qcvm->globals;
	qc::ad_play_sound_triggered ();
	QCPP_DONEG();
}
void ad_ambient_custom_water ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_water ();
	QCPP_DONEG();
}
void ad_ambient_custom_rain ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_rain ();
	QCPP_DONEG();
}
void ad_ambient_custom_rumble ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_rumble ();
	QCPP_DONEG();
}
void ad_ambient_custom_wind ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_wind ();
	QCPP_DONEG();
}
void ad_ambient_custom_wood ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_wood ();
	QCPP_DONEG();
}
void ad_ambient_custom_chime ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_custom_chime ();
	QCPP_DONEG();
}
} // namespace qct
