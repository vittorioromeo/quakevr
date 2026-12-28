// honey_misc.cpp -- the game code of QuakeC's honey_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/honey_misc.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int light_fade_in = 8337;
constexpr int light_fade_out = 8338;
constexpr int model_candle_think = 8339;
constexpr int model_candle = 8340;
constexpr int air_bubbles_use = 8341;
constexpr int wow_whoa_plopp = 8342;
constexpr int ambient_use = 8343;
constexpr int ambient_machine = 8344;
constexpr int ambient_teleport = 8345;
constexpr int ambient_secret_think = 8346;
constexpr int ambient_secret_spawn = 8347;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm ambience_hum1_wav {56864}; // "ambience/hum1.wav"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm d {55410}; // "d"
constexpr game::StrImm e {55411}; // "e"
constexpr game::StrImm f {55412}; // "f"
constexpr game::StrImm g {55413}; // "g"
constexpr game::StrImm h {55414}; // "h"
constexpr game::StrImm honey_blaahd_wav {62822}; // "honey/blaahd.wav"
constexpr game::StrImm honey_machine_wav {62823}; // "honey/machine.wav"
constexpr game::StrImm honey_ting1_wav {61169}; // "honey/ting1.wav"
constexpr game::StrImm honey_ting2_wav {61170}; // "honey/ting2.wav"
constexpr game::StrImm honey_ting3_wav {61171}; // "honey/ting3.wav"
constexpr game::StrImm honey_ting4_wav {61172}; // "honey/ting4.wav"
constexpr game::StrImm i {55415}; // "i"
constexpr game::StrImm j {55416}; // "j"
constexpr game::StrImm k {55417}; // "k"
constexpr game::StrImm l {55418}; // "l"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm progs_candle_mdl {58131}; // "progs/candle.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_misc.qc:2
void light_fade_in (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_fade_in);
	// if(self.cnt == 0)   lightstyle(self.style, "b");
	switch (qcpp_case (self->cnt))
	{
		case 0:
			bi::lightstyle (self->style, qstr::b);
        // else if(self.cnt == 1)   lightstyle(self.style, "c");
			break;
		case 1:
			bi::lightstyle (self->style, qstr::c);
        // else if(self.cnt == 2)   lightstyle(self.style, "d");
			break;
		case 2:
			bi::lightstyle (self->style, qstr::d);
        // else if(self.cnt == 3)   lightstyle(self.style, "e");
			break;
		case 3:
			bi::lightstyle (self->style, qstr::e);
        // else if(self.cnt == 4)   lightstyle(self.style, "f");
			break;
		case 4:
			bi::lightstyle (self->style, qstr::f);
        // else if(self.cnt == 5)   lightstyle(self.style, "g");
			break;
		case 5:
			bi::lightstyle (self->style, qstr::g);
        // else if(self.cnt == 6)   lightstyle(self.style, "h");
			break;
		case 6:
			bi::lightstyle (self->style, qstr::h);
        // else if(self.cnt == 7)   lightstyle(self.style, "i");
			break;
		case 7:
			bi::lightstyle (self->style, qstr::i);
        // else if(self.cnt == 8)   lightstyle(self.style, "j");
			break;
		case 8:
			bi::lightstyle (self->style, qstr::j);
        // else if(self.cnt == 9)   lightstyle(self.style, "k");
			break;
		case 9:
			bi::lightstyle (self->style, qstr::k);
        // else if(self.cnt == 10)  lightstyle(self.style, "l");
			break;
		case 10:
			bi::lightstyle (self->style, qstr::l);
        // else if(self.cnt == 11){ lightstyle(self.style, "m");
			break;
		case 11:
			bi::lightstyle (self->style, qstr::m);
        // return;
			return;
			break;
	}
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// self.nextthink = time + self.waitmin;
	self.set (&qfields::nextthink, G->time + self->waitmin);
	// }
}

