// ad_sounds.cpp -- the game code of QuakeC's ad/ad_sounds.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int volume = 540;
constexpr int speed = 470;
constexpr int noise = 101;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_estate = 3338;
constexpr int spawnflags = 89;
constexpr int ad_classtype = 3226;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int waitmin = 537;
constexpr int impulse = 68;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_disable = 3341;
constexpr int ad_check_weather = 3263;
constexpr int count = 527;
constexpr int noise2 = 103;
constexpr int t_width = 501;
constexpr int t_length = 500;
constexpr int ad_waitmin2 = 3087;
} // namespace fld
namespace qb
{
constexpr int ambientsound = 50;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int precache_sound = 18;
constexpr int vtos = 24;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_sounds.qc:13
void ad_ambient_sound_setup ()
{
	QCPP_ENTERF(11430, 3);
	// if (self.volume > 1) self.volume = 1;
	if (E(G->self)->volume > 1.0f)
	{
		QSETF(G->self, fld::volume, 536534, 1.0f);
		// else if (self.volume < 0) self.volume = 0;
	}
	else if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 536540, 0.0f);
	}
	// if (self.speed < 0) self.speed = ad_ATTN_NONE;
	if (E(G->self)->speed < 0.0f)
	{
		QSETF(G->self, fld::speed, 536545, 0.0f);
		// else if (self.speed == 0) self.speed = ad_ATTN_NORM;
	}
	else if (E(G->self)->speed == 0.0f)
	{
		QSETF(G->self, fld::speed, 536551, G->TRUE_);
	}
	// ambientsound (self.origin, self.noise, self.volume, self.speed);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QF(E(G->self)->noise), E(G->self)->volume, E(G->self)->speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:33
