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
constexpr int SUB_Null = 879;
} // namespace fnum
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
	QCPP_FN (light_fade_in);
	switch (qcpp_case (self->cnt))
	{
		case 0:
			bi::lightstyle (self->style, QS ("b"));
			break;
		case 1:
			bi::lightstyle (self->style, QS ("c"));
			break;
		case 2:
			bi::lightstyle (self->style, QS ("d"));
			break;
		case 3:
			bi::lightstyle (self->style, QS ("e"));
			break;
		case 4:
			bi::lightstyle (self->style, QS ("f"));
			break;
		case 5:
			bi::lightstyle (self->style, QS ("g"));
			break;
		case 6:
			bi::lightstyle (self->style, QS ("h"));
			break;
		case 7:
			bi::lightstyle (self->style, QS ("i"));
			break;
		case 8:
			bi::lightstyle (self->style, QS ("j"));
			break;
		case 9:
			bi::lightstyle (self->style, QS ("k"));
			break;
		case 10:
			bi::lightstyle (self->style, QS ("l"));
			break;
		case 11:
			bi::lightstyle (self->style, QS ("m"));
			return;
			break;
	}
	self.set (&qfields::cnt, self->cnt + 1.0f);
	self.set (&qfields::nextthink, G->time + self->waitmin);
}

// honey_misc.qc:22
void light_fade_out (Ent self)
{
	QCPP_FN (light_fade_out);
	switch (qcpp_case (self->cnt))
	{
		case 11:
			bi::lightstyle (self->style, QS ("l"));
			break;
		case 10:
			bi::lightstyle (self->style, QS ("k"));
			break;
		case 9:
			bi::lightstyle (self->style, QS ("j"));
			break;
		case 8:
			bi::lightstyle (self->style, QS ("i"));
			break;
		case 7:
			bi::lightstyle (self->style, QS ("h"));
			break;
		case 6:
			bi::lightstyle (self->style, QS ("g"));
			break;
		case 5:
			bi::lightstyle (self->style, QS ("f"));
			break;
		case 4:
			bi::lightstyle (self->style, QS ("e"));
			break;
		case 3:
			bi::lightstyle (self->style, QS ("d"));
			break;
		case 2:
			bi::lightstyle (self->style, QS ("c"));
			break;
		case 1:
			bi::lightstyle (self->style, QS ("b"));
			break;
		case 0:
			bi::lightstyle (self->style, QS ("a"));
			return;
			break;
	}
	self.set (&qfields::cnt, self->cnt - 1.0f);
	self.set (&qfields::nextthink, G->time + self->waitmin);
}

// honey_misc.qc:42
void model_candle_think (Ent self)
{
	QCPP_FN (model_candle_think);
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame > 3.0f)
	{
		self.set (&qfields::frame, 0.0f);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// honey_misc.qc:50
void model_candle (Ent self)
{
	QCPP_FN (model_candle);
	if (!QI (bi::fileexists (QS ("progs/candle.mdl"))))
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (QS ("progs/candle.mdl"));
	bi::setmodel (self, QS ("progs/candle.mdl"));
}

// honey_misc.qc:62
void air_bubbles_use (Ent self)
{
	const FnFrame frame (fnum::air_bubbles_use);
	self.set (&qfields::state, 1.0f - self->state);
	// switch them on
	if (self->state != 0.0f)
	{
		qc::make_bubbles (self);
		return;
	}
	self.set (&qfields::nextthink, -1.0f);
}

// honey_misc.qc:73
void wow_whoa_plopp (Ent self)
{
	QCPP_FN (wow_whoa_plopp);
	bi::precache_sound (QS ("honey/blaahd.wav"));
	bi::ambientsound (self->origin, QS ("honey/blaahd.wav"), 1.0f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

// honey_misc.qc:90
void ambient_use (Ent self)
{
	QCPP_FN (ambient_use);
	qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, self->delay);
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
}

// honey_misc.qc:96
void ambient_machine (Ent self)
{
	QCPP_FN (ambient_machine);
	self.set (&qfields::noise, QS ("honey/machine.wav"));
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 0.699999988f);
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, qk::ATTN_NORM);
	}
	bi::precache_sound (self->noise);
	self.set (&qfields::use, game::Fn (fnum::ambient_use));
}

// honey_misc.qc:105
void ambient_teleport (Ent self)
{
	QCPP_FN (ambient_teleport);
	bi::precache_sound (QS ("ambience/hum1.wav"));
	bi::ambientsound (self->origin, QS ("ambience/hum1.wav"), 0.5f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

// honey_misc.qc:113
void ambient_secret_think (Ent self)
{
	QCPP_FN (ambient_secret_think);
	float rnd = qbi::random ();
	float rnd2 = 0.5f + (0.5f * qbi::random ());
	if (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f)
	{
		if (rnd < 0.25f)
		{
			qc::sound (self, qk::CHAN_AUTO, QS ("honey/ting1.wav"), rnd2, 1.20000005f);
		}
		else if (rnd < 0.5f)
		{
			qc::sound (self, qk::CHAN_AUTO, QS ("honey/ting2.wav"), rnd2, 1.20000005f);
		}
		else if (rnd < 0.75f)
		{
			qc::sound (self, qk::CHAN_AUTO, QS ("honey/ting3.wav"), rnd2, 1.20000005f);
		}
		else
		{
			qc::sound (self, qk::CHAN_AUTO, QS ("honey/ting4.wav"), rnd2, 1.20000005f);
		}
	}
	rnd = 0.200000003f + (3.0f * qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::ambient_secret_think));
	self.set (&qfields::nextthink, G->time + rnd);
}

// honey_misc.qc:146
Ent ambient_secret_spawn (glm::vec3 org)
{
	QCPP_FN (ambient_secret_spawn);
	int ambi = bi::spawn ().ofs ();
	bi::setorigin (Ent (ambi), org);
	{
		const SelfScope selfScope {Ent (ambi)};
		qc::ambient_secret_think (game::self ());
	}
	return Ent (ambi);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