// honey_misc.qc:22
void light_fade_out (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_fade_out);
	// if(self.cnt == 11)  lightstyle(self.style, "l");
	switch (qcpp_case (self->cnt))
	{
		case 11:
			bi::lightstyle (self->style, qstr::l);
        // else if(self.cnt == 10)  lightstyle(self.style, "k");
			break;
		case 10:
			bi::lightstyle (self->style, qstr::k);
        // else if(self.cnt == 9)   lightstyle(self.style, "j");
			break;
		case 9:
			bi::lightstyle (self->style, qstr::j);
        // else if(self.cnt == 8)   lightstyle(self.style, "i");
			break;
		case 8:
			bi::lightstyle (self->style, qstr::i);
        // else if(self.cnt == 7)   lightstyle(self.style, "h");
			break;
		case 7:
			bi::lightstyle (self->style, qstr::h);
        // else if(self.cnt == 6)   lightstyle(self.style, "g");
			break;
		case 6:
			bi::lightstyle (self->style, qstr::g);
        // else if(self.cnt == 5)   lightstyle(self.style, "f");
			break;
		case 5:
			bi::lightstyle (self->style, qstr::f);
        // else if(self.cnt == 4)   lightstyle(self.style, "e");
			break;
		case 4:
			bi::lightstyle (self->style, qstr::e);
        // else if(self.cnt == 3)   lightstyle(self.style, "d");
			break;
		case 3:
			bi::lightstyle (self->style, qstr::d);
        // else if(self.cnt == 2)   lightstyle(self.style, "c");
			break;
		case 2:
			bi::lightstyle (self->style, qstr::c);
        // else if(self.cnt == 1)   lightstyle(self.style, "b");
			break;
		case 1:
			bi::lightstyle (self->style, qstr::b);
        // else if(self.cnt == 0) { lightstyle(self.style, "a");
			break;
		case 0:
			bi::lightstyle (self->style, qstr::a);
        // return;
			return;
			break;
	}
	// self.cnt = self.cnt - 1;
	self.set (&qfields::cnt, self->cnt - 1.0f);
	// self.nextthink = time + self.waitmin;
	self.set (&qfields::nextthink, G->time + self->waitmin);
	// }
}

// honey_misc.qc:42
void model_candle_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::model_candle_think);
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if(self.frame > 3)
	if (self->frame > 3.0f)
	{
		// self.frame = 0;
		self.set (&qfields::frame, 0.0f);
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// honey_misc.qc:50
void model_candle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::model_candle);
	float t0;
	// if(!fileexists("progs/candle.mdl")) { remove(self); return; }
	t0 = bi::fileexists (qstr::progs_candle_mdl);
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// precache_model("progs/candle.mdl");
	bi::precache_model (qstr::progs_candle_mdl);
	// setmodel(self, "progs/candle.mdl");
	bi::setmodel (self, qstr::progs_candle_mdl);
	// };
}

// honey_misc.qc:62
void air_bubbles_use (Ent self)
{
	const FnFrame frame (fnum::air_bubbles_use);
	// self.state = 1 - self.state;
	self.set (&qfields::state, 1.0f - self->state);
	// if(self.state){ //switch them on
	if (self->state != 0.0f)
	{
		// make_bubbles();
		qc::make_bubbles (self);
		// }
		return;
	}
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// }
}

// honey_misc.qc:73
void wow_whoa_plopp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wow_whoa_plopp);
	// precache_sound("honey/blaahd.wav");
	bi::precache_sound (qstr::honey_blaahd_wav);
	// ambientsound(self.origin, "honey/blaahd.wav", 1, ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::honey_blaahd_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_Remove();
	qc::SUB_Remove (self);
	// }
}

// honey_misc.qc:90
void ambient_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_use);
	// sound(self, CHAN_VOICE, self.noise, self.volume, self.delay);
	qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, self->delay);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// }
}

// honey_misc.qc:96
void ambient_machine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_machine);
	// self.noise = "honey/machine.wav";
	self.set (&qfields::noise, qstr::honey_machine_wav);
	// if(!self.volume) self.volume = 0.7;
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 0.699999988f);
	}
	// if(!self.delay) self.delay = ATTN_NORM;
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, qk::ATTN_NORM);
	}
	// precache_sound(self.noise);
	bi::precache_sound (self->noise);
	// self.use = ambient_use;
	self.set (&qfields::use, G->ambient_use);
	// }
}

// honey_misc.qc:105
void ambient_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_teleport);
	// precache_sound("ambience/hum1.wav");
	bi::precache_sound (qstr::ambience_hum1_wav);
	// ambientsound(self.origin, "ambience/hum1.wav",0.5 , ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambience_hum1_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_Remove();
	qc::SUB_Remove (self);
	// }
}