void ad_ambient_custom_loop ()
{
	QCPP_ENTERF(11431, 3);
	// if (self.noise == "") {
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		// dprint("\b[AMB_CUSTOM_LOOP]\b Missing sound file\n");
		QBUILTIN(qb::dprint, QSTR(68672, "................. Missing sound file\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (self.volume <= 0) self.volume = 1;
	if (E(G->self)->volume <= 0.0f)
	{
		QSETF(G->self, fld::volume, 536575, 1.0f);
	}
	// if (self.volume > 1) self.volume = 1;
	if (E(G->self)->volume > 1.0f)
	{
		QSETF(G->self, fld::volume, 536580, 1.0f);
	}
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:52
void ad_ambient_comp_hum ()
{
	QCPP_ENTERF(11432, 4);
	// self.noise = "ambience/comp1.wav";
	QSETI(G->self, fld::noise, 536584, QSTR(56747, "ambience/comp1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 1;
	QSETF(G->self, fld::volume, 536588, 1.0f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536590, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:61
void ad_ambient_drip ()
{
	QCPP_ENTERF(11433, 4);
	// self.noise = "ambience/drip1.wav";
	QSETI(G->self, fld::noise, 536594, QSTR(56746, "ambience/drip1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536598, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536600, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:70
void ad_ambient_drone ()
{
	QCPP_ENTERF(11434, 4);
	// self.noise = "ambience/drone6.wav";
	QSETI(G->self, fld::noise, 536604, QSTR(56745, "ambience/drone6.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536608, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536610, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:79
void ad_ambient_flouro_buzz ()
{
	QCPP_ENTERF(11435, 4);
	// self.noise = "ambience/buzz1.wav";
	QSETI(G->self, fld::noise, 536614, QSTR(56717, "ambience/buzz1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 1;
	QSETF(G->self, fld::volume, 536618, 1.0f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536620, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:88
void ad_ambient_light_buzz ()
{
	QCPP_ENTERF(11436, 4);
	// self.noise = "ambience/fl_hum1.wav";
	QSETI(G->self, fld::noise, 536624, QSTR(56716, "ambience/fl_hum1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536628, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536630, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:97
void ad_ambient_hum1 ()
{
	QCPP_ENTERF(11437, 4);
	// self.noise = "ambience/hum1.wav";
	QSETI(G->self, fld::noise, 536634, QSTR(56864, "ambience/hum1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536638, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536640, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:106
void ad_ambient_suck_wind ()
{
	QCPP_ENTERF(11438, 4);
	// self.noise = "ambience/suck1.wav";
	QSETI(G->self, fld::noise, 536644, QSTR(56744, "ambience/suck1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 1;
	QSETF(G->self, fld::volume, 536648, 1.0f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536650, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:115
void ad_ambient_swamp1 ()
{
	QCPP_ENTERF(11439, 4);
	// self.noise = "ambience/swamp1.wav";
	QSETI(G->self, fld::noise, 536654, QSTR(56749, "ambience/swamp1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536658, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536660, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:124
void ad_ambient_swamp2 ()
{
	QCPP_ENTERF(11440, 4);
	// self.noise = "ambience/swamp2.wav";
	QSETI(G->self, fld::noise, 536664, QSTR(56750, "ambience/swamp2.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536668, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536670, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:133
void ad_ambient_thunder ()
{
	QCPP_ENTERF(11441, 4);
	// self.noise = "ambience/thunder1.wav";
	QSETI(G->self, fld::noise, 536674, QSTR(56748, "ambience/thunder1.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536678, 0.5f);
	// self.speed = ad_ATTN_STATIC;
	QSETF(G->self, fld::speed, 536680, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:145
void ad_ambient_generalpurpose ()
{
	QCPP_ENTERF(11442, 3);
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
		QCPP_LEAVE(); return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:162
void ad_ambient_lavagurg ()
{
	QCPP_ENTERF(11443, 4);
	// self.noise = "ambience/lavagurg.wav";
	QSETI(G->self, fld::noise, 536705, QSTR(68674, "ambience/lavagurg.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536709, 0.5f);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:169
void ad_ambient_hevifals ()
{
	QCPP_ENTERF(11444, 4);
	// self.noise = "ambience/hevifals.wav";
	QSETI(G->self, fld::noise, 536713, QSTR(68675, "ambience/hevifals.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536717, 0.5f);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:176
void ad_ambient_bublfals ()
{
	QCPP_ENTERF(11445, 4);
	// self.noise = "ambience/bublfals.wav";
	QSETI(G->self, fld::noise, 536721, QSTR(68676, "ambience/bublfals.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.volume = 0.5;
	QSETF(G->self, fld::volume, 536725, 0.5f);
	// ad_ambient_sound_setup();
	qc::ad_ambient_sound_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:208
void ad_ambient_custom_stop ()
{
	QCPP_ENTERF(11446, 3);
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 536733, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 536735, G->ad_SUB_Null);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 536738, G->time + 0.100000001f);
	// if (self.ad_estate & ad_ESTATE_DISABLE) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise1 != "")
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		// sound (self, self.impulse, self.noise1, self.volume, self.speed);
		qc::sound(G->self, E(G->self)->impulse, QI(QF(E(G->self)->noise1)), E(G->self)->volume, E(G->self)->speed);
		// };
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_waitmin2) sound (self, self.impulse, ad_SOUND_EMPTY, self.volume, self.speed);
	if (!QI(E(G->self)->ad_waitmin2))
	{
		qc::sound(G->self, E(G->self)->impulse, G->ad_SOUND_EMPTY, E(G->self)->volume, E(G->self)->speed);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:232
void ad_ambient_custom_play ()
{
	QCPP_ENTERF(11447, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_ON;
	QSETF(G->self, fld::state, 536769, G->TRUE_);
	// if (self.t_width > 0) {
	if (E(G->self)->t_width > 0.0f)
	{
		// self.volume = self.t_width + (random() * self.t_length);
		t0 = E(G->self)->t_width;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->t_length);
		t1 = QF(QCPP_ADDRESS(G->self, fld::volume, 536779));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (self.volume > 1) self.volume = 1;
		if (E(G->self)->volume > 1.0f)
		{
			QSETF(G->self, fld::volume, 536784, 1.0f);
		}
		// if (self.ad_check_weather == ad_TRUE) {
	}
	if (E(G->self)->ad_check_weather == G->TRUE_)
	{
		// if (ad_query_weathersystem() == ad_TRUE) {
		F(OFS_RETURN) = qc::ad_query_weathersystem();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			// sound (self, self.impulse, self.noise, self.volume, self.speed);
			qc::sound(G->self, E(G->self)->impulse, QI(QF(E(G->self)->noise)), E(G->self)->volume, E(G->self)->speed);
		}
		// else {
		// if (self.noise2 != "" && random() < 0.5)
	}
	else
	{
		t0 = QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = qbi::random() < 0.5f;
		}
		if (t0 && t1)
		{
			// sound (self, self.impulse, self.noise2, self.volume, self.speed);
			qc::sound(G->self, E(G->self)->impulse, QI(QF(E(G->self)->noise2)), E(G->self)->volume, E(G->self)->speed);
			// else sound (self, self.impulse, self.noise, self.volume, self.speed);
		}
		else
		{
			qc::sound(G->self, E(G->self)->impulse, QI(QF(E(G->self)->noise)), E(G->self)->volume, E(G->self)->speed);
			// if (self.target != "") ad_trigger_strs(self.target, self);
		}
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->self);
		}
		// if (self.spawnflags & ad_SOUND_PLAYONCE) self.ad_estate = ad_ESTATE_DISABLE;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 536829, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & ad_SOUND_TRIGGER) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 536836, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.wait == 0) self.nextthink = time + self.delay;
	if (E(G->self)->wait == 0.0f)
	{
		QSETF(G->self, fld::nextthink, 536844, G->time + E(G->self)->delay);
		// else self.nextthink = time + self.delay + random()*self.wait;
	}
	else
	{
		t0 = G->time + E(G->self)->delay;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
		QSETF(G->self, fld::nextthink, 536853, t0);
		// self.think = ad_ambient_custom_play;
	}
	QSETI(G->self, fld::think, 536855, G->ad_ambient_custom_play);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:278
void ad_ambient_custom_use ()
{
	QCPP_ENTERF(11448, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 536864, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_SOUND_TRIGGER) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) self.ad_estate_on();
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:301
void ad_ambient_custom_on ()
{
	QCPP_ENTERF(11449, 3);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 536890, G->TRUE_);
	// ad_ambient_custom_play();
	qc::ad_ambient_custom_play();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:308
void ad_ambient_custom_off ()
{
	QCPP_ENTERF(11450, 1);
	// ad_ambient_custom_stop();
	qc::ad_ambient_custom_stop();
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 536895, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:315
void ad_ambient_custom_disable ()
{
	QCPP_ENTERF(11451, 8);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 536898, G->VR_ATT_DAGGER_);
	// sound (self, self.impulse, ad_SOUND_EMPTY, self.volume, self.speed);
	qc::sound(G->self, E(G->self)->impulse, G->ad_SOUND_EMPTY, E(G->self)->volume, E(G->self)->speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:322
void ad_ambient_custom_sound ()
{
	QCPP_ENTERF(11452, 3);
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
		QCPP_LEAVE(); return;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (self.noise1 != "") precache_sound (self.noise1);
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// if (self.noise2 != "") precache_sound (self.noise2);
	if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	}
	// self.ad_classtype = ad_CT_SOUNDEMITTER;
	QSETF(G->self, fld::ad_classtype, 536936, G->VR_THROW_MISSILE_SPEED_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 536938, G->VR_ATT_DAGGER_);
	// if (self.volume <= 0 || self.volume > 1) self.volume = 1;
	t0 = QI(E(G->self)->volume <= 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->volume > 1.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::volume, 536947, 1.0f);
	}
	// if (self.wait == 0) self.wait = 20;
	if (E(G->self)->wait == 0.0f)
	{
		QSETF(G->self, fld::wait, 536952, 20.0f);
	}
	// if (self.wait < 0) self.wait = 0;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::wait, 536957, 0.0f);
	}
	// if (self.delay <= 0) self.delay = 2;
	if (E(G->self)->delay <= 0.0f)
	{
		QSETF(G->self, fld::delay, 536962, 2.0f);
	}
	// if (self.waitmin == 0) self.waitmin = 4;
	if (E(G->self)->waitmin == 0.0f)
	{
		QSETF(G->self, fld::waitmin, 536967, 4.0f);
	}
	// if (self.impulse <= 0) self.impulse = 1;
	if (E(G->self)->impulse <= 0.0f)
	{
		QSETF(G->self, fld::impulse, 536972, 1.0f);
	}
	// if (self.speed < 0) self.speed = ad_ATTN_NONE;
	if (E(G->self)->speed < 0.0f)
	{
		QSETF(G->self, fld::speed, 536977, 0.0f);
		// else if (self.speed == 2) self.speed = ad_ATTN_IDLE;
	}
	else if (E(G->self)->speed == 2.0f)
	{
		QSETF(G->self, fld::speed, 536983, G->VR_ATT_DAGGER_);
		// else if (self.speed == 3) self.speed = ad_ATTN_STATIC;
	}
	else if (E(G->self)->speed == 3.0f)
	{
		QSETF(G->self, fld::speed, 536989, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if (self.speed == 4) self.speed = ad_ATTN_QUIET;
	}
	else if (E(G->self)->speed == 4.0f)
	{
		QSETF(G->self, fld::speed, 536995, G->ad_ATTN_QUIET);
		// else self.speed = ad_ATTN_NORM;
	}
	else
	{
		QSETF(G->self, fld::speed, 536998, G->TRUE_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 537003, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_ambient_custom_on;
	QSETI(G->self, fld::ad_estate_on, 537005, G->ad_ambient_custom_on);
	// self.ad_estate_off = ad_ambient_custom_off;
	QSETI(G->self, fld::ad_estate_off, 537007, G->ad_ambient_custom_off);
	// self.ad_estate_use = ad_ambient_custom_use;
	QSETI(G->self, fld::ad_estate_use, 537009, G->ad_ambient_custom_use);
	// self.ad_estate_disable = ad_ambient_custom_disable;
	QSETI(G->self, fld::ad_estate_disable, 537011, G->ad_ambient_custom_disable);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & ad_SOUND_TRIGGER) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin > 0) {
	if (E(G->self)->waitmin > 0.0f)
	{
		// self.nextthink = time + self.waitmin + random()*self.waitmin;
		t0 = QI(G->time + E(G->self)->waitmin);
		F(OFS_RETURN) = qbi::random();
		t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->waitmin));
		QSETF(G->self, fld::nextthink, 537036, QF(t0));
		// self.think = self.ad_estate_on;
		QSETI(G->self, fld::think, 537039, E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:379
void ad_play_sound_triggered ()
{
	QCPP_ENTERF(11453, 5);
	// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
	QSETF(G->self, fld::spawnflags, 537047, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:386
void ad_ambient_custom_water ()
{
	QCPP_ENTERF(11454, 3);
	// if (self.noise == "") self.noise = "ambience/water1.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 537054, QSTR(61128, "ambience/water1.wav"));
	}
	// if (!self.volume) self.volume = 0.75;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 537058, 0.75f);
	}
	// ad_ambient_custom_loop();
	qc::ad_ambient_custom_loop();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:394
void ad_ambient_custom_rain ()
{
	QCPP_ENTERF(11455, 3);
	// if (self.count == 1) {
	if (E(G->self)->count == 1.0f)
	{
		// self.noise = "ambience/rain1_nl.wav";
		QSETI(G->self, fld::noise, 537065, QSTR(68677, "ambience/rain1_nl.wav"));
		// if (!self.speed) self.speed = 2;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 537069, 2.0f);
		}
		// if (!self.volume) self.volume = 0.4;
		if (!QI(E(G->self)->volume))
		{
			QSETF(G->self, fld::volume, 537073, 0.400000006f);
		}
		// self.delay = 6.9;
		QSETF(G->self, fld::delay, 537075, 6.9000001f);
		// else {
		// self.noise = "ambience/rain2_nl.wav";
	}
	else
	{
		QSETI(G->self, fld::noise, 537078, QSTR(68678, "ambience/rain2_nl.wav"));
		// if (!self.speed) self.speed = 1;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 537082, 1.0f);
		}
		// if (!self.volume) self.volume = 0.5;
		if (!QI(E(G->self)->volume))
		{
			QSETF(G->self, fld::volume, 537086, 0.5f);
		}
		// self.delay = 2.9;
		QSETF(G->self, fld::delay, 537088, 2.9000001f);
		// self.wait = -1;   // pretend loop, no pause
	}
	QSETF(G->self, fld::wait, 537090, -1.0f);
	// self.waitmin = -1;  // No start delay
	QSETF(G->self, fld::waitmin, 537092, -1.0f);
	// self.ad_check_weather = ad_TRUE; // Keep checking weather system
	QSETF(G->self, fld::ad_check_weather, 537094, G->TRUE_);
	// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
	QSETF(G->self, fld::spawnflags, 537098, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:425
void ad_ambient_custom_rumble ()
{
	QCPP_ENTERF(11456, 2);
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
		QSETF(G->self, fld::count, 537113, t0);
	}
	// if (self.count <= 1) {
	if (E(G->self)->count <= 1.0f)
	{
		// self.noise = "ambience/rumble1.wav";
		QSETI(G->self, fld::noise, 537118, QSTR(68679, "ambience/rumble1.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/rumble2.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537126, QSTR(68680, "ambience/rumble2.wav"));
				// else self.noise2 = "ambience/rumble3.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537129, QSTR(68681, "ambience/rumble3.wav"));
				// else if (self.count <= 2) {
			}
		}
	}
	else if (E(G->self)->count <= 2.0f)
	{
		// self.noise = "ambience/rumble2.wav";
		QSETI(G->self, fld::noise, 537135, QSTR(68680, "ambience/rumble2.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/rumble1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537143, QSTR(68679, "ambience/rumble1.wav"));
				// else self.noise2 = "ambience/rumble3.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537146, QSTR(68681, "ambience/rumble3.wav"));
				// else {
				// self.noise = "ambience/rumble3.wav";
			}
		}
	}
	else
	{
		QSETI(G->self, fld::noise, 537149, QSTR(68681, "ambience/rumble3.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/rumble1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537157, QSTR(68679, "ambience/rumble1.wav"));
				// else self.noise2 = "ambience/rumble2.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537160, QSTR(68680, "ambience/rumble2.wav"));
				// if (!self.volume) { self.t_width = 0.5; self.t_length = 0.5; }
			}
		}
	}
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::t_width, 537164, 0.5f);
		QSETF(G->self, fld::t_length, 537166, 0.5f);
	}
	// if (!self.speed) self.speed = 1;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 537170, 1.0f);
	}
	// if (!self.delay) self.delay = 20;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 537174, 20.0f);
	}
	// if (!self.wait) self.wait = 20;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 537178, 20.0f);
	}
	// if (!self.waitmin) self.waitmin = 6 + random()*6;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = qbi::random() * 6.0f;
		QSETF(G->self, fld::waitmin, 537185, 6.0f + t0);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:473
void ad_ambient_custom_wind ()
{
	QCPP_ENTERF(11457, 2);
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
		QSETF(G->self, fld::count, 537206, t0);
	}
	// if (self.count <= 1) {
	if (E(G->self)->count <= 1.0f)
	{
		// self.noise = "ambience/windgust1.wav";
		QSETI(G->self, fld::noise, 537211, QSTR(68682, "ambience/windgust1.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust2.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537219, QSTR(68683, "ambience/windgust2.wav"));
				// else self.noise2 = "ambience/windgust3.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537222, QSTR(68684, "ambience/windgust3.wav"));
				// else if (self.count <= 2) {
			}
		}
	}
	else if (E(G->self)->count <= 2.0f)
	{
		// self.noise = "ambience/windgust2.wav";
		QSETI(G->self, fld::noise, 537228, QSTR(68683, "ambience/windgust2.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537236, QSTR(68682, "ambience/windgust1.wav"));
				// else self.noise2 = "ambience/windgust3.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537239, QSTR(68684, "ambience/windgust3.wav"));
				// else if (self.count <= 3) {
			}
		}
	}
	else if (E(G->self)->count <= 3.0f)
	{
		// self.noise = "ambience/windgust3.wav";
		QSETI(G->self, fld::noise, 537245, QSTR(68684, "ambience/windgust3.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust1.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537253, QSTR(68682, "ambience/windgust1.wav"));
				// else self.noise2 = "ambience/windgust2.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537256, QSTR(68683, "ambience/windgust2.wav"));
				// else if (self.count <= 4) {
			}
		}
	}
	else if (E(G->self)->count <= 4.0f)
	{
		// self.noise = "ambience/windgust4.wav";
		QSETI(G->self, fld::noise, 537262, QSTR(68685, "ambience/windgust4.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust5.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537270, QSTR(68686, "ambience/windgust5.wav"));
				// else self.noise2 = "ambience/windgust6.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537273, QSTR(68687, "ambience/windgust6.wav"));
				// else if (self.count <= 5) {
			}
		}
	}
	else if (E(G->self)->count <= 5.0f)
	{
		// self.noise = "ambience/windgust5.wav";
		QSETI(G->self, fld::noise, 537279, QSTR(68686, "ambience/windgust5.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust4.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537287, QSTR(68685, "ambience/windgust4.wav"));
				// else self.noise2 = "ambience/windgust6.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537290, QSTR(68687, "ambience/windgust6.wav"));
				// else {
				// self.noise = "ambience/windgust6.wav";
			}
		}
	}
	else
	{
		QSETI(G->self, fld::noise, 537293, QSTR(68687, "ambience/windgust6.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/windgust4.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537301, QSTR(68685, "ambience/windgust4.wav"));
				// else self.noise2 = "ambience/windgust5.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537304, QSTR(68686, "ambience/windgust5.wav"));
				// if (!self.volume) self.volume = 1;
			}
		}
	}
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 537308, 1.0f);
	}
	// if (!self.speed) self.speed = 1;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 537312, 1.0f);
	}
	// if (!self.delay) self.delay = 10;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 537316, 10.0f);
	}
	// if (!self.wait) self.wait = 10;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 537320, 10.0f);
	}
	// if (!self.waitmin) self.waitmin = 4 + random()*4;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = qbi::random() * 4.0f;
		QSETF(G->self, fld::waitmin, 537327, 4.0f + t0);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:545
void ad_ambient_custom_wood ()
{
	QCPP_ENTERF(11458, 2);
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
		QSETF(G->self, fld::count, 537344, t0);
	}
	// if (self.count <= 1) {
	if (E(G->self)->count <= 1.0f)
	{
		// self.noise = "ambience/woodcreak2a.wav";
		QSETI(G->self, fld::noise, 537349, QSTR(68688, "ambience/woodcreak2a.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2b.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537357, QSTR(68689, "ambience/woodcreak2b.wav"));
				// else self.noise2 = "ambience/woodcreak2c.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537360, QSTR(68690, "ambience/woodcreak2c.wav"));
				// else if (self.count <= 2) {
			}
		}
	}
	else if (E(G->self)->count <= 2.0f)
	{
		// self.noise = "ambience/woodcreak2b.wav";
		QSETI(G->self, fld::noise, 537366, QSTR(68689, "ambience/woodcreak2b.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2c.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537374, QSTR(68690, "ambience/woodcreak2c.wav"));
				// else self.noise2 = "ambience/woodcreak2d.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537377, QSTR(68691, "ambience/woodcreak2d.wav"));
				// else if (self.count <= 3) {
			}
		}
	}
	else if (E(G->self)->count <= 3.0f)
	{
		// self.noise = "ambience/woodcreak2c.wav";
		QSETI(G->self, fld::noise, 537383, QSTR(68690, "ambience/woodcreak2c.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2a.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537391, QSTR(68688, "ambience/woodcreak2a.wav"));
				// else self.noise2 = "ambience/woodcreak2d.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537394, QSTR(68691, "ambience/woodcreak2d.wav"));
				// else {
				// self.noise = "ambience/woodcreak2d.wav";
			}
		}
	}
	else
	{
		QSETI(G->self, fld::noise, 537397, QSTR(68691, "ambience/woodcreak2d.wav"));
		// if (self.lefty) {
		if (E(G->self)->lefty != 0.0f)
		{
			// if (random() < 0.5) self.noise2 = "ambience/woodcreak2a.wav";
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(G->self, fld::noise2, 537405, QSTR(68688, "ambience/woodcreak2a.wav"));
				// else self.noise2 = "ambience/woodcreak2b.wav";
			}
			else
			{
				QSETI(G->self, fld::noise2, 537408, QSTR(68689, "ambience/woodcreak2b.wav"));
				// if (!self.volume) self.volume = 1;
			}
		}
	}
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 537412, 1.0f);
	}
	// if (!self.speed) self.speed = 2;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 537416, 2.0f);
	}
	// if (!self.delay) self.delay = 15;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 537420, 15.0f);
	}
	// if (!self.wait) self.wait = 30;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 537424, 30.0f);
	}
	// if (!self.waitmin) self.waitmin = 8 + random()*8;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = qbi::random() * 8.0f;
		QSETF(G->self, fld::waitmin, 537431, 8.0f + t0);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_sounds.qc:600
void ad_ambient_custom_chime ()
{
	QCPP_ENTERF(11459, 3);
	int t0;
	// if (self.noise == "") self.noise = "ambience/chimes.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 537438, QSTR(68692, "ambience/chimes.wav"));
	}
	// if (!self.speed) self.speed = 2;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 537442, 2.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 537446, 1.0f);
	}
	// if (!self.wait) self.wait = 10;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 537450, 10.0f);
	}
	// if (!self.delay) self.delay = 10;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 537454, 10.0f);
	}
	// if (!self.waitmin) self.waitmin = 10 + random()*10;
	if (!QI(E(G->self)->waitmin))
	{
		t0 = QI(qbi::random() * 10.0f);
		QSETF(G->self, fld::waitmin, 537461, 10.0f + QF(t0));
	}
	// if (!self.ad_waitmin2) self.ad_waitmin2 = -1;
	if (!QI(E(G->self)->ad_waitmin2))
	{
		QSETF(G->self, fld::ad_waitmin2, 537465, -1.0f);
	}
	// ad_ambient_custom_sound();
	qc::ad_ambient_custom_sound();
	// };
	QCPP_LEAVE(); return;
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