// honey_misc.qc:113
void ambient_secret_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_secret_think);
	float rnd, rnd2, t0;
	// rnd = random();
	rnd = qbi::random ();
	// rnd2 = 0.5 + 0.5 * random();
	t0 = 0.5f * qbi::random ();
	rnd2 = 0.5f + t0;
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f;
	if (QI (t0))
	{
		// if(rnd < 0.25)
		if (rnd < 0.25f)
		{
			// sound(self, CHAN_AUTO, "honey/ting1.wav",rnd2 , 1.2);
			qc::sound (self, qk::CHAN_AUTO, qstr::honey_ting1_wav, rnd2, 1.20000005f);
			// else if(rnd < 0.5)
		}
		else if (rnd < 0.5f)
		{
			// sound(self, CHAN_AUTO, "honey/ting2.wav",rnd2 , 1.2);
			qc::sound (self, qk::CHAN_AUTO, qstr::honey_ting2_wav, rnd2, 1.20000005f);
			// else if(rnd < 0.75)
		}
		else if (rnd < 0.75f)
		{
			// sound(self, CHAN_AUTO, "honey/ting3.wav",rnd2 , 1.2);
			qc::sound (self, qk::CHAN_AUTO, qstr::honey_ting3_wav, rnd2, 1.20000005f);
			// else
			// sound(self, CHAN_AUTO, "honey/ting4.wav",rnd2 , 1.2);
		}
		else
		{
			qc::sound (self, qk::CHAN_AUTO, qstr::honey_ting4_wav, rnd2, 1.20000005f);
			// rnd = 0.2 + 3 * random();
		}
	}
	t0 = 3.0f * qbi::random ();
	rnd = 0.200000003f + t0;
	// self.think = ambient_secret_think;
	self.set (&qfields::think, G->ambient_secret_think);
	// self.nextthink = time + rnd;
	self.set (&qfields::nextthink, G->time + rnd);
	// }
}

// honey_misc.qc:146
Ent ambient_secret_spawn (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_secret_spawn);
	int ambi;
	// ambi = spawn();
	ambi = bi::spawn ().ofs ();
	// setorigin(ambi, org);
	bi::setorigin (Ent (ambi), org);
	// oself= self;
	// self = ambi;
	{
		const SelfScope selfScope {Ent (ambi)};
		// ambient_secret_think();
		qc::ambient_secret_think (game::self ());
		// self = oself;
	}
	// return ambi;
	return Ent (ambi);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void light_fade_in ()
{
	float* const qg = qcvm->globals;
	qc::light_fade_in (game::self ());
	QCPP_DONEG ();
}
void light_fade_out ()
{
	float* const qg = qcvm->globals;
	qc::light_fade_out (game::self ());
	QCPP_DONEG ();
}
void model_candle_think ()
{
	float* const qg = qcvm->globals;
	qc::model_candle_think (game::self ());
	QCPP_DONEG ();
}
void model_candle ()
{
	float* const qg = qcvm->globals;
	qc::model_candle (game::self ());
	QCPP_DONEG ();
}
void air_bubbles_use ()
{
	float* const qg = qcvm->globals;
	qc::air_bubbles_use (game::self ());
	QCPP_DONEG ();
}
void wow_whoa_plopp ()
{
	float* const qg = qcvm->globals;
	qc::wow_whoa_plopp (game::self ());
	QCPP_DONEG ();
}
void ambient_use ()
{
	float* const qg = qcvm->globals;
	qc::ambient_use (game::self ());
	QCPP_DONEG ();
}
void ambient_machine ()
{
	float* const qg = qcvm->globals;
	qc::ambient_machine (game::self ());
	QCPP_DONEG ();
}
void ambient_teleport ()
{
	float* const qg = qcvm->globals;
	qc::ambient_teleport (game::self ());
	QCPP_DONEG ();
}
void ambient_secret_think ()
{
	float* const qg = qcvm->globals;
	qc::ambient_secret_think (game::self ());
	QCPP_DONEG ();
}
void ambient_secret_spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::ambient_secret_spawn (QV (OFS_PARM0)).ofs ();
}
} // namespace qct
